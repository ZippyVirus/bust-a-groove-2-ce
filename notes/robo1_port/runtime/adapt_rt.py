"""One-time: adapt robo_rt.py (a copy of kitty_rt.py) to Robo-Z (1G)'s constants (2026-11-14)."""
from pathlib import Path
p = Path(__file__).with_name('robo_rt.py')
s = p.read_text(encoding='utf-8')
rep = [
    ('Kitty-N (BAG1) (roster id 36, "Kitty-N (1G)") runtime checks', 'Robo-Z (BAG1) (roster id 38, "Robo-Z (1G)") runtime checks'),
    ("KITTYN1_MCP_URL, default 2382) and the isolated image BAG2_build/tests/kittyn1.",
     "ROBO1_MCP_URL, default 2386) and the isolated image BAG2_build/tests/robo1. Robo-Z modes: robo_modes.py."),
    ("os.environ.get('KITTYN1_MCP_URL', 'http://127.0.0.1:2382/mcp')", "os.environ.get('ROBO1_MCP_URL', 'http://127.0.0.1:2386/mcp')"),
    ("'BAG2_build/tests/kittyn1'", "'BAG2_build/tests/robo1'"),
    ("ROSTER_ID, ROSTER_STAGE = 36, 23            # Kitty-N (BAG1) and her roster stage",
     "ROSTER_ID, ROSTER_STAGE = 38, 25            # Robo-Z (BAG1) and his roster stage"),
    ("GASO_OBJ = 7                                # Kitty-N's select object (name kept from rt.py); variants 03/04 are hers",
     "GASO_OBJ = 11                               # Robo-Z Gold's select object; variants 03/04 are Robo-Z (1G)'s"),
    ("got['name'] == 'KITTY-N'", "got['name'] == 'ROBO-Z'"),
    ("if MODE in globals():\n    globals()[MODE]()", "import robo_modes\nrobo_modes.install(globals())\nif MODE in globals():\n    globals()[MODE]()"),
]
for a, b in rep:
    assert a in s, a
    s = s.replace(a, b)
p.write_text(s, encoding='utf-8', newline='\n')
print('adapted')
