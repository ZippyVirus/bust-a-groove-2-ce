"""bag2events.py: read the per-clip event record that follows the animation streams.

From the game code (USA):
  0x80012490  event pointer per clip = clip + off + u32(clip + off)   (off = clip's first word)
  0x8002ACB8  event loop: record +2 = u16 N, then N u16, then 6-byte events {u16 type, u16 frame, u16 value}
              type 0 ends the list. Type 1 = send 'value' to the character's event handler
              (0x80030600 -> per-character table at 0x800565DC). Types 2, 3, 0x10 handled in main (not decoded).
"""
import struct

def clip_events(clip):
    if len(clip) < 8: return None
    off = struct.unpack_from('<I', clip, 0)[0]
    if off == 0: return None
    if off + 4 > len(clip): return None
    r = off + struct.unpack_from('<I', clip, off)[0]
    if r + 4 > len(clip): return None
    n = struct.unpack_from("<H", clip, r + 2)[0]
    marks = list(struct.unpack_from('<%dH' % n, clip, r + 4))
    p = r + 4 + 2 * n; ev = []
    while p + 2 <= len(clip):
        t = struct.unpack_from('<H', clip, p)[0]
        if t == 0: break
        f, v = struct.unpack_from('<HH', clip, p + 2); ev.append((t, f, v)); p += 6
    return {'marks': marks, 'events': ev}
