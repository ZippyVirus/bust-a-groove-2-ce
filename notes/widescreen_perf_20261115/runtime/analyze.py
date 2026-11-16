"""Per-function instruction counts from a DuckStation trace of one frame (profile.py).
usage: analyze.py trace_<tag>.txt [top N]     names: the executable's context packs (primary checkout) where known."""
import sys, re, json, collections, glob
from pathlib import Path
names = {}
for f in glob.glob('C:/Bust a Groove 2 CE/notes/context_packs/8*.md'):
    with open(f, encoding='utf-8') as h:
        m = re.match(r'# 0x(\w+) (\S+)', h.readline())
        if m: names[int(m.group(1), 16)] = m.group(2)
EXTRA = {0x800299B0: 'CE_MeshBoxCull', 0x80000080: 'exception vector'}
names.update(EXTRA)
starts = set(names)
self_n = collections.Counter(); incl = collections.Counter(); calls = collections.Counter()
stack = []          # [function start, instruction count at entry]
total = 0; cur = None; pending = None      # pending: ('call', target) or ('ret',) applied after the delay slot
prev_pc = None
top = int(sys.argv[2]) if len(sys.argv) > 2 else 45
under = int(sys.argv[3], 16) if len(sys.argv) > 3 else None      # also: self counts inside this function's calls
sub = collections.Counter()
with open(sys.argv[1], 'r', errors='replace') as h:
    for line in h:
        if len(line) < 19 or line[8] != ':': continue
        try:
            pc = int(line[:8], 16); w = int(line[10:18], 16)
        except ValueError:
            continue
        if pc == 0x8001EA3C and total: break          # the next frame's start
        total += 1
        if cur is None: cur = pc; stack.append([cur, 0])
        if prev_pc is not None and pc != prev_pc + 4 and pending is None and (pc & 0xFFFFFF00) == 0x80000000 | (pc & 0x1FFFFF00) == 0x00000000:
            pass
        # interrupt/exception entry: execution jumps to the vector without a branch
        if pc == 0x80000080 and (prev_pc is None or prev_pc != 0x8000007C):
            stack.append([0x80000080, total]); cur = 0x80000080; calls[cur] += 1
        if under is not None and any(f[0] == under for f in stack): sub[cur] += 1
        if pending:
            kind = pending
            pending = None
            self_n[cur] += 1
            if kind[0] == 'call':
                cur = kind[1]; starts.add(cur); stack.append([cur, total]); calls[cur] += 1
            elif kind[0] == 'ret' and len(stack) > 1:
                f, t0 = stack.pop()
                if not any(s[0] == f for s in stack): incl[f] += total - t0
                cur = stack[-1][0]
            prev_pc = pc
            continue
        self_n[cur] += 1
        op = w >> 26; fn = w & 63
        if op == 3:
            pending = ('call', (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2)
        elif op == 0 and fn == 9:
            m = re.search(r'jalr \w+, (\w+)|jalr (\w+)', line)
            mt = re.search(r'=0x([0-9a-f]{8})', line[40:])
            pending = ('call', int(mt.group(1), 16)) if mt else None
        elif w == 0x03E00008:
            pending = ('ret',)
        elif op == 0 and fn == 8 and ((w >> 21) & 31) in (26, 27):     # jr k0/k1: back from the exception
            pending = ('ret',)
        prev_pc = pc
while stack:
    f, t0 = stack.pop()
    if not any(s[0] == f for s in stack): incl[f] += total - t0
print('instructions', total)
nm = lambda a: names.get(a, f'{a:08X}')
print(f"{'function':34} {'incl':>8} {'%':>6} {'self':>8} {'%':>6} {'calls':>6}")
for f, n in incl.most_common(top):
    print(f"{f:08X} {nm(f)[:25]:25} {n:8} {100*n/total:6.1f} {self_n[f]:8} {100*self_n[f]/total:6.1f} {calls[f]:6}")
if under is not None:
    n = sum(sub.values()); print(f'inside {nm(under)}: {n} instructions ({100*n/total:.1f}%)')
    for f, c in sub.most_common(14): print(f'   {f:08X} {nm(f)[:25]:25} {c:8} {100*c/n:5.1f}%')
json.dump(dict(total=total, incl={f'{k:08X}': v for k, v in incl.items()}, self={f'{k:08X}': v for k, v in self_n.items()},
               calls={f'{k:08X}': v for k, v in calls.items()}), open(Path(sys.argv[1]).with_suffix('.profile.json'), 'w'))
