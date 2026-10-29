/*
 * bag2_select_externals.h -- everything the select code uses that lives outside
 * the Character Select and Select Extension programs, plus runtime-only RAM.
 *
 * MANUALLY MAINTAINED. Addresses are the authority; names are this project's.
 * Confidence per entry follows annotations.json ("externals" / "globals").
 * The address macros make each global's location explicit. A few BSS globals
 * are extern symbols with the address in an @ marker; the C build
 * (tools/ce_c_functions.py) binds them so each access has its own %hi/%lo pair,
 * which tools/relayout.py needs where GCC would share one lui with an unmoved
 * address (export_decomp.LINKED_GLOBALS). This header is also a C build input; only the reviewed linker roots and
 * explicit external bindings are integrated into the disc.
 */
#ifndef BAG2_SELECT_EXTERNALS_H
#define BAG2_SELECT_EXTERNALS_H

#include "bag2_select_types.h"

#define RAM(type, addr) (*(type *)(addr))

/* ---- Runtime RAM owned by the select screen (never on disc) ---------------- */
#define g_SelectIconGroup     RAM(SelectIconGroup, 0x80097000) /* CE location; retail 0x80096CEC */
#define g_SelectCursor        ((SelectCursor *)0x80096EFC) /* [0]=P1 [1]=P2 [2]=stage cursor */
#define g_PanelSlot           ((SelectMotion *)0x80096F5C) /* [0]=P1 [1]=P2 [2]=stage panel */
#define g_SelectFrameCounter  RAM(s32, 0x80096F80)
#define g_ProfileText         ((char *)0x80096F8C) /* 0x80096F8C..0x80096FC7 */
#define g_Entry13Buffer       ((u8 *)0x80096FCC) /* compressed entry 13 */
/* Inside the Character Select program but zero on disc: */
#define g_SelectScreen        RAM(SelectScreenState, 0x80096CBC)

/* ---- Main executable globals (Confirmed unless noted) ---------------------- */
#define g_GameType            RAM(s16, 0x8005E6A4) /* Likely values: 1 1P, 2 VS, 3 one-player + stage select (CE Debug Practice), 4 Dance View, 5 ending */
#define g_GlobalState         RAM(s32, 0x8005E7B4) /* 33 = overlay transition */
#define g_NextState           RAM(s32, 0x80060CC0)
#define g_NextOverlayMode     RAM(s8, 0x80060CC4)
#define g_PlayerCharacter     ((s32 *)0x8005FB90) /* [side] */
#define g_PlayerCostume       ((u8 *)0x8005FB58) /* [side]; CE uses 2/3 for Frida */
#define g_PlayerCommandMode   ((u8 *)0x8005FBBC) /* [side] */
#define g_ActiveSide          RAM(s8, 0x8005FBB8)
#define g_StageId             RAM(s16, 0x8005FB56)
#define g_StageRandom         RAM(u8, 0x8005FB4C) /* Likely */
#define g_ChallengerFlag      RAM(u8, 0x8005FB71) /* Likely */
extern u8 g_RouteIndex; /* @0x8005FB50 */
extern u8 g_RouteNode; /* @0x8005FC7C */
#define g_RouteTable          ((u8 *)0x800526AC) /* 4 routes x 17 */
#define g_SaveUnlockFlags     ((u8 *)0x8004F667) /* 8 bytes -> objects 6, 11..17 */
#define g_SaveDanceViewFlags  ((u8 *)0x8004F66F) /* 18 bytes, Likely */
#define g_XaTrackPlaying      RAM(s16, 0x8008A350) /* -1 = none */
#define g_FrameStep           RAM(s32, 0x8006EE8C) /* frames since last update (Frame_Begin) */
#define g_PrimNext            RAM(u32 *, 0x80052E10) /* GPU packet allocator */
#define g_OrderingTable       RAM(u32 *, 0x8006EE88) /* UI ordering table */
#define g_OrderingTableTop    RAM(u32 *, 0x8006EE74) /* 4-entry table: text and the exit fade */
#define g_SinTable            ((s16 *)0x8004F800) /* Likely 4096-step sine; +0x400 = cosine */
#define g_UnknownE6CC         RAM(s32, 0x8005E6CC) /* cleared at init. Unknown */
#define g_CE_DebugRoute       ((u8 *)0x8002ED48) /* CE: [0]==2 Debug Practice, [1] stage|0x80 */

/* Pad words, 8-byte stride per side. */
#define PAD_HELD(side)        RAM(u16, 0x8005FD60 + (side) * 8)
#define PAD_PRESSED(side)     RAM(u16, 0x8005FD62 + (side) * 8)

/* ---- Ordering-table slots (byte offsets into g_OrderingTable) -------------- */
/* Each select draw call links its packet at a fixed slot; observed offsets:   */
/* 0x28 tags/labels, 0x50 name labels, 0x78 cursor frame & profile frame,      */
/* 0xA0 icons, 0xC8 centre emblem, 0xF0 stage preview, 0x140 panel background, */
/* 0x190 portraits, 0x1B8 panel tint. Lower offset = drawn later (on top).     */
/* The "on top" ordering is Likely (standard PsyQ reverse OT).                 */

/* AddPrim as the overlay inlines it: prim->tag = (prim->tag & 0xFF000000) |
 * (*slot & 0xFFFFFF); *slot = (*slot & 0xFF000000) | (prim & 0xFFFFFF). */
#define OT_LINK(slot_ptr, prim)                                                   \
    do {                                                                          \
        ((u32 *)(prim))[0] = (((u32 *)(prim))[0] & 0xFF000000u) | (*(slot_ptr) & 0xFFFFFFu); \
        *(slot_ptr) = (*(slot_ptr) & 0xFF000000u) | ((u32)(prim) & 0xFFFFFFu);    \
    } while (0)
#define OT_SLOT(byte_offset)  ((u32 *)((u8 *)g_OrderingTable + (byte_offset)))

/* GPU packets as laid out by the PsyQ Set* helpers (standard libgpu layouts). */
typedef struct { u32 tag; u32 code; } DR_TPAGE;                                    /* 8 bytes */
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SPRT; /* 20 bytes */
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 w, h; } TILE;                      /* 16 bytes */
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, pad; s16 x1, y1; } LINE_G2; /* 20 bytes */
typedef struct {                                                                                  /* 40 bytes */
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

/* ---- External routines ----------------------------------------------------- */
/* Main executable, PsyQ / BIOS (Confirmed from stubs or debug strings): */
int  LoadImage(const s16 *rect, const void *data);          /* 80048234 */
int  LoadImage2(const s16 *rect, const void *data);         /* 8004A6A4, used for CLUTs */
void SetPolyFT4(void *p);                                   /* 8004AE6C (Likely) */
void SetSprt(void *p);                                      /* 8004AECC */
void SetTile(void *p);                                      /* 8004AEEC */
void SetLineG2(void *p);                                    /* 8004AF2C */
void SetSemiTrans(void *p, int on);                         /* 8004AD9C (Likely) */
void SetDrawTPage(void *p, int dfe, int dtd, int tpage);    /* 8004AF6C Confirmed: one GP0 0xE1 word */
char *strncpy(char *d, const char *s, int n);               /* 8004B58C */
int  strlen(const char *s);                                 /* 8004B59C */
void *memset(void *d, int c, int n);                        /* 8004B5CC */
int  rand(void);                                            /* 8004B5DC */

/* Main executable, game code. Confidence and evidence per routine are in
 * annotations.json ("externals"); bodies are in raw/external/. */
int  Archive_LoadEntry(int entry, void *dest);              /* 8001F6C0 Confirmed: start read + poll until done */
int  IsBpeMagic(const void *p);                             /* 8001F89C Confirmed: *p == 'BPE_' */
int  Archive_GetChild(void *archive, int index, void **out);/* 8001F8CC Likely: returns size */
void Bpe_Decompress(const void *src, void *dst, void *info);/* 80035DC4 Likely */
int  TimTable_DecompressUpload(TimSprite *table, void *archive, int child); /* 800302CC Confirmed: BPE-decompress + LoadImage each record now; returns next child */
int  TimTable_Resolve(TimSprite *table, void *archive, int child);          /* 80030310 Confirmed: fill records, no upload; returns next child */
void Font_DrawText(u8 r, u8 g, u8 b, s16 x, s16 y, u16 palette, int semi, s16 font,
                   const char *text);                       /* 8001F970 Confirmed: palette >= 16 = second sheet; max 60 chars; links into g_OrderingTableTop */
int  Font_TextWidth(const char *text, int font);            /* 8001FD40 Confirmed */
void Sfx_Play(int id, int a, int b, int c);                 /* 8002D230 Confirmed: first free of 14 slots; 0x200 move, 0x201 decide, 0x202 challenger/VS */
int  Sound_OpenBankGroup(void *archive, int group);         /* 8002CDF4 Likely: header/body/sequence triplets; returns handle or -1 */
void Sound_CloseBanksFrom(int handle);                      /* 8002CE88 Likely */
int  Sound_SetReverb(int type, int depth_l, int depth_r);   /* 8002D494 Likely: SPU reverb mode/enable/depth */
void Sound_SetMixLevel(int l, int r);                       /* 8002D574 Unknown target; scaled by the option level */
void Frame_ResetGraphics(void);                             /* 8002CA20 Confirmed: SetDispMask(0), packet buffers, GTE offset */
void Frame_Begin(void);                                     /* 8002C7F0 Confirmed: swap/clear ordering tables, g_FrameStep */
void Sound_UpdateVoiceSlots(void);                          /* 8002CFCC Likely: free SFX slots whose SPU voice ended */
void PolyFT4_DrawScaledCentered_Exe(u8 r, u8 g, u8 b, s16 cx, s16 cy, u8 u, u8 v, u16 clut,
                                    s16 w, s16 h, u16 tpage, int scale, int semi, u32 *ot); /* 8002D68C Confirmed: NOT mirrored */
void Xa_Stop(void);                                         /* 800356F8 Likely */
int  Xa_Play(int track, int flag);                          /* 80035760 Likely (docs) */
void Xa_SeekFile(int track);                                /* 80035930 Confirmed: CdlSeekL to XA file track/8 if idle */
void Xa_RequestFade(int v);                                 /* 80035A80 Likely */
void Xa_Update(int a);                                      /* 80035AA8 Likely (docs) */
void Xa_ApplyTrackVolume(int track);                        /* 80035BE0 Confirmed: master * table 0x80048E70[track] / 127 */
int  CE_StageForRouteOpponent(int marker);                  /* 800187CC Confirmed (CE base): 19 -> 0, >= 12 via table 0x80052E08 */

/* CE code reached by jumps (not calls) from the select programs; see
 * readable/external/ce_external_hooks.c. They return by jumping to a fixed
 * address in Character Select, so they are modelled as notes, not calls. */

#endif
