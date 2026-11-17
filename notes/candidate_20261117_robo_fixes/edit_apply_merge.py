"""robo1_studio --apply: merge each component's planned changes into non-overlapping runs (Studio refuses overlapping
edits in one patch_bytes request; the 2026-11-17 two-giant edits overwrite parts of the 2026-11-15 regions)."""
import sys
from pathlib import Path


def sub(path, old, new):
    p = Path(path)
    t = p.read_bytes().decode('utf-8')
    crlf = '\r\n' in t
    t = t.replace('\r\n', '\n')
    assert t.count(old) == 1, (path, t.count(old))
    t = t.replace(old, new)
    if crlf:
        t = t.replace('\n', '\r\n')
    p.write_bytes(t.encode('utf-8'))


for root in sys.argv[1:]:
    F = f'{root}/tools/robo1_studio.py'
    sub(F, '''def main():
    ap = argparse.ArgumentParser(''', '''def merged(changes):
    """Non-overlapping runs of a component's planned changes: each byte's first old and last new value (2026-11-17)."""
    old, new = {}, {}
    for c in changes:
        a = int(c['address'], 16)
        for i, (o, n) in enumerate(zip(bytes.fromhex(c['old']), bytes.fromhex(c['new']))):
            old.setdefault(a + i, o)
            new[a + i] = n
    runs, keys = [], sorted(new)
    for a in keys:
        if runs and runs[-1][0] + len(runs[-1][1]) == a:
            runs[-1][1].append(new[a]); runs[-1][2].append(old[a])
        else:
            runs.append((a, bytearray([new[a]]), bytearray([old[a]])))
    return [dict(address=f'{a:08X}', old=bytes(o).hex(), new=bytes(n).hex(), disassemble=True)
            for a, n, o in runs if bytes(n) != bytes(o)]


def main():
    ap = argparse.ArgumentParser(''')
    sub(F, '''            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))''',
        '''            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps(merged(changes))))''')
print('ok')
