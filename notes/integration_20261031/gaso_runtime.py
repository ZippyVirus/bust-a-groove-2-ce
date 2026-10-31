"""Built Gas-O jar, stage preview, both anchors, and match completion on 2346."""
import json
from pathlib import Path
import runpy
import struct
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent/'gaso'
OUT.mkdir(exist_ok=True)
sys.path.insert(0, str(ROOT/'tools'))
sys.path.insert(0, str(ROOT/'notes/gaso_port/runtime'))
sys.path.insert(0, str(ROOT/'notes/four_beat_guidance_20261030/candidate'))
import drv as d
from mcp_client import NativeMCP

anchors = []
def sample():
    if d.state() != 15: return
    actors = struct.unpack('<4I', d.raw(0x80060E30, 16))[::2]
    row = dict(beat=d.read(0x8005FBDA, 2, True), actors=[])
    for actor in actors:
        if not 0x80000000 <= actor < 0x80200000: return
        data = d.rt(actor, 0x1560)
        row['actors'].append(dict(identity=data[4:7].hex(),
            anchor=struct.unpack_from('<3i',data,0x14B8),
            spawn=struct.unpack_from('<3i',data,0x1524),
            clip=struct.unpack_from('<i',data,0x154C)[0],
            frame=struct.unpack_from('<i',data,0x1554)[0]))
    anchors.append(row)

with NativeMCP('http://127.0.0.1:2346/mcp') as client:
    d._session[:] = [client]
    d.HERE = OUT
    original_call = d.call
    original_tap = d.tap
    steps = [0]
    def observed_call(tool, **args):
        result = original_call(tool, **args)
        if tool == 'frame_step':
            steps[0] += 1
            if steps[0] % 5 == 0: sample()
        return result
    def observed_tap(button, *args, **kwargs):
        if button == 'Cross' and d.state() == 13 and d.read(0x80096CBC) == 3 and d.read(0x80096F56, 1) == 15:
            d.shot('stage_preview', OUT)
        return original_tap(button, *args, **kwargs)
    d.call = observed_call
    d.tap = observed_tap
    for attempt in range(3):
        name = f'combined_choke_{attempt}'
        print('Cold-boot jar attempt',attempt,'P1 CPU 80, P2 native game level',flush=True)
        sys.argv = ['jar_check.py', name, '--frames', '460']
        try:
            runpy.run_path(str(ROOT/'notes/gaso_port/runtime/jar_check.py'), run_name='__main__')
        except RuntimeError as error:
            if 'match over' not in str(error): raise
            print('No jar landed before match completion:',str(error),flush=True)
            continue
        rows = json.loads((OUT/f'fixes/{name}.json').read_text())
        choking = [r for r in rows if r['clip'] == 70]
        if len(choking)>100 and rows[-1]['clip']!=70: break
        print('Attack did not provide a complete landed-pose sample',flush=True)
    else:
        raise RuntimeError('No complete landed jar in three fresh matches')
    d.call('breakpoint', action='clear')
    d.call('set_speed', speed=2)
    d.call('continue')
    tail = []
    phases = set()
    deadline = time.monotonic()+200
    while time.monotonic() < deadline:
        state = d.state()
        sample()
        tail.append(dict(state=state, phase=d.read(0x8005E7B8),
                         beat=d.read(0x8005FBDA,2,True),
                         scores=list(struct.unpack('<2I', d.raw(0x8005FBE8,8))),
                         time=time.monotonic()))
        phase = tail[-1]['phase']
        if phase not in phases:
            phases.add(phase)
            d.shot(f'phase_{phase}', OUT)
        if state not in (15,19): break
        time.sleep(.15)
    assert tail[-1]['state'] not in (15,19), 'Match did not return automatically'
    d.shot('after_result', OUT)
    d.call('set_speed', speed=1)
    (OUT/'anchors.json').write_text(json.dumps(anchors,indent=2)+'\n')
    (OUT/'result_tail.json').write_text(json.dumps(tail,indent=2)+'\n')
    report = dict(choking_samples=len(choking), first_choke=choking[0]['i'],
                  last_choke=choking[-1]['i'], recovered_clip=rows[-1]['clip'],
                  anchor_samples=len(anchors), final_state=tail[-1]['state'],
                  raw_evidence=f'fixes/{name}.json',
                  tested='P1 Gas-O DEBUG CPU 80, P2 Comet native CPU level, default costume, Gas-O stage',
                  status=d.call('get_status', detail='full'))
    (OUT/'summary.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report),flush=True)
