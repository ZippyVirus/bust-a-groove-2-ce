/*
 * stage_render_retail.c -- the vanilla USA stage-rendering path, from camera to GPU packet (Main Executable).
 *
 * RETAIL RECONSTRUCTION, 2026-11-25. Every routine below was read from the untouched USA executable
 *   extracted/USA/SLUS_011.59  sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab
 *   (disc image roms/Bust A Groove 2 (USA).bin, MD5 a91343a99ddc96854a556df6461a1587)
 * with notes/vanilla_stage_render_20261125/static/rdis.py (capstone + a GTE decoder); listings in
 * notes/vanilla_stage_render_20261125/listings/. No CE code appears here. The CE versions of the same routines
 * (CE_MeshBoxCull, the shortened renderer chain, the removed GTE waits, the Hamm stage cull) are documented in
 * mesh_draw.c and stage_visibility.c and are deliberately left out of this file.
 *
 * Evidence is FUNCTIONAL (behaviour equal on the tested inputs); no exact byte match is claimed for any routine.
 * Status per routine: [I] = read instruction by instruction from retail bytes; [D] = also run against the retail
 * bytes in unicorn (tools/test_stage_render_retail.py); [L] = also observed in the cold-booted retail run
 * (notes/vanilla_stage_render_20261125/TRACE.md). Field names are ours; confidence of a NAME is in annotations.json.
 *
 * Documentation C: it states what the retail code does in readable form. It is not compiled into any disc.
 * GTE operations are written as calls to the PsyQ libgte routine the code actually calls, or as gte_*() pseudo
 * operations where the game issues the command inline.
 */

typedef unsigned char u8;   typedef signed char s8;
typedef short s16;          typedef unsigned short u16;
typedef int s32;            typedef unsigned int u32;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;            /* 0x20 bytes */

/* ---- libgte (PsyQ), identified by their register traffic in the retail bytes [I] --------------------------- */
void SetRotMatrix(MATRIX *m);           /* 80045F4C  ctc2 c0..c4   (rotation)                                      */
void SetLightMatrix(MATRIX *m);         /* 80045F7C  ctc2 c8..c12  (light directions)                              */
void SetColorMatrix(MATRIX *m);         /* 80045FAC  ctc2 c16..c20 (light colours)                                 */
void SetTransMatrix(MATRIX *m);         /* 80045FDC  ctc2 c5..c7 from m->t                                         */
void SetBackColor(s32 r, s32 g, s32 b); /* 8004603C  ctc2 c13..c15 = r<<4, g<<4, b<<4 (ambient term of NC*)        */
void SetFarColor(s32 r, s32 g, s32 b);  /* 8004605C  ctc2 c21..c23 (the depth-cue colour; not called on this path) */
void SetGeomOffset(s32 ofx, s32 ofy);   /* 8004607C  ctc2 c24/c25 = ofx<<16, ofy<<16                               */
void SetGeomScreen(s32 h);              /* 8004609C  ctc2 c26                                                      */
s32  RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);   /* 800460AC  RTPS; *sxy = SXY2, *p = IR0,
                                                                  *flag = FLAG (c31), returns SZ3 >> 2         */
MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);                       /* 8004633C                                    */
MATRIX *RotMatrixZ(s32 r, MATRIX *m);   /* 80046E2C  rows 0 and 1 mixed through the sine table 80059820 (Likely)   */
VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *r);         /* 8004588C                                    */
MATRIX *TransMatrix(MATRIX *m, VECTOR *v);                      /* 80045DDC  m->t = v                          */
MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *r);          /* 8004572C  r = a*b, r.t = a*b.t + a.t        */
MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *r);            /* 8004561C  rotation part only                */
void Copy32Bytes(void *dst, void *src);                         /* 8001F0C8  unrolled MATRIX copy (game code)  */
void Matrix_ScaleByVector(MATRIX *m, s32 *scale);               /* 8001337C  m = m * diag(scale): GPF per COLUMN k
                                                                   with IR0 = (s16)scale[k]; stores MAC1..3 as s16 (game) */

/* ---- globals (retail addresses; CE relinks BSS by +0x14A0) ------------------------------------------------- */
extern MATRIX   g_CameraView;           /* 8005E4D0  world -> screen-space camera, X row pre-scaled by 1.6         */
extern MATRIX   g_CameraRot;            /* 8005E500  scratch: the unscaled view                                    */
extern SVECTOR  g_CameraAngles;         /* 8005E530                                                                */
extern s32      g_CameraPos[3];         /* 8005E538                                                                */
extern s16      g_CameraDistance;       /* 8005E548  subtracted from the third view-space translation term          */
extern u8       g_CameraDistQuarter;    /* 8005E4C4  nonzero: use g_CameraDistance >> 2 (Shorty's tunnel phase sets it) */
extern s32      g_CameraRoll;           /* 8005E560                                                                */
extern s32      g_CameraRollShake;      /* 8005E4C0  added to the roll while either 8005FC36 or 8005FC68 is nonzero */
extern u8      *g_StageObject;          /* 8008A2C8  the live stage record (layout below)                          */
extern u32      g_StageCullScale[13];   /* 80052E1C  K per stage kind 0..12: 0xC0000 for all but kind 5 = 0x240000  */
extern void   (*g_StagePreDraw[])(void);  /* 80052F44 */
extern void   (*g_StagePostDraw[])(void); /* 80052F78 */
extern MATRIX  *g_LightSource;          /* 80060CB8  set to stage+0x5C before each object's matrices are built      */
extern u32     *g_OrderingTable;        /* 8006EE88  current ordering-table base (biased per node while drawing)   */
extern s32      g_DisplayBuffer;        /* 8006EE90  0/1                                                           */

/*
 * The stage record (*g_StageObject). Offsets read by the routines below [I]; filled by Stage_BuildRecord
 * 80031C1C (see stage_overlay lifecycle notes).
 *   +0x00 u8   kind (stage number 0..12; indexes every per-stage table)
 *   +0x01 u8   root object count tested by the visibility loop
 *   +0x02 u8   node count (all objects); Stage_BuildRecord sets every per-node flag to 1 and every OT bias to 0
 *   +0x08 u8  *nodes_per_object[]   skipped when an object is not drawn
 *   +0x0C u8  *object_visible[]     this frame's result, one byte per root object (written at 8002F44C)
 *   +0x10 s16 *node_ot_bias[]       per node, in ordering-table entries (stage overlays animate it)
 *   +0x14 u8  *node_draw_flag[]     per node; Stage_DrawNode draws a node only when its byte is nonzero
 *   +0x20 Node *first_root          next root at Node+0x9C
 *   +0x28 MATRIX *object_matrix[]   0x20 each; the translation is the object's ORIGIN in world space
 *   +0x30 s32  (*object_scale)[4]   0x10 each: x, y, z scale (4096 = 1)
 *   +0x34 MATRIX stage_rig          identity at load (copied from 80052000); Camera_BuildView composes it in
 *   +0x5C MATRIX light_source       becomes g_LightSource
 *   +0x7C MATRIX light_colours      SetColorMatrix source
 *   +0x9C u8 back_r, back_g, back_b SetBackColor source
 */
typedef struct Node {
    u8 local[0x28];                     /* +0x00 file transform (rotation, scale at +8/+0xC/+0x10 as s32)        */
    MATRIX *local_matrix;               /* +0x28                                                                  */
    MATRIX world;                       /* +0x2C  built by Object_BuildMatrices, translation at +0x40              */
    MATRIX light;                       /* +0x4C  g_LightSource * world rotation                                  */
    MATRIX screen;                      /* +0x6C  g_CameraView * world: what the GTE uses to draw this node        */
    void *mesh;                         /* +0x8C                                                                  */
    struct Node *parent, *sibling, *child, *next_root;   /* +0x90 .. +0x9C                                       */
    u32 type;                           /* +0xA0  only type 1 draws on the stage path                             */
    u32 pad;
    u32 *packets[2];                    /* +0xA8  prebuilt GPU packets, one block per display buffer              */
} Node;

/* ============================================================================================================ */
/* 80017A50 Camera_BuildView [I][D]: one call per 3D frame, from Exe_FrameUpdateA 80013E18.                      */
/* ============================================================================================================ */
void Camera_BuildView(void)
{
    VECTOR *t = (VECTOR *)0x1F800010;                               /* scratchpad */
    s32 *aspect = (s32 *)0x1F800000;
    s32 roll;
    s16 dist;

    t->vx = -g_CameraPos[0];                                        /* 80017A60..80017A94 */
    t->vy = -g_CameraPos[1];
    dist = g_CameraDistQuarter ? (s16)g_CameraDistance >> 2         /* 80017A98..80017AB8: sll 16 / sra 18 */
                               : g_CameraDistance;
    t->vz = -g_CameraPos[2] - dist;                                 /* 80017AC4 */
    RotMatrix(&g_CameraAngles, &g_CameraRot);                       /* 80017ADC */
    roll = g_CameraRoll;
    if (*(s16 *)0x8005FC36 != 0 || *(s16 *)0x8005FC68 != 0)         /* 80017AF4..80017B20 (8005FC18 +0x1E/+0x50) */
        roll += g_CameraRollShake;
    RotMatrixZ(roll, &g_CameraRot);                                 /* 80017B28 */
    /* 80017B3C: rotate -position into view space. The OUTPUT goes to 0x1F800000, not back to t: a2 = lui 0x1F80
     * in the delay slot at 80017B40 (an early reading had t; the differential test caught it). */
    ApplyMatrixLV(&g_CameraRot, t, (VECTOR *)0x1F800000);
    TransMatrix(&g_CameraRot, (VECTOR *)0x1F800000);                /* 80017B48, a1 = lui 0x1F80 at 80017B4C */

    /* 80017B50..80017CCC: optionally compose an extra rig matrix behind the view (Camera_ConcatTargetInverse
     * 80017DE8 multiplies the inverse of its argument into g_CameraRot).
     *   Stage kind 11 (Robo-Z) with the dancer conditions at 80017B6C..80017C30: a dancer's matrix
     *   (*(80060E30 + side*4) + 0x14C4), side from 801EA08C ^ 1.
     *   Otherwise the stage rig stage+0x34, EXCEPT on stage kind 5 (Shorty) where it is skipped unless
     *   8005E4CC != 0, or 8005E3E8 != 0 with 8005E3EA == 0.                                                    */
    if (/* kind 11 dancer case, see listing */ 0) {
        /* Camera_ConcatTargetInverse(dancer matrix); */
    } else {
        s8 a = *(s8 *)0x8005E3E8;
        int compose = a ? *(s16 *)0x8005E3EA == 0
                        : (*(u32 *)0x8005E4CC != 0 || g_StageObject[0] != 5);
        if (compose)
            Camera_ConcatTargetInverse((MATRIX *)(g_StageObject + 0x34));    /* 80017CC0 */
    }

    Copy32Bytes(&g_CameraView, &g_CameraRot);                       /* 80017CD4 */
    /* 80017CDC..80017DD8: the 4:3 aspect. IR0 = aspect[k], IR1..3 = row k, GPF (sf=1): row = row * aspect / 4096.
     * aspect = { 0x199A, 0x1000, 0x1000 }: only the X row is scaled, by 1.6 (an immediate at 80017CDC in retail;
     * CE replaces it with g_ViewAspectX for WIDESCREEN). Then t.x = t.x * 0x199A / 4096, rounded toward zero. */
    aspect[0] = 0x199A; aspect[1] = 0x1000; aspect[2] = 0x1000;
    for (int k = 0; k < 3; k++)
        for (int j = 0; j < 3; j++)
            g_CameraView.m[k][j] = (s16)((aspect[k] * g_CameraView.m[k][j]) >> 12);   /* GPF, IR saturates at s16 */
    {
        s32 x = g_CameraView.t[0] * aspect[0];
        g_CameraView.t[0] = (x < 0 ? x + 0xFFF : x) >> 12;          /* 80017DB8..80017DD8 */
    }
}
/* Projection used with g_CameraView (RTPS/RTPT): sx = OFX + IR1*H/SZ, sy = OFY + IR2*H/SZ, with IR1 = 1.6*x_view.
 * H, OFX, OFY are GTE control registers set once by the frame setup (values recorded live in TRACE.md).            */

/* ============================================================================================================ */
/* 8002F1EC Exe_FrameUpdateB [I][D][L]: per 3D frame, stage objects: callbacks, visibility, matrices, draw.     */
/* Called from the Game Flow overlay's frame routines (no jal in the executable).                               */
/* ============================================================================================================ */
void Exe_FrameUpdateB(void)
{
    u8 vis[0x60];                       /* sp+0x10 .. sp+0x6F: one byte per root object, NOT cleared beyond count */
    s16 sxy[2];                         /* sp+0x70 */
    SVECTOR origin;                     /* sp+0x78 (vx, vy at +0x7A, vz at +0x7C) */
    s32 ir0;                            /* sp+0x80 */
    s32 flag;                           /* sp+0x84 */
    u32 K, otz, r;
    int i, node_base;
    Node *obj;

    StageEvent_Update(g_StageObject);                               /* 8002F20C  8002FC80 + 8002F6B0: the stage-
                                                                       cue scheduler (per-kind tables 80052EB0/
                                                                       80052E80/80052EE0 against the beat position
                                                                       8005FBB4). A DEPENDENCY of this component,
                                                                       interface verified: it writes only cue state
                                                                       (8008A2A8.., 8005FB46/64, 8005FBC5, 8005FC00/03
                                                                       /14/82/93, 8005FCA0), never through the stage
                                                                       record (no store via *8008A2C8; 192 runs from
                                                                       retail RAM states). It moves no object.     */
    SetBackColor(g_StageObject[0x9C], g_StageObject[0x9D], g_StageObject[0x9E]);   /* 8002F228 */
    SetColorMatrix((MATRIX *)(g_StageObject + 0x7C));                              /* 8002F234 */
    g_StagePreDraw[g_StageObject[0]]();                             /* 8002F25C  stage overlay, see shorty below */
    SetRotMatrix(&g_CameraView);                                    /* 8002F268 */
    SetTransMatrix(&g_CameraView);                                  /* 8002F270 */

    K = g_StageCullScale[g_StageObject[0]];                         /* 8002F278..8002F298 */
    for (i = 0; i < g_StageObject[1]; i++) {                        /* count re-read every pass (8002F380) */
        MATRIX *m = (MATRIX *)(*(u8 **)(g_StageObject + 0x28) + i * 0x20);
        vis[i] = 0;                                                 /* 8002F2AC */
        origin.vx = (s16)m->t[0];                                   /* lhu of the low halves: the world origin */
        origin.vy = (s16)m->t[1];                                   /* truncated to 16 bits                     */
        origin.vz = (s16)m->t[2];
        otz = RotTransPers(&origin, (s32 *)sxy, &ir0, &flag);       /* 8002F2F4: SZ3 >> 2                      */

        /* REJECTION POINT 1, 8002F300..8002F308: depth window. otz - 0x60 < 0x1000 unsigned, i.e.
         * SZ3 in 0x180..0x417F (view z 384..16,767). Behind the camera SZ3 saturates to 0: rejected here,
         * so the divide below never sees otz == 0 (the break at 8002F330 is the compiler's divide-by-zero trap). */
        if (otz - 0x60 >= 0x1000)
            continue;
        /* REJECTION POINT 2, 8002F310..8002F318: FLAG bit 31. That bit is the OR of FLAG bits 30..23 and 18..13:
         * MAC1..3 overflow, IR1/IR2 saturation (|1.6 x_view| or |y_view| > 32767), SZ3 saturation, divide
         * overflow, MAC0 overflow, SX2/SY2 saturation (screen x or y outside -1024..1023). Not IR0 (bit 12) and
         * not IR3 (bit 22). Inside the depth window SZ3 >= 384 > H/2, so in practice this rejects an origin whose
         * projected x or y left -1024..1023, or whose view x/y exceeded the 16-bit IR range.                      */
        if (flag < 0)
            continue;
        /* REJECTION POINT 3, 8002F320..8002F36C: the screen box, widened by r = K / otz pixels. */
        r = K / otz;                                                /* divu: unsigned */
        if (-(s32)r < sxy[0] && sxy[0] < (s32)r + 0x200 &&
            -(s32)r < sxy[1] && sxy[1] < (s32)r + 0xF0)
            vis[i] = 1;                                             /* 8002F374 */
    }

    /* 8002F394..8002F414: hand-written per-stage overrides, applied after the test. */
    switch (g_StageObject[0]) {
    case 5:  if (*(s8 *)0x801E67D8) *(u32 *)&vis[4] = 0x01010101;  break;   /* Shorty: objects 4..7 (overlay flag) */
    case 6:  if (*(u8 *)0x801E53C7) vis[1] = vis[2] = 1;             break;   /* Pander's stage (overlay flag)       */
    case 12: vis[0] = 1;                                             break;   /* credits stage                       */
    }

    /* 8002F418..8002F4DC: walk the LINKED root list (not the count); i indexes vis[] in list order. */
    for (i = 0, node_base = 0, obj = *(Node **)(g_StageObject + 0x20); obj; obj = obj->next_root, i++) {
        (*(u8 **)(g_StageObject + 0x0C))[i] = vis[i];               /* 8002F44C: the frame's result, readable live */
        if (vis[i]) {
            g_LightSource = (MATRIX *)(g_StageObject + 0x5C);       /* 8002F470 */
            Object_BuildMatrices(obj, (MATRIX *)(*(u8 **)(g_StageObject + 0x28) + i * 0x20),
                                 (s32 *)(*(u8 **)(g_StageObject + 0x30) + i * 0x10));        /* 8002F480 */
            node_base += Stage_DrawNodeList(obj, *(s16 **)(g_StageObject + 0x10) + node_base,
                                            *(u8 **)(g_StageObject + 0x14) + node_base);     /* 8002F4A0 */
        } else {
            node_base += (*(u8 **)(g_StageObject + 0x08))[i];       /* 8002F4C4: skip its nodes' list slots */
        }
    }
    g_StagePostDraw[g_StageObject[0]]();                            /* 8002F500 */
}
/* What happens on each side of the rejection points, for one object:
 *   before:  the stage timeline update and the stage pre-draw callback (both may move objects or set flags);
 *            ONE RTPS of the origin with g_CameraView. Nothing else of the object is transformed or lit.
 *   rejected: no node matrices are built (world/light/screen keep LAST drawn frame's values), no vertex is
 *            transformed, no normal is lit, no seam vertex is copied out or in, no packet is linked. The object's
 *            node slots are skipped in the per-node lists, so later objects still read their own slots.
 *   accepted: Object_BuildMatrices, then for every node with a nonzero flag and type 1: Mesh_Draw.
 * Retail reads NO mesh bounds anywhere on this path: the box at Mesh +0xF0..+0x11F is never loaded (whole-exe
 * search of loads from offsets 0xF0..0x11E relative to a mesh pointer: none on the draw path; see TRACE.md).   */

/* ============================================================================================================ */
/* 80013430 Object_BuildMatrices [I][D]: recursive; parent matrix and accumulated scale come from the caller.     */
/* ============================================================================================================ */
void Object_BuildMatrices(Node *n, MATRIX *parent, s32 *scale)
{
    s32 child_scale[3];                 /* sp+0x10 */
    MATRIX composed;                    /* sp+0x20 */

    if (n == 0)
        return;
    child_scale[0] = (scale[0] * *(s32 *)(n->local + 0x08)) >> 12;  /* 8001345C..800134BC */
    child_scale[1] = (scale[1] * *(s32 *)(n->local + 0x0C)) >> 12;
    child_scale[2] = (scale[2] * *(s32 *)(n->local + 0x10)) >> 12;
    Copy32Bytes(&n->world, n->local_matrix);                        /* 800134B8 */
    n->world.t[0] = (n->local_matrix->t[0] * scale[0]) >> 12;       /* 800134C0..80013528: parent scale applies */
    n->world.t[1] = (n->local_matrix->t[1] * scale[1]) >> 12;       /* to the translation only                   */
    n->world.t[2] = (n->local_matrix->t[2] * scale[2]) >> 12;
    CompMatrix(parent, &n->world, &composed);                     /* 80013524 */
    Copy32Bytes(&n->world, &composed);                              /* 80013530 */
    MulMatrix0(g_LightSource, &n->world, &n->light);                /* 80013544: light directions in model space */
    Matrix_ScaleByVector(&n->world, child_scale);                   /* 80013550 */
    CompMatrix(&g_CameraView, &n->world, &n->screen);             /* 80013564: world -> screen for this node */
    Object_BuildMatrices(n->sibling, parent, scale);                /* 80013574 */
    Object_BuildMatrices(n->child, &composed, child_scale);         /* 80013584: children see the UNSCALED world */
}

/* ============================================================================================================ */
/* 80029F04 Stage_DrawNodeList / 80029DBC Stage_DrawNode [I][D][L]                                             */
/* ============================================================================================================ */
typedef struct { Node *node; s16 *ot_bias; u8 *draw_flag; } StageList;   /* the caller's three argument homes */
#define WORK_INDEX(w)   (*(s32 *)((w) + 0x15040))
#define WORK_PACKETS(w) (*(u32 **)((w) + 0x15044))
#define WORK_LIST(w)    (*(StageList **)((w) + 0x15048))
#define WORK_SAVED_OT(w) (*(u32 **)((w) + 0x1504C))

/* The work area is a 0x15068-byte stack frame (80029F04..80029F0C: subu sp, sp, 0x15068), i.e. ~84 KB below
 * the caller's sp: +0x00000 shared screen xy (u32 x 0x1E00), +0x07800 shared z (u16 x 0x1E00), +0x0B400 lit
 * colours (u32, model-wide normal index), +0x15040.. bookkeeping. It is not cleared: seam/lit entries persist
 * between objects and frames. Where this frame sits relative to the overlays: notes/vanilla_lifecycle_20261125. */
s32 Stage_DrawNodeList(Node *node, s16 *ot_bias, u8 *draw_flag)
{
    u8 work[0x15050];                   /* sp+0x10 */
    StageList *list = (StageList *)&node;                           /* 80029F30..80029F54: a1/a2 homed at +0x1506C/70 */
    WORK_LIST(work) = list;
    WORK_INDEX(work) = -1;                                          /* 80029F60 */
    Stage_DrawNode(node, work);                                     /* 80029F5C (work passed in v0)              */
    return WORK_INDEX(work) + 1;                                    /* nodes walked, drawn or not                */
}

void Stage_DrawNode(Node *node, u8 *work /* v0 */)
{
    StageList *list;
    if (node == 0)
        return;
    WORK_INDEX(work)++;                                             /* 80029DF8 */
    WORK_PACKETS(work) = node->packets[g_DisplayBuffer];            /* 80029E00..80029E18 */
    list = WORK_LIST(work);
    /* REJECTION POINT 4, 80029E1C..80029E3C: the per-node flag (stage overlays clear it to hide nodes), then
     * the node type (only type 1; types 0/2/3/4 never draw on this path). The flag cursor advances either way. */
    if (*list->draw_flag++ != 0 && node->type == 1) {
        SetLightMatrix(&node->light);                               /* 80029E48 */
        SetRotMatrix(&node->screen);                                /* 80029E54 */
        SetTransMatrix(&node->screen);                              /* 80029E5C */
        WORK_SAVED_OT(work) = g_OrderingTable;                      /* 80029E78 */
        g_OrderingTable += list->ot_bias[WORK_INDEX(work)];         /* 80029E80..80029EB0: entries (x4 bytes)   */
        WORK_PACKETS(work) = Mesh_Draw(node->mesh, WORK_PACKETS(work), &node->world,
                                       (u32 *)work, (u16 *)(work + 0x7800), (u32 *)(work + 0xB400));
        g_OrderingTable = WORK_SAVED_OT(work);                      /* 80029EC8 */
    }
    Stage_DrawNode(node->sibling, work);                            /* 80029ED0 */
    Stage_DrawNode(node->child, work);                              /* 80029EDC */
}

/* ============================================================================================================ */
/* 80029588 Mesh_Draw [I][D][L]: one type-1 mesh. Frame 0x848. The third argument (node->world) is never read. */
/* ============================================================================================================ */
typedef struct Mesh {
    u32 type; SVECTOR *verts; u8 *normal_groups; u32 *copy_out; u32 *copy_in;
    void *prims[32];                    /* +0x14 */
    s32 nverts;                         /* +0x94 */
    s32 normal_base;                    /* +0x98 */
    s32 groups_a, groups_b;             /* +0x9C, +0xA0 */
    s32 ncopy_out, ncopy_in;            /* +0xA4, +0xA8 */
    s16 count[32];                      /* +0xAC */
    void *texture;                      /* +0xEC */
    SVECTOR box[6];                     /* +0xF0 min, max, four oriented corners: NEVER READ by retail */
} Mesh;

typedef u32 *(*PrimRenderer)(s32 count, u32 *packets, void *prims, u32 *xy, u32 *z, u32 *lit, u32 *ot_base);
extern PrimRenderer Render_F3, Render_F4, Render_FT3, Render_FT4, Render_GT3, Render_GT4;   /* see table below */

u32 *Mesh_Draw(Mesh *mesh, u32 *packets, MATRIX *unused, u32 *shared_xy, u16 *shared_z, u32 *lit)
{
    u32 *xy = (u32 *)0x1F800000;                                    /* screen xy per vertex, scratchpad */
    u32 z_stack[0x1FC];                                             /* sp+0x20 */
    u32 *z = mesh->nverts + mesh->ncopy_in < 0x81 ? (u32 *)0x1F800200 : z_stack;   /* 800295BC..800295F8 */
    s32 i;

    /* 1. transform: every vertex, no test (80035F60) */
    Mesh_TransformVertices(mesh->verts, xy, z, mesh->nverts);       /* 80029600 */
    /* 2. lighting: every normal group (NCDT/NCDS depth-cue by the IR0 of the last vertex) (8003602C) */
    Mesh_LightNormals(mesh->normal_groups, lit + mesh->normal_base, mesh->groups_a, mesh->groups_b);   /* 8002961C */
    /* 3. seams out, then in (80029624..8002973C) */
    for (i = 0; i < mesh->ncopy_out; i++) {
        u32 e = mesh->copy_out[i];
        shared_xy[e >> 16] = xy[e & 0xFF];
        shared_z[e >> 16] = (u16)z[e & 0xFF];                       /* lhu of the low half */
    }
    for (i = 0; i < mesh->ncopy_in; i++) {
        u32 e = mesh->copy_in[i];
        xy[e >> 16] = shared_xy[e & 0xFFFF];
        z[e >> 16] = (s16)shared_z[e & 0xFFFF];                     /* lh: sign-extended */
    }
    /* 4. the 32 renderers, unconditionally, in this order (80029740..80029C38); each returns at once for a zero
     * count. Arguments: (count[k], packets, prims[k], xy, z, lit, g_OrderingTable - 0x60 entries).           */
    {
        static const u8 order[32] = { 0, 6, 2, 4, 8, 1, 7, 3, 5, 9, 10, 11, 12, 13, 14, 15,
                                      16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 };
        extern PrimRenderer g_RetailRenderer[32];  /* by type: 0 80036230, 1 80036778, 2 80036424, 3 800369B0,
            4 80036508, 5 80036AAC, 6 80036310, 7 80036874, 8 80036618, 9 80036BE8, 10 80036D90, 11 80036E44,
            12 80036F20, 13 8003703C, 14 80037188, 15 8003728C, 16 800373B0, 17 80037464, 18 80037534,
            19 80037614, 20 80037710, 21 80037824, 22 80037960, 23 80037A14, 24 80037AE4, 25 80037B98,
            26 80037C68, 27 80037D1C, 28 80037DF8, 29 80037EB8, 30 80037F98, 31 8003804C (direct jals in retail) */
        for (i = 0; i < 32; i++) {
            int k = order[i];
            packets = g_RetailRenderer[k](mesh->count[k], packets, mesh->prims[k], xy, z, lit,
                                          g_OrderingTable - 0x60);
        }
    }
    return packets;
}

/* 80035F60 Mesh_TransformVertices [I] (hand-written): RTPT for each group of three vertices, RTPS for the
 * remainder; SXY0..2 -> xy[], SZ1..3 -> z[] (u32 per vertex, SZ in the low half). FLAG is never read: a vertex
 * behind the camera gets SZ 0 and a screen xy that the GTE computed with its divide saturated (H/SZ clamps at
 * 0x1FFFF) and then clamped to -1024..1023. There is no near plane and no clipping anywhere on this path.
 * 80036004..8003600C: a three-pass busy wait before reading the RTPS result.                                   */
void Mesh_TransformVertices(SVECTOR *v, u32 *xy, u32 *z, s32 n);

/* 8003602C Mesh_LightNormals [I][D] (hand-written). lit[] receives one colour per normal, groups in order.
 * Group (8 bytes + 8 per normal): u32 colour, u32 n, then n x { s16 x, y, z, pad }.
 *   groups_a (diffuse): RGBC = colour (its top byte is the GPU code); each normal through NCDS (NCDT for three at a
 *     time, the same arithmetic): IR = LLM * n (lm: no negatives), BK + LCM * IR, times the colour, then the
 *     depth-cue blend toward the far colour by IR0 (whatever the last RTPS/RTPT left: this mesh's last vertex).
 *   groups_b (specular): RGBC = colour & 0xFFFFFF, p = colour >> 24; per normal MVMVA (LLM * n, no translation),
 *     SQR p times, CDP. The loads are software-pipelined (the next normal is fetched before the current colour
 *     is stored; reads run up to two normals past a group, writes never do).
 * Data constraints (hand-written do-while loops): n >= 1 in every group and p >= 1 in every specular group; n = 0
 * or p = 0 would loop ~2^32 times. */
void Mesh_LightNormals(u8 *groups, u32 *lit, s32 groups_a, s32 groups_b)
{
    for (int k = 0; k < groups_a + groups_b; k++) {
        u32 colour = ((u32 *)groups)[0], n = ((u32 *)groups)[1];
        SVECTOR *nv = (SVECTOR *)(groups + 8);
        gte_ldrgb(k < groups_a ? colour : colour & 0xFFFFFF);
        for (u32 i = 0; i < n; i++) {
            gte_ldv0(&nv[i]);
            if (k < groups_a) {
                gte_ncds();                                     /* 80036064 NCDT x3 / 8003610C NCDS */
            } else {
                gte_mvmva_llm_v0();                             /* 80036180 */
                for (u32 j = 0; j < colour >> 24; j++)
                    gte_sqr();                                  /* 80036194 */
                gte_cdp();                                      /* 800361A8 */
            }
            *lit++ = gte_rgb2();
        }
        groups += 8 + 8 * n;
    }
}

/* ============================================================================================================ */
/* The 32 primitive renderers 80036230..8003804C [I][D] (tools/renderer_spec.py infers each layout from marker  */
/* runs; tools/test_stage_render_retail.py Renderers: the table-driven model equals every retail renderer on   */
/* random primitives, 25 sets each: packet bytes, culled packets untouched, OT links, returned cursor).        */
/* ============================================================================================================ */
/* Every renderer: for each record, w0 = indices a,b,c,d (bytes 0..3; triangles use b,c,d), NCLIP(xy[b], xy[c],
 * xy[d]) on the SATURATED screen xy, skip when MAC0 <= 0 (packet untouched, cursors still advance); else store
 * the xy and colour words below into the prebuilt packet, then link: the packet's tag word L takes the slot's old
 * link (low 24 bits; its length byte is kept) and the slot takes the packet START (word 0), whose prebuilt tag
 * already chains to any later sub-packet (draw mode, decal layer). slot = ot_base + ((z[i] + z[j]) >> 3) entries,
 * ot_base = g_OrderingTable - 0x60, z = SZ (no range check). Colour "h" = lit[record halfword h after w0] (full
 * word); "~h" = its low 24 bits under the packet word's own top byte (swl). No near plane, no screen test.
 *
 * type addr     rec  pkt  xy (packet word:vertex)              colours (packet word:halfword)         z    L
 *  0  80036230    8   20  2:b 3:c 4:d                        1:~0                                     b+c  0
 *  1  80036778    8   24  2:d 3:a 4:c 5:b                    1:~0                                     b+d  0
 *  2  80036424   16   32  2:b 4:c 6:d                        1:~0                                     b+c  0
 *  3  800369B0   16   40  2:d 4:a 6:c 8:b                    1:~0                                     b+d  0
 *  4  80036508   20   40  2:b 5:c 8:d                        1:~0 4:1 7:2                             b+c  0
 *  5  80036AAC   24   52  2:d 5:a 8:c 11:b                   1:~0 4:3 7:1 10:2                        b+d  0
 *  6  80036310   12   28  2:b 4:c 6:d                        1:~0 3:1 5:2                             b+c  0
 *  7  80036874   12   36  2:d 4:a 6:c 8:b                    1:~0 3:3 5:1 7:2                         b+d  0
 *  8  80036618   24   64  2:b 4:c 6:d 8:b 11:c 14:d          1:~0 3:1 5:2 7:~3 10:4 13:5              b+c  0
 *  9  80036BE8   32   88  2:d 4:a 6:c 8:b 11:d 14:a 17:c 20:b 1:~0 3:3 5:1 7:2 10:~4 13:7 16:5 19:6    b+d  9
 * 10  80036D90   16   32  2:b 4:c 6:d                        -                                        b+c  0
 * 11  80036E44   20   40  2:d 4:a 6:c 8:b                    -                                        b+d  0
 * 12  80036F20   20   60  2:b 4:c 6:d 9:b 11:c 13:d          1:~0 3:1 5:2                             b+c  7
 * 13  8003703C   24   76  2:d 4:a 6:c 8:b 11:d 13:a 15:c 17:b 1:~0 3:3 5:1 7:2                         b+d  9
 * 14  80037188   16   52  2:b 3:c 4:d 7:b 9:c 11:d           1:~0 6:~1                                b+c  5
 * 15  8003728C   20   64  2:d 3:a 4:c 5:b 8:d 10:a 12:c 14:b 1:~0 7:~1                                b+d  6
 * 16  800373B0    8   20  2:b 3:c 4:d                        -                                        b+c  0
 * 17  80037464    8   24  2:d 3:a 4:c 5:b                    -                                        b+d  0
 * 18  80037534    8   28  4:b 5:c 6:d                        3:~0                                     b+c  2
 * 19  80037614    8   32  4:d 5:a 6:c 7:b                    3:~0                                     b+d  2
 * 20  80037710   12   36  4:b 6:c 8:d                        3:~0 5:1 7:2                             b+c  2
 * 21  80037824   16   44  4:d 6:a 8:c 10:b                   3:~0 5:3 7:1 9:2                         b+d  2
 * 22  80037960    8   28  4:b 5:c 6:d                        -                                        b+c  2
 * 23  80037A14    8   32  4:d 5:a 6:c 7:b                    -                                        b+d  2
 * 24  80037AE4   16   28  2:b 4:c 6:d                        -                                        b+c  0
 * 25  80037B98   20   36  2:d 4:a 6:c 8:b                    -                                        b+d  0
 * 26  80037C68   24   40  2:b 5:c 8:d                        -                                        b+c  0
 * 27  80037D1C   32   52  2:d 5:a 8:c 11:b                   -                                        b+d  0
 * 28  80037DF8   24   68  2:b 4:c 6:d 9:b 12:c 15:d          -                                        b+c  7
 * 29  80037EB8   32   88  2:d 4:a 6:c 8:b 11:d 14:a 17:c 20:b -                                        b+d  9
 * 30  80037F98   16   36  4:b 6:c 8:d                        -                                        b+c  2
 * 31  8003804C   20   44  4:d 6:a 8:c 10:b                   -                                        b+d  2
 */

/* ============================================================================================================ */
/* 80036AAC Render_GT4 (type 5: lit Gouraud-textured quads) [I][D]. Shorty's tunnel walls (objects 4..7, one   */
/* mesh each, boxes about +-10,000 units) use types 26/27 instead (unlit GT3/GT4 with baked RGB): see below.    */
/* Record 0x18 bytes: word0 = vertex indices a (bits 0..7), b (8..15), c (16..23), d (24..31); then lit-colour  */
/* indices (two s16 per word). Packet 0x34 bytes (GT4: tag + 12 words), UVs/CLUT/tpage prebuilt.               */
/* ============================================================================================================ */
u32 *Render_GT4_impl(s32 count, u32 *pkt, u8 *prim, u32 *xy, u32 *z, u32 *lit, u32 *ot_base)
{
    s32 i;
    for (i = 0; i < count; i++, prim += 0x18, pkt += 13) {          /* pkt advances for culled quads too */
        u32 w = *(u32 *)prim;
        u32 a = w & 0xFF, b = (w >> 8) & 0xFF, c = (w >> 16) & 0xFF, d = w >> 24;
        s32 mac0 = gte_nclip(xy[b], xy[c], xy[d]);                  /* 80036B18, on the SATURATED screen xy */
        if (mac0 <= 0)                                              /* REJECTION POINT 5, 80036B2C: back face */
            continue;
        /* 80036B3C..80036BB8: vertices d, b, c, a into packet words 2, 11, 8, 5. Colours: record words 1 and 2
         * hold four s16 lit indices; word 1 of the packet gets the low three bytes of lit[lo(rec1)] (swl keeps the
         * command byte), words 7, 10, 4 get whole words lit[hi(rec1)], lit[lo(rec2)], lit[hi(rec2)]. */
        {
            u32 rec1 = *(u32 *)(prim + 4), rec2 = *(u32 *)(prim + 8);
            pkt[1] = (pkt[1] & 0xFF000000) | (lit[rec1 & 0xFFFF] & 0x00FFFFFF);
            pkt[7] = lit[rec1 >> 16];
            pkt[10] = lit[rec2 & 0xFFFF];
            pkt[4] = lit[rec2 >> 16];
        }
        pkt[2] = xy[d]; pkt[11] = xy[b]; pkt[8] = xy[c]; pkt[5] = xy[a];
        {
            u32 *slot = ot_base + ((z[b] + z[d]) >> 3);             /* 80036B90..80036BB4: mean of two SZ / 4,
                                                                       no range check, no near test          */
            pkt[0] = (pkt[0] & 0xFF000000) | (*slot & 0x00FFFFFF);  /* swl: link after the slot's chain */
            *slot = (u32)pkt & 0x00FFFFFF;                          /* 80036BCC */
        }
    }
    return pkt;
}
/* 80037D1C Render_GT4rgb (type 27: GT4 with baked RGB, the tunnel walls) [I][D][L]. The type-5 loop without the
 * colour writes: record 0x20 bytes (word0 = indices a,b,c,d as above), packet 0x34 bytes whose colours were baked
 * in by the builder. NCLIP on xy[b], xy[c], xy[d]; a one-pass busy wait (80037D88..80037D90) before mfc2 MAC0;
 * back face (MAC0 <= 0) skipped with the packet cursor still advancing; xy[b] -> word 11, xy[c] -> 8, xy[d] -> 2,
 * xy[a] -> 5; slot = ot_base + ((z[b] + z[d]) >> 3), linked exactly as type 5. 80037C68 (type 26, GT3 baked RGB)
 * is the triangle form. No near plane, no screen test, no OT range check in either.
 *
 * After submission the only remaining limits are the GPU's: a polygon spanning 1024+ pixels across or 512+
 * down (per triangle) is not drawn. With the GTE clamp at -1024..1023, a vertex behind or beside the camera
 * lands on the clamp and its polygon can be stretched past that limit (the H4 case of the widescreen notes). */

/* ============================================================================================================ */
/* Shorty's stage overlay (BUST2.BIN entry 242/0, DBI_ code 0x91AB bytes + BSS 0x2476 bytes at 801DB1B8),       */
/* payload sha256 of the whole item 4f911a0483f5cd841c5e88e2fa6d3bc648deed2deb9d812c2f7465099f4e4854 [I]        */
/* ============================================================================================================ */
/* Callbacks (per-stage tables in the executable, index 5):
 *   update   80052F10[5] = 801E2DAC -> 801DB388      pre-draw 80052F44[5] = 801E2DCC -> 801DB430, then 80022D48
 *   post-draw 80052F78[5] = 801E2DF4 (returns)       init     80055F98[5] = 801E2E14
 * 801DB430 is the step dispatcher: step byte 801E4AA4 (+1 when 801E6643 == 1) stored at 801E4365; steps 5..15
 * jump through the table at 801DB1BC. Step 11 (801DB5B0) sets 801E67D8 = 1, step 15 (801DB610) clears it.
 * While 801E67D8 != 0 the pre-draw also sets 8005E6B4 = 1 and g_CameraDistQuarter (8005E4C4) = 1.
 * Per-node flag/OT-bias writers in this overlay (static/ovl_nodewrites.py):
 *   801DDF5C: nodes 1..5 flags 0/1 and OT bias of nodes 1..5 (= bias[0] or 0x180), nodes 2, 4, 24, 28, 30
 *   801DE71C: nodes 1..5 cleared            801E0718: nodes 1..5 and 31 cleared
 *   801E17D8 / 801E1998 (ShortySky): nodes 16, 18, 20, 22, 31        801E2E64 (init): nodes 4, 5, 37
 * The tunnel phase itself (which nodes form the tunnel, and which decision drops what) is in TRACE.md. */
