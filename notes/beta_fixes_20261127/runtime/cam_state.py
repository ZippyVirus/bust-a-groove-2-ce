"""Print camera eye/target and both actors' positions (paused or running)."""
import os, sys, struct
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
import drv  # noqa: E402


def v3(a):
    return struct.unpack('<3i', drv.raw(a, 12))


print('eye', v3(0x8005E538), 'target', v3(0x8005E4A8))
for i in range(4):
    p = struct.unpack('<I', drv.raw(0x80060E30 + 4 * i, 4))[0]
    if not 0x80000000 <= p < 0x80200000:
        print('actor', i, hex(p)); continue
    def f(o, n=12):
        return struct.unpack('<3i', bytes.fromhex(drv.call('read_memory', address=hex(p + o), size=12)['data']))
    hdr = bytes.fromhex(drv.call('read_memory', address=hex(p), size=8)['data'])
    sc = struct.unpack('<3h', bytes.fromhex(drv.call('read_memory', address=hex(p + 0x14E4), size=6)['data']))
    print('actor', i, hex(p), 'hdr', hdr.hex(), 'cur', f(0x14B8), 'anchor', f(0x1524), 'spawn', f(0x810),
          'model', f(0x1534), 'scale', sc)
