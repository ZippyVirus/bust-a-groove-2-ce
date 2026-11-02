"""Task-local persistent HTTP transport. Always targets the guidance client."""
import http.client,json,time
from duckstation_http import NativeMCP as Base
class NativeMCP(Base):
    def __init__(self,url='http://127.0.0.1:2351/mcp',timeout=20):
        assert url=='http://127.0.0.1:2351/mcp'
        super().__init__(url,timeout)
        self.connection=http.client.HTTPConnection('127.0.0.1',2351,timeout=timeout)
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
            messages=[json.loads(line[5:].strip()) for line in content.splitlines() if line.startswith('data:')]
            message=next(m for m in messages if m.get('id')==payload.get('id'))
        else:message=json.loads(content)
        if message.get('id')!=payload.get('id'):raise RuntimeError('MCP response ID mismatch')
        if 'error' in message:raise RuntimeError(f'MCP JSON-RPC error: {message["error"]}')
        return message['result']
    def call(self,name,arguments=None):
        result=super().call(name,arguments)
        if name=='frame_step' and not result.get('isError'):
            deadline=time.monotonic()+3
            while True:
                status=super().call('wait_for_pause')
                if status.get('isError'):raise RuntimeError(status)
                if json.loads(status['content'][0]['text'])['status']=='paused':break
                if time.monotonic()>deadline:raise RuntimeError('Frame step did not pause')
                time.sleep(.002)
        return result
    def close(self):
        if self.session:
            self.connection.request('DELETE','/mcp',headers={'MCP-Session-Id':self.session,'MCP-Protocol-Version':self.version})
            self.connection.getresponse().read();self.session=None
        self.connection.close()
