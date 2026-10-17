import sys, os, struct, importlib.util
ROOT = r'C:\Bust a Groove 2 CE'
def _load(name):
    sp = importlib.util.spec_from_file_location(name, os.path.join(ROOT, 'tools', name + '.py'))
    m = importlib.util.module_from_spec(sp); sp.loader.exec_module(m); return m
inv = _load('bust2inv')
B1 = os.path.join(ROOT, 'extracted', 'BAG1_USA')
B2BIN = os.path.join(ROOT, 'extracted', 'USA', 'BUST2.BIN')
def rows_of(b, path=''):
    r = []; inv.walk(b, path, r); return r
def bag2_entry(i):
    d = open(B2BIN, 'rb').read()
    off, size = struct.unpack_from('<II', d, 8 + 8*i)
    return d[off:off+size]
