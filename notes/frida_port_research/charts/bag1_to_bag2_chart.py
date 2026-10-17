"""Convert a BAG1 USA song chart (exe table 0x800513DC) to BAG2 format bytes.
BAG1: u16 start_frame, u16 total_frames, u16 total_beats, then u16 sections (beats | type<<8) ... 0xFFFF
      (beats left after the list are an implicit type-0 tail, see BAG1 exe 0x80021a88).
BAG2: u16 start_frame, u16 total_frames, u16 total_beats, u16 intro_beats(=first section), sections ..., 0xFFFF,
      sum(section beats) == total_beats (true for all 13 BAG2 charts).
usage: python bag1_to_bag2_chart.py [song=2 (Frida)] [--mid3]   (--mid3: turn mid-song type-0 sections into type 3)"""
import sys, struct
from b1charts import chart, ST
i = int(sys.argv[1]) if len(sys.argv) > 1 and sys.argv[1].isdigit() else 2
mid3 = '--mid3' in sys.argv
p, (start, frames, beats), secs = chart(i)
tail = beats - sum(l for l, t in secs)
if tail > 0: secs = secs + [(tail, 0)]
out = []
for k, (l, t) in enumerate(secs):
    if mid3 and t == 0 and 0 < k < len(secs) - 1: t = 3
    while l > 255: out.append((255, t)); l -= 255
    out.append((l, t))
blob = struct.pack('<4H', start, frames, beats, out[0][0]) + b''.join(struct.pack('<H', l | (t << 8)) for l, t in out) + b'\xff\xff'
print('BAG1 #%d %s: start=%d frames=%d beats=%d BPM=%.2f' % (i, ST[i % 12], start, frames, beats, 3600 * beats / frames))
print('BAG2 sections:', ' '.join('%d:%d' % (t, l) for l, t in out), ' sum=%d' % sum(l for l, t in out))
print('BAG2 bytes (%d):' % len(blob), blob.hex(' '))
