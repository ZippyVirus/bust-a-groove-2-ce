"""Worst-case stack low point of the retail stage draw path vs each stage overlay's end (static).
sp chain (1P, from instruction prologues): Game_Main entry sp = 0x80200000 (startup 800382A8..800382BC reads the
word 0x00200000 at 80038320 and ORs 0x80000000), Game_Main -0x38 (8001E840), GameFlow_Update -0x48 (80096E0C),
Match_Update -0x20 (800966A4), Match_UpdateFrame -0xC0 (8009A060), Exe_FrameUpdateB -0xA0 (8002F1EC),
Stage_DrawNodeList -0x15068 (80029F04), Stage_DrawNode -0x38 per nested call (80029DBC), Mesh_Draw -0x848
(80029588); the vertex/light/primitive routines are leaf (no frame)."""
import struct, importlib.util, os, functools
REPO = r'C:/workspace/vanilla-render-20261125'
spec = importlib.util.spec_from_file_location('inv', os.path.join(REPO, 'tools', 'bust2inv.py'))
inv = importlib.util.module_from_spec(spec); spec.loader.exec_module(inv)
b = open(r'C:/Bust a Groove 2 CE/extracted/USA/BUST2.BIN', 'rb').read(); top = inv.table(b)
x = open(r'C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59', 'rb').read()
H = lambda a: struct.unpack_from('<H', x, 0x800 + a - 0x80010000)[0]
SP_LIST = 0x80200000 - 0x38 - 0x48 - 0x20 - 0xC0 - 0xA0 - 0x15068
def model_depth(m):
    n = struct.unpack_from('<I', m, 0)[0]
    if not 0 < n < 400 or 4 + 16 * n > len(m): return None
    L = [struct.unpack_from('<4i', m, 4 + 16 * i) for i in range(n)]
    if any(not (-1 <= v < n) for row in L for v in row): return None
    @functools.lru_cache(None)
    def dep(i):
        if i < 0: return 0
        return 1 + max(dep(L[i][1]), dep(L[i][2]))
    return max(dep(i) for i in range(n) if L[i][0] < 0)
print('Stage_DrawNodeList sp = %08X, work area %08X..%08X' % (SP_LIST, SP_LIST + 0x10, SP_LIST + 0x15060))
for k, e in [(k, H(0x80056958 + 2 * k)) for k in range(13)] + [('6v%d' % i, H(0x80056974 + 2 * i)) for i in range(3)]:
    if e == 0: continue
    o, s = top[e]; d = b[o:o + s]; t = inv.table(d)
    body, bss = struct.unpack_from('<II', d, t[0][0] + 4)
    end = 0x801DB1B8 + body + bss
    ds = [(j, model_depth(d[oo:oo + ss])) for j, (oo, ss) in enumerate(t) if d[oo:oo+4] not in (b'DBI_', b'SEDT') and struct.unpack_from('<I', d, oo)[0] != 0x10]
    ds = [z for z in ds if z[1]]
    D = max((z[1] for z in ds), default=None)
    low = SP_LIST - 0x38 * (D or 0) - 0x848
    print('stage %-4s entry %3d overlay end %08X  model child/depth %s  Mesh_Draw sp %08X  margin 0x%X' % (k, e, end, ds, low, low - end))

# Dancer path (static): Match_UpdateFrame -> 80027B10 (-0xD8, jal from 8009D47C/8009D4B4/8009D4F0) -> 8002ABA8 (-0x40)
# -> 8002BEB4 (-0xA8) -> Model_DrawTreeEntry 80029D4C (-0x15060) -> Model_DrawTree 80029C6C (-0x38 per nested call)
# -> Mesh_Draw (-0x848).
SP_DANCER = 0x80200000 - 0x38 - 0x48 - 0x20 - 0xC0 - 0xD8 - 0x40 - 0xA8 - 0x15060
worst = (0, None)
for cos in range(2):
    for cid in range(18):
        e = H(0x80056850 + cos * 0x48 + 2 * cid)
        o, s = top[e]; d = b[o:o + s]; t = inv.table(d) or []
        ds = [model_depth(d[oo:oo + ss]) for oo, ss in t if d[oo:oo+4] not in (b'DBI_', b'SEDT')]
        D = max([z for z in ds if z] or [0]); worst = max(worst, (D, e))
print('Model_DrawTreeEntry sp = %08X; deepest dancer tree %d nodes (entry %d) -> Mesh_Draw sp %08X'
      % (SP_DANCER, worst[0], worst[1], SP_DANCER - 0x38 * worst[0] - 0x848))
