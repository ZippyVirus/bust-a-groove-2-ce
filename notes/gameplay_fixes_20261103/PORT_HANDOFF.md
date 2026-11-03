# Shared port fixes, local work in progress

The gameplay worktree preserves canonical independent edits. Capacity source
was secured in160a567 and reconciled into6e0aff8. No publication or push.

## All ported stages

The name-font action hints and Combo layout use one shared HUD implementation.
Both finishers and an attack knockdown produced seven dark command-bar packets.
Native 7px name glyphs and blue CLUT12 are used, with one preferred binding per
hint (R1 Attack, R2 Dodge). L1 and R2 remain effective default Dodge bindings.
Explicit nonzero saved mappings are preserved. HUD art occupies verified empty
texels; native atlas pixels and CLUTs are checked byte-exact.

The shared camera now holds from BeatAheadIndex>ChartTotalBeats. Native section
countdown is4ticks early. Holding only phase4 or the actual beat was too late.
Mapped Frida/Hamm were guarded-imported; generated Pinky/Gas-O/Heat inherit the
same source. Hamm native cold boot preserved the last solo through the wait,
then native result flag switched cameras. This does not establish that every
reported Hamm camera instability has been solved.

## Hamm music

The authored Japanese song retains2185 sectors,4404960 stereo samples and the
original coding, subheaders, timing, padding and EOF. Only sound groups and EDC
change. A pinned asset makes normal builds independent of any encoder download.
Decoded RMS rises3.386dB; modeled saturated output samples fall from0.186% to
0.000216%. Recipe/provenance is tools/audio_assets/hamm_level.json. Runtime
confirmation on the combined audio image is pending.

## Frida, Heat and Strike music

The bounded104-byte routing function includes Frida's own track29 setting.
Frida240 and Heat185 follow measured source levels. Strike's existing251 is
preserved; Gas-O165, Pinky255, Hamm255 remain. Full byte arithmetic and routing
cases execute in test_xa_volume.py. Native-table relocation excludes exactly
its g_AddedStageTrack read at80035BF0, with an instruction guard.

## Kitty / Pinky

Kitty claw was visible during real attacks on Pinky in normal costume/P1.
Remaining stages, alternate costume and P2 need coverage. Native ending viewer
completed after the widescreen packet-owner correction and returned to title,
card unchanged. Story completion and ending Z placement are still pending.
Five native campaign wins on a RAM-only Pinky rival-pool fixture were recorded;
a later match was lost at CPU30 vs0, so this is not a complete story test.
Two win-pose MP4 captures and native animation-frame traces are preserved.
No animation-duration change has been made without a reproduced early exit.

## Open coverage

Pinky's left-edge black particles, icon corners/height on the user-described
screen, intermittent P2 Mix direction marks, broad claw/camera coverage and
Kitty full story/ending placement remain open. No generic Mix mask replacement
was made after100 direction-only frames produced no marker. Compilation and
callback tests are not claimed as full feature regression.
