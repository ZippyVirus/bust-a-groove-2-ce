# Vanilla USA jammer: live check (2026-11-25)

Static map and readable source: [`STATIC_MAP.md`](STATIC_MAP.md), [`RUNTIME_CHECKS.md`](RUNTIME_CHECKS.md),
[`jammer_retail.c`](../../decomp/game_flow/readable/jammer_retail.c),
[`jammer_actor_retail.c`](../../decomp/main_executable/readable/jammer_actor_retail.c),
[`heat_jammer_retail.c`](../../decomp/character_overlays/readable/heat_jammer_retail.c),
[`kittyn_jammer_retail.c`](../../decomp/character_overlays/readable/kittyn_jammer_retail.c).

## Procedure

Same pinned disc, task emulator and driver as the other passes (MCP 2525). `runtime/trace_jammer.py <tag> A|B`:
cold boot, 2 PLAYER GAME, Heat's stage (first in the VS ring). Run A: P1 Heat vs P2 Kitty-N; run B: P1 Kitty-N vs
P2 Heat (all four overlays: Heat P1/P2, Kitty-N P1/P2). **Controlled input (data only):** at 8009B2C4 (bar
judgement; s5 = side, s4 = SideAnim) the attacking side's input_time = 0, entered command = 0x6E, timing = 0 are
written while the attack window is open (section turn 3, ≥ 4 beats left, stock > 0, neither side attacking); the
other side presses nothing (a hit). P1 attacks first, then P2. `runtime/analyze_jammer.py` orders the logged hits
per jammer and writes `out/<tag>/SUMMARY.md`.

## Results

Dispatch table and overlay words after loading: run A 80056674[0] = 801CFDE4 (Heat P1), [18+7] = 801D690C
(Kitty-N P2); run B 801CFAF0 (Kitty-N P1), 801D7438 (Heat P2); every handler's first word is `27BDFFE8`.

| Jammer | Bar N judgement (J3, J4) | Attack event (J9) → handler (J10) | Overlay | Bar N+1 (V6, V1, V2) | Cleanup |
|---|---|---|---|---|---|
| A1 Heat P1 → Kitty-N | frame 5641, bar 32: launch flag, attack_state 1, stock 2 → 1 | frame 5701 (+60), v0 **801CFDE4** | H1 slot 801D1380 active, ticks 0x42 (5701); H2 (5702); H3 arrival (5748) | frame 5767: attack ends, victim clip **0xCA**, victim effect (V2) | H4a hit 5768; H5 slot freed 5789; V3 victim effect ends 5877 |
| A2 Kitty-N P2 → Heat | frame 6144, bar 48 | frame 6147 (+3), v0 **801D690C** | K1 claw active (state 801D7BC8) | frame 6270: victim clip **0xCB**, no V2 | K4a hit 6271; K4b at the next judgement 6397 (see below); K5b claw ended 6469 |
| B1 Kitty-N P1 → Heat | frame 5685, bar 32 | frame 5687 (+2), v0 **801CFAF0** | K1 (state 801D2974) | frame 5811: clip 0xCB, no V2 | K4a 5812; K4b 5938; K5b 6014 |
| B2 Heat P2 → Kitty-N | frame 6188, bar 48 | frame 6249 (+61), v0 **801D7438** | H1 slot 801D89D4 (P1 + 0x7654); H2; H3 6295 | frame 6314: clip 0xCA, V2 | H4a 6315; H5 6336; V3 6424 |

All per-jammer checks pass in both runs (J4, J9 once per jammer, J10 handler per slot and character, V1 clip per
attacker, V2 only for Heat, H1/H4a/H5 or K1/K4/K5) except **J2**: the store at 8009B34C was never hit, although the
jammer launched (J3/J4 fired) — the classification path the poke takes does not pass that PC, or the static
reading of J2 is wrong; open.

Findings against the static map:
- **Heat's attack event fires ~60 frames (≈ 0.95 bar) after the launch**, in both slots; the static estimate was
  ~0.58 bar from the clip's event frame 38/66. The estimate depended on the clip stretch (8002AA5C), which was not
  decompiled; the live value replaces it. Kitty-N's fires 2-3 frames after the launch (static: 1-2).
- **Kitty-N's claw reports a hit (K4a) and then, at the next judgement, the "dodged" rebound (K4b)** before it ends
  (K5b), in both slots: consistent with the static note that the claw state is re-checked at the following
  judgement; whether this is the "autohit" quirk of STATIC_MAP or ordinary retraction is not settled.
- Breakpoint values at `jal` sites (J9's a2) are pre-delay-slot and not meaningful; the event order and frames are.

## Unresolved

- J2 (8009B34C) not observed; 8002AA5C clip stretch; Kitty-N claw phases 0..7; Heat impact/draw routines; game type
  4; the Kitty-N P1/P2 size difference (STATIC_MAP list). Counter and dodge variants (0xAA / defending 0x6E) not run.
