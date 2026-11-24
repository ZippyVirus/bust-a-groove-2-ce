"""Add a captured VRAM-page alternative without changing the original TIM export."""
import json,struct,sys,xml.etree.ElementTree as ET
from pathlib import Path
import numpy as np
from PIL import Image
import bag2gltf as G
out=Path(sys.argv[1]);source_folder=out/'models/USA/endings/Archive_275';name='bag2_275_2';capture=out/'evidence/ending_runtime'
folder=capture/'render_alternative';(folder/'textures').mkdir(parents=True,exist_ok=True)
vram=np.frombuffer((capture/'capoeira_ending_vram.bin').read_bytes(),'<u2').reshape(512,1024)
words=vram[256:512,832:896];idx=np.empty((256,256),np.uint8)
for j in range(4):idx[:,j::4]=(words>>(4*j))&15
palette=vram[16,992:1008];rgba=G.c15_to_rgba(palette)[idx]
original=np.array(Image.open(source_folder/'textures'/f'{name}_s2_p0.png'))
assert np.array_equal(rgba[:128],original)
png=f'textures/{name}_runtime_page.png';Image.fromarray(rgba).save(folder/png)
g=json.loads((source_folder/(name+'.gltf')).read_text());binary=bytearray((source_folder/g['buffers'][0]['uri']).read_bytes())
for m in g['meshes']:
    for prim in m['primitives']:
        a=g['accessors'][prim['attributes']['TEXCOORD_0']];view=g['bufferViews'][a['bufferView']];off=view.get('byteOffset',0)+a.get('byteOffset',0)
        uv=np.frombuffer(binary,'<f4',a['count']*2,off).reshape(-1,2);uv[:,1]*=.5
g['buffers'][0]['uri']=name+'_runtime.bin';(folder/g['buffers'][0]['uri']).write_bytes(binary)
for im in g['images']:im['uri']=png
g['asset']['extras']={'provenance':'Additional VRAM pixels captured after retail USA Capoeira ending loader. Source TIM remains separate and unchanged. Content outside TIM depends on runtime VRAM history.'}
(folder/(name+'_runtime.gltf')).write_text(json.dumps(g,separators=(',',':')))
ns={'c':'http://www.collada.org/2005/11/COLLADASchema'};tree=ET.parse(source_folder/(name+'.dae'))
ET.register_namespace('',ns['c'])
for source in tree.findall('.//c:source',ns):
    if source.attrib.get('id','').endswith('_uv'):
        fa=source.find('c:float_array',ns);uv=np.fromstring(fa.text,sep=' ').reshape(-1,2)
        uv[:,1]=1-(1-uv[:,1])*.5;fa.text=' '.join('%.7g'%v for v in uv.reshape(-1))
for im in tree.findall('.//c:image/c:init_from',ns):im.text=png
tree.write(folder/(name+'_runtime.dae'),encoding='utf-8',xml_declaration=True)
note={'original_TIM_preserved':True,'original_UV_preserved_in_main_model':True,'alternate_model':name+'_runtime.dae','alternate_gltf':name+'_runtime.gltf','capture':'evidence/ending_runtime/capoeira_ending_vram.bin','reason':'One original V=130 corner exceeds its 128-row TIM. This alternative samples the actual captured 256-row VRAM page.','limitation':'Outside-image pixels depend on runtime history; this is a captured scene alternative, not invented universal texture data.'}
note['submission_status']='REVIEW ONLY. Excluded from asset ZIP: the larger captured texture requires different UV normalization; submission guidelines require original textures and UVs.'
(folder/'RUNTIME_TEXTURE_NOTE.json').write_text(json.dumps(note,indent=2));print(json.dumps(note))
# Retire only the previously generated copies after the evidence alternative
# has been regenerated. Original model/UV/texture files are untouched.
for old in [source_folder/(name+'_runtime.dae'),source_folder/(name+'_runtime.gltf'),source_folder/(name+'_runtime.bin'),source_folder/png,source_folder/'RUNTIME_TEXTURE_NOTE.json']:
    if old.exists():old.unlink()
