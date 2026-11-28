/*
 * kittyn_jammer_retail.c -- Kitty-N (character 7) JAMMER effect (the claw) in the UNTOUCHED USA retail overlays.
 *
 * RETAIL ONLY.
 *   P1 overlay: BUST2.BIN entry 99 child 1 (package sha256 c7879a35...05c9), body 0x63D4 at 0x801CC510, BSS 0x3CC
 *               to 0x801D2CB0; payload sha256 7b7de944161939158d1f5b38d0e3780a7b403b6323b7054970c8923179048eb6.
 *   P2 overlay: entry 100 child 0 (package sha256 79bb29ac...b736), body 0x3FD4 at 0x801D3B64, BSS 0x3CC to
 *               0x801D7F04; payload sha256 d4b10628d09e1866142500ccf19874e14d4aa88a27b81e54492d0ee486acf45f.
 * The P1 overlay is NOT a relocated P2 overlay (0x2400 bytes larger, 0x838 more before the claw code), so both
 * addresses are given: "P1 / P2". Listings: notes/vanilla_jammer_20261125/static/kitty_p1_full_801CC510.lst,
 * kitty_p2_full_801D3B64.lst. Written 2026-11-25; agrees with decomp/kitty/readable/kitty_claw.c (P1, same bytes:
 * the Studio baseline overlay_99_1.bin is identical to retail) and adds P2, the judgment sync and the cleanup.
 * Analysis C, not compilable. Confidence: Confirmed = read from these instructions; Likely; Unknown.
 *
 * Entry from the exe: Kitty-N's clip 74 (logical 0x6E) carries {type 0x10, frame 1, value 0}; Anim_StepClip
 * 8002AF60 -> Actor_SendAttackEvent 800306B4 -> 80056674[side*18 + 7] = 801CFAF0 / 801D690C, args
 * (actor, 0, ticks = clip ticks still to play, about one bar).
 * Per frame: exe 8002BEB4 -> 80052D78[side*19 + 7] = 801CFDA4 / 801D6BC0 -> ... -> Kitty_ClawTick (801CFE6C / 801D6C88).
 */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define AT(t, p, o) (*(t *)((u8 *)(p) + (o)))
#define g_Actors      ((u8 **)0x80060E30)
#define g_MatchSide   ((u8 *)0x8005FC18)       /* + side*0x32: +0x24 timer_0x24, +0x26 power, +0x2C state, +0x2D hit_flag_a */
#define g_JudgeTick   (*(u8 *)0x8005FBC8)
#define g_BeatIndex   (*(s16 *)0x8005F7C0)
#define g_StageObject (*(u8 **)0x8008A2C8)
#define g_SoundSlots  ((u16 *)0x8006EEE8)      /* [slot*4]: +0 0xFFFF free, +3 sound id */

typedef struct { s16 x, y, z, pad; } ShortPose;
typedef struct {                       /* P1 801D2974 / P2 801D7BC8, 0x48 bytes. Confirmed offsets */
    ShortPose origin, primary, companion;            /* +00 +08 +10 */
    s16 traveled, speed;                             /* +18 +1A */
    s32 aperture;                                    /* +1C */
    s16 aperture_speed, target_x, target_y, target_z;/* +20 +22 +24 +26 */
    s32 unknown_28, wait, down, hold, close, after;  /* +28 +2C +30 +34 +38 +3C */
    s16 phase, pad42;                                /* +40 (P1 801D29B4 / P2 801D7C08) */
    s8  active, rebound;                             /* +44 (801D29B8 / 801D7C0C), +45 (801D29B9 / 801D7C0D) */
    u8  pad46[2];
} Claw;
typedef struct {                       /* P1 801D29C4 / P2 801D7C18. Confirmed */
    u8 *owner, *owner_companion, *target, *target_companion;
    s16 generation;                    /* +10 (801D29D4 / 801D7C28): last seen attack_power */
    s16 duration;                      /* +12 (801D29D6 / 801D7C2A) */
} ClawOwner;

/* Per-slot globals (P1 / P2). Confirmed addresses. */
#define CLAW         (*(Claw *)0x801D2974)        /* P2 0x801D7BC8 */
#define OWNER        (*(ClawOwner *)0x801D29C4)   /* P2 0x801D7C18 */
#define g_ClawCounter     (*(s16 *)0x801D2CA4)    /* P2 0x801D7EF8 */
#define g_ClawStage11Done (*(s8 *)0x801D2CA6)     /* P2 0x801D7EFA */
#define g_ClawStage11Arg  (*(u8 *)0x801D2CA7)     /* P2 0x801D7EFB */
#define g_ClawInhibit     (*(s8 *)0x801D2CA8)     /* P2 0x801D7EFC: no new claw while set */
#define g_ClawLastBeat    (*(s16 *)0x801D2CAA)    /* P2 0x801D7EFE */
#define g_ClawSoundSlot   (*(s16 *)0x801D2CAC)    /* P2 0x801D7F00 */
#define g_ClawTargetYOff  (*(s16 *)0x801D2CAE)    /* P2 0x801D7F02 */

int  Sfx_Play(int id, int a, int b, int c);       /* 8002D230 */
void Sfx_StopSlot(int slot);                      /* 8002D2DC */
void Kitty_ClawInitTargetEffects(u8 *attacker);   /* 801CEE68 / 801D5C84, Likely */
void Kitty_ClawAdvance(u8 *owner);                /* 801CE068 / 801D4E84: phase switch, tables 801CC6C8 / 801D3CF8 */
void Stage11_Event(int e);                        /* 801E3C1C (stage-11 overlay) */

/* 801CD988 / 801D47A4 Kitty_ClawInitOwner, Confirmed. */
void Kitty_ClawInitOwner(u8 *attacker, ClawOwner *r)
{
    r->owner            = g_Actors[attacker[5] * 2];
    r->owner_companion  = g_Actors[attacker[5] * 2 + 1];
    r->target           = g_Actors[(attacker[5] ^ 1) * 2];
    r->target_companion = g_Actors[(attacker[5] ^ 1) * 2 + 1];
}

/* 801CDA04 / 801D4820 Kitty_ClawSwapOwner (name ours), Confirmed: exchange owner pair and target pair. */
void Kitty_ClawSwapOwner(ClawOwner *r)
{
    u8 *a = r->owner, *b = r->owner_companion;                                   /* 801CDA04, 801CDA14 */
    r->owner = r->target; r->owner_companion = r->target_companion;              /* 801CDA08..801CDA1C */
    r->target = a; r->target_companion = b;                                      /* 801CDA10, 801CDA24 */
}

/* 801CDA28 / 801D4844 Kitty_ClawReset (name ours), Confirmed. Called from g_CharInit 801CFE94 (801D0014) /
 * 801D6CB0 (801D6E30): on install and on every Retry (exe Match_ReplayReset 800321D8). */
void Kitty_ClawReset(void)
{
    /* origin/primary/companion/traveled/speed/aperture/aperture_speed/wait/phase = 0 (801CDA28..801CDA6C) */
    CLAW.phase = 0;                                                              /* 801CDA6C */
    OWNER.generation = 0;                                                        /* 801CDA74 */
    g_ClawCounter = 0;                                                           /* 801CDA7C */
    CLAW.active = 0;                                                             /* 801CDA84 */
    g_ClawInhibit = 0;                                                           /* 801CDA8C */
    g_ClawLastBeat = 0;                                                          /* 801CDA9C */
    g_ClawTargetYOff = 0x235;                                                    /* 801CDAA0..801CDAA4 */
    if (*g_StageObject == 11) g_ClawTargetYOff = 0x4EA;                          /* 801CDAA8..801CDAB8 */
    if (*g_StageObject == 5)  g_ClawTargetYOff = 0x15A;                          /* 801CDABC..801CDACC */
}

/* 801CDAD8 / 801D48F4 Kitty_ClawStart, Confirmed (P1 instruction addresses). */
void Kitty_ClawStart(u8 *attacker, u32 ticks)
{
    Claw *c = &CLAW;
    u8 *target, *comp;
    s32 q, rem;
    if (g_ClawLastBeat < g_BeatIndex) {                                          /* 801CDAEC..801CDB0C */
        if (g_BeatIndex - g_ClawLastBeat >= 5) g_ClawInhibit = 0;                /* 801CDB14..801CDB24 */
        g_ClawLastBeat = g_BeatIndex;                                            /* 801CDB28 */
    }
    if (g_ClawInhibit) return;                                                   /* 801CDB2C..801CDB34 */
    Kitty_ClawInitOwner(attacker, &OWNER);                                       /* 801CDB3C..801CDB44 */
    OWNER.duration = (s16)ticks;                                                 /* 801CDB50 */
    target = g_Actors[(attacker[5] ^ 1) * 2];                                    /* 801CDB54..801CDB68 */
    c->target_x = AT(s16, target, 0x810);                                        /* 801CDB70..801CDB78 */
    c->target_y = AT(s16, target, 0x814);                                        /* 801CDB7C..801CDB84 */
    c->target_z = AT(s16, target, 0x818);                                        /* 801CDB88, 801CDBAC */
    c->origin.x = c->primary.x = c->target_x;                                    /* 801CDB90..801CDB94 */
    c->origin.y = c->primary.y = c->target_y + 1500;                             /* 801CDB8C, 801CDB9C..801CDBA0 */
    c->origin.z = c->primary.z = c->target_z;                                    /* 801CDBB0..801CDBB4 */
    c->traveled = 0;                                                             /* 801CDBA8 */
    if (*g_StageObject == 11 && target[4] == 11)                                 /* 801CDBB8..801CDBD0 */
        c->origin.y = c->primary.y = c->target_y + 3000;                         /* 801CDBD4..801CDBDC */
    comp = g_Actors[(attacker[5] ^ 1) * 2 + 1];                                  /* 801CDBE0..801CDBF4 */
    if (comp && comp[0]) {                                                       /* 801CDBFC..801CDC0C */
        c->target_x = AT(s16, comp, 0x810); c->target_y = AT(s16, comp, 0x814);  /* 801CDC14..801CDC28 */
        c->target_z = AT(s16, comp, 0x818);                                      /* 801CDC2C, 801CDC3C */
        c->companion.x = c->target_x; c->companion.y = c->target_y + 1500;       /* 801CDC30..801CDC38 */
        c->companion.z = c->target_z;                                            /* 801CDC40 */
    }
    q = ticks >> 2;                                                              /* 801CDC44 */
    c->wait = q * 3;                                                             /* 801CDC48..801CDC4C, 801CDC64 */
    rem = (s32)(ticks - q * 3);                                                  /* 801CDC50 */
    q = rem / 4;                                                                 /* 801CDC60..801CDC6C (toward zero) */
    c->aperture = 0x18B;                                                         /* 801CDC58..801CDC5C */
    c->down = q + 13; c->after = q - 7; c->hold = q - 15; c->close = q + 15;     /* 801CDC70..801CDCAC */
    c->speed = (c->origin.y - (c->target_y + g_ClawTargetYOff)) / c->down;       /* 801CDC78..801CDC8C, 801CDCC0 */
    c->aperture_speed = 0x18B / c->close;                                        /* 801CDCBC..801CDCE0 */
    c->phase = 0;                                                                /* 801CDCE8 */
    c->rebound = -1;                                                             /* 801CDCEC */
    OWNER.generation = 0;                                                        /* 801CDCF8 */
    g_ClawCounter = 0;                                                           /* 801CDD00 */
    c->active = 1;                                                               /* 801CDD08: CLAW SPAWNED */
    Kitty_ClawInitTargetEffects(attacker);                                       /* 801CDD04 */
    if (*g_StageObject == 11) {                                                  /* 801CDD0C..801CDD1C */
        Stage11_Event(2); g_ClawStage11Done = -1; g_ClawStage11Arg = 0;          /* 801CDD24..801CDD38 */
    }
    Sfx_Play(0x170A, -1, -1, -1);                                                /* 801CDD3C..801CDD4C */
    if (g_SoundSlots[g_ClawSoundSlot * 4] != 0xFFFF &&                           /* 801CDD50..801CDD70 */
        g_SoundSlots[g_ClawSoundSlot * 4 + 3] == 0x170C)                         /* 801CDD78..801CDD80 */
        Sfx_StopSlot(g_ClawSoundSlot);                                           /* 801CDD88 */
}

/* 801CFAF0 / 801D690C Kitty_AttackEvent, Confirmed: (actor, value, ticks) -> Kitty_ClawStart(actor, ticks). */
void Kitty_AttackEvent(u8 *actor, int value, u32 ticks)
{
    Kitty_ClawStart(actor, ticks);                                               /* 801CFAF4..801CFB04 / 801D6910..801D6920 */
    (void)value;
}

/* 801CE848 / 801D5664 Kitty_ClawSyncAttack, Confirmed. Runs on the judgment frame (after Game Flow D6c). */
void Kitty_ClawSyncAttack(u8 *self)
{
    u8 *tgt_side = g_MatchSide + OWNER.target[5] * 0x32;                         /* 801CE854..801CE8A0 */
    u8 *own = g_MatchSide + self[5] * 0x32;                                      /* 801CE8EC..801CE908 */
    if (AT(u8, tgt_side, 0x2D) != 1) {                                           /* 801CE8A4..801CE8AC: not hit */
        CLAW.rebound = 1;                                                        /* 801CE8C4: claw comes back empty */
        g_ClawInhibit = 0;                                                       /* 801CE8CC */
    } else {
        CLAW.rebound = 0;                                                        /* 801CE8E0: victim is carried */
        g_ClawInhibit = 1;                                                       /* 801CE8E4 (stores hit_flag_a == 1) */
    }
    if (OWNER.generation < AT(s16, own, 0x26)) {                                 /* 801CE90C..801CE91C: power rose */
        u8 st = AT(u8, own, 0x2C);                                               /* 801CE924..801CE928 */
        if (st == 2) {                                                           /* 801CE92C..801CE930: countered */
            Kitty_ClawSwapOwner(&OWNER);                                         /* 801CE938..801CE93C */
            CLAW.rebound = 2;                                                    /* 801CE950 */
            CLAW.phase = -1;                                                     /* 801CE948..801CE954 */
            OWNER.duration = AT(s16, own, 0x24);                                 /* 801CE958..801CE980: timer_0x24 */
            CLAW.wait = (OWNER.duration >> 2) * 3;                               /* 801CE984..801CE9A8 */
            if (g_ClawLastBeat < g_BeatIndex) {                                  /* 801CE990..801CE9A4 */
                if (g_BeatIndex - g_ClawLastBeat >= 7) g_ClawInhibit = 0;        /* 801CE9AC..801CE9BC */
                g_ClawLastBeat = g_BeatIndex;                                    /* 801CE9C0 */
            }
        }
        OWNER.generation = AT(s16, own, 0x26);                                   /* 801CE9C4..801CE9EC (only when power
                                                                                    rose: 801CE91C skips to 801CE9F0) */
    }
}

/* 801CE014 / 801D4E30 Kitty_ClawTick, Confirmed. From the post-pose handler 801CFDA4 (801CFE6C) / 801D6BC0 (801D6C88). */
void Kitty_ClawTick(u8 *self)
{
    if (CLAW.active == 0) return;                                                /* 801CE018..801CE024 */
    if (g_JudgeTick == 1) Kitty_ClawSyncAttack(self);                            /* 801CE02C..801CE044 */
    Kitty_ClawAdvance(OWNER.owner);                                              /* 801CE04C..801CE050 */
}

/* 801CE068 / 801D4E84 Kitty_ClawAdvance, Likely (phase bodies not decompiled). Switch on phase+1 < 9 through
 * 801CC6C8 = {801CE0F0, 801CE198, 801CE1C8, 801CE2CC, 801CE3A4, 801CE4D8, 801CE56C, 801CE5E4, 801CE75C}
 * (P2 801D3CF8 = {801D4F0C, 801D4FB4, 801D4FE4, 801D50E8, 801D51C0, 801D52F4, 801D5388, 801D5400, 801D5578}).
 * CLAW.active = 0 (the claw object ends) at:
 *   801CE5D0 / 801D53EC  phase 5: claw raised to Y 0xAF0 (retracted)                       Confirmed site, meaning Likely
 *   801CE750 / 801D556C  phase 6: end of the hold that writes the victim/companion anchors  Confirmed site, meaning Likely
 *   801CE824 / 801D5640  stage 11 only, when the stage overlay query 801E3C78 returns 1     Confirmed site
 * Victim side (exe): clip 0xCB = physical 91 (loops) then 93; when 93 starts the exe restores the victim's
 * root word +0x14BC from +0x1528 (Actor_RequestClip 8002883C..80028858). */
