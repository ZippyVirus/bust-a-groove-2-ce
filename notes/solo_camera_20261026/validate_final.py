"""Sequential native-MCP validation of the corrected allocation and disc."""
import subprocess,sys
from pathlib import Path
here=Path(__file__).resolve().parent
def run(name,*args):
    subprocess.run([sys.executable,str(here/name),*map(str,args)],check=True)
for stage,name in ((13,'frida'),(14,'hamm')):
    run('survey.py','final_after',stage,15)
    run('finish_current.py',name+'_final')
run('loading.py')
for stage,p1 in ((13,18),(14,19)):
    run('attacks.py','final_attack',stage,p1,'--no-finish')
print('Final candidate runtime sequence passed',flush=True)
