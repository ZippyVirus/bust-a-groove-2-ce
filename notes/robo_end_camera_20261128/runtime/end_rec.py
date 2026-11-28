"""End-of-match camera recorder (2026-11-28, Robo-Z result shots). VERSUS OBJ1 v OBJ2 on STAGE; runs the song at speed
3 (P1's score held at SCORE1 / P2's at SCORE2 for the last part when given, so the winner is chosen), then logs the
camera, both dancers (position, scale) and the giant state every 0.7 s for SECONDS from the flow-step change, with a
screenshot each time.

  CE:     end_rec.py ce OBJ1 OBJ2 STAGE TAG [SCORE1 SCORE2]       (BAG2CE_CANDIDATE = the image under test; both CPU 80)
  retail: end_rec.py retail OBJ1 OBJ2 STAGE TAG [SCORE1 SCORE2]   (Robo-Z Gold's stage: STAGE is ignored, the game
          picks; both pads idle, the cursors are written directly: the retail card-less select has 10 characters)
"""
import json, os, struct, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
MODE, OBJ1, OBJ2, STAGE, TAG = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
SCORES = (int(sys.argv[6]), int(sys.argv[7])) if len(sys.argv) > 7 else None
SECONDS = float(os.environ.get('END_SECONDS', '25'))
OUT = os.path.join(HERE, 'out', TAG)
os.makedirs(OUT, exist_ok=True)

if MODE == 'ce':
    os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2753/mcp')
    sys.path.insert(0, r'C:\workspace\beta-fixes-20261127\notes\beta_fixes_20261127\runtime')
    sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
    import drv
    import jammer_crash_nav as nav
    call, read, raw, rt = drv.call, drv.read, drv.raw, drv.rt
    shot = lambda name: drv.shot(name, OUT)

    def write(a, data):
        drv.write(a, data)
else:
    import rdrv as d
    import rsel
    call = d.call
    read = lambda a, n=4, signed=False: d.rd(a, n, signed)
    raw = rt = d.mem
    write = d.wr
    shot = lambda name: call('take_screenshot', path=os.path.join(OUT, name + '.png'))


def log(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)


def v3(a):
    return struct.unpack('<3i', raw(a, 12))


def actors():
    out = []
    for i in (0, 2):
        p = read(0x80060E30 + 4 * i)
        if not 0x80000000 <= p < 0x80200000:
            out.append(None); continue
        m = lambda o, n: rt(p + o, n)
        out.append(dict(anchor=struct.unpack('<3i', m(0x1524, 12)), cur=struct.unpack('<3i', m(0x14B8, 12)),
                        scale=struct.unpack('<3i', m(0x14E4, 12)), base=struct.unpack('<3i', m(0x1514, 12)),
                        clip=struct.unpack('<I', m(0x154C, 4))[0], side=m(5, 1)[0], cpu=m(7, 1)[0]))
    return out


def stage_view():
    s = read(0x8008A2C8)
    if not 0x80000000 <= s < 0x80200000:
        return None
    b = rt(s, 8)
    return dict(kind=b[0], view_kind=b[3], view_scale=struct.unpack_from('<h', b, 6)[0])


if MODE == 'ce':
    drv.boot()
    nav.versus(STAGE, OBJ1, OBJ2, tuple(filter(None, os.environ.get('END_P1_KEYS', '').split(','))))
else:
    d.boot(2)
    # g_Save 8004F650 +0x45..0x47: the unlock bits the select derives its mask from (mask = raw ^ 0x7BF); a card-less
    # boot has 0x7BF (ten dancers). Unlock bit = 1 << id for ids 11 (Robo-Z Gold) and up: raw +0x46 bit id - 8.
    for _ in range(120):
        if d.state() == 7:
            break
        d.tap('Start', .8)
    extra = sum(1 << (i - 8) for i in (OBJ1, OBJ2) if 8 <= i < 16)
    write(0x8004F650 + 0x46, bytes([read(0x8004F650 + 0x46, 1) | extra]))
    d.to_select(1); time.sleep(1)
    rsel.choose(OBJ1, 0); d.tap('Cross', 1.0)
    rsel.choose(OBJ2, 1); d.tap('Cross', 1.0, slot=1)
    for _ in range(10):                     # the VS stage choice (as the CE picker): written, then confirmed
        if read(0x80096CBC) == 3:
            break
        d.tap('Cross', .8)
    log('picker', read(0x80096CBC), 'stage', read(0x80096F59, 1))
    time.sleep(1); write(0x80096F59, bytes([STAGE])); time.sleep(.5)
    shot(f'{TAG}_stage')
    d.tap('Cross', .5)
    for _ in range(40):
        if read(0x8005E7BC) == 3 and read(0x8005FC06, 1):
            break
        d.tap('Cross', .8)
call('set_speed', speed=3); call('continue')
t0 = time.monotonic()
while not read(0x8005FC06, 1):
    time.sleep(.3)
    assert time.monotonic() - t0 < 150, 'match did not start'
log('match started', stage_view())
# Experiments: END_PATCH="ADDR=WORD,ADDR=WORD" writes words in RAM once the match runs (runtime addresses).
for item in filter(None, os.environ.get('END_PATCH', '').split(',')):
    a, w = (int(x, 16) for x in item.split('='))
    log('patch', hex(a), hex(int.from_bytes(rt(a, 4), 'little')), '->', hex(w))
    call('write_memory', address=hex(a), data=w.to_bytes(4, 'little').hex())
# robo1 stage (Studio build 2026-11-28): BAG1 event word (EXTRA), BAG1 state eye/target/focus/path/position
PROBE = os.environ.get('END_PROBE')
if PROBE:
    st, ex = (int(x, 16) for x in PROBE.split(','))
    sh = lambda old: st + old - 0x800612B0
while read(0x8005E7BC) == 3 and time.monotonic() - t0 < 420:
    if SCORES and time.monotonic() - t0 > 20:
        write(0x8005FBE8, struct.pack('<2i', *SCORES))
    time.sleep(.5)
log('flow step', read(0x8005E7BC), 'winner', read(0x8005FB89, 1), 'scores', struct.unpack('<2i', raw(0x8005FBE8, 8)),
    'fever', read(0x8005FC81, 1))
call('set_speed', speed=1)
rows = []
t1 = time.monotonic()
i = 0
while time.monotonic() - t1 < SECONDS:
    i += 1
    row = dict(t=round(time.monotonic() - t1, 1), step=read(0x8005E7BC), poses=read(0x8005FBCA, 1),
               fever=read(0x8005FC81, 1), eye=v3(0x8005E538), target=v3(0x8005E4A8), view=stage_view(),
               side11=read(0x801EA08C, 1), actors=actors())
    if PROBE:
        row.update(event=hex(int.from_bytes(rt(ex, 4), 'little')), b1eye=struct.unpack('<3i', rt(sh(0x80061418), 12)),
                   b1target=struct.unpack('<3i', rt(sh(0x80061398), 12)),
                   focus=struct.unpack('<4i', rt(sh(0x80061360), 16)),
                   path=hex(int.from_bytes(rt(sh(0x80061390), 4), 'little')),
                   pos=struct.unpack('<2i', rt(sh(0x80061358), 8)), state=hex(int.from_bytes(rt(sh(0x80061350), 4), 'little')),
                   playing=int.from_bytes(rt(sh(0x80061408), 4), 'little'))
    rows.append(row)
    shot(f'{TAG}_{i:02d}')
    log(row)
    time.sleep(.4)
json.dump(rows, open(os.path.join(OUT, f'{TAG}.json'), 'w'), indent=1)
