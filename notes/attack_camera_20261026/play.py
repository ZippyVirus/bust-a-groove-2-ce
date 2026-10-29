"""Real command-prefix/R1 attack tests, with camera and dancer evidence."""
import camera_probe as t
import sys,time,json,struct
from pathlib import Path
sys.path.insert(0,'tools')
import relayout
r=t.r
stage=int(sys.argv[2]);label=sys.argv[1]
t.s.match(int(sys.argv[3]) if len(sys.argv)>3 else 0,9 if stage==14 else 8,stage)
exe=Path('BAG2_build/candidate/files/SLUS_011.59').read_bytes()
def raw(a,n):return bytes.fromhex(r.call('read_memory',address=hex(relayout.linked(a,exe)) if a<0x8005e2e0 else hex(a),size=n)['data'])
def val(a,n=4):
    return int.from_bytes(r.raw(a,n) if a>=0x8005e2e0 else raw(a,n),'little')
def ptr(a,n=4):return int.from_bytes(bytes.fromhex(r.call('read_memory',address=hex(a),size=n)['data']),'little')
buttons={16:'Triangle',32:'Circle',64:'Cross',128:'Square',4096:'Up',8192:'Right',16384:'Down',32768:'Left',8:'R1'}
def frames(n):
    for _ in range(n):r.call('frame_step')
def press(mask,n=2):
    bs=[b for k,b in buttons.items() if mask&k]
    for b in bs:r.call('press_button',button=b)
    frames(n)
    for b in bs:r.call('release_button',button=b)
    frames(2)
def command():
    cid=val(0x8005fc1a,2);cfg=val(0x8005e6a6,1)
    table=val((0x8004edcc if cid<50 else 0x8004f00c)+cfg*8)
    p=ptr(table+(cid if cid<50 else cid-50)*4);out=[]
    for i in range(16):
        m=ptr(p+i*2,2)
        if not m:return out[::-1]
        out.append(m)
    raise RuntimeError('bad command')
r.call('pause');r.call('breakpoint',action='clear')
r.call('breakpoint',action='add',type='execute',address='0x8009A38C')
r.call('breakpoint',action='add',type='execute',address='0x8009B2B4')
r.call('set_speed',speed=4);r.call('continue')
rows=[];owners=set();shots=set();last=-1;forced=False;end=time.monotonic()+100
while time.monotonic()<end:
    if r.call('get_status')['state']!='paused':time.sleep(.01);continue
    regs=r.call('read_registers')
    if int(regs['pc'],16)==0x8009b2b4:
        # Controlled CPU decision, then the unmodified engine launches the attack.
        # Never write camera ownership, timers, pose or actor anchors.
        if int(regs['s4'],16)==relayout.linked(0x8005e30c,exe) and not forced and 1 in owners and not t.camera()['owner'] and val(0x8005fb4a,1)==3 and val(0x8005fb48,2)>4 and val(0x8005fc6a,2)==0 and val(0x8005fc6c,2)==0:
            for a,data in [(0x8005e320,'6e00'),(0x8005e314,'0000'),(0x8005e318,'00000000'),(0x8005fc74,'02')]:
                r.call('write_memory',address=hex(a),data=data)
            forced=True;print('Controlled P2 command at beat',last,'actor',regs['s3'],'judge',regs['s4'],flush=True)
        r.call('step_into');r.call('continue');continue
    if int(regs['pc'],16)!=0x8009a38c:
        r.call('continue');continue
    r.call('breakpoint',action='remove',type='execute',address='0x8009B2B4')
    beat=int(regs['v0'],16)&65535
    r.call('step_into');frames(1)
    masks=command();bar=val(0x8005fb74,2);phase=(beat-bar)%4
    if phase==1:
        for m in masks[:-1]:press(m)
    if phase==0 and masks:
        attack=val(0x8005fb4a,1)==3 and val(0x8005fc33,1)>0 and val(0x8005fb48,2)>4
        press(8 if attack else masks[-1],7)
        if attack:print('R1',beat,flush=True)
    c=t.camera();c.update(beat=beat,actors=t.s.actors());rows.append(c)
    if c['owner'] and c['owner'] not in owners:
        owners.add(c['owner']);print(c,flush=True)
    if c['owner'] and 5<c['hold']<25 and c['owner'] not in shots:
        shots.add(c['owner']);r.shot(f'{label}_{stage}_owner{c["owner"]}')
    if beat>100 or (1 in owners and 2 in owners and not c['owner']):break
    if beat==last:raise RuntimeError('stuck beat')
    last=beat;r.call('breakpoint',action='add',type='execute',address='0x8009B2B4');r.call('continue')
r.call('breakpoint',action='clear');r.call('continue');r.call('set_speed',speed=1)
(t.HERE/f'{label}_{stage}_attacks.json').write_text(json.dumps(rows,indent=2)+'\n')
print('owners',sorted(owners),flush=True)

