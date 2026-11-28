/*
 * ending_host_retail.c -- the retail post-clear sequence ("Stage Play", BUST2.BIN entry 3 at 8008F6C0): state 26
 * init, state 27 update up to the director's first event, the outro and the exit back to Title.
 *
 * RETAIL RECONSTRUCTION, USA. Read 2026-11-25 from untouched bytes only:
 *   SLUS_011.59 sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab
 *   BUST2.BIN   sha256 e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5
 *   entry 3 DBI_ sha256 60ee0bae16ed22c6616f4e318fe06e78e474f8fff8d35072798cfca86a2a3168 (body 0xAC71, zero 0x12FB73)
 *   entry 245/0 (stage 12 DBI_) sha256 49d19c19da749a39808610466d1deadf03bcdff86d0c8f81fadafbed743c1ba0
 *   entry 320/0 (host DBI_, Heat) sha256 105078686aabef031b9b11622fa1a7d915a8b7d0f6a1fd9bf84455757432a049
 * Listings: notes/vanilla_ending_20261125/static/listings/e3_*.lst, e245_*.lst. Script dump:
 * notes/vanilla_ending_20261125/static/scripts_decoded.txt (decode_scripts.py). Map: ../STATIC_MAP.md there.
 * Documentation only (not compiled). Earlier readable C in this folder (ending_subtitles.c, ending_music.c,
 * ending_pictures.c) covers the display/music steps in detail; ending_identity.c is CE. The CE build rewrites the
 * init's script choice (80092540..80092708) and adds code in this overlay: NOTHING below is CE.
 *
 * Naming: "Stage Play" is this project's Studio name for entry 3 (docs/BUST2_BIN.md, Likely from the mode table);
 * the disc has no string for it. What retail shows after a campaign clear is ONE scene, this one: no other state runs
 * between the final win and the ending host (STATIC_MAP.md s1). The "ending host" is the TV-studio presenter, character
 * id 0x12 on the P2 side, dancing with the winner on stage 12 (entry 245) while the credits theme plays.
 */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern s32  g_GlobalState, g_FlowPhase, g_FlowStep, g_FlowSubStep;  /* 8005E7B4/B8/BC/C0 */
extern s32  g_NextState; extern u8 g_NextOverlayMode;            /* 80060CC0 / 80060CC4 */
extern s16  g_GameType;                                          /* 8005E6A4 */
extern s32  g_SelChar[2];                                        /* 8005FB90/94 */
extern u8   g_SelCostume[2];                                     /* 8005FB58/59, 1 = second costume */
extern s8   g_ActiveSide;                                        /* 8005FBB8 */
extern u32  g_TotalScore;                                        /* 8005FBA4 */
extern u32  g_SaveLowestRankScore;                               /* 8004F6CC = g_Save +0x7C, ranking[5].score */
extern u8  *g_Actors[4];                                         /* 80060E30: P1, P1 companion, P2, P2 companion */
extern s32  g_VsyncsThisFrame;                                   /* 8006EE8C */
extern u16  g_PadPressed[];                                      /* 8005FD60 + side * 8 + 2 */
/* Scene loader inputs (mode_lifecycle_retail.c) */
extern u8   g_SceneCharP1, g_SceneCharP2, g_SceneStageId;        /* 8008A318 / 8008A319 / 8008A308 */
extern u8  *g_SceneBufP1, *g_SceneBufP2, *g_StageHeapBase;       /* 8008A310 / 8008A314 / 8008A304 */

/* Ending state: all inside entry 3's zero-filled area (8009A331..801C9EA4), so state 33 cleared it. */
extern s32  g_EndingTimer;                  /* 801C9EA0  script clock, 1/60 s ticks */
extern const s32 *g_ScriptMusic;            /* 801C9D88  slot 0 {time, xa track} */
extern s32  g_EndingMusicState;             /* 801C9D8C  0 idle, 1 starting, 2..3 settle */
extern const s32 *g_ScriptVibration;        /* 801C9D90  slot 1 {time, 1 = vibrate} */
extern const s32 *g_ScriptCamera;           /* 801C9D94  slot 2, 12-byte records */
extern const s32 *g_ScriptDisplay;          /* 801C9D98  slot 3, 16-byte records (ending_subtitles.c) */
extern const s32 *g_ScriptEffects;          /* 801C9E6C  slot 4, 24-byte records */
extern const s32 *g_ScriptDirector;         /* 801C9E70  slot 5 {time, u8 kind, u8, u16 arg} */
extern const s32 *g_ScriptSound;            /* 801C9E74  slot 9 {time, u8 kind, u8, u16 id} */
extern const s32 *g_ScriptUnused[3];        /* 801C9E78/7C/80  slots 6-8: written by the init, never read (USA) */
extern void *g_Ending9E84;                  /* 801C9E84  = 800996DC (table of 8-byte entries), Unknown use */
extern s32  g_EndingOutroState;             /* 801C9E8C  0 = none; 1..3 running (80091980) */
extern u8   g_EndingStageHook;              /* 801C9E90  1 -> call stage-12 801E0EC8 every frame */
extern u8   g_EndingBankCount[2];           /* 801C9E91 / 801C9E92 (bank loads, ending_subtitles.c) */
extern s8   g_EndingMusicTrack;             /* 801C9E93  last XA track started, -1 none */
extern s32  g_EndingFade, g_EndingFadeStep; /* 801C9E94 / 801C9E98  (level << 12) */
extern s32  g_EndingOutroCounter;           /* 801C9E9C */
extern u8   g_EndingFirstFrames[2];         /* 801C9D84 / 801C9D85  count to 2: the clock waits two frames */
extern s32  g_DisplaySlots[16][3];          /* 801C9DA8  {end, x/y, type...}; -1 = free */

typedef void (*EndingHandler)(int event);
extern EndingHandler g_EndingHandler[18];   /* 80099900 (entry 3 data), index = winner id. Heat 8008F858 (entry 3),
                                             * others in the P1 slot 801CC5xx, the stage-12 slot 801DCxxx, or the host
                                             * slot (801D3BE0, 801D4388, 801D52AC for 12..17). Valid only in state 27. */

/* ------------------------------------------------------------------------------------------------------------
 * 80092450 Ending_Init, g_StateTable[26]. Confirmed. Runs once, right after state 33 installed entry 3.
 */
void Ending_Init(void)
{
    s32 winner; u8 costume;
    g_GameType = 5;                                              /* 80092460 */
    *(s32 *)0x8005E6CC = 2;                                      /* 80092474 (meaning Unknown) */
    Frame_ResetGraphics();                                       /* 80092470 (8002CA20) */
    Display_SetSize(0x200, 0xF0);                                /* 8009247C (8001ED78) */
    Xa_Stop();                                                   /* 80092484 (800356F8) */
    /* Entry 8 (shared archive: index to 8009C798, TIMs uploaded via the scratch at 8009C7A8), CD read now. */
    Match_LoadSharedArchive((u8 *)0x8009C798, (u8 *)0x8009C7A8); /* 8009248C..80092494 (8001DFAC) */
    if (g_ActiveSide == 0) { winner = g_SelChar[0]; costume = g_SelCostume[0]; }  /* 800924A8..800924C0 */
    else                   { winner = g_SelChar[1]; costume = g_SelCostume[1]; }  /* 800924C8..800924D8 */
    g_SceneCharP1 = winner + (costume == 1 ? 0x20 : 0);          /* 800924E0..800924F8: the winner, always P1 slot */
    g_SceneCharP2 = 0x12;                                        /* 800924FC..80092504: the host */
    g_SceneStageId = 12;                                         /* 80092508..80092510: TV studio, entry 245 */
    g_SceneBufP1 = (u8 *)0x8009C7A8;                             /* 8009251C: scratch + winner model package */
    g_SceneBufP2 = (u8 *)0x80113A44;                             /* 8009252C: host model package */
    g_StageHeapBase = (u8 *)0x8018ACE0;                          /* 8009253C: stage record/model + init heap */
    Scene_LoadStep(0);                                           /* 80092538: sub-step 0, no portraits (type 5) */

    /* USA script choice: winner 6 (Pander) -> lists in the stage-12 overlay (801E5A78..), everyone else -> the
     * common lists in the host overlay (801D915C..). Byte-identical in all 12 host overlays (STATIC_MAP.md s3).
     * The per-character tables at 80099EAC.. are not read (docs/ENDINGS.md). */
    g_EndingTimer = 0;                                           /* 80092548 */
    g_EndingFirstFrames[0] = g_EndingFirstFrames[1] = 0;         /* 80092550, 8009255C */
    g_ScriptMusic    = winner == 6 ? (s32 *)0x801E5A78 : (s32 *)0x801D915C;   /* 80092554..8009257C */
    g_EndingMusicState = 0;                                      /* 8009258C */
    g_ScriptVibration = winner == 6 ? (s32 *)0x801E5A88 : (s32 *)0x801D916C;  /* ..800925AC */
    g_ScriptCamera   = winner == 6 ? (s32 *)0x801E5A90 : (s32 *)0x801D9174;   /* ..800925D0 */
    g_ScriptDisplay  = winner == 6 ? (s32 *)0x801E5ACC : (s32 *)0x801D918C;   /* ..800925F4 */
    for (int i = 15; i >= 0; i--) g_DisplaySlots[i][0] = -1;     /* 80092620..80092638 */
    g_ScriptEffects  = winner == 6 ? (s32 *)0x801E5ADC : (s32 *)0x801D919C;   /* ..80092658 */
    /* 801C9D68[0..2] = 801C9D78[0..2] = 0 (effect ring read/write cursors, 8009265C..80092680) */
    g_ScriptDirector = winner == 6 ? (s32 *)0x801E5B24 : (s32 *)0x801D9214;   /* ..80092698 */
    g_ScriptUnused[0] = winner == 6 ? (s32 *)0x801E5B9C : (s32 *)0x801D92A4;  /* 800926B8/800926D4 */
    g_ScriptUnused[1] = winner == 6 ? (s32 *)0x801E5BA4 : (s32 *)0x801D92AC;  /* 800926E0 */
    g_ScriptUnused[2] = winner == 6 ? (s32 *)0x801E5BAC : (s32 *)0x801D92B4;  /* 800926E4 */
    g_ScriptSound    = winner == 6 ? (s32 *)0x801E5B94 : (s32 *)0x801D929C;   /* ..80092704 */
    g_Ending9E84 = (void *)0x800996DC;                           /* 80092718 */
    g_EndingStageHook = 0; g_EndingOutroState = 0;               /* 80092724, 8009272C */
    g_EndingBankCount[1] = 1; g_EndingBankCount[0] = 0;          /* 80092738, 80092740 */
    g_EndingMusicTrack = -1;                                     /* 80092748 */
    g_EndingFade = 0; g_EndingFadeStep = 0;                      /* 80092750, 80092758 */
    g_FlowPhase = g_FlowStep = g_FlowSubStep = 0;                /* 80092760, 80092774, 8009277C */
    g_GlobalState = 27;                                          /* 80092780 */
}
/* NOTE: the script pointers name addresses in the P2 (host) and stage slots BEFORE Scene_LoadStep has installed
 * those overlays. Nothing dereferences them until state 27 phase 2, after loading finished. */

/* 8009278C Ending_LoadPresentationTims (name Likely): frame 0x15058 (8009278C..80092798), BUST2.BIN entry 246 into
 * the stack buffer (Archive_LoadEntry until DFS_ magic, 800927A8..800927BC), then TimTable_LoadCore(80099948, buf,
 * buf, 0) (800927D4, 8002FF80): two 4bpp TIMs, headers (896,0) 27x64 with CLUT (1008,35) and (923,0) 11x33 with CLUT
 * (1008,36). Called only from phase 1 (80092938). Content of the images not identified. */

/* ------------------------------------------------------------------------------------------------------------
 * 800927F8 Ending_Update, g_StateTable[27]. Confirmed structure; frame body 80092950..800942F4 summarised.
 */
void Ending_Update(void)
{
    int holdClock = 0;                                           /* sp+0x60, 80092838 */
    Frame_Begin();                                               /* 80092820 (8002C7F0) */
    Sound_UpdateVoiceSlots();                                    /* 80092828 (8002CFCC) */
    Xa_Update(*(s32 *)0x8005F7C4);                               /* 80092830..80092834 (80035AA8) */

    if (g_FlowPhase == 0) {                                      /* 8009284C */
        if (Scene_LoadStep(1) != 0) return;                      /* 80092868..80092870: still loading -> 800942F8;
                                                                  * no loading screen for type 5 (80034D98) */
        g_FlowPhase = 1;                                         /* 8009287C */
        Ending_PrepareScene();                                   /* 80092878 (80094328, Unknown: effect records) */
        /* falls through into phase 1 in the same frame */
    }
    if (g_FlowPhase == 1) {                                      /* 80092880 */
        g_EndingHandler[g_Actors[0][4]](0);                      /* 80092884..800928A8: winner id = P1 actor +4 */
        Ending_InitBeatTable();                                  /* 800928AC (80092040): 0x1B0 beat times into
                                                                  * 8005F7E0 from the stage-12 header 801E787C */
        Camera_InitMatch();                                      /* 800928B4 (80013E50) */
        Actor_BindData((u8 *)0x80060CC8, g_Actors[0]);           /* 800928C0 (80029088) */
        Actor_BindData((u8 *)0x80060D60, g_Actors[2]);           /* 800928D0 */
        Actor_BindData((u8 *)0x80060D14, g_Actors[1]);           /* 800928DC */
        Actor_BindData((u8 *)0x80060DAC, g_Actors[3]);           /* 800928E8 */
        /* records +0x38 = 0x3C0 and +0x0D = 1 for all four (800928F0..80092918) */
        g_Actors[0][0] = 0;                                      /* 8009291C */
        if (g_Actors[1]) g_Actors[1][0] = 0;                     /* 80092920..80092930 */
        g_Actors[2][0] = 0;                                      /* 8009293C (delay slot) */
        Ending_LoadPresentationTims();                           /* 80092938: entry 246, CD read in this frame */
        g_FlowPhase = 2;                                         /* 80092944 */
        /* falls through into the frame body: the director's first records run with g_EndingTimer == 0 */
    }

    /* ---- slot 5, the director (80092950..80092AAC): every record with time <= g_EndingTimer, in order ---- */
    while (g_ScriptDirector[0] >= 0 && g_ScriptDirector[0] <= g_EndingTimer) {
        u8 kind = ((u8 *)g_ScriptDirector)[4]; u16 arg = ((u16 *)g_ScriptDirector)[3];
        switch (kind) {                                          /* jump table 8008F794, kind < 5 */
        case 0: Actor_SendEvent(g_Actors[0], arg); break;        /* 800929CC (80030600): winner */
        case 1: Actor_SendEvent(g_Actors[2], arg); break;        /* 800929EC: host */
        case 2: Stage12_Command(arg); break;                     /* 80092A10: jal 801DD8E0, stage-12 overlay code */
        case 3: Ending_DirectorCommand(arg); break;              /* 80092A2C (8009218C) */
        case 4: g_EndingHandler[g_Actors[0][4]](arg); break;     /* 80092A48..80092A74 */
        }
        g_ScriptDirector += 2;                                   /* 80092A88..80092A90 */
    }
    /* ---- slot 0, music (80092AAC..80092BAC; ending_music.c) ----
     * state 0, record due: Xa_StopNow; Xa_ApplyTrackVolume(track); Xa_Play(track, 0); 8005F7C4 = 1; state 1;
     * g_EndingMusicTrack = track; 8005F7D4 = *8008A358 (80092AFC..80092B40).
     * state 1: holdClock = 1, 8008A354 = 0; when 8005F7D4 < *8008A34C: 8005F7C4 = 0, state 2, next record.
     * states 2, 3: holdClock = 1; state 4 -> 0 (80092B8C..80092BA8).
     * ---- beat clock (80092BB0..80092D74): only while g_EndingMusicTrack == 31 (credits) and 8005F7C4 == 0:
     * advances the beat index 8005F7C0 against the XA time 8008A354, sets the beat/bar flags 8005FB40/8005FBC9 and
     * the bar fields 8005FB74, 8005FC0E, 8005FC04, 8005F7CA, 8005FB5E, 8005FB54 and 8005FC7E (Likely: what makes the
     * two dancers move on the beat).
     * ---- slot 1 vibration (80092D74..80092E00): value 1 -> Pad_SetVibration(1, g_ActiveSide, 8) (80022BE4).
     * ---- slot 2 camera (80092E00..80092FA0): {time, u8 source (0 shared-archive set *(8005E668)+4, 1 stage set
     *      g_StageObject+0xA4), u8 index, u8 target mode (table 8008F7AC, 0..4: none, or Actor_GetWorldCenter 80013FC4 of P1 / P2 / both, some with
     *      +0x14E0), u8, s32} -> 80014300(set[index], +8, targets) (Likely camera cut).
     * ---- slot 3 display (80092FA0..80093084) into the 16 g_DisplaySlots (ending_subtitles.c).
     * ---- slot 9 sound (80093084..8009316C): kind 0/1/2 -> Sfx_PlayInSlot 8002D050(0x11/0x13/0x0E, id, -1, -1, -1), kind 3 ->
     *      Sfx_Play(id, -1, -1, -1).
     * ---- slot 4 effects (8009316C..80093320): 24-byte records queued per track (u8 +4, 0..2) into a ring at 801C99A8
     *      ([3][16] x 20 bytes = ..801C9D68, track * 320 + n * 20), write cursors 801C9D78[3], read 801C9D68[3]; tracks 0 and 2 add 8009A17C[winner] to +8.
     * ---- fade TILE (80093320..80093428) while the fade level is 1..0xFE (mode 800998FC selects the OT slot).
     * ---- display pass (80093428..80093924, ending_pictures.c); camera (800939DC..80093AE4);
     *      Exe_FrameUpdateA (80093AE8, 8001361C): camera director + g_StageUpdate[12] (801DDDD4).
     * ---- dancers (80093B10..80094040, 8002ABA8 per actor); if fade < 0xFF: Exe_FrameUpdateB (80094140, 8002F1EC):
     *      g_StagePreDraw[12] 801DDDF4 / g_StagePostDraw[12] 801DDDFC and the stage objects. */
    if (g_EndingStageHook) Stage12_CreditsUpdate();              /* 8009414C..8009415C: jal 801E0EC8 */

    if (g_EndingOutroState != 0) {                               /* 80094168..80094170 */
        Ending_RunOutro(&g_EndingOutroState);                    /* 80094178 (80091980) */
        if (g_EndingOutroState == 0) { Ending_ExitToTitle(); return; }   /* 80094184..800941C8 */
    }
    if (g_PadPressed[g_ActiveSide * 4] & 0x0800) {               /* 80094194..800941B8: START on the active pad */
        Ending_ExitToTitle(); return;                            /* 800941C0: skip, at any time after loading */
    }
    if (g_EndingFirstFrames[0] < 2) { holdClock = 1; g_EndingFirstFrames[0]++; }  /* 800941D0..800941EC */
    if (g_EndingFirstFrames[1] < 2) { holdClock = 1; g_EndingFirstFrames[1]++; }  /* 800941F4..80094210 */
    if (holdClock) return;                                       /* 80094214..8009421C */
    /* fade ramp: g_EndingFade += g_EndingFadeStep * g_VsyncsThisFrame, clamped to 0..0xFF000; reaching 0xFF000 in
     * mode 3 clears both (80094224..800942B8) */
    for (int v = 0; v < g_VsyncsThisFrame; v++) {                /* 800942BC..800942F4 */
        g_EndingTimer++;                                         /* 800942D8..800942E0 */
        Ending_Tick();                                           /* 800942DC (80094FC0, Unknown) */
    }
}
/* Consequence for timing: the clock is held in the load-complete frame, the next frame, and on every frame the music
 * step is in states 1-3, so the first records (time 0) run in the load-complete frame, and later times are measured
 * from when the XA stream was accepted. */

/* ------------------------------------------------------------------------------------------------------------
 * 8009218C Ending_DirectorCommand(cmd), slot-5 kind 3. Confirmed; 26 commands, jump table 8008F72C. */
void Ending_DirectorCommand(u32 cmd)
{
    switch (cmd) {                                               /* 80092198..800921C4, cmd < 0x1A */
    case 0: case 1:  /* 800921CC: EndingBank_Prepare(winner, g_EndingBankCount[0]++, cmd) (80091E24) until it returns
                      * nonzero */ break;
    case 2:          /* 80092204: 80091E24(winner, 0, 2) and 80091E24(winner, 1, 2) */ break;
    case 3:          /* 80092238: EndingBank_Load(winner, g_EndingBankCount[1]++) (80091F50) */ break;
    case 4:  Stage12_CreditsReset(); g_EndingStageHook = 1; break;    /* 80092264..80092278: 801E0EAC */
    case 5:  /* fade step 0xAA00, mode 4 (8009227C) */ break;
    case 6:  /* fade step 0xFFFF5601 (-0xA9FF), level 0xFF000, mode 4 (80092294..800922C0) */ break;
    case 7: case 8: case 9: case 10: /* fade +0x2200 / -0x2200 from 0xFF000 / +0x1100 / -0x1100 from 0xFF000, mode 3 */
             break;                                              /* 800922C4..80092330 */
    case 11: g_Actors[0][0] = 0; break;                          /* 80092334 winner */
    case 12: g_Actors[2][0] = 0; break;                          /* 80092344 host */
    case 13: if (g_Actors[1]) g_Actors[1][0] = 0; break;         /* 80092354 winner's companion */
    case 14: case 16: case 18: case 20:                          /* 80092370.. record 80060CC8 +0x38 (= 80060D00) */
             *(s32 *)0x80060D00 = cmd == 14 ? 0xF0 : cmd == 16 ? 0x1E0 : cmd == 18 ? 0x3C0 : 0x780; break;
    case 15: case 17: case 19: case 21:                          /* 80092380.. record 80060D14 +0x38 (= 80060D4C) */
             *(s32 *)0x80060D4C = cmd == 15 ? 0xF0 : cmd == 17 ? 0x1E0 : cmd == 19 ? 0x3C0 : 0x780; break;
    case 22: case 23: {                                          /* 800923F0..80092418: host scale */
             s32 s = cmd == 22 ? 0xF00 : 0x1000;
             *(s32 *)(g_Actors[2] + 0x1504) = *(s32 *)(g_Actors[2] + 0x1508) = *(s32 *)(g_Actors[2] + 0x150C) = s;
             break; }
    case 24: Xa_RequestFade(0x3C); break;                        /* 8009241C (80035A80, existing name) */
    case 25: Ending_RunOutro(&g_EndingOutroState); break;        /* 8009242C..80092434: starts the end */
    }
}

/* ------------------------------------------------------------------------------------------------------------
 * 80091980 Ending_RunOutro(&state): g_EndingOutroCounter++, state = g_OutroStep[state]() (table 80099AA8). Confirmed. */
void Ending_RunOutro(s32 *state)
{
    static s32 (*const g_OutroStep[4])(void) = { 0 /* 800919D0 */, 0 /* 80091A2C */, 0 /* 80091BC4 */, 0 /* 80091D64 */ };
    g_EndingOutroCounter++;                                      /* 800919A0..800919B8 */
    *state = g_OutroStep[*state]();                              /* 800919AC..800919C0 */
}
/* 800919D0 step 0: counter = 0; 800953F4(1, 0); Sfx_Play(0x2212), Sfx_Play(0x2213); Xa_StopNow; -> 1.
 * 80091A2C step 1 (Likely wipe): primitives sized from counter (c*c/4 + 8c, 80091A30..80091A74) until >= 0x78, then
 *          step 2's body in the same call (80091A84); -> 1 or the step-2 result.
 * 80091BC4 step 2 (Likely white-to-black fade): 0xFF-coloured quads, ends when its level reaches 0x100: counter = 0,
 *          -> 3 (80091CA8..80091CB0).
 * 80091D64 step 3: full-screen black TILE 512x240 (80091D98..80091DE8); -> 0 once counter >= 0x79 (121 frames),
 *          else 3 (80091DF8..80091E10). State 0 makes Ending_Update call Ending_ExitToTitle. Confirmed for 0 and 3. */

/* ------------------------------------------------------------------------------------------------------------
 * 80095258 Ending_ExitToTitle. Confirmed; only callers 800941C0 (outro done or START). */
void Ending_ExitToTitle(void)
{
    Frame_EndCleanup();                                          /* 80095260 (8002C9CC) */
    *(s32 *)0x8005E6B4 = 1;                                      /* 80095274 */
    Xa_StopNow();                                                /* 80095270 (800358C8) */
    Sound_SetMixLevel(0, 0);                                     /* 8009527C (8002D574) */
    Sound_CloseBanksFrom(2);                                     /* 80095284 (8002CE88) */
    g_GlobalState = 33;                                          /* 80095298 */
    g_NextOverlayMode = 4;                                       /* 800952B8: entry 2, Title / Options */
    g_NextState = (g_SaveLowestRankScore < g_TotalScore) ? 30 : 6;   /* 800952A4..800952D0: name entry or Title */
}
/* g_FlowPhase is NOT reset here (Title's state 6 init does its own). After this, state 33 installs entry 2, which
 * zero-fills 8009D7A9..80191CEA: the ending's packages and most of its stage heap (8018ACE0..) are cleared, the
 * ending variables (801C99A8..801C9EA4) and the three slots (winner overlay 801CC510, host 801D3B64, stage 12
 * 801DB1B8) stay physically present but no code reaches them (STATIC_MAP.md s5). */

/* ------------------------------------------------------------------------------------------------------------
 * The ending host's first event (what "first event" means here, by evidence):
 *  - First code the host overlay runs: g_CharSetup[19 + 18] = 801D52C4 and g_CharInit[37] = 801D6958 (exe tables
 *    80054964 / 800549FC), from Actor_LoadModelPackage while Scene_LoadStep builds P2 (sub-steps 8-11, Actor_BuildP2
 *    80032D34 at 80034478).
 *  - First script event: director record 0 at g_EndingTimer 0, in the load-complete frame. Common lists (winner != 6,
 *    host overlay 801D9214): {0, kind 4, arg 0} -> g_EndingHandler[winner](0) -- the same handler and argument phase 1
 *    called a moment earlier (80092884), so it runs twice in that frame. Then {0, kind 2, 3}, {0, 2, 12}, {0, 2, 11}
 *    (stage-12 commands), {0, 3, 4} (credits roll on), {0, 3, 14}, {0, 3, 15}, {0, 3, 22} (host scale 0xF00).
 *    The music list starts XA track 31 (credits, \XA\BUST2_04.XA channel 7, length 172 s) at time 0; the camera list
 *    cuts to stage camera 13 at time 0. The director ends the show with command 25 at 10320 (= 172 s), then
 *    11/13/12 at 10362. Pander's lists (stage-12 overlay 801E5B24): kind 4 at 0, music at 1080, end at 11400.
 *  - The US common lists send the host no Actor_SendEvent (kind 1) at all; it dances by its own overlay code on the
 *    beat clock. */
