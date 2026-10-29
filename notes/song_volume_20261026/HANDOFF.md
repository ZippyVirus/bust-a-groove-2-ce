# Hamm/Frida music-level verification, 2026-10-26

## Result

Hamm's Japanese song is substantially quieter in decoded signal energy than
the native BAG2 songs. Frida's USA song is also below the native median, but
within the native songs' observed range. The importer did not attenuate their
XA payloads. No audio, volume-table or instruction-byte changes were made in
this investigation. The existing candidate remains unchanged.

Full-channel PCM, excluding the first10 seconds:

| Audio | RMS dBFS | Difference from native median | Peak dBFS |
|---|---:|---:|---:|
| Native USA stages0..11 median | -11.94 | 0 | varies |
| Hamm JP | -20.32 | -8.38 dB | -0.49 |
| Frida US | -15.12 | -3.18 dB | -0.29 |

Native USA RMS range: -15.72 to -10.07 dBFS. Four existing Japanese soundtrack
alternates were measured too; their full-song RMS values are -13.64..-12.09.
The common10..70-second window gives essentially the same result: native
median-11.85, Hamm-20.22 (-8.37), Frida-15.11 (-3.26).

RMS measures electrical/signal energy, not perceived loudness or LUFS. Song
arrangement, spectrum and dynamics affect perceived loudness. The matching
short-window/full-song results reduce the likelihood that this is merely an
intro/fade selection artifact. Both songs have peaks near full scale, so a
large uniform source gain would exceed available PCM headroom. No limiter,
compression or audio remaster was applied or selected by this investigation.

## Ghidra and runtime evidence

Inspected `/CE Workspace/Main Executable` in BAG2CE_Studio. Decompiled:

- `Xa_ApplyTrackVolume`,80035BE0: applied byte = master at8008A332 times the
  per-track byte at80048E70 divided by127; stores it at8008A35C.
- `800359A0`, now named `Xa_ApplyCdMixVolume`: sound mode0 constructs a diagonal
  CD mixer matrix using that byte, with zero crossfeed. Other modes halve the
  byte and crossfeed both channels. This calls8004431C, whose callee80043744
  writes the four mixer values through the CD register pointers and applies
  them with0x20. The function was renamed/commented and the existing program
  saved; no game bytes changed. Evidence is also recorded in
  `decomp/main_executable/annotations.json` and its refreshed context pack.

Cold-booted native Heat, Hamm's stage and Frida's stage through native
DuckStation MCP. All three had master127, applied gain170, sound mode0,
SPU main L/R16383 and SPU CD L/R16383. XA tracks were0,27,29 respectively.
Thus the imported-stage path has no additional runtime attenuation in these
matches. Host stage0's pre-play volume setting remains170 even though the XA
play hook routes the song to27/29; their own table entries are165, which differ
by only about0.26 dB and do not explain this observation. The persistent memory
card and user audio settings were not changed.

## Asset verification

Candidate XML points BUST2_04.XA to the generated ported XA file. For every
audio sector, coding information plus all2304 ADPCM payload bytes were hashed
and compared to the original source channel. Both comparisons match exactly:

- Hamm: BAG1_JPN DANCEXA1 channel3 -> candidate file4 channel3,2185 sectors.
- Frida: BAG1_USA DANCEXA1 channel2 -> candidate file4 channel5,2790 sectors.

This checks the audio coding/payload while allowing the intended channel-byte
and EDC changes. `source_verification.json` contains the hashes.

`analyze.py` uses the existing `tools/xa_split.py` decoder and numpy to measure
the actual XA sources named by the candidate XML. It changes no game assets.
`levels.json` contains equal-window measurements; `levels_full.json` contains
the full-song checks and stereo-to-mono RMS controls. All analyzed sectors are
4-bit stereo37.8kHz. `runtime_check.py` and `runtime.json` contain the cold-boot
gain/SPU observations. These are read-only verification tools, separate from
Ghidra's game-code/data editing workflow. No rebuild or publish was required.
