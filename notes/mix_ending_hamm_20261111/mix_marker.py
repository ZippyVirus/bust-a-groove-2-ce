"""Live Mix timing-marker check (user report 2026-11-10: in Mix, face presses still raised the marker).
Task DuckStation, cold boot, DEBUG > STAGE SELECT ring slot 0, P1 human (Heat), P2 CPU 80. In RAM:
TWEAKS timing display FULL (CE_TimingMode 800946D0 = 2) and P1 command mode Mix (8005FBBC = 1), set
before the first command. Each new P1 command: if its entry holds a face step, clear P1's marker
(CE_TimingState 800958CC +3), press that face button with nothing entered and read the marker
(expect none); an arrow-only command: press its final face early (expect a marker, as Normal). Then
the same in Normal mode (expect a marker). Output mix_marker.json."""
import json, os, struct, sys, time
from pathlib import Path
OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[1]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2381/mcp')
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime')); sys.path.insert(0, str(ROOT / 'tools'))
import drv
from drv import *            # noqa
MODE_TIMING, STATE, MODE = 0x800946D0, 0x800958CC, 0x8005FBBC
SIDE, ANIM = 0x8005FC18, 0x8005E2E8
FORCE_CMD = int(os.environ.get('FORCE_CMD', '0'))
FACES = {0x10: 'Triangle', 0x20: 'Circle', 0x40: 'Cross', 0x80: 'Square'}

# The capacity relayout moves both command tables (tools/native_tables.py layout(); the build patches
# every reader, marker_mask's included): read them, and the overlay lists, at raw runtime addresses.
import native_tables as N
N.layout()
SHORT, LONG = (next(t.new for t in N.TABLES if t.name == n) for n in ('CommandTableShort', 'CommandTableLong'))
def rt32(a): return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(a), size=4)['data']), 'little')
def rt16(a): return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(a), size=2)['data']), 'little')
def seq_of(cmd, mode):
    actor = read(0x80060E30, 4)
    who, side = bytes.fromhex(call('read_memory', address=hex(actor + 4), size=2)['data'])
    at = who * 8 + mode * 2 + side
    if 1 <= cmd <= 42: table, idx = rt32(SHORT + at * 4), cmd
    elif 50 <= cmd <= 80: table, idx = rt32(LONG + at * 4), cmd - 50
    else: return None
    p = rt32(table + idx * 4); out = []
    while True:
        v = rt16(p)
        if not v: return out
        out.append(v); p += 2

boot(); debug_stage(0, p2_cpu=80)
wait(0x8005E7B4, 15, 90)
write(MODE_TIMING, bytes([2])); write(MODE, bytes([1]))
results, seen, normal = [], set(), 0
t0 = time.monotonic()
while time.monotonic() - t0 < 200 and read(0x8005E7B4) == 15:
    mode = read(MODE, 1)
    cmd = read(SIDE + 2, 2); beat = read(0x8005F7C0, 2); entered = read(ANIM + 0x10, 1, True)
    if cmd and (cmd, beat // 4) not in seen and entered == 0 and read(0x8005FB4A, 1) in (1, 3):
        seen.add((cmd, beat // 4))
        s = seq_of(cmd, mode)
        # FORCE_CMD (forced state, not chart play): offer that command id instead, length from its list,
        # so the face-entry gate meets real pad input (Heat's Mix 39: Left Right Up Triangle Up, Triangle).
        if FORCE_CMD and mode == 1 and s is not None and not any(v & 0xF0 for v in s[1:]):
            forced = seq_of(FORCE_CMD, mode)
            if forced:
                write(SIDE + 2, struct.pack('<H', FORCE_CMD)); write(SIDE + 8, bytes([len(forced)]))
                cmd, s = FORCE_CMD, forced
                seen.add((cmd, beat // 4))
        if s:
            entry = s[1:]                              # stored final-first: s[0] is the final
            faces = [v for v in entry if v & 0xF0]
            press = faces[0] & 0xF0 if faces else s[0] & 0xF0
            if press in FACES:
                write(STATE + 3, b'\0')
                tap(FACES[press], .12)
                time.sleep(.15)
                got = read(STATE + 3, 1)
                after = read(SIDE + 2, 2)
                if after != cmd:                      # the bar ended: the press met the next command
                    s2 = seq_of(after, mode) or []
                    faces = [v for v in s2[1:] if v & 0xF0]
                want = 0 if (mode == 1 and faces) else 1
                r = dict(beat=beat, mode=mode, cmd=cmd, seq=[hex(v) for v in s], face_entry=bool(faces), cmd_after=after,
                         pressed=FACES[press], marker=got, expect=want, ok=bool(got) == bool(want))
                results.append(r); print(r, flush=True)
                if mode == 1 and sum(1 for x in results if x['mode'] == 1 and x['face_entry']) >= 4 and \
                        any(x['mode'] == 1 and not x['face_entry'] for x in results):
                    write(MODE, bytes([0])); normal = beat
                if mode == 0 and sum(1 for x in results if x['mode'] == 0) >= 3:
                    break
    time.sleep(.03)
call('set_speed', speed=1)
(OUT / f"mix_marker{'_force' if FORCE_CMD else ''}.json").write_text(json.dumps(dict(image=str(drv.CUE), results=results), indent=1) + '\n')
print('ALL OK' if results and all(r['ok'] for r in results) else 'CHECK', len(results))
