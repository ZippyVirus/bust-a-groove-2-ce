/* pad_read.c -- the resident pad routines (Main Executable): Pad_Read 80022940, Pad_RecordSample 800229FC,
 * Pad_ReadPressedCheckConnected 80035554. Compilable C, PROVEN 2026-11-27 by tools/prove_exe.py (units in
 * tools/proof_units/exe_x1.py) against the USA executable (-DBAG2CE=0), the CE prelink executable (-DBAG2CE=1) and
 * the CE disc's executable (-DBAG2CE=1 -DBAG2CE_LINKED=1). Pad_Read first decompiled 2026-11-19 for the CE "Circle is
 * back in the menus" edit (tools/menu_circle_back.py). Names are CE names; the CE changes are marked. */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;

typedef struct PadRecord {          /* g_Pad (8005FD60), one 8-byte record a side (Confirmed) */
    u16 held;                       /* +0 buttons down, active high (PAD_TRIANGLE 0x10, CIRCLE 0x20, CROSS 0x40 ...) */
    u16 pressed;                    /* +2 down this frame, up the last */
    u16 released;                   /* +4 up this frame, down the last */
    u16 previous;                   /* +6 held, kept for next frame's edges */
} PadRecord;

typedef struct PadBuffer {          /* the controller receive buffers (8005FD70, 0x22 bytes a side; PadInitDirect) */
    u8 status;                      /* +0 0xFF: no controller */
    u8 type;                        /* +1 high nibble 4 = digital pad, 7 = analog (others are ignored) */
    u8 buttons_hi, buttons_lo;      /* +2, +3 active low */
    u8 rest[0x1E];
} PadBuffer;

extern PadBuffer g_PadBuffers[2];   /* 8005FD70 */
extern u16 g_PadStatus[2];          /* 800606FC: status | type << 8 */
extern PadRecord g_Pad[2];          /* 8005FD60 */
extern PadRecord g_PadMatch[2];     /* 80060700: the match's copy (Pad_Read from the VSync sampler 8001ED0C) */
extern volatile int g_PadRingIndex; /* 800606F8: 0..147 */
extern u16 g_PadRing[2][148][4];    /* 8005FDB8: per side held / pressed / released per sample (Likely: replay) */
extern s16 g_GameType;              /* 8005E6A4: 2 = VERSUS */
extern s8 g_ActiveSide;             /* 8005FBB8 */
#if BAG2CE
extern u32 g_GlobalState;           /* 8005E7B4 */
#define CE_VERSUS_CPU0 (*(volatile u8 *)0x8001F7DE)   /* NEW CE: VERSUS_CPU[0], a byte of patched code (2 = P2 is
                                                         the locked CPU; character_select versus_cpu.c) */
#endif
#if BAG2CE_LINKED
/* NEW CE (controller_remapping.install; decomp/controller_remapping): the remapping sampler at its disc address (a
 * literal: Studio 8004EDCC is a character table the relink moves, so an extern would be translated) */
#define ControllerRemap_Sample ((void (*)(void))0x8004EDCC)
#endif

/* 80022940 Pad_Read(records), Confirmed. Called by Game_Main for g_Pad (8001E96C, 8001EB58) and by the VSync sampler
 * 8001ED0C for the match's copy at 80060700. */
void Pad_Read(PadRecord *pad)
{
    int side;
#if BAG2CE
    /* NEW CE 2026-11-19 (tools/menu_circle_back.py): in the title menu, every select and Options (g_GlobalState 7, 13,
     * 21; the shift uses the low 5 bits, so 39, 45, 53 too) Circle is Triangle */
    u32 circle = (0x04041000u >> (g_GlobalState & 31)) & 0x20;
#endif
    for (side = 0; side < 2; side++, pad++) {
        PadBuffer *b = &g_PadBuffers[side];
        u16 held;
        g_PadStatus[side] = b->status + (b->type << 8);
        if (b->status == 0xFF || ((b->type >> 4) != 4 && (b->type >> 4) != 7)) {
            b->buttons_hi = 0xFF;         /* nothing (usable) connected: no buttons */
            b->buttons_lo = 0xFF;
        }
        held = ~(b->buttons_hi << 8 | b->buttons_lo);
#if BAG2CE
        held = (held & ~circle) | ((held & circle) >> 1);
#endif
        pad->pressed = held & (held ^ pad->previous);
        pad->released = pad->previous & (held ^ pad->previous);
        pad->held = held;
        pad->previous = held;
    }
}

/* 800229FC Pad_RecordSample, Likely (called once a VSync from 8001ED20 after Pad_Read of the match copy): appends
 * both sides' held / pressed / released to a 148-sample ring. NEW CE (final link, controller_remapping.install, 28
 * words): the routine's head becomes a register-preserving call of the remapping sampler, and it returns; the retail
 * body after it is dead. */
void Pad_RecordSample(void)
{
#if BAG2CE_LINKED
    ControllerRemap_Sample();
#else
    if (++g_PadRingIndex >= 148)
        g_PadRingIndex = 0;
    g_PadRing[0][g_PadRingIndex][1] = g_PadMatch[0].pressed;
    g_PadRing[0][g_PadRingIndex][0] = g_PadMatch[0].held;
    g_PadRing[0][g_PadRingIndex][2] = g_PadMatch[0].released;
    g_PadRing[1][g_PadRingIndex][1] = g_PadMatch[1].pressed;
    g_PadRing[1][g_PadRingIndex][0] = g_PadMatch[1].held;
    g_PadRing[1][g_PadRingIndex][2] = g_PadMatch[1].released;
#endif
}

static int Pad_Usable(u16 s)       /* a standard (4) or analog (7) pad answered */
{
    return (s & 0xFF) == 0 && ((s >> 12) == 4 || (s >> 12) == 7);
}

/* 80035554 Pad_ReadPressedCheckConnected(pressed), Likely: the pause screen's input (80034FC8: CANCEL / QUIT /
 * CONTROLLER REMOVED). Returns 1 when the pads it reads are connected. Game Flow has the same routine at 80097384
 * (decomp/game_flow/readable/game_flow/flow_pause_sound_gauge.c). */
int Pad_ReadPressedCheckConnected(u32 *pressed)
{
#if BAG2CE
    /* NEW CE 2026-11-20 (tools/versus_cpu_pad_check.py, rewritten in place): one loop over the pads it reads; in VERSUS
     * with P2 the locked CPU (VERSUS_CPU[0] == 2) only controller 1 */
    int side = g_ActiveSide, n = 1, ok = 1;
    u32 acc = 0;
    PadRecord *p;
    u16 *st;
    if (g_GameType == 2) {
        side = 0;
        n = 1 + (CE_VERSUS_CPU0 != 2);
    }
    p = &g_Pad[side];
    st = &g_PadStatus[side];
    do {
        acc |= p->pressed;
        if (!Pad_Usable(*st))
            ok = 0;
        p++;
        st++;
    } while (--n);
    *pressed = acc;
    return ok;
#else
    u16 s0, s1;
    if (g_GameType == 2) {                /* VS: both pads */
        *pressed = g_Pad[0].pressed | g_Pad[1].pressed;
        s0 = g_PadStatus[0];
        if (s0 & 0xFF)
            return 0;
        s1 = g_PadStatus[1];
        if (s1 & 0xFF)
            return 0;
        if ((s0 >> 12) != 4 && (s0 >> 12) != 7)
            return 0;
        return (s1 >> 12) == 4 || (s1 >> 12) == 7;
    }
    *pressed = g_Pad[g_ActiveSide].pressed;
    return Pad_Usable(g_PadStatus[g_ActiveSide]);
#endif
}
