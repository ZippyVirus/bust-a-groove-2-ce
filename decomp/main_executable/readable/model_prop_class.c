/*
 * model_prop_class.c -- how the actor loader decides whether a dancer's model package has prop objects
 * (Main Executable, FUN_80030A4C "Actor_LoadModelPackage", 0x80030A4C..0x800313E8).
 *
 * DECOMPILED from the current Studio bytes and the retail executable, 2026-11-05, while porting Burger
 * Dog (BAG1), whose burger is child 2 of his model package. Readable representation of the excerpt
 * 800310E0..80031178 only; not built into the disc. The rest of the routine (clip tables at +0x824/+0x828/
 * +0x82C, node loading, overlay Init/Setup calls through 80054964/800549FC [side][id]) is summarised.
 * Labels: Confirmed = read in the current bytes; Likely = strong evidence; NEW CE = not original logic.
 * The whole routine is compilable, proven C since 2026-11-27: actor_package.c (Actor_LoadModelPackage).
 */

typedef unsigned char u8;
typedef short s16;

extern s16 g_GameType;                 /* 8005E6A4 (Studio 8005FB44 is the relinked read): 5 = ending */

/* 800310E0..80031174 (retail, Confirmed): the number of prop objects (s1) the loader then reads from the
 * package's next child. Their node array goes to 80060E20 (P1) or 80060E28 (P2), one word per side; with two
 * objects the second object's nodes follow the first's and the first node's +0x9C links to them (corrected
 * 2026-11-27: the whole routine is now proven C, actor_package.c). */
static int prop_objects_retail(const u8 *actor)
{
    int id = actor[4];
    if (g_GameType == 5)                         /* ending: only id 0x12 */
        return id == 0x12;
    switch (id) {                                /* 8003110C..80031174, an if-chain in the retail code */
    case 3: case 4: case 5: case 8: case 9: case 10: case 11: case 12: case 14: case 16:
        return 1;
    case 7: case 15:
        return 2;
    default:
        return 0;
    }
}

/* CE: 80031104 `lbu v1, 4(fp)` became `j 800240AC` (Studio, Hamm's port, notes/hamm_port/fixes_20261024.py),
 * a hook that maps the actor to the id whose class it takes before entering the chain at 8003110C:
 * Hamm (id 0, costume 4/5) -> 4, Gas-O (22) -> 7 (later Studio edit). NEW CE (2026-11-05, tools/roster.py
 * prop_hook, rewritten at link time with a guard on Gas-O's exact words): ids 19..26 (PROP_FIRST 19 since
 * 2026-11-18) read the class from PropClass[id - 19] ^ id (native_tables RESERVED, 8 bytes; 8005F768 on the
 * candidate disc), so the two roster slots take their bound character's class from its record (Burger Dog:
 * one prop, the burger); Gas-O keeps 7, Heat (BAG1) and Strike (BAG1) 0. Lower ids get id ^ (costume & 4):
 * equal to the prelink hook's id | (costume & 4) only while id has bit 2 clear or the costume has it clear
 * (only id 0 ships costumes 4/5). Proven against the prelink and disc executables: actor_package.c
 * prop_objects() (2026-11-27). */
extern const u8 PropClass[8];
static int prop_class_id_ce(const u8 *actor)
{
    int id = actor[4], costume = actor[6];
    if (id >= 19)
        return id ^ PropClass[id - 19];
    return id ^ (costume & 4);
}
