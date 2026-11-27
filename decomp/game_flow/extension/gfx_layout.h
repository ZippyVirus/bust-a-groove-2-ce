/* gfx_layout.h -- NEW CE (2026-11-23, EXPERIMENTAL): RAM layout of the Game Flow Extension.
 *
 * Single source of truth for the C side; tools/game_flow_extension.py reads the same values from this file
 * (keep the #define lines simple: NAME 0xVALUEu). Evidence and measurements: notes/code_space_20261123/HANDOFF.md.
 *
 * High RAM during Game Flow (measured on image combat-rebalance-n, 2026-11-23):
 *   ~801EA290 .. ~801FFEC0  draw work areas on the stack (Stage_DrawNodeList and the dancer / character-overlay
 *                           drawers, 0x15060-0x15068 frames). Their lit-colour tables start at 801F6148..801F6268
 *                           and grow with a model's largest normal index (4 bytes per index).
 *   GFX_MEASURE_LO..GFX_GUARD_LO   measurement band: filled at install, the highest word written since is the
 *                           draw areas' high-water mark (gfx_diag.band_high).
 *   GFX_GUARD_LO..GFX_BASE  guard band: any write here is a warning (gfx_diag.guard_hits).
 *   GFX_BASE..GFX_END       the extension: entry table, code, read-only data, data.
 *   GFX_END..GFX_STACK_HI   stack guard: any write here means the stack went deeper than any known path.
 *   above GFX_STACK_HI      live stack: sp near 801FFF20 in a match frame, down to 801FEDE0 in the 1P Robo-Z Gold
 *                           boss intro (measured 2026-11-23, notes/code_space_20261123/HANDOFF.md section 10).
 */
#ifndef GFX_LAYOUT_H
#define GFX_LAYOUT_H

#define GFX_CARRY       0x8009F3C0u   /* stage arena base: the carried image sits here until the first scene load */
#define GFX_CARRY_DATA  0x8009F3E0u   /* the image itself, after a 32-byte descriptor */
#define GFX_MAGIC       0x31584647u   /* 'GFX1' */
#define GFX_MEASURE_LO  0x801F5000u
#define GFX_GUARD_LO    0x801F9000u
#define GFX_BASE        0x801FA000u
#define GFX_END         0x801FE000u
#define GFX_STACK_HI    0x801FEC00u   /* below the deepest known stack: the 1P Robo-Z Gold boss intro (retail
                                         Robo-Z stage overlay 801DE26C, 0xF88 frame) runs with sp 801FEDE0 */
#define GFX_PATTERN     0x3CC35AA5u
#define GFX_DIAG_MAGIC  0x47414944u   /* 'DIAG' */

/* Entry table at GFX_BASE: 8 bytes per entry (j target; nop). Pool code calls these fixed addresses only. */
#define GFX_ENTRY(n)    (GFX_BASE + 8u * (n))
#define GFX_E_INIT        0
#define GFX_E_METER_RESET 1
#define GFX_E_HINT_LABEL  2
#define GFX_E_STOCK_P1    3
#define GFX_E_STOCK_P2    4
#define GFX_E_FRAME       5   /* per-frame diagnostics, from the pool's Exe_FrameUpdateA wrapper */
#define GFX_E_FLOOR       6   /* 2026-11-27: the BAG1 ports' floor clipper (decomp/ports/bag1_floor*.{c,S}); bag1_floor.c
                                 Floor_Hook writes `jal` to it into each loaded port floor routine's tile loop */
#define GFX_E_FLOOR_B     7   /* 2026-11-27: the same for Shorty (1G) / Columbo (1G)'s floor routine (bag1_floor_glue.S) */
#define GFX_E_FLOOR_C     8   /* 2026-11-27: the same for Kitty-N (1G)'s floor routine */
#define GFX_E_COUNT       9

#endif
