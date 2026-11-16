import sys, struct, time, os
sys.argv = ['bdog_rt.py', 'probe']
RT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'bdog_rt.py')
G = {'__file__': RT, '__name__': 'bdog'}
exec(compile(open(RT).read().split("\nglobals()[MODE]")[0], RT, 'exec'), G)
globals().update(G)
OUTD = os.path.dirname(os.path.abspath(__file__))
print("start", flush=True); start_debug_match(); print("in match", read(STATE), flush=True)
time.sleep(5)
a = read(0x80060E30, 4)
val = int(os.environ.get('SCALE', '131'))
for k in range(10):
    shot(f'base{k}', OUTD); time.sleep(.7)
for k in range(14):
    drv.call('write_memory', address=hex(a + 0x14E4), data=struct.pack('<3i', val, val, val).hex())
    time.sleep(.3)
    shot(f'big{k}', OUTD); time.sleep(.4)
