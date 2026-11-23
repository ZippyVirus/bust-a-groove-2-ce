"""NEW CE proof of concept (2026-11-23): Game Flow code that runs outside the 58,924-byte pool.

Binary-level experiment on a finished image (no Studio, no pipeline changes): the Game Flow overlay (BUST2.BIN
entry 4) carries a 24 KB image that runs at 0x801F8000..0x801FE000 in high RAM, a region measured as never
written during VS matches (notes/code_space_20261123/RAM_MAP.md).

Layout of the grown Game Flow body (loaded at 0x8008F6C0 by the native mode loader 8002A6C0 / Overlay_Install
8001F7E0, which copies body bytes and zeroes the header's BSS count after them):
  8008F6C0..8009EDFB  original body (unchanged bytes)
  8009EDFB..8009F3C0  zero: Game Flow's own globals (0x8009EE00..0x8009F3BB), formerly BSS, still zero at install
  8009F3C0..8009F42C  carry stub (runs in place, once per install, before the stage arena is first used)
  8009F440..800A5440  the high-RAM image, carried; copied to 801F8000 and then zeroed by the stub
BSS count = old body + old BSS - new body, so the overlay's zeroed extent still ends at 0x801CC509.

Hooks (relinked image addresses; Game Flow code does not move in the relink):
  80092C7C  CE_SongTitle_Load: jal Match_LoadSharedArchive (8001DFAC) -> jal STUB. CE_SongTitle_Load runs before
            every scene load (VS / Practice / 1P through match_load.c, the attract demo through exe 8001E244).
            The stub copies the image, rewrites this call to jal 801F8000 (a wrapper that tail-calls 8001DFAC),
            flushes the caches and tail-calls 8001DFAC. Every install reloads the body, so the call site is reset.
  8009AEC0  Match_Frame (normal path): jal Exe_FrameUpdateA (8001361C) -> jal 801F8010, which counts frames in
            the image's last words and tail-calls 8001361C.

python make_poc.py SRC_IMAGE_DIR OUT_DIR   (SRC_IMAGE_DIR holds files/BUST2.BIN, files/SLUS_011.59, BAG2CE_USA.xml)
"""
import hashlib, json, re, struct, subprocess, sys
from pathlib import Path

BASE = 0x8008F6C0
OLD_BODY, OLD_BSS = 0xF73B, 0x12D70E
CARRY = 0x8009F3C0              # stage arena base (g_SceneParam304) - the arena is unused until the scene load
IMAGE_AT = 0x8009F440           # carried image (after the stub)
HIGH, HIGH_END = 0x801F8000, 0x801FE000
SIZE = HIGH_END - HIGH          # 0x6000
COUNTER = HIGH_END - 0x10       # frame counter (word), magic, copies
SITE_LOAD, SITE_FRAME = 0x80092C7C, 0x8009AEC0
LOAD_SHARED, FRAME_A, FLUSH = 0x8001DFAC, 0x8001361C, 0x8004B60C
LOADER_FRAME = 0x19068          # mode loader 8002A6C0 stack frame (CE value; retail 0x15068)

R = {n: i for i, n in enumerate('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split())}
def I(op, rs, rt, imm): return (op << 26) | (R[rs] << 21) | (R[rt] << 16) | (imm & 0xFFFF)
def lui(rt, v): return I(0x0F, 'zero', rt, v >> 16)
def ori(rt, rs, v): return I(0x0D, rs, rt, v)
def addiu(rt, rs, v): return I(0x09, rs, rt, v)
def lw(rt, o, rs): return I(0x23, rs, rt, o)
def sw(rt, o, rs): return I(0x2B, rs, rt, o)
def bne(rs, rt, here, to): return I(0x05, rs, rt, (to - here - 4) >> 2)
def jal(t): return 0x0C000000 | ((t >> 2) & 0x3FFFFFF)
def j(t): return 0x08000000 | ((t >> 2) & 0x3FFFFFF)
def hi(a): return ((a + 0x8000) >> 16) & 0xFFFF
def lo(a): return a & 0xFFFF
NOP = 0


def stub():
    w = [lui('t0', IMAGE_AT & 0xFFFF0000), ori('t0', 't0', IMAGE_AT),       # src
         lui('t1', HIGH & 0xFFFF0000), ori('t1', 't1', HIGH),               # dst
         lui('t2', HIGH_END & 0xFFFF0000), ori('t2', 't2', HIGH_END)]       # dst end
    loop = CARRY + 4 * len(w)
    w += [lw('t3', 0, 't0'), sw('zero', 0, 't0'), addiu('t0', 't0', 4),     # copy and clear the carried word
          sw('t3', 0, 't1'), addiu('t1', 't1', 4)]
    w += [bne('t1', 't2', CARRY + 4 * len(w), loop), NOP]
    w += [lui('t0', hi(SITE_LOAD) << 16), lui('t1', jal(HIGH) & 0xFFFF0000), ori('t1', 't1', jal(HIGH)),
          sw('t1', lo(SITE_LOAD), 't0')]                                    # later calls go straight to the wrapper
    w += [addiu('sp', 'sp', -24), sw('ra', 16, 'sp'), sw('a0', 8, 'sp'), jal(FLUSH), sw('a1', 12, 'sp'),
          lw('ra', 16, 'sp'), lw('a0', 8, 'sp'), lw('a1', 12, 'sp'), j(LOAD_SHARED), addiu('sp', 'sp', 24)]
    code = struct.pack('<%dI' % len(w), *w)
    assert CARRY + len(code) <= IMAGE_AT
    return code


def image():
    out = bytearray(SIZE)
    words = [j(LOAD_SHARED), NOP, NOP, NOP,                                  # 801F8000 wrapper
             lui('t0', hi(COUNTER) << 16), lw('t1', lo(COUNTER), 't0'),     # 801F8010 per-frame hook
             NOP,                                                           # R3000 load delay slot
             addiu('t1', 't1', 1), sw('t1', lo(COUNTER), 't0'), j(FRAME_A), NOP]
    struct.pack_into('<%dI' % len(words), out, 0, *words)
    for k in range(0x40, SIZE - 0x10, 4):                                    # verifiable fill
        struct.pack_into('<I', out, k, (0xC0DE0000 ^ ((k * 0x9E3779B1) & 0xFFFFFFFF)) & 0xFFFFFFFF)
    struct.pack_into('<4I', out, SIZE - 0x10, 0, 0x31584647, 0, 0)            # counter, 'GFX1'
    return bytes(out)


def grow(bust2):
    data = bytearray(bust2)
    off, size = struct.unpack_from('<II', data, 8 + 4 * 8)
    old = bytes(data[off:off + size])
    body, bss = struct.unpack_from('<II', old, 4)
    assert old[:4] == b'DBI_' and (body, bss) == (OLD_BODY, OLD_BSS), (hex(body), hex(bss))
    new_body = IMAGE_AT + SIZE - BASE
    body_bytes = bytearray(old[12:12 + body]) + bytes(CARRY - BASE - body) + stub()
    body_bytes += bytes(IMAGE_AT - BASE - len(body_bytes)) + image()
    assert len(body_bytes) == new_body
    for site, old_word, new_word in ((SITE_LOAD, jal(LOAD_SHARED), jal(CARRY)), (SITE_FRAME, jal(FRAME_A), jal(HIGH + 0x10))):
        k = site - BASE
        assert struct.unpack_from('<I', body_bytes, k)[0] == old_word, hex(site)
        struct.pack_into('<I', body_bytes, k, new_word)
    grown = b'DBI_' + struct.pack('<II', new_body, body + bss - new_body) + bytes(body_bytes)
    assert BASE + new_body + (body + bss - new_body) == BASE + body + bss              # BSS end unchanged (0x801CC509)
    assert ((len(grown) + 2047) & ~2047) + 16 <= LOADER_FRAME - 16, 'mode loader stack frame'
    data += bytes((-len(data)) % 2048)
    struct.pack_into('<II', data, 8 + 4 * 8, len(data), len(grown))                 # entry 4 moves to the tail
    data += grown
    data += bytes((-len(data)) % 2048)
    return bytes(data), dict(old_offset=off, old_size=size, new_offset=len(bust2) + ((-len(bust2)) % 2048),
                             new_size=len(grown), new_body=new_body, new_bss=body + bss - new_body,
                             sectors=(len(grown) + 2047) // 2048)


def main(src, out):
    src, out = Path(src), Path(out)
    (out / 'files').mkdir(parents=True, exist_ok=True)
    bust2 = (src / 'files/BUST2.BIN').read_bytes()
    grown, info = grow(bust2)
    (out / 'files/BUST2.BIN').write_bytes(grown)
    xml = (src / 'BAG2CE_USA.xml').read_text()
    target = 'source="%s"' % (out / 'files' / 'BUST2.BIN')
    xml, n = re.subn(r'source="[^"]*\\files\\BUST2\.BIN"', lambda m: target, xml)
    assert n == 1
    (out / 'BAG2CE_USA.xml').write_text(xml, newline='\n')
    mk = Path(r'C:/Bust a Groove 2 CE/mkpsxiso.exe')
    subprocess.run([str(mk), '-y', '-q', '-o', str(out / 'BAG2CE_USA.bin'), '-c', str(out / 'BAG2CE_USA.cue'),
                    str(out / 'BAG2CE_USA.xml')], check=True)
    sha = hashlib.sha256((out / 'BAG2CE_USA.bin').read_bytes()).hexdigest()
    info.update(source=str(src), source_bust2_sha256=hashlib.sha256(bust2).hexdigest(),
                bust2_sha256=hashlib.sha256(grown).hexdigest(), disc_sha256=sha,
                stub=stub().hex(), high=f'{HIGH:08X}..{HIGH_END:08X}', image_sha256=hashlib.sha256(image()).hexdigest())
    (out / 'POC.json').write_text(json.dumps(info, indent=1) + '\n', newline='\n')
    print(json.dumps(info, indent=1))


if __name__ == '__main__':
    main(*sys.argv[1:3])
