"""Build the project-access extension against the installed GhidraMCP sources.

Default only stages a jar. --install requires Ghidra closed and preserves the
original jar. No game bytes or Ghidra project databases are changed here.
"""
import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import zipfile

ROOT=Path(__file__).resolve().parents[1]
EXT=Path.home()/'AppData/Roaming/ghidra/ghidra_12.1.4_PUBLIC/Extensions/GhidraMCP/lib'
WORK=ROOT/'BAG2_build/generated/ghidra_mcp'


def build():
    WORK.mkdir(parents=True,exist_ok=True)
    source=WORK/'src'
    with zipfile.ZipFile(EXT/'GhidraMCP-src.zip') as archive:
        for name in archive.namelist():
            if not name.endswith('.java'):continue
            target=(source/name).resolve()
            if not target.is_relative_to(source.resolve()):raise ValueError('Unsafe source archive')
            target.parent.mkdir(parents=True,exist_ok=True)
            target.write_bytes(archive.read(name))
    java=source/'src/main/java/com/lauriewired/ghidramcp'
    p=java/'gui/GuiProgramProvider.java'
    s=p.read_text(encoding='utf-8').replace('private final PluginTool tool;',
        'private final PluginTool tool;\n\tpublic PluginTool ceTool() { return tool; }')
    p.write_text(s,encoding='utf-8')
    p=java/'http/BackendHttpServer.java'
    s=p.read_text(encoding='utf-8').replace('Executors.newSingleThreadExecutor(r -> {','Executors.newFixedThreadPool(4, r -> {').replace('TaskMonitor monitor = TaskMonitor.DUMMY;', '''TaskMonitor monitor = TaskMonitor.DUMMY;
        if (provider instanceof com.lauriewired.ghidramcp.gui.GuiProgramProvider gui) {
            CEProjectAccess ce = new CEProjectAccess(gui);
            routes.put("/ce/project", new Route("GET", false, (q,p) -> ce.list()));
            routes.put("/ce/select", new Route("POST", false, (q,p) -> ce.select(q)));
            routes.put("/ce/patch", new Route("POST", false, (q,p) -> ce.patch(q)));
            routes.put("/ce/save", new Route("POST", false, (q,p) -> ce.save()));
            routes.put("/ce/action", new Route("POST", false, (q,p) -> ce.start(q)));
            routes.put("/ce/job", new Route("GET", false, (q,p) -> ce.status()));
            routes.put("/ce/dialogs", new Route("GET", false, (q,p) -> ce.dialogs()));
            routes.put("/ce/respond", new Route("POST", false, (q,p) -> ce.respond(q)));
        }''')
    p.write_text(s,encoding='utf-8')
    shutil.copy2(ROOT/'ghidra/mcp/CEProjectAccess.java',java/'http/CEProjectAccess.java')
    jars=list((ROOT/'ghidra_12.1.4_PUBLIC/Ghidra').rglob('*.jar'))
    classes=WORK/'classes';classes.mkdir(exist_ok=True)
    args=['-encoding','UTF-8','-cp',';'.join(map(str,jars)),'-d',str(classes)]
    args += [str(p) for p in source.rglob('*.java')]
    response=WORK/'javac.args'
    response.write_text('\n'.join('"'+a.replace('\\','/')+'"' for a in args),encoding='utf-8')
    subprocess.run(['javac','@'+str(response)],check=True)
    output=WORK/'GhidraMCP.jar'
    subprocess.run(['jar','cf',str(output),'-C',str(classes),'.'],check=True)
    print(f'Staged {output}\nSHA256 {hashlib.sha256(output.read_bytes()).hexdigest()}')
    return output


def install(output):
    # Read process inventory only. Never terminate Ghidra or discard unsaved work.
    found=subprocess.check_output(['powershell','-NoProfile','-Command',
        "Get-CimInstance Win32_Process | Where-Object { $_.Name -match '^javaw?\\.exe$' -and $_.CommandLine -match 'ghidra.Ghidra' } | Select-Object -ExpandProperty ProcessId"],text=True)
    if found.strip():raise SystemExit('Save and close Ghidra before --install. Staged jar remains available.')
    original=EXT/'GhidraMCP.jar'
    backup=WORK/'original/GhidraMCP.jar';backup.parent.mkdir(exist_ok=True)
    if not backup.exists():shutil.copy2(original,backup)
    shutil.copy2(output,original)
    print(f'Installed project access. Original preserved at {backup}')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--install',action='store_true')
    args=parser.parse_args()
    staged=build()
    if args.install:install(staged)
