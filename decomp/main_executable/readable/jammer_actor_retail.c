/*
 * jammer_actor_retail.c -- main-executable side of a JAMMER (attack 0x6E) in the UNTOUCHED USA retail game:
 * clip request, clip event dispatch to the character overlay, per-frame character callbacks and the exe-owned
 * hit/counter effects on the victim.
 *
 * RETAIL ONLY: SLUS_011.59 sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab
 * (load 80010000, file offset 0x800). Listings: notes/vanilla_jammer_20261125/static/exe_*.lst.
 * Written 2026-11-25. Analysis C, not compilable, not an installed replacement. Only the branches on the jammer
 * path are reconstructed; omitted branches are named. Every statement cites retail instruction addresses.
 * Confidence: Confirmed = read from these instructions; Likely = role inferred; Unknown = not established.
 * Map: notes/vanilla_jammer_20261125/STATIC_MAP.md.
 *
 * Actor (dancer object, *0x80060E30 + side*8; companion at +4). Offsets used here:
 *   +0..+2 visibility/activity flags (sound events need all three nonzero)  Likely
 *   +4 character id, +5 side (bit 1 = companion), +6 costume flag, +7 0 = human/vibration allowed   Confirmed
 *   +0x810/+0x814/+0x818 position (read by overlays)                         Confirmed (use)
 *   +0x828 u16 frame count per physical clip (filled by 80012440 from clip+4) Confirmed
 *   +0x82C event-record pointer per physical clip (80012490: clip + w0 + u32(clip + w0))  Confirmed
 *   +0x14BC / +0x1528 root word / its spawn copy (restored when tail clip 93 starts)  Likely
 *   +0x154C physical clip, +0x1550 previous clip, +0x1554 current frame       Confirmed
 *   +0x15A0 effect block: 8 particles x 0x30; +0x171F live byte, +0x1720 sfx handle, +0x1722 variant,
 *           +0x1723 sfx started, +0x1724 effect id, +0x1726 effect duration  Confirmed (offsets), roles Likely
 * Animation controller (0x4C), 80060CC8 + side*0x98 (main) and +0x4C (companion):
 *   +0 actor, +6/+8 blend steps, +0x10 frame fraction (4.28), +0x14 step, +0x18 frames left (-1 = free run),
 *   +0x1C clip_param copy, +0x20 ticks remaining of clip_param, +0x40 follow-up index, +0x44 follow-up timer,
 *   +0x48 saved param                                                       Confirmed (stores), roles Likely
 */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef int s32; typedef unsigned int u32;
#define AT(t, p, o) (*(t *)((u8 *)(p) + (o)))

#define g_GameType  (*(s16 *)0x8005E6A4)
#define g_FrameStep (*(u32 *)0x8006EE8C)
#define g_Paused    (*(u8 *)0x8005E7C4)
#define g_SfxSide   (*(s16 *)0x80080676)
typedef void (*AttackFn)(u8 *actor, int value, s32 ticks);
typedef void (*ActorFn)(u8 *actor);
#define AttackEventTable ((AttackFn *)0x80056674)  /* [side 2][char 18]: Heat P1 801CFDE4, P2 801D7438;
                                                       Kitty-N P1 801CFAF0, P2 801D690C. Confirmed */
#define PrePoseTable     ((ActorFn *)0x80052CE0)   /* [side][19]  Confirmed (call site) */
#define PostPoseTable    ((ActorFn *)0x80052D78)   /* [side][19]: Heat 801D0098/801D76EC, Kitty 801CFDA4/801D6BC0 */
#define ClipMap100       ((u8 *)0x80052B94)        /* [logical] for 100..199: 0x6E -> 74 */
#define ReactHead        ((u8 *)0x80052C5C)        /* [logical-200]: 0xCA -> 89, 0xCB -> 91 */
#define ReactTail        ((u8 *)0x80052C64)        /* [logical-200]: 0xCA -> 90, 0xCB -> 93 */

void Actor_SendEvent(u8 *actor, int event);        /* 80030600 Confirmed */
int  Sfx_Play(int id, int a, int b, int c);        /* 8002D230 Confirmed */
int  Sfx_PlayInSlot(int slot, int id, int a, int b, int c); /* 8002D050 Likely */
void Anim_FitStep(u8 *ctrl);                       /* 8002AA5C Likely: step so the clip fills ctrl+0x20 */
void Actor_PoseAndCallbacks(u8 *ctrl);             /* 8002BEB4, below */
void Effect_StartHitA(u8 *actor);                  /* 8001A640 Likely */
void Effect_StartCounterRing(u8 *actor);           /* 80018BE0 Likely */
void Effect_UpdateHitA(u8 *actor);                 /* 8001A8AC, below */
void Effect_UpdateCounterRing(u8 *actor);          /* 80018DD8 Likely */
void Debug_Fail(int a, int b);                     /* 8004B64C Unknown (called with 0x50, 0x18B) */

/* ------------------------------------------------------------------------------------------------------
 * 800306B4 Actor_SendAttackEvent (name ours), Confirmed. Only caller: Anim_StepClip 8002AF60.
 * ------------------------------------------------------------------------------------------------------ */
void Actor_SendAttackEvent(u8 *actor, int value, s32 ticks)
{
    AttackEventTable[actor[5] * 18 + actor[4]](actor, value, ticks);           /* 800306B8..800306EC */
}

/* ------------------------------------------------------------------------------------------------------
 * 8002ABA8 Anim_StepClip (name ours), called by Actor_RequestClip (800288C4 and the paired-actor calls).
 * Confirmed for the statements below; 8002AA5C, the companion/root code (8002B25C..8002B3D0) omitted.
 * ------------------------------------------------------------------------------------------------------ */
void Anim_StepClip(u8 *ctrl, int mode, int phys, int speed, s32 clip_param)
{
    u8 *actor = AT(u8 *, ctrl, 0);                                               /* 8002ABE0 */
    u32 old_frame, i;
    const u16 *ev;
    if (actor == 0 || actor[4] == 0xFF) return;                                  /* 8002ABE8..8002ABF8 */
    old_frame = AT(u32, actor, 0x1554);                                          /* 8002AC08 */
    for (i = 0; i < g_FrameStep; i++) {                                          /* 8002AC0C..8002AC78 */
        AT(u32, ctrl, 0x10) += AT(u32, ctrl, 0x14);                              /* 8002AC20..8002AC30 */
        AT(u32, actor, 0x1554) += AT(u32, ctrl, 0x10) >> 28;                     /* 8002AC34..8002AC40 */
        AT(u32, ctrl, 0x10) &= 0x0FFFFFFF;                                       /* 8002AC44..8002AC54 */
        if (AT(s32, ctrl, 0x18) != -1 && --AT(s32, ctrl, 0x18) == 0)             /* 8002AC48..8002AC60 */
            Anim_FitStep(ctrl);                                                  /* 8002AC64 */
    }
    AT(s32, ctrl, 0x20) -= g_FrameStep;                                          /* 8002AC80..8002AC90 */

    /* clip event records of the CURRENT clip (before a new clip is installed below) */
    if (actor[5] < 2 || g_GameType == 5) {                                       /* 8002AC94..8002ACB4 */
        const u8 *rec = AT(u8 **, actor, 0x82C)[AT(u32, actor, 0x154C)];         /* 8002ACB8..8002ACC8 */
        ev = (const u16 *)(rec + 4 + 2 * *(const u16 *)(rec + 2));               /* 8002ACD0..8002ACE0 */
        for (; ev[0] != 0; ev += 3) {                                            /* 8002ACE4, 8002AF78..8002AF80 */
            u16 type = ev[0], frame = ev[1], value = ev[2];
            int due = old_frame < frame && AT(u32, actor, 0x1554) >= frame;     /* e.g. 8002AD34..8002AD54 */
            switch (type) {
            case 1:                                                              /* 8002AD34..8002AD68 */
                if (due) Actor_SendEvent(actor, value);                          /* hand swaps, 0x385 vibration */
                break;
            case 2:                                                              /* 8002AD70..8002AE68 */
                if (actor[0] && actor[1] && actor[2] && due) {
                    /* costume flag actor[6]: 0x1400/0x1401/0x1800/0x1801 -> +2 (8002ADC8..8002AE2C) */
                    g_SfxSide = actor[5] ? 1 : -1;                               /* 8002AE3C..8002AE54 */
                    Sfx_Play(value, -1, -1, -1);                                 /* 8002AE58..8002AE64 */
                }
                break;
            case 3:                                                              /* 8002AE70..8002AF10 */
                if (actor[0] && actor[1] && actor[2] && due && value != 0xFFFF) {
                    g_SfxSide = actor[5] ? 1 : -1;                               /* 8002AED8..8002AEF0 */
                    Sfx_PlayInSlot(actor[5] + 0x11, value, -1, -1, -1);          /* 8002AEF4..8002AF0C */
                }
                break;
            case 0x10:                                                           /* 8002AF18..8002AF64: THE JAMMER EFFECT */
                if (due && (u16)(g_GameType - 3) >= 2)                           /* not Practice (3) nor type 4 */
                    Actor_SendAttackEvent(actor, value, AT(s32, ctrl, 0x20));    /* 8002AF58..8002AF64 */
                break;
            default:
                Debug_Fail(0x50, 0x18B);                                         /* 8002AF70..8002AF74 */
            }
        }
    }
    /* end of clip: loop (record byte +5 == 0) or hold the last frame (8002AF88..8002AFF0). Clip 89 (head of the
     * 0xCA reaction) has byte +5 = 1 (holds); 74, 90, 91, 93 have 0 (loop) -- static/clip_events.py data. */
    {
        u32 n = AT(u16 *, actor, 0x828)[AT(u32, actor, 0x154C)];
        if (AT(u32, actor, 0x1554) >= n) {
            const u8 *rec = AT(u8 **, actor, 0x82C)[AT(u32, actor, 0x154C)];
            AT(u32, actor, 0x1554) = rec[5] == 0 ? AT(u32, actor, 0x1554) % n : n - 1;
        }
    }
    if (mode != 0) {                                                             /* 8002AFF4 */
        AT(u32, actor, 0x154C) = phys;                                           /* 8002AFFC..8002B004 */
        AT(s32, ctrl, 0x1C) = clip_param;                                        /* 8002B008 */
        AT(s32, ctrl, 0x20) = clip_param;                                        /* 8002B00C: becomes the 'ticks' of
                                                                                    the attack event */
        AT(u8, ctrl, 0x0A) = 0; AT(u8, ctrl, 0x0B) = 0;                          /* 8002B010..8002B014 */
        /* start-of-clip actor events 1, 4, 0x12D (+ per-character set, jump table 80010CE0) when ctrl+0x0D == 0
         * (8002B018..8002B164). Mode 1 (the jammer request) and 3: frame 0 (8002B1EC) and ctrl+0x10 = 0
         * (8002B1F4); modes 2/4 keep old_frame % frames (8002B1AC..8002B1DC, 8002B1F8..8002B230). */
        AT(u32, actor, 0x1554) = 0;
        AT(u32, ctrl, 0x10) = 0;
        AT(u32, ctrl, 0x24) = AT(u32, actor, 0x1554);                            /* 8002B234..8002B23C */
        if (clip_param <= 0) {                                                   /* 8002B238 */
            AT(s32, ctrl, 0x14) = -clip_param;                                   /* 8002B240..8002B248: natural rate */
            AT(s32, ctrl, 0x18) = -1;                                            /* 8002B250 */
        } else
            Anim_FitStep(ctrl);                                                  /* 8002B254 */
    }
    /* 8002B25C..8002B3D0: previous-clip bookkeeping, root rebase 8002A7DC, clamp 8002A858 (omitted) */
    Actor_PoseAndCallbacks(ctrl);                                                /* 8002B3D4 */
}

/* ------------------------------------------------------------------------------------------------------
 * 80027B10 Actor_RequestClip, Likely overall; the branches used by the jammer path are Confirmed.
 * Shown: logical 0x6E (attacker), 0xCA/0xCB (victim), 0xAC (counter), mode 0 follow-up.
 * ------------------------------------------------------------------------------------------------------ */
void Actor_RequestClip_JammerExcerpt(u8 *ctrl, int mode, int logical, int speed, s32 clip_param)
{
    u8 *actor = AT(u8 *, ctrl, 0);                                               /* 80027B58 */
    int phys = -1;
    if (mode == 0) {                                                             /* 80027C38 -> 800287B0 */
        if (AT(s32, ctrl, 0x44) > 0 && (AT(s32, ctrl, 0x44) -= g_FrameStep) <= 0) {   /* 800287B0..800287D0 */
            /* follow-up of a 200..299 reaction (not after walk-in clips 0x45/0x46 or 0x84/0x85) */
            phys = ReactTail[AT(u8, ctrl, 0x40)];                                /* 80028820..80028834: 90 / 93 */
            clip_param = (s32)0xF8000000; mode = 1;                              /* 8002881C, 8002880C */
            if (phys == 0x5D) {                                                  /* 80028838..8002883C */
                AT(s32, actor, 0x14BC) = AT(s32, actor, 0x1528);                 /* 80028844..8002884C: Kitty-N tail */
                /* same for the companion actor if present (80028848..80028858) */
            }
        }
        Anim_StepClip(ctrl, mode, phys, speed, clip_param);                      /* 800288B4..800288C4 */
        return;
    }
    if (mode == 5) mode = 1; else AT(s32, ctrl, 0x44) = 0;                       /* 80027C3C..80027C50 */
    AT(u16, ctrl, 6) = 0x400; AT(u16, ctrl, 8) = 0x100;                          /* 80027C54..80027C68 */
    if (logical >= 100 && logical < 200) {                                       /* 80027D24..80027D5C */
        /* 0x6A, 0xA0..0xA4, 0xB4..0xB9, 0xBE..0xC3 handled first (not on this path) */
        phys = ClipMap100[logical];                                              /* 80028090..80028098:
                                                                                    0x6E -> 74, 0xAA -> 75,
                                                                                    0xAB -> 76, 0xAC -> 77, 0x7B -> 78 */
    } else if (logical >= 200 && logical < 300) {                                /* 80028150..80028154 */
        u8 i = (u8)(logical + 0x38);                                             /* 80028158: = logical - 200 */
        AT(u8, ctrl, 0x40) = i;                                                  /* 80028160 */
        phys = ReactHead[i];                                                     /* 80028168, 80028190: 89 / 91 */
        AT(s32, ctrl, 0x44) = clip_param - 2 * AT(u16 *, actor, 0x828)[ReactTail[i]]; /* 80028174..800281A0 */
        if (AT(s32, ctrl, 0x44) <= 0) AT(s32, ctrl, 0x44) = 1;                   /* 8002819C..800281A8 */
        clip_param = (s32)0xF8000000;                                            /* 800281B0: natural rate */
    }
    /* walk-in insertion (8002830C..80028510) applies only to physical 0, 2..6, 0x47, 0x4F (and 0x36..0x42 for
     * ids 10/14), so not to 74/77/89/91; Capoeira/Chichi (10/14) paired code skipped for Heat/Kitty-N. */
    Anim_StepClip(ctrl, 1, phys, speed, clip_param);                             /* 800288B4..800288C8 */
}

/* ------------------------------------------------------------------------------------------------------
 * 8002BEB4 Actor_PoseAndCallbacks (name ours): only the character callbacks and the effect update.
 * ------------------------------------------------------------------------------------------------------ */
void Actor_PoseAndCallbacks(u8 *ctrl)
{
    u8 *actor = AT(u8 *, ctrl, 0);
    if (!g_Paused) {                                                             /* 8002C048..8002C054 (else -> 8002C350) */
        /* 8002BADC(actor) (8002C05C) */
        if (actor[5] < 2)
            PrePoseTable[actor[5] * 19 + actor[4]](actor);                       /* 8002C064..8002C0AC */
    }
    /* pose build and draw, companion handlers for ids 10/14 etc. (8002C0B8..8002C710), omitted */
    if (!g_Paused && actor[5] < 2)
        PostPoseTable[actor[5] * 19 + actor[4]](actor);                          /* 8002C714..8002C76C:
                                                                                    Heat_UpdateAttacks / Kitty_ClawTick */
    if (!g_Paused) Actor_UpdateEffect(actor);                                    /* 8002C7A8..8002C7BC */
}

/* ------------------------------------------------------------------------------------------------------
 * 80019AE0 Actor_StartEffect, Confirmed (jump table 80010198 over id-1 < 21).
 * Jammer path: HitReactionFx[attacker] on the victim (Heat -> 1; Kitty-N -> none), 0x15 on a counter.
 * ------------------------------------------------------------------------------------------------------ */
void Actor_StartEffect(u8 *actor, u16 id)
{
    AT(u16, actor, 0x1724) = id;                                                 /* 80019AEC..80019AF4 */
    switch (id) {
    case 1:  Effect_StartHitA(actor); break;                                     /* 80019B2C */
    case 0x15: Effect_StartCounterRing(actor); break;                            /* 80019B8C */
    default: break;  /* 2, 3, 10..19: other effects (streaks), not on this path */
    }
}

/* 80019BA4 Actor_UpdateEffect (name ours), Confirmed dispatch (jump table 800101F0 over id-1 < 21). */
void Actor_UpdateEffect(u8 *actor)
{
    u16 id = AT(u16, actor, 0x1724);                                             /* 80019BBC */
    if (id == 0) return;                                                         /* 80019BC4 */
    /* camera matrix setup 8002CFCC / 8004572C / 80045F4C / 80045FDC (80019BCC..80019BF4) */
    if (id == 1)    Effect_UpdateHitA(actor);                                    /* 80019C34 */
    if (id == 0x15) Effect_UpdateCounterRing(actor);                             /* 80019CFC; it clears +0x1724 through
                                                                                    80019470 (80019660), Likely */
}

/* 8001A8AC Effect_UpdateHitA (name ours): only the lifetime statements. Likely. */
void Effect_UpdateHitA(u8 *actor)
{
    u8 *fx = actor + 0x15A0;
    /* per particle (8 x 0x30): step unless paused (8001AA40..8001AD24), draw (8001AD60..8001B2D8) */
    if (AT(u8, fx, 0x183) == 0) {                                                /* 8001B154..8001B15C */
        AT(s16, fx, 0x180) = Sfx_Play(0x0E, -1, -1, -1);                         /* 8001B164..8001B178 */
        AT(u8, fx, 0x183) = 1;                                                   /* 8001B17C..8001B180 */
    }
    /* sound slot finished (8006EEE8[slot*8] == 0xFFFF) -> +0x183 = 0 (8001B188..8001B1AC) */
    if (AT(u8, fx, 0x17F) == 0)                                                  /* 8001B2DC..8001B2E4 */
        AT(u16, fx, 0x184) = 0;                                                  /* 8001B2EC: actor+0x1724, effect over */
}

/* 80019D18 Actor_ClearEffect (name ours), Confirmed: called by Match_ReplayReset on Retry. */
void Actor_ClearEffect(u8 *actor) { AT(u16, actor, 0x1724) = 0; }                /* 80019D18..80019D1C */
