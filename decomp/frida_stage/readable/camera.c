/* Frida camera wrapper reconstructed from tools/frida_camera.py and the
 * imported Stage instructions 801DE9DC..801DEC1F. These ordinary o32 entries
 * compile into checked zero padding in this same stage overlay. The BAG1
 * path decoder/director remain original relocated machine code.
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
#define R(type,addr) (*(type volatile *)(addr))
/* The same wrapper drives every stage built with tools/frida_camera.py; Pinky's
 * stage (tools/pinky_stage.py) compiles it with her camera block's addresses. */
#ifndef BAG1_CAMERA_STATE
#define BAG1_CAMERA_STATE 0x801DDFA4u   /* shadow of BAG1 800612B0.. */
#endif
#ifndef BAG1_CAMERA_EXTRA
#define BAG1_CAMERA_EXTRA 0x801DE8DCu
#endif
#ifndef BAG1_SOLO_TICKS
#define BAG1_SOLO_TICKS 479             /* round(16*7896/264), original BAG1 chart */
#endif
#define SHADOW(old) (BAG1_CAMERA_STATE + (old) - 0x800612B0u)
#define EXTRA BAG1_CAMERA_EXTRA
extern void Bag1Camera_Decode(const void *path, int frame);
extern void Bag1Camera_Direct(void);
extern void Camera_LookAt(const void *target);
extern void Camera_BuildMatrix(void);
extern void Hud_DrawBanner_80092A10(void);
extern void Hud_DrawBanner_80092B28(void);
_Static_assert(sizeof(void *) == 4, "PS1 pointers");
#include "bag1_camera_pose.h"
/* 2026-11-27: the Fever-centre director wrapper (decomp/ports/bag1_fever_centre.h) for EVERY BAG1-camera stage,
 * Frida's and Hamm's Studio copies included (until now only the generated stages took it, by -include): one shared
 * camera behaviour on all ports (user: "Ensure that Frida and Hamm uses this shared behavior"). */
#include "../../ports/bag1_fever_centre.h"

void FridaCamera_Angle(void)
{
    Bag1Camera_CopyPose(SHADOW(0x80061418), SHADOW(0x80061398), SHADOW(0x80061438));
    Camera_LookAt((const void *)0x8005E4A8);
}

#include "bag1_presentation.h"

/* BAG1 intro (BAG1 80019774 / 8001705C / 8001857C, notes/bag1_camera_research_20261029):
 * the stage fly-in path 0 is stretched over 300 ticks whatever its frame count,
 * then a 30-tick linear blend to BAG1's home shot, eye (0,752,4000) -> target
 * (0,752,0), roll 0, held until the first beat (through Ready/Go). EXTRA+0xF0
 * counts the ticks since the XA pre-roll began. */
#define BAG1_INTRO_TICKS 300
#define BAG1_BLEND_TICKS 30
#define EYE    SHADOW(0x80061418u)
#define TARGET SHADOW(0x80061398u)
#define ROLL   SHADOW(0x80061438u)
static __attribute__((noinline)) void Bag1Stage_IntroPose(const void *path, int ticks)
{
    int frames = *(const unsigned short *)path, i, pos, frac, k;
    s32 from[7];
    /* 2026-11-27: BAG1's player (8001705C) advances frames * ticks / 300 and holds the last frame once it is reached
     * (at 300 * (frames - 1) / frames ticks); CE used (frames - 1) * ticks / 300, ~2 ticks late (BAG1_CAMERA.md item 9) */
    if (ticks < BAG1_INTRO_TICKS && ticks * frames / BAG1_INTRO_TICKS < frames - 1) {
        pos = ticks * frames;
        frac = pos % BAG1_INTRO_TICKS;
        Bag1Camera_Decode(path, pos / BAG1_INTRO_TICKS);
        if (frac) {                         /* BAG1 interpolates between path frames */
            for (i = 0; i < 3; ++i) {
                from[i] = R(s32,EYE+4*i);
                from[3+i] = R(s32,TARGET+4*i);
            }
            from[6] = R(s32,ROLL);
            Bag1Camera_Decode(path, pos / BAG1_INTRO_TICKS + 1);
            for (i = 0; i < 3; ++i) {
                R(s32,EYE+4*i) = from[i] + (R(s32,EYE+4*i) - from[i]) * frac / BAG1_INTRO_TICKS;
                R(s32,TARGET+4*i) = from[3+i] + (R(s32,TARGET+4*i) - from[3+i]) * frac / BAG1_INTRO_TICKS;
            }
            R(s32,ROLL) = from[6] + (R(s32,ROLL) - from[6]) * frac / BAG1_INTRO_TICKS;
        }
        return;
    }
    Bag1Camera_Decode(path, frames - 1);
    if (ticks < BAG1_INTRO_TICKS)
        return;                             /* the last path frame, held until the 300 ticks are over */
    k = ticks - BAG1_INTRO_TICKS;
    if (k > BAG1_BLEND_TICKS) k = BAG1_BLEND_TICKS;
    for (i = 0; i < 3; ++i) {
        int eye = i == 1 ? 752 : i == 2 ? 4000 : 0, target = i == 1 ? 752 : 0;
        R(s32,EYE+4*i) += (eye - R(s32,EYE+4*i)) * k / BAG1_BLEND_TICKS;
        R(s32,TARGET+4*i) += (target - R(s32,TARGET+4*i)) * k / BAG1_BLEND_TICKS;
    }
    R(s32,ROLL) -= R(s32,ROLL) * k / BAG1_BLEND_TICKS;
}

/* Pause RETRY, CONTINUE and Practice RETRY restart the match without reloading the stage
 * (Match_ReplayReset 80031E70), so the camera state would keep its old values: the fly-in tick
 * count stayed where the pause left it and the retried song began on the home shot. Every match
 * (re)start zeroes g_MatchTimer 8006EE78 (Match_ReplayReset via Frame_ResetGraphics, and
 * Match_Prepare step 3); Frame_Begin only adds g_FrameStep to it, Fever included. EXTRA+0xF8 is
 * the value this camera saw last frame: a smaller one is a restarted match, whenever the pause
 * came (the song clock cannot tell: before the first beat it was below it on both sides of a
 * retry, notes/gaso_port/RETRY_CAMERA.md). */
#define MATCH_TIMER R(s32,0x8006EE78)
#define LAST_TIMER R(s32,EXTRA+0xF8)
#define CAMERA_STATE_BYTES 0x200        /* tools/frida_camera.py: zero block of the BAG1 state */
#define CAMERA_EXTRA_BYTES 0x100        /* and of the private globals (EXTRA..+0xFF) */

/* Separate (Frida's build places it in FridaCamera_Angle's spare room, ce_c_functions). */
static __attribute__((noinline)) void Bag1Camera_Restart(void)
{
    int i;
    for (i = 0; i < CAMERA_STATE_BYTES; i += 4)
        R(u32,BAG1_CAMERA_STATE+i) = 0;
    for (i = 0; i < CAMERA_EXTRA_BYTES; i += 4)
        R(u32,EXTRA+i) = 0;
}

/* 2026-11-27 (BAG1_CAMERA.md item 3): BAG1 stretches a solo path over the section's own span (80068478 - 80068458,
 * song-clock ticks); CE used a fixed BAG1_SOLO_TICKS from the port's BAG1 chart. A BAG2 section starts with its beat
 * countdown 8005FB48 at its length - 1, and the director reads this span on the frame the solo starts: (left + 1)
 * beats of g_BarFrames (8005FC04, a 4-beat bar) / 4 ticks each. Other sections keep the old value (unused there).
 * Separate (Frida's FridaCamera_Update has no room; Hamm's copy sits in his overflow block). */
static __attribute__((noinline)) int Bag1Camera_SoloSpan(int type)
{
    if (type != 1 && type != 2)
        return BAG1_SOLO_TICKS;
    return (R(s16,0x8005FB48) + 1) * R(s16,0x8005FC04) / 4;
}

/* BAG1's per-side record bits (80068758 +6 / +0x1A, here EXTRA+0x46 / +0x5A; BAG1_CAMERA.md item 4, RECIPES.md), 2026-11-27:
 * 0x08 while this side's attack is launched (BAG1 80022130 sets it, 80021648 clears it at the next bar: one bar), 0x80
 * while this side is knocked down (BAG1 80021C6C / 800207BC: two bars). BAG2 g_MatchSide (8005FC18 + 0x32 * side):
 * attack_state +0x2C (launch to the target's response bar; reflected: one more), last_attacker +0x2F != 0xFF from the
 * hit until recover_bars +0x22 < 2 (Classic: two bars). The recover_bars test keeps zero-filled harness RAM idle.
 * Separate (Frida's FridaCamera_Update slot; Hamm's overflow block). */
static __attribute__((noinline)) void Bag1Camera_SideRecords(void)
{
    int s;
    for (s = 0; s < 2; ++s) {
        u32 side = 0x8005FC18u + 0x32u * s;
        R(unsigned short, EXTRA + 0x46 + 0x14 * s) =
            (R(u8, side + 0x2C) ? 0x08 : 0) | (R(s16, side + 0x22) > 0 && R(u8, side + 0x2F) != 0xFF ? 0x80 : 0);
    }
}

/* Win, lose and Fever Time (user requests 2026-11-02): BAG1's own cameras, the director's event
 * handlers kept in the camera block (BAG1 80018CB4 and 800190E0, called through flags 80068704,
 * here EXTRA).
 * Flag 0x100, win/lose: at the winner a common shot picked at random (the loser's when a CPU won,
 * as BAG2's Camera_StartResultShot descends from). Its side comes from the per-side record bit
 * 0x200 (BAG1 80068758 +6 / +0x1A, here EXTRA+0x46 / +0x5A).
 * Flag 0x200, Fever: one of seven common paths every 32 quarter-beats from the beat-time table
 * 800519AC by the XA clock (BAG1 80097A68, here EXTRA+0xE0), 1 in 4 Fevers cutting to random
 * close-ups near the end. Its dancer is the winner side (80061318).
 * The section-type bits stay as they were, or the director would start an ordinary solo shot on the
 * first frame. BAG2's native shots, which these replace, are framed for BAG2's stages and cut in
 * far too close on these ones. The native camera still runs underneath: its shot length is what
 * the result flow waits on. */
static __attribute__((noinline)) void Bag1Camera_Event(const void **paths, int flag)
{
    int winner = R(u8,0x8005FB89);
    R(s32,EXTRA) = (R(s32,EXTRA) & 0xC) | flag;
    R(s32,EXTRA+0xE0) = R(s32,0x8008A354);
    R(u32,EXTRA+4) = EXTRA+0x18;
    R(const void **,EXTRA+0x1C) = paths+1;
    R(unsigned short,EXTRA+0x46) = winner == 1 ? 0x200 : 0;
    R(unsigned short,EXTRA+0x5A) = winner == 2 ? 0x200 : 0;
    R(s32,SHADOW(0x80061318u)) = (winner - 1) & 1;
    Bag1Camera_Direct();
}

void FridaCamera_Update(void)
{
    int i, type, ticks, started;
    const void **paths = *(const void ***)((u8 *)R(void *,0x8008A2C8)+0xA4);
    Bag1Stage_ApplyFraming();
    /* NEW CE 2026-11-25: no READY/GO under the pause menu (g_PauseActive 8005FC07, set by Pause_CheckOpen). This
     * stage callback still runs while paused; retail draws its banners from Match_UpdateFrame, which then only runs
     * Pause_UpdateMenu ("the ready, go text still appear over the pause menu"). The menu offers RETRY or QUIT, so
     * the countdown never resumes mid-way: RETRY restarts the match and its intro. Here rather than in
     * Bag1Stage_ReadyGoDraw: Hamm's copy of that helper has no room to grow. */
    if (!R(u8,0x8005FC07))
        Bag1Stage_ReadyGoDraw();
    Bag1Stage_StartNeutral();
    started = R(s32,0x8008A354) >= R(s16,0x8005FB5A);
    /* A restarted match: reset the director and intro state to their stage-load zeros so the
     * fly-in plays again. */
    if (MATCH_TIMER < LAST_TIMER)
        Bag1Camera_Restart();
    LAST_TIMER = MATCH_TIMER;
    /* Practice, Dance View and game type 5 have no native director and no such shots. */
    if ((unsigned)(R(unsigned short,0x8005E6A4) - 3) >= 3) {
        if (R(u8,0x8005FC81) && R(u8,0x8005FBB0) == 1) {
            Bag1Camera_Event(paths, 0x200);
            return;
        }
        if (R(u8,0x8005FBCA)) {
            Bag1Camera_Event(paths, 0x100);
            return;
        }
    }
    /* 2026-11-27: no freeze at the song's end (BAG1_CAMERA.md item 9): BAG1's director keeps its lead framing until the
     * result flag, as below; CE had frozen the pose on the ahead-beat boundary (8005FBDA > 8005FCA2). */
    /* Practice, Dance View and game type 5: the native frame update skips its camera director
     * for game types 3..5 (Exe_FrameUpdateA 8001372C), so native stages keep the shot their
     * fly-in ends on. These stay on the fly-in path, which holds BAG1's home two-shot once
     * its ticks are full. */
    if (!started || (unsigned)(R(unsigned short,0x8005E6A4) - 3) < 3) {
        ticks = R(s32,EXTRA+0xF0);
        Bag1Stage_IntroPose(paths[0], ticks);
        FridaCamera_Angle();
        Camera_BuildMatrix();
        ticks += R(s32,0x8006EE8C);
        R(s32,EXTRA+0xF0) = ticks < BAG1_INTRO_TICKS + BAG1_BLEND_TICKS ? ticks : BAG1_INTRO_TICKS + BAG1_BLEND_TICKS;
        return;
    }
    /* Attacks stay with the BAG1 director (user request 2026-10-29): BAG1's mode-2
     * camera eases 1/8 per frame to the same home two-shot while either side's
     * record (BAG1 80068758 +6 / +0x1A, here EXTRA+0x46 / +0x5A) has bit 0x08
     * (attack) or 0x80 (knocked down), then eases back. Since 2026-11-27 both bits come per side from BAG2's own
     * states (Bag1Camera_SideRecords); BAG2's shared attack owner byte 8005E525 stood in for both until then. The
     * native attack pose BAG2 computes first is overwritten by the director. */
    Bag1Camera_SideRecords();
    /* Before the first beat, and from the moment BAG2 decides the result (Fever mode, result shots) until BAG1's own
     * result / Fever handler takes over above: keep BAG1's last pose (2026-11-27; BAG1's director never shows another
     * camera; with the song-end freeze gone, BAG2's native pose would have shown in that gap). */
    if (R(s16,0x8005FBDA)<0 || R(u8,0x8005FBB0) || R(u8,0x8005FBCA) || R(u8,0x8005FC81)) {
        FridaCamera_Angle();
        Camera_BuildMatrix();
        return;
    }
    type = R(u8,0x8005FB4A);
    /* New CE (user report 2026-11-10, Hamm's stage): the director (BAG1 80018978..80018998) starts a
     * path only when the requested mode (flags bits 2..3) differs from the one it plays (state
     * 80061350 bits 2..3). BAG1's charts alternate their solos; BAG2 can hand two solo sections in a
     * row to the same side (runtime: Hamm's last two solos both P2). The second then kept the first
     * one's path running past its end, extrapolating the eye to y ~6000 above both dancers. When a
     * new section starts (its beat countdown 8005FB48 goes up) as a solo, forget the playing mode so
     * the director picks a fresh solo path, as it does for every alternating solo. EXTRA+0xFC: the
     * countdown seen last frame (a free private slot). */
    if (R(s16,0x8005FB48) > R(s32,EXTRA+0xFC) && (type == 1 || type == 2))
        R(s32,SHADOW(0x80061350u)) &= ~0xC;
    R(s32,EXTRA+0xFC) = R(s16,0x8005FB48);
    R(s32,EXTRA) = type < 3 ? type*4 : 0;
    R(s32,EXTRA+0x20) = R(s32,0x8005FBE8)*3;
    R(s32,EXTRA+0x24) = R(s32,0x8005FBEC)*3;
    R(u32,EXTRA+4) = EXTRA+0x18;
    R(const void **,EXTRA+0x1C) = paths+1;
    R(s16,EXTRA+0x70) = 0;
    R(s16,EXTRA+0x90) = Bag1Camera_SoloSpan(type);
    /* The director's first frame starts from the shot the fly-in left in the BAG1 state. Do not
     * seed it from the rendered pose then: BAG2's own director (Exe_FrameUpdateA, game types
     * 0..2) has already eased that pose toward its native shot this frame, and the BAG1 shot
     * jumped ~100 units at "Go" and eased back over ~28 frames (runtime 2026-10-29). Only a
     * state the fly-in never filled (eye z still 0) takes the rendered pose. */
    if ((R(s32,SHADOW(0x800613B0)) | R(s32,SHADOW(0x80061418u)+8)) == 0) {
        for (i=0; i<3; ++i) {
            R(s32,SHADOW(0x80061418u)+4*i) = R(s32,0x8005E538u+4*i);
            R(s32,SHADOW(0x80061398u)+4*i) = R(s32,0x8005E4A8u+4*i);
        }
    }
    Bag1Camera_Direct();
}
