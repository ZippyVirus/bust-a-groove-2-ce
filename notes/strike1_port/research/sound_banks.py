"""Sound banks of BAG1 Strike's stage (ST_STRI child 1, identical in JP and USA) vs BAG2 Heat's stage (row 234 child 1), and every
sound id his stage code passes to the BAG1 fixed-slot SFX routine 80034F40.
Run: python notes/strike1_port/research/sound_banks.py"""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
import build_frida_stage as bfs

u32 = lambda b, o: struct.unpack_from('<I', b, o)[0]


def ids(blob):
    n = u32(blob, 4); k = n//3
    offs = struct.unpack_from(f'<{n}I', blob, 8)
    out = []
    for i in range(k):
        t = offs[2*k+i]
        out.append([struct.unpack_from('<H', blob, t+4+8*j)[0] for j in range(u32(blob, t))])
    return out


if __name__ == '__main__':
    mine = f.kids((f.BAG1/'STAGEE/ST_STRI.DFS').read_bytes())
    heat2 = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    for name, blob in (('BAG1 ST_STRI', mine[1]), ('BAG2 Heat row 234', heat2[1])):
        print(name, len(blob), [[hex(x) for x in b] for b in ids(blob)])
    body = mine[0][12:]
    for i in range(0, len(body)-4, 4):
        w = u32(body, i)
        if w >> 26 in (9, 13) and 0x3000 <= (w & 0xFFFF) < 0x5000:
            print(f'{0x801E17B0+i:08X} {w:08X} imm {w & 0xFFFF:#x}')
