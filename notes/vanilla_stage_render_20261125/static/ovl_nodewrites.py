"""List Shorty overlay (entry 242/0) stores into the stage record's per-node arrays (retail bytes).
stage = *(8008A2C8); +0x10 s16 per-node OT bias, +0x14 u8 per-node draw flag. Prints routine, node index, value."""
import re, sys
L = open(sys.argv[1]).read().splitlines()
func = None; cur = {}
rows = []
for i, l in enumerate(L):
    if re.search(r'addiu\s+sp, sp, -0x', l): func = l[:8]
    m = re.search(r'lw\s+(\w+), (0x10|0x14)\((\w+)\)', l)
    if m:
        # accept if the base register was loaded from 8008A2C8 in the previous 4 lines
        if any(re.search(r'lw\s+%s, -0x5d38' % m.group(3), L[k]) for k in range(max(0, i - 4), i)):
            cur[m.group(1)] = m.group(2)
            continue
    m = re.search(r'\b(sb|sh)\s+(\w+), (0x[0-9a-f]+|\d+)\((\w+)\)', l)
    if m and m.group(4) in cur:
        arr = 'flag' if cur[m.group(4)] == '0x14' else 'otbias'
        off = int(m.group(3), 0); idx = off if arr == 'flag' else off // 2
        rows.append((func, l[:8], arr, idx, m.group(2)))
    for r in list(cur):
        if re.match(r'.{19}\S+\s+%s,' % r, l) and not re.search(r'\b(sb|sh|sw)\b', l): del cur[r]
for r in rows: print('%s %s %-6s node %2d <- %s' % r)
