/* Id-specific actor branches in the Main Executable and their CE template selection.
 *
 * DECOMPILED (retail SLUS_011.59, checked against the bytes 2026-11-09; Studio pseudocode of Scene_LoadStep 80033324,
 * Actor_LoadModelPackage 80030A4C, 80030704, Actor_RequestClip 80027B10 and the actor pose loop around 8002C0EC)
 * plus NEW CE code (marked) from tools/roster_template_branches.py, applied at link time. Readable reference only:
 * not compiled (decomp/main_executable/readable is not a C receipt input).
 *
 * Actor (0x172x bytes + nodes): +0 active, +4 character id (& 0x1F), +5 side (bit 1: a companion), +6 costume,
 * +0x10 clip data, +0x28 node list, +0x7CC/+0x7EA track->node maps, +0x80A..+0x80D special nodes, +0x810 position,
 * +0x14B8.. root offset, +0x1524.. spawn. g_DancerObjects 80060E30 = {P1, P1 companion, P2, P2 companion} (the
 * companion words are 0 unless created; 800330B4 clears them for a missing side). Companion actor data (the
 * clip-request controller) 80060D14 (P1) / 80060DAC (P2), bound by Actor_BindData at scene start (8001E2xx).
 */
typedef unsigned char u8;
typedef struct Actor Actor;
#define ID(a)    (((u8 *)(a))[4])
#define SIDE(a)  (((u8 *)(a))[5])
#define COST(a)  (((u8 *)(a))[6])
extern Actor *g_DancerObjects[2][2];           /* 80060E30 (relinked) */
extern short g_GameType;                       /* 8005E6A4 (relinked) */

/* ---- NEW CE: the branch table (tools/roster_template_branches.py) --------------------------------------------
 * 32 bytes at 80028A00, inside the code S4 frees. Identity for every id; a roster record writes BRANCH[slot]
 * (slot 25 P1, 26 P2) = its template when the registry record has "template_branches": true, else the slot id.
 * Ids 0..24 therefore take exactly the retail paths below. */
extern u8 BRANCH[32];
#define BR(a)    BRANCH[ID(a)]                  /* retail: ID(a) */

/* 2026-11-27: S1 (in Actor_PoseAndDraw 8002BEB4) and S2 (in Actor_LoadModelPackage 80030A4C) are proven, compilable
 * C in actor_package.c (vanilla, with the BRANCH reads as BAG2CE_LINKED), against the USA, prelink and disc
 * executables; S2's Actor_LoadCompanion takes the texture-slot record as its first argument (shown as 0 below). */

/* ---- S1: pose selector, actor pose loop (8002C0B8..8002C2C4) -------------------------------------------------
 * 8002C0B8 (companions): id 12 (Columbo) first calls the companion pre-pose hook of the overlay loaded for its
 * side, 801D0920 / 801D7F74 = overlay +0x4410 (BAG2 Shorty's layout), then every actor takes the selector. */
static void Actor_PoseSelect(Actor *a, void *pose_frame, void *out)
{
    switch (BR(a)) {                            /* 8002C0EC: lbu v1,4(s2); retail compares v1 itself */
    case 5:                                     /* Shorty: plain pose, then her pigtail spring */
        /* 8002C1AC: Pose 80012AE0(node list, a+0x14A4, out, a+0x7AC, a+0x1546, a+0x810);
         *           SIDE(a) ? 801D74D0(a) : 801CFE7C(a)   (overlay +0x396C, P1 / P2 copies) */
        break;
    case 4:                                     /* Kelly: 8002C128, her own pose routine overlay +0x3AEC (P1 801CFFFC,
                                                   P2 801D7650); stores a at 80060E1C */
        break;
    case 7:                                     /* Kitty-N: 8002C20C, overlay 801CD734 / 801D4550; stores a at 80060E24 */
        break;
    default:                                    /* 8002C2C4: generic pose 80012F84 */
        break;
    }
    (void)pose_frame; (void)out;
}

/* ---- S2: companion creation, Actor_LoadModelPackage 80030EB8 --------------------------------------------------
 * After the main actor is built and stored in slots[0] (80030EB4: sw fp,(s6)). Actor_LoadCompanion 80030704 reads
 * the NEXT child of the model package (child 2 for these ids), shares the main actor's clips (+0x10), writes id
 * (costume << 5 | id) & 0x1F, side + 2 and costume, builds its node list and clip tables, sets the node maps to 0xFF,
 * then calls the companion's node map: id 6 -> 801CF6B0 / 801D6D04 (Pander's overlay), id 12 -> 801CED3C / 801D6390
 * (overlay +0x282C, Columbo's map inside Shorty's overlay), else CharOverlay_Init[side][id]. Inactive (+0 = 0) until
 * the character's overlay turns it on. The prop-class code that follows (800310E0, model_prop_class.c) then reads
 * the child after the companion: for BAG2 Shorty, child 3. */
extern Actor *Actor_LoadCompanion(void *clips_tables, int side, void *mem, Actor **slots, unsigned packed,
                                  void *package, int *child);
static void Actor_MakeCompanion(Actor *a, int side, void *mem, Actor **slots, void *package, int *child)
{
    switch (BR(a)) {                            /* 80030EB8: lbu v1,4(fp) */
    case 6:  Actor_LoadCompanion(0, side, mem, slots, COST(a) << 5 | 6, package, child); break;   /* Pander */
    case 5:  Actor_LoadCompanion(0, side, mem, slots, COST(a) << 5 | 12, package, child); break;  /* Columbo */
    case 10: /* Capoeira: companion id 10, then its Setup 80054A24[...] and node unlinking */ break;
    case 14: /* Chichi & Sally: companion id 14, Setup 80054A34[...] */ break;
    default: slots[1] = 0; break;               /* 80030EF4 */
    }
}

/* ---- S3: Actor_RequestClip, dance-start clips 0xA0..0xA4 (80027E2C) ----------------------------------------------
 * Outside game types 3/4: the side's camera rows get the shared start pose; then for Shorty her companion is placed
 * at her root offset plus the spawn difference and marked not-yet-posed; Capoeira / Chichi & Sally split the
 * offset between the pair (80027EC0). The rewrite removes the retail recomputation of the camera-row pointer
 * (80027E04..80027E18 recomputed t0 + side * 0x98 already in v0) and loads BR(a) there. */

/* ---- S4: Actor_RequestClip, the end (800289C0..80028B04) ----------------------------------------------------------
 * Retail: if (g_GameType != 4) { if (ID == 5) mirror(); if (g_GameType != 4 && ID == 6) mirror(); }
 * where mirror() = if the side's companion is active, Actor_SetClip 8002ABA8(companion data 80060D14 / 80060DAC,
 * the same request). The two mirror() bodies were identical copies, so the rewrite keeps one: */
static void Actor_MirrorToCompanion(Actor *a)
{
    if (g_GameType == 4)
        return;
    if (ID(a) == 6 || BR(a) == 5) {            /* NEW CE form; retail tested ID == 5, then ID == 6 */
        Actor *c = g_DancerObjects[SIDE(a) & 1][1];
        if (((u8 *)c)[0]) {
            /* Actor_SetClip(SIDE(a) ? 0x80060DAC : 0x80060D14, mode, clip, arg, frames) */
        }
    }
    /* then 80028B08: the Capoeira / Chichi & Sally partner requests (unchanged, raw id) */
}
