"""Song registry, per-scene song choice and save tail (Options > SOUND OPTION > SOUNDTRACK, NEW CE 2026-11-18).

Runs the resident MIPS of decomp/main_executable/c_build/soundtrack_pick.c, linked exactly as tools/soundtrack_pick.py
installs it, in Unicorn: the draw under the BIOS rand LCG against the chances the registry's weights give, the
equal-chance and single-weight cases, after_first_play with a fixture registry, the once-per-scene roll, the XA hook's
exact-track path, the save tail's pack into both card records, its unpack on load and the merge flag. With a built
candidate (CE_TEST_BUILD or BAG2_build/candidate) it also checks that the executable holds this code and hooks.
"""
import json
import os
import struct
import sys
import unittest
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as r
import soundtrack_songs as T
import soundtrack_pick as P

RET = 0x80010000                 # return sentinel
RAND = P.RAND
VCOUNT = 0x80058790
ROSTER_SCENE_ENTRY = 0x80012000  # stand-in: Song_SceneEntry jumps here
XA_CONTINUE = 0x80035770


def fixture(groups):
    return dict(schema=1, groups=groups)


def group(name, key, *entries, owners=({'object': 2, 'variant': 'bag2'},)):
    out = []
    for k, e in enumerate(entries):
        e = dict(e)
        e.setdefault('slot', None)
        out.append(e)
    return dict(name=name, stage=key, owners=list(owners), entries=out)


class Machine:
    """The linked picker in Unicorn, with the BIOS rand LCG (x * 0x41C64E6D + 0x3039, bits 16..30)."""

    def __init__(self, registry=None, seed=1):
        self.code, self.syms = P.compile_code(ROSTER_SCENE_ENTRY, registry,
                                              work=ROOT / 'BAG2_build/generated/soundtrack_pick/test')
        self.ram = P.song_ram()
        self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.u.mem_map(0, 0x200000)
        for n, lo, hi, _ in P.REGIONS:
            self.write(lo, self.code[n])
        self.write(RAND, struct.pack('<2I', 0x03E00008, 0))         # jr ra; nop (the hook supplies v0)
        self.state, self.rand_calls, self.vcount = seed, 0, 0x1234
        self.u.hook_add(UC_HOOK_CODE, self._rand, begin=RAND, end=RAND)

    def _rand(self, uc, address, size, data):
        self.state = (self.state * 0x41C64E6D + 0x3039) & 0xFFFFFFFF
        self.rand_calls += 1
        uc.reg_write(r.UC_MIPS_REG_V0, (self.state >> 16) & 0x7FFF)

    def write(self, a, data):
        self.u.mem_write(a & 0x1FFFFFFF, bytes(data))

    def read(self, a, n):
        return bytes(self.u.mem_read(a & 0x1FFFFFFF, n))

    def run(self, entry, regs, stop=RET, count=200000):
        for name, v in regs.items():
            self.u.reg_write(getattr(r, 'UC_MIPS_REG_' + name.upper()), v & 0xFFFFFFFF)
        self.u.reg_write(r.UC_MIPS_REG_SP, 0x801FF000)
        if 'ra' not in regs:
            self.u.reg_write(r.UC_MIPS_REG_RA, RET)
        self.u.emu_start(entry, stop, count=count)
        assert self.u.reg_read(r.UC_MIPS_REG_PC) == stop, hex(self.u.reg_read(r.UC_MIPS_REG_PC))

    def pick(self, key, vcount=None):
        self.write(VCOUNT, struct.pack('<I', self.vcount if vcount is None else vcount))
        self.run(self.syms['Song_Pick'], dict(a0=key))
        return self.u.reg_read(r.UC_MIPS_REG_V0)

    def new_scene(self):
        self.run(self.syms['Song_SceneEntry'], dict(a0=0), stop=ROSTER_SCENE_ENTRY)

    def tail(self, slot=None, value=None):
        if value is not None:
            self.write(self.ram + 5 + slot, bytes((value,)))
        return self.read(self.ram + 4, T.TAIL_SIZE)


def weights_of(doc, key, tail):
    """Python model: each entry's weight in the group of default track `key` (or None: not a group)."""
    out = []
    for slot, g, e in T.entries(doc):
        if g['entries'][0]['track'] != key:
            continue
        b, d = tail[1 + slot], T.default_weights(g)[g['entries'].index(e)] | (0x80 if e.get('after_first_play') else 0)
        out.append((e['track'], b & 0x7F if b & 0x80 else 0 if d & 0x80 else d))
    return out if len(out) >= 2 else None


class Registry(unittest.TestCase):
    def test_the_registry_is_valid_and_dense(self):
        doc = T.load()
        self.assertEqual([s for s, _, _ in T.entries(doc)], list(range(len(T.entries(doc)))))
        self.assertLessEqual(len(T.entries(doc)), T.CAPACITY)

    def test_every_current_song_starts_at_100(self):
        """User decision 2026-11-18: every console and port song starts at weight 100 (two versions: 50/50); the arcade
        songs (tools/arcade_songs.py) start at weight 25 (user decision 2026-11-19: 25 % on the bar, the originals 100 %)
        and are offered after the stage's first play."""
        import arcade_songs as A
        arcade = {s['track'] for s in A.table()}
        seen = set()
        for g in T.load()['groups']:
            w = T.default_weights(g)
            for e, x in zip(g['entries'], w):
                if e['track'] in arcade:
                    seen.add(e['track'])
                    self.assertEqual((e.get('default'), e.get('share'), e.get('after_first_play')), (25, None, True), e)
                    self.assertEqual(x, 25, e)
                else:
                    self.assertEqual(x, 100, g['name'])
                    self.assertFalse(e.get('after_first_play'))
        self.assertEqual(seen, arcade)

    def test_the_songs_with_two_versions(self):
        groups = {g['name']: [e['track'] for e in g['entries']] for g in T.load()['groups']}
        self.assertEqual(groups, {'HEAT': [0, 209, 218], 'STRIKE': [1, 178], 'COMET': [2, 18, 214, 207],
                                  'TSUTOMU': [3, 215], 'KELLY': [4, 20, 210, 196], 'SHORTY': [5, 21, 219, 213],
                                  'PANDER': [6, 211], 'KITTY-N': [7, 23, 194], 'HIRO': [8, 180], 'BI-O': [9, 202, 204],
                                  'CAPOEIRA': [10, 212], 'ROBO-Z': [11, 205, 217],
                                  'KELLY (1G)': [16, 19], 'SHORTY (1G)': [200, 203], 'KITTY-N (1G)': [193, 195],
                                  'CAPOEIRA (1G)': [179, 182]})

    def test_tags_show_only_where_titles_repeat(self):
        import song_title
        self.assertEqual(T.shown_tags(T.load(), song_title.NAMES),
                         {2: 'US', 18: 'JP', 4: 'US', 20: 'JP', 16: 'US', 19: 'JP'})

    def test_a_share_becomes_the_weight_that_gives_it(self):
        """'25 %' (plan s4.1, the planner's reading): two songs at 100 and one share 0.25 give 67."""
        g = group('X', 2, dict(track=2, slot=0, default=100), dict(track=18, slot=1, default=100),
                  dict(track=30, slot=2, share=0.25, after_first_play=True))
        self.assertEqual(T.default_weights(g), [100, 100, 67])
        w = T.default_weights(g)
        self.assertAlmostEqual(w[2] / sum(w), 0.25, delta=0.002)

    def test_bad_registries_are_refused(self):
        ok = [dict(track=2, slot=0, default=100), dict(track=18, slot=1, default=100)]
        for entries in ([dict(track=2, slot=0, default=100)],                                   # one entry
                        [ok[0], dict(track=18, slot=2, default=100)],                          # gap in slots
                        [ok[0], dict(track=18, slot=1, default=101)],                          # weight > 100
                        [ok[0], dict(track=2, slot=1, default=100)],                           # track twice
                        [dict(track=2, slot=0, share=0.3), ok[1]],                             # first is a share
                        [ok[0], dict(track=18, slot=1, default=100, tag='EU')]):               # unknown tag
            with self.assertRaises(ValueError):
                T.load(fixture([group('X', 2, *entries)]))

    def test_the_picker_table_comes_from_the_registry(self):
        table = T.picker_table(T.load())
        self.assertEqual(table[-2:], bytes((0xFF, 0)))
        self.assertEqual(table[:6], bytes((2, 2, 100, 18, 2, 100)))


class Pick(unittest.TestCase):
    def distribution(self, m, key, runs):
        counts = {}
        for i in range(runs):
            m.new_scene()
            m.vcount = (i * 2654435761) & 0xFFFFFFFF
            t = m.pick(key)
            counts[t] = counts.get(t, 0) + 1
        return counts

    def test_draw_follows_the_weights(self):
        """Chance of a version = its weight / its group's sum, under the BIOS LCG (2000 scenes per case)."""
        doc = T.load()
        m = Machine(seed=7)
        m.tail(22, 0x80 | 0)                                # Comet's arcade songs out of this two-version test
        m.tail(36, 0x80 | 0)
        for a, b in ((100, 100), (100, 25), (10, 90), (1, 100)):
            m.tail(0, 0x80 | a)
            m.tail(1, 0x80 | b)
            counts = self.distribution(m, 2, 2000)
            self.assertEqual(set(counts) - {2, 18}, set())
            p = a / (a + b)
            self.assertAlmostEqual(counts.get(2, 0) / 2000, p, delta=4 * (p * (1 - p) / 2000) ** 0.5 + 0.01, msg=(a, b))
        # the model agrees with what the machine used
        self.assertEqual(weights_of(doc, 2, m.tail()), [(2, 1), (18, 100), (214, 0), (207, 0)])

    def test_a_zero_weight_never_plays_and_all_zero_is_equal(self):
        m = Machine(seed=3)
        m.tail(23, 0x80 | 0)                                # Kelly's arcade songs out of this test
        m.tail(37, 0x80 | 0)
        m.tail(2, 0x80 | 0)
        m.tail(3, 0x80 | 60)
        self.assertEqual(set(self.distribution(m, 4, 300)), {20})
        m.tail(3, 0x80 | 0)
        counts = self.distribution(m, 4, 2000)
        self.assertAlmostEqual(counts[4] / 2000, 1 / 4, delta=0.05)   # four versions since the arcade songs (2026-11-19)

    def test_defaults_are_fifty_fifty_on_an_old_card(self):
        m = Machine(seed=11)
        counts = self.distribution(m, 193, 2000)
        self.assertEqual(set(counts), {193, 195})
        self.assertAlmostEqual(counts[193] / 2000, 0.5, delta=0.05)

    def test_a_request_outside_the_registry_is_untouched_and_draws_nothing(self):
        m = Machine()
        for track in (12, 13, 14, 18, 24, 206):           # 0..11 are all groups since 2026-11-19
            m.new_scene()
            self.assertEqual(m.pick(track), track)
        self.assertEqual(m.rand_calls, 0)

    def test_one_roll_per_scene(self):
        """Retry, Continue, loop restarts and Practice replays ask again without a scene load: the same song,
        no new draw. A scene load rolls again."""
        m = Machine(seed=5)
        m.tail(22, 0x80 | 0)                                # Comet's arcade songs out of this test
        m.tail(36, 0x80 | 0)
        m.new_scene()
        first = m.pick(2)
        calls = m.rand_calls
        for _ in range(20):
            self.assertEqual(m.pick(2), first)
            self.assertEqual(m.pick(13), 13)            # other requests between (select music) change nothing
        self.assertEqual(m.rand_calls, calls)
        seen = set()
        for i in range(40):
            m.new_scene()
            m.vcount = i * 977
            seen.add(m.pick(2))
        self.assertEqual(seen, {2, 18})

    def test_the_chosen_version_is_also_what_its_own_track_asks_for(self):
        """An added stage picks in Roster_StageLoad and Hamm_XA_Route later asks for that track: a version keeps
        itself, and the default asked again keeps the roll."""
        m = Machine(seed=9)
        for i in range(30):
            m.new_scene()
            m.vcount = i * 31
            t = m.pick(16)
            self.assertEqual(m.pick(t), t)

    def test_after_first_play(self):
        """A fixture arcade track: weight 0 until its stage was rolled once, then its share; a player value applies
        from the start."""
        doc = fixture([group('COMET', 2, dict(track=2, slot=0, default=100), dict(track=18, slot=1, default=100),
                             dict(track=40, slot=2, share=0.25, after_first_play=True))])
        m = Machine(doc, seed=13)
        self.assertEqual(m.tail()[3], 0)
        m.new_scene()
        self.assertIn(m.pick(2), (2, 18))
        self.assertEqual(m.tail()[3], 0x80 | 67)        # from now on its default weight applies, kept on the card
        counts = {}
        for i in range(3000):
            m.new_scene()
            m.vcount = i * 7919
            t = m.pick(2)
            counts[t] = counts.get(t, 0) + 1
        self.assertAlmostEqual(counts[40] / 3000, 67 / 267, delta=0.03)
        # unplayed, never chosen
        m = Machine(doc, seed=17)
        m.new_scene()
        self.assertNotEqual(m.pick(2), 40)
        # set by the player before the stage was ever played
        m = Machine(doc, seed=19)
        m.tail(2, 0x80 | 100)
        m.tail(0, 0x80 | 0)
        m.tail(1, 0x80 | 0)
        m.new_scene()
        self.assertEqual(m.pick(2), 40)

    def test_unset_bytes_keep_meaning_the_default(self):
        """After a roll the group's unset bytes hold their default without bit 7: still 'the registry default'."""
        m = Machine(seed=21)
        m.new_scene()
        m.pick(5)
        self.assertEqual(m.tail()[5:7], bytes((100, 100)))
        self.assertEqual(weights_of(T.load(), 5, m.tail()), [(5, 100), (21, 100), (219, 25), (213, 25)])   # played once


class Hooks(unittest.TestCase):
    def test_xa_hook_picks_and_keeps_xa_play_state(self):
        m = Machine(seed=23)
        sp = 0x801FF000
        m.new_scene()
        m.run(m.syms['Song_XaHook'], dict(a0=2, a1=0x5A5A, ra=0x80012345, s0=0, s1=0), stop=XA_CONTINUE)
        s1 = m.u.reg_read(r.UC_MIPS_REG_S1)
        self.assertIn(s1, (2, 18))
        self.assertEqual(m.u.reg_read(r.UC_MIPS_REG_A1), 0x5A5A)
        self.assertEqual(m.u.reg_read(r.UC_MIPS_REG_RA), 0x80012345)
        self.assertEqual(m.u.reg_read(r.UC_MIPS_REG_SP), sp)
        # an exact track (the Options preview): played as asked, no draw, no roll
        calls = m.rand_calls
        m.new_scene()
        m.run(m.syms['Song_XaHook'], dict(a0=0x100 | 18, a1=0, ra=0x80012345), stop=XA_CONTINUE)
        self.assertEqual(m.u.reg_read(r.UC_MIPS_REG_S1), 18)
        self.assertEqual(m.rand_calls, calls)
        self.assertEqual(m.read(m.ram + 1, 1), b'\0')

    def test_scene_entry_only_clears_on_a_new_scene(self):
        m = Machine()
        m.write(m.ram + 1, b'\x03\x12')
        m.run(m.syms['Song_SceneEntry'], dict(a0=5), stop=ROSTER_SCENE_ENTRY)
        self.assertEqual(m.read(m.ram + 1, 2), b'\x03\x12')
        m.run(m.syms['Song_SceneEntry'], dict(a0=0), stop=ROSTER_SCENE_ENTRY)
        self.assertEqual(m.read(m.ram + 1, 1), b'\0')

    def test_tail_pack_writes_both_records_and_ends_a_merge(self):
        m = Machine()
        tail = bytes(range(1, T.TAIL_SIZE + 1))
        m.write(m.ram, b'\x01')
        m.write(m.ram + 4, tail)
        image = 0x80100000
        m.write(image, bytes(0x400))
        m.run(m.syms['Song_TailPack'], dict(a1=image + 0x210, a2=image + 0x310, v1=0x77))
        self.assertEqual(m.read(image + 0x210 + 0x94, T.TAIL_SIZE), tail)
        self.assertEqual(m.read(image + 0x310 + 0x94, T.TAIL_SIZE), tail)
        self.assertEqual(m.read(image + 0x210 + 0x94 + T.TAIL_SIZE, 0xFC - 0x94 - T.TAIL_SIZE), bytes(0xFC - 0x94 - T.TAIL_SIZE))
        self.assertEqual(m.u.reg_read(r.UC_MIPS_REG_V0), image + 0x210)
        self.assertEqual(m.u.reg_read(r.UC_MIPS_REG_V1), 0x77)
        self.assertEqual(m.read(m.ram, 1), b'\0')

    def unpack(self, m, record, flag):
        words = P.unpack_words(m.ram)
        m.write(P.LOAD_COPY, struct.pack(f'<{len(words)}I', *words))
        m.write(0x80023D78, struct.pack('<2I', 0x03E00008, 0))       # stands in for move v0, zero: return
        m.write(m.ram, bytes((flag,)))
        m.run(P.LOAD_COPY, dict(s0=record))

    def test_card_load_takes_the_tail_unless_merging(self):
        m = Machine()
        record = 0x80100010
        card = bytes((1,)) + bytes((0x80 | 30, 0x80 | 70)) + bytes(T.TAIL_SIZE - 3)
        m.write(record + 0x94, card)
        m.write(m.ram + 4, bytes((1, 0x80 | 5)) + bytes(T.TAIL_SIZE - 2))
        self.unpack(m, record, flag=1)                  # merge autosave: RAM keeps its (lowered) value
        self.assertEqual(m.read(m.ram + 4, 2), bytes((1, 0x80 | 5)))
        self.assertEqual(m.read(m.ram, 1), b'\0')
        self.unpack(m, record, flag=0)                  # boot / LOAD DATA: the card's tail
        self.assertEqual(m.read(m.ram + 4, T.TAIL_SIZE), card)

    def test_an_old_card_loads_as_defaults(self):
        m = Machine()
        record = 0x80100010
        m.write(record + 0x94, bytes(T.TAIL_SIZE))      # old records: always zero after the struct
        m.write(m.ram + 4, bytes((1,)) + bytes((0x85,)) * (T.TAIL_SIZE - 1))
        self.unpack(m, record, flag=0)
        self.assertEqual(m.tail(), bytes(T.TAIL_SIZE))

    def test_load_merge_sets_the_flag_and_continues_to_the_load(self):
        m = Machine()
        m.run(m.syms['Song_LoadMerge'], dict(a0=0), stop=0x80023E90)
        self.assertEqual(m.read(m.ram, 1), b'\x01')
        self.assertEqual(m.u.reg_read(r.UC_MIPS_REG_A0), 0)


class LoadDelays(unittest.TestCase):
    """The same code under tools/r3000_machine.py, which orders loads and branches as the R3000 does (Unicorn does
    not model the load delay slot). 2026-11-18: the first build's Song_Pick epilogue read ra in the slot after
    `lw ra` and jumped into the title overlay's BSS; this test runs the whole XA path the console way."""

    OUT = 0x80100010

    def setUp(self):
        from r3000_machine import Machine
        self.code, self.syms = P.compile_code(ROSTER_SCENE_ENTRY, work=ROOT / 'BAG2_build/generated/soundtrack_pick/test')
        m = self.m = Machine()
        for n, lo, hi, _ in P.REGIONS:
            m.blob(lo, self.code[n])
        state = 0x80100000
        # BIOS rand (A0:2Fh at BFC02200), with its state in RAM
        rand = (0x3C010000 | state >> 16, 0x8C230000 | state & 0xFFFF, 0x3C0141C6, 0x34214E6D, 0x00610019,
                0x00001812, 0x24633039, 0x3C010000 | state >> 16, 0xAC230000 | state & 0xFFFF, 0x00031402,
                0x03E00008, 0x30427FFF)
        m.blob(RAND, struct.pack(f'<{len(rand)}I', *rand))
        m.put(state, 1)
        # 80035770 stands in for the rest of Xa_Play: record s1 (the track) and a1, then return
        out = (0x3C010000 | self.OUT >> 16, 0xAC310000 | self.OUT & 0xFFFF, 0xAC250000 | (self.OUT + 4) & 0xFFFF,
               0x03E00008, 0)
        m.blob(XA_CONTINUE, struct.pack('<5I', *out))

    def test_xa_path_runs_and_picks_both_versions(self):
        m, ram = self.m, P.song_ram()
        m.put(ram + 5 + 22, 0x80 | 0, 1)                        # Comet's arcade songs out of this two-version test
        m.put(ram + 5 + 36, 0x80 | 0, 1)
        counts = {}
        for i in range(400):
            m.put(ram + 1, 0, 1)                               # a new scene
            m.put(VCOUNT, i * 2654435761 & 0xFFFFFFFF)
            m.run(self.syms['Song_XaHook'], 2, 0x5A5A)
            t = m.get(self.OUT)
            self.assertEqual(m.get(self.OUT + 4), 0x5A5A)
            self.assertEqual(m.regs[29], 0x801FF000)
            counts[t] = counts.get(t, 0) + 1
            m.run(self.syms['Song_XaHook'], 2, 0)               # the same scene asks again: the same song
            self.assertEqual(m.get(self.OUT), t)
        self.assertEqual(set(counts), {2, 18})
        self.assertAlmostEqual(counts[2] / 400, 0.5, delta=0.1)
        m.run(self.syms['Song_XaHook'], 13, 0)                  # not a group: untouched
        self.assertEqual(m.get(self.OUT), 13)
        m.run(self.syms['Song_XaHook'], 0x100 | 18, 0)          # exact track
        self.assertEqual(m.get(self.OUT), 18)

    def test_pick_returns_to_its_caller(self):
        m = self.m
        m.put(P.song_ram() + 1, 0, 1)
        m.run(self.syms['Song_Pick'], 193)
        self.assertIn(m.regs[2], (193, 195))
        self.assertEqual(m.regs[29], 0x801FF000)
        m.run(self.syms['Song_Pick'], 206)
        self.assertEqual(m.regs[2], 206)


class Candidate(unittest.TestCase):
    """The built executable holds this code and its hooks (skipped without a build that has them)."""

    def setUp(self):
        import ce_paths
        build = ROOT / os.environ['CE_TEST_BUILD'] if os.environ.get('CE_TEST_BUILD') else ce_paths.CANDIDATE
        path = build / 'files/SLUS_011.59'
        if not path.exists():
            self.skipTest('no built executable')
        self.exe = path.read_bytes()
        off = 0x800 + 0x8004BEB4 - 0x80010000
        if self.exe[off:off + 4] == bytes.fromhex('0980013c'):
            self.skipTest('the build predates the song choice (_patch_pad still there)')

    def test_code_and_hooks(self):
        import roster
        _, entries = roster.compile_code()
        code, syms = P.compile_code(entries['Roster_SceneEntry'])
        at = lambda a: 0x800 + a - 0x80010000
        word = lambda a: struct.unpack_from('<I', self.exe, at(a))[0]
        for n, lo, hi, _ in P.REGIONS:
            self.assertEqual(self.exe[at(lo):at(hi)], code[n].ljust(hi - lo, b'\0'), n)
        self.assertEqual(word(0x80023A64), P.j(3, syms['Song_TailPack']))
        self.assertEqual(word(0x8002436C), P.j(3, syms['Song_LoadMerge']))
        self.assertEqual(word(0x80025040), P.j(3, syms['Song_LoadMerge']))
        self.assertEqual(word(P.SCENE_LOAD), P.j(2, syms['Song_SceneEntry']))
        self.assertEqual(struct.unpack_from('<13I', self.exe, at(P.LOAD_COPY)), P.unpack_words(P.song_ram()))
        self.assertEqual(word(0x8004AA64), P.j(2, 0x8002ECF0))      # the Frida XA hook still ends here
        self.assertEqual(word(0x8002ED44), P.song_ram())             # Song_Api


if __name__ == '__main__':
    unittest.main()
