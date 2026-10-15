# Bust a Groove 2 CE

Community Edition of *Bust a Groove 2* (PlayStation, 2000). The goal is to restore region-exclusive content, move features between the Japanese and US releases, fix bugs and add quality-of-life improvements, while keeping the game compatible with real hardware where feasible.

Base version: **USA (SLUS-01159)**. The Japanese release (*Bust A Move 2: Dance Tengoku Mix*) is used for comparison and porting.

## No game data in this repository

This repo holds only our own work: patch definitions, scripts and research notes. Disc images, executables, extracted files, saves and ripped assets are copyrighted and must never be committed (see `.gitignore`). To use anything here you need your own legally obtained copy of the game.

## Layout

| Path | What it is |
| --- | --- |
| `patches/` | Byte patches (`@offset: old -> new`), each with a header naming region, file, purpose and how it was tested |
| `notes/` | Working notes: emulator cheat codes, poke tables, research plans |
| `tools/scripts/` | Python helpers (e.g. `bag2textures.py`, TIM export from BUST2.BIN) |
| `docs/` | Research and learning docs: `RESEARCH.md`, `PROGRESS.md`, `REGIONAL_DIFFERENCES.md`, `LEARNING.md`, file-format notes |

## Tooling

- Ghidra with the GhidraMCP plugin, for static analysis of the PS-X EXE
- DuckStation (MCP-enabled build) for live debugging, watchpoints and memory reads

## Status

See `docs/PROGRESS.md`. Current work: restoring the US ending cutscenes (Japanese-style XA audio tables) and a new CE debug menu on the title screen.
