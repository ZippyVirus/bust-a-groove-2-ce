/* Gas-O model: BAG1 PLAYER2/P_GAS_A2.DFS child 0 in the BAG2 layout (bag1conv). */
/* Generated once by tools/gaso_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 20 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[36];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[26]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[31]; } group2;
    u32 copy_out[24];
    Bag2Prim06 prims06[27];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[17];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} GasoModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[12];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group4;  /* B group */
    u32 copy_out[12];
    u32 copy_in[10];
    Bag2Prim04 prims04[22];
    Bag2NodeTransform transform;
} GasoModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim04 prims04[19];
    Bag2Prim05 prims05[5];
    Bag2NodeTransform transform;
} GasoModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim04 prims04[19];
    Bag2Prim05 prims05[5];
    Bag2NodeTransform transform;
} GasoModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[18];
    Bag2Prim05 prims05[6];
    Bag2NodeTransform transform;
} GasoModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[30];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group4;
    u32 copy_in[6];
    Bag2Prim01 prims01[5];
    Bag2Prim04 prims04[20];
    Bag2Prim05 prims05[7];
    Bag2Prim06 prims06[4];
    Bag2Prim07 prims07[8];
    Bag2NodeTransform transform;
} GasoModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[18];
    Bag2Prim05 prims05[6];
    Bag2NodeTransform transform;
} GasoModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[30];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group4;
    u32 copy_in[6];
    Bag2Prim01 prims01[5];
    Bag2Prim04 prims04[20];
    Bag2Prim05 prims05[7];
    Bag2Prim06 prims06[4];
    Bag2Prim07 prims07[8];
    Bag2NodeTransform transform;
} GasoModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[134];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[33]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group5;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[66]; } group6;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group7;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group8;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group9;  /* B group */
    u32 copy_out[20];
    u32 copy_in[4];
    Bag2Prim01 prims01[2];
    Bag2Prim03 prims03[1];
    Bag2Prim04 prims04[12];
    Bag2Prim05 prims05[40];
    Bag2Prim06 prims06[4];
    Bag2Prim07 prims07[68];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} GasoModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[40];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group5;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group6;  /* B group */
    u32 copy_out[8];
    u32 copy_in[17];
    Bag2Prim02 prims02[1];
    Bag2Prim03 prims03[2];
    Bag2Prim04 prims04[31];
    Bag2Prim05 prims05[4];
    Bag2Prim06 prims06[11];
    Bag2Prim07 prims07[17];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} GasoModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[40];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group5;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group6;  /* B group */
    u32 copy_out[8];
    u32 copy_in[17];
    Bag2Prim02 prims02[1];
    Bag2Prim03 prims03[2];
    Bag2Prim04 prims04[31];
    Bag2Prim05 prims05[4];
    Bag2Prim06 prims06[11];
    Bag2Prim07 prims07[17];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} GasoModelNode10;

/* node 11: type 1, parent 8, next sibling 12, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;  /* B group */
    u32 copy_out[8];
    u32 copy_in[8];
    Bag2Prim06 prims06[42];
    Bag2Prim07 prims07[8];
    Bag2NodeTransform transform;
} GasoModelNode11;

/* node 12: type 0, parent 8, next sibling -1, first child -1, next root -1 */
typedef Bag2Node0 GasoModelNode12;

/* node 13: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[165];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[32]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[84]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[54]; } group4;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[44]; } group5;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group6;  /* B group */
    u32 copy_in[8];
    Bag2Prim05 prims05[9];
    Bag2Prim06 prims06[148];
    Bag2Prim07 prims07[85];
    Bag2NodeTransform transform;
} GasoModelNode13;

/* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group2;
    u32 copy_out[7];
    u32 copy_in[6];
    Bag2Prim06 prims06[11];
    Bag2Prim08 prims08[18];
    Bag2Prim09 prims09[6];
    Bag2NodeTransform transform;
} GasoModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group2;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[4];
    Bag2Prim07 prims07[11];
    Bag2Prim08 prims08[15];
    Bag2Prim09 prims09[3];
    Bag2NodeTransform transform;
} GasoModelNode15;

/* node 16: type 1, parent 15, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_in[6];
    Bag2Prim02 prims02[2];
    Bag2Prim03 prims03[4];
    Bag2Prim04 prims04[32];
    Bag2Prim05 prims05[26];
    Bag2NodeTransform transform;
} GasoModelNode16;

/* node 17: type 1, parent 9, next sibling -1, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    u32 copy_out[7];
    u32 copy_in[6];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[6];
    Bag2NodeTransform transform;
} GasoModelNode17;

/* node 18: type 1, parent 17, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[14];
    Bag2NodeTransform transform;
} GasoModelNode18;

/* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_in[6];
    Bag2Prim02 prims02[2];
    Bag2Prim03 prims03[4];
    Bag2Prim04 prims04[32];
    Bag2Prim05 prims05[26];
    Bag2NodeTransform transform;
} GasoModelNode19;

/* node 20: type 1, parent -1, next sibling -1, first child 21, next root 27 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group3;
    u32 copy_in[6];
    Bag2Prim04 prims04[42];
    Bag2Prim05 prims05[26];
    Bag2NodeTransform transform;
} GasoModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[51];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[46]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    u32 copy_in[6];
    Bag2Prim04 prims04[40];
    Bag2Prim05 prims05[33];
    Bag2NodeTransform transform;
} GasoModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[50];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[37]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group3;
    u32 copy_in[6];
    Bag2Prim04 prims04[38];
    Bag2Prim05 prims05[26];
    Bag2Prim10 prims10[2];
    Bag2Prim11 prims11[6];
    Bag2NodeTransform transform;
} GasoModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group3;
    u32 copy_in[6];
    Bag2Prim04 prims04[42];
    Bag2Prim05 prims05[26];
    Bag2NodeTransform transform;
} GasoModelNode23;

/* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[51];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[46]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    u32 copy_in[6];
    Bag2Prim04 prims04[40];
    Bag2Prim05 prims05[33];
    Bag2NodeTransform transform;
} GasoModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;  /* B group */
    u32 copy_out[4];
    Bag2Prim07 prims07[13];
    Bag2NodeTransform transform;
} GasoModelNode25;

/* node 26: type 1, parent 25, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[60];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group4;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group5;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group6;  /* B group */
    u32 copy_in[10];
    Bag2Prim04 prims04[39];
    Bag2Prim05 prims05[15];
    Bag2Prim06 prims06[17];
    Bag2Prim07 prims07[22];
    Bag2NodeTransform transform;
} GasoModelNode26;

/* node 27: type 4, parent -1, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[13];
    Bag2FlatPrim tris[14];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} GasoModelNode27;

/* node 28: type 4, parent 27, next sibling 29, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} GasoModelNode28;

/* node 29: type 4, parent 27, next sibling 30, first child 32, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoModelNode29;

/* node 30: type 4, parent 27, next sibling -1, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoModelNode30;

/* node 31: type 4, parent 30, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[16];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} GasoModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[16];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} GasoModelNode32;

/* node 33: type 4, parent 28, next sibling -1, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[15];
    Bag2NodeTransform transform;
} GasoModelNode33;

/* node 34: type 4, parent 33, next sibling 35, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoModelNode34;

/* node 35: type 4, parent 33, next sibling 36, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoModelNode35;

/* node 36: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[29];
    Bag2FlatPrim tris[30];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} GasoModelNode36;

/* node 37: type 4, parent 35, next sibling -1, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoModelNode37;

/* node 38: type 4, parent 37, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} GasoModelNode38;

/* node 39: type 4, parent 34, next sibling -1, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoModelNode39;

/* node 40: type 4, parent 39, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} GasoModelNode40;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[41];
    GasoModelNode00 node00;
    GasoModelNode01 node01;
    GasoModelNode02 node02;
    GasoModelNode03 node03;
    GasoModelNode04 node04;
    GasoModelNode05 node05;
    GasoModelNode06 node06;
    GasoModelNode07 node07;
    GasoModelNode08 node08;
    GasoModelNode09 node09;
    GasoModelNode10 node10;
    GasoModelNode11 node11;
    GasoModelNode12 node12;
    GasoModelNode13 node13;
    GasoModelNode14 node14;
    GasoModelNode15 node15;
    GasoModelNode16 node16;
    GasoModelNode17 node17;
    GasoModelNode18 node18;
    GasoModelNode19 node19;
    GasoModelNode20 node20;
    GasoModelNode21 node21;
    GasoModelNode22 node22;
    GasoModelNode23 node23;
    GasoModelNode24 node24;
    GasoModelNode25 node25;
    GasoModelNode26 node26;
    GasoModelNode27 node27;
    GasoModelNode28 node28;
    GasoModelNode29 node29;
    GasoModelNode30 node30;
    GasoModelNode31 node31;
    GasoModelNode32 node32;
    GasoModelNode33 node33;
    GasoModelNode34 node34;
    GasoModelNode35 node35;
    GasoModelNode36 node36;
    GasoModelNode37 node37;
    GasoModelNode38 node38;
    GasoModelNode39 node39;
    GasoModelNode40 node40;
} GasoModel;
_Static_assert(sizeof(GasoModel) == 63792, "GasoModel: model block size");

const GasoModel gaso_model = {
    .node_count = 41,
    .links = {
        {-1, -1, 1, 20}, {0, 2, 8, -1}, {0, 3, 6, -1}, {0, -1, 4, -1}, {3, -1, 5, -1},
        {4, -1, -1, -1}, {2, -1, 7, -1}, {6, -1, -1, -1}, {1, -1, 9, -1}, {8, 10, 17, -1},
        {8, 11, 14, -1}, {8, 12, 13, -1}, {8, -1, -1, -1}, {11, -1, -1, -1}, {10, -1, 15, -1},
        {14, -1, 16, -1}, {15, -1, -1, -1}, {9, -1, 18, -1}, {17, -1, 19, -1}, {18, -1, -1, -1},
        {-1, -1, 21, 27}, {20, -1, 22, -1}, {21, -1, 23, -1}, {22, -1, 24, -1}, {23, -1, 25, -1},
        {24, -1, 26, -1}, {25, -1, -1, -1}, {-1, -1, 28, -1}, {27, 29, 33, -1}, {27, 30, 32, -1},
        {27, -1, 31, -1}, {30, -1, -1, -1}, {29, -1, -1, -1}, {28, -1, 34, -1}, {33, 35, 39, -1},
        {33, 36, 37, -1}, {33, -1, -1, -1}, {35, -1, 38, -1}, {37, -1, -1, -1}, {34, -1, 40, -1},
        {39, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 20 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 36, .normal_base = 0, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 24, .copy_in_count = 0,
            .prim_count = {[6] = 27, [7] = 1, [8] = 17, [9] = 2},
            .bbox = {
                {-4641, -1969, -2886, 0}, {4641, 3885, 3017, 0}, {-4641, -1969, -2886, 0},
                {4641, -1969, -2886, 0}, {-4641, -1969, 3017, 0}, {-4641, 3885, -2886, 0},
            },
        },
        .vertices = {
            {0, 2400, 3018, 0}, {0, -843, -2469, 0}, {0, 2585, -2224, 0}, {-2779, -108, 2420, 0},
            {1160, 3885, -1706, 0}, {867, -1702, 2499, 0}, {4642, 157, -993, 0},
            {3848, 468, 816, 0}, {2734, -1606, -2437, 0}, {749, -1739, -1907, 0},
            {-1160, 3885, -1706, 0}, {2606, -360, -2887, 0}, {-4642, 157, -993, 0},
            {-3848, 468, 816, 0}, {-2734, -1606, -2437, 0}, {0, 3753, -1602, 0},
            {2779, -108, 2420, 0}, {-803, -627, -2661, 0}, {1977, 2545, 2294, 0},
            {2805, 3382, -673, 0}, {803, -627, -2661, 0}, {-1977, 2545, 2294, 0},
            {-2805, 3382, -673, 0}, {-3515, 2891, 291, 0}, {-4077, 1644, -855, 0},
            {-626, -981, 2933, 0}, {-175, -1970, 225, 0}, {-749, -1739, -1907, 0},
            {-867, -1702, 2499, 0}, {-2735, 2305, -1906, 0}, {-2606, -360, -2887, 0},
            {2735, 2305, -1906, 0}, {3515, 2891, 291, 0}, {4077, 1644, -855, 0},
            {626, -981, 2933, 0}, {175, -1970, 225, 0},
        },
        .group0 = { {{178, 102, 0, 0}, 26}, {
            {0, -2439, -3291, 0}, {0, 1033, -3964, 0}, {-1936, -58, 3609, 0},
            {-1277, -2312, 3131, 0}, {3596, 692, -1835, 0}, {3594, 1026, 1674, 0},
            {674, -1618, -3702, 0}, {-1311, -2680, -2806, 0}, {1457, 334, -3813, 0},
            {-3596, 692, -1835, 0}, {-3594, 1026, 1674, 0}, {-674, -1618, -3702, 0},
            {2318, 198, 3372, 0}, {588, -1103, -3901, 0}, {-588, -1103, -3901, 0},
            {-3524, 1667, -1256, 0}, {1177, -2738, 2810, 0}, {1805, -3677, 13, 0},
            {1311, -2680, -2806, 0}, {1277, -2312, 3131, 0}, {-1883, 1725, -3202, 0},
            {-1457, 334, -3813, 0}, {1883, 1725, -3202, 0}, {3524, 1667, -1256, 0},
            {-1177, -2738, 2810, 0}, {-1805, -3677, 13, 0},
        } },
        .group1 = { {{178, 102, 0, 0}, 21}, {
            {0, 77, 4095, 0}, {0, 1033, -3964, 0}, {-1936, -58, 3609, 0}, {806, 1958, -3506, 0},
            {3569, 1022, 1730, 0}, {-806, 1958, -3506, 0}, {-3594, 1026, 1674, 0},
            {0, 1925, -3615, 0}, {2318, 198, 3372, 0}, {1842, 559, 3615, 0}, {2737, 2415, -1859, 0},
            {-1842, 559, 3615, 0}, {-2737, 2415, -1859, 0}, {-3691, 1528, 905, 0},
            {-3524, 1667, -1256, 0}, {-942, -287, 3976, 0}, {-1883, 1725, -3202, 0},
            {1883, 1725, -3202, 0}, {3691, 1528, 905, 0}, {3524, 1667, -1256, 0},
            {942, -287, 3976, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 31}, {
            {0, 77, 4095, 0}, {0, 1033, -3964, 0}, {-1936, -58, 3609, 0}, {806, 1958, -3506, 0},
            {-1277, -2312, 3131, 0}, {3596, 692, -1835, 0}, {3569, 1022, 1730, 0},
            {674, -1618, -3702, 0}, {-1311, -2680, -2806, 0}, {-806, 1958, -3506, 0},
            {-3596, 692, -1835, 0}, {-3594, 1026, 1674, 0}, {-674, -1618, -3702, 0},
            {0, 1925, -3615, 0}, {2318, 198, 3372, 0}, {1842, 559, 3615, 0}, {2737, 2415, -1859, 0},
            {-1842, 559, 3615, 0}, {-2737, 2415, -1859, 0}, {-3691, 1528, 905, 0},
            {-3524, 1667, -1256, 0}, {-942, -287, 3976, 0}, {1805, -3677, 13, 0},
            {1311, -2680, -2806, 0}, {1277, -2312, 3131, 0}, {-1883, 1725, -3202, 0},
            {1883, 1725, -3202, 0}, {3691, 1528, 905, 0}, {3524, 1667, -1256, 0},
            {942, -287, 3976, 0}, {-1805, -3677, 13, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 0), BAG2_COPY_OUT(21, 21), BAG2_COPY_OUT(23, 23),
            BAG2_COPY_OUT(22, 22), BAG2_COPY_OUT(10, 10), BAG2_COPY_OUT(15, 15),
            BAG2_COPY_OUT(4, 4), BAG2_COPY_OUT(19, 19), BAG2_COPY_OUT(32, 32),
            BAG2_COPY_OUT(18, 18), BAG2_COPY_OUT(5, 5), BAG2_COPY_OUT(35, 35), BAG2_COPY_OUT(9, 9),
            BAG2_COPY_OUT(8, 8), BAG2_COPY_OUT(6, 6), BAG2_COPY_OUT(7, 7), BAG2_COPY_OUT(16, 16),
            BAG2_COPY_OUT(28, 28), BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(27, 27),
            BAG2_COPY_OUT(14, 14), BAG2_COPY_OUT(12, 12), BAG2_COPY_OUT(13, 13),
            BAG2_COPY_OUT(3, 3),
        },
        .prims06 = {
            {{0, 17, 30, 14}, {13, 21, 11}, {0, 0}},
            {{0, 20, 1, 9}, {14, 0, 7}, {0, 0}},
            {{0, 20, 9, 8}, {14, 7, 6}, {0, 0}},
            {{0, 14, 27, 17}, {11, 18, 13}, {0, 0}},
            {{0, 7, 33, 6}, {5, 23, 4}, {0, 0}},
            {{0, 13, 12, 24}, {10, 9, 15}, {0, 0}},
            {{0, 8, 11, 20}, {6, 8, 14}, {0, 0}},
            {{0, 11, 31, 2}, {8, 22, 1}, {0, 0}},
            {{0, 14, 30, 12}, {11, 21, 9}, {0, 0}},
            {{0, 30, 17, 2}, {21, 13, 1}, {0, 0}},
            {{0, 30, 24, 12}, {21, 15, 9}, {0, 0}},
            {{0, 3, 25, 28}, {2, 16, 19}, {0, 0}},
            {{0, 26, 28, 25}, {17, 19, 16}, {0, 0}},
            {{0, 30, 29, 24}, {21, 20, 15}, {0, 0}},
            {{0, 34, 5, 35}, {24, 3, 25}, {0, 0}},
            {{0, 1, 27, 26}, {0, 18, 17}, {0, 0}},
            {{0, 2, 20, 11}, {1, 14, 8}, {0, 0}},
            {{0, 2, 29, 30}, {1, 20, 21}, {0, 0}},
            {{0, 2, 1, 20}, {1, 0, 14}, {0, 0}},
            {{0, 5, 34, 16}, {3, 24, 12}, {0, 0}},
            {{0, 17, 1, 2}, {13, 0, 1}, {0, 0}},
            {{0, 1, 26, 35}, {0, 17, 25}, {0, 0}},
            {{0, 33, 31, 11}, {23, 22, 8}, {0, 0}},
            {{0, 35, 9, 1}, {25, 7, 0}, {0, 0}},
            {{0, 6, 11, 8}, {4, 8, 6}, {0, 0}},
            {{0, 27, 1, 17}, {18, 0, 13}, {0, 0}},
            {{0, 6, 33, 11}, {4, 23, 8}, {0, 0}},
        },
        .prims07 = {
            {{35, 26, 25, 34}, {24, 16, 17, 25}},
        },
        .prims08 = {
            {{0, 32, 19, 33}, {44, 36, 45}, {74, 63, 75}, {{128, 145}, {116, 145}, {125, 164}}, 0x00, 6},
            {{0, 23, 13, 24}, {39, 32, 40}, {66, 58, 67}, {{132, 145}, {113, 173}, {130, 164}}, 0x00, 6},
            {{0, 22, 24, 29}, {38, 40, 42}, {65, 67, 72}, {{124, 145}, {117, 164}, {130, 163}}, 0x00, 6},
            {{0, 2, 4, 15}, {27, 29, 33}, {48, 50, 60}, {{125, 163}, {116, 145}, {128, 145}}, 0x00, 6},
            {{0, 25, 0, 34}, {41, 26, 46}, {68, 47, 76}, {{89, 184}, {95, 145}, {100, 184}}, 0x00, 6},
            {{0, 33, 7, 32}, {45, 30, 44}, {75, 53, 74}, {{130, 164}, {113, 173}, {132, 145}}, 0x00, 6},
            {{0, 24, 22, 23}, {40, 38, 39}, {67, 65, 66}, {{125, 164}, {116, 145}, {128, 145}}, 0x00, 6},
            {{0, 25, 3, 21}, {41, 28, 37}, {68, 49, 64}, {{89, 184}, {71, 176}, {78, 145}}, 0x00, 6},
            {{0, 10, 29, 2}, {31, 42, 27}, {56, 72, 48}, {{124, 145}, {117, 163}, {130, 163}}, 0x00, 6},
            {{0, 21, 0, 25}, {37, 26, 41}, {64, 47, 68}, {{78, 145}, {95, 145}, {89, 184}}, 0x00, 6},
            {{0, 34, 0, 18}, {46, 26, 35}, {76, 47, 62}, {{100, 184}, {95, 145}, {113, 145}}, 0x00, 6},
            {{0, 31, 33, 19}, {43, 45, 36}, {73, 75, 63}, {{130, 163}, {117, 164}, {124, 145}}, 0x00, 6},
            {{0, 19, 4, 31}, {36, 29, 43}, {63, 50, 73}, {{128, 145}, {116, 145}, {125, 163}}, 0x00, 6},
            {{0, 15, 10, 2}, {33, 31, 27}, {60, 56, 48}, {{128, 145}, {116, 145}, {125, 163}}, 0x00, 6},
            {{0, 2, 31, 4}, {27, 43, 29}, {48, 73, 50}, {{130, 163}, {117, 163}, {124, 145}}, 0x00, 6},
            {{0, 18, 16, 34}, {35, 34, 46}, {62, 61, 76}, {{113, 145}, {118, 176}, {100, 184}}, 0x00, 6},
            {{0, 29, 10, 22}, {42, 31, 38}, {72, 56, 65}, {{125, 163}, {116, 145}, {128, 145}}, 0x00, 6},
        },
        .prims09 = {
            {{7, 16, 18, 32}, {44, 35, 34, 30}, {74, 62, 61, 53}, {{123, 145}, {112, 145}, {119, 176}, {132, 173}}, 0x00, 6, {0, 0}},
            {{13, 23, 21, 3}, {28, 37, 39, 32}, {49, 64, 66, 58}, {{119, 176}, {112, 145}, {123, 145}, {132, 173}}, 0x00, 6, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 25942, -1930}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 78, .group_count_a = 4, .group_count_b = 1, .copy_out_count = 12, .copy_in_count = 10,
            .prim_count = {[4] = 22},
            .bbox = {
                {-4218, -2301, -2457, 0}, {4218, 2265, 3889, 0}, {-5079, -2301, 1061, 0},
                {-438, -2301, -4319, 0}, {541, -2301, 5910, 0}, {-5079, 2265, 1061, 0},
            },
        },
        .vertices = {
            {1854, -442, 3813, 0}, {-3689, 38, 2262, 0}, {240, -578, 3889, 0},
            {-1854, -442, 3813, 0}, {3689, 38, 2262, 0}, {-2986, 2265, -1366, 0},
            {-4219, 326, 321, 0}, {2986, 2265, -1366, 0}, {4219, 326, 321, 0},
            {397, 2234, -2457, 0}, {-397, 2234, -2457, 0}, {-240, -578, 3889, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 12}, {
            {1370, -2769, 2689, 0}, {-3066, -2202, 1589, 0}, {185, -2623, 3141, 0},
            {-1370, -2769, 2689, 0}, {3066, -2202, 1589, 0}, {-2337, -120, -3362, 0},
            {-3698, -760, -1589, 0}, {2337, -120, -3362, 0}, {3698, -760, -1589, 0},
            {431, -198, -4068, 0}, {-431, -198, -4068, 0}, {-185, -2623, 3141, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 2}, {
            {3066, -2202, 1589, 0}, {3698, -760, -1589, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 2}, {
            {-3066, -2202, 1589, 0}, {-3698, -760, -1589, 0},
        } },
        .group3 = { {{178, 102, 0, 0}, 2}, {
            {-2337, -120, -3362, 0}, {2337, -120, -3362, 0},
        } },
        .group4 = { {{127, 127, 127, 2}, 2}, {
            {539, -248, -5086, 0}, {-539, -248, -5086, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(11, 267), BAG2_COPY_OUT(3, 259),
            BAG2_COPY_OUT(1, 257), BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(5, 261),
            BAG2_COPY_OUT(10, 266), BAG2_COPY_OUT(9, 265), BAG2_COPY_OUT(7, 263),
            BAG2_COPY_OUT(8, 264), BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(0, 256),
        },
        .copy_in = {
            BAG2_COPY_IN(0, 12), BAG2_COPY_IN(4, 13), BAG2_COPY_IN(10, 14), BAG2_COPY_IN(18, 15),
            BAG2_COPY_IN(19, 16), BAG2_COPY_IN(21, 17), BAG2_COPY_IN(22, 18), BAG2_COPY_IN(23, 19),
            BAG2_COPY_IN(32, 20), BAG2_COPY_IN(15, 21),
        },
        .prims04 = {
            {{0, 12, 3, 11}, {47, 81, 89}, {0, 0}, {{112, 84}, {98, 67}, {110, 68}}, 0x00, 1},
            {{0, 15, 12, 0}, {62, 47, 78}, {0, 0}, {{127, 82}, {112, 84}, {126, 67}}, 0x00, 1},
            {{0, 4, 20, 15}, {90, 74, 62}, {0, 0}, {{138, 66}, {150, 84}, {141, 88}}, 0x00, 1},
            {{0, 20, 4, 8}, {74, 90, 91}, {0, 0}, {{150, 84}, {138, 66}, {149, 63}}, 0x00, 1},
            {{0, 13, 16, 7}, {50, 63, 85}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 5, 18, 14}, {83, 65, 56}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 1, 3, 17}, {79, 81, 64}, {0, 0}, {{85, 63}, {98, 67}, {97, 82}}, 0x00, 1},
            {{0, 18, 5, 6}, {65, 83, 84}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 6, 1, 19}, {93, 92, 66}, {0, 0}, {{81, 62}, {92, 64}, {78, 80}}, 0x00, 1},
            {{0, 17, 19, 1}, {64, 66, 92}, {0, 0}, {{89, 83}, {78, 80}, {92, 64}}, 0x00, 1},
            {{0, 21, 9, 10}, {60, 87, 88}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 10, 14, 21}, {88, 56, 60}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 21, 13, 9}, {60, 50, 87}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 10, 5, 14}, {88, 83, 56}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 2, 0, 12}, {80, 78, 47}, {0, 0}, {{114, 68}, {126, 67}, {112, 84}}, 0x00, 1},
            {{0, 12, 11, 2}, {47, 89, 80}, {0, 0}, {{112, 84}, {110, 68}, {114, 68}}, 0x00, 1},
            {{0, 8, 7, 16}, {86, 85, 63}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 13, 7, 9}, {50, 85, 87}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 15, 0, 4}, {62, 78, 82}, {0, 0}, {{127, 82}, {126, 67}, {143, 63}}, 0x00, 1},
            {{0, 6, 19, 18}, {84, 66, 65}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 16, 20, 8}, {63, 74, 86}, {0, 0}, {{130, 49}, {131, 44}, {126, 44}}, 0x00, 1},
            {{0, 3, 12, 17}, {81, 47, 64}, {0, 0}, {{98, 67}, {112, 84}, {97, 82}}, 0x00, 1},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4701, 553}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 98, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[4] = 19, [5] = 5},
            .bbox = {
                {-2546, -8485, -2473, 0}, {2874, 1679, 3020, 0}, {-3611, -8485, 1293, 0},
                {-778, -8485, -3432, 0}, {549, -8485, 3787, 0}, {-3611, 1679, 1293, 0},
            },
        },
        .vertices = {
            {754, -2600, 2821, 0}, {-937, -7423, -2136, 0}, {2584, -2211, -1417, 0},
            {373, -7014, 2821, 0}, {-732, -6991, 3020, 0}, {2875, -8441, -344, 0},
            {418, -7423, -2061, 0}, {2445, -1533, 624, 0}, {-1078, -3659, -2033, 0},
            {-2322, -5797, 299, 0}, {-1015, -3067, 2699, 0}, {1036, -3009, -2325, 0},
            {-2546, -8485, -70, 0}, {-2200, -2888, 892, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 10}, {
            {-2978, 286, -2797, 0}, {3338, 242, -2361, 0}, {3882, -311, -1270, 0},
            {1035, -296, -3952, 0}, {3716, 532, 1640, 0}, {-2188, -302, -3450, 0},
            {-3335, 601, -2300, 0}, {909, -155, -3991, 0}, {-3339, 593, -2297, 0},
            {-4091, -161, -109, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 9}, {
            {1287, 300, 3877, 0}, {1828, -25, 3665, 0}, {-2639, 0, 3133, 0}, {3837, 12, 1435, 0},
            {3716, 532, 1640, 0}, {-3524, -78, 2086, 0}, {-2051, -63, 3545, 0},
            {-3534, 11, 2070, 0}, {-4091, -161, -109, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(4, 516), BAG2_COPY_OUT(12, 524),
            BAG2_COPY_OUT(1, 513), BAG2_COPY_OUT(6, 518), BAG2_COPY_OUT(5, 517),
        },
        .copy_in = {
            BAG2_COPY_IN(6, 14), BAG2_COPY_IN(7, 15), BAG2_COPY_IN(8, 16), BAG2_COPY_IN(16, 17),
            BAG2_COPY_IN(35, 18), BAG2_COPY_IN(9, 19), BAG2_COPY_IN(5, 20),
        },
        .prims04 = {
            {{0, 8, 11, 16}, {103, 105, 54}, {0, 0}, {{3, 45}, {5, 41}, {4, 21}}, 0x00, 4},
            {{0, 13, 20, 10}, {116, 51, 114}, {0, 0}, {{13, 35}, {18, 14}, {23, 37}}, 0x00, 4},
            {{0, 16, 11, 2}, {54, 105, 99}, {0, 0}, {{4, 21}, {5, 41}, {7, 36}}, 0x00, 4},
            {{0, 12, 9, 4}, {115, 113, 110}, {0, 0}, {{10, 85}, {12, 61}, {25, 72}}, 0x00, 4},
            {{0, 9, 12, 1}, {104, 106, 98}, {0, 0}, {{1, 66}, {1, 89}, {3, 80}}, 0x00, 4},
            {{0, 13, 1, 8}, {107, 98, 103}, {0, 0}, {{1, 41}, {4, 78}, {3, 45}}, 0x00, 4},
            {{0, 0, 10, 20}, {108, 114, 51}, {0, 0}, {{38, 33}, {23, 37}, {18, 14}}, 0x00, 4},
            {{0, 19, 18, 13}, {55, 77, 107}, {0, 0}, {{2, 22}, {1, 24}, {1, 41}}, 0x00, 4},
            {{0, 20, 17, 0}, {51, 61, 108}, {0, 0}, {{18, 14}, {35, 0}, {38, 33}}, 0x00, 4},
            {{0, 14, 2, 7}, {52, 99, 102}, {0, 0}, {{7, 6}, {7, 36}, {7, 31}}, 0x00, 4},
            {{0, 7, 2, 5}, {102, 99, 100}, {0, 0}, {{5, 37}, {7, 36}, {7, 87}}, 0x00, 4},
            {{0, 13, 18, 20}, {107, 77, 51}, {0, 0}, {{1, 41}, {1, 24}, {2, 22}}, 0x00, 4},
            {{0, 7, 0, 17}, {112, 108, 61}, {0, 0}, {{52, 23}, {38, 33}, {35, 0}}, 0x00, 4},
            {{0, 17, 15, 7}, {61, 53, 102}, {0, 0}, {{4, 8}, {6, 4}, {7, 31}}, 0x00, 4},
            {{0, 1, 13, 9}, {98, 107, 104}, {0, 0}, {{4, 78}, {1, 41}, {1, 66}}, 0x00, 4},
            {{0, 2, 14, 16}, {99, 52, 54}, {0, 0}, {{7, 36}, {7, 6}, {4, 21}}, 0x00, 4},
            {{0, 16, 19, 8}, {54, 55, 103}, {0, 0}, {{4, 21}, {2, 22}, {3, 45}}, 0x00, 4},
            {{0, 7, 15, 14}, {102, 53, 52}, {0, 0}, {{7, 31}, {6, 4}, {7, 6}}, 0x00, 4},
            {{0, 8, 19, 13}, {103, 55, 107}, {0, 0}, {{2, 48}, {2, 22}, {1, 41}}, 0x00, 4},
        },
        .prims05 = {
            {{1, 6, 11, 8}, {103, 105, 101, 98}, {{3, 45}, {5, 41}, {4, 80}, {3, 80}}, 0x00, 4, {0, 0}},
            {{0, 7, 5, 3}, {109, 111, 112, 108}, {{35, 72}, {56, 84}, {52, 23}, {38, 33}}, 0x00, 4, {0, 0}},
            {{13, 10, 4, 9}, {113, 110, 114, 116}, {{12, 61}, {25, 72}, {23, 37}, {13, 35}}, 0x00, 4, {0, 0}},
            {{4, 10, 0, 3}, {109, 108, 114, 110}, {{35, 72}, {38, 33}, {23, 37}, {25, 72}}, 0x00, 4, {0, 0}},
            {{11, 6, 5, 2}, {99, 100, 101, 105}, {{7, 36}, {7, 87}, {4, 80}, {5, 41}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {2420, -1212, 37}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 117, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[4] = 19, [5] = 5},
            .bbox = {
                {-2546, -8485, -3020, 0}, {2874, 1679, 2473, 0}, {-3611, -8485, -1293, 0},
                {549, -8485, -3787, 0}, {-778, -8485, 3432, 0}, {-3611, 1679, -1293, 0},
            },
        },
        .vertices = {
            {754, -2600, -2821, 0}, {-937, -7423, 2136, 0}, {2584, -2211, 1417, 0},
            {373, -7014, -2821, 0}, {-732, -6991, -3020, 0}, {2875, -8441, 344, 0},
            {418, -7423, 2061, 0}, {2445, -1533, -624, 0}, {-1078, -3659, 2033, 0},
            {-2322, -5797, -299, 0}, {-1015, -3067, -2699, 0}, {1036, -3009, 2325, 0},
            {-2546, -8485, 70, 0}, {-2200, -2888, -892, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 10}, {
            {-2978, 286, 2797, 0}, {3338, 242, 2361, 0}, {3882, -311, 1270, 0},
            {1035, -296, 3952, 0}, {3716, 532, -1640, 0}, {-2188, -302, 3450, 0},
            {-3335, 601, 2300, 0}, {909, -155, 3991, 0}, {-3339, 593, 2297, 0},
            {-4091, -161, 109, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 9}, {
            {1287, 300, -3877, 0}, {1828, -25, -3665, 0}, {-2639, 0, -3133, 0},
            {3837, 12, -1435, 0}, {3716, 532, -1640, 0}, {-3524, -78, -2086, 0},
            {-2051, -63, -3545, 0}, {-3534, 11, -2070, 0}, {-4091, -161, 109, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(4, 772), BAG2_COPY_OUT(12, 780),
            BAG2_COPY_OUT(1, 769), BAG2_COPY_OUT(6, 774), BAG2_COPY_OUT(5, 773),
        },
        .copy_in = {
            BAG2_COPY_IN(12, 14), BAG2_COPY_IN(13, 15), BAG2_COPY_IN(14, 16), BAG2_COPY_IN(3, 17),
            BAG2_COPY_IN(26, 18), BAG2_COPY_IN(27, 19), BAG2_COPY_IN(28, 20),
        },
        .prims04 = {
            {{0, 16, 11, 8}, {59, 124, 122}, {0, 0}, {{4, 21}, {5, 41}, {3, 45}}, 0x00, 4},
            {{0, 10, 20, 13}, {133, 71, 135}, {0, 0}, {{23, 37}, {18, 14}, {13, 35}}, 0x00, 4},
            {{0, 2, 11, 16}, {118, 124, 59}, {0, 0}, {{7, 36}, {5, 41}, {4, 21}}, 0x00, 4},
            {{0, 4, 9, 12}, {129, 132, 134}, {0, 0}, {{25, 72}, {12, 61}, {10, 85}}, 0x00, 4},
            {{0, 1, 12, 9}, {117, 125, 123}, {0, 0}, {{3, 80}, {1, 89}, {1, 66}}, 0x00, 4},
            {{0, 8, 1, 13}, {122, 117, 126}, {0, 0}, {{3, 45}, {4, 78}, {1, 41}}, 0x00, 4},
            {{0, 20, 10, 0}, {71, 133, 127}, {0, 0}, {{18, 14}, {23, 37}, {38, 33}}, 0x00, 4},
            {{0, 13, 18, 19}, {126, 69, 70}, {0, 0}, {{1, 41}, {1, 24}, {2, 22}}, 0x00, 4},
            {{0, 0, 17, 20}, {127, 49, 71}, {0, 0}, {{38, 33}, {35, 0}, {18, 14}}, 0x00, 4},
            {{0, 7, 2, 14}, {121, 118, 57}, {0, 0}, {{7, 31}, {7, 36}, {7, 6}}, 0x00, 4},
            {{0, 5, 2, 7}, {119, 118, 121}, {0, 0}, {{7, 87}, {7, 36}, {5, 37}}, 0x00, 4},
            {{0, 20, 18, 13}, {71, 69, 126}, {0, 0}, {{2, 22}, {1, 24}, {1, 41}}, 0x00, 4},
            {{0, 17, 0, 7}, {49, 127, 131}, {0, 0}, {{35, 0}, {38, 33}, {52, 23}}, 0x00, 4},
            {{0, 7, 15, 17}, {121, 58, 49}, {0, 0}, {{7, 31}, {6, 4}, {4, 8}}, 0x00, 4},
            {{0, 9, 13, 1}, {123, 126, 117}, {0, 0}, {{1, 66}, {1, 41}, {4, 78}}, 0x00, 4},
            {{0, 16, 14, 2}, {59, 57, 118}, {0, 0}, {{4, 21}, {7, 6}, {7, 36}}, 0x00, 4},
            {{0, 8, 19, 16}, {122, 70, 59}, {0, 0}, {{3, 45}, {2, 22}, {4, 21}}, 0x00, 4},
            {{0, 14, 15, 7}, {57, 58, 121}, {0, 0}, {{7, 6}, {6, 4}, {7, 31}}, 0x00, 4},
            {{0, 13, 19, 8}, {126, 70, 122}, {0, 0}, {{1, 41}, {2, 22}, {2, 48}}, 0x00, 4},
        },
        .prims05 = {
            {{1, 8, 11, 6}, {120, 124, 122, 117}, {{4, 80}, {5, 41}, {3, 45}, {3, 80}}, 0x00, 4, {0, 0}},
            {{0, 3, 5, 7}, {131, 130, 128, 127}, {{52, 23}, {56, 84}, {35, 72}, {38, 33}}, 0x00, 4, {0, 0}},
            {{13, 9, 4, 10}, {133, 129, 132, 135}, {{23, 37}, {25, 72}, {12, 61}, {13, 35}}, 0x00, 4, {0, 0}},
            {{4, 3, 0, 10}, {133, 127, 128, 129}, {{23, 37}, {38, 33}, {35, 72}, {25, 72}}, 0x00, 4, {0, 0}},
            {{11, 2, 5, 6}, {120, 119, 118, 124}, {{4, 80}, {7, 87}, {7, 36}, {5, 41}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-2420, -1212, 37}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 136, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 18, [5] = 6},
            .bbox = {
                {-2979, -13045, -3152, 0}, {4708, 1451, 4527, 0}, {-4896, -13045, 527, 0},
                {-44, -13045, -3869, 0}, {-22, -13045, 5904, 0}, {-4896, 1451, 527, 0},
            },
        },
        .vertices = {
            {-753, -9095, -2413, 0}, {495, -3038, 3035, 0}, {302, -2241, -2650, 0},
            {-839, -2220, -2881, 0}, {504, 426, -2913, 0}, {-836, 431, -3153, 0},
            {4709, -12731, 1535, 0}, {2811, -1576, 788, 0}, {1593, -8767, 4439, 0},
            {-1088, -3057, 3117, 0}, {1457, -9077, -2213, 0}, {-2979, -10915, 853, 0},
            {-2251, -3701, 392, 0}, {-2948, -13045, 956, 0}, {-1271, -8736, 4527, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 9}, {
            {1638, 900, 3645, 0}, {3196, 709, 2461, 0}, {2739, 832, 2930, 0}, {2011, 1038, 3414, 0},
            {-2493, 614, 3191, 0}, {-4074, 157, -397, 0}, {-4057, -37, -562, 0},
            {-3720, 28, 1713, 0}, {-2903, 593, 2828, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 9}, {
            {-2848, -97, -2943, 0}, {2425, -265, -3290, 0}, {-1885, -364, -3618, 0},
            {3261, 391, -2448, 0}, {3299, 102, -2425, 0}, {2528, 203, -3217, 0},
            {-4074, 157, -397, 0}, {-4057, -37, -562, 0}, {-3339, -163, -2367, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {2425, -265, -3290, 0}, {-2698, -340, -3063, 0}, {2240, 337, -3413, 0},
            {-1803, 352, -3661, 0}, {3299, 102, -2425, 0}, {-4057, -37, -562, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 1034), BAG2_COPY_OUT(0, 1024), BAG2_COPY_OUT(13, 1037),
            BAG2_COPY_OUT(14, 1038), BAG2_COPY_OUT(8, 1032), BAG2_COPY_OUT(6, 1030),
        },
        .copy_in = {
            BAG2_COPY_IN(769, 15), BAG2_COPY_IN(771, 16), BAG2_COPY_IN(772, 17),
            BAG2_COPY_IN(773, 18), BAG2_COPY_IN(774, 19), BAG2_COPY_IN(780, 20),
        },
        .prims04 = {
            {{0, 1, 19, 18}, {136, 120, 130}, {0, 0}, {{8, 107}, {8, 103}, {13, 104}}, 0x00, 4},
            {{0, 0, 3, 12}, {145, 147, 152}, {0, 0}, {{25, 145}, {25, 98}, {13, 108}}, 0x00, 4},
            {{0, 20, 5, 17}, {134, 157, 129}, {0, 0}, {{11, 83}, {26, 80}, {25, 72}}, 0x00, 4},
            {{0, 20, 15, 9}, {134, 117, 140}, {0, 0}, {{3, 104}, {6, 103}, {5, 107}}, 0x00, 4},
            {{0, 1, 18, 7}, {136, 130, 138}, {0, 0}, {{8, 107}, {13, 104}, {13, 105}}, 0x00, 4},
            {{0, 16, 4, 18}, {128, 156, 130}, {0, 0}, {{34, 72}, {33, 80}, {56, 83}}, 0x00, 4},
            {{0, 7, 8, 1}, {138, 139, 136}, {0, 0}, {{13, 105}, {10, 112}, {8, 107}}, 0x00, 4},
            {{0, 3, 20, 12}, {155, 134, 159}, {0, 0}, {{25, 98}, {11, 83}, {13, 108}}, 0x00, 4},
            {{0, 13, 11, 14}, {143, 141, 144}, {0, 0}, {{2, 116}, {2, 114}, {5, 112}}, 0x00, 4},
            {{0, 7, 2, 10}, {149, 146, 150}, {0, 0}, {{59, 91}, {29, 98}, {29, 145}}, 0x00, 4},
            {{0, 11, 13, 0}, {151, 153, 145}, {0, 0}, {{7, 155}, {6, 163}, {25, 145}}, 0x00, 4},
            {{0, 18, 4, 2}, {130, 156, 154}, {0, 0}, {{56, 83}, {33, 80}, {33, 98}}, 0x00, 4},
            {{0, 10, 6, 7}, {150, 148, 149}, {0, 0}, {{29, 145}, {58, 163}, {59, 91}}, 0x00, 4},
            {{0, 12, 11, 0}, {152, 151, 145}, {0, 0}, {{13, 108}, {7, 155}, {25, 145}}, 0x00, 4},
            {{0, 12, 20, 9}, {142, 134, 140}, {0, 0}, {{3, 107}, {3, 104}, {5, 107}}, 0x00, 4},
            {{0, 7, 18, 2}, {158, 130, 154}, {0, 0}, {{56, 92}, {56, 83}, {33, 98}}, 0x00, 4},
            {{0, 7, 6, 8}, {138, 137, 139}, {0, 0}, {{13, 105}, {16, 115}, {10, 112}}, 0x00, 4},
            {{0, 3, 5, 20}, {155, 157, 134}, {0, 0}, {{25, 98}, {26, 80}, {11, 83}}, 0x00, 4},
        },
        .prims05 = {
            {{9, 1, 8, 14}, {144, 139, 136, 140}, {{5, 112}, {10, 112}, {8, 107}, {5, 107}}, 0x00, 4, {0, 0}},
            {{9, 14, 11, 12}, {142, 141, 144, 140}, {{3, 107}, {2, 114}, {5, 112}, {5, 107}}, 0x00, 4, {0, 0}},
            {{16, 17, 5, 4}, {156, 157, 129, 128}, {{33, 80}, {26, 80}, {25, 72}, {34, 72}}, 0x00, 4, {0, 0}},
            {{2, 3, 0, 10}, {150, 145, 147, 146}, {{29, 145}, {25, 145}, {25, 98}, {29, 98}}, 0x00, 4, {0, 0}},
            {{19, 1, 9, 15}, {117, 140, 136, 120}, {{6, 103}, {5, 107}, {8, 107}, {8, 103}}, 0x00, 4, {0, 0}},
            {{3, 2, 4, 5}, {157, 156, 154, 155}, {{26, 80}, {33, 80}, {33, 98}, {25, 98}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {45, -8443, -147}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 30, .normal_base = 160, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 5, [4] = 20, [5] = 7, [6] = 4, [7] = 8},
            .bbox = {
                {-3552, -4066, -7774, 0}, {4104, 3493, 4286, 0}, {-3725, -4066, -7716, 0},
                {3912, -4066, -7904, 0}, {-3430, -4066, 4322, 0}, {-3725, 3493, -7716, 0},
            },
        },
        .vertices = {
            {2148, -78, -5991, 0}, {1679, -2091, 4174, 0}, {1975, -4067, -7422, 0},
            {3643, -3305, -104, 0}, {-1313, -4061, -7771, 0}, {1639, -4051, 3139, 0},
            {3672, -4056, -4160, 0}, {-2655, -4059, -5129, 0}, {3200, -4047, 765, 0},
            {-2911, -4057, -938, 0}, {3663, -4048, -964, 0}, {2326, -1291, -7300, 0},
            {1944, -2559, -7447, 0}, {3617, -2677, -4169, 0}, {1328, -467, 3141, 0},
            {1979, -306, -4014, 0}, {-1459, -78, -4606, 0}, {3627, -2667, -433, 0},
            {1775, -2608, 3118, 0}, {-1982, -2091, 4287, 0}, {-1906, -2609, 3274, 0},
            {-3047, -2680, -983, 0}, {-1834, -4051, 3308, 0}, {-3022, -3316, -115, 0},
            {-2664, -4055, 735, 0}, {-1696, 78, -6284, 0}, {-1379, -2554, -7774, 0},
            {-2756, -2551, -5093, 0}, {-1674, -1286, -7685, 0}, {-1435, -486, 3223, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 12}, {
            {2295, 3291, -823, 0}, {2496, 1243, -3001, 0}, {2292, -123, -3393, 0},
            {3957, 854, -623, 0}, {3144, 2171, -1475, 0}, {-3186, 2509, -575, 0},
            {4053, -122, 581, 0}, {-4088, -249, 66, 0}, {-2221, 3310, -942, 0},
            {-1953, -166, -3597, 0}, {-4001, 482, -731, 0}, {-2160, 1233, -3254, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 4}, {
            {3144, 2171, -1475, 0}, {-3075, 1062, -2489, 0}, {4053, -122, 581, 0},
            {-4088, -249, 66, 0},
        } },
        .group2 = { {{63, 63, 63, 0}, 5}, {
            {8, -3072, 2709, 0}, {4, -4096, 1, 0}, {3, -4096, 6, 0}, {-2, -4096, 9, 0},
            {14, -3104, -2673, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 8}, {
            {2617, -852, 3034, 0}, {1664, 1408, 3468, 0}, {4053, -122, 581, 0},
            {2569, -1317, 2906, 0}, {-3043, -847, 2608, 0}, {-3433, -1568, 1591, 0},
            {-4088, -249, 66, 0}, {-1968, 1330, 3337, 0},
        } },
        .group4 = { {{102, 102, 102, 0}, 20}, {
            {2308, 36, -3384, 0}, {3952, 318, 1028, 0}, {-1956, -125, -3597, 0},
            {2080, 13, 3529, 0}, {3979, 117, -963, 0}, {-3945, -230, -1078, 0},
            {3489, -50, 2144, 0}, {-4073, -339, -265, 0}, {4094, 142, 3, 0}, {2292, -123, -3393, 0},
            {3957, 854, -623, 0}, {4053, -122, 581, 0}, {2569, -1317, 2906, 0},
            {-2647, -1213, 2881, 0}, {-4088, -249, 66, 0}, {-2316, -104, 3377, 0},
            {-4033, 192, 690, 0}, {-3879, -239, 1294, 0}, {-1953, -166, -3597, 0},
            {-4001, 482, -731, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1024, 30), BAG2_COPY_IN(1030, 31), BAG2_COPY_IN(1032, 32),
            BAG2_COPY_IN(1034, 33), BAG2_COPY_IN(1037, 34), BAG2_COPY_IN(1038, 35),
        },
        .prims01 = {
            {{9, 23, 3, 10}, 176, {0, 0}},
            {{5, 8, 24, 22}, 177, {0, 0}},
            {{6, 7, 9, 10}, 178, {0, 0}},
            {{4, 7, 6, 2}, 179, {0, 0}},
            {{24, 8, 3, 23}, 180, {0, 0}},
        },
        .prims04 = {
            {{0, 27, 26, 28}, {170, 169, 171}, {0, 0}, {{7, 239}, {13, 252}, {13, 250}}, 0x00, 11},
            {{0, 17, 31, 15}, {174, 148, 172}, {0, 0}, {{48, 160}, {55, 155}, {27, 162}}, 0x00, 4},
            {{0, 33, 15, 31}, {150, 172, 148}, {0, 0}, {{32, 148}, {27, 162}, {55, 155}}, 0x00, 4},
            {{0, 27, 25, 16}, {170, 168, 165}, {0, 0}, {{7, 239}, {12, 241}, {14, 233}}, 0x00, 11},
            {{0, 21, 34, 19}, {187, 153, 185}, {0, 0}, {{3, 113}, {2, 110}, {5, 112}}, 0x00, 4},
            {{0, 28, 25, 27}, {171, 168, 170}, {0, 0}, {{13, 250}, {12, 241}, {7, 239}}, 0x00, 11},
            {{0, 31, 14, 32}, {148, 182, 139}, {0, 0}, {{16, 109}, {11, 109}, {10, 103}}, 0x00, 4},
            {{0, 31, 1, 14}, {148, 181, 182}, {0, 0}, {{16, 109}, {12, 112}, {11, 109}}, 0x00, 4},
            {{0, 13, 0, 11}, {163, 160, 161}, {0, 0}, {{41, 235}, {33, 240}, {34, 248}}, 0x00, 11},
            {{0, 15, 13, 17}, {164, 163, 166}, {0, 0}, {{13, 250}, {12, 241}, {7, 239}}, 0x00, 11},
            {{0, 29, 19, 34}, {188, 185, 153}, {0, 0}, {{6, 109}, {5, 112}, {2, 110}}, 0x00, 4},
            {{0, 19, 20, 21}, {185, 186, 187}, {0, 0}, {{5, 112}, {5, 113}, {3, 113}}, 0x00, 4},
            {{0, 13, 15, 0}, {163, 164, 160}, {0, 0}, {{41, 235}, {32, 230}, {33, 240}}, 0x00, 11},
            {{0, 17, 18, 1}, {183, 184, 181}, {0, 0}, {{15, 113}, {12, 113}, {12, 112}}, 0x00, 4},
            {{0, 1, 31, 17}, {181, 148, 183}, {0, 0}, {{12, 112}, {16, 109}, {15, 113}}, 0x00, 4},
            {{0, 16, 21, 27}, {165, 167, 170}, {0, 0}, {{13, 250}, {12, 241}, {7, 239}}, 0x00, 11},
            {{0, 11, 12, 13}, {161, 162, 163}, {0, 0}, {{34, 248}, {34, 252}, {41, 235}}, 0x00, 11},
            {{0, 34, 16, 30}, {153, 173, 145}, {0, 0}, {{12, 158}, {25, 161}, {25, 148}}, 0x00, 4},
            {{0, 16, 34, 21}, {173, 153, 175}, {0, 0}, {{25, 161}, {12, 158}, {14, 162}}, 0x00, 4},
            {{0, 35, 29, 34}, {144, 188, 153}, {0, 0}, {{5, 103}, {6, 109}, {2, 110}}, 0x00, 4},
        },
        .prims05 = {
            {{14, 29, 35, 32}, {139, 144, 188, 182}, {{10, 103}, {5, 103}, {6, 109}, {11, 109}}, 0x00, 4, {0, 0}},
            {{0, 25, 28, 11}, {161, 171, 168, 160}, {{34, 248}, {13, 250}, {12, 241}, {33, 240}}, 0x00, 11, {0, 0}},
            {{29, 14, 1, 19}, {185, 181, 182, 188}, {{5, 112}, {12, 112}, {11, 109}, {6, 109}}, 0x00, 4, {0, 0}},
            {{30, 16, 15, 33}, {150, 172, 173, 145}, {{32, 148}, {27, 162}, {25, 161}, {25, 148}}, 0x00, 4, {0, 0}},
            {{16, 25, 0, 15}, {164, 160, 168, 165}, {{32, 230}, {33, 240}, {12, 241}, {14, 233}}, 0x00, 11, {0, 0}},
            {{19, 1, 18, 20}, {186, 184, 181, 185}, {{5, 113}, {12, 113}, {12, 112}, {5, 112}}, 0x00, 4, {0, 0}},
            {{26, 12, 11, 28}, {171, 161, 162, 169}, {{13, 250}, {34, 248}, {34, 252}, {13, 252}}, 0x00, 11, {0, 0}},
        },
        .prims06 = {
            {{0, 23, 21, 20}, {205, 203, 202}, {0, 0}},
            {{0, 9, 7, 27}, {196, 194, 208}, {0, 0}},
            {{0, 3, 17, 13}, {190, 200, 199}, {0, 0}},
            {{0, 18, 17, 3}, {201, 200, 190}, {0, 0}},
        },
        .prims07 = {
            {{4, 26, 27, 7}, {194, 208, 207, 191}},
            {{4, 2, 12, 26}, {207, 198, 189, 191}},
            {{6, 13, 12, 2}, {189, 198, 199, 193}},
            {{10, 3, 13, 6}, {193, 199, 190, 197}},
            {{5, 22, 20, 18}, {201, 202, 204, 192}},
            {{24, 23, 20, 22}, {204, 202, 205, 206}},
            {{23, 9, 27, 21}, {203, 208, 196, 205}},
            {{8, 5, 18, 3}, {190, 201, 192, 195}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {604, -12229, 1602}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 209, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 18, [5] = 6},
            .bbox = {
                {-2979, -13045, -4527, 0}, {4708, 1451, 3152, 0}, {-4896, -13045, -527, 0},
                {-22, -13045, -5904, 0}, {-44, -13045, 3869, 0}, {-4896, 1451, -527, 0},
            },
        },
        .vertices = {
            {-753, -9095, 2413, 0}, {495, -3038, -3035, 0}, {302, -2241, 2650, 0},
            {-839, -2220, 2881, 0}, {504, 426, 2913, 0}, {-836, 431, 3153, 0},
            {4709, -12731, -1535, 0}, {2811, -1576, -788, 0}, {1593, -8767, -4439, 0},
            {-1088, -3057, -3117, 0}, {1457, -9077, 2213, 0}, {-2979, -10915, -853, 0},
            {-2251, -3701, -392, 0}, {-2948, -13045, -956, 0}, {-1271, -8736, -4527, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 9}, {
            {1638, 900, -3645, 0}, {3196, 709, -2461, 0}, {2739, 832, -2930, 0},
            {2011, 1038, -3414, 0}, {-2493, 614, -3191, 0}, {-4074, 157, 397, 0},
            {-4057, -37, 562, 0}, {-3720, 28, -1713, 0}, {-2903, 593, -2828, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 9}, {
            {-2848, -97, 2943, 0}, {2425, -265, 3290, 0}, {-1885, -364, 3618, 0},
            {3261, 391, 2448, 0}, {3299, 102, 2425, 0}, {2528, 203, 3217, 0}, {-4074, 157, 397, 0},
            {-4057, -37, 562, 0}, {-3339, -163, 2367, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {2425, -265, 3290, 0}, {-2698, -340, 3063, 0}, {2240, 337, 3413, 0},
            {-1803, 352, 3661, 0}, {3299, 102, 2425, 0}, {-4057, -37, 562, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 1546), BAG2_COPY_OUT(0, 1536), BAG2_COPY_OUT(13, 1549),
            BAG2_COPY_OUT(14, 1550), BAG2_COPY_OUT(8, 1544), BAG2_COPY_OUT(6, 1542),
        },
        .copy_in = {
            BAG2_COPY_IN(513, 15), BAG2_COPY_IN(515, 16), BAG2_COPY_IN(516, 17),
            BAG2_COPY_IN(517, 18), BAG2_COPY_IN(518, 19), BAG2_COPY_IN(524, 20),
        },
        .prims04 = {
            {{0, 18, 19, 1}, {111, 101, 209}, {0, 0}, {{13, 104}, {8, 103}, {8, 107}}, 0x00, 4},
            {{0, 12, 3, 0}, {225, 220, 218}, {0, 0}, {{13, 108}, {25, 98}, {25, 145}}, 0x00, 4},
            {{0, 17, 5, 20}, {110, 230, 115}, {0, 0}, {{25, 72}, {26, 80}, {11, 83}}, 0x00, 4},
            {{0, 9, 15, 20}, {213, 98, 115}, {0, 0}, {{5, 107}, {6, 103}, {3, 104}}, 0x00, 4},
            {{0, 7, 18, 1}, {211, 111, 209}, {0, 0}, {{13, 105}, {13, 104}, {8, 107}}, 0x00, 4},
            {{0, 18, 4, 16}, {111, 229, 109}, {0, 0}, {{56, 83}, {33, 80}, {34, 72}}, 0x00, 4},
            {{0, 1, 8, 7}, {209, 212, 211}, {0, 0}, {{8, 107}, {10, 112}, {13, 105}}, 0x00, 4},
            {{0, 12, 20, 3}, {232, 115, 228}, {0, 0}, {{13, 108}, {11, 83}, {25, 98}}, 0x00, 4},
            {{0, 14, 11, 13}, {217, 214, 216}, {0, 0}, {{5, 112}, {2, 114}, {2, 116}}, 0x00, 4},
            {{0, 10, 2, 7}, {223, 219, 222}, {0, 0}, {{29, 145}, {29, 98}, {59, 91}}, 0x00, 4},
            {{0, 0, 13, 11}, {218, 226, 224}, {0, 0}, {{25, 145}, {6, 163}, {7, 155}}, 0x00, 4},
            {{0, 2, 4, 18}, {227, 229, 111}, {0, 0}, {{33, 98}, {33, 80}, {56, 83}}, 0x00, 4},
            {{0, 7, 6, 10}, {222, 221, 223}, {0, 0}, {{59, 91}, {58, 163}, {29, 145}}, 0x00, 4},
            {{0, 0, 11, 12}, {218, 224, 225}, {0, 0}, {{25, 145}, {7, 155}, {13, 108}}, 0x00, 4},
            {{0, 9, 20, 12}, {213, 115, 215}, {0, 0}, {{5, 107}, {3, 104}, {3, 107}}, 0x00, 4},
            {{0, 2, 18, 7}, {227, 111, 231}, {0, 0}, {{33, 98}, {56, 83}, {56, 92}}, 0x00, 4},
            {{0, 8, 6, 7}, {212, 210, 211}, {0, 0}, {{10, 112}, {16, 115}, {13, 105}}, 0x00, 4},
            {{0, 20, 5, 3}, {115, 230, 228}, {0, 0}, {{11, 83}, {26, 80}, {25, 98}}, 0x00, 4},
        },
        .prims05 = {
            {{9, 14, 8, 1}, {209, 212, 217, 213}, {{8, 107}, {10, 112}, {5, 112}, {5, 107}}, 0x00, 4, {0, 0}},
            {{9, 12, 11, 14}, {217, 214, 215, 213}, {{5, 112}, {2, 114}, {3, 107}, {5, 107}}, 0x00, 4, {0, 0}},
            {{16, 4, 5, 17}, {110, 230, 229, 109}, {{25, 72}, {26, 80}, {33, 80}, {34, 72}}, 0x00, 4, {0, 0}},
            {{2, 10, 0, 3}, {220, 218, 223, 219}, {{25, 98}, {25, 145}, {29, 145}, {29, 98}}, 0x00, 4, {0, 0}},
            {{19, 15, 9, 1}, {209, 213, 98, 101}, {{8, 107}, {5, 107}, {6, 103}, {8, 103}}, 0x00, 4, {0, 0}},
            {{3, 5, 4, 2}, {227, 229, 230, 228}, {{33, 98}, {33, 80}, {26, 80}, {25, 98}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {45, -8443, 147}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 30, .normal_base = 233, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 5, [4] = 20, [5] = 7, [6] = 4, [7] = 8},
            .bbox = {
                {-3552, -4066, -4286, 0}, {4104, 3493, 7774, 0}, {-3725, -4066, 7716, 0},
                {-3430, -4066, -4322, 0}, {3912, -4066, 7904, 0}, {-3725, 3493, 7716, 0},
            },
        },
        .vertices = {
            {2148, -78, 5991, 0}, {1679, -2091, -4174, 0}, {1975, -4067, 7422, 0},
            {3643, -3305, 104, 0}, {-1313, -4061, 7771, 0}, {1639, -4051, -3139, 0},
            {3672, -4056, 4160, 0}, {-2655, -4059, 5129, 0}, {3200, -4047, -765, 0},
            {-2911, -4057, 938, 0}, {3663, -4048, 964, 0}, {2326, -1291, 7300, 0},
            {1944, -2559, 7447, 0}, {3617, -2677, 4169, 0}, {1328, -467, -3141, 0},
            {1979, -306, 4014, 0}, {-1459, -78, 4606, 0}, {3627, -2667, 433, 0},
            {1775, -2608, -3118, 0}, {-1982, -2091, -4287, 0}, {-1906, -2609, -3274, 0},
            {-3047, -2680, 983, 0}, {-1834, -4051, -3308, 0}, {-3022, -3316, 115, 0},
            {-2664, -4055, -735, 0}, {-1696, 78, 6284, 0}, {-1379, -2554, 7774, 0},
            {-2756, -2551, 5093, 0}, {-1674, -1286, 7685, 0}, {-1435, -486, -3223, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 12}, {
            {2295, 3291, 823, 0}, {2496, 1243, 3001, 0}, {2292, -123, 3393, 0}, {3957, 854, 623, 0},
            {3144, 2171, 1475, 0}, {-3186, 2509, 575, 0}, {4053, -122, -581, 0},
            {-4088, -249, -66, 0}, {-2221, 3310, 942, 0}, {-1953, -166, 3597, 0},
            {-4001, 482, 731, 0}, {-2160, 1233, 3254, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 4}, {
            {3144, 2171, 1475, 0}, {-3075, 1062, 2489, 0}, {4053, -122, -581, 0},
            {-4088, -249, -66, 0},
        } },
        .group2 = { {{63, 63, 63, 0}, 5}, {
            {8, -3072, -2709, 0}, {4, -4096, -1, 0}, {3, -4096, -6, 0}, {-2, -4096, -9, 0},
            {14, -3104, 2673, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 8}, {
            {2617, -852, -3034, 0}, {1664, 1408, -3468, 0}, {4053, -122, -581, 0},
            {2569, -1317, -2906, 0}, {-3043, -847, -2608, 0}, {-3433, -1568, -1591, 0},
            {-4088, -249, -66, 0}, {-1968, 1330, -3337, 0},
        } },
        .group4 = { {{102, 102, 102, 0}, 20}, {
            {2308, 36, 3384, 0}, {3952, 318, -1028, 0}, {-1956, -125, 3597, 0},
            {2080, 13, -3529, 0}, {3979, 117, 963, 0}, {-3945, -230, 1078, 0},
            {3489, -50, -2144, 0}, {-4073, -339, 265, 0}, {4094, 142, -3, 0}, {2292, -123, 3393, 0},
            {3957, 854, 623, 0}, {4053, -122, -581, 0}, {2569, -1317, -2906, 0},
            {-2647, -1213, -2881, 0}, {-4088, -249, -66, 0}, {-2316, -104, -3377, 0},
            {-4033, 192, -690, 0}, {-3879, -239, -1294, 0}, {-1953, -166, 3597, 0},
            {-4001, 482, 731, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1536, 30), BAG2_COPY_IN(1542, 31), BAG2_COPY_IN(1544, 32),
            BAG2_COPY_IN(1546, 33), BAG2_COPY_IN(1549, 34), BAG2_COPY_IN(1550, 35),
        },
        .prims01 = {
            {{9, 10, 3, 23}, 249, {0, 0}},
            {{5, 22, 24, 8}, 250, {0, 0}},
            {{6, 10, 9, 7}, 251, {0, 0}},
            {{4, 2, 6, 7}, 252, {0, 0}},
            {{24, 23, 3, 8}, 253, {0, 0}},
        },
        .prims04 = {
            {{0, 28, 26, 27}, {244, 242, 243}, {0, 0}, {{13, 250}, {13, 252}, {7, 239}}, 0x00, 11},
            {{0, 15, 31, 17}, {245, 221, 247}, {0, 0}, {{27, 162}, {55, 155}, {48, 160}}, 0x00, 4},
            {{0, 31, 15, 33}, {221, 245, 223}, {0, 0}, {{55, 155}, {27, 162}, {32, 148}}, 0x00, 4},
            {{0, 16, 25, 27}, {238, 241, 243}, {0, 0}, {{14, 233}, {12, 241}, {7, 239}}, 0x00, 11},
            {{0, 19, 34, 21}, {258, 226, 260}, {0, 0}, {{5, 112}, {2, 110}, {3, 113}}, 0x00, 4},
            {{0, 27, 25, 28}, {243, 241, 244}, {0, 0}, {{7, 239}, {12, 241}, {13, 250}}, 0x00, 11},
            {{0, 32, 14, 31}, {212, 255, 221}, {0, 0}, {{10, 103}, {11, 109}, {16, 109}}, 0x00, 4},
            {{0, 14, 1, 31}, {255, 254, 221}, {0, 0}, {{11, 109}, {12, 112}, {16, 109}}, 0x00, 4},
            {{0, 11, 0, 13}, {234, 233, 236}, {0, 0}, {{34, 248}, {33, 240}, {41, 235}}, 0x00, 11},
            {{0, 17, 13, 15}, {239, 236, 237}, {0, 0}, {{7, 239}, {12, 241}, {13, 250}}, 0x00, 11},
            {{0, 34, 19, 29}, {226, 258, 261}, {0, 0}, {{2, 110}, {5, 112}, {6, 109}}, 0x00, 4},
            {{0, 21, 20, 19}, {260, 259, 258}, {0, 0}, {{3, 113}, {5, 113}, {5, 112}}, 0x00, 4},
            {{0, 0, 15, 13}, {233, 237, 236}, {0, 0}, {{33, 240}, {32, 230}, {41, 235}}, 0x00, 11},
            {{0, 1, 18, 17}, {254, 257, 256}, {0, 0}, {{12, 112}, {12, 113}, {15, 113}}, 0x00, 4},
            {{0, 17, 31, 1}, {256, 221, 254}, {0, 0}, {{15, 113}, {16, 109}, {12, 112}}, 0x00, 4},
            {{0, 27, 21, 16}, {243, 240, 238}, {0, 0}, {{7, 239}, {12, 241}, {13, 250}}, 0x00, 11},
            {{0, 13, 12, 11}, {236, 235, 234}, {0, 0}, {{41, 235}, {34, 252}, {34, 248}}, 0x00, 11},
            {{0, 30, 16, 34}, {218, 246, 226}, {0, 0}, {{25, 148}, {25, 161}, {12, 158}}, 0x00, 4},
            {{0, 21, 34, 16}, {248, 226, 246}, {0, 0}, {{14, 162}, {12, 158}, {25, 161}}, 0x00, 4},
            {{0, 34, 29, 35}, {226, 261, 217}, {0, 0}, {{2, 110}, {6, 109}, {5, 103}}, 0x00, 4},
        },
        .prims05 = {
            {{14, 32, 35, 29}, {261, 217, 212, 255}, {{6, 109}, {5, 103}, {10, 103}, {11, 109}}, 0x00, 4, {0, 0}},
            {{0, 11, 28, 25}, {241, 244, 234, 233}, {{12, 241}, {13, 250}, {34, 248}, {33, 240}}, 0x00, 11, {0, 0}},
            {{29, 19, 1, 14}, {255, 254, 258, 261}, {{11, 109}, {12, 112}, {5, 112}, {6, 109}}, 0x00, 4, {0, 0}},
            {{30, 33, 15, 16}, {246, 245, 223, 218}, {{25, 161}, {27, 162}, {32, 148}, {25, 148}}, 0x00, 4, {0, 0}},
            {{16, 15, 0, 25}, {241, 233, 237, 238}, {{12, 241}, {33, 240}, {32, 230}, {14, 233}}, 0x00, 11, {0, 0}},
            {{19, 20, 18, 1}, {254, 257, 259, 258}, {{12, 112}, {12, 113}, {5, 113}, {5, 112}}, 0x00, 4, {0, 0}},
            {{26, 28, 11, 12}, {235, 234, 244, 242}, {{34, 252}, {34, 248}, {13, 250}, {13, 252}}, 0x00, 11, {0, 0}},
        },
        .prims06 = {
            {{0, 20, 21, 23}, {275, 276, 278}, {0, 0}},
            {{0, 27, 7, 9}, {281, 267, 269}, {0, 0}},
            {{0, 13, 17, 3}, {272, 273, 263}, {0, 0}},
            {{0, 3, 17, 18}, {263, 273, 274}, {0, 0}},
        },
        .prims07 = {
            {{4, 7, 27, 26}, {280, 281, 267, 264}},
            {{4, 26, 12, 2}, {262, 271, 280, 264}},
            {{6, 2, 12, 13}, {272, 271, 262, 266}},
            {{10, 6, 13, 3}, {263, 272, 266, 270}},
            {{5, 18, 20, 22}, {277, 275, 274, 265}},
            {{24, 22, 20, 23}, {278, 275, 277, 279}},
            {{23, 21, 27, 9}, {269, 281, 276, 278}},
            {{8, 3, 18, 5}, {265, 274, 263, 268}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {604, -12229, -1602}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 134, .normal_base = 282, .group_count_a = 5, .group_count_b = 5, .copy_out_count = 20, .copy_in_count = 4,
            .prim_count = {[1] = 2, [3] = 1, [4] = 12, [5] = 40, [6] = 4, [7] = 68, [9] = 2},
            .bbox = {
                {-7468, -6481, -7370, 0}, {7468, 11654, 3459, 0}, {-8583, -6481, -5409, 0},
                {659, -6481, -13787, 0}, {-107, -6481, 3942, 0}, {-8583, 11654, -5409, 0},
            },
        },
        .vertices = {
            {-6853, 10123, -6167, 0}, {-6515, 11655, -4309, 0}, {-1097, 4356, -7370, 0},
            {-1097, 4356, -4303, 0}, {-5596, 10820, -4208, 0}, {-3753, 4356, -5837, 0},
            {-6533, 9903, -5961, 0}, {-2867, 4356, -7370, 0}, {-7469, 10786, -4209, 0},
            {-2139, 5049, -6061, 0}, {-3753, -6482, -5837, 0}, {-2442, 4921, -5041, 0},
            {-2901, 4921, -5837, 0}, {-2867, -6482, -4303, 0}, {-2867, -6482, -7370, 0},
            {-2442, 4921, -6633, 0}, {-2867, 4356, -4303, 0}, {-1121, -6482, -7370, 0},
            {-1063, 4921, -5837, 0}, {-1523, 4921, -6633, 0}, {-1523, 4921, -5041, 0},
            {-211, -6482, -5837, 0}, {-1097, -6482, -4303, 0}, {-211, 4356, -5837, 0},
            {-1821, 5049, -5613, 0}, {-1648, 5049, -6061, 0}, {-2309, 5049, -5613, 0},
            {-2383, 5683, -5965, 0}, {-2152, 5758, -5501, 0}, {-2012, 5880, -5965, 0},
            {-2545, 5562, -5501, 0}, {-3181, 6542, -5281, 0}, {-2716, 6374, -5001, 0},
            {-2762, 6749, -5287, 0}, {-3134, 6221, -4994, 0}, {-3486, 3067, -6392, 0},
            {-3753, 3636, -5832, 0}, {-3753, 2498, -5832, 0}, {-3492, 3058, -5244, 0},
            {-4152, 3067, -6392, 0}, {-4154, 3636, -5832, 0}, {-4154, 2498, -5832, 0},
            {-4155, 3058, -5244, 0}, {-4155, 3060, -6107, 0}, {-4156, 3345, -5827, 0},
            {-4156, 2776, -5827, 0}, {-4157, 3056, -5533, 0}, {-4721, 3060, -6107, 0},
            {-4635, 3345, -5827, 0}, {-4849, 2776, -5827, 0}, {-4722, 3056, -5533, 0},
            {-4978, 3344, -6107, 0}, {-6528, 9973, -4215, 0}, {-5335, 3346, -5827, 0},
            {-4982, 3343, -5533, 0}, {-6529, 9091, -7272, 0}, {-6228, 8963, -6955, 0},
            {-6853, 8951, -6955, 0}, {-6527, 8816, -6642, 0}, {-6529, 10361, -6409, 0},
            {-6228, 10134, -6167, 0}, {6853, 10123, -6167, 0}, {6515, 11655, -4309, 0},
            {1097, 4356, -7370, 0}, {1097, 4356, -4303, 0}, {5596, 10820, -4208, 0},
            {3753, 4356, -5837, 0}, {6533, 9903, -5961, 0}, {2867, 4356, -7370, 0},
            {7469, 10786, -4209, 0}, {2139, 5049, -6061, 0}, {3753, -6482, -5837, 0},
            {2442, 4921, -5041, 0}, {2901, 4921, -5837, 0}, {2867, -6482, -4303, 0},
            {2867, -6482, -7370, 0}, {2442, 4921, -6633, 0}, {2867, 4356, -4303, 0},
            {1121, -6482, -7370, 0}, {1063, 4921, -5837, 0}, {1523, 4921, -6633, 0},
            {1523, 4921, -5041, 0}, {211, -6482, -5837, 0}, {1097, -6482, -4303, 0},
            {211, 4356, -5837, 0}, {1821, 5049, -5613, 0}, {1648, 5049, -6061, 0},
            {2309, 5049, -5613, 0}, {2383, 5683, -5965, 0}, {2152, 5758, -5501, 0},
            {2012, 5880, -5965, 0}, {2545, 5562, -5501, 0}, {3181, 6542, -5281, 0},
            {2716, 6374, -5001, 0}, {2762, 6749, -5287, 0}, {3134, 6221, -4994, 0},
            {3486, 3067, -6392, 0}, {3753, 3636, -5832, 0}, {3753, 2498, -5832, 0},
            {3492, 3058, -5244, 0}, {4152, 3067, -6392, 0}, {4154, 3636, -5832, 0},
            {4154, 2498, -5832, 0}, {4155, 3058, -5244, 0}, {4155, 3060, -6107, 0},
            {4156, 3345, -5827, 0}, {4156, 2776, -5827, 0}, {4157, 3056, -5533, 0},
            {4721, 3060, -6107, 0}, {4635, 3345, -5827, 0}, {4849, 2776, -5827, 0},
            {4722, 3056, -5533, 0}, {4978, 3344, -6107, 0}, {6528, 9973, -4215, 0},
            {5335, 3346, -5827, 0}, {4982, 3343, -5533, 0}, {6529, 9091, -7272, 0},
            {6228, 8963, -6955, 0}, {6853, 8951, -6955, 0}, {6527, 8816, -6642, 0},
            {6529, 10361, -6409, 0}, {6228, 10134, -6167, 0}, {-547, 3617, -3233, 0},
            {547, 3617, -3233, 0}, {-179, 2850, 977, 0}, {179, 2850, 977, 0}, {1007, -204, 2102, 0},
            {-1007, -204, 2102, 0}, {0, 1410, -3971, 0}, {1092, 6, 2856, 0}, {-1092, 6, 2856, 0},
            {0, -2545, 3459, 0}, {580, 776, 1721, 0}, {-580, 776, 1721, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 33}, {
            {1775, 2024, -3087, 0}, {1780, 2027, 3082, 0}, {-3522, 2091, -5, 0},
            {-2279, 1641, -2981, 0}, {-395, 4025, -648, 0}, {0, -4096, 0, 0}, {-845, 3765, 1373, 0},
            {-1614, 3764, 58, 0}, {-772, 3801, -1318, 0}, {-2262, 1653, 2988, 0},
            {1619, 3762, -59, 0}, {849, 3764, -1375, 0}, {773, 3800, 1319, 0}, {3559, 2028, -6, 0},
            {1666, 3596, 1034, 0}, {1551, 3790, 85, 0}, {-629, 4030, 377, 0},
            {-1775, 2024, -3087, 0}, {-1780, 2027, 3082, 0}, {3522, 2091, -5, 0},
            {2279, 1641, -2981, 0}, {395, 4025, -648, 0}, {845, 3765, 1373, 0}, {1614, 3764, 58, 0},
            {772, 3801, -1318, 0}, {2262, 1653, 2988, 0}, {-1619, 3762, -59, 0},
            {-849, 3764, -1375, 0}, {-773, 3800, 1319, 0}, {-3559, 2028, -7, 0},
            {-1666, 3596, 1034, 0}, {-1551, 3790, 85, 0}, {629, 4030, 377, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 30}, {
            {1775, 2024, -3087, 0}, {1780, 2027, 3082, 0}, {-3522, 2091, -5, 0},
            {-2279, 1641, -2981, 0}, {-4096, -21, -15, 0}, {-2642, -9, 3130, 0},
            {-2658, -6, -3116, 0}, {-2262, 1653, 2988, 0}, {2038, -2, -3553, 0}, {4096, -2, -12, 0},
            {2048, 0, 3547, 0}, {3559, 2028, -6, 0}, {-3542, 36, -2057, 0}, {-4092, 176, -9, 0},
            {-3535, 55, 2069, 0}, {-1775, 2024, -3087, 0}, {-1780, 2027, 3082, 0},
            {3522, 2091, -5, 0}, {2279, 1641, -2981, 0}, {4096, -21, -15, 0}, {2642, -9, 3130, 0},
            {2658, -6, -3116, 0}, {2262, 1653, 2988, 0}, {-2038, -2, -3553, 0}, {-4096, -2, -12, 0},
            {-2048, 0, 3547, 0}, {-3559, 2028, -7, 0}, {3542, 36, -2057, 0}, {4092, 176, -9, 0},
            {3535, 55, 2069, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 2}, {
            {0, 942, 3986, 0}, {0, -109, 4095, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 3}, {
            {0, 2490, 6940, 0}, {0, 2672, 6872, 0}, {0, 2581, 6906, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 4}, {
            {0, 1298, -3885, 0}, {0, 1298, -3885, 0}, {0, 113, -4094, 0}, {0, 3945, -1101, 0},
        } },
        .group5 = { {{76, 76, 76, 3}, 20}, {
            {0, -3, -7373, 0}, {0, 7373, -61, 0}, {0, -7372, -116, 0}, {0, -59, 7373, 0},
            {-5973, -3, -4322, 0}, {-5997, 4288, -50, 0}, {-5979, -4313, -83, 0},
            {-6036, -35, 4233, 0}, {-7372, -1, -79, 0}, {-7373, 59, -18, 0}, {-7373, -62, -19, 0},
            {-7373, -1, 42, 0}, {5973, -3, -4322, 0}, {5997, 4288, -50, 0}, {5979, -4313, -83, 0},
            {6036, -35, 4233, 0}, {7372, -1, -79, 0}, {7373, 59, -18, 0}, {7373, -62, -19, 0},
            {7373, -1, 42, 0},
        } },
        .group6 = { {{127, 127, 127, 3}, 66}, {
            {-7313, -514, -785, 0}, {15, 6194, -3999, 0}, {7069, -657, -1987, 0},
            {141, -6451, 3567, 0}, {-7073, -733, -1948, 0}, {-4078, -834, -6085, 0},
            {2183, 3519, 6100, 0}, {1766, 5237, -4879, 0}, {-5420, -2997, 4000, 0},
            {-4408, -349, -5900, 0}, {4417, 261, 5897, 0}, {4586, 4390, -3748, 0},
            {-4619, -4482, 3596, 0}, {-4773, 83, -5619, 0}, {4731, -259, 5648, 0},
            {3702, 5620, -3012, 0}, {-3701, -5684, 2891, 0}, {0, -3, -7373, 0}, {0, 7373, -61, 0},
            {0, -7372, -117, 0}, {0, -59, 7373, 0}, {29, 76, -7372, 0}, {4824, 5572, -199, 0},
            {-3078, -6699, -116, 0}, {5, 26, 7373, 0}, {348, -571, -7342, 0}, {112, -7360, 421, 0},
            {-6463, -3548, 24, 0}, {-224, 758, 7330, 0}, {109, 1358, -7246, 0}, {7310, 936, 222, 0},
            {-7314, -919, -128, 0}, {99, -1297, 7257, 0}, {55, 5320, -5105, 0},
            {7313, -440, -828, 0}, {7313, -514, -785, 0}, {-15, 6194, -3999, 0},
            {-7069, -657, -1987, 0}, {-141, -6451, 3567, 0}, {7073, -733, -1948, 0},
            {4078, -834, -6085, 0}, {-2183, 3519, 6100, 0}, {-1766, 5237, -4879, 0},
            {5420, -2997, 4000, 0}, {4408, -349, -5900, 0}, {-4417, 261, 5897, 0},
            {-4586, 4390, -3748, 0}, {4619, -4482, 3596, 0}, {4773, 83, -5619, 0},
            {-4731, -259, 5648, 0}, {-3702, 5620, -3012, 0}, {3701, -5684, 2891, 0},
            {-29, 76, -7372, 0}, {-4824, 5572, -199, 0}, {3078, -6699, -116, 0}, {-5, 26, 7373, 0},
            {-348, -571, -7342, 0}, {-112, -7360, 421, 0}, {6463, -3548, 24, 0},
            {224, 758, 7330, 0}, {-109, 1358, -7246, 0}, {-7310, 936, 222, 0},
            {7314, -919, -128, 0}, {-99, -1297, 7257, 0}, {-55, 5320, -5105, 0},
            {-7313, -440, -828, 0},
        } },
        .group7 = { {{127, 127, 127, 3}, 2}, {
            {-13, 412, 7361, 0}, {13, 412, 7361, 0},
        } },
        .group8 = { {{127, 127, 127, 2}, 2}, {
            {0, 1623, -4856, 0}, {0, 141, -5118, 0},
        } },
        .group9 = { {{127, 127, 127, 3}, 5}, {
            {0, 2337, -6993, 0}, {0, 2337, -6993, 0}, {0, 1383, 3855, 0}, {0, 1484, 3818, 0},
            {0, 1434, 3837, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(125, 2173), BAG2_COPY_OUT(124, 2172), BAG2_COPY_OUT(126, 2174),
            BAG2_COPY_OUT(129, 2177), BAG2_COPY_OUT(131, 2179), BAG2_COPY_OUT(127, 2175),
            BAG2_COPY_OUT(130, 2178), BAG2_COPY_OUT(123, 2171), BAG2_COPY_OUT(122, 2170),
            BAG2_COPY_OUT(95, 2143), BAG2_COPY_OUT(93, 2141), BAG2_COPY_OUT(94, 2142),
            BAG2_COPY_OUT(92, 2140), BAG2_COPY_OUT(34, 2082), BAG2_COPY_OUT(32, 2080),
            BAG2_COPY_OUT(33, 2081), BAG2_COPY_OUT(31, 2079), BAG2_COPY_OUT(128, 2176),
            BAG2_COPY_OUT(132, 2180), BAG2_COPY_OUT(133, 2181),
        },
        .copy_in = {
            BAG2_COPY_IN(258, 134), BAG2_COPY_IN(265, 135), BAG2_COPY_IN(266, 136),
            BAG2_COPY_IN(267, 137),
        },
        .prims01 = {
            {{52, 8, 1, 4}, 440, {0, 0}},
            {{113, 65, 62, 69}, 441, {0, 0}},
        },
        .prims03 = {
            {{127, 126, 129, 130}, 353, {{74, 68}, {76, 68}, {76, 69}, {74, 69}}, 0x00, 1},
        },
        .prims04 = {
            {{0, 26, 11, 12}, {298, 288, 289}, {0, 0}, {{240, 246}, {240, 245}, {239, 247}}, 0x00, 7},
            {{0, 14, 7, 35}, {321, 318, 327}, {0, 0}, {{233, 240}, {233, 135}, {240, 148}}, 0x00, 7},
            {{0, 25, 19, 18}, {297, 293, 292}, {0, 0}, {{241, 247}, {242, 249}, {243, 247}}, 0x00, 7},
            {{0, 38, 16, 13}, {329, 322, 320}, {0, 0}, {{248, 148}, {255, 135}, {255, 240}}, 0x00, 7},
            {{0, 73, 72, 87}, {305, 304, 314}, {0, 0}, {{251, 247}, {250, 245}, {250, 246}}, 0x00, 7},
            {{0, 96, 68, 75}, {342, 333, 336}, {0, 0}, {{240, 148}, {233, 135}, {233, 240}}, 0x00, 7},
            {{0, 79, 80, 86}, {308, 309, 313}, {0, 0}, {{247, 247}, {248, 249}, {249, 247}}, 0x00, 7},
            {{0, 74, 77, 99}, {335, 337, 344}, {0, 0}, {{255, 240}, {255, 135}, {248, 148}}, 0x00, 7},
            {{0, 136, 135, 128}, {97, 96, 443}, {0, 0}, {{111, 35}, {111, 35}, {111, 33}}, 0x00, 1},
            {{0, 134, 137, 131}, {80, 89, 346}, {0, 0}, {{114, 67}, {110, 67}, {112, 57}}, 0x00, 1},
            {{0, 122, 128, 123}, {442, 443, 442}, {0, 0}, {{111, 31}, {111, 33}, {111, 31}}, 0x00, 1},
            {{0, 131, 130, 129}, {346, 345, 345}, {0, 0}, {{112, 57}, {104, 40}, {120, 40}}, 0x00, 1},
        },
        .prims05 = {
            {{9, 26, 12, 15}, {290, 289, 298, 286}, {{240, 249}, {239, 247}, {240, 246}, {240, 247}}, 0x00, 7, {0, 0}},
            {{12, 11, 16, 5}, {284, 291, 288, 289}, {{237, 247}, {239, 244}, {240, 245}, {239, 247}}, 0x00, 7, {0, 0}},
            {{13, 22, 21, 10}, {287, 287, 287, 287}, {{237, 247}, {245, 247}, {243, 244}, {239, 244}}, 0x00, 7, {0, 0}},
            {{37, 10, 14, 35}, {327, 321, 319, 319}, {{240, 148}, {233, 240}, {244, 240}, {244, 153}}, 0x00, 7, {0, 0}},
            {{15, 12, 5, 7}, {285, 284, 289, 290}, {{239, 250}, {237, 247}, {239, 247}, {240, 249}}, 0x00, 7, {0, 0}},
            {{25, 9, 15, 19}, {293, 290, 286, 297}, {{242, 249}, {240, 249}, {240, 247}, {241, 247}}, 0x00, 7, {0, 0}},
            {{17, 2, 7, 14}, {321, 318, 315, 323}, {{233, 240}, {233, 135}, {233, 135}, {233, 240}}, 0x00, 7, {0, 0}},
            {{20, 3, 16, 11}, {288, 291, 283, 294}, {{240, 245}, {239, 244}, {243, 244}, {242, 245}}, 0x00, 7, {0, 0}},
            {{15, 7, 2, 19}, {293, 282, 285, 290}, {{242, 249}, {243, 250}, {239, 250}, {240, 249}}, 0x00, 7, {0, 0}},
            {{36, 5, 16, 38}, {329, 322, 317, 328}, {{248, 148}, {255, 135}, {244, 135}, {244, 142}}, 0x00, 7, {0, 0}},
            {{26, 24, 20, 11}, {288, 294, 296, 298}, {{240, 245}, {242, 245}, {241, 246}, {240, 246}}, 0x00, 7, {0, 0}},
            {{24, 25, 18, 20}, {294, 292, 297, 296}, {{242, 245}, {243, 247}, {241, 247}, {241, 246}}, 0x00, 7, {0, 0}},
            {{17, 14, 10, 21}, {287, 287, 287, 287}, {{245, 247}, {237, 247}, {239, 250}, {243, 250}}, 0x00, 7, {0, 0}},
            {{23, 2, 17, 21}, {324, 323, 315, 326}, {{244, 240}, {233, 240}, {233, 135}, {244, 135}}, 0x00, 7, {0, 0}},
            {{19, 2, 23, 18}, {292, 295, 282, 293}, {{243, 247}, {245, 247}, {243, 250}, {242, 249}}, 0x00, 7, {0, 0}},
            {{36, 35, 7, 5}, {317, 318, 327, 328}, {{244, 135}, {233, 135}, {240, 148}, {244, 142}}, 0x00, 7, {0, 0}},
            {{22, 3, 23, 21}, {324, 326, 316, 325}, {{244, 240}, {244, 135}, {255, 135}, {255, 240}}, 0x00, 7, {0, 0}},
            {{20, 18, 23, 3}, {283, 295, 292, 294}, {{243, 244}, {245, 247}, {243, 247}, {242, 245}}, 0x00, 7, {0, 0}},
            {{3, 22, 13, 16}, {322, 320, 325, 316}, {{255, 135}, {255, 240}, {255, 240}, {255, 135}}, 0x00, 7, {0, 0}},
            {{37, 38, 13, 10}, {319, 320, 329, 319}, {{244, 240}, {255, 240}, {248, 148}, {244, 153}}, 0x00, 7, {0, 0}},
            {{70, 76, 73, 87}, {314, 305, 306, 303}, {{250, 246}, {251, 247}, {250, 249}, {250, 247}}, 0x00, 7, {0, 0}},
            {{73, 66, 77, 72}, {304, 307, 301, 305}, {{250, 245}, {251, 244}, {253, 247}, {251, 247}}, 0x00, 7, {0, 0}},
            {{83, 74, 71, 82}, {287, 287, 287, 287}, {{245, 247}, {253, 247}, {251, 244}, {247, 244}}, 0x00, 7, {0, 0}},
            {{98, 96, 75, 71}, {334, 336, 342, 334}, {{244, 240}, {233, 240}, {240, 148}, {244, 153}}, 0x00, 7, {0, 0}},
            {{76, 68, 66, 73}, {305, 301, 302, 306}, {{251, 247}, {253, 247}, {251, 250}, {250, 249}}, 0x00, 7, {0, 0}},
            {{86, 80, 76, 70}, {303, 306, 309, 313}, {{250, 247}, {250, 249}, {248, 249}, {249, 247}}, 0x00, 7, {0, 0}},
            {{75, 68, 63, 78}, {338, 330, 333, 336}, {{233, 240}, {233, 135}, {233, 135}, {233, 240}}, 0x00, 7, {0, 0}},
            {{72, 77, 64, 81}, {310, 300, 307, 304}, {{248, 245}, {247, 244}, {251, 244}, {250, 245}}, 0x00, 7, {0, 0}},
            {{80, 63, 68, 76}, {306, 302, 299, 309}, {{250, 249}, {251, 250}, {247, 250}, {248, 249}}, 0x00, 7, {0, 0}},
            {{97, 99, 77, 66}, {332, 337, 344, 343}, {{244, 135}, {255, 135}, {248, 148}, {244, 142}}, 0x00, 7, {0, 0}},
            {{87, 72, 81, 85}, {312, 310, 304, 314}, {{249, 246}, {248, 245}, {250, 245}, {250, 246}}, 0x00, 7, {0, 0}},
            {{85, 81, 79, 86}, {313, 308, 310, 312}, {{249, 247}, {247, 247}, {248, 245}, {249, 246}}, 0x00, 7, {0, 0}},
            {{75, 78, 82, 71}, {287, 287, 287, 287}, {{253, 247}, {245, 247}, {247, 250}, {251, 250}}, 0x00, 7, {0, 0}},
            {{84, 82, 78, 63}, {330, 338, 339, 341}, {{233, 135}, {233, 240}, {244, 240}, {244, 135}}, 0x00, 7, {0, 0}},
            {{80, 79, 84, 63}, {299, 311, 308, 309}, {{247, 250}, {245, 247}, {247, 247}, {248, 249}}, 0x00, 7, {0, 0}},
            {{97, 66, 68, 96}, {342, 333, 332, 343}, {{240, 148}, {233, 135}, {244, 135}, {244, 142}}, 0x00, 7, {0, 0}},
            {{82, 84, 64, 83}, {340, 331, 341, 339}, {{255, 240}, {255, 135}, {244, 135}, {244, 240}}, 0x00, 7, {0, 0}},
            {{81, 64, 84, 79}, {308, 311, 300, 310}, {{247, 247}, {245, 247}, {247, 244}, {248, 245}}, 0x00, 7, {0, 0}},
            {{77, 74, 83, 64}, {331, 340, 335, 337}, {{255, 135}, {255, 240}, {255, 240}, {255, 135}}, 0x00, 7, {0, 0}},
            {{98, 71, 74, 99}, {344, 335, 334, 334}, {{248, 148}, {255, 240}, {244, 240}, {244, 153}}, 0x00, 7, {0, 0}},
        },
        .prims06 = {
            {{0, 51, 47, 48}, {399, 395, 396}, {0, 0}},
            {{0, 48, 50, 54}, {396, 398, 402}, {0, 0}},
            {{0, 109, 108, 112}, {427, 426, 430}, {0, 0}},
            {{0, 115, 111, 109}, {433, 429, 427}, {0, 0}},
        },
        .prims07 = {
            {{45, 46, 42, 41}, {360, 361, 365, 364}},
            {{36, 40, 39, 35}, {354, 358, 359, 355}},
            {{6, 58, 57, 0}, {374, 405, 406, 377}},
            {{27, 9, 25, 29}, {385, 381, 379, 383}},
            {{44, 46, 50, 48}, {396, 398, 394, 392}},
            {{24, 28, 29, 25}, {381, 385, 384, 380}},
            {{0, 57, 55, 59}, {407, 403, 405, 374}},
            {{56, 55, 51, 48}, {396, 399, 403, 404}},
            {{32, 28, 30, 34}, {390, 386, 384, 388}},
            {{28, 32, 33, 29}, {385, 389, 388, 384}},
            {{29, 33, 31, 27}, {383, 387, 389, 385}},
            {{36, 38, 42, 40}, {359, 361, 357, 355}},
            {{44, 48, 47, 43}, {391, 395, 396, 392}},
            {{30, 28, 24, 26}, {382, 380, 384, 386}},
            {{34, 30, 27, 31}, {387, 383, 386, 390}},
            {{58, 56, 48, 54}, {402, 396, 404, 406}},
            {{53, 51, 55, 57}, {405, 403, 399, 401}},
            {{60, 4, 1, 59}, {407, 375, 376, 408}},
            {{51, 53, 49, 47}, {395, 397, 401, 399}},
            {{58, 54, 53, 57}, {405, 401, 402, 406}},
            {{26, 9, 27, 30}, {386, 383, 379, 382}},
            {{6, 60, 56, 58}, {406, 404, 408, 377}},
            {{60, 59, 55, 56}, {404, 403, 407, 408}},
            {{6, 0, 8, 52}, {400, 378, 374, 377}},
            {{37, 41, 42, 38}, {357, 361, 360, 356}},
            {{43, 47, 49, 45}, {393, 397, 395, 391}},
            {{6, 52, 4, 60}, {408, 376, 400, 377}},
            {{43, 39, 40, 44}, {363, 359, 358, 362}},
            {{45, 41, 39, 43}, {362, 358, 360, 364}},
            {{37, 35, 39, 41}, {360, 358, 354, 356}},
            {{46, 44, 40, 42}, {361, 359, 363, 365}},
            {{54, 50, 49, 53}, {401, 397, 398, 402}},
            {{46, 45, 49, 50}, {398, 397, 393, 394}},
            {{0, 59, 1, 8}, {378, 375, 407, 374}},
            {{106, 102, 103, 107}, {373, 369, 368, 372}},
            {{101, 97, 96, 100}, {366, 354, 355, 367}},
            {{67, 61, 118, 119}, {437, 436, 409, 412}},
            {{88, 90, 86, 70}, {414, 416, 420, 418}},
            {{109, 111, 107, 105}, {392, 394, 429, 427}},
            {{85, 86, 90, 89}, {419, 420, 416, 415}},
            {{61, 120, 116, 118}, {436, 434, 438, 409}},
            {{117, 109, 112, 116}, {434, 430, 427, 435}},
            {{93, 95, 91, 89}, {419, 421, 425, 423}},
            {{89, 90, 94, 93}, {423, 424, 420, 419}},
            {{90, 88, 92, 94}, {424, 422, 418, 420}},
            {{101, 103, 99, 97}, {355, 357, 369, 367}},
            {{109, 105, 104, 108}, {426, 391, 392, 427}},
            {{91, 87, 85, 89}, {419, 415, 417, 421}},
            {{95, 92, 88, 91}, {421, 418, 422, 425}},
            {{119, 115, 109, 117}, {435, 427, 433, 437}},
            {{114, 118, 116, 112}, {430, 434, 436, 432}},
            {{121, 120, 62, 65}, {411, 410, 438, 439}},
            {{112, 108, 110, 114}, {432, 428, 426, 430}},
            {{119, 118, 114, 115}, {433, 432, 436, 437}},
            {{87, 91, 88, 70}, {414, 418, 421, 417}},
            {{67, 119, 117, 121}, {439, 435, 437, 412}},
            {{121, 117, 116, 120}, {438, 434, 435, 439}},
            {{67, 113, 69, 61}, {409, 413, 431, 412}},
            {{102, 98, 99, 103}, {369, 357, 356, 368}},
            {{108, 104, 106, 110}, {428, 393, 391, 426}},
            {{67, 121, 65, 113}, {431, 411, 439, 412}},
            {{104, 105, 101, 100}, {366, 367, 371, 370}},
            {{106, 104, 100, 102}, {368, 366, 370, 372}},
            {{102, 100, 96, 98}, {356, 354, 366, 368}},
            {{107, 103, 101, 105}, {371, 367, 369, 373}},
            {{115, 114, 110, 111}, {429, 428, 432, 433}},
            {{111, 110, 106, 107}, {394, 393, 428, 429}},
            {{61, 69, 62, 120}, {438, 410, 413, 409}},
        },
        .prims09 = {
            {{124, 125, 132, 133}, {349, 349, 347, 347}, {448, 448, 446, 446}, {{72, 130}, {81, 130}, {78, 108}, {74, 108}}, 0x00, 5, {0, 0}},
            {{132, 126, 127, 133}, {349, 348, 348, 349}, {448, 447, 447, 448}, {{72, 130}, {68, 140}, {85, 140}, {81, 130}}, 0x00, 5, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3325, 828}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 17, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 40, .normal_base = 449, .group_count_a = 5, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 17,
            .prim_count = {[2] = 1, [3] = 2, [4] = 31, [5] = 4, [6] = 11, [7] = 17, [8] = 2},
            .bbox = {
                {0, -3902, -3459, 0}, {4269, 7070, 5287, 0}, {0, -3902, -3459, 0},
                {4269, -3902, -3459, 0}, {0, -3902, 5287, 0}, {0, 7070, -3459, 0},
            },
        },
        .vertices = {
            {3089, 2818, -1162, 0}, {4112, 3501, 3571, 0}, {2844, 2469, 4400, 0},
            {1097, 2516, 4270, 0}, {2588, 4013, 1178, 0}, {3032, 3861, 1292, 0},
            {2681, 1063, 4303, 0}, {3741, 5084, 1887, 0}, {3837, -714, 959, 0},
            {3597, 3857, 1337, 0}, {1435, 1544, -2023, 0}, {3801, -1531, -1465, 0},
            {3566, 106, 3173, 0}, {2615, 4249, 2049, 0}, {4240, 603, 1412, 0},
            {2833, -229, -1926, 0}, {3852, 1674, -731, 0}, {1408, 1307, -1372, 0},
            {3517, 517, -757, 0}, {3321, 3048, -320, 0}, {2406, -265, 3640, 0},
            {3902, 6826, 3931, 0}, {3296, 6628, 3796, 0}, {3483, 7070, 3801, 0},
            {3666, 6437, 3926, 0}, {4270, 6305, 2420, 0}, {3563, 6206, 2581, 0},
            {3883, 6527, 2251, 0}, {3979, 6015, 2710, 0}, {3995, 5348, 1546, 0},
            {3306, 5285, 1686, 0}, {3598, 5518, 1344, 0}, {3066, 3642, 692, 0},
            {2633, 3804, 565, 0}, {3970, 1447, 4119, 0}, {2111, -2292, -3284, 0},
            {1875, 3583, 3231, 0}, {2054, 3774, 576, 0}, {3111, 3611, 3401, 0},
            {645, 1007, -2471, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 21}, {
            {2331, 2010, -2703, 0}, {309, 1242, 3891, 0}, {-838, 1878, 3542, 0},
            {-699, 3835, -1256, 0}, {618, 3788, -1431, 0}, {548, -1459, 3788, 0},
            {749, 3953, -768, 0}, {847, 1929, -3512, 0}, {3667, 555, -1739, 0}, {537, 4057, 168, 0},
            {2462, 1064, -3096, 0}, {3772, 377, -1551, 0}, {2457, 2793, -1715, 0},
            {807, -2339, 3264, 0}, {1242, 3159, -2292, 0}, {-215, 3302, -2414, 0},
            {1999, 201, -3569, 0}, {-113, 3257, 2482, 0}, {-603, 3722, -1600, 0},
            {329, 3568, 1984, 0}, {844, 1762, -3600, 0},
        } },
        .group1 = { {{178, 102, 0, 0}, 13}, {
            {695, 2923, 2784, 0}, {309, 1242, 3891, 0}, {548, -1459, 3788, 0}, {4014, -632, 519, 0},
            {749, 3953, -768, 0}, {2680, -2310, 2063, 0}, {3838, -1413, 228, 0},
            {1689, -274, -3722, 0}, {1570, 637, -3729, 0}, {-1537, 530, -3760, 0},
            {807, -2339, 3264, 0}, {2074, -1077, 3364, 0}, {329, 3568, 1984, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {-3990, 910, 170, 0}, {-3783, -1366, -778, 0}, {-2497, 3125, 882, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 3}, {
            {4014, -632, 519, 0}, {3667, 555, -1739, 0}, {3772, 377, -1551, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 1}, {
            {2863, 3733, -5677, 0},
        } },
        .group5 = { {{127, 127, 127, 3}, 16}, {
            {-3717, 5017, 3920, 0}, {2151, -3851, 5908, 0}, {1842, -4504, 5539, 0},
            {6668, 2052, 2386, 0}, {-6532, -2630, -2185, 0}, {-2048, 6971, -1254, 0},
            {1996, -6969, 1343, 0}, {7268, 1074, -617, 0}, {-7207, -1379, 721, 0},
            {-1281, 6020, -4058, 0}, {1503, -6027, 3971, 0}, {6749, -973, -2804, 0},
            {-6729, 998, 2844, 0}, {-1527, 4497, -5639, 0}, {6925, 1347, -2142, 0},
            {-387, 5944, -4345, 0},
        } },
        .group6 = { {{127, 127, 127, 3}, 2}, {
            {966, 7303, 302, 0}, {1590, 2074, -3154, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(37, 2341), BAG2_COPY_OUT(13, 2317), BAG2_COPY_OUT(9, 2313),
            BAG2_COPY_OUT(1, 2305), BAG2_COPY_OUT(34, 2338), BAG2_COPY_OUT(14, 2318),
            BAG2_COPY_OUT(16, 2320), BAG2_COPY_OUT(19, 2323),
        },
        .copy_in = {
            BAG2_COPY_IN(2170, 40), BAG2_COPY_IN(261, 41), BAG2_COPY_IN(262, 42),
            BAG2_COPY_IN(2178, 43), BAG2_COPY_IN(257, 44), BAG2_COPY_IN(2175, 45),
            BAG2_COPY_IN(2172, 46), BAG2_COPY_IN(267, 47), BAG2_COPY_IN(266, 48),
            BAG2_COPY_IN(2079, 49), BAG2_COPY_IN(2080, 50), BAG2_COPY_IN(2081, 51),
            BAG2_COPY_IN(2082, 52), BAG2_COPY_IN(2176, 53), BAG2_COPY_IN(2179, 54),
            BAG2_COPY_IN(259, 55), BAG2_COPY_IN(2181, 56),
        },
        .prims02 = {
            {{0, 37, 17, 10}, 483, {0, 0}, {{110, 21}, {108, 26}, {107, 26}}, 0x00, 1},
        },
        .prims03 = {
            {{45, 43, 39, 56}, 484, {{107, 27}, {106, 27}, {106, 29}, {107, 29}}, 0x00, 1},
            {{10, 17, 56, 39}, 485, {{106, 27}, {107, 27}, {108, 26}, {107, 26}}, 0x00, 1},
        },
        .prims04 = {
            {{0, 0, 15, 18}, {449, 459, 460}, {0, 0}, {{90, 22}, {91, 41}, {85, 35}}, 0x00, 1},
            {{0, 35, 15, 43}, {465, 459, 345}, {0, 0}, {{97, 56}, {91, 41}, {106, 39}}, 0x00, 1},
            {{0, 15, 0, 10}, {459, 449, 456}, {0, 0}, {{91, 41}, {90, 22}, {102, 28}}, 0x00, 1},
            {{0, 3, 40, 36}, {451, 350, 466}, {0, 0}, {{100, 18}, {101, 15}, {98, 15}}, 0x00, 1},
            {{0, 32, 19, 9}, {463, 461, 455}, {0, 0}, {{89, 13}, {87, 20}, {84, 11}}, 0x00, 1},
            {{0, 8, 42, 41}, {486, 93, 83}, {0, 0}, {{77, 47}, {79, 58}, {73, 48}}, 0x00, 1},
            {{0, 35, 44, 11}, {465, 92, 457}, {0, 0}, {{97, 56}, {83, 63}, {82, 50}}, 0x00, 1},
            {{0, 32, 9, 5}, {463, 455, 453}, {0, 0}, {{89, 13}, {84, 11}, {89, 11}}, 0x00, 1},
            {{0, 40, 3, 53}, {350, 451, 352}, {0, 0}, {{111, 13}, {101, 23}, {115, 29}}, 0x00, 1},
            {{0, 4, 13, 37}, {452, 458, 467}, {0, 0}, {{93, 10}, {93, 9}, {97, 12}}, 0x00, 1},
            {{0, 11, 42, 8}, {487, 93, 486}, {0, 0}, {{86, 51}, {79, 58}, {77, 47}}, 0x00, 1},
            {{0, 55, 35, 54}, {81, 465, 346}, {0, 0}, {{99, 66}, {97, 56}, {115, 57}}, 0x00, 1},
            {{0, 15, 35, 11}, {459, 465, 457}, {0, 0}, {{91, 41}, {97, 56}, {82, 50}}, 0x00, 1},
            {{0, 5, 13, 4}, {453, 458, 452}, {0, 0}, {{89, 11}, {93, 9}, {93, 10}}, 0x00, 1},
            {{0, 13, 36, 40}, {458, 466, 350}, {0, 0}, {{100, 18}, {101, 15}, {98, 15}}, 0x00, 1},
            {{0, 5, 9, 13}, {453, 455, 458}, {0, 0}, {{89, 11}, {84, 11}, {93, 9}}, 0x00, 1},
            {{0, 19, 0, 18}, {461, 449, 460}, {0, 0}, {{87, 20}, {90, 22}, {85, 35}}, 0x00, 1},
            {{0, 4, 37, 33}, {452, 467, 464}, {0, 0}, {{93, 10}, {97, 12}, {92, 12}}, 0x00, 1},
            {{0, 48, 20, 41}, {88, 462, 83}, {0, 0}, {{111, 13}, {101, 23}, {115, 29}}, 0x00, 1},
            {{0, 11, 44, 42}, {487, 92, 93}, {0, 0}, {{86, 51}, {86, 60}, {79, 58}}, 0x00, 1},
            {{0, 6, 20, 53}, {454, 462, 352}, {0, 0}, {{111, 13}, {101, 23}, {115, 29}}, 0x00, 1},
            {{0, 35, 55, 44}, {465, 81, 92}, {0, 0}, {{97, 56}, {99, 66}, {83, 63}}, 0x00, 1},
            {{0, 54, 35, 43}, {346, 465, 345}, {0, 0}, {{115, 57}, {97, 56}, {106, 39}}, 0x00, 1},
            {{0, 53, 20, 48}, {352, 462, 88}, {0, 0}, {{111, 13}, {101, 23}, {115, 29}}, 0x00, 1},
            {{0, 8, 18, 11}, {486, 488, 487}, {0, 0}, {{77, 47}, {83, 40}, {86, 51}}, 0x00, 1},
            {{0, 18, 15, 11}, {460, 459, 457}, {0, 0}, {{85, 35}, {91, 41}, {82, 50}}, 0x00, 1},
            {{0, 47, 55, 54}, {89, 81, 346}, {0, 0}, {{113, 67}, {99, 66}, {115, 57}}, 0x00, 1},
            {{0, 38, 36, 13}, {468, 466, 458}, {0, 0}, {{100, 18}, {101, 15}, {98, 15}}, 0x00, 1},
            {{0, 13, 9, 38}, {458, 455, 468}, {0, 0}, {{100, 18}, {101, 15}, {98, 15}}, 0x00, 1},
            {{0, 43, 15, 10}, {345, 459, 456}, {0, 0}, {{106, 39}, {91, 41}, {103, 28}}, 0x00, 1},
            {{0, 10, 39, 43}, {456, 469, 345}, {0, 0}, {{103, 28}, {110, 32}, {106, 39}}, 0x00, 1},
        },
        .prims05 = {
            {{33, 37, 10, 0}, {449, 456, 467, 464}, {{90, 22}, {102, 28}, {97, 12}, {92, 13}}, 0x00, 1, {0, 0}},
            {{19, 32, 33, 0}, {449, 464, 463, 461}, {{90, 22}, {92, 13}, {89, 13}, {87, 20}}, 0x00, 1, {0, 0}},
            {{3, 2, 6, 53}, {352, 454, 450, 451}, {{99, 18}, {98, 15}, {101, 14}, {101, 17}}, 0x00, 1, {0, 0}},
            {{38, 2, 3, 36}, {466, 451, 450, 468}, {{101, 14}, {101, 17}, {99, 18}, {98, 15}}, 0x00, 1, {0, 0}},
        },
        .prims06 = {
            {{0, 34, 2, 1}, {481, 471, 470}, {0, 0}},
            {{0, 20, 12, 41}, {480, 475, 94}, {0, 0}},
            {{0, 6, 2, 34}, {472, 471, 481}, {0, 0}},
            {{0, 12, 14, 8}, {475, 476, 473}, {0, 0}},
            {{0, 41, 12, 8}, {94, 475, 473}, {0, 0}},
            {{0, 18, 16, 19}, {478, 477, 479}, {0, 0}},
            {{0, 12, 20, 6}, {475, 480, 472}, {0, 0}},
            {{0, 34, 12, 6}, {481, 475, 472}, {0, 0}},
            {{0, 9, 1, 38}, {474, 470, 482}, {0, 0}},
            {{0, 12, 34, 14}, {475, 481, 476}, {0, 0}},
            {{0, 38, 1, 2}, {482, 470, 471}, {0, 0}},
        },
        .prims07 = {
            {{50, 22, 23, 51}, {389, 495, 494, 388}},
            {{22, 26, 27, 23}, {495, 499, 498, 494}},
            {{22, 24, 28, 26}, {498, 500, 496, 494}},
            {{30, 31, 27, 26}, {498, 499, 503, 502}},
            {{49, 51, 23, 21}, {493, 495, 389, 387}},
            {{25, 21, 23, 27}, {499, 495, 493, 497}},
            {{30, 4, 33, 31}, {503, 505, 490, 502}},
            {{28, 25, 29, 7}, {492, 501, 497, 500}},
            {{18, 8, 14, 16}, {477, 476, 473, 478}},
            {{28, 7, 30, 26}, {498, 502, 492, 500}},
            {{52, 49, 21, 24}, {496, 493, 387, 390}},
            {{29, 25, 27, 31}, {503, 499, 497, 501}},
            {{5, 4, 30, 7}, {492, 502, 490, 491}},
            {{7, 29, 32, 5}, {491, 504, 501, 492}},
            {{28, 24, 21, 25}, {497, 493, 496, 500}},
            {{31, 33, 32, 29}, {501, 504, 505, 503}},
            {{52, 24, 22, 50}, {388, 494, 496, 390}},
        },
        .prims08 = {
            {{0, 17, 37, 46}, {347, 489, 347}, {446, 507, 446}, {{93, 124}, {100, 100}, {78, 108}}, 0x00, 5},
            {{0, 46, 56, 17}, {347, 349, 347}, {446, 448, 446}, {{78, 108}, {83, 130}, {93, 124}}, 0x00, 5},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 40, .normal_base = 508, .group_count_a = 5, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 17,
            .prim_count = {[2] = 1, [3] = 2, [4] = 31, [5] = 4, [6] = 11, [7] = 17, [8] = 2},
            .bbox = {
                {0, -3902, -5287, 0}, {4269, 7070, 3459, 0}, {0, -3902, 3459, 0},
                {0, -3902, -5287, 0}, {4269, -3902, 3459, 0}, {0, 7070, 3459, 0},
            },
        },
        .vertices = {
            {3089, 2818, 1162, 0}, {4112, 3501, -3571, 0}, {2844, 2469, -4400, 0},
            {1097, 2516, -4270, 0}, {2588, 4013, -1178, 0}, {3032, 3861, -1292, 0},
            {2681, 1063, -4303, 0}, {3741, 5084, -1887, 0}, {3837, -714, -959, 0},
            {3597, 3857, -1337, 0}, {1435, 1544, 2023, 0}, {3801, -1531, 1465, 0},
            {3566, 106, -3173, 0}, {2615, 4249, -2049, 0}, {4240, 603, -1412, 0},
            {2833, -229, 1926, 0}, {3852, 1674, 731, 0}, {1408, 1307, 1372, 0}, {3517, 517, 757, 0},
            {3321, 3048, 320, 0}, {2406, -265, -3640, 0}, {3902, 6826, -3931, 0},
            {3296, 6628, -3796, 0}, {3483, 7070, -3801, 0}, {3666, 6437, -3926, 0},
            {4270, 6305, -2420, 0}, {3563, 6206, -2581, 0}, {3883, 6527, -2251, 0},
            {3979, 6015, -2710, 0}, {3995, 5348, -1546, 0}, {3306, 5285, -1686, 0},
            {3598, 5518, -1344, 0}, {3066, 3642, -692, 0}, {2633, 3804, -565, 0},
            {3970, 1447, -4119, 0}, {2111, -2292, 3284, 0}, {1875, 3583, -3231, 0},
            {2054, 3774, -576, 0}, {3111, 3611, -3401, 0}, {645, 1007, 2471, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 21}, {
            {2331, 2010, 2703, 0}, {309, 1242, -3891, 0}, {-838, 1878, -3542, 0},
            {-699, 3835, 1256, 0}, {618, 3788, 1431, 0}, {548, -1459, -3788, 0},
            {749, 3953, 768, 0}, {847, 1929, 3512, 0}, {3667, 555, 1739, 0}, {537, 4057, -168, 0},
            {2462, 1064, 3096, 0}, {3772, 377, 1551, 0}, {2457, 2793, 1715, 0},
            {807, -2339, -3264, 0}, {1242, 3159, 2292, 0}, {-215, 3302, 2414, 0},
            {1999, 201, 3569, 0}, {-113, 3257, -2482, 0}, {-603, 3722, 1600, 0},
            {329, 3568, -1984, 0}, {844, 1762, 3600, 0},
        } },
        .group1 = { {{178, 102, 0, 0}, 13}, {
            {695, 2923, -2784, 0}, {309, 1242, -3891, 0}, {548, -1459, -3788, 0},
            {4014, -632, -519, 0}, {749, 3953, 768, 0}, {2680, -2310, -2063, 0},
            {3838, -1413, -228, 0}, {1689, -274, 3722, 0}, {1570, 637, 3729, 0},
            {-1537, 530, 3760, 0}, {807, -2339, -3264, 0}, {2074, -1077, -3364, 0},
            {329, 3568, -1984, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {-3990, 910, -170, 0}, {-3783, -1366, 778, 0}, {-2497, 3125, -882, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 3}, {
            {4014, -632, -519, 0}, {3667, 555, 1739, 0}, {3772, 377, 1551, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 3}, {
            {3838, -1413, -228, 0}, {1689, -274, 3722, 0}, {2863, 3733, 5677, 0},
        } },
        .group5 = { {{127, 127, 127, 3}, 16}, {
            {-3717, 5017, -3920, 0}, {2151, -3851, -5908, 0}, {1842, -4504, -5539, 0},
            {6668, 2052, -2386, 0}, {-6532, -2630, 2185, 0}, {-2048, 6971, 1254, 0},
            {1996, -6969, -1343, 0}, {7268, 1074, 617, 0}, {-7207, -1379, -721, 0},
            {-1281, 6020, 4058, 0}, {1503, -6027, -3971, 0}, {6749, -973, 2804, 0},
            {-6729, 998, -2844, 0}, {-1527, 4497, 5639, 0}, {6925, 1347, 2142, 0},
            {-387, 5944, 4345, 0},
        } },
        .group6 = { {{127, 127, 127, 3}, 2}, {
            {966, 7303, -302, 0}, {1590, 2074, 3154, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(37, 2597), BAG2_COPY_OUT(13, 2573), BAG2_COPY_OUT(9, 2569),
            BAG2_COPY_OUT(1, 2561), BAG2_COPY_OUT(34, 2594), BAG2_COPY_OUT(14, 2574),
            BAG2_COPY_OUT(16, 2576), BAG2_COPY_OUT(19, 2579),
        },
        .copy_in = {
            BAG2_COPY_IN(2171, 40), BAG2_COPY_IN(263, 41), BAG2_COPY_IN(264, 42),
            BAG2_COPY_IN(2177, 43), BAG2_COPY_IN(260, 44), BAG2_COPY_IN(2174, 45),
            BAG2_COPY_IN(2173, 46), BAG2_COPY_IN(258, 47), BAG2_COPY_IN(265, 48),
            BAG2_COPY_IN(2140, 49), BAG2_COPY_IN(2141, 50), BAG2_COPY_IN(2142, 51),
            BAG2_COPY_IN(2143, 52), BAG2_COPY_IN(2176, 53), BAG2_COPY_IN(2179, 54),
            BAG2_COPY_IN(256, 55), BAG2_COPY_IN(2180, 56),
        },
        .prims02 = {
            {{0, 10, 17, 37}, 542, {0, 0}, {{114, 34}, {113, 34}, {111, 32}}, 0x00, 1},
        },
        .prims03 = {
            {{45, 56, 39, 43}, 543, {{114, 36}, {114, 35}, {113, 35}, {114, 36}}, 0x00, 1},
            {{10, 39, 56, 17}, 544, {{113, 34}, {113, 35}, {114, 35}, {114, 34}}, 0x00, 1},
        },
        .prims04 = {
            {{0, 18, 15, 0}, {519, 518, 508}, {0, 0}, {{141, 36}, {136, 40}, {136, 22}}, 0x00, 1},
            {{0, 43, 15, 35}, {345, 518, 524}, {0, 0}, {{121, 40}, {135, 41}, {129, 56}}, 0x00, 1},
            {{0, 10, 0, 15}, {515, 508, 518}, {0, 0}, {{124, 29}, {136, 22}, {136, 40}}, 0x00, 1},
            {{0, 36, 40, 3}, {525, 351, 510}, {0, 0}, {{138, 28}, {141, 28}, {140, 24}}, 0x00, 1},
            {{0, 9, 19, 32}, {514, 520, 522}, {0, 0}, {{141, 14}, {138, 19}, {137, 14}}, 0x00, 1},
            {{0, 41, 42, 8}, {85, 91, 545}, {0, 0}, {{150, 59}, {139, 60}, {139, 50}}, 0x00, 1},
            {{0, 11, 44, 35}, {516, 90, 524}, {0, 0}, {{144, 50}, {143, 63}, {129, 56}}, 0x00, 1},
            {{0, 5, 9, 32}, {512, 514, 522}, {0, 0}, {{137, 13}, {142, 13}, {137, 14}}, 0x00, 1},
            {{0, 53, 3, 40}, {352, 510, 351}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 37, 13, 4}, {526, 517, 511}, {0, 0}, {{129, 13}, {134, 10}, {133, 12}}, 0x00, 1},
            {{0, 8, 42, 11}, {545, 91, 546}, {0, 0}, {{150, 59}, {139, 60}, {139, 50}}, 0x00, 1},
            {{0, 54, 35, 55}, {346, 524, 78}, {0, 0}, {{111, 57}, {129, 56}, {127, 66}}, 0x00, 1},
            {{0, 11, 35, 15}, {516, 524, 518}, {0, 0}, {{144, 50}, {129, 56}, {135, 41}}, 0x00, 1},
            {{0, 4, 13, 5}, {511, 517, 512}, {0, 0}, {{133, 12}, {134, 10}, {137, 13}}, 0x00, 1},
            {{0, 40, 36, 13}, {351, 525, 517}, {0, 0}, {{138, 28}, {141, 28}, {140, 24}}, 0x00, 1},
            {{0, 13, 9, 5}, {517, 514, 512}, {0, 0}, {{134, 10}, {142, 13}, {137, 13}}, 0x00, 1},
            {{0, 18, 0, 19}, {519, 508, 520}, {0, 0}, {{141, 36}, {136, 22}, {138, 19}}, 0x00, 1},
            {{0, 33, 37, 4}, {523, 526, 511}, {0, 0}, {{134, 13}, {129, 13}, {133, 12}}, 0x00, 1},
            {{0, 41, 20, 48}, {85, 521, 87}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 42, 44, 11}, {91, 90, 546}, {0, 0}, {{150, 59}, {139, 60}, {139, 50}}, 0x00, 1},
            {{0, 53, 20, 6}, {352, 521, 513}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 44, 55, 35}, {90, 78, 524}, {0, 0}, {{143, 63}, {127, 66}, {129, 56}}, 0x00, 1},
            {{0, 43, 35, 54}, {345, 524, 346}, {0, 0}, {{121, 40}, {129, 56}, {111, 57}}, 0x00, 1},
            {{0, 48, 20, 53}, {87, 521, 352}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 11, 18, 8}, {546, 547, 545}, {0, 0}, {{139, 50}, {143, 39}, {151, 45}}, 0x00, 1},
            {{0, 11, 15, 18}, {516, 518, 519}, {0, 0}, {{142, 50}, {135, 41}, {141, 36}}, 0x00, 1},
            {{0, 54, 55, 47}, {346, 78, 80}, {0, 0}, {{111, 57}, {127, 66}, {113, 67}}, 0x00, 1},
            {{0, 13, 36, 38}, {517, 525, 527}, {0, 0}, {{138, 28}, {141, 28}, {140, 24}}, 0x00, 1},
            {{0, 38, 9, 13}, {527, 514, 517}, {0, 0}, {{141, 17}, {142, 13}, {134, 10}}, 0x00, 1},
            {{0, 10, 15, 43}, {515, 518, 345}, {0, 0}, {{124, 29}, {135, 41}, {121, 40}}, 0x00, 1},
            {{0, 43, 39, 10}, {345, 528, 515}, {0, 0}, {{121, 40}, {117, 33}, {124, 29}}, 0x00, 1},
        },
        .prims05 = {
            {{33, 0, 10, 37}, {526, 515, 508, 523}, {{129, 13}, {124, 29}, {136, 22}, {134, 14}}, 0x00, 1, {0, 0}},
            {{19, 0, 33, 32}, {522, 523, 508, 520}, {{137, 14}, {134, 14}, {136, 22}, {138, 19}}, 0x00, 1, {0, 0}},
            {{3, 53, 6, 2}, {509, 513, 352, 510}, {{138, 30}, {140, 29}, {139, 27}, {137, 28}}, 0x00, 1, {0, 0}},
            {{38, 36, 3, 2}, {509, 510, 525, 527}, {{139, 27}, {137, 28}, {138, 30}, {140, 29}}, 0x00, 1, {0, 0}},
        },
        .prims06 = {
            {{0, 1, 2, 34}, {529, 530, 540}, {0, 0}},
            {{0, 41, 12, 20}, {95, 534, 539}, {0, 0}},
            {{0, 34, 2, 6}, {540, 530, 531}, {0, 0}},
            {{0, 8, 14, 12}, {532, 535, 534}, {0, 0}},
            {{0, 8, 12, 41}, {532, 534, 95}, {0, 0}},
            {{0, 19, 16, 18}, {538, 536, 537}, {0, 0}},
            {{0, 6, 20, 12}, {531, 539, 534}, {0, 0}},
            {{0, 6, 12, 34}, {531, 534, 540}, {0, 0}},
            {{0, 38, 1, 9}, {541, 529, 533}, {0, 0}},
            {{0, 14, 34, 12}, {535, 540, 534}, {0, 0}},
            {{0, 2, 1, 38}, {530, 529, 541}, {0, 0}},
        },
        .prims07 = {
            {{50, 51, 23, 22}, {555, 556, 424, 423}},
            {{22, 23, 27, 26}, {559, 560, 556, 555}},
            {{22, 26, 28, 24}, {557, 561, 559, 555}},
            {{30, 26, 27, 31}, {564, 560, 559, 563}},
            {{49, 21, 23, 51}, {424, 556, 554, 422}},
            {{25, 27, 23, 21}, {554, 556, 560, 558}},
            {{30, 31, 33, 4}, {551, 566, 564, 563}},
            {{28, 7, 29, 25}, {558, 562, 553, 561}},
            {{18, 16, 14, 8}, {532, 535, 536, 537}},
            {{28, 26, 30, 7}, {553, 563, 559, 561}},
            {{52, 24, 21, 49}, {422, 554, 557, 425}},
            {{29, 31, 27, 25}, {558, 560, 564, 562}},
            {{5, 7, 30, 4}, {551, 563, 553, 552}},
            {{7, 5, 32, 29}, {562, 565, 552, 553}},
            {{28, 25, 21, 24}, {557, 554, 558, 561}},
            {{31, 29, 32, 33}, {566, 565, 562, 564}},
            {{52, 50, 22, 24}, {557, 555, 423, 425}},
        },
        .prims08 = {
            {{0, 46, 37, 17}, {347, 550, 347}, {446, 568, 446}, {{78, 108}, {100, 100}, {93, 124}}, 0x00, 5},
            {{0, 17, 56, 46}, {347, 349, 347}, {446, 448, 446}, {{93, 124}, {83, 130}, {78, 108}}, 0x00, 5},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 11: type 1, parent 8, next sibling 12, first child 13, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 569, .group_count_a = 1, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 8,
            .prim_count = {[6] = 42, [7] = 8},
            .bbox = {
                {-2652, -955, -3407, 0}, {2652, 3327, 3273, 0}, {-2652, -955, -3407, 0},
                {2652, -955, -3407, 0}, {-2652, -955, 3273, 0}, {-2652, 3327, -3407, 0},
            },
        },
        .vertices = {
            {-1048, 633, -3009, 0}, {2652, 949, 1082, 0}, {0, 904, 1458, 0}, {0, 3226, -1446, 0},
            {-754, 2149, -3407, 0}, {-1189, 3328, -1200, 0}, {0, 2122, -1354, 0},
            {-1658, 2190, 99, 0}, {0, 2899, -2850, 0}, {0, -210, 3273, 0}, {1768, 1984, -2968, 0},
            {-1610, 2902, -2015, 0}, {1189, 3328, -1200, 0}, {0, 1177, 1433, 0},
            {-1330, 1651, -223, 0}, {-2652, 949, 1082, 0}, {0, 431, 2993, 0},
            {2593, 2000, -1062, 0}, {754, 2149, -3407, 0}, {1408, 1155, 906, 0},
            {1569, 1606, 887, 0}, {-1569, 1606, 887, 0}, {1048, 633, -3009, 0},
            {-1768, 1984, -2968, 0}, {1330, 1651, -223, 0}, {1610, 2902, -2015, 0},
            {-2593, 2000, -1062, 0}, {-1408, 1155, 906, 0}, {1658, 2190, 99, 0},
        },
        .group0 = { {{204, 147, 130, 0}, 7}, {
            {0, -342, -4082, 0}, {-2270, -1021, -3253, 0}, {-3618, -1244, -1463, 0},
            {2270, -1021, -3253, 0}, {3372, -1260, 1955, 0}, {-3372, -1260, 1955, 0},
            {3618, -1244, -1463, 0},
        } },
        .group1 = { {{127, 127, 127, 3}, 29}, {
            {-2692, -4336, -5320, 0}, {5608, 2329, 4182, 0}, {0, 4641, 5729, 0},
            {0, -615, -7347, 0}, {-1494, 1908, -6963, 0}, {-4086, -1839, -5855, 0},
            {0, 7090, -2023, 0}, {-6512, -2239, -2634, 0}, {0, 6159, -4053, 0}, {0, -1653, 7185, 0},
            {5564, 819, -4767, 0}, {-2120, 6987, 1025, 0}, {4086, -1839, -5855, 0},
            {0, -3, 7373, 0}, {-6744, 2178, -2031, 0}, {-5608, 2329, 4182, 0}, {0, 6145, 4074, 0},
            {5113, 5150, 1300, 0}, {1494, 1908, -6963, 0}, {3108, 4382, 5050, 0},
            {6070, -2268, 3518, 0}, {-6070, -2268, 3518, 0}, {2692, -4336, -5320, 0},
            {-5564, 819, -4767, 0}, {6744, 2178, -2031, 0}, {2120, 6987, 1025, 0},
            {-5113, 5150, 1300, 0}, {-3108, 4382, 5050, 0}, {6512, -2239, -2634, 0},
        } },
        .group2 = { {{127, 127, 127, 2}, 3}, {
            {0, -3, 6144, 0}, {5058, -1890, 2932, 0}, {-5058, -1890, 2932, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 2829), BAG2_COPY_OUT(21, 2837), BAG2_COPY_OUT(7, 2823),
            BAG2_COPY_OUT(5, 2821), BAG2_COPY_OUT(3, 2819), BAG2_COPY_OUT(12, 2828),
            BAG2_COPY_OUT(28, 2844), BAG2_COPY_OUT(20, 2836),
        },
        .copy_in = {
            BAG2_COPY_IN(2341, 29), BAG2_COPY_IN(2171, 30), BAG2_COPY_IN(2597, 31),
            BAG2_COPY_IN(2173, 32), BAG2_COPY_IN(2170, 33), BAG2_COPY_IN(2172, 34),
            BAG2_COPY_IN(2573, 35), BAG2_COPY_IN(2317, 36),
        },
        .prims06 = {
            {{0, 1, 31, 9}, {577, 568, 585}, {0, 0}},
            {{0, 10, 35, 17}, {586, 567, 593}, {0, 0}},
            {{0, 12, 24, 28}, {588, 600, 604}, {0, 0}},
            {{0, 13, 2, 27}, {589, 578, 603}, {0, 0}},
            {{0, 3, 6, 12}, {579, 582, 588}, {0, 0}},
            {{0, 20, 19, 13}, {596, 595, 589}, {0, 0}},
            {{0, 19, 2, 13}, {595, 578, 589}, {0, 0}},
            {{0, 26, 36, 23}, {602, 506, 599}, {0, 0}},
            {{0, 23, 11, 26}, {599, 587, 602}, {0, 0}},
            {{0, 36, 33, 0}, {506, 444, 576}, {0, 0}},
            {{0, 6, 24, 12}, {582, 600, 588}, {0, 0}},
            {{0, 1, 17, 35}, {577, 593, 567}, {0, 0}},
            {{0, 17, 25, 10}, {593, 601, 586}, {0, 0}},
            {{0, 7, 14, 5}, {583, 590, 581}, {0, 0}},
            {{0, 35, 31, 1}, {567, 568, 577}, {0, 0}},
            {{0, 16, 2, 19}, {592, 578, 595}, {0, 0}},
            {{0, 6, 11, 25}, {582, 587, 601}, {0, 0}},
            {{0, 27, 21, 13}, {603, 597, 589}, {0, 0}},
            {{0, 6, 25, 17}, {582, 601, 593}, {0, 0}},
            {{0, 15, 29, 36}, {591, 507, 506}, {0, 0}},
            {{0, 24, 6, 17}, {600, 582, 593}, {0, 0}},
            {{0, 36, 26, 15}, {506, 602, 591}, {0, 0}},
            {{0, 16, 15, 27}, {592, 591, 603}, {0, 0}},
            {{0, 19, 1, 16}, {595, 577, 592}, {0, 0}},
            {{0, 9, 31, 32}, {585, 568, 446}, {0, 0}},
            {{0, 5, 14, 6}, {581, 590, 582}, {0, 0}},
            {{0, 16, 1, 9}, {592, 577, 585}, {0, 0}},
            {{0, 5, 6, 3}, {581, 582, 579}, {0, 0}},
            {{0, 27, 2, 16}, {603, 578, 592}, {0, 0}},
            {{0, 15, 16, 9}, {591, 592, 585}, {0, 0}},
            {{0, 11, 8, 25}, {587, 584, 601}, {0, 0}},
            {{0, 10, 22, 35}, {586, 598, 567}, {0, 0}},
            {{0, 26, 11, 6}, {602, 587, 582}, {0, 0}},
            {{0, 34, 29, 9}, {446, 507, 585}, {0, 0}},
            {{0, 9, 29, 15}, {585, 507, 591}, {0, 0}},
            {{0, 23, 0, 4}, {599, 576, 580}, {0, 0}},
            {{0, 18, 22, 10}, {594, 598, 586}, {0, 0}},
            {{0, 32, 34, 9}, {446, 446, 585}, {0, 0}},
            {{0, 36, 0, 23}, {506, 576, 599}, {0, 0}},
            {{0, 14, 26, 6}, {590, 602, 582}, {0, 0}},
            {{0, 22, 30, 35}, {598, 445, 567}, {0, 0}},
            {{0, 8, 4, 18}, {584, 580, 594}, {0, 0}},
        },
        .prims07 = {
            {{19, 24, 17, 1}, {577, 593, 600, 595}},
            {{4, 8, 11, 23}, {599, 587, 584, 580}},
            {{18, 10, 25, 8}, {584, 601, 586, 594}},
            {{21, 27, 14, 7}, {583, 590, 603, 597}},
            {{27, 15, 26, 14}, {590, 602, 591, 603}},
            {{18, 4, 0, 22}, {598, 576, 580, 594}},
            {{20, 28, 24, 19}, {595, 600, 604, 596}},
            {{30, 22, 0, 33}, {444, 576, 598, 445}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3805, -1774}, 0},
    },
    /* node 12: type 0, parent 8, next sibling -1, first child -1, next root -1 */
    .node12 = {0, {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-1988, -6473, -5851}, 0}},
    /* node 13: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 165, .normal_base = 608, .group_count_a = 4, .group_count_b = 3, .copy_out_count = 0, .copy_in_count = 8,
            .prim_count = {[5] = 9, [6] = 148, [7] = 85},
            .bbox = {
                {-3478, -1336, -3621, 0}, {3478, 9390, 6221, 0}, {-3820, -1336, -2733, 0},
                {2658, -1336, -4526, 0}, {-1213, -1336, 6686, 0}, {-3820, 9390, -2733, 0},
            },
        },
        .vertices = {
            {-1776, 6071, 105, 0}, {-979, 1117, 3923, 0}, {-2515, 615, -203, 0},
            {1290, -87, 3733, 0}, {-2144, 1317, -1132, 0}, {-1251, 5552, -1869, 0},
            {-1238, 4186, -2598, 0}, {-2059, 4249, -1816, 0}, {-2227, 668, -240, 0},
            {-1310, 1253, 4144, 0}, {-1619, 4724, 2235, 0}, {-725, 2423, 2984, 0},
            {-1220, 1646, 2867, 0}, {-2122, 1741, 2327, 0}, {-2425, 2744, 1789, 0},
            {-2213, 3871, 1883, 0}, {-621, 6217, -1719, 0}, {-623, 5127, -2586, 0},
            {-999, -950, 5368, 0}, {999, -950, 5368, 0}, {1412, -16, 5721, 0}, {999, 917, 6075, 0},
            {-964, 246, 3285, 0}, {811, 4713, 2812, 0}, {292, 3955, 2873, 0},
            {-2211, 2171, 1542, 0}, {-2399, 1265, 296, 0}, {2554, 2020, 1020, 0},
            {-3199, 3328, -487, 0}, {964, 246, 3285, 0}, {0, 4153, 2989, 0}, {-1425, 6190, 1416, 0},
            {-811, 4713, 2812, 0}, {-292, 3955, 2873, 0}, {-1114, 4472, 2992, 0},
            {-635, 3848, 3043, 0}, {-1782, 4493, 2509, 0}, {-487, 6462, 1545, 0},
            {-185, 5276, 2745, 0}, {-326, 5870, 2358, 0}, {-238, 6327, 3526, 0},
            {-1299, 6398, -547, 0}, {-893, 9391, 1087, 0}, {-551, 6792, 526, 0},
            {-291, 6806, 4638, 0}, {-634, 6802, -473, 0}, {-568, 3581, -2904, 0},
            {-787, 8580, 3227, 0}, {-611, 3791, -3621, 0}, {-994, 7939, -2692, 0},
            {-996, 9129, -1055, 0}, {-933, 6083, -3497, 0}, {964, 115, 3615, 0},
            {-2508, 866, 1144, 0}, {-2009, 1521, 1927, 0}, {2195, -63, 978, 0}, {0, -729, 3546, 0},
            {-2545, 4389, 939, 0}, {-3478, 2672, -1562, 0}, {2144, 1317, -1132, 0},
            {1251, 5552, -1869, 0}, {1238, 4186, -2598, 0}, {2059, 4249, -1816, 0},
            {2227, 668, -240, 0}, {1310, 1253, 4144, 0}, {1619, 4724, 2235, 0},
            {725, 2423, 2984, 0}, {1220, 1646, 2867, 0}, {2122, 1741, 2327, 0},
            {2425, 2744, 1789, 0}, {2213, 3871, 1883, 0}, {621, 6217, -1719, 0},
            {623, 5127, -2586, 0}, {-2361, 2647, 1285, 0}, {-1290, -87, 3733, 0},
            {-948, 1391, 2571, 0}, {-2133, 3966, 1489, 0}, {-358, 2254, 2710, 0},
            {-2276, 5263, 1149, 0}, {1449, -452, 2360, 0}, {120, 2365, 2973, 0},
            {-2523, 4746, 273, 0}, {-2588, 3242, -988, 0}, {1066, -1102, 1735, 0},
            {436, -751, 2655, 0}, {1425, 6190, 1416, 0}, {1114, 4472, 2992, 0},
            {635, 3848, 3043, 0}, {1782, 4493, 2509, 0}, {487, 6462, 1545, 0}, {185, 5276, 2745, 0},
            {326, 5870, 2358, 0}, {238, 6327, 3526, 0}, {1299, 6398, -547, 0}, {893, 9391, 1087, 0},
            {551, 6792, 526, 0}, {291, 6806, 4638, 0}, {634, 6802, -473, 0}, {568, 3581, -2904, 0},
            {787, 8580, 3227, 0}, {611, 3791, -3621, 0}, {994, 7939, -2692, 0},
            {996, 9129, -1055, 0}, {933, 6083, -3497, 0}, {0, -1170, 1846, 0}, {0, -251, 3241, 0},
            {979, 1209, 3391, 0}, {1846, 712, 2725, 0}, {0, 2060, -2548, 0},
            {-1066, -1102, 1735, 0}, {2009, 1521, 1927, 0}, {-979, 1209, 3391, 0},
            {2205, 5404, -811, 0}, {2423, 4761, -730, 0}, {-2554, 2020, 1020, 0},
            {2399, 1265, 296, 0}, {1690, 5425, 2067, 0}, {-1690, 5425, 2067, 0}, {2258, 709, 28, 0},
            {2649, 3155, -487, 0}, {-2649, 3155, -487, 0}, {2508, 866, 1144, 0},
            {2425, 2779, -1343, 0}, {2655, 2774, -58, 0}, {2515, 1485, 1526, 0},
            {3478, 2672, -1562, 0}, {3073, 1480, -1269, 0}, {3199, 3328, -487, 0},
            {1463, 2500, -2434, 0}, {2515, 615, -203, 0}, {2545, 4389, 939, 0},
            {1776, 6071, 105, 0}, {2211, 2171, 1542, 0}, {2523, 4746, 273, 0},
            {3405, 3264, -1276, 0}, {2588, 3242, -988, 0}, {979, 1117, 3923, 0},
            {358, 2254, 2710, 0}, {948, 1391, 2571, 0}, {2361, 2647, 1285, 0},
            {2133, 3966, 1489, 0}, {2276, 5263, 1149, 0}, {-1846, 712, 2725, 0},
            {0, -1337, 5221, 0}, {0, -304, 3507, 0}, {-120, 2365, 2973, 0}, {-3405, 3264, -1276, 0},
            {-2258, 709, 28, 0}, {0, 1922, 4358, 0}, {-2515, 1485, 1526, 0}, {-2195, -63, 978, 0},
            {0, 1304, 6221, 0}, {-1463, 2500, -2434, 0}, {0, 1616, 4083, 0}, {-2423, 4761, -730, 0},
            {0, 1810, 3451, 0}, {-3073, 1480, -1269, 0}, {-2425, 2779, -1343, 0},
            {-436, -751, 2655, 0}, {-1449, -452, 2360, 0}, {-2655, 2774, -58, 0},
            {-1412, -16, 5721, 0}, {-999, 917, 6075, 0}, {-964, 115, 3615, 0},
            {-2205, 5404, -811, 0},
        },
        .group0 = { {{255, 188, 25, 0}, 32}, {
            {-4022, -550, 544, 0}, {-4017, -479, 642, 0}, {-4031, -692, 231, 0},
            {-2942, 40, 2849, 0}, {-4004, -711, 492, 0}, {-3044, -2230, 1594, 0},
            {-3079, 2657, 488, 0}, {-4053, -569, 151, 0}, {-2407, -1302, 3048, 0},
            {-4041, -589, 317, 0}, {-2757, -3001, -414, 0}, {-3544, 1263, 1620, 0},
            {-2213, -2288, -2577, 0}, {-3156, 1579, -2080, 0}, {-3122, 2489, -914, 0},
            {-3136, 360, -2611, 0}, {4022, -550, 544, 0}, {4017, -479, 642, 0},
            {4031, -692, 231, 0}, {2942, 40, 2849, 0}, {4004, -711, 492, 0}, {3044, -2230, 1594, 0},
            {3079, 2657, 488, 0}, {4053, -569, 151, 0}, {2407, -1302, 3048, 0},
            {4041, -589, 317, 0}, {2757, -3001, -414, 0}, {3544, 1263, 1620, 0},
            {2213, -2288, -2577, 0}, {3156, 1579, -2080, 0}, {3122, 2489, -914, 0},
            {3136, 360, -2611, 0},
        } },
        .group1 = { {{204, 147, 130, 0}, 84}, {
            {-2983, 2807, 34, 0}, {-2454, -2832, 1654, 0}, {-1926, -1982, -3023, 0},
            {-2432, 2099, -2541, 0}, {-2156, 556, -3438, 0}, {-3207, 973, -2355, 0},
            {-2306, -3111, -1334, 0}, {-3111, 1457, 2231, 0}, {-2045, 2831, -2140, 0},
            {-1821, 1574, -3314, 0}, {971, 1348, 3744, 0}, {31, 97, 4095, 0}, {-3822, -15, 1474, 0},
            {-3901, -886, 880, 0}, {3984, 98, 946, 0}, {-355, 3681, 1760, 0}, {0, 182, 4092, 0},
            {-2129, 3149, 1526, 0}, {-971, 1348, 3744, 0}, {-31, 97, 4095, 0},
            {-1248, 3412, 1891, 0}, {-659, 666, 3987, 0}, {-1357, 2595, 2864, 0},
            {-2359, 3262, -755, 0}, {-1864, 3601, 581, 0}, {-2038, 3484, -698, 0},
            {-909, -373, -3977, 0}, {-3904, 303, 1202, 0}, {-3234, -299, -2496, 0},
            {1926, -1982, -3023, 0}, {2432, 2099, -2541, 0}, {2156, 556, -3438, 0},
            {3207, 973, -2355, 0}, {2306, -3111, -1334, 0}, {3111, 1457, 2231, 0},
            {2045, 2831, -2140, 0}, {1821, 1574, -3314, 0}, {-3964, -81, 1030, 0},
            {-3838, 872, 1135, 0}, {-3553, 1772, 1006, 0}, {-3957, 1056, -54, 0},
            {-1419, 3583, -1388, 0}, {2129, 3149, 1526, 0}, {1248, 3412, 1891, 0},
            {659, 666, 3987, 0}, {1357, 2595, 2864, 0}, {2359, 3262, -755, 0}, {1864, 3601, 581, 0},
            {2038, 3484, -698, 0}, {909, -373, -3977, 0}, {0, -1459, -3827, 0},
            {3359, 2010, -1208, 0}, {3867, 843, -1055, 0}, {-3984, 98, 946, 0},
            {3901, -886, 880, 0}, {2289, 1735, 2920, 0}, {-2289, 1735, 2920, 0},
            {1994, -1948, 3001, 0}, {3093, 2482, 1026, 0}, {-3093, 2482, 1026, 0},
            {1499, 724, -3743, 0}, {3810, 296, 1475, 0}, {3234, -299, -2496, 0},
            {2987, -2272, -1641, 0}, {355, 3681, 1760, 0}, {2047, -1065, -3384, 0},
            {2454, -2832, 1654, 0}, {3904, 303, 1202, 0}, {2983, 2807, 34, 0}, {3822, -15, 1474, 0},
            {3957, 1056, -54, 0}, {555, 3242, -2440, 0}, {1419, 3583, -1388, 0},
            {3964, -81, 1030, 0}, {3838, 872, 1135, 0}, {3553, 1772, 1006, 0},
            {-555, 3242, -2440, 0}, {-1994, -1948, 3001, 0}, {-2047, -1065, -3384, 0},
            {-3867, 843, -1055, 0}, {-2987, -2272, -1641, 0}, {-1499, 724, -3743, 0},
            {-3810, 296, 1475, 0}, {-3359, 2010, -1208, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 16}, {
            {1163, -783, 3849, 0}, {-747, -1598, 3697, 0}, {-3250, -1352, 2095, 0},
            {-4064, -422, 295, 0}, {-3860, 1250, 559, 0}, {-856, 1268, 3800, 0},
            {989, 267, 3966, 0}, {-2993, 1722, 2204, 0}, {-1163, -783, 3849, 0},
            {747, -1598, 3697, 0}, {3250, -1352, 2095, 0}, {4064, -422, 295, 0},
            {3860, 1250, 559, 0}, {856, 1268, 3800, 0}, {-989, 267, 3966, 0}, {2993, 1722, 2204, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 1}, {
            {0, -1451, 3831, 0},
        } },
        .group4 = { {{51, 51, 51, 2}, 54}, {
            {-2684, 3996, -3117, 0}, {4408, -1589, -3305, 0}, {-4507, 3075, -1767, 0},
            {-4355, 2040, 3124, 0}, {1628, -1096, 5388, 0}, {-1046, -2237, 5175, 0},
            {-4549, -1892, 2934, 0}, {-5689, -591, 413, 0}, {-5405, 1750, 782, 0},
            {-3587, -4235, -1443, 0}, {3587, -4235, -1443, 0}, {5729, -116, 206, 0},
            {3618, 4198, 1471, 0}, {1360, 1887, 5242, 0}, {44, 136, 5733, 0}, {-5350, -21, 2063, 0},
            {-1360, 1887, 5242, 0}, {-43, 136, 5733, 0}, {-1198, 1775, 5320, 0},
            {1384, 373, 5552, 0}, {-4190, 2411, 3085, 0}, {1945, 331, -5384, 0},
            {-4141, -3825, 1053, 0}, {0, -4273, -3824, 0}, {4507, 3075, -1767, 0},
            {4355, 2040, 3124, 0}, {-1628, -1096, 5388, 0}, {1046, -2237, 5175, 0},
            {4549, -1892, 2934, 0}, {5689, -591, 413, 0}, {5405, 1750, 782, 0},
            {-5549, -113, 1442, 0}, {-4408, -1589, -3305, 0}, {328, -4164, 3929, 0},
            {-5373, 1221, 1589, 0}, {2793, -1456, 4792, 0}, {1198, 1775, 5320, 0},
            {-1384, 373, 5552, 0}, {4190, 2411, 3085, 0}, {4141, -3824, 1053, 0},
            {5350, -21, 2063, 0}, {2684, 3996, -3117, 0}, {-2793, -1456, 4792, 0},
            {-328, -4164, 3929, 0}, {5549, -113, 1442, 0}, {5373, 1221, 1589, 0},
            {0, -5390, -1957, 0}, {0, -828, -5674, 0}, {0, 5722, -377, 0}, {0, 5443, 1805, 0},
            {0, 5420, -1872, 0}, {-5729, -116, 206, 0}, {-3618, 4198, 1471, 0},
            {-1945, 331, -5384, 0},
        } },
        .group5 = { {{127, 127, 127, 2}, 44}, {
            {-3459, -4667, -2001, 0}, {-3978, -2463, 3982, 0}, {47, 145, 6142, 0},
            {-5733, -23, 2210, 0}, {-5851, -1329, 1320, 0}, {5976, 147, 1419, 0},
            {3978, -2463, 3982, 0}, {0, 272, 6138, 0}, {-46, 146, 6142, 0}, {-6004, -1198, 513, 0},
            {-3171, 3719, 3723, 0}, {5330, -3027, 426, 0}, {3459, -4667, -2001, 0},
            {-2917, 5301, 1067, 0}, {-4379, 2541, 3481, 0}, {3852, -3626, 3124, 0},
            {2332, 1647, 5441, 0}, {2495, -5360, 1672, 0}, {1206, -4784, 3661, 0},
            {0, -5770, 2112, 0}, {0, -4204, 4480, 0}, {4267, 3535, 2655, 0}, {4786, -191, 3848, 0},
            {-2495, -5360, 1672, 0}, {3171, 3719, 3723, 0}, {-4267, 3535, 2655, 0},
            {-5976, 147, 1419, 0}, {5851, -1329, 1320, 0}, {5618, -2112, -1313, 0},
            {6004, -1198, 513, 0}, {5990, -677, 1186, 0}, {5232, 1170, 3001, 0},
            {5733, -23, 2210, 0}, {4379, 2541, 3480, 0}, {2917, 5301, 1067, 0},
            {-4786, -192, 3848, 0}, {-2332, 1647, 5441, 0}, {-5618, -2112, -1313, 0},
            {-5232, 1170, 3001, 0}, {-5330, -3027, 426, 0}, {0, 4755, 3891, 0},
            {-1206, -4784, 3661, 0}, {-3852, -3626, 3124, 0}, {-5990, -677, 1186, 0},
        } },
        .group6 = { {{89, 89, 89, 3}, 17}, {
            {-6334, 2944, -2362, 0}, {718, -7122, -1766, 0}, {-4151, -5601, -2401, 0},
            {-4667, -5464, 1650, 0}, {4667, -5464, 1650, 0}, {6207, -3802, -1174, 0},
            {4151, -5601, -2401, 0}, {0, -7043, -2181, 0}, {5120, 4242, 3186, 0},
            {-5120, 4242, 3186, 0}, {-1468, -7113, 1270, 0}, {-718, -7122, -1766, 0},
            {6334, 2944, -2362, 0}, {1467, -7113, 1270, 0}, {0, 6969, -2407, 0}, {0, 5706, 4669, 0},
            {-6207, -3802, -1174, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2823, 165), BAG2_COPY_IN(2844, 166), BAG2_COPY_IN(2829, 167),
            BAG2_COPY_IN(2819, 168), BAG2_COPY_IN(2828, 169), BAG2_COPY_IN(2821, 170),
            BAG2_COPY_IN(2837, 171), BAG2_COPY_IN(2836, 172),
        },
        .prims05 = {
            {{36, 34, 12, 13}, {726, 725, 729, 731}, {{186, 252}, {168, 250}, {171, 200}, {187, 200}}, 0x00, 8, {0, 0}},
            {{15, 36, 13, 14}, {727, 726, 731, 728}, {{197, 235}, {186, 252}, {187, 200}, {197, 215}}, 0x00, 8, {0, 0}},
            {{11, 12, 34, 35}, {730, 729, 725, 724}, {{161, 213}, {171, 200}, {168, 250}, {160, 233}}, 0x00, 8, {0, 0}},
            {{162, 20, 19, 161}, {740, 740, 740, 740}, {{99, 224}, {149, 245}, {158, 224}, {107, 203}}, 0x00, 9, {0, 0}},
            {{143, 18, 161, 19}, {740, 740, 740, 740}, {{149, 245}, {99, 224}, {107, 245}, {128, 253}}, 0x00, 9, {0, 0}},
            {{151, 21, 20, 162}, {740, 740, 740, 740}, {{107, 203}, {158, 224}, {149, 203}, {128, 195}}, 0x00, 9, {0, 0}},
            {{88, 68, 67, 86}, {737, 733, 734, 739}, {{171, 200}, {168, 250}, {186, 252}, {187, 200}}, 0x00, 8, {0, 0}},
            {{66, 87, 86, 67}, {733, 737, 738, 732}, {{168, 250}, {171, 200}, {161, 213}, {160, 233}}, 0x00, 8, {0, 0}},
            {{70, 69, 68, 88}, {739, 734, 735, 736}, {{187, 200}, {186, 252}, {197, 235}, {197, 215}}, 0x00, 8, {0, 0}},
        },
        .prims06 = {
            {{0, 30, 32, 38}, {656, 658, 661}, {0, 0}},
            {{0, 78, 57, 81}, {679, 667, 680}, {0, 0}},
            {{0, 158, 105, 84}, {836, 815, 813}, {0, 0}},
            {{0, 40, 38, 39}, {613, 611, 612}, {0, 0}},
            {{0, 77, 145, 155}, {809, 831, 835}, {0, 0}},
            {{0, 162, 9, 148}, {793, 743, 789}, {0, 0}},
            {{0, 162, 161, 9}, {793, 792, 743}, {0, 0}},
            {{0, 106, 110, 107}, {816, 819, 817}, {0, 0}},
            {{0, 46, 108, 98}, {666, 690, 689}, {0, 0}},
            {{0, 124, 107, 110}, {826, 817, 819}, {0, 0}},
            {{0, 161, 18, 74}, {792, 750, 773}, {0, 0}},
            {{0, 74, 18, 56}, {773, 750, 764}, {0, 0}},
            {{0, 28, 146, 82}, {655, 716, 681}, {0, 0}},
            {{0, 157, 4, 152}, {721, 642, 718}, {0, 0}},
            {{0, 119, 130, 133}, {698, 707, 710}, {0, 0}},
            {{0, 18, 143, 56}, {750, 787, 764}, {0, 0}},
            {{0, 104, 83, 167}, {814, 812, 605}, {0, 0}},
            {{0, 44, 40, 47}, {616, 613, 619}, {0, 0}},
            {{0, 80, 145, 30}, {811, 831, 802}, {0, 0}},
            {{0, 157, 82, 146}, {721, 681, 716}, {0, 0}},
            {{0, 95, 97, 93}, {687, 688, 686}, {0, 0}},
            {{0, 148, 151, 162}, {789, 790, 793}, {0, 0}},
            {{0, 21, 151, 148}, {753, 790, 789}, {0, 0}},
            {{0, 117, 39, 38}, {696, 662, 661}, {0, 0}},
            {{0, 152, 108, 46}, {718, 690, 666}, {0, 0}},
            {{0, 77, 155, 111}, {809, 835, 820}, {0, 0}},
            {{0, 85, 116, 91}, {682, 695, 685}, {0, 0}},
            {{0, 114, 26, 160}, {821, 799, 838}, {0, 0}},
            {{0, 27, 115, 121}, {800, 822, 824}, {0, 0}},
            {{0, 158, 159, 22}, {836, 837, 796}, {0, 0}},
            {{0, 53, 149, 142}, {804, 833, 830}, {0, 0}},
            {{0, 59, 122, 128}, {669, 700, 705}, {0, 0}},
            {{0, 5, 164, 7}, {643, 723, 645}, {0, 0}},
            {{0, 165, 4, 8}, {571, 642, 646}, {0, 0}},
            {{0, 10, 76, 57}, {647, 678, 667}, {0, 0}},
            {{0, 26, 2, 156}, {653, 641, 720}, {0, 0}},
            {{0, 158, 84, 104}, {836, 813, 814}, {0, 0}},
            {{0, 83, 104, 84}, {812, 814, 813}, {0, 0}},
            {{0, 84, 79, 83}, {813, 810, 812}, {0, 0}},
            {{0, 155, 80, 137}, {835, 811, 828}, {0, 0}},
            {{0, 64, 20, 21}, {765, 752, 753}, {0, 0}},
            {{0, 3, 19, 20}, {742, 751, 752}, {0, 0}},
            {{0, 142, 54, 111}, {830, 805, 820}, {0, 0}},
            {{0, 54, 142, 149}, {805, 830, 833}, {0, 0}},
            {{0, 106, 155, 137}, {816, 835, 828}, {0, 0}},
            {{0, 63, 59, 166}, {673, 669, 575}, {0, 0}},
            {{0, 45, 41, 16}, {665, 663, 648}, {0, 0}},
            {{0, 127, 119, 135}, {704, 698, 712}, {0, 0}},
            {{0, 72, 60, 71}, {676, 670, 675}, {0, 0}},
            {{0, 82, 120, 28}, {681, 699, 655}, {0, 0}},
            {{0, 109, 167, 171}, {818, 605, 607}, {0, 0}},
            {{0, 167, 109, 104}, {605, 818, 814}, {0, 0}},
            {{0, 158, 104, 109}, {836, 814, 818}, {0, 0}},
            {{0, 116, 85, 141}, {695, 682, 715}, {0, 0}},
            {{0, 72, 98, 61}, {676, 689, 671}, {0, 0}},
            {{0, 135, 122, 134}, {712, 700, 711}, {0, 0}},
            {{0, 26, 147, 2}, {653, 717, 641}, {0, 0}},
            {{0, 122, 125, 134}, {700, 702, 711}, {0, 0}},
            {{0, 106, 137, 138}, {816, 828, 829}, {0, 0}},
            {{0, 29, 107, 79}, {801, 817, 810}, {0, 0}},
            {{0, 127, 123, 119}, {704, 701, 698}, {0, 0}},
            {{0, 41, 45, 43}, {663, 665, 664}, {0, 0}},
            {{0, 31, 43, 37}, {657, 664, 660}, {0, 0}},
            {{0, 111, 54, 75}, {820, 805, 808}, {0, 0}},
            {{0, 155, 145, 80}, {835, 831, 811}, {0, 0}},
            {{0, 16, 5, 17}, {648, 643, 649}, {0, 0}},
            {{0, 117, 31, 39}, {696, 657, 662}, {0, 0}},
            {{0, 78, 31, 117}, {679, 657, 696}, {0, 0}},
            {{0, 91, 90, 92}, {628, 627, 629}, {0, 0}},
            {{0, 109, 159, 158}, {818, 837, 836}, {0, 0}},
            {{0, 171, 165, 8}, {574, 571, 646}, {0, 0}},
            {{0, 6, 46, 17}, {644, 666, 649}, {0, 0}},
            {{0, 120, 81, 57}, {699, 680, 667}, {0, 0}},
            {{0, 65, 23, 116}, {674, 650, 695}, {0, 0}},
            {{0, 81, 154, 164}, {680, 719, 723}, {0, 0}},
            {{0, 22, 105, 158}, {796, 815, 836}, {0, 0}},
            {{0, 146, 58, 157}, {716, 668, 721}, {0, 0}},
            {{0, 4, 170, 152}, {642, 570, 718}, {0, 0}},
            {{0, 108, 128, 98}, {690, 705, 689}, {0, 0}},
            {{0, 128, 61, 98}, {705, 671, 689}, {0, 0}},
            {{0, 141, 85, 131}, {715, 682, 708}, {0, 0}},
            {{0, 93, 112, 131}, {686, 691, 708}, {0, 0}},
            {{0, 55, 172, 83}, {806, 606, 812}, {0, 0}},
            {{0, 112, 60, 62}, {691, 670, 672}, {0, 0}},
            {{0, 112, 113, 133}, {691, 692, 710}, {0, 0}},
            {{0, 75, 77, 111}, {808, 809, 820}, {0, 0}},
            {{0, 62, 113, 112}, {672, 692, 691}, {0, 0}},
            {{0, 159, 142, 22}, {837, 830, 796}, {0, 0}},
            {{0, 120, 160, 28}, {699, 722, 655}, {0, 0}},
            {{0, 2, 147, 8}, {840, 852, 841}, {0, 0}},
            {{0, 30, 23, 24}, {656, 650, 651}, {0, 0}},
            {{0, 130, 140, 65}, {707, 714, 674}, {0, 0}},
            {{0, 69, 139, 132}, {770, 785, 781}, {0, 0}},
            {{0, 71, 93, 97}, {675, 686, 688}, {0, 0}},
            {{0, 169, 166, 59}, {572, 575, 669}, {0, 0}},
            {{0, 89, 95, 85}, {683, 687, 682}, {0, 0}},
            {{0, 138, 110, 106}, {829, 819, 816}, {0, 0}},
            {{0, 63, 166, 172}, {673, 575, 573}, {0, 0}},
            {{0, 63, 118, 129}, {845, 849, 850}, {0, 0}},
            {{0, 79, 84, 29}, {810, 813, 801}, {0, 0}},
            {{0, 84, 105, 29}, {813, 815, 801}, {0, 0}},
            {{0, 124, 121, 107}, {826, 824, 817}, {0, 0}},
            {{0, 99, 92, 96}, {635, 629, 632}, {0, 0}},
            {{0, 129, 118, 115}, {706, 697, 694}, {0, 0}},
            {{0, 116, 23, 90}, {695, 650, 684}, {0, 0}},
            {{0, 111, 22, 142}, {820, 796, 830}, {0, 0}},
            {{0, 91, 116, 90}, {685, 695, 684}, {0, 0}},
            {{0, 117, 32, 10}, {696, 658, 647}, {0, 0}},
            {{0, 91, 89, 85}, {685, 683, 682}, {0, 0}},
            {{0, 33, 32, 30}, {659, 658, 656}, {0, 0}},
            {{0, 46, 6, 152}, {666, 644, 718}, {0, 0}},
            {{0, 164, 154, 7}, {723, 719, 645}, {0, 0}},
            {{0, 0, 31, 78}, {640, 657, 679}, {0, 0}},
            {{0, 128, 169, 59}, {705, 572, 669}, {0, 0}},
            {{0, 0, 164, 41}, {640, 723, 663}, {0, 0}},
            {{0, 4, 165, 170}, {642, 571, 570}, {0, 0}},
            {{0, 25, 73, 14}, {756, 772, 748}, {0, 0}},
            {{0, 107, 29, 106}, {817, 801, 816}, {0, 0}},
            {{0, 133, 130, 141}, {710, 707, 715}, {0, 0}},
            {{0, 161, 74, 9}, {792, 773, 743}, {0, 0}},
            {{0, 135, 134, 127}, {712, 711, 704}, {0, 0}},
            {{0, 148, 64, 21}, {789, 765, 753}, {0, 0}},
            {{0, 64, 3, 20}, {765, 742, 752}, {0, 0}},
            {{0, 56, 143, 19}, {764, 787, 751}, {0, 0}},
            {{0, 150, 159, 109}, {834, 837, 818}, {0, 0}},
            {{0, 56, 19, 3}, {764, 751, 742}, {0, 0}},
            {{0, 172, 167, 83}, {606, 605, 812}, {0, 0}},
            {{0, 31, 37, 39}, {657, 660, 662}, {0, 0}},
            {{0, 38, 32, 117}, {661, 658, 696}, {0, 0}},
            {{0, 90, 23, 30}, {684, 650, 656}, {0, 0}},
            {{0, 30, 38, 90}, {656, 661, 684}, {0, 0}},
            {{0, 124, 110, 132}, {826, 819, 827}, {0, 0}},
            {{0, 25, 54, 149}, {798, 805, 833}, {0, 0}},
            {{0, 27, 123, 115}, {800, 825, 822}, {0, 0}},
            {{0, 53, 26, 114}, {804, 799, 821}, {0, 0}},
            {{0, 27, 132, 139}, {654, 709, 713}, {0, 0}},
            {{0, 160, 120, 57}, {722, 699, 667}, {0, 0}},
            {{0, 73, 25, 114}, {677, 652, 693}, {0, 0}},
            {{0, 132, 27, 124}, {827, 800, 826}, {0, 0}},
            {{0, 149, 114, 25}, {833, 821, 798}, {0, 0}},
            {{0, 130, 119, 123}, {707, 698, 701}, {0, 0}},
            {{0, 126, 129, 115}, {703, 706, 694}, {0, 0}},
            {{0, 123, 27, 130}, {701, 654, 707}, {0, 0}},
            {{0, 57, 114, 160}, {667, 693, 722}, {0, 0}},
            {{0, 121, 124, 27}, {824, 826, 800}, {0, 0}},
            {{0, 114, 149, 53}, {821, 833, 804}, {0, 0}},
            {{0, 83, 79, 55}, {812, 810, 806}, {0, 0}},
            {{0, 109, 171, 150}, {818, 607, 834}, {0, 0}},
        },
        .prims07 = {
            {{38, 40, 92, 90}, {627, 629, 613, 611}},
            {{15, 14, 73, 76}, {775, 772, 748, 749}},
            {{35, 33, 77, 11}, {745, 776, 758, 760}},
            {{101, 102, 50, 49}, {621, 622, 638, 637}},
            {{46, 98, 100, 48}, {620, 636, 634, 618}},
            {{33, 30, 145, 77}, {809, 831, 802, 803}},
            {{94, 42, 50, 102}, {638, 622, 614, 630}},
            {{47, 42, 94, 99}, {635, 630, 614, 619}},
            {{96, 44, 47, 99}, {635, 619, 616, 632}},
            {{51, 103, 101, 49}, {621, 637, 639, 623}},
            {{35, 34, 32, 33}, {758, 757, 759, 760}},
            {{100, 103, 51, 48}, {620, 623, 639, 636}},
            {{40, 44, 96, 92}, {629, 632, 616, 613}},
            {{144, 52, 29, 105}, {846, 843, 844, 846}},
            {{45, 50, 42, 43}, {615, 614, 622, 617}},
            {{117, 10, 57, 78}, {679, 667, 647, 696}},
            {{62, 61, 128, 122}, {700, 705, 671, 672}},
            {{68, 110, 138, 67}, {768, 784, 780, 769}},
            {{1, 153, 148, 9}, {743, 789, 791, 741}},
            {{168, 169, 128, 108}, {690, 705, 572, 569}},
            {{163, 1, 9, 74}, {773, 743, 741, 794}},
            {{22, 111, 1, 163}, {855, 839, 848, 842}},
            {{52, 144, 56, 3}, {742, 764, 788, 762}},
            {{72, 71, 101, 103}, {639, 637, 624, 625}},
            {{1, 111, 155, 153}, {853, 854, 848, 839}},
            {{15, 76, 10, 36}, {761, 744, 775, 749}},
            {{7, 157, 152, 6}, {644, 718, 721, 645}},
            {{116, 141, 130, 65}, {674, 707, 715, 695}},
            {{147, 150, 171, 8}, {795, 607, 834, 832}},
            {{26, 53, 150, 147}, {832, 834, 804, 799}},
            {{131, 85, 95, 93}, {686, 687, 682, 708}},
            {{126, 115, 123, 125}, {702, 701, 694, 703}},
            {{135, 119, 133, 113}, {692, 710, 698, 712}},
            {{144, 105, 22, 163}, {855, 842, 846, 846}},
            {{39, 37, 47, 40}, {613, 619, 610, 612}},
            {{17, 5, 7, 6}, {644, 645, 643, 649}},
            {{8, 4, 156, 2}, {641, 720, 642, 646}},
            {{163, 74, 56, 144}, {788, 764, 773, 794}},
            {{24, 137, 80, 30}, {802, 811, 828, 797}},
            {{136, 64, 148, 153}, {791, 789, 765, 782}},
            {{87, 24, 23, 86}, {777, 754, 755, 778}},
            {{52, 3, 64, 136}, {782, 765, 742, 762}},
            {{29, 52, 136, 106}, {847, 851, 844, 843}},
            {{136, 153, 155, 106}, {847, 854, 853, 851}},
            {{60, 112, 93, 71}, {675, 686, 691, 670}},
            {{88, 86, 23, 65}, {766, 754, 777, 779}},
            {{81, 164, 0, 78}, {679, 640, 723, 680}},
            {{0, 41, 43, 31}, {657, 664, 663, 640}},
            {{5, 16, 41, 164}, {723, 663, 648, 643}},
            {{126, 125, 122, 59}, {669, 700, 702, 703}},
            {{36, 10, 32, 34}, {759, 757, 744, 761}},
            {{13, 12, 75, 54}, {763, 774, 746, 747}},
            {{133, 141, 131, 112}, {691, 708, 715, 710}},
            {{46, 48, 51, 17}, {609, 623, 620, 618}},
            {{82, 154, 81, 120}, {699, 680, 719, 681}},
            {{168, 108, 152, 170}, {570, 718, 690, 569}},
            {{115, 118, 55, 121}, {824, 806, 823, 822}},
            {{150, 53, 142, 159}, {837, 830, 804, 834}},
            {{134, 125, 123, 127}, {704, 701, 702, 711}},
            {{91, 92, 99, 89}, {626, 635, 629, 628}},
            {{55, 79, 107, 121}, {824, 817, 810, 806}},
            {{17, 51, 49, 16}, {608, 621, 623, 609}},
            {{37, 43, 42, 47}, {619, 614, 615, 610}},
            {{156, 4, 157, 58}, {668, 721, 642, 720}},
            {{63, 129, 126, 59}, {669, 703, 706, 673}},
            {{135, 113, 62, 122}, {700, 672, 692, 712}},
            {{118, 63, 172, 55}, {806, 606, 807, 823}},
            {{89, 99, 94, 95}, {631, 630, 635, 626}},
            {{12, 11, 77, 75}, {774, 776, 745, 746}},
            {{67, 138, 137, 66}, {767, 783, 784, 768}},
            {{87, 66, 137, 24}, {755, 783, 767, 778}},
            {{82, 157, 7, 154}, {719, 645, 721, 681}},
            {{72, 61, 62, 60}, {670, 672, 671, 676}},
            {{98, 72, 103, 100}, {636, 639, 625, 634}},
            {{16, 49, 50, 45}, {617, 622, 621, 608}},
            {{146, 28, 160, 58}, {668, 722, 655, 716}},
            {{70, 88, 65, 140}, {786, 766, 779, 771}},
            {{71, 97, 102, 101}, {637, 638, 633, 624}},
            {{97, 95, 94, 102}, {638, 630, 631, 633}},
            {{70, 140, 139, 69}, {770, 785, 786, 771}},
            {{139, 140, 130, 27}, {654, 707, 714, 713}},
            {{73, 114, 57, 76}, {678, 667, 693, 677}},
            {{110, 68, 69, 132}, {781, 770, 769, 780}},
            {{54, 25, 14, 13}, {747, 748, 756, 763}},
            {{156, 58, 160, 26}, {653, 722, 668, 720}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2510, 358}, 0},
    },
    /* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 856, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 6,
            .prim_count = {[6] = 11, [8] = 18, [9] = 6},
            .bbox = {
                {-1987, -5721, -2604, 0}, {1644, 774, 2244, 0}, {-3173, -5721, 170, 0},
                {-703, -5721, -2839, 0}, {-234, -5721, 2582, 0}, {-3173, 774, 170, 0},
            },
        },
        .vertices = {
            {-1082, -1620, -2378, 0}, {520, -3301, -1534, 0}, {525, -559, 1657, 0},
            {970, 618, -68, 0}, {305, -2637, 1533, 0}, {-1648, -4333, 1423, 0},
            {-992, -1407, 1748, 0}, {-1478, -5710, 117, 0}, {-911, -5025, -1540, 0},
            {-745, -4429, 2151, 0}, {600, -1502, -1751, 0}, {-1030, -3264, -2157, 0},
            {1133, -3111, 132, 0}, {933, -5722, -66, 0}, {382, -5031, -1330, 0},
            {1273, -4182, 67, 0}, {-1987, -4121, -60, 0}, {369, -4434, 1602, 0},
            {-820, -573, 1852, 0}, {-1844, -3064, -1294, 0}, {1644, -808, 181, 0},
        },
        .group0 = { {{178, 102, 0, 0}, 20}, {
            {-1718, 1892, -3201, 0}, {3048, -356, -2713, 0}, {3128, 492, 2599, 0},
            {1911, -74, 3622, 0}, {-3896, 1032, 731, 0}, {-1691, 483, 3699, 0},
            {-3842, -1328, -504, 0}, {-2245, -1451, -3103, 0}, {181, 395, 4073, 0},
            {2850, 271, -2929, 0}, {-570, -928, -3949, 0}, {4075, -116, 401, 0},
            {4007, -850, -15, 0}, {2050, -875, -3437, 0}, {4088, -188, 164, 0},
            {-3952, 888, 608, 0}, {3097, -167, 2675, 0}, {2686, -899, 2959, 0},
            {-3949, 630, -887, 0}, {4058, 524, 196, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 20}, {
            {-1718, 1892, -3201, 0}, {3048, -356, -2713, 0}, {3128, 492, 2599, 0},
            {1911, -74, 3622, 0}, {-3896, 1032, 731, 0}, {-1691, 483, 3699, 0},
            {-3842, -1328, -504, 0}, {-2245, -1451, -3103, 0}, {181, 395, 4073, 0},
            {2850, 271, -2929, 0}, {-570, -928, -3949, 0}, {4075, -116, 401, 0},
            {4007, -850, -15, 0}, {2050, -875, -3437, 0}, {4088, -188, 164, 0},
            {-3952, 888, 608, 0}, {3097, -167, 2675, 0}, {2686, -899, 2959, 0},
            {-3949, 630, -887, 0}, {4058, 524, 196, 0},
        } },
        .group2 = { {{178, 102, 0, 0}, 7}, {
            {2080, 2903, 2006, 0}, {2071, 1222, 3316, 0}, {2466, 3246, 402, 0},
            {-3248, 970, -2300, 0}, {2850, 271, -2929, 0}, {-3255, 957, -2295, 0},
            {4058, 524, 196, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(17, 3601), BAG2_COPY_OUT(9, 3593), BAG2_COPY_OUT(5, 3589),
            BAG2_COPY_OUT(7, 3591), BAG2_COPY_OUT(8, 3592), BAG2_COPY_OUT(14, 3598),
            BAG2_COPY_OUT(13, 3597),
        },
        .copy_in = {
            BAG2_COPY_IN(2561, 21), BAG2_COPY_IN(2574, 22), BAG2_COPY_IN(2594, 23),
            BAG2_COPY_IN(2569, 24), BAG2_COPY_IN(2579, 25), BAG2_COPY_IN(2576, 26),
        },
        .prims06 = {
            {{0, 2, 25, 3}, {897, 538, 898}, {0, 0}},
            {{0, 0, 10, 21}, {896, 900, 529}, {0, 0}},
            {{0, 18, 6, 22}, {901, 899, 535}, {0, 0}},
            {{0, 2, 3, 20}, {897, 898, 902}, {0, 0}},
            {{0, 3, 21, 10}, {898, 529, 900}, {0, 0}},
            {{0, 25, 24, 3}, {538, 533, 898}, {0, 0}},
            {{0, 25, 2, 26}, {538, 897, 536}, {0, 0}},
            {{0, 0, 23, 22}, {896, 540, 535}, {0, 0}},
            {{0, 20, 3, 10}, {902, 898, 900}, {0, 0}},
            {{0, 3, 24, 21}, {898, 533, 529}, {0, 0}},
            {{0, 21, 23, 0}, {529, 540, 896}, {0, 0}},
        },
        .prims08 = {
            {{0, 11, 8, 14}, {866, 863, 869}, {886, 883, 889}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
            {{0, 0, 22, 19}, {856, 535, 874}, {876, 548, 894}, {{148, 146}, {157, 149}, {152, 155}}, 0x00, 2},
            {{0, 6, 9, 5}, {861, 864, 860}, {881, 884, 880}, {{151, 147}, {151, 161}, {146, 161}}, 0x00, 2},
            {{0, 5, 16, 22}, {860, 871, 535}, {880, 891, 548}, {{152, 166}, {146, 164}, {150, 149}}, 0x00, 2},
            {{0, 22, 26, 18}, {535, 536, 873}, {548, 549, 893}, {{165, 152}, {151, 146}, {154, 142}}, 0x00, 2},
            {{0, 1, 15, 12}, {857, 870, 867}, {877, 890, 887}, {{175, 156}, {165, 161}, {165, 155}}, 0x00, 2},
            {{0, 4, 17, 9}, {859, 872, 864}, {879, 892, 884}, {{156, 153}, {156, 162}, {152, 162}}, 0x00, 2},
            {{0, 19, 8, 11}, {874, 863, 866}, {894, 883, 886}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
            {{0, 7, 16, 5}, {862, 871, 860}, {882, 891, 880}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
            {{0, 19, 11, 0}, {874, 866, 856}, {894, 886, 876}, {{174, 155}, {179, 156}, {181, 147}}, 0x00, 2},
            {{0, 6, 5, 22}, {861, 860, 535}, {881, 880, 548}, {{148, 146}, {152, 162}, {156, 150}}, 0x00, 2},
            {{0, 6, 18, 4}, {861, 873, 859}, {881, 893, 879}, {{154, 146}, {154, 142}, {156, 153}}, 0x00, 2},
            {{0, 22, 16, 19}, {535, 871, 874}, {548, 891, 894}, {{156, 150}, {152, 162}, {151, 155}}, 0x00, 2},
            {{0, 15, 13, 17}, {870, 868, 872}, {890, 888, 892}, {{165, 161}, {166, 169}, {156, 162}}, 0x00, 2},
            {{0, 18, 2, 4}, {873, 858, 859}, {893, 878, 879}, {{154, 142}, {155, 142}, {156, 153}}, 0x00, 2},
            {{0, 6, 4, 9}, {861, 859, 864}, {881, 879, 884}, {{154, 146}, {156, 153}, {152, 162}}, 0x00, 2},
            {{0, 2, 18, 26}, {858, 873, 536}, {878, 893, 549}, {{155, 142}, {154, 142}, {151, 146}}, 0x00, 2},
            {{0, 14, 1, 11}, {869, 857, 866}, {889, 877, 886}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
        },
        .prims09 = {
            {{14, 13, 15, 1}, {857, 870, 868, 869}, {877, 890, 888, 889}, {{175, 156}, {165, 161}, {166, 169}, {174, 165}}, 0x00, 2, {0, 0}},
            {{11, 1, 10, 0}, {856, 865, 857, 866}, {876, 885, 877, 886}, {{181, 147}, {177, 147}, {175, 156}, {179, 156}}, 0x00, 2, {0, 0}},
            {{16, 7, 8, 19}, {874, 863, 862, 871}, {894, 883, 882, 891}, {{178, 154}, {177, 157}, {173, 156}, {174, 154}}, 0x00, 2, {0, 0}},
            {{12, 15, 17, 4}, {859, 872, 870, 867}, {879, 892, 890, 887}, {{156, 153}, {156, 162}, {165, 161}, {165, 155}}, 0x00, 2, {0, 0}},
            {{4, 2, 20, 12}, {867, 875, 858, 859}, {887, 895, 878, 879}, {{165, 155}, {164, 143}, {155, 142}, {156, 153}}, 0x00, 2, {0, 0}},
            {{1, 12, 20, 10}, {865, 875, 867, 857}, {885, 895, 887, 877}, {{177, 147}, {164, 143}, {165, 155}, {175, 156}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4387, 3082, -1514}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 903, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 4, [7] = 11, [8] = 15, [9] = 3},
            .bbox = {
                {-1568, -7466, -1777, 0}, {1714, 1290, 2300, 0}, {-1568, -7466, 2300, 0},
                {-1568, -7466, -1777, 0}, {1714, -7466, 2300, 0}, {-1568, 1290, 2300, 0},
            },
        },
        .vertices = {
            {1031, -6322, 1858, 0}, {-577, 159, -1364, 0}, {-1547, -2357, 266, 0},
            {-957, -2031, -1604, 0}, {-1170, -2641, 1646, 0}, {-979, -6292, -1778, 0},
            {-1569, -6284, -109, 0}, {-797, -700, 1066, 0}, {666, -660, 1130, 0},
            {1715, -6332, -109, 0}, {787, 139, -1154, 0}, {1199, -7467, 23, 0},
            {792, -7461, -1160, 0}, {-662, -7439, -1160, 0}, {792, -7461, 1372, 0},
            {-662, -7439, 1372, 0}, {-1069, -7433, 23, 0}, {1706, -2405, -10, 0},
            {1125, -6323, -1778, 0}, {1085, -2674, 1736, 0}, {-979, -6292, 1858, 0},
            {-207, -1393, 1428, 0}, {1011, -2060, -1393, 0},
        },
        .group0 = { {{178, 102, 0, 0}, 20}, {
            {2305, -887, 3268, 0}, {-4075, 418, -5, 0}, {-2267, 514, -3372, 0},
            {-2385, 837, 3224, 0}, {-2277, -1024, -3247, 0}, {-4009, -837, -78, 0},
            {2489, 157, 3249, 0}, {4010, -833, -9, 0}, {3756, -1635, -13, 0},
            {2037, -2146, -2833, 0}, {-2086, -2109, -2825, 0}, {2169, -1795, 2975, 0},
            {-2210, -1844, 2915, 0}, {-3756, -1633, -69, 0}, {4060, 320, -439, 0},
            {2730, -757, -2958, 0}, {2091, 817, 3426, 0}, {-2408, -943, 3176, 0},
            {-399, -242, 4069, 0}, {2720, 496, -3022, 0},
        } },
        .group1 = { {{178, 102, 0, 0}, 11}, {
            {-2202, 494, -3419, 0}, {-4075, 418, -5, 0}, {-2267, 514, -3372, 0},
            {-2385, 837, 3224, 0}, {-3185, 66, 2574, 0}, {2489, 157, 3249, 0},
            {2483, 170, -3253, 0}, {4060, 320, -439, 0}, {2091, 817, 3426, 0},
            {-399, -242, 4069, 0}, {2720, 496, -3022, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 17}, {
            {-2202, 494, -3419, 0}, {-4075, 418, -5, 0}, {-2267, 514, -3372, 0},
            {-2385, 837, 3224, 0}, {-3185, 66, 2574, 0}, {2489, 157, 3249, 0},
            {2483, 170, -3253, 0}, {3756, -1635, -13, 0}, {2037, -2146, -2833, 0},
            {-2086, -2109, -2825, 0}, {2169, -1795, 2975, 0}, {-2210, -1844, 2915, 0},
            {-3756, -1633, -69, 0}, {4060, 320, -439, 0}, {2091, 817, 3426, 0},
            {-399, -242, 4069, 0}, {2720, 496, -3022, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(14, 3854), BAG2_COPY_OUT(15, 3855), BAG2_COPY_OUT(16, 3856),
            BAG2_COPY_OUT(13, 3853), BAG2_COPY_OUT(12, 3852), BAG2_COPY_OUT(11, 3851),
        },
        .copy_in = {
            BAG2_COPY_IN(3589, 23), BAG2_COPY_IN(3591, 24), BAG2_COPY_IN(3592, 25),
            BAG2_COPY_IN(3593, 26), BAG2_COPY_IN(3597, 27), BAG2_COPY_IN(3598, 28),
            BAG2_COPY_IN(3601, 29),
        },
        .prims06 = {
            {{0, 17, 22, 18}, {917, 922, 918}, {0, 0}},
            {{0, 19, 4, 21}, {919, 906, 921}, {0, 0}},
            {{0, 21, 8, 19}, {921, 909, 919}, {0, 0}},
            {{0, 18, 9, 17}, {918, 910, 917}, {0, 0}},
        },
        .prims07 = {
            {{0, 20, 4, 19}, {919, 906, 920, 903}},
            {{13, 12, 18, 5}, {907, 918, 912, 913}},
            {{3, 5, 18, 22}, {922, 918, 907, 905}},
            {{6, 5, 3, 2}, {904, 905, 907, 908}},
            {{13, 5, 6, 16}, {916, 908, 907, 913}},
            {{12, 11, 9, 18}, {918, 910, 911, 912}},
            {{16, 6, 20, 15}, {915, 920, 908, 916}},
            {{14, 15, 20, 0}, {903, 920, 915, 914}},
            {{19, 17, 9, 0}, {903, 910, 917, 919}},
            {{4, 20, 6, 2}, {904, 908, 920, 906}},
            {{14, 0, 9, 11}, {911, 910, 903, 914}},
        },
        .prims08 = {
            {{0, 27, 17, 19}, {868, 930, 931}, {888, 947, 948}, {{166, 169}, {167, 185}, {156, 187}}, 0x00, 2},
            {{0, 29, 8, 21}, {872, 928, 932}, {892, 939, 949}, {{156, 161}, {160, 173}, {158, 178}}, 0x00, 2},
            {{0, 7, 21, 4}, {927, 932, 926}, {938, 949, 937}, {{160, 174}, {155, 172}, {157, 177}}, 0x00, 2},
            {{0, 23, 21, 7}, {860, 932, 927}, {880, 949, 938}, {{152, 164}, {150, 176}, {157, 172}}, 0x00, 2},
            {{0, 28, 10, 27}, {869, 929, 868}, {889, 940, 888}, {{174, 165}, {174, 168}, {166, 169}}, 0x00, 2},
            {{0, 27, 8, 29}, {868, 928, 872}, {888, 939, 892}, {{166, 169}, {160, 173}, {156, 161}}, 0x00, 2},
            {{0, 23, 26, 21}, {860, 864, 932}, {880, 884, 949}, {{146, 162}, {152, 163}, {151, 177}}, 0x00, 2},
            {{0, 24, 1, 25}, {862, 923, 863}, {882, 934, 883}, {{165, 169}, {175, 168}, {175, 165}}, 0x00, 2},
            {{0, 22, 17, 27}, {933, 930, 868}, {950, 947, 888}, {{175, 183}, {167, 185}, {166, 169}}, 0x00, 2},
            {{0, 21, 26, 29}, {932, 864, 872}, {949, 884, 892}, {{158, 178}, {152, 161}, {156, 161}}, 0x00, 2},
            {{0, 19, 8, 27}, {931, 928, 868}, {948, 939, 888}, {{156, 187}, {160, 173}, {166, 169}}, 0x00, 2},
            {{0, 4, 24, 7}, {926, 862, 927}, {937, 882, 938}, {{153, 180}, {153, 169}, {147, 172}}, 0x00, 2},
            {{0, 23, 7, 24}, {860, 927, 862}, {880, 938, 882}, {{150, 164}, {150, 172}, {157, 169}}, 0x00, 2},
            {{0, 4, 2, 24}, {926, 924, 862}, {937, 935, 882}, {{155, 179}, {161, 179}, {156, 169}}, 0x00, 2},
            {{0, 27, 10, 22}, {868, 929, 933}, {888, 940, 950}, {{166, 169}, {174, 168}, {175, 183}}, 0x00, 2},
        },
        .prims09 = {
            {{1, 3, 22, 10}, {929, 933, 925, 923}, {940, 950, 936, 934}, {{174, 168}, {175, 183}, {176, 182}, {175, 168}}, 0x00, 2, {0, 0}},
            {{25, 1, 10, 28}, {869, 929, 923, 863}, {889, 940, 934, 883}, {{174, 165}, {174, 168}, {175, 168}, {175, 165}}, 0x00, 2, {0, 0}},
            {{1, 24, 2, 3}, {925, 924, 862, 923}, {936, 935, 882, 934}, {{174, 182}, {179, 182}, {178, 169}, {174, 168}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-404, -5623, -149}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child -1, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 951, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[2] = 2, [3] = 4, [4] = 32, [5] = 26},
            .bbox = {
                {-1324, -6378, -1699, 0}, {1349, 374, 2357, 0}, {-1353, -6378, 2323, 0},
                {-1153, -6378, -1739, 0}, {1228, -6378, 2450, 0}, {-1353, 374, 2323, 0},
            },
        },
        .vertices = {
            {1349, -749, -9, 0}, {942, -743, -1522, 0}, {-1239, -711, -9, 0},
            {-832, -717, -1522, 0}, {942, -743, 1614, 0}, {1015, -744, 38, 0},
            {713, -739, -1060, 0}, {713, -739, 1032, 0}, {1180, -3101, -72, 0},
            {880, -2948, -1451, 0}, {263, -2759, -1635, 0}, {934, -4545, -72, 0},
            {638, -4144, -1488, 0}, {163, -3828, -1635, 0}, {693, -4426, 1335, 0},
            {159, -4109, 1445, 0}, {494, -5721, -52, 0}, {406, -5222, -1324, 0},
            {-91, -5020, -1490, 0}, {402, -5477, 1214, 0}, {-95, -5275, 1324, 0},
            {-346, -1893, -1700, 0}, {260, -2934, 1408, 0}, {956, -2949, 1254, 0},
            {-901, -2040, 808, 0}, {-652, -3053, 2358, 0}, {-1250, -2312, 2091, 0},
            {-502, -712, 157, 0}, {-957, -2868, 1531, 0}, {-996, -4254, 2339, 0},
            {-1325, -4221, 2264, 0}, {-1053, -3808, 1796, 0}, {-219, -1816, 2033, 0},
            {-761, -3924, 1920, 0}, {-284, -2828, 1646, 0}, {-395, -721, -1225, 0},
            {-7, -5481, -83, 0}, {485, -2313, 113, 0}, {52, -6379, -52, 0}, {-36, -5880, -1208, 0},
            {-533, -5678, -1358, 0}, {-40, -6135, 1081, 0}, {-537, -5933, 1180, 0},
            {-449, -6139, -83, 0}, {-832, -717, 1614, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4064, 407, 305, 0}, {2057, 963, -3409, 0}, {2818, 1133, 2748, 0},
            {4089, -190, -133, 0}, {3004, 100, -2783, 0}, {-1465, -174, -3821, 0},
            {3971, -993, -135, 0}, {2833, -802, -2847, 0}, {-2640, 99, -3130, 0},
            {2820, -756, 2873, 0}, {-3406, 434, 2234, 0}, {3661, -1826, -191, 0},
            {2489, -1562, -2854, 0}, {-2729, 516, -3011, 0}, {2480, -1605, 2838, 0},
            {-2749, 679, 2959, 0}, {-2641, 1, -3131, 0}, {-153, -2848, 2940, 0},
            {3159, -181, 2601, 0}, {-3225, -970, -2331, 0}, {1969, -181, 3587, 0},
            {-3917, 430, 1118, 0}, {-3876, -727, -1106, 0}, {-2145, -2742, -2158, 0},
            {2037, -2976, 1942, 0}, {-3455, -2145, -484, 0}, {-1055, -1885, -3480, 0},
            {1783, -75, 3687, 0}, {3000, -2411, -1400, 0}, {2326, -3037, 1464, 0},
            {-2573, 1103, -2990, 0}, {-3847, 1407, 39, 0}, {-3762, -1159, -1131, 0},
            {1164, -3907, -394, 0}, {1071, -2949, -2633, 0}, {-2275, -1879, -2841, 0},
            {944, -3211, 2361, 0}, {-2864, -1572, 2470, 0}, {-3926, -1159, -144, 0},
            {-1477, 2009, 3249, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4055, 574, -35, 0}, {2372, 1183, -3123, 0}, {-4025, 760, -55, 0},
            {-2378, 1296, -3073, 0}, {2424, 1055, 3129, 0}, {-2422, 1152, 3096, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {-65, -4095, 14, 0}, {-25, -4096, 16, 0}, {-61, -4096, 0, 0}, {-4, -4096, -14, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3851, 45), BAG2_COPY_IN(3852, 46), BAG2_COPY_IN(3853, 47),
            BAG2_COPY_IN(3854, 48), BAG2_COPY_IN(3855, 49), BAG2_COPY_IN(3856, 50),
        },
        .prims02 = {
            {{0, 7, 44, 4}, 999, {0, 0}, {{3, 174}, {1, 173}, {3, 173}}, 0x00, 12},
            {{0, 2, 44, 27}, 1000, {0, 0}, {{0, 176}, {1, 173}, {1, 176}}, 0x00, 12},
        },
        .prims03 = {
            {{35, 6, 1, 3}, 997, {{1, 179}, {3, 179}, {3, 178}, {1, 178}}, 0x00, 12},
            {{35, 3, 2, 27}, 998, {{1, 176}, {0, 176}, {1, 179}, {1, 178}}, 0x00, 12},
            {{5, 0, 1, 6}, 999, {{3, 178}, {3, 179}, {4, 176}, {3, 176}}, 0x00, 12},
            {{5, 7, 4, 0}, 999, {{4, 176}, {3, 173}, {3, 174}, {3, 176}}, 0x00, 12},
        },
        .prims04 = {
            {{0, 4, 44, 49}, {995, 996, 945}, {0, 0}, {{24, 181}, {3, 181}, {3, 172}}, 0x00, 12},
            {{0, 23, 22, 32}, {969, 968, 978}, {0, 0}, {{62, 215}, {59, 216}, {52, 206}}, 0x00, 10},
            {{0, 23, 7, 5}, {969, 953, 951}, {0, 0}, {{62, 215}, {61, 194}, {74, 195}}, 0x00, 10},
            {{0, 2, 50, 49}, {993, 946, 945}, {0, 0}, {{24, 172}, {24, 182}, {3, 172}}, 0x00, 12},
            {{0, 5, 8, 23}, {951, 954, 969}, {0, 0}, {{74, 195}, {75, 217}, {62, 215}}, 0x00, 10},
            {{0, 22, 37, 28}, {968, 983, 974}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 15, 20, 36}, {961, 966, 982}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 33, 29, 25}, {979, 975, 971}, {0, 0}, {{53, 227}, {48, 226}, {47, 218}}, 0x00, 10},
            {{0, 37, 22, 15}, {983, 968, 961}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 6, 35, 21}, {952, 981, 967}, {0, 0}, {{86, 195}, {90, 194}, {94, 204}}, 0x00, 10},
            {{0, 34, 22, 28}, {980, 968, 974}, {0, 0}, {{56, 216}, {59, 217}, {57, 216}}, 0x00, 10},
            {{0, 21, 10, 6}, {967, 956, 952}, {0, 0}, {{94, 204}, {93, 212}, {86, 195}}, 0x00, 10},
            {{0, 32, 7, 23}, {978, 953, 969}, {0, 0}, {{52, 206}, {61, 194}, {62, 215}}, 0x00, 10},
            {{0, 37, 13, 10}, {983, 959, 956}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 2, 3, 47}, {993, 994, 943}, {0, 0}, {{24, 182}, {3, 182}, {3, 172}}, 0x00, 12},
            {{0, 10, 9, 6}, {956, 955, 952}, {0, 0}, {{93, 212}, {88, 215}, {86, 195}}, 0x00, 10},
            {{0, 36, 37, 15}, {982, 983, 961}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 21, 35, 27}, {967, 981, 973}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 28, 37, 24}, {974, 983, 970}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 37, 27, 24}, {983, 973, 970}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 32, 44, 7}, {978, 990, 953}, {0, 0}, {{52, 206}, {56, 195}, {63, 195}}, 0x00, 10},
            {{0, 1, 46, 47}, {992, 942, 943}, {0, 0}, {{24, 172}, {24, 182}, {3, 172}}, 0x00, 12},
            {{0, 4, 48, 45}, {995, 944, 941}, {0, 0}, {{23, 172}, {24, 181}, {3, 172}}, 0x00, 12},
            {{0, 22, 34, 32}, {968, 980, 978}, {0, 0}, {{59, 216}, {56, 216}, {52, 206}}, 0x00, 10},
            {{0, 24, 26, 28}, {970, 972, 974}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 1, 0, 45}, {992, 991, 941}, {0, 0}, {{24, 181}, {3, 181}, {3, 172}}, 0x00, 12},
            {{0, 49, 48, 4}, {945, 944, 995}, {0, 0}, {{3, 172}, {24, 172}, {24, 181}}, 0x00, 12},
            {{0, 49, 44, 2}, {945, 996, 993}, {0, 0}, {{3, 182}, {3, 172}, {24, 182}}, 0x00, 12},
            {{0, 47, 50, 2}, {943, 946, 993}, {0, 0}, {{3, 172}, {24, 172}, {24, 182}}, 0x00, 12},
            {{0, 47, 3, 1}, {943, 994, 992}, {0, 0}, {{3, 182}, {3, 172}, {24, 182}}, 0x00, 12},
            {{0, 45, 46, 1}, {941, 942, 992}, {0, 0}, {{3, 172}, {23, 172}, {24, 181}}, 0x00, 12},
            {{0, 45, 0, 4}, {941, 991, 995}, {0, 0}, {{3, 172}, {3, 181}, {24, 181}}, 0x00, 12},
        },
        .prims05 = {
            {{39, 38, 16, 17}, {963, 962, 984, 985}, {{92, 238}, {75, 243}, {75, 252}, {93, 246}}, 0x00, 10, {0, 0}},
            {{40, 18, 36, 43}, {989, 982, 964, 986}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{12, 13, 18, 17}, {963, 964, 959, 958}, {{91, 229}, {93, 226}, {93, 215}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 30, 26, 25}, {971, 972, 976, 975}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{17, 16, 11, 12}, {958, 957, 962, 963}, {{91, 229}, {75, 234}, {75, 243}, {92, 238}}, 0x00, 10, {0, 0}},
            {{33, 25, 32, 34}, {980, 978, 971, 979}, {{56, 216}, {52, 206}, {47, 218}, {53, 227}}, 0x00, 10, {0, 0}},
            {{8, 11, 14, 23}, {969, 960, 957, 954}, {{62, 215}, {58, 231}, {75, 234}, {75, 217}}, 0x00, 10, {0, 0}},
            {{9, 12, 11, 8}, {954, 957, 958, 955}, {{75, 217}, {75, 234}, {91, 229}, {88, 215}}, 0x00, 10, {0, 0}},
            {{31, 33, 34, 28}, {974, 980, 979, 977}, {{57, 216}, {56, 216}, {53, 227}, {54, 226}}, 0x00, 10, {0, 0}},
            {{13, 12, 9, 10}, {956, 955, 958, 959}, {{93, 215}, {91, 217}, {93, 220}, {95, 219}}, 0x00, 10, {0, 0}},
            {{10, 21, 27, 37}, {983, 973, 967, 956}, {{91, 229}, {93, 226}, {93, 215}, {91, 217}}, 0x00, 10, {0, 0}},
            {{19, 20, 15, 14}, {960, 961, 966, 965}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{24, 27, 44, 26}, {972, 990, 973, 970}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 13, 37, 36}, {982, 983, 959, 964}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 38, 43, 42}, {988, 989, 984, 987}, {{61, 247}, {76, 249}, {75, 251}, {62, 249}}, 0x00, 10, {0, 0}},
            {{6, 9, 8, 5}, {951, 954, 955, 952}, {{74, 195}, {75, 217}, {88, 215}, {86, 195}}, 0x00, 10, {0, 0}},
            {{41, 19, 16, 38}, {984, 962, 965, 987}, {{75, 252}, {75, 243}, {57, 241}, {57, 247}}, 0x00, 10, {0, 0}},
            {{25, 26, 44, 32}, {978, 990, 972, 971}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{19, 14, 11, 16}, {962, 957, 960, 965}, {{75, 243}, {75, 234}, {58, 231}, {57, 241}}, 0x00, 10, {0, 0}},
            {{39, 17, 18, 40}, {986, 964, 963, 985}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 42, 20, 19}, {965, 966, 988, 987}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{31, 28, 26, 30}, {976, 972, 974, 977}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{15, 22, 23, 14}, {960, 969, 968, 961}, {{91, 229}, {93, 226}, {93, 215}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 33, 31, 30}, {976, 977, 979, 975}, {{49, 230}, {54, 226}, {53, 227}, {48, 230}}, 0x00, 10, {0, 0}},
            {{39, 40, 43, 38}, {984, 989, 986, 985}, {{75, 251}, {76, 249}, {90, 244}, {88, 246}}, 0x00, 10, {0, 0}},
            {{42, 43, 36, 20}, {966, 982, 989, 988}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5, -7808, 32}, 0},
    },
    /* node 17: type 1, parent 9, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 1001, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 6,
            .prim_count = {[6] = 29, [7] = 6},
            .bbox = {
                {-1987, -5721, -2244, 0}, {1644, 774, 2604, 0}, {-3173, -5721, -170, 0},
                {-234, -5721, -2582, 0}, {-703, -5721, 2839, 0}, {-3173, 774, -170, 0},
            },
        },
        .vertices = {
            {-1082, -1620, 2378, 0}, {520, -3301, 1534, 0}, {525, -559, -1657, 0},
            {970, 618, 68, 0}, {305, -2637, -1533, 0}, {-1648, -4333, -1423, 0},
            {-992, -1407, -1748, 0}, {-1478, -5710, -117, 0}, {-911, -5025, 1540, 0},
            {-745, -4429, -2151, 0}, {600, -1502, 1751, 0}, {-1030, -3264, 2157, 0},
            {1133, -3111, -132, 0}, {933, -5722, 66, 0}, {382, -5031, 1330, 0},
            {1273, -4182, -67, 0}, {-1987, -4121, 60, 0}, {369, -4434, -1602, 0},
            {-820, -573, -1852, 0}, {-1844, -3064, 1294, 0}, {1644, -808, -181, 0},
        },
        .group0 = { {{178, 102, 0, 0}, 21}, {
            {-658, 3399, 2189, 0}, {3048, -356, 2713, 0}, {2398, 1032, -3157, 0},
            {2466, 3246, -402, 0}, {1911, -74, -3622, 0}, {-3896, 1032, -731, 0},
            {-2866, 834, -2805, 0}, {-3842, -1328, 504, 0}, {-2245, -1451, 3103, 0},
            {181, 395, -4073, 0}, {2850, 271, 2929, 0}, {-570, -928, 3948, 0},
            {4075, -116, -401, 0}, {4007, -850, 15, 0}, {2050, -875, 3437, 0},
            {4088, -188, -164, 0}, {-3952, 888, -608, 0}, {3097, -167, -2675, 0},
            {1452, -708, -3764, 0}, {-3949, 630, 887, 0}, {4058, 524, -196, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(17, 4369), BAG2_COPY_OUT(9, 4361), BAG2_COPY_OUT(5, 4357),
            BAG2_COPY_OUT(7, 4359), BAG2_COPY_OUT(8, 4360), BAG2_COPY_OUT(14, 4366),
            BAG2_COPY_OUT(13, 4365),
        },
        .copy_in = {
            BAG2_COPY_IN(2305, 21), BAG2_COPY_IN(2318, 22), BAG2_COPY_IN(2338, 23),
            BAG2_COPY_IN(2313, 24), BAG2_COPY_IN(2323, 25), BAG2_COPY_IN(2320, 26),
        },
        .prims06 = {
            {{0, 14, 8, 11}, {1015, 1009, 1012}, {0, 0}},
            {{0, 19, 22, 0}, {1020, 476, 1001}, {0, 0}},
            {{0, 5, 9, 6}, {1006, 1010, 1007}, {0, 0}},
            {{0, 3, 25, 2}, {1004, 479, 1003}, {0, 0}},
            {{0, 22, 16, 5}, {476, 1017, 1006}, {0, 0}},
            {{0, 18, 26, 22}, {1019, 477, 476}, {0, 0}},
            {{0, 12, 15, 1}, {1013, 1016, 1002}, {0, 0}},
            {{0, 9, 17, 4}, {1010, 1018, 1005}, {0, 0}},
            {{0, 21, 10, 0}, {470, 1011, 1001}, {0, 0}},
            {{0, 11, 8, 19}, {1012, 1009, 1020}, {0, 0}},
            {{0, 22, 6, 18}, {476, 1007, 1019}, {0, 0}},
            {{0, 20, 3, 2}, {1021, 1004, 1003}, {0, 0}},
            {{0, 5, 16, 7}, {1006, 1017, 1008}, {0, 0}},
            {{0, 0, 11, 19}, {1001, 1012, 1020}, {0, 0}},
            {{0, 22, 5, 6}, {476, 1006, 1007}, {0, 0}},
            {{0, 10, 21, 3}, {1011, 470, 1004}, {0, 0}},
            {{0, 4, 18, 6}, {1005, 1019, 1007}, {0, 0}},
            {{0, 19, 16, 22}, {1020, 1017, 476}, {0, 0}},
            {{0, 3, 24, 25}, {1004, 474, 479}, {0, 0}},
            {{0, 26, 2, 25}, {477, 1003, 479}, {0, 0}},
            {{0, 22, 23, 0}, {476, 481, 1001}, {0, 0}},
            {{0, 17, 13, 15}, {1018, 1014, 1016}, {0, 0}},
            {{0, 10, 3, 20}, {1011, 1004, 1021}, {0, 0}},
            {{0, 4, 2, 18}, {1005, 1003, 1019}, {0, 0}},
            {{0, 9, 4, 6}, {1010, 1005, 1007}, {0, 0}},
            {{0, 26, 18, 2}, {477, 1019, 1003}, {0, 0}},
            {{0, 11, 1, 14}, {1012, 1002, 1015}, {0, 0}},
            {{0, 21, 24, 3}, {470, 474, 1004}, {0, 0}},
            {{0, 0, 23, 21}, {1001, 481, 470}, {0, 0}},
        },
        .prims07 = {
            {{14, 1, 15, 13}, {1014, 1016, 1002, 1015}},
            {{11, 0, 10, 1}, {1002, 1011, 1001, 1012}},
            {{16, 19, 8, 7}, {1008, 1009, 1020, 1017}},
            {{12, 4, 17, 15}, {1016, 1018, 1005, 1013}},
            {{4, 12, 20, 2}, {1003, 1021, 1013, 1005}},
            {{1, 10, 20, 12}, {1013, 1021, 1011, 1002}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4387, 3082, 1514}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 1022, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 19, [7] = 14},
            .bbox = {
                {-1568, -7466, -2300, 0}, {1714, 1290, 1777, 0}, {-1568, -7466, -2300, 0},
                {1714, -7466, -2300, 0}, {-1568, -7466, 1777, 0}, {-1568, 1290, -2300, 0},
            },
        },
        .vertices = {
            {1031, -6322, -1858, 0}, {-577, 159, 1364, 0}, {-1547, -2357, -266, 0},
            {-957, -2031, 1604, 0}, {-1170, -2641, -1646, 0}, {-979, -6292, 1778, 0},
            {-1569, -6284, 109, 0}, {-797, -700, -1066, 0}, {666, -660, -1130, 0},
            {1715, -6332, 109, 0}, {787, 139, 1154, 0}, {1199, -7467, -23, 0},
            {792, -7461, 1160, 0}, {-662, -7439, 1160, 0}, {792, -7461, -1372, 0},
            {-662, -7439, -1372, 0}, {-1069, -7433, -23, 0}, {1706, -2405, 10, 0},
            {1125, -6323, 1778, 0}, {1085, -2674, -1736, 0}, {-979, -6292, -1858, 0},
            {-207, -1393, -1428, 0}, {1011, -2060, 1393, 0},
        },
        .group0 = { {{178, 102, 0, 0}, 23}, {
            {2305, -887, -3268, 0}, {-2202, 494, 3419, 0}, {-4075, 418, 5, 0},
            {-2267, 514, 3372, 0}, {-2385, 837, -3224, 0}, {-2277, -1024, 3247, 0},
            {-4009, -837, 78, 0}, {-3185, 66, -2574, 0}, {2489, 157, -3249, 0}, {4010, -833, 9, 0},
            {2483, 170, 3253, 0}, {3756, -1635, 13, 0}, {2037, -2146, 2833, 0},
            {-2086, -2109, 2825, 0}, {2169, -1795, -2975, 0}, {-2210, -1844, -2915, 0},
            {-3756, -1633, 69, 0}, {4060, 320, 439, 0}, {2730, -757, 2958, 0},
            {2091, 817, -3426, 0}, {-2408, -943, -3176, 0}, {-399, -242, -4069, 0},
            {2720, 496, 3022, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {3756, -1635, 13, 0}, {2037, -2146, 2833, 0}, {-2086, -2109, 2825, 0},
            {2169, -1795, -2975, 0}, {-2210, -1844, -2915, 0}, {-3756, -1633, 69, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(14, 4622), BAG2_COPY_OUT(15, 4623), BAG2_COPY_OUT(16, 4624),
            BAG2_COPY_OUT(13, 4621), BAG2_COPY_OUT(12, 4620), BAG2_COPY_OUT(11, 4619),
        },
        .copy_in = {
            BAG2_COPY_IN(4357, 23), BAG2_COPY_IN(4359, 24), BAG2_COPY_IN(4360, 25),
            BAG2_COPY_IN(4361, 26), BAG2_COPY_IN(4365, 27), BAG2_COPY_IN(4366, 28),
            BAG2_COPY_IN(4369, 29),
        },
        .prims06 = {
            {{0, 18, 22, 17}, {1040, 1044, 1039}, {0, 0}},
            {{0, 19, 17, 27}, {1041, 1039, 1014}, {0, 0}},
            {{0, 21, 8, 29}, {1043, 1030, 1018}, {0, 0}},
            {{0, 21, 4, 19}, {1043, 1026, 1041}, {0, 0}},
            {{0, 4, 21, 7}, {1026, 1043, 1029}, {0, 0}},
            {{0, 7, 21, 23}, {1029, 1043, 1006}, {0, 0}},
            {{0, 27, 10, 28}, {1014, 1032, 1015}, {0, 0}},
            {{0, 29, 8, 27}, {1018, 1030, 1014}, {0, 0}},
            {{0, 19, 8, 21}, {1041, 1030, 1043}, {0, 0}},
            {{0, 21, 26, 23}, {1043, 1010, 1006}, {0, 0}},
            {{0, 25, 1, 24}, {1009, 1023, 1008}, {0, 0}},
            {{0, 27, 17, 22}, {1014, 1039, 1044}, {0, 0}},
            {{0, 29, 26, 21}, {1018, 1010, 1043}, {0, 0}},
            {{0, 27, 8, 19}, {1014, 1030, 1041}, {0, 0}},
            {{0, 7, 24, 4}, {1029, 1008, 1026}, {0, 0}},
            {{0, 24, 7, 23}, {1008, 1029, 1006}, {0, 0}},
            {{0, 24, 2, 4}, {1008, 1024, 1026}, {0, 0}},
            {{0, 17, 9, 18}, {1039, 1031, 1040}, {0, 0}},
            {{0, 22, 10, 27}, {1044, 1032, 1014}, {0, 0}},
        },
        .prims07 = {
            {{0, 19, 4, 20}, {1042, 1026, 1041, 1022}},
            {{13, 5, 18, 12}, {1034, 1040, 1027, 1035}},
            {{3, 22, 18, 5}, {1027, 1040, 1044, 1025}},
            {{1, 10, 22, 3}, {1025, 1044, 1032, 1023}},
            {{6, 2, 3, 5}, {1027, 1025, 1024, 1028}},
            {{13, 16, 6, 5}, {1027, 1028, 1038, 1035}},
            {{25, 28, 10, 1}, {1023, 1032, 1015, 1009}},
            {{12, 18, 9, 11}, {1033, 1031, 1040, 1034}},
            {{1, 3, 2, 24}, {1008, 1024, 1025, 1023}},
            {{16, 15, 20, 6}, {1028, 1042, 1037, 1038}},
            {{14, 0, 20, 15}, {1037, 1042, 1022, 1036}},
            {{19, 0, 9, 17}, {1039, 1031, 1022, 1041}},
            {{4, 2, 6, 20}, {1042, 1028, 1024, 1026}},
            {{14, 11, 9, 0}, {1022, 1031, 1033, 1036}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-404, -5623, 149}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1051, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[2] = 2, [3] = 4, [4] = 32, [5] = 26},
            .bbox = {
                {-1324, -6378, -2357, 0}, {1349, 374, 1699, 0}, {-1353, -6378, -2323, 0},
                {1228, -6378, -2450, 0}, {-1153, -6378, 1739, 0}, {-1353, 374, -2323, 0},
            },
        },
        .vertices = {
            {1349, -749, 9, 0}, {942, -743, 1522, 0}, {-1239, -711, 9, 0}, {-832, -717, 1522, 0},
            {942, -743, -1614, 0}, {1015, -744, -38, 0}, {713, -739, 1060, 0},
            {713, -739, -1032, 0}, {1180, -3101, 72, 0}, {880, -2948, 1451, 0},
            {263, -2759, 1635, 0}, {934, -4545, 72, 0}, {638, -4144, 1488, 0},
            {163, -3828, 1635, 0}, {693, -4426, -1335, 0}, {159, -4109, -1445, 0},
            {494, -5721, 52, 0}, {406, -5222, 1324, 0}, {-91, -5020, 1490, 0},
            {402, -5477, -1214, 0}, {-95, -5275, -1324, 0}, {-346, -1893, 1700, 0},
            {260, -2934, -1408, 0}, {956, -2949, -1254, 0}, {-901, -2040, -808, 0},
            {-652, -3053, -2358, 0}, {-1250, -2312, -2091, 0}, {-502, -712, -157, 0},
            {-957, -2868, -1531, 0}, {-996, -4254, -2339, 0}, {-1325, -4221, -2264, 0},
            {-1053, -3808, -1796, 0}, {-219, -1816, -2033, 0}, {-761, -3924, -1920, 0},
            {-284, -2828, -1646, 0}, {-395, -721, 1225, 0}, {-7, -5481, 83, 0},
            {485, -2313, -113, 0}, {52, -6379, 52, 0}, {-36, -5880, 1208, 0},
            {-533, -5678, 1358, 0}, {-40, -6135, -1081, 0}, {-537, -5933, -1180, 0},
            {-449, -6139, 83, 0}, {-832, -717, -1614, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4064, 407, -305, 0}, {2057, 963, 3409, 0}, {2818, 1133, -2748, 0},
            {4089, -190, 133, 0}, {3004, 100, 2783, 0}, {-1465, -174, 3821, 0},
            {3971, -993, 135, 0}, {2833, -802, 2847, 0}, {-2640, 99, 3130, 0},
            {2820, -756, -2873, 0}, {-3406, 434, -2234, 0}, {3661, -1826, 191, 0},
            {2489, -1562, 2854, 0}, {-2729, 516, 3011, 0}, {2480, -1605, -2838, 0},
            {-2749, 679, -2959, 0}, {-2641, 1, 3131, 0}, {-153, -2848, -2940, 0},
            {3159, -181, -2601, 0}, {-3225, -970, 2331, 0}, {1969, -181, -3587, 0},
            {-3917, 430, -1118, 0}, {-3876, -727, 1106, 0}, {-2145, -2742, 2158, 0},
            {2037, -2976, -1942, 0}, {-3455, -2145, 484, 0}, {-1055, -1885, 3480, 0},
            {1783, -75, -3687, 0}, {3000, -2411, 1400, 0}, {2326, -3037, -1464, 0},
            {-2573, 1103, 2990, 0}, {-3847, 1407, -39, 0}, {-3762, -1159, 1131, 0},
            {1164, -3907, 394, 0}, {1071, -2949, 2633, 0}, {-2275, -1879, 2841, 0},
            {944, -3211, -2361, 0}, {-2864, -1572, -2470, 0}, {-3926, -1159, 144, 0},
            {-1477, 2009, -3249, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4055, 574, 35, 0}, {2372, 1183, 3123, 0}, {-4025, 760, 55, 0}, {-2378, 1296, 3073, 0},
            {2424, 1055, -3129, 0}, {-2422, 1152, -3096, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {-65, -4095, -14, 0}, {-25, -4096, -16, 0}, {-61, -4096, 0, 0}, {-4, -4096, 14, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4619, 45), BAG2_COPY_IN(4620, 46), BAG2_COPY_IN(4621, 47),
            BAG2_COPY_IN(4622, 48), BAG2_COPY_IN(4623, 49), BAG2_COPY_IN(4624, 50),
        },
        .prims02 = {
            {{0, 4, 44, 7}, 1099, {0, 0}, {{3, 173}, {1, 173}, {3, 174}}, 0x00, 12},
            {{0, 27, 44, 2}, 1100, {0, 0}, {{1, 176}, {1, 173}, {0, 176}}, 0x00, 12},
        },
        .prims03 = {
            {{35, 3, 1, 6}, 1097, {{3, 178}, {3, 179}, {1, 179}, {1, 178}}, 0x00, 12},
            {{35, 27, 2, 3}, 1098, {{1, 179}, {0, 176}, {1, 176}, {1, 178}}, 0x00, 12},
            {{5, 6, 1, 0}, 1099, {{4, 176}, {3, 179}, {3, 178}, {3, 176}}, 0x00, 12},
            {{5, 0, 4, 7}, 1099, {{3, 174}, {3, 173}, {4, 176}, {3, 176}}, 0x00, 12},
        },
        .prims04 = {
            {{0, 49, 44, 4}, {1049, 1096, 1095}, {0, 0}, {{3, 172}, {3, 181}, {24, 181}}, 0x00, 12},
            {{0, 32, 22, 23}, {1078, 1068, 1069}, {0, 0}, {{52, 206}, {59, 216}, {62, 215}}, 0x00, 10},
            {{0, 5, 7, 23}, {1051, 1053, 1069}, {0, 0}, {{74, 195}, {61, 194}, {62, 215}}, 0x00, 10},
            {{0, 49, 50, 2}, {1049, 1050, 1093}, {0, 0}, {{3, 172}, {24, 182}, {24, 172}}, 0x00, 12},
            {{0, 23, 8, 5}, {1069, 1054, 1051}, {0, 0}, {{62, 215}, {75, 217}, {74, 195}}, 0x00, 10},
            {{0, 28, 37, 22}, {1074, 1083, 1068}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 36, 20, 15}, {1082, 1066, 1061}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 25, 29, 33}, {1071, 1075, 1079}, {0, 0}, {{47, 218}, {48, 226}, {53, 227}}, 0x00, 10},
            {{0, 15, 22, 37}, {1061, 1068, 1083}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 21, 35, 6}, {1067, 1081, 1052}, {0, 0}, {{94, 204}, {90, 194}, {86, 195}}, 0x00, 10},
            {{0, 28, 22, 34}, {1074, 1068, 1080}, {0, 0}, {{57, 216}, {59, 217}, {56, 216}}, 0x00, 10},
            {{0, 6, 10, 21}, {1052, 1056, 1067}, {0, 0}, {{86, 195}, {93, 212}, {94, 204}}, 0x00, 10},
            {{0, 23, 7, 32}, {1069, 1053, 1078}, {0, 0}, {{62, 215}, {61, 194}, {52, 206}}, 0x00, 10},
            {{0, 10, 13, 37}, {1056, 1059, 1083}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 47, 3, 2}, {1047, 1094, 1093}, {0, 0}, {{3, 172}, {3, 182}, {24, 182}}, 0x00, 12},
            {{0, 6, 9, 10}, {1052, 1055, 1056}, {0, 0}, {{86, 195}, {88, 215}, {93, 212}}, 0x00, 10},
            {{0, 15, 37, 36}, {1061, 1083, 1082}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 27, 35, 21}, {1073, 1081, 1067}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 24, 37, 28}, {1070, 1083, 1074}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 24, 27, 37}, {1070, 1073, 1083}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 7, 44, 32}, {1053, 1090, 1078}, {0, 0}, {{63, 195}, {56, 195}, {52, 206}}, 0x00, 10},
            {{0, 47, 46, 1}, {1047, 1046, 1092}, {0, 0}, {{3, 172}, {24, 182}, {24, 172}}, 0x00, 12},
            {{0, 45, 48, 4}, {1045, 1048, 1095}, {0, 0}, {{3, 172}, {24, 181}, {23, 172}}, 0x00, 12},
            {{0, 32, 34, 22}, {1078, 1080, 1068}, {0, 0}, {{52, 206}, {56, 216}, {59, 216}}, 0x00, 10},
            {{0, 28, 26, 24}, {1074, 1072, 1070}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 45, 0, 1}, {1045, 1091, 1092}, {0, 0}, {{3, 172}, {3, 181}, {24, 181}}, 0x00, 12},
            {{0, 4, 48, 49}, {1095, 1048, 1049}, {0, 0}, {{24, 181}, {24, 172}, {3, 172}}, 0x00, 12},
            {{0, 2, 44, 49}, {1093, 1096, 1049}, {0, 0}, {{24, 182}, {3, 172}, {3, 182}}, 0x00, 12},
            {{0, 2, 50, 47}, {1093, 1050, 1047}, {0, 0}, {{24, 182}, {24, 172}, {3, 172}}, 0x00, 12},
            {{0, 1, 3, 47}, {1092, 1094, 1047}, {0, 0}, {{24, 182}, {3, 172}, {3, 182}}, 0x00, 12},
            {{0, 1, 46, 45}, {1092, 1046, 1045}, {0, 0}, {{24, 181}, {23, 172}, {3, 172}}, 0x00, 12},
            {{0, 4, 0, 45}, {1095, 1091, 1045}, {0, 0}, {{24, 181}, {3, 181}, {3, 172}}, 0x00, 12},
        },
        .prims05 = {
            {{39, 17, 16, 38}, {1084, 1062, 1063, 1085}, {{75, 252}, {75, 243}, {92, 238}, {93, 246}}, 0x00, 10, {0, 0}},
            {{40, 43, 36, 18}, {1064, 1082, 1089, 1086}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{12, 17, 18, 13}, {1059, 1064, 1063, 1058}, {{93, 215}, {93, 226}, {91, 229}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 25, 26, 30}, {1076, 1072, 1071, 1075}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{17, 12, 11, 16}, {1062, 1057, 1058, 1063}, {{75, 243}, {75, 234}, {91, 229}, {92, 238}}, 0x00, 10, {0, 0}},
            {{33, 34, 32, 25}, {1071, 1078, 1080, 1079}, {{47, 218}, {52, 206}, {56, 216}, {53, 227}}, 0x00, 10, {0, 0}},
            {{8, 23, 14, 11}, {1057, 1060, 1069, 1054}, {{75, 234}, {58, 231}, {62, 215}, {75, 217}}, 0x00, 10, {0, 0}},
            {{9, 8, 11, 12}, {1058, 1057, 1054, 1055}, {{91, 229}, {75, 234}, {75, 217}, {88, 215}}, 0x00, 10, {0, 0}},
            {{31, 28, 34, 33}, {1079, 1080, 1074, 1077}, {{53, 227}, {56, 216}, {57, 216}, {54, 226}}, 0x00, 10, {0, 0}},
            {{13, 10, 9, 12}, {1058, 1055, 1056, 1059}, {{93, 220}, {91, 217}, {93, 215}, {95, 219}}, 0x00, 10, {0, 0}},
            {{10, 37, 27, 21}, {1067, 1073, 1083, 1056}, {{93, 215}, {93, 226}, {91, 229}, {91, 217}}, 0x00, 10, {0, 0}},
            {{19, 14, 15, 20}, {1066, 1061, 1060, 1065}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{24, 26, 44, 27}, {1073, 1090, 1072, 1070}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 36, 37, 13}, {1059, 1083, 1082, 1064}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 42, 43, 38}, {1084, 1089, 1088, 1087}, {{75, 251}, {76, 249}, {61, 247}, {62, 249}}, 0x00, 10, {0, 0}},
            {{6, 5, 8, 9}, {1055, 1054, 1051, 1052}, {{88, 215}, {75, 217}, {74, 195}, {86, 195}}, 0x00, 10, {0, 0}},
            {{41, 38, 16, 19}, {1065, 1062, 1084, 1087}, {{57, 241}, {75, 243}, {75, 252}, {57, 247}}, 0x00, 10, {0, 0}},
            {{25, 32, 44, 26}, {1072, 1090, 1078, 1071}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{19, 16, 11, 14}, {1060, 1057, 1062, 1065}, {{58, 231}, {75, 234}, {75, 243}, {57, 241}}, 0x00, 10, {0, 0}},
            {{39, 40, 18, 17}, {1063, 1064, 1086, 1085}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 19, 20, 42}, {1088, 1066, 1065, 1087}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{31, 30, 26, 28}, {1074, 1072, 1076, 1077}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{15, 14, 23, 22}, {1068, 1069, 1060, 1061}, {{93, 215}, {93, 226}, {91, 229}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 30, 31, 33}, {1079, 1077, 1076, 1075}, {{53, 227}, {54, 226}, {49, 230}, {48, 230}}, 0x00, 10, {0, 0}},
            {{39, 38, 43, 40}, {1086, 1089, 1084, 1085}, {{90, 244}, {76, 249}, {75, 251}, {88, 246}}, 0x00, 10, {0, 0}},
            {{42, 20, 36, 43}, {1089, 1082, 1066, 1088}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5, -7808, -32}, 0},
    },
    /* node 20: type 1, parent -1, next sibling -1, first child 21, next root 27 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1101, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 42, [5] = 26},
            .bbox = {
                {-1949, -4658, -1634, 0}, {1348, 374, 2313, 0}, {-2249, -4658, -1204, 0},
                {919, -4658, -1915, 0}, {-1434, -4658, 2424, 0}, {-2249, 374, -1204, 0},
            },
        },
        .vertices = {
            {1348, -749, -9, 0}, {941, -743, -1522, 0}, {-1240, -711, -9, 0},
            {-833, -717, -1522, 0}, {941, -743, 1614, 0}, {1014, -744, 38, 0},
            {712, -739, -1060, 0}, {712, -739, 1032, 0}, {1144, -3180, -132, 0},
            {869, -3029, -1458, 0}, {305, -2846, -1635, 0}, {267, -4383, -132, 0},
            {214, -3899, -1493, 0}, {-23, -3417, -1635, 0}, {127, -4658, 1221, 0},
            {-1276, -4411, -113, 0}, {-820, -3957, -1335, 0}, {-557, -3501, -1495, 0},
            {-1068, -4638, 1105, 0}, {-260, -1976, -1615, 0}, {305, -3024, 1412, 0},
            {937, -3029, 1264, 0}, {-1113, -2134, 714, 0}, {-939, -3017, 2313, 0},
            {-1426, -2273, 2056, 0}, {-503, -712, 157, 0}, {-1481, -2834, 1518, 0},
            {-1357, -4050, 1888, 0}, {-1578, -3960, 1783, 0}, {-1538, -3531, 1366, 0},
            {-146, -1625, 2001, 0}, {-1070, -3609, 1485, 0}, {-294, -2653, 1835, 0},
            {-396, -721, -1225, 0}, {-17, -2390, 46, 0}, {-1950, -3597, 60, 0},
            {-1266, -3385, -1224, 0}, {-901, -3049, -1368, 0}, {-1592, -4001, 977, 0},
            {-1227, -3780, 1073, 0}, {-1549, -3273, 30, 0}, {-833, -717, 1614, 0},
            {-158, -4052, 1327, 0}, {-879, -4121, 1211, 0}, {-807, -2989, 1748, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {-61, -4096, 0, 0}, {-63, -4096, 7, 0}, {-15, -4096, 1, 0}, {-45, -4096, 15, 0},
            {-33, -4096, -7, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 39}, {
            {4071, 351, 285, 0}, {2245, 925, -3299, 0}, {2865, 1220, 2661, 0},
            {3883, -1295, -153, 0}, {2857, -550, -2883, 0}, {-3104, -842, -2537, 0},
            {1846, -3539, -917, 0}, {1118, -2454, -3083, 0}, {-1882, 2069, -2992, 0},
            {2149, -2817, 2055, 0}, {-1721, -3539, -1137, 0}, {-1472, -2136, -3170, 0},
            {363, 2520, -3208, 0}, {-1770, -2794, 2416, 0}, {-3177, -565, -2522, 0},
            {-2963, -2091, 1904, 0}, {2922, -742, 2773, 0}, {-3013, -1431, -2377, 0},
            {-3555, 1145, 1681, 0}, {-3925, 174, -1159, 0}, {-2255, -719, -3343, 0},
            {258, -2853, -2927, 0}, {-3028, -2614, -881, 0}, {-1170, -1164, -3749, 0},
            {1348, 657, 3812, 0}, {865, -1346, -3770, 0}, {13, -3674, -1811, 0},
            {-2587, 685, -3101, 0}, {-3189, -2409, -898, 0}, {-4062, 476, -222, 0},
            {-3001, 180, -2782, 0}, {1087, 3930, -390, 0}, {-2965, 168, 2821, 0},
            {171, 3032, 2749, 0}, {-1356, 3738, 984, 0}, {-2617, 2330, 2120, 0},
            {-1582, 1868, 3284, 0}, {1031, 2415, 3143, 0}, {1300, 429, -3861, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {2922, -742, 2773, 0}, {1738, -1593, 3349, 0}, {-3555, 1145, 1681, 0},
            {1173, -1846, 3463, 0}, {-3599, -31, 1955, 0}, {1348, 657, 3812, 0},
            {3620, -1784, 701, 0}, {1993, -2131, 2875, 0}, {387, 1842, 3638, 0},
            {3021, -2713, 541, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 6}, {
            {4056, 571, -35, 0}, {2373, 1181, -3123, 0}, {-4024, 762, -55, 0},
            {-2378, 1297, -3073, 0}, {2424, 1053, 3129, 0}, {-2422, 1152, 3096, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3851, 45), BAG2_COPY_IN(3852, 46), BAG2_COPY_IN(3853, 47),
            BAG2_COPY_IN(3854, 48), BAG2_COPY_IN(3855, 49), BAG2_COPY_IN(3856, 50),
        },
        .prims04 = {
            {{0, 2, 41, 25}, {1103, 1105, 1103}, {0, 0}, {{1, 176}, {1, 173}, {2, 176}}, 0x00, 12},
            {{0, 6, 33, 19}, {1107, 1133, 1120}, {0, 0}, {{90, 195}, {92, 194}, {97, 211}}, 0x00, 10},
            {{0, 26, 44, 32}, {1126, 1144, 1132}, {0, 0}, {{57, 222}, {54, 224}, {53, 220}}, 0x00, 10},
            {{0, 34, 25, 22}, {1134, 1125, 1123}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 32, 23, 30}, {1152, 1146, 1150}, {0, 0}, {{56, 217}, {48, 219}, {55, 205}}, 0x00, 10},
            {{0, 25, 41, 24}, {1125, 1141, 1124}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 34, 10, 19}, {1134, 1111, 1120}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 14, 21, 8}, {1115, 1122, 1109}, {0, 0}, {{57, 244}, {59, 222}, {77, 226}}, 0x00, 10},
            {{0, 24, 22, 25}, {1124, 1123, 1125}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 21, 7, 5}, {1122, 1108, 1106}, {0, 0}, {{59, 222}, {63, 195}, {76, 195}}, 0x00, 10},
            {{0, 21, 20, 32}, {1122, 1121, 1132}, {0, 0}, {{60, 225}, {58, 224}, {53, 220}}, 0x00, 10},
            {{0, 7, 41, 4}, {1101, 1105, 1101}, {0, 0}, {{3, 174}, {1, 173}, {3, 173}}, 0x00, 12},
            {{0, 39, 40, 37}, {1139, 1140, 1137}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 24, 41, 30}, {1147, 1153, 1150}, {0, 0}, {{46, 215}, {50, 194}, {55, 205}}, 0x00, 10},
            {{0, 30, 7, 21}, {1130, 1108, 1122}, {0, 0}, {{54, 210}, {63, 195}, {60, 225}}, 0x00, 10},
            {{0, 22, 26, 32}, {1123, 1126, 1132}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 10, 34, 20}, {1111, 1134, 1121}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 30, 41, 7}, {1130, 1141, 1108}, {0, 0}, {{53, 210}, {56, 194}, {63, 195}}, 0x00, 10},
            {{0, 19, 33, 25}, {1120, 1133, 1125}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 32, 20, 34}, {1132, 1121, 1134}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 25, 34, 19}, {1125, 1134, 1120}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 5, 8, 21}, {1106, 1109, 1122}, {0, 0}, {{76, 195}, {77, 226}, {59, 222}}, 0x00, 10},
            {{0, 22, 24, 26}, {1123, 1124, 1126}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 2, 3, 47}, {1157, 1158, 943}, {0, 0}, {{31, 183}, {9, 182}, {9, 168}}, 0x00, 12},
            {{0, 1, 46, 47}, {1156, 942, 943}, {0, 0}, {{31, 183}, {31, 167}, {10, 167}}, 0x00, 12},
            {{0, 1, 0, 45}, {1156, 1155, 941}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 4, 48, 45}, {1159, 944, 941}, {0, 0}, {{31, 182}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 2, 50, 49}, {1157, 946, 945}, {0, 0}, {{31, 183}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 4, 41, 49}, {1159, 1160, 945}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 30, 23, 24}, {1150, 1146, 1147}, {0, 0}, {{55, 205}, {49, 219}, {46, 215}}, 0x00, 10},
            {{0, 37, 17, 43}, {1137, 1118, 1143}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 43, 39, 37}, {1143, 1139, 1137}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 8, 11, 14}, {1109, 1112, 1115}, {0, 0}, {{77, 226}, {78, 242}, {57, 244}}, 0x00, 10},
            {{0, 32, 34, 22}, {1132, 1134, 1123}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 23, 32, 44}, {1146, 1152, 1154}, {0, 0}, {{48, 219}, {56, 217}, {53, 222}}, 0x00, 10},
            {{0, 32, 30, 21}, {1152, 1150, 1145}, {0, 0}, {{57, 216}, {55, 205}, {63, 219}}, 0x00, 10},
            {{0, 49, 41, 2}, {945, 1160, 1157}, {0, 0}, {{9, 168}, {9, 182}, {31, 183}}, 0x00, 12},
            {{0, 47, 50, 2}, {943, 946, 1157}, {0, 0}, {{9, 168}, {31, 168}, {31, 183}}, 0x00, 12},
            {{0, 49, 48, 4}, {945, 944, 1159}, {0, 0}, {{9, 168}, {31, 167}, {31, 182}}, 0x00, 12},
            {{0, 45, 0, 4}, {941, 1155, 1159}, {0, 0}, {{9, 168}, {10, 182}, {31, 182}}, 0x00, 12},
            {{0, 45, 46, 1}, {941, 942, 1156}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 47, 3, 1}, {943, 1158, 1156}, {0, 0}, {{10, 167}, {10, 183}, {31, 183}}, 0x00, 12},
        },
        .prims05 = {
            {{33, 6, 1, 3}, {1104, 1102, 1102, 1104}, {{1, 179}, {3, 179}, {3, 178}, {2, 179}}, 0x00, 12, {0, 0}},
            {{5, 0, 1, 6}, {1102, 1102, 1101, 1101}, {{3, 178}, {3, 179}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 7, 4, 0}, {1101, 1101, 1101, 1101}, {{4, 176}, {3, 173}, {3, 174}, {3, 176}}, 0x00, 12, {0, 0}},
            {{33, 3, 2, 25}, {1103, 1103, 1104, 1104}, {{2, 176}, {1, 176}, {1, 179}, {2, 179}}, 0x00, 12, {0, 0}},
            {{31, 44, 26, 29}, {1129, 1126, 1144, 1131}, {{59, 231}, {57, 222}, {54, 224}, {57, 232}}, 0x00, 10, {0, 0}},
            {{44, 31, 27, 23}, {1146, 1148, 1151, 1154}, {{48, 219}, {44, 227}, {50, 228}, {53, 222}}, 0x00, 10, {0, 0}},
            {{27, 28, 24, 23}, {1146, 1147, 1149, 1148}, {{49, 219}, {46, 215}, {44, 228}, {45, 228}}, 0x00, 10, {0, 0}},
            {{28, 27, 31, 29}, {1129, 1131, 1127, 1128}, {{59, 231}, {57, 232}, {52, 238}, {54, 237}}, 0x00, 10, {0, 0}},
            {{10, 9, 6, 19}, {1120, 1107, 1110, 1111}, {{97, 211}, {90, 195}, {95, 225}, {97, 222}}, 0x00, 10, {0, 0}},
            {{6, 9, 8, 5}, {1106, 1109, 1110, 1107}, {{76, 195}, {77, 226}, {92, 224}, {90, 195}}, 0x00, 10, {0, 0}},
            {{13, 12, 9, 10}, {1111, 1110, 1113, 1114}, {{97, 222}, {95, 225}, {95, 236}, {97, 230}}, 0x00, 10, {0, 0}},
            {{9, 12, 11, 8}, {1109, 1112, 1113, 1110}, {{77, 226}, {78, 242}, {94, 236}, {92, 224}}, 0x00, 10, {0, 0}},
            {{16, 36, 35, 15}, {1116, 1135, 1136, 1117}, {{78, 243}, {75, 232}, {92, 229}, {94, 236}}, 0x00, 10, {0, 0}},
            {{37, 36, 16, 17}, {1118, 1117, 1136, 1137}, {{95, 231}, {93, 237}, {92, 229}, {94, 225}}, 0x00, 10, {0, 0}},
            {{39, 43, 18, 38}, {1138, 1119, 1143, 1139}, {{93, 222}, {97, 222}, {96, 225}, {93, 226}}, 0x00, 10, {0, 0}},
            {{38, 18, 15, 35}, {1135, 1116, 1119, 1138}, {{75, 232}, {78, 243}, {57, 244}, {58, 235}}, 0x00, 10, {0, 0}},
            {{26, 24, 28, 29}, {1129, 1128, 1124, 1126}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
            {{42, 20, 21, 14}, {1115, 1122, 1121, 1142}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
            {{38, 35, 40, 39}, {1139, 1140, 1135, 1138}, {{57, 229}, {75, 227}, {75, 232}, {58, 235}}, 0x00, 10, {0, 0}},
            {{17, 13, 42, 43}, {1143, 1142, 1114, 1118}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
            {{36, 37, 40, 35}, {1135, 1140, 1137, 1136}, {{75, 232}, {75, 227}, {93, 224}, {92, 229}}, 0x00, 10, {0, 0}},
            {{43, 42, 14, 18}, {1119, 1115, 1142, 1143}, {{93, 222}, {97, 222}, {96, 225}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 14, 11, 15}, {1116, 1112, 1115, 1119}, {{78, 248}, {78, 242}, {57, 244}, {57, 249}}, 0x00, 10, {0, 0}},
            {{16, 15, 11, 12}, {1113, 1112, 1116, 1117}, {{94, 236}, {78, 242}, {78, 248}, {94, 244}}, 0x00, 10, {0, 0}},
            {{17, 16, 12, 13}, {1114, 1113, 1117, 1118}, {{97, 230}, {95, 236}, {93, 237}, {95, 231}}, 0x00, 10, {0, 0}},
            {{13, 10, 20, 42}, {1142, 1121, 1111, 1114}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3988, 23619, -2180}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 51, .normal_base = 1161, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 40, [5] = 33},
            .bbox = {
                {-1394, -6381, -1594, 0}, {1348, 374, 2937, 0}, {-1394, -6381, 2937, 0},
                {-1169, -6381, -1642, 0}, {1197, -6381, 3064, 0}, {-1394, 374, 2937, 0},
            },
        },
        .vertices = {
            {1349, -749, -9, 0}, {942, -743, -1522, 0}, {-1239, -711, -9, 0},
            {-832, -717, -1522, 0}, {942, -743, 1614, 0}, {1015, -744, 38, 0},
            {713, -739, -1060, 0}, {713, -739, 1032, 0}, {906, -3029, -1458, 0},
            {308, -2768, -1557, 0}, {220, -3459, -1498, 0}, {-192, -2972, -1595, 0},
            {565, -3413, 539, 0}, {-660, -2838, -347, 0}, {-803, -3411, -1156, 0},
            {-465, -2919, -1495, 0}, {-524, -3346, -329, 0}, {1163, -3557, -299, 0},
            {-260, -1663, -1557, 0}, {494, -3024, 1292, 0}, {1127, -3029, 1144, 0},
            {-763, -2134, 714, 0}, {-502, -712, 157, 0}, {-945, -2650, 1654, 0},
            {-1009, -1690, 1907, 0}, {173, -6382, -155, 0}, {628, -5957, 1562, 0},
            {1019, -6204, 1672, 0}, {-191, -2816, 1640, 0}, {-395, -721, -1225, 0},
            {501, -2390, 46, 0}, {-1012, -2748, -1224, 0}, {-553, -2559, -1368, 0},
            {-16, -4025, -403, 0}, {451, -3360, -232, 0}, {1230, -3470, 472, 0},
            {-86, -3493, -314, 0}, {-145, -1896, 1893, 0}, {-832, -717, 1614, 0},
            {700, -5980, 1155, 0}, {1122, -6251, 1102, 0}, {-1395, -3837, 2937, 0},
            {-1217, -3838, 2378, 0}, {-695, -3955, 2368, 0}, {-783, -3983, 2927, 0},
            {515, -3896, -368, 0}, {-913, -3756, -405, 0}, {-1150, -3048, -400, 0},
            {-208, -6037, -81, 0}, {177, -6360, -686, 0}, {-185, -6009, -588, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {-61, -4096, 0, 0}, {-63, -4096, 7, 0}, {-15, -4096, 1, 0}, {-45, -4096, 15, 0},
            {-33, -4096, -7, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 46}, {
            {4066, 496, -38, 0}, {2162, 1011, -3329, 0}, {2746, 1066, 2846, 0},
            {2895, -507, -2853, 0}, {-3337, 888, -2203, 0}, {271, -2823, -2955, 0},
            {-576, 3064, -2657, 0}, {-4081, -345, 35, 0}, {1072, 2479, 3079, 0},
            {-2216, -2061, -2760, 0}, {341, 1497, -3798, 0}, {1678, 1486, 3428, 0},
            {3258, -1211, -2166, 0}, {-3330, -826, -2238, 0}, {-2069, -1444, 3227, 0},
            {3179, 167, 2577, 0}, {-2979, -1830, -2134, 0}, {-3893, -596, -1126, 0},
            {-2839, -1719, -2400, 0}, {-3870, 944, 953, 0}, {761, -3311, 2288, 0},
            {-3444, -1669, 1458, 0}, {827, -1110, 3855, 0}, {279, -3953, -1034, 0},
            {-2602, 711, -3082, 0}, {-3472, -2013, -818, 0}, {-3066, 713, -2621, 0},
            {639, 3783, -1434, 0}, {-113, -3647, 1862, 0}, {-3284, 781, 2321, 0},
            {4041, -663, 97, 0}, {-155, 1982, 3581, 0}, {1739, 307, 3696, 0},
            {-1205, 1710, 3521, 0}, {-3071, -2021, -1806, 0}, {820, -3174, -2455, 0},
            {-3358, -1687, 1631, 0}, {-2195, -2649, -2223, 0}, {1106, -3641, -1516, 0},
            {2161, -1803, 2976, 0}, {-2486, -2888, -1502, 0}, {-2506, -2556, 1992, 0},
            {-3203, 1300, 2197, 0}, {-3412, -1384, 1794, 0}, {651, -2639, -3064, 0},
            {-3360, -571, -2272, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {4055, 574, -35, 0}, {2372, 1183, -3123, 0}, {-4025, 760, -55, 0},
            {-2378, 1296, -3073, 0}, {2424, 1055, 3129, 0}, {-2422, 1152, 3096, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3851, 51), BAG2_COPY_IN(3852, 52), BAG2_COPY_IN(3853, 53),
            BAG2_COPY_IN(3854, 54), BAG2_COPY_IN(3855, 55), BAG2_COPY_IN(3856, 56),
        },
        .prims04 = {
            {{0, 2, 38, 22}, {1163, 1165, 1163}, {0, 0}, {{1, 177}, {1, 174}, {2, 176}}, 0x00, 12},
            {{0, 6, 29, 18}, {1167, 1190, 1179}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 28, 30, 21}, {1189, 1191, 1182}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 21, 23, 28}, {1182, 1184, 1189}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 24, 38, 37}, {1185, 1199, 1198}, {0, 0}, {{55, 205}, {57, 195}, {55, 207}}, 0x00, 10},
            {{0, 24, 21, 22}, {1185, 1182, 1183}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 30, 22, 21}, {1191, 1183, 1182}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 15, 32, 31}, {1176, 1193, 1192}, {0, 0}, {{94, 220}, {93, 216}, {91, 218}}, 0x00, 10},
            {{0, 30, 9, 18}, {1191, 1170, 1179}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 2, 3, 53}, {1214, 1215, 943}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 22, 38, 24}, {1183, 1199, 1185}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 20, 7, 5}, {1181, 1168, 1166}, {0, 0}, {{62, 216}, {66, 196}, {76, 196}}, 0x00, 10},
            {{0, 20, 19, 37}, {1181, 1180, 1198}, {0, 0}, {{62, 216}, {60, 218}, {55, 207}}, 0x00, 10},
            {{0, 7, 38, 4}, {1161, 1165, 1161}, {0, 0}, {{3, 175}, {1, 174}, {3, 174}}, 0x00, 12},
            {{0, 31, 14, 15}, {1192, 1175, 1176}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 2, 56, 55}, {1214, 946, 945}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 1, 0, 51}, {1213, 1212, 941}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 19, 28, 37}, {1180, 1189, 1198}, {0, 0}, {{54, 225}, {52, 224}, {50, 219}}, 0x00, 10},
            {{0, 37, 7, 20}, {1198, 1168, 1181}, {0, 0}, {{55, 207}, {66, 196}, {63, 217}}, 0x00, 10},
            {{0, 37, 38, 7}, {1198, 1199, 1168}, {0, 0}, {{55, 207}, {57, 195}, {66, 196}}, 0x00, 10},
            {{0, 18, 29, 22}, {1179, 1190, 1183}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 24, 23, 21}, {1185, 1184, 1182}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 28, 19, 30}, {1189, 1180, 1191}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 1, 52, 53}, {1213, 942, 943}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 12, 30, 19}, {1173, 1191, 1180}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 22, 30, 18}, {1183, 1191, 1179}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 5, 35, 20}, {1166, 1196, 1181}, {0, 0}, {{76, 196}, {68, 221}, {62, 216}}, 0x00, 10},
            {{0, 4, 54, 51}, {1216, 944, 941}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 4, 38, 55}, {1216, 1217, 945}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 27, 26, 19}, {1188, 1187, 1180}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 19, 20, 27}, {1180, 1181, 1188}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 5, 6, 8}, {1166, 1167, 1169}, {0, 0}, {{76, 196}, {91, 197}, {92, 221}}, 0x00, 10},
            {{0, 33, 45, 10}, {1194, 1206, 1171}, {0, 0}, {{77, 231}, {77, 227}, {92, 227}}, 0x00, 10},
            {{0, 45, 34, 12}, {1206, 1195, 1173}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 55, 38, 2}, {945, 1217, 1214}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 53, 56, 2}, {943, 946, 1214}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 55, 54, 4}, {945, 944, 1216}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 51, 0, 4}, {941, 1212, 1216}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 51, 52, 1}, {941, 942, 1213}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 53, 3, 1}, {943, 1215, 1213}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
        },
        .prims05 = {
            {{29, 6, 1, 3}, {1164, 1162, 1162, 1164}, {{1, 179}, {3, 179}, {3, 178}, {2, 178}}, 0x00, 12, {0, 0}},
            {{5, 0, 1, 6}, {1162, 1162, 1161, 1161}, {{3, 178}, {3, 179}, {3, 177}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 7, 4, 0}, {1161, 1161, 1161, 1161}, {{3, 177}, {3, 174}, {3, 175}, {3, 176}}, 0x00, 12, {0, 0}},
            {{29, 3, 2, 22}, {1163, 1163, 1164, 1164}, {{2, 176}, {1, 177}, {1, 179}, {2, 178}}, 0x00, 12, {0, 0}},
            {{9, 8, 6, 18}, {1179, 1167, 1169, 1170}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{17, 35, 5, 8}, {1169, 1166, 1196, 1178}, {{92, 221}, {76, 196}, {68, 221}, {76, 223}}, 0x00, 10, {0, 0}},
            {{46, 33, 10, 14}, {1175, 1171, 1194, 1207}, {{93, 235}, {92, 227}, {77, 231}, {78, 236}}, 0x00, 10, {0, 0}},
            {{9, 11, 10, 8}, {1169, 1171, 1172, 1170}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{32, 15, 16, 13}, {1174, 1177, 1176, 1193}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{15, 11, 36, 16}, {1177, 1197, 1172, 1176}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 15, 14, 10}, {1171, 1175, 1176, 1172}, {{94, 225}, {90, 225}, {94, 220}, {95, 220}}, 0x00, 10, {0, 0}},
            {{34, 9, 30, 12}, {1173, 1191, 1170, 1195}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{44, 41, 24, 37}, {1198, 1185, 1202, 1205}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{14, 31, 47, 46}, {1207, 1208, 1192, 1175}, {{78, 247}, {78, 236}, {93, 235}, {95, 247}}, 0x00, 10, {0, 0}},
            {{31, 32, 13, 47}, {1208, 1174, 1193, 1192}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 9, 34, 36}, {1197, 1195, 1170, 1172}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{26, 27, 40, 39}, {1200, 1201, 1188, 1187}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{45, 17, 8, 10}, {1171, 1169, 1178, 1206}, {{92, 227}, {92, 221}, {76, 223}, {77, 227}}, 0x00, 10, {0, 0}},
            {{39, 12, 19, 26}, {1187, 1180, 1173, 1200}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{40, 27, 20, 35}, {1196, 1181, 1188, 1201}, {{68, 221}, {61, 216}, {56, 252}, {63, 252}}, 0x00, 10, {0, 0}},
            {{39, 40, 35, 12}, {1173, 1196, 1201, 1200}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 43, 28, 23}, {1184, 1189, 1204, 1203}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 41, 44, 43}, {1204, 1205, 1202, 1203}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{42, 23, 24, 41}, {1202, 1185, 1184, 1203}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{43, 44, 37, 28}, {1189, 1198, 1205, 1204}, {{59, 214}, {55, 207}, {47, 225}, {50, 228}}, 0x00, 10, {0, 0}},
            {{36, 33, 46, 16}, {1177, 1207, 1194, 1197}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{16, 46, 47, 13}, {1174, 1208, 1207, 1177}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{33, 36, 34, 45}, {1206, 1195, 1197, 1194}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 48, 25, 49}, {1210, 1186, 1209, 1211}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{49, 25, 35, 17}, {1178, 1196, 1186, 1210}, {{76, 223}, {68, 221}, {68, 253}, {74, 253}}, 0x00, 10, {0, 0}},
            {{50, 49, 17, 45}, {1206, 1178, 1210, 1211}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{48, 12, 35, 25}, {1186, 1196, 1173, 1209}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 45, 12, 48}, {1209, 1173, 1206, 1211}, {{95, 213}, {95, 216}, {92, 216}, {91, 213}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 50, .normal_base = 1218, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 38, [5] = 26, [10] = 2, [11] = 6},
            .bbox = {
                {-1897, -7248, -2220, 0}, {1752, 374, 1919, 0}, {-2098, -7248, -1656, 0},
                {392, -7248, -2760, 0}, {-415, -7248, 2140, 0}, {-2098, 374, -1656, 0},
            },
        },
        .vertices = {
            {1258, -655, -669, 0}, {126, -710, -1751, 0}, {-950, -777, 675, 0},
            {-1388, -793, -830, 0}, {1753, -636, 930, 0}, {997, -670, -456, 0},
            {170, -710, -1237, 0}, {1255, -661, 550, 0}, {668, -3087, -2138, 0},
            {-125, -2012, -2123, 0}, {-1764, -2305, -1220, 0}, {-179, -5031, -2220, 0},
            {-830, -3215, -2219, 0}, {-828, -2730, -1624, 0}, {-16, -5720, -1457, 0},
            {-1486, -5157, -1409, 0}, {-1632, -3367, -1732, 0}, {-1615, -2857, -1185, 0},
            {-1031, -5707, -963, 0}, {-1083, -1161, -1321, 0}, {908, -4160, 618, 0},
            {1378, -4116, 24, 0}, {-635, -2309, 803, 0}, {275, -3728, 1718, 0},
            {-202, -2715, 1920, 0}, {-236, -729, 434, 0}, {-725, -3373, 1285, 0},
            {-396, -4805, 1388, 0}, {-658, -4704, 1444, 0}, {-823, -4163, 1152, 0},
            {895, -1991, 1444, 0}, {-317, -4238, 966, 0}, {645, -3096, 1197, 0},
            {-800, -763, -803, 0}, {-473, -1612, 565, 0}, {-789, -1734, 725, 0},
            {-814, -5045, -978, 0}, {-1898, -3320, -1204, 0}, {151, -4407, 1011, 0},
            {-86, -5627, -1145, 0}, {33, -3538, 1060, 0}, {239, -720, 1850, 0},
            {-870, -5507, -830, 0}, {-1047, -2110, -1646, 0}, {646, -6665, 1339, 0},
            {-1076, -7199, -288, 0}, {-111, -6630, 1670, 0}, {-265, -7248, -640, 0},
            {-39, -734, 1552, 0}, {556, -702, 1445, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 6}, {
            {215, -4090, -19, 0}, {214, -4090, -21, 0}, {248, -4088, -39, 0}, {228, -4090, -18, 0},
            {220, -4090, -15, 0}, {239, -4089, -38, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 37}, {
            {3354, 998, -2129, 0}, {250, 2735, -3039, 0}, {3950, 371, 1017, 0},
            {2898, 191, -2889, 0}, {-405, 1466, -3803, 0}, {6, -1581, -3779, 0},
            {-2381, 621, -3275, 0}, {-3817, -108, -1481, 0}, {1820, -3668, -108, 0},
            {-3269, -1721, -1770, 0}, {-2994, 944, -2631, 0}, {-3717, 1275, -1156, 0},
            {-2498, -1806, 2697, 0}, {-3083, 2067, -1732, 0}, {2383, -2302, 2408, 0},
            {3866, -1232, 559, 0}, {-3931, -749, 875, 0}, {3228, -1900, 1657, 0},
            {-1735, 347, 3694, 0}, {-3742, 949, 1368, 0}, {-3653, 358, -1819, 0},
            {1449, -3776, -646, 0}, {-2958, -1740, 2236, 0}, {-3060, -438, -2687, 0},
            {2908, -309, 2868, 0}, {311, -1083, -3938, 0}, {2518, -3155, -692, 0},
            {-2988, 2784, -312, 0}, {-3854, 460, 1310, 0}, {-3025, 349, 2740, 0},
            {-3964, 219, 1009, 0}, {2651, -3003, 855, 0}, {2202, -1417, -3149, 0},
            {-2164, -1849, 2946, 0}, {-3791, 220, -1534, 0}, {-1853, 939, 3530, 0},
            {2239, 694, 3359, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 7}, {
            {3583, 657, -1874, 0}, {289, 767, -4013, 0}, {-3672, -161, 1808, 0},
            {-3746, 894, -1396, 0}, {3520, 1669, 1265, 0}, {-261, 535, 4052, 0},
            {-2796, -1056, 2800, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 7}, {
            {-3439, -1007, 1984, 0}, {-2203, -444, 3425, 0}, {-3467, -1013, 1931, 0},
            {-3025, 349, 2740, 0}, {-3678, -45, 1802, 0}, {-3561, 989, 1766, 0},
            {-3690, 910, 1528, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3851, 50), BAG2_COPY_IN(3852, 51), BAG2_COPY_IN(3853, 52),
            BAG2_COPY_IN(3854, 53), BAG2_COPY_IN(3855, 54), BAG2_COPY_IN(3856, 55),
        },
        .prims04 = {
            {{0, 48, 41, 49}, {1223, 1222, 1222}, {0, 0}, {{1, 173}, {1, 173}, {1, 172}}, 0x00, 12},
            {{0, 6, 33, 19}, {1225, 1251, 1237}, {0, 0}, {{92, 197}, {96, 197}, {97, 211}}, 0x00, 10},
            {{0, 26, 40, 32}, {1244, 1256, 1250}, {0, 0}, {{57, 222}, {54, 224}, {53, 220}}, 0x00, 10},
            {{0, 9, 6, 19}, {1228, 1225, 1237}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 32, 23, 30}, {1250, 1241, 1248}, {0, 0}, {{56, 227}, {55, 224}, {58, 225}}, 0x00, 10},
            {{0, 43, 19, 34}, {1258, 1237, 1252}, {0, 0}, {{97, 211}, {97, 211}, {94, 208}}, 0x00, 10},
            {{0, 18, 15, 37}, {1236, 1233, 1254}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 20, 32, 30}, {1238, 1250, 1248}, {0, 0}, {{56, 227}, {55, 224}, {58, 225}}, 0x00, 10},
            {{0, 15, 16, 37}, {1233, 1234, 1254}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 54, 53, 41}, {945, 944, 1266}, {0, 0}, {{4, 181}, {29, 181}, {17, 169}}, 0x00, 12},
            {{0, 30, 7, 21}, {1248, 1226, 1239}, {0, 0}, {{57, 213}, {67, 195}, {60, 224}}, 0x00, 10},
            {{0, 12, 9, 43}, {1230, 1228, 1258}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 43, 13, 12}, {1258, 1231, 1230}, {0, 0}, {{95, 236}, {95, 236}, {95, 225}}, 0x00, 10},
            {{0, 3, 52, 55}, {1264, 943, 946}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 1, 51, 52}, {1262, 942, 943}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 0, 50, 51}, {1261, 941, 942}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 4, 53, 50}, {1265, 944, 941}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 2, 55, 54}, {1263, 946, 945}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 41, 48, 54}, {1266, 1267, 945}, {0, 0}, {{25, 167}, {16, 181}, {3, 172}}, 0x00, 12},
            {{0, 30, 23, 24}, {1248, 1241, 1242}, {0, 0}, {{57, 213}, {52, 225}, {53, 210}}, 0x00, 10},
            {{0, 17, 37, 16}, {1235, 1254, 1234}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 23, 32, 40}, {1241, 1250, 1256}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 50, 0, 4}, {941, 1261, 1265}, {0, 0}, {{16, 172}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 52, 3, 1}, {943, 1264, 1262}, {0, 0}, {{16, 172}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 55, 2, 3}, {946, 1263, 1264}, {0, 0}, {{16, 174}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 53, 4, 41}, {944, 1265, 1266}, {0, 0}, {{16, 172}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 51, 1, 0}, {942, 1262, 1261}, {0, 0}, {{16, 169}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 9, 19, 43}, {1228, 1237, 1258}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 22, 24, 26}, {1240, 1242, 1244}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 26, 32, 22}, {1244, 1250, 1240}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 32, 20, 22}, {1250, 1238, 1240}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 42, 36, 38}, {1273, 1271, 1272}, {0, 0}, {{252, 15}, {252, 21}, {230, 21}}, 0x00, 13},
            {{0, 30, 21, 20}, {1248, 1239, 1238}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 25, 2, 48}, {1220, 1220, 1223}, {0, 0}, {{2, 176}, {1, 176}, {1, 173}}, 0x00, 12},
            {{0, 49, 7, 30}, {1260, 1226, 1248}, {0, 0}, {{60, 191}, {67, 195}, {57, 213}}, 0x00, 10},
            {{0, 24, 25, 48}, {1242, 1243, 1259}, {0, 0}, {{55, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 48, 2, 54}, {1267, 1263, 945}, {0, 0}, {{30, 183}, {3, 183}, {15, 172}}, 0x00, 12},
            {{0, 36, 42, 18}, {1253, 1257, 1236}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
        },
        .prims05 = {
            {{33, 6, 1, 3}, {1221, 1219, 1219, 1221}, {{1, 179}, {3, 179}, {3, 178}, {2, 179}}, 0x00, 12, {0, 0}},
            {{5, 0, 1, 6}, {1219, 1219, 1218, 1218}, {{3, 178}, {3, 179}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 7, 4, 0}, {1218, 1218, 1218, 1218}, {{4, 176}, {3, 173}, {3, 174}, {3, 176}}, 0x00, 12, {0, 0}},
            {{33, 3, 2, 25}, {1220, 1220, 1221, 1221}, {{2, 176}, {1, 176}, {1, 179}, {2, 179}}, 0x00, 12, {0, 0}},
            {{31, 40, 26, 29}, {1247, 1244, 1256, 1249}, {{59, 231}, {57, 222}, {54, 224}, {57, 232}}, 0x00, 10, {0, 0}},
            {{31, 27, 23, 40}, {1256, 1241, 1245, 1249}, {{63, 223}, {56, 219}, {50, 227}, {58, 229}}, 0x00, 10, {0, 0}},
            {{27, 28, 24, 23}, {1241, 1242, 1246, 1245}, {{57, 218}, {53, 210}, {48, 223}, {50, 226}}, 0x00, 10, {0, 0}},
            {{28, 27, 31, 29}, {1247, 1249, 1245, 1246}, {{59, 231}, {57, 232}, {52, 238}, {54, 237}}, 0x00, 10, {0, 0}},
            {{6, 9, 8, 5}, {1224, 1227, 1228, 1225}, {{79, 195}, {82, 226}, {91, 219}, {91, 197}}, 0x00, 10, {0, 0}},
            {{9, 12, 11, 8}, {1227, 1229, 1230, 1228}, {{82, 226}, {76, 247}, {99, 248}, {92, 220}}, 0x00, 10, {0, 0}},
            {{11, 14, 21, 8}, {1227, 1239, 1232, 1229}, {{82, 227}, {59, 224}, {63, 243}, {75, 247}}, 0x00, 10, {0, 0}},
            {{5, 8, 21, 7}, {1226, 1239, 1227, 1224}, {{67, 195}, {60, 224}, {82, 227}, {79, 195}}, 0x00, 10, {0, 0}},
            {{49, 41, 4, 7}, {1218, 1218, 1222, 1222}, {{3, 174}, {3, 173}, {1, 173}, {1, 173}}, 0x00, 12, {0, 0}},
            {{33, 25, 34, 19}, {1237, 1252, 1243, 1251}, {{97, 211}, {92, 212}, {97, 211}, {92, 212}}, 0x00, 10, {0, 0}},
            {{29, 26, 24, 28}, {1246, 1242, 1244, 1247}, {{93, 222}, {97, 222}, {96, 225}, {93, 226}}, 0x00, 10, {0, 0}},
            {{39, 20, 21, 14}, {1232, 1239, 1238, 1255}, {{55, 237}, {55, 235}, {54, 236}, {55, 236}}, 0x00, 10, {0, 0}},
            {{18, 14, 11, 15}, {1233, 1229, 1232, 1236}, {{77, 248}, {76, 242}, {58, 244}, {57, 249}}, 0x00, 10, {0, 0}},
            {{16, 15, 11, 12}, {1230, 1229, 1233, 1234}, {{97, 235}, {74, 241}, {76, 248}, {98, 243}}, 0x00, 10, {0, 0}},
            {{17, 10, 38, 36}, {1271, 1272, 1268, 1269}, {{252, 21}, {230, 21}, {252, 42}, {252, 36}}, 0x00, 13, {0, 0}},
            {{22, 38, 10, 35}, {1270, 1268, 1272, 1270}, {{230, 43}, {252, 42}, {230, 21}, {230, 36}}, 0x00, 13, {0, 0}},
            {{17, 16, 12, 13}, {1231, 1230, 1234, 1235}, {{55, 235}, {54, 236}, {55, 236}, {55, 237}}, 0x00, 10, {0, 0}},
            {{34, 25, 24, 22}, {1240, 1242, 1243, 1252}, {{55, 236}, {55, 236}, {55, 235}, {54, 236}}, 0x00, 10, {0, 0}},
            {{49, 30, 24, 48}, {1259, 1242, 1248, 1260}, {{56, 191}, {53, 210}, {57, 213}, {60, 193}}, 0x00, 10, {0, 0}},
            {{39, 14, 18, 42}, {1257, 1236, 1232, 1255}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
            {{17, 36, 18, 37}, {1254, 1236, 1253, 1235}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
            {{45, 42, 38, 46}, {1274, 1272, 1273, 1274}, {{230, 2}, {230, 21}, {252, 15}, {252, 2}}, 0x00, 13, {0, 0}},
        },
        .prims10 = {
            {{0, 22, 35, 34}, {127, 127, 127, 0}, {{215, 0}, {208, 19}, {215, 20}}, 0x00, 3},
            {{0, 20, 38, 22}, {127, 127, 127, 0}, {{215, 0}, {208, 19}, {215, 20}}, 0x00, 3},
        },
        .prims11 = {
            {{35, 10, 43, 34}, {127, 127, 127, 0}, {{215, 0}, {215, 20}, {208, 19}, {208, 0}}, 0x00, 3, {0, 0}},
            {{10, 17, 13, 43}, {127, 127, 127, 0}, {{215, 0}, {215, 20}, {208, 19}, {208, 0}}, 0x00, 3, {0, 0}},
            {{44, 47, 45, 46}, {127, 127, 127, 0}, {{208, 19}, {208, 0}, {215, 0}, {215, 20}}, 0x00, 3, {0, 0}},
            {{39, 42, 45, 47}, {127, 127, 127, 0}, {{215, 20}, {208, 19}, {208, 0}, {215, 0}}, 0x00, 3, {0, 0}},
            {{38, 20, 44, 46}, {127, 127, 127, 0}, {{208, 0}, {215, 0}, {215, 20}, {208, 19}}, 0x00, 3, {0, 0}},
            {{47, 44, 20, 39}, {127, 127, 127, 0}, {{206, 32}, {225, 25}, {225, 45}, {206, 45}}, 0x00, 3, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1275, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 42, [5] = 26},
            .bbox = {
                {-1949, -4658, -2313, 0}, {1348, 374, 1634, 0}, {-2249, -4658, 1204, 0},
                {-1434, -4658, -2424, 0}, {919, -4658, 1915, 0}, {-2249, 374, 1204, 0},
            },
        },
        .vertices = {
            {1348, -749, 9, 0}, {941, -743, 1522, 0}, {-1240, -711, 9, 0}, {-833, -717, 1522, 0},
            {941, -743, -1614, 0}, {1014, -744, -38, 0}, {712, -739, 1060, 0},
            {712, -739, -1032, 0}, {1144, -3180, 132, 0}, {869, -3029, 1458, 0},
            {305, -2846, 1635, 0}, {267, -4383, 132, 0}, {214, -3899, 1493, 0},
            {-23, -3417, 1635, 0}, {127, -4658, -1221, 0}, {-1276, -4411, 113, 0},
            {-820, -3957, 1335, 0}, {-557, -3501, 1495, 0}, {-1068, -4638, -1105, 0},
            {-260, -1976, 1615, 0}, {305, -3024, -1412, 0}, {937, -3029, -1264, 0},
            {-1113, -2134, -714, 0}, {-939, -3017, -2313, 0}, {-1426, -2273, -2056, 0},
            {-503, -712, -157, 0}, {-1481, -2834, -1518, 0}, {-1357, -4050, -1888, 0},
            {-1578, -3960, -1783, 0}, {-1538, -3531, -1366, 0}, {-146, -1625, -2001, 0},
            {-1070, -3609, -1485, 0}, {-294, -2653, -1835, 0}, {-396, -721, 1225, 0},
            {-17, -2390, -46, 0}, {-1950, -3597, -60, 0}, {-1266, -3385, 1224, 0},
            {-901, -3049, 1368, 0}, {-1592, -4001, -977, 0}, {-1227, -3780, -1073, 0},
            {-1549, -3273, -30, 0}, {-833, -717, -1614, 0}, {-158, -4052, -1327, 0},
            {-879, -4121, -1211, 0}, {-807, -2989, -1748, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {-61, -4096, 0, 0}, {-63, -4096, -7, 0}, {-15, -4096, -1, 0}, {-45, -4096, -15, 0},
            {-33, -4096, 7, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 39}, {
            {4071, 351, -285, 0}, {2245, 925, 3299, 0}, {2865, 1220, -2661, 0},
            {3883, -1295, 153, 0}, {2857, -550, 2883, 0}, {-3104, -842, 2537, 0},
            {1846, -3539, 917, 0}, {1118, -2454, 3083, 0}, {-1882, 2069, 2992, 0},
            {2149, -2817, -2055, 0}, {-1721, -3539, 1137, 0}, {-1472, -2136, 3170, 0},
            {363, 2520, 3208, 0}, {-1770, -2794, -2416, 0}, {-3177, -565, 2522, 0},
            {-2963, -2091, -1904, 0}, {2922, -742, -2773, 0}, {-3013, -1431, 2377, 0},
            {-3555, 1145, -1681, 0}, {-3925, 174, 1159, 0}, {-2255, -719, 3343, 0},
            {258, -2853, 2927, 0}, {-3028, -2614, 881, 0}, {-1170, -1164, 3749, 0},
            {1348, 657, -3812, 0}, {865, -1346, 3770, 0}, {13, -3674, 1811, 0},
            {-2587, 685, 3101, 0}, {-3189, -2409, 898, 0}, {-4062, 476, 222, 0},
            {-3001, 180, 2782, 0}, {1087, 3930, 390, 0}, {-2965, 168, -2821, 0},
            {171, 3032, -2749, 0}, {-1356, 3738, -984, 0}, {-2617, 2330, -2120, 0},
            {-1582, 1868, -3284, 0}, {1031, 2415, -3143, 0}, {1300, 429, 3861, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {2922, -742, -2773, 0}, {1738, -1593, -3349, 0}, {-3555, 1145, -1681, 0},
            {1173, -1846, -3463, 0}, {-3599, -31, -1955, 0}, {1348, 657, -3812, 0},
            {3620, -1784, -701, 0}, {1993, -2131, -2875, 0}, {387, 1842, -3638, 0},
            {3021, -2713, -541, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 6}, {
            {4056, 571, 35, 0}, {2373, 1181, 3123, 0}, {-4024, 762, 55, 0}, {-2378, 1297, 3073, 0},
            {2424, 1053, -3129, 0}, {-2422, 1152, -3096, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4619, 45), BAG2_COPY_IN(4620, 46), BAG2_COPY_IN(4621, 47),
            BAG2_COPY_IN(4622, 48), BAG2_COPY_IN(4623, 49), BAG2_COPY_IN(4624, 50),
        },
        .prims04 = {
            {{0, 25, 41, 2}, {1277, 1279, 1277}, {0, 0}, {{2, 176}, {1, 173}, {1, 176}}, 0x00, 12},
            {{0, 19, 33, 6}, {1294, 1307, 1281}, {0, 0}, {{97, 211}, {92, 194}, {90, 195}}, 0x00, 10},
            {{0, 32, 29, 26}, {1306, 1303, 1300}, {0, 0}, {{53, 220}, {59, 231}, {57, 222}}, 0x00, 10},
            {{0, 22, 25, 34}, {1297, 1299, 1308}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 30, 23, 32}, {1324, 1320, 1326}, {0, 0}, {{55, 205}, {48, 219}, {56, 217}}, 0x00, 10},
            {{0, 24, 41, 25}, {1298, 1315, 1299}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 19, 10, 34}, {1294, 1285, 1308}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 8, 21, 14}, {1283, 1296, 1289}, {0, 0}, {{77, 226}, {59, 222}, {57, 244}}, 0x00, 10},
            {{0, 25, 22, 24}, {1299, 1297, 1298}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 5, 7, 21}, {1280, 1282, 1296}, {0, 0}, {{76, 195}, {63, 195}, {59, 222}}, 0x00, 10},
            {{0, 32, 20, 21}, {1306, 1295, 1296}, {0, 0}, {{53, 220}, {58, 224}, {60, 225}}, 0x00, 10},
            {{0, 4, 41, 7}, {1275, 1279, 1275}, {0, 0}, {{3, 173}, {1, 173}, {3, 174}}, 0x00, 12},
            {{0, 37, 40, 39}, {1311, 1314, 1313}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 30, 41, 24}, {1324, 1327, 1321}, {0, 0}, {{55, 205}, {50, 194}, {46, 215}}, 0x00, 10},
            {{0, 21, 7, 30}, {1296, 1282, 1304}, {0, 0}, {{60, 225}, {63, 195}, {54, 210}}, 0x00, 10},
            {{0, 32, 26, 22}, {1306, 1300, 1297}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 20, 34, 10}, {1295, 1308, 1285}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 7, 41, 30}, {1282, 1315, 1304}, {0, 0}, {{63, 195}, {56, 194}, {53, 210}}, 0x00, 10},
            {{0, 25, 33, 19}, {1299, 1307, 1294}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 34, 20, 32}, {1308, 1295, 1306}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 19, 34, 25}, {1294, 1308, 1299}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 21, 8, 5}, {1296, 1283, 1280}, {0, 0}, {{59, 222}, {77, 226}, {76, 195}}, 0x00, 10},
            {{0, 26, 24, 22}, {1300, 1298, 1297}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 47, 3, 2}, {1047, 1332, 1331}, {0, 0}, {{9, 168}, {9, 182}, {31, 183}}, 0x00, 12},
            {{0, 47, 46, 1}, {1047, 1046, 1330}, {0, 0}, {{10, 167}, {31, 167}, {31, 183}}, 0x00, 12},
            {{0, 45, 0, 1}, {1045, 1329, 1330}, {0, 0}, {{9, 168}, {10, 182}, {31, 182}}, 0x00, 12},
            {{0, 45, 48, 4}, {1045, 1048, 1333}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 49, 50, 2}, {1049, 1050, 1331}, {0, 0}, {{9, 168}, {31, 168}, {31, 183}}, 0x00, 12},
            {{0, 49, 41, 4}, {1049, 1334, 1333}, {0, 0}, {{9, 168}, {10, 182}, {31, 182}}, 0x00, 12},
            {{0, 24, 23, 30}, {1321, 1320, 1324}, {0, 0}, {{46, 215}, {49, 219}, {55, 205}}, 0x00, 10},
            {{0, 43, 17, 37}, {1317, 1292, 1311}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 37, 39, 43}, {1311, 1313, 1317}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 14, 11, 8}, {1289, 1286, 1283}, {0, 0}, {{57, 244}, {78, 242}, {77, 226}}, 0x00, 10},
            {{0, 22, 34, 32}, {1297, 1308, 1306}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 44, 32, 23}, {1328, 1326, 1320}, {0, 0}, {{53, 222}, {56, 217}, {48, 219}}, 0x00, 10},
            {{0, 21, 30, 32}, {1319, 1324, 1326}, {0, 0}, {{63, 219}, {55, 205}, {57, 216}}, 0x00, 10},
            {{0, 2, 41, 49}, {1331, 1334, 1049}, {0, 0}, {{31, 183}, {9, 182}, {9, 168}}, 0x00, 12},
            {{0, 2, 50, 47}, {1331, 1050, 1047}, {0, 0}, {{31, 183}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 4, 48, 49}, {1333, 1048, 1049}, {0, 0}, {{31, 182}, {31, 167}, {9, 168}}, 0x00, 12},
            {{0, 4, 0, 45}, {1333, 1329, 1045}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 1, 46, 45}, {1330, 1046, 1045}, {0, 0}, {{31, 182}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 1, 3, 47}, {1330, 1332, 1047}, {0, 0}, {{31, 183}, {10, 183}, {10, 167}}, 0x00, 12},
        },
        .prims05 = {
            {{33, 3, 1, 6}, {1276, 1276, 1278, 1278}, {{3, 178}, {3, 179}, {1, 179}, {2, 179}}, 0x00, 12, {0, 0}},
            {{5, 6, 1, 0}, {1275, 1276, 1276, 1275}, {{4, 176}, {3, 179}, {3, 178}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 0, 4, 7}, {1275, 1275, 1275, 1275}, {{3, 174}, {3, 173}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{33, 25, 2, 3}, {1278, 1277, 1277, 1278}, {{1, 179}, {1, 176}, {2, 176}, {2, 179}}, 0x00, 12, {0, 0}},
            {{44, 31, 29, 32}, {1306, 1303, 1305, 1318}, {{53, 220}, {59, 231}, {57, 232}, {54, 224}}, 0x00, 10, {0, 0}},
            {{44, 23, 27, 31}, {1325, 1322, 1320, 1328}, {{50, 228}, {44, 227}, {48, 219}, {53, 222}}, 0x00, 10, {0, 0}},
            {{27, 23, 24, 28}, {1323, 1321, 1320, 1322}, {{44, 228}, {46, 215}, {49, 219}, {45, 228}}, 0x00, 10, {0, 0}},
            {{28, 29, 31, 27}, {1301, 1305, 1303, 1302}, {{52, 238}, {57, 232}, {59, 231}, {54, 237}}, 0x00, 10, {0, 0}},
            {{10, 19, 6, 9}, {1284, 1281, 1294, 1285}, {{95, 225}, {90, 195}, {97, 211}, {97, 222}}, 0x00, 10, {0, 0}},
            {{6, 5, 8, 9}, {1284, 1283, 1280, 1281}, {{92, 224}, {77, 226}, {76, 195}, {90, 195}}, 0x00, 10, {0, 0}},
            {{13, 10, 9, 12}, {1287, 1284, 1285, 1288}, {{95, 236}, {95, 225}, {97, 222}, {97, 230}}, 0x00, 10, {0, 0}},
            {{9, 8, 11, 12}, {1287, 1286, 1283, 1284}, {{94, 236}, {78, 242}, {77, 226}, {92, 224}}, 0x00, 10, {0, 0}},
            {{16, 15, 35, 36}, {1310, 1309, 1290, 1291}, {{92, 229}, {75, 232}, {78, 243}, {94, 236}}, 0x00, 10, {0, 0}},
            {{37, 17, 16, 36}, {1310, 1291, 1292, 1311}, {{92, 229}, {93, 237}, {95, 231}, {94, 225}}, 0x00, 10, {0, 0}},
            {{39, 38, 18, 43}, {1317, 1293, 1312, 1313}, {{96, 225}, {97, 222}, {93, 222}, {93, 226}}, 0x00, 10, {0, 0}},
            {{38, 35, 15, 18}, {1293, 1290, 1309, 1312}, {{57, 244}, {78, 243}, {75, 232}, {58, 235}}, 0x00, 10, {0, 0}},
            {{26, 29, 28, 24}, {1298, 1302, 1303, 1300}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
            {{42, 14, 21, 20}, {1295, 1296, 1289, 1316}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
            {{38, 39, 40, 35}, {1309, 1314, 1313, 1312}, {{75, 232}, {75, 227}, {57, 229}, {58, 235}}, 0x00, 10, {0, 0}},
            {{17, 43, 42, 13}, {1288, 1316, 1317, 1292}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
            {{36, 35, 40, 37}, {1311, 1314, 1309, 1310}, {{93, 224}, {75, 227}, {75, 232}, {92, 229}}, 0x00, 10, {0, 0}},
            {{43, 18, 14, 42}, {1316, 1289, 1293, 1317}, {{96, 225}, {97, 222}, {93, 222}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 15, 11, 14}, {1289, 1286, 1290, 1293}, {{57, 244}, {78, 242}, {78, 248}, {57, 249}}, 0x00, 10, {0, 0}},
            {{16, 12, 11, 15}, {1290, 1286, 1287, 1291}, {{78, 248}, {78, 242}, {94, 236}, {94, 244}}, 0x00, 10, {0, 0}},
            {{17, 13, 12, 16}, {1291, 1287, 1288, 1292}, {{93, 237}, {95, 236}, {97, 230}, {95, 231}}, 0x00, 10, {0, 0}},
            {{13, 42, 20, 10}, {1285, 1295, 1316, 1288}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-7976, 0, 0}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 51, .normal_base = 1335, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 40, [5] = 33},
            .bbox = {
                {-1394, -6381, -2937, 0}, {1348, 374, 1594, 0}, {-1394, -6381, -2937, 0},
                {1197, -6381, -3064, 0}, {-1169, -6381, 1642, 0}, {-1394, 374, -2937, 0},
            },
        },
        .vertices = {
            {1349, -749, 9, 0}, {942, -743, 1522, 0}, {-1239, -711, 9, 0}, {-832, -717, 1522, 0},
            {942, -743, -1614, 0}, {1015, -744, -38, 0}, {713, -739, 1060, 0},
            {713, -739, -1032, 0}, {906, -3029, 1458, 0}, {308, -2768, 1557, 0},
            {220, -3459, 1498, 0}, {-192, -2972, 1595, 0}, {565, -3413, -539, 0},
            {-660, -2838, 347, 0}, {-803, -3411, 1156, 0}, {-465, -2919, 1495, 0},
            {-524, -3346, 329, 0}, {1163, -3557, 299, 0}, {-260, -1663, 1557, 0},
            {494, -3024, -1292, 0}, {1127, -3029, -1144, 0}, {-763, -2134, -714, 0},
            {-502, -712, -157, 0}, {-945, -2650, -1654, 0}, {-1009, -1690, -1907, 0},
            {173, -6382, 155, 0}, {628, -5957, -1562, 0}, {1019, -6204, -1672, 0},
            {-191, -2816, -1640, 0}, {-395, -721, 1225, 0}, {501, -2390, -46, 0},
            {-1012, -2748, 1224, 0}, {-553, -2559, 1368, 0}, {-16, -4025, 403, 0},
            {451, -3360, 232, 0}, {1230, -3470, -472, 0}, {-86, -3493, 314, 0},
            {-145, -1896, -1893, 0}, {-832, -717, -1614, 0}, {700, -5980, -1155, 0},
            {1122, -6251, -1102, 0}, {-1395, -3837, -2937, 0}, {-1217, -3838, -2378, 0},
            {-695, -3955, -2368, 0}, {-783, -3983, -2927, 0}, {515, -3896, 368, 0},
            {-913, -3756, 405, 0}, {-1150, -3048, 400, 0}, {-208, -6037, 81, 0},
            {177, -6360, 686, 0}, {-185, -6009, 588, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {-61, -4096, 0, 0}, {-63, -4096, -7, 0}, {-15, -4096, -1, 0}, {-45, -4096, -15, 0},
            {-33, -4096, 7, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 46}, {
            {4066, 496, 38, 0}, {2162, 1011, 3329, 0}, {2746, 1066, -2846, 0},
            {2895, -507, 2853, 0}, {-3337, 888, 2203, 0}, {271, -2823, 2955, 0},
            {-576, 3064, 2657, 0}, {-4081, -345, -35, 0}, {1072, 2479, -3079, 0},
            {-2216, -2061, 2760, 0}, {341, 1497, 3798, 0}, {1678, 1486, -3428, 0},
            {3258, -1211, 2166, 0}, {-3330, -826, 2238, 0}, {-2069, -1444, -3227, 0},
            {3179, 167, -2577, 0}, {-2979, -1830, 2134, 0}, {-3893, -596, 1126, 0},
            {-2839, -1719, 2400, 0}, {-3870, 944, -953, 0}, {761, -3311, -2288, 0},
            {-3444, -1669, -1458, 0}, {827, -1110, -3855, 0}, {279, -3953, 1034, 0},
            {-2602, 711, 3082, 0}, {-3472, -2013, 818, 0}, {-3066, 713, 2621, 0},
            {639, 3783, 1434, 0}, {-113, -3647, -1862, 0}, {-3284, 781, -2321, 0},
            {4041, -663, -97, 0}, {-155, 1982, -3581, 0}, {1739, 307, -3696, 0},
            {-1205, 1710, -3521, 0}, {-3071, -2021, 1806, 0}, {820, -3174, 2455, 0},
            {-3358, -1687, -1631, 0}, {-2195, -2649, 2223, 0}, {1106, -3641, 1516, 0},
            {2161, -1803, -2976, 0}, {-2486, -2888, 1502, 0}, {-2506, -2556, -1992, 0},
            {-3203, 1300, -2197, 0}, {-3412, -1384, -1794, 0}, {651, -2639, 3064, 0},
            {-3360, -571, 2272, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {4055, 574, 35, 0}, {2372, 1183, 3123, 0}, {-4025, 760, 55, 0}, {-2378, 1296, 3073, 0},
            {2424, 1055, -3129, 0}, {-2422, 1152, -3096, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4619, 51), BAG2_COPY_IN(4620, 52), BAG2_COPY_IN(4621, 53),
            BAG2_COPY_IN(4622, 54), BAG2_COPY_IN(4623, 55), BAG2_COPY_IN(4624, 56),
        },
        .prims04 = {
            {{0, 22, 38, 2}, {1337, 1339, 1337}, {0, 0}, {{2, 176}, {1, 174}, {1, 177}}, 0x00, 12},
            {{0, 18, 29, 6}, {1353, 1364, 1341}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 21, 30, 28}, {1356, 1365, 1363}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 28, 23, 21}, {1363, 1358, 1356}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 37, 38, 24}, {1372, 1373, 1359}, {0, 0}, {{55, 207}, {57, 195}, {55, 205}}, 0x00, 10},
            {{0, 22, 21, 24}, {1357, 1356, 1359}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 21, 22, 30}, {1356, 1357, 1365}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 31, 32, 15}, {1366, 1367, 1350}, {0, 0}, {{91, 218}, {93, 216}, {94, 220}}, 0x00, 10},
            {{0, 18, 9, 30}, {1353, 1344, 1365}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 53, 3, 2}, {1047, 1389, 1388}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 24, 38, 22}, {1359, 1373, 1357}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 5, 7, 20}, {1340, 1342, 1355}, {0, 0}, {{76, 196}, {66, 196}, {62, 216}}, 0x00, 10},
            {{0, 37, 19, 20}, {1372, 1354, 1355}, {0, 0}, {{55, 207}, {60, 218}, {62, 216}}, 0x00, 10},
            {{0, 4, 38, 7}, {1335, 1339, 1335}, {0, 0}, {{3, 174}, {1, 174}, {3, 175}}, 0x00, 12},
            {{0, 15, 14, 31}, {1350, 1349, 1366}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 55, 56, 2}, {1049, 1050, 1388}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 51, 0, 1}, {1045, 1386, 1387}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 37, 28, 19}, {1372, 1363, 1354}, {0, 0}, {{50, 219}, {52, 224}, {54, 225}}, 0x00, 10},
            {{0, 20, 7, 37}, {1355, 1342, 1372}, {0, 0}, {{63, 217}, {66, 196}, {55, 207}}, 0x00, 10},
            {{0, 7, 38, 37}, {1342, 1373, 1372}, {0, 0}, {{66, 196}, {57, 195}, {55, 207}}, 0x00, 10},
            {{0, 22, 29, 18}, {1357, 1364, 1353}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 21, 23, 24}, {1356, 1358, 1359}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 30, 19, 28}, {1365, 1354, 1363}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 53, 52, 1}, {1047, 1046, 1387}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 19, 30, 12}, {1354, 1365, 1347}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 18, 30, 22}, {1353, 1365, 1357}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 20, 35, 5}, {1355, 1370, 1340}, {0, 0}, {{62, 216}, {68, 221}, {76, 196}}, 0x00, 10},
            {{0, 51, 54, 4}, {1045, 1048, 1390}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 55, 38, 4}, {1049, 1391, 1390}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 19, 26, 27}, {1354, 1361, 1362}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 27, 20, 19}, {1362, 1355, 1354}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 8, 6, 5}, {1343, 1341, 1340}, {0, 0}, {{92, 221}, {91, 197}, {76, 196}}, 0x00, 10},
            {{0, 10, 45, 33}, {1345, 1380, 1368}, {0, 0}, {{92, 227}, {77, 227}, {77, 231}}, 0x00, 10},
            {{0, 12, 34, 45}, {1347, 1369, 1380}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 2, 38, 55}, {1388, 1391, 1049}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 2, 56, 53}, {1388, 1050, 1047}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 4, 54, 55}, {1390, 1048, 1049}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 4, 0, 51}, {1390, 1386, 1045}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 1, 52, 51}, {1387, 1046, 1045}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 1, 3, 53}, {1387, 1389, 1047}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
        },
        .prims05 = {
            {{29, 3, 1, 6}, {1336, 1336, 1338, 1338}, {{3, 178}, {3, 179}, {1, 179}, {2, 178}}, 0x00, 12, {0, 0}},
            {{5, 6, 1, 0}, {1335, 1336, 1336, 1335}, {{3, 177}, {3, 179}, {3, 178}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 0, 4, 7}, {1335, 1335, 1335, 1335}, {{3, 175}, {3, 174}, {3, 177}, {3, 176}}, 0x00, 12, {0, 0}},
            {{29, 22, 2, 3}, {1338, 1337, 1337, 1338}, {{1, 179}, {1, 177}, {2, 176}, {2, 178}}, 0x00, 12, {0, 0}},
            {{9, 18, 6, 8}, {1343, 1341, 1353, 1344}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{17, 8, 5, 35}, {1370, 1340, 1343, 1352}, {{68, 221}, {76, 196}, {92, 221}, {76, 223}}, 0x00, 10, {0, 0}},
            {{46, 14, 10, 33}, {1368, 1345, 1349, 1381}, {{77, 231}, {92, 227}, {93, 235}, {78, 236}}, 0x00, 10, {0, 0}},
            {{9, 8, 10, 11}, {1346, 1345, 1343, 1344}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{32, 13, 16, 15}, {1350, 1351, 1348, 1367}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{15, 16, 36, 11}, {1346, 1371, 1351, 1350}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 10, 14, 15}, {1350, 1349, 1345, 1346}, {{94, 220}, {90, 225}, {94, 225}, {95, 220}}, 0x00, 10, {0, 0}},
            {{34, 12, 30, 9}, {1344, 1365, 1347, 1369}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{44, 37, 24, 41}, {1376, 1359, 1372, 1379}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{14, 46, 47, 31}, {1366, 1382, 1381, 1349}, {{93, 235}, {78, 236}, {78, 247}, {95, 247}}, 0x00, 10, {0, 0}},
            {{31, 47, 13, 32}, {1367, 1348, 1382, 1366}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 36, 34, 9}, {1344, 1369, 1371, 1346}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{26, 39, 40, 27}, {1362, 1375, 1374, 1361}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{45, 10, 8, 17}, {1352, 1343, 1345, 1380}, {{76, 223}, {92, 221}, {92, 227}, {77, 227}}, 0x00, 10, {0, 0}},
            {{39, 26, 19, 12}, {1347, 1354, 1361, 1374}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{40, 35, 20, 27}, {1362, 1355, 1370, 1375}, {{56, 252}, {61, 216}, {68, 221}, {63, 252}}, 0x00, 10, {0, 0}},
            {{39, 12, 35, 40}, {1375, 1370, 1347, 1374}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 23, 28, 43}, {1378, 1363, 1358, 1377}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 43, 44, 41}, {1376, 1379, 1378, 1377}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{42, 41, 24, 23}, {1358, 1359, 1376, 1377}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{43, 28, 37, 44}, {1379, 1372, 1363, 1378}, {{47, 225}, {55, 207}, {59, 214}, {50, 228}}, 0x00, 10, {0, 0}},
            {{36, 16, 46, 33}, {1368, 1381, 1351, 1371}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{16, 13, 47, 46}, {1381, 1382, 1348, 1351}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{33, 45, 34, 36}, {1371, 1369, 1380, 1368}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 49, 25, 48}, {1383, 1360, 1384, 1385}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{49, 17, 35, 25}, {1360, 1370, 1352, 1384}, {{68, 253}, {68, 221}, {76, 223}, {74, 253}}, 0x00, 10, {0, 0}},
            {{50, 45, 17, 49}, {1384, 1352, 1380, 1385}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{48, 25, 35, 12}, {1347, 1370, 1360, 1383}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 48, 12, 45}, {1380, 1347, 1383, 1385}, {{92, 216}, {95, 216}, {95, 213}, {91, 213}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 1392, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 4, .copy_in_count = 0,
            .prim_count = {[7] = 13},
            .bbox = {
                {-2917, -2386, -264, 0}, {264, 196, 4322, 0}, {-3838, -2386, 3771, 0},
                {-974, -2386, -1007, 0}, {-2366, -2386, 4653, 0}, {-3838, 196, 3771, 0},
            },
        },
        .vertices = {
            {-1204, -1085, 170, 0}, {-752, -1289, 716, 0}, {-311, 197, -265, 0},
            {-745, -1349, 170, 0}, {265, 197, -265, 0}, {-311, 197, 265, 0}, {265, 197, 265, 0},
            {-1210, -1026, 716, 0}, {-2430, -2178, 1421, 0}, {-1629, -2000, 1624, 0},
            {-1974, -2387, 1421, 0}, {-2139, -1768, 1624, 0}, {-2918, -2029, 4323, 0},
            {-2089, -1851, 4168, 0}, {-2467, -2256, 4323, 0}, {-2534, -1620, 4168, 0},
        },
        .group0 = { {{127, 127, 127, 3}, 16}, {
            {-5089, 1094, -5222, 0}, {5178, -1061, 5140, 0}, {-3512, 5405, -3579, 0},
            {2978, -5327, -4137, 0}, {4644, 1196, -5600, 0}, {-2626, 6284, 2824, 0},
            {4368, 3489, 4807, 0}, {-2993, 5413, 4012, 0}, {-6496, -868, -3377, 0},
            {6553, 706, 3304, 0}, {1481, -7077, -1443, 0}, {-1640, 7066, 1321, 0},
            {-7109, -1604, -1116, 0}, {7150, 1407, 1121, 0}, {1338, -7225, 604, 0},
            {-1511, 7188, -640, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(15, 6415), BAG2_COPY_OUT(13, 6413), BAG2_COPY_OUT(14, 6414),
            BAG2_COPY_OUT(12, 6412),
        },
        .prims07 = {
            {{6, 4, 3, 1}, {1393, 1395, 1396, 1398}},
            {{5, 7, 0, 2}, {1394, 1392, 1399, 1397}},
            {{5, 6, 1, 7}, {1399, 1393, 1398, 1397}},
            {{2, 0, 3, 4}, {1396, 1395, 1392, 1394}},
            {{5, 2, 4, 6}, {1398, 1396, 1394, 1397}},
            {{9, 10, 14, 13}, {1405, 1406, 1402, 1401}},
            {{1, 9, 11, 7}, {1399, 1403, 1401, 1393}},
            {{1, 3, 10, 9}, {1401, 1402, 1395, 1393}},
            {{10, 3, 0, 8}, {1400, 1392, 1395, 1402}},
            {{7, 11, 8, 0}, {1392, 1400, 1403, 1399}},
            {{15, 11, 9, 13}, {1405, 1401, 1403, 1407}},
            {{11, 15, 12, 8}, {1400, 1404, 1407, 1403}},
            {{8, 12, 14, 10}, {1402, 1406, 1404, 1400}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-1996, 3680, 4231}, 0},
    },
    /* node 26: type 1, parent 25, next sibling -1, first child -1, next root -1 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 60, .normal_base = 1408, .group_count_a = 4, .group_count_b = 3, .copy_out_count = 0, .copy_in_count = 10,
            .prim_count = {[4] = 39, [5] = 15, [6] = 17, [7] = 22},
            .bbox = {
                {-2304, -8309, -1507, 0}, {1424, 3103, 3059, 0}, {-2337, -8309, -1470, 0},
                {1313, -8309, -1560, 0}, {-2224, -8309, 3136, 0}, {-2337, 3103, -1470, 0},
            },
        },
        .vertices = {
            {1348, -741, 106, 0}, {53, -545, 1395, 0}, {-1337, -703, 331, 0}, {-383, -7481, 929, 0},
            {941, -946, -1504, 0}, {1014, -742, 59, 0}, {609, -581, 1308, 0}, {712, -867, -927, 0},
            {1160, -3046, 1498, 0}, {572, -1163, 1757, 0}, {69, -894, 1901, 0},
            {120, -4410, 2482, 0}, {253, -2788, 2828, 0}, {70, -2265, 2685, 0},
            {-105, -5728, 1282, 0}, {-1418, -4278, 2474, 0}, {-786, -2448, 2792, 0},
            {1171, 1664, 2640, 0}, {-1434, -5527, 1405, 0}, {-973, -556, 1469, 0},
            {180, -4336, -85, 0}, {814, -4139, 264, 0}, {-1168, -2017, 75, 0},
            {-919, -3674, -955, 0}, {-1467, -2887, -976, 0}, {-673, -2205, 337, 0},
            {-1547, -3330, -120, 0}, {-1360, -4538, -551, 0}, {-1679, -4384, -358, 0},
            {1098, 1866, 2123, 0}, {-47, -2202, -1309, 0}, {-1287, -3955, 4, 0},
            {-303, -3212, -683, 0}, {668, 1812, 2747, 0}, {-742, -3510, -302, 0},
            {-1752, -3332, 1560, 0}, {-1177, -2246, 1833, 0}, {-337, -1961, 1769, 0},
            {-1999, -4572, 1195, 0}, {-1326, -4473, 1028, 0}, {-1838, -7134, 1020, 0},
            {-833, -920, -1508, 0}, {-1082, -7296, 1352, 0}, {-1138, -7259, -503, 0},
            {-386, -7460, -45, 0}, {-1893, -7113, 45, 0}, {-2304, -7832, -124, 0},
            {1097, -617, 1031, 0}, {652, 2000, 2210, 0}, {-193, -7819, 1080, 0},
            {-2128, -7342, 1198, 0}, {-1122, -7567, 1642, 0}, {-1196, -7525, -825, 0},
            {-197, -7799, -215, 0}, {-2201, -7323, -98, 0}, {-296, -8309, 1077, 0},
            {-2231, -7842, 1198, 0}, {-1226, -8092, 1632, 0}, {-1299, -8070, -825, 0},
            {-300, -8303, -241, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 34}, {
            {-3725, 369, 1663, 0}, {-4057, 304, 479, 0}, {4080, 342, 118, 0}, {4081, 172, 299, 0},
            {3028, -329, -2738, 0}, {3900, -244, 1229, 0}, {3318, 370, 2373, 0},
            {-1788, 925, 3567, 0}, {1941, -1798, 3127, 0}, {1976, 487, 3555, 0},
            {-663, 2416, 3241, 0}, {2759, -2087, 2193, 0}, {-2620, -886, 3021, 0},
            {-1337, 1618, 3517, 0}, {-3106, -1995, 1775, 0}, {1470, -1418, -3550, 0},
            {2985, -1678, -2247, 0}, {-3278, -199, 2447, 0}, {1686, -2520, -2755, 0},
            {-3839, 3, -1428, 0}, {-3342, 431, 2329, 0}, {-3561, 348, 1994, 0},
            {2230, -3389, 562, 0}, {-3436, -1585, 1568, 0}, {1611, -1268, -3546, 0},
            {-3854, -1301, 477, 0}, {1590, -2525, -2806, 0}, {3084, -2632, 580, 0},
            {-3498, 1539, -1474, 0}, {-2633, 3137, 9, 0}, {-3271, 2409, -522, 0},
            {-3673, -511, -1738, 0}, {-938, 506, -3955, 0}, {-1239, 111, -3902, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 4}, {
            {-42, -4061, 529, 0}, {77, -4064, 503, 0}, {-61, -4061, 531, 0}, {-23, -4062, 528, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 8}, {
            {4056, 572, -38, 0}, {383, 636, 4028, 0}, {-4057, 304, 479, 0}, {2440, 660, -3223, 0},
            {1361, 216, 3857, 0}, {-2890, 1419, 2532, 0}, {-2380, 813, -3232, 0},
            {3473, 604, 2085, 0},
        } },
        .group3 = { {{51, 51, 51, 0}, 4}, {
            {1470, -1418, -3550, 0}, {-3854, -1301, 477, 0}, {1590, -2525, -2806, 0},
            {-965, -1986, -3450, 0},
        } },
        .group4 = { {{127, 127, 127, 3}, 21}, {
            {-7113, 1883, -465, 0}, {6392, 1469, 3368, 0}, {5062, 2117, -4924, 0},
            {5972, 666, 4272, 0}, {-5149, 1903, 4921, 0}, {4965, -3757, 3948, 0},
            {5695, -2434, 3999, 0}, {-3862, -1761, 6029, 0}, {2646, -2553, -6391, 0},
            {-6015, 775, 4192, 0}, {4477, 793, -5804, 0}, {-6938, -2342, 859, 0},
            {-4655, -627, 5683, 0}, {-5966, 3662, 2314, 0}, {-7091, 1696, 1097, 0},
            {-5584, 3323, 3483, 0}, {924, 1677, 7120, 0}, {299, 2716, -6848, 0},
            {6394, 1817, -3190, 0}, {-5335, 4199, -2874, 0}, {-5464, 2518, -4262, 0},
        } },
        .group5 = { {{63, 63, 63, 3}, 15}, {
            {6392, 1469, 3368, 0}, {-5584, 3323, 3483, 0}, {924, 1677, 7120, 0},
            {299, 2716, -6848, 0}, {6394, 1817, -3190, 0}, {-5335, 4199, -2874, 0},
            {-1738, -7165, 5, 0}, {6378, 1675, 3297, 0}, {-4713, 4164, 3849, 0},
            {1107, 2796, 6731, 0}, {471, 3283, -6585, 0}, {6375, 1798, -3238, 0},
            {-5274, 4271, -2882, 0}, {-1678, -7179, -19, 0}, {-1708, -7172, -7, 0},
        } },
        .group6 = { {{63, 63, 63, 3}, 12}, {
            {-6481, 1387, -3230, 0}, {6378, 1675, 3297, 0}, {-4713, 4164, 3849, 0},
            {1107, 2796, 6731, 0}, {471, 3283, -6585, 0}, {6375, 1798, -3238, 0},
            {-5274, 4271, -2882, 0}, {6259, -1340, 3659, 0}, {-5919, 1162, 4240, 0},
            {434, -176, 7358, 0}, {-255, 227, -7365, 0}, {6270, -1191, -3691, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4619, 60), BAG2_COPY_IN(4620, 61), BAG2_COPY_IN(4621, 62),
            BAG2_COPY_IN(4622, 63), BAG2_COPY_IN(4623, 64), BAG2_COPY_IN(4624, 65),
            BAG2_COPY_IN(6412, 66), BAG2_COPY_IN(6415, 67), BAG2_COPY_IN(6414, 68),
            BAG2_COPY_IN(6413, 69),
        },
        .prims04 = {
            {{0, 27, 31, 34}, {1430, 1433, 1435}, {0, 0}, {{50, 227}, {58, 229}, {63, 223}}, 0x00, 10},
            {{0, 28, 31, 27}, {1431, 1433, 1430}, {0, 0}, {{54, 237}, {59, 231}, {57, 232}}, 0x00, 10},
            {{0, 30, 23, 32}, {1432, 1426, 1434}, {0, 0}, {{48, 247}, {48, 245}, {50, 245}}, 0x00, 10},
            {{0, 2, 41, 64}, {1448, 1452, 1049}, {0, 0}, {{31, 182}, {9, 183}, {9, 168}}, 0x00, 12},
            {{0, 8, 11, 12}, {1413, 1416, 1417}, {0, 0}, {{77, 226}, {78, 242}, {94, 231}}, 0x00, 10},
            {{0, 32, 20, 21}, {1434, 1423, 1424}, {0, 0}, {{53, 220}, {58, 224}, {60, 225}}, 0x00, 10},
            {{0, 4, 41, 7}, {1444, 1444, 1444}, {0, 0}, {{3, 173}, {1, 173}, {3, 174}}, 0x00, 12},
            {{0, 32, 23, 34}, {1434, 1426, 1435}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 39, 38, 18}, {1440, 1439, 1422}, {0, 0}, {{96, 225}, {93, 226}, {93, 222}}, 0x00, 10},
            {{0, 15, 18, 38}, {1420, 1422, 1439}, {0, 0}, {{78, 243}, {57, 243}, {61, 234}}, 0x00, 10},
            {{0, 21, 7, 30}, {1424, 1412, 1432}, {0, 0}, {{61, 220}, {66, 195}, {59, 208}}, 0x00, 10},
            {{0, 7, 41, 30}, {1412, 1441, 1432}, {0, 0}, {{68, 197}, {56, 194}, {59, 208}}, 0x00, 10},
            {{0, 37, 10, 13}, {1438, 1415, 1418}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 4, 63, 64}, {1449, 1048, 1049}, {0, 0}, {{31, 183}, {31, 167}, {9, 167}}, 0x00, 12},
            {{0, 20, 14, 21}, {1423, 1419, 1424}, {0, 0}, {{97, 222}, {96, 225}, {93, 226}}, 0x00, 10},
            {{0, 35, 38, 39}, {1436, 1439, 1440}, {0, 0}, {{48, 247}, {48, 245}, {50, 245}}, 0x00, 10},
            {{0, 21, 30, 32}, {1424, 1432, 1434}, {0, 0}, {{48, 247}, {48, 245}, {50, 245}}, 0x00, 10},
            {{0, 26, 24, 22}, {1429, 1427, 1425}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 13, 12, 16}, {1418, 1417, 1421}, {0, 0}, {{97, 230}, {95, 236}, {93, 237}}, 0x00, 10},
            {{0, 1, 62, 61}, {1447, 1047, 1046}, {0, 0}, {{16, 188}, {3, 168}, {30, 168}}, 0x00, 12},
            {{0, 60, 0, 47}, {1045, 1446, 1453}, {0, 0}, {{15, 169}, {18, 184}, {2, 183}}, 0x00, 12},
            {{0, 60, 63, 4}, {1045, 1048, 1449}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 64, 65, 2}, {1049, 1050, 1448}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 64, 41, 4}, {1049, 1452, 1449}, {0, 0}, {{9, 167}, {9, 182}, {31, 183}}, 0x00, 12},
            {{0, 4, 0, 60}, {1449, 1446, 1045}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 38, 35, 15}, {1439, 1436, 1420}, {0, 0}, {{61, 234}, {77, 231}, {78, 243}}, 0x00, 10},
            {{0, 28, 24, 26}, {1431, 1427, 1429}, {0, 0}, {{93, 222}, {97, 222}, {96, 225}}, 0x00, 10},
            {{0, 19, 1, 2}, {1443, 1443, 1443}, {0, 0}, {{0, 180}, {0, 180}, {0, 180}}, 0x00, 12},
            {{0, 1, 19, 62}, {1447, 1451, 1047}, {0, 0}, {{25, 173}, {8, 173}, {9, 187}}, 0x00, 12},
            {{0, 65, 62, 19}, {1050, 1047, 1451}, {0, 0}, {{31, 171}, {2, 170}, {5, 189}}, 0x00, 12},
            {{0, 19, 2, 65}, {1451, 1448, 1050}, {0, 0}, {{6, 183}, {31, 183}, {31, 168}}, 0x00, 12},
            {{0, 61, 60, 47}, {1046, 1045, 1453}, {0, 0}, {{26, 170}, {4, 171}, {18, 182}}, 0x00, 12},
            {{0, 6, 1, 61}, {1450, 1447, 1046}, {0, 0}, {{20, 177}, {10, 176}, {23, 190}}, 0x00, 12},
            {{0, 61, 47, 6}, {1046, 1453, 1450}, {0, 0}, {{12, 174}, {4, 179}, {13, 188}}, 0x00, 12},
            {{0, 24, 41, 2}, {1427, 1441, 1409}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 31, 28, 26}, {1433, 1431, 1429}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 12, 9, 8}, {1417, 1414, 1413}, {0, 0}, {{94, 236}, {92, 224}, {77, 226}}, 0x00, 10},
            {{0, 2, 22, 24}, {1409, 1425, 1427}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 34, 23, 27}, {1435, 1426, 1430}, {0, 0}, {{63, 223}, {56, 219}, {50, 227}}, 0x00, 10},
        },
        .prims05 = {
            {{6, 5, 8, 9}, {1414, 1413, 1410, 1411}, {{90, 213}, {76, 224}, {78, 194}, {94, 199}}, 0x00, 10, {0, 0}},
            {{5, 0, 4, 7}, {1444, 1444, 1442, 1442}, {{3, 174}, {3, 173}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{27, 23, 24, 28}, {1431, 1427, 1426, 1430}, {{47, 225}, {49, 216}, {53, 221}, {49, 226}}, 0x00, 10, {0, 0}},
            {{13, 10, 9, 12}, {1417, 1414, 1415, 1418}, {{95, 236}, {95, 225}, {97, 222}, {97, 230}}, 0x00, 10, {0, 0}},
            {{8, 21, 14, 11}, {1416, 1419, 1424, 1413}, {{78, 244}, {62, 240}, {61, 222}, {77, 226}}, 0x00, 10, {0, 0}},
            {{22, 2, 1, 25}, {1428, 1408, 1409, 1425}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
            {{5, 7, 21, 8}, {1413, 1424, 1412, 1410}, {{77, 225}, {61, 225}, {66, 193}, {76, 195}}, 0x00, 10, {0, 0}},
            {{36, 16, 15, 35}, {1436, 1420, 1421, 1437}, {{76, 231}, {76, 239}, {96, 236}, {91, 227}}, 0x00, 10, {0, 0}},
            {{13, 16, 36, 37}, {1438, 1437, 1421, 1418}, {{50, 247}, {50, 245}, {48, 245}, {48, 247}}, 0x00, 10, {0, 0}},
            {{23, 30, 41, 24}, {1427, 1441, 1432, 1426}, {{49, 216}, {53, 193}, {59, 208}, {53, 219}}, 0x00, 10, {0, 0}},
            {{36, 35, 39, 37}, {1438, 1440, 1436, 1437}, {{48, 245}, {48, 247}, {50, 247}, {50, 245}}, 0x00, 10, {0, 0}},
            {{18, 15, 11, 14}, {1419, 1416, 1420, 1422}, {{59, 241}, {79, 243}, {77, 251}, {56, 247}}, 0x00, 10, {0, 0}},
            {{12, 11, 15, 16}, {1421, 1420, 1416, 1417}, {{96, 244}, {78, 248}, {78, 242}, {94, 236}}, 0x00, 10, {0, 0}},
            {{0, 5, 6, 47}, {1445, 1445, 1442, 1442}, {{3, 179}, {0, 180}, {4, 176}, {3, 179}}, 0x00, 12, {0, 0}},
            {{26, 22, 25, 31}, {1433, 1428, 1425, 1429}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
        },
        .prims06 = {
            {{0, 43, 20, 31}, {1475, 1466, 1469}, {0, 0}},
            {{0, 18, 40, 39}, {1465, 1473, 1472}, {0, 0}},
            {{0, 20, 32, 34}, {1454, 1456, 1457}, {0, 0}},
            {{0, 20, 34, 31}, {1454, 1457, 1455}, {0, 0}},
            {{0, 31, 45, 43}, {1469, 1477, 1475}, {0, 0}},
            {{0, 43, 44, 20}, {1475, 1476, 1466}, {0, 0}},
            {{0, 14, 3, 42}, {1463, 1459, 1474}, {0, 0}},
            {{0, 18, 14, 42}, {1465, 1463, 1474}, {0, 0}},
            {{0, 42, 40, 18}, {1474, 1473, 1465}, {0, 0}},
            {{0, 17, 66, 67}, {1464, 1404, 1407}, {0, 0}},
            {{0, 48, 29, 67}, {1478, 1468, 1407}, {0, 0}},
            {{0, 17, 33, 68}, {1464, 1470, 1406}, {0, 0}},
            {{0, 48, 69, 68}, {1478, 1405, 1406}, {0, 0}},
            {{0, 68, 33, 48}, {1406, 1470, 1478}, {0, 0}},
            {{0, 68, 66, 17}, {1406, 1404, 1464}, {0, 0}},
            {{0, 67, 29, 17}, {1407, 1468, 1464}, {0, 0}},
            {{0, 67, 69, 48}, {1407, 1405, 1478}, {0, 0}},
        },
        .prims07 = {
            {{56, 57, 58, 46}, {1485, 1493, 1493, 1485}},
            {{3, 14, 20, 44}, {1476, 1466, 1463, 1459}},
            {{40, 45, 31, 39}, {1472, 1469, 1477, 1473}},
            {{31, 25, 37, 39}, {1472, 1471, 1467, 1469}},
            {{29, 48, 1, 6}, {1460, 1458, 1478, 1468}},
            {{29, 6, 9, 17}, {1464, 1461, 1460, 1468}},
            {{33, 17, 9, 10}, {1462, 1461, 1464, 1470}},
            {{48, 33, 10, 1}, {1458, 1462, 1470, 1478}},
            {{10, 37, 25, 1}, {1458, 1467, 1471, 1462}},
            {{43, 52, 53, 44}, {1483, 1490, 1489, 1482}},
            {{42, 3, 49, 51}, {1488, 1486, 1479, 1481}},
            {{3, 44, 53, 49}, {1486, 1490, 1483, 1479}},
            {{45, 54, 52, 43}, {1482, 1489, 1491, 1484}},
            {{40, 50, 54, 45}, {1484, 1491, 1487, 1480}},
            {{40, 42, 51, 50}, {1487, 1488, 1481, 1480}},
            {{49, 53, 59, 55}, {1501, 1505, 1499, 1495}},
            {{59, 53, 52, 58}, {1504, 1498, 1499, 1505}},
            {{46, 58, 52, 54}, {1500, 1498, 1504, 1494}},
            {{50, 56, 46, 54}, {1500, 1494, 1502, 1496}},
            {{50, 51, 57, 56}, {1502, 1503, 1497, 1496}},
            {{55, 57, 51, 49}, {1495, 1497, 1503, 1501}},
            {{55, 59, 58, 57}, {1493, 1493, 1492, 1492}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-1996, -3680, 4231}, 0},
    },
    /* node 27: type 4, parent -1, next sibling -1, first child 28, next root -1 */
    .node27 = {
        .header = { .type = 4, .vertex_count = 13, .tri_count = 14, .quad_count = 4,
            .bbox = {{-4529, -2468, -2773, 0}, {4529, 3942, 2308, 0}, {-4529, -2468, -2773, 0}, {4529, -2468, -2773, 0}, {-4529, -2468, 2308, 0}, {-4529, 3942, -2773, 0}} },
        .vertices = {
            {-3506, 2805, -1879, 0}, {-3506, 2112, 2308, 0}, {3506, 2805, -1879, 0},
            {3506, 2112, 2308, 0}, {-4530, 0, -2773, 0}, {-4530, 0, 2227, 0}, {4530, 0, -2773, 0},
            {4530, 0, 2227, 0}, {0, -2044, 1715, 0}, {0, -2044, -2005, 0}, {0, 3942, 215, 0},
            {-3429, -2469, -529, 0}, {3429, -2469, -529, 0},
        },
        .tris = {
            {{0, 12, 8, 7}, {127, 127, 127, 0}}, {{0, 4, 9, 6}, {127, 127, 127, 0}},
            {{0, 11, 4, 5}, {127, 127, 127, 0}}, {{0, 7, 8, 5}, {127, 127, 127, 0}},
            {{0, 10, 3, 1}, {127, 127, 127, 0}}, {{0, 10, 0, 2}, {127, 127, 127, 0}},
            {{0, 2, 3, 10}, {127, 127, 127, 0}}, {{0, 1, 0, 10}, {127, 127, 127, 0}},
            {{0, 11, 8, 9}, {127, 127, 127, 0}}, {{0, 12, 6, 9}, {127, 127, 127, 0}},
            {{0, 5, 8, 11}, {127, 127, 127, 0}}, {{0, 9, 4, 11}, {127, 127, 127, 0}},
            {{0, 9, 8, 12}, {127, 127, 127, 0}}, {{0, 7, 6, 12}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 0, 4, 6}, {127, 127, 127, 0}}, {{1, 3, 7, 5}, {127, 127, 127, 0}},
            {{3, 2, 6, 7}, {127, 127, 127, 0}}, {{1, 5, 4, 0}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4864}, 0, {0, 25949, -1703}, 0},
    },
    /* node 28: type 4, parent 27, next sibling 29, first child 33, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-3938, -3040, -2043, 0}, {3938, 1684, 3291, 0}, {-3938, -3040, -2043, 0}, {3938, -3040, -2043, 0}, {-3938, -3040, 3291, 0}, {-3938, 1684, -2043, 0}} },
        .vertices = {
            {-3206, -1301, -1889, 0}, {-3206, -2239, 2408, 0}, {3206, -1301, -1889, 0},
            {3206, -2239, 2408, 0}, {-3668, 1014, -2043, 0}, {-3939, -292, 3291, 0},
            {3939, -292, 3291, 0}, {3668, 1014, -2043, 0}, {0, 1684, 504, 0}, {0, -3041, 22, 0},
        },
        .tris = {
            {{0, 8, 7, 6}, {127, 127, 127, 0}}, {{0, 9, 2, 0}, {127, 127, 127, 0}},
            {{0, 9, 1, 3}, {127, 127, 127, 0}}, {{0, 8, 5, 4}, {127, 127, 127, 0}},
            {{0, 4, 7, 8}, {127, 127, 127, 0}}, {{0, 6, 5, 8}, {127, 127, 127, 0}},
            {{0, 0, 1, 9}, {127, 127, 127, 0}}, {{0, 3, 2, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 2, 7, 4}, {127, 127, 127, 0}}, {{1, 0, 4, 5}, {127, 127, 127, 0}},
            {{3, 6, 7, 2}, {127, 127, 127, 0}}, {{3, 1, 5, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 3842}, 0, {0, 4373, 181}, 0},
    },
    /* node 29: type 4, parent 27, next sibling 30, first child 32, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1129, -8747, -2131, 0}, {3298, 1850, 2745, 0}, {-1241, -8747, 2706, 0}, {-1121, -8747, -2164, 0}, {3183, -8747, 2814, 0}, {-1241, 1850, 2706, 0}} },
        .vertices = {
            {2257, 1281, 2745, 0}, {-459, 1818, 119, 0}, {3298, -8489, -1858, 0},
            {2759, 1851, -2069, 0}, {-1129, -8489, -1858, 0}, {-1065, 349, -2132, 0},
            {-605, -8747, 2633, 0}, {-676, -221, 2720, 0}, {2608, -8747, 2633, 0},
        },
        .tris = {
            {{0, 1, 5, 3}, {127, 127, 127, 0}}, {{0, 1, 3, 0}, {127, 127, 127, 0}},
            {{0, 1, 7, 5}, {127, 127, 127, 0}}, {{0, 1, 0, 7}, {127, 127, 127, 0}},
        },
        .quads = {
            {{8, 0, 3, 2}, {127, 127, 127, 0}}, {{5, 4, 2, 3}, {127, 127, 127, 0}},
            {{6, 4, 5, 7}, {127, 127, 127, 0}}, {{7, 0, 8, 6}, {127, 127, 127, 0}},
            {{8, 2, 4, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4727, 4531, 3449}, 0, {1350, -2243, -286}, 0},
    },
    /* node 30: type 4, parent 27, next sibling -1, first child 31, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1129, -8747, -2745, 0}, {3298, 1850, 2131, 0}, {-1241, -8747, -2706, 0}, {3183, -8747, -2814, 0}, {-1121, -8747, 2164, 0}, {-1241, 1850, -2706, 0}} },
        .vertices = {
            {2257, 1281, -2745, 0}, {-459, 1818, -119, 0}, {3298, -8489, 1858, 0},
            {2759, 1851, 2069, 0}, {-1129, -8489, 1858, 0}, {-1065, 349, 2132, 0},
            {-605, -8747, -2633, 0}, {-676, -221, -2720, 0}, {2608, -8747, -2633, 0},
        },
        .tris = {
            {{0, 3, 5, 1}, {127, 127, 127, 0}}, {{0, 0, 3, 1}, {127, 127, 127, 0}},
            {{0, 5, 7, 1}, {127, 127, 127, 0}}, {{0, 7, 0, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{8, 2, 3, 0}, {127, 127, 127, 0}}, {{5, 3, 2, 4}, {127, 127, 127, 0}},
            {{6, 7, 5, 4}, {127, 127, 127, 0}}, {{7, 6, 8, 0}, {127, 127, 127, 0}},
            {{6, 4, 2, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4727, 4531, 3449}, 0, {-1350, -2243, -286}, 0},
    },
    /* node 31: type 4, parent 30, next sibling -1, first child -1, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 16, .tri_count = 10, .quad_count = 9,
            .bbox = {{-2644, -13977, -6455, 0}, {4198, 1842, 4948, 0}, {-2644, -13977, -6455, 0}, {4198, -13977, -6455, 0}, {-2644, -13977, 4948, 0}, {-2644, 1842, -6455, 0}} },
        .vertices = {
            {-1405, -13977, 4948, 0}, {1826, 1584, -2662, 0}, {2326, -10100, -3182, 0},
            {-1386, 1584, -2662, 0}, {-1549, -10100, -3182, 0}, {-1911, 1843, 1828, 0},
            {2516, 1843, 1828, 0}, {-2460, -13977, -2447, 0}, {4139, -13977, -2447, 0},
            {1922, -10881, -6305, 0}, {2727, -13977, -6456, 0}, {-1232, -13977, -6456, 0},
            {-693, -10881, -6305, 0}, {2364, -13977, 4948, 0}, {4199, -11098, 908, 0},
            {-2644, -11098, 908, 0},
        },
        .tris = {
            {{0, 1, 2, 14}, {127, 127, 127, 0}}, {{0, 5, 0, 15}, {127, 127, 127, 0}},
            {{0, 4, 15, 0}, {127, 127, 127, 0}}, {{0, 2, 8, 13}, {127, 127, 127, 0}},
            {{0, 14, 13, 6}, {127, 127, 127, 0}}, {{0, 14, 6, 1}, {127, 127, 127, 0}},
            {{0, 13, 14, 2}, {127, 127, 127, 0}}, {{0, 0, 7, 4}, {127, 127, 127, 0}},
            {{0, 15, 4, 3}, {127, 127, 127, 0}}, {{0, 3, 5, 15}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 10, 8, 2}, {127, 127, 127, 0}}, {{3, 4, 2, 1}, {127, 127, 127, 0}},
            {{12, 11, 10, 9}, {127, 127, 127, 0}}, {{12, 4, 7, 11}, {127, 127, 127, 0}},
            {{10, 11, 7, 8}, {127, 127, 127, 0}}, {{0, 5, 6, 13}, {127, 127, 127, 0}},
            {{0, 13, 8, 7}, {127, 127, 127, 0}}, {{9, 2, 4, 12}, {127, 127, 127, 0}},
            {{1, 6, 5, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {782, -7460, 30}, 0},
    },
    /* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 16, .tri_count = 10, .quad_count = 9,
            .bbox = {{-2644, -13977, -4948, 0}, {4198, 1842, 6455, 0}, {-2644, -13977, -4948, 0}, {4198, -13977, -4948, 0}, {-2644, -13977, 6455, 0}, {-2644, 1842, -4948, 0}} },
        .vertices = {
            {-1405, -13977, -4948, 0}, {1826, 1584, 2662, 0}, {2326, -10100, 3182, 0},
            {-1386, 1584, 2662, 0}, {-1549, -10100, 3182, 0}, {-1911, 1843, -1828, 0},
            {2516, 1843, -1828, 0}, {-2460, -13977, 2447, 0}, {4139, -13977, 2447, 0},
            {1922, -10881, 6305, 0}, {2727, -13977, 6456, 0}, {-1232, -13977, 6456, 0},
            {-693, -10881, 6305, 0}, {2364, -13977, -4948, 0}, {4199, -11098, -908, 0},
            {-2644, -11098, -908, 0},
        },
        .tris = {
            {{0, 14, 2, 1}, {127, 127, 127, 0}}, {{0, 15, 0, 5}, {127, 127, 127, 0}},
            {{0, 0, 15, 4}, {127, 127, 127, 0}}, {{0, 13, 8, 2}, {127, 127, 127, 0}},
            {{0, 6, 13, 14}, {127, 127, 127, 0}}, {{0, 1, 6, 14}, {127, 127, 127, 0}},
            {{0, 2, 14, 13}, {127, 127, 127, 0}}, {{0, 4, 7, 0}, {127, 127, 127, 0}},
            {{0, 3, 4, 15}, {127, 127, 127, 0}}, {{0, 15, 5, 3}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 2, 8, 10}, {127, 127, 127, 0}}, {{3, 1, 2, 4}, {127, 127, 127, 0}},
            {{9, 10, 11, 12}, {127, 127, 127, 0}}, {{12, 11, 7, 4}, {127, 127, 127, 0}},
            {{10, 8, 7, 11}, {127, 127, 127, 0}}, {{0, 13, 6, 5}, {127, 127, 127, 0}},
            {{0, 7, 8, 13}, {127, 127, 127, 0}}, {{9, 12, 4, 2}, {127, 127, 127, 0}},
            {{1, 3, 5, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {782, -7460, -30}, 0},
    },
    /* node 33: type 4, parent 28, next sibling -1, first child 34, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 24, .tri_count = 10, .quad_count = 15,
            .bbox = {{-3838, -6436, -7426, 0}, {3838, 5058, 3005, 0}, {-3838, -6436, -7426, 0}, {3838, -6436, -7426, 0}, {-3838, -6436, 3005, 0}, {-3838, 5058, -7426, 0}} },
        .vertices = {
            {-3751, -6436, -7427, 0}, {-3751, -6436, -4386, 0}, {-3751, 4277, -7427, 0},
            {3751, -6436, -7427, 0}, {3751, -6436, -4386, 0}, {3751, 4277, -7427, 0},
            {-3751, 4277, -4386, 0}, {3751, 4277, -4386, 0}, {2926, 5058, -5906, 0},
            {-2926, 5058, -5906, 0}, {-3688, 3616, -3991, 0}, {-3688, 2841, 1217, 0},
            {3688, 3616, -3991, 0}, {3688, 2841, 1217, 0}, {-3171, 247, 3006, 0},
            {-3838, 1021, -4410, 0}, {3838, 1021, -4410, 0}, {3171, 247, 3006, 0},
            {0, 4497, -1897, 0}, {-3839, -1846, -3405, 0}, {-3839, -2867, 2893, 0},
            {3839, -2834, 2893, 0}, {3839, -1846, -3405, 0}, {0, -4177, -888, 0},
        },
        .tris = {
            {{0, 8, 5, 7}, {127, 127, 127, 0}}, {{0, 9, 6, 2}, {127, 127, 127, 0}},
            {{0, 10, 12, 18}, {127, 127, 127, 0}}, {{0, 18, 12, 13}, {127, 127, 127, 0}},
            {{0, 18, 11, 10}, {127, 127, 127, 0}}, {{0, 13, 11, 18}, {127, 127, 127, 0}},
            {{0, 23, 22, 19}, {127, 127, 127, 0}}, {{0, 23, 20, 21}, {127, 127, 127, 0}},
            {{0, 19, 20, 23}, {127, 127, 127, 0}}, {{0, 21, 22, 23}, {127, 127, 127, 0}},
        },
        .quads = {
            {{6, 1, 0, 2}, {127, 127, 127, 0}}, {{7, 4, 1, 6}, {127, 127, 127, 0}},
            {{5, 3, 4, 7}, {127, 127, 127, 0}}, {{2, 0, 3, 5}, {127, 127, 127, 0}},
            {{1, 4, 3, 0}, {127, 127, 127, 0}}, {{9, 2, 5, 8}, {127, 127, 127, 0}},
            {{8, 7, 6, 9}, {127, 127, 127, 0}}, {{11, 14, 15, 10}, {127, 127, 127, 0}},
            {{14, 11, 13, 17}, {127, 127, 127, 0}}, {{13, 12, 16, 17}, {127, 127, 127, 0}},
            {{12, 10, 15, 16}, {127, 127, 127, 0}}, {{16, 15, 19, 22}, {127, 127, 127, 0}},
            {{19, 15, 14, 20}, {127, 127, 127, 0}}, {{22, 21, 17, 16}, {127, 127, 127, 0}},
            {{17, 21, 20, 14}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 3677}, 0, {0, 3657, 838}, 0},
    },
    /* node 34: type 4, parent 33, next sibling 35, first child 39, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1530, -6968, -1635, 0}, {1323, 668, 1635, 0}, {-1730, -6968, -160, 0}, {-103, -6968, -1635, 0}, {-103, -6968, 1635, 0}, {-1730, 668, -160, 0}} },
        .vertices = {
            {-103, -399, -1635, 0}, {-103, 668, 0, 0}, {-1222, -6968, 0, 0}, {-1530, -399, 0, 0},
            {-103, -6968, 1364, 0}, {-103, -399, 1635, 0}, {1015, -6968, 0, 0}, {1323, -399, 0, 0},
            {-103, -6968, -1364, 0},
        },
        .tris = {
            {{0, 1, 0, 7}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 1, 3, 0}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 2, 3, 5}, {127, 127, 127, 0}}, {{4, 5, 7, 6}, {127, 127, 127, 0}},
            {{8, 0, 3, 2}, {127, 127, 127, 0}}, {{8, 6, 7, 0}, {127, 127, 127, 0}},
            {{2, 4, 6, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4563}, 0, {-4395, 2988, -1589}, 0},
    },
    /* node 35: type 4, parent 33, next sibling 36, first child 37, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1530, -6968, -1635, 0}, {1323, 668, 1635, 0}, {-1730, -6968, 160, 0}, {-103, -6968, -1635, 0}, {-103, -6968, 1635, 0}, {-1730, 668, 160, 0}} },
        .vertices = {
            {-103, -399, 1635, 0}, {-103, 668, 0, 0}, {-1222, -6968, 0, 0}, {-1530, -399, 0, 0},
            {-103, -6968, -1364, 0}, {-103, -399, -1635, 0}, {1015, -6968, 0, 0},
            {1323, -399, 0, 0}, {-103, -6968, 1364, 0},
        },
        .tris = {
            {{0, 7, 0, 1}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 1}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 5, 3, 2}, {127, 127, 127, 0}}, {{4, 6, 7, 5}, {127, 127, 127, 0}},
            {{8, 2, 3, 0}, {127, 127, 127, 0}}, {{8, 0, 7, 6}, {127, 127, 127, 0}},
            {{2, 8, 6, 4}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4563}, 0, {4395, 2988, -1589}, 0},
    },
    /* node 36: type 4, parent 33, next sibling -1, first child -1, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 29, .tri_count = 30, .quad_count = 12,
            .bbox = {{-2842, -668, -2510, 0}, {2842, 9817, 5555, 0}, {-3671, -668, -1726, 0}, {1404, -668, -3542, 0}, {-823, -668, 6233, 0}, {-3671, 9817, -1726, 0}} },
        .vertices = {
            {-1578, 2209, 568, 0}, {-2165, 8886, -844, 0}, {1578, 2209, 568, 0},
            {2165, 8886, -844, 0}, {0, 9818, 623, 0}, {0, 1615, 1487, 0}, {-2842, 5532, 477, 0},
            {2842, 5532, 477, 0}, {0, 8973, -1683, 0}, {1236, 8355, 2768, 0}, {1069, 5084, 3377, 0},
            {-1236, 8355, 2768, 0}, {-1069, 5084, 3377, 0}, {-890, 2726, -760, 0},
            {-1479, 6031, -2511, 0}, {1479, 6031, -2511, 0}, {890, 2726, -760, 0},
            {-814, 486, -1012, 0}, {814, 486, -1012, 0}, {0, -28, 1481, 0}, {1628, 223, 492, 0},
            {-1628, 223, 492, 0}, {0, -668, -17, 0}, {789, 2368, 2910, 0}, {-789, 2368, 2910, 0},
            {1065, 1723, 4807, 0}, {1071, 3988, 5555, 0}, {-1066, 3988, 5555, 0},
            {-1024, 1723, 4807, 0},
        },
        .tris = {
            {{0, 6, 1, 11}, {127, 127, 127, 0}}, {{0, 15, 3, 8}, {127, 127, 127, 0}},
            {{0, 15, 7, 3}, {127, 127, 127, 0}}, {{0, 9, 11, 4}, {127, 127, 127, 0}},
            {{0, 2, 7, 15}, {127, 127, 127, 0}}, {{0, 4, 1, 8}, {127, 127, 127, 0}},
            {{0, 11, 1, 4}, {127, 127, 127, 0}}, {{0, 1, 6, 14}, {127, 127, 127, 0}},
            {{0, 0, 24, 5}, {127, 127, 127, 0}}, {{0, 5, 24, 23}, {127, 127, 127, 0}},
            {{0, 8, 3, 4}, {127, 127, 127, 0}}, {{0, 10, 7, 2}, {127, 127, 127, 0}},
            {{0, 14, 6, 0}, {127, 127, 127, 0}}, {{0, 0, 6, 12}, {127, 127, 127, 0}},
            {{0, 4, 3, 9}, {127, 127, 127, 0}}, {{0, 9, 3, 7}, {127, 127, 127, 0}},
            {{0, 12, 24, 0}, {127, 127, 127, 0}}, {{0, 8, 14, 15}, {127, 127, 127, 0}},
            {{0, 8, 1, 14}, {127, 127, 127, 0}}, {{0, 22, 21, 19}, {127, 127, 127, 0}},
            {{0, 22, 20, 18}, {127, 127, 127, 0}}, {{0, 19, 20, 22}, {127, 127, 127, 0}},
            {{0, 17, 21, 22}, {127, 127, 127, 0}}, {{0, 18, 17, 22}, {127, 127, 127, 0}},
            {{0, 10, 2, 23}, {127, 127, 127, 0}}, {{0, 23, 2, 5}, {127, 127, 127, 0}},
            {{0, 7, 10, 9}, {127, 127, 127, 0}}, {{0, 11, 12, 6}, {127, 127, 127, 0}},
            {{0, 15, 16, 2}, {127, 127, 127, 0}}, {{0, 0, 13, 14}, {127, 127, 127, 0}},
        },
        .quads = {
            {{12, 11, 9, 10}, {127, 127, 127, 0}}, {{13, 16, 15, 14}, {127, 127, 127, 0}},
            {{25, 28, 27, 26}, {127, 127, 127, 0}}, {{17, 18, 16, 13}, {127, 127, 127, 0}},
            {{5, 2, 20, 19}, {127, 127, 127, 0}}, {{5, 19, 21, 0}, {127, 127, 127, 0}},
            {{2, 16, 18, 20}, {127, 127, 127, 0}}, {{0, 21, 17, 13}, {127, 127, 127, 0}},
            {{25, 26, 10, 23}, {127, 127, 127, 0}}, {{28, 24, 12, 27}, {127, 127, 127, 0}},
            {{24, 28, 25, 23}, {127, 127, 127, 0}}, {{27, 12, 10, 26}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4563}, 0, {0, 3317, -1544}, 0},
    },
    /* node 37: type 4, parent 35, next sibling -1, first child 38, next root -1 */
    .node37 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1208, -8768, -1776, 0}, {1840, 181, 1776, 0}, {-1440, -8768, 260, 0}, {316, -8768, -1776, 0}, {316, -8768, 1776, 0}, {-1440, 181, 260, 0}} },
        .vertices = {
            {316, -7305, -1776, 0}, {316, -8768, 0, 0}, {-802, 181, 0, 0}, {-1208, -7305, 0, 0},
            {316, 181, 1364, 0}, {316, -7305, 1776, 0}, {1435, 181, 0, 0}, {1841, -7305, 0, 0},
            {316, 181, -1364, 0},
        },
        .tris = {
            {{0, 7, 0, 1}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 1}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 5, 3, 2}, {127, 127, 127, 0}}, {{4, 6, 7, 5}, {127, 127, 127, 0}},
            {{8, 2, 3, 0}, {127, 127, 127, 0}}, {{8, 0, 7, 6}, {127, 127, 127, 0}},
            {{2, 8, 6, 4}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-420, -5568, 0}, 0},
    },
    /* node 38: type 4, parent 37, next sibling -1, first child -1, next root -1 */
    .node38 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-464, -6402, -1634, 0}, {765, 1527, 1634, 0}, {-464, -6402, 1634, 0}, {-464, -6402, -1634, 0}, {765, -6402, 1634, 0}, {-464, 1527, 1634, 0}} },
        .vertices = {
            {116, -6402, 0, 0}, {144, 1527, 0, 0}, {-465, -5287, 1574, 0}, {-465, -706, 1634, 0},
            {-465, -5287, -1574, 0}, {-465, -706, -1634, 0}, {744, -5287, 0, 0}, {765, -706, 0, 0},
        },
        .tris = {
            {{0, 7, 3, 1}, {127, 127, 127, 0}}, {{0, 2, 6, 0}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 2, 0, 4}, {127, 127, 127, 0}}, {{0, 5, 1, 3}, {127, 127, 127, 0}},
        },
        .quads = {
            {{6, 2, 3, 7}, {127, 127, 127, 0}}, {{6, 7, 5, 4}, {127, 127, 127, 0}},
            {{4, 5, 3, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {5235, 4096, 4096}, 0, {136, -7725, 0}, 0},
    },
    /* node 39: type 4, parent 34, next sibling -1, first child 40, next root -1 */
    .node39 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1208, -8768, -1776, 0}, {1840, 181, 1776, 0}, {-1440, -8768, 260, 0}, {316, -8768, -1776, 0}, {316, -8768, 1776, 0}, {-1440, 181, 260, 0}} },
        .vertices = {
            {316, -7305, 1776, 0}, {316, -8768, 0, 0}, {-802, 181, 0, 0}, {-1208, -7305, 0, 0},
            {316, 181, -1364, 0}, {316, -7305, -1776, 0}, {1435, 181, 0, 0}, {1841, -7305, 0, 0},
            {316, 181, 1364, 0},
        },
        .tris = {
            {{0, 1, 0, 7}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 1, 3, 0}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 2, 3, 5}, {127, 127, 127, 0}}, {{4, 5, 7, 6}, {127, 127, 127, 0}},
            {{8, 0, 3, 2}, {127, 127, 127, 0}}, {{8, 6, 7, 0}, {127, 127, 127, 0}},
            {{2, 4, 6, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-420, -5568, 0}, 0},
    },
    /* node 40: type 4, parent 39, next sibling -1, first child -1, next root -1 */
    .node40 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-464, -6402, -1634, 0}, {765, 1527, 1634, 0}, {-464, -6402, -1634, 0}, {765, -6402, -1634, 0}, {-464, -6402, 1634, 0}, {-464, 1527, -1634, 0}} },
        .vertices = {
            {116, -6402, 0, 0}, {144, 1527, 0, 0}, {-465, -5287, -1574, 0}, {-465, -706, -1634, 0},
            {-465, -5287, 1574, 0}, {-465, -706, 1634, 0}, {744, -5287, 0, 0}, {765, -706, 0, 0},
        },
        .tris = {
            {{0, 1, 3, 7}, {127, 127, 127, 0}}, {{0, 0, 6, 2}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 4, 0, 2}, {127, 127, 127, 0}}, {{0, 3, 1, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{6, 7, 3, 2}, {127, 127, 127, 0}}, {{6, 4, 5, 7}, {127, 127, 127, 0}},
            {{4, 2, 3, 5}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {5235, 4096, 4096}, 0, {136, -7725, 0}, 0},
    },
};
