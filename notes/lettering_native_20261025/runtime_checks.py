"""Reuse the established native-MCP cold-boot regression harness."""
import sys,runpy
from pathlib import Path
HERE=Path(__file__).parent
OLD=HERE.parent/'select_updates_20261025'
sys.path.insert(0,str(OLD))
import runtime
runtime.HERE=HERE
if sys.argv[1]=='select':
    runtime.boot();runtime.tap('Cross',1);runtime.wait(0x8005e7b4,13)
    for name,index in [('hustle_kong',17),('burger_dog',22),('frida',18),('burger_dog_final',22)]:
        runtime.choose(index);runtime.shot(name)
    loaded=runtime.raw(0x800b9dc0,4340)
    expected=(runtime.ROOT/'tools/assets/burger_dog/select_name_native.tim').read_bytes()
    assert loaded==expected,'Loaded label differs from native export'
    runtime.call('set_speed',speed=1)
    (HERE/'select_tools.json').write_text(runtime.json.dumps(runtime.log,indent=2)+'\n')
else:
    runpy.run_path(str(OLD/'scenarios.py'),run_name='__main__')
