"""Runtime checks of Hiro's JPN restore on the candidate. Cold boots, real pad input, no save states.

    python notes/hiro_jp_restore/runtime/hiro_rt.py vs_p1 vs_p2 one_player

Loaded data is compared with retail JPN and USA: JP-only mesh windows must be in RAM and US-only windows
absent, and the icon cell in VRAM must be the JPN one. Matches are left unfinished, so the card is not written.
Results: runtime/<mode>_results.json and runtime/shots/.
"""
import json
import sys
import time
from pathlib import Path

THIS = Path(__file__).resolve().parent
sys.path.insert(0, str(THIS.parents[2] / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(THIS.parents[2] / 'tools'))
from css import *  # noqa: E402,F401,F403  (boot, tap, read, raw, rt, call, choose, shot, wait, STATE, SELECT, PACKED ...)
import hiro_jp  # noqa: E402

HERE, ROOT = THIS, THIS.parents[2]    # css's star import also defines these names

HIRO, KITTY = 8, 7
SHEET = (960, 176, 64, 80)      # VRAM rectangle of the expanded icon sheet (test_ported_presentation)
SHEET_PREFIX_ROWS = 24          # rows CE adds above the retail sheet
P2_SLOT_HEADER = 0x80155234     # P2 slot: P1 has overrun if this is not DFS_
SHOTS = HERE / 'shots'
SHOTS.mkdir(parents=True, exist_ok=True)


def retail(region):
    return (ROOT / 'extracted' / region / 'BUST2.BIN').read_bytes()


US, JP = retail('USA'), retail('JPN')
US_TOC, JP_TOC = hiro_jp.table(US), hiro_jp.table(JP)
US_MESH = hiro_jp.children(hiro_jp.entry(US, US_TOC, 131))[0]
JP_MESH = hiro_jp.children(hiro_jp.entry(JP, JP_TOC, 97))[0]


def only_in(mesh, other, size=48, step=512):
    """Windows of mesh that do not occur in other; vertex data survives the loader's pointer fixups."""
    return [mesh[o:o + size] for o in range(1024, len(mesh) - size, step) if mesh[o:o + size] not in other]


JP_ONLY, US_ONLY = only_in(JP_MESH, US_MESH), only_in(US_MESH, JP_MESH)


def cell_of(sheet):
    start, stride, _ = hiro_jp.tim_pixels(sheet)
    return [sheet[start + y * stride + hiro_jp.CELL_COLS[0]:start + y * stride + hiro_jp.CELL_COLS[1]] for y in range(*hiro_jp.CELL_ROWS)]


JP_CELL = cell_of(hiro_jp.children(hiro_jp.entry(JP, JP_TOC, hiro_jp.ATTACK_SHEET[1]))[0])
US_CELL = cell_of(hiro_jp.children(hiro_jp.entry(US, US_TOC, hiro_jp.ATTACK_SHEET[0]))[0])


class Case:
    def __init__(self, mode):
        self.mode, self.result = mode, dict(mode=mode, checks=[], states=[])

    def check(self, name, ok, **info):
        self.result['checks'].append(dict(name=name, ok=bool(ok), **info))
        print(('PASS ' if ok else 'FAIL ') + name, info or '', flush=True)

    def save(self, name):
        shot(f'{self.mode}_{name}', SHOTS)

    def finish(self):
        (HERE / f'{self.mode}_results.json').write_text(json.dumps(self.result, indent=1) + '\n')
        return [c['name'] for c in self.result['checks'] if not c['ok']]

    def wait_gameplay(self, seconds=90):
        end = time.monotonic() + seconds
        last = None
        while time.monotonic() < end:
            s = read(STATE)
            if s != last:
                self.result['states'].append([round(time.monotonic()), s])
                last = s
            if s in (15, 19) and 20 < read(0x8005F7C0, 2) < 0x8000:    # 15: campaign match, 19: VS match
                return True
            time.sleep(.4)
        return False

    def loaded(self, side_name):
        """Mesh identity in RAM and the icon cell in VRAM, during play."""
        dump = SHOTS.parent / f'{self.mode}.ram'
        call('read_memory', address='0x80000000', size=2097152, path=str(dump))
        ram = dump.read_bytes()
        dump.unlink()
        jp_hits, us_hits = sum(w in ram for w in JP_ONLY), sum(w in ram for w in US_ONLY)
        self.check(f'{side_name}: JPN mesh data in RAM', jp_hits > 0, jp_only_found=jp_hits, jp_only_windows=len(JP_ONLY))
        self.check(f'{side_name}: no USA-only mesh data in RAM', us_hits == 0, us_only_found=us_hits, us_only_windows=len(US_ONLY))
        x, y, w, h = SHEET
        info = call('read_vram_region', x=x, y=y, width=w, height=h, format='raw')
        vram = Path(info['output_path']).read_bytes()
        rows = [vram[(SHEET_PREFIX_ROWS + r) * w * 2 + hiro_jp.CELL_COLS[0]:(SHEET_PREFIX_ROWS + r) * w * 2 + hiro_jp.CELL_COLS[1]] for r in range(*hiro_jp.CELL_ROWS)]
        self.check(f'{side_name}: VRAM icon cell equals retail JPN', rows == JP_CELL)
        self.check(f'{side_name}: VRAM icon cell differs from retail USA', rows != US_CELL)


def beat_moves(seconds=5):
    a = read(0x8005F7C0, 2)
    time.sleep(seconds)
    b = read(0x8005F7C0, 2)
    return b != a, a, b


def versus(case, p1, p2, expected_hiro_side):
    boot(speed=2)
    two_player()
    time.sleep(1)
    choose(p1, side=0)
    choose(p2, side=1)
    tap('Cross', .8, 0)
    tap('Cross', .6, 0)
    tap('Cross', .8, 1)
    tap('Cross', 1.5, 1)
    for _ in range(25):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1)
    tap('Cross', .3)
    case.check('gameplay reached beat 20', case.wait_gameplay())
    packed = raw(PACKED, 2)
    case.check(f'Hiro packed on side {expected_hiro_side + 1}', packed[expected_hiro_side] & 31 == HIRO, packed=packed.hex())
    case.loaded(f'P{expected_hiro_side + 1} Hiro')
    if expected_hiro_side == 0:
        case.check('P2 slot header intact', rt(P2_SLOT_HEADER, 4) == b'DFS_')
    for n in range(6):
        time.sleep(4)
        case.save(f'match_{n}')
    moving, a, b = beat_moves()
    case.check('match still running', moving, beats=[a, b])


def one(case):
    boot(speed=2)
    one_player()
    time.sleep(1)
    choose(HIRO)
    case.save('select')
    tap('Cross', 1.0)
    tap('Cross', 1.5)
    end = time.monotonic() + 40
    while time.monotonic() < end and read(STATE) == 13:
        time.sleep(.2)
    case.check('left character select', read(STATE) != 13, state=read(STATE))
    case.check('Hiro committed', read(0x8005FB90, 4, signed=True) == HIRO, player=read(0x8005FB90, 4, signed=True))
    time.sleep(6)
    case.save('route_or_loading')
    case.check('campaign gameplay reached beat 20', case.wait_gameplay(100))
    case.loaded('1P Hiro')
    case.check('P2 slot header intact', rt(P2_SLOT_HEADER, 4) == b'DFS_')
    for n in range(4):
        time.sleep(4)
        case.save(f'match_{n}')
    moving, a, b = beat_moves()
    case.check('match still running', moving, beats=[a, b])


def main():
    failures = {}
    for mode in sys.argv[1:]:
        print('=== ', mode, flush=True)
        case = Case(mode)
        try:
            if mode == 'vs_p1':
                versus(case, HIRO, KITTY, 0)
            elif mode == 'vs_p2':
                versus(case, KITTY, HIRO, 1)
            elif mode == 'one_player':
                one(case)
            else:
                raise SystemExit(f'unknown mode {mode}')
        except Exception as error:
            case.check('completed without exception', False, error=repr(error))
        failures[mode] = case.finish()
    print('FAILED' if any(failures.values()) else 'ALL PASS', failures, flush=True)
    boot(speed=1)      # leave the candidate at the title for the user


if __name__ == '__main__':
    main()
