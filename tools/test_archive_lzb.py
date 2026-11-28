"""The compressed-row loader as the PS1 runs it (NEW CE, 2026-11-27): archive_dir.c's Archive_StartRead and
Archive_PollRead (with the MIPS I decoder Lzb_DecodeAsm) under unicorn, on every row of a compressed copy of the build's
BUST2.BIN. Each read must leave exactly the row's original bytes in the buffer, write nothing past the row's sector span,
and decode only once. libcd is stubbed: CdRead copies the file's sectors at the position CdlSetloc received.

    python -m unittest test_archive_lzb
"""
import struct
import unittest
from pathlib import Path

import archive_dir as D
import ce_paths

CD_POS_TO_INT, CD_INT_TO_POS = D.LIBRARY['CdPosToInt'], D.LIBRARY['CdIntToPos']
CD_CONTROL, CD_READ, CD_READ_SYNC = D.LIBRARY['CdControl'], D.LIBRARY['CdRead'], D.LIBRARY['CdReadSync']
BUST2_LOC = 0x8005E7D8 + 0x14A0
DEST = 0x80100000
RETURN = 0x801FF000
SENTINEL = 0xA5


def phys(a):
    return a & 0x1FFFFFFF


class CompressedRows(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        # The disc copy (tools/build.py: BAG2_build/candidate/disc/) against the uncompressed files/ pair.
        disc = ce_paths.CANDIDATE / 'disc' / 'BUST2.BIN'
        if not disc.exists():
            raise unittest.SkipTest('no disc copy built')
        cls.original = (ce_paths.CANDIDATE / 'files' / 'BUST2.BIN').read_bytes()
        cls.packed = disc.read_bytes()
        cls.disc_exe = (ce_paths.CANDIDATE / 'disc' / 'SLUS_011.59').read_bytes()
        cls.count, cls.rows = D.read_header(cls.packed)
        cls.code = D.compile_code()

    def machine(self):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_V0, UC_MIPS_REG_RA, \
            UC_MIPS_REG_PC
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        for sect, at in (('.open', D.OPEN), ('.read', D.READ), ('.poll', D.POLL)):
            u.mem_write(phys(at), self.code[sect])
        table = bytearray(D.DIR_END - D.DIR_START)
        for i, (offset, size) in enumerate(self.rows[:D.RAM_ROWS]):
            if size:
                table[4 * i:4 * i + 4] = D.ram_entry(offset, size)
        u.mem_write(phys(D.DIR_START), bytes(table))
        u.mem_write(phys(BUST2_LOC), struct.pack('<I', 0))         # the file starts at "sector 0"
        state = dict(loc=None, reads=0)
        for fn in (CD_POS_TO_INT, CD_INT_TO_POS, CD_CONTROL, CD_READ, CD_READ_SYNC):
            u.mem_write(phys(fn), struct.pack('<2I', 0x03E00008, 0))   # jr ra; nop (hooks set v0)

        def hook(uc, address, size, user):
            a = [uc.reg_read(r) for r in (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2)]
            if address == CD_POS_TO_INT:                                # our "position" is a plain sector number
                uc.reg_write(UC_MIPS_REG_V0, struct.unpack('<I', uc.mem_read(phys(a[0]), 4))[0])
            elif address == CD_INT_TO_POS:
                uc.mem_write(phys(a[1]), struct.pack('<I', a[0]))
                uc.reg_write(UC_MIPS_REG_V0, a[1])
            elif address == CD_CONTROL:
                if a[0] == 2:
                    state['loc'] = struct.unpack('<I', uc.mem_read(phys(a[1]), 4))[0] & 0xFFFFFF
                uc.reg_write(UC_MIPS_REG_V0, 1)
            elif address == CD_READ:
                start = state['loc'] * 2048
                chunk = bytes(self.packed[start:start + a[0] * 2048])
                chunk += bytes(a[0] * 2048 - len(chunk))
                uc.mem_write(phys(a[1]), chunk)
                state['reads'] += 1
                uc.reg_write(UC_MIPS_REG_V0, 1)
            elif address == CD_READ_SYNC:
                # As the real libcd was seen to (2026-11-27): it uses the caller's o32 home area (sp+0..15) and stores
                # its return address at the caller's sp+16, then writes the 8-byte result. A caller must keep its own
                # saved ra above that (Archive_PollRead uses retail's 32-byte frame, ra at 24).
                from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_RA
                sp = uc.reg_read(UC_MIPS_REG_SP)
                uc.mem_write(phys(sp), bytes([0xEE]) * 16 + struct.pack('<I', uc.reg_read(UC_MIPS_REG_RA)))
                uc.mem_write(phys(a[1]), bytes([0x22]) * 8)
                uc.reg_write(UC_MIPS_REG_V0, 0)
        for fn in (CD_POS_TO_INT, CD_INT_TO_POS, CD_CONTROL, CD_READ, CD_READ_SYNC):
            u.hook_add(UC_HOOK_CODE, hook, begin=fn, end=fn)
        return u, state

    def call(self, u, entry, a0=0, a1=0):
        from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_V0
        u.reg_write(UC_MIPS_REG_SP, 0x801FE000)
        u.reg_write(UC_MIPS_REG_RA, RETURN)
        u.reg_write(UC_MIPS_REG_A0, a0)
        u.reg_write(UC_MIPS_REG_A1, a1)
        u.emu_start(entry, RETURN, count=200_000_000)
        v = u.reg_read(UC_MIPS_REG_V0)
        return v - (1 << 32) if v >= 1 << 31 else v

    def expected(self, row):
        offset, size = struct.unpack_from('<II', self.original, 8 + 8 * row)
        return self.original[offset:offset + size]

    def test_disc_executable_holds_the_disc_directory(self):
        at = 0x800 + D.DIR_START - 0x80010000
        for i, (offset, size) in enumerate(self.rows[:D.RAM_ROWS]):
            want = D.ram_entry(offset, size) if size else bytes(4)
            self.assertEqual(self.disc_exe[at + 4 * i:at + 4 * i + 4], want, f'row {i}')
        files_exe = (ce_paths.CANDIDATE / 'files' / 'SLUS_011.59').read_bytes()
        self.assertEqual(self.disc_exe[:at], files_exe[:at])                   # nothing else differs
        self.assertEqual(self.disc_exe[at + D.DIR_END - D.DIR_START:], files_exe[at + D.DIR_END - D.DIR_START:])

    def test_record_entries_point_at_the_same_rows(self):
        import roster
        _, old_rows = D.read_header(self.original)
        by_entry = {D.ram_entry(o, s): r for r, (o, s) in enumerate(old_rows) if s}
        checked = 0
        for r in range(roster.RECORD_FIRST_ROW, min(roster.RECORD_FIRST_ROW + roster.RECORD_ROWS, self.count)):
            if not self.rows[r][1]:
                continue
            o, s = self.rows[r]
            fo, fs = old_rows[r]
            new_head, new_blocks = roster.parse_record(self.packed[o:o + s])
            old_head, old_blocks = roster.parse_record(self.original[fo:fo + fs])
            pairs = []
            if old_head['has_stage'] and old_head['stage'] != bytes(4):
                pairs.append((old_head['stage'], new_head['stage']))
            for side in (0, 1):
                for (od, ob), (nd, nb) in zip(old_blocks[side], new_blocks[side]):
                    self.assertEqual(od, nd)
                    if D.DIR_START <= od < D.DIR_END:
                        pairs += [(ob[k:k + 4], nb[k:k + 4]) for k in range(0, len(ob), 4)]
                    else:
                        self.assertEqual(ob, nb, f'record row {r}: a non-directory block changed')
            for old, new in pairs:
                row = by_entry[old]
                self.assertEqual(new, D.ram_entry(*self.rows[row]), f'record row {r}: entry of row {row}')
                checked += 1
        self.assertGreater(checked, 20)

    def test_every_row_reads_back_exactly(self):
        import roster
        records = range(roster.RECORD_FIRST_ROW, roster.RECORD_FIRST_ROW + roster.RECORD_ROWS)
        u, state = self.machine()
        compressed = 0
        for row, (offset, size) in enumerate(self.rows[:D.RAM_ROWS]):
            if not size:
                continue
            plain = size & ~D.COMPRESSED
            span = (plain + 2047) & ~2047
            u.mem_write(phys(DEST), bytes([SENTINEL]) * (span + 4096))
            got_size = self.call(u, D.READ, row, DEST)
            self.assertEqual(got_size, (plain + 15) & ~15, f'row {row}: returned size')
            self.assertEqual(self.call(u, D.POLL), 0, f'row {row}: poll')
            data = bytes(u.mem_read(phys(DEST), span + 4096))
            if not records.start <= row < records.stop:              # record rows: remapped entries (test below)
                self.assertEqual(data[:plain], self.expected(row), f'row {row}: bytes after the read')
            self.assertEqual(data[span:], bytes([SENTINEL]) * 4096, f'row {row}: written past the sector span')
            if size & D.COMPRESSED:
                compressed += 1
                before = data
                self.assertEqual(self.call(u, D.POLL), 0)          # a second poll must not decode again
                self.assertEqual(bytes(u.mem_read(phys(DEST), span + 4096)), before, f'row {row}: decoded twice')
        self.assertGreater(compressed, 100)


if __name__ == '__main__':
    unittest.main()
