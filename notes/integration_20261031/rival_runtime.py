"""Real menu input: fresh randomized campaigns and actual first-opponent identity."""
import json
import random
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT/'tools'))
sys.path.insert(0, str(ROOT/'notes/gaso_port/runtime'))
sys.path.insert(0, str(ROOT/'notes/four_beat_guidance_20261030/candidate'))
import drv as d
from mcp_client import NativeMCP

paths = [0x000FF, 0x01C1F, 0x01F07, 0x1E307]
random_nodes = [n for n in range(17) if not (0x19080 >> n & 1)]
pairs = [(5,12),(2,13),(10,14),(7,15),(4,16),(8,17)]
partner = {a:b for pair in pairs for a,b in (pair,pair[::-1])}
rows = []
rng = random.Random(20261031)
with NativeMCP('http://127.0.0.1:2346/mcp') as client:
    d._session[:] = [client]
    for i in range(5):
        d.boot(speed=2)
        delay = rng.uniform(.15, 1.2)
        time.sleep(delay)
        d.call('breakpoint', action='add', type='execute', address='0x80094700')
        d.tap('Cross', .1)
        end = time.monotonic() + 40
        while d.call('wait_for_pause').get('status') != 'paused':
            if time.monotonic() > end: raise RuntimeError('Seed breakpoint not hit')
            time.sleep(.05)
        seed = int(d.call('read_registers', group='gpr')['a0'], 16)
        d.call('breakpoint', action='clear')
        d.call('continue')
        d.wait(0x8005E7B4, 13)
        time.sleep(.5)
        index = d.read(0x8005FB50, 1)
        route = list(d.raw(0x800526AC + index * 17, 17))
        save = d.rt(0x800548CC, 148)
        repeat = bool(save[0x47] & 0x20)
        assert [route[n] for n in (7,12,15,16)] == [11,11,11,6], route
        for path in paths:
            values = [route[n] for n in random_nodes if path >> n & 1]
            assert len(set(values)) == 7, values
            if not repeat:
                assert not any(partner.get(x) in values for x in values), values
        player = 21 if i == 4 else 0
        d.choose(player)
        d.tap('Cross', .5)
        d.tap('Cross', .05)
        loading = []
        for frame in range(3):
            loading.append(dict(state=d.state(),phase=d.read(0x8005E7B8)))
            if i in (0,4): d.shot(f'loading_{player}_{frame}',OUT)
            time.sleep(.4)
        d.wait(0x8005E7B4, 15, seconds=45)
        time.sleep(2)
        dancers = list(d.raw(0x8005FB90, 8))
        assert dancers[0] == (22 if player == 21 else 0), (player,dancers)
        expected = {19:(0,2),20:(0,4),21:(21,0),22:(22,0)}.get(route[0], (route[0],0))
        assert dancers[4] == expected[0], (route, dancers, expected)
        if route[0] in (19,20): assert dancers[5] & ~1 == expected[1]
        assert d.read(0x8005FC7C, 1) == 0
        d.shot(f'random_first_{i}', OUT)
        row = dict(boot=i, player_object=player, loading=loading, delay=delay, seed=seed, route=route, repeat=repeat,
                   dancers=dancers, node=0, game_type=d.read(0x8005E6A4, 2),
                   status=d.call('get_status', detail='full'))
        rows.append(row)
        (OUT/'random_runtime.json').write_text(json.dumps(rows, indent=2)+'\n')
        print(i, seed, route[0], dancers, flush=True)
    assert len({r['seed'] for r in rows}) > 1
    d.call('set_speed', speed=1)
print('Five fresh randomized campaigns, native and Gas-O loading, and first opponents passed', flush=True)
