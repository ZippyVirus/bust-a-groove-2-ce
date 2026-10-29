# tools/: command cheat sheet

Run from the `Bust a Groove 2 CE` folder in PowerShell. None of these modify files in `extracted\`.
Put disc outputs only in the project's `BAG2_build` folder. Follow [the shared workflow](../docs/BUILD_WORKFLOW.md).

| Goal | Command |
|---|---|
| List an XA file's channels | `python tools\xa_info.py extracted\USA\XA\BUST2_01.XA` |
| Decode XA channels to WAV | `python tools\xa_split.py extracted\USA\XA\BUST2_01.XA C:\BAG2_decoded\USA` |
| List BUST2.BIN entries | `python tools\bust2bin.py list extracted\USA\BUST2.BIN` |
| Extract BUST2.BIN entries | `python tools\bust2bin.py extract extracted\USA\BUST2.BIN C:\BAG2_bin\USA` |
| Compare USA vs JPN archives | `python tools\bust2bin.py compare extracted\USA\BUST2.BIN extracted\JPN\BUST2.BIN` |
| Everything inside BUST2.BIN | `python tools\bust2inv.py extracted\USA\BUST2.BIN` (`--csv out.csv`, `--overlays`) |
| Decompress one BPE_ entry | `python tools\bpe.py entry.bin out.bin` |
| All images to PNG | `python tools\tim2png.py --dump extracted\USA\BUST2.BIN C:\BAG2_images\USA` (needs Pillow) |
| Code overlays + load address | `python tools\overlays.py extracted\USA\BUST2.BIN` (`--extract C:\BAG2_overlays`) |
| Which overlays call a function | `python tools\overlays.py extracted\USA\BUST2.BIN --calls 800441CC` |
| Match functions USA ↔ JPN | `python tools\funcmatch.py extracted\USA\SLUS_011.59 extracted\JPN\SLPM_862.19 notes\funcmap_USA_JPN.csv` |
| Arcade HDD music (after `chdman extracthd`) | `python tools\bam2hdd.py list bam2.img` / `export bam2.img BAG2_decoded\ARCADE_HDD` |
| Check patches only | `python tools\build.py --check` |
| Build a CE candidate | `python tools\ce_build.py build` → `BAG2_build\candidate\BAG2CE_USA.cue` |
| Publish the tested candidate | Shut down emulation, then `python tools\ce_build.py publish` → `BAG2_build\BAG2CE_USA.cue` (previous one moves to `BAG2_build\archive`) |
| Rebuild the untouched disc | `python tools\build.py --no-patches` |
| Convert a BAG1 model to the BAG2 layout | `python tools\bag1conv.py extracted\BAG1_USA\PLAYER2\P_FRIEA2.DFS out.bin` |
| Candidate with community additions | `python tools\ce_build.py build --experiment community` (BAG1 Frida as a select-screen character, CPU opponent and RANDOM RIVALS pick, with her stage and song) or `--experiment frida_song` (her song + chart on Comet's stage); see notes\FRIDA_PORT_RESEARCH.md section 11 |
