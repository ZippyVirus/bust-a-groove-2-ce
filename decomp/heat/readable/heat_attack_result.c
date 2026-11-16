/* Native BAG2 Heat (costume 1, P1 overlay, base 801CC510): how an attack effect
 * reads the judged result and reflects a parried attack.
 *
 * ORIGINAL BAG2 CODE, decompiled 2026-11-12 from the Studio component
 * "Heat - Costume 1 - P1" (baseline BAG2_build/generated/ghidra/baseline/overlay_93_1.bin,
 * unchanged by CE edits) and reconciled instruction by instruction with the listing.
 * Names and confidence are in decomp/heat/annotations.json. Nothing here is compiled;
 * the shared CE reconstruction used by the BAG1 ports is decomp/ports/port_reflect.h.
 *
 * All 18 native character overlays (both costumes) carry exactly one `lbu +0x2C` of
 * MatchSide (8005FC18 + side*0x32), in their copy of the arrival check below
 * (notes/mix_ending_hamm_20261111/HANDOFF.md s5; re-checked by
 * tools/test_port_reflect.py::test_every_native_overlay_reads_attack_state_once).
 *
 * Globals:
 *   g_Actor[2][2]  80060E30  [side][object] actor pointers (object 1 = companion, e.g. Capoeira's pair)
 *   g_MatchSide    8005FC18  per-side judge record, 0x32 bytes (decomp/game_flow/readable/bag2_game_flow_types.h):
 *                            +0x24 timer_0x24 (one bar of frames while an attack is in flight),
 *                            +0x2C attack_state (0 none, 1 launched, 2 countered),
 *                            +0x2D hit_flag_a (landed this bar)
 *   g_JudgeTick    8005FBC8  1 on the frame the bar is judged (Match_UpdateFrame D6a)
 *   g_FrameStep    8006EE8C  frames advanced this tick
 *   g_Paused       8005E7C4
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

/* 801D1370: who throws and who receives. Filled from the overlay's own actor at launch. */
typedef struct {
    u8 *src, *src2;          /* +0 / +4: the actor the projectile leaves from (and its companion) */
    u8 *dst, *dst2;          /* +8 / +C: the actor it flies to */
} AttackPair;

/* 801D1380 + i*0x14, three slots. */
typedef struct {
    s16 active;              /* +0  1 while the attack is out */
    s16 stage;               /* +2  1 wait, 2 fly, 3 impact, 4 fade (801CCC10) */
    s16 result;              /* +4  2 after a hit, 10 after a dodge */
    s16 elapsed;             /* +6  frames since the (re)launch */
    s16 duration;            /* +8  launch: the event's duration; reflect: timer_0x24 */
    s16 wait;                /* +A  frames before the projectile starts to fly */
    u8  pad[4];
    u8  sfx_fly, sfx_hit;    /* +10/+11 one-shot sound flags */
} AttackSlot;

extern AttackPair g_HeatPair;          /* 801D1370 */
extern AttackSlot g_HeatAttack[3];     /* 801D1380 */
extern u8 g_JudgeTick;                 /* 8005FBC8 */
extern u8 g_MatchSide[2][0x32];        /* 8005FC18 */
extern u8 *g_Actor[2][2];              /* 80060E30 */

void Heat_ProjectileSetup(int slot, int frames);   /* 801CCE3C: start at pair.src's +0x810/+0x818, speed 0x800/frames */
void Heat_HitBurst(void *spark, int slot);        /* 801CDDA0 */
void Heat_HitRing(int a, int b);                  /* 801CE620 */
void Sfx_Play(int id, int a, int b, int c);      /* 8002D230 */

/* 801CC514 (Confirmed: the only caller is the launch below, a1 = &g_HeatPair). */
void Heat_LoadPair(u8 *self, AttackPair *p)
{
    p->src  = g_Actor[self[5]][0];
    p->src2 = g_Actor[self[5]][1];
    p->dst  = g_Actor[self[5] ^ 1][0];
    p->dst2 = g_Actor[self[5] ^ 1][1];
}

/* 801CC590 (Confirmed: four loads/stores, called only from the arrival check's reflect branch). */
void Heat_SwapPair(AttackPair *p)
{
    u8 *a = p->src, *b = p->src2;
    p->src = p->dst;  p->src2 = p->dst2;
    p->dst = a;       p->dst2 = b;
}

/* 801CC69C: attack clip event (801CFDE4 forwards (actor, value, duration) as (actor, duration)).
 * Takes the first free slot; flight time two thirds of the event's duration, no wait. */
void Heat_LaunchAttack(u8 *self, int duration)
{
    int i;
    Heat_LoadPair(self, &g_HeatPair);
    for (i = 0; i < 3; i++) {
        AttackSlot *a = &g_HeatAttack[i];
        if (a->active) continue;
        a->active = 1; a->result = 0; a->stage = 1; a->elapsed = 0;
        a->duration = duration;
        Heat_ProjectileSetup(i, duration / 3 * 2);
        a->wait = 0;
        a->sfx_fly = a->sfx_hit = 0;
        break;
    }
    /* + stage-type 0xB (801E3C1C(4)) side effect, unrelated to the result */
}

/* 801CC7A4: relaunch after a counter. The source is now the parrying dancer (pair swapped).
 * The projectile waits three fifths of a bar, then flies back in one fifth of a bar,
 * so it arrives just before the next judgement. */
void Heat_Relaunch(u8 *self, int i)
{
    AttackSlot *a = &g_HeatAttack[i];
    s16 bar = *(s16 *)(g_MatchSide[self[5]] + 0x24);        /* timer_0x24 of the owner's side */
    a->stage = 1; a->result = 0; a->elapsed = 0;
    a->duration = bar;
    a->wait = bar / 5 * 3;
    Heat_ProjectileSetup(i, bar / 5);
    a->sfx_fly = a->sfx_hit = 0;
}

/* 801CC860: called every frame for an active slot (801CCB34); acts only on a judgement frame.
 * The hit test looks at the CURRENT target's side; the counter test at the OWNER's side
 * (the record of the attack in flight stays with the side that launched it, Game Flow D6c). */
void Heat_CheckArrival(u8 *self, int i)
{
    AttackSlot *a = &g_HeatAttack[i];
    if (!g_JudgeTick) return;
    if (g_MatchSide[g_HeatPair.dst[5]][0x2D] == 1) {            /* HIT: hit_flag_a of the target */
        a->result = 2; a->elapsed = 0; a->stage++;              /* 1/2 -> impact */
        /* spawn a free spark (801D26D0 + n*0x7A, +0x78 busy) and the ring (801D2840 + n*0x52) */
        /* stage-type 0xB: 801F A08C side check sets 801D2936 = 1, 801D2937 = 0 */
        Sfx_Play(0x1009, -1, -1, -1);
        return;
    }
    if (g_MatchSide[self[5]][0x2C] == 2) {                      /* REFLECT: own attack_state */
        Heat_SwapPair(&g_HeatPair);
        /* clear the three sparks (+0x16C, stride 0x7A) and slot i's 32 trail points */
        Heat_Relaunch(self, i);
        return;
    }
    /* DODGED (or a counter cancelled in the last bar, D6c): clear sparks and trail, end */
    a->active = 0; a->result = 10; a->stage = 0;
}

/* 801CCB34: per-frame driver of the three slots, from the overlay's update at 801D0160. */
void Heat_UpdateAttacks(u8 *self)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (g_HeatAttack[i].active == 1) {
            Heat_CheckArrival(self, i);
            if (!*(u8 *)0x8005E7C4) /* g_Paused */
                ; /* Heat_StepAttack(self, i)  801CCC10 */
        }
        /* Heat_DrawAttack(i)  801CEB74; stage-type 0xB extra */
    }
}

/* 801CCC10 (stage machine, summarised): elapsed += step every frame;
 *   1 wait:   wait -= step; when <= 0 -> stage 2 and the projectile's +0x54 (moving) flag set
 *   2 fly:    first frame Sfx 0x1008; 801CD008 moves the projectile toward pair.dst
 *   3 impact: first frame Sfx 0x100A; at elapsed >= duration 801CD8D0
 *   4 fade:   trail points fade by step*8, then sparks/rings update */
