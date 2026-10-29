from pathlib import Path
import json
folder=Path('notes/options_vs_debug_20261025')
s=(folder/'menus_campaign_tests.py').read_text()
a=s.index("call('set_speed',speed=2)")
b=s.index("boot();options();shot('options_native_final')",a)
s=s[:a]+s[b:]
a=s.index('results=[]')
s=s[:a]+"call('set_speed',speed=1)\nprint('Final outline candidate left on Debug menu',flush=True)\n(HERE/'outline_menu_tools.json').write_text(json.dumps(log,indent=2)+'\\n')\n"
(folder/'outline_menu_tests.py').write_text(s)
