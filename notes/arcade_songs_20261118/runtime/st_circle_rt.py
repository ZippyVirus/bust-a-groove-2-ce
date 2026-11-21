"""SOUNDTRACK screen, round 4 (2026-11-19): Korean titles after stage-preview uploads, Circle as back. NEW CE driver: cold
boot, Options > SOUND OPTION > SOUNDTRACK, real pad input.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python st_circle_rt.py

Checks: Heat's list (stage 0: its Korean arcade song is the last entry) shows the Korean title (screenshot, and the
VRAM block at rows 240..255 equals the built art); after walking the whole ring (every stage preview uploaded) and back,
the block is unchanged and the title still draws; Cross opens the bar, Circle closes it (back to the list, weight kept);
Circle closes the list; Circle on the stage select leaves for SOUND OPTION. Appends to st_circle_rt.json.
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ROOT / 'notes/soundtrack_menu_20261118/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot
import st
import stage_soundtrack_rt as R
import select_soundtrack as SS

SHOTS = ME / 'shots'


def korean_block():
    call('dump_vram', path=str(ME / 'vram_round4.bin'), format='bin')
    v = (ME / 'vram_round4.bin').read_bytes()
    return b''.join(v[y * 2048 + x0 * 2:y * 2048 + x1 * 2] for y in range(SS.KOREAN_Y, SS.KOREAN_Y + 16)
                    for x0, x1 in SS.KOREAN_SPANS)


def main():
    out = dict(case='st_circle', image=str(A.drv.CUE))
    boot(speed=3)
    st.to_sound_options(0)
    st.open_soundtrack()
    time.sleep(2.0)
    out['entry'] = R.screen()
    first = korean_block()
    out['korean_nonzero'] = sum(1 for b in first if b)
    assert R.to_stage(0, out)
    tap('Cross', 1.2)
    n = len(dict(SS.stage_lists())[0]['entries'])
    for _ in range(n - 1):
        tap('Down', .5)
    time.sleep(2.5)                                       # past the marquee rest: the strip scrolls to its tag
    shot('r4_heat_korean_list', SHOTS)
    out['heat_list'] = st.st_state()
    tap('Circle', 1.2)                                    # closes the list
    out['after_circle_list'] = dict(ui=st.st_state()['ui'], **R.screen())
    seen = set()
    for _ in range(40):                                   # every stage preview uploads
        s = R.screen()
        if s['ring'] in seen:
            break
        seen.add(s['ring'])
        tap('Right', .45)
    out['ring_slots_walked'] = len(seen)
    out['korean_after_ring'] = korean_block() == first
    assert R.to_stage(0, out)
    tap('Cross', 1.2)
    for _ in range(n - 1):
        tap('Down', .5)
    time.sleep(2.5)
    shot('r4_heat_korean_after_ring', SHOTS)
    tap('Cross', .9)                                      # the bar
    out['bar'] = st.st_state()['ui']
    tap('Circle', .9)                                     # Circle closes the bar
    out['after_circle_bar'] = st.st_state()['ui']
    tap('Circle', 1.2)                                    # and the list
    out['after_circle_list2'] = st.st_state()['ui']
    tap('Circle', 3.5)                                    # Circle on the stage select leaves
    out['after_exit'] = dict(state=read(A.STATE, 4), marker=read(0x8002ED48, 1), submenu=read(0x80191AB8, 1))
    shot('r4_exit', SHOTS)
    return out


if __name__ == '__main__':
    path = ME / 'st_circle_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    r = main()
    print(json.dumps(r))
    log.append(r)
    path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
