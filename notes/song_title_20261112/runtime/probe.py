"""Ad-hoc probes against the running emulator (port from DUCKSTATION_MCP_URL)."""
import json, sys, struct
from pathlib import Path
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT.parents[1]/'gaso_port'/'runtime'))
from drv import *          # noqa

def words(a, n):
    return [hex(w) for w in struct.unpack(f'<{n}I', rt(a, n*4))]

if __name__ == '__main__':
    what = sys.argv[1]
    if what == 'code':
        print('8001E240', words(0x8001E238, 6))
        print('80092FC0', words(0x80092FC0, 12))
        print('scratch hdr', words(0x800DDF98, 16))
        print('8009CCEC', words(0x8009CCEC, 4))
    elif what == 'callers':
        # jal sites in resident RAM for each target given on the command line.
        p = OUT/'ram.bin'
        call('read_memory', address='0x80000000', size=0x200000, path=str(p))
        ram = p.read_bytes()[0x10000:]
        for t in sys.argv[2:]:
            t = int(t, 16); jal = 0x0C000000 | (t & 0x0FFFFFFF) >> 2
            hits = [hex(0x80010000 + i) for i in range(0, len(ram), 4)
                    if struct.unpack_from('<I', ram, i)[0] == jal]
            print(hex(t), hits)
    elif what == 'load':
        # Stop in CE_SongTitle_Load right after Match_LoadSharedArchive returns.
        boot(speed=1)
        call('breakpoint', action='add', type='execute', address=sys.argv[2] if len(sys.argv)>2 else '0x8003227C')
        try:
            debug_stage(0, p1_cpu=80)
        except Exception as e:
            print('debug_stage stopped:', e)
        for _ in range(300):
            if call('get_status').get('state') == 'paused':
                break
            time.sleep(.2)
        print(call('get_status'))
        print(json.dumps(call('read_registers'))[:800])
        print('scratch hdr', words(0x800DDF98, 32))
        sp = int(call('read_registers')['sp'], 16); print('stack', words(sp, 24)); print('state at hit', hex(read(0x8005E7B4)))
        print('80092FC0 now', words(0x80092FC0, 8))
        print('8001E244 now', words(0x8001E244, 2))
        print('state', hex(read(0x8005E7B4)), 'gtype', read(0x8005E6A4, 2))
        call('breakpoint', action='clear'); call('continue')
