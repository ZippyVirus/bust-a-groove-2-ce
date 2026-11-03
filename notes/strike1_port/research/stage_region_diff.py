"""Semantic JP-vs-USA comparison of Strike's stage code (ST_STRI child 0, the only child that differs).
JP loads stages at 801DCDF8 (JP exe 80010D30), USA at 801E17B0 (USA exe 800120A4). Each instruction is
canonicalised: in-body j/jal targets -> body offsets, exe j/jal targets -> 'EXE', lui/lo immediates ->
masked; then a difflib opcode diff lists the real differences.
Run: python notes/strike1_port/research/stage_region_diff.py"""
import difflib, struct, sys
from pathlib import Path
import importlib.util
_spec = importlib.util.spec_from_file_location('strike1_stage_inventory', Path(__file__).resolve().parent/'stage_inventory.py')
inv = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(inv)
import capstone
BASES = {'usa': 0x801E17B0, 'jp': 0x801DCDF8}
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)


def canon(region):
    b, size, bss = inv.body(region); base = BASES[region]
    b = b+bytes(-len(b) % 4)
    out = []
    for i in range(0, len(b), 4):
        w = struct.unpack_from('<I', b, i)[0]; op = w >> 26
        if op in (2, 3):
            t = 0x80000000 | (w & 0x3FFFFFF) << 2
            k = f'{op}:+{t-base:#x}' if base <= t < base+size+bss else f'{op}:EXE'
        elif op == 15:
            k = f'lui r{(w >> 16) & 31}'
        elif op in (9, 13, 32, 33, 35, 36, 37, 40, 41, 43) and (w & 0xFFFF) and ((w >> 21) & 31) not in (0, 29, 30):
            k = f'{w & 0xFFFF0000:08X}~'          # lo part of a possible address, base not zero/sp
        else:
            k = f'{w:08X}'
        out.append(k)
    return out, b, base


def dis(b, base, i):
    v = b[4*i:4*i+4]
    ins = list(md.disasm(v, base+4*i))
    return f'{base+4*i:08X} {struct.unpack("<I", v)[0]:08X} ' + (f'{ins[0].mnemonic} {ins[0].op_str}' if ins else '.word')


if __name__ == '__main__':
    (cu, bu, su), (cj, bj, sj) = canon('usa'), canon('jp')
    sm = difflib.SequenceMatcher(None, cu, cj, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            print(f'equal usa +{4*i1:#x}..+{4*i2:#x}  jp +{4*j1:#x}..+{4*j2:#x}  ({i2-i1} words)')
            continue
        print(f'--- {tag} usa +{4*i1:#x}..+{4*i2:#x} jp +{4*j1:#x}..+{4*j2:#x}')
        for i in range(i1, i2): print('  U', dis(bu, su, i))
        for j in range(j1, j2): print('  J', dis(bj, sj, j))
