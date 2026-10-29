import sys,runpy
sys.path.insert(0,'tools')
import duckstation_http
Base=duckstation_http.NativeMCP
class ResilientMCP(Base):
 def request(self,method,params=None,notification=False):
  try:return super().request(method,params,notification)
  except RuntimeError as e:
   if 'missing or invalid MCP-Session-Id' not in str(e):raise
   self.session=None
   self.__enter__()
   return super().request(method,params,notification)
duckstation_http.NativeMCP=ResilientMCP
sys.argv=['launch_vs.py','0','13']
runpy.run_path('notes/debug_single_stage/launch_vs.py',run_name='__main__')
sys.argv=['input_validation.py','264','debug_single_stage_win']
runpy.run_path('notes/frida_port_research/input_validation.py',run_name='__main__')
