# Rivals layout, roster and Repeat Rivals

Follow-up: pool exit autosaving has been removed. The latest candidate and
verification are in `no_exit_save/HANDOFF.md`. Save-related statements below
describe the earlier build and its historical tests.

Candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
Disc SHA256: `939d71c3d0937da3273e80e1bca14fe6455c7a7ca9885633753a37de9856ae93`.
Built with `python tools/ce_build.py build --experiment community`.
Published snapshot unchanged. Studio programs and original input discs preserved.

## Behavior

Rivals has three top-aligned rows: Random Select, Repeat Rivals, Character Pool.
Repeat Rivals OFF prevents the opposite member of an already fought clone pair
from appearing later on any shared campaign path. ON permits both. It applies
when Random Select generates campaign opponents. Exact-character repeat retries
retain their existing finite budget, so small pools can repeat the same fighter.
Boss nodes 7/12/15/16 remain unchanged. Branch-only opponents do not exclude
counterparts from unrelated paths.

Verified native pairs, read from BaseCharacter entries 12..17:

* Shorty 5 / Columbo 12
* Comet 2 / Sushi Boy 13
* Capoeira 10 / Chichi 14
* Kitty-N 7 / Michael 15
* Kelly 4 / McLoad 16
* Hiro 8 / Hustle 17

BaseCharacter is at Studio 80052684, linked 8005F0C0. Port template ids do not
define clone pairs. Frida, Hamm and Pinky are not treated as their templates.

The pool uses normal CharacterSelect_LoadUnlocks, including saved secret
unlocks. Removed the pool-only reserved-cell filter that excluded Pander,
Robo-Z, Hamm, Pinky and Burger Dog. Reserved select objects 21/23 remain locked.
The completed card's normal and pool masks both measured 005FFFFF. Fresh-save
and completed-save parity are also checked by executing the final MIPS loader.
Available does not mean selected: existing pool choices and default 000007BF
remain intact.

Object 18 -> campaign marker 19 (Frida); 19 -> marker 20 (Hamm);
20 -> native id 21 (Pinky); 22 -> marker 20, following normal select's existing
Burger Dog alias. At gameplay, Frida and Hamm use Heat id 0 with costume bits
40/80, respectively. Burger Dog currently shares Hamm's 80 identity. Actual
pool CPU observations: Hamm `0080`, Pinky `0015`, Burger Dog `0080` for packed
P1/P2 bytes. Do not call Hamm's route marker 20 an independent gameplay id.

## Source and saved layout

Enabled C: `decomp/character_select/readable/character_select/select_grid.c`
and `select_pool.c`. C drawing helpers and the Repeat Rivals label live in
`tools/options_menus/rivals_menu.c`. `tools/controller_remapping.py` performs
guarded imports and reuses existing menu handlers with row/table edits.
`tools/ce_c_functions.py` places helpers in existing verified reservations.
No reservation or compatibility invariant was enlarged or weakened.

Final source-space function entries (Ghidra and instruction addresses):

* CharacterSelect_LoadUnlocks 800926B4
* CE_Pool_Store 800925B8
* CE_Rivals_ExcludeClones 80094638
* CE_Rivals_Seed 800946CC
* CE_Pool_SelectUpdate 800A1ACC
* CE_Rivals_Refill 800A1D9C
* CE_Pool_Load 800A22FC
* CE_Pool_SaveBase 800A23A0
* CE_RivalsFrame/Text/Cursor 800A0A00 / 800A0A48 / 800A0AEC

The C popup animator calls the frame wrapper for Rivals' 28-pixel offset.
Labels, values, cursor, opening animation and expanded dropdown use the same
offset. Soundtrack's existing offset remains separate. Repeat Rivals remains
visible when Random Select is OFF; Character Pool alone is dimmed/skipped.

Expanded g_Save is at 800548CC. Pool bytes +45/+46 are 80054911/12, tweak byte
+47 is 80054913. Tweak bit 4 enables Random Select, bit 5 enables Repeat Rivals,
bits 6/7 store objects 16/17. Pool bits are XOR 7BF; raw bit 6 stores Frida and
raw bit 11 now stores Robo-Z. Expanded byte +91 (8005495D) has layout tag 3 in
bits 0/1, Hamm/Pinky/Burger flags in bits 2/3/4, Pander in bit 5, reserved bits
6/7 preserved. Schema 0/1/2 loads retain the previous pool interpretation.
Migration copies legacy P1 mappings to P2 before setting tag 3; remap commits
preserve schema-3 flags. Independent P1/P2 storage is unchanged.

The codec obtains the save base through a separate noinline C function.
This is necessary: an earlier trial combined old-layout raw-field accesses
with the save anchor, so final linking omitted their +10 offset shift. The
corrected codec explicitly uses expanded offsets through an unknown returned
base. `tools/test_rival_pool.py` executes candidate file bytes and verifies
their ELF hash matches the build receipt. It detects corruption of other
saved fields. During diagnosis, only reserved cleared flags 22/23/24 were
affected; `restore_after_diagnostic.py` restored those three bytes from the
earlier card evidence, then saved through the real pool menu. No card file was
reset, replaced or imported. Final record checks cover unlocks/cleared flags,
controller mappings and both checksums.

## Verification

Mandatory compatibility gate: 49 tests, Frida/Hamm passed, recorded in candidate
PORT_COMPATIBILITY.json. Final linked MIPS suite: 11 tests passed, including
all supported pool bits, random combinations, migration, both directions of
all six clone pairs, route identity conversion, boss preservation, small-pool
strict clone exclusion, normal/pool unlock parity and drawing offsets.
Controller remapping suite: 23 tests passed, including schema-3 flag retention
and independent player input with flagged version bytes.

`menu_runtime.json` records native input, screenshots and assertions for top
alignment, Random OFF/ON, Repeat dropdown, normal/pool mask equality, reaching
objects 19/20/22, toggling all three, real card saving, cold reload and pool
restoration. `loading_results.json` records campaign and loader checks;
`final_check.json` records the final card and emulator state. Loading probes
change only temporary RAM pool settings, discarded on the next cold boot.
The conditional VS probe changes the mode at the existing initialization
breakpoint. No old emulator save states are used. These are loading/early
gameplay checks, not full campaigns or complete songs.

Repeat Rivals uses the existing Rivals saved byte. Native Save Data or the
pool editor's autosave persists it; leaving Rivals alone does not invoke a new
automatic card write. Final restoration explicitly uses the pool autosave and
a cold boot. The original pool is 0007F7BF, Random Select stays ON, and the new
Repeat Rivals setting is left OFF. The final candidate remains on Rivals.

New routines are named in Studio by `ghidra/scripts/BAG2CE_RivalPool.java`.
Ghidra C excerpts in this folder use prelink data addresses; final-MIPS tests
and native runtime observations use the linked addresses. Original Ghidra
analysis and exported edits were preserved.

Final native checks completed: all three pool CPU loads, Repeat OFF/ON route
generation, ordinary Frida campaign, conditional Hamm VS and Debug Stage Select
reached their expected gameplay states. `final_check.json` confirms another
cold boot, pool 0007F7BF, Repeat OFF, both card record checksums valid, unchanged
unlocks/cleared flags and the actual original mappings P1 `0002` / P2 `0000`.
An earlier loading-script assertion incorrectly assumed both mappings were
zero; comparison against the captured initial save verified preservation.
`final_disc.json` records the mounted candidate image.
