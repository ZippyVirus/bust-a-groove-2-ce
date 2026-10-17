from common import *
import glob
ov=__import__('importlib').import_module
sp=importlib.util.spec_from_file_location('ovl',os.path.join(ROOT,'tools','overlays.py')); o=importlib.util.module_from_spec(sp); sp.loader.exec_module(o)
files=sorted(glob.glob(os.path.join(B1,'STAGEE','*.DFS')))+sorted(glob.glob(os.path.join(B1,'PLAYER1E','*A1.DFS')))[:3]+sorted(glob.glob(os.path.join(B1,'BIN1','*.DBI')))
for f in files:
    b=open(f,'rb').read()
    for p,k,n,d in rows_of(b):
        if k=='DBI_' and n>100:
            body=d[12:]
            for lo,hi in ((0x80010000,0x80100000),(0x80100000,0x80200000)):
                base,score,nj=o.detect_base(body,lo,hi)
                print(os.path.basename(f),p,hex(base) if base else None,score,nj, struct.unpack_from('<3I',d,0)[1:])
