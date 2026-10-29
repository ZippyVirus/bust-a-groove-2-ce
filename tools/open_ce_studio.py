"""Open Studio and its Character Select CodeBrowser using Ghidra's project API."""
from pathlib import Path
import subprocess
import shutil
import json
import urllib.request
import urllib.parse

ROOT=Path(__file__).resolve().parents[1]
java=shutil.which('java')
if not java:raise SystemExit('Java is required to open Ghidra Studio.')
work=ROOT/'BAG2_build/generated/ghidra_launcher';work.mkdir(parents=True,exist_ok=True)
source=ROOT/'ghidra/launcher/CEOpenStudio.java'
target=work/'CEOpenStudio.class'
jars=list((ROOT/'ghidra_12.1.4_PUBLIC/Ghidra').rglob('*.jar'))
if not target.exists() or target.stat().st_mtime<source.stat().st_mtime:
    args=['-encoding','UTF-8','-cp',';'.join(map(str,jars)),'-d',str(work),str(source)]
    response=work/'javac.args'
    response.write_text('\n'.join('"'+a.replace('\\','/')+'"' for a in args),encoding='utf-8')
    subprocess.run([shutil.which('javac'),'@'+str(response)],check=True)
opener=urllib.request.build_opener(urllib.request.ProxyHandler({}))
for endpoint,selection,args in [
    ('project','select_program',{'project':'BAG2CE_Studio','path':'/CE Workspace/Character Select'}),
    ('ce/project','ce/select',{'path':'/CE Workspace/Character Select'}),
]:
    try:
        project=json.load(opener.open('http://127.0.0.1:8080/'+endpoint,timeout=2))
        if project.get('data',{}).get('project')=='BAG2CE_Studio':
            request=urllib.request.Request('http://127.0.0.1:8080/'+selection,
                data=urllib.parse.urlencode(args).encode())
            opener.open(request,timeout=10).close()
            raise SystemExit(0)
    except (OSError,ValueError):
        pass
patch=ROOT/'ghidra_12.1.4_PUBLIC/Ghidra/patch';patch.mkdir(exist_ok=True)
shutil.copy2(target,patch/target.name)
runtime=['-Djava.system.class.loader=ghidra.GhidraClassLoader','-Dfile.encoding=UTF8',
    '-cp',str(ROOT/'ghidra_12.1.4_PUBLIC/Ghidra/Framework/Utility/lib/Utility.jar'),'ghidra.Ghidra','CEOpenStudio',str(ROOT/'BAG2_ghidra/BAG2CE_Studio.gpr')]
response=work/'java.args'
response.write_text('\n'.join('"'+a.replace('\\','/')+'"' for a in runtime),encoding='utf-8')
javaw=Path(java).with_name('javaw.exe')
subprocess.Popen([str(javaw if javaw.exists() else java),'@'+str(response)],cwd=ROOT)
