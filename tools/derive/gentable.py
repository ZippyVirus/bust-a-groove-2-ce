import json
exec(open('symtrace.py').read().replace("if __name__ == '__main__':", 'if False:'))
B = trace_builder()
SETF = {'0x4adcc': ('F', 3, 0), '0x4adec': ('FT', 3, 1), '0x4ae0c': ('G', 3, 0), '0x4ae2c': ('GT', 3, 1),
        '0x4ae4c': ('F', 4, 0), '0x4ae6c': ('FT', 4, 1), '0x4ae8c': ('G', 4, 0), '0x4aeac': ('GT', 4, 1)}
table = {}
for k, p, c, f, st, gp, body in R:
    rt = trace_renderer(body)
    bm, calls = B[k]
    bm = {o: v[1:] for o, v in bm.items()}
    if any(c[0] == '0x1f038' for c in calls):   # k8: GT3 built at +0x1c then slid down 4 bytes (0x8001F038)
        bm = {(o - 4 if o >= 0x20 else o): v for o, v in bm.items()}
    xy = {o: v for o, v in rt.items() if v[0] in ('XY', 'VAL') and v[1] == 'SXYBUF'}
    col = {o: v for o, v in rt.items() if v[0] == 'VAL' and v[1] == 'COLBUF'}
    prims = [SETF[c[0]] for c in calls if c[0] in SETF]
    textured = any(pr[2] for pr in prims)
    # choose corner set: if textured, XY slots whose +4 has a REC uv; else first prim's XY slots
    offs = sorted(xy)
    if textured:
        sel = [o for o in offs if (o + 4) in bm and bm[o + 4][0] == 'REC' and bm[o + 4][2] == 'lbu']
    else:
        n = prims[0][1] if prims else len(offs)
        sel = offs[:n]
    corners = []
    uvmax = -1
    for o in sel:
        fld = xy[o][2]            # (word offset, bit, width)
        c = {'idx': [fld[0], fld[1]]}
        if textured:
            c['uv'] = bm[o + 4][1]; uvmax = max(uvmax, c['uv'] + 2)
        # colour: gouraud slot o-4 (renderer COLBUF or builder REC rgb); find same index field in any subpacket
        cs = None
        for oo in offs:
            if xy[oo][2] == fld:
                if (oo - 4) in col and oo - 4 != min(offs) - 4 or (oo - 4) in col and len(sel) == 0: pass
        cand = [oo for oo in offs if xy[oo][2] == fld]
        for oo in cand:
            if (oo - 4) in col: cs = ['N'] + list(col[oo - 4][2][:2]); break
            if (oo - 4) in bm and bm[oo - 4][0] == 'REC' and bm[oo - 4][2] == 'lwr': cs = ['RGB', bm[oo - 4][1]]; break
        c['col'] = cs
        corners.append(c)
    # flat colour fallback: first colour slot of packet
    flat = None
    if any(cc['col'] is None for cc in corners):
        firstc = sorted([o for o in col]) + sorted([o for o, v in bm.items() if v[0] == 'REC' and v[2] == 'lwr'])
        if firstc:
            o = firstc[0]
            flat = ['N'] + list(col[o][2][:2]) if o in col else ['RGB', bm[o][1]]
        for cc in corners:
            if cc['col'] is None: cc['col'] = flat
    # two-pass types: an untextured base polygon is drawn first, the textured one on top (colour-0 texels let the
    # base show through). 'col' above = base-layer colours; 'ocol' = the textured layer's own colours.
    twopass = textured and len(prims) == 2
    if textured:
        ocs = []
        for o, cc in zip(sel, corners):
            oc = None
            if (o - 4) in col: oc = ['N'] + list(col[o - 4][2][:2])
            elif (o - 4) in bm and bm[o - 4][0] == 'REC' and bm[o - 4][2] == 'lwr': oc = ['RGB', bm[o - 4][1]]
            ocs.append(oc)
        if any(x is None for x in ocs):           # flat textured layer: one colour at its packet base + 4
            fo = min(sel) - 4
            flat_o = ['N'] + list(col[fo][2][:2]) if fo in col else (['RGB', bm[fo][1]] if fo in bm and bm[fo][0] == 'REC' and bm[fo][2] == 'lwr' else None)
            ocs = [x if x is not None else flat_o for x in ocs]
        for cc, oc in zip(corners, ocs): cc['ocol'] = oc   # None = constant colour set at load (treated as neutral 128)
    semi_fixed = any(c[0] in ('0x4acfc',) for c in calls)
    table[k] = {'size': int(st[0], 16), 'kind': [pr[0] + str(pr[1]) for pr in prims], 'textured': textured,
                'flags': uvmax if textured else None, 'corners': corners, 'drmode': semi_fixed, 'twopass': twopass}
json.dump(table, open('primtable.json', 'w'), indent=1)
for k, t in table.items():
    print(k, t['size'], t['kind'], 'flags@', t['flags'], [(c['idx'], c.get('uv'), c['col']) for c in t['corners']])
