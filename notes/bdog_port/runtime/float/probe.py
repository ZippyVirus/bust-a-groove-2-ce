import sys, struct, time, os
sys.argv = ['bdog_rt.py', 'probe']
RT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'bdog_rt.py')
G = {'__file__': RT, '__name__': 'bdog'}
exec(compile(open(RT).read().split("\nglobals()[MODE]")[0], RT, 'exec'), G)
globals().update(G)
OUTD = os.path.join(os.path.dirname(os.path.abspath(__file__)))
if len(sys.argv) < 3 or True:
    start_debug_match()
time.sleep(4)
for k in range(12):
    for side in range(2):
        a = read(0x80060E30 + side * 8, 4)
        b = rt(a, 0x1560)
        g = lambda o: struct.unpack_from('<i', b, o)[0]
        print(k, side, hex(a), 'id', b[4], b[5], 'scale', [g(0x1514+4*i) for i in range(3)], 'cur', [g(0x14E4+4*i) for i in range(3)],
              'spawn', [g(0x1524+4*i) for i in range(3)], 'perm', [g(0x14B8+4*i) for i in range(3)], 'y814', g(0x814), 'clip', struct.unpack_from('<H', b, 0x154C)[0], flush=True)
    if k == 2:
        shot('probe', OUTD)
    time.sleep(1)
