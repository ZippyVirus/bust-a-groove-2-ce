"""Every BAG1 port says its own BAG1 announcer lines in VERSUS, as P1 and as P2 (NEW CE gate test, 2026-11-24).

User report 2026-11-24: "Hamm's 2 player voice when winning does not play. Ensure all BAG1 character ports have their
2nd player announcer lines from the first game." "2 player" is VERSUS (g_GameType 2), where BAG2 speaks three lines per
match, each through Sfx_PlayInSlot (Main 8002D050), which plays the FIRST loaded SFX table entry with the id
(decomp/main_executable/readable/sfx_lookup.c):

- the intro name calls (Scene_LoadStep 80034DEC..80034F4C): P1's LoadNameVoice[id][0], "vs" 0x3130, then P2's
  LoadNameVoice[id][1]. BAG2 keeps them apart by side: each P1 overlay row's name SEDT holds only 0x3n00 (+ 0x3130),
  each P2 row's only 0x3n01, so whichever banks load, P1's call finds P1's row and P2's call P2's row;
- the winner call (Game Flow MatchEnd_DecideWinner step 3, VERSUS only): WinnerVoiceId[winner's id] in slot 14, from
  the character SFX bank of the winner's own overlay row; then "wins" 0x100.

For every gated port (and Pinky), both sides and both costumes, this checks the built tables and archive rows:
the winner id and the side's name-call id are in that side's overlay row, and the sample they play is BAG1's own one
(BAG1 winner table 80054E3C[bag1 id]; BAG1 name calls 80059B78[bag1 id][side], taken from P_xxxA1.DFS). Frida and
Hamm failed the winner half until 2026-11-24 (they named Heat's 0x1007, in neither bank: silent).
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import build_frida_model as f
import native_tables as N
import port_registry as P
import roster

BAG1_EXE = f.BAG1/'SCUS_942.63'
BAG1_WINNER, BAG1_NAMES = 0x80054E3C, 0x80059B78       # [14] u16; [14][2] u16 (SCUS_942.63)


def at(address):
    return 0x800 + address - 0x80010000


def sedt_samples(b):
    """{sfx id: VAG bytes of the program's first tone} of a SEDT (any number of banks)."""
    if b[:4] != b'SEDT':
        return {}
    n = struct.unpack_from('<I', b, 4)[0]
    offs = list(struct.unpack_from(f'<{n}I', b, 8)) + [len(b)]
    k, out = n // 3, {}
    for g in range(k):
        hdr, body, tab = b[offs[g]:offs[g + 1]], b[offs[k + g]:offs[k + g + 1]], offs[2 * k + g]
        ps, vs = struct.unpack_from('<H', hdr, 0x12)[0], struct.unpack_from('<H', hdr, 0x16)[0]
        sizes = [8 * struct.unpack_from('<H', hdr, 0x820 + 512 * ps + 2 * i)[0] for i in range(1, vs + 1)]
        starts = [sum(sizes[:i]) for i in range(vs)]
        for j in range(struct.unpack_from('<I', b, tab)[0]):
            sid = struct.unpack_from('<H', b, tab + 4 + 8 * j)[0]
            vags = [struct.unpack_from('<h', hdr, 0x820 + 32 * (16 * j + t) + 0x16)[0] for t in range(16)]
            vags = [v for v in vags if v > 0][:hdr[0x20 + 16 * j]]
            if vags and sid not in out:
                v = vags[0] - 1
                out[sid] = bytes(body[starts[v]:starts[v] + sizes[v]])
    return out


def row_samples(row):
    """Samples of every SEDT child of an overlay+texture row, in child order (first id wins, as in the game)."""
    out = {}
    for c in f.kids(row):
        for sid, vag in sedt_samples(c).items():
            out.setdefault(sid, vag)
    return out


_bag1 = {}
# A port takes its character from the USA disc, or from the Japanese one (Bust A Move) by user rule (Hiro (BAG1),
# 2026-11-13); the sound ids are the same on both, the recordings may differ. Either disc's sample is BAG1's own.
DISCS = (('USA', f.BAG1/'PLAYER1E'), ('JPN', f.ROOT/'extracted/BAG1_JPN/PLAYER1'))


def bag1_lines(bag1_id):
    """(winner id, {disc: winner sample}, {disc: [P1 name sample, P2 name sample]}, USA file) from BAG1's discs."""
    if bag1_id not in _bag1:
        exe = BAG1_EXE.read_bytes()
        win = struct.unpack_from('<H', exe, at(BAG1_WINNER) + 2 * bag1_id)[0]
        names = struct.unpack_from('<2H', exe, at(BAG1_NAMES) + 4 * bag1_id)
        wins, calls, first = {}, {}, None
        for disc, folder in DISCS:
            for path in sorted(folder.glob('P_*A1.DFS')):
                samples = row_samples(path.read_bytes())
                if names[0] in samples:
                    wins[disc], calls[disc] = samples[win], [samples[names[0]], samples[names[1]]]
                    first = first or path.name
                    break
        if 'USA' not in wins:
            raise AssertionError(f'BAG1 id {bag1_id}: no P_*A1.DFS holds name call {names[0]:#x}')
        _bag1[bag1_id] = (win, wins, calls, first)
    return _bag1[bag1_id]


def table(name):
    N.layout()
    return next(t for t in N.TABLES if t.name == name)


def exe_value(exe, name, *coords):
    t = table(name)
    o = t.new + sum(a * s for a, s in zip(coords, t.strides(t.new_dims)))
    return int.from_bytes(exe[at(o):at(o) + t.elem], 'little')


def slot_value(archive, exe, roster_id, name, side, *coords):
    """A table value of the slot a roster character binds to (25 + side): its record's bytes, else the slot's row."""
    t = table(name)
    c = list(coords)
    c.insert(t.char_axis, roster.SLOT_FIRST + side)
    o = t.new + sum(a * s for a, s in zip(c, t.strides(t.new_dims)))
    try:
        return int.from_bytes(roster.bound_bytes(archive, roster_id, side, o, t.elem), 'little')
    except ValueError:
        return int.from_bytes(exe[at(o):at(o) + t.elem], 'little')


def ports():
    """(name, character id, BAG1 id, rows) of every gated port, and Pinky (BAG1 id 6, outside the gate's list)."""
    out = []
    for g in P.GATED_PORTS:
        rec = next(p for p in P.characters() if p['id'] == g['char_id'])
        out.append((g['name'], g['char_id'], g['bag1_id'], rec['rows']))
    pinky = P.native('Pinky')
    out.append(('Pinky', pinky['id'], 6, pinky['rows']))
    return out


class PortVoiceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.game = f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def value(self, cid, name, side, *coords):
        if cid >= roster.ROSTER_FIRST:
            return slot_value(self.archive, self.exe, cid, name, side, *coords)
        return exe_value(self.exe, name, cid, *coords)

    def test_bag1_sources(self):
        """The BAG1 table reads are the ones the port tools name (Hamm 0x1307, Frida 0x1104, B-DOG 0x1D05)."""
        self.assertEqual(bag1_lines(3)[0], 0x1307)
        self.assertEqual(bag1_lines(2)[0], 0x1104)
        self.assertEqual(bag1_lines(13)[0], 0x1D05)
        self.assertEqual(bag1_lines(3)[3], 'P_HAM_A1.DFS')

    def test_winner_call_is_bag1s_in_both_sides_banks(self):
        bad = []
        for name, cid, bag1_id, rows in ports():
            _, want, _, _ = bag1_lines(bag1_id)
            for side in range(2):
                win = self.value(cid, 'WinnerVoiceId', side)
                for key in (f'tex{side + 1}', f'alt_tex{side + 1}'):
                    got = row_samples(self.game[rows[key]]).get(win)
                    if got not in want.values():
                        bad.append((name, side + 1, key, hex(win), 'missing' if got is None else 'other sample'))
        self.assertEqual(bad, [])

    def test_name_calls_are_bag1s_per_side(self):
        """P1's intro call is in P1's rows with BAG1's P1 take, P2's in P2's rows with BAG1's P2 take."""
        bad = []
        for name, cid, bag1_id, rows in ports():
            _, _, want, _ = bag1_lines(bag1_id)
            for side in range(2):
                call = self.value(cid, 'LoadNameVoice', side, side)
                for key in (f'tex{side + 1}', f'alt_tex{side + 1}'):
                    got = row_samples(self.game[rows[key]]).get(call)
                    if got not in [w[side] for w in want.values()]:
                        bad.append((name, side + 1, key, hex(call), 'missing' if got is None else 'other sample'))
        self.assertEqual(bad, [])

    def test_port_sfx_ids_are_their_own(self):
        """Every port's character SFX ids (its overlay rows' banks, name calls 0x3000+ aside) lie outside the native
        per-character range 0x1000..0x21FF and are used by no other character. Found 2026-11-24 (user: "Hamm's sfx plays
        over and over again when he got a fever time"): the Fever block every dancer shares (row 33, CharAnimBlock[id][1])
        has clips whose sound events name every native's 0xNN00 / 0xNN01 (Columbo 0x1C04 / 0x1C05) on one frame, so
        that only the dancer whose bank holds the id is heard. Hamm's 0x1Dxx (= Sushi Boy's) and Frida's 0x1Cxx
        (= Columbo's) answered those events on every beat of a two-dancer Fever, and opposite Sushi Boy / Columbo the
        earlier bank answered both characters' ids. They are 0x2Fxx / 0x2Exx now."""
        owner, bad = {}, []
        for name, cid, bag1_id, rows in ports():
            ids = set()
            for key in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'):
                ids |= {i for i in row_samples(self.game[rows[key]]) if 0x100 <= i < 0x3000}
            for i in sorted(ids):
                if 0x1000 <= i < 0x2200:
                    bad.append((name, hex(i), 'native range'))
                if i in owner and owner[i] != name:
                    bad.append((name, hex(i), 'also ' + owner[i]))
                owner.setdefault(i, name)
        self.assertEqual(bad, [])

    def test_shared_fever_block_names_natives_only(self):
        """The premise of the rule above, from the retail shared Fever block: its sound ids are all native ones."""
        retail = f.kids(f.BAG2_BIN.read_bytes())
        exe = (f.ROOT/'extracted/USA/SLUS_011.59').read_bytes()
        second = struct.unpack_from('<36H', exe, at(0x80056704))[1::2]     # CharAnimBlock[id][1]: rows 33..50
        self.assertEqual(sorted(second), list(range(33, 51)))
        for r in second:                     # one block, a near-identical copy per character (row 35 is 8 bytes shorter)
            blk, found = retail[r], set()
            for o in range(0, len(blk) - 12, 2):
                t, fr, v = struct.unpack_from('<3H', blk, o)
                t2, fr2, v2 = struct.unpack_from('<3H', blk, o + 6)
                if t == t2 == 2 and fr == fr2 and v + 0x100 == v2 and 0x1000 <= v < 0x2200:
                    found |= {v, v2}
            self.assertTrue({0x1000, 0x1100, 0x1D00, 0x2100} <= found, (r, sorted(map(hex, found))))
            self.assertTrue(all(0x1000 <= v < 0x2200 for v in found), r)

    def test_name_banks_stay_one_sided(self):
        """BAG2's rule that keeps the two intro calls apart: a P1 row never holds a P2 call id (0x3n01) and a P2 row
        never holds a P1 call id (0x3n00), for every character with rows (native BAG2 rows 87..122 included)."""
        bad = []
        for name, cid, bag1_id, rows in ports():
            for side in range(2):
                for key in (f'tex{side + 1}', f'alt_tex{side + 1}'):
                    calls = [i for i in row_samples(self.game[rows[key]]) if 0x3000 <= i < 0x3130]
                    if any((i & 0xF) != side for i in calls):
                        bad.append((name, key, [hex(i) for i in calls]))
        self.assertEqual(bad, [])


if __name__ == '__main__':
    unittest.main()
