import sys,json,struct
from pathlib import Path
sys.path.insert(0,'tools')
import native_client
sys.path.insert(0,str(Path('notes/attack_camera_20261026').resolve()))
source=Path('notes/attack_camera_20261026/play.py').read_text()
source=source.replace('r=t.r', '''t.HERE=Path('notes/port_cleanup_20261026').resolve();t.s.HERE=t.HERE;t.r.HERE=t.HERE;r=t.r
def effects():
    result=[]
    for a in t.s.actors():
        p=int(a['pointer'],16)
        a['squash']=r.read(p+0x1544,2)
        result.append(a)
    return dict(actors=result,sides=r.raw(0x8005fc18,100).hex())
''')
source=source.replace("c.update(beat=beat,actors=t.s.actors())", "c.update(beat=beat,effects=effects())")
source=source.replace("9 if stage==14 else 8,stage)","int(sys.argv[4]) if len(sys.argv)>4 and sys.argv[4].isdigit() else (9 if stage==14 else 8),stage)")
if '--alt' in sys.argv:
    source=source.replace('(9 if stage==14 else 8),stage)',"(9 if stage==14 else 8),stage,costume=True)")
source=source.replace("c=t.camera();c.update", """for actor in t.s.actors():
        p=int(actor['pointer'],16)
        squash=r.read(p+0x1544,2)
        category='floor' if squash==0 else 'thin' if actor['current'][2]<actor['base'][2] else None
        if category and category not in shots:
            shots.add(category);r.shot(label+'_'+category)
    c=t.camera();c.update""")
if '--full' in sys.argv:
    source=source.replace("if beat>100 or (1 in owners and 2 in owners and not c['owner']):break", "if beat>=190:break")
if '--repeat' in sys.argv:
    source=source.replace('forced=False','forced=0').replace('and not forced and',
        'and forced<2 and (forced==0 or last>=48) and').replace('forced=True','forced+=1')
    source=source.replace("if beat>100 or (1 in owners and 2 in owners and not c['owner']):break", "if beat>=96:break")
exec(compile(source,__file__,'exec'))
if '--repeat' in sys.argv:
    evidence=json.loads((t.HERE/f'{label}_{stage}_attacks.json').read_text())
    victim=evidence[-1]['effects']['actors'][0]
    assert forced==2 and victim['current'][2]<victim['base'][2],(forced,victim)
    # A genuinely fresh match, with normal loading, must clear the effect.
    reset=t.s.match(18,19,14,True)
    assert all(a['current']==a['base'] for a in reset['actors'])
    (t.HERE/'repeat_reset.json').write_text(json.dumps(dict(controlled_cpu_attacks=forced,
        retained_depth=victim['current'],normal_base=victim['base'],fresh_match=reset),indent=2)+'\n')
    r.call('set_speed',speed=1)
if '--full' in sys.argv:
    # Observe results immediately, before a tool-turn delay can miss the
    # automatic menu return. No old emulator states are used.
    saved=sys.argv
    sys.argv=[__file__,saved[1]]
    try:
        finish=Path('notes/solo_camera_20261026/finish_current.py').read_text()
        finish=finish.replace('row=r.sample();rows.append(row)',
            "row=r.sample();row['actors']=t.s.actors() if row['state']==15 else [];rows.append(row)")
        exec(compile(finish,__file__,'exec'))
    finally:sys.argv=saved
