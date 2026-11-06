# Shared gameplay/port checkpoint, 2026-11-04

Work in progress on codex/gameplay-fixes-20261103. Canonical independent dirty
work is preserved. Capacity and the explicit completed Gas-O art handoffs are
included. The completed candidate validation is now in FINAL_HANDOFF.md/FINAL.json;
this file retains the implementation checkpoint and its coverage boundaries.
No publication or push.

The shared HUD suppresses native/CE bar flashes and fourth-box bounce during
unavailable commands/recovery. Current layout restores retail Combo/freeze y166,
blue Attack R1 below the fourth timing indicator, and red Dodge L1 above it.
Dodge appears on the incoming response bar's third/fourth beats; Attack becomes
Parry during that window. Only the binding bounces. Explicit nonzero remaps stay
truthful; both L1 and R2 remain default Dodge, with one displayed L1 binding.
Attack/Parry requires stock and usable commands; outgoing attacks, knockdown,
unavoidable victim holds and solo exclusions suppress it with an8tick fade.
The solo fade starts12ticks before the two-beat boundary to clear the buffered
image too. Native retail seven-row name glyphs/CLUTs are reused. PARRY occupies
verified empty row240. All old atlas pixels/resources remain exact.

The actor-scale helper now scales model reference offsets with the enlarged
mesh; native+1538 is camera height. Original8002B40C/80014068 excerpts, annotations
and context packs are reconciled. Hamm reuses his mapped scale helper instead of
duplicating it in camera.c (2244/2544bytes); other stages retain local helpers.
The generated report's old duplicate absolute symbols were corrected without
changing four generated camera blocks. Native Kitty win clip94 reached143/144,
with the raised arm/head visible in the inspected result shots. Other victory
variants/shot seeds remain untested; no early clip stop was reproduced.

Campaign loading-map buttons lose only their outer dark shadow in build copies.
Native35x21records, CLUT copies, connectors and other pixels remain exact. The
ordinary1P Pinky diamond capture shows the corrected corner. This location is
neither Stage Select nor the VS logo.

Kitty's bounded claw hold parks at7000after crossing the native ceiling on a
ported stage, retaining the original ascent threshold/release timing. Four
side/costume overlays execute against their native counterparts; normal P1 Kitty
vs Pinky on Pinky's stage was cold-boot verified offscreen at hold, with return
after release. P2 normal and alternate costumes are now also verified against
P1 Pinky on that stage. Both have112sampled high-hold frames and return both
permanent/spawn Y anchors to0. The first few lift frames can still show Pinky's
last boot exiting; later settled hold frames are fully offscreen. Additional
ported-stage P2 checks now also pass on Frida, Hamm, Gas-O, Heat and Strike.
The normal P2 holds span60..144sampled frames, all selected settled captures
hide Pinky, and both permanent/spawnY anchors return to0. P1 alternate Kitty on
Pinky also passes (114high-hold frames). claw_coverage.json binds eight native
runs to their video/trace hashes. The first attempted slot18was RANDOM, not a
Heat check, and slot19was invalid; neither is counted. Correct Heat/Strike
checks use registry slots1/5 and assert actual stage IDs17/18 before confirming.

The movement guard preserves native ending origins via the installed camera
predicate, while ported stages/imported dancers keep soft limits. Native Kitty
ending retained Z-4550and completed. The widescreen packet allocator stays in
the finished frame half, fixing the reproduced ending GPU self-link. Fever's
stub has a reserved152byte allocation, outside g_SaveBackupB; native full Kitty
campaign0..7, Fever and ending completed on the earlier fixed disc. All temporary
pool fields are restored before autosave. Original card preferences were restored
through native Options after the first fixture's unintended pool save; no card
was reset/replaced, and the legitimate clear flag is retained.

The additional CONTINUE fault used the unaligned CE pillarbox DISPENV527DA.
Original libgpu48840loads env+16 with lw; native BadVAddr527EA and an execution
regression match. The record is now word-aligned at527DC (32/36reserved bytes).
Current ordinary1P loss/CONTINUE completed its countdown to title6/7, card unchanged.

Hamm's authored limited ADPCM raises decoded RMS3.386dB while reducing modeled
saturation. Frida240, Heat185, Strike251, Pinky255, Hamm255, Gas-O165 preserve track
routing. All65536master/table byte pairs match native arithmetic. Native Frida,
Hamm and Heat applied-level/audio captures passed on the earlier combined disc.
The final-song camera holds from BeatAheadIndex>ChartTotalBeats; native Hamm held
its end pose through phase4. Broader Hamm instability and Pinky left-edge black
particles still need targeted native checks and are not declared solved.

Current disc: BAG2_build/tests/gameplay-fixes-20261103/hud_names/BAG2CE_USA.cue
SHA256 b661c4532ca88bd207657dd438da51180f81e9f8ddad4b8076593a871d35f687.
CURRENT_BUILD.json and CURRENT_PORT_COMPATIBILITY.json identify the artifact.
Build:326port,12widescreen,3Options checks; focused HUD:46passed.
Native: vs_mix_counter, mix_arrow_sweep, solo_fade_render_lead, continue_aligned,
campaign_pinky_icons_fixed and kitty_pinky_win_pose_geometry_win retain precise
coverage/hashes. The Mix runs include1200distinct clocks/two real attacks plus a
2400clock/142edge phase sweep, with no arrow-caused P2 red input markers. This is
non-reproduction, not a generic mask replacement. Hardware is untested.

Full-song native widescreen runs on Pinky (26940points) and Hamm (18060points)
completed win/Fever to exit state33. Their28/21sampled pre-result phase4poses
each stay exact; both spawnY values and ordinary-dance permanentY remain0.
The GPU scans found0references from other effects to the added HUD lettering.
Eight reviewed full-frame movie samples per stage did not reproduce Pinky's
black left-edge particles or establish another Hamm camera fault. These are
limited non-reproductions, not fixes for every reported case. Capture/trace
hashes and precise coverage are in each *_full_watch/results.json.

Final canonical candidate build, union of affected native checks, any remaining
Studio reconciliation and sealed batch finalization remain pending. Primary
DuckStation2346 is the explicitly authorized runtime; never take other clients'
endpoints. Task-local runtime_http.py prevents ephemeral TCP-port exhaustion.
