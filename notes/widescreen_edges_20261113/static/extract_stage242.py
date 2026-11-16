import sys, os, importlib.util, struct
root = sys.argv[1]; out = sys.argv[2]
spec = importlib.util.spec_from_file_location('bag2gltf', os.path.join(root, 'tools', 'bag2gltf.py'))
G = importlib.util.module_from_spec(spec); spec.loader.exec_module(G)
rows = []; G.inv.walk(open(os.path.join(root, 'extracted', 'USA', 'BUST2.BIN'), 'rb').read(), '', rows)
for p, k, s, b in rows:
    if p.startswith('/242/') or p == '/242':
        print(p, k, s, len(b) if b is not None else None)
        if p.count('/') == 2 and b is not None:
            open(os.path.join(out, 'e242_' + p.split('/')[2] + '.bin'), 'wb').write(b)
