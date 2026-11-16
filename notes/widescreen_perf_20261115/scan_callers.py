"""Who calls the mesh draw (80029588), Stage_DrawNode (80029DBC) and Stage_DrawNodeList (80029F04)? Scans the executable
and every code item (DBI_) of a BUST2.BIN for jal words, and for Mesh_Draw shows how each caller sets a2 (the third
argument, which the retail routine never reads and which now carries "no renderers" as -1).
usage: scan_callers.py <SLUS_011.59> <BUST2.BIN>"""
import sys, struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2gltf as G
import capstone
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
TARGETS = {0x80029588: 'Mesh_Draw', 0x80029DBC: 'Stage_DrawNode', 0x80029F04: 'Stage_DrawNodeList'}
JAL = {0x0C000000 | (a >> 2) & 0x3FFFFFF: n for a, n in TARGETS.items()}


def dis(w, a=0):
    i = list(md.disasm(struct.pack('<I', w), a))
    return f'{i[0].mnemonic} {i[0].op_str}' if i else f'.word {w:08x}'


def scan(name, body, base=None):
    words = struct.unpack(f'<{len(body) // 4}I', body[:len(body) // 4 * 4])
    for k, w in enumerate(words):
        if w in JAL:
            where = f'{base + 4 * k:08X}' if base is not None else f'+{4 * k:05X}'
            line = f'{name:14} {where} jal {JAL[w]}'
            if JAL[w] == 'Mesh_Draw':
                # last writer of a2 (register 6) in the 14 instructions before, or the delay slot
                sets = []
                for j in list(range(max(0, k - 14), k)) + [k + 1]:
                    x = words[j]; op = x >> 26
                    rt, rd = (x >> 16) & 31, (x >> 11) & 31
                    if (op == 0 and rd == 6 and x & 63 not in (8, 9)) or (op in (8, 9, 10, 11, 12, 13, 14, 15, 32, 33, 35, 36, 37) and rt == 6):
                        sets.append(dis(x))
                line += '   a2: ' + (sets[-1] if sets else '?')
            print(line)


exe = open(sys.argv[1], 'rb').read()
scan('EXE', exe[0x800:], 0x80010000)
rows = []; G.inv.walk(open(sys.argv[2], 'rb').read(), '', rows)
for p, k, s, b in rows:
    if b is not None and k == 'DBI_':
        scan(p, b[12:] if len(b) > 12 else b)
