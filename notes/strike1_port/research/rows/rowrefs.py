"""Find every place a module could name a row: 16-bit immediates and u16 table entries.
rowrefs.py [retail|cand] ROW...    (prints immediates with the instruction, and u16 hits that sit in a
run of >= 4 halfwords that all look like archive rows, 0..500)."""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import modules
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)
IMM_OPS = {0x08: 'addi', 0x09: 'addiu', 0x0A: 'slti', 0x0B: 'sltiu', 0x0D: 'ori', 0x0E: 'xori', 0x0C: 'andi'}

def run_len(H, i):
    lo = i
    while lo > 0 and H[lo - 1] <= 500:
        lo -= 1
    hi = i
    while hi + 1 < len(H) and H[hi + 1] <= 500:
        hi += 1
    return lo, hi

def scan(mods, rows, code_only_imm=True):
    for name, base, data in mods:
        b = base or 0
        W = struct.unpack_from(f'<{len(data) // 4}I', data)
        for i, w in enumerate(W):
            op = w >> 26
            if op in IMM_OPS and (w & 0xFFFF) in rows and (op != 0x0C):
                ins = next(md.disasm(data[4 * i:4 * i + 4], b + 4 * i), None)
                txt = f'{ins.mnemonic} {ins.op_str}' if ins else f'{w:08X}'
                print(f'IMM  {name} {b + 4 * i:08X}: {txt}')
        H = struct.unpack_from(f'<{len(data) // 2}H', data)
        for i, h in enumerate(H):
            if h in rows:
                lo, hi = run_len(H, i)
                if hi - lo + 1 >= 4:
                    ctx = H[max(lo, i - 6):min(hi, i + 6) + 1]
                    print(f'U16  {name} {b + 2 * i:08X}: {h} run {hi - lo + 1} @{b + 2 * lo:08X} ctx {list(ctx)}')

if __name__ == '__main__':
    which = sys.argv[1]
    rows = {int(x) for x in sys.argv[2:]}
    scan(modules.get(which), rows)
