"""Validate current-candidate ending launches through native MCP only.

Requires slot 10 freshly captured at the current build's ending viewer, Heat.
Does not modify game RAM or the memory card.
"""
import json
from pathlib import Path
import struct
import time
from duckstation_http import NativeMCP

OUT = Path(__file__).resolve().parents[1] / 'notes/debug_menu_research'
VARIABLES = [0x801C9D88,0x801C9D90,0x801C9D94,0x801C9D98,
             0x801C9E6C,0x801C9E70,0x801C9E78,0x801C9E7C,0x801C9E80,0x801C9E74]
TABLES = [0x80099EAC,0x80099EF4,0x80099F3C,0x80099F84,0x80099FCC,
          0x8009A014,0x8009A05C,0x8009A0A4,0x8009A0EC,0x8009A134]

def main():
    results = []
    with NativeMCP() as client:
        def call(name, **args):
            result = client.call(name, args)
            if result.get('isError'):
                raise RuntimeError(result)
            return json.loads(next(c['text'] for c in result['content'] if c['type']=='text'))
        def word(address):
            return struct.unpack('<I', bytes.fromhex(call('read_memory', address=hex(address), size=4)['data']))[0]
        for character in range(18):
            call('load_state', slot=10)
            call('continue')
            steps=[]
            for _ in range(character):
                steps += [{'buttons':['Down'],'duration_frames':2},{'buttons':[],'duration_frames':3}]
            steps += [{'buttons':['Cross'],'duration_frames':2},{'buttons':[],'duration_frames':4}]
            call('input_sequence', sequence=steps)
            deadline=time.monotonic()+25
            while call('get_status')['state']!='paused':
                if time.monotonic()>deadline:
                    raise RuntimeError(f'Ending {character}: timeout')
                time.sleep(.15)
            actual=word(0x8005FB90)
            state=word(0x8005E7B4)
            scripts=[{'variable':hex(v),'actual':hex(word(v)),
                      'expected':hex(word(t+character*4))} for v,t in zip(VARIABLES,TABLES)]
            assert actual==character and state==27, (character,actual,state)
            assert all(s['actual']==s['expected'] for s in scripts), scripts
            row={'character_id':character,'state':state,'script_pointers':scripts,'passed':True}
            results.append(row)
            (OUT/'ending_viewer_launch_validation.json').write_text(json.dumps(results,indent=2)+'\n')
            print(f'Ending ID {character}: initialized state 27, all ten script pointers match',flush=True)

if __name__=='__main__':
    main()
