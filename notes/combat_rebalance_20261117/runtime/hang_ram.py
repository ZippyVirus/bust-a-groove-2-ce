"""Read the hung game's RAM around the bad mesh record (NEW CE 2026-11-25, disc ad soak run 1: Mesh_Draw got
s0 = 8009F814 in the stage arena (GFX_CARRY 8009F3C0) with code-like fields). Read-only; run only while no harness
uses the emulator. Writes hang_ram.json.
    python hang_ram.py [mesh_address] [sp]"""
import json, os, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
ENV = json.loads((HERE.parent / 'harness/environment.json').read_text())
os.environ['DUCKSTATION_MCP_URL'] = ENV['endpoint']
os.environ['BAG2CE_CANDIDATE'] = str(Path(ENV['disc']).parent)
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

mesh = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x8009F814
sp = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x801EA5E0
ext = (Path(ENV['disc']).parent / 'files').exists() and (ROOT / 'BAG2_build/generated/ghidra/baseline/Game Flow Extension.bin')
out = {}
ram = drv.rt(0x8009F3C0, 0x1000)
out['arena_head'] = ram[:0x40].hex()
img = ext.read_bytes() if ext else b''
# where in the extension image (carried at 8009F3E0) does the record's neighbourhood come from, if at all
at = mesh - 0x8009F3C0
win = ram[at:at + 0x40]
out['record'] = ram[at:at + 0xC0].hex()
out['record_equals_carried_image'] = img[at - 0x20:at - 0x20 + 0x40] == win if img else None
out['record_found_in_image_at'] = img.find(win[:16]) if img else None
frame = drv.rt(sp, 0x900)
out['frame_tail'] = {hex(sp + o): '%08X' % int.from_bytes(frame[o:o + 4], 'little') for o in range(0x840, 0x900, 4)}
out['arena_words_equal_image'] = sum(1 for o in range(0x20, 0x1000, 4) if img and ram[o:o + 4] == img[o - 0x20:o - 0x20 + 4])
(HERE / 'hang_ram.json').write_text(json.dumps(out, indent=1))
print(json.dumps({k: v for k, v in out.items() if k != 'record'}, indent=1)[:2500])
print('record', out['record'][:192])
