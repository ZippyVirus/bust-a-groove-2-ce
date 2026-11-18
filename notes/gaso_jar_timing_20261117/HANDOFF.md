# Gas-O jar size and timing, EARLY/LATE miss text, full-bar Dodge hint (2026-11-17)

Branch `claude/gaso-jar-timing-20261117` (worktree `.claude/worktrees/sleepy-cray-0b923c`, base `cf3d5c4` =
local `candidate-20261110`). Not merged, not pushed.

User's report (2026-11-17), four items:

1. "The size of gas-o's tube is too small for a character like Bi-O."
2. "When a character successfully parries gas-o's attack, it seems as if the animation appears early whether or
   not the attack landed or not. As well, it doesnt seem like the player can even dodge or parry against that
   parry."
3. "Have the miss text say 'Early' or 'Late' depending on the players timing input. This should be in the same
   font, size, and color as the yellow miss text."
4. "Have the dodge warning appear throughout the 4 beats rather than just the last 2 beats."

## Baselines

- Retail: BAG1 dropped the jar onto side ^ 1, 16 frames before the attack request ended (BAG1 801DAAA4), so it
  landed before the target's response was judged; BAG1's jar height table is by BAG1 id (801DCECC).
- CE before this branch: `decomp/gaso/overlay/gaso_attack.c` kept that timing; the parry reflect (2026-11-12,
  `gas_reflect`) aimed the jar at Gas-O to arrive at the native relaunch time (wait bar*3/5 + flight bar/5 =
  4/5 of a bar), still before Gas-O's response judgement. BAG2 natives without a BAG1 counterpart (Bi-O among them)
  got BAG1's common 0x186; width = victim base x 12 + own_len(230) for everyone.
- Miss text: retail `HudPopup_DrawMissText` 800916F8 (Game Flow) draws "MISS" (font 2, palette 13 = yellow) at
  the pop-up's text x/y for 3/4 of a bar.
- Dodge hint: CE `timing_display.c` `hint_word` showed Dodge only on response beats 3 and 4.

## Changes (all NEW CE code, marked in the sources)

### 1. Jar size (`gaso_attack.c` `jar_height`, `jar_draw`)

The jar's height does not follow the victim's actor scale (own_len is Gas-O's) and its width follows the actor
scale but not the model's girth. Bi-O's model is 9 % taller than Heat's and his actor scale (CharDrawParam,
retail 80052C7C) is 98 against Heat's 85, and he is 30 % wider. `jar_sizes.py` (output `jar_sizes.txt`) poses
every native's retail model in its basic step and gives:

- height = max(BAG1 value, 0x19A x height x CharDrawParam / (Heat's height x 85));
- width boost n/16 = ceil(16 x (radius / Heat's radius - 1)), packed in the table's top 4 bits.

Bi-O: 0x186 -> 0x204, width +5/16. Others that grew: Strike +1/16, Comet 0x188 +1/16, Shorty 0x184, Pander 0x1C6,
Kitty-N +4/16, Capoeira 0x194, Robo-Z 0x1AD +3/16, Columbo/Sushi-Boy +5/16, Chichi +3/16, Doi 0x1BF, McLoad
0x1BC +6/16, H-Kong 0x1EF. Ports (ids 19-22) keep BAG1's values exactly. Ids 32-39 still wrap through `& 31`
(pre-existing).

### 2. Jar timing (`gaso_attack.c` `jar_fall`, `JAR_HOVER`)

The jar falls from 0x1000 to 0xA00 above the target's floor (about 10 frames) and waits there (vy 0) until
`hit_update` reaches state 2 (judged a hit); then it falls the rest (about 13 frames), lands, and the gas, smoke
and cough start. A dodge ends the effect while it waits (state 3); a re-counter re-aims it (`gas_reflect`). This
covers his own attack and every reflect. No growth of `G` (state end still P2 +0x3EA4); effect block 8398 of 8428
bytes. In the match camera the waiting jar is above the top of the frame (runtime), so it comes into view only when
a hit is confirmed and it drops; a lower `JAR_HOVER` would show it waiting, as a warning (a one-constant change).

**Can a player dodge or parry the reflected jar?** Yes; the rules are Game Flow D6b/D6c
(`decomp/game_flow/readable/game_flow/match_update_frame.c`), unchanged and the same as for every native attack:
the reflected attack is answered in the next bar; a Jammer (R1) with **Just** timing re-counters (sends it back),
any Dodge (L1) inside the Good window avoids the hit (an imperfect one still costs 200 points), anything else is
a hit. The report most likely came from the jar landing on Gas-O at 4/5 of that bar, before his answer was
judged, which made the result look decided in advance. With item 2 the jar now waits over him until the judgement.

### 3. EARLY / LATE miss text (`timing_display.c` `HudPopup_DrawMissText`, `tools/timing_display.py` slot)

The retail routine's exact range 800916F8..800917AC is now a compiled copy (entry kept, one caller). It draws
retail's string ("MISS") unless the side's final press missed the Good window, when it draws EARLY or LATE with
the same `Font_DrawText` call (colour 0x80 x3, palette 13, font 2, same x/y). Rule, from the side's
`timing_offset` (press - 4th beat, written only by `PadJudge_FinishBar` at the bar judge):

- offset < -Good and >= -(g_BarFrames / 2): EARLY;
- offset > Good, or < -(g_BarFrames / 2): LATE, i.e. the press was nearer the previous bar's 4th beat (on beats
  1-2 of the bar). A press *after* the judge but before the next bar starts is natively never judged (D6b needs
  input_time = press - bar start >= 0; runtime: offset -110, no miss, no text), and offset > Good needs a skipped
  frame at the judge, so in practice LATE means "on the first half of the bar";
- otherwise (a wrong command inside the window): MISS. CPU misses always keep MISS (CPU offsets are only ever the
  Good or Just window).

Font 2 has every capital (retail glyph table 800524A0), so EARLY/LATE are retail glyphs. Space: the timing HUD
slots now hold 16340 of 16348 bytes. The retail glyph advance (MISS 38, EARLY 48, LATE 39 px) keeps the word's
left edge at MISS's; EARLY ends 10 px further right.

### 4. Dodge hint for the whole response bar (`timing_display.c` `hint_word`)

`dodge=((unsigned)(g_BeatIndex-h->beat)<5)<<4`: from the launch judge (offset 0) through response beats 1-4, as
Parry already did. The last-bar rule (Parry absent before a solo, Dodge stays) is unchanged.

## Studio / import

`tools/timing_display.py --apply` (under `multi_llm.py run --resource ghidra`), then `BAG2CE_ExportEdits` into
this worktree. The export differs from cf3d5c4's only in the timing HUD regions of Game Flow and the song-title
hook word in Main Executable (byte-level check). Another session's Character Select / Select Extension / CE
Select Assets edits were in Studio at export time; those three components were restored to cf3d5c4's content in
`patches/ghidra/edits.json`, so this branch carries none of them.

**Studio now holds this import** (Game Flow timing regions + the Main Executable song-title hook word, saved).
Another worktree that exports Game Flow before merging this branch will carry these bytes, and its
`timing_display.verify_import` will then refuse its build ("export differs from imported C") until it merges this
branch or re-imports its own `timing_display.c`.

## Tests

- `tools/test_timing_display.py`: 54 OK. New `test_miss_text_says_early_or_late_outside_the_good_window` runs the
  retail and the compiled routine (unicorn) for both sides and both pop-up slots: MISS packets byte-identical to
  retail, EARLY/LATE glyphs from font 2 with retail's position, palette and colour, the timer/slot release
  identical. Hint tests updated for the full-bar Dodge.
- `tools/test_gaso_overlay.py`: 24 OK (jar table: ports exact, natives >= BAG1, Bi-O 0x204 +5/16).

## Build and runtime

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/gaso-jar-timing` (worktree-local
`BAG2_build`, `BAG2CE_MAIN` = this worktree): BIN sha256
`1dee2d08ce31aef0793d667a85f4c082ba7facd11d91b20af469dc2ad5aa596e`, gate 842 tests OK, BAG1 compatibility checks
passed for all 12 ports (`build.log`). The image is in this worktree's own `BAG2_build/tests/` (not shared).

Runtime: own DuckStation copy `C:/workspace/ds_gaso_jar_20261117` (MCP 2431, private card copy), cold boots,
no save states; emulator shut down afterwards.

- `jar_rt.py 3` (`runtime/jar_results_run1_p1.json`, `runtime/runtime_jar.log`): Debug Stage Select, P1 Gas-O, P2 Bi-O,
  steering as the 2026-11-12 reflect harness (RAM only; Bi-O CPU level 255 / 120 / 255). ALL PASS: Bi-O P2 in all
  three matches; 31 landings, every one with G.hit == 2 and the target's hit_flag_a set (2 of them on Gas-O after a
  reflected hit); 110 samples of an unjudged jar, held at vy 0; no sample of a landed jar before a hit result;
  2 attacks ended without the jar landing; 8 reflects, each retargeting the jar at Gas-O (re-counters sent it back).
  `jar_on_bio.jpg`: Bi-O choking fully inside the jar, head and raised arm included (live frame, his 4th landing).
  `reflect_dodge_hint_beat2.jpg`: 1.2 s after a reflect (about beat 2 of Gas-O's response bar) his DODGE L1 and
  PARRY R1 are both up. `launch_jar_waiting_offscreen.jpg`: the waiting jar is out of frame.
  Harness artefact: Gas-O is made to attack in every free bar, so a new attack re-aims the jar about 0.5 s after it
  lands (a new attack ends the last one, as before); some scheduled shots fall after that.
- `miss_rt.py` (ordinary ONE PLAYER campaign, Gas-O, first campaign match; cold boot each run;
  `runtime/miss_results*.json`, logs): campaign match reached, beats advancing (`campaign_gaso.jpg`). Cross alone
  pressed against the 4th beat: -22/-23 ticks -> miss, EARLY shown (`miss_early.jpg`); -77/-78 -> miss, LATE shown
  next to the CPU rival's own MISS in the same yellow font (`miss_late_and_cpu_miss.jpg`); -2..+1 (wrong command
  inside the window) -> MISS; +12 (after the judge) -> offset -110 read by the next bar, natively not judged, no text.
  Bars in the rival's turn are not judged (no text), as natively.

### Gas-O parry/reflect, visibly checked on both overlays (2026-11-18)

Asked for after the user's "ensure that every ported character has proper parry effects, as it seems like Gas-O was
skipped" (relayed by the Robo-Z pool session). `jar_rt.py 2 p1` and `jar_rt.py 2 p2` (Gas-O on the P1 / P2 overlay,
Bi-O the other side; after each landing Gas-O's stock is held at 0 for 2.5 s so the jar can be photographed;
`runtime/jar_results_p1.json` / `_p2.json`, `runtime/runtime_reflect_p1.log` / `_p2.log`): **ALL PASS on both.**

| Overlay | Parries by Bi-O (jar retargets Gas-O) | Re-counters by Gas-O (power: target) | Landings (all after a hit judgement) | Reflected jar landed on Gas-O |
|---|---|---|---|---|
| P1 | 6 | 2 (3: Bi-O) | 20 | 3 |
| P2 | 6 | 7 (3/5: Bi-O, 4: Gas-O) | 18 | 2 |

What the frames show: `reflect_p1_jar_on_gaso.jpg`, `reflect_p2_jar_on_gaso.jpg`: after Bi-O's parry and a hit
judgement the jar stands on Gas-O, who chokes inside it, gas on the floor. `reflect_p2_recounter_jar_on_bio.jpg`:
after Gas-O's re-counter (P2 overlay) the jar stands on Bi-O, who chokes inside it. `reflect_p1_jar_on_bio.jpg`: Bi-O
inside the jar on the P1 overlay. Before the judgement the waiting jar is above the frame in every case (it is not
seen flying back; it appears when it drops).

Seen, not changed: when Gas-O launches a new attack in the same bar his jar lands (allowed natively: D6c clears the
old attack before D6d launches), the new attack's throw event re-aims the jar about 0.6 s later, taking it off the
choking victim (BAG1's own rule, every attack event resets the effect). The harness forces an attack in every free
bar, so it hit this often; in play it needs Gas-O to attack right after landing a hit.

## Worktree pitfalls met

- Fresh worktree: `extracted` junction, ignored `tools/assets` etc. copied from the primary checkout,
  `tools/toolchains` junction.
- The shared `BAG2_build/generated/c_source/applied.json` belonged to another session's sync; a worktree-local
  `BAG2_build` (junctions to the shared folders, its own `generated/c_source`) and `ce_c.py compile --edits
  patches/ghidra/edits.json` with 0 planned changes gave this worktree its own receipt without touching Studio.
  `ce_c.py sync` cannot run from a worktree path (scripts must be in a registered Ghidra script directory).
- `tools/options_menus/{remapping.c,remap_input.c,rivals_menu.c}` and `decomp/controller_remapping/assets/
  remap_art.c` must be CRLF for the controller-remapping receipt: converted locally, not committed.
- The timing HUD packer is an exact bin-packing search: with no slack it does not finish; keep a few bytes free.
- Shared `BAG2_build/generated` subfolders are live with other sessions' builds; a fully local `generated` copy
  (minus two research folders) and a local `tests` folder were needed (`ce_ghidra.apply_edits` refuses an output
  that resolves outside this worktree's `BAG2_build`). `roms` junction and `mkpsxiso.exe`/`dumpsxiso.exe` copies too.
- `tools/pinky_env.py` defaults `BAG2CE_MAIN` to the primary checkout, so from a worktree `build_pinky.py` edits the
  primary's `BAG2_build/generated/frida_model/BUST2.BIN` and the worktree image lacks Pinky (gate: "row 124 ... not a
  DBI_"). Set `BAG2CE_MAIN` to the worktree. Two failed attempts here ran it against the primary's generated
  BUST2.BIN (an intermediate every build regenerates; nothing tracked or published was touched).
- The build's generators rewrite many tracked patch files with CRLF only; restored with `git checkout` (diff
  `--ignore-cr-at-eol` empty) before committing.

## Not verified

- A person pressing Dodge/Parry against the reflected jar (all counters/dodges were CPU); other big natives (McLoad, Columbo, ...) inside the jar; Capoeira/Chichi
  pairs with the new hover (both jars use the same rule).
- The full-bar Dodge hint was checked in unicorn and seen in the reflect frames, not timed beat by beat on screen.
- EARLY/LATE in Practice and VS, and widescreen.

## Follow-ups

- Optional: lower `JAR_HOVER` so the waiting jar shows in frame as a warning (user's call).
- Merge into `candidate-20261110`, rebuild the candidate (the Studio import is already in Studio) and push when
  the user asks.
