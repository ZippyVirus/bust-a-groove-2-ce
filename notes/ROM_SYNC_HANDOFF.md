# Candidate ROM copy to OneDrive

Configured 2026-10-25. `sync-rom.ps1` at the project root copies only the
receipt-verified candidate `BAG2CE_USA.bin` and `BAG2CE_USA.cue` to
`C:\Users\NinSe\OneDrive\ROMs\Bust a Groove 2 CE`.

`tools/ce_build.py build` invokes it after generators, the existing compatibility
gate and receipt creation. Studio and edited-C builds inherit this hook through
the same wrapper. Existing Studio edits and build invariants were preserved.
The normal candidate and persistent memory card paths remain unchanged.

Validation performed:

- `python -m unittest discover -s tools -p test_rom_sync.py -v`: all five tests
  passed. The build integration uses mocked generators and subprocesses, checks
  that the receipt exists before copying, rejects sync after generator/gate
  failure, and distinguishes a copy failure from a successful candidate build.
- The real PowerShell script ran against temporary test fixtures: dry-run made
  no destination, only the two named files copied, nested files and archives
  were excluded, unchanged files were skipped, unrelated destination files
  survived, and changed sources/missing receipts were rejected.
- Real candidate `-WhatIf`: selected only the two intended OneDrive paths.
- Real initial copy: both files passed source receipt validation and destination
  SHA256 verification. Destination inventory contained exactly the bin
  (617,409,408 bytes) and cue (76 bytes).
- Whitespace check passed for the changed build/workflow files.

No full disc rebuild, publication, emulator boot or gameplay test was performed
for this file-copy change. This does not establish runtime compatibility of the
existing candidate. Cloud upload completion was not checked; the script verifies
the local OneDrive folder only. No folder-wide sync or backup was configured.

See `docs/BUILD_WORKFLOW.md` for retry, preview and destination instructions.

Follow-up cloud verification, 2026-10-25: opened the existing OneDrive client
and its signed-in web view. The web folder `ROMs/Bust a Groove 2 CE` contains
exactly `BAG2CE_USA.bin` (589 MB displayed) and `BAG2CE_USA.cue` (76 bytes),
both Private. Explorer reports "Backed up and synced". This verifies cloud
presence and displayed sizes, not a downloaded cloud-byte hash comparison.
No backup settings were changed. Inspection found pre-existing Documents,
Pictures and Desktop backup enabled; Music, Videos, device-photo import and
screenshot saving were off. The project copy script still selects only the
two ROM files, but the OneDrive account as a whole is not ROM-only.
