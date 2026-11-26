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
    u8  profile;                /* row of the pool profile table, resolved at match reset (unused with a module) */
    u8  flight;                 /* Phase 2: strength in flight */
    u8  fx;                     /* Phase D (2026-11-21): 1 + side whose effect module owns this side's status, or 0
                                   (was flight_just, written and never read) */
    u8  kd_bars;
    u8  status;
    u8  status_level;
    u8  status_bars;
    u8  purify;
    u8  status_owner;
    u8  tint;                   /* 2026-11-22: frames (low 7 bits) of a defence's bar, no blue aura on the defender;
                                   bit 7 = the Counter's Rebel's Guard swirl. Was the Block's blue tint */
} CombatSide;
_Static_assert(sizeof(CombatSide) == 16, "CombatSide is 16 bytes");

extern CombatSide CE_Combat[2];

/* The rule byte (1 = CLASSIC) sits in the vacated VsNames slot next to the CPU LEVEL bytes (800527FC/FD) and
 * is addressed from 0x80052840 for the same reason (tools/options_menus/cpu_level.c): a lui/lo pair aimed
 * inside 800527F4..8005283F would be retargeted to the relocated VsNames table by the relink. Inline for
 * leaf callers; Combat_Classic() is the shared call. */
static inline __attribute__((always_inline)) int combat_classic(void)
{
    u32 end;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return *(volatile u8 *)(end - 0x41) == 1;   /* 800527FF (800527FE until 2026-11-20: STAGE SKIP took it) */
}

int  Combat_Classic(void);           /* 1 when DEBUG COMBAT RULES is CLASSIC (exe byte 800527FF == 1) */
void Combat_Reset(void);             /* after Match_ResetState's per-side loop */
void Combat_ResetThenSelect(void);   /* Match_ResetState's call site 80099958: reset, then Command_SelectNext */
void Combat_Spend(int side, int intent);   /* D6d: pay a launch; intent 1 light, 2 heavy (Phase 2) */
int  Combat_Intent(int side, int human);    /* D6b: strength a Jammer launch asks for (1 or 2) */
int  Combat_Resolve(int side, int owner, int *result, int *bars);  /* D6c, Rebalance (7.2, 9); 0 = Reflect */
void Combat_EndBar(void);                   /* D6f: knockdown countdown */
void Combat_Tint(void);                     /* every frame, between the light update and the dancer draw */
int  Combat_Points(int side, int points, int cmd);  /* D6e: curse and siphon on an award (plan 8.4) */
int  Combat_Gravity(int side);              /* 0, or the Gravity level showing on this side's command row */
void Combat_Row(int side, const u16 *seq, u32 *icons);  /* every frame after the side's row is drawn: the row hook */
int  Combat_Pick(int side, int id);         /* Command_SelectNext: the command to offer (a transformation's pick) */
int  Combat_CpuLaunch(int side);            /* plan 7.3: launch chance in 32 for a CPU side */

/* statuses (plan 6); drain and copy: Phase D group 1, 2026-11-20; trap: P4 group A, transform: group B, 2026-11-22. Their code is in the effect modules
 * (combat_fx.h); the pool reads only CB_GRAVITY (the command row and the pad judge) */
enum { CB_SIPHON = 1, CB_CURSE, CB_GRAVITY, CB_DRAIN, CB_COPY, CB_TRAP, CB_TRANSFORM, CB_INTERFERE };

/* Phase 2 outcome of an incoming attack (plan 7.2, 9.1, 9.5) */
enum { CB_HIT = 1, CB_BLOCK, CB_DODGE, CB_COUNTER, CB_REFLECT, CB_WHIFF, CB_GUARD_BREAK };
#define CB_STAGGER_CLIP 0x7C                /* 0-turn hit: the victim's one-foot stagger (user pick 2026-11-18) */
void Combat_OnAward(int side, int cmd);  /* D6e: meter for a completed command */
void Groove_Latch(int matched);                /* combat.c: the draw prize, retail or REBALANCE (2026-11-25) */
int  Groove_OddsP1(int lamps1, int lamps2);    /* combat.c: P1's chance of the draw in 256 (2026-11-25) */
extern u8 CE_LevelUp[2];                       /* combat.c: a level rose, restart the chain (2026-11-25) */
extern u8 CE_Pierced[2];                       /* combat.c: the last attack pierced the defence (2026-11-25) */
int  Combat_GainQ8(int side, int base);  /* base meter points -> Q8 gain with rate, comeback, section */
#endif
