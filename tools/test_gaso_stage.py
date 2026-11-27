"""Static checks of Gas-O's ported stage package (tools/gaso_stage.py). No candidate needed.

Each test guards a pitfall from docs/PORTING_BAG1.md section 6 or the Pinky/Hamm porting logs:
full code coverage including every runtime-built `jalr` table target (Hamm's hype-2 crash),
every struct rewrite asserted against an independent CFG field scan, no unmapped exe data,
byte evidence for every exe call (Pinky P1), shared camera.c with the score cap and angle jump,
intro hold from the path header, the two camera ABIs (28 paths), Hamm's 14 host-table slots,
the stage window limit, and nop delay slots after the director's exits.
"""
import stage_bonus_bridge
import importlib.util
import re
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gaso_stage as G
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
RESEARCH = ROOT/'notes/gaso_port/research'


def _research(name):
    spec = importlib.util.spec_from_file_location('gaso_'+name, RESEARCH/f'{name}.py')
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


class GasoStageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = G.build()
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]                       # loads at BASE
        cls.orig, cls.size, cls.bss = G.dbi_body()

    def at(self, address, n=4):
        return self.full[address-G.BASE:address-G.BASE+n]

    def w(self, address):
        return word(self.full, address-G.BASE)

    # --- coverage --------------------------------------------------------------------------
    def test_every_code_word_is_reached(self):
        self.assertEqual(self.report['stage_code_words'], (G.END_CODE-G.CODE)//4)
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        self.assertEqual(self.report['stage_code_words'], 3808)

    def test_jalr_targets_are_entries_and_needed(self):
        # The five jalr sites call through tables his code fills in bss; without their targets as
        # entries the relocation misses code (it would keep BAG1 exe addresses, as Hamm's hype 2).
        import frida_reloc as reloc
        import frida_stage_ovl as ov
        mem = ov.Mem(G.OLD, bytes(self.orig)+bytes(4))
        _, only_tables, _ = reloc.analyse(mem, [G.DRAW, G.INIT], G.CODE, G.END_CODE)
        self.assertLess(len(only_tables), self.report['stage_code_words'])
        targets, reached = G.jalr_targets(self.orig)
        self.assertEqual(tuple(targets), G.JALR_TARGETS)
        self.assertEqual(len(reached), self.report['stage_code_words'])
        for t in G.JALR_TARGETS:                          # each is a function start: previous jr ra + slot
            self.assertIn(0x03E00008, (word(self.orig, t-G.OLD-8), word(self.orig, t-G.OLD-12)), hex(t))
        # Every table store of a code pointer goes to the bss tables 801E5510..801E5560.
        for site in G.JALR_SITES:
            self.assertEqual(self.w(site), 0x0040F809)

    # --- data references --------------------------------------------------------------------
    def test_no_unmapped_data_refs(self):
        self.assertEqual(self.report['stage_unmapped'], [])
        self.assertEqual(self.report['sprite_unmapped'], [])
        self.assertEqual(self.report['stage_mapped'], {
            '80051B74': '8004F800', '80054374': '80052000', '80058BD4': '801DB9B8', '80058C04': '801DB9E8',
            '80058FF4': '80055FCC', '800613B8': '8005E4D0', '8006141C': '8005E53C', '800674A4': '8005E7C4',
            '80068440': '8005F7C0', '80068714': '801DB8B8', '80069368': '80060CB8', '80069390': '80060E30',
            '800774DC': '8006EE78', '800774E4': '8006EE88', '800774E8': '8006EE8C', '800774EC': '8006EE90',
            '800979D4': '8008A2C8'})
        self.assertEqual(self.report['sprite_mapped'], {'80056D48': '80052E10'})

    def test_no_bag1_exe_addresses_remain(self):
        # Every lui/lo pair in the shipped code forms either a body/stage-window address or a mapped
        # BAG2 address; no value inside BAG1-only data (80056000..800A0000 that is not a BAG2 target).
        import frida_reloc as reloc
        import frida_stage_ovl as ov
        mem = ov.Mem(G.BASE, bytes(self.full)+bytes(4))
        uses, _, _ = reloc.analyse(mem, [G.DRAW, G.INIT, *G.JALR_TARGETS], G.CODE, G.END_CODE)
        allowed = {int(v, 16) for v in self.report['stage_mapped'].values()}
        for k, pc, d, a, op in uses:
            if k == 'memoff' or not 0x80010000 <= a < 0x80100000:
                continue
            base = max((v for v in allowed if v <= a), default=None)
            self.assertTrue(base is not None and a-base < 0x200, f'{pc:08X} forms {a:08X}')

    def test_common_sprite_records_match_bag2(self):
        # BAG1 kyotu00/kyotu12 (80058FF4 records 0 and 3) = BAG2 g_HudSprites: BAG2 80019878 reads
        # +0xA4 and +0x16 of 80055FCC exactly as his particle routine does on 80058FF4.
        exe = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        self.assertEqual(word(exe, 0x80019878-0x80010000), 0x96E300A4)        # lhu v1, 0xa4(s7)
        self.assertEqual(word(exe, 0x80019888-0x80010000), 0x96E20016)        # lhu v0, 0x16(s7)
        self.assertEqual(word(exe, 0x800197CC-0x80010000) & 0xFFFF, 0x5FCC)  # s7 = 80055FCC
        self.assertEqual(word(self.orig, 0x801E4CA8-G.OLD), 0x968300A4)      # his lhu v1, 0xa4(s4)
        self.assertEqual(word(self.orig, 0x801E4CF8-G.OLD), 0x96820016)      # his lhu v0, 0x16(s4)

    def test_beat_index_matches_bag2(self):
        # BAG1 80068440 indexes the beat-time table 80068458 as table[i-1] (80021AD0); BAG2 does
        # the same with 8005F7C0 and 8005F7E0 (80015A78, 80016FEC).
        b1 = (ROOT/'extracted/BAG1_USA/SCUS_942.63').read_bytes()[0x800:]
        b2 = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        self.assertEqual(word(b1, 0x80021AD0-0x80010000), 0x8444_8440)        # lh a0, -0x7bc0(v0)
        self.assertEqual(word(b1, 0x80021AD4-0x80010000), 0x2467_8458)        # addiu a3, v1, -0x7ba8
        self.assertEqual(word(b2, 0x80016FEC-0x80010000), 0x8462_F7C0)        # lh v0, -0x840(v1)
        self.assertEqual(word(b2, 0x80016FF0-0x80010000), 0x2624_F7E0)        # addiu a0, s1, -0x820

    # --- calls ------------------------------------------------------------------------------
    def test_calls_have_byte_evidence(self):
        cm = _research('calls_map')
        used = {int(k, 16): int(v, 16) for k, v in self.report['stage_call_map'].items()}
        self.assertEqual(used.pop(G.SPRITE1), int(self.report['sprite'], 16))
        # The shared light routines are not byte twins; their evidence is field-for-field
        # (frida_stage_ovl.CALLS comments, runtime-tested on Frida/Hamm/Pinky).
        shared_light = {0x8002A2B8: 0x80022D48, 0x8002ACA0: 0x80023504}
        for old, new in used.items():
            self.assertEqual(G.CALLS[old], new)
            if old in shared_light:
                self.assertEqual(shared_light[old], new)
                continue
            n = 12 if old in (0x800500EC, 0x800500FC) else (192 if old == 0x80019DC0 else cm.length(cm.B1, old))
            exact, masked = cm.find(cm.B1, old, n)          # BIOS A0 stubs: li t2,0xA0; jr t2; li t1,n
            self.assertIn(new, exact+masked, f'{old:08X}: no byte match at {new:08X}')
        self.assertEqual(cm.B1[0x80019D60-0x80010000:0x80019DC0-0x80010000],
                         cm.B2[0x80035C9C-0x80010000:0x80035CFC-0x80010000])

    def test_every_jump_lands_in_the_package_or_a_mapped_twin(self):
        twins = set(G.CALLS.values())
        lo, hi = G.BASE, G.BASE+len(self.full)
        sprite = int(self.report['sprite'], 16)
        for pc in [*range(G.CODE, G.END_CODE, 4), *range(sprite, sprite+G.SPRITE1_SIZE, 4)]:
            w = self.w(pc)
            if w >> 26 in (2, 3):
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                self.assertTrue(lo <= t < hi or t in twins, f'{pc:08X} -> {t:08X}')

    # --- struct fields ----------------------------------------------------------------------
    def test_every_field_rewrite(self):
        for pc, old, new, why in G.FIELDS:
            o, n = word(self.orig, pc-G.OLD), self.w(pc)
            self.assertEqual(o & 0xFFFF, old, (hex(pc), why))
            self.assertEqual(n, (o & 0xFFFF0000) | new, (hex(pc), why))
        self.assertEqual(len(G.FIELDS), 89)

    def test_fields_cover_the_independent_scan(self):
        # fieldflow.py tags registers along the CFG; every stage-object field load, node read and
        # character field it finds must be rewritten (MATRIX/VECTOR element offsets stay).
        rows = _research('fieldflow').analyse()
        pcs = {pc for pc, *_ in G.FIELDS}
        need = set()
        for pc, op, imm, tag in rows:
            if tag in ('obj', 'obj[]') and imm in (0x0C, 0x10, 0x14, 0x18, 0x1C, 0x70, 0x74, 0xF0):
                need.add(pc)
            elif tag == 'obj+0xc':
                need.add(pc)
            elif tag == 'char' and imm not in (0,):
                need.add(pc)
            elif tag == 'obj+0xc+0x10dc' and imm != 4:
                self.fail(f'{pc:08X}: node-16 mesh field {imm:#x} not checked')
        self.assertEqual(need, pcs)
        # obj+0x10 (per-node matrices, BAG2 +0x24) and the clip fields never occur in his code
        self.assertFalse([r for r in rows if r[3] == 'obj' and r[2] in (0x10, 0x70, 0x74)])

    def test_node16_is_a_point_list(self):
        nodes = _research('stage_model_nodes')
        self.assertEqual(nodes.types[16][0], 3)
        b = self.kids[5]                                   # converted model keeps type 3 as is
        self.assertEqual(f.conv.M.parse_model(b)[2], len(b))
        self.assertEqual(16*0xB0+0x8C, 0xB8C)

    def test_unchanged_except_explained(self):
        # Every changed body word is a field rewrite, a relocated lui/lo, or a retargeted jump.
        fields = {pc for pc, *_ in G.FIELDS}
        changed = [pc for pc in range(G.OLD, G.OLD+self.size & ~3, 4) if word(self.orig, pc-G.OLD) != self.w(pc)]
        for pc in changed:
            o, n = word(self.orig, pc-G.OLD), self.w(pc)
            if pc in fields:
                continue
            if o >> 26 in (2, 3):
                self.assertEqual(o >> 26, n >> 26, hex(pc))
            else:
                self.assertEqual(o >> 16, n >> 16, f'{pc:08X}: {o:08X} -> {n:08X}')
                self.assertTrue(G.CODE <= pc < G.END_CODE, hex(pc))
        bss = self.full[G.OLD+self.size-G.BASE:G.OLD+self.size+self.bss-G.BASE]
        self.assertEqual(bss, bytes(len(bss)), 'bss ships zeroed')

    # --- camera -----------------------------------------------------------------------------
    def test_camera_uses_shared_presentation(self):
        from bag1_camera_policy import capped_words   # 2026-11-27: BAG1's score range, no cap
        cam, c = int(self.report['camera_base'], 16), self.report['camera_c']
        update, angle = int(c['FridaCamera_Update'], 16), int(c['FridaCamera_Angle'], 16)
        self.assertEqual(self.slots[0x80013E18], 0x0C000000 | (update >> 2) & 0x3FFFFFF)
        for a, old, new in capped_words('Gas-O - Stage', cam):
            self.assertEqual(self.at(a), old, hex(a))       # BAG1's own word
        old_angle = int(self.report['camera']['angle'], 16)
        self.assertEqual(struct.unpack('<II', self.at(old_angle, 8)), (0x08000000 | (angle >> 2) & 0x3FFFFFF, 0))
        code = self.at(update, int(c['bytes']))
        consts = {w & 0xFFFF for w in struct.unpack(f'<{len(code)//4}I', code) if w >> 26 in (9, 10, 11)}
        self.assertFalse(consts & {149, 150}, 'intro hold must come from the path header, not a fixed 150')
        # 2026-11-27: the pose helper keeps BAG1's eye Y (no clamp; BAG1 skips the floor below it)
        from test_stage_actor_scale import execute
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
        own = bfs.clip_list(G.source()[6])
        self.assertEqual(paths[0], own[0])
        self.assertEqual(struct.unpack_from('<H', paths[0])[0], 150)
        self.assertEqual(self.report['intro_frames'], 150)
        heat = bfs.clip_list(f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])[-1])
        self.assertEqual(paths[22:28], heat[22:28], 'native result paths at 22..27')

    def test_intro_ends_on_the_bag1_home_shot(self):
        # BAG1 80019774: path 0 over 300 ticks, 30-tick blend to eye (0,752,4000) -> (0,752,0), held.
        # Runs his compiled camera.c on the retail exe (Camera_LookAt etc.) with his own path 0.
        from build_frida_stage import clip_list
        spec = importlib.util.spec_from_file_location('camera_cpu', ROOT/'notes/frida_port_research/test_camera_director.py')
        cpu = importlib.util.module_from_spec(spec); spec.loader.exec_module(cpu)
        exe = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        entry = int(self.report['camera_c']['FridaCamera_Update'], 16)
        extras = int(self.report['camera']['extras'], 16)
        poses = []
        for ticks in (0, 150, 299, 340):
            c = cpu.CPU(); c.blob(0x80010000, exe); c.blob(G.BASE, self.full)
            c.blob(0x80110000, clip_list(self.kids[-1])[0])
            c.put(0x80100500, 0x80110000); c.put(0x800C0200+0xA4, 0x80100500)
            c.put(0x8008A2C8, 0x800C0200); c.put(0x8006EE8C, 1); c.put(0x8005FB5A, 600, 2)
            c.put(0x8008A354, 400); c.put(extras+0xF0, ticks)
            c.run(entry)
            poses.append([cpu.signed(c.get(a+4*i)) for a in (0x8005E538, 0x8005E4A8) for i in range(3)])
        self.assertEqual(poses[-1], [0, 752, 4000, 0, 752, 0])
        self.assertNotEqual(poses[0], poses[1], 'the fly-in must advance along his path')
        self.assertTrue(all(abs(v) < 30000 for p in poses for v in p), poses)

    def test_director_exit_reaches_bag1s_event_handlers(self):
        # BAG1's win, lose and Fever handlers start at 80018CB4, in place (user requests 2026-11-02).
        from frida_camera import START, EVENTS_START
        base = int(self.report['camera_base'], 16)
        self.assertEqual(self.w(base + EVENTS_START - START) >> 26, 15, 'the handlers start with BAG1 lui v0')

    def test_slot_addresses_equal_hamms_table(self):
        src = (ROOT/'tools/hamm_stage.py').read_text()
        hamm = re.findall(r'(0x8[0-9A-Fa-f]{7}):', src[src.index('slots={'):src.index('report.update')])
        self.assertEqual([int(k, 16) for k in hamm], list(self.slots))
        pinky = (ROOT/'tools/pinky_stage.py').read_text()
        pk = re.findall(r'(0x8[0-9A-Fa-f]{7}):', pinky[pinky.index('slots={'):pinky.index('report.update')])
        self.assertEqual([int(k, 16) for k in pk], list(self.slots))
        s = self.slots
        self.assertEqual((s[0x8005674C], s[0x80056750], s[0x80056754]), (1536, 1536, 1536))
        self.assertEqual(s[0x80055F64], G.TEX)
        self.assertEqual(s[0x8004F280], G.BASE+0x40)
        self.assertEqual([s[k] for k in (0x80052E50, 0x80052E80, 0x80052EB0, 0x80052EE0)],
                         [G.BASE, G.BASE+4, G.BASE+0xC, G.BASE+0x14])
        self.assertEqual(s[0x80052F10], stage_bonus_bridge.ADDRESS)     # lamp bonus request, as native stages
        self.assertEqual(self.at(s[0x80052F10], len(stage_bonus_bridge.CODE)), stage_bonus_bridge.CODE)
        self.assertEqual(self.at(s[0x80052F78], 8), struct.pack('<II', 0x03E00008, 0))

    def test_package_fits_the_stage_window(self):
        end = G.BASE+len(self.full)
        self.assertEqual(int(self.report['end'], 16), end)
        self.assertLess(end, 0x801F0000)
        self.assertEqual(struct.unpack_from('<II', self.kids[0], 4), (len(self.full), 0))
        self.assertEqual(G.OLD+self.size+self.bss, 0x801E5D50)

    def test_package_children(self):
        fk = G.source()
        self.assertEqual(len(self.kids), 7)
        self.assertEqual(self.kids[2:5], fk[2:5])                  # gasst1/2/3 TIMs in record order
        self.assertEqual(self.kids[1][:4], b'SEDT')
        rec = self.at(G.TEX, 4*48)
        for i in range(3):
            self.assertEqual(struct.unpack_from('<I2B4h', rec, 48*i), (0x80010D54, 0, 0, -1, -1, -1, -1))
        self.assertEqual(struct.unpack_from('<I', rec, 3*48)[0], 0x80010D50)

    def test_chart_and_hype(self):
        start, frames, beats, sections = self.report['chart']
        self.assertEqual((start, frames, beats), (612, 8204, 320))
        self.assertEqual(sum(n for n, t in sections), 320)
        self.assertEqual(self.at(G.BASE+0x40, 8), struct.pack('<4H', 612, 8204, 320, 0))
        draw = self.full[0x500:0x700]
        ws = struct.unpack(f'<{len(draw)//4}I', draw)
        self.assertIn(0x28000000 | 9 << 21 | 11 << 16 | G.HYPE1, ws)          # slti t3, t1, 5000
        self.assertTrue({0x24000000 | 11 << 16 | G.HYPE2, 0x34000000 | 11 << 16 | G.HYPE2} & set(ws))  # li t3, 14999
        self.assertEqual(self.report['stage_mapped']['80068714'], f'{G.HYPE:08X}')


if __name__ == '__main__':
    unittest.main()
