# Heat (BAG1) port log (native id 23, BAG2 Heat template) and 1st Groove labels

Started 2026-11-02 (Claude, primary checkout, branch `gaso-port`, not committed). Labels: **Confirmed**
(checked), **Likely**, **Unknown**. Shared rules: docs/PORTING_BAG1.md section "BAG1 version of a BAG2
character". Overlay and stage details: `OVERLAY.md`, `STAGE.md` in this folder.

## User decisions (2026-11-02)

- Port BAG1 Heat (both costumes) and his BAG1 stage; BAG2 Heat stays intact.
- Select order in Heat's family: 01/02 BAG2 Heat, 03/04 BAG1 Heat (costumes 1/2).
- Internally a native id (23), template BAG2 Heat (id 0); not extra costumes of id 0.
- Song: USA version. Stage preview: the user's 500x320 picture (`tools/assets/heat1/stage_preview.png`).
- Stage order: BAG1 Heat's stage immediately after BAG2 Heat's in the ring.
- Subtitle text "1st Groove" (replaces FIRST GROOVE), from origin metadata only, never baked into art.

## Environment

- Task DuckStation: portable copy in the session scratchpad (`.../scratchpad/ds_heat1`), PID 49820,
  MCP http://127.0.0.1:2351/mcp, private copy of the completed card (live card untouched). The shared
  2346 instance was never used.
- Test image: `BAG2_build/tests/heat1` (`ce_build.py build --experiment community --out ...`).
- Studio: canonical BAG2CE_Studio (8080), one transaction under the Ghidra lock
  (`notes/heat1_port/studio_import.py`: heat1_studio --apply, ce_c sync, export).
- Another client was editing widescreen/rivals files in the same checkout at the same time; none of
  their files were edited here.

## Layout

| Piece | Where |
|---|---|
| Archive rows | `native_tables.HEAT1_ROWS`: tex 214/216, model 220, alt tex 222/224, alt model 226, Fever 228, stage 230 (P2 costume-2 model copies, aliased) |
| Assets | `decomp/heat1/assets/*.c` (C, round-trip checked), `tools/heat1_assets.py`, exporter `tools/heat1_asset_export.py` |
| Overlay | `decomp/heat1/overlay/*.c`, `tools/heat1_overlay.py` (BAG1 fire column attack, blink) |
| Stage | `tools/heat1_stage.py` (stage id 17, row 230), shared camera.c |
| Song | BAG1 USA `DANCEXA1.XA` ch 0 (2588 sectors) -> BUST2_04 ch 0 = XA track 24, 139 s |
| Tables | TEMPLATES 23 -> 0; WinnerVoice 0x2504; Fever row 228; HUD label record (0,249,62,7,1,0) with BAG2's retail HEAT label pixels; VS name inherited (HEAT) |
| Data area | ID_MAJOR_CAPACITY 24; VoiceGroup/CharDrawParam/FeverClipCount homes in the vacated LoadNameVoice slot |
| Added stage | list entry {0x91, 0x17, 230, 24, GasoValues, 4, call 0xA950} (shared values + own per-frame call) |
| Studio | `tools/heat1_studio.py`: ring slot 1 = stage 17, RANDOM 17, names/hosts 18, routes 19..23, duration |
| Select | `select_variants.json` Heat 03/04 (`identity: port`), `stages` origins + previews; package changes |
| Gate | `bag1_ports.json` entry; `test_heat1_port`, `test_heat1_stage`, `test_heat1_overlay` in the gate |

## Later decisions (2026-11-02)

- Only a BAG1 version of a BAG2 character has the 1st Groove label; BAG1-only characters do not.
- The label sits under the name's lettering (`LABEL_RAISE` 10, then 7: "much higher", then "slightly lower").
- L1/R1 uses the character-move transition. The Character Pool has one entry per identity and follows
  REPEAT RIVALS. BAG1's Fever Time, win and lose on every ported stage (`FEVER.md`).

## VS stage crash (fixed)

VS on his stage crashed at the loading screen: a call stack lives at 801EAD00..801EAEE0 during it, on top of
his camera C (first layout ended 801EADF4). The private copies, camera block and camera C now sit in the
gap before his body, so the package ends at 801E6944.
