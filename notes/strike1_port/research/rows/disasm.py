"""Disassemble a range: disasm.py {retail|cand} START END  (Main Executable)."""
import sys
from pathlib import Path
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
ROOT = Path(__file__).resolve().parents[4]
EXE = {'retail': ROOT / 'extracted/USA/SLUS_011.59', 'cand': ROOT / 'BAG2_build/candidate/files/SLUS_011.59', 'prelink': ROOT / 'BAG2_build/candidate/prelink/SLUS_011.59'}
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)

def dis(code, base, start, end):
    for a in range(start, end, 4):
        w = code[a - base:a - base + 4]
        i = next(md.disasm(w, a), None)
        print(f'{a:08X}  ' + (f'{i.mnemonic:8} {i.op_str}' if i else f'.word {int.from_bytes(w, "little"):08X}'))

if __name__ == '__main__':
    b = EXE[sys.argv[1]].read_bytes()[0x800:]
    dis(b, 0x80010000, int(sys.argv[2], 16), int(sys.argv[3], 16))
