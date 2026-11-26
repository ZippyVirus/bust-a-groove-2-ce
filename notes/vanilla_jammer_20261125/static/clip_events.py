"""Dump the per-clip event records (exe 8002ACB8 loop: {u16 type, u16 frame, u16 value}) of the jammer-related
physical clips for Heat (0) and Kitty-N (7), both slots, from the retail model packages (exe table 0x80056850,
u16 [costume][side][char], P2 at +0x24; clip list = child 1).  Also prints clip frame counts (u16 at clip+2? no:
frames from the clip header as decoded by tools/bag2anim.decode_clip).
Physical clips: 74 = logical 0x6E jammer, 75 = 0xAA dodge, 76 = 0xAB, 77 = 0xAC counter, 78 = 0x7B,
85..93 = hit reactions 0xC8..0xCC (80052C5C/80052C64)."""
import sys, os, struct, hashlib, importlib.util
REPO = r'C:/workspace/vanilla-render-20261125'
def load(n, f):
    s = importlib.util.spec_from_file_location(n, os.path.join(REPO, 'tools', f)); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
inv = load('inv', 'bust2inv.py'); AN = load('bag2anim', 'bag2anim.py'); EV = load('bag2events', 'bag2events.py')
b = open(r'C:/Bust a Groove 2 CE/extracted/USA/BUST2.BIN', 'rb').read(); top = inv.table(b)
x = open(r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59', 'rb').read()[0x800:]
u16 = lambda a: struct.unpack_from('<H', x, a - 0x80010000)[0]
CLIPS = [0, 71, 74, 75, 76, 77, 78, 85, 86, 87, 88, 89, 90, 91, 92, 93]
TYPES = {1: 'actor event (80030600)', 2: 'sfx (8002D230)', 3: 'sfx side+0x11 (8002D050)', 0x10: 'ATTACK callback (800306B4)'}
for ch, nm in ((0, 'Heat'), (7, 'Kitty-N')):
    for side in (0, 1):
        e = u16(0x80056850 + side * 0x24 + ch * 2)
        o, s = top[e]; d = b[o:o + s]
        if inv.kind(d) == 'BPE_': d = inv.bpe.decompress(d)
        t = inv.table(d); c1 = d[t[1][0]:t[1][0] + t[1][1]]
        clips, _ = AN.clip_list(c1)
        print('%s P%d model entry %d sha256=%s child1 sha256=%s clips=%d' % (nm, side + 1, e, hashlib.sha256(b[o:o + s]).hexdigest(), hashlib.sha256(c1).hexdigest(), len(clips)))
        for ci in CLIPS:
            if ci >= len(clips): continue
            dc = AN.decode_clip(clips[ci]); ev = EV.clip_events(clips[ci])
            keys = dc['keys'] if dc else None; step = dc['step'] if dc else None
            evs = ', '.join('(%s f%d v%d=0x%X)' % (TYPES.get(t, 'type%d' % t), f, v, v) for t, f, v in (ev or {}).get('events', []))
            print('  clip %3d keys=%s step=%s events: %s' % (ci, keys, step, evs or '-'))
print()
print('frame counts = u16 at clip body +4 (exe 80012464 fills actor+0x828[clip])')
for ch, nm in ((0, 'Heat'), (7, 'Kitty-N')):
    e = u16(0x80056850 + ch * 2); o, s = top[e]; d = b[o:o + s]
    t = inv.table(d); c1 = d[t[1][0]:t[1][0] + t[1][1]]; clips, _ = AN.clip_list(c1)
    print(nm, {ci: struct.unpack_from('<H', clips[ci], 4)[0] for ci in (0, 71, 74, 75, 76, 77, 78, 89, 90, 91, 92, 93)})
print()
print('event record byte +5 (exe 8002AFC4: 0 = loop at clip end, else hold last frame)')
for ch, nm in ((0, 'Heat'), (7, 'Kitty-N')):
    e = u16(0x80056850 + ch * 2); o, s = top[e]; d = b[o:o + s]
    t = inv.table(d); c1 = d[t[1][0]:t[1][0] + t[1][1]]; clips, _ = AN.clip_list(c1)
    out = {}
    for ci in (0, 71, 74, 77, 89, 90, 91, 92, 93):
        c = clips[ci]; off = struct.unpack_from('<I', c, 0)[0]; r = off + struct.unpack_from('<I', c, off)[0]
        out[ci] = c[r + 5]
    print(nm, out)
