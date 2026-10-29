from pathlib import Path
__file__=str(Path('notes/port_regressions_20261024/runtime.py').resolve())
exec(open(__file__).read().split('command=sys.argv[1]')[0])
HERE=ROOT/'notes/controller_remapping_20261028'
original_call=call
def call(tool,**args):
 if tool=='read_memory':
  a=int(args['address'],16)
  if 0x8005e2e0<=a<0x8008d2f8:args['address']=hex(a+0x14a0)
 return original_call(tool,**args)
boot();options();call('set_speed',speed=1)
for _ in range(3):tap('Down',.2)
tap('Cross',1);shot('tweaks');print('tweaks',read(0x8009e58c,1),flush=True)
for _ in range(2):tap('Down',.2)
tap('Cross',1);shot('remapping');print('remap',read(0x8009e58c,1),flush=True)
tap('Cross',1.5);shot('dropdown')
(HERE/'runtime.json').write_text(json.dumps(log,indent=2))
