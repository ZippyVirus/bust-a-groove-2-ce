import sys,json,struct
from pathlib import Path
sys.path.insert(0,'tools')
import ce_ghidra as g
import capstone
m=json.loads(g.MANIFEST.read_text());ed=g.read_edits()
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
def current(name):
    c=next(c for c in m['components'] if c['name']==name);b=bytearray(Path(c['baseline']).read_bytes())
    x=next((x for x in ed['components'] if x['name']==name),None)
    for q in (x or {}).get('changes',[]):b[q['offset']:q['offset']+len(bytes.fromhex(q['new']))]=bytes.fromhex(q['new'])
    return int(c['base'],16),b
if __name__=='__main__':
    base,b=current('Main Executable')
    for a,n in [(0x80033F70,30),(0x80034070,22),(0x80034280,25),(0x80034320,30),(0x8002D944,18),(0x8004A9F8,15)]:
        print(hex(a))
        for ins in md.disasm(b[a-base:a-base+n*4],a):print(hex(ins.address),ins.mnemonic,ins.op_str)
