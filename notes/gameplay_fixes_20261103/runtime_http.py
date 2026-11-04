"""Task-local keep-alive transport for long native2346 QA runs.
The shared HTTP tool and other clients' independent edits remain untouched.
"""
import http.client,sys,urllib.parse
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'tools'))
import duckstation_http as base

class Opener:
 def __init__(self):self.connection=None;self.ports=set()
 def open(self,request,timeout=120):
  url=urllib.parse.urlsplit(request.full_url)
  assert url.scheme=='http' and url.hostname=='127.0.0.1' and url.port==2346
  if self.connection is None:self.connection=http.client.HTTPConnection(url.hostname,url.port,timeout=timeout)
  headers=dict(request.header_items());headers['Connection']='keep-alive'
  self.connection.request(request.get_method(),url.path or '/',body=request.data,headers=headers)
  response=self.connection.getresponse()
  if self.connection.sock:self.ports.add(self.connection.sock.getsockname()[1])
  return response
 def close(self):
  if self.connection:self.connection.close();self.connection=None

class PersistentNativeMCP(base.NativeMCP):
 def __init__(self,*args,**kwargs):
  super().__init__(*args,**kwargs);self.http=Opener()
 def close(self):
  try:super().close()
  finally:self.http.close()

def install():base.NativeMCP=PersistentNativeMCP
