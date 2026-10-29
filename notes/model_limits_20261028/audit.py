"""Read-only retail character census. Run from the project root with Python.

Outputs only beside this script. Original game bytes and archives are never changed.
Counts distinguish stored geometry from type-2 instances, and include hidden variants.
"""
import csv
import hashlib
import json
import io
import re
import struct
import sys
import zipfile
import numpy as np
from PIL import Image
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2_model_edit as E
import bag2anim as A
import bag2gltf as G
import bag2model as M
import bag2ovlmap as O
import bust2inv as INV

OUT = Path(__file__).resolve().parent
source = ROOT / 'extracted/USA/BUST2.BIN'
b = source.read_bytes()
toc = E.toc(b)
meshes, models, textures, rigs = [], [], [], []
names = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander',
         'Kitty-N', 'Hiro', 'Bi-O', 'Capoeira', 'Robo-Z Gold', 'Columbo', 'Sushi Boy',
         'Chichi and Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']
exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
native = struct.unpack_from('<36H', exe, 0x800 + 0x80056850 - 0x80010000)
name_by_entry = {native[i]: names[i] for i in range(18)}

def write_csv(name, rows):
    with (OUT / name).open('w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)

def subtree(nodes, root):
    if root < 0:
        return []
    return [root] + subtree(nodes, nodes[root]['b']) + subtree(nodes, nodes[root]['c'])

for e in list(range(123, 159)) + list(range(195, 231)):
    ent = E.entry(b, e)
    children = E.kids(ent)
    subtable = E.toc(ent)
    n, order, end = M.parse_model(children[0])
    assert end == len(children[0])
    root = 0
    roots = []
    while root >= 0:
        roots.append(root)
        root = n[root]['d']
    canonical = e if e%2 else e-1
    label = name_by_entry[canonical if e < 195 else canonical - 72]
    summary = dict(entry=e, side=1 if e%2 else 2, p1_entry=canonical, p2_entry=canonical+1,
                   p2_identical=E.entry(b,canonical) == E.entry(b,canonical+1), name=label, costume=1 if e < 195 else 2,
                   entry_offset=hex(toc[e][0]), entry_bytes=len(ent),
                   model_offset=hex(toc[e][0] + subtable[0][0]), model_bytes=len(children[0]),
                   animation_bytes=len(children[1]), nodes=len(n), roots=len(roots),
                   matrix_nodes=sum(len(subtree(n, r)) for r in roots[:2]),
                   type1_meshes=0, type2_instances=0, stored_vertices=0, seam_imports=0,
                   stored_polygons=0, stored_triangles_equivalent=0,
                   instanced_polygons=0, instanced_triangles_equivalent=0,
                   max_mesh_vertices_with_seams=0, max_mesh_polygons=0,
                   texture_slots=0, texture_bytes=0, clips=0, max_clip_tracks=0,
                   frame_steps='', used_materials='', packet_bytes_one_buffer='', runtime_bytes_prior_measurement='',
                   p1_free_bytes_prior_measurement='')
    used_materials = set()
    for i in order:
        nd = n[i]
        if nd['type'] not in (1, 2):
            continue
        ref = i if nd['type'] == 1 else nd['ref']
        m = n[ref]['mesh']
        ct = {k: len(v) for k, v in m['prims'].items()}
        used_materials.update(E.mat_name(k,r) for k,rs in m['prims'].items() for r in rs)
        polys = sum(ct.values())
        tris = sum(v * (len(G.PT[k]['corners']) - 2) for k, v in ct.items())
        borrowed = len(m['copy_in'])
        addressed = max([len(m['verts']) - 1] + [w >> 16 for w in m['copy_in']]) + 1
        row = dict(entry=e, name=label, node=i, node_type=nd['type'], mesh_reference=ref,
                   mesh_model_offset=hex(m['off']), mesh_archive_offset=hex(toc[e][0]+subtable[0][0]+m['off']),
                   stored_vertices=len(m['verts']), seam_imports=borrowed,
                   address_space_vertices=addressed, polygons=polys, triangles_equivalent=tris,
                   normals=sum(len(v) for _, v in m['normal_groups']),
                   max_local_index=max(E.fld(r, c['idx']) for k, rs in m['prims'].items()
                                       for r in rs for c in G.PT[k]['corners']),
                   primitive_counts=json.dumps(ct, sort_keys=True))
        meshes.append(row)
        summary['instanced_polygons'] += polys
        summary['instanced_triangles_equivalent'] += tris
        if nd['type'] == 1:
            summary['type1_meshes'] += 1
            summary['stored_vertices'] += len(m['verts'])
            summary['seam_imports'] += borrowed
            summary['stored_polygons'] += polys
            summary['stored_triangles_equivalent'] += tris
        else:
            summary['type2_instances'] += 1
        summary['max_mesh_vertices_with_seams'] = max(summary['max_mesh_vertices_with_seams'], addressed)
        summary['max_mesh_polygons'] = max(summary['max_mesh_polygons'], polys)
    summary['used_materials'] = ','.join(sorted(used_materials))
    texent = E.entry(b, e - 36)
    texchildren = E.kids(texent)
    tt = E.toc(texent)
    for slot, ci in enumerate(E.tex_slots(texchildren)):
        raw = texchildren[ci]
        t = G.tim_parse(raw)
        flags = struct.unpack_from('<I', raw, 4)[0]
        textures.append(dict(entry=e, texture_entry=e-36, child=ci, slot=slot,
                             archive_offset=hex(toc[e-36][0]+tt[ci][0]), tim_bytes=len(raw),
                             width=t['idx'].shape[1], height=t['idx'].shape[0],
                             bpp=[4,8,16,24][flags & 3],
                             clut_width=0 if t['clut'] is None else t['clut'].shape[1],
                             clut_rows=0 if t['clut'] is None else t['clut'].shape[0],
                             zero_palette_entries=0 if t['clut'] is None else int((t['clut']==0).sum()),
                             stp_palette_entries=0 if t['clut'] is None else int(((t['clut'] & 0x8000)!=0).sum())))
        summary['texture_slots'] += 1
        summary['texture_bytes'] += len(raw)
    clips, _ = A.clip_list(children[1])
    summary['clips'] = len(clips)
    summary['max_clip_tracks'] = max(c[7] for c in clips if len(c) >= 8)
    summary['frame_steps'] = ','.join(map(str, sorted({c[6] for c in clips if len(c) >= 8})))
    overlay = texchildren[0]
    maps = O.find_maps(overlay, 0x801CC510 if e%2 else 0x801D3B64)
    variant = int(e >= 195)
    rigs.append(dict(entry=e, name=label, roots=roots, load_order=order,
                     hierarchy=[dict(node=i, type=nd['type'], parent=nd['a'], sibling=nd['b'],
                                     child=nd['c'], next_root=nd['d']) for i, nd in enumerate(n)],
                     slot_track_map=maps[variant] if maps else None))
    if e in E.RUNTIME:
        unknown = sorted({k for nd in n if nd['type']==1 for k in nd['mesh']['prims']} - E.PACKET.keys())
        if unknown:
            summary['packet_bytes_one_buffer'] = 'unsupported types '+','.join(map(str,unknown))
        else:
            packets = E.mesh_packets({i: nd['mesh'] for i, nd in enumerate(n) if nd['type']==1}, n)
            summary['packet_bytes_one_buffer'] = packets
        summary['runtime_bytes_prior_measurement'] = E.RUNTIME[e]
        summary['p1_free_bytes_prior_measurement'] = E.SLOTS['P1'] - ((len(ent)+3)&~3) - E.RUNTIME[e]
    models.append(summary)

write_csv('characters.csv', models)
write_csv('meshes.csv', meshes)
write_csv('textures.csv', textures)
(OUT / 'rigs.json').write_text(json.dumps(rigs, indent=2)+'\n')
archives = []
png_checks=[]
for zpath in sorted((ROOT/'BAG2_decoded/BAG2_archive/characters').rglob('*.zip')):
    with zipfile.ZipFile(zpath) as z:
        bad = z.testzip()
        assert bad is None, (zpath, bad)
        assets = [dict(path=i.filename, bytes=i.file_size, crc=hex(i.CRC)) for i in z.infolist()]
        gltfs = []
        for i in z.infolist():
            if i.filename.endswith('.gltf'):
                j = json.loads(z.read(i))
                gltfs.append(dict(path=i.filename, joints=[len(s['joints']) for s in j.get('skins',[])],
                                  triangles=sum(j['accessors'][p['indices'] if 'indices' in p else p['attributes']['POSITION']]['count']//3
                                                for mesh in j.get('meshes',[]) for p in mesh['primitives']),
                                  animations=len(j.get('animations',[]))))
            match = re.fullmatch(r'textures/bag2_(\d+)_(\d+)_s(\d+)_p(\d+)(_semi)?\.png',i.filename)
            if match:
                en,sub,slot,row = map(int,match.groups()[:4])
                tc=E.kids(E.entry(b,en-36))
                tim=G.tim_parse(tc[E.tex_slots(tc)[slot]])
                pal=G.c15_to_rgba(tim['clut'][row])
                if match.group(5):
                    pal[(tim['clut'][row]&0x8000)!=0,3]=128
                expected=pal[tim['idx']]
                actual=np.asarray(Image.open(io.BytesIO(z.read(i))).convert('RGBA'))
                png_checks.append(dict(archive=zpath.name,path=i.filename,
                                       exact=np.array_equal(expected,actual)))
        archives.append(dict(path=str(zpath.relative_to(ROOT)), sha256=hashlib.sha256(zpath.read_bytes()).hexdigest(),
                             crc_ok=True, assets=assets, gltfs=gltfs))
(OUT/'archives.json').write_text(json.dumps(archives, indent=2)+'\n')
allrows = []
INV.walk(b, '', allrows)
model_blocks = []
for path, kind, size, raw in allrows:
    if path.count('/') != 2 or not kind.startswith('raw:') or len(raw)<20:
        continue
    count = struct.unpack_from('<i',raw)[0]
    if not 0 < count < 1024:
        continue
    try:
        nodes, order, end = M.parse_model(raw)
        if end != len(raw):
            continue
    except Exception:
        continue
    polys = tris = verts = 0
    types = Counter()
    for nd in nodes:
        if nd['type'] != 1:
            continue
        m = nd['mesh']
        verts += len(m['verts'])
        valid = set(range(len(m['verts']))) | {w>>16 for w in m['copy_in']}
        for k, rs in m['prims'].items():
            polys += len(rs)
            types[k] += len(rs)
            tris += len(rs)*(len(G.PT[k]['corners'])-2)
            for r in rs:
                assert all(E.fld(r,c['idx']) in valid for c in G.PT[k]['corners']), (path,k)
    model_blocks.append(dict(path=path, bytes=len(raw), nodes=len(nodes), stored_vertices=verts,
                             polygons=polys, triangles_equivalent=tris,
                             primitive_counts=json.dumps(dict(types),sort_keys=True)))
write_csv('all_model_blocks.csv',model_blocks)
block_by_path={r['path']:r for r in model_blocks}
gltf_checks=[]
for archive in archives:
    for g in archive['gltfs']:
        en,sub=map(int,re.search(r'bag2_(\d+)_(\d+)\.gltf',g['path']).groups())
        stock=block_by_path[f'/{en}/{sub}']
        gltf_checks.append(dict(archive=archive['path'],path=g['path'],
                               counts_match=g['joints']==[stock['nodes']] and g['triangles']==stock['triangles_equivalent']))
(OUT/'archive_checks.json').write_text(json.dumps(dict(gltf=gltf_checks,png=png_checks),indent=2)+'\n')
extra_meshes=[]
for r in model_blocks:
    en,sub=map(int,r['path'].strip('/').split('/'))
    if en not in list(range(123,159))+list(range(195,231)) or sub==0:
        continue
    raw=E.kids(E.entry(b,en))[sub]
    nodes,_,_=M.parse_model(raw)
    for i,nd in enumerate(nodes):
        if nd['type']!=1:
            continue
        m=nd['mesh']
        extra_meshes.append(dict(path=r['path'],node=i,model_offset=hex(m['off']),
                                 vertices=len(m['verts']),seam_imports=len(m['copy_in']),
                                 polygons=sum(len(v) for v in m['prims'].values()),
                                 triangles_equivalent=sum(len(v)*(len(G.PT[k]['corners'])-2) for k,v in m['prims'].items())))
write_csv('extra_meshes.csv',extra_meshes)
summary = dict(source=str(source.relative_to(ROOT)), source_bytes=len(b),
               source_sha256=hashlib.sha256(b).hexdigest(),
               executable_sha256=hashlib.sha256(exe).hexdigest(),
               costumes=len(models)//2, player_entries=len(models), archive_zips=len(archives),
               parsed_model_blocks=len(model_blocks), validated_primitives=sum(r['polygons'] for r in model_blocks),
               archive_gltf_count_checks=len(gltf_checks),archive_gltf_count_mismatches=sum(not r['counts_match'] for r in gltf_checks),
               archive_png_checks=len(png_checks),archive_png_mismatches=sum(not r['exact'] for r in png_checks),
               ranges={key:[min(r[key] for r in models), max(r[key] for r in models)] for key in
                       ['nodes','matrix_nodes','stored_vertices','stored_polygons','stored_triangles_equivalent',
                        'instanced_polygons','instanced_triangles_equivalent','max_mesh_vertices_with_seams',
                        'max_mesh_polygons','texture_slots','model_bytes','entry_bytes','animation_bytes','clips','max_clip_tracks']})
(OUT/'summary.json').write_text(json.dumps(summary, indent=2)+'\n')
print(json.dumps(summary, indent=2))
