"""Transport regression checks. No emulator changes or network access."""
import io
import json
import unittest
from unittest.mock import Mock

from duckstation_http import NativeMCP


class Response(io.BytesIO):
    def __init__(self, payload=b'', status=200, **headers):
        super().__init__(payload)
        self.status = status
        self.headers = headers


def reply(result, request_id=1, **headers):
    return Response(json.dumps({'jsonrpc': '2.0', 'id': request_id,
                               'result': result}).encode(), **headers)


class TransportTests(unittest.TestCase):
    def client(self, responses):
        client = NativeMCP()
        client.http = Mock()
        client.http.open.side_effect = responses
        return client

    def test_session_lifecycle_does_not_control_cpu(self):
        c = self.client([
            reply({'protocolVersion': '2025-11-25', 'serverInfo': {'name': 'test'}},
                  **{'MCP-Session-Id': 'test-session'}),
            Response(status=202), reply({'content': []}, request_id=2),
            Response(status=204)])
        with c:
            c.call('get_status')
        requests = [call.args[0] for call in c.http.open.call_args_list]
        payloads = [json.loads(r.data) for r in requests[:-1]]
        self.assertEqual([p['method'] for p in payloads],
                         ['initialize', 'notifications/initialized', 'tools/call'])
        self.assertEqual(payloads[2]['params'], {'name': 'get_status', 'arguments': {}})
        self.assertNotIn('id', payloads[1])
        self.assertEqual(requests[2].get_header('Mcp-session-id'), 'test-session')
        self.assertEqual(requests[-1].method, 'DELETE')
        self.assertIsNone(c.session)

    def test_sse_skips_notifications_and_matches_id(self):
        event = (b'data: {"jsonrpc":"2.0","method":"notifications/message"}\n\n'
                 b'data: {"jsonrpc":"2.0","id":1,"result":{"tools":[]}}\n\n')
        c = self.client([Response(event, **{'Content-Type': 'text/event-stream'})])
        self.assertEqual(c.request('tools/list'), {'tools': []})

    def test_rpc_errors_are_not_success(self):
        c = self.client([Response(b'{"jsonrpc":"2.0","id":1,"error":{"code":-32602,"message":"unknown tool"}}')])
        with self.assertRaisesRegex(RuntimeError, 'unknown tool'):
            c.call('missing')

    def test_mismatched_id_is_rejected(self):
        c = self.client([reply({}, request_id=99)])
        with self.assertRaisesRegex(RuntimeError, 'id does not match'):
            c.request('tools/list')

    def test_tool_errors_preserved(self):
        c = self.client([reply({'isError': True, 'content': [{'type': 'text', 'text': 'bad address'}]})])
        self.assertTrue(c.call('read_memory', {'address': 'bad', 'size': 1})['isError'])

    def test_pagination(self):
        c = self.client([reply({'tools': [{'name': 'a'}], 'nextCursor': 'next'}),
                         reply({'tools': [{'name': 'b'}]}, request_id=2)])
        self.assertEqual([t['name'] for t in c.list_tools()], ['a', 'b'])
        second = c.http.open.call_args_list[1].args[0]
        self.assertEqual(json.loads(second.data)['params'], {'cursor': 'next'})

    def test_client_name_is_explicit_and_does_not_claim_owner_by_default(self):
        c = self.client([
            reply({'protocolVersion': '2025-11-25', 'serverInfo': {'name': 'test'}},
                  **{'MCP-Session-Id': 'test-session'}),
            Response(status=202), Response(status=204)])
        c.client_name = 'Claude transport'
        with c:
            pass
        requests = [call.args[0] for call in c.http.open.call_args_list]
        self.assertEqual(len(requests), 3)
        self.assertEqual(json.loads(requests[0].data)['params']['clientInfo']['name'], 'Claude transport')

    def test_assignment_uses_only_selected_endpoint(self):
        c = NativeMCP('http://127.0.0.1:2351/mcp', owner='Claude', task='Heat port')
        c.http = Mock()
        c.http.open.side_effect = [
            reply({'protocolVersion': '2025-11-25', 'serverInfo': {'name': 'test'}},
                  **{'MCP-Session-Id': 'test-session'}),
            Response(status=202), reply({'content': []}, request_id=2), Response(status=204)]
        with c:
            pass
        requests = [call.args[0] for call in c.http.open.call_args_list]
        self.assertTrue(all(r.full_url == 'http://127.0.0.1:2351/mcp' for r in requests))
        self.assertEqual(json.loads(requests[2].data)['params'], {
            'name': 'mcp_identity', 'arguments': {'action': 'set', 'owner': 'Claude', 'task': 'Heat port'}})

    def test_assignment_failure_cleans_session_and_is_not_success(self):
        c = self.client([
            reply({'protocolVersion': '2025-11-25', 'serverInfo': {'name': 'test'}},
                  **{'MCP-Session-Id': 'test-session'}),
            Response(status=202), reply({'isError': True, 'content': []}, request_id=2),
            Response(status=204)])
        c.owner = 'Codex'
        with self.assertRaisesRegex(RuntimeError, 'identity assignment failed'):
            with c:
                self.fail('failed assignment must not enter the context')
        self.assertIsNone(c.session)
        self.assertEqual(c.http.open.call_args_list[-1].args[0].method, 'DELETE')


if __name__ == '__main__':
    unittest.main()
