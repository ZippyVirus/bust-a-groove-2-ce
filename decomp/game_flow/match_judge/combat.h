/* combat.h -- NEW CE (combat rebalance, plan sections 4 and 5): the shared attack meter.
 *
 * MatchSide stays authoritative for everything other code reads (attack_stock, attack_state, ...);
 * attack_stock is derived from the meter after every change. All values come from
 * tools/combat/combat_tuning.json through the generated combat_tuning.h.
 */
#ifndef COMBAT_H
#define COMBAT_H
#include "../readable/bag2_game_flow_types.h"
#include "combat_tuning.h"

typedef struct CombatSide {     /* 16 bytes per side, in the compiled unit's data */
    u16 meter;                  /* Q8 meter points, 0..CB_CAPACITY_Q8; CB_CIRCLE_Q8 = one circle */
    u16 progress;               /* Phase 3: groove points */
    u16 status_budget;          /* Phase 2: points the active status may still move */
    u8  profile;                /* row of the profile table, resolved at match reset */
    u8  flight;                 /* Phase 2: strength in flight */
    u8  flight_just;
    u8  kd_bars;
    u8  status;
    u8  status_level;
    u8  status_bars;
    u8  purify;
    u8  status_owner;
    u8  hud;                    /* reserved for the meter HUD */
} CombatSide;
_Static_assert(sizeof(CombatSide) == 16, "CombatSide is 16 bytes");

extern CombatSide CE_Combat[2];

int  Combat_Classic(void);           /* 1 when DEBUG COMBAT RULES is CLASSIC (exe byte 800527FE == 1) */
void Combat_Reset(void);             /* after Match_ResetState's per-side loop */
void Combat_ResetThenSelect(void);   /* Match_ResetState's call site 80099958: reset, then Command_SelectNext */
void Combat_Spend(int side);         /* D6d: a light launch pays one circle */
void Combat_OnAward(int side, int cmd);  /* D6e: meter for a completed command */
int  Combat_GainQ8(int side, int base);  /* base meter points -> Q8 gain with rate, comeback, section */
#endif
