"""Native rendering ABI/packet checks on a paused cold-boot 1P roster."""
import json
from pathlib import Path
import struct
import sys
import time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from native_retry import RetryingNativeMCP as NativeMCP
label=sys.argv[1]
functions=[('Heading_Draw',0x800948b8,3),('Profile_Draw',0x80093fb0,0),
           ('NameLabel_Draw',0x800932b0,6),('PolyFT4_DrawRect',0x80095830,15),
           ('Tile_Draw',0x800959b8,9),('IconGrid_DrawCursor',0x80092a94,4),
           ('CommandModeLabel_Draw',0x80094bec,5)]
mode=sys.argv[2] if len(sys.argv)>2 else 'normal'
if mode=='line':functions=[('LineG2_Draw',0x80095e24,12)]
if mode=='tile_semi':functions=[('Tile_Draw',0x800959b8,9)]
if mode in ('profile_y79','profile_y75'):functions=[('Profile_Draw',0x80093fb0,0)]
evidence={'label':label,'ram_or_code_injected':False,'samples':[]}
with NativeMCP() as c:
    def call(n,**a):
        r=c.call(n,a)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def read(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
    def u32(a):return int.from_bytes(read(a,4),'little')
    def wait():
        for _ in range(100):
            p=call('wait_for_pause')
            if p['status']=='paused':return p
            time.sleep(.03)
        call('pause');raise RuntimeError('Rendering breakpoint/return not reached')
    def s16(v):return (v+32768)%65536-32768
    def h(data,offset):return struct.unpack_from('<h',data,offset)[0]
    try:
        if u32(0x8005e7b4)!=13:raise RuntimeError('Need paused 1P select after a cold boot')
        evidence['build']=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text())
        for name,address,count in functions:
            call('breakpoint',action='add',type='execute',address=hex(address))
            call('continue')
            if name=='CommandModeLabel_Draw':call('press_button',button='Cross',duration_frames=6)
            if mode=='tile_semi':call('press_button',button='Triangle',duration_frames=6)
            p=wait();regs=call('read_registers',group='gpr')
            if int(regs['pc'],16)!=address:raise RuntimeError('Unexpected pause PC')
            if mode=='tile_semi':
                # Input can arrive after this frame's update: skip opaque
                # background calls until the Triangle-triggered fade executes.
                skipped=0
                while u32(int(regs['sp'],16)+28)==0:
                    if skipped>=20:raise RuntimeError('Fade tile was not reached')
                    call('breakpoint',action='remove',type='execute',address=hex(address))
                    call('step_out');wait();call('step_into');call('step_into')
                    call('breakpoint',action='add',type='execute',address=hex(address))
                    call('continue');wait();regs=call('read_registers',group='gpr');skipped+=1
                evidence['opaque_tiles_skipped']=skipped
            args=[int(regs['a'+str(i)],16) for i in range(min(4,count))]
            if count>4:args.extend(struct.unpack('<'+'I'*(count-4),read(int(regs['sp'],16)+16,(count-4)*4)))
            start=u32(0x80052e10)
            sample=dict(name=name,args=args,entry=regs,frame=u32(0x80096f80),start=hex(start))
            if name=='IconGrid_DrawCursor':
                sample['sine']=h(read(0x8004f800+((sample['frame']&63)*64)*2,2),0)
            if name=='Heading_Draw':sample['origin_x']=h(read(0x80097000,2),0)
            call('breakpoint',action='remove',type='execute',address=hex(address))
            call('step_out');wait();call('step_into');call('step_into')
            result=call('read_registers',group='gpr');end=u32(0x80052e10)
            sample['returned']=result;sample['allocated']=end-start
            if int(result['pc'],16)!=int(regs['ra'],16) or int(result['v0'],16)!=1:
                raise RuntimeError('Rendering return ABI mismatch: '+name)
            for r in ['sp','gp','fp',*['s'+str(i) for i in range(8)]]:
                if regs[r]!=result[r]:raise RuntimeError('Rendering preserved-register mismatch: '+name+' '+r)
            if not 0<=end-start<65536:raise RuntimeError('Bad GPU allocation size')
            data=read(start,end-start);sample['packets']=data.hex()
            if name=='Heading_Draw':
                assert end-start==28
                assert h(data,16)==s16(args[0]-103+sample['origin_x']) and h(data,18)==s16(args[1]+12)
                assert (h(data,24),h(data,26))==(208,20)
            elif name=='Profile_Draw' and mode in ('profile_y79','profile_y75'):
                assert h(data,len(data)-10)==(79 if mode=='profile_y79' else 75)
            elif name=='PolyFT4_DrawRect':
                assert end-start==40
                assert list(data[4:7])==[a&255 for a in args[:3]]
                assert [(h(data,x),h(data,x+2)) for x in (8,16,24,32)]==[
                    (s16(args[3]),s16(args[4])),(s16(args[5]),s16(args[4])),
                    (s16(args[3]),s16(args[6])),(s16(args[5]),s16(args[6]))]
                assert data[7]==(0x2c|(2 if args[13] else 0))
                assert struct.unpack_from('<H',data,14)[0]==args[9]&65535
                assert struct.unpack_from('<H',data,22)[0]==(args[12]|((args[13]-1)*32 if args[13] else 0))&65535
                u,v,tw,th=args[7]&255,args[8]&255,args[10]&255,args[11]&255
                assert [list(data[o:o+2]) for o in (12,20,28,36)]==[
                    [u,v],[(u+tw)&255,v],[u,(v+th)&255],[(u+tw)&255,(v+th)&255]]
            elif name=='Tile_Draw':
                if mode=='tile_semi':assert args[7]!=0
                assert end-start==(24 if args[7] else 16)
                assert list(data[4:7])==[a&255 for a in args[:3]]
                assert [h(data,x) for x in (8,10,12,14)]==[s16(a) for a in args[3:7]]
                assert data[7]==(0x60|(2 if args[7] else 0))
                if args[7]:assert struct.unpack_from('<I',data,20)[0]==(((args[7]-1)*32)|0xe1000600)
            elif name=='LineG2_Draw':
                assert end-start==(28 if args[10] else 20)
                assert list(data[4:7])==[a&255 for a in args[:3]]
                assert list(data[12:15])==[a&255 for a in args[3:6]]
                assert [h(data,x) for x in (8,10,16,18)]==[s16(a) for a in args[6:10]]
                assert data[7]==(0x50|(2 if args[10] else 0))
            elif name=='IconGrid_DrawCursor':
                assert end-start==28*(1+bool(args[2])+bool(args[3]))
                assert (h(data,16),h(data,18),h(data,24),h(data,26))==(s16(args[0]),s16(args[1]),40,24)
                w=sample['sine'];p1,p2=args[2:4]
                rgb=[(((w*23)>>11)-118)*p1+(((w*-5)>>10)+60)*p2,
                     (((w*3)>>11)+18)*p1+((-w>>8)+48)*p2,
                     (((w*24)>>13)+36)*p1+(((w*-7)>>9)-88)*p2]
                assert list(data[12:15])==[v&255 for v in rgb]
            elif name=='NameLabel_Draw':assert end-start==(28 if args[4]==4096 else 40)
            elif name=='CommandModeLabel_Draw':assert end-start==(28 if args[3:5]==[128,128] else 40)
            evidence['samples'].append(sample)
        evidence['pass']=True
        call('take_screenshot',path=str(ROOT/f'notes/c_source/{label}.png'))
        print('PASS:',[(s['name'],s['allocated']) for s in evidence['samples']])
    finally:
        for _,a,_ in functions:
            try:call('breakpoint',action='remove',type='execute',address=hex(a))
            except Exception:pass
        (ROOT/f'notes/c_source/{label}.json').write_text(json.dumps(evidence,indent=2)+'\n')
