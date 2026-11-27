"""Static checks of BAG1 Heat's ported stage package (tools/heat1_stage.py). No candidate needed.

Run from tools/: python -m unittest test_heat1_stage

Each test guards a pitfall from docs/PORTING_BAG1.md section 6 or the Pinky/Hamm/Gas-O porting logs:
full code coverage and the absence of any runtime-built `jalr`/switch target (Hamm's hype-2 crash),
every struct rewrite asserted against an independent CFG field scan, no unmapped exe data, byte
evidence for every exe call (Pinky P1), the private copies of BAG1 routines BAG2 lacks, the BAG1
game-flow flags his stage reads (executed draw wrapper), the sound id renumbering and the shared
stage_sound_bank policy, shared camera.c with the score cap and angle jump, the BAG1 intro / retry /
attack camera (executed on the retail exe), the two camera ABIs (28 paths, native result paths
22..27), Hamm's 14 host-table slots, the stage window limit, VRAM placement and nop delay slots after
the director's exits.
"""
import stage_bonus_bridge
import importlib.util
import math
import re
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import heat1_stage as H
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
RESEARCH = ROOT/'notes/heat1_port/research'
XA_CLOCK, MATCH_TIMER = 0x8008A354, 0x8006EE78


def _load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


def _research(name):
    return _load('heat1_'+name, RESEARCH/f'{name}.py')


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


class Heat1StageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = H.build()
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]                       # loads at BASE
        cls.orig, cls.size, cls.bss = H.dbi_body()
        cls.cpu = _load('camera_cpu', ROOT/'notes/frida_port_research/test_camera_director.py')
        cls.retail = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        cls.bag1 = (ROOT/'extracted/BAG1_USA/SCUS_942.63').read_bytes()[0x800:]

    def at(self, address, n=4):
        return self.full[address-H.BASE:address-H.BASE+n]

    def w(self, address):
        return word(self.full, address-H.BASE)

    def machine(self):
        c = self.cpu.CPU(); c.blob(0x80010000, self.retail); c.blob(H.BASE, self.full)
        return c

    # --- coverage --------------------------------------------------------------------------
    def test_every_code_word_is_reached(self):
        self.assertEqual(self.report['stage_code_words'], (H.END_CODE-H.CODE)//4)
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        self.assertEqual(self.report['stage_code_words'], 3151)

    def test_no_runtime_built_call_targets(self):
        # Hamm's hype-2 crash: code entered only through a runtime-built table kept BAG1 addresses.
        # His body has no jr (other than jr ra) or jalr at all, and no lui/addiu pair forms an
        # in-code address, so DRAW + INIT alone reach every word. The shipped code still has none.
        self.assertEqual(H.indirect_jumps(self.orig), [])
        pointers, reached = H.code_pointers(self.orig)
        self.assertEqual(pointers, [])
        self.assertEqual(len(reached), (H.END_CODE-H.CODE)//4)
        self.assertEqual(H.indirect_jumps(bytearray(self.full[H.OLD-H.BASE:])), [])
        for old, n in H.COPIES:                           # nor in the private copies
            at = int(self.report['copies'][f'{old:08X}'], 16)
            for pc in range(at, at+n, 4):
                v = self.w(pc)
                self.assertFalse(v >> 26 == 0 and v & 63 in (8, 9) and v != 0x03E00008, hex(pc))

    # --- data references --------------------------------------------------------------------
    def test_no_unmapped_data_refs(self):
        self.assertEqual(self.report['stage_unmapped'], [])
        self.assertEqual(self.report['stage_mapped'], {
            '80051B74': '8004F800', '80056D48': '80052E10', '80057FA4': '801DB9B8', '80057FD4': '801DB9E8',
            '80058064': '801DBA78', '80058094': '801DBAA8', '800613B8': '8005E4D0', '800613E8': '8005E500',
            '8006141C': '8005E53C', '800674A4': '8005E7C4', '80068704': '801DB8BC', '80068714': '801DB8B8',
            '800691B0': '80060758', '80069220': '800607C8', '80069308': '800608B0', '80069368': '80060CB8',
            '800774DC': '8006EE78', '800774E4': '8006EE88', '800774E8': '8006EE8C', '800774EC': '8006EE90',
            '800979D0': '801DB8B9', '800979D4': '8008A2C8'})
        self.assertEqual(self.report['copy_80035A30_mapped'], {'80056D48': '80052E10', '800613B8': '8005E4D0'})
        self.assertEqual(self.report['copy_80036AE8_mapped'],
                         {'80051B74': '8004F800', '80056D48': '80052E10', '800613B8': '8005E4D0'})
        self.assertEqual(self.report['copy_8004A86C_mapped'], {})

    def test_no_bag1_exe_addresses_remain(self):
        import frida_reloc as reloc
        import frida_stage_ovl as ov
        mem = ov.Mem(H.BASE, bytes(self.full)+bytes(4))
        uses, _, _ = reloc.analyse(mem, [H.DRAW, H.INIT], H.CODE, H.END_CODE)
        allowed = {int(v, 16) for v in self.report['stage_mapped'].values()}
        for k, pc, d, a, op in uses:
            if k == 'memoff' or not 0x80010000 <= a < 0x80100000:
                continue
            base = max((v for v in allowed if v <= a), default=None)
            self.assertTrue(base is not None and a-base < 0x200, f'{pc:08X} forms {a:08X}')

    def test_camera_matrix_2_use_matches_frida_and_hamm(self):
        # 800613E8 (shared REMAP -> 8005E500): his draw reads m00/m02/m20/m22 exactly as Frida's and
        # Hamm's stages (both runtime-tested) do, for the same ratan2 yaw.
        import frida_reloc as reloc
        import frida_stage_ovl as ov
        mem = ov.Mem(H.OLD, bytes(self.orig)+bytes(4))
        uses, _, _ = reloc.analyse(mem, [H.DRAW, H.INIT], H.CODE, H.END_CODE)
        mine = sorted({a for k, pc, d, a, op in uses if 0x800613E8 <= a < 0x80061408})
        self.assertEqual(mine, [0x800613E8, 0x800613EC, 0x800613F4, 0x800613F8])

    # --- BAG1 game-flow flags ---------------------------------------------------------------
    def test_flag_bits_are_the_bag1_beat_and_song_end_bits(self):
        # His four 80068704 loads test only bit 0x01 and bit 0x40.
        self.assertEqual(self.report['flag_tests'], {'801E1A4C': '0x1', '801E1B10': '0x40',
                                                     '801E1B64': '0x1', '801E1C28': '0x40'})
        b = self.bag1
        # BAG1 800219CC: when the song clock passes beat_time[index], flags |= 1 and the index (80068440)
        # increments; otherwise bit 0 is cleared (80021AB0 and -2).
        self.assertEqual(word(b, 0x800219CC-0x80010000), 0x34A20001)      # ori v0, a1, 1
        self.assertEqual(word(b, 0x800219D0-0x80010000), 0xACE28704)      # sw v0, -0x78fc(a3)
        self.assertEqual(word(b, 0x800219DC-0x80010000), 0xA4C28440)      # sh v0, -0x7bc0(a2): index+1
        # 0x40: once the beat index reaches 80068782 (= chart word 2, the beat count, 8002542C) at a bar.
        self.assertEqual(word(b, 0x80021BF0-0x80010000), 0x84448782)      # lh a0, -0x787e(v0)
        self.assertEqual(word(b, 0x80021C18-0x80010000), 0x34620040)      # ori v0, v1, 0x40
        self.assertEqual(word(b, 0x8002542C-0x80010000), 0xA4458782)      # sh a1, -0x787e(v0): chart beats

    def run_draw(self, scores, beat, hype=0, last=0):
        c = self.machine()
        c.put(H.DRAW, 0x03E00008); c.put(H.DRAW+4, 0)     # his draw stubbed: only the wrapper runs
        c.put(0x8005FBE8, scores[0]); c.put(0x8005FBEC, scores[1])
        c.put(H.BAG2_BEAT_INDEX, beat, 2)
        c.put(H.HYPE, hype, 1); c.put(H.LAST_BEAT, last, 2); c.put(H.FLAGS, 0xFFFFFFFF)
        c.run(self.slots[0x80052F44])
        return c.get(H.HYPE, 1), c.get(H.HYPE_PREV, 1), c.get(H.FLAGS), c.get(H.LAST_BEAT, 2)

    def test_draw_wrapper_keeps_hype_and_flags(self):
        beats = self.report['chart'][2]
        cases = [  # scores, beat, hype, last -> hype, previous, flags, last
            ((0, 0), 0, 0, 0, (0, 0, 0, 0)),
            ((4999, 10), 5, 0, 4, (0, 0, 1, 5)),             # a beat passed this frame
            ((10, 5000), 5, 0, 5, (1, 1, 0, 5)),             # hype 1 at the leading score 5000
            ((4000, 0), 6, 1, 5, (1, 1, 1, 6)),              # hype only rises
            ((14999, 0), 6, 1, 6, (1, 1, 0, 6)),
            ((15000, 0), 7, 1, 6, (2, 2, 1, 7)),             # hype 2 above 14999
            ((6000, 0), 7, 2, 7, (2, 2, 0, 7)),
            ((0, 0), 0, 2, 100, (0, 0, 0, 0)),               # retry: scores 0, index back to 0
            ((900, 0), beats-1, 0, beats-2, (0, 0, 1, beats-1)),
            ((900, 0), beats, 0, beats-1, (0, 0, 0x41, beats)),  # the song's beat count reached
            ((900, 0), beats+1, 0, beats+1, (0, 0, 0x40, beats+1)),
        ]
        for scores, beat, hype, last, want in cases:
            self.assertEqual(self.run_draw(scores, beat, hype, last), want, (scores, beat, hype, last))

    def test_init_wrapper_clears_private_state(self):
        c = self.machine()
        c.put(H.INIT, 0x03E00008); c.put(H.INIT+4, 0)
        for a in (H.HYPE, H.FLAGS, H.LAST_BEAT):
            c.put(a, 0xFFFFFFFF)
        c.run(self.slots[0x80055F98])
        self.assertEqual([c.get(a) for a in (H.HYPE, H.FLAGS, H.LAST_BEAT)], [0, 0, 0])

    # --- sounds -----------------------------------------------------------------------------
    def test_sound_id_and_fixed_slot_wrapper(self):
        self.assertEqual(word(self.orig, 0x801E2234-H.OLD), 0x24054000)      # addiu a1, zero, 0x4000
        self.assertEqual(self.w(0x801E2234), 0x24055000)
        sfx = int(self.report['sfx'], 16)
        self.assertEqual(self.w(0x801E224C), 0x0C000000 | (sfx >> 2) & 0x3FFFFFF)
        self.assertEqual(struct.unpack('<6I', self.at(sfx, 24)),
                         (0x00A02021, 0x00C02821, 0x00E03021, 0x8FA70010,   # a0=a1, a1=a2, a2=a3, a3=[sp+16]
                          0x08000000 | (H.BAG2_SFX >> 2) & 0x3FFFFFF, 0))
        self.assertEqual(self.report['stage_call_map']['80034F40'], f'{sfx:08X}')

    def test_sound_bank_follows_the_shared_policy(self):
        sounds = _research('sound_banks')
        import build_frida_stage as bfs
        heat2 = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])[1]
        mine = sounds.ids(self.kids[1])
        self.assertEqual(mine[0], [0x5000])                                  # his effect, renumbered
        self.assertEqual(mine[1:], sounds.ids(heat2)[1:])                    # BAG2's own announcers
        self.assertEqual(sounds.ids(H.source()[1]), [[0x4000]]+[[0x3000]]*4)
        self.assertEqual(self.kids[1], bfs.stage_sound_bank(bfs.sedt_renumber(H.source()[1], {0x4000: 0x5000}), heat2))
        # the effect's tone header/body are his own bytes
        n = lambda b: struct.unpack_from('<I', b, 4)[0]
        offs = lambda b: struct.unpack_from(f'<{n(b)}I', b, 8)
        src, out = H.source()[1], self.kids[1]
        for col in (0, 1):
            s0, s1 = offs(src)[col*5], offs(src)[col*5+1]
            o0, o1 = offs(out)[col*5], offs(out)[col*5+1]
            self.assertEqual(out[o0:o1], src[s0:s1], col)

    # --- calls ------------------------------------------------------------------------------
    def test_calls_have_byte_evidence(self):
        cm = _research('calls_map')
        used = {int(k, 16): int(v, 16) for k, v in self.report['stage_call_map'].items()}
        self.assertEqual(sorted(used), sorted(cm.CALLS))
        local = {H.SFX_FIXED: int(self.report['sfx'], 16),
                 **{old: int(self.report['copies'][f'{old:08X}'], 16) for old, n in H.COPIES}}
        shared_light = {0x8002A2B8: 0x80022D48, 0x8002ACA0: 0x80023504}   # field-for-field (Frida/Hamm/Pinky)
        for old, new in used.items():
            if old in local:
                self.assertEqual(new, local.pop(old)); continue
            self.assertEqual(H.CALLS[old], new)
            if old in shared_light:
                self.assertEqual(shared_light[old], new); continue
            if old == 0x8001E1A4:
                continue                                   # register-swapped twin: own test
            n = 12 if old == 0x800500FC else cm.length(cm.B1, old)
            exact, masked = cm.find(cm.B1, old, n)
            self.assertIn(new, exact+masked, f'{old:08X}: no byte match at {new:08X}')
        self.assertEqual(local, {})

    def test_8001E1A4_twin_is_the_same_code(self):
        # BAG2 8001F278: the same 119 words once s0 and s2 are swapped (and their two stack slots),
        # one `move s3, zero` moved out of a delay slot; its three callees are byte-identical.
        cm = _research('calls_map')
        W = lambda e, a: list(struct.unpack_from('<119I', e, a-0x80010000))
        def swap(w):
            sw = lambda r: {16: 18, 18: 16}.get(r, r)
            op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            if op in (2, 3, 18):
                return w
            if op == 0:
                return (w & ~(31 << 21 | 31 << 16 | 31 << 11)) | sw(rs) << 21 | sw(rt) << 16 | sw(rd) << 11
            if op in (50, 58):
                return (w & ~(31 << 21)) | sw(rs) << 21
            return (w & ~(31 << 21 | 31 << 16)) | sw(rs) << 21 | sw(rt) << 16
        m = lambda v: v & (0xFC000000 if v >> 26 in (2, 3) else 0xFFFFFFFF)
        x = [m(swap(v)) for v in W(cm.B1, 0x8001E1A4)]
        y = [m(v) for v in W(cm.B2, 0x8001F278)]
        # its two `j` (to the shared epilogue) land at the same offset in both functions
        rel = lambda e, a: [((v & 0x3FFFFFF) << 2 | 0x80000000)-a for v in W(e, a) if v >> 26 == 2]
        self.assertEqual(rel(cm.B1, 0x8001E1A4), rel(cm.B2, 0x8001F278))
        self.assertEqual(len(rel(cm.B1, 0x8001E1A4)), 2)
        diff = [i*4 for i, (p, q) in enumerate(zip(x, y)) if p != q]
        self.assertEqual(diff, [0x04, 0x14, 0x38, 0x3C, 0x40, 0x1C8, 0x1D0])
        self.assertEqual((x[1], x[5], x[114], x[116]), (0xAFB20018, 0xAFB00020, 0x8FB00020, 0x8FB20018))
        self.assertEqual((y[1], y[5], y[114], y[116]), (0xAFB20020, 0xAFB00018, 0x8FB20020, 0x8FB00018))
        self.assertEqual(x[14:17], [0x2682FFFE, 0x10400015, 0x00009821])   # addiu; beqz +0x15; move s3,0
        self.assertEqual(y[14:17], [0x00009821, 0x2682FFFE, 0x10400014])   # move s3,0; addiu; beqz +0x14
        for a, b, n in ((0x8004B6B4, 0x80047BDC, 40), (0x8004B1DC, 0x8004601C, 20), (0x8004B1BC, 0x80045FFC, 20)):
            self.assertEqual(cm.B1[a-0x80010000:a-0x80010000+n], cm.B2[b-0x80010000:b-0x80010000+n], hex(a))

    def test_private_copies_are_bag1_bytes(self):
        # Each copy: BAG1's words, except relocated lui/lo immediates and retargeted jal.
        for old, n in H.COPIES:
            at = int(self.report['copies'][f'{old:08X}'], 16)
            for k in range(0, n, 4):
                o, s = word(self.bag1, old-0x80010000+k), self.w(at+k)
                if o == s:
                    continue
                if o >> 26 == 3:
                    t = 0x80000000 | (s & 0x3FFFFFF) << 2
                    self.assertIn(t, set(H.CALLS.values()), f'{old:08X}+{k:#x}')
                else:
                    self.assertEqual(o >> 16, s >> 16, f'{old:08X}+{k:#x}')
        # LoadAverageShort12 has no BAG2 twin: its GPF/GPL pair occurs only in other shapes there.
        avg = self.bag1[H.AVERAGE[0]-0x80010000:H.AVERAGE[0]-0x80010000+H.AVERAGE[1]]
        self.assertNotIn(avg, self.retail)
        self.assertIn(struct.pack('<I', 0x4B98003D), avg)

    def test_every_jump_lands_in_the_package_or_a_mapped_twin(self):
        twins = set(H.CALLS.values()) | {H.BAG2_SFX}
        lo, hi = H.BASE, H.BASE+len(self.full)
        copies = [(int(self.report['copies'][f'{o:08X}'], 16), n) for o, n in H.COPIES]
        pcs = [*range(H.CODE, H.END_CODE, 4), *(p for a, n in copies for p in range(a, a+n, 4))]
        for pc in pcs:
            w = self.w(pc)
            if w >> 26 in (2, 3):
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                self.assertTrue(lo <= t < hi or t in twins, f'{pc:08X} -> {t:08X}')

    # --- struct fields ----------------------------------------------------------------------
    def test_every_field_rewrite(self):
        for pc, old, new, why in H.FIELDS:
            o, n = word(self.orig, pc-H.OLD), self.w(pc)
            self.assertEqual(o & 0xFFFF, old, (hex(pc), why))
            self.assertEqual(n, (o & 0xFFFF0000) | new, (hex(pc), why))
        self.assertEqual(len(H.FIELDS), 4)
        self.assertEqual(H.NODE4, 0x34C)

    def test_fields_cover_the_independent_scan(self):
        rows = _research('fieldflow').analyse()
        pcs = {pc for pc, *_ in H.FIELDS}
        need = set()
        for pc, op, imm, tag in rows:
            if tag == 'obj' and imm in (0x0C, 0x10, 0x14, 0x18, 0x1C, 0x70, 0x74, 0xF0):
                need.add(pc)
            elif tag == 'obj+0xc':
                need.add(pc)
            elif tag == 'obj+0xc+0x4dc':
                self.assertEqual(imm, 4, f'{pc:08X}: node-4 mesh field {imm:#x} not checked')
            elif tag.startswith('obj+0xc+0x4dc+0x4'):
                self.assertIn(imm, (0x200, 0x202, 0x204), hex(pc))          # point 64 + index, x/y/z
            else:
                self.fail(f'unexpected tagged access {pc:08X} {tag} {imm:#x}')
        self.assertEqual(need, pcs)
        self.assertFalse([r for r in rows if r[3] in ('char', 'ctab')])         # no character access

    def test_node4_is_a_76_point_list(self):
        nodes = _research('stage_model_nodes')
        self.assertEqual(nodes.types[4][0], 3)
        self.assertEqual(struct.unpack_from('<i', nodes.b, nodes.types[4][1]+8)[0], 76)
        self.assertEqual([t for i, (t, *_) in sorted(nodes.types.items())], [1, 1, 1, 1, 3]+[1]*9)
        b = self.kids[8]                                    # converted model keeps type 3 as is
        self.assertEqual(f.conv.M.parse_model(b)[2], len(b))
        # 801E18CC reads points 64 + index (index < 12: the first loop of 801E17B4 clears 12 objects)
        self.assertEqual(word(self.orig, 0x801E17E8-H.OLD), 0x2842000C)      # slti v0, v0, 12

    def test_unchanged_except_explained(self):
        fields = {pc for pc, *_ in H.FIELDS} | {pc for pc, _ in H.SFX_SITES}
        changed = [pc for pc in range(H.OLD, H.OLD+self.size & ~3, 4) if word(self.orig, pc-H.OLD) != self.w(pc)]
        for pc in changed:
            o, n = word(self.orig, pc-H.OLD), self.w(pc)
            if pc in fields:
                continue
            if o >> 26 in (2, 3):
                self.assertEqual(o >> 26, n >> 26, hex(pc))
            else:
                self.assertEqual(o >> 16, n >> 16, f'{pc:08X}: {o:08X} -> {n:08X}')
                self.assertTrue(H.CODE <= pc < H.END_CODE, hex(pc))
        bss = self.full[H.OLD+self.size-H.BASE:H.OLD+self.size+self.bss-H.BASE]
        self.assertEqual(bss, bytes(len(bss)), 'bss ships zeroed')
        tail = self.full[H.END_CODE-H.BASE:H.OLD+self.size-H.BASE]
        self.assertEqual(tail, self.orig[H.END_CODE-H.OLD:self.size], 'literal data unchanged')

    # --- camera -----------------------------------------------------------------------------
    def test_camera_uses_shared_presentation(self):
        from bag1_camera_policy import capped_words   # 2026-11-27: BAG1's score range, no cap
        cam, c = int(self.report['camera_base'], 16), self.report['camera_c']
        update, angle = int(c['FridaCamera_Update'], 16), int(c['FridaCamera_Angle'], 16)
        self.assertEqual(self.slots[0x80013E18], 0x0C000000 | (update >> 2) & 0x3FFFFFF)
        for a, old, new in capped_words('Heat (BAG1) - Stage', cam):
            self.assertEqual(self.at(a), old, hex(a))       # BAG1's own word
        old_angle = int(self.report['camera']['angle'], 16)
        self.assertEqual(struct.unpack('<II', self.at(old_angle, 8)), (0x08000000 | (angle >> 2) & 0x3FFFFFF, 0))
        code = self.at(update, int(c['bytes']))
        consts = {w & 0xFFFF for w in struct.unpack(f'<{len(code)//4}I', code) if w >> 26 in (9, 10, 11)}
        self.assertFalse(consts & {149, 150}, 'intro hold must come from the path header, not a fixed 150')
        from test_stage_actor_scale import execute       # 2026-11-27: BAG1's eye Y, no clamp
        state = int(self.report['camera']['state'], 16)
        shadow = lambda old: state+old-0x800612B0
        for y in (-2548, 0, 127, 128, 900):
            m = {}
            def put(a, v):
                for i, b in enumerate(struct.pack('<I', v & 0xFFFFFFFF)): m[a+i] = b
            get = lambda a: int.from_bytes(bytes(m.get(a+i, 0) for i in range(4)), 'little', signed=True)
            for a, v in ((shadow(0x80061418), -811), (shadow(0x80061418)+4, y), (shadow(0x80061418)+8, 2100),
                         (shadow(0x80061398), -700), (shadow(0x80061398)+4, 700), (shadow(0x80061438), 0)):
                put(a, v)
            calls = []
            execute(self.at(angle, 0x100), m, angle, calls, angle)
            self.assertEqual([get(0x8005E538+i*4) for i in range(3)], [-811, y, 2100])
            self.assertEqual(calls, [0x80017998])

    def test_intro_path_and_28_camera_paths(self):
        import build_frida_stage as bfs
        paths = bfs.clip_list(self.kids[-1])
        self.assertEqual(len(paths), 28)
        own = bfs.clip_list(H.source()[9])
        self.assertEqual(len(own), 1)
        self.assertEqual(paths[0], own[0])
        self.assertEqual(struct.unpack_from('<H', paths[0])[0], 180)
        self.assertEqual(self.report['intro_frames'], 180)
        common = bfs.clip_list(H.source('DFS1/G_COMM_E.DFS')[0])
        self.assertEqual(paths[1:22], common)
        heat = bfs.clip_list(f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])[-1])
        self.assertEqual(paths[22:28], heat[22:28], 'native result paths at 22..27')
        self.assertTrue(all(struct.unpack_from('<H', p)[0] == 60 for p in paths[24:27]))

    def camera_run(self, setup):
        from build_frida_stage import clip_list
        c = self.machine()
        c.blob(0x80110000, clip_list(self.kids[-1])[0])
        c.put(0x80100500, 0x80110000); c.put(0x800C0200+0xA4, 0x80100500)
        c.put(0x8008A2C8, 0x800C0200); c.put(0x8006EE8C, 1); c.put(0x8005FB5A, 600, 2)
        setup(c)
        c.run(int(self.report['camera_c']['FridaCamera_Update'], 16))
        return c

    def pose(self, c):
        return [self.cpu.signed(c.get(a+4*i)) for a in (0x8005E538, 0x8005E4A8) for i in range(3)]

    def test_intro_ends_on_the_bag1_home_shot(self):
        # BAG1 80019774: path 0 over 300 ticks, 30-tick blend to eye (0,752,4000) -> (0,752,0), held.
        extras = int(self.report['camera']['extras'], 16)
        poses = []
        for ticks in (0, 150, 299, 340):
            def setup(c, t=ticks):
                c.put(XA_CLOCK, 400); c.put(extras+0xF0, t)
            poses.append(self.pose(self.camera_run(setup)))
        self.assertEqual(poses[-1], [0, 752, 4000, 0, 752, 0])
        self.assertNotEqual(poses[0], poses[1], 'the fly-in must advance along his path')
        self.assertTrue(all(abs(v) < 30000 for p in poses for v in p), poses)

    def test_restarted_match_replays_the_intro(self):
        # Pause RETRY / CONTINUE / Practice RETRY zero g_MatchTimer without reloading the stage.
        extras = int(self.report['camera']['extras'], 16)
        for timer, last, restarted in ((9, 433, True), (434, 433, False), (0, 0, False)):
            def setup(c):
                c.put(XA_CLOCK, 0); c.put(MATCH_TIMER, timer)
                c.put(extras+0xF0, 330); c.put(extras+0xF8, last)
            c = self.camera_run(setup)
            self.assertEqual(c.get(extras+0xF8), timer)
            self.assertEqual(c.get(extras+0xF0), 1 if restarted else 330)
            self.assertEqual(self.pose(c)[:3] == [0, 752, 4000], not restarted)

    def test_attacks_stay_with_the_bag1_director(self):
        extras = int(self.report['camera']['extras'], 16)
        # 2026-11-27 (BAG1_CAMERA.md item 4): BAG1's per-side records from BAG2's per-side states, not the shared
        # owner byte 8005E525: attack_state +0x2C -> 0x08; last_attacker +0x2F != 0xFF with recover_bars +0x22 > 0 -> 0x80.
        MS = 0x8005FC18
        cases = [(side, kind) for side in (0, 1) for kind in ('idle', 'attack', 'down')]
        for side, kind in cases:
            def setup(c):
                c.put(XA_CLOCK, 1000); c.put(extras+0x90, 0, 2)
                for s in (0, 1):
                    c.put(MS + 0x32 * s + 0x2F, 0xFF, 1)
                m = MS + 0x32 * side
                if kind == 'attack':
                    c.put(m + 0x2C, 1, 1)
                elif kind == 'down':
                    c.put(m + 0x2F, side ^ 1, 1); c.put(m + 0x22, 2, 2)
            c = self.camera_run(setup)
            want = {'idle': 0, 'attack': 8, 'down': 0x80}[kind]
            self.assertEqual(c.get(extras+0x46+0x14*side, 2), want, (side, kind))
            self.assertEqual(c.get(extras+0x46+0x14*(side ^ 1), 2), 0, (side, kind))
            self.assertNotEqual(c.get(extras+0x90, 2), 0, f'{side} {kind}: director bypassed')


    def test_director_exit_reaches_bag1s_event_handlers(self):
        # BAG1's win, lose and Fever handlers start at 80018CB4, in place (user requests 2026-11-02).
        from frida_camera import START, EVENTS_START
        base = int(self.report['camera_base'], 16)
        self.assertEqual(self.w(base + EVENTS_START - START) >> 26, 15, 'the handlers start with BAG1 lui v0')

    def test_slot_addresses_equal_hamms_table(self):
        src = (ROOT/'tools/hamm_stage.py').read_text()
        hamm = re.findall(r'(0x8[0-9A-Fa-f]{7}):', src[src.index('slots={'):src.index('report.update')])
        self.assertEqual([int(k, 16) for k in hamm], list(self.slots))
        s = self.slots
        self.assertEqual((s[0x8005674C], s[0x80056750], s[0x80056754]), (1536, 1536, 1536))
        self.assertEqual(s[0x80055F64], H.TEX)
        self.assertEqual(s[0x8004F280], H.BASE+0x40)
        self.assertEqual([s[k] for k in (0x80052E50, 0x80052E80, 0x80052EB0, 0x80052EE0)],
                         [H.BASE, H.BASE+4, H.BASE+0xC, H.BASE+0x14])
        self.assertEqual(s[0x80052F10], stage_bonus_bridge.ADDRESS)     # lamp bonus request, as native stages
        self.assertEqual(self.at(s[0x80052F10], len(stage_bonus_bridge.CODE)), stage_bonus_bridge.CODE)
        self.assertEqual(self.at(s[0x80052F78], 8), struct.pack('<II', 0x03E00008, 0))
        self.assertEqual(len(s), 14)

    def test_package_fits_the_stage_window(self):
        end = H.BASE+len(self.full)
        self.assertEqual(int(self.report['end'], 16), end)
        self.assertLessEqual(end, H.PACKAGE_LIMIT)                     # the VS loading stack is above it
        self.assertEqual(end, H.OLD+self.size+self.bss)                # his body + bss come last
        self.assertEqual(struct.unpack_from('<II', self.kids[0], 4), (len(self.full), 0))
        self.assertEqual(H.OLD+self.size+self.bss, 0x801E6944)         # 0x3279 + 0x1F1B
        self.assertEqual(int(self.report['copies']['80035A30'], 16), H.PRIVATE)
        camera_end = int(self.report['camera_c']['base'], 16)+self.report['camera_c']['bytes']
        self.assertLessEqual(camera_end, H.OLD)                        # copies + camera stay in the gap

    def test_package_children(self):
        fk = H.source()
        self.assertEqual(len(self.kids), 10)
        self.assertEqual(self.kids[2:8], fk[2:8])                  # six TIMs in record order
        self.assertEqual(self.kids[1][:4], b'SEDT')
        rec = self.at(H.TEX, 7*48)
        for i in range(6):
            self.assertEqual(struct.unpack_from('<I2B4h', rec, 48*i), (0x80010D54, 0, 0, -1, -1, -1, -1))
        self.assertEqual(struct.unpack_from('<I', rec, 6*48)[0], 0x80010D50)
        # BAG1's own record block has six records and a terminator (next stage's at 800580F4)
        self.assertEqual(word(self.bag1, 0x80058F94-0x80010000), H.TEX_RECORDS)
        self.assertEqual(word(self.bag1, 0x80058F98-0x80010000), H.TEX_RECORDS+7*48)

    def test_tims_stay_in_the_native_stage0_vram(self):
        # His pixels fill the six stage pages 512..895 x 0..255 that native stage 0 (row 234) loads,
        # his CLUTs sit in its CLUT block 960..1023 x 32..62.
        tims = _research('stage_tims')
        mine = tims.rects(self.kids)
        native = tims.rects(f.kids(f.kids(f.BAG2_BIN.read_bytes())[234]))
        self.assertEqual([r[3] for r in mine], [(512+64*i, 0, 64, 256) for i in range(6)])
        self.assertEqual({r[3] for r in mine}, {r[3] for r in native if r[3][2]})
        nx = [c for *_, c, _, _ in native]
        lo_y, hi_y = min(c[1] for c in nx), max(c[1]+c[3] for c in nx)
        for i, fl, clut, pix, bpp in mine:
            x, y, w, h = clut
            self.assertTrue(960 <= x and x+w <= 1024 and lo_y <= y and y+h <= hi_y, (i, clut))

    def test_chart_and_hype(self):
        start, frames, beats, sections = self.report['chart']
        self.assertEqual((start, frames, beats), (816, 6565, 256))
        self.assertEqual(sum(n for n, t in sections), 256)
        self.assertEqual(self.at(H.BASE+0x40, 8), struct.pack('<4H', 816, 6565, 256, 0))
        draw = self.full[0x500:0x700]
        ws = struct.unpack(f'<{len(draw)//4}I', draw)
        self.assertIn(0x28000000 | 9 << 21 | 11 << 16 | H.HYPE1, ws)          # slti t3, t1, 5000
        self.assertTrue({0x24000000 | 11 << 16 | H.HYPE2, 0x34000000 | 11 << 16 | H.HYPE2} & set(ws))
        self.assertIn(0x28000000 | 14 << 21 | 25 << 16 | beats, ws)           # slti t9, t6, 256
        self.assertEqual(self.report['stage_mapped']['80068714'], f'{H.HYPE:08X}')
        self.assertEqual(self.report['stage_mapped']['800979D0'], f'{H.HYPE_PREV:08X}')

    def test_song_duration_entry_can_outlast_the_chart(self):
        # Integration sizes the XA duration entry: ceil(sectors / 18.75) seconds must pass the last beat.
        start, frames, beats, _ = self.report['chart']
        sectors = 2588                                     # USA DANCEXA1 channel 0 (research note)
        seconds = math.ceil(sectors/18.75)
        self.assertEqual(seconds, 139)
        self.assertGreater(seconds*60, start+frames)


if __name__ == '__main__':
    unittest.main()
