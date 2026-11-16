# Two giants on BAG2 Robo-Z Gold's stage (stage 11), 2026-11-15

User: "Perhaps in 2nd groove stage, both can be giant" (2026-11-14); "why was the giant attempts backed out? they
should be pushed to candidate" (2026-11-15). Code: `tools/robo1_studio.py` section 1d (`dispatch2_words`,
`view_words`, `mirror_words` / `thunk_words`, `both_giant_edits`, `place_words`), `tools/relayout.py`
(`MAIN_OVERLAY_ENTRIES`), tests `tools/test_robo1_studio.py` (Stage11Giants, Stage11Both), `tools/test_stage11_view.py`.
**C** = Confirmed (listing / unicorn / runtime), **L** = Likely.

## Design (shipped)

Two Robo-Zs (BRANCH[id] == 11 on both sides, game types 1 / 2) store g_Stage11Side = -1. The stage keeps kind 11.

- Every "rider" test compares a side with g_Stage11Side or with side ^ 1 (= -2): with -1 none matches, so no dancer
  is a rider (`STAGE11_SIDE.md`, per site) **C** (listing).
- Attack and effect sites read the kind from the rider view +3 (`stage11_view.py`); the INIT sets it to 0 for -1, so
  every attack is drawn at normal size **C** (unicorn).
- Six executable tests pick the GIANT arm only when a side equals g_Stage11Side: Actor_BindData's stage-scale shrink
  800290F8 and height 80029448, the attack camera target 800165C0, the solo shots 800174A4, the result framing 80015640,
  the Fever shots 80015890. Each `lb rS, g_Stage11Side` became `j thunk`; the thunk loads the side and, for -1,
  returns the compared side, so both dancers take the giant arm. The word after each site (run in the jump's delay
  slot) never reads rS **C** (`test_exe_sites`, `test_thunks`: sides 0, 1, -1 for every site).
- The thunks live in the Robo-Z Gold stage overlay (all six sites are inside kind-11 branches, where it is loaded):
  the INIT's light-table mirror 801DB58C..801DB79F (side 0 only, 133 words of unrolled copies) became a three-call swap
  loop with the thunks after it **C** (`test_mirror_swap_is_retail`). The relink follows jumps out of the executable
  into the overlay owning them: `relayout.MAIN_OVERLAY_ENTRIES` names Robo-Z Gold for the six thunk addresses (every
  stage overlay shares 801DB1B8; without it the dataflow walked into Bi-O's stage and refused the build).
- The overlay: the INIT view block (801DB3FC..801DB4C7, rewritten as one block: the 15-byte clear as word stores) sets
  view 0 and takes the retail types-3/4 helicopter hide (nodes 0, 5, 1); Stage11_Place 801DB7CC (rewritten in place)
  skips the helicopter controller (801DC22C would index actor[-1]) and puts both dancers on the giant matrix
  (identity, y -0x1B8) at x -1100 / +1100. For sides 0 / 1 every rewritten block gives the retail results in unicorn.
- Left as is (safe with -1, STAGE11_SIDE.md): light presets (side-1 layout), the giant effect 801DBB2C and the
  footsteps (side 0's actor: P2's steps make no dust), stage event 1, Game Flow's Fever-loser tests.

## Not shipped: Comet's stage kind (2)

Turning the kind byte into 2 (the one kind with no special code) makes every rider test normal without executable
edits, but the kind also indexes nine per-stage engine tables (update / pre-draw / post-draw / init / chart / clip
groups / three timelines; cold boots hung in Chart_Load, then in the first match frames), the generic camera is tuned
for normal-size dancers (the giants were off screen), and two kind-indexed constants differ (80052CC8 ground 440 v 110,
the 8002C61C shadow mode). That code is kept in `both_attempt/` for reference only.

## Runtime

See HANDOFF.md "Two giants on BAG2's stage".
