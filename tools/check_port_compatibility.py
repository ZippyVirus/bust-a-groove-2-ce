"""Mandatory candidate checks for known BAG1 port fixes, run by ce_build.py.

Add every finished port to bag1_ports.json. Build failure means the candidate
has not passed compatibility checks. Runtime coverage remains a separate task.
"""
import ce_paths
import json,struct,sys,unittest
from pathlib import Path
from bag2font import children
import bag1_movement
ROOT=Path(__file__).resolve().parents[1]

def check_movement(exe):
    for address,want in bag1_movement.patches().items():
        if exe[address-0x80010000:address-0x80010000+len(want)]!=want:
            raise ValueError(f'BAG1 movement policy missing/stale at {address:08X}')

def check_relink(candidate):
    """The disc files must be exactly tools/relayout.py's relink of the checked prelink files."""
    import tempfile,relayout
    names=('SLUS_011.59','BUST2.BIN')
    with tempfile.TemporaryDirectory() as tmp:
        relayout.apply({n:candidate/'prelink'/n for n in names},{n:Path(tmp)/n for n in names})
        for n in names:
            if (Path(tmp)/n).read_bytes()!=(candidate/'files'/n).read_bytes():
                raise ValueError(n+' is not the relink of the checked prelink file')

def validate(candidate):
    check_relink(candidate)
    exe=(candidate/'prelink/SLUS_011.59').read_bytes()[0x800:]
    game=children((candidate/'prelink/BUST2.BIN').read_bytes())
    retail=children((ROOT/'extracted/USA/BUST2.BIN').read_bytes())
    check_movement(exe)
    from build_frida_stage import clip_list
    native=clip_list(children(retail[234])[-1])
    registered=json.loads((ROOT/'tools/bag1_ports.json').read_text())['ports']
    costumes=[]
    for port in registered:
        # costume ports (Heat id 0) list their costumes; native-id ports give char_id instead
        costumes+=port.get('costumes',[]);stage=children(game[port['stage_row']])
        if len(clip_list(stage[-1]))!=28 or clip_list(stage[-1])[22:]!=native[22:]:
            raise ValueError(port['name']+': native event/result camera slots missing')
        start,length,_=struct.unpack_from('<3H',stage[0],12+port.get('chart_offset',0))
        cutoff=struct.unpack_from('<H',exe,0x80048CB0+port['xa_track']*2-0x80010000)[0]
        if cutoff*60<=start+length:
            raise ValueError(port['name']+': XA stops before chart completion')
    if len(set(costumes))!=len(costumes) or any(c<2 or c>7 for c in costumes):
        raise ValueError('Invalid/overlapping registered port costumes')
    # These integration checks cover shared framing/Ready-Go, native announcers,
    # result cameras, matrix/hype relocation, supplied art and campaign map ABI.
    suite=unittest.defaultTestLoader.loadTestsFromNames(['test_hamm_port','test_ported_presentation','test_stage_actor_scale','test_stage_camera_policy','test_burger_select','test_visual_identity','test_bag1_animation_policy','test_port_identity','test_pinky_stage','test_ported_stage_guards','test_gaso_port','test_gaso_stage'])
    result=unittest.TextTestRunner(verbosity=1).run(suite)
    if not result.wasSuccessful():raise ValueError('BAG1 candidate compatibility tests failed')
    return {'ports':[p['name'] for p in registered],'tests':result.testsRun,
            'movement':'both anchor paths checked','runtime_tests':'required separately'}

if __name__=='__main__':
    report=validate(ce_paths.CANDIDATE)
    (ce_paths.CANDIDATE/'PORT_COMPATIBILITY.json').write_text(json.dumps(report,indent=2)+'\n')
    print('BAG1 compatibility checks passed:',', '.join(report['ports']))
