"""Dump the current fault (NEW CE 2026-11-25): COP0, code around EPC, the HUD popup records and the lamp meter.
Read-only; run only while no harness uses the emulator. Writes fault_dump.json.
    python fault_dump.py"""
import json, os, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
ENV = json.loads((HERE.parent / 'harness/environment.json').read_text())
os.environ['DUCKSTATION_MCP_URL'] = ENV['endpoint']
os.environ['BAG2CE_CANDIDATE'] = str(Path(ENV['disc']).parent)
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

c = drv.call('get_cop0_state')
epc = int(c['EPC'], 16)
out = dict(cop0=c, code=drv.call('disassemble', address=hex(epc - 0x60), count=40),
           popups=drv.rt(0x8009EF70, 0x44C).hex(), lampmeter=drv.rt(0x8009EE80, 0xF0).hex(),
           arena_head=drv.rt(0x8009F3C0, 0x40).hex())
(HERE / 'fault_dump.json').write_text(json.dumps(out, indent=1))
print({k: v for k, v in c.items() if k in ('EPC', 'BadVaddr', 'BADV', 'cause', 'SR')})
for l in out['code']:
    print(l['address'], l['bytes'], l['instruction'], l.get('comment', '')[:80])
