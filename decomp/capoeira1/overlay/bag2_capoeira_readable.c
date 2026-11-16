/*
 * bag2_capoeira_readable.c -- DECOMPILED BAG2 Capoeira overlay routines (USA retail, archive row 90 = P2 at
 * 801D3B64; row 89 = P1 at 801CC510 is the same code relinked by -0x7654; rows 161/162 byte-identical).
 *
 * Readable representation for the Capoeira (1G) port (2026-11-13), checked by hand against the current bytes
 * (notes/capoeira1_port/overlay/bag2_capo_p2.lst). NOT built into the disc; the port replaces every routine here
 * with decomp/capoeira1/overlay/*.c. Labels: Confirmed = read in the bytes; Likely = strong evidence.
 * Ghidra names proposed (Studio not edited): see notes/capoeira1_port/OVERLAY.md s8.
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern u8 *g_DancerObjects[2][2];        /* 80060E30 */
extern u8 g_capo_hand_a, g_capo_hand_b;  /* +0x3EA7 / +0x3EA8 (P2 801D7A0B / 801D7A0C), read by Main 80028E64.. */
extern u8 g_capo_cycle_on;               /* +0x3E79 (801D79DD): palette cycle on */

#define NODE(c, n) (*(u8 **)((c) + 0x28) + (n) * 0xB0)

/* 801D63A0 Capoeira_NodeMap (CharOverlay_Init[side][10]) -- Confirmed. Identical to BAG1 801DAE68 except the
 * BAG2-only feet bytes. */
void Capoeira_NodeMap(u8 *c)
{
    static const u8 root3[14] = {0, 1, 2, 3, 4, 6, 8, 16, 13, 11, 14, 15, 17, 18};
    int i;
    for (i = 0; i < 19; i++) c[0x7CC + i] = (u8)i;
    for (i = 0; i < 14; i++) c[0x7EA + i] = root3[i];
    c[0x80A] = 12; c[0x80B] = 8; c[0x80C] = 7; c[0x80D] = 5;
}

void Capoeira_GameFlowEvent385(u8 *c);   /* Main/Game Flow 800976AC, 800976D4, 800976DC (not traced) */
void Capoeira_GameFlowEvent386(u8 *c);
void Capoeira_GameFlowEvent387(u8 *c);
void Capoeira_PaletteEvent(u8 *c, s16 code);  /* 801D613C: codes 2000/2001 */
extern short g_GameType;                 /* 8005E6A4 */

/* 801D64B0 Capoeira_Event (CharOverlay_Event[side][10]) -- Confirmed. Codes 0..6 = BAG1 801DAF60. */
void Capoeira_Event(u8 *c, int code)
{
    switch (code) {
    case 0: Capoeira_Event(c, 1); Capoeira_Event(c, 4); break;
    case 1: case 2: case 3: {
        int n = code == 1 ? 15 : code == 2 ? 19 : 21;
        *(u8 **)(NODE(c, 14) + 0x98) = NODE(c, n);
        c[0x7F5] = (u8)n; g_capo_hand_a = (u8)n; break;
    }
    case 4: case 5: case 6: {
        int n = code == 4 ? 18 : code == 5 ? 20 : 22;
        *(u8 **)(NODE(c, 17) + 0x98) = NODE(c, n);
        c[0x7F7] = (u8)n; g_capo_hand_b = (u8)n; break;
    }
    case 0x385: if (!c[7] && (unsigned)(g_GameType - 1) < 2) Capoeira_GameFlowEvent385(c); break;
    case 0x386: if (!c[7] && (unsigned)(g_GameType - 1) < 2) Capoeira_GameFlowEvent386(c); break;
    case 0x387: if (!c[7] && (unsigned)(g_GameType - 1) < 2) Capoeira_GameFlowEvent387(c); break;
    case 2000: case 2001: Capoeira_PaletteEvent(c, (s16)code); break;
    }
}

void Capoeira_UfoAttack(u8 *c, int frames, int value);   /* 801D3CB8: the spaceship abduction (BAG2 only) */
void Capoeira_UfoFrame(u8 *c);                           /* 801D3E48 */
void Capoeira_PaletteCycle(u8 *c);                       /* 801D626C: LoadImage of a cycling 15-colour CLUT */
void Capoeira_UfoReset(void);                            /* 801D3C68 */

/* 801D66B8 / 801D66E0 / 801D6700: CharOverlay_HandlerC / HandlerA / HandlerB -- Confirmed (wrappers; HandlerC
 * swaps the value and frames arguments). */
void Capoeira_HandlerC(u8 *c, int value, int frames) { Capoeira_UfoAttack(c, frames, value); }
void Capoeira_HandlerA(u8 *c) { Capoeira_PaletteCycle(c); }
void Capoeira_HandlerB(u8 *c) { Capoeira_UfoFrame(c); }

/* 801D6720 Capoeira_Setup (CharOverlay_Setup[side][10], also called for the companion by Main 80030F98) --
 * Confirmed. The four node copies are BAG1 801DB070's. */
void Capoeira_Setup(u8 *c)
{
    static const int from[4] = {15, 18, 15, 18}, to[4] = {19, 20, 21, 22};
    int k, i;
    c[0] = c[1] = c[2] = 1;
    for (k = 0; k < 4; k++)
        for (i = 0; i < 11; i++)
            ((s32 *)NODE(c, to[k]))[i] = ((s32 *)NODE(c, from[k]))[i];
    Capoeira_Event(c, 0);
    Capoeira_UfoReset();
    g_capo_cycle_on = 0;                  /* 801D6130 */
}
