/* EDITABLE C BUILD INPUT. Character order, icon UVs, labels, colours and profiles.
 * Compile/sync/build: python tools/ce_c.py build (BAG2CE_Studio must be open).
 * Values were seeded from Studio baseline + patches/ghidra/edits.json.
 * export_decomp.py tables now writes a separate snapshot, never this source.
 * Integer tables only: function replacements need a PS1 MIPS toolchain. */
/* Character names in comments come from tools/ce_ghidra.py NAMES (loader-table order;
 * Likely, not runtime-verified for every id). Object id = character id for 0..17. */
#include "../bag2_select_types.h"

/* 800A2800  Select_Grid_ObjectIDs: value = object + 1; screen position in [brackets] */
s16 Select_Grid_ObjectIDs[7][4] = {
    {  1 /*[ 1] obj  0 Heat*/,  3 /*[ 2] obj  2 Comet*/,  6 /*[ 3] obj  5 Shorty*/,  2 /*[ 4] obj  1 Strike*/ },
    {  4 /*[ 5] obj  3 Tsutomu*/, 11 /*[ 6] obj 10 Capoeira*/, 10 /*[ 7] obj  9 Bi-O*/,  9 /*[ 8] obj  8 Hiro*/ },
    {  8 /*[ 9] obj  7 Kitty-N*/,  5 /*[10] obj  4 Kelly*/, 12 /*[11] obj 11 Robo-Z Gold*/, 7 /*[12] obj 6 Pander*/ },
    {  13 /*[13] obj 12 Columbo*/, 14 /*[14] obj 13 Sushi Boy*/, 17 /*[15] obj 16 McLoad*/, 15 /*[16] obj 14 Chichi and Sally*/ },
    { 16 /*[17] obj 15 Michael Doi*/, 18 /*[18] obj 17 Hustle Kong*/, 19 /*[19] obj 18 Frida (CE)*/, 20 /*[20] obj 19 Heat test (WIP Hamm)*/ },
    { 21 /*[21] obj 20 Pinky (native id 21)*/, 22 /*[22] obj 21 Gas-O (native id 22)*/, 23 /*[23] obj 22 Heat test (WIP Burger Dog)*/, 24 /*[24] obj 23 Heat test (WIP J. Suneoka)*/ },
    {  0,  0,  0,  0 },
};

/* 800A2840  Select_Icon_UV (indexed by OBJECT id) */
SelectIconUV Select_Icon_UV[24] = {
    { 44, 0, 44, 28 },  /*  0 Heat */
    { 0, 28, 44, 28 },  /*  1 Strike */
    { 44, 112, 44, 28 },  /*  2 Comet */
    { 0, 112, 44, 28 },  /*  3 Tsutomu */
    { 0, 168, 44, 28 },  /*  4 Kelly */
    { 0, 140, 44, 28 },  /*  5 Shorty */
    { 0, 84, 44, 28 },  /*  6 Pander */
    { 0, 0, 44, 28 },  /*  7 Kitty-N */
    { 44, 28, 44, 28 },  /*  8 Hiro */
    { 44, 84, 44, 28 },  /*  9 Bi-O */
    { 0, 56, 44, 28 },  /* 10 Capoeira */
    { 44, 56, 44, 28 },  /* 11 Robo-Z Gold */
    { 88, 0, 44, 28 },  /* 12 Columbo */
    { 88, 28, 44, 28 },  /* 13 Sushi Boy */
    { 88, 56, 44, 28 },  /* 14 Chichi and Sally */
    { 88, 84, 44, 28 },  /* 15 Michael Doi */
    { 88, 112, 44, 28 },  /* 16 McLoad */
    { 88, 140, 44, 28 },  /* 17 Hustle Kong */
    { 132, 28, 44, 28 },  /* 18 Frida (CE) */
    { 132, 56, 44, 28 },  /* 19 Heat test */
    { 132, 84, 44, 28 },  /* 20 Pinky (native id 21): diamond tile */
    { 132, 112, 44, 28 },  /* 21 Gas-O (native id 22): gas-mask G tile */
    { 132, 140, 44, 28 },  /* 22 Heat test */
    { 88, 0, 44, 28 },  /* 23 RANDOM (NEW CE 2026-11-21): the secret dancers' question mark tile (Columbo's cell art) */
};

/* 800A2E80  Select_PanelColors (indexed by OBJECT id) */
SelectColor Select_PanelColors[24] = {
    { 232, 200, 40, 0 },  /*  0 Heat */
    { 120, 120, 120, 0 },  /*  1 Strike */
    { 100, 119, 192, 0 },  /*  2 Comet */
    { 237, 238, 88, 0 },  /*  3 Tsutomu */
    { 156, 120, 184, 0 },  /*  4 Kelly */
    { 215, 157, 56, 0 },  /*  5 Shorty */
    { 68, 98, 173, 0 },  /*  6 Pander */
    { 167, 188, 223, 0 },  /*  7 Kitty-N */
    { 182, 19, 146, 0 },  /*  8 Hiro */
    { 64, 72, 144, 0 },  /*  9 Bi-O */
    { 64, 60, 144, 0 },  /* 10 Capoeira */
    { 22, 140, 150, 0 },  /* 11 Robo-Z Gold */
    { 38, 159, 69, 0 },  /* 12 Columbo */
    { 250, 180, 52, 0 },  /* 13 Sushi Boy */
    { 147, 200, 63, 0 },  /* 14 Chichi and Sally */
    { 215, 188, 66, 0 },  /* 15 Michael Doi */
    { 155, 135, 89, 0 },  /* 16 McLoad */
    { 0, 128, 40, 0 },  /* 17 Hustle Kong */
    { 232, 200, 40, 0 },  /* 18 Frida (CE) */
    { 232, 200, 40, 0 },  /* 19 Heat test */
    { 240, 120, 184, 0 },  /* 20 Pinky: placeholder pink, no supplied background */
    { 64, 72, 144, 0 },  /* 21 Gas-O: Bi-O's tint, matching the Bi-O portrait he uses (user request) */
    { 74, 166, 184, 0 },  /* 22 Burger Dog: supplied background */
    { 232, 200, 40, 0 },  /* 23 RANDOM: rewritten every 4th frame with the shown dancer's colour (select_variants.c) */
};

/* 800A2F00  Select_NameLabels (indexed by OBJECT id) */
SelectNameLabel Select_NameLabels[24] = {
    { 0, 81, 140, 29, 1 },  /*  0 Heat */
    { 0, 93, 169, 29, 0 },  /*  1 Strike */
    { 0, 37, 168, 25, 0 },  /*  2 Comet */
    { 0, 0, 185, 37, 0 },  /*  3 Tsutomu */
    { 0, 117, 140, 31, 1 },  /*  4 Kelly */
    { 0, 121, 170, 29, 0 },  /*  5 Shorty */
    { 0, 150, 166, 29, 0 },  /*  6 Pander */
    { 0, 179, 192, 29, 0 },  /*  7 Kitty-N */
    { 0, 148, 139, 34, 1 },  /*  8 Hiro */
    { 0, 62, 129, 31, 0 },  /*  9 Bi-O */
    { 0, 208, 184, 30, 0 },  /* 10 Capoeira */
    { 0, 112, 164, 50, 2 },  /* 11 Robo-Z Gold */
    { 0, 161, 173, 27, 2 },  /* 12 Columbo */
    { 0, 28, 141, 53, 1 },  /* 13 Sushi Boy */
    { 0, 48, 157, 63, 2 },  /* 14 Chichi and Sally */
    { 0, 184, 191, 42, 1 },  /* 15 Michael Doi */
    { 0, 0, 177, 28, 1 },  /* 16 McLoad */
    { 0, 0, 177, 48, 2 },  /* 17 Hustle Kong */
    { 0, 226, 144, 27, 1 },  /* 18 Frida (CE) */
    { 0, 202, 176, 50, 3 },  /* 19 Hamm: supplied TIM, dedicated palette */
    { 0, 0, 176, 34, 1 },  /* 20 Pinky: supplied TIM, dedicated sheet 800A2E00 (pinky_select.c) */
    { 0, 0, 176, 34, 1 },  /* 21 Gas-O: supplied TIM, dedicated sheet 800A2E40 (gaso_select.c) */
    { 0, 0, 177, 48, 1 },  /* 22 Burger Dog: native pixels, same area as Hustle Kong */
    { 0, 0, 0, 0, 1 },  /* 23 RANDOM: empty rectangle; the variant package letters RANDOM at the name's centre */
};

/* 800A3000  Select_Profiles (indexed by OBJECT id) */
SelectProfile Select_Profiles[24] = {
    { 0, 20, 171, 600, 81, 62, 84 },  /*  0 Heat */
    { 0, 22, 183, 750, 94, 66, 86 },  /*  1 Strike */
    { 1, 16, 162, 450, 82, 58, 84 },  /*  2 Comet */
    { 0, 11, 141, 360, 65, 37, 68 },  /*  3 Tsutomu */
    { 1, 24, 168, 490, 89, 58, 84 },  /*  4 Kelly */
    { 1, 13, 152, 390, 77, 48, 79 },  /*  5 Shorty */
    { -1, 31, 183, 780, 96, 85, 95 },  /*  6 Pander */
    { 1, 17, 170, 460, 84, 55, 85 },  /*  7 Kitty-N */
    { 0, 21, 179, 680, 88, 68, 86 },  /*  8 Hiro */
    { 0, 47, 178, 650, 86, 67, 87 },  /*  9 Bi-O */
    { -1, -1, 155, -1, -1, -1, -1 },  /* 10 Capoeira */
    { -1, -1, 52, 2200, 2500, 1700, 2600 },  /* 11 Robo-Z Gold */
    { -1, -1, 33, 10, 32, 34, 34 },  /* 12 Columbo */
    { -1, -1, 42, 300, 37, 38, 39 },  /* 13 Sushi Boy */
    { -1, -1, 45, 37, 40, 41, 45 },  /* 14 Chichi and Sally */
    { 0, 34, 175, -2, 80, 61, 82 },  /* 15 Michael Doi */
    { -1, -1, 164, -1, -1, -1, -1 },  /* 16 McLoad */
    { -1, -1, 185, 2260, 172, 148, 156 },  /* 17 Hustle Kong */
    { 1, 17, 166, 440, 83, 54, 86 },  /* 18 Frida (CE) */
    { 0, 30, 158, 880, 82, 94, 88 },  /* 19 Hamm (CE): user-supplied 2026-10-24 */
    { 1, -1, 176, 540, 88, 58, 90 },  /* 20 Pinky: user-supplied 2026-10-28 (age ???) */
    { 0, 15, 160, 560, 82, 66, 82 },  /* 21 Gas-O: user-supplied 2026-10-29 */
    { 0, -1, -1, -1, -1, -1, -1 },  /* 22 Burger Dog: male, other stats unknown */
    { -1, -1, -1, -1, -1, -1, -1 },  /* 23 RANDOM: every field unknown, as Capoeira's and McLoad's (NEW CE 2026-11-21) */
};

/* Character Select data that the stage select uses. The two stage-ring tables are Ghidra-owned
 * since Pinky/Gas-O (tools/pinky_studio.py, tools/gaso_studio.py): the ring has 17 entries at
 * 800960F8 and the inverse 17 entries at 80096118; the values below are the pre-Pinky snapshot
 * that the C import leaves alone while they are unchanged here. Do not edit them in C. */
s8 StageRing_StageIds[16] = { 0, 2, 5, 1, 10, 7, 3, 8, 4, 9, 11, 6, 13, 14, 0, 0 };  /* 800960F8: Frida, Hamm, RANDOM last */
s8 Stage_RingSlotById[16] = { 0, 3, 1, 6, 8, 2, 11, 5, 7, 9, 4, 10, 14, 12, 13, 0 };  /* 80096108 */
int MirrorGroupByObject[18] = { 0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 6, 5, 13, 14, 15, 16, 17 };  /* 80096AA8 */
u16 CursorDirectionMasks[8] = { 0x1000, 0x4000, 0x8000, 0x2000, 0x3000, 0x9000, 0x6000, 0xC000 };  /* 80096AF0 */
s8 PortraitWaveOffsets[32] = { 1, 2, 3, 4, 4, 3, 2, 1, -1, -2, -3, -4, -4, -3, -2, -1, 0, 1, 2, 3, 4, 3, 2, 1, 1, 2, 3, 4, 4, 3, 2, 1 };  /* 80096DB4 */
