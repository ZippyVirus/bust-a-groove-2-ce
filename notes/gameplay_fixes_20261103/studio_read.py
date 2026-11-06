"""Read current Studio under multi_llm.py's ghidra lock. No byte/analysis edits."""
import json, sys, urllib.parse, urllib.request
from pathlib import Path

OUT=Path(__file__).resolve().parent/'studio_reads'
OUT.mkdir(exist_ok=True)
HTTP=urllib.request.build_opener(urllib.request.ProxyHandler({}))
URL='http://127.0.0.1:8080/'
def request(endpoint,post=False,**params):
    data=urllib.parse.urlencode(params).encode()
    req=urllib.request.Request(URL+endpoint+('' if post else '?'+data.decode()),data=data if post else None)
    with HTTP.open(req,timeout=60) as r: result=json.load(r)
    if result.get('error'):raise RuntimeError(result)
    return result.get('data',result)

assert request('project_job').get('state') in (None,'idle','complete','failed','error','cancelled')
groups={
 'scaled_quad':('/CE Workspace/Main Executable',['8002D68C']),
 'gpu_display':('/CE Workspace/Main Executable',['800487B8']),
 'actor_bind':('/CE Workspace/Main Executable',['80029088','8002B40C','80014068','80013FC4']),
 'xa_start':('/CE Workspace/Main Executable',['80035760','80038E80']),
 'actor_draw':('/CE Workspace/Main Executable',['8002F4A0','80029D4C']),
 'root_clamp':('/CE Workspace/Main Executable',['8002A858','8002ABA8']),
 'kitty_target':('/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 1 - P1',['801CEA18']),
 'kitty_p2_hold':('/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 1 - P2',['801D4E84']),
 'kitty_altp1_hold':('/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 2 - P1',['801CE068']),
 'kitty_altp2_hold':('/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 2 - P2',['801D4E84']),
 'anim_status':('/CE Workspace/Main Executable',['8002A938']),
 'main':('/CE Workspace/Main Executable',['80011758','80011C3C','800229FC','80011F00','800118F4','80011A04']),
 'frame':('/CE Workspace/Main Executable',['8001361C','8002F1EC']),
 'scene':('/CE Workspace/Main Executable',['80033324','80034FC8']),
 'actor_clip':('/CE Workspace/Main Executable',['80027A80','80027B10']),
 'ending':('/CE Workspace/Stage Play',['80092450','800927F8','80091E24','80091F50','80093510']),
 'ending_wait':('/CE Workspace/Stage Play',['80091980','800925F0','80095258','80094FC0']),
 'kitty':('/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 1 - P1',['801CFAF0','801CDAD8','801CDDA8','801CEE68','801CD988']),
 'kitty_frame':('/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 1 - P1',['801CFDA4','801CF3E4','801CE014','801CE068','801CE848']),
 'flow':('/CE Workspace/Game Flow',['80099280','8009A058','80093CA0']),
}
for key in sys.argv[1:] or ['main','flow']:
    path,addresses=groups[key]
    request('select_program',True,project='BAG2CE_Studio',path=path)
    info=request('program_info')
    assert info['project_path']==path,info
    (OUT/(key+'_info.json')).write_text(json.dumps(info,indent=2))
    for address in addresses:
        for endpoint in ('decompile_function','disassemble_function'):
            params=dict(address=address)
            if endpoint=='disassemble_function':params.update(offset=0,limit=2000)
            result=request(endpoint,**params)
            if endpoint=='disassemble_function':
                items=result['items'][:]
                while result.get('has_more'):
                    params['offset']+=len(result['items'])
                    result=request(endpoint,**params);items.extend(result['items'])
                result['items']=items;result['offset']=0
            (OUT/(key+'_'+address+'_'+endpoint+'.json')).write_text(json.dumps(result,indent=2))
        print('Read',path,address,flush=True)
