"""pack.py: turn bag2archive.py output into Models Resource style submissions.
For each submission folder: <name>.zip (models + textures + READMEs + Blender script), preview .glb (upload
separately, not in the zip), icon_750x650.png. Usage: pack.py <archive_dir> <preview_dirs,...> <outdir>"""
import sys, os, json, glob, zipfile, shutil
arc, prevs, out = sys.argv[1], sys.argv[2].split(','), sys.argv[3]
here = os.path.dirname(os.path.abspath(__file__))
log = json.load(open(os.path.join(arc, 'archive_log.json')))
by = {}
for r in log: by.setdefault(r['folder'], []).append(r)
def find_prev(name):
    for d in prevs:
        f = glob.glob(os.path.join(d, '**', name + '.glb'), recursive=True)
        if f: return f[0]
for folder, recs in sorted(by.items()):
    cat, key = folder.split('/')
    if cat == 'characters':
        e, nm = key.split('_', 1); title = nm if not nm.startswith('char_') else f'Character {e}'
        sub = f'{title} ({e}+{int(e) + 72})'
    elif cat == 'stages': title = sub = f'Stage {key}'
    else: title = sub = f'Ending show {key}'
    dst = os.path.join(out, cat, sub); os.makedirs(dst, exist_ok=True)
    src = os.path.join(arc, folder)
    lines = [f'Bust a Groove 2 (USA) - {title}', '=' * 60, 'See ARCHIVE_README.txt for the colour rules and what is exact.', '']
    for r in recs:
        lines.append(f"{r['file']}  (archive {r['model']})  {r['joints']} joints, {r['triangles']} triangles, "
                     f"{r['materials']} materials, {r['textures']} textures, {r['animations']} animations")
        lines.append('    parts: ' + ', '.join(r['parts']))
        for p, i in sorted(r['part_info'].items()):
            if 'shown_by_code' in i: lines.append(f"      {p}: node {i['node']}, attached to node {i['attached_to_node']} by event code {i['shown_by_code']}")
            else: lines.append(f"      {p}: node {i['node']}, {i.get('note', '')}")
        lines.append(f"    textures: {r['texture_source']}")
        for w in r['warnings']: lines.append('    note: ' + w)
    zname = os.path.join(dst, f'Bust a Groove 2 - {title}.zip')
    with zipfile.ZipFile(zname, 'w', zipfile.ZIP_DEFLATED) as z:
        for f in sorted(glob.glob(os.path.join(src, '**', '*'), recursive=True)):
            if os.path.isfile(f) and not f.endswith('icon_750x650.png'):
                z.write(f, os.path.relpath(f, src))
        z.write(os.path.join(here, 'ARCHIVE_README.txt'), 'ARCHIVE_README.txt')
        z.write(os.path.join(here, 'blender_bag2_materials.py'), 'blender_bag2_materials.py')
        z.writestr('MODELS.txt', '\n'.join(lines) + '\n')
    main = [r for r in recs if r['file'].endswith('_0')] or recs
    pv = find_prev(main[0]['file'])
    if pv: shutil.copy(pv, os.path.join(dst, 'preview_' + os.path.basename(pv)))
    else: print('no preview for', main[0]['file'])
    if os.path.exists(os.path.join(src, 'icon_750x650.png')): shutil.copy(os.path.join(src, 'icon_750x650.png'), dst)
    print(sub, os.path.getsize(zname) // 1024, 'KB')
shutil.copy(os.path.join(here, 'ARCHIVE_README.txt'), out); shutil.copy(os.path.join(here, 'blender_bag2_materials.py'), out)
