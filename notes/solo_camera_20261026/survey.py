"""Cold-boot camera survey, recording private director state and floor crossings."""
import sys,time,json,struct
from pathlib import Path
sys.path.insert(0,str(Path('notes/attack_camera_20261026').resolve()))
import camera_probe as t
HERE=Path(__file__).resolve().parent;t.s.HERE=HERE;t.r.HERE=HERE;r=t.r
label=sys.argv[1];stage=int(sys.argv[2]);t.s.match(18,8,stage)
from bag2font import children
body=children(children(Path('BAG2_build/candidate/files/BUST2.BIN').read_bytes())[41 if stage==13 else 49])[0][12:]
code_entry=0x801df800 if stage==13 else 0x801db804
expected_code=body[code_entry-0x801db1b8:code_entry-0x801db1b8+140]
if len(sys.argv)>4:
    # Temporary live experiment only; final code must be rebuilt/cold-booted.
    height=int(sys.argv[4]);r.call('pause')
    for address,word in [(0x801db89c,0x28630000|height),(0x801db8a4,0x24030000|height)]:
        r.call('write_memory',address=hex(address),data=struct.pack('<I',word).hex())
    r.call('continue')
forced=int(sys.argv[3]) if len(sys.argv)>3 else None
delta=0xae0 if stage==14 else 0
setter=0x801dcd34+delta
if forced is not None:
    r.call('breakpoint',action='add',type='execute',address=hex(setter))
r.call('set_speed',speed=4);rows=[];shots=set();end=time.monotonic()+100
while time.monotonic()<end:
    if forced is not None and r.call('get_status')['state']=='paused':
        regs=r.call('read_registers')
        if int(regs['pc'],16)==setter:
            obj=r.read(0x8008a2c8);table=r.read(obj+0xa4);path=r.read(table+(forced+1)*4)
            r.call('write_register',name='a0',value=hex(path));r.call('step_into')
        r.call('continue')
    sample=r.sample();c=t.camera();b=r.raw(0x801de000+delta,0x140)
    def at(a):return struct.unpack_from('<i',b,a-0x801de000)[0]
    c.update(beat=sample['beat'],clock=sample['clock'],section=r.read(0x8005fb4a,1),
        director=at(0x801de0fc),path=hex(at(0x801de084)&0xffffffff),
        offset=[at(a) for a in (0x801de054,0x801de058,0x801de05c)],
        flags=at(0x801de060),private_eye=[at(a) for a in (0x801de10c,0x801de110,0x801de114)])
    rows.append(c)
    if label.startswith('final') and c['section'] in (1,2):
        assert r.raw(code_entry,140)==expected_code,'Camera helper changed in RAM'
        c['code_intact']=True
        assert c['eye'][1]>=128,c
    if label=='height_probe' and c['section'] in (1,2) and c['private_eye'][1]<-300:
        r.call('pause');r.call('breakpoint',action='clear')
        for height in (128,500,800,1000,128):
            for address,word in [(0x801db89c,0x28630000|height),(0x801db8a4,0x24030000|height)]:
                r.call('write_memory',address=hex(address),data=struct.pack('<I',word).hex())
            for _ in range(3):r.call('frame_step')
            r.shot('height_probe_'+str(height))
            print(height,t.camera(),'angles',struct.unpack('<3h',r.raw(0x8005e530,6)),'roll',r.read(0x8005e560),flush=True)
        r.call('continue');break
    low=c['eye'][1]<0 or ('after' in label and c['private_eye'][1]<0)
    if low and c['section'] in (1,2) and c['section'] not in shots:
        r.call('pause');r.shot(f'{label}_{stage}_floor_{c["section"]}');r.call('continue');shots.add(c['section']);print(c,flush=True)
    if sample['winner'] or sample['state']!=15:break
    time.sleep(.025)
r.call('set_speed',speed=1)
r.call('breakpoint',action='clear')
(HERE/f'{label}_{stage}.json').write_text(json.dumps(rows,indent=2)+'\n')
print('samples',len(rows),'minY',min(x['eye'][1] for x in rows),'sections',sorted(set(x['section'] for x in rows)),flush=True)
