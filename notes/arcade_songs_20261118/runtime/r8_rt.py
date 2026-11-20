"""Round 8 runtime check (2026-11-19, user). NEW CE driver: my DuckStation (2491), cold boots, real pad input.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python r8_rt.py CASE...

Cases:
  soundtrack   Options > SOUND OPTION > SOUNDTRACK: the preview at y 37 (g_PanelSlot[2].y), Heat's list opened: the Korean
               title (third row, dimmed) next to the dimmed Latin row, the Square hint under the box's bottom right.
  vs_two_pad   VERSUS with controller 2: the 2P tags' CLUT entries are the sheet's blue; both dancers picked; the stage
               select at its retail rest (y 76, name and arrows retail); Select on Heat's stage: the box pushes the
               preview up to 37, the VS emblem and the Select hint are gone, the Square hint under the box; Triangle:
               the preview back at its rest.
  vs_one_pad   VERSUS without controller 2 (settings.ini [Pad2] Type = None): P2 is the CPU and the 2P tags' entries are
               grey.
Screenshots in shots/ (r8_*), results appended to r8_rt.json.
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

SHOTS = ME / 'shots'
STATE, SCREEN, STAGE_ID, PANEL_Y, VS_CPU = 0x8005E7B4, 0x80096CBC, 0x80096F59, 0x80096F76, 0x8001F7DE
BLUE = {481: {4: 0x48C0, 9: 0x7520}, 485: {3: 0x69D2, 4: 0x6D2C, 6: 0x7B5A}}
GREY = {481: {4: 0x2529, 9: 0x4210}, 485: {3: 0x4E73, 4: 0x39CE, 6: 0x6F7B}}


def panel_y():
    return struct.unpack('<h', A.drv.rt(PANEL_Y, 2))[0]


def tag_entries():
    path = ME / 'vram_r8.bin'
    call('dump_vram', format='bin', path=str(path))
    time.sleep(.5)
    d = path.read_bytes()
    out = {}
    for y, x0 in ((481, 512), (485, 528)):
        out[y] = {i: struct.unpack_from('<H', d, (y * 1024 + x0 + i) * 2)[0] for i in BLUE[y]}
    return out


def which(entries):
    return 'blue' if entries == BLUE else 'grey' if entries == GREY else {y: {i: hex(v) for i, v in e.items()}
                                                                          for y, e in entries.items()}


def soundtrack():
    import st
    import stage_soundtrack_rt as R
    out = {}
    boot(speed=3)
    st.to_sound_options(0)
    st.open_soundtrack()
    time.sleep(2.0)
    out['panel_y'] = panel_y()
    assert R.to_stage(0, out)
    shot('r8_st_stage', SHOTS)
    tap('Cross', 1.5)
    out['list_panel_y'] = panel_y()
    time.sleep(1.0)
    shot('r8_st_list', SHOTS)
    tap('Down', .6)
    time.sleep(.5)
    shot('r8_st_list_focus2', SHOTS)
    out['pass'] = out['panel_y'] == 37 and out['list_panel_y'] == 37
    return out


def to_vs_stage():
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)
    A.wait(STATE, 13, 20); time.sleep(1.5)


def vs_two_pad():
    out = {}
    to_vs_stage()
    out['vs_cpu'] = read(VS_CPU, 1)
    out['tags'] = which(tag_entries())
    shot('r8_vs_css', SHOTS)
    tap('Cross', .8, 0); tap('Cross', .8, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SCREEN) == 3:
            break
        time.sleep(.3)
    time.sleep(1.5)
    for _ in range(30):
        if read(STAGE_ID, 1) == 0:
            break
        tap('Right', .35)
    time.sleep(.8)
    out['stage'] = read(STAGE_ID, 1)
    out['rest_y'] = panel_y()
    shot('r8_vs_stage', SHOTS)
    tap('Select', .05)
    time.sleep(.05)
    out['mid_y'] = panel_y()
    shot('r8_vs_opening', SHOTS)
    time.sleep(1.2)
    out['list_y'] = panel_y()
    shot('r8_vs_list', SHOTS)
    tap('Triangle', 1.2)
    out['closed_y'] = panel_y()
    shot('r8_vs_closed', SHOTS)
    out['pass'] = (out['tags'] == 'blue' and out['vs_cpu'] == 0 and out['rest_y'] == 76 and out['list_y'] == 37
                   and out['closed_y'] == out['rest_y'])
    return out


def vs_one_pad():
    out = {}
    to_vs_stage()
    time.sleep(.5)
    out['vs_cpu'] = read(VS_CPU, 1)
    out['tags'] = which(tag_entries())
    shot('r8_cpu_css', SHOTS)
    tap('Cross', .8); tap('Cross', 1.0)                   # P1 decided: controller 1 steers the grey P2 cursor
    time.sleep(.5)
    shot('r8_cpu_p2', SHOTS)
    out['pass'] = out['vs_cpu'] == 1 and out['tags'] == 'grey'
    return out


CASES = dict(soundtrack=soundtrack, vs_two_pad=vs_two_pad, vs_one_pad=vs_one_pad)

if __name__ == '__main__':
    path = ME / 'r8_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    for name in sys.argv[1:]:
        try:
            r = CASES[name]()
        except Exception as e:      # noqa: BLE001 - record the failure, go on
            r = dict(error=repr(e), pass_=False)
        r = dict(case=name, image=str(A.drv.CUE), **r)
        print(json.dumps(r))
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
