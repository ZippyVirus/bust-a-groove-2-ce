"""Round 3 (2026-11-22, user): VERSUS P2 waits until P1 has chosen (the CPU) or controller 2 presses a button, grows in
as Comet, the grid tag says CPU, and the CPU's difficulty opens a CPU LEVEL box (10..90, 30 first) whose level is P2's
CPU level in the match. NEW CE driver for my own DuckStation (C:/workspace/ds_versus_cpu_20261120, MCP 2517, private
card), cold boot.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python vsjoin_rt.py cpu|human

cpu   ([Pad2] Type = None, or a pad that is never pressed): P2 hidden at entry, P1 picks Heat, P2 grows in as the CPU on
      Comet, the CPU tag in VRAM, controller 1 steers P2 to Strike, its command box, Cross: the CPU LEVEL box at 30,
      Down: 40, Up Up Up: 10 (the end), Down Down: 30, Triangle: the command box again, Cross, Down, Cross: decided at
      40; the stage select, Heat's stage, the match: P2's override 40 (800527FD) and VERSUS_CPU 2.
human ([Pad2] Type = DigitalController): P2 hidden at entry although controller 2 is in; controller 2's Start: P2
      joins (VERSUS_CPU 0, Comet growing in, the 2P tag in VRAM), both pick, the stage select, the match (VERSUS_CPU 0,
      override untouched).
square ([Pad2] DigitalController, 2026-11-22 "Square ... back to a CPU, even for player 1"): controller 2 joins; its
      Square: P2 the CPU (1, the CPU tag); its Cross: a player again (0); P1's Square: P1 the CPU (0x11, P1's CPU tag);
      P2 picks; controller 2 steers P1 to Strike, its command box, the CPU LEVEL box on the left, Down, Cross: locked
      (0x12, P1's override 40); the stage select, the match with P1 the CPU.
onep  (ONE PLAYER): the RANDOM cell's Tengoku Mix name (screenshot), the 1P select loading as before.
persist ([Pad2] None, 2026-11-22 "the selected cpu level persists ... the cursor is already highlighted on the last
      selected"): P1 picks, the CPU's command box, CPU LEVEL at 30 (or the kept level), Up/Down to 60, Cross: locked at 60
      (save tail byte 52 = 60); the CPU's "Cpu" emblem (screenshot); back out to the title, VERSUS again: both cursors'
      level 60, the box opens on 60 (screenshot).
card  ([Pad2] None): the CPU locked at a level other than the kept one, back to the title, Options > SOUND OPTION >
      SOUNDTRACK and out again (that screen writes the card when the save tail changed, and the level is in the tail),
      then a cold boot: the tail's level after the card load (the private card changes; restore it afterwards).
Screenshots shots/vj_*, results appended to vsjoin_rt.json.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ME.parents[2] / 'tools'))
import drv
from drv import read, rt, tap, call, shot, boot, wait, cursor
import versus_level_art as A

SHOTS = ME / 'shots'
STATE, PAUSE = 0x8005E7B4, 0x8005FC07
SCREEN, CURSORS, PANELS, BOX = 0x80096CBC, 0x80096EFC, 0x80096F5C, 0x800969D0   # overlay: runtime = Studio
VCPU, OVERRIDE = 0x8001F7DE, 0x800527FC
TAG = A.TAG_RECT


def p2():
    c = rt(CURSORS + 0x20, 0x20)
    return dict(index=c[0x1A], state=c[0x1E], level=c[0x1D], anim=c[0x18],
                x=struct.unpack('<h', rt(PANELS + 0xC, 2))[0], box_h=struct.unpack('<h', rt(BOX + 0x12, 2))[0],
                vcpu=rt(VCPU, 2).hex(), override=rt(OVERRIDE, 2).hex())


def tag_texels(side=1):
    """'cpu', 'own' or 'other': the side's grid tag in VRAM (5 x 8 words at 544, 376 + 8 * side)."""
    r = call('read_vram_region', x=TAG[0], y=TAG[1] + 8 * side, width=TAG[2], height=TAG[3])
    from PIL import Image
    img = Image.open(r['output_path']).convert('RGBA')
    px = img.load()
    got = [[px[x, y] for x in range(TAG[2])] for y in range(TAG[3])]
    t = A.tags()
    pk = lambda a: A.pack4(a).tolist()
    # compare as the 16-bit words the region tool shows (RGB555 + mask): rebuild the expected words' colour
    def rgba(w):
        return ((w & 31) << 3, (w >> 5 & 31) << 3, (w >> 10 & 31) << 3)
    for name, a in (('cpu', t[f'cpu{side + 1}']), ('own', t[f'{side + 1}p'])):
        want = [[rgba(w) for w in row] for row in pk(a)]
        if all(abs(got[y][x][k] - want[y][x][k]) <= 8 for y in range(TAG[3]) for x in range(TAG[2]) for k in range(3)):
            return name
    return 'other'


def p1():
    c = rt(CURSORS, 0x20)
    return dict(index=c[0x1A], state=c[0x1E], level=c[0x1D], vcpu=rt(VCPU, 2).hex(), override=rt(OVERRIDE, 2).hex())


def to_select():
    boot(speed=3)
    tap('Down', .4)
    tap('Cross', 1.5)
    wait(STATE, 13, 20)
    time.sleep(1.5)
    call('set_speed', speed=1)


def samples(seconds, step=.05, f=p2):
    out, end = [], time.monotonic() + seconds
    while time.monotonic() < end:
        out.append(f())
        time.sleep(step)
    return out


def match(out):
    until = time.monotonic() + 60
    while time.monotonic() < until and read(STATE) == 13:
        time.sleep(.5)
    t0, s = time.monotonic(), []
    while time.monotonic() - t0 < 20:
        s.append((round(time.monotonic() - t0, 1), read(STATE), read(PAUSE, 1), rt(VCPU, 1)[0], rt(OVERRIDE + 1, 1)[0]))
        time.sleep(1)
    out['match'] = s
    shot('vj_match_' + out['case'], SHOTS)


def cpu_case():
    out = dict(case='cpu', image=str(drv.CUE))
    to_select()
    out['entry'] = p2()
    shot('vj_cpu_entry', SHOTS)
    tap('Cross', .8)                                            # P1: Heat
    shot('vj_cpu_p1_command', SHOTS)
    call('press_button', button='Cross', slot=0, duration_frames=3)   # its command mode: decided
    out['grow'] = samples(.4)
    call('release_button', button='Cross', slot=0)
    shot('vj_cpu_grow', SHOTS)
    time.sleep(.6)
    out['joined'] = p2()
    out['tag'] = tag_texels(1)
    shot('vj_cpu_joined', SHOTS)
    tap('Right', .6)                                            # controller 1 steers the CPU: Comet -> right neighbour
    tap('Left', .6); tap('Left', .6)
    out['steered'] = p2()
    tap('Cross', 1.0)                                           # the CPU's dancer: its command box
    shot('vj_cpu_command', SHOTS)
    out['command'] = p2()
    tap('Cross', 1.0)                                           # its difficulty: the CPU LEVEL box
    out['box'] = p2()
    shot('vj_cpu_level30', SHOTS)
    tap('Down', .6); out['down'] = p2()
    shot('vj_cpu_level40', SHOTS)
    for _ in range(3):
        tap('Up', .4)
    out['up3'] = p2()
    shot('vj_cpu_level10', SHOTS)
    tap('Down', .4); tap('Down', .4)
    out['back_to_30'] = p2()
    tap('Triangle', 1.0)
    out['triangle'] = p2()
    shot('vj_cpu_command_again', SHOTS)
    tap('Cross', 1.0); tap('Down', .5); tap('Cross', .2)
    out['decided'] = p2()
    time.sleep(1.5)
    out['stage'] = dict(p2(), state=struct.unpack('<i', rt(SCREEN, 4))[0])
    shot('vj_cpu_stage', SHOTS)
    tap('Cross', .2)                                            # the stage (the one under the cursor)
    match(out)
    return out


def human_case():
    out = dict(case='human', image=str(drv.CUE))
    to_select()
    out['entry'] = p2()
    shot('vj_human_entry', SHOTS)
    tap('Right', .6)                                            # controller 1 moves P1: P2 still waiting
    out['p1_moved'] = p2()
    call('press_button', button='Start', slot=1, duration_frames=3)   # controller 2: P2 joins
    out['grow'] = samples(.4)
    call('release_button', button='Start', slot=1)
    time.sleep(.6)
    out['joined'] = p2()
    out['tag'] = tag_texels(1)
    shot('vj_human_joined', SHOTS)
    tap('Right', .6, slot=1)                                    # controller 2 moves P2
    out['p2_moved'] = p2()
    tap('Cross', .8); tap('Cross', .8)                          # P1 decides
    tap('Cross', .8, slot=1)                                    # P2: its command box (the native one)
    out['p2_command'] = p2()
    shot('vj_human_command', SHOTS)
    tap('Cross', 1.0, slot=1)
    out['p2_decided'] = p2()
    time.sleep(1.5)
    out['stage'] = dict(p2(), state=struct.unpack('<i', rt(SCREEN, 4))[0])
    shot('vj_human_stage', SHOTS)
    tap('Cross', .2)
    match(out)
    return out


def square_case():
    out = dict(case='square', image=str(drv.CUE))
    to_select()
    call('press_button', button='Start', slot=1, duration_frames=3)   # controller 2 joins
    time.sleep(.2)
    call('release_button', button='Start', slot=1)
    time.sleep(1.0)
    out['joined'] = p2()
    tap('Square', .6, slot=1)                                   # P2 to the CPU
    out['p2_square'] = dict(p2(), tag=tag_texels(1))
    shot('vj_sq_p2cpu', SHOTS)
    tap('Cross', .8, slot=1)                                    # controller 2 takes it back (the press only joins)
    out['p2_back'] = dict(p2(), tag=tag_texels(1))
    tap('Square', .8)                                           # P1 to the CPU
    out['p1_square'] = dict(p1(), tag1=tag_texels(0), tag2=tag_texels(1))
    shot('vj_sq_p1cpu', SHOTS)
    tap('Cross', .8, slot=1); tap('Cross', 1.0, slot=1)         # P2 picks Comet, its command mode
    out['p2_decided'] = p2()
    tap('Left', .6, slot=1)                                     # controller 2 steers P1: Heat -> left (wraps)
    out['p1_steered'] = p1()
    tap('Cross', 1.0, slot=1)                                   # P1's dancer: its command box
    out['p1_command'] = p1()
    shot('vj_sq_p1_command', SHOTS)
    tap('Cross', 1.0, slot=1)                                   # its difficulty: the CPU LEVEL box (left)
    out['p1_box'] = dict(p1(), box_h=p2()['box_h'])
    shot('vj_sq_p1_level', SHOTS)
    tap('Down', .6, slot=1)
    tap('Cross', .2, slot=1)
    out['p1_decided'] = p1()
    time.sleep(1.5)
    out['stage'] = dict(p1(), screen=struct.unpack('<i', rt(SCREEN, 4))[0])
    shot('vj_sq_stage', SHOTS)
    tap('Cross', .2, slot=1)
    match(out)
    return out


def tail_level():
    import soundtrack_pick, soundtrack_songs
    return rt(soundtrack_pick.song_ram() + 4 + soundtrack_songs.CPU_LEVEL_AT, 1)[0]


def to_cpu_box():
    tap('Cross', .8); tap('Cross', 1.2)                         # P1: Heat, decided; the CPU grows in
    tap('Cross', 1.0)                                           # the CPU's dancer (Comet): its command box
    tap('Cross', 1.0)                                           # its difficulty: the CPU LEVEL box


def persist_case():
    out = dict(case='persist', image=str(drv.CUE))
    to_select()
    out['entry'] = dict(p2(), tail=tail_level())
    to_cpu_box()
    out['box'] = p2()
    for _ in range(6):
        if p2()['level'] >= 60:
            break
        tap('Down', .4)
    out['at60'] = p2()
    shot('vj_persist_60', SHOTS)
    tap('Cross', 1.5)
    out['locked'] = dict(p2(), tail=tail_level())
    shot('vj_persist_emblem', SHOTS)
    for _ in range(3):                                          # stage select -> CPU back -> P1 back -> the title
        tap('Triangle', 1.2)
    until = time.monotonic() + 20
    while time.monotonic() < until and read(STATE) == 13:
        time.sleep(.3)
    out['left'] = dict(state=read(STATE), tail=tail_level())
    time.sleep(2)
    for _ in range(20):
        if read(STATE) == 7:
            break
        tap('Start', .6)
    tap('Down', .4)
    tap('Cross', 1.5)
    wait(STATE, 13, 20)
    time.sleep(1.5)
    out['again'] = dict(p2(), p1_level=rt(CURSORS + 0x1D, 1)[0], tail=tail_level())
    to_cpu_box()
    out['box_again'] = p2()
    shot('vj_persist_again', SHOTS)
    return out


def card_case():
    sys.path.insert(0, str(ME.parents[2] / 'notes/soundtrack_menu_20261118/runtime'))
    import st
    out = dict(case='card', image=str(drv.CUE))
    to_select()
    to_cpu_box()
    want = 80 if p2()['level'] != 80 else 50
    for _ in range(9):
        lv = p2()['level']
        if lv == want:
            break
        tap('Down' if lv < want else 'Up', .4)
    tap('Cross', 1.5)
    out['locked'] = dict(p2(), tail=tail_level(), want=want)
    for _ in range(3):
        tap('Triangle', 1.2)
    until = time.monotonic() + 20
    while time.monotonic() < until and read(STATE) == 13:
        time.sleep(.3)
    time.sleep(2)
    for _ in range(20):
        if read(STATE) == 7:
            break
        tap('Start', .6)
    time.sleep(1)
    st.to_sound_options(0)
    st.open_soundtrack()
    tap('Triangle', 1.0)                                        # leave: the card save at the exit fade's dark frame
    until = time.monotonic() + 30
    while time.monotonic() < until and read(STATE) == 13:
        time.sleep(.3)
    time.sleep(4)
    out['left_soundtrack'] = dict(state=read(STATE), tail=tail_level())
    boot(speed=3)                                               # cold boot: the card load fills the tail
    out['after_boot'] = dict(tail=tail_level())
    return out


def onep_case():
    out = dict(case='onep', image=str(drv.CUE))
    boot(speed=3)
    tap('Cross', 1.5)
    t0 = time.monotonic()
    wait(STATE, 13, 30)
    out['select_load_s'] = round(time.monotonic() - t0, 1)
    time.sleep(1.5)
    call('set_speed', speed=1)
    tap('Left', .5); tap('Up', .8)                              # Strike, RANDOM (wrap)
    out['cursor'] = cursor(0)
    shot('vj_1p_random', SHOTS)
    return out


if __name__ == '__main__':
    SHOTS.mkdir(exist_ok=True)
    path = ME / 'vsjoin_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    r = dict(human=human_case, square=square_case, onep=onep_case, persist=persist_case, card=card_case).get(
        (sys.argv[1:] or ['cpu'])[0], cpu_case)()
    print(json.dumps(r))
    log.append(r)
    path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
