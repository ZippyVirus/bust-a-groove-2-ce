# Ported dancers floating in borrowed clips: fix (2026-11-14)

User request: "Fix Capoeira floating during specific animations, such as in their miss animation. Floating seems to be a
consistent issue among these ports."

Branch `claude/port-float-fix-20261114` (worktree `C:/workspace/port-float-20261114`), from the integration branch
`d92daca` (= `candidate-20261110` 6b6bbc3 minus a notes-only commit). Not merged into the candidate, not pushed.

## Cause (Confirmed)
- Roles BAG1 has no clip for (`build_frida_model.DONOR_FILL`: reactions after a miss 67/76/79/80, hit reactions 91-93,
  clips around the win screen 77-84, 95-100) borrow the BAG2 donor's clip. `donor_clip` only scaled its root by the
  standing hip ratio, so on a BAG1 skeleton with other leg proportions the lowest vertex missed the floor.
- Measured offline with the new `tools/clip_ground.py` (poses a clip as the game does: docs/MODEL_FORMAT.md root and node
  rules), relative to each dancer's own basic-step floor (median lowest vertex of clip 0):

| Port | worst donor clip before | mean before | after (worst key, all clips) |
|---|---|---|---|
| Capoeira (1G) | 91: +3,926 | +3,585 | within 64 |
| Frida | 76: +1,962 | +445 | within 64 |
| Gas-O | 96: +1,862 | -202 | within 64 |
| Heat (1G) | 76: +1,135 | +109 | within 64 |
| Shorty (1G) | 76: +1,146 | +452 | within 64 |
| Strike (1G) | 84: +1,139 | +412 | within 64 |
| Burger Dog | 84: -7,287 | -714 | within 64 |
| Kitty-N (1G) | 84: -4,132 | -131 | within 64 |
| Hamm | 93: -3,738 | -190 | within 64 |
| Kelly (1G) | 92: -2,066 | +195 | within 64 |
| Pinky | 96: -958 | +154 | within 64 |
| Hiro (1G) | 77: -350 | -38 | within 64 |

(model units; Capoeira's hip is about 26,000, so +3,600 is about 14 % of his hip height.)

## Fix (NEW CE, asset side)
- `build_frida_model.donor_clip(clip, scale, ground)`; `ground_rigs(bag1_model, own[0], code, donor_row)` builds the
  two rigs (track maps: `notes/frida_port_research/overlays/bag1_maps.json`, donor via `bag2ovlmap`). Per key the root Y
  moves so the port's lowest vertex is as far above its floor as the donor's is above the donor's, scaled. Jumps,
  drop-ins (Shorty's 93 enters from 127,000 up) and lying poses keep their height.
- `clip_ground.Rig` counts only root 0's subtree (a second root can hold a static mesh: Shorty's at 23,958).
- All 11 builders pass `ground`; the 10 C clip sources (`decomp/<port>/assets/<port>_clips.c`) re-exported with
  `<port>_asset_export.py --force --check --only <port>_clips.c` (round trip OK). Before re-export each differed from the
  generator only in the 15 donor slots (no hand edits lost).
- Gate: `tools/test_port_floor_contact.py` (in `check_port_compatibility`): every `*_assets.py` that builds donor clips
  must call `ground_rigs`; every key of every donor slot within 64 units; the built candidate's model rows (both
  costumes; Frida 37, Hamm 48/138) must hold exactly `clip_block()`. `test_bag1_animation_policy` updated for Hamm.
- Docs: `docs/PORTING_BAG1.md` "Donor clips follow the donor's floor contact".

## Verification
- Test build `BAG2_build/tests/port-float-20261114` (worktree-local build dir): BIN sha256
  `41db58ac336ffcb7d5973852b6cce0f3b8effc9c7270a237604b53d011c38ff0`, 318,636 sectors; gate **712 tests OK**, all 11
  ports. (The first build shipped the stale C clips while the generator test passed; that is why the built-image test
  exists.)
- Shipped Capoeira clips (row 618): donor medians 67 -267, 76 -290, 79 -300, 80 -364, 91 -289 against his floor -313
  (before: +2,310..+3,645).
- Runtime (own DuckStation, MCP 2401, private card, cold boots; `runtime/float_rt.py`, Debug Stage Select, P1
  Capoeira at CPU level 0 so he misses): before `shots/before_cpu0_clip80_2.png` / `_3.png` both aliens hang well above
  their shadows in the miss reaction; after `shots/after_cpu0_clip80_3.png` feet on the floor over the shadows. Clips
  78-82 and 98 also played on the fixed image.

## Not verified
- Other ports in game (covered by the offline measurement and the gate, not by screenshots).
- Hit reactions 91-93 in game (no attack landed on him in these runs).
- Costume 2 models use the same clips; their geometry was not measured separately.
- The Robo port another session is building will fail the new gate until its builder passes `ground_rigs`.
