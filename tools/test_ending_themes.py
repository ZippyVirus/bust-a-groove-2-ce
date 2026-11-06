"""Gate checks for the ending backstory themes (tools/ending_themes.py, 2026-11-06)."""
import json
import struct
import unittest
from pathlib import Path

import ending_themes as T

import ce_paths

ROOT = Path(__file__).resolve().parents[1]
CANDIDATE = ce_paths.CANDIDATE


def run_swap(words, track, bits, byte_addr):
    """Execute SWAP in unicorn exactly as the call site does: s0 = track, ra = return address."""
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
    from unicorn.mips_const import UC_MIPS_REG_16, UC_MIPS_REG_31, UC_MIPS_REG_PC
    mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
    mu.mem_map(0, 0x200000)                 # kseg0 0x80000000.. is physical 0..
    mu.mem_write(T.SWAP & 0x1FFFFF, struct.pack('<16I', *words))
    mu.mem_write(byte_addr & 0x1FFFFF, bytes((bits,)))
    ret = 0x80100000
    mu.mem_write(ret & 0x1FFFFF, struct.pack('<I', 0))
    mu.reg_write(UC_MIPS_REG_16, track)
    mu.reg_write(UC_MIPS_REG_31, ret)
    mu.emu_start(T.SWAP, ret, count=40)
    assert mu.reg_read(UC_MIPS_REG_PC) == ret
    return mu.reg_read(UC_MIPS_REG_16)


class SwapCode(unittest.TestCase):
    def test_swap_matches_model_and_intent(self):
        words, call = T.swap_code()
        self.assertEqual(len(words), 16)
        self.assertEqual(call, 0x0C000000 | (T.SWAP >> 2) & 0x3FFFFFF)
        for bits in (0, 1, 2, 4, 8, 15, 0x30, 0x3F, 0xF0):
            for track in range(224):
                got = run_swap(words, track, bits, T.SOUNDTRACK_BYTE)
                self.assertEqual(got, T.swap_reference(track, bits), (track, bits))
                ch, want = track & 7, track
                if track >= 32 and ch in T.SOUNDTRACK_BIT and bits & T.SOUNDTRACK_BIT[ch]:
                    want = track + T.JP_OFFSET[ch]
                self.assertEqual(got, want, (track, bits))

    def test_rivals_bits_never_swap(self):
        words, _ = T.swap_code()
        for track in range(224):
            self.assertEqual(run_swap(words, track, 0x30, T.SOUNDTRACK_BYTE), track)


class Plan(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.lists = T.music_lists()

    def test_backstory_sections(self):
        for c in T.CHARS:
            back, ret = T.sections(self.lists[c])
            self.assertTrue(all(tr >> 3 >= 10 for _, tr in back))
            self.assertEqual(ret[1] >> 3, 6 if c < 8 else 7)
            self.assertLess(back[-1][0], ret[0])

    def test_every_swapped_request_has_a_stream(self):
        """With any soundtrack bits, every track an ending requests must exist after the swap: either an
        original channel or one this tool writes (report.json of the last generation)."""
        rep = T.OUT / 'report.json'
        if not rep.exists():
            self.skipTest('ending themes not generated yet')
        written = {int(k) for k in json.loads(rep.read_text())['tracks']}
        for c, lst in self.lists.items():
            for bits in range(16):
                for _, tr in lst:
                    new = T.swap_reference(tr, bits)
                    if new != tr:
                        self.assertIn(new, written, (c, tr, bits))

    def test_jp_targets_were_silent(self):
        """JP copies only land in channels without retail audio."""
        rep = T.OUT / 'report.json'
        if not rep.exists():
            self.skipTest('ending themes not generated yet')
        for tr in (int(k) for k in json.loads(rep.read_text())['tracks']):
            f = T.XaFile(tr >> 3)
            orig = any(f.data[i * T.SECTOR + 2] & 4 and f.data[i * T.SECTOR + 1] == (tr & 7)
                       for i in range(tr & 7, f.count, 8))
            mixed_own = any(tr == t for c in T.CHARS for _, t in self.lists[c])
            self.assertTrue(mixed_own or not orig, tr)

    def test_studio_plan_is_exported(self):
        plan = json.loads(T.PLAN.read_text())
        self.assertEqual(T.check_studio(plan), [])
        words, call = T.swap_code()
        swap = [e for e in plan if e['address'] == f'{T.SWAP:08X}']
        self.assertEqual(bytes.fromhex(swap[0]['new']), struct.pack('<16I', *words))


class Candidate(unittest.TestCase):
    def test_built_image_holds_swap_and_relinked_byte(self):
        b = CANDIDATE / 'files/BUST2.BIN'
        if not b.exists():
            self.skipTest('no candidate')
        from bag2font import children
        from relayout import linked
        ovl = children(b.read_bytes())[3][12:]
        o = lambda a: a - 0x8008F6C0
        words = struct.unpack_from('<16I', ovl, o(T.SWAP))
        self.assertEqual(struct.unpack_from('<I', ovl, o(T.CALL_SITE))[0], T.swap_code()[1])
        addr = linked(T.SOUNDTRACK_BYTE)
        for track in (82, 84, 50, 90, 31, 0):
            self.assertEqual(run_swap(list(words), track, 0x0F, addr), T.swap_reference(track, 0x0F))


if __name__ == '__main__':
    unittest.main()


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
