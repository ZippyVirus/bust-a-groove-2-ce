# Reserved roster slots locked, 2026-10-24

Latest candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
BIN SHA256: `b08b6f68ae6a62b3d4ba91f7e323c515c8ddd9e5c1132b523eecbb3397b29a54`.

User requested the final four portraits stay locked even with a complete save.
CharacterSelect_LoadUnlocks now always clears bits 20..23, including stale bits
from a previous screen. Existing save-controlled retail characters and added
Frida/Hamm retain their existing behavior. IconGrid_Initialize applies the
retail locked tile to every locked object, including the final row, and its
existing link resolution prevents cursor entry. Dance View only populates
selectable bits 0..17, so it cannot re-enable these four slots.

Edited the enabled readable C functions in select_grid.c, then ran ce_c.py build
to import two guarded regions into Studio and export/build through ce_build.
Saved Character Select after the script transaction. Preserved baselines,
existing edits, extracted inputs and the persistent card. Published snapshot
was not changed. Shared porting guide documents the reserved slots policy.

Actual validation: cold-booted candidate over native DuckStation MCP and entered
normal ONE PLAYER. All eight save unlock flags were 1. Both unlock/select masks
were 0x000FFFFF, leaving final four bits clear. All four runtime portraits used
UV (44,168,44,28), the native locked tile. Ordinary controller Down twice from
each of objects 15,17,18,19 stayed at that object instead of entering the final
row. Visually inspected locked_final_row.png. Frida and Hamm were reachable.
No save states or RAM writes. Candidate left on select at 1x, no emulation
taints, original persistent card mounted and valid. Evidence: validation.json,
tools.json, locked_final_row.png. This turn did not repeat full matches or a
two-controller VS run; the changed common initialization supplies both cursors.
