"""Native DuckStation MCP checks with a fresh session if the connector expires."""
import json
import sys
import requests
sys.stdout.reconfigure(encoding='utf-8')

url = 'http://127.0.0.1:2346/mcp'
headers = {'Accept': 'application/json, text/event-stream'}
response = requests.post(url, headers=headers, json={
    'jsonrpc': '2.0', 'id': 1, 'method': 'initialize', 'params': {
        'protocolVersion': '2025-11-25', 'capabilities': {},
        'clientInfo': {'name': 'title-logo-check', 'version': '1'}}})
response.raise_for_status()
headers['MCP-Session-Id'] = response.headers['MCP-Session-Id']
requests.post(url, headers=headers, json={
    'jsonrpc': '2.0', 'method': 'notifications/initialized'})
for number, (name, arguments) in enumerate(json.loads(sys.argv[1]), 2):
    result = requests.post(url, headers=headers, json={
        'jsonrpc': '2.0', 'id': number, 'method': 'tools/call',
        'params': {'name': name, 'arguments': arguments}})
    print(name, result.status_code, result.text)
