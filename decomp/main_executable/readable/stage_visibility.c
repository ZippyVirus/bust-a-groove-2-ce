/* Stage object visibility: Exe_FrameUpdateB 8002F1EC..8002F527 (Main Executable): compilable C, the vanilla routine (the
 * CE Hamm-stage cull it carried as `#if BAG2CE` until 2026-11-27 is gone: retail in every build).
 *
 * Reconstructed 2026-11-13 (readable); DECOMPILED in full from the USA bytes and PROVEN 2026-11-27 by tools/prove_exe.py
 * (tools/proof_units/exe_x3.py, unit Exe_FrameUpdateB) beside the USA executable, the CE prelink executable and the
 * disc's executable (the final link only relocates: g_StageObject, g_DrawParamPtr and g_CameraView move with the BSS).
 * Field names are ours (Likely); the operations are read off the instructions.
 *
 * Per frame, while a stage is loaded (also paused, and in overlay 3): the stage's colour state, its PRE step, an
 * on-screen test of every stage object's ORIGIN, then each visible object's matrices and node draw, then its POST step.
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
 *   +0x5C draw parameters (g_DrawParamPtr), +0x7C colour matrix, +0x9C..+0x9E far colour
 */
typedef unsigned char  u8;
typedef signed char    s8;
typedef short          s16;
typedef unsigned short u16;
typedef int            s32;
typedef unsigned int   u32;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef void (*StageStep)(void);

extern u8 *g_StageObject;                    /* 8008A2C8 */
extern u32 g_StageCullScale[];               /* 80052E1C: 0xC0000, stage 5 = 0x240000 */
extern StageStep g_StagePreDraw[];           /* 80052F44 [kind] */
extern StageStep g_StagePostDraw[];          /* 80052F78 [kind] */
extern s8  g_ShortyTunnelPhase;              /* 801E67D8, Shorty's stage overlay (steps 11..14) */
extern u8  g_Stage6Flag;                     /* 801E53C7 */
extern u8 *g_DrawParamPtr;                   /* 80060CB8 */
extern u8  g_CameraView[32];                 /* 8005E4D0 MATRIX */

void Stage_BeginFrame(u8 *stage);            /* 8002FC80 (Speculative name) */
void SetBackColor(int r, int g, int b);      /* 8004603C */
void SetColorMatrix(void *m);                /* 80045FAC */
void SetRotMatrix(void *m);                  /* 80045F4C */
void SetTransMatrix(void *m);                /* 80045FDC */
s32  RotTransPers(SVECTOR *v, s16 *sxy, s32 *p, s32 *flag);   /* 800460AC (GTE) */
void Stage_SetObjectMatrix(void *obj, void *matrix, void *record);   /* 80013430 (Speculative name) */
int  Stage_DrawNodeList(void *obj, s16 *nodes, u8 *flags);    /* 80029F04 (readable/mesh_draw.c) */

#define OBJ        g_StageObject
#define PTR(o)     (*(u8 **)(OBJ + (o)))

void Exe_FrameUpdateB(void)
{
    union { u8 b[0x60]; u32 w[0x18]; } vis;  /* sp+0x10 */
    s16 sxy[2];                              /* sp+0x70 */
    SVECTOR p;                               /* sp+0x78 */
    s32 depth, flag;                         /* sp+0x80, sp+0x84 */
    u32 K, otz, r, i, nodes;
    u8 *obj, *m;

    Stage_BeginFrame(OBJ);
    SetBackColor(OBJ[0x9C], OBJ[0x9D], OBJ[0x9E]);           /* far colour */
    SetColorMatrix(OBJ + 0x7C);
    g_StagePreDraw[OBJ[0]]();                /* the stage's own per-frame step (Shorty: 801DB430) */
    SetRotMatrix(g_CameraView);
    SetTransMatrix(g_CameraView);
    K = g_StageCullScale[OBJ[0]];

    for (i = 0; i < OBJ[1]; i++) {
        vis.b[i] = 0;
        m = PTR(0x28) + i * 32;              /* the object's ORIGIN, nothing else */
        p.vx = *(s16 *)(m + 0x14);
        p.vy = *(s16 *)(m + 0x18);
        p.vz = *(s16 *)(m + 0x1C);
        otz = RotTransPers(&p, sxy, &depth, &flag);   /* with the camera loaded */
        if (otz - 0x60 >= 0x1000)            /* 8002F300: view z outside 96..4191 (OT units) */
            continue;
        if (flag < 0)                        /* 8002F318: ANY GTE error bit, see below */
            continue;
        r = K / otz;                         /* 8002F320: radius allowance */
        if (-(s32)r < sxy[0] && sxy[0] < (s32)(r + 0x200) &&
            -(s32)r < sxy[1] && sxy[1] < (s32)(r + 0xF0))
            vis.b[i] = 1;
    }
    switch (OBJ[0]) {
    case 5:                                  /* 8002F3D8: Shorty's tunnel, objects 4..7 */
        if (g_ShortyTunnelPhase)
            vis.w[1] = 0x01010101;
        break;
    case 6:                                  /* 8002F3F4 */
        if (g_Stage6Flag)
            vis.b[1] = vis.b[2] = 1;
        break;
    case 12:                                 /* 8002F414 */
        vis.b[0] = 1;
        break;
    }

    nodes = 0;
    for (i = 0, obj = PTR(0x20); obj; obj = *(u8 **)(obj + 0x9C), i++) {
        PTR(0x0C)[i] = vis.b[i];             /* 8002F44C */
        if (vis.b[i]) {
            g_DrawParamPtr = OBJ + 0x5C;
            Stage_SetObjectMatrix(obj, PTR(0x28) + i * 32, PTR(0x30) + i * 16);
            nodes += Stage_DrawNodeList(obj, (s16 *)PTR(0x10) + nodes, PTR(0x14) + nodes);
        } else {
            nodes += PTR(0x08)[i];
        }
    }
    g_StagePostDraw[OBJ[0]]();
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
 * Retail quirks kept: the visibility buffer is 0x60 bytes of the frame; an object count above it would overwrite the
 * frame's other locals (no stage has that many objects), and objects past the count in the root chain read
 * uninitialised bytes (the chain and the count agree on every stage).
 *
 * History: 2026-11-13..18 a WIDESCREEN-only CE_WsCullFlag (8004BD18, called at 8002F314) admitted x-saturated origins
 * on Shorty's and Heat's stages and set K = 0x240000 on Strike (1G)'s prison. Removed 2026-11-19 at the user's
 * request (the WIDESCREEN edge fixes cost frame time for little gain): retail behaviour on those stages again.
 * Records: notes/widescreen_edges_20261113, notes/ws_shorty_20261116, notes/ws_heat_strike_20261118.
 *
 * REMOVED 2026-11-27 (tools/bag1_shared_camera.py; user: Frida and Hamm follow the shared BAG1 behaviour): 8002F314
 * and FUN_8004BD18 are retail again; every port, Hamm's included, uses this retail origin test as BAG1 did. The former
 * CE_HammStageCull (2026-11-19, notes/hamm_despawn_20261119/stage_cull_edit.py): on Hamm's stage (kind 0 with his DRAW
 * wrapper, PRE step 801DB6B8 and the call word 0C078859 at 801DB704) the GTE flag was accepted and K became 0x10000000.
 * Merged 2026-11-28 after the proofs of 2026-11-27: re-run the Exe_FrameUpdateB unit against a current disc.
 * Why the Hamm-stage cull existed: BAG1 used the same origin test with K = 0xC0000 on every stage (BAG1 USA 80037AF4, table
 * 80056D4C); its camera director never looked from the angles BAG2's cameras use on the restaurant, where the walls,
 * the counter front and the burger stack (objects 1..7, left of the stage) reach far from their origins and vanished
 * at some angles (notes/hamm_despawn_20261119/HANDOFF.md: forced cameras, built vs every object admitted). The near
 * limit (otz >= 96) is unchanged: no origin at or behind the camera is admitted. */
