# Workspace handoff: step 1 baseline (2026-10-22)

Recorded before any change for `CLAUDE_WORKSPACE_HANDOFF.md`. Use these hashes
to check preservation after the DEBUG/TWEAKS C integration.

## Live project

- GhidraMCP: one CodeBrowser on port 8080, project `BAG2CE_Studio`, current
  program `/CE Workspace/Title and Options` (pid 38344).
- 111 programs in the project: 7 top-level, 72 character, 15 stage, 12 ending
  hosts, 5 CE Frida additions. Open: Select Extension, Main Executable, Title
  and Options, Character Select, Game Flow.
- `workspace.json`: 111 components, coverage `dbi_blocks` 109, profile
  `experiments: [frida]`. All 111 baseline files match their `baseline_sha256`.
- Last project job (script, complete): C sync of 10 tables + 26 MIPS functions,
  export, then candidate build with the frida profile.

## Title and Options mapping

- One block, `Editable CE bytes`, 8008F6C0..8009DEA8 (59369 bytes, rwx,
  initialized). 85 functions.
- The compressed CE loader at 8009D7AC is inside this block (bytes begin
  `0a80073c fcdee724 0000e88c`).
- The unpacked payload at 8009DF00 is unmapped (`read_memory` reports a gap),
  as the handoff states. Build log: unpacked 2053 bytes; loader+packed
  1691 / 1789 bytes.

## Exported edits and C receipt

| Item | SHA256 |
|---|---|
| `patches/ghidra/edits.json` | `7111d0f3f3df961f41dc89cc13415fdf82b71a89b4dbd64d946bf2d55d3f26e0` |
| `BAG2_build/generated/c_source/applied.json` | `9b8c5057be9f3d71f8d71a49cbba3a3f8c449e3ad5f88f7c9b260e6801646ed5` |
| `BAG2_build/generated/c_source/live-edits.json` | `6bd2103ea1567cd2a60300beb4de13b1bceae9230494d9e1b2fa8c0bdf116725` |
| `BAG2_build/generated/ghidra/workspace.json` | `4f6b23ae98bb9b36304cdb5ce32fc77ec6d58f38fdccf270940dd209d6a8f2f1` |
| `patches/manifest.json` | `c8dd79d71ee2ae5417f8014883d8181f1ebe70557d122d734a55cfc134eedd28` |
| `tools/build_debug_menu.py` | `42bb2f2ffa817bba9e9a2c7b73ae939713b7cce190c18b0d12d84cda32efd348` |

Edit change counts by component: Main Executable 215, Title and Options 116,
Game Flow 1, Character Select 1235, Select Extension 118 (frida profile).

`applied.json`: 22 inputs, none changed since the last import; 28 function
regions (26 enabled functions plus helper/reservation regions). Its inputs are
identical to the candidate receipt's `c_source.inputs`.

Options sources at baseline:

| File | SHA256 |
|---|---|
| `ce_pages.c` | `3fe667648e00ba6ec1fbbed1233b0c4651f513142ac3e5ff00df16a703e38b1c` |
| `options_animation.c` | `cf6be60a6083b40643dff694b89919bc71ebc5f1880a24d5b598e8b4312540f7` |
| `options_draw.c` | `5dc81210fbbb826d5c43b0db5b96af5486c0f861602cf8e42f86bf0d5411ab09` |
| `options_input.c` | `b10dbcb683ed830f7d2d8ce50d1434ddfef73b8cca8f6d0349e2ea7d90d21018` |
| `options.h` | `8f90d196c58aa4e2876709dbebb90217404428600c1a5a7d699cfb838346caa6` |

## Candidate and published disc

| Item | SHA256 |
|---|---|
| candidate `BAG2CE_USA.bin` (614681088 bytes, 2026-10-22 11:15) | `44f9788e85e4c59b04c274c116f725b0a38293b3927727e5a0342eb691c49726` |
| candidate `BUILD.json` | `39480b5cf3e7959927ca9a8b42e74148772425167b7f51b779f8dfca9fa86802` |
| candidate `MANIFEST.txt` | `30e32ce226f5953310d19c066bbcbc11f20b11f0e9c5d83a1e4715a79213f78a` |
| published `BAG2_build/BAG2CE_USA.bin` | `3ead960ea8e944a799fcb2902ef99da4d85220a950e5a2dea8b8ab6bfa91cc8d` |

The candidate BIN matches the handoff. `BUILD.json` records the current
`edits.json` hash and experiments `[frida]`. `workspace.json`'s
`candidate_receipt` is the import-time snapshot (BIN `cf2e02f8...`), not the
current candidate. That is expected.

## Memory card and emulator

- `BAG2_build/memorycards/BAG2CE.mcd`:
  `d80b05369577b7238001419b00834ce5d74873559f1daee7f57f7e2fa2d06bd2`, the same
  as `card_before`/`card_after` in `options_runtime.json`.
- DuckStation: paused, candidate cue mounted, SLUS-01159, frame 2045, no taints.
  Shut it down before the next candidate build.

## Toolchain and tree

- Python 3.14.6 (project interpreter); `mipsel-none-elf-gcc` 12.3.0 present.
- HEAD `3ed751c`. 379 working-tree entries are modified or untracked from
  earlier work (including `edits.json` and the untracked `decomp/options/`).
  Preserve them; nothing was committed or reverted here.
