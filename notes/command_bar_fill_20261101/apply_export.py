"""Offline equivalent of timing_display.py --apply for this isolated worktree.
Uses the same guarded plan, but writes only this worktree's Game Flow export.
Canonical Studio is NOT touched; the integration owner runs
`python tools/timing_display.py --apply` under the ghidra lock (guards accept this receipt)."""
import json,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools'))
import timing_display as T,ce_ghidra as g
plan=T.make()
print({k:len(v) for k,v in plan.changes.items()})
assert set(plan.changes)<={'Game Flow'}
text=g.EDITS.read_bytes();doc=json.loads(text)
comp=next(c for c in doc['components'] if c['name']=='Game Flow')
print('sample',{k:(v[:16] if isinstance(v,str) else v) for k,v in comp['changes'][0].items()})
m=json.loads(g.MANIFEST.read_text());c=next(x for x in m['components'] if x['name']=='Game Flow')
base=int(c['base'],16);old=Path(c['baseline']).read_bytes();new=bytes(plan.data['Game Flow'][1])
assert len(old)==len(new)
keys=set(comp['changes'][0])
changes=[];i=0
while i<len(old):
    if old[i]==new[i]:i+=1;continue
    j=i
    while j<len(old) and old[j]!=new[j]:j+=1
    changes.append(dict(offset=i,old=old[i:j].hex(),new=new[i:j].hex()));i=j
extra=keys-{'offset','old','new'}
print('extra keys',extra)
for q in changes:
    if 'address' in extra:q['address']=f'{base+q["offset"]:08X}'
others=[dict(x) for x in doc['components'] if x['name']!='Game Flow']
comp['changes']=changes
out=json.dumps(doc,indent=2)+'\n'
g.EDITS.write_text(out,encoding='utf-8',newline='\n')
T.RECEIPT.write_bytes((T.WORK/'imported.next.json').read_bytes())
T.record_annotations(json.loads(T.RECEIPT.read_text()))
assert others==[x for x in json.loads(g.EDITS.read_text())['components'] if x['name']!='Game Flow']
assert T.verify_import()
print('Game Flow export updated:',len(changes),'runs; other components identical')
