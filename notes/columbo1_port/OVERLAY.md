# Columbo (1G): BAG1 Columbo's overlay and its C port (2026-11-25)

C: `decomp/columbo1/overlay/columbo1_overlay.c` (his entries, NEW CE), the shared candy C
`decomp/shorty1/overlay/shorty1_attack.c` compiled with `-DPORT_COLUMBO1`, and `decomp/shorty1/overlay/columbo_map.h`
(BAG1 Columbo's node map, moved out of `shorty1_overlay.c` unchanged so both ports use it). Tool:
`tools/columbo1_overlay.py` (`install(dbi, base)`, `compile_side`, `link_side`, `audit_dead_range`, `retail_dbi`).
Tests: `tools/test_columbo1_overlay.py` (31, pass). Listings: `research/pet_a1.lst` (BAG1 USA, base 801DA778),
`overlay/bag2_columbo_p1.lst` (BAG2 Columbo row 113, base 801CC510). Nothing here has run in the emulator.

Labels: **Confirmed** = read in the bytes of both games (each one is a test); **Likely** = strong evidence, not seen
running.

## 1. Files and layout (Confirmed)

| | BAG1 USA `PLAYER1E/P_PET_A1.DFS` child 3 | BAG2 Columbo rows 113 / 114 (185 / 186 identical) |
|---|---|---|
| body / bss | 5748 / 1050 (0x1674 / 0x41A) | 9288 / 173 (0x2448 / 0xAD) |
| P1 / P2 base | 801DA778 / 801DDF94 (`P_PET_B1`, voted from its jal targets: 10 of 10) | 801CC510 / 801D3B64 |
| +0x0 | a word (0x16) | a word (0x15), kept |

BAG2 Columbo's body: code +0x4..+0x1784 (his Setup's `jr ra` is +0x177C; no data inside), command lists
+0x1784..+0x20D0, their pointer tables +0x20D0..+0x2448.

**Command-list region (kept, for the assets side):** `bag1_commands.repack(body, base, 12, side, ...)` rewrites
**+0x1784..+0x20D0** (lists) and the six pointer tables **+0x20D0, +0x217C, +0x21F8, +0x22A4, +0x2320, +0x23CC**
(each 43 or 31 words, ending +0x2448), both sides; CommandTableShort/Long rows of id 12 point at exactly those six.
Tested before and after `install()` (`test_template_command_lists_repack`).

Per-id BAG1 facts (USA SCUS_942.63): actor scale 800558FC[12] = **34**; victim 80054E78[12] = **(202, 1)**; winner
voice 80054E3C[12] = 0x1C03. His clips (P_PET_A2 child 1) send only attack event 1 (clip 63); no hand codes.

## 2. BAG1 routine map (Confirmed: disassembly + `test_columbo1_overlay`)

| BAG1 (USA P1) | reached from | what | C |
|---|---|---|---|
| 801DA77C | table 80057EC4[12] | node map = BAG1 Shorty's file's Columbo map 801DA9F0, byte-identical | `columbo1_node_map` (+ `columbo_map.h`) |
| 801DA828 | table 800593B4[12] | hand: 0, 0x65..0x67 = Shorty's face place B | `columbo1_hand` |
| 801DAA1C | table 80059424[12] | attack event (= Shorty 801DB00C) | `columbo1_attack` -> shared `wave_start` |
| 801DAB7C..801DBB00 | jal / static tables 801DBDC8/D4/DC/E4 | wave, candies, sprite: Shorty's 801DB16C..801DC0F0 | shared (`shorty1_attack.c`) |
| 801DBB00 | jal | his one blink, codes 101 + phase (= Shorty's blink A, 801DC0F0) | shared `shorty1_blink` (place 0) |
| 801DBC04 | table 80055924[12] | frame: one blink per frame step, then the waves | `columbo1_frame` -> shared |
| 801DBD64 | table 80057F34[12] | init: hand 0, blink -1, running/current 0, waves off | `columbo1_init` -> shared reset |

**Attack and helpers, word for word** (`test_bag1_attack_is_shortys`): his 801DAA1C..801DBB00 against her
801DB00C..801DC0F0 (1081 words): every differing word is a relocated overlay reference (j/jal + 0x5F0, lui 801D/801E,
address low halves mapped one-to-one) or one of three known differences:
- texture record `lw +0x30` (id 12) vs her `+0x14` (id 5), 12 sites: the C indexes `g_tex_slots[side][slot]`;
- landing sound **0x1C06** vs her 0x1507, 7 sites -> **0x2E06** (his bank 0x1Cxx -> 0x2Exx);
- **sprite size 0xA0** vs her 0x100 (801DB18C / 801DB94C / 801DBAA8, the size argument of the projected sprite
  80036AE8). The 2026-11-25 masked comparison (`research/cmp_shorty.py`, immediates masked) reported "identical" and
  missed this one: **his candies are drawn at 0xA0/0x100 of her size** (`CANDY_SCALE` 0xA0 in his build).
His overlay calls Sfx_Play 4 times (hers 5: her Columbo jump's 0x1504) and Sfx_PlayOnVoice twice.

**Hand 801DA828:** code 0 copies frame 0 (record 1 x +0x2A) to record 0 (+0x31, +0x80) unconditionally; 101 / 102 / 103
copy +0x2A / +0x30 / +0x36 unless that frame is shown (byte 801DBDEC). Shorty's code 0 writes place B at +0x32; his
writes +0x31 (reproduced: `FACE_B_FORCE_X`). His textures are hers (P_PET_A1 children 4/5 = P_SYOWA1 4/5), so place B
is the same VRAM rectangle.

## 3. One implementation: the PORT_COLUMBO1 build

`shorty1_attack.c` is compiled twice; `-DPORT_COLUMBO1` selects only these (each value is read back from the
preprocessor and from the BAG1 bytes by `test_variant_macros_are_bag1s`):

| macro | Shorty (1G) (default) | Columbo (1G) | BAG1 evidence |
|---|---|---|---|
| `BAG1_SHORTY_SCALE` (len/unlen) | 122 | **34** | 800558FC[5] / [12] |
| `SFX_LAND` | 0x2907 | **0x2E06** | 0x1507 / 0x1C06 |
| `SFX_JUMP` | 0x2904 | (none) | no Columbo jump in his file |
| `CANDY_SCALE` | 0x100 | **0xA0** | 801DB77C / 801DB18C |
| `FACE_B_FORCE_X` | 0x32 | **0x31** | 801DAEA4 / 801DA9F4 |
| `BLINKS` | 2 | **1** | 801DCFA8 / 801DBC04 |

Without the macro, the Columbo second-actor code (`columbo()`, `shorty1_columbo_release`, `columbo_jump`), the second
blink and place A of `shorty1_face` compile away (`if (place || BLINKS == 1)`); the header maps the five shared entries
to `columbo1_*` names. **Shorty (1G)'s bytes are unchanged:** `test_shorty1_bytes_unchanged` builds her overlay from her
sources at 2b33eb3 and from the current ones with `shorty1_overlay.link_side` and compares every block, both sides
(equal; also checked by hand before/after each edit: sha of all blocks e63e729d1cf4b9d3 both times).
`test_shorty1_overlay` still passes (31).

Parry reflect: inherited from the shared C (`port_reflect.h`: armed at the attack event, `port_result` once per frame,
a reflected wave rains on Columbo at the native arrival time); `test_port_reflect` scans his compiled side (one
`attack_state == 2` test, one g_JudgeTick read).

## 4. BAG2 placement (tools/columbo1_overlay.py; both sides identical)

| block | offset | bytes / room | contents | reached from |
|---|---|---|---|---|
| effect | +0x4 | 4407 / 4408 | sprite, candy_bounce, candy_fall, effect_frame, wave_update, candy_spawn, wave_start, candy_sprite, face, colours | the routines |
| columbo1_node_map | +0x113C | 180 / 180 | node map, effect_attack | CharOverlay_Init |
| columbo1_hand | +0x11F0 | 860 / 860 | hand, candy_next, blink, wave_draw_paused, clip_aliases, land_sound, candy_paint, candy_draw | CharOverlay_Event |
| columbo1_attack (`j`) | +0x154C | 316 / 332 | + effect_reset, candy_fade, len, unlen, quot | CharOverlay_HandlerC |
| HandlerA (BAG2 Columbo's `jr ra`) | +0x1698 | kept | | CharOverlay_HandlerA |
| columbo1_frame (`j`) | +0x16A0 | 122 / 168 | + voice_is_land, measure, the clip alias table | CharOverlay_HandlerB |
| columbo1_init (`j`) | +0x1748 | 8 / 60 | | CharOverlay_Setup |
| state (bss, NOLOAD) | +0x2448..+0x2868 | 1056 | `S` (candies, waves, face, blinks, reflect pair) | |

- **DEAD** = +0x4..+0x1698 and +0x16A0..+0x1784 (BAG2 Columbo's code), 6008 bytes; used 5893 (**115 free**). The
  sha256-guarded audit (P1 85a5c04d08372471, P2 3265d1120f83a81a) finds no reference into it or into his bss from
  outside it (56 inside; 80 / 79 bss references, all from dead code). `compile_side` returns both ranges whole
  (zeros between blocks). Kept: +0x0..+0x4, HandlerA, the command region +0x1784..+0x2448.
- **Packing** (deviation from Shorty (1G)'s single effect block): BAG2 Columbo's entry points split his small code
  range, so `plan()` puts each entry first in its block and packs every other function / constant section first fit,
  largest first, into the effect block and the rooms after the entries. Deterministic; `link_side` re-checks rooms,
  overlap, DEAD, entry addresses and MIPS-I load-delay / HI-LO hazards (none).
- **State in the bss** (Strike (BAG1)'s rule, not Shorty (1G)'s in-image data, which does not fit): `S` is all zeros
  (checked), the DBI loader 8001F7E0 zeroes header.bss at every load, so `install()` raises the header's bss
  **173 -> 1056**; body size unchanged; body + bss = 0x2868 < 0x7654.
- **Executable access** (Confirmed): every exe j/jal into the windows is one of `test_pinky_overlay.EXE_DIRECT_CALLS`,
  each gated on a BAG2 id < 19 (his slot is 25/26). The id-12 ones (8002C0D4/E4 -> +0x4410, 800308D8/E8 -> +0x282C)
  are Shorty's file's companion entries, past BAG2 Columbo's body (and past his retail bss); +0x282C now lies inside
  the state, unreachable for his slot (no `template_branches`, no companion) as it was for BAG2 Columbo's own
  overlay. The only absolute exe data reads into the windows are Capoeira's +0x3EA7/+0x3EA8 (id 10), past the state.
  No direct-call stubs are needed.

If the shared C grows past the 115 free bytes, `plan()` raises with the free bytes per block. Options then (not
done): (a) grow the DBI_ body inside the 0x7654 window: append an effect block at +0x2448 after the command tables
(they stay where the exe points), move the state behind it and raise the header's size and bss (disc cost: the added
bytes in rows 640/641/643/644); (b) shrink the shared C for both builds (would change Shorty (1G)'s bytes: a separate,
tested change).

## 5. Deviations from BAG1

- Inherited from Shorty (1G)'s C (notes/shorty1_port/OVERLAY.md s5): candies simulated in BAG1 units through his
  scale (len/unlen with 34: **Likely**, his BAG2 base scale against BAG1's 34); voice indexes past BAG2's 14 slots
  read as "not this sound"; divisions by 0 give 0; no opponent object: candies fall over him.
- NEW CE: parry reflect (above); his clip aliasing in the node map (every port).
- The candies use texture record 1 of his slot (`g_tex_slots[side][25/26]`, copied from template 12 and filled with
  his TIMs = Shorty's): **Likely** (assets side).
- His state byte for the shown face frame is `S.face[1]` (BAG1 801DBDEC); `columbo_t` stays in the struct, unused.

## 6. Open (runtime)

- Not seen: the candies' size (0xA0) and height against a BAG1 run, the blink on his converted TIMs, the landing
  sound on his renumbered bank (0x2E06 must exist in his SEDT, assets side), the raised bss on hardware.
