/* match_load.c -- VsMatch_LoadScene and Practice_LoadScene as one compiled C body (2026-11-18, for space).
 *
 * ORIGINAL LOGIC, RECONSTRUCTED, read instruction by instruction against the current bytes:
 *   VsMatch_LoadScene  0x80099B5C..0x80099DBF  (g_FlowPhase 0 of VsMatch_Update, state 19)
 *   Practice_LoadScene 0x8009D824..0x8009DB03  (g_FlowPhase 0 of Practice_Update, state 23)
 * The two natives are the same four-step scene load (stop audio; start the load; poll it; set up the match)
 * except that Practice packs only the active side's dancer (the other byte 0xFF), remaps a stage id >= 12
 * through g_StageAliasTable, and points g_PracticeRecord at the idle side's work buffer. Their native entries
 * become 8-byte wrappers (VsMatch_Load / Practice_Load) into load_scene.
 * Readable walk-through: decomp/game_flow/readable/game_flow/match_end_vs_practice.c.
 * Checked by tools/test_match_judge_decomp.py (SceneLoadDifferential).
 *
 * CE kept from the base and the Studio edits: the packed player byte is character + (costume << 5)
 * (frida_slot_bin.patch, in the CE base); the shared HUD pack is loaded through CE_SongTitle_Load (song title,
 * 2026-11-12, formerly the CALLS hooks 80099C14 and 8009D8D4).
 */
#include "../readable/bag2_game_flow_types.h"
#include "match_bss.h"

#define g_UnknownE6CC       AT(s32, 0x8005E6CCu)
#define g_XaWaitStart       AT(s32, 0x8005F7C4u)
#define g_MatchMusicStarted AT(u8, 0x8005F7C8u)
#define g_StageId           AT(s16, 0x8005FB56u)
#define g_PlayerCostume     ARR(u8, 0x8005FB58u)
#define g_PlayerCharacter   ARR(s32, 0x8005FB90u)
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
extern void Camera_InitMatch(void);          /* exe 80013E50 */
extern void Actor_BindData(void *ctrl, void *actor);  /* exe 80029088 */
extern void Chart_Load_N(int chart);         /* Game Flow 8009999C (match_setup.c) */
extern void Match_ResetState_N(void);        /* Game Flow 80099748 (match_setup.c) */
extern void Sound_SetMixLevel(int a, int b); /* exe 8002D574 */
extern void LoopSfx_StartPair_N(void);       /* Game Flow 800976E4 (match_flow.c) */

static __attribute__((noinline)) void load_scene(int practice)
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
        /* fall through */
    case 1:
        Frame_ResetGraphics();
        CE_SongTitle_Load((void *)0x800DDF88, (void *)0x800DDF98);
        for (s = 0; s < 2; s++)                    /* Practice: the active side only (g_ActiveSide != 0 is P2) */
            g_PackedPlayer[s] = !practice || s == (g_ActiveSide != 0)
                ? g_PlayerCharacter[s] + (g_PlayerCostume[s] << 5) : 0xFF;
        g_SceneStage = (u8)g_StageId;
        /* Retail remapped every id >= 12 (the secret characters' stages); CE remaps exactly 12..18, so the
         * roster's own stages 19+ keep their id (tools/native_tables.py range fix, now made here). */
        if (practice) {
            int k = g_SceneStage - 12;
            __asm__("" : "+r"(k));                 /* keep the -12 out of the table address */
            if ((u32)k < 7)
                g_SceneStage = g_SecretStageAlias[k];
        }
        g_SceneParam314 = (void *)0x80155234;
        g_SceneParam310 = (void *)0x800DDF98;
        g_SceneParam304 = (void *)0x8009F3C0;
        Scene_LoadStep(0);
        g_FlowStep = 2;
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        return;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        if (practice) {                            /* the idle side's work area records the replay */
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
        g_FlowPhase = 1;                           /* play */
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        return;
    }
}

void VsMatch_Load(void) { load_scene(0); }         /* 80099B5C */
void Practice_Load(void) { load_scene(1); }        /* 8009D824 */
