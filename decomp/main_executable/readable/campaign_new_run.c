/*
 * campaign_new_run.c -- Campaign_InitNewRun 8001FE24 and CampaignMap_Load 8003235C (Main Executable). Compilable C,
 * PROVEN 2026-11-27 by tools/prove_exe.py (tools/proof_units/exe_x1.py) against the USA executable (-DBAG2CE=0), the
 * CE prelink executable (-DBAG2CE=1) and the CE disc's executable (-DBAG2CE=1 -DBAG2CE_LINKED=1). CE changes marked.
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;

int  rand(void);                                        /* 8004B5DC BIOS A0:2Fh */
int  TimTable_DecompressUpload(void *table, u8 *archive, int start);   /* 800302CC Confirmed (tim_table_load.c) */
u32  Archive_GetChild(u8 *archive, int index, u8 **child);             /* 8001F8CC Confirmed: returns the size */
void Dbi_Install(u8 *dbi, u32 dest);                    /* 8001F7E0 Confirmed (Overlay_Install) */
int  Sound_OpenBankGroup(u8 *group, int n);             /* 8002CDF4 Likely */
void *Memcpy_Fast(void *dst, const void *src, u32 n);   /* 8001F038 Confirmed */

/* ---- 8001FE24 Campaign_InitNewRun, Confirmed (title single-player launch, 80099A80) ---------------------------- */
extern u32 g_TotalScore;              /* 8005FBA4 */
extern u8  g_CampaignFlag61;          /* 8005FB61 Speculative: cleared with the score */
extern u8  g_Route;                   /* 8005FB50: route 0..3 = rand() % 4 */
extern u8  g_CpuSkill;                /* 8005FB51 */
extern u8  g_CampaignFlag71;          /* 8005FB71 */
extern u8  g_NodeCleared[17];         /* 8005FB78: [0] = 1, the rest 0 */
extern u8  g_CampaignFlagC7C;         /* 8005FC7C */
extern u8  g_CampaignFlagBE;          /* 8005FBBE */
extern u8  g_CampaignFlagD8;          /* 8005FBD8 */
extern u32 g_CampaignWords[2];        /* 8005FB90: {0, 2} */
extern u8  g_CampaignFlagBC[2];       /* 8005FBBC */
extern u16 g_Stage;                   /* 8005FB56 */
extern u8  g_CampaignFlag4C;          /* 8005FB4C */
extern u8  g_RouteTable[4][17];       /* 800526AC Confirmed: 4 routes x 17 nodes */
#if BAG2CE
/* NEW CE (Campaign_InitNewRun's `jr ra` -> `j 8002EDE8`): the route that starts is copied from the CE route table
 * (rivals, ported characters; tools/rival_pool / roster), byte by byte. Prelink keeps the table in code space at
 * 8002EF8A; the final link (soundtrack_pick.install, which takes that space for Song_TailPack) moves it to 8004F41C. */
#if BAG2CE_LINKED
#define CE_ROUTES ((const u8 *)0x8004F41C)
#else
#define CE_ROUTES ((const u8 *)0x8002EF8A)
#endif
#endif

void Campaign_InitNewRun(void)
{
    int r, k;
    g_TotalScore = 0;
    g_CampaignFlag61 = 0;
    r = rand();
    g_Route = r % 4;
    g_CpuSkill = 0;
    g_CampaignFlag71 = 0;
    g_NodeCleared[0] = 1;
    for (k = 1; k < 17; k++)
        g_NodeCleared[k] = 0;
    g_CampaignFlagC7C = 0;
    g_CampaignFlagBE = 0;
    g_CampaignFlagD8 = 0;
    g_CampaignWords[0] = 0;
    g_CampaignFlagBC[0] = 0;
    g_CampaignWords[1] = 2;
    g_CampaignFlagBC[1] = 0;
    g_Stage = 0;
    g_CampaignFlag4C = 0;
#if BAG2CE
    {
        u32 row = g_Route;
        for (k = 0; k < 17; k++)
            g_RouteTable[0][row * 17 + k] = CE_ROUTES[row * 17 + k];
    }
#endif
}

/* ---- 8003235C CampaignMap_Load(archive), Likely (Scene_LoadStep 80034014): the campaign map scene's TIMs, its code,
 * the dancer's map icon sheet, its sound bank and (when both sides are set) a data child copied to a buffer. ------ */
extern u8  g_CampaignMapTims[];       /* 8005623C TimSprite table (0x30-byte records, name pointer first) */
extern u16 g_CampaignMapIconPos[][4]; /* 8005653C x, y, w, h per icon sprite */
extern u32 g_DbiInstallAddress;       /* 80010E54: 801CC510, the P1 overlay window (executable data) */
extern u8 *g_CharTexSlots[2][19];     /* 800548CC Confirmed (relinked to 8005E4C0, 32 rows a side) */
extern u8  g_PackedPlayer[2];         /* 8008A318: character + (costume << 5) per side, 0xFF none */
extern u8 *g_MapDataSource;           /* 8008A304 Speculative */
extern u8 *g_MapData[2];              /* 8008A2F0: [0] destination, [1] its end rounded up to a word */
#if BAG2CE
/* NEW CE (Studio 80032384 `jal 800485AC` CE_CampaignMapUpload, decomp/main_executable/readable/campaign_icons.c):
 * the map sheet grows upward; keep the original map's virtual UV origin */
#define CE_MAP_V0 (*(volatile u8 *)0x8005624B)
#endif

void CampaignMap_Load(u8 *archive)
{
    u8 *child, *tims, *p;
    u16 *pos;
    int next;
    u32 size;

    next = TimTable_DecompressUpload(g_CampaignMapTims, archive, 0);
#if BAG2CE
    CE_MAP_V0 = 200;
#endif
    Archive_GetChild(archive, next, &child);
    Dbi_Install(child, g_DbiInstallAddress);
    next++;
    tims = g_CharTexSlots[0][g_PackedPlayer[0] & 0x1F];
    if (**(s8 **)tims != 0) {
        p = tims;
        pos = g_CampaignMapIconPos[0];
        do {
            *(u16 *)(p + 6) = pos[0];
            *(u16 *)(p + 8) = pos[1];
            *(u16 *)(p + 0xA) = pos[2];
            *(u16 *)(p + 0xC) = pos[3];
            p += 0x30;
            pos += 4;
        } while (**(s8 **)p != 0);
    }
    next = TimTable_DecompressUpload(tims, archive, next);
    Archive_GetChild(archive, next, &child);
    next++;
    Sound_OpenBankGroup(child, 0);
    if (g_PackedPlayer[0] == 0xFF || g_PackedPlayer[1] == 0xFF)
        return;
    g_MapData[0] = g_MapDataSource;
    size = Archive_GetChild(archive, next, &child);
    Memcpy_Fast(g_MapData[0], child, size);
    g_MapData[1] = (u8 *)(((u32)g_MapData[0] + size + 3) & ~3u);
}
