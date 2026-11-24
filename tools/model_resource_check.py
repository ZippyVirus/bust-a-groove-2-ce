"""Validate written files, cross-format corner data and source texture pixels."""
import collections,json,re,struct,sys,zipfile,xml.etree.ElementTree as ET
from pathlib import Path
import numpy as np
from PIL import Image
import bag2gltf as G

root=Path(sys.argv[1]);out=Path(sys.argv[2]);manifest=json.loads((out/'export_manifest.json').read_text())
R={}
for reg in ['USA','JPN']:
    rows=[];G.inv.walk((root/'extracted'/reg/'BUST2.BIN').read_bytes(),'',rows);R[reg]={p:(k,b) for p,k,s,b in rows}
ns={'c':'http://www.collada.org/2005/11/COLLADASchema'}
results=[];imagecount=0;daecount=0
components={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4,'MAT4':16};dtypes={5126:'<f4',5123:'<u2',5125:'<u4',5121:'u1',5122:'<i2',5120:'i1'}
for r in manifest['models']:
    errors=[];folder=out/'models'/r['folder'];name=r['file'];b=R[r['region']][r['source_model']][1]
    try:
        g=json.loads((folder/(name+'.gltf')).read_text());binary=(folder/g['buffers'][0]['uri']).read_bytes()
        assert len(binary)==g['buffers'][0]['byteLength']
        def arr(i):
            a=g['accessors'][i];v=g['bufferViews'][a['bufferView']];dt=np.dtype(dtypes[a['componentType']]);n=a['count']*components[a['type']];off=v.get('byteOffset',0)+a.get('byteOffset',0)
            assert off+n*dt.itemsize<=len(binary)
            x=np.frombuffer(binary,dt,n,off).reshape(-1,components[a['type']]);assert np.isfinite(x).all();return x
        for i in range(len(g['accessors'])):arr(i)
        for mesh in g['meshes']:
            for prim in mesh['primitives']:
                at=prim['attributes'];assert len(arr(at['POSITION']))%3==0
                assert arr(at['JOINTS_0']).max()<len(g['skins'][0]['joints'])
                assert np.allclose(arr(at['WEIGHTS_0']).sum(axis=1),1)
        tree=ET.parse(folder/(name+'.dae'));geo={x.attrib['name']:x for x in tree.findall('.//c:library_geometries/c:geometry',ns)}
        for mesh in g['meshes']:
            ge=geo[mesh['name']];sources={s.attrib['id'].rsplit('_',1)[-1]:np.fromstring(s.find('c:float_array',ns).text,sep=' ') for s in ge.findall('c:mesh/c:source',ns)}
            for semantic,suffix,width in [('POSITION','pos',3),('NORMAL','nrm',3),('COLOR_0','col',4),('TEXCOORD_0','uv',2)]:
                expected=[]
                for p in mesh['primitives']:
                    if semantic in p['attributes']:a=arr(p['attributes'][semantic]).copy()
                    elif semantic=='TEXCOORD_0':a=np.zeros((len(arr(p['attributes']['POSITION'])),2))
                    else:continue
                    if semantic=='COLOR_0':
                        rgb=a[:,:3];a[:,:3]=np.where(rgb<=.0031308,rgb*12.92,1.055*rgb**(1/2.4)-.055)
                    if semantic=='TEXCOORD_0':a[:,1]=1-a[:,1]
                    expected.append(a)
                assert np.allclose(sources[suffix].reshape(-1,width),np.concatenate(expected),atol=2e-6),semantic
        for dae in folder.glob(name+'*.dae'):
            dt=ET.parse(dae);ids=[e.attrib['id'] for e in dt.iter() if 'id' in e.attrib];assert len(ids)==len(set(ids))
            for fa in dt.findall('.//c:float_array',ns):
                values=np.fromstring(fa.text or '',sep=' ');assert len(values)==int(fa.attrib['count']);assert np.isfinite(values).all()
            for img in dt.findall('.//c:image/c:init_from',ns):assert (folder/img.text).is_file()
            daecount+=1
        n,order,end=G.M.parse_model(b)
        expected=sum(len(rs)*(2 if len(G.PT[k]['corners'])==4 else 1) for nd in n if nd['type']==1 for k,rs in nd['mesh']['prims'].items())
        assert r['triangles']==expected,(r['triangles'],expected)
        secondary_expected=sum(struct.unpack_from('<h',b,nd['mesh']['off']+20)[0]+2*struct.unpack_from('<h',b,nd['mesh']['off']+22)[0] for nd in n if nd['type']==4)
        secondary_file=folder/(name+'_secondary.dae')
        secondary_actual=sum(int(x.attrib['count']) for x in ET.parse(secondary_file).findall('.//c:triangles',ns)) if secondary_file.exists() else 0
        assert secondary_actual==secondary_expected,(secondary_actual,secondary_expected)
        if r['textures']:
            entry=int(re.search(r'entry (\d+)',r['texture_source']).group(1))
            tex=[G.tim_parse(R[r['region']][p][1])for p in r['texture_binding']['slot_paths']] if 'texture_binding'in r else G.char_textures(R[r['region']],entry) if 'character' in r['texture_source'] else [G.tim_parse(tb) for _,tb in G.tex_sets(R[r['region']],entry)]
            for png in (folder/'textures').glob(name+'_s*.png'):
                mt=re.search(r'_s(\d+)_p(\d+)(_semi)?\.png$',png.name);slot,row=int(mt[1]),int(mt[2]);tim=tex[slot]
                if tim['clut'] is not None:
                    assert row<tim['clut'].shape[0],(slot,row,tim['clut'].shape)
                    words=tim['clut'][row][tim['idx']]
                else:words=tim['idx']
                expected=np.empty((*words.shape,4),np.uint8)
                for c,shift in enumerate((0,5,10)):
                    v=(words.astype(np.uint32)>>shift)&31;expected[:,:,c]=(v*8)|(v>>2)
                expected[:,:,3]=np.where(words==0,0,np.where(((words&0x8000)!=0)&bool(mt[3]),128,255))
                assert np.array_equal(np.array(Image.open(png).convert('RGBA')),expected),png.name
                imagecount+=1
    except Exception as ex:errors.append(repr(ex))
    results.append({'region':r['region'],'model':r['source_model'],'file':name,'errors':errors})
packages=[]
for zpath in (out/'submissions').rglob('asset.zip'):
    with zipfile.ZipFile(zpath) as z:
        packages.append({'zip':str(zpath.relative_to(out)),'bad_member':z.testzip(),'size':zpath.stat().st_size,'dae_files':sum(n.endswith('.dae') for n in z.namelist()),'embedded_preview':any(n.endswith('.glb') for n in z.namelist())})
report={'models_checked':len(results),'dae_files_checked':daecount,'png_pixels_checked_in_files':imagecount,'models_with_errors':sum(bool(x['errors']) for x in results),'models':results,'packages':packages,'limitations':'Structural and cross-format validation is not runtime or visual equivalence. Source recognizer cannot exclude undiscovered formats.'}
(out/'evidence/file_checks.json').write_text(json.dumps(report,indent=2));print(json.dumps({k:v for k,v in report.items() if k not in ('models','packages')}));print('ERRORS',[(r['model'],r['errors']) for r in results if r['errors']])
