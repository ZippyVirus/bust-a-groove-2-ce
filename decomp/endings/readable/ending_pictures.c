/* MANUALLY MAINTAINED. Readable C of the retail (USA) full-screen picture path of the ending draw routine
 * (overlay #3, Stage Play, RAM 0x8008F6C0) and of the frame's camera call after it. Decompiled 2026-11-19 from the
 * USA bytes (extracted/USA/BUST2.BIN entry 3, identical to the Studio baseline at every address below) for the
 * WIDESCREEN ending bars (tools/ending_ws_bars.py). NOT recompilable source; names are CE names.
 * Confidence tags: Confirmed = read from the instructions and checked against data/runtime; Likely = consistent
 * with every use found. Only the block marked NEW CE is CE code. Types: ending_subtitles.c. */

extern EndingDisplay g_EndingDisplay[16];        /* 0x801C9DA8, 12-byte slots {end, x, y, type, image, blend} */
extern s32 g_EndingTimer;                        /* 0x801C9EA0 */
extern TexDesc *g_EndingPictureDescs0;           /* 0x80099A98: type 0 (Confirmed load, 80093658) */
extern TexDesc *g_EndingLastBankDescs;           /* 0x801C9E68: type 1 (Confirmed load, 80093668) */
extern TexDesc *g_EndingCgDescs[3];              /* 0x80099A9C (type-4 slot, unreachable), A0 = type 2, A4 = type 3:
                                                    the CG slideshow halves (Confirmed loads 80093678/88/98) */
extern u32 *g_PrimNext;                          /* 0x80052E10 */
extern u32 *g_OrderingTableTop;                  /* 0x8006EE74 (relinked 80070314): 4-entry HUD table */

/* 0x80093428..0x80093914: one pass over the 16 display slots (Confirmed).
 * Type 4 = image list (EndingDisplay_DrawImage, ending_subtitles.c); types 8 and up draw nothing (sltiu/beqz at
 * 80093634); types 0..7 dispatch through the jump table 0x8008F7C4 =
 *   {80093658, 80093668, 80093688, 80093698, 80093678, 800936F4, 800936A8, 800936B4},
 * all of which continue at 80093700 with s5 = the descriptor list (0 = no picture). Entry 4 is never taken:
 * the type-4 test (addiu v0, zero, 4 / bne v1, v0, 80093634 at 80093488) branches to the table only when the
 * type is not 4. */
void EndingDisplay_DrawAll(void)
{
    int i;
    for (i = 0; i < 16; i++) {                                     /* 80093914..80093924 */
        EndingDisplay *d = &g_EndingDisplay[i];
        TexDesc *list = 0;
        if (d->end < 0) continue;                                  /* free slot (bltz 80093460) */
        if (*(s32 *)0x801C9E94 >> 12 >= 0xFF) goto expire;         /* 80093468..8009347C (meaning not followed) */
        if (d->type == 4) { EndingDisplay_DrawImage(d); goto expire; }
        switch (d->type) {
        case 0: list = g_EndingPictureDescs0; break;
        case 1: list = g_EndingLastBankDescs; break;
        case 2: list = g_EndingCgDescs[1]; break;                 /* 80093688 */
        case 3: list = g_EndingCgDescs[2]; break;                 /* 80093698 */
        case 5: /* 800936F4: no picture; a local flag = 3 (sp+0x68), read after the loop (not followed) */ break;
        case 6: case 7:                                            /* 800936A8 / 800936B4 (Likely: blank and fade) */
            Ending_FillRect(d->type == 6 ? 0 : -0x80, 0, 0, 0, 0, 0, 512, 240, 2);   /* 0x80094BA0 */
            break;
        default: break;                                            /* 8 and up */
        }
        if (list) {                                                /* 80093700..800938D4 (Confirmed) */
            u32 *p = g_PrimNext;  SPRT *s = (SPRT *)(p + 2);
            TexDesc *t = &list[d->image];                          /* 48-byte descriptors */
            u16 tpage = t->tpage;                                  /* +16 */
            g_PrimNext = p + 7;                                    /* DR_MODE (8 bytes) + SPRT (20 bytes) */
            SetSprt(s);                                            /* 0x8004AECC */
            if (d->blend) { SetSemiTrans(s, 1); tpage |= (d->blend - 1) << 5; }   /* 0x8004AD9C */
            setRGB0(s, 0x80, 0x80, 0x80);
            s->x0 = d->x;  s->y0 = d->y;
            s->u0 = t->u0;  s->v0 = t->v0;  s->clut = t->clut;  s->w = t->w;  s->h = t->h;   /* +0E +0F +14 +10 +12 */
            SetDrawMode((DR_MODE *)p, 1, 1, tpage, 0);             /* 0x8004AF6C */
            AddPrim(&g_OrderingTableTop[3], s);                    /* the HUD table: WIDESCREEN squeezes it in 3D */
            AddPrim(&g_OrderingTableTop[3], p);                    /* frames (tools/widescreen/hud.S) */
        }
    expire:                                                        /* 800938D8..80093910 */
        if (g_EndingTimer >= d->end) d->end = -1;
    }
}

/* 0x80093AB0..0x80093AEC, after the display pass (Confirmed): the ending frame runs the camera director, whose
 * Camera_BuildView (0x80017A50) marks "3D this frame" in the camera MATRIX pad 0x8005E4E2 (CE, tools/widescreen.py).
 * The show stage is therefore 3D every ending frame, slideshow included. */
static void Ending_FrameCamera(void)
{
    Exe_FrameUpdateA();                                            /* 80093AE8: jal 0x8001361C */
}

/* ---- NEW CE 2026-11-19 (tools/ending_ws_bars.py) ----------------------------------------------------------------
 * Types 2 and 3 jump to the unreachable type-4 slot (80093678), now `g_EndingPictureFlag = 1` and on to 80093700;
 * 80093AE8 calls CE_EndingPictureFrame (800926C8, over the dead "no ending" set-up tail) instead: */
static u8 g_EndingPictureFlag;                                     /* 0x80092704 */

void CE_EndingPictureFrame(void)
{
    Exe_FrameUpdateA();
    if (g_EndingPictureFlag) {                                     /* a CG picture was drawn this frame */
        g_EndingPictureFlag = 0;
        *(volatile u16 *)0x8005E4E2 = 0;                           /* not 3D: WIDESCREEN pillarboxes it, no squeeze */
    }
}
