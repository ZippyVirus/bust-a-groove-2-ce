import os,sys,time
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2399/mcp'
os.environ['BAG2CE_CANDIDATE']=r'C:\workspace\candidate-build-20261112\BAG2_build\candidate'
sys.path.insert(0,r'C:\workspace\candidate-build-20261112\notes\css_variants_20261101\runtime')
from css import *
import drv
boot(speed=2); drv.options()
for _ in range(4): tap('Down', .15)
tap('Cross', .8); drv.cpu_level(0,100); drv.cpu_level(1,100); drv.options_row(0)
tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
choose(5)
for _ in range(2): tap('R1', .5)
print('before confirm', cursor(0), cursor(1), read(SELECT))
tap('Cross', .8); print('after 1', cursor(0), cursor(1), read(SELECT))
tap('Cross', .8); print('after 2', cursor(0), cursor(1), read(SELECT))
for i in range(6):
    tap('Right', .4); print('right', i, cursor(0), cursor(1), read(SELECT))
shot('probe_p2', __import__('pathlib').Path('runtime/shots').resolve())
