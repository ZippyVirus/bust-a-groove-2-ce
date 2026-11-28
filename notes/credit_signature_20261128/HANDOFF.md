# Developer credit ("code sign as ZippyVirus"), 2026-11-28

User request: "Can you code sign this project as ZippyVirus? Like, can you make sure that whoever has this rom
can dig into it and know that this project was developed by ZippyVirus?"

Branch `claude/credit-signature-20261128` (worktree `C:/workspace/credit-signature-20261128`), based on the
candidate line `ef40d393`. NEW CE work only: no retail logic is touched, so there is nothing to decompile.

## What a PS1 disc can and cannot do

A PS1 disc has no cryptographic code signing. The console checks the license sectors (the "Licensed by Sony"
data) and reads SYSTEM.CNF; nothing verifies who built the executable. So this is attribution, placed where
anyone inspecting the image looks, and checked by the build so it cannot silently drop out.

## Where the credit is

`tools/ce_credits.py` (one module, called from `tools/build.py`):

1. ISO 9660 primary volume descriptor (sector 16), through the mkpsxiso XML identifiers:
   publisher `ZIPPYVIRUS`, data preparer `BAG2CE DEVELOPED BY ZIPPYVIRUS`, volume set
   `BUST A GROOVE 2 COMMUNITY EDITION BY ZIPPYVIRUS`, copyright file `CREDITS.TXT;1`.
   System and application identifiers stay retail's `PLAYSTATION`; volume identifier stays blank (retail).
2. `CREDITS.TXT` in the disc root (one sector, CRLF ASCII), physically after `STR/BUST2_OP.STR` and before
   the XA directory. The shared duplicate XA extents stay last (`disc_layout.finish` assertion).
3. `SLUS_011.59` PS-X EXE header pad, file offset 0x100 (204 bytes, NUL-terminated). Bytes 0x84..0x7FF follow
   the region string and are zero in retail and in every CE executable (checked: extracted/USA, candidate
   files/ and disc/). The BIOS loader reads only the header fields and copies text from offset 0x800, so the
   pad never reaches RAM: no code cave, no allocation, no Studio address. `sign_executable()` runs before the
   relink (prelink/, files/, disc/ all carry it) and refuses to write if the pad is ever non-zero.
4. Receipt: the build reads all three back from the finished image (`CREDITS.json`, and `credits` in
   `BUILD.json`); a missing piece fails the build. `python tools/ce_credits.py IMAGE.bin` prints them.

BUST2.BIN is not signed: it has no unused space as clearly safe as the EXE header pad, and the three places
above already cover disc-level and executable-level inspection.

No GitHub URL on the disc: `ZippyVirus/bust-a-groove-2-ce` is private (checked with gh, 2026-11-28).
Add `SOURCE` back to `ce_credits.py` if the user wants a public link.

## Baselines

- Retail USA: PVD system/application `PLAYSTATION`, all other identifiers blank; no credit file; EXE header pad zero.
- CE before this change (candidate ef40d393 image): identical to retail in all three places.
- Remaining binary dependencies: none added (header pad and PVD are format fields, not game code).

## Test evidence (2026-11-28)

Test build: `python tools/ce_build.py build --experiment community --out BAG2_build/tests/credits` (GF extension on,
the candidate's profile), in this worktree with its own BAG2_build. Exit 0 with every gate:
port compatibility for all 13 ports, disc layout, the new credit read-back.

- `BAG2CE_USA.bin` sha256 `e8245e854e2f0075e32cb1f9cf10b9d35c67ebd89089ef3cde4a0fa5c7e8a189`
- `BAG2CE_USA_80MIN.bin` sha256 `bb7d6ba6a4f3ee2112c57e08155adffc601ffb1b7acabecfe7b87a591630afbf`
- Disc layout: data ends at 268,437 sectors (candidate ef40d393: 268,436, so +1 sector for CREDITS.TXT);
  headroom 50,913 below 71:00; padding unchanged (74-min image 281,937, 80-min 357,600).
- `tools/disc_audit.py` on the 80-minute image: 0 sync/MSF/subheader/EDC/ECC errors (`disc_audit_80min.log`).
- `CREDITS.json` / `BUILD.json` `credits`: PVD fields as listed above, CREDITS.TXT at LBA 40,307 (470 bytes),
  EXE signature at 0x100 in files/, disc/ and the image.
- Verifier rejects the unsigned candidate: `ce_credits: PVD publisher is '', expected 'ZIPPYVIRUS'`.

Cold boot (task-owned DuckStation `C:\workspace\ds_credits_20261128`, MCP 127.0.0.1:2761, PID 37232, mounted
`BAG2_build/tests/credits/BAG2CE_USA_80MIN.cue`, no save state): opening movie plays (`runtime/boot_45s.png`), title
menu with XA music streaming from the XA area (CD at LBA 41,184, i.e. the files that moved by one sector;
`runtime/title.png`), 1 PLAYER GAME reaches character select (`runtime/after_1p.png`). The emulator's own ISO reader
lists CREDITS.TXT and returns its text (`runtime/CREDITS_from_emulated_cd.txt`) and the signed header of SLUS_011.59
(`runtime/boot_check3.json`). Instance shut down (system shutdown via MCP, then its own verified PID stopped:
the Qt window ignored the close message); port 2761 released. No other instance touched.

Screenshots (`runtime/*.png`) stay local: the ignore patterns keep them out of git.

Not tested: real hardware burn (the change only adds one sector between the movie and the XA files and fills
format fields, so nothing seek-related changes), ending XA files, a full match.

## Integration

Not in the shared candidate yet (task rule: do not touch `BAG2_build/candidate`). Merge this branch into the
candidate line and rebuild; nothing else is needed (no Studio import, no generated asset).

## Pitfalls hit

- Builds from a fresh `C:/workspace` worktree need: junctions `extracted`, `roms`, `tools/toolchains`; copies of
  mkpsxiso/dumpsxiso, the ignored `tools/assets/*` and `tools/lzb/lzb_host.exe`; an own `BAG2_build` (junctions
  for archive/exports/ghidra/memorycards/model_*/ovl_*/proto_extract/relayout_diff, a copied `generated`).
- The C-source receipt (`generated/c_source/applied.json`) hashes CRLF working files; the candidate worktree is CRLF
  throughout. Mirror the CRLF bytes for the build (3,866 files differ only by line endings), then `git checkout`
  them before committing.
- `--experiment community` is required (the exported Ghidra edits' profile).
- Five port-stage `test_relink_dry_run` tests read `BAG2_build/candidate/files` of the worktree, not `--out`:
  a private build tree needs its own `candidate/files` (seeded here from the test build's files/).

## Suggested next step (not done, ask the user)

A visible in-game credit (for example a line on the title screen or in Options) would reach players who never
inspect the disc. Any new lettering must be previewed and approved first (approve-art rule).
