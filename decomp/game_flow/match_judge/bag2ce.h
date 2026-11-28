/* BAG2CE configuration switch for the shared Game Flow sources (NEW CE 2026-11-26).
 *
 * Every routine here is the vanilla USA BAG2 routine with its CE changes marked `#if BAG2CE` (NEW CE ...) and, where a
 * CE change replaced retail code, the retail code in the `#else` branch. CE builds use the default (1). The proof
 * builds compile the same files with -DBAG2CE=0 and run the result against the untouched USA bytes
 * (tools/prove_game_flow.py, notes/ce_census_20261126/HANDOFF.md); with 1 they run against the shipped CE image.
 * Routines and data that exist only in CE (no retail counterpart) need no switch: nothing retail calls them. */
#ifndef BAG2CE_H
#define BAG2CE_H
#ifndef BAG2CE
#define BAG2CE 1
#endif
#endif
