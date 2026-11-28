"""VERSUS navigation shared by the beta-fix probes (copied from jammer_crash.py)."""
import time
import drv
from drv import read, tap, wait, options, cpu_level, choose


def log(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)


def choose_p2(index):
    from collections import deque
    G = drv.GRID
    pos = {v: (r, c) for r, row in enumerate(G) for c, v in enumerate(row)}
    unlocked = read(0x80096CCC)
    for _ in range(24):
        cur = drv.cursor(1)
        if cur == index:
            time.sleep(.4); return
        q, seen, path = deque([(cur, [])]), {cur}, None
        while q:
            v, route = q.popleft()
            if v == index: path = route; break
            r, c = pos[v]
            for key, dr, dc in (('Up', -1, 0), ('Down', 1, 0), ('Left', 0, -1), ('Right', 0, 1)):
                nr, nc = r + dr, c + dc
                while 0 <= nr < 6 and 0 <= nc < 4:
                    t = G[nr][nc]
                    if unlocked >> t & 1:
                        if t not in seen: seen.add(t); q.append((t, route + [key]))
                        break
                    nr += dr; nc += dc
        if not path: raise RuntimeError(('no grid path', cur, index, hex(unlocked)))
        tap(path[0], .3, 0)
    raise RuntimeError(('p2 cursor failed', drv.cursor(1), index))


def versus(stage, p1, p2, p1_keys=()):
    options()
    for _ in range(4): tap('Down', .15)
    tap('Cross', .8)
    cpu_level(0, 80); cpu_level(1, 80)
    for _ in range(6):
        if read(0x8005E7B4) == 7: break
        tap('Triangle', 1.2)
    assert read(0x8005E7B4) == 7, read(0x8005E7B4)
    time.sleep(1)
    tap('Down', .4); tap('Cross', 1.5)
    wait(0x8005E7B4, 13, 20); time.sleep(1.5)
    choose(p1)
    for k in p1_keys:
        tap(k, .6)
    tap('Cross', 1.0); tap('Cross', 1.2)
    choose_p2(p2)
    log('cursors', drv.cursor(0), drv.cursor(1))
    for _ in range(10):
        if read(0x80096CBC) == 3: break
        tap('Cross', .8)
    else: raise RuntimeError('VS picker did not reach the stage choice')
    time.sleep(1)
    for _ in range(60):
        if read(0x80096F59, 1) == stage: break
        tap('Right', .35)
    assert read(0x80096F59, 1) == stage, read(0x80096F59, 1)
    tap('Cross', .3)


