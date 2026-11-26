#include "common.h"
#include "game_flow.h"

extern u8 g_HudSprites[] __attribute__((aligned(4)));   /* HUD sprite table: +0xE/+0xF u/v base, +0x16 tpage, +0xA4/+0xD4 cluts */
extern u8 D_8009EE80[] __attribute__((aligned(4)));   /* lamp meter: three 0x4C-byte lanes, then state bytes +0xE4..+0xEC */
extern u8 g_LampMatchPlayers;
extern u8 g_LampMatchLatched;
void *memset(void *p, s32 c, u32 n);
s32 rand(void);

/* 8008F864 (472 B) Retail: reset the lamp meter (0xEE bytes). Practice: only +0xE8/+0xE9 = 1, +0xEA = 0.
 * Otherwise each of the three lanes gets 1..3 lamps (rand() % 3 + 1, current and target count +0x49/+0x48);
 * when lanes 1 and 2 match, lane 1 or 2 (rand) moves to its count % 3 + 1. Every lamp's state (+0x2E,
 * 12-byte stride) starts at 6. */
void LampMeter_Init(void)
{
    u8 *m = D_8009EE80;
    s32 i, j;
    memset(m, 0, 0xEE);
    g_LampMatchPlayers = 0;
    g_LampMatchLatched = 0;
    if (g_GameType == 3) {
        m[0xE8] = 1;
        m[0xE9] = 1;
        m[0xEA] = 0;
        return;
    }
    for (i = 0; i < 3; i++) {
        u8 n = rand() % 3 + 1;
        m[i * 0x4C + 0x49] = n;
        m[i * 0x4C + 0x48] = n;
    }
    {
        u8 a = m[0x94], b = m[0xE0];
        m[0xEA] = 1;
        m[0xE5] = 0;
        m[0xE4] = 0;
        m[0xE7] = 0;
        m[0xE6] = 0;
        m[0xE8] = 0;
        m[0xE9] = 0;
        m[0xEB] = 0;
        m[0xEC] = 5;
        if (a == b) {
            u8 *lane = m + (rand() % 2 + 1) * 0x4C;
            u8 n = lane[0x48] % 3 + 1;
            lane[0x49] = n;
            lane[0x48] = n;
        }
    }
    for (i = 0; i < 3; i++) {
        u8 *lane = m + i * 0x4C;
        lane[0x4A] = 0;
        lane[0x4B] = 0;
        for (j = 0; j < lane[0x49]; j++)
            lane[0x2E + j * 12] = 6;
    }
}

INCLUDE_RODATA(const s32, "game_flow", D_8008F6C0);

extern u8 LampFinaleDelay[];         /* 8009E928: two 3x3 tables of fly-out delays */
extern s16 g_SinTable[];             /* 4096 entries, 4096 = 1.0 */
void PolyFT4_DrawRotScaledCentered(s32 r, s32 g, s32 b, s32 x, s32 y, s32 u, s32 v, s32 clut, s32 w, s32 h,
                                   s32 tpage, s32 scale, s32 angle, u32 *ot);

extern u8 LampFlyoffDir[];           /* 8009E920: two rows of three spin directions */

/* 8008FA3C (2940 B) Retail: the per-frame lamp-meter handler. A lane chosen by a side's hit (+0xE4 / +0xE5 =
 * 6 + lane) rotates its target count (+0x48, 1..3) and lights one more lamp (+0x49, the new lamp's state 3);
 * a lane already holding three lamps instead queues a clear (+0x4A) and launches its three fly-off records
 * (+0x4B, records at +0/+0xC/+0x18 state 1). The second side's hit on the same lane as the first lights its lamp
 * in state 1 and launches nothing. After any hit: when all three targets match, the match is on (+0xE8) with
 * the hitters' lanes (+0xE6/+0xE7 = pick / 6); both picks clear. Then per lane: the fly-off records spin out
 * (states 1-3; the first record also empties the lit lamps, refilling as many as were queued with states
 * 3, 1, -1...) and stop after three finish (state 4); the lit lamps flash in (1-2), pulse (3-4: scale 2 - 2 cos,
 * 5: 2 - sin), the third lamp ending its pulse with a clear queued relaunches the fly-offs, and steady lamps
 * (6) are counted. With the match on, it is decided (+0xE9) once every lane's steady count equals its target.
 * Retail quirks kept: state 1 of a fly-off clears +0 (not its timer +2), and fly-off state 3 spins by
 * +0xB * frame step^2 * 32. */
void LampMeter_Update(void)
{
    u8 *m = D_8009EE80;
    u8 u0 = g_HudSprites[0xE] + 0xF0, v0 = g_HudSprites[0xF] + 0xF8;
    u8 steady[3];
    u8 *lane, *lamp;
    s32 l, j, n;
    if (m[0xE4] >= 6) {
        lane = m + (m[0xE4] - 6) * 0x4C;
        lane[0x48] = lane[0x48] % 3 + 1;
        n = lane[0x49];
        if (n == 3) {
            lane[0x4B] = 1;
            lane[0x22] = 1;
            lane[0x16] = 1;
            lane[0x0A] = 1;
            lane[0x4A]++;
        } else {
            lane[0x49] = n + 1;
            lane[0x22 + (u8)(n + 1) * 12] = 3;
        }
    }
    if (m[0xE5] >= 6) {
        lane = m + (m[0xE5] - 6) * 0x4C;
        lane[0x48] = lane[0x48] % 3 + 1;
        n = lane[0x49];
        if (n == 3) {
            lane[0x4A]++;
            if (m[0xE4] != m[0xE5]) {
                lane[0x4B] = 1;
                lane[0x22] = 1;
                lane[0x16] = 1;
                lane[0x0A] = 1;
            }
        } else {
            lane[0x49] = n + 1;
            lamp = lane + (u8)(n + 1) * 12 + 0x18;
            lamp[0xA] = 3;
            if (m[0xE4] == m[0xE5])
                lamp[0xA] = 1;
        }
    }
    if ((m[0xE4] | m[0xE5]) != 0) {
        if (m[0x48] == m[0x94] && m[0x48] == m[0xE0]) {
            u8 a = m[0xE4], b = m[0xE5];
            m[0xE8] = 1;
            m[0xE6] = a / 6;
            m[0xE7] = b / 6;
        }
        m[0xE4] = 0;
        m[0xE5] = 0;
    }
    for (l = 0; l < 3; l++) {
        u8 finished = 0;
        s32 r;
        lane = m + l * 0x4C;
        r = rand() & 1;
        for (j = 0; j < lane[0x4B] * 3; j++) {
            s16 x = l * 16 + 0xEF;
            s16 y = 219 - j * 7;
            u16 clut = *(u16 *)(g_HudSprites + 0x44) + ((l + 1) << 6);
            s16 m1, t, dur, rot;
            lamp = lane + j * 12;
            switch (lamp[0xA]) {
            case 1:
                *(s16 *)(lamp + 4) = 8;
                *(s16 *)(lamp + 0) = 0;
                *(s16 *)(lamp + 8) = 0;
                lamp[0xB] = LampFlyoffDir[j + r * 3];
                lamp[0xA]++;
                if (lane[0x4A] != 0) {
                    lane[0x49] = 0;
                    lane[0x46] = 0;
                    lane[0x3A] = 0;
                    lane[0x2E] = 0;
                    do {
                        n = lane[0x49];
                        lane[0x2E + n * 12] = 3 - n * 2;
                        lane[0x4A]--;
                        lane[0x49] = n + 1;
                    } while (lane[0x4A] != 0);
                }
                /* fall through */
            case 2:
                m1 = (j + 1) * (lamp[0xB] << 3);
                t = *(s16 *)(lamp + 2);
                dur = *(s16 *)(lamp + 4);
                rot = (*(u16 *)(lamp + 8) + lamp[0xB] * (g_FrameStep << 5)) & 0xFFF;
                *(s16 *)(lamp + 8) = rot;
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)(x + (m1 * t) / dur), (s16)(y - (t << 4) / dur),
                                              u0, v0, clut, 0xF, 6, *(u16 *)(g_HudSprites + 0x16), 0x1000,
                                              *(s16 *)(lamp + 8), g_OrderingTableTop);
                t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                *(s16 *)(lamp + 2) = t;
                if (t >= *(s16 *)(lamp + 4)) {
                    *(s16 *)(lamp + 2) = 0;
                    *(s16 *)(lamp + 4) = 0x18;
                    lamp[0xA]++;
                }
                break;
            case 3:
                m1 = (j + 1) * (lamp[0xB] << 3);
                t = *(s16 *)(lamp + 2);
                dur = *(s16 *)(lamp + 4);
                rot = (*(u16 *)(lamp + 8) + lamp[0xB] * (g_FrameStep << 5) * g_FrameStep) & 0xFFF;
                *(s16 *)(lamp + 8) = rot;
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)((s16)(x + m1) + (m1 * t) / dur),
                                              (s16)(y + (t * 83) / dur), u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSprites + 0x16), 0x1000, *(s16 *)(lamp + 8),
                                              g_OrderingTableTop);
                t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                *(s16 *)(lamp + 2) = t;
                if (t >= *(s16 *)(lamp + 4)) {
                    *(s16 *)(lamp + 2) = 0;
                    *(s16 *)(lamp + 4) = 0;
                    lamp[0xA]++;
                }
                break;
            case 4:
                if (++finished >= 3)
                    lane[0x4B] = 0;
                break;
            }
        }
        steady[l] = 0;
        for (j = 0; j < lane[0x49]; j++) {
            s16 x = l * 16 + 0xEF;
            s16 y = 219 - j * 7;
            u16 clut = *(u16 *)(g_HudSprites + 0x44) + ((l + 1) << 6);
            s16 t;
            lamp = lane + 0x24 + j * 12;
            switch (lamp[0xA]) {
            case 1:
                *(s16 *)(lamp + 2) = 0;
                *(s16 *)(lamp + 4) = 6;
                lamp[0xA]++;
                /* fall through */
            case 2:
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSprites + 0x16), 0x1000, 0, g_OrderingTableTop);
                t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                *(s16 *)(lamp + 2) = t;
                if (t >= *(s16 *)(lamp + 4))
                    lamp[0xA]++;
                break;
            case 3:
                *(s16 *)(lamp + 2) = 0;
                *(s16 *)(lamp + 4) = 0x10;
                *(s16 *)(lamp + 6) = 0;
                *(s16 *)(lamp + 8) = 0;
                lamp[0xA]++;
                /* fall through */
            case 4:
                *(s16 *)(lamp + 6) =
                    0x2000 - g_SinTable[(((*(s16 *)(lamp + 2) << 10) / *(s16 *)(lamp + 4)) & 0xFFF) + 0x400] * 2;
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSprites + 0x16), *(s16 *)(lamp + 6), 0,
                                              g_OrderingTableTop);
                t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                *(s16 *)(lamp + 2) = t;
                if (t >= *(s16 *)(lamp + 4)) {
                    *(s16 *)(lamp + 6) = 0x2000;
                    *(s16 *)(lamp + 2) = 0;
                    *(s16 *)(lamp + 4) = 0x10;
                    lamp[0xA]++;
                }
                break;
            case 5:
                *(s16 *)(lamp + 6) =
                    0x2000 - g_SinTable[((*(s16 *)(lamp + 2) << 10) / *(s16 *)(lamp + 4)) & 0xFFF];
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSprites + 0x16), *(s16 *)(lamp + 6), 0,
                                              g_OrderingTableTop);
                t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                *(s16 *)(lamp + 2) = t;
                if (t >= *(s16 *)(lamp + 4)) {
                    *(s16 *)(lamp + 6) = 0x1000;
                    lamp[0xA]++;
                    if (j == 2 && lane[0x4A] != 0) {
                        lane[0x4B] = 1;
                        lane[0x49] = 0;
                        lane[0x22] = 1;
                        lane[0x16] = 1;
                        lane[0x0A] = 1;
                    }
                }
                break;
            case 6:
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSprites + 0x16), 0x1000, 0, g_OrderingTableTop);
                steady[l]++;
                break;
            }
        }
    }
    if (m[0xE8] == 1 && m[0x48] + m[0x94] + m[0xE0] == steady[0] + steady[1] + steady[2])
        m[0xE9] = 1;
}

/* 800905B8 (2288 B) Retail: lamp-meter handler of the 1P lamp-match finale (state +0xEA). 1: the last lamp of
 * lane 0 starts a 32-tick pulse, the match players (+0xE6 + 2 * +0xE7) are latched. 2: all three lanes draw
 * their lamps (lane i at x 0xEF + 16 i, lamp j at y 219 - 7 j; the top one pulses with 1 + sin) until the
 * pulse has run +0xEC times (then once per round); with no players (-1) on to 3. 3: every lamp of every lane
 * gets a fly-out delay (LampFinaleDelay, a random one of two tables), a random spin direction and state 1.
 * 4: lamps wait their delay x 8, fly up and out (2), drop away (3), then count as done (4); a lane with all its
 * lamps done stops (+0x4B), and when all three have stopped the finale ends (state 0). Retail quirks kept:
 * every lane uses lane 0's lamp count (+0x48), and the spin step is (+0xB as unsigned) * frame step * 32. */
void LampMeter_UpdateMatchFinale(void)
{
    u8 *m = D_8009EE80;
    u8 u0 = g_HudSprites[0xE] + 0xF0, v0 = g_HudSprites[0xF] + 0xF8;
    s32 i, j, k;
    u8 *lamp;
    switch (m[0xEA]) {
    case 1:
        k = (u8)(m[0x48] - 1);
        lamp = m + 0x24 + k * 12;
        *(s16 *)(lamp + 2) = 0;
        *(s16 *)(lamp + 4) = 0x20;
        m[0xEB] = 0;
        g_LampMatchPlayers = g_LampMatchLatched = m[0xE6] + m[0xE7] * 2;
        m[0xEA]++;
        /* fall through */
    case 2: {
        s32 a;
        s16 y, scale, t;
        k = (u8)(m[0x48] - 1);
        lamp = m + 0x24 + k * 12;
        a = (*(s16 *)(lamp + 2) << 11) / *(s16 *)(lamp + 4);
        y = 219 - k * 7;
        scale = (u16)g_SinTable[a & 0xFFF] + 0x1000;
        for (i = 0; i < 3; i++) {
            s16 x = i * 16 + 0xEF;
            u16 clut = *(u16 *)(g_HudSprites + 0x44) + ((i + 1) << 6);
            PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6, *(u16 *)(g_HudSprites + 0x16),
                                          scale, 0, g_OrderingTableTop);
            for (j = 0; j < k; j++)
                PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, (s16)(219 - j * 7), u0, v0, clut, 0xF, 6,
                                              *(u16 *)(g_HudSprites + 0x16), 0x1000, 0, g_OrderingTableTop);
            t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
            *(s16 *)(lamp + 2) = t;
            if (t >= *(s16 *)(lamp + 4)) {
                *(s16 *)(lamp + 2) = 0;
                *(s16 *)(lamp + 4) = 0x20;
                if ((u8)++m[0xEB] >= m[0xEC]) {
                    m[0xEB] = 0;
                    m[0xEC] = 1;
                    if ((s8)g_LampMatchPlayers == -1)
                        m[0xEA]++;
                }
            }
        }
        return;
    }
    case 3: {
        s32 r = rand() & 1;
        u8 *lane = m;
        for (i = 0; i < 3; i++, lane += 0x4C) {
            u8 *delay = LampFinaleDelay + r * 9 + i * 3;
            lane[0x4B] = 1;
            j = m[0x48] - 1;
            for (lamp = lane + 0x24 + j * 12; j >= 0; j--, lamp -= 12) {
                *(s16 *)(lamp + 2) = 0;
                *(s16 *)(lamp + 4) = *delay++;
                lamp[0xB] = 1 - (rand() & 1) * 2;
                *(s16 *)(lamp + 6) = 0x1000;
                lamp[0xA] = 1;
            }
        }
        m[0xEA]++;
    }
        /* fall through */
    case 4:
        for (i = 0; i < 3; i++) {
            u8 *lane = m + i * 0x4C;
            u8 done = 0;
            for (j = 0; j < m[0x48]; j++) {
                s16 x = i * 16 + 0xEF;
                s16 y = 219 - j * 7;
                u16 clut = *(u16 *)(g_HudSprites + 0x44) + ((i + 1) << 6);
                s16 m1, t, dur, rot;
                lamp = lane + 0x24 + j * 12;
                switch (lamp[0xA]) {
                case 1:
                    PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, x, y, u0, v0, clut, 0xF, 6,
                                                  *(u16 *)(g_HudSprites + 0x16), 0x1000, 0, g_OrderingTableTop);
                    t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                    *(s16 *)(lamp + 2) = t;
                    if (t >= *(s16 *)(lamp + 4) * 8) {
                        *(s16 *)(lamp + 2) = 0;
                        *(s16 *)(lamp + 4) = 0x18;
                        lamp[0xA]++;
                    }
                    break;
                case 2:
                    m1 = (j + 1) * (lamp[0xB] << 4);
                    t = *(s16 *)(lamp + 2);
                    dur = *(s16 *)(lamp + 4);
                    rot = (*(u16 *)(lamp + 8) + lamp[0xB] * (g_FrameStep << 5)) & 0xFFF;
                    *(s16 *)(lamp + 8) = rot;
                    PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)(x + (m1 * t) / dur),
                                                  (s16)(y - (t << 5) / dur), u0, v0, clut, 0xF, 6,
                                                  *(u16 *)(g_HudSprites + 0x16), 0x1000, *(s16 *)(lamp + 8),
                                                  g_OrderingTableTop);
                    t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                    *(s16 *)(lamp + 2) = t;
                    if (t >= *(s16 *)(lamp + 4)) {
                        *(s16 *)(lamp + 2) = 0;
                        *(s16 *)(lamp + 4) = 0x24;
                        lamp[0xA]++;
                    }
                    break;
                case 3:
                    m1 = (j + 1) * (lamp[0xB] << 4);
                    t = *(s16 *)(lamp + 2);
                    dur = *(s16 *)(lamp + 4);
                    rot = (*(u16 *)(lamp + 8) + lamp[0xB] * (g_FrameStep << 5)) & 0xFFF;
                    *(s16 *)(lamp + 8) = rot;
                    PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (s16)((s16)(x + m1) + (m1 * t) / dur),
                                                  (s16)(y + (t * 83) / dur), u0, v0, clut, 0xF, 6,
                                                  *(u16 *)(g_HudSprites + 0x16), 0x1000, *(s16 *)(lamp + 8),
                                                  g_OrderingTableTop);
                    t = *(u16 *)(lamp + 2) + (u16)g_FrameStep;
                    *(s16 *)(lamp + 2) = t;
                    if (t >= *(s16 *)(lamp + 4)) {
                        *(s16 *)(lamp + 2) = 0;
                        *(s16 *)(lamp + 4) = 0;
                        lamp[0xA]++;
                    }
                    break;
                case 4:
                    if (++done >= m[0x48])
                        lane[0x4B] = 0;
                    break;
                }
            }
        }
        if ((m[0x4B] | m[0x97] | m[0xE3]) == 0)
            m[0xEA] = 0;
        return;
    }
}

INCLUDE_ASM(const s32, "game_flow", PolyFT4_DrawRotScaledCentered);

/* 80091128 (196 B) Retail: clear both pop-up slots (0x112 bytes) of a side and their eight glyphs
 * (0x20 bytes); each glyph's 8 bytes at +8 become a copy of its first 8 (+0..+5 just zeroed, +6/+7 kept). */
typedef struct { u8 b[8]; } Bytes8;
void HudPopup_ResetSide(u8 *side)
{
    s32 s, k;
    side[0x224] = 0;
    side[0x225] = 0;
    for (s = 0; s < 2; s++) {
        u8 *p = side + s * 0x112;
        u8 *g = p;
        *(s16 *)(p + 0x100) = 0;
        *(s16 *)(p + 0x102) = 0;
        p[0x104] = 0;
        p[0x105] = 0;
        p[0x106] = 0;
        *(s16 *)(p + 0x108) = 0;
        *(s16 *)(p + 0x10A) = 0;
        *(s16 *)(p + 0x10C) = 0;
        *(s16 *)(p + 0x10E) = 0;
        *(s16 *)(p + 0x110) = 0;
        for (k = 7; k >= 0; k--, g += 0x20) {
            *(s16 *)(g + 0x12) = 0;
            *(s16 *)(g + 0x14) = 0;
            *(s16 *)(g + 0x16) = 0;
            *(s16 *)(g + 0x18) = 0;
            *(s16 *)(g + 0x1A) = 0;
            *(s16 *)(g + 0x1C) = 0;
            g[0x1E] = 0;
            *(s16 *)(g + 0) = 0;
            *(s16 *)(g + 2) = 0;
            *(s16 *)(g + 4) = 0;
            *(Bytes8 *)(g + 8) = *(Bytes8 *)g;
        }
    }
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_UpdateSide);

/* 80091538 (112 B) Retail: take the first free of the side's two pop-up slots (0x112 bytes each). */
void HudPopup_Spawn(u8 *popup, u8 kind, u8 side)
{
    u8 *ms = g_MatchSide + side * 0x32;
    s32 i = 0;
    do {
        i++;
        if (popup[0x104] == 0) {
            popup[0x104] = 1;
            popup[0x105] = kind - 3;
            *(s16 *)(popup + 0x110) = 0;
            popup[0x106] = ms[0x29];
            return;
        }
        popup += 0x112;
    } while (i < 2);
}

/* 800915A8 (52 B) Retail: start a pop-up's miss text at (x, y); its lifetime is 3/4 of a bar
 * (signed division, rounds toward zero as the retail bgez/+3/sra does). */
void HudPopup_StartMissText(u8 *popup, s16 x, s16 y)
{
    s32 bar = g_BarFrames;
    *(s16 *)(popup + 0x10C) = x;
    *(s16 *)(popup + 0x10E) = y;
    *(s16 *)(popup + 0x102) = 0;
    *(s16 *)(popup + 0x108) = 0;
    *(s16 *)(popup + 0x10A) = (bar * 3) / 4;
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_LayoutGlyphs);

/* 800916F8 (184 B) Retail: draw the miss text of the current text set at the pop-up's position, age it
 * by the frame step; at its lifetime the timer resets, and a negative kind frees the slot. */
void HudPopup_DrawMissText(u8 *p)
{
    void **set = g_ChallengerTextSets[g_TextSetIndex];
    s16 t;
    Font_DrawText(0x80, 0x80, 0x80, *(s16 *)(p + 0x10C), *(s16 *)(p + 0x10E), 0xD, 0, 2, (const char *)set[0]);
    t = *(u16 *)(p + 0x108) + (u16)g_FrameStep;
    *(s16 *)(p + 0x108) = t;
    if (!(t < *(s16 *)(p + 0x10A))) {
        s8 kind = (s8)p[0x105];
        *(s16 *)(p + 0x108) = 0;
        *(s16 *)(p + 0x10A) = 0;
        if (kind < 0)
            p[0x104] = 0;
    }
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_DrawGlyphs);

INCLUDE_ASM(const s32, "game_flow", HudPopup_DrawGlyph);

INCLUDE_ASM(const s32, "game_flow", PolyFT4_DrawScaledCenteredY85);

INCLUDE_ASM(const s32, "game_flow", HudPopup_JitterGlyph);

void HudPopup_JitterNone(void) {
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_InitGlyphs);

INCLUDE_ASM(const s32, "game_flow", HudPopup_UpdateGlyphs);

INCLUDE_ASM(const s32, "game_flow", HudPopup_DrawSpinningGlyph);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawJitterWord);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawBanner_80092A10);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawBanner_80092B28);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawStageNumber);

INCLUDE_RODATA(const s32, "game_flow", Str_10);

INCLUDE_ASM(const s32, "game_flow", Continue_DrawCountdown);

INCLUDE_ASM(const s32, "game_flow", Continue_DrawGameOver);

INCLUDE_ASM(const s32, "game_flow", Result_DrawLose1P);

INCLUDE_ASM(const s32, "game_flow", Result_DrawWin1P);

INCLUDE_ASM(const s32, "game_flow", Result_DrawP1Wins);

INCLUDE_ASM(const s32, "game_flow", Result_DrawP2Wins);

INCLUDE_ASM(const s32, "game_flow", Result_DrawDraw);

INCLUDE_ASM(const s32, "game_flow", Hud_ResetMatchState);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawMatchOverlay);

/* 80093CA0 (232 B) Retail: the per-frame match HUD: name labels, scores, score panels, attack stocks,
 * pop-ups, the lamp meter (handler table 8009EB18 by the byte at 8009EF69) and the button pop-ups. */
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
    LampMeter_Handlers[D_8009EF69]();
    Hud_DrawButtonPopup(0);
    Hud_DrawButtonPopup(1);
}

INCLUDE_ASM(const s32, "game_flow", Hud_DrawNameLabel);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawScorePanelP1);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawScorePanelP2);

INCLUDE_ASM(const s32, "game_flow", Hud_UpdateScorePanelColors);

INCLUDE_ASM(const s32, "game_flow", Hud_ScoreColorForScore);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawScore);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawAttackStockP1);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawAttackStockP2);

INCLUDE_ASM(const s32, "game_flow", Hud_AnimateAttackStock);

INCLUDE_ASM(const s32, "game_flow", PolyGT4_DrawGradientRect);

INCLUDE_ASM(const s32, "game_flow", PolyGT4_DrawGradientRectMirrored);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawButtonPopup);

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
        PolyFT4_DrawScaledCentered_Exe(0, 0x14, 0x8F, 0x100, 0x87, g_HudSprites[0xE], (u8)(g_HudSprites[0xF] + 0xC0),
                                       (u16)(*(u16 *)(g_HudSprites + 0xD4) + 0x80), 0x58, 0x20,
                                       *(u16 *)(g_HudSprites + 0x16), 0x1F80, 1, g_OrderingTableTop + 1);
    } else {
        u32 *base = (u32 *)g_PrimNext;
        u32 *sprt = base + 2;
        u32 *ot;
        u16 tpage;
        u8 *b;
        g_PrimNext = (u8 *)(sprt + 5);
        SetSprt(sprt);
        tpage = *(u16 *)(g_HudSprites + 0x16);
        SetSemiTrans(sprt, 1);
        b = (u8 *)sprt;
        b[5] = 0xA8;
        b[6] = 0xAF;
        b[4] = 0;
        *(s16 *)(b + 8) = 0xD4;
        *(s16 *)(b + 0xA) = 0x68;
        b[0xC] = g_HudSprites[0xE];
        b[0xD] = g_HudSprites[0xF] + 0xC0;
        *(s16 *)(b + 0x10) = 0x58;
        *(s16 *)(b + 0x12) = 0x20;
        *(u16 *)(b + 0xE) = *(u16 *)(g_HudSprites + 0xD4) + 0x80;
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

INCLUDE_ASM(const s32, "game_flow", Match_Prepare);

INCLUDE_ASM(const s32, "game_flow", Match_Update);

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
extern u8 g_RouteNodeState[];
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
            clut = *(u16 *)(g_HudSprites + 0xA4) + clutLast;
            px++;
        } else {
            clut = *(u16 *)(g_HudSprites + 0xA4) + clutOther;
        }
        u0 = g_HudSprites[0xE];
        v0 = g_HudSprites[0xF];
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
        u32 clut = *(u16 *)(g_HudSprites + 0xA4);
        s32 row = 0, shade, du;
        u8 u0 = g_HudSprites[0xE], v0 = g_HudSprites[0xF];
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
            clut = *(u16 *)(g_HudSprites + 0xD4);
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
            clut = *(u16 *)(g_HudSprites + 0x1C4);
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
        tpage = *(u16 *)(g_HudSprites + 0x16);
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

INCLUDE_ASM(const s32, "game_flow", MatchEnd_DecideWinner);

INCLUDE_ASM(const s32, "game_flow", MatchEnd_WaitIdleAndBranch);

INCLUDE_ASM(const s32, "game_flow", FeverTime_Begin);

INCLUDE_ASM(const s32, "game_flow", FeverTime_Update);

/* 80099270 (16 B) Retail. */
void Match_SetExitPhase(void)
{
    g_FlowPhase = 2;
}

INCLUDE_ASM(const s32, "game_flow", Command_SelectNext);

INCLUDE_ASM(const s32, "game_flow", Match_ResetState);

INCLUDE_ASM(const s32, "game_flow", Chart_Load);

INCLUDE_ASM(const s32, "game_flow", VsMatch_LoadScene);

INCLUDE_ASM(const s32, "game_flow", Cpu_AdvanceCommandInput);

INCLUDE_ASM(const s32, "game_flow", Match_UpdateFrame);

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

INCLUDE_ASM(const s32, "game_flow", VsMatch_Update);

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

INCLUDE_ASM(const s32, "game_flow", Practice_LoadScene);

INCLUDE_ASM(const s32, "game_flow", Practice_DrawHud);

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

INCLUDE_ASM(const s32, "game_flow", PracticeResult_DrawAndInput);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_Update);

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

INCLUDE_ASM(const s32, "game_flow", Practice_Update);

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
