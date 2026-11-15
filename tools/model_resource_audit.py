"""Inventory retail models conservatively; preserve aliases and report export gaps."""
import argparse, collections, hashlib, json, struct, sys, zipfile
from pathlib import Path
import bag2gltf as G

def sha(b): return hashlib.sha256(b).hexdigest()

def inventory(path):
    data = path.read_bytes(); rows = []; G.inv.walk(data, '', rows)
    models = []; candidates = []; leaves = []
    for p, kind, size, b in rows:
        if not kind.startswith('raw:'): continue
        leaves.append({'path':p, 'size':size, 'sha256':sha(b)})
        if len(b) < 20: continue
        n = struct.unpack_from('<i', b)[0]
        if not 0 < n < 2048 or 4+16*n > len(b): continue
        links = struct.unpack_from('<'+'i'*(4*n), b, 4)
        if not all(-1 <= v < n for v in links): continue
        try:
            nodes, order, end = G.M.parse_model(b)
            assert len(order) == n and len(set(order)) == n
            assert end == len(b), f'trailing bytes: {len(b)-end}'
            types = collections.Counter(nd['type'] for nd in nodes)
            rec = {'path':p, 'size':size, 'sha256':sha(b), 'nodes':n,
                   'types':dict(types), 'primitives':sum(len(v) for nd in nodes if nd['type']==1 for v in nd['mesh']['prims'].values()),
                   'type2_refs':[{'node':i,'relative':nd['ref'],'target':i+nd['ref']} for i,nd in enumerate(nodes) if nd['type']==2]}
            models.append(rec)
        except Exception as e:
            candidates.append({'path':p,'nodes':n,'error':str(e)})
    return {'input':str(path),'sha256':sha(data),'archive_items':len(rows),'models':models,
            'unresolved_candidates':candidates,'unclassified_raw_leaves':leaves}, rows

def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--root',type=Path,required=True); ap.add_argument('--out',type=Path,required=True)
    args=ap.parse_args(); args.out.mkdir(parents=True,exist_ok=True)
    reports={}
    for region in ['USA','JPN']:
        report, _=inventory(args.root/'extracted'/region/'BUST2.BIN')
        reports[region]=report
        (args.out/f'inventory_{region}.json').write_text(json.dumps(report,indent=2))
        print(region, 'models',len(report['models']),'unique',len({m['sha256'] for m in report['models']}),'types',dict(sum((collections.Counter(m['types']) for m in report['models']),collections.Counter())), 'candidates',report['unresolved_candidates'])
    usa={m['sha256'] for m in reports['USA']['models']}
    unique=[m for m in reports['JPN']['models'] if m['sha256'] not in usa]
    (args.out/'japanese_different_model_bytes.json').write_text(json.dumps(unique,indent=2))
    old=[]
    for p in (args.root/'BAG2_decoded/BAG2_archive').rglob('*.zip'):
        with zipfile.ZipFile(p) as z:
            old.append({'zip':str(p),'bad_member':z.testzip(),'models':[n for n in z.namelist() if n.endswith('.dae')], 'entries':len(z.namelist())})
    (args.out/'existing_packages.json').write_text(json.dumps(old,indent=2))
    print('JPN different model bytes',len(unique),'old ZIPs',len(old),'DAEs',sum(len(z['models']) for z in old))

if __name__=='__main__': main()
