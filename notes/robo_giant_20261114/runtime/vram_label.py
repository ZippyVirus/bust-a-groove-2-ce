import os, sys, struct, time
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2412/mcp'
os.environ['BAG2CE_CANDIDATE'] = r'C:\workspace\robo-giant-20261114\BAG2_build\tests\robo_giant'
sys.path.insert(0, r'C:\workspace\robo-giant-20261114\notes\css_variants_20261101\runtime')
from css import *
import drv
boot(speed=2); two_player(); time.sleep(1.5)
sheets = drv.rt(0x80096760, 8 * 4)
print('sheets', sheets.hex())
lab = drv.rt(0x800A2F00 + 11 * 8, 8); print('label 11', lab.hex())
print([n for n in drv.call('tools/list') if 'vram' in n] if False else '')
