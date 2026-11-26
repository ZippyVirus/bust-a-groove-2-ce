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
#include "bag2ce.h"                          /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */
#include "combat.h"                          /* NEW CE: combat_classic(), the groove tuning (combat_tuning.h) */

#define g_BeatIndex AT(s16, 0x8005F7C0u)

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
extern void Sfx_Play(int id, int vol_l, int vol_r, int note);   /* exe 8002D230: volume 0..127, -1 = the sound's own */

#define LAMP_X(c) ((s16)((c) * 16 + 0xEF))
#define LAMP_Y(r) ((s16)(0xDB - (r) * 7))

/* The 15x6 lamp sprite: UV from HUD sheet 0 (u-16, v-8), CLUT row column+1 of sheet 1, rotated by angle
 * and scaled about (x, y). ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18): PolyFT4_DrawRotScaledCentered
 * (Game Flow 80090EA8..80091127), whose only caller this is, folded in with the lamp's constant
 * arguments (white, w 15, h 6, the top ordering-table slot 0). Corner offsets are the top byte of a
 * 32-bit product, read as a signed char, as in the original. */
#if BAG2CE
static u32 lamp_rgb = 0x808080;              /* NEW CE: the lamp's colour, 0x80 grey (retail) or its owner's tint */
#endif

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
#if BAG2CE
    b[4] = lamp_rgb; b[5] = lamp_rgb >> 8; b[6] = lamp_rgb >> 16;   /* retail: 0x80, 0x80, 0x80 */
#else
    b[4] = b[5] = b[6] = 0x80;                   /* retail 80090EA8 called with white */
#endif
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

#if BAG2CE
/* ---- NEW CE (combat rebalance, user decisions 2026-11-19): the groove bar under REBALANCE -------------------
 * One shared bar of 9 lamps (lamp n = row n / 3, column n % 3). A streak word lights CB_GROOVE_VALUE_0/1/2 lamps
 * (COOL, CHILLIN', FREEZE) in its player's colour, bottom-up in its own column first (COOL column 0, CHILLIN' 1,
 * FREEZE 2, as the retail meter), then the lowest empty lamp; a word that finds the bar full repaints the
 * opponent's oldest lamp(s). col[c].count holds column c's lamps, so the retail letter flight (hud_popups.c)
 * lands on the lamp its word lights. A bar of CE_GrooveOpenLamps or more lamps opens the draw once the song has
 * passed CB_GROOVE_EARLIEST_Q8 / 256 of its beats, while CB_GROOVE_LEFT_BEATS or more beats are left (2026-11-21,
 * amendment s4: more often than vanilla, never certain; values 2/3/4 and 5 lamps from measured runs, LOTTERY.md).
 * The 2026-11-19 late shortcut (CB_GROOVE_DEADLINE_LAMPS from CB_GROOVE_DEADLINE_Q8) is off at 0 lamps. A roulette
 * over the lit lamps stops on one: since 2026-11-25 on one of the winner's, drawn first at Groove_OddsP1's
 * near-even chance (combat.c; until then each player's odds were the share of lamps they owned); the winner goes
 * through the native chain (g_LampMatchPlayers: hype voice, stage callback, the bonus bars: CB_GROOVE_PRIZE_BARS
 * and one command level under REBALANCE since 2026-11-25, match_frame.c), once per song. (A landed heavy turned the victim's newest lamp off, Groove_Knock,
 * until 2026-11-25.) Under REBALANCE the bar is drawn here instead of by the retail lamp states; COMBAT RULES = CLASSIC
 * runs the retail lottery below, unchanged. */
static const u8 GrooveValue[3] = {CB_GROOVE_VALUE_0, CB_GROOVE_VALUE_1, CB_GROOVE_VALUE_2};
static const u32 Tint[3] = {0x808080, CB_GROOVE_TINT_1, CB_GROOVE_TINT_2};
#define NOINLINE __attribute__((noinline))
/* Lamp n's owner (0 none, 1 P1, 2 P2) and age (the order lit; next = the latest), the newest lamp, its pop-in
 * clock, and each owner's lamps as last drawn (cnt[1], cnt[2]); cleared by LampMeter_Init for every REBALANCE
 * match. */
static struct { u8 own[9], age[9], next, newest, pop, cnt[3]; } G = {{0}, {0}, 0, 0, 0, {0}};
/* Lit lamps that open the draw (2026-11-21). Data, not a constant, so a measuring run can write 10 (no draw) and get
 * the bar's whole history; its address is in the pool receipt's symbols. */
u8 CE_GrooveOpenLamps = CB_GROOVE_OPEN_LAMPS;

/* Draw the bar: lamp `hi` at scale `hs`, the others at `bs`; returns how many lamps are lit. A lamp takes its
 * owner's palette and tint, not its column's (with the column palettes the owner was hard to read, 2026-11-19). */
static NOINLINE int draw_bar(int hi, int hs, int bs)
{
    int r, c, n = 0;
    G.cnt[1] = G.cnt[2] = 0;
    g_LampMeter.col[0].count = g_LampMeter.col[1].count = g_LampMeter.col[2].count = 0;
    for (r = 0; r < 3; r++)
        for (c = 0; c < 3; c++, n++)
            if (G.own[n]) {
                G.cnt[G.own[n]]++;
                g_LampMeter.col[c].count++;
                lamp_rgb = Tint[G.own[n]];
                lamp(LAMP_X(c), LAMP_Y(r), G.own[n] == 1 ? CB_GROOVE_CLUT_1 : CB_GROOVE_CLUT_2, n == hi ? hs : bs, 0);
            }
    lamp_rgb = 0x808080;
    return G.cnt[1] + G.cnt[2];
}

/* The lamp side's next lamp from a word of column col: the lowest empty lamp of that column, else the lowest empty
 * lamp, else (a full bar) the opponent's oldest; 9 when side owns every lamp. One pass ranks every lamp. */
static int next_lamp(int side, int col)
{
    int k, c = 0, key, n = 9, best = 0x200;
    for (k = 0; k < 9; k++) {
        key = !G.own[k] ? (c == col ? k : 0x10 + k) : G.own[k] != side + 1 ? 0x100 + G.age[k] : 0x200;
        if (key < best) {
            best = key;
            n = k;
        }
        if (++c == 3)
            c = 0;
    }
    return n;
}

/* Light `value` lamps for side from a word of column col. */
static NOINLINE void groove_light(int side, int col, int value)
{
    int n;
    while (value-- > 0 && (n = next_lamp(side, col)) < 9) {
        G.own[n] = side + 1;
        G.age[n] = ++G.next;
        G.newest = n;
        G.pop = 0;
    }
}

/* The frame under REBALANCE (returns 0 under CLASSIC): the words, the bar (the newest lamp pops in from twice its
 * size; a full bar blinks), and the draw's opening: a full bar from the earliest point, a bar with enough lamps
 * from the deadline. */
static NOINLINE int groove_frame(void)
{
    MATCH_BSS;
    int i, lit, q;
    if (combat_classic())
        return 0;
    for (i = 0; i < 2; i++)
        if (g_LampMeter.event[i] > 5)
            groove_light(i, g_LampMeter.event[i] - 6, GrooveValue[g_LampMeter.event[i] - 6]);
    g_LampMeter.event[0] = g_LampMeter.event[1] = 0;
    if (G.pop < 16)
        G.pop += g_FrameStep;
    g_LampMeter.pulse_count += g_FrameStep;          /* the blink clock (the draw resets it) */
    lit = draw_bar(G.newest, G.pop < 16 ? 0x2000 - G.pop * 0x100 : 0x1000,
                   0x1000 | (g_LampMeter.pulse_count & 16) << 5);   /* a full bar blinks: 1.0x / 1.125x */
    /* 2026-11-21 (amendment s4: more often than vanilla, never certain): the lamps that open the draw are a data byte
     * (CE_GrooveOpenLamps, combat_tuning.json open_lamps; 10 = never, for measuring), and the late shortcut is off
     * when deadline_lamps is 0 */
    q = lit >= CE_GrooveOpenLamps ? CB_GROOVE_EARLIEST_Q8 :
        CB_GROOVE_DEADLINE_LAMPS && lit >= CB_GROOVE_DEADLINE_LAMPS ? CB_GROOVE_DEADLINE_Q8 : 0;
    /* ... and only while CB_GROOVE_LEFT_BEATS or more beats are left, so the roulette, the wait for a shared section
     * and the whole 8 double bars still fit in the song (amendment s4: the prize must be able to complete) */
    if (q && G.pop >= 16 && g_BeatIndex * 256 >= q * g_ChartTotalBeats &&
        g_ChartTotalBeats - g_BeatIndex >= CB_GROOVE_LEFT_BEATS) {
        g_LampMeter.matched = 1;                     /* the draw opens */
        g_LampMeter.finale = 1;
    }
    return 1;
}

/* The draw (finale states 1 and 2 under REBALANCE). A highlight runs over the lit lamps, slowing down (pulse_count =
 * position, empty lamps skipped; pulse_limit = two laps plus the winning ticket, rand() % 9 drawn again until it is
 * a lit lamp, so every lit lamp is one ticket), and stops on a lamp; its owner's bit is handed over as retail hands
 * over match_by (g_LampMatchPlayers, g_LampMatchLatched). Every step plays the menu cursor click softly, the stop
 * the menu's decide sound (user, 2026-11-19: a roulette sound that is not distracting; the game's own menu sounds).
 * The winner's lamp stays enlarged until the stage takes the bonus (g_LampMatchPlayers == -1); then (state 3)
 * the bar shrinks away in its own colours. The retail fly-off (states 3 and 4) would draw all nine
 * lamps in the column colours, lit or not; CLASSIC keeps it. */
static NOINLINE void groove_draw(void)
{
    MATCH_BSS;
    if (g_LampMeter.finale_state == 1) {
        /* 2026-11-25 (user: "way more even in terms of odds ... the rich shouldnt get richer"): the winner is drawn
         * first, at Groove_OddsP1's chance (combat.c: even, a little for lamps, tilted to the trailing side), and the
         * roulette stops on one of its lamps; a winner with no lamp lights an empty one (else the loser's oldest) in
         * its colour. Until then every lit lamp was one ticket, and the points leader won 75% of draws. */
        int w = (rand() & 255) < Groove_OddsP1(G.cnt[1], G.cnt[2]) ? 1 : 2, n, t = 9;
        for (n = 0; n < 9; n++)                      /* the winner's last lamp (the winner is already drawn) */
            if (G.own[n] == w)
                t = n;
        if (t == 9)
            G.own[t = next_lamp(w - 1, 0)] = w;
        g_LampMeter.pulse_limit = 18 + t;
        g_LampMeter.finale_state = 2;
        g_LampMeter.pulse_count = 0xFF;              /* the first step lands on the first lit lamp, at once */
        G.pop = 0x7F;                                /* past the first threshold, without wrapping the byte */
    }
    G.pop += g_FrameStep;                            /* the step clock, then the shrink clock */
    if (g_LampMeter.finale_state == 3) {             /* the bar shrinks away in its own colours in 16 frames */
        if (G.pop >= 16)
            g_LampMeter.finale_state = 0;            /* the retail end state: nothing more is drawn */
        else
            draw_bar(9, 0, 0x1000 - G.pop * 0x100);
        return;
    }
    if (g_LampMeter.pulse_count != g_LampMeter.pulse_limit) {
        if (G.pop >= CB_GROOVE_STEP_FRAMES + g_LampMeter.pulse_count / 4) {
            int stop;
            G.pop = 0;
            do
                g_LampMeter.pulse_count++;
            while (!G.own[g_LampMeter.pulse_count % 9]);
            stop = g_LampMeter.pulse_count == g_LampMeter.pulse_limit;
            if (stop)
                g_LampMatchPlayers = g_LampMatchLatched = G.own[g_LampMeter.pulse_count % 9];
            Sfx_Play(stop ? CB_GROOVE_SFX_STOP : CB_GROOVE_SFX_STEP, stop ? CB_GROOVE_SFX_STOP_VOLUME :
                     CB_GROOVE_SFX_STEP_VOLUME, stop ? CB_GROOVE_SFX_STOP_VOLUME : CB_GROOVE_SFX_STEP_VOLUME, -1);
        }
    } else if (g_LampMatchPlayers == -1) {          /* the prize is taken */
        G.pop = 0;
        g_LampMeter.finale_state = 3;
    }
    draw_bar(g_LampMeter.pulse_count % 9, 0x1C00, 0x1000);
}
#endif /* BAG2CE: the groove bar */

void LampMeter_Update(void)
{
    MATCH_BSS;
    u8 lit[3];
    int c, i;
    MeterColumn *col;
    MeterLamp *L;
    (void)B;

#if BAG2CE
    if (groove_frame())                              /* NEW CE: the groove bar (REBALANCE) */
        return;
#endif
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

#if BAG2CE
    if ((u32)(g_LampMeter.finale_state - 1) < 3 && !combat_classic()) {
        groove_draw();                               /* NEW CE: the groove draw */
        return;
    }
#endif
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
#if BAG2CE
    if (!combat_classic())                       /* NEW CE: an empty groove bar for every REBALANCE match; */
        memset(&G, 0, sizeof G);                 /* CLASSIC never reads it and keeps the retail calls */
#endif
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
