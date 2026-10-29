"""Separate cropped RGBA textures for modelers, with reversible UV mapping.

export ORIGINAL.glb OUTPUT_DIRECTORY
restore EDITED.glb mapping.json OUTPUT.glb
"""
import argparse
import base64
import io
import json
import zlib
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

import bag2_model_edit as E


def append_image(js, data, rgba, name):
    stream = io.BytesIO()
    Image.fromarray(rgba).save(stream, format='PNG')
    data.extend(bytes(-len(data) % 4))
    js['bufferViews'].append({'buffer': 0, 'byteOffset': len(data), 'byteLength': len(stream.getvalue())})
    data.extend(stream.getvalue())
    js['images'].append({'bufferView': len(js['bufferViews']) - 1,
                         'mimeType': 'image/png', 'name': name})
    return len(js['images']) - 1


def append_uv(js, data, uv):
    arr = np.asarray(uv, dtype='<f4')
    data.extend(bytes(-len(data) % 4))
    js['bufferViews'].append({'buffer': 0, 'byteOffset': len(data), 'byteLength': arr.nbytes,
                             'target': 34962})
    data.extend(arr.tobytes())
    js['accessors'].append({'bufferView': len(js['bufferViews']) - 1,
                            'componentType': 5126, 'count': len(arr), 'type': 'VEC2'})
    return len(js['accessors']) - 1


def primitives(js):
    return [p for mesh in js['meshes'] for p in mesh['primitives']]


def export(source, folder):
    g = E.Glb(str(source))
    js, data = g.js, bytearray(g.bin)
    folder.mkdir(parents=True, exist_ok=True)
    (folder / 'textures').mkdir(exist_ok=True)
    groups = {}
    for p in primitives(js):
        mat = js['materials'][p['material']]
        tex = mat.get('pbrMetallicRoughness', {}).get('baseColorTexture')
        if tex is None:
            continue
        ti = tex['index']
        item = groups.setdefault(ti, {'prims': [], 'materials': set()})
        item['prims'].append(p)
        item['materials'].add(mat['name'])
    mapping = {'version': 1, 'materials': {}}
    for number, (ti, group) in enumerate(sorted(groups.items()), 1):
        original = g.image(js['textures'][ti]['source'])
        h, w = original.shape[:2]
        mask = Image.new('L', (w, h))
        draw = ImageDraw.Draw(mask)
        for p in group['prims']:
            uv = g.acc(p['attributes']['TEXCOORD_0'])
            indices = g.acc(p['indices']).astype(int).reshape(-1, 3)
            pixels = np.rint(uv * [w, h] - .5).astype(int)
            for tri in indices:
                draw.polygon([tuple(x) for x in pixels[tri]], fill=255)
        # Keep a one-pixel border around the used regions for sampling at edges.
        from PIL import ImageFilter
        mask = mask.filter(ImageFilter.MaxFilter(3))
        x0, y0, x1, y1 = mask.getbbox()
        visible = original.copy()
        visible[np.asarray(mask) == 0] = 0
        crop = visible[y0:y1, x0:x1]
        name = f'texture_{number:02d}'
        Image.fromarray(crop).save(folder / 'textures' / f'{name}.png')
        js['textures'][ti]['source'] = append_image(js, data, crop, name)
        info = {'box': [x0, y0, x1, y1], 'page_size': [w, h],
                'mask': base64.b64encode(zlib.compress(np.asarray(mask)[y0:y1, x0:x1].tobytes())).decode(),
                'texture': f'textures/{name}.png'}
        for mat in group['materials']:
            mapping['materials'][mat] = info
        for p in group['prims']:
            uv = g.acc(p['attributes']['TEXCOORD_0'])
            mapped = (uv * [w, h] - [x0, y0]) / [x1 - x0, y1 - y0]
            p['attributes']['TEXCOORD_0'] = append_uv(js, data, mapped)
    # Drop orphaned full-page images from the visible image list.
    used = sorted({t['source'] for t in js['textures']})
    remap = {old: new for new, old in enumerate(used)}
    js['images'] = [js['images'][i] for i in used]
    for t in js['textures']:
        t['source'] = remap[t['source']]
    js['buffers'][0]['byteLength'] = len(data)
    E.write_container(str(folder / 'Bio-O_Normal_Modeler.glb'), js, data)
    import shutil
    conversion = folder / '_conversion'
    conversion.mkdir(exist_ok=True)
    shutil.copyfile(source, conversion / 'original_game_layout.glb')
    (conversion / 'mapping.json').write_text(json.dumps(mapping, indent=2) + '\n')
    print(f'Exported {len(groups)} cropped RGBA textures to {folder}')


def restore(source, mapping_path, output):
    mapping = json.loads(mapping_path.read_text())
    baseline = E.Glb(str(mapping_path.parent / 'original_game_layout.glb'))
    g = E.Glb(str(source))
    js, data = g.js, bytearray(g.bin)
    original_by_material = {}
    for m in baseline.js['materials']:
        tex = m.get('pbrMetallicRoughness', {}).get('baseColorTexture')
        if tex:
            original_by_material[m['name']] = baseline.image(baseline.js['textures'][tex['index']]['source'])
    done = set()
    for p in primitives(js):
        m = js['materials'][p['material']]
        # Blender can add a numeric suffix to material names.
        import re
        name = re.sub(r'\.\d{3}$', '', m['name'])
        info = mapping['materials'].get(name)
        if info is None:
            if name != 'col':
                raise ValueError(f'Unknown material: {name}')
            continue
        x0, y0, x1, y1 = info['box']
        w, h = info['page_size']
        uv = g.acc(p['attributes']['TEXCOORD_0'])
        mapped = (uv * [x1 - x0, y1 - y0] + [x0, y0]) / [w, h]
        p['attributes']['TEXCOORD_0'] = append_uv(js, data, mapped)
        ti = m['pbrMetallicRoughness']['baseColorTexture']['index']
        if ti in done:
            continue
        done.add(ti)
        crop = g.image(js['textures'][ti]['source'])
        if crop.shape[:2] != (y1 - y0, x1 - x0):
            raise ValueError(f'{name}: keep texture dimensions {x1-x0} x {y1-y0}')
        original = original_by_material[name].copy()
        # Only changed texels are pasted, preserving unused baseline pixels exactly.
        reference = original[y0:y1, x0:x1].copy()
        mask = np.frombuffer(zlib.decompress(base64.b64decode(info['mask'])), np.uint8).reshape(reference.shape[:2])
        reference[mask == 0] = 0
        changed = np.any(crop != reference, axis=2)
        region = original[y0:y1, x0:x1]
        region[changed] = crop[changed]
        js['textures'][ti]['source'] = append_image(js, data, original, name)
    js['buffers'][0]['byteLength'] = len(data)
    E.write_container(str(output), js, data)
    print(f'Restored game texture layout: {output}')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    sp = ap.add_subparsers(dest='command', required=True)
    p = sp.add_parser('export')
    p.add_argument('source', type=Path)
    p.add_argument('folder', type=Path)
    p = sp.add_parser('restore')
    p.add_argument('source', type=Path)
    p.add_argument('mapping', type=Path)
    p.add_argument('output', type=Path)
    a = ap.parse_args()
    if a.command == 'export':
        export(a.source, a.folder)
    else:
        restore(a.source, a.mapping, a.output)
