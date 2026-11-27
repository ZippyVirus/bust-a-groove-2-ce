"""BAG1's view matrix vs the ported stages' camera path (notes/bag1_floor_analysis_20261127/BAG1_CAMERA.md 1d, 2,
section 3 item 8). Verify only: for every frame of the 21 shared BAG1 camera paths (G_COMM_E.DFS child 0), plain and
P2-mirrored (x negated, as the path player does), both games' own MIPS runs in unicorn with the GTE model:

- BAG1 USA (SCUS_942.63): eye 80061418, target 80061398, roll 80061438 -> 80016C1C (angles from the target) and
  80016CD4 (RotMatrix, RotMatrixZ(roll), t = R * -eye, x row and t.x * 0x199A/0x1000) -> view matrix 800613B8.
- CE port: Frida's stage overlay from the candidate BUST2.BIN runs camera.c FridaCamera_Angle (the shared
  Bag1Camera_CopyPose into 8005E538 / 8005E4A8 / 8005E560, then BAG2 Camera_LookAt 80017998), then BAG2
  Camera_BuildView 80017A50 from the candidate prelink SLUS_011.59 (the director's 80016CD4 call is relocated to it,
  tools/frida_camera.py) -> world-screen matrix 8005E4D0. Camera_BuildView's other inputs hold their ported-stage
  values: no native z offset (8005E548) or extra roll (8005E4C0), not stage kind 11, mode 8005E4CC = 2, so its stage
  root concatenation runs with the identity root that Match_ReplayReset (80031D8C) copies to stage+0x34 (only
  native stage overlays, rows 234..244, move it via 8002F0BC).

Both matrices are compared element by element (rotation s16 x 9, translation s32 x 3, aspect applied in both).
The GTE model (tools/gte_model.py) gains MVMVA here (RT matrix only) for ApplyMatrixLV / CompMatrix.
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
from bag2font import children
from gte_model import GTE
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as R

ROOT = Path(__file__).resolve().parents[1]
RET, PAD = 0x80000100, 0x1F800000
BAG1_EYE, BAG1_TARGET, BAG1_ROLL, BAG1_VIEW = 0x80061418, 0x80061398, 0x80061438, 0x800613B8
BAG1_ANGLE, BAG1_MATRIX = 0x80016C1C, 0x80016CD4
FRIDA_BASE, FRIDA_ANGLE = 0x801DB1B8, 0x801DF800            # as tools/test_stage_actor_scale.py
FRIDA_EYE, FRIDA_TARGET, FRIDA_ROLL = 0x801DE10C, 0x801DE08C, 0x801DE12C
CAMERA_LOOKAT, CAMERA_BUILDVIEW, BAG2_VIEW = 0x80017998, 0x80017A50, 0x8005E4D0
STAGE = 0x80180000                                           # fake g_StageObject for Camera_BuildView
BRANCH = lambda w: (w >> 26) in (1, 2, 3, 4, 5, 6, 7) or ((w >> 26) == 0 and (w & 63) in (8, 9))


class GTEx(GTE):
    """gte_model.GTE plus MVMVA with the rotation matrix (the only form ApplyMatrixLV/CompMatrix use)."""

    def command(self, word):
        if word & 0x3F != 0x12:
            return super().command(word)
        sf, mx, v, cv, lm = (word >> 19) & 1, (word >> 17) & 3, (word >> 15) & 3, (word >> 13) & 3, (word >> 10) & 1
        if mx != 0 or cv == 2:
            raise NotImplementedError(f'MVMVA {word:08X} not modelled')
        vec = [(self.v[0], self.v[1], self.vz[0]), (self.v[2], self.v[3], self.vz[1]),
               (self.v[4], self.v[5], self.vz[2]), tuple(self.ir[1:4])][v]
        sx = lambda w: ((w & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000
        add = [[sx(self.c[5]), sx(self.c[6]), sx(self.c[7])], [sx(self.c[13]), sx(self.c[14]), sx(self.c[15])],
               None, [0, 0, 0]][cv]
        r = self.rot
        self._set([(add[i] << 12) + r[3 * i] * vec[0] + r[3 * i + 1] * vec[1] + r[3 * i + 2] * vec[2]
                   for i in range(3)], sf, lm)
        self.ops.append(('MVMVA', sf, lm))


class Machine:
    """A PS-X EXE in unicorn (kseg0 RAM at 0, scratchpad) with every COP2 instruction executed on GTEx."""

    def __init__(self, exe, extra=()):
        load, size = struct.unpack_from('<II', exe, 0x18)
        u = self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        u.mem_map(PAD, 0x1000)
        images = [(load, exe[0x800:0x800 + size])] + list(extra)
        for at, body in images:
            u.mem_write(at & 0x1FFFFFFF, body)
        self.gte = GTEx()
        for at, body in images:
            for off in range(0, len(body) - 3, 4):
                w = struct.unpack_from('<I', body, off)[0]
                if (w >> 26) in (0x12, 0x32, 0x3A):
                    u.hook_add(UC_HOOK_CODE, self._cop2, begin=at + off, end=at + off)

    def _cop2(self, u, address, size, _):
        g, w = self.gte, struct.unpack('<I', self.r(address, 4))[0]
        if BRANCH(struct.unpack('<I', self.r(address - 4, 4))[0]):
            raise AssertionError(f'{address:08X}: COP2 in a delay slot is not modelled')
        op = w >> 26
        if op == 0x12:
            rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            if rs & 0x10:
                g.command(w & 0x1FFFFFF)
            elif rs == 0:
                self.gpr(rt, g.mfc2(rd))
            elif rs == 2:
                self.gpr(rt, g.cfc2(rd))
            elif rs == 4:
                g.mtc2(rd, self.gpr(rt))
            elif rs == 6:
                g.ctc2(rd, self.gpr(rt))
            else:
                raise NotImplementedError(f'{address:08X}: {w:08X}')
        else:
            a = (self.gpr((w >> 21) & 31) + (((w & 0xFFFF) ^ 0x8000) - 0x8000)) & 0xFFFFFFFF
            if op == 0x32:
                g.mtc2((w >> 16) & 31, struct.unpack('<I', self.r(a, 4))[0])
            else:
                self.w(a, struct.pack('<I', g.mfc2((w >> 16) & 31)))
        u.reg_write(R.UC_MIPS_REG_PC, address + 4)

    def gpr(self, i, v=None):
        if v is None:
            return 0 if i == 0 else self.u.reg_read(R.UC_MIPS_REG_0 + i)
        if i:
            self.u.reg_write(R.UC_MIPS_REG_0 + i, v & 0xFFFFFFFF)

    @staticmethod
    def _phys(a):
        return a if PAD <= a < PAD + 0x1000 else a & 0x1FFFFFFF

    def w(self, a, data):
        self.u.mem_write(self._phys(a), bytes(data))

    def r(self, a, n):
        return bytes(self.u.mem_read(self._phys(a), n))

    def put(self, a, *words):
        self.w(a, struct.pack(f'<{len(words)}I', *(x & 0xFFFFFFFF for x in words)))

    def call(self, entry, *args):
        for i, v in enumerate(args):
            self.gpr(4 + i, v)
        self.gpr(29, 0x801FF000)
        self.gpr(31, RET)
        self.u.emu_start(entry, RET, count=200_000)
        pc = self.u.reg_read(R.UC_MIPS_REG_PC)
        assert pc == RET, f'{entry:08X} stopped at {pc:08X}'

    def matrix(self, a):
        """(9 rotation s16, 3 translation s32)."""
        b = self.r(a, 32)
        return struct.unpack_from('<9h', b, 0) + struct.unpack_from('<3i', b, 0x14)


def path_frames(path):
    """(eye, target, roll) per frame of a BAG1 camera path (BAG1 80016EA8; BAG1_CAMERA.md 1a)."""
    frames, header = struct.unpack_from('<HH', path)
    kind = header >> 14
    fixed = None if kind & 1 else struct.unpack_from('<3h', path, 4)
    start, stride = (4 if kind & 1 else 10), (6, 12, 8, 14)[kind]
    out = []
    for f in range(frames):
        v = struct.unpack_from(f'<{stride // 2}h', path, start + f * stride)
        eye, rest = v[:3], v[3:]
        target = tuple(rest[:3]) if kind & 1 else fixed
        roll = rest[3] if kind == 3 else rest[0] if kind == 2 else 0
        out.append((eye, target, roll))
    return kind, out


class Bag1ViewMatrixTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from build_frida_stage import clip_list
        cls.paths = clip_list(children((ROOT / 'extracted/BAG1_USA/DFS1/G_COMM_E.DFS').read_bytes())[0])
        cls.bag1 = Machine((ROOT / 'extracted/BAG1_USA/SCUS_942.63').read_bytes())
        game = children((ce_paths.CANDIDATE / 'prelink/BUST2.BIN').read_bytes())
        frida = children(game[41])[0][12:]
        bag2 = cls.bag2 = Machine((ce_paths.CANDIDATE / 'prelink/SLUS_011.59').read_bytes(), [(FRIDA_BASE, frida)])
        # Camera_BuildView inputs on a ported stage (see the module docstring).
        bag2.put(0x8008A2C8, STAGE)
        bag2.w(STAGE, bytes([13]))
        bag2.w(STAGE + 0x34, bag2.r(0x80052000, 32))
        assert bag2.matrix(STAGE + 0x34) == (4096, 0, 0, 0, 4096, 0, 0, 0, 4096, 0, 0, 0)
        bag2.put(0x8005E4CC, 2)
        bag2.w(0x8005E3E8, b'\0\0\0\0')
        bag2.put(0x8005E548, 0)
        bag2.put(0x8005E4C0, 0)
        bag2.w(0x8005E4C4, b'\0')
        bag2.w(0x8005FC36, b'\0\0')
        bag2.w(0x8005FC68, b'\0\0')

    def views(self, eye, target, roll):
        a, b = self.bag1, self.bag2
        a.put(BAG1_EYE, *eye)
        a.put(BAG1_TARGET, *target)
        a.put(BAG1_ROLL, roll)
        a.call(BAG1_ANGLE, BAG1_TARGET)
        a.call(BAG1_MATRIX)
        # The candidate's compiled FridaCamera_Angle, for the record: a candidate built before 1fe23a85 still raises
        # eye Y to 128 there (the removed BAG1_CAMERA_MIN_Y clamp, deviation 1).
        b.put(FRIDA_EYE, *eye)
        b.put(FRIDA_TARGET, *target)
        b.put(FRIDA_ROLL, roll)
        b.call(FRIDA_ANGLE)
        compiled = b.r(0x8005E538, 12), b.r(0x8005E4A8, 12), b.r(0x8005E560, 4)
        # The pose copy as decomp/frida_stage/readable/bag1_camera_pose.h has it now (no clamp), then the same
        # Camera_LookAt FridaCamera_Angle tail-calls.
        b.put(0x8005E538, *eye)
        b.put(0x8005E4A8, *target)
        b.put(0x8005E560, roll)
        source = b.r(0x8005E538, 12), b.r(0x8005E4A8, 12), b.r(0x8005E560, 4)
        b.call(CAMERA_LOOKAT, 0x8005E4A8)
        b.call(CAMERA_BUILDVIEW)
        return a.matrix(BAG1_VIEW), b.matrix(BAG2_VIEW), a.r(0x80061410, 6), b.r(0x8005E530, 6), compiled != source

    def test_port_view_matrix_equals_bag1_on_every_shared_path_frame(self):
        self.assertEqual(len(self.paths), 21)
        report, failures, total, clamped = [], [], 0, 0
        for n, path in enumerate(self.paths):
            kind, frames = path_frames(path)
            worst, flips, unequal, angles = 0, 0, 0, 0
            rolls = [r for _, _, r in frames]
            for eye, target, roll in frames:
                for mirror in (1, -1):        # the path player's P2 mirror negates eye.x and target.x, not roll
                    e = (mirror * eye[0], eye[1], eye[2])
                    t = (mirror * target[0], target[1], target[2])
                    one, two, ang1, ang2, stale = self.views(e, t, roll)
                    total += 1
                    clamped += stale
                    angles += ang1 != ang2
                    d = [abs(x - y) for x, y in zip(one, two)]
                    worst = max(worst, max(d))
                    flips += any(x * y < 0 and min(abs(x), abs(y)) > 64 for x, y in zip(one, two))
                    if one != two:
                        unequal += 1
                        if len(failures) < 5:
                            failures.append((n, kind, e, t, roll, one, two))
            report.append(f'path {n:2} kind {kind} frames {len(frames):3} roll {min(rolls):6}..{max(rolls):6}: '
                          f'max |diff| {worst}, sign flips {flips}, unequal {unequal}, angle words differ {angles}')
        print('\n' + '\n'.join(report) + f'\n{total} matrices compared' +
              (f"; the candidate's compiled pose copy differs from bag1_camera_pose.h on {clamped} frames "
               '(eye Y clamp still built in)' if clamped else ''))
        self.assertFalse(failures, '\n'.join(f'path {n} kind {k} eye {e} target {t} roll {r}\n  BAG1 {a}\n  port {b}'
                                             for n, k, e, t, r, a, b in failures))

    def test_comparison_sees_roll_sign_and_aspect(self):
        """The equality above is not vacuous: a negated roll or a missing x aspect would show."""
        kind, frames = path_frames(self.paths[8])
        eye, target, roll = frames[60]
        self.assertEqual((kind, roll), (3, 137))
        one = self.views(eye, target, roll)[0]
        flipped = self.views(eye, target, -roll)[1]
        self.assertNotEqual(one, flipped)
        self.assertGreater(max(abs(x - y) for x, y in zip(one[:9], flipped[:9])), 200)
        self.assertNotEqual(one, self.views(eye, target, 0)[1])
        # Row 0 carries x 1.6: its length is 1.6 times row 1's (both unit rows of a rotation before the aspect).
        n0, n1 = (sum(x * x for x in one[r * 3:r * 3 + 3]) ** 0.5 for r in (0, 1))
        self.assertAlmostEqual(n0 / n1, 0x199A / 0x1000, places=2)
        self.assertIn(('MVMVA', 1, 0), self.bag2.gte.ops)


if __name__ == '__main__':
    unittest.main()
