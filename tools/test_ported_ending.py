"""Gate checks for ported characters' endings (ids >= 18 take the secret character ending, 2026-11-06).
Moved here from the removed test_ending_themes.py (2026-11-13)."""
import struct
import unittest
from pathlib import Path

import ce_paths

ROOT = Path(__file__).resolve().parents[1]
CANDIDATE = ce_paths.CANDIDATE


class PortedEnding(unittest.TestCase):
    """Ported characters (ids >= 18, incl. roster slots) take the secret ending with their own model (2026-11-06,
    notes/ending_themes_20261106/ported_secret_ending.py). Runs the built executable's helpers."""
    @classmethod
    def setUpClass(cls):
        exe = CANDIDATE / 'files/SLUS_011.59'
        if not exe.exists():
            raise unittest.SkipTest('no candidate')
        d = exe.read_bytes()
        cls.load = struct.unpack_from('<I', d, 0x18)[0]
        cls.image = d[0x800:]

    def run_at(self, entry, regs, mem=()):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        from unicorn import mips_const as M
        mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
        mu.mem_map(0, 0x200000)
        mu.mem_write(self.load & 0x1FFFFF, self.image)
        for a, b in mem:
            mu.mem_write(a & 0x1FFFFF, b)
        ret = 0x801FF000
        for name, v in regs.items():
            mu.reg_write(getattr(M, 'UC_MIPS_REG_' + name.upper()), v)
        mu.reg_write(M.UC_MIPS_REG_RA, ret)
        mu.emu_start(entry, ret, count=40)
        return {n: mu.reg_read(getattr(M, 'UC_MIPS_REG_' + n.upper())) for n in ('v0', 'v1', 'a0', 't0', 't1')}

    def cases(self):
        for cid in list(range(0, 18)) + [21, 22, 23, 24, 25, 26]:
            for costume in (0, 1, 2, 3, 4, 5):
                if costume >= 2 and cid:
                    continue
                yield cid, costume, (12 if costume >= 2 or cid >= 18 else cid)

    def test_effects_and_bank_index(self):
        actor = 0x801F0000
        for cid, costume, want in self.cases():
            r = self.run_at(0x800240D4, dict(v0=actor), [(actor + 4, bytes((cid,))), (actor + 6, bytes((costume,)))])
            self.assertEqual(r['v0'], want, (cid, costume))

    def test_script_index(self):
        from relayout import linked
        for cid, costume, want in list(self.cases()) + [(32, 0, 12)]:
            packed = (25 if cid == 32 else cid) | costume << 5
            r = self.run_at(0x800481FC, dict(s0=cid, t1=0x800A0000, v1=0x801D0000), [(linked(0x8008A318), bytes((packed & 0xFF,)))])
            self.assertEqual(r['t0'], want * 4, (cid, costume))
            self.assertEqual((r['t1'], r['v1']), (0x800A0000, 0x801D0000))   # caller's registers kept

    def test_host_row_and_model_path(self):
        from relayout import linked
        site = struct.unpack_from('<2I', self.image, 0x80034078 - self.load)
        self.assertEqual(site[0], 0x0C000000 | (0x800240FC >> 2) & 0x3FFFFFF)
        self.assertEqual(struct.unpack_from('<I', self.image, 0x80034248 - self.load)[0],
                         0x0C000000 | (0x80024114 >> 2) & 0x3FFFFFF)
        host = struct.unpack_from('<36H', self.image, 0x80056808 - self.load)
        for cid in list(range(18)) + [21, 22, 23, 24, 25, 26]:
            for costume in (0, 1):
                r = self.run_at(0x800240FC, dict(v1=cid, a0=cid | costume << 5))
                row = host[r['v1'] // 2 + 18 * costume]
                self.assertEqual(row, host[(cid if cid < 18 else 12) + 18 * costume])
                self.assertEqual(r['a0'], cid | costume << 5)
                for gt in (1, 5):
                    m = self.run_at(0x80024114, dict(a2=cid | costume << 5), [(linked(0x8005E6A4), struct.pack('<h', gt))])
                    self.assertEqual(m['a0'], gt if cid < 18 else 0, (cid, costume, gt))
        self.assertEqual(host[12], 320)

    def test_handler_table_sites_use_the_ending_index(self):
        """Stage Play 80092888 / 80092A54 index the per-character handler table 80099900 through
        CE_EndingActorIndex (ids >= 18 jumped to garbage before)."""
        from bag2font import children
        b = CANDIDATE / 'files/BUST2.BIN'
        ovl = children(b.read_bytes())[3][12:]
        word = lambda a: struct.unpack_from('<I', ovl, a - 0x8008F6C0)[0]
        call = 0x0C000000 | (0x800240D4 >> 2) & 0x3FFFFFF
        self.assertEqual(word(0x8009288C), call)
        self.assertEqual(word(0x80092A5C), call)
        table = struct.unpack_from('<18I', ovl, 0x80099900 - 0x8008F6C0)
        self.assertEqual(set(table[12:18]), {table[12]})          # hidden characters share one handler

    def test_ported_winner_height(self):
        """Stage Play 800932A8..800932D0 (tools/ending_height.py, beta report 2026-11-27): the ending actor-script
        step adds g_EndingHeight[id] (18 entries, 8009A17C) to a slot-0/2 record's Y only for ids < 18; ported ids
        (Frida 19 .. roster slots 25/26) used to read the pointer table after it (Y -32739 for B-Dog: black)."""
        import ending_height as EH
        from bag2font import children
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        from unicorn import mips_const as M
        ovl = children((CANDIDATE / 'files/BUST2.BIN').read_bytes())[3][12:]
        base = 0x8008F6C0
        at = EH.SITE - base
        self.assertEqual(ovl[at:at + 4 * len(EH.NEW)], EH.words(EH.NEW))
        table = struct.unpack_from('<18h', ovl, EH.HEIGHT_TABLE - base)
        self.assertEqual(table[:12], (0,) * 12)
        rec = 0x80100000
        for cid in list(range(18)) + [19, 20, 21, 22, 23, 24, 25, 26]:
            for slot in range(4):
                mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
                mu.mem_map(0, 0x200000)
                mu.mem_write(base & 0x1FFFFF, ovl)
                mu.mem_write(rec & 0x1FFFFF, struct.pack('<5h', 0, 0, 0, 0, 7))
                for r, v in (('v1', cid), ('s0', slot), ('a3', rec), ('t4', EH.HEIGHT_TABLE)):
                    mu.reg_write(getattr(M, 'UC_MIPS_REG_' + r.upper()), v)
                mu.emu_start(EH.SITE, 0x800932D4, count=20)
                y = struct.unpack('<h', bytes(mu.mem_read((rec + 8) & 0x1FFFFF, 2)))[0]
                want = 7 + (table[cid] if cid < 18 and slot in (0, 2) else 0)
                self.assertEqual(y, want, (cid, slot))


if __name__ == '__main__':
    unittest.main()
