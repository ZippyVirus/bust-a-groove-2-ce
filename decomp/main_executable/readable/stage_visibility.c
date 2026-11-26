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

/* The GTE FLAG test at 8002F318.
 *
 * RotTransPers returns the FLAG register in flag. Bit 31 is the OR of bits 30..23 and 18..13, so `flag < 0` rejects
 * an object for: x/y saturation (bits 14/13: the projected origin is beyond +-1024 and was clamped), IR1/IR2
 * saturation, SZ3 saturation, divide overflow (bit 17: view z under H/2) and MAC overflows. NOT for IR0 saturation
 * (bit 12) or IR3 (bit 22): corrected 2026-11-25 from retail bytes and the live retail trace, where most ACCEPTED
 * objects carry bit 12 (decomp/main_executable/readable/stage_render_retail.c, notes/vanilla_stage_render_20261125).
 * Inside the depth window (SZ3 >= 384 > H/2 = 192) the divide cannot overflow, so in practice the test rejects
 * origins whose projection left -1024..1023.
 *
 * History: 2026-11-13..18 a WIDESCREEN-only CE_WsCullFlag (8004BD18, called at 8002F314) admitted x-saturated origins
 * on Shorty's and Heat's stages and set K = 0x240000 on Strike (1G)'s prison. Removed 2026-11-19 at the user's
 * request (the WIDESCREEN edge fixes cost frame time for little gain): retail behaviour on those stages again.
 * Records: notes/widescreen_edges_20261113, notes/ws_shorty_20261116, notes/ws_heat_strike_20261118.
 *
 * Hamm's stage (CE, 2026-11-19; NEW CE CODE CE_HammStageCull, 8004BD18, the unreferenced PsyQ routine FUN_8004BD18;
 * generator notes/hamm_despawn_20261119/stage_cull_edit.py, a Main Executable edit). 8002F314 `nop` (load delay)
 * becomes `jal CE_HammStageCull`, the bltz moves to 8002F31C (offset -1) and the divu becomes its delay slot:
 *   if (kind == 0 && g_StagePreDraw[0] == 801DB6B8 && *(u32 *)801DB704 == 0x0C078859) {   // Hamm's DRAW wrapper
 *       flag = 0; K = 0x10000000;                     // r = K / otz >= 64,000: the range tests always pass
 *   }
 * so every object whose origin lies in the depth window is drawn (CE_MeshBoxCull still skips meshes off the picture).
 * Why: BAG1 used the same origin test with K = 0xC0000 on every stage (BAG1 USA 80037AF4, table 80056D4C); its camera
 * director never looked from the angles BAG2's cameras use on the restaurant, where the walls, the counter front and
 * the burger stack (objects 1..7, left of the stage) reach far from their origins and vanished at some angles
 * (notes/hamm_despawn_20261119/HANDOFF.md: forced cameras, built vs every object admitted).
 * The near limit (otz >= 96) is unchanged: no origin at or behind the camera is admitted. */
