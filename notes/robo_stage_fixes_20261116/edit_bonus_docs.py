import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

C = 'decomp/port_integration/readable/ce_callback_adaptations.c'
sub(C, '''void CE_PortedStageBonusUpdate(void)
{
    if(*(u8 *)0x8005FC91) {''', '''void CE_PortedStageBonusUpdate(void)
{
    /* NEW CE 2026-11-16 (word 2, the load-delay slot): g_StageEventCueChanged = 0, so Exe_FrameUpdateA (80013BE4)
     * never starts a stage-event camera shot (800180E4) from mode/slot bytes no ported stage fills. */
    *(u8 *)0x8005FB64=0;
    if(*(u8 *)0x8005FC91) {''')
D = 'docs/PORTING_BAG1.md'
sub(D, '''  (`tools/test_stage_bonus_bridge.py` checks it; add the stage there). Stage transformations (FC93) stay out.
''', '''  (`tools/test_stage_bonus_bridge.py` checks it; add the stage there). Stage transformations (FC93) stay out.
  **No stage-event camera (2026-11-16):** the same callback clears `g_StageEventCueChanged` (8005FB64). The bonus
  starts the group-2 event timeline; every cue change raises that flag in StageEvent_Update (8002FC80), and on the
  next frame Exe_FrameUpdateA (80013BE4) plays Camera_StartStageEventShot (800180E4) from mode/slot/length bytes
  (8005FBA8/A1/AA) that only native stage callbacks fill. On a ported stage that played a stale shot from an earlier
  native stage ("the camera completely breaks when the Groove bars activate"). Any new stage that writes its own
  callback must clear the flag too, unless it fills those three bytes with its own valid shot.
''')
print('ok')
