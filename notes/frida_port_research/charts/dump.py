# dump.py <bag1 relpath|bag2 entry> <subpath> -> writes file
from common import *
src, sub, out = sys.argv[1], '/'+sys.argv[2].lstrip('/'), sys.argv[3]
b = bag2_entry(int(src)) if src.isdigit() else open(os.path.join(B1, src),'rb').read()
for p,k,n,d in rows_of(b):
    if p == sub: open(out,'wb').write(d); print(k,n)
