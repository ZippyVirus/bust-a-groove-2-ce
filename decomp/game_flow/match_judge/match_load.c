/* match_load.c -- the 1P, VS and Practice match setups as one compiled C body (2026-11-18 VS/Practice,
 * 2026-11-19 1P; for space).
 *
 * ORIGINAL LOGIC, RECONSTRUCTED, read instruction by instruction against the current bytes:
 *   Match_Prepare      0x800962F4..0x800966A3  (g_FlowPhase 0 of GameFlow_Update, state 15: One Player)
 *   VsMatch_LoadScene  0x80099B5C..0x80099DBF  (g_FlowPhase 0 of VsMatch_Update, state 19)
 *   Practice_LoadScene 0x8009D824..0x8009DB03  (g_FlowPhase 0 of Practice_Update, state 23)
 * The three are the same four-step scene load (stop audio; start the load; poll it; set up the match):
 *   - Practice packs only the active side's dancer (the other byte 0xFF), remaps a stage id >= 12 through
 *     g_StageAliasTable, and points g_PracticeRecord at the idle side's work buffer;
 *   - One Player first picks the campaign opponent (once, g_FlowSubStep 0), waits a frame after stopping the
 *     audio (VS and Practice fall through), loads through CE_DebugScene_LoadStep with the stage CE_SelectedStage
 *     chooses, and resets the CONTINUE countdown (g_ContinueCount = -1).
 * Their native entries become wrappers (VsMatch_Load / Practice_Load / OnePlayer_Load) into load_scene.
 * Readable walk-throughs: decomp/game_flow/readable/game_flow/match_end_vs_practice.c,
 * hud_score_and_match_setup.c (Match_Prepare). Checked by tools/test_match_judge_decomp.py (SceneLoadDifferential).
 *
 * CE kept from the base and the Studio edits: the packed player byte is character + (costume << 5)
 * (frida_slot_bin.patch, in the CE base); the shared HUD pack is loaded through CE_SongTitle_Load (song title,
 * 2026-11-12, formerly the CALLS hooks 80099C14, 8009D8D4 and 800964EC). Match_Prepare's CE helpers are made here
 * from their current bytes (see pick_opponent).
 */
#include "../readable/bag2_game_flow_types.h"
#include "match_bss.h"
#include "bag2ce.h"                          /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */

#define g_UnknownE6CC       AT(s32, 0x8005E6CCu)
#define g_XaWaitStart       AT(s32, 0x8005F7C4u)
#define g_MatchMusicStarted AT(u8, 0x8005F7C8u)
#define g_RouteIndex        AT(s8, 0x8005FB50u)
#define g_StageId           AT(s16, 0x8005FB56u)
#define g_PlayerCostume     ARR(u8, 0x8005FB58u)
#define g_RouteNodeState    ARR(s8, 0x8005FB78u)
#define g_PlayerCharacter   ARR(s32, 0x8005FB90u)
#define g_PlayerCommandMode ARR(u8, 0x8005FBBCu)
#define g_ContinueCount     AT(s8, 0x8005FC0Cu)
#define g_RouteNode         AT(u8, 0x8005FC7Cu)
#define g_SideAnimCtrl      ARR(u8, 0x80060CC8u)

extern s32 g_MatchTimer;                     /* @0x8006EE78 */
extern u8 *g_StageObject;                    /* @0x8008A2C8 byte 0 = stage number */
extern void *g_SceneParam304;                /* @0x8008A304 stage model / camera destination */
extern u8  g_SceneStage;                     /* @0x8008A308 */
extern void *g_SceneParam310;                /* @0x8008A310 stage DFS_ buffer */
extern void *g_SceneParam314;                /* @0x8008A314 */
extern u8  g_PackedPlayer[2];                /* @0x8008A318 character + (costume << 5) per side */
extern u8 *g_SideWorkBuffer[2];              /* @0x80060E40 */
extern u8 *g_PracticeRecord;                 /* @0x801CC500 replay record (count at +0x800) */
extern const u8 g_StageMixLevel[];           /* @0x800527C0 [stage] */
extern const u8 g_RouteTable[];              /* @0x800526AC [route x 17 + node]: the node opponent or marker */
extern const s8 Route_SecretCharacterByRoute[];   /* @0x8009EC70 (Game Flow): the route's secret character */
extern const u8 g_StageMarker;               /* @0x8002ED49 (exe, CE): bit 7 = a stage chosen elsewhere */
/* g_StageAliasTable (0x80052E08)[stage] for stages 12..18, addressed as the native did, from 0x80052E14 with
 * stage - 12: an address below 80052E10 lies in CharOverlay_HandlerB, which the relink relocates
 * (tools/native_tables.py), and would be taken for a reference to it. */
extern const u8 g_SecretStageAlias[];        /* @0x80052E14 [stage - 12] -> a retail stage */

extern void Hud_ResetMatchState_N(void);     /* Game Flow 80093954 (hud_popups.c) */
extern void Xa_Stop(void);                   /* exe 800356F8 */
extern void Sfx_StopAll(void);               /* exe 8002CF88 */
extern void Frame_ResetGraphics(void);       /* exe 8002CA20 */
extern void CE_SongTitle_Load(void *a, void *b);   /* timing_display.c: then Match_LoadSharedArchive */
extern int  Scene_LoadStep(int poll);        /* exe 80033324: 0 starts; 1 polls, 0 = done */
extern int  CE_DebugScene_LoadStep(int poll);/* exe 8002D8D8 (CE C): Scene_LoadStep for the 1P route */
extern void Camera_InitMatch(void);          /* exe 80013E50 */
extern void Actor_BindData(void *ctrl, void *actor);  /* exe 80029088 */
extern void Chart_Load_N(int chart);         /* Game Flow 8009999C (match_setup.c) */
extern void Match_ResetState_N(void);        /* Game Flow 80099748 (match_setup.c) */
extern void Sound_SetMixLevel(int a, int b); /* exe 8002D574 */
extern void LoopSfx_StartPair_N(void);       /* Game Flow 800976E4 (match_flow.c) */
/* retail only (BAG2CE 0) */
extern void Match_LoadSharedArchive(void *dst, void *work);   /* exe 8001DFAC */
extern const s8 Retail_SecretOf[];           /* @0x8009EC74 (Game Flow) [character] its secret rival (retail 1P) */

enum { VS, PRACTICE, ONE_P };

/* CE (2026-11-22): real calls, not tail calls. Made only of `j`, this routine had no `jr ra`, and when the pool
 * packed it right before FeverTime_Update the relink took its callers for FeverTime_Update's return sites
 * (tools/relayout.py Program.return_sites: "Game Flow lui 8009D62C: unexplained use"). */
static __attribute__((noinline, optimize("no-optimize-sibling-calls"))) int load_step(int mode, int poll)
{
#if BAG2CE
    return mode == ONE_P ? CE_DebugScene_LoadStep(poll) : Scene_LoadStep(poll);
#else
    (void)mode;
    return Scene_LoadStep(poll);                   /* retail: every mode */
#endif
}

static __attribute__((noinline)) void load_scene(int mode)
{
    MATCH_BSS;
    int s, mix;
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState_N();
        Xa_Stop();
        g_XaWaitStart = 1;
        if (g_RetryRequested != 0) {               /* retry: the scene is already loaded */
            g_FlowStep = 3;
            return;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        if (mode == ONE_P)                         /* One Player starts the load on the next frame */
            return;
        /* fall through */
    case 1:
        Frame_ResetGraphics();
#if BAG2CE
        CE_SongTitle_Load((void *)0x800DDF88, (void *)0x800DDF98);
        for (s = 0; s < 2; s++)                    /* Practice: the active side only (g_ActiveSide != 0 is P2) */
            g_PackedPlayer[s] = mode != PRACTICE || s == (g_ActiveSide != 0)
                ? g_PlayerCharacter[s] + (g_PlayerCostume[s] << 5) : 0xFF;
#else
        Match_LoadSharedArchive((void *)0x800DDF88, (void *)0x800DDF98);
        for (s = 0; s < 2; s++)                    /* retail: costume 1 adds 0x20, any other costume nothing */
            g_PackedPlayer[s] = mode != PRACTICE || s == (g_ActiveSide != 0)
                ? g_PlayerCharacter[s] + (g_PlayerCostume[s] == 1 ? 0x20 : 0) : 0xFF;
#endif
#if BAG2CE
        if (mode == ONE_P) {
            /* CE (exe 8002D944 CE_SelectedStage, called at 80096564): the stage marker's id when its bit 7 is set
             * (ids 13 and up count as 0), else the route's stage */
            int m = g_StageMarker;
            g_SceneStage = m & 0x80 ? ((m & 0x7F) < 13 ? m & 0x7F : 0) : (u8)g_StageId;
        } else
#endif
            g_SceneStage = (u8)g_StageId;
        /* Retail remapped every id >= 12 (the secret characters' stages); CE remaps exactly 12..18, so the
         * roster's own stages 19+ keep their id (tools/native_tables.py range fix, now made here). */
        if (mode == PRACTICE) {
            int k = g_SceneStage - 12;
            __asm__("" : "+r"(k));                 /* keep the -12 out of the table address */
#if BAG2CE
            if ((u32)k < 7)
#else
            if (k >= 0)                            /* retail: every id from 12 */
#endif
                g_SceneStage = g_SecretStageAlias[k];
        }
        g_SceneParam314 = (void *)0x80155234;
        g_SceneParam310 = (void *)0x800DDF98;
        g_SceneParam304 = (void *)0x8009F3C0;
        load_step(mode, 0);
        g_FlowStep = 2;
        /* fall through */
    case 2:
        if (load_step(mode, 1) == 0)
            g_FlowStep = 3;
        return;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        if (mode == PRACTICE) {                    /* the idle side's work area records the replay */
            u8 *rec = g_SideWorkBuffer[(s8)(g_ActiveSide ^ 1)];
            g_PracticeRecord = rec;
            *(s32 *)(rec + 0x800) = 0;
        }
        Camera_InitMatch();
        Actor_BindData(g_SideAnimCtrl + 0x00, g_Actors[0].actor);
        Actor_BindData(g_SideAnimCtrl + 0x98, g_Actors[1].actor);
        Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[0].obj);
        Actor_BindData(g_SideAnimCtrl + 0xE4, g_Actors[1].obj);
        Chart_Load_N(*g_StageObject);
        for (s = 0; s < 2; s++) {
            g_SideAnim[s].next_clip = 0x6A;
            g_SideAnim[s].clip_param = 0xF8000000;
            g_SideAnim[s].pending_event = 0;
        }
        Match_ResetState_N();
        mix = g_StageMixLevel[g_StageId];
        Sound_SetMixLevel(mix, mix);
        LoopSfx_StartPair_N();
        g_RetryRequested = 0;
        if (mode == ONE_P)
            g_ContinueCount = -1;                  /* the CONTINUE countdown has not started */
        g_FlowPhase = 1;                           /* play */
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        return;
    }
}

/* One Player: this campaign node's opponent, once per match (Match_Prepare 800962F4..80096447). The CE helpers
 * the native calls are made here from their current bytes:
 *   - exe 800187B0 -> 8002EF1C: the route value is a stage id; markers 19..127 (CE campaign entries) are stage 0,
 *     ids 12 and up go through g_StageAliasTable (retail: the value itself);
 *   - exe 8002DB10 (at 800963E4): the mirror rule compares the player's visual identity: Heat in a costume >= 2
 *     (Frida, Hamm) is not Heat (-1);
 *   - exe 800187E8 (at 80096434): when the opponent is not a mirror, it wears costume 0. Until 2026-11-18 the helper
 *     went on to 8004819C / 800449EC, which made route ids 20 / 19 into Heat in costume 4|5 (Hamm) / 2|3 (Frida);
 *     since Frida and Hamm have their own ids 19 and 20 (tools/frida_hamm_ids.py, merged 2026-11-20) it does what
 *     retail did there, and the route id stays the opponent's id. */
/* Main 800187E8, the CPU costume helper Match_Prepare calls when the CPU is not the human's character
 * (80096434). Its final-link form (tools/frida_hamm_ids.py site 1, then tools/roster.retry_cpu_hook):
 *     addu v0, a2, v0 ; j Roster_RetryCpu ; sb zero, 0(v0)
 * with a2 = other, v0 = &g_PlayerCostume[0], t2 = &g_PlayerCharacter[0]: the costume is 0, and on a Retry a
 * roster CPU goes back to its bound slot id and loaded costume (Roster_RetryCpu, Main 800449EC; t3..t7 free).
 * Until 2026-11-20 this C wrote the 0 itself and skipped Roster_RetryCpu (found reviewing the merge's 1P
 * differential); now it calls the helper with the registers it expects. */
#if BAG2CE
extern char CE_CpuCostumeHelper[];                 /* @0x800187E8 */
static void cpu_costume(int other)
{
    MATCH_BSS;
    register int a2 __asm__("$6") = other;
    register u8 *v0 __asm__("$2") = &g_PlayerCostume[0];
    register s32 *t2 __asm__("$10") = &g_PlayerCharacter[0];
    __asm__ volatile ("jal CE_CpuCostumeHelper" : "+r"(v0), "+r"(a2), "+r"(t2) :
                      : "$1", "$3", "$4", "$5", "$7", "$8", "$9", "$11", "$12", "$13", "$14", "$15",
                        "$24", "$25", "$31", "hi", "lo", "memory");
}

#endif

static __attribute__((noinline)) void pick_opponent(void)
{
    MATCH_BSS;
#if !BAG2CE
    /* retail 800962F4..80096447: the node's byte (signed) is the stage and the rival; the secret rival is the
     * stage character's; the mirror rule compares character ids (12 counts as 5); otherwise costume 0 */
    int me = (s8)g_ActiveSide, other = (me + 1) & 1, c;
    int stage = (s8)g_RouteTable[g_RouteIndex * 17 + g_RouteNode];
    g_StageId = stage;
    g_PlayerCharacter[other] = stage;
    g_PlayerCommandMode[other] = g_PlayerCommandMode[me];
    if (g_RouteNodeState[g_RouteNode] >= 2)
        g_PlayerCharacter[other] = Retail_SecretOf[stage];
    c = g_PlayerCharacter[me];
    if (c == 12)
        c = 5;
    if (c == g_PlayerCharacter[other])
        g_PlayerCostume[other] = (g_PlayerCostume[me] + 1) & 1;
    else
        g_PlayerCostume[other] = 0;
    g_FlowSubStep = 1;
#else /* NEW CE: random rivals / roster ids, per-route secret, Heat's costume identities, the roster Retry rule */
    int me = (s8)g_ActiveSide, other = (me + 1) & 1;
    int raw = g_RouteTable[g_RouteIndex * 17 + g_RouteNode], v = raw, mine, c;

    if ((u32)(v - 19) < 109)
        v = 0;
    else if (v >= 12) {
        int k = v - 12;
        __asm__("" : "+r"(k));                     /* keep the -12 out of the table address */
        v = g_SecretStageAlias[k];
    }
    g_StageId = v;
    g_PlayerCharacter[other] = raw;
    g_PlayerCommandMode[other] = g_PlayerCommandMode[me];
    if (g_RouteNodeState[g_RouteNode] >= 2)       /* the secret encounter of this route */
        g_PlayerCharacter[other] = Route_SecretCharacterByRoute[g_RouteIndex];

    mine = g_PlayerCharacter[me];
    if (mine == 0 && g_PlayerCostume[me] >= 2)
        mine = -1;
    if (mine == 12)                                /* 12 counts as 5 for the mirror */
        mine = 5;
    c = g_PlayerCharacter[other];
    if (mine == c)                                 /* mirror match: the other costume */
        g_PlayerCostume[other] = (g_PlayerCostume[me] + 1) & 1;
    else
        cpu_costume(other);                        /* costume 0, and the roster Retry rule (Main 800187E8) */
    g_FlowSubStep = 1;
#endif
}

void OnePlayer_Load(void)                          /* 800962F4 */
{
    MATCH_BSS;
    if (g_FlowSubStep == 0)
        pick_opponent();
    load_scene(ONE_P);
}

void VsMatch_Load(void) { load_scene(VS); }        /* 80099B5C */
void Practice_Load(void) { load_scene(PRACTICE); } /* 8009D824 */
