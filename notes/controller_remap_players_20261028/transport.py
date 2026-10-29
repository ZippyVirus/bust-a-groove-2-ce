"""Retry a native MCP request rejected before execution for a stale version."""
import re
from duckstation_http import NativeMCP as BaseMCP
class ReliableMCP(BaseMCP):
 def request(self,*args,**kwargs):
  try:return super().request(*args,**kwargs)
  except RuntimeError as error:
   match=re.search(r"Invalid MCP-Protocol-Version .*expected '([^']+)'",str(error))
   if not match:raise
   self.version=match.group(1)
   return super().request(*args,**kwargs)
