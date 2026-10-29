"""EXPERIMENT (frida): Frida as a CPU opponent in the 1P campaign + in the RANDOM RIVALS pool.

Design (static analysis, see report):
  * Route-table value 19 (FRIDA) means "Frida": Heat's id 0 with costume 2. 19 is never a real id in
    0x800526AC (0-17 only) and is the id the roster research reserved for her.
  * The value never reaches the opponent byte 0x8005FB56 or survives into the match:
      ovl#5 0x80091954 / ovl#4 0x80096374 call fr_remap_a0 / fr_remap_v1 (19 -> 0, else the CE remap helper),
      so FB56 = 0 (Heat's stage / 12-entry tables). The CE delay slot `addu t0, v1, zero` still gives the dancer
      word FB90[cpu] the raw 19.
      The mirror rule (ovl#4 0x800963D4) never matches 19, so it takes its "costume 0" branch at 0x80096434;
      that branch now calls frida_cpu, which stores costume 0 as before and, if FB90[cpu] == 19, writes
      FB90[cpu] = 0 and FB58[cpu] = 2. The campaign packer (ovl#4 0x80096504, costume << 5 after frida_slot)
      then gives 0x8008A319 (or A318 if the human is P2) = 0x40 -> entries 36/37/39, Frida helpers, etc.
  * Pool: the random_rivals stub's pool gains 19 after the 10 regular characters (pool sizes 10/16 -> 11/17);
    data block size is unchanged (pool +1 byte uses the old 1-byte pad), `order` moves by one byte.
  * Map: CE map_icon already turns any value >= 12 into the "?" icon, so 19 needs nothing.

Code space: 0x800187B0-0x80018998 (488 B dead exe function; proven unreferenced below). Uses FREE..+0x60.

Run:  python tools/build_frida_cpu.py [--pool regular|secret]   (ce_build.py --experiment community runs it)
Writes patches/experimental/frida_cpu/frida_cpu_exe.patch and frida_cpu_bin.patch, applies them in memory on top of
patches/*.patch + experimental/frida + experimental/frida_select (BUST2.BIN = generated frida_model) to check the
guards, and prints listings.
"""
import argparse, os, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools' / 'frida_assets'))
import build as B                      # tools/build.py: parse_patch / exe_offset
import build_random_rivals as RR       # CE stub generator (pool/order layout, helper labels)
from build_debug_menu import Assembler
import capstone

EXE_BASE = 0x80010000 - 0x800
OVL_BASE = 0x8008F6C0
OVL_BODY = {4: 0x6F00C, 5: 0x7E80C}
FRIDA = 19                             # route-table marker
FREE, FREE_END = 0x800187B0, 0x80018998
GEN_BIN = ROOT / 'BAG2_build/generated/frida_model/BUST2.BIN'
PATCH_DIRS = [ROOT / 'patches', ROOT / 'patches/experimental/frida', ROOT / 'patches/experimental/frida_select']

md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)


def w32(b, off): return struct.unpack_from('<I', b, off)[0]
def ins(w): return struct.pack('<I', w)
def J(op, t): return ins(op << 26 | (t >> 2) & 0x3FFFFFF)


def apply(files, patch_list):
    """Re-implementation of build.apply_patches on in-memory images. files: {name: bytearray}."""
    for path, meta, lines in patch_list:
        data = files[meta['file']]
        for n, raw_off, addr, old, new in lines:
            off = addr if raw_off else B.exe_offset(data, addr)
            if bytes(data[off:off + len(old)]) != old:
                raise SystemExit(f'GUARD FAIL {os.path.basename(path)}:{n} at {addr:X}: '
                                 f'expected {old.hex(" ")} found {data[off:off + len(old)].hex(" ")}')
            data[off:off + len(new)] = new


def load_patches(dirs):
    out = []
    for d in dirs:
        for fn in sorted(os.listdir(d)):
            if fn.endswith('.patch'):
                meta, lines = B.parse_patch(str(d / fn))
                out.append((str(d / fn), meta, lines))
    return out


def base_images():
    files = {'SLUS_011.59': bytearray((ROOT / 'extracted/USA/SLUS_011.59').read_bytes()),
             'BUST2.BIN': bytearray(GEN_BIN.read_bytes())}
    apply(files, load_patches(PATCH_DIRS))
    return files


# ------------------------------------------------------------------ dead-code proof for FREE..FREE_END
def dbi_blobs(binary):
    out = []
    def walk(b):
        if b[:4] == b'DFS_':
            for i in range(struct.unpack_from('<I', b, 4)[0]):
                o, s = struct.unpack_from('<II', b, 8 + 8 * i); walk(b[o:o + s])
        elif b[:4] == b'DBI_':
            out.append(b[12:12 + struct.unpack_from('<I', b, 4)[0]])
    for i in range(struct.unpack_from('<I', binary, 4)[0]):
        o, s = struct.unpack_from('<II', binary, 8 + 8 * i); walk(binary[o:o + s])
    return out


def prove_dead(exe, binary, lo, hi):
    """No jal/j target, data word, lui+addiu/ori pair or (exe) branch from outside points into [lo, hi)."""
    hits = []
    text = exe[0x800:]
    blobs = [('exe', 0x80010000, text)] + [('dbi', None, b) for b in dbi_blobs(binary)]
    for kind, base, b in blobs:
        lui = {}
        for off in range(0, len(b) - 3, 4):
            if base is not None and lo <= base + off < hi:
                continue                                  # the function itself
            w = w32(b, off); op = w >> 26
            if op in (2, 3) and lo <= (0x80000000 | (w & 0x3FFFFFF) << 2) < hi: hits.append((kind, off, 'j/jal'))
            if lo <= w < hi: hits.append((kind, off, 'word'))
            rs, rt, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            if op == 15: lui[rt] = (imm << 16, off)
            elif op in (9, 13) and rs in lui and off - lui[rs][1] < 64:
                v = (lui[rs][0] + (imm if op == 13 else imm - (0x10000 if imm & 0x8000 else 0))) & 0xFFFFFFFF
                if lo <= v < hi: hits.append((kind, off, 'lui pair'))
            if base is not None and (op in (4, 5, 6, 7) or op == 1):
                t = base + off + 4 + 4 * (imm - (0x10000 if imm & 0x8000 else 0))
                if lo <= t < hi: hits.append((kind, off, 'branch'))
    return hits


# ------------------------------------------------------------------ new code
def helpers(ce):
    a = Assembler(FREE)
    a.add(f"""
fr_remap_v1:              # ovl#4 0x80096374 (delay slot already copied raw v1 to t0 = dancer word)
 addiu at, zero, {FRIDA}
 beq v1, at, fr_v1_frida
 nop
 j {ce['remap_v1']}       # CE helper: secrets 12-17 -> base character
 nop
fr_v1_frida:
 jr ra
 addu v1, zero, zero      # FB56 = 0: Heat's stage and 12-entry opponent tables
fr_remap_a0:              # ovl#5 0x80091954 (character-select preset of FB56)
 addiu at, zero, {FRIDA}
 beq a0, at, fr_a0_frida
 nop
 j {ce['remap_a0']}
 nop
fr_a0_frida:
 jr ra
 addu a0, zero, zero
frida_cpu:                # ovl#4 0x80096434, mirror rule's no-match branch. v0 = 0x80060000 + -0x4a8 done in
 addu v0, a2, v0          # the delay slot; a2 = CPU side, t2 = 0x8005FB90 (dancer words)
 sb zero, 0(v0)           # original: FB58[cpu] = 0
 sll t4, a2, 2
 addu t4, t4, t2
 lw t5, 0(t4)
 addiu t6, zero, {FRIDA}
 bne t5, t6, frida_cpu_done
 addiu t6, zero, 2
 sw zero, 0(t4)           # FB90[cpu] = 0 (Heat's id: commands, overlay functions, voice ...)
 sb t6, 0(v0)             # FB58[cpu] = 2 (Frida's costume row: entries 34/36, 37, 38/39, HUD, VS name)
frida_cpu_done:
 jr ra
 nop
""")
    code = a.finish()
    assert FREE + len(code) <= FREE_END
    return code, a.labels


def stub_with_frida(pristine, where):
    """Regenerate the CE random-rivals stub with 19 in the pool; return (image, labels)."""
    pool = [0, 1, 2, 3, 4, 5, 7, 8, 9, 10] + ([FRIDA] if where == 'regular' else []) + [12, 13, 14, 15, 16, 17] \
        + ([FRIDA] if where == 'secret' else [])
    RR.POOL = pool
    a, image = RR.generate(pristine)
    image = bytearray(image)
    if where == 'regular':                       # regular-pool size 10 -> 11 (literal in the generator's asm)
        hits = [i for i in range(0, len(image), 4) if w32(image, i) == 0x2412000A]
        assert len(hits) == 1
        struct.pack_into('<I', image, hits[0], 0x2412000B)
    return bytes(image), a.labels


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pool', choices=('regular', 'secret'), default='regular',
                    help='regular: Frida is in RANDOM RIVALS pool; secret: only with SECRET RIVALS')
    args = ap.parse_args()
    orig_exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    files = base_images()
    exe, binary = files['SLUS_011.59'], files['BUST2.BIN']

    # 1) free space: unchanged by every applied patch, and unreferenced
    assert exe[FREE - EXE_BASE:FREE_END - EXE_BASE] == orig_exe[FREE - EXE_BASE:FREE_END - EXE_BASE], 'FREE used'
    hits = prove_dead(bytes(exe), bytes(binary), FREE, FREE_END)
    assert not hits, hits
    hits_orig = prove_dead(orig_exe, (ROOT / 'extracted/USA/BUST2.BIN').read_bytes(), FREE, FREE_END)
    assert not hits_orig, hits_orig

    # 2) CE stub: regenerate the original (to get the labels) and check it is what the base image holds
    pristine = orig_exe[RR.TABLE - EXE_BASE:RR.TABLE - EXE_BASE + 68]
    RR.POOL = [0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 15, 16, 17]
    ce_a, ce_img = RR.generate(pristine)
    assert bytes(exe[RR.STUB - EXE_BASE:RR.STUB - EXE_BASE + len(ce_img)]) == ce_img, 'CE stub differs from generator'
    new_img, new_labels = stub_with_frida(pristine, args.pool)
    assert len(new_img) == len(ce_img)
    for k in ('remap_v1', 'remap_a0', 'map_icon', 'masks', 'pristine'):
        assert new_labels[k] == ce_a.labels[k], k          # helpers the CE patches call did not move

    code, L = helpers(ce_a.labels)

    exe_lines, bin_lines = [], []
    def put_exe(addr, new, note):
        off = addr - EXE_BASE; old = bytes(exe[off:off + len(new)])
        if old != new:
            exe_lines.append(f'{addr:08X}: {old.hex(" ")} -> {new.hex(" ")}    ; {note}')
    def put_ovl(n, addr, new, note, expect=None):
        off = OVL_BODY[n] + addr - OVL_BASE; old = bytes(binary[off:off + len(new)])
        if expect is not None: assert old == expect, (hex(addr), old.hex(), expect.hex())
        bin_lines.append(f'@0x{off:X}: {old.hex(" ")} -> {new.hex(" ")} ; ovl#{n} {addr:08X} {note}')

    for p in range(0, len(code), 4):
        put_exe(FREE + p, code[p:p + 4], 'Frida CPU helpers' if p == 0 else '')
    for p in range(0, len(new_img), 4):
        put_exe(RR.STUB + p, new_img[p:p + 4], f'random rivals stub: pool with Frida ({args.pool})')
    # ovl#4: FB56 remap + post-mirror costume fix
    put_ovl(4, 0x80096374, J(3, L['fr_remap_v1']), 'jal fr_remap_v1 (was jal remap_v1)',
            expect=J(3, ce_a.labels['remap_v1']))
    put_ovl(4, 0x80096434, J(3, L['frida_cpu']), 'jal frida_cpu (was addiu v0, v0, -0x4a8)', expect=ins(0x2442FB58))
    put_ovl(4, 0x80096438, ins(0x2442FB58), 'delay: addiu v0, v0, -0x4a8 (was addu v0, a2, v0)',
            expect=ins(0x00C21021))
    put_ovl(4, 0x8009643C, ins(0), 'nop (was sb zero, 0(v0); done in frida_cpu)', expect=ins(0xA0400000))
    # ovl#5: FB56 preset
    put_ovl(5, 0x80091954, J(3, L['fr_remap_a0']), 'jal fr_remap_a0 (was jal remap_a0)',
            expect=J(3, ce_a.labels['remap_a0']))

    out = ROOT / 'patches/experimental/frida_cpu'
    out.mkdir(parents=True, exist_ok=True)
    head = lambda f, what: [f'# name: EXPERIMENT Frida CPU opponent ({what})', '# region: USA', f'# file: {f}',
                            '# description: Route value 19 = Frida (id 0, costume 2) as a campaign CPU opponent and in',
                            f'#  the RANDOM RIVALS pool ({args.pool}). Generated by tools/build_frida_cpu.py.',
                            '# tested: see notes/FRIDA_PORT_RESEARCH.md section 11']
    (out / 'frida_cpu_exe.patch').write_text('\n'.join(head('SLUS_011.59', 'exe') + exe_lines) + '\n')
    (out / 'frida_cpu_bin.patch').write_text('\n'.join(head('BUST2.BIN', 'overlays') + bin_lines) + '\n')

    # 3) guards: apply on top of the base images
    apply(files, load_patches([out]))
    print(f'pool: {RR.POOL}  ({args.pool}); stub {len(new_img)} B (unchanged size)')
    print(f'helpers {FREE:08X}-{FREE + len(code):08X} ({len(code)} of {FREE_END - FREE} B); '
          f'{len(exe_lines)} exe / {len(bin_lines)} BIN lines; guards OK on top of CE + frida + frida_select')
    for a in range(FREE, FREE + len(code), 4):
        w = w32(exe, a - EXE_BASE); r = list(md.disasm(ins(w), a))
        lab = [k for k, v in L.items() if v == a]
        print(f'{a:08X}: {w:08X}  {r[0].mnemonic:7} {r[0].op_str}' + (f'   <{lab[0]}>' if lab else ''))
    for n, a, k in ((4, 0x80096370, 8), (4, 0x80096430, 6), (5, 0x80091950, 6)):
        off = OVL_BODY[n] + a - OVL_BASE
        for i in range(k):
            w = w32(binary, off + 4 * i); r = list(md.disasm(ins(w), a + 4 * i))
            print(f'ovl{n} {a + 4 * i:08X}: {r[0].mnemonic:7} {r[0].op_str}')
    print('pool bytes in image:', bytes(exe[new_labels['pool'] - EXE_BASE:new_labels['pool'] - EXE_BASE + len(RR.POOL)]).hex(' '),
          ' order @', hex(new_labels['order']))


if __name__ == '__main__':
    main()
