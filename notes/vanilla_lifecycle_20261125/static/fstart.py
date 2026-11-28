"""Find the function start containing an exe address: walk back to the instruction after the previous `jr ra`
(+delay slot) and report the first stack adjust. usage: fstart.py <addr> [ovl:<file>:<base>]"""
import sys, struct, rdis
a = int(sys.argv[1], 16)
if len(sys.argv) > 2:
    _, f, base = sys.argv[2].rsplit(':', 2)[0].split(':', 1)[0], *sys.argv[2][4:].rsplit(':', 1)
    base = int(base, 16); data = open(f, 'rb').read()
else:
    base, data = rdis.load_exe()
def w(x): return struct.unpack_from('<I', data, x - base)[0]
p = a
while p > base:
    if w(p - 8) == 0x03E00008: break
    p -= 4
for l in rdis.dis(base, data, p, p + 16): print(l)
