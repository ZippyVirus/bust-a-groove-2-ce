/* Gas-O alternate model: BAG1 PLAYER4/P_GAS_A4.DFS child 0 in the BAG2 layout. */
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
} GasoAltModelNode00;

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
} GasoAltModelNode01;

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
} GasoAltModelNode02;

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
} GasoAltModelNode03;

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
} GasoAltModelNode04;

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
} GasoAltModelNode05;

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
} GasoAltModelNode06;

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
} GasoAltModelNode07;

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
} GasoAltModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[40];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group6;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group7;  /* B group */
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
} GasoAltModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[40];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group6;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group7;  /* B group */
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
} GasoAltModelNode10;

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
} GasoAltModelNode11;

/* node 12: type 0, parent 8, next sibling -1, first child -1, next root -1 */
typedef Bag2Node0 GasoAltModelNode12;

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
} GasoAltModelNode13;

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
} GasoAltModelNode14;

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
} GasoAltModelNode15;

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
} GasoAltModelNode16;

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
} GasoAltModelNode17;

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
} GasoAltModelNode18;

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
} GasoAltModelNode19;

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
} GasoAltModelNode20;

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
} GasoAltModelNode21;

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
} GasoAltModelNode22;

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
} GasoAltModelNode23;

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
} GasoAltModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;  /* B group */
    u32 copy_out[4];
    Bag2Prim07 prims07[13];
    Bag2NodeTransform transform;
} GasoAltModelNode25;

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
} GasoAltModelNode26;

/* node 27: type 4, parent -1, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[13];
    Bag2FlatPrim tris[14];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} GasoAltModelNode27;

/* node 28: type 4, parent 27, next sibling 29, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} GasoAltModelNode28;

/* node 29: type 4, parent 27, next sibling 30, first child 32, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoAltModelNode29;

/* node 30: type 4, parent 27, next sibling -1, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoAltModelNode30;

/* node 31: type 4, parent 30, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[16];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} GasoAltModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[16];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} GasoAltModelNode32;

/* node 33: type 4, parent 28, next sibling -1, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[15];
    Bag2NodeTransform transform;
} GasoAltModelNode33;

/* node 34: type 4, parent 33, next sibling 35, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoAltModelNode34;

/* node 35: type 4, parent 33, next sibling 36, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoAltModelNode35;

/* node 36: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[29];
    Bag2FlatPrim tris[30];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} GasoAltModelNode36;

/* node 37: type 4, parent 35, next sibling -1, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoAltModelNode37;

/* node 38: type 4, parent 37, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} GasoAltModelNode38;

/* node 39: type 4, parent 34, next sibling -1, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} GasoAltModelNode39;

/* node 40: type 4, parent 39, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} GasoAltModelNode40;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[41];
    GasoAltModelNode00 node00;
    GasoAltModelNode01 node01;
    GasoAltModelNode02 node02;
    GasoAltModelNode03 node03;
    GasoAltModelNode04 node04;
    GasoAltModelNode05 node05;
    GasoAltModelNode06 node06;
    GasoAltModelNode07 node07;
    GasoAltModelNode08 node08;
    GasoAltModelNode09 node09;
    GasoAltModelNode10 node10;
    GasoAltModelNode11 node11;
    GasoAltModelNode12 node12;
    GasoAltModelNode13 node13;
    GasoAltModelNode14 node14;
    GasoAltModelNode15 node15;
    GasoAltModelNode16 node16;
    GasoAltModelNode17 node17;
    GasoAltModelNode18 node18;
    GasoAltModelNode19 node19;
    GasoAltModelNode20 node20;
    GasoAltModelNode21 node21;
    GasoAltModelNode22 node22;
    GasoAltModelNode23 node23;
    GasoAltModelNode24 node24;
    GasoAltModelNode25 node25;
    GasoAltModelNode26 node26;
    GasoAltModelNode27 node27;
    GasoAltModelNode28 node28;
    GasoAltModelNode29 node29;
    GasoAltModelNode30 node30;
    GasoAltModelNode31 node31;
    GasoAltModelNode32 node32;
    GasoAltModelNode33 node33;
    GasoAltModelNode34 node34;
    GasoAltModelNode35 node35;
    GasoAltModelNode36 node36;
    GasoAltModelNode37 node37;
    GasoAltModelNode38 node38;
    GasoAltModelNode39 node39;
    GasoAltModelNode40 node40;
} GasoAltModel;
_Static_assert(sizeof(GasoAltModel) == 63904, "GasoAltModel: model block size");

const GasoAltModel gaso_alt_model = {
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
        .group0 = { {{12, 25, 12, 0}, 26}, {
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
        .group1 = { {{12, 25, 12, 0}, 21}, {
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
        .group3 = { {{102, 89, 89, 0}, 2}, {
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
            .vertex_count = 40, .normal_base = 449, .group_count_a = 6, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 17,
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
        .group1 = { {{102, 89, 89, 0}, 13}, {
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
        .group5 = { {{12, 25, 12, 0}, 6}, {
            {695, 2923, 2784, 0}, {749, 3953, -768, 0}, {3838, -1413, 228, 0},
            {1689, -274, -3722, 0}, {1721, 2629, -2628, 0}, {2074, -1077, 3364, 0},
        } },
        .group6 = { {{127, 127, 127, 3}, 16}, {
            {-3717, 5017, 3920, 0}, {2151, -3851, 5908, 0}, {1842, -4504, 5539, 0},
            {6668, 2052, 2386, 0}, {-6532, -2630, -2185, 0}, {-2048, 6971, -1254, 0},
            {1996, -6969, 1343, 0}, {7268, 1074, -617, 0}, {-7207, -1379, 721, 0},
            {-1281, 6020, -4058, 0}, {1503, -6027, 3971, 0}, {6749, -973, -2804, 0},
            {-6729, 998, 2844, 0}, {-1527, 4497, -5639, 0}, {6925, 1347, -2142, 0},
            {-387, 5944, -4345, 0},
        } },
        .group7 = { {{127, 127, 127, 3}, 2}, {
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
            {{50, 22, 23, 51}, {389, 501, 500, 388}},
            {{22, 26, 27, 23}, {501, 505, 504, 500}},
            {{22, 24, 28, 26}, {504, 506, 502, 500}},
            {{30, 31, 27, 26}, {504, 505, 509, 508}},
            {{49, 51, 23, 21}, {499, 501, 389, 387}},
            {{25, 21, 23, 27}, {505, 501, 499, 503}},
            {{30, 4, 33, 31}, {509, 511, 496, 508}},
            {{28, 25, 29, 7}, {498, 507, 503, 506}},
            {{18, 8, 14, 16}, {477, 476, 473, 478}},
            {{28, 7, 30, 26}, {504, 508, 498, 506}},
            {{52, 49, 21, 24}, {502, 499, 387, 390}},
            {{29, 25, 27, 31}, {509, 505, 503, 507}},
            {{5, 4, 30, 7}, {498, 508, 496, 497}},
            {{7, 29, 32, 5}, {497, 510, 507, 498}},
            {{28, 24, 21, 25}, {503, 499, 502, 506}},
            {{31, 33, 32, 29}, {507, 510, 511, 509}},
            {{52, 24, 22, 50}, {388, 500, 502, 390}},
        },
        .prims08 = {
            {{0, 17, 37, 46}, {347, 489, 347}, {446, 513, 446}, {{93, 124}, {100, 100}, {78, 108}}, 0x00, 5},
            {{0, 46, 56, 17}, {347, 349, 347}, {446, 448, 446}, {{78, 108}, {83, 130}, {93, 124}}, 0x00, 5},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 40, .normal_base = 514, .group_count_a = 6, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 17,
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
        .group1 = { {{102, 89, 89, 0}, 13}, {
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
        .group5 = { {{12, 25, 12, 0}, 6}, {
            {695, 2923, -2784, 0}, {749, 3953, 768, 0}, {3838, -1413, -228, 0},
            {1689, -274, 3722, 0}, {1721, 2629, 2628, 0}, {2074, -1077, -3364, 0},
        } },
        .group6 = { {{127, 127, 127, 3}, 16}, {
            {-3717, 5017, -3920, 0}, {2151, -3851, -5908, 0}, {1842, -4504, -5539, 0},
            {6668, 2052, -2386, 0}, {-6532, -2630, 2185, 0}, {-2048, 6971, 1254, 0},
            {1996, -6969, -1343, 0}, {7268, 1074, 617, 0}, {-7207, -1379, -721, 0},
            {-1281, 6020, 4058, 0}, {1503, -6027, -3971, 0}, {6749, -973, 2804, 0},
            {-6729, 998, -2844, 0}, {-1527, 4497, 5639, 0}, {6925, 1347, 2142, 0},
            {-387, 5944, 4345, 0},
        } },
        .group7 = { {{127, 127, 127, 3}, 2}, {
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
            {{0, 10, 17, 37}, 548, {0, 0}, {{114, 34}, {113, 34}, {111, 32}}, 0x00, 1},
        },
        .prims03 = {
            {{45, 56, 39, 43}, 549, {{114, 36}, {114, 35}, {113, 35}, {114, 36}}, 0x00, 1},
            {{10, 39, 56, 17}, 550, {{113, 34}, {113, 35}, {114, 35}, {114, 34}}, 0x00, 1},
        },
        .prims04 = {
            {{0, 18, 15, 0}, {525, 524, 514}, {0, 0}, {{141, 36}, {136, 40}, {136, 22}}, 0x00, 1},
            {{0, 43, 15, 35}, {345, 524, 530}, {0, 0}, {{121, 40}, {135, 41}, {129, 56}}, 0x00, 1},
            {{0, 10, 0, 15}, {521, 514, 524}, {0, 0}, {{124, 29}, {136, 22}, {136, 40}}, 0x00, 1},
            {{0, 36, 40, 3}, {531, 351, 516}, {0, 0}, {{138, 28}, {141, 28}, {140, 24}}, 0x00, 1},
            {{0, 9, 19, 32}, {520, 526, 528}, {0, 0}, {{141, 14}, {138, 19}, {137, 14}}, 0x00, 1},
            {{0, 41, 42, 8}, {85, 91, 551}, {0, 0}, {{150, 59}, {139, 60}, {139, 50}}, 0x00, 1},
            {{0, 11, 44, 35}, {522, 90, 530}, {0, 0}, {{144, 50}, {143, 63}, {129, 56}}, 0x00, 1},
            {{0, 5, 9, 32}, {518, 520, 528}, {0, 0}, {{137, 13}, {142, 13}, {137, 14}}, 0x00, 1},
            {{0, 53, 3, 40}, {352, 516, 351}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 37, 13, 4}, {532, 523, 517}, {0, 0}, {{129, 13}, {134, 10}, {133, 12}}, 0x00, 1},
            {{0, 8, 42, 11}, {551, 91, 552}, {0, 0}, {{150, 59}, {139, 60}, {139, 50}}, 0x00, 1},
            {{0, 54, 35, 55}, {346, 530, 78}, {0, 0}, {{111, 57}, {129, 56}, {127, 66}}, 0x00, 1},
            {{0, 11, 35, 15}, {522, 530, 524}, {0, 0}, {{144, 50}, {129, 56}, {135, 41}}, 0x00, 1},
            {{0, 4, 13, 5}, {517, 523, 518}, {0, 0}, {{133, 12}, {134, 10}, {137, 13}}, 0x00, 1},
            {{0, 40, 36, 13}, {351, 531, 523}, {0, 0}, {{138, 28}, {141, 28}, {140, 24}}, 0x00, 1},
            {{0, 13, 9, 5}, {523, 520, 518}, {0, 0}, {{134, 10}, {142, 13}, {137, 13}}, 0x00, 1},
            {{0, 18, 0, 19}, {525, 514, 526}, {0, 0}, {{141, 36}, {136, 22}, {138, 19}}, 0x00, 1},
            {{0, 33, 37, 4}, {529, 532, 517}, {0, 0}, {{134, 13}, {129, 13}, {133, 12}}, 0x00, 1},
            {{0, 41, 20, 48}, {85, 527, 87}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 42, 44, 11}, {91, 90, 552}, {0, 0}, {{150, 59}, {139, 60}, {139, 50}}, 0x00, 1},
            {{0, 53, 20, 6}, {352, 527, 519}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 44, 55, 35}, {90, 78, 530}, {0, 0}, {{143, 63}, {127, 66}, {129, 56}}, 0x00, 1},
            {{0, 43, 35, 54}, {345, 530, 346}, {0, 0}, {{121, 40}, {129, 56}, {111, 57}}, 0x00, 1},
            {{0, 48, 20, 53}, {87, 527, 352}, {0, 0}, {{111, 30}, {121, 22}, {116, 14}}, 0x00, 1},
            {{0, 11, 18, 8}, {552, 553, 551}, {0, 0}, {{139, 50}, {143, 39}, {151, 45}}, 0x00, 1},
            {{0, 11, 15, 18}, {522, 524, 525}, {0, 0}, {{142, 50}, {135, 41}, {141, 36}}, 0x00, 1},
            {{0, 54, 55, 47}, {346, 78, 80}, {0, 0}, {{111, 57}, {127, 66}, {113, 67}}, 0x00, 1},
            {{0, 13, 36, 38}, {523, 531, 533}, {0, 0}, {{138, 28}, {141, 28}, {140, 24}}, 0x00, 1},
            {{0, 38, 9, 13}, {533, 520, 523}, {0, 0}, {{141, 17}, {142, 13}, {134, 10}}, 0x00, 1},
            {{0, 10, 15, 43}, {521, 524, 345}, {0, 0}, {{124, 29}, {135, 41}, {121, 40}}, 0x00, 1},
            {{0, 43, 39, 10}, {345, 534, 521}, {0, 0}, {{121, 40}, {117, 33}, {124, 29}}, 0x00, 1},
        },
        .prims05 = {
            {{33, 0, 10, 37}, {532, 521, 514, 529}, {{129, 13}, {124, 29}, {136, 22}, {134, 14}}, 0x00, 1, {0, 0}},
            {{19, 0, 33, 32}, {528, 529, 514, 526}, {{137, 14}, {134, 14}, {136, 22}, {138, 19}}, 0x00, 1, {0, 0}},
            {{3, 53, 6, 2}, {515, 519, 352, 516}, {{138, 30}, {140, 29}, {139, 27}, {137, 28}}, 0x00, 1, {0, 0}},
            {{38, 36, 3, 2}, {515, 516, 531, 533}, {{139, 27}, {137, 28}, {138, 30}, {140, 29}}, 0x00, 1, {0, 0}},
        },
        .prims06 = {
            {{0, 1, 2, 34}, {535, 536, 546}, {0, 0}},
            {{0, 41, 12, 20}, {95, 540, 545}, {0, 0}},
            {{0, 34, 2, 6}, {546, 536, 537}, {0, 0}},
            {{0, 8, 14, 12}, {538, 541, 540}, {0, 0}},
            {{0, 8, 12, 41}, {538, 540, 95}, {0, 0}},
            {{0, 19, 16, 18}, {544, 542, 543}, {0, 0}},
            {{0, 6, 20, 12}, {537, 545, 540}, {0, 0}},
            {{0, 6, 12, 34}, {537, 540, 546}, {0, 0}},
            {{0, 38, 1, 9}, {547, 535, 539}, {0, 0}},
            {{0, 14, 34, 12}, {541, 546, 540}, {0, 0}},
            {{0, 2, 1, 38}, {536, 535, 547}, {0, 0}},
        },
        .prims07 = {
            {{50, 51, 23, 22}, {567, 568, 424, 423}},
            {{22, 23, 27, 26}, {571, 572, 568, 567}},
            {{22, 26, 28, 24}, {569, 573, 571, 567}},
            {{30, 26, 27, 31}, {576, 572, 571, 575}},
            {{49, 21, 23, 51}, {424, 568, 566, 422}},
            {{25, 27, 23, 21}, {566, 568, 572, 570}},
            {{30, 31, 33, 4}, {563, 578, 576, 575}},
            {{28, 7, 29, 25}, {570, 574, 565, 573}},
            {{18, 16, 14, 8}, {538, 541, 542, 543}},
            {{28, 26, 30, 7}, {565, 575, 571, 573}},
            {{52, 24, 21, 49}, {422, 566, 569, 425}},
            {{29, 31, 27, 25}, {570, 572, 576, 574}},
            {{5, 7, 30, 4}, {563, 575, 565, 564}},
            {{7, 5, 32, 29}, {574, 577, 564, 565}},
            {{28, 25, 21, 24}, {569, 566, 570, 573}},
            {{31, 29, 32, 33}, {578, 577, 574, 576}},
            {{52, 50, 22, 24}, {569, 567, 423, 425}},
        },
        .prims08 = {
            {{0, 46, 37, 17}, {347, 556, 347}, {446, 580, 446}, {{78, 108}, {100, 100}, {93, 124}}, 0x00, 5},
            {{0, 17, 56, 46}, {347, 349, 347}, {446, 448, 446}, {{93, 124}, {83, 130}, {78, 108}}, 0x00, 5},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 11: type 1, parent 8, next sibling 12, first child 13, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 581, .group_count_a = 1, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 8,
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
            {{0, 1, 31, 9}, {589, 580, 597}, {0, 0}},
            {{0, 10, 35, 17}, {598, 579, 605}, {0, 0}},
            {{0, 12, 24, 28}, {600, 612, 616}, {0, 0}},
            {{0, 13, 2, 27}, {601, 590, 615}, {0, 0}},
            {{0, 3, 6, 12}, {591, 594, 600}, {0, 0}},
            {{0, 20, 19, 13}, {608, 607, 601}, {0, 0}},
            {{0, 19, 2, 13}, {607, 590, 601}, {0, 0}},
            {{0, 26, 36, 23}, {614, 512, 611}, {0, 0}},
            {{0, 23, 11, 26}, {611, 599, 614}, {0, 0}},
            {{0, 36, 33, 0}, {512, 444, 588}, {0, 0}},
            {{0, 6, 24, 12}, {594, 612, 600}, {0, 0}},
            {{0, 1, 17, 35}, {589, 605, 579}, {0, 0}},
            {{0, 17, 25, 10}, {605, 613, 598}, {0, 0}},
            {{0, 7, 14, 5}, {595, 602, 593}, {0, 0}},
            {{0, 35, 31, 1}, {579, 580, 589}, {0, 0}},
            {{0, 16, 2, 19}, {604, 590, 607}, {0, 0}},
            {{0, 6, 11, 25}, {594, 599, 613}, {0, 0}},
            {{0, 27, 21, 13}, {615, 609, 601}, {0, 0}},
            {{0, 6, 25, 17}, {594, 613, 605}, {0, 0}},
            {{0, 15, 29, 36}, {603, 513, 512}, {0, 0}},
            {{0, 24, 6, 17}, {612, 594, 605}, {0, 0}},
            {{0, 36, 26, 15}, {512, 614, 603}, {0, 0}},
            {{0, 16, 15, 27}, {604, 603, 615}, {0, 0}},
            {{0, 19, 1, 16}, {607, 589, 604}, {0, 0}},
            {{0, 9, 31, 32}, {597, 580, 446}, {0, 0}},
            {{0, 5, 14, 6}, {593, 602, 594}, {0, 0}},
            {{0, 16, 1, 9}, {604, 589, 597}, {0, 0}},
            {{0, 5, 6, 3}, {593, 594, 591}, {0, 0}},
            {{0, 27, 2, 16}, {615, 590, 604}, {0, 0}},
            {{0, 15, 16, 9}, {603, 604, 597}, {0, 0}},
            {{0, 11, 8, 25}, {599, 596, 613}, {0, 0}},
            {{0, 10, 22, 35}, {598, 610, 579}, {0, 0}},
            {{0, 26, 11, 6}, {614, 599, 594}, {0, 0}},
            {{0, 34, 29, 9}, {446, 513, 597}, {0, 0}},
            {{0, 9, 29, 15}, {597, 513, 603}, {0, 0}},
            {{0, 23, 0, 4}, {611, 588, 592}, {0, 0}},
            {{0, 18, 22, 10}, {606, 610, 598}, {0, 0}},
            {{0, 32, 34, 9}, {446, 446, 597}, {0, 0}},
            {{0, 36, 0, 23}, {512, 588, 611}, {0, 0}},
            {{0, 14, 26, 6}, {602, 614, 594}, {0, 0}},
            {{0, 22, 30, 35}, {610, 445, 579}, {0, 0}},
            {{0, 8, 4, 18}, {596, 592, 606}, {0, 0}},
        },
        .prims07 = {
            {{19, 24, 17, 1}, {589, 605, 612, 607}},
            {{4, 8, 11, 23}, {611, 599, 596, 592}},
            {{18, 10, 25, 8}, {596, 613, 598, 606}},
            {{21, 27, 14, 7}, {595, 602, 615, 609}},
            {{27, 15, 26, 14}, {602, 614, 603, 615}},
            {{18, 4, 0, 22}, {610, 588, 592, 606}},
            {{20, 28, 24, 19}, {607, 612, 616, 608}},
            {{30, 22, 0, 33}, {444, 588, 610, 445}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3805, -1774}, 0},
    },
    /* node 12: type 0, parent 8, next sibling -1, first child -1, next root -1 */
    .node12 = {0, {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-1988, -6473, -5851}, 0}},
    /* node 13: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 165, .normal_base = 620, .group_count_a = 4, .group_count_b = 3, .copy_out_count = 0, .copy_in_count = 8,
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
        .group0 = { {{47, 180, 34, 0}, 32}, {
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
            {{36, 34, 12, 13}, {738, 737, 741, 743}, {{186, 252}, {168, 250}, {171, 200}, {187, 200}}, 0x00, 8, {0, 0}},
            {{15, 36, 13, 14}, {739, 738, 743, 740}, {{197, 235}, {186, 252}, {187, 200}, {197, 215}}, 0x00, 8, {0, 0}},
            {{11, 12, 34, 35}, {742, 741, 737, 736}, {{161, 213}, {171, 200}, {168, 250}, {160, 233}}, 0x00, 8, {0, 0}},
            {{162, 20, 19, 161}, {752, 752, 752, 752}, {{99, 224}, {149, 245}, {158, 224}, {107, 203}}, 0x00, 9, {0, 0}},
            {{143, 18, 161, 19}, {752, 752, 752, 752}, {{149, 245}, {99, 224}, {107, 245}, {128, 253}}, 0x00, 9, {0, 0}},
            {{151, 21, 20, 162}, {752, 752, 752, 752}, {{107, 203}, {158, 224}, {149, 203}, {128, 195}}, 0x00, 9, {0, 0}},
            {{88, 68, 67, 86}, {749, 745, 746, 751}, {{171, 200}, {168, 250}, {186, 252}, {187, 200}}, 0x00, 8, {0, 0}},
            {{66, 87, 86, 67}, {745, 749, 750, 744}, {{168, 250}, {171, 200}, {161, 213}, {160, 233}}, 0x00, 8, {0, 0}},
            {{70, 69, 68, 88}, {751, 746, 747, 748}, {{187, 200}, {186, 252}, {197, 235}, {197, 215}}, 0x00, 8, {0, 0}},
        },
        .prims06 = {
            {{0, 30, 32, 38}, {668, 670, 673}, {0, 0}},
            {{0, 78, 57, 81}, {691, 679, 692}, {0, 0}},
            {{0, 158, 105, 84}, {848, 827, 825}, {0, 0}},
            {{0, 40, 38, 39}, {625, 623, 624}, {0, 0}},
            {{0, 77, 145, 155}, {821, 843, 847}, {0, 0}},
            {{0, 162, 9, 148}, {805, 755, 801}, {0, 0}},
            {{0, 162, 161, 9}, {805, 804, 755}, {0, 0}},
            {{0, 106, 110, 107}, {828, 831, 829}, {0, 0}},
            {{0, 46, 108, 98}, {678, 702, 701}, {0, 0}},
            {{0, 124, 107, 110}, {838, 829, 831}, {0, 0}},
            {{0, 161, 18, 74}, {804, 762, 785}, {0, 0}},
            {{0, 74, 18, 56}, {785, 762, 776}, {0, 0}},
            {{0, 28, 146, 82}, {667, 728, 693}, {0, 0}},
            {{0, 157, 4, 152}, {733, 654, 730}, {0, 0}},
            {{0, 119, 130, 133}, {710, 719, 722}, {0, 0}},
            {{0, 18, 143, 56}, {762, 799, 776}, {0, 0}},
            {{0, 104, 83, 167}, {826, 824, 617}, {0, 0}},
            {{0, 44, 40, 47}, {628, 625, 631}, {0, 0}},
            {{0, 80, 145, 30}, {823, 843, 814}, {0, 0}},
            {{0, 157, 82, 146}, {733, 693, 728}, {0, 0}},
            {{0, 95, 97, 93}, {699, 700, 698}, {0, 0}},
            {{0, 148, 151, 162}, {801, 802, 805}, {0, 0}},
            {{0, 21, 151, 148}, {765, 802, 801}, {0, 0}},
            {{0, 117, 39, 38}, {708, 674, 673}, {0, 0}},
            {{0, 152, 108, 46}, {730, 702, 678}, {0, 0}},
            {{0, 77, 155, 111}, {821, 847, 832}, {0, 0}},
            {{0, 85, 116, 91}, {694, 707, 697}, {0, 0}},
            {{0, 114, 26, 160}, {833, 811, 850}, {0, 0}},
            {{0, 27, 115, 121}, {812, 834, 836}, {0, 0}},
            {{0, 158, 159, 22}, {848, 849, 808}, {0, 0}},
            {{0, 53, 149, 142}, {816, 845, 842}, {0, 0}},
            {{0, 59, 122, 128}, {681, 712, 717}, {0, 0}},
            {{0, 5, 164, 7}, {655, 735, 657}, {0, 0}},
            {{0, 165, 4, 8}, {583, 654, 658}, {0, 0}},
            {{0, 10, 76, 57}, {659, 690, 679}, {0, 0}},
            {{0, 26, 2, 156}, {665, 653, 732}, {0, 0}},
            {{0, 158, 84, 104}, {848, 825, 826}, {0, 0}},
            {{0, 83, 104, 84}, {824, 826, 825}, {0, 0}},
            {{0, 84, 79, 83}, {825, 822, 824}, {0, 0}},
            {{0, 155, 80, 137}, {847, 823, 840}, {0, 0}},
            {{0, 64, 20, 21}, {777, 764, 765}, {0, 0}},
            {{0, 3, 19, 20}, {754, 763, 764}, {0, 0}},
            {{0, 142, 54, 111}, {842, 817, 832}, {0, 0}},
            {{0, 54, 142, 149}, {817, 842, 845}, {0, 0}},
            {{0, 106, 155, 137}, {828, 847, 840}, {0, 0}},
            {{0, 63, 59, 166}, {685, 681, 587}, {0, 0}},
            {{0, 45, 41, 16}, {677, 675, 660}, {0, 0}},
            {{0, 127, 119, 135}, {716, 710, 724}, {0, 0}},
            {{0, 72, 60, 71}, {688, 682, 687}, {0, 0}},
            {{0, 82, 120, 28}, {693, 711, 667}, {0, 0}},
            {{0, 109, 167, 171}, {830, 617, 619}, {0, 0}},
            {{0, 167, 109, 104}, {617, 830, 826}, {0, 0}},
            {{0, 158, 104, 109}, {848, 826, 830}, {0, 0}},
            {{0, 116, 85, 141}, {707, 694, 727}, {0, 0}},
            {{0, 72, 98, 61}, {688, 701, 683}, {0, 0}},
            {{0, 135, 122, 134}, {724, 712, 723}, {0, 0}},
            {{0, 26, 147, 2}, {665, 729, 653}, {0, 0}},
            {{0, 122, 125, 134}, {712, 714, 723}, {0, 0}},
            {{0, 106, 137, 138}, {828, 840, 841}, {0, 0}},
            {{0, 29, 107, 79}, {813, 829, 822}, {0, 0}},
            {{0, 127, 123, 119}, {716, 713, 710}, {0, 0}},
            {{0, 41, 45, 43}, {675, 677, 676}, {0, 0}},
            {{0, 31, 43, 37}, {669, 676, 672}, {0, 0}},
            {{0, 111, 54, 75}, {832, 817, 820}, {0, 0}},
            {{0, 155, 145, 80}, {847, 843, 823}, {0, 0}},
            {{0, 16, 5, 17}, {660, 655, 661}, {0, 0}},
            {{0, 117, 31, 39}, {708, 669, 674}, {0, 0}},
            {{0, 78, 31, 117}, {691, 669, 708}, {0, 0}},
            {{0, 91, 90, 92}, {640, 639, 641}, {0, 0}},
            {{0, 109, 159, 158}, {830, 849, 848}, {0, 0}},
            {{0, 171, 165, 8}, {586, 583, 658}, {0, 0}},
            {{0, 6, 46, 17}, {656, 678, 661}, {0, 0}},
            {{0, 120, 81, 57}, {711, 692, 679}, {0, 0}},
            {{0, 65, 23, 116}, {686, 662, 707}, {0, 0}},
            {{0, 81, 154, 164}, {692, 731, 735}, {0, 0}},
            {{0, 22, 105, 158}, {808, 827, 848}, {0, 0}},
            {{0, 146, 58, 157}, {728, 680, 733}, {0, 0}},
            {{0, 4, 170, 152}, {654, 582, 730}, {0, 0}},
            {{0, 108, 128, 98}, {702, 717, 701}, {0, 0}},
            {{0, 128, 61, 98}, {717, 683, 701}, {0, 0}},
            {{0, 141, 85, 131}, {727, 694, 720}, {0, 0}},
            {{0, 93, 112, 131}, {698, 703, 720}, {0, 0}},
            {{0, 55, 172, 83}, {818, 618, 824}, {0, 0}},
            {{0, 112, 60, 62}, {703, 682, 684}, {0, 0}},
            {{0, 112, 113, 133}, {703, 704, 722}, {0, 0}},
            {{0, 75, 77, 111}, {820, 821, 832}, {0, 0}},
            {{0, 62, 113, 112}, {684, 704, 703}, {0, 0}},
            {{0, 159, 142, 22}, {849, 842, 808}, {0, 0}},
            {{0, 120, 160, 28}, {711, 734, 667}, {0, 0}},
            {{0, 2, 147, 8}, {852, 864, 853}, {0, 0}},
            {{0, 30, 23, 24}, {668, 662, 663}, {0, 0}},
            {{0, 130, 140, 65}, {719, 726, 686}, {0, 0}},
            {{0, 69, 139, 132}, {782, 797, 793}, {0, 0}},
            {{0, 71, 93, 97}, {687, 698, 700}, {0, 0}},
            {{0, 169, 166, 59}, {584, 587, 681}, {0, 0}},
            {{0, 89, 95, 85}, {695, 699, 694}, {0, 0}},
            {{0, 138, 110, 106}, {841, 831, 828}, {0, 0}},
            {{0, 63, 166, 172}, {685, 587, 585}, {0, 0}},
            {{0, 63, 118, 129}, {857, 861, 862}, {0, 0}},
            {{0, 79, 84, 29}, {822, 825, 813}, {0, 0}},
            {{0, 84, 105, 29}, {825, 827, 813}, {0, 0}},
            {{0, 124, 121, 107}, {838, 836, 829}, {0, 0}},
            {{0, 99, 92, 96}, {647, 641, 644}, {0, 0}},
            {{0, 129, 118, 115}, {718, 709, 706}, {0, 0}},
            {{0, 116, 23, 90}, {707, 662, 696}, {0, 0}},
            {{0, 111, 22, 142}, {832, 808, 842}, {0, 0}},
            {{0, 91, 116, 90}, {697, 707, 696}, {0, 0}},
            {{0, 117, 32, 10}, {708, 670, 659}, {0, 0}},
            {{0, 91, 89, 85}, {697, 695, 694}, {0, 0}},
            {{0, 33, 32, 30}, {671, 670, 668}, {0, 0}},
            {{0, 46, 6, 152}, {678, 656, 730}, {0, 0}},
            {{0, 164, 154, 7}, {735, 731, 657}, {0, 0}},
            {{0, 0, 31, 78}, {652, 669, 691}, {0, 0}},
            {{0, 128, 169, 59}, {717, 584, 681}, {0, 0}},
            {{0, 0, 164, 41}, {652, 735, 675}, {0, 0}},
            {{0, 4, 165, 170}, {654, 583, 582}, {0, 0}},
            {{0, 25, 73, 14}, {768, 784, 760}, {0, 0}},
            {{0, 107, 29, 106}, {829, 813, 828}, {0, 0}},
            {{0, 133, 130, 141}, {722, 719, 727}, {0, 0}},
            {{0, 161, 74, 9}, {804, 785, 755}, {0, 0}},
            {{0, 135, 134, 127}, {724, 723, 716}, {0, 0}},
            {{0, 148, 64, 21}, {801, 777, 765}, {0, 0}},
            {{0, 64, 3, 20}, {777, 754, 764}, {0, 0}},
            {{0, 56, 143, 19}, {776, 799, 763}, {0, 0}},
            {{0, 150, 159, 109}, {846, 849, 830}, {0, 0}},
            {{0, 56, 19, 3}, {776, 763, 754}, {0, 0}},
            {{0, 172, 167, 83}, {618, 617, 824}, {0, 0}},
            {{0, 31, 37, 39}, {669, 672, 674}, {0, 0}},
            {{0, 38, 32, 117}, {673, 670, 708}, {0, 0}},
            {{0, 90, 23, 30}, {696, 662, 668}, {0, 0}},
            {{0, 30, 38, 90}, {668, 673, 696}, {0, 0}},
            {{0, 124, 110, 132}, {838, 831, 839}, {0, 0}},
            {{0, 25, 54, 149}, {810, 817, 845}, {0, 0}},
            {{0, 27, 123, 115}, {812, 837, 834}, {0, 0}},
            {{0, 53, 26, 114}, {816, 811, 833}, {0, 0}},
            {{0, 27, 132, 139}, {666, 721, 725}, {0, 0}},
            {{0, 160, 120, 57}, {734, 711, 679}, {0, 0}},
            {{0, 73, 25, 114}, {689, 664, 705}, {0, 0}},
            {{0, 132, 27, 124}, {839, 812, 838}, {0, 0}},
            {{0, 149, 114, 25}, {845, 833, 810}, {0, 0}},
            {{0, 130, 119, 123}, {719, 710, 713}, {0, 0}},
            {{0, 126, 129, 115}, {715, 718, 706}, {0, 0}},
            {{0, 123, 27, 130}, {713, 666, 719}, {0, 0}},
            {{0, 57, 114, 160}, {679, 705, 734}, {0, 0}},
            {{0, 121, 124, 27}, {836, 838, 812}, {0, 0}},
            {{0, 114, 149, 53}, {833, 845, 816}, {0, 0}},
            {{0, 83, 79, 55}, {824, 822, 818}, {0, 0}},
            {{0, 109, 171, 150}, {830, 619, 846}, {0, 0}},
        },
        .prims07 = {
            {{38, 40, 92, 90}, {639, 641, 625, 623}},
            {{15, 14, 73, 76}, {787, 784, 760, 761}},
            {{35, 33, 77, 11}, {757, 788, 770, 772}},
            {{101, 102, 50, 49}, {633, 634, 650, 649}},
            {{46, 98, 100, 48}, {632, 648, 646, 630}},
            {{33, 30, 145, 77}, {821, 843, 814, 815}},
            {{94, 42, 50, 102}, {650, 634, 626, 642}},
            {{47, 42, 94, 99}, {647, 642, 626, 631}},
            {{96, 44, 47, 99}, {647, 631, 628, 644}},
            {{51, 103, 101, 49}, {633, 649, 651, 635}},
            {{35, 34, 32, 33}, {770, 769, 771, 772}},
            {{100, 103, 51, 48}, {632, 635, 651, 648}},
            {{40, 44, 96, 92}, {641, 644, 628, 625}},
            {{144, 52, 29, 105}, {858, 855, 856, 858}},
            {{45, 50, 42, 43}, {627, 626, 634, 629}},
            {{117, 10, 57, 78}, {691, 679, 659, 708}},
            {{62, 61, 128, 122}, {712, 717, 683, 684}},
            {{68, 110, 138, 67}, {780, 796, 792, 781}},
            {{1, 153, 148, 9}, {755, 801, 803, 753}},
            {{168, 169, 128, 108}, {702, 717, 584, 581}},
            {{163, 1, 9, 74}, {785, 755, 753, 806}},
            {{22, 111, 1, 163}, {867, 851, 860, 854}},
            {{52, 144, 56, 3}, {754, 776, 800, 774}},
            {{72, 71, 101, 103}, {651, 649, 636, 637}},
            {{1, 111, 155, 153}, {865, 866, 860, 851}},
            {{15, 76, 10, 36}, {773, 756, 787, 761}},
            {{7, 157, 152, 6}, {656, 730, 733, 657}},
            {{116, 141, 130, 65}, {686, 719, 727, 707}},
            {{147, 150, 171, 8}, {807, 619, 846, 844}},
            {{26, 53, 150, 147}, {844, 846, 816, 811}},
            {{131, 85, 95, 93}, {698, 699, 694, 720}},
            {{126, 115, 123, 125}, {714, 713, 706, 715}},
            {{135, 119, 133, 113}, {704, 722, 710, 724}},
            {{144, 105, 22, 163}, {867, 854, 858, 858}},
            {{39, 37, 47, 40}, {625, 631, 622, 624}},
            {{17, 5, 7, 6}, {656, 657, 655, 661}},
            {{8, 4, 156, 2}, {653, 732, 654, 658}},
            {{163, 74, 56, 144}, {800, 776, 785, 806}},
            {{24, 137, 80, 30}, {814, 823, 840, 809}},
            {{136, 64, 148, 153}, {803, 801, 777, 794}},
            {{87, 24, 23, 86}, {789, 766, 767, 790}},
            {{52, 3, 64, 136}, {794, 777, 754, 774}},
            {{29, 52, 136, 106}, {859, 863, 856, 855}},
            {{136, 153, 155, 106}, {859, 866, 865, 863}},
            {{60, 112, 93, 71}, {687, 698, 703, 682}},
            {{88, 86, 23, 65}, {778, 766, 789, 791}},
            {{81, 164, 0, 78}, {691, 652, 735, 692}},
            {{0, 41, 43, 31}, {669, 676, 675, 652}},
            {{5, 16, 41, 164}, {735, 675, 660, 655}},
            {{126, 125, 122, 59}, {681, 712, 714, 715}},
            {{36, 10, 32, 34}, {771, 769, 756, 773}},
            {{13, 12, 75, 54}, {775, 786, 758, 759}},
            {{133, 141, 131, 112}, {703, 720, 727, 722}},
            {{46, 48, 51, 17}, {621, 635, 632, 630}},
            {{82, 154, 81, 120}, {711, 692, 731, 693}},
            {{168, 108, 152, 170}, {582, 730, 702, 581}},
            {{115, 118, 55, 121}, {836, 818, 835, 834}},
            {{150, 53, 142, 159}, {849, 842, 816, 846}},
            {{134, 125, 123, 127}, {716, 713, 714, 723}},
            {{91, 92, 99, 89}, {638, 647, 641, 640}},
            {{55, 79, 107, 121}, {836, 829, 822, 818}},
            {{17, 51, 49, 16}, {620, 633, 635, 621}},
            {{37, 43, 42, 47}, {631, 626, 627, 622}},
            {{156, 4, 157, 58}, {680, 733, 654, 732}},
            {{63, 129, 126, 59}, {681, 715, 718, 685}},
            {{135, 113, 62, 122}, {712, 684, 704, 724}},
            {{118, 63, 172, 55}, {818, 618, 819, 835}},
            {{89, 99, 94, 95}, {643, 642, 647, 638}},
            {{12, 11, 77, 75}, {786, 788, 757, 758}},
            {{67, 138, 137, 66}, {779, 795, 796, 780}},
            {{87, 66, 137, 24}, {767, 795, 779, 790}},
            {{82, 157, 7, 154}, {731, 657, 733, 693}},
            {{72, 61, 62, 60}, {682, 684, 683, 688}},
            {{98, 72, 103, 100}, {648, 651, 637, 646}},
            {{16, 49, 50, 45}, {629, 634, 633, 620}},
            {{146, 28, 160, 58}, {680, 734, 667, 728}},
            {{70, 88, 65, 140}, {798, 778, 791, 783}},
            {{71, 97, 102, 101}, {649, 650, 645, 636}},
            {{97, 95, 94, 102}, {650, 642, 643, 645}},
            {{70, 140, 139, 69}, {782, 797, 798, 783}},
            {{139, 140, 130, 27}, {666, 719, 726, 725}},
            {{73, 114, 57, 76}, {690, 679, 705, 689}},
            {{110, 68, 69, 132}, {793, 782, 781, 792}},
            {{54, 25, 14, 13}, {759, 760, 768, 775}},
            {{156, 58, 160, 26}, {665, 734, 680, 732}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2510, 358}, 0},
    },
    /* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 868, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 6,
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
        .group0 = { {{12, 25, 12, 0}, 20}, {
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
        .group2 = { {{12, 25, 12, 0}, 7}, {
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
            {{0, 2, 25, 3}, {909, 561, 910}, {0, 0}},
            {{0, 0, 10, 21}, {908, 912, 557}, {0, 0}},
            {{0, 18, 6, 22}, {913, 911, 559}, {0, 0}},
            {{0, 2, 3, 20}, {909, 910, 914}, {0, 0}},
            {{0, 3, 21, 10}, {910, 557, 912}, {0, 0}},
            {{0, 25, 24, 3}, {561, 558, 910}, {0, 0}},
            {{0, 25, 2, 26}, {561, 909, 560}, {0, 0}},
            {{0, 0, 23, 22}, {908, 562, 559}, {0, 0}},
            {{0, 20, 3, 10}, {914, 910, 912}, {0, 0}},
            {{0, 3, 24, 21}, {910, 558, 557}, {0, 0}},
            {{0, 21, 23, 0}, {557, 562, 908}, {0, 0}},
        },
        .prims08 = {
            {{0, 11, 8, 14}, {878, 875, 881}, {898, 895, 901}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
            {{0, 0, 22, 19}, {868, 559, 886}, {888, 554, 906}, {{148, 146}, {157, 149}, {152, 155}}, 0x00, 2},
            {{0, 6, 9, 5}, {873, 876, 872}, {893, 896, 892}, {{151, 147}, {151, 161}, {146, 161}}, 0x00, 2},
            {{0, 5, 16, 22}, {872, 883, 559}, {892, 903, 554}, {{152, 166}, {146, 164}, {150, 149}}, 0x00, 2},
            {{0, 22, 26, 18}, {559, 560, 885}, {554, 555, 905}, {{165, 152}, {151, 146}, {154, 142}}, 0x00, 2},
            {{0, 1, 15, 12}, {869, 882, 879}, {889, 902, 899}, {{175, 156}, {165, 161}, {165, 155}}, 0x00, 2},
            {{0, 4, 17, 9}, {871, 884, 876}, {891, 904, 896}, {{156, 153}, {156, 162}, {152, 162}}, 0x00, 2},
            {{0, 19, 8, 11}, {886, 875, 878}, {906, 895, 898}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
            {{0, 7, 16, 5}, {874, 883, 872}, {894, 903, 892}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
            {{0, 19, 11, 0}, {886, 878, 868}, {906, 898, 888}, {{174, 155}, {179, 156}, {181, 147}}, 0x00, 2},
            {{0, 6, 5, 22}, {873, 872, 559}, {893, 892, 554}, {{148, 146}, {152, 162}, {156, 150}}, 0x00, 2},
            {{0, 6, 18, 4}, {873, 885, 871}, {893, 905, 891}, {{154, 146}, {154, 142}, {156, 153}}, 0x00, 2},
            {{0, 22, 16, 19}, {559, 883, 886}, {554, 903, 906}, {{156, 150}, {152, 162}, {151, 155}}, 0x00, 2},
            {{0, 15, 13, 17}, {882, 880, 884}, {902, 900, 904}, {{165, 161}, {166, 169}, {156, 162}}, 0x00, 2},
            {{0, 18, 2, 4}, {885, 870, 871}, {905, 890, 891}, {{154, 142}, {155, 142}, {156, 153}}, 0x00, 2},
            {{0, 6, 4, 9}, {873, 871, 876}, {893, 891, 896}, {{154, 146}, {156, 153}, {152, 162}}, 0x00, 2},
            {{0, 2, 18, 26}, {870, 885, 560}, {890, 905, 555}, {{155, 142}, {154, 142}, {151, 146}}, 0x00, 2},
            {{0, 14, 1, 11}, {881, 869, 878}, {901, 889, 898}, {{174, 154}, {177, 158}, {181, 155}}, 0x00, 2},
        },
        .prims09 = {
            {{14, 13, 15, 1}, {869, 882, 880, 881}, {889, 902, 900, 901}, {{175, 156}, {165, 161}, {166, 169}, {174, 165}}, 0x00, 2, {0, 0}},
            {{11, 1, 10, 0}, {868, 877, 869, 878}, {888, 897, 889, 898}, {{181, 147}, {177, 147}, {175, 156}, {179, 156}}, 0x00, 2, {0, 0}},
            {{16, 7, 8, 19}, {886, 875, 874, 883}, {906, 895, 894, 903}, {{178, 154}, {177, 157}, {173, 156}, {174, 154}}, 0x00, 2, {0, 0}},
            {{12, 15, 17, 4}, {871, 884, 882, 879}, {891, 904, 902, 899}, {{156, 153}, {156, 162}, {165, 161}, {165, 155}}, 0x00, 2, {0, 0}},
            {{4, 2, 20, 12}, {879, 887, 870, 871}, {899, 907, 890, 891}, {{165, 155}, {164, 143}, {155, 142}, {156, 153}}, 0x00, 2, {0, 0}},
            {{1, 12, 20, 10}, {877, 887, 879, 869}, {897, 907, 899, 889}, {{177, 147}, {164, 143}, {165, 155}, {175, 156}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4387, 3082, -1514}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 915, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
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
        .group0 = { {{12, 25, 12, 0}, 20}, {
            {2305, -887, 3268, 0}, {-4075, 418, -5, 0}, {-2267, 514, -3372, 0},
            {-2385, 837, 3224, 0}, {-2277, -1024, -3247, 0}, {-4009, -837, -78, 0},
            {2489, 157, 3249, 0}, {4010, -833, -9, 0}, {3756, -1635, -13, 0},
            {2037, -2146, -2833, 0}, {-2086, -2109, -2825, 0}, {2169, -1795, 2975, 0},
            {-2210, -1844, 2915, 0}, {-3756, -1633, -69, 0}, {4060, 320, -439, 0},
            {2730, -757, -2958, 0}, {2091, 817, 3426, 0}, {-2408, -943, 3176, 0},
            {-399, -242, 4069, 0}, {2720, 496, -3022, 0},
        } },
        .group1 = { {{12, 25, 12, 0}, 11}, {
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
            {{0, 17, 22, 18}, {929, 934, 930}, {0, 0}},
            {{0, 19, 4, 21}, {931, 918, 933}, {0, 0}},
            {{0, 21, 8, 19}, {933, 921, 931}, {0, 0}},
            {{0, 18, 9, 17}, {930, 922, 929}, {0, 0}},
        },
        .prims07 = {
            {{0, 20, 4, 19}, {931, 918, 932, 915}},
            {{13, 12, 18, 5}, {919, 930, 924, 925}},
            {{3, 5, 18, 22}, {934, 930, 919, 917}},
            {{6, 5, 3, 2}, {916, 917, 919, 920}},
            {{13, 5, 6, 16}, {928, 920, 919, 925}},
            {{12, 11, 9, 18}, {930, 922, 923, 924}},
            {{16, 6, 20, 15}, {927, 932, 920, 928}},
            {{14, 15, 20, 0}, {915, 932, 927, 926}},
            {{19, 17, 9, 0}, {915, 922, 929, 931}},
            {{4, 20, 6, 2}, {916, 920, 932, 918}},
            {{14, 0, 9, 11}, {923, 922, 915, 926}},
        },
        .prims08 = {
            {{0, 27, 17, 19}, {880, 942, 943}, {900, 959, 960}, {{166, 169}, {167, 185}, {156, 187}}, 0x00, 2},
            {{0, 29, 8, 21}, {884, 940, 944}, {904, 951, 961}, {{156, 161}, {160, 173}, {158, 178}}, 0x00, 2},
            {{0, 7, 21, 4}, {939, 944, 938}, {950, 961, 949}, {{160, 174}, {155, 172}, {157, 177}}, 0x00, 2},
            {{0, 23, 21, 7}, {872, 944, 939}, {892, 961, 950}, {{152, 164}, {150, 176}, {157, 172}}, 0x00, 2},
            {{0, 28, 10, 27}, {881, 941, 880}, {901, 952, 900}, {{174, 165}, {174, 168}, {166, 169}}, 0x00, 2},
            {{0, 27, 8, 29}, {880, 940, 884}, {900, 951, 904}, {{166, 169}, {160, 173}, {156, 161}}, 0x00, 2},
            {{0, 23, 26, 21}, {872, 876, 944}, {892, 896, 961}, {{146, 162}, {152, 163}, {151, 177}}, 0x00, 2},
            {{0, 24, 1, 25}, {874, 935, 875}, {894, 946, 895}, {{165, 169}, {175, 168}, {175, 165}}, 0x00, 2},
            {{0, 22, 17, 27}, {945, 942, 880}, {962, 959, 900}, {{175, 183}, {167, 185}, {166, 169}}, 0x00, 2},
            {{0, 21, 26, 29}, {944, 876, 884}, {961, 896, 904}, {{158, 178}, {152, 161}, {156, 161}}, 0x00, 2},
            {{0, 19, 8, 27}, {943, 940, 880}, {960, 951, 900}, {{156, 187}, {160, 173}, {166, 169}}, 0x00, 2},
            {{0, 4, 24, 7}, {938, 874, 939}, {949, 894, 950}, {{153, 180}, {153, 169}, {147, 172}}, 0x00, 2},
            {{0, 23, 7, 24}, {872, 939, 874}, {892, 950, 894}, {{150, 164}, {150, 172}, {157, 169}}, 0x00, 2},
            {{0, 4, 2, 24}, {938, 936, 874}, {949, 947, 894}, {{155, 179}, {161, 179}, {156, 169}}, 0x00, 2},
            {{0, 27, 10, 22}, {880, 941, 945}, {900, 952, 962}, {{166, 169}, {174, 168}, {175, 183}}, 0x00, 2},
        },
        .prims09 = {
            {{1, 3, 22, 10}, {941, 945, 937, 935}, {952, 962, 948, 946}, {{174, 168}, {175, 183}, {176, 182}, {175, 168}}, 0x00, 2, {0, 0}},
            {{25, 1, 10, 28}, {881, 941, 935, 875}, {901, 952, 946, 895}, {{174, 165}, {174, 168}, {175, 168}, {175, 165}}, 0x00, 2, {0, 0}},
            {{1, 24, 2, 3}, {937, 936, 874, 935}, {948, 947, 894, 946}, {{174, 182}, {179, 182}, {178, 169}, {174, 168}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-404, -5623, -149}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child -1, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 963, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 7, 44, 4}, 1011, {0, 0}, {{3, 174}, {1, 173}, {3, 173}}, 0x00, 12},
            {{0, 2, 44, 27}, 1012, {0, 0}, {{0, 176}, {1, 173}, {1, 176}}, 0x00, 12},
        },
        .prims03 = {
            {{35, 6, 1, 3}, 1009, {{1, 179}, {3, 179}, {3, 178}, {1, 178}}, 0x00, 12},
            {{35, 3, 2, 27}, 1010, {{1, 176}, {0, 176}, {1, 179}, {1, 178}}, 0x00, 12},
            {{5, 0, 1, 6}, 1011, {{3, 178}, {3, 179}, {4, 176}, {3, 176}}, 0x00, 12},
            {{5, 7, 4, 0}, 1011, {{4, 176}, {3, 173}, {3, 174}, {3, 176}}, 0x00, 12},
        },
        .prims04 = {
            {{0, 4, 44, 49}, {1007, 1008, 957}, {0, 0}, {{24, 181}, {3, 181}, {3, 172}}, 0x00, 12},
            {{0, 23, 22, 32}, {981, 980, 990}, {0, 0}, {{62, 215}, {59, 216}, {52, 206}}, 0x00, 10},
            {{0, 23, 7, 5}, {981, 965, 963}, {0, 0}, {{62, 215}, {61, 194}, {74, 195}}, 0x00, 10},
            {{0, 2, 50, 49}, {1005, 958, 957}, {0, 0}, {{24, 172}, {24, 182}, {3, 172}}, 0x00, 12},
            {{0, 5, 8, 23}, {963, 966, 981}, {0, 0}, {{74, 195}, {75, 217}, {62, 215}}, 0x00, 10},
            {{0, 22, 37, 28}, {980, 995, 986}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 15, 20, 36}, {973, 978, 994}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 33, 29, 25}, {991, 987, 983}, {0, 0}, {{53, 227}, {48, 226}, {47, 218}}, 0x00, 10},
            {{0, 37, 22, 15}, {995, 980, 973}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 6, 35, 21}, {964, 993, 979}, {0, 0}, {{86, 195}, {90, 194}, {94, 204}}, 0x00, 10},
            {{0, 34, 22, 28}, {992, 980, 986}, {0, 0}, {{56, 216}, {59, 217}, {57, 216}}, 0x00, 10},
            {{0, 21, 10, 6}, {979, 968, 964}, {0, 0}, {{94, 204}, {93, 212}, {86, 195}}, 0x00, 10},
            {{0, 32, 7, 23}, {990, 965, 981}, {0, 0}, {{52, 206}, {61, 194}, {62, 215}}, 0x00, 10},
            {{0, 37, 13, 10}, {995, 971, 968}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 2, 3, 47}, {1005, 1006, 955}, {0, 0}, {{24, 182}, {3, 182}, {3, 172}}, 0x00, 12},
            {{0, 10, 9, 6}, {968, 967, 964}, {0, 0}, {{93, 212}, {88, 215}, {86, 195}}, 0x00, 10},
            {{0, 36, 37, 15}, {994, 995, 973}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 21, 35, 27}, {979, 993, 985}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 28, 37, 24}, {986, 995, 982}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 37, 27, 24}, {995, 985, 982}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 32, 44, 7}, {990, 1002, 965}, {0, 0}, {{52, 206}, {56, 195}, {63, 195}}, 0x00, 10},
            {{0, 1, 46, 47}, {1004, 954, 955}, {0, 0}, {{24, 172}, {24, 182}, {3, 172}}, 0x00, 12},
            {{0, 4, 48, 45}, {1007, 956, 953}, {0, 0}, {{23, 172}, {24, 181}, {3, 172}}, 0x00, 12},
            {{0, 22, 34, 32}, {980, 992, 990}, {0, 0}, {{59, 216}, {56, 216}, {52, 206}}, 0x00, 10},
            {{0, 24, 26, 28}, {982, 984, 986}, {0, 0}, {{95, 213}, {94, 207}, {91, 210}}, 0x00, 10},
            {{0, 1, 0, 45}, {1004, 1003, 953}, {0, 0}, {{24, 181}, {3, 181}, {3, 172}}, 0x00, 12},
            {{0, 49, 48, 4}, {957, 956, 1007}, {0, 0}, {{3, 172}, {24, 172}, {24, 181}}, 0x00, 12},
            {{0, 49, 44, 2}, {957, 1008, 1005}, {0, 0}, {{3, 182}, {3, 172}, {24, 182}}, 0x00, 12},
            {{0, 47, 50, 2}, {955, 958, 1005}, {0, 0}, {{3, 172}, {24, 172}, {24, 182}}, 0x00, 12},
            {{0, 47, 3, 1}, {955, 1006, 1004}, {0, 0}, {{3, 182}, {3, 172}, {24, 182}}, 0x00, 12},
            {{0, 45, 46, 1}, {953, 954, 1004}, {0, 0}, {{3, 172}, {23, 172}, {24, 181}}, 0x00, 12},
            {{0, 45, 0, 4}, {953, 1003, 1007}, {0, 0}, {{3, 172}, {3, 181}, {24, 181}}, 0x00, 12},
        },
        .prims05 = {
            {{39, 38, 16, 17}, {975, 974, 996, 997}, {{92, 238}, {75, 243}, {75, 252}, {93, 246}}, 0x00, 10, {0, 0}},
            {{40, 18, 36, 43}, {1001, 994, 976, 998}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{12, 13, 18, 17}, {975, 976, 971, 970}, {{91, 229}, {93, 226}, {93, 215}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 30, 26, 25}, {983, 984, 988, 987}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{17, 16, 11, 12}, {970, 969, 974, 975}, {{91, 229}, {75, 234}, {75, 243}, {92, 238}}, 0x00, 10, {0, 0}},
            {{33, 25, 32, 34}, {992, 990, 983, 991}, {{56, 216}, {52, 206}, {47, 218}, {53, 227}}, 0x00, 10, {0, 0}},
            {{8, 11, 14, 23}, {981, 972, 969, 966}, {{62, 215}, {58, 231}, {75, 234}, {75, 217}}, 0x00, 10, {0, 0}},
            {{9, 12, 11, 8}, {966, 969, 970, 967}, {{75, 217}, {75, 234}, {91, 229}, {88, 215}}, 0x00, 10, {0, 0}},
            {{31, 33, 34, 28}, {986, 992, 991, 989}, {{57, 216}, {56, 216}, {53, 227}, {54, 226}}, 0x00, 10, {0, 0}},
            {{13, 12, 9, 10}, {968, 967, 970, 971}, {{93, 215}, {91, 217}, {93, 220}, {95, 219}}, 0x00, 10, {0, 0}},
            {{10, 21, 27, 37}, {995, 985, 979, 968}, {{91, 229}, {93, 226}, {93, 215}, {91, 217}}, 0x00, 10, {0, 0}},
            {{19, 20, 15, 14}, {972, 973, 978, 977}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{24, 27, 44, 26}, {984, 1002, 985, 982}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 13, 37, 36}, {994, 995, 971, 976}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 38, 43, 42}, {1000, 1001, 996, 999}, {{61, 247}, {76, 249}, {75, 251}, {62, 249}}, 0x00, 10, {0, 0}},
            {{6, 9, 8, 5}, {963, 966, 967, 964}, {{74, 195}, {75, 217}, {88, 215}, {86, 195}}, 0x00, 10, {0, 0}},
            {{41, 19, 16, 38}, {996, 974, 977, 999}, {{75, 252}, {75, 243}, {57, 241}, {57, 247}}, 0x00, 10, {0, 0}},
            {{25, 26, 44, 32}, {990, 1002, 984, 983}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{19, 14, 11, 16}, {974, 969, 972, 977}, {{75, 243}, {75, 234}, {58, 231}, {57, 241}}, 0x00, 10, {0, 0}},
            {{39, 17, 18, 40}, {998, 976, 975, 997}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 42, 20, 19}, {977, 978, 1000, 999}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
            {{31, 28, 26, 30}, {988, 984, 986, 989}, {{93, 226}, {93, 215}, {91, 217}, {91, 229}}, 0x00, 10, {0, 0}},
            {{15, 22, 23, 14}, {972, 981, 980, 973}, {{91, 229}, {93, 226}, {93, 215}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 33, 31, 30}, {988, 989, 991, 987}, {{49, 230}, {54, 226}, {53, 227}, {48, 230}}, 0x00, 10, {0, 0}},
            {{39, 40, 43, 38}, {996, 1001, 998, 997}, {{75, 251}, {76, 249}, {90, 244}, {88, 246}}, 0x00, 10, {0, 0}},
            {{42, 43, 36, 20}, {978, 994, 1001, 1000}, {{93, 215}, {91, 217}, {91, 229}, {93, 226}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5, -7808, 32}, 0},
    },
    /* node 17: type 1, parent 9, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 1013, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 6,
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
        .group0 = { {{12, 25, 12, 0}, 21}, {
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
            {{0, 14, 8, 11}, {1027, 1021, 1024}, {0, 0}},
            {{0, 19, 22, 0}, {1032, 492, 1013}, {0, 0}},
            {{0, 5, 9, 6}, {1018, 1022, 1019}, {0, 0}},
            {{0, 3, 25, 2}, {1016, 494, 1015}, {0, 0}},
            {{0, 22, 16, 5}, {492, 1029, 1018}, {0, 0}},
            {{0, 18, 26, 22}, {1031, 493, 492}, {0, 0}},
            {{0, 12, 15, 1}, {1025, 1028, 1014}, {0, 0}},
            {{0, 9, 17, 4}, {1022, 1030, 1017}, {0, 0}},
            {{0, 21, 10, 0}, {490, 1023, 1013}, {0, 0}},
            {{0, 11, 8, 19}, {1024, 1021, 1032}, {0, 0}},
            {{0, 22, 6, 18}, {492, 1019, 1031}, {0, 0}},
            {{0, 20, 3, 2}, {1033, 1016, 1015}, {0, 0}},
            {{0, 5, 16, 7}, {1018, 1029, 1020}, {0, 0}},
            {{0, 0, 11, 19}, {1013, 1024, 1032}, {0, 0}},
            {{0, 22, 5, 6}, {492, 1018, 1019}, {0, 0}},
            {{0, 10, 21, 3}, {1023, 490, 1016}, {0, 0}},
            {{0, 4, 18, 6}, {1017, 1031, 1019}, {0, 0}},
            {{0, 19, 16, 22}, {1032, 1029, 492}, {0, 0}},
            {{0, 3, 24, 25}, {1016, 491, 494}, {0, 0}},
            {{0, 26, 2, 25}, {493, 1015, 494}, {0, 0}},
            {{0, 22, 23, 0}, {492, 495, 1013}, {0, 0}},
            {{0, 17, 13, 15}, {1030, 1026, 1028}, {0, 0}},
            {{0, 10, 3, 20}, {1023, 1016, 1033}, {0, 0}},
            {{0, 4, 2, 18}, {1017, 1015, 1031}, {0, 0}},
            {{0, 9, 4, 6}, {1022, 1017, 1019}, {0, 0}},
            {{0, 26, 18, 2}, {493, 1031, 1015}, {0, 0}},
            {{0, 11, 1, 14}, {1024, 1014, 1027}, {0, 0}},
            {{0, 21, 24, 3}, {490, 491, 1016}, {0, 0}},
            {{0, 0, 23, 21}, {1013, 495, 490}, {0, 0}},
        },
        .prims07 = {
            {{14, 1, 15, 13}, {1026, 1028, 1014, 1027}},
            {{11, 0, 10, 1}, {1014, 1023, 1013, 1024}},
            {{16, 19, 8, 7}, {1020, 1021, 1032, 1029}},
            {{12, 4, 17, 15}, {1028, 1030, 1017, 1025}},
            {{4, 12, 20, 2}, {1015, 1033, 1025, 1017}},
            {{1, 10, 20, 12}, {1025, 1033, 1023, 1014}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4387, 3082, 1514}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 1034, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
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
        .group0 = { {{12, 25, 12, 0}, 23}, {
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
            {{0, 18, 22, 17}, {1052, 1056, 1051}, {0, 0}},
            {{0, 19, 17, 27}, {1053, 1051, 1026}, {0, 0}},
            {{0, 21, 8, 29}, {1055, 1042, 1030}, {0, 0}},
            {{0, 21, 4, 19}, {1055, 1038, 1053}, {0, 0}},
            {{0, 4, 21, 7}, {1038, 1055, 1041}, {0, 0}},
            {{0, 7, 21, 23}, {1041, 1055, 1018}, {0, 0}},
            {{0, 27, 10, 28}, {1026, 1044, 1027}, {0, 0}},
            {{0, 29, 8, 27}, {1030, 1042, 1026}, {0, 0}},
            {{0, 19, 8, 21}, {1053, 1042, 1055}, {0, 0}},
            {{0, 21, 26, 23}, {1055, 1022, 1018}, {0, 0}},
            {{0, 25, 1, 24}, {1021, 1035, 1020}, {0, 0}},
            {{0, 27, 17, 22}, {1026, 1051, 1056}, {0, 0}},
            {{0, 29, 26, 21}, {1030, 1022, 1055}, {0, 0}},
            {{0, 27, 8, 19}, {1026, 1042, 1053}, {0, 0}},
            {{0, 7, 24, 4}, {1041, 1020, 1038}, {0, 0}},
            {{0, 24, 7, 23}, {1020, 1041, 1018}, {0, 0}},
            {{0, 24, 2, 4}, {1020, 1036, 1038}, {0, 0}},
            {{0, 17, 9, 18}, {1051, 1043, 1052}, {0, 0}},
            {{0, 22, 10, 27}, {1056, 1044, 1026}, {0, 0}},
        },
        .prims07 = {
            {{0, 19, 4, 20}, {1054, 1038, 1053, 1034}},
            {{13, 5, 18, 12}, {1046, 1052, 1039, 1047}},
            {{3, 22, 18, 5}, {1039, 1052, 1056, 1037}},
            {{1, 10, 22, 3}, {1037, 1056, 1044, 1035}},
            {{6, 2, 3, 5}, {1039, 1037, 1036, 1040}},
            {{13, 16, 6, 5}, {1039, 1040, 1050, 1047}},
            {{25, 28, 10, 1}, {1035, 1044, 1027, 1021}},
            {{12, 18, 9, 11}, {1045, 1043, 1052, 1046}},
            {{1, 3, 2, 24}, {1020, 1036, 1037, 1035}},
            {{16, 15, 20, 6}, {1040, 1054, 1049, 1050}},
            {{14, 0, 20, 15}, {1049, 1054, 1034, 1048}},
            {{19, 0, 9, 17}, {1051, 1043, 1034, 1053}},
            {{4, 2, 6, 20}, {1054, 1040, 1036, 1038}},
            {{14, 11, 9, 0}, {1034, 1043, 1045, 1048}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-404, -5623, 149}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1063, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 4, 44, 7}, 1111, {0, 0}, {{3, 173}, {1, 173}, {3, 174}}, 0x00, 12},
            {{0, 27, 44, 2}, 1112, {0, 0}, {{1, 176}, {1, 173}, {0, 176}}, 0x00, 12},
        },
        .prims03 = {
            {{35, 3, 1, 6}, 1109, {{3, 178}, {3, 179}, {1, 179}, {1, 178}}, 0x00, 12},
            {{35, 27, 2, 3}, 1110, {{1, 179}, {0, 176}, {1, 176}, {1, 178}}, 0x00, 12},
            {{5, 6, 1, 0}, 1111, {{4, 176}, {3, 179}, {3, 178}, {3, 176}}, 0x00, 12},
            {{5, 0, 4, 7}, 1111, {{3, 174}, {3, 173}, {4, 176}, {3, 176}}, 0x00, 12},
        },
        .prims04 = {
            {{0, 49, 44, 4}, {1061, 1108, 1107}, {0, 0}, {{3, 172}, {3, 181}, {24, 181}}, 0x00, 12},
            {{0, 32, 22, 23}, {1090, 1080, 1081}, {0, 0}, {{52, 206}, {59, 216}, {62, 215}}, 0x00, 10},
            {{0, 5, 7, 23}, {1063, 1065, 1081}, {0, 0}, {{74, 195}, {61, 194}, {62, 215}}, 0x00, 10},
            {{0, 49, 50, 2}, {1061, 1062, 1105}, {0, 0}, {{3, 172}, {24, 182}, {24, 172}}, 0x00, 12},
            {{0, 23, 8, 5}, {1081, 1066, 1063}, {0, 0}, {{62, 215}, {75, 217}, {74, 195}}, 0x00, 10},
            {{0, 28, 37, 22}, {1086, 1095, 1080}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 36, 20, 15}, {1094, 1078, 1073}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 25, 29, 33}, {1083, 1087, 1091}, {0, 0}, {{47, 218}, {48, 226}, {53, 227}}, 0x00, 10},
            {{0, 15, 22, 37}, {1073, 1080, 1095}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 21, 35, 6}, {1079, 1093, 1064}, {0, 0}, {{94, 204}, {90, 194}, {86, 195}}, 0x00, 10},
            {{0, 28, 22, 34}, {1086, 1080, 1092}, {0, 0}, {{57, 216}, {59, 217}, {56, 216}}, 0x00, 10},
            {{0, 6, 10, 21}, {1064, 1068, 1079}, {0, 0}, {{86, 195}, {93, 212}, {94, 204}}, 0x00, 10},
            {{0, 23, 7, 32}, {1081, 1065, 1090}, {0, 0}, {{62, 215}, {61, 194}, {52, 206}}, 0x00, 10},
            {{0, 10, 13, 37}, {1068, 1071, 1095}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 47, 3, 2}, {1059, 1106, 1105}, {0, 0}, {{3, 172}, {3, 182}, {24, 182}}, 0x00, 12},
            {{0, 6, 9, 10}, {1064, 1067, 1068}, {0, 0}, {{86, 195}, {88, 215}, {93, 212}}, 0x00, 10},
            {{0, 15, 37, 36}, {1073, 1095, 1094}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 27, 35, 21}, {1085, 1093, 1079}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 24, 37, 28}, {1082, 1095, 1086}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 24, 27, 37}, {1082, 1085, 1095}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 7, 44, 32}, {1065, 1102, 1090}, {0, 0}, {{63, 195}, {56, 195}, {52, 206}}, 0x00, 10},
            {{0, 47, 46, 1}, {1059, 1058, 1104}, {0, 0}, {{3, 172}, {24, 182}, {24, 172}}, 0x00, 12},
            {{0, 45, 48, 4}, {1057, 1060, 1107}, {0, 0}, {{3, 172}, {24, 181}, {23, 172}}, 0x00, 12},
            {{0, 32, 34, 22}, {1090, 1092, 1080}, {0, 0}, {{52, 206}, {56, 216}, {59, 216}}, 0x00, 10},
            {{0, 28, 26, 24}, {1086, 1084, 1082}, {0, 0}, {{91, 210}, {94, 207}, {95, 213}}, 0x00, 10},
            {{0, 45, 0, 1}, {1057, 1103, 1104}, {0, 0}, {{3, 172}, {3, 181}, {24, 181}}, 0x00, 12},
            {{0, 4, 48, 49}, {1107, 1060, 1061}, {0, 0}, {{24, 181}, {24, 172}, {3, 172}}, 0x00, 12},
            {{0, 2, 44, 49}, {1105, 1108, 1061}, {0, 0}, {{24, 182}, {3, 172}, {3, 182}}, 0x00, 12},
            {{0, 2, 50, 47}, {1105, 1062, 1059}, {0, 0}, {{24, 182}, {24, 172}, {3, 172}}, 0x00, 12},
            {{0, 1, 3, 47}, {1104, 1106, 1059}, {0, 0}, {{24, 182}, {3, 172}, {3, 182}}, 0x00, 12},
            {{0, 1, 46, 45}, {1104, 1058, 1057}, {0, 0}, {{24, 181}, {23, 172}, {3, 172}}, 0x00, 12},
            {{0, 4, 0, 45}, {1107, 1103, 1057}, {0, 0}, {{24, 181}, {3, 181}, {3, 172}}, 0x00, 12},
        },
        .prims05 = {
            {{39, 17, 16, 38}, {1096, 1074, 1075, 1097}, {{75, 252}, {75, 243}, {92, 238}, {93, 246}}, 0x00, 10, {0, 0}},
            {{40, 43, 36, 18}, {1076, 1094, 1101, 1098}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{12, 17, 18, 13}, {1071, 1076, 1075, 1070}, {{93, 215}, {93, 226}, {91, 229}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 25, 26, 30}, {1088, 1084, 1083, 1087}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{17, 12, 11, 16}, {1074, 1069, 1070, 1075}, {{75, 243}, {75, 234}, {91, 229}, {92, 238}}, 0x00, 10, {0, 0}},
            {{33, 34, 32, 25}, {1083, 1090, 1092, 1091}, {{47, 218}, {52, 206}, {56, 216}, {53, 227}}, 0x00, 10, {0, 0}},
            {{8, 23, 14, 11}, {1069, 1072, 1081, 1066}, {{75, 234}, {58, 231}, {62, 215}, {75, 217}}, 0x00, 10, {0, 0}},
            {{9, 8, 11, 12}, {1070, 1069, 1066, 1067}, {{91, 229}, {75, 234}, {75, 217}, {88, 215}}, 0x00, 10, {0, 0}},
            {{31, 28, 34, 33}, {1091, 1092, 1086, 1089}, {{53, 227}, {56, 216}, {57, 216}, {54, 226}}, 0x00, 10, {0, 0}},
            {{13, 10, 9, 12}, {1070, 1067, 1068, 1071}, {{93, 220}, {91, 217}, {93, 215}, {95, 219}}, 0x00, 10, {0, 0}},
            {{10, 37, 27, 21}, {1079, 1085, 1095, 1068}, {{93, 215}, {93, 226}, {91, 229}, {91, 217}}, 0x00, 10, {0, 0}},
            {{19, 14, 15, 20}, {1078, 1073, 1072, 1077}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{24, 26, 44, 27}, {1085, 1102, 1084, 1082}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 36, 37, 13}, {1071, 1095, 1094, 1076}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 42, 43, 38}, {1096, 1101, 1100, 1099}, {{75, 251}, {76, 249}, {61, 247}, {62, 249}}, 0x00, 10, {0, 0}},
            {{6, 5, 8, 9}, {1067, 1066, 1063, 1064}, {{88, 215}, {75, 217}, {74, 195}, {86, 195}}, 0x00, 10, {0, 0}},
            {{41, 38, 16, 19}, {1077, 1074, 1096, 1099}, {{57, 241}, {75, 243}, {75, 252}, {57, 247}}, 0x00, 10, {0, 0}},
            {{25, 32, 44, 26}, {1084, 1102, 1090, 1083}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{19, 16, 11, 14}, {1072, 1069, 1074, 1077}, {{58, 231}, {75, 234}, {75, 243}, {57, 241}}, 0x00, 10, {0, 0}},
            {{39, 40, 18, 17}, {1075, 1076, 1098, 1097}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{41, 19, 20, 42}, {1100, 1078, 1077, 1099}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
            {{31, 30, 26, 28}, {1086, 1084, 1088, 1089}, {{91, 217}, {93, 215}, {93, 226}, {91, 229}}, 0x00, 10, {0, 0}},
            {{15, 14, 23, 22}, {1080, 1081, 1072, 1073}, {{93, 215}, {93, 226}, {91, 229}, {91, 217}}, 0x00, 10, {0, 0}},
            {{29, 30, 31, 33}, {1091, 1089, 1088, 1087}, {{53, 227}, {54, 226}, {49, 230}, {48, 230}}, 0x00, 10, {0, 0}},
            {{39, 38, 43, 40}, {1098, 1101, 1096, 1097}, {{90, 244}, {76, 249}, {75, 251}, {88, 246}}, 0x00, 10, {0, 0}},
            {{42, 20, 36, 43}, {1101, 1094, 1078, 1100}, {{91, 229}, {91, 217}, {93, 215}, {93, 226}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5, -7808, -32}, 0},
    },
    /* node 20: type 1, parent -1, next sibling -1, first child 21, next root 27 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1113, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 2, 41, 25}, {1115, 1117, 1115}, {0, 0}, {{1, 176}, {1, 173}, {2, 176}}, 0x00, 12},
            {{0, 6, 33, 19}, {1119, 1145, 1132}, {0, 0}, {{90, 195}, {92, 194}, {97, 211}}, 0x00, 10},
            {{0, 26, 44, 32}, {1138, 1156, 1144}, {0, 0}, {{57, 222}, {54, 224}, {53, 220}}, 0x00, 10},
            {{0, 34, 25, 22}, {1146, 1137, 1135}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 32, 23, 30}, {1164, 1158, 1162}, {0, 0}, {{56, 217}, {48, 219}, {55, 205}}, 0x00, 10},
            {{0, 25, 41, 24}, {1137, 1153, 1136}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 34, 10, 19}, {1146, 1123, 1132}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 14, 21, 8}, {1127, 1134, 1121}, {0, 0}, {{57, 244}, {59, 222}, {77, 226}}, 0x00, 10},
            {{0, 24, 22, 25}, {1136, 1135, 1137}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 21, 7, 5}, {1134, 1120, 1118}, {0, 0}, {{59, 222}, {63, 195}, {76, 195}}, 0x00, 10},
            {{0, 21, 20, 32}, {1134, 1133, 1144}, {0, 0}, {{60, 225}, {58, 224}, {53, 220}}, 0x00, 10},
            {{0, 7, 41, 4}, {1113, 1117, 1113}, {0, 0}, {{3, 174}, {1, 173}, {3, 173}}, 0x00, 12},
            {{0, 39, 40, 37}, {1151, 1152, 1149}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 24, 41, 30}, {1159, 1165, 1162}, {0, 0}, {{46, 215}, {50, 194}, {55, 205}}, 0x00, 10},
            {{0, 30, 7, 21}, {1142, 1120, 1134}, {0, 0}, {{54, 210}, {63, 195}, {60, 225}}, 0x00, 10},
            {{0, 22, 26, 32}, {1135, 1138, 1144}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 10, 34, 20}, {1123, 1146, 1133}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 30, 41, 7}, {1142, 1153, 1120}, {0, 0}, {{53, 210}, {56, 194}, {63, 195}}, 0x00, 10},
            {{0, 19, 33, 25}, {1132, 1145, 1137}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 32, 20, 34}, {1144, 1133, 1146}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 25, 34, 19}, {1137, 1146, 1132}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 5, 8, 21}, {1118, 1121, 1134}, {0, 0}, {{76, 195}, {77, 226}, {59, 222}}, 0x00, 10},
            {{0, 22, 24, 26}, {1135, 1136, 1138}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 2, 3, 47}, {1169, 1170, 955}, {0, 0}, {{31, 183}, {9, 182}, {9, 168}}, 0x00, 12},
            {{0, 1, 46, 47}, {1168, 954, 955}, {0, 0}, {{31, 183}, {31, 167}, {10, 167}}, 0x00, 12},
            {{0, 1, 0, 45}, {1168, 1167, 953}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 4, 48, 45}, {1171, 956, 953}, {0, 0}, {{31, 182}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 2, 50, 49}, {1169, 958, 957}, {0, 0}, {{31, 183}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 4, 41, 49}, {1171, 1172, 957}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 30, 23, 24}, {1162, 1158, 1159}, {0, 0}, {{55, 205}, {49, 219}, {46, 215}}, 0x00, 10},
            {{0, 37, 17, 43}, {1149, 1130, 1155}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 43, 39, 37}, {1155, 1151, 1149}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 8, 11, 14}, {1121, 1124, 1127}, {0, 0}, {{77, 226}, {78, 242}, {57, 244}}, 0x00, 10},
            {{0, 32, 34, 22}, {1144, 1146, 1135}, {0, 0}, {{94, 208}, {92, 212}, {97, 211}}, 0x00, 10},
            {{0, 23, 32, 44}, {1158, 1164, 1166}, {0, 0}, {{48, 219}, {56, 217}, {53, 222}}, 0x00, 10},
            {{0, 32, 30, 21}, {1164, 1162, 1157}, {0, 0}, {{57, 216}, {55, 205}, {63, 219}}, 0x00, 10},
            {{0, 49, 41, 2}, {957, 1172, 1169}, {0, 0}, {{9, 168}, {9, 182}, {31, 183}}, 0x00, 12},
            {{0, 47, 50, 2}, {955, 958, 1169}, {0, 0}, {{9, 168}, {31, 168}, {31, 183}}, 0x00, 12},
            {{0, 49, 48, 4}, {957, 956, 1171}, {0, 0}, {{9, 168}, {31, 167}, {31, 182}}, 0x00, 12},
            {{0, 45, 0, 4}, {953, 1167, 1171}, {0, 0}, {{9, 168}, {10, 182}, {31, 182}}, 0x00, 12},
            {{0, 45, 46, 1}, {953, 954, 1168}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 47, 3, 1}, {955, 1170, 1168}, {0, 0}, {{10, 167}, {10, 183}, {31, 183}}, 0x00, 12},
        },
        .prims05 = {
            {{33, 6, 1, 3}, {1116, 1114, 1114, 1116}, {{1, 179}, {3, 179}, {3, 178}, {2, 179}}, 0x00, 12, {0, 0}},
            {{5, 0, 1, 6}, {1114, 1114, 1113, 1113}, {{3, 178}, {3, 179}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 7, 4, 0}, {1113, 1113, 1113, 1113}, {{4, 176}, {3, 173}, {3, 174}, {3, 176}}, 0x00, 12, {0, 0}},
            {{33, 3, 2, 25}, {1115, 1115, 1116, 1116}, {{2, 176}, {1, 176}, {1, 179}, {2, 179}}, 0x00, 12, {0, 0}},
            {{31, 44, 26, 29}, {1141, 1138, 1156, 1143}, {{59, 231}, {57, 222}, {54, 224}, {57, 232}}, 0x00, 10, {0, 0}},
            {{44, 31, 27, 23}, {1158, 1160, 1163, 1166}, {{48, 219}, {44, 227}, {50, 228}, {53, 222}}, 0x00, 10, {0, 0}},
            {{27, 28, 24, 23}, {1158, 1159, 1161, 1160}, {{49, 219}, {46, 215}, {44, 228}, {45, 228}}, 0x00, 10, {0, 0}},
            {{28, 27, 31, 29}, {1141, 1143, 1139, 1140}, {{59, 231}, {57, 232}, {52, 238}, {54, 237}}, 0x00, 10, {0, 0}},
            {{10, 9, 6, 19}, {1132, 1119, 1122, 1123}, {{97, 211}, {90, 195}, {95, 225}, {97, 222}}, 0x00, 10, {0, 0}},
            {{6, 9, 8, 5}, {1118, 1121, 1122, 1119}, {{76, 195}, {77, 226}, {92, 224}, {90, 195}}, 0x00, 10, {0, 0}},
            {{13, 12, 9, 10}, {1123, 1122, 1125, 1126}, {{97, 222}, {95, 225}, {95, 236}, {97, 230}}, 0x00, 10, {0, 0}},
            {{9, 12, 11, 8}, {1121, 1124, 1125, 1122}, {{77, 226}, {78, 242}, {94, 236}, {92, 224}}, 0x00, 10, {0, 0}},
            {{16, 36, 35, 15}, {1128, 1147, 1148, 1129}, {{78, 243}, {75, 232}, {92, 229}, {94, 236}}, 0x00, 10, {0, 0}},
            {{37, 36, 16, 17}, {1130, 1129, 1148, 1149}, {{95, 231}, {93, 237}, {92, 229}, {94, 225}}, 0x00, 10, {0, 0}},
            {{39, 43, 18, 38}, {1150, 1131, 1155, 1151}, {{93, 222}, {97, 222}, {96, 225}, {93, 226}}, 0x00, 10, {0, 0}},
            {{38, 18, 15, 35}, {1147, 1128, 1131, 1150}, {{75, 232}, {78, 243}, {57, 244}, {58, 235}}, 0x00, 10, {0, 0}},
            {{26, 24, 28, 29}, {1141, 1140, 1136, 1138}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
            {{42, 20, 21, 14}, {1127, 1134, 1133, 1154}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
            {{38, 35, 40, 39}, {1151, 1152, 1147, 1150}, {{57, 229}, {75, 227}, {75, 232}, {58, 235}}, 0x00, 10, {0, 0}},
            {{17, 13, 42, 43}, {1155, 1154, 1126, 1130}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
            {{36, 37, 40, 35}, {1147, 1152, 1149, 1148}, {{75, 232}, {75, 227}, {93, 224}, {92, 229}}, 0x00, 10, {0, 0}},
            {{43, 42, 14, 18}, {1131, 1127, 1154, 1155}, {{93, 222}, {97, 222}, {96, 225}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 14, 11, 15}, {1128, 1124, 1127, 1131}, {{78, 248}, {78, 242}, {57, 244}, {57, 249}}, 0x00, 10, {0, 0}},
            {{16, 15, 11, 12}, {1125, 1124, 1128, 1129}, {{94, 236}, {78, 242}, {78, 248}, {94, 244}}, 0x00, 10, {0, 0}},
            {{17, 16, 12, 13}, {1126, 1125, 1129, 1130}, {{97, 230}, {95, 236}, {93, 237}, {95, 231}}, 0x00, 10, {0, 0}},
            {{13, 10, 20, 42}, {1154, 1133, 1123, 1126}, {{93, 226}, {93, 222}, {97, 222}, {96, 225}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3988, 23619, -2180}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 51, .normal_base = 1173, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 2, 38, 22}, {1175, 1177, 1175}, {0, 0}, {{1, 177}, {1, 174}, {2, 176}}, 0x00, 12},
            {{0, 6, 29, 18}, {1179, 1202, 1191}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 28, 30, 21}, {1201, 1203, 1194}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 21, 23, 28}, {1194, 1196, 1201}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 24, 38, 37}, {1197, 1211, 1210}, {0, 0}, {{55, 205}, {57, 195}, {55, 207}}, 0x00, 10},
            {{0, 24, 21, 22}, {1197, 1194, 1195}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 30, 22, 21}, {1203, 1195, 1194}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 15, 32, 31}, {1188, 1205, 1204}, {0, 0}, {{94, 220}, {93, 216}, {91, 218}}, 0x00, 10},
            {{0, 30, 9, 18}, {1203, 1182, 1191}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 2, 3, 53}, {1226, 1227, 955}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 22, 38, 24}, {1195, 1211, 1197}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 20, 7, 5}, {1193, 1180, 1178}, {0, 0}, {{62, 216}, {66, 196}, {76, 196}}, 0x00, 10},
            {{0, 20, 19, 37}, {1193, 1192, 1210}, {0, 0}, {{62, 216}, {60, 218}, {55, 207}}, 0x00, 10},
            {{0, 7, 38, 4}, {1173, 1177, 1173}, {0, 0}, {{3, 175}, {1, 174}, {3, 174}}, 0x00, 12},
            {{0, 31, 14, 15}, {1204, 1187, 1188}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 2, 56, 55}, {1226, 958, 957}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 1, 0, 51}, {1225, 1224, 953}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 19, 28, 37}, {1192, 1201, 1210}, {0, 0}, {{54, 225}, {52, 224}, {50, 219}}, 0x00, 10},
            {{0, 37, 7, 20}, {1210, 1180, 1193}, {0, 0}, {{55, 207}, {66, 196}, {63, 217}}, 0x00, 10},
            {{0, 37, 38, 7}, {1210, 1211, 1180}, {0, 0}, {{55, 207}, {57, 195}, {66, 196}}, 0x00, 10},
            {{0, 18, 29, 22}, {1191, 1202, 1195}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 24, 23, 21}, {1197, 1196, 1194}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 28, 19, 30}, {1201, 1192, 1203}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 1, 52, 53}, {1225, 954, 955}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 12, 30, 19}, {1185, 1203, 1192}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 22, 30, 18}, {1195, 1203, 1191}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 5, 35, 20}, {1178, 1208, 1193}, {0, 0}, {{76, 196}, {68, 221}, {62, 216}}, 0x00, 10},
            {{0, 4, 54, 51}, {1228, 956, 953}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 4, 38, 55}, {1228, 1229, 957}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 27, 26, 19}, {1200, 1199, 1192}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 19, 20, 27}, {1192, 1193, 1200}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 5, 6, 8}, {1178, 1179, 1181}, {0, 0}, {{76, 196}, {91, 197}, {92, 221}}, 0x00, 10},
            {{0, 33, 45, 10}, {1206, 1218, 1183}, {0, 0}, {{77, 231}, {77, 227}, {92, 227}}, 0x00, 10},
            {{0, 45, 34, 12}, {1218, 1207, 1185}, {0, 0}, {{96, 214}, {95, 210}, {92, 213}}, 0x00, 10},
            {{0, 55, 38, 2}, {957, 1229, 1226}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 53, 56, 2}, {955, 958, 1226}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 55, 54, 4}, {957, 956, 1228}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 51, 0, 4}, {953, 1224, 1228}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 51, 52, 1}, {953, 954, 1225}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 53, 3, 1}, {955, 1227, 1225}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
        },
        .prims05 = {
            {{29, 6, 1, 3}, {1176, 1174, 1174, 1176}, {{1, 179}, {3, 179}, {3, 178}, {2, 178}}, 0x00, 12, {0, 0}},
            {{5, 0, 1, 6}, {1174, 1174, 1173, 1173}, {{3, 178}, {3, 179}, {3, 177}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 7, 4, 0}, {1173, 1173, 1173, 1173}, {{3, 177}, {3, 174}, {3, 175}, {3, 176}}, 0x00, 12, {0, 0}},
            {{29, 3, 2, 22}, {1175, 1175, 1176, 1176}, {{2, 176}, {1, 177}, {1, 179}, {2, 178}}, 0x00, 12, {0, 0}},
            {{9, 8, 6, 18}, {1191, 1179, 1181, 1182}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{17, 35, 5, 8}, {1181, 1178, 1208, 1190}, {{92, 221}, {76, 196}, {68, 221}, {76, 223}}, 0x00, 10, {0, 0}},
            {{46, 33, 10, 14}, {1187, 1183, 1206, 1219}, {{93, 235}, {92, 227}, {77, 231}, {78, 236}}, 0x00, 10, {0, 0}},
            {{9, 11, 10, 8}, {1181, 1183, 1184, 1182}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{32, 15, 16, 13}, {1186, 1189, 1188, 1205}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{15, 11, 36, 16}, {1189, 1209, 1184, 1188}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 15, 14, 10}, {1183, 1187, 1188, 1184}, {{94, 225}, {90, 225}, {94, 220}, {95, 220}}, 0x00, 10, {0, 0}},
            {{34, 9, 30, 12}, {1185, 1203, 1182, 1207}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{44, 41, 24, 37}, {1210, 1197, 1214, 1217}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{14, 31, 47, 46}, {1219, 1220, 1204, 1187}, {{78, 247}, {78, 236}, {93, 235}, {95, 247}}, 0x00, 10, {0, 0}},
            {{31, 32, 13, 47}, {1220, 1186, 1205, 1204}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 9, 34, 36}, {1209, 1207, 1182, 1184}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{26, 27, 40, 39}, {1212, 1213, 1200, 1199}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{45, 17, 8, 10}, {1183, 1181, 1190, 1218}, {{92, 227}, {92, 221}, {76, 223}, {77, 227}}, 0x00, 10, {0, 0}},
            {{39, 12, 19, 26}, {1199, 1192, 1185, 1212}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{40, 27, 20, 35}, {1208, 1193, 1200, 1213}, {{68, 221}, {61, 216}, {56, 252}, {63, 252}}, 0x00, 10, {0, 0}},
            {{39, 40, 35, 12}, {1185, 1208, 1213, 1212}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 43, 28, 23}, {1196, 1201, 1216, 1215}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 41, 44, 43}, {1216, 1217, 1214, 1215}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{42, 23, 24, 41}, {1214, 1197, 1196, 1215}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{43, 44, 37, 28}, {1201, 1210, 1217, 1216}, {{59, 214}, {55, 207}, {47, 225}, {50, 228}}, 0x00, 10, {0, 0}},
            {{36, 33, 46, 16}, {1189, 1219, 1206, 1209}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{16, 46, 47, 13}, {1186, 1220, 1219, 1189}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{33, 36, 34, 45}, {1218, 1207, 1209, 1206}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 48, 25, 49}, {1222, 1198, 1221, 1223}, {{91, 213}, {95, 213}, {95, 216}, {92, 216}}, 0x00, 10, {0, 0}},
            {{49, 25, 35, 17}, {1190, 1208, 1198, 1222}, {{76, 223}, {68, 221}, {68, 253}, {74, 253}}, 0x00, 10, {0, 0}},
            {{50, 49, 17, 45}, {1218, 1190, 1222, 1223}, {{92, 216}, {91, 213}, {95, 213}, {95, 216}}, 0x00, 10, {0, 0}},
            {{48, 12, 35, 25}, {1198, 1208, 1185, 1221}, {{95, 216}, {92, 216}, {91, 213}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 45, 12, 48}, {1221, 1185, 1218, 1223}, {{95, 213}, {95, 216}, {92, 216}, {91, 213}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 50, .normal_base = 1230, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 48, 41, 49}, {1235, 1234, 1234}, {0, 0}, {{1, 173}, {1, 173}, {1, 172}}, 0x00, 12},
            {{0, 6, 33, 19}, {1237, 1263, 1249}, {0, 0}, {{92, 197}, {96, 197}, {97, 211}}, 0x00, 10},
            {{0, 26, 40, 32}, {1256, 1268, 1262}, {0, 0}, {{57, 222}, {54, 224}, {53, 220}}, 0x00, 10},
            {{0, 9, 6, 19}, {1240, 1237, 1249}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 32, 23, 30}, {1262, 1253, 1260}, {0, 0}, {{56, 227}, {55, 224}, {58, 225}}, 0x00, 10},
            {{0, 43, 19, 34}, {1270, 1249, 1264}, {0, 0}, {{97, 211}, {97, 211}, {94, 208}}, 0x00, 10},
            {{0, 18, 15, 37}, {1248, 1245, 1266}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 20, 32, 30}, {1250, 1262, 1260}, {0, 0}, {{56, 227}, {55, 224}, {58, 225}}, 0x00, 10},
            {{0, 15, 16, 37}, {1245, 1246, 1266}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 54, 53, 41}, {957, 956, 1278}, {0, 0}, {{4, 181}, {29, 181}, {17, 169}}, 0x00, 12},
            {{0, 30, 7, 21}, {1260, 1238, 1251}, {0, 0}, {{57, 213}, {67, 195}, {60, 224}}, 0x00, 10},
            {{0, 12, 9, 43}, {1242, 1240, 1270}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 43, 13, 12}, {1270, 1243, 1242}, {0, 0}, {{95, 236}, {95, 236}, {95, 225}}, 0x00, 10},
            {{0, 3, 52, 55}, {1276, 955, 958}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 1, 51, 52}, {1274, 954, 955}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 0, 50, 51}, {1273, 953, 954}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 4, 53, 50}, {1277, 956, 953}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 2, 55, 54}, {1275, 958, 957}, {0, 0}, {{17, 169}, {4, 181}, {29, 181}}, 0x00, 12},
            {{0, 41, 48, 54}, {1278, 1279, 957}, {0, 0}, {{25, 167}, {16, 181}, {3, 172}}, 0x00, 12},
            {{0, 30, 23, 24}, {1260, 1253, 1254}, {0, 0}, {{57, 213}, {52, 225}, {53, 210}}, 0x00, 10},
            {{0, 17, 37, 16}, {1247, 1266, 1246}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 23, 32, 40}, {1253, 1262, 1268}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 50, 0, 4}, {953, 1273, 1277}, {0, 0}, {{16, 172}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 52, 3, 1}, {955, 1276, 1274}, {0, 0}, {{16, 172}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 55, 2, 3}, {958, 1275, 1276}, {0, 0}, {{16, 174}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 53, 4, 41}, {956, 1277, 1278}, {0, 0}, {{16, 172}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 51, 1, 0}, {954, 1274, 1273}, {0, 0}, {{16, 169}, {30, 183}, {3, 183}}, 0x00, 12},
            {{0, 9, 19, 43}, {1240, 1249, 1270}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 22, 24, 26}, {1252, 1254, 1256}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 26, 32, 22}, {1256, 1262, 1252}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 32, 20, 22}, {1262, 1250, 1252}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 42, 36, 38}, {1285, 1283, 1284}, {0, 0}, {{252, 15}, {252, 21}, {230, 21}}, 0x00, 13},
            {{0, 30, 21, 20}, {1260, 1251, 1250}, {0, 0}, {{54, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 25, 2, 48}, {1232, 1232, 1235}, {0, 0}, {{2, 176}, {1, 176}, {1, 173}}, 0x00, 12},
            {{0, 49, 7, 30}, {1272, 1238, 1260}, {0, 0}, {{60, 191}, {67, 195}, {57, 213}}, 0x00, 10},
            {{0, 24, 25, 48}, {1254, 1255, 1271}, {0, 0}, {{55, 236}, {55, 235}, {55, 237}}, 0x00, 10},
            {{0, 48, 2, 54}, {1279, 1275, 957}, {0, 0}, {{30, 183}, {3, 183}, {15, 172}}, 0x00, 12},
            {{0, 36, 42, 18}, {1265, 1269, 1248}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
        },
        .prims05 = {
            {{33, 6, 1, 3}, {1233, 1231, 1231, 1233}, {{1, 179}, {3, 179}, {3, 178}, {2, 179}}, 0x00, 12, {0, 0}},
            {{5, 0, 1, 6}, {1231, 1231, 1230, 1230}, {{3, 178}, {3, 179}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 7, 4, 0}, {1230, 1230, 1230, 1230}, {{4, 176}, {3, 173}, {3, 174}, {3, 176}}, 0x00, 12, {0, 0}},
            {{33, 3, 2, 25}, {1232, 1232, 1233, 1233}, {{2, 176}, {1, 176}, {1, 179}, {2, 179}}, 0x00, 12, {0, 0}},
            {{31, 40, 26, 29}, {1259, 1256, 1268, 1261}, {{59, 231}, {57, 222}, {54, 224}, {57, 232}}, 0x00, 10, {0, 0}},
            {{31, 27, 23, 40}, {1268, 1253, 1257, 1261}, {{63, 223}, {56, 219}, {50, 227}, {58, 229}}, 0x00, 10, {0, 0}},
            {{27, 28, 24, 23}, {1253, 1254, 1258, 1257}, {{57, 218}, {53, 210}, {48, 223}, {50, 226}}, 0x00, 10, {0, 0}},
            {{28, 27, 31, 29}, {1259, 1261, 1257, 1258}, {{59, 231}, {57, 232}, {52, 238}, {54, 237}}, 0x00, 10, {0, 0}},
            {{6, 9, 8, 5}, {1236, 1239, 1240, 1237}, {{79, 195}, {82, 226}, {91, 219}, {91, 197}}, 0x00, 10, {0, 0}},
            {{9, 12, 11, 8}, {1239, 1241, 1242, 1240}, {{82, 226}, {76, 247}, {99, 248}, {92, 220}}, 0x00, 10, {0, 0}},
            {{11, 14, 21, 8}, {1239, 1251, 1244, 1241}, {{82, 227}, {59, 224}, {63, 243}, {75, 247}}, 0x00, 10, {0, 0}},
            {{5, 8, 21, 7}, {1238, 1251, 1239, 1236}, {{67, 195}, {60, 224}, {82, 227}, {79, 195}}, 0x00, 10, {0, 0}},
            {{49, 41, 4, 7}, {1230, 1230, 1234, 1234}, {{3, 174}, {3, 173}, {1, 173}, {1, 173}}, 0x00, 12, {0, 0}},
            {{33, 25, 34, 19}, {1249, 1264, 1255, 1263}, {{97, 211}, {92, 212}, {97, 211}, {92, 212}}, 0x00, 10, {0, 0}},
            {{29, 26, 24, 28}, {1258, 1254, 1256, 1259}, {{93, 222}, {97, 222}, {96, 225}, {93, 226}}, 0x00, 10, {0, 0}},
            {{39, 20, 21, 14}, {1244, 1251, 1250, 1267}, {{55, 237}, {55, 235}, {54, 236}, {55, 236}}, 0x00, 10, {0, 0}},
            {{18, 14, 11, 15}, {1245, 1241, 1244, 1248}, {{77, 248}, {76, 242}, {58, 244}, {57, 249}}, 0x00, 10, {0, 0}},
            {{16, 15, 11, 12}, {1242, 1241, 1245, 1246}, {{97, 235}, {74, 241}, {76, 248}, {98, 243}}, 0x00, 10, {0, 0}},
            {{17, 10, 38, 36}, {1283, 1284, 1280, 1281}, {{252, 21}, {230, 21}, {252, 42}, {252, 36}}, 0x00, 13, {0, 0}},
            {{22, 38, 10, 35}, {1282, 1280, 1284, 1282}, {{230, 43}, {252, 42}, {230, 21}, {230, 36}}, 0x00, 13, {0, 0}},
            {{17, 16, 12, 13}, {1243, 1242, 1246, 1247}, {{55, 235}, {54, 236}, {55, 236}, {55, 237}}, 0x00, 10, {0, 0}},
            {{34, 25, 24, 22}, {1252, 1254, 1255, 1264}, {{55, 236}, {55, 236}, {55, 235}, {54, 236}}, 0x00, 10, {0, 0}},
            {{49, 30, 24, 48}, {1271, 1254, 1260, 1272}, {{56, 191}, {53, 210}, {57, 213}, {60, 193}}, 0x00, 10, {0, 0}},
            {{39, 14, 18, 42}, {1269, 1248, 1244, 1267}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
            {{17, 36, 18, 37}, {1266, 1248, 1265, 1247}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
            {{45, 42, 38, 46}, {1286, 1284, 1285, 1286}, {{230, 2}, {230, 21}, {252, 15}, {252, 2}}, 0x00, 13, {0, 0}},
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
            .vertex_count = 45, .normal_base = 1287, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 25, 41, 2}, {1289, 1291, 1289}, {0, 0}, {{2, 176}, {1, 173}, {1, 176}}, 0x00, 12},
            {{0, 19, 33, 6}, {1306, 1319, 1293}, {0, 0}, {{97, 211}, {92, 194}, {90, 195}}, 0x00, 10},
            {{0, 32, 29, 26}, {1318, 1315, 1312}, {0, 0}, {{53, 220}, {59, 231}, {57, 222}}, 0x00, 10},
            {{0, 22, 25, 34}, {1309, 1311, 1320}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 30, 23, 32}, {1336, 1332, 1338}, {0, 0}, {{55, 205}, {48, 219}, {56, 217}}, 0x00, 10},
            {{0, 24, 41, 25}, {1310, 1327, 1311}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 19, 10, 34}, {1306, 1297, 1320}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 8, 21, 14}, {1295, 1308, 1301}, {0, 0}, {{77, 226}, {59, 222}, {57, 244}}, 0x00, 10},
            {{0, 25, 22, 24}, {1311, 1309, 1310}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 5, 7, 21}, {1292, 1294, 1308}, {0, 0}, {{76, 195}, {63, 195}, {59, 222}}, 0x00, 10},
            {{0, 32, 20, 21}, {1318, 1307, 1308}, {0, 0}, {{53, 220}, {58, 224}, {60, 225}}, 0x00, 10},
            {{0, 4, 41, 7}, {1287, 1291, 1287}, {0, 0}, {{3, 173}, {1, 173}, {3, 174}}, 0x00, 12},
            {{0, 37, 40, 39}, {1323, 1326, 1325}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 30, 41, 24}, {1336, 1339, 1333}, {0, 0}, {{55, 205}, {50, 194}, {46, 215}}, 0x00, 10},
            {{0, 21, 7, 30}, {1308, 1294, 1316}, {0, 0}, {{60, 225}, {63, 195}, {54, 210}}, 0x00, 10},
            {{0, 32, 26, 22}, {1318, 1312, 1309}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 20, 34, 10}, {1307, 1320, 1297}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 7, 41, 30}, {1294, 1327, 1316}, {0, 0}, {{63, 195}, {56, 194}, {53, 210}}, 0x00, 10},
            {{0, 25, 33, 19}, {1311, 1319, 1306}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 34, 20, 32}, {1320, 1307, 1318}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 19, 34, 25}, {1306, 1320, 1311}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 21, 8, 5}, {1308, 1295, 1292}, {0, 0}, {{59, 222}, {77, 226}, {76, 195}}, 0x00, 10},
            {{0, 26, 24, 22}, {1312, 1310, 1309}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 47, 3, 2}, {1059, 1344, 1343}, {0, 0}, {{9, 168}, {9, 182}, {31, 183}}, 0x00, 12},
            {{0, 47, 46, 1}, {1059, 1058, 1342}, {0, 0}, {{10, 167}, {31, 167}, {31, 183}}, 0x00, 12},
            {{0, 45, 0, 1}, {1057, 1341, 1342}, {0, 0}, {{9, 168}, {10, 182}, {31, 182}}, 0x00, 12},
            {{0, 45, 48, 4}, {1057, 1060, 1345}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 49, 50, 2}, {1061, 1062, 1343}, {0, 0}, {{9, 168}, {31, 168}, {31, 183}}, 0x00, 12},
            {{0, 49, 41, 4}, {1061, 1346, 1345}, {0, 0}, {{9, 168}, {10, 182}, {31, 182}}, 0x00, 12},
            {{0, 24, 23, 30}, {1333, 1332, 1336}, {0, 0}, {{46, 215}, {49, 219}, {55, 205}}, 0x00, 10},
            {{0, 43, 17, 37}, {1329, 1304, 1323}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 37, 39, 43}, {1323, 1325, 1329}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 14, 11, 8}, {1301, 1298, 1295}, {0, 0}, {{57, 244}, {78, 242}, {77, 226}}, 0x00, 10},
            {{0, 22, 34, 32}, {1309, 1320, 1318}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 44, 32, 23}, {1340, 1338, 1332}, {0, 0}, {{53, 222}, {56, 217}, {48, 219}}, 0x00, 10},
            {{0, 21, 30, 32}, {1331, 1336, 1338}, {0, 0}, {{63, 219}, {55, 205}, {57, 216}}, 0x00, 10},
            {{0, 2, 41, 49}, {1343, 1346, 1061}, {0, 0}, {{31, 183}, {9, 182}, {9, 168}}, 0x00, 12},
            {{0, 2, 50, 47}, {1343, 1062, 1059}, {0, 0}, {{31, 183}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 4, 48, 49}, {1345, 1060, 1061}, {0, 0}, {{31, 182}, {31, 167}, {9, 168}}, 0x00, 12},
            {{0, 4, 0, 45}, {1345, 1341, 1057}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 1, 46, 45}, {1342, 1058, 1057}, {0, 0}, {{31, 182}, {31, 168}, {9, 168}}, 0x00, 12},
            {{0, 1, 3, 47}, {1342, 1344, 1059}, {0, 0}, {{31, 183}, {10, 183}, {10, 167}}, 0x00, 12},
        },
        .prims05 = {
            {{33, 3, 1, 6}, {1288, 1288, 1290, 1290}, {{3, 178}, {3, 179}, {1, 179}, {2, 179}}, 0x00, 12, {0, 0}},
            {{5, 6, 1, 0}, {1287, 1288, 1288, 1287}, {{4, 176}, {3, 179}, {3, 178}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 0, 4, 7}, {1287, 1287, 1287, 1287}, {{3, 174}, {3, 173}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{33, 25, 2, 3}, {1290, 1289, 1289, 1290}, {{1, 179}, {1, 176}, {2, 176}, {2, 179}}, 0x00, 12, {0, 0}},
            {{44, 31, 29, 32}, {1318, 1315, 1317, 1330}, {{53, 220}, {59, 231}, {57, 232}, {54, 224}}, 0x00, 10, {0, 0}},
            {{44, 23, 27, 31}, {1337, 1334, 1332, 1340}, {{50, 228}, {44, 227}, {48, 219}, {53, 222}}, 0x00, 10, {0, 0}},
            {{27, 23, 24, 28}, {1335, 1333, 1332, 1334}, {{44, 228}, {46, 215}, {49, 219}, {45, 228}}, 0x00, 10, {0, 0}},
            {{28, 29, 31, 27}, {1313, 1317, 1315, 1314}, {{52, 238}, {57, 232}, {59, 231}, {54, 237}}, 0x00, 10, {0, 0}},
            {{10, 19, 6, 9}, {1296, 1293, 1306, 1297}, {{95, 225}, {90, 195}, {97, 211}, {97, 222}}, 0x00, 10, {0, 0}},
            {{6, 5, 8, 9}, {1296, 1295, 1292, 1293}, {{92, 224}, {77, 226}, {76, 195}, {90, 195}}, 0x00, 10, {0, 0}},
            {{13, 10, 9, 12}, {1299, 1296, 1297, 1300}, {{95, 236}, {95, 225}, {97, 222}, {97, 230}}, 0x00, 10, {0, 0}},
            {{9, 8, 11, 12}, {1299, 1298, 1295, 1296}, {{94, 236}, {78, 242}, {77, 226}, {92, 224}}, 0x00, 10, {0, 0}},
            {{16, 15, 35, 36}, {1322, 1321, 1302, 1303}, {{92, 229}, {75, 232}, {78, 243}, {94, 236}}, 0x00, 10, {0, 0}},
            {{37, 17, 16, 36}, {1322, 1303, 1304, 1323}, {{92, 229}, {93, 237}, {95, 231}, {94, 225}}, 0x00, 10, {0, 0}},
            {{39, 38, 18, 43}, {1329, 1305, 1324, 1325}, {{96, 225}, {97, 222}, {93, 222}, {93, 226}}, 0x00, 10, {0, 0}},
            {{38, 35, 15, 18}, {1305, 1302, 1321, 1324}, {{57, 244}, {78, 243}, {75, 232}, {58, 235}}, 0x00, 10, {0, 0}},
            {{26, 29, 28, 24}, {1310, 1314, 1315, 1312}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
            {{42, 14, 21, 20}, {1307, 1308, 1301, 1328}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
            {{38, 39, 40, 35}, {1321, 1326, 1325, 1324}, {{75, 232}, {75, 227}, {57, 229}, {58, 235}}, 0x00, 10, {0, 0}},
            {{17, 43, 42, 13}, {1300, 1328, 1329, 1304}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
            {{36, 35, 40, 37}, {1323, 1326, 1321, 1322}, {{93, 224}, {75, 227}, {75, 232}, {92, 229}}, 0x00, 10, {0, 0}},
            {{43, 18, 14, 42}, {1328, 1301, 1305, 1329}, {{96, 225}, {97, 222}, {93, 222}, {93, 226}}, 0x00, 10, {0, 0}},
            {{18, 15, 11, 14}, {1301, 1298, 1302, 1305}, {{57, 244}, {78, 242}, {78, 248}, {57, 249}}, 0x00, 10, {0, 0}},
            {{16, 12, 11, 15}, {1302, 1298, 1299, 1303}, {{78, 248}, {78, 242}, {94, 236}, {94, 244}}, 0x00, 10, {0, 0}},
            {{17, 13, 12, 16}, {1303, 1299, 1300, 1304}, {{93, 237}, {95, 236}, {97, 230}, {95, 231}}, 0x00, 10, {0, 0}},
            {{13, 42, 20, 10}, {1297, 1307, 1328, 1300}, {{97, 222}, {93, 222}, {93, 226}, {96, 225}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-7976, 0, 0}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 51, .normal_base = 1347, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 22, 38, 2}, {1349, 1351, 1349}, {0, 0}, {{2, 176}, {1, 174}, {1, 177}}, 0x00, 12},
            {{0, 18, 29, 6}, {1365, 1376, 1353}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 21, 30, 28}, {1368, 1377, 1375}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 28, 23, 21}, {1375, 1370, 1368}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 37, 38, 24}, {1384, 1385, 1371}, {0, 0}, {{55, 207}, {57, 195}, {55, 205}}, 0x00, 10},
            {{0, 22, 21, 24}, {1369, 1368, 1371}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 21, 22, 30}, {1368, 1369, 1377}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 31, 32, 15}, {1378, 1379, 1362}, {0, 0}, {{91, 218}, {93, 216}, {94, 220}}, 0x00, 10},
            {{0, 18, 9, 30}, {1365, 1356, 1377}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 53, 3, 2}, {1059, 1401, 1400}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 24, 38, 22}, {1371, 1385, 1369}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 5, 7, 20}, {1352, 1354, 1367}, {0, 0}, {{76, 196}, {66, 196}, {62, 216}}, 0x00, 10},
            {{0, 37, 19, 20}, {1384, 1366, 1367}, {0, 0}, {{55, 207}, {60, 218}, {62, 216}}, 0x00, 10},
            {{0, 4, 38, 7}, {1347, 1351, 1347}, {0, 0}, {{3, 174}, {1, 174}, {3, 175}}, 0x00, 12},
            {{0, 15, 14, 31}, {1362, 1361, 1378}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 55, 56, 2}, {1061, 1062, 1400}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 51, 0, 1}, {1057, 1398, 1399}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 37, 28, 19}, {1384, 1375, 1366}, {0, 0}, {{50, 219}, {52, 224}, {54, 225}}, 0x00, 10},
            {{0, 20, 7, 37}, {1367, 1354, 1384}, {0, 0}, {{63, 217}, {66, 196}, {55, 207}}, 0x00, 10},
            {{0, 7, 38, 37}, {1354, 1385, 1384}, {0, 0}, {{66, 196}, {57, 195}, {55, 207}}, 0x00, 10},
            {{0, 22, 29, 18}, {1369, 1376, 1365}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 21, 23, 24}, {1368, 1370, 1371}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 30, 19, 28}, {1377, 1366, 1375}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 53, 52, 1}, {1059, 1058, 1399}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 19, 30, 12}, {1366, 1377, 1359}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 18, 30, 22}, {1365, 1377, 1369}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 20, 35, 5}, {1367, 1382, 1352}, {0, 0}, {{62, 216}, {68, 221}, {76, 196}}, 0x00, 10},
            {{0, 51, 54, 4}, {1057, 1060, 1402}, {0, 0}, {{24, 173}, {3, 173}, {3, 188}}, 0x00, 12},
            {{0, 55, 38, 4}, {1061, 1403, 1402}, {0, 0}, {{24, 173}, {24, 188}, {3, 188}}, 0x00, 12},
            {{0, 19, 26, 27}, {1366, 1373, 1374}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 27, 20, 19}, {1374, 1367, 1366}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 8, 6, 5}, {1355, 1353, 1352}, {0, 0}, {{92, 221}, {91, 197}, {76, 196}}, 0x00, 10},
            {{0, 10, 45, 33}, {1357, 1392, 1380}, {0, 0}, {{92, 227}, {77, 227}, {77, 231}}, 0x00, 10},
            {{0, 12, 34, 45}, {1359, 1381, 1392}, {0, 0}, {{92, 213}, {95, 210}, {96, 214}}, 0x00, 10},
            {{0, 2, 38, 55}, {1400, 1403, 1061}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 2, 56, 53}, {1400, 1062, 1059}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 4, 54, 55}, {1402, 1060, 1061}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 4, 0, 51}, {1402, 1398, 1057}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
            {{0, 1, 52, 51}, {1399, 1058, 1057}, {0, 0}, {{3, 188}, {3, 173}, {24, 173}}, 0x00, 12},
            {{0, 1, 3, 53}, {1399, 1401, 1059}, {0, 0}, {{3, 188}, {24, 188}, {24, 173}}, 0x00, 12},
        },
        .prims05 = {
            {{29, 3, 1, 6}, {1348, 1348, 1350, 1350}, {{3, 178}, {3, 179}, {1, 179}, {2, 178}}, 0x00, 12, {0, 0}},
            {{5, 6, 1, 0}, {1347, 1348, 1348, 1347}, {{3, 177}, {3, 179}, {3, 178}, {3, 176}}, 0x00, 12, {0, 0}},
            {{5, 0, 4, 7}, {1347, 1347, 1347, 1347}, {{3, 175}, {3, 174}, {3, 177}, {3, 176}}, 0x00, 12, {0, 0}},
            {{29, 22, 2, 3}, {1350, 1349, 1349, 1350}, {{1, 179}, {1, 177}, {2, 176}, {2, 178}}, 0x00, 12, {0, 0}},
            {{9, 18, 6, 8}, {1355, 1353, 1365, 1356}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{17, 8, 5, 35}, {1382, 1352, 1355, 1364}, {{68, 221}, {76, 196}, {92, 221}, {76, 223}}, 0x00, 10, {0, 0}},
            {{46, 14, 10, 33}, {1380, 1357, 1361, 1393}, {{77, 231}, {92, 227}, {93, 235}, {78, 236}}, 0x00, 10, {0, 0}},
            {{9, 8, 10, 11}, {1358, 1357, 1355, 1356}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{32, 13, 16, 15}, {1362, 1363, 1360, 1379}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{15, 16, 36, 11}, {1358, 1383, 1363, 1362}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 10, 14, 15}, {1362, 1361, 1357, 1358}, {{94, 220}, {90, 225}, {94, 225}, {95, 220}}, 0x00, 10, {0, 0}},
            {{34, 12, 30, 9}, {1356, 1377, 1359, 1381}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{44, 37, 24, 41}, {1388, 1371, 1384, 1391}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{14, 46, 47, 31}, {1378, 1394, 1393, 1361}, {{93, 235}, {78, 236}, {78, 247}, {95, 247}}, 0x00, 10, {0, 0}},
            {{31, 47, 13, 32}, {1379, 1360, 1394, 1378}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{11, 36, 34, 9}, {1356, 1381, 1383, 1358}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{26, 39, 40, 27}, {1374, 1387, 1386, 1373}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{45, 10, 8, 17}, {1364, 1355, 1357, 1392}, {{76, 223}, {92, 221}, {92, 227}, {77, 227}}, 0x00, 10, {0, 0}},
            {{39, 26, 19, 12}, {1359, 1366, 1373, 1386}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{40, 35, 20, 27}, {1374, 1367, 1382, 1387}, {{56, 252}, {61, 216}, {68, 221}, {63, 252}}, 0x00, 10, {0, 0}},
            {{39, 12, 35, 40}, {1387, 1382, 1359, 1386}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 23, 28, 43}, {1390, 1375, 1370, 1389}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{42, 43, 44, 41}, {1388, 1391, 1390, 1389}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{42, 41, 24, 23}, {1370, 1371, 1388, 1389}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{43, 28, 37, 44}, {1391, 1384, 1375, 1390}, {{47, 225}, {55, 207}, {59, 214}, {50, 228}}, 0x00, 10, {0, 0}},
            {{36, 16, 46, 33}, {1380, 1393, 1363, 1383}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{16, 13, 47, 46}, {1393, 1394, 1360, 1363}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{33, 45, 34, 36}, {1383, 1381, 1392, 1380}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 49, 25, 48}, {1395, 1372, 1396, 1397}, {{95, 216}, {95, 213}, {91, 213}, {92, 216}}, 0x00, 10, {0, 0}},
            {{49, 17, 35, 25}, {1372, 1382, 1364, 1396}, {{68, 253}, {68, 221}, {76, 223}, {74, 253}}, 0x00, 10, {0, 0}},
            {{50, 45, 17, 49}, {1396, 1364, 1392, 1397}, {{95, 213}, {91, 213}, {92, 216}, {95, 216}}, 0x00, 10, {0, 0}},
            {{48, 25, 35, 12}, {1359, 1382, 1372, 1395}, {{91, 213}, {92, 216}, {95, 216}, {95, 213}}, 0x00, 10, {0, 0}},
            {{50, 48, 12, 45}, {1392, 1359, 1395, 1397}, {{92, 216}, {95, 216}, {95, 213}, {91, 213}}, 0x00, 10, {0, 0}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 1404, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 4, .copy_in_count = 0,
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
            {{6, 4, 3, 1}, {1405, 1407, 1408, 1410}},
            {{5, 7, 0, 2}, {1406, 1404, 1411, 1409}},
            {{5, 6, 1, 7}, {1411, 1405, 1410, 1409}},
            {{2, 0, 3, 4}, {1408, 1407, 1404, 1406}},
            {{5, 2, 4, 6}, {1410, 1408, 1406, 1409}},
            {{9, 10, 14, 13}, {1417, 1418, 1414, 1413}},
            {{1, 9, 11, 7}, {1411, 1415, 1413, 1405}},
            {{1, 3, 10, 9}, {1413, 1414, 1407, 1405}},
            {{10, 3, 0, 8}, {1412, 1404, 1407, 1414}},
            {{7, 11, 8, 0}, {1404, 1412, 1415, 1411}},
            {{15, 11, 9, 13}, {1417, 1413, 1415, 1419}},
            {{11, 15, 12, 8}, {1412, 1416, 1419, 1415}},
            {{8, 12, 14, 10}, {1414, 1418, 1416, 1412}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-1996, 3680, 4231}, 0},
    },
    /* node 26: type 1, parent 25, next sibling -1, first child -1, next root -1 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 60, .normal_base = 1420, .group_count_a = 4, .group_count_b = 3, .copy_out_count = 0, .copy_in_count = 10,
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
            {{0, 27, 31, 34}, {1442, 1445, 1447}, {0, 0}, {{50, 227}, {58, 229}, {63, 223}}, 0x00, 10},
            {{0, 28, 31, 27}, {1443, 1445, 1442}, {0, 0}, {{54, 237}, {59, 231}, {57, 232}}, 0x00, 10},
            {{0, 30, 23, 32}, {1444, 1438, 1446}, {0, 0}, {{48, 247}, {48, 245}, {50, 245}}, 0x00, 10},
            {{0, 2, 41, 64}, {1460, 1464, 1061}, {0, 0}, {{31, 182}, {9, 183}, {9, 168}}, 0x00, 12},
            {{0, 8, 11, 12}, {1425, 1428, 1429}, {0, 0}, {{77, 226}, {78, 242}, {94, 231}}, 0x00, 10},
            {{0, 32, 20, 21}, {1446, 1435, 1436}, {0, 0}, {{53, 220}, {58, 224}, {60, 225}}, 0x00, 10},
            {{0, 4, 41, 7}, {1456, 1456, 1456}, {0, 0}, {{3, 173}, {1, 173}, {3, 174}}, 0x00, 12},
            {{0, 32, 23, 34}, {1446, 1438, 1447}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 39, 38, 18}, {1452, 1451, 1434}, {0, 0}, {{96, 225}, {93, 226}, {93, 222}}, 0x00, 10},
            {{0, 15, 18, 38}, {1432, 1434, 1451}, {0, 0}, {{78, 243}, {57, 243}, {61, 234}}, 0x00, 10},
            {{0, 21, 7, 30}, {1436, 1424, 1444}, {0, 0}, {{61, 220}, {66, 195}, {59, 208}}, 0x00, 10},
            {{0, 7, 41, 30}, {1424, 1453, 1444}, {0, 0}, {{68, 197}, {56, 194}, {59, 208}}, 0x00, 10},
            {{0, 37, 10, 13}, {1450, 1427, 1430}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 4, 63, 64}, {1461, 1060, 1061}, {0, 0}, {{31, 183}, {31, 167}, {9, 167}}, 0x00, 12},
            {{0, 20, 14, 21}, {1435, 1431, 1436}, {0, 0}, {{97, 222}, {96, 225}, {93, 226}}, 0x00, 10},
            {{0, 35, 38, 39}, {1448, 1451, 1452}, {0, 0}, {{48, 247}, {48, 245}, {50, 245}}, 0x00, 10},
            {{0, 21, 30, 32}, {1436, 1444, 1446}, {0, 0}, {{48, 247}, {48, 245}, {50, 245}}, 0x00, 10},
            {{0, 26, 24, 22}, {1441, 1439, 1437}, {0, 0}, {{97, 211}, {92, 212}, {94, 208}}, 0x00, 10},
            {{0, 13, 12, 16}, {1430, 1429, 1433}, {0, 0}, {{97, 230}, {95, 236}, {93, 237}}, 0x00, 10},
            {{0, 1, 62, 61}, {1459, 1059, 1058}, {0, 0}, {{16, 188}, {3, 168}, {30, 168}}, 0x00, 12},
            {{0, 60, 0, 47}, {1057, 1458, 1465}, {0, 0}, {{15, 169}, {18, 184}, {2, 183}}, 0x00, 12},
            {{0, 60, 63, 4}, {1057, 1060, 1461}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 64, 65, 2}, {1061, 1062, 1460}, {0, 0}, {{9, 168}, {31, 168}, {31, 182}}, 0x00, 12},
            {{0, 64, 41, 4}, {1061, 1464, 1461}, {0, 0}, {{9, 167}, {9, 182}, {31, 183}}, 0x00, 12},
            {{0, 4, 0, 60}, {1461, 1458, 1057}, {0, 0}, {{31, 182}, {10, 182}, {9, 168}}, 0x00, 12},
            {{0, 38, 35, 15}, {1451, 1448, 1432}, {0, 0}, {{61, 234}, {77, 231}, {78, 243}}, 0x00, 10},
            {{0, 28, 24, 26}, {1443, 1439, 1441}, {0, 0}, {{93, 222}, {97, 222}, {96, 225}}, 0x00, 10},
            {{0, 19, 1, 2}, {1455, 1455, 1455}, {0, 0}, {{0, 180}, {0, 180}, {0, 180}}, 0x00, 12},
            {{0, 1, 19, 62}, {1459, 1463, 1059}, {0, 0}, {{25, 173}, {8, 173}, {9, 187}}, 0x00, 12},
            {{0, 65, 62, 19}, {1062, 1059, 1463}, {0, 0}, {{31, 171}, {2, 170}, {5, 189}}, 0x00, 12},
            {{0, 19, 2, 65}, {1463, 1460, 1062}, {0, 0}, {{6, 183}, {31, 183}, {31, 168}}, 0x00, 12},
            {{0, 61, 60, 47}, {1058, 1057, 1465}, {0, 0}, {{26, 170}, {4, 171}, {18, 182}}, 0x00, 12},
            {{0, 6, 1, 61}, {1462, 1459, 1058}, {0, 0}, {{20, 177}, {10, 176}, {23, 190}}, 0x00, 12},
            {{0, 61, 47, 6}, {1058, 1465, 1462}, {0, 0}, {{12, 174}, {4, 179}, {13, 188}}, 0x00, 12},
            {{0, 24, 41, 2}, {1439, 1453, 1421}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 31, 28, 26}, {1445, 1443, 1441}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 12, 9, 8}, {1429, 1426, 1425}, {0, 0}, {{94, 236}, {92, 224}, {77, 226}}, 0x00, 10},
            {{0, 2, 22, 24}, {1421, 1437, 1439}, {0, 0}, {{47, 255}, {47, 255}, {47, 255}}, 0x00, 10},
            {{0, 34, 23, 27}, {1447, 1438, 1442}, {0, 0}, {{63, 223}, {56, 219}, {50, 227}}, 0x00, 10},
        },
        .prims05 = {
            {{6, 5, 8, 9}, {1426, 1425, 1422, 1423}, {{90, 213}, {76, 224}, {78, 194}, {94, 199}}, 0x00, 10, {0, 0}},
            {{5, 0, 4, 7}, {1456, 1456, 1454, 1454}, {{3, 174}, {3, 173}, {4, 176}, {3, 176}}, 0x00, 12, {0, 0}},
            {{27, 23, 24, 28}, {1443, 1439, 1438, 1442}, {{47, 225}, {49, 216}, {53, 221}, {49, 226}}, 0x00, 10, {0, 0}},
            {{13, 10, 9, 12}, {1429, 1426, 1427, 1430}, {{95, 236}, {95, 225}, {97, 222}, {97, 230}}, 0x00, 10, {0, 0}},
            {{8, 21, 14, 11}, {1428, 1431, 1436, 1425}, {{78, 244}, {62, 240}, {61, 222}, {77, 226}}, 0x00, 10, {0, 0}},
            {{22, 2, 1, 25}, {1440, 1420, 1421, 1437}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
            {{5, 7, 21, 8}, {1425, 1436, 1424, 1422}, {{77, 225}, {61, 225}, {66, 193}, {76, 195}}, 0x00, 10, {0, 0}},
            {{36, 16, 15, 35}, {1448, 1432, 1433, 1449}, {{76, 231}, {76, 239}, {96, 236}, {91, 227}}, 0x00, 10, {0, 0}},
            {{13, 16, 36, 37}, {1450, 1449, 1433, 1430}, {{50, 247}, {50, 245}, {48, 245}, {48, 247}}, 0x00, 10, {0, 0}},
            {{23, 30, 41, 24}, {1439, 1453, 1444, 1438}, {{49, 216}, {53, 193}, {59, 208}, {53, 219}}, 0x00, 10, {0, 0}},
            {{36, 35, 39, 37}, {1450, 1452, 1448, 1449}, {{48, 245}, {48, 247}, {50, 247}, {50, 245}}, 0x00, 10, {0, 0}},
            {{18, 15, 11, 14}, {1431, 1428, 1432, 1434}, {{59, 241}, {79, 243}, {77, 251}, {56, 247}}, 0x00, 10, {0, 0}},
            {{12, 11, 15, 16}, {1433, 1432, 1428, 1429}, {{96, 244}, {78, 248}, {78, 242}, {94, 236}}, 0x00, 10, {0, 0}},
            {{0, 5, 6, 47}, {1457, 1457, 1454, 1454}, {{3, 179}, {0, 180}, {4, 176}, {3, 179}}, 0x00, 12, {0, 0}},
            {{26, 22, 25, 31}, {1445, 1440, 1437, 1441}, {{47, 255}, {47, 255}, {47, 255}, {47, 255}}, 0x00, 10, {0, 0}},
        },
        .prims06 = {
            {{0, 43, 20, 31}, {1487, 1478, 1481}, {0, 0}},
            {{0, 18, 40, 39}, {1477, 1485, 1484}, {0, 0}},
            {{0, 20, 32, 34}, {1466, 1468, 1469}, {0, 0}},
            {{0, 20, 34, 31}, {1466, 1469, 1467}, {0, 0}},
            {{0, 31, 45, 43}, {1481, 1489, 1487}, {0, 0}},
            {{0, 43, 44, 20}, {1487, 1488, 1478}, {0, 0}},
            {{0, 14, 3, 42}, {1475, 1471, 1486}, {0, 0}},
            {{0, 18, 14, 42}, {1477, 1475, 1486}, {0, 0}},
            {{0, 42, 40, 18}, {1486, 1485, 1477}, {0, 0}},
            {{0, 17, 66, 67}, {1476, 1416, 1419}, {0, 0}},
            {{0, 48, 29, 67}, {1490, 1480, 1419}, {0, 0}},
            {{0, 17, 33, 68}, {1476, 1482, 1418}, {0, 0}},
            {{0, 48, 69, 68}, {1490, 1417, 1418}, {0, 0}},
            {{0, 68, 33, 48}, {1418, 1482, 1490}, {0, 0}},
            {{0, 68, 66, 17}, {1418, 1416, 1476}, {0, 0}},
            {{0, 67, 29, 17}, {1419, 1480, 1476}, {0, 0}},
            {{0, 67, 69, 48}, {1419, 1417, 1490}, {0, 0}},
        },
        .prims07 = {
            {{56, 57, 58, 46}, {1497, 1505, 1505, 1497}},
            {{3, 14, 20, 44}, {1488, 1478, 1475, 1471}},
            {{40, 45, 31, 39}, {1484, 1481, 1489, 1485}},
            {{31, 25, 37, 39}, {1484, 1483, 1479, 1481}},
            {{29, 48, 1, 6}, {1472, 1470, 1490, 1480}},
            {{29, 6, 9, 17}, {1476, 1473, 1472, 1480}},
            {{33, 17, 9, 10}, {1474, 1473, 1476, 1482}},
            {{48, 33, 10, 1}, {1470, 1474, 1482, 1490}},
            {{10, 37, 25, 1}, {1470, 1479, 1483, 1474}},
            {{43, 52, 53, 44}, {1495, 1502, 1501, 1494}},
            {{42, 3, 49, 51}, {1500, 1498, 1491, 1493}},
            {{3, 44, 53, 49}, {1498, 1502, 1495, 1491}},
            {{45, 54, 52, 43}, {1494, 1501, 1503, 1496}},
            {{40, 50, 54, 45}, {1496, 1503, 1499, 1492}},
            {{40, 42, 51, 50}, {1499, 1500, 1493, 1492}},
            {{49, 53, 59, 55}, {1513, 1517, 1511, 1507}},
            {{59, 53, 52, 58}, {1516, 1510, 1511, 1517}},
            {{46, 58, 52, 54}, {1512, 1510, 1516, 1506}},
            {{50, 56, 46, 54}, {1512, 1506, 1514, 1508}},
            {{50, 51, 57, 56}, {1514, 1515, 1509, 1508}},
            {{55, 57, 51, 49}, {1507, 1509, 1515, 1513}},
            {{55, 59, 58, 57}, {1505, 1505, 1504, 1504}},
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
