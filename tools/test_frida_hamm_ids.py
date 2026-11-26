"""Frida id 19, Hamm id 20 (NEW CE test, 2026-11-18; tools/frida_hamm_ids.py, registry native_ids).

Checks the built candidate: their rows in the relinked character tables, the prop class, the added-stage identity,
the select registry, and the rewritten Main routines run as MIPS in unicorn (select commit fragments, CPU costume)."""
import json
import struct
import sys
import unittest
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / 'BAG2_build/generated/controller_remapping/test_deps'))
import frida_hamm_ids as F
import native_tables as N
import port_registry as P
import relayout as R
import roster

FRIDA, HAMM = 19, 20
RET = 0x80010000
CHAR = R.linked(0x8005FB90)          # g_PlayerCharacter[2] (words)
COSTUME = R.linked(0x8005FB58)       # g_PlayerCostume[2]


def at(address):
    return 0x800 + address - 0x80010000


class FridaHammIds(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import ce_paths
        cls.exe = (ce_paths.CANDIDATE / 'files/SLUS_011.59').read_bytes()
        N.layout()
        cls.tables = {t.name: t for t in N.TABLES}

    def value(self, name, *coords):
        t = self.tables[name]
        off = sum(c * s for c, s in zip(coords, t.strides(t.new_dims)))
        if t.module != 'Main Executable' and t.home is None:
            self.skipTest(f'{name} lives in {t.module}')
        raw = self.exe[at(t.new) + off:at(t.new) + off + t.elem]
        return raw if t.elem not in (1, 2, 4) or name == 'NameLabelRecords' else \
            struct.unpack('<' + {1: 'B', 2: 'H', 4: 'I'}[t.elem], raw)[0]

    def test_registry(self):
        ports = {p['name']: p for p in P.GATED_PORTS}
        self.assertEqual((ports['Frida']['char_id'], ports['Hamm']['char_id']), (FRIDA, HAMM))
        self.assertNotIn('costumes', ports['Frida'])
        self.assertNotIn('costumes', ports['Hamm'])
        self.assertEqual((P.by_id(FRIDA)['name'], P.by_id(HAMM)['name']), ('Frida', 'Hamm'))
        hamm_stage = next(s for s in P.ADDED_STAGES if s['port'] == 'Hamm')
        self.assertEqual(hamm_stage['identity'], HAMM)        # packed P2 & 0xDF (was 0x80, Heat costume 4)
        doc = json.loads((HERE / 'select_variants.json').read_text(encoding='utf-8'))
        for fam in doc['families']:
            for v in fam['variants']:
                for req in v.get('requires', []):
                    self.assertNotRegex(req, r'^port:(Frida|Hamm)/costume=', fam['name'])

    def test_rows_in_the_tables(self):
        for p in (P.by_id(FRIDA), P.by_id(HAMM)):
            i, r = p['id'], p['rows']
            for c in range(2):
                for s in range(2):
                    want = r[('alt_' if c else '') + f'tex{s + 1}']
                    self.assertEqual(self.value('CharOverlayRows', c, s, i), want, (p['name'], c, s))
                    self.assertEqual(self.value('CharModelRows', c, s, i), r['alt_model' if c else 'model'])
            self.assertEqual(self.value('CharAnimBlock', i, 0), r['fever'])
            self.assertEqual([self.value('LoadPortraits', s, i) for s in range(2)], p['portraits'])
            self.assertEqual(self.value('VsNames', i), p['vs_name']['address'])
            text = p['vs_name']['text'].encode() + b'\0'
            self.assertEqual(self.exe[at(p['vs_name']['address']):at(p['vs_name']['address']) + len(text)], text)
            self.assertEqual([self.value('HitReactionClip', i, k) for k in range(2)], [202, 1])
            # their own BAG1 winner calls (2026-11-24; Heat's 0x1007 was in neither bank): tools/test_port_voices.py
            self.assertEqual(self.value('WinnerVoiceId', i), p['winner_voice'])
            self.assertEqual(self.value('WinnerVoiceId', i), {FRIDA: 0x2E07, HAMM: 0x2F07}[i])

    def test_frida_and_hamm_rows_are_the_old_heat_costume_rows(self):
        """Frida's rows are what Heat's costume 2/3 rows held; Hamm's what the Studio hooks returned (80047DDC: alt
        rows 134/136/138, rows 46/47/48; the hooks' room holds tools/vs_first_groove.py code since 2026-11-18, whose
        guard checked these values in the pre-link words)."""
        self.assertEqual([self.value('CharOverlayRows', c, s, 0) for c in (2, 3) for s in range(2)], [34, 36, 44, 45])
        self.assertEqual([self.value('CharModelRows', c, s, 0) for c in (2, 3) for s in range(2)], [37] * 4)
        hamm = P.by_id(HAMM)['rows']
        self.assertEqual([hamm[k] for k in ('alt_tex1', 'alt_tex2', 'alt_model')], [134, 136, 138])
        self.assertEqual([hamm[k] for k in ('tex1', 'tex2', 'model')], [46, 47, 48])

    def test_prop_class(self):
        prop = N.reserved('PropClass')
        table = self.exe[at(prop):at(prop) + 8]
        self.assertEqual(table[HAMM - roster.PROP_FIRST] ^ HAMM, 4)      # the burger: id 4's class, as before
        self.assertEqual(table[FRIDA - roster.PROP_FIRST] ^ FRIDA, 0)

    def test_dance_view_takes_host_stage_0(self):
        """Mode 1 (Dance View) sends ids 12..20 through 80052E14[id - 12]; Frida's and Hamm's indices 7 and 8
        must be the zero bytes after the table (host stage 0, then their stage hooks), never a stage id."""
        o = at(0x80052E14)
        self.assertEqual(self.exe[o:o + 9], bytes((5, 2, 10, 7, 4, 8, 0, 0, 0)))
        old, new = N.RANGE_FIXES[('Mode 1', 0x80091CF0)]
        self.assertEqual(new[1], N._i(N.SLTIU, N.V0, N.V0, 9))

    def test_edits_applied(self):
        for address, (_, new) in F.EDITS.items():
            want = list(new)
            k = (roster.RETRY_HOOK - address) // 4
            if 0 <= k < len(new):           # 2026-11-19: roster.retry_cpu_hook turns the helper's jr ra into j RETRY_CPU
                self.assertEqual(want[k], roster.JR_RA)
                want[k] = 0x08000000 | (roster.RETRY_CPU[0] >> 2) & 0x3FFFFFF
            self.assertEqual(struct.unpack_from(f'<{len(new)}I', self.exe, at(address)), tuple(want), f'{address:08X}')

    def run_mips(self, start, stop, ids, costumes, regs=None):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        import unicorn.mips_const as r
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        u.mem_write(0x10000, bytes(self.exe[0x800:]))
        u.mem_write(CHAR & 0x1FFFFFFF, struct.pack('<2i', *ids))
        u.mem_write(COSTUME & 0x1FFFFFFF, bytes(costumes))
        u.reg_write(r.UC_MIPS_REG_RA, RET)
        u.reg_write(r.UC_MIPS_REG_SP, 0x801FF000)
        for k, v in (regs or {}).items():
            u.reg_write(getattr(r, 'UC_MIPS_REG_' + k), v)
        u.emu_start(start, stop, count=200)
        self.assertEqual(u.reg_read(r.UC_MIPS_REG_PC), stop)
        return list(struct.unpack('<2i', u.mem_read(CHAR & 0x1FFFFFFF, 8))), list(u.mem_read(COSTUME & 0x1FFFFFFF, 2))

    def test_vs_commit_fragments(self):
        """Hamm's fragment (8003FA1C, until its j 800A2124) and Frida's (8002DA6C, until j 80090B34)."""
        for ids, costumes in (([19, 19], [0, 1]), ([19, 3], [1, 0]), ([2, 19], [1, 1]), ([0, 5], [1, 0])):
            got = self.run_mips(0x8003FA1C, 0x800A2124, ids, costumes)
            self.assertEqual(got, ([20 if v == 19 else v for v in ids], costumes), (ids, costumes))
        for ids, costumes in (([18, 18], [0, 1]), ([18, 20], [1, 0]), ([0, 18], [1, 1])):
            got = self.run_mips(0x8002DA6C, 0x80090B34, ids, costumes)
            self.assertEqual(got, ([19 if v == 18 else v for v in ids], costumes), (ids, costumes))

    def test_cpu_costume_is_retail(self):
        """CE_FridaCpuCostumeJump: g_PlayerCostume[other] = 0 and nothing else, routes 19/20 kept as ids."""
        for other in (0, 1):
            for route in (19, 20, 3):
                ids = [0, 0]; ids[other] = route
                got = self.run_mips(0x800187E8, RET, ids, [1, 1], dict(A2=other, V0=COSTUME, T2=CHAR))
                want_c = [1, 1]; want_c[other] = 0
                self.assertEqual(got, (ids, want_c))

    def test_cpu_retry_keeps_the_roster_slot(self):
        """NEW 2026-11-19 (roster.retry_cpu_hook): on a Retry Match_Prepare re-picks the CPU from the route (a roster
        character's raw id) and skips the scene load; the helper puts the bound slot id and its loaded costume back.
        Not a retry, a native id, or a character other than the bound one: the retail result (costume 0, id kept)."""
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        import unicorn.mips_const as r
        retry, packed = R.linked(0x8005FC92, self.exe), R.linked(0x8008A318, self.exe)
        bound = N.reserved('RosterState') + 2
        self.assertEqual(struct.unpack_from('<I', self.exe, at(roster.RETRY_HOOK))[0],
                         0x08000000 | (roster.RETRY_CPU[0] >> 2) & 0x3FFFFFF)

        def run(other, route, retrying, bound_id, packed_byte, mine=0):
            u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
            u.mem_map(0, 0x200000)
            u.mem_write(0x10000, bytes(self.exe[0x800:]))
            ids = [mine, mine]; ids[other] = route
            u.mem_write(CHAR & 0x1FFFFFFF, struct.pack('<2i', *ids))
            u.mem_write(COSTUME & 0x1FFFFFFF, bytes([1, 1]))
            u.mem_write(retry & 0x1FFFFFFF, bytes([retrying]))
            u.mem_write((bound + other) & 0x1FFFFFFF, bytes([bound_id]))
            u.mem_write((packed + other) & 0x1FFFFFFF, bytes([packed_byte]))
            for k, v in dict(RA=RET, SP=0x801FF000, A2=other, V0=COSTUME, T2=CHAR).items():
                u.reg_write(getattr(r, 'UC_MIPS_REG_' + k), v)
            u.emu_start(0x800187E8, RET, count=200)
            self.assertEqual(u.reg_read(r.UC_MIPS_REG_PC), RET)
            return list(struct.unpack('<2i', u.mem_read(CHAR & 0x1FFFFFFF, 8))), list(u.mem_read(COSTUME & 0x1FFFFFFF, 2))

        for other in (0, 1):
            slot = roster.SLOT_FIRST + other
            pair = lambda me, cpu: [me, cpu] if other else [cpu, me]
            # Retry against Robo-Z (1G) (38) bound in the CPU's slot, loaded with costume 1 (mirror flip) or 0
            for costume in (0, 1):
                self.assertEqual(run(other, 38, 1, 38, slot | costume << 5, mine=7),
                                 (pair(7, slot), pair(1, costume)), (other, costume))
            # first attempt (no retry): the route id stays for Roster_Bind, costume 0
            self.assertEqual(run(other, 38, 0, 38, slot, mine=7), (pair(7, 38), pair(1, 0)))
            # a native CPU on a retry, a stale binding, another character bound, the slot not loaded
            self.assertEqual(run(other, 3, 1, 0, 3, mine=7), (pair(7, 3), pair(1, 0)))
            self.assertEqual(run(other, 3, 1, 3, 3, mine=7), (pair(7, 3), pair(1, 0)))
            self.assertEqual(run(other, 38, 1, 36, slot, mine=7), (pair(7, 38), pair(1, 0)))
            self.assertEqual(run(other, 38, 1, 38, 2, mine=7), (pair(7, 38), pair(1, 0)))


if __name__ == '__main__':
    unittest.main()
