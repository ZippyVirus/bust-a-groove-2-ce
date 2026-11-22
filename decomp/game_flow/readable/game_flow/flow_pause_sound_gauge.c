/*
 * flow_pause_sound_gauge.c -- Game Flow 0x80096A94..0x800988CB (slice D):
 * the state-15 entry points (init, per-frame update, match finish and route
 * advance), the pause menu, looping-sound volume envelopes, the command-row
 * HUD and the practice timing gauge, and the first match sub-states.
 * Component: Game Flow (BUST2.BIN entry 4, RAM 0x8008F6C0..0x8009EDFA).
 *
 * MANUALLY MAINTAINED readable representation. NOT compilable source and not
 * guaranteed behaviour-equivalent: delay slots, register reuse and exact
 * integer widths are summarised. Each function names the raw file it was
 * checked against (decomp/game_flow/raw/linked/<ADDR>_<Name>.c) and the
 * instruction ranges read with gfdis.py. No CE patch touches this slice
 * (current bytes == retail bytes for 0x80096A94..0x800988CB).
 *
 * Exe routines used here (names from main_executable/annotations.json):
 *   Frame_EndCleanup      8002C9CC  SetDispMask(0), clears two per-buffer words, calls 80047F88
 *   Sfx_StopAll           8002CF88  calls 8003B09C(0), sets all 24 voice slots (0x8006EEE8, 8 bytes) to 0xFFFF
 *   Match_ReplayReset     80031E70  per-dancer reset loop over g_Actors (starts with Frame_ResetGraphics)
 *   Sfx_PlayInSlot        8002D050  (slot, id, volL, volR, extra); CE hook at entry (Frida id remap)
 *   Sfx_SetSlotVolume     8002D3C0  (slot, volL, volR), scaled by a master volume
 *   Tile_AddRect          8002E96C  (const s16 rect[4] {x,y,w,h}, const u8 rgb[3], u32 *ot_slot)
 *   Pad_SetVibration      80022BE4  (mode, port, frames); mode > 0 sets the timer for port
 * Member notation on objects without a canonical struct (NOTATION only):
 *   g_StageObject->kind              = byte +0 of *(u8 **)0x8008A2C8
 *   g_Actors[side]->character        = byte +4 of *(u8 **)(0x80060E30 + side*8)
 *   g_HudSprites[n].u/.v/.clut/.tpage = TimSprite fields of record n at 0x80055FCC
 */
#include "../bag2_game_flow_types.h"
#include "../game_flow_globals.h"
#include "../bag2_game_flow_externals.h"
/* PsyQ packet types (TILE, SPRT), TimSprite, OT_LINK, PAD_HELD/PAD_PRESSED,
 * g_RouteIndex (0x8005FB50), g_RouteNode (0x8005FC7C), g_XaTrackPlaying
 * (0x8008A350) and the exe routine prototypes. Where both headers name the
 * same address, game_flow_globals.h is the authority for this component. */

/* g_OrderingTableTop (0x8006EE74) points at a 4-word table; slot n = +n*4. */

#define PAD_L2     0x0001
#define PAD_CIRCLE 0x0020
#define PAD_CROSS  0x0040
#define PAD_START  0x0800
#define PAD_UP     0x1000
#define PAD_DOWN   0x4000

/* ---- Overlay data (annotations.json labels) ------------------------------ */
extern RouteBranch Route_BranchTable[3];             /* 8009EC80 */
extern s8   Route_SecretCharacterByRoute[4];         /* 8009EC70 {16,13,15,17}, read as u8 here */
extern u8   TimingGauge_ColorTimeMarker[4];          /* 8009ED10 */
extern u8   TimingGauge_ColorInputMarker[4];         /* 8009ED14 */
extern u8   TimingGauge_ColorWindow[4];              /* 8009ED18 */
extern u8   TimingGauge_ColorWindowFlash[4];         /* 8009ED1C */
extern u8   TimingGauge_ColorBase[4];                /* 8009ED20 */

/* ------------------------------------------------------------------------ */
/* 80096A94  GameFlow_FinishMatch  Likely */
/* Checked: raw/linked 80096A94; instructions 80096A94..80096E00 (branch table loop 80096BF0..80096CD8, lose path 80096D58..80096DEC) */
void GameFlow_FinishMatch(void)
{
    u32 i;
    int found;
    RouteBranch *b;

    Frame_EndCleanup();                 /* blank display */
    g_FlowStep = 0;                 /* 0x8005E7BC */
    g_FlowSubStep    = 0;                 /* 0x8005E7C0 */
    g_FlowPhase    = 0;                 /* 0x8005E7B8 */

    if (g_ChallengerFlag != 0) {        /* 0x8005FB71: player 2 joined */
        Match_StopAudio();
        g_GlobalState     = 33;         /* overlay transition */
        g_NextOverlayMode = 2;
        g_NextState       = 16;
        g_GameType        = 2;          /* VS */
        return;
    }

    if (g_MatchWinner == (u32)(g_ActiveSide + 1)) {   /* 0x8005FB89: active side won */
        g_TotalScore += g_Score[g_ActiveSide];   /* 0x8005FBA4 += 0x8005FBE8[side] */
        if (g_LampMatchPlayers < 0)                    /* 0x8005FBC5 */
            g_RouteBranchFlagA = 1;                   /* 0x8005FBD8 */
        if (g_FeverMode == 0)                          /* 0x8005FBB0: no Fever Time */
            g_RouteBranchFlagB = 1;                   /* 0x8005FBBE */
        Match_StopAudio();

        if (g_RouteNode == 7 || g_RouteNode == 12 || g_RouteNode == 16) {
            /* Final boss beaten: ending. */
            Campaign_RecordClearUnlocks();
            g_GlobalState = 32;                       /* queued transition */
            RAM(s32, 0x80060A40) = 33;
            RAM(u8,  0x80060A48) = 3;                 /* overlay 3 (stage/ending) */
            g_FlowPhase = 0;
            RAM(s32, 0x80060A44) = 26;                /* ending init */
            return;
        }

        found = 0;
        g_CpuLevel += 10;                               /* 0x8005FB51 */
        g_StagesCleared += 1;                           /* 0x8005FB61 */
        for (i = 0, b = Route_BranchTable; i < 3; i++, b++) {   /* 0x8009EC80 */
            if (g_RouteNode == b->node) {
                if (g_RouteBranchFlagA == 0 && g_RouteBranchFlagB != 0) {
                    g_RouteNode = b->next_a;
                    g_RouteBranchTaken[b->record_index] = b->record_a;  /* 0x8005FB4E */
                } else {
                    g_RouteNode = b->next_b;
                    g_RouteBranchTaken[b->record_index] = b->record_b;
                }
                g_RouteBranchFlagA = 0;
                g_RouteBranchFlagB = 0;
                found = 1;
                break;
            }
        }
        if (!found)
            g_RouteNode += 1;

        if (g_RouteNode == 9
            && g_SaveRouteCleared[g_RouteIndex] != 0                                   /* 0x8004F681 + route */
            /* save byte 0x8004F65D + id = g_SaveUnlockFlags[id - 10]: secret not yet unlocked */
            && RAM(u8, 0x8004F650 + 0x0D + (u8)Route_SecretCharacterByRoute[g_RouteIndex]) == 0) {
            g_RouteNodeState[9] = 2;      /* 0x8005FB81: secret encounter (unlock byte still 0) */
        } else {
            g_RouteNodeState[g_RouteNode] = 1;   /* 0x8005FB78 */
        }
        return;
    }

    /* Lost (or no winner). */
    if (g_RetryRequested == 0) {      /* 0x8005FC92 */
        Match_StopAudio();
        g_GlobalState     = 33;
        g_NextOverlayMode = 4;
        g_TotalScore += g_Score[g_ActiveSide];
        if (g_SaveScoreThreshold < g_TotalScore)  /* 0x8004F6CC, unsigned compare */
            g_NextState = 30;
        else
            g_NextState = 6;                      /* title */
    } else {
        /* Continue / retry chosen: phase is already 0, so the setup phase replays the match. */
        Sfx_StopAll();
        Match_ReplayReset();
    }
}

/* ------------------------------------------------------------------------ */
/* 80096E04  GameFlow_Update  Confirmed */
/* Checked: raw/linked 80096E04; instructions 80096E04..800972B8 (skip check 80096EAC..80096F4C, banner 80096F60..80097180, end 80097228..80097290) */
void GameFlow_Update(void)
{
    u32 *mode;
    TILE *tile;
    int level, width;
    char *text;

    Xa_Update(g_XaWaitStart);           /* 0x8005F7C4 */
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();

    if (g_FlowPhase == 0) { Match_Prepare(); return; }     /* load / set up the match */
    if (g_FlowPhase == 2) { GameFlow_FinishMatch(); return; }
    if (g_FlowPhase != 1) return;

    Match_Update();                      /* play: runs Match_UpdateFrame */

    if (g_StageSkipEnabled != 0 && g_ChallengerFlag == 0) {          /* 0x801CC4D4 */
        if (g_PauseActive == 0 && g_FlowStep < 4                  /* 0x8005FC07 */
            && (PAD_HELD(g_ActiveSide) & PAD_L2)
            && (PAD_PRESSED(g_ActiveSide) & PAD_START)) {
            g_FlowPhase        = 2;
            g_MatchWinner      = g_ActiveSide + 1;
            g_RouteBranchFlagA = 1;
            return;
        }
    }

    if (g_ChallengerFlag == 0) {
        if (g_FlowStep > 3)
            goto end_checks;
        if (g_PauseActive == 0 && g_StageObject->kind != 0x0B
            && (PAD_PRESSED((s8)(g_ActiveSide ^ 1)) & PAD_START)) {
            g_ChallengerFlag = 1;        /* starts the banner counter */
            Xa_RequestFade(0x43);
        }
    } else {
        /* Challenger banner: g_ChallengerFlag counts frames 1..0x5F. */
        level = (g_ChallengerFlag * 0xFF) / 0x5A;
        if (level > 0xFF) level = 0xFF;

        mode = g_PrimNext;               /* DR_TPAGE (2 words) + TILE (4 words) */
        tile = (TILE *)(g_PrimNext + 2);
        g_PrimNext += 6;
        SetDrawTPage(mode, 1, 1, 0x40);   /* tpage 0x40: subtractive blend */
        SetTile(tile);
        SetSemiTrans(tile, 1);
        tile->w = 0x200;
        tile->r0 = tile->g0 = tile->b0 = level;
        tile->h = 0xF0;
        tile->x0 = 0; tile->y0 = 0;
        OT_LINK(OT_TOP_SLOT(1), tile);
        OT_LINK(OT_TOP_SLOT(1), mode);

        level = (g_SinTable[((g_ChallengerFlag * 0x800) / 0x5A) & 0xFFF] * 0xC0) >> 12;  /* rounds toward 0 */
        if (level > 0x80) level = 0x80;
        text  = ((char **)g_ChallengerTextSets[g_TextSetIndex])[1];   /* 0x80052B40[0x8005E6A6]; set 0: "SECOND SHAKER" */
        width = Font_TextWidth(text, 1);
        Font_DrawText(level & 0xFF, level & 0xFF, level & 0xFF,
                      (s16)((0x200 - width) >> 1), 100, 0x10, 2, 1, text);

        g_ChallengerFlag += (u8)g_FrameStep;
        if ((s8)g_ChallengerFlag > 0x5F)
            g_FlowPhase = 2;             /* -> GameFlow_FinishMatch -> VS select */
    }

    if (g_FlowStep < 4 && g_ChallengerFlag == 0)
        Pause_CheckOpen();

end_checks:
    /* START skips the result display once it is up. */
    if (((g_FlowStep == 6 && g_FlowSubStep > 1) || g_FlowStep == 7)
        && (PAD_PRESSED(g_ActiveSide) & PAD_START))
        g_FlowPhase = 2;
}

/* ------------------------------------------------------------------------ */
/* 800972BC  GameFlow_Init  Confirmed */
/* Checked: raw/linked 800972BC; instructions 800972BC..80097380 (save scan 8009732C..8009735C) */
void GameFlow_Init(void)
{
    u32 i;

    g_GameType = 1;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_ChallengerFlag = 0;
    g_RetryRequested = 0;

    /* Retail: stage skip (L2 held + Start during a 1P match, GameFlow_Update) only when all 18 save
     * flags at 0x8004F66F (cleared[0..17]) are set.
     * CE 2026-11-18 (NEW, in place at 8009732C..8009735F, tools/options_menus/debug_page.py): Options
     * DEBUG > STAGE SKIP ON (RAM-only byte 800527FE, addressed as 0x80052840 - 0x42 so the relink leaves
     * it alone) skips the test. The loop now stores each flag byte instead of 0 on the first zero, so
     * g_StageSkipEnabled is the same truth value as retail (nonzero = enabled). */
    g_StageSkipEnabled = 1;
    if (RAM(u8, 0x80052840 - 0x42) == 0) {
        for (i = 18; i != 0; i--) {
            g_StageSkipEnabled = g_SaveDanceViewFlags[18 - i];
            if (g_StageSkipEnabled == 0)
                break;
        }
    }

    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_FlowSubStep = 0;
    g_GlobalState = 15;                  /* -> GameFlow_Update */
}

/* ------------------------------------------------------------------------ */
/* 80097384  Pad_ReadPressedCheckConnected  Likely */
/* Checked: raw/linked 80097384; instructions 80097384..80097478. The executable has the same routine at
 * 80035554 (its own pause 80034FC8: CANCEL / QUIT / CONTROLLER REMOVED).
 * NEW CE 2026-11-20 (tools/versus_cpu_pad_check.py, both copies rewritten in place; user report "2 player mode with
 * a cpu ... pauses and says controller removed"): while P2 is the locked VERSUS CPU (VERSUS_CPU[0] == 2, 8001F7DE,
 * decomp/character_select/readable/character_select/versus_cpu.c) the VS branch reads controller 1 alone:
 *     if (g_GameType == 2 && VERSUS_CPU[0] == 2) { *pressed = PAD_PRESSED(0); return usable(g_PadStatus[0]); }
 * The retail logic below is unchanged otherwise (tools/test_versus_cpu_pad_check.py runs both on unicorn). */
int Pad_ReadPressedCheckConnected(u32 *pressed)
{
    u16 s0, s1;

    if (g_GameType == 2) {               /* VS: both pads */
        *pressed = PAD_PRESSED(0) | PAD_PRESSED(1);
        s0 = g_PadStatus[0];             /* 0x800606FC */
        s1 = g_PadStatus[1];
        if ((s0 & 0xFF) != 0) return 0;
        if ((s1 & 0xFF) != 0) return 0;
        if ((s0 >> 12) != 4 && (s0 >> 12) != 7) return 0;
        if ((s1 >> 12) != 4 && (s1 >> 12) != 7) return 0;
        return 1;
    }
    *pressed = PAD_PRESSED(g_ActiveSide);
    s0 = g_PadStatus[g_ActiveSide];
    if ((s0 & 0xFF) != 0) return 0;
    if ((s0 >> 12) != 4 && (s0 >> 12) != 7) return 0;   /* 4 standard pad, 7 analog */
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 8009747C  Pause_CheckOpen  Likely */
/* Checked: raw/linked 8009747C; instructions 8009747C..80097528 */
void Pause_CheckOpen(void)
{
    u32 pressed;
    int ok;

    if (g_PauseActive != 0)
        return;
    ok = Pad_ReadPressedCheckConnected(&pressed);
    if ((pressed & PAD_START) || ok != 1) {      /* START, or controller missing */
        Xa_RequestFade(0x3C);
        Sfx_StopAll();                           /* stop all voices */
        Sfx_Play(0x10B, -1, -1, -1);
        g_BeatTick      = 0;                     /* 0x8005FB40 */
        g_BeatAheadTick = 0;                     /* 0x8005FBF6 */
        g_JudgeTick     = 0;                     /* 0x8005FBC8 */
        g_BarTick       = 0;                     /* 0x8005FBC9 */
        g_FlowSubStep   = 0;
        g_PauseActive = 1;
        g_PauseChoice = 0;
    }
}

/* ------------------------------------------------------------------------ */
/* 8009752C  Pause_UpdateMenu  Likely */
/* Checked: raw/linked 8009752C; instructions 8009752C..800976A8 */
void Pause_UpdateMenu(void)
{
    u32 pressed;
    s8 before;

    g_FlowSubStep += g_FrameStep;
    Pad_ReadPressedCheckConnected(&pressed);     /* return value ignored */
    before = g_PauseChoice;
    if ((pressed & (PAD_UP | PAD_DOWN)) != (PAD_UP | PAD_DOWN)) {
        if (pressed & PAD_UP)
            g_PauseChoice = 0;
        else if (pressed & PAD_DOWN)
            g_PauseChoice = 1;
    }
    if (before != g_PauseChoice) {
        Sfx_Play(0x18, -1, -1, -1);
        g_FlowSubStep = 0;
    }
    RetryMenu_Draw(g_PauseChoice);                 /* draws the menu */

    if (pressed & (PAD_START | PAD_CROSS)) {     /* 0x840 */
        Frame_EndCleanup();
        if (g_PauseChoice == 0) {                /* retry */
            Sfx_StopAll();
            Sfx_Play(0x17, -1, -1, -1);
            g_RetryRequested = 1;
            Match_ReplayReset();
        } else {                                 /* quit to title */
            Sound_CloseBanksFrom(2);
            Sfx_Play(0x17, -1, -1, -1);
            g_UnknownE6B4 = 1;
            Sound_SetMixLevel(0, 0);
            g_GlobalState     = 33;
            g_NextOverlayMode = 4;
            g_NextState       = 6;
        }
        g_FlowPhase    = 0;
        g_FlowStep = 0;
        g_FlowSubStep    = 0;
    }
}

/* ------------------------------------------------------------------------ */
/* 800976AC  Dancer_StartVibration  Likely */
/* Checked: raw/linked 800976AC; instructions 800976AC..800976D0 */
void Dancer_StartVibration(u8 *dancer)
{
    Pad_SetVibration(1, dancer[5], 8);       /* 8-frame vibration on the dancer's pad port */
}

/* ------------------------------------------------------------------------ */
/* 800976E4  LoopSfx_StartPair  Likely */
/* Checked: raw/linked 800976E4; instructions 800976E4..80097774 */
void LoopSfx_StartPair(void)
{
    g_LoopSfxFadeEnd      = 0;           /* 0x8005FC83 */
    g_LoopSfxFadeStart    = 0;           /* 0x8005FBF0 */
    g_LoopSfxFadeTarget   = 0;           /* 0x8005FC0B */
    g_LoopSfxFadeMode     = -1;          /* 0x8005FB62: idle */
    g_LoopSfxVolume       = 0;           /* 0x8005FC10 */
    g_LoopSfxFadeElapsed  = 0;           /* 0x8005FBBA */
    g_LoopSfxFadeDuration = 0;           /* 0x8005FBB2 */
    Sfx_PlayInSlot(0x0F, 0x0C, 0, 0, -1);                  /* sound 0x0C in slot 15 */
    Sfx_PlayInSlot(0x10, 0x0D, 0, g_LoopSfxVolume, -1);    /* sound 0x0D in slot 16 */
}

/* ------------------------------------------------------------------------ */
/* 80097778  LoopSfx_FadeSwell  Likely */
/* Checked: raw/linked 80097778; instructions 80097778..800977B0 */
void LoopSfx_FadeSwell(s16 duration, u8 peak, u8 end)
{
    g_LoopSfxFadeMode     = 0;
    g_LoopSfxFadeTarget   = peak;
    g_LoopSfxFadeEnd      = end;
    g_LoopSfxFadeElapsed  = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart    = g_LoopSfxVolume;
}

/* ------------------------------------------------------------------------ */
/* 800977B4  LoopSfx_FadeUp  Likely */
/* Checked: raw/linked 800977B4; instructions 800977B4..800977F0 */
void LoopSfx_FadeUp(s16 duration, u8 target)
{
    g_LoopSfxFadeMode     = 1;
    g_LoopSfxFadeTarget   = target;
    g_LoopSfxFadeEnd      = 0;
    g_LoopSfxFadeElapsed  = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart    = g_LoopSfxVolume;
}

/* ------------------------------------------------------------------------ */
/* 800977F4  LoopSfx_FadeDown  Likely */
/* Checked: raw/linked 800977F4; instructions 800977F4..80097830 */
void LoopSfx_FadeDown(s16 duration, u8 target)
{
    g_LoopSfxFadeMode     = 2;
    g_LoopSfxFadeTarget   = target;
    g_LoopSfxFadeEnd      = 0;
    g_LoopSfxFadeElapsed  = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart    = g_LoopSfxVolume;
}

/* ------------------------------------------------------------------------ */
/* 80097834  LoopSfx_UpdateFade  Likely */
/* Checked: raw/linked 80097834; instructions 80097834..80097AA8 (all three modes).
 * The volume bytes (0x8005FC10/0B/F0/83) are read with lbu and compared with
 * sltu: unsigned, hence the (u8) casts on the s8-typed globals. */
void LoopSfx_UpdateFade(void)
{
    int t, dur, half, frac, v;
    u32 base;                                   /* zero-extended byte */

    if (g_LoopSfxFadeMode == -1)
        return;
    t   = ++g_LoopSfxFadeElapsed;
    dur = g_LoopSfxFadeDuration;
    if (t > dur) {
        g_LoopSfxFadeMode = -1;
        return;
    }

    if (g_LoopSfxFadeMode == 0) {                /* swell: start -> peak -> end */
        half = dur / 2;                          /* signed, rounds toward 0 */
        if (t >= half) {
            /* falling half: always applied */
            frac = 0x1000 - ((t - half) << 12) / half;
            v = frac * ((u8)g_LoopSfxFadeTarget - (u8)g_LoopSfxFadeEnd);
            if (v < 0) v += 0xFFF;
            v = (v >> 12) + (u8)g_LoopSfxFadeEnd;
            Sfx_SetSlotVolume(0x0F, (s16)v, 0);
            Sfx_SetSlotVolume(0x10, 0, (s16)v);
            g_LoopSfxVolume = v;
            return;
        }
        if ((u8)g_LoopSfxVolume >= (u8)g_LoopSfxFadeTarget)
            return;                              /* rising half already at peak: no stop */
        base = (u8)g_LoopSfxFadeStart;
        v = ((t << 12) / half) * ((u8)g_LoopSfxFadeTarget - base);
    } else if (g_LoopSfxFadeMode == 1) {         /* rise to target */
        if ((u8)g_LoopSfxVolume >= (u8)g_LoopSfxFadeTarget) {
            g_LoopSfxFadeMode = -1;
            return;
        }
        base = (u8)g_LoopSfxFadeStart;
        v = ((t << 12) / dur) * ((u8)g_LoopSfxFadeTarget - base);
    } else if (g_LoopSfxFadeMode == 2) {         /* fall from start toward FadeEnd (0), stop at target */
        if ((u8)g_LoopSfxVolume <= (u8)g_LoopSfxFadeTarget) {
            g_LoopSfxFadeMode = -1;
            return;
        }
        base = (u8)g_LoopSfxFadeEnd;
        v = (0x1000 - (t << 12) / dur) * ((u8)g_LoopSfxFadeStart - base);
    } else {
        return;
    }
    if (v < 0) v += 0xFFF;
    v = (v >> 12) + base;
    Sfx_SetSlotVolume(0x0F, (s16)v, 0);               /* slot 15: left only */
    Sfx_SetSlotVolume(0x10, 0, (s16)v);               /* slot 16: right only */
    g_LoopSfxVolume = v;
}

/* ------------------------------------------------------------------------ */
/* 80097AAC  Sfx_PlayQueuedOnBeat  Likely */
/* Checked: raw/linked 80097AAC; instructions 80097AAC..80097B10 (not disassembled line by line; raw is unambiguous) */
void Sfx_PlayQueuedOnBeat(void)
{
    if (g_QueuedBeatSound != -1 && (g_BeatIndex & 3) == 2) {    /* 0x8005F7C2, 0x8005F7C0 */
        Sfx_PlayInSlot(0x0E, g_QueuedBeatSound, -1, -1, -1);
        g_QueuedBeatSound = -1;
    }
}

/* ------------------------------------------------------------------------ */
/* 80097B14  Hiro_PlayVoice  Likely */
/* Checked: raw/linked 80097B14; instructions 80097B14..80097C3C */
void Hiro_PlayVoice(u32 side)
{
    int id;

    if (g_Actors[side]->character != 8)        /* 0x80060E30 + side*8, byte +4; 8 = Hiro */
        return;
    if (g_StageObject->kind == 6
        && (RAM(u8, 0x801E53C7) == 0 || g_HypeVoiceDone != 0))   /* 0x801E53C7 Unknown; 0x8005FB72 */
        id = rand() % 2 + 0x180E;
    else if (g_TurnOwner == (side ^ 1) + 1)      /* 0x8005FBDE */
        id = rand() % 2 + 0x180C;
    else
        id = rand() % 6 + 0x1806;
    Sfx_Play(id & 0xFFFF, -1, -1, -1);                /* 0x18xx = character 8's voice bank */
}

/* ------------------------------------------------------------------------ */
/* 80097C40  TimingGauge_BuildTimes  Likely */
/* Checked: raw/linked 80097C40; instructions 80097C40..80097C94 */
void TimingGauge_BuildTimes(void)
{
    u8 c = (u8)g_BarJudgeOffset;                   /* low byte of 0x8005F7CA */

    g_GaugeTime[0] = 0;                              /* 0x801CC4F0 */
    g_GaugeTime[1] = c - g_JudgeWindowGood;         /* 0x8005FBF1 */
    g_GaugeTime[2] = c - g_JudgeWindowPerfect;         /* 0x8005FB4B */
    g_GaugeTime[3] = c;
    g_GaugeTime[4] = c + g_JudgeWindowPerfect;
    g_GaugeTime[5] = c + g_JudgeWindowGood;
    g_GaugeTime[6] = (u8)g_BarFrames;            /* low byte of 0x8005FC04 */
}

/* ------------------------------------------------------------------------ */
/* 80097C98  TimingGauge_ScaleToPixels  Likely */
/* Checked: raw/linked 80097C98; instructions 80097C98..80097D04 */
void TimingGauge_ScaleToPixels(int centre_x)          /* caller 80099B20 passes 0xB6 */
{
    u8 *time = (u8 *)g_GaugeTime, *gx = (u8 *)g_GaugeX;   /* read as unsigned bytes (lbu) */
    u32 i;
    u32 c = time[3];

    for (i = 0; i < 7; i++)
        gx[i] = (centre_x * time[i] + (c >> 1)) / (int)c;   /* signed div; trap if c == 0 */
}

/* ------------------------------------------------------------------------ */
/* 80097D08  TimingGauge_TimeToX  Likely */
/* Checked: raw/linked 80097D08; instructions 80097D08..80097D9C (segments 1..6) */
u32 TimingGauge_TimeToX(int t)
{
    u8 *time = (u8 *)g_GaugeTime, *gx = (u8 *)g_GaugeX;   /* unsigned bytes (lbu) */
    int i, span;

    for (i = 1; i < 7; i++) {
        if (t < time[i]) {
            span = time[i] - time[i - 1];                    /* trap if 0 */
            return gx[i - 1]
                 + ((t - time[i - 1]) * (gx[i] - gx[i - 1]) + (span >> 1)) / span;
        }
    }
    return gx[6];
}

/* ------------------------------------------------------------------------ */
/* 80097DA0  Hud_DrawCommandFrame  Likely */
/* Checked: raw/linked 80097DA0; instructions 80097DA0..80097FFC */
void Hud_DrawCommandFrame(s16 x, s16 y)
{
    int i, row_mid = 0, row_end = 0;
    u32 *mode;
    SPRT *s;
    u8 u, v;
    u16 clut, tpage = g_HudSprites[0].tpage;          /* 0x80055FE2 */

    if (g_CommandsStarted != 0 && g_FramesSinceAheadBeat < 5) {     /* 0x8005FC06, 0x8005FC7E */
        if ((g_BeatAheadIndex & 3) == 0) row_end = -1;    /* 0x8005FBDA */
        else                          row_mid = -1;
    }
    for (i = 0; i < 7; i++) {
        clut = g_HudSprites[3].clut + (row_mid + 3) * 0x40;   /* 0x80056070 + palette row */
        if (i == 6) {
            x += 1;
            clut = g_HudSprites[3].clut + (row_end + 5) * 0x40;
        }
        u = g_HudSprites[0].u + 0x96;  v = g_HudSprites[0].v + 0x4D;   /* pieces 0 and 6 */
        if (i >= 1 && i <= 4) { u = g_HudSprites[0].u + 0x88; v = g_HudSprites[0].v + 0x70; }
        else if (i == 5)      { u = g_HudSprites[0].u + 0xA8; v = g_HudSprites[0].v + 0x70; }

        mode = g_PrimNext;
        s = (SPRT *)(g_PrimNext + 2);
        g_PrimNext += 7;
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = s->g0 = s->b0 = 0x7F;
        s->x0 = x;  s->y0 = y;
        s->u0 = u;  s->v0 = v;  s->clut = clut;
        s->w = 0x1C;  s->h = 0x11;
        SetDrawTPage(mode, 1, 1, tpage);
        OT_LINK(OT_TOP_SLOT(3), s);
        OT_LINK(OT_TOP_SLOT(3), mode);
        x += 0x1C;
    }
}

/* ------------------------------------------------------------------------ */
/* 80098000  TimingGauge_Draw  Likely */
/* Checked: raw/linked 80098000; instructions 80098000..800981D0 (input marker arg a0 = SideAnim.input_time at 800980D8) */
void TimingGauge_Draw(s16 x, s16 y, int side, int flash)
{
    s16 r[4];                                         /* {x, y, w, h} */
    int px;
    SideAnim *ss = &g_SideAnim[side];             /* 0x8005E2E8 + side*0x24 */

    if (g_GameType == 3 && g_BeatIndex > 0 && g_SectionTurn != 0) {
        px = TimingGauge_TimeToX(g_FramesSinceBar);      /* 0x8005FB54 */
        if (px < 0xC5) {
            r[0] = x + px; r[1] = y; r[2] = 2; r[3] = 3;   /* h = g_GameType (3) in the original */
            Tile_AddRect(r, TimingGauge_ColorTimeMarker, OT_TOP_SLOT(3));   /* 0x8009ED10 */
        }
    }
    if (g_CommandsStarted != 0) {
        if (ss->input_time < 0) {
            px = ss->input_gauge_x;
        } else {
            px = TimingGauge_TimeToX(ss->input_time);
            ss->input_gauge_x = px;
        }
        if ((u32)px < 0xC5) {
            r[0] = x + px; r[1] = y; r[2] = 2; r[3] = 3;
            Tile_AddRect(r, TimingGauge_ColorInputMarker, OT_TOP_SLOT(3));  /* 0x8009ED14 */
        }
    }
    r[0] = (u8)g_GaugeX[1] + x;
    r[1] = y;
    r[2] = (u8)g_GaugeX[5] - (u8)g_GaugeX[1] + 1;
    r[3] = 3;
    Tile_AddRect(r, flash < 1 ? TimingGauge_ColorWindow : TimingGauge_ColorWindowFlash,
                 OT_TOP_SLOT(3));                     /* 0x8009ED18 / 0x8009ED1C */
}

/* ------------------------------------------------------------------------ */
/* 800981D4  Hud_DrawCommandRow  Likely */
/* Checked: raw/linked 800981D4; instructions 800981D4..8009860C (icon switch 8009825C..800983A4) */
void Hud_DrawCommandRow(int x, int y, s16 *buttons, int side)
{
    int count = 0, i, px;
    u8 u, v, shade;
    u16 clut;
    int row;
    u32 *mode;
    SPRT *s;
    SideAnim *ss = &g_SideAnim[side];

    while (buttons[count] != 0)                       /* 0-terminated pad-bit list */
        count++;

    px = x + 0xAD;                                    /* element 0 is drawn rightmost */
    for (i = 0; i < count; i++) {
        clut = g_HudSprites[3].clut;                  /* 0x80056070 */
        row  = 0;
        switch ((u16)buttons[i]) {                    /* u/v of sheet g_HudSprites[0] (0x80055FDA/DB) */
        case 0x0010: u = 0xB6; v = 0x4D; clut = g_HudSprites[4].clut; row = 0x0E; break;   /* triangle, absolute UV */
        case 0x0080: u = 0xCC; v = 0x4D; clut = g_HudSprites[4].clut; row = 0x0E; break;   /* square, absolute UV */
        case 0x0020: u = g_HudSprites[0].u + 0xD8; v = g_HudSprites[0].v + 0x40; break;    /* circle */
        case 0x0040: u = g_HudSprites[0].u + 0x80; v = g_HudSprites[0].v + 0x4D; break;    /* cross */
        case 0x1000: u = g_HudSprites[0].u + 0xAC; v = g_HudSprites[0].v + 0x40; clut = g_HudSprites[9].clut; break;          /* up */
        case 0x2000: u = g_HudSprites[0].u + 0x80; v = g_HudSprites[0].v + 0x40; clut = g_HudSprites[9].clut; row = 3; break; /* right */
        case 0x4000: u = g_HudSprites[0].u + 0xC2; v = g_HudSprites[0].v + 0x40; clut = g_HudSprites[9].clut; row = 1; break; /* down */
        case 0x8000: u = g_HudSprites[0].u + 0x96; v = g_HudSprites[0].v + 0x40; clut = g_HudSprites[9].clut; row = 2; break; /* left */
        default: /* u/v keep the previous icon's values (uninitialised for the first) */ break;
        }

        shade = 0x80;
        if (ss->steps_entered < 0)
            shade = 0;                                /* black */
        else if (count - i <= ss->steps_entered && i > 0)
            shade = 0x40;                             /* already entered: dimmed */

        mode = g_PrimNext;
        s = (SPRT *)(g_PrimNext + 2);
        g_PrimNext += 7;
        SetSprt(s);
        s->r0 = s->g0 = s->b0 = shade;
        s->x0 = px;  s->u0 = u;  s->v0 = v;
        s->y0 = y + 2;
        s->w = 0x15;
        s->clut = clut + row * 0x40;
        s->h = 0x0D;
        SetDrawTPage(mode, 1, 1, g_HudSprites[0].tpage);
        OT_LINK(OT_TOP_SLOT(3), s);
        OT_LINK(OT_TOP_SLOT(3), mode);

        px -= (i == 0) ? 0x1E : 0x1C;
    }

    Hud_DrawCommandFrame(x, y);

    if (g_GameType == 3) {                            /* practice: timing gauge under the row */
        if (ss->gauge_flash_req != 0 && g_CommandsStarted != 0)
            ss->gauge_flash_timer = 0x3C;
        TimingGauge_Draw(x + 2, y + 0x13, side, ss->gauge_flash_timer);
        {
            s16 r[4] = { (s16)x, (s16)(y + 0x13), 0xBC, 3 };
            Tile_AddRect(r, TimingGauge_ColorBase, OT_TOP_SLOT(3));   /* 0x8009ED20 */
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 80098610  Hud_AddResetDrawMode  Likely */
/* Checked: raw/linked 80098610; instructions 80098610..800986A4 */
void Hud_AddResetDrawMode(void)
{
    u32 *mode = g_PrimNext;

    g_PrimNext += 2;
    SetDrawTPage(mode, 1, 1, GetTPage(0, 0, 0, 0));
    OT_LINK(OT_TOP_SLOT(3), mode);
}

/* ------------------------------------------------------------------------ */
/* 800986A8  Score_UpdateTier  Likely */
/* Checked: raw/linked 800986A8; instructions 800986A8..8009873C */
void Score_UpdateTier(int side)
{
    u32 tier;
    int threshold;

    for (tier = 0; tier < 4; tier++) {
        threshold = g_ScoreTierThresholds[tier] * g_ChartScoringBeats;    /* 0x80052794, 0x8005F7D8 */
        if (threshold < 0) threshold += 0xFF;
        if ((u32)g_Score[side] < (u32)(threshold >> 8))      /* unsigned compare */
            break;
    }
    g_MatchSide[side].level = tier;              /* 0x8005FC18 + side*0x32 + 0x1C, 0..4 */
}

/* ------------------------------------------------------------------------ */
/* 80098740  Match_StartMusic  Likely  (Match_UpdateFrame sub-state 0) */
/* Checked: raw/linked 80098740; instructions 80098740..80098830 */
void Match_StartMusic(void)
{
    u8 track = g_SceneStage;                      /* 0x8008A308 */

    g_FlowSubStep += g_FrameStep;
    if (g_FlowSubStep >= 0x78 && g_MatchMusicStarted == 0) {   /* 2-second fallback */
        g_MatchMusicStarted = 1;
        g_UnknownE6CC = 2;
    }
    g_XaClock = 0;                                  /* 0x8008A354 */
    if (g_XaTrackPlaying == -1) {                     /* 0x8008A350 */
        Xa_ApplyTrackVolume(track);
        Xa_Play(track, 0);
        g_XaStartSnapshot = g_XaStartPos;           /* 0x8005F7D4 = *0x8008A358 */
    } else if (g_XaStartSnapshot < g_XaCurPos) {  /* unsigned */
        g_XaWaitStart = 0;
        g_MatchMusicStarted = 1;
        g_FlowStep = 1;
        g_UnknownE6CC = 2;
    }
}

/* ------------------------------------------------------------------------ */
/* 80098834  Match_WaitIntroTime  Likely  (sub-state 1) */
/* Checked: raw/linked 80098834; instructions 80098834..80098860 */
void Match_WaitIntroTime(void)
{
    if (g_XaClock >= g_ChartFirstBeatFrame)               /* 0x8008A354 >= (s16)0x8005FB5A */
        g_FlowStep = 2;
}

/* ------------------------------------------------------------------------ */
/* 80098864  Match_WaitBeatIndex  Likely  (sub-state 2) */
/* Checked: raw/linked 80098864; instructions 80098864..80098890 */
void Match_WaitBeatIndex(void)
{
    if (g_BeatAheadIndex >= g_ChartIntroBeats)            /* (s16)0x8005FBDA >= (s16)0x8005FBCC */
        g_FlowStep = 3;
}

/* ------------------------------------------------------------------------ */
/* 80098894  Match_WaitBeatPassed  Likely  (sub-state 3) */
/* Checked: raw/linked 80098894; instructions 80098894..800988C8 */
void Match_WaitBeatPassed(void)
{
    if (g_BeatIndex > g_ChartTotalBeats) {             /* (s16)0x8005F7C0 > (s16)0x8005FCA2 */
        g_FlowSubStep = 0;
        g_FlowStep = 4;                           /* -> MatchEnd_DecideWinner */
    }
}
