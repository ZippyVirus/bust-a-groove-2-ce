"""archive_dir.compact: closing the gaps generators leave in BUST2.BIN. NEW CE test (2026-11-12).

    python tools/test_archive_compact.py
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import archive_dir as D

S = 2048


def archive(rows, tail=b''):
    """A DF2_ file whose header room is already reserved. rows: [(sector, body) or None]; sectors are past the room."""
    first = D.HEADER_ROOM // S
    end = max([first] + [sector + (len(body) + S - 1) // S for sector, body in filter(None, rows)])
    data = bytearray(end * S)
    data[:8] = b'DF2_' + struct.pack('<I', len(rows))
    for i, row in enumerate(rows):
        if row:
            sector, body = row
            data[sector * S:sector * S + len(body)] = body
            struct.pack_into('<II', data, 8 + 8 * i, sector * S, len(body))
    return data + tail


def bodies(data):
    return [bytes(data[o:o + s]) for o, s in D.read_header(data)[1]]


class Compact(unittest.TestCase):
    def setUp(self):
        self.first = D.HEADER_ROOM // S

    def test_gaps_close_and_rows_keep_their_bytes_and_order(self):
        f = self.first
        rows = [(f + 9, b'A' * 100), (f + 2, b'B' * 5000), None, (f + 20, b'C' * S)]
        data = archive(rows)
        data[(f + 5) * S:(f + 6) * S] = b'\xEE' * S                  # a stale copy no row covers
        before = bodies(data)
        removed = D.compact(data)
        count, entries = D.read_header(data)
        self.assertEqual(bodies(data), before)
        self.assertEqual(entries[2], (0, 0))
        self.assertEqual([entries[i][0] // S - f for i in (1, 0, 3)], [0, 3, 4])   # old order: row 1, 0, 3
        self.assertEqual(len(data), (f + 5) * S)
        self.assertEqual(removed, 21 - 5)
        self.assertNotIn(b'\xEE' * S, bytes(data))

    def test_sector_tail_past_a_rows_size_is_kept(self):
        """CdRead reads whole sectors, so the bytes after a row's size in its last sector reach RAM too."""
        f = self.first
        data = archive([(f + 4, b'A' * 10)])
        data[(f + 4) * S + 10:(f + 5) * S] = b'\x55' * (S - 10)
        D.compact(data)
        self.assertEqual(bytes(data[f * S:(f + 1) * S]), b'A' * 10 + b'\x55' * (S - 10))

    def test_rows_sharing_an_offset_stay_shared(self):
        f = self.first
        data = archive([(f + 3, b'A' * 3000), (f + 3, b'A' * 3000), (f + 8, b'B' * 10)])
        D.compact(data)
        _, entries = D.read_header(data)
        self.assertEqual(entries[0], entries[1])
        self.assertEqual(entries[2][0], entries[0][0] + 2 * S)

    def test_a_last_row_short_of_its_sector_is_padded(self):
        f = self.first
        data = archive([(f + 2, b'A' * S)])
        del data[(f + 2) * S + 100:]                                  # file ends inside the row's sector
        struct.pack_into('<I', data, 12, 100)
        D.compact(data)
        self.assertEqual(len(data), (f + 1) * S)
        self.assertEqual(bytes(data[f * S:]), b'A' * 100 + bytes(S - 100))

    def test_overlapping_rows_are_refused(self):
        f = self.first
        data = archive([(f, b'A' * 5000), (f + 1, b'B' * 10)])
        with self.assertRaises(ValueError):
            D.compact(data)

    def test_a_compact_file_is_left_as_it_is(self):
        f = self.first
        data = archive([(f, b'A' * 5000), (f + 3, b'B' * 10)])
        want = bytes(data)
        self.assertEqual(D.compact(data), 0)
        self.assertEqual(bytes(data), want)


if __name__ == '__main__':
    unittest.main()
