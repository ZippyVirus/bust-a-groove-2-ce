"""Mandatory candidate checks for known BAG1 port fixes, run by ce_build.py.

Add every finished port to bag1_ports.json. Build failure means the candidate
has not passed compatibility checks. Runtime coverage remains a separate task.
"""
import os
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
        # A whole-program decomp install (tools/bag2_decomp.py) is repeated exactly from its receipt;
        # every other byte must still be the relink of the checked prelink files.
        if (candidate/'DECOMP_INSTALL.json').exists():
            import bag2_decomp
            bag2_decomp.replay({n:Path(tmp)/n for n in names},candidate/'DECOMP_INSTALL.json')
        # EXPERIMENTAL Game Flow Extension (ce_build --gf-extension): its recorded entry growth is repeated too.
        if (candidate/'GFX_INSTALL.json').exists():
            import game_flow_extension
            game_flow_extension.replay({n:Path(tmp)/n for n in names},candidate/'GFX_INSTALL.json')
        for n in names:
            if (Path(tmp)/n).read_bytes()!=(candidate/'files'/n).read_bytes():
                raise ValueError(n+' is not the relink of the checked prelink file')

def bag1_victim(bag1_id):
    """BAG1's victim reaction for an attacker: Gas-O (9) has his own branch (80022564: state
    0x7B, his choking pose clip 70, and no effect call); the others read table 80054E78."""
    from frida_stage_ovl import bag1_exe
    e=bag1_exe()
    word=lambda a:struct.unpack_from('<I',e,a-0x80010000)[0]
    if bag1_id==9:
        if (word(0x8002256C),word(0x8002257C))!=(0x24020009,0x2412007B):
            raise ValueError('BAG1 attacker-9 victim branch not where expected')
        return [0x7B,None]
    return list(e[0x80054E78-0x80010000+bag1_id*2:][:2])

def state_clip(state,bag1,exe=None):
    """Clip a victim state of 100..199 plays: BAG1 8005589C / BAG2 80052BF8 + state - 100 (BAG1
    80030194.., BAG2 80028090; BAG2's 0x6A and 0xA0..0xA4 take other paths). exe: the built
    BAG2 executable (with its 0x800 header)."""
    if not 100<=state<200 or (not bag1 and (state==0x6A or 0xA0<=state<0xA5)):
        raise ValueError(f'state {state:#x}: no plain state-table clip')
    if bag1:
        from frida_stage_ovl import bag1_exe
        return bag1_exe()[0x8005589C-0x80010000+state-100]
    return exe[0x800+0x80052BF8-0x80010000+state-100]

def check_reflect(registered,archive):
    """NEW CE parry reflect (2026-11-12): every port's built overlays read the parry result as native
    BAG2 effects do (native Heat_CheckArrival 801CC860: g_JudgeTick, then attack_state == 2 -> fly back),
    decomp/ports/port_reflect.h; BAG1 effect code never had it. attack.reflect says how the port's effect
    comes back; costume ports list their overlay rows (attack.reflect.rows), id ports' rows come from the
    registry (also checked: registry characters with an overlay that are not gated ports, e.g. Pinky)."""
    import port_registry,port_reflect_check as P
    rows=children(archive)
    def scan(name,places):
        if not places:
            raise ValueError(name+': no overlay rows to check for the parry reflect')
        for row,child in places:
            if not P.reflects(P.dbi_body(rows,row,child)):
                raise ValueError(name+f': overlay row {row} has no parry reflect (attack_state == 2 on '
                                 'g_JudgeTick, decomp/ports/port_reflect.h)')
    ids=set()
    for port in registered:
        r=port['attack'].get('reflect')
        if not r or not r.get('effect'):
            raise ValueError(port['name']+': parry reflect not declared (bag1_ports.json attack.reflect)')
        if port.get('char_id') is None or r.get('rows'):
            # explicit rows: Studio code rows (Frida 19, Hamm 20 since 2026-11-18, before as Heat costumes)
            scan(port['name'],[tuple(x) for x in r.get('rows',[])])
        else:
            ids.add(port['char_id'])
    for c in port_registry.characters():
        if c.get('overlay'):
            scan(c['name'],[(row,child) for name,base,row,child in port_registry.code_rows()
                            if name.startswith(c['name']+' - ') and not name.endswith(' - Stage')])
            ids.discard(c['id'])
    if ids:
        raise ValueError(f'ports {sorted(ids)} have no registry overlay rows to check for the parry reflect')

def check_attacks(registered,linked,archive=None):
    """Every port's attack effect is implemented and its victim reaction is the declared one:
    the BAG1 source still says what bag1_ports.json records, and the built HitReactionClip row
    of the port's id (relinked table) holds the BAG2 reaction chosen for it. Where declared, the
    clip each game's victim state plays is checked too (Gas-O: BAG1 0x7B plays clip 70; BAG2's
    state must reach the slot his overlay lends BAG1's pose to, gaso_attack.c POSE_CLIP). A roster port
    (char_id >= 32, archive given) has no row of its own: both slots' rows are what its record writes
    when it binds (tools/roster.py bound_bytes), checked for P1 and P2."""
    import native_tables as nt
    nt.layout();t=next(t for t in nt.TABLES if t.name=='HitReactionClip')
    for port in registered:
        a=port.get('attack')
        if not a or not a.get('effect'):
            raise ValueError(port['name']+': attack effect not declared (bag1_ports.json attack)')
        if bag1_victim(port['bag1_id'])!=a['bag1_victim']:
            raise ValueError(port['name']+': BAG1 victim reaction differs from bag1_ports.json')
        import roster
        if port.get('char_id',0)>=roster.ROSTER_FIRST:
            if archive is None:
                raise ValueError(port['name']+': a roster port is checked against its record (archive)')
            got=[list(roster.bound_bytes(archive,port['char_id'],side,t.new+(roster.SLOT_FIRST+side)*2,2))
                 for side in range(2)]
            if got!=[a['victim']]*2:
                raise ValueError(port['name']+f': bound victim reactions {got} != declared {a["victim"]}')
        else:
            o=t.new-0x80010000+0x800+port.get('char_id',0)*2
            if list(linked[o:o+2])!=a['victim']:
                raise ValueError(port['name']+f': victim reaction {list(linked[o:o+2])} != declared {a["victim"]}')
        if ('bag1_victim_clip' in a)!=('victim_clip' in a):
            raise ValueError(port['name']+': declare both bag1_victim_clip and victim_clip, or neither')
        if 'victim_clip' in a:
            if state_clip(a['bag1_victim'][0],True)!=a['bag1_victim_clip']:
                raise ValueError(port['name']+': BAG1 victim clip differs from bag1_ports.json')
            if state_clip(a['victim'][0],False,linked)!=a['victim_clip']:
                raise ValueError(port['name']+f': built victim state does not play clip slot {a["victim_clip"]}')
    if archive is not None:
        check_reflect(registered,archive)

def validate(candidate):
    import archive_dir
    check_relink(candidate)
    exe=(candidate/'prelink/SLUS_011.59').read_bytes()[0x800:]
    game=children((candidate/'prelink/BUST2.BIN').read_bytes())
    retail=children((ROOT/'extracted/USA/BUST2.BIN').read_bytes())
    check_movement(exe)
    # Stage overlays end at or below 801EA000, below the per-frame draw work area (2026-11-23: rows 49 and 210
    # ran past it and VS stages 21/23 crashed). tools/stage_overlay_limit.py; test_stage_overlay_limit below.
    import stage_overlay_limit
    for name in ('prelink','files'):
        # files/BUST2.BIN stores LZB rows since 2026-11-27: checks read it expanded (tools/archive_dir.py)
        stage_overlay_limit.check(archive_dir.expanded((candidate/name/'BUST2.BIN').read_bytes()),name+'/BUST2.BIN')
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
    check_attacks(registered,(candidate/'files/SLUS_011.59').read_bytes(),archive_dir.expanded((candidate/'files/BUST2.BIN').read_bytes()))
    if len(set(costumes))!=len(costumes) or any(c<2 or c>7 for c in costumes):
        raise ValueError('Invalid/overlapping registered port costumes')
    # These integration checks cover shared framing/Ready-Go, native announcers,
    # result cameras, matrix/hype relocation, supplied art and campaign map ABI.
    os.environ['BAG2CE_PORT_GATE']='1'
    suite=unittest.defaultTestLoader.loadTestsFromNames(['test_xa_volume','test_song_loudness','test_hud_hints','test_select_portraits','test_kitty_claw_visibility','test_movement_stage_guard','test_ported_end_shots','test_rival_pool','test_hamm_port','test_ported_presentation','test_stage_actor_scale','test_stage_camera_policy','test_burger_select','test_visual_identity','test_bag1_animation_policy','test_port_identity','test_pinky_stage','test_ported_stage_guards','test_stage_bonus_bridge','test_gaso_port','test_gaso_stage','test_heat1_port','test_heat1_stage','test_heat1_overlay','test_strike1_port','test_strike1_stage','test_strike1_overlay','test_bdog_port','test_kelly1_port','test_kelly1_overlay','test_shorty1_port','test_shorty1_overlay','test_shorty1_stage','test_hiro1_port','test_hiro1_overlay','test_hiro1_stage','test_kittyn1_port','test_kittyn1_overlay','test_kittyn1_stage','test_robo1_port','test_robo1_overlay','test_robo1_stage','test_robo1_studio','test_stage11_view','test_stage11_two_giants','test_capoeira1_port','test_capoeira1_overlay','test_capoeira1_stage','test_columbo1_port','test_columbo1_overlay','test_soundtrack_songs','test_sound_soundtrack','test_xa_extend','test_xa_track_map','test_archive_lzb','test_song_charts','test_xa_encode','test_song_title','test_roster_template_branches','test_victim_framing','test_port_registry','test_ending_subtitles','test_ported_ending','test_port_floor_contact','test_port_reflect','test_frida_hamm_ids','test_vs_first_groove','test_stage_overlay_limit','test_port_voices','test_end_pose_count','test_vs_portraits','test_port_floor'])
    result=unittest.TextTestRunner(verbosity=1).run(suite)
    if not result.wasSuccessful():raise ValueError('BAG1 candidate compatibility tests failed')
    return {'ports':[p['name'] for p in registered],'tests':result.testsRun,
            'movement':'both anchor paths checked','runtime_tests':'required separately'}

if __name__=='__main__':
    report=validate(ce_paths.CANDIDATE)
    (ce_paths.CANDIDATE/'PORT_COMPATIBILITY.json').write_text(json.dumps(report,indent=2)+'\n')
    print('BAG1 compatibility checks passed:',', '.join(report['ports']))
