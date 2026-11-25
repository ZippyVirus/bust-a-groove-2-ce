"""Game Flow Extension as a Studio component (NEW CE 2026-11-25): the carry layout, the Studio locators, the relink
loader without the extension, and the refusal of Ghidra byte edits to the source-owned component.

    python tools/test_game_flow_extension_studio.py
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_ghidra as g
import game_flow_extension as X


def archive(entries):
    """A minimal DF2_ archive with the given entry bodies."""
    head = 8 + 8 * len(entries)
    out = bytearray(b'DF2_' + struct.pack('<I', len(entries)) + bytes(8 * len(entries)))
    out += bytes((-len(out)) % 2048)
    for i, body in enumerate(entries):
        struct.pack_into('<II', out, 8 + 8 * i, len(out), len(body))
        out += body + bytes((-len(body)) % 2048)
    assert head <= 2048
    return bytes(out)


def game_flow(fill=0x11):
    return b'DBI_' + struct.pack('<II', X.GF_BODY, X.GF_BSS) + bytes([fill]) * X.GF_BODY


class Layout(unittest.TestCase):
    def setUp(self):
        self.plain = archive([b'x' * 16] * 4 + [game_flow()])
        self.image = bytes(range(256)) * 20                     # 5,120 bytes, not a multiple of 16 KB
        self.grown, self.info = X.grow_entry(self.plain, self.image)

    def test_present(self):
        self.assertFalse(X.present(self.plain))
        self.assertTrue(X.present(self.grown))

    def test_component_is_the_padded_image(self):
        off, size = g.span(self.grown, X.LOCATOR)
        self.assertEqual(size, X.EXT_SIZE)
        self.assertEqual(self.grown[off:off + size], X.padded(self.image))

    def test_game_flow_prefix_unchanged(self):
        gf = dict(kind='overlay', entry=X.GF_ENTRY, mapped_size=X.GF_BODY)
        a, n = g.span(self.plain, gf)
        b, m = g.span(self.grown, gf)
        self.assertEqual((n, m), (X.GF_BODY, X.GF_BODY))
        self.assertEqual(self.plain[a:a + n], self.grown[b:b + m])

    def test_zeroed_extent_and_descriptor(self):
        off, size = struct.unpack_from('<II', self.grown, 8 + 8 * X.GF_ENTRY)
        body, bss = struct.unpack_from('<II', self.grown, off + 4)
        self.assertEqual(X.GF_BASE + body + bss, X.GF_ZERO_END)
        d = struct.unpack_from('<8I', self.grown, off + 12 + X.L['GFX_CARRY'] - X.GF_BASE)
        self.assertEqual(d[:4], (X.L['GFX_MAGIC'], X.L['GFX_BASE'], X.EXT_SIZE, 1))
        self.assertLessEqual(self.info['sectors'] * 2048 + 16, X.LOADER_FRAME - 16)

    def test_loaders_leave_out_an_absent_extension(self):
        comps = [dict(name='Game Flow'), dict(name=X.COMPONENT)]
        self.assertEqual([c['name'] for c in X.components(comps, self.plain)], ['Game Flow'])
        self.assertEqual([c['name'] for c in X.components(comps, self.grown)], ['Game Flow', X.COMPONENT])

    def test_oversize_image_refused(self):
        with self.assertRaises(SystemExit):
            X.padded(bytes(X.EXT_SIZE + 4))


class StudioEdits(unittest.TestCase):
    def test_byte_edits_to_the_extension_are_refused(self):
        doc = dict(schema=1, profile=dict(experiments=['community']), components=[dict(
            name=X.COMPONENT, file='BUST2.BIN', locator=X.LOCATOR, size=X.EXT_SIZE, baseline_sha256='0' * 64,
            changes=[dict(offset=0, old='00', new='01')])])
        real = g.read_edits
        g.read_edits = lambda: doc
        try:
            out = g.ROOT / 'BAG2_build/tests/_gfx_studio_unittest'
            with self.assertRaisesRegex(ValueError, 'source-owned|compiled from'):
                g.apply_edits('USA', {}, out)
        finally:
            g.read_edits = real


class Registration(unittest.TestCase):
    def test_manifest_registers_the_component(self):
        if not g.MANIFEST.exists():
            self.skipTest('no Studio workspace manifest in this checkout')
        c = X.registered()
        self.assertEqual(c['project_path'], X.PROJECT_PATH)
        baseline = Path(c['baseline']).read_bytes()
        self.assertEqual(len(baseline), X.EXT_SIZE)
        self.assertEqual(X.sha(baseline), c['baseline_sha256'])


if __name__ == '__main__':
    unittest.main()
