"""bag2anim.py: decode Bust a Groove 2 animation clips (the block stored next to each character model).

Layout and decoding taken from the game code (USA SLUS_011.59):
  clip list   0x800123E8  chain of { u32 size; size bytes }, ended by size 0
  clip init   0x800124E4  clip header, stream set-up
  decode      0x800126B8  per-frame delta decoding (reset 0x80012654)
  apply       0x800129DC  angles -> matrices (0x8001EEF8 = Rz*Ry*Rx, 4096 = 360 deg), node slot -> track list
Clip (offsets from the clip start, i.e. after the size word):
  +0  u32  offset of the stream area minus 4 (streams start at clip + this + 4)
  +4  u16  frame count
  +6  u8   frame step (playback divides the frame index by it; 1 or 2 seen)  [Likely]
  +7  u8   number of bone tracks N
  +8  u8[N] track numbers (track t is stored as decoder track t+1)
  streams: track 0 (root translation) x/y/z, then for each listed track x/y/z:
      u16 size (incl. this 4-byte header), s16 start value, then size-4 bytes of per-frame deltas
  root deltas : s8, or 0x80 + big-endian s16
  bone deltas : byte - 0x78 (-120..119), or 0xF? + 1 byte = 12-bit signed
  Only every step-th frame is stored (key = frame / step, as in the update code); the number of keys is
  ceil(frames/step) or one more, so each stream is simply read to its end.
  values accumulate per frame (16-bit wrap). Bone values are angles (4096 = 360 deg).
  Root values are halved when applied (signed 16-bit >> 1).
"""
import struct, sys


def clip_list(block):
    clips = []; p = 0
    while p + 4 <= len(block):
        size = struct.unpack_from('<I', block, p)[0]
        if size == 0: break
        clips.append(block[p + 4:p + 4 + size]); p += 4 + size
    return clips, p


def _s8(v): return v - 256 if v & 0x80 else v


def decode_stream(data, pos, end, root):
    """Return the per-key deltas of one stream, read up to its declared end (all ~217k streams of the
    72 character clip lists end exactly on a code boundary)."""
    out = []
    while pos < end:
        b = data[pos]; pos += 1
        if root:
            if b == 0x80:
                d = (data[pos] << 8) | data[pos + 1]; pos += 2
                d = d - 0x10000 if d & 0x8000 else d
            else:
                d = _s8(b)
        else:
            if b & 0xF0 == 0xF0:
                d = ((b << 8) | data[pos]) & 0xFFF; pos += 1
                d = d - 0x1000 if d & 0x800 else d
            else:
                d = _s8((b - 0x78) & 0xFF)
        out.append(d)
    return out, pos


def decode_clip(clip):
    """-> dict(frames, keys, step, tracks: {track_number(-1 = root): [[x,y,z] per key]}, check) or None
    for the 4-byte stub clips (offset word 0: the game treats them as length 0)."""
    if len(clip) < 8: return None
    off, nframes = struct.unpack_from('<IH', clip, 0)
    step, ntr = clip[6], clip[7]
    tracks_list = list(clip[8:8 + ntr])
    p = off + 4
    result = {}
    check = []
    for t in [-1] + tracks_list:
        chans = []
        for c in range(3):
            size, start = struct.unpack_from('<Hh', clip, p)
            deltas, end = decode_stream(clip, p + 4, p + size, t == -1)
            check.append(end - (p + size))          # 0 when the stream is consumed exactly
            v = start; vals = [v]
            for d in deltas:
                v = ((v + d + 0x8000) & 0xFFFF) - 0x8000; vals.append(v)
            chans.append(vals); p += size
        n = min(len(ch) for ch in chans)
        check.append(max(len(ch) for ch in chans) - n)  # channels of one track must agree
        result[t] = [list(x) for x in zip(*chans)]
    nkeys = len(result[-1])
    return {'frames': nframes, 'keys': nkeys, 'step': step, 'tracks': result, 'end': p, 'check': check}


if __name__ == '__main__':
    import importlib.util, os
    here = os.path.dirname(os.path.abspath(__file__))
    spec = importlib.util.spec_from_file_location('inv', os.path.join(here, 'bust2inv.py'))
    inv = importlib.util.module_from_spec(spec); spec.loader.exec_module(inv)
    rows = []; inv.walk(open(sys.argv[1], 'rb').read(), '', rows)
    R = {p: b for p, k, s, b in rows}
    clips, end = clip_list(R[sys.argv[2]])
    print(f'{len(clips)} clips, list ends at {end:#x} of {len(R[sys.argv[2]]):#x}')
    for i, c in enumerate(clips):
        d = decode_clip(c)
        if d is None: print(i, 'empty'); continue
        print(i, d['frames'], 'keys', d['keys'], 'step', d['step'], 'tracks', len(d['tracks']) - 1,
              'streams exact' if not any(d['check']) else f"MISMATCH {d['check'][:6]}",
              f"end {d['end']:#x}/{len(c):#x}")
