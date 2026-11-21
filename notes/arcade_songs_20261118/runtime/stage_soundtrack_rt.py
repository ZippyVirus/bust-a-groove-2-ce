"""SOUNDTRACK on the stage select (2026-11-19, user): cold boot, Options > SOUND OPTION > SOUNDTRACK, real pad input.
NEW CE driver.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python stage_soundtrack_rt.py

Checks: the select goes straight to the stage select (state 3) in the one-player game type; the ring offers exactly the
stages with two or more songs that are unlocked, never RANDOM (Right around the whole ring); the "Soundtrack" heading
replaced "Stage Select" in VRAM (576,256 rows 0..19 equal the committed Studio export); Cross on Comet's stage opens the
song box (frames of the opening captured), its four bars, Square plays the last entry and stops it, Triangle closes
the box; Pander's stage is offered and its list opens; Triangle on the stage select leaves for Options. Results append
to stage_soundtrack_rt.json; screenshots in shots/.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ROOT / 'notes/soundtrack_menu_20261118/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot
import st

SCREEN, CURSOR2 = 0x80096CBC, 0x80096F3C
XA = 0x8008A350


def screen():
    b = A.drv.rt(SCREEN, 0x28)
    c = A.drv.rt(CURSOR2, 0x20)
    return dict(state=struct.unpack_from('<i', b, 0)[0], stage_mask=hex(struct.unpack_from('<I', b, 0xC)[0]),
                unlocked=hex(struct.unpack_from('<I', b, 0x10)[0]), exiting=b[0x25],
                ring=c[0x1A], stage=struct.unpack_from('<b', c, 0x1D)[0], cstate=struct.unpack_from('<b', c, 0x1E)[0])


def bar_weight():
    tap('Cross', .9)
    s = st.st_state()
    tap('Cross', .9)
    return s['ui'], s['value'] >> 8


def heading_matches():
    raw = call('dump_vram', path=str(ME / 'vram_soundtrack.bin'), format='bin')
    vram = (ME / 'vram_soundtrack.bin').read_bytes()
    rows = [vram[(256 + y) * 2048 + 576 * 2:(256 + y) * 2048 + (576 + 52) * 2] for y in range(20)]
    tim = (ROOT / 'tools/assets/select/soundtrack_heading.tim').read_bytes()[20:]
    return b''.join(rows) == tim


def to_stage(want, out, limit=30):
    for _ in range(limit):
        if screen()['stage'] == want:
            return True
        tap('Right', .45)
    return False


def main():
    out = dict(case='stage_soundtrack', image=str(A.drv.CUE))
    boot(speed=3)
    st.to_sound_options(0)
    st.open_soundtrack()
    time.sleep(2.0)
    out['entry'] = screen()
    out['ui'] = st.st_state()['ui']
    shot('stsel_entry', ME / 'shots')
    out['heading_is_export'] = heading_matches()
    seen = []
    for _ in range(40):                                   # Right around the ring
        s = screen()
        if seen and s['ring'] == seen[0][0]:
            break
        seen.append((s['ring'], s['stage']))
        tap('Right', .45)
    out['ring_walk'] = seen
    out['stages_offered'] = sorted({s for _, s in seen})
    # Comet's stage: the box opens like the difficulty box
    assert to_stage(2, out)
    tap('Cross', 0.0)
    for k in range(4):
        shot(f'stsel_open_{k}', ME / 'shots')
        time.sleep(.05)
    time.sleep(1.0)
    out['comet_ui'] = st.st_state()['ui']
    shot('stsel_comet_list', ME / 'shots')
    weights = []
    for k in range(4):
        if k:
            tap('Down', .6)
        weights.append(bar_weight())
    out['comet_bars'] = weights
    out['tail'] = A.drv.rt(A.SONG_RAM + 4, 52).hex()
    tap('Square', 1.6)
    out['comet_preview'] = read(XA, 2, signed=True)
    shot('stsel_comet_playing', ME / 'shots')
    tap('Square', 1.6)
    out['comet_after_stop'] = read(XA, 2, signed=True)
    tap('Triangle', .2)
    for k in range(3):
        shot(f'stsel_close_{k}', ME / 'shots')
        time.sleep(.05)
    time.sleep(1.0)
    out['after_close'] = dict(ui=st.st_state()['ui'], **screen())
    # Pander's stage (6)
    out['pander_offered'] = to_stage(6, out)
    if out['pander_offered']:
        tap('Cross', 1.2)
        out['pander_ui'] = st.st_state()['ui']
        shot('stsel_pander_list', ME / 'shots')
        tap('Triangle', 1.2)
    # leave
    tap('Triangle', 3.5)
    out['after_exit'] = dict(state=read(A.STATE, 4), marker=read(0x8002ED48, 1), submenu=read(0x80191AB8, 1))
    shot('stsel_exit', ME / 'shots')
    return out


if __name__ == '__main__':
    path = ME / 'stage_soundtrack_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    r = main()
    print(json.dumps(r))
    log.append(r)
    path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
