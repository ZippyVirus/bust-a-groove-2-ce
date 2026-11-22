# Character effect modules in the overlay load windows (Phase D hosting, 2026-11-21)

User decision (2026-11-21): host the character effects in overlay space, not by moving native code out of the
Game Flow pool; prefer the most efficient long-term design.

## What was measured (Studio prelink bytes, candidate 2026-11-20)

Each side's character overlay loads into a fixed window of 0x7654 bytes (P1 801CC510, P2 801D3B64; the stage
overlays start at 801DB1B8). Every retail character has two byte-identical copies per side (costume 1 and 2 rows).
Free bytes after code and bss (`tmp fx_room.py` / `fx_ports.py`, numbers per side):

| character | extent | free | Setup |
|---|---|---|---|
| Heat 0 | 25,662 | 4,630 | +0x3C80 |
| Hiro 8 (after the JPN smoke code, bss explicit) | 21,140 | 9,152 | +0x40C0 |
| Pander 6 | 17,996 | 12,296 | +0x3604 |
| Columbo 12 | 9,461 | 20,831 | +0x1748 |
| Pinky 21 (C port, Kelly layout) | 26,797 | 3,495 | +0x4E1C |
| Gas-O 22 (C port, Bi-O layout) | 26,548 / 16,036 | 3,744 / 14,256 | +0x30B4 / +0x252C |
| Robo-Z Gold 11, Robo-Z (1G) 38 | 30,290 | 2 | +0x4ABC |
| Comet (least of the others) | 27,109 | 3,183 | |

Robo-Z Gold and Robo-Z (1G) have no room; their rows (no effect) stay in the pool, as does Hamm's (no effect; a
module would cost about 22 KB of disc, his bss made explicit in four copies, to save 12 pool bytes).

## Design

- **ABI** (`decomp/game_flow/match_judge/combat_fx.h`): a module starts with `CombatFx` = tag
  (`0xCEF10000 | character id`), the character's profile row, and five callbacks: `hit(victim, heavy, sender)`
  on a landed hit, `points(victim, points, cmd)` (D6e), `gain(victim, q8)` (meter gain), `bar(victim)` (end of
  bar) and, since P4 group A (2026-11-22), `row(victim, seq)`: every frame the victim's command row is drawn,
  once it is up, with the offered command (match_frame.c section E, `Combat_Row`, before Gravity transforms it).
  The last four run only while the module's status is on the victim (`CombatSide.fx` = module side + 1). Since
  group B (2026-11-22) `row` runs right after the row's draw and gets its first packet (`icons`), and a sixth
  callback `pick(victim, id)` lets `Command_SelectNext` offer another command (`Combat_Pick`). The header is 40
  bytes.
- **Pool** (`combat.c`): `CE_FxMod[2]`; `Combat_Reset` keeps a side's pointer only when the tag names the side's
  character; `profile(side)` = the module's row or the pool's; four dispatch sites. The plan 6 status rules
  (siphon, curse, gravity) moved out to the modules. Pool: 120 bytes free before, 480 after, with Phase D's
  drain, burn and copy built.
- **Module** (`decomp/combat_fx/combat_fx_module.c`): one source compiled per character and side
  (`-DFX_NAME/FX_ID/FX_EFFECT/FX_SIDE`). 284 (Pander) to 540 (Pinky) bytes; the trap modules are about 1,712
  (Strike, Tsutomu, Shorty) and 1,752 (Burger Dog) bytes. Address-marked externs in the source
  (`extern T name; /* @0x8006EE8C */`) and `fx_modules.FUNCTIONS` (rand) are bound at their prelink addresses,
  as the pool's own build binds them; the relink moves them like any overlay code's.
- **Install** (`tools/combat/fx_modules.py`, build step after `hiro_jp`, before the relink): the overlay's bss
  becomes explicit zeros, an 8-word stub and the module follow; Setup's first two words move into the stub (they
  must not be branches, calls or register jumps; a `j` with its delay slot is allowed: Hamm-style trampolines), and
  Setup starts with `j stub; nop`. The stub stores the header address in `CE_FxMod[side]` and runs the moved
  words, then jumps to Setup + 8. Setup runs on every overlay load and every retry (exe 80030A4C, 80031EB8).
- **Why a tag, not a clear**: nothing clears `CE_FxMod` when another overlay loads into the window. A module left
  in RAM by an earlier character keeps its own id in its tag, and the installer proves that no DBI_ in the archive
  holds a tag-like word at any module header offset except the module's own copies: a pointer into memory that
  another overlay has overwritten cannot pass.
- **Why not the Setup table**: ports and new ids copy Heat's Setup table entry (native_tables TEMPLATES), so
  redirecting Heat's entry would send every Heat-template overlay into a stub it does not have. Patching inside
  each target's own copies touches only them.
- **Relink**: modules are linked in prelink (Studio) layout against the pool receipt's symbols; their
  match-global accesses use the one `g_MatchBss` base (match_bss.h) that the relink moves like any overlay code.
  Ports' rows keep their linked ranges; the module lies outside them.

## Tests

- `tools/test_combat_rules.py` runs the compiled pool with the compiled modules (unicorn): identity and the tag
  check (stale modules rejected), every family's hit, points, drain gain, bar countdowns, the defence matrix with
  Heat's burn. 53 tests OK (2026-11-21).

## Forbidden-input traps (P4 group A, 2026-11-22)

Status 6 (`CB_TRAP`), profiles strike (1), tsutomu (3), shorty (5), bdog (32) in `combat_tuning.json`. The whole
effect is in the module's `row` hook; the pool only gained `Combat_Row`, its call and the roster identity (pool
58,468 -> 58,672 of 58,924 bytes). Rules and the per-character kinds: the comment above `trap_button` in `combat_fx_module.c` and
`decomp/game_flow/BATTLE.md` section 11.

**Roster characters (2026-11-22).** A roster character (id 32+, Burger Dog) dances as slot 25 or 26, so
`Combat_Reset` compares the tag with the slot's bound character (`g_Roster[slot - 25]`, `combat.c` `identity()`),
not with the actor id. Another roster character bound to the slot, or any other overlay, fails the check as before.

**Studio-row characters and differing copies (2026-11-22).** Frida (19) has her own rows (`studio_rows`: tex1/tex2
and their costume-2 rows, laid out as a retail character's, Setup = Heat's +0x3C80). Capoeira's costume-2 overlay
(rows 161/162) is larger than his costume-1 one, so each distinct copy gets its own module at its own header.

**P4 group C and the space round (2026-11-22).** The interference family (status 8: Kitty-N / Michael Doi,
Kelly / McLoad, Bi-O) is module code only; its modules are 2,172 to 2,184 bytes. Pander's module now also holds
Gravity's row rewrite and CPU slip (moved out of the pool). The shared row helpers (`packet`, `tile`, `words`,
`splice`, `cpu_slip`) and `human` are compiled for every family that draws on the row (Gravity, trap,
transformation, interference); Tsutomu's trap module also carries the false 4th-beat pulse.

## Open

- Runtime: cold boots with each module character on both sides; module bytes intact in RAM after a match; the
  Setup/Combat_Reset order on load and on retry.
- The remaining families (command transformation, presentation, timing cue) can use the `row` hook for the
  command row; the timing-cue family will need a hook at the 4th-beat cue as well.
