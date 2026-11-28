/* gfx_ext.c -- NEW CE (2026-11-23, EXPERIMENTAL): Game Flow Extension entry table and run-time diagnostics.
 *
 * Linked at GFX_BASE together with meter_hud.c (tools/game_flow_extension.py), against final (relinked)
 * addresses. The pool reaches the extension only through the entry table below; the table's order is the ABI
 * (gfx_layout.h GFX_E_*).
 *
 * Diagnostics (gfx_diag, updated by Gfx_Frame once per displayed frame; read by
 * notes/code_space_20261123/tools/gfx_check.py through GFX_INSTALL.json extension.diag):
 *   band_high   highest word written in GFX_MEASURE_LO..GFX_GUARD_LO since install: the draw work areas' and any
 *               other stack user's high-water mark below the extension.
 *   guard_hits  frames on which a guard-band word (GFX_GUARD_LO..GFX_BASE) had changed; guard_high its highest.
 *   stack_hits  frames on which a stack-guard word (GFX_END..GFX_STACK_HI) had changed; stack_low its lowest.
 *   image_bad   the code checksum changed: execution stops in Gfx_Check (fail-stop) instead of running corrupt code.
 *   arena_max   largest g_ArenaEnd seen; arena_over counts frames where it passed 0x800DDF88 (pre-existing limit).
 */
#include "gfx_layout.h"

typedef unsigned int u32;
typedef int s32;

extern void Meter_Reset(void);
extern void Meter_HintLabel(int side, int word, int button, int alpha, int scale);
extern void Meter_StockP1(void);
extern void Meter_StockP2(void);
extern void Meter_SongTail(void);             /* meter_hud.c: a ported stage's song tail (2026-11-27) */
extern void Floor_Hook(void);                 /* decomp/ports/bag1_floor.c: the ported stages' floor clipper hooks */
extern volatile s32 g_DisplayBuffer;          /* exe 8006EE90 (prelink): this frame's buffer, 0/1 */
extern volatile u32 g_ArenaEnd;               /* exe 8008A2CC (prelink): stage arena cursor */
extern const u32 __gfx_text_end[];            /* linker: end of entry table + code + read-only data */

__asm__(".section .gfx_entries,\"ax\",@progbits\n"
        ".set noreorder\n"
        "j Gfx_Init\n nop\n"
        "j Meter_Reset\n nop\n"
        "j Meter_HintLabel\n nop\n"
        "j Meter_StockP1\n nop\n"
        "j Meter_StockP2\n nop\n"
        "j Gfx_Frame\n nop\n"
        "j Floor_Depth\n nop\n"         /* GFX_E_FLOOR (2026-11-27): decomp/ports/bag1_floor_glue.S */
        "j Floor_DepthB\n nop\n"        /* GFX_E_FLOOR_B: Shorty (1G) / Columbo (1G) */
        "j Floor_DepthC\n nop\n"        /* GFX_E_FLOOR_C: Kitty-N (1G) */
        ".set reorder\n"
        ".previous\n");

typedef struct {
    u32 magic, frames, band_high, guard_hits, guard_high, stack_hits, stack_low, image_bad;
    u32 checksum, arena_max, arena_over, last_buffer, checks;
} GfxDiag;

GfxDiag gfx_diag = {GFX_DIAG_MAGIC};

static void fill(u32 lo, u32 hi)
{
    volatile u32 *p;
    for (p = (volatile u32 *)lo; p < (volatile u32 *)hi; p++)
        *p = GFX_PATTERN;
}

static u32 checksum(void)
{
    const u32 *p;
    u32 s = 0;
    for (p = (const u32 *)GFX_BASE; p < __gfx_text_end; p++)
        s = (s << 5 | s >> 27) ^ *p;
    return s;
}

/* ---- FIRST GROOVE campaign (NEW CE, 2026-11-27; notes/one_player_modes_20261127/HANDOFF.md) -----------------------
 * The title's MODE box stores the one-player mode at 8002ED4A (decomp/options/readable/title_menu.c): 1 = FIRST GROOVE.
 * User rules: 8 rivals; stage 4 is Capoeira (1G), stage 8 Robo-Z (1G); the other 6 are random 1st Groove dancers from
 * the 10 BAG1 regulars + Columbo (1G) + Burger Dog, no repeats, never the player's own character (plan decision).
 * Where: Gfx_Init runs at the first Hud_ResetMatchState after the Game Flow install (match_load.c load_scene case 0),
 * the frame pick_opponent chose node 0's rival and one frame before the scene's players are packed (case 1); so the
 * route is filled here and node 0's rival is picked again. pick_opponent (every later node) reads the filled row.
 * The rival's stage: pick_opponent sets stage 0 for ids 19 and up and the roster loader puts a port on its own stage.
 * Path: Route_BranchTable (Game Flow data 8009EC80, reloaded by every install) is patched so both branches (nodes 2
 * and 4) take next_a: nodes 0..7, and GameFlow_FinishMatch ends the campaign on the node-7 win, as retail path A. */
#define FG_MODE           (*(volatile unsigned char *)0x8002ED4A)   /* exe CE byte, below the relinked BSS */
#define FG_ROUTES         ((unsigned char *)0x800526AC)              /* g_RouteTable, initialised data (not moved) */
#define FG_BRANCHES       ((unsigned char *)0x8009EC80)              /* Route_BranchTable: 3 x 8 bytes */
#define FG_CAPOEIRA1      37                                         /* tools/bag1_ports.json roster ids */
#define FG_ROBO1          38
extern unsigned char FirstGroove_RouteIndex;  /* exe 8005FB50 (prelink) */
extern unsigned char FirstGroove_RouteNode;   /* exe 8005FC7C (prelink) */
extern int FirstGroove_PlayerId[2];           /* exe 8005FB90 (prelink) g_PlayerCharacter */
extern unsigned char FirstGroove_Costume[2];  /* exe 8005FB58 (prelink) g_PlayerCostume */
extern signed char FirstGroove_ActiveSide;    /* exe 8005FBB8 (prelink) */
extern short FirstGroove_GameType;            /* exe 8005E6A4 (prelink) */
extern short FirstGroove_StageId;             /* exe 8005FB56 (prelink) */
extern int rand(void);                        /* exe 8004B5DC */
/* Heat, Frida, Strike, Hamm, Kelly, Shorty, Hiro, Pinky, Gas-O, Kitty-N (1G) + Columbo (1G), Burger Dog. */
static const unsigned char fg_pool[12] = { 23, 19, 24, 20, 33, 34, 35, 21, 22, 36, 40, 32 };

static void FirstGroove_Begin(void)
{
    unsigned char *row;
    int me, mine, i, k, used = 0;

    if (FirstGroove_GameType != 1 || FG_MODE != 1)
        return;
    for (i = 0; i < 2; i++) {                     /* nodes 2 and 4: next_b = next_a, record_b = record_a */
        FG_BRANCHES[i * 8 + 2] = FG_BRANCHES[i * 8 + 1];
        FG_BRANCHES[i * 8 + 5] = FG_BRANCHES[i * 8 + 4];
    }
    row = FG_ROUTES + FirstGroove_RouteIndex * 17;
    if (row[3] == FG_CAPOEIRA1 && row[7] == FG_ROBO1)
        return;                                   /* filled earlier in this campaign (a later Game Flow install) */
    me = FirstGroove_ActiveSide;
    mine = FirstGroove_PlayerId[me];
    for (i = 0; i < 8; i++) {
        if (i == 3 || i == 7) {
            row[i] = i == 3 ? FG_CAPOEIRA1 : FG_ROBO1;
            continue;
        }
        do
            k = rand() % 12;
        while ((used >> k & 1) || fg_pool[k] == mine);
        used |= 1 << k;
        row[i] = fg_pool[k];
    }
    if (FirstGroove_RouteNode == 0) {             /* pick_opponent already took node 0 from the unfilled row */
        FirstGroove_PlayerId[me ^ 1] = row[0];
        FirstGroove_Costume[me ^ 1] = 0;
        FirstGroove_StageId = 0;
    }
}

void Gfx_Init(void)
{
    FirstGroove_Begin();
    fill(GFX_MEASURE_LO, GFX_BASE);
    fill(GFX_END, GFX_STACK_HI);
    gfx_diag.magic = GFX_DIAG_MAGIC;
    gfx_diag.frames = gfx_diag.guard_hits = gfx_diag.stack_hits = gfx_diag.image_bad = 0;
    gfx_diag.arena_max = gfx_diag.arena_over = gfx_diag.checks = gfx_diag.guard_high = 0;
    gfx_diag.band_high = GFX_MEASURE_LO;
    gfx_diag.stack_low = GFX_STACK_HI;
    gfx_diag.last_buffer = 0xFFFFFFFFu;
    gfx_diag.checksum = checksum();
}

/* Every match frame in every mode: the pool's __wrap_Exe_FrameUpdateA calls this before Exe_FrameUpdateA (8001361C),
 * once gfx_ready is set (VS, 1P, Practice, the attract demo, pause and result screens all pass there). */
void Gfx_Frame(void)
{
    volatile u32 *p;
    u32 buf = (u32)g_DisplayBuffer, hit;

    if (buf == gfx_diag.last_buffer)              /* once per displayed frame */
        return;
    gfx_diag.last_buffer = buf;
    gfx_diag.frames++;
    Meter_SongTail();
    Floor_Hook();

    hit = 0;                                      /* guard band, every frame (1,024 words) */
    for (p = (volatile u32 *)GFX_GUARD_LO; p < (volatile u32 *)GFX_BASE; p++)
        if (*p != GFX_PATTERN)
            hit = (u32)p;
    if (hit) {
        gfx_diag.guard_hits++;
        if (hit > gfx_diag.guard_high)
            gfx_diag.guard_high = hit;
    }
    hit = 0;                                      /* stack guard, every frame: lowest changed word */
    for (p = (volatile u32 *)(GFX_STACK_HI - 4); p >= (volatile u32 *)GFX_END; p--)
        if (*p != GFX_PATTERN)
            hit = (u32)p;
    if (hit) {
        gfx_diag.stack_hits++;
        if (hit < gfx_diag.stack_low)
            gfx_diag.stack_low = hit;
    }
    if ((gfx_diag.frames & 7) == 0) {             /* measurement band: from the top down to the first change */
        for (p = (volatile u32 *)(GFX_GUARD_LO - 4); p > (volatile u32 *)gfx_diag.band_high; p--)
            if (*p != GFX_PATTERN) {
                gfx_diag.band_high = (u32)p;
                break;
            }
    }
    if (g_ArenaEnd > gfx_diag.arena_max)
        gfx_diag.arena_max = g_ArenaEnd;
    if (g_ArenaEnd > 0x800DDF88u)
        gfx_diag.arena_over++;
    if ((gfx_diag.frames & 63) == 0) {
        gfx_diag.checks++;
        if (checksum() != gfx_diag.checksum) {
            gfx_diag.image_bad = 1;
            for (;;)                              /* fail-stop: never run a corrupted extension */
                ;
        }
    }
}
