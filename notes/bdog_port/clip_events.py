"""List type-1 (hand code), type-2 (sound) and type-0x10 (attack) clip events of BAG1 Burger Dog
(P_SHOPA2.DFS child 1) and Hamm (P_HAM_A2.DFS child 1), USA and JP. Event format as
tools/hamm_assets.events(): u32 offset -> record; record +2 u16 n; events after 4+2n bytes,
(u16 type, u16 frame, u16 value) until type 0. Read-only helper; run from the worktree root."""
import sys, struct, pathlib
sys.path.insert(0, 'tools')
from build_frida_model import kids
from bag2anim import clip_list
def events(clip):
    if len(clip) < 8: return []
    o = struct.unpack_from('<I', clip)[0]
    if not o: return []
    r = o + struct.unpack_from('<I', clip, o)[0]
    p = r + 4 + 2 * struct.unpack_from('<H', clip, r + 2)[0]
    out = []
    while struct.unpack_from('<H', clip, p)[0]:
        out.append(struct.unpack_from('<3H', clip, p)); p += 6
    return out
res = {}
for disc, d in (('USA', 'extracted/BAG1_USA/PLAYER2'), ('JPN', 'extracted/BAG1_JPN/PLAYER2')):
    for n in ('P_SHOPA2', 'P_HAM_A2'):
        f = pathlib.Path(d, n + '.DFS')
        if not f.exists(): print(disc, n, 'missing'); continue
        k = kids(f.read_bytes())
        clips, _ = clip_list(k[1])
        res[(disc, n)] = [events(c) for c in clips]
        print(f'== {disc} {n}: children {[len(x) for x in k]}, {len(clips)} clips')
        for i, ev in enumerate(res[(disc, n)]):
            sel = [e for e in ev if e[0] in (1, 2, 0x10)]
            other = sorted({e[0] for e in ev} - {1, 2, 0x10})
            if sel or other:
                s = ' '.join(f'{"H" if t==1 else "S" if t==2 else "A"}{fr}:{v:#x}' for t, fr, v in sel)
                print(f'  clip {i:2d}: {s}' + (f'  other types {other}' if other else ''))
if ('USA','P_SHOPA2') in res and ('JPN','P_SHOPA2') in res:
    print('USA==JPN B-Dog clip events:', res[('USA','P_SHOPA2')] == res[('JPN','P_SHOPA2')])
