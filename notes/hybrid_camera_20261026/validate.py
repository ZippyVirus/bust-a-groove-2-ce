"""Sequential cold-boot validation of the camera candidate."""
import subprocess,sys
from pathlib import Path
here=Path(__file__).resolve().parent
def run(name,*args):subprocess.run([sys.executable,str(here/name),*map(str,args)],check=True)
for stage,name in ((13,'frida'),(14,'hamm')):
    run('probe.py','after',stage)
    run('finish_current.py',name)
run('loading.py')
for stage,character in ((13,18),(14,19)):run('attacks.py','attack',stage,character)
print('Hybrid camera runtime sequence passed',flush=True)
