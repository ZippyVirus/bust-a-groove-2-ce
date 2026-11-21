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
/* CE base table (main exe): stage id for the secret route markers, indexed by
 * marker - 12 (80052E14; tools/native_tables.py EXCLUDE). An explicit lui/addiu
 * pair: GCC would otherwise fold the -12 into the base, an address the relink
 * attributes to CharOverlay_HandlerB. Markers >= 128 read past it, unchecked,
 * exactly like the original fragment. */
#define g_CE_StageBySecretMarker ({ const u8 *p_; __asm__("lui %0, 0x8005; addiu %0, %0, 0x2E14" : "=r"(p_)); p_; })

/* ---- NEW CE C (2026-11-04): reconstructions of CE assembly fragments ------
 * These replace, for the compiled callers only, CE code that the select
 * screen used to reach through non-ABI jumps. They are CE additions, not
 * retail code. The fragments themselves stay in place for their other users
 * (the VS stage commit's CE_Picker_Finalize chain).                         */

/* Main 800240FC CE_SelectConfirmState (a1 = g_GameType, a2 = 4): decided at
 * once in Dance View or while the CE debug-launch marker 8002ED48 is 1
 * (Options DEBUG rows other than STAGE SELECT), otherwise command mode.     */
static int select_confirm_state(void)
{
    return (g_GameType == 4 || g_CE_DebugRoute[0] == 1) ? CURSOR_DECIDED : CURSOR_COMMAND_MODE;
}

/* Main 800187CC CE_StageForRouteOpponent (result returned in a0, not v0):
 * markers 19..127 -> stage 0 (added stages are bound later by marker);
 * markers 0..11 -> themselves; otherwise the CE base table at 80052E08
 * (continuation 8002EF38). */
__attribute__((noinline)) static int select_stage_for_marker(u32 marker)
{
    if (marker - 19 < 109)
        return 0;
    if (marker < 12)
        return marker;
    return g_CE_StageBySecretMarker[marker - 12];
}

/* The commit identity chain, in its fragment order and per side:
 *   800A8B00 (CE Select Assets): object 22 -> 19 (Burger Dog is Hamm), then
 *            21 -> 22 (Gas-O), then 20 -> 21 (Pinky); continues j 8003FA1C;
 *   8003FA1C (Main): object 19 -> id 20 (Hamm);
 *   800A2124 (Select Extension): ids >= 23 (unsigned) -> 0 with costume 0;
 *   80096E00 -> 8002DA6C (Main, Frida_Select_PreserveCostume): object 18 ->
 *            id 19 (Frida);
 * and finally j SelectState_BeginExit. Each step finishes P1 before P2.
 * Until 2026-11-18 Hamm was id 0 with costume (c & 1) | 4 and Frida id 0 with
 * (c & 1) | 2 (Heat's unused costumes); since then they have their own ids and
 * keep the costume the select stored (NEW CE, tools/frida_hamm_ids.py rewrites
 * the two Main fragments the VS path runs the same way). */
__attribute__((noinline)) static void select_commit_identity(void)
{
    s32 *id = g_PlayerCharacter;
    u8 *costume = g_PlayerCostume;
    int side;

    /* The sides are independent, so applying every rule to P1 and then to P2
     * leaves the same result as the fragments' rule-by-rule order. */
    for (side = 0; side < 2; side++, id++, costume++) {
        s32 v = *id;
        if (v == 22) v = 19;
        if (v == 21) v = 22;
        if (v == 20) v = 21;
        if (v == 19) v = 20;                         /* Hamm, NEW CE 2026-11-18 */
        if ((u32)v >= 23) { v = 0; *costume = 0; }
        if (v == 18) v = 19;                         /* Frida, NEW CE 2026-11-18 */
        *id = v;
    }
}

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
/* ENABLED C (in place, 2026-11-04). Retail-original except the CE confirm
 * state call (80091D68..80091D70). Checked against all 270 instructions:
 * Cross with Select (0x100) or Start (0x800) held, or Circle, confirms; the
 * selectable test uses the s8 index; decide_time takes g_SelectFrameCounter;
 * candidates are the cell's four links (lbu) and the up/down neighbours'
 * right/left links (indexing icon[link-1] even when a link is 0, as the
 * original does); masks at 80096AF0 (u16) are tested as (pad & m) == m with
 * the last match winning; opposing directions cancel; auto-repeat adds the
 * step byte to the timer byte, fires when (s8)timer > 12, then steps 1..3 and
 * fires only if (held & mask) != 0; a move needs the unlocked bit.         */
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
             * CE (Studio edit 80091D68..80091D70, adopted): calls
             * CE_SelectConfirmState (Main 800240FC), here inlined as
             * select_confirm_state(); it also skips command mode while the CE
             * debug launch marker 8002ED48 is 1. */
            c->state = select_confirm_state();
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
/* ENABLED C (in place, 2026-11-04). Retail-original (136 instructions equal
 * retail). Only repeat slot 0 is used here; its step is never incremented,
 * so a held Up/Down repeats every 15 frames. Modes wrap 0..2 (s8 compares).
 * The mode is copied to g_PlayerCommandMode[side] every frame; Cross or
 * Circle decides; the label draws once anim_timer > 8.                     */
/* Up then Down, each wrapping 0..2 (s8 compares). Returns non-zero if either
 * was in `buttons`. The original repeats this sequence inline twice. */
__attribute__((noinline)) static int command_mode_step(SelectCursor *c, u16 buttons)
{
    if (buttons & PAD_UP)
        c->command_mode = (c->command_mode == 0) ? 2 : c->command_mode - 1;
    if (buttons & PAD_DOWN)
        c->command_mode = (c->command_mode < 2) ? c->command_mode + 1 : 0;
    return buttons & (PAD_UP | PAD_DOWN);
}

int CommandMode_Input(SelectCursor *c)
{
    int side = c->side, changed;
    u16 pressed = PAD_PRESSED(side), held = PAD_HELD(side);

    changed = command_mode_step(c, pressed);
    if ((held & (PAD_UP | PAD_DOWN)) == 0) {
        c->repeat_timer[0] = 0;
        c->repeat_step[0] = 1;
    } else {
        c->repeat_timer[0] += c->repeat_step[0];
        if ((s8)c->repeat_timer[0] > 14) {
            c->repeat_timer[0] = 0;
            changed |= command_mode_step(c, held);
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
     * words from the native 18-entry table. Cell 22 (Burger Dog) stays in Hamm's group 19 even
     * with his own port identity (2026-11-05): the two look alike, so the later decider's costume
     * still flips. An identity test does not fit: 0xEC of the 0x100 reservation are used, and the
     * package read alone is about 0x44 (notes/integrate_candidate_20261105/HANDOFF.md). */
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
/* ENABLED C (in place, 2026-11-04). Retail-original except three CE-base
 * words (80091954 jal 800187CC, 80091964, 80091974 jal 800A211C), whose
 * effects are reconstructed above as NEW CE C. Checked against all 107
 * instructions: states and anim_timers are s8; the VS path (game type 2
 * without a challenger, or 3) stores both choices, plays 0x202 and opens
 * stage select (still original code) and returns 0.                        */
/* Both commit paths store P1's and P2's object index (s8, as a word) and costume. */
__attribute__((noinline)) static void select_store_choices(void)
{
    g_PlayerCharacter[0] = g_SelectCursor[0].index;
    g_PlayerCostume[0]   = g_SelectCursor[0].costume;
    g_PlayerCharacter[1] = g_SelectCursor[1].index;
    g_PlayerCostume[1]   = g_SelectCursor[1].costume;
}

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
        select_store_choices();
        /* First opponent's stage: route marker -> stage id. Retail stored the
         * route byte itself, sign-extended (sll/sra 24 at 80091954/64); the CE
         * base calls 800187CC there (result in a0). The route index is read as
         * s8 (lb), the node as u8 (lbu). */
        g_StageId = (s16)select_stage_for_marker(g_RouteTable[(s8)g_RouteIndex * 17 + g_RouteNode]);
        if (g_ChallengerFlag)
            g_GameType = 2;
        /* CE (jal 800A211C): the identity chain, then SelectState_BeginExit,
         * whose jr ra returned here with v0 = 1. */
        select_commit_identity();
        SelectState_BeginExit();
        return 1;
    }

    /* VS (and game type 3): store choices, then stage select. The mirror rule
     * runs later in StageSelect_TryCommit. */
    select_store_choices();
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
