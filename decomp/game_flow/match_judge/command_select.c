/* command_select.c -- Command_SelectNext (Game Flow 0x80099280..0x80099747) as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18), from decomp/game_flow/readable/game_flow/
 * match_end_vs_practice.c and every instruction of the current Studio bytes (no CE edits in the
 * range). Checked by tools/test_match_judge_decomp.py (CommandSelectDifferential). Rebuilt for space
 * (notes/combat_rebalance_20261117/SPACE.md) and for Phase 4's second solo route.
 *
 * Picks the next offered command per side: none while sitting out or between sections; in a "both"
 * section the level's chain start or the pair-table successor of the last result; in the side's own
 * turn a forced successor or a special from the band of candidates; then looks up its button
 * sequence and opens the next input window.
 */
#include "match_bss.h"

/* Game Flow: one data area viewed through two windows (pair table by last_result*2 + column,
 * forced own-turn successor by last_result). */
extern const u8 Cmd_TurnTables[];        /* @0x8009EC98 */
#define PAIR(r, col)   Cmd_TurnTables[(r) * 2 + (col)]
#define FORCED(r)      Cmd_TurnTables[0x8009ECBE - 0x8009EC98 + (r)]
/* Main executable: chain starts by level and the three special bands (one table, several windows). */
extern const u8 g_CmdByLevel[];          /* @0x8004ED8C */
/* Command sequences [character][mode][side] (the relink moves both tables; tools/native_tables.py). */
extern const u16 **const g_CommandTableShort[]; /* @0x8004EDCC */
extern const u16 **const g_CommandTableLong[];  /* @0x8004F00C */
extern void PadJudge_OpenWindow(int delay);      /* exe 80011700 */
extern int  Combat_Pick(int side, int id);       /* combat.c, NEW CE (P4 group B) */
extern u8   CE_LevelUp[2];                       /* combat.c, NEW CE 2026-11-25: a level rose */

/* First free candidate of a band: start at k, step down over used slots, keep k if all are used.
 * Indexes are not clamped (as the original). */
static int band_pick(const u8 *used, int last, int k)
{
    int j = k;
    while (j >= 0 && used[last - j] != 0) j--;
    return last - (j < 0 ? k : j);
}

void Command_SelectNext(void)
{
    MATCH_BSS;
    int measure = g_SectionBeatsLeft, side;

    for (side = 0; side < 2; side++) {
        MatchSide *p = &g_MatchSide[side];
        int r = p->last_result, id;
        const u16 *masks;
        int n;

        if (g_GameType == 3 && side != g_ActiveSide)
            continue;                              /* Practice: the active side only */
        if (p->sitout_bars != 0)
            id = 0;
        else if ((measure < 4 || g_SectionTurn == 0) && g_CommandsStarted != 0)
            id = 0;
        else if (g_SectionTurn == 3) {             /* both sides dance */
            /* NEW CE 2026-11-25 (user: higher-level commands "still dont appear very often"; a level-up restarts the
             * chain): the level is read only at a chain start, so a clean chain kept a side on its first level's
             * commands; a REBALANCE level-up (CE_LevelUp, Tier_Update / Groove_Prize) now starts the next shared
             * command from the new level. Never set under CLASSIC.
             * 2026-11-27 (user: "Start a fresh chain"): that restart skipped the rest bar that ends a route and resets
             * the streak, so two routes made one chain past 8 (FREEZE every bar, effect ids retail never used); the
             * new level's route now starts a fresh chain, as every retail route does. */
            int up = CE_LevelUp[side];
            if (up)
                p->streak = 0;
            id = (r == 0 || r > 42 || up) ? g_CmdByLevel[p->level] : PAIR(r, p->last_perfect ^ 1);
            CE_LevelUp[side] = 0;
        }
        else if (side + 1 == g_SectionTurn) {      /* this side's own turn */
            id = 0;
            if (r != 0 && r <= 80)
                id = FORCED(r);
            if (id == 0) {
                int lv = p->level;
                /* band by beats left: 6..9 -> b, 14..17 -> c, otherwise a (8004ED94/9C/A4) */
                if (measure >= 6 && measure < 10)
                    id = g_CmdByLevel[16 + band_pick(p->special_used_b, 5, lv * 5 / 4)];
                else if (measure >= 14 && measure < 18)
                    id = g_CmdByLevel[24 + band_pick(p->special_used_c, 3, lv * 3 / 4)];
                else
                    id = g_CmdByLevel[8 + band_pick(p->special_used_a, 2, lv >> 1)];
            }
        } else
            id = 0;
        p->command_id = Combat_Pick(side, id);    /* NEW CE (P4 group B): a command transformation's pick */

        p->prev_first_mask = p->first_mask;
        {
            int row = side + g_PlayerCommandMode[side] * 2 + g_Actors[side].actor[4] * 8;
            masks = (u16)p->command_id < 50 ? g_CommandTableShort[row][p->command_id]
                                            : g_CommandTableLong[row][p->command_id - 50];
        }
        p->first_mask = masks[0];
        for (n = 0; masks[n] != 0; n++) ;
        p->command_len = n;
        p->cpu_variant = 0;
    }
    PadJudge_OpenWindow(g_InputWindowDelay);
}
