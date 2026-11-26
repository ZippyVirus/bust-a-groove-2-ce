#include "common.h"
#include "game_flow.h"

extern u8 g_HudSpriteBytes[] __asm__("g_HudSprites") __attribute__((aligned(4)));  /* 80055FCC as bytes: +0xE/+0xF u/v base, +0x16 tpage, +0xA4/+0xD4 cluts */
extern LampMeter g_LampMeter __attribute__((aligned(4)));   /* 8009EE80: the centre lamp meter (0xEE bytes) */
/* Lamps and glyphs picked by a run-time index are addressed as pointer + index (col->lit + j), not lit[j]: retail
 * checks none of shown / pending / flyoff_active / the glyph count against the 3- or 8-entry arrays, and with a
 * subscript GCC 12 may assume the index stays in bounds and shorten those loops (the batch A path-forcing run
 * found exactly that for shown/pending > 3). */
extern u8 g_LampMatchPlayers;
extern u8 g_LampMatchLatched;
void *memset(void *p, s32 c, u32 n);
s32 rand(void);

/* 8008F864 (472 B) Retail: reset the lamp meter (0xEE bytes). Practice: only matched/finale = 1, finale_state 0.
 * Otherwise each of the three columns gets 1..3 lamps (rand() % 3 + 1, count and shown); when columns 1 and 2
 * match, column 1 or 2 (rand) moves to its count % 3 + 1. Every shown lamp starts steady (state 6). */
void LampMeter_Init(void)
{
    LampMeter *m = &g_LampMeter;
    s32 i, j;
    memset(m, 0, sizeof(LampMeter));
    g_LampMatchPlayers = 0;
    g_LampMatchLatched = 0;
    if (g_GameType == 3) {
        m->matched = 1;
        m->finale = 1;
        m->finale_state = 0;
        return;
    }
    for (i = 0; i < 3; i++) {
        u8 n = rand() % 3 + 1;
        m->col[i].shown = n;
        m->col[i].count = n;
    }
    {
        u8 a = m->col[1].count, b = m->col[2].count;
        m->finale_state = 1;
        m->event[1] = 0;
        m->event[0] = 0;
        m->match_by[1] = 0;
        m->match_by[0] = 0;
        m->matched = 0;
        m->finale = 0;
        m->pulse_count = 0;
        m->pulse_limit = 5;
        if (a == b) {
            MeterColumn *col = &m->col[rand() % 2 + 1];
            u8 n = col->count % 3 + 1;
            col->shown = n;
            col->count = n;
        }
    }
    for (i = 0; i < 3; i++) {
        MeterColumn *col = &m->col[i];
        col->pending = 0;
        col->flyoff_active = 0;
        for (j = 0; j < col->shown; j++)
            (col->lit + j)->state = 6;
    }
}

INCLUDE_RODATA(const s32, "game_flow", D_8008F6C0);

extern u8 LampFinaleDelay[2][3][3]; /* 8009E928: two tables of fly-out delays [column][lamp] */
extern s16 g_SinTable[];             /* 4096 entries, 4096 = 1.0 */
void PolyFT4_DrawRotScaledCentered(s32 r, s32 g, s32 b, s32 x, s32 y, s32 u, s32 v, s32 clut, s32 w, s32 h,
                                   s32 tpage, s32 scale, s32 angle, u32 *ot);

extern u8 LampFlyoffDir[];          /* 8009E920: [2][3] spin directions (1 / 0xFF; 2 pad bytes follow), read as
                                     * [r * 3 + j] with j unchecked (flyoff_active may exceed 1) */

/* 8008FA3C (2940 B) Retail: the per-frame lamp-meter handler. A column chosen by a side's event (event[side] =
 * 6 + column) rotates its count (1..3) and lights one more lamp (shown + 1, the new lamp's state 3); a column
 * already showing three lamps instead queues a relight (pending) and launches its three fly-off lamps
 * (flyoff_active, flyoff[] state 1). The second side's event on the same column as the first lights its lamp
 * in state 1 and launches nothing. After any event: when all three counts match, the match is on (matched) with
 * the sides whose event it was (match_by = event / 6); both events clear. Then per column: the fly-off lamps spin
 * out (states 1-3; the first one also empties the lit lamps, refilling as many as were pending with states
 * 3, 1, -1...) and stop after three finish (state 4); the lit lamps flash in (1-2), pulse (3-4: scale 2 - 2 cos,
 * 5: 2 - sin), the third lamp ending its pulse with a relight pending relaunches the fly-offs, and steady lamps
 * (6) are counted. With the match on, the finale handler is selected (finale) once every column's steady count
 * equals its count. Retail quirks kept: state 1 of a fly-off clears field_0x00 (not its timer), and fly-off
 * state 3 spins by dir * frame step^2 * 32. */
void LampMeter_Update(void)
{
    LampMeter *m = &g_LampMeter;
    u8 u0 = g_HudSpriteBytes[0xE] + 0xF0, v0 = g_HudSpriteBytes[0xF] + 0xF8;
    u8 steady[3];
    MeterColumn *col;
    MeterLamp *lamp;
    s32 l, j, n;
    if (m->event[0] >= 6) {
        col = m->col + (m->event[0] - 6);
        col->count = col->count % 3 + 1;
        n = col->shown;
        if (n == 3) {
            col->flyoff_active = 1;
            col->flyoff[2].state = 1;
            col->flyoff[1].state = 1;
            col->flyoff[0].state = 1;
            col->pending++;
        } else {
            col->shown = n + 1;
            (col->lit + (u8)(n + 1) - 1)->state = 3;     /* the lamp just shown */
        }
    }
    if (m->event[1] >= 6) {
        col = m->col + (m->event[1] - 6);
        col->count = col->count % 3 + 1;
        n = col->shown;
        if (n == 3) {
            col->pending++;
            if (m->event[0] != m->event[1]) {
                col->flyoff_active = 1;
                col->flyoff[2].state = 1;
                col->flyoff[1].state = 1;
                col->flyoff[0].state = 1;
            }
        } else {
            col->shown = n + 1;
            lamp = col->lit + (u8)(n + 1) - 1;
            lamp->state = 3;
            if (m->event[0] == m->event[1])
                lamp->state = 1;
        }
    }
    if ((m->event[0] | m->event[1]) != 0) {
        if (m->col[0].count == m->col[1].count && m->col[0].count == m->col[2].count) {
            u8 a = m->event[0], b = m->event[1];
            m->matched = 1;
            m->match_by[0] = a / 6;
            m->match_by[1] = b / 6;
        }
        m->event[0] = 0;
        m->event[1] = 0;
    }
    for (l = 0; l < 3; l++) {
        u8 finished = 0;
        s32 r;
        col = &m->col[l];
        r = rand() & 1;
        for (j = 0; j < col->flyoff_active * 3; j++) {
            s16 x = l * 16 + 0xEF;
            s16 y = 219 - j * 7;
            u16 clut = *(u16 *)(g_HudSpriteBytes + 0x44) + ((l + 1) << 6);
            s16 m1, t, dur, rot;
            lamp = col->flyoff + j;
            switch (lamp->state) {
            case 1:
                lamp->duration = 8;
                lamp->field_0x00 = 0;
                lamp->angle = 0;
                lamp->dir = LampFlyoffDir[j + r * 3];
                lamp->state++;
                if (col->pending != 0) {
                    col->shown = 0;
                    col->lit[2].state = 0;
                    col->lit[1].state = 0;
                    col->lit[0].state = 0;
                    do {
                        n = col->shown;
                        (col->lit + n)->state = 3 - n * 2;
                        col->pending--;
                        col->shown = n + 1;
                    } while (col->pending != 0);
                }
                /* fall through */
            case 2:
                m1 = (j + 1) * (lamp->dir << 3);
                t = lamp->timer;
                dur = lamp->duration;
                rot = ((u16)lamp->angle + lamp->dir * (g_FrameStep << 5)) & 0xFFF;
                lamp->angle = rot;
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)(x + (m1 * t) / dur), (s16)(y - (t << 4) / dur),
                                              u0, v0, clut, 0xF, 6, *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000,
                                              lamp->angle, g_OrderingTableTop);
                t = (u16)lamp->timer + (u16)g_FrameStep;
                lamp->timer = t;
                if (t >= lamp->duration) {
                    lamp->timer = 0;
                    lamp->duration = 0x18;
                    lamp->state++;
                }
                break;
            case 3:
                m1 = (j + 1) * (lamp->dir << 3);
                t = lamp->timer;
                dur = lamp->duration;
                rot = ((u16)lamp->angle + lamp->dir * (g_FrameStep << 5) * g_FrameStep) & 0xFFF;
                lamp->angle = rot;
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)((s16)(x + m1) + (m1 * t) / dur),
                                              (s16)(y + (t * 83) / dur), u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000, lamp->angle,
                                              g_OrderingTableTop);
                t = (u16)lamp->timer + (u16)g_FrameStep;
                lamp->timer = t;
                if (t >= lamp->duration) {
                    lamp->timer = 0;
                    lamp->duration = 0;
                    lamp->state++;
                }
                break;
            case 4:
                if (++finished >= 3)
                    col->flyoff_active = 0;
                break;
            }
        }
        steady[l] = 0;
        for (j = 0; j < col->shown; j++) {
            s16 x = l * 16 + 0xEF;
            s16 y = 219 - j * 7;
            u16 clut = *(u16 *)(g_HudSpriteBytes + 0x44) + ((l + 1) << 6);
            s16 t;
            lamp = col->lit + j;
            switch (lamp->state) {
            case 1:
                lamp->timer = 0;
                lamp->duration = 6;
                lamp->state++;
                /* fall through */
            case 2:
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000, 0, g_OrderingTableTop);
                t = (u16)lamp->timer + (u16)g_FrameStep;
                lamp->timer = t;
                if (t >= lamp->duration)
                    lamp->state++;
                break;
            case 3:
                lamp->timer = 0;
                lamp->duration = 0x10;
                lamp->scale = 0;
                lamp->angle = 0;
                lamp->state++;
                /* fall through */
            case 4:
                lamp->scale = 0x2000 - g_SinTable[(((lamp->timer << 10) / lamp->duration) & 0xFFF) + 0x400] * 2;
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSpriteBytes + 0x16), lamp->scale, 0,
                                              g_OrderingTableTop);
                t = (u16)lamp->timer + (u16)g_FrameStep;
                lamp->timer = t;
                if (t >= lamp->duration) {
                    lamp->scale = 0x2000;
                    lamp->timer = 0;
                    lamp->duration = 0x10;
                    lamp->state++;
                }
                break;
            case 5:
                lamp->scale = 0x2000 - g_SinTable[((lamp->timer << 10) / lamp->duration) & 0xFFF];
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSpriteBytes + 0x16), lamp->scale, 0,
                                              g_OrderingTableTop);
                t = (u16)lamp->timer + (u16)g_FrameStep;
                lamp->timer = t;
                if (t >= lamp->duration) {
                    lamp->scale = 0x1000;
                    lamp->state++;
                    if (j == 2 && col->pending != 0) {
                        col->flyoff_active = 1;
                        col->shown = 0;
                        col->flyoff[2].state = 1;
                        col->flyoff[1].state = 1;
                        col->flyoff[0].state = 1;
                    }
                }
                break;
            case 6:
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000, 0, g_OrderingTableTop);
                steady[l]++;
                break;
            }
        }
    }
    if (m->matched == 1 && m->col[0].count + m->col[1].count + m->col[2].count == steady[0] + steady[1] + steady[2])
        m->finale = 1;
}

/* 800905B8 (2288 B) Retail: lamp-meter handler of the 1P lamp-match finale (finale_state). 1: the top lamp of
 * column 0 starts a 32-tick pulse, the match players (match_by[0] + 2 * match_by[1]) are latched. 2: all three
 * columns draw their lamps (column i at x 0xEF + 16 i, lamp j at y 219 - 7 j; the top one pulses with 1 + sin)
 * until the pulse has run pulse_limit times (then once per round); with no players (-1) on to 3. 3: every lamp of
 * every column gets a fly-out delay (LampFinaleDelay, a random one of two tables), a random spin direction and
 * state 1. 4: lamps wait their delay x 8, fly up and out (2), drop away (3), then count as done (4); a column with
 * all its lamps done stops (flyoff_active), and when all three have stopped the finale ends (state 0). Retail
 * quirks kept: every column uses column 0's lamp count, and the spin step is (dir as unsigned) * frame step * 32. */
void LampMeter_UpdateMatchFinale(void)
{
    LampMeter *m = &g_LampMeter;
    u8 u0 = g_HudSpriteBytes[0xE] + 0xF0, v0 = g_HudSpriteBytes[0xF] + 0xF8;
    s32 i, j, k;
    MeterLamp *lamp;
    switch (m->finale_state) {
    case 1:
        k = (u8)(m->col[0].count - 1);
        lamp = m->col[0].lit + k;
        lamp->timer = 0;
        lamp->duration = 0x20;
        m->pulse_count = 0;
        g_LampMatchPlayers = g_LampMatchLatched = m->match_by[0] + m->match_by[1] * 2;
        m->finale_state++;
        /* fall through */
    case 2: {
        s32 a;
        s16 y, scale, t;
        k = (u8)(m->col[0].count - 1);
        lamp = m->col[0].lit + k;
        a = (lamp->timer << 11) / lamp->duration;
        y = 219 - k * 7;
        scale = (u16)g_SinTable[a & 0xFFF] + 0x1000;
        for (i = 0; i < 3; i++) {
            s16 x = i * 16 + 0xEF;
            u16 clut = *(u16 *)(g_HudSpriteBytes + 0x44) + ((i + 1) << 6);
            PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6, *(u16 *)(g_HudSpriteBytes + 0x16),
                                          scale, 0, g_OrderingTableTop);
            for (j = 0; j < k; j++)
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, (s16)(219 - j * 7), u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000, 0, g_OrderingTableTop);
            t = (u16)lamp->timer + (u16)g_FrameStep;
            lamp->timer = t;
            if (t >= lamp->duration) {
                lamp->timer = 0;
                lamp->duration = 0x20;
                if ((u8)++m->pulse_count >= m->pulse_limit) {
                    m->pulse_count = 0;
                    m->pulse_limit = 1;
                    if ((s8)g_LampMatchPlayers == -1)
                        m->finale_state++;
                }
            }
        }
        return;
    }
    case 3: {
        s32 r = rand() & 1;
        MeterColumn *col = m->col;
        for (i = 0; i < 3; i++, col++) {
            u8 *delay = LampFinaleDelay[r][i];
            col->flyoff_active = 1;
            j = m->col[0].count - 1;
            for (lamp = col->lit + j; j >= 0; j--, lamp--) {
                lamp->timer = 0;
                lamp->duration = *delay++;
                lamp->dir = 1 - (rand() & 1) * 2;
                lamp->scale = 0x1000;
                lamp->state = 1;
            }
        }
        m->finale_state++;
    }
        /* fall through */
    case 4:
        for (i = 0; i < 3; i++) {
            MeterColumn *col = &m->col[i];
            u8 done = 0;
            for (j = 0; j < m->col[0].count; j++) {
                s16 x = i * 16 + 0xEF;
                s16 y = 219 - j * 7;
                u16 clut = *(u16 *)(g_HudSpriteBytes + 0x44) + ((i + 1) << 6);
                s16 m1, t, dur, rot;
                lamp = col->lit + j;
                switch (lamp->state) {
                case 1:
                    PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                                  *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000, 0, g_OrderingTableTop);
                    t = (u16)lamp->timer + (u16)g_FrameStep;
                    lamp->timer = t;
                    if (t >= lamp->duration * 8) {
                        lamp->timer = 0;
                        lamp->duration = 0x18;
                        lamp->state++;
                    }
                    break;
                case 2:
                    m1 = (j + 1) * (lamp->dir << 4);
                    t = lamp->timer;
                    dur = lamp->duration;
                    rot = ((u16)lamp->angle + lamp->dir * (g_FrameStep << 5)) & 0xFFF;
                    lamp->angle = rot;
                    PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)(x + (m1 * t) / dur),
                                                  (s16)(y - (t << 5) / dur), u0, v0, clut, 0xF, 6,
                                                  *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000, lamp->angle,
                                                  g_OrderingTableTop);
                    t = (u16)lamp->timer + (u16)g_FrameStep;
                    lamp->timer = t;
                    if (t >= lamp->duration) {
                        lamp->timer = 0;
                        lamp->duration = 0x24;
                        lamp->state++;
                    }
                    break;
                case 3:
                    m1 = (j + 1) * (lamp->dir << 4);
                    t = lamp->timer;
                    dur = lamp->duration;
                    rot = ((u16)lamp->angle + lamp->dir * (g_FrameStep << 5)) & 0xFFF;
                    lamp->angle = rot;
                    PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)((s16)(x + m1) + (m1 * t) / dur),
                                                  (s16)(y + (t * 83) / dur), u0, v0, clut, 0xF, 6,
                                                  *(u16 *)(g_HudSpriteBytes + 0x16), 0x1000, lamp->angle,
                                                  g_OrderingTableTop);
                    t = (u16)lamp->timer + (u16)g_FrameStep;
                    lamp->timer = t;
                    if (t >= lamp->duration) {
                        lamp->timer = 0;
                        lamp->duration = 0;
                        lamp->state++;
                    }
                    break;
                case 4:
                    if (++done >= m->col[0].count)
                        col->flyoff_active = 0;
                    break;
                }
            }
        }
        if ((m->col[0].flyoff_active | m->col[1].flyoff_active | m->col[2].flyoff_active) == 0)
            m->finale_state = 0;
        return;
    }
}

/* 80090EA8 (640 B) Retail: a POLY_FT4 of w x h texels centred on (cx, cy), rotated by angle (4096 = full
 * turn, g_SinTable) and scaled by scale/2^24 per corner offset (32-bit products, sra 24); UV extent w / h
 * (no -1), linked at *ot. The half sizes are (s16)w >> 1 and (s16)h >> 1. Retail fills the packet after
 * SetPolyFT4, which only writes the length and code bytes (+3, +7); the fields are stored first here. */
extern s16 g_SinTable[];
void SetPolyFT4(void *p);
void PolyFT4_DrawRotScaledCentered(s32 r, s32 g, s32 b, s32 cx_arg, s32 cy_arg, s32 u_arg, s32 v_arg,
                                   s32 clut_arg, s32 w_arg, s32 h_arg, s32 tpage_arg, s32 scale, s32 angle_arg,
                                   u32 *ot)
{
    /* stack arguments are words; the routine reads them at the retail widths (lh / lbu / lhu) */
    s16 cx = cx_arg, w = w_arg, h = h_arg, cy = cy_arg, angle = angle_arg;
    u8 u = u_arg, v = v_arg;
    u16 clut = clut_arg, tpage = tpage_arg;
    s32 hw = w >> 1, hh = h >> 1;
    s32 c = g_SinTable[(angle & 0xFFF) + 0x400];
    s32 s = g_SinTable[angle & 0xFFF];
    s32 ax = (s32)((u32)(c * hw - s * hh) * (u32)scale) >> 24;
    s32 ay = (s32)((u32)(s * hw + c * hh) * (u32)scale) >> 24;
    s32 bx = (s32)((u32)(c * -hw - s * hh) * (u32)scale) >> 24;
    s32 by = (s32)((u32)(s * -hw + c * hh) * (u32)scale) >> 24;
    u8 *p = g_PrimNext;
    g_PrimNext = p + 0x28;
    p[4] = r;
    p[5] = g;
    p[6] = b;
    p[0xC] = u;
    p[0xD] = v;
    p[0x14] = u + w;
    p[0x15] = v;
    p[0x1C] = u;
    p[0x1D] = v + h;
    p[0x24] = u + w;
    p[0x25] = v + h;
    *(u16 *)(p + 0x16) = tpage;
    *(u16 *)(p + 0xE) = clut;
    *(s16 *)(p + 0x8) = cx - ax;
    *(s16 *)(p + 0xA) = cy - ay;
    *(s16 *)(p + 0x10) = cx - bx;
    *(s16 *)(p + 0x12) = cy - by;
    *(s16 *)(p + 0x18) = cx + bx;
    *(s16 *)(p + 0x1A) = cy + by;
    *(s16 *)(p + 0x20) = cx + ax;
    *(s16 *)(p + 0x22) = cy + ay;
    SetPolyFT4(p);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

/* 80091128 (196 B) Retail: clear both pop-up slots of a side and their eight glyphs; each glyph's spin becomes
 * a copy of its rotation (vx/vy/vz just zeroed, pad kept). */
void HudPopup_ResetSide(HudPopupSide *side)
{
    s32 s, k;
    side->last_streak = 0;
    side->last_miss = 0;
    for (s = 0; s < 2; s++) {
        HudPopup *p = &side->popup[s];
        PopupGlyph *g = p->glyph;
        p->timer = 0;
        p->duration = 0;
        p->state = 0;
        p->type = 0;
        p->miss = 0;
        p->text_timer = 0;
        p->text_duration = 0;
        p->text_x = 0;
        p->text_y = 0;
        p->jitter_tick = 0;
        for (k = 7; k >= 0; k--, g++) {
            g->x = 0;
            g->y = 0;
            g->home_x = 0;
            g->home_y = 0;
            g->timer = 0;
            g->duration = 0;
            g->state = 0;
            g->rot.vx = 0;
            g->rot.vy = 0;
            g->rot.vz = 0;
            g->spin = g->rot;
        }
    }
}

/* 800911EC (844 B) Retail: per-frame pop-ups of one side. On a judged beat a pop-up spawns for a streak
 * level >= 3, or for a miss (+0x29) without the +0x2E flag, when the level changed or a miss is new; then
 * each of the side's two slots runs its state (jump table 8008F72C): 1 lays the word out centred in the
 * side's half (StartMissText first for a miss; a miss without a word, type < 0, skips the layout),
 * 2 draws the miss text and the word while their timers run, 3 starts the fly-out to the lamp meter,
 * 4 updates it (the done code goes to g_LampMeter.event[side]). */
extern HudPopupSide g_HudPopups[2];  /* 8009EF70 */
extern s16 PopupWordWidth[];
extern PopupGlyphDef *PopupGlyphTables[];
extern u8 PopupGlyphCount[];
void HudPopup_Spawn(HudPopup *popup, s32 kind_arg, s32 side_arg);
void HudPopup_StartMissText(HudPopup *popup, s16 x, s16 y);
/* No type-based alias analysis for LayoutGlyphs: retail re-reads the word type after each glyph's stores, and a
 * count above 8 makes glyph[8] overwrite the header (rot.vz = state/type). With strict aliasing GCC 12 proves a
 * PopupGlyph store cannot reach HudPopup.type and hoists the read out of the loop (path forcing, count > 8). */
void HudPopup_LayoutGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p, s32 x_arg, s16 y)
    __attribute__((optimize("no-strict-aliasing")));
void HudPopup_DrawMissText(HudPopup *p);
void HudPopup_DrawGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p);
void HudPopup_InitGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p);
/* -O1 for this routine only: at -O2 GCC 12 hoists constants and spills into a 0x50-byte frame (and the
 * home slot of a0), which moves the stack addresses HudPopup_DrawSpinningGlyph passes to the executable's
 * GTE calls; -O1 gives the retail 0x48-byte frame with only the a3 home slot written, as retail does. */
void HudPopup_UpdateGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p, u8 *done) __attribute__((optimize("O1")));
/* Loop-invariant motion and GCSE off for this routine: at plain -O2 GCC 12 keeps the table addresses in
 * callee-saved registers, which grows the frame (and moves the stack addresses the fly-out passes down to the
 * executable's GTE calls). Measured 2026-11-26: retail 0x30; the byte-offset C before the typing pass 0x40; this
 * typed C 0x38 (one callee-saved register more than retail: the side byte is kept twice). */
void HudPopup_UpdateSide(s32 side_arg, s32 level_arg) __attribute__((optimize("no-move-loop-invariants", "no-gcse")));
void HudPopup_UpdateSide(s32 side_arg, s32 level_arg)
{
    u8 side = side_arg, level = level_arg;
    HudPopupSide *s = g_HudPopups + side;
    u8 *ms = g_MatchSide + side * 0x32;
    u8 miss;
    s32 k;
    if (g_JudgeTick != 0 && (level >= 3 || (ms[0x29] != 0 && ms[0x2E] == 0)) &&
        (s->last_streak != level || (s->last_miss == 0 && ms[0x29] != 0)))
        HudPopup_Spawn(s->popup, level, side);
    miss = ms[0x29];
    s->last_streak = level;
    s->last_miss = miss;
    for (k = 0; k < 2; k++) {
        HudPopup *p = &s->popup[k];
        switch (p->state) {
        case 1: {
            s32 x = (side << 8) + (0x100 - PopupWordWidth[p->type]) / 2;
            if (p->miss != 0) {
                HudPopup_StartMissText(p, side * 0x112 + 0x64, 0xB4);
                if (p->miss != 0 && p->type < 0)
                    goto started;
            }
            HudPopup_LayoutGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p, (s16)x, 0xA6);
        started:
            p->state++;
        }
            /* fall through */
        case 2:
            if (p->text_duration > 0)
                HudPopup_DrawMissText(p);
            if (p->duration > 0)
                HudPopup_DrawGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p);
            break;
        case 3:
            HudPopup_InitGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p);
            p->state++;
            /* fall through */
        case 4:
            HudPopup_UpdateGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p,
                                  &g_LampMeter.event[side]);
            break;
        }
    }
}

/* 80091538 (112 B) Retail: take the first free of the side's two pop-up slots. The kind and side registers are
 * narrowed here (andi 0xFF), as the retail entry does. */
void HudPopup_Spawn(HudPopup *popup, s32 kind_arg, s32 side_arg)
{
    u8 kind = kind_arg, side = side_arg;
    u8 *ms = g_MatchSide + side * 0x32;
    s32 i = 0;
    do {
        i++;
        if (popup->state == 0) {
            popup->state = 1;
            popup->type = kind - 3;
            popup->jitter_tick = 0;
            popup->miss = ms[0x29];
            return;
        }
        popup++;
    } while (i < 2);
}

/* 800915A8 (52 B) Retail: start a pop-up's miss text at (x, y); its lifetime is 3/4 of a bar
 * (signed division, rounds toward zero as the retail bgez/+3/sra does). */
void HudPopup_StartMissText(HudPopup *popup, s16 x, s16 y)
{
    s32 bar = g_BarFrames;
    popup->text_x = x;
    popup->text_y = y;
    popup->duration = 0;
    popup->text_timer = 0;
    popup->text_duration = (bar * 3) / 4;
}

/* 800915DC (284 B) Retail: lay out the pop-up word's glyphs around x: glyph i's home x = x + advance + w/2 +
 * spacing[type][i] - spacingSum[type]/2 (floor), home y = y; rotation, timer and duration cleared, scale 1.0;
 * the word then shows for one bar (timer 0, duration = bar). The type, the spacing and the width are read again
 * after the position stores, as retail does. Register arguments are taken as words and narrowed here, as the
 * retail entry does (andi / sll+sra). */
extern s8 *PopupSpacing[];           /* per word type: signed extra spacing per glyph */
extern s8 PopupSpacingSum[];
void HudPopup_LayoutGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p, s32 x_arg, s16 y)
{
    u8 count = count_arg;
    s16 x = x_arg;
    s16 advance = 0;
    s32 i;
    PopupGlyph *g = p->glyph;
    for (i = 0; i < count; i++, def++, g++) {
        s8 type = p->type;
        s32 hx = (def->w >> 1) + (x + advance) + ((-PopupSpacingSum[type]) >> 1) + PopupSpacing[type][i];
        s32 w, sp;
        g->home_y = y;
        g->y = y;
        g->home_x = hx;
        g->x = hx;
        sp = PopupSpacing[p->type][i];
        w = def->w;
        g->rot.vx = 0;
        g->rot.vy = 0;
        g->rot.vz = 0;
        g->scale = 0x1000;
        g->timer = 0;
        g->duration = 0;
        advance = advance + (w + sp);
    }
    p->timer = 0;
    p->duration = g_BarFrames;
}

/* 800916F8 (184 B) Retail: draw the miss text of the current text set at the pop-up's position, age it
 * by the frame step; at its lifetime the timer resets, and a negative type frees the slot. */
void HudPopup_DrawMissText(HudPopup *p)
{
    void **set = g_ChallengerTextSets[g_TextSetIndex];
    s16 t;
    Font_DrawText(0x80, 0x80, 0x80, p->text_x, p->text_y, 0xD, 0, 2, (const char *)set[0]);
    t = (u16)p->text_timer + (u16)g_FrameStep;
    p->text_timer = t;
    if (!(t < p->text_duration)) {
        s8 kind = p->type;
        p->text_timer = 0;
        p->text_duration = 0;
        if (kind < 0)
            p->state = 0;
    }
}

/* The HUD TIM records at 80055FCC (0x30 bytes each; only the fields these routines read). */
typedef struct {
    u8 pad00[0xE];
    u8 u, v;                         /* +0E texture position in the page */
    u16 w, h;                        /* +10 */
    u16 clut;                        /* +14 */
    u16 tpage;                       /* +16 */
    u8 pad18[0x18];
} HudTimSprite;
extern HudTimSprite g_HudSprites[];
void SetSprt(void *p);

/* 800917B0 (292 B) Retail: draw the word's glyphs (jitter tick advanced by the frame step, reset past 2);
 * after its display time (timer reaches duration) the timers clear and the state becomes
 * PopupNextState[type] (3 = fly to the lamp meter) unless the meter already matched (g_LampMeter.matched). */
extern u8 PopupNextState[];
void HudPopup_DrawGlyph(PopupGlyphDef *def, s32 type_arg, PopupGlyph *g, s32 miss_arg, s16 jitter, u8 index);
void HudPopup_DrawGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p)
{
    u8 count = count_arg;
    s32 i;
    s16 t;
    p->jitter_tick = (u16)p->jitter_tick + (u16)g_FrameStep;
    for (i = 0; i < count; i++)
        HudPopup_DrawGlyph(def + i, (u8)p->type, p->glyph + i, p->miss, p->jitter_tick, i);
    if (p->jitter_tick >= 3)
        p->jitter_tick = 0;
    t = (u16)p->timer + (u16)g_FrameStep;
    p->timer = t;
    if (!(t < p->duration)) {
        u8 next = PopupNextState[p->type];
        u8 open = g_LampMeter.matched ^ 1;
        p->timer = 0;
        p->duration = 0;
        p->state = next * open;
    }
}

/* 800918D4 (292 B) Retail: one pop-up glyph. When the jitter tick passed 2 the glyph is re-jittered through
 * PopupJitterFns[g_PauseFlag] (8009EA9C: HudPopup_JitterGlyph, or HudPopup_JitterNone while paused); then
 * drawn from HUD sheet 2 at its position and scale, in its CLUT row or row 5 for a missed word. */
extern void (*PopupJitterFns[])(PopupGlyph *g, s32 type, s32 index);
extern u8 g_PauseFlag;
void PolyFT4_DrawScaledCenteredY85(s32 r, s32 g, s32 b, s32 cx, s16 cy, u8 u, u8 v, u16 clut, s16 w, s16 h,
                                   u16 tpage, s32 scale, s32 semi, u32 *ot);
void HudPopup_DrawGlyph(PopupGlyphDef *def, s32 type_arg, PopupGlyph *g, s32 miss_arg, s16 jitter, u8 index)
{
    u8 type = type_arg, miss = miss_arg;
    HudTimSprite *t;
    u16 clut;
    if (jitter >= 3)
        PopupJitterFns[g_PauseFlag](g, type, index);
    t = &g_HudSprites[2];
    if (miss == 0)
        clut = t->clut + ((u16)def->clut_row << 6);
    else
        clut = t->clut + 0x140;
    PolyFT4_DrawScaledCenteredY85(0x80, 0x80, 0x80, g->x, g->y, t->u + def->u, t->v + def->v, clut, def->w, def->h,
                                  t->tpage, g->scale, 0, g_OrderingTableTop);
}

/* 800919F8 (520 B) Retail: a POLY_FT4 of w x h texels centred on (cx, cy), scaled by scale/4096 (the height
 * additionally by 85/100, signed division), UV extent w-1 / h-1, linked at *ot. semi != 0 makes it
 * semi-transparent with blend mode semi-1 in the tpage. Retail fills the packet after SetPolyFT4 /
 * SetSemiTrans; those only write the length and code bytes (+3, +7), so the fields are stored first here
 * (fewer values live across the calls), with the same final packet. */
void SetPolyFT4(void *p);
void SetSemiTrans(void *p, s32 abe);
void PolyFT4_DrawScaledCenteredY85(s32 r, s32 g, s32 b, s32 cx_arg, s16 cy, u8 u, u8 v, u16 clut, s16 w, s16 h,
                                   u16 tpage, s32 scale, s32 semi, u32 *ot)
{
    s16 cx = cx_arg;
    u8 *p = g_PrimNext;
    s32 sw = (s32)((u32)scale * w) >> 12;
    s32 sh = (s32)((u32)scale * h * 85u) / 100 >> 12;
    s32 x0 = cx - sw / 2, y0 = cy - sh / 2;
    s32 x1 = x0 + sw, y1 = y0 + sh;
    g_PrimNext = p + 0x28;
    if (semi != 0)
        tpage = tpage | ((semi - 1) << 5);
    p[4] = r;
    p[5] = g;
    p[6] = b;
    p[0xC] = u;
    p[0xD] = v;
    p[0x14] = u + w - 1;
    p[0x15] = v;
    p[0x1C] = u;
    p[0x1D] = v + h - 1;
    p[0x24] = u + w - 1;
    p[0x25] = v + h - 1;
    *(u16 *)(p + 0x16) = tpage;
    *(u16 *)(p + 0xE) = clut;
    *(s16 *)(p + 0x8) = x0;
    *(s16 *)(p + 0xA) = y0;
    *(s16 *)(p + 0x10) = x1;
    *(s16 *)(p + 0x12) = y0;
    *(s16 *)(p + 0x18) = x0;
    *(s16 *)(p + 0x1A) = y1;
    *(s16 *)(p + 0x20) = x1;
    *(s16 *)(p + 0x22) = y1;
    SetPolyFT4(p);
    if (semi != 0)
        SetSemiTrans(p, 1);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

/* 80091C00 (824 B) Retail: entry 0 of PopupJitterFns: re-randomise a still glyph by word type (rand order as
 * below; signed remainders): 0-2 bob y by -1..0, 3 shakes x/y by -1..1 with scale 0.875..1.11 * 115/100,
 * 4-5 shake x/y by -2..2; the first glyph (index 0) of types 0-2 and 5 gets its own larger scale range, the
 * others (and type 4) 0.875..1.11. Types >= 6 are left alone. Pinned: its address is a data word. */
s32 rand(void);
void HudPopup_JitterGlyph(PopupGlyph *g, s32 type_arg, s32 index_arg)
{
    u8 type = type_arg, index = index_arg;
    s16 scale;
    switch (type) {
    case 0:
    case 1:
    case 2:
        g->y = (u16)g->home_y - 1 + rand() % 2;
        if (index != 0)
            goto common;
        if (type != 2)
            scale = (rand() % 16) * 0x70 + 0xE80;
        else
            scale = (rand() % 16) * 0x60 + 0xE00;
        break;
    case 3: {
        s32 r;
        g->x = (u16)g->home_x - 1 + rand() % 3;
        g->y = (u16)g->home_y - 1 + rand() % 3;
        r = rand();
        g->scale = (((r % 16) * 64 + 0xE00) * 0x73) / 100;
        return;
    }
    case 4:
    case 5:
        g->x = (u16)g->home_x - 2 + rand() % 5;
        g->y = (u16)g->home_y - 2 + rand() % 5;
        if (type == 4 || index != 0)
            goto common;
        scale = (rand() % 16) * 0x60 + 0xF00;
        break;
    default:
        return;
    }
    g->scale = scale;
    return;
common:
    g->scale = (rand() % 16) * 64 + 0xE00;
}

void HudPopup_JitterNone(void) {
}

/* 80091F40 (344 B) Retail: start the fly-out of words 3..5: step time 16; each glyph back at home, rotation
 * cleared, random spins 64..127 (x, y, z in rand order), scale 1.0, timer 0, and its delay from
 * HudWord_LetterDelays[type][i]; a zero delay starts at state 1 at once with the word's display timer as
 * duration. The defs argument is not read. */
extern u8 *HudWord_LetterDelays[];
s32 rand(void);
void HudPopup_InitGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p)
{
    u8 count = count_arg;
    s32 i;
    PopupGlyph *g = p->glyph;
    p->duration = 0x10;
    for (i = 0; i < count; i++, g++) {
        u16 hx = g->home_x, hy = g->home_y;
        u8 delay;
        g->rot.vx = 0;
        g->rot.vy = 0;
        g->rot.vz = 0;
        g->x = hx;
        g->y = hy;
        g->spin.vx = rand() % 64 + 64;
        g->spin.vy = rand() % 64 + 64;
        g->spin.vz = rand() % 64 + 64;
        g->scale = 0x1000;
        g->timer = 0;
        delay = HudWord_LetterDelays[p->type][i];
        g->duration = delay;
        if (delay != 0) {
            g->state = 0;
        } else {
            u16 hold = p->timer;
            g->timer = 0;
            g->state = 1;
            g->duration = hold;
        }
    }
}

/* 80092098 (1164 B) Retail: the fly-out of words 3..5 to the lamp meter. Target per glyph: column x
 * ((type-3)*16 | 7) + 0xE8, y 3 px above the column's next lamp (count % 3 + 1 rows of 7 from
 * g_LampMeter.col[type-3].count; retail addresses it as 8009ED9C + type*0x4C + 0x48); d = half the distance
 * (16-bit). State 0 waits drawn still (with jitter); 1 swings to home + d over a quarter sine while growing to
 * 2.5x; 2 flies on to home + 2d while shrinking to 0; 3 counts finished glyphs: when all are, the done code
 * (*done = g_LampMeter.event[side]) becomes (type + 3) * (meter not matched), i.e. event 6..8 = column type-3,
 * and the word slot is freed. Spins advance by spin * frame step. */
void HudPopup_DrawSpinningGlyph(PopupGlyph *glyph, PopupGlyphDef *def, u32 *ot, s32 alt_arg);
void HudPopup_UpdateGlyphs(PopupGlyphDef *def, s32 count_arg, HudPopup *p, u8 *done)
{
    u8 count = count_arg;
    s16 finished = 0;
    s32 i;
    PopupGlyph *g = p->glyph;
    p->jitter_tick = (u16)p->jitter_tick + (u16)g_FrameStep;
    for (i = 0; i < count; i++, def++, g++) {
        s8 type = p->type;
        u8 lit = g_LampMeter.col[type - 3].count;
        s16 hx = g->home_x, hy = g->home_y;
        s16 dx = ((((type - 3) << 4) | 7) - (hx - 0xE8)) >> 1;
        /* lit % 3 (retail: reciprocal multiply 0xAAAAAAAB; (lit * 171) >> 9 is the same quotient for a byte) */
        u8 row = lit - ((lit * 171) >> 9) * 3;
        s16 dy = (0xDB - hy - ((row + 1) * 7 + 3)) >> 1;
        s16 t;
        s32 fs;
        switch (g->state) {
        case 0:
            HudPopup_DrawGlyph(def, p->type, g, p->miss, p->jitter_tick, i);
            t = (u16)g->timer + (u16)g_FrameStep;
            goto next_state;
        case 1: {
            s16 *sn = &g_SinTable[(g->timer & 0x3F) << 6];
            g->x = (hx * 0x1000 + *sn * dx) >> 12;
            g->y = (hy * 0x1000 + *sn * dy) >> 12;
            fs = g_FrameStep;
            g->rot.vy = (u16)g->rot.vy + g->spin.vy * fs;
            g->scale = ((*sn * 3) >> 1) + 0x1000;
            g->rot.vx = (u16)g->rot.vx + g->spin.vx * fs;
            g->rot.vz = (u16)g->rot.vz + g->spin.vz * fs;
            HudPopup_DrawSpinningGlyph(g, def, g_OrderingTableTop, p->miss);
            t = (u16)g->timer + (u16)g_FrameStep;
        next_state:
            g->timer = t;
            if (!(t < g->duration)) {
                u16 step = p->duration;
                g->timer = 0;
                g->duration = step;
                g->state++;
            }
            break;
        }
        case 2: {
            s16 a = g->timer << 6;
            s16 *cq = &g_SinTable[(a & 0xFC0) + 0x400];
            g->x = ((hx + dx) * 0x1000 + dx * 0x1000 - *cq * dx) >> 12;
            g->y = ((hy + dy) * 0x1000 + dy * 0x1000 - *cq * dy) >> 12;
            fs = g_FrameStep;
            g->rot.vx = (u16)g->rot.vx + g->spin.vx * fs;
            g->rot.vy = (u16)g->rot.vy + g->spin.vy * fs;
            g->scale = (g_SinTable[(a + 0x400) & 0xFFF] * 5) >> 1;
            g->rot.vz = (u16)g->rot.vz + g->spin.vz * fs;
            HudPopup_DrawSpinningGlyph(g, def, g_OrderingTableTop, p->miss);
            t = (u16)g->timer + (u16)g_FrameStep;
            g->timer = t;
            if (!(t < g->duration)) {
                g->timer = 0;
                g->state++;
            }
            break;
        }
        case 3:
            finished = finished + 1;
            if (!(finished < count)) {
                *done = (type + 3) * (g_LampMeter.matched ^ 1);
                p->state = 0;
            }
            break;
        }
    }
    if (p->jitter_tick >= 3)
        p->jitter_tick = 0;
}

/* 80092524 (756 B) Retail: a flying pop-up glyph as a POLY_FT4: the glyph's rotation (+0, an SVECTOR) as
 * the GTE rotation matrix (from a copy of g_IdentityMatrix), its four corners (half size = w|h * scale >> 13,
 * negated after the shift) rotated in place by ApplyRotMatrixLV, offset from the glyph position (16-bit
 * sums); UVs absolute (u, u + w), CLUT row from the def or row 5 when alt is set; linked at *ot, then
 * g_PrimNext advances. The matrix and corner vectors keep the retail frame layout (sp+0x10 / +0x30..+0x60)
 * because their addresses are arguments of the executable calls. */
extern u32 g_IdentityMatrix[8];
void RotMatrix(void *r, void *m);
void SetRotMatrix(void *m);
void ApplyRotMatrixLV(void *v0, void *v1);
void HudPopup_DrawSpinningGlyph(PopupGlyph *glyph, PopupGlyphDef *def, u32 *ot, s32 alt_arg)
{
    struct {
        u32 m[8];
        s32 c[4][4];
    } f;
    u8 alt = alt_arg;
    u8 *p;
    s32 k;
    for (k = 0; k < 8; k++)
        f.m[k] = g_IdentityMatrix[k];
    RotMatrix(&glyph->rot, f.m);
    SetRotMatrix(f.m);
    f.c[0][0] = -((def->w * glyph->scale) >> 13);
    f.c[1][0] = (def->w * glyph->scale) >> 13;
    f.c[2][0] = f.c[0][0];
    f.c[3][0] = f.c[1][0];
    f.c[0][1] = -((def->h * glyph->scale) >> 13);
    f.c[1][1] = f.c[0][1];
    f.c[2][1] = (def->h * glyph->scale) >> 13;
    f.c[3][1] = f.c[2][1];
    f.c[0][2] = 0;
    f.c[1][2] = 0;
    f.c[2][2] = 0;
    f.c[3][2] = 0;
    ApplyRotMatrixLV(f.c[0], f.c[0]);
    ApplyRotMatrixLV(f.c[1], f.c[1]);
    ApplyRotMatrixLV(f.c[2], f.c[2]);
    ApplyRotMatrixLV(f.c[3], f.c[3]);
    p = g_PrimNext;
    SetPolyFT4(p);
    p[6] = 0x80;
    p[5] = 0x80;
    p[4] = 0x80;
    if (alt == 0)
        *(u16 *)(p + 0xE) = g_HudSprites[2].clut + ((u16)def->clut_row << 6);
    else
        *(u16 *)(p + 0xE) = g_HudSprites[2].clut + 0x140;
    *(u16 *)(p + 0x16) = g_HudSprites[2].tpage;
    p[0x1C] = def->u;
    p[0xC] = def->u;
    p[0x15] = def->v;
    p[0xD] = def->v;
    p[0x24] = def->u + def->w;
    p[0x14] = def->u + def->w;
    p[0x25] = def->v + def->h;
    p[0x1D] = def->v + def->h;
    *(u16 *)(p + 0x8) = (u16)glyph->x + (u16)f.c[0][0];
    *(u16 *)(p + 0x10) = (u16)glyph->x + (u16)f.c[1][0];
    *(u16 *)(p + 0x18) = (u16)glyph->x + (u16)f.c[2][0];
    *(u16 *)(p + 0x20) = (u16)glyph->x + (u16)f.c[3][0];
    *(u16 *)(p + 0xA) = (u16)glyph->y + (u16)f.c[0][1];
    *(u16 *)(p + 0x12) = (u16)glyph->y + (u16)f.c[1][1];
    *(u16 *)(p + 0x1A) = (u16)glyph->y + (u16)f.c[2][1];
    *(u16 *)(p + 0x22) = (u16)glyph->y + (u16)f.c[3][1];
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    g_PrimNext = g_PrimNext + 0x28;
}

/* 80092818 (504 B) Retail: the nine-glyph jitter word (JitterWord_Glyphs, Fever time) from HUD sheet 2:
 * each glyph at pen + XAdjust[i] + 134 + rand()%5, y 102 + rand()%5, scale (rand()%16)*64 + 0xE00 (rand in
 * that order), drawn by the executable's scaled-centred POLY_FT4 into slot 1 of the top ordering table; the
 * pen advances by width + XAdjust[i]. */
extern PopupGlyphDef JitterWord_Glyphs[];   /* nine glyph defs */
extern s8 JitterWord_XAdjust[];
void PolyFT4_DrawScaledCentered_Exe(s32 r, s32 g, s32 b, s32 cx, s32 cy, s32 u, s32 v, s32 clut, s32 w,
                                    s32 h, s32 tpage, s32 scale, s32 semi, u32 *ot);
void Hud_DrawJitterWord(void)
{
    s32 i;
    s16 pen = 0;
    HudTimSprite *t = &g_HudSprites[2];
    for (i = 0; i < 9; i++) {
        PopupGlyphDef *g = &JitterWord_Glyphs[i];
        s16 x, y, scale;
        x = JitterWord_XAdjust[i] + pen + 0x86 + rand() % 5;
        y = rand() % 5 + 0x66;
        scale = (rand() % 16) * 64 + 0xE00;
        PolyFT4_DrawScaledCentered_Exe(0x80, 0x80, 0x80, x, y, (u8)(t->u + g->u), (u8)(t->v + g->v),
                                       (u16)(t->clut + ((u16)g->clut_row << 6)), g->w, g->h, t->tpage, scale,
                                       0, g_OrderingTableTop + 1);
        pen = pen + (g->w + JitterWord_XAdjust[i]);
    }
}

/* Retail has no such routine: every banner below carries its own inline copy of this sequence. A 7-word
 * packet from g_PrimNext: DR_TPAGE (dfe 1, dtd 1, the record's tpage) then a grey 0x80 SPRT of record t at
 * (u + du, v + dv) with CLUT t->clut + dclut; the SPRT is linked into slot 1 of the top ordering table first
 * and the mode packet after it, so the mode packet runs first. */
static inline __attribute__((always_inline)) void HudSprite_Add(HudTimSprite *t, s16 x, s16 y, u8 du, u8 dv,
                                                                 u16 dclut, s16 w, s16 h)
{
    u8 *mode = g_PrimNext;
    u8 *s = mode + 8;
    u32 *ot;
    g_PrimNext = s + 0x14;
    SetSprt(s);
    s[4] = 0x80;
    s[5] = 0x80;
    s[6] = 0x80;
    *(s16 *)(s + 8) = x;
    *(s16 *)(s + 0xA) = y;
    s[0xC] = t->u + du;
    s[0xD] = t->v + dv;
    *(u16 *)(s + 0xE) = t->clut + dclut;
    *(s16 *)(s + 0x10) = w;
    *(s16 *)(s + 0x12) = h;
    SetDrawTPage(mode, 1, 1, t->tpage);
    ot = g_OrderingTableTop;
    *(u32 *)s = (*(u32 *)s & 0xFF000000) | (ot[1] & 0xFFFFFF);
    ot[1] = (ot[1] & 0xFF000000) | ((u32)s & 0xFFFFFF);
    *(u32 *)mode = (*(u32 *)mode & 0xFF000000) | (ot[1] & 0xFFFFFF);
    ot[1] = (ot[1] & 0xFF000000) | ((u32)mode & 0xFFFFFF);
}

/* 80092A10 (280 B) Retail: the "Ready" banner (HUD sheet 2, CLUT row 13) at (157, 103). */
void Hud_DrawBanner_80092A10(void)
{
    HudTimSprite *t = &g_HudSprites[2];
    HudSprite_Add(t, 0x9D, 0x67, 0, -0x43, 0x340, 0xC5, 0x22);
}

/* 80092B28 (284 B) Retail: the "Go!" banner (HUD sheet 2, CLUT row 13) at (203, 104). */
void Hud_DrawBanner_80092B28(void)
{
    HudTimSprite *t = &g_HudSprites[2];
    HudSprite_Add(t, 0xCB, 0x68, 0x5C, -0x68, 0x340, 0x69, 0x20);
}

/* 80092C44 (324 B) Retail: "STAGE " then the stage number, centred in the width of "10". Font_DrawText's
 * return value (the drawn width) is used here; the shared prototype is void, hence the cast. */
extern char Str_10[];                /* 8008F764 "10" */
s32 Font_TextWidth(const char *text, s32 font);
s32 Font_DrawNumber(s32 r, s32 g, s32 b, s32 x, s32 y, s32 font, s32 a6, s32 a7, s32 value);
typedef s32 (*FontDrawTextWidthFn)(s32 r, s32 g, s32 b, s32 x, s32 y, s32 font, s32 a6, s32 a7,
                                   const char *text);
const char Str_STAGE[] = "STAGE ";   /* 8008F75C */
void Hud_DrawStageNumber(s32 stage_arg)
{
    u8 stage = stage_arg;
    char num[3];
    s16 x;
    s32 w10;
    x = ((FontDrawTextWidthFn)Font_DrawText)(0x80, 0x80, 0x80, 0x38, 0x18, 8, 0, 1, Str_STAGE) + 0x38;
    if (stage < 10) {
        num[0] = stage + '0';
        num[1] = 0;
    } else {
        num[2] = 0;
        num[0] = stage / 10 + '0';
        num[1] = stage % 10 + '0';
    }
    w10 = Font_TextWidth(Str_10, 1);
    x = x + (w10 - Font_TextWidth(num, 1)) / 2;
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0x18, 8, 0, 1, stage);
}

INCLUDE_RODATA(const s32, "game_flow", Str_10);

/* 80092D88 (240 B) Retail: "CONTINUE?" and the countdown digit, both centred on the 512-wide screen. */
const char Str_CONTINUE[] = "CONTINUE?";   /* 8008F768 */
void Continue_DrawCountdown(s32 count_arg)
{
    u8 count = count_arg;
    char digit[2];
    s32 w = Font_TextWidth(Str_CONTINUE, 1);
    Font_DrawText(0x80, 0x80, 0x80, (s16)((0x200 - w) / 2), 0x6C, 9, 0, 1, Str_CONTINUE);
    digit[0] = count + '0';
    digit[1] = 0;
    w = Font_TextWidth(digit, 1);
    Font_DrawNumber(0x80, 0x80, 0x80, (s16)((0x200 - w) / 2), 0x7A, 9, 0, 1, count);
}

/* 80092E78 (320 B) Retail: the whole GAME OVER image (HUD record 7) centred on the 512x240 screen. */
void Continue_DrawGameOver(void)
{
    HudTimSprite *t = &g_HudSprites[7];
    HudSprite_Add(t, (0x200 - (s32)t->w) / 2, (0xF0 - (s32)t->h) / 2, 0, 0, 0, t->w, t->h);
}

/* 80092FB8 (552 B) Retail: 1P lose banner: two words of HUD sheet 2 in CLUT row 11. */
void Result_DrawLose1P(void)
{
    HudTimSprite *t = &g_HudSprites[2];
    HudSprite_Add(t, 0x83, 0x67, 0, -0x21, 0x2C0, 0x6B, 0x21);
    HudSprite_Add(t, 0xF5, 0x6B, 0x74, -0x1C, 0x2C0, 0x87, 0x1A);
}

/* 800931E0 (548 B) Retail: 1P win banner: two words of HUD sheet 2 in CLUT row 10. */
void Result_DrawWin1P(void)
{
    HudTimSprite *t = &g_HudSprites[2];
    HudSprite_Add(t, 0x99, 0x67, 0, -0x21, 0x280, 0x6B, 0x21);
    HudSprite_Add(t, 0x10B, 0x6A, 0, -0x68, 0x280, 0x5C, 0x1B);
}

/* 80093404 (540 B) Retail: "1P" (HUD record 8, top half) and the win word of sheet 2 (CLUT row 10). */
void Result_DrawP1Wins(void)
{
    HudTimSprite *t8 = &g_HudSprites[8];
    HudTimSprite *t = &g_HudSprites[2];
    HudSprite_Add(t8, 0x59, 0x66, 0, 0, 0, 0xEB, 0x24);
    HudSprite_Add(t, 0x14B, 0x6A, 0, -0x68, 0x280, 0x5C, 0x1B);
}

/* 80093620 (544 B) Retail: "2P" (HUD record 8, 36 rows lower) and the win word of sheet 2 (CLUT row 10). */
void Result_DrawP2Wins(void)
{
    HudTimSprite *t8 = &g_HudSprites[8];
    HudTimSprite *t = &g_HudSprites[2];
    HudSprite_Add(t8, 0x5C, 0x67, 0, 0x24, 0, 0xE5, 0x21);
    HudSprite_Add(t, 0x148, 0x6A, 0, -0x68, 0x280, 0x5C, 0x1B);
}

/* 80093840 (276 B) Retail: the draw banner (HUD sheet 2, CLUT row 0). */
void Result_DrawDraw(void)
{
    HudTimSprite *t = &g_HudSprites[2];
    HudSprite_Add(t, 0xAE, 0x68, 0, 0x70, 0, 0xA4, 0x1F);
}

extern s16 g_ResultBannerTimer;                /* result banner timer (frames of match step 5) */
extern u8 D_8009EE10[] __attribute__((aligned(16)));  /* two 0x14-byte score panel records: +0 left rgb, +4 right rgb,
                                       * +8 / +0xC current right / left rgb, +0x10 s16 timer, +0x12 s16 effect */
extern u8 D_8009EE40[];               /* attack-stock animator of side 0 (7 bytes; side 1 at 8009EE47) */
extern u8 D_8009EE70[];               /* two 6-byte button pop-ups: +5 active */
extern u8 D_8009EE50[] __attribute__((aligned(16)));  /* (game_flow.h) the two score counters */
void LampMeter_Init(void);

/* 80093954 (384 B) Retail: reset the match HUD: banner timer, both sides' score panels (current colours
 * blue 0x7F), attack-stock animators (shown 2), score counters, pop-up sides and button pop-ups; then the
 * lamp meter. Bytes +3/+7/+0xB/+0xF of a panel record are left as they are. */
void Hud_ResetMatchState(void)
{
    s32 side;
    g_ResultBannerTimer = 0;
    for (side = 0; side < 2; side++) {
        u8 *fx = D_8009EE10 + side * 0x14;
        u8 *st = D_8009EE40 + side * 7;
        u8 *sc = D_8009EE50 + side * 0x10;
        fx[0x0] = 0;
        fx[0x1] = 0;
        fx[0x2] = 0;
        fx[0x4] = 0;
        fx[0x5] = 0;
        fx[0x6] = 0;
        fx[0xC] = 0;
        fx[0xD] = 0;
        fx[0xE] = 0x7F;
        fx[0x8] = 0;
        fx[0x9] = 0;
        fx[0xA] = 0x7F;
        *(s16 *)(fx + 0x12) = 0;
        *(s16 *)(fx + 0x10) = 0;
        st[2] = 2;
        st[3] = 0;
        st[4] = 0;
        st[0] = 0;
        st[1] = 0;
        st[5] = 0;
        st[6] = 0;
        *(s32 *)(sc + 0x0) = 0;
        *(s32 *)(sc + 0x4) = 0;
        *(s32 *)(sc + 0x8) = 0;
        *(s16 *)(sc + 0xC) = 0;
        HudPopup_ResetSide(&g_HudPopups[side]);
        D_8009EE70[side * 6 + 5] = 0;
    }
    LampMeter_Init();
}

void Hud_DrawBothSides(void);
void Result_DrawLose1P(void);
void Result_DrawWin1P(void);
void Result_DrawP1Wins(void);
void Result_DrawP2Wins(void);
void Result_DrawDraw(void);

/* 80093AD4 (460 B) Retail: the match overlay. Practice (game type 3): only the active side's pop-ups and
 * button pop-up. Otherwise both sides' HUD before step 6, and in steps 4..5 the result banner (VS: P1 WINS /
 * P2 WINS / DRAW; 1P: WIN or LOSE by the active side, DRAW); in step 5 it hides after 140 frames. */
void Hud_DrawMatchOverlay(void)
{
    s32 step;
    u8 w;
    if (g_GameType == 3) {
        HudPopup_UpdateSide(g_ActiveSide, g_MatchSide[(s8)g_ActiveSide * 0x32 + 0x16]);
        Hud_DrawButtonPopup(g_ActiveSide);
        return;
    }
    if (g_FlowStep < 6)
        Hud_DrawBothSides();
    step = g_FlowStep;
    if ((u32)(step - 4) >= 2)
        return;
    if (step == 5) {
        s16 t = (u16)g_ResultBannerTimer + (u16)g_FrameStep;
        g_ResultBannerTimer = t;
        if (!(t < 0x8C)) {
            g_ResultBannerTimer = 0x8C;
            return;
        }
    }
    w = g_MatchWinner;
    if (g_GameType == 2) {
        if (w == 2)
            Result_DrawP2Wins();
        else if (w < 3) {
            if (w == 1)
                Result_DrawP1Wins();
        } else if (w == 3)
            Result_DrawDraw();
    } else {
        if (w == 0)
            return;
        if (w < 3) {
            if (w == (s8)g_ActiveSide + 1)
                Result_DrawWin1P();
            else
                Result_DrawLose1P();
        } else if (w == 3)
            Result_DrawDraw();
    }
}

/* 80093CA0 (232 B) Retail: the per-frame match HUD: name labels, scores, score panels, attack stocks,
 * pop-ups, the lamp meter (handler table 8009EB18 by g_LampMeter.finale) and the button pop-ups. */
void Hud_DrawBothSides(void)
{
    Hud_DrawNameLabel(0);
    Hud_DrawNameLabel(1);
    Hud_DrawScore(0xA2, 0xD5, g_Score[0], D_8009EE50, 0);
    Hud_DrawScore(0x1A7, 0xD5, g_Score[1], D_8009EE50 + 0x10, 1);
    Hud_DrawScorePanelP1();
    Hud_DrawScorePanelP2();
    Hud_DrawAttackStockP1();
    Hud_DrawAttackStockP2();
    HudPopup_UpdateSide(0, g_MatchSide[0x16]);
    HudPopup_UpdateSide(1, g_MatchSide[0x48]);
    LampMeter_Handlers[g_LampMeter.finale]();
    Hud_DrawButtonPopup(0);
    Hud_DrawButtonPopup(1);
}

/* Retail inline idiom (PsyQ addPrim): link a primitive at the head of an ordering-table entry. */
static inline __attribute__((always_inline)) void hud_link_prim(u32 *ot, void *prim)
{
    u32 *p = (u32 *)prim;
    __asm__ volatile("" ::: "memory");   /* retail reads the entry after every field store (they may alias) */
    *p = (*p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

extern s16 g_SinTable[];              /* 8004F800, 4096 entries, 1.0 = 0x1000 */

/* Retail inline idiom (five HUD routines): the hit-shake offset of a score panel record while its effect
 * (+0x12) is 2: amplitude (0x60 - timer) / 8 horizontally, / 16 vertically, angle timer * 0x200. */
static inline __attribute__((always_inline)) void hud_shake(const u8 *fx, s32 *dx, s32 *dy)
{
    s32 t = *(const s16 *)(fx + 0x10);
    s32 left = 0x60 - t;
    s32 a = ((u32)t << 9) & 0xFFF;
    *dx = (s32)((u32)((left >> 3) * g_SinTable[a]) << 4) >> 16;
    *dy = (s32)((u32)((left >> 4) * g_SinTable[a + 0x400]) << 4) >> 16;
}

extern u8 *g_Actors[];                /* 8 bytes per side: +0 the dancer (+4 character, +6 costume) */
extern u8 *g_CharTexSlots[];          /* 19 texture-sprite pointers per side, indexed by character */
extern u8 NameLabel_Records[] __attribute__((aligned(4)));  /* 6-byte records {u, v, w, h, u16 sprite}, [costume 18][character] */
extern u16 NameLabel_AnchorX[2];
extern u8 NameLabel_ClutRowByMode[];
extern u8 g_PlayerCommandMode[];
extern u16 D_80056010;                /* g_HudSprites[1] clut */
void SetSprt(void *p);

/* 80093D88 (540 B) Retail: the dancer's name label (DR_TPAGE + SPRT, ordering-table slot 0) at y 198; the
 * right side's label ends at its anchor (x = anchor - width * side), the clut row follows the command mode. */
void Hud_DrawNameLabel(s32 side_arg)
{
    u32 side = side_arg & 0xFF;
    u8 *actor = g_Actors[side * 2];
    u8 *mode = g_PrimNext;
    u8 *sp = mode + 8;
    u8 chr = actor[4];
    u8 costume = actor[6];
    u8 *rec = NameLabel_Records + chr * 6 + costume * 0x6C;
    u8 *tex;
    s16 x;
    g_PrimNext = sp + 0x14;
    tex = g_CharTexSlots[side * 19 + chr] + *(u16 *)(rec + 4) * 0x30;
    x = NameLabel_AnchorX[side] - rec[2] * side;
    SetSprt(sp);
    sp[4] = 0x80;
    sp[5] = 0x80;
    sp[6] = 0x80;
    *(s16 *)(sp + 0x8) = x;
    *(s16 *)(sp + 0xA) = 0xC6;
    sp[0xC] = tex[0xE] + rec[0];
    sp[0xD] = tex[0xF] + rec[1];
    *(u16 *)(sp + 0xE) = D_80056010 + (NameLabel_ClutRowByMode[g_PlayerCommandMode[side]] << 6);
    *(s16 *)(sp + 0x10) = rec[2];
    *(s16 *)(sp + 0x12) = rec[3];
    SetDrawTPage(mode, 1, 1, *(u16 *)(tex + 0x16));
    hud_link_prim(g_OrderingTableTop, sp);
    hud_link_prim(g_OrderingTableTop, mode);
}

/* g_HudSpriteBytes (declared at the top): 80055FCC as bytes: 0x30-byte sprite records: +0xE u, +0xF v, +0x14 clut,
                                       * +0x16 tpage */
void Hud_UpdateScorePanelColors(s32 side, u8 *left, u8 *right);
/* A colour passed by value (byte aligned: the retail callers copy it with lwl/lwr, the callees home it in the
 * argument area and read its bytes). */
typedef struct { u8 r, g, b, cd; } HudRgb;
void PolyGT4_DrawGradientRect(HudRgb c0, HudRgb c1, HudRgb c2, HudRgb c3, s32 x, s32 y, s32 u, s32 v, s32 clut,
                              s32 w, s32 h, s32 tpage, s32 abr, u32 *ot);
void PolyGT4_DrawGradientRectMirrored(HudRgb c0, HudRgb c1, HudRgb c2, HudRgb c3, s32 x, s32 y, s32 u, s32 v,
                                      s32 clut, s32 w, s32 h, s32 tpage, s32 abr, u32 *ot);

/* 80093FA4 (344 B) Retail: P1 score panel: update its colours, then a 200x20 gradient (left colour on the
 * left edge) at (18, 202) minus the shake offset, ordering-table slot 1. */
void Hud_DrawScorePanelP1(void)
{
    u8 *fx = D_8009EE10;
    s32 dx = 0, dy = 0;
    if (*(s16 *)(fx + 0x12) == 2)
        hud_shake(fx, &dx, &dy);
    Hud_UpdateScorePanelColors(0, fx, fx + 4);
    PolyGT4_DrawGradientRect(*(HudRgb *)fx, *(HudRgb *)(fx + 4), *(HudRgb *)fx, *(HudRgb *)(fx + 4),
                             (s16)(0x12 - dx), (s16)(0xCA - dy), g_HudSpriteBytes[0xE], (u8)(g_HudSpriteBytes[0xF] + 0x98),
                             (u16)(*(u16 *)(g_HudSpriteBytes + 0xD4) + 0x40), 0xC8, 0x14,
                             *(u16 *)(g_HudSpriteBytes + 0x16), 0, g_OrderingTableTop + 1);
}

/* 800940FC (336 B) Retail: P2 score panel, mirrored, at (294, 202) plus the shake offset. */
void Hud_DrawScorePanelP2(void)
{
    u8 *fx = D_8009EE10;
    s32 dx = 0, dy = 0;
    if (*(s16 *)(fx + 0x26) == 2)
        hud_shake(fx + 0x14, &dx, &dy);
    Hud_UpdateScorePanelColors(1, fx + 0x14, fx + 0x18);
    PolyGT4_DrawGradientRectMirrored(*(HudRgb *)(fx + 0x14), *(HudRgb *)(fx + 0x18), *(HudRgb *)(fx + 0x14),
                                     *(HudRgb *)(fx + 0x18), (s16)(dx + 0x126), (s16)(dy + 0xCA), g_HudSpriteBytes[0xE],
                                     (u8)(g_HudSpriteBytes[0xF] + 0x98), (u16)(*(u16 *)(g_HudSpriteBytes + 0xD4) + 0x40),
                                     0xC8, 0x14, *(u16 *)(g_HudSpriteBytes + 0x16), 0, g_OrderingTableTop + 1);
}

extern u8 g_ScoreFlashRequest[2];    /* 8005FBC6 */
extern u8 g_ScoreShakeRequest[2];    /* 8005FC12 */
extern u8 g_ScorePanelPulse[2];      /* 8005FB42 */
extern s32 g_MatchTimer;             /* 8006EE78 */
void Hud_ScoreColorForScore(s32 score, u8 *left, u8 *right);

/* 8009424C (1164 B) Retail: the score panel colours of a side (left/right = its record +0 / +4). Target
 * colours from the score; a flash or shake request restarts the record's effect (1 / 2, timer 0). Effect 1
 * pulses both edges white-ish with the timer; effect 0 steps each current colour byte (+8.., +0xC..) one
 * unit toward the target and outputs it; effect 2 keeps the target (the drawers shake). The timer adds the
 * frame step and ends the effect past 96 frames. A pulsing panel (g_ScorePanelPulse == 1) cycles colours
 * with the match timer. */
void Hud_UpdateScorePanelColors(s32 side, u8 *left, u8 *right)
{
    u8 *fx;
    s16 effect, t;
    Hud_ScoreColorForScore(g_Score[side], left, right);
    fx = D_8009EE10 + side * 0x14;
    if (g_ScoreFlashRequest[side] != 0) {
        *(s16 *)(fx + 0x12) = 1;
        *(s16 *)(fx + 0x10) = 0;
        g_ScoreFlashRequest[side] = 0;
    }
    if (g_ScoreShakeRequest[side] != 0) {
        *(s16 *)(fx + 0x12) = 2;
        *(s16 *)(fx + 0x10) = 0;
        g_ScoreShakeRequest[side] = 0;
    }
    effect = *(s16 *)(fx + 0x12);
    if (effect == 1) {
        s32 s = g_SinTable[(*(s16 *)(fx + 0x10) * 0xA5) & 0xFFF];
        s32 u = s + 0x1000;
        s32 g = (u * 16) >> 13;
        s32 r = g + (((0x1000 - s) * 0x7F) >> 13);
        s32 b = (u * 15) >> 11;
        left[0] = r;
        right[0] = r;
        left[1] = g;
        right[1] = g;
        left[2] = b;
        right[2] = b;
    } else if (effect == 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            /* the left colour bytes against +8..+0xA, then the right ones against +0xC..+0xE */
            u8 *out = i < 3 ? left + i : right + (i - 3);
            u8 *cur = fx + 8 + i + (i >= 3);
            if (*out != *cur) {
                u8 c = *cur + 1 - ((((s32)*out - *cur) >> 6) & 2);
                *cur = c;
                *out = c;
            }
        }
    }
    t = *(u16 *)(fx + 0x10) + (u16)g_FrameStep;
    *(s16 *)(fx + 0x10) = t;
    if (t >= 0x61)
        *(s16 *)(fx + 0x12) = 0;
    if (g_ScorePanelPulse[side] == 1) {
        right[0] = -0x80 - ((g_SinTable[((u32)g_MatchTimer << 6) & 0xFFF] * 0x7F) >> 12);
        right[1] = -0x80 - ((g_SinTable[(((u32)g_MatchTimer << 6) & 0xFFF) + 0x400] * -0x7F) >> 12);
        right[2] = -0x80 - ((g_SinTable[((u32)g_MatchTimer << 6) & 0xFFF] * -0x7F) >> 12);
        left[0] = -0x80 - ((g_SinTable[(((u32)g_MatchTimer << 6) & 0xFFF) + 0x400] * -0x7F) >> 12);
        left[1] = -0x80 - ((g_SinTable[((u32)g_MatchTimer << 6) & 0xFFF] * -0x7F) >> 12);
        left[2] = -0x80 - ((g_SinTable[(((u32)g_MatchTimer << 6) & 0xFFF) + 0x400] * 0x7F) >> 12);
    }
}

extern HudRgb ScoreColor_Left[5];    /* 8009EC00: blue, cyan, green, yellow, red */
extern HudRgb ScoreColor_Right[5];   /* 8009EC14 */

/* 800946D8 (1132 B) Retail: score panel target colours. Thresholds 0, 4500, 9300, 14100, 18900 per 256
 * scoring beats (signed /256, stored as s16); at or past the last the red pair (all four bytes copied).
 * Within band i the colour holds for the first tenth, blends over the next half (signed division by
 * half the band: a zero band traps, as in retail) and then holds the next colour. */
void Hud_ScoreColorForScore(s32 score, u8 *left, u8 *right)
{
    s16 th[5];
    s32 beats = g_ChartScoringBeats;
    s32 k, i, span, lead, blend, d;
    HudRgb *l0, *l1, *r0, *r1;
    th[0] = 0;
    th[1] = (beats * 4500) / 256;
    th[2] = (beats * 9300) / 256;
    th[3] = (beats * 14100) / 256;
    th[4] = (beats * 18900) / 256;
    i = 4;
    if (score < th[4]) {
        i = 0;
        for (k = 3; k >= 0; k--) {
            if (!(score < th[k])) {
                i = k;
                break;
            }
        }
    }
    if (i == 4) {
        *(HudRgb *)left = ScoreColor_Left[4];
        *(HudRgb *)right = ScoreColor_Right[4];
        return;
    }
    span = (s16)(th[i + 1] - th[i]);
    lead = (s16)(span / 10);
    blend = span / 2;
    d = (s16)(score - th[i]);
    l0 = &ScoreColor_Left[i];
    l1 = &ScoreColor_Left[i + 1];
    r0 = &ScoreColor_Right[i];
    r1 = &ScoreColor_Right[i + 1];
    if (d < lead)
        *(HudRgb *)left = *l0;
    else if (lead + blend < d)
        *(HudRgb *)left = *l1;
    else {
        left[0] = l0->r + ((l1->r - l0->r) * (d - lead)) / blend;
        left[1] = l0->g + ((l1->g - l0->g) * (d - lead)) / blend;
        left[2] = l0->b + ((l1->b - l0->b) * (d - lead)) / blend;
    }
    if (d < lead)
        *(HudRgb *)right = *r0;
    else if (lead + blend < d)
        *(HudRgb *)right = *r1;
    else {
        right[0] = r0->r + ((r1->r - r0->r) * (d - lead)) / blend;
        right[1] = r0->g + ((r1->g - r0->g) * (d - lead)) / blend;
        right[2] = r0->b + ((r1->b - r0->b) * (d - lead)) / blend;
    }
}

/* 80094B44 (1216 B) Retail: a side's score as 16x5 digit sprites (DR_TPAGE + SPRT, ordering-table slot 0),
 * right to left 15 px apart from (x, y), shaken away from the centre (side * 2 - 1) by the panel effect.
 * The counter {shown, last target, step} rolls toward the target by step * frame step, step = (difference
 * / 10 / 10) * 10 when the target changes; overshoot or a zero step lands on the target. The sheet holds
 * 1..9, 0: digit d is cell (d + 9) % 10 (signed, so a negative counter picks cells left of the sheet). */
void Hud_DrawScore(s32 x_arg, s32 y_arg, u32 score, u8 *c, s32 side)
{
    s32 x = (s16)x_arg, y = (s16)y_arg;
    s32 target = score;
    s32 dx = 0, dy = 0;
    s32 value, n, last;
    u8 *fx = D_8009EE10 + side * 0x14;
    if (*(s16 *)(fx + 0x12) == 2) {
        s32 sgn = side * 2 - 1;
        hud_shake(fx, &dx, &dy);
        dx = (s16)(dx * sgn);
        dy = (s16)(dy * sgn);
    }
    if (*(s32 *)(c + 4) != target)
        *(s32 *)(c + 8) = (((s32)((u32)target - *(u32 *)c) / 10) / 10) * 10;
    if (*(s32 *)c != target) {
        s32 step = *(s32 *)(c + 8);
        s32 v = *(u32 *)c + (u32)step * (u32)g_FrameStep;
        *(s32 *)c = v;
        if ((step > 0 && target < v) || (step < 0 && v < target) || step == 0) {
            *(s32 *)c = target;
            *(s32 *)(c + 8) = 0;
        }
    }
    value = *(s32 *)c;
    y += dy;
    *(s32 *)(c + 4) = target;
    n = 0;
    do {
        u8 *mode = g_PrimNext;
        u8 *sp = mode + 8;
        s32 digit;
        g_PrimNext = sp + 0x14;
        last = value < 10;
        if (last)
            digit = value;              /* the most significant digit, as is */
        else {
            digit = value % 10;
            value = value / 10;
        }
        SetSprt(sp);
        sp[4] = 0x80;
        sp[5] = 0x80;
        sp[6] = 0x80;
        *(s16 *)(sp + 0x8) = x + dx - n * 15;
        *(s16 *)(sp + 0xA) = y;
        sp[0xC] = g_HudSpriteBytes[0xE] + ((digit + 9) % 10) * 16;
        sp[0xD] = g_HudSpriteBytes[0xF] + 0x90;
        *(s16 *)(sp + 0x10) = 0x10;
        *(s16 *)(sp + 0x12) = 5;
        *(u16 *)(sp + 0xE) = *(u16 *)(g_HudSpriteBytes + 0xD4);
        SetDrawTPage(mode, 1, 1, *(u16 *)(g_HudSpriteBytes + 0x16));
        hud_link_prim(g_OrderingTableTop, sp);
        hud_link_prim(g_OrderingTableTop, mode);
        n++;
    } while (!last);
}

extern u8 D_8005FC33;                 /* g_MatchSide[0] +0x1B: attack stock */
extern u8 D_8005FC65;                 /* g_MatchSide[1] +0x1B */
extern u8 D_8009EE47[];               /* attack-stock animator of side 1 */
void Hud_AnimateAttackStock(s32 stock, u8 *anim);

/* 80095004 (492 B) Retail: P1 attack-stock icon (DR_TPAGE + SPRT 23x14, ordering-table slot 0) at
 * (24, 205) minus the shake offset; u and clut row from the animator. */
void Hud_DrawAttackStockP1(void)
{
    s32 dx = 0, dy = 0;
    u8 *mode, *sp;
    if (*(s16 *)(D_8009EE10 + 0x12) == 2)
        hud_shake(D_8009EE10, &dx, &dy);
    Hud_AnimateAttackStock(D_8005FC33, D_8009EE40);
    mode = g_PrimNext;
    sp = mode + 8;
    g_PrimNext = sp + 0x14;
    SetSprt(sp);
    sp[4] = 0x80;
    sp[5] = 0x80;
    sp[6] = 0x80;
    *(s16 *)(sp + 0x8) = 0x18 - dx;
    *(s16 *)(sp + 0xA) = 0xCD - dy;
    sp[0xC] = g_HudSpriteBytes[0xE] + (D_8009EE40[0] + 2);
    sp[0xD] = g_HudSpriteBytes[0xF] + 0xAC;
    *(s16 *)(sp + 0x10) = 0x17;
    *(s16 *)(sp + 0x12) = 0xE;
    *(u16 *)(sp + 0xE) = *(u16 *)(g_HudSpriteBytes + 0x134) + (D_8009EE40[1] << 6);
    SetDrawTPage(mode, 1, 1, *(u16 *)(g_HudSpriteBytes + 0x16));
    hud_link_prim(g_OrderingTableTop, sp);
    hud_link_prim(g_OrderingTableTop, mode);
}

void SetPolyFT4(void *p);

/* 800951F0 (484 B) Retail: P2 attack-stock icon, mirrored (POLY_FT4 with u running right to left) at
 * (465, 205) plus the shake offset, ordering-table slot 0. */
void Hud_DrawAttackStockP2(void)
{
    s32 dx = 0, dy = 0;
    u8 *p;
    u8 *anim = D_8009EE47 - 7;
    u8 uv;
    s16 xy;
    if (*(s16 *)(D_8009EE10 + 0x26) == 2)
        hud_shake(D_8009EE10 + 0x14, &dx, &dy);
    Hud_AnimateAttackStock(D_8005FC65, D_8009EE47);
    p = g_PrimNext;
    g_PrimNext = p + 0x28;
    SetPolyFT4(p);
    p[4] = 0x80;
    p[5] = 0x80;
    p[6] = 0x80;
    uv = g_HudSpriteBytes[0xE] + anim[7] + 1;
    p[0x24] = uv;
    p[0x14] = uv;
    uv = g_HudSpriteBytes[0xF] + 0xAC;
    p[0x15] = uv;
    p[0x0D] = uv;
    uv = g_HudSpriteBytes[0xE] + anim[7] + 0x19;
    p[0x1C] = uv;
    p[0x0C] = uv;
    xy = dx + 0x1D1;
    *(s16 *)(p + 0x18) = xy;
    *(s16 *)(p + 0x08) = xy;
    xy = dy + 0xCD;
    *(s16 *)(p + 0x12) = xy;
    *(s16 *)(p + 0x0A) = xy;
    xy = dx + 0x1E9;
    *(s16 *)(p + 0x20) = xy;
    *(s16 *)(p + 0x10) = xy;
    xy = dy + 0xDB;
    *(s16 *)(p + 0x22) = xy;
    *(s16 *)(p + 0x1A) = xy;
    *(u16 *)(p + 0x16) = *(u16 *)(g_HudSpriteBytes + 0x16);
    uv = g_HudSpriteBytes[0xF] + 0xBA;
    p[0x25] = uv;
    p[0x1D] = uv;
    *(u16 *)(p + 0xE) = *(u16 *)(g_HudSpriteBytes + 0x134) + (anim[8] << 6);
    hud_link_prim(g_OrderingTableTop, p);
}

extern u8 Stock_U[];                  /* 8009EC38 {0x36, 0x1C, 0, 0}: icon u by stock */
extern u8 D_8009EC39;                 /* Stock_U[1] */
extern u8 StockIdle_PaletteBase[];
extern u8 StockIdle_PaletteCycle[];
extern u8 StockIdle_FrameCount[];     /* {1, 6, 6, 0}: a stock of 3 divides by zero (retail) */
extern u8 StockLose_PaletteBase[];    /* read at [shown - 1] */
extern u8 StockLose_Steps[];          /* read at [shown - 1] */

/* 800953D4 (332 B) Retail: animate an attack-stock icon {u, clut row, shown, frame, lose step, idle timer,
 * lose timer}. While the shown stock equals the real one, cycle the idle palette every 12 frames; otherwise
 * play the losing steps, then show one less. Timers add the low byte of the frame step. */
void Hud_AnimateAttackStock(s32 stock, u8 *a)
{
    u8 shown = a[2];
    u8 t;
    if (shown == (u8)stock) {
        a[0] = Stock_U[shown];
        a[1] = StockIdle_PaletteBase[shown] + StockIdle_PaletteCycle[a[3]];
        t = a[5] + *(u8 *)&g_FrameStep;
        a[5] = t;
        if (t >= 12) {
            a[3] = (s32)(a[3] + 1) % (s32)StockIdle_FrameCount[shown];
            a[5] = 0;
        }
    } else {
        u8 step = a[4];
        a[0] = D_8009EC39;
        a[1] = StockLose_PaletteBase[a[2] - 1] + step;
        t = a[6] + *(u8 *)&g_FrameStep;
        a[6] = t;
        if (t >= 12) {
            step = step + 1;
            a[4] = step;
            if (!(step < StockLose_Steps[a[2] - 1])) {
                a[4] = 0;
                a[3] = 0;
                a[5] = 0;
                a[2] = shown - 1;
            }
            a[6] = 0;
        }
    }
}

void SetPolyGT4(void *p);
void SetSemiTrans(void *p, s32 abe);

/* 80095520 (484 B) Retail: a Gouraud-shaded textured rectangle (POLY_GT4): colours by value
 * (c0 top-left, c1 top-right, c2 bottom-left, c3 bottom-right); abr 0 opaque, else semi-transparent
 * with blend mode abr - 1 in the texture page. Linked at *ot. */
void PolyGT4_DrawGradientRect(HudRgb c0, HudRgb c1, HudRgb c2, HudRgb c3, s32 x_arg, s32 y_arg, s32 u_arg, s32 v_arg,
                              s32 clut, s32 w_arg, s32 h_arg, s32 tpage_arg, s32 abr, u32 *ot)
{
    u8 *p = g_PrimNext;
    s16 x, y, w, h;
    u8 u, v;
    u16 tpage;
    g_PrimNext = p + 0x34;
    SetPolyGT4(p);
    if (abr != 0)
        SetSemiTrans(p, 1);
    /* the stack arguments are read after the calls */
    tpage = tpage_arg;
    if (abr != 0)
        tpage = tpage | ((abr - 1) << 5);
    x = x_arg;
    y = y_arg;
    w = w_arg;
    h = h_arg;
    u = u_arg;
    v = v_arg;
    p[0x04] = c0.r;
    p[0x05] = c0.g;
    p[0x06] = c0.b;
    p[0x10] = c1.r;
    p[0x11] = c1.g;
    p[0x12] = c1.b;
    p[0x1C] = c2.r;
    p[0x1D] = c2.g;
    p[0x1E] = c2.b;
    p[0x28] = c3.r;
    p[0x29] = c3.g;
    p[0x2A] = c3.b;
    p[0x0C] = u;
    p[0x24] = u;
    p[0x18] = u + w;
    p[0x30] = u + w;
    p[0x0D] = v;
    p[0x19] = v;
    p[0x25] = v + h;
    p[0x31] = v + h;
    *(u16 *)(p + 0x0E) = clut;
    *(u16 *)(p + 0x1A) = tpage;
    *(s16 *)(p + 0x08) = x;
    *(s16 *)(p + 0x20) = x;
    *(s16 *)(p + 0x14) = x + w;
    *(s16 *)(p + 0x2C) = x + w;
    *(s16 *)(p + 0x0A) = y;
    *(s16 *)(p + 0x16) = y;
    *(s16 *)(p + 0x22) = y + h;
    *(s16 *)(p + 0x2E) = y + h;
    hud_link_prim(ot, p);
}

/* 80095704 (496 B) Retail: PolyGT4_DrawGradientRect flipped horizontally: c0/c1 and c2/c3 trade
 * sides and u runs from u + w - 1 (left) down to u (right). */
void PolyGT4_DrawGradientRectMirrored(HudRgb c0, HudRgb c1, HudRgb c2, HudRgb c3, s32 x_arg, s32 y_arg, s32 u_arg,
                                      s32 v_arg, s32 clut, s32 w_arg, s32 h_arg, s32 tpage_arg, s32 abr, u32 *ot)
{
    u8 *p = g_PrimNext;
    s16 x, y, w, h;
    u8 u, v;
    u16 tpage;
    g_PrimNext = p + 0x34;
    SetPolyGT4(p);
    if (abr != 0)
        SetSemiTrans(p, 1);
    /* the stack arguments are read after the calls */
    tpage = tpage_arg;
    if (abr != 0)
        tpage = tpage | ((abr - 1) << 5);
    x = x_arg;
    y = y_arg;
    w = w_arg;
    h = h_arg;
    u = u_arg;
    v = v_arg;
    p[0x04] = c1.r;
    p[0x05] = c1.g;
    p[0x06] = c1.b;
    p[0x10] = c0.r;
    p[0x11] = c0.g;
    p[0x12] = c0.b;
    p[0x1C] = c3.r;
    p[0x1D] = c3.g;
    p[0x1E] = c3.b;
    p[0x28] = c2.r;
    p[0x29] = c2.g;
    p[0x2A] = c2.b;
    p[0x0C] = u + w - 1;
    p[0x24] = u + w - 1;
    p[0x18] = u;
    p[0x30] = u;
    p[0x0D] = v;
    p[0x19] = v;
    p[0x25] = v + h;
    p[0x31] = v + h;
    *(u16 *)(p + 0x0E) = clut;
    *(u16 *)(p + 0x1A) = tpage;
    *(s16 *)(p + 0x08) = x;
    *(s16 *)(p + 0x20) = x;
    *(s16 *)(p + 0x14) = x + w;
    *(s16 *)(p + 0x2C) = x + w;
    *(s16 *)(p + 0x0A) = y;
    *(s16 *)(p + 0x16) = y;
    *(s16 *)(p + 0x22) = y + h;
    *(s16 *)(p + 0x2E) = y + h;
    hud_link_prim(ot, p);
}

extern u8 g_MatchSide[] __attribute__((aligned(4)));   /* (game_flow.h) +4 / +0x2A / +0x2B read here */
extern u8 D_8009EE70[] __attribute__((aligned(4)));
extern u8 g_SideAnim[] __attribute__((aligned(4)));    /* 0x24-byte records: +0x12 the move's button mask */
extern u16 D_80056070;                /* g_HudSpriteBytes[3] clut */
extern u16 D_800560A0;                /* g_HudSpriteBytes[4] clut */
extern u16 D_80056190;                /* g_HudSpriteBytes[9] clut */
extern s16 ButtonPopup_X[2];          /* 8009EC64 {214, 470} */
extern u8 ButtonGlowColor[];          /* 8009EC44: eight {r, g, b, pad} */
void PolyFT4_DrawScaledCentered_Exe(s32 r, s32 g, s32 b, s32 x, s32 y, s32 u, s32 v, s32 clut, s32 w, s32 h,
                                    s32 tpage, s32 scale, s32 abr, u32 *ot);

/* 800958F4 (1692 B) Retail: the pressed-button pop-up of a side {s16 timer, u16 clut, icon, active}. On a
 * judge frame of a perfect bar (side +0x2B == 1) with a judged command (+0x2A: 1 move, else attack), the
 * command's first button (move: g_SideAnim +0x12, else side +4) picks icon and clut and restarts it. While
 * active it grows over 12 frames (angle 0x200..0x600): the face button (40x24 cells) or d-pad arrow (21x12,
 * double scale) at (ButtonPopup_X, 121), ordering-table slot 1, and in the first half a glow ring (55x32,
 * coloured by ButtonGlowColor * sin, 1.5x scale, blend 2) in slot 2. */
void Hud_DrawButtonPopup(s32 side_arg)
{
    u32 side = side_arg & 0xFF;
    u8 *bp;
    s16 t, angle;
    s32 scale;
    if (g_JudgeTick != 0) {
        u8 *ms = g_MatchSide + side * 0x32;
        if (ms[0x2B] == 1 && ms[0x2A] != 0) {
            u16 button;
            u8 icon;
            u16 clut;
            if (ms[0x2A] == 1)
                button = *(u16 *)(g_SideAnim + side * 0x24 + 0x12);
            else
                button = *(u16 *)(ms + 4);
            switch (button) {
            case 0x0020: icon = 0; clut = D_80056070; break;            /* circle */
            case 0x0040: icon = 1; clut = D_80056070; break;            /* cross */
            case 0x0010: icon = 2; clut = D_800560A0 + 0x380; break;    /* triangle */
            case 0x0080: icon = 3; clut = D_800560A0 + 0x380; break;    /* square */
            case 0x2000: icon = 4; clut = D_80056190 + 0xC0; break;     /* right */
            case 0x8000: icon = 5; clut = D_80056190 + 0x80; break;     /* left */
            case 0x1000: icon = 6; clut = D_80056190; break;            /* up */
            case 0x4000: icon = 7; clut = D_80056190 + 0x40; break;     /* down */
            default: goto draw;
            }
            bp = D_8009EE70 + side * 6;
            bp[4] = icon;
            *(u16 *)(bp + 2) = clut;
            *(s16 *)bp = 0;
            bp[5] = 1;
        }
    }
draw:
    bp = D_8009EE70 + side * 6;
    if (bp[5] != 1)
        return;
    t = *(u16 *)bp + (u16)g_FrameStep;
    *(s16 *)bp = t;
    if (t >= 12) {
        *(s16 *)bp = 12;
        bp[5] = 0;
    }
    angle = (*(s16 *)bp << 10) / 12 + 0x200;
    scale = (g_SinTable[angle & 0xFFF] >> 1) + 0x800;
    if (bp[4] < 4)
        PolyFT4_DrawScaledCentered_Exe(0x80, 0x80, 0x80, ButtonPopup_X[side], 0x79, (u8)(g_HudSpriteBytes[0xE] - 0x38),
                                       (u8)(g_HudSpriteBytes[0xF] + bp[4] * 24 + 0x60), *(u16 *)(bp + 2), 0x28, 0x18,
                                       *(u16 *)(g_HudSpriteBytes + 0x16), scale, 0, g_OrderingTableTop + 1);
    else
        PolyFT4_DrawScaledCentered_Exe(0x80, 0x80, 0x80, ButtonPopup_X[side], 0x79,
                                       (u8)(g_HudSpriteBytes[0xE] + (bp[4] - 4) * 22 + 0x80), (u8)(g_HudSpriteBytes[0xF] + 0x40),
                                       *(u16 *)(bp + 2), 0x15, 0xC, *(u16 *)(g_HudSpriteBytes + 0x16), scale * 2, 0,
                                       g_OrderingTableTop + 1);
    if (angle < 0x401) {
        s32 s = g_SinTable[angle & 0xFFF];
        u8 *glow = ButtonGlowColor + bp[4] * 4;
        PolyFT4_DrawScaledCentered_Exe((u8)((glow[0] * s) >> 12), (u8)((glow[1] * s) >> 12), (u8)((glow[2] * s) >> 12),
                                       ButtonPopup_X[side], 0x79, (u8)(g_HudSpriteBytes[0xE] - 0x38),
                                       (u8)(g_HudSpriteBytes[0xF] - 0x40), (u16)(*(u16 *)(g_HudSpriteBytes + 0x44) + 0x100),
                                       0x37, 0x20, *(u16 *)(g_HudSpriteBytes + 0x16), (scale * 15) / 10, 2,
                                       g_OrderingTableTop + 2);
    }
}

/* The retry menu's strings (retail rodata 8008F774..8008F7A3, in this order). */
const char Str_RETRY[] = "RETRY";
const char Str_QUIT[] = "QUIT";
const char Str_CONTOROLLER[] = "CONTOROLLER";
const char Str_CONTROLLER[] = "CONTROLLER";
const char Str_REMOVED[] = "REMOVED";
extern u8 RetryMenu_Palette[2];
void SetSprt(void *p);
void SetSemiTrans(void *p, s32 abe);
s32 Font_TextWidth(const char *text, s32 font);
void PolyFT4_DrawScaledCentered_Exe(s32 a0, s32 a1, s32 a2, s32 a3, s32 h, s32 u, s32 v, s32 clut, s32 tw,
                                    s32 th, s32 tpage, s32 scale, s32 flag, u32 *ot);

/* 80095F90 (860 B) Retail: the pause menu: RETRY and QUIT centred on x 256 (lines 0x6B, 0x7B), the chosen
 * one in palette RetryMenu_Palette[0], the other in [1]. With a pad reported connected, a translucent 88x32
 * panel (colour 0,A8,AF) behind them; without one, "CONTROLLER" / "REMOVED" in font 6 and the pad picture.
 * Retail quirk: the CONTROLLER line is centred with the width of the misspelt "CONTOROLLER" (and on 0x210). */
void RetryMenu_Draw(u8 choice)
{
    u32 pressed;
    s32 ok = Pad_ReadPressedCheckConnected(&pressed);
    s32 w;
    w = Font_TextWidth(Str_RETRY, 1);
    Font_DrawText(0x80, 0x80, 0x80, (s16)((0x200 - w) / 2), 0x6B, RetryMenu_Palette[choice ^ 1], 0, 1, Str_RETRY);
    w = Font_TextWidth(Str_QUIT, 1);
    Font_DrawText(0x80, 0x80, 0x80, (s16)((0x200 - w) / 2), 0x7B, RetryMenu_Palette[choice], 0, 1, Str_QUIT);
    if (ok == 0) {
        w = Font_TextWidth(Str_CONTOROLLER, 1);
        Font_DrawText(0x80, 0x80, 0x80, (s16)((0x210 - w) / 2), 0x8E, 6, 0, 1, Str_CONTROLLER);
        w = Font_TextWidth(Str_REMOVED, 1);
        Font_DrawText(0x80, 0x80, 0x80, (s16)((0x200 - w) / 2), 0x9A, 6, 0, 1, Str_REMOVED);
        PolyFT4_DrawScaledCentered_Exe(0, 0x14, 0x8F, 0x100, 0x87, g_HudSpriteBytes[0xE], (u8)(g_HudSpriteBytes[0xF] + 0xC0),
                                       (u16)(*(u16 *)(g_HudSpriteBytes + 0xD4) + 0x80), 0x58, 0x20,
                                       *(u16 *)(g_HudSpriteBytes + 0x16), 0x1F80, 1, g_OrderingTableTop + 1);
    } else {
        u32 *base = (u32 *)g_PrimNext;
        u32 *sprt = base + 2;
        u32 *ot;
        u16 tpage;
        u8 *b;
        g_PrimNext = (u8 *)(sprt + 5);
        SetSprt(sprt);
        tpage = *(u16 *)(g_HudSpriteBytes + 0x16);
        SetSemiTrans(sprt, 1);
        b = (u8 *)sprt;
        b[5] = 0xA8;
        b[6] = 0xAF;
        b[4] = 0;
        *(s16 *)(b + 8) = 0xD4;
        *(s16 *)(b + 0xA) = 0x68;
        b[0xC] = g_HudSpriteBytes[0xE];
        b[0xD] = g_HudSpriteBytes[0xF] + 0xC0;
        *(s16 *)(b + 0x10) = 0x58;
        *(s16 *)(b + 0x12) = 0x20;
        *(u16 *)(b + 0xE) = *(u16 *)(g_HudSpriteBytes + 0xD4) + 0x80;
        SetDrawTPage(base, 1, 1, tpage);
        ot = g_OrderingTableTop;
        sprt[0] = (sprt[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
        ot[1] = (ot[1] & 0xFF000000) | ((u32)sprt & 0xFFFFFF);
        base[0] = (base[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
        ot[1] = (ot[1] & 0xFF000000) | ((u32)base & 0xFFFFFF);
    }
}

void func_800962EC(void) {
}

extern u8 g_RouteTable[];            /* 800526AC: 17 stage bytes per route */
extern s8 g_RouteIndex;              /* 8005FB50 */
extern u8 g_RouteNode;               /* 8005FC7C */
extern s8 g_RouteNodeState[];        /* 8005FB78 */
extern u8 g_PlayerCommandMode[2];    /* 8005FBBC */
extern s8 Retail_SecretOf[];         /* 8009EC74: secret rival of a character */
extern u8 g_SideAnimCtrl[];
extern u8 *g_Actors[];
extern u8 g_SideAnim[] __attribute__((aligned(4)));
extern s32 g_MatchTimer;
extern s32 g_PlayerCharacter[2];
extern u8 g_PlayerCostume[2];
extern u8 g_PackedPlayer, D_8008A319;
extern void *g_SceneParam304, *g_SceneParam310, *g_SceneParam314;
extern u8 D_800DDF88[], D_800DDF98[], D_80155234[], D_8009F3C0[];
extern s16 g_StageId;
extern u8 *g_StageObject;
extern u8 g_StageMixLevel[];
extern s8 g_ContinueCount;
void Hud_ResetMatchState(void);
void Xa_Stop(void);
void Frame_ResetGraphics(void);
void Match_LoadSharedArchive(void *dst, void *work);
s32 Scene_LoadStep(s32 step);
void Camera_InitMatch(void);
void Actor_BindData(void *ctrl, void *actor);
void Chart_Load(s32 chart) __attribute__((noinline));
void Match_ResetState(void) __attribute__((noinline));
void LoopSfx_StartPair(void) __attribute__((noinline));

/* 800962F4 (944 B) Retail: 1P phase 0, prepare the match. Once (sub-step 0): the route node's stage (signed
 * byte) becomes the stage id and the rival's character, the rival takes the player's command mode; a node
 * state of 2+ swaps in the stage character's secret rival. The rival wears the other costume when it is the
 * player's character (12 counts as 5), else costume 0. Steps as VsMatch_LoadScene, except that step 0 stops
 * there (no fall-through to step 1) and step 3 also resets the continue count (-1). */
void Match_Prepare(void)
{
    if (g_FlowSubStep == 0) {
        s32 side = (s8)g_ActiveSide;
        s32 rival = (side + 1) & 1;
        s32 stage = (s8)g_RouteTable[g_RouteIndex * 17 + g_RouteNode];
        s32 c;
        g_StageId = stage;
        g_PlayerCharacter[rival] = stage;
        c = g_RouteNodeState[g_RouteNode];
        g_PlayerCommandMode[rival] = g_PlayerCommandMode[side];
        if (c >= 2)
            g_PlayerCharacter[rival] = Retail_SecretOf[stage];
        side = (s8)g_ActiveSide;
        c = g_PlayerCharacter[side];
        if (c == 12)
            c = 5;
        rival = (side + 1) & 1;
        if (c == g_PlayerCharacter[rival])
            g_PlayerCostume[rival] = (g_PlayerCostume[side] + 1) & 1;
        else
            g_PlayerCostume[rival] = 0;
        g_FlowSubStep = 1;
    }
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if ((s8)g_RetryRequested != 0) {
            g_FlowStep = 3;
            break;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        break;
    case 1: {
        s32 ch;
        Frame_ResetGraphics();
        Match_LoadSharedArchive(D_800DDF88, D_800DDF98);
        ch = g_PlayerCharacter[0];
        if (g_PlayerCostume[0] == 1)
            ch += 0x20;
        g_PackedPlayer = ch;
        ch = g_PlayerCharacter[1];
        if (g_PlayerCostume[1] == 1)
            ch += 0x20;
        D_8008A319 = ch;
        g_SceneParam314 = D_80155234;
        g_SceneParam310 = D_800DDF98;
        g_SceneParam304 = D_8009F3C0;
        g_SceneStage = *(u8 *)&g_StageId;
        Scene_LoadStep(0);
        g_FlowStep = 2;
    }
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        break;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        Camera_InitMatch();
        Actor_BindData(g_SideAnimCtrl, g_Actors[0]);
        Actor_BindData(g_SideAnimCtrl + 0x98, g_Actors[2]);
        Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[1]);
        Actor_BindData(g_SideAnimCtrl + 0xE4, g_Actors[3]);
        Chart_Load(*g_StageObject);
        *(s16 *)(g_SideAnim + 0x18) = 0x6A;
        *(s32 *)(g_SideAnim + 0x1C) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x20) = 0;
        *(s16 *)(g_SideAnim + 0x3C) = 0x6A;
        *(s32 *)(g_SideAnim + 0x40) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x44) = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_RetryRequested = 0;
        g_ContinueCount = -1;
        g_FlowPhase = 1;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        break;
    }
}

extern s8 g_ContinueCount;           /* 8005FC0C: -1 = countdown not started */
extern s32 g_ContinueTimer;          /* 801CC4D0 */
void Continue_DrawCountdown(s32 count);
void Continue_DrawGameOver(void);
void Hiro_PlayVoice(s32 side);
void Match_UpdateFrame(void);
s32 rand(void);

/* 800966A4 (552 B) Retail: the 1P match every frame; at step 8 (lost) the continue countdown. Sub-step 0:
 * Start retries (phase 2); otherwise each 60 frames, or any of the buttons 0xF0, counts down (sound 14 on a
 * change); at 0 -> sub-step 1 for 120 frames. The countdown draws, and per frame step rand() & 0x3F == 0
 * plays a Hiro voice. Sub-step 1: GAME OVER until the timer runs out or Start -> 2. Other: phase 2. */
void Match_Update(void)
{
    s32 i;
    Match_UpdateFrame();
    if (g_MatchMusicStarted == 0 || g_FlowStep != 8)
        return;
    if (g_ContinueCount < 0) {
        g_ContinueCount = 9;
        g_FlowSubStep = 0;
        g_ContinueTimer = 0x3C;
    }
    switch (g_FlowSubStep) {
    case 0: {
        u16 pressed = g_Pad[(s8)g_ActiveSide * 4 + 1];
        if (pressed & 0x800) {
            g_RetryRequested = 1;
            g_FlowPhase = 2;
        } else {
            s8 before;
            s32 t = g_ContinueTimer - g_FrameStep;
            g_ContinueTimer = t;
            before = g_ContinueCount;
            if (t <= 0 || (pressed & 0xF0)) {
                g_ContinueCount = before - 1;
                g_ContinueTimer = 0x3C;
            }
            if (g_ContinueCount <= 0) {
                g_FlowSubStep = 1;
                g_ContinueTimer = 0x78;
            }
            if (before != g_ContinueCount)
                Sfx_Play(0xE, -1, -1, -1);
        }
        Continue_DrawCountdown((u8)g_ContinueCount);
        for (i = 0; i < g_FrameStep; i++)
            if ((rand() & 0x3F) == 0)
                Hiro_PlayVoice((s8)g_ActiveSide);
        break;
    }
    case 1: {
        s32 t = g_ContinueTimer - g_FrameStep;
        g_ContinueTimer = t;
        if (t <= 0 || (g_Pad[(s8)g_ActiveSide * 4 + 1] & 0x800))
            g_FlowSubStep = 2;
        Continue_DrawGameOver();
        break;
    }
    default:
        g_FlowPhase = 2;
        break;
    }
}

extern s32 g_PlayerCharacter[];      /* per side */
extern s8 g_RouteIndex;
extern s8 D_8005FB81;
extern u8 Route_SecretCharacterByRoute[];
extern u8 g_SaveDanceViewFlags[12];  /* 8004F66F = save block +0x1F */

/* 800968CC (396 B) Retail: record a cleared 1P campaign in the save block: the character's flag
 * (+0x1F + character), the route's flag (+0x31 + route), character 5 -> +0x19, character 10 -> +0x1B, a
 * D_8005FB81 of 2 or more -> the route's secret character (+0xD + id); six or more of the twelve flags at
 * 8004F66F -> +0x18, eleven or more -> +0x17. Returns 1 when anything was newly set (the secret character
 * counts as new whenever it is written). */
s32 Campaign_RecordClearUnlocks(void)
{
    s32 changed = 0;
    s32 ch = g_PlayerCharacter[(s8)g_ActiveSide];
    s32 i, n;
    if (D_8004F650[0x1F + ch] == 0) {
        D_8004F650[0x1F + ch] = 1;
        changed = 1;
    }
    if (D_8004F650[0x31 + g_RouteIndex] == 0) {
        D_8004F650[0x31 + g_RouteIndex] = 1;
        changed = 1;
    }
    if (ch == 5) {
        if (D_8004F650[0x19] == 0) {
            D_8004F650[0x19] = 1;
            changed = 1;
        }
    } else if (ch == 10) {
        if (D_8004F650[0x1B] == 0) {
            D_8004F650[0x1B] = 1;
            changed = 1;
        }
    }
    if (D_8005FB81 >= 2) {
        changed = 1;
        D_8004F650[Route_SecretCharacterByRoute[g_RouteIndex] + 0xD] = 1;
    }
    n = 0;
    for (i = 0; i < 12; i++)
        if (g_SaveDanceViewFlags[i] != 0)
            n++;
    if (n >= 6 && D_8004F650[0x18] == 0) {
        D_8004F650[0x18] = 1;
        changed = 1;
    }
    if (n >= 11 && D_8004F650[0x17] == 0) {
        D_8004F650[0x17] = 1;
        changed = 1;
    }
    return changed;
}

/* 80096A58 (60 B) Retail: stop all SFX, mix level 0, close the sound banks from 2, mark the stop. */
void Match_StopAudio(void)
{
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
}

extern s32 D_80060A40, D_80060A44;
extern u8 D_80060A48;
extern u8 g_RouteBranchFlagA;
extern u8 g_FeverMode;
extern u8 g_PlayerCommandMode[];     /* byte +2: set when the stage ended without Fever */
extern u8 g_RouteNode;
extern s8 g_RouteNodeState[];        /* read signed (lb) by GameFlow_Update; stored here */
extern u8 g_RouteBranchTaken[];
extern u8 Route_BranchTable[];       /* three 8-byte rows: node, next (normal), next (branch), slot, value, value */
extern u8 g_CpuLevel;
extern u8 g_StagesCleared;
extern u32 g_SaveScoreThreshold;
void Match_ReplayReset(void);

/* 80096A94 (880 B) Retail: end of a 1P match. A challenger match goes back to the VS select (state 33 ->
 * mode 2, state 16, game type VS). A win adds the score, notes a negative lamp-match count (branch flag A)
 * and a stage without Fever (+2 of g_PlayerCommandMode); route nodes 7, 12 and 16 are the final stage:
 * record the clear and go to state 32 (state 33 -> mode 3, state 26 queued at 80060A40..48). Otherwise the
 * CPU level rises by 10, one more stage is cleared and the route advances: a branch row for the node picks
 * its branch target when flag A is set or the no-Fever flag is clear, else its normal target (both flags
 * then clear); without a row the node simply increments. Node 9 with the route cleared but its secret
 * character still locked gets state 2 (the secret stage), else the new node's state is 1. A loss with the
 * retry flag replays; otherwise the score is added and the game ends (state 33 -> mode 4, then state 30
 * when the total passes the save's score threshold, unsigned, else state 6). */
void GameFlow_FinishMatch(void)
{
    s32 side;
    Frame_EndCleanup();
    g_FlowStep = 0;
    g_FlowSubStep = 0;
    g_FlowPhase = 0;
    if (g_ChallengerFlag != 0) {
        Match_StopAudio();
        g_GlobalState = 0x21;
        g_NextOverlayMode = 2;
        g_NextState = 0x10;
        g_GameType = 2;
        return;
    }
    side = (s8)g_ActiveSide;
    if (g_MatchWinner == side + 1) {
        s32 i, advanced;
        u8 flagA, flagB;
        u8 *row;
        g_TotalScore += g_Score[side];
        if ((s8)g_LampMatchPlayers < 0)
            g_RouteBranchFlagA = 1;
        if (g_FeverMode == 0)
            g_PlayerCommandMode[2] = 1;
        Match_StopAudio();
        if (g_RouteNode == 7 || g_RouteNode == 12 || g_RouteNode == 16) {
            Campaign_RecordClearUnlocks();
            g_GlobalState = 0x20;
            D_80060A40 = 0x21;
            D_80060A48 = 3;
            g_FlowPhase = 0;
            D_80060A44 = 0x1A;
            return;
        }
        advanced = 0;
        flagA = g_RouteBranchFlagA;
        flagB = g_PlayerCommandMode[2];
        g_CpuLevel += 10;
        g_StagesCleared += 1;
        for (i = 0, row = Route_BranchTable; i < 3; i++, row += 8) {
            if (g_RouteNode == row[0]) {
                if (flagA != 0 || flagB == 0) {
                    g_RouteNode = row[2];
                    g_RouteBranchTaken[row[3]] = row[5];
                } else {
                    g_RouteNode = row[1];
                    g_RouteBranchTaken[row[3]] = row[4];
                }
                flagA = 0;
                flagB = 0;
                advanced = 1;
                break;
            }
        }
        g_PlayerCommandMode[2] = flagB;
        g_RouteBranchFlagA = flagA;
        if (!advanced)
            g_RouteNode++;
        if (g_RouteNode == 9) {
            s32 route = g_RouteIndex;
            if (D_8004F650[0x31 + route] != 0 &&
                D_8004F650[Route_SecretCharacterByRoute[route] + 0xD] == 0) {
                g_RouteNodeState[9] = 2;
                return;
            }
        }
        g_RouteNodeState[g_RouteNode] = 1;
        return;
    }
    if ((s8)g_RetryRequested != 0) {
        Sfx_StopAll();
        Match_ReplayReset();
        return;
    }
    Match_StopAudio();
    g_GlobalState = 0x21;
    g_NextOverlayMode = 4;
    g_TotalScore += g_Score[(s8)g_ActiveSide];
    g_NextState = (g_SaveScoreThreshold < (u32)g_TotalScore) ? 0x1E : 6;
}

extern u8 *g_StageObject;
extern s16 g_SinTable[];             /* 4096 entries, 4096 = 1.0 */
void Xa_Update(s32 waitStart);
void Sound_UpdateVoiceSlots(void);
void Frame_Begin(void);
void Match_Prepare(void);
void Match_Update(void);
void LoopSfx_UpdateFade(void);
void Pause_CheckOpen(void);
void SetTile(void *p);
/* no sibling calls: one shared epilogue keeps the C inside the retail 1208 bytes (pinned) */
void GameFlow_Update(void) __attribute__((optimize("no-optimize-sibling-calls")));

/* 80096E04 (1208 B) Retail: state 15, the 1P match driver. Every frame: XA, voice slots, frame start, the
 * loop-sound envelope; then phase 0 prepares the match, 2 finishes it, 1 runs it. While running: with stage
 * skip unlocked, holding Select (+0 bit 0) and pressing Start on the active pad before step 4 (not paused)
 * wins the stage outright (branch flag A set). A challenger (Start on the other pad before step 4, not
 * paused, not on stage object 11) fades XA and counts g_ChallengerFlag up by the frame step: the screen
 * brightens to white (255 * n / 90, at most 255) under the challenger text, whose brightness follows
 * sin(n * 2048 / 90) (at most 0x80); at 96 the match ends (phase 2). Otherwise Start opens the pause menu
 * before step 4, and on the result steps (6 after two sub-steps, or 7) Start ends the match. */
void GameFlow_Update(void)
{
    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
    switch (g_FlowPhase) {
    case 0:
        Match_Prepare();
        return;
    case 2:
        GameFlow_FinishMatch();
        return;
    case 1:
        break;
    default:
        return;
    }
    Match_Update();
    if (g_StageSkipEnabled != 0) {
        if (g_ChallengerFlag != 0)
            goto challenger;
        if (g_PauseActive == 0 && g_FlowStep < 4) {
            u16 *pad = &g_Pad[(s8)g_ActiveSide * 4];
            if ((pad[0] & 1) && (pad[1] & 0x800)) {
                g_MatchWinner = g_ActiveSide + 1;
                g_FlowPhase = 2;
                g_RouteBranchFlagA = 1;
                return;
            }
        }
    }
    if (g_ChallengerFlag == 0)
        goto normal;
challenger: {
        s32 bright = (g_ChallengerFlag * 255) / 90;
        s32 text;
        u32 *base, *tile, *ot;
        u8 *b;
        const char *str;
        if (bright >= 0x100)
            bright = 0xFF;
        base = (u32 *)g_PrimNext;
        tile = base + 2;
        g_PrimNext = (u8 *)(tile + 4);
        SetDrawTPage(base, 1, 1, 0x40);
        SetTile(tile);
        SetSemiTrans(tile, 1);
        b = (u8 *)tile;
        *(s16 *)(b + 0xC) = 0x200;
        b[6] = bright;
        b[5] = bright;
        b[4] = bright;
        *(s16 *)(b + 0xE) = 0xF0;
        *(s16 *)(b + 8) = 0;
        *(s16 *)(b + 0xA) = 0;
        ot = g_OrderingTableTop;
        tile[0] = (tile[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
        ot[1] = (ot[1] & 0xFF000000) | ((u32)tile & 0xFFFFFF);
        base[0] = (base[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
        ot[1] = (ot[1] & 0xFF000000) | ((u32)base & 0xFFFFFF);
        text = (g_SinTable[((g_ChallengerFlag << 11) / 90) & 0xFFF] * 192) / 4096;
        if (text > 0x80)
            text = 0x80;
        str = (const char *)g_ChallengerTextSets[g_TextSetIndex][1];
        Font_DrawText((u8)text, (u8)text, (u8)text, (s16)((0x200 - Font_TextWidth(str, 1)) / 2), 0x64, 0x10, 2, 1,
                      str);
        g_ChallengerFlag = (u8)g_ChallengerFlag + (u8)g_FrameStep;
        if (g_ChallengerFlag >= 0x60)
            g_FlowPhase = 2;
        goto pause;
    }
normal:
    if (g_FlowStep >= 4)
        goto result;
    if (g_PauseActive == 0 && g_StageObject[0] != 0xB && (g_Pad[(s8)(g_ActiveSide ^ 1) * 4 + 1] & 0x800)) {
        g_ChallengerFlag = 1;
        Xa_RequestFade(0x43);
    }
pause:
    if (g_FlowStep < 4 && g_ChallengerFlag == 0)
        Pause_CheckOpen();
result:
    if ((g_FlowStep == 6 && g_FlowSubStep >= 2) || g_FlowStep == 7) {
        if (g_Pad[(s8)g_ActiveSide * 4 + 1] & 0x800)
            g_FlowPhase = 2;
    }
}

/* 800972BC (200 B) Retail: state 14, 1P story init. Stage skip stays enabled only when all eighteen
 * unlock bytes of the save block (+0x1F..+0x30) are set. */
void GameFlow_Init(void)
{
    u32 i = 0;
    g_GameType = 1;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_ChallengerFlag = 0;
    g_RetryRequested = 0;
    g_StageSkipEnabled = 1;
    do {
        if (D_8004F650[0x1F + i] == 0) {
            g_StageSkipEnabled = 0;
            break;
        }
        i++;
    } while (i < 0x12);
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_FlowSubStep = 0;
    g_GlobalState = 0xF;
}

/* 80097384 (248 B) Retail: the pressed buttons of the active side (VS: both sides ORed) into *pressed;
 * returns 1 when the pad(s) report status ok (low byte 0) and a digital/analog type (high nibble 4 or 7). */
s32 Pad_ReadPressedCheckConnected(u32 *pressed)
{
    s32 ok = 0;
    if (g_GameType == 2) {
        u32 st0, st1;
        *pressed = g_Pad[1] | g_Pad[5];
        st0 = g_PadStatus[0];
        if ((st0 & 0xFF) == 0) {
            st1 = g_PadStatus[1];
            if ((st1 & 0xFF) == 0 && ((st0 >> 12) == 4 || (st0 >> 12) == 7) &&
                ((st1 >> 12) == 4 || (st1 >> 12) == 7))
                ok = 1;
        }
    } else {
        u32 st;
        *pressed = g_Pad[(s8)g_ActiveSide * 4 + 1];
        st = g_PadStatus[(s8)g_ActiveSide];
        if ((st & 0xFF) == 0 && ((st >> 12) == 4 || (st >> 12) == 7))
            ok = 1;
    }
    return ok;
}

/* 8009747C (176 B) Retail: open the pause menu on Start, or when the pad read does not report a
 * connected pad (return value other than 1): XA fades over 60 frames, all SFX stop, the pause sound plays,
 * the beat tick counters reset. */
void Pause_CheckOpen(void)
{
    u32 pressed;
    if (g_PauseActive == 0) {
        s32 r = Pad_ReadPressedCheckConnected(&pressed);
        if ((pressed & 0x800) || r != 1) {
            Xa_RequestFade(0x3C);
            Sfx_StopAll();
            Sfx_Play(0x10B, -1, -1, -1);
            g_BeatTick = 0;
            g_BeatAheadTick = 0;
            g_JudgeTick = 0;
            g_BarTick = 0;
            g_FlowSubStep = 0;
            g_PauseActive = 1;
            g_PauseChoice = 0;
        }
    }
}


/* 8009752C (384 B) Retail: the pause menu. Up (0x1000) picks RETRY (0), down (0x4000) QUIT (1), both
 * together nothing; a change plays sound 0x18 and restarts the sub-step counter. Circle/Start (0x840):
 * RETRY replays the match (retry flag), QUIT leaves for the title menu (state 33 -> mode 4, state 6). */
void Pause_UpdateMenu(void)
{
    u32 pressed;
    s8 prev;
    g_FlowSubStep += g_FrameStep;
    Pad_ReadPressedCheckConnected(&pressed);
    prev = (s8)g_PauseChoice;
    if ((pressed & 0x5000) != 0x5000) {
        if (pressed & 0x1000)
            g_PauseChoice = 0;
        else if (pressed & 0x4000)
            g_PauseChoice = 1;
    }
    if (prev != (s8)g_PauseChoice) {
        Sfx_Play(0x18, -1, -1, -1);
        g_FlowSubStep = 0;
    }
    RetryMenu_Draw(g_PauseChoice);
    if (pressed & 0x840) {
        Frame_EndCleanup();
        if ((s8)g_PauseChoice == 0) {
            Sfx_StopAll();
            Sfx_Play(0x17, -1, -1, -1);
            g_RetryRequested = 1;
            Match_ReplayReset();
        } else {
            Sound_CloseBanksFrom(2);
            Sfx_Play(0x17, -1, -1, -1);
            g_UnknownE6B4 = 1;
            Sound_SetMixLevel(0, 0);
            g_GlobalState = 0x21;
            g_NextOverlayMode = 4;
            g_NextState = 6;
        }
        g_FlowPhase = 0;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
    }
}

/* 800976AC (40 B) Retail: vibrate the pad of the dancer's port (actor byte +5) for 8 frames. */
void Dancer_StartVibration(u8 *actor)
{
    Pad_SetVibration(1, actor[5], 8);
}

void func_800976D4(void) {
}

void func_800976DC(void) {
}

/* 800976E4 (148 B) Retail: reset the loop-sound envelope (mode -1) and start the two loop sounds
 * (slot 15 id 12, slot 16 id 13 at the current volume). */
void LoopSfx_StartPair(void)
{
    g_LoopSfxFadeEnd = 0;
    g_LoopSfxFadeStart = 0;
    g_LoopSfxFadeTarget = 0;
    g_LoopSfxFadeMode = -1;
    g_LoopSfxVolume = 0;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = 0;
    Sfx_PlayInSlot(15, 12, 0, 0, -1);
    Sfx_PlayInSlot(16, 13, 0, g_LoopSfxVolume, -1);
}

/* 80097778 (60 B) Retail: loop-sound envelope mode 0 (swell to target, then to end). */
void LoopSfx_FadeSwell(s16 duration, u8 target, u8 end)
{
    g_LoopSfxFadeMode = 0;
    g_LoopSfxFadeTarget = target;
    g_LoopSfxFadeEnd = end;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart = g_LoopSfxVolume;
}

/* 800977B4 (64 B) Retail: loop-sound envelope mode 1 (fade up to target). */
void LoopSfx_FadeUp(s16 duration, u8 target)
{
    g_LoopSfxFadeMode = 1;
    g_LoopSfxFadeTarget = target;
    g_LoopSfxFadeEnd = 0;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart = g_LoopSfxVolume;
}

/* 800977F4 (64 B) Retail: loop-sound envelope mode 2 (fade down to target). */
void LoopSfx_FadeDown(s16 duration, u8 target)
{
    g_LoopSfxFadeMode = 2;
    g_LoopSfxFadeTarget = target;
    g_LoopSfxFadeEnd = 0;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart = g_LoopSfxVolume;
}

void Sfx_SetSlotVolume(s32 slot, s32 left, s32 right);

/* 80097834 (632 B) Retail: one frame of the loop-sound envelope (mode -1 = idle). Past the duration the
 * envelope ends. Mode 1 rises start -> target while below the target; mode 2 falls start -> end while above
 * the target; mode 0 rises start -> target over the first half (only while below the target), then falls
 * target -> end over the second. Progress is (t << 12) / span, the volume k * delta / 4096 (signed) plus
 * the base, sent to slot 15 (left) and slot 16 (right). Division by a zero span traps as in retail. */
void LoopSfx_UpdateFade(void)
{
    s16 mode = g_LoopSfxFadeMode;
    s32 t, d, k, vol, base;
    if (mode == -1)
        return;
    t = (s16)(g_LoopSfxFadeElapsed + 1);
    g_LoopSfxFadeElapsed = t;
    d = g_LoopSfxFadeDuration;
    if (d < t) {
        g_LoopSfxFadeMode = -1;
        return;
    }
    if (mode == 1) {
        if (!(g_LoopSfxVolume < g_LoopSfxFadeTarget)) {
            g_LoopSfxFadeMode = -1;
            return;
        }
        k = (t << 12) / d;
        base = g_LoopSfxFadeStart;
        vol = (k * (g_LoopSfxFadeTarget - base)) / 4096 + base;
    } else if (mode == 0) {
        s32 half = d / 2;
        if (t < half) {
            if (!(g_LoopSfxVolume < g_LoopSfxFadeTarget))
                return;
            k = (t << 12) / half;
            base = g_LoopSfxFadeStart;
            vol = (k * (g_LoopSfxFadeTarget - base)) / 4096 + base;
        } else {
            k = ((t - half) << 12) / half;
            base = g_LoopSfxFadeEnd;
            vol = ((0x1000 - k) * (g_LoopSfxFadeTarget - base)) / 4096 + base;
        }
    } else if (mode == 2) {
        if (!(g_LoopSfxFadeTarget < g_LoopSfxVolume)) {
            g_LoopSfxFadeMode = -1;
            return;
        }
        k = (t << 12) / d;
        base = g_LoopSfxFadeEnd;
        vol = ((0x1000 - k) * (g_LoopSfxFadeStart - base)) / 4096 + base;
    } else {
        return;
    }
    Sfx_SetSlotVolume(15, (s16)vol, 0);
    Sfx_SetSlotVolume(16, 0, (s16)vol);
    g_LoopSfxVolume = vol;
}

/* 80097AAC (104 B) Retail: play the queued sound in slot 14 on a beat with index % 4 == 2. */
void Sfx_PlayQueuedOnBeat(void)
{
    if ((u16)g_QueuedBeatSound != 0xFFFF && ((u16)g_BeatIndex & 3) == 2) {
        Sfx_PlayInSlot(14, (u16)g_QueuedBeatSound, -1, -1, -1);
        g_QueuedBeatSound = -1;
    }
}

extern u8 *g_Actors[];               /* 8-byte record per side: +0 actor pointer */
extern u8 *g_StageObject;
extern u8 D_801E53C7;
extern s8 g_HypeVoiceDone;
extern u8 g_TurnOwner;
s32 rand(void);

/* 80097B14 (300 B) Retail: Hiro's (actor byte +4 == 8) voice line for a side. On stage object 6 with
 * D_801E53C7 set and the hype voice not yet done, and elsewhere: the side's own turn (turn owner = other
 * side + 1) plays 0x180C/0x180D, otherwise one of 0x1806..0x180B; else 0x180E/0x180F. Signed rand() %. */
void Hiro_PlayVoice(s32 side)
{
    s32 id;
    if (g_Actors[side * 2][4] != 8)
        return;
    if (g_StageObject[0] == 6 && (D_801E53C7 == 0 || g_HypeVoiceDone != 0))
        id = rand() % 2 + 0x180E;
    else if (g_TurnOwner == (side ^ 1) + 1)
        id = rand() % 2 + 0x180C;
    else
        id = rand() % 6 + 0x1806;
    Sfx_Play(id & 0xFFFF, -1, -1, -1);
}

/* 80097C40 (88 B) Retail: the gauge marks in bar ticks around the judged beat. The offset and the bar
 * length are read as bytes (lbu), as retail does. */
void TimingGauge_BuildTimes(void)
{
    u8 at = *(u8 *)&g_BarJudgeOffset;
    u8 good = g_JudgeWindowGood, perfect = g_JudgeWindowPerfect;
    g_GaugeTime[0] = 0;
    g_GaugeTime[1] = at - good;
    g_GaugeTime[2] = at - perfect;
    g_GaugeTime[3] = at;
    g_GaugeTime[4] = at + perfect;
    g_GaugeTime[5] = at + good;
    g_GaugeTime[6] = *(u8 *)&g_BarFrames;
}

/* 80097C98 (112 B) Retail: mark i in pixels = (width * time[i] + time[3]/2) / time[3] (signed div). */
void TimingGauge_ScaleToPixels(s32 width)
{
    s32 span = g_GaugeTime[3];
    u32 half = (u32)span >> 1;
    u32 i;
    for (i = 0; i < 7; i++)
        g_GaugeX[i] = (s32)(width * g_GaugeTime[i] + half) / span;
}

/* 80097D08 (152 B) Retail: interpolate a bar tick to a gauge x between the marks; past the last mark,
 * the last mark's x. */
s32 TimingGauge_TimeToX(s32 t)
{
    s32 i;
    for (i = 1; i < 7; i++) {
        s32 hi = g_GaugeTime[i];
        if (t < hi) {
            s32 lo = g_GaugeTime[i - 1], x0 = g_GaugeX[i - 1];
            s32 span = hi - lo;
            return x0 + ((t - lo) * (g_GaugeX[i] - x0) + (span >> 1)) / span;
        }
    }
    return g_GaugeX[6];
}

extern u16 D_80055FE2;               /* HUD texture page */
extern s16 g_FramesSinceAheadBeat;
extern u8 g_CommandsStarted;

/* 80097DA0 (608 B) Retail: the command frame, seven semi-transparent 28x17 sprites from x (a 1-pixel gap
 * before the last). Pieces 1..4 and 5 use other texture cells than 0 and 6. Within 5 frames of a
 * look-ahead beat (once commands run), the cluts shift one row up: the last piece's on beat 0 of 4, the
 * others' on the other beats. Each sprite and its DR_TPAGE go into ordering table slot 3. */
void Hud_DrawCommandFrame(s32 x, s32 y)
{
    s32 shiftLast = 0, shiftOther = 0;
    u32 phase = g_BeatAheadIndex & 3;
    u16 tpage = D_80055FE2;
    s32 px = x;
    s32 clutLast, clutOther;
    s32 i;
    __asm__ volatile("" : : "m"(y));   /* retail spills y to its argument home slot */
    if (g_CommandsStarted != 0 && g_FramesSinceAheadBeat < 5) {
        if (phase == 0)
            shiftLast = -1;
        else
            shiftOther = -1;
    }
    clutLast = (shiftLast + 5) << 6;
    clutOther = (shiftOther + 3) << 6;
    for (i = 0; i < 7; i++) {
        u16 clut;
        u8 u, v, u0, v0;
        u32 *base, *sprt, *ot;
        if (i == 6) {
            clut = *(u16 *)(g_HudSpriteBytes + 0xA4) + clutLast;
            px++;
        } else {
            clut = *(u16 *)(g_HudSpriteBytes + 0xA4) + clutOther;
        }
        u0 = g_HudSpriteBytes[0xE];
        v0 = g_HudSpriteBytes[0xF];
        u = u0 + 0x96;
        v = v0 + 0x4D;
        if ((u32)(i - 1) < 4) {
            u = u0 + 0x88;
            v = v0 + 0x70;
        } else if (i == 5) {
            u = u0 + 0xA8;
            v = v0 + 0x70;
        }
        base = (u32 *)g_PrimNext;
        sprt = base + 2;
        g_PrimNext = (u8 *)(sprt + 5);
        SetSprt(sprt);
        SetSemiTrans(sprt, 1);
        ((u8 *)sprt)[4] = 0x7F;
        ((u8 *)sprt)[5] = 0x7F;
        ((u8 *)sprt)[6] = 0x7F;
        *(s16 *)((u8 *)sprt + 8) = px;
        ((u8 *)sprt)[0xC] = u;
        ((u8 *)sprt)[0xD] = v;
        *(u16 *)((u8 *)sprt + 0xE) = clut;
        *(s16 *)((u8 *)sprt + 0x12) = 0x11;
        *(s16 *)((u8 *)sprt + 0xA) = y;
        *(s16 *)((u8 *)sprt + 0x10) = 0x1C;
        SetDrawTPage(base, 1, 1, tpage);
        px += 0x1C;
        ot = g_OrderingTableTop;
        sprt[0] = (sprt[0] & 0xFF000000) | (ot[3] & 0xFFFFFF);
        ot[3] = (ot[3] & 0xFF000000) | ((u32)sprt & 0xFFFFFF);
        base[0] = (base[0] & 0xFF000000) | (ot[3] & 0xFFFFFF);
        ot[3] = (ot[3] & 0xFF000000) | ((u32)base & 0xFFFFFF);
    }
}

extern u8 g_SectionTurn;
extern s16 g_FramesSinceBar;
extern u8 g_SideAnim[] __attribute__((aligned(4)));   /* 0x24-byte record per side: +8 input tick (s16), +0xA its gauge x */
extern u8 TimingGauge_ColorTimeMarker[], TimingGauge_ColorInputMarker[];
extern u8 TimingGauge_ColorWindow[], TimingGauge_ColorWindowFlash[];
void Tile_AddRect(s16 *rect, u8 *color, u32 *ot);

/* 80098000 (468 B) Retail: the practice timing gauge at (x, y). In Practice past beat 0 on a section turn:
 * the time marker (2x3) at the bar tick's x. Once commands run: the side's input marker (2x3); a fresh
 * input tick (>= 0) is converted and cached at +0xA, else the cached x is used (unsigned < 197). Then the
 * judge window from mark 1 to mark 5 (3 high), flashing when flash > 0. All into ordering table slot 3. */
void TimingGauge_Draw(s32 x, s32 y, s32 side, s32 flash)
{
    s16 rect[4];
    if (g_GameType == 3 && g_BeatIndex > 0 && g_SectionTurn != 0) {
        s32 px = TimingGauge_TimeToX(g_FramesSinceBar);
        if (px < 0xC5) {
            rect[0] = x + px;
            rect[1] = y;
            rect[2] = 2;
            rect[3] = 3;
            Tile_AddRect(rect, TimingGauge_ColorTimeMarker, g_OrderingTableTop + 3);
        }
    }
    if (g_CommandsStarted != 0) {
        u8 *sa = g_SideAnim + side * 0x24;
        s32 px;
        if (*(s16 *)(sa + 8) >= 0) {
            px = TimingGauge_TimeToX(*(s16 *)(sa + 8));
            *(s16 *)(sa + 0xA) = px;
        } else {
            px = *(s16 *)(sa + 0xA);
        }
        if ((u32)px < 0xC5) {
            rect[0] = x + px;
            rect[1] = y;
            rect[2] = 2;
            rect[3] = 3;
            Tile_AddRect(rect, TimingGauge_ColorInputMarker, g_OrderingTableTop + 3);
        }
    }
    rect[1] = y;
    rect[3] = 3;
    rect[0] = g_GaugeX[1] + x;
    rect[2] = g_GaugeX[5] - g_GaugeX[1] + 1;
    Tile_AddRect(rect, flash > 0 ? TimingGauge_ColorWindowFlash : TimingGauge_ColorWindow, g_OrderingTableTop + 3);
}

extern u8 TimingGauge_ColorBase[];

/* 800981D4 (1084 B) Retail: one side's command row: the zero-terminated button list drawn right to left
 * from x + 0xAD (30 px for the first step, 28 after), 21x13 sprites at y + 2. Shade: 0 when the side's
 * progress (+0x10, signed) is negative, else 0x80 for buttons not yet reached (progress < count - i) and the
 * first, 0x40 for those done. Then the command frame; in Practice the timing gauge below it (flash held 60
 * frames, +0xF, while +0xE is set and commands run) and its 188x3 base. Retail quirks kept: the X and Square
 * (0x80/0x10) glyphs use absolute texture u/v, and an unknown button reuses the previous button's u/v
 * (on the first button the caller's registers: here 0). Retail spills all four arguments to their home slots. */
void Hud_DrawCommandRow(s32 x, s32 y, u16 *buttons, s32 side)
{
    s32 n = 0, i, px, u = 0, v = 0;
    __asm__ volatile("" : : "m"(x), "m"(y), "m"(buttons), "m"(side));   /* the retail home-slot spills */
    while (buttons[n] != 0)
        n++;
    px = x + 0xAD;
    for (i = 0; i < n; i++) {
        u32 clut = *(u16 *)(g_HudSpriteBytes + 0xA4);
        s32 row = 0, shade, du;
        u8 u0 = g_HudSpriteBytes[0xE], v0 = g_HudSpriteBytes[0xF];
        s8 progress;
        u32 *base, *sprt, *ot;
        u16 tpage;
        u8 *b;
        switch (buttons[i]) {
        case 0x80:
            u = 0xCC;
            goto face;
        case 0x10:
            u = 0xB6;
        face:
            v = 0x4D;
            clut = *(u16 *)(g_HudSpriteBytes + 0xD4);
            row = 0xE;
            break;
        case 0x20:
            u = u0 + 0xD8;
            v = v0 + 0x40;
            break;
        case 0x40:
            u = u0 + 0x80;
            v = v0 + 0x4D;
            break;
        case 0x1000:
            du = 0xAC;
            goto dpad;
        case 0x2000:
            row = 3;
            du = 0x80;
            goto dpad;
        case 0x4000:
            row = 1;
            du = 0xC2;
            goto dpad;
        case 0x8000:
            row = 2;
            du = 0x96;
        dpad:
            clut = *(u16 *)(g_HudSpriteBytes + 0x1C4);
            u = u0 + du;
            v = v0 + 0x40;
            break;
        }
        progress = (s8)g_SideAnim[side * 0x24 + 0x10];
        if (progress < 0)
            shade = 0;
        else if (progress < n - i || i <= 0)
            shade = 0x80;
        else
            shade = 0x40;
        base = (u32 *)g_PrimNext;
        sprt = base + 2;
        g_PrimNext = (u8 *)(sprt + 5);
        SetSprt(sprt);
        tpage = *(u16 *)(g_HudSpriteBytes + 0x16);
        b = (u8 *)sprt;
        b[4] = shade;
        b[5] = shade;
        b[6] = shade;
        *(s16 *)(b + 8) = px;
        b[0xC] = u;
        b[0xD] = v;
        *(s16 *)(b + 0xA) = y + 2;
        *(s16 *)(b + 0x10) = 0x15;
        *(u16 *)(b + 0xE) = clut + (row << 6);
        *(s16 *)(b + 0x12) = 0xD;
        SetDrawTPage(base, 1, 1, tpage);
        ot = g_OrderingTableTop;
        sprt[0] = (sprt[0] & 0xFF000000) | (ot[3] & 0xFFFFFF);
        ot[3] = (ot[3] & 0xFF000000) | ((u32)sprt & 0xFFFFFF);
        base[0] = (base[0] & 0xFF000000) | (ot[3] & 0xFFFFFF);
        ot[3] = (ot[3] & 0xFF000000) | ((u32)base & 0xFFFFFF);
        px -= (i == 0) ? 0x1E : 0x1C;
    }
    Hud_DrawCommandFrame(x, y);
    if (g_GameType == 3) {
        u8 *sa = g_SideAnim + side * 0x24;
        s16 rect[4];
        if (sa[0xE] != 0 && g_CommandsStarted != 0)
            sa[0xF] = 0x3C;
        TimingGauge_Draw(x + 2, y + 0x13, side, (s8)sa[0xF]);
        rect[0] = x;
        rect[1] = y + 0x13;
        rect[2] = 0xBC;
        rect[3] = 3;
        Tile_AddRect(rect, TimingGauge_ColorBase, g_OrderingTableTop + 3);
    }
}

/* 80098610 (152 B) Retail: a DR_TPAGE (dither, draw on display, texture page 0) linked into ordering
 * table slot 3 of the top table. */
void Hud_AddResetDrawMode(void)
{
    u32 *p = (u32 *)g_PrimNext;
    u32 *ot;
    g_PrimNext = (u8 *)p + 8;
    SetDrawTPage(p, 1, 1, GetTPage(0, 0, 0, 0));
    ot = g_OrderingTableTop;
    p[0] = (p[0] & 0xFF000000) | (ot[3] & 0xFFFFFF);
    ot[3] = (ot[3] & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

/* 800986A8 (152 B) Retail: tier = number of thresholds (scaled by the chart's scoring beats / 256,
 * signed) the score reaches, compared unsigned; stored in the side record +0x1C. */
void Score_UpdateTier(s32 side)
{
    u32 score = g_Score[side];
    u32 tier = 0;
    while (tier < 4 && !(score < (u32)((g_ScoreTierThresholds[tier] * g_ChartScoringBeats) / 256)))
        tier++;
    *(s16 *)(g_MatchSide + side * 0x32 + 0x1C) = tier;
}

/* 80098740 (244 B) Retail: after 120 frames (sub-step counter) the match counts as started; start the
 * stage's XA track, then wait for the stream to pass the start snapshot (unsigned) -> match step 1. */
void Match_StartMusic(void)
{
    s16 playing;
    s32 n = g_FlowSubStep + g_FrameStep;
    g_FlowSubStep = n;
    if (!(n < 0x78) && g_MatchMusicStarted == 0) {
        g_MatchMusicStarted = 1;
        g_UnknownE6CC = 2;
    }
    playing = g_XaTrackPlaying;
    g_XaClock = 0;
    if (playing == -1) {
        u8 stage = g_SceneStage;
        Xa_ApplyTrackVolume(stage);
        Xa_Play(stage, 0);
        g_XaStartSnapshot = g_XaStartPos;
    } else if (g_XaStartSnapshot < g_XaCurPos) {
        g_XaWaitStart = 0;
        g_MatchMusicStarted = 1;
        g_FlowStep = 1;
        g_UnknownE6CC = 2;
    }
}

/* 80098834 (48 B) Retail: match step 1 -> 2 once the XA clock reaches the chart's first beat frame. */
void Match_WaitIntroTime(void)
{
    if (!(g_XaClock < g_ChartFirstBeatFrame))
        g_FlowStep = 2;
}

/* 80098864 (48 B) Retail: match step 2 -> 3 once the look-ahead beat index reaches the intro beats. */
void Match_WaitBeatIndex(void)
{
    if (!(g_BeatAheadIndex < g_ChartIntroBeats))
        g_FlowStep = 3;
}

/* 80098894 (56 B) Retail: past the chart's last beat: step 4, sub-step 0. */
void Match_WaitBeatPassed(void)
{
    if (g_ChartTotalBeats < g_BeatIndex) {
        g_FlowSubStep = 0;
        g_FlowStep = 4;
    }
}

extern u8 g_MatchEndReady[2];        /* 801CC4D8: per side, its result animation may start */
extern u8 g_WinPoseCount[];          /* 80052B5C: win poses by character kind */
extern s16 g_ResultClip[2];          /* 801CC4F8 */
extern u8 MatchEnd_WinnerPoseFlags[];  /* 8009ED24: [winner - 1][side] */
extern s8 g_Stage11Side;             /* 801EA08C */
extern u16 g_WinnerVoiceId[];        /* 8005279C: by character */
extern u16 D_8006EF58;               /* voice slot 14 id (g_SoundSlots + 0x70), 0xFFFF = free */
extern u8 g_SideAnimCtrl[];
extern u8 g_FeverMode;
s32 Actor_GetAnimStatus(void *ctrl);
void LoopSfx_FadeSwell(s16 duration, u8 target, u8 end) __attribute__((noinline));

/* 800988CC (1592 B) Retail: match step 4, decide the winner (sub-steps). 0: ready flags clear (Practice: the
 * idle side is ready) -> 1. 1: once both sides' animations allow it (not Practice, no winner yet): winner by
 * score (signed; equal = 3, draw); per side a result clip: the winner's flagged sides a random win pose
 * (0x8C + rand() % the winner kind's pose count), a draw's second side the first's other pose (0x96..0x98),
 * else 0x96 + rand() % 3. Fever: the high score (1P: the player's, 0 when lost) and the low score must reach
 * 24000/256 x scoring beats, and stage 11 never (a draw there neither sets it; otherwise mode 1 is set and the
 * stage 11 side opposite the winner gets clip 0); mode 2 when the scores are within 1000 -> 2. 2: -> 3, a draw
 * -> 6. 3: VS the winner's voice and the loop sounds swell -> 4; 1P the win (0x101, swell) or lose (0x102)
 * voice -> 5. 4: once slot 14 is free, voice 0x1A08 (characters 10 and 14) or 0x100 -> 5. 5: once slot 14 is
 * free -> 6. */
void MatchEnd_DecideWinner(void)
{
    switch (g_FlowSubStep) {
    case 0:
        g_MatchEndReady[0] = 0;
        g_MatchEndReady[1] = 0;
        if (g_GameType == 3)
            g_MatchEndReady[(s8)(g_ActiveSide ^ 1)] = 1;
        g_FlowSubStep = 1;
        /* fall through */
    case 1: {
        s32 i, hi, lo, thr;
        if (Actor_GetAnimStatus(g_SideAnimCtrl) & 1)
            g_MatchEndReady[0] = 1;
        if (Actor_GetAnimStatus(g_SideAnimCtrl + 0x98) & 1)
            g_MatchEndReady[1] = 1;
        if (g_MatchEndReady[0] == 0 || g_MatchEndReady[1] == 0 || g_GameType == 3 || g_MatchWinner != 0)
            break;
        if (g_Score[0] == g_Score[1])
            g_MatchWinner = 3;
        else
            g_MatchWinner = (s32)g_Score[1] < (s32)g_Score[0] ? 1 : 2;
        for (i = 0; i < 2; i++) {
            u8 w = g_MatchWinner;
            if (MatchEnd_WinnerPoseFlags[(w - 1) * 2 + i] != 0) {
                s32 r = rand();
                g_ResultClip[i] = r % g_WinPoseCount[g_Actors[(g_MatchWinner - 1) * 2][4]] + 0x8C;
            } else if (w == 3 && i != 0) {
                s32 r = rand() & 1;
                if (!(r < g_ResultClip[0] - 0x96))
                    r++;
                g_ResultClip[1] = r + 0x96;
            } else {
                g_ResultClip[i] = rand() % 3 + 0x96;
            }
        }
        if (g_GameType == 1) {
            s32 side = (s8)g_ActiveSide;
            hi = g_Score[side];
            lo = g_Score[(s8)(g_ActiveSide ^ 1)];
            if (g_MatchWinner != side + 1) {
                hi = 0;
                lo = 0;
            }
        } else if ((s32)g_Score[0] < (s32)g_Score[1]) {
            hi = g_Score[1];
            lo = g_Score[0];
        } else {
            hi = g_Score[0];
            lo = g_Score[1];
        }
        thr = (g_ChartScoringBeats * 24000) / 256;
        if (hi < thr) {
            g_FlowSubStep = 2;
            break;
        }
        if (g_StageObject[0] == 11 && g_MatchWinner == 3) {
            g_FlowSubStep = 2;
            break;
        }
        g_FeverMode = 1;
        {
            u8 stage = g_StageObject[0];
            if (stage == 11) {
                s8 s11 = g_Stage11Side;
                if (s11 == ((g_MatchWinner - 1) ^ 1))
                    g_ResultClip[s11] = 0;
                if (g_StageObject[0] == stage) {
                    g_FlowSubStep = 2;
                    break;
                }
            }
        }
        if (!(lo < (g_ChartScoringBeats * 24000) / 256)) {
            u32 d = g_Score[0] - g_Score[1];
            if ((s32)d < 0)
                d = -d;
            if ((s32)d < 1000)
                g_FeverMode = 2;
        }
        g_FlowSubStep = 2;
        break;
    }
    case 2:
        g_FlowSubStep = 3;
        if (g_MatchWinner == 3)
            g_FlowSubStep = 6;
        break;
    case 3:
        if (g_GameType == 2) {
            Sfx_PlayInSlot(0xE, g_WinnerVoiceId[g_PlayerCharacter[g_MatchWinner - 1]], -1, -1, -1);
            LoopSfx_FadeSwell(0x64, 0x55, 0x14);
            g_FlowSubStep = 4;
        } else {
            s32 w1 = g_MatchWinner - 1;
            if (w1 == (s8)g_ActiveSide) {
                Sfx_PlayInSlot(0xE, 0x101, -1, -1, -1);
                LoopSfx_FadeSwell(0x64, 0x55, 0x14);
            } else if (w1 == (s8)(g_ActiveSide ^ 1)) {
                Sfx_PlayInSlot(0xE, 0x102, -1, -1, -1);
            }
            g_FlowSubStep = 5;
        }
        break;
    case 4:
        if (D_8006EF58 == 0xFFFF) {
            s32 c = g_PlayerCharacter[g_MatchWinner - 1];
            Sfx_PlayInSlot(0xE, (c == 10 || c == 14) ? 0x1A08 : 0x100, -1, -1, -1);
            g_FlowSubStep = 5;
        }
        break;
    case 5:
        if (D_8006EF58 == 0xFFFF)
            g_FlowSubStep = 6;
        break;
    }
}

extern u8 g_MatchFinished;           /* 8005FC02 */
extern u8 g_SideAnimCtrl[];          /* 80060CC8: two 0x98-byte animation controllers */
extern u16 g_SoundSlots[];           /* 8006EEE8: 8-byte voice slots, +0 id (0xFFFF = free) */
extern s32 g_WaitCondE520;           /* 8005E520 */
extern u8 g_FeverMode;               /* 8005FBB0 */
s32 Actor_GetAnimStatus(void *ctrl); /* 80027A80 */
/* calls, as in retail (inlining would not fit the retail code area) */
void LoopSfx_FadeDown(s16 duration, u8 target) __attribute__((noinline));
void LoopSfx_FadeSwell(s16 duration, u8 target, u8 end) __attribute__((noinline));

/* 80098F04 (280 B) Retail: match step 5. Once the XA track has ended the match counts as finished; when
 * both dancers' animations are idle (status bit 0), voice slots 14, 17 and 18 are free and the E520 wait
 * flag is clear: Fever mode -> step 6 (sub-step 0); otherwise the loop sounds fade down and a 1P match the
 * active side lost -> step 8, anything else -> step 9. */
void MatchEnd_WaitIdleAndBranch(void)
{
    if (g_XaTrackPlaying != -1)
        return;
    g_MatchFinished = 1;
    if (!(Actor_GetAnimStatus(g_SideAnimCtrl) & 1))
        return;
    if (!(Actor_GetAnimStatus(g_SideAnimCtrl + 0x98) & 1))
        return;
    if (g_SoundSlots[0x70 / 2] != 0xFFFF || g_SoundSlots[0x88 / 2] != 0xFFFF || g_SoundSlots[0x90 / 2] != 0xFFFF)
        return;
    if (g_WaitCondE520 != 0)
        return;
    if (g_FeverMode != 0) {
        g_FlowSubStep = 0;
        g_FlowStep = 6;
        return;
    }
    LoopSfx_FadeDown(0x32, 7);
    if (g_GameType == 1 && (s8)g_ActiveSide != g_MatchWinner - 1)
        g_FlowStep = 8;
    else
        g_FlowStep = 9;
}

extern u8 *g_Actors[];               /* 80060E30: 8-byte records, +0 the actor */
extern u8 *g_FeverDancer;            /* 8008A31C */
extern s32 g_FeverParam;             /* 8008A30C */
extern u8 g_FeverStarted;            /* 8005FC81 */
s32 Fever_LoadStep(s32 step);        /* 800313EC: 0 when the load step has finished */
void Chart_Load(s32 chart) __attribute__((noinline));

/* 8009901C (372 B) Retail: match step 6, Fever Time load (sub-steps). 0: once the XA track has ended,
 * the winner becomes the Fever dancer, the loser's +0x824 record supplies the Fever parameter (+8), load
 * step 0. 1: load step 1 until done, then XA track 0x1C. 2: XA clock reset; once the stream passes the
 * start snapshot (unsigned), chart 12 loads, Fever starts -> step 7, loop sounds fade down. */
void FeverTime_Begin(void)
{
    switch (g_FlowSubStep) {
    case 0:
        if (g_XaTrackPlaying == -1) {
            u8 *loser = g_Actors[(g_MatchWinner & 1) * 2];
            u8 *winner = g_Actors[((g_MatchWinner - 1) & 1) * 2];
            u8 *rec = *(u8 **)(loser + 0x824);
            g_FeverDancer = winner;
            g_FeverParam = *(s32 *)(rec + 8);
            Fever_LoadStep(0);
            g_FlowSubStep = 1;
        }
        break;
    case 1:
        if (Fever_LoadStep(1) == 0) {
            Xa_ApplyTrackVolume(0x1C);
            Xa_Play(0x1C, 0);
            g_XaWaitStart = 1;
            g_FlowSubStep = 2;
            g_XaStartSnapshot = g_XaStartPos;
        }
        break;
    case 2:
        g_XaClock = 0;
        if (g_XaStartSnapshot < g_XaCurPos) {
            g_XaWaitStart = 0;
            g_QueuedBeatSound = -1;
            Chart_Load(0xC);
            g_FeverStarted = 1;
            g_FlowSubStep = 0;
            g_FlowStep = 7;
            LoopSfx_FadeDown(0x32, 0x14);
        }
        break;
    }
}

void Hud_DrawJitterWord(void);

/* 80099190 (224 B) Retail: Fever Time sub-steps. 0: the jitter word while the chart's first beat frame is
 * below 181, sub-step 1 once the XA clock reaches it. 4: XA fades over 80 frames, the loop sounds swell
 * (80, 0x55, 7) -> 5. 5: once the XA track has ended -> match step 9. */
void FeverTime_Update(void)
{
    switch (g_FlowSubStep) {
    case 0:
        if (g_ChartFirstBeatFrame < 0xB5)
            Hud_DrawJitterWord();
        if (!(g_XaClock < g_ChartFirstBeatFrame))
            g_FlowSubStep = 1;
        break;
    case 4:
        Xa_RequestFade(0x50);
        LoopSfx_FadeSwell(0x50, 0x55, 7);
        g_FlowSubStep = 5;
        /* fall through */
    case 5:
        if (g_XaTrackPlaying == -1)
            g_FlowStep = 9;
        break;
    }
}

/* 80099270 (16 B) Retail. */
void Match_SetExitPhase(void)
{
    g_FlowPhase = 2;
}

extern u8 Cmd_BothTurnPairTable[];   /* both-turn command pairs, 2 per special id */
extern s16 g_SectionBeatsLeft;
extern u8 g_SectionTurn, g_CommandsStarted, g_InputWindowDelay;
extern u8 g_SpecialStartIds[];       /* +0 / +8 / +0x10: start ids for the three section lengths */
extern u8 g_CmdByLevel[];            /* command id by level */
extern u8 D_8009ECF0[];              /* single-turn special ids, indexed by special - 0x32 */
extern u8 g_PlayerCommandMode[2];
extern u8 g_CommandTableShort[], g_CommandTableLong[];   /* u16 *[side][mode][kind] command lists */
void PadJudge_OpenWindow(s32 delay);

/* the start id of a section-length class: the highest k <= start whose history byte hist[base - k] is 0
 * (start itself when none is); k may exceed base (retail reads below the history row) */
static inline u8 Command_PickStart(u8 *hist, s32 base, s32 start, u8 *ids)
{
    s32 k;
    for (k = start; k >= 0; k--)
        if (hist[base - k] == 0)
            break;
    if (k < 0)
        k = start;
    return ids[base - k];
}

/* 80099280 (1224 B) Retail: choose each side's next command (Practice: the active side only), id in side
 * record +2. 0 while the side is locked (+0x20), or once commands started (beats left < 4 or no turn); the
 * both-turn section (turn 3) takes a pair-table entry of the side's special (+0x18, 1..0x2A) or the level's
 * command; the turn owner (turn = side + 1) takes its special's id (1..0x50, table D_8009ECF0 - 0x32) and when
 * that is 0 a start id by the beats left (<6, 10..13, 18+: class 0; 6..9: class 1; 14..17: class 2) from
 * the class's history row; others 0. Then +6 = old +4, +4 = the command's first button, +8 = its length
 * (ids below 0x32 from the short table, others the long table at id - 0x32), +0x31 = 0. Last, the pad judge
 * window opens with the input delay. */
void Command_SelectNext(void)
{
    s32 beats = g_SectionBeatsLeft;
    s32 s;
    for (s = 0; s < 2; s++) {
        u8 *m, *tbl;
        u16 *cmd;
        u16 id;
        s32 n;
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        m = g_MatchSide + s * 0x32;
        if (*(s16 *)(m + 0x20) != 0) {
            *(u16 *)(m + 2) = 0;
        } else if ((beats < 4 || g_SectionTurn == 0) && g_CommandsStarted != 0) {
            *(u16 *)(m + 2) = 0;
        } else if (g_SectionTurn == 3) {
            s32 sp = *(s16 *)(m + 0x18);
            if (sp != 0 && sp < 0x2B)
                *(u16 *)(m + 2) = Cmd_BothTurnPairTable[sp * 2 + (m[0x1A] ^ 1)];
            else
                *(u16 *)(m + 2) = g_CmdByLevel[*(u16 *)(m + 0x1C)];
        } else if (g_SectionTurn != s + 1) {
            *(u16 *)(m + 2) = 0;
        } else {
            s32 sp = *(s16 *)(m + 0x18);
            s32 pick = 1;
            if (sp != 0 && sp < 0x51) {
                *(u16 *)(m + 2) = *(D_8009ECF0 + sp - 0x32);
                pick = *(u16 *)(m + 2) == 0;
            }
            if (pick) {
                s32 lv = *(u16 *)(m + 0x1C);
                s32 cls;
                if (beats < 6)
                    cls = 0;
                else if (beats < 10)
                    cls = 1;
                else if (beats < 14)
                    cls = 0;
                else
                    cls = beats < 0x12 ? 2 : 0;
                if (cls == 0)
                    *(u16 *)(m + 2) = Command_PickStart(m + 9, 2, lv >> 1, g_SpecialStartIds);
                else if (cls == 1)
                    *(u16 *)(m + 2) = Command_PickStart(m + 0xC, 5, lv * 5 / 4, g_SpecialStartIds + 8);
                else
                    *(u16 *)(m + 2) = Command_PickStart(m + 0x12, 3, lv * 3 / 4, g_SpecialStartIds + 0x10);
            }
        }
        id = *(u16 *)(m + 2);
        *(u16 *)(m + 6) = *(u16 *)(m + 4);
        tbl = id < 0x32 ? g_CommandTableShort : g_CommandTableLong;
        tbl += s * 4 + g_PlayerCommandMode[s] * 8 + g_Actors[s * 2][4] * 32;
        cmd = (*(u16 ***)tbl)[id < 0x32 ? id : id - 0x32];
        *(u16 *)(m + 4) = cmd[0];
        for (n = 0; cmd[n] != 0; n++)
            ;
        m[8] = n;
        m[0x31] = 0;
    }
    PadJudge_OpenWindow((s8)g_InputWindowDelay);
}

extern u8 g_ReadyGoStep, g_ReadyStarted, g_ResultPosesStarted, g_BonusLatched;
extern u8 g_BonusBars[2], g_ScorePanelPulse[2], g_ScoreFlashRequest[2], g_ScoreShakeRequest[2];
extern s32 g_BigMoveCount[2], g_GoodCount[2], g_DanceRateTotal[2], g_PerfectCount[2], g_JustCommandTotal[2];
extern u8 g_SideAnim[] __attribute__((aligned(4)));   /* 8005E2E8: two 0x24-byte records */
void PadJudge_ResetSides(void);      /* 80012084 */
void Command_SelectNext(void) __attribute__((noinline));

/* 80099748 (596 B) Retail: reset the match: Ready/GO, Fever, pause, queued beat sound (-1), result flags;
 * per side the score, bonus/flash/shake bytes, counters and the 0x32-byte side record (+0 = -1, +0x1B = 2,
 * +0x2F = 0xFF, the rest of the used fields 0, the three command-history rows +9/+0xC/+0x12 cleared); the
 * winner is cleared inside the side loop as retail does. Then the first commands, the pad judges, and the
 * two side animation ids (+0xA, +0x2E) = -1. */
void Match_ResetState(void)
{
    s32 s;
    u32 k;
    g_ReadyGoStep = 0;
    g_FeverMode = 0;
    g_PauseActive = 0;
    g_QueuedBeatSound = -1;
    g_ReadyStarted = 0;
    g_ResultPosesStarted = 0;
    g_FeverStarted = 0;
    g_MatchFinished = 0;
    g_BonusLatched = 0;
    for (s = 0; s < 2; s++) {
        u8 *m = g_MatchSide + s * 0x32;
        g_Score[s] = 0;
        g_BonusBars[s] = 0;
        g_ScorePanelPulse[s] = 0;
        g_ScoreFlashRequest[s] = 0;
        g_ScoreShakeRequest[s] = 0;
        g_BigMoveCount[s] = 0;
        g_GoodCount[s] = 0;
        g_DanceRateTotal[s] = 0;
        g_PerfectCount[s] = 0;
        g_JustCommandTotal[s] = 0;
        g_MatchWinner = 0;
        *(s16 *)(m + 0x00) = -1;
        *(s16 *)(m + 0x02) = 0;
        *(s16 *)(m + 0x04) = 0;
        *(s16 *)(m + 0x06) = 0;
        *(s16 *)(m + 0x16) = 0;
        *(s16 *)(m + 0x18) = 0;
        m[0x1A] = 0;
        m[0x1B] = 2;
        *(s16 *)(m + 0x1E) = 0;
        *(s16 *)(m + 0x1C) = 0;
        *(s16 *)(m + 0x20) = 0;
        *(s16 *)(m + 0x22) = 0;
        m[0x28] = 0;
        m[0x29] = 0;
        m[0x2A] = 0;
        m[0x2C] = 0;
        m[0x2D] = 0;
        m[0x2E] = 0;
        m[0x2F] = 0xFF;
        m[0x30] = 0;
        *(s16 *)(m + 0x26) = 0;
        m[0x31] = 0;
        for (k = 0; k < 3; k++)
            m[0x09 + k] = 0;
        for (k = 0; k < 6; k++)
            m[0x0C + k] = 0;
        for (k = 0; k < 4; k++)
            m[0x12 + k] = 0;
    }
    Command_SelectNext();
    PadJudge_ResetSides();
    *(s16 *)(g_SideAnim + 0x0A) = -1;
    *(s16 *)(g_SideAnim + 0x2E) = -1;
}

extern u16 *g_ChartTable[];          /* 8004F280: chart headers */
extern u16 g_BeatTimes[0x1B0];       /* 8005F7E0: frame of each beat */
extern u16 *g_ChartCursor, *g_ChartSections;
extern s16 g_ChartDuration;
extern s16 g_BarStartFrame, g_BarBeat, g_FramesSinceBar, g_SectionBeatsLeft;
extern s32 g_BeatPosition;
extern u8 g_SoloSectionCount, g_BarJudged, g_SectionTurn, g_NextSectionType, g_NextSectionBeats;
extern u8 g_TurnOwner, g_TurnOwner2, g_InputWindowDelay, g_CommandsStarted;
void TimingGauge_BuildTimes(void) __attribute__((noinline));
void TimingGauge_ScaleToPixels(s32 width) __attribute__((noinline));

/* 8009999C (448 B) Retail: load chart `chart` (header: first beat frame, duration, beats, intro beats;
 * sections follow). Beat i falls at first + (beats/2 + i * duration) / beats (signed, 432 beats); the
 * beat and section state resets, judge windows 1/5, input delay 5, bar = beat 4 - beat 0, judge offset
 * = beat 3 - beat 0, then the timing gauge is rebuilt (182 px). */
void Chart_Load(s32 chart)
{
    u16 *h = g_ChartTable[chart];
    u16 first = h[0], dur = h[1], beats = h[2], intro = h[3];
    s32 div = (s16)beats, acc = (s16)beats / 2;
    u32 i;
    g_ChartCursor = h + 4;
    g_ChartSections = h + 4;
    g_ChartFirstBeatFrame = first;
    g_ChartTotalBeats = beats;
    g_ChartDuration = dur;
    g_ChartScoringBeats = beats - intro;
    g_ChartIntroBeats = intro;
    for (i = 0; i < 0x1B0; i++) {
        g_BeatTimes[i] = first + acc / div;
        acc += (s16)dur;
    }
    g_BarStartFrame = 0;
    g_BarBeat = 0;
    g_FramesSinceBar = 0;
    g_BeatIndex = 0;
    g_BeatAheadIndex = 0;
    g_BeatPosition = 0;
    g_SoloSectionCount = 0;
    g_BarJudged = 0;
    g_SectionBeatsLeft = 0;
    g_SectionTurn = 0;
    g_NextSectionType = 0;
    g_NextSectionBeats = 0;
    g_TurnOwner = 0;
    g_JudgeWindowPerfect = 1;
    g_TurnOwner2 = 0;
    g_JudgeWindowGood = 5;
    g_InputWindowDelay = 5;
    g_BarFrames = g_BeatTimes[4] - g_BeatTimes[0];
    g_BarJudgeOffset = g_BeatTimes[3] - g_BeatTimes[0];
    TimingGauge_BuildTimes();
    TimingGauge_ScaleToPixels(0xB6);
    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_CommandsStarted = 0;
}

extern s32 g_MatchTimer;             /* 8006EE78 */
extern s32 g_PlayerCharacter[2];     /* 8005FB90 */
extern u8 g_PlayerCostume[2];        /* 8005FB58 */
extern u8 g_PackedPlayer, D_8008A319; /* 8008A318: character + 0x20 for costume 1, per side */
extern void *g_SceneParam304, *g_SceneParam310, *g_SceneParam314;
extern u8 D_800DDF88[], D_800DDF98[], D_80155234[], D_8009F3C0[];
extern s16 g_StageId;                /* 8005FB56: read as lbu and lh */
extern u8 *g_StageObject;            /* 8008A2C8: +0 chart number */
extern u8 g_StageMixLevel[];         /* 800527C0 */
void Hud_ResetMatchState(void);
void Xa_Stop(void);                  /* 800356F8 */
void Frame_ResetGraphics(void);      /* 8002CA20 */
void Match_LoadSharedArchive(void *dst, void *work);   /* 8001DFAC */
s32 Scene_LoadStep(s32 step);        /* 80033324: 0 when the step has finished */
void Camera_InitMatch(void);         /* 80013E50 */
void Actor_BindData(void *ctrl, void *actor);          /* 80029088 */
void Match_ResetState(void) __attribute__((noinline));
void LoopSfx_StartPair(void) __attribute__((noinline));

/* 80099B5C (612 B) Retail: VS phase 0, load the scene (steps). 0: HUD reset, XA stop; a retry skips to step 3,
 * else all SFX stop -> 1. 1: graphics reset, the shared archive, both sides' packed character (+0x20 for
 * costume 1), the scene parameters and stage, scene load step 0 -> 2. 2: scene load step 1 until done -> 3.
 * 3: match timer and music flags clear, camera, the four animation controllers bound to the actors, the
 * stage's chart, both side animations reset (0x6A, 0xF8000000, 0), match reset, the stage's mix level, the
 * loop sounds -> phase 1, step 0. */
void VsMatch_LoadScene(void)
{
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if ((s8)g_RetryRequested != 0) {
            g_FlowStep = 3;
            break;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        /* fall through */
    case 1: {
        s32 c;
        Frame_ResetGraphics();
        Match_LoadSharedArchive(D_800DDF88, D_800DDF98);
        c = g_PlayerCharacter[0];
        if (g_PlayerCostume[0] == 1)
            c += 0x20;
        g_PackedPlayer = c;
        c = g_PlayerCharacter[1];
        if (g_PlayerCostume[1] == 1)
            c += 0x20;
        D_8008A319 = c;
        g_SceneParam314 = D_80155234;
        g_SceneParam310 = D_800DDF98;
        g_SceneParam304 = D_8009F3C0;
        g_SceneStage = *(u8 *)&g_StageId;
        Scene_LoadStep(0);
        g_FlowStep = 2;
    }
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        break;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        Camera_InitMatch();
        Actor_BindData(g_SideAnimCtrl, g_Actors[0]);
        Actor_BindData(g_SideAnimCtrl + 0x98, g_Actors[2]);
        Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[1]);
        Actor_BindData(g_SideAnimCtrl + 0xE4, g_Actors[3]);
        Chart_Load(*g_StageObject);
        *(s16 *)(g_SideAnim + 0x18) = 0x6A;
        *(s32 *)(g_SideAnim + 0x1C) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x20) = 0;
        *(s16 *)(g_SideAnim + 0x3C) = 0x6A;
        *(s32 *)(g_SideAnim + 0x40) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x44) = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_RetryRequested = 0;
        g_FlowPhase = 1;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        break;
    }
}

extern u8 D_8009ED90[];              /* CPU press-count ranges by command length - 2 */
extern u8 g_CpuLevel;                /* 8005FB51 */
extern u16 CpuTiming_Len2[], CpuTiming_Len3[], CpuTiming_Len4[], CpuTiming_Len5[], CpuTiming_Len6[],
    CpuTiming_Len7[];                /* 8009ED2C..: press beat positions, (len - 1) per count */

/* 80099DC0 (664 B) Retail: CPU input for a side (side record, CPU state). Once per command the CPU picks a
 * count 1..range (rand() % D_8009ED90[len - 2] + 1, side +0x31). Per frame step a rand() % ((level + 50) * 8)
 * of 0 makes it fumble (+0x10 = -1). +0xE clears. While its position +0x10 is below len - 1 it advances once
 * the beat position (& 0x3FF) reaches the timing table entry [(len - 1) * (count - 1) + position].
 * Retail quirk: a length above 7 takes no table entry and compares with the caller's $s2 (kept here). */
void Cpu_AdvanceCommandInput(u8 *side, u8 *cpu)
{
    s32 stale, pos, beat, at, i;
    u32 len;
    __asm__ volatile("move %0, $18" : "=r"(stale));
    if ((s8)side[0x31] == 0 && side[8] >= 2)
        side[0x31] = rand() % D_8009ED90[side[8] - 2] + 1;
    for (i = 0; i < g_FrameStep; i++)
        if (rand() % ((g_CpuLevel + 0x32) * 8) <= 0)
            cpu[0x10] = 0xFF;
    cpu[0xE] = 0;
    pos = (s8)cpu[0x10];
    if (pos < 0)
        return;
    len = side[8];
    if (!(pos < (s32)len - 1) || len < 2)
        return;
    beat = g_BeatPosition & 0x3FF;
    switch (len - 2) {
    case 0: at = CpuTiming_Len2[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 1]; break;
    case 1: at = CpuTiming_Len3[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 2]; break;
    case 2: at = CpuTiming_Len4[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 3]; break;
    case 3: at = CpuTiming_Len5[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 4]; break;
    case 4: at = CpuTiming_Len6[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 5]; break;
    case 5: at = CpuTiming_Len7[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 6]; break;
    default: at = stale; break;
    }
    if (!(beat < at))
        cpu[0x10] += 1;
}

/* ---- Match_UpdateFrame: records and globals (retail access widths) ---- */
typedef struct {                /* g_MatchSide[2], 0x32 bytes each (8005FC18) */
    s16 force_clip;             /* 00: clip forced by another routine, -1 none */
    u16 command_id;             /* 02: current command */
    u16 first_mask;             /* 04 */
    u8 pad06[2];
    u8 command_len;             /* 08: steps of the command */
    u8 special_used[9];         /* 09..11: specials used (+0x09 = 50..52, +0x0C = 53.. and 65..) */
    u8 pad12[4];
    s16 streak;                 /* 16 */
    s16 last_result;            /* 18 */
    u8 last_perfect;            /* 1A */
    u8 attack_stock;            /* 1B */
    s16 tier;                   /* 1C */
    s16 attack_timer;           /* 1E */
    s16 sitout_bars;            /* 20 */
    s16 recover_bars;           /* 22 */
    s16 attack_bar_timer;       /* 24 */
    u16 attack_power;           /* 26 */
    u8 big_move;                /* 28 */
    u8 miss;                    /* 29 */
    u8 result_kind;             /* 2A: 1 move, 2 attack/dodge */
    u8 perfect;                 /* 2B */
    u8 attack_state;            /* 2C: 0 none, 1 launched, 2 sent back */
    u8 hit_a;                   /* 2D */
    u8 hit_b;                   /* 2E: hit this section (hands the next solo to the other side) */
    s8 last_attacker;           /* 2F: character id of the last attacker, -1 none */
    u8 pad30[2];
} MatchSideRec;

typedef struct {                /* g_SideAnim[2], 0x24 bytes each (8005E2E8) */
    s32 input_start;            /* 00 */
    s32 input_end;              /* 04 */
    s16 input_time;             /* 08: < 0 no input this bar */
    s16 gauge_x;                /* 0A */
    s16 timing_offset;          /* 0C */
    u8 pad0E;
    s8 gauge_flash;             /* 0F */
    s8 steps_entered;           /* 10 */
    s8 steps_latched;           /* 11 */
    u16 first_mask;             /* 12 */
    s16 entered_cmd;            /* 14 */
    s16 judged_cmd;             /* 16 */
    s16 next_clip;              /* 18: clip requested for the next flush, -1 none */
    s16 cur_clip;               /* 1A */
    s32 clip_param;             /* 1C */
    s16 pending_event;          /* 20 */
    u8 pad22[2];
} SideAnimRec;

extern SideAnimRec g_SideAnim_MF[2] __asm__("g_SideAnim");  /* Match_UpdateFrame's view of g_SideAnim */
extern s16 g_BeatTimes_MF[] __asm__("g_BeatTimes");  /* Match_UpdateFrame's view of g_BeatTimes */
extern u8 *g_Actors[];               /* two words per side: [side * 2] = dancer actor */
extern u8 g_SideAnimCtrl[] __attribute__((aligned(4)));  /* two 0x98-byte animation controllers */
extern u8 g_MatchSide[] __attribute__((aligned(4)));     /* word aligned: halfword fields are read as halfwords */
extern u8 *g_StageObject;            /* byte 0 = stage kind */
extern u8 *g_FeverDancer;
extern u16 *g_ChartCursor;
extern u16 *g_ChartSections;         /* [-1] intro beats, [-2] total beats */
extern u16 **g_CommandTableShort_MF[] __asm__("g_CommandTableShort");  /* Match_UpdateFrame's view: [char * 8 + mode * 2 + side][id] */
extern u16 **g_CommandTableLong_MF[] __asm__("g_CommandTableLong");  /* Match_UpdateFrame's view: ids 50.. ([id - 50]) */
extern u8 g_BonusLatched, g_LampMatchLatched, g_BonusBars[2];
extern s8 g_LampMatchPlayers_MF __asm__("g_LampMatchPlayers");  /* Match_UpdateFrame's view of g_LampMatchPlayers */
extern u8 g_HypeLevelUpTick, g_HypeVoiceTick;
extern s8 g_HypeVoiceDone, g_HypeLevel;
extern u32 Hype_Threshold[2];
extern s16 g_BarBeat, g_FramesSinceBeat, g_FramesSinceAheadBeat, g_FramesSinceBar;
extern u16 g_BarStartFrame_MF __asm__("g_BarStartFrame");  /* Match_UpdateFrame's view of g_BarStartFrame */
extern u8 g_BarJudged;
extern s32 g_BeatPosition;
extern s16 g_SectionBeatsLeft;
extern u8 g_SectionTurn, g_SectionTypeRaw, g_NextSectionType, g_NextSectionBeats, g_CommandsStarted;
extern u8 g_TurnOwner, g_TurnOwner2, g_StealCount, g_SoloSectionCount, g_MatchFinished;
extern u8 g_MatchEndReady[];         /* [2]: the side that took the solo turn (stolen turn) */
extern u8 g_CpuLevel;
extern s32 g_DanceRateTotal[2], g_JustCommandTotal[2], g_PerfectCount[2], g_GoodCount[2], g_BigMoveCount[2];
extern u8 g_HitReactionClip[];       /* [char * 2] clip, [char * 2 + 1] effect */
extern u8 g_ScoreFlashRequest[2], g_ScoreShakeRequest[2], g_ScorePanelPulse[2];
extern u8 g_EndPoseCount[], g_VoiceGroup[], g_SpecialStartIds[], g_BaseCharacter[], g_FeverClipCount[];
extern u16 Voice_BigMoveA_Group1[], Voice_BigMoveA_Other[];
extern u16 Voice_BigMoveB_MF[] __asm__("Voice_BigMoveB");  /* Match_UpdateFrame's view of Voice_BigMoveB */
extern s16 g_SfxSide;
extern u16 g_CommandPoints[];
extern u8 SpecialClipMap[];          /* {cmd, bars, clip, 0} records, bars 0 ends */
extern u8 g_PlayerCommandMode[2];
extern s8 g_ReadyGoStep_MF __asm__("g_ReadyGoStep");  /* Match_UpdateFrame's view of g_ReadyGoStep */
extern u8 g_IntroPose[2], g_ReadyStarted, g_ReadyGoSfxIndex, g_StagesCleared;
extern u32 g_ReadyGoFrames;
extern u16 ReadyGo_SfxTime[], ReadyGo_SfxId[];
extern u16 g_ResultClip_MF[2] __asm__("g_ResultClip");  /* Match_UpdateFrame's view of g_ResultClip */
extern u8 g_ResultPosesStarted, g_FeverMode;
extern u32 g_FeverWaitFrames;
extern s8 g_Stage11Side;

void Exe_FrameUpdateA(void);
void Exe_FrameUpdateB(void);
void Pause_UpdateMenu(void);
void MatchEnd_DecideWinner(void);
void MatchEnd_WaitIdleAndBranch(void);
void FeverTime_Begin(void);
void FeverTime_Update(void);
void Command_SelectNext(void);
void Cpu_AdvanceCommandInput(u8 *side, u8 *cpu);
void Hiro_PlayVoice(s32 side);
void PadJudge_ReadBar(s32 side, u32 cmd, s32 judge_time);
void PadJudge_FinishBar(s32 side, u32 cmd);
void Actor_SendEvent(u8 *actor, s32 event);
void Actor_StartEffect(u8 *actor, s32 effect);
s32 Actor_GetAnimStatus(void *ctrl);
void Actor_RequestClip(void *ctrl, s32 mode, s32 clip, s32 speed, s32 param);
void Hud_DrawCommandRow(s32 x, s32 y, u16 *buttons, s32 side);
void Hud_DrawBanner_80092A10(void);
void Hud_DrawBanner_80092B28(void);
void Hud_DrawStageNumber(s32 stage);
void Hud_DrawMatchOverlay(void);
s32 rand(void);

/* the Game Flow routines called here stay calls, as in retail (no inlining into this large body) */
void Match_StartMusic(void) __attribute__((noinline));
void Match_WaitIntroTime(void) __attribute__((noinline));
void Match_WaitBeatIndex(void) __attribute__((noinline));
void Match_WaitBeatPassed(void) __attribute__((noinline));
void Match_SetExitPhase(void) __attribute__((noinline));
void TimingGauge_BuildTimes(void) __attribute__((noinline));
void LoopSfx_FadeUp(s16 duration, u8 target) __attribute__((noinline));
void LoopSfx_FadeDown(s16 duration, u8 target) __attribute__((noinline));
void Score_UpdateTier(s32 side) __attribute__((noinline));
void Dancer_StartVibration(u8 *actor) __attribute__((noinline));
void Hud_AddResetDrawMode(void) __attribute__((noinline));
void Sfx_PlayQueuedOnBeat(void) __attribute__((noinline));

#define MF_ACTOR(s) (g_Actors[(s) * 2])
#define MF_CTRL(s) (g_SideAnimCtrl + (s) * 0x98)

static void MatchFrame_DecayTimers(void) __attribute__((noinline));
static inline void MatchFrame_NextSection(void) __attribute__((always_inline));
static void MatchFrame_Hype(void) __attribute__((noinline));
static inline void MatchFrame_Input(void) __attribute__((always_inline));
static void MatchFrame_JudgeBar(s32 human0, s32 human1) __attribute__((noinline));
static inline void MatchFrame_CommandRows(void) __attribute__((always_inline));
static inline void MatchFrame_ReadyGo(void) __attribute__((always_inline));
static inline void MatchFrame_SongEnd(void) __attribute__((always_inline));
static inline void MatchFrame_Fever(void) __attribute__((always_inline));
static void MatchFrame_Flush(void) __attribute__((noinline));

/* 8009A058 (13628 B) Retail: the per-frame match update. Paused: exe frame updates and the pause menu only.
 * Otherwise: the match step (jump table 8008F7D4), the beat clock (beat/bar ticks, look-ahead beat, chart
 * sections and solo turns, hype voice/level), pad or CPU input, and once per bar the judgement (CPU moves,
 * misses, attacks, counters, dodges, hits, big moves, streaks, points), the command rows, the Ready/GO intro,
 * the song-end and Fever steps, then the clip requests per side and the HUD.
 * Retail is one body; the reconstruction splits its sections into the MatchFrame_* helpers that follow it
 * (each called once, in the retail order) so that the code fits the retail slot. */
void Match_UpdateFrame(void)
{
    if (g_PauseActive != 0) {
        Exe_FrameUpdateA();
        Exe_FrameUpdateB();
        Pause_UpdateMenu();
        return;
    }

    switch ((u32)g_FlowStep) {
    case 0:
        Match_StartMusic();
        if (g_MatchMusicStarted == 0)
            return;
        break;
    case 1: Match_WaitIntroTime(); break;
    case 2: Match_WaitBeatIndex(); break;
    case 3: Match_WaitBeatPassed(); break;
    case 4: MatchEnd_DecideWinner(); break;
    case 5: MatchEnd_WaitIdleAndBranch(); break;
    case 6: FeverTime_Begin(); break;
    case 7: FeverTime_Update(); break;
    case 9: Match_SetExitPhase(); break;
    default: break;                       /* 8 (continue screen) and >= 10: nothing */
    }

    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_HypeLevelUpTick = 0;
    g_HypeVoiceTick = 0;
    g_SideAnim_MF[0].cur_clip = -1;
    g_SideAnim_MF[1].cur_clip = -1;
    /* one-time latch of the x2 bonus bars set by the lamp-meter finale */
    if (g_BonusLatched == 0 && g_LampMatchPlayers_MF < 0) {
        g_BonusLatched = 1;
        if (g_LampMatchLatched & 1)
            g_BonusBars[0] = 8;
        if (g_LampMatchLatched & 2)
            g_BonusBars[1] = 8;
    }

    if (g_ChartTotalBeats < g_BeatIndex || ((u32)(g_FlowStep - 2) >= 2 && g_FlowStep != 7)) {
        /* beat engine inactive: clear the beat/section state, run the side timers down */
        g_FramesSinceBeat = 0;
        g_FramesSinceAheadBeat = 0;
        g_SectionTurn = 0;
        g_TurnOwner = 0;
        g_TurnOwner2 = 0;
        g_NextSectionType = 0;
        g_NextSectionBeats = 0;
        MatchFrame_DecayTimers();
    } else {
        s16 bi = g_BeatIndex, ahead;
        /* beat advance; every 4th beat starts a bar */
        if (!(g_XaClock < g_BeatTimes_MF[bi]) && g_XaWaitStart == 0) {
            s16 nb = bi + 1;
            g_BeatIndex = nb;
            g_BeatTick = 1;
            if (((nb - 1) & 3) == 0) {
                u16 start;
                g_BarTick = 1;
                g_BarBeat = bi;
                g_BarJudged = 0;
                start = g_BeatTimes_MF[nb - 1];
                g_BarStartFrame_MF = start;
                g_BarFrames = g_BeatTimes_MF[nb + 3] - start;
                g_BarJudgeOffset = g_BeatTimes_MF[nb + 2] - start;
                TimingGauge_BuildTimes();
            }
        }
        /* look-ahead beat (4 frames early) and the chart section countdown */
        ahead = g_BeatAheadIndex;
        if (!(g_XaClock + 4 < g_BeatTimes_MF[ahead])) {
            s16 left;
            g_BeatAheadIndex = ahead + 1;
            g_BeatAheadTick = 1;
            left = g_SectionBeatsLeft - 1;
            g_SectionBeatsLeft = left;
            if (left <= 0)
                MatchFrame_NextSection();
            MatchFrame_Hype();
        }

        /* positions inside the beat/bar */
        bi = g_BeatIndex;
        if (bi > 0) {
            g_FramesSinceBeat = g_XaClock - (u16)g_BeatTimes_MF[bi - 1];
            g_FramesSinceBar = g_XaClock - g_BarStartFrame_MF;
            g_FramesSinceAheadBeat = g_XaClock - ((u16)g_BeatTimes_MF[g_BeatAheadIndex - 1] - 4);
        } else {
            g_FramesSinceBeat = g_XaClock;
            g_FramesSinceAheadBeat = g_XaClock + 4;
        }
        ahead = g_BeatAheadIndex;
        g_BeatPosition = (ahead << 8) +
            ((s32)g_FramesSinceAheadBeat << 8) / (g_BeatTimes_MF[ahead] - g_BeatTimes_MF[ahead - 1]);

        if (g_FlowStep != 7)
            MatchFrame_Input();
    }

    if (g_MatchFinished == 0)
        MatchFrame_CommandRows();
    if (g_ReadyGoStep_MF >= 0)
        MatchFrame_ReadyGo();
    if (g_FlowStep == 4)
        MatchFrame_SongEnd();
    if (g_FlowStep == 7)
        MatchFrame_Fever();
    MatchFrame_Flush();
}

/* (part of 8009A058) the attack timers of both sides run down by the frame step (+0x1E clamps at <= 0,
 * +0x24 only below 0). */
static void MatchFrame_DecayTimers(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    u16 step = (u16)g_FrameStep;
    s32 s;
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s];
        if (m->attack_timer > 0) {
            m->attack_timer = (u16)m->attack_timer - step;
            if (m->attack_timer <= 0)
                m->attack_timer = 0;
        }
        if (m->attack_bar_timer > 0) {
            m->attack_bar_timer = (u16)m->attack_bar_timer - step;
            if (m->attack_bar_timer < 0)
                m->attack_bar_timer = 0;
        }
    }
}

/* (part of 8009A058) a chart section ended: read the next section word (beats | type << 8), solo turns
 * (a side hit in the last "both" section loses the first solo to the other side), sit-out bars, new
 * commands, character 11's section events and the loop-sound level. */
static inline void MatchFrame_NextSection(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    u8 old = g_SectionTurn;
    s32 s;
    if (g_GameType == 3 && g_ChartCursor != g_ChartSections) {
        /* Practice after the first section: the rest of the song is one "both" section */
        if (g_NextSectionType != 0) {
            u16 *sec = g_ChartSections;
            g_SectionTurn = (u8)g_GameType;
            g_NextSectionType = 0;
            g_NextSectionBeats = 0;
            g_CommandsStarted = 1;
            g_SectionBeatsLeft = sec[-2] - sec[-1];
        }
    } else {
        u16 *cur = g_ChartCursor;
        s16 w = cur[0];
        if (w < 0) {                        /* 0xFFFF terminator */
            g_NextSectionType = 0;
            g_SectionTurn = 0;
            g_SectionBeatsLeft = 0;
            g_NextSectionBeats = 0;
        } else {
            u8 turn;
            g_SectionBeatsLeft = w & 0xFF;
            g_SectionTurn = w >> 8;
            g_ChartCursor = cur + 1;
            g_SectionTypeRaw = w >> 8;
            w = cur[1];                     /* peek the following section */
            if (w < 0) {
                g_NextSectionType = 0;
                g_NextSectionBeats = 0;
            } else {
                g_NextSectionType = w >> 8;
                g_NextSectionBeats = w;
            }
            turn = g_SectionTurn;
            if (turn != 0)
                g_CommandsStarted = 1;
            if ((u8)(turn - 1) < 2) {       /* solo section */
                if (old == 0 || old == 3) {
                    /* first solo after a none/both section: when exactly one side was hit, the other
                     * side takes the turn (P2 hit -> 1, P1 hit -> 2) */
                    g_StealCount = 0;
                    g_MatchEndReady[2] = 0;
                    g_SoloSectionCount++;
                    if ((ms[0].hit_b != 0 && ms[1].hit_b == 0) || (ms[1].hit_b != 0 && ms[0].hit_b == 0)) {
                        u8 t = (ms[0].hit_b == 0) ? 1 : 2;
                        g_MatchEndReady[2] = t;
                        g_SectionTurn = t;
                        g_TurnOwner2 = t;
                        g_TurnOwner = t;
                        Hiro_PlayVoice((t - 1) ^ 1);
                        /* merge the following section into this turn (up to 16 beats) */
                        if (g_SectionBeatsLeft + g_NextSectionBeats < 0x11 && g_NextSectionBeats != 0) {
                            u16 *c;
                            g_SectionBeatsLeft = g_SectionBeatsLeft + g_NextSectionBeats;
                            g_StealCount++;
                            c = g_ChartCursor;
                            g_ChartCursor = c + 1;
                            w = c[1];
                            if (w < 0) {
                                g_NextSectionType = 0;
                                g_NextSectionBeats = 0;
                            } else {
                                g_NextSectionType = w >> 8;
                                g_NextSectionBeats = w;
                            }
                        }
                    }
                } else {
                    /* consecutive solo sections: alternate from the stolen turn */
                    u32 n = g_StealCount + 1;
                    u8 st = g_MatchEndReady[2];
                    g_StealCount = n;
                    if (st != 0) {
                        if ((u8)n < 2) {
                            g_SectionTurn = st;
                        } else {
                            g_SectionTurn = ((st - 1) ^ ((n ^ 1) & 1)) + 1;
                            g_TurnOwner = 0;
                        }
                    }
                }
                Hiro_PlayVoice(g_SectionTurn - 1);
            } else {
                g_TurnOwner = 0;
                g_TurnOwner2 = 0;
            }
            /* the side that is not dancing sits out the section's bars */
            turn = g_SectionTurn;
            if (turn == 1) {
                ms[1].sitout_bars = g_SectionBeatsLeft >> 2;
            } else if (turn == 0) {
                s16 sit = g_SectionBeatsLeft >> 2;
                ms[0].sitout_bars = sit;
                ms[1].sitout_bars = sit;
            } else if (turn == 2) {
                ms[0].sitout_bars = g_SectionBeatsLeft >> 2;
            }
        }
    }
    /* new section: forget the last results, choose new commands */
    ms[0].last_result = 0;
    ms[0].last_perfect = 0;
    ms[1].last_result = 0;
    ms[1].last_perfect = 0;
    Command_SelectNext();
    if (g_MatchFinished == 0) {
        for (s = 0; s < 2; s++) {
            u8 *a = MF_ACTOR(s);
            if (a[4] == 0x0B) {             /* character 11: section-change events */
                if (g_SectionTurn == 3 && old != 3)
                    Actor_SendEvent(a, 0x848);
                else if ((u32)(g_SectionTurn - 1) < 2 && (old == 3 || old == 0))
                    Actor_SendEvent(MF_ACTOR(s), 0x849);
            }
        }
    }
    if (g_CommandsStarted != 0) {
        u8 t = g_SectionTurn;
        if (t < 3 && t != 0) {
            if ((s32)g_Score[(t - 1) ^ 1] < (s32)g_Score[t - 1])
                LoopSfx_FadeUp(0x14, 0x14);
            else
                LoopSfx_FadeDown(0x14, 7);
        } else {
            LoopSfx_FadeDown(0x14, 7);
        }
    }
}

/* (part of 8009A058) on a look-ahead beat outside Practice: the hype voice (once, lamp match running) and
 * the hype level at bar boundaries of a "both" section with 8+ beats left. */
static void MatchFrame_Hype(void)
{
    if (g_GameType == 3)
        return;
    if (g_FlowStep < 4 && g_LampMatchPlayers_MF > 0 && g_SectionTurn == 3 &&
        (g_SectionBeatsLeft & 3) == 0 && g_SectionBeatsLeft >= 8 && g_HypeVoiceDone <= 0) {
        g_HypeVoiceDone = 1;
        g_HypeVoiceTick = 1;
        g_QueuedBeatSound = 0x10F;
    }
    if (g_GameType != 3 && g_FlowStep < 4 && g_SectionTurn == 3 &&
        (g_SectionBeatsLeft & 3) == 0 && g_SectionBeatsLeft >= 8) {
        u32 sc, level;
        if (g_GameType == 1) {
            sc = g_Score[(s8)g_ActiveSide];
        } else {
            sc = g_Score[0];
            if ((s32)sc < (s32)g_Score[1])
                sc = g_Score[1];
        }
        /* thresholds {10500, 21000} x scoring beats / 256, compared unsigned */
        level = !(sc < (Hype_Threshold[0] * g_ChartScoringBeats) >> 8);
        if (!(sc < (Hype_Threshold[1] * g_ChartScoringBeats) >> 8))
            level = 2;
        if (g_HypeLevel < (s32)level) {
            g_HypeLevel++;
            g_HypeLevelUpTick = 1;
        }
    }
}

/* (part of 8009A058) input for steps 2/3 (not Fever playback): pad reading (human sides) or the CPU's
 * command input, the timer decay, then the bar judgement once per bar. */
static inline void MatchFrame_Input(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    SideAnimRec *sa = g_SideAnim_MF;
    s32 human0 = 0, human1 = 0, judge_time;
    s16 bb;
    /* 1P: the active side is human (the other is the CPU), VS: both, Demo (0): none */
    if (g_GameType != 0) {
        if (g_GameType == 2 || (s8)g_ActiveSide == 0)
            human0 = 1;
        if (g_GameType == 2 || (s8)g_ActiveSide != 0)
            human1 = 1;
    }
    /* judgement frame: the bar's 4th beat (the next bar's when input already started past it) minus the
     * good window */
    bb = g_BarBeat;
    if (g_BeatTimes_MF[bb + 3] < sa[0].input_start)
        judge_time = g_BeatTimes_MF[bb + 7] - (s8)g_JudgeWindowGood;
    else
        judge_time = g_BeatTimes_MF[bb + 3] - (s8)g_JudgeWindowGood;
    /* QUIRK (retail): the side index 1 when P2 is human picks whose +0x04 is tested */
    if (sa[human1].input_end < judge_time && !(g_XaClock < judge_time)) {
        sa[0].steps_latched = sa[0].steps_entered;
        sa[1].steps_latched = sa[1].steps_entered;
    }
    if (human0)
        PadJudge_ReadBar(0, ms[0].command_id, judge_time);
    else
        Cpu_AdvanceCommandInput(&ms[0], &sa[0]);
    if (human1)
        PadJudge_ReadBar(1, ms[1].command_id, judge_time);
    else
        Cpu_AdvanceCommandInput(&ms[1], &sa[1]);
    MatchFrame_DecayTimers();

    /* once per bar, at the 4th beat + the good window: judge the bar */
    if (g_FlowStep < 4 && g_BarJudged == 0 &&
        !(g_XaClock < g_BeatTimes_MF[g_BarBeat + 3] + (s8)g_JudgeWindowGood))
        MatchFrame_JudgeBar(human0, human1);
}

/* the per-bar judgement scratch (retail: stack sp+0x18..0x55 of 8009A058) */
typedef struct {
    s32 result[2];      /* judged command / clip per side */
    s32 bars[2];        /* clip length in bars */
    u8 idle[2];         /* no attack in flight */
    u8 incoming[2];     /* 1 = the opponent's attack comes in, 2 = own attack bounced back */
    u8 launch[2];       /* entered an attack with nothing incoming */
    u8 counter[2];      /* perfect attack against the incoming one */
    u8 dodge[2];        /* 1 = imperfect dodge, 2 = no defence (hit) */
    u8 autohit[2];      /* 2 = the attacker (6/7/15) allows no defence */
} BarJudge;

static void MatchFrame_JudgeSide(s32 s, BarJudge *bj) __attribute__((noinline));
static void MatchFrame_ResolveAttack(s32 s, BarJudge *bj) __attribute__((noinline));
static inline void MatchFrame_ScoreSide(s32 s, BarJudge *bj) __attribute__((always_inline));
static void MatchFrame_AddPoints(s32 s, s32 cmd) __attribute__((noinline));

/* (part of 8009A058) the bar judgement: CPU moves, misses, attack answers (counter, dodge, hit), new
 * attacks, big moves, end poses, voices, streaks, points, the next clip and its length. */
static void MatchFrame_JudgeBar(s32 human0, s32 human1)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    BarJudge bj;
    s32 s, short_section;

    if (human0)
        PadJudge_FinishBar(0, ms[0].command_id);
    if (human1)
        PadJudge_FinishBar(1, ms[1].command_id);

    /* attack situation per side */
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s], *o = &ms[s ^ 1];
        bj.idle[s] = (m->attack_state == 0);
        bj.incoming[s] = 0;
        if (o->attack_state != 0 && (o->attack_power & 1))
            bj.incoming[s] = 1;
        else if (m->attack_state != 0 && !(m->attack_power & 1))
            bj.incoming[s] = 2;
        bj.launch[s] = 0;
        bj.counter[s] = 0;
        bj.dodge[s] = 0;
        bj.autohit[s] = 0;
    }
    g_BarJudged = 1;
    g_JudgeTick = 1;

    /* judge each side's bar (Practice: only the active side; the other side's result/bars stay unset and
     * are never read) */
    for (s = 0; s < 2; s++) {
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        MatchFrame_JudgeSide(s, &bj);
    }
    for (s = 0; s < 2; s++) {
        if (bj.incoming[s] != 0)
            MatchFrame_ResolveAttack(s, &bj);
    }
    /* scores never go below 0: the excess is taken back from the other side */
    if ((s32)g_Score[0] < 0) {
        u32 v = g_Score[0];
        g_Score[0] = 0;
        g_Score[1] += v;
    }
    if ((s32)g_Score[1] < 0) {
        u32 v = g_Score[1];
        g_Score[1] = 0;
        g_Score[0] += v;
    }
    Score_UpdateTier(0);
    Score_UpdateTier(1);

    /* launch new attacks from the stock, in sections with a bar left */
    short_section = g_SectionBeatsLeft < 4;
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s];
        bj.idle[s] = (m->attack_state == 0);
        if (bj.launch[s] == 0)
            continue;
        if (!short_section && m->attack_stock != 0 && bj.idle[s]) {
            if (g_GameType != 3) {
                s16 bb = g_BarBeat;
                m->attack_stock--;
                m->attack_state = 1;
                m->attack_power = 1;
                m->attack_timer = (u16)g_BeatTimes_MF[bb + 11] - (u16)g_BeatTimes_MF[bb + 3];
            }
            continue;
        }
        bj.result[s] = 0;
        g_SideAnim_MF[s].judged_cmd = 0;
        g_SideAnim_MF[s].next_clip = 0x7B;
    }

    for (s = 0; s < 2; s++) {
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        MatchFrame_ScoreSide(s, &bj);
    }

    /* an attack in flight runs for one bar */
    for (s = 0; s < 2; s++) {
        if (ms[s].attack_state != 0) {
            s16 bb = g_BarBeat;
            ms[s].attack_bar_timer = (u16)g_BeatTimes_MF[bb + 7] - (u16)g_BeatTimes_MF[bb + 3];
        }
    }
    if (g_BonusBars[0] != 0)
        g_BonusBars[0]--;
    if (g_BonusBars[1] != 0)
        g_BonusBars[1]--;
    Command_SelectNext();
}

/* (part of 8009A058) one side's bar: the CPU's move (Demo: both sides; 1P: the inactive side), the
 * timing (good / perfect / miss chain), the next clip, and the answer to an incoming attack. */
static void MatchFrame_JudgeSide(s32 s, BarJudge *bj)
{
    MatchSideRec *m = &((MatchSideRec *)g_MatchSide)[s];
    SideAnimRec *j = &g_SideAnim_MF[s];
    u8 *a = MF_ACTOR(s);
    if (m->recover_bars == 0)
        m->hit_b = 0;
    if (m->recover_bars < 2)
        m->last_attacker = -1;
    m->hit_a = 0;
    m->result_kind = 0;
    m->perfect = 0;
    j->next_clip = -1;
    if (m->recover_bars == 0)
        j->next_clip = 0;
    if ((g_GameType == 0 || (g_GameType == 1 && s != (s8)g_ActiveSide)) && m->sitout_bars == 0) {
        s32 fail;
        j->input_time = 0;
        fail = j->steps_entered < m->command_len - 1;
        if (a[4] == 6 && a[0] == 0 && g_BeatAheadIndex >= 0x38)
            fail = 1;                   /* character 6, late in the song: no move */
        if (fail) {
            j->entered_cmd = 0;
            if (a[4] == 6 && a[0] == 0 && g_BeatAheadIndex >= 0x38)
                Actor_SendEvent(a, 0x640);
        } else {
            j->entered_cmd = m->command_id;
            m->result_kind = 1;
            j->first_mask = m->first_mask;
            if (rand() % ((g_CpuLevel >> 2) + 0x5A) < 0x47) {
                j->timing_offset = (s8)g_JudgeWindowGood;
            } else {
                j->timing_offset = (s8)g_JudgeWindowPerfect;
                m->perfect = 1;
            }
            if (bj->incoming[s] != 0 && rand() % 200 < g_CpuLevel + 0x3C) {
                /* answer the incoming attack: dodge (0xAA) or attack (0x6E) */
                j->entered_cmd = (g_CpuLevel + 0x32 < rand() % 0x118) ? 0xAA : 0x6E;
                m->result_kind = 2;
            } else if (g_SectionTurn == 3 && m->attack_stock != 0 && (rand() & 0x1F) == 0 &&
                       rand() % 0x5A < g_CpuLevel + 0x1E && !(a[4] == 6 && a[0] == 0)) {
                j->entered_cmd = 0x6E;  /* start an attack in a "both" section */
                m->result_kind = 2;
            }
        }
    }

    bj->bars[s] = 1;
    m->miss = 0;
    j->judged_cmd = 0;
    if (m->sitout_bars == 0) {
        m->big_move = 0;
        g_DanceRateTotal[s]++;
        g_JustCommandTotal[s]++;
        if (j->input_time >= 0) {
            s16 c = j->entered_cmd;
            s32 off;
            if (c == 0) {
                j->judged_cmd = -1;
                m->miss = 1;
            } else {
                off = j->timing_offset;
                if (off < 0)
                    off = -off;
                if ((s8)g_JudgeWindowGood < off) {
                    j->judged_cmd = -1;
                    m->miss = 1;
                } else {
                    j->judged_cmd = c;
                    m->result_kind = 1;
                    if (c == 0x6E || c == 0xAA)
                        m->result_kind = 2;
                    off = j->timing_offset;
                    if (off < 0)
                        off = -off;
                    if (!((s8)g_JudgeWindowPerfect < off)) {
                        m->perfect = 1;
                        g_PerfectCount[s]++;
                    }
                }
            }
            if (j->judged_cmd == -1) {
                /* miss: clip chain 0x7C, 0x7D .. 0x81, then 0x7C again */
                u16 lr = m->last_result;
                j->judged_cmd = ((u32)(lr - 0x7C) < 5) ? lr + 1 : 0x7C;
                if (a[7] == 0 && (rand() & 7) == 0)
                    g_QueuedBeatSound = 0x108;
            } else {
                g_GoodCount[s]++;
            }
        }
    }
    bj->result[s] = j->judged_cmd;
    if (m->sitout_bars <= 0) {
        j->next_clip = bj->result[s];
    } else {
        if (g_CommandsStarted == 0) {
            j->next_clip = (g_SectionBeatsLeft < 4) ? 0 : -1;
        } else if (g_SectionTurn != 3 && m->recover_bars == 0) {
            j->next_clip = 0;
            if (s == ((g_TurnOwner - 1) ^ 1))
                j->next_clip = 0x7B;
        }
        bj->result[s] = 0;
    }
    /* attack/dodge commands only count in a "both" section */
    if (g_SectionTurn != 3 && (bj->result[s] == 0x6E || bj->result[s] == 0xAA)) {
        bj->result[s] = 0;
        j->judged_cmd = 0;
        j->next_clip = 0x7B;
    }
    /* classify the answer to an incoming attack */
    if (m->big_move == 0) {
        if (bj->incoming[s] == 0) {
            if (bj->result[s] == 0x6E)
                bj->launch[s] = 1;
        } else {
            s8 c = m->last_attacker;
            if (c == 7 || c == 0x0F || c == 6)
                bj->autohit[s] = 2;     /* no defence against these attackers */
            else if (bj->result[s] == 0x6E && m->perfect)
                bj->counter[s] = 1;
            else if (bj->result[s] != 0xAA)
                bj->dodge[s] = 2;       /* no defence: hit */
            else if (!m->perfect)
                bj->dodge[s] = 1;       /* imperfect dodge */
        }
    }
}

/* (part of 8009A058) an incoming attack on side s: counter (sent back one power stronger; cancelled in a
 * section's last bar), hit (3 sit-out bars, 1000 + 200 per power moves from s to the other side),
 * imperfect dodge (200 + 40 per power), perfect dodge (nothing). */
static void MatchFrame_ResolveAttack(s32 s, BarJudge *bj)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    MatchSideRec *m = &ms[s], *t;
    SideAnimRec *j = &g_SideAnim_MF[s];
    s32 tgt, pts;
    u8 eff;
    tgt = (bj->incoming[s] == 1) ? (s ^ 1) : s;     /* side holding the attack */
    t = &ms[tgt];
    if (bj->counter[s] != 0) {
        if (g_SectionBeatsLeft < 4) {
            t->attack_state = 0;
            t->attack_power = 0;
            bj->result[s] = 0;
            j->judged_cmd = 0;
            j->next_clip = 0x7B;
        } else {
            s16 bb = g_BarBeat;
            u16 b3 = g_BeatTimes_MF[bb + 3];
            t->attack_state = 2;
            t->attack_power++;
            j->next_clip = 0xAC;
            bj->result[s] = 0xAC;
            t->attack_timer = g_BeatTimes_MF[bb + 11] - b3;
            *(s16 *)(MF_ACTOR(s) + 0x1726) = g_BeatTimes_MF[bb + 7] - b3;
            Actor_StartEffect(MF_ACTOR(s), 0x15);
        }
        return;
    }
    t->attack_state = 0;
    if (bj->dodge[s] >= 2) {                /* no defence: hit */
        u8 *ta = MF_ACTOR(tgt);
        m->hit_a = 1;
        m->hit_b = 1;
        bj->result[s] = 0;
        m->last_attacker = ta[4];
        j->next_clip = g_HitReactionClip[ta[4] * 2];
        eff = g_HitReactionClip[MF_ACTOR(tgt)[4] * 2 + 1];
        if (eff != 0)
            Actor_StartEffect(MF_ACTOR(s), eff);
        bj->bars[s] = 3;
        m->recover_bars = 3;
        goto hit;
    } else if (bj->autohit[s] >= 2) {       /* attacker 6/7/15: hit without a defence test */
        u8 *ta = MF_ACTOR(tgt);
        u8 ch = ta[4];
        if (ch != 7 && ch != 0x0F && ch != 6) {
            m->hit_a = 1;
            m->hit_b = 1;
            eff = g_HitReactionClip[ta[4] * 2 + 1];
            if (eff != 0)
                Actor_StartEffect(MF_ACTOR(s), eff);
        }
        if (MF_ACTOR(s)[7] == 0)
            Dancer_StartVibration(MF_ACTOR(s));
    hit:
        m->sitout_bars = 3;
        g_BonusBars[s] = 0;
        g_ScoreFlashRequest[s ^ 1] = 1;
        pts = ((s16)t->attack_power - 1) * 200 + 1000;
        g_Score[s] -= pts;
        g_ScoreShakeRequest[s] = 1;
        g_Score[s ^ 1] += pts;
        g_QueuedBeatSound = (rand() & 1) ? 0x10A : 0x107;
    } else if (bj->dodge[s] != 0) {         /* imperfect dodge: a smaller loss */
        j->next_clip = 0xAB;
        pts = ((s16)t->attack_power - 1) * 40 + 200;
        g_Score[s] -= pts;
        g_Score[s ^ 1] += pts;
    }
    t->attack_power = 0;
}

/* (part of 8009A058) a side's points for its judged command: the command's table value, + 30 (move) /
 * 60 (special) when perfect, a miss chain's last clip 1, doubled in bonus bars; then the score tier and
 * the last result (kept for moves, specials and the miss chain; an attack/dodge/counter keeps it unless
 * the steps latch is negative). */
static void MatchFrame_AddPoints(s32 s, s32 cmd)
{
    MatchSideRec *m = &((MatchSideRec *)g_MatchSide)[s];
    u32 pts = 0;
    if ((u32)(cmd - 1) < 0x2A || (u32)(cmd - 0x32) < 0x1F) {
        pts = g_CommandPoints[cmd];
        if (m->perfect)
            pts += ((u32)(cmd - 1) < 0x2A) ? 0x1E : 0x3C;
    } else if (cmd == 0x81) {
        pts = 1;
    }
    if (g_BonusBars[s] != 0)
        pts <<= 1;
    g_Score[s] += pts;
    Score_UpdateTier(s);

    if (cmd < 0x2B || (u32)(cmd - 0x32) < 0x1F || (u32)(cmd - 0x7C) < 6) {
        m->last_result = cmd;
        m->last_perfect = m->perfect;
    } else if (g_SideAnim_MF[s].steps_latched < 0 || (cmd != 0xAA && cmd != 0x6E && cmd != 0xAC)) {
        m->last_result = 0;
        m->last_perfect = 0;
    }
}

/* (part of 8009A058) one side's result: big moves (2 bars), end poses, voices, streak reactions, special
 * flags, points (x2 bonus), the last result, special clips and the clip length. */
static inline void MatchFrame_ScoreSide(s32 s, BarJudge *bj)
{
    MatchSideRec *m = &((MatchSideRec *)g_MatchSide)[s];
    SideAnimRec *j = &g_SideAnim_MF[s];
    s32 nbars = bj->bars[s];
    u8 *a = MF_ACTOR(s);
    s32 cmd = bj->result[s], k;
    if (cmd == 0x2A || cmd == 0x28 || cmd == 0x24 || cmd == 0x1E || cmd == 0x16 ||
        cmd == 0x10 || cmd == 0x0A || cmd == 0x04 || cmd == 0x81) {
        if (g_SectionBeatsLeft < 4) {
            /* the section ends: an end pose instead */
            j->judged_cmd = 0;
            j->next_clip = rand() % g_EndPoseCount[a[4]] + 0x65;
        } else {
            /* two-bar big move */
            nbars = 2;
            m->big_move = 1;
            m->recover_bars = 2;
            m->sitout_bars = 2;
            g_SfxSide = s;
            Sfx_Play(0x0F, -1, -1, -1);
            g_BigMoveCount[s]++;
            if (cmd == 0x2A)
                g_QueuedBeatSound = 0x110;
            else if (cmd == 0x28 || cmd == 0x24 || cmd == 0x1E)
                g_QueuedBeatSound = (g_VoiceGroup[a[4]] == 1) ? Voice_BigMoveA_Group1[rand() & 3]
                                                               : Voice_BigMoveA_Other[(u32)rand() % 3];
            else if (cmd == 0x16 || cmd == 0x10 || cmd == 0x0A)
                g_QueuedBeatSound = Voice_BigMoveB_MF[(u32)rand() % 3];
        }
    } else if ((u32)(cmd - 1) < 0x2A && g_SectionBeatsLeft < 4 && m->perfect && g_NextSectionType == 0) {
        /* perfect move in the section's last bar before a type-0 section: end pose (judged_cmd is kept
         * here, unlike above) */
        j->next_clip = rand() % g_EndPoseCount[a[4]] + 0x65;
    } else if ((rand() & 7) == 0) {
        /* character voice 0x106 for some moves */
        u8 ch = a[4];
        if ((ch == 4 && (cmd == 0x0C || cmd == 0x1A)) || (ch == 2 && (cmd == 0x14 || cmd == 0x20)) ||
            (ch == 7 && (cmd == 0x0C || cmd == 0x22)))
            g_QueuedBeatSound = 0x106;
    }

    if (m->sitout_bars > 0)
        m->sitout_bars--;
    if (m->recover_bars > 0)
        m->recover_bars--;

    if ((u32)(cmd - 1) < 0x2A) {                 /* normal moves 1..42 */
        s16 st = 1;
        if (cmd == m->command_id && (u32)((u16)m->last_result - 1) < 0x2A)
            st = m->streak + 1;
        m->streak = st;
        if (m->streak >= 4) {
            k = m->streak - 4;
            if (k >= 5)
                k = 4;
            Actor_StartEffect(a, k + 0x0F);     /* streak reaction 0x0F..0x13 */
        }
    } else if ((u32)(cmd - 0x32) < 0x1F) {      /* special moves 50..80 */
        m->streak++;
        for (k = 0; k < 0x18; k++) {
            if (cmd == g_SpecialStartIds[k]) {
                m->streak = 1;
                break;
            }
        }
        if (m->streak >= 3) {
            Actor_StartEffect(a, m->streak + 0x0F);
            if (m->streak >= 4) {
                g_SfxSide = s;
                Sfx_Play(0x0F, -1, -1, -1);
            }
        }
        /* mark the special as used (QUIRK, retail: the 53.. and 65.. ranges both mark +0x0C..) */
        if ((u32)(cmd - 0x32) < 3) {
            m->special_used[cmd - 0x32] = 1;
        } else if ((u32)(cmd - 0x35) < 0x0C) {
            if ((cmd - 0x35) & 1)
                m->special_used[3 + ((cmd - 0x35) >> 1)] = 1;
        } else if (((cmd - 0x41) & 3) == 3) {
            m->special_used[3 + ((cmd - 0x41) >> 2)] = 1;
        }
        if (m->streak == 4)
            g_QueuedBeatSound = (g_VoiceGroup[a[4]] == 1) ? Voice_BigMoveA_Group1[rand() & 3]
                                                           : Voice_BigMoveA_Other[(u32)rand() % 3];
    } else if ((u32)(cmd - 0x7C) < 6) {         /* miss chain 0x7C..0x81 */
        m->streak = cmd - 0x7B;
        if (a[7] == 0) {
            if ((s16)(cmd - 0x7B) == 2)
                g_QueuedBeatSound = 0x109;
            else if ((s16)(cmd - 0x7B) == 6)
                g_QueuedBeatSound = 0x107;
        }
    } else if (j->steps_latched < 0 || (cmd != 0xAA && cmd != 0x6E && cmd != 0xAC)) {
        m->streak = 0;
    }

    MatchFrame_AddPoints(s, cmd);

    /* special-move clips: SpecialClipMap {cmd, bars, clip, 0}, unknown -> no clip */
    if ((u32)((u16)j->next_clip - 0x32) < 0x1F) {
        u8 *e = SpecialClipMap;
        s32 found = 0;
        if (e[1] != 0) {
            s16 nc = j->next_clip;
            do {
                if (e[0] == nc) {
                    nbars = e[1];
                    j->next_clip = e[2];
                    found = 1;
                    break;
                }
                e += 4;
            } while (e[1] != 0);
        }
        if (!found)
            j->next_clip = -1;
    }
    /* clip length: nbars bars from the bar's 4th beat */
    {
        s16 bb = g_BarBeat;
        j->clip_param = g_BeatTimes_MF[bb + nbars * 4 + 3] - g_BeatTimes_MF[bb + 3];
    }
}

/* (part of 8009A058) the HUD command rows: a side's row while it dances (before the first section: both),
 * otherwise its gauge x = -1; then the draw-mode reset and the gauge flash timers. */
static inline void MatchFrame_CommandRows(void)
{
    SideAnimRec *sa = g_SideAnim_MF;
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    s32 s;
    for (s = 0; s < 2; s++) {
        if (g_CommandsStarted == 0 || (g_SectionTurn & (s + 1))) {
            u8 *a = MF_ACTOR(s);
            if (a[4] != 0xFF) {
                u16 id = ms[s].command_id;
                u16 *seq;
                if (id < 0x32)
                    seq = g_CommandTableShort_MF[a[4] * 8 + g_PlayerCommandMode[s] * 2 + s][id];
                else
                    seq = g_CommandTableLong_MF[a[4] * 8 + g_PlayerCommandMode[s] * 2 + s][id - 50];
                Hud_DrawCommandRow(s ? 0x11D : 0x1E, 0x71, seq, s);
            }
        } else {
            sa[s].gauge_x = -1;
        }
    }
    Hud_AddResetDrawMode();
    if (sa[0].gauge_flash > 0)
        sa[0].gauge_flash -= (u8)g_FrameStep;
    if (sa[1].gauge_flash > 0)
        sa[1].gauge_flash -= (u8)g_FrameStep;
}

/* (part of 8009A058) the Ready/GO intro until the commands start: intro poses (two dancers of the same
 * base character take different poses), the Ready sounds at 120/180 frames, idle clips, and the
 * STAGE n / Ready / GO banners. */
static inline void MatchFrame_ReadyGo(void)
{
    SideAnimRec *sa = g_SideAnim_MF;
    s32 s;
    s32 t = g_BeatTimes_MF[(s16)g_ChartSections[-1]] - g_XaClock;     /* frames to the intro's end */
    switch (g_ReadyGoStep_MF) {
    case 0:
        for (s = 0; s < 2; s++)
            g_IntroPose[s] = rand() & 1;
        if ((u16)g_GameType < 3 && g_BaseCharacter[MF_ACTOR(0)[4]] == g_BaseCharacter[MF_ACTOR(1)[4]] &&
            g_IntroPose[0] == g_IntroPose[1])
            g_IntroPose[1] ^= 1;
        for (s = 0; s < 2; s++) {
            u8 *a = MF_ACTOR(s);
            u8 pose = g_IntroPose[s] + 0x67;        /* clip 0x67 or 0x68 */
            g_IntroPose[s] = pose;
            if ((a[4] == 1 && pose == 0x68) || ((a[4] == 8 || a[4] == 0x11) && pose == 0x67) ||
                ((a[4] == 2 || a[4] == 0x0D) && g_IntroPose[s] == 0x68)) {
                sa[s].clip_param = -1;
                sa[s].next_clip = g_IntroPose[s];
                if (a[4] == 2)
                    sa[s].pending_event = 0x4B0;
                else if (a[4] == 0x0D)
                    sa[s].pending_event = 0x8FD;
                MF_CTRL(0)[0x0D] = 1;
                MF_CTRL(1)[0x0D] = 1;
            }
        }
        {
            u8 st = g_StageObject[0];
            if (st != 9 && st != 5 && st != 0x0A && st != 1)
                LoopSfx_FadeUp(6, 0x2D);
        }
        g_ReadyGoStep_MF = 1;
        /* fall through */
    case 1:
        if (t < 0x1E4) {
            for (s = 0; s < 2; s++) {
                sa[s].clip_param = 0xF8000000;
                sa[s].next_clip = g_IntroPose[s];
            }
            g_ReadyStarted = 1;
            g_ReadyGoSfxIndex = 0;
            g_ReadyGoFrames = 0;
            Sfx_Play(0x4000, -1, -1, -1);
            LoopSfx_FadeDown(0x32, 0x0F);
            g_ReadyGoStep_MF = 2;
        }
        break;
    case 2: {
        u32 frames;
        MF_CTRL(0)[0x0D] = 0;
        MF_CTRL(1)[0x0D] = 0;
        frames = g_ReadyGoFrames + g_FrameStep;
        g_ReadyGoFrames = frames;
        if (g_ReadyGoSfxIndex < 2) {
            u8 k = g_ReadyGoSfxIndex;
            if (!(frames < ReadyGo_SfxTime[k])) {   /* {120, 180} frames: sounds 0x4001, 0x4002 */
                g_ReadyGoSfxIndex = k + 1;
                Sfx_Play(ReadyGo_SfxId[k], -1, -1, -1);
            }
        }
        if (g_CommandsStarted != 0)
            g_ReadyGoStep_MF = -1;
        break;
    }
    default:
        break;
    }
    if (g_ReadyGoStep_MF >= 0) {
        /* idle clip 0x6A once a side's clip has ended */
        for (s = 0; s < 2; s++) {
            if ((Actor_GetAnimStatus(MF_CTRL(s)) & 1) && sa[s].next_clip < 0) {
                sa[s].next_clip = 0x6A;
                sa[s].clip_param = 0xF8000000;
            }
        }
    }
    if (t > 0) {
        if (g_BeatIndex > 0 && g_SectionBeatsLeft < 2)
            Hud_DrawBanner_80092B28();              /* GO */
        else if (g_BeatIndex > 0 && g_SectionBeatsLeft < 5)
            Hud_DrawBanner_80092A10();              /* Ready */
        else if (g_GameType == 1 && t >= 0x0F && t < 0x258)
            Hud_DrawStageNumber(g_StagesCleared + 1);
    }
}

/* (part of 8009A058) step 4, the song end: idle clips while the result is decided (Practice: the active
 * side's clip end -> step 5), then from sub-step 6 the result poses (g_ResultClip_MF) -> step 5. */
static inline void MatchFrame_SongEnd(void)
{
    SideAnimRec *sa = g_SideAnim_MF;
    s32 s;
    if (g_FlowSubStep < 3) {
        s32 ended = 0;
        for (s = 0; s < 2; s++) {
            s32 st = Actor_GetAnimStatus(MF_CTRL(s));
            if (st & 1) {
                ended |= s + 1;
                if (!(st & 2)) {
                    sa[s].next_clip = 0x6A;
                    sa[s].clip_param = 0xF8000000;
                }
            }
        }
        if (g_GameType == 3 && (ended & ((s8)g_ActiveSide + 1)))
            g_FlowStep = 5;
    } else if (g_FlowSubStep >= 6) {
        u8 *stage = g_StageObject;
        for (s = 0; s < 2; s++) {
            u8 st = stage[0];
            if (st != 0 && st != 5 && st != 3 && st != 0x0B) {
                *(s32 *)(MF_CTRL(s) + 0x38) = 0x7FFFFFFF;
                *(s32 *)(MF_CTRL(s) + 0x84) = 0x7FFFFFFF;
            }
            sa[s].clip_param = 0xF8000000;
            sa[s].next_clip = g_ResultClip_MF[s];
        }
        g_FlowStep = 5;
        g_ResultPosesStarted = 1;
    }
}

/* (part of 8009A058) step 7: Fever Time (mode 1: the winner dances a routine clip 0xA0+, character 11's
 * events) or the shared dance (both dancers at the dancer's placement, then the loser's reaction 0xBA);
 * sub-step 3 waits for the clip end (Fever Time: random winner voices) -> sub-step 4. */
static inline void MatchFrame_Fever(void)
{
    SideAnimRec *sa = g_SideAnim_MF;
    s32 sub = g_FlowSubStep, next = -1;
    if (sub == 1) {
        if (g_FeverMode == 1) {
            s32 r = rand();
            s32 w = g_MatchWinner - 1;
            u8 *wa = MF_ACTOR(w), *la;
            sa[w].next_clip = r % g_FeverClipCount[wa[4]] + 0xA0;
            sa[g_MatchWinner - 1].clip_param = g_BeatTimes_MF[32] - g_BeatTimes_MF[0];
            wa = MF_ACTOR(g_MatchWinner - 1);
            if (wa[4] == 0x0B)
                Actor_SendEvent(wa, 0x848);
            if (g_StageObject[0] == 0x0B) {
                s32 ls = (g_MatchWinner - 1) ^ 1;
                la = MF_ACTOR(ls);
                if (la[4] == 0x0B && g_Stage11Side == ls) {
                    sa[ls].next_clip = 0;
                    sa[ls].clip_param = g_BeatTimes_MF[4] - g_BeatTimes_MF[0];
                    la[3] = 0;
                    Actor_SendEvent(MF_ACTOR(ls), 0x852);
                }
            }
            next = 3;
        } else {
            /* shared dance: both words of the other side's actor entry get the dancer's placement */
            u8 *d = g_FeverDancer;
            s32 i, base, r, len;
            for (i = 0; i < 2; i++) {
                u8 *o = g_Actors[(d[5] ^ 1) * 2 + i];
                if (o != 0) {
                    *(u32 *)(o + 0x824) = *(u32 *)(d + 0x824);
                    *(u32 *)(o + 0x828) = *(u32 *)(d + 0x828);
                    *(u32 *)(o + 0x82C) = *(u32 *)(d + 0x82C);
                    *(u32 *)(o + 0x820) = *(u32 *)(d + 0x820);
                }
            }
            base = 0;
            if ((MF_ACTOR(0)[4] == 0x0A || MF_ACTOR(0)[4] == 0x0E) &&
                (MF_ACTOR(1)[4] == 0x0A || MF_ACTOR(1)[4] == 0x0E))
                base = 10;
            r = rand();
            g_FeverWaitFrames = 0;
            g_FlowSubStep = 2;
            len = g_BeatTimes_MF[32] - g_BeatTimes_MF[0];
            sa[0].clip_param = len;
            sa[1].clip_param = len;
            sa[0].next_clip = base + (r % 3) * 2 + 0xB4;
            sa[1].next_clip = base + (r % 3) * 2 + 0xB5;
        }
    } else if (sub == 2) {
        /* shared dance: P1's clip ended + 60 frames: the loser reacts (0xBA) */
        if (Actor_GetAnimStatus(MF_CTRL(0)) & 1) {
            u32 n = g_FeverWaitFrames + g_FrameStep;
            g_FeverWaitFrames = n;
            if (!(n < 0x3C)) {
                if (g_MatchWinner == 1) {
                    sa[1].next_clip = 0xBA;
                    sa[1].clip_param = 0xF8000000;
                } else if (g_MatchWinner == 2) {
                    sa[0].next_clip = 0xBA;
                    sa[0].clip_param = 0xF8000000;
                }
                next = 3;
            }
        }
    } else if (sub == 3) {
        u8 *ctrl;
        if (g_FeverMode == 1) {
            s32 i;
            for (i = 0; i < g_FrameStep; i++) {
                if ((rand() & 0x3F) == 0)
                    Hiro_PlayVoice(g_MatchWinner - 1);
            }
        }
        if (g_FeverMode == 1)
            ctrl = MF_CTRL(g_MatchWinner - 1);
        else
            ctrl = MF_CTRL((g_MatchWinner - 1) & 1);
        if (Actor_GetAnimStatus(ctrl) & 1)
            next = 4;
    }
    if (next >= 0)
        g_FlowSubStep = next;
}

/* (part of 8009A058) the clip requests per side (forced clip, next clip with its pending event, or none;
 * Fever Time: only the dancer animates), the queued voice, the score panel pulse and the HUD. */
static void MatchFrame_Flush(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    SideAnimRec *sa = g_SideAnim_MF;
    s32 s;
    Exe_FrameUpdateA();
    Exe_FrameUpdateB();
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s];
        SideAnimRec *j = &sa[s];
        u8 *a = MF_ACTOR(s);
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        if (!(g_StageObject[0] == 0x0B || g_FeverMode == 2 || g_FlowStep != 7 || g_FlowSubStep < 2 ||
              s == g_MatchWinner - 1))
            continue;
        if (m->force_clip >= 0) {
            Actor_RequestClip(MF_CTRL(s), 5, m->force_clip, 0x1000, 0xF8000000);
            m->force_clip = -1;
        } else if (j->next_clip >= 0) {
            s16 ev;
            Actor_RequestClip(MF_CTRL(s), 1, j->next_clip, 0x1000, j->clip_param);
            ev = j->pending_event;
            j->cur_clip = j->next_clip;
            j->next_clip = -1;
            if (ev > 0) {
                Actor_SendEvent(a, ev);
                j->pending_event = 0;
            }
        } else {
            Actor_RequestClip(MF_CTRL(s), 0, 0, 0x1000, 0);
        }
    }
    Sfx_PlayQueuedOnBeat();
    g_ScorePanelPulse[0] = 0;
    g_ScorePanelPulse[1] = 0;
    if (g_BonusBars[0] != 0)
        g_ScorePanelPulse[0] = 1;
    if (g_BonusBars[1] != 0)
        g_ScorePanelPulse[1] = 1;
    Hud_DrawMatchOverlay();
}

/* 8009D594 (200 B) Retail: leave a VS match. A challenger match the challenger won hands the 1P game
 * to that side (total score reset) and returns to state 14; otherwise back to the VS select (state 33 ->
 * mode 2, state 16). */
void VsMatch_Exit(void)
{
    Frame_EndCleanup();
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
    if (g_ChallengerFlag != 0 && g_MatchWinner != 0) {
        u8 other = g_ActiveSide ^ 1;
        if ((s8)other + 1 == g_MatchWinner) {
            g_ActiveSide = other;
            g_TotalScore = 0;
        }
        g_GlobalState = 0xE;
    } else {
        g_GlobalState = 0x21;
        g_NextOverlayMode = 2;
        g_NextState = 0x10;
    }
}

void Xa_Update(s32 wait_start);      /* 80035AA8 */
void Sound_UpdateVoiceSlots(void);   /* 8002CFCC */
void Frame_Begin(void);              /* 8002C7F0 */
void LoopSfx_UpdateFade(void);
void VsMatch_LoadScene(void);
void Match_UpdateFrame(void);
extern u16 D_8005FD62, D_8005FD6A;   /* g_Pad +2 / +0xA: pressed buttons of side 0 / 1 */
void Pause_CheckOpen(void) __attribute__((noinline));
void VsMatch_Exit(void) __attribute__((noinline));

/* 8009D65C (348 B) Retail: state 19, VS every frame. Phase 0 loads the scene, phase 1 runs the match
 * (pause check before step 4); at the result (step 6 sub-step >= 2, or step 7) Start on a winning side's pad
 * (winner bit 0 = side 0, bit 1 = side 1, so both on a draw) -> phase 2, which leaves the match. */
/* one shared epilogue instead of tail calls: the routine is pinned and must fit its retail size */
void VsMatch_Update(void) __attribute__((optimize("no-optimize-sibling-calls")));
void VsMatch_Update(void)
{
    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
    switch (g_FlowPhase) {
    case 0:
        VsMatch_LoadScene();
        break;
    case 1:
        Match_UpdateFrame();
        if (g_MatchMusicStarted != 0) {
            if (g_FlowStep < 4)
                Pause_CheckOpen();
            if ((g_FlowStep == 6 && g_FlowSubStep >= 2) || g_FlowStep == 7) {
                u8 w = g_MatchWinner;
                u32 pressed = (w & 1) ? D_8005FD62 : 0;
                if (w & 2)
                    pressed |= D_8005FD6A;
                if (pressed & 0x800)
                    g_FlowPhase = 2;
            }
        }
        break;
    case 2:
        VsMatch_Exit();
        break;
    }
}

/* 8009D7B8 (108 B) Retail: state 18. */
void VsMatch_Init(void)
{
    g_GameType = 2;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_RetryRequested = 0;
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_GlobalState = 0x13;
}

extern u8 D_80052E14[];              /* Practice scene stage for stage ids 12.. */
extern u8 *g_SideWorkBuffer[2];      /* per side: the practice record */

/* 8009D824 (736 B) Retail: Practice phase 0, load the scene (steps, as VsMatch_LoadScene). Step 1 packs only
 * the active side's character (+0x20 for costume 1; the other side 0xFF); stage ids from 12 map through
 * D_80052E14. Step 3 takes the other side's work buffer as the practice record (count +0x800 = 0). */
void Practice_LoadScene(void)
{
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if ((s8)g_RetryRequested != 0) {
            g_FlowStep = 3;
            break;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        /* fall through */
    case 1: {
        s32 c;
        Frame_ResetGraphics();
        Match_LoadSharedArchive(D_800DDF88, D_800DDF98);
        if ((s8)g_ActiveSide == 0) {
            c = g_PlayerCharacter[0];
            if (g_PlayerCostume[0] == 1)
                c += 0x20;
            g_PackedPlayer = c;
            D_8008A319 = 0xFF;
        } else {
            c = g_PlayerCharacter[1];
            if (g_PlayerCostume[1] == 1)
                c += 0x20;
            D_8008A319 = c;
            g_PackedPlayer = 0xFF;
        }
        g_SceneStage = *(u8 *)&g_StageId;
        if (g_SceneStage >= 0xC)
            g_SceneStage = D_80052E14[g_SceneStage - 0xC];
        g_SceneParam310 = D_800DDF98;
        g_SceneParam314 = D_80155234;
        g_SceneParam304 = D_8009F3C0;
        Scene_LoadStep(0);
        g_FlowStep = 2;
    }
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        break;
    case 3: {
        u8 *rec;
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        rec = g_SideWorkBuffer[(s8)(g_ActiveSide ^ 1)];
        g_PracticeRecord = rec;
        *(s32 *)(rec + 0x800) = 0;
        Camera_InitMatch();
        Actor_BindData(g_SideAnimCtrl, g_Actors[0]);
        Actor_BindData(g_SideAnimCtrl + 0x98, g_Actors[2]);
        Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[1]);
        Actor_BindData(g_SideAnimCtrl + 0xE4, g_Actors[3]);
        Chart_Load(*g_StageObject);
        *(s16 *)(g_SideAnim + 0x18) = 0x6A;
        *(s32 *)(g_SideAnim + 0x1C) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x20) = 0;
        *(s16 *)(g_SideAnim + 0x3C) = 0x6A;
        *(s32 *)(g_SideAnim + 0x40) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x44) = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_RetryRequested = 0;
        g_FlowPhase = 1;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        break;
    }
    }
}

extern s16 Practice_HudColumnX[2];   /* 8009EDF8: side 1 reads past the image end (retail quirk) */
extern const char Str_POINTS[], Str_REST_TIMES[];
s32 Font_DrawNumber(s32 r, s32 g, s32 b, s32 x, s32 y, s32 font, s32 a6, s32 a7, s32 value);  /* 8001FC48: returns the width */
const char Str_LEVEL[8] = "LEVEL";   /* 8008F7FC */

/* 8009DB04 (516 B) Retail: the Practice side column: LEVEL (score tier + 1), POINTS, and REST TIMES =
 * min(beats - look-ahead beat + 1, beats - the last section's start) in bars, (n + 2) >> 2 (arithmetic). */
void Practice_DrawHud(void)
{
    s32 x = Practice_HudColumnX[(s8)g_ActiveSide];
    s32 beats, rest, last;
    Font_DrawText(0x80, 0x80, 0x80, x, 0x3C, 0x11, 0, 1, Str_LEVEL);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0x50, 0x12, 0, 1,
                    *(u16 *)(g_MatchSide + (s8)g_ActiveSide * 0x32 + 0x1C) + 1);
    Font_DrawText(0x80, 0x80, 0x80, x, 0x6E, 0x11, 0, 1, Str_POINTS);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0x82, 0x12, 0, 1, g_Score[(s8)g_ActiveSide]);
    beats = g_ChartTotalBeats;
    rest = beats - g_BeatAheadIndex + 1;
    last = beats - ((s16 *)g_ChartSections)[-1];
    if (last < rest)
        rest = last;
    Font_DrawText(0x80, 0x80, 0x80, x, 0xA0, 0x11, 0, 1, Str_REST_TIMES);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0xB4, 0x12, 0, 1, (rest + 2) >> 2);
}

/* 8009DD08 (160 B) Retail: restart the stage's XA track for the replay, then wait until the stream
 * position passes the snapshot taken at the request (unsigned compare) -> result step 1. */
void PracticeResult_StartReplayMusic(void)
{
    s16 playing = g_XaTrackPlaying;
    g_XaClock = 0;
    if (playing == -1) {
        u8 stage = g_SceneStage;
        g_XaWaitStart = 1;
        Xa_ApplyTrackVolume(stage);
        Xa_Play(stage, 0);
        g_XaStartSnapshot = g_XaStartPos;
    } else if (g_XaStartSnapshot < g_XaCurPos) {
        g_XaWaitStart = 0;
        g_FlowStep = 1;
    }
}

/* 8009DDA8 (44 B) Retail: when the replay's XA track has ended, clear the record's playing word (+0x804)
 * and return to result step 0. */
void PracticeResult_WaitReplayEnd(void)
{
    if (g_XaTrackPlaying == -1) {
        *(s32 *)(g_PracticeRecord + 0x804) = 0;
        g_FlowStep = 0;
    }
}

/* 8009DDD4 (12 B) Retail. */
void PracticeResult_ResetChoice(void)
{
    g_PauseChoice = 0;
}

INCLUDE_RODATA(const s32, "game_flow", Str_POINTS);

INCLUDE_RODATA(const s32, "game_flow", Str_REST_TIMES);

const char Str_RESULT[8] = "RESULT";                       /* 8008F818 */
const char Str_FINISH_COMBO[16] = "FINISH COMBO";           /* 8008F820 */
const char Str_DANCE_RATE[12] = "DANCE RATE";               /* 8008F830 */
const char Str_Percent[4] = "%";                            /* 8008F83C */
const char Str_JUST_COMMAND_RATE[20] = "JUST COMMAND RATE"; /* 8008F840 */
const char Str_RETRY_Result[8] = "RETRY";                   /* 8008F854 */
const char Str_QUIT_Result[8] = "QUIT";                     /* 8008F85C */
extern s32 g_BigMoveCount[2], g_GoodCount[2], g_DanceRateTotal[2], g_PerfectCount[2], g_JustCommandTotal[2];
void Match_ReplayReset(void);        /* 80031E70 */

/* 8009DDE0 (1296 B) Retail: the Practice result screen: RESULT, FINISH COMBO (big moves), DANCE RATE and
 * JUST COMMAND RATE (100 x good / total and 100 x perfect / just-command total, signed; the "%" follows at
 * the number's returned width + 122), POINTS. Left (0x8000) picks RETRY, right (0x2000) QUIT (both: no
 * change; a change sounds 0x18); the choice draws bright. Circle/Start (0x840): phase/step/sub-step 0, frame
 * cleanup, sound 0x17; RETRY replays (retry flag), QUIT leaves for the title menu (state 33 -> mode 4,
 * state 6). */
void PracticeResult_DrawAndInput(void)
{
    s32 rate, w;
    u16 pressed;
    s8 old;
    u8 c;
    Font_DrawText(0x80, 0x80, 0x80, 0xC8, 0x18, 0x13, 0, 1, Str_RESULT);
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x32, 0x11, 0, 1, Str_FINISH_COMBO);
    Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x40, 0x12, 0, 1, g_BigMoveCount[(s8)g_ActiveSide]);
    rate = (g_GoodCount[(s8)g_ActiveSide] * 100) / g_DanceRateTotal[(s8)g_ActiveSide];
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x56, 0x11, 0, 1, Str_DANCE_RATE);
    w = Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x64, 0x12, 0, 1, rate);
    Font_DrawText(0x80, 0x80, 0x80, (s16)(w + 0x7A), 0x64, 0x12, 0, 1, Str_Percent);
    rate = (g_PerfectCount[(s8)g_ActiveSide] * 100) / g_JustCommandTotal[(s8)g_ActiveSide];
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x7A, 0x11, 0, 1, Str_JUST_COMMAND_RATE);
    w = Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x88, 0x12, 0, 1, rate);
    Font_DrawText(0x80, 0x80, 0x80, (s16)(w + 0x7A), 0x88, 0x12, 0, 1, Str_Percent);
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x9E, 0x11, 0, 1, Str_POINTS);
    Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0xAC, 0x12, 0, 1, g_Score[(s8)g_ActiveSide]);
    pressed = g_Pad[(s8)g_ActiveSide * 4 + 1];
    old = (s8)g_PauseChoice;
    if ((pressed & 0xA000) != 0xA000) {
        if (pressed & 0x8000)
            g_PauseChoice = 0;
        else if (pressed & 0x2000)
            g_PauseChoice = 1;
    }
    if (old != (s8)g_PauseChoice)
        Sfx_Play(0x18, -1, -1, -1);
    c = (s8)g_PauseChoice != 0 ? 0x40 : 0x80;
    Font_DrawText(c, c, c, 0x78, 0xC8, 0x14, 0, 1, Str_RETRY_Result);
    c = (s8)g_PauseChoice != 0 ? 0x80 : 0x40;
    Font_DrawText(c, c, c, 0x12C, 0xC8, 0x14, 0, 1, Str_QUIT_Result);
    if (pressed & 0x840) {
        g_FlowPhase = 0;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        Frame_EndCleanup();
        if ((s8)g_PauseChoice == 0) {
            Sfx_StopAll();
            Sfx_Play(0x17, -1, -1, -1);
            g_RetryRequested = 1;
            Match_ReplayReset();
        } else {
            Sound_CloseBanksFrom(2);
            Sfx_Play(0x17, -1, -1, -1);
            g_UnknownE6B4 = 1;
            Sound_SetMixLevel(0, 0);
            g_GlobalState = 0x21;
            g_NextOverlayMode = 4;
            g_NextState = 6;
        }
    }
}

extern s32 g_PracticeResultFade;     /* 801CC504 */
void Exe_FrameUpdateA(void);         /* 8001361C */
void Exe_FrameUpdateB(void);         /* 8002F1EC */
void SetTile(void *p);
void SetSemiTrans(void *p, s32 abe);
void Actor_RequestClip(void *ctrl, s32 mode, s32 clip, s32 speed, s32 data);   /* 80027B10 */
void PracticeResult_StartReplayMusic(void) __attribute__((noinline));
void PracticeResult_WaitReplayEnd(void) __attribute__((noinline));
void PracticeResult_DrawAndInput(void) __attribute__((noinline));

/* 8009E2F0 (632 B) Retail: Practice result every frame. Step 0 restarts the replay music, step 1 waits for
 * its end; the frame updates and the result screen run, the fade (+4 per frame step, max 64) darkens the
 * screen with a semi-transparent 512x240 tile (+ its DR_TPAGE) on ordering-table slot 0. During the replay
 * (step 1) the next recorded clip of the record (+0x800 count, +0x804 index, 8-byte entries: frame, clip,
 * data) plays on the active side once the XA clock reaches its frame; otherwise the side gets clip request
 * mode 0. */
void PracticeResult_Update(void)
{
    s32 clip = -1, data;
    u32 *p, *t, *ot;
    u8 fade;
    switch (g_FlowStep) {
    case 0:
        PracticeResult_StartReplayMusic();
        break;
    case 1:
        PracticeResult_WaitReplayEnd();
        break;
    }
    Exe_FrameUpdateA();
    Exe_FrameUpdateB();
    PracticeResult_DrawAndInput();
    g_PracticeResultFade += g_FrameStep * 4;
    if (g_PracticeResultFade > 0x40)
        g_PracticeResultFade = 0x40;
    p = (u32 *)g_PrimNext;
    t = p + 2;
    g_PrimNext = (u8 *)(t + 4);
    SetDrawTPage(p, 1, 1, 0x40);
    SetTile(t);
    SetSemiTrans(t, 1);
    fade = (u8)g_PracticeResultFade;
    *(s16 *)((u8 *)t + 0xE) = 0xF0;
    *(s16 *)((u8 *)t + 0xC) = 0x200;
    ((u8 *)t)[6] = fade;
    ((u8 *)t)[5] = fade;
    ((u8 *)t)[4] = fade;
    *(s16 *)((u8 *)t + 8) = 0;
    *(s16 *)((u8 *)t + 0xA) = 0;
    ot = g_OrderingTableTop;
    t[0] = (t[0] & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u32)t & 0xFFFFFF);
    p[0] = (p[0] & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    if (g_FlowStep == 1) {
        u8 *rec = g_PracticeRecord;
        s32 i = *(s32 *)(rec + 0x804);
        if (i < *(s32 *)(rec + 0x800)) {
            u8 *e = rec + i * 8;
            if (!(g_XaClock < *(u16 *)e)) {
                clip = *(s16 *)(e + 2);
                data = *(s32 *)(e + 4);
                *(s32 *)(rec + 0x804) = i + 1;
            }
        }
    }
    if (clip >= 0)
        Actor_RequestClip(g_SideAnimCtrl + (s8)g_ActiveSide * 0x98, 1, clip, 0x1000, data);
    else
        Actor_RequestClip(g_SideAnimCtrl + (s8)g_ActiveSide * 0x98, 0, 0, 0x1000, 0);
}

/* 8009E568 (104 B) Retail: leave Practice for the title menu (state 33 -> mode 4, state 6). */
void Practice_ExitToMenu(void)
{
    Frame_EndCleanup();
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
    g_GlobalState = 0x21;
    g_NextOverlayMode = 4;
    g_NextState = 6;
}

void Practice_LoadScene(void) __attribute__((noinline));
void Practice_DrawHud(void) __attribute__((noinline));
void PracticeResult_ResetChoice(void) __attribute__((noinline));
void PracticeResult_Update(void) __attribute__((noinline));
void Practice_ExitToMenu(void) __attribute__((noinline));
/* one shared epilogue instead of tail calls: the routine is pinned and must fit its retail size */
void Practice_Update(void) __attribute__((optimize("no-optimize-sibling-calls")));

/* 8009E5D0 (732 B) Retail: state 23, Practice every frame. Phase 0 loads the scene; phase 1 runs the match:
 * the side column (unpaused), the pause check; while the XA stream runs, each new clip of the active side
 * (+0x1A >= 0 of its 0x24-byte animation record) is recorded (XA clock, clip, +0x1C) into the practice
 * record. From step 4 the comment plays once (slot 14: 0x4C01 below 15000/256 x scoring beats, 0x4C00 below
 * 21000/256 x, else 0x4C02; signed). Unpaused at the match end -> phase 2 (replay index 0, fade 0). Phase 2
 * is the result, phase 3 leaves for the menu. */
void Practice_Update(void)
{
    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
    switch (g_FlowPhase) {
    case 0:
        Practice_LoadScene();
        break;
    case 1:
        Match_UpdateFrame();
        if (g_MatchMusicStarted == 0)
            break;
        if (g_PauseActive == 0)
            Practice_DrawHud();
        Pause_CheckOpen();
        if (g_XaWaitStart == 0 && *(s16 *)(g_SideAnim + (s8)g_ActiveSide * 0x24 + 0x1A) >= 0) {
            u8 *rec = g_PracticeRecord;
            u8 *e = rec + *(s32 *)(rec + 0x800) * 8;
            *(s16 *)e = g_XaClock;
            *(u16 *)(e + 2) = *(u16 *)(g_SideAnim + (s8)g_ActiveSide * 0x24 + 0x1A);
            *(s32 *)(e + 4) = *(s32 *)(g_SideAnim + (s8)g_ActiveSide * 0x24 + 0x1C);
            *(s32 *)(rec + 0x800) += 1;
        }
        if (g_PracticeCommentPlayed == 0 && g_FlowStep >= 4) {
            s32 beats = g_ChartScoringBeats;
            s32 score = (s32)g_Score[(s8)g_ActiveSide];
            s32 id;
            if (score < (beats * 15000) / 256)
                id = 0x4C01;
            else if (score < (beats * 21000) / 256)
                id = 0x4C00;
            else
                id = 0x4C02;
            Sfx_PlayInSlot(0xE, id, -1, -1, -1);
            g_PracticeCommentPlayed = 1;
        }
        if (g_PauseActive == 0 && g_MatchFinished != 0) {
            *(s32 *)(g_PracticeRecord + 0x804) = 0;
            PracticeResult_ResetChoice();
            g_FlowPhase = 2;
            g_FlowStep = 0;
            g_PracticeResultFade = 0;
        }
        break;
    case 2:
        PracticeResult_Update();
        break;
    case 3:
        Practice_ExitToMenu();
        break;
    }
}

/* 8009E8AC (116 B) Retail: state 22. */
void Practice_Init(void)
{
    g_GameType = 3;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_RetryRequested = 0;
    g_PracticeCommentPlayed = 0;
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_GlobalState = 0x17;
}
