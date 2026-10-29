import runpy,sys,json
sys.argv=['launch_validation.py','0','13']
runpy.run_path('notes/frida_port_research/launch_validation.py',run_name='__main__')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 c.call('breakpoint',dict(action='clear'))
 c.call('breakpoint',dict(action='add',type='execute',address='0x8009a38c'))
sys.argv=['input_validation.py','64','frida_intro_scored_20261022']
runpy.run_path('notes/frida_port_research/input_validation.py',run_name='__main__')
