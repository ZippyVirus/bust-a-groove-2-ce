#include "common.h"
#include "game_flow.h"

INCLUDE_ASM(const s32, "game_flow", LampMeter_Init);

INCLUDE_RODATA(const s32, "game_flow", D_8008F6C0);

INCLUDE_ASM(const s32, "game_flow", LampMeter_Update);

INCLUDE_ASM(const s32, "game_flow", LampMeter_UpdateMatchFinale);

/* 80090EA8 (640 B) Retail: a POLY_FT4 of w x h texels centred on (cx, cy), rotated by angle (4096 = full
 * turn, g_SinTable) and scaled by scale/2^24 per corner offset (32-bit products, sra 24); UV extent w / h
 * (no -1), linked at *ot. The half sizes are (s16)w >> 1 and (s16)h >> 1. Retail fills the packet after
 * SetPolyFT4, which only writes the length and code bytes (+3, +7); the fields are stored first here. */
extern s16 g_SinTable[];
void SetPolyFT4(void *p);
void PolyFT4_DrawRotScaledCentered(s32 r, s32 g, s32 b, s32 cx_arg, s16 cy, u8 u, u8 v, u16 clut, s32 w_arg,
                                   s32 h_arg, u16 tpage, s32 scale, s16 angle, u32 *ot)
{
    s16 cx = cx_arg, w = w_arg, h = h_arg;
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

/* 800911EC (844 B) Retail: per-frame pop-ups of one side. On a judged beat a pop-up spawns for a streak
 * level >= 3, or for a miss (+0x29) without the +0x2E flag, when the level changed or a miss is new; then
 * each of the side's two slots runs its state (jump table 8008F72C): 1 lays the word out centred in the
 * side's half (StartMissText first for a miss; a miss without a word, type < 0, skips the layout),
 * 2 draws the miss text and the word while their timers run, 3 starts the fly-out to the lamp meter,
 * 4 updates it (the done code goes to D_8009EF64[side]). */
extern u8 D_8009EF70[];              /* two 0x226-byte pop-up sides */
extern s16 PopupWordWidth[];
extern u8 *PopupGlyphTables[];
extern u8 PopupGlyphCount[];
extern u8 D_8009EF64[];
void HudPopup_Spawn(u8 *popup, u8 kind, u8 side);
void HudPopup_StartMissText(u8 *popup, s16 x, s16 y);
void HudPopup_LayoutGlyphs(u8 *def, s32 count_arg, u8 *p, s32 x_arg, s16 y);
void HudPopup_DrawMissText(u8 *p);
void HudPopup_DrawGlyphs(u8 *def, s32 count_arg, u8 *p);
void HudPopup_InitGlyphs(u8 *def, s32 count_arg, u8 *p);
/* -O1 for this routine only: at -O2 GCC 12 hoists constants and spills into a 0x50-byte frame (and the
 * home slot of a0), which moves the stack addresses HudPopup_DrawSpinningGlyph passes to the executable's
 * GTE calls; -O1 gives the retail 0x48-byte frame with only the a3 home slot written, as retail does. */
void HudPopup_UpdateGlyphs(u8 *def, s32 count_arg, u8 *p, u8 *done) __attribute__((optimize("O1")));
/* Loop-invariant motion and GCSE off for this routine: at plain -O2 GCC 12 keeps the table addresses in
 * callee-saved registers (0x40-byte frame); with them off the frame is the retail 0x30 bytes, so the stack
 * addresses the fly-out passes down to the executable's GTE calls stay the retail ones. */
void HudPopup_UpdateSide(s32 side_arg, s32 level_arg) __attribute__((optimize("no-move-loop-invariants", "no-gcse")));
void HudPopup_UpdateSide(s32 side_arg, s32 level_arg)
{
    u8 side = side_arg, level = level_arg;
    u8 *s = D_8009EF70 + side * 0x226;
    u8 *ms = g_MatchSide + side * 0x32;
    u8 miss;
    s32 k;
    if (g_JudgeTick != 0 && (level >= 3 || (ms[0x29] != 0 && ms[0x2E] == 0)) &&
        (s[0x224] != level || (s[0x225] == 0 && ms[0x29] != 0)))
        HudPopup_Spawn(s, level, side);
    miss = ms[0x29];
    s[0x224] = level;
    s[0x225] = miss;
    for (k = 0; k < 2; k++) {
        u8 *p = s + k * 0x112;
        switch (p[0x104]) {
        case 1: {
            s32 x = (side << 8) + (0x100 - PopupWordWidth[(s8)p[0x105]]) / 2;
            if (p[0x106] != 0) {
                HudPopup_StartMissText(p, side * 0x112 + 0x64, 0xB4);
                if (p[0x106] != 0 && (s8)p[0x105] < 0)
                    goto started;
            }
            HudPopup_LayoutGlyphs(PopupGlyphTables[(s8)p[0x105]], PopupGlyphCount[(s8)p[0x105]], p, (s16)x,
                                  0xA6);
        started:
            p[0x104]++;
        }
            /* fall through */
        case 2:
            if (*(s16 *)(p + 0x10A) > 0)
                HudPopup_DrawMissText(p);
            if (*(s16 *)(p + 0x102) > 0)
                HudPopup_DrawGlyphs(PopupGlyphTables[(s8)p[0x105]], PopupGlyphCount[(s8)p[0x105]], p);
            break;
        case 3:
            HudPopup_InitGlyphs(PopupGlyphTables[(s8)p[0x105]], PopupGlyphCount[(s8)p[0x105]], p);
            p[0x104]++;
            /* fall through */
        case 4:
            HudPopup_UpdateGlyphs(PopupGlyphTables[(s8)p[0x105]], PopupGlyphCount[(s8)p[0x105]], p,
                                  D_8009EF64 + side);
            break;
        }
    }
}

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

/* 800915DC (284 B) Retail: lay out the pop-up word's glyphs (6-byte defs: u, v, w, h, CLUT row) around x:
 * glyph i's home x = x + advance + w/2 + spacing[type][i] - spacingSum[type]/2 (floor), home y = y; rotation,
 * timer and duration cleared, scale 1.0; the word then shows for one bar (+0x100 timer 0, +0x102 = bar).
 * The type, the spacing and the width are read again after the position stores, as retail does. Register
 * arguments are taken as words and narrowed here, as the retail entry does (andi / sll+sra). */
extern s8 *PopupSpacing[];           /* per word type: signed extra spacing per glyph */
extern s8 PopupSpacingSum[];
void HudPopup_LayoutGlyphs(u8 *def, s32 count_arg, u8 *p, s32 x_arg, s16 y)
{
    u8 count = count_arg;
    s16 x = x_arg;
    s16 advance = 0;
    s32 i;
    u8 *g = p;
    for (i = 0; i < count; i++, def += 6, g += 0x20) {
        s8 type = p[0x105];
        s32 hx = (def[2] >> 1) + (x + advance) + ((-PopupSpacingSum[type]) >> 1) + PopupSpacing[type][i];
        s32 w, sp;
        *(s16 *)(g + 0x18) = y;
        *(s16 *)(g + 0x14) = y;
        *(s16 *)(g + 0x16) = hx;
        *(s16 *)(g + 0x12) = hx;
        sp = PopupSpacing[(s8)p[0x105]][i];
        w = def[2];
        *(s16 *)(g + 0) = 0;
        *(s16 *)(g + 2) = 0;
        *(s16 *)(g + 4) = 0;
        *(s16 *)(g + 0x10) = 0x1000;
        *(s16 *)(g + 0x1A) = 0;
        *(s16 *)(g + 0x1C) = 0;
        advance = advance + (w + sp);
    }
    *(s16 *)(p + 0x100) = 0;
    *(s16 *)(p + 0x102) = g_BarFrames;
}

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
 * after its display time (+0x100 reaches +0x102) the timers clear and the state becomes
 * PopupNextState[type] (3 = fly to the lamp meter) unless the meter already matched (byte 8009EF68). */
extern u8 PopupNextState[];
extern u8 D_8009EF68;
void HudPopup_DrawGlyph(u8 *def, s32 type_arg, u8 *g, s32 miss_arg, s16 jitter, u8 index);
void HudPopup_DrawGlyphs(u8 *def, s32 count_arg, u8 *p)
{
    u8 count = count_arg;
    s32 i;
    s16 t;
    *(u16 *)(p + 0x110) = *(u16 *)(p + 0x110) + (u16)g_FrameStep;
    for (i = 0; i < count; i++)
        HudPopup_DrawGlyph(def + i * 6, p[0x105], p + i * 0x20, p[0x106], *(s16 *)(p + 0x110), i);
    if (*(s16 *)(p + 0x110) >= 3)
        *(s16 *)(p + 0x110) = 0;
    t = *(u16 *)(p + 0x100) + (u16)g_FrameStep;
    *(s16 *)(p + 0x100) = t;
    if (!(t < *(s16 *)(p + 0x102))) {
        u8 next = PopupNextState[(s8)p[0x105]];
        u8 open = D_8009EF68 ^ 1;
        *(s16 *)(p + 0x100) = 0;
        *(s16 *)(p + 0x102) = 0;
        p[0x104] = next * open;
    }
}

/* 800918D4 (292 B) Retail: one pop-up glyph. When the jitter tick passed 2 the glyph is re-jittered through
 * PopupJitterFns[g_PauseFlag] (8009EA9C: HudPopup_JitterGlyph, or HudPopup_JitterNone while paused); then
 * drawn from HUD sheet 2 at its position and scale, in its CLUT row or row 5 for a missed word. */
extern void (*PopupJitterFns[])(u8 *g, s32 type, s32 index);
extern u8 g_PauseFlag;
void PolyFT4_DrawScaledCenteredY85(s32 r, s32 g, s32 b, s32 cx, s16 cy, u8 u, u8 v, u16 clut, s16 w, s16 h,
                                   u16 tpage, s32 scale, s32 semi, u32 *ot);
void HudPopup_DrawGlyph(u8 *def, s32 type_arg, u8 *g, s32 miss_arg, s16 jitter, u8 index)
{
    u8 type = type_arg, miss = miss_arg;
    HudTimSprite *t;
    u16 clut;
    if (jitter >= 3)
        PopupJitterFns[g_PauseFlag](g, type, index);
    t = &g_HudSprites[2];
    if (miss == 0)
        clut = t->clut + (*(u16 *)(def + 4) << 6);
    else
        clut = t->clut + 0x140;
    PolyFT4_DrawScaledCenteredY85(0x80, 0x80, 0x80, *(s16 *)(g + 0x12), *(s16 *)(g + 0x14), t->u + def[0],
                                  t->v + def[1], clut, def[2], def[3], t->tpage, *(s16 *)(g + 0x10), 0,
                                  g_OrderingTableTop);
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
void HudPopup_JitterGlyph(u8 *g, s32 type_arg, s32 index_arg)
{
    u8 type = type_arg, index = index_arg;
    s16 scale;
    switch (type) {
    case 0:
    case 1:
    case 2:
        *(s16 *)(g + 0x14) = *(u16 *)(g + 0x18) - 1 + rand() % 2;
        if (index != 0)
            goto common;
        if (type != 2)
            scale = (rand() % 16) * 0x70 + 0xE80;
        else
            scale = (rand() % 16) * 0x60 + 0xE00;
        break;
    case 3: {
        s32 r;
        *(s16 *)(g + 0x12) = *(u16 *)(g + 0x16) - 1 + rand() % 3;
        *(s16 *)(g + 0x14) = *(u16 *)(g + 0x18) - 1 + rand() % 3;
        r = rand();
        *(s16 *)(g + 0x10) = (((r % 16) * 64 + 0xE00) * 0x73) / 100;
        return;
    }
    case 4:
    case 5:
        *(s16 *)(g + 0x12) = *(u16 *)(g + 0x16) - 2 + rand() % 5;
        *(s16 *)(g + 0x14) = *(u16 *)(g + 0x18) - 2 + rand() % 5;
        if (type == 4 || index != 0)
            goto common;
        scale = (rand() % 16) * 0x60 + 0xF00;
        break;
    default:
        return;
    }
    *(s16 *)(g + 0x10) = scale;
    return;
common:
    *(s16 *)(g + 0x10) = (rand() % 16) * 64 + 0xE00;
}

void HudPopup_JitterNone(void) {
}

/* 80091F40 (344 B) Retail: start the fly-out of words 3..5: step time 16; each glyph back at home, rotation
 * cleared, random spins 64..127 (x, y, z in rand order), scale 1.0, timer 0, and its delay from
 * HudWord_LetterDelays[type][i]; a zero delay starts at state 1 at once with the word's display timer
 * (+0x100) as duration. The defs argument is not read. */
extern u8 *HudWord_LetterDelays[];
s32 rand(void);
void HudPopup_InitGlyphs(u8 *def, s32 count_arg, u8 *p)
{
    u8 count = count_arg;
    s32 i;
    u8 *g = p;
    *(s16 *)(p + 0x102) = 0x10;
    for (i = 0; i < count; i++, g += 0x20) {
        u16 hx = *(u16 *)(g + 0x16), hy = *(u16 *)(g + 0x18);
        u8 delay;
        *(s16 *)(g + 0) = 0;
        *(s16 *)(g + 2) = 0;
        *(s16 *)(g + 4) = 0;
        *(u16 *)(g + 0x12) = hx;
        *(u16 *)(g + 0x14) = hy;
        *(s16 *)(g + 8) = rand() % 64 + 64;
        *(s16 *)(g + 0xA) = rand() % 64 + 64;
        *(s16 *)(g + 0xC) = rand() % 64 + 64;
        *(s16 *)(g + 0x10) = 0x1000;
        *(s16 *)(g + 0x1A) = 0;
        delay = HudWord_LetterDelays[(s8)p[0x105]][i];
        *(u16 *)(g + 0x1C) = delay;
        if (delay != 0) {
            g[0x1E] = 0;
        } else {
            u16 hold = *(u16 *)(p + 0x100);
            *(s16 *)(g + 0x1A) = 0;
            g[0x1E] = 1;
            *(u16 *)(g + 0x1C) = hold;
        }
    }
}

/* 80092098 (1164 B) Retail: the fly-out of words 3..5 to the lamp meter. Target per glyph: column x
 * ((type-3)*16 | 7) + 0xE8, y 3 px above the column's next lamp (lit count % 3 + 1 rows of 7, the byte at
 * Voice_BigMoveB+4+0x48 + type*0x4C, i.e. 8009EDE4 + type*0x4C); d = half the distance (16-bit). State 0
 * waits drawn still (with jitter); 1 swings to home + d over a quarter sine while growing to 2.5x; 2 flies on
 * to home + 2d while shrinking to 0; 3 counts finished glyphs: when all are, the done code becomes
 * (type + 3) * (meter not matched) and the word slot is freed. Spins advance by spin * frame step. */
extern u8 Voice_BigMoveB[];
extern u8 D_8009EE80[];
void HudPopup_DrawSpinningGlyph(u8 *glyph, u8 *def, u32 *ot, s32 alt_arg);
void HudPopup_UpdateGlyphs(u8 *def, s32 count_arg, u8 *p, u8 *done)
{
    u8 count = count_arg;
    s16 finished = 0;
    s32 i;
    u8 *g = p;
    *(u16 *)(p + 0x110) = *(u16 *)(p + 0x110) + (u16)g_FrameStep;
    for (i = 0; i < count; i++, def += 6, g += 0x20) {
        s8 type = p[0x105];
        u8 lit = (Voice_BigMoveB + 4)[0x48 + type * 0x4C];
        s16 hx = *(s16 *)(g + 0x16), hy = *(s16 *)(g + 0x18);
        s16 dx = ((((type - 3) << 4) | 7) - (hx - 0xE8)) >> 1;
        /* lit % 3 (retail: reciprocal multiply 0xAAAAAAAB; (lit * 171) >> 9 is the same quotient for a byte) */
        u8 row = lit - ((lit * 171) >> 9) * 3;
        s16 dy = (0xDB - hy - ((row + 1) * 7 + 3)) >> 1;
        s16 t;
        s32 fs;
        switch (g[0x1E]) {
        case 0:
            HudPopup_DrawGlyph(def, p[0x105], g, p[0x106], *(s16 *)(p + 0x110), i);
            t = *(u16 *)(g + 0x1A) + (u16)g_FrameStep;
            goto next_state;
        case 1: {
            s16 *sn = &g_SinTable[(*(s16 *)(g + 0x1A) & 0x3F) << 6];
            *(s16 *)(g + 0x12) = (hx * 0x1000 + *sn * dx) >> 12;
            *(s16 *)(g + 0x14) = (hy * 0x1000 + *sn * dy) >> 12;
            fs = g_FrameStep;
            *(u16 *)(g + 2) = *(u16 *)(g + 2) + *(s16 *)(g + 0xA) * fs;
            *(s16 *)(g + 0x10) = ((*sn * 3) >> 1) + 0x1000;
            *(u16 *)(g + 0) = *(u16 *)(g + 0) + *(s16 *)(g + 8) * fs;
            *(u16 *)(g + 4) = *(u16 *)(g + 4) + *(s16 *)(g + 0xC) * fs;
            HudPopup_DrawSpinningGlyph(g, def, g_OrderingTableTop, p[0x106]);
            t = *(u16 *)(g + 0x1A) + (u16)g_FrameStep;
        next_state:
            *(s16 *)(g + 0x1A) = t;
            if (!(t < *(s16 *)(g + 0x1C))) {
                u16 step = *(u16 *)(p + 0x102);
                *(s16 *)(g + 0x1A) = 0;
                *(u16 *)(g + 0x1C) = step;
                g[0x1E]++;
            }
            break;
        }
        case 2: {
            s16 a = *(s16 *)(g + 0x1A) << 6;
            s16 *cq = &g_SinTable[(a & 0xFC0) + 0x400];
            *(s16 *)(g + 0x12) = ((hx + dx) * 0x1000 + dx * 0x1000 - *cq * dx) >> 12;
            *(s16 *)(g + 0x14) = ((hy + dy) * 0x1000 + dy * 0x1000 - *cq * dy) >> 12;
            fs = g_FrameStep;
            *(u16 *)(g + 0) = *(u16 *)(g + 0) + *(s16 *)(g + 8) * fs;
            *(u16 *)(g + 2) = *(u16 *)(g + 2) + *(s16 *)(g + 0xA) * fs;
            *(s16 *)(g + 0x10) = (g_SinTable[(a + 0x400) & 0xFFF] * 5) >> 1;
            *(u16 *)(g + 4) = *(u16 *)(g + 4) + *(s16 *)(g + 0xC) * fs;
            HudPopup_DrawSpinningGlyph(g, def, g_OrderingTableTop, p[0x106]);
            t = *(u16 *)(g + 0x1A) + (u16)g_FrameStep;
            *(s16 *)(g + 0x1A) = t;
            if (!(t < *(s16 *)(g + 0x1C))) {
                *(s16 *)(g + 0x1A) = 0;
                g[0x1E]++;
            }
            break;
        }
        case 3:
            finished = finished + 1;
            if (!(finished < count)) {
                *done = (type + 3) * (D_8009EE80[0xE8] ^ 1);
                p[0x104] = 0;
            }
            break;
        }
    }
    if (*(s16 *)(p + 0x110) >= 3)
        *(s16 *)(p + 0x110) = 0;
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
void HudPopup_DrawSpinningGlyph(u8 *glyph, u8 *def, u32 *ot, s32 alt_arg)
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
    RotMatrix(glyph, f.m);
    SetRotMatrix(f.m);
    f.c[0][0] = -((def[2] * *(s16 *)(glyph + 0x10)) >> 13);
    f.c[1][0] = (def[2] * *(s16 *)(glyph + 0x10)) >> 13;
    f.c[2][0] = f.c[0][0];
    f.c[3][0] = f.c[1][0];
    f.c[0][1] = -((def[3] * *(s16 *)(glyph + 0x10)) >> 13);
    f.c[1][1] = f.c[0][1];
    f.c[2][1] = (def[3] * *(s16 *)(glyph + 0x10)) >> 13;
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
        *(u16 *)(p + 0xE) = g_HudSprites[2].clut + (*(u16 *)(def + 4) << 6);
    else
        *(u16 *)(p + 0xE) = g_HudSprites[2].clut + 0x140;
    *(u16 *)(p + 0x16) = g_HudSprites[2].tpage;
    p[0x1C] = def[0];
    p[0xC] = def[0];
    p[0x15] = def[1];
    p[0xD] = def[1];
    p[0x24] = def[0] + def[2];
    p[0x14] = def[0] + def[2];
    p[0x25] = def[1] + def[3];
    p[0x1D] = def[1] + def[3];
    *(u16 *)(p + 0x8) = *(u16 *)(glyph + 0x12) + (u16)f.c[0][0];
    *(u16 *)(p + 0x10) = *(u16 *)(glyph + 0x12) + (u16)f.c[1][0];
    *(u16 *)(p + 0x18) = *(u16 *)(glyph + 0x12) + (u16)f.c[2][0];
    *(u16 *)(p + 0x20) = *(u16 *)(glyph + 0x12) + (u16)f.c[3][0];
    *(u16 *)(p + 0xA) = *(u16 *)(glyph + 0x14) + (u16)f.c[0][1];
    *(u16 *)(p + 0x12) = *(u16 *)(glyph + 0x14) + (u16)f.c[1][1];
    *(u16 *)(p + 0x1A) = *(u16 *)(glyph + 0x14) + (u16)f.c[2][1];
    *(u16 *)(p + 0x22) = *(u16 *)(glyph + 0x14) + (u16)f.c[3][1];
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    g_PrimNext = g_PrimNext + 0x28;
}

/* 80092818 (504 B) Retail: the nine-glyph jitter word (JitterWord_Glyphs, Fever time) from HUD sheet 2:
 * each glyph at pen + XAdjust[i] + 134 + rand()%5, y 102 + rand()%5, scale (rand()%16)*64 + 0xE00 (rand in
 * that order), drawn by the executable's scaled-centred POLY_FT4 into slot 1 of the top ordering table; the
 * pen advances by width + XAdjust[i]. */
extern u8 JitterWord_Glyphs[];       /* nine 6-byte glyph defs */
extern s8 JitterWord_XAdjust[];
void PolyFT4_DrawScaledCentered_Exe(s32 r, s32 g, s32 b, s32 cx, s32 cy, s32 u, s32 v, s32 clut, s32 w,
                                    s32 h, s32 tpage, s32 scale, s32 semi, u32 *ot);
void Hud_DrawJitterWord(void)
{
    s32 i;
    s16 pen = 0;
    HudTimSprite *t = &g_HudSprites[2];
    for (i = 0; i < 9; i++) {
        u8 *g = JitterWord_Glyphs + i * 6;
        s16 x, y, scale;
        x = JitterWord_XAdjust[i] + pen + 0x86 + rand() % 5;
        y = rand() % 5 + 0x66;
        scale = (rand() % 16) * 64 + 0xE00;
        PolyFT4_DrawScaledCentered_Exe(0x80, 0x80, 0x80, x, y, (u8)(t->u + g[0]), (u8)(t->v + g[1]),
                                       (u16)(t->clut + (*(u16 *)(g + 4) << 6)), g[2], g[3], t->tpage, scale,
                                       0, g_OrderingTableTop + 1);
        pen = pen + (g[2] + JitterWord_XAdjust[i]);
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
void Font_DrawNumber(s32 r, s32 g, s32 b, s32 x, s32 y, s32 font, s32 a6, s32 a7, s32 value);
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

extern s16 D_8009EE00;                /* result banner timer (frames of match step 5) */
extern u8 D_8009EE10[] __attribute__((aligned(16)));  /* two 0x14-byte score panel records: +0 left rgb, +4 right rgb,
                                       * +8 / +0xC current right / left rgb, +0x10 s16 timer, +0x12 s16 effect */
extern u8 D_8009EE40[];               /* attack-stock animator of side 0 (7 bytes; side 1 at 8009EE47) */
extern u8 D_8009EE70[];               /* two 6-byte button pop-ups: +5 active */
extern u8 D_8009EF70[];               /* two 0x226-byte pop-up sides */
extern u8 D_8009EE50[] __attribute__((aligned(16)));  /* (game_flow.h) the two score counters */
void LampMeter_Init(void);

/* 80093954 (384 B) Retail: reset the match HUD: banner timer, both sides' score panels (current colours
 * blue 0x7F), attack-stock animators (shown 2), score counters, pop-up sides and button pop-ups; then the
 * lamp meter. Bytes +3/+7/+0xB/+0xF of a panel record are left as they are. */
void Hud_ResetMatchState(void)
{
    s32 side;
    D_8009EE00 = 0;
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
        HudPopup_ResetSide(D_8009EF70 + side * 0x226);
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
        s16 t = (u16)D_8009EE00 + (u16)g_FrameStep;
        D_8009EE00 = t;
        if (!(t < 0x8C)) {
            D_8009EE00 = 0x8C;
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

#define g_HudSpriteBytes ((u8 *)g_HudSprites)   /* 80055FCC as bytes: 0x30-byte sprite records: +0xE u, +0xF v, +0x14 clut,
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

INCLUDE_ASM(const s32, "game_flow", RetryMenu_Draw);

void func_800962EC(void) {
}

INCLUDE_ASM(const s32, "game_flow", Match_Prepare);

INCLUDE_ASM(const s32, "game_flow", Match_Update);

INCLUDE_ASM(const s32, "game_flow", Campaign_RecordClearUnlocks);

/* 80096A58 (60 B) Retail: stop all SFX, mix level 0, close the sound banks from 2, mark the stop. */
void Match_StopAudio(void)
{
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
}

INCLUDE_ASM(const s32, "game_flow", GameFlow_FinishMatch);

INCLUDE_ASM(const s32, "game_flow", GameFlow_Update);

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

INCLUDE_ASM(const s32, "game_flow", Pause_UpdateMenu);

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

INCLUDE_ASM(const s32, "game_flow", LoopSfx_UpdateFade);

/* 80097AAC (104 B) Retail: play the queued sound in slot 14 on a beat with index % 4 == 2. */
void Sfx_PlayQueuedOnBeat(void)
{
    if ((u16)g_QueuedBeatSound != 0xFFFF && ((u16)g_BeatIndex & 3) == 2) {
        Sfx_PlayInSlot(14, (u16)g_QueuedBeatSound, -1, -1, -1);
        g_QueuedBeatSound = -1;
    }
}

INCLUDE_ASM(const s32, "game_flow", Hiro_PlayVoice);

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

INCLUDE_ASM(const s32, "game_flow", Hud_DrawCommandFrame);

INCLUDE_ASM(const s32, "game_flow", TimingGauge_Draw);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawCommandRow);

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
