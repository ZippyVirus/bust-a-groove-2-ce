"""Retire Heat's unreachable post-draw tail without discarding Studio edits."""
import sys,json,struct
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan
p=Plan();start,end=0x3b90,0x3c80;report={}
for c in p.m['components']:
    name=c['name']
    if name.startswith('Frida - ') and name!='Frida - Stage' or name in ('Hamm - P1','Hamm - P2','Hamm - Alt - P1','Hamm - Alt - P2'):
        base,data=p.data[name];lo,hi=base+start,base+end
        baseline=Path(c['baseline']).read_bytes()
        assert data[start:end]==baseline[start:end],name+' tail has independent edits'
        # The replacement hook is an unconditional jump away from this body.
        assert struct.unpack_from('<I',data,start-8)[0]>>26==2
        refs=[]
        for i in range(0,len(data)-3,4):
            if start<=i<end:continue
            w=struct.unpack_from('<I',data,i)[0];op=w>>26
            target=(0x80000000|((w&0x3ffffff)<<2)) if op in (2,3) else w
            if lo<=target<hi:refs.append(hex(base+i))
            if op in (1,4,5,6,7):
                target=base+i+4+struct.unpack('<h',struct.pack('<H',w&65535))[0]*4
                if lo<=target<hi:refs.append(hex(base+i))
        assert not refs,(name,refs)
        p.put(name,lo,bytes(end-start),'Retire unreachable original Heat per-frame body after replacement jump',True)
        report[name]=dict(range=[hex(lo),hex(hi)],tail_matches_frozen_baseline=True,external_body_references=refs)
Path('notes/port_cleanup_20261026/host_tail_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
Path('notes/port_cleanup_20261026/host_tail_audit.json').write_text(json.dumps(report,indent=2)+'\n')
print(report)
