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
