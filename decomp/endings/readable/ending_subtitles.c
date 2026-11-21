/* MANUALLY MAINTAINED. Readable C of the retail (USA) ending subtitle path in overlay #3
 * (BUST2.BIN row 3, RAM 0x8008F6C0). Decompiled 2026-11-05 from the overlay bytes
 * (notes/ending_issue_research/USA_stage.asm, identical to extracted/USA) for the English subtitle
 * feature (tools/ending_subtitles.py). NOT recompilable source; names are CE names.
 * Confidence tags: Confirmed = read from the instructions and checked against data/runtime;
 * Likely = consistent with every use found. Nothing below is new CE code. */

typedef struct EndingEvent {      /* script slot 3 record, 16 bytes (Confirmed: 80092FD0..8009307C) */
    u32 start;                    /* +0  frame; list ends at start < 0 (bltz 80092FB4) */
    s16 x, y;                     /* +4, +6 screen position */
    u8  type;                     /* +8  display type, see EndingDisplay_Draw */
    u8  image;                    /* +9  index into the winner's image list (type 4) */
    u8  blend;                    /* +A  0 = opaque, n = semi-transparency mode n-1 */
    u8  pad;
    s32 duration;                 /* +C  frames on screen */
} EndingEvent;

typedef struct EndingDisplay {    /* 16 active slots at 0x801C9DA8, 12 bytes (Confirmed) */
    s32 end;                      /* start + duration; < 0 = free */
    s16 x, y;
    u8  type, image, blend, pad;
} EndingDisplay;

typedef struct SpriteRect {       /* image list sprite record, 16 bytes (Confirmed: 800934F0..800935C0) */
    TexDesc *desc;                /* +0  48-byte texture descriptor prepared by the bank loader */
    u8  u, v;                     /* +4  added to desc->u0 (+0E) / desc->v0 (+0F) */
    u16 w, h;                     /* +6, +8 */
    s16 dx, dy;                   /* +A, +C added to the event position */
    u16 pad;
} SpriteRect;

typedef struct EndingImage { SpriteRect *rects; s32 count; } EndingImage;   /* 8 bytes */

extern EndingImage *g_EndingImageLists[18];   /* 0x8009A1A0, per winner (Confirmed) */
extern u16  g_EndingBankFiles[18][6];         /* 0x80099C24, BUST2.BIN rows (Confirmed, only reader 80091F50) */
extern void *g_EndingBankDescs[18][6];        /* 0x80099CFC, descriptor lists (Confirmed, only reader 80091F50) */
extern EndingEvent *g_EndingSlot3;            /* 0x801C9D98 */
extern struct { u32 time; u8 kind, pad; u16 arg; } *g_EndingSlot5;   /* 0x801C9E70, 8-byte records */
extern EndingDisplay g_EndingDisplay[16];     /* 0x801C9DA8 */
extern s32 g_EndingTimer;                     /* 0x801C9EA0, frames since the ending started */
extern u8  g_EndingBankCounter;               /* 0x801C9E92; ending init sets 1 (80092738) */
extern void *g_EndingLastBankDescs;           /* 0x801C9E68; read only by display type 1 (unused by scripts) */

/* 0x80091F50 EndingBank_Load(winner, bank)  Confirmed.
 * Reads BUST2.BIN row g_EndingBankFiles[winner][bank] synchronously (0x8001F6C0 + poll 0x8001F86C),
 * uploads its TIMs and fills the bank's descriptors with 0x8002FF80, and remembers the list. */
void EndingBank_Load(int winner, int bank)
{
    char buf[0x15050];
    do Cd_ReadFile(g_EndingBankFiles[winner][bank], buf); while (!Cd_ReadDone(buf));
    g_EndingLastBankDescs = g_EndingBankDescs[winner][bank];
    Tex_UploadList(g_EndingLastBankDescs, buf, buf, 0);
    /* 80092000..: post-processing of the same list (not needed here) */
}

/* 0x8009218C EndingStage_Command(cmd)  (jump table 0x8008F72C, 26 cases). Cases used here:
 *  0/1: stream the next CG bank (0x80091E24, separate table 0x80099BDC) until done;
 *  2:   stream CG banks 0 and 1;
 *  3:   EndingBank_Load(winner, g_EndingBankCounter++)   (80092238..8009225C)  Confirmed. */

/* 0x80092964..0x80092AA8, in EndingUpdate state 2: script slot 5.  Confirmed.
 * Records run in list order while record.time <= timer. kind (+4, jump table 0x8008F794):
 *  0: host actor method arg (0x80030600), 1: second actor method, 2: studio overlay 0x801DD8E0(arg),
 *  3: EndingStage_Command(arg), 4: per-winner handler (table 0x80099900). */
void EndingSlot5_Run(void)
{
    while (g_EndingSlot5->time >= 0 && g_EndingSlot5->time <= g_EndingTimer) {
        if (g_EndingSlot5->kind == 3) EndingStage_Command(g_EndingSlot5->arg);
        /* ... other kinds ... */
        g_EndingSlot5++;
    }
}

/* 0x80092FA0..0x80093084: script slot 3 -> active display slots.  Confirmed. */
void EndingSlot3_Run(void)
{
    while (g_EndingSlot3->start >= 0 && g_EndingSlot3->start <= g_EndingTimer) {
        EndingDisplay *d;
        for (d = g_EndingDisplay; d < g_EndingDisplay + 16; d++)
            if (d->end < 0) {
                d->end = g_EndingSlot3->start + g_EndingSlot3->duration;
                d->x = g_EndingSlot3->x; d->y = g_EndingSlot3->y;
                d->type = g_EndingSlot3->type; d->image = g_EndingSlot3->image; d->blend = g_EndingSlot3->blend;
                break;
            }
        g_EndingSlot3++;
    }
}

/* 0x80093428..0x800938DC (inside the ending draw routine): one pass over the 16 display slots.
 * Type 4 (Confirmed) draws an image of the winner's list, one textured sprite (SPRT, 0x8004AECC) per
 * record; count <= 0 draws nothing (blez 800934D4). Types 0..7 other than 4 pick a descriptor for
 * full-screen pictures (jump table 0x8008F7C4): 0 -> *0x80099A98, 1 -> g_EndingLastBankDescs,
 * 2 -> CG half 0x80099AA0, 3 -> 0x80099AA4 (the table's entry 4, 0x80099A9C, is unreachable),
 * 5/6/7 = fades and blanks (0x80094BA0). Details: ending_pictures.c (2026-11-19). */
void EndingDisplay_DrawImage(EndingDisplay *d)
{
    EndingImage *img = &g_EndingImageLists[g_Player1->character][d->image];
    SpriteRect *r = img->rects;
    int n;
    for (n = img->count; n > 0; n--, r++) {
        SPRT *s = Prim_Alloc(sizeof *s);
        u16 tpage = r->desc->tpage;                    /* +16 */
        SetSprt(s);
        if (d->blend) { SetSemiTrans(s, 1); tpage |= (d->blend - 1) << 5; }
        setRGB0(s, 0x80, 0x80, 0x80);
        s->x0 = r->dx + d->x;  s->y0 = r->dy + d->y;
        s->u0 = r->desc->u0 + r->u;  s->v0 = r->desc->v0 + r->v;
        s->clut = r->desc->clut;                      /* +14 */
        s->w = r->w;  s->h = r->h;
        AddPrim(OT_current, s);
        AddPrim(OT_current, DrMode(tpage));            /* 0x8004AF6C */
    }
}
