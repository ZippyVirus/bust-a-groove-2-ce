/* MANUALLY MAINTAINED readable C. Which character's ending the winner gets (2026-11-06).
 * Retail parts decompiled from the USA bytes (Studio Main Executable / Stage Play); CE parts marked NEW CE.
 * Plan and assembly: notes/ending_themes_20261106/ported_secret_ending.py. Gate: tools/test_ported_ending.py
 * PortedEnding (runs the built helpers in unicorn).
 */
#include "../../game_flow/readable/bag2_game_flow_types.h"

extern u8  g_PackedChar[2];        /* 8008A318: id | costume << 5 per side (P1 = winner in the ending)   */
extern s16 g_GameType;             /* 8005E6A4: 5 in the ending                                           */
extern u16 g_EndingHostRow[2][18]; /* 80056808: TV-studio host package row, [costume & 1][id]; ids 0, 6,
                                    * 12..17 share row 320                                                 */
extern u16 g_EndingModelRow[2][18];/* 80056910: P1 model row in the ending, [costume][id] (12..17: 471..)  */

#define SECRET_ENDING 12           /* hidden characters 12..17 share one credits-only script set: the TV
                                    * studio, the host and the winner dancing to the credits theme at once */

/* NEW CE rule (all three index helpers): Frida and Hamm (id 0 with costume 2..5, the only costumes >= 2) and
 * every ported id (>= 18: Pinky 21, Gas-O 22, Heat (BAG1) 23, Strike (BAG1) 24, roster slots 25/26, roster
 * ids 32.. before binding) take the secret ending. 2026-11-06: ids >= 18 used to read past all five
 * 18-entry tables and hang on black. */
static int ending_index(int id, int costume)
{
    return (costume >= 2 || id >= 18) ? SECRET_ENDING : id;
}

/* 800481FC CE_EndingScriptIndex: Stage Play ending init 80092554 (jal; delay slot t1 = 0x800A0000) adds the
 * result to the pointer tables (table[t][index] at 80099EAC + t * 0x48). s0 = winner id; the costume comes
 * from the packed byte. Returns index * 4 in t0. NEW CE (rewritten). */
u32 CE_EndingScriptIndex(int winner /* s0 */)
{
    return ending_index(winner, g_PackedChar[0] >> 5) * 4;
}

/* 800240D4 CE_EndingActorIndex: per-frame effects table 8002ECA8[index] (exe 8002EC78) and the subtitle bank
 * (Stage Play 800926A4). v0 = P1 actor (+4 id, +6 costume). NEW CE (rewritten). */
int CE_EndingActorIndex(const u8 *actor /* v0 */)
{
    return ending_index(actor[4], actor[6]);
}

/* Scene_LoadStep (80033324), host step 8003406C..80034098, game type 5 with P2 = 0x12 (retail):
 *     row = g_EndingHostRow[packed[0] >> 5 & 1][packed[0] & 0x1F];
 * NEW CE: 80034078 jal CE_EndingHostIndex (800240FC) turns id >= 18 into 12 (row 320, as for Frida/Hamm). */
int CE_EndingHostIndex(int id /* v1 = packed & 0x1F */)
{
    return (id < 18 ? id : SECRET_ENDING) * 2;      /* byte offset into the u16 row */
}

/* Scene_LoadStep, P1 model step 80034220..800342C4 (retail): in game type 5 the row is
 * g_EndingModelRow[costume][id] (an ending-only model), otherwise the match table (CE: relocated native
 * table, capacity 64 per costume). NEW CE: 80034248 jal CE_EndingModelGameType (80024114) reports a game
 * type of 0 for ids >= 18, so ported characters load their own match model in their secret ending
 * (Frida/Hamm keep their own hooks at 80048520 / 80047DFC). */
int CE_EndingModelGameType(u8 packed /* a2 */)
{
    return (packed & 0x1F) < 18 ? g_GameType : 0;
}

/* Stage Play ending update (800927F8): per-character handler table g_EndingHandler[18] at 80099900 (Stage
 * Play): ids 0..11 their own handlers, 12..17 the shared no-op 801D52AC (host overlay), 18 = 8008F728.
 * Retail called it with the P1 actor's raw id at two sites:
 *     80092884..800928A8  g_EndingHandler[actor->id](0);
 *     80092A48..80092A78  g_EndingHandler[actor->id](entry->arg);   (entry = *(801C9E70), its u16 at +6)
 * NEW CE (2026-11-06): both index with CE_EndingActorIndex(actor). Without it ids >= 18 jumped to whatever
 * followed the table (runtime: AdEL at 000E08FF). Frida and Hamm now get the no-op handler as well (they
 * already had id 12's scripts and effects; before, they ran Heat's handler). */

/* ---- Ending actor-script step (Stage Play 8009316C..80093318), decompiled 2026-11-27 from the Studio bytes ----
 * Per frame, every slot-5 actor record whose time (+0, s32) has come (<= g_EndingTimer 801C9EA0) is queued for its
 * actor slot (+4: 0 = the winner, 1 = its partner, 2 = the host, 3 = the host's partner) in a 16-entry ring of 20-byte
 * entries per slot (g_EndingActorRing 801C99A8 + slot * 0x140, write index 801C9D78[slot], read index 801C9D68[slot];
 * the reader at 80093B10 places the actor at x/y/z and starts the clip). Record layout read here: +5..+7 bytes,
 * +8 u16, +0xA..+0x11 x/y/z (s16) copied to entry +6..+0xB, +0x14 s32; the record stride is 0x18.
 *
 *     for (r = g_EndingRecord; r->time >= 0 && r->time <= g_EndingTimer; r++) {
 *         slot = r->slot;  w = (g_RingWrite[slot] + 1) & 15;
 *         if (w == g_RingRead[slot]) break;                       // ring full
 *         e = &g_EndingActorRing[slot][g_RingWrite[slot]];
 *         e->b0 = r->b5; e->b1 = r->b6; e->b2 = r->b7; e->u4 = r->u8; e->x = r->x; e->y = r->y; e->z = r->z;
 *         e->word = r->w14;
 *         id = g_PlayerCharacter[g_ActiveSide];                     // 8005FB90[8005FBB8]
 *         if (slot == 0 || slot == 2)
 *             e->y += g_EndingHeight[id];                           // 8009A17C, u16[18]
 *         g_RingWrite[slot] = w;
 *     }
 *
 * g_EndingHeight = { 0 x 12, -80, -90, -150, -30, -240, -140 }: the hidden characters' ending-only models (rows 471..)
 * stand that much lower than the match models. NEW CE (tools/ending_height.py, 2026-11-27, beta report: black credits
 * for Frida / Columbo (1G), Gas-O far below the camera): ids >= 18 add nothing. Ported winners dance in their own
 * match models (CE_EndingModelGameType), which stand on the floor like ids 0..11; before, the index read the pointer
 * table after g_EndingHeight (Frida 19: -32759, Hamm 20: +32008, Gas-O 22: +5508, roster slots: -32739 = 0x801D).
 * Rewritten words 800932A8..800932D0; the retail slot test (beqz s0 / li v0, 2 / bne s0, v0) became
 * `andi v0, s0, 0xFFFD; bnez v0` to make room for `sltiu v0, v1, 18; beqz v0`. Gate:
 * test_ported_ending.test_ported_winner_height (runs the shipped words in unicorn). */