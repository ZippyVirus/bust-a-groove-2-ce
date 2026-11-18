"""Tests for Options > TWEAKS > WIDESCREEN (tools/widescreen.py, tools/widescreen/resident.S).

The installed MIPS is executed from its receipt (decomp/widescreen/resident.json) in the small
interpreter the port guards use, on hand-built ordering tables, and compared with the C model's
rules (tools/widescreen/reference.c).
"""
import importlib.util
import json
import struct
import unittest

import ce_paths
import widescreen as W

spec = importlib.util.spec_from_file_location('camera_cpu', ce_paths.ROOT/'notes/frida_port_research/test_camera_director.py')
cpu = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cpu)

SAVE_FLAGS, CAMERA_MARK, PRIM_NEXT, OT_TOP = 0x8005495D, 0x8005F982, 0x80052E10, 0x80070314
PACKETS, HALF = 0x80082048, 0x4B80
FRAME_PARITY = 0x8005FC68            # Frame_Begin's buffer index, flipped at hand-off
PUT_DISP_ENV = 0x800487B8
TOP = 0x80100000                      # fixture top table (4 entries) and packets after it
END = 0x00FFFFFF


def sx(x):
    return 256 + (((x - 256) * 3) >> 2)


def xy(x, y):
    return ((y & 0xFFFF) << 16) | (x & 0xFFFF)


class Machine:
    def __init__(self):
        self.c = cpu.CPU()
        data = W.receipt()
        for slot in data['slots'].values():
            self.c.blob(int(slot['address'], 16), bytes.fromhex(slot['code']))
        self.sym = {k: int(v, 16) for k, v in data['symbols'].items()}
        self.c.put(PUT_DISP_ENV, 0x03E00008)              # jr ra; nop stands in for libgpu
        self.c.put(PUT_DISP_ENV + 4, 0)
        self.at = TOP + 0x10
        self.c.put(FRAME_PARITY, 1)   # finished draw buffer 0
        self.calls = []

    def packet(self, words):
        """Append a packet (tag + words); returns its address. Linking is done by chain()."""
        a = self.at
        self.c.put(a, len(words) << 24)
        for i, w in enumerate(words):
            self.c.put(a + 4 + 4 * i, w)
        self.at += 4 + 4 * len(words)
        return a

    def chain(self, packets, terminator=None):
        """top[3] -> packets ... -> top[0] -> terminator (or end)."""
        nodes = [TOP + 12] + packets + [TOP]
        for a, b in zip(nodes, nodes[1:]):
            self.c.put(a, (self.c.get(a) & 0xFF000000) | (b & 0xFFFFFF))
        self.c.put(TOP, (terminator or END) & 0xFFFFFF)
        self.c.put(OT_TOP, TOP)

    def squeeze(self, prim_next=PACKETS + 0x100):
        self.c.put(PRIM_NEXT, prim_next)
        self.c.run(self.sym['CE_WsSqueezeHud'])

    def words(self, a, n):
        return [self.c.get(a + 4 * i) for i in range(n)]


class HudSqueeze(unittest.TestCase):
    def test_short_score_and_pause_sprites_keep_the_final_texture_row(self):
        # Real HUD dimensions: score digits are only five pixels tall. A UV
        # endpoint of v+h-1 drops a whole visible row because polygon edges
        # exclude the bottom edge. Exercise actual installed MIPS, not a C copy.
        for u,v,w,h in ((32,144,16,5),(88,188,16,10),(0,192,88,32),(240,248,16,8)):
            m=Machine()
            page=m.packet([0xE1000618])
            spr=m.packet([0x64808080,xy(100,100),0x11FF0000 | v<<8 | u,h<<16 | w])
            m.chain([page,spr]);m.squeeze()
            q=PACKETS+0x100
            uv_top=m.c.get(q+12)&65535
            uv_bottom=m.c.get(q+28)&65535
            self.assertEqual(uv_top,v<<8|u)
            self.assertEqual(uv_bottom,min(v+h,255)<<8|u)
            self.assertEqual(m.c.get(q+20)&65535,v<<8|min(u+w,255))
            if v+h<256:
                sampled_last=v+((uv_bottom>>8)-v)*(h-1)//h
                self.assertEqual(sampled_last,v+h-1,'last screen row samples final sprite texel')

    def test_polygons_tiles_and_texture_page(self):
        m = Machine()
        ft4 = m.packet([0x2C808080, xy(18, 10), 0x11223344, xy(218, 10), 0x00995566,
                        xy(18, 30), 0x7788, xy(218, 30), 0x99AA])
        g4 = m.packet([0x38FF0000, xy(10, 5), 0x0000FF00, xy(600, 5), 0x000000FF, xy(100, 9),
                       0x00FFFFFF, xy(500, 9)])
        tile = m.packet([0x62112233, xy(285, 200), (3 << 16) | 188])
        tile16 = m.packet([0x78445566, xy(100, 50)])
        m.chain([ft4, g4, tile, tile16])
        m.squeeze()
        w = m.words(ft4 + 4, 9)
        self.assertEqual([w[1], w[3], w[5], w[7]], [xy(sx(18), 10), xy(sx(218), 10), xy(sx(18), 30), xy(sx(218), 30)])
        self.assertEqual([w[0], w[2], w[4], w[6], w[8]], [0x2C808080, 0x11223344, 0x00995566, 0x7788, 0x99AA])
        w = m.words(g4 + 4, 8)
        self.assertEqual([w[1], w[3], w[5], w[7]], [xy(sx(10), 5), xy(sx(600), 5), xy(sx(100), 9), xy(sx(500), 9)])
        self.assertEqual([w[0], w[2], w[4], w[6]], [0x38FF0000, 0x0000FF00, 0x000000FF, 0x00FFFFFF])
        w = m.words(tile + 4, 3)
        self.assertEqual(w, [0x62112233, xy(sx(285), 200), (3 << 16) | (sx(285 + 188) - sx(285))])
        self.assertEqual(m.words(tile16 + 4, 2), [0x78445566, xy(sx(100), 50)])
        self.assertEqual(m.c.get(PRIM_NEXT), PACKETS + 0x100)

    def test_full_width_fades_keep_their_size(self):
        m = Machine()
        fade = m.packet([0x62000000, xy(0, 0), (240 << 16) | 512])          # Tile_AddRect fade
        band = m.packet([0x60FFFFFF, xy(-8, 100), (20 << 16) | 530])
        tile = m.packet([0x60FFFFFF, xy(0, 100), (20 << 16) | 300])         # left edge only
        f4 = m.packet([0x2A000000, xy(0, 0), xy(512, 0), xy(0, 240), xy(512, 240)])
        g4 = m.packet([0x38FF0000, xy(-20, 5), 0xFF00, xy(600, 5), 0xFF, xy(-20, 9), 0xFFFFFF, xy(600, 9)])
        half = m.packet([0x28000000, xy(0, 0), xy(256, 0), xy(0, 240), xy(256, 240)])
        after = m.packet([0x78445566, xy(100, 50)])
        m.chain([fade, band, tile, f4, g4, half, after])
        m.squeeze()
        self.assertEqual(m.words(fade + 4, 3), [0x62000000, xy(0, 0), (240 << 16) | 512])
        self.assertEqual(m.words(band + 4, 3), [0x60FFFFFF, xy(-8, 100), (20 << 16) | 530])
        self.assertEqual(m.words(tile + 4, 3), [0x60FFFFFF, xy(sx(0), 100), (20 << 16) | (sx(300) - sx(0))])
        self.assertEqual(m.words(f4 + 4, 5), [0x2A000000, xy(0, 0), xy(512, 0), xy(0, 240), xy(512, 240)])
        self.assertEqual(m.words(g4 + 4, 8)[1::2], [xy(-20, 5), xy(600, 5), xy(-20, 9), xy(600, 9)])
        self.assertEqual(m.words(half + 4, 5)[1:], [xy(sx(0), 0), xy(sx(256), 0), xy(sx(0), 240), xy(sx(256), 240)])
        self.assertEqual(m.words(after + 4, 2), [0x78445566, xy(sx(100), 50)], 'walk continues')

    def test_sprite_becomes_quad(self):
        m = Machine()
        page = m.packet([0xE1000618])
        spr = m.packet([0xE100060E, 0x667F7F7F, xy(454, 113), 0x117E4D96, (17 << 16) | 28])
        after = m.packet([0x2C808080, xy(300, 0), 0, xy(310, 0), 0, xy(300, 5), 0, xy(310, 5), 0])
        m.chain([page, spr, after])
        m.squeeze()
        q = PACKETS + 0x100
        self.assertEqual(m.c.get(PRIM_NEXT), q + 40)
        self.assertEqual(m.c.get(spr), (1 << 24) | (q & 0xFFFFFF), 'packet keeps its E1 word, then the quad')
        self.assertEqual(m.c.get(q), (9 << 24) | (after & 0xFFFFFF))
        x0, x1, u, v = sx(454), sx(454 + 28), 0x96, 0x4D
        # 66h (semi-transparent sprite) -> 2Eh; the quad's page is the E1 value's polygon bits.
        self.assertEqual(m.words(q + 4, 9), [
            0x2E7F7F7F, xy(x0, 113), 0x117E4D96, xy(x1, 113), (u + 28) | v << 8 | (0x60E & 0x9FF) << 16,
            xy(x0, 130), u | (v + 17) << 8, xy(x1, 130), (u + 28) | (v + 17) << 8])
        self.assertEqual(m.c.get(after + 8), xy(sx(300), 0), 'the walk continues after the quad')

    def test_sprite_without_room_or_not_last_keeps_its_size(self):
        for prim_next, words in ((PACKETS + HALF - 20, [0x64808080, xy(100, 10), 0x1234, (8 << 16) | 40]),
                                 (0x80010000, [0x64808080, xy(100, 10), 0x1234, (8 << 16) | 40]),
                                 (PACKETS + 0x100, [0x64808080, xy(100, 10), 0x1234, (8 << 16) | 40, 0xE2000000])):
            m = Machine()
            spr = m.packet(words)
            m.chain([spr])
            m.squeeze(prim_next)
            self.assertEqual(m.c.get(PRIM_NEXT), prim_next)
            self.assertEqual(m.c.get(spr) >> 24, len(words))
            self.assertEqual(m.c.get(spr + 8), xy(sx(100), 10), 'only the left edge moves')

    def test_second_half_and_terminator_untouched(self):
        m = Machine()
        m.c.put(FRAME_PARITY, 0)
        spr = m.packet([0x64808080, xy(256, 10), 0x1234, (8 << 16) | 40])
        lib = 0x8005E140                                   # libgpu's own packet, below the image end
        m.c.put(lib, (2 << 24) | END)
        m.c.put(lib + 4, 0x2C000000)
        m.c.put(lib + 8, xy(0, 0))
        m.chain([spr], terminator=lib)
        m.squeeze(PACKETS + HALF + 8)
        self.assertEqual(m.c.get(PRIM_NEXT), PACKETS + HALF + 48)
        self.assertEqual(m.words(lib, 3), [(2 << 24) | END, 0x2C000000, 0])

    def test_conversion_stays_in_finished_frame_buffer(self):
        # Kitty's ending at timer11300 filled the first half exactly. The
        # next conversion used half1, which Frame_Begin overwrote next frame,
        # leaving a self-linked GPU packet at 80086BC8 and DrawSync spinning.
        for shown in (0,1):
            m=Machine();m.c.put(FRAME_PARITY,shown)
            first=m.packet([0x64808080,xy(100,10),0x1234,(8<<16)|40])
            second=m.packet([0x64808080,xy(150,10),0x1234,(8<<16)|40])
            m.chain([first,second])
            boundary=PACKETS+(2-shown)*HALF
            sentinel=[0xA5A5A5A5]*10
            for i,w in enumerate(sentinel):m.c.put(boundary+i*4,w)
            m.squeeze(boundary-40)
            self.assertEqual(m.c.get(PRIM_NEXT),boundary,shown)
            self.assertEqual(m.words(boundary,10),sentinel,shown)
            self.assertEqual(m.c.get(second)>>24,4,'second sprite must retain its packet')
            self.assertEqual(m.c.get(boundary-40)&0xFFFFFF,second&0xFFFFFF)


class DisplayStep(unittest.TestCase):
    ENV = 0x80101000

    def frame(self, m, on, mark, env=(0, 256, 512, 240, 0, 0, 0, 0, 0, 0)):
        m.c.put(SAVE_FLAGS, 0x83 if on else 0x03, 1)
        m.c.put(CAMERA_MARK, mark, 2)
        for i, v in enumerate(env):
            m.c.put(self.ENV + 2 * i, v, 2)
        m.c.put(OT_TOP, TOP)
        m.c.put(TOP, END)
        m.c.put(TOP + 4, END)
        m.c.put(TOP + 8, END)
        m.c.put(TOP + 12, END)
        # PutDispEnv stand-in records its argument: lui at,0x8010; sw a0,0x2000(at); jr ra
        for i, w in enumerate((0x3C018010, 0xAC242000, 0x03E00008, 0)):
            m.c.put(PUT_DISP_ENV + 4 * i, w)
        m.c.put(0x80102000, 0)
        # Game_Main's call: a0 = env, then the wrapper (the interpreter starts with a0 = 0).
        call = 0x80103000
        for i, w in enumerate((0x3C040000 | self.ENV >> 16, 0x34840000 | self.ENV & 0xFFFF,
                               0x08000000 | (m.sym['CE_WsPutDispEnv'] >> 2) & 0x3FFFFFF, 0)):
            m.c.put(call + 4 * i, w)
        m.c.run(call)
        return m.c.get(0x80102000)

    def test_constants_and_pillarbox(self):
        m = Machine()
        aspect, magic = m.sym['g_ViewAspectX'], m.sym['g_BillboardMagic']
        self.assertEqual(self.frame(m, False, 0), self.ENV)
        self.assertEqual((m.c.get(aspect, 2), m.c.get(magic)), (0x199A, 0x66666667))
        env = self.frame(m, True, 0)
        self.assertEqual((m.c.get(aspect, 2), m.c.get(magic)), (0x1334, 0x4CCCCCCE))
        self.assertEqual(env, m.sym['ws_pillar'])
        self.assertEqual([m.c.get(env + 2 * i, 2) for i in range(8)], [16, 256, 640, 240, 79, 0, 192, 0])
        self.assertEqual(self.frame(m, True, 0, env=(0, 0, 320, 240, 0, 0, 0, 0, 0, 0)), self.ENV,
                         'other display modes (movies) are left alone')

    def test_3d_frames_keep_512_one_frame_later(self):
        m = Machine()
        self.assertEqual(self.frame(m, True, 0x1000), m.sym['ws_pillar'], 'shows the previous (2D) image')
        self.assertEqual(m.c.get(CAMERA_MARK, 2), 0)
        self.assertEqual(self.frame(m, True, 0), self.ENV, 'the 3D image is shown in 512-dot mode')
        self.assertEqual(self.frame(m, True, 0), m.sym['ws_pillar'])


class StageCullFlag(unittest.TestCase):
    """Exe_FrameUpdateB 8002F314: CE_WsCullFlag turns the GTE FLAG into the value the retail bltz tests
    (the caller reads only its sign). Inputs are FLAG values read on Shorty's stage 5 (2026-11-13):
    object 14 (sx saturated), objects 1/3 (sy saturated) and objects 2/4/5/11/13 (divide overflow,
    otz 0). The change applies on BAG2 Shorty's stage (kind 5) and Strike (1G)'s prison (host kind 0 with
    g_AddedStageTrack 17) only (2026-11-16), and since 2026-11-18 BAG2 Heat's stage (kind 0, track 0), which follows
    Shorty's rules. On the prison with WIDESCREEN on it sets the caller's cull scale s1 to 0x240000 and rejects only
    a divide overflow; everywhere else s1 is left alone."""

    K0 = 0xC0000                                                 # g_StageCullScale[0] (host stage 0)

    def run_flag(self, flag, aspect, kind=5, track=0, regs=False):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        from unicorn.mips_const import UC_MIPS_REG_V0, UC_MIPS_REG_RA, UC_MIPS_REG_S3, UC_MIPS_REG_S1, UC_MIPS_REG_V1
        data = W.receipt()
        sym = {k: int(v, 16) for k, v in data['symbols'].items()}
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        # The routine is spread over several vacated slots. unicorn has no GTE: the COP2 moves (mfc2/cfc2)
        # become nops; only the paths that do not use them are run.
        for slot in data['slots'].values():
            code = bytes.fromhex(slot['code'])
            code = b''.join(bytes(4) if struct.unpack('<I', code[i:i+4])[0] >> 26 == 0x12 else code[i:i+4]
                            for i in range(0, len(code), 4))
            u.mem_write(int(slot['address'], 16) & 0x1fffff, code)
        u.mem_write(sym['g_ViewAspectX'] & 0x1fffff, struct.pack('<H', aspect))
        u.mem_write(0x1000, bytes(4))
        # g_StageObject (8008A2C8 + 14A0 = 8008B768 = s3 - 0x4898) -> a stage record whose byte 0 is the kind
        u.mem_write(0x8B768, struct.pack('<I', 0x80180000))
        u.mem_write(0x180000, bytes((kind, 33)))
        u.mem_write(0x52684, bytes((track,)))                   # g_AddedStageTrack
        u.reg_write(UC_MIPS_REG_S3, 0x80090000)
        u.reg_write(UC_MIPS_REG_S1, self.K0)
        u.reg_write(UC_MIPS_REG_V1, 0x123)                         # otz: the caller divides by it afterwards
        u.reg_write(UC_MIPS_REG_V0, flag)
        u.reg_write(UC_MIPS_REG_RA, 0x80001000)
        u.emu_start(sym['CE_WsCullFlag'], 0x80001000)
        if regs:
            return u.reg_read(UC_MIPS_REG_V0), u.reg_read(UC_MIPS_REG_S1), u.reg_read(UC_MIPS_REG_V1)
        return u.reg_read(UC_MIPS_REG_V0)

    def rejects(self, flag, aspect, kind=5, track=0):
        return bool(self.run_flag(flag, aspect, kind, track) & 0x80000000)

    FLAGS = (0, 0x1000, 0x80005000, 0x80003000, 0x8006F000, 0x8006B000, 0x80001000, 0x80004000)

    STAGES_ON = ((5, 0), (0, 17), (0, 0))                        # (kind, g_AddedStageTrack)
    STAGES_OFF = ((0, 24), (0, 25), (0, 26), (0, 27), (1, 0), (2, 0), (3, 0), (4, 0), (6, 0), (7, 0),
                  (12, 0), (13, 0), (16, 0), (18, 0), (21, 0), (25, 0), (37, 0), (2, 17), (5 | 32, 0), (255, 17))

    def test_off_is_retail(self):
        for kind, track in self.STAGES_ON + self.STAGES_OFF:
            for flag in self.FLAGS:
                self.assertEqual(self.rejects(flag, 0x199A, kind, track), bool(flag & 0x80000000))

    def test_other_stages_are_retail_with_widescreen_on(self):
        for kind, track in self.STAGES_OFF:                       # Comet's stage is kind 2
            for flag in self.FLAGS:
                self.assertEqual(self.rejects(flag, 0x1334, kind, track), bool(flag & 0x80000000),
                                 (kind, track, hex(flag)))

    def test_on_without_saturation_follows_the_flag(self):
        # No x/y saturation: accepted unless divide overflow (bit 17), exactly as retail's sign test.
        for kind, track in ((5, 0), (0, 0)):
            for flag in (0, 0x1000, 0x80001000):
                self.assertFalse(self.rejects(flag, 0x1334, kind, track))
            for flag in (0x8006F000, 0x8006B000, 0x80003000):   # divide overflow; y saturated (object 1)
                self.assertTrue(self.rejects(flag, 0x1334, kind, track))

    def test_prison_rejects_only_divide_overflow(self):
        # Strike (1G)'s prison, WIDESCREEN on (2026-11-18): x/y saturated origins go to the caller's range test
        # (with K = 0x240000); only a divide overflow (origin at the camera) is rejected here.
        for track in (17,):
            for flag in self.FLAGS + (0x80007000, 0x80025000, 0x80020000):
                self.assertEqual(self.rejects(flag, 0x1334, 0, track), bool(flag & 0x20000), (track, hex(flag)))

    def test_allowance_only_on_the_prison_with_widescreen_on(self):
        # s1 is the caller's K for r = K / otz (8002F320) and for the saturated bound; v1 (otz) is kept.
        for aspect in (0x1334, 0x199A):
            for kind, track in self.STAGES_ON + self.STAGES_OFF:
                for flag in self.FLAGS:
                    if flag & 0x4000 and aspect == 0x1334 and (kind, track) in ((5, 0), (0, 0)):
                        continue                                  # GTE path: not runnable here
                    v0, s1, v1 = self.run_flag(flag, aspect, kind, track, regs=True)
                    want = 0x240000 if (kind, track, aspect) == (0, 17, 0x1334) else self.K0
                    self.assertEqual(s1, want, (kind, track, hex(aspect), hex(flag)))
                    self.assertEqual(v1, 0x123)

    def test_no_error_bit_returns_a_non_negative_value(self):
        for aspect in (0x1334, 0x199A):
            for kind, track in self.STAGES_ON + self.STAGES_OFF:
                for flag in (0, 0x1000, 0x781000):                 # bits 22..19 and 12 do not set bit 31
                    self.assertLess(self.run_flag(flag, aspect, kind, track), 0x80000000)

    def test_one_high_half_serves_both_globals(self):
        # CE_WsCullFlag reads g_AddedStageTrack through g_ViewAspectX's lui.
        sym = {k: int(v, 16) for k, v in W.receipt()['symbols'].items()}
        self.assertEqual(sym['g_ViewAspectX'] >> 16, 0x8005)
        self.assertLess(sym['g_ViewAspectX'] & 0xFFFF, 0x8000)
        code = bytes.fromhex(W.receipt()['slots']['.ws_cull']['code'])
        self.assertEqual(struct.unpack_from('<I', code, 0)[0], 0x3C048005)            # lui a0,0x8005
        self.assertEqual(struct.unpack_from('<I', code, 8)[0], 0x908B2684)            # lbu t3,0x2684(a0)

    def test_host_stage_0_tracks(self):
        # The track mask admits 0 and 17 and none of the other added stages on host 0 (24..27).
        import port_registry as P
        tracks = {e['track'] for e in P.ADDED_STAGES}
        self.assertEqual({t for t in tracks | {0} if not t & 0xEE}, {0, 17})

    # Saturated x/y (FLAG 0x80005000 / 0x80003000) reads the GTE (mfc2/cfc2), which the unicorn model lacks; that
    # path was measured at runtime: notes/widescreen_edges_20261113/HANDOFF.md section 12.

    def test_exe_edit_keeps_the_branch_and_delay_slot(self):
        sym = {k: int(v, 16) for k, v in W.receipt()['symbols'].items()}
        edit = next(e for e in W.exe_edits(sym) if e[0] == 0x8002F314)
        self.assertEqual(edit[1], struct.pack('<III', 0, 0x04400017, 0))
        words = struct.unpack('<III', edit[2])
        self.assertEqual(words[0] >> 26, 3)                      # jal CE_WsCullFlag
        self.assertEqual(words[1], 0)                            # its delay slot
        self.assertEqual(words[2], 0x04400016)                   # bltz v0,8002F378 from 8002F31C
        self.assertEqual(0x8002F31C + 4 + 4 * 0x16, 0x8002F378)


class Install(unittest.TestCase):
    def sdk_tail_load(self, pointer):
        # Execute the original instruction that faulted on the native CONTINUE
        # screen, rather than the frame fixture's jr-ra stand-in for libgpu.
        from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN
        from unicorn.mips_const import UC_MIPS_REG_S1,UC_MIPS_REG_V0
        original=(ce_paths.ROOT/'extracted/USA/SLUS_011.59').read_bytes()
        instruction=original[0x800+0x80048840-0x80010000:][:4]
        self.assertEqual(instruction,bytes.fromhex('1000228e')) # lw v0,16(s1)
        u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);u.mem_map(0,0x200000)
        u.mem_write(0x1000,instruction+bytes(4))
        u.mem_write((pointer+16)&0x1fffff,struct.pack('<I',0x11223344))
        u.reg_write(UC_MIPS_REG_S1,pointer)
        u.emu_start(0x80001000,0x80001008,count=2)
        return u.reg_read(UC_MIPS_REG_V0)

    def test_pillar_supports_libgpu_disp_env_word_access(self):
        from unicorn import UcError
        # Native failure: old ws_pillar527DA -> lw at527EA -> AdEL, EPC48840.
        with self.assertRaises(UcError):self.sdk_tail_load(0x800527DA)
        pointer=int(W.receipt()['symbols']['ws_pillar'],16)
        self.assertEqual(self.sdk_tail_load(pointer),0x11223344)

    def test_edits_are_same_size_and_slots_fit(self):
        data = W.receipt()
        for s, (lo, hi, _) in W.SLOTS.items():
            self.assertLessEqual(data['slots'][s]['size'], hi - lo, s)
        sym = {k: int(v, 16) for k, v in data['symbols'].items()}
        for address, old, new, why in W.exe_edits(sym):
            self.assertEqual(len(old), len(new), why)
            self.assertEqual(len(old) % 4, 0)

    def test_menu_receipt_chains_cpu_level(self):
        receipt = json.loads(W.MENU_RECEIPT.read_text())
        self.assertEqual(receipt['previous'], dict(PreviousUpdate=0x800A7800, PreviousDispatch=0x800A7970))
        self.assertLessEqual(len(bytes.fromhex(receipt['allocation'])), W.MENU_LIMIT - W.MENU_BASE)


if __name__ == '__main__':
    unittest.main()
