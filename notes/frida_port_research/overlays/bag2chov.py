"""bag2chov.py: extract BAG2 USA character overlays (entries 87-122) with detected bases."""
import sys, os, struct, importlib.util
sys.path.insert(0, r'C:\Bust a Groove 2 CE\tools')
spec = importlib.util.spec_from_file_location('ov', r'C:\Bust a Groove 2 CE\tools\overlays.py')
ov = importlib.util.module_from_spec(spec); spec.loader.exec_module(ov)
out = sys.argv[1]
for p, b, body, base, score, njal in ov.overlays(r'C:\Bust a Groove 2 CE\extracted\USA\BUST2.BIN'):
    parts = p.strip('/').split('/')
    if not (87 <= int(parts[0]) <= 122): continue
    base2, sc2, _ = ov.detect_base(body, 0x801C0000, 0x801E0000)
    print(p, len(body), struct.unpack_from('<3I', b, 0), '%08X' % base2 if base2 else None, sc2, njal)
    open(os.path.join(out, '_'.join(parts) + '_%08X.bin' % (base2 or 0)), 'wb').write(body)
