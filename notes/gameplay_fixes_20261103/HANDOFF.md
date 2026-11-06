# Gameplay fixes source handoff, 2026-11-04

Final candidate validation is recorded in FINAL_HANDOFF.md and FINAL.json. This
source handoff was pinned at8b0c65b before that integration. Its historical
"work remaining" section describes the handoff boundary, not current status.

The sealed task is `gameplay-fixes-20261103/gameplay`, branch
`codex/gameplay-fixes-20261103`, worktree `C:/workspace/gameplay-fixes-20261103`.
Its source includes completed capacity commit `160a567` and completed Gas-O supplied
art `378a3f0`. The canonical checkout's unrelated dirty files remain untouched.
Publication/push are not authorized by this handoff and were not performed.

## Current artifact and Studio authority

The isolated combined image is
`BAG2_build/tests/gameplay-fixes-20261103/hud_names/BAG2CE_USA.cue`, BIN SHA256
`b661c4532ca88bd207657dd438da51180f81e9f8ddad4b8076593a871d35f687`.
CURRENT_BUILD.json records its complete receipt. The build passed 326 port,
12 widescreen and 3 Options checks. Separate final runs passed 46 timing/HUD and
24 remapping tests. Hardware remains untested.

Canonical Studio `BAG2CE_Studio`, HTTP 8080/PID 35124, contains the guarded byte
union already. A serialized fresh export exactly matches all 23 changed components,
SHA256 `fe3b7570ed8048c229b2193b74273a2d3614e00abe8ad64a1ef7666e887c9851`.
No JSON side was chosen to resolve conflicting byte edits; component identity,
baseline hashes and expected current bytes were checked before imports. Native
readable excerpts, confidence/evidence annotations, Studio names and affected
context packs accompany the feature commits. New CE code is labelled separately.

## Requested scope and supported conclusions

1. Both the native lead flash and CE fourth-box flash/bounce are suppressed when
   commands are unavailable or recovering. Native two-sided finisher and real
   attack-knockdown packet captures verify dark bars.
2. Kitty's claw crosses the original lift threshold, then parks at the existing
   native special-stage height of 7000 on ported stages, preserving release timing.
   Exact Kitty/Pinky normal-P1 reproduction and fixed native hold are retained.
   P2 normal/alternate Pinky-stage captures show fully hidden settled holds and
   floor-level release anchors. Normal P2 Kitty also passes on Frida, Hamm,
   Gas-O, Heat and Strike, with selected settled captures inspected. P1 alternate
   Kitty passes on Pinky. `claw_coverage.json` binds eight native runs to capture
   and trace hashes. These checks cover all six ported stages and all four
   side/costume variants across the available cases, not every cross-product.
   The last boot may remain visible during ascent.
3. Pinky left-edge black particles have not been reproduced in the inspected
   widescreen frames. A full 26,940-point song, win and Fever run found 0 GPU references
   from other effects into the new HUD lettering. This does not establish a fix
   for every reported particle case; no speculative mask change was made.
4. Kitty's observed win clip 94 completes through frames 143/144. Camera reference
   offsets now scale with the enlarged model, preserving head/arm framing in the
   inspected shots. An early animation stop was not reproduced; other win clips
   and shot seeds are not all covered.
5. Ordinary1P loading-map port icons retain native 35x21 records and connectors;
   only their outer dark shadow is removed from build-copy artwork, giving a
   rounded 32x18 face. Native Pinky diamond loading captures verify the corner fix.
6. Attack/Parry requires stock and usable commands, fades over 8 ticks when
   unavailable, and is absent by the two-beat solo boundary and throughout solo.
   A 12-tick lead covers the fade and buffered image. Native real attacks,
   knockdown and solo traces complement execution tests.
7. Port song levels and Hamm's authored limited audio are in the receipt. Hamm's
   decoded RMS rises 3.386 dB with less modeled saturation. Native Frida/Hamm/Heat
   routing/applied levels were captured. End-of-song cameras now hold their final
   pose until the explicit result event. Full Pinky/Hamm runs retain one exact
   pose throughout 28/21 sampled pre-result phase 4 frames respectively.
8. L1 and R2 both default to Dodge. Nonzero explicit saved mappings win. The
   Options shown/reset behavior and resident input share the same policy;
   native menus and 24 remapping execution tests cover the change.
9. Kitty's reproduced normal story crash came from a Fever stub overlapping
   native save backup. Its new reserved allocation survives autosave. The earlier
   combined disc completed all 8 native campaign nodes, Fever and ending. Ending
   movement preserves the scripted native Z -4550 origin. A separate ending GPU
   self-link was fixed by keeping widescreen allocations in the finished frame
   half. Current CONTINUE also completes after word-aligning its CE DISPENV.
10. Intermittent P2 Mix directional red marks were not reproduced: 1200 distinct
    clocks/two real attacks, then 2400 clocks/142 prime-spaced directional edges,
   2020 active-command frames and a solo. Native 006A/00FA/F060 masks remain intact.
11. Hamm's reproduced end-camera reset is fixed. A full 18,060-point native song,
    win and Fever run did not establish another camera fault in inspected shots.
    Broader reported instability is not claimed fixed without reproduction.
12. Combo/freeze uses its exact retail y166 word. Blue native-name-font Attack R1
    is below the fourth timing indicator, word left/button right. Only the binding
    bounces with the fourth beat. Both sides and explicit profiles are supported.
13. Red native-name-font Dodge L1 sits above the fourth input, word left/button
    right. It appears on the incoming response bar's third/fourth beats, L1 bounces
    on the fourth, and Attack changes to Parry while that window is active. Native
    counter traces establish launch +3/+4 as the actual crossed-timestamp indices.

## Runtime and persistent save

The user explicitly authorized primary DuckStation native MCP 2346/PID 7476. Every
call targets that endpoint. No old save states were used. Other endpoints/windows
were not taken over. The persistent card remains
`BAG2_build/memorycards/BAG2CE.mcd`, baseline SHA256
`49ca0841751c3aff17c57bfd3906d64da8b96f89a63d9d1f287bae3edb30b9c8`.
Recent probes assert it unchanged. The first full-story fixture's unintended pool
preferences were restored through native Options SAVE DATA, preserving the
legitimate clear flag. No card was reset or replaced. Later story fixtures restore
RAM preferences before autosave. Runtime transport reuses TCP connections and
waits for native pause after asynchronous frame steps.

## Integration work remaining

The registry's protected-byte stop is expected and requires the integration owner
to use the verified Studio union, explicitly merge the pinned source in an
isolated integration checkout, refresh C import receipts under lock, build the
canonical candidate and cold-boot that exact artifact. The primary dirty checkout
must not be reset/stashed/overwritten to force a fast-forward. Final candidate
validation and final integration receipt will be recorded separately. An isolated
build or automatic source merge alone does not close this handoff.
