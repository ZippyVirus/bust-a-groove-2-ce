/*
 * select_flow.c -- screen entry, per-frame update and the 7-state machine.
 * Component: Character Select (BUST2.BIN entry 5, RAM 0x8008F6C0).
 *
 * MANUALLY MAINTAINED readable representation. SelectState_ExitFade is an
 * enabled C replacement; the remaining functions compile for diagnostics:
 * register-level details (delay slots, the
 * unaligned stack copy in CharacterSelect_Init, exact integer widths) are
 * summarised. Each function names the raw files it was checked against:
 *   raw/linked/<ADDR>_<Name>.c  (linked image, thunks inline)
 *   raw/studio/<ADDR>_<Name>.c  (what Studio shows)
 * plus instruction spot checks where noted.
 */
#include "../bag2_select_externals.h"

extern short CharacterSelect_InitArgs[4];         /* 8008F6CC {0,0,100,11} */
extern int   IconGroup_OriginX_1P[2];             /* 800960BC {388,123} */
extern int   IconGroup_OriginX_VS;                /* 800960C4 256 */
extern short PanelSlot_X_BySide[4];               /* 800960C8 {0,_,360,_} */
extern s8    Stage_RingSlotById[17];              /* 80096118 since Gas-O (was 80096108[16]) */
extern TimSprite SelectUiSprites[11];             /* 80096820 */
extern SelectIconUV Select_Icon_UV[24];           /* Select Extension 800A2840 */
extern int (*SelectStateHandlers[7])(void);       /* 80096A78 */

/* ------------------------------------------------------------------------ */
/* 8008F76C  CharacterSelect_Init                       Confirmed           */
/* Checked: raw/linked 8008F76C; instructions 8008F814 (UV thunk), 8008F834. */
void CharacterSelect_Init(void)
{
    short args[4];
    int other;

    /* lwl/lwr copy of the 8-byte static args to the stack (unaligned copy). */
    args[0] = CharacterSelect_InitArgs[0]; args[1] = CharacterSelect_InitArgs[1];
    args[2] = CharacterSelect_InitArgs[2]; args[3] = CharacterSelect_InitArgs[3];

    g_SelectFrameCounter = 0;
    Frame_ResetGraphics();
    g_UnknownE6CC = 0;
    memset(&g_SelectScreen, 0, sizeof(SelectScreenState));
    g_SelectScreen.decide_time[0] = 0x7FFFFFFF;
    g_SelectScreen.decide_time[1] = 0x7FFFFFFF;

    SelectAssets_Load();                 /* entry 13: textures, sound bank */
    CE_Select_LoadRow40();               /* CE: entry 40 -> 0x80098000, then the
                                            extension's loader, picker load, music */
    CharacterSelect_LoadUnlocks();

    /* CE: 8008F814 is a relocation thunk (800A243C) that supplies the UV table
     * from the Select Extension; 8008F834 calls the CE wrapper instead of
     * IconGrid_Initialize directly. */
    CE_IconGrid_InitWrapper(g_SelectIconGroup.icon, args, Select_Icon_UV,
                            SelectUiSprites[0].tpage, SelectUiSprites[0].clut,
                            0x80 /* shade */, 0 /* cursor_bits */);

    memset(&g_SelectCursor[0], 0, sizeof(SelectCursor));
    memset(&g_SelectCursor[1], 0, sizeof(SelectCursor));
    memset(&g_SelectCursor[2], 0, sizeof(SelectCursor));

    if (g_GameType == 2) {                               /* VS */
        g_PanelSlot[0].y = 0;
        g_PanelSlot[1].y = 0;
        g_PanelSlot[0].x = PanelSlot_X_BySide[0];        /* 0   */
        g_PanelSlot[1].x = PanelSlot_X_BySide[2];        /* 360 */
        /* Called twice with identical arguments in the original code.
         * y = 44 is the CE GridY_Setter value (8008F88C/8008F8D4/8008F95C). */
        IconGroup_SetPosition(&g_SelectIconGroup.origin, (short)IconGroup_OriginX_VS, 44);
        IconGroup_SetPosition(&g_SelectIconGroup.origin, (short)IconGroup_OriginX_VS, 44);
    } else {                                             /* 1P-style layouts */
        g_PanelSlot[g_ActiveSide].x = PanelSlot_X_BySide[g_ActiveSide * 2];
        g_PanelSlot[g_ActiveSide].y = 0;
        other = g_ActiveSide ^ 1;
        g_PanelSlot[other].x = -152;                     /* off-screen left  */
        if (other == 1)
            g_PanelSlot[1].x = 512;                      /* off-screen right */
        g_PanelSlot[other].y = 0;
        IconGroup_SetPosition(&g_SelectIconGroup.origin,
                              (short)IconGroup_OriginX_1P[g_ActiveSide], 44);
    }
    g_SelectScreen.state = SELECT_STATE_SETUP_CURSORS;
    g_GlobalState = 13;
}

/* ------------------------------------------------------------------------ */
/* 8008F9B0  CharacterSelect_Update                     Confirmed           */
/* Checked: raw/linked 8008F9B0.                                             */
void CharacterSelect_Update(void)
{
    int side;

    Frame_Begin();
    Sound_UpdateVoiceSlots();
    g_SelectFrameCounter += g_FrameStep;
    Xa_Update(0);

    if (((PAD_PRESSED(0) & PAD_TRIANGLE) && g_SelectCursor[0].state == CURSOR_CHOOSING) ||
        ((PAD_PRESSED(1) & PAD_TRIANGLE) && g_SelectCursor[1].state == CURSOR_CHOOSING) ||
        g_XaTrackPlaying == -1) {
        /* Back out of the screen (or the select music ended). */
        if (!g_SelectScreen.exiting && !g_ChallengerFlag) {
            Xa_RequestFade(15);
            g_SelectScreen.exiting = 1;
            g_SelectScreen.fade_timer = 0;
            g_SelectScreen.exit_state = 6;
            g_SelectScreen.exit_mode = 4;
        }
        /* Challenger match and the music ended: force any choosing player to decide. */
        if (g_XaTrackPlaying == -1 && g_ChallengerFlag) {
            for (side = 0; side < 2; side++) {
                SelectCursor *c = &g_SelectCursor[side];
                if (c->state == CURSOR_CHOOSING) {
                    Sfx_Play(0x201, -1, -1, -1);
                    c->command_mode = 0;
                    c->costume = 0;
                    c->anim_timer = 0;
                    c->state = CURSOR_DECIDED;
                    g_SelectScreen.decide_time[side] = g_SelectFrameCounter;
                }
            }
        }
    }
    ScreenFade_UpdateExit(33, (s8)g_SelectScreen.exit_mode, g_SelectScreen.exit_state);
    SelectStateHandlers[g_SelectScreen.state]();
}

/* ------------------------------------------------------------------------ */
/* 8008FBA8  ScreenFade_UpdateExit                      Confirmed           */
/* Checked: raw/linked 8008FBA8. Tile semi mode 3 -> GPU mode 2 (subtractive,
 * Likely), i.e. a fade to black.                                            */
int ScreenFade_UpdateExit(int next_global_state, s8 exit_mode, int exit_state)
{
    int v;

    if (g_SelectScreen.exiting) {
        g_SelectScreen.fade_timer++;
        if (g_SelectScreen.fade_timer < 16) {
            v = (g_SelectScreen.fade_timer & 15) << 4;
            Tile_Draw(v, v, v, 0, 0, 512, 240, 3, g_OrderingTableTop);
        } else {
            Tile_Draw(255, 255, 255, 0, 0, 512, 240, 3, g_OrderingTableTop);
            if (g_SelectScreen.fade_timer > 0x12) {
                g_GlobalState = next_global_state;       /* 33: overlay transition */
                g_NextState = exit_state;
                g_NextOverlayMode = exit_mode;
                Sound_SetMixLevel(0, 0);
                Sound_CloseBanksFrom(g_SelectScreen.sound_handle);
                Frame_ResetGraphics();
            }
        }
    }
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 8008FCE4  SelectState_Setup (state 0)                Confirmed           */
int SelectState_Setup(void)
{
    SelectCursors_Setup();
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 8008FD04  SelectCursors_Setup                        Confirmed           */
/* Checked: raw/linked 8008FD04. Also called at the end of the challenger slide. */
int SelectCursors_Setup(void)
{
    int active = g_ActiveSide, other = g_ActiveSide ^ 1;
    SelectIconGroup *group = &g_SelectIconGroup;

    g_SelectScreen.state = SELECT_STATE_CHOOSING;

    if (g_GameType == 2) {
        if (!g_ChallengerFlag) {
            /* Normal VS: both players choose, starting on their last characters. */
            CharacterCursor_Init(&g_SelectCursor[0], g_PlayerCharacter[0], group, 0, CURSOR_CHOOSING, 99, &g_PanelSlot[0]);
            CharacterCursor_Init(&g_SelectCursor[1], g_PlayerCharacter[1], group, 1, CURSOR_CHOOSING, 99, &g_PanelSlot[1]);
            CharacterCursor_Init(&g_SelectCursor[2], Stage_RingSlotById[g_StageId], group, active, CURSOR_INACTIVE, 99, &g_PanelSlot[2]);
        } else {
            /* Challenger: the incumbent keeps its decided character, costume, mode. */
            CharacterCursor_Init(&g_SelectCursor[active], g_PlayerCharacter[active], group, active, CURSOR_DECIDED, 0, &g_PanelSlot[active]);
            g_SelectScreen.decide_time[active] = 0;
            g_SelectCursor[active].costume = g_PlayerCostume[active];
            g_SelectCursor[active].command_mode = g_PlayerCommandMode[active];
            /* Newcomer starts on object (other*2): Heat for P1, Comet for P2. */
            CharacterCursor_Init(&g_SelectCursor[other], other * 2, group, other, CURSOR_CHOOSING, 99, &g_PanelSlot[other]);
            /* 9999 is truncated to a signed byte: index 0x0F. */
            CharacterCursor_Init(&g_SelectCursor[2], (s8)9999, group, active, CURSOR_INACTIVE, 99, &g_PanelSlot[2]);
        }
        if (g_StageRandom)
            g_SelectCursor[2].index = 14;                /* RANDOM ring slot */
        Portrait_Upload(&g_SelectCursor[0]);
        Portrait_Upload(&g_SelectCursor[1]);
    } else {
        CharacterCursor_Init(&g_SelectCursor[active], g_PlayerCharacter[active], group, active, CURSOR_CHOOSING, 99, &g_PanelSlot[active]);
        CharacterCursor_Init(&g_SelectCursor[other], g_PlayerCharacter[other], group, other, CURSOR_INACTIVE, 99, &g_PanelSlot[other]);
        CharacterCursor_Init(&g_SelectCursor[2], Stage_RingSlotById[g_StageId], group, active, CURSOR_INACTIVE, 99, &g_PanelSlot[2]);
        if (g_StageRandom)
            g_SelectCursor[2].index = 14;
        Portrait_Upload(&g_SelectCursor[0]);
        Portrait_Upload(&g_SelectCursor[1]);
        Profile_FormatText(g_SelectCursor[active].index);
    }
    Sound_SetMixLevel(0x28, 0x28);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800900D4  SelectState_Choosing (state 1)             Confirmed           */
/* Checked: raw/linked 800900D4.                                             */
int SelectState_Choosing(void)
{
    int side, other;

    IconGrid_ClearCursorBits(&g_SelectIconGroup);
    /* Order matters: command-mode cursors first, then choosing cursors. */
    for (side = 0; side < 2; side++)
        if (g_SelectCursor[side].state == CURSOR_COMMAND_MODE) {
            CommandMode_Input(&g_SelectCursor[side]);
            Cursor_MarkIcon(&g_SelectCursor[side]);
        }
    for (side = 0; side < 2; side++)
        if (g_SelectCursor[side].state == CURSOR_CHOOSING) {
            CharacterCursor_Input(&g_SelectCursor[side]);
            Cursor_MarkIcon(&g_SelectCursor[side]);
        }
    for (side = 0; side < 2; side++) {
        SelectCursor *c = &g_SelectCursor[side];
        if (c->state == CURSOR_INACTIVE)
            continue;
        PlayerPanel_Draw(c);
        /* Triangle steps back from command mode, or from "decided" (not in a
         * challenger match), to choosing. */
        if ((PAD_PRESSED(side) & PAD_TRIANGLE) &&
            ((c->state == CURSOR_DECIDED && !g_ChallengerFlag) || c->state == CURSOR_COMMAND_MODE)) {
            c->state = CURSOR_CHOOSING;
            c->command_mode = 0;   /* byte at +0x1F; in the raw output as uRam80096f1b/f3b */
            Portrait_Upload(c);
        }
    }
    IconGrid_Draw(&g_SelectIconGroup);

    other = g_ActiveSide ^ 1;
    if (g_GameType != 2 && g_SelectCursor[other].state == CURSOR_INACTIVE) {
        Profile_Draw();
        /* Start on the idle pad in normal 1P: "here comes a new challenger". */
        if (g_GameType == 1 && (PAD_PRESSED(other) & PAD_START)) {
            g_SelectCursor[other].group = &g_SelectIconGroup;
            Challenger_Begin();
        }
    }
    PanelBackground_Draw();
    Heading_Draw(0, 0, 1);
    CharacterSelect_TryCommit();
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80090500  SelectState_IconsFlyOut (state 2)          Confirmed           */
int SelectState_IconsFlyOut(void)
{
    int i, scale;

    g_SelectIconGroup.origin.y += 10;
    for (i = 0; i < 24; i++) {                 /* icons fall with gravity */
        SelectMotion *m = &g_SelectIconGroup.icon[i].pos;
        m->vy += 1;
        m->x += m->vx;
        m->y += m->vy;
    }
    Motion_EaseToward(&g_PanelSlot[2].x, &g_PanelSlot[2].home_x);
    g_SelectScreen.timer++;
    Heading_Draw(0, (short)(g_SelectScreen.timer * -2), 1);
    PanelBackground_Draw();
    StagePanel_DrawPreview(&g_PanelSlot[2]);
    IconGrid_Draw(&g_SelectIconGroup);
    if (g_GameType == 2) {
        PlayerPanel_Draw(&g_SelectCursor[0]);
        PlayerPanel_Draw(&g_SelectCursor[1]);
        scale = (g_SelectScreen.timer + 1) * 0x100;
        CenterEmblem_Draw(scale, scale & 0xF00);        /* grows and spins */
    }
    if (g_GameType == 3) {
        PlayerPanel_Draw(&g_SelectCursor[g_ActiveSide]);
        Profile_Draw();
    }
    if (g_SelectScreen.timer > 16)
        SelectState_EnterStageSelect();
    return 1;
}

/* 80090670  SelectState_EnterStageSelect               Confirmed           */
int SelectState_EnterStageSelect(void)
{
    g_SelectScreen.state = SELECT_STATE_STAGE_SELECT;
    StagePreview_Upload(&g_SelectCursor[2]);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800906A0  SelectState_StageSelect (state 3)          Confirmed           */
int SelectState_StageSelect(void)
{
    int i;

    for (i = 0; i < 24; i++) {                 /* keep falling; stop below y=240 */
        SelectMotion *m = &g_SelectIconGroup.icon[i].pos;
        m->vy += 1;
        if (m->y > 240)
            m->vy = 0;
        m->x += m->vx;
        m->y += m->vy;
    }
    if (g_SelectCursor[2].state == CURSOR_CHOOSING) {
        StageCursor_Input(&g_SelectCursor[2]);
        if (PAD_PRESSED(g_ActiveSide) & PAD_TRIANGLE) {
            g_SelectScreen.stage_owner = g_ActiveSide;
            StageSelect_Cancel();
        }
        if ((PAD_PRESSED(g_ActiveSide ^ 1) & PAD_TRIANGLE) && g_GameType == 2) {
            g_SelectScreen.stage_owner = g_ActiveSide ^ 1;
            StageSelect_Cancel();
        }
    }
    IconGrid_Draw(&g_SelectIconGroup);
    StagePanel_DrawPreview(&g_PanelSlot[2]);
    StagePanel_DrawName(g_SelectCursor[2].stage_id);
    Heading_Draw(0, 0, 0);
    PanelBackground_Draw();
    if (g_GameType == 2) {
        PlayerPanel_Draw(&g_SelectCursor[0]);
        PlayerPanel_Draw(&g_SelectCursor[1]);
        CenterEmblem_Draw(0x1000, 0x1000);
    }
    if (g_GameType == 3) {
        PlayerPanel_Draw(&g_SelectCursor[g_ActiveSide]);
        Profile_Draw();
    }
    StageSelect_TryCommit();
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800908D0  SelectState_IconsReturn (state 4)          Confirmed           */
int SelectState_IconsReturn(void)
{
    int s;

    g_SelectIconGroup.origin.y -= 10;
    Motion_EaseToward(&g_PanelSlot[2].x, &g_PanelSlot[2].home_x);
    g_SelectScreen.timer++;
    /* The other VS player can also press Triangle: both return to choosing. */
    if ((PAD_PRESSED(g_SelectScreen.stage_owner ^ 1) & PAD_TRIANGLE) &&
        g_SelectScreen.stage_owner < 4 && g_GameType == 2)
        g_SelectScreen.stage_owner += 4;

    Heading_Draw(0, (short)(g_SelectScreen.timer * -2), 1);
    PanelBackground_Draw();
    StagePanel_DrawPreview(&g_PanelSlot[2]);
    IconGrid_Draw(&g_SelectIconGroup);
    if (g_GameType == 2) {
        PlayerPanel_Draw(&g_SelectCursor[0]);
        PlayerPanel_Draw(&g_SelectCursor[1]);
    }
    if (g_GameType == 3) {
        PlayerPanel_Draw(&g_SelectCursor[g_ActiveSide]);
        Profile_Draw();
    }
    if (g_SelectScreen.timer > 16) {
        s = g_SelectScreen.stage_owner & 3;
        CharacterCursor_Init(&g_SelectCursor[s], g_PlayerCharacter[g_SelectCursor[s].side], &g_SelectIconGroup,
                             g_SelectCursor[s].side, CURSOR_CHOOSING, 99, &g_PanelSlot[g_SelectCursor[s].side]);
        g_SelectCursor[s].command_mode = 0;
        if (g_SelectScreen.stage_owner > 3) {
            s ^= 1;
            CharacterCursor_Init(&g_SelectCursor[s], g_PlayerCharacter[g_SelectCursor[s].side], &g_SelectIconGroup,
                                 g_SelectCursor[s].side, CURSOR_CHOOSING, 99, &g_PanelSlot[g_SelectCursor[s].side]);
            g_SelectCursor[s].command_mode = 0;
        }
        g_SelectScreen.state = SELECT_STATE_CHOOSING;
    }
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80090B34  SelectState_BeginExit                      Confirmed           */
/* No direct caller remains. Reached by: CE_Select_StoreFixup_Range (800A211C)
 * -> j 80096E00 -> j 8002DA6C (main exe Frida costume rule) -> j here.      */
int SelectState_BeginExit(void)
{
    g_SelectScreen.state = SELECT_STATE_EXIT_FADE;
    g_SelectScreen.fade_timer = 0;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80090B50  SelectState_ExitFade (state 5)             Confirmed           */
/* Checked: raw/linked 80090B50; instructions 80090B50..80090C04 for the
 * branch structure (the CE detour is only on the game-type >= 3, != 4 path). */
int SelectState_ExitFade(void)
{
    int other;
    s16 next = 0x16;

    if (!g_SelectScreen.exiting) {
        Xa_RequestFade(15);
        g_SelectScreen.exiting = 1;
        g_SelectScreen.fade_timer = 0;
        if (g_CE_DebugRoute[0] == 2) {
            /* Both choices came from the native VS selector. The dispatcher
             * skips campaign CPU reassignment after normal flow init. */
            g_CE_DebugRoute[0]=3;g_ChallengerFlag=0;g_ActiveSide=0;
            g_GameType=1;
            g_SelectScreen.exit_state=14;g_SelectScreen.exit_mode=0;
        } else if (g_GameType == 2) {
            g_SelectScreen.exit_state = 0x12; g_SelectScreen.exit_mode = 0;
        } else if (g_GameType == 1) {
            g_SelectScreen.exit_state = 0x0E; g_SelectScreen.exit_mode = 0;
        } else if (g_GameType == 4) {                    /* Dance View */
            g_SelectScreen.exit_state = 0x18; g_SelectScreen.exit_mode = 1;
        } else {
            if (g_GameType >= 3) {
                /* Enabled C replaces the old jump-entry fragment. Marker 3
                 * persists for one debug match; the resident scene wrapper
                 * uses it for VS presentation, and FinishMatch clears it. */
                if (g_CE_DebugRoute[0] == 2) {
                    u8 marker = g_CE_DebugRoute[1] & 0x7f;
                    /* Added stages pick their own dancer: 13 Frida (route 19),
                     * 14 Hamm (route 20; main exe helpers at 800187B0/8004819C),
                     * 15 Pinky (route 21 = her native id), 16 Gas-O (route 22 = his native id),
                     * 17 Heat (BAG1) (route 23 = his native id, 2026-11-02),
                     * 18 Strike (BAG1) (route 24 = his native id, 2026-11-02). */
                    if ((u8)(marker - 13) < 6) marker += 6;   /* no switch table (CSWTCH) */
                    else if (marker >= 19) marker += 13;      /* stage 19 is roster character 32's, and so on */
                    g_CE_DebugRoute[0] = 3; /* active single debug match */
                    g_RouteTable[0] = marker;
                    g_RouteTable[17] = marker;
                    g_RouteTable[34] = marker;
                    g_RouteTable[51] = marker;
                    g_RouteNode = 0;
                    g_ChallengerFlag = 0;
                    g_GameType = 1; /* retain human-versus-CPU judgement */
                    next = 14;
                }
            }
            g_SelectScreen.exit_state = next; g_SelectScreen.exit_mode = 0;
        }
    }

    if (g_GameType == 2 && !g_ChallengerFlag) {
        IconGrid_Draw(&g_SelectIconGroup);
        PlayerPanel_Draw(&g_SelectCursor[0]);
        PlayerPanel_Draw(&g_SelectCursor[1]);
        StagePanel_DrawPreview(&g_PanelSlot[2]);
        StagePanel_DrawName(g_SelectCursor[2].stage_id);
        CenterEmblem_Draw(0x1000, 0x1000);
        Heading_Draw(0, 0, 0);
        PanelBackground_Draw();
        return 1;
    }
    PlayerPanel_Draw(&g_SelectCursor[g_ActiveSide]);
    IconGrid_Draw(&g_SelectIconGroup);
    PanelBackground_Draw();
    other = g_ActiveSide ^ 1;
    if (g_SelectCursor[other].state == CURSOR_DECIDED) {
        PlayerPanel_Draw(&g_SelectCursor[other]);
        return 1;
    }
    Profile_Draw();
    return 0;
}

/* ------------------------------------------------------------------------ */
/* 80090D1C  Challenger_Begin                           Likely (role)       */
int Challenger_Begin(void)
{
    int i;

    Sfx_Play(0x202, -1, -1, -1);
    g_ChallengerFlag = 1;
    g_SelectScreen.state = SELECT_STATE_CHALLENGER_SLIDE;
    g_SelectScreen.timer = 0;
    IconGrid_ClearCursorBits(&g_SelectIconGroup);

    g_SelectIconGroup.origin.home_y = 46;
    g_SelectIconGroup.origin.home_x = (s16)IconGroup_OriginX_VS;
    Motion_AccelToward(&g_SelectIconGroup.origin.x, &g_SelectIconGroup.origin.vx,
                       &g_SelectIconGroup.origin.home_x, 40, 0);
    for (i = 0; i < 24; i++) {
        SelectMotion *m = &g_SelectIconGroup.icon[i].pos;
        m->home_x = m->x;
        m->home_y = m->y;
        m->vx = (i & 1) ? (s16)((rand() & 15) + 8) : (s16)(-8 - (rand() & 15));
    }
    g_PanelSlot[0].home_y = 0;
    g_PanelSlot[1].home_y = 0;
    g_PanelSlot[0].home_x = PanelSlot_X_BySide[0];
    g_PanelSlot[1].home_x = PanelSlot_X_BySide[2];
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80090E6C  SelectState_Challenger (state 6)           Confirmed           */
int SelectState_Challenger(void)
{
    int i, active = g_ActiveSide, other = g_ActiveSide ^ 1;
    SelectMotion *o = &g_SelectIconGroup.origin;

    Motion_DecayVelocity(&o->vx);
    Motion_AccelToward(&o->x, &o->vx, &o->home_x, 2, 0);
    o->x += o->vx;
    o->y += o->vy;
    Motion_EaseToward(&o->x, &o->home_x);
    for (i = 0; i < 24; i++) {
        SelectMotion *m = &g_SelectIconGroup.icon[i].pos;
        Motion_DecayVelocity(&m->vx);
        Motion_AccelToward(&m->x, &m->vx, &m->home_x, 2, 0);
        m->x += m->vx;
        m->y += m->vy;
    }
    Motion_EaseToward(&g_PanelSlot[0].x, &g_PanelSlot[0].home_x);
    Motion_EaseToward(&g_PanelSlot[1].x, &g_PanelSlot[1].home_x);
    PlayerPanel_Draw(&g_SelectCursor[other]);
    PlayerPanel_Draw(&g_SelectCursor[active]);
    IconGrid_Draw(&g_SelectIconGroup);
    PanelBackground_Draw();

    g_SelectScreen.timer += g_FrameStep;
    if (g_SelectScreen.timer > 31) {
        g_PlayerCharacter[active] = g_SelectCursor[active].index;
        SelectCursors_Setup();
        g_SelectCursor[other].state = CURSOR_CHOOSING;
        for (i = 0; i < 24; i++)
            g_SelectIconGroup.icon[i].pos.x = g_SelectIconGroup.icon[i].pos.home_x;
        return 0;
    }
    return 1;
}
