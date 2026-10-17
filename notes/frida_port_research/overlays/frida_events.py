"""frida_events.py: tally clip events (type, value) and bone-track counts in Frida's BAG1 clip list
(PLAYER2/P_FRIEA2.DFS child 1), using tools/bag2anim.py + tools/bag2events.py."""
import sys, struct, collections
sys.path.insert(0, r'C:\Bust a Groove 2 CE\tools')
import bag2anim, bag2events
p = sys.argv[1] if len(sys.argv) > 1 else r'C:\Bust a Groove 2 CE\extracted\BAG1_USA\PLAYER2\P_FRIEA2.DFS'
b = open(p, 'rb').read()
o, s = struct.unpack_from('<II', b, 8 + 8 * 1)
clips, _ = bag2anim.clip_list(b[o:o + s])
ev = collections.Counter(); tracks = collections.Counter()
for c in clips:
    if len(c) < 8: continue
    n = c[7]; tracks[tuple(c[8:8 + n])] += 1
    e = bag2events.clip_events(c)
    if e:
        for t, f, v in e['events']: ev[(t, v)] += 1
print(len(clips), 'clips')
for k, v in sorted(tracks.items()): print('tracks', k, 'x', v)
for (t, v), k in sorted(ev.items()): print('event type %d value %d (0x%x): %d' % (t, v, v, k))
