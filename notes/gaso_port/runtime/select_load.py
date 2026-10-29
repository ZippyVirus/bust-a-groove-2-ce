"""Cold-boot a disc, pick a select-screen object in ONE PLAYER and load the first match.

Real controller input over DuckStation native MCP; no save states, and no RAM writes
unless --poke-id is given (a probe, not evidence for select-screen behaviour).
Globals are read at their linked (relinked) addresses.

    python notes/pinky_port/runtime/select_load.py CUE OBJECT [--alt] [--tag NAME]

OBJECT is the select cursor value (0 Heat .. 17, 18 Frida, 19 Hamm). --alt picks the
second costume (Circle instead of Cross). Writes a screenshot and a JSON report next to
this script.
"""
import argparse, json, struct, sys, time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R

OUT = Path(__file__).resolve().parent
STATE = 0x8005E7B4          # game mode (13 = character select, 21 = options); Studio address
PACKED = 0x8008A318         # P1/P2 packed character bytes (costume << 5 | id); Studio address
CURSOR = 0x80096F16         # select cursor (Character Select module, not moved)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('cue'); p.add_argument('object', type=int)
    p.add_argument('--alt', action='store_true'); p.add_argument('--tag', default='run')
    p.add_argument('--poke-id', type=int, help='probe only: write this id into P1 after select (a RAM write)')
    a = p.parse_args()
    exe = (Path(a.cue).parent / 'files/SLUS_011.59').read_bytes()
    state, packed = R.linked(STATE, exe), R.linked(PACKED, exe)
    with NativeMCP(timeout=120) as c:
        def call(n, **k):
            r = c.call(n, k)
            if r.get('isError'):
                raise RuntimeError(r)
            t = r['content'][0].get('text', '')
            try:
                return json.loads(t)
            except Exception:
                return t

        def read(addr, n=4):
            return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data']), 'little')

        def tap(b, wait=1.0):
            call('press_button', button=b, duration_frames=10); time.sleep(wait)

        if call('get_status').get('state') != 'shutdown':
            call('shutdown_system', save_resume_state=False)
        call('boot_game', path=str(Path(a.cue).resolve()), fast_boot=True)
        time.sleep(14)
        for _ in range(30):                      # intro -> title -> ONE PLAYER -> select
            if read(state) == 13:
                break
            tap('Start' if _ % 2 == 0 else 'Cross', 1.5)
        else:
            raise SystemExit(f'select screen not reached (state {read(state)})')
        time.sleep(3)
        # The grid is irregular (locked cells are skipped): learn moves as they are made and
        # walk the shortest known path, exploring untried moves when there is none.
        edges = {}
        for _ in range(80):
            cur = read(CURSOR, 1)
            if cur == a.object:
                break
            prev, frontier = {cur: None}, [cur]
            while frontier and a.object not in prev:
                nxt = []
                for n in frontier:
                    for (s, b), d in edges.items():
                        if s == n and d not in prev:
                            prev[d] = (n, b); nxt.append(d)
                frontier = nxt
            if a.object in prev:
                n = a.object
                while prev[n][0] != cur:
                    n = prev[n][0]
                move = prev[n][1]
            else:
                untried = [(n, b) for n in prev for b in ('Down', 'Right', 'Up', 'Left') if (n, b) not in edges]
                n, move = untried[0]
                while n != cur:              # walk to the node with an untried move
                    step = n
                    while prev[step][0] != cur:
                        step = prev[step][0]
                    tap(prev[step][1], 0.6); cur = read(CURSOR, 1)
                    if cur != step:
                        break
                if cur != n:
                    continue
            tap(move, 0.6)
            edges[(cur, move)] = read(CURSOR, 1)
        else:
            raise SystemExit(f'cursor stuck at {read(CURSOR, 1)}')
        time.sleep(1.5)
        call('take_screenshot', path=str(OUT / f'{a.tag}_select.png'))   # cursor on the object
        tap('Circle' if a.alt else 'Cross', 2)
        call('take_screenshot', path=str(OUT / f'{a.tag}_decided.png'))
        tap('Cross', 2)
        time.sleep(4)
        pk = read(packed, 2)                     # set by the select screen's final store
        if a.poke_id is not None:                # groundwork probe: replace P1's id in RAM
            new = (pk & 0xE0) | a.poke_id
            call('write_memory', address=hex(packed), data=f'{new:02x}')
            pk = read(packed, 2)
        time.sleep(40)                           # route map, loading, intro, into the match
        shot = OUT / f'{a.tag}.png'
        call('take_screenshot', path=str(shot))
        rep = dict(cue=a.cue, object=a.object, alt=a.alt, state=read(state),
                   packed_p1=f'{pk & 0xFF:02X}', packed_p2=f'{pk >> 8:02X}', screenshot=shot.name,
                   status=call('get_status'))
        (OUT / f'{a.tag}.json').write_text(json.dumps(rep, indent=2) + '\n')
        print(json.dumps(rep))


if __name__ == '__main__':
    main()
