"""Every BAG1 port's donor clips touch the floor where the donor does (NEW CE gate test, 2026-11-14).

User report (2026-11-14): Capoeira (1G) floated in his miss animation, "a consistent issue among these ports".
Donor clips (BAG2 animations in the roles BAG1 has no clip for: the reactions after a miss or an attack, the
clips around the win screen, build_frida_model.DONOR_FILL) were only scaled by the standing hip ratio, so on a
BAG1 skeleton their lowest vertex missed the floor by up to thousands of model units. donor_clip(ground=...) now
corrects the root height per key (tools/clip_ground.py poses the clips as the game does).

Checked here, for every *_assets.py that builds donor clips (new ports are picked up automatically) and for
Frida's own builder: each donor slot of the generated clip block keeps its lowest posed vertex within TOLERANCE
of (port floor + scale x (donor lowest vertex - donor floor)) at every key.
"""
import importlib
import inspect
import re
import unittest
from pathlib import Path

import numpy as np

import build_frida_model as f

HERE = Path(__file__).resolve().parent
TOLERANCE = 64          # model units; a correction is quantised to 16 (root value / 2 x 32)
CALL = re.compile(r"ground_rigs\(source\('([^']+)'\)\[0\],\s*own\[0\],\s*'(\w+)',\s*([\w.]+)\)")


def port_modules():
    names = sorted(p.stem for p in HERE.glob('*_assets.py') if 'donor_clip(' in p.read_text(encoding='utf-8'))
    return [importlib.import_module(n) for n in names]


def check(case, label, model, own, code, row, block):
    retail = f.kids(f.BAG2_BIN.read_bytes())
    donor, _ = f.anim.clip_list(f.kids(retail[row])[1])
    root = lambda c: np.array(f.anim.decode_clip(c)['tracks'][-1])[:, 1].mean()
    scale = root(own[0]) / root(donor[0])
    target, src = f.ground_rigs(model, own[0], code, row)
    clips, _ = f.anim.clip_list(block)
    checked = 0
    for i in f.DONOR_FILL:
        if i >= len(clips) or len(clips[i]) <= 8 or len(donor[i]) <= 8:
            continue
        if clips[i] != f.donor_clip(donor[i], scale, (target, src)):
            continue                      # the slot holds the port's own clip (result clips, aliases)
        want = [target.floor + scale * (p[2] - src.floor) for p in src.clip_profile(donor[i])]
        have = [p[2] for p in target.clip_profile(clips[i])]
        worst = max(abs(h - w) for h, w in zip(have, want))
        case.assertLessEqual(worst, TOLERANCE, f'{label} clip {i}: lowest vertex off by {worst:.0f}')
        checked += 1
    case.assertGreater(checked, 0, f'{label}: no donor clip checked')
    return checked


class PortFloorContact(unittest.TestCase):
    def test_every_port_builder_grounds_its_donor_clips(self):
        mods = port_modules()
        self.assertGreaterEqual(len(mods), 11)
        for m in mods:
            src = inspect.getsource(m.clip_block)
            call = CALL.search(src)
            self.assertIsNotNone(call, f'{m.__name__}.clip_block does not pass ground_rigs to donor_clip')
            path, code, row_expr = call.groups()
            row = f.DONOR_MODEL if 'DONOR' in row_expr else m.MODEL_ROW
            own, _ = f.anim.clip_list(m.source(path)[1])
            with self.subTest(port=m.__name__):
                check(self, m.__name__, m.source(path)[0], own, code, row, m.clip_block())

    def test_built_candidate_ships_the_grounded_clips(self):
        """The disc's clip blocks come from committed C (decomp/<port>/assets/<port>_clips.c, tools/c_assets.py),
        not from clip_block(): a stale C export ships the old floating clips while the generator passes. Every
        registered port's model rows (both costumes) must hold exactly clip_block()'s bytes."""
        import json
        import ce_paths
        game = f.kids((ce_paths.CANDIDATE / 'prelink/BUST2.BIN').read_bytes())
        reg = json.loads((HERE / 'bag1_ports.json').read_text(encoding='utf-8'))
        rows = {}
        for entry in reg['roster'] + reg['native_ids']:
            if entry.get('studio_rows'):          # Frida, Hamm: Studio rows, no generated clip C (2026-11-18)
                continue
            module = entry['overlay'].removesuffix('_overlay') + '_assets'
            rows[module] = (entry['rows']['model'], entry['rows']['alt_model'])
        self.assertGreaterEqual(len(rows), 10)
        for module, pair in sorted(rows.items()):
            want = importlib.import_module(module).clip_block()
            for row in pair:
                with self.subTest(port=module, row=row):
                    self.assertTrue(f.kids(game[row])[1] == want, f'{module} row {row}: clips differ from clip_block()')
        import hamm_assets
        # Final-archive rows as test_bag1_animation_policy reads them (Frida 37; Hamm 48 and 138). build_frida_model's
        # 129/130 are its own intermediate archive, not the candidate's rows.
        for module, want, pair in (('Frida', f.clip_block(), (37,)), ('Hamm', hamm_assets.clip_block(), (48, 138))):
            for row in pair:
                with self.subTest(port=module, row=row):
                    self.assertTrue(f.kids(game[row])[1] == want, f'{module} row {row}: clips differ from clip_block()')

    def test_frida(self):
        k = f.kids((f.BAG1 / 'PLAYER2/P_FRIEA2.DFS').read_bytes())
        own, _ = f.anim.clip_list(k[1])
        check(self, 'Frida', k[0], own, 'FRIE', f.DONOR_MODEL, f.clip_block())


if __name__ == '__main__':
    unittest.main()
