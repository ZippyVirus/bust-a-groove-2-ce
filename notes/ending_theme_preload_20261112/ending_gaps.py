"""Silence per music-list request from a trace json (ending_trace.py): frames (1/60 s) from the first disc read or
Xa_StopNow of the request until the next clip's stream moved (80092B70). python ending_gaps.py trace.json"""
import json, sys
L = [e for e in json.load(open(sys.argv[1])) if e['state'] == 27]
groups, cur = [], None
for e in L:
    if e['name'] == 'Xa_Play':
        continue
    if cur is None or (e['name'] in ('Cd_ReadFile', 'EndingBank_Load', 'Xa_StopNow') and cur.get('moved')):
        cur = dict(timer=e['timer'], start=e['frame'], reads=0, banks=0, moved=None)
        groups.append(cur)
    if e['name'] == 'Cd_ReadFile': cur['reads'] += 1
    if e['name'] == 'EndingBank_Load': cur['banks'] += 1
    if e['name'] == 'XaStreamMoved': cur['moved'] = e['frame']
tot = 0
print('timer  reads(BUST2 rows)  silence frames  seconds')
for g in groups:
    if g['moved'] is None: continue
    d = g['moved'] - g['start']; tot += d
    print(f"{g['timer']:6} {g['reads']:3} (bank loads {g['banks']})  {d:4}  {d/60:5.2f}")
print('total', tot, 'frames =', round(tot / 60, 1), 's over', len(groups), 'requests')
