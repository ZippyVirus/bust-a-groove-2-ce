"""Compile the shared camera.c for all four ported stages and print each room's use (no Studio, no disc).

    python camera_sizes.py [--out DIR]

Frida: tools/ce_c_functions.compile_functions() (its FridaCamera_Update 0x800 and FridaCamera_Angle
0x100 rooms). Hamm: bag1_stage_presentation.hamm_camera() (HAMM_CAMERA_C..HAMM_CAMERA_END).
Pinky / Gas-O: compile_camera() at the candidate's camera_c base with their camera block's
state/extras (from the candidate's camera ELFs); their room ends at the stage window 801F0000,
after the rest of the stage body. Also writes Gas-O's code/symbols for the RAM emulation.
"""
import json, os, struct, sys
from pathlib import Path
WT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(WT/'tools'))
OUT = Path(sys.argv[sys.argv.index('--out') + 1]) if '--out' in sys.argv else Path(__file__).resolve().parent/'out'/'build'
OUT.mkdir(parents=True, exist_ok=True)
import bag1_stage_presentation as sp
import ce_c_functions as cf

res = {}
payload, symbols, info = cf.compile_functions()
for n in ('FridaCamera_Update', 'FridaCamera_Angle'):
    size = len(bytes.fromhex(info['relocated_bytes'][n]).rstrip(b'\0'))
    room = cf.RELOCATED[n][2]
    res['frida ' + n] = (size, room)
code, sym = sp.hamm_camera()
res['hamm'] = (len(code), sp.HAMM_CAMERA_END - sp.HAMM_CAMERA_C)
# base, camera block, state, extras, solo ticks (candidate stage reports / camera ELFs)
for name, base, cbase, state, extras, solo in (
        ('pinky', 0x801E7580, 0x801E4030, 0x801E68FC, 0x801E7234, 479),   # solo ticks: size only
        ('gaso', 0x801E94F0, 0x801E5FA8, 0x801E8874, 0x801E91AC, 410)):
    creport = dict(state=hex(state), extras=hex(extras), solo_ticks=solo)
    code, sym = sp.compile_camera(base, cbase, creport, OUT/name)
    res[name] = (len(code), 0x801F0000 - base)
    (OUT/f'{name}_camera.bin').write_bytes(code)
    (OUT/f'{name}_symbols.json').write_text(json.dumps({k: hex(v) for k, v in sym.items()}, indent=1))
for k, (size, room) in res.items():
    print(f'{k:28s} {size:5d} / {room:5d} bytes, {room - size:5d} free')
