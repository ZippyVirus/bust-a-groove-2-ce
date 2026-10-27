# Bust a Groove 2 CE

**Bust a Groove 2 CE (Community Edition)** is a fan enhancement of *Bust a Groove 2* (PlayStation, 2000). It restores content the US release cut, brings Japanese-only features to the US version, fixes bugs and adds quality-of-life improvements. The original game's look and feel stay intact, and the mod stays compatible with real PlayStation hardware where feasible.

Base version: **USA (SLUS-01159)**. The Japanese release (*Bust A Move 2: Dance Tengoku Mix*, SLPM-86219) is the reference for comparison and porting.

The project is also a hands-on course in reverse engineering: MIPS assembly, PS1 architecture, Ghidra and emulator debugging. The learning notes in `docs/` are part of the work.

## No game data in this repository

This repo holds only our own work: patch definitions, scripts and research notes. Disc images, executables, extracted files, saves and ripped assets are copyrighted and must never be committed (see `.gitignore`). To use anything here you need your own legally obtained copy of the game.

## Goals

- **Restore the character endings.** The US release replaced every character's ending with a generic "credits only" ending, but the scripts, audio, models and images are all still on the US disc.
- **Japanese / English theme option.** A setting to switch character themes between the Japanese originals and the US re-recordings. Both are already on the US disc.
- **CE identity.** CE runs as its own game, with its own serial, save file and emulator settings, and starts with everything unlocked.
- **CE debug menu.** A new menu on the title screen, opened with a button combo, to jump to any character's ending, stage or mode.
- **Later:** replace the alternate costumes, swap BAG2's hidden characters for Bust a Groove 1 characters (models, animations, music), test custom dances, merge the song lists of both regions, and give the six "?" hidden characters real select portraits.

## Work so far

Status tags follow the project's convention: **Confirmed** (verified), **Likely**, **Unknown**.

### Groundwork
- Both regional discs extracted and compared. The US and JP executables differ in link order, so we never port by address; a function map pairs 640 functions between them.
- The `BUST2.BIN` archive is fully opened: nested archives, the game's BPE compression, 104 code overlays and 801 TIM textures.
- Every XA audio channel on both discs is mapped and identified by ear.
- A reproducible build pipeline applies text patch files to working copies and rebuilds the disc. Original images are never modified.

### Assets decoded (US)
- **3D models:** the custom model format was read from the game's own loader and renderer code, and is not encrypted as once assumed. All 105 models (36 character costumes, 15 stages, 23 ending-show sets) export to glTF, verified against the game's data.
- **Animations:** all 97-115 dance clips per character decode exactly. Hand and prop swaps were recovered by emulating each character's overlay code.
- **Textures:** all textures export to PNG.

### Endings: the main feature so far
- Found how the US build skips the endings. The ending set-up code hard-codes the "no ending" scripts, while the per-character script tables sit unreferenced in the overlay. **Confirmed**
- Three patches restore them:
  - `ending_pointers.patch` makes the set-up read the per-character scripts again.
  - `ending_xa_tables.patch` adds Japanese-style tables for 28 XA files and 224 tracks. US-only space was too tight, so the tables go into executable library code that never runs (0 hits in a runtime check).
  - `ending_host_events.patch` re-adds the dropped event loop that drives the host's actions and sounds.
- Tested in DuckStation with Heat: the ending cutscene plays with audio and the host's mouth movements, then the credits, then a return to the title.
- Still open: the cake model and its sound, the fire and smoke effects, and subtitles that are garbled until the CG part.

### CE identity and unlocks
- Renaming the executable gives CE its own serial (BAGC-01159), its own save file and its own emulator settings, and it boots through the full BIOS logo. **Confirmed** live.
- The new-save default block was compared byte for byte against a 100% save, and the unlock-all patch is ready. **Confirmed**

### Debug menu research
- Neither disc nor the May 25, 2000 prototype contains a leftover debug menu, so CE's menu will be new.
- A state-jump recipe that can enter any game state from the title screen was found and tested live.

## Layout

| Path | What it is |
| --- | --- |
| `patches/` | Byte patches (`@offset: old -> new`), each with a header giving the region, file, purpose and how it was tested |
| `notes/` | Working notes: emulator cheat codes, poke tables, research plans, debug-menu and ending handoffs |
| `tools/` | Python helpers: build (`ce_build.py`, `build.py`), BUST2.BIN, model, texture and audio exporters, DuckStation MCP client (see `tools/README.md`) |
| `docs/` | `RESEARCH.md` (verified findings), `PROGRESS.md` (status), `REGIONAL_DIFFERENCES.md`, `ENDINGS.md`, `MODEL_FORMAT.md`, `LEARNING.md` and the other study notes |

## Tooling

- Ghidra 12 with the GhidraMCP plugin, for static analysis of the PS-X EXE and overlays
- DuckStation with an MCP-enabled build, for live debugging, watchpoints and memory reads
- mkpsxiso / dumpsxiso for extracting and rebuilding the disc
- Python 3 (Pillow and numpy for the texture and model exporters)
- Decomp context packs (`tools/context_pack.py`, output in `notes/context_packs/`): per-function listing, callers, callees, globals and note mentions for any LLM or person decompiling. The earlier local-model (Qwen) draft queue is retired; see `docs/LOCAL_LLM.md`

Every finding is tagged Confirmed, Likely or Unknown in `docs/RESEARCH.md`. Our modifications are kept separate from what the original game does.
