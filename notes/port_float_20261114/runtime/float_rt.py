"""Runtime check of the donor-clip floor fix (2026-11-14): Capoeira (1G) as an uncontrolled P1 (CPU OFF, no input,
so he misses), Debug Stage Select on his stage. Samples his clip (+0x154C) and screenshots each borrowed reaction
clip (build_frida_model.DONOR_FILL) a few frames in. Reuses notes/capoeira1_port/runtime/capo_rt.py's helpers.

    CAPOEIRA1_MCP_URL=http://127.0.0.1:<port>/mcp BAG2CE_CANDIDATE=<image dir> python float_rt.py <label>
Results: <label>_results.json, shots/<label>_*.png
"""
import json, os, struct, sys, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
RT = HERE.parents[1] / 'capoeira1_port/runtime/capo_rt.py'
LABEL = sys.argv[1] if len(sys.argv) > 1 else 'run'
sys.argv = [str(RT), 'none']
G = {'__file__': str(RT), '__name__': 'capo'}
exec(compile(RT.read_text(encoding='utf-8'), str(RT), 'exec'), G)
DONOR = {67, 68, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 91, 92, 93, 95, 96, 98, 100}
SHOTS = HERE / 'shots'; SHOTS.mkdir(exist_ok=True)


def actor(side):
    a = G['read'](0x80060E30 + side * 8, 4)
    b = G['rt'](a, 0x1560)
    return a, b[4], struct.unpack_from('<H', b, 0x154C)[0], struct.unpack_from('<i', b, 0x14BC)[0]


def main():
    G["start_debug_match"](cpu=int(os.environ.get("FLOAT_CPU", "255")))
    seen, log, shots = {}, [], []
    end = time.monotonic() + 150
    while time.monotonic() < end and len(shots) < 14:
        _, ident, clip, y = actor(0)
        log.append((round(time.monotonic(), 2), clip))
        if clip in DONOR and seen.get(clip, 0) < 2:
            time.sleep(0.25)
            p = G['shot'](f'{LABEL}_clip{clip}_{len(shots)}', SHOTS)
            shots.append(dict(clip=clip, id=ident, perm_y=y, shot=Path(p).name))
            seen[clip] = seen.get(clip, 0) + 1
            print('shot', shots[-1], flush=True)
        time.sleep(0.1)
    clips = sorted({c for _, c in log})
    (HERE / f'{LABEL}_results.json').write_text(json.dumps(dict(label=LABEL, image=str(G['drv'].CUE),
        endpoint=G['drv'].URL, clips_seen=clips, donor_shots=shots), indent=1) + '\n')
    print('clips seen', clips, 'donor shots', len(shots))


main()
