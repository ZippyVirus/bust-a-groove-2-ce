import re
from pathlib import Path
R=Path('roms/Windy Fairy - BAM2 MAME/roms/bam2')
blobs={'ram':Path(r'C:/Bust a Groove 2 CE/notes/arcade_debug_20261028/ram.bin').read_bytes(),'u19':(R/'u19').read_bytes(),'u20':(R/'u20').read_bytes()}
euc=re.compile(rb'(?:[\xb0-\xc8][\xa1-\xfe]){3,}')
sj=re.compile(rb'(?:[\x81-\x9f\xe0-\xef][\x40-\x7e\x80-\xfc]){4,}')
out=[]
for name,b in blobs.items():
    for m in euc.finditer(b):
        try: s=m.group().decode('euc-kr')
        except: continue
        out.append((name,hex(m.start()),'EUC-KR',s))
    for m in sj.finditer(b):
        try: s=m.group().decode('shift_jis')
        except: continue
        out.append((name,hex(m.start()),'SJIS',s))
print(len(out))
for o in out[:80]: print(*o)
