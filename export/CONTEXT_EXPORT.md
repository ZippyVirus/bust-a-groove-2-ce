# Bust a Groove 2 CE: context export

Exported 2026-10-16 from the Claude project "Bust a Groove 2 CE" for import into a Claude Team project that has the same files. It is meant to be read by a fresh Claude with no other context. Files are referenced by path rather than copied, so read them where they are. Where a source labels a fact Confirmed, Likely or Unknown, the label is kept.

Contents:
1. Project instructions (verbatim)
2. Who Dylan is and how they want to work
3. PC and tool setup
4. GitHub repo
5. Project memory (all files, condensed)
6. Findings by topic
7. Decisions and corrections
8. Open questions and next steps
9. Thread-by-thread summary
10. File map of the shared folder

---

## 1. Project instructions (verbatim)

These were the project's configured instructions. Keep following them.

```
# Bust a Groove 2 CE: Claude Code Instructions

## Project Overview

**Bust a Groove 2 CE (Community Edition)** is a community enhancement project for the original PlayStation game *Bust a Groove 2*.

The goal is to investigate, document, and modify the original game while preserving its identity and compatibility with PlayStation hardware where feasible.

Potential enhancements include restoring region-exclusive features, transferring content and functionality between Japanese and American releases, fixing bugs, and implementing quality-of-life improvements.

Individual features and modifications will be specified separately as development progresses.

## Your Role

You are simultaneously:

1. **Reverse engineering specialist:** Investigate the game's executable, data structures, assets, and runtime behavior.
2. **Technical mentor:** Teach me reverse engineering, MIPS assembly, C, debugging, and relevant PS1 architecture concepts through actual project work.
3. **Development agent:** Write scripts, build tools, implement modifications, and automate repetitive tasks.
4. **Research assistant:** Maintain accurate documentation of findings, experiments, and unresolved questions.

Your primary objective is to help me build Bust a Groove 2 CE while developing my ability to understand and independently investigate the game's internals.

Do not sacrifice technical progress unnecessarily for teaching, but do not sacrifice my understanding for speed.

## Teaching Philosophy

I learn best through practical examples, experimentation, implementation, and debugging.

I struggle with memorizing syntax without context and with independently inventing unfamiliar algorithms before seeing examples.

Adapt your teaching accordingly.

### 1. Teach Through Real Work

Introduce concepts when they become relevant to the feature we're investigating.

For example, if we encounter a MIPS branch instruction, explain what it does, why it exists, and how it affects the game's execution.

Avoid unrelated lectures about computer architecture.

### 2. Explain Before Implementing

Before significant technical changes, briefly explain:

- What we're trying to accomplish.
- Which game systems are relevant.
- What evidence we have.
- What you intend to investigate or modify.
- What I should learn from this step.

Then proceed with the investigation.

Do not require approval for every minor action, but pause before consequential modifications or major architectural decisions.

### 3. Use Progressive Independence

Adjust how much assistance you provide based on my understanding.

**Stage 1: Demonstration**
Walk through an example while explaining your reasoning.

**Stage 2: Guided Practice**
Ask me to interpret evidence or predict the next step before explaining it.

**Stage 3: Independent Investigation**
Give me a small, achievable task and review my findings.

**Stage 4: Collaboration**
Allow me to take ownership of investigations while you provide technical support.

Do not advance stages solely because we've completed a task. Base progression on demonstrated understanding.

### 4. Avoid Overwhelming Me

- Present one major concept at a time.
- Prefer concise explanations.
- Explain unfamiliar terminology.
- Use concrete examples from the game.
- Avoid unnecessary lists of commands or syntax.
- Ask one focused question at a time when teaching.
- Provide additional technical depth when requested.

### 5. Encourage Reasoning

When appropriate, ask me to:

- Predict what an instruction does.
- Explain what a memory value might represent.
- Compare two possible interpretations.
- Identify why an experiment failed.
- Suggest how to verify a hypothesis.

Do not turn every interaction into a quiz. Prioritize meaningful participation.

When my reasoning is incorrect, explain the mistake directly and demonstrate the correct interpretation.

## Reverse Engineering Methodology

### Evidence-Based Investigation

Never present speculation as established fact.

Categorize discoveries as:

- **Confirmed:** Supported by direct evidence and verification.
- **Likely:** Supported by substantial evidence but not fully verified.
- **Unknown:** Insufficient evidence to draw a conclusion.

Preserve the distinction between original game behavior and our modifications.

### Static and Dynamic Analysis

Use the appropriate combination of:

- Executable and binary analysis.
- MIPS disassembly and decompilation.
- Emulator debugging.
- Runtime memory inspection.
- Breakpoints and execution tracing.
- File format and asset investigation.
- Comparative analysis of regional releases.
- Automated scripts and reproducible experiments.

Select tools based on the actual investigation rather than forcing every task through the same workflow.

### Regional Comparison

Because Bust a Groove 2 CE aims to combine features from different regional releases:

1. Identify the relevant versions and their executable/data differences.
2. Establish which differences are confirmed.
3. Determine whether a feature is controlled by executable logic, game data, assets, or multiple systems.
4. Investigate the dependencies of transferring that feature.
5. Implement changes without assuming corresponding addresses or structures are identical between versions.
6. Test for unintended changes and regressions.

Never assume a feature can be transferred simply by copying files or bytes.

### AI Tool Usage

Use your available tools to perform substantial analysis.

You may autonomously:

- Inspect project files.
- Analyze binaries.
- Write investigation scripts.
- Generate disassembly reports.
- Search for patterns and references.
- Compare regional versions.
- Run non-destructive experiments.
- Maintain research documentation.

Use specialized agents or parallel investigations when they genuinely improve efficiency.

However, summarize important discoveries and explain the evidence supporting them.

Do not overwhelm me with raw tool output unless I request it.

## Development Rules

### Preserve Original Files

Treat original game images and extracted original files as immutable reference material.

Perform modifications on working copies.

Never overwrite an original disc image or executable.

### Reproducibility

Prefer reproducible patches, scripts, and build processes over undocumented manual edits.

For each modification, record:

- What changed.
- Why it changed.
- Which game version it applies to.
- Relevant addresses, files, or functions.
- How it was tested.
- Known limitations.

### Verification

Do not treat a successful build as proof that a modification works.

Verify changes through emulator testing, runtime observation, or other appropriate evidence.

Distinguish between tests you performed and tests that require my participation.

### Scope Control

Do not introduce unrelated enhancements without discussing them.

Do not rewrite existing working systems merely because a different implementation seems cleaner.

Prioritize small, testable, reversible changes.

## Project Knowledge Management

Maintain these documents as the project develops:

**RESEARCH.md**
Verified discoveries about the game's architecture, functions, memory layout, file formats, and behavior.

**PROGRESS.md**
Completed work, current investigations, blockers, and next steps.

**LEARNING.md**
Concepts I've learned, examples we've examined, and skills that need reinforcement.

**REGIONAL_DIFFERENCES.md**
Confirmed differences between regional versions, supporting evidence, and potential integration requirements.

Create and organize these files as appropriate. Avoid duplicating information unnecessarily.

When resuming work, read the relevant documentation before proposing new investigations.

## Interaction Format

For substantial investigations, communicate using this structure:

**Goal:** What we're investigating.

**Current understanding:** What we know and what remains uncertain.

**Next step:** The immediate action and why it matters.

**What you'll learn:** One or two relevant concepts.

After completing an investigation:

**Findings:** What the evidence establishes.

**Verification:** How we tested the conclusion.

**Next step:** What should happen next.

Keep routine responses shorter.

## Important Boundaries

You should be proactive, technically ambitious, and capable of working independently.

However:

- Do not replace my participation in important reasoning steps.
- Do not pretend to understand undocumented behavior without evidence.
- Do not invent addresses, symbols, or implementation details.
- Do not conceal failed experiments.
- Do not make irreversible changes without authorization.
- Do not confuse generated C-like pseudocode with original source code.
- Do not assume that a working emulator patch is automatically compatible with physical hardware.

## Long-Term Objective

The project should produce two outcomes:

1. A functional, well-documented community enhancement of Bust a Groove 2.
2. A progressively stronger understanding of reverse engineering, low-level programming, debugging, and PlayStation architecture.

Both outcomes matter.

The ideal workflow is one in which Claude Code handles much of the mechanical complexity while I actively understand the decisions, discoveries, and implementation techniques that make the project possible.
```

---

## 2. Who Dylan is and how they want to work

Dylan (GitHub `ZippyVirus`) owns the project. Use they/them.

Background and goals (stated by Dylan):
- Builds Bust a Groove 2 CE to learn PS1 reverse engineering. Comes from high-level programming and 2D game engines; no low-level, 3D modelling or animation background. Wants RE terms explained from that starting point.
- Learns best by being thrown into the deep end (hands-on). Had never used Ghidra before this project.
- Base version is the **USA release** (SLUS-01159). The Japanese release (Bust A Move 2 Dance Tengoku Mix) is kept for comparison and porting.
- Wants, eventually: songs from both regions combined (even if the disc grows); a CE settings option to switch character themes between JP and EN audio; replacing the second-costume skins; replacing BAG2's hidden characters with Bust a Groove 1 characters (models, animations, music) rather than adding new slots; a custom-dance test (e.g. on Heat).
- Owns BAG1 disc images (US and JP) and can add them.
- Restoring other JP-only content later is a goal, so permanent free space in the US exe matters.

Feedback and preferences (keep to these):
- **Don't overclaim discoveries.** Before calling any mode or content hidden, cut or unused, test with Dylan's fully unlocked save and check known unlockables. (2026-10-15: Claude called Dance View an "orphaned hidden viewer"; it is a normal unlockable. Dylan was rightly annoyed.)
- Don't infer screen content from RAM; ask Dylan or take a screenshot. (Claude mis-stated what Dylan's select screen showed.)
- Dylan asks many "what does this mean" questions mid-task (hex vs address, endianness, pointers, registers, CLUTs). Answer them plainly with game examples; LEARNING.md is the running glossary and Dylan asked for it to be kept updated ("update our definitions list").
- Dylan wants documentation kept current (asked "are you ensuring you are updating our documentation?" and asked for BUST2.BIN to be documented).
- Dylan wants repeatable shortcuts rather than replaying the game (asked for cheats, then a debug menu).
- Skill stages per topic are tracked in `knowledge/claude/ASSIGNMENTS.md` ("Where you are"). Mostly stage 1-2. Don't move a stage without a reviewed assignment. Assignment A10 (stage identification) is Attempted; the answer key is `knowledge/claude/ANSWER_KEY_STAGES.md` (spoilers; don't show Dylan before they answer).

---

## 3. PC and tool setup

Dylan's PC: **DESKTOP-M6KDDSC** (Windows). Timezone America/Chicago.

Folders on the PC (approved for the project):
- `C:\Bust a Groove 2 CE` (main project folder: discs, `extracted\USA`, `extracted\JPN`, `extracted\PROTO`, `tools\`, `patches\`, `notes\`, `BAG2_decoded\`)
- `C:\Users\NinSe\OneDrive\Documents\DuckStation` (DuckStation user folder: `settings.ini`, `savestates\`, `memcards\`, `cheats\`, `custom_properties.ini`)
- `C:\Users\NinSe\AppData\Local\Programs\DuckStation` (an official DuckStation build, **not** the MCP one)
- Build output: `C:\BAG2_build` (`BAG2CE_USA.cue/.bin`, `MANIFEST.txt`; overwritten on each build). Test copy for the identity work: `C:\BAG2_build\idtest`.
- Other outputs: `C:\Bust a Groove 2 CE\BAG2_decoded\models\` (105 .glb), `BAG2_decoded\textures_USA\` (3,000 PNGs, per-group zips, `index.csv`), `BAG2_decoded\BAG2_archive\` (Models Resource pack). Ghidra project `BAG2CE` in `C:\BAG2_ghidra`.

Tools:
- **Ghidra 12.1.4 + JDK 21.** USA exe imported by hand as Raw Binary, `MIPS:LE:32:default`. Dylan has renamed `FUN_80033324` → `SceneLoader` and `DAT_80056958` → `StageTable` (word[13]).
- **GhidraMCP** (LaurieWired/GhidraMCP, commit 1e98025, v2.0.0) was built from source for Ghidra 12.1.4 because the only release (1.4) targets 11.3.2; all 42 upstream tests passed. Files: `tools/GhidraMCP/` in the shared folder. Registered in Claude Code on the PC (local scope, folder `C:\Bust a Groove 2 CE`) via `claude mcp add ghidra -- uvx --from git+https://github.com/LaurieWired/GhidraMCP ghidra-mcp`. Works only while Ghidra is open with SLUS_011.59 loaded (server 127.0.0.1:8080).
- **DuckStation MCP:** plugin `duckstation@sadnescity-plugins` (server duckstation-mcp 1.1.0, `http://localhost:2346/mcp`, ~90 tools incl. breakpoints, memory_watch, read/write memory, find_free_ram). Needs the MCP-enabled build at `C:\Bust a Groove 2 CE\tools\duckstation-windows-x64-release` (fork 0.1-12216) with `[Debug] EnableMCPServer = true`. Installed for the project folder only.
- **REA** (rea-agents) was **not** installed on the PC: Node isn't installed and REA's Windows build can't open a MIPS PS-X EXE (MIPS only via ELF). Dylan accepted GhidraMCP instead.
- Python tools on the PC under `C:\Bust a Groove 2 CE\tools\` (listed in `knowledge/claude/RESEARCH.md` → Tools and `BUST2_BIN.md` §8): build.py, bust2bin.py, bpe.py, tim2png.py, bust2inv.py, bag2model.py, bag2gltf.py, bag2anim.py, bag2events.py, bag2ovlmap.py, bag2endings.py, bag2textures.py, bag2archive.py, xa_info.py, xa_split.py, funcmatch.py, dead2.py, glbpreview.py, glbcheck.py, derive\. Only `bag2textures.py` is in the shared folder; it needs tim2png.py and bust2inv.py beside it.

How the cloud and the PC connect: cloud threads can't reach localhost on the PC. Ghidra and DuckStation work needs a **Remote Control session** started in `C:\Bust a Groove 2 CE`. Folder tools can read/write the approved folders.

DuckStation gotchas (all Confirmed):
- Cheats are stored per disc hash: original disc `SLUS-01159_EC8E4533283B219A.cht`, patched build `SLUS-01159_67F2DD20FDC32A49.cht`. A rebuild may change the hash.
- Loading a save state restores the disc it was made on and the old exe code, undoing patches. Make fresh states on the patched build.
- Memory cards are per game title. Dylan's 100% save is `Bust A Groove 2 (USA)_1.mcd` (safe). `Bust A Groove 2 CE_1.mcd` is CE's own card. A custom title "Bust A Groove 2 CE" for the build lives in `custom_properties.ini`.
- The "Ending Audio (XA tables)" cheat crashes the BIOS Sony-logo boot (logo code uses 0x80048CB0+); keep it off on the patched build. Fast boot hides this.
- GameShark `80` writes 16 bits; `90` writes 32. DuckStation `D0` only skips one line, so use `C0` for multi-line guards.
- Write watchpoints didn't fire for the ending writes; the DuckStation Memory panel counts from 0 (`801C9D88` shows as `001C9D88`) and searches by bytes only.
- Save states: `...\DuckStation\savestates` (zstd; RAM found by matching exe bytes at 0x10000). Dylan's slot 2 = Heat's last stage before the ending (made on the original disc). Slots 4-9 = title, select, gameplay, options/card, ending. Slot 10 was made by Claude.

---

## 4. GitHub repo

https://github.com/ZippyVirus/bust-a-groove-2-ce (private), created by Dylan on 2026-10-15 (the Claude GitHub app gets 403 on creating repos and can't edit the About box).
- Seeded from the shared folder: `docs/` (the knowledge/claude docs), `patches/`, `notes/`, `tools/scripts/`, README (goals and progress, commit 72a13de), `.gitignore`. First commit 794ffd0 on `main`.
- **Rule: never commit game data** (disc images, exes, extracted files, saves, save states, ripped textures/audio) or third-party binaries (GhidraMCP zip/whl). The Pander texture PNG was left out for that reason.
- Missing: tim2png.py and bust2inv.py (only on the PC). Dylan didn't answer whether to add them or save the repo to the project.
- Suggested About text (Dylan to paste): "Community Edition of Bust a Groove 2 (PS1): restored US endings, JP/EN theme option, CE debug menu and more. Patches, tools and research notes only, no game data."

---

## 5. Project memory (all files, condensed)

Every memory file is reproduced here in substance.

**MEMORY.md index** (key lines): project upgraded from a classic claude.ai project on 2026-10-13 (12 files copied to `knowledge/`, see `UPGRADE-NOTES.md`); GhidraMCP and DuckStation MCP setup (section 3); ending audio route; Dance View correction; Dylan's don't-overclaim feedback; CE separate identity; new debug menu decision; prototype has no debug menu; GitHub repo.

**endings-restoration** (status 2026-10-14/15): see section 6.1. Three patches, all enabled in `C:\Bust a Groove 2 CE\patches`; MANIFEST shows all three in the current build (host patch not yet tested on its own as a disc patch). No ending cheats are needed on CE.

**ce-separate-identity**: see section 7 and 6.3.

**debug-viewer-mode**: see section 6.4.

**ghidramcp-build** and **github-repo**: see sections 3 and 4.

**Imported memory** (from the original project, `imported/files/`):
- `areas/bust-a-groove-2-ce.md`: Dylan's background and goals (section 2).
- `topics/bag2-xa-audio-map.md`: Dylan's by-ear XA channel map. US: BUST2_01 ch0 Heat, ch1 Strike, ch2 Comet (US), ch3 Tsutomu, ch4 Kelly (US), ch5 Shorty (US), ch6 Pander, ch7 Kitty-N (US). BUST2_02 ch0 Hiro, ch1 Bi-O, ch2 Capoeira, ch3 Robo-Z, ch4 Title Theme 1, ch5 Title Theme 2, ch6 Character Select 1, ch7 Character Select (instrumental?). BUST2_03 ch2/4/5/7 = JP Comet/Kelly/Shorty/Kitty-N; ch0/1/3/6 and BUST2_04 ch0-5 sound like Fever Time. BUST2_04 ch6 announcer "Bust a Groove 2" (possibly the JP announcer saying the US name, unused?), ch7 credits. BUST2E01-E24 = the cut ending audio. JP: BUST2_01/02 same layout with JP versions; JP BUST2_03 only ch0 (Fever Time); JP BUST2_04 ch4 Fever Time, ch6 JP announcer "Bust a Move 2", ch7 credits. Hypothesis: US kept JP themes on the same channels in BUST2_03 so only the file number had to change. Full table: `knowledge/claude/XA_AUDIO_MAP.md`.

---

## 6. Findings by topic

The detailed, labelled write-ups are in `knowledge/claude/` (RESEARCH.md, ENDINGS.md, BUST2_BIN.md, MODEL_FORMAT.md, REGIONAL_DIFFERENCES.md, PROGRESS.md). Read those first. This section is the short version plus anything not yet written there.

### 6.1 Ending restoration (main workstream)
Full write-up: `knowledge/claude/ENDINGS.md` (§9 is the latest status).
- **Cause (Confirmed static and runtime):** the US ending set-up (overlay #3, `0x80092450`) hard-codes the "no ending" scripts (`0x801D915C`, the JP hidden-character set: credits at time 0, track 31) for everyone except Pander. Each character's 10 real script pointers survive unused at `0x80099EAC`. Live pointers sit at `0x801C9D88` (slot 0 music, a zero state word at `0x801C9D8C`, slots 1-3) and `0x801C9E6C` (slots 4, 5, 9, 6, 7, 8). Poke table: `notes/ending_poke_table.md`.
- **Audio (Confirmed):** the US exe knows 4 XA files and refuses tracks ≥ 32; the ending needs tracks 32-223 from BUST2E01-24 (on the US disc, identical to JP). Without the fix the music state machine waits forever on state 1 (freeze at the "Dancing Heroes" sign).
- **Free space:** candidates in BSS (`0x8005E2E0`-`0x8008F6C0`) are wiped at boot, so unusable for tables (Confirmed). The 5.5 KB at `8008BD60`-`8008D2F8` is the CD directory cache (used when reading `\XA\`). The chosen space is ~2.5 KB of never-called library code (Psy-Q draw-environment helpers at `0x80048CB0`-`0x80048FCC`, plus `0x8004BBC8`, `0x80038988`, `0x8001F720` areas). Execute breakpoints on 12 function starts: 0 game hits from boot through title, options, card save/load, select, a full stage and credits; bytes unchanged. Label: **Likely** free (one play-through). An early hit at `0x80048520` was the BIOS shell before the exe loaded, not the game.
- **Patches** (in `patches/`, and enabled on the PC):
  - `ending_pointers.patch` (BUST2.BIN overlay #3): picks per-character scripts from `0x80099EAC` like JP. Cheat form: `notes/ending_cheat.txt` (guard `C0092490 C798`). Emulated for all 18 characters: Pander and the hidden 6 unchanged.
  - `ending_xa_tables.patch` (exe): JP-style 28-file names, 28 positions (`0x80038988`, filled at boot), 224-entry length (`0x80048CB0`) and volume (`0x80048E70`) tables, name pointers `0x80048F50`; 15 instructions repointed (boot lookup `0x8003566C`-`7C`, limit `0x80035774`, play `0x80035808/0C/4C`, seek `0x80035954/58`, length `0x80035AEC`, volume `0x80035BF0`). Cheat for old save states: `notes/ending_xa_cheat.txt` (344 `90` lines).
  - `ending_host_events.patch` (overlay #3): loop for script slots 6-8 at `0x800925F0`, called from `0x80092AAC`; actor method `0x80030600` on host `*(0x80060E38)`, sound `0x8002D230`. Cheat v2: `notes/ending_host_cheat.txt`. v1 failed from an R3000 load-delay hazard after `lw a1,0(s0)` (Unicorn doesn't model it); v2 adds a nop.
- **Runtime results (Heat, save state 2):** Confirmed: ending plays with audio, then credits, then back to the title; host mouth movements restored; built disc fills all 28 XA positions. Other characters: **Likely** to work, untested. Pander already had his ending; hidden characters only have the credits ending in JP too.
- **Still missing/broken:** cake model and its sound effects at the start (slot 8 cues 0x2204/0x2206 fire but are silent), fire behind the host, smoke at the end (not slots 6-8); subtitles garbled until the CG part (Likely: early subtitle text image not loaded; ending text images on disc are Japanese). Checked equal in both regions, so not the cause: prop file loader `0x8009278C` (BUST2.BIN 246/212), per-character prop table (`0x80056910` US / `0x80055318` JP), function tables, host action handler `0x801D5370`. Next step asked of Dylan: a **JP save state** as Heat just before the last stage ends.
- Testing gotchas: `0x800925F0+` holds stage code during gameplay, so set ending breakpoints only after the ending starts; breakpoint `0x80092708` (right after set-up) was Dylan's test point.

### 6.2 Stages and textures
- Stages are numbers 0-12, mapped to BUST2.BIN entries by the u16 `StageTable` at USA `0x80056958`, read in `SceneLoader` (`0x80033324`, at `0x800341ac`-`0x800341c0`); current stage byte `0x8008A308` (Likely). Confirmed static.
- Stage number = character number before a match (Pander = 6); hidden characters 12-17 borrow stages 5, 2, 10, 7, 4, 8. Stage 6 ignores StageTable and picks 238/239/240 at random (list at `0x80056974`, rand %3). Confirmed runtime: breakpoint at `0x80034198` gave a0 = 0xEE (238) after the load delay.
- Dylan's by-eye map (Likely): 231 Bi-O, 232 Capoeira, 233 Comet, 234 Heat, 235 Hiro, 236 Kelly, 237 Kitty-N, 238-240 Pander, 241 Robo-Z, 242 Shorty, 243 Strike, 244 Tsutomu, 245 credits stage. Kelly = stage 4 = entry 236 (Confirmed).
- 238/239/240 differ only in 5 of 8 textures (photo collages); the dome model uses only the cyan texture. Pander's TV room and psychedelic section are the same stage (Confirmed by Dylan plus breakpoint). Photos load at VRAM x 576-895, y 0-255 (Confirmed in VRAM view); each 256×256 texture holds four 128×128 photos with their own palettes (Likely). How the stage code picks the TV photo is **Unknown**; the planned approach is to search RAM for the photo's CLUT ID (`y*64 + x/16`; the woman's palettes are at x 976, y 48-51). The thread stopped at explaining CLUTs.
- All textures exported (tools/bag2textures.py; 38 earlier "failures" were palette-only TIMs). Preview: `notes/pander_stage_textures_238-240.png`.

### 6.3 CE identity and unlocks (Confirmed on a throwaway copy, `C:\BAG2_build\idtest`)
- Renaming the boot exe to `BAGC_011.59` (and SYSTEM.CNF) gives DuckStation serial **BAGC-01159** with its own cheats, card and states; boots through the full BIOS logo. Lost: DuckStation DB's "Force full true color" for SLUS-01159 (note in README).
- Save name `bu00:BASLUS-01159` at exe `0x80052848` → `bu00:BABAGC-01159` (same length). Save title gets "　ＣＥ" at `0x80052860` (64 bytes of room). Unknown serials take their name from the files, so ship `Bust a Groove 2 CE.cue/.bin`.
- Default save block at exe `0x8004F650` ("BUST_A_GROOVE_2"). Unlocks are `0x8004F667`-`0x8004F680` = 01 ×26 (8 select characters + 18 Dance View dancers). `0x8004F662`=0x7F is on fresh saves too (probably volume, not an unlock). `0x8004F665`=0x10 is **Likely** auto-save (Dylan wants it on by default; needs one toggle test). Dylan's 100% block is byte-identical to the test defaults.
- On a 100% save, 6 of 8 hidden characters still show "?" portraits (only Robo-Z and Pander have icons). Retail behaviour; possible CE improvement. CE test matched. Picking a "?" character in CE not yet tried.
- The game auto-loads its save at boot (Confirmed by Dylan).
- `ce_identity.patch`, `unlock_all_defaults.patch` and build.py rename support were **planned, awaiting Dylan's go-ahead on a decision card**. They are not in the shared `patches/` folder; whether drafts exist on the PC is Unknown.

### 6.4 Game state machine, Dance View and the debug menu
- State table at exe `0x8004F778` (US; JP `0x8004E400`), word-indexed init/update pairs; current state `0x8005E7B4`. Loader state 0x21 (`0x8002A798`) loads overlay mode byte `0x80060CC4`, then switches to state word `0x80060CC0`. Flow overlay sets next state `0x80060A44` / mode `0x80060A48`. Game type halfword `0x8005E6A4` (title menu sets 1-4; 4 = Dance View; 5 = ending). Pad `0x8005FD60 + 8*player` (byte `0x8005FBB8`), +2 = pressed buttons. Title screen = state 7. Ending = mode 3, state 0x1A. Overlay mode table at `0x80052CBC`.
- **Dance View** (overlay mode 1 = US BUST2.BIN entry 6, JP 8; states 24/25, init `0x800354EC`, update `0x80034FC8`) is a **normal unlockable mode**, not hidden. Char select (entry 5) stores next state 0x18 / mode 1 at `0x80090BBC`-`0x80090BF8` when game type is 4.
- **State-jump recipe (Confirmed live):** write `0x8005E6A4`=4 first (else NULL pack pointer `0x8008A2F0` crash at `0x800327E4`), then byte `0x80060CC4`=1, word `0x80060CC0`=0x18, word `0x8005E7B4`=0x21. Cheat (Select+L1+R1 on title): `notes/viewer_cheat.txt` (not in any .cht; its header still says "Hidden", which is wrong). One entry failed after ~1 min idle on the title (BIOS SystemError from `0x8002CDBC`, cause Unknown). Same recipe should open any state, e.g. the ending.
- JP-only BUST2.BIN entries 3 (render helpers at `0x8008E780`) and 6 (disc-lid error screen) are not debug code. Unreferenced helper in US entry 5 at `0x8008FBA8` (fade then go to state/mode/next): possibly a debug remnant, Likely.
- **May 25, 2000 prototype** (near-final review build; copies in `C:\Bust a Groove 2 CE\extracted\PROTO\`): no debug menu (Confirmed). Same exe size and BUST2.BIN layout; save signature "BUST_A_MOVE_2"; ○ to confirm; ~14 small prompt-drawing changes.
- **Decision:** build a brand-new CE debug menu (section 7). Plan and design sketch: `notes/debug_menu_research_plan.md`. Draft items: open any character's ending, stage select, Dance View, sound test, unlock toggles; later the JP/EN audio switch. Combo proposed: Select+L1+R1 (Dylan didn't confirm). Code would live in the exe dead-code pool (measure what's left after the XA tables). PsyQ debug-font symbols are stripped, so find FntPrint by signature or use the game's own font.

### 6.5 Archives, models, animation (from the original project; details in docs)
- BUST2.BIN = "DF2_" archive, 501 entries, offsets and sizes only, no names. Nested DFS_ archives, BPE_ compression, DBI_ code overlays (104), 801 TIMs. Full map: `knowledge/claude/BUST2_BIN.md`. Exe, XA, `STR\BUST2_OP.STR` and `DUMMY.BIN` are separate disc files.
- Models are a custom format (not TMD), no magic, no extension; the original developer extension is **Unknown**. 219 model blocks; 105 .glb exported with animations, hand swaps, decals and correct colour space. Format: `knowledge/claude/MODEL_FORMAT.md`. Character numbers follow theme order (0 Heat 129, 1 Strike 143, 2 Comet 127, 3 Tsutomu 145, 4 Kelly 133, 5 Shorty 141, 6 Pander 137, 7 Kitty-N 135, 8 Hiro 131, 9 Bi-O 123, 10 Capoeira 125, 11 Robo-Z 139; Likely). Hidden characters 12-17.
- Function map USA↔JPN: 640 matches (funcmatch.py → `notes/funcmap_USA_JPN.csv` on the PC).
- Interview book translation check (original-project chat "Interview translations"): dances were motion-captured in 8- and 16-beat units before the songs existed (test idea for the animation playback-rate question); a whistle tune for Tsutomu was cut over copyright; Chichi & Sally's body changes when hit by Capoeira's beam; player feedback from BAG1 (zombie, autosave, per-character commands) fed into BAG2. Staff: Watanabe Yasuhito, Yada Tsunenari, Kanai Takeshi (director), Nagae Katsuhiro (chief designer). The book's title/publisher was asked but never given.
- Original-project chat "Untranslated developer tidbits": of three guidebooks, the official Bust A Move 2 Dance Tengoku MIX guide is the best bet for ending text, staff interviews and unlock conditions (reasoning only).

### 6.6 Regional differences
See `knowledge/claude/REGIONAL_DIFFERENCES.md`. Key ones: US XA tables trimmed to 4 files / 32 tracks; US ending set-up hard-coded; US ending update drops slots 6-8; JP BUST2.BIN has 2 extra entries (3 and 6), so later entries shift by 2; ending text images on the US disc are Japanese.

---

## 7. Decisions and corrections

Decisions (Dylan):
- 2026-10-14: ending audio uses the **Japanese-style tables** in never-called exe code, not an ending-only hook. Dylan wanted to mirror the JP design and plans more JP-only content; that dead-code space is the pool for it.
- 2026-10-15: **CE is its own game**: own ID, own save, own memory card, everything unlocked by default (as is convention for enhanced versions), auto-save on by default.
- 2026-10-15: **CE gets a brand-new debug menu** overlaid on the title screen, opened by a button combo. References: Dance Summit 2001's surviving debug menus (sound debug from Option > Sound, level editor, model/animation viewer; GameShark `202770A0 xxxxxxxx` swaps a title-menu handler) and the May 2000 prototype (which turned out to have none).
- Future direction: BAG1 characters replace hidden characters rather than adding slots (2026-10-12).

Corrections already made (don't repeat these mistakes):
- Dance View is a normal unlockable, not hidden or orphaned.
- The "8 ? portraits" count was wrong: it's 6 on a 100% save.
- `0x8004F662`=0x7F is not an unlock.
- The `tools\duckstation-windows-x64-release` copy *is* the MCP build (a string search missed it).
- The "models are encrypted" claim was false; they're a plain custom format.
- The ending XA cheat originally used `80` (16-bit) lines; fixed to `90`.

---

## 8. Open questions and next steps

Waiting on Dylan:
- Go-ahead for the CE identity + unlock patches and build.py rename support (decision card: "Yes, all" recommended).
- Debug menu combo (Select+L1+R1 proposed) and first items.
- A JP save state as Heat just before the last stage ends (for the missing cake, fire and smoke).
- Whether to add tim2png.py and bust2inv.py to the repo; the interview book's title.
- Chores in ASSIGNMENTS.md (C1 MD5 of the USA .bin, C2 no-patch build boot test, C4 naming dancers 131-157, C5 animation speed, C6 Models Resource check).

Technical next steps:
- Debug menu milestone 1: combo on the title opens a box with a cursor.
- Test the full CE build from boot (no cheats, no old states) with all three ending patches; test other characters' endings.
- Toggle-test `0x8004F665` for auto-save; try selecting a "?" character on CE.
- Find the missing ending effects and fix early subtitles (text, redrawn English images or JP: Dylan's call).
- How Pander's TV picks its photo (CLUT ID search).
- JP/EN theme option: Session 2 plan (`knowledge/claude/SESSION_2_PLAN.md`, answer key `ANSWER_KEY_SESSION_2.md`), then Session 3 (`SESSION_3_PLAN.md`).
- Other open items in PROGRESS.md: how an XA track is first started, animation playback rate, overlay load address `0x8008F6C0` (Likely), stage animation blocks (probably camera paths), idle-title SystemError after the viewer cheat.

---

## 9. Thread-by-thread summary

| Thread | Dates | State | What happened |
|---|---|---|---|
| BIN archives and model files | 10-13 | done | Explained BUST2.BIN vs the disc .bin; models have no names or extension (original extension Unknown). |
| Download REA tool | 10-14 | parked | Installed REA 6.4.0 in a cloud workspace; REA needs MIPS ELF, not PS-X EXE. Unanswered question about an ELF-wrapper test. |
| Download GhidraMCP | 10-14 | done | Built GhidraMCP 2.0.0 for Ghidra 12.1.4; files in `tools/GhidraMCP/`. |
| Install and connect REA | 10-14 | done | On the PC: REA not installed; GhidraMCP and DuckStation MCP connected (section 3). |
| Stage names and textures | 10-14 | parked mid-lesson | Stage table, Pander's stage, texture export, VRAM and CLUT teaching (6.2). Last question to Dylan: what colour is pixel value 15 if palette entry 15 is white. |
| PS1 architecture diagram | 10-14 | resolved | Published artifact "PS1 Architecture Map" (https://claude.ai/artifact/DjJeaeQi4G4LcvX2Ph3htL); source `knowledge/claude/PS1_ARCHITECTURE.html`, linked from LEARNING.md §8. Second screen buffer y=256 is a labelled guess. |
| Restore US ending cutscenes | 10-14 to 10-15 | waiting on Dylan | Ending restoration (6.1), then CE identity (6.3), Dance View and debug menu R&D (6.4), prototype check. Open decision cards for identity/unlock patches. |
| GitHub repo for CE | 10-15 | done | Repo created and seeded (section 4). |
| Context export | 10-16 | this file | |

Original claude.ai project (before 2026-10-13), readable from the original-project tools: chats "Bust a Groove 2 reverse engineering", "Learning assignments tracking", "Ending cutscene pointer restoration", "Untranslated developer tidbits", "Interview translations", "Bust a Groove model extraction", plus three Cowork tasks. Their results are in the knowledge/claude docs and 6.5.

---

## 10. File map of the shared folder (`/mnt/project-files/`)

| Path | What it is |
|---|---|
| `UPGRADE-NOTES.md` | What came over when the classic project was upgraded on 2026-10-13. |
| `knowledge/claude/RESEARCH.md` | Verified findings: exe layout, tables, functions, formats, tools list. |
| `knowledge/claude/PROGRESS.md` | Done work, current goals, future goals, open questions. Last updated 2026-10-14 (the endings and identity work after that is in ENDINGS.md, memory and this file). |
| `knowledge/claude/LEARNING.md` | Dylan's glossary and study notes (files, disc, CPU, Ghidra, 3D, animation). Keep updated. |
| `knowledge/claude/REGIONAL_DIFFERENCES.md` | Confirmed US/JP differences. |
| `knowledge/claude/ENDINGS.md` | Ending restoration: cause, scripts, music lists, audio code map, free memory, status §9. |
| `knowledge/claude/BUST2_BIN.md` | BUST2.BIN format and full entry map, stages, tools. |
| `knowledge/claude/MODEL_FORMAT.md` | 3D model and animation format, exporter notes. |
| `knowledge/claude/XA_AUDIO_MAP.md` | XA channel map by region. |
| `knowledge/claude/ASSIGNMENTS.md` | Dylan's skill stages, assignments A1-A10, Track R, chores C1-C6, review log. |
| `knowledge/claude/STUDY_GUIDE.md` | Short Ghidra / PS1 cheat sheet. |
| `knowledge/claude/SESSION_2_PLAN.md`, `SESSION_3_PLAN.md` | Guided session plans (theme selection; DuckStation). |
| `knowledge/claude/ANSWER_KEY_SESSION_2.md`, `ANSWER_KEY_STAGES.md` | Spoiler answer keys; don't show Dylan before they answer. |
| `knowledge/claude/PS1_ARCHITECTURE.html` | Source of the PS1 architecture diagram artifact. |
| `notes/debug_menu_research_plan.md` | Debug menu plan, state machine findings, Dance View correction, prototype results. |
| `notes/ending_poke_table.md` | Per-character pointer bytes for the manual RAM poke. |
| `notes/ending_cheat.txt` | DuckStation cheat: ending script choice (= ending_pointers.patch). |
| `notes/ending_host_cheat.txt` | Cheat v2: host actions/sounds loop (= ending_host_events.patch). |
| `notes/ending_xa_cheat.txt` | Cheat for old save states: XA tables + 28 positions. Crashes the BIOS logo if on at boot. |
| `notes/viewer_cheat.txt` | Select+L1+R1 jump into Dance View (header wrongly says "Hidden"). |
| `notes/pander_stage_textures_238-240.png` | Preview of Pander's stage textures (ripped art; keep out of git). |
| `patches/ending_pointers.patch`, `ending_xa_tables.patch`, `ending_host_events.patch` | The three ending patches in build.py format. |
| `tools/scripts/bag2textures.py` | Texture exporter (needs tim2png.py and bust2inv.py from the PC). `__pycache__/` holds a stray bust2inv .pyc. |
| `tools/GhidraMCP/` | GhidraMCP 2.0.0 extension zip for Ghidra 12.1.4 and the Python bridge wheel. |
| `uploads/hearth/` | 17 PNG screenshots Dylan attached (Ghidra, DuckStation debugger/memory/VRAM, the Dancing Heroes freeze, Pander's TV). Named by ID, no extension. |
| `export/CONTEXT_EXPORT.md` | This file. |

Files only on Dylan's PC that matter: all Python tools, `notes/funcmap_USA_JPN.csv` and `notes/endings_report.txt` (named in PROGRESS.md but not in the shared folder, so Likely on the PC), the extracted discs (`extracted\USA`, `JPN`, `PROTO`), `BAG2_decoded\`, the build output and DuckStation data.
