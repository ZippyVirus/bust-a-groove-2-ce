import os, sys, struct, json
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2412/mcp'
sys.path.insert(0, r'C:\workspace\robo-giant-20261114\notes\gaso_port\runtime')
import drv
raw = drv.rt(0x80096760, 0x18 * 4)
for i in range(4):
    e = raw[i*0x18:(i+1)*0x18]
    u, v = e[0xE], e[0xF]; w, h, clut, tpage = struct.unpack_from('<hhHH', e, 0x10)
    print(i, u, v, w, h, hex(clut), hex(tpage))
e = raw[2*0x18:3*0x18]; u, v = e[0xE], e[0xF]; clut, tpage = struct.unpack_from('<HH', e, 0x14)
bx = (tpage & 0xF) * 64; by = ((tpage >> 4) & 1) * 256; mode = (tpage >> 7) & 3
print('base', bx, by, 'mode', mode)
r = drv.call('read_vram_region', x=bx + (u + 0) // 4, y=by + v + 112, width=42, height=50)
print(list(r.keys()) if isinstance(r, dict) else type(r))
json.dump(r, open('vram_label_11.json', 'w'))
