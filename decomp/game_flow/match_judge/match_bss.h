/* match_bss.h -- NEW CE: one base pointer for the match globals of the main-executable BSS.
 *
 * The match globals lie in 8005E2E8..80060E3F, which the CE relink moves by one uniform shift
 * (+0x14A0; relayout.linked, checked 2026-11-18: the only exceptions in that span are the save-block
 * instances 80060900..80060A13, which nothing here touches). They are reached from ONE base,
 * g_MatchBss (= g_SideAnim), held opaque in a register by bss_base(): one lui/addiu pair per function
 * instead of one per access. The relink rewrites that pair like any other. Prelink addresses.
 */
#ifndef MATCH_BSS_H
#define MATCH_BSS_H
#include "../readable/bag2_game_flow_types.h"
extern u8 g_MatchBss[];           /* @0x8005E2E8 */
#define BSS0 0x8005E2E8u
static inline u8 *bss_base(void) { u8 *p = g_MatchBss; __asm__("" : "+r"(p)); return p; }
#define MATCH_BSS u8 *const B = bss_base()
#define AT(type, a) (*(type *)(B + ((a) - BSS0)))
#define ARR(type, a) ((type *)(B + ((a) - BSS0)))
#define g_SideAnim          ARR(SideAnim, 0x8005E2E8u)
#define g_GameType          AT(s16, 0x8005E6A4u)
#define g_UnknownE6B4       AT(s32, 0x8005E6B4u)
#define g_GlobalState       AT(s32, 0x8005E7B4u)
#define g_FlowPhase         AT(s32, 0x8005E7B8u)
#define g_FlowStep          AT(s32, 0x8005E7BCu)
#define g_FlowSubStep       AT(s32, 0x8005E7C0u)
#define g_QueuedBeatSound   AT(s16, 0x8005F7C2u)
#define g_BeatTimes         ARR(s16, 0x8005F7E0u)
#define g_SectionBeatsLeft  AT(s16, 0x8005FB48u)
#define g_SectionTurn       AT(u8, 0x8005FB4Au)
#define g_JudgeWindowPerfect AT(s8, 0x8005FB4Bu)
#define g_BarBeat           AT(s16, 0x8005FB74u)
#define g_DanceRateTotal    ARR(s32, 0x8005FB98u)
#define g_ActiveSide        AT(s8, 0x8005FBB8u)
#define g_LampMatchPlayers  AT(s8, 0x8005FBC5u)
#define g_PlayerCommandMode ARR(u8, 0x8005FBBCu)
#define g_ChartSections     AT(s16 *, 0x8005FBC0u)  /* [-1] intro beats, [-2] total beats */
#define g_ScoreFlashRequest ARR(u8, 0x8005FBC6u)
#define g_JudgeTick         AT(u8, 0x8005FBC8u)
#define g_BigMoveCount      ARR(s32, 0x8005FBD0u)
#define g_BeatAheadIndex    AT(s16, 0x8005FBDAu)
#define g_BonusBars         ARR(u8, 0x8005FBDCu)
#define g_TurnOwner         AT(u8, 0x8005FBDEu)
#define g_Score             ARR(s32, 0x8005FBE8u)
#define g_JudgeWindowGood   AT(s8, 0x8005FBF1u)
#define g_LampMatchLatched  AT(u8, 0x8005FBF4u)
#define g_InputWindowDelay  AT(s8, 0x8005FBF5u)
#define g_JustCommandTotal  ARR(s32, 0x8005FBF8u)
#define g_BarJudged         AT(u8, 0x8005FC01u)
#define g_CommandsStarted   AT(u8, 0x8005FC06u)
#define g_PauseChoice       AT(s8, 0x8005FC08u)
#define g_NextSectionType   AT(u8, 0x8005FC0Du)
#define g_ScoreShakeRequest ARR(u8, 0x8005FC12u)
#define g_MatchSide         ARR(MatchSide, 0x8005FC18u)
#define g_PerfectCount      ARR(s32, 0x8005FC88u)
#define g_RetryRequested    AT(s8, 0x8005FC92u)
#define g_GoodCount         ARR(s32, 0x8005FC98u)
#define g_ChartTotalBeats   AT(s16, 0x8005FCA2u)
#define g_Pad               ARR(u16, 0x8005FD60u)  /* [side*4+0] held, +1 newly pressed */
#define g_NextState         AT(s32, 0x80060CC0u)
#define g_NextOverlayMode   AT(s8, 0x80060CC4u)
typedef struct ActorSlot { u8 *actor; void *obj; } ActorSlot;
#define g_Actors            ARR(ActorSlot, 0x80060E30u)
#define g_TextSetIndex      AT(u8, 0x8005E6A6u)     /* read with lbu by its users */
#define g_PauseFlag         AT(u8, 0x8005E7C4u)
#define g_MatchWinner       AT(u8, 0x8005FB89u)
#define g_BarFrames         AT(s16, 0x8005FC04u)

typedef struct HudSprite {          /* TimSprite (bag2_game_flow_externals.h), 48 bytes per element */
    char *name; s16 unk_04; s16 vram[4]; u8 u, v; s16 w, h; u16 clut, tpage;
    void *clut_data, *pixel_data; s16 clut_rect[4], pixel_rect[4];
} HudSprite;
_Static_assert(sizeof(HudSprite) == 48, "TimSprite stride");
#endif
