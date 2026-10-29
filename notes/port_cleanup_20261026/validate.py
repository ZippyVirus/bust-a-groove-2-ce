"""Sequential final-disc cold boots. Never load emulator states."""
import subprocess,sys,json
from pathlib import Path
HERE=Path(__file__).resolve().parent
receipt=json.loads(Path('BAG2_build/candidate/BUILD.json').read_text())
steps=[('probe.py','release_hamm','14','19','18','--full'),
       ('probe.py','release_alt','13','18','19','--alt','--full'),
       ('loading.py',),('menus.py',)]
if '--finish' in sys.argv:steps=[('menus.py',),('probe.py','release_repeat','14','18','19','--alt','--repeat')]
for args in steps:
    label=args[1] if args[0]=='probe.py' else args[0][:-3]
    if '--remaining' in sys.argv and label=='release_hamm':continue
    if '--menus-only' in sys.argv and label!='menus':continue
    print('Running',label,flush=True)
    with (HERE/(label+'.log')).open('w') as log:
        subprocess.run([sys.executable,str(HERE/args[0]),*args[1:]],stdout=log,stderr=subprocess.STDOUT,check=True)
    assert json.loads(Path('BAG2_build/candidate/BUILD.json').read_text())==receipt,'Candidate changed during tests'
    print('Passed',label,flush=True)
(HERE/'validated_build.json').write_text(json.dumps(receipt,indent=2)+'\n')
print('Final candidate validation complete',flush=True)
