import sys, json
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bonus_rt as B
ring = json.loads((B.ROOT / 'tools/bag1_ports.json').read_text(encoding='utf-8'))['stage_ring']
slot = lambda stage: ring.index(stage)
H, K = B.HIRO, B.KITTY
B.CASES.update({'heat1': (H, K, slot(17), 230), 'robo1': (H, K, slot(25), 631), 'shorty1': (H, K, slot(21), 599),
                'comet': (H, K, slot(2), None)})
print({k: v[2] for k, v in B.CASES.items()}, flush=True)
B.main()