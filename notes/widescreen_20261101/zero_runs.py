"""Zero runs (>= 256 B, word aligned) in one candidate code module. Usage: zero_runs.py MODULE"""
import sys
from pathlib import Path
MAIN_CHECKOUT = Path(r'C:\Bust a Groove 2 CE')
sys.path.insert(0, str(MAIN_CHECKOUT / 'tools'))
import relayout  # noqa: E402
_, _, modules = relayout.load({n: MAIN_CHECKOUT / 'BAG2_build/candidate/prelink' / n for n in ('SLUS_011.59', 'BUST2.BIN')})
for name, base, body in modules:
    if name != sys.argv[1]:
        continue
    print(name, hex(base), hex(base + len(body)))
    i = 0
    while i < len(body):
        if body[i:i + 4] == b'\0\0\0\0':
            j = i
            while j < len(body) and body[j:j + 4] == b'\0\0\0\0':
                j += 4
            if j - i >= 256:
                print(f'  {base + i:08X}-{base + j:08X} {j - i} B')
            i = j
        else:
            i += 4
