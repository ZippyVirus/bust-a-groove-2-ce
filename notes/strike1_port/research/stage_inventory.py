"""Inventory of BAG1 Strike's stage (ST_STRI.DFS, BAG1 stage/song id 1) in both regions: children,
JP-vs-USA child equality, DBI layout, entries from each exe's stage tables, every indirect jump and
every exe call. Writes stage_body_usa.asm / stage_body_jp.asm next to this script.
Run: python notes/strike1_port/research/stage_inventory.py"""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
import capstone
OLD = 0x801E17B0
BASES = {'usa': 0x801E17B0, 'jp': 0x801DCDF8}   # USA exe 800120A4, JP exe 80010D30
SRC = {'usa': (ROOT/'extracted/BAG1_USA/STAGEE/ST_STRI.DFS', ROOT/'extracted/BAG1_USA/SCUS_942.63'),
       'jp': (ROOT/'extracted/BAG1_JPN/STAGE/ST_STRI.DFS', ROOT/'extracted/BAG1_JPN/SLPS_012.32')}
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)


def kids(region):
    return f.kids(SRC[region][0].read_bytes())


def exe(region):
    return SRC[region][1].read_bytes()[0x800:]


def body(region):
    d = kids(region)[0]; size, bss = struct.unpack_from('<II', d, 4)
    return d[12:12+size], size, bss


def pointers_into(region, lo, hi):
    e = exe(region)
    return [(0x80010000+i, struct.unpack_from('<I', e, i)[0]) for i in range(0, len(e)-3, 4)
            if lo <= struct.unpack_from('<I', e, i)[0] < hi]


if __name__ == '__main__':
    ku, kj = kids('usa'), kids('jp')
    for i, (a, b) in enumerate(zip(ku, kj)):
        print(i, len(a), len(b), a[:4].hex(), 'same' if a == b else 'DIFFERS')
    for region in ('usa', 'jp'):
        b, size, bss = body(region); OLD = BASES[region]
        print(region, 'base', hex(OLD), 'DBI size', hex(size), 'bss', hex(bss), 'end', hex(OLD+size+bss))
        for at, v in pointers_into(region, OLD, OLD+size):
            print(f'  exe {at:08X} -> {v:08X}')
        out = []; calls = {}
        bb = b+bytes(-len(b) % 4)
        for i in range(0, len(bb), 4):
            a = OLD+i; v = struct.unpack_from('<I', bb, i)[0]
            ins = list(md.disasm(bb[i:i+4], a))
            t = f'{ins[0].mnemonic} {ins[0].op_str}' if ins else f'.word 0x{v:08X}'
            out.append(f'{a:08X} {v:08X}  {t}')
            if v >> 26 == 0 and v & 63 in (8, 9) and (v >> 21) & 31 != 31:
                print('  indirect', hex(a), t)
            if v >> 26 in (2, 3):
                tg = 0x80000000 | (v & 0x3FFFFFF) << 2
                if not OLD <= tg < OLD+size+bss:
                    calls.setdefault(tg, []).append(a)
        (Path(__file__).parent/f'stage_body_{region}.asm').write_text('\n'.join(out)+'\n')
        for tg, s in sorted(calls.items()):
            print(f'  exe call {tg:08X} x{len(s)} {[hex(x) for x in s[:3]]}')
