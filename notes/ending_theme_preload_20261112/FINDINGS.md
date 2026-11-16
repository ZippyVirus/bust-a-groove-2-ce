# Continuous theme under the ending backstories: feasibility (Task B, 2026-11-12)

Base: local `candidate-20261110` dcc840b, candidate image `BAG2_build/candidate` (BIN md5 7d85f1e6...), read only, never rebuilt.
Nothing was built or changed: this is measurement only. Harness and raw data are beside this file:
`ending_trace.py` (breakpoint trace), `ending_gaps.py`, `ending_mem.py` (RAM/SPU snapshots), `ending_inventory.py/.json`,
`trace_heat.json`, `trace_tsutomu.json`. Raw RAM/SPU dumps: `BAG2_build/tests/ending_theme_preload/snap_heat/` (not committed).

## Short answer

**No route preloads the backstory so that the music is continuous.** The 2026-11-11 premise was wrong: the stall is not
only `EndingBank_Load`. Each scene change also streams two to four **CG pictures** (62,000 bytes each) from BUST2.BIN, and
those are 0.7 to 1.1 MB per ending, about ten times the text banks. Nothing that size fits in RAM or SPU RAM.
Recommendation: keep the theme off (`GAIN = 0.0`). Details and the one real alternative are below.

## 1. What actually reads the disc during a backstory (measured)

Heat (character 0), cold boot of the candidate, DuckStation own instance (MCP 2399), the ending started with the viewer
values (state 33 -> 27), execute breakpoints on `Cd_ReadFile` 8001F6C0, `EndingBank_Load` 80091F50, `Xa_StopNow` 800358C8,
`Xa_Play` 80035760 and 80092B70 (music state 1 -> 2: the XA stream has moved, so audio flows). Frame = 1/60 s of emulated
time. `trace_heat.json`, `trace_tsutomu.json`.

* There are **two** loaders, both synchronous (`Cd_ReadFile` + `Cd_ReadDone` poll) and both from the drive that streams XA:
  1. `EndingBank_Load` (80091F50, command 3): text bank, 32 KB (bank 0 up to 82 KB), TIM uploaded to VRAM.
  2. The CG loader at 80091E24 (commands 0 and 1; return address 80091ED8 in every CG read): reads the next two BUST2.BIN
     rows (0x142..0x151 for Heat, 62,000 bytes = 30.3 sectors each) into a stack buffer (`sp+0x10`, frame 0x15070 bytes =
     0x801EAE80..0x801FFEF0) and uploads them to VRAM; mode 1 keeps the picture in two fixed RAM buffers (0x800EF5A4,
     0x800FF7C4, 66 KB apart) instead. Command 2 reads nothing (display only).
  The request "is `EndingBank_Load` the only disc read between the first backstory request and the cut back" is therefore
  **no**: Heat has 16 CG row reads plus 3 backstory bank loads in 2310..7146.
* Every request in the ending music list (an `Xa_StopNow` + `Xa_Play` pair) is preceded by that scene's reads. The reads
  start at the request, the old clip is cut only afterwards, the new stream is moving at 80092B70.
* Silence (frames from the first read or stop of the request to the stream moving) for Heat, per request:

| ending timer | BUST2 reads (rows) | bank loads | silence | note |
| --- | --- | --- | --- | --- |
| 2274/2310 | 3 | 1 | 161 f = 2.68 s | studio -> first CG (length stop at 2274, black frames) |
| 2670 | 2 | 0 | 118 f = 1.97 s | |
| 3276 | 4 | 0 | 152 f = 2.53 s | |
| 3636 | 0 | 0 | 14 f = 0.23 s | clip switch inside the XA file, no read |
| 3906 | 2 | 0 | 122 f = 2.03 s | |
| 4506 | 0 | 0 | 15 f = 0.25 s | no read |
| 5166 | 3 | 1 | 139 f = 2.32 s | |
| 6126 | 4 | 0 | 158 f = 2.63 s | |
| 6606 | 0 | 0 | 30 f = 0.50 s | no read |
| 7146 | 1 | 1 | 101 f = 1.68 s | cut back to the studio (theme fades out here anyway) |

  Heat total 1097 frames (18.3 s of the 85 s from the studio cut to the end including the pre-roll group). Tsutomu (3):
  1.6 to 2.5 s per scene change, 0.23 s with no read (`trace_tsutomu.json`; 8 gaps, 14.4 s). So the same shape on a second
  ending. The ending timer stalls during a read, so the narration and the mixed theme resume where they stopped (the
  retail timing the 2026-11-06 design relied on); the dropout itself is what is audible.
* Where the time goes (emulator seek model): the first CG read after an XA clip takes about 60 frames, the next adjacent
  row only 16 (= 31 sectors at 150 sectors/s plus overhead). So about 44 frames (0.7 s) is the seek from the XA file
  (LBA 161015 for E01) out to BUST2.BIN rows 322..337 (LBA about 20,259..20,724, 140,000 sectors away), and about
  0.5 s more is the seek back inside `Xa_Play`. A clip switch inside one XA file with no read costs 14 to 30 frames
  (0.23 to 0.5 s): even with no disc read at all the Stop + Play pair is not gap-free.

## 2. Inventory of all ten endings (retail USA bytes, `ending_inventory.py`)

CG = slot-5 command 0/1 records, 2 BUST2 rows each. Bank loads = command-3 records (bank 0 loads at the start). Heat's
bank figure includes one load at timer 18216 (credits), outside the backstory.

| ending | CG cmds | CG data | bank loads | bank data | first data request |
| --- | --- | --- | --- | --- | --- |
| Heat | 8 | 969 KB | 5 (4 in the backstory) | 193 KB | 2310 |
| Strike | 8 | 969 KB | 4 | 128 KB | 2520 |
| Comet | 7 | 848 KB | 3 | 96 KB | 2490 |
| Tsutomu | 6 | 727 KB | 3 | 96 KB | 2640 |
| Kelly | 6 | 727 KB | 3 | 96 KB | 2940 |
| Shorty | 8 | 969 KB | 3 | 96 KB | 3180 |
| Kitty-N | 9 | 1090 KB | 4 | 128 KB | 2460 |
| Capoeira | 7 | 848 KB | 3 | 96 KB | 2520 |
| Hiro | 7 | 848 KB | 4 | 128 KB | 2790 |
| Bi-O | 6 | 727 KB | 3 | 96 KB | 2610 |

Pander and Robo-Z have no backstory data loads. Total over the ten: 8,719 KB of CG and 1,155 KB of banks, about 4,940
sectors. CE regenerates the text pages (English), same row sizes.

## 3. Routes

### Route 1: preload the banks (and CGs) into RAM: **no**

* Needed: banks alone 96 to 193 KB; with the CGs 0.8 to 1.3 MB per ending.
* Free RAM in state 27 (Heat, five snapshots at timer 1000, 2400, 4000, 6000, 7100, zero in all five): 181 KB in 17 runs of
  4 KB or more, scattered, largest contiguous 47.6 KB (0x801BDA66..0x801C98A8). That is not even one 86 KB buffer, and it
  is bounded above by "zero in this run", not "unused by the game" (some may be scratch in other paths).
* The CG pictures cannot be held in VRAM either (it is the display, two buffers and the live pages).
* Banks alone do not help: they would remove at most one 32 KB read from three or four of the ten gaps, each of which
  still contains the CG seeks. Not worth a code change.
* Code: preloading would mean patching `EndingBank_Load` (80091F50) and the CG loader to take a pointer instead of
  reading, plus a one-time load at the studio cut. Not built.

### Route 2: play the theme from SPU RAM, XA for narration only: **no**

* SPU RAM during the ending (dumps at the five times): data resident from 0 to 0x6E710 (451,344 B), free tail 72,944 B
  (0x6E710..0x80000). Resident data was identical in extent at every snapshot; whether the lower part is all live was not
  checked, so the free figure is an upper bound from a forced cold-boot ending.
* Need: the backstory is 70 to 85 s (Heat 2310..7146 = 80.6 s). SPU ADPCM is 16 bytes per 28 samples: 11,025 Hz mono
  508 KB, 22,050 Hz mono 1.0 MB, 44,100 Hz mono 2.0 MB. The free 72.9 KB holds 11.6 s at 11 kHz mono. It would not fit
  even if the whole 512 KB were free.
* A short looped segment would fit, but it re-encodes the music at a much lower quality than the XA theme, which the
  user's rule forbids without approval. No build was made; approval is not requested, because the route does not work.
* Streaming the theme into SPU from RAM needs the theme in RAM, same blocker as route 1.

### Route 3: batch the reads at a point where a gap already exists: **no (for continuity)**

* The only existing silent moment is the black frames at the studio -> backstory cut (about 0.6 s: Heat request 2310 right
  after the length stop at 2274). Reading 0.7 to 1.1 MB there takes 3.7 s of pure transfer at 2x, plus seeks, and there is
  nowhere to hold it (route 1). Reading one scene's CG during the previous scene does not remove a gap, it only moves the
  read.
* What does work, cheaply and losslessly, is making each gap shorter: 1.2 of the 2 seconds are two long seeks. The ending
  XA files (E01..E21, LBA 161,015..232,800) sit 140,000 sectors from the CG rows. Placing them right after BUST2.BIN in the
  disc layout (XML file order; the game finds XA files by name at boot, so order should be free) would shorten both seeks.
  My estimate from the emulator numbers above is roughly 2.0 s down to about 0.8 s for a two-row scene change and 2.6 s
  down to about 1.4 s for a four-row one. Still audible dropouts, not continuous. Zero sector cost. **Not built or
  tested**; the file order and `xa_extend` tables belong to Task A's area, so this would follow Task A. Real drives seek
  differently (see section 5).

### Route 4: other

* **4a. Interleave the CG and bank data into the ending XA files: possible in principle, the only route that can be gap-free.**
  XA ADPCM sectors (Form 2) and data sectors (Form 1) may be mixed in one stream (the way STR movies carry sound); the
  drive keeps reading `CdlReadS` (`Xa_Play` already uses command 0x1B) while the game collects the data sectors from the
  ready callback. Bandwidth is not the issue: one channel needs 18.75 of 150 sectors/s, and a CG row is 31 sectors. What it
  takes: (1) a mux tool that writes E01..E21 with the CG rows and banks interleaved ahead of the clips that need them (data
  duplicated, about 4,940 sectors for the ten endings; fewer if the BUST2.BIN copies could be dropped, but the viewer and
  English path read them by row); (2) new code in the ending overlay that fetches a scene's CG from the playing stream
  instead of `Cd_ReadFile` (CdReadyCallback / `CdGetSector`) and does not call `Xa_StopNow` per scene; (3) the XA play
  path itself must not be restarted at each request (`Xa_Play`/`Xa_Update`, which Task A owns), and the clip lengths would
  change again. Cost: new mux tool plus a few hundred MIPS instructions plus a re-layout of the ending files; about 4,940
  more sectors; **high risk on real hardware** (mixed-sector reads, callback timing, libcd state shared with the single
  `Cd_ReadFile` path). Not prototyped; it is not cheap.
* **4b. Duck the theme around each read: cosmetic, near-free.** The generator (`tools/ending_themes.py`) knows each
  request time and which requests read; it could fade the theme out 0.3 s before and in 0.3 s after, so the dropouts sound
  designed. No Studio edit; GAIN back to 0.5 plus a duck envelope. It is not continuous, and the theme would still stop
  for about 2 s at each of 6 to 8 scene changes. I did not build or listen to it.
* **4c. Loading banks during the studio scene**: no gain, the studio scene streams its own narration clip over the same drive.

## 4. Recommendation

**Keep the theme off; do not build a preload.** No lossless route removes the dropouts at a size that fits (routes 1 to
3), and route 2 needs a lossy re-encode that also does not fit. If continuous music under the backstories matters enough to
spend 4,940 sectors and the risk, the single route is 4a (interleave), to be scoped as its own task after Task A settles
the XA play path; that costs several sessions of tool and overlay work plus real-hardware testing. A cheaper compromise to
try later: Route 3's disc-layout change (zero sectors, about 1.2 s shorter dropouts) with the 4b duck, decided by ear.

## 5. What was not checked

* Real hardware. Seek times (0.7 s out, 0.5 s back) come from DuckStation's seek model for a 140,000-sector jump; a real
  drive differs (typically longer for far seeks, longer XA lock-on after a seek).
* Nothing was heard: the gaps are measured in frames of the XA stream moving (80092B70), not listened to.
* Only Heat and Tsutomu ran at runtime; the other eight are from the static inventory (retail USA bytes). Ported
  characters were not measured (the viewer hangs for native-id ports; they use the secret-character ending without a backstory).
* The campaign-entered ending (not the DEBUG viewer entry); free RAM may differ if the campaign leaves more resident.
* Free RAM and SPU RAM only as "zero in every snapshot" at five times of one ending; the overlays loaded for the studio
  and character were not mapped region by region.
* The Route 3 layout estimate and the 4a mux were not built or tested; the JP/SOUNDTRACK variants of the ending clips were
  not measured.
* The CG row index per scene (table 0x80099BDC) was read only through the trace for Heat; row totals for the other nine
  come from the slot-5 command counts times two rows of 62,000 bytes, assuming every CG row is 62,000 bytes (true for
  Heat's 0x142..0x151).
