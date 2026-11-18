/* Options > DEBUG > P1 CPU LEVEL / P2 CPU LEVEL (2026-10-28).
 *
 * Two RAM-only override bytes, one per side, live in the resident executable's
 * vacated VsNames slot at Studio 0x800527FC/FD (tools/native_tables.py STRINGS
 * installs 0xFF 0xFF = OFF at link time, so every boot starts OFF; they are not
 * part of the memory-card save). Values: 0xFF OFF (retail: a human stays human,
 * a CPU uses the game's own level g_CpuLevel 0x8005FB51), else a CPU level
 * 0..100 in steps of 10. Game Flow reads the same bytes in Match_ResetState
 * (per-side MatchSide.cpu_level) and Match_UpdateFrame (human/CPU control);
 * see decomp/game_flow/readable/game_flow/match_update_frame.c.
 *
 * Linked into CE Options Menus 800A7800..800A7ABF, after the last supplied
 * heading TIM (ends 800A7410); 800A7AC0.. holds the remapping icon TIM.
 * Wraps the existing update/dispatch entries; the previous wrappers
 * (Controller Remapping, CE submenus) run unchanged.
 *
 * NEW CE 2026-11-18 (combat rebalance, plan decision 7): DEBUG row 4 COMBAT RULES, Left/Right toggles
 * REVISED (= rebalance) / CLASSIC. One RAM-only byte at 800527FE (STRINGS installs 0 = REBALANCE; not saved),
 * read by Game Flow's decomp/game_flow/match_judge/combat.c (Combat_Classic). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(a) (*(volatile u8 *)(a))
#define H(a) (*(volatile u16 *)(a))
#define W(a) (*(volatile u32 *)(a))
#define PAGE B(0x8009E58C)        /* CE Options page: 3 = DEBUG */
#define ROW B(0x80191AD5)         /* Options cursor row */
#define TRANSITION W(0x80191BE4)  /* native panel flash active */
#define PAD1_NEW H(0x8005FD62)
#define PAD2_NEW H(0x8005FD6A)
enum { DEBUG_PAGE = 3, FIRST_ROW = 2, RULES_ROW = 4, OFF = 0xFF, MAX_LEVEL = 100, STEP = 10 };
enum { PAD_RIGHT = 0x2000, PAD_LEFT = 0x8000, PAD_OK = 0x0840 /* Cross | Start */ };

extern void PreviousUpdate(void), PreviousDispatch(void (*)(void));
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void Effect(int,int,int,int);

const char CE_CpuLevelLabelP1[] = "P1 CPU LEVEL";
const char CE_CpuLevelLabelP2[] = "P2 CPU LEVEL";
const char CE_CombatRulesLabel[] = "COMBAT RULES";

/* The bytes are addressed from 0x80052840, the first byte after the old VsNames
 * slot. tools/native_tables.py treats any lui/lo reference whose target lies in
 * 800527F4..8005283F as a VsNames reader and retargets it to the relocated
 * table; 0x80052840 is in no character table and below the moved BSS, so the
 * relinker leaves it unchanged. The constant is built inside the asm so GCC can
 * neither fold the offset back into the lui/lo pair nor share this unmoved
 * lui 0x8005 with the moved pad words 0x8005FD62/6A (relink would fail). */
static volatile u8 *overrides(void)
{
    u32 end;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return (volatile u8 *)(end - 0x44);
}

static int step(int level, int dir)
{
    if (level == OFF) return dir > 0 ? 0 : MAX_LEVEL;
    level += dir * STEP;
    return (level < 0 || level > MAX_LEVEL) ? OFF : level;
}

void CE_CpuLevelUpdate(void)
{
    unsigned side = ROW - FIRST_ROW;
    if (PAGE == DEBUG_PAGE && side <= 2 && !TRANSITION) {
        u16 keys = PAD1_NEW | PAD2_NEW;
        if (keys & (PAD_LEFT | PAD_RIGHT)) {
            volatile u8 *v = overrides() + side;
            /* rows 2, 3: a CPU level step; row 4: COMBAT RULES REBALANCE <-> CLASSIC */
            if (side == 2) *v ^= 1;               /* the byte only ever holds 0 or 1 */
            else *v = step(*v, (keys & PAD_LEFT) ? -1 : 1);
            Effect(0x200,-1,-1,-1);
        }
        /* The packed controller launches ENDING VIEWER for any DEBUG row
         * other than STAGE SELECT; these rows have no confirm action. */
        PAD1_NEW &= ~PAD_OK;
        PAD2_NEW &= ~PAD_OK;
    }
    PreviousUpdate();
}

void CE_CpuLevelDispatch(void (*native)(void))
{
    int side;
    PreviousDispatch(native);
    if (PAGE != DEBUG_PAGE) return;
    for (side = 0; side < 3; side++) {           /* rows 2, 3: CPU levels; row 4: COMBAT RULES */
        int level = overrides()[side], row = FIRST_ROW + side;
        char digits[4], *p = digits + 3;
        const char *s = "OFF";
        if (side == 2) s = level == 1 ? "CLASSIC" : "REVISED";   /* "REBALANCE" ran past the panel edge */
        else if (level != OFF) {
            *p = 0;
            do { *--p = '0' + level % 10; level /= 10; } while (level);
            s = p;
        }
        /* Same value column, font and highlight as the Tweaks ON/OFF rows. */
        Text(128,128,128,312,62+row*28,ROW == row ? 6 : 5,0,1,s);
    }
}
