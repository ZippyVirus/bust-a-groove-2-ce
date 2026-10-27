"""Source integrity, independent reference and binary round-trip tests."""
import json
from pathlib import Path
import struct
import unittest

import bag2_moves as m


class Moves(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.doc = m.extract()

    def test_complete_catalog(self):
        self.assertEqual(len(self.doc['characters']), 19)
        copies = 0
        for c in self.doc['characters']:
            self.assertEqual(set(c['modes']), {'easy', 'normal', 'mix'})
            for rows in c['modes'].values():
                self.assertEqual([r['id'] for r in rows], m.IDS)
                for r in rows:
                    copies += len(r['variants'])
                    self.assertEqual(len({tuple(v['inputs']) for v in r['variants']}), 1)
        self.assertEqual(copies, 16206)

    def test_every_sequence_roundtrips_original_bytes(self):
        for c in self.doc['characters']:
            for rows in c['modes'].values():
                for row in rows:
                    for v in row['variants']:
                        source = v['source']
                        encoded = m.encode(v['inputs'])
                        self.assertEqual(encoded.hex(), source['expected_sequence_hex'])
                        body = bytes(40) + encoded
                        masks, raw = m.read_sequence(body, 40)
                        self.assertEqual(masks, [m.BUTTONS[t] for t in v['inputs']])
                        self.assertEqual(raw, encoded.hex())
                        pointer, = struct.unpack('<I', bytes.fromhex(source['expected_pointer_hex']))
                        self.assertEqual(pointer, int(source['sequence_address'], 16))

    def test_independent_prior_heat_dump(self):
        path = m.ROOT/'notes/frida_port_research/commands/heat_bag2_commands.json'
        heat = json.loads(path.read_text(encoding='utf-8'))
        for mode, cfg in m.MODES.items():
            for row in self.doc['characters'][0]['modes'][mode]:
                old = heat['cfg'][str(cfg)]['cmds'][str(row['id'])]['raw']
                self.assertEqual(row['variants'][0]['source']['expected_sequence_hex'],
                                 b''.join(struct.pack('<H', int(t, 16)) for t in old).hex()+'0000')

    def test_frida_matches_bag1_conversion_sources(self):
        folder = m.ROOT/'notes/frida_port_research/commands'
        prop = json.loads((folder/'frida_bag2_mapping_proposal.json').read_text(encoding='utf-8'))['cfg0']
        heat = json.loads((folder/'heat_bag2_commands.json').read_text(encoding='utf-8'))['cfg']
        for mode, cfg in m.MODES.items():
            for row in self.doc['characters'][-1]['modes'][mode]:
                key = str(row['id'])
                original = [int(t, 16) for t in prop[key]['bag2_raw'].split()][:-1][::-1]
                if mode == 'normal':
                    expected = original
                elif mode == 'mix':
                    expected = original[:-1] + [int(heat['1']['cmds'][key]['raw'][0], 16)]
                else:
                    expected = original[:-1] or [int(t, 16) for t in heat['2']['cmds'][key]['raw']][::-1]
                self.assertEqual([m.BUTTONS[t] for t in row['variants'][0]['inputs']], expected)

    def test_reject_bad_sequence_data(self):
        for data, offset in [(bytes(4), 0), (b'\x01\x00\x00\x00', 0), (b'\x00\x10'*20, 0), (b'\x00\x10', -2)]:
            with self.assertRaises(ValueError):
                m.read_sequence(data, offset)
        for seq in [[], ['up']*8, ['bogus']]:
            with self.assertRaises(ValueError):
                m.encode(seq)

    def test_file_hashes(self):
        for source in self.doc['source']['files'].values():
            data = Path(source['path']).read_bytes()
            self.assertEqual(m.digest(data), source['sha256'])
            self.assertEqual(len(data), source['size'])

    def test_protect_original_files(self):
        with self.assertRaisesRegex(ValueError, 'prohibited'):
            m.build(out=m.ROOT/'extracted/USA')


if __name__ == '__main__':
    unittest.main()
