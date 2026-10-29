"""Cold-boot alternate/attack and Frida/native control runs with real pad input."""
import subprocess
from pathlib import Path
__file__=str(Path('notes/port_regressions_20261024/runtime.py').resolve())
exec(open(__file__).read().split('command=sys.argv[1]')[0])
for name,obj,ring,confirm,target,extra in [
    ('frida_native',18,0,'Cross',2500,[]),
    ('hamm_alt_attacks',19,14,'Circle',5500,['--attacks'])]:
    subprocess.run([sys.executable,str(ROOT/'notes/port_regressions_20261024/runtime.py'),'debug',str(ring)],check=True)
    choose(obj);tap(confirm);tap('Cross');stage(ring);tap('Cross',.1)
    subprocess.run([sys.executable,str(ROOT/'notes/hamm_movement_20261024/movement_inputs.py'),str(target),name,*extra],check=True)
    call('take_screenshot',path=str(ROOT/'notes/hamm_movement_20261024'/(name+'.png')))
