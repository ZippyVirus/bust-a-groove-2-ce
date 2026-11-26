"""Directed differential runs of the retail Game Flow C: forced globals, stack and register arguments, and retail
basic-block coverage (NEW CE tool, 2026-11-26).

    python tools/game_flow_directed.py list [NAME ...]                    # the scenario tables, as data
    python tools/game_flow_directed.py scenarios [NAME ...] [--trials N] [--seed S]
    python tools/game_flow_directed.py stack [NAME --slots N --keep i,j] [--trials N] [--seed S]
    python tools/game_flow_directed.py regs [NAME a1=0..7 a2=0,1,0x100 ...] [--trials N] [--seed S]
    python tools/game_flow_directed.py coverage NAME [...] [--trials N] [--seed S]
    python tools/game_flow_directed.py all [--json decomp/game_flow/directed_results.json]

The recorded suite (tools/game_flow_diff.py --cases 4 --fuzz 12) starts from captured retail states and fuzzes them
at random; some paths it never reaches (stage 11, the continue countdown, Fever, mid-flight glyphs, the challenger,
the stage skip, route branching, lamp states, stack arguments callers never vary). This tool runs the same two
machines (A: retail bytes, B: the body built from src/game_flow_retail) and the same comparison, on captured states
with chosen values written first:

  scenarios  per routine, one or more scenario sets: retail global addresses with the values to force (each value
             drawn per trial), register/stack arguments, overlay routines stubbed in both images (recorded as calls,
             so a skipped or extra call still differs), or a state generator (Match_UpdateFrame, the pop-up slots,
             the HUD score/attack fields). Set `forced` entries are (retail address, width, values).
  stack      the captures with random stack arguments (slots 0..N-1 at sp+0x10, the `keep` slots left as captured,
             e.g. the OT pointer) and random integer register arguments.
  regs       the captures with chosen register arguments (a range or list per register).
  coverage   retail basic blocks entered (machine A) by the recorded suite and by the routine's scenario sets.
  all        every scenario set, stack and register preset, with coverage; --json writes the results file.

Besides the harness comparison, the stack words of some resident callees are compared in full (STRICT: the
harness compares four, and only those every retail call site sets). Globals are addressed by their RETAIL
address (the table RETAIL below; the names are labels only), so renaming globals in the C does not move a
scenario. Routines are entered by name (retail split / built ELF). Every random choice comes from seeded
random.Random instances (--seed, the routine and the set label), so a run is reproducible.

Setup: python tools/bag2_decomp.py split game_flow_retail; python tools/bag2_decomp.py build game_flow_retail;
GAME_FLOW_CAPTURES may name another worktree's captures (tools/game_flow_capture.py writes them).
"""
import argparse
import collections
import json
import random
import re
import struct
import sys
import time
from pathlib import Path

from unicorn import UC_HOOK_BLOCK, UC_HOOK_MEM_WRITE
import unicorn.mips_const as R

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import game_flow_diff as G  # noqa: E402

RESULTS = ROOT / 'decomp/game_flow/directed_results.json'

# Retail addresses of the globals the scenarios force (USA SLUS_011.59 + Game Flow overlay at 8008F6C0). The names
# are this tool's labels (the split's names on 2026-11-26); the addresses are what is used.
RETAIL = dict(
    D_8004F650=0x8004F650, D_8005FB81=0x8005FB81, D_8006EF58=0x8006EF58, D_801E53C7=0x801E53C7,
    MatchEnd_WinnerPoseFlags=0x8009ED24, g_ActiveSide=0x8005FBB8, g_Actors=0x80060E30, g_BarBeat=0x8005FB74,
    g_BarJudged=0x8005FC01, g_BeatAheadIndex=0x8005FBDA, g_BeatIndex=0x8005F7C0, g_BeatPosition=0x8005FBB4,
    g_BeatTimes=0x8005F7E0, g_BonusBars=0x8005FBDC, g_BonusLatched=0x8005FB52, g_ChallengerFlag=0x8005FB71,
    g_ChartCursor=0x8005FBAC, g_ChartFirstBeatFrame=0x8005FB5A, g_ChartScoringBeats=0x8005F7D8,
    g_ChartSections=0x8005FBC0, g_ChartTotalBeats=0x8005FCA2, g_CommandTableLong=0x8004F00C,
    g_CommandTableShort=0x8004EDCC, g_CommandsStarted=0x8005FC06, g_ContinueCount=0x8005FC0C,
    g_ContinueTimer=0x801CC4D0, g_CpuLevel=0x8005FB51, g_DanceRateTotal=0x8005FB98, g_FeverDancer=0x8008A31C,
    g_FeverMode=0x8005FBB0, g_FeverWaitFrames=0x801CC4E4, g_FlowPhase=0x8005E7B8, g_FlowStep=0x8005E7BC,
    g_FlowSubStep=0x8005E7C0, g_FrameStep=0x8006EE8C, g_FramesSinceAheadBeat=0x8005FC7E,
    g_FramesSinceBar=0x8005FB54, g_GameType=0x8005E6A4, g_GoodCount=0x8005FC98, g_HypeLevel=0x8005FB70,
    g_HypeVoiceDone=0x8005FB72, g_JudgeTick=0x8005FBC8, g_JudgeWindowGood=0x8005FBF1,
    g_JudgeWindowPerfect=0x8005FB4B, g_JustCommandTotal=0x8005FBF8, g_LampMatchLatched=0x8005FBF4,
    g_LampMatchPlayers=0x8005FBC5, g_LoopSfxFadeDuration=0x8005FBB2, g_LoopSfxFadeElapsed=0x8005FBBA,
    g_LoopSfxFadeEnd=0x8005FC83, g_LoopSfxFadeMode=0x8005FB62, g_LoopSfxFadeStart=0x8005FBF0,
    g_LoopSfxFadeTarget=0x8005FC0B, g_LoopSfxVolume=0x8005FC10, g_MatchEndReady=0x801CC4D8,
    g_MatchFinished=0x8005FC02, g_MatchMusicStarted=0x8005F7C8, g_MatchSide=0x8005FC18, g_MatchWinner=0x8005FB89,
    g_NextSectionBeats=0x8005FC0A, g_NextSectionType=0x8005FC0D, g_Pad=0x8005FD60, g_PadStatus=0x800606FC,
    g_PauseActive=0x8005FC07, g_PauseChoice=0x8005FC08, g_PerfectCount=0x8005FC88, g_PlayerCharacter=0x8005FB90,
    g_PlayerCommandMode=0x8005FBBC, g_PlayerCostume=0x8005FB58, g_PracticeCommentPlayed=0x801CC508,
    g_PracticeResultFade=0x801CC504, g_ReadyGoFrames=0x801CC4E0, g_ReadyGoSfxIndex=0x801CC4DE,
    g_ReadyGoStep=0x8005FC80, g_RetryRequested=0x8005FC92, g_RouteBranchFlagA=0x8005FBD8, g_RouteIndex=0x8005FB50,
    g_RouteNode=0x8005FC7C, g_RouteNodeState=0x8005FB78, g_SaveScoreThreshold=0x8004F6CC, g_Score=0x8005FBE8,
    g_SectionBeatsLeft=0x8005FB48, g_SectionTurn=0x8005FB4A, g_SideAnim=0x8005E2E8, g_SoundSlots=0x8006EEE8,
    g_Stage11Side=0x801EA08C, g_StageId=0x8005FB56, g_StageObject=0x8008A2C8, g_StageSkipEnabled=0x801CC4D4,
    g_StealCount=0x8005FC15, g_TotalScore=0x8005FBA4, g_TurnOwner=0x8005FBDE, g_TurnOwner2=0x8005FB5C,
    g_WaitCondE520=0x8005E520, g_XaClock=0x8008A354, g_XaCurPos=0x8008A34C, g_XaStartSnapshot=0x8005F7D4,
    g_XaTrackPlaying=0x8008A350, g_XaWaitStart=0x8005F7C4,
    PopupSides=0x8009EF70,          # two pop-up sides of 0x226 bytes (two slots of 0x112, eight glyphs of 0x20)
    ScoreFx=0x8009EE10,             # two score-panel colour records of 0x14
    ScoreShown=0x8009EE50,          # displayed score / target per side (0x10)
    AttackStock=0x8009EE40,         # attack stock animation bytes
    ButtonPopup=0x8009EE70,         # button pop-up per side (6 bytes)
    LampMeter=0x8009EE80,           # three lamp lanes of 0x4C + the +0xE4.. control bytes
    OverlayWord=0x8009EE00,
)
SYNTH = G.SYNTH
RETAIL_PRIM_NEXT = 0x80052E10   # g_PrimNext (resident): next free primitive

# Resident callees whose stack arguments are compared in full (words): the harness compares only the slots every
# retail call site sets in the jal's block.
STRICT = {0x8002D68C: 10,       # PolyFT4_DrawScaledCentered_Exe
          0x8001F970: 5,        # Font_DrawText
          0x8002D050: 1}        # Sfx_PlayInSlot
ALL_WORDS = 10                  # strict_all: ten stack words (the most any resident callee here takes)
STUB_MARK = 0xEE000000         # recorded stubbed overlay routine i: call target STUB_MARK + i


def g(name, off=0):
    return RETAIL[name] + off


def rng_range(a, b):
    return list(range(a, b))


def F(name_or_addr, off, width, values):
    """One forced value: (retail address, width, values)."""
    addr = g(name_or_addr) if isinstance(name_or_addr, str) else name_or_addr
    return (addr + off, width, values)


def scenario(routine, label, forced=(), regs=None, stack=None, trials=300, p=0.85, fuzz=True, stub=(),
             stub_args=None, mutate=None, cases=4, donor=None, strict_all=False, setup=None, check=None, source='',
             always=(), note=''):
    """One scenario set. Each forced value is written with probability p (else the captured or fuzzed value stays),
    except the globals named in `always` (written every trial: indexes whose fuzzed out-of-range values reach
    undefined C behaviour, see `note`)."""
    return dict(routine=routine, label=label, forced=list(forced), regs=regs or {}, stack=stack or {}, trials=trials,
                p=p, fuzz=fuzz, stub=list(stub), stub_args=stub_args or {}, mutate=mutate, cases=cases, donor=donor,
                strict_all=strict_all, setup=setup, check=check, source=source, always={g(n) for n in always},
                note=note)


# ---------------------------------------------------------------------------------------------------------------
# State generators (ported from the decompilation's scratch scripts; every write goes to a retail address)

def wr(ram, addr, width, value):
    a = addr & 0x1FFFFF
    ram[a:a + width] = (value & ((1 << 8 * width) - 1)).to_bytes(width, 'little')


def rd(ram, addr, width, signed=False):
    a = addr & 0x1FFFFF
    return int.from_bytes(ram[a:a + width], 'little', signed=signed)


def in_ram(p):
    return 0x80000000 <= p < 0x801FF000


MUF_CMDS = [0, 1, 2, 4, 0x0A, 0x0C, 0x10, 0x14, 0x16, 0x1A, 0x1E, 0x20, 0x22, 0x24, 0x28, 0x29, 0x2A, 0x2B, 0x31,
            0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x40, 0x41, 0x44, 0x45, 0x48, 0x4C, 0x50, 0x51, 0x6E, 0xAA, 0xAC,
            0x7B, 0x7C, 0x7D, 0x80, 0x81, 0x82, -1, 0x100]
MUF_CHARS = [0, 1, 2, 4, 6, 7, 8, 0x0A, 0x0B, 0x0D, 0x0E, 0x0F, 0x11, 3, 5]


def match_frame_state(ram, regs, rng, bias):
    """Match_UpdateFrame: a captured match state with its steering globals set (flow steps 2/3/4/7, beat clock,
    judge windows, sections, per-side match/animation records, actors, Ready/Go, Fever). bias 1 aims at the bar
    judgement (and character 6's late-song CPU rule), 2 at Fever / the shared dance, 3 at a section change."""
    pick = rng.choice
    bi = rd(ram, g('g_BeatIndex'), 2, True)
    tot = rd(ram, g('g_ChartTotalBeats'), 2, True)

    def bt(i):
        return rd(ram, g('g_BeatTimes') + 2 * i, 2, True)

    def ws(name, width, value, off=0):
        wr(ram, g(name) + off, width, value)
    if rng.random() < 0.7:
        bi = rng.randrange(1, max(2, tot - 16))
    ws('g_BeatIndex', 2, bi)
    if rng.random() < 0.1:
        ws('g_ChartTotalBeats', 2, bi - 1)
    ws('g_PauseActive', 1, 1 if rng.random() < 0.03 else 0)
    ws('g_FlowStep', 4, pick([2, 3, 3, 3, 7, 7, 4, 4, 0, 1, 5, 6, 8, 9, 10]))
    ws('g_FlowSubStep', 4, pick([0, 1, 2, 3, 4, 5, 6, 7]))
    ws('g_GameType', 2, pick([0, 1, 1, 2, 3, 3]))
    ws('g_ActiveSide', 1, pick([0, 1]))
    ws('g_MatchMusicStarted', 1, pick([0, 1, 1]))
    ws('g_XaWaitStart', 4, 0 if rng.random() < 0.9 else 1)
    bar = bi - pick([0, 1, 2, 3, 4])
    ws('g_BarBeat', 2, bar)
    ws('g_BarJudged', 1, 0 if rng.random() < 0.8 else 1)
    good, perf = pick([4, 6, 8, 10]), pick([2, 3, 4])
    ws('g_JudgeWindowGood', 1, good)
    ws('g_JudgeWindowPerfect', 1, perf)
    ahead = bi + pick([0, 1, 1])
    ws('g_BeatAheadIndex', 2, ahead)
    mode = rng.random()
    if mode < 0.4:
        xa = bt(bar + 3) + good + rng.randrange(-3, 4)
    elif mode < 0.7:
        xa = bt(bi) + rng.randrange(-6, 6)
    else:
        xa = bt(ahead) - 4 + rng.randrange(-3, 3)
    ws('g_XaClock', 4, xa)
    ws('g_SectionBeatsLeft', 2, pick([0, 1, 1, 2, 3, 4, 5, 8, 9, 12, 16, -1]))
    ws('g_SectionTurn', 1, pick([0, 1, 2, 3, 3]))
    ws('g_CommandsStarted', 1, pick([0, 1, 1, 1]))
    ws('g_NextSectionType', 1, pick([0, 0, 1, 2, 3]))
    ws('g_NextSectionBeats', 1, pick([0, 4, 8, 12, 16]))
    ws('g_TurnOwner', 1, pick([0, 1, 2]))
    ws('g_TurnOwner2', 1, pick([0, 1, 2]))
    ws('g_StealCount', 1, pick([0, 1, 2, 3]))
    ws('g_MatchEndReady', 1, pick([0, 1, 2]), 2)
    cur, sec = rd(ram, g('g_ChartCursor'), 4), rd(ram, g('g_ChartSections'), 4)
    if in_ram(cur):
        if rng.random() < 0.15:
            ws('g_ChartCursor', 4, sec)
            cur = sec
        for k in range(3):
            if rng.random() < 0.7:
                word = 0xFFFF if rng.random() < 0.15 else (pick([0, 1, 2, 3, 1, 2]) << 8 | pick([4, 8, 12, 16]))
                wr(ram, cur + 2 * k, 2, word)
    ws('g_LampMatchPlayers', 1, pick([-1, 0, 1, 2]))
    ws('g_BonusLatched', 1, pick([0, 1, 1]))
    ws('g_LampMatchLatched', 1, pick([0, 1, 2, 3]))
    ws('g_HypeVoiceDone', 1, pick([0, 1, -1]))
    ws('g_HypeLevel', 1, pick([0, 1, 2, -1]))
    for s in (0, 1):
        ws('g_Score', 4, pick([0, 100, 5000, 30000, 999999, -50, rng.getrandbits(15)]), 4 * s)
        ws('g_BonusBars', 1, pick([0, 0, 1, 8]), s)
        m = g('g_MatchSide') + 0x32 * s
        wr(ram, m + 0x00, 2, pick([-1, -1, -1, 5, 0x30]))
        wr(ram, m + 0x02, 2, pick([1, 2, 0x0C, 0x14, 0x1A, 0x28, 0x2A, 0x32, 0x40, 0x4F]))
        wr(ram, m + 0x08, 1, pick([1, 2, 4, 6]))
        wr(ram, m + 0x16, 2, pick([0, 1, 2, 3, 4, 7, 9]))
        wr(ram, m + 0x18, 2, pick([0, 1, 0x0C, 0x2A, 0x33, 0x7C, 0x7F, 0x80, 0x81, 0x50]))
        wr(ram, m + 0x1B, 1, pick([0, 1, 2]))
        wr(ram, m + 0x1E, 2, pick([0, 1, 5, -3, 40]))
        wr(ram, m + 0x20, 2, pick([0, 0, 0, 1, 2, 3, -1]))
        wr(ram, m + 0x22, 2, pick([0, 0, 1, 2, 3]))
        wr(ram, m + 0x24, 2, pick([0, 1, 5, -2, 40]))
        wr(ram, m + 0x26, 2, pick([0, 1, 2, 3]))
        wr(ram, m + 0x28, 1, pick([0, 0, 1]))
        wr(ram, m + 0x2B, 1, pick([0, 1]))
        wr(ram, m + 0x2C, 1, pick([0, 0, 1, 2]))
        wr(ram, m + 0x2E, 1, pick([0, 1]))
        wr(ram, m + 0x2F, 1, pick([-1, 3, 6, 7, 15]))
        j = g('g_SideAnim') + 0x24 * s
        jt = bt(bar + 3) - good
        wr(ram, j + 0x00, 4, jt + rng.randrange(-30, 30))
        wr(ram, j + 0x04, 4, jt + rng.randrange(-30, 30))
        wr(ram, j + 0x08, 2, pick([-1, 0, 0, 5]))
        wr(ram, j + 0x0C, 2, rng.randrange(-12, 13))
        wr(ram, j + 0x0F, 1, pick([0, 3, -1]))
        wr(ram, j + 0x10, 1, pick([-1, 0, 1, 3, 6, 8]))
        wr(ram, j + 0x11, 1, pick([-1, 0, 2]))
        wr(ram, j + 0x14, 2, pick(MUF_CMDS))
        wr(ram, j + 0x18, 2, pick([-1, -1, 0, 5, 0x33, 0x3A, 0x45, 0x50, 0x6A]))
        wr(ram, j + 0x20, 2, pick([0, 0, 5, -3]))
        act = rd(ram, g('g_Actors') + 8 * s, 4)
        if in_ram(act):
            wr(ram, act + 4, 1, pick(MUF_CHARS))
            wr(ram, act + 0, 1, pick([0, 1]))
            wr(ram, act + 7, 1, pick([0, 0, 1]))
    ws('g_CpuLevel', 1, rng.getrandbits(8))
    stg = rd(ram, g('g_StageObject'), 4)
    if in_ram(stg):
        wr(ram, stg, 1, pick([0, 1, 2, 3, 5, 7, 9, 10, 11]))
    ws('g_ReadyGoStep', 1, pick([-1, -1, 0, 1, 2, 3]))
    ws('g_ReadyGoSfxIndex', 1, pick([0, 1, 2]))
    ws('g_ReadyGoFrames', 4, pick([0, 119, 120, 179, 180, 300]))
    ws('g_FeverMode', 1, pick([1, 2]))
    ws('g_MatchWinner', 1, pick([0, 1, 2, 2]))
    ws('g_FeverDancer', 4, rd(ram, g('g_Actors') + 8 * pick([0, 1]), 4))
    ws('g_Stage11Side', 1, pick([-1, 0, 1]))
    ws('g_FeverWaitFrames', 4, pick([0, 30, 59, 60, 100]))
    ws('g_MatchFinished', 1, 0 if rng.random() < 0.8 else 1)
    ws('g_FrameStep', 4, pick([1, 1, 2, 3, 0]))
    ws('g_PlayerCommandMode', 1, pick([0, 1, 2, 3]))
    ws('g_PlayerCommandMode', 1, pick([0, 1, 2, 3]), 1)
    if bias == 1:                                   # bar judgement
        ws('g_PauseActive', 1, 0)
        ws('g_FlowStep', 4, 3)
        ws('g_ChartTotalBeats', 2, max(tot, bi + 1))
        ws('g_BarJudged', 1, 0)
        ws('g_XaClock', 4, bt(bar + 3) + good + rng.randrange(0, 3))
        ws('g_CommandsStarted', 1, 1 if rng.random() < 0.9 else 0)
        ws('g_SectionTurn', 1, pick([3, 3, 3, 1, 2, 0]))
        ws('g_SectionBeatsLeft', 2, pick([1, 2, 3, 4, 5, 8, 9, 12]))
        for s in (0, 1):
            m, j = g('g_MatchSide') + 0x32 * s, g('g_SideAnim') + 0x24 * s
            if rng.random() < 0.85:
                wr(ram, m + 0x20, 2, 0)
            if rng.random() < 0.7:
                wr(ram, m + 0x22, 2, 0)
            wr(ram, m + 0x28, 1, 0 if rng.random() < 0.85 else 1)
            wr(ram, m + 0x16, 2, pick([0, 2, 3, 4, 5, 8, 9]))
            if rng.random() < 0.6:
                wr(ram, m + 0x18, 2, rd(ram, m + 0x02, 2))
            wr(ram, j + 0x08, 2, 0 if rng.random() < 0.9 else -1)
            wr(ram, j + 0x0C, 2, rng.randrange(-good - 1, good + 2))
            if rng.random() < 0.5:
                wr(ram, j + 0x14, 2, pick([0x6E, 0x6E, 0xAA, 0x28, 0x24, 0x1E, 0x16, 0x10, 0x0A, 0x2A, 0x04, 0x81,
                                           0x0C, 0x1A, 0x14, 0x20, 0x22, 0x33, 0x36, 0x3A, 0x43, 0x47, 0x4B, 0x4F]))
            wr(ram, m + 0x2C, 1, pick([0, 0, 1, 2]))
            wr(ram, m + 0x26, 2, pick([0, 1, 2, 3]))
            wr(ram, m + 0x1B, 1, pick([0, 1, 2]))
            wr(ram, m + 0x2F, 1, pick([-1, -1, 3, 6, 7, 15]))
        if rng.random() < 0.25:                     # character 6's late-song CPU rule
            ws('g_GameType', 2, 0)
            ws('g_MatchFinished', 1, 1)
            ws('g_BeatAheadIndex', 2, max(ahead, 0x38 + pick([0, 0, -1, 5])))
            for s in (0, 1):
                act = rd(ram, g('g_Actors') + 8 * s, 4)
                if in_ram(act):
                    wr(ram, act + 4, 1, 6)
                    wr(ram, act + 0, 1, pick([0, 0, 1]))
                wr(ram, g('g_MatchSide') + 0x32 * s + 0x20, 2, 0)
                wr(ram, g('g_MatchSide') + 0x32 * s + 0x1B, 1, pick([1, 2]))
            ws('g_SectionTurn', 1, 3)
    elif bias == 2:                                 # Fever / shared dance
        ws('g_PauseActive', 1, 0)
        ws('g_FlowStep', 4, 7)
        ws('g_FlowSubStep', 4, pick([1, 1, 2, 2, 3, 3]))
        ws('g_MatchWinner', 1, pick([1, 2]))
        for s in (0, 1):
            act = rd(ram, g('g_Actors') + 8 * s, 4)
            if in_ram(act) and rng.random() < 0.6:
                wr(ram, act + 4, 1, pick([0x0A, 0x0E, 0x0B, 0x0B]))
        stg = rd(ram, g('g_StageObject'), 4)
        if in_ram(stg) and rng.random() < 0.5:
            wr(ram, stg, 1, 0x0B)
        ws('g_MatchFinished', 1, 1)
        ws('g_FeverMode', 1, pick([1, 2]))
        ws('g_Stage11Side', 1, pick([0, 1]))
    elif bias == 3:                                 # section change
        ws('g_PauseActive', 1, 0)
        ws('g_FlowStep', 4, pick([2, 3]))
        ws('g_ChartTotalBeats', 2, max(tot, bi + 1))
        ws('g_XaClock', 4, bt(ahead) - 4 + rng.randrange(0, 2))
        ws('g_SectionBeatsLeft', 2, pick([1, 1, 0]))
        ws('g_SectionTurn', 1, pick([0, 3, 1, 2]))
        ws('g_MatchFinished', 1, 0)
        ws('g_GameType', 2, pick([0, 1, 2, 3]))
        h = pick([(1, 0), (0, 1), (0, 0), (1, 1)])
        for s in (0, 1):
            wr(ram, g('g_MatchSide') + 0x32 * s + 0x2E, 1, h[s])
            act = rd(ram, g('g_Actors') + 8 * s, 4)
            if in_ram(act) and rng.random() < 0.4:
                wr(ram, act + 4, 1, 0x0B)
        cur = rd(ram, g('g_ChartCursor'), 4)
        if in_ram(cur):
            for k in range(3):
                wr(ram, cur + 2 * k, 2, pick([1, 2, 1, 2, 3, 0]) << 8 | pick([4, 8, 12]))
        ws('g_NextSectionBeats', 1, pick([4, 8, 0]))
    # keep the HUD command rows on real sequences (a NULL row makes Hud_DrawCommandRow read low RAM)
    for s in (0, 1):
        act = rd(ram, g('g_Actors') + 8 * s, 4)
        if not in_ram(act) or rd(ram, g('g_MatchFinished'), 1):
            continue
        if rng.random() < 0.03:
            wr(ram, act + 4, 1, 0xFF)
            continue
        for _attempt in range(40):
            ch = rd(ram, act + 4, 1)
            mode = rd(ram, g('g_PlayerCommandMode') + s, 1)
            cid = rd(ram, g('g_MatchSide') + 0x32 * s + 2, 2)
            tab = g('g_CommandTableShort') if cid < 0x32 else g('g_CommandTableLong')
            row = rd(ram, tab + 4 * (ch * 8 + mode * 2 + s), 4)
            ok = 0x80010000 <= row < 0x801FF000
            if ok:
                seq = rd(ram, row + 4 * (cid if cid < 0x32 else cid - 50), 4)
                ok = 0x80010000 <= seq < 0x801FF000 and not (G.BASE <= seq < G.CODE_END)
            if ok:
                break
            wr(ram, act + 4, 1, pick(MUF_CHARS))
            wr(ram, g('g_PlayerCommandMode') + s, 1, pick([0, 1]))
            wr(ram, g('g_MatchSide') + 0x32 * s + 2, 2, pick([1, 2, 0x0C, 0x14, 0x1A, 0x28, 0x2A, 0x32, 0x40]))


def match_frame(bias):
    def mutate(ram, regs, rng):
        """Match_UpdateFrame state generator (see match_frame_state)."""
        match_frame_state(ram, regs, rng, bias)
    mutate.__doc__ = f'match_frame_state, bias {bias}'
    return mutate


ROW_BUTTONS = {0x80, 0x10, 0x20, 0x40, 0x1000, 0x2000, 0x4000, 0x8000}     # buttons Hud_DrawCommandRow draws


def command_row_watch(m):
    """Record Hud_DrawCommandRow's arguments, the sprites of a row's leading unknown buttons, and its writes into
    low RAM (0..0xFFFF) in one machine."""
    lo, size = m.img.syms['Hud_DrawCommandRow'][:2]
    m.row_args, m.row_writes, m.row_leaks = [], set(), []

    def entry(mu, addr, n, data):
        if addr == lo:
            args = tuple(mu.reg_read(G.UREG[i]) for i in (4, 5, 6, 7))
            m.row_args.append(args)
            # buttons before the first known one take their u/v from the caller's s5/s6 in retail (0 in the C)
            p, lead = args[2] & 0x1FFFFF, 0
            for k in range(0x1000):                     # a garbage row can hold hundreds of entries
                b = int.from_bytes(mu.mem_read(p + 2 * k, 2), 'little') if p + 2 * k + 2 <= 0x200000 else 0
                if b == 0 or b in ROW_BUTTONS:
                    break
                lead += 1
            if lead:
                m.row_leaks.append((lead, int.from_bytes(mu.mem_read(RETAIL_PRIM_NEXT & 0x1FFFFF, 4), 'little')))

    def write(mu, access, addr, n, value, data):
        if lo <= mu.reg_read(R.UC_MIPS_REG_PC) < lo + size:
            m.row_writes.add(addr & 0x1FFFFC)
    m.mu.hook_add(UC_HOOK_BLOCK, entry, begin=lo, end=lo + 4)
    m.mu.hook_add(UC_HOOK_MEM_WRITE, write, begin=0, end=0x10000)
    m.mu.hook_add(UC_HOOK_MEM_WRITE, write, begin=0x80000000, end=0x80010000)


def command_row_artifact(problems, ma, mb):
    """Set aside (counted separately) a case whose only differences are RAM words Hud_DrawCommandRow wrote with
    identical arguments in both images, of two known kinds:
      null row      low RAM written while drawing a NULL/garbage row (a fuzzed character/command pair with no row
                    makes it read the overlay code area, whose layout differs);
      unknown first the u/v bytes of a row's leading unknown buttons: retail takes them from the caller's s5/s6,
                    the C uses 0 (documented in Hud_DrawCommandRow's evidence as not testable).
    Returns the reason, or None."""
    if not problems or not all('RAM words differ' in p for p in problems) or ma.row_args != mb.row_args:
        return None
    ra, rb = ma.mu.mem_read(0, 0x200000), mb.mu.mem_read(0, 0x200000)
    differ = {}
    for block in range(0, 0x200000, 0x1000):
        if ra[block:block + 0x1000] != rb[block:block + 0x1000]:
            for o in range(block, block + 0x1000, 4):
                if ra[o:o + 4] != rb[o:o + 4]:
                    differ[o] = struct.unpack_from('<I', ra, o)[0] ^ struct.unpack_from('<I', rb, o)[0]
    skip_lo, skip_hi = min(ma.sp0, mb.sp0) - G.STACK_GUARD, max(ma.sp0, mb.sp0)
    differ = {o: x for o, x in differ.items() if not (G.BASE & 0x1FFFFF <= o < G.CODE_END & 0x1FFFFF)
              and not (skip_lo & 0x1FFFFF <= o < skip_hi & 0x1FFFFF)}
    if not differ:
        return None
    if set(differ) <= (ma.row_writes | mb.row_writes):
        return 'null row'
    uv = {(p0 + 0x1C * i + 0x14) & 0x1FFFFF for lead, p0 in ma.row_leaks for i in range(lead)}
    if all((o in uv and not x & 0xFFFF0000) or o in ma.row_writes | mb.row_writes for o, x in differ.items()):
        return 'unknown first button'
    return None


def popup_slots(name):
    def mutate(ram, regs, rng):
        """Pop-up slots in every state: fly-out glyph states 0..4, word types -1..5, miss on/off, timers."""
        for side in (0, 1):
            for k in (0, 1):
                base = (g('PopupSides') & 0x1FFFFF) + side * 0x226 + k * 0x112
                ram[base + 0x104] = rng.choice([0, 1, 2, 3, 4, 4, 4, 5])
                ram[base + 0x105] = rng.choice([0xFF, 0, 1, 2, 3, 4, 5, 3, 4, 5]) & 0xFF
                ram[base + 0x106] = rng.choice([0, 0, 1])
                for off in (0x100, 0x102, 0x108, 0x10A, 0x110):
                    struct.pack_into('<h', ram, base + off, rng.choice([0, 1, 2, 3, 16, 40, -1,
                                                                         rng.randrange(-50, 120)]))
                for gi in range(8):
                    glyph = base + gi * 0x20
                    ram[glyph + 0x1E] = rng.choice([0, 1, 1, 2, 2, 3, 4])
                    for off in (0x1A, 0x1C):
                        struct.pack_into('<h', ram, glyph + off, rng.choice([0, 1, 15, 16, rng.randrange(-5, 40)]))
                    for off in (0x0, 0x2, 0x4, 0x8, 0xA, 0xC, 0x10, 0x12, 0x14, 0x16, 0x18):
                        struct.pack_into('<h', ram, glyph + off, rng.randrange(-0x800, 0x2000))
            side_base = (g('PopupSides') & 0x1FFFFF) + side * 0x226
            ram[side_base + 0x224] = rng.randrange(0, 9)
            ram[side_base + 0x225] = rng.choice([0, 1])
        ram[g('g_JudgeTick') & 0x1FFFFF] = rng.choice([0, 1])
        if name == 'HudPopup_UpdateSide':
            regs['a0'] = f'{rng.choice([0, 1]):08X}'
            regs['a1'] = f'{rng.randrange(0, 9):08X}'
    return mutate


def s16(r):
    return struct.pack('<h', r.choice([0, 1, 2, -1, 5, 0x30, 0x5F, 0x60, 0x61, 0x7FFF, -0x8000,
                                       r.randrange(-0x8000, 0x8000)]))


def u8(r):
    return bytes([r.choice([0, 1, 2, 3, 4, 0x7F, 0x80, 0xFF, r.getrandbits(8)])])


def s32(r):
    return struct.pack('<i', r.choice([0, 1, 9, 10, 11, 99, 100, 12345, 999999, -1, -9, -10, -15, -12345,
                                       0x7FFFFFFF, -0x80000000, r.randrange(-2 ** 31, 2 ** 31)]))


def put(ram, addr, data):
    ram[addr & 0x1FFFFF:(addr & 0x1FFFFF) + len(data)] = data


def score_fields(ram, r):
    """The score panel colour records, judge tick/turn flags, frame step, scoring beats and scores."""
    for side in range(2):
        b = g('ScoreFx') + side * 0x14
        put(ram, b + 0x12, struct.pack('<h', r.choice([0, 1, 2, 0, 1, 2, 3, -1])))
        put(ram, b + 0x10, s16(r))
        for k in list(range(0, 3)) + list(range(4, 7)) + list(range(8, 11)) + list(range(12, 15)):
            if r.random() < 0.5:
                put(ram, b + k, u8(r))
    put(ram, 0x8005FBC6, u8(r) + u8(r))
    put(ram, 0x8005FC12, u8(r) + u8(r))
    put(ram, 0x8005FB42, bytes([r.choice([0, 1]), r.choice([0, 1])]))
    put(ram, 0x8006EE78, s32(r))
    put(ram, g('g_FrameStep'), struct.pack('<i', r.choice([1, 2, 3, 0, -1, 40])))
    put(ram, g('g_ChartScoringBeats'), struct.pack('<h', r.choice([0, 1, 100, 256, 300, 400, -5,
                                                                   r.randrange(-0x8000, 0x8000)])))
    put(ram, g('g_Score'), s32(r) + s32(r))


def shown_scores(ram, r):
    for s in range(2):
        for k in (0, 4, 8):
            put(ram, g('ScoreShown') + 16 * s + k, s32(r))


def stock_bytes(ram, r, choices):
    for k in range(14):
        put(ram, g('AttackStock') + k, bytes([r.choice(choices + [r.getrandbits(8)])]))


def hud_fields(name):
    def mutate(ram, regs, r):
        """HUD score/attack-stock fields at boundary values (agent A's forced HUD states)."""
        if name != 'Hud_AnimateAttackStock':
            score_fields(ram, r)
        if name in ('Hud_DrawScore', 'Hud_DrawBothSides'):
            shown_scores(ram, r)
        if name == 'Hud_DrawBothSides':
            for k in range(14):
                put(ram, g('AttackStock') + k, u8(r))
            put(ram, 0x8005FC33, u8(r))
            put(ram, 0x8005FC65, u8(r))
        if name == 'Hud_AnimateAttackStock':
            stock_bytes(ram, r, [0, 1, 2, 3, 11, 12])
            put(ram, g('g_FrameStep'), struct.pack('<i', r.choice([1, 2, 3, 12])))
            regs['a0'] = '%08X' % r.choice([0, 1, 2, 3, 0x101, 0xFFFFFF02])
        if name in ('Hud_DrawAttackStockP1', 'Hud_DrawAttackStockP2'):
            stock_bytes(ram, r, [0, 1, 2, 11])
            put(ram, 0x8005FC33 if name.endswith('P1') else 0x8005FC65, bytes([r.choice([0, 1, 2])]))
        if name == 'Hud_DrawMatchOverlay':
            put(ram, g('g_GameType'), struct.pack('<h', r.choice([1, 2, 3])))
            put(ram, g('g_FlowStep'), struct.pack('<i', r.choice([0, 3, 4, 5, 6, 7])))
            put(ram, g('OverlayWord'), s16(r))
        if name == 'Hud_ScoreColorForScore':
            regs['a0'] = '%08X' % ((struct.unpack('<i', s32(r))[0] if r.random() < 0.3 else r.randrange(-100, 30000))
                                   & 0xFFFFFFFF)
    return mutate


POPUP_BUTTONS = [0x20, 0x40, 0x10, 0x80, 0x2000, 0x8000, 0x1000, 0x4000, 0, 1, 0x800, 0xFFFF]


def button_popup(ram, regs, rng):
    """Hud_DrawButtonPopup: an active pop-up with every icon/timer, judge-frame triggers with every button mask."""
    side = rng.randrange(2)
    regs['a0'] = '%08X' % (side | rng.choice([0, 0x100, 0xFFFFFF00]))
    put(ram, g('ButtonPopup') + side * 6,
        struct.pack('<hHBB', rng.choice([0, 1, 5, 6, 11, 12, -3, rng.randrange(-0x8000, 0x8000)]),
                    rng.getrandbits(16), rng.choice(range(8)) if rng.random() < 0.8 else rng.getrandbits(8),
                    rng.choice([1, 1, 1, 0, 2])))
    put(ram, g('g_FrameStep'), struct.pack('<i', rng.choice([1, 2, 3, 0, -1, 100])))
    put(ram, g('g_JudgeTick'), bytes([rng.choice([0, 1, 1, 2])]))
    ms = g('g_MatchSide') + side * 0x32
    put(ram, ms + 0x2B, bytes([rng.choice([1, 1, 0, 2])]))
    put(ram, ms + 0x2A, bytes([rng.choice([0, 1, 2, 3])]))
    put(ram, ms + 4, struct.pack('<H', rng.choice(POPUP_BUTTONS)))
    put(ram, g('g_SideAnim') + side * 0x24 + 0x12, struct.pack('<H', rng.choice(POPUP_BUTTONS)))


def lamp_lanes(states_fly, states_lit, count_vals):
    """LampMeter lanes (three of 0x4C at 8009EE80): counts, queued clears, fly-off and lit lamp records."""
    out = []
    for lane_i in range(3):
        lane = g('LampMeter') + lane_i * 0x4C
        out += [F(lane, 0x48, 1, count_vals), F(lane, 0x49, 1, count_vals), F(lane, 0x4A, 1, [0, 0, 1, 2]),
                F(lane, 0x4B, 1, [0, 1, 1])]
        for j in range(3):
            rec = lane + j * 12
            out += [F(rec, 0xA, 1, states_fly), F(rec, 0xB, 1, [1, 0xFF, 2]), F(rec, 2, 2, rng_range(0, 40)),
                    F(rec, 4, 2, rng_range(1, 40)), F(rec, 8, 2, 'RND')]
        for j in range(3):
            rec = lane + 0x24 + j * 12
            out += [F(rec, 0xA, 1, states_lit), F(rec, 0xB, 1, [1, 0xFF, 2]), F(rec, 2, 2, rng_range(0, 40)),
                    F(rec, 4, 2, rng_range(1, 40)), F(rec, 6, 2, 'RND'), F(rec, 8, 2, 'RND')]
    return out


# ---------------------------------------------------------------------------------------------------------------
# Scenario tables. Sources: forcepaths (agent D, recorded as path_forcing in retail_evidence.json: values forced
# with probability 0.85, harness fuzz on two trials of three), directed (agent C: values always forced, cited in
# the `questions` of GameFlow_Update/FinishMatch, RetryMenu_Draw, Campaign_RecordClearUnlocks, Hud_DrawCommandRow,
# LampMeter_*), popup (pop-up slot states), hud (agent A's forced HUD states), match_frame (the Match_UpdateFrame
# directed run).

BTN = [0x80, 0x10, 0x20, 0x40, 0x1000, 0x2000, 0x4000, 0x8000]
MATCH_SIDE_FLAGS = [F('g_MatchSide', off, 1, [0, 1, 1]) for off in list(range(9, 22)) + list(range(59, 72))]

SCENARIOS = [
    # --- forcepaths (path_forcing in retail_evidence.json)
    scenario('Match_Update', 'continue/countdown', source='forcepaths', forced=[
        F('g_MatchMusicStarted', 0, 1, [0, 1, 1, 1]), F('g_FlowStep', 0, 4, [8, 8, 8, 7]),
        F('g_FlowSubStep', 0, 4, [0, 0, 1, 2, 5]), F('g_ContinueCount', 0, 1, [0xFF, 0, 1, 2, 9, 0x80]),
        F('g_ContinueTimer', 0, 4, [0, 1, 2, 60, 0xFFFFFFFF]), F('g_FrameStep', 0, 4, [0, 1, 2, 3]),
        F('g_ActiveSide', 0, 1, [0, 1]), F('g_Pad', 2, 2, [0, 0x800, 0x10, 0x20, 0x40, 0x80, 0x100, 0x808]),
        F('g_Pad', 10, 2, [0, 0x800, 0x10, 0x20, 0x40, 0x80, 0x100])],
        stub=['Match_UpdateFrame', 'Continue_DrawCountdown', 'Continue_DrawGameOver', 'Hiro_PlayVoice'],
        stub_args={'Continue_DrawCountdown': 1, 'Hiro_PlayVoice': 1}),
    scenario('FeverTime_Begin', 'sub-steps', source='forcepaths', forced=[
        F('g_FlowSubStep', 0, 4, [0, 1, 2, 3]), F('g_XaTrackPlaying', 0, 2, [0xFFFF, 0xFFFF, 3]),
        F('g_MatchWinner', 0, 1, [0, 1, 2, 3]), F('g_XaStartSnapshot', 0, 4, [0, 5, 0xFFFFFFFF]),
        F('g_XaCurPos', 0, 4, [0, 5, 6, 0xFFFFFFFF])]),
    scenario('FeverTime_Update', 'sub-steps', source='forcepaths', forced=[
        F('g_FlowSubStep', 0, 4, [0, 1, 4, 5, 6]), F('g_XaTrackPlaying', 0, 2, [0xFFFF, 3]),
        F('g_ChartFirstBeatFrame', 0, 2, [0, 0xB4, 0xB5, 0x8000, 0x7FFF]),
        F('g_XaClock', 0, 4, [0, 0xB4, 0xB5, 0x7FFF, 0xFFFFFFFF])]),
    scenario('MatchEnd_WaitIdleAndBranch', 'sound idle', source='forcepaths', forced=[
        F('g_XaTrackPlaying', 0, 2, [0xFFFF, 0xFFFF, 0xFFFF, 1]), F('g_SoundSlots', 0x70, 2, [0xFFFF, 0xFFFF, 1]),
        F('g_SoundSlots', 0x88, 2, [0xFFFF, 0xFFFF, 1]), F('g_SoundSlots', 0x90, 2, [0xFFFF, 0xFFFF, 1]),
        F('g_WaitCondE520', 0, 4, [0, 0, 1]), F('g_FeverMode', 0, 1, [0, 1]), F('g_GameType', 0, 2, [1, 1, 2, 3]),
        F('g_MatchWinner', 0, 1, [0, 1, 2, 3]), F('g_ActiveSide', 0, 1, [0, 1, 0xFF])]),
    scenario('VsMatch_Update', 'phases', source='forcepaths', forced=[
        F('g_FlowPhase', 0, 4, [0, 1, 1, 1, 2, 3]), F('g_MatchMusicStarted', 0, 1, [0, 1, 1]),
        F('g_FlowStep', 0, 4, [3, 4, 6, 6, 7, 8]), F('g_FlowSubStep', 0, 4, [0, 1, 2, 3]),
        F('g_MatchWinner', 0, 1, [0, 1, 2, 3]), F('g_Pad', 2, 2, [0, 0x800, 0x8]), F('g_Pad', 10, 2, [0, 0x800, 0x8])],
        stub=['VsMatch_LoadScene', 'Match_UpdateFrame', 'Pause_CheckOpen', 'VsMatch_Exit', 'LoopSfx_UpdateFade']),
    scenario('Practice_DrawHud', 'beats', source='forcepaths', forced=[
        F('g_ActiveSide', 0, 1, [0, 1]), F('g_ChartTotalBeats', 0, 2, [0, 10, 200, 0xFFF0]),
        F('g_BeatAheadIndex', 0, 2, [0, 5, 150, 0xFFFF])]),
    scenario('VsMatch_LoadScene', 'steps', source='forcepaths', forced=[
        F('g_FlowStep', 0, 4, [0, 1, 2, 3, 4]), F('g_RetryRequested', 0, 1, [0, 1, 0x80]),
        F('g_PlayerCostume', 0, 1, [0, 1, 2]), F('g_PlayerCostume', 1, 1, [0, 1, 2]),
        F('g_StageId', 0, 2, [0, 3, 0x10])],
        stub=['Hud_ResetMatchState', 'Chart_Load', 'Match_ResetState', 'LoopSfx_StartPair'], stub_args={'Chart_Load': 1}),
    scenario('Cpu_AdvanceCommandInput', 'cpu levels', source='forcepaths', forced=[
        F('g_MatchSide', 8, 1, rng_range(0, 10)), F('g_MatchSide', 0x31, 1, [0, 0, 1, 2, 3, 0xFF]),
        F('g_SideAnim', 0x10, 1, [0, 1, 2, 3, 4, 5, 6, 0xFF]), F('g_FrameStep', 0, 4, [0, 1, 2, 3]),
        F('g_CpuLevel', 0, 1, [0, 1, 50, 255]), F('g_BeatPosition', 0, 4, [0, 0x100, 0x200, 0x3FF, 0x12345])],
        regs={'s2': [0, 0x200, 0x7FFFFFFF, 0x80000000, 0x150]}),
    scenario('Practice_LoadScene', 'steps', source='forcepaths', forced=[
        F('g_FlowStep', 0, 4, [0, 1, 2, 3, 4]), F('g_RetryRequested', 0, 1, [0, 1, 0x80]),
        F('g_PlayerCostume', 0, 1, [0, 1, 2]), F('g_PlayerCostume', 1, 1, [0, 1, 2]),
        F('g_ActiveSide', 0, 1, [0, 1]), F('g_StageId', 0, 2, [0, 3, 11, 12, 13, 15])],
        stub=['Hud_ResetMatchState', 'Chart_Load', 'Match_ResetState', 'LoopSfx_StartPair'], stub_args={'Chart_Load': 1}),
    scenario('PracticeResult_Update', 'fade', source='forcepaths', forced=[
        F('g_FlowStep', 0, 4, [0, 1, 1, 2]), F('g_FrameStep', 0, 4, [0, 1, 2, 30]),
        F('g_PracticeResultFade', 0, 4, [0, 0x3F, 0x40, 0x41, 0x100]), F('g_ActiveSide', 0, 1, [0, 1]),
        F('g_XaClock', 0, 4, [0, 100, 0x7FFFFFFF])],
        stub=['PracticeResult_StartReplayMusic', 'PracticeResult_WaitReplayEnd', 'PracticeResult_DrawAndInput']),
    scenario('Practice_Update', 'phases', source='forcepaths', trials=400, forced=[
        F('g_FlowPhase', 0, 4, [0, 1, 1, 1, 2, 3, 4]), F('g_MatchMusicStarted', 0, 1, [0, 1, 1]),
        F('g_PauseActive', 0, 1, [0, 0, 1]), F('g_XaWaitStart', 0, 4, [0, 0, 1]), F('g_ActiveSide', 0, 1, [0, 1]),
        F('g_SideAnim', 0x1A, 2, [0, 5, 0xFFFF]), F('g_SideAnim', 0x3E, 2, [0, 7, 0xFFFF]),
        F('g_PracticeCommentPlayed', 0, 1, [0, 0, 1]), F('g_FlowStep', 0, 4, [0, 3, 4, 5, 9]),
        F('g_ChartScoringBeats', 0, 2, [0, 10, 100, 0xFF00]),
        F('g_Score', 0, 4, [0, 500, 5000, 9000, 0x80000000]), F('g_Score', 4, 4, [0, 500, 5000, 9000]),
        F('g_MatchFinished', 0, 1, [0, 1])],
        stub=['Practice_LoadScene', 'Match_UpdateFrame', 'Practice_DrawHud', 'Pause_CheckOpen',
              'PracticeResult_ResetChoice', 'PracticeResult_Update', 'Practice_ExitToMenu', 'LoopSfx_UpdateFade']),
    scenario('Match_Prepare', 'route/retry', source='forcepaths', trials=400, forced=[
        F('g_FlowSubStep', 0, 4, [0, 0, 1]), F('g_FlowStep', 0, 4, [0, 1, 2, 3, 4]),
        F('g_RetryRequested', 0, 1, [0, 1, 0x80]), F('g_RouteIndex', 0, 1, [0, 1, 2, 0xFF]),
        F('g_RouteNode', 0, 1, [0, 3, 8, 16]), F('g_RouteNodeState', 0, 1, [0, 1, 2, 3, 0x80]),
        F('g_RouteNodeState', 3, 1, [0, 2]), F('g_ActiveSide', 0, 1, [0, 1]),
        F('g_PlayerCharacter', 0, 4, [0, 5, 12, 3]), F('g_PlayerCharacter', 4, 4, [0, 5, 12, 3]),
        F('g_PlayerCostume', 0, 1, [0, 1, 2]), F('g_PlayerCostume', 1, 1, [0, 1, 2])],
        stub=['Hud_ResetMatchState', 'Chart_Load', 'Match_ResetState', 'LoopSfx_StartPair'], stub_args={'Chart_Load': 1},
        always=['g_ActiveSide'],
        note='g_ActiveSide is forced every trial: a fuzzed side such as 0xD8 (-40) makes g_PlayerCommandMode[side] '
             'alias g_PlayerCharacter[1], which retail loads after storing the rival stage and the C build before '
             '(out-of-bounds index, undefined in C; the game only holds 0/1). Found by this tool, 2026-11-26.'),
    scenario('Command_SelectNext', 'sections', source='forcepaths', trials=400, forced=[
        F('g_GameType', 0, 2, [1, 2, 3]), F('g_ActiveSide', 0, 1, [0, 1]),
        F('g_SectionBeatsLeft', 0, 2, [0, 3, 4, 5, 6, 9, 10, 13, 14, 17, 18, 30, 0xFFFF]),
        F('g_SectionTurn', 0, 1, [0, 1, 2, 3, 3, 4]), F('g_CommandsStarted', 0, 1, [0, 0, 1])] + [
        x for side in (0, 50) for x in (
            F('g_MatchSide', side + 32, 2, [0, 0, 0, 1]),
            F('g_MatchSide', side + 24, 2, [0, 1, 5, 0x2A, 0x2B, 0x32, 0x40, 0x50, 0x51, 0xFFFF]),
            F('g_MatchSide', side + 26, 1, [0, 1]), F('g_MatchSide', side + 28, 2, [0, 1, 2, 3, 4, 5, 6]))]
        + MATCH_SIDE_FLAGS),
    scenario('PracticeResult_DrawAndInput', 'results/pad', source='forcepaths', trials=500, forced=[
        F('g_ActiveSide', 0, 1, [0, 1]), F('g_PauseChoice', 0, 1, [0, 1, 0xFF]),
        F('g_Pad', 2, 2, [0, 0x8000, 0x2000, 0xA000, 0x800, 0x40, 0x8800, 0x2040, 0xA840]),
        F('g_Pad', 10, 2, [0, 0x8000, 0x2000, 0xA000, 0x800, 0x40, 0x2840]),
        F('g_DanceRateTotal', 0, 4, [1, 7, 100, 0xFFFFFFFF]), F('g_DanceRateTotal', 4, 4, [1, 7, 100]),
        F('g_JustCommandTotal', 0, 4, [1, 3, 50]), F('g_JustCommandTotal', 4, 4, [1, 3, 50]),
        F('g_GoodCount', 0, 4, [0, 5, 0x7FFFFFFF, 0x80000000]), F('g_PerfectCount', 4, 4, [0, 2, 0x80000001])]),
    scenario('MatchEnd_DecideWinner', 'sub-steps', source='forcepaths', trials=500, forced=[
        F('g_FlowSubStep', 0, 4, [0, 1, 1, 1, 2, 3, 4, 5, 6]), F('g_GameType', 0, 2, [1, 1, 2, 3]),
        F('g_ActiveSide', 0, 1, [0, 1]), F('g_MatchWinner', 0, 1, [0, 0, 0, 1, 2, 3]),
        F('g_MatchEndReady', 0, 1, [0, 1, 1]), F('g_MatchEndReady', 1, 1, [0, 1, 1]),
        F('g_Score', 0, 4, [0, 500, 5000, 20000, 20500, 0x80000000]),
        F('g_Score', 4, 4, [0, 500, 5000, 20000, 20900, 0x7FFFFFFF]),
        F('g_ChartScoringBeats', 0, 2, [0, 10, 50, 100])]
        + [F('MatchEnd_WinnerPoseFlags', k, 1, [0, 1]) for k in range(6)] + [
        F('g_Stage11Side', 0, 1, [0, 1, 0xFF]), F('D_8006EF58', 0, 2, [0xFFFF, 0xFFFF, 3]),
        F('g_PlayerCharacter', 0, 4, [0, 10, 14, 3]), F('g_PlayerCharacter', 4, 4, [0, 10, 14, 3])]),
    scenario('Chart_Load', 'fuzz only', source='forcepaths'),
    scenario('Match_ResetState', 'fuzz only', source='forcepaths'),
    # --- directed (agent C)
    scenario('RetryMenu_Draw', 'pad/choice', source='directed', p=1, fuzz=False, trials=80, forced=[
        F('g_PadStatus', 0, 4, 'RND'), F('g_GameType', 0, 2, [1, 2]), F('g_ActiveSide', 0, 1, [0, 1])],
        regs={'a0': [0, 1]}),
    scenario('GameFlow_Update', 'challenger entry', source='directed', p=1, fuzz=False, trials=160, forced=[
        F('g_FlowPhase', 0, 4, 1), F('g_ChallengerFlag', 0, 1, rng_range(1, 0x70) + [0xFF, 0x80]),
        F('g_FrameStep', 0, 4, [1, 2]), F('g_FlowStep', 0, 4, rng_range(0, 9)),
        F('g_FlowSubStep', 0, 4, rng_range(0, 4)), F('g_PauseActive', 0, 1, [0, 1]),
        F('g_StageSkipEnabled', 0, 1, [0, 1])], stub=['Match_Update', 'Match_Prepare']),
    scenario('GameFlow_Update', 'stage skip/pads', source='directed', p=1, fuzz=False, trials=240, forced=[
        F('g_FlowPhase', 0, 4, 1), F('g_ChallengerFlag', 0, 1, 0), F('g_Pad', 0, 4, 'RND'), F('g_Pad', 8, 4, 'RND'),
        F('g_FlowStep', 0, 4, rng_range(0, 9)), F('g_FlowSubStep', 0, 4, rng_range(0, 4)),
        F('g_PauseActive', 0, 1, [0, 0, 1]), F('g_StageSkipEnabled', 0, 1, [0, 1]), F('g_ActiveSide', 0, 1, [0, 1])],
        stub=['Match_Update', 'Match_Prepare']),
    scenario('GameFlow_Update', 'phases', source='directed', p=1, fuzz=False, trials=32,
             forced=[F('g_FlowPhase', 0, 4, [0, 2, 3, -1])], stub=['Match_Update', 'Match_Prepare']),
    scenario('GameFlow_FinishMatch', 'route/save', source='directed', p=1, fuzz=False, trials=480, forced=[
        F('g_ChallengerFlag', 0, 1, [0, 0, 0, 1]), F('g_MatchWinner', 0, 1, [0, 1, 2]), F('g_ActiveSide', 0, 1, [0, 1]),
        F('g_RouteNode', 0, 1, rng_range(0, 18)), F('g_RouteBranchFlagA', 0, 1, [0, 1]),
        F('g_PlayerCommandMode', 2, 1, [0, 1]), F('g_FeverMode', 0, 1, [0, 1]),
        F('g_LampMatchPlayers', 0, 1, [0, 1, 0xFF]), F('g_RouteIndex', 0, 1, rng_range(0, 6)),
        F('g_RetryRequested', 0, 1, [0, 1]), F('D_8004F650', 0x31, 4, 'RND'), F('D_8004F650', 0x35, 2, 'RND'),
        F('D_8004F650', 0xD, 4, 'RND'), F('D_8004F650', 0x11, 4, 'RND'), F('g_SaveScoreThreshold', 0, 4, 'RND'),
        F('g_TotalScore', 0, 4, 'RND')]),
    scenario('GameFlow_FinishMatch', 'route branching (1P win)', source='directed', p=1, fuzz=False, trials=600,
             forced=[F('g_ChallengerFlag', 0, 1, 0), F('g_MatchWinner', 0, 1, 1), F('g_ActiveSide', 0, 1, 0),
                     F('g_RouteNode', 0, 1, [2, 4, 8, 8, 8, 9, 3, 5]), F('g_RouteBranchFlagA', 0, 1, [0, 1]),
                     F('g_PlayerCommandMode', 2, 1, [0, 1]), F('g_FeverMode', 0, 1, [0, 1]),
                     F('g_LampMatchPlayers', 0, 1, [0, 0xFF]), F('g_RouteIndex', 0, 1, rng_range(0, 4)),
                     F('D_8004F650', 0x31, 4, 'RND'), F('D_8004F650', 0x1A, 1, [0, 1]),
                     F('D_8004F650', 0x1C, 1, [0, 1]), F('D_8004F650', 0x1D, 1, [0, 1]),
                     F('D_8004F650', 0x1E, 1, [0, 1])]),
    scenario('Campaign_RecordClearUnlocks', 'unlocks', source='directed', p=1, fuzz=False, trials=200,
             donor='GameFlow_Update', forced=[
                 F('g_PlayerCharacter', 0, 4, rng_range(0, 13)), F('g_PlayerCharacter', 4, 4, rng_range(0, 13)),
                 F('g_ActiveSide', 0, 1, [0, 1]), F('g_RouteIndex', 0, 1, rng_range(0, 6)),
                 F('D_8005FB81', 0, 1, [0, 1, 2, 3, 0x80]), F('D_8004F650', 0x17, 1, [0, 1]),
                 F('D_8004F650', 0x18, 1, [0, 1]), F('D_8004F650', 0x19, 1, [0, 1]), F('D_8004F650', 0x1B, 1, [0, 1]),
                 F('D_8004F650', 0x1F, 4, [0, 0x01010101, 0x01000101]),
                 F('D_8004F650', 0x23, 4, [0, 0x01010101, 0x01000101]),
                 F('D_8004F650', 0x27, 4, [0, 0x01010101, 0x00010001]), F('D_8004F650', 0x31, 4, 'RND')]),
    scenario('Hud_DrawCommandRow', 'buttons/gauge', source='directed', p=1, fuzz=False, trials=320, forced=[
        F(SYNTH, 0, 2, BTN), F(SYNTH, 2, 2, BTN + [1, 0]), F(SYNTH, 4, 2, BTN + [3]), F(SYNTH, 6, 2, BTN),
        F(SYNTH, 8, 2, BTN + [0]), F(SYNTH, 10, 2, 0), F('g_SideAnim', 0x10, 1, [0xFF, 0, 1, 2, 3, 4, 5]),
        F('g_SideAnim', 0x34, 1, rng_range(0, 6)), F('g_SideAnim', 0xE, 1, [0, 1]), F('g_SideAnim', 0x32, 1, [0, 1]),
        F('g_GameType', 0, 2, [1, 3]), F('g_CommandsStarted', 0, 1, [0, 1])],
        regs={'a0': [0x20, 0x100], 'a1': [0x10, 0xA0], 'a2': SYNTH, 'a3': [0, 1]}),
    scenario('LoopSfx_UpdateFade', 'fade modes', source='directed', p=1, fuzz=False, trials=480, forced=[
        F('g_LoopSfxFadeMode', 0, 2, [0, 1, 2, 3, -1]), F('g_LoopSfxFadeElapsed', 0, 2, rng_range(0, 21)),
        F('g_LoopSfxFadeDuration', 0, 2, rng_range(2, 21)), F('g_LoopSfxVolume', 0, 1, 'RND'),
        F('g_LoopSfxFadeTarget', 0, 1, 'RND'), F('g_LoopSfxFadeStart', 0, 1, 'RND'),
        F('g_LoopSfxFadeEnd', 0, 1, 'RND')]),
    scenario('Pause_UpdateMenu', 'pad/choice', source='directed', p=1, fuzz=False, trials=240, forced=[
        F('g_Pad', 2, 2, [0x1000, 0x4000, 0x5000, 0x800, 0x40, 0, 0x840, 0x1040]),
        F('g_Pad', 0xA, 2, [0x1000, 0x4000, 0x5000, 0x800, 0x40, 0, 0x840]), F('g_PauseChoice', 0, 1, [0, 1]),
        F('g_ActiveSide', 0, 1, [0, 1]), F('g_PadStatus', 0, 4, [0x41004100, 0x73007300, 0x41014100])]),
    scenario('Hiro_PlayVoice', 'Hiro on stage 6', source='directed', p=1, fuzz=False, trials=240, forced=[
        F('g_Actors', 0, 4, SYNTH), F('g_Actors', 8, 4, SYNTH), F(SYNTH, 4, 1, [8, 8, 8, 2]),
        F('g_StageObject', 0, 4, SYNTH + 0x100), F(SYNTH, 0x100, 1, [6, 6, 0]), F('D_801E53C7', 0, 1, [0, 1]),
        F('g_HypeVoiceDone', 0, 1, [0, 1]), F('g_TurnOwner', 0, 1, [0, 1, 2])], regs={'a0': [0, 1]}),
    scenario('TimingGauge_Draw', 'gauge', source='directed', p=1, fuzz=False, trials=240, forced=[
        F('g_GameType', 0, 2, [3, 3, 1]), F('g_BeatIndex', 0, 2, [0, 1, 5]), F('g_SectionTurn', 0, 1, [0, 1]),
        F('g_FramesSinceBar', 0, 2, rng_range(0, 200)), F('g_CommandsStarted', 0, 1, [0, 1]),
        F('g_SideAnim', 0x8, 2, [0xFFFF] + rng_range(0, 100)), F('g_SideAnim', 0x2C, 2, [0xFFFF] + rng_range(0, 100)),
        F('g_SideAnim', 0xA, 2, 'RND'), F('g_SideAnim', 0x2E, 2, 'RND')],
        regs={'a2': [0, 1], 'a3': [0, 1, 0xFFFFFFFF]}),
    scenario('Hud_DrawCommandFrame', 'beat frame', source='directed', p=1, fuzz=False, trials=120, forced=[
        F('g_CommandsStarted', 0, 1, [0, 1]), F('g_FramesSinceAheadBeat', 0, 2, rng_range(0, 7)),
        F('g_BeatAheadIndex', 0, 2, rng_range(0, 8))]),
    scenario('LampMeter_Update', 'lamp states', source='directed', p=1, fuzz=False, trials=600,
             forced=lamp_lanes(rng_range(0, 6), rng_range(0, 8), [0, 1, 2, 3, 3]) + [
                 F('LampMeter', 0xE4, 1, [0, 0, 6, 7, 8]), F('LampMeter', 0xE5, 1, [0, 0, 6, 7, 8]),
                 F('LampMeter', 0xE8, 1, [0, 1, 1]), F('LampMeter', 0xE9, 1, [0]), F('g_FrameStep', 0, 4, [1, 2, 3])]),
    scenario('LampMeter_UpdateMatchFinale', 'finale states', source='directed', p=1, fuzz=False, trials=600,
             donor='GameFlow_Update',
             forced=lamp_lanes(rng_range(0, 6), rng_range(0, 6), [1, 2, 3, 3]) + [
                 F('LampMeter', 0xEA, 1, [0, 1, 2, 2, 3, 4, 4, 5]), F('LampMeter', 0xEB, 1, rng_range(0, 4)),
                 F('LampMeter', 0xEC, 1, rng_range(0, 6)), F('LampMeter', 0xE6, 1, [0, 1]),
                 F('LampMeter', 0xE7, 1, [0, 1]), F('g_LampMatchPlayers', 0, 1, [0xFF, 0, 1, 2]),
                 F('g_FrameStep', 0, 4, [1, 2, 3])]),
    # --- pop-up slot states
    scenario('HudPopup_UpdateSide', 'slot states', source='popup', fuzz=False, cases=None,
             mutate=popup_slots('HudPopup_UpdateSide')),
    scenario('HudPopup_UpdateGlyphs', 'slot states', source='popup', fuzz=False, cases=None,
             mutate=popup_slots('HudPopup_UpdateGlyphs')),
    # --- forced HUD states (agent A); Hud_DrawButtonPopup compares all ten stack words of every call
    *[scenario(n, 'hud fields', source='hud', fuzz=False, mutate=hud_fields(n)) for n in (
        'Hud_UpdateScorePanelColors', 'Hud_ScoreColorForScore', 'Hud_DrawScorePanelP1', 'Hud_DrawScorePanelP2',
        'Hud_DrawScore', 'Hud_DrawBothSides', 'Hud_AnimateAttackStock', 'Hud_DrawAttackStockP1',
        'Hud_DrawAttackStockP2', 'Hud_DrawMatchOverlay')],
    scenario('Hud_DrawButtonPopup', 'icons/triggers', source='hud', fuzz=False, trials=600, mutate=button_popup,
             strict_all=True),
    # --- Match_UpdateFrame directed run (all captures; cases differing only by a NULL command row are set aside)
    *[scenario('Match_UpdateFrame', label, source='match_frame', fuzz=False, cases=None, trials=trials,
               mutate=match_frame(bias), setup=command_row_watch, check=command_row_artifact)
      for bias, label, trials in ((0, 'general', 5000), (1, 'bar judgement', 5000), (2, 'fever/shared dance', 2500),
                                  (3, 'section change', 5000))],
]

# stack: routine -> (stack slots, slots kept as captured, trials). Their stack arguments: y u v clut w h tpage
# scale angle|semi ot (PolyFT4) and x y u v clut w h tpage abr ot (PolyGT4); the OT pointer is kept.
STACK_PRESETS = {
    'PolyFT4_DrawRotScaledCentered': (10, {9}, 300),
    'PolyFT4_DrawScaledCenteredY85': (10, {9}, 300),
    'PolyGT4_DrawGradientRect': (10, {9}, 400),
    'PolyGT4_DrawGradientRectMirrored': (10, {9}, 400),
}
STACK_VALUES = [0, 1, 2, 3, 4, 0x7F, 0x80, 0xFF, 0x100, 0x7FFF, 0x8000, 0xFFFF, 0xFFFFFFFF, 0xFFFF8000, 0x1000,
                0x10000]

# regs: routine -> {register: values}, trials
REG_PRESETS = {
    'HudPopup_UpdateSide': ({'a0': [0, 1], 'a1': rng_range(0, 9)}, 200),
    'Hud_AnimateAttackStock': ({'a0': rng_range(0, 16) + [0x101, 0xFFFFFF02, 0xFFFFFFFF]}, 200),
    'Hud_DrawButtonPopup': ({'a0': [0, 1, 0x100, 0x101, 0xFFFFFF00, 0xFFFFFF01]}, 200),
    # u8 choice: zero-extended values only (the one retail caller loads it with lbu; the C trusts the O32
    # promotion, retail masks a0 with 0xFF again, so a0 = 0x100 would differ without being reachable)
    'RetryMenu_Draw': ({'a0': [0, 1, 2, 0xFF]}, 200),
    'Hiro_PlayVoice': ({'a0': [0, 1]}, 200),
    'Hud_DrawCommandFrame': ({'a0': [0, 0x20, 0x100, 0xFFFF], 'a1': [0, 0x10, 0xA0, 0xFFFF]}, 200),
}


# ---------------------------------------------------------------------------------------------------------------
# Engine

class Ctx:
    def __init__(self):
        self.A, self.B = G.load_retail()
        G.prepare(self.A)
        self.states = {}

    def captures(self, name, cases):
        if name not in self.states:
            while len(self.states) >= 2:                    # 2 MB per capture: keep two routines' worth
                self.states.pop(next(iter(self.states)))
            self.states[name] = list(G.captures(name)) if (G.CAPTURES / name).is_dir() else []
        return self.states[name][:cases] if cases else self.states[name]


def states_for(ctx, sc):
    states = ctx.captures(sc['routine'], sc['cases'])
    if states:
        return states, False
    donor = sc['donor'] or next((d for d in G.DONORS if (G.CAPTURES / d).is_dir()), None)
    if donor is None:
        raise SystemExit(f'{sc["routine"]}: no captures and no donor captures in {G.CAPTURES}')
    return ctx.captures(donor, None)[:2], True


def value(rng, spec, width):
    v = rng.choice(spec) if isinstance(spec, list) else spec
    if v == 'RND':
        return rng.getrandbits(8 * width)
    if v == 'SYNTH':
        return SYNTH
    return v


def add_stubs(names, nargs):
    """Overlay routines replaced in both machines by a recorded call (target STUB_MARK + index, nargs registers)."""
    def setup(m):
        for i, n in enumerate(names):
            entry = m.img.syms[n][0]

            def hit(mu, addr, size, data, i=i, k=nargs.get(n, 0)):
                r = [mu.reg_read(G.UREG[j]) for j in (4, 5, 6, 7)][:k]
                m.calls.append((STUB_MARK + i, *r, *([0] * (8 - k))))
                m.callers.append(None)
                m.argmem.append({})
                m.local_args.append(set())
                m.stack_words.append((0,) * G.STACK_WORDS)
                mu.reg_write(R.UC_MIPS_REG_V0, m.rng.getrandbits(16))
                mu.reg_write(R.UC_MIPS_REG_PC, mu.reg_read(R.UC_MIPS_REG_RA))
            m.mu.hook_add(UC_HOOK_BLOCK, hit, begin=entry, end=entry)
    return setup


def strict_check(ma, mb, all_words):
    for i, (x, y) in enumerate(zip(ma.calls, mb.calls)):
        n = ALL_WORDS if all_words else STRICT.get(x[0], 0)
        if x[0] != y[0] or not n:
            continue
        for k in range(n):
            va, vb = ma.stack_words[i][k], mb.stack_words[i][k]
            if va != vb and not G.same_pointer(ma, mb, va, vb):
                return [f'call {i} {x[0]:08X} stack word {k}: {va:X} vs {vb:X}']
    return []


def run_set(ctx, sc, trials, seed, cover=None, progress=True):
    name = sc['routine']
    A, B = ctx.A, ctx.B
    states, synthetic = states_for(ctx, sc)
    targets = G.globals_read_deep(name) if sc['fuzz'] else ()
    rng = random.Random(f'{seed}/{name}/{sc["label"]}')
    stats, fault_kinds = collections.Counter(), collections.Counter()
    failures = []
    setups = [f for f in (sc['setup'], add_stubs(sc['stub'], sc['stub_args']) if sc['stub'] else None) if f]
    t0 = time.time()
    for t in range(trials):
        meta, ram, spad = states[t % len(states)]
        regs = dict(meta['regs']['gpr'] if 'gpr' in meta['regs'] else meta['regs'])
        image = bytearray(G.fuzz(ram, rng, 8, targets) if sc['fuzz'] and t % 3 else ram)
        if synthetic or sc['source'] == 'directed':            # a random block at SYNTH (pointer targets)
            image[SYNTH & 0x1FFFFF:(SYNTH & 0x1FFFFF) + 0x400] = bytes(rng.getrandbits(8) for _ in range(0x400))
        if synthetic:
            for r in ('a0', 'a1', 'a2', 'a3'):
                regs[r] = f'{rng.choice([SYNTH, SYNTH + 0x100, rng.choice(G.INTERESTING) & 0xFFFFFFFF, rng.getrandbits(16)]):08X}'
        for addr, width, spec in sc['forced']:
            if rng.random() < sc['p'] or addr in sc['always']:
                wr(image, addr, width, value(rng, spec, width))
        for r, spec in sc['regs'].items():
            if rng.random() < sc['p']:
                regs[r] = f'{value(rng, spec, 4) & 0xFFFFFFFF:08X}'
        if sc['stack']:
            sp = int(regs['sp'], 16)
            for k, spec in sc['stack'].items():
                wr(image, sp + 0x10 + 4 * k, 4, value(rng, spec, 4))
        if sc['mutate']:
            sc['mutate'](image, regs, rng)
        problems, ma, mb, timed_out = G.run_case(
            name, A, B, bytes(image), spad, regs, seed * 100000 + t,
            setup=(lambda m: [f(m) for f in setups]) if setups else None, cover=cover)
        problems = problems + strict_check(ma, mb, sc['strict_all'])
        stats['trials'] += 1
        stats['timeouts'] += timed_out
        stats['faults'] += bool(ma.fault or mb.fault)
        if ma.fault:
            fault_kinds[ma.fault.split(' at ')[0] + (' in ' + str((ma.img.name_of(ma.mu.reg_read(R.UC_MIPS_REG_PC))
                                                                   or ('resident',))[0]))] += 1
        stats['calls'] += len(ma.calls)
        reason = sc['check'](problems, ma, mb) if problems and sc['check'] else None
        if reason:
            stats['set_aside'] += 1
            stats['set_aside: ' + reason] += 1
            problems = []
        if problems:
            stats['differences'] += 1
            if len(failures) < 3:
                failures.append(dict(trial=t, problems=problems[:2]))
        if progress and (t + 1) % 250 == 0:
            print(f'    {name} [{sc["label"]}] {t + 1}/{trials} differences {stats["differences"]} '
                  f'({time.time() - t0:.0f} s)', flush=True)
    return dict(label=sc['label'], source=sc['source'], states='synthetic' if synthetic else 'captured',
                trials=stats['trials'], differences=stats['differences'], faults=stats['faults'],
                timeouts=stats['timeouts'], set_aside=stats['set_aside'],
                set_aside_reasons={k[len('set_aside: '):]: v for k, v in stats.items() if k.startswith('set_aside: ')},
                calls=stats['calls'], fault_kinds=dict(fault_kinds.most_common(4)),
                forced=sorted({f'{a:08X}' for a, _w, _v in sc['forced']}),
                registers=sorted(sc['regs']), stubbed=sc['stub'], failures=failures,
                **({'note': sc['note']} if sc['note'] else {}),
                seconds=round(time.time() - t0, 1))


def stack_set(name, slots, keep, trials):
    def mutate(ram, regs, rng):
        """Random stack arguments (slots not in keep) and random integer register arguments."""
        sp = int(regs['sp'], 16) & 0x1FFFFF
        for k in range(slots):
            if k in keep:
                continue
            r = rng.random()
            v = rng.choice(STACK_VALUES) if r < 0.3 else rng.getrandbits(16) if r < 0.6 else \
                rng.getrandbits(32) if r < 0.8 else struct.unpack_from('<I', ram, sp + 0x10 + 4 * k)[0]
            struct.pack_into('<I', ram, sp + 0x10 + 4 * k, v)
        for reg in ('a0', 'a1', 'a2', 'a3'):
            cur = int(regs[reg], 16)
            if not (0x80000000 <= cur < 0x80200000) and rng.random() < 0.5:
                regs[reg] = f'{rng.choice([rng.getrandbits(32), rng.getrandbits(16), rng.choice(STACK_VALUES)]):08X}'
    return scenario(name, f'stack {slots} slots, keep {sorted(keep)}', source='stack', fuzz=False, cases=None,
                    trials=trials, mutate=mutate)


def regs_set(name, choices, trials):
    return scenario(name, 'regs ' + ' '.join(f'{r}={len(v)} values' for r, v in choices.items()), source='regs',
                    p=1, cases=None, trials=trials, regs=dict(choices))


def parse_values(spec):
    out = []
    for part in spec.split(','):
        if '..' in part:
            lo, hi = part.split('..')
            out += list(range(int(lo, 0), int(hi, 0) + 1))
        else:
            out.append(int(part, 0))
    return out


# ---------------------------------------------------------------------------------------------------------------
# Coverage

def block_starts(name, A):
    """Retail basic blocks of a routine: its entry, every branch target label and the fall-through after each
    conditional branch's delay slot (from the retail split's assembly)."""
    text = (G.D.work('game_flow_retail') / 'asm/nonmatchings/game_flow' / f'{name}.s').read_text(encoding='utf-8')
    lo, size = A.syms[name][:2]
    ins = [(int(a, 16), op.strip()) for a, op in
           re.findall(r'/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(.*)', text)]
    ins = [(a, op) for a, op in ins if lo <= a < lo + size]
    starts = {lo} | {int(a, 16) for a in re.findall(r'^\s*\.L([0-9A-F]{8}):', text, re.M)
                     if lo <= int(a, 16) < lo + size}
    for i, (_a, op) in enumerate(ins):
        mnemonic = op.split()[0] if op else ''
        if mnemonic.startswith('b') and mnemonic not in ('b', 'break') and i + 2 < len(ins):
            starts.add(ins[i + 2][0])
    return sorted(starts)


def coverage_of(starts, executed):
    return [s for s in starts if s in executed]


# ---------------------------------------------------------------------------------------------------------------
# CLI

def label_of(addr):
    if SYNTH <= addr < SYNTH + 0x400:
        return f'SYNTH+0x{addr - SYNTH:X}'
    for n, x in sorted(RETAIL.items(), key=lambda kv: -kv[1]):
        if x <= addr < x + 0x100:
            return n if addr == x else f'{n}+0x{addr - x:X}'
    return ''


def show(v):
    if isinstance(v, int):
        return f'0x{v & 0xFFFFFFFF:X}'
    if isinstance(v, list):
        items = [show(x) for x in v]
        return '[' + ', '.join(items[:12]) + (f', ... ({len(items)} values)' if len(items) > 12 else '') + ']'
    return str(v)


def selected(names):
    known = {sc['routine'] for sc in SCENARIOS}
    for n in names:
        if n not in known:
            raise SystemExit(f'no scenario set for {n}; known: {", ".join(sorted(known))}')
    return [sc for sc in SCENARIOS if not names or sc['routine'] in names]


def run_sets(ctx, sets, args, cover_by_routine=None):
    out = collections.OrderedDict()
    for sc in sets:
        trials = args.trials or sc['trials']
        cover = None
        if cover_by_routine is not None:
            cover = cover_by_routine.setdefault(sc['routine'], set())
        r = run_set(ctx, sc, trials, args.seed, cover)
        out.setdefault(sc['routine'], []).append(r)
        status = 'pass' if not r['differences'] else 'FAIL'
        print(f'{sc["routine"]} [{r["label"]}] {status}: {r["trials"]} trials, {r["differences"]} differences, '
              f'{r["faults"]} faults, {r["timeouts"]} timeouts, {r["set_aside"]} set aside ({r["seconds"]} s)',
              *(r['failures'][:1]), flush=True)
    return out


def coverage_report(ctx, name, scen_cover, args):
    A, B = ctx.A, ctx.B
    starts = block_starts(name, A)
    suite = set()
    t0 = time.time()
    r = G.test(name, A, B, 4, 12, cover=suite)
    executed_s = set(coverage_of(starts, suite))
    executed_d = set(coverage_of(starts, scen_cover))
    both = executed_s | executed_d
    rep = dict(blocks=len(starts), suite=len(executed_s), scenarios=len(executed_d), union=len(both),
               suite_result=r['result'], suite_cases=r.get('cases', 0),
               scenarios_only=len(executed_d - executed_s),
               missed=sorted(f'{a:08X}' for a in set(starts) - both))
    print(f'{name} retail blocks {len(starts)}: suite {len(executed_s)} ({r["result"]}, {r.get("cases", 0)} cases), '
          f'scenarios {len(executed_d)}, together {len(both)}; scenario-only {rep["scenarios_only"]}; '
          f'missed {rep["missed"][:20]}{" ..." if len(rep["missed"]) > 20 else ""} ({time.time() - t0:.0f} s)',
          flush=True)
    return rep


def write_json(path, results, argv):
    path = Path(path)
    old = json.loads(path.read_text(encoding='utf-8')) if path.exists() else {}
    routines = old.get('routines', {})
    for name, entry in results.items():
        routines.setdefault(name, {}).update(entry)
    doc = dict(tool='tools/game_flow_directed.py',
               about='Directed differential runs of the retail Game Flow C (machine A retail bytes, machine B the '
                     'built body); differences counts trials with any difference; retail_blocks counts the retail '
                     'basic blocks machine A entered (entry, branch targets, fall-through after conditional '
                     'branches).',
               reproduce='python tools/game_flow_directed.py all --json decomp/game_flow/directed_results.json',
               last_command='python tools/game_flow_directed.py ' + ' '.join(argv),
               routines=dict(sorted(routines.items())))
    path.write_text(json.dumps(doc, indent=1) + '\n', encoding='utf-8', newline='\n')
    print(f'results written to {path}')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0], formatter_class=argparse.RawTextHelpFormatter)
    ap.add_argument('command', choices=['list', 'scenarios', 'stack', 'regs', 'coverage', 'all'])
    ap.add_argument('names', nargs='*', help='routines (stack/regs: NAME then register specs such as a1=0..7)')
    ap.add_argument('--trials', type=int, default=0, help='trials per scenario set (default: each set\'s own)')
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--slots', type=int, help='stack: number of stack argument slots')
    ap.add_argument('--keep', default='', help='stack: slots left as captured (pointers), e.g. 9')
    ap.add_argument('--json', help='merge the results into this file (e.g. decomp/game_flow/directed_results.json)')
    args = ap.parse_args()
    argv = sys.argv[1:]

    if args.command == 'list':
        for sc in selected(args.names):
            print(f'{sc["routine"]} [{sc["label"]}] ({sc["source"]}, {sc["trials"]} trials, p={sc["p"]}, '
                  f'fuzz={sc["fuzz"]}, stubs={sc["stub"]})')
            for a, w, v in sc['forced']:
                print(f'    {a:08X} w{w} {label_of(a)}: {show(v)}')
            for r, v in sc['regs'].items():
                print(f'    ${r}: {show(v)}')
            if sc['mutate']:
                print(f'    generator: {(sc["mutate"].__doc__ or sc["mutate"].__name__).splitlines()[0]}')
        return

    ctx = Ctx()
    results = {}
    if args.command == 'scenarios':
        for name, sets in run_sets(ctx, selected(args.names), args).items():
            results[name] = dict(scenarios=sets)
    elif args.command == 'stack':
        if args.names:
            name = args.names[0]
            slots, keep, trials = STACK_PRESETS.get(name, (None, set(), 300))
            if args.slots:
                slots, keep = args.slots, {int(k) for k in args.keep.split(',') if k}
            if not slots:
                raise SystemExit(f'stack {name}: give --slots N [--keep i,j]')
            presets = {name: (slots, keep, trials)}
        else:
            presets = STACK_PRESETS
        sets = [stack_set(n, s, k, t) for n, (s, k, t) in presets.items()]
        for name, rs in run_sets(ctx, sets, args).items():
            results[name] = dict(stack=rs)
    elif args.command == 'regs':
        if args.names:
            choices = {}
            for spec in args.names[1:]:
                reg, vals = spec.split('=')
                choices[reg] = parse_values(vals)
            presets = {args.names[0]: (choices, 200)}
        else:
            presets = REG_PRESETS
        sets = [regs_set(n, c, t) for n, (c, t) in presets.items()]
        for name, rs in run_sets(ctx, sets, args).items():
            results[name] = dict(regs=rs)
    elif args.command in ('coverage', 'all'):
        if args.command == 'coverage' and not args.names:
            raise SystemExit('coverage NAME [...]')
        cover = {}
        sets = selected(args.names if args.command == 'coverage' else [])
        for name, rs in run_sets(ctx, sets, args, cover).items():
            results[name] = dict(scenarios=rs, retail_blocks=coverage_report(ctx, name, cover[name], args),
                                 command=f'python tools/game_flow_directed.py coverage {name}')
        if args.command == 'all':
            for kind, sets in (('stack', [stack_set(n, s, k, t) for n, (s, k, t) in STACK_PRESETS.items()]),
                               ('regs', [regs_set(n, c, t) for n, (c, t) in REG_PRESETS.items()])):
                for name, rs in run_sets(ctx, sets, args).items():
                    results.setdefault(name, {})[kind] = rs
                    results[name].setdefault('command', f'python tools/game_flow_directed.py {kind} {name}')
    total = sum(r['differences'] for e in results.values() for k in ('scenarios', 'stack', 'regs')
                for r in e.get(k, []))
    trials = sum(r['trials'] for e in results.values() for k in ('scenarios', 'stack', 'regs') for r in e.get(k, []))
    print(f'{len(results)} routines, {trials} trials, {total} with differences')
    if args.json:
        write_json(args.json, results, argv)
    sys.exit(1 if total else 0)


if __name__ == '__main__':
    main()
