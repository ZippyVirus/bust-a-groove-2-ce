"""Reuse the native MCP HTTP connection for long frame-stepping surveys."""
import http.client,json
from urllib.parse import urlsplit
import duckstation_http

class PersistentMCP(duckstation_http.NativeMCP):
    def __init__(self,*args,**kwargs):
        super().__init__(*args,**kwargs)
        u=urlsplit(self.url)
        self.connection=http.client.HTTPConnection(u.hostname,u.port,timeout=self.timeout)
        self.endpoint=u.path

    def request(self,method,params=None,notification=False):
        payload=dict(jsonrpc='2.0',method=method)
        if not notification:
            self.sequence+=1;payload['id']=self.sequence
        if params is not None:payload['params']=params
        headers={'Content-Type':'application/json','Accept':'application/json, text/event-stream'}
        if self.session:headers.update({'MCP-Session-Id':self.session,'MCP-Protocol-Version':self.version})
        self.connection.request('POST',self.endpoint,json.dumps(payload),headers)
        response=self.connection.getresponse()
        session=response.getheader('MCP-Session-Id')
        if session:self.session=session
        body=response.read()
        if response.status not in (200,202,204):raise RuntimeError((response.status,body.decode()))
        if response.status in (202,204):return None
        if 'text/event-stream' in response.getheader('Content-Type',''):
            messages=[json.loads(line[5:].strip()) for line in body.decode().splitlines() if line.startswith('data:')]
            message=next(m for m in messages if m.get('id')==payload.get('id'))
        else:message=json.loads(body)
        if message.get('id')!=payload.get('id'):raise RuntimeError('Native MCP response ID mismatch')
        if 'error' in message:raise RuntimeError(message['error'])
        return message['result']

    def close(self):
        try:
            if self.session:
                self.connection.request('DELETE',self.endpoint,headers={'MCP-Session-Id':self.session,'MCP-Protocol-Version':self.version})
                self.connection.getresponse().read()
        finally:self.connection.close();self.session=None

duckstation_http.NativeMCP=PersistentMCP
