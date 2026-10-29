# Crossing audit for tools/save_block.py: pointer users whose field offsets cross +0x31. Reads BAG2_build/candidate/prelink.
"""Save-block pointer users whose accesses cross the field remap boundary (0x31), per instance."""
import sys, collections
sys.path.insert(0, 'tools')
import relayout as R, native_tables as NT
R.TABLE_HI = R.TABLE_HI + (0x8019,)
P = {n: R.ROOT/'BAG2_build/candidate/prelink'/n for n in ('SLUS_011.59','BUST2.BIN')}
_, _, mods = R.load(P); prog = R.Program(mods)
INST = {'g_Save': 0x8004F650, 'backupA': 0x80060900, 'backupB': 0x80060990,
        'optWork': 0x801919F8, 'optCmp': 0x80191B60}
OK = {'Main Executable', 'Title and Options', 'CE Options Menus', 'CE Options Pages', 'Game Flow',
      'Stage Play', 'Character Select', 'Select Extension'}
remap = lambda o: o if o < 0x31 else o + 0x10
s16 = R.s16

def trace(m, j0, reg, f0):
    """state: reg/('sp',off) -> (f, src) ; src = index of instruction that last set the offset."""
    W = prog.mods[m].W; base = prog.mods[m].base
    out = []; seen = set(); work = [(j0 + 1, ((reg, f0, j0),))]; steps = 0
    while work and steps < 30000:
        j, st = work.pop()
        while 0 <= j < len(W):
            st = tuple(sorted(st, key=str))
            if not st or (j, st) in seen: break
            seen.add((j, st)); steps += 1
            S = {r: (f, src) for r, f, src in st}
            def step(k):
                w = W[k]; op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31
                fn = w & 63; imm = s16(w & 0xFFFF)
                if op in R.LOADS or op in R.STORES:
                    if rs == 29 and op == 0x2B and rt in S: S[('sp', imm)] = S[rt]
                    elif rs == 29 and op == 0x23 and ('sp', imm) in S: S[rt] = S[('sp', imm)]; return
                    elif rs == 29 and op in R.STORES: S.pop(('sp', imm), None)
                    if rs in S and rs != 29:
                        f, src = S[rs]; out.append((k, f, imm, src))
                    elif op in R.STORES and rt in S and rs != 29:
                        out.append((k, None, 'stored', None))
                    if op in R.LOADS: S.pop(rt, None)
                    return
                if op == 9 and rs in S:
                    f, src = S[rs]
                    if (f < 0x31) != (f + imm < 0x31) or (f < 0x80) != (f + imm < 0x80): out.append((k, f, imm, 'addiu'))
                    S[rt] = (f + imm, k) if imm else (f, src); return
                if op == 0 and fn in (0x20, 0x21, 0x25) and w:
                    a, b = S.get(rs), S.get(rt)
                    if fn == 0x25 and 0 in (rs, rt): v = a or b
                    else: v = ('idx', (a or b)[0], (a or b)[1]) if (a or b) and not (a and b) else None
                    if v is None: S.pop(rd, None)
                    else: S[rd] = v if len(v) == 2 else (v[1], v[2])
                    return
                d = R.dest_reg(w)
                if d is not None: S.pop(d, None)
            w = W[j]
            if R.is_transfer(w):
                if w == 0x03E00008: break
                if j + 1 < len(W): step(j + 1)
                succ, call, _ = prog.successors(m, j)
                if call:
                    args = [r for r in (4, 5, 6, 7) if r in S]
                    if args: out.append((j, None, 'call a' + ','.join(str(r - 4) for r in args), None))
                    for r in list(S):
                        if isinstance(r, int) and (r in R.CALLER_SAVED or r in (2, 3)): S.pop(r)
                st = tuple((r, f, s) for r, (f, s) in S.items())
                nxt = [(k2, st) for mm, k2 in succ if mm == m]
                if not nxt: break
                work.extend(nxt[1:]); j = nxt[0][0]; continue
            step(j)
            if any(isinstance(v[0], int) and (v[0] > 0x100) for v in S.values()): break   # copy walk
            st = tuple((r, f, s) for r, (f, s) in S.items()); j += 1
    return out

flows = R.all_flows(prog)
xc = collections.defaultdict(set)
bad_mod = set()
for name, A in INST.items():
    print('=====', name)
    for f in flows:
        for (m, j), (k, lo) in f.consumers.items():
            t = R.target(f, k, lo)
            if not (A <= t < A + 0x84): continue
            mod = prog.mods[m]
            if mod.name not in OK: bad_mod.add((name, mod.name)); continue
            f0 = t - A
            if k == 'mem': continue
            reg = (mod.W[j] >> 16) & 31
            for kk, ff, imm, src in trace(m, j, reg, f0):
                at = mod.base + 4 * kk
                if ff is None:
                    print(f'  {mod.name[:18]:18} base {mod.base+4*j:08X} +{f0:02X}: {at:08X} {imm}'); continue
                if src == 'addiu':
                    xc[(mod.name, at)].add((f0, ff, imm, 'addiu')); continue
                fa = ff + imm
                if (ff < 0x31) != (fa < 0x31) or (ff < 0x80) != (fa < 0x80): xc[(mod.name, at)].add((f0, ff, imm, 'mem'))
                continue
                if remap(fa) - remap(ff) != fa - ff or remap(ff) - remap(f0) != ff - f0 or fa >= 0x80:
                    print(f'  {mod.name[:18]:18} base {mod.base+4*j:08X} +{f0:02X}: {at:08X} field +{fa:02X} '
                          f'(ptr +{ff:02X} set at {mod.base+4*src:08X}, imm {imm:+#x})')

    for (mn, at), v in sorted(xc.items()):
        mod = next(x for x in prog.mods if x.name == mn); w = mod.W[(at - mod.base) // 4]
        fs = sorted({ff + (imm if kind == 'mem' else 0) for f0, ff, imm, kind in v})
        kinds = {kind for *_, kind in v}; imms = sorted({imm for f0, ff, imm, kind in v})
        print(f'  X {mn[:18]:18} {at:08X} {w:08X} {"/".join(kinds)} imm {[hex(i) for i in imms]} ptr fields {[hex(x) for x in sorted({ff for f0, ff, imm, kind in v})][:6]}{"..." if len(v) > 6 else ""}')
    xc.clear()
print('other modules:', sorted(bad_mod))
