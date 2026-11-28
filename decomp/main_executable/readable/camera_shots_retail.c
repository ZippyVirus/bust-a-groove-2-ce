/*
 * camera_shots_retail.c -- the vanilla USA match camera: shot selection, shot playback and blending (Main Executable).
 *
 * RETAIL RECONSTRUCTION, 2026-11-25 (pass 3). Read instruction by instruction from the untouched USA executable
 *   extracted/USA/SLUS_011.59  sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab
 * with notes/vanilla_stage_render_20261125/static/rdis.py; full listing of 80013400..80018800 in
 * notes/vanilla_camera_20261125/static/listings/exe_80013400_80018800.txt. No CE code appears here. Map, event table and
 * evidence: notes/vanilla_camera_20261125/STATIC_MAP.md. Camera_BuildView (80017A50) is in stage_render_retail.c.
 *
 * Status tags: [I] read from retail bytes; [R] also matches the retail RAM dumps of the earlier cold-booted Shorty
 * runs (notes/vanilla_stage_render_20261125/runtime/out/run1..run3/*_A.ram; values quoted in STATIC_MAP.md section 9).
 * Name confidence (Confirmed / Likely / Unknown) is given at each definition; names are ours.
 *
 * Documentation C: compiled into nothing. Fixed point is 20.12 unless stated. "tick" = one unit of g_FrameStep
 * (8006EE8C, the vsync delta: 2 per game frame at 30 fps [R]).
 */

typedef unsigned char u8;   typedef signed char s8;
typedef short s16;          typedef unsigned short u16;
typedef int s32;            typedef unsigned int u32;
typedef struct { s32 x, y, z, flags; } VEC4;                    /* 16-byte vector; .flags used only by path offsets */

/* ---- data owned elsewhere ------------------------------------------------------------------------------------ */
extern u8  *g_StageObject;          /* 8008A2C8: [0] kind (0 Heat, 2 Comet, 5 Shorty, 11 Robo-Z ...), +0xA0 path count,
                                       +0xA4 path index (u8 *path[]) built by 80031740 at 80031AC8 from stage item
                                       "model item + 1" (Heat /234/12, Shorty /242/11, Comet /233/9)        Confirmed [I][R] */
extern u32 *g_SharedPathList;       /* 8005E668: {u32 count; u8 **path;} built by 8003227C from BUST2.BIN entry 8 child 0
                                       (retail: 4 bytes, count 0) and grown by FeverPackage_Load 800313EC at 80031674..800316C8
                                       with child 1 of the winner's Fever package             Confirmed [I][R count 0 in dance] */
extern u8  *g_DancerObjects[4];     /* 80060E30: camera code uses [side*2] (P1 = +0, P2 = +8)                 Confirmed */
extern s32  g_FrameStep;            /* 8006EE8C */
extern s32  g_GeomScreenH;          /* 8006EE84: GTE H (384 at reset [R]); a path header can override it          */
extern s16  g_GameType;             /* 8005E6A4: 3 practice, 4 Dance View, 5 ending skip the director          */
/* Game Flow (decomp/game_flow): */
extern s16  g_BeatIndex;            /* 8005F7C0 */      extern s16 g_BeatTimes[];       /* 8005F7E0 (tick times)  */
extern u8   g_BeatTick;             /* 8005FB40 */      extern s16 g_SectionBeatsLeft;  /* 8005FB48               */
extern u8   g_SectionTurn;          /* 8005FB4A: 0 none, 1 P1 solo, 2 P2 solo, 3 both                               */
extern u8   g_NextSectionType;      /* 8005FC0D */      extern s16 *g_ChartCursor;      /* 8005FBAC               */
extern s16  g_ChartIntroBeats;      /* 8005FBCC */      extern s16 g_ChartTotalBeats;   /* 8005FCA2               */
extern s16  g_BeatAheadIndex;       /* 8005FBDA */      extern u8  g_MatchFinished;     /* 8005FC02               */
extern u8   g_ResultPosesStarted;   /* 8005FBCA */      extern u8  g_FeverStarted;      /* 8005FC81               */
extern u8   g_FeverMode;            /* 8005FBB0 */      extern u8  g_MatchWinner;       /* 8005FB89: 1 P1, 2 P2   */
extern s32  g_Score[2];             /* 8005FBE8 */
/* MatchSide (8005FC18 + side*0x32): +0x1E attack_timer (s16), +0x2C attack_state (u8)  -- BATTLE.md section 7  */
/* Stage-event shot request, filled by the stage overlay's pre-draw callback when g_StageEventCueChanged:     */
extern u8   g_StageEventCueChanged; /* 8005FB64: set by Stage_UpdateTimeline 8002FC80 at 8002FE6C when 8005FB46 changes */
extern u8   g_StageEventType;       /* 8005FBA8 */      extern u8  g_StageEventSlot;    /* 8005FBA1               */
extern s16  g_StageEventLen;        /* 8005FBAA: high byte = length in beats                                        */
extern s16  g_StageLookTarget[4];   /* 8005FBE0: x, y, z, enable (+6)                                               */
extern u8   g_StageEventNoRig;      /* 8005FC14 */

/* ---- camera state (all Confirmed [I] unless noted) ------------------------------------------------------------ */
extern VEC4 g_CamEye;               /* 8005E538  (Camera_BuildView reads it)                                        */
extern VEC4 g_CamTarget;            /* 8005E4A8                                                                     */
extern s16  g_CamAngles[3];         /* 8005E530  written by Camera_LookAt                                           */
extern s32  g_CamRoll;              /* 8005E560                                                                     */
extern s32  g_CamMode;              /* 8005E520: 0 hold, 1 path, 2 track, 4 blend                       [R 1/2]    */
extern u8  *g_CamPath;              /* 8005E4A0: path being played (stays set after a mode change)      [R]        */
extern u32  g_CamPathTime;          /* 8005E428: key << 12 | fraction                                   [R]        */
extern s32  g_CamPathStep;          /* 8005E42C: added per tick                                         [R 0x402]  */
extern VEC4 g_CamPathOffset;        /* 8005E438: added after sampling, per .flags bit (below)           [R 0x17E]  */
extern s16  g_CamPathScale;         /* 8005E49C: 0x100 = 1.0; eye and target of every sampled key are scaled        */
extern s32  g_CamTargetLift;        /* 8005E528: offset flag 0x80 adds it to target.y (result shots)                */
extern s32  g_CamTrackSub;          /* 8005E4B8: 1 dance rail, 2 dancer close-up, 3 stage-event orbit   [R 1]      */
extern s32  g_CamTrackTimer;        /* 8005E448 */      extern s8 g_CamTrackSide;      /* 8005E427               */
extern u8  *g_CamRailPath;          /* 8005E414: the rail chosen at track start                         [R]        */
extern s32  g_CamLean;              /* 8005E3C0: -0x1000..0x1000, score lean on the rail                [R]        */
extern VEC4 g_CamGoalEye;           /* 8005E3C8 */      extern VEC4 g_CamGoalTarget;   /* 8005E3D8               */
extern s32  g_CamGoalDist;          /* 8005E4BC: |goal eye - eye|, -1 outside track mode (read 8002FEE4) Likely     */
extern s32  g_CamIntroState;        /* 8005E4CC: 0 intro path, 1 blend to dance, 2 blended, 3 director  [R 3]      */
extern VEC4 g_CamHomeEye;           /* 8005E4F0: (0,0x1F5,0xA6A) at init; dance start view later                   */
extern VEC4 g_CamHomeTarget;        /* 8005E550: (0,0x1F5,0)                                                        */
extern VEC4 g_CamBlendFrom[2], g_CamBlendTo[2];   /* 8005E378/88 eye/target from, 8005E358/68 eye/target to        */
extern s32  g_CamBlendTimer, g_CamBlendTicks;     /* 8005E398, 8005E39C                                            */
extern u8   g_CamAttackOwner;       /* 8005E525: 0, 1 P1, 2 P2, 3 both                                              */
extern s8   g_CamAttackHold;        /* 8005E44E: frames of attacker framing left (30)                               */
extern s16  g_CamPreSoloBeat;       /* 8005E424: beat when the pre-solo cut was armed (0 = none)                    */
extern VEC4 g_CamPreSoloEye, g_CamPreSoloTarget;  /* 8005E338, 8005E348                                           */
extern u8   g_CamP1SoloCount;       /* 8005E426: saturates at 2; indexes 8004F2EC                                   */
extern u8   g_CamPrevResults, g_CamPrevFever;     /* 8005E419, 8005E418 (edge detectors)                           */
extern s32  g_CamPrevTurn, g_CamPrevSectionBeats; /* 8005E41C (0xFF forces a re-pick), 8005E420                    */
extern u8   g_CamRailBase;          /* 8005E44D: first rail slot (1; 0x10 on stage 11)                              */
extern s32 *g_CamRailDeck; extern s32 g_CamRailDeckSize;   /* 8005E498 -> 8005E468 / E478 (kind 5) / E488; 8005E494 = 3 */
extern s32  g_CamRailCursor;        /* 8004F64C */      extern u8 g_CamRailFlip;       /* 8004F41A               */
typedef struct {                    /* 8005E3E8: stage-event camera                                                 */
    s8  active;                     /* +0x00 */
    s8  keep_view_at_end;           /* +0x01: 0 -> snap back to the rail goal at the end (kinds 3, 5, ...)          */
    s16 no_rig;                     /* +0x02: g_StageEventNoRig == 1; Camera_BuildView then skips the stage rig     */
    s32 end_beat;                   /* +0x04 */
    s32 orbit_dist;                 /* +0x08: types 1..4 */
    VEC4 goal_eye;                  /* +0x0C */
    VEC4 goal_target;               /* +0x1C */
} StageEventCam;
extern StageEventCam g_StageEventCam;              /* 8005E3E8 */
extern u8 g_StageEventCamBusy;                     /* 8005E524 */
typedef struct { s16 pad, flash_beat, mode, level, speed, blend; } ScreenFade;   /* 8005E458 */
extern ScreenFade g_ScreenFade;

/* PsyQ libgte / libc used here [I]: LoadAverage12 800479DC (out = (a*p0 + b*p1) >> 12, per x/y/z),
 * TransposeMatrix 800462FC, ApplyMatrixLV 8004588C, RotMatrix 8004633C (via 8001EEF8), ratan2 8004765C,
 * SquareRoot0 800452DC, memcpy-like 8004B5BC; Random 80018068 = rand(). */
extern int Random(void);                                         /* 80018068 */

/* ================================================================================================================ */
/* 1. Camera path records                                                                                            */
/* ================================================================================================================ */
/* Path record (all retail paths decode with notes/vanilla_camera_20261125/static/paths.py):
 *   u16 key_count; u16 w;  w & 0xFFF: GTE H override (0 in every Heat/Shorty/Comet path); w >> 14 = format.
 *   format bit 0 clear: s16 fixed target x,y,z follows, keys start at +0x0A; set: keys start at +4.
 *   key = s16 eye[3] (+ s16 target[3] when format & 1) (+ s16 roll when format & 2).  6/12/8/14 bytes.
 * A list of paths (stage item, Fever package child 1, entry 8 child 0) is {u32 size; data} ... {0}. */

/* 800140EC Blob_BuildIndex  Confirmed [I]: index[] = data pointers of the size-prefixed list; returns the count. */
int Blob_BuildIndex(u32 *list, u8 **index)
{
    int n = 0; u32 size;
    while ((size = *list++) != 0) {          /* 8001410C..80014118 (a0 += 4 in the bnez delay slot) */
        *index++ = (u8 *)list;               /* 800140F4 */
        list = (u32 *)((u8 *)list + (size & ~3u));
        n++;
    }
    return n;
}

/* 80014124 CameraPath_ReadKey  Confirmed [I] */
void CameraPath_ReadKey(u8 *path, int key, VEC4 *eye, VEC4 *target, s32 *roll, u8 mirror_x)
{
    u16 h = *(u16 *)(path + 2) & 0xFFF;
    u32 fmt = *(u32 *)path >> 30;
    s16 *k;
    if (h) g_GeomScreenH = h;                                    /* 80014130..8001413C */
    if (!(fmt & 1)) {                                            /* 8001414C: fixed target */
        s16 *t = (s16 *)(path + 4);
        target->x = t[0]; target->y = t[1]; target->z = t[2];    /* 80014158..8001417C */
        k = (s16 *)(path + 0xA);
    } else k = (s16 *)(path + 4);                                /* 80014180 */
    switch (fmt) {
    case 0: k += key * 3; eye->x = k[0]; eye->y = k[1]; eye->z = k[2]; *roll = 0; break;            /* 800141A8 */
    case 1: k += key * 6; eye->x = k[0]; eye->y = k[1]; eye->z = k[2];
            target->x = k[3]; target->y = k[4]; target->z = k[5]; *roll = 0; break;                /* 800141E4 */
    case 2: k += key * 4; eye->x = k[0]; eye->y = k[1]; eye->z = k[2]; *roll = k[3]; break;        /* 80014240 */
    case 3: k += key * 7; eye->x = k[0]; eye->y = k[1]; eye->z = k[2];
            target->x = k[3]; target->y = k[4]; target->z = k[5]; *roll = k[6]; break;             /* 80014274 */
    }
    if (mirror_x) { eye->x = -eye->x; target->x = -target->x; }  /* 800142D0..800142F4 */
}

/* 800178F0 Camera_ScaleEyeTarget  Confirmed [I]: eye and target *= scale / 256 (sra 8, 80017960..80017994). */
void Camera_ScaleEyeTarget(s16 scale)
{
    g_CamEye.x = g_CamEye.x * scale >> 8;  g_CamEye.y = g_CamEye.y * scale >> 8;  g_CamEye.z = g_CamEye.z * scale >> 8;
    g_CamTarget.x = g_CamTarget.x * scale >> 8; g_CamTarget.y = g_CamTarget.y * scale >> 8; g_CamTarget.z = g_CamTarget.z * scale >> 8;
}

/* 8001789C CameraPath_SampleKey  Confirmed [I]: one key into the live eye/target/roll, then the per-shot scale. */
void CameraPath_SampleKey(u8 *path, int key, u8 mirror_x)
{
    s32 roll;
    CameraPath_ReadKey(path, key, &g_CamEye, &g_CamTarget, &roll, mirror_x);   /* 800178C0 */
    g_CamRoll = roll;                                                          /* 800178DC */
    Camera_ScaleEyeTarget(g_CamPathScale);                                     /* 800178D8 */
}

/* 80017998 Camera_LookAt  Confirmed [I]: angles from g_CamEye towards *target. */
void Camera_LookAt(VEC4 *target)
{
    s32 dx = target->x - g_CamEye.x, dz = target->z - g_CamEye.z, dy = target->y - g_CamEye.y;
    extern s32 SquareRoot0(s32), ratan2(s32, s32);
    g_CamAngles[0] = -ratan2(dy, SquareRoot0(dx * dx + dz * dz));   /* 800179F4..80017A18 */
    g_CamAngles[1] = -ratan2(dz, dx) + 0x400;                       /* 80017A1C..80017A38 */
    g_CamAngles[2] = 0x800;                                         /* 80017A3C */
}

/* ================================================================================================================ */
/* 2. Mode 1: path playback (the only way a "shot" is played)                                                        */
/* ================================================================================================================ */
/* 8001467C Camera_PlayPath  Confirmed [I][R]
 * Start (path != 0): mode 1, time 0. speed > 0: the whole path lasts `speed` ticks; speed <= 0: -speed is the
 * per-tick step (-0x400 = a quarter key per tick = half a key per 30 fps frame). Update (path == 0): sample, then
 * linear interpolation between neighbouring keys; there is NO blend from the previous shot: a new shot cuts. */
void Camera_PlayPath(u8 *path, s32 speed, VEC4 *offset)
{
    extern void Camera_ApplyEventLookTarget(void);
    if (path) {
        g_CamMode = 1; g_CamPath = path; g_CamPathTime = 0;                   /* 800146C0..800146D0 */
        g_CamPathStep = speed > 0 ? (*(u16 *)path << 12) / speed : -speed;    /* 800146CC..80014708 */
        g_CamPathOffset = *offset;                                            /* 8001470C..80014738 */
        return;
    }
    {
        u8 mirror = (g_CamPathOffset.flags & 0x100) != 0;                     /* 80014744..80014758 */
        u32 frac = g_CamPathTime & 0xFFF, key = g_CamPathTime >> 12;
        if (frac == 0 || key >= (u32)(*(u16 *)g_CamPath - 1)) {
            CameraPath_SampleKey(g_CamPath, key, mirror);                     /* 8001479C */
        } else {
            VEC4 e0, t0; s32 r0;
            CameraPath_SampleKey(g_CamPath, key, mirror);                     /* 800147AC */
            e0 = g_CamEye; t0 = g_CamTarget; r0 = g_CamRoll;                  /* 800147CC..80014814 */
            CameraPath_SampleKey(g_CamPath, key + 1, mirror);                 /* 8001481C */
            /* LoadAverage12(&e0, &g_CamEye, 0x1000 - frac, frac, &g_CamEye)    8001483C */
            /* LoadAverage12(&t0, &g_CamTarget, 0x1000 - frac, frac, &g_CamTarget) 80014854 */
            g_CamRoll = (r0 * (0x1000 - frac) + g_CamRoll * frac) >> 12;      /* 8001485C..8001487C */
        }
        g_CamPathTime += g_CamPathStep * g_FrameStep;                          /* 80014884..800148A8 */
        if ((g_CamPathTime >> 12) >= *(u16 *)g_CamPath) {                      /* 800148AC..800148B8 */
            g_CamMode = 0; g_CamPath = 0;                                      /* 800148C4, 800148C8: shot over -> hold */
        }
        if (g_CamPathOffset.flags) {                                           /* 800148DC */
            if (g_CamPathOffset.flags & 0x02) g_CamEye.x += g_CamPathOffset.x;           /* 800148E4 */
            if (g_CamPathOffset.flags & 0x04) g_CamEye.y += g_CamPathOffset.y;           /* 8001490C */
            if (g_CamPathOffset.flags & 0x08) g_CamEye.z += g_CamPathOffset.z;           /* 80014938 */
            if (g_CamPathOffset.flags & 0x10) g_CamTarget.x += g_CamPathOffset.x;        /* 80014964 */
            if (g_CamPathOffset.flags & 0x20) g_CamTarget.y += g_CamPathOffset.y;        /* 8001498C */
            if (g_CamPathOffset.flags & 0x40) g_CamTarget.z += g_CamPathOffset.z;        /* 800149B4 */
            if (g_CamPathOffset.flags & 0x80) g_CamTarget.y += g_CamTargetLift;          /* 800149DC */
        }
    }
    if ((u8)(g_SectionTurn - 1) >= 2 && g_StageEventCam.active)                /* 80014A00..80014A24 */
        Camera_ApplyEventLookTarget();                                         /* 80014A2C */
    Camera_LookAt(&g_CamTarget);                                               /* 80014A34 */
}

/* 80014300 Camera_PlayPathUnscaled  Confirmed [I]: scale 0x100, then Camera_PlayPath (only caller: Camera_InitMatch). */
void Camera_PlayPathUnscaled(u8 *path, s32 speed, VEC4 *offset) { g_CamPathScale = 0x100; Camera_PlayPath(path, speed, offset); }

/* 80014328 Camera_PlaySlot  Confirmed [I][R]
 * slot < 0x100: the stage's own path list (stage +0xA4). slot >= 0x100: the shared list, i.e. in retail the winner's
 * Fever package (see g_SharedPathList). Per-stage scale tables (u16, 0x100 = 1.0):
 *   stage paths  : kind 0 (Heat) 8004F324[27], kind 3 8004F35C[27], kind 7 8004F394[27]; others 0x100.
 *   shared, g_FeverMode == 1: kind 0 8004F3CC[7], kind 3 8004F3DC[7], kind 11 0x299; others 0x100.
 *   shared, otherwise       : kind 0 8004F3EC[11], kind 3 8004F404[11]; others 0x100.                              */
void Camera_PlaySlot(u32 slot, s32 speed, VEC4 *offset)
{
    u8 kind = g_StageObject[0];
    u16 scale = 0x100;                                                         /* 8001433C */
    if (slot < 0x100) {
        if (kind == 0 && slot < 0x1B) scale = ((u16 *)0x8004F324)[slot];       /* 80014384..80014390 */
        else if (kind == 3 && slot < 0x1B) scale = ((u16 *)0x8004F35C)[slot];  /* 8001439C */
        else if (kind == 7 && slot < 0x1B) scale = ((u16 *)0x8004F394)[slot];  /* 800143B4 */
    } else if (g_FeverMode == 1) {                                             /* 800143CC..800143D8 */
        if (kind == 0 && slot - 0x100 < 7) scale = ((u16 *)0x8004F3CC)[slot - 0x100];   /* 80014424 */
        else if (kind == 3 && slot - 0x100 < 7) scale = ((u16 *)0x8004F3DC)[slot - 0x100]; /* 8001443C */
        else if (kind == 11) scale = 0x299;                                    /* 80014454..80014458 */
    } else {
        if (kind == 0 && slot - 0x100 < 0xB) scale = ((u16 *)0x8004F3EC)[slot - 0x100];  /* 80014488 */
        else if (kind == 3 && slot - 0x100 < 0xB) scale = ((u16 *)0x8004F404)[slot - 0x100]; /* 800144A0 */
    }
    g_CamPathScale = scale;                                                    /* 800144CC */
    if (slot < 0x100) Camera_PlayPath(((u8 **)*(u32 *)(g_StageObject + 0xA4))[slot], speed, offset);   /* 800144D0..800144E8 */
    else Camera_PlayPath(((u8 **)g_SharedPathList[1])[slot - 0x100], speed, offset);                   /* 800144F8..80014514 */
}

/* 800166EC Camera_PlayPathWindow  Confirmed [I]: play keys [start/parts, (start+len)/parts) of a path over `ticks`.
 * Only caller: the Shorty branch of Camera_FeverShots (80015B78) with parts 16, len 8. Returns without playing
 * when start + len > parts or path == 0 (80016700, 80016708). */
void Camera_PlayPathWindow(u8 *path, s32 parts, s32 ticks, s32 start, s32 len, VEC4 *offset)
{
    u32 n = *(u16 *)path;
    if (parts < start + len || !path) return;
    g_CamPathOffset = *offset; g_CamMode = 1; g_CamPath = path;                /* 80016714..8001674C */
    if (ticks > 0) g_CamPathStep = (n << 12) * len / parts / ticks;            /* 80016750..800167A8 */
    else           g_CamPathStep = -ticks;                                     /* 800167E0..800167E8 */
    g_CamPathTime = (n << 12) * start / parts;                                 /* 80016790..800167C0 / 800167FC */
}

/* 80016808 CameraOffset_SetDefaultFlags  Confirmed [I]: offset->flags = 0x7E (eye xyz + target xyz) except stage 11. */
void CameraOffset_SetDefaultFlags(VEC4 *o) { if (g_StageObject[0] != 11) o->flags = 0x7E; }

/* ================================================================================================================ */
/* 3. Mode 4: linear blend; mode 0: hold; reset                                                                      */
/* ================================================================================================================ */
/* 80014F54 Camera_Blend  Confirmed [I]: the only inter-shot blend. Start: remember eye/target, set mode 4.
 * Update: t = timer/ticks, eye and target lerped linearly (LoadAverage12), then look-at; mode 0 at the end. */
void Camera_Blend(s32 ticks, VEC4 *to_eye, VEC4 *to_target)
{
    if (ticks) {
        g_CamBlendFrom[0] = g_CamEye; g_CamBlendFrom[1] = g_CamTarget;        /* 80014F74..80014FD0 */
        g_CamBlendTo[0] = *to_eye; g_CamBlendTo[1] = *to_target;              /* 80014FD4..80015040 */
        g_CamMode = 4; g_CamBlendTicks = ticks; g_CamBlendTimer = 0;          /* 80015000, 80015028, 80015038 */
        return;
    }
    g_CamBlendTimer += g_FrameStep;                                            /* 80015050..80015060 */
    if (g_CamBlendTimer >= g_CamBlendTicks) { g_CamBlendTimer = g_CamBlendTicks; g_CamMode = 0; }  /* 80015064..80015074 */
    {
        s32 t = (g_CamBlendTimer << 12) / g_CamBlendTicks;                     /* 80015080..80015088 */
        (void)t; /* LoadAverage12(from eye, to eye, 0x1000-t, t, &g_CamEye) 800150C0; same for target 800150E8 */
    }
    Camera_LookAt(&g_CamTarget);                                               /* 800150F0 */
}
/* 80014564 Camera_BlendTo  Confirmed [I]: wrapper of Camera_Blend (callers 80016CEC, 80016D60, 80016DCC, 80016DE8). */

/* 80014584 Camera_Reset  Confirmed [I]: scale 0x100, mode 0, path 0, track 0, eye/target = home, look, roll 0. */
void Camera_Reset(void)
{
    g_CamPathScale = 0x100; g_CamMode = 0; g_CamPath = 0; g_CamTrackSub = 0;  /* 80014594..800145AC */
    g_CamEye = g_CamHomeEye; g_CamTarget = g_CamHomeTarget;                    /* 800145B4..80014608 */
    Camera_LookAt(&g_CamTarget); g_CamRoll = 0;                                /* 8001460C, 8001461C */
}

/* 80014628 Camera_HoldUpdate  Confirmed [I]: mode 0. Eye stays; only the stage-event look target can move the view. */
void Camera_HoldUpdate(void)
{
    extern void Camera_ApplyEventLookTarget(void);
    if ((u8)(g_SectionTurn - 1) >= 2 && g_StageEventCam.active) {             /* 8001462C..80014650 */
        Camera_ApplyEventLookTarget();                                         /* 80014658 */
        Camera_LookAt(&g_CamTarget);                                           /* 80014664 */
    }
}

/* ================================================================================================================ */
/* 4. Mode 2: tracking (dance rail, dancer close-up, stage-event orbit) with 1/8 easing                              */
/* ================================================================================================================ */
/* 80017F18 Camera_InitRailDeck  Confirmed [I][R]: rails = stage slots base..base+2 (base 1; stage 11: 0x10),
 * dealt from a shuffled deck {0,1,2} (Fisher-Yates, 80017FB4..80017FFC). Deck at 8005E468, 8005E478 (kind 5),
 * 8005E488 (kind 11). Called once by Camera_InitMatch (80013F9C). */
/* 8001801C Camera_NextRailSlot  Confirmed [I]: cursor 8004F64C = (cursor + 1) % 3; return deck[cursor]. */

/* 80016328 Camera_EaseToGoal  Confirmed [I]: eye += (goal eye - eye) >> 3; target += (goal target - target) >> 3. */
void Camera_EaseToGoal(void)
{
    g_CamEye.x += (g_CamGoalEye.x - g_CamEye.x) >> 3; g_CamEye.y += (g_CamGoalEye.y - g_CamEye.y) >> 3;
    g_CamEye.z += (g_CamGoalEye.z - g_CamEye.z) >> 3;                                    /* 80016334..80016384 */
    g_CamTarget.x += (g_CamGoalTarget.x - g_CamTarget.x) >> 3; g_CamTarget.y += (g_CamGoalTarget.y - g_CamTarget.y) >> 3;
    g_CamTarget.z += (g_CamGoalTarget.z - g_CamTarget.z) >> 3;                           /* 8001638C..800163D8 */
}

/* 800162A8 Camera_UpdateGoalDistance  Likely [I]: g_CamGoalDist = SquareRoot0(|goal eye - eye|^2) (8001631C). */

/* 80016830 Camera_UpdateRailGoal  Confirmed [I][R]: the dance camera leans along the rail path towards the leader.
 * score_diff = P2 - P1 (caller 80014D8C). s = clamp(diff / 3, -0x1000, 0x1000) * 2; the lean target is s quantised
 * by the u16 run 8004F5AC = {0, 0x3E8, 0x7D0, 0xBB8, 0xFA0, 0xFFFF} (target v[i] while |s| < v[i+1]), and g_CamLean
 * eases 1/8 towards it (80016908..8001692C, 8001696C..8001699C). The goal is the rail sampled at
 * t = (keys-1) * (0x1000 + lean) / 2  (or (0x1000 - lean) when `flip`; 800169C0..800169F8), so lean 0 is the middle
 * of the rail and a P2 lead moves towards its last key; interpolated like a path, written to
 * g_CamGoalEye/Target (80016B08..80016B6C); the live eye/target/roll are restored (80016B70..80016B94). */

/* 800163DC Camera_UpdateAttackTarget  Confirmed [I] (retail)
 * Called only from the rail update while g_CamAttackOwner != 0 (80014DA0). Sets the GOAL (eased by the caller). */
void Camera_UpdateAttackTarget(void)
{
    if (*(s16 *)0x8005FC36 == 0 && *(s16 *)0x8005FC68 == 0) {                 /* 80016404..8001641C: both attack_timers 0 */
        g_CamAttackOwner = 0; g_CamAttackHold = -1; g_CamRoll = 0;            /* 80016428..8001643C */
        return;
    }
    if (g_CamAttackOwner != 3 && g_CamAttackHold > 0) {                        /* 80016444..80016460 */
        u8 *dancer = g_DancerObjects[g_CamAttackOwner == 1 ? 0 : 2];          /* 80016474 / 80016488 */
        /* offset = RotMatrix(0,0,0) applied to (0, 0, 0x708)  (8001EEF8, 80045D7C at 800164A4..800164C4) */
        /* goal target = Actor_GetCameraTarget(dancer) 80016514 (stage 11: dancer +0x14D8 when it is the giant side) */
        /* goal eye = goal target + offset, y >= 0x1F4 (80016560..800165A0) */
        g_CamAttackHold--;                                                     /* 80016610..80016620 */
    } else {
        /* both attacking, or the hold has run out: the wide default (80016624..800166C4)
         * goal target (0, 0x1F5, 0), goal eye (0, 0x1F5, 0xA6A); stage 11: home eye (+0x3E8 z) / home target. */
    }
}

/* 800160D4 Camera_RandomOrbitCut  Confirmed [I]: a hard cut to a random viewpoint around one dancer.
 * yaw/pitch = (rand & 0x3FF) - 0x200 and rand (80016104..80016128), distance rand % 0x1000 + 0x30E (stage 11:
 * rand % 0x200 + 0x1F4) along z (8001612C..80016188); target = Actor_GetCameraTarget(dancer) with y from one of three
 * random height sources (800161B8..8001620C); eye = target + offset (y floor at the dancer height, 80016258..80016268);
 * eye/target scaled by the stage's s16 at +4 (80016278); Camera_LookAt (80016280). No playback mode change. */

/* 80014A6C Camera_Track  Confirmed [I][R]  (mode 2; `sub` != 0 starts, sub == 0 updates) */
void Camera_Track(s32 sub)
{
    extern int Camera_NextRailSlot(void);
    extern void Camera_UpdateRailGoal(s32 score_diff, u8 flip);
    extern void Camera_UpdateGoalDistance(void);
    extern void Camera_RandomOrbitCut(int side);
    extern void ScreenFlash_Start(void);
    extern void Actor_GetCameraTarget(u8 *dancer, VEC4 *out);
    if (sub) {
        g_CamMode = 2; g_CamTrackSub = sub; g_CamTrackTimer = 0;               /* 80014A9C..80014AB0 */
        if (sub == 1) {                                                        /* the dance rail */
            u8 pick = (u8)Camera_NextRailSlot();                               /* 80014AC8 */
            *(u8 *)0x8005E44C = 1;                                             /* 80014ADC */
            g_CamRailFlip = 0;                                                 /* 80014AEC */
            if (g_StageObject[0] == 11) { if (*(s8 *)0x801EA08C == 0) g_CamRailFlip = 1; }        /* 80014B00..80014B20 */
            else if (g_CamIntroState == 3 && g_StageObject[0] != 5 && pick == 2)
                g_CamRailFlip = Random() & 1;                                  /* 80014B24..80014B54 */
            g_CamRailPath = ((u8 **)*(u32 *)(g_StageObject + 0xA4))[(u8)(pick + g_CamRailBase)];  /* 80014B58..80014B7C */
            if (g_CamPrevTurn == 0xFF && *(s8 *)0x8005E3E9) return;            /* 80014B74..80014B98: after a stage event, ease from where we are */
            g_CamEye = g_CamGoalEye; g_CamTarget = g_CamGoalTarget;           /* 80014BA0..80014BFC: else jump to the old goal */
        } else if (sub == 3) {                                                 /* stage-event orbit: goal eye = home eye, z + 4*dist */
            g_StageEventCam.goal_eye.x = g_CamHomeEye.x; g_StageEventCam.goal_eye.y = g_CamHomeEye.y;
            g_StageEventCam.goal_eye.z = g_CamHomeEye.z + g_StageEventCam.orbit_dist * 4;   /* 80014C00..80014C30 */
        }
        return;                                                                /* sub 2: nothing more */
    }
    if (g_CamTrackTimer + g_FrameStep >= 0) g_CamTrackTimer += g_FrameStep;    /* 80014C34..80014C54 */
    switch (g_CamTrackSub) {
    case 1:                                                                    /* 80014C94 */
        if (g_CamAttackOwner == 0) {
            if (g_CamPreSoloBeat && g_ChartIntroBeats < g_BeatIndex && g_BeatTick &&
                g_BeatIndex >= g_CamPreSoloBeat + 2)
                Camera_RandomOrbitCut(g_NextSectionType - 1);                  /* 80014CA8..80014CF8 */
            if (g_ScreenFade.flash_beat && g_ChartIntroBeats < g_BeatIndex && *(u8 *)0x8005FBF6 &&
                g_BeatIndex >= g_ScreenFade.flash_beat + 1)
                ScreenFlash_Start();                                           /* 80014D04..80014D4C */
        }
        if (g_CamPreSoloBeat && g_CamAttackOwner == 0) return;                 /* 80014D54..80014D6C: hold the orbit cut */
        Camera_UpdateRailGoal(g_Score[1] - g_Score[0], g_CamRailFlip);         /* 80014D74..80014D88 */
        if (g_CamAttackOwner) Camera_UpdateAttackTarget();                     /* 80014D90..80014DA0 */
        Camera_EaseToGoal();                                                   /* 80014DA8 */
        Camera_UpdateGoalDistance();                                           /* 80014DB0 */
        Camera_LookAt(&g_CamTarget);                                           /* 80014DBC */
        break;
    case 2: {                                                                  /* close-up: 80014DCC (no caller passes 2 in retail) */
        s32 t = g_CamTrackTimer * 16; VEC4 c;
        if (t > 0x800) t = 0x800;
        g_CamEye.x = g_CamTrackSide == 0 ? -0x140 : 0x140; g_CamEye.y = 0x2F0; g_CamEye.z = 0xFA0;  /* 80014DE8..80014E28 */
        Actor_GetCameraTarget(g_DancerObjects[g_CamTrackSide * 2], &c);        /* 80014E44 */
        /* LoadAverage12(&g_CamEye, &c, 0x1000 - t, t, &g_CamEye) 80014E64 */
        Camera_LookAt(&c);                                                     /* 80014E6C */
        break; }
    case 3:                                                                    /* 80014E7C: stage-event orbit, 1/8 easing */
        if (g_StageEventCam.active) {
            /* target += (event goal target - target) >> 3; eye += (event goal eye - eye) >> 3   80014E90..80014F28 */
        }
        Camera_LookAt(&g_CamTarget);                                           /* 80014F2C */
        break;
    }
}
/* 8001452C Camera_StartTrack  Confirmed [I]: scale 0x100 (80014548), Camera_Track(sub) (80014544), side = a2 (80014554). */

/* ================================================================================================================ */
/* 5. Shot pickers                                                                                                   */
/* ================================================================================================================ */

/* 80013E50 Camera_InitMatch  Confirmed [I]. Callers: Game Flow Match_Prepare 800965AC, VsMatch_LoadScene 80099CD4,
 * Practice 8009DA18. Starts the intro shot = stage slot 0 at a quarter key per tick (150 keys on Heat and Shorty:
 * 600 ticks, 10 s). */
void Camera_InitMatch(void)
{
    extern void Camera_StartDance(void);
    g_CamHomeEye.x = 0; g_CamHomeEye.y = 0x1F5; g_CamHomeEye.z = 0xA6A;        /* 80013E58..80013E78 */
    g_CamHomeTarget.x = 0; g_CamHomeTarget.y = 0x1F5; g_CamHomeTarget.z = 0;   /* 80013E7C..80013E8C */
    *(s32 *)0x8005E4C0 = 0; *(u8 *)0x8005E4C4 = 0; *(s16 *)0x8005E548 = 0;     /* 80013E94..80013EA4: roll shake, distance
                                                                                  quarter flag, distance (never written again
                                                                                  by retail exe code [I]; 0 in [R])           */
    Camera_Reset();                                                            /* 80013EA0 */
    if (g_GameType == 4 && g_StageObject[0] == 0) {                           /* 80013EAC..80013ECC: Dance View on Heat */
        g_CamIntroState = 1; Camera_StartDance();                              /* 80013ED8..80013EDC: no intro flight */
    } else {
        Camera_PlayPathUnscaled(((u8 **)*(u32 *)(g_StageObject + 0xA4))[0], -0x400, (VEC4 *)0x80052020);  /* 80013EF4..80013F04 */
    }
    /* NB: the Dance View branch's g_CamIntroState = 1 is overwritten with 0 at 80013F70 below. */
    *(s32 *)0x8005E3C0 = 0; g_CamTrackSide = -1; *(s32 *)0x8005E4C8 = 0;      /* 80013F14..80013F28 (lean, side, shake) */
    g_CamPrevResults = 0; g_CamPrevFever = 0; g_CamPrevTurn = 0; g_CamPrevSectionBeats = 0;   /* 80013F30..80013F48 */
    g_CamPreSoloBeat = 0; g_CamAttackOwner = 0; *(u8 *)0x8005E44C = 0; g_CamP1SoloCount = 0;  /* 80013F50..80013F68 */
    g_CamIntroState = 0; g_CamPathScale = 0x100;                               /* 80013F70, 80013F78 */
    /* srand(rand() * GetRCnt(0xF2000002))  80013F74..80013F94 */
    /* Camera_InitRailDeck 80013F9C; ScreenFade_Reset 80013FA4; Camera_ClearStageEvent 80013FAC */
}

/* 80016BA8 Camera_StartDance  Confirmed [I]: the end of the intro shot (Exe_FrameUpdateA 80013694, or Camera_InitMatch).
 * Normal play: start the rail (track 1), compute the lean-0 goal, then a 30-tick LINEAR blend to it. On Shorty the
 * current eye/target are first moved into the stage rig's frame, because from now on (g_CamIntroState != 0)
 * Camera_BuildView composes Shorty's moving rig. */
void Camera_StartDance(void)
{
    extern void Camera_StartTrack(s32 sub, s32 unused, s32 side);
    extern void Camera_UpdateRailGoal(s32, u8);
    extern void Camera_BlendTo(s32 ticks, VEC4 *eye, VEC4 *target);
    if (g_GameType == 5) return;                                               /* 80016BCC */
    if ((u16)(g_GameType - 3) >= 3) {                                          /* 80016BD4..80016BE0: matches */
        if (g_StageObject[0] == 5) {                                           /* 80016BFC */
            /* m = TransposeMatrix(stage+0x34) 80016C04 (80017E8C); eye = m * (eye - rig.t) 80016C14;
               target = m * (target - rig.t) 80016C24 (80017EB8: rig translation at stage +0x48..+0x50) */
        }
        g_CamGoalEye = g_CamEye; g_CamGoalTarget = g_CamTarget;                /* 80016C3C..80016C90 */
        Camera_StartTrack(1, 0, -1);                                           /* 80016C8C */
        Camera_UpdateRailGoal(0, 0);                                           /* 80016C98 */
        if (g_StageObject[0] == 11 && *(s8 *)0x801EA08C == 0) {                /* 80016CB0..80016CC4 */
            g_CamGoalEye.x = -g_CamGoalEye.x; g_CamGoalTarget.x = -g_CamGoalTarget.x;
        }
        Camera_BlendTo(30, &g_CamGoalEye, &g_CamGoalTarget);                   /* 80016CEC (mode 4; mode 0 when done) */
        return;
    }
    /* game types 3/4: fixed 30-tick blends: stage 11 local views 80016D20..80016D60; kind 5 rig-local 8004F5C8/8004F5D8
       (80016D88..80016DCC); others to eye 8004F5B8 = (0,501,2666), target 8004F5D8 = (0,501,0) (80016DDC..80016DE8). */
}

/* 80016E0C Camera_StartSectionShot  Confirmed [I][R]: g_SectionTurn changed, or a solo got longer (Exe_FrameUpdateA 80013CAC). */
void Camera_StartSectionShot(VEC4 *offset)
{
    extern void Camera_StartTrack(s32, s32, s32);
    extern void Camera_EndStageEvent(void);
    extern void Actor_GetCameraTarget(u8 *dancer, VEC4 *out);
    u8 turn = g_SectionTurn, kind;
    u32 slot; s32 ticks; int side;
    if (turn == 0 || turn == 3) {                                              /* 80016E3C..80016E5C */
        if (g_StageEventCam.active) return;                                    /* 80016E64..80016E6C */
        if (turn == 0 && (u8)(g_StageObject[0] - 7) < 2) return;               /* 80016E74..80016E98: stages 7, 8 */
        if (g_CamIntroState == 2) { g_CamIntroState = 3; g_CamMode = 2; }      /* 80016EA8, 80016ECC, 80016ED8: resume the rail */
        else if (g_CamIntroState == 3) Camera_StartTrack(1, 0, -1);            /* 80016EBC: new rail from the deck */
        else {                                                                 /* 80016EDC..80016F4C */
            g_CamIntroState = 3; Camera_StartTrack(1, 0, -1);
            g_CamHomeEye = g_CamEye; g_CamHomeTarget = g_CamTarget;
        }
        return;
    }
    if (turn != 1 && turn != 2) return;                                        /* 80016E58 */
    side = turn != 1;                                                          /* 80016F60 */
    if (g_StageEventCam.active) Camera_EndStageEvent();                        /* 80016F54..80016F64 */
    if (!side && g_CamP1SoloCount < 2) g_CamP1SoloCount++;                     /* 80016F6C..80016F8C */
    kind = g_StageObject[0];
    /* Durations: ticks = g_BeatTimes[b - 1 + N] - g_BeatTimes[b - 1], b = g_BeatIndex: the path is stretched over the
       section (N = 8 when g_SectionBeatsLeft < 9, else 16, or 20 when > 16). Slots (Random() % count + base): */
    if (kind == 5) {                                                           /* Shorty 80016FD4 */
        /* < 9 beats: N 8, slot 4 + rand % 7 (80016FEC..80017038)
           else N 16; 8005FB72 != 0: slot 4 + rand % 7 (8001706C..8001709C); otherwise an eligibility row of
           8004F5E1 or 8004F611 (8 bytes: count, 7 enable flags) chosen by (8005FBA0 - 1) * 2 + (g_SectionTurn or
           8005FB5C) (800170A0..8001710C): r = rand % count, then skip disabled entries; slot r + 4 (80017110..80017178) */
    } else if (kind == 0) {                                                    /* Heat 8001717C */
        /* < 9 beats: N 8, slot 0xF + rand % 6 (80017190..800171DC)
           else: count = Heat overlay byte 801E71A1 ? 7 : 10, minus 2 when 801E71A0 (800171E0..80017214); N 16 or 20;
           r = rand % count; when 801E71A0: r >= 2 -> r+1, then r >= 6 -> r+1; always: r >= 5 -> r+1
           (80017278..800172C4); slot r + 4. So slot 9 is never picked on Heat's long solos; with 801E71A0 set,
           slots 6, 9 and 11 are never picked. */
    } else if (kind == 3) {                                                    /* 800172D0: < 9: 0xF + rand % 5; else 4 + rand % 8 */
    } else if (kind == 11) {                                                   /* 800174A0..80017680: stage 11, see listing */
    } else {                                                                   /* 800173A8: every other stage (Comet = kind 2) */
        /* < 9 beats: N 8, slot 0xF + rand % 6; else N 16/20, slot 4 + rand % 0xB */
    }
    slot = 0; ticks = 0;                                                       /* (placeholders for the cases above) */
    Actor_GetCameraTarget(g_DancerObjects[side * 2], offset);                  /* 80017478 */
    CameraOffset_SetDefaultFlags(offset);                                      /* 80017480: 0x7E */
    if (side == 1) offset->flags |= 0x100;                                     /* 8001748C..8001749C: P2 solo is mirrored */
    Camera_PlaySlot(slot, ticks, offset);                                      /* 80017694 */
}

/* 8001525C Camera_StartResultShot  Confirmed [I]: rising edge of g_ResultPosesStarted (Exe_FrameUpdateA 80013CD8).
 * winner_out = 8004F2E8. Slots: ordinary stages "winner" 0x18 + rand%3 (24..26), "loser" 0x15 + rand%3 (21..23);
 * Shorty 0xD + rand%2 (13, 14) and 0xB + rand%2 (11, 12); stage 11 7 + rand%3 and 4 + rand%3. Speed -0x400. */
void Camera_StartResultShot(s32 *winner_out, VEC4 *offset)
{
    extern void Actor_GetCameraTarget(u8 *, VEC4 *);
    s32 w = g_MatchWinner == 1 ? 0 : g_MatchWinner == 2 ? 1 : -1;              /* 80015270..800152B4 */
    u8 kind = g_StageObject[0];
    u32 base, count;
    *winner_out = w;
    if (w < 0) { Camera_Reset(); return; }                                     /* 800152C0 -> 800156B8: draw = home view */
    if (g_DancerObjects[w * 2][7] && !g_DancerObjects[(w ^ 1) * 2][7]) {       /* 800152D4..80015308: actor byte +7 (Unknown) */
        /* frame the OTHER dancer: target offset = its camera target, y = its height (+0x1538) */
        if (kind == 5)       { base = 0xB;  count = 2; offset->flags = 0xFE; } /* 80015338..800153B4 */
        else if (kind == 11) { base = 4;    count = 3; offset->flags = 0;    } /* 80015360..8001536C */
        else                 { base = 0x15; count = 3; offset->flags = 0xFE; } /* 80015370..800153B4 */
        if (w == 0) offset->flags |= 0x100;                                    /* 800153BC..800153DC */
        Camera_PlaySlot(base + Random() % count, -0x400, offset);              /* 800153E0..800156A8 */
        return;
    }
    if (kind == 5) {                                                           /* 80015434..80015480 */
        Actor_GetCameraTarget(g_DancerObjects[w * 2], offset);
        offset->y = *(s32 *)(g_DancerObjects[w * 2] + 0x1538); offset->flags = 0xF0; g_CamTargetLift = 0;
        base = 0xD; count = 2;                                                 /* target-only offset: the eye keeps the path */
    } else if (kind == 11) { base = 7; count = 3; offset->flags = 0; }         /* 80015484..80015490 */
    else {
        Actor_GetCameraTarget(g_DancerObjects[w * 2], offset);                 /* 800154A8 */
        offset->flags = 0xFE; g_CamTargetLift = 0; base = 0x18; count = 3;     /* 800154B0..800154BC */
    }
    if (w != 0) offset->flags |= 0x100;                                        /* 800154C0..800154DC */
    if (kind != 5 && kind != 11) {
        /* r = rand % 3; pose byte = 8004F41C[(char_clip_table[dancer+5] - 0x8C)*4 + r + dancer[4]*16] (80015518..80015578)
           bit 0: g_CamTargetLift = node.y - height (800128CC, 800155C0..800155D8); bit 1: offset x/z moved by the
           difference of two node positions (800155DC..80015638). Slot 0x18 + r. */
    }
    Camera_PlaySlot(base + Random() % count, -0x400, offset);                  /* 80015680..800156A8 */
}

/* 800156E8 Camera_FeverShots  Confirmed [I]: g_FeverStarted with g_FeverMode 1 (Exe_FrameUpdateA 80013D08), every frame. */
void Camera_FeverShots(s32 *winner, VEC4 *offset)
{
    extern void Camera_FeverFinaleCuts(int side, s16 *state);
    extern void Actor_GetCameraTarget(u8 *, VEC4 *);
    u8 kind = g_StageObject[0];
    if (!g_CamPrevFever) {                                                     /* 80015718: first Fever frame */
        *(s8 *)0x8005E3A3 = -1; *(s16 *)0x8005E3A4 = 0; *(u8 *)0x8005E3A6 = *(u8 *)winner;  /* 80015720..80015740 */
        *(u8 *)0x8004F53C = (Random() & 3) == 0;                               /* 8001573C..80015754: 1 Fever in 4 strobes */
        if (kind == 5) { *(u8 *)0x8005E3A0 = 0; *(u8 *)0x8005E3A1 = 7; *(u8 *)0x8005E3A2 = 7; }   /* 80015778..80015794 */
        else if (kind == 11) { /* 80015798..80015848: side-dependent opening shot 0xB + 801EA093 */ }
        else { *(u8 *)0x8005E3A0 = 1; *(u8 *)0x8005E3A1 = 6; *(u8 *)0x8005E3A2 = 0; }             /* 80015850..80015868 */
    }
    if (kind != 5 && kind != 11 && *(u8 *)0x8004F53C && g_ChartIntroBeats < g_BeatIndex)
        Camera_FeverFinaleCuts(*(u8 *)0x8005E3A6, (s16 *)0x8005E3A4);         /* 800158A0..800158E4 */
    if (!g_BeatTick || (g_BeatIndex & 7) != 1 || g_BeatIndex <= g_ChartIntroBeats) return;    /* 800158F0..80015928 */
    {   /* one shot every 8 beats */
        u32 shared = kind != 5 ? 0x100 : 0;                                    /* 80015940..80015948 */
        u8 *dancer = g_DancerObjects[*winner * 2];
        if (*(s8 *)0x8005E3A3 < 0) { offset->x = 0; offset->y = *(s32 *)(dancer + 0x1538); offset->z = 0; }  /* 8001595C..80015988 */
        else Actor_GetCameraTarget(dancer, offset);                            /* 800159A4 */
        if (kind != 11) CameraOffset_SetDefaultFlags(offset); else offset->flags = 0x7E;     /* 800159C4 / 800159D4 */
        if (kind == 5) offset->flags |= 0x7E;                                  /* 800159E8..800159FC */
        if (g_BeatIndex >= 0x20) {                                             /* 80015A00..80015A0C: the finale */
            if (kind == 5) Camera_PlaySlot(0x100 + *(u8 *)0x8005E3A2 + (Random() & 1), -0x400, offset);   /* 80015A2C..80015A4C */
            else           Camera_PlaySlot(shared | *(u8 *)0x8005E3A2, -0x400, offset);                  /* 80015A5C..80015A68 */
            return;
        }
        {
            s32 ticks = g_BeatTimes[g_BeatIndex + 7] - g_BeatTimes[g_BeatIndex - 1];   /* 80015A78..80015AA8: 8 beats */
            s8 last = *(s8 *)0x8005E3A3; u32 n = *(u8 *)0x8005E3A1, r;
            if (last < 0) r = Random() % n;                                    /* 80015AAC..80015AD8 */
            else { r = Random() % (n - 1); if (r == (u32)last) r++; }          /* 80015ADC..80015B18: never the same twice */
            if (kind == 5) {                                                   /* 80015B3C..80015B84 */
                u8 *e = (u8 *)0x8004F540 + 2 * (*(u8 *)0x8005E3A0 + r);       /* {stage slot, start sixteenth} */
                Camera_PlayPathWindow(((u8 **)*(u32 *)(g_StageObject + 0xA4))[e[0]], 16, ticks, e[1], 8, offset);
            } else
                Camera_PlaySlot(shared + *(u8 *)0x8005E3A0 + r, ticks, offset);  /* 80015B88..80015B94 */
            *(s8 *)0x8005E3A3 = (s8)r;                                         /* 80015B84 / 80015B98 */
        }
    }
}

/* 80015BC0 Camera_FeverMode2Shots  Likely [I]: g_FeverStarted with g_FeverMode != 1, stage != 11 (80013D34).
 * First frame: script = 8004F59C[rand % 3] = list of {s16 who (0/1 dancer by 8005E3B4, 2 both), s16 beats}, ends -1:
 *   8004F550 {2,8}{1,4}{0,4}{1,8}{0,8}; 8004F568 {0,8}{1,8}{2,8}{1,4}{0,4}; 8004F580 {0,4}{1,4}{2,8}{2,8}{1,4}{0,4}.
 * Each due beat (g_BeatIndex >= 8005E3B0): a shared slot (Fever package) over that many beats:
 *   4-beat entries 0x100 + (0 | Shorty 0xB) + pick of 4, 8-beat entries 0x100 + (4 | Shorty 0xF) + pick of 4
 *   (no repeat, 8005E3B8 / 8005E3B9; 80015F80..80016070); who 0/1: target that dancer, mirrored for 1; who 2: target
 *   the dancers' midpoint 800177FC with flags 0x20 (80015F3C..80015F7C). End of script: 0x100 | (8 + rand&1) (Shorty
 *   0x13 + rand&1), or 0x100 | 0xA (Shorty 0x15) when 8005E3B7 (no winner) (80015D78..80015E74). */

/* 800176C0 Camera_FeverFinaleCuts  Likely [I]: ordinary stages, 1 Fever in 4 (8004F53C). Beats 0x1D..0x1F measure
 * frames per beat into 8004F648 = frames / 12 + 1 (80017760..800177D8); at beat 0x20 every 8004F648-th call:
 * Camera_Reset + Camera_RandomOrbitCut(winner) (800176E0..80017730), i.e. rapid hard cuts on the last beat. */

/* ================================================================================================================ */
/* 6. Stage-event shots                                                                                              */
/* ================================================================================================================ */
/* 800180E4 Camera_StartStageEventShot  Confirmed [I]: Exe_FrameUpdateA 80013C10 when g_StageEventCueChanged.
 * type (8005FBA8, jump table 80010180): 0 Camera_PlaySlot(8005FBA1, length beats, offset flags 0) (8001813C..80018190);
 * 1..4 orbit (track 3) with distance 0x4B0 / 0x12C / 0x258 / 0x320 and look goal 8001838C (80018200..8001827C);
 * 5 move the EYE to the last key of stage slot 8005FBA1 (the key's target goes to a stack temporary, 800181CC) and
 * hold (mode 0) (8001819C..800181FC). Heat uses type 2 and type 0 (slot 27); Shorty type 0 only (slots 15/16/17). */
void Camera_StartStageEventShot(VEC4 *offset)
{
    u8 kind;
    /* ... type dispatch above ... */
    kind = g_StageObject[0];
    g_StageEventCam.keep_view_at_end =
        !(kind == 3 || kind == 5 || (kind == 10 && *(s8 *)0x8005FB46 == 2) || (kind == 4 && *(s8 *)0x8005FB46 == 3));  /* 8001828C..800182F4 */
    g_StageEventCam.active = 1; g_StageEventCamBusy = 1;                       /* 80018300, 80018310 */
    g_StageEventCam.end_beat = g_BeatIndex + (g_StageEventLen >> 8);           /* 80018314..8001833C */
    g_StageEventCam.no_rig = g_StageEventNoRig == 1;                           /* 80018318..80018340 */
}
/* 8001834C Camera_ApplyEventLookTarget  Confirmed [I]: when 8005FBE6 != 0, target = (8005FBE0, E2, E4). */
/* 8001838C Camera_SetEventLookGoal  Confirmed [I]: event goal target = 8005FBE0.. when 8005FBE6, else the dancers' midpoint. */
/* 800183E8 Camera_UpdateStageEvent  Confirmed [I] (80013C2C while active): ends when end_beat < g_BeatIndex or an
 * attack owns the camera (800183F4..80018414). */
/* 80018434 Camera_EndStageEvent  Confirmed [I] */
void Camera_EndStageEvent(void)
{
    if (g_StageEventCam.no_rig) {                                              /* 8001845C..80018464 */
        /* eye/target into the stage rig frame (80017E8C/80017EB8, 8001846C..800184A0) */
        if (!g_StageEventCam.keep_view_at_end) {                               /* 800184A4..80018508 */
            g_CamRoll = 0; g_CamEye = g_CamGoalEye; g_CamTarget = g_CamGoalTarget;   /* cut back to the rail goal */
        }
    }
    /* Without no_rig the view is left alone here; the forced section shot that follows restarts the rail, and
       Camera_Track's start (80014B74..80014BFC) jumps to the old rail goal unless keep_view_at_end. */
    g_StageEventCamBusy = 0; g_StageEventCam.active = 0; g_StageEventCam.end_beat = 0;   /* 80018518..80018524 */
    g_CamPrevTurn = 0xFF;                                                      /* 8001852C: forces a section shot this frame */
    g_CamPrevSectionBeats = g_SectionBeatsLeft;                                /* 80018554 */
}
/* 80018088 Camera_ClearStageEvent  Confirmed [I]: active/busy 0, goals = 80052020 (zero). */

/* ================================================================================================================ */
/* 7. Screen flash used at the pre-solo cut                                                                          */
/* ================================================================================================================ */
/* 80018560 ScreenFade_Reset Confirmed; 80018584 ScreenFlash_Start Likely: mode 2, level 0, speed 0x36, blend 1;
 * 800185AC ScreenFade_Update Confirmed (each frame, 80013DDC): mode 1 level -= speed to 0; mode 2 level += speed,
 * stops (level 0) at >= 0x100; mode 3 hold; 80018680 ScreenFade_Draw Confirmed: full-screen 512x240 TILE of grey
 * `level` with semi-transparency mode `blend`. */

/* ================================================================================================================ */
/* 8. The director: Exe_FrameUpdateA 8001361C  Confirmed [I][R]                                                     */
/* ================================================================================================================ */
void Exe_FrameUpdateA(void)
{
    extern void Stage_RunUpdate(void);                     /* 8002F1A8: 80052F10[kind] */
    extern void Camera_StartDance(void), Camera_StartSectionShot(VEC4 *), Camera_StartStageEventShot(VEC4 *);
    extern void Camera_UpdateStageEvent(void), Camera_FeverMode2Shots(s32 *, VEC4 *);
    extern void Camera_StartResultShot(s32 *, VEC4 *), Camera_FeverShots(s32 *, VEC4 *);
    extern void ScreenFade_Update(void), Camera_ApplyShake(void), Camera_BuildView(void);
    VEC4 offset;                                                               /* sp+0x10 */
    u8 kind;
    Stage_RunUpdate();                                                         /* 80013644 */

    /* (a) intro -> dance: when the intro shot ends or the intro beats are over */
    if (g_CamIntroState == 0 && (g_BeatAheadIndex >= g_ChartIntroBeats || g_CamMode == 0)) {   /* 80013654..8001368C */
        g_CamIntroState = 1; Camera_StartDance();                              /* 80013694..80013698 */
    }
    if (g_CamIntroState == 1 && g_CamMode == 0) {                              /* 8001369C..800136B4: the 30-tick blend is over */
        g_CamIntroState = 2; g_CamHomeEye = g_CamEye; g_CamHomeTarget = g_CamTarget;   /* 800136C4..8001371C */
    }
    if ((u16)(g_GameType - 3) < 3) goto play;                                  /* 80013724..80013734: practice, Dance View, ending */

    kind = g_StageObject[0];
    /* (b) attacks, only in 0 / both sections and while no attack shot runs */
    if ((g_SectionTurn == 0 || g_SectionTurn == 3) && g_CamAttackOwner == 0) { /* 80013740..80013770 */
        u8 p1 = *(u8 *)0x8005FC44, p2 = *(u8 *)0x8005FC76;                     /* MatchSide[0/1].attack_state */
        if (p1 && p2) { g_CamAttackOwner = 3; g_CamAttackHold = 0; }           /* 800137A0..800137AC */
        else if (p1 || p2) {
            g_CamAttackOwner = p1 ? 1 : 2; g_CamAttackHold = 30;               /* 800137B0..800137C4 / 80013804..80013814 */
            if (kind == 11 && (*(s8 *)0x801EA08C != 0) == (p1 == 0)) g_CamAttackHold = 25;   /* 800137C8..8001383C */
        }
    }
    /* (c) pre-solo random cut (not on Shorty, not on stage 11) */
    if (kind != 11 && kind != 5) {                                             /* 80013850..8001387C */
        if (g_CamPreSoloBeat) {                                                /* 80013884..80013918 */
            if (g_CamPrevTurn != g_SectionTurn && !g_MatchFinished && (u8)(g_SectionTurn - 1) < 2) {
                g_CamPreSoloBeat = 0; g_CamEye = g_CamPreSoloEye; g_CamTarget = g_CamPreSoloTarget;   /* restore */
            }
        } else if (g_BeatTick && g_CamAttackOwner == 0) {                      /* 80013920..8001393C */
            int arm = 0;
            if (g_SectionBeatsLeft == 5 && g_SectionTurn == 3 && (u8)(g_NextSectionType - 1) < 2) arm = 1;  /* 80013944..80013978 */
            else if (g_BeatIndex < g_ChartTotalBeats - 5 && g_NextSectionType == 0) {
                /* look ahead in the chart (g_ChartCursor, 800139BC..80013A48): s16 word +0 >= 0, byte +3 is 1 or 2
                   (a solo) with s16 +2 >= 0, and (word +0 & 0xFF) + g_SectionBeatsLeft == 5 -> arm */
            }
            if (arm && ((u8 *)0x8004F2EC)[kind * 3 + g_CamP1SoloCount]) {      /* 80013A54..80013A80: 1 on kinds 0..11 */
                g_CamPreSoloBeat = g_BeatIndex;                                /* 80013A94 */
                if (Random() & 1) g_ScreenFade.flash_beat = g_BeatIndex;       /* 80013A90..80013AAC: half the time a flash */
                g_CamPreSoloEye = g_CamEye; g_CamPreSoloTarget = g_CamTarget;  /* 80013AB0..80013B0C */
            }
        }
    }
    if (g_ScreenFade.flash_beat && g_ChartIntroBeats < g_BeatIndex && g_CamPrevTurn != g_SectionTurn &&
        (u8)(g_SectionTurn - 1) < 2)
        g_ScreenFade.flash_beat = 0;                                           /* 80013B14..80013B60 */

    /* (d) stage-event shot: not in results/Fever; in 0/both sections without an attack, or in a 0 section */
    if (!g_ResultPosesStarted && !g_FeverStarted &&
        ((g_CamAttackOwner == 0 && (u8)(g_SectionTurn - 1) >= 2) || g_SectionTurn == 0) &&
        g_StageEventCueChanged && g_BeatIndex < g_ChartTotalBeats - 9)         /* 80013B68..80013C08 */
        Camera_StartStageEventShot(&offset);                                   /* 80013C10 */
    if (g_StageEventCam.active) Camera_UpdateStageEvent();                     /* 80013C1C..80013C2C */

    /* (e) section shot: the turn changed, or a solo of the same side got longer */
    if ((g_CamPrevTurn != g_SectionTurn ||
         ((u8)(g_SectionTurn - 1) < 2 && (u32)g_CamPrevSectionBeats < (u32)g_SectionBeatsLeft)) &&   /* 80013C34..80013C74 */
        !g_MatchFinished && g_BeatIndex < g_ChartTotalBeats - 3)               /* 80013C7C..80013CA4 */
        Camera_StartSectionShot(&offset);                                      /* 80013CAC */

    /* (f) result shot on the rising edge */
    if (g_ResultPosesStarted && !g_CamPrevResults)                             /* 80013CB4..80013CCC */
        Camera_StartResultShot((s32 *)0x8004F2E8, &offset);                    /* 80013CD8 */

    /* (g) Fever Time */
    if (g_FeverStarted) {                                                      /* 80013CE0..80013CE8 */
        if (g_FeverMode == 1) Camera_FeverShots((s32 *)0x8004F2E8, &offset);   /* 80013D08 */
        else if (kind != 11) Camera_FeverMode2Shots((s32 *)0x8004F2E8, &offset);   /* 80013D34 */
    }
    g_CamPrevResults = g_ResultPosesStarted; g_CamPrevFever = g_FeverStarted;  /* 80013D4C, 80013D54 */
    g_CamPrevTurn = g_SectionTurn; g_CamPrevSectionBeats = g_SectionBeatsLeft; /* 80013D58, 80013D5C */

play:
    g_CamGoalDist = -1;                                                        /* 80013D68 */
    switch (g_CamMode) {                                                       /* 80013D6C..80013DD8 */
    case 1: Camera_PlayPath(0, 0, (VEC4 *)0x80052020); break;                  /* 80013DA4 */
    case 0: Camera_HoldUpdate(); break;                                        /* 80013DD4 */
    case 2: Camera_Track(0); break;                                            /* 80013DB4 */
    case 4: Camera_Blend(0, 0, 0); break;                                      /* 80013DC4 */
    }
    ScreenFade_Update();                                                       /* 80013DDC */
    if (*(s32 *)0x8005E4C8 > 0) Camera_ApplyShake();                           /* 80013DE8..80013DF8 */
    if (g_GeomScreenH < 1) g_GeomScreenH = 1;                                  /* 80013E04..80013E14 */
    Camera_BuildView();                                                        /* 80013E18 */
}
