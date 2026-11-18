/* lamp_meter.c -- the centre lamp meter's two per-frame handlers as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18): LampMeter_Update (Game Flow 0x8008FA3C..0x800905B7) and
 * LampMeter_UpdateMatchFinale (0x800905B8..0x80090EA7), from
 * decomp/game_flow/readable/game_flow/hud_lamp_meter_and_popups.c and the current Studio bytes (no
 * CE edits in either range). Both are reached only through LampMeter_Handlers (8009EB18), so their
 * entries stay as j-veneers. Their switch tables 8008F6C4 and 8008F6FC are no longer read.
 * Checked by tools/test_match_judge_decomp.py (LampMeterDifferential). Rebuilt for space.
 */
#include "match_bss.h"

extern LampMeter g_LampMeter;                /* @0x8009EE80 Game Flow BSS (not moved by the relink) */
extern const HudSprite g_HudSprites[3];      /* @0x80055FCC */
extern const s16 g_SinTable[];               /* @0x8004F800 */
extern s32 g_FrameStep;                      /* @0x8006EE8C */
extern u32 *g_OrderingTableTop;              /* @0x8006EE74 */
extern const u8 LampFlyoffDir[8];            /* @0x8009E920 */
extern const u8 LampFinaleDelay[2][3][3];    /* @0x8009E928 */
extern u32 *g_PrimNextPtr;                   /* @0x80052E10 */
extern void SetPolyFT4(void *p);
extern int rand(void);

#define LAMP_X(c) ((s16)((c) * 16 + 0xEF))
#define LAMP_Y(r) ((s16)(0xDB - (r) * 7))

/* The 15x6 lamp sprite: UV from HUD sheet 0 (u-16, v-8), CLUT row column+1 of sheet 1, rotated by angle
 * and scaled about (x, y). ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18): PolyFT4_DrawRotScaledCentered
 * (Game Flow 80090EA8..80091127), whose only caller this is, folded in with the lamp's constant
 * arguments (white, w 15, h 6, the top ordering-table slot 0). Corner offsets are the top byte of a
 * 32-bit product, read as a signed char, as in the original. */
static void lamp(int x, int y, int c, int scale, int angle)
{
    u32 *p = g_PrimNextPtr, *ot = g_OrderingTableTop;
    u8 *b = (u8 *)p;
    int cs = g_SinTable[(angle & 0xFFF) + 0x400], sn = g_SinTable[angle & 0xFFF];
    int u = g_HudSprites[0].u - 16, v = g_HudSprites[0].v - 8;
    s8 ya = (u32)((sn * 7 + cs * 3) * scale) >> 24, yb = (u32)((sn * -7 + cs * 3) * scale) >> 24;
    s8 xa = (u32)((cs * 7 - sn * 3) * scale) >> 24, xb = (u32)((cs * -7 - sn * 3) * scale) >> 24;
    g_PrimNextPtr = p + 10;
    SetPolyFT4(p);
    b[4] = b[5] = b[6] = 0x80;
    b[12] = b[28] = u;  b[20] = b[36] = u + 15;
    b[13] = b[21] = v;  b[29] = b[37] = v + 6;
    ((u16 *)p)[7] = g_HudSprites[1].clut + (c + 1) * 0x40;
    ((u16 *)p)[11] = g_HudSprites[0].tpage;
    ((s16 *)p)[4] = x - xa;  ((s16 *)p)[5] = y - ya;
    ((s16 *)p)[8] = x - xb;  ((s16 *)p)[9] = y - yb;
    ((s16 *)p)[12] = x + xb; ((s16 *)p)[13] = y + yb;
    ((s16 *)p)[16] = x + xa; ((s16 *)p)[17] = y + ya;
    *p = (*p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

/* A new lamp for column ev-6; P2's event does not restart a fly-off P1 started on the same column
 * and blinks first when both fed the same column. */
static void add_lamp(int ev, int other, int second)
{
    MeterColumn *col = &g_LampMeter.col[ev - 6];
    col->count = col->count % 3 + 1;
    if (col->shown == 3) {
        if (!second || other != ev) {
            col->flyoff_active = 1;
            col->flyoff[2].state = 1; col->flyoff[1].state = 1; col->flyoff[0].state = 1;
        }
        col->pending++;
    } else {
        col->shown++;
        col->lit[col->shown - 1].state = (second && other == ev) ? 1 : 3;
    }
}

void LampMeter_Update(void)
{
    MATCH_BSS;
    u8 lit[3];
    int c, i;
    MeterColumn *col;
    MeterLamp *L;
    (void)B;

    if (g_LampMeter.event[0] > 5) add_lamp(g_LampMeter.event[0], g_LampMeter.event[1], 0);
    if (g_LampMeter.event[1] > 5) add_lamp(g_LampMeter.event[1], g_LampMeter.event[0], 1);
    if (g_LampMeter.event[0] != 0 || g_LampMeter.event[1] != 0) {
        if (g_LampMeter.col[0].count == g_LampMeter.col[1].count &&
            g_LampMeter.col[0].count == g_LampMeter.col[2].count) {
            g_LampMeter.matched = 1;
            g_LampMeter.match_by[0] = g_LampMeter.event[0] / 6;
            g_LampMeter.match_by[1] = g_LampMeter.event[1] / 6;
        }
        g_LampMeter.event[0] = 0;
        g_LampMeter.event[1] = 0;
    }

    for (c = 0; c < 3; c++) {
        u8 finished = 0;
        int dirSel;
        col = &g_LampMeter.col[c];
        dirSel = rand() & 1;                         /* every frame, every column */

        for (i = 0; i < col->flyoff_active * 3; i++) {
            s16 x = LAMP_X(c), y = LAMP_Y(i), k;
            L = &col->flyoff[i];
            switch (L->state) {
            case 1:
                L->duration = 8;
                L->field_0x00 = 0;
                L->dir = LampFlyoffDir[i + dirSel * 3];
                L->angle = 0;
                L->state++;                          /* timer is not reset */
                if (col->pending != 0) {             /* relight `pending` lamps from the bottom */
                    MeterLamp *lit = col->lit;       /* QUIRK kept: pending can exceed 3 (both sides
                                                        overflow one column), so this writes past
                                                        lit[2] into the next bytes, as retail does */
                    col->shown = 0;
                    lit[2].state = 0; lit[1].state = 0; lit[0].state = 0;
                    do {
                        lit[col->shown].state = (u8)(3 - col->shown * 2);
                        col->pending--;
                        col->shown++;
                    } while (col->pending != 0);
                }
                /* fall through */
            case 2:                                  /* rise 16 px over 8 frames, spinning */
                k = (s16)((i + 1) * L->dir * 8);
                L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5)) & 0xFFF;
                lamp((s16)(x + (k * L->timer) / L->duration), (s16)(y - (L->timer << 4) / L->duration),
                     c, 0x1000, L->angle);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) { L->timer = 0; L->duration = 0x18; L->state++; }
                break;
            case 3:                                  /* fall 0x53 px over 24 frames */
                k = (s16)((i + 1) * L->dir * 8);
                L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5) * (s16)g_FrameStep) & 0xFFF;
                lamp((s16)((s16)(x + k) + (k * L->timer) / L->duration),
                     (s16)(y + (L->timer * 0x53) / L->duration), c, 0x1000, L->angle);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) { L->timer = 0; L->duration = 0; L->state++; }
                break;
            case 4:
                if (++finished > 2) col->flyoff_active = 0;
                break;
            }
        }

        lit[c] = 0;
        for (i = 0; i < col->shown; i++) {           /* shown can exceed 3 (see the relight) */
            s16 x = LAMP_X(c), y = LAMP_Y(i);
            L = (MeterLamp *)((u8 *)col + 0x24 + i * sizeof(MeterLamp));
            switch (L->state) {
            case 1:                                  /* hold 6 frames before popping */
                L->timer = 0; L->duration = 6; L->state++;
                /* fall through */
            case 2:
                lamp(x, y, c, 0x1000, 0);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) L->state++;
                break;
            case 3:                                  /* pop-in: scale 0 -> 2.0 -> 1.0 */
                L->timer = 0; L->duration = 0x10; L->scale = 0; L->angle = 0; L->state++;
                /* fall through */
            case 4:
                L->scale = 0x2000 - g_SinTable[(((L->timer << 10) / L->duration) & 0xFFF) + 0x400] * 2;
                lamp(x, y, c, L->scale, 0);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) { L->scale = 0x2000; L->timer = 0; L->duration = 0x10; L->state++; }
                break;
            case 5:
                L->scale = 0x2000 - g_SinTable[((L->timer << 10) / L->duration) & 0xFFF];
                lamp(x, y, c, L->scale, 0);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) {
                    L->scale = 0x1000;
                    L->state++;
                    if (i == 2 && col->pending != 0) {   /* an overflow arrived while popping lamp 3 */
                        col->flyoff_active = 1;
                        col->shown = 0;
                        col->flyoff[2].state = 1; col->flyoff[1].state = 1; col->flyoff[0].state = 1;
                    }
                }
                break;
            case 6:                                  /* steady */
                lamp(x, y, c, 0x1000, 0);
                lit[c]++;
                break;
            }
        }
    }

    if (g_LampMeter.matched == 1 &&
        g_LampMeter.col[0].count + g_LampMeter.col[1].count + g_LampMeter.col[2].count == lit[0] + lit[1] + lit[2])
        g_LampMeter.finale = 1;
}

void LampMeter_UpdateMatchFinale(void)
{
    MATCH_BSS;
    int c, k, row, r;
    MeterLamp *L;

    switch (g_LampMeter.finale_state) {
    case 1:
        row = (g_LampMeter.col[0].count - 1) & 0xFF;
        g_LampMeter.col[0].lit[row].timer = 0;
        g_LampMeter.col[0].lit[row].duration = 0x20;
        g_LampMeter.pulse_count = 0;
        g_LampMatchPlayers = g_LampMeter.match_by[0] + g_LampMeter.match_by[1] * 2;
        g_LampMatchLatched = g_LampMatchPlayers;
        g_LampMeter.finale_state++;
        /* fall through */
    case 2: {                                        /* pulse the top row of all three columns */
        s16 pulse;
        row = (g_LampMeter.col[0].count - 1) & 0xFF;
        L = &g_LampMeter.col[0].lit[row];            /* column 0's lamp is the shared timer */
        pulse = (s16)(g_SinTable[((L->timer << 11) / L->duration) & 0xFFF] + 0x1000);
        for (c = 0; c < 3; c++) {
            lamp(LAMP_X(c), LAMP_Y(row), c, pulse, 0);
            for (k = 0; k < row; k++)
                lamp(LAMP_X(c), LAMP_Y(k), c, 0x1000, 0);
            L->timer += g_FrameStep;
            if (L->timer >= L->duration) {
                L->timer = 0;
                L->duration = 0x20;
                if (++g_LampMeter.pulse_count >= g_LampMeter.pulse_limit) {
                    g_LampMeter.pulse_count = 0;
                    g_LampMeter.pulse_limit = 1;
                    if (g_LampMatchPlayers == -1)
                        g_LampMeter.finale_state++;
                }
            }
        }
        break;
    }
    case 3:                                          /* launch every lit lamp, staggered */
        r = rand();
        for (c = 0; c < 3; c++) {
            const u8 *delay = LampFinaleDelay[r & 1][c];
            g_LampMeter.col[c].flyoff_active = 1;
            for (k = g_LampMeter.col[0].count - 1; k >= 0; k--) {
                L = &g_LampMeter.col[c].lit[k];
                L->timer = 0;
                L->duration = *delay++;
                L->dir = (rand() & 1) ? 0xFF : 1;
                L->scale = 0x1000;
                L->state = 1;
            }
        }
        g_LampMeter.finale_state++;
        /* fall through */
    case 4:
        for (c = 0; c < 3; c++) {
            u8 done = 0;
            for (k = 0; k < g_LampMeter.col[0].count; k++) {
                s16 x = LAMP_X(c), y = LAMP_Y(k), kk;
                L = &g_LampMeter.col[c].lit[k];
                switch (L->state) {
                case 1:                              /* wait duration*8 frames */
                    lamp(x, y, c, 0x1000, 0);
                    L->timer += g_FrameStep;
                    if (L->timer >= L->duration * 8) { L->timer = 0; L->duration = 0x18; L->state++; }
                    break;
                case 2:                              /* rise 32 px, spinning */
                    L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5)) & 0xFFF;
                    lamp((s16)(x + ((s16)((k + 1) * L->dir * 16) * L->timer) / L->duration),
                         (s16)(y - (L->timer << 5) / L->duration), c, 0x1000, L->angle);
                    L->timer += g_FrameStep;
                    if (L->timer >= L->duration) { L->timer = 0; L->duration = 0x24; L->state++; }
                    break;
                case 3:                              /* fall 0x53 px */
                    kk = (s16)((k + 1) * L->dir * 16);
                    L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5)) & 0xFFF;
                    lamp((s16)((s16)(x + kk) + (kk * L->timer) / L->duration),
                         (s16)(y + (L->timer * 0x53) / L->duration), c, 0x1000, L->angle);
                    L->timer += g_FrameStep;
                    if (L->timer >= L->duration) { L->timer = 0; L->duration = 0; L->state++; }
                    break;
                case 4:
                    if (++done >= g_LampMeter.col[0].count) g_LampMeter.col[c].flyoff_active = 0;
                    break;
                }
            }
        }
        if (!g_LampMeter.col[2].flyoff_active && !g_LampMeter.col[0].flyoff_active &&
            !g_LampMeter.col[1].flyoff_active)
            g_LampMeter.finale_state = 0;
        break;
    }
}

/* LampMeter_Init (Game Flow 0x8008F864..0x8008FA3B), ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18); one
 * caller, Hud_ResetMatchState (80093A9C). Random starting counts 1..3, never all three equal (only
 * columns 1 and 2 are compared); Practice gets a meter that never runs. */
extern void *memset(void *d, int c, int n);   /* exe 8004B5CC */

void LampMeter_Init(void)
{
    MATCH_BSS;
    int c, i;
    MeterColumn *col;

    memset(&g_LampMeter, 0, 0xEE);
    g_LampMatchPlayers = 0;
    g_LampMatchLatched = 0;
    if (g_GameType == 3) {
        g_LampMeter.matched = 1;
        g_LampMeter.finale = 1;
        g_LampMeter.finale_state = 0;
        return;
    }
    for (c = 0; c < 3; c++)
        g_LampMeter.col[c].shown = g_LampMeter.col[c].count = (u8)(rand() % 3 + 1);
    g_LampMeter.finale_state = 1;
    g_LampMeter.event[1] = 0; g_LampMeter.event[0] = 0;
    g_LampMeter.match_by[1] = 0; g_LampMeter.match_by[0] = 0;
    g_LampMeter.matched = 0;
    g_LampMeter.finale = 0;
    g_LampMeter.pulse_count = 0;
    g_LampMeter.pulse_limit = 5;
    if (g_LampMeter.col[1].count == g_LampMeter.col[2].count) {
        col = &g_LampMeter.col[rand() % 2 + 1];
        col->count = col->count % 3 + 1;
        col->shown = col->count;
    }
    for (c = 0; c < 3; c++) {                    /* the starting lamps are already lit */
        col = &g_LampMeter.col[c];
        col->pending = 0;
        col->flyoff_active = 0;
        for (i = 0; i < col->shown; i++)
            col->lit[i].state = 6;
    }
}
