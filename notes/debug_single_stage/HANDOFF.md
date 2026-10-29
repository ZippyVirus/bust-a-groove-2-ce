# Debug Stage Select: one fight and native VS presentation

2026-10-22. Built with Build Edited C through BAG2CE_Studio, exporting the
existing workspace edits and invoking tools/ce_build.py. Original discs,
extracted inputs, Ghidra baselines and the persistent card were preserved.

## Behavior

Debug > Stage Select retains the chosen human character and stage's CPU
opponent. Its loading screen now uses the native two-player VS portraits,
labels, command badges and announcer sequence. Gameplay remains mode 1 with
one human and a CPU; the scene wrapper restores this mode after each native
loader call. Mode 2 is used only synchronously inside that loader.

After the selected match finishes, its debug marker is consumed before
campaign score accumulation, route advancement or clear/unlock processing.
The game queues overlay 4, Options init state 20, then Options update state 21.
The stage override is cleared. A new selection requires returning to Debug.

## Editable C and Studio mappings

- decomp/character_select/readable/character_select/select_flow.c:
  SelectState_ExitFade, complete callable function. A guarded entry jump at
  80090B50 points to checked existing zero padding 800A1900..800A1FFF.
- decomp/game_flow/c_build/debug_match.c:
  GameFlow_FinishMatch (complete function at 80096A94, retail branches retained),
  CE_DebugScene_LoadStep (ordinary o32 wrapper at 8002D8D8), and
  CE_EndingViewerDispatch (complete resident function at 8002ED4C).
- Only the exact old debug-finish fragment 8002D8D8..8002D943 is repurposed.
  CE_SelectedStage at 8002D944 is intact. The original fragment is bypassed by
  the complete C select exit. The importer pins its exact exported old bytes
  and preserved baseline digest before the first C ownership transfer.
- The two native Scene_LoadStep calls in Match_Prepare at 80096574/80096584
  now call the wrapper. Native loader entry 80033324 remains unchanged.
- The ending dispatcher recognizes only marker 1 as Ending Viewer. Marker 2
  requests the picker; marker 3 identifies one active debug battle.
- All four functions are compiled into the disc, raising the allowlist to 32.
  BAG2CE_DebugMatchAnnotations labels/comments the existing Studio programs.
  Changes were saved in Main Executable, Game Flow, Character Select and
  Select Extension. No project reimport or baseline reset was used.

## Runtime evidence

Every test booted through native DuckStation HTTP MCP at port 2346. No emulator
save state or gameplay-RAM write was used. Breakpoints only synchronize
controller input or inspect the native loader/end transition.

- vs_loading.json / vs_loading.png: actual Heat VS Frida screen. At native
  Scene_LoadStep entry, game type 2 and debug marker 3; after loading, game
  type 1 and marker 3. The CPU scored without any P2 controller inputs.
- notes/frida_port_research/debug_single_stage_win.json: all 264 beats were
  played with actual controller buttons. The first command scored 330.
- Final candidate full-song scores: 30,780 / 17,430; winner 1.
- win_return.json: before finish, route node 0 and debug marker 3; after
  return, Options update state 21, node 0, both debug bytes zero, and total
  campaign score unchanged at zero. returned_options.png visibly shows the
  initialized menu, not merely a state-number assertion.
- campaign_regression.json: normal campaign uses native loading type 1 and
  debug marker 0. The completed card's real L2+Start stage-skip command marked
  a win and advanced route node 0 to 1. No score/route RAM was forced. This
  regression preceded the final change of the debug-only return target from
  Options update 21 to Options init 20; the normal campaign branch is identical.
- 26 C compiler/import guard tests passed, including oversized function and
  unbound/internal-call rejection. Successful compilation alone was not used
  as runtime evidence.

An intermediate return reached state 21 with a blank display because Options
initialization was skipped. The final return uses state 20 and was retested by
a second complete 264-beat win, with the visible menu checked. A loader probe
initially stopped after 100 frames; it was extended and the final test cold-
booted again. An expired MCP session was reinitialized after the server rejected
it; the final full-win test completed successfully.

## Limits

No physical console test, full multi-stage campaign clear, defeat/continue
flow test, or two-controller gameplay regression was performed. The native VS
presentation and one-human/CPU fight were tested. Existing Frida attacks and
other unrelated features were not exhaustively retested.

Final tested candidate BIN SHA-256: `15fb3b678d396f2d447dcefa322d07fc8f48385b57c922bdf8add247360c7388`.

## Ending Viewer regression and publication

The published disc's DEBUG > Ending Viewer was entered through normal controls
with Heat selected. It reached state 27/type 5 and consumed marker 1. After its
normal loading delay, ending_viewer.png visibly showed the TV-studio scene and
subtitles; ending_viewer.json records the state/marker. The earlier two-second
sample was still in the loading blackout, so that image alone was not counted
as a rendered-ending pass. This checks launch/rendering, not the entire ending
or all eighteen selections.

Shut down emulation, then published the exact tested candidate as
2026-10-22_debug-single-stage-vs. The previous image was archived by the wrapper.
The published BIN matches SHA-256 15fb3b678d396f2d447dcefa322d07fc8f48385b57c922bdf8add247360c7388.
A cold boot of BAG2_build/BAG2CE_USA.cue mounted the original
BAG2_build/memorycards/BAG2CE.mcd with BASLUS-01159 present. See published_boot.json.
