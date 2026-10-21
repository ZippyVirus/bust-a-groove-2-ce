"""Cold-boot candidate, use Debug's Practice flow, select player and stage."""
import json
import sys
import time
from pathlib import Path
sys.path.insert(0, 'tools')
from duckstation_http import NativeMCP
from select_icons import ROWS

player = int(sys.argv[1]) if len(sys.argv)>1 else 18
stage = int(sys.argv[2]) if len(sys.argv)>2 else 13
with NativeMCP() as client:
    def call(n, **args):
        r = client.call(n,args)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def read(a,n=4):
        return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
    def tap(b,wait=.4):
        call('press_button',button=b)
        time.sleep(.045)
        call('release_button',button=b)
        time.sleep(wait)
    def wait_state(s, timeout=20):
        end=time.monotonic()+timeout
        while time.monotonic()<end:
            if read(0x8005E7B4)==s:return
            time.sleep(.1)
        raise RuntimeError(('state',s,read(0x8005E7B4)))
    if call('get_status')['state'] != 'shutdown':
        call('breakpoint', action='clear')
        call('shutdown_system', save_resume_state=False)
    call('boot_game',path=str(Path('BAG2_build/candidate/BAG2CE_USA.cue').resolve()),fast_boot=True)
    call('set_speed',speed=2)
    for b in ['Up','Down','Left','Right','Cross','Circle','Triangle','Start']:
        call('release_button',button=b)
    for _ in range(15):
        if read(0x8005E7B4)==7:break
        tap('Start',1)
    wait_state(7)
    time.sleep(2)
    call('set_speed',speed=1)
    tap('Up');tap('Cross',2)
    wait_state(21)
    for _ in range(4):tap('Down')
    tap('Cross');tap('Cross',4)
    wait_state(13)
    assert read(0x8005E6A4,2)==3
    positions={v-1:(r,c) for r,row in enumerate(ROWS[:-1]) for c,v in enumerate(row)}
    for _ in range(25):
        cur=read(0x80096F16,1)
        if cur==player:break
        r,c=positions[cur]; y,x=positions[player]
        tap('Down' if r<y else 'Up' if r>y else 'Right' if c<x else 'Left')
        print('cursor',read(0x80096F16,1),flush=True)
    assert read(0x80096F16,1)==player
    tap('Circle' if 'alternate' in sys.argv[3:] else 'Cross');tap('Cross',3)
    for _ in range(20):
        if read(0x80096F59,1)==stage:break
        tap('Left')
    assert read(0x80096F59,1)==stage
    if len(sys.argv)>3 and sys.argv[3]=='random':
        assert stage==13
        tap('Left')
        assert read(0x80096F56,1)==12
        seen=[]
        end=time.monotonic()+15
        while time.monotonic()<end:
            selected=read(0x80096F59,1)
            seen.append(selected)
            if selected==13:
                call('take_screenshot',path=str(Path('notes/frida_port_research/random_frida_preview.png').resolve()))
                break
            time.sleep(.025)
        Path('notes/frida_port_research/random_stage_samples.json').write_text(json.dumps(seen))
        assert 13 in seen, seen
        tap('Right')
        assert read(0x80096F56,1)==13 and read(0x80096F59,1)==13
    call('take_screenshot',path=str(Path(f'notes/frida_port_research/picker_{player}_{stage}.png').resolve()))
    call('breakpoint',action='add',type='execute',address='0x8009999c')
    tap('Cross',1)
    end=time.monotonic()+25
    while time.monotonic()<end:
        if call('get_status')['state']=='paused':break
        time.sleep(.1)
    print('match',read(0x8005E7B4),'characters',hex(read(0x8008A318,2)),flush=True)
    print(call('get_cpu_execution_state'),flush=True)
