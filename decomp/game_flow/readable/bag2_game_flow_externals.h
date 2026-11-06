/*
 * bag2_game_flow_externals.h -- GPU packet layouts, ordering-table and pad helpers,
 * and main-executable routine prototypes used by the Game Flow readable C.
 *
 * MANUALLY MAINTAINED. Globals are NOT defined here: they come from the generated
 * game_flow_globals.h (from annotations.json). Names, confidence and evidence of the
 * routines are in decomp/main_executable/annotations.json; their pseudocode is in
 * raw/external/. Documentation-grade C, not a build input.
 */
#ifndef BAG2_GAME_FLOW_EXTERNALS_H
#define BAG2_GAME_FLOW_EXTERNALS_H

#include "bag2_game_flow_types.h"

/* ---- GPU packets (standard PsyQ libgpu layouts; POLY_GT4 is defined, with
 *      field notes, in hud_score_and_match_setup.c where it is used) ------- */
typedef struct { u32 tag; u32 code; } DR_TPAGE;                                   /* 8 bytes, SetDrawTPage */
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

/* Image record filled by the resident TIM loaders (same layout as Character
 * Select's TimSprite, see ../../character_select/readable/bag2_select_types.h).
 * g_HudSprites (0x80055FCC) is an array of these. */
typedef struct TimSprite {
    char *name; s16 unk_04; s16 vram_clut_x, vram_clut_y, vram_pixel_x, vram_pixel_y;
    u8 u, v; s16 w, h; u16 clut, tpage; void *clut_data, *pixel_data;
    s16 clut_rect[4], pixel_rect[4];
} TimSprite;

/* AddPrim as the overlay inlines it (prim tag <- slot; slot <- prim). */
#define OT_LINK(slot_ptr, prim)                                                   \
    do {                                                                          \
        ((u32 *)(prim))[0] = (((u32 *)(prim))[0] & 0xFF000000u) | (*(slot_ptr) & 0xFFFFFFu); \
        *(slot_ptr) = (*(slot_ptr) & 0xFF000000u) | ((u32)(prim) & 0xFFFFFFu);    \
    } while (0)
#define OT_SLOT(byte_offset)      ((u32 *)((u8 *)g_OrderingTable + (byte_offset)))
#define OT_TOP_SLOT(index)        ((u32 *)g_OrderingTableTop + (index))

/* Pad words, 8-byte stride per side (held / newly pressed). */
#define PAD_HELD(side)        RAM(u16, 0x8005FD60 + (side) * 8)
#define PAD_PRESSED(side)     RAM(u16, 0x8005FD62 + (side) * 8)

/* ---- Main-executable routines (see decomp/main_executable/annotations.json) */
int  LoadImage(const s16 *rect, const void *data);                 /* 80048234 */
void SetPolyFT4(void *p);                                          /* 8004AE6C */
void SetPolyGT4(void *p);                                          /* 8004AEAC */
void SetSprt(void *p);                                             /* 8004AECC */
void SetTile(void *p);                                             /* 8004AEEC */
void SetLineG2(void *p);                                           /* 8004AF2C */
void SetSemiTrans(void *p, int on);                                /* 8004AD9C */
void SetDrawTPage(void *p, int dfe, int dtd, int tpage);           /* 8004AF6C */
void RotMatrix(const s16 *angles, void *matrix);                   /* 8004633C */
void SetRotMatrix(const void *matrix);                             /* 80045F4C */
void ApplyRotMatrixLV(const void *in, void *out);                  /* 80045C3C */
void *memset(void *d, int c, int n);                               /* 8004B5CC */
int  rand(void);                                                   /* 8004B5DC */
void Font_DrawText(u8 r, u8 g, u8 b, s16 x, s16 y, u16 palette, int semi, s16 font,
                   const char *text);                              /* 8001F970 (returns a width in places) */
int  Font_DrawNumber(u8 r, u8 g, u8 b, s16 x, s16 y, u16 palette, int semi, s16 font,
                     int value);                                   /* 8001FC48, returns the width */
int  Font_TextWidth(const char *text, int font);                   /* 8001FD40 */
void Frame_Begin(void);                                            /* 8002C7F0 */
void Frame_ResetGraphics(void);                                    /* 8002CA20 */
void Frame_EndCleanup(void);                                       /* 8002C9CC */
void Sound_UpdateVoiceSlots(void);                                 /* 8002CFCC */
int  Sound_SetReverb(int type, int depth_l, int depth_r);          /* 8002D494 */
void Sound_SetMixLevel(int l, int r);                              /* 8002D574 */
void Sound_CloseBanksFrom(int handle);                             /* 8002CE88 */
void Sfx_Play(int id, int a, int b, int c);                        /* 8002D230 */
void Sfx_PlayInSlot(int slot, int id, int a, int b, int c);        /* 8002D050 */
void Sfx_SetSlotVolume(int slot, int vol_l, int vol_r);            /* 8002D3C0 */
void Sfx_StopAll(void);                                            /* 8002CF88 */
void Tile_AddRect(const s16 *rect, const u8 *rgb, u32 *ot);         /* 8002E96C */
void Pad_SetVibration(int mode, int port, int frames);             /* 80022BE4 */
void Xa_Stop(void);                                                /* 800356F8 */
int  Xa_Play(int track, int flag);                                 /* 80035760 */
void Xa_RequestFade(int v);                                        /* 80035A80 */
void Xa_Update(int a);                                             /* 80035AA8 */
void Xa_ApplyTrackVolume(int track);                               /* 80035BE0 */
int  Scene_LoadStep(int poll);                                     /* 80033324: 0 start, 1 poll; 0 = done */
int  Fever_LoadStep(int poll);                                     /* 800313EC */
void Actor_BindData(void *obj, void *data);                        /* 80029088 */
int  Actor_GetAnimStatus(void *ctrl);                              /* 80027A80 */
void Actor_RequestClip(void *ctrl, int mode, int clip, int speed, u32 param); /* 80027B10 */
void Actor_SendEvent(void *actor, int event);                      /* 80030600 */
void Actor_StartEffect(void *actor, u16 id);                       /* 80019AE0: hit/streak/counter effect */
/* Pad judgement, readable C in decomp/main_executable/readable/pad_input.c: */
void PadJudge_OpenWindow(int delay);                               /* 80011700 */
void PadJudge_ReadBar(int side, int command, int final_opens);     /* 80011C3C: every frame, human side */
void PadJudge_FinishBar(int side, int command);                    /* 80011F00: once per bar, human side */
void PadJudge_ResetSides(void);                                    /* 80012084 */
void Match_ReplayReset(void);                                      /* 80031E70 */
void Exe_FrameUpdateA(void);                                       /* 8001361C */
void Exe_FrameUpdateB(void);                                       /* 8002F1EC */
/* CE routines in the main executable that Game Flow calls (see FLOW.md): */
int  CE_RemapRouteMarker(int marker);                              /* 800187B0: in/out in v1 */
void CE_FridaCpuCostumeJump(void);                                 /* 800187E8: j 0x800449EC */
/* CE_SelectedStage 8002D944 returns the stage in a1 and preserves v0/a0; it is
 * written inline in the readable C rather than as a prototype. */

#endif
