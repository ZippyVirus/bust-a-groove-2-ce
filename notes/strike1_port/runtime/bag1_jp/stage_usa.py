"""BAG1 USA (same stage model, camera and textures as JP: STAGE.md s1): stage object numbers in the running game.
Cold boot, Cross confirms on this disc, Strike vs Heat on Strike's stage, READY-phase dump. No RAM writes."""
import json, struct, sys, time
from b1jp import *
import b1
b1.CUE = HERE.parents[3] / 'roms/Bust A Groove (USA)/Bust A Groove (USA).cue'
boot()
wait = float(sys.argv[1]) if len(sys.argv) > 1 else 72
time.sleep(wait)
tap('Start', 3); tap('Start', 3); shot('u0'); tap('Down', .5); tap('Cross', 9); shot('u1')
tap('Right', .5); tap('Right', .5); tap('Left', .5, slot=1)
tap('Cross', .8); tap('Cross', 2, slot=1)
tap('Down', .5); tap('Down', .5); shot('u2')
tap('Cross', 2)
time.sleep(18); shot('u3')
call('pause')
stage = 0x800979D4
head = raw(stage, 0x40)
print(head.hex())
print('ptr word', hex(read(stage)))
out = dict(head=head.hex())
out['scale'] = struct.unpack('<3i', raw(0x80059494, 12))
out['ws'] = raw(0x800613B8, 32).hex()
base = read(stage) if read(stage) & 0x80000000 else stage
h2 = raw(base, 0x40)
out['obj'] = h2.hex()
P = lambda o: struct.unpack_from('<I', h2, o)[0]
print([hex(P(o)) for o in range(0, 0x30, 4)])
out['nmats'] = [raw(P(0x10) + 32*i, 32).hex() for i in range(44)]
out['omats'] = [raw(P(0x14) + 32*i, 32).hex() for i in range(44)]
out['pos'] = raw(P(0x18), 16*44).hex()
out['scales'] = raw(P(0x1C), 16*44).hex()
(HERE/'stage_usa.json').write_text(json.dumps(out, indent=1))
shot('u4')
call('continue')
