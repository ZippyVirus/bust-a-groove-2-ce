"""Offline import of the DEBUG page C (tools/options_menus/cpu_level.c) into this checkout's export only.

tools/options_menus/cpu_level.py plans the guarded edits; this writes them with widescreen.write_offline (no
canonical Studio), records the allocation, and refreshes decomp/options/cpu_level_import.json.

    python notes/combat_rebalance_20261117/tools/import_cpu_level_offline.py
"""
import hashlib, json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'tools/options_menus')]
import cpu_level as C
import widescreen as W

p = C.make()
W.write_offline(p)
alloc = (C.WORK / 'allocation.next.bin').read_bytes()
(C.WORK / 'allocation.bin').write_bytes(alloc)
low = (C.WORK / 'cpu_level_low.bin').read_bytes()
r = ROOT / 'decomp/options/cpu_level_import.json'
d = json.loads(r.read_text())
d['date'] = '2026-11-18'
for k in d['sources']:
    d['sources'][k] = hashlib.sha256((ROOT / k).read_bytes()).hexdigest()
d['allocation']['sha256'] = hashlib.sha256(alloc).hexdigest()
d['strings'] = {'component': 'CE Options Menus', 'range': '800A7410..800A74FF',
                'sha256': hashlib.sha256(low + bytes(C.LOW_LIMIT - C.LOW - len(low))).hexdigest()}
rec = json.loads((C.WORK / 'symbols.json').read_text())
d['symbols'] = {k: '%08X' % v for k, v in rec['menu'].items() if k.startswith('CE_')}
d['chained'] = {k: '%08X' % v for k, v in rec['bindings_previous'].items()}
d['override_bytes']['combat_rules'] = '800527FE'
d['override_bytes']['combat_rules_values'] = '0 REVISED (rebalance), 1 CLASSIC'
d.pop('studio_edits', None)
d['note_2026_11_18'] = ('DEBUG row 4 COMBAT RULES (combat rebalance). Strings in 800A7410..800A74FF; entries kept at '
                        '800A7800/800A7970 (widescreen chains to them); chain head 800A0000/10 left to the later wrappers. '
                        'Written offline into this checkout\'s patches/ghidra/edits.json, not canonical Studio.')
r.write_text(json.dumps(d, indent=1) + '\n')
print('symbols', d['symbols'], 'chained', d['chained'])
