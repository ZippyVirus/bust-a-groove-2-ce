"""Infer the layout of each of the 32 retail primitive renderers (80036230..8003804C) by running them on marker
inputs, and model them from that table (2026-11-26, vanilla render baseline).

A renderer is called as  r(count, packets, prims, xy, [sp+0x10] z, [sp+0x14] lit, [sp+0x18] ot_base)  and returns the
packet cursor. Per primitive it loads vertex indices from the record's first word, NCLIPs three screen points,
skips back faces, writes screen xy and colours into the prebuilt packet(s) and links them into the ordering table.

infer(type) returns a spec:
  rec        record stride (bytes)          pkt   packet stride (bytes, from the return value)
  nclip      the three vertex roles (byte positions 0..3 of word 0) NCLIPped, in order
  xy         [(packet word, vertex role)]   col   [(packet word, record halfword index, 'full'|'rgb')]
  z          vertex roles whose z values are summed for the slot; slot = ot_base + ((sum) >> zshift) * 4
  links      the packet word whose tag takes the slot's old link; the slot then points at the packet start
model(spec, ...) applies it. tools/test_stage_render_retail.py (Renderers) checks model == retail on random inputs.
"""
import itertools, struct
from gte_flag_model import GTEFlag, S16, S32, U32

TYPES_IN_CALL_ORDER = [0, 6, 2, 4, 8, 1, 7, 3, 5, 9] + list(range(10, 32))
ADDR_IN_CALL_ORDER = [0x80036230, 0x80036310, 0x80036424, 0x80036508, 0x80036618, 0x80036778, 0x80036874, 0x800369B0,
                      0x80036AAC, 0x80036BE8, 0x80036D90, 0x80036E44, 0x80036F20, 0x8003703C, 0x80037188, 0x8003728C,
                      0x800373B0, 0x80037464, 0x80037534, 0x80037614, 0x80037710, 0x80037824, 0x80037960, 0x80037A14,
                      0x80037AE4, 0x80037B98, 0x80037C68, 0x80037D1C, 0x80037DF8, 0x80037EB8, 0x80037F98, 0x8003804C]
ADDR = dict(zip(TYPES_IN_CALL_ORDER, ADDR_IN_CALL_ORDER))
PKTS, PRIMS, XY, Z, LIT, OTB = 0x80170000, 0x80162000, 0x1F800000, 0x1F800200, 0x80180000, 0x801A0000
SP = 0x801FF000


def run(M, typ, count, prims, xy, z, lit, packets, ot, ot_base_off=0x200):
    """Run retail renderer `typ` once in a fresh Machine (class from test_stage_render_retail). Returns
    (v0, packet bytes, ot bytes, record bytes read)."""
    g = GTEFlag()
    m = M(g)
    m.w(PRIMS, prims); m.w(PKTS, packets); m.w(OTB, ot)
    m.w(XY, b''.join(struct.pack('<I', v & 0xFFFFFFFF) for v in xy))
    m.w(Z, b''.join(struct.pack('<I', v & 0xFFFFFFFF) for v in z))
    m.w(LIT, b''.join(struct.pack('<I', v & 0xFFFFFFFF) for v in lit))
    m.w32(SP + 0x10, Z); m.w32(SP + 0x14, LIT); m.w32(SP + 0x18, OTB + ot_base_off)
    reads = set()
    from unicorn import UC_HOOK_MEM_READ
    m.u.hook_add(UC_HOOK_MEM_READ, lambda u, a, addr, size, v, d: reads.update(range(addr, addr + size))
                 if (PRIMS & 0x1FFFFFFF) <= (addr & 0x1FFFFFFF) < (PRIMS & 0x1FFFFFFF) + 0x4000 else None)
    v0 = m.run(ADDR[typ], (count, PKTS, PRIMS, XY))
    return v0, m.r(PKTS, len(packets)), m.r(OTB, len(ot)), sorted(((a & 0x1FFFFFFF) - (PRIMS & 0x1FFFFFFF)) for a in reads)


def record_stride(typ):
    """The record stride N of renderer `typ`: its single `addiu a2, a2, N` (a2 = record cursor), read from the retail
    bytes of the routine (80036230..80038100)."""
    import test_stage_render_retail as T
    starts = sorted(ADDR_IN_CALL_ORDER) + [0x80038100]
    a = ADDR[typ]
    e = starts[starts.index(a) + 1]
    found = set()
    for pc in range(a, e, 4):
        w = struct.unpack_from('<I', T.EXE, pc - 0x80010000)[0]
        if w >> 26 == 9 and (w >> 21) & 31 == 6 and (w >> 16) & 31 == 6:      # addiu a2, a2, imm
            found.add(w & 0xFFFF)
    assert len(found) == 1, (typ, found)
    return found.pop()


def xy_word(x, y):
    return ((y & 0xFFFF) << 16) | (x & 0xFFFF)


def infer(M, typ):
    """Black-box layout of renderer `typ` (see module doc)."""
    # vertex indices at byte positions 0..3 of word 0: 5, 6, 7, 8 (distinct from the colour indices below)
    VID = [5, 6, 7, 8]
    w0 = VID[0] | VID[1] << 8 | VID[2] << 16 | VID[3] << 24
    # record halfwords after word 0: distinct colour indices 16.. (halfword k holds 16 + k)
    rec = (struct.pack('<I', w0) + b''.join(struct.pack('<H', 16 + k) for k in range(30)))[:0x40]
    lit = [0] * 64
    for i in range(64):
        lit[i] = 0x5A000000 | (i * 0x010203 + 0x112233) & 0xFFFFFF
    z = [0] * 16
    for k, v in enumerate(VID):
        z[v] = 0x80 << (2 * k)
    pk = bytes(range(256)) * 4
    ot = bytes(0x10000)
    # geometry: four points of a convex polygon, both orientations; pick the one that draws
    for orient in (1, -1):
        pts = [(100, 100), (200, 100), (200, 200), (100, 200)]
        if orient < 0:
            pts = pts[::-1]
        xy = [0] * 16
        for k, v in enumerate(VID):
            xy[v] = xy_word(*pts[k]) | 0  # distinct per role
        v0, pkt, otm, reads = run(M, typ, 1, rec, xy, z, lit, pk, ot)
        if pkt != pk[:len(pkt)]:
            break
    else:
        raise RuntimeError(f'type {typ}: nothing drawn in either orientation')
    pstride = v0 - PKTS
    spec = dict(type=typ, pkt=pstride, xy=[], col=[], links=[])
    # record stride: run count 2, see where the second record is read
    v02, _, _, reads2 = run(M, typ, 2, rec + rec, xy, z, lit, pk, ot)
    r1 = set(reads)
    spec['rec'] = record_stride(typ)                 # from the renderer's own `addiu a2, a2, N` (checked by the test)
    spec['rec_read'] = sorted(r1)                     # bytes of a record the renderer reads (the rest is UV etc.)
    words_old = struct.unpack('<%dI' % (pstride // 4), pk[:pstride])
    words = struct.unpack('<%dI' % (pstride // 4), pkt[:pstride])
    for wi, (o, n) in enumerate(zip(words_old, words)):
        if o == n:
            continue
        found = False
        for role, v in enumerate(VID):
            if n == xy[v]:
                spec['xy'].append((wi, role)); found = True
        for hk in range(30):
            idx = 16 + hk
            if n == lit[idx]:
                spec['col'].append((wi, hk, 'full')); found = True
            elif n == (o & 0xFF000000) | (lit[idx] & 0xFFFFFF):
                spec['col'].append((wi, hk, 'rgb')); found = True
        if not found:
            spec['links'].append(wi)          # tag words (they now hold the old slot / previous packet)
    # slot: the OT word that now points at a packet; the depth rule must fit several random z sets
    import random
    rng = random.Random(typ)
    cands = None
    for trial in range(6):
        zt = [0] * 16
        for k, v in enumerate(VID):
            zt[v] = rng.randrange(0x40, 0x800)
        _, _, otz, _ = run(M, typ, 1, rec, xy, zt, lit, pk, ot)
        sw = [i for i in range(len(otz) // 4) if struct.unpack_from('<I', otz, 4 * i)[0]]
        assert len(sw) == 1, (typ, sw)
        si = sw[0] - 0x200 // 4
        ok = set()
        for n in (1, 2, 3, 4):
            for combo in itertools.combinations(range(4), n):
                for sh in range(0, 6):
                    if sum(zt[VID[r]] for r in combo) >> sh == si:
                        ok.add((combo, sh))
        cands = ok if cands is None else cands & ok
        if trial == 0:
            slot_words = sw; otm = otz
    assert len(cands) == 1, (typ, cands)
    (combo, sh), = cands
    spec['z'], spec['zshift'] = list(combo), sh
    # link order: the slot holds the address of the LAST linked packet; tags chain to the previous
    slot_val = struct.unpack_from('<I', otm, 4 * slot_words[0])[0]
    last = (slot_val | 0x80000000) - PKTS
    spec['links'] = sorted(spec['links'], key=lambda wi: wi * 4 == last)    # last-linked at the end
    # NCLIP roles: flip one vertex at a time across; a role that changes the outcome belongs to the triple
    roles = []
    for r in range(4):
        xy2 = list(xy)
        x, y = pts[r]
        xy2[VID[r]] = xy_word(300 - x, 300 - y) if True else 0
        _, pkt2, _, _ = run(M, typ, 1, rec, xy2, z, lit, pk, ot)
        roles.append(pkt2 == pk[:len(pkt2)])
    spec['nclip'] = [r for r, culled in enumerate(roles) if culled]      # ascending role order (checked by the test)
    spec['orient'] = orient
    return spec


def nclip(p0, p1, p2):
    (x0, y0), (x1, y1), (x2, y2) = p0, p1, p2
    return S32(x0 * y1 + x1 * y2 + x2 * y0 - x0 * y2 - x1 * y0 - x2 * y1)


def model(spec, count, prims, xy, z, lit, packets, ot, ot_base_off=0x200):
    """Apply spec; returns (v0, packet bytes, ot bytes)."""
    pk = bytearray(packets); otm = bytearray(ot)
    tri_roles = spec['nclip']
    for i in range(count):
        recb = prims[i * spec['rec']:(i + 1) * spec['rec']]
        w0 = struct.unpack_from('<I', recb, 0)[0]
        vid = [(w0 >> (8 * r)) & 0xFF for r in range(4)]
        pts = [(S16(xy[vid[r]]), S16(xy[vid[r]] >> 16)) for r in tri_roles]
        base = i * spec['pkt']
        if nclip(*pts) <= 0:
            continue
        for wi, role in spec['xy']:
            struct.pack_into('<I', pk, base + 4 * wi, xy[vid[role]] & 0xFFFFFFFF)
        for wi, hk, mode in spec['col']:
            idx = struct.unpack_from('<H', recb, 4 + 2 * hk)[0]
            v = lit[idx]
            if mode == 'rgb':
                old = struct.unpack_from('<I', pk, base + 4 * wi)[0]
                v = (old & 0xFF000000) | (v & 0xFFFFFF)
            struct.pack_into('<I', pk, base + 4 * wi, v & 0xFFFFFFFF)
        s = sum(z[vid[r]] for r in spec['z']) & 0xFFFFFFFF
        slot = ot_base_off + ((s >> spec['zshift']) << 2)
        # the LAST sub-packet's tag (word L) takes the slot's old link; the slot then points at the packet start
        # (word 0), whose prebuilt tag already chains to the later sub-packets (draw mode / decal layer)
        for wi in spec['links']:
            a = base + 4 * wi
            old = struct.unpack_from('<I', otm, slot)[0]
            tag = struct.unpack_from('<I', pk, a)[0]
            struct.pack_into('<I', pk, a, (tag & 0xFF000000) | (old & 0xFFFFFF))
            struct.pack_into('<I', otm, slot, (PKTS + base) & 0xFFFFFF)
    return PKTS + count * spec['pkt'], bytes(pk), bytes(otm)
