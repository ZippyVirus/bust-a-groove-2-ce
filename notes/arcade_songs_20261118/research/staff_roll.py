"""u19 staff roll strings in display order (the pool is stored last line first)."""
import re
from pathlib import Path

ROOT = Path(r'C:/Bust a Groove 2 CE')
u19 = (ROOT / 'roms/Windy Fairy - BAM2 MAME/roms/bam2/u19').read_bytes()
lo, hi = 0x1C3A00, 0x1C4C48
rows = [(lo + m.start(), m[0].decode()) for m in re.finditer(rb'[ -~]{2,}', u19[lo:hi])]
for o, s in reversed(rows):
    print(f'{o:06X} {s}')
