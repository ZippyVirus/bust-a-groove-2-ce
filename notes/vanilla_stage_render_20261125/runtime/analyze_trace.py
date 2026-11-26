"""Analyse a trace_tunnel.py run: per object decisions, retail re-run in unicorn on the captured RAM, and what reached
the ordering table.

    python analyze_trace.py <tag>        -> out/<tag>/analysis.json and a text table on stdout

1. Live vs retail-in-unicorn: Exe_FrameUpdateB re-run from 8002F1EC on the RAM image captured at 8002F278 (the
   timeline update and the stage pre-draw are stubbed: their effects are already in the image), with the live GTE
   control registers loaded into tools/gte_flag_model.py. Its per-object otz/SXY/FLAG and its stage+0x0C result
   must equal what the live breakpoints read.
2. Per object: origin, otz, screen point, FLAG bits, the branch that decided it, override, result.
3. Linked primitives (RAM at the DrawOTagEnv call): every linked packet mapped to the stage node whose prebuilt
   packet block holds it; per object polygons linked, GPU-dropped (>= 1024 x or >= 512 y per triangle), with a
   vertex on the GTE clamp, and touching the 512 x 240 picture.
"""
import json, struct, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), 'C:/workspace/vanilla-render-20261125/tools']
import stage_ram
from stage_ram import Ram, stage_objects, mesh_info, walk_ot, polys_in_packet, gpu_drops
import os
if os.environ.get('VANILLA_CE') == '1':
    stage_ram.SO_ADDR = 0x8008B768                      # CE relink of g_StageObject

PRIM_BUF = 0x80080BA8 + (0x14A0 if os.environ.get('VANILLA_CE') == '1' else 0)    # the primitive buffer (CE relink)
FLAG_BITS = {30: 'MAC1+', 29: 'MAC2+', 28: 'MAC3+', 27: 'MAC1-', 26: 'MAC2-', 25: 'MAC3-', 24: 'IR1', 23: 'IR2',
             22: 'IR3', 18: 'SZ3', 17: 'DIV', 16: 'MAC0+', 15: 'MAC0-', 14: 'SX2', 13: 'SY2', 12: 'IR0'}


def flag_names(f):
    return [n for b, n in sorted(FLAG_BITS.items(), reverse=True) if f >> b & 1]


def gte_ctrl(row):
    """Control registers 0..31 as integers from get_gte_registers."""
    c = row['gte']['control_registers']
    vals = list(c.values())
    return [int(v, 16) if isinstance(v, str) else int(v) for v in vals]


def rerun_retail(ramA, ctrl):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
    import unicorn.mips_const as R
    from gte_flag_model import GTEFlag
    import test_stage_render_retail as T
    g = GTEFlag()
    for r, v in enumerate(ctrl):
        if r != 31:
            g.ctc2(r, v)
    m = T.Machine(g)
    m.w(0x80000000, ramA.d)          # whole RAM image (code included: the executable in RAM is retail)
    st = ramA.u32(stage_ram.SO_ADDR)
    kind = ramA.u8(st)
    m.w32(0x80052F44 + kind * 4, T.STUB_PRE)
    m.w32(0x80052F78 + kind * 4, T.STUB_POST)
    passes, calls = [], []
    m.stub(0x8002FC80, lambda mm: None)
    m.stub(T.STUB_PRE, lambda mm: None)
    m.stub(T.STUB_POST, lambda mm: None)
    m.stub(0x80013430, lambda mm: calls.append(('build', mm.reg('A0'))))

    def draw(mm):
        a0 = mm.reg('A0')
        calls.append(('draw', a0))
        # walked-node count, as the live call returned it: the preorder size of the object's tree
        n, stack = 0, [a0]
        while stack:
            x = stack.pop()
            if x:
                n += 1; stack += [ramA.u32(x + 0x94), ramA.u32(x + 0x98)]
        mm.reg('V0', n)
    m.stub(0x80029F04, draw)

    def after_rtp(u, address, size, _):
        sp = m.reg('SP')
        passes.append(dict(i=m.reg('S2'), otz=m.reg('V0'),
                           sx=struct.unpack('<h', m.r(sp + 0x70, 2))[0], sy=struct.unpack('<h', m.r(sp + 0x72, 2))[0],
                           flag=m.r32(sp + 0x84)))
    m.u.hook_add(UC_HOOK_CODE, after_rtp, begin=0x8002F300, end=0x8002F300)
    m.run(0x8002F1EC)
    result = list(m.r(m.r32(st + 0x0C), 0x60))
    return passes, result, calls


def classify(p, K):
    otz = p['otz']
    if (otz - 0x60) & 0xFFFFFFFF >= 0x1000:
        return 'depth'
    if p['flag'] & 0x80000000:
        return 'flag'
    r = K // otz
    if -r < p['sx'] < r + 0x200 and -r < p['sy'] < r + 0xF0:
        return 'accept'
    return 'box'


def analyse_row(out, row):
    n = row['frame']; F = 'F' if row.get('forced') is not None else ''
    if row.get('series'):
        out = out / row['series']
    ramA = Ram((out / f'f{n:04d}{F}_A.ram').read_bytes())
    ramD = Ram((out / f'f{n:04d}{F}_D.ram').read_bytes())
    ramE = Ram((out / f'f{n:04d}{F}_E.ram').read_bytes())
    ctrl = gte_ctrl(row)
    st, objs = stage_objects(ramA)
    kind = ramA.u8(st)
    K = struct.unpack_from('<I', ramA.d, (0x80052E1C + 4 * kind) & 0x1FFFFF)[0]
    res = dict(frame=n, series=row.get('series'), forced=row.get('forced'), step=row['step'], flag_67D8=row['flag_67D8'],
               H=ctrl[26] & 0xFFFF, OFX=ctrl[24] / 65536, OFY=ctrl[25] / 65536, K=K, count=row['count'])
    # 1. live vs retail re-run
    rp, rres, rcalls = rerun_retail(ramA, ctrl)
    live = [dict(i=p['i'], otz=p['otz'], sx=p['sx'], sy=p['sy'], flag=p['flag']) for p in row['passes']]
    res['rerun_passes_equal'] = rp == live
    if not F:
        res['rerun_result_equal'] = rres[:len(objs)] == row['result'][:len(objs)]
    # 2. per object
    table = []
    for o in objs:
        i = o['index']
        p = live[i] if i < len(live) else None
        branch = classify(p, K) if p else 'beyond count'
        e = dict(obj=i, root=f"{o['root']:08X}", node_base=o['node_base'], nodes=len(o['nodes']),
                 origin=o['origin'], otz=p and p['otz'], sxy=p and (p['sx'], p['sy']),
                 flag=p and f"{p['flag']:08X}", flag_bits=p and flag_names(p['flag']), branch=branch,
                 r=(K // p['otz']) if p and p['otz'] else None,
                 vis_loop=row['vis_after_loop'][i], drawn=row['result'][i])
        e['override'] = bool(e['drawn'] and not e['vis_loop'] and not F)
        meshes = []
        for k, nd in enumerate(o['nodes']):
            mi = mesh_info(ramA, nd)
            gi = o['node_base'] + k
            if mi:
                meshes.append(dict(node=f'{nd:08X}', global_index=gi, flag=row['node_flags'][gi] if gi < len(row['node_flags']) else None,
                                   ot_bias=row['ot_bias'][gi] if gi < len(row['ot_bias']) else None,
                                   mesh=f"{mi['mesh']:08X}", nverts=mi['nverts'], prim_counts=mi['counts'],
                                   box=(mi['box_min'], mi['box_max']), packets=[f'{x:08X}' for x in mi['packets']],
                                   npackets=sum(mi['counts'].values())))
        e['meshes'] = meshes
        table.append(e)
    # 3. linked primitives
    head = row['ot_head']
    linked = walk_ot(ramE, head)
    blocks = []
    for e in table:
        for msh in e['meshes']:
            for b in (0, 1):
                a = int(msh['packets'][b], 16)
                # the block's extent: walk its npackets packets by their tag lengths (prebuilt, contiguous)
                end = a
                for _ in range(msh['npackets']):
                    end += 4 + 4 * (ramE.u32(end) >> 24)
                blocks.append((a, end, e['obj'], msh['global_index'], b))
    blocks.sort()
    import bisect
    starts = [b[0] for b in blocks]
    per = {}
    other = 0
    for a in linked:
        k = bisect.bisect_right(starts, a) - 1
        if k >= 0 and blocks[k][0] <= a < blocks[k][1]:
            _, _, oi, gi, b = blocks[k]
            d = per.setdefault(oi, dict(linked=0, polys=0, dropped=0, clamped=0, on_screen=0, visible=0, band_drop=0, band_vis=0, band_drop_clamped=0, buffers=set(), nodes=set()))
            d['linked'] += 1; d['buffers'].add(b); d['nodes'].add(gi)
            for code, vs in polys_in_packet(ramE, a):
                d['polys'] += 1
                xs = [x for x, _ in vs]; ys = [y for _, y in vs]
                if any(gpu_drops(vs)):
                    d['dropped'] += 1
                if any(abs(x) >= 1023 or abs(y) >= 1023 for x, y in vs):
                    d['clamped'] += 1
                if max(xs) >= 0 and min(xs) < 512 and max(ys) >= 0 and min(ys) < 240:
                    d['on_screen'] += 1
                    if not all(gpu_drops(vs)):           # at least one triangle the GPU draws
                        d['visible'] += 1
                    # the widescreen edge bands: buffer x 0..63 and 448..511
                    if min(xs) < 64 or max(xs) >= 448:
                        if any(gpu_drops(vs)):
                            d['band_drop'] += 1
                            if any(abs(x) >= 1023 or abs(y) >= 1023 for x, y in vs):
                                d['band_drop_clamped'] += 1
                        else:
                            d['band_vis'] += 1
        else:
            other += 1
            # CE shorty_tunnel_clip (2026-11-26): GT3 fans it queued in the primitive buffer (tag 9, code 0x34..0x37)
            if PRIM_BUF <= a < PRIM_BUF + 2 * 0x4B80 and ramE.u32(a) >> 24 == 9 and ramE.u32(a + 4) >> 26 == 0x34 >> 2:
                vs = polys_in_packet(ramE, a)[0][1]
                c = res.setdefault('clip_gt3', dict(linked=0, dropped=0, outside_guard=0, in_bands=0))
                c['linked'] += 1
                c['dropped'] += any(gpu_drops(vs))
                c['outside_guard'] += any(abs(x - res['OFX']) > 488 or abs(y - res['OFY']) > 240 for x, y in vs)
                c['in_bands'] += min(x for x, _ in vs) < 64 or max(x for x, _ in vs) >= 448
    for d in per.values():
        d['buffers'] = sorted(d['buffers']); d['nodes'] = sorted(d['nodes'])
    res['linked_packets_total'] = len(linked)
    res['linked_outside_stage_blocks'] = other
    for e in table:
        e['submitted'] = per.get(e['obj'])
    res['objects'] = table
    return res


if __name__ == '__main__':
    tag = sys.argv[1]
    out = HERE / 'out' / tag
    log = json.loads((out / 'frames.json').read_text())
    rows = [analyse_row(out, r) for r in log['rows']]
    (out / 'analysis.json').write_text(json.dumps(dict(setup={k: v for k, v in log.items() if k != 'rows'}, frames=rows), indent=1) + '\n')
    for r in rows:
        print(f"{r.get('series') or ''} frame {r['frame']}{' FORCED' if r['forced'] is not None else ''} step {r['step']} flag {r['flag_67D8']} "
              f"H {r['H']} OF ({r['OFX']},{r['OFY']}) K {r['K']:#x} rerun passes={r['rerun_passes_equal']} "
              f"result={r.get('rerun_result_equal')} linked {r['linked_packets_total']} (other {r['linked_outside_stage_blocks']})"
              f" band drops {sum((e['submitted'] or {}).get('band_drop', 0) for e in r['objects'])}"
              f" clip GT3 {r.get('clip_gt3')}")
        for e in r['objects']:
            s = e['submitted'] or {}
            print(f"  obj {e['obj']:2d} nodes {e['nodes']:2d} origin {str(e['origin']):22s} otz {str(e['otz']):5s} "
                  f"sxy {str(e['sxy']):13s} {e['branch']:6s} {'/'.join(e['flag_bits'] or []):12s} drawn {e['drawn']}"
                  f"{' OVR' if e['override'] else ''}  polys {s.get('polys', 0):4d} on-screen {s.get('on_screen', 0):4d} "
                  f"dropped {s.get('dropped', 0):3d} clamped {s.get('clamped', 0):3d}")
