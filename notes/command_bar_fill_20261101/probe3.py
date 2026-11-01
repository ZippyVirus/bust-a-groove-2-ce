import json,struct,sys,time
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path[:0]=[str(HERE),'tools',str(HERE.parents[1]/'notes/four_beat_guidance_20261030')]
import mcp_client,runtime
def rd(h,x,y,w,he):
    r=h.call('read_vram_region',x=x,y=y,width=w,height=he,format='raw')
    if 'output_path' in r:return Path(r['output_path']).read_bytes(),r
    k=next(k for k,v in r.items() if isinstance(v,str) and len(v)>=w*he)
    return bytes.fromhex(r[k]),r
with mcp_client.NativeMCP() as c:
    h=runtime.Harness(c);h.call('pause')
    d,r=rd(h,992,64,16,7);print({k:(v if not isinstance(v,str) or len(v)<90 else len(v)) for k,v in r.items()},len(d))
    for y in range(7):
        row=struct.unpack_from('<16H',d,y*32)
        print(64+y,' '.join(f"{(v&31)*8:02x}{((v>>5)&31)*8:02x}{((v>>10)&31)*8:02x}{'s' if v>>15 else '-'}" for v in row))
    for name,u,v in (('cap',150,77),('mid',136,112),('right',168,112)):
        x=512+u//4;d,_=rd(h,x,256+v,9,17);W=len(d)//17;print(name,u,v,len(d))
        for y in range(17):
            row=d[y*W:y*W+W];nib=''.join(f'{b&15:x}{b>>4:x}' for b in row);print('  ',nib[u%4:u%4+28])
    h.call('continue')
