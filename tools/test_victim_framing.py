"""Tests for tools/victim_framing.py (NEW CE code, 2026-11-13): Tsutomu's attack camera frames every victim id.

Retail Tsutomu reads his attack-camera distance from an 18-row overlay table indexed by the victim's id; ports
(19..24) and the loaded roster slots (25/26) read past it (h = 0 or -32768: the camera inside or far from the victim,
so his attack was not on screen against Shorty (1G)).

Differential: the retail and the patched attack start (Tsutomu_AttackCamera_Start) and reframe
(Tsutomu_AttackCamera_Reframe) run under the R3000 interpreter of tools/r3000_machine.py for victim ids 0..26, in
the P1 and P2 layouts, with and without an active victim companion. The patched overlay must leave exactly retail's
state for ids 0..17, and for an added id the state retail leaves for its template (BaseCharacter[id]). Then the build
under test (ce_paths.CANDIDATE): its four overlays carry the change and their headers the grown bss, BaseCharacter
holds the templates, and every roster record writes its template into BaseCharacter for its slot.
"""
import json
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import port_registry
import victim_framing as VF
from r3000_machine import Machine

FINAL = ce_paths.CANDIDATE / 'files'
PRELINK = ce_paths.CANDIDATE / 'prelink'        # Studio layout: the overlays as retail has them
ATTACK, REFRAME = 0x564, 0xA34                  # P1 offsets; P2 = -0x408
GAME_READ = 0x71C                               # P1: lui v0, hi; lw t2, lo(v0): the game-state pointer (+0 type, +4 speed)
OWN, VICTIM, PARTNER, GSTATE = 0x80100000, 0x80104000, 0x80108000, 0x8010C000
STAGE_CALL = 0x801E3C1C
FOCUS_SIDE = 0x801EA08C                         # byte the reframe compares with the victim's side (game type 11)
# Retail BaseCharacter rows 0..17, the relinked rows of ids 18..24 (templates) and, for the test, two bound slots
BASE_CHARACTER = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 5, 2, 10, 7, 4, 8, 0, 0, 0, 4, 9, 0, 1, 5, 4]


def bodies(folder):
    import ce_ghidra as g
    manifest = json.loads(g.MANIFEST.read_text())
    archive = (folder / 'BUST2.BIN').read_bytes()
    out, headers = {}, {}
    for c in manifest['components']:
        if c['name'] in {s[0] for s in VF.SITES}:
            off, size = g.span(archive, c['locator'])
            out[c['name']] = archive[off:off + size]
            headers[c['name']] = struct.unpack_from('<4sII', archive, off - 12)
    return out, headers


def run(body, base, victim_id, partner_on, game=2, focus=0, frames=40, side=0):
    m = Machine()
    m.blob(base, body)
    p1 = base == 0x801CC510
    g = 0x41C if p1 else 0x14
    hi = struct.unpack_from('<I', body, g)[0] & 0xFFFF
    lo = struct.unpack_from('<I', body, g + 8)[0] & 0xFFFF
    actors = ((hi << 16) + (lo - 0x10000 if lo & 0x8000 else lo)) & 0xFFFFFFFF
    m.blob(VF.base_character(), bytes(BASE_CHARACTER))
    m.put(actors + 8 * side, OWN); m.put(actors + 8 * side + 4, 0)
    m.put(actors + 8 * (side ^ 1), VICTIM); m.put(actors + 8 * (side ^ 1) + 4, PARTNER if partner_on else 0)
    m.put(OWN + 4, 3, 1); m.put(OWN + 5, side, 1)
    m.put(VICTIM + 4, victim_id, 1); m.put(VICTIM + 5, side ^ 1, 1)
    m.put(VICTIM + 0x810, 0x1234); m.put(VICTIM + 0x818, -0x3678)
    m.put(PARTNER, 1, 1); m.put(PARTNER + 0x810, 0x3000)
    gh, gl = (struct.unpack_from('<I', body, GAME_READ + (0 if p1 else -0x408) + k)[0] & 0xFFFF for k in (0, 4))
    game_ptr = ((gh << 16) + (gl - 0x10000 if gl & 0x8000 else gl)) & 0xFFFFFFFF
    m.put(game_ptr, GSTATE); m.put(GSTATE, game, 1); m.put(GSTATE + 4, 0x180, 2)
    m.put(FOCUS_SIDE, focus, 1)
    m.hooks[STAGE_CALL] = 'stage'
    off = 0 if p1 else -0x408
    at = base + VF.retail_bss(body)              # inside the body when it carries the effect module (2026-11-22)
    bss = slice(at & 0x1FFFFF, (at + VF.BSS) & 0x1FFFFF)
    m.run(base + ATTACK + off, OWN, frames, 0)
    first = bytes(m.mem[bss])
    m.run(base + REFRAME + off, OWN)
    return first, bytes(m.mem[bss])


class Differential(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = PRELINK if (PRELINK / 'BUST2.BIN').exists() else FINAL
        cls.retail, _ = bodies(folder)
        cls.patched = dict(cls.retail)
        VF.patch_readers(cls.patched)

    def test_layouts(self):
        for name, base, getactors, framing, count in VF.SITES[:2]:
            old, new = self.retail[name], self.patched[name]
            for vid in range(27):
                for partner, game, focus in ((False, 2, 0), (True, 2, 0), (False, 11, 0), (True, 11, 1)):
                    want = run(old, base, BASE_CHARACTER[vid] if vid >= VF.FIRST_ADDED else vid, partner, game, focus)
                    got = run(new, base, vid, partner, game, focus)
                    self.assertEqual(got, want, (name, vid, partner, game, focus))

    def test_retail_reads_past_the_table(self):
        """The bug: retail frames slot 25 with h = -32768 and slot 26 with h = 0 (not like any native)."""
        name, base = VF.SITES[0][:2]
        natives = {run(self.retail[name], base, i, False) for i in range(18)}
        for slot in (25, 26):
            self.assertNotIn(run(self.retail[name], base, slot, False), natives)

    def test_costume2_identical(self):
        for (n1, *_), (n2, *_) in ((VF.SITES[0], VF.SITES[2]), (VF.SITES[1], VF.SITES[3])):
            self.assertEqual(self.retail[n1], self.retail[n2])
            self.assertEqual(self.patched[n1], self.patched[n2])

    def test_only_helper_and_reads_change(self):
        for name, base, getactors, framing, count in VF.SITES:
            old, new = self.retail[name], self.patched[name]
            diff = [i for i in range(0, len(old), 4) if old[i:i + 4] != new[i:i + 4]]
            lo, hi = VF.READ_RANGES[base]
            self.assertTrue(all(getactors <= d < getactors + 4 * len(VF.GET_ACTORS) or lo <= d < hi for d in diff))
            self.assertEqual(len(old), len(new))
            self.assertEqual(VF.reads(list(struct.unpack(f'<{len(new) // 4}I', new[:len(new) // 4 * 4])),
                                      lo // 4, hi // 4, framing & 0xFFFF), [])


@unittest.skipUnless((FINAL / 'BUST2.BIN').exists(), 'no build under test')
class Built(unittest.TestCase):
    def test_overlays_carry_the_change(self):
        got, headers = bodies(FINAL)
        for name, base, getactors, framing, count in VF.SITES:
            body = got[name]
            words = struct.unpack_from(f'<{len(VF.GET_ACTORS)}I', body, getactors)
            self.assertEqual(list(words), VF.get_actors(words[0] & 0xFFFF, words[2] & 0xFFFF, framing,
                                                        VF.scratch(base, body)), name)
            # an overlay with Tsutomu's effect module (2026-11-22) has its bss in the body: 0 -> 4 for g_FramingH
            self.assertEqual(headers[name][2], 4 if VF.has_module(body) else VF.NEW_BSS, name)

    def test_base_character_rows(self):
        import native_tables as N
        exe = (FINAL / 'SLUS_011.59').read_bytes()
        at = 0x800 + VF.base_character() - 0x80010000
        self.assertEqual(list(exe[at:at + 25]), BASE_CHARACTER[:18] + [N.TEMPLATES.get(i, 0) for i in range(18, 25)])

    def test_records_write_slot_template(self):
        import roster
        archive = (FINAL / 'BUST2.BIN').read_bytes()
        for c in port_registry.ROSTER:
            for side in range(2):
                slot = roster.SLOT_FIRST + side
                got = roster.bound_bytes(archive, c['id'], side, VF.base_character() + slot, 1)[0]
                self.assertEqual(got, BASE_CHARACTER[c['template']], (c['name'], side))


if __name__ == '__main__':
    unittest.main()
