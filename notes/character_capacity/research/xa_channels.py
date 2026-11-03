"""Measure every XA file's channels: audio sectors per channel, on the disc image's inputs (research, read-only)."""
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
names = ['BUST2_01', 'BUST2_02', 'BUST2_03', 'BUST2_04'] + [f'BUST2E{i:02}' for i in range(1, 25)]
gen = ROOT/'BAG2_build/generated/frida_model'
tot_free = 0; rows = []
for fi, n in enumerate(names):
    p = gen/f'{n}.XA'
    p = p if p.exists() else ROOT/'extracted/USA/XA'/f'{n}.XA'
    d = p.read_bytes(); S = len(d)//2336
    count = [0]*8
    for i in range(S):
        sub = d[i*2336+2]; ch = d[i*2336+1]
        if sub & 4 and ch < 8: count[ch] += 1
    free = [c for c in range(8) if count[c] == 0]
    tot_free += len(free)
    rows.append((fi*8, n, S, [round(c/18.75) for c in count], free))
    print(f'{n} tracks {fi*8}-{fi*8+7} sectors {S} per-channel seconds {[round(c/18.75) for c in count]} silent {free} {"(gen)" if p.parent==gen else ""}')
print('silent channels', tot_free)
