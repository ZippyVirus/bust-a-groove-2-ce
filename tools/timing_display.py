"""Compile and guard-import the timing HUD into the existing Studio Game Flow.

No overlay growth, new archive entries, changed baselines, or unallocated RAM.
Six existing HUD routines are compiled together; their reclaimed instruction
space holds the shared feedback functions and 42 bytes of writable state/config.
"""
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import time

from ce_c_functions import toolchain
from hamm_studio import Plan, request

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / 'decomp/timing_display/timing_display.c'
# 2026-11-17 combat rebalance Phase 0: Match_UpdateFrame D6 (the bar judgement) as compiled C,
# linked with the HUD unit. Extra per-file flags: relayout.py ends a value at a call (o32), so
# interprocedural register allocation must not keep a lui value live across a same-unit call.
MATCH_JUDGE = ROOT / 'decomp/game_flow/match_judge/match_judge.c'
COMMAND_SELECT = ROOT / 'decomp/game_flow/match_judge/command_select.c'
LAMP_METER = ROOT / 'decomp/game_flow/match_judge/lamp_meter.c'
PRACTICE_SCREENS = ROOT / 'decomp/game_flow/match_judge/practice_screens.c'
HUD_POPUP = ROOT / 'decomp/game_flow/match_judge/hud_popup.c'
HUD_POPUPS = ROOT / 'decomp/game_flow/match_judge/hud_popups.c'
MATCH_FLOW = ROOT / 'decomp/game_flow/match_judge/match_flow.c'
RETRY_MENU = ROOT / 'decomp/game_flow/match_judge/retry_menu.c'
# NEW CE combat rebalance (Phase 1): the attack meter (plan 5). Values from tools/combat/combat_tuning.json.
COMBAT = ROOT / 'decomp/game_flow/match_judge/combat.c'
METER_HUD = ROOT / 'decomp/game_flow/match_judge/meter_hud.c'
# 2026-11-18, for space: the rest of Match_UpdateFrame (everything but D6) as compiled C.
MATCH_FRAME = ROOT / 'decomp/game_flow/match_judge/match_frame.c'
MATCH_SETUP = ROOT / 'decomp/game_flow/match_judge/match_setup.c'
MATCH_LOAD = ROOT / 'decomp/game_flow/match_judge/match_load.c'
MATCH_BSS = ROOT / 'decomp/game_flow/match_judge/match_bss.h'
# Rebuilt native routines (2026-11-18): -fschedule-insns fills more load/branch delay slots (smaller).
# -fno-aggressive-loop-optimizations / -fno-strict-aliasing: retail indexes run past small arrays
# (LampMeter's relight writes lit[3]); GCC must not assume they stay in bounds.
REBUILT = ['-fno-ipa-ra', '-fschedule-insns', '-fno-aggressive-loop-optimizations', '-fno-strict-aliasing',
           '-fno-jump-tables',  # the relink cannot follow a value into an indirect jump
           '-fno-zero-initialized-in-bss',  # zero state as data: a NOBITS section cannot open a slot (ld)
           '-mno-check-zero-division']      # no trap after each division (2026-11-19, 532 bytes): no reachable state
                                            # divides by zero (the differential tests keep divisors as play makes them)
# NEW CE units (2026-11-19, Phase 3 space): measured smaller this way, and smaller pieces pack into the pool's gaps.
# Per unit (2026-11-19, for the groove bar's space): the option set measured smallest for each unit
# (-fno-expensive-optimizations A, -fno-thread-jumps B, -fno-move-loop-invariants C, -fno-tree-loop-im and
# -fno-tree-sink D); about 880 bytes together. Behaviour is pinned by the differential and unit tests.
_A, _B, _C, _D = (['-fno-expensive-optimizations'], ['-fno-thread-jumps'], ['-fno-move-loop-invariants'],
                  ['-fno-tree-loop-im', '-fno-tree-sink'])
# P4 space round (2026-11-22): a greedy search per unit over 24 more pure optimisation switches (adding or dropping one
# at a time while the unit shrinks; notes/combat_rebalance_20261117/SPACE.md) chose these extra sets. Never
# -fno-optimize-sibling-calls: plain calls where tail calls were left a returned register live for the relink's data
# flow (relayout: Game Flow lui 8009D62C, FeverTime_Update, 'unexplained use').
_E = ['-fno-caller-saves', '-fno-tree-ter']
# Rebel's Guard round (2026-11-22, same one-switch search): -fno-tree-loop-optimize on match_judge.c (-96 bytes),
# combat.c and match_flow.c, -fno-thread-jumps on match_load.c. Guard crack round (2026-11-23): -fno-tree-forwprop on
# meter_hud.c (about -108), combat.c (-28), lamp_meter.c (-40), hud_popup.c (-4); -fno-cse-follow-jumps on match_load.c (-8)
# and match_judge.c (-4).
SOURCES = {SOURCE: [], MATCH_JUDGE: REBUILT + _A + _C + ['-fno-ivopts', '-fno-tree-tail-merge', '-fno-gcse', '-fno-tree-vrp',
                                             '-fno-tree-loop-optimize', '-fno-cse-follow-jumps', '-fno-shrink-wrap'],
           COMMAND_SELECT: REBUILT + _C,
           LAMP_METER: REBUILT + _C + _D + _E + ['-fno-ipa-cp', '-fno-tree-forwprop'],
           PRACTICE_SCREENS: REBUILT, HUD_POPUP: REBUILT + ['-fno-tree-forwprop'],
           HUD_POPUPS: REBUILT + _C + _D + ['-fno-tree-ter'],
           MATCH_FLOW: REBUILT + _B + _C + _E + ['-fno-tree-dominator-opts', '-fno-tree-loop-optimize'],
           RETRY_MENU: REBUILT + ['-fno-tree-tail-merge'], COMBAT: REBUILT + ['-fno-inline-functions-called-once', '-fno-tree-loop-optimize',
                                                  '-fno-tree-forwprop'] + _A + _C +
                   # fair-lottery round (2026-11-25, the same one-switch search): -72 bytes
                   ['-fno-tree-ter', '-fno-tree-tail-merge', '-fno-tree-dominator-opts', '-fno-thread-jumps',
                    '-fno-tree-sink', '-fno-if-conversion2', '-fno-tree-slsr'],
           METER_HUD: REBUILT + ['-fno-inline-small-functions'] + _A + _C + ['-fno-tree-tail-merge', '-fno-tree-loop-im',
                                                                        '-fno-tree-forwprop', '-fno-tree-vrp',
                                                                        '-fno-tree-dominator-opts', '-fno-thread-jumps',
                                                                        '-fno-tree-sink', '-fno-shrink-wrap',
                                                                        '-fno-if-conversion2'],
           MATCH_FRAME: REBUILT + _A + _C + ['-fno-tree-sink', '-fno-caller-saves', '-fno-tree-tail-merge',
                                             '-fno-tree-loop-optimize'],
           MATCH_SETUP: REBUILT + _A + _C + _D, MATCH_LOAD: REBUILT + _A + _B + ['-fno-cse-follow-jumps', '-fno-tree-vrp', '-fno-shrink-wrap']}
WORK = ROOT / 'BAG2_build/generated/timing_display'
RECEIPT = ROOT / 'decomp/timing_display/imported.json'
SLOTS = [
    ('Hud_ScoreColorForScore', 0x800946D8, 0x46C),
    # Native body ends at 95003, not 94F03 (raw decompile and instructions).
    ('Hud_DrawScore', 0x80094B44, 0x4C0),
    ('Hud_DrawButtonPopup', 0x800958F4, 0x69C),
    # Retail TimingGauge_Draw has exactly one caller, the replaced row below.
    # Its old entry need not survive; the new C calls the relocated symbol.
    ('Hud_DrawCommandFrame', 0x80097DA0, 0x434),
    ('Hud_DrawCommandRow', 0x800981D4, 0x43C),
    ('Hud_AddResetDrawMode', 0x80098610, 0x98),
    ('PolyGT4_DrawGradientRect', 0x80095520, 0x1E4),
    ('PolyGT4_DrawGradientRectMirrored', 0x80095704, 0x1F0),
    # 2026-11-18: the stock draws moved to meter_hud.c (bodies Meter_StockP1/P2); callers use the native
    # entries (BINDINGS Hud_DrawAttackStockP1/P2), so the HUD unit never calls into a later unit.
    ('Meter_StockP1', 0x80095004, 0x1EC),
    ('Meter_StockP2', 0x800951F0, 0x1E4),
    ('Hud_DrawScorePanelP1', 0x80093FA4, 0x158),
    ('Hud_DrawScorePanelP2', 0x800940FC, 0x150),
    ('Hud_UpdateScorePanelColors', 0x8009424C, 0x48C),
    (None, 0x800953D4, 0x14C),                    # Hud_AnimateAttackStock: static in meter_hud.c now
    # 2026-11-05: the five result-banner constructors (only jal callers in
    # Hud_DrawMatchOverlay) are one table plus 8-byte native entries, packet-
    # identical to retail (test_timing_display.py). Exact instruction ranges.
    ('Result_DrawLose1P', 0x80092FB8, 0x228),
    ('Result_DrawWin1P', 0x800931E0, 0x224),
    ('Result_DrawP1Wins', 0x80093404, 0x21C),
    ('Result_DrawP2Wins', 0x80093620, 0x220),
    ('Result_DrawDraw', 0x80093840, 0x114),
    # 2026-11-12 song title: the READY and GO banners join the banner table, and the
    # STAGE label is drawn by the fading glyph writer. Exact instruction ranges
    # (hud_words_banners_panels.c); each has one caller, Match_UpdateFrame section F.
    ('Hud_DrawReady', 0x80092A10, 0x118),
    ('Hud_DrawGo', 0x80092B28, 0x11C),
    ('Hud_DrawStageNumber', 0x80092C44, 0x144),
    # 2026-11-13: room for the song title. Four native HUD routines rebuilt as compact C
    # with retail-identical packets (test_song_title.py); exact instruction ranges, each
    # entry kept. RetryMenu_Draw stops before the separate `jr ra` stub at 800962EC.
    ('Continue_DrawGameOver', 0x80092E78, 0x140),
    ('Hud_DrawJitterWord', 0x80092818, 0x1F8),
    ('PolyFT4_DrawScaledCenteredY85', 0x800919F8, 0x208),
    ('RetryMenu_Draw', 0x80095F90, 0x35C),
    # 2026-11-18: all of Match_UpdateFrame (8009A058..8009D593) is compiled C: match_frame.c (body
    # Match_Frame, entry kept for the main executable's caller 8001E498 and GameFlow_Update) with its
    # bar judgement D6 in match_judge.c. It held, until then, the CE_IntroHud block (2026-11-12), the D6
    # stub and room (2026-11-17), the CPU LEVEL flags (2026-10-28) and the timing hooks: match_frame.c
    # makes those calls itself. No branch, jump or data word outside it points into it (scan of every
    # Game Flow word, 2026-11-18), and its phase table 8008F7D4..8008F7FB is read only from 8009A0C4.
    ('Match_Frame', 0x8009A058, 0x8009D594 - 0x8009A058),
    # Match_ResetState, Chart_Load and Cpu_AdvanceCommandInput (match_setup.c), entries kept. Their CE edits
    # (ABSORBED) are made by the C; Cpu_AdvanceCommandInput's switch table 8008F7BC is read only by it.
    ('Match_Reset', 0x80099748, 0x8009999C - 0x80099748),
    ('Chart_Read', 0x8009999C, 0x80099B5C - 0x8009999C),
    ('Cpu_StepInput', 0x80099DC0, 0x8009A058 - 0x80099DC0),
    # VsMatch_LoadScene and Practice_LoadScene: one body (match_load.c), 8-byte entries; their song-title
    # call sites are made by the C (ABSORBED).
    ('VsMatch_Load', 0x80099B5C, 0x80099DC0 - 0x80099B5C),
    ('Practice_Load', 0x8009D824, 0x8009DB04 - 0x8009D824),
    # 2026-11-19, for the groove bar's space: Match_Prepare (the 1P setup) joins them; its entry jumps to
    # OnePlayer_Load (the opponent pick, then the shared load).
    ('OnePlayer_Load', 0x800962F4, 0x800966A4 - 0x800962F4),
    # 2026-11-18, for space: native routines rebuilt as compact C (decomp/game_flow/match_judge/),
    # exact instruction ranges, entry kept as j body / nop. No CE edits and no references into them.
    ('Command_SelectNext', 0x80099280, 0x4C8),
    # Reached only through LampMeter_Handlers (8009EB18); their switch tables 8008F6C4/8008F6FC go unread.
    ('LampMeter_Update', 0x8008FA3C, 0xB7C),
    ('LampMeter_UpdateMatchFinale', 0x800905B8, 0x8F0),
    ('LampMeter_Init', 0x8008F864, 0x1D8),        # one caller, Hud_ResetMatchState (80093A9C)
    # Their two switch tables (8008F6C4..8008F6D7 and 8008F6DC..8008F6F7; 8008F6FC..8008F727) and the
    # zero words between them: read only by the replaced native lamp code (hi/lo scan of Game Flow,
    # 2026-11-18; the pop-up table at 8008F72C, read from 80091338, stays). Plain room.
    (None, 0x8008F6C4, 0x68),
    # Practice's HUD column and result screen (one caller each: 8009E694, 8009E360).
    ('Practice_DrawHud', 0x8009DB04, 0x204),
    ('PracticeResult_DrawAndInput', 0x8009DDE0, 0x510),
    # Reached only through PopupJitterFns (8009EA9C); its switch table 8008F744..8008F75B (read only
    # from 80091C2C inside it) becomes room.
    ('HudPopup_JitterGlyph', 0x80091C00, 0x338),
    (None, 0x8008F744, 0x18),
    # The judgement-word pop-ups (hud_popups.c). Only Hud_ResetMatchState (exe 8001E20C; Game Flow
    # 80096494, 80099BC0, 8009D888) and Hud_DrawMatchOverlay (8009D55C) are called from outside; the
    # other routines are called only from inside these ranges (jal scan of every component, 2026-11-18).
    (None, 0x80091128, 0x800919F8 - 0x80091128),  # HudPopup_ResetSide .. HudPopup_DrawGlyph
    (None, 0x80091F40, 0x80092818 - 0x80091F40),  # HudPopup_InitGlyphs, _UpdateGlyphs, _DrawSpinningGlyph
    ('Hud_ResetMatchState', 0x80093954, 0x180),
    ('Hud_DrawMatchOverlay', 0x80093AD4, 0x1CC),
    (None, 0x80093CA0, 0xE8),                     # Hud_DrawBothSides
    # HudPopup_UpdateSide's state table 8008F72C..8008F73F (read only from 80091338) and the zero word
    # after it.
    (None, 0x8008F72C, 0x18),
    # The match flow (match_flow.c). Callers: GameFlow_Update and Practice_Update through the exe state
    # table (8004F7B4, 8004F7D4); the match-end and Fever steps from Match_UpdateFrame's step calls
    # (8009A138..8009A168); LoopSfx_UpdateFade also from the main executable (8001E734) and natives.
    # Match_Update and PracticeResult_Update have one caller each, inside this unit. FeverTime_Begin
    # (8009901C) stays native: the BAG1 Fever port keeps it retail and the port gate checks it.
    ('GameFlow_Update', 0x80096E04, 0x4B8),
    (None, 0x800966A4, 0x228),                    # Match_Update
    ('MatchEnd_DecideWinner', 0x800988CC, 0x638),
    ('MatchEnd_WaitIdleAndBranch', 0x80098F04, 0x118),
    ('FeverTime_Update', 0x80099190, 0xE0),
    ('Practice_Update', 0x8009E5D0, 0x2DC),
    (None, 0x8009E2F0, 0x278),                    # PracticeResult_Update
    ('LoopSfx_UpdateFade', 0x80097834, 0x278),
    # Second batch (match_flow.c), 2026-11-18. Entries the natives, the exe or the state tables call:
    ('Match_StopAudio', 0x80096A58, 0x3C),
    ('LoopSfx_StartPair', 0x800976E4, 0x94),
    ('LoopSfx_FadeSwell', 0x80097778, 0x3C),
    ('LoopSfx_FadeUp', 0x800977B4, 0x40),
    ('LoopSfx_FadeDown', 0x800977F4, 0x40),
    ('Sfx_PlayQueuedOnBeat', 0x80097AAC, 0x68),
    ('Hiro_PlayVoice', 0x80097B14, 0x12C),
    ('Tier_Update', 0x800986A8, 0x98),            # Score_UpdateTier: D6 calls the native entry (BINDINGS)
    ('Match_StartMusic', 0x80098740, 0xF4),
    ('Match_WaitIntroTime', 0x80098834, 0x30),
    ('Match_WaitBeatIndex', 0x80098864, 0x30),
    ('Match_WaitBeatPassed', 0x80098894, 0x38),
    ('VsMatch_Update', 0x8009D65C, 0x15C),
    ('VsMatch_Init', 0x8009D7B8, 0x6C),
    # ... and rooms: called only from compiled C now.
    (None, 0x80092D88, 0xF0),                     # Continue_DrawCountdown
    (None, 0x8009D594, 0xC8),                     # VsMatch_Exit
    (None, 0x8009DD08, 0xD8),                     # PracticeResult_StartReplayMusic .. _ResetChoice
    (None, 0x8009E568, 0x68),                     # Practice_ExitToMenu
    (None, 0x80090EA8, 0x280),                    # PolyFT4_DrawRotScaledCentered (folded into lamp_meter.c)
    # Three switch tables, now one room: MatchEnd_DecideWinner's 8008F7A4..8008F7BB (read only from 80098910),
    # Cpu_AdvanceCommandInput's 8008F7BC..8008F7D3 (from 80099EFC) and Match_UpdateFrame's 8008F7D4..8008F7FB
    # (from 8009A0C4); hi/lo scan of Game Flow, 2026-11-18.
    (None, 0x8008F7A4, 0x58),
    # The pause menu (retry_menu.c). Pad_ReadPressedCheckConnected keeps its entry: the HUD unit binds the
    # native address (BINDINGS), the pause routines call the body Pad_PressedConnected.
    ('Pad_PressedConnected', 0x80097384, 0xF8),
    ('Pause_CheckOpen', 0x8009747C, 0xB0),
    ('Pause_UpdateMenu', 0x8009752C, 0x180),
]
# Slots added after the HUD unit's placement was fixed: the HUD is packed without them first.
LATE_SLOTS = {0x800962F4, 0x8009A058, 0x80099748, 0x8009999C, 0x80099DC0, 0x80099B5C, 0x8009D824, 0x80099280, 0x8008FA3C, 0x800905B8, 0x8008F6C4, 0x8009DB04, 0x8009DDE0, 0x80091C00, 0x8008F744, 0x8008F864,
              0x80091128, 0x80091F40, 0x80093954, 0x80093AD4, 0x80093CA0, 0x8008F72C,
              0x80096E04, 0x800966A4, 0x800988CC, 0x80098F04, 0x80099190, 0x8009E5D0, 0x8009E2F0, 0x80097834, 0x8008F7A4,
              0x80096A58, 0x800976E4, 0x80097778, 0x800977B4, 0x800977F4, 0x80097AAC, 0x80097B14, 0x800986A8,
              0x80098740, 0x80098834, 0x80098864, 0x80098894, 0x8009D65C, 0x8009D7B8, 0x80092D88, 0x8009D594,
              0x8009DD08, 0x8009E568, 0x80090EA8,
              0x80097384, 0x8009747C, 0x8009752C}
BINDINGS = dict(TimingGauge_TimeToX=0x80097D08,
    TimingGauge_ScaleToPixels=0x80097C98, Tile_AddRect=0x8002E96C,
    PolyFT4_DrawScaledCentered_Exe=0x8002D68C, ButtonGlowColor=0x8009EC44,
    ButtonPopup_X=0x8009EC64, PadJudge_ReadBar=0x80011C3C, Cpu_AdvanceCommandInput=0x80099DC0,
    ScoreColor_Left=0x8009EC00, ScoreColor_Right=0x8009EC14,
    Font_DrawText=0x8001F970, Font_TextWidth=0x8001FD40,
    Match_LoadSharedArchive=0x8001DFAC, Archive_GetChild=0x8001F8CC,
    LoadImage=0x80048234, DrawSync=0x80047F88, rand=0x8004B5DC, SetPolyFT4=0x8004AE6C,
    SetSemiTrans=0x8004AD9C, Pad_ReadPressedCheckConnected=0x80097384)
# Explicit runtime-global bindings, kept separate in compiler relocation pairs.
for _source in [*SOURCES, MATCH_BSS]:
    for _m in re.finditer(r'extern [^;]*?\b(\w+)(?:\[[^\]]*\])*;\s*/\* @0x([0-9A-Fa-f]{8})\b[^*]*\*/',
                          _source.read_text()):
        if BINDINGS.setdefault(_m[1], int(_m[2], 16)) != int(_m[2], 16):
            raise ValueError('Conflicting address for ' + _m[1])
# Callees of match_judge.c: native exe and Game Flow routines at their unchanged entries.
BINDINGS.update(memset=0x8004B5CC, Font_DrawNumber=0x8001FC48, Sfx_StopAll=0x8002CF88, Sound_CloseBanksFrom=0x8002CE88,
    Sound_SetMixLevel=0x8002D574, Frame_EndCleanup=0x8002C9CC, Match_ReplayReset=0x80031E70,
    PolyFT4_DrawRotScaledCentered=0x80090EA8, PadJudge_OpenWindow=0x80011700, PadJudge_FinishBar=0x80011F00, Actor_SendEvent=0x80030600, Actor_StartEffect=0x80019AE0,
    Sfx_Play=0x8002D230, Score_UpdateTier=0x800986A8, Dancer_StartVibration=0x800976AC,
    Hud_DrawNameLabel=0x80093D88, Hud_DrawAttackStockP1=0x80095004, Hud_DrawAttackStockP2=0x800951F0, CompMatrix=0x8004572C, SetTransMatrix=0x80045FDC, RotTransPers=0x800460AC, SetDrawTPage=0x8004AF6C, SetTile=0x8004AEEC, Xa_Update=0x80035AA8,
    Xa_RequestFade=0x80035A80, Xa_ApplyTrackVolume=0x80035BE0, Xa_Play=0x80035760, Sound_UpdateVoiceSlots=0x8002CFCC,
    Frame_Begin=0x8002C7F0, Sfx_PlayInSlot=0x8002D050, Sfx_SetSlotVolume=0x8002D3C0, Actor_GetAnimStatus=0x80027A80,
    Actor_RequestClip=0x80027B10, Fever_LoadStep=0x800313EC, Exe_FrameUpdateA=0x8001361C, Exe_FrameUpdateB=0x8002F1EC,
    Match_Prepare=0x800962F4, GameFlow_FinishMatch=0x80096A94, Match_UpdateFrame=0x8009A058, Pause_CheckOpen=0x8009747C,
    Chart_Load=0x8009999C, Practice_LoadScene=0x8009D824,
    VsMatch_LoadScene=0x80099B5C, Sound_SetReverb=0x8002D494, RotMatrix=0x8004633C, SetRotMatrix=0x80045F4C, ApplyRotMatrixLV=0x80045C3C)
# match_frame.c calls Game Flow routines at their native entries (some are compiled C elsewhere): '_N' names.
BINDINGS.update(Hud_DrawReady_N=0x80092A10, Hud_DrawGo_N=0x80092B28, Hud_DrawStageNumber_N=0x80092C44)  # proof builds
BINDINGS.update(Pause_UpdateMenu_N=0x8009752C, Match_StartMusic_N=0x80098740, Match_WaitIntroTime_N=0x80098834,
    Match_WaitBeatIndex_N=0x80098864, Match_WaitBeatPassed_N=0x80098894, MatchEnd_DecideWinner_N=0x800988CC,
    MatchEnd_WaitIdleAndBranch_N=0x80098F04, FeverTime_Begin=0x8009901C, FeverTime_Update_N=0x80099190,
    Match_SetExitPhase=0x80099270, TimingGauge_BuildTimes=0x80097C40, Hiro_PlayVoice_N=0x80097B14,
    Command_SelectNext_N=0x80099280, LoopSfx_FadeUp_N=0x800977B4, LoopSfx_FadeDown_N=0x800977F4,
    Hud_DrawCommandRow_N=0x800981D4, Hud_AddResetDrawMode_N=0x80098610, Sfx_PlayQueuedOnBeat_N=0x80097AAC,
    Hud_DrawMatchOverlay_N=0x80093AD4, PadJudge_ResetSides=0x80012084,
    Hud_ResetMatchState_N=0x80093954, Xa_Stop=0x800356F8, Frame_ResetGraphics=0x8002CA20, Scene_LoadStep=0x80033324,
    Camera_InitMatch=0x80013E50, Actor_BindData=0x80029088, Chart_Load_N=0x8009999C, Match_ResetState_N=0x80099748,
    LoopSfx_StartPair_N=0x800976E4, CE_DebugScene_LoadStep=0x8002D8D8)
# The four input hooks 8009AC6C/8009ACA4 (PadJudge_ReadBar -> CE_TimingRead) and 8009AC88/8009ACC0
# (Cpu_AdvanceCommandInput -> CE_TimingCpu) and 8009C5EC (Command_SelectNext -> CE_TimingNext) were inside
# Match_UpdateFrame: match_frame.c and match_judge.c make those calls.
CALLS = {
         # 80099958 (Match_ResetState: Command_SelectNext -> Combat_ResetThenSelect, combat rebalance Phase 1)
         # and 80099B20 (Chart_Load: TimingGauge_ScaleToPixels -> CE_TimingScale) are made by match_setup.c.
         # Song title: the match setups load the HUD pack themselves (runtime 2026-11-12:
         # breakpoint on SharedArchive_LoadEntry8 returned to 800964F4 in a 1P match;
         # FUN_8001DFE8 below never ran). 1P, VS and Practice setup, case 1: 80099C14 VS and 8009D8D4
         # Practice are made by match_load.c since 2026-11-18, 800964EC 1P since 2026-11-19.
}
# Song title (2026-11-12). Match_UpdateFrame section F chose the intro banner in
# 8009CCEC..8009CD78 (36 instructions, t in s2, continuing at 8009CD7C). CE_IntroHud
# makes the same choice; until 2026-11-18 the block was: jal CE_IntroHud / move a0,s2 /
# j 8009CD7C / nop. Retail addresses, kept for tools/test_song_title.py.
INTRO_BLOCK = (0x8009CCEC, 0x8009CD7C)
# FUN_8001DFE8's Match_LoadSharedArchive call (Main Executable; its only caller is
# FUN_8001E70C, not the 1P/VS/Practice setups, which are hooked in CALLS above).
MAIN_CALLS = {0x8001E244: ('Match_LoadSharedArchive', 'CE_SongTitle_Load')}
# D6 entry stub (2026-11-17 to 2026-11-18, now history: match_frame.c calls Match_JudgeBar):
# move a0,s2 / jal Match_JudgeBar / move a1,s3 / j 8009C69C / lui v1,0x8006. The differential test still
# enters the judgement this way. s2/s3 hold the two human flags from D5. Section E at 8009C69C reads only v1 = 0x80060000 of
# what D6 leaves (native exit: j 8009C69C / lui v1,0x8006); liveness in
# notes/combat_rebalance_20261117/tools/liveness.py.
D6_STUB, D6_END, D6_RESUME = 0x8009AD30, 0x8009C5FC, 0x8009C69C
# SHA-256 of the Studio bytes 8009AD30..8009C5FB before the first D6 import: retail D6 plus the
# 2026-10-28 CPU LEVEL edits (tools/options_menus/cpu_level.py) and the CE_TimingNext call, all
# of which match_judge.c reproduces. Any other independent edit in D6 stops the import.
# The 25 words that differ from retail there: 8009AD94..8009ADB8, 8009AFB4..8009AFDC (CPU LEVEL),
# 8009B0BC, 8009B178, 8009B1CC, 8009B26C (cpu_level reads), 8009C5EC (CE_TimingNext).
D6_ADOPTED_SHA256 = '47949faeefa2b4791080a32499d158b2639ae4237d0b63f1af324132a2fa7b7f'
# The whole of Match_UpdateFrame before its first import as match_frame.c (2026-11-18): retail, plus the
# CPU LEVEL D5 block below (tools/options_menus/cpu_level.py, 2026-10-28, retired from there) and this
# importer's own earlier regions inside the range (receipt 'regions': the D6 stub and room, the intro
# block and its room, the four input hooks). Anything else there stops the import.
FRAME = (0x8009A058, 0x8009D594)
FRAME_D5 = (0x8009AB40, bytes.fromhex(
    '0680053ca4e6a384b8fba680feff62240100d22c030040142b98060001001224010013242b10030024904202249862020300622c'
    '0a0040100580043c40288424bcff8290bdff839001004224021202002490420201006324021a03002498630225406002'))
# Native ranges replaced by compiled C that carried CE edits the C now makes (2026-11-18):
# start: (end, [(address, CE bytes)], {call site: CE callee}). The call sites were this importer's CALLS.
ABSORBED = {
    FRAME[0]: (FRAME[1], [FRAME_D5], {0x8009AC6C: 'CE_TimingRead', 0x8009ACA4: 'CE_TimingRead',
                                      0x8009AC88: 'CE_TimingCpu', 0x8009ACC0: 'CE_TimingCpu'}),
    0x80099748: (0x8009999C, [(0x80099804, bytes.fromhex('51fb6190')), (0x800998E0, bytes.fromhex(
        '2600a0a43100a0a00900a0a00a00a0a00b00a0a00c00a0a00d00a0a00e00a0a00f00a0a01000a0a01100a0a01200a0a01300a0a0'
        '1400a0a01500a0a00580023c4028422421104700bcff4290ff000324020043143000a2a03000a1a0000000000000000000000000'))],
        {0x80099958: 'Combat_ResetThenSelect'}),
    0x8009999C: (0x80099B5C, [], {0x80099B20: 'CE_TimingScale'}),
    0x80099DC0: (0x8009A058, [(0x80099E70, bytes.fromhex('30002392'))], {}),
    0x80099B5C: (0x80099DC0, [], {0x80099C14: 'CE_SongTitle_Load'}),
    0x8009D824: (0x8009DB04, [], {0x8009D8D4: 'CE_SongTitle_Load'}),
    # Match_Prepare's Studio edits: 800963E4 jal 8002DB10 (visual identity), 80096564 jal 8002D944
    # (CE_SelectedStage), 80096574 / 80096584 jal 8002D8D8 (CE_DebugScene_LoadStep, low halves).
    0x800962F4: (0x800966A4, [(0x800963E4, bytes.fromhex('c4b6000c')), (0x80096564, bytes.fromhex('51b6000c')),
                              (0x80096574, bytes.fromhex('36b6')), (0x80096584, bytes.fromhex('36b6'))],
                 {0x800964EC: 'CE_SongTitle_Load'}),
}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def roster_state():
    """g_Roster[2] (the roster character bound to slots 25/26), a final-link address in the freed RAM
    (tools/roster.py, native_tables RESERVED 'RosterState'). combat.c reads it to identify a roster character's
    effect module (combat rebalance P4 group A, 2026-11-22)."""
    import native_tables
    native_tables.layout()
    return native_tables.reserved('RosterState')


def inputs():
    paths = [SOURCE, SOURCE.with_name('song_title_data.h'), Path(__file__), MATCH_JUDGE, COMMAND_SELECT, LAMP_METER, PRACTICE_SCREENS, HUD_POPUP, HUD_POPUPS, MATCH_FLOW, RETRY_MENU, RETRY_MENU.with_suffix('.h'), COMBAT, COMBAT.with_suffix('.h'), METER_HUD,
        MATCH_FRAME, MATCH_SETUP, MATCH_LOAD,
        COMBAT.with_name('combat_tuning.h'), COMBAT.with_name('combat_fx.h'), COMBAT.with_name('bag2ce.h'), ROOT/'tools/combat/combat_tuning.json', MATCH_BSS, ROOT/'tools/options_menus/remap_policy.h', *[ROOT/'decomp/game_flow/readable'/s for s in
        ('bag2_game_flow_types.h', 'game_flow_globals.h', 'bag2_game_flow_externals.h')]]
    out = {str(p.relative_to(ROOT)).replace('\\', '/'): digest(p.read_bytes()) for p in paths}
    out['native_tables:RosterState'] = f'{roster_state():08X}'
    return out


class _PackBudget(Exception):
    pass


def pack_fallback(items, capacities, tries=200000):   # stops at the first seed that fits: 4,000 until 2026-11-19; a pool with 56 bytes free needed ~10,000 seeds, a mutant build of it up to ~150,000 (17 s)
    """Seeded best-fit decreasing (2026-11-19, combat rebalance Phase 3): try 0 is plain best fit; later tries
    pick among the three tightest slots that fit. Deterministic; the same whole-section rule as pack()."""
    import random
    for seed in range(tries):
        rng, caps, bins = random.Random(seed), list(capacities), [[] for _ in capacities]
        for name, size in items:
            fit = sorted((k for k in range(len(caps)) if caps[k] >= size), key=lambda k: caps[k])
            if not fit:
                break
            k = fit[0] if seed == 0 else rng.choice(fit[:3])
            caps[k] -= size; bins[k].append(name)
        else:
            capacities[:] = caps
            return bins
    return None


def pack(items, capacities, budget=None):
    """Place whole compiler sections. Never split instructions or spill a slot. With `budget`, an exact
    search that has not finished after that many steps hands over to pack_fallback (a near-full pool makes
    the exact search exponential); without it (the HUD unit) the exact search alone decides, as before."""
    items = sorted(items, key=lambda p: -p[1])
    bins = [[] for _ in capacities]
    failed=set()
    start, steps = list(capacities), [0]
    def visit(i):
        steps[0] += 1
        if budget is not None and steps[0] > budget:
            raise _PackBudget
        if i == len(items):
            return True
        key=(i,tuple(sorted(capacities)))
        if key in failed:return False
        name, size = items[i]; seen = set()
        for k in sorted(range(len(capacities)), key=lambda k: capacities[k]):
            if capacities[k] < size or capacities[k] in seen:
                continue
            seen.add(capacities[k]); capacities[k] -= size; bins[k].append(name)
            if visit(i+1):
                return True
            bins[k].pop(); capacities[k] += size
        failed.add(key)
        return False
    if sum(n for _,n in items)<=sum(capacities):
        try:
            if visit(0):
                return bins
        except _PackBudget:
            capacities[:] = start
            found = pack_fallback(items, capacities)
            if found is not None:
                return found
    raise ValueError(f'Timing HUD needs {sum(n for _,n in items)} bytes; cannot fit reviewed slots')


def compile_code(work=None, override=None, defines=()):
    """Compile and place all units. `work` and `override` ({source: replacement path}) are for
    tests (tools/test_match_judge_decomp.py); the importer uses the defaults. `defines` (proof builds,
    tools/prove_game_flow.py) adds compiler flags such as -DBAG2CE=0: the vanilla USA routines."""
    WORK = work or globals()['WORK']; override = override or {}
    WORK.mkdir(parents=True, exist_ok=True); tc = toolchain()
    obj, elf, ld = WORK/'timing.o', WORK/'timing.linked', WORK/'timing.ld'
    flags = ['-march=r3000','-mtune=r3000','-mabi=32','-msoft-float','-mno-abicalls',
        '-fno-pic','-G0','-Oz','-std=c11','-ffreestanding','-fno-builtin','-fno-common',
        '-fno-stack-protector','-fno-unwind-tables','-fno-asynchronous-unwind-tables',
        '-ffunction-sections','-fdata-sections','-fno-ipa-sra','-Wall','-Werror',
        f'-DROSTER_STATE=0x{roster_state():08X}u', *defines]
    objects, sections = [], []
    for source, extra in SOURCES.items():
        o = obj if source == SOURCE else WORK/(source.stem+'.o')
        subprocess.run([str(tc['gcc']), *flags, *extra, '-c', str(override.get(source, source)), '-o', str(o)], check=True)
        listing = subprocess.check_output([str(tc['objdump']), '-h', str(o)], text=True)
        found = [(m[1], (int(m[2],16)+3)&~3) for m in
            re.finditer(r'\d+ (\.(?:text|rodata|data|bss)\.\S+)\s+([0-9a-f]+)', listing)]
        # A zero-filled (NOBITS) input packed first into a slot that also takes code makes ld warn "type changed
        # to PROGBITS", fatal here, and whether it happens depends on the packing (2026-11-19, a mutant build).
        # The rebuilt units are packed afresh each build, so they may not have one; the HUD unit keeps the
        # placement it always had (its statics included).
        bss = [n for n, z in found if n.startswith('.bss.') and z]
        if bss and source != SOURCE:
            raise SystemExit(f'{source.name}: zero-filled statics {bss}; initialise them (= {{0}}) so '
                             '-fno-zero-initialized-in-bss keeps them in .data')
        # Sections of further units are named per file so that equal names cannot merge;
        # the HUD unit keeps its plain names (and its placement).
        sections += found if source == SOURCE else [(f'{o.name}:{n}', z) for n, z in found]
        objects.append(o)
    # Eight-byte public tail-call wrappers fit directly at their native entry,
    # without a second jump/nop veneer. All reviewed ranges remain unchanged.
    sizes = dict(sections)
    direct = {name for name,_,_ in SLOTS if name and sizes.get('.text.'+name) == 8}
    roots = {'.text.'+name for name in direct}
    # Two stages: the HUD unit is packed into the slots it had before D6 existed, exactly as
    # before (its placement and bytes stay put); further units then fill what is left.
    capacities = [size-8 if name else size for name,_,size in SLOTS]
    late = {i: capacities[i] for i,(_,a,_) in enumerate(SLOTS) if a in LATE_SLOTS}
    for i in late: capacities[i] = 0
    placements = pack([(n,z) for n,z in sections if n not in roots and ':' not in n], capacities)
    for i, room in late.items(): capacities[i] = room
    placements = [a+b for a,b in zip(placements, pack([(n,z) for n,z in sections if ':' in n], capacities, budget=300000))]
    placements = [(['.text.'+name] if name in direct else [])+items
                  for (name,_,_),items in zip(SLOTS,placements)]
    ld.write_text('OUTPUT_ARCH(mips)\n'+''.join(f'PROVIDE({n} = 0x{a:X});\n' for n,a in BINDINGS.items())+
        'SECTIONS {\n'+''.join(
        f'.slot{i} 0x{a:X} : {{ '+('' if n in direct or not n else f'LONG(0x08000000 | (({n} >> 2) & 0x03FFFFFF)); LONG(0); ')+
        ' '.join((f'*{section.split(":")[0]}({section.split(":")[1]})' if ':' in section
                  else f'*{obj.name}({section})')+' . = ALIGN(4);' for section in placements[i])+ ' }\n'+
        f'ASSERT(SIZEOF(.slot{i}) <= 0x{size:X}, "Timing slot overflow")\n'
        for i,(n,a,size) in enumerate(SLOTS))+
        '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .mdebug*) }\n}\n')
    subprocess.run([str(tc['ld']), '--no-undefined', '--fatal-warnings', '-T', str(ld),
        '-Map', str(WORK/'timing.map'), '-o', str(elf), *map(str, objects)], check=True)
    symtext = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]:int(f[0],16) for line in symtext.splitlines()
        if len(f:=line.split())>=6 and len(f[0])==8 and re.fullmatch('[0-9a-fA-F]{8}',f[0])}
    for name,address,_ in SLOTS:
        if name in direct and symbols[name]!=address: raise ValueError('Public HUD entry moved: '+name)
    blobs = {}
    for i,(_,address,size) in enumerate(SLOTS):
        out=WORK/f'slot{i}.bin'
        subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')), '-O','binary',
            '-j',f'.slot{i}',str(elf),str(out)],check=True)
        b=out.read_bytes()
        if len(b)>size: raise ValueError('Compiler output escaped slot')
        blobs[address]=b+bytes(size-len(b))
    if '-DBAG2CE=0' not in defines:   # vanilla proof builds keep retail NameLabel_ClutRowByMode {5, 12, 7}
        blobs[0x8009EBFC]=bytes((5,5,5)) # New CE policy: yellow battle names in all three modes.

    (WORK/'timing.dis.txt').write_text(subprocess.check_output([str(tc['objdump']),'-dr',str(elf)],text=True))
    (WORK/'symbols.json').write_text(json.dumps(symbols,indent=2)+'\n')
    print('Timing code/data plus entry veneers:',sum(n for _,n in sections)+8*(sum(1 for n,_,_ in SLOTS if n)-len(direct)),
          'bytes, capacity',sum(n for _,_,n in SLOTS))
    return blobs, symbols


def hooks(symbols):
    """Game Flow call sites that enter the compiled code."""
    out={address:struct.pack('<I',0x0C000000 | ((symbols[target]>>2)&0x3FFFFFF))
         for address,(native,target) in CALLS.items()}
    return out


def adopted(start, baseline, base, regions):
    """An ABSORBED range as Studio held it before its first import as C: retail, its recorded CE bytes and
    this importer's earlier regions inside it (receipt `regions`, which include the CALLS hooks)."""
    end, words, _ = ABSORBED[start]
    out=bytearray(baseline[start-base:end-base])
    for a,b in [*words,*((int(k,16),bytes.fromhex(v)) for k,v in regions.items())]:
        if start<=a and a+len(b)<=end:
            out[a-start:a-start+len(b)]=b
        elif start<=a<end or start<a+len(b)<=end:
            raise ValueError(f'receipt region {a:08X} straddles {start:08X}..{end:08X}')
    return bytes(out)


def make():
    started=inputs(); blobs,symbols=compile_code(); p=Plan(); name='Game Flow'
    old=json.loads(RECEIPT.read_text()) if RECEIPT.exists() else {}
    comp=next(c for c in p.m['components'] if c['name']==name)
    baseline=Path(comp['baseline']).read_bytes(); base=int(comp['base'],16)
    blobs.update(hooks(symbols))
    def place(name,address,desired,previous,code):
        comp=next(c for c in p.m['components'] if c['name']==name)
        baseline=Path(comp['baseline']).read_bytes(); base=int(comp['base'],16)
        expected=bytes.fromhex(previous) if previous is not None else b''
        expected+=baseline[address-base+len(expected):address-base+len(desired)]
        current=p.get(name,address,len(desired))
        if previous is None and address in ABSORBED and name=='Game Flow':
            # first import of this range as C: it must hold exactly retail plus its recorded CE edits
            expected=adopted(address,baseline,base,old.get('regions',{}))
            if current not in (expected,desired):
                raise ValueError(f'{address:08X} differs from retail + its recorded CE edits; reconcile before import')
        if current not in (expected,desired):
            raise ValueError(f'Independent Studio edit at {address:08X}; reconcile before import')
        p.put(name,address,desired,'Timing HUD C and native result/input hooks',code)
    for address,desired in blobs.items():
        place(name,address,desired,old.get('regions',{}).get(f'{address:08X}'),address!=0x8009EBFC)
    main={}
    for address,(native,target) in MAIN_CALLS.items():
        main[address]=struct.pack('<I',0x0C000000 | ((symbols[target]>>2)&0x3FFFFFF))
        if p.get('Main Executable',address,4) not in (main[address],
                struct.pack('<I',0x0C000000 | ((BINDINGS[native]>>2)&0x3FFFFFF)),
                bytes.fromhex(old.get('main_regions',{}).get(f'{address:08X}','00'*4))):
            raise ValueError(f'Main Executable {address:08X} is not the expected call; reconcile before import')
        p.put('Main Executable',address,main[address],'Song title HUD pack hook',True)
    receipt=dict(schema=1,inputs=started,symbols=symbols,
        regions={f'{a:08X}':b.hex() for a,b in blobs.items()},
        main_regions={f'{a:08X}':b.hex() for a,b in main.items()},
        compiler_sha256=digest(toolchain()['gcc'].read_bytes()),
        elf_sha256=digest((WORK/'timing.linked').read_bytes()))
    (WORK/'import_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
    (WORK/'imported.next.json').write_text(json.dumps(receipt,indent=2)+'\n')
    return p


def verify_import():
    if not RECEIPT.exists(): return None
    receipt=json.loads(RECEIPT.read_text())
    if receipt['inputs']!=inputs():
        raise ValueError('Timing HUD C changed since Studio import; run tools/timing_display.py --apply and export Studio')
    p=Plan()
    for a,h in receipt['regions'].items():
        b=bytes.fromhex(h)
        if p.get('Game Flow',int(a,16),len(b))!=b:
            raise ValueError('Timing HUD export differs from imported C at '+a)
    for a,h in receipt.get('main_regions',{}).items():
        if p.get('Main Executable',int(a,16),4)!=bytes.fromhex(h):
            raise ValueError('Song title HUD pack hook missing from the export at '+a)
    return dict(inputs=receipt['inputs'],elf_sha256=receipt['elf_sha256'])


def record_annotations(receipt):
    symbols=receipt['symbols']; functions=[]; labels=[]
    for n,a in symbols.items():
        if (n.startswith(('Hud_','PolyGT4_','Result_Draw','HudPopup_')) or n.startswith('CE_Timing') and n not in ('CE_TimingState','CE_TimingMode')
            or n in ('CE_SongTitle_Load','CE_IntroHud','fade_sprite','note_quad','texture_window','song_note','glyphs','stage_number','prim')
            or n in ('rect','gradient','marker','partial','tick','feedback_enabled','TimingGauge_Draw','command_frame','score_panel',
                     'hint_save','action_label','action_hints','hint_word','fade_step','banner','hud_shake','hud_panel','hud_sprite','attack_stock')):
            name='CE_C_'+n if n.startswith(('Hud_','PolyGT4_','Result_Draw','HudPopup_')) or n=='TimingGauge_Draw' else n if n.startswith('CE_') else 'CE_Timing_'+n.capitalize()
            functions.append(dict(entry=f'{a:08X}',name=name,confidence='Confirmed',
                comment='Compiled implementation in timing_display.c; native clock and judgement are authoritative.',
                evidence='Guarded Studio import, compiler symbols, MIPS GPU-packet differential tests.'))
    for n in ('CE_SongTitle','note_pieces','CE_TimingState','CE_ActionHints','CE_TimingMode','CE_PracticeTimingMode','flash_colors','rainbow_hues','button_masks','command_icons','hint_words','hint_rgb','banners','score_thresholds','guidance_scale','miss_words'):
        labels.append(dict(at=f'{symbols[n]:08X}',name=n,confidence='Confirmed',
            comment='Timing feedback data: two 20-byte state records; global mode 0 OFF, 1 PARTIAL, 2 FULL; Practice override defaults to FULL.'))
    annotation=dict(schema=1,about='Computed compiler symbols for the guarded timing HUD import.',
        types_header='../game_flow/readable/bag2_game_flow_types.h',types_category='/BAG2CE_GameFlow',
        globals=[],externals=[],sections=[dict(component='Game Flow',program='/CE Workspace/Game Flow',
            functions=sorted(functions,key=lambda f:f['entry']),flow_overrides=[],comments=[],labels=labels)])
    (SOURCE.parent/'annotations.json').write_text(json.dumps(annotation,indent=2)+'\n')


if __name__=='__main__':
    plan=make()
    if '--apply' in sys.argv:
        for component,changes in plan.changes.items():
            path=next(c for c in plan.m['components'] if c['name']==component)['project_path']
            print(request('patch_bytes',project='BAG2CE_Studio',path=path,
                changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes])))
            for attempt in range(8):
                try:
                    print(request('save_program',project='BAG2CE_Studio',path=path))
                    break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt==7: raise
                    time.sleep(.5)
        RECEIPT.write_bytes((WORK/'imported.next.json').read_bytes())
        record_annotations(json.loads(RECEIPT.read_text()))
    elif '--offline' in sys.argv:
        # Branch-isolated work (docs/MULTI_LLM_WORKFLOW.md): the same guarded plan, written into
        # this checkout's patches/ghidra/edits.json and receipt only. Canonical Studio is untouched
        # and must receive these bytes through the integration owner's guarded reconciliation.
        from widescreen import write_offline
        import ce_ghidra
        crlf=b'\r\n' in ce_ghidra.EDITS.read_bytes()[:200]
        write_offline(plan)
        if crlf:                      # keep the committed line endings of the export
            data=ce_ghidra.EDITS.read_bytes().replace(b'\r\n',b'\n')
            ce_ghidra.EDITS.write_bytes(data.replace(b'\n',b'\r\n'))
        RECEIPT.write_bytes((WORK/'imported.next.json').read_bytes())
        record_annotations(json.loads(RECEIPT.read_text()))
        print('wrote patches/ghidra/edits.json and', RECEIPT.name, '(offline)')
