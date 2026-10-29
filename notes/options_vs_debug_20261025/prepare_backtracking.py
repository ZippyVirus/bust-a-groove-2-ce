from pathlib import Path
folder=Path('notes/options_vs_debug_20261025')
s=(folder/'outline_menu_tests.py').read_text().split('boot();options();shot')[0]
s+=r'''
assert read(0x8009e58c,1)==3
tap('Cross',1);wait(0x8005e7b4,13);time.sleep(2)
pick(0,0);tap('Cross');tap('Cross')
assert read(0x80096f1a,1)==3
pick(1,0);tap('Triangle')
assert read(0x80096f1a,1)==1
pick(0,2);assert read(0x80096f16,1)==2
shot('latest_p2_back_to_p1')
tap('Cross');tap('Cross');pick(1,0);tap('Cross');tap('Cross')
wait(0x80096cbc,3);tap('Triangle');wait(0x80096cbc,1);time.sleep(.5)
assert read(0x80096f1a,1)==1
pick(0,5);assert read(0x80096f16,1)==5
shot('latest_stage_back_to_p1')
call('set_speed',speed=1)
status=call('get_status',detail='full');card=call('get_memory_card_info',slot=0);cheats=call('get_cheat_status')
(HERE/'latest_backtracking_results.json').write_text(json.dumps(dict(status=status,card=card,cheats=cheats,p1=read(0x80096f16,1),p2=read(0x80096f36,1)),indent=2)+'\n')
(HERE/'latest_backtracking_tools.json').write_text(json.dumps(log,indent=2)+'\n')
print('Both Triangle paths restored P1 movement; latest candidate left on Debug character select',flush=True)
'''
(folder/'latest_backtracking_tests.py').write_text(s)
