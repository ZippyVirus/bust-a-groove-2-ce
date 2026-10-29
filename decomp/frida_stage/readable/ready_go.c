/* Diagnostic extraction of Match_UpdateFrame's ready/go block,
 * 8009C8E8..8009CD7B, from the existing readable reconstruction.
 * This function is NOT linked into the disc. Its whole-block C version is
 * larger than the original slot. Native pose/voice/animation code is retained;
 * camera.c supplies the zero-intro banner path for Frida's stage only.
 */
#include "../../game_flow/readable/bag2_game_flow_types.h"
#include "../../game_flow/readable/game_flow_globals.h"
#include "../../game_flow/readable/bag2_game_flow_externals.h"
#define ACTOR(side) (((u8 **)g_Actors)[(side)*2])
#define SIDE_ANIM_CTRL(side) ((void *)(g_SideAnimCtrl + (side)*0x98))
#define STAGE_KIND (*(u8 *)g_StageObject)
#define CHART_SECTIONS RAM(u16 *,0x8005FBC0)
#define BaseCharacter ((u8 *)0x80052684)
#define ReadyGo_SfxTime ((u16 *)0x8009EDF0)
#define ReadyGo_SfxId ((u16 *)0x8009EDF4)
void LoopSfx_FadeUp(int,int);
void LoopSfx_FadeDown(int,int);
void Hud_DrawBanner_80092A10(void);
void Hud_DrawBanner_80092B28(void);
void Hud_DrawStageNumber(int);
void Match_ReadyGoUpdate(void) {
    int s,t;
    if (g_ReadyGoStep >= 0) {
        t = g_BeatTimes[(s16)CHART_SECTIONS[-1]] - g_XaClock;   /* frames to intro end */
        switch (g_ReadyGoStep) {
        case 0:
            for (s = 0; s < 2; s++) g_IntroPose[s] = rand() & 1;
            if (g_GameType < 3 &&
                BaseCharacter[ACTOR(0)[4]] == BaseCharacter[ACTOR(1)[4]] &&
                g_IntroPose[0] == g_IntroPose[1])
                g_IntroPose[1] ^= 1;
            for (s = 0; s < 2; s++) {                        /* original: counter 1..0, sides 0 then 1 */
                u8 *a = ACTOR(s);
                u8 ch = a[4];
                g_IntroPose[s] += 0x67;                      /* clip 0x67 or 0x68 */
                if ((ch == 1 && g_IntroPose[s] == 0x68) ||
                    ((ch == 8 || ch == 0x11) && g_IntroPose[s] == 0x67) ||
                    ((ch == 2 || ch == 0x0D) && g_IntroPose[s] == 0x68)) {
                    g_SideAnim[s].next_clip  = g_IntroPose[s];
                    g_SideAnim[s].clip_param = -1;
                    if (ch == 2)         g_SideAnim[s].pending_event = 0x4B0;
                    else if (ch == 0x0D) g_SideAnim[s].pending_event = 0x8FD;
                    g_AnimCtrl0_Flag0D = 1;                  /* g_SideAnimCtrl[0] +0x0D */
                    g_AnimCtrl1_Flag0D = 1;                  /* g_SideAnimCtrl[1] +0x0D */
                }
            }
            if (STAGE_KIND != 9 && STAGE_KIND != 5 && STAGE_KIND != 0x0A && STAGE_KIND != 1)
                LoopSfx_FadeUp(6, 0x2D);
            g_ReadyGoStep = 1;
            /* fall through (goto LAB_8009cb38) */
        case 1:
            if (t < 0x1E4) {
                for (s = 0; s < 2; s++) {
                    g_SideAnim[s].clip_param = 0xF8000000;
                    g_SideAnim[s].next_clip  = g_IntroPose[s];
                }
                g_ReadyStarted = 1;
                g_ReadyGoSfxIndex = 0;
                g_ReadyGoFrames   = 0;
                Sfx_Play(0x4000, -1, -1, -1);
                LoopSfx_FadeDown(0x32, 0x0F);
                g_ReadyGoStep = 2;
            }
            break;
        case 2:
            g_AnimCtrl0_Flag0D = 0;
            g_AnimCtrl1_Flag0D = 0;
            g_ReadyGoFrames += g_FrameStep;
            if (g_ReadyGoSfxIndex < 2 && ReadyGo_SfxTime[g_ReadyGoSfxIndex] /* {120,180} */ <= g_ReadyGoFrames) {
                u32 k = g_ReadyGoSfxIndex++;
                Sfx_Play(ReadyGo_SfxId[k] /* {0x4001,0x4002} */, -1, -1, -1);
            }
            if (g_CommandsStarted != 0) g_ReadyGoStep = -1;
            break;
        }
        if (g_ReadyGoStep >= 0) {
            /* idle clip 0x6A once a side's current clip ends */
            if ((Actor_GetAnimStatus(SIDE_ANIM_CTRL(0)) & 1) && g_SideAnim[0].next_clip < 0) {
                g_SideAnim[0].next_clip = 0x6A;  g_SideAnim[0].clip_param = 0xF8000000;
            }
            if ((Actor_GetAnimStatus(SIDE_ANIM_CTRL(1)) & 1) && g_SideAnim[1].next_clip < 0) {
                g_SideAnim[1].next_clip = 0x6A;  g_SideAnim[1].clip_param = 0xF8000000;
            }
        }
        /* Zero-intro charts start commands on beat zero. Render a virtual
         * four-beat countdown in the XA pre-roll, without moving any notes. */
        if (g_ChartIntroBeats == 0 && t > 0 && t <= g_BeatTimes[4] - g_BeatTimes[0]) {
            if (t <= g_BeatTimes[1] - g_BeatTimes[0])
                Hud_DrawBanner_80092B28();
            else
                Hud_DrawBanner_80092A10();
        } else if (t > 0) {
            if (g_BeatIndex < 1) goto stage_label;
            if (g_SectionBeatsLeft < 2)
                Hud_DrawBanner_80092B28();                      /* intro sprite B (Likely "GO") */
            else if (g_SectionBeatsLeft > 4) {
            stage_label:                                        /* LAB_8009cd44 */
                if (g_GameType == 1 && 0x0E < t && t < 600)
                    Hud_DrawStageNumber(g_StagesCleared + 1);   /* "STAGE n" */
            } else
                Hud_DrawBanner_80092A10();                      /* intro sprite A (Likely "READY") */
        }
    }

}
