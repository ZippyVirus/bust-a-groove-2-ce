"""Game Flow Extension damage map in the current (hung) RAM (NEW CE 2026-11-25). Read-only; run only while no harness
uses the emulator. Per 256-byte block from GFX_MEASURE_LO to GFX_STACK_HI: 'P' = the fill pattern intact, 'E' = equal to
the built extension image, '.' = changed. Writes gfx_damage.json.
    python gfx_damage.py"""
import json, os, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
ENV = json.loads((HERE.parent / 'harness/environment.json').read_text())
os.environ['DUCKSTATION_MCP_URL'] = ENV['endpoint']
os.environ['BAG2CE_CANDIDATE'] = str(Path(ENV['disc']).parent)
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

LO, GUARD, BASE, END, HI = 0x801F5000, 0x801F9000, 0x801FA000, 0x801FE000, 0x801FEC00
PATTERN = (0x3CC35AA5).to_bytes(4, 'little')
img = (Path(ENV['disc']).parent / 'GFX_ENTRY.bin')
image = None
inst = json.loads((Path(ENV['disc']).parent / 'GFX_INSTALL.json').read_text())
for p in (ROOT / 'BAG2_build/generated/ghidra/baseline/Game Flow Extension.bin',):
    image = p.read_bytes()
ram = b''.join(drv.rt(a, 0x800) for a in range(LO, HI, 0x800))
rows = []
for a in range(LO, HI, 0x100):
    blk = ram[a - LO:a - LO + 0x100]
    if blk == PATTERN * 64:
        c = 'P'
    elif BASE <= a < END and image and blk == image[a - BASE:a - BASE + 0x100]:
        c = 'E'
    else:
        c = '.'
    rows.append(c)
line = ''.join(rows)
out = dict(map={hex(LO + i * 0x1000): line[i * 16:(i + 1) * 16] for i in range(len(line) // 16)},
           ext_blocks_changed=sum(1 for i, c in enumerate(line) if BASE <= LO + i * 0x100 < END and c != 'E'),
           first_changed_ext=next((hex(LO + i * 0x100) for i, c in enumerate(line)
                                   if BASE <= LO + i * 0x100 < END and c != 'E'), None),
           install_keys=list(inst)[:20])
(HERE / 'gfx_damage.json').write_text(json.dumps(out, indent=1))
print(json.dumps(out, indent=1))
