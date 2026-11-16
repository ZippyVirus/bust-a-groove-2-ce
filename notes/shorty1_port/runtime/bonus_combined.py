"""The lamp/lottery bonus cases of notes/stage_bonus_bridge_20261109/runtime/bonus_rt.py on an image that has Shorty
(1G)'s stage: her stage 21 sits at ring slot 4, so every later slot moved by one, and her stage is a case of its own.
    set DUCKSTATION_MCP_URL / BAG2CE_CANDIDATE, then: python bonus_combined.py shorty1 comet heat1 ...
Results land beside bonus_rt.py (its Case class): <case>_results.json there."""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'stage_bonus_bridge_20261109/runtime'))
import bonus_rt as B
import json
ring = json.loads((B.ROOT / 'tools/bag1_ports.json').read_text(encoding='utf-8'))['stage_ring']
slot = lambda stage: ring.index(stage)
H, K = B.HIRO, B.KITTY
B.CASES.update({
    'shorty1': (H, K, slot(21), 599),
    'heat1': (H, K, slot(17), 230), 'strike1': (H, K, slot(18), 152), 'kelly1': (H, K, slot(20), 591),
    'frida': (H, K, slot(13), 41), 'hamm': (H, K, slot(14), 49), 'pinky': (H, K, slot(15), 150),
    'gaso': (H, K, slot(16), 210),
})
print({k: v[2] for k, v in B.CASES.items()}, flush=True)
B.main()
