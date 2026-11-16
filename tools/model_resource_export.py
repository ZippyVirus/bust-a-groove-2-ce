"""Build traceable review packages from both retail archives, without claiming runtime parity."""
import argparse, collections, hashlib, json, shutil, struct, zipfile
from pathlib import Path
import numpy as np
import bag2archive as A
from model_resource_audit import inventory, sha
from model_resource_bindings import resolve as resolve_bindings, textures as bound_textures
G=A.G
from model_resource_pose import hand_place
G.hand_place=hand_place
HOST_TABLE_PATH=Path(__file__).parent/'bag2_host_handtable.json'
HOST_TABLE=json.loads(HOST_TABLE_PATH.read_text())if HOST_TABLE_PATH.exists()else{}
ORIGINAL_BUILD=G.build
ORIGINAL_BUILD_ANIMS=G.build_anims
ORIGINAL_FIND_MAPS=G.OV.find_maps
CURRENT_ANIMATION={}

def mapped_tracks(body,base):
    return ORIGINAL_FIND_MAPS(body,CURRENT_ANIMATION.get('overlay_base',base))
G.OV.find_maps=mapped_tracks

def correct_key_times(anims,block,fps):
    clips,_=G.AN.clip_list(block)
    for an in anims:
        ci=int(an['name'][4:]);d=G.AN.decode_clip(clips[ci]);keys=[];times=[]
        for frame in range(d['frames']):
            key=(d['frames']-2)//d['step']+1 if frame==d['frames']-1 and d['step']>1 else frame//d['step']
            if not keys or key!=keys[-1]:keys.append(key);times.append(frame/fps)
        assert max(keys)<d['keys']
        an['times']=times
        channels=[]
        for ch in an['channels']:
            if len(ch)==3:channels.append((ch[0],ch[1],[ch[2][k]for k in keys]))
            else:channels.append(ch)
        an['channels']=channels
    return anims

def step_anims(*args,**kw):
    args=list(args)
    if len(args)>7:args[7]='STEP'
    else:kw['interp']='STEP'
    anims,note=ORIGINAL_BUILD_ANIMS(*args,**kw)
    R,p=args[0],args[1];blockpath='/'+p.split('/')[1]+'/1'
    if anims:correct_key_times(anims,R[blockpath][1],args[5])
    for prefix,block in CURRENT_ANIMATION.get('extra_clips',[]):
        other=dict(R);other[blockpath]=('raw:animation',block)
        more,why=ORIGINAL_BUILD_ANIMS(other,*args[1:],**kw)
        if more:correct_key_times(more,block,args[5])
        for an in more:an['name']=prefix+an['name']
        anims.extend(more)
    hands=args[8]if len(args)>8 else kw.get('hands')
    if hands:
        from model_resource_shared_matrices import channels
        channels(anims,hands)
    return anims,note
G.build_anims=step_anims

def ccw_build(*a,**kw):
    kw['mesh_scale']=True
    result=list(ORIGINAL_BUILD(*a,**kw))
    result[3]=[(key,[cs[0],cs[2],cs[1]]) for key,cs in result[3]]
    return tuple(result)
G.build=ccw_build

NAMES=['Heat','Strike','Comet','Tsutomu','Kelly','Shorty','Pander','Kitty-N','Hiro','Bi-O','Capoeira','Robo-Z Gold','Columbo','Sushi Boy','Chichi and Sally','Michael Doi','McLoad','Hustle Kong']

def fingerprint(b,tex):
    return sha(b+b''.join(t['idx'].tobytes()+(t['clut'].tobytes() if t['clut'] is not None else b'') if t else b'NONE' for t in tex))

def scene_textures(R,p,b):
    """Scene lookup must not apply USA character entry numbers to the Japanese archive."""
    top=int(p.split('/')[1]);use=G.slot_usage(b)
    if not use:return [],'untextured'
    for d in [0,-1,1,-2,2,-3,3]+[x for i in range(4,40) for x in (-i,i)]:
        cand=G.tex_sets(R,top+d)
        if cand and G.fits(cand,use):return [G.tim_parse(tb) for _,tb in cand],f'entry {top+d} (scene fit heuristic; runtime confirmation required)'
    return [],'no complete fitting scene texture set'

def small_meshes(b,nodes,world,parent,out,name,local=None):
    tris=[]; owners=[]; raw=[]
    for i,nd in enumerate(nodes):
        if nd['type'] not in (3,4): continue
        o=nd['mesh']['off']; t=nd['type']
        nv=struct.unpack_from('<i',b,o+(8 if t==3 else 16))[0]
        start=o+(12 if t==3 else 76)
        verts=np.array([struct.unpack_from('<3h',b,start+8*j) for j in range(nv)],float)/25000
        if local is not None:verts*=local[i][4]
        wv=(world[i]@np.c_[verts,np.ones(nv)].T).T[:,:3]
        rec={'node':i,'type':t,'vertices_game_units':[list(struct.unpack_from('<4h',b,start+8*j)) for j in range(nv)]}
        if t==4:
            nt,nq=struct.unpack_from('<hh',b,o+20); p=start+8*nv; rec['records']=[]
            for j in range(nt+nq):
                r=b[p+8*j:p+8*j+8]; rec['records'].append(r.hex())
                # 8003811C reads indices at bytes 1,2,3. 800381BC emits quad in order 3,0,2,1.
                ix=[r[1],r[2],r[3]] if j<nt else [r[3],r[0],r[2],r[1]]
                assert all(v<nv for v in ix),(i,ix,nv)
                # Converted to CCW export convention. Colour bytes retained separately, shading is contextual.
                corners=[(wv[v],i,None,tuple(r[4:7]),None) for v in ix]
                for a,c,d in ([(0,2,1)] if len(ix)==3 else [(0,2,1),(1,2,3)]):
                    tris.append((('col',0,0,0),[corners[a],corners[c],corners[d]]));owners.append(i)
        raw.append(rec)
    if tris:
        labels={i:f'secondary_node{i:02d}' for i in set(owners)}
        parts,mats,warn=A.prepare(tris,owners,labels,[])
        A.write_dae(str(out/(name+'_secondary.dae')),name+'_secondary',nodes,world,parent,parts,mats,{})
    if raw: (out/(name+'_secondary_records.json')).write_text(json.dumps(raw,indent=1))
    return {'type4_triangles':len(tris),'type3_point_sets':sum(r['type']==3 for r in raw)}

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--out',type=Path,required=True)
    args=ap.parse_args();args.out.mkdir(parents=True,exist_ok=True);(args.out/'evidence').mkdir(exist_ok=True)
    exe=(args.root/'extracted/USA/SLUS_011.59').read_bytes()
    overlays=struct.unpack_from('<36H',exe,0x800+0x80056778-0x80010000)
    names={overlays[i]+36:NAMES[i%18] for i in range(36)}
    names.update({e+72:n for e,n in list(names.items())})
    reports={};tables={}
    for reg in ['USA','JPN']:
        report,rows=inventory(args.root/'extracted'/reg/'BUST2.BIN');reports[reg]=report
        tables[reg]={p:(k,b) for p,k,s,b in rows}
    bindings={reg:resolve_bindings(args.root,reg,tables[reg])for reg in tables}
    usa_models=struct.unpack_from('<72H',exe,0x800+0x80056850-0x80010000)
    fever_tables={}
    for reg,addr in [('USA',0x80056704),('JPN',0x8005510c)]:
        binary=(args.root/'extracted'/reg/('SLUS_011.59'if reg=='USA'else'SLPM_862.19')).read_bytes()
        fever_tables[reg]=struct.unpack_from('<36H',binary,0x800+addr-0x80010000)
    for reg,bs in bindings.items():
        (args.out/'evidence'/f'bindings_{reg}.json').write_text(json.dumps(bs,indent=2))
    # Pair archive model occurrences in disc order. Verify node counts and types before using USA identities.
    assert len(reports['USA']['models'])==len(reports['JPN']['models'])
    correspondence={}
    for u,j in zip(reports['USA']['models'],reports['JPN']['models']):
        correspondence[j['path']]=u['path']
    seen={};records=[];aliases=[];errors=[];preview_written=set();used_names=set()
    for reg in ['USA','JPN']:
        R=tables[reg]
        for item in reports[reg]['models']:
            p=item['path']; b=R[p][1];top=int(p.split('/')[1]);sub=p.split('/')[2]
            logical=p if reg=='USA' else correspondence[p]
            e=int(logical.split('/')[1]); dancer=123<=e<=230
            binding=bindings[reg][top]
            tex=bound_textures(R,binding);why=f"entry {binding['texture_entry']} (retail loader binding; explicit slot paths)"
            tex=tex or []
            actor=binding['role']in('character','ending_actor')
            canonical=usa_models[binding['costume']*36+binding['character']]if actor else 129
            feverpath=f"/{fever_tables[reg][binding['character']*2]}/0"if actor else None
            extras=[('fever_',R[feverpath][1])]if feverpath and feverpath in R and sub=='0'else []
            host=binding['role']=='host'and sub=='0'
            clip=R.get(f'/{top}/1',('',b''))[1]if sub=='0' and(actor or host)else b''
            sig=sha(bytes.fromhex(fingerprint(b,tex))+clip+b''.join(x[1]for x in extras))
            if sig in seen:
                aliases.append({'region':reg,'model':p,'matches':seen[sig],'fingerprint':sig});continue
            category='characters' if dancer else ('stages' if 231<=e<=245 else 'endings')
            title=names.get(e,f'Archive {e}') if dancer else f'Archive {e}'
            folder=f'{reg}/{category}/{title.replace(" ","_")}'
            out=args.out/'models'/folder;out.mkdir(parents=True,exist_ok=True)
            # Virtual USA identity supplies existing hand and animation maps for Japanese dancer packages.
            virtual=R;vp=p
            if actor or host:
                if host:canonical=129
                vp=f'/{canonical}/{sub}'
                virtual={rp:value for rp,value in R.items() if not rp.startswith(f'/{canonical}/')and not rp.startswith(f'/{canonical-36}/')}
                for rp,(k,rb) in R.items():
                    if rp.startswith(f'/{top}/'): virtual[f'/{canonical}/'+rp.split('/',2)[2]]=(k,rb)
                    if rp.startswith(f"/{binding['texture_entry']}/"): virtual[f'/{canonical-36}/'+rp.split('/',2)[2]]=(k,rb)
            saved_heat=G.HT['129']
            if host:
                ht=HOST_TABLE[str(binding['winner'])]
                assert sha(b)==ht['model_sha256'],'Host setup table needs regional runtime verification'
                G.HT['129']=ht
            overlay_base=(0x801D3B64 if reg=='USA'else 0x801D37D0)if host else(0x801CC510 if reg=='USA'else 0x801CC090)
            CURRENT_ANIMATION.clear();CURRENT_ANIMATION.update({'extra_clips':extras,'overlay_base':overlay_base})
            try:
                log=[];output_name='bag2_'+(p if host else vp).strip('/').replace('/','_')
                if(folder,output_name)in used_names:output_name='bag2_'+p.strip('/').replace('/','_')
                used_names.add((folder,output_name))
                rec=A.export_model(virtual,vp,b,tex,str(out),25000,30,log,output_name=output_name)
                if rec is None: raise ValueError('no type-1 geometry')
                name=rec['file']; hands=G.HT.get(str(canonical)) if(actor or host)and sub=='0'else None
                nodes,world,local,tris,missing,parent=G.build(b,25000,hands,decal=0)
                rec.update(small_meshes(b,nodes,world,parent,out,name,local))
                rec.update({'region':reg,'source_model':p,'source_sha256':sha(b),'texture_source':why,'texture_binding':binding,'folder':folder,'title':title,'fingerprint':sig,'submission_status':'HOLD_FOR_RUNTIME_AND_VISUAL_REVIEW'})
                if reg=='JPN': rec['regional_identity_note']='Retail regional binding tables supply actor identity; natural Japanese-exclusive appearance comparison remains open'
                if folder not in preview_written or sub=='0' and not (args.out/'submissions'/folder/'preview.glb').exists():
                    dst=args.out/'submissions'/folder;dst.mkdir(parents=True,exist_ok=True)
                    hidden=set(G.hand_tracks(nodes,hands,[],30)[0]) if hands else set()
                    # Preview is a conventional shader approximation with separate decal layers.
                    pn,pw,pl,pt,pm,pp=G.build(b,25000,hands)
                    G.write_glb(str(dst/'preview.glb'),pn,pw,pl,pt,tex,name,(),pp,hidden)
                    preview_written.add(folder)
                seen[sig]={'region':reg,'model':p,'folder':folder,'file':name};records.append(rec)
                print(reg,p,'->',folder,'secondary',rec['type4_triangles'],flush=True)
            except Exception as ex:
                errors.append({'region':reg,'model':p,'error':repr(ex)});print('ERROR',reg,p,repr(ex),flush=True)
            finally:G.HT['129']=saved_heat
    (args.out/'export_manifest.json').write_text(json.dumps({'models':records,'aliases':aliases,'errors':errors},indent=2))
    grouped=collections.defaultdict(list)
    for r in records: grouped[r['folder']].append(r)
    for folder,recs in grouped.items():
        dst=args.out/'submissions'/folder;dst.mkdir(parents=True,exist_ok=True)
        source=args.out/'models'/folder
        notes='REVIEW EXPORT. Do not describe as perfect or fully runtime verified.\n'
        notes+='DAE: skinned rest pose and original colours. GLTF: clips where decoder supports them, assumed 30 fps.\n'
        notes+='Secondary DAE: type-4 geometry. Type-3 records are vertex sets without decoded faces.\n'
        notes+='Preview approximates PS1 shading; decal and transparency rules require review.\n'
        notes+='See submission.json and the top-level handoff for unresolved texture and runtime checks.\n'
        (source/'README.txt').write_text(notes)
        shutil.copy(Path(__file__).parent/'archive/blender_bag2_materials.py',source)
        with zipfile.ZipFile(dst/'asset.zip','w',zipfile.ZIP_DEFLATED) as z:
            for f in sorted(source.rglob('*')):
                if f.is_file():z.write(f,f.relative_to(source))
        meta={'game':'Bust A Groove 2','console':'PlayStation','name':recs[0]['title']+(' (Japanese Differences)' if folder.startswith('JPN') else ''),'section':folder.split('/')[1],
              'status':'HOLD_FOR_RUNTIME_AND_VISUAL_REVIEW','asset':'asset.zip','icon':'icon.png','preview_icon':'preview.png','preview_model':'preview.glb','models':recs,'tags':[],'contributors':[],
              'notes':'Direct retail extraction. Review unresolved evidence before submission. Do not select Bust A Groove (first game).'}
        (dst/'submission.json').write_text(json.dumps(meta,indent=2))
    print('EXPORTED',len(records),'ALIASES',len(aliases),'ERRORS',len(errors),'PACKAGES',len(grouped),flush=True)

if __name__=='__main__':main()
