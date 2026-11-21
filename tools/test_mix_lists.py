"""Mix rebalance (tools/combat/mix_rebalance.py -> tools/combat/mix_lists.json -> tools/combat/mix_lists.py), NEW CE
2026-11-19.

Data checks: every character the build fields has 73 Mix lists; each list is 1 to 7 steps (the tempo cap of its
song) ending on a face button; a rebalanced command keeps its old command inside it exactly (same order, same
inputs, same final button: since 2026-11-20 no arrow/button swaps); Robo-Z and Pander (the reference) are
unchanged; the four BAG1 characters with no Mix lists of their own have new ones; every inheritance equals its
parent; two characters share a list for the same id only where the retail game already did; each retail
character's lists fit its program's list region; the generator is deterministic.
Difficulty curve (2026-11-20 recalibration, user spec Part III): no character gets easier than retail; levels 0 and
1 stay accessible (mean inputs at most the curve target + 0.5, or the retail mean where retail was already
longer); Pander and Robo-Z remain the two hardest characters by tools/combat/mix_difficulty.py.

Build check (set BAG2_MIX_BUILD to a build folder, e.g. BAG2_build/tests/combat-rebalance): the audit of the built
image (tools/bag2_moves.audit) has exactly these Mix lists for every character, and Normal and Easy as before.

    python -m unittest tools.test_mix_lists -v
"""
import csv
import json
import os
import sys
import unittest
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/combat'))
DOC = json.loads((ROOT / 'tools/combat/mix_lists.json').read_text(encoding='utf-8'))
BEFORE = ROOT / 'notes/combat_rebalance_20261117/mix_audit_before.csv'
IDS = [str(i) for i in list(range(1, 43)) + list(range(50, 81))]


def before():
    out = defaultdict(dict)
    for r in csv.DictReader(BEFORE.open(encoding='utf-8')):
        out[(r['character'], r['mode'])].setdefault(r['id'], r['inputs'])
    return out


class MixData(unittest.TestCase):
    def test_every_character_has_73_lists(self):
        old = before()
        names = {c for c, _ in old}
        self.assertEqual(set(DOC['characters']), names)
        for name, d in DOC['characters'].items():
            self.assertEqual(sorted(d['lists'], key=int), IDS, name)

    def test_list_shape(self):
        caps = {r['character']: int(r['tempo_max_steps']) for r in csv.DictReader(BEFORE.open(encoding='utf-8'))}
        for name, d in DOC['characters'].items():
            cap = 7 if d['source'].startswith('reference') else caps[name]
            for cid, s in d['lists'].items():
                steps = s.split()
                self.assertTrue(1 <= len(steps) <= cap, (name, cid, s))
                self.assertIn(steps[-1], 'OXTS', (name, cid, s))
                self.assertTrue(all(x in 'URDLOXTS' for x in steps), (name, cid, s))

    def test_rebalanced_commands_keep_their_shape(self):
        old = before()
        for name, d in DOC['characters'].items():
            if d['source'] != 'rebalanced':
                continue
            grew = 0
            for cid, s in d['lists'].items():
                new, was = s.split(), old[(name, 'mix')][cid].split()
                self.assertEqual(new[-1], was[-1], (name, cid))
                self.assertGreaterEqual(len(new), len(was), (name, cid))
                j = 0                    # the old command inside the new one, exactly (2026-11-20: no swaps)
                for x in new[:-1]:
                    if j < len(was) - 1 and x == was[j]:
                        j += 1
                self.assertEqual(j, len(was) - 1, (name, cid, ' '.join(was), s))
                grew += len(new) > len(was)
            # 2026-11-20: a character already at the curve keeps its retail lists (Bi-O); growth is not required

    def test_reference_unchanged_new_lists_and_inheritance(self):
        old = before()
        for name in DOC['reference']:
            self.assertEqual(DOC['characters'][name]['lists'], old[(name, 'mix')], name)
        for name in ('Frida', 'Hamm', 'Pinky', 'Gas-O'):
            d = DOC['characters'][name]
            self.assertTrue(d['source'].startswith('new'), name)
            # built from the character's own BAG1 moves: most commands differ from the placeholder lists it had
            self.assertGreater(sum(d['lists'][c] != old[(name, 'mix')][c] for c in IDS), 36, name)
        for name, d in DOC['characters'].items():
            if d['source'].startswith('inherits'):
                self.assertEqual(d['lists'], DOC['characters'][d['source'].split(' ', 1)[1]]['lists'], name)
        self.assertEqual(DOC['characters']['Burger Dog']['source'], 'inherits Hamm')

    def test_first_groove_versions_vary_slightly(self):
        """User, 2026-11-19: a 1st Groove version's Mix lists come from its BAG2 counterpart's rebalanced ones and may
        vary slightly: per id the same length and final button, at most one preliminary step different, and
        about a fifth of the commands varied."""
        pairs = {'Heat (BAG1)': 'Heat', 'Strike (BAG1)': 'Strike', 'Kelly (BAG1)': 'Kelly', 'Shorty (BAG1)': 'Shorty',
                 'Hiro (BAG1)': 'Hiro', 'Kitty-N (BAG1)': 'Kitty-N', 'Capoeira (BAG1)': 'Capoeira',
                 'Robo-Z (BAG1)': 'Robo-Z Gold'}
        import mix_middle as Mid
        n20 = json.loads(Mid.NOV20.read_text(encoding='utf-8'))['characters']
        for child, parent in pairs.items():
            d, p = DOC['characters'][child], DOC['characters'][parent]
            self.assertEqual((d['source'], d['parent']), (f'varies {parent}', parent))
            differ = []
            for cid in IDS:
                a, b = d['lists'][cid].split(), p['lists'][cid].split()
                if d.get('pressure_capped') and (len(a), a[-1]) != (len(b), b[-1]):
                    # 2026-11-21: a version on a faster song may take its counterpart's 2026-11-20 command back
                    b = n20[parent]['lists'][cid].split()
                self.assertEqual((len(a), a[-1]), (len(b), b[-1]), (child, cid))
                n = sum(x != y for x, y in zip(a, b))
                self.assertLessEqual(n, 2, (child, cid))          # one changed step, or two traded places
                if n:
                    differ.append(int(cid))
            self.assertEqual(differ, d['varied'], child)
            self.assertTrue(10 <= len(differ) <= 20, (child, len(differ)))

    def test_no_two_characters_share_a_list(self):
        seen = defaultdict(list)
        for name, d in DOC['characters'].items():
            if not d['source'].startswith('inherits'):
                for cid, s in d['lists'].items():
                    seen[(cid, s)].append(name)
        family = lambda v: len(v) == 2 and any(DOC['characters'][n].get('parent') in v for n in v)
        old = before()
        # allowed: a list the retail game already shared (every non-variant character involved keeps its own
        # retail list there); a 1st Groove version may share its counterpart's
        retail = lambda cid, s, v: all(old[(n, 'mix')].get(cid) == s for n in v
                                       if not DOC['characters'][n].get('parent'))
        self.assertEqual({k: v for k, v in seen.items() if len(v) > 1 and not family(v) and not retail(*k, v)}, {})

    def test_harder_and_fits(self):
        import mix_rebalance as G
        old = before()
        for name, d in DOC['characters'].items():
            if d['source'] in ('rebalanced',) or d['source'].startswith('new'):
                # 2026-11-20: never easier than retail (equal when retail was already at the curve)
                self.assertGreaterEqual(sum(len(s.split()) for s in d['lists'].values()),
                                        sum(len(s.split()) for s in old[(name, 'mix')].values()), name)
                size = G.packed([s.split() for s in list(old[(name, 'normal')].values()) + list(old[(name, 'easy')].values())
                                 + list(d['lists'].values())])
                self.assertLessEqual(size, G.REGION[name], name)

    def test_early_levels_stay_accessible(self):
        """User, 2026-11-21 (middle ground): L0 accessible, L1 moderate. Each stays at most halfway from the gentle
        2026-11-20 lists toward the 2026-11-19 ones in execution effort (mix_difficulty.py), and below the
        character's own level 3."""
        import mix_difficulty as Dif
        import mix_middle as Mid
        n19 = json.loads(Mid.NOV19.read_text(encoding='utf-8'))['characters']
        n20 = json.loads(Mid.NOV20.read_text(encoding='utf-8'))['characters']
        e = lambda lists, ids: sum(Dif.metrics(lists[str(i)])['effort'] for i in ids) / len(ids)
        for name, d in DOC['characters'].items():
            if not (d['source'] == 'rebalanced' or d['source'].startswith('new')):
                continue
            for g, ids in (('L0', range(1, 5)), ('L1', range(5, 11))):
                lo, hi = e(n20[name]['lists'], ids), e(n19[name]['lists'], ids)
                self.assertLessEqual(e(d['lists'], ids), lo + 0.5 * max(0.0, hi - lo) + 1e-9, (name, g))
                self.assertLess(e(d['lists'], ids), e(d['lists'], range(17, 23)), (name, g, 'below level 3'))

    def test_pander_and_robo_stay_hardest(self):
        import mix_difficulty as M
        rows = sorted(M.report(), key=lambda r: -r['pressure_home'])
        top = []
        for r in rows:
            fam = 'Robo-Z' if r['name'].startswith('Robo-Z') else r['name']
            if fam not in top:
                top.append(fam)
        self.assertEqual(set(top[:2]), {'Pander', 'Robo-Z'}, top[:4])

    def test_generator_is_deterministic(self):
        """Both generators reproduce their files: mix_rebalance the archived 2026-11-20 dataset, mix_middle (2026-11-21)
        the live lists from it and the 2026-11-19 archive."""
        import mix_rebalance as G
        import mix_middle as Mid
        for gen, run in ((G, G.rebalance), (Mid, Mid.build)):
            data = gen.OUT.read_bytes()
            try:
                run()
                self.assertEqual(gen.OUT.read_bytes(), data, gen.__name__)
            finally:
                gen.OUT.write_bytes(data)


@unittest.skipUnless(os.environ.get('BAG2_MIX_BUILD'), 'set BAG2_MIX_BUILD to a build folder')
class MixBuild(unittest.TestCase):
    def test_built_lists(self):
        import bag2_moves
        rows, _ = bag2_moves.audit(Path(os.environ['BAG2_MIX_BUILD']) / 'files')
        old = before()
        got = defaultdict(dict)
        for r in rows:
            got[(r['character'], r['mode'])][str(r['id'])] = r['inputs']
            self.assertEqual(r['all_copies_equal'], 1, (r['character'], r['mode'], r['id']))
        for name, d in DOC['characters'].items():
            self.assertEqual(got[(name, 'mix')], d['lists'], name)
            for mode in ('normal', 'easy'):
                self.assertEqual(got[(name, mode)], old[(name, mode)], (name, mode))


if __name__ == '__main__':
    unittest.main(verbosity=2)
