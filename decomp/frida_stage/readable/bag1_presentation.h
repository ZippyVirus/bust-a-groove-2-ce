/* Shared BAG1 stage presentation. Both the enabled Frida camera and Hamm's
 * guarded camera pre-hook compile these exact helpers. Requires R/u8/u32/s16/s32
 * and the two native banner declarations from the including translation unit. */
#ifndef BAG1_PRESENTATION_LINKAGE
#define BAG1_PRESENTATION_LINKAGE static
#endif
/* Exe_FrameUpdateA selects 1=P1, 2=P2, 3=both. The native mode-2 camera
 * applies its attacker target and easing BEFORE the stage's final callback.
 * Do not overwrite that pose with the ordinary BAG1 director. */
#define BAG1_ATTACK_CAMERA_ACTIVE() (R(u8,0x8005E525) != 0)
#ifdef BAG1_PRESENTATION_EXTERNAL
extern void Bag1Stage_ReadyGoDraw(void), Bag1Stage_ApplyFraming(void);
#else
BAG1_PRESENTATION_LINKAGE void Bag1Stage_ReadyGoDraw(void)
{
    /* The native banner branch needs beats inside a nonplayable intro.
     * Frida starts commands at beat zero: display the same sprites during
     * the last four beat-lengths of XA pre-roll. No chart/score shift. */
    int remaining = R(s16,0x8005F7E0) - R(s32,0x8008A354);
    /* Only before the first dance beat (g_FlowStep 0..2). Fever Time restarts
     * the XA clock, which reopened this window under its banner (2026-10-29). */
    if (R(s32,0x8005E7BC) < 3 && R(s16,0x8005FBCC) == 0 && remaining > 0 &&
        remaining <= R(s16,0x8005F7E8)-R(s16,0x8005F7E0)) {
        if (remaining <= R(s16,0x8005F7E2)-R(s16,0x8005F7E0))
            Hud_DrawBanner_80092B28();
        else
            Hud_DrawBanner_80092A10();
    }
}
#endif

static __attribute__((noinline,unused)) void Bag1Stage_StartNeutral(void)
{
    int remaining = R(s16,0x8005F7E0) - R(s32,0x8008A354);
    /* New CE: zero-intro charts have no preceding intro judgment to queue
     * logical Neutral (0). Native Match_UpdateFrame's camera callback runs
     * before its request flush, so queue through that existing path. Never
     * replace a pending/forced move, or a dancer already leaving idle (71).
     * Physical clip 0 becomes the once-only guard; replay restores idle. */
    if (R(s32,0x8005E7BC) == 3 && R(s16,0x8005FBCC) == 0 &&
        (unsigned)R(s16,0x8005E6A4) <= 3 &&
        R(s16,0x8005F7C0) > 0 && remaining <= 0 &&
        R(s32,0x8008A354) < R(s16,0x8005F7E6)) {
        int side;
        for (side=0; side<2; ++side) {
            u32 actor = R(u32,0x80060E30u+side*8);
            if (R(s16,0x8005E6A4)==3 && side!=R(u8,0x8005FBB8)) continue;
            if (actor && R(s32,actor+0x154C)==71 &&
                R(s16,0x8005E300u+side*36)<0 &&
                R(s16,0x8005FC18u+side*50)<0) {
                R(s16,0x8005E300u+side*36)=0;
                R(s32,0x8005E304u+side*36)=
                    R(s16,0x8005F7E8)-R(s16,0x8005F7E0);
            }
        }
    }
}

#ifdef BAG1_SCALE_EXTERNAL
extern void Bag1Stage_ApplyActorScale(u32 actor);
#else
BAG1_PRESENTATION_LINKAGE __attribute__((noinline))
void Bag1Stage_ApplyActorScale(u32 actor)
{
    int axis, id, native, y, scaled_y, delta;
    /* Cold-booted BAG1 Frida demo: both actors use scale 132 and anchors
     * -784/+784. BAG2 installs 85 and -520/+520. Camera and stage geometry
     * already match BAG1. Adopt those actor defaults only on this stage.
     * Actor_BindData uses the per-id byte table at 80052C7C. Most dancers
     * are NOT 85 (Hiro 92, Bi-O 98, Columbo 26). Preserve that normalization
     * while applying the same 132/85 framing ratio to every dancer, including
     * companions. Base scale is the once-only guard, independent of temporary
     * attack scaling. Replay reset restores current from the corrected base.
     */
        /* Native ids above 17 (Pinky 21) are real: the relink retargets the
         * 80052C7C read to the moved table at capacity 32 (native_tables). */
        id = R(u8,actor+4);
        if (id >= 32) return;
        native = R(u8,0x80052C7Cu+id);
        /* Native companion objects have their own bind-time overrides. */
        if (R(u8,actor+5)>1) {
            if (id==6) native=47;
            if (id==14) native=60;
        }
        if (R(s32,actor+0x1514)==native && R(s32,actor+0x1518)==native &&
            R(s32,actor+0x151C)==native) {
            for (axis=0; axis<3; ++axis) {
                R(s32,actor+0x14E4u+axis*4)=
                    (R(s32,actor+0x14E4u+axis*4)*132+42)/85;
                R(s32,actor+0x1514u+axis*4)=(native*132+42)/85;
            }
            /* Native Y offsets compensate for a model's origin. Scaling the
             * mesh without the offset lifts McLoad, H-Kong and companions.
             * Move current, permanent and spawn Y together, once per bind. */
            y = R(s32,actor+0x1528);
            scaled_y = (y*132+(y<0 ? -42 : 42))/85;
            delta = scaled_y-y;
            R(s32,actor+0x1528) = scaled_y;
            R(s32,actor+0x14BC) += delta;
            R(s32,actor+0x814) += delta;
            /* Actor_InitTransform (8002B40C) derives these model offsets
             * from the bind scale. The camera reads +1538 as dancer height.
             * Keep that geometry consistent with the enlarged mesh, once. */
            for (axis=0; axis<3; ++axis)
                R(s32,actor+0x1534u+axis*4)=
                    (R(s32,actor+0x1534u+axis*4)*132)/85;
        }
}
#endif

#ifndef BAG1_PRESENTATION_EXTERNAL
BAG1_PRESENTATION_LINKAGE void Bag1Stage_ApplyFraming(void)
{
    int slot;
    for (slot=0; slot<4; ++slot) {
        u32 actor = R(u32,0x80060E30u+slot*4);
        if (!actor) continue;
        Bag1Stage_ApplyActorScale(actor);
        /* Retain the established primary-dancer anchor correction. */
        if (!(slot&1) && R(s32,actor+0x1524)==(slot ? 520 : -520)) {
            int delta = slot ? 264 : -264;
            R(s32,actor+0x1524) += delta;
            R(s32,actor+0x14B8) += delta;
            R(s32,actor+0x810) += delta;
        }
    }
}
#endif

