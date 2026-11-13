"""Annotated listing of a BAG1 character overlay (DBI_ child 3 of a P_xxxx1.DFS).

    python lst.py DFS BASE OUT [EXE]

Marks function starts (after `jr ra` + delay slot and every jal/table target), resolves lui/addiu|load|store pairs
and jal targets. Read-only research helper (Hiro (1G) port, 2026-11-13)."""
import struct
import sys
import capstone

md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
md.detail = True


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]


def main():
    dfs, base, out = sys.argv[1], int(sys.argv[2], 16), sys.argv[3]
    raw = open(dfs, 'rb').read()
    d = raw if raw[:4] == b'DBI_' else kids(raw)[3]
    size = struct.unpack_from('<I', d, 4)[0]
    body = d[12:12 + size] + b'\0' * 4
    starts = set()
    for o in range(0, size - 3, 4):
        w = struct.unpack_from('<I', body, o)[0]
        if w >> 26 == 3:
            t = (w & 0x3FFFFFF) << 2 | 0x80000000
            if base <= t < base + size:
                starts.add(t)
        if base <= w < base + size and w & 3 == 0:
            starts.add(w)
    lines = []
    hi = {}
    for o in range(0, size - 3, 4):
        a = base + o
        w = struct.unpack_from('<I', body, o)[0]
        L = list(md.disasm(body[o:o + 4], a))
        text = f'{L[0].mnemonic} {L[0].op_str}' if L else f'.word {w:08x}'
        note = ''
        if L:
            i = L[0]
            if i.mnemonic == 'lui':
                hi[i.operands[0].reg] = i.operands[1].imm << 16
            elif len(i.operands) >= 2:
                ops = i.operands
                if ops[-1].type == capstone.mips.MIPS_OP_MEM and ops[-1].mem.base in hi:
                    note = f'; -> {(hi[ops[-1].mem.base] + ops[-1].mem.disp) & 0xFFFFFFFF:08X}'
                elif i.mnemonic in ('addiu', 'ori') and len(ops) == 3 and ops[1].reg in hi:
                    imm = ops[2].imm & 0xFFFF if i.mnemonic == 'ori' else ops[2].imm
                    note = f'; = {(hi[ops[1].reg] + imm) & 0xFFFFFFFF:08X}'
            if i.mnemonic in ('jal', 'j'):
                t = i.operands[0].imm
                note = '; ' + ('overlay' if base <= t < base + size else 'EXE')
        if a in starts:
            lines.append(f'\n{a:08X} <fn>')
        lines.append(f'{a:08X}  {w:08x}  {text}  {note}')
    open(out, 'w').write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
