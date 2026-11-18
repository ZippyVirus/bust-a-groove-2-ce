/* heat_post_draw.c -- BAG2 Heat's stage (stage 0, BUST2.BIN entry 234 item 0, loaded at 801DB1B8): the post-draw
 * callback and its effect pass, decompiled 2026-11-18 while adding the WIDESCREEN near-plane clipper
 * (notes/ws_heat_strike_20261118/HANDOFF.md). Readable C checked against the retail bytes; documentation only.
 *
 * Exe_FrameUpdateB (8002F1EC) calls g_StagePostDraw[kind] (80052F78) after every stage object is queued; for kind 0
 * the table holds 801E51EC. CE (2026-11-18) replaces its first call (801E51F4, `jal 801DC2D4`) with
 * `jal CE_HeatClip_Post` (801E71A8, NEW CE CODE appended after the overlay's BSS, tools/stage_speed/near_clip.c), which
 * calls HeatStage_EffectPass itself and then the clipper; WIDESCREEN off, the clipper returns at once.
 */
typedef short s16;
typedef int s32;

extern s32 g_FrameStep;              /* 8006EE8C: vblanks this frame (Frame_Begin copies 8005E6BC) */
extern s16 g_GameType;               /* 8005E6A4 */
static s32 heat_effect_clock;        /* 801E7198, overlay BSS */

void HeatStage_FadeQuad(s16 level);  /* 801DCFBC: one POLY_G4 (SetPolyG4 8004AE8C) from g_PrimNext, SetSemiTrans(1);
                                        its colour comes from level (Likely: a fade over the picture) */
void HeatStage_Effects(void);        /* 801DC33C: 1,444 bytes, the stage's per-frame effects (not decompiled) */
void Exe_80022D48(void);             /* main executable; also called by other stages' post-draw callbacks */

/* 801DC2D4 (Likely name: the effect pass). Confirmed from the listing: */
int HeatStage_EffectPass(void)
{
    s32 t;

    heat_effect_clock += g_FrameStep;          /* 801DC2DC..801DC2F0 */
    t = heat_effect_clock >> 1;
    if (t < 0x101 && g_GameType != 4)          /* the first 0x100 steps of the stage, not in game type 4 */
        HeatStage_FadeQuad((s16)(0x100 - t));  /* 801DC31C */
    HeatStage_Effects();                       /* 801DC324 */
    return 1;
}

/* 801E51EC (Confirmed: g_StagePostDraw[0]). */
void HeatStage_PostDraw(void)
{
    HeatStage_EffectPass();                    /* 801E51F4: CE -> CE_HeatClip_Post, which calls this first */
    Exe_80022D48();                            /* 801E51FC */
}
