"""Task-owned transport. Only ever targets this task's private emulator (client.json)."""
import http.client,json,time
from pathlib import Path
from duckstation_http import NativeMCP as Base
CLIENT=json.loads((Path(__file__).resolve().parents[2]/'BAG2_build/tests/command-bar-fill-fix/client.json').read_text(encoding='utf-8-sig'))
PORT=CLIENT['port']
assert PORT not in (2346,2347,2348,2350)
class NativeMCP(Base):
    def __init__(self,url=None,timeout=20):
        assert url in (None,CLIENT['url']),url
        super().__init__(CLIENT['url'],timeout)
        self.connection=http.client.HTTPConnection('127.0.0.1',PORT,timeout=timeout)
    def request(self,method,params=None,notification=False):
        payload={'jsonrpc':'2.0','method':method}
        if not notification:
            self.sequence+=1;payload['id']=self.sequence
        if params is not None:payload['params']=params
        headers={'Content-Type':'application/json','Accept':'application/json, text/event-stream'}
        if self.session:
            headers['MCP-Session-Id']=self.session;headers['MCP-Protocol-Version']=self.version
        self.connection.request('POST','/mcp',json.dumps(payload).encode(),headers)
        response=self.connection.getresponse()
        if response.getheader('MCP-Session-Id'):self.session=response.getheader('MCP-Session-Id')
        content=response.read().decode('utf-8')
        if response.status not in (200,202,204):raise RuntimeError(f'MCP HTTP {response.status}: {content}')
        if response.status in (202,204):return None
        if 'text/event-stream' in (response.getheader('Content-Type') or ''):
            messages=[json.loads(l[5:].strip()) for l in content.splitlines() if l.startswith('data:')]
            message=next(m for m in messages if m.get('id')==payload.get('id'))
        else:message=json.loads(content)
        if 'error' in message:raise RuntimeError(f'MCP JSON-RPC error: {message["error"]}')
        return message['result']
    def call(self,name,arguments=None):
        result=super().call(name,arguments)
        if name=='frame_step' and not result.get('isError'):
            end=time.monotonic()+3
            while True:
                s=super().call('wait_for_pause')
                if json.loads(s['content'][0]['text'])['status']=='paused':break
                if time.monotonic()>end:raise RuntimeError('Frame step did not pause')
                time.sleep(.002)
        return result
    def close(self):
        if self.session:
            self.connection.request('DELETE','/mcp',headers={'MCP-Session-Id':self.session,'MCP-Protocol-Version':self.version})
            self.connection.getresponse().read();self.session=None
        self.connection.close()
