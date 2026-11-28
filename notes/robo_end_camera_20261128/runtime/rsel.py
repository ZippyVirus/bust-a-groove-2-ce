"""Retail VS select helpers (2026-11-28): cursor 80096F16 + 32*side, unlock mask 80096CCC (retail addresses)."""
import time
from collections import deque
import rdrv as d
GRID = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]


def cursor(side):
    return d.rd(0x80096F16 + side * 32, 1)


def choose(index, side):
    pos = {v: (r, c) for r, row in enumerate(GRID) for c, v in enumerate(row)}
    unlocked = d.rd(0x80096CCC)
    for _ in range(30):
        cur = cursor(side)
        if cur == index:
            time.sleep(.4); return
        q, seen, path = deque([(cur, [])]), {cur}, None
        while q:
            v, route = q.popleft()
            if v == index:
                path = route; break
            r, c = pos[v]
            for key, dr, dc in (('Up', -1, 0), ('Down', 1, 0), ('Left', 0, -1), ('Right', 0, 1)):
                nr, nc = r + dr, c + dc
                while 0 <= nr < 6 and 0 <= nc < 4:
                    t = GRID[nr][nc]
                    if unlocked >> t & 1:
                        if t not in seen:
                            seen.add(t); q.append((t, route + [key]))
                        break
                    nr += dr; nc += dc
        if not path:
            raise RuntimeError(('no path', cur, index))
        d.tap(path[0], .35, side)
    raise RuntimeError(('cursor', cursor(side), index))
