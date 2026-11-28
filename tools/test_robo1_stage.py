"""Checks of BAG1 Robo-Z's ported stage package (tools/robo1_stage.py) and its stage-11 C. No candidate needed.

NEW CE test (2026-11-14, Robo-Z (1G)). Run from tools/: python -m unittest test_robo1_stage
(the PS1 compiler: tools/toolchains/psn00bsdk-0.24/bin or BAG2_MIPS_BIN, as every C build).

Static: the chart, full coverage with both runtime jump tables as entries (Hamm's hype-2 class), no unrelocated lo
half (Hiro's spilled lui; his own spilled t0 at 801E2334/44), no unmapped exe data, the node-stride hooks (Kelly's
hang class), the colour-matrix map, SFX renumbering, the director's actor tests and fake stage reads, no type-2 node,
PACKAGE_LIMIT, Gas-O's host values except the per-frame call, the g_Roster reads kept out of the relink.
Executed (unicorn, the built package at its load address): the boss predicate for every game type / debug route /
side / roster value, the placement and scale of 1P (boss either side) and VS, the once-per-bind guard, the rise,
the giant query, the trampolines, the path table and the mirrored intro; since 2026-11-19 the landing's crash and
shake, BAG2's camera shake on the director's pose and the small-dancer camera lift.
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import robo1_stage as S
import bag1_stage_research as research
import build_frida_model as f
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_29, UC_MIPS_REG_31

BAG1_EXE = Path(__file__).resolve().parents[1]/'extracted/BAG1_USA/SCUS_942.63'
SENTINEL = 0x80001000
REG = {n: i for i, n in enumerate(S.REGNAMES)}
# Studio addresses the C reads (the unrelinked package runs against them here)
GAME_TYPE, ACTIVE_SIDE, PLAYER_CHAR, DEBUG_ROUTE = 0x8005E6A4, 0x8005FBB8, 0x8005FB90, 0x8002ED48
ACTORS, STAGE_PTR, XA_CLOCK, BEATS, SONG_START = 0x80060E30, 0x8008A2C8, 0x8008A354, 0x8005F7E0, 0x8005FB5A
NATIVE_SCALE = 0x80052C7C
STAGE_OBJ, NODES, MESH, PATH_LIST = 0x80100000, 0x80101000, 0x80102000, 0x80103000
ACTOR_AT = (0x80110000, 0x80114000, 0x80118000, 0x8011C000)     # side0, side0 companion, side1, side1 companion
CAMERA_SHAKE, FRAME_STEP, EYE, TARGET, FEVER = 0x8005E4C8, 0x8006EE8C, 0x8005E538, 0x8005E4A8, 0x8005FC81   # NEW 2026-11-19
RESULT_POSES = 0x8005FBCA               # g_ResultPosesStarted (NEW 2026-11-28)
MATCH_TIMER = 0x8006EE78                # g_MatchTimer (NEW 2026-11-28)
LAST_TIMER = None                       # camera.c's last g_MatchTimer, set from the build report


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


class Emu:
    """The package at BASE in 2 MB of RAM (kseg0 -> physical 0); calls in `stubs` return at once (v0 = value)."""
    def __init__(self, full, stubs=()):
        self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.u.mem_map(0, 0x200000)
        self.write(S.BASE, full)
        self.calls = []
        self.stubs = dict(stubs)
        for a in self.stubs:
            self.u.hook_add(UC_HOOK_CODE, self._stub, begin=a, end=a)

    def _stub(self, uc, address, size, _):
        self.calls.append(address)
        v = self.stubs[address]
        if callable(v):
            v(self)
        elif v is not None:
            self.reg('v0', v)
        uc.reg_write(UC_MIPS_REG_PC, uc.reg_read(UC_MIPS_REG_RA))

    def reg(self, name, value=None):
        from unicorn import mips_const as m
        r = getattr(m, 'UC_MIPS_REG_' + str(REG[name]))
        if value is None:
            return self.u.reg_read(r)
        self.u.reg_write(r, value & 0xFFFFFFFF)

    def write(self, a, data):
        self.u.mem_write(a & 0x1FFFFF, bytes(data))

    def read(self, a, n):
        return bytes(self.u.mem_read(a & 0x1FFFFF, n))

    def put(self, a, v, n=4):
        self.write(a, (v & ((1 << 8*n)-1)).to_bytes(n, 'little'))

    def get(self, a, n=4, signed=True):
        return int.from_bytes(self.read(a, n), 'little', signed=signed)

    def call(self, entry, **regs):
        self.u.reg_write(UC_MIPS_REG_29, 0x801FF000)
        self.u.reg_write(UC_MIPS_REG_31, SENTINEL)
        for k, v in regs.items():
            self.reg(k, v)
        self.u.emu_start(entry, SENTINEL, count=2_000_000)
        return self.reg('v0')


class Robo1StageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = S.build()
        global LAST_TIMER                                                   # camera.c EXTRA+0xF8 (NEW 2026-11-28)
        LAST_TIMER = int(cls.report['camera']['extras'], 16) + 0xF8
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]
        cls.orig, cls.size, cls.bss = S.dbi_body()
        cls.stage = research.Stage('ROBO')
        cls.sym = {k: int(v, 16) for k, v in cls.report['camera_c'].items() if k not in ('base', 'bytes')}

    def at(self, address, n=4):
        return self.full[address-S.BASE:address-S.BASE+n]

    # ---------------------------------------------------------------- static
    def test_research_tool_agrees(self):
        s = self.stage
        self.assertEqual((s.id, s.draw, s.init, s.end), (S.BAG1_ID, S.DRAW, S.INIT, S.END_CODE))
        self.assertEqual(s.indirect(), [S.TYPE_JUMP, S.UV_JUMP])
        self.assertEqual(s.table, S.table_targets(self.orig)[0])

    def test_chart(self):
        cb, timing = S.chart()
        self.assertEqual(timing[:3], (818, 6768, 264))
        self.assertEqual(timing[3], S.SECTIONS+[(8, 0)])                  # the implicit 8-beat tail
        self.assertEqual(sum(n for n, _ in timing[3]), 264)
        self.assertEqual(self.at(S.CHART_AT, 0x40), cb)
        self.assertEqual(struct.unpack_from('<4H', cb), (818, 6768, 264, 0))
        secs = struct.unpack_from(f'<{len(timing[3])}H', cb, 8)
        self.assertEqual([(v & 255, v >> 8) for v in secs], [(n, 3 if t == 0 else t) for n, t in timing[3]])
        self.assertEqual(struct.unpack_from('<H', cb, 8+2*len(timing[3]))[0], 0xFFFF)
        self.assertEqual(self.slots[S.CHART_SLOT], S.CHART_AT)
        self.assertEqual(self.report['solo_ticks'], round(16*6768/264))

    def test_full_coverage_with_both_jump_tables(self):
        """Every code word is reached from DRAW, INIT and the twelve table targets; the tables keep their words
        (the body keeps its load address)."""
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        types, uvs = S.table_targets(self.orig)
        self.assertEqual(types, [0x801E318C, 0x801E364C, 0x801E3AE0, 0x801E4010, 0x801E41A0])
        self.assertEqual(uvs, [0x801E49AC, 0x801E49C8, 0x801E49D8, 0x801E4A0C, 0x801E4A50, 0x801E4A94, 0x801E4AF0])
        self.assertEqual(self.at(S.TYPE_TABLE, 20), self.orig[S.TYPE_TABLE-S.OLD:S.TYPE_TABLE-S.OLD+20])
        self.assertEqual(self.at(S.UV_TABLE, 28), self.orig[S.UV_TABLE-S.OLD:S.UV_TABLE-S.OLD+28])
        for jr, table in ((S.TYPE_JUMP, S.TYPE_TABLE), (S.UV_JUMP, S.UV_TABLE)):
            self.assertEqual(word(self.orig, jr-S.OLD), 0x00400008)                         # jr v0
            lo = table & 0xFFFF
            self.assertTrue(any(word(self.orig, jr-S.OLD-4*k) & 0xFFFF == lo for k in range(2, 8)), hex(jr))

    def test_no_unrelocated_lo_half(self):
        mapped = [int(k, 16) for k in self.report['stage_mapped']]
        body = self.full[S.OLD-S.BASE:]
        self.assertEqual(S.kitty.unrelocated_lo_halves(body, self.orig, mapped, S.CODE, S.END_CODE), [])
        for pc, _ in S.SPILLED_LO:
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, 0x2E10)

    def test_globals_mapped(self):
        m = self.report['stage_mapped']
        self.assertEqual(m['80068714'], f'{S.HYPE:08X}')
        self.assertEqual(m['80068704'], f'{S.FLAGS:08X}')
        self.assertEqual((m['80061560'], m['80067498'], m['8006872A']),
                         (f'{S.MODE:08X}', f'{S.SOUND_MODE:08X}', f'{S.PRACTICE_SIDE:08X}'))
        self.assertEqual(m['80058DE4'], f'{S.TEX:08X}')
        self.assertEqual(self.report['stage_unmapped'], [])
        self.assertEqual(self.report['copy_80035A30_unmapped'], [])
        # the emulated bytes are zero in the package: never Practice/Dance View, sounds on
        self.assertEqual(self.at(S.MODE, 8), bytes(8))

    def test_flag_bits(self):
        self.assertEqual(S.flag_tests(self.orig), [(0x801E24A0, 0x01), (0x801E2968, 0x01), (0x801E2988, 0x40)])

    def test_exe_calls_have_evidence(self):
        for old, new in self.report['stage_call_map'].items():
            old, new = int(old, 16), int(new, 16)
            if old == S.SFX_FIXED:
                self.assertEqual(new, S.BASE+0x100+(new-S.BASE-0x100))
                continue
            if old in dict(S.COPIES):
                self.assertEqual(new, int(self.report['copies'][f'{old:08X}'], 16))
                continue
            if old in (0x8002A2B8, 0x8002ACA0, 0x800350E4):
                self.assertEqual(new, S.ov.CALLS[old])
                continue
            _, exact, masked = research.twins(old)
            self.assertTrue(new in exact or new in masked, f'{old:08X} -> {new:08X}')

    def test_stage_object_fields(self):
        """The independent scan finds exactly: three node-type stores (hooks), the per-object matrices (rewritten)
        and their stores; character accesses only in the giant search (replaced) and the flash."""
        rows = research.fieldflow(self.stage, {S.DRAW: {4: 'obj'}})
        hooked = {s for s, _, _, _ in S.NODE_HOOKS}
        for pc, op, imm, tag in rows:
            tag = str(tag)
            if tag == 'obj':
                self.assertTrue(pc in hooked or pc == 0x801E434C, hex(pc))
            elif tag == 'obj+0xc[]':
                self.assertEqual((op, imm), ('sw', 0xF0), hex(pc))
            elif tag == 'obj+0x14[]':
                self.assertEqual(op, 'sw', hex(pc))
            elif tag == 'ctab':
                self.assertTrue(S.GIANT_SEARCH[0] <= pc < S.GIANT_SEARCH[1] or S.FLASH[0] <= pc < S.FLASH[1], hex(pc))
            elif tag == 'char':
                self.assertTrue(S.GIANT_SEARCH[0] <= pc < S.GIANT_SEARCH[1] or S.FLASH[0] <= pc < S.FLASH[1] or
                                pc in dict(S.SIDE0_CPU_SITES), hex(pc))
            else:
                self.fail(f'{pc:08X} {op} {imm:#x} {tag}')
        self.assertEqual(word(self.at(0x801E434C), 0) & 0xFFFF, 0x28)

    def test_node_hooks(self):
        """BAG1 index << 8 cannot become BAG2's 0xB0 stride: each site jumps to a hook (index * 176 + nodes, type
        +0xA0) and returns after the store."""
        shifts = [pc for pc, t in research.arg_accesses(self.stage) if t.startswith('sll')]
        self.assertEqual(shifts, [s+4 for s, _, _, _ in S.NODE_HOOKS])
        for i, (site, words, reg, ret) in enumerate(S.NODE_HOOKS):
            hook = int(self.report['hooks'][f'node{i}'], 16)
            self.assertEqual(word(self.at(site), 0), 0x08000000 | (hook >> 2) & 0x3FFFFFF)
            self.assertEqual(word(self.at(site+4), 0) & 0xFFFF, 0x20)
            for index in (0, 1, 12, 40):
                e = Emu(self.full)
                e.reg('v0', index); e.reg('v1', NODES)
                e.write(ret, struct.pack('<II', 0x03E00008, 0))              # stop at the return address
                e.call(hook)
                self.assertEqual(e.get(NODES+index*0xB0+0xA0), 1 if reg == 'v1' else 0)
                self.assertEqual(e.reg('v0'), NODES+index*0xB0)

    def test_colour_matrix(self):
        sites = S.colour_sites(self.orig)
        self.assertEqual(len(sites), S.COLOUR_SITES)
        for pc, old in sites:
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, old-0x4420+0x157C, hex(pc))
        self.assertEqual(word(self.at(0x801E5568), 0) & 0xFFFF, 0x159C)          # back colour

    def test_sfx(self):
        sfx = S.sfx_halfwords(self.orig)
        self.assertEqual(sfx, [(0x801E5BA4+2*i, 0x4B00+i) for i in range(5)])
        self.assertEqual(struct.unpack_from('<5H', self.at(0x801E5BA4, 10)), tuple(range(0x5000, 0x5005)))
        bank = self.kids[1]
        n = struct.unpack_from('<I', bank, 4)[0]; k = n//3
        t = struct.unpack_from(f'<{n}I', bank, 8)[2*k]
        ids = [struct.unpack_from('<H', bank, t+4+8*j)[0] for j in range(struct.unpack_from('<I', bank, t)[0])]
        self.assertEqual(ids, list(range(0x5000, 0x5006)))                      # bank 0 = his effects
        sfx_wrapper = int(self.report['stage_call_map']['80034F40'], 16)
        self.assertEqual(word(self.at(sfx_wrapper+16), 0), 0x08000000 | S.BAG2_SFX >> 2 & 0x3FFFFFF)

    def test_texture_records(self):
        recs = self.at(S.TEX, (S.TEX_COUNT+1)*48)
        self.assertEqual([word(recs, 48*i) for i in range(S.TEX_COUNT+1)], [0x80010D54]*8+[0x80010D50])
        e = BAG1_EXE.read_bytes()
        self.assertEqual(word(e, 0x80058F94+4*S.BAG1_ID-0x80010000+0x800), S.TEX_RECORDS)
        self.assertEqual(self.kids[2:10], S.source()[2:10])

    def test_model(self):
        model = self.kids[-2]
        nodes, _, _ = f.conv.M.parse_model(model)
        self.assertFalse([n for n in nodes if n.get('type') == 2], 'type-2 stage nodes vanish in BAG2')
        self.assertEqual(nodes[12].get('type'), 3)
        self.assertEqual(self.report['node12'], [[-1462, 1000, -1506], [1462, 1000, -1506]])

    def test_no_load_delay_hazards_in_the_stage_code(self):
        """No instruction reads a register loaded by the instruction just before it (R3000 load delay; DuckStation
        emulates it, unicorn does not). The roster reader once did (`lbu v1` then `sll v1`): the 1P boss never
        appeared at runtime (2026-11-14)."""
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
        md.detail = True
        start, end = S.BASE + 0x100, int(self.report['private_end'], 16)
        prev = None
        bad = []
        for off in range(start - S.BASE, end - S.BASE, 4):
            w = self.full[off:off + 4]
            ins = next(md.disasm(w, S.BASE + off), None)
            if ins is None:
                prev = None
                continue
            regs_read = {ins.reg_name(r) for r in ins.regs_read} | {ins.reg_name(o.reg) for o in ins.operands if o.type == 1}
            regs_read |= {ins.reg_name(o.mem.base) for o in ins.operands if o.type == 3}
            if prev is not None:
                loaded = prev
                if loaded in regs_read and not (ins.mnemonic.startswith('l') and ins.operands and ins.reg_name(ins.operands[0].reg) == loaded
                                                and loaded not in {ins.reg_name(o.mem.base) for o in ins.operands if o.type == 3}):
                    bad.append(hex(S.BASE + off))
            prev = None
            if ins.mnemonic in ('lb', 'lbu', 'lh', 'lhu', 'lw', 'lwl', 'lwr') and ins.operands:
                prev = ins.reg_name(ins.operands[0].reg)
        self.assertEqual(bad, [])

    def test_file_within_the_largest_native_stage(self):
        """The scene loader reads the row into the shared load buffer; a row larger than every native stage froze the
        game (runtime 2026-11-14)."""
        rows = f.kids(f.BAG2_BIN.read_bytes())
        self.assertEqual(S.FILE_LIMIT, max(len(rows[i]) for i in range(231, 246)))
        self.assertLessEqual(len(self.package), S.FILE_LIMIT)

    def test_announcers_are_robo_z_golds(self):
        """Effects bank 0 (his, 0x50xx) then Robo-Z Gold's own stage announcer banks."""
        import build_frida_stage as bfs
        rows = f.kids(f.BAG2_BIN.read_bytes())
        self.assertEqual(self.kids[1], bfs.stage_sound_bank(bfs.sedt_renumber(S.source()[1], S.SFX_IDS), f.kids(rows[241])[1]))

    def test_camera_paths(self):
        """28 ported paths (BAG1 intro + 21 common, of which the 14 the stage-11 director never reads are 1-frame
        stubs + 6 native result/event: the list the loader sees), its terminator, then ST_ROBO's paths 1..10; paths
        12..16 after the body in the stage window (path 11 = path 8); the kept data within the measured budget."""
        import build_frida_stage as bfs
        child = self.kids[-1]
        paths = bfs.clip_list(child)
        robo = bfs.clip_list(S.source()[11])
        common = bfs.clip_list(f.kids((S.ROOT/'extracted/BAG1_USA/DFS1/G_COMM_E.DFS').read_bytes())[0])
        self.assertEqual(len(paths), 28)
        self.assertEqual(paths[0], robo[0])
        for i in range(21):
            want = common[i] if i in S.S11_GLOBAL_USED else S.stub_path(common[i])
            self.assertEqual(paths[1 + i], want, i)
        end = sum(4 + len(c) for c in paths) + 4
        self.assertEqual(bfs.clip_list(child[end:]), robo[1:S.HEAP_PATHS + 1])
        self.assertEqual(robo[11], robo[8])
        o = S.DBI_PATHS - S.BASE
        ptrs = struct.unpack_from('<5I', self.full, o)
        for k, a in enumerate(ptrs):
            p = robo[12 + k]
            self.assertEqual(self.full[a - S.BASE:a - S.BASE + len(p)], p, 12 + k)
        self.assertLessEqual(len(self.kids[-2]) + len(child), S.KEPT_LIMIT)
        self.assertLessEqual(S.BASE + len(self.full), S.PACKAGE_LIMIT)

    def test_director_actor_tests_are_trampolines(self):
        from frida_camera import START
        base = int(self.report['camera_base'], 16)
        tr = {k: int(v, 16) for k, v in self.report['trampolines'].items()}
        self.assertEqual(set(self.report['director_sites']), {f'{a:08X}' for a in S.DIRECTOR_SITES})
        for site, desc in self.report['director_sites'].items():
            kind, regs = desc.split(); r, d = regs.split('->')
            w = word(self.at(base+int(site, 16)-START), 0)
            self.assertEqual(w, 0x0C000000 | (tr[f't_{kind}_{r}_{d}'] >> 2) & 0x3FFFFFF, site)
        self.assertEqual(self.report['fake_stage_reads'], 20)
        self.assertEqual(self.at(S.FAKE_PTR), struct.pack('<I', S.FAKE_STAGE))
        self.assertEqual(self.at(S.FAKE_STAGE, 1), b'\x0b')
        self.assertEqual(self.at(S.FAKE_STAGE+0x68), struct.pack('<I', S.PATHS))

    def test_trampolines(self):
        tr = {k: int(v, 16) for k, v in self.report['trampolines'].items() if k.startswith('t_')}
        actor = ACTOR_AT[2]
        self.assertEqual({k for k in (n.split('_')[1] for n in tr)} >= {'id', 'cpu', 'bid', 'bcpu', 'side0'}, True)
        for name, entry in tr.items():
            kind = name.split('_')[1]
            # (boss side, boss actor, second giant): none, P2 alone, P1 alone (BAG1 mirror), both (boss = side 1)
            for boss, giant, giant2 in ((2, 0, 0), (1, actor, 0), (0, ACTOR_AT[0], 0), (1, actor, ACTOR_AT[0])):
                e = Emu(self.full)
                e.put(S.STATE, boss, 1); e.put(S.STATE+4, giant); e.put(S.GIANT2, giant2)
                if kind == 'side0':
                    d = name.split('_')[2]
                    e.call(entry)
                    self.assertEqual(e.reg(d), int(boss == 0), name)
                    continue
                _, _, r, d = name.split('_')
                for value in (actor, ACTOR_AT[0], 0):
                    e.reg(r, value)
                    e.call(entry, **{r: value})
                    hit = giant and (value == giant or (not kind.startswith('b') and giant2 and value == giant2))
                    want = (11 if kind in ('id', 'bid') else 1) if hit else 0
                    self.assertEqual(e.reg(d), want, (name, boss, hex(value)))

    def test_mirror_sites_compare_with_the_boss_only(self):
        got = {int(s, 16): v.split()[0] for s, v in self.report['director_sites'].items()}
        for site, kind in got.items():
            self.assertEqual(kind.startswith('b'), site in S.MIRROR_SITES, hex(site))

    def test_package_limit_and_slots(self):
        self.assertLessEqual(S.BASE+len(self.full), S.PACKAGE_LIMIT)
        self.assertEqual(self.report['end'], '0x801e8c68')       # body end 801E7020 (DBI_PATHS) + paths 12..16
        import kittyn1_stage
        mine, kitty = list(self.slots.values()), list(kittyn1_stage.build()[1].values())
        self.assertEqual([i for i in range(len(mine)) if mine[i] != kitty[i]], [12])
        self.assertEqual(self.slots[0x80013E18], 0x0C000000 | (self.sym['Robo1Stage_Frame'] >> 2) & 0x3FFFFFF)
        import stage_bonus_bridge
        self.assertEqual(self.slots[0x80052F10], stage_bonus_bridge.ADDRESS)
        self.assertLessEqual(int(self.report['private_end'], 16), stage_bonus_bridge.ADDRESS)

    def test_roster_reads_are_kept_out_of_the_relink(self):
        """g_Roster lives in the new data area (native_tables RosterState, a final address with no Studio address):
        the relink keeps the reader's lui/lbu/lbu as built (robo1_stage.linked_ranges). The reader loads byte 1 (side 1)
        first, then byte 0, so neither load is used in its delay slot."""
        import native_tables as N
        rs = S.roster_state()
        for k, pc in zip((1, 0), (int(a, 16) for a in self.report['roster_reads'])):
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, (rs+k) & 0xFFFF)
        self.assertEqual(N.linked_ranges('Robo-Z (BAG1) - Stage', S.BASE), [(S.ROSTER_READ - S.BASE, S.ROSTER_READ - S.BASE + 12)])

    def test_relink_dry_run(self):
        import relayout as R
        import roster_scope as rs
        exe = next(m for m in rs.modules() if m[0] == 'Main Executable')
        prog = R.Program([exe, ('Robo-Z (BAG1) - Stage', S.BASE, self.full)], fixes=False)
        flagged = [fl for fl in R.all_flows(prog) if fl.m == 1 and fl.flags]
        self.assertEqual(flagged, [])

    # ---------------------------------------------------------------- executed C
    def match(self, game_type=1, active=0, debug=0, slots=(25, 26), roster=(0, 38), boss_actors=True):
        e = Emu(self.full, {self.sym['FridaCamera_Update']: None, 0x80017A50: None, 0x80017998: None,
                            self.sym['FridaCamera_Angle']: None, 0x800452DC: lambda m: m.reg('v0', int(m.reg('a0')**0.5)),
                            0x8002D230: lambda m: m.sounds.append(m.reg('a0'))})
        e.sounds = []
        e.put(GAME_TYPE, game_type, 2); e.put(ACTIVE_SIDE, active, 1); e.put(DEBUG_ROUTE, debug, 1)
        e.put(PLAYER_CHAR, slots[0]); e.put(PLAYER_CHAR+4, slots[1])
        rs = S.roster_state()
        e.put(rs, roster[0], 1); e.put(rs+1, roster[1], 1)
        # stage object: nodes, node 12's point list, the path list
        e.put(STAGE_PTR, STAGE_OBJ); e.put(STAGE_OBJ+0x20, NODES); e.put(NODES+12*0xB0+0x8C, MESH)
        e.put(MESH, 3); e.put(MESH+4, MESH+12); e.put(MESH+8, 2)
        e.write(MESH+12, struct.pack('<4h4h', -3899, 2667, -4018, 0, 3899, 2667, -4018, 0))
        e.put(STAGE_OBJ+0xA4, PATH_LIST)
        # the camera child: 28 entries of 0x100 bytes ([size 0xFC][data]), the terminator, then 16 more entries
        for i in range(28):
            e.put(0x80180000+i*0x100, 0xFC); e.put(PATH_LIST+4*i, 0x80180000+i*0x100+4)
        e.put(0x80180000+28*0x100, 0)
        for j in range(S.HEAP_PATHS):
            e.put(0x80180000+28*0x100+4+j*0x100, 0xFC)
        e.put(BEATS, 818, 2); e.put(BEATS+2, 844, 2); e.put(SONG_START, 818, 2)
        for i, a in enumerate(ACTOR_AT):
            if i & 1:
                continue
            e.put(ACTORS+4*i, a)
            e.put(a+4, slots[i >> 1], 1); e.put(a+5, i >> 1, 1)        # id, side (+5: 0/1 dancers)
            for axis in range(3):
                e.put(a+0x1514+4*axis, 85); e.put(a+0x14E4+4*axis, 85); e.put(a+0x1534+4*axis, 100*(axis+1))
            x = -520 if i == 0 else 520
            for f_ in (0x1524, 0x14B8, 0x810):
                e.put(a+f_, x); e.put(a+f_+4, 0); e.put(a+f_+8, 0)
            e.put(a+0x38, 4096)
        for i in (25, 26):
            e.put(NATIVE_SCALE+i, 85, 1)
        return e

    def boss(self, **kw):
        e = self.match(**kw)
        e.call(self.sym['Robo1Stage_InitState'])
        return e.get(S.STATE, 1, False)

    def giants(self, **kw):
        e = self.match(**kw)
        e.call(self.sym['Robo1Stage_InitState'])
        return e.get(S.STATE, 1, False), e.get(S.GIANTS, 1, False)

    def test_predicate(self):
        """NEW CE rule (2026-11-14): every side holding a Robo-Z (Robo-Z (1G) in a bound slot, or BAG2's Robo-Z Gold,
        native id 11) is a giant in 1P and VS (Debug Stage Select too); the camera's boss is side 1 when it is one."""
        self.assertEqual(self.giants(), (1, 2))                                 # P2 Robo-Z (1G)
        self.assertEqual(self.giants(active=1), (1, 2))                         # human or CPU: same
        self.assertEqual(self.giants(roster=(38, 0)), (0, 1))                   # P1 Robo-Z (1G) alone: BAG1 mirror
        self.assertEqual(self.giants(roster=(38, 38)), (1, 3))                  # both
        self.assertEqual(self.giants(slots=(11, 26)), (1, 3))                   # P1 Robo-Z Gold, P2 Robo-Z (1G)
        self.assertEqual(self.giants(slots=(25, 11), roster=(0, 0)), (1, 2))    # P2 Robo-Z Gold
        self.assertEqual(self.giants(slots=(11, 3), roster=(0, 38)), (0, 1))    # stale g_Roster on a native slot
        self.assertEqual(self.giants(roster=(0, 37)), (2, 0))                   # another roster character
        self.assertEqual(self.giants(roster=(0, 0)), (2, 0))
        for game_type in (2,):
            self.assertEqual(self.giants(game_type=game_type), (1, 2))
        for debug in (2, 3):
            self.assertEqual(self.giants(debug=debug), (1, 2))                  # Debug Stage Select: same rule
        for game_type in (0, 3, 4, 5):
            self.assertEqual(self.giants(game_type=game_type, roster=(38, 38)), (2, 0), game_type)

    def frame(self, e):
        """Robo1Stage_Frame with FridaCamera_Update stubbed, so its first step (Bag1Stage_ApplyFraming, this stage's
        placement) runs here first: state, placement, then the frame again (rise, intro mirror)."""
        e.call(self.sym['Robo1Stage_Frame'])
        e.call(self.sym['Bag1Stage_ApplyFraming'])
        e.call(self.sym['Robo1Stage_Frame'])

    def place(self, **kw):
        e = self.match(**kw)
        e.put(XA_CLOCK, 0)
        self.frame(e)
        out = []
        for i in (0, 2):
            a = ACTOR_AT[i]
            out.append(dict(base=e.get(a+0x1514), scale=e.get(a+0x14E4), model=e.get(a+0x1534+4),
                            anchor=[e.get(a+0x1524+4*k) for k in range(3)], cur=[e.get(a+0x14B8+4*k) for k in range(3)],
                            spawn=[e.get(a+0x810+4*k) for k in range(3)], length=e.get(a+0x38)))
        return e, out

    def test_versus_both_tiny_on_the_rooftops(self):
        """VS (BAG1 runtime proxy: both scale 16 at about (-1490, 1096, -1490) / (1450, 1096, -1460))."""
        for kw in (dict(game_type=2, roster=(0, 0)), dict(debug=3, roster=(0, 37)), dict(roster=(0, 0)),
                   dict(game_type=3)):
            e, (p1, p2) = self.place(**kw)
            self.assertEqual(e.get(S.STATE, 1, False), 2)
            for p, point in ((p1, [-1462, 1000, -1506]), (p2, [1462, 1000, -1506])):
                self.assertEqual((p['base'], p['scale']), (16, 16), kw)         # 85 -> 132 framed -> /8
                self.assertEqual(p['anchor'], point)
                self.assertEqual(p['cur'], point)
                self.assertEqual(p['spawn'], point)
                self.assertEqual(p['model'], 200*132//85//8)
                self.assertEqual(p['length'], 512)
            self.assertEqual(e.get(S.STATE+4), 0)
            self.assertEqual(e.read(S.TINY, 4), bytes((1, 1, 0, 0)))     # by actor +5: both dancers tiny (no companions)

    def test_boss_side_1_giant_at_the_origin(self):
        e, (p1, p2) = self.place()
        self.assertEqual((p1['base'], p1['anchor']), (16, [-1462, 1000, -1506]))
        self.assertEqual((p2['base'], p2['scale'], p2['anchor'][0], p2['anchor'][2]), (132, 132, 0, 0))
        self.assertEqual(p2['length'], 4096)
        self.assertEqual(e.get(S.STATE+4, signed=False), ACTOR_AT[2])
        # hidden under the street before the rise (clock 0 < 2*818-844-0x1DB = 317)
        self.assertEqual(p2['cur'][1], p2['anchor'][1]+0x1000)
        self.assertEqual(e.get(S.STATE+8), 0x1000)
        self.assertEqual(e.read(S.TINY, 4), bytes((1, 0, 0, 0)))         # by actor +5: only the human (side 0) is tiny

    def test_two_giants_and_the_hidden_left_building(self):
        e = self.match(roster=(38, 38))
        for n in range(S.LEFT_BUILDING - 1, S.LEFT_BUILDING + 5):
            e.put(NODES+n*0xB0+0xA0, 1)
        e.put(XA_CLOCK, 0)
        self.frame(e)
        p1, p2 = ACTOR_AT[0], ACTOR_AT[2]
        self.assertEqual((e.get(S.STATE, 1, False), e.get(S.GIANTS, 1, False)), (1, 3))
        self.assertEqual((e.get(S.STATE+4, signed=False), e.get(S.GIANT2, signed=False)), (p2, p1))
        self.assertEqual([e.get(p1+0x1514), e.get(p2+0x1514)], [132, 132])
        self.assertEqual([e.get(p1+0x1524), e.get(p1+0x152C)], [-1462, -1506])
        self.assertEqual([e.get(p2+0x1524), e.get(p2+0x152C)], [0, 0])
        self.assertEqual(e.read(S.TINY, 4), bytes(4))
        # both hidden under the street before the rise
        for a in (p1, p2):
            self.assertEqual(e.get(a+0x14BC) - e.get(a+0x1528), 0x1000)
        self.assertEqual([e.get(NODES+n*0xB0+0xA0) for n in range(S.LEFT_BUILDING - 1, S.LEFT_BUILDING + 5)],
                         [1, 0, 0, 0, 0, 1])
        # the crowd reacts to the nearer giant
        obj = 0x80120000
        e.put(obj+0x18, -1462+30); e.put(obj+0x20, -1506+40)
        self.assertEqual(e.call(self.sym['Robo1_GiantQuery'], a0=obj), 50)

    def test_rider_view(self):
        """stage11_view.py: +3 = 11 while a tiny dancer exists, +6 = 690, g_Stage11Side = the giant side, 2 for both
        tiny; two giants: +3 = 0."""
        for kw, kind, side in ((dict(), 11, 1), (dict(roster=(38, 0)), 11, 0), (dict(roster=(0, 0)), 11, 2),
                               (dict(roster=(38, 38)), 0, None)):
            e = self.match(**kw)
            e.put(0x801EA08C, 0x7F, 1)
            e.call(self.sym['Robo1Stage_Frame'])
            self.assertEqual(e.get(STAGE_OBJ+3, 1, False), kind, kw)
            self.assertEqual(e.get(STAGE_OBJ+6, 2), 690, kw)
            if side is not None:
                self.assertEqual(e.get(0x801EA08C, 1, False), side, kw)

    def test_stage_nodes_sorted_deeper_once(self):
        """BAG1 800379D8: the stage draws 0x24 OT entries deeper on stage 11 (every match); BAG2's per-node s16 OT
        biases (g_StageObject+0x10) get +0x24 once per stage load, Retry (flag kept) adds nothing."""
        e = self.match(game_type=2, roster=(0, 0))
        counts, biases = 0x80104000, 0x80104100
        e.write(STAGE_OBJ+1, bytes([2])); e.put(STAGE_OBJ+0x08, counts); e.put(STAGE_OBJ+0x10, biases)
        e.write(counts, bytes([2, 3]))
        e.write(biases, struct.pack('<6h', 0, -4, 10, 0, 7, 99))
        for _ in range(3):
            e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual(struct.unpack('<6h', e.read(biases, 12)), (0x24, 0x20, 0x2E, 0x24, 0x2B, 99))
        self.assertEqual(e.get(S.STATE+2, 1, False), 1)
        self.assertEqual(self.at(S.STATE+2, 1), b'\0')                 # zero in the package: once per load

    def test_one_giant_keeps_the_left_building(self):
        for kw in (dict(), dict(roster=(38, 0))):
            e = self.match(**kw)
            e.put(NODES+S.LEFT_BUILDING*0xB0+0xA0, 1)
            self.frame(e)
            self.assertEqual(e.get(NODES+S.LEFT_BUILDING*0xB0+0xA0), 1, kw)
            self.assertEqual(e.get(S.GIANT2), 0, kw)

    def test_left_building_is_under_the_left_rooftop(self):
        """Node 37 (and children 38..40) is the building whose roof carries node 12's point 0 (the left rooftop)."""
        model = S.stage_model(S.source())
        nodes, _, _ = f.conv.M.parse_model(model)
        n = nodes[S.LEFT_BUILDING]
        tx, ty, tz = struct.unpack_from('<3i', n['xform'], 24)
        v = n['mesh']['verts']
        lo = [min(p[k] for p in v) for k in range(3)]; hi = [max(p[k] for p in v) for k in range(3)]
        self.assertTrue(tx+lo[0] < -3899 < tx+hi[0] and tz+lo[2] < -4018 < tz+hi[2])
        self.assertEqual([i for i, m in enumerate(nodes) if m['a'] == S.LEFT_BUILDING], [38, 39, 40])

    def test_boss_side_0_and_the_mirrored_intro(self):
        e = self.match(active=1, roster=(38, 0))
        e.put(XA_CLOCK, 100)
        eye, target = int(self.report['camera']['state'], 16)+0x80061418-0x800612B0, \
            int(self.report['camera']['state'], 16)+0x80061398-0x800612B0
        e.put(eye, 1234); e.put(target, -55)
        e.call(self.sym['Robo1Stage_Frame'])
        e.call(self.sym['Bag1Stage_ApplyFraming'])
        self.assertEqual(e.get(S.STATE, 1, False), 0)
        self.assertEqual((e.get(eye), e.get(target)), (-1234, 55))
        self.assertEqual(e.get(ACTOR_AT[0]+0x1514), 132)
        self.assertEqual(e.get(ACTOR_AT[2]+0x1514), 16)
        self.assertEqual([e.get(ACTOR_AT[2]+0x1524+4*k) for k in range(3)], [1462, 1000, -1506])
        e.put(XA_CLOCK, 900); e.put(eye, 1234)                                  # after the first beat: untouched
        e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual(e.get(eye), 1234)

    def test_once_per_bind(self):
        e, first = self.place()
        self.frame(e)
        a = ACTOR_AT[0]
        self.assertEqual((e.get(a+0x1514), e.get(a+0x1524)), (16, -1462))
        # Retry: current restored from the anchor; nothing is placed again
        e.put(a+0x14B8, -1462)
        self.frame(e)
        self.assertEqual((e.get(a+0x1514), e.get(a+0x14B8)), (16, -1462))

    def test_rise(self):
        e, _ = self.place()
        g = ACTOR_AT[2]
        rise, length = 2*818-844-0x1DB, 4*(844-818)
        for clock, off in ((rise-1, 0x1000), (rise, 0x1000), (rise+length//2, 0x800), (rise+length, 0)):
            e.put(XA_CLOCK, clock)
            e.call(self.sym['Robo1Stage_Frame'])
            self.assertEqual(e.get(g+0x14BC)-e.get(g+0x1528), off, clock)
            self.assertEqual(e.get(S.STATE+8), 0x1000 if clock < rise else 0)
        e.put(XA_CLOCK, rise+length+5); e.put(g+0x14BC, 77)
        e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual(e.get(g+0x14BC), 77)                                  # risen: the engine owns Y

    def test_landing_crash_and_shake(self):
        """NEW 2026-11-19: the end of the descent fires BAG1 clip 84 frame 44's events once (sound 0x2D04, camera
        shake 0x18 frames); a Retry (the XA clock restarts) replays them; a Robo-Z Gold giant gets the shake only."""
        rise, length = 2*818-844-0x1DB, 4*(844-818)
        for kw, sound in ((dict(), [0x2D04]), (dict(slots=(25, 11), roster=(0, 0)), [])):
            e, _ = self.place(**kw)
            for attempt in range(2):
                e.sounds.clear(); e.put(CAMERA_SHAKE, 0)
                e.put(MATCH_TIMER, 0); e.put(LAST_TIMER, 1000); e.put(XA_CLOCK, rise - 3)   # (re)start: timer back
                e.call(self.sym['Robo1Stage_Frame']); e.put(LAST_TIMER, 0)
                for clock in (rise - 3, rise + length // 2, rise + length - 1):
                    e.put(XA_CLOCK, clock)
                    e.call(self.sym['Robo1Stage_Frame'])
                self.assertEqual((e.sounds, e.get(CAMERA_SHAKE)), ([], 0), (kw, attempt))
                for clock in (rise + length, rise + length + 1, rise + length + 40):
                    e.put(XA_CLOCK, clock)
                    e.call(self.sym['Robo1Stage_Frame'])
                self.assertEqual(e.sounds, sound, (kw, attempt))
                self.assertEqual(e.get(CAMERA_SHAKE), 0x18, (kw, attempt))
        # two giants: both land
        e, _ = self.place(roster=(38, 38))
        e.put(XA_CLOCK, rise - 3); e.call(self.sym['Robo1Stage_Frame'])
        e.put(XA_CLOCK, rise + length); e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual(e.sounds, [0x2D04, 0x2D04])

    def test_landed_giant_stays_down(self):
        """NEW 2026-11-28 (Discord beta 2026-11-27): the XA clock restarts when the song ends (flow step 4) and with
        the result / Fever music; a landed giant stays where the engine has him (he went back above the city for the
        whole result), the crowd sees him risen and the landing does not replay, until g_MatchTimer goes back (a Retry):
        then he is hidden and descends again."""
        rise, length = 2*818-844-0x1DB, 4*(844-818)
        e, _ = self.place()
        g = ACTOR_AT[2]
        e.put(XA_CLOCK, rise + length + 5); e.call(self.sym['Robo1Stage_Frame'])
        e.sounds.clear(); e.put(CAMERA_SHAKE, 0); e.put(g+0x14BC, 77)
        e.put(MATCH_TIMER, 5000); e.put(LAST_TIMER, 4990)
        for clock in (0, rise - 1, rise + length // 2, rise + length, rise + length + 1):
            e.put(XA_CLOCK, clock)
            e.call(self.sym['Robo1Stage_Frame'])
            self.assertEqual(e.get(g+0x14BC), 77, clock)
            self.assertEqual(e.get(S.STATE+8), 0, clock)
        self.assertEqual((e.sounds, e.get(CAMERA_SHAKE)), ([], 0))
        e.put(MATCH_TIMER, 0); e.put(XA_CLOCK, rise - 1)                       # Retry: g_MatchTimer restarted
        e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual(e.get(g+0x14BC) - e.get(g+0x1528), 0x1000)
        self.assertEqual(e.get(S.STATE+8), 0x1000)

    def test_giant_result_uses_the_boss_shots(self):
        """NEW 2026-11-28: a common result path (list paths 1..6, BAG1 bank entries 0..5) on a giant's focus (two
        giants: BAG1's handler frames the winner) becomes BAG1's boss shot 2 + (k-1) % 5; a tiny focus keeps it."""
        common = lambda k: 0x80180000 + k * 0x100 + 4                          # the test's list path k
        boss = lambda n: 0x80180000 + (27 + n) * 0x100 + 8                      # ST_ROBO path n after the 28 entries
        full = ((800, 2400, 1600), (0, 320, 80))
        for k in (1, 3, 6):
            eye, _, _ = self.result_shot(0, *full, roster=(38, 38), path=common(k))
            self.assertEqual((eye, hex(self.path)), ([800, 2400, 1600], hex(boss(2 + (k - 1) % 5))), k)
        self.result_shot(1, *full, roster=(38, 38), path=common(2))
        self.assertEqual(self.path, boss(3))                                    # side 1's giant at the origin
        self.result_shot(0, *full, path=common(2))
        self.assertEqual(self.path, common(2))                                  # a tiny focus: BAG1's shot, scaled
        self.result_shot(0, *full, roster=(38, 38), path=0x80123450)
        self.assertEqual(self.path, 0x80123450)                                 # not a common path: left alone

    def result_shot(self, focus_side, eye_off, target_off, event=0x100, replaced=True, playing=1, path=0, **kw):
        """The pose BAG1's result handler left (focus = a dancer's anchor, eye/target = focus + offsets) after one
        Robo1Stage_Frame in the result poses; returns (focus, eye, target) as offsets from the focus."""
        e = self.match(game_type=2, **kw)
        e.put(XA_CLOCK, 0); self.frame(e)
        e.put(XA_CLOCK, 40); e.put(RESULT_POSES, 1, 1)
        e.put(int(self.report['camera']['extras'], 16), event)
        a = ACTOR_AT[2 * focus_side]
        f = [e.get(a + 0x1524 + 4*k) for k in range(3)]
        state = int(self.report['camera']['state'], 16)
        for k in range(3):
            e.put(state + 0x80061360 - 0x800612B0 + 4*k, f[k])
        e.put(state + 0x80061408 - 0x800612B0, playing)
        e.put(state + 0x80061390 - 0x800612B0, path)
        target = [f[k] + target_off[k] for k in range(3)]
        self.pose(e, [f[k] + eye_off[k] for k in range(3)], target, None if replaced else (9, 9, 9))
        e.calls.clear()
        e.call(self.sym['Robo1Stage_Frame'])
        moved = 0x80017998 in e.calls
        self.held = self.sym['FridaCamera_Angle'] in e.calls
        self.path = e.get(state + 0x80061390 - 0x800612B0, 4, False)
        return ([e.get(EYE + 4*k) - f[k] for k in range(3)], [e.get(TARGET + 4*k) - f[k] for k in range(3)], moved)

    def test_tiny_result_framing(self):
        """NEW 2026-11-28 (Discord beta 2026-11-27, walls in the result shots): BAG1's result shot on a tiny dancer
        keeps its shape at 1/4 of its offsets from the focus (1/8 came too close: he was not drawn), the eye at least 640
        from him, the eye at least a quarter of its horizontal distance
        above his feet; a giant focus, the Fever event, two giants and a native pose are left alone."""
        full = ((800, 2400, 1600), (0, 320, 80))
        scaled = ([200, 600, 400], [0, 80, 20], True)
        self.assertEqual(self.result_shot(0, *full), scaled)                       # tiny winner, P2 giant
        self.assertFalse(self.held)
        # the low end of BAG1's common shot 0 (eye -223 under the dancer's feet, 2,425 away): kept above his roof
        eye, target, _ = self.result_shot(0, (3, -223, 2425), (0, 141, 0))
        d = int((151 ** 2 + 606 ** 2) ** .5)                                      # 624 < 640: moved out on its ray
        self.assertEqual(eye, [0, 151 * 640 // d, 606 * 640 // d]); self.assertEqual(target, [0, 35, 0])
        # never nearer than 640 (BAG2's projection distance H 384 + 256: nearer, the tiny dancer is not drawn)
        eye, _, _ = self.result_shot(0, (0, 800, 1200), (0, 100, 0))
        self.assertEqual(eye, [0, 200 * 640 // 360, 300 * 640 // 360])
        self.assertEqual(self.result_shot(1, *full, roster=(0, 0)), scaled)        # no giant
        self.assertEqual(self.result_shot(1, *full, roster=(38, 0)), scaled)       # P1 giant
        unchanged = ([800, 2400, 1600], [0, 320, 80], False)
        self.assertEqual(self.result_shot(1, *full), unchanged)                     # the giant (full size)
        self.assertEqual(self.result_shot(0, *full, roster=(38, 0)), unchanged)     # P1's giant
        self.assertEqual(self.result_shot(0, *full, roster=(38, 38)), unchanged)    # two giants (full size)
        self.assertEqual(self.result_shot(0, *full, event=0x200), unchanged)        # Fever
        self.assertEqual(self.result_shot(0, *full, event=4), unchanged)            # the dance (a solo)
        eye, target, moved = self.result_shot(0, *full, replaced=False)            # BAG2's own pose on screen
        self.assertEqual((eye, moved), ([800, 2400, 1600], False))
        # BAG1's result path ended: its last pose is copied again (FridaCamera_Angle) and framed; not in Fever
        self.assertEqual(self.result_shot(0, *full, playing=0), scaled)
        self.assertTrue(self.held)
        self.result_shot(0, *full, event=0x200, playing=0)
        self.assertFalse(self.held)

    def pose(self, e, eye, target, shadow_target=None):
        state = int(self.report['camera']['state'], 16)
        for k in range(3):
            e.put(EYE + 4*k, eye[k]); e.put(TARGET + 4*k, target[k])
            e.put(state + 0x80061398 - 0x800612B0 + 4*k, (shadow_target or target)[k])

    def test_small_dancers_camera_lift(self):
        """NEW 2026-11-19: no giant, song started, the director's pose: eye up by a quarter of its horizontal
        distance from the target. Not with a giant, before the song, in Fever / results, or on a native pose."""
        cases = ((dict(game_type=2, roster=(0, 0)), 900, None, 0, 1000 + 5000 // 4),
                 (dict(game_type=2, roster=(0, 38)), 900, None, 0, 1000),             # a giant: BAG1 boss camera
                 (dict(game_type=2, roster=(0, 0)), 700, None, 0, 1000),              # before the song
                 (dict(game_type=2, roster=(0, 0)), 900, (1, 2, 3), 0, 1000),         # BAG2's own pose kept
                 (dict(game_type=2, roster=(0, 0)), 900, None, 1, 1000))              # Fever
        for kw, clock, shadow, fever, want in cases:
            e = self.match(**kw)
            e.put(XA_CLOCK, 0); self.frame(e)
            e.put(XA_CLOCK, clock); e.put(FEVER, fever, 1)
            self.pose(e, (3000, 1000, 4000), (0, 600, 0), shadow)
            e.calls.clear()
            e.call(self.sym['Robo1Stage_Frame'])
            self.assertEqual(e.get(EYE + 4), want, (kw, clock, shadow, fever))
            self.assertEqual((e.get(EYE), e.get(EYE + 8), e.get(TARGET + 4)), (3000, 4000, 600))
            if not kw['roster'][1]:                                         # (a giant's landing shakes)
                self.assertEqual(0x80017998 in e.calls, want != 1000)      # Camera_LookAt again when lifted

    def test_camera_shake_reapplied(self):
        """NEW 2026-11-19: BAG2's shake (8001510C) ran on the pose the director then replaced; the same offsets go onto
        the final pose with the count that call used (now + g_FrameStep), once per count change."""
        e = self.match(game_type=2, roster=(0, 38))                         # a giant: no lift
        e.put(XA_CLOCK, 0); self.frame(e)
        e.put(XA_CLOCK, 900); e.put(FRAME_STEP, 2)
        e.call(self.sym['Robo1Stage_Frame'])                                # (his landing's own shake)
        n = 0x12
        sin = {(n * 481) & 0xFFF: 3000, (n * 333) & 0xFFF: -2000, (n * 249) & 0xFFF: 1000}
        for i, v in sin.items():
            e.put(0x8004F800 + 2 * i, v, 2)
        trunc = lambda a, b: int(a / b)
        d = (trunc(3000 * n, 3072), trunc(-2000 * n, 1536), trunc(1000 * n, 3072))
        e.put(S.SHAKE_SEEN, n); e.put(CAMERA_SHAKE, n - 2)                  # the native call ran with n this frame
        self.pose(e, (100, 200, 300), (10, 20, 30))
        e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual([e.get(EYE + 4*k) for k in range(3)], [100 + d[0], 200 + d[1], 300 + d[2]])
        self.assertEqual([e.get(TARGET + 4*k) for k in range(3)], [10 + d[0], 20 + d[1], 30 + d[2]])
        self.assertEqual(e.get(S.SHAKE_SEEN), n - 2)
        self.pose(e, (100, 200, 300), (10, 20, 30))                        # count unchanged (ended / paused)
        e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual([e.get(EYE + 4*k) for k in range(3)], [100, 200, 300])
        e.put(CAMERA_SHAKE, n - 4)                                          # a native pose (Fever/results): left
        self.pose(e, (100, 200, 300), (10, 20, 30), (9, 9, 9))
        e.call(self.sym['Robo1Stage_Frame'])
        self.assertEqual([e.get(EYE + 4*k) for k in range(3)], [100, 200, 300])

    def test_path_table(self):
        e, _ = self.place()
        got = [e.get(S.PATHS+4*i, signed=False) for i in range(17)]
        heap = [0x80180000+28*0x100+4+j*0x100+4 for j in range(S.HEAP_PATHS)]
        dbi = list(struct.unpack_from('<5I', self.full, S.DBI_PATHS-S.BASE))
        self.assertEqual(got, [0x80180004]+heap+[heap[7]]+dbi)

    def test_giant_query(self):
        e, _ = self.place()
        obj = 0x80120000
        e.put(obj+0x18, 300); e.put(obj+0x20, 400)
        e.put(ACTOR_AT[2]+0x810, 0); e.put(ACTOR_AT[2]+0x818, 0)
        self.assertEqual(e.call(self.sym['Robo1_GiantQuery'], a0=obj), 500)
        e.put(S.STATE+4, 0)
        self.assertEqual(e.call(self.sym['Robo1_GiantQuery'], a0=obj), 0x7FFFFFFF)
        # the replaced giant search: saves, the query, s0 from STATE+8, back to 801E3138
        body = self.at(S.GIANT_SEARCH[0], 0x108)
        self.assertEqual(word(body, 24), 0x0C000000 | (self.sym['Robo1_GiantQuery'] >> 2) & 0x3FFFFFF)
        self.assertIn(struct.pack('<I', 0x08000000 | S.GIANT_SEARCH[1] >> 2 & 0x3FFFFFF), body)


if __name__ == '__main__':
    unittest.main()
