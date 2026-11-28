# Disc layout for real hardware (2026-11-27)

## Report
A tester's SCPH-30001 PS2 (Tonyhax, disc swap) could not start the opening movie from the
candidate (MD5 4636397c..., built 2026-11-27 00:36) burned to an HP 52x 80-minute CD-R.
Boot and publisher logos worked.

## Evidence
- `tools/disc_audit.py` (new): every sector of the candidate and of the retail USA disc passes
  sync, MSF, mode, subheader and EDC/ECC checks. Bad error-correction data is ruled out.
- Hardware-faithful DuckStation copy (`C:\workspace\ds_hwreal_20261127`, MCP port 2627): no CD
  read/seek speedup, no fast boot (SCPH7001 BIOS), software GPU, recompiler with ICache and memory
  exceptions, fastmem off, 2 MB RAM. The candidate boots and the movie streams at 2x from LBA 310,160
  (screenshot of the movie frame). The emulator does not model seek overshoot.
- Layout: retail puts BUST2_OP.STR at LBA 237,369 (52:47) with DUMMY.BIN (13,500 sectors) plus a
  150-sector gap after it; game data ends at 54:50. The 2026-11-12 compaction dropped DUMMY.BIN for a
  900-sector guard; the movie became the last file, ending at 71:02 (mkpsxiso warns "> 71 minutes").
- Tonyhax International and psx80mp document an 80-minute CD-R bug on SCPH-10000..39004: the drive
  seeks with a table made for ~71-minute density, overshoots on denser CD-Rs, and fails when it lands
  past the burned area; Sony told developers to pad the disc edge. psx80mp's fix appends 6 minutes.
  Conclusion (Likely, not yet confirmed on the tester's console): the movie seek overshoots past the
  12-second guard.

## Change (NEW CE, `tools/disc_layout.py`, called by `tools/build.py`)
- STR directory physically right after BUST2.BIN (movie at LBA 45,223 = 10:05). The game resolves
  the movie and all 28 XA files with CdSearchFile; verified in RAM: XA position table at
  0x800389EC.. holds the new positions, title music streams from BUST2_02.XA at its new LBA.
- BUST2E23.XA and BUST2E24.XA are byte-identical: E24's directory record points at E23's extent
  (RAM table entries 0x800389F0 and 0x800389F4 both 70:06:12). Saves 2,104 sectors.
- Data now ends at 317,416 (70:34), 1,934 sectors under the 71:00 limit (319,350).
- Padding after the last file: 13,500 sectors in BAG2CE_USA.bin (330,916 sectors, 73:34, fits a
  74-minute CD-R); 27,000 in BAG2CE_USA_80MIN.bin (344,416, 76:34). Volume size and EDC/ECC of every
  rewritten sector are regenerated. The build fails if data passes 71:00 or an image exceeds its disc.
- ce_build receipt: `disc_layout`, `BAG2CE_USA_80MIN.bin/.cue`; sync-rom.ps1 copies the 80-minute pair.
- Rules for future work: docs/BUILD_WORKFLOW.md "Disc size limit", AGENTS.md, CLAUDE.md,
  docs/PORTING_BAG1.md section 0.

## Verification (layout test from the 00:36 candidate's files, before the full rebuild)
- Both images: disc_audit 0 errors; all 32 files byte-identical to the candidate (E24 via E23).
- 74-minute image cold boot (hardware-faithful settings): logos, movie from LBA 45,381 at 2x
  (frame checked), Start skips to the title, title music from BUST2_02.XA.
- Pitfall found and fixed: the first ECC encoder fed the old P parity into Q (passes verification,
  fails generation). `_reencode_form1` now reproduces an mkpsxiso sector byte for byte.

## Candidate rebuild (2026-11-27 03:14)
- `ce_build.py build --experiment community`: all gates OK, exit 0; log `candidate_build.log`.
  SLUS_011.59 md5 f9674397..., BUST2.BIN md5 e39daca6... (unchanged from the 00:36 candidate).
- BAG2CE_USA.bin md5 BFB71541... (330,916 sectors) and BAG2CE_USA_80MIN.bin md5 2CDB5722...
  (344,416): byte-identical to the audited/booted layout-test images. The 80-minute image was
  also cold-booted to the movie. Both pairs copied to OneDrive (SHA256 verified).
- Pre-existing breakage found: `tools/options_menus/remapping.c` was rewritten with LF endings at
  00:44 (the record commit); its Studio import receipt hashes the CRLF bytes, so every build since
  failed "Remapping C changed since guarded Studio import". The CRLF bytes (receipt digest
  580fe350...) were restored for this build and are still in the working tree (shows as modified).

- PS2 kernel check: the same DuckStation with `ps2-0160a-20011004.bin` (DuckStation: "PS2, SCPH-30001R
  (v5.0 10/04/01 A)", the SCPH-30001 family's PS1 kernel) cold-boots BAG2CE_USA.bin through the logos
  and streams the movie from LBA 45,223. This checks the kernel only, not the PS2's drive or GPU layer.

## 80-minute primary target (user rule, 2026-11-27, later the same day)
- XA physical order: files normal play reads first (disc_layout.play_files(): every soundtrack song and
  retail tracks 0..31 through the CE track map = BUST2_01..04, E01 + E02 (Fever Time moves), E06
  (announcer), E19, E21, E22), then the ending-only files (E03-E05, E07-E18, E20, E23, E24 shared).
  Normal play ends at sector 270,392 (60:07).
- BAG2CE_USA_80MIN padded to 79:30 (END_80_SECTORS 357,600; pad 40,184, minimum 27,000). Rationale
  (estimate): overshoot up to ~80/71 of the target, so a seek aimed at 71:00 lands near 80:00.
- Rebuild (`candidate_build2.log`, first attempt failed: mkpsxiso could not overwrite the BIN because my
  DuckStation still had the candidate mounted; shut emulation down before building): gates OK; game
  files unchanged; both images disc_audit 0 errors; all 32 files byte-identical to the tester's 00:36
  disc; 80-minute image cold-booted with the SCPH-30001 BIOS: movie, title music from BUST2_02.XA at
  its new LBA, all 28 XA position-table entries (0x80038988) equal the ISO extents.

## Real hardware result (2026-11-27, reported by the user)
- The tester's SCPH-30001 (Tonyhax) with BAG2CE_USA_80MIN burned to an 80-minute CD-R: the game works
  perfectly, opening movie included. **Confirmed** fix for the movie failure (the old layout failed on the
  same console and media type).
- The JAMMER hint scaling and attack glitches the tester saw on the USB/POPStarter version do not occur on
  the disc: they were POPStarter (software PS1 emulation) behaviour, not CE logic. POPStarter is not a
  reference for CE behaviour.

## XA regroup (2026-11-27, user: a second disc is not practical; save space)
- New `tools/xa_regroup.py` (NEW CE), run by build.py before the final link: every reachable channel (161) repacked
  by length, play group first (7 files) then ending-only (13); identical channels stored once; 8 unused names
  share one extent. XA 264,936 -> 228,128 sectors (-36,808). Nothing re-encoded.
- Overrun safety without guard rows: even file indexes are XA file 1, odd ones file 9; the CE `XaMap_Channel`
  stub (decomp/main_executable/c_build/xa_map.c, now 9 words: `andi v0,v1,8; ori v0,v0,1; sb v0,0x10(sp)` after a
  load-delay nop) sets the CdlSetfilter file number by the same parity. Block D is now full (stubs 76 + template
  18 + ChartTracks 18 = 112 bytes). No other CdlSetfilter caller exists (exe: one `li a0,13` site; the overlay
  sites are a sound call and unrelated stores).
- `xa_track_map.final_table()` = map_bytes() composed with the regroup plan (BAG2_build/generated/xa_regroup/
  plan.json, checked against the map's hash); install() links it; disc_layout.play_files() uses it.
- Tests updated for the composed map and parity: test_xa_track_map (filter = (file parity, channel)),
  test_song_loudness (follows its song through plan['R']['27']; same 2,185 sectors, payload hash, metadata).
- Results: build gate 1010 tests OK; data ends 282,712 (62:50), headroom 36,638; play data ends 228,536 (50:49);
  80MIN padded to 79:30 (74,888 sectors of padding). disc_audit 0 errors (both images).
  `xa_audio_hashes compare` vs the tester's 00:36 disc: all 161 audible tracks hash the same.
  Runtime (80MIN, SCPH-30001 BIOS, hardware-faithful): 26 forced Xa_Play probes covering all 20 used files and
  both file numbers: drive reads inside the planned file each time (track 152 is a 2 s clip, already stopped at
  the 3 s check; track 200 was swapped to its JP version 203 by the SOUNDTRACK setting, read from BUST2_04).
- Not verified: listening through whole songs/endings at runtime; real hardware with the regrouped disc.

## BUST2.BIN compression (2026-11-27)
- Format LZB (decomp/main_executable/c_build/lzb.h): in-place backward LZSS; encoder tools/lzb/lzb_host.c via
  tools/lzb.py (MSYS2 gcc, content cache, every row verified in a buffer of the PS1 read's size). Rows are encoded
  zero-padded to 16 bytes (the PS1 decodes to the RAM directory's 16-byte size).
- Disc-only packaging: tools/archive_dir.py package_disc -> BAG2_build/candidate/disc/{BUST2.BIN,SLUS_011.59,
  PACKAGE.json}; build.py points the image at them; files/ stays uncompressed (all tools/tests/Studio unchanged).
  Roster record entries (header stage + window-row blocks) remapped to the compressed rows.
- Loader (archive_dir.c, NEW CE): RAM directory baked into the exe (archive_dir.bake; image grows to 80061000, startup
  clear starts at DIR_END), Archive_OpenToc only finds BUST2.BIN; StartRead notes the read; 8001F69C jumps to an asm
  PollRead that decodes on completion (Lzb_DecodeAsm). .open 404/404, .read 176/180, .poll 8.
- Result: BUST2.BIN 45,036 -> 30,760 sectors (552 rows compressed); data ends 268,437 (59:41), headroom 50,913.
- Bugs found and fixed on the way: 16-byte size rounding (decode shifted); PollRead `lw ra; jr ra` load-delay hazard
  (DuckStation/R3000 returned into PollRead, stack leaked past 2 MB, exception vectors wiped -> boot hang at frame 62).
  compile_code now rejects load-delay hazards (stage_speed.load_delay_hazards); test_archive_lzb's CdReadSync stub
  mimics libcd's writes into the caller frame.
- Verification: gate 1014 tests OK (test_archive_lzb: every row through the real loader under unicorn, no write past
  the span, single decode, record remap, disc directory); disc_audit 0 errors both images; xa_audio_hashes: 161
  tracks identical to the tester's disc; runtime (80MIN, SCPH-30001 BIOS, hardware-faithful): logos, movie, title,
  1P character select, Stage 1 Heat vs Kitty-N loaded and played (score, JAMMER hint, music). Candidate image
  9F407887 / 80MIN 4321734C (byte-identical to the --out test image that was played), on OneDrive.
- Process pitfall: a passing candidate build copies to OneDrive before runtime checks. A broken image reached OneDrive
  once; it was replaced with the verified disc-layout images within minutes and later by the verified build.

## Not verified
- Ending clips from BUST2E23/E24 at runtime (table entries checked, audio not played).
- POPStarter (USB .VCD) is a separate path: no physical seeks, so it does not test this fix.

## Remaining binary dependencies
None added: the change is disc layout only; game files are byte-identical.

## Budget
Headroom 1,934 sectors. The planned full scope (~357,000 sectors) does not fit the 71:00 limit;
levers and the decision are listed in docs/BUILD_WORKFLOW.md "Disc size limit".
