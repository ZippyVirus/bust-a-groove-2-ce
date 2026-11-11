import sys, struct, time, os
OUTD = os.path.dirname(os.path.abspath(__file__))
sys.argv = ['bdog_rt.py', 'probe']
RT = os.path.join(os.path.dirname(OUTD), 'bdog_rt.py')
G = {'__file__': RT, '__name__': 'bdog'}
exec(compile(open(RT).read().split("\nglobals()[MODE]")[0], RT, 'exec'), G)
globals().update(G)
if os.environ.get('NOSTART') != '1':
    start_debug_match(); time.sleep(8)
a = read(0x80060E30, 4)
for dy in [int(v) for v in os.environ.get('DYS', '0,100,200,300').split(',')]:
    for k in range(4):
        b = rt(a, 0x1560)
        print(dy, k, 'permY', struct.unpack_from('<i', b, 0x14BC)[0], 'y814', struct.unpack_from('<i', b, 0x814)[0], flush=True)
        drv.call('write_memory', address=hex(a + 0x14BC), data=struct.pack('<i', dy).hex())
        time.sleep(.15)
        shot(f'y{dy}_{k}', OUTD); time.sleep(.5)
