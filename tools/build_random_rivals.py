"""Generate the random campaign opponents patches (Options > TWEAKS > RANDOM RIVALS / SECRET RIVALS).

Research: notes/RANDOM_OPPONENTS_RESEARCH.md. Two guarded patches:
  random_rivals.patch (exe)       new-campaign init 0x8001FE24 returns through a stub that restores the
                                  chosen route's 17 opponents from a pristine copy and, when bit 4 of
                                  0x8004F687 is set, refills the non-boss nodes at random.
  random_rivals_secret.patch      game-flow overlay #4: the node-9 secret encounter picks the route's
       (BUST2.BIN)                secret (0x8009EC70[route]) instead of secret_of[opponent], so it still
                                  works whatever node 9 was randomised to. Same result for the original table.
"""
from pathlib import Path
import struct
from build_debug_menu import Assembler

ROOT = Path(__file__).resolve().parents[1]
EXE_BASE = 0x80010000 - 0x800          # RAM address -> file offset: addr - EXE_BASE
STUB = 0x8002EDE8                      # free space in the dead exe function 0x8002EC64-0x8002EFF7
STUB_END = 0x8002EFF8
TABLE = 0x800526AC                     # 4 routes x 17 signed bytes: opponent per node
ROUTE = 0x8005FB50
TWEAK_BYTE = 0x8004F687                # bit 4 random rivals, bit 5 secret rivals (saved to card)
REMAP = 0x80052E14                     # secret 12-17 -> base character / stage (5, 2, 10, 7, 4, 8)
RAND = 0x8004B5DC                      # BIOS rand(), 0..0x7FFF
HOOK = 0x8001FEEC                      # `jr ra` of new-campaign init (delay slot pops its frame)
OVL4_FILE = 0x6F00C                    # BUST2.BIN offset of overlay #4's body (DBI_ header at 0x6F000)
OVL5_FILE = 0x7E80C                    # overlay #5 (character select), DBI_ header at 0x7E800
OVL_BASE = 0x8008F6C0
MAP_HOOK = 0x80034764                  # route map: `bnez v1, 0x80034770` before `s3 = 12`

# Node graph (overlay #4 0x8009EC80 branches): the four paths a campaign can take.
PATHS = [[0, 1, 2, 3, 4, 5, 6, 7], [0, 1, 2, 3, 4, 10, 11, 12],
         [0, 1, 2, 8, 9, 10, 11, 12], [0, 1, 2, 8, 9, 13, 14, 15, 16]]
BOSSES = {7, 12, 15, 16}               # Robo-Z x3, Pander
ORDER = [0, 1, 2, 3, 4, 8, 9, 5, 6, 10, 11, 13, 14]
POOL = [0, 1, 2, 3, 4, 5, 7, 8, 9, 10] + [12, 13, 14, 15, 16, 17]   # no Pander (6) / Robo-Z (11)


def hi(addr):
    return ((addr + 0x8000) >> 16) & 0xffff


def lo(addr):
    return (addr & 0xffff) - (0x10000 if addr & 0x8000 else 0)


def masks():
    """For each node in ORDER: bit j set if node j was filled earlier and shares a path with it."""
    out = []
    for i, node in enumerate(ORDER):
        mask = 0
        for prior in ORDER[:i]:
            if any(node in p and prior in p for p in PATHS):
                mask |= 1 << prior
        out.append(mask)
    return out


def generate(pristine):
    a = Assembler(STUB)
    a.add(f"""
 addiu sp, sp, -40
 sw ra, 36(sp)
 sw s0, 32(sp)
 sw s1, 28(sp)
 sw s2, 24(sp)
 sw s3, 20(sp)
 # s0 = live row, s1 = pristine row (route * 17).
 lui t0, {hi(ROUTE)}
 lbu t0, {lo(ROUTE)}(t0)
 nop
 sll t1, t0, 4
 addu t1, t1, t0
 la s0, {TABLE}
 addu s0, s0, t1
 la s1, pristine
 addu s1, s1, t1
 addu t2, zero, zero
 addiu t5, zero, 17
copy:
 addu t3, s1, t2
 lbu t3, 0(t3)
 addu t4, s0, t2
 sb t3, 0(t4)
 addiu t2, t2, 1
 bne t2, t5, copy
 nop
 lui t0, {hi(TWEAK_BYTE)}
 lbu t0, {lo(TWEAK_BYTE)}(t0)
 nop
 andi t1, t0, 0x10
 beq t1, zero, out
 andi t1, t0, 0x20
 beq t1, zero, sized
 addiu s2, zero, 10
 addiu s2, zero, {len(POOL)}
sized:
 addu s3, zero, zero
pick:
 # s1 = random candidate from the pool.
 jal {RAND}
 nop
 divu v0, s2
 mfhi t0
 la t1, pool
 addu t1, t1, t0
 lbu s1, 0(t1)
 la t1, order
 addu t1, t1, s3
 lbu t2, 0(t1)
 la t1, masks
 sll t3, s3, 1
 addu t1, t1, t3
 lhu t3, 0(t1)
 addu t4, zero, zero
check:
 # Retry if any earlier node on a shared path already has this character.
 andi t5, t3, 1
 beq t5, zero, next
 addu t6, s0, t4
 lbu t6, 0(t6)
 nop
 beq t6, s1, pick
 nop
next:
 srl t3, t3, 1
 bne t3, zero, check
 addiu t4, t4, 1
 addu t6, s0, t2
 sb s1, 0(t6)
 addiu s3, s3, 1
 addiu t0, zero, {len(ORDER)}
 bne s3, t0, pick
 nop
out:
 # ra first: a load's result is not visible to the very next instruction (R3000 load delay).
 lw ra, 36(sp)
 lw s3, 20(sp)
 lw s2, 24(sp)
 lw s1, 28(sp)
 lw s0, 32(sp)
 jr ra
 addiu sp, sp, 40
remap_v1:
 # Opponent byte 0x8005FB56 must hold a regular character (0-11): it picks per-opponent stage and
 # sound data. Secrets 12-17 map to their base character with the game's own table 0x80052E14.
 sltiu at, v1, 12
 bne at, zero, remap_v1_done
 lui at, {hi(REMAP)}
 addu at, at, v1
 lbu v1, {lo(REMAP) - 12}(at)
remap_v1_done:
 jr ra
 nop
remap_a0:
 sltiu at, a0, 12
 bne at, zero, remap_a0_done
 lui at, {hi(REMAP)}
 addu at, at, a0
 lbu a0, {lo(REMAP) - 12}(at)
remap_a0_done:
 jr ra
 nop
map_icon:
 # Route map: secrets 12-17 have no icon art (character select shows '?' for them too), so a
 # secret opponent uses the '?' icon (12) instead of reading past the icon table.
 beq v1, zero, map_icon_secret
 sltiu at, s3, 12
 bne at, zero, map_icon_done
 nop
map_icon_secret:
 addiu s3, zero, 12
map_icon_done:
 jr ra
 nop
""")
    data = bytearray()
    def at(label):
        a.labels[label] = STUB + 4 * len(a.lines) + len(data)
    at('masks'); data.extend(struct.pack(f'<{len(ORDER)}H', *masks()))
    at('pristine'); data.extend(pristine)
    at('pool'); data.extend(bytes(POOL))
    at('order'); data.extend(bytes(ORDER))
    while len(data) % 4: data.append(0)
    image = a.finish() + data
    assert STUB + len(image) <= STUB_END, f'stub {len(image)} bytes overflows the free space'
    return a, image


def jal(a, label):
    return struct.pack('<I', 3 << 26 | (a.labels[label] >> 2) & 0x3FFFFFF)


def remap_lines(raw, a):
    """Opponent byte 0x8005FB56 gets the base character of a secret; the dancer keeps the secret."""
    out = []
    for base, pc, want, new, note in [
            # Overlay #4 before each later match: FB56 = remap(v1), dancer word t0 = v1.
            (OVL4_FILE, 0x80096374, 0x00031E00, jal(a, 'remap_v1'), 'jal remap_v1 (was sll v1,v1,24)'),
            (OVL4_FILE, 0x80096378, 0x00031E03, struct.pack('<I', 0x00604021), 'addu t0,v1,zero (was sra v1,v1,24)'),
            (OVL4_FILE, 0x80096388, 0x00031C00, bytes(4), 'nop (was sll v1,v1,16)'),
            (OVL4_FILE, 0x8009638C, 0x00034403, bytes(4), 'nop (was sra t0,v1,16)'),
            # Overlay #5 after character select (first match): FB56 = remap(a0).
            (OVL5_FILE, 0x80091954, 0x00042600, jal(a, 'remap_a0'), 'jal remap_a0 (was sll a0,a0,24)'),
            (OVL5_FILE, 0x80091964, 0x00042603, bytes(4), 'nop (was sra a0,a0,24)')]:
        off = base + pc - OVL_BASE
        old = raw[off:off + 4]
        assert old == struct.pack('<I', want), hex(pc)
        out.append(f'@0x{off:X}: {old.hex(" ")} -> {new.hex(" ")} ; {pc:08X} {note}\n')
    return out


def main():
    exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    raw = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    pristine = exe[TABLE - EXE_BASE:TABLE - EXE_BASE + 68]
    assert pristine[:3] == bytes([2, 1, 8]) and all(pristine[17 * r + 16] == 6 for r in range(4))
    assert set(BOSSES).isdisjoint(ORDER) and all(pristine[17 * r + n] == 11 for r in range(4) for n in (7, 12, 15))
    # Worst-case conflicts must leave a choice in the 10-character pool.
    assert max(bin(m).count('1') for m in masks()) < 10
    a, image = generate(pristine)

    lines = ['# name: Random rivals (campaign opponents)', '# region: USA', '# file: SLUS_011.59',
             '# description: New-campaign init 0x8001FE24 returns through a stub at 0x8002EDE8 that copies the chosen',
             '#  route\'s 17 opponents (table 0x800526AC, route byte 0x8005FB50) back from a pristine copy, then, if bit 4 of',
             '#  0x8004F687 is set (Options > TWEAKS > RANDOM RIVALS), refills nodes 0-6, 8-11, 13-14 with BIOS rand()',
             '#  picks, never repeating a character on any path. Bosses (nodes 7/12/15 Robo-Z, 16 Pander) are kept.',
             '#  Pool: the 10 regular non-boss characters, plus secrets 12-17 when bit 5 is set (SECRET RIVALS).',
             '#  Generated by tools/build_random_rivals.py; see notes/RANDOM_OPPONENTS_RESEARCH.md.',
             '# tested: see notes/RANDOM_OPPONENTS_RESEARCH.md.']
    for p in range(0, len(image), 4):
        addr = STUB + p
        old = exe[addr - EXE_BASE:addr - EXE_BASE + 4]
        lines.append(f'{addr:08X}: {old.hex(" ")} -> {image[p:p+4].hex(" ")}')
    old = exe[HOOK - EXE_BASE:HOOK - EXE_BASE + 4]
    assert old == struct.pack('<I', 0x03E00008)
    new = struct.pack('<I', 2 << 26 | (STUB >> 2) & 0x3FFFFFF)
    lines.append(f'{HOOK:08X}: {old.hex(" ")} -> {new.hex(" ")}    ; j 0x{STUB:08x} (was jr ra)')
    for addr, want, new, note in [(MAP_HOOK, 0x14600002, jal(a, 'map_icon'), 'jal map_icon (was bnez v1)'),
                                  (MAP_HOOK + 8, 0x2413000C, bytes(4), 'nop (was s3 = 12)')]:
        old = exe[addr - EXE_BASE:addr - EXE_BASE + 4]
        assert old == struct.pack('<I', want)
        lines.append(f'{addr:08X}: {old.hex(" ")} -> {new.hex(" ")}    ; {note}')
    (ROOT / 'patches/random_rivals.patch').write_text('\n'.join(lines) + '\n', encoding='utf-8')

    # Overlay #4 0x800963BC: lui v0,0x800a / addiu v0,-0x138c / addu v0,t0,v0 / lb v1,0(v0) / nop / sw v1,0(t1)
    pc = 0x800963BC
    off = OVL4_FILE + pc - OVL_BASE
    assert raw[0x6F000:0x6F004] == b'DBI_'
    old = raw[off:off + 24]
    assert old == bytes.fromhex('0a80023c 74ec4224 21100201 00004380 00000000 000023ad')
    # t3 = 0x80060000 here (set at 0x80096330, used again at 0x800963D4).
    new = b''.join(struct.pack('<I', w) for w in [
        0x8162FB50,   # lb    v0, -0x4b0(t3)      route
        0x3C03800A,   # lui   v1, 0x800a
        0x00621821,   # addu  v1, v1, v0
        0x8063EC70,   # lb    v1, -0x1390(v1)     0x8009EC70[route]
        0x00000000,   # nop
        0xAD230000])  # sw    v1, 0(t1)
    (ROOT / 'patches/random_rivals_secret.patch').write_text(
        '# name: Random rivals: overlay hooks\n# region: USA\n# file: BUST2.BIN\n'
        '# description: Game-flow overlay #4 0x800963BC: when node 9 is a secret encounter (state >= 2), the opponent\n'
        '#  was secret_of[opponent] (0x8009EC74, FF for most characters). It now is the route\'s secret 0x8009EC70[route],\n'
        '#  the same value for the original table, so a randomised node 9 cannot give an invalid character.\n'
        '#  Overlay #4 0x80096374 and overlay #5 0x80091954: the opponent byte 0x8005FB56 gets the base character of a\n'
        '#  secret (exe helpers in random_rivals.patch); the dancer keeps the secret, as in the original node-9\n'
        '#  encounter. A secret ID in FB56 made the match loader fail (SystemError from the VAB transfer).\n'
        '# tested: see notes/RANDOM_OPPONENTS_RESEARCH.md.\n'
        f'@0x{off:X}: {old.hex(" ")} -> {new.hex(" ")} ; 800963BC route secret lookup\n'
        + ''.join(remap_lines(raw, a)), encoding='utf-8')
    print(f'Random rivals: stub {len(image)} / {STUB_END - STUB} bytes; generated two guarded patches.')


if __name__ == '__main__':
    main()
