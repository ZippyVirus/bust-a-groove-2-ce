/*
 * pad_judge_core.c -- the bar input judgement around the pad history ring (Main Executable): PadJudge_OpenWindow
 * 80011700, PadJudge_ReadBar 80011C3C, PadJudge_FinishBar 80011F00, PadJudge_ResetSides 80012084.
 *
 * DECOMPILED IN FULL, COMPILED AND PROVEN 2026-11-27 (decompilation batch 10, group M2, tools/proof_units/exe_m2.py:
 * the USA executable with BAG2CE 0, the candidate's prelink with BAG2CE 1, the disc with BAG2CE_LINKED 1). Vanilla
 * routines that the CE Game Flow calls (Command_SelectNext, Match_UpdateFrame, Match_ResetState, the CE timing
 * display wraps the overlay's calls to ReadBar, not ReadBar itself: docs/TIMING_DISPLAY.md). CE did not change their
 * bytes. The final link relocates the BSS globals (+0x14A0) and moves the two command tables (CommandTableShort
 * 8004EDCC -> 8005E970, CommandTableLong 8004F00C -> 8005ECD0, 18 -> 27 character rows of the same 32-byte stride,
 * the short table's end abutting the long one: only the table addresses change, so no BAG2CE_LINKED diff; the
 * proof's final states use character ids 18..26).
 * Takes over pad_input.c's 2026-11-06 readings of these four routines (PadJudge_CountCommandSteps 80011758,
 * PadJudge_MatchBackward 800118F4 and PadJudge_RecognizeCommand 80011A04 stay there, not proven; stubs here).
 * Studio (pre-relink) addresses.
 *
 * Command modes (g_PlayerCommandMode 8005FBBC + side) index two mask tables: FINAL_MASK 8004EDAC (the buttons that
 * end a command) and ENTRY_MASK 8004EDB4 (every button that counts as entry); pad_input.c has the table of modes.
 * History ring: 8005FDB8 + side * 0x4A0, 148 samples of 8 bytes (+2: the buttons newly pressed in that sample),
 * write index g_PadHistoryIndex. Clock: g_XaClock (60 ticks a second).
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla (no CE diff in this file) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

/* Per-side judgement record, 36 bytes (pad_input.c SideAnim names in brackets). */
typedef struct PadJudgeSide {
    s32 window_open;    /* +0x00 clock the bar's input window opened [field_0x00] */
    s32 last_read;      /* +0x04 clock of the last ReadBar [field_0x04] */
    s16 input_time;     /* +0x08 final press, frames from the bar start; -1 none */
    s16 gauge_x;        /* +0x0A timing-gauge marker; -1 hidden [input_gauge_x] */
    s16 timing_offset;  /* +0x0C final press, frames from the bar's judged beat */
    u8  just;           /* +0x0E 1: within the perfect window [gauge_flash_req] */
    u8  flash_timer;    /* +0x0F [gauge_flash_timer] */
    u8  steps_entered;  /* +0x10 */
    u8  pad11;
    u16 pressed_final;  /* +0x12 the final press's final-mask buttons [first_mask] */
    s16 entered_cmd;    /* +0x14 recognised command id, 0 wrong, -1 none */
    u8  rest[0x24 - 0x16];
} PadJudgeSide;

extern PadJudgeSide g_PadJudge[2];          /* 8005E2E8 */
extern s32 g_XaClock;                       /* 8008A354 */
extern s32 g_FrameStep;                     /* 8006EE8C: samples taken since the last frame */
extern s32 g_PadHistoryIndex;               /* 800606F8: the newest sample */
extern u8  g_PadHistory[2][0x4A0];          /* 8005FDB8 */
extern u8  *g_PadSideActor[2][2];           /* 80060E30: [side][0] the side's actor (+4 character, +5 table side) */
extern u8  g_PlayerCommandMode[2];          /* 8005FBBC */
extern u16 g_CommandFinalMask[4];           /* 8004EDAC */
extern u16 g_CommandEntryMask[4];           /* 8004EDB4 */
extern const u16 *g_CommandTableShort[];    /* 8004EDCC: [character * 8 + mode * 2 + side] -> commands 1..42 */
extern const u16 *g_CommandTableLong[];     /* 8004F00C: the same rows, commands 50..80 */
extern s16 g_BarStartFrame;                 /* 8005FC0E */
extern s16 g_BarJudgeOffset;                /* 8005F7CA */
extern s8  g_JudgeWindowPerfect;            /* 8005FB4B */

int PadJudge_CountCommandSteps(u8 *history, int index, const u16 *command, int frames, /* 80011758 */
                               int tolerance, int side, int final_opens, int first_clock);
int PadJudge_RecognizeCommand(u8 *history, int index, int frames, int command, int side);   /* 80011A04 */

/* 80011700 PadJudge_OpenWindow(delay), Confirmed: both sides (0 then 1): a side with no press last bar hides its
 * gauge marker; no press, no command, no steps, window opens `delay` ticks from now. */
void PadJudge_OpenWindow(int delay)
{
    int side;

    for (side = 0; side < 2; side++) {
        PadJudgeSide *j = &g_PadJudge[side];

        if (j->input_time == -1)
            j->gauge_x = -1;
        j->input_time = -1;
        j->entered_cmd = -1;
        j->steps_entered = 0;
        j->last_read = 0;
        j->window_open = g_XaClock + delay;
    }
}

/* The side's command list: commands 1..42 in the short table, 50..80 in the long one, else none (0). */
static const u16 *command_buttons(int side, int command)
{
    u8 *actor;
    u32 row;

    if ((u32)(command - 1) < 42) {
        actor = g_PadSideActor[side][0];
        row = actor[5] * 4 + g_PlayerCommandMode[side] * 8 + actor[4] * 32;
        return (*(const u16 *const **)((u8 *)g_CommandTableShort + row))[command];
    }
    if ((u32)(command - 50) < 31) {
        actor = g_PadSideActor[side][0];
        row = actor[5] * 4 + g_PlayerCommandMode[side] * 8 + actor[4] * 32;
        return (*(const u16 *const **)((u8 *)g_CommandTableLong + row))[command - 50];
    }
    return 0;
}

/* 80011C3C PadJudge_ReadBar(side, command, final_opens), Confirmed: replays the g_FrameStep samples taken since the
 * last frame in time order. A sample at or after the window's opening with an entry-mask button recounts the steps
 * entered (PadJudge_CountCommandSteps over the window so far, tolerance 2); a final-mask button there also sets
 * input_time. The raw buttons are tested (the masks select). The input_time write does not depend on the steps
 * entered: in Mix (final mask 0x00FA) a face-button entry sets it before the command is complete (display audit
 * 2026-11-04); CE feedback gating belongs in CE_TimingRead, not here. Actor +5 picks the table side, +4 the
 * character, independently of the controller side used for the history and the mode. */
void PadJudge_ReadBar(int side, int command, int final_opens)
{
    PadJudgeSide *j = &g_PadJudge[side];
    s32 clock = g_XaClock - g_FrameStep + 1;
    int index = g_PadHistoryIndex - g_FrameStep + 1;
    u8 *history = g_PadHistory[side];
    u16 *pressed;
    int i;

    j->just = 0;
    j->last_read = g_XaClock;
    while (index < 0)
        index += 148;
    pressed = (u16 *)(history + index * 8 + 2);
    for (i = 0; i < g_FrameStep; i++) {
        s32 open = j->window_open;

        if (clock >= open && (*pressed & g_CommandEntryMask[g_PlayerCommandMode[side]]) != 0) {
            j->steps_entered = PadJudge_CountCommandSteps(history, index, command_buttons(side, command),
                                                          clock - open + 1, 2, side, final_opens, open);
            if ((*pressed & g_CommandFinalMask[g_PlayerCommandMode[side]]) != 0)
                j->input_time = clock - g_BarStartFrame;
        }
        clock++;
        index++;
        pressed += 4;
        if (index >= 148) {
            index = 0;
            pressed = (u16 *)(history + 2);
        }
    }
}

/* 80011F00 PadJudge_FinishBar(side, command), Confirmed: scans the ring backward from the newest sample over the
 * window (from the earlier of its opening and the bar start) for the newest final-mask press and judges only it:
 * its buttons, input_time, the recognised command (PadJudge_RecognizeCommand over the samples left), the offset
 * from the judged beat (bar start + g_BarJudgeOffset, u16 sums) and just = |offset| <= the perfect window. No press:
 * nothing (input_time / entered_cmd stay -1 from OpenWindow). The bar start is lh for the window and lhu in the
 * differences. */
void PadJudge_FinishBar(int side, int command)
{
    PadJudgeSide *j = &g_PadJudge[side];
    s32 clock = g_XaClock;
    int count = clock - g_BarStartFrame + 1, i;
    int index;
    u8 *history = g_PadHistory[side];

    j->just = 0;
    if (j->window_open < g_BarStartFrame)
        count = clock - j->window_open + 1;
    index = g_PadHistoryIndex;
    for (i = 0; i < count; i++) {
        u16 pressed = *(u16 *)(history + index * 8 + 2) & g_CommandFinalMask[g_PlayerCommandMode[side]];

        if (pressed != 0) {
            s16 offset;

            j->pressed_final = pressed;
            j->input_time = clock - (u16)g_BarStartFrame;
            j->entered_cmd = PadJudge_RecognizeCommand(history, index, count - i, command, side);
            offset = clock - ((u16)g_BarStartFrame + (u16)g_BarJudgeOffset);
            j->timing_offset = offset;
            if ((offset < 0 ? -offset : offset) <= g_JudgeWindowPerfect)
                j->just = 1;
            return;
        }
        clock--;
        if (--index < 0)
            while (index < 0)
                index += 148;
    }
}

/* 80012084 PadJudge_ResetSides, Confirmed: both sides' flash timer and just flag 0, input_time -1; then a window
 * that opens now (PadJudge_OpenWindow(0)). */
void PadJudge_ResetSides(void)
{
    int side;

    for (side = 0; side < 2; side++) {
        g_PadJudge[side].flash_timer = 0;
        g_PadJudge[side].input_time = -1;
        g_PadJudge[side].just = 0;
    }
    PadJudge_OpenWindow(0);
}
