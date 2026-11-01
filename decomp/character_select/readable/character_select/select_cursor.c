/*
 * select_cursor.c -- player cursors: init, movement, confirm, command mode,
 * the mirror-costume rule and the final commit of both players' choices.
 * Component: Character Select.
 *
 * MANUALLY MAINTAINED readable representation (see select_flow.c header).
 */
#include "../bag2_select_externals.h"

extern int MirrorGroupByObject[18];           /* 80096AA8 */
extern u16 CursorDirectionMasks[8];           /* 80096AF0 */
extern s8  CE_Picker_StageIdentity[14];       /* 800A8840, stage picker (entry 43) */

/* ------------------------------------------------------------------------ */
/* 80092228  CharacterCursor_Init                       Confirmed           */
int CharacterCursor_Init(SelectCursor *c, s8 index, SelectIconGroup *group, s8 side,
                         s8 state, s8 anim_timer, SelectMotion *panel)
{
    int k;

    c->index = index;
    c->group = group;
    c->side = side;
    c->state = state;
    c->panel = panel;
    c->anim_timer = anim_timer;
    for (k = 0; k < 8; k++) {
        c->repeat_timer[k] = 0;
        c->repeat_step[k] = 1;
    }
    /* Not touched: prev_index, costume, stage_id, command_mode. */
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80091C4C  CharacterCursor_Input                      Confirmed           */
/* Checked: raw/linked 80091C4C, raw/studio 80091C4C.                        */
int CharacterCursor_Input(SelectCursor *c)
{
    int side = c->side, k, target = 0, confirm = 0, choice = 0;
    u16 pressed = PAD_PRESSED(side), held = PAD_HELD(side);
    SelectIcon *icon, *up, *down;
    s8 cand[8];

    if (pressed & PAD_CROSS) {
        confirm = 1;
        choice = 1;                                   /* costume 0 ...          */
        if ((held & PAD_SELECT) || (held & PAD_START))
            choice = 2;                               /* ... or 1 with Select/Start held */
    }
    if (pressed & PAD_CIRCLE) {
        confirm = 1;
        choice = 2;                                   /* costume 1 */
    }

    if (confirm) {
        if (g_SelectScreen.selectable_mask & (1u << c->index)) {
            Sfx_Play(0x201, -1, -1, -1);
            if (g_GameType == 4)
                c->command_mode = 0;
            c->costume = choice - 1;
            c->anim_timer = 0;
            g_SelectScreen.decide_time[side] = g_SelectFrameCounter;
            /* Retail: Dance View skips the command-mode step (inline test).
             * CE (re-decompiled 2026-11-01 from the current bytes): 80091D68 calls
             * CE_SelectConfirmState (Main 800240FC) with a1 = g_GameType, a2 = 4; it
             * also skips command mode while the CE debug launch marker 8002ED48 is 1
             * (set by the Options DEBUG rows other than STAGE SELECT, ce_pages.c). */
            c->state = (g_GameType == 4 || g_CE_DebugRoute[0] == 1) ? CURSOR_DECIDED : CURSOR_COMMAND_MODE;
        }
        return 1;
    }

    /* Eight candidates: own links, then the diagonal neighbours obtained
     * through the up/down neighbours' left/right links. If a link is 0 the
     * original still computes icon[-1] (it reads the 0xC-byte group header
     * bytes before icon[0]); those reads only matter when that diagonal is
     * pressed. */
    icon = &c->group->icon[c->index];
    up   = &c->group->icon[icon->link_up - 1];
    down = &c->group->icon[icon->link_down - 1];
    cand[0] = icon->link_up;   cand[1] = icon->link_down;
    cand[2] = icon->link_left; cand[3] = icon->link_right;
    cand[4] = up->link_right;  cand[5] = up->link_left;      /* Up+Right, Up+Left     */
    cand[6] = down->link_right; cand[7] = down->link_left;   /* Down+Right, Down+Left */

    /* New presses: the LAST matching mask wins, so diagonals override. */
    for (k = 0; k < 8; k++)
        if ((pressed & CursorDirectionMasks[k]) == CursorDirectionMasks[k])
            target = cand[k];
    if ((pressed & PAD_UP) && (pressed & PAD_DOWN))
        target = 0;
    if ((pressed & PAD_LEFT) && (pressed & PAD_RIGHT))
        target = 0;

    /* Auto-repeat per direction: step 1..3, fires when the timer passes 12. */
    for (k = 0; k < 8; k++) {
        if ((held & CursorDirectionMasks[k]) == CursorDirectionMasks[k]) {
            c->repeat_timer[k] += c->repeat_step[k];
            if ((s8)c->repeat_timer[k] > 12) {
                c->repeat_timer[k] = 0;
                if (++c->repeat_step[k] > 3)
                    c->repeat_step[k] = 3;
                if (held & CursorDirectionMasks[k])
                    target = cand[k];
            }
        } else {
            c->repeat_timer[k] = 0;
            c->repeat_step[k] = 1;
        }
    }

    /* Links are object id + 1. Locked objects are not enterable here; the grid
     * builder already made links skip over them where possible. */
    if (target != 0 && (g_SelectScreen.unlocked_mask & (1u << (target - 1)))) {
        s8 prev = c->index;
        c->anim_timer = 0;
        c->index = target - 1;
        c->prev_index = prev;
        Portrait_Upload(c);
        Profile_FormatText(g_SelectCursor[g_ActiveSide].index);
        Sfx_Play(0x200, -1, -1, -1);
        for (k = 0; k < 8; k++)
            c->repeat_timer[k] = 0;
    }
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80091A2C  CommandMode_Input                          Confirmed           */
/* Only repeat slot 0 is used here.                                          */
int CommandMode_Input(SelectCursor *c)
{
    int side = c->side, changed = 0;
    u16 pressed = PAD_PRESSED(side), held = PAD_HELD(side);

    if (pressed & PAD_UP) {
        c->command_mode = (c->command_mode == 0) ? 2 : c->command_mode - 1;
        changed = 1;
    }
    if (pressed & PAD_DOWN) {
        c->command_mode = (c->command_mode < 2) ? c->command_mode + 1 : 0;
        changed = 1;
    }
    if ((held & (PAD_UP | PAD_DOWN)) == 0) {
        c->repeat_timer[0] = 0;
        c->repeat_step[0] = 1;
    } else {
        c->repeat_timer[0] += c->repeat_step[0];
        if ((s8)c->repeat_timer[0] > 14) {
            c->repeat_timer[0] = 0;
            if (held & PAD_UP) {
                c->command_mode = (c->command_mode == 0) ? 2 : c->command_mode - 1;
                changed = 1;
            }
            if (held & PAD_DOWN) {
                c->command_mode = (c->command_mode < 2) ? c->command_mode + 1 : 0;
                changed = 1;
            }
        }
    }
    if (changed)
        Sfx_Play(0x200, -1, -1, -1);
    g_PlayerCommandMode[side] = c->command_mode;

    if ((pressed & PAD_CROSS) || (pressed & PAD_CIRCLE)) {
        Sfx_Play(0x201, -1, -1, -1);
        c->anim_timer = 0;
        c->state = CURSOR_DECIDED;
    }
    if (c->anim_timer > 8)
        CommandModeLabel_Draw(c, 0, 0, 0x80, 0x80);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80091998  Selection_ApplyMirrorCostume               Confirmed           */
/* MirrorGroupByObject has 18 entries; objects 18..23 read the following
 * words (CursorDirectionMasks, then retail name labels): 0x40001000,
 * 0x20008000, 0x90003000, 0xC0006000, 0x1D8C5100, 0x00000001. QUIRK: object
 * 23 (a Heat test cell) therefore shares group 1 with Strike, so Strike vs
 * cell 23 with the same costume flips the later decider's costume.          */
int Selection_ApplyMirrorCostume(void)
{
    /* "earlier" = side that confirmed first (decide_time is a frame count). */
    int later   = (g_SelectScreen.decide_time[0] < g_SelectScreen.decide_time[1]) ? 1 : 0;
    int earlier = later ^ 1;
    SelectCursor *e = &g_SelectCursor[earlier], *l = &g_SelectCursor[later];
    int ei=e->index, li=l->index;
    /* Added objects have their own visual identities, never out-of-bounds
     * words from the native 18-entry table. Burger Dog currently aliases Hamm. */
    int eg=ei<18?MirrorGroupByObject[ei]:ei;
    int lg=li<18?MirrorGroupByObject[li]:li;
    if (ei==22) eg=19;
    if (li==22) lg=19;

    if (e->costume == l->costume && e->state == CURSOR_DECIDED &&
        eg == lg)
        l->costume ^= 1;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800917EC  CharacterSelect_TryCommit                  Confirmed           */
/* Checked: raw/linked 800917EC; instructions 800918F0..80091994.            */
int CharacterSelect_TryCommit(void)
{
    SelectCursor *p1 = &g_SelectCursor[0], *p2 = &g_SelectCursor[1];

    if (p1->state == CURSOR_CHOOSING || p2->state == CURSOR_CHOOSING || p1->state == CURSOR_COMMAND_MODE)
        return 0;
    if (p2->state == CURSOR_COMMAND_MODE)
        return 0;
    if (p1->anim_timer < 8 || p2->anim_timer < 8)
        return 0;

    if ((g_GameType != 2 || g_ChallengerFlag) && g_GameType != 3) {
        /* 1P / challenger: go straight to the match. */
        Selection_ApplyMirrorCostume();
        g_PlayerCharacter[0] = p1->index;
        g_PlayerCostume[0]   = p1->costume;
        g_PlayerCharacter[1] = p2->index;
        g_PlayerCostume[1]   = p2->costume;
        /* First opponent's stage: route marker -> stage id (main exe, CE base). */
        g_StageId = (s16)CE_StageForRouteOpponent(g_RouteTable[g_RouteIndex * 17 + g_RouteNode]);
        if (g_ChallengerFlag)
            g_GameType = 2;
        /* CE (80091974): object >= 19 -> Heat; then 80096E00 -> main exe
         * 8002DA6C: object 18 -> character 0 with costume (c & 1) | 2 (Frida);
         * then j SelectState_BeginExit. */
        CE_Select_StoreFixup_Range();
        return 1;
    }

    /* VS (and game type 3): store choices, then stage select. The mirror rule
     * runs later in StageSelect_TryCommit. */
    g_PlayerCharacter[0] = p1->index;
    g_PlayerCostume[0]   = p1->costume;
    g_PlayerCharacter[1] = p2->index;
    g_PlayerCostume[1]   = p2->costume;
    Sfx_Play(0x202, -1, -1, -1);
    StageSelect_Open();
    return 0;
}

/* ------------------------------------------------------------------------ */
/* 80091700  StageSelect_TryCommit                      Confirmed           */
int StageSelect_TryCommit(void)
{
    SelectCursor *st = &g_SelectCursor[2];

    if (st->state != CURSOR_DECIDED || st->anim_timer <= 7)
        return 0;
    Selection_ApplyMirrorCostume();
    g_PlayerCharacter[0] = g_SelectCursor[0].index;
    g_PlayerCostume[0]   = g_SelectCursor[0].costume;
    g_PlayerCharacter[1] = g_SelectCursor[1].index;
    g_PlayerCostume[1]   = g_SelectCursor[1].costume;
    if (g_ChallengerFlag)
        g_GameType = 2;
    /* CE (Ghidra edit 80091790): table moved from retail 0x80096A94 to the
     * stage picker's 0x800A8840 (identity 0..12; 13 -> 0, the Frida stage is
     * then routed through g_CE_DebugRoute[1]). */
    g_StageId = CE_Picker_StageIdentity[st->stage_id];
    g_StageRandom = (st->index == 12);
    /* CE (Ghidra edit 800917D0): picker finalize 800A8090 records
     * g_CE_DebugRoute[1] = stage_id | 0x80, then runs the CE store fix-up
     * chain ending in SelectState_BeginExit. Retail called 80090B34 directly. */
    CE_Picker_Finalize();
    return 1;
}
