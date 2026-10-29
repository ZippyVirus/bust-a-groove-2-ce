"""Read-only runtime observations and ordinary pad inputs; no save states."""
import hashlib,json,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from duckstation_http import NativeMCP
HERE=Path(__file__).parent
with NativeMCP() as client:
    def call(name,**args):
        r=client.call(name,args)
        if r.get('isError'): raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def num(a,n=4):
        return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
    def tap(button,wait=.4):
        call('press_button',button=button,slot=0,duration_frames=4)
        time.sleep(wait)
    step=sys.argv[1]; args=sys.argv[2:]
    out=dict(step=step,args=args)
    if step=='boot':
        if call('get_status')['state']!='shutdown': call('shutdown_system',save_resume_state=False)
        call('boot_game',path=str(ROOT/'BAG2_build/candidate/BAG2CE_USA.cue'),fast_boot=True)
        for i in range(45):
            if num(0x8005E7B4)==7: break
            tap('Start',.7)
        time.sleep(1); tap('Up'); tap('Cross',2)
    elif step=='tap':
        for i in range(int(args[1]) if len(args)>1 else 1):
            tap(args[0],float(args[2]) if len(args)>2 else .4)
    elif step=='shot':
        call('take_screenshot',path=str(HERE/(args[0]+'.png')))
    elif step=='transition':
        tap(args[0],.02)
        out['samples']=[]
        for i in range(16):
            out['samples'].append(dict(page=num(0x8009E58C,1),submenu=num(0x80191AB8,1),
                on=num(0x80191BE4),rising=num(0x80191BE8),brightness=num(0x80191BEC)))
            time.sleep(.04)
    out['ram']={k:hex(num(a,n)) for k,a,n in [
        ('state',0x8005E7B4,4),('submenu',0x80191AB8,1),('page',0x8009E58C,1),
        ('popup',0x8009E58D,1),('row',0x80191AD5,1),('transition',0x80191BE4,4),
        ('marker',0x8002ED48,1),('tweak',0x8004F687,1)]}
    out['card_sha256']=hashlib.sha256((ROOT/'BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest()
    log=HERE/'runtime.json'; data=json.loads(log.read_text()) if log.exists() else []
    data.append(out);log.write_text(json.dumps(data,indent=2)+'\n')
    print(json.dumps(out,ensure_ascii=True))
