/*
 * mode_lifecycle_retail.c -- mode/state dispatcher, top-level overlay loading, and the scene loader that
 * installs the character and stage overlays (Main Executable).
 *
 * RETAIL RECONSTRUCTION, USA. Read 2026-11-25 from untouched bytes only:
 *   SLUS_011.59 sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab (load 80010000)
 *   BUST2.BIN   sha256 e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5
 * Listings: notes/vanilla_lifecycle_20261125/static/listings/ (dump_listings.py). Memory map and lifetimes:
 * notes/vanilla_lifecycle_20261125/MEMORY_MAP.md. Documentation only: not compiled, not linked, no CE code here.
 * Each statement cites the instruction(s) it was read from. Names are ours; "Likely" ones say so.
 * Static only: the runtime confirmation list is notes/vanilla_lifecycle_20261125/RUNTIME_CHECKS.md.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

/* ---- resident globals (exe BSS 8005E2E0..8008F6C0, cleared by the startup loop 80038280) ---- */
extern s32  g_GlobalState;          /* 8005E7B4  index into g_StateTable */
extern s32  g_FlowPhase;            /* 8005E7B8 */
extern s32  g_FlowStep;             /* 8005E7BC */
extern s32  g_FlowSubStep;          /* 8005E7C0 */
extern s32  g_NextState;            /* 80060CC0  state entered after the overlay load (state 33) */
extern u8   g_NextOverlayMode;      /* 80060CC4  0..5, index into g_ModeArchiveEntry */
extern s16  g_GameType;             /* 8005E6A4  1 one-player, 2 VS, 3 Practice, 5 ending (read by Scene_LoadStep) */
extern u8  *g_StageObject;          /* 8008A2C8  stage record, built by Stage_Build in the stage heap */
extern u8  *g_StageHeapCursor;      /* 8008A2CC  first free byte after the stage record/model */
extern u8  *g_StageHeapBase;        /* 8008A304  set by the Game Flow scene request (8009F3C0) */
extern u8   g_SceneStageId;         /* 8008A308  stage index for Scene_LoadStep (copied from g_StageId 8005FB56) */
extern u8  *g_SceneBufP1;           /* 8008A310  P1 model package buffer, also the scratch for every package load */
extern u8  *g_SceneBufP2;           /* 8008A314  P2 model package buffer */
extern u8   g_SceneCharP1, g_SceneCharP2; /* 8008A318/9  char id | costume << 5; 0xFF = no dancer on that side */
extern u8   g_SceneStep;            /* 8008A2DD  Scene_LoadStep sub-step, jump table 80010DA0 (15 entries) */
extern u8   g_SceneIntroStep;       /* 8008A2DC  loading-screen intro counter (a0 != 0 path, 800334D4) */
extern u8  *g_SceneLoadDest;        /* 8008A2E0  destination of the current package read */
extern s32  g_SceneModelSizeP1, g_SceneModelSizeP2; /* 8008A2E4 / 8008A2E8  sizes returned by Archive_StartRead */
extern u8  *g_StageInitHeap;        /* 8008A300  heap pointer handed to the stage init callback (re-used on Retry) */
extern u32 *g_ArchiveToc;           /* 8005E7F0  RAM copy of the DF2_ table: entry n at +8+n*8 (offset, size) */

typedef void (*StateFn)(void);
extern StateFn g_StateTable[34];    /* 8004F778, initialised data; see the dump in MEMORY_MAP.md */
extern const u16 g_ModeArchiveEntry[6];   /* 80052CBC = {4, 6, 5, 3, 2, 0}: Game Flow, mode 1, Character Select,
                                           * ending/stage-12 flow, Title/Options, entry 0 (not code) */
extern u8 *const g_OverlayBase[4];  /* 80010E50 = {8008F6C0 top-level, 801CC510 P1 char, 801D3B64 P2 char,
                                     * 801DB1B8 stage} (initialised data) */

/* Stage-kind callback tables: INITIALISED EXE DATA, never written at run time (no store into
 * 80052F10..80052FAC or 80055F98..80055FCC exists in the exe or in overlays 2..6, xref.py). Each word points into
 * the stage window 801DB1B8.., so an entry is only meaningful while that kind's overlay is installed there.
 * Stage 5 (Shorty, entry 242): update 801E2DAC, pre-draw 801E2DCC, post-draw 801E2DF4, init 801E2E14. */
extern void (*const g_StageUpdate[13])(void);    /* 80052F10, called by Stage_RunUpdate 8002F1A8 */
extern void (*const g_StagePreDraw[13])(void);   /* 80052F44, called by Exe_FrameUpdateB 8002F248.. */
extern void (*const g_StagePostDraw[13])(void);  /* 80052F78, called by Exe_FrameUpdateB 8002F4EC.. */
extern u8 *(*const g_StageInit[13])(u8 *heap);   /* 80055F98, called by Stage_RunInit 80031E1C.. and Retry 80032220.. */
/* Character-overlay callback tables, same rule (initialised data pointing into the P1 801CC510.. / P2 801D3B64..
 * windows), index slot * 19 + char id (80030920.., 80030F9C.., 800321AC..800321D8): */
extern void (*const g_CharSetup[38])(void *actor);   /* 80054964 */
extern void (*const g_CharInit[38])(void *actor);    /* 800549FC */

/* ------------------------------------------------------------------------------------------------------------
 * Archive access (Confirmed: 8001F5E8..8001F8EC). One BUST2.BIN entry per call; sizes and offsets from the TOC.
 */
s32 Archive_StartRead(u32 entry, void *dest)                     /* 8001F5E8 */
{
    u32 off = g_ArchiveToc[2 + entry * 2], size = g_ArchiveToc[3 + entry * 2];   /* 8001F618..8001F620 */
    /* CdIntToPos(CdPosToInt(&g_Bust2Pos 8005E7D8) + off / 2048), CdControl(CdlSetloc), then
     * CdRead((size + 0x7FF) / 0x800, dest, 0x80): 8001F63C..8001F674 */
    return size;
}
s32 Archive_PollRead(void) { u8 r[8]; return CdReadSync(1, r); }  /* 8001F69C: sectors left, 0 done, -1 error */

s32 Archive_LoadEntry(u32 entry, void *dest)                     /* 8001F6C0 */
{
    s32 size, left;
    do {
        size = Archive_StartRead(entry, dest);                   /* 8001F6E0 */
        while ((left = Archive_PollRead()) > 0) ;                /* 8001F6EC..8001F6F4 busy-polls */
    } while (left != 0);                                         /* 8001F6FC: retry the whole read on error */
    return size;
}

int IsDfsMagic(const u32 *p) { return p[0] == 0x5F534644; }   /* 8001F86C "DFS_" */
int IsDbiMagic(const u32 *p) { return p[0] == 0x5F494244; }   /* 8001F884 "DBI_" */
int IsBpeMagic(const u32 *p) { return p[0] == 0x5F455042; }   /* 8001F89C "BPE_" */
u32 Archive_GetChild(u8 *dfs, int i, u8 **out)            /* 8001F8CC */
{ *out = dfs + ((u32 *)dfs)[2 + i * 2]; return ((u32 *)dfs)[3 + i * 2]; }

/* 8001F7E0 Overlay_Install: the only routine that copies a DBI_ image to its run address.
 * DBI_ header = {"DBI_", u32 body, u32 zero_bytes}. zero_bytes is the BSS size for character/stage overlays,
 * and for top-level overlays the whole working area up to just below 801CC510 (MEMORY_MAP.md table 1). */
void Overlay_Install(u32 *dbi, u8 *dest)
{
    u32 body = dbi[1], zero = dbi[2];                            /* 8001F804, 8001F808 */
    u8 *p;
    u32 i;
    memcpy(dest, (u8 *)dbi + 12, body);                          /* 8001F80C (8001F038) */
    for (p = dest + body, i = 0; i < zero; i++) *p++ = 0;        /* 8001F814..8001F830, byte loop */
    DrawSync(0);                                                 /* 8001F834 (80047F88) */
    EnterCriticalSection();                                      /* 8001F83C (8004B6DC: syscall 1) */
    FlushCache();                                                /* 8001F844 (8004B60C: A0:44) */
    ExitCriticalSection();                                       /* 8001F84C (8004B6EC: syscall 2) */
}

/* ------------------------------------------------------------------------------------------------------------
 * 8002A6C0 ModeOverlay_Load(mode). Frame 0x15068 (8002A6C0..8002A6C8): the archive entry is first read into a
 * STACK buffer at sp+0x10, then installed at 8008F6C0. Called only from state 33 (8002A7B0).
 * With Game_Main's sp (0x80200000 - 0x38) and state 33's 0x18 frame, sp = 801EAF48: the buffer is
 * 801EAF58..801FFFB0, i.e. the same RAM the renderer's work areas use every frame (MEMORY_MAP.md section 4). */
void ModeOverlay_Load(u32 mode)
{
    u8 buf[0x15050];                                             /* sp+0x10; BPE input at sp+0xA830 */
    if (mode < 5) {                                              /* 8002A6D8 */
        do Archive_LoadEntry(g_ModeArchiveEntry[mode], buf);     /* 8002A6FC..8002A700 */
        while (!IsDbiMagic((u32 *)buf));                             /* 8002A708..8002A710: re-read until magic */
    } else {
        u8 *packed = buf + 0xA820;                               /* 8002A720: sp+0xA830 */
        do Archive_LoadEntry(g_ModeArchiveEntry[mode], packed);  /* 8002A738..8002A73C */
        while (!IsBpeMagic((u32 *)packed));
        Bpe_Decompress(packed, buf, buf + 0x15040);              /* 8002A760 (80035DC4), end = sp+0x15050 */
    }
    Overlay_Install((u32 *)buf, g_OverlayBase[0]);               /* 8002A768..8002A76C: 8008F6C0 */
}

/* 8002A798 state 33 ModeChange_Run: the only mode-change state. Requesters write (g_GlobalState = 33,
 * g_NextOverlayMode, g_NextState) in one place each (MEMORY_MAP.md table 2); the dispatcher runs this state on its
 * next iteration. */
void ModeChange_Run(void)
{
    Xa_Stop();                                                   /* 8002A7A0 (800356F8: XA stop, CdlMute) */
    ModeOverlay_Load(g_NextOverlayMode);                         /* 8002A7AC..8002A7B0 */
    Sfx_StopAll();                                               /* 8002A7B8 (8002CF88) */
    g_GlobalState = g_NextState;                                 /* 8002A7C4..8002A7D0 */
}

/* ------------------------------------------------------------------------------------------------------------
 * 8001E840 Game_Main: hardware/library init, TOC, then the endless state loop. Entered from the startup code
 * (80038310) with sp = 0x80200000: 800382A8..800382BC load the word at 80038320 (0x00200000) and OR 0x80000000;
 * SYSTEM.CNF's STACK = 801FFF00 and the header's 801FFFF0 are overridden. 800382C0..800382FC call InitHeap
 * (A0:39) on 8008F6C4..801F8004 (stack size word 80057648 = 0x8000); no malloc/free caller exists in the exe or
 * the top-level overlays (only B0:32..36 file stubs near 8004B704), so that heap is never allocated from. */
void Game_Main(void)
{
    /* 8001E868..8001E8FC: library init calls (80038268, 80047C0C, 80047EF0, 80047D80, 80045254, 8001EEAC,
     * 8004031C, 800403AC/80047E90 with handlers 8001ED0C/8001ED54, ... not individually named here), file table (8003564C),
     * Archive_OpenToc("\BUST2.BIN;1") 8001F454, 8001F8F0. */
    g_FlowPhase = g_FlowStep = g_FlowSubStep = 0;                /* 8001E934..8001E948 */
    g_GlobalState = 0;                                           /* 8001E940 */
    for (;;) {
        /* 8001E950..8001E964: frame parity flip in 8005E7C8; two loop bodies chosen by 8005E6A0 (both
         * call the state the same way, 8001E980..8001E998 and 8001EB68..8001EB84) */
        g_StateTable[g_GlobalState]();                           /* lw v1, 8005E7B4; sll 2; jalr */
        /* then frame timing (8005E6B0/8005E6A8), DrawOTag/VSync bookkeeping, 8004B5DC/80047F88 spin */
    }
}

/* ------------------------------------------------------------------------------------------------------------
 * Overlay installs used by Scene_LoadStep. The package was read whole into g_SceneLoadDest; these pick children
 * and copy the DBI_ child to the slot address. */

/* 8003235C CharOverlay_InstallP1(pkg): TIMs of the package first (800302CC with table 8005623C), then the
 * DBI_ child to 801CC510 (800323A4..800323B0), then the P1 hand/colour patch tables (800548CC[id & 0x1F] walk,
 * 800323B8..80032448), more TIMs (80032454), 8002CDF4 upload; if both sides have dancers, copies one more
 * child to *8008A304 (the stage heap base) and stores its aligned end in 8008A2F0/+4 (8003248C..800324E8). */
/* 80032508 CharOverlay_InstallP2(pkg): same, DBI_ child to 801D3B64 (80032550..8003255C); the patch table is
 * 800548CC + 0x4C; game type 5 + host (id 0x12) writes -1 colours (800325C8..800325E8); last child copied to
 * *8008A314 - 0x7729C (8003265C..80032694, 8008A2F8). */

/* 800326F8 StageOverlay_Install(pkg): child 0 (DBI_) to 801DB1B8 (80032720..80032734); child 1 sized / 3
 * picks a texture set, random for some stages (80032754..800327C0, rand 8004B5DC); TIM uploads; then
 * Stage_Build(stage id, g_StageHeapBase, &g_StageObject, pkg) (80031740 at 800328A4) builds the stage record and
 * model in the stage heap; g_StageHeapCursor = base + size (800328C4); far colour 0x80 x3 into record +0x9C..+0x9E
 * (800328C8..800328D0); light matrices from 8005659C/800565BC into record +0x7C../+0x5C.. (800328D8..800329A8). */

/* 800329B4 Scene_FinishActors (Likely name): marks 8005E6B4 = 1, sets the per-side "player/CPU" byte +7 of the four
 * actor records 80060E30.. by game type (jump table 80010D58), then
 * g_StageHeapCursor += Stage_RunInit(g_StageHeapCursor) (80032A98..80032AB0). */

/* 80031DE0 Stage_RunInit(heap): the FIRST call of the stage-kind init callback. */
s32 Stage_RunInit(u8 *heap)
{
    g_StageInitHeap = heap;                                      /* 80031DFC */
    Stage_ResetCamera();                                         /* 80031DF8 (80031C1C) */
    Stage_ResetRecord(g_StageObject);                            /* 80031E08 (8002F0E8) */
    return g_StageInit[g_StageObject[0]](heap) - heap;           /* 80031E10..80031E38 */
}

/* 8002F1A8 Stage_RunUpdate: per-frame stage logic, called only by Exe_FrameUpdateA (80013644). */
void Stage_RunUpdate(void) { g_StageUpdate[g_StageObject[0]](); }   /* 8002F1B0..8002F1D4 */

/* 80031E70 Match_ReplayReset (existing name; Retry/Continue reset IN PLACE, no archive read):
 * Frame_ResetGraphics (80031E98); for both sides with a dancer (80060E30[side*8]->+4 != 0xFF): restore flags,
 * motion words, scale 0x1000, spawn transform (80031EE0..80032198), 80019D18, then g_CharInit[slot*19+id](actor)
 * (800321AC..800321D8); then Stage_ResetCamera, Stage_ResetRecord(g_StageObject) and
 * g_StageInit[kind](g_StageInitHeap) again (800321F0..80032234): the stage init callback runs a second time on the
 * same heap pointer. Clears 8005E6CC and 8005F7C8 (8003226C/80032270). */

/* 80023504 Light_SetStageLights(colours[3], matrices[3], params[9]) (name Likely): Shorty's init calls it with
 * 801E3F10/801E3F1C/801E3F7C (801E2E34..801E2E48). Copies BY VALUE into exe 800608C0 (3 words), 80060840 (3 x
 * 0x20 via 8001F0C8), 800607F8 (9 x 8 bytes), then 80022D48: no overlay pointer is retained (8002353C..80023608). */

/* ------------------------------------------------------------------------------------------------------------
 * 80033324 Scene_LoadStep(a0). a0 == 0: start (80033354..800334B4); a0 != 0: run one step, return 0 when done,
 * -1 while loading (80034F98 tail). The match overlays call (0) once, then (1) every frame until 0.
 * Sub-steps (g_SceneStep, jump table 80010DA0):
 */
s32 Scene_LoadStep(int run)
{
    if (!run) {
        /* game types 0 and 2 only (80033354..80033370): VS-loading-screen portraits for both sides,
         * archive 80056990[id] read into *8008A310 and uploaded (800333B0..80033464) */
        /* 80033474..800334B4: 8008A2D8 = 0, g_SceneIntroStep = 0,
         * g_SceneStep = (P1 == 0xFF || P2 == 0xFF) ? 13 : 0,  g_SceneLoadDest = g_SceneBufP1 */
        return -1;
    }
    /* types 0/2 with g_SceneIntroStep < 2: draw the loading screen and count (800334D4..80033F30) */
    switch (g_SceneStep) {                                       /* 80033F38..80033F60 */
    case 0:  /* 80033F68 */ if (P1 == 0xFF) { g_SceneStep = 2; break; }
             Archive_StartRead(g_CharOverlayPkg[(P1 >> 5)][0][P1 & 0x1F] /* 80056778 */, g_SceneLoadDest);
             g_SceneStep = 1; break;
    case 1:  /* 80033FD0 */ poll; error -> 0; done: if IsDfsMagic -> CharOverlay_InstallP1(dest) (80034014), step 2
             else step 0;
    case 2:  /* 80034024 */ if (P2 == 0xFF) { step 4; break; }
             entry = (g_GameType == 5 && (P2 & 0x1F) == 0x12) ? g_EndingHostPkg[P1] /* 80056808 */
                                                            : g_CharOverlayPkg[P2 >> 5][1][P2 & 0x1F]; /* +0x24 */
             Archive_StartRead(entry, g_SceneLoadDest); step 3;
    case 3:  /* 800340F0 */ poll; done + DFS -> CharOverlay_InstallP2 (8003412C), step 4
    case 4:  /* 8003413C */ entry = g_SceneStageId == 6 ? g_PanderStage[rand() % 3] /* 80056974 */
                                                     : g_StagePkg[g_SceneStageId];   /* 80056958; Shorty: 242 */
             Archive_StartRead(entry, g_SceneLoadDest); step 5;
    case 5:  /* 800341D4 */ poll; done + DFS -> StageOverlay_Install(dest) (80034210), step 6
    case 6:  /* 80034220 */ if (P1 == 0xFF) { step 8; break; }
             g_SceneLoadDest = g_SceneBufP1;                     /* 80034258 */
             g_SceneModelSizeP1 = Archive_StartRead(g_GameType == 5 ? 80056910[..] : g_CharModelPkg[P1] /* 80056850 */,
                                                    g_SceneLoadDest); step 7;
    case 7:  /* 800342C8 */ poll; done + DFS -> Actor_BuildP1(dest, size) (80032AC0 at 80034310), step 8
    case 8:  /* 80034320 */ if (P2 == 0xFF) { step 11; break; }
             g_SceneLoadDest = g_SceneBufP2;                     /* 8003434C */
             g_SceneModelSizeP2 = Archive_StartRead(host ? 800568E0[..] : g_CharModelPkg[P2] + 0x24, dest); step 9;
    case 9:  /* 8003440C */ poll; done + DFS -> step 10 (no build yet)
    case 10: /* 800345A8 */ wait (loading-screen tail 800345AC..80034F94 advances to 11)
    case 11: /* 80034458 */ if (P2 != 0xFF) Actor_BuildP2(dest, size) (80032D34 at 80034478);
             if a side is empty: 800330B4 (800344A4); Scene_FinishActors() (800344AC) -> FIRST stage init callback;
             step 12;
    case 12: /* 800344C0 */ both sides: wait until 8008A2FC >= 4; then return 0 (done)
    case 13: /* 80034500 */ one-dancer modes: Archive_StartRead(g_GameType == 3 ? 12 : 7, g_SceneLoadDest); step 14
    case 14: /* 80034544 */ poll; done + DFS -> 80032FBC (helper TIM/SEDT install), step 0
    }
    return -1;
}

/* Retail entry tables read by the steps above (exe data, u16 BUST2.BIN entries):
 *   80056778 character overlay package [costume 2][side 2][char 18] -- P1 and P2 copies of each overlay are
 *            built for their own slot (e.g. char 4 costume 0: P1 entry 97 /1, P2 entry 98 /0, DBI 0x61EC + BSS 0x6C1)
 *   80056850 character model package [costume 2][side 2][char 18] (P2 at +0x24)
 *   80056958 stage package [13]: 234 243 233 244 236 242 238 237 235 231 232 241 245; 80056974 Pander {238,239,240}
 *   80056808 / 800568E0 / 80056910 ending host overlay / model / props (game type 5)
 *   80056990 loading-screen portrait entries (types 0/2) */
