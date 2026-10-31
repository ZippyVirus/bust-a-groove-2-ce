"""Confirm the final randomized Gas-O campaign reached actual gameplay."""
import json
from pathlib import Path
import struct
import sys
import time

ROOT=Path(__file__).resolve().parents[2]
OUT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(ROOT/'notes/gaso_port/runtime'))
sys.path.insert(0,str(ROOT/'notes/four_beat_guidance_20261030/candidate'))
import drv as d
from mcp_client import NativeMCP
with NativeMCP('http://127.0.0.1:2346/mcp') as client:
    d._session[:]=[client]
    deadline=time.monotonic()+60
    while d.state()!=15 or d.read(0x8005E7B8)!=1 or not d.read(0x8005FC06,1):
        if time.monotonic()>deadline:raise RuntimeError('Campaign did not enter dancing')
        time.sleep(.1)
    pointers=struct.unpack('<4I',d.raw(0x80060E30,16))[::2]
    identities=[list(d.rt(p+4,3)) for p in pointers]
    assert identities[0][0]==22,identities
    queued=list(d.raw(0x8005FB90,8))
    assert identities[1][0]==queued[4],(identities,queued)
    d.shot('gaso_campaign_loaded',OUT)
    result=dict(game_type=d.read(0x8005E6A4,2),debug_request=d.read(0x8002ED48,1),
                phase=d.read(0x8005E7B8),stage=d.read(0x8005FB56,2),
                queued=queued,actors=identities,status=d.call('get_status',detail='full'))
    assert result['game_type']==1 and result['debug_request']==0
    (OUT/'gaso_campaign_loaded.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result),flush=True)
