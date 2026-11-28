"""Gate for tools/shorty_tunnel_clip.py (Shorty's tunnel with WIDESCREEN, NEW CE CODE 2026-11-26).

Runs the installed assembly (the receipt's pieces at their addresses) in unicorn with tools/gte_flag_model.py executing
every COP2 instruction, beside:
  - the compiled readable reference decomp/stage_overlays/ce/shorty_tunnel_clip.c on the same inputs: packets,
    ordering table, primitive buffer, g_PrimNext and the return value must be identical;
  - the retail renderers 80037C68 / 80037D1C (pinned retail executable) when no primitive needs clipping: identical;
and checks what the clipper queues (inside the guard band, no triangle the GPU would drop), what the caller relies on
(s0..s8 and the stack arguments 0x10/0x14 unchanged), the two hooks, the receipt and the Studio export.
Inputs: random worlds around the camera (near plane, guard band, back faces, seams, a nearly full primitive buffer)
and the real tunnel meshes of the CE RAM dumps (notes/vanilla_stage_render_20261125/runtime/out/ce_ws_on, local only).

    python tools/test_shorty_tunnel_clip.py -v
"""
import glob
import json
import random
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import shorty_tunnel_clip as T
from gte_flag_model import GTEFlag, S16, U32
from test_stage_render_retail import Machine, rand_rotation, RET, SP

ROOT = T.ROOT
H, OFX, OFY = 0x180, 0x100, 0x78
MESH, VERTS, XY, ZS, RECS, PKTS, OT, LIT = (0x80100000, 0x80101000, 0x80103000, 0x80104000, 0x80105000, 0x80108000,
                                           0x80120000, 0x80140000)
OT_SIZE = 0x10000 * 4 // 8 + 16                 # (z + z) >> 3 for SZ up to 0xFFFF, in words
PRIM_NEXT, HALF, PRIM_BUF = 0x80052E10, 0x8005E7C8, 0x80080BA8
REF_BASE = 0x80180000
WS_BYTE = 0x8005495D            # g_Save + 0x91 after the save-block relink (final address)
RETAIL_GT3, RETAIL_GT4 = 0x80037C68, 0x80037D1C
SENTINEL = {n: 0x5A000000 + 0x1111 * i for i, n in enumerate(('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP',
                                                               'GP'))}


def compile_reference():
    """The readable C, compiled as the build would (-ffixed-s0), linked at REF_BASE: (code, {symbol: address})."""
    tc = T.tools()
    T.WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, ld, out = (T.WORK / n for n in ('ref.o', 'ref.elf', 'ref.ld', 'ref.bin'))
    flags = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0', '-O2',
             '-std=gnu11', '-mno-check-zero-division', '-ffreestanding', '-fno-builtin', '-fno-common',
             '-fno-stack-protector', '-fno-unwind-tables', '-fno-asynchronous-unwind-tables',
             '-fno-optimize-sibling-calls', '-ffixed-s0', '-Wall', '-Werror']
    subprocess.run([str(tc['gcc']), *flags, '-c', str(T.REFERENCE), '-o', str(obj)], check=True)
    ld.write_text(f'OUTPUT_ARCH(mips)\nSECTIONS {{\n  .text 0x{REF_BASE:X} : {{ *(.text*) *(.rodata*) }}\n'
                  '  /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .mdebug* .data .bss) }\n}\n')
    subprocess.run([str(tc['ld']), '--no-undefined', '--orphan-handling=error', '-T', str(ld), '-o', str(elf),
                    str(obj)], check=True)
    subprocess.run([str(tc['objcopy']), '-O', 'binary', '-j', '.text', str(elf), str(out)], check=True)
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    sym = {f[-1]: int(f[0], 16) for line in listing.splitlines() if len(f := line.split()) >= 5 and len(f[0]) == 8}
    return out.read_bytes(), sym


RECEIPT = T.receipt()
REF_CODE, REF_SYM = compile_reference()
ASM_SYM = {k: int(v, 16) for k, v in RECEIPT['symbols'].items()}


def gte_for(world):
    g = GTEFlag()
    rot, tr = world['rot'], world['tr']
    for r in range(4):
        g.ctc2(r, (rot[2 * r] & 0xFFFF) | (rot[2 * r + 1] & 0xFFFF) << 16)
    g.ctc2(4, rot[8] & 0xFFFF)
    for i in range(3):
        g.ctc2(5 + i, tr[i])
    g.ctc2(24, world['ofx'] << 16)
    g.ctc2(25, world['ofy'] << 16)
    g.ctc2(26, world['h'])
    return g


def machine(world):
    g = gte_for(world)
    m = Machine(g)
    g.attach(m, 0x801DF000, 0x801E4000)          # the Shorty pieces (.text.d is inside the executable's range)
    g.attach(m, REF_BASE, REF_BASE + len(REF_CODE) + 4)
    for sec, piece in RECEIPT['pieces'].items():
        m.w(int(piece['address'], 16), bytes.fromhex(piece['code']))
    m.w(REF_BASE, REF_CODE)
    verts = world['verts']
    m.w(MESH + 4, struct.pack('<I', VERTS))
    m.w(MESH + 0x94, struct.pack('<i', len(verts)))
    m.w(VERTS, b''.join(struct.pack('<hhhh', *v, 0) for v in verts))
    m.w(XY, b''.join(struct.pack('<I', w) for w in world['xy']))
    m.w(ZS, b''.join(struct.pack('<I', w) for w in world['zs']))
    m.w(RECS, world['recs'])
    m.w(PKTS, world['pkts'])
    m.w(OT, b''.join(struct.pack('<I', w) for w in world['ot']))
    m.w32(PRIM_NEXT, world['prim_next'])
    m.w32(HALF, world['half'])
    return m


REGIONS = ((PKTS, 0x9000), (OT, OT_SIZE * 4), (PRIM_BUF, 0x4B80 * 2 + 0x400), (PRIM_NEXT, 4))


def run(world, entry, quad):
    m = machine(world)
    for n, v in SENTINEL.items():
        m.reg(n, v)
    m.reg('S0', MESH)
    m.w(SP + 0x10, struct.pack('<III', ZS, LIT, OT))
    count = world['count']
    v0 = m.run(entry, (count, PKTS, RECS, XY), limit=40_000_000)
    regs = {n: m.reg(n) for n in SENTINEL}
    return dict(v0=v0, mem=[m.r(a, n) for a, n in REGIONS], regs=regs, stack=m.r(SP + 0x10, 12), m=m)


def project(g, v):
    sx, sy, sz, _ = g.rtps(*v)
    return (sx & 0xFFFF) | (sy & 0xFFFF) << 16, sz


def make_world(rng, quad, mode, count=None):
    """mode 'inside': every vertex in front and inside the guard band; 'tunnel': spread around the camera."""
    rot = [x for row in rand_rotation(rng) for x in row]
    if mode == 'inside':
        tr = [rng.randint(-300, 300), rng.randint(-200, 200), rng.randint(6000, 9000)]
        span = 1400
    else:
        tr = [rng.randint(-600, 600), rng.randint(-600, 600), rng.randint(-1500, 2500)]
        span = rng.choice((1500, 4000, 9000))
    nverts = rng.randint(6, 90)
    verts = [tuple(rng.randint(-span, span) for _ in range(3)) for _ in range(nverts)]
    world = dict(rot=rot, tr=tr, h=H, ofx=OFX, ofy=OFY, verts=verts)
    g = gte_for(world)
    xy, zs = [], []
    for v in verts:
        w, z = project(g, v)
        xy.append(w)
        zs.append(z)
    seams = [rng.randint(-0x8000, 0x7FFF) & 0xFFFF | rng.randint(-0x8000, 0x7FFF) << 16 for _ in range(4)]
    xy += [U32(s) for s in seams]
    zs += [rng.randint(0, 0xFFFF) for _ in range(4)]
    count = count or rng.randint(1, 40)
    recs, pkts = bytearray(), bytearray()
    for i in range(count):
        top = nverts + (4 if mode != 'inside' and rng.random() < 0.08 else 0)
        idx = [rng.randrange(top) for _ in range(4)]
        if rng.random() < 0.1:
            idx[2] = idx[1]                                  # a degenerate one now and then
        w0 = idx[0] | idx[1] << 8 | idx[2] << 16 | idx[3] << 24
        recs += struct.pack('<I', w0) + bytes(rng.randrange(256) for _ in range((32 if quad else 24) - 4))
        nv = 4 if quad else 3
        code = (0x3C if quad else 0x34) | rng.randrange(4)
        words = [(12 if quad else 9) << 24 | 0xFFFFFF]
        for k in range(nv):
            col = rng.randrange(1 << 24) | (code << 24 if k == 0 else 0)
            uv = rng.randrange(1 << 16) | (rng.randrange(1 << 16) << 16 if k in (0, 1) else 0)
            words += [col, rng.randrange(1 << 32), uv]
        pkts += struct.pack(f'<{len(words)}I', *words)
    ot = [rng.randrange(1 << 24) for _ in range(OT_SIZE)]
    half = rng.randrange(2)
    limit = PRIM_BUF + 0x4B80 * (2 if half else 1)
    prim_next = rng.choice((PRIM_BUF + rng.randrange(0, 0x4000, 4), limit - rng.randrange(0, 600, 4)))
    world.update(xy=xy, zs=zs, recs=bytes(recs), pkts=bytes(pkts), ot=ot, half=half, prim_next=prim_next, count=count)
    return world


def queued(result, world):
    """The GT3 packets the clipper appended to the primitive buffer: [(tag, words)]."""
    m = result['m']
    start, end = world['prim_next'], m.r32(PRIM_NEXT)
    return [struct.unpack('<10I', m.r(a, 40)) for a in range(start, end, 40)]


class Equivalence(unittest.TestCase):
    def check_world(self, world, quad):
        asm = run(world, ASM_SYM['CE_ShortyClipGT4' if quad else 'CE_ShortyClipGT3'], quad)
        ref = run(world, REF_SYM['CE_ShortyClipGT4' if quad else 'CE_ShortyClipGT3'], quad)
        self.assertEqual(asm['v0'], ref['v0'])
        self.assertEqual(asm['v0'], PKTS + world['count'] * (52 if quad else 40))
        for (a, n), x, y in zip(REGIONS, asm['mem'], ref['mem']):
            if x != y:
                i = next(i for i in range(n) if x[i] != y[i])
                self.fail(f'{a + i:08X}: asm {x[i & ~3:(i & ~3) + 4].hex()} reference {y[i & ~3:(i & ~3) + 4].hex()}')
        for r in (asm, ref):
            self.assertEqual(r['regs'], {**SENTINEL, 'S0': MESH})
            self.assertEqual(r['stack'], struct.pack('<III', ZS, LIT, OT))
        for words in queued(asm, world):
            self.assertEqual(words[0] >> 24, 9)
            self.assertEqual(words[1] >> 26, 0x34 >> 2)
            pts = [(S16(words[k]), S16(words[k] >> 16)) for k in (2, 5, 8)]
            for x, y in pts:                            # the guard band, give or take the rounding of model
                self.assertLessEqual(abs(x - OFX), 488, pts)    # coordinates near the near plane (a few pixels)
                self.assertLessEqual(abs(y - OFY), 240, pts)
            self.assertLess(max(x for x, _ in pts) - min(x for x, _ in pts), 1024)
            self.assertLess(max(y for _, y in pts) - min(y for _, y in pts), 512)
        return asm

    def test_random_worlds(self):
        rng = random.Random(20261126)
        clipped = 0
        for case in range(60):
            quad = case % 2
            world = make_world(rng, quad, 'tunnel')
            with self.subTest(case=case, quad=quad):
                asm = self.check_world(world, quad)
                clipped += len(queued(asm, world))
        self.assertGreater(clipped, 50)                    # the clipping path was exercised

    def test_fast_path_is_retail(self):
        rng = random.Random(5)
        for case in range(16):
            quad = case % 2
            world = make_world(rng, quad, 'inside')
            asm = self.check_world(world, quad)
            retail = run(world, RETAIL_GT4 if quad else RETAIL_GT3, quad)
            self.assertEqual(asm['mem'], retail['mem'], case)
            self.assertEqual(asm['v0'], retail['v0'])

    def test_full_buffer_queues_nothing(self):
        rng = random.Random(9)
        for case in range(6):
            world = make_world(rng, 1, 'tunnel', count=30)
            world['half'] = 0
            world['prim_next'] = PRIM_BUF + 0x4B80 - 276       # less than seven triangles of room
            asm = self.check_world(world, 1)
            self.assertEqual(queued(asm, world), [])


def ram_meshes():
    """Real tunnel meshes: (frame, object, world-like dict) from the CE RAM dumps (after the frame's draw)."""
    rams = sorted(glob.glob(str(ROOT / 'notes/vanilla_stage_render_20261125/runtime/out/ce_ws_on/*/*_E.ram')))
    sys.path.insert(0, str(ROOT / 'notes/vanilla_stage_render_20261125/runtime'))
    import stage_ram as S
    S.SO_ADDR = 0x8008B768
    out = []
    for path in rams[::3]:
        ram = S.Ram(Path(path).read_bytes())
        st, objs = S.stage_objects(ram)
        if ram.u8(st) != 5:
            continue
        for o in objs[:8]:
            node = o['root']
            info = S.mesh_info(ram, node)
            if not info or not ({26, 27} & set(info['counts'])):
                continue
            rot, tr = ram.matrix(node + 0x6C)
            mesh = info['mesh']
            verts = [(ram.s16(ram.u32(mesh + 4) + 8 * i), ram.s16(ram.u32(mesh + 4) + 8 * i + 2),
                      ram.s16(ram.u32(mesh + 4) + 8 * i + 4)) for i in range(info['nverts'])]
            pk = info['packets'][0]
            c26 = info['counts'].get(26, 0)
            for k, quad, size, rec in ((26, 0, 40, 24), (27, 1, 52, 32)):
                n = info['counts'].get(k, 0)
                if not n:
                    continue
                first = pk + (0 if k == 26 else c26 * 40)
                recs = bytes(ram.u8(ram.u32(mesh + 0x14 + 4 * k) + i) for i in range(n * rec))
                pkts = bytes(ram.u8(first + i) for i in range(n * size))
                out.append((Path(path).name, o['index'], quad,
                            dict(rot=[x for row in rot for x in row], tr=tr, h=H, ofx=OFX, ofy=OFY, verts=verts,
                                 recs=recs, pkts=pkts, count=n)))
    return out


class RecordedTunnel(unittest.TestCase):
    def test_tunnel_meshes_from_the_ce_dumps(self):
        meshes = ram_meshes()
        if not meshes:
            self.skipTest('no CE RAM dumps (local trace output)')
        clipped = 0
        rng = random.Random(1)
        for name, obj, quad, world in meshes:
            g = gte_for(world)
            xy, zs = zip(*(project(g, v) for v in world['verts']))
            world.update(xy=list(xy) + [0] * 4, zs=list(zs) + [0] * 4, ot=[0] * OT_SIZE, half=0,
                         prim_next=PRIM_BUF + rng.randrange(0, 0x1000, 4))
            with self.subTest(frame=name, object=obj, quad=quad):
                asm = Equivalence.check_world(self, world, quad)
                clipped += len(queued(asm, world))
        self.assertGreater(clipped, 0, 'no recorded primitive needed clipping')


class Hooks(unittest.TestCase):
    def run_hook(self, entry, ws):
        m = machine(make_world(random.Random(2), 0, 'inside', count=1))
        m.w(0x800299F4, struct.pack('<II', RETAIL_GT3, RETAIL_GT4))
        m.w(WS_BYTE, bytes(((0x80 if ws else 0) | 0x35,)))
        m.w(0x8004F6E1, bytes(((0 if ws else 0x80) | 0x35,)))    # the Studio alias the relink leaves alone
        seen = []
        m.stub(0x80022D48, lambda mm: seen.append([mm.reg(n) for n in ('A0', 'A1', 'A2', 'A3', 'RA')]))
        m.run(entry, (0x11, 0x22, 0x33, 0x44))
        return struct.unpack('<II', m.r(0x800299F4, 8)), seen

    def test_begin(self):
        table, seen = self.run_hook(ASM_SYM['CE_ShortyClipBegin'], True)
        self.assertEqual(table, (ASM_SYM['CE_ShortyClipGT3'], ASM_SYM['CE_ShortyClipGT4']))
        self.assertEqual(seen, [[0x11, 0x22, 0x33, 0x44, RET]])
        table, seen = self.run_hook(ASM_SYM['CE_ShortyClipBegin'], False)
        self.assertEqual(table, (RETAIL_GT3, RETAIL_GT4))
        self.assertEqual(seen, [[0x11, 0x22, 0x33, 0x44, RET]])

    def test_end(self):
        m = machine(make_world(random.Random(3), 0, 'inside', count=1))
        m.w(0x800299F4, struct.pack('<II', ASM_SYM['CE_ShortyClipGT3'], ASM_SYM['CE_ShortyClipGT4']))
        m.run(ASM_SYM['CE_ShortyClipEnd'])
        self.assertEqual(struct.unpack('<II', m.r(0x800299F4, 8)), (RETAIL_GT3, RETAIL_GT4))


class Receipt(unittest.TestCase):
    def test_receipt_matches_the_source(self):
        T.receipt()

    def test_widescreen_byte_is_the_relinked_save_flag(self):
        import save_block
        g_save = next(s for s in save_block.INSTANCES if s.name == 'g_Save')
        self.assertEqual(g_save.new + 0x91, WS_BYTE)
        self.assertEqual(save_block.VERSION_AT, 0x91)

    def test_hook_sites_are_retail(self):
        import stage_speed as SS
        overlay = SS.overlay(242)
        for address, (retail, name, why) in T.SITES.items():
            self.assertEqual(overlay[address - SS.BASE:address - SS.BASE + 4], retail, why)

    def test_studio_holds_the_receipt(self):
        import ce_ghidra as g
        if not g.MANIFEST.exists():
            self.skipTest('no Studio manifest in this checkout')
        self.assertEqual(T.plan().changes, {}, 'run tools/shorty_tunnel_clip.py --offline (or --apply) and export')


if __name__ == '__main__':
    unittest.main()
