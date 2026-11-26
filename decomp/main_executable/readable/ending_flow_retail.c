/*
 * ending_flow_retail.c -- campaign clear -> state 32 (autosave) -> state 33 (mode 3) hand-off, and the route reset
 * that starts a campaign (Main Executable).
 *
 * RETAIL RECONSTRUCTION, USA. Read 2026-11-25 from untouched bytes only:
 *   SLUS_011.59 sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab (load 80010000)
 * Listings: notes/vanilla_ending_20261125/static/listings/exe_*.lst (dump_listings.py). Transition map:
 * notes/vanilla_ending_20261125/STATIC_MAP.md. Documentation only: not compiled, not linked, no CE code here.
 * Each statement cites the instruction(s) it was read from. Names are ours; Likely/Unknown ones say so.
 * The CE build changes this area (decomp/main_executable/readable/memcard_save.c: relinked g_Save, SOUNDTRACK merge
 * hook at 80025040). What follows is the retail form.
 * Mode change (state 33) and the scene loader: mode_lifecycle_retail.c. The ending itself (entry 3, "Stage Play"):
 * decomp/endings/readable/ending_host_retail.c.
 */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern s32  g_GlobalState;          /* 8005E7B4 */
extern s32  g_FlowPhase;            /* 8005E7B8  state 32 uses it as its phase (0..31, 100) */
extern s32  g_NextState;            /* 80060CC0 */
extern u8   g_NextOverlayMode;      /* 80060CC4 */
extern s32  g_FrameFlag6B4;         /* 8005E6B4  set to 1 by every exit path read here; meaning Unknown */

/* Queued transition, consumed only by state 32 phase 100 (80025704..80025730). Writers: Game Flow
 * GameFlow_FinishMatch 80096BD0/80096BDC/80096BEC (33 / 3 / 26), Title overlay 800903E8 and 8009300C (state 6
 * only; mode and next are left as they were). Confirmed (xref of every module, STATIC_MAP.md s2). */
extern s32  g_QueuedState;          /* 80060A40 */
extern s32  g_QueuedNextState;      /* 80060A44 */
extern u8   g_QueuedOverlayMode;    /* 80060A48 */

/* State 32 working variables (exe BSS). */
extern s8   g_AutoSaveError;        /* 80060A14  1 probe -1, 2 probe 2, 3 no room, 4 failed, 5 format declined */
extern s16  g_AutoSaveProbe;        /* 80060A32  last MemCard_ProbeRetry result */
extern s16  g_AutoSaveMsgFirst;     /* 80060A34  first line, index into g_CardMessages; -1 none */
extern s16  g_AutoSaveMsgCount;     /* 80060A36  lines drawn */
extern s16  g_AutoSaveMsgY;         /* 80060A38  passed to Font_DrawText (+0x14 argument) */
extern s16  g_AutoSaveTimer;        /* 80060A3A */
extern s8   g_DialogCursor;         /* 80060A3C  0 YES, 1 NO (default 1, 80026AEC) */
extern s8   g_DialogResult;         /* 80060A3D  -1 while open */
extern u8   g_DialogBox[0x14];      /* 80060A20  {state, ?, x 0x164, y 0xA6, ...} (80026AC8) */
extern const char **g_CardMessages; /* 80052B44 -> 80052AAC, 35 strings ("SAVING DATA TO MEMORY CARD" = 19) */
extern const s32 g_MsgBaseY[6];     /* 80052A74 = {0x72, 0x6A, 0x62, ...} by line count */

/* Save block (exe data, 0x84 bytes, layout notes/native_ids/SAVE_BLOCK.md). */
extern u8   g_Save[0x84];           /* 8004F650 */
extern u8   g_SaveBackupB[0x84];    /* 80060990 */
#define SAVE_LOADED_FLAG  g_Save[0x80]   /* 8004F6D0, Likely: 1 once this session is tied to a card file */
extern u16  g_PadPressed[];         /* 8005FD60 + 2 (pad 1), + 0xA (pad 2): newly pressed buttons */

int  MemCard_ProbeRetry(int port);  /* 80023D90: MemCard_Probe 80023814 until result < 3 (unsigned), max 6 tries */
int  MemCard_FileExists(int port);  /* 80023978: returns 0 when the save file OPENS (exists), -1 otherwise */
int  MemCard_FormatRetry(int port); /* 80023DE8, Likely: 800238EC until 0, max 6 tries; 0 ok, -1 fail */
int  MemCard_SaveRetry(int port);   /* 80023E3C: MemCard_Save 800239CC until 0, max 6 tries; returns last result */
int  MemCard_LoadRetry(int port);   /* 80023E90 */
void Dialog_Open(void);             /* 80026AC8, Likely name: YES/NO box, result -1, cursor 1 */
int  Dialog_Update(int sound);      /* 80026B28, Likely: -1 while open, else the cursor on Cross (pads 1/2) */
void Dialog_Draw(void);             /* 80026D94, not read */

/* ------------------------------------------------------------------------------------------------------------
 * 80024EA0 AutoSave_Run, g_StateTable[32] (8004F778 + 0x80). Confirmed: one routine, phase jump table 8001056C
 * (0x65 words, 80024EE0..80024EF8; phases other than 0-6, 10-13, 20-24, 30, 31 and 100 -> 80025734, do nothing). Entered from the campaign-clear branch with
 * g_FlowPhase 0 (Game Flow 80096BE4) and from the Title overlay (name entry / options exit, Likely).
 */
void AutoSave_Run(void)
{
    Sound_UpdateVoiceSlots();                                    /* 80024EB8 (8002CFCC) */
    Frame_Begin();                                               /* 80024EC0 (8002C7F0) */
    switch (g_FlowPhase) {                                       /* 80024ECC..80024EF8, < 0x65 */
    case 0:                                                      /* 80024F00 */
        Frame_ResetGraphics();                                   /* 80024F00 (8002CA20) */
        g_AutoSaveMsgFirst = -1; g_AutoSaveProbe = -1;           /* 80024F18, 80024F20 */
        g_AutoSaveTimer = 0; g_AutoSaveMsgY = 0x16; g_AutoSaveMsgCount = 0; g_AutoSaveError = 0; /* ..80024F40 */
        g_FlowPhase = 1;                                         /* 80024F4C */
        Xa_Stop();                                               /* 80024F48 (800356F8) */
        break;
    case 1:                                                      /* 80024F58: only a card-linked session saves */
        g_FlowPhase = (SAVE_LOADED_FLAG == 1) ? 2 : 100;         /* 80024F5C..80024F70 */
        break;
    case 2:                                                      /* 80024F74 */
        g_AutoSaveProbe = MemCard_ProbeRetry(0);                 /* 80024F74..80024F80 */
        if (g_AutoSaveProbe == 0) {                              /* 80024FC8: keep this run's block as backup B */
            memcpy(g_SaveBackupB, g_Save, 0x84);                 /* 80024FE4..80025018 (8 x 16 + tail word) */
            g_FlowPhase = 3;                                     /* 80024FE0 */
        } else if (g_AutoSaveProbe == 1) {                       /* 8002526C: unformatted card */
            Dialog_Open(); g_FlowPhase = 20;                     /* 8002526C..80025278 */
        } else if (g_AutoSaveProbe == 2) {
            g_AutoSaveError = 2; Dialog_Open(); g_FlowPhase = 10;/* 80024FC0 -> 800255F4..80025600 */
        } else if (g_AutoSaveProbe == -1) {
            g_AutoSaveError = 1; Dialog_Open(); g_FlowPhase = 10;/* 800255EC..80025600 */
        }                                                        /* other values: probe again next frame */
        break;
    case 3:                                                      /* 8002501C */
        if (MemCard_FileExists(0) == 0) g_FlowPhase = 4;         /* 80025024 -> 800255AC: file present */
        else { g_AutoSaveTimer = 2; g_FlowPhase = 5; }           /* 80025034..8002503C: no file, save as is */
        break;
    case 4:                                                      /* 80025040: card copy wins, then this run's flags */
        MemCard_LoadRetry(0);                                    /* 80025040 (result ignored; CE: Song_LoadMerge) */
        for (int k = 0; k < 8;  k++) g_Save[0x17 + k] |= g_SaveBackupB[0x17 + k];  /* unlock flags 80025060.. */
        for (int k = 0; k < 18; k++) g_Save[0x1F + k] |= g_SaveBackupB[0x1F + k];  /* cleared[18] 8002509C.. */
        for (int k = 0; k < 4;  k++) g_Save[0x31 + k] |= g_SaveBackupB[0x31 + k];  /* route cleared 800250D8.. */
        g_AutoSaveTimer = 2; g_FlowPhase = 5;                    /* 800250FC..8002510C */
        break;
    case 5:                                                      /* 80025110 */
        if (g_AutoSaveTimer > 0) {                               /* "SAVING DATA TO MEMORY CARD" */
            g_AutoSaveMsgY = 0x16; g_AutoSaveMsgFirst = 19; g_AutoSaveMsgCount = 1; g_AutoSaveTimer--; /* 80025124.. */
            break;
        }
        g_Save[0x10] = *(u8 *)0x8005E6B8;                        /* 80025180, settings (meaning Unknown) */
        *(u16 *)&g_Save[0x12] = *(u8 *)0x8008A332;               /* 80025184 */
        *(u16 *)&g_Save[0x14] = *(u16 *)0x8006EFA8;              /* 80025188 */
        g_Save[0x16] = g_SaveBackupB[0x16];                      /* 8002518C */
        memcpy(&g_Save[0x38], &g_SaveBackupB[0x38], 72);         /* ranking 6 x 12, 80025190..800251B4 */
        g_FlowPhase = 6;                                         /* 8002517C */
        break;
    case 6: {                                                    /* 800251C0 */
        int r = MemCard_SaveRetry(0);
        if (r == 0) { g_AutoSaveMsgY = 0x16; g_AutoSaveMsgFirst = 20; g_AutoSaveMsgCount = 1; /* "SAVE OK !" */
                      g_FlowPhase = 100; break; }                /* 800251E4..80025210 */
        if (r == 1) { g_AutoSaveError = 3; Dialog_Open(); g_FlowPhase = 10; break; } /* 80025214: no room */
        g_AutoSaveProbe = MemCard_ProbeRetry(0);                 /* 8002521C */
        if (g_AutoSaveProbe == 1) { Dialog_Open(); g_FlowPhase = 20; }               /* 8002526C */
        else if (g_AutoSaveProbe == 0) { g_AutoSaveError = 4; Dialog_Open(); g_FlowPhase = 10; } /* 80025280 */
        else if (g_AutoSaveProbe == 2) { g_AutoSaveError = 2; Dialog_Open(); g_FlowPhase = 10; } /* 80025264 */
        break;                                                   /* negative: try the save again next frame */
    }
    /* 10/11: error text (80060A14 1 -> lines 23-24, 2 -> 25-26, 3 -> 27-29, 4 -> 30-31, 8002528C..80025340), YES/NO;
     *        YES -> 12 (12: "PLEASE PUSH THE (Cross) BUTTON WHEN A MEMORY CARD HAS BEEN PLACED INTO", Cross on pad 1
     *        or 2, 13: 0x3C-frame wait, back to phase 1); NO -> "FAILED TO SAVE", phase 100 (800256C4..800256EC).
     * 20/21: "MEMORY CARD IS UNFORMATTED / DO YOU WISH TO FORMAT ?" YES -> 22 (re-probe must still say 1) -> 22
     *        "FORMATTING MEMORY CARD" timer -> 23 MemCard_FormatRetry: 0 -> phase 1, else 24 (probe -> error 1/2,
     *        phase 10); NO -> error 5, 30/31 "DO YOU WANT TO CONTINUE THE SAVE ?" YES -> 1, NO -> "FAILED TO SAVE",
     *        phase 100. Read from 80025464..800255BC, 80025608..800256EC; summarised, not every store listed. */
    case 100:                                                    /* 800256F0: hand-off */
        g_FlowPhase = 0;                                         /* 800256F8 */
        g_FrameFlag6B4 = 1;                                      /* 80025700 */
        Frame_EndCleanup();                                      /* 800256FC (8002C9CC) */
        g_GlobalState = g_QueuedState;                           /* 8002570C..80025714: 33 after a campaign clear */
        g_NextOverlayMode = g_QueuedOverlayMode;                 /* 8002571C..80025724: 3 */
        g_NextState = g_QueuedNextState;                         /* 80025728..80025730: 26 */
        break;
    }
    /* 80025738..80025820: draw g_AutoSaveMsgCount lines (if > 0 and first != -1), centred:
     * Font_DrawText(0x80, 0x80, 0x80, (0x200 - Font_TextWidth(text, 2)) / 2, g_MsgBaseY[count - 1] + 16 * i, ...,
     * g_AutoSaveMsgY, ...) with text = g_CardMessages[first + i] (8001FD40, 8001F970). Dialog phases also call
     * Dialog_Draw (800254E8). Nothing else is drawn: phase 0 reset the graphics, so the match picture is gone. */
}
/* What state 32 carries across: nothing of its own. g_Save is written to the card (and merged from it) only when
 * SAVE_LOADED_FLAG == 1; g_SaveBackupB keeps the pre-merge copy. g_StageObject, the character slots
 * (801CC510/801D3B64) and the stage slot (801DB1B8) are untouched; the Game Flow overlay (entry 4) stays installed
 * at 8008F6C0 until state 33 replaces it. In the Title route (queue = 6 only), g_NextOverlayMode/g_NextState are
 * overwritten with whatever 80060A48/80060A44 still hold (3/26 after a campaign) -- harmless, because the next
 * state-33 requester writes both again. */

/* ------------------------------------------------------------------------------------------------------------
 * 8001FE24 Campaign_InitNewRun (existing name, Confirmed): the only writer of the route byte and the only place the
 * node is reset; called by the Title overlay when 1P is chosen (e2 80099A80), just before its 33 / mode 2 request. */
void Campaign_InitNewRun(void)
{
    *(s32 *)0x8005FBA4 = 0;                                      /* 8001FE34 total score */
    *(u8 *)0x8005FB61 = 0;                                       /* 8001FE3C */
    *(s8 *)0x8005FB50 = rand() % 4;                              /* 8001FE38..8001FE74 route A-D (rand 8004B5DC) */
    *(u8 *)0x8005FB51 = 0;                                       /* 8001FE80 */
    *(u8 *)0x8005FB71 = 0;                                       /* 8001FE84 challenger flag */
    ((u8 *)0x8005FB78)[0] = 1;                                   /* 8001FE88 node state [17]: node 0 reached */
    for (int n = 1; n < 17; n++) ((u8 *)0x8005FB78)[n] = 0;      /* 8001FE8C..8001FE9C */
    *(u8 *)0x8005FC7C = 0;                                       /* 8001FEAC route node */
    *(u8 *)0x8005FBBE = 0; *(u8 *)0x8005FBD8 = 0;                /* 8001FEBC, 8001FEC4 branch flags */
    ((s32 *)0x8005FB90)[0] = 0; ((s32 *)0x8005FB90)[1] = 2;      /* 8001FECC, 8001FED4 g_SelChar defaults */
    ((u8 *)0x8005FBBC)[0] = 0; ((u8 *)0x8005FBBC)[1] = 0;        /* 8001FED0, 8001FEDC */
    *(s16 *)0x8005FB56 = 0;                                      /* 8001FEE4 g_StageId */
    *(u8 *)0x8005FB4C = 0;                                       /* 8001FEE8 */
}
/* Route table 800526AC (u8 [4][17], opponent/stage per node; Match_Prepare e4 80096320..8009637C):
 *   A  2 1 8 9 4 3 7 11 | 5 4 0 7 11 | 10 7 11 6     B  7 4 1 3 2 9 8 11 | 10 2 5 8 11 | 0 8 11 6
 *   C  8 2 4 0 7 5 1 11 | 9 7 10 1 11 | 3 1 11 6     D  1 7 2 5 8 10 4 11 | 0 8 3 4 11 | 9 4 11 6
 * Final nodes 7 and 12 are Robo-Z (11), node 16 is Pander (6). Branches (Game Flow Route_BranchTable 8009EC80):
 * 2 -> 3 / 8, 4 -> 5 / 10, 9 -> 10 / 13 (80096C40..80096CD8); otherwise node + 1. */

/* 8001ED78 Display_SetSize(w, h) (Likely name): writes w/h into both display environments 8005E788 (+4/+6, +0x18/+0x1A)
 * and both draw environments 8005E6D0 (+4/+6, +0x60/+0x62) (8001ED88..8001EDA8). The ending init calls it with
 * (0x200, 0xF0) (Stage Play 8009247C). */
