/*
 * bag1_billboard.c -- DECOMPILED BAG1 CODE (USA SCUS_942.63): the world-space billboard sprite
 * 80035A30 that Burger Dog's frame hook calls for the hot dog (and Hamm's for his burger sprite),
 * plus the texture-record loader that fills the record the call reads.
 *
 * NOT CE code. Hand-written C from notes/bdog_port/exe_80035A30.lst (exe_listing.py) and
 * a whole-exe listing (python exe_listing.py 80010000 80050000; not kept), every statement checked against the instructions. Labels: Confirmed = read in the
 * code / bytes; Likely = strong evidence; Unknown = open.
 *
 * Library routines (Confirmed by their bodies, exe_listing.py):
 *   8004AFFC SetRotMatrix(m)    ctc2 m[0..0x13] -> GTE control 0..4 (RT)
 *   8004B08C SetTransMatrix(m)  ctc2 m->t[0..2] (+0x14..+0x1C) -> GTE control 5..7 (TR)
 *   8004B47C RotTransPers(v, *sxy, *p, *flag): lwc2 VXY0/VZ0; RTPS; *sxy = SXY2; *p = IR0;
 *            *flag = FLAG (cfc2 $31); returns SZ3 >> 2
 *   8004AE2C ApplyMatrixSV(m, v, out): loads m into RT itself, MVMVA (RT*V0), out = IR1..IR3
 *   8004FB0C SetPolyFT4(p)      p->len (+3) = 9, p->code (+7) = 0x2C
 *   8004FA0C SetSemiTrans(p, a) code |= 2 if a, else code &= ~2
 * Globals: 800613B8 MATRIX camera (world -> view; the same matrix 80030030 composes with every
 * node's +0x2C world matrix into node +0x6C, Confirmed), 80056D48 u8 *next primitive (bump
 * allocator, no bound check), the OT passed by the caller (the overlay passes *(800774E4)).
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 x, y, z, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;

typedef struct {                 /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;                     /* +0x00 OT link (low 24 bits) | len << 24 */
    u8 r0, g0, b0, code;         /* +0x04 .. +0x07 */
    s16 x0, y0; u8 u0, v0; u16 clut;    /* +0x08 */
    s16 x1, y1; u8 u1, v1; u16 tpage;   /* +0x10 */
    s16 x2, y2; u8 u2, v2; u16 pad1;    /* +0x18 */
    s16 x3, y3; u8 u3, v3; u16 pad2;    /* +0x20 */
} POLY_FT4;

extern MATRIX g_camera;          /* 800613B8 */
extern u8 *g_prim_next;          /* 80056D48 */
extern void SetRotMatrix(MATRIX *m);                                  /* 8004AFFC */
extern void SetTransMatrix(MATRIX *m);                                /* 8004B08C */
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);     /* 8004B47C */
extern void SetPolyFT4(POLY_FT4 *p);                                  /* 8004FB0C */
extern void SetSemiTrans(POLY_FT4 *p, int abe);                       /* 8004FA0C */

/* =============================================================================================
 * 80035A30  Billboard (13 arguments; args 5..13 on the stack at caller sp+0x10..+0x30). Confirmed.
 *
 *   r, g, b   modulation colour (0x80 = texture unchanged), written to r0/g0/b0
 *   pos       WORLD position (SVECTOR); projected with the camera matrix the routine loads itself
 *   u, v      texel of the sprite's top-left corner, absolute in the texture page (no record
 *             offset is added here)
 *   clut      CLUT id written as is
 *   w, h      sprite size in texels (u1 = u+w-1, v2 = v+h-1; u8 arithmetic)
 *   tpage     tpage id; semi != 0 ORs ABR = semi-1 into bits 5-6
 *   size      size factor (the hot dog passes base X scale * 64 / 88; Hamm base / 2)
 *   semi      0 = opaque; n = semi-transparent with ABR n-1 (0 = 50/50, 1 = add, 2 = sub, 3 = +25%)
 *   ot        ordering table base (the entry used is otz - 0x60)
 * ============================================================================================= */
void Billboard(int r, int g, int b, SVECTOR *pos, int u, int v, int clut, int w, int h,
               int tpage, int size, int semi, u32 *ot)
{
    s32 sxy, p, flag, otz, hw, hh;
    s16 sx, sy;
    POLY_FT4 *q;

    SetRotMatrix(&g_camera);                 /* 80035A94: GTE RT = camera rotation */
    SetTransMatrix(&g_camera);               /* 80035A9C: GTE TR = camera translation */
    otz = RotTransPers(pos, &sxy, &p, &flag);/* 80035ABC: otz = SZ3 / 4 */

    /* 80035AC8: near/far rejection: draw only for 0x60 <= otz < 0x1060 ... */
    if ((u32)(otz - 0x60) >= 0x1000) return;
    /* 80035AD8: ... and only if the GTE FLAG summary bit (bit 31: any overflow/saturation
     * of MAC1-3, IR1-2, SX2/SY2, SZ3, ...) is clear */
    if (flag < 0) return;

    /* 80035AE4..80035B18: half width. (s16)w * size, << 5, signed /5 (magic 0x66666667,
     * HI >> 1, minus the sign), then signed / otz. */
    hw = ((((s16)w * size) << 5) / 5) / otz;
    /* 80035B1C..80035B48: half height: ((s16)h * size) << 2, / otz. */
    hh = (((s16)h * size) << 2) / otz;
    /* So the screen quad is 2*hw x 2*hh pixels, hw/hh = (w/h) * 1.6: the routine stretches x
     * by 32/5 against y's 4 (a fixed pixel-aspect factor; why 1.6 is Unknown, Likely the
     * display mode). Hot dog (w 64, h 47, size 64): hw = 26214 / otz, hh = 12032 / otz. */

    q = (POLY_FT4 *)g_prim_next;             /* 80035B2C: allocated only after the checks */
    g_prim_next += sizeof(POLY_FT4);         /* 0x28 */
    SetPolyFT4(q);                           /* len 9, code 0x2C: textured, opaque, modulated */
    if (semi) {
        SetSemiTrans(q, 1);                  /* code 0x2E */
        tpage |= (semi - 1) << 5;            /* ABR */
    }
    q->r0 = r; q->g0 = g; q->b0 = b;         /* flat colour (no Gouraud) */
    q->u0 = u;             q->v0 = v;
    q->u1 = u + w - 1;     q->v1 = v;
    q->u2 = u;             q->v2 = v + h - 1;
    q->u3 = u + w - 1;     q->v3 = v + h - 1;
    q->clut = clut;
    q->tpage = tpage;
    sx = (s16)sxy;                           /* SXY2 includes the GTE screen offset OFX/OFY */
    sy = (s16)(sxy >> 16);
    q->x0 = sx - hw; q->y0 = sy - hh;
    q->x1 = sx + hw; q->y1 = sy - hh;
    q->x2 = sx - hw; q->y2 = sy + hh;
    q->x3 = sx + hw; q->y3 = sy + hh;
    /* 80035C40: addPrim(&ot[otz - 0x60], q): 24-bit link, length byte kept */
    q->tag = (q->tag & 0xFF000000) | (ot[otz - 0x60] & 0x00FFFFFF);
    ot[otz - 0x60] = (ot[otz - 0x60] & 0xFF000000) | ((u32)q & 0x00FFFFFF);
}

/* 80035CA4 is the same routine with (r, g, b, pos, TexRec *rec, size, semi, ot): u/v/w/h/clut/
 * tpage come from the record (+0x0E u, +0x0F v, +0x10 w, +0x12 h, +0x14 clut, +0x16 tpage), the
 * only other difference being w/h read as u16 (Confirmed, exe_80035A30.lst lines 158-312). Not
 * used by Burger Dog's or Hamm's overlay. */

/* =============================================================================================
 * Texture records: 80057E54 is a static u32[2][14] of pointers to static record arrays
 * (P1 [id], P2 [14 + id]); B-Dog P1 -> 80057D34, P2 -> 80057DC4 (Confirmed: exe data).
 * Each array is terminated by a record whose name string is empty. The loader is 800382DC
 * (via 8003863C(records, dfs, first child)); the character loader at 8003A3xx first writes the
 * VRAM overrides (+0x06..+0x0D) from a per-side table. All Confirmed from the code below.
 * ============================================================================================= */
typedef struct {
    const char *name;    /* +0x00 label only: the loop reads name[0] as the terminator; B-Dog
                          * rec 0 "shop.tim", rec 1 "ham2.tim" (shared label), rec 2 "" */
    u8 packed;           /* +0x04 1 = decompress the DFS child first (8001E380) */
    u8 pad5;
    s16 clut_x, clut_y;  /* +0x06/+0x08 CLUT position override (-1 = keep the TIM header's) */
    s16 img_x, img_y;    /* +0x0A/+0x0C pixel-data position override (-1 = keep) */
    u8 u, v;             /* +0x0E = (img.x << (2-bpp)) & (0xFF >> bpp), +0x0F = img.y & 0xFF:
                          * the image's offset inside its texture page */
    s16 w, h;            /* +0x10 width in texels (img.w << (2-bpp)), +0x12 height */
    u16 clut;            /* +0x14 GetClut(clut.x, clut.y) (8004F9AC); 0xFFFF without a CLUT */
    u16 tpage;           /* +0x16 LoadTPage(pix, bpp, abr 0, img.x, img.y, w, h) (8004C6BC) */
    void *clut_data;     /* +0x18 zeroed */
    void *pix_data;      /* +0x1C zeroed */
    RECT clut_rect;      /* +0x20 CLUT rectangle as loaded (8004CF84 LoadImage) */
    RECT img_rect;       /* +0x28 pixel rectangle in VRAM units: +0x28 x, +0x2A y (what the
                          * overlays' eye MoveImage uses), +0x2C w, +0x2E h */
} TexRec;                /* 0x30 bytes */

/* Override tables written by the character loader before 800382DC (8003A26C P1 / 8003A40C P2),
 * (clut_x, clut_y, img_x, img_y) per record slot (Confirmed: exe bytes):
 *   P1 80059324: rec0 (960, 0, 704, 256), rec1 (976, 0, 768, 256), rec2 (992, 0, 832, 384)
 *   P2 8005933C: rec0 (960,16, 960, 256), rec1 (976,16, 896, 256), rec2 (992,16, 832, 256)
 * Records load consecutive DFS children: children 0-2 go through the UI list (P1 800591A4
 * player1/pl1logo/vs.tim, P2 80059264 player2/pl2logo/now.tim), child 3 (DBI_) is loaded to
 * *(8001209C) = 801DA778 (P2 *(800120A0) = 801DDF94) by 8001E694, then rec0 <- child 4 (model
 * TIM 1) and rec1 <- child 5 (8003A1E8.. P1 / 8003A37C.. P2, Confirmed).
 *
 * B-Dog P1 rec0 at run time (child 4: 4 bpp, CLUT block 16x8, pixels 64x256 VRAM units):
 *   img_rect (704, 256, 64, 256): one whole 4-bit texture page, page-aligned
 *   u, v = 0, 0; w, h = 256, 256; tpage = page (11, 1), 4 bpp, ABR 0 = 0x001B (Likely value:
 *   libgpu GetTPage formula; the code calls LoadTPage, whose return is stored)
 *   clut_rect (960, 0, 16, 8): 8 CLUT rows; clut = (0 << 6) | (960 >> 4) = 0x003C
 * P2 rec0: img (960, 256), CLUT (960, 16): clut 0x043C, tpage page (15, 1) = 0x001F (Likely).
 * The hot dog's clut + 0x140 = 5 rows down (0x017C / 0x057C): row 5 of his own 8 rows.
 * Hamm's + 0x240 = row 9 of his 11 rows. */
