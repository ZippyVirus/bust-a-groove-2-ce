"""Recursion depth of Stage_DrawNode (80029DBC) for a retail stage model: the walker recurses into
node->sibling (+0x94) and then node->child (+0x98) with a 0x38-byte frame each (80029DBC prologue), starting
at each root object (Exe_FrameUpdateB walks roots via +0x9C and calls Stage_DrawNodeList once per root).
Links are the file's s32 parent/next_sibling/first_child/next_root header (docs/MODEL_FORMAT.md).
usage: draw_depth.py <model block, e.g. e242_10.bin>"""
import sys, struct, functools
d = open(sys.argv[1], 'rb').read()
n = struct.unpack_from('<I', d, 0)[0]
L = [struct.unpack_from('<4i', d, 4 + 16 * i) for i in range(n)]
sys.setrecursionlimit(10000)
@functools.lru_cache(None)
def depth(i):   # frames live at the deepest point when node i is entered
    if i < 0: return 0
    _, sib, child, _ = L[i]
    return 1 + max(depth(sib), depth(child))
roots = [i for i in range(n) if L[i][0] < 0]
print('nodes', n, 'roots', roots)
print('max Stage_DrawNode frames (per root):', {r: depth(r) for r in roots})
