"""Gate checks for the XA track map (NEW CE; full map 2026-11-18, tools/xa_track_map.py, tools/song_charts.py).

1. The built executable carries the map, the stubs, the three hooks, XaName, its template and the rewritten Xa_Init
   loop exactly as xa_track_map.install writes them.
2. Executed in Unicorn with the libcd calls stubbed: Xa_Play asks the drive for the physical file's position and the
   physical channel for every logical track 0..223 and records the LOGICAL track; Xa_SeekFile seeks the physical file;
   Xa_Init's loop searches the 28 file names in order and stores each position.
3. Nothing in the executable or any overlay references the six freed blocks except their new owners.
4. The moved clips keep their audio bit for bit; their old channels are empty; every other channel of every touched
   file is unchanged (or, for the arcade songs' channels, holds exactly the song); each moved track's destination
   channel was silent and its own number is requested by no ending list; a track whose own channel received moved
   audio plays the silent slot; the image grew by nothing; ce_build takes every file xa_extend writes.
"""
import hashlib
import json
import struct
import unittest
from pathlib import Path

import ce_paths
import xa_extend as X
import xa_track_map as M
import xa_regroup

ROOT = Path(__file__).resolve().parents[1]
EXE = ce_paths.CANDIDATE / 'files/SLUS_011.59'
FILE_POS = 0x80038988
PLAYING = 0x8008B7F0            # g_XaTrack (Studio 8008A350 + 0x14A0)
SKIPPED = (0, 16, 29)           # requests the CE route rewrites before the lookup (stage follow / Frida)
CD_CONTROL, CD_CONTROL_B, CD_SEARCH = 0x80043F5C, 0x800441CC, 0x80040FCC


def off(a):
    return 0x800 + a - 0x80010000


def payload(sectors):
    return [hashlib.sha256(s[8:2332]).hexdigest() for s in sectors]


class ExecutableImage(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = EXE.read_bytes()
        cls.map = M.final_table()                 # the linked map: map_bytes() through the XA regroup (2026-11-27)
        cls.code, cls.syms = M.compile_code(cls.map)

    def test_code_and_hooks(self):
        for n, lo, hi, _ in M.REGIONS:
            got = self.exe[off(lo):off(lo) + len(self.code[n])]
            self.assertEqual(got, self.code[n], n)
        self.assertEqual(self.exe[off(M.MAP_AT):off(M.MAP_END)], self.map)
        for site, (_, stub) in M.SITES.items():
            self.assertEqual(struct.unpack_from('<I', self.exe, off(site))[0], M.j(self.syms[stub]))

    def machine(self):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_V0
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        u.mem_write(0x10000, self.exe[0x800:])
        for f in range(28):                                            # CdlLOC table: entry f = (f+1, 16+f, 32+f, 0)
            u.mem_write(FILE_POS - 0x80000000 + 4 * f, bytes((f + 1, 16 + f, 32 + f, 0)))
        calls = []

        def hook(uc, address, size, user):
            a = [uc.reg_read(r) for r in (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2)]
            if address in (CD_CONTROL, CD_CONTROL_B):
                calls.append((address, a[0], a[1], bytes(uc.mem_read(a[1] & 0x1FFFFFFF, 4)) if a[1] else b''))
            elif address == CD_SEARCH:                                    # CdSearchFile(fp, name): found at once
                name = bytes(uc.mem_read(a[1] & 0x1FFFFFFF, 24)).split(b'\0')[0]
                calls.append((address, name))
                n = len([c for c in calls if c[0] == CD_SEARCH])
                uc.mem_write(a[0] & 0x1FFFFFFF, bytes((n, 0x40 + n, 0x80 + n, 0)))
        for fn in (CD_CONTROL, CD_CONTROL_B, CD_SEARCH):                  # succeed at once
            u.mem_write(fn - 0x80000000, struct.pack('<2I', 0x03E00008, 0x24020001))
        # BIOS A0 functions (Song_Pick's rand, entered at 0xA0 with t1 = 0x2F): return 0, so a group's roll keeps its
        # default track (the entry weights of an unset save tail favour it at r = 0)
        u.mem_write(0xA0, struct.pack('<2I', 0x03E00008, 0x24020000))
        for fn in (CD_CONTROL, CD_CONTROL_B, CD_SEARCH):
            u.hook_add(UC_HOOK_CODE, hook, begin=fn, end=fn)
        return u, calls

    def run_at(self, entry, a0=0, a1=0, until=0x801FF000, setup=None):
        from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_SP, UC_MIPS_REG_RA
        u, calls = self.machine()
        u.mem_write(PLAYING - 0x80000000, struct.pack('<h', -1))
        if setup:
            setup(u)
        u.reg_write(UC_MIPS_REG_SP, 0x801FE000)
        u.reg_write(UC_MIPS_REG_RA, 0x801FF000)
        u.reg_write(UC_MIPS_REG_A0, a0)
        u.reg_write(UC_MIPS_REG_A1, a1)
        u.emu_start(entry, until, count=200000)
        return u, calls

    def test_xa_play_uses_the_physical_file_and_channel(self):
        for track in range(224):
            if track in SKIPPED:
                continue
            u, calls = self.run_at(0x80035760, track)
            phys = self.map[track]
            filt = [c for c in calls if c[0] == CD_CONTROL_B and c[1] == 0x0D]
            reads = [c for c in calls if c[0] == CD_CONTROL_B and c[1] == 0x1B]
            self.assertTrue(filt and reads, f'track {track}: no filter/read call')
            # file number by physical file parity (tools/xa_regroup.py, XaMap_Channel), then the channel
            self.assertEqual(filt[-1][3][:2], bytes((xa_regroup.file_number(phys >> 3), phys & 7)), f'track {track} channel')
            self.assertEqual(reads[-1][2], FILE_POS + 4 * (phys >> 3), f'track {track} file position')
            self.assertEqual(struct.unpack('<h', bytes(u.mem_read(PLAYING - 0x80000000, 2)))[0], track)

    def test_xa_seek_file_uses_the_physical_file(self):
        for track in range(224):
            _, calls = self.run_at(0x80035930, track)
            seeks = [c for c in calls if c[0] == CD_CONTROL_B and c[1] == 0x15]
            self.assertTrue(seeks, f'track {track}: no seek')
            self.assertEqual(seeks[-1][2], FILE_POS + 4 * (self.map[track] >> 3), f'track {track}')

    def test_xa_init_searches_the_28_names_in_order(self):
        # Run Xa_Init (8003564C) from after its CdInit wait loop: v0 = 0x80040000 at 80035670, as the lui leaves it.
        from unicorn.mips_const import UC_MIPS_REG_V0, UC_MIPS_REG_SP, UC_MIPS_REG_RA
        u, calls = self.machine()
        u.reg_write(UC_MIPS_REG_SP, 0x801FE000 - 0x38)
        u.reg_write(UC_MIPS_REG_V0, 0x80040000)
        u.reg_write(UC_MIPS_REG_RA, 0x801FF000)
        u.emu_start(M.LOOP, M.LOOP_END, count=200000)
        names = [c[1] for c in calls if c[0] == CD_SEARCH]
        self.assertEqual(names, M.name_bytes())
        for f in range(28):                                            # each search's position stored in order
            self.assertEqual(bytes(u.mem_read(FILE_POS - 0x80000000 + 4 * f, 4)), bytes((f + 1, 0x41 + f, 0x81 + f, 0)))


class RamBlocks(unittest.TestCase):
    """Nothing but the new owners references the six freed blocks (lui pairs and absolute words, every module)."""

    def test_nothing_else_references_the_freed_blocks(self):
        import sys
        sys.path.insert(0, str(ROOT / 'notes/arcade_songs_20261118/research'))
        import ref_scan
        hits = ref_scan.scan(ce_paths.CANDIDATE, list(M.BLOCKS.values()))
        code, syms = M.compile_code()
        import song_charts as C
        import soundtrack_pick as P
        own = set()
        for n, lo, hi, _ in M.REGIONS + C.regions() + tuple(r for r in P.REGIONS if r[0] in ('table', 'libapi', 'old_save')):
            own |= {f'{a:08X}' for a in range(lo, hi, 4)}
        own |= {f'{a:08X}' for a in M.SITES}
        # block B's last two bytes are the VERSUS CPU state (select_variants.h VERSUS_CPU, 2026-11-19): the select's C
        # (versus_cpu.c, select_grid.c) reads and writes them from its own modules
        versus = range(0x8001F7DE, 0x8001F7E0)
        bad = [h for h in hits if not (h[0] == 'exe' and h[1] in own) and h[3] not in versus]
        self.assertEqual(bad, [], 'something else references a freed XA-name block')


class Placement(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = json.loads((X.OUT / 'report.json').read_text())

    def test_destinations_are_eligible_and_unrequested(self):
        reserved = X.requested_tracks()
        for logical, src, src_ch, dest, ch, _ in M.MOVES:
            self.assertNotIn(X.track_of(dest, ch), reserved)
            self.assertEqual(X.audio_counts(X.base_path(dest).read_bytes())[ch], 0, f'{dest} ch {ch}')
            self.assertEqual(self.report['tracks'][str(logical)]['physical_track'], X.track_of(dest, ch))
            self.assertEqual(M.lookup(logical), X.track_of(dest, ch))

    def test_clip_audio_is_unchanged_and_sources_are_cleared(self):
        for logical, src, src_ch, dest, ch, _ in M.MOVES:
            before = payload(M.clip_sectors(src, src_ch))
            after = payload(X.channel_audio((X.OUT / dest).read_bytes(), ch))
            self.assertEqual(before, after, f'track {logical}')
            self.assertGreater(len(before), 0)
            self.assertEqual(X.audio_counts((M.CLEARED / src).read_bytes())[src_ch], 0)

    def test_other_channels_are_unchanged(self):
        """Every channel of every file xa_extend writes that receives nothing keeps its sectors."""
        import importlib
        got = {}
        for module in X.PORT_SONGS:
            for p in importlib.import_module(module).song_placements():
                got.setdefault(p['file'], {})[p['channel']] = p['sectors']
        moved_out = {(m[1], m[2]) for m in M.MOVES}
        for name in self.report['files']:
            base = X.sectors_of(M.source_path(name).read_bytes() if name in M.SOURCES else X.base_path(name).read_bytes())
            new = X.sectors_of((X.OUT / name).read_bytes())
            for i, s in enumerate(base[:-1]):
                ch = i % 8
                if ch in got.get(name, {}) or (name, ch) in moved_out:
                    continue
                self.assertEqual(new[i], s, f'{name} sector {i}')
            for ch, secs in got.get(name, {}).items():
                self.assertEqual(payload(X.channel_audio((X.OUT / name).read_bytes(), ch)), payload(secs), f'{name} ch {ch}')

    def test_no_growth_beyond_the_ports(self):
        """The files the map touches are no longer than the candidate's own copies before the map (the port songs'
        extensions of E19/E21/E22 were there already)."""
        for name, f in self.report['files'].items():
            if name in M.SOURCES and not name.startswith('BUST2E'):
                self.assertEqual(f['sectors'], len(M.source_path(name).read_bytes()) // X.SECTOR, name)
            elif not name.startswith(('BUST2E19', 'BUST2E21', 'BUST2E22')):
                self.assertEqual(f['grown'], 0, name)

    def test_displaced_tracks_stay_silent(self):
        m = M.map_bytes()
        occupied = {p for _, p in M.placements()}
        for logical in range(224):
            if m[logical] == logical and logical in occupied:
                self.fail(f'track {logical} reaches moved audio in its own channel')
        silent_file = X.file_name(M.SILENT >> 3)
        self.assertEqual(X.audio_counts(X.current_file(M.SILENT >> 3))[M.SILENT & 7], 0, silent_file)
        self.assertNotIn(M.SILENT, X.requested_tracks())

    def test_ce_build_takes_every_written_file(self):
        import ce_build
        listed = {Path(dst).name for src, dst in ce_build.EXPERIMENTS['community'][2] if 'port_songs' in dst}
        self.assertEqual(listed, set(self.report['files']))


if __name__ == '__main__':
    unittest.main()
