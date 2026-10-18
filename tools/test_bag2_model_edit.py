"""Tests for bag2_model_edit.py (no Blender needed). Run: python -m unittest discover -s tools -p test_bag2_model_edit.py

The Blender 5.2 round trip itself was checked by hand (docs/MODEL_EDITING.md, Validation); these tests cover the
format code and the import logic on .glb files edited directly.
"""
import json
import os
import struct
import sys
import tempfile
import unittest

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bag2_model_edit as E  # noqa: E402

BIO_ALT = 195


def load_glb(path):
    g = E.Glb(path)
    return g.js, bytearray(g.bin)


def save_glb(path, js, bin_):
    E.write_container(path, js, bin_)


def positions(js, bin_, prim):
    a = js['accessors'][prim['attributes']['POSITION']]
    v = js['bufferViews'][a['bufferView']]
    off = v.get('byteOffset', 0) + a.get('byteOffset', 0)
    return off, np.frombuffer(bytes(bin_[off:off + 12 * a['count']]), np.float32).reshape(-1, 3).copy()


def joints(js, bin_, prim):
    a = js['accessors'][prim['attributes']['JOINTS_0']]
    v = js['bufferViews'][a['bufferView']]
    off = v.get('byteOffset', 0) + a.get('byteOffset', 0)
    return np.frombuffer(bytes(bin_[off:off + 8 * a['count']]), np.uint16).reshape(-1, 4)[:, 0]


class ModelEditTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.bin = open(E.BIN, 'rb').read()
        cls.tmp = tempfile.mkdtemp()
        cls.orig = os.path.join(cls.tmp, 'bio_alt.glb')
        cls.cos = E.Costume(cls.bin, BIO_ALT)
        E.export(cls.cos, cls.orig)

    def test_serializer_identity(self):
        """Every costume model block re-serialises byte for byte from its parsed form."""
        n = 0
        for e in list(range(123, 159)) + list(range(195, 231)):      # model entries (159-194: textures)
            model = E.kids(E.entry(self.bin, e))[0]
            nodes, order, spans = E.node_spans(model)
            meshes = {i: nd['mesh'] for i, nd in enumerate(nodes) if nd['type'] == 1}
            self.assertEqual(E.model_bytes(model, nodes, order, spans, meshes), model, f'entry {e}')
            n += 1
        self.assertEqual(n, 72)

    def test_noop_roundtrip(self):
        log = []
        cos, entry, tims = E.import_costume(self.bin, BIO_ALT, self.orig, log)
        self.assertEqual(entry, cos.entry)
        self.assertEqual(tims, {})
        self.assertIn('parts rebuilt: none', log)

    def test_head_dome(self):
        """Push the upper head (node 14) outward: node 14 is rebuilt, nothing is new, vertices land where placed."""
        js, bin_ = load_glb(self.orig)
        head_world = []
        for prim in js['meshes'][0]['primitives']:
            off, P = positions(js, bin_, prim)
            J = joints(js, bin_, prim)
            sel = (J == 14) & (P[:, 1] > 45000 / E.SCALE)
            P[sel] = P[sel] * np.array([1.2, 1.0, 1.2], np.float32)
            head_world += [tuple(np.round(p * E.SCALE)) for p in P[sel]]
            bin_[off:off + P.nbytes] = P.astype(np.float32).tobytes()
        self.assertTrue(head_world)
        path = os.path.join(self.tmp, 'dome.glb')
        save_glb(path, js, bin_)
        log = []
        cos, entry, tims = E.import_costume(self.bin, BIO_ALT, path, log)
        self.assertIn('parts rebuilt: node14', log)
        self.assertTrue(any(' 0 new triangles' in line for line in log), log)
        model = E.kids(entry)[0]
        got = {tuple(np.round(c[0])) for f in E.faces_of(model, cos) for c in f['corners'] if c[1] == 14}
        missing = [p for p in set(head_world) if not any(np.abs(np.subtract(p, q)).max() <= 1 for q in got)]
        self.assertEqual(missing, [])
        self.assertTrue(any('+' in line and 'memory P1' in line for line in log))

    def _palette_check(self, n_colours):
        """Paint palette 1's used pixels in bands of n new colours; return (log, wrong pixels per palette)."""
        import io
        from PIL import Image, ImageDraw
        G = E.G
        cos = self.cos
        orig = lambda r: np.array(Image.open(io.BytesIO(G.tim_png(cos.tims[0], r, False))).convert('RGBA'))
        masks = {}
        for row in range(cos.tims[0]['clut'].shape[0]):
            m = Image.new('1', (256, 256))
            for f in cos.faces:
                if f['mat'] in (f'tex_s0_p{row}', f'dtex_s0_p{row}'):
                    ImageDraw.Draw(m).polygon([c[3] for c in f['corners']], fill=1, outline=1)
            masks[row] = np.array(m)
        img = orig(1).copy()
        cols = np.random.default_rng(1).integers(0, 256, (n_colours, 3))
        for y, x in zip(*np.nonzero(masks[1] & (img[..., 3] > 0))):
            img[y, x] = list(cols[(y // 8) % n_colours]) + [255]
        log = []
        idx, pal = E.encode_textures(cos, {(0, 1, False): img}, cos.faces, log)[0]
        tim = dict(cos.tims[0], idx=idx, clut=pal)
        wrong = []
        for row, m in masks.items():
            want = img if row == 1 else orig(row)
            got = np.array(Image.open(io.BytesIO(G.tim_png(tim, row, False))).convert('RGBA'))
            wrong.append(int(((np.abs(want.astype(int) - got.astype(int)).max(-1) > 8) & m).sum()))
        return log, wrong

    def test_palette_edit_exact(self):
        """8 new colours in one palette: that palette shows them exactly, every other palette is unchanged."""
        log, wrong = self._palette_check(8)
        self.assertEqual(wrong, [0] * len(wrong), log)

    def test_palette_edit_over_16(self):
        """20 colours cannot fit 16 entries: the excess is reported and only the edited palette is affected."""
        log, wrong = self._palette_check(20)
        self.assertIn('WARNING', log[0])
        self.assertGreater(wrong[1], 0)
        self.assertEqual(sum(wrong) - wrong[1], 0)

    def test_budget_refusal(self):
        """Duplicating the whole mesh cannot fit the per-player memory slot."""
        js, bin_ = load_glb(self.orig)
        prims = js['meshes'][0]['primitives']
        js['meshes'][0]['primitives'] = prims + [dict(p) for p in prims]
        # the copies are offset so they do not match the originals
        for prim in js['meshes'][0]['primitives'][len(prims):]:
            a = dict(js['accessors'][prim['attributes']['POSITION']])
            off, P = positions(js, bin_, prim)
            P = P + np.array([0, 0, 0.05], np.float32)
            v = {'buffer': 0, 'byteOffset': len(bin_), 'byteLength': P.nbytes}
            bin_ += P.tobytes()
            js['bufferViews'].append(v)
            a['bufferView'] = len(js['bufferViews']) - 1
            a.pop('byteOffset', None)
            a['min'] = P.min(0).tolist()
            a['max'] = P.max(0).tolist()
            js['accessors'].append(a)
            prim['attributes'] = dict(prim['attributes'], POSITION=len(js['accessors']) - 1)
        js['buffers'][0]['byteLength'] = len(bin_)
        path = os.path.join(self.tmp, 'double.glb')
        save_glb(path, js, bin_)
        with self.assertRaises(E.ImportError_) as cm:
            E.import_costume(self.bin, BIO_ALT, path, [])
        self.assertTrue('memory budget' in str(cm.exception) or 'limit of 256' in str(cm.exception),
                        str(cm.exception))


if __name__ == '__main__':
    unittest.main()
