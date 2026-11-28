/*
 * Retail BAG2 (USA SLUS_011.59) sound-effect table and lookup: readable C, checked against the current bytes
 * (notes/context_packs 8002CBE0 / 8002D050 / 8002D230; the CE build only replaces Sfx_PlayInSlot's first instruction,
 * see "CE" below). Decompiled 2026-11-24 for the BAG1 port voice fixes (notes/bag1_p2_voices_20261124/HANDOFF.md).
 * Not compiled; Studio (pre-relink) addresses. Every global below moves +0x14A0 in the relinked image.
 *
 * Why it matters for ports: an SFX id is looked up in ONE flat table, in the order the banks were opened, and the
 * FIRST entry with the id plays. There is no per-side or per-character bank choice. So
 *   - an id that no loaded bank has plays nothing (Frida's and Hamm's VS winner call named Heat's 0x1007 until
 *     2026-11-24: silent; tools/test_port_voices.py);
 *   - an id two loaded banks share plays the earlier bank's sample, whoever asked (BAG1 Burger Dog's 0x1Dxx = CE
 *     Hamm's, hence his 0x27xx; docs/PORTING_BAG1.md "Sound ids collide across ports");
 *   - retail relies on it: the shared Fever block (CharAnimBlock[id][1], rows 33..50) names every native's
 *     0xNN00 / 0xNN01 on one frame and only the dancer's own bank answers. A port bank inside 0x1000..0x21FF answers
 *     too (Hamm's old 0x1Dxx = Sushi Boy's: his sound "over and over" in a two-dancer Fever, 2026-11-24);
 *   - BAG2 keeps the two VERSUS intro name calls apart only by giving the P1 overlay row's name bank 0x3n00 and the
 *     P2 row's 0x3n01 (never both).
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla (tools/prove_exe.py proves both builds) */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

/* One registered SFX: 12 bytes, at most 110 (0x6E) in all. */
typedef struct SfxEntry {
    s16 vab;        /* +0 libsnd VAB id of the bank group that registered it */
    s16 program;    /* +2 program = the entry's index in its SEDT table (a SEDT table entry i plays program i) */
    u16 id;         /* +4 the SFX id callers ask for (SEDT table entry +0) */
    u16 attr;       /* +6 SEDT entry +2 & 0xC03F, bits 6..12 = the program's first tone volume (8003BB1C +0x12) */
    u16 pitch;      /* +8 SEDT entry +4: & 0x3FFF = note << 7 | fine (bits 7..13 note, 0..6 fine) */
    u16 pad;        /* +A SEDT entry +6 */
} SfxEntry;

extern SfxEntry g_SfxTable[0x6E];   /* 80080678 */
extern int g_SfxTableCount;         /* 8006EE98 */
extern s16 g_SfxSide;               /* 80080676: set by the clip-event player (8002ABA8) before a character's sound */
extern s16 g_SfxSlots[24][4];       /* 8006EEE8: +0 vab | 0x8000 (0xFFFF free), +2 program, +4 pitch word, +6 id */
extern s16 g_SfxMasterVolume;       /* 8006EFA8 */
extern s16 g_SfxOptionVolume;       /* 80080BA0 */
extern u8 g_PackedPlayer[2];        /* 8008A318: character + (costume << 5) per side (CE remap below reads it) */

int SsUtKeyOnV(s16 voice, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);  /* 8003BD5C */

/* 8002CBE0 Sound_RegisterBankSfx (excerpt from 8002CCC4): after the group's VAB is opened (vab), its SEDT table
 * (count, then 8-byte entries) is appended to g_SfxTable at the current count. Overflowing 110 entries is error
 * (0x56, 3). Table order is therefore the order the scene loader opens the banks (runtime dump in the handoff). */
static void Sound_RegisterBankSfx_table(s16 vab, const u8 *sedt_table)
{
    int count = *(const int *)sedt_table, i;
    const u16 *e = (const u16 *)(sedt_table + 4);
    /* if (count + g_SfxTableCount >= 0x6E) error(0x56, 3); */
    for (i = 0; i < count; i++, e += 4) {
        SfxEntry *t = &g_SfxTable[g_SfxTableCount + i];
        u8 tone[0x20];
        /* 8003BB1C(vab, i, 0, tone): the program's first tone attributes */
        t->program = i;
        t->vab = vab;
        t->id = e[0];
        t->attr = (e[1] & 0xC03F) | (tone[0x12] << 6);
        *(int *)&t->pitch = *(const int *)&e[2];
    }
    g_SfxTableCount += count;
}

/* 8002D050 Sfx_PlayInSlot(slot, id, volL, volR, pitch): the first table entry whose id matches is keyed on in voice
 * `slot`; -1 arguments take the entry's own volume / pitch. Returns slot, or -1 when no loaded bank has the id.
 * Both paths clear g_SfxSide. */
int Sfx_PlayInSlot(s16 slot, u16 id, s16 volL, s16 volR, s16 pitch)
{
    int i;
#if BAG2CE
    /* CE (2026-10-10, Main 8002D050 -> 8002D868, ghidra/assembly/frida_runtime.s; tools/frida_hamm_ids.py site 4):
     * template sounds 0x1000..0x1007 move to the bank at 0x2E00..0x2E07 (+0xC00 to 0x1Cxx until 2026-11-24), only
     * for calls that set g_SfxSide (clip events; the VS winner call does not), when that side dances as Frida.
     * Studio / prelink bytes compare the packed byte & 0xDF with 0x40 (Heat in costume 2, Frida's slot before her own
     * id); the final link (roster.install, 13 words, tools/final_link_census.py) makes it 0x13 = id 19, Frida's own id:
     * the disc's code. Both proven 2026-11-26 by tools/prove_exe.py (modes ce and final). */
#if BAG2CE_LINKED
#define SFX_FRIDA_PACKED 0x13
#else
#define SFX_FRIDA_PACKED 0x40
#endif
    if ((u32)id - 0x1000 < 8 && g_SfxSide != 0 && (g_PackedPlayer[g_SfxSide > 0] & 0xDF) == SFX_FRIDA_PACKED)
        id += 0x1E00;
#endif
    for (i = 0; i < g_SfxTableCount; i++) {
        SfxEntry *e = &g_SfxTable[i];
        if (e->id != id)
            continue;
        if (volR < 0 || volL < 0)
            volL = volR = e->attr >> 6 & 0x7F;
        if (pitch < 0)
            pitch = e->pitch & 0x3FFF;
        SsUtKeyOnV(slot, e->vab, e->program, 0, (pitch << 17) >> 24, pitch & 0x7F,
                   (volL * g_SfxMasterVolume * g_SfxOptionVolume) >> 19,
                   (volR * g_SfxMasterVolume * g_SfxOptionVolume) >> 19);
        g_SfxSide = 0;
        g_SfxSlots[slot][0] = e->vab | 0x8000;
        g_SfxSlots[slot][1] = e->program;
        g_SfxSlots[slot][2] = pitch;
        g_SfxSlots[slot][3] = id;
        return slot;
    }
    g_SfxSide = 0;
    return -1;
}

/* 8002D230 Sfx_Play(id, volL, volR, pitch): the first free slot of 0..13 (slots 14.. are reserved: 14 = the result
 * announcer, 15/16 = Game Flow's looping pair). Returns the slot, or -1 (all busy, or the id is not loaded). */
int Sfx_Play(u16 id, s16 volL, s16 volR, s16 pitch)
{
    int slot;
    for (slot = 0; slot < 14; slot++)
        if ((u16)g_SfxSlots[slot][0] == 0xFFFF)
            return Sfx_PlayInSlot(slot, id, volL, volR, pitch);
    return -1;
}
