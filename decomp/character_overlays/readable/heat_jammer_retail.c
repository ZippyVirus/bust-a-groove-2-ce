/*
 * heat_jammer_retail.c -- Heat (character 0) JAMMER effect in the UNTOUCHED USA retail character overlay.
 *
 * RETAIL ONLY. P1 overlay = BUST2.BIN entry 93 child 1 (package sha256 9d9791e3...bbf), DBI body 0x4E40 at
 * 0x801CC510, BSS 0x15FE to 0x801D294E, payload sha256 675c1daf5d9e3bde27dd3c67f11a46fbe4a49167cdc975a59c447d81766f6f9f.
 * P2 overlay = entry 94 child 0, payload sha256 2226957d85626c3c3db489912ddf55850c05b901998984425a6af8da56796622,
 * at 0x801D3B64: the SAME code and data relocated by +0x7654 (checked: 801D7438 -> jal 801D3CF0, pair 801D89C4,
 * slots 801D89D4, post handler 801D76EC -> 801D4188). Every P1 address below + 0x7654 = the P2 address.
 * Listings: notes/vanilla_jammer_20261125/static/heat_p1_full_801CC510.lst, heat_p2_full_801D3B64.lst.
 * Written 2026-11-25; consistent with decomp/heat/readable/heat_attack_result.c (same bytes: the Studio baseline
 * overlay_93_1.bin is identical to retail) and extends it with the dispatch, the stage machine and the cleanup.
 * Analysis C, not compilable. Confidence: Confirmed = read from these instructions; Likely; Unknown.
 *
 * Entry from the exe: clip 74 (logical 0x6E) of Heat's model carries an event {type 0x10, frame 38, value 0};
 * Anim_StepClip 8002AF60 -> Actor_SendAttackEvent 800306B4 -> table 80056674[side*18 + 0] = 801CFDE4 (P1) /
 * 801D7438 (P2) with (actor, value 0, ticks = anim ctrl +0x20 = clip ticks still to play).
 * Per frame: exe 8002BEB4 -> table 80052D78[side*19 + 0] = 801D0098 (P1) / 801D76EC (P2) -> Heat_UpdateAttacks.
 */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
#define AT(t, p, o) (*(t *)((u8 *)(p) + (o)))

#define g_Actors      ((u8 **)0x80060E30)       /* [side*2] actor, [side*2+1] companion */
#define g_MatchSide   ((u8 *)0x8005FC18)        /* + side*0x32: +0x24 timer_0x24, +0x2C attack_state, +0x2D hit_flag_a */
#define g_JudgeTick   (*(u8 *)0x8005FBC8)
#define g_Paused      (*(u8 *)0x8005E7C4)
#define g_FrameStep   (*(s32 *)0x8006EE8C)
#define g_StageObject (*(u8 **)0x8008A2C8)
#define STAGE_SIDE11  (*(s8 *)0x801EA08C)       /* stage-11 overlay byte (Robo-Z stage only) */
typedef signed char s8;

typedef struct { u8 *src, *src2, *dst, *dst2; } HeatPair;           /* 801D1370, Confirmed */
typedef struct {                                                    /* 801D1380 + i*0x14, i < 3, Confirmed */
    s16 active;    /* +0 */
    s16 stage;     /* +2  1 wait, 2 fly, 3 arrived, 4 impact/fade */
    s16 result;    /* +4  2 hit, 10 not hit */
    s16 elapsed;   /* +6 */
    s16 duration;  /* +8 */
    s16 wait;      /* +A */
    u8  pad[4];
    u8  sfx_fly, sfx_hit;  /* +10, +11 */
    u8  pad2[2];
} HeatSlot;
#define g_HeatPair   (*(HeatPair *)0x801D1370)
#define g_HeatSlot   ((HeatSlot *)0x801D1380)
#define g_HeatProj   ((u8 *)0x801D13C0)   /* + i*0x55: +0 x, +2 y, +4 z, +8.. 8 ring points, +0x48 0x80, +0x4A,
                                             +0x4C progress (0..0x800), +0x4E speed, +0x50, +0x52 height 1500,
                                             +0x54 moving. Confirmed (stores), roles Likely */
#define g_HeatTrail  ((u8 *)0x801D14D0)   /* + i*0x600: 32 points x 0x30 (+0x20, +0x28 cleared). Confirmed */
#define g_HeatSpark  ((u8 *)0x801D26D0)   /* + n*0x7A, n < 3: +0x76 phase, +0x78 busy. Confirmed */
#define g_HeatRing   ((u8 *)0x801D2840)   /* + n*0x52, n < 3: +0x50 busy. Confirmed */
#define g_HeatStage11Hit (*(u8 *)0x801D2936)
#define g_HeatStage11Ack (*(u8 *)0x801D2937)
#define g_HeatColourRec  (*(void **)0x801D2938)  /* Unknown use */

int  Sfx_Play(int id, int a, int b, int c);   /* 8002D230 */
void Heat_FlyProjectile(int i);               /* 801CD008, below (summary) */
void Heat_ArriveProjectile(int i);            /* 801CD4AC Unknown (called on arrival) */
void Heat_ImpactAnim(int i);                  /* 801CD8D0 Likely: stage-3 animation, angle = elapsed*5*0x800/duration */
void Heat_SpawnSpark(u8 *spark, int i);       /* 801CDDA0 Likely: busy 1, at pair.dst +0x810/+0x818 */
void Heat_SpawnRing(u32 xy, u32 z);           /* 801CE620 Likely */
void Heat_UpdateSpark(u8 *spark, int i);      /* 801CE0B4, below */
void Heat_UpdateRing(u8 *ring);               /* 801CE6D8 Likely */
void Heat_DrawSlot(int i);                    /* 801CEB74 Unknown (draw) */
void Stage11_Event(int e);                    /* 801E3C1C (stage-11 overlay) */
int  Stage11_Query(int a, int b, int c, int d); /* 801E3C78 (stage-11 overlay) */

/* 801CFDE4 Heat_AttackEvent, Confirmed: argument order swapped for the launcher. */
void Heat_LaunchAttack(u8 *self, s32 ticks, int value);
void Heat_AttackEvent(u8 *self, int value, s32 ticks)
{
    Heat_LaunchAttack(self, ticks, value);                                       /* 801CFDE8..801CFDF8 */
}

/* 801CC514 Heat_LoadPair, Confirmed. */
void Heat_LoadPair(u8 *self, HeatPair *p)
{
    p->src  = g_Actors[self[5] * 2];                                             /* 801CC518..801CC530 */
    p->src2 = g_Actors[self[5] * 2 + 1];                                         /* 801CC534..801CC54C */
    p->dst  = g_Actors[(self[5] ^ 1) * 2];                                       /* 801CC550..801CC56C */
    p->dst2 = g_Actors[(self[5] ^ 1) * 2 + 1];                                   /* 801CC570..801CC58C */
}

/* 801CC590 Heat_SwapPair, Confirmed. */
void Heat_SwapPair(HeatPair *p)
{
    u8 *a = p->src, *b = p->src2;                                                /* 801CC590, 801CC5A0 */
    p->src = p->dst; p->src2 = p->dst2;                                          /* 801CC594..801CC5A8 */
    p->dst = a;      p->dst2 = b;                                                /* 801CC59C, 801CC5B0 */
}

/* 801CCE3C Heat_ProjectileSetup, Confirmed stores (meaning of +0x48/+0x50 Unknown). */
void Heat_ProjectileSetup(int i, int frames)
{
    u8 *p = g_HeatProj + i * 0x55;                                               /* 801CCE3C..801CCE64 */
    AT(s16, p, 0) = AT(s16, g_HeatPair.src, 0x810);                              /* 801CCE60..801CCE6C */
    AT(s16, p, 2) = 0;                                                           /* 801CCE68 */
    AT(s16, p, 4) = AT(s16, g_HeatPair.src, 0x818);                              /* 801CCE70..801CCE78 */
    if (g_HeatPair.src2 && g_HeatPair.src2[0] == 1)                              /* 801CCE80..801CCE98 */
        AT(s16, p, 0) = (AT(s32, g_HeatPair.src, 0x810) + AT(s32, g_HeatPair.src2, 0x810)) >> 1; /* 801CCEA0..801CCEB4 */
    AT(u8, p, 0x54) = 0;                                                         /* 801CCEC8: not moving yet */
    AT(s16, p, 0x48) = 0x80; AT(s16, p, 0x4C) = 0; AT(s16, p, 0x4A) = AT(s16, p, 2); /* 801CCEC4..801CCED4 */
    AT(s16, p, 0x4E) = 0x800 / frames;                                           /* 801CCEB8..801CCEF0 */
    AT(s16, p, 0x50) = 0; AT(s16, p, 0x52) = 0x5DC;                              /* 801CCEF4..801CCEFC */
    /* 8 ring points at radius stage_scale*400/256/5 (stage 11 vs Heat's side 801EA08C: 0x320, height 0xBB8)
     * around (x, z) (801CCF00..801CCFFC) */
}

/* 801CC69C Heat_LaunchAttack, Confirmed. */
void Heat_LaunchAttack(u8 *self, s32 ticks, int value)
{
    int i;
    Heat_LoadPair(self, &g_HeatPair);                                            /* 801CC6B0..801CC6BC */
    g_HeatColourRec = *(void **)(0x800548CC + self[5] * 0x4C);                   /* 801CC6E4..801CC70C */
    for (i = 0; i < 3; i++) {                                                    /* 801CC6C4, 801CC758..801CC764 */
        HeatSlot *a = &g_HeatSlot[i];
        if (a->active != 0) continue;                                            /* 801CC71C..801CC724 */
        a->active = 1; a->result = 0; a->stage = 1; a->elapsed = 0;              /* 801CC730..801CC73C */
        a->duration = (s16)ticks;                                                /* 801CC740 */
        Heat_ProjectileSetup(i, (s16)(ticks / 3) * 2);                           /* 801CC6D8..801CC72C, 801CC744 */
        a->wait = 0;                                                             /* 801CC748 */
        a->sfx_fly = 0; a->sfx_hit = 0;                                          /* 801CC74C, 801CC754 */
        break;
    }
    if (*g_StageObject == 11) Stage11_Event(4);                                  /* 801CC768..801CC788 */
    (void)value;
}

/* 801CC7A4 Heat_Relaunch (after a counter), Confirmed. */
void Heat_Relaunch(u8 *self, int i)
{
    HeatSlot *a = &g_HeatSlot[i];
    s16 bar = AT(s16, g_MatchSide + self[5] * 0x32, 0x24);                       /* 801CC7E4..801CC810: timer_0x24 */
    a->stage = 1; a->result = 0; a->elapsed = 0;                                 /* 801CC7D8..801CC7E0 */
    a->duration = bar;                                                           /* 801CC820 */
    a->wait = (bar / 5) * 3;                                                     /* 801CC814..801CC844 */
    Heat_ProjectileSetup(i, bar / 5);                                            /* 801CC840 */
    a->sfx_fly = 0; a->sfx_hit = 0;                                              /* 801CC84C..801CC850 */
}

static void Heat_ClearSparksAndTrail(int i)
{
    int n;
    for (n = 2; n >= 0; n--) AT(u8, g_HeatSpark + n * 0x7A, 0x78) = 0;          /* 801CCA60..801CCA7C / 801CCAC0..801CCADC */
    for (n = 31; n >= 0; n--) AT(s16, g_HeatTrail + i * 0x600 + n * 0x30, 0x20) = 0; /* 801CCA80..801CCAA8 / 801CCAE0..801CCB08 */
}

/* 801CC860 Heat_CheckArrival, Confirmed. Acts only on the judgment frame, after Game Flow D6c ran. */
void Heat_CheckArrival(u8 *self, int i)
{
    HeatSlot *a = &g_HeatSlot[i];
    int n;
    if (!g_JudgeTick) return;                                                    /* 801CC88C..801CC898 */
    if (AT(u8, g_MatchSide + g_HeatPair.dst[5] * 0x32, 0x2D) == 1) {             /* 801CC8A4..801CC8DC: HIT */
        a->result = 2; a->elapsed = 0; a->stage++;                               /* 801CC8E8..801CC8FC: 3 -> 4 */
        for (n = 0; n < 3; n++)                                                  /* 801CC904..801CC938 */
            if (AT(u8, g_HeatSpark + n * 0x7A, 0x78) == 0) { Heat_SpawnSpark(g_HeatSpark + n * 0x7A, i); break; } /* 801CC940 */
        for (n = 0; n < 3; n++)                                                  /* 801CC948..801CC978 */
            if (AT(s16, g_HeatRing + n * 0x52, 0x50) == 0) {
                Heat_SpawnRing(AT(u32, g_HeatSpark + n * 0x7A, 0), AT(u32, g_HeatSpark + n * 0x7A, 4)); /* 801CC9E4..801CCA14 */
                break;
            }
        if (*g_StageObject == 11 && g_HeatPair.dst[5] != STAGE_SIDE11) {         /* 801CC980..801CC9B0 */
            g_HeatStage11Hit = 1; g_HeatStage11Ack = 0;                          /* 801CC9B8..801CC9C4 */
        }
        Sfx_Play(0x1009, -1, -1, -1);                                            /* 801CC9C8..801CC9D8 */
        return;
    }
    if (AT(u8, g_MatchSide + self[5] * 0x32, 0x2C) == 2) {                       /* 801CCA24..801CCA4C: COUNTERED */
        Heat_SwapPair(&g_HeatPair);                                              /* 801CCA54 */
        Heat_ClearSparksAndTrail(i);
        Heat_Relaunch(self, i);                                                  /* 801CCAAC..801CCAB4 */
        return;
    }
    Heat_ClearSparksAndTrail(i);                                                 /* dodged, cancelled, or blocked */
    a->active = 0; a->result = 10; a->stage = 0;                                 /* 801CCB0C..801CCB18: SLOT FREED */
}

/* 801CCC10 Heat_StepAttack, Confirmed control flow. */
void Heat_StepAttack(u8 *self, int i)
{
    HeatSlot *a = &g_HeatSlot[i];
    int n;
    a->elapsed += g_FrameStep;                                                   /* 801CCC4C..801CCC64 */
    switch (a->stage) {
    case 1:                                                                      /* 801CCCA0 */
        a->wait -= g_FrameStep;                                                  /* 801CCCA0..801CCCAC */
        if (a->wait <= 0) {                                                      /* 801CCCB0..801CCCB4 */
            a->stage = 2;                                                        /* 801CCCC4 */
            AT(u8, g_HeatProj + i * 0x55, 0x54) = 1;                             /* 801CCCBC..801CCCDC: moving */
        }
        break;
    case 2:                                                                      /* 801CCCE0 */
        if (!a->sfx_fly) { a->sfx_fly = 1; Sfx_Play(0x1008, -1, -1, -1); }       /* 801CCCE0..801CCD04 */
        Heat_FlyProjectile(i);                                                   /* 801CCD08: progress += speed*step;
                                                                                    at 0x800: moving 0, 801CD4AC,
                                                                                    stage 3 (801CD078..801CD0A8) */
        break;
    case 3:                                                                      /* 801CCD18 */
        if (!a->sfx_hit) { a->sfx_hit = 1; Sfx_Play(0x100A, -1, -1, -1); }       /* 801CCD18..801CCD3C */
        if (a->elapsed <= a->duration) Heat_ImpactAnim(i);                       /* 801CCD40..801CCD58 */
        break;
    case 4:                                                                      /* 801CCD68: after a hit */
        for (n = 31; n >= 0; n--) {                                              /* 801CCD68..801CCDB4: trail fade */
            u8 *t = g_HeatTrail + i * 0x600 + n * 0x30;
            AT(s16, t, 0x28) -= g_FrameStep * 8;
            if (AT(s16, t, 0x28) <= 0) { AT(s16, t, 0x28) = 0; AT(s16, t, 0x20) = 0; }
        }
        for (n = 0; n < 3; n++)                                                  /* 801CCDB8..801CCDE8 */
            if (AT(u8, g_HeatSpark + n * 0x7A, 0x78) == 1) Heat_UpdateSpark(g_HeatSpark + n * 0x7A, i);
        for (n = 0; n < 3; n++)                                                  /* 801CCDEC..801CCE1C */
            if (AT(s16, g_HeatRing + n * 0x52, 0x50) == 1) Heat_UpdateRing(g_HeatRing + n * 0x52);
        break;
    }
}

/* 801CE0B4 Heat_UpdateSpark (name ours): only the cleanup statements, Confirmed. */
void Heat_UpdateSpark(u8 *spark, int i)
{
    /* phase +0x76 advances (801CE0B4..801CE0D4) */
    if (AT(s16, spark, 0x76) >= 0x400) {                                         /* 801CE0D8..801CE0E4 */
        AT(s16, spark, 0x76) = 0x400;                                            /* 801CE0F4 */
        AT(u8, spark, 0x78) = 0;                                                 /* 801CE10C: spark freed */
        g_HeatSlot[i].active = 0;                                                /* 801CE0EC..801CE110: SLOT FREED after a hit */
        g_HeatStage11Hit = 0;                                                    /* 801CE114 */
    }
    /* position/colour update (801CE118..) */
}

/* 801CCB34 Heat_UpdateAttacks, Confirmed. Called by the post-pose handler 801D0098 at 801D0160. */
void Heat_UpdateAttacks(u8 *self)
{
    int i;
    for (i = 0; i < 3; i++) {                                                    /* 801CCB6C..801CCBE8 */
        if (g_HeatSlot[i].active == 1) {                                         /* 801CCB6C..801CCB74 */
            Heat_CheckArrival(self, i);                                          /* 801CCB7C */
            if (!g_Paused) Heat_StepAttack(self, i);                             /* 801CCB84..801CCB98 */
        }
        Heat_DrawSlot(i);                                                        /* 801CCBA0 */
        if (g_HeatStage11Hit == 1 && g_HeatStage11Ack == 0)                      /* 801CCBA8..801CCBC0 */
            g_HeatStage11Ack = (u8)Stage11_Query(4, 0, 0, 8);                    /* 801CCBC8..801CCBD8 */
    }
}

/* 801CC5B4 Heat_ResetAttacks, Confirmed. From g_CharInit 801D0190 (call 801D05DC): runs when the model package
 * is installed and again on Retry (exe Match_ReplayReset 800321D8). */
void Heat_ResetAttacks(void)
{
    int i, n;
    g_HeatStage11Hit = 0;                                                        /* 801CC5B4..801CC5B8 */
    for (i = 2; i >= 0; i--) g_HeatSlot[i].active = 0;                           /* 801CC5BC..801CC5D8 (writes +0x28 back
                                                                                    from 801D13A8 = slot 2 +0) */
    for (i = 0; i < 3; i++)                                                      /* 801CC5DC..801CC624 */
        for (n = 31; n >= 0; n--) AT(s16, g_HeatTrail + i * 0x600 + n * 0x30, 0x20) = 0;
    for (i = 0; i < 3; i++) AT(u8, g_HeatProj + i * 0x55, 0x54) = 0;             /* 801CC628..801CC650 */
    for (n = 2; n >= 0; n--) AT(u8, g_HeatSpark + n * 0x7A, 0x78) = 0;           /* 801CC654..801CC670 */
    for (n = 2; n >= 0; n--) AT(s16, g_HeatRing + n * 0x52, 0x50) = 0;           /* 801CC674..801CC690 */
}

/* 801D0098 Heat post-pose handler (table 80052D78), Confirmed calls:
 *   Heat event handler 801CF4EC(actor, 0xC9 + ((frame counter 8006EE78 / 120) & 1)) (801D009C..801D00DC),
 *   801CFE0C(actor, 1 or 0) once per g_FrameStep tick (801D00E4..801D0158),
 *   Heat_UpdateAttacks(actor) (801D0160), 801CECFC(actor) (801D0168, Unknown).
 * Heat event handler 801CF4EC (table 800565DC) on the jammer path: events 1..5 (hand states, clip 74 frames 10/45),
 *   0x385 -> Game Flow Dancer_StartVibration 800976AC when actor[7] == 0 and g_GameType is 1 or 2 (801CFCB0..801CFCD8),
 *   0x386 / 0x387 -> 800976D4 / 800976DC (empty stubs in retail). */
