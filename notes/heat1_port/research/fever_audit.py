"""Fever audit (2026-11-02): which sounds the ported Fever clips call, and how the BAG1 executable
starts its own Fever music and camera. Read-only. Run from anywhere."""
import collections
import struct
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
sys.stdout.reconfigure(encoding='utf-8')
import capstone
import build_frida_model as f


def clip_list(blob):
    out, at = [], 0
    while at+4 <= len(blob):
        n = struct.unpack_from('<I', blob, at)[0]
        if not n:
            break
        out.append(blob[at+4:at+4+n])
        at += 4+n
    return out


def events(clip):
    if len(clip) < 8:
        return []
    o = struct.unpack_from('<I', clip)[0]
    if not o or o+4 > len(clip):
        return []
    r = o+struct.unpack_from('<I', clip, o)[0]
    p = r+4+2*struct.unpack_from('<H', clip, r+2)[0]
    out = []
    while struct.unpack_from('<H', clip, p)[0]:
        out.append(struct.unpack_from('<3H', clip, p))
        p += 6
    return out


built = f.kids((ROOT/'BAG2_build/tests/heat1/files/BUST2.BIN').read_bytes())
retail = f.kids(f.BAG2_BIN.read_bytes())
for name, row, blob in (('BAG2 Heat Fever', 20, retail), ('Frida Fever', 42, built), ('Pinky Fever', 148, built),
                        ('Gas-O Fever', 208, built), ('Heat (BAG1) Fever', 228, built)):
    clips = clip_list(f.kids(blob[row])[0])
    sounds = collections.Counter(v for c in clips for t, fr, v in events(c) if t == 2)
    print(name, 'row', row, 'clips', len(clips), {hex(k): n for k, n in sorted(sounds.items())})
bag1 = f.kids((f.BAG1/'PLAYER2/P_HEATA2.DFS').read_bytes())
clips = clip_list(bag1[1]) if len(bag1) > 1 else []
for i in (82, 83):
    sounds = collections.Counter(v for t, fr, v in events(clips[i]) if t == 2)
    print('BAG1 Heat clip', i, {hex(k): n for k, n in sorted(sounds.items())})

# BAG1 exe: who uses small constants right before a call, looking for the XA starter and Fever.
exe = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
base = 0x80010000
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
words = struct.unpack(f'<{len(exe)//4}I', exe[:len(exe) & ~3])
calls = collections.Counter()
for i, w in enumerate(words):
    if w >> 26 == 3:
        calls[0x80000000 | (w & 0x3FFFFFF) << 2] += 1
print('exe size', hex(len(exe)), 'distinct call targets', len(calls))
# Strings mentioning XA or FEVER
blob = exe
for needle in (b'FEVER', b'Fever', b'DANCEXA', b'XA\\', b'.XA'):
    at = 0
    while (at := blob.find(needle, at)) >= 0:
        s = blob[max(0, at-16):at+24].split(b'\0')
        print(needle, hex(base+at), s[len(s)//2][:40])
        at += 1
