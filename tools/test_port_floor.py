"""The BAG1 ports' floor clipper (decomp/ports/bag1_floor.c, bag1_floor_glue.S; NEW CE test, 2026-11-27).

User (2026-11-27): "Fix what's not covered" -- the black wedge at the bottom of the picture on Heat (1G)'s stage when a
camera sits just above the floor. Runs Heat (1G)'s own floor routine (prelink BUST2.BIN row 230, 801E2984) in unicorn
with the GTE model (RTPT and NCDS added here), the view built by the game's Camera_LookAt / Camera_BuildView from an
eye and a target, and the Game Flow Extension image the build links (BAG2_build/generated/game_flow_extension/
ext_prelink, written by `game_flow_extension.py map-workspace` or any extension build):

  - Floor_Hook writes `jal GFX_ENTRY(GFX_E_FLOOR)` at routine + 0x14C only on a ported stage and only over BAG1's
    untouched bytes, each variant with its own entry and nothing else written; a non-port stage and Strike (1G)'s
    overlay are left alone;
  - at a low eye (y 30, BAG1_STAGE_DRAW.md: the wedge shows at eye y 29..263 on Heat (1G), below ~60 on the 640-pitch
    floors) BAG1's routine leaves the bottom of the picture uncovered, in each variant (Heat, Shorty, Kitty-N (1G)); with the hook every cell of the picture below the floor's horizon is covered, and every cell
    BAG1 covered stays covered;
  - at an ordinary eye the hooked routine covers what BAG1 covers, and the instruction count grows by a bounded amount.

Coverage: every queued polygon (BAG1's FT4 packets as linked; the clipper's FT3 fans) is rasterised on cell centres
of an 8 x 8 grid over the 512 x 240 picture.
"""
import re
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths                                        # noqa: E402
import stage_overlay_limit as S                        # noqa: E402
from test_bag1_view_matrix import GTEx, Machine, CAMERA_LOOKAT, CAMERA_BUILDVIEW, STAGE   # noqa: E402
from unicorn import UC_HOOK_CODE                       # noqa: E402
import unicorn.mips_const as R                         # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
EXT = ROOT / 'BAG2_build/generated/game_flow_extension/ext_prelink'
HEAT1_ROW, HEAT1_FLOOR = 230, 0x801E2984
GFX_BASE, FLOOR_ENTRY = 0x801FA000, 0x801FA030
PACKETS, OT_BASE = 0x80100000, 0x80140000
PRIM_NEXT, PRIM_BUFFER = 0x80052E10, 0x80080BA8
# (row, routine, packet pointer, packet bytes per buffer, the store that links a tile's packet into the OT, hook entry)
STAGES = {'Heat (1G)': (230, 0x801E2984, 0x801E6940, 16000, 0x801E2C0C, 0x801FA030),        # variant A
          'Shorty (1G)': (599, 0x801E1AE8, 0x801E4FB4, 16000, 0x801E1D58, 0x801FA038),      # variant B
          'Kitty-N (1G)': (615, 0x801E19E8, 0x801E4BC0, 11520, 0x801E1C80, 0x801FA040)}     # variant C
OFX, OFY, H = 256, 120, 384
CELL = 8


class FloorGTE(GTEx):
    def command(self, word):
        op = word & 0x3F
        if op == 0x30:                                  # RTPT: RTPS on V0, V1, V2
            v, vz = list(self.v), list(self.vz)
            for i in range(3):
                self.v[0], self.v[1], self.vz[0] = v[2 * i], v[2 * i + 1], vz[i]
                super().command((word & ~0x3F) | 0x01)
            self.v, self.vz = v, vz
            return
        if op == 0x13:                                  # NCDS: lighting is not what this test measures
            self.rgb = self.rgb[1:] + [self.d[6]]
            self.ops.append(('NCDS', 0, 0))
            return
        return super().command(word)


def stage_body(archive, row):
    toc = S.table(archive)
    off, size = toc[row]
    kids = S.table(archive[off:off + size])
    dbi = archive[off + kids[0][0]:off + kids[0][0] + kids[0][1]]
    return dbi[12:12 + struct.unpack_from('<I', dbi, 4)[0]]


def symbols():
    text = (EXT / 'gfx.map').read_text()
    return {m[2]: int(m[1], 16) for m in re.finditer(r'^\s+0x([0-9a-f]{8})\s+(Floor_\w+)\s*$', text, re.M)}


def inside(px, py, poly):
    """Point in a convex polygon given in either winding."""
    sign = 0
    for i in range(len(poly)):
        (x0, y0), (x1, y1) = poly[i], poly[(i + 1) % len(poly)]
        c = (x1 - x0) * (py - y0) - (y1 - y0) * (px - x0)
        if c:
            if sign and (c > 0) != (sign > 0):
                return False
            sign = c
    return True


def xy(w):
    return ((w & 0xFFFF) ^ 0x8000) - 0x8000, ((w >> 16) ^ 0x8000) - 0x8000


class PortFloorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not (EXT / 'gfx.bin').exists():
            raise unittest.SkipTest('no extension link: run python tools/game_flow_extension.py map-workspace')
        cls.archive = (ce_paths.CANDIDATE / 'prelink/BUST2.BIN').read_bytes()
        import game_flow_extension
        if not game_flow_extension.present(cls.archive):
            raise unittest.SkipTest('this build carries no Game Flow Extension (no floor clipper)')
        cls.exe = (ce_paths.CANDIDATE / 'prelink/SLUS_011.59').read_bytes()
        cls.ext = (EXT / 'gfx.bin').read_bytes()
        cls.sym = symbols()
        cls.heat = stage_body(cls.archive, HEAT1_ROW)

    def machine(self, body=None):
        m = Machine(self.exe, [(S.STAGE_BASE, self.heat if body is None else body), (GFX_BASE, self.ext)])
        m.gte = FloorGTE()
        m.put(0x8004B60C, 0x03E00008, 0)               # FlushCache: a BIOS call; nothing to flush here
        m.put(0x80052F44, 0x801DB6B8)                   # g_StagePreDraw[0]: a ported stage
        # Camera_BuildView inputs as tools/test_bag1_view_matrix.py
        m.put(0x8008A2C8, STAGE)
        m.w(STAGE, bytes([13]))
        m.w(STAGE + 0x34, m.r(0x80052000, 32))
        m.put(0x8005E4CC, 2)
        m.w(0x8005E3E8, b'\0\0\0\0')
        m.put(0x8005E548, 0)
        m.put(0x8005E4C0, 0)
        m.w(0x8005E4C4, b'\0')
        m.w(0x8005FC36, b'\0\0')
        m.w(0x8005FC68, b'\0\0')
        return m

    def run_to(self, m, entry, *args, count=3_000_000, counter=None):
        for i, v in enumerate(args):
            m.gpr(4 + i, v)
        m.gpr(29, 0x801FF000)
        m.gpr(31, 0x80000100)
        m.u.emu_start(entry, 0x80000100, count=count)
        self.assertEqual(m.u.reg_read(R.UC_MIPS_REG_PC), 0x80000100, f'{entry:08X} did not return')

    def draw(self, eye, target, hook, stage='Heat (1G)'):
        row, routine, packet_ptr, per_buffer, link, entry = STAGES[stage]
        m = self.machine(stage_body(self.archive, row))
        m.put(0x8005E538, *eye)
        m.put(0x8005E4A8, *target)
        m.put(0x8005E560, 0)
        m.call(CAMERA_LOOKAT, 0x8005E4A8)
        m.call(CAMERA_BUILDVIEW)
        g = m.gte
        g.ctc2(24, OFX << 16)
        g.ctc2(25, OFY << 16)
        g.ctc2(26, H)
        if hook:
            self.run_to(m, self.sym['Floor_Hook'])
        site = struct.unpack('<I', m.r(routine + 0x14C, 4))[0]
        # packets: 2 buffers of rows x tiles x 40 bytes, POLY_FT4 code, ordering depth 50
        m.put(packet_ptr, PACKETS)
        pkt = bytearray(2 * per_buffer)
        for o in range(0, len(pkt), 40):
            pkt[o + 7] = 0x2C
            struct.pack_into('<H', pkt, o + 0x1E, 50)
        m.w(PACKETS, pkt)
        m.put(0x8006EE90, 0)                            # g_DisplayBuffer
        m.put(0x8006EE88, OT_BASE)                      # g_OrderingTable
        m.w(OT_BASE, bytes(0x4000))
        m.put(0x8005E7C8, 0)                            # g_FrameParity
        m.put(PRIM_NEXT, PRIM_BUFFER)
        linked, steps = [], [0]
        reg = 5 if stage == 'Shorty (1G)' else 6           # the packet register (a1 in variant B, a2 otherwise)
        m.u.hook_add(UC_HOOK_CODE, lambda u, a, s, _: linked.append(m.gpr(reg)), begin=link, end=link)
        m.u.hook_add(UC_HOOK_CODE, lambda u, a, s, _: steps.__setitem__(0, steps[0] + 1))
        m.gpr(2, 0)
        self.run_to(m, routine)
        polys = []
        for p in linked:
            w = struct.unpack('<9I', m.r(p, 36))
            a, b, c, d = xy(w[2]), xy(w[4]), xy(w[6]), xy(w[8])
            polys.append([a, b, d, c])                  # FT4 vertex order 0 1 3 2 around the quad
        end = struct.unpack('<I', m.r(PRIM_NEXT, 4))[0]
        fans = (end - PRIM_BUFFER) // 32
        for i in range(fans):
            w = struct.unpack('<8I', m.r(PRIM_BUFFER + 32 * i, 32))
            polys.append([xy(w[2]), xy(w[4]), xy(w[6])])
        cover = set()
        for poly in polys:
            xs, ys = [x for x, _ in poly], [y for _, y in poly]
            for cy in range(max(0, min(ys) // CELL), min(240 // CELL, max(ys) // CELL + 1)):
                for cx in range(max(0, min(xs) // CELL), min(512 // CELL, max(xs) // CELL + 1)):
                    if inside(cx * CELL + CELL // 2, cy * CELL + CELL // 2, poly):
                        cover.add((cx, cy))
        return dict(site=site, tiles=len(linked), fans=fans, cover=cover, steps=steps[0])

    def test_hook_only_on_ported_stages_over_bag1_bytes(self):
        m = self.machine()
        self.run_to(m, self.sym['Floor_Hook'])
        self.assertEqual(struct.unpack('<I', m.r(HEAT1_FLOOR + 0x14C, 4))[0], 0x0C000000 | (FLOOR_ENTRY >> 2) & 0x3FFFFFF)
        self.assertEqual(struct.unpack('<I', m.r(HEAT1_FLOOR + 0x150, 4))[0], 0)
        m = self.machine()
        m.put(0x80052F44, 0x801DC000)                   # not a ported stage
        self.run_to(m, self.sym['Floor_Hook'])
        self.assertEqual(struct.unpack('<I', m.r(HEAT1_FLOOR + 0x14C, 4))[0], 0x8D020150)
        for name, (row, routine, _, _, _, entry) in STAGES.items():   # each variant gets its own entry
            body = stage_body(self.archive, row)
            m = self.machine(body)
            self.run_to(m, self.sym['Floor_Hook'])
            site = routine - S.STAGE_BASE + 0x14C
            self.assertEqual(struct.unpack('<I', m.r(routine + 0x14C, 4))[0], 0x0C000000 | (entry >> 2) & 0x3FFFFFF, name)
            after = bytearray(m.r(S.STAGE_BASE, len(body)))
            after[site:site + 4] = body[site:site + 4]
            self.assertEqual(bytes(after), body, f'{name}: only the depth test changes')
        strike = stage_body(self.archive, 152)          # Strike (1G): no BAG1 floor routine, nothing is written
        m = self.machine(strike)
        self.run_to(m, self.sym['Floor_Hook'])
        self.assertEqual(m.r(S.STAGE_BASE, len(strike)), strike)

    def test_low_eye_wedge_is_covered(self):
        for stage in STAGES:
            with self.subTest(stage=stage):
                self.low_eye(stage)

    def low_eye(self, stage):
        eye, target = (0, 30, -3000), (0, 30, 0)          # Shorty / Kitty-N's 640 pitch: covered by BAG1 above ~60
        bag1, ce = self.draw(eye, target, False, stage), self.draw(eye, target, True, stage)
        self.assertNotEqual(bag1['site'] >> 26, 3)       # BAG1's own depth test, not a jal
        bottom = {(cx, 240 // CELL - 1) for cx in range(512 // CELL)}
        print(f"\n{stage} low eye: BAG1 {bag1['tiles']} tiles, {len(bag1['cover'])} cells, bottom row "
              f"{len(bottom & bag1['cover'])}/{len(bottom)}; CE {ce['tiles']} tiles + {ce['fans']} fans, "
              f"{len(ce['cover'])} cells, bottom row {len(bottom & ce['cover'])}/{len(bottom)}; "
              f"instructions {bag1['steps']} -> {ce['steps']}")
        self.assertLess(len(bottom & bag1['cover']), len(bottom), 'BAG1 should show the wedge at this eye')
        self.assertEqual(bottom & ce['cover'], bottom)
        self.assertLessEqual(bag1['cover'], ce['cover'])
        rows = {cy for _, cy in ce['cover']}            # below the horizon every cell is floor
        top = min(rows)
        missing = {(cx, cy) for cy in range(top + 1, 240 // CELL) for cx in range(512 // CELL)} - ce['cover']
        self.assertFalse(missing, f'{len(missing)} cells below the horizon uncovered: {sorted(missing)[:12]}')

    def test_ordinary_eye_unchanged_cover(self):
        for stage in STAGES:
            with self.subTest(stage=stage):
                self.ordinary_eye(stage)

    def ordinary_eye(self, stage):
        eye, target = (0, 1400, -5200), (0, 500, 0)
        bag1, ce = self.draw(eye, target, False, stage), self.draw(eye, target, True, stage)
        print(f"\n{stage} ordinary eye: BAG1 {bag1['tiles']} tiles, {len(bag1['cover'])} cells; CE {ce['tiles']} tiles + "
              f"{ce['fans']} fans, {len(ce['cover'])} cells; instructions {bag1['steps']} -> {ce['steps']}")
        self.assertGreater(bag1['tiles'], 100)
        self.assertLessEqual(bag1['cover'], ce['cover'])
        # the bound of this shot as measured 2026-11-27 (unicorn instructions, not cycles; the frame cost is measured
        # in the emulator, notes/bag1_floor_analysis_20261127/FLOOR_CLIPPER.md)
        self.assertLess(ce['steps'] - bag1['steps'], 30000)


if __name__ == '__main__':
    unittest.main()
