"""Columbo (1G)'s SFX bank 0x2E00..0x2E0F -> 0x0F00..0x0F0F (integration fix, 2026-11-26).

The combat line's BAG1 voice fix (a0c0b8c, 2026-11-24) moved Frida's bank to 0x2Exx; candidate's Columbo (1G) port
(3a2d578, 2026-11-25) had chosen 0x2Exx the next day, when Frida still answered 0x1Cxx. Merged, the two banks share
ids (tools/test_port_voices.py test_port_sfx_ids_are_their_own). Columbo (1G) moves: 0x23..0x2F are all ports,
0x30/0x31 the announcer name calls (0x3000 + id * 0x10 + side), 0x22 the ending bank, 0x10..0x21 the natives; 0x0F is
used by no SFX table on the disc and lies inside the window the gate checks for uniqueness. The SFX lookup has no
id-range rules (decomp/main_executable/readable/sfx_lookup.c), so any unused id works.

Rewrites whole-token hex literals 0x2E00..0x2E0F (either case) and the text "0x2Exx", in Columbo (1G)'s files only,
keeping each file's line endings; the registry's winner_voice 11779 (0x2E03) -> 3843 (0x0F03).
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
FILES = ['tools/columbo1_assets.py', 'tools/columbo1_overlay.py', 'tools/columbo1_asset_export.py',
         'tools/test_columbo1_overlay.py', 'tools/test_columbo1_port.py',
         'decomp/columbo1/assets/columbo1_clips.c', 'decomp/columbo1/assets/columbo1_sounds.c',
         'decomp/columbo1/overlay/columbo1_overlay.c']
lit = re.compile(r'\b0x2([Ee])0([0-9A-Fa-f])\b')
total = 0
for rel in FILES:
    p = ROOT / rel
    s = p.read_bytes().decode('utf-8')
    n0 = s
    s = lit.sub(lambda m: '0x0' + ('F' if m[1] == 'E' else 'f') + '0' + m[2], s)
    s = s.replace('0x2Exx', '0x0Fxx').replace('0x2E00+i', '0x0F00+i').replace('0x2E00 + i', '0x0F00 + i')
    s = s.replace('k - 0x1C00 + 0x2E00', 'k - 0x1C00 + 0x0F00')
    n = sum(a != b for a, b in zip(n0, s)) + abs(len(n0) - len(s))
    total += n0 != s
    p.write_bytes(s.encode('utf-8'))
    print(f'{rel}: {"changed" if n0 != s else "unchanged"}')
reg = ROOT / 'tools/bag1_ports.json'
t = reg.read_bytes().decode('utf-8')
assert t.count('"winner_voice": 11779') == 1
t = t.replace('"winner_voice": 11779', '"winner_voice": 3843')
t = t.replace('BAG1 winner voice 0x1C03 -> 0x2E03 (bank renumbered 0x2Exx past Robo-Z (BAG1)\'s 0x2Dxx; CE Frida owns 0x1Cxx)',
              'BAG1 winner voice 0x1C03 -> 0x0F03 (bank renumbered 0x0Fxx: 0x2Exx until 2026-11-26, when the combat merge '
              'brought Frida\'s 2026-11-24 move to 0x2Exx; 0x23..0x2F are all ports)')
reg.write_bytes(t.encode('utf-8'))
print('registry updated;', total, 'files changed')
