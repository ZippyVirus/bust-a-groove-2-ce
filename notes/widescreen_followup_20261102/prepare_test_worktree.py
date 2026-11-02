"""Reuse the explicitly completed widescreen worktree, preserving the active Heat source."""
import hashlib,json,shutil,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
DEST=ROOT/'.claude/worktrees/widescreen'
owned=['AGENTS.md','docs/BUILD_WORKFLOW.md','docs/OPTIONS_STYLE.md',
       'tools/ce_build.py','tools/emulator_profile.py','tools/test_options_style.py',
       'tools/test_widescreen.py','tools/options_menus/options_style.h',
       'tools/options_menus/widescreen_menu.c','tools/options_menus/rivals_menu.c',
       'tools/widescreen/resident.S','tools/widescreen/reference.c',
       'decomp/widescreen/resident.json','decomp/widescreen/menu_import.json',
       'decomp/controller_remapping/imported.json','decomp/options/annotations.json',
       'decomp/options/boolean_popup_reference.c']
changed=set(subprocess.check_output(['git','-C',str(DEST),'-c','core.autocrlf=false','diff','--ignore-space-at-eol','--name-only'],text=True).splitlines())
assert changed<=set(owned+['patches/ghidra/edits.json','decomp/character_select/readable/character_select/select_stage.c','tools/options_menus/remapping.c']),changed-set(owned)
for name in owned:
    target=DEST/name;target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(ROOT/name,target)
# The reviewed pre-Heat canonical export from our last serialized import, not
# a fresh export that could incorporate the other task's partial edits.
plan=json.loads((ROOT/'notes/widescreen_followup_20261102/import_plan.json').read_text())
(DEST/'patches/ghidra/edits.json').write_text(json.dumps(plan['after'],indent=2)+'\n')
# Use the last successful candidate's C receipt. The active Heat task has
# already advanced the main checkout's applied.json with new select code.
build=json.loads((ROOT/'notes/integration_widescreen_20261101/BUILD.json').read_text())
receipt=dict(schema=1,profile={'experiments':['community']},**build['c_source'])
target=DEST/'BAG2_build/generated/c_source/applied.json'
target.parent.mkdir(parents=True,exist_ok=True)
target.write_text(json.dumps(receipt,indent=2)+'\n')
# Match the existing C import's exact line endings. Never adopt new source or
# alter a receipt to hide a changed routine.
for name,want in receipt['inputs'].items():
    path=DEST/name;data=path.read_bytes()
    if hashlib.sha256(data).hexdigest()==want:continue
    variants=[data.replace(b'\r\n',b'\n'),data.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n')]
    matched=[b for b in variants if hashlib.sha256(b).hexdigest()==want]
    if not matched:
        # Keep the staged prior Claude work in Git's index and a byte snapshot.
        # This isolated regression base is the verified candidate, not those
        # still-unintegrated edits. No canonical source or Studio program changes.
        backup=ROOT/'notes/widescreen_followup_20261102/prior_worktree'/name
        backup.parent.mkdir(parents=True,exist_ok=True);backup.write_bytes(data)
        head=subprocess.check_output(['git','-C',str(DEST),'show','HEAD:'+name])
        variants=[head,head.replace(b'\r\n',b'\n'),head.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n')]
        matched=[b for b in variants if hashlib.sha256(b).hexdigest()==want]
        if not matched:raise RuntimeError('No verified original C input: '+name)
    path.write_bytes(matched[0])
# Preserve the staged remap-arrow source separately as well. Its bytes are
# not in this verified pre-Heat canonical export.
name='tools/options_menus/remapping.c'
backup=ROOT/'notes/widescreen_followup_20261102/prior_worktree'/name
backup.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(DEST/name,backup)
(DEST/name).write_bytes((ROOT/name).read_bytes())
print('Prepared completed widescreen worktree; only scoped changes copied; original C inputs reconciled exactly')
