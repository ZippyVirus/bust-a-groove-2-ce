/* Stage object visibility: Exe_FrameUpdateB 8002F1EC (retail), reconstructed 2026-11-13.
 *
 * Readable C checked against the current listing (notes/context_packs/8002F1EC.md, bytes read
 * from the 2026-11-13 test build). Documentation only: not compiled, not linked.
 * "Confirmed" lines are read straight off the instructions; the field names are ours.
 *
 * g_StageObject (8008A2C8, +14A0 after the final link) points at the active stage record:
 *   +0x00 u8  stage kind (index into the per-stage tables below)
 *   +0x01 u8  object count n
 *   +0x08 u8* node counts per object (used when an object is skipped)
 *   +0x0C u8* per-object visibility result  (readable at runtime: the result of this routine)
 *   +0x10 s16* / +0x14 u8* node lists handed to Stage_DrawNodeList
 *   +0x20     first root object, next root at +0x9C
 *   +0x28 MATRIX[n], 0x20 bytes each  (translation at +0x14/+0x18/+0x1C, low halves)
 *   +0x30 per-object 0x10-byte records
 */
typedef struct { s16 vx, vy, vz; } SVECTOR;

extern u8 *g_StageObject;                    /* 8008A2C8 */
extern u32 g_StageCullScale[];               /* 80052E1C: 0xC0000, stage 5 = 0x240000 */
extern void (*g_StagePreDraw[])(void);       /* 80052F44 */
extern void (*g_StagePostDraw[])(void);      /* 80052F78 */
extern s8  g_ShortyTunnelPhase;              /* 801E67D8, Shorty's stage overlay (steps 11..14) */
extern u8  g_Stage6Flag;                     /* 801E53C7 */

void Exe_FrameUpdateB(void)
{
    u8 vis[0x80];                            /* sp+0x10 */
    SVECTOR p; s16 sxy[2]; s32 dummy, flag;  /* sp+0x78, sp+0x70, sp+0x80, sp+0x84 */
    u8 kind, n;
    u32 K, otz, r;
    int i, nodes;
    void *obj;

    FUN_8002FC80(g_StageObject);
    FUN_8004603C(g_StageObject[0x9C], g_StageObject[0x9D], g_StageObject[0x9E]);   /* far colour */
    FUN_80045FAC(g_StageObject + 0x7C);                                           /* light/ambient */
    g_StagePreDraw[g_StageObject[0]]();      /* the stage's own per-frame step (Shorty: 801DB430) */
    SetRotMatrix(&g_CameraView);             /* 8005E4D0 */
    FUN_80045FDC(&g_CameraView);
    kind = g_StageObject[0];
    K = g_StageCullScale[kind];
    n = g_StageObject[1];

    for (i = 0; i < n; i++) {
        vis[i] = 0;
        p.vx = translation(g_StageObject, i).x;         /* the object's ORIGIN, nothing else */
        p.vy = translation(g_StageObject, i).y;
        p.vz = translation(g_StageObject, i).z;
        otz = RotTransPers(&p, sxy, &dummy, &flag);     /* with the camera loaded */
        if ((u32)(otz - 0x60) >= 0x1000) continue;      /* 8002F300: view z outside 96..4191 (OT units) */
        if (flag < 0) continue;                         /* 8002F318: ANY GTE error bit, see below */
        r = K / otz;                                    /* 8002F320: radius allowance; break if otz == 0 */
        if (sxy[0] > -(s32)r && sxy[0] < (s32)r + 0x200 &&
            sxy[1] > -(s32)r && sxy[1] < (s32)r + 0xF0)
            vis[i] = 1;
    }
    if (kind == 5) { if (g_ShortyTunnelPhase)  *(u32 *)&vis[4] = 0x01010101; }   /* 8002F3D8: objects 4..7 */
    if (kind == 6) { if (g_Stage6Flag)         vis[1] = vis[2] = 1; }            /* 8002F3F4 */
    if (kind == 12) vis[0] = 1;                                                  /* 8002F414 */

    for (i = 0, nodes = 0, obj = *(void **)(g_StageObject + 0x20); obj; obj = *(void **)((u8 *)obj + 0x9C), i++) {
        g_StageObject[0xC][i] = vis[i];                 /* 8002F44C */
        if (vis[i]) {
            g_DrawParamPtr = g_StageObject + 0x5C;      /* 80060CB8 */
            FUN_80013430(obj, matrix(g_StageObject, i), record(g_StageObject, i));
            nodes += Stage_DrawNodeList(obj, (s16 *)g_StageObject[0x10] + nodes, g_StageObject[0x14] + nodes);
        } else {
            nodes += g_StageObject[8][i];
        }
    }
    g_StagePostDraw[g_StageObject[0]]();
}

/* The GTE FLAG test at 8002F318 (CE WIDESCREEN, 2026-11-13).
 *
 * RotTransPers returns the FLAG register in flag. Bit 31 is the OR of the error bits, so `flag < 0` rejects an
 * object for: x/y saturation (bits 14/13: the projected origin is beyond +-1024 and was clamped), IR0 saturation
 * (bit 12), and divide overflow (bit 17: view z under H/2). Only the last makes sxy unusable.
 *
 * Stage 5 tunnel, measured 2026-11-13 (WIDESCREEN on): object 14 had otz 234, sx = -1024 (FLAG 0x80005000), was
 * dropped by this test, and its mesh fills the left edge band (buffer x 0..63) of that shot (8,643 px).
 *
 * CE change, with WIDESCREEN on, on BAG2 Shorty's stage (kind 5), BAG2 Heat's stage (kind 0, g_AddedStageTrack 0;
 * since 2026-11-18) and Strike (1G)'s prison only (CE_WsCullFlag,
 * resident at 8004BD18 with its tail CE_WsCullSaturated at 8004F518, called at 8002F314; the bltz moved to 8002F31C
 * with the divu as its delay slot):
 *   if (WIDESCREEN && kind == 0 && g_AddedStageTrack == 17) {                      // 2026-11-18, see below
 *       K = 0x240000;                                                              // the caller's r = K / otz
 *       if (flag & DIVIDE_OVERFLOW(1<<17)) reject; else accept;                    // range tests decide
 *   }
 *   if (!(flag < 0)) accept;                                                       // as retail
 *   if (!WIDESCREEN || !(kind == 5 || (kind == 0 && g_AddedStageTrack == 0))) reject;    // as retail
 *   // Shorty's and Heat's stages:
 *   if (flag & DIVIDE_OVERFLOW(1<<17) || flag & SY2_SAT(1<<13)) reject;          // as retail
 *   else if (!(flag & SX2_SAT(1<<14))) accept;                                  // caller's range tests decide
 *   else accept iff -X <= IR1 * H <= X, X = (SZ3 << 8) + K;                      // true |sx - 256| <= 256 + K/SZ3
 * Strike (1G)'s prison (stage id 18) is an added BAG1 stage on host kind 0; the added-stage loader leaves its song,
 * 17, in g_AddedStageTrack (80052684; the other added stages 24..27, every other stage 0).
 * Until 2026-11-16 it applied on every stage; the user found it visible only on these two, while on Comet's stage
 * (kind 2) the extra objects only cost frame time, so every other stage is retail again.
 * SZ3 = 4 * otz, so K/SZ3 = K/(4 otz) = a quarter of the caller's allowance r. IR1, SZ3, H are read from the GTE
 * (still holding the object's projection). Elsewhere the returned value has retail's sign. Measured on stage 5:
 * 2 of 104 admitted saturated objects changed the picture, both inside this bound with 1.8x / 2.5x margin.
 *
 * The prison's allowance (CE, 2026-11-18). K is the caller's s1, loaded once per frame from g_StageCullScale
 * (80052E1C) at 8002F298 and only read in the loop (the divu in the bltz delay slot, r = K / otz; s1 is reassigned
 * at 8002F42C after the loop). With WIDESCREEN on, on the prison, CE_WsCullFlag sets s1 = 0x240000 for every object:
 * three times host stage 0's 0xC0000 and the value retail itself gives Shorty's stage, and rejects only a divide
 * overflow, so a saturated origin meets the caller's range test with its clamped sx/sy. The prison's cell-block
 * objects reach far from their origin; with 0xC0000 the wide view lost up to 30,000 edge-band pixels at 6 of 14
 * sampled moments (notes/ws_heat_strike_20261118/runtime/ksweep.py: 2 x K still left 1,500-3,500 px, 3 x K drew
 * the same picture as every object admitted at all 14). With 3 x K but the saturated bound kept, 59 of 60 moments
 * matched; one lost a near walkway wall whose origin saturates, hence the saturated origins.
 *
 * Heat's stage (CE, 2026-11-18) follows Shorty's rules with its own K. With retail's test it lost a far object in
 * the right band at 1 of 8 moments (559 px); with Shorty's rules every object admitted drew the same picture at 30 of
 * 30 moments (and at 42 on the 2026-11-15 candidate, which admitted saturated objects on every stage). The prison's
 * rule (3 x K, saturated origins to the range test) cost Heat's stage 1.3-1.9 % slow frames, so it is not used
 * there. Its remaining edge-band defects are near polygons with a corner at the GTE clamp, which the GPU drops (no
 * culling involved; notes/ws_heat_strike_20261118/HANDOFF.md). */
