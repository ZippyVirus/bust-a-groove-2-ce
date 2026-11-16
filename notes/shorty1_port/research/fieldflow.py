import struct, sys, types
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0,str(ROOT/'tools'))
sys.modules['build_frida_model']=types.ModuleType('build_frida_model')
src=open(ROOT/'notes/kelly1_port/research/fieldflow.py').read()
src=src.split("if __name__ == '__main__':")[0]
g={'__file__':str(ROOT/'notes/kelly1_port/research/fieldflow.py'),'__name__':'ff'}
exec(src,g)
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
d=kids(open(ROOT/'extracted/BAG1_USA/STAGEE/ST_SYOW.DFS','rb').read())[0]
B=d[12:12+struct.unpack_from('<I',d,4)[0]]
g['body']=lambda: B
g['OLD'],g['CODE'],g['END']=0x801E17B0,0x801E17CC,0x801E4C90
sw=[struct.unpack_from('<I',B,4+4*k)[0] for k in range(6)]
g['ENTRIES']=[0x801E3A58,0x801E4C00]+sw
rows=g['analyse']()
from collections import Counter
for pc,op,imm,tag in rows:
    if not str(tag).startswith(('ctab',)) : print(f'{pc:08X} {op:5} {imm:#7x} {tag}')
print(Counter((t,imm) for _,_,imm,t in rows).most_common())
