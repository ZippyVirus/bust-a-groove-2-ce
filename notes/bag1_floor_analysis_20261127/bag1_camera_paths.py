"""Decode retail BAG1 USA camera paths with the exe's own frame decoder (80016EA8) and report how low and how close
the eye gets (floor/environment study, 2026-11-27). Read-only.

Path = u16 frames, u16 (top 2 bits of the first word = kind, low 12 bits of +2 = H, 0 -> 384), then by kind:
  0: target s16 x3 at +4, frames x eye s16 x3                 (roll 0)
  1: frames x (eye s16 x3, target s16 x3)                      (roll 0)
  2: target s16 x3 at +4, frames x (eye s16 x3, roll s16)
  3: frames x (eye s16 x3, target s16 x3, roll s16)
The director then (8001705C) optionally mirrors x (mode bit 2) and adds a dancer-relative offset to eye and target
(mode & 3 = 1 or 2; 80016B80 = one dancer's position or the midpoint of both). World Y is up (the view matrix has a
0x800 roll, 80016C1C); BAG1 dancers stand on y = 0 (Likely), so raw eye y ~ height above the floor.

    python bag1_camera_paths.py
"""
import math
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
B1 = ROOT / 'extracted/BAG1_USA'


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]


def clip_list(b):
    out, p = [], 0
    while p + 4 <= len(b):
        n = struct.unpack_from('<I', b, p)[0]; p += 4
        if n == 0:
            break
        out.append(b[p:p + n]); p += n
    return out


def decode(path):
    frames = struct.unpack_from('<H', path, 0)[0]
    h = struct.unpack_from('<H', path, 2)[0] & 0xFFF or 0x180
    kind = struct.unpack_from('<I', path, 0)[0] >> 30
    s = lambda o: struct.unpack_from('<h', path, o)[0]
    out = []
    if kind & 1 == 0:
        target, base = (s(4), s(6), s(8)), 10
    else:
        base = 4
    for f in range(frames):
        if kind == 0:
            o = base + 6 * f; eye = (s(o), s(o + 2), s(o + 4)); tgt = target; roll = 0
        elif kind == 1:
            o = base + 12 * f; eye = (s(o), s(o + 2), s(o + 4)); tgt = (s(o + 6), s(o + 8), s(o + 10)); roll = 0
        elif kind == 2:
            o = base + 8 * f; eye = (s(o), s(o + 2), s(o + 4)); tgt = target; roll = s(o + 6)
        else:
            o = base + 14 * f; eye = (s(o), s(o + 2), s(o + 4)); tgt = (s(o + 6), s(o + 8), s(o + 10)); roll = s(o + 12)
        out.append((eye, tgt, roll))
    return kind, frames, h, out


def bottom_floor_depth(eye, tgt, h):
    """View depth where the bottom screen edge ray (sy = 240, centre 120) meets the floor y = 0, or None."""
    dx, dy, dz = (t - e for t, e in zip(tgt, eye))
    pitch = math.atan2(-dy, math.hypot(dx, dz))           # > 0 looking down
    ray = pitch + math.atan2(120, h)                       # bottom edge ray below horizontal
    if eye[1] <= 0 or ray <= 0:
        return None
    dist = eye[1] / math.sin(ray)                          # along the ray
    return dist * math.cos(math.atan2(120, h))             # view z of that floor point


def report(name, paths):
    print(f'== {name}: {len(paths)} paths')
    for i, p in enumerate(paths):
        try:
            kind, frames, h, fr = decode(p)
        except struct.error:
            print(f'  {i:2d}: undecodable ({len(p)} B)'); continue
        ys = [e[1] for e, t, r in fr]
        dist = [math.dist(e, t) for e, t, r in fr]
        near = [d for d in (bottom_floor_depth(e, t, h) for e, t, r in fr) if d is not None]
        print(f'  {i:2d}: kind {kind} frames {frames:4d} H {h:4d}  eye y {min(ys):6d}..{max(ys):6d}  '
              f'eye-target {min(dist):5.0f}..{max(dist):5.0f}  y<0 {sum(y < 0 for y in ys):3d}  '
              f'0<=y<384 {sum(0 <= y < 384 for y in ys):3d}  '
              f'bottom-edge floor z<384 {sum(d < 384 for d in near):3d}  '
              f'min {(min(near) if near else float("nan")):5.0f}')


def main():
    common = clip_list(kids((B1 / 'DFS1/G_COMM_E.DFS').read_bytes())[0])
    report('G_COMM_E.DFS child 0 (shared dance paths)', common)
    # stage path lists as the port builders read them (tools/hamm_stage.py, kelly1/heat1/shorty1_stage.py)
    for stem, child in (('HAM', 13), ('KERY', 7), ('HEAT', 9), ('SYOW', 16)):
        k = kids((B1 / f'STAGEE/ST_{stem}.DFS').read_bytes())
        report(f'ST_{stem}.DFS child {child} (stage paths; 0 = intro fly-in)', clip_list(k[child]))


if __name__ == '__main__':
    main()
