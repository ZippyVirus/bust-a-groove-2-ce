"""Differential run of this checkout's select C against the captured candidate (tools/select_frames.py).

    python fastdiff.py [scenario ...]      default: every scenario for every snapshot it names

Builds image B exactly as the build would place this checkout's C (compile -> pre-relink
files -> tools/relayout.py), overlays only the regions resident during the select screen,
then runs each scenario on A (the running candidate's code) and B, comparing all RAM,
scratchpad and hardware-facing calls after every frame. Writes results.json next to this file.
"""
import json, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import select_frames as F

SNAP = Path(r'C:/Bust a Groove 2 CE/BAG2_build/tests/select-1p-c/snapshots')
WORK = Path(r'C:/Bust a Groove 2 CE/BAG2_build/tests/select-1p-c/fastdiff')
RESIDENT = {'Character Select', 'Select Extension', 'CE Select Assets and Hooks', 'Main Executable'}
# Components that CharacterSelect_Init loads with Archive_LoadEntry at their base (rows 40 and 43).
BASES = {'Select Extension': 0x80098000, 'CE Select Assets and Hooks': 0x800A8000}


def tap(button, side=0, hold=2, after=6):
    return [(hold, {side: [button]}), (after, {})]


def hold(buttons, frames, side=0, after=4):
    return [(frames, {side: list(buttons)}), (after, {})]


def seq(*parts):
    out = []
    for p in parts:
        out += p
    return out


MOVES = seq(*(tap(b) for b in ('Right', 'Right', 'Down', 'Down', 'Left', 'Up', 'Down', 'Down', 'Down', 'Right',
                               'Up', 'Left', 'Left', 'Left', 'Down')),
            hold(['Up', 'Right'], 3), hold(['Down', 'Left'], 3), hold(['Down', 'Right'], 3), hold(['Up', 'Left'], 3),
            hold(['Up', 'Down'], 3), hold(['Left', 'Right'], 3),
            hold(['Right'], 70), hold(['Down'], 60), hold(['Left'], 50), hold(['Up'], 45))
VARIANTS = seq(*(tap(b, after=10) for b in ('R1', 'R1', 'R1', 'R1', 'L1', 'L1', 'R1')))
SCENARIOS = {
    # 1P: move, cycle variants, decide, pick each command mode (taps and held repeat), step back, decide again
    # with Circle (costume 1), confirm, run the commit/exit fade until the game state leaves 13.
    'p1_full': ('1p', seq([(4, {})], MOVES, VARIANTS, tap('Cross', after=12),
                          tap('Down'), tap('Down'), tap('Down'), tap('Up'), hold(['Down'], 50), hold(['Up'], 40),
                          tap('Triangle', after=10), tap('Right'), tap('Circle', after=12), tap('Up'),
                          tap('Cross', after=12), tap('Triangle', after=10), tap('Cross', after=10),
                          tap('Cross', after=10), [(120, {})])),
    # Select/Start held with Cross picks costume 1; then confirm with mode 0.
    'p1_select_cross': ('1p', seq([(3, {})], tap('Down'), [(3, {0: ['Select']}), (2, {0: ['Select', 'Cross']}),
                                                           (8, {})], tap('Cross', after=10), [(120, {})])),
    # Triangle while choosing: fade back to the title.
    'p1_cancel': ('1p', seq([(3, {})], tap('Right'), tap('Triangle'), [(40, {})])),
    # P2 presses Start: challenger slide, both choose, both confirm, straight to the match.
    # Cold entry: CharacterSelect_Init with the recorded loads replayed, then choose, decide, commit.
    'init_1p': ('init1p', seq([(1, {})], [(30, {})], tap('Right'), tap('Down'), tap('Cross', after=12),
                              tap('Down'), tap('Cross', after=12), [(60, {})])),
    # VS: both choose and decide, stage select opens (original routines drawing compiled panels), P2
    # cancels back, both decide again, the stage cursor moves, the stage is committed, the exit fades.
    'vs_full': ('vs', seq([(3, {})], tap('Right'), tap('Down', side=1), tap('Cross', after=10),
                          tap('Circle', side=1, after=10), tap('Down'), tap('Up', side=1),
                          tap('Cross', after=8), tap('Cross', side=1, after=40),
                          tap('Right'), tap('Right'), tap('Triangle', side=1, after=40),
                          tap('Cross', after=10), tap('Cross', side=1, after=10), tap('Cross', after=8),
                          tap('Cross', side=1, after=40), tap('Left'), tap('Left'), tap('Right'),
                          tap('Cross', after=40), [(60, {})])),
    # Options > CHARACTER POOL: the editor (variant package pool_frame) toggles cells, then backs out.
    'pool_edit': ('pool', seq([(3, {})], tap('Right'), tap('Cross', after=8), tap('Down'), tap('Cross', after=8),
                              tap('R1', after=8), tap('Cross', after=8), tap('L1', after=8), tap('Left'),
                              tap('Cross', after=8), tap('Triangle', after=8), [(40, {})])),
    # Options > DEBUG > STAGE SELECT: the sequential selector (CE_DebugSelect_Update) picks P1, then the rival.
    'debug_pick': ('debug', seq([(3, {})], tap('Right'), tap('Cross', after=20), tap('Down'), tap('Right'),
                                tap('Cross', after=20), tap('Right'), tap('Cross', after=40), [(80, {})])),
    'p1_challenger': ('1p', seq([(3, {})], tap('Start', side=1, after=40), tap('Right', side=1), tap('Down'),
                                tap('Cross', side=1, after=10), tap('Cross', after=10), tap('Cross', side=1, after=8),
                                tap('Triangle', side=1, after=8), tap('Cross', side=1, after=8),
                                tap('Cross', side=1, after=8), tap('Cross', after=8), [(120, {})])),
}


def build_b():
    WORK.mkdir(parents=True, exist_ok=True)
    t = time.time()
    regions, changes = F.compiled_regions(WORK / 'compile')
    rel, exe = F.relinked_regions(regions, WORK / 'relink')
    print(f'B built in {time.time() - t:.1f}s; {len(changes)} region changes vs Studio:',
          sorted({c["name"] for c in changes}))
    return [(a, d, n) for a, d, n in rel if regions[n]['component'] in RESIDENT], exe, regions


def main(names):
    rel, exe, regions = build_b()
    results = {}
    cache = {}
    for name in names or SCENARIOS:
        snap, script = SCENARIOS[name]
        if snap not in cache:
            cache[snap] = F.load_snapshot(SNAP / f'{snap}.ram')
            rp = SNAP / f'{snap}.replay.json'
            cache[snap + ':replay'] = json.loads(rp.read_text()) if rp.exists() else None
        ram, scratch, meta = cache[snap]
        ram_b = bytearray(ram)
        changed = []
        for a, d, n in rel:
            at = a & 0x1FFFFF
            if ram_b[at:at + len(d)] != d:
                changed.append(n)
            ram_b[at:at + len(d)] = d
        meta = dict(meta, code_ranges=[(a, a + len(d)) for a, d, n in rel])
        t = time.time()
        trace = []

        def report(i, a, b):
            sel = a.read(0x80096CBC, 40)
            cur = a.read(0x80096EFC, 96)
            row = (struct.unpack_from('<i', sel, 0)[0], sel[37],
                   tuple((cur[32 * k + 30], cur[32 * k + 26], cur[32 * k + 28], cur[32 * k + 31]) for k in range(3)),
                   struct.unpack('<i', a.read(a.linked(0x8005E7B4), 4))[0],
                   tuple(struct.unpack('<2i', a.read(a.linked(0x8005FB90), 8))),
                   tuple(a.read(a.linked(0x8005FB58), 2)), struct.unpack('<h', a.read(a.linked(0x8005E6A4), 2))[0])
            if not trace or trace[-1][1:] != row:
                trace.append((i,) + row)
        frames, problem = F.run_pair(ram, bytes(ram_b), scratch, meta, script, exe=exe, report=report,
                                     replay=cache[snap + ':replay'], regions_b=[(BASES[regions[n]['component']], a, d)
                                                                              for a, d, n in rel
                                                                              if regions[n]['component'] in BASES])
        results[name] = dict(snapshot=snap, frames=frames, ok=problem is None, problem=problem,
                             replaced=sorted(changed),
                             trace_columns='frame, select state, exiting, cursors (state,index,costume,mode), '
                                           'global state, player ids, costumes, game type',
                             trace=trace)
        print(f'{name}: {frames} frames in {time.time() - t:.1f}s',
              'OK' if problem is None else 'DIFF ' + json.dumps(problem, default=str)[:1500])
    (HERE / 'fastdiff_results.json').write_text(json.dumps(results, indent=1, default=str))
    return results


if __name__ == '__main__':
    main(sys.argv[1:])
