"""Cold-boot title-idle demo and record an actual native four-beat cycle."""
import sys,time,json
from pathlib import Path
from PIL import Image
sys.path.insert(0,'tools')
from runtime import Harness,NativeMCP,OUT,IMAGE,IMPORT

with NativeMCP() as c:
    h=Harness(c)
    h.call('shutdown_system',save_resume_state=False)
    h.call('boot_game',path=str((IMAGE/'BAG2CE_USA.cue').resolve()),fast_boot=True)
    end=time.monotonic()+40
    while h.v(0x8005E7B4)!=6:
        if time.monotonic()>end:raise RuntimeError('Title timeout')
        h.call('press_button',button='Start',duration_frames=6);time.sleep(.3)
    h.call('set_speed',speed=2)
    end=time.monotonic()+80
    while not (h.v(0x8005E7B4)==11 and h.v(0x8005E6A4,2)==0 and
               h.raw(0x800946D8,8)==bytes.fromhex(IMPORT['regions']['800946D8'])[:8]):
        if time.monotonic()>end:raise RuntimeError('Native title-idle demo timeout')
        time.sleep(.1)
    h.call('pause');h.call('set_speed',speed=1)
    h.capture('demo',cycles=3)
    verified=h.verify('demo');assert verified['game_type']==0
    assert verified['state']['human']==[0,0],verified
    print('DEMO',verified,flush=True)
    frames=[];trace=[];folder=OUT/'cycle_frames';folder.mkdir(exist_ok=True)
    start=h.state()['bar']
    for i in range(240):
        h.frames(1);st=h.state();trace.append(st)
        path=folder/f'frame{i:03}.png';h.call('take_screenshot',path=str(path))
        with Image.open(path) as image:
            w,ht=image.size
            frames.append(image.crop((0,int(ht*.46),w,int(ht*.59))).convert('RGB'))
        if st['bar']>start:break
    frames[0].save(OUT/'four_beat_native_cycle.webp',save_all=True,append_images=frames[1:],duration=17,loop=0,lossless=True)
    (OUT/'cycle_trace.json').write_text(json.dumps(trace,indent=2)+'\n')
    h.call('continue');time.sleep(1)
    (OUT/'performance.json').write_text(json.dumps(h.call('get_status',detail='full'),indent=2)+'\n')
    print('RECORDED',len(frames),'native frames',flush=True)
