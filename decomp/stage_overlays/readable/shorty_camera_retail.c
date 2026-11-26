/*
 * shorty_camera_retail.c -- what Shorty's stage overlay (stage kind 5, BUST2.BIN entry 242 item 0, payload at
 * 0x801DB1B8, sha256 of the 12-byte-stripped payload 07279604..8800) contributes to the match camera.
 *
 * RETAIL RECONSTRUCTION, 2026-11-25. Read from notes/vanilla_stage_render_20261125/listings/ovl242_full.txt (same bytes
 * as notes/vanilla_camera_20261125/static/bin/e242_0.ovl). The overlay never calls a camera routine (no jal into
 * 80013E50..800187AC; checked with notes/vanilla_lifecycle_20261125/static/xref.py). It only:
 *   (1) fills the stage-event shot request (slots 15/16/17 of /242/11) when the stage timeline cue changes,
 *   (2) moves the stage-event look target with a moving stage object,
 *   (3) in the tunnel phase, sets 8005E4C4 (camera distance quarter) and 8005E6B4 every frame.
 * Everything that picks or blends shots is in the exe (decomp/main_executable/readable/camera_shots_retail.c).
 * Names are ours; confidence in notes/vanilla_camera_20261125/annotations_proposed.json. Documentation C only.
 */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;

/* Camera path list of this stage (/242/11, sha256 fd5bae63..1a65, 18 paths; notes/vanilla_camera_20261125/static/paths.py):
 *   0 intro (150 keys) | 1..3 dance rails (30) | 4..10 solo shots (120) | 11..14 result shots (60)
 *   15 cue-0 event (30 keys, format 0, fixed target) | 16 cue-1 event (60) | 17 cue-2 event (30).            */

/* 801DB430 Shorty_PreDraw (step dispatcher), reached from 80052F44[5] = 801E2DCC, i.e. in Exe_FrameUpdateB after
 * Stage_UpdateTimeline 8002FC80. Camera-relevant parts only. */
void Shorty_PreDraw_camera_parts(void)
{
    extern void Shorty_StageEventCamera(void);
    s8 step;
    Shorty_StageEventCamera();                              /* 801DB458: jal 801E24C4 (section below) */
    /* step = u8 at 801E4A94 + 0x10 (the waypoint index of the moving stage object 801E4A94, advanced by 801DE8A8 at
       speed (+8) * g_FrameStep; Likely), +1 when 801E6643 == 1 (801DB478..801DB490), stored in 801E4365.
       Steps 5..15 dispatch through 801DB1BC[step - 5] (801DB4A4..801DB4DC). */
    step = *(s8 *)0x801E4365;
    if (step == 11) *(s8 *)0x801E67D8 = 1;                  /* 801DB5B0..801DB5B8: tunnel phase on */
    if (step == 15) *(s8 *)0x801E67D8 = 0;                  /* 801DB610..801DB638: tunnel phase off (+ 801E6640 = 0,
                                                               801E6648 = 1, 801E663C = 1, 801E0A7C(0)) */
    if (*(s8 *)0x801E67D8 == 0) {                           /* 801DB64C..801DB654 */
        /* 801DC90C, 801DCB28, 801DF464, 801E0D70(1), optional 801DCEA8 (801DB66C..801DB6A0) */
        *(u8 *)0x8005E4C4 = 0;                              /* 801DB6AC (delay slot of j 801DB738) */
    } else if (*(s8 *)0x801E67D8 == 1) {                    /* 801DB65C */
        /* from waypoint 12 on, every 6th frame 801E0F74(…, 6) toggles 801E4368 (801DB6B4..801DB720) */
        *(s32 *)0x8005E6B4 = 1;                             /* 801DB730 (not a camera global; Unknown) */
        *(u8 *)0x8005E4C4 = 1;                              /* 801DB734: Camera_BuildView uses g_CameraDistance >> 2,
                                                               but g_CameraDistance 8005E548 is 0 (zeroed at 80013EA4,
                                                               never written again in retail [I]; 0 in the retail RAM
                                                               dumps of tunnel frames) -> no visible effect. Likely. */
    }
}

/* 801E24C4 Shorty_StageEventCamera (proposed name), the first call of the pre-draw. */
void Shorty_StageEventCamera(void)
{
    s8 cue;
    /* 801E24C8..801E2570: stage transformation requests (8005FC90/FB70/FBBF/FC93, skipped while 801E67D8) and
       8005FCA0 = 8005FBC4 = 1 when 8005FC91; not camera. */
    if (*(u8 *)0x8005FB64 == 1) {                           /* 801E2578..801E2580: g_StageEventCueChanged */
        cue = *(s8 *)0x8005FB46;                            /* 801E258C */
        if (cue == 0) {                                     /* 801E25C4..801E25F4, 801E2664..801E2668 */
            *(u8 *)0x8005FBA8 = 0;                          /* type 0: play a stage slot                    */
            *(s16 *)0x8005FBAA = 0x800;                     /* 8 beats                                      */
            *(u8 *)0x8005FBA1 = 15;                         /* slot 15                                      */
            *(s16 *)0x8005FBE6 = 1;                         /* look target override on (see below)          */
            *(s16 *)0x8005FB6E = 0; *(u8 *)0x8005FC14 = 0;
        } else if (cue == 1) {                              /* 801E25F8..801E2630 */
            *(u8 *)0x8005FBA8 = 0; *(s16 *)0x8005FBAA = 0x800; *(u8 *)0x8005FBA1 = 16;
            *(s16 *)0x8005FBE6 = 0; *(s16 *)0x8005FB6E = 0;
            *(u8 *)0x8005FC14 = 1;                          /* 801E2630: no rig -> Camera_BuildView does not compose
                                                               Shorty's moving rig during this shot (exe 80017B50..)   */
        } else if (cue == 2) {                              /* 801E2634..801E2668 */
            *(u8 *)0x8005FBA8 = 0; *(s16 *)0x8005FBAA = 0x400; *(u8 *)0x8005FBA1 = 17;   /* 4 beats, slot 17 */
            *(s16 *)0x8005FBE6 = 0; *(s16 *)0x8005FB6E = 0; *(u8 *)0x8005FC14 = 0;
        }
    }
    /* Every frame: p = rig-local position of the second moving object (s16 x,y,z at 801E4AB4), via
       TransposeMatrix(stage+0x34) (801E26F4) and ApplyMatrixLV(p - stage+0x48) (801E2770) (801E266C..801E26A0).
       While 8005FBE6 == 1 and cue 0: 8005FBE0..E4 = p (801E26A4..801E26E0): the slot-15 shot looks at that object
       (exe Camera_ApplyEventLookTarget 8001834C, called from Camera_PlayPath while the event is active). */
}

/* The exe treats kind 5 differently in these places (camera_shots_retail.c):
 *   Exe_FrameUpdateA 80013878  : no pre-solo random cut / flash on Shorty.
 *   Camera_StartDance 80016BFC : eye/target moved into the rig frame at the intro -> dance hand-over.
 *   Camera_BuildView 80017B50  : rig composed only when g_CamIntroState != 0 (or an event without no_rig).
 *   Camera_StartSectionShot 80016FD4 : solo slots 4..10, long-solo eligibility rows 8004F5E1 / 8004F611.
 *   Camera_StartResultShot     : slots 11..14; the winner shot offsets only the target (flags 0xF0).
 *   Camera_FeverShots          : windows of slots 4..10 (8004F540) instead of the Fever package; finale 0x107/0x108.
 *   Camera_StartStageEventShot 8001828C : keep_view_at_end = 0 -> back to the rail goal after an event.
 *   Camera_Track 80014B38      : the rail is never mirrored on Shorty. */
