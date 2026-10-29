from runtime import *
call('boot_game',path=(sys.argv[1] if len(sys.argv)>1 else r'C:\Bust a Groove 2 CE\BAG2_build\candidate\BAG2CE_USA.cue'),fast_boot=True)
time.sleep(5)
for i in range(40):
 state=read(0x8005e7b4)
 print('state',state,flush=True)
 if state==13:break
 button='Cross' if state in (5,7) else 'Start'
 call('press_button',button=button)
 time.sleep(.15)
 call('release_button',button=button)
 time.sleep(.7)
else:raise RuntimeError('No roster')
call('take_screenshot',path=r'C:\Bust a Groove 2 CE\notes\select_icons\final_roster.png')
