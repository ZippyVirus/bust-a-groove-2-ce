/* BAG1 Strike model: BAG1 PLAYER2/P_STRIA2.DFS child 0 in the BAG2 layout (bag1conv). */
/* Generated once by tools/strike1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 22 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[115];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[46]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group4;
    u32 copy_out[28];
    Bag2Prim06 prims06[70];
    Bag2Prim07 prims07[12];
    Bag2Prim08 prims08[2];
    Bag2Prim09 prims09[4];
    Bag2Prim10 prims10[8];
    Bag2Prim11 prims11[34];
    Bag2Prim17 prims17[6];
    Bag2NodeTransform transform;
} Strike1ModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[10];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group3;
    u32 copy_out[10];
    u32 copy_in[12];
    Bag2Prim08 prims08[22];
    Bag2NodeTransform transform;
} Strike1ModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[3];
    Bag2Prim08 prims08[2];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Strike1ModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[3];
    Bag2Prim08 prims08[2];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Strike1ModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[8];
    u32 copy_in[7];
    Bag2Prim06 prims06[23];
    Bag2Prim07 prims07[6];
    Bag2Prim08 prims08[4];
    Bag2NodeTransform transform;
} Strike1ModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[27]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group4;
    u32 copy_in[8];
    Bag2Prim00 prims00[1];
    Bag2Prim01 prims01[4];
    Bag2Prim04 prims04[13];
    Bag2Prim05 prims05[11];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} Strike1ModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[8];
    u32 copy_in[7];
    Bag2Prim06 prims06[23];
    Bag2Prim07 prims07[6];
    Bag2Prim08 prims08[4];
    Bag2NodeTransform transform;
} Strike1ModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[27]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group4;
    u32 copy_in[8];
    Bag2Prim00 prims00[1];
    Bag2Prim01 prims01[4];
    Bag2Prim04 prims04[13];
    Bag2Prim05 prims05[11];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} Strike1ModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[7];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    u32 copy_out[7];
    Bag2Prim06 prims06[1];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} Strike1ModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group4;
    u32 copy_out[13];
    u32 copy_in[11];
    Bag2Prim06 prims06[10];
    Bag2Prim08 prims08[26];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Strike1ModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group4;
    u32 copy_out[13];
    u32 copy_in[11];
    Bag2Prim06 prims06[10];
    Bag2Prim08 prims08[26];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Strike1ModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[9];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group1;
    u32 copy_out[9];
    u32 copy_in[11];
    Bag2Prim06 prims06[20];
    Bag2NodeTransform transform;
} Strike1ModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[151];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[52]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[57]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group10;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group11;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group12;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group13;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group14;  /* B group */
    u32 copy_in[9];
    Bag2Prim04 prims04[14];
    Bag2Prim05 prims05[21];
    Bag2Prim06 prims06[135];
    Bag2Prim07 prims07[18];
    Bag2Prim08 prims08[76];
    Bag2Prim09 prims09[3];
    Bag2NodeTransform transform;
} Strike1ModelNode12;

/* node 13: type 1, parent 12, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[56];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group9;
    Bag2Prim06 prims06[36];
    Bag2Prim07 prims07[36];
    Bag2NodeTransform transform;
} Strike1ModelNode13;

/* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[28];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[27]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    u32 copy_out[7];
    u32 copy_in[9];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[4];
    Bag2Prim08 prims08[7];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} Strike1ModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[55];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group5;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim04 prims04[6];
    Bag2Prim05 prims05[23];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[4];
    Bag2Prim08 prims08[2];
    Bag2Prim09 prims09[3];
    Bag2NodeTransform transform;
} Strike1ModelNode15;

/* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[36];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[36]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    u32 copy_in[6];
    Bag2Prim06 prims06[28];
    Bag2Prim07 prims07[20];
    Bag2Prim08 prims08[8];
    Bag2NodeTransform transform;
} Strike1ModelNode16;

/* node 17: type 0, parent 16, next sibling -1, first child -1, next root -1 */
typedef Bag2Node0 Strike1ModelNode17;

/* node 18: type 1, parent 9, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[28];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[27]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    u32 copy_out[7];
    u32 copy_in[9];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[4];
    Bag2Prim08 prims08[7];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} Strike1ModelNode18;

/* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[17];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group5;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[15];
    Bag2Prim07 prims07[4];
    Bag2Prim08 prims08[6];
    Bag2Prim09 prims09[3];
    Bag2NodeTransform transform;
} Strike1ModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[36];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[36]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    u32 copy_in[6];
    Bag2Prim06 prims06[28];
    Bag2Prim07 prims07[20];
    Bag2Prim08 prims08[8];
    Bag2NodeTransform transform;
} Strike1ModelNode20;

/* node 21: type 0, parent 20, next sibling -1, first child -1, next root -1 */
typedef Bag2Node0 Strike1ModelNode21;

/* node 22: type 1, parent -1, next sibling -1, first child 23, next root 29 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[49];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[49]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[42];
    Bag2Prim07 prims07[30];
    Bag2NodeTransform transform;
} Strike1ModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[49];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[33]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[33]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    u32 copy_in[6];
    Bag2Prim06 prims06[32];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[10];
    Bag2Prim09 prims09[25];
    Bag2NodeTransform transform;
} Strike1ModelNode23;

/* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[44];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[44]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[38];
    Bag2Prim07 prims07[27];
    Bag2NodeTransform transform;
} Strike1ModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[44];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    u32 copy_in[6];
    Bag2Prim06 prims06[30];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[8];
    Bag2Prim09 prims09[22];
    Bag2NodeTransform transform;
} Strike1ModelNode25;

/* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    Bag2Prim10 prims10[8];
    Bag2Prim11 prims11[32];
    Bag2NodeTransform transform;
} Strike1ModelNode26;

/* node 27: type 1, parent 26, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    Bag2Prim10 prims10[8];
    Bag2Prim11 prims11[32];
    Bag2NodeTransform transform;
} Strike1ModelNode27;

/* node 28: type 1, parent 27, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[17];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;  /* B group */
    Bag2Prim06 prims06[2];
    Bag2Prim07 prims07[14];
    Bag2NodeTransform transform;
} Strike1ModelNode28;

/* node 29: type 4, parent -1, next sibling -1, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[11];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Strike1ModelNode29;

/* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Strike1ModelNode30;

/* node 31: type 4, parent 29, next sibling 32, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1ModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1ModelNode32;

/* node 33: type 4, parent 32, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Strike1ModelNode33;

/* node 34: type 4, parent 31, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Strike1ModelNode34;

/* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Strike1ModelNode35;

/* node 36: type 4, parent 35, next sibling 37, first child 42, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1ModelNode36;

/* node 37: type 4, parent 35, next sibling 38, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1ModelNode37;

/* node 38: type 4, parent 35, next sibling -1, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[26];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Strike1ModelNode38;

/* node 39: type 4, parent 38, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Strike1ModelNode39;

/* node 40: type 4, parent 37, next sibling -1, first child 41, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1ModelNode40;

/* node 41: type 4, parent 40, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Strike1ModelNode41;

/* node 42: type 4, parent 36, next sibling -1, first child 43, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1ModelNode42;

/* node 43: type 4, parent 42, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Strike1ModelNode43;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[44];
    Strike1ModelNode00 node00;
    Strike1ModelNode01 node01;
    Strike1ModelNode02 node02;
    Strike1ModelNode03 node03;
    Strike1ModelNode04 node04;
    Strike1ModelNode05 node05;
    Strike1ModelNode06 node06;
    Strike1ModelNode07 node07;
    Strike1ModelNode08 node08;
    Strike1ModelNode09 node09;
    Strike1ModelNode10 node10;
    Strike1ModelNode11 node11;
    Strike1ModelNode12 node12;
    Strike1ModelNode13 node13;
    Strike1ModelNode14 node14;
    Strike1ModelNode15 node15;
    Strike1ModelNode16 node16;
    Strike1ModelNode17 node17;
    Strike1ModelNode18 node18;
    Strike1ModelNode19 node19;
    Strike1ModelNode20 node20;
    Strike1ModelNode21 node21;
    Strike1ModelNode22 node22;
    Strike1ModelNode23 node23;
    Strike1ModelNode24 node24;
    Strike1ModelNode25 node25;
    Strike1ModelNode26 node26;
    Strike1ModelNode27 node27;
    Strike1ModelNode28 node28;
    Strike1ModelNode29 node29;
    Strike1ModelNode30 node30;
    Strike1ModelNode31 node31;
    Strike1ModelNode32 node32;
    Strike1ModelNode33 node33;
    Strike1ModelNode34 node34;
    Strike1ModelNode35 node35;
    Strike1ModelNode36 node36;
    Strike1ModelNode37 node37;
    Strike1ModelNode38 node38;
    Strike1ModelNode39 node39;
    Strike1ModelNode40 node40;
    Strike1ModelNode41 node41;
    Strike1ModelNode42 node42;
    Strike1ModelNode43 node43;
} Strike1Model;
_Static_assert(sizeof(Strike1Model) == 61068, "Strike1Model: model block size");

const Strike1Model strike1_model = {
    .node_count = 44,
    .links = {
        {-1, -1, 1, 22}, {0, 2, 8, -1}, {0, 3, 6, -1}, {0, -1, 4, -1}, {3, -1, 5, -1},
        {4, -1, -1, -1}, {2, -1, 7, -1}, {6, -1, -1, -1}, {1, -1, 9, -1}, {8, 10, 18, -1},
        {8, 11, 14, -1}, {8, -1, 12, -1}, {11, -1, 13, -1}, {12, -1, -1, -1}, {10, -1, 15, -1},
        {14, -1, 16, -1}, {15, -1, 17, -1}, {16, -1, -1, -1}, {9, -1, 19, -1}, {18, -1, 20, -1},
        {19, -1, 21, -1}, {20, -1, -1, -1}, {-1, -1, 23, 29}, {22, -1, 24, -1}, {23, -1, 25, -1},
        {24, -1, 26, -1}, {25, -1, 27, -1}, {26, -1, 28, -1}, {27, -1, -1, -1}, {-1, -1, 30, -1},
        {29, 31, 35, -1}, {29, 32, 34, -1}, {29, -1, 33, -1}, {32, -1, -1, -1}, {31, -1, -1, -1},
        {30, -1, 36, -1}, {35, 37, 42, -1}, {35, 38, 40, -1}, {35, -1, 39, -1}, {38, -1, -1, -1},
        {37, -1, 41, -1}, {40, -1, -1, -1}, {36, -1, 43, -1}, {42, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 22 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 115, .normal_base = 0, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 28, .copy_in_count = 0,
            .prim_count = {[6] = 70, [7] = 12, [8] = 2, [9] = 4, [10] = 8, [11] = 34, [17] = 6},
            .bbox = {
                {-6249, -3790, -3471, 0}, {6249, 3790, 3471, 0}, {-6249, -3790, -3471, 0},
                {6249, -3790, -3471, 0}, {-6249, -3790, 3471, 0}, {-6249, 3790, -3471, 0},
            },
        },
        .vertices = {
            {4810, 3551, -3472, 0}, {4810, 2883, -148, 0}, {5767, 2883, -148, 0},
            {5767, 3551, -3472, 0}, {4810, 1725, -3472, 0}, {5767, 1725, -3472, 0},
            {5767, 1196, -149, 0}, {5986, 3791, 32, 0}, {4591, 3791, 32, 0}, {4591, 3535, 1291, 0},
            {5986, 3535, 1291, 0}, {4591, 3394, -148, 0}, {4810, 1197, -148, 0},
            {4591, 1198, 1291, 0}, {4591, 1197, -148, 0}, {5986, 1198, 1291, 0},
            {5986, 1197, -148, 0}, {5986, 3754, 212, 0}, {4591, 3754, 212, 0}, {4591, 3541, 317, 0},
            {5986, 3541, 317, 0}, {5986, 3394, -148, 0}, {5767, 1549, -2465, 0},
            {4810, 1549, -2465, 0}, {-3842, -1608, -1951, 0}, {-529, -2781, -1583, 0},
            {-3162, 1479, 1952, 0}, {-3448, 2132, -106, 0}, {-6012, 1201, 1669, 0},
            {-5293, 1201, 1812, 0}, {-5903, -3791, 1348, 0}, {-3825, 1857, -415, 0},
            {-3844, -827, -2631, 0}, {-771, -1400, -3170, 0}, {-966, 2179, -1637, 0},
            {-2026, -1359, -3205, 0}, {-2331, -2822, -2881, 0}, {-1534, 700, 3072, 0},
            {-2468, 848, 3042, 0}, {-2460, 1204, 2795, 0}, {-3533, 1209, 1857, 0},
            {-2744, -1191, 2804, 0}, {-6250, 1196, -149, 0}, {-4675, -3791, 1348, 0},
            {-6250, 1200, 1160, 0}, {-5289, -3791, 1564, 0}, {-3984, -710, 1572, 0},
            {-4155, -433, -608, 0}, {-5289, -3791, -274, 0}, {-5903, -3791, -71, 0},
            {-4675, -3791, -71, 0}, {-5767, 1549, -2465, 0}, {-4810, 1549, -2465, 0},
            {3842, -1608, -1951, 0}, {529, -2781, -1583, 0}, {3162, 1479, 1952, 0},
            {3448, 2132, -106, 0}, {6012, 1201, 1669, 0}, {5293, 1201, 1812, 0},
            {5903, -3791, 1348, 0}, {211, -3469, -49, 0}, {3825, 1857, -415, 0},
            {3844, -827, -2631, 0}, {771, -1400, -3170, 0}, {966, 2179, -1637, 0},
            {2026, -1359, -3205, 0}, {2331, -2822, -2881, 0}, {476, -2751, 2534, 0},
            {1534, 700, 3072, 0}, {2468, 848, 3042, 0}, {2460, 1204, 2795, 0},
            {3533, 1209, 1857, 0}, {2744, -1191, 2804, 0}, {610, -3453, 1740, 0},
            {6250, 1196, -149, 0}, {4675, -3791, 1348, 0}, {6250, 1200, 1160, 0},
            {5289, -3791, 1564, 0}, {3984, -710, 1572, 0}, {4155, -433, -608, 0},
            {5289, -3791, -274, 0}, {5903, -3791, -71, 0}, {4675, -3791, -71, 0},
            {0, 2501, -1147, 0}, {0, 546, 3472, 0}, {0, -897, -2615, 0}, {-211, -3469, -49, 0},
            {-476, -2751, 2534, 0}, {-610, -3453, 1740, 0}, {-3743, 1201, 1597, 0},
            {-3939, 1231, -335, 0}, {3743, 1201, 1597, 0}, {3939, 1231, -335, 0},
            {-4810, 3551, -3472, 0}, {-4810, 2883, -148, 0}, {-5767, 2883, -148, 0},
            {-5767, 3551, -3472, 0}, {-4810, 1725, -3472, 0}, {-5767, 1725, -3472, 0},
            {-5767, 1196, -149, 0}, {-5986, 3791, 32, 0}, {-4591, 3791, 32, 0},
            {-4591, 3535, 1291, 0}, {-5986, 3535, 1291, 0}, {-4591, 3394, -148, 0},
            {-4810, 1197, -148, 0}, {-4591, 1198, 1291, 0}, {-4591, 1197, -148, 0},
            {-5986, 1198, 1291, 0}, {-5986, 1197, -148, 0}, {-5986, 3754, 212, 0},
            {-4591, 3754, 212, 0}, {-4591, 3541, 317, 0}, {-5986, 3541, 317, 0},
            {-5986, 3394, -148, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 46}, {
            {-5264, -1816, -2065, 0}, {4012, -3132, -3061, 0}, {-3736, 3610, 2877, 0},
            {-3077, 5062, -429, 0}, {-4432, 3771, -1189, 0}, {-4630, 640, -3664, 0},
            {2200, -215, -5513, 0}, {-576, 3395, -4839, 0}, {-673, 752, -5853, 0},
            {-962, -2516, -5293, 0}, {-566, 361, 5901, 0}, {-1679, 1100, 5590, 0},
            {-1590, 3357, 4634, 0}, {-4577, 2188, 3088, 0}, {-2354, -1650, 5197, 0},
            {1440, -661, 5724, 0}, {-5866, 119, -923, 0}, {5264, -1816, -2065, 0},
            {-4012, -3132, -3061, 0}, {3736, 3610, 2877, 0}, {3077, 5062, -429, 0},
            {-1940, -5025, -2501, 0}, {4432, 3771, -1189, 0}, {4630, 640, -3664, 0},
            {-2200, -215, -5513, 0}, {576, 3395, -4839, 0}, {673, 752, -5853, 0},
            {962, -2516, -5293, 0}, {700, -2307, 5428, 0}, {566, 361, 5901, 0},
            {1679, 1100, 5590, 0}, {1590, 3357, 4634, 0}, {4577, 2188, 3088, 0},
            {2354, -1650, 5197, 0}, {809, -5162, 2824, 0}, {-1440, -661, 5724, 0},
            {5024, -517, -3126, 0}, {-3421, -1732, -4536, 0}, {0, 2392, -5436, 0},
            {0, -1479, 5752, 0}, {0, -2344, -5457, 0}, {1940, -5025, -2501, 0},
            {-700, -2307, 5428, 0}, {-809, -5162, 2824, 0}, {-4304, 4093, -44, 0},
            {2121, 5310, -1606, 0},
        } },
        .group1 = { {{12, 12, 12, 0}, 30}, {
            {-4734, -427, 5636, 0}, {-28, -344, 7365, 0}, {-4998, -4371, 3206, 0},
            {-7311, -521, -793, 0}, {3369, -6098, 2413, 0}, {-7184, -440, 1596, 0},
            {419, -2919, 6757, 0}, {1788, -821, 7105, 0}, {6846, -1090, -2510, 0},
            {0, -4617, -5748, 0}, {-4681, -5230, -2257, 0}, {4997, -4848, -2425, 0},
            {-3695, -2445, -5893, 0}, {4246, -2150, -5631, 0}, {4734, -427, 5636, 0},
            {28, -344, 7365, 0}, {4998, -4371, 3206, 0}, {7311, -521, -793, 0},
            {-3369, -6098, 2413, 0}, {7184, -440, 1596, 0}, {-419, -2919, 6757, 0},
            {-1788, -821, 7105, 0}, {-6846, -1090, -2510, 0}, {4681, -5230, -2257, 0},
            {-4997, -4848, -2425, 0}, {3695, -2445, -5893, 0}, {-4246, -2150, -5631, 0},
            {-3323, 5327, 3865, 0}, {6792, -413, -2839, 0}, {3323, 5327, 3865, 0},
        } },
        .group2 = { {{25, 25, 25, 0}, 14}, {
            {-3736, 3611, 2877, 0}, {-3077, 5062, -429, 0}, {-4432, 3771, -1189, 0},
            {-4577, 2188, 3088, 0}, {1440, -661, 5724, 0}, {3736, 3611, 2877, 0},
            {3077, 5062, -429, 0}, {4432, 3771, -1189, 0}, {4577, 2188, 3088, 0},
            {-1440, -661, 5724, 0}, {-2677, 4291, 3113, 0}, {-4304, 4093, -44, 0},
            {2677, 4291, 3113, 0}, {4304, 4093, -44, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 24}, {
            {-3736, 3611, 2877, 0}, {-3077, 5062, -429, 0}, {-4432, 3771, -1189, 0},
            {-397, 2341, -3337, 0}, {-390, 249, 4070, 0}, {-1096, 2315, 3196, 0},
            {-4577, 2188, 3088, 0}, {1440, -661, 5724, 0}, {3958, -1363, -4213, 0},
            {3736, 3611, 2877, 0}, {3077, 5062, -429, 0}, {4432, 3771, -1189, 0},
            {397, 2341, -3337, 0}, {390, 249, 4070, 0}, {1096, 2315, 3196, 0},
            {4577, 2188, 3088, 0}, {-1440, -661, 5724, 0}, {-3715, -1401, -4417, 0},
            {0, 1649, -3749, 0}, {0, -1020, 3967, 0}, {-2677, 4291, 3113, 0}, {-4304, 4093, -44, 0},
            {2677, 4291, 3113, 0}, {4304, 4093, -44, 0},
        } },
        .group4 = { {{144, 74, 32, 0}, 12}, {
            {-2577, 2490, 1984, 0}, {-2122, 3491, -296, 0}, {-397, 2341, -3337, 0},
            {-390, 249, 4070, 0}, {-1096, 2315, 3196, 0}, {2577, 2490, 1984, 0},
            {2122, 3491, -296, 0}, {397, 2341, -3337, 0}, {390, 249, 4070, 0},
            {1096, 2315, 3196, 0}, {0, 1649, -3749, 0}, {0, -1020, 3967, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(84, 84), BAG2_COPY_OUT(37, 37), BAG2_COPY_OUT(39, 39),
            BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(27, 27), BAG2_COPY_OUT(34, 34),
            BAG2_COPY_OUT(83, 83), BAG2_COPY_OUT(64, 64), BAG2_COPY_OUT(56, 56),
            BAG2_COPY_OUT(55, 55), BAG2_COPY_OUT(70, 70), BAG2_COPY_OUT(68, 68),
            BAG2_COPY_OUT(72, 72), BAG2_COPY_OUT(73, 73), BAG2_COPY_OUT(60, 60),
            BAG2_COPY_OUT(54, 54), BAG2_COPY_OUT(66, 66), BAG2_COPY_OUT(53, 53),
            BAG2_COPY_OUT(79, 79), BAG2_COPY_OUT(78, 78), BAG2_COPY_OUT(41, 41),
            BAG2_COPY_OUT(88, 88), BAG2_COPY_OUT(86, 86), BAG2_COPY_OUT(25, 25),
            BAG2_COPY_OUT(36, 36), BAG2_COPY_OUT(24, 24), BAG2_COPY_OUT(47, 47),
            BAG2_COPY_OUT(46, 46),
        },
        .prims06 = {
            {{0, 92, 61, 62}, {45, 22, 23}, {0, 0}},
            {{0, 90, 47, 32}, {44, 16, 5}, {0, 0}},
            {{0, 83, 33, 85}, {38, 6, 40}, {0, 0}},
            {{0, 32, 47, 24}, {5, 16, 0}, {0, 0}},
            {{0, 31, 32, 34}, {4, 5, 7}, {0, 0}},
            {{0, 33, 35, 36}, {6, 8, 9}, {0, 0}},
            {{0, 33, 25, 85}, {6, 1, 40}, {0, 0}},
            {{0, 25, 33, 36}, {1, 6, 9}, {0, 0}},
            {{0, 33, 83, 34}, {6, 38, 7}, {0, 0}},
            {{0, 35, 32, 36}, {8, 5, 9}, {0, 0}},
            {{0, 24, 36, 32}, {0, 9, 5}, {0, 0}},
            {{0, 33, 34, 35}, {6, 7, 8}, {0, 0}},
            {{0, 86, 85, 25}, {41, 40, 1}, {0, 0}},
            {{0, 35, 34, 32}, {8, 7, 5}, {0, 0}},
            {{0, 82, 79, 78}, {70, 68, 67}, {0, 0}},
            {{0, 57, 76, 59}, {60, 65, 62}, {0, 0}},
            {{0, 69, 67, 68}, {30, 28, 29}, {0, 0}},
            {{0, 87, 37, 84}, {42, 10, 39}, {0, 0}},
            {{0, 38, 39, 37}, {11, 12, 10}, {0, 0}},
            {{0, 37, 87, 38}, {10, 42, 11}, {0, 0}},
            {{0, 87, 88, 41}, {42, 43, 14}, {0, 0}},
            {{0, 38, 87, 41}, {11, 42, 14}, {0, 0}},
            {{0, 80, 81, 22}, {55, 69, 71}, {0, 0}},
            {{0, 80, 22, 23}, {55, 71, 72}, {0, 0}},
            {{0, 27, 31, 34}, {3, 4, 7}, {0, 0}},
            {{0, 50, 48, 49}, {57, 55, 56}, {0, 0}},
            {{0, 68, 70, 69}, {29, 31, 30}, {0, 0}},
            {{0, 23, 82, 80}, {72, 70, 55}, {0, 0}},
            {{0, 77, 75, 78}, {66, 64, 67}, {0, 0}},
            {{0, 82, 23, 79}, {70, 72, 68}, {0, 0}},
            {{0, 30, 45, 43}, {48, 52, 50}, {0, 0}},
            {{0, 47, 90, 52}, {54, 74, 59}, {0, 0}},
            {{0, 74, 22, 81}, {63, 71, 69}, {0, 0}},
            {{0, 78, 91, 58}, {67, 75, 61}, {0, 0}},
            {{0, 78, 75, 82}, {67, 64, 70}, {0, 0}},
            {{0, 23, 92, 79}, {37, 45, 36}, {0, 0}},
            {{0, 75, 77, 59}, {64, 66, 62}, {0, 0}},
            {{0, 78, 58, 77}, {67, 61, 66}, {0, 0}},
            {{0, 87, 84, 67}, {42, 39, 28}, {0, 0}},
            {{0, 81, 80, 82}, {69, 55, 70}, {0, 0}},
            {{0, 50, 43, 46}, {57, 50, 53}, {0, 0}},
            {{0, 29, 89, 46}, {47, 73, 53}, {0, 0}},
            {{0, 49, 51, 42}, {56, 58, 49}, {0, 0}},
            {{0, 47, 52, 50}, {54, 59, 57}, {0, 0}},
            {{0, 48, 50, 52}, {55, 57, 59}, {0, 0}},
            {{0, 52, 51, 48}, {59, 58, 55}, {0, 0}},
            {{0, 84, 68, 67}, {39, 29, 28}, {0, 0}},
            {{0, 30, 44, 28}, {48, 51, 46}, {0, 0}},
            {{0, 64, 61, 56}, {25, 22, 20}, {0, 0}},
            {{0, 46, 47, 50}, {53, 54, 57}, {0, 0}},
            {{0, 46, 43, 45}, {53, 50, 52}, {0, 0}},
            {{0, 45, 29, 46}, {52, 47, 53}, {0, 0}},
            {{0, 51, 49, 48}, {58, 56, 55}, {0, 0}},
            {{0, 32, 31, 90}, {5, 4, 44}, {0, 0}},
            {{0, 85, 86, 60}, {40, 41, 21}, {0, 0}},
            {{0, 62, 79, 92}, {23, 36, 45}, {0, 0}},
            {{0, 85, 63, 83}, {40, 24, 38}, {0, 0}},
            {{0, 53, 79, 62}, {17, 36, 23}, {0, 0}},
            {{0, 64, 62, 61}, {25, 23, 22}, {0, 0}},
            {{0, 66, 65, 63}, {27, 26, 24}, {0, 0}},
            {{0, 85, 54, 63}, {40, 18, 24}, {0, 0}},
            {{0, 66, 63, 54}, {27, 24, 18}, {0, 0}},
            {{0, 64, 83, 63}, {25, 38, 24}, {0, 0}},
            {{0, 66, 62, 65}, {27, 23, 26}, {0, 0}},
            {{0, 62, 66, 53}, {23, 27, 17}, {0, 0}},
            {{0, 65, 64, 63}, {26, 25, 24}, {0, 0}},
            {{0, 54, 85, 60}, {18, 40, 21}, {0, 0}},
            {{0, 62, 64, 65}, {23, 25, 26}, {0, 0}},
            {{0, 72, 67, 69}, {33, 28, 30}, {0, 0}},
            {{0, 72, 73, 67}, {33, 34, 28}, {0, 0}},
        },
        .prims07 = {
            {{70, 55, 71, 69}, {30, 32, 19, 31}},
            {{39, 38, 40, 26}, {2, 13, 11, 12}},
            {{40, 38, 41, 46}, {15, 14, 11, 13}},
            {{59, 81, 82, 75}, {64, 70, 69, 62}},
            {{45, 30, 28, 29}, {47, 46, 48, 52}},
            {{74, 81, 59, 76}, {65, 62, 69, 63}},
            {{77, 58, 57, 59}, {62, 60, 61, 66}},
            {{42, 44, 30, 49}, {56, 48, 51, 49}},
            {{30, 43, 50, 49}, {56, 57, 50, 48}},
            {{71, 78, 72, 69}, {30, 33, 35, 32}},
            {{86, 88, 73, 60}, {21, 34, 43, 41}},
            {{87, 67, 73, 88}, {43, 34, 28, 42}},
        },
        .prims08 = {
            {{0, 40, 46, 89}, {79, 80, 86}, {96, 97, 110}, {{237, 249}, {236, 252}, {236, 249}}, 0x20, 0},
            {{0, 91, 78, 71}, {88, 85, 84}, {112, 106, 105}, {{236, 249}, {236, 252}, {237, 249}}, 0x20, 0},
        },
        .prims09 = {
            {{26, 40, 31, 27}, {77, 78, 79, 76}, {91, 92, 96, 90}, {{227, 248}, {225, 248}, {237, 249}, {237, 249}}, 0x20, 0, {0, 0}},
            {{89, 90, 31, 40}, {79, 78, 87, 86}, {96, 92, 111, 110}, {{237, 249}, {225, 248}, {226, 249}, {236, 249}}, 0x20, 0, {0, 0}},
            {{91, 71, 61, 92}, {89, 83, 84, 88}, {113, 101, 105, 112}, {{226, 249}, {225, 248}, {237, 249}, {236, 249}}, 0x20, 0, {0, 0}},
            {{55, 56, 61, 71}, {84, 83, 82, 81}, {105, 101, 100, 99}, {{237, 249}, {225, 248}, {227, 248}, {237, 249}}, 0x20, 0, {0, 0}},
        },
        .prims10 = {
            {{0, 19, 9, 13}, {127, 127, 127, 0}, {{143, 5}, {134, 5}, {134, 24}}, 0x00, 8},
            {{0, 20, 21, 16}, {127, 127, 127, 0}, {{143, 5}, {147, 7}, {147, 24}}, 0x00, 8},
            {{0, 3, 5, 22}, {127, 127, 127, 0}, {{176, 1}, {176, 17}, {167, 19}}, 0x00, 8},
            {{0, 23, 4, 0}, {127, 127, 127, 0}, {{167, 19}, {176, 17}, {176, 1}}, 0x00, 8},
            {{0, 109, 114, 113}, {127, 127, 127, 0}, {{147, 24}, {147, 7}, {143, 6}}, 0x00, 9},
            {{0, 106, 102, 112}, {127, 127, 127, 0}, {{134, 24}, {134, 6}, {143, 6}}, 0x00, 9},
            {{0, 51, 98, 96}, {127, 127, 127, 0}, {{166, 19}, {175, 17}, {175, 3}}, 0x00, 9},
            {{0, 93, 97, 52}, {127, 127, 127, 0}, {{175, 3}, {175, 17}, {166, 19}}, 0x00, 9},
        },
        .prims11 = {
            {{12, 1, 11, 14}, {127, 127, 127, 0}, {{156, 46}, {156, 60}, {154, 57}, {154, 46}}, 0x00, 8, {0, 0}},
            {{18, 19, 11, 8}, {127, 127, 127, 0}, {{145, 3}, {147, 7}, {143, 5}, {143, 3}}, 0x00, 8, {0, 0}},
            {{17, 7, 21, 20}, {127, 127, 127, 0}, {{143, 5}, {147, 7}, {145, 3}, {143, 3}}, 0x00, 8, {0, 0}},
            {{10, 20, 16, 15}, {127, 127, 127, 0}, {{134, 24}, {147, 24}, {143, 5}, {134, 5}}, 0x00, 8, {0, 0}},
            {{13, 9, 10, 15}, {127, 127, 127, 0}, {{175, 43}, {175, 29}, {160, 29}, {160, 43}}, 0x00, 8, {0, 0}},
            {{21, 7, 8, 11}, {127, 127, 127, 0}, {{156, 63}, {156, 60}, {150, 60}, {150, 63}}, 0x00, 8, {0, 0}},
            {{10, 9, 19, 20}, {127, 127, 127, 0}, {{156, 53}, {150, 53}, {150, 63}, {156, 63}}, 0x00, 8, {0, 0}},
            {{18, 8, 7, 17}, {127, 127, 127, 0}, {{150, 60}, {150, 63}, {156, 63}, {156, 60}}, 0x00, 8, {0, 0}},
            {{19, 18, 17, 20}, {127, 127, 127, 0}, {{156, 63}, {156, 60}, {150, 60}, {150, 63}}, 0x00, 8, {0, 0}},
            {{2, 6, 16, 21}, {127, 127, 127, 0}, {{156, 60}, {156, 46}, {154, 46}, {154, 57}}, 0x00, 8, {0, 0}},
            {{2, 21, 11, 1}, {127, 127, 127, 0}, {{151, 57}, {150, 60}, {156, 60}, {154, 57}}, 0x00, 8, {0, 0}},
            {{12, 23, 0, 1}, {127, 127, 127, 0}, {{147, 10}, {176, 1}, {167, 19}, {147, 24}}, 0x00, 8, {0, 0}},
            {{11, 19, 13, 14}, {127, 127, 127, 0}, {{147, 24}, {134, 24}, {143, 5}, {147, 7}}, 0x00, 8, {0, 0}},
            {{3, 2, 1, 0}, {127, 127, 127, 0}, {{156, 63}, {156, 51}, {150, 51}, {150, 63}}, 0x00, 8, {0, 0}},
            {{5, 4, 23, 22}, {127, 127, 127, 0}, {{150, 49}, {155, 49}, {155, 60}, {150, 60}}, 0x00, 8, {0, 0}},
            {{5, 3, 0, 4}, {127, 127, 127, 0}, {{160, 44}, {160, 29}, {175, 29}, {175, 44}}, 0x00, 8, {0, 0}},
            {{6, 2, 3, 22}, {127, 127, 127, 0}, {{167, 19}, {176, 1}, {147, 10}, {147, 24}}, 0x00, 8, {0, 0}},
            {{95, 114, 109, 99}, {127, 127, 127, 0}, {{155, 46}, {156, 46}, {156, 61}, {155, 58}}, 0x00, 9, {0, 0}},
            {{112, 113, 110, 111}, {127, 127, 127, 0}, {{156, 61}, {150, 61}, {150, 63}, {156, 63}}, 0x00, 9, {0, 0}},
            {{111, 110, 100, 101}, {127, 127, 127, 0}, {{150, 63}, {156, 63}, {156, 61}, {150, 61}}, 0x00, 9, {0, 0}},
            {{95, 94, 104, 114}, {127, 127, 127, 0}, {{150, 61}, {156, 61}, {155, 58}, {151, 58}}, 0x00, 9, {0, 0}},
            {{103, 113, 112, 102}, {127, 127, 127, 0}, {{155, 63}, {155, 55}, {150, 55}, {150, 63}}, 0x00, 9, {0, 0}},
            {{114, 104, 101, 100}, {127, 127, 127, 0}, {{156, 61}, {150, 61}, {150, 63}, {156, 63}}, 0x00, 9, {0, 0}},
            {{102, 106, 108, 103}, {127, 127, 127, 0}, {{160, 29}, {160, 43}, {175, 43}, {175, 29}}, 0x00, 9, {0, 0}},
            {{103, 108, 109, 113}, {127, 127, 127, 0}, {{143, 6}, {147, 24}, {134, 24}, {134, 6}}, 0x00, 9, {0, 0}},
            {{110, 113, 114, 100}, {127, 127, 127, 0}, {{145, 4}, {147, 7}, {143, 6}, {144, 4}}, 0x00, 9, {0, 0}},
            {{111, 101, 104, 112}, {127, 127, 127, 0}, {{143, 6}, {147, 7}, {145, 4}, {144, 4}}, 0x00, 9, {0, 0}},
            {{105, 107, 104, 94}, {127, 127, 127, 0}, {{155, 58}, {156, 61}, {156, 46}, {155, 46}}, 0x00, 9, {0, 0}},
            {{96, 93, 94, 95}, {127, 127, 127, 0}, {{156, 52}, {150, 52}, {150, 63}, {156, 63}}, 0x00, 9, {0, 0}},
            {{98, 51, 52, 97}, {127, 127, 127, 0}, {{150, 60}, {150, 49}, {155, 49}, {155, 60}}, 0x00, 9, {0, 0}},
            {{96, 98, 97, 93}, {127, 127, 127, 0}, {{175, 29}, {175, 44}, {161, 44}, {161, 29}}, 0x00, 9, {0, 0}},
            {{99, 51, 96, 95}, {127, 127, 127, 0}, {{147, 12}, {175, 3}, {166, 19}, {147, 24}}, 0x00, 9, {0, 0}},
            {{105, 94, 93, 52}, {127, 127, 127, 0}, {{166, 19}, {175, 3}, {147, 12}, {147, 24}}, 0x00, 9, {0, 0}},
            {{104, 107, 106, 112}, {127, 127, 127, 0}, {{143, 6}, {134, 24}, {147, 24}, {147, 7}}, 0x00, 9, {0, 0}},
        },
        .prims17 = {
            {{57, 58, 91, 76}, {0, 0, 0, 0}},
            {{42, 90, 89, 44}, {0, 0, 0, 0}},
            {{52, 90, 42, 51}, {0, 0, 0, 0}},
            {{23, 22, 74, 92}, {0, 0, 0, 0}},
            {{74, 76, 91, 92}, {0, 0, 0, 0}},
            {{28, 44, 89, 29}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 33262, -348}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 126, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 12,
            .prim_count = {[8] = 22},
            .bbox = {
                {-3687, -2629, -2003, 0}, {3687, 2531, 3956, 0}, {-3687, -2629, -2003, 0},
                {3687, -2629, -2003, 0}, {-3687, -2629, 3956, 0}, {-3687, 2531, -2003, 0},
            },
        },
        .vertices = {
            {-3688, 1147, -424, 0}, {-2228, 2470, 3347, 0}, {0, 2532, 3956, 0},
            {3688, 1147, -424, 0}, {-1355, 1479, -2003, 0}, {1355, 1479, -2003, 0},
            {-3347, 1207, 1844, 0}, {2228, 2470, 3347, 0}, {3347, 1207, 1844, 0},
            {0, 1621, -1434, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 7}, {
            {-3689, -426, -1729, 0}, {-1956, -549, 3556, 0}, {0, -621, 4049, 0},
            {3689, -426, -1729, 0}, {-3566, -347, 1985, 0}, {1956, -549, 3556, 0},
            {3566, -347, 1985, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 7}, {
            {-3689, -426, -1729, 0}, {-1956, -549, 3556, 0}, {0, -621, 4049, 0},
            {3689, -426, -1729, 0}, {-3566, -347, 1985, 0}, {1956, -549, 3556, 0},
            {3566, -347, 1985, 0},
        } },
        .group2 = { {{144, 74, 32, 0}, 5}, {
            {-3689, -426, -1729, 0}, {3689, -426, -1729, 0}, {-378, -166, -4075, 0},
            {378, -166, -4075, 0}, {0, 95, -4095, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 5}, {
            {-3689, -426, -1729, 0}, {3689, -426, -1729, 0}, {-378, -166, -4075, 0},
            {378, -166, -4075, 0}, {0, 95, -4095, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(1, 257), BAG2_COPY_OUT(6, 262),
            BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(9, 265),
            BAG2_COPY_OUT(5, 261), BAG2_COPY_OUT(3, 259), BAG2_COPY_OUT(8, 264),
            BAG2_COPY_OUT(7, 263),
        },
        .copy_in = {
            BAG2_COPY_IN(27, 10), BAG2_COPY_IN(56, 11), BAG2_COPY_IN(26, 12), BAG2_COPY_IN(70, 13),
            BAG2_COPY_IN(83, 14), BAG2_COPY_IN(37, 15), BAG2_COPY_IN(84, 16), BAG2_COPY_IN(64, 17),
            BAG2_COPY_IN(34, 18), BAG2_COPY_IN(39, 19), BAG2_COPY_IN(55, 20), BAG2_COPY_IN(68, 21),
        },
        .prims08 = {
            {{0, 12, 10, 0}, {114, 115, 126}, {90, 91, 133}, {{56, 143}, {61, 137}, {62, 112}}, 0x20, 0},
            {{0, 13, 21, 7}, {123, 122, 131}, {104, 103, 138}, {{47, 146}, {35, 152}, {48, 98}}, 0x20, 0},
            {{0, 8, 20, 13}, {132, 119, 123}, {139, 99, 104}, {{58, 112}, {56, 143}, {47, 146}}, 0x20, 0},
            {{0, 17, 11, 3}, {121, 120, 141}, {102, 100, 146}, {{157, 176}, {188, 176}, {191, 152}}, 0x20, 0},
            {{0, 9, 14, 17}, {144, 124, 121}, {149, 108, 102}, {{144, 147}, {144, 172}, {157, 176}}, 0x20, 0},
            {{0, 1, 15, 19}, {127, 117, 118}, {134, 94, 95}, {{48, 98}, {35, 152}, {47, 146}}, 0x20, 0},
            {{0, 19, 12, 6}, {118, 114, 130}, {95, 90, 137}, {{47, 146}, {56, 143}, {58, 112}}, 0x20, 0},
            {{0, 0, 10, 18}, {140, 115, 116}, {145, 91, 93}, {{191, 152}, {188, 176}, {157, 176}}, 0x20, 0},
            {{0, 18, 14, 9}, {116, 124, 144}, {93, 108, 149}, {{157, 176}, {144, 172}, {144, 147}}, 0x20, 0},
            {{0, 21, 16, 2}, {122, 125, 128}, {103, 109, 135}, {{35, 152}, {16, 153}, {16, 97}}, 0x20, 0},
            {{0, 15, 1, 2}, {117, 127, 128}, {94, 134, 135}, {{35, 152}, {48, 98}, {16, 97}}, 0x20, 0},
            {{0, 3, 11, 20}, {129, 120, 119}, {136, 100, 99}, {{62, 112}, {61, 137}, {56, 143}}, 0x20, 0},
            {{0, 17, 5, 9}, {121, 143, 144}, {102, 148, 149}, {{157, 176}, {161, 148}, {144, 147}}, 0x20, 0},
            {{0, 9, 4, 18}, {144, 142, 116}, {149, 147, 93}, {{144, 147}, {161, 148}, {157, 176}}, 0x20, 0},
            {{0, 2, 16, 15}, {128, 125, 117}, {135, 109, 94}, {{16, 97}, {16, 153}, {35, 152}}, 0x20, 0},
            {{0, 2, 7, 21}, {128, 131, 122}, {135, 138, 103}, {{16, 97}, {48, 98}, {35, 152}}, 0x20, 0},
            {{0, 7, 8, 13}, {131, 132, 123}, {138, 139, 104}, {{48, 98}, {58, 112}, {47, 146}}, 0x20, 0},
            {{0, 19, 6, 1}, {118, 130, 127}, {95, 137, 134}, {{47, 146}, {58, 112}, {48, 98}}, 0x20, 0},
            {{0, 0, 6, 12}, {126, 130, 114}, {133, 137, 90}, {{62, 112}, {58, 112}, {56, 143}}, 0x20, 0},
            {{0, 20, 8, 3}, {119, 132, 129}, {99, 139, 136}, {{56, 143}, {58, 112}, {62, 112}}, 0x20, 0},
            {{0, 3, 5, 17}, {141, 143, 121}, {146, 148, 102}, {{191, 152}, {161, 148}, {157, 176}}, 0x20, 0},
            {{0, 18, 4, 0}, {116, 142, 140}, {93, 147, 145}, {{157, 176}, {161, 148}, {191, 152}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3175, 302}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 150, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 19, [7] = 3, [8] = 2, [9] = 1},
            .bbox = {
                {-1993, -11003, -3235, 0}, {3049, 2365, 2959, 0}, {-2931, -11003, 1052, 0},
                {-532, -11003, -4018, 0}, {1881, -11003, 3329, 0}, {-2931, 2365, 1052, 0},
            },
        },
        .vertices = {
            {2850, -2809, 1282, 0}, {3049, -2809, -1379, 0}, {-1096, -4509, -2812, 0},
            {-1993, -3745, -931, 0}, {1114, -3196, 2959, 0}, {-1236, -3678, 1855, 0},
            {1125, -4459, -3235, 0}, {-4, -9477, 1987, 0}, {2371, -11004, 426, 0},
            {1272, -9170, -2807, 0}, {1156, -9477, 2009, 0}, {-1317, -10808, 12, 0},
            {2543, -10011, -1654, 0}, {-751, -9167, -2473, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 14}, {
            {5553, 245, 2093, 0}, {5504, 363, -2203, 0}, {-3591, 76, -4730, 0},
            {-5919, -33, -487, 0}, {1432, -160, 5762, 0}, {-4315, -190, 4076, 0},
            {1890, 96, -5630, 0}, {-2548, -775, 5309, 0}, {5416, -556, 2374, 0},
            {1715, -398, -5672, 0}, {2264, -832, 5427, 0}, {-5763, -726, 1241, 0},
            {5522, -323, -2163, 0}, {-4546, -709, -3756, 0},
        } },
        .group1 = { {{25, 25, 25, 0}, 4}, {
            {5553, 245, 2093, 0}, {5504, 363, -2203, 0}, {5416, -556, 2374, 0},
            {5522, -323, -2163, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {5553, 245, 2093, 0}, {5504, 363, -2203, 0}, {5416, -556, 2374, 0},
            {5522, -323, -2163, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 522), BAG2_COPY_OUT(7, 519), BAG2_COPY_OUT(11, 523),
            BAG2_COPY_OUT(13, 525), BAG2_COPY_OUT(9, 521), BAG2_COPY_OUT(12, 524),
            BAG2_COPY_OUT(8, 520),
        },
        .copy_in = {
            BAG2_COPY_IN(78, 14), BAG2_COPY_IN(73, 15), BAG2_COPY_IN(54, 16), BAG2_COPY_IN(60, 17),
            BAG2_COPY_IN(66, 18), BAG2_COPY_IN(53, 19), BAG2_COPY_IN(72, 20), BAG2_COPY_IN(79, 21),
        },
        .prims06 = {
            {{0, 7, 11, 5}, {157, 161, 155}, {0, 0}},
            {{0, 7, 4, 10}, {157, 154, 160}, {0, 0}},
            {{0, 16, 17, 3}, {18, 21, 153}, {0, 0}},
            {{0, 1, 21, 19}, {151, 36, 17}, {0, 0}},
            {{0, 5, 4, 7}, {155, 154, 157}, {0, 0}},
            {{0, 3, 2, 16}, {153, 152, 18}, {0, 0}},
            {{0, 4, 20, 14}, {154, 33, 85}, {0, 0}},
            {{0, 11, 3, 5}, {161, 153, 155}, {0, 0}},
            {{0, 18, 16, 2}, {27, 18, 152}, {0, 0}},
            {{0, 19, 18, 6}, {17, 27, 156}, {0, 0}},
            {{0, 6, 1, 19}, {156, 151, 17}, {0, 0}},
            {{0, 5, 15, 20}, {155, 34, 33}, {0, 0}},
            {{0, 15, 5, 3}, {34, 155, 153}, {0, 0}},
            {{0, 2, 6, 18}, {152, 156, 27}, {0, 0}},
            {{0, 3, 17, 15}, {153, 21, 34}, {0, 0}},
            {{0, 2, 3, 13}, {152, 153, 163}, {0, 0}},
            {{0, 20, 4, 5}, {33, 154, 155}, {0, 0}},
            {{0, 3, 11, 13}, {153, 161, 163}, {0, 0}},
            {{0, 14, 0, 4}, {85, 150, 154}, {0, 0}},
        },
        .prims07 = {
            {{9, 12, 1, 6}, {156, 151, 162, 159}},
            {{10, 4, 0, 8}, {158, 150, 154, 160}},
            {{13, 9, 6, 2}, {152, 156, 159, 163}},
        },
        .prims08 = {
            {{0, 0, 14, 21}, {164, 85, 36}, {168, 106, 107}, {{239, 250}, {238, 249}, {226, 249}}, 0x20, 0},
            {{0, 21, 1, 0}, {36, 165, 164}, {107, 169, 168}, {{226, 249}, {225, 250}, {239, 250}}, 0x20, 0},
        },
        .prims09 = {
            {{12, 8, 0, 1}, {165, 164, 166, 167}, {169, 168, 170, 171}, {{225, 250}, {239, 250}, {238, 251}, {226, 251}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1888, -2798, 122}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 172, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 19, [7] = 3, [8] = 2, [9] = 1},
            .bbox = {
                {-1993, -11003, -2959, 0}, {3049, 2365, 3235, 0}, {-2931, -11003, -1052, 0},
                {1881, -11003, -3329, 0}, {-532, -11003, 4018, 0}, {-2931, 2365, -1052, 0},
            },
        },
        .vertices = {
            {2850, -2809, -1282, 0}, {3049, -2809, 1379, 0}, {-1096, -4509, 2812, 0},
            {-1993, -3745, 931, 0}, {1114, -3196, -2959, 0}, {-1236, -3678, -1855, 0},
            {1125, -4459, 3235, 0}, {-4, -9477, -1987, 0}, {2371, -11004, -426, 0},
            {1272, -9170, 2807, 0}, {1156, -9477, -2009, 0}, {-1317, -10808, -12, 0},
            {2543, -10011, 1654, 0}, {-751, -9167, 2473, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 14}, {
            {5553, 245, -2093, 0}, {5504, 363, 2203, 0}, {-3591, 76, 4730, 0}, {-5919, -33, 487, 0},
            {1432, -160, -5762, 0}, {-4315, -190, -4076, 0}, {1890, 96, 5629, 0},
            {-2548, -775, -5309, 0}, {5416, -556, -2374, 0}, {1715, -398, 5672, 0},
            {2264, -832, -5427, 0}, {-5763, -726, -1241, 0}, {5522, -323, 2163, 0},
            {-4546, -709, 3756, 0},
        } },
        .group1 = { {{25, 25, 25, 0}, 4}, {
            {5553, 245, -2093, 0}, {5504, 363, 2203, 0}, {5416, -556, -2374, 0},
            {5522, -323, 2163, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {5553, 245, -2093, 0}, {5504, 363, 2203, 0}, {5416, -556, -2374, 0},
            {5522, -323, 2163, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 778), BAG2_COPY_OUT(7, 775), BAG2_COPY_OUT(11, 779),
            BAG2_COPY_OUT(13, 781), BAG2_COPY_OUT(9, 777), BAG2_COPY_OUT(12, 780),
            BAG2_COPY_OUT(8, 776),
        },
        .copy_in = {
            BAG2_COPY_IN(46, 14), BAG2_COPY_IN(88, 15), BAG2_COPY_IN(25, 16), BAG2_COPY_IN(86, 17),
            BAG2_COPY_IN(36, 18), BAG2_COPY_IN(24, 19), BAG2_COPY_IN(41, 20), BAG2_COPY_IN(47, 21),
        },
        .prims06 = {
            {{0, 5, 11, 7}, {177, 183, 179}, {0, 0}},
            {{0, 10, 4, 7}, {182, 176, 179}, {0, 0}},
            {{0, 3, 17, 16}, {175, 41, 1}, {0, 0}},
            {{0, 19, 21, 1}, {0, 16, 173}, {0, 0}},
            {{0, 7, 4, 5}, {179, 176, 177}, {0, 0}},
            {{0, 16, 2, 3}, {1, 174, 175}, {0, 0}},
            {{0, 14, 20, 4}, {80, 14, 176}, {0, 0}},
            {{0, 5, 3, 11}, {177, 175, 183}, {0, 0}},
            {{0, 2, 16, 18}, {174, 1, 9}, {0, 0}},
            {{0, 6, 18, 19}, {178, 9, 0}, {0, 0}},
            {{0, 19, 1, 6}, {0, 173, 178}, {0, 0}},
            {{0, 20, 15, 5}, {14, 43, 177}, {0, 0}},
            {{0, 3, 5, 15}, {175, 177, 43}, {0, 0}},
            {{0, 18, 6, 2}, {9, 178, 174}, {0, 0}},
            {{0, 15, 17, 3}, {43, 41, 175}, {0, 0}},
            {{0, 13, 3, 2}, {185, 175, 174}, {0, 0}},
            {{0, 5, 4, 20}, {177, 176, 14}, {0, 0}},
            {{0, 13, 11, 3}, {185, 183, 175}, {0, 0}},
            {{0, 4, 0, 14}, {176, 172, 80}, {0, 0}},
        },
        .prims07 = {
            {{9, 6, 1, 12}, {184, 173, 178, 181}},
            {{10, 8, 0, 4}, {176, 172, 180, 182}},
            {{13, 2, 6, 9}, {181, 178, 174, 185}},
        },
        .prims08 = {
            {{0, 21, 14, 0}, {16, 80, 186}, {98, 97, 190}, {{226, 249}, {238, 249}, {239, 250}}, 0x20, 0},
            {{0, 0, 1, 21}, {186, 187, 16}, {190, 191, 98}, {{239, 250}, {225, 250}, {226, 249}}, 0x20, 0},
        },
        .prims09 = {
            {{12, 1, 0, 8}, {188, 186, 187, 189}, {192, 190, 191, 193}, {{238, 251}, {239, 250}, {225, 250}, {226, 251}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1888, -2798, 122}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 194, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 7,
            .prim_count = {[6] = 23, [7] = 6, [8] = 4},
            .bbox = {
                {-3274, -17101, -2806, 0}, {4214, 1698, 4402, 0}, {-3318, -17101, 4275, 0},
                {-3142, -17101, -2922, 0}, {4119, -17101, 4458, 0}, {-3318, 1698, 4275, 0},
            },
        },
        .vertices = {
            {742, 574, -2407, 0}, {-678, -5484, -2386, 0}, {-1995, -5270, -992, 0},
            {-630, -1687, -2057, 0}, {673, -1687, -2070, 0}, {834, -5472, -2437, 0},
            {-2531, -4743, 1437, 0}, {-633, 580, -2374, 0}, {1584, -12730, -2807, 0},
            {1878, -13693, 4403, 0}, {4214, -16271, 591, 0}, {-1284, -12730, -2704, 0},
            {3334, -15220, 3321, 0}, {-1841, -13485, 4312, 0}, {3165, -3202, 1588, 0},
            {3026, -4073, -354, 0}, {-3275, -17102, 2473, 0}, {-3211, -16105, 76, 0},
            {1883, -2706, 3427, 0}, {-1318, -3380, 3501, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 20}, {
            {2776, 67, -5250, 0}, {-2398, 477, -5413, 0}, {-5074, 464, -3052, 0},
            {-3156, 70, -5031, 0}, {2344, -82, -5456, 0}, {1990, 569, -5567, 0},
            {-5835, 615, 922, 0}, {-3063, 197, -5084, 0}, {3073, 401, -5066, 0},
            {1997, 482, 5572, 0}, {5862, 374, -880, 0}, {-3457, 389, -4814, 0},
            {4938, 436, 3271, 0}, {-3953, 587, 4393, 0}, {5776, 1054, 896, 0},
            {5077, 753, -2988, 0}, {-5726, 471, 1505, 0}, {-5717, 382, -1562, 0},
            {3297, 1101, 4816, 0}, {-2659, 1003, 5215, 0},
        } },
        .group1 = { {{25, 25, 25, 0}, 4}, {
            {5862, 374, -880, 0}, {4938, 436, 3271, 0}, {5776, 1054, 896, 0}, {5077, 753, -2988, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {5862, 374, -880, 0}, {4938, 436, 3271, 0}, {5776, 1054, 896, 0}, {5077, 753, -2988, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(8, 1032), BAG2_COPY_OUT(11, 1035), BAG2_COPY_OUT(17, 1041),
            BAG2_COPY_OUT(16, 1040), BAG2_COPY_OUT(13, 1037), BAG2_COPY_OUT(9, 1033),
            BAG2_COPY_OUT(12, 1036), BAG2_COPY_OUT(10, 1034),
        },
        .copy_in = {
            BAG2_COPY_IN(775, 20), BAG2_COPY_IN(776, 21), BAG2_COPY_IN(777, 22),
            BAG2_COPY_IN(778, 23), BAG2_COPY_IN(779, 24), BAG2_COPY_IN(780, 25),
            BAG2_COPY_IN(781, 26),
        },
        .prims06 = {
            {{0, 12, 9, 18}, {206, 203, 212}, {0, 0}},
            {{0, 13, 16, 6}, {207, 210, 200}, {0, 0}},
            {{0, 19, 6, 26}, {213, 200, 185}, {0, 0}},
            {{0, 6, 2, 24}, {200, 196, 183}, {0, 0}},
            {{0, 2, 17, 11}, {196, 211, 205}, {0, 0}},
            {{0, 19, 26, 22}, {213, 185, 181}, {0, 0}},
            {{0, 3, 7, 24}, {197, 201, 183}, {0, 0}},
            {{0, 15, 8, 10}, {209, 202, 204}, {0, 0}},
            {{0, 24, 26, 6}, {183, 185, 200}, {0, 0}},
            {{0, 16, 17, 6}, {210, 211, 200}, {0, 0}},
            {{0, 2, 1, 3}, {196, 195, 197}, {0, 0}},
            {{0, 2, 6, 17}, {196, 200, 211}, {0, 0}},
            {{0, 2, 3, 24}, {196, 197, 183}, {0, 0}},
            {{0, 5, 8, 15}, {199, 202, 209}, {0, 0}},
            {{0, 11, 1, 2}, {205, 195, 196}, {0, 0}},
            {{0, 24, 7, 20}, {183, 201, 179}, {0, 0}},
            {{0, 25, 14, 18}, {189, 208, 212}, {0, 0}},
            {{0, 18, 22, 25}, {212, 181, 189}, {0, 0}},
            {{0, 18, 14, 12}, {212, 208, 206}, {0, 0}},
            {{0, 6, 19, 13}, {200, 213, 207}, {0, 0}},
            {{0, 22, 18, 19}, {181, 212, 213}, {0, 0}},
            {{0, 21, 0, 4}, {188, 194, 198}, {0, 0}},
            {{0, 23, 0, 21}, {182, 194, 188}, {0, 0}},
        },
        .prims07 = {
            {{19, 18, 9, 13}, {207, 203, 212, 213}},
            {{1, 11, 8, 5}, {199, 202, 205, 195}},
            {{4, 5, 15, 21}, {188, 209, 199, 198}},
            {{4, 3, 1, 5}, {199, 195, 197, 198}},
            {{4, 0, 7, 3}, {197, 201, 194, 198}},
            {{20, 7, 0, 23}, {182, 194, 201, 179}},
        },
        .prims08 = {
            {{0, 14, 25, 21}, {216, 189, 188}, {220, 193, 192}, {{227, 250}, {226, 248}, {238, 248}}, 0x20, 0},
            {{0, 21, 15, 14}, {188, 217, 216}, {192, 221, 220}, {{238, 248}, {238, 250}, {227, 250}}, 0x20, 0},
            {{0, 14, 15, 10}, {216, 217, 214}, {220, 221, 218}, {{227, 250}, {238, 253}, {238, 250}}, 0x20, 0},
            {{0, 12, 14, 10}, {215, 216, 214}, {219, 220, 218}, {{225, 253}, {227, 250}, {238, 253}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {501, -10866, 284}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 222, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
            .prim_count = {[0] = 1, [1] = 4, [4] = 13, [5] = 11, [6] = 16, [7] = 1, [8] = 2},
            .bbox = {
                {-3504, -4253, -9691, 0}, {3984, 2614, 3399, 0}, {-3770, -4253, 3122, 0},
                {-2809, -4253, -9906, 0}, {3651, -4253, 3669, 0}, {-3770, 2614, 3122, 0},
            },
        },
        .vertices = {
            {-2815, -4253, 1049, 0}, {2435, -1549, -7588, 0}, {-2132, -2223, 2594, 0},
            {2503, -3083, -8743, 0}, {-2811, -2346, 1044, 0}, {-1743, -3035, -9085, 0},
            {2563, -4253, -8740, 0}, {-1859, -4253, -9090, 0}, {-6, -4253, 3377, 0},
            {-11, -2313, 3400, 0}, {-2125, -4253, 2596, 0}, {3730, -2895, -5088, 0},
            {3045, -2626, -718, 0}, {2395, -2464, 2597, 0}, {-1765, -1249, -7853, 0},
            {-1298, 336, -4492, 0}, {1316, 336, -4596, 0}, {2393, -4253, 2603, 0},
            {3794, -4253, -5267, 0}, {-2950, -4253, -6594, 0}, {-2959, -2780, -6373, 0},
            {-1859, 1101, -4810, 0}, {1894, 1101, -4908, 0}, {3039, -4253, -752, 0},
            {140, -3053, -9689, 0}, {90, -4253, -9691, 0}, {-2317, -4253, -1615, 0},
            {175, -822, -8365, 0}, {-2381, -2470, -1555, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 10}, {
            {-3950, -1084, 4301, 0}, {-5318, -2514, 818, 0}, {-123, 19, 5938, 0},
            {5792, -1097, -727, 0}, {4493, -686, 3823, 0}, {-3793, 2810, -3604, 0},
            {1292, -3059, -4924, 0}, {-2663, -285, -5301, 0}, {2994, -908, -5048, 0},
            {-5445, -1829, -1509, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 27}, {
            {-2801, -2969, 340, 0}, {2782, 2513, -1650, 0}, {-2724, -748, 2966, 0},
            {2695, 1256, -2817, 0}, {-3668, -1734, 564, 0}, {-2408, 1266, -3062, 0},
            {2950, 158, -2837, 0}, {-2719, 211, -3056, 0}, {-75, -1932, 3611, 0},
            {-85, 13, 4095, 0}, {-2468, -1962, 2615, 0}, {3847, 1344, -417, 0},
            {3994, -756, -501, 0}, {3098, -473, 2637, 0}, {-2618, 2499, -1918, 0},
            {-2616, 1938, -2486, 0}, {2229, 3354, -745, 0}, {2002, -3107, 1766, 0},
            {4078, 162, -353, 0}, {-2836, -2925, -422, 0}, {-3893, 1097, -647, 0},
            {2854, -2894, 508, 0}, {152, 1115, -3938, 0}, {142, 54, -4093, 0},
            {-2845, -2946, -71, 0}, {172, 3069, -2707, 0}, {-3755, -1262, -1040, 0},
        } },
        .group2 = { {{25, 25, 25, 0}, 2}, {
            {5792, -1097, -727, 0}, {4493, -686, 3823, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 2}, {
            {3994, -756, -501, 0}, {3098, -473, 2637, 0},
        } },
        .group4 = { {{89, 89, 89, 0}, 1}, {
            {0, -4096, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1041, 29), BAG2_COPY_IN(1032, 30), BAG2_COPY_IN(1033, 31),
            BAG2_COPY_IN(1034, 32), BAG2_COPY_IN(1035, 33), BAG2_COPY_IN(1036, 34),
            BAG2_COPY_IN(1037, 35), BAG2_COPY_IN(1040, 36),
        },
        .prims00 = {
            {{0, 6, 25, 7}, 263, {0, 0}},
        },
        .prims01 = {
            {{7, 19, 18, 6}, 263, {0, 0}},
            {{0, 17, 23, 26}, 263, {0, 0}},
            {{10, 8, 17, 0}, 263, {0, 0}},
            {{23, 18, 19, 26}, 263, {0, 0}},
        },
        .prims04 = {
            {{0, 3, 1, 27}, {235, 233, 257}, {0, 0}, {{221, 25}, {230, 41}, {255, 27}}, 0x00, 3},
            {{0, 20, 14, 15}, {252, 246, 247}, {0, 0}, {{224, 47}, {236, 37}, {255, 63}}, 0x00, 3},
            {{0, 15, 14, 27}, {247, 246, 257}, {0, 0}, {{255, 63}, {236, 37}, {254, 28}}, 0x00, 3},
            {{0, 1, 11, 16}, {233, 243, 248}, {0, 0}, {{230, 41}, {223, 58}, {255, 63}}, 0x00, 3},
            {{0, 16, 11, 12}, {248, 243, 244}, {0, 0}, {{255, 63}, {223, 58}, {225, 98}}, 0x00, 3},
            {{0, 1, 3, 11}, {233, 235, 243}, {0, 0}, {{230, 41}, {221, 25}, {223, 58}}, 0x00, 3},
            {{0, 20, 5, 14}, {252, 237, 246}, {0, 0}, {{224, 47}, {222, 22}, {236, 37}}, 0x00, 3},
            {{0, 27, 14, 5}, {257, 246, 237}, {0, 0}, {{255, 28}, {236, 37}, {222, 22}}, 0x00, 3},
            {{0, 27, 1, 16}, {257, 233, 248}, {0, 0}, {{255, 27}, {230, 41}, {255, 63}}, 0x00, 3},
            {{0, 16, 15, 27}, {248, 247, 257}, {0, 0}, {{255, 63}, {255, 63}, {255, 27}}, 0x00, 3},
            {{0, 27, 24, 3}, {257, 254, 235}, {0, 0}, {{254, 27}, {221, 16}, {221, 25}}, 0x00, 3},
            {{0, 5, 24, 27}, {237, 254, 257}, {0, 0}, {{222, 22}, {221, 16}, {255, 28}}, 0x00, 3},
            {{0, 15, 28, 20}, {247, 258, 252}, {0, 0}, {{255, 63}, {227, 91}, {224, 47}}, 0x00, 3},
        },
        .prims05 = {
            {{8, 10, 2, 9}, {241, 234, 242, 240}, {{228, 136}, {229, 128}, {210, 128}, {210, 136}}, 0x00, 3, {0, 0}},
            {{7, 5, 20, 19}, {251, 252, 237, 239}, {{210, 44}, {224, 47}, {222, 22}, {210, 22}}, 0x00, 3, {0, 0}},
            {{24, 5, 7, 25}, {255, 239, 237, 254}, {{210, 16}, {210, 22}, {222, 22}, {221, 16}}, 0x00, 3, {0, 0}},
            {{17, 8, 9, 13}, {245, 241, 240, 249}, {{227, 128}, {228, 136}, {210, 136}, {210, 129}}, 0x00, 3, {0, 0}},
            {{4, 2, 10, 0}, {232, 242, 234, 236}, {{210, 114}, {210, 128}, {229, 128}, {228, 114}}, 0x00, 3, {0, 0}},
            {{20, 28, 26, 19}, {251, 256, 258, 252}, {{210, 44}, {210, 90}, {227, 91}, {224, 47}}, 0x00, 3, {0, 0}},
            {{3, 24, 25, 6}, {238, 255, 254, 235}, {{210, 25}, {210, 16}, {221, 16}, {221, 25}}, 0x00, 3, {0, 0}},
            {{11, 18, 23, 12}, {244, 253, 250, 243}, {{225, 98}, {210, 98}, {210, 57}, {223, 58}}, 0x00, 3, {0, 0}},
            {{28, 4, 0, 26}, {256, 232, 236, 258}, {{210, 90}, {210, 114}, {228, 114}, {227, 91}}, 0x00, 3, {0, 0}},
            {{6, 18, 11, 3}, {235, 243, 250, 238}, {{221, 25}, {223, 58}, {210, 57}, {210, 25}}, 0x00, 3, {0, 0}},
            {{12, 23, 17, 13}, {245, 249, 253, 244}, {{227, 128}, {210, 129}, {210, 98}, {225, 98}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 21, 22, 30}, {229, 230, 202}, {0, 0}},
            {{0, 21, 33, 29}, {229, 205, 211}, {0, 0}},
            {{0, 28, 29, 36}, {231, 211, 210}, {0, 0}},
            {{0, 2, 4, 36}, {222, 223, 210}, {0, 0}},
            {{0, 32, 30, 22}, {214, 202, 230}, {0, 0}},
            {{0, 34, 13, 31}, {215, 226, 203}, {0, 0}},
            {{0, 13, 9, 31}, {226, 224, 203}, {0, 0}},
            {{0, 9, 2, 35}, {224, 222, 207}, {0, 0}},
            {{0, 31, 9, 35}, {203, 224, 207}, {0, 0}},
            {{0, 30, 33, 21}, {202, 205, 229}, {0, 0}},
            {{0, 36, 35, 2}, {210, 207, 222}, {0, 0}},
            {{0, 36, 4, 28}, {210, 223, 231}, {0, 0}},
            {{0, 28, 15, 21}, {231, 227, 229}, {0, 0}},
            {{0, 12, 32, 22}, {225, 214, 230}, {0, 0}},
            {{0, 22, 16, 12}, {230, 228, 225}, {0, 0}},
            {{0, 29, 28, 21}, {211, 231, 229}, {0, 0}},
        },
        .prims07 = {
            {{16, 22, 21, 15}, {227, 229, 230, 228}},
        },
        .prims08 = {
            {{0, 32, 12, 13}, {214, 259, 260}, {218, 261, 262}, {{238, 251}, {239, 253}, {224, 253}}, 0x20, 0},
            {{0, 13, 34, 32}, {260, 215, 214}, {262, 219, 218}, {{224, 253}, {225, 251}, {238, 251}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {230, -15345, 1431}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 264, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 7,
            .prim_count = {[6] = 23, [7] = 6, [8] = 4},
            .bbox = {
                {-3274, -17101, -4402, 0}, {4214, 1698, 2806, 0}, {-3318, -17101, -4275, 0},
                {4119, -17101, -4458, 0}, {-3142, -17101, 2922, 0}, {-3318, 1698, -4275, 0},
            },
        },
        .vertices = {
            {742, 574, 2407, 0}, {-678, -5484, 2386, 0}, {-1995, -5270, 992, 0},
            {-630, -1687, 2057, 0}, {673, -1687, 2070, 0}, {834, -5472, 2437, 0},
            {-2531, -4743, -1437, 0}, {-633, 580, 2374, 0}, {1584, -12730, 2807, 0},
            {1878, -13693, -4403, 0}, {4214, -16271, -591, 0}, {-1284, -12730, 2704, 0},
            {3334, -15220, -3321, 0}, {-1841, -13485, -4312, 0}, {3165, -3202, -1588, 0},
            {3026, -4073, 354, 0}, {-3275, -17102, -2473, 0}, {-3211, -16105, -76, 0},
            {1883, -2706, -3427, 0}, {-1318, -3380, -3501, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 20}, {
            {2776, 67, 5250, 0}, {-2398, 477, 5413, 0}, {-5074, 464, 3052, 0}, {-3156, 70, 5031, 0},
            {2344, -82, 5456, 0}, {1990, 569, 5567, 0}, {-5835, 615, -922, 0},
            {-3063, 197, 5084, 0}, {3073, 401, 5066, 0}, {1997, 482, -5572, 0}, {5862, 374, 880, 0},
            {-3457, 389, 4814, 0}, {4938, 436, -3271, 0}, {-3953, 587, -4393, 0},
            {5776, 1054, -896, 0}, {5077, 753, 2988, 0}, {-5726, 471, -1505, 0},
            {-5717, 382, 1562, 0}, {3298, 1106, -4814, 0}, {-2736, 928, -5189, 0},
        } },
        .group1 = { {{25, 25, 25, 0}, 4}, {
            {5862, 374, 880, 0}, {4938, 436, -3271, 0}, {5776, 1054, -896, 0}, {5077, 753, 2988, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {5862, 374, 880, 0}, {4938, 436, -3271, 0}, {5776, 1054, -896, 0}, {5077, 753, 2988, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(8, 1544), BAG2_COPY_OUT(11, 1547), BAG2_COPY_OUT(17, 1553),
            BAG2_COPY_OUT(16, 1552), BAG2_COPY_OUT(13, 1549), BAG2_COPY_OUT(9, 1545),
            BAG2_COPY_OUT(12, 1548), BAG2_COPY_OUT(10, 1546),
        },
        .copy_in = {
            BAG2_COPY_IN(519, 20), BAG2_COPY_IN(520, 21), BAG2_COPY_IN(521, 22),
            BAG2_COPY_IN(522, 23), BAG2_COPY_IN(523, 24), BAG2_COPY_IN(524, 25),
            BAG2_COPY_IN(525, 26),
        },
        .prims06 = {
            {{0, 18, 9, 12}, {282, 273, 276}, {0, 0}},
            {{0, 6, 16, 13}, {270, 280, 277}, {0, 0}},
            {{0, 26, 6, 19}, {163, 270, 283}, {0, 0}},
            {{0, 24, 2, 6}, {161, 266, 270}, {0, 0}},
            {{0, 11, 17, 2}, {275, 281, 266}, {0, 0}},
            {{0, 22, 26, 19}, {159, 163, 283}, {0, 0}},
            {{0, 24, 7, 3}, {161, 271, 267}, {0, 0}},
            {{0, 10, 8, 15}, {274, 272, 279}, {0, 0}},
            {{0, 6, 26, 24}, {270, 163, 161}, {0, 0}},
            {{0, 6, 17, 16}, {270, 281, 280}, {0, 0}},
            {{0, 3, 1, 2}, {267, 265, 266}, {0, 0}},
            {{0, 17, 6, 2}, {281, 270, 266}, {0, 0}},
            {{0, 24, 3, 2}, {161, 267, 266}, {0, 0}},
            {{0, 15, 8, 5}, {279, 272, 269}, {0, 0}},
            {{0, 2, 1, 11}, {266, 265, 275}, {0, 0}},
            {{0, 20, 7, 24}, {157, 271, 161}, {0, 0}},
            {{0, 18, 14, 25}, {282, 278, 167}, {0, 0}},
            {{0, 25, 22, 18}, {167, 159, 282}, {0, 0}},
            {{0, 12, 14, 18}, {276, 278, 282}, {0, 0}},
            {{0, 13, 19, 6}, {277, 283, 270}, {0, 0}},
            {{0, 19, 18, 22}, {283, 282, 159}, {0, 0}},
            {{0, 4, 0, 21}, {268, 264, 166}, {0, 0}},
            {{0, 21, 0, 23}, {166, 264, 160}, {0, 0}},
        },
        .prims07 = {
            {{19, 13, 9, 18}, {282, 273, 277, 283}},
            {{1, 5, 8, 11}, {275, 272, 269, 265}},
            {{4, 21, 15, 5}, {269, 279, 166, 268}},
            {{4, 5, 1, 3}, {267, 265, 269, 268}},
            {{4, 3, 7, 0}, {264, 271, 267, 268}},
            {{20, 23, 0, 7}, {271, 264, 160, 157}},
        },
        .prims08 = {
            {{0, 21, 25, 14}, {166, 167, 286}, {170, 171, 290}, {{238, 248}, {226, 248}, {227, 250}}, 0x20, 0},
            {{0, 14, 15, 21}, {286, 287, 166}, {290, 291, 170}, {{227, 250}, {238, 250}, {238, 248}}, 0x20, 0},
            {{0, 10, 15, 14}, {284, 287, 286}, {288, 291, 290}, {{238, 250}, {238, 253}, {227, 250}}, 0x20, 0},
            {{0, 10, 14, 12}, {284, 286, 285}, {288, 290, 289}, {{238, 253}, {227, 250}, {225, 253}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {501, -10866, -284}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 292, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
            .prim_count = {[0] = 1, [1] = 4, [4] = 13, [5] = 11, [6] = 16, [7] = 1, [8] = 2},
            .bbox = {
                {-3504, -4253, -3399, 0}, {3984, 2614, 9691, 0}, {-3770, -4253, -3122, 0},
                {3651, -4253, -3669, 0}, {-2809, -4253, 9906, 0}, {-3770, 2614, -3122, 0},
            },
        },
        .vertices = {
            {-2815, -4253, -1049, 0}, {2435, -1549, 7588, 0}, {-2132, -2223, -2594, 0},
            {2503, -3083, 8743, 0}, {-2811, -2346, -1044, 0}, {-1743, -3035, 9085, 0},
            {2563, -4253, 8740, 0}, {-1859, -4253, 9090, 0}, {-6, -4253, -3377, 0},
            {-11, -2313, -3400, 0}, {-2125, -4253, -2596, 0}, {3730, -2895, 5088, 0},
            {3045, -2626, 718, 0}, {2395, -2464, -2597, 0}, {-1765, -1249, 7853, 0},
            {-1298, 336, 4492, 0}, {1316, 336, 4596, 0}, {2393, -4253, -2603, 0},
            {3794, -4253, 5267, 0}, {-2950, -4253, 6594, 0}, {-2959, -2780, 6373, 0},
            {-1859, 1101, 4810, 0}, {1894, 1101, 4908, 0}, {3039, -4253, 752, 0},
            {140, -3053, 9689, 0}, {90, -4253, 9691, 0}, {-2317, -4253, 1615, 0},
            {175, -822, 8365, 0}, {-2381, -2470, 1555, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 10}, {
            {-3950, -1084, -4301, 0}, {-5318, -2514, -818, 0}, {-123, 19, -5938, 0},
            {5792, -1097, 727, 0}, {4493, -686, -3823, 0}, {-3793, 2810, 3604, 0},
            {1292, -3059, 4924, 0}, {-2663, -285, 5301, 0}, {2994, -908, 5048, 0},
            {-5445, -1829, 1509, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 27}, {
            {-2801, -2969, -340, 0}, {2782, 2513, 1650, 0}, {-2724, -748, -2966, 0},
            {2695, 1256, 2817, 0}, {-3668, -1734, -564, 0}, {-2408, 1266, 3062, 0},
            {2950, 158, 2837, 0}, {-2719, 211, 3056, 0}, {-75, -1932, -3611, 0},
            {-85, 13, -4095, 0}, {-2468, -1962, -2615, 0}, {3847, 1344, 417, 0},
            {3994, -756, 501, 0}, {3098, -473, -2637, 0}, {-2618, 2499, 1918, 0},
            {-2616, 1938, 2486, 0}, {2229, 3354, 745, 0}, {2002, -3107, -1766, 0},
            {4078, 162, 353, 0}, {-2836, -2925, 422, 0}, {-3893, 1097, 647, 0},
            {2854, -2894, -508, 0}, {152, 1115, 3938, 0}, {142, 54, 4093, 0}, {-2845, -2946, 71, 0},
            {172, 3069, 2707, 0}, {-3755, -1262, 1040, 0},
        } },
        .group2 = { {{25, 25, 25, 0}, 2}, {
            {5792, -1097, 727, 0}, {4493, -686, -3823, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 2}, {
            {3994, -756, 501, 0}, {3098, -473, -2637, 0},
        } },
        .group4 = { {{89, 89, 89, 0}, 1}, {
            {0, -4096, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1553, 29), BAG2_COPY_IN(1544, 30), BAG2_COPY_IN(1545, 31),
            BAG2_COPY_IN(1546, 32), BAG2_COPY_IN(1547, 33), BAG2_COPY_IN(1548, 34),
            BAG2_COPY_IN(1549, 35), BAG2_COPY_IN(1552, 36),
        },
        .prims00 = {
            {{0, 7, 25, 6}, 333, {0, 0}},
        },
        .prims01 = {
            {{7, 6, 18, 19}, 333, {0, 0}},
            {{0, 26, 23, 17}, 333, {0, 0}},
            {{10, 0, 17, 8}, 333, {0, 0}},
            {{23, 26, 19, 18}, 333, {0, 0}},
        },
        .prims04 = {
            {{0, 27, 1, 3}, {327, 303, 305}, {0, 0}, {{255, 27}, {230, 41}, {221, 25}}, 0x00, 3},
            {{0, 15, 14, 20}, {317, 316, 322}, {0, 0}, {{255, 63}, {236, 37}, {224, 47}}, 0x00, 3},
            {{0, 27, 14, 15}, {327, 316, 317}, {0, 0}, {{254, 28}, {236, 37}, {255, 63}}, 0x00, 3},
            {{0, 16, 11, 1}, {318, 313, 303}, {0, 0}, {{255, 63}, {223, 58}, {230, 41}}, 0x00, 3},
            {{0, 12, 11, 16}, {314, 313, 318}, {0, 0}, {{225, 98}, {223, 58}, {255, 63}}, 0x00, 3},
            {{0, 11, 3, 1}, {313, 305, 303}, {0, 0}, {{223, 58}, {221, 25}, {230, 41}}, 0x00, 3},
            {{0, 14, 5, 20}, {316, 307, 322}, {0, 0}, {{236, 37}, {222, 22}, {224, 47}}, 0x00, 3},
            {{0, 5, 14, 27}, {307, 316, 327}, {0, 0}, {{222, 22}, {236, 37}, {255, 28}}, 0x00, 3},
            {{0, 16, 1, 27}, {318, 303, 327}, {0, 0}, {{255, 63}, {230, 41}, {255, 27}}, 0x00, 3},
            {{0, 27, 15, 16}, {327, 317, 318}, {0, 0}, {{255, 27}, {255, 63}, {255, 63}}, 0x00, 3},
            {{0, 3, 24, 27}, {305, 324, 327}, {0, 0}, {{221, 25}, {221, 16}, {254, 27}}, 0x00, 3},
            {{0, 27, 24, 5}, {327, 324, 307}, {0, 0}, {{255, 28}, {221, 16}, {222, 22}}, 0x00, 3},
            {{0, 20, 28, 15}, {322, 328, 317}, {0, 0}, {{224, 47}, {227, 91}, {255, 63}}, 0x00, 3},
        },
        .prims05 = {
            {{8, 9, 2, 10}, {312, 304, 311, 310}, {{210, 128}, {229, 128}, {228, 136}, {210, 136}}, 0x00, 3, {0, 0}},
            {{7, 19, 20, 5}, {307, 322, 321, 309}, {{222, 22}, {224, 47}, {210, 44}, {210, 22}}, 0x00, 3, {0, 0}},
            {{24, 25, 7, 5}, {307, 309, 325, 324}, {{222, 22}, {210, 22}, {210, 16}, {221, 16}}, 0x00, 3, {0, 0}},
            {{17, 13, 9, 8}, {310, 311, 315, 319}, {{210, 136}, {228, 136}, {227, 128}, {210, 129}}, 0x00, 3, {0, 0}},
            {{4, 0, 10, 2}, {304, 312, 302, 306}, {{229, 128}, {210, 128}, {210, 114}, {228, 114}}, 0x00, 3, {0, 0}},
            {{20, 19, 26, 28}, {328, 326, 321, 322}, {{227, 91}, {210, 90}, {210, 44}, {224, 47}}, 0x00, 3, {0, 0}},
            {{3, 6, 25, 24}, {324, 325, 308, 305}, {{221, 16}, {210, 16}, {210, 25}, {221, 25}}, 0x00, 3, {0, 0}},
            {{11, 12, 23, 18}, {320, 323, 314, 313}, {{210, 57}, {210, 98}, {225, 98}, {223, 58}}, 0x00, 3, {0, 0}},
            {{28, 26, 0, 4}, {306, 302, 326, 328}, {{228, 114}, {210, 114}, {210, 90}, {227, 91}}, 0x00, 3, {0, 0}},
            {{6, 3, 11, 18}, {320, 313, 305, 308}, {{210, 57}, {223, 58}, {221, 25}, {210, 25}}, 0x00, 3, {0, 0}},
            {{12, 13, 17, 23}, {323, 319, 315, 314}, {{210, 98}, {210, 129}, {227, 128}, {225, 98}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 30, 22, 21}, {272, 300, 299}, {0, 0}},
            {{0, 29, 33, 21}, {281, 275, 299}, {0, 0}},
            {{0, 36, 29, 28}, {280, 281, 301}, {0, 0}},
            {{0, 36, 4, 2}, {280, 293, 292}, {0, 0}},
            {{0, 22, 30, 32}, {300, 272, 284}, {0, 0}},
            {{0, 31, 13, 34}, {273, 296, 285}, {0, 0}},
            {{0, 31, 9, 13}, {273, 294, 296}, {0, 0}},
            {{0, 35, 2, 9}, {277, 292, 294}, {0, 0}},
            {{0, 35, 9, 31}, {277, 294, 273}, {0, 0}},
            {{0, 21, 33, 30}, {299, 275, 272}, {0, 0}},
            {{0, 2, 35, 36}, {292, 277, 280}, {0, 0}},
            {{0, 28, 4, 36}, {301, 293, 280}, {0, 0}},
            {{0, 21, 15, 28}, {299, 297, 301}, {0, 0}},
            {{0, 22, 32, 12}, {300, 284, 295}, {0, 0}},
            {{0, 12, 16, 22}, {295, 298, 300}, {0, 0}},
            {{0, 21, 28, 29}, {299, 301, 281}, {0, 0}},
        },
        .prims07 = {
            {{16, 15, 21, 22}, {300, 299, 297, 298}},
        },
        .prims08 = {
            {{0, 13, 12, 32}, {330, 329, 284}, {332, 331, 288}, {{224, 253}, {239, 253}, {238, 251}}, 0x20, 0},
            {{0, 32, 34, 13}, {284, 285, 330}, {288, 289, 332}, {{238, 251}, {225, 251}, {224, 253}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {230, -15345, -1431}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 7, .normal_base = 334, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 0,
            .prim_count = {[6] = 1, [8] = 2},
            .bbox = {
                {-143, 2479, -2453, 0}, {143, 7942, 4016, 0}, {-143, 2479, -2453, 0},
                {143, 2479, -2453, 0}, {-143, 2479, 4016, 0}, {-143, 7942, -2453, 0},
            },
        },
        .vertices = {
            {0, 2480, 4017, 0}, {0, 6026, 2087, 0}, {-65, 6024, 2727, 0}, {-144, 7943, -1089, 0},
            {65, 6024, 2727, 0}, {144, 7943, -1089, 0}, {0, 3388, -2454, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 3}, {
            {0, 1401, 3849, 0}, {0, 4096, 15, 0}, {0, 3351, 2355, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {0, 1401, 3849, 0}, {0, 4096, 15, 0}, {0, 3351, 2355, 0}, {0, 1175, -3924, 0},
            {0, 1175, -3924, 0}, {0, 1175, -3924, 0},
        } },
        .group2 = { {{144, 74, 32, 0}, 1}, {
            {0, 1175, -3924, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 2048), BAG2_COPY_OUT(2, 2050), BAG2_COPY_OUT(1, 2049),
            BAG2_COPY_OUT(4, 2052), BAG2_COPY_OUT(6, 2054), BAG2_COPY_OUT(3, 2051),
            BAG2_COPY_OUT(5, 2053),
        },
        .prims06 = {
            {{0, 6, 5, 3}, {343, 343, 343}, {0, 0}},
        },
        .prims08 = {
            {{0, 0, 2, 4}, {334, 336, 336}, {337, 339, 339}, {{16, 69}, {15, 30}, {17, 30}}, 0x20, 0},
            {{0, 1, 4, 2}, {335, 336, 336}, {338, 339, 339}, {{16, 30}, {17, 30}, {15, 30}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2664, -39}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 18, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 344, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 11,
            .prim_count = {[6] = 10, [8] = 26, [9] = 1},
            .bbox = {
                {0, -5215, -2924, 0}, {5788, 4244, 4582, 0}, {0, -5215, 4582, 0},
                {0, -5215, -2924, 0}, {5788, -5215, 4582, 0}, {0, 4244, 4582, 0},
            },
        },
        .vertices = {
            {3908, 3444, 1919, 0}, {1740, 3900, 1308, 0}, {5158, 54, -837, 0},
            {4537, 1443, -513, 0}, {1631, 2422, 4001, 0}, {990, 2686, -119, 0},
            {4929, 1159, 3300, 0}, {5789, -1504, 2749, 0}, {548, 2541, -1280, 0},
            {1033, -1567, -2924, 0}, {4783, -872, -592, 0}, {3574, -1630, -2479, 0},
            {2929, -2506, -1940, 0}, {1013, -2280, -2415, 0}, {3901, 2941, 3241, 0},
            {2346, -771, 4582, 0}, {5094, -1283, 1113, 0}, {3916, 2832, 175, 0},
            {1073, 4244, 2235, 0}, {512, 2550, -727, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 6}, {
            {1167, 3920, -213, 0}, {786, 3681, -1617, 0}, {-312, 1392, 3840, 0},
            {1049, 2507, 3064, 0}, {694, 27, 4037, 0}, {1080, 3840, 931, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {1167, 3920, -213, 0}, {786, 3681, -1617, 0}, {-312, 1392, 3840, 0},
            {1049, 2507, 3064, 0}, {694, 27, 4037, 0}, {1080, 3840, 931, 0},
        } },
        .group2 = { {{144, 74, 32, 0}, 12}, {
            {1167, 3920, -213, 0}, {786, 3681, -1617, 0}, {1398, 1869, -3366, 0},
            {-1, 3675, -1808, 0}, {-270, 2722, -3049, 0}, {-352, -918, -3976, 0},
            {3357, -1783, -1525, 0}, {2233, -395, -3411, 0}, {1854, -1967, -3077, 0},
            {124, -1256, -3897, 0}, {442, 3675, -1754, 0}, {-723, 4015, -365, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 12}, {
            {1167, 3920, -213, 0}, {786, 3681, -1617, 0}, {1398, 1869, -3366, 0},
            {-1, 3675, -1808, 0}, {-270, 2722, -3049, 0}, {-352, -918, -3976, 0},
            {3357, -1783, -1525, 0}, {2233, -395, -3411, 0}, {1854, -1967, -3077, 0},
            {124, -1256, -3897, 0}, {442, 3675, -1754, 0}, {-723, 4015, -365, 0},
        } },
        .group4 = { {{144, 74, 32, 0}, 10}, {
            {3002, -108, -2784, 0}, {1398, 1869, -3366, 0}, {-312, 1392, 3840, 0},
            {1594, 361, 3756, 0}, {2723, -1471, 2683, 0}, {3357, -1783, -1525, 0},
            {2233, -395, -3411, 0}, {1049, 2507, 3064, 0}, {694, 27, 4037, 0},
            {3665, -1465, -1095, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(19, 2323), BAG2_COPY_OUT(5, 2309), BAG2_COPY_OUT(1, 2305),
            BAG2_COPY_OUT(18, 2322), BAG2_COPY_OUT(0, 2304), BAG2_COPY_OUT(14, 2318),
            BAG2_COPY_OUT(6, 2310), BAG2_COPY_OUT(7, 2311), BAG2_COPY_OUT(16, 2320),
            BAG2_COPY_OUT(10, 2314), BAG2_COPY_OUT(2, 2306), BAG2_COPY_OUT(3, 2307),
            BAG2_COPY_OUT(17, 2321),
        },
        .copy_in = {
            BAG2_COPY_IN(2048, 20), BAG2_COPY_IN(2049, 21), BAG2_COPY_IN(258, 22),
            BAG2_COPY_IN(256, 23), BAG2_COPY_IN(260, 24), BAG2_COPY_IN(257, 25),
            BAG2_COPY_IN(262, 26), BAG2_COPY_IN(2050, 27), BAG2_COPY_IN(2051, 28),
            BAG2_COPY_IN(2054, 29), BAG2_COPY_IN(265, 30),
        },
        .prims06 = {
            {{0, 15, 14, 6}, {388, 387, 383}, {0, 0}},
            {{0, 24, 15, 7}, {142, 388, 384}, {0, 0}},
            {{0, 28, 4, 29}, {343, 382, 343}, {0, 0}},
            {{0, 11, 2, 3}, {386, 380, 381}, {0, 0}},
            {{0, 6, 7, 15}, {383, 384, 388}, {0, 0}},
            {{0, 16, 26, 23}, {389, 130, 140}, {0, 0}},
            {{0, 10, 26, 16}, {385, 130, 389}, {0, 0}},
            {{0, 23, 7, 16}, {140, 384, 389}, {0, 0}},
            {{0, 11, 10, 2}, {386, 385, 380}, {0, 0}},
            {{0, 7, 23, 24}, {384, 140, 142}, {0, 0}},
        },
        .prims08 = {
            {{0, 14, 4, 28}, {347, 346, 343}, {353, 352, 340}, {{185, 84}, {154, 90}, {140, 74}}, 0x20, 0},
            {{0, 14, 15, 4}, {347, 348, 346}, {353, 354, 352}, {{185, 84}, {173, 103}, {154, 90}}, 0x20, 0},
            {{0, 0, 14, 18}, {344, 347, 349}, {350, 353, 355}, {{192, 74}, {185, 84}, {157, 69}}, 0x20, 0},
            {{0, 17, 0, 1}, {366, 356, 357}, {378, 368, 369}, {{73, 25}, {76, 16}, {44, 11}}, 0x20, 0},
            {{0, 26, 10, 12}, {130, 362, 364}, {137, 374, 376}, {{63, 111}, {81, 69}, {55, 84}}, 0x20, 0},
            {{0, 12, 11, 9}, {364, 363, 361}, {376, 375, 373}, {{55, 84}, {64, 72}, {29, 72}}, 0x20, 0},
            {{0, 13, 9, 20}, {365, 361, 334}, {377, 373, 337}, {{4, 80}, {3, 73}, {16, 69}}, 0x20, 0},
            {{0, 8, 27, 20}, {360, 336, 334}, {372, 339, 337}, {{10, 27}, {17, 30}, {16, 69}}, 0x20, 0},
            {{0, 10, 11, 12}, {362, 363, 364}, {374, 375, 376}, {{81, 69}, {64, 72}, {55, 84}}, 0x20, 0},
            {{0, 15, 24, 29}, {348, 142, 343}, {354, 147, 342}, {{174, 103}, {162, 148}, {144, 98}}, 0x20, 0},
            {{0, 4, 15, 29}, {346, 348, 343}, {352, 354, 342}, {{154, 90}, {173, 103}, {144, 98}}, 0x20, 0},
            {{0, 8, 9, 11}, {360, 361, 363}, {372, 373, 375}, {{23, 27}, {29, 72}, {64, 72}}, 0x20, 0},
            {{0, 11, 3, 8}, {363, 358, 360}, {375, 370, 372}, {{64, 72}, {80, 40}, {23, 27}}, 0x20, 0},
            {{0, 12, 25, 26}, {364, 127, 130}, {376, 134, 137}, {{55, 84}, {48, 98}, {63, 111}}, 0x20, 0},
            {{0, 13, 25, 12}, {365, 127, 364}, {377, 134, 376}, {{29, 80}, {48, 98}, {55, 84}}, 0x20, 0},
            {{0, 25, 13, 22}, {127, 365, 128}, {134, 377, 135}, {{48, 98}, {29, 80}, {16, 97}}, 0x20, 0},
            {{0, 22, 13, 20}, {128, 365, 334}, {135, 377, 337}, {{16, 97}, {4, 80}, {16, 69}}, 0x20, 0},
            {{0, 28, 18, 14}, {343, 349, 347}, {340, 355, 353}, {{140, 74}, {157, 69}, {185, 84}}, 0x20, 0},
            {{0, 1, 5, 17}, {357, 359, 366}, {369, 371, 378}, {{44, 11}, {28, 17}, {73, 25}}, 0x20, 0},
            {{0, 24, 30, 29}, {142, 144, 343}, {147, 149, 342}, {{162, 148}, {144, 147}, {144, 98}}, 0x20, 0},
            {{0, 18, 1, 0}, {349, 345, 344}, {355, 351, 350}, {{157, 69}, {168, 66}, {192, 74}}, 0x20, 0},
            {{0, 3, 17, 8}, {358, 366, 360}, {370, 378, 372}, {{80, 40}, {73, 25}, {23, 27}}, 0x20, 0},
            {{0, 19, 8, 17}, {367, 360, 366}, {379, 372, 378}, {{22, 21}, {23, 27}, {73, 25}}, 0x20, 0},
            {{0, 20, 9, 8}, {334, 361, 360}, {337, 373, 372}, {{16, 69}, {3, 73}, {10, 27}}, 0x20, 0},
            {{0, 5, 19, 17}, {359, 367, 366}, {371, 379, 378}, {{28, 17}, {22, 21}, {73, 25}}, 0x20, 0},
            {{0, 9, 13, 12}, {361, 365, 364}, {373, 377, 376}, {{29, 72}, {29, 80}, {55, 84}}, 0x20, 0},
        },
        .prims09 = {
            {{8, 19, 21, 27}, {336, 335, 367, 360}, {339, 338, 379, 372}, {{17, 30}, {16, 30}, {22, 27}, {23, 27}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 3699, 1562}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 390, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 11,
            .prim_count = {[6] = 10, [8] = 26, [9] = 1},
            .bbox = {
                {0, -5215, -4582, 0}, {5788, 4244, 2924, 0}, {0, -5215, -4582, 0},
                {5788, -5215, -4582, 0}, {0, -5215, 2924, 0}, {0, 4244, -4582, 0},
            },
        },
        .vertices = {
            {3908, 3444, -1919, 0}, {1740, 3900, -1308, 0}, {5158, 54, 837, 0},
            {4537, 1443, 513, 0}, {1631, 2422, -4001, 0}, {990, 2686, 119, 0},
            {4929, 1159, -3300, 0}, {5789, -1504, -2749, 0}, {548, 2541, 1280, 0},
            {1033, -1567, 2924, 0}, {4783, -872, 592, 0}, {3574, -1630, 2479, 0},
            {2929, -2506, 1940, 0}, {1013, -2280, 2415, 0}, {3901, 2941, -3241, 0},
            {2346, -771, -4582, 0}, {5094, -1283, -1113, 0}, {3916, 2832, -175, 0},
            {1073, 4244, -2235, 0}, {512, 2550, 727, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 6}, {
            {1167, 3920, 213, 0}, {786, 3681, 1617, 0}, {-312, 1392, -3840, 0},
            {1049, 2507, -3064, 0}, {694, 27, -4037, 0}, {1080, 3840, -931, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {1167, 3920, 213, 0}, {786, 3681, 1617, 0}, {-312, 1392, -3840, 0},
            {1049, 2507, -3064, 0}, {694, 27, -4037, 0}, {1080, 3840, -931, 0},
        } },
        .group2 = { {{144, 74, 32, 0}, 12}, {
            {1167, 3920, 213, 0}, {786, 3681, 1617, 0}, {1398, 1869, 3366, 0}, {-1, 3675, 1808, 0},
            {-270, 2722, 3049, 0}, {-352, -918, 3976, 0}, {3357, -1783, 1525, 0},
            {2233, -395, 3411, 0}, {1854, -1967, 3077, 0}, {124, -1256, 3897, 0},
            {442, 3675, 1754, 0}, {-723, 4015, 365, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 12}, {
            {1167, 3920, 213, 0}, {786, 3681, 1617, 0}, {1398, 1869, 3366, 0}, {-1, 3675, 1808, 0},
            {-270, 2722, 3049, 0}, {-352, -918, 3976, 0}, {3357, -1783, 1525, 0},
            {2233, -395, 3411, 0}, {1854, -1967, 3077, 0}, {124, -1256, 3897, 0},
            {442, 3675, 1754, 0}, {-723, 4015, 365, 0},
        } },
        .group4 = { {{144, 74, 32, 0}, 10}, {
            {3002, -108, 2784, 0}, {1398, 1869, 3366, 0}, {-312, 1392, -3840, 0},
            {1594, 361, -3756, 0}, {2723, -1471, -2683, 0}, {3357, -1783, 1525, 0},
            {2233, -395, 3411, 0}, {1049, 2507, -3064, 0}, {694, 27, -4037, 0},
            {3665, -1465, 1095, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(19, 2579), BAG2_COPY_OUT(5, 2565), BAG2_COPY_OUT(1, 2561),
            BAG2_COPY_OUT(18, 2578), BAG2_COPY_OUT(0, 2560), BAG2_COPY_OUT(14, 2574),
            BAG2_COPY_OUT(6, 2566), BAG2_COPY_OUT(7, 2567), BAG2_COPY_OUT(16, 2576),
            BAG2_COPY_OUT(10, 2570), BAG2_COPY_OUT(2, 2562), BAG2_COPY_OUT(3, 2563),
            BAG2_COPY_OUT(17, 2577),
        },
        .copy_in = {
            BAG2_COPY_IN(2048, 20), BAG2_COPY_IN(2049, 21), BAG2_COPY_IN(258, 22),
            BAG2_COPY_IN(259, 23), BAG2_COPY_IN(261, 24), BAG2_COPY_IN(263, 25),
            BAG2_COPY_IN(264, 26), BAG2_COPY_IN(2052, 27), BAG2_COPY_IN(2053, 28),
            BAG2_COPY_IN(2054, 29), BAG2_COPY_IN(265, 30),
        },
        .prims06 = {
            {{0, 6, 14, 15}, {429, 433, 434}, {0, 0}},
            {{0, 7, 15, 24}, {430, 434, 143}, {0, 0}},
            {{0, 29, 4, 28}, {343, 428, 343}, {0, 0}},
            {{0, 3, 2, 11}, {427, 426, 432}, {0, 0}},
            {{0, 15, 7, 6}, {434, 430, 429}, {0, 0}},
            {{0, 23, 26, 16}, {141, 132, 435}, {0, 0}},
            {{0, 16, 26, 10}, {435, 132, 431}, {0, 0}},
            {{0, 16, 7, 23}, {435, 430, 141}, {0, 0}},
            {{0, 2, 10, 11}, {426, 431, 432}, {0, 0}},
            {{0, 24, 23, 7}, {143, 141, 430}, {0, 0}},
        },
        .prims08 = {
            {{0, 28, 4, 14}, {343, 392, 393}, {341, 398, 399}, {{140, 74}, {153, 90}, {185, 84}}, 0x20, 0},
            {{0, 4, 15, 14}, {392, 394, 393}, {398, 400, 399}, {{153, 90}, {173, 103}, {185, 84}}, 0x20, 0},
            {{0, 18, 14, 0}, {395, 393, 390}, {401, 399, 396}, {{156, 69}, {185, 84}, {192, 73}}, 0x20, 0},
            {{0, 1, 0, 17}, {403, 402, 412}, {415, 414, 424}, {{44, 11}, {76, 16}, {73, 25}}, 0x20, 0},
            {{0, 12, 10, 26}, {410, 408, 132}, {422, 420, 139}, {{55, 84}, {81, 69}, {63, 111}}, 0x20, 0},
            {{0, 9, 11, 12}, {407, 409, 410}, {419, 421, 422}, {{29, 72}, {64, 72}, {55, 84}}, 0x20, 0},
            {{0, 20, 9, 13}, {334, 407, 411}, {337, 419, 423}, {{16, 69}, {29, 72}, {29, 80}}, 0x20, 0},
            {{0, 20, 27, 8}, {334, 336, 406}, {337, 339, 418}, {{16, 69}, {17, 30}, {23, 27}}, 0x20, 0},
            {{0, 12, 11, 10}, {410, 409, 408}, {422, 421, 420}, {{55, 84}, {64, 72}, {81, 69}}, 0x20, 0},
            {{0, 29, 24, 15}, {343, 143, 394}, {342, 148, 400}, {{144, 98}, {127, 148}, {115, 103}}, 0x20, 0},
            {{0, 29, 15, 4}, {343, 394, 392}, {342, 400, 398}, {{144, 98}, {173, 103}, {153, 90}}, 0x20, 0},
            {{0, 11, 9, 8}, {409, 407, 406}, {421, 419, 418}, {{64, 72}, {29, 72}, {23, 27}}, 0x20, 0},
            {{0, 8, 3, 11}, {406, 404, 409}, {418, 416, 421}, {{23, 27}, {80, 40}, {64, 72}}, 0x20, 0},
            {{0, 26, 25, 12}, {132, 131, 410}, {139, 138, 422}, {{63, 111}, {48, 98}, {55, 84}}, 0x20, 0},
            {{0, 12, 25, 13}, {410, 131, 411}, {422, 138, 423}, {{55, 84}, {48, 98}, {29, 80}}, 0x20, 0},
            {{0, 22, 13, 25}, {128, 411, 131}, {135, 423, 138}, {{16, 97}, {29, 80}, {48, 98}}, 0x20, 0},
            {{0, 20, 13, 22}, {334, 411, 128}, {337, 423, 135}, {{16, 69}, {29, 80}, {16, 97}}, 0x20, 0},
            {{0, 14, 18, 28}, {393, 395, 343}, {399, 401, 341}, {{185, 84}, {156, 69}, {140, 74}}, 0x20, 0},
            {{0, 17, 5, 1}, {412, 405, 403}, {424, 417, 415}, {{73, 25}, {28, 17}, {44, 11}}, 0x20, 0},
            {{0, 29, 30, 24}, {343, 144, 143}, {342, 149, 148}, {{144, 98}, {144, 147}, {127, 148}}, 0x20, 0},
            {{0, 0, 1, 18}, {390, 391, 395}, {396, 397, 401}, {{192, 73}, {167, 65}, {156, 69}}, 0x20, 0},
            {{0, 8, 17, 3}, {406, 412, 404}, {418, 424, 416}, {{23, 27}, {73, 25}, {80, 40}}, 0x20, 0},
            {{0, 17, 8, 19}, {412, 406, 413}, {424, 418, 425}, {{73, 25}, {23, 27}, {22, 21}}, 0x20, 0},
            {{0, 8, 9, 20}, {406, 407, 334}, {418, 419, 337}, {{23, 27}, {29, 72}, {16, 69}}, 0x20, 0},
            {{0, 17, 19, 5}, {412, 413, 405}, {424, 425, 417}, {{73, 25}, {22, 21}, {28, 17}}, 0x20, 0},
            {{0, 12, 13, 9}, {410, 411, 407}, {422, 423, 419}, {{55, 84}, {29, 80}, {29, 72}}, 0x20, 0},
        },
        .prims09 = {
            {{8, 27, 21, 19}, {413, 335, 336, 406}, {425, 338, 339, 418}, {{22, 27}, {16, 30}, {17, 30}, {23, 27}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3699, 1562}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 9, .normal_base = 436, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 11,
            .prim_count = {[6] = 20},
            .bbox = {
                {-1740, -958, -1423, 0}, {1740, 2011, 2067, 0}, {-2364, -958, 853, 0},
                {-443, -958, -2021, 0}, {211, -958, 2574, 0}, {-2364, 2011, 853, 0},
            },
        },
        .vertices = {
            {969, 1842, -747, 0}, {547, 988, 2068, 0}, {-547, 988, 2068, 0}, {-969, 1842, -747, 0},
            {0, 1715, -1255, 0}, {-1043, 1247, 1329, 0}, {1043, 1247, 1329, 0},
            {1589, 2011, 114, 0}, {-1589, 2011, 114, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 9}, {
            {2451, 1192, -3058, 0}, {1980, -1108, 3410, 0}, {-1980, -1108, 3410, 0},
            {-2451, 1192, -3058, 0}, {0, 1198, -3917, 0}, {-2956, 146, 2832, 0},
            {2956, 146, 2832, 0}, {3878, 729, -1098, 0}, {-3878, 729, -1098, 0},
        } },
        .group1 = { {{0, 0, 0, 0}, 5}, {
            {2451, 1192, -3058, 0}, {-2451, 1192, -3058, 0}, {0, 1198, -3917, 0},
            {3878, 729, -1098, 0}, {-3878, 729, -1098, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 2818), BAG2_COPY_OUT(5, 2821), BAG2_COPY_OUT(8, 2824),
            BAG2_COPY_OUT(3, 2819), BAG2_COPY_OUT(4, 2820), BAG2_COPY_OUT(0, 2816),
            BAG2_COPY_OUT(7, 2823), BAG2_COPY_OUT(6, 2822), BAG2_COPY_OUT(1, 2817),
        },
        .copy_in = {
            BAG2_COPY_IN(2579, 9), BAG2_COPY_IN(2305, 10), BAG2_COPY_IN(2561, 11),
            BAG2_COPY_IN(2309, 12), BAG2_COPY_IN(2565, 13), BAG2_COPY_IN(2323, 14),
            BAG2_COPY_IN(2322, 15), BAG2_COPY_IN(2578, 16), BAG2_COPY_IN(2049, 17),
            BAG2_COPY_IN(2051, 18), BAG2_COPY_IN(2053, 19),
        },
        .prims06 = {
            {{0, 7, 0, 16}, {443, 436, 395}, {0, 0}},
            {{0, 11, 7, 16}, {403, 443, 395}, {0, 0}},
            {{0, 6, 7, 11}, {442, 443, 403}, {0, 0}},
            {{0, 10, 8, 5}, {357, 444, 441}, {0, 0}},
            {{0, 16, 0, 4}, {395, 436, 440}, {0, 0}},
            {{0, 5, 17, 14}, {441, 335, 367}, {0, 0}},
            {{0, 9, 17, 6}, {413, 335, 442}, {0, 0}},
            {{0, 13, 9, 6}, {405, 413, 442}, {0, 0}},
            {{0, 15, 8, 10}, {349, 444, 357}, {0, 0}},
            {{0, 5, 14, 12}, {441, 367, 359}, {0, 0}},
            {{0, 2, 17, 5}, {438, 335, 441}, {0, 0}},
            {{0, 15, 3, 8}, {349, 439, 444}, {0, 0}},
            {{0, 6, 17, 1}, {442, 335, 437}, {0, 0}},
            {{0, 1, 17, 2}, {437, 335, 438}, {0, 0}},
            {{0, 15, 18, 4}, {349, 343, 440}, {0, 0}},
            {{0, 18, 19, 4}, {343, 343, 440}, {0, 0}},
            {{0, 4, 19, 16}, {440, 343, 395}, {0, 0}},
            {{0, 4, 3, 15}, {440, 439, 349}, {0, 0}},
            {{0, 5, 12, 10}, {441, 359, 357}, {0, 0}},
            {{0, 11, 13, 6}, {403, 405, 442}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 6985, 334}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 151, .normal_base = 450, .group_count_a = 14, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 9,
            .prim_count = {[4] = 14, [5] = 21, [6] = 135, [7] = 18, [8] = 76, [9] = 3},
            .bbox = {
                {-3442, -1587, -4130, 0}, {3442, 7340, 4023, 0}, {-4931, -1587, 28, 0},
                {-120, -1587, -5024, 0}, {123, -1587, 4841, 0}, {-4931, 7340, 28, 0},
            },
        },
        .vertices = {
            {-3442, 2831, -1202, 0}, {-3308, 3272, -753, 0}, {-2705, 1008, -530, 0},
            {-3159, 1865, -1100, 0}, {-1327, 6468, 907, 0}, {-2092, 1302, 2307, 0},
            {-1099, 3222, 3332, 0}, {-1781, 3549, 2811, 0}, {-728, 2851, 3405, 0},
            {-2433, 3363, 1424, 0}, {-904, 2040, 3331, 0}, {2725, 5142, -729, 0},
            {1327, 6468, 907, 0}, {646, 5612, 2488, 0}, {2092, 1302, 2307, 0}, {1410, 978, 2917, 0},
            {2323, 3604, 2335, 0}, {1781, 3549, 2811, 0}, {2712, 3293, 1462, 0},
            {2518, 2628, 2327, 0}, {0, 6462, 1614, 0}, {196, 478, 3744, 0}, {-646, 5612, 2488, 0},
            {609, 185, -2260, 0}, {-2349, 4760, 1219, 0}, {2349, 4760, 1219, 0},
            {2051, 5406, 1162, 0}, {-1052, 23, 2364, 0}, {1788, 3706, 2263, 0},
            {-2290, 2565, 1269, 0}, {-2784, 2967, 78, 0}, {-1973, 1302, 2135, 0},
            {-645, 676, 2752, 0}, {-1410, 978, 2917, 0}, {-2323, 3604, 2335, 0},
            {-1042, 3324, 2958, 0}, {-198, 505, 2911, 0}, {-426, 973, 2993, 0},
            {-1758, 2287, 3026, 0}, {-1488, 5036, 2360, 0}, {1973, 1302, 2135, 0},
            {632, 4205, 3066, 0}, {1099, 3222, 3332, 0}, {188, 2317, 3085, 0}, {188, 2188, 3391, 0},
            {728, 2851, 3405, 0}, {682, 2943, 3133, 0}, {1042, 3324, 2958, 0}, {426, 973, 2993, 0},
            {904, 2040, 3331, 0}, {1758, 2287, 3026, 0}, {1488, 5036, 2360, 0}, {0, 25, 3006, 0},
            {0, 262, 2933, 0}, {-2250, 1234, 1669, 0}, {-305, 84, 3012, 0}, {321, -396, 2799, 0},
            {218, -523, 2597, 0}, {310, 732, 4024, 0}, {645, 676, 2752, 0}, {305, 84, 3012, 0},
            {198, 505, 2911, 0}, {485, -1395, 2468, 0}, {0, -117, 2787, 0}, {-321, -396, 2799, 0},
            {-310, 732, 4024, 0}, {-632, 4205, 3066, 0}, {-188, 2317, 3085, 0},
            {-188, 2188, 3391, 0}, {-196, 478, 3744, 0}, {-485, -1395, 2468, 0},
            {-218, -523, 2597, 0}, {-2712, 3293, 1462, 0}, {-2518, 2628, 2327, 0},
            {-2051, 5406, 1162, 0}, {1052, 23, 2364, 0}, {-1788, 3706, 2263, 0},
            {2290, 2565, 1269, 0}, {-2725, 5142, -729, 0}, {-682, 2943, 3133, 0},
            {0, 3426, 3188, 0}, {2366, 1829, 1473, 0}, {-2366, 1829, 1473, 0},
            {2772, 1886, -1087, 0}, {544, 1241, 3033, 0}, {-544, 1241, 3033, 0},
            {-2429, 1024, -34, 0}, {-2681, 2137, -19, 0}, {-1589, -70, 2024, 0},
            {3442, 2831, -1202, 0}, {3308, 3272, -753, 0}, {2047, -247, -25, 0},
            {3159, 1865, -1100, 0}, {1359, -987, 1084, 0}, {2433, 3363, 1424, 0},
            {-609, 185, -2260, 0}, {-2333, 1033, -527, 0}, {2518, 2579, -2417, 0},
            {1684, 347, -1457, 0}, {-2446, 4127, -2582, 0}, {-2040, 5555, -2390, 0},
            {-1359, -987, 1084, 0}, {2446, 4127, -2582, 0}, {2040, 5555, -2390, 0},
            {2705, 1008, -530, 0}, {2250, 1234, 1669, 0}, {0, 7131, 10, 0}, {298, -1587, 2077, 0},
            {-298, -1587, 2077, 0}, {-1313, 3585, -3649, 0}, {-2047, -247, -25, 0},
            {2333, 1033, -527, 0}, {1313, 3585, -3649, 0}, {-2518, 2579, -2417, 0},
            {-1719, 6600, -619, 0}, {1719, 6600, -619, 0}, {-1684, 347, -1457, 0},
            {-2772, 1886, -1087, 0}, {2681, 2137, -19, 0}, {2429, 1024, -34, 0},
            {1589, -70, 2024, 0}, {524, 1268, 2789, 0}, {-524, 1268, 2789, 0}, {2784, 2967, 78, 0},
            {182, 1852, 3350, 0}, {-182, 1852, 3350, 0}, {-2833, 2831, 1376, 0},
            {2833, 2831, 1376, 0}, {-1355, 1014, 2610, 0}, {1355, 1014, 2610, 0},
            {2667, 1944, 1544, 0}, {-2667, 1944, 1544, 0}, {-784, 6927, -1792, 0},
            {784, 6927, -1792, 0}, {657, 6195, -4031, 0}, {662, 7341, -3156, 0},
            {-657, 6195, -4031, 0}, {-663, 7341, -3156, 0}, {784, 5321, -3377, 0},
            {-784, 5321, -3377, 0}, {1320, 1419, -3184, 0}, {-1320, 1419, -3184, 0},
            {-3, 7279, -4131, 0}, {-2927, 3457, -677, 0}, {2927, 3457, -677, 0},
            {2874, 2801, -1199, 0}, {-2874, 2801, -1199, 0}, {-1671, -360, -84, 0},
            {1671, -360, -84, 0}, {1369, 749, 2630, 0}, {-1369, 749, 2630, 0},
        },
        .group0 = { {{0, 0, 0, 0}, 52}, {
            {-1991, 3142, 1714, 0}, {-3711, 468, 1670, 0}, {3819, 1480, -14, 0},
            {1991, 3142, 1714, 0}, {1018, 2471, 3104, 0}, {0, 3476, 2166, 0},
            {-1018, 2471, 3104, 0}, {1353, -1998, -3310, 0}, {-3644, 919, 1629, 0},
            {3644, 919, 1629, 0}, {3230, 2094, 1401, 0}, {-2643, 1428, 2784, 0},
            {994, 815, 3889, 0}, {2643, 1428, 2784, 0}, {-994, 815, 3889, 0},
            {-3230, 2094, 1401, 0}, {-3819, 1480, -14, 0}, {0, -3, 4096, 0},
            {2523, -1797, -2680, 0}, {3711, 468, 1670, 0}, {-1353, -1998, -3310, 0},
            {-2714, -2775, -1308, 0}, {3432, -908, -2044, 0}, {3037, -2074, -1804, 0},
            {-3645, 540, -1788, 0}, {-2878, 2181, -1933, 0}, {3645, 540, -1788, 0},
            {2878, 2181, -1933, 0}, {0, 4047, 635, 0}, {-1689, 21, -3731, 0},
            {2714, -2775, -1308, 0}, {1689, 21, -3731, 0}, {-3432, -908, -2044, 0},
            {-2662, 3110, 116, 0}, {2662, 3110, 116, 0}, {-3037, -2074, -1804, 0},
            {-2523, -1797, -2680, 0}, {-1910, 3558, -687, 0}, {1910, 3558, -688, 0},
            {2390, -300, -3313, 0}, {2365, 3303, -524, 0}, {-2394, -303, -3309, 0},
            {-2369, 3301, -521, 0}, {2074, 584, -3484, 0}, {-2074, 584, -3484, 0},
            {1710, -1929, -3183, 0}, {-1710, -1929, -3183, 0}, {-4, 2571, -3189, 0},
            {-4045, 628, 144, 0}, {4045, 628, 144, 0}, {4033, -190, -689, 0},
            {-4033, -190, -689, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 39}, {
            {-3566, -796, 1851, 0}, {-3552, -732, 1903, 0}, {-3558, -774, 1876, 0},
            {-3598, -794, 1790, 0}, {-3644, 919, 1629, 0}, {3644, 919, 1629, 0},
            {3230, 2094, 1401, 0}, {-1900, -1805, 3148, 0}, {-3869, -249, 1320, 0},
            {-1396, -774, 3772, 0}, {-234, 1075, 3945, 0}, {-2643, 1428, 2784, 0},
            {2643, 1428, 2784, 0}, {0, 974, 3978, 0}, {-1227, -1263, 3698, 0},
            {1396, -774, 3772, 0}, {1227, -1263, 3698, 0}, {234, 1075, 3945, 0},
            {-3230, 2094, 1401, 0}, {1900, -1805, 3148, 0}, {-3338, -894, -2199, 0},
            {-3744, -779, 1466, 0}, {-3066, -1608, 2189, 0}, {3566, -796, 1851, 0},
            {3552, -732, 1903, 0}, {3378, -2171, -808, 0}, {3598, -794, 1790, 0},
            {2579, -3182, 49, 0}, {-2579, -3182, 49, 0}, {3558, -774, 1876, 0},
            {-3378, -2171, -808, 0}, {3744, -779, 1466, 0}, {3338, -894, -2199, 0},
            {3066, -1608, 2189, 0}, {3869, -249, 1320, 0}, {-2900, -2489, -1473, 0},
            {2900, -2489, -1473, 0}, {2065, -1148, 3346, 0}, {-2065, -1148, 3346, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 40}, {
            {-3010, -2515, 1180, 0}, {1802, 3463, 1240, 0}, {-1784, 2275, 2902, 0},
            {2838, 2682, 1237, 0}, {-947, 3976, -263, 0}, {3010, -2515, 1180, 0},
            {-19, -4061, -531, 0}, {2522, 2861, 1494, 0}, {1784, 2275, 2902, 0},
            {3206, 2461, 666, 0}, {206, 4064, 468, 0}, {-1819, -2687, -2500, 0},
            {-3509, -2108, -143, 0}, {-1515, -3631, -1139, 0}, {19, -4061, -531, 0},
            {-2522, 2861, 1494, 0}, {1515, -3631, -1139, 0}, {-1802, 3463, 1240, 0},
            {-1695, 3403, 1523, 0}, {-2838, 2682, 1237, 0}, {1695, 3403, 1523, 0},
            {-3206, 2461, 666, 0}, {-206, 4064, 468, 0}, {1819, -2687, -2500, 0},
            {1658, -2351, -2916, 0}, {-1658, -2351, -2916, 0}, {-2542, -3209, -125, 0},
            {2542, -3209, -125, 0}, {947, 3976, -263, 0}, {3509, -2108, -143, 0},
            {-3514, -2104, 48, 0}, {3514, -2104, 48, 0}, {-3944, -1058, -317, 0},
            {3944, -1058, -317, 0}, {3488, -1986, -815, 0}, {-3488, -1986, -815, 0},
            {-4045, 628, 144, 0}, {4045, 628, 144, 0}, {4033, -190, -689, 0},
            {-4033, -190, -689, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 14}, {
            {-1900, -1805, 3148, 0}, {1064, -2232, 3266, 0}, {1772, -2117, 3026, 0},
            {-1772, -2117, 3026, 0}, {-1064, -2232, 3266, 0}, {1900, -1805, 3148, 0},
            {-3066, -1608, 2189, 0}, {3378, -2171, -808, 0}, {2579, -3182, 49, 0},
            {-2579, -3182, 49, 0}, {1130, -3922, 346, 0}, {-1130, -3922, 346, 0},
            {-3378, -2171, -808, 0}, {3066, -1608, 2189, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 14}, {
            {-1900, -1805, 3148, 0}, {1064, -2232, 3266, 0}, {1772, -2117, 3026, 0},
            {-1772, -2117, 3026, 0}, {-1064, -2232, 3266, 0}, {1900, -1805, 3148, 0},
            {-3066, -1608, 2189, 0}, {3378, -2171, -808, 0}, {2579, -3182, 49, 0},
            {-2579, -3182, 49, 0}, {1130, -3922, 346, 0}, {-1130, -3922, 346, 0},
            {-3378, -2171, -808, 0}, {3066, -1608, 2189, 0},
        } },
        .group5 = { {{144, 74, 32, 0}, 8}, {
            {-1726, -127, 3712, 0}, {0, -3439, 2224, 0}, {-1227, -1263, 3698, 0},
            {1192, -1645, 3557, 0}, {1227, -1263, 3698, 0}, {0, -1976, 3588, 0},
            {-1192, -1645, 3557, 0}, {1726, -127, 3712, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 8}, {
            {-1726, -127, 3712, 0}, {0, -3439, 2224, 0}, {-1227, -1263, 3698, 0},
            {1192, -1645, 3557, 0}, {1227, -1263, 3698, 0}, {0, -1976, 3588, 0},
            {-1192, -1645, 3557, 0}, {1726, -127, 3712, 0},
        } },
        .group7 = { {{127, 127, 127, 0}, 30}, {
            {-3010, -2515, 1180, 0}, {-1585, 43, 3777, 0}, {-1784, 2275, 2902, 0},
            {-613, -236, 4043, 0}, {-732, -730, 3963, 0}, {3010, -2515, 1180, 0},
            {1585, -1115, 3609, 0}, {2522, 2861, 1494, 0}, {1784, 2275, 2902, 0},
            {3206, 2461, 666, 0}, {3467, -29, 2180, 0}, {-1585, -1115, 3609, 0},
            {-2522, 2861, 1494, 0}, {-2358, -331, 3333, 0}, {1585, 43, 3777, 0},
            {174, -440, 4069, 0}, {613, -236, 4043, 0}, {732, -730, 3963, 0}, {2358, -331, 3333, 0},
            {-174, -440, 4069, 0}, {-3206, 2461, 666, 0}, {-3467, -29, 2180, 0},
            {297, -1542, 3783, 0}, {-297, -1542, 3783, 0}, {203, -138, 4089, 0},
            {-203, -138, 4089, 0}, {-3944, -1058, -317, 0}, {3944, -1058, -317, 0},
            {3488, -1986, -815, 0}, {-3488, -1986, -815, 0},
        } },
        .group8 = { {{127, 127, 127, 0}, 8}, {
            {-1910, 3558, -687, 0}, {1910, 3558, -688, 0}, {2390, -300, -3313, 0},
            {2365, 3303, -524, 0}, {-2394, -303, -3309, 0}, {-2369, 3301, -521, 0},
            {2074, 584, -3484, 0}, {-2074, 584, -3484, 0},
        } },
        .group9 = { {{144, 74, 32, 0}, 57}, {
            {133, 1357, -3862, 0}, {1576, 3262, -1911, 0}, {275, -3571, -1988, 0},
            {140, -1349, -3865, 0}, {1740, -3564, 1023, 0}, {-1900, -1805, 3148, 0},
            {2692, 3032, -582, 0}, {-3135, -407, 2605, 0}, {-3303, -1787, 1636, 0},
            {-2380, -3332, -102, 0}, {-2930, 606, 2797, 0}, {3135, -407, 2605, 0},
            {2930, 606, 2797, 0}, {0, -4076, 403, 0}, {-3769, -934, 1303, 0},
            {1192, -1645, 3557, 0}, {1064, -2232, 3266, 0}, {3293, -359, 2409, 0},
            {3303, -1787, 1636, 0}, {2380, -3332, -102, 0}, {-1192, -1645, 3557, 0},
            {-3293, -359, 2409, 0}, {-1740, -3564, 1023, 0}, {-1064, -2232, 3266, 0},
            {1900, -1805, 3148, 0}, {3777, 117, 1580, 0}, {-3777, 117, 1580, 0},
            {2523, -1797, -2680, 0}, {-1947, -3575, -453, 0}, {-3066, -1608, 2189, 0},
            {-133, 1357, -3862, 0}, {-1576, 3262, -1911, 0}, {-140, -1349, -3865, 0},
            {2579, -3182, 49, 0}, {-2714, -2775, -1308, 0}, {-2579, -3182, 49, 0},
            {-275, -3571, -1988, 0}, {3769, -934, 1303, 0}, {1130, -3922, 346, 0},
            {-1130, -3922, 346, 0}, {2714, -2775, -1308, 0}, {-2523, -1797, -2680, 0},
            {1947, -3575, -453, 0}, {3066, -1608, 2189, 0}, {2649, 1127, 2914, 0},
            {-2649, 1127, 2914, 0}, {-2692, 3032, -582, 0}, {3094, 354, 2660, 0},
            {-3094, 354, 2660, 0}, {-1782, 903, 3576, 0}, {1782, 903, 3576, 0},
            {-1229, 2296, -3162, 0}, {1229, 2296, -3162, 0}, {-2900, -2489, -1473, 0},
            {2900, -2489, -1473, 0}, {2065, -1148, 3346, 0}, {-2065, -1148, 3346, 0},
        } },
        .group10 = { {{144, 74, 32, 0}, 17}, {
            {-3711, 468, 1670, 0}, {-3644, 919, 1629, 0}, {3644, 919, 1629, 0},
            {3121, 502, 2605, 0}, {-2167, 422, 3450, 0}, {-2643, 1428, 2784, 0},
            {994, 815, 3889, 0}, {34, -374, 4079, 0}, {716, 43, 4033, 0}, {2167, 422, 3450, 0},
            {2643, 1428, 2784, 0}, {-994, 815, 3889, 0}, {-34, -374, 4079, 0},
            {-3121, 502, 2605, 0}, {-716, 43, 4033, 0}, {0, -3, 4096, 0}, {3711, 468, 1670, 0},
        } },
        .group11 = { {{127, 127, 127, 0}, 17}, {
            {-3711, 468, 1670, 0}, {-3644, 919, 1629, 0}, {3644, 919, 1629, 0},
            {3121, 502, 2605, 0}, {-2167, 422, 3450, 0}, {-2643, 1428, 2784, 0},
            {994, 815, 3889, 0}, {34, -374, 4079, 0}, {716, 43, 4033, 0}, {2167, 422, 3450, 0},
            {2643, 1428, 2784, 0}, {-994, 815, 3889, 0}, {-34, -374, 4079, 0},
            {-3121, 502, 2605, 0}, {-716, 43, 4033, 0}, {0, -3, 4096, 0}, {3711, 468, 1670, 0},
        } },
        .group12 = { {{144, 74, 32, 0}, 16}, {
            {-3587, 864, 1779, 0}, {-3869, -249, 1320, 0}, {-3769, -934, 1303, 0},
            {3587, 864, 1779, 0}, {3777, 117, 1580, 0}, {-3777, 117, 1580, 0},
            {-3841, -977, 1033, 0}, {-3744, -779, 1466, 0}, {-3066, -1608, 2189, 0},
            {3378, -2171, -808, 0}, {3769, -934, 1303, 0}, {-3378, -2171, -808, 0},
            {3744, -779, 1466, 0}, {3841, -977, 1033, 0}, {3066, -1608, 2189, 0},
            {3869, -249, 1320, 0},
        } },
        .group13 = { {{127, 127, 127, 0}, 16}, {
            {-3587, 864, 1779, 0}, {-3869, -249, 1320, 0}, {-3769, -934, 1303, 0},
            {3587, 864, 1779, 0}, {3777, 117, 1580, 0}, {-3777, 117, 1580, 0},
            {-3841, -977, 1033, 0}, {-3744, -779, 1466, 0}, {-3066, -1608, 2189, 0},
            {3378, -2171, -808, 0}, {3769, -934, 1303, 0}, {-3378, -2171, -808, 0},
            {3744, -779, 1466, 0}, {3841, -977, 1033, 0}, {3066, -1608, 2189, 0},
            {3869, -249, 1320, 0},
        } },
        .group14 = { {{89, 89, 89, 3}, 30}, {
            {-4816, -4024, 1888, 0}, {-2535, 69, 6043, 0}, {-2854, 3639, 4643, 0},
            {-981, -378, 6469, 0}, {-1172, -1168, 6341, 0}, {4816, -4024, 1888, 0},
            {2536, -1784, 5774, 0}, {4036, 4577, 2390, 0}, {2854, 3639, 4643, 0},
            {5129, 3937, 1065, 0}, {5548, -46, 3488, 0}, {-2536, -1784, 5774, 0},
            {-4036, 4577, 2390, 0}, {-3773, -529, 5332, 0}, {2535, 69, 6043, 0},
            {278, -705, 6510, 0}, {981, -378, 6469, 0}, {1172, -1168, 6341, 0},
            {3773, -529, 5332, 0}, {-278, -705, 6510, 0}, {-5129, 3937, 1065, 0},
            {-5548, -46, 3488, 0}, {475, -2467, 6053, 0}, {-475, -2467, 6053, 0},
            {324, -221, 6542, 0}, {-324, -221, 6542, 0}, {-6311, -1693, -508, 0},
            {6311, -1693, -508, 0}, {5581, -3178, -1304, 0}, {-5581, -3178, -1304, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2817, 151), BAG2_COPY_IN(2818, 152), BAG2_COPY_IN(2819, 153),
            BAG2_COPY_IN(2822, 154), BAG2_COPY_IN(2821, 155), BAG2_COPY_IN(2816, 156),
            BAG2_COPY_IN(2820, 157), BAG2_COPY_IN(2823, 158), BAG2_COPY_IN(2824, 159),
        },
        .prims04 = {
            {{0, 29, 30, 126}, {552, 553, 573}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 127, 123, 77}, {574, 570, 564}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
            {{0, 143, 72, 126}, {577, 562, 573}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 146, 143, 30}, {580, 577, 553}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 9, 72, 143}, {545, 562, 577}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 7, 34, 76}, {543, 556, 563}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
            {{0, 122, 85, 125}, {568, 568, 572}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 127, 18, 144}, {574, 550, 578}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 123, 144, 145}, {570, 578, 579}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 126, 30, 143}, {573, 553, 577}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 144, 18, 94}, {578, 550, 569}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
            {{0, 28, 16, 17}, {551, 548, 549}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 144, 123, 127}, {578, 570, 574}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 124, 84, 121}, {571, 567, 567}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
        },
        .prims05 = {
            {{122, 128, 33, 85}, {568, 555, 555, 568}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{137, 135, 133, 132}, {655, 656, 658, 660}, {{240, 15}, {240, 15}, {240, 0}, {240, 0}}, 0x00, 3, {0, 0}},
            {{79, 67, 68, 8}, {544, 561, 561, 544}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{79, 8, 6, 35}, {542, 542, 544, 544}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{31, 5, 33, 128}, {555, 555, 541, 554}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{6, 7, 76, 35}, {542, 563, 543, 542}, {{240, 8}, {240, 8}, {240, 6}, {240, 6}}, 0x00, 3, {0, 0}},
            {{9, 76, 34, 72}, {562, 556, 563, 545}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{82, 29, 126, 131}, {576, 573, 552, 566}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{136, 137, 132, 139}, {662, 655, 660, 659}, {{255, 15}, {240, 15}, {240, 0}, {255, 0}}, 0x00, 3, {0, 0}},
            {{136, 139, 138, 134}, {657, 661, 662, 659}, {{255, 0}, {255, 15}, {255, 15}, {255, 0}}, 0x00, 3, {0, 0}},
            {{42, 47, 28, 17}, {549, 551, 558, 558}, {{240, 6}, {240, 8}, {240, 8}, {240, 6}}, 0x00, 3, {0, 0}},
            {{68, 67, 43, 44}, {559, 559, 561, 561}, {{240, 6}, {240, 8}, {240, 8}, {240, 6}}, 0x00, 3, {0, 0}},
            {{46, 45, 44, 43}, {559, 559, 560, 560}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{46, 47, 42, 45}, {560, 558, 558, 560}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{40, 129, 15, 14}, {546, 547, 547, 557}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{94, 18, 16, 28}, {551, 548, 550, 569}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{81, 130, 127, 77}, {564, 574, 575, 565}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{40, 14, 130, 81}, {565, 575, 546, 557}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{31, 82, 131, 5}, {541, 576, 566, 554}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{121, 84, 15, 129}, {547, 547, 567, 567}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{134, 138, 133, 135}, {658, 656, 661, 657}, {{240, 0}, {240, 15}, {255, 15}, {255, 0}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 132, 133, 106}, {487, 488, 478}, {0, 0}},
            {{0, 23, 95, 157}, {457, 470, 447}, {0, 0}},
            {{0, 150, 27, 88}, {540, 509, 524}, {0, 0}},
            {{0, 78, 74, 24}, {466, 465, 458}, {0, 0}},
            {{0, 37, 32, 150}, {673, 671, 719}, {0, 0}},
            {{0, 106, 133, 115}, {478, 488, 484}, {0, 0}},
            {{0, 65, 32, 37}, {684, 671, 673}, {0, 0}},
            {{0, 41, 13, 51}, {462, 454, 463}, {0, 0}},
            {{0, 114, 4, 74}, {483, 450, 465}, {0, 0}},
            {{0, 99, 78, 143}, {474, 466, 498}, {0, 0}},
            {{0, 78, 99, 100}, {466, 474, 475}, {0, 0}},
            {{0, 143, 78, 24}, {498, 466, 458}, {0, 0}},
            {{0, 113, 146, 117}, {482, 501, 486}, {0, 0}},
            {{0, 36, 69, 53}, {672, 685, 676}, {0, 0}},
            {{0, 153, 157, 95}, {446, 447, 470}, {0, 0}},
            {{0, 2, 3, 87}, {504, 505, 523}, {0, 0}},
            {{0, 140, 23, 98}, {495, 457, 473}, {0, 0}},
            {{0, 149, 59, 48}, {718, 681, 675}, {0, 0}},
            {{0, 147, 86, 110}, {537, 522, 532}, {0, 0}},
            {{0, 148, 154, 93}, {717, 442, 696}, {0, 0}},
            {{0, 116, 95, 141}, {485, 470, 496}, {0, 0}},
            {{0, 139, 132, 100}, {494, 487, 475}, {0, 0}},
            {{0, 153, 95, 116}, {446, 470, 485}, {0, 0}},
            {{0, 136, 134, 142}, {491, 489, 497}, {0, 0}},
            {{0, 141, 109, 113}, {496, 479, 482}, {0, 0}},
            {{0, 150, 32, 27}, {540, 511, 509}, {0, 0}},
            {{0, 87, 86, 2}, {523, 522, 504}, {0, 0}},
            {{0, 36, 32, 69}, {672, 671, 685}, {0, 0}},
            {{0, 1, 0, 146}, {664, 663, 715}, {0, 0}},
            {{0, 101, 152, 155}, {698, 438, 441}, {0, 0}},
            {{0, 97, 112, 140}, {472, 481, 495}, {0, 0}},
            {{0, 97, 98, 83}, {472, 473, 468}, {0, 0}},
            {{0, 147, 110, 101}, {537, 532, 530}, {0, 0}},
            {{0, 146, 113, 99}, {501, 482, 474}, {0, 0}},
            {{0, 82, 31, 54}, {689, 670, 677}, {0, 0}},
            {{0, 155, 159, 147}, {441, 444, 716}, {0, 0}},
            {{0, 141, 113, 116}, {496, 482, 485}, {0, 0}},
            {{0, 64, 71, 27}, {683, 686, 668}, {0, 0}},
            {{0, 74, 78, 114}, {465, 466, 483}, {0, 0}},
            {{0, 20, 4, 106}, {455, 450, 478}, {0, 0}},
            {{0, 117, 116, 113}, {486, 485, 482}, {0, 0}},
            {{0, 114, 132, 106}, {483, 487, 478}, {0, 0}},
            {{0, 0, 87, 3}, {502, 523, 505}, {0, 0}},
            {{0, 117, 96, 116}, {486, 471, 485}, {0, 0}},
            {{0, 96, 2, 86}, {697, 665, 691}, {0, 0}},
            {{0, 4, 20, 22}, {450, 455, 456}, {0, 0}},
            {{0, 152, 101, 108}, {438, 698, 702}, {0, 0}},
            {{0, 109, 99, 113}, {479, 474, 482}, {0, 0}},
            {{0, 116, 159, 153}, {485, 449, 446}, {0, 0}},
            {{0, 4, 22, 39}, {450, 456, 461}, {0, 0}},
            {{0, 106, 4, 114}, {478, 450, 483}, {0, 0}},
            {{0, 55, 27, 32}, {516, 509, 511}, {0, 0}},
            {{0, 135, 137, 142}, {490, 492, 497}, {0, 0}},
            {{0, 65, 69, 32}, {684, 685, 671}, {0, 0}},
            {{0, 146, 30, 1}, {715, 669, 664}, {0, 0}},
            {{0, 32, 36, 55}, {511, 512, 516}, {0, 0}},
            {{0, 24, 9, 143}, {458, 451, 498}, {0, 0}},
            {{0, 125, 65, 37}, {711, 684, 673}, {0, 0}},
            {{0, 120, 75, 149}, {535, 521, 539}, {0, 0}},
            {{0, 48, 58, 124}, {675, 680, 710}, {0, 0}},
            {{0, 39, 22, 66}, {461, 456, 464}, {0, 0}},
            {{0, 66, 41, 80}, {464, 462, 467}, {0, 0}},
            {{0, 101, 155, 147}, {698, 441, 716}, {0, 0}},
            {{0, 149, 129, 40}, {718, 713, 674}, {0, 0}},
            {{0, 100, 132, 114}, {475, 487, 483}, {0, 0}},
            {{0, 83, 145, 97}, {468, 500, 472}, {0, 0}},
            {{0, 144, 94, 25}, {499, 469, 459}, {0, 0}},
            {{0, 60, 61, 59}, {518, 519, 517}, {0, 0}},
            {{0, 121, 48, 124}, {707, 675, 710}, {0, 0}},
            {{0, 98, 111, 83}, {473, 480, 468}, {0, 0}},
            {{0, 48, 59, 58}, {675, 681, 680}, {0, 0}},
            {{0, 144, 11, 102}, {499, 452, 476}, {0, 0}},
            {{0, 103, 102, 11}, {477, 476, 452}, {0, 0}},
            {{0, 25, 11, 144}, {459, 452, 499}, {0, 0}},
            {{0, 53, 21, 61}, {676, 667, 682}, {0, 0}},
            {{0, 23, 157, 156}, {457, 447, 445}, {0, 0}},
            {{0, 69, 21, 53}, {685, 667, 676}, {0, 0}},
            {{0, 118, 92, 104}, {533, 528, 531}, {0, 0}},
            {{0, 22, 20, 13}, {456, 455, 454}, {0, 0}},
            {{0, 148, 91, 119}, {538, 527, 534}, {0, 0}},
            {{0, 111, 98, 158}, {480, 473, 448}, {0, 0}},
            {{0, 98, 23, 156}, {473, 457, 445}, {0, 0}},
            {{0, 142, 137, 136}, {497, 492, 491}, {0, 0}},
            {{0, 150, 54, 31}, {719, 677, 670}, {0, 0}},
            {{0, 149, 75, 59}, {539, 521, 517}, {0, 0}},
            {{0, 104, 119, 118}, {531, 534, 533}, {0, 0}},
            {{0, 21, 59, 61}, {667, 681, 682}, {0, 0}},
            {{0, 145, 89, 90}, {714, 693, 694}, {0, 0}},
            {{0, 154, 151, 93}, {442, 437, 696}, {0, 0}},
            {{0, 147, 159, 96}, {716, 444, 697}, {0, 0}},
            {{0, 93, 91, 148}, {529, 527, 538}, {0, 0}},
            {{0, 102, 97, 145}, {476, 472, 500}, {0, 0}},
            {{0, 148, 158, 154}, {717, 443, 442}, {0, 0}},
            {{0, 98, 97, 140}, {473, 472, 495}, {0, 0}},
            {{0, 75, 57, 56}, {687, 679, 678}, {0, 0}},
            {{0, 26, 12, 115}, {460, 453, 484}, {0, 0}},
            {{0, 115, 11, 26}, {484, 452, 460}, {0, 0}},
            {{0, 106, 12, 20}, {478, 453, 455}, {0, 0}},
            {{0, 148, 119, 111}, {717, 705, 703}, {0, 0}},
            {{0, 89, 92, 118}, {525, 528, 533}, {0, 0}},
            {{0, 39, 74, 4}, {461, 465, 450}, {0, 0}},
            {{0, 119, 104, 111}, {705, 699, 703}, {0, 0}},
            {{0, 13, 20, 12}, {454, 455, 453}, {0, 0}},
            {{0, 107, 93, 151}, {701, 696, 437}, {0, 0}},
            {{0, 103, 133, 138}, {477, 488, 493}, {0, 0}},
            {{0, 97, 102, 112}, {472, 476, 481}, {0, 0}},
            {{0, 156, 158, 98}, {445, 448, 473}, {0, 0}},
            {{0, 51, 13, 12}, {463, 454, 453}, {0, 0}},
            {{0, 115, 12, 106}, {484, 453, 478}, {0, 0}},
            {{0, 59, 75, 60}, {517, 521, 518}, {0, 0}},
            {{0, 59, 21, 58}, {681, 667, 680}, {0, 0}},
            {{0, 81, 105, 40}, {688, 700, 674}, {0, 0}},
            {{0, 11, 25, 26}, {452, 459, 460}, {0, 0}},
            {{0, 11, 115, 103}, {452, 484, 477}, {0, 0}},
            {{0, 90, 123, 145}, {694, 709, 714}, {0, 0}},
            {{0, 159, 116, 96}, {449, 485, 471}, {0, 0}},
            {{0, 12, 26, 51}, {453, 460, 463}, {0, 0}},
            {{0, 114, 78, 100}, {483, 466, 475}, {0, 0}},
            {{0, 115, 133, 103}, {484, 488, 477}, {0, 0}},
            {{0, 142, 134, 135}, {497, 489, 490}, {0, 0}},
            {{0, 125, 37, 122}, {711, 673, 708}, {0, 0}},
            {{0, 24, 74, 39}, {506, 520, 513}, {0, 0}},
            {{0, 51, 26, 25}, {514, 508, 507}, {0, 0}},
            {{0, 145, 144, 102}, {500, 499, 476}, {0, 0}},
            {{0, 99, 143, 146}, {474, 498, 501}, {0, 0}},
            {{0, 111, 158, 148}, {703, 443, 717}, {0, 0}},
            {{0, 96, 86, 147}, {697, 691, 716}, {0, 0}},
            {{0, 48, 121, 129}, {675, 707, 713}, {0, 0}},
            {{0, 37, 150, 128}, {673, 719, 712}, {0, 0}},
            {{0, 128, 122, 37}, {712, 708, 673}, {0, 0}},
            {{0, 129, 149, 48}, {713, 718, 675}, {0, 0}},
            {{0, 40, 105, 149}, {674, 700, 718}, {0, 0}},
            {{0, 31, 128, 150}, {670, 712, 719}, {0, 0}},
            {{0, 88, 54, 150}, {692, 677, 719}, {0, 0}},
            {{0, 149, 105, 120}, {718, 700, 706}, {0, 0}},
        },
        .prims07 = {
            {{95, 23, 140, 141}, {496, 495, 457, 470}},
            {{99, 109, 139, 100}, {475, 494, 479, 474}},
            {{138, 139, 109, 112}, {481, 479, 494, 493}},
            {{117, 146, 0, 3}, {666, 663, 715, 704}},
            {{1, 30, 87, 0}, {502, 523, 510, 503}},
            {{96, 117, 3, 2}, {665, 666, 704, 697}},
            {{53, 52, 55, 36}, {512, 516, 515, 515}},
            {{102, 103, 138, 112}, {481, 493, 477, 476}},
            {{83, 92, 89, 145}, {714, 693, 695, 690}},
            {{125, 124, 58, 65}, {684, 680, 710, 711}},
            {{71, 64, 56, 57}, {679, 678, 683, 686}},
            {{66, 22, 13, 41}, {462, 454, 456, 464}},
            {{107, 151, 152, 108}, {702, 438, 437, 701}},
            {{90, 89, 118, 123}, {536, 533, 525, 526}},
            {{69, 65, 58, 21}, {667, 680, 684, 685}},
            {{111, 104, 92, 83}, {690, 695, 699, 703}},
            {{109, 141, 140, 112}, {481, 495, 496, 479}},
            {{53, 61, 60, 52}, {515, 518, 519, 515}},
        },
        .prims08 = {
            {{0, 27, 70, 88}, {581, 584, 587}, {595, 598, 601}, {{169, 194}, {146, 244}, {183, 214}}, 0x20, 1},
            {{0, 27, 55, 63}, {609, 611, 614}, {617, 619, 622}, {{167, 191}, {145, 188}, {134, 198}}, 0x00, 5},
            {{0, 10, 68, 125}, {790, 805, 811}, {629, 644, 650}, {{234, 15}, {231, 5}, {235, 5}}, 0x00, 3},
            {{0, 7, 38, 73}, {788, 799, 807}, {627, 638, 646}, {{231, 5}, {234, 15}, {229, 15}}, 0x00, 3},
            {{0, 72, 34, 73}, {806, 798, 807}, {645, 637, 646}, {{235, 5}, {231, 5}, {234, 15}}, 0x00, 3},
            {{0, 73, 34, 7}, {807, 798, 788}, {646, 637, 627}, {{234, 15}, {235, 5}, {231, 5}}, 0x00, 3},
            {{0, 7, 6, 38}, {788, 787, 799}, {627, 626, 638}, {{235, 5}, {231, 5}, {234, 15}}, 0x00, 3},
            {{0, 73, 5, 131}, {807, 786, 815}, {646, 625, 654}, {{234, 15}, {235, 5}, {231, 5}}, 0x00, 3},
            {{0, 38, 33, 5}, {799, 797, 786}, {638, 636, 625}, {{234, 15}, {235, 5}, {231, 5}}, 0x00, 3},
            {{0, 25, 28, 51}, {722, 723, 730}, {739, 740, 747}, {{93, 5}, {102, 27}, {110, 3}}, 0x20, 0},
            {{0, 125, 85, 10}, {811, 809, 790}, {650, 648, 629}, {{235, 5}, {231, 5}, {234, 15}}, 0x00, 3},
            {{0, 54, 87, 30}, {756, 761, 755}, {772, 777, 771}, {{73, 85}, {108, 66}, {108, 50}}, 0x20, 0},
            {{0, 76, 9, 24}, {733, 720, 721}, {750, 737, 738}, {{102, 27}, {87, 31}, {93, 5}}, 0x20, 0},
            {{0, 14, 15, 50}, {791, 792, 804}, {630, 631, 643}, {{231, 5}, {235, 5}, {234, 15}}, 0x00, 3},
            {{0, 6, 8, 10}, {787, 789, 790}, {626, 628, 629}, {{235, 5}, {231, 5}, {234, 15}}, 0x00, 3},
            {{0, 79, 35, 66}, {734, 724, 731}, {751, 741, 748}, {{117, 35}, {113, 33}, {118, 2}}, 0x20, 0},
            {{0, 80, 79, 66}, {735, 734, 731}, {752, 751, 748}, {{129, 18}, {117, 35}, {118, 2}}, 0x20, 0},
            {{0, 42, 50, 49}, {800, 804, 803}, {639, 643, 642}, {{231, 5}, {234, 15}, {229, 15}}, 0x00, 3},
            {{0, 44, 45, 49}, {801, 802, 803}, {640, 641, 642}, {{231, 5}, {235, 5}, {234, 15}}, 0x00, 3},
            {{0, 27, 71, 70}, {581, 585, 584}, {595, 599, 598}, {{169, 194}, {140, 209}, {146, 244}}, 0x20, 1},
            {{0, 110, 86, 54}, {765, 760, 756}, {781, 776, 772}, {{96, 115}, {106, 90}, {73, 85}}, 0x20, 0},
            {{0, 108, 101, 70}, {592, 590, 584}, {606, 604, 598}, {{144, 255}, {183, 248}, {146, 244}}, 0x20, 1},
            {{0, 87, 54, 86}, {761, 756, 760}, {777, 772, 776}, {{108, 66}, {73, 85}, {106, 90}}, 0x20, 0},
            {{0, 70, 101, 88}, {584, 590, 587}, {598, 604, 601}, {{146, 244}, {183, 248}, {183, 214}}, 0x20, 1},
            {{0, 33, 38, 10}, {797, 799, 790}, {636, 638, 629}, {{231, 5}, {234, 15}, {229, 15}}, 0x00, 3},
            {{0, 39, 66, 35}, {725, 731, 724}, {742, 748, 741}, {{110, 3}, {118, 2}, {113, 33}}, 0x20, 0},
            {{0, 43, 67, 80}, {727, 732, 735}, {744, 749, 752}, {{129, 56}, {134, 54}, {128, 21}}, 0x20, 0},
            {{0, 64, 27, 63}, {615, 609, 614}, {623, 617, 622}, {{146, 207}, {167, 191}, {134, 198}}, 0x00, 5},
            {{0, 55, 52, 63}, {611, 610, 614}, {619, 618, 622}, {{145, 188}, {134, 189}, {134, 198}}, 0x00, 5},
            {{0, 67, 79, 80}, {732, 734, 735}, {749, 751, 752}, {{127, 37}, {117, 35}, {129, 18}}, 0x20, 0},
            {{0, 101, 110, 88}, {590, 593, 587}, {604, 607, 601}, {{183, 248}, {201, 238}, {183, 214}}, 0x20, 1},
            {{0, 49, 50, 15}, {803, 804, 792}, {642, 643, 631}, {{234, 15}, {229, 15}, {231, 5}}, 0x00, 3},
            {{0, 10, 8, 68}, {790, 789, 805}, {629, 628, 644}, {{234, 15}, {235, 5}, {231, 5}}, 0x00, 3},
            {{0, 10, 38, 6}, {790, 799, 787}, {629, 638, 626}, {{234, 15}, {229, 15}, {231, 5}}, 0x00, 3},
            {{0, 80, 46, 43}, {735, 728, 727}, {752, 745, 744}, {{129, 18}, {117, 35}, {127, 37}}, 0x20, 0},
            {{0, 39, 76, 24}, {725, 733, 721}, {742, 750, 738}, {{110, 3}, {102, 27}, {93, 5}}, 0x20, 0},
            {{0, 19, 16, 18}, {796, 793, 795}, {635, 632, 634}, {{234, 15}, {231, 5}, {235, 5}}, 0x00, 3},
            {{0, 120, 62, 75}, {594, 583, 586}, {608, 597, 600}, {{183, 214}, {146, 244}, {169, 194}}, 0x20, 1},
            {{0, 63, 60, 75}, {614, 613, 616}, {622, 621, 624}, {{134, 198}, {145, 188}, {167, 191}}, 0x00, 5},
            {{0, 124, 44, 49}, {810, 801, 803}, {649, 640, 642}, {{231, 5}, {235, 5}, {234, 15}}, 0x00, 3},
            {{0, 19, 50, 17}, {796, 804, 794}, {635, 643, 633}, {{234, 15}, {229, 15}, {231, 5}}, 0x00, 3},
            {{0, 17, 16, 19}, {794, 793, 796}, {633, 632, 635}, {{231, 5}, {235, 5}, {234, 15}}, 0x00, 3},
            {{0, 15, 84, 49}, {792, 808, 803}, {631, 647, 642}, {{231, 5}, {235, 5}, {234, 15}}, 0x00, 3},
            {{0, 17, 50, 42}, {794, 804, 800}, {633, 643, 639}, {{235, 5}, {234, 15}, {231, 5}}, 0x00, 3},
            {{0, 130, 14, 19}, {814, 791, 796}, {653, 630, 635}, {{231, 5}, {235, 5}, {234, 15}}, 0x00, 3},
            {{0, 49, 84, 124}, {803, 808, 810}, {642, 647, 649}, {{234, 15}, {231, 5}, {235, 5}}, 0x00, 3},
            {{0, 123, 118, 105}, {769, 766, 764}, {785, 782, 780}, {{108, 50}, {108, 66}, {73, 85}}, 0x20, 0},
            {{0, 25, 94, 28}, {722, 736, 723}, {739, 753, 740}, {{93, 5}, {87, 31}, {102, 27}}, 0x20, 0},
            {{0, 49, 45, 42}, {803, 802, 800}, {642, 641, 639}, {{234, 15}, {231, 5}, {235, 5}}, 0x00, 3},
            {{0, 41, 47, 46}, {726, 729, 728}, {743, 746, 745}, {{118, 2}, {113, 33}, {117, 35}}, 0x20, 0},
            {{0, 64, 63, 56}, {615, 614, 612}, {623, 622, 620}, {{134, 207}, {134, 199}, {135, 207}}, 0x00, 5},
            {{0, 62, 57, 75}, {583, 582, 586}, {597, 596, 600}, {{146, 244}, {140, 209}, {169, 194}}, 0x20, 1},
            {{0, 105, 119, 91}, {764, 767, 763}, {780, 783, 779}, {{73, 85}, {106, 90}, {96, 115}}, 0x20, 0},
            {{0, 62, 93, 107}, {583, 589, 591}, {597, 603, 605}, {{146, 244}, {183, 248}, {144, 255}}, 0x20, 1},
            {{0, 47, 51, 28}, {729, 730, 723}, {746, 747, 740}, {{113, 33}, {110, 3}, {102, 27}}, 0x20, 0},
            {{0, 119, 105, 118}, {767, 764, 766}, {783, 780, 782}, {{106, 90}, {73, 85}, {108, 66}}, 0x20, 0},
            {{0, 120, 93, 62}, {594, 589, 583}, {608, 603, 597}, {{183, 214}, {183, 248}, {146, 244}}, 0x20, 1},
            {{0, 41, 46, 80}, {726, 728, 735}, {743, 745, 752}, {{118, 2}, {117, 35}, {129, 18}}, 0x20, 0},
            {{0, 63, 75, 56}, {614, 616, 612}, {622, 624, 620}, {{134, 198}, {167, 191}, {146, 207}}, 0x00, 5},
            {{0, 33, 10, 85}, {797, 790, 809}, {636, 629, 648}, {{231, 5}, {234, 15}, {235, 5}}, 0x00, 3},
            {{0, 63, 52, 60}, {614, 610, 613}, {622, 618, 621}, {{134, 198}, {134, 189}, {145, 188}}, 0x00, 5},
            {{0, 120, 91, 93}, {594, 588, 589}, {608, 602, 603}, {{183, 214}, {201, 238}, {183, 248}}, 0x20, 1},
            {{0, 47, 41, 51}, {729, 726, 730}, {746, 743, 747}, {{113, 33}, {118, 2}, {110, 3}}, 0x20, 0},
            {{0, 35, 76, 39}, {724, 733, 725}, {741, 750, 742}, {{113, 33}, {102, 27}, {110, 3}}, 0x20, 0},
            {{0, 30, 29, 82}, {755, 754, 759}, {771, 770, 775}, {{108, 50}, {80, 50}, {71, 64}}, 0x20, 0},
            {{0, 81, 77, 123}, {758, 757, 769}, {774, 773, 785}, {{71, 64}, {80, 50}, {108, 50}}, 0x20, 0},
            {{0, 131, 126, 73}, {815, 812, 807}, {654, 651, 646}, {{235, 5}, {231, 5}, {234, 15}}, 0x00, 3},
            {{0, 19, 127, 130}, {796, 813, 814}, {635, 652, 653}, {{234, 15}, {231, 5}, {235, 5}}, 0x00, 3},
            {{0, 5, 73, 38}, {786, 807, 799}, {625, 646, 638}, {{231, 5}, {234, 15}, {229, 15}}, 0x00, 3},
            {{0, 50, 19, 14}, {804, 796, 791}, {643, 635, 630}, {{234, 15}, {229, 15}, {231, 5}}, 0x00, 3},
            {{0, 82, 54, 30}, {759, 756, 755}, {775, 772, 771}, {{71, 64}, {73, 85}, {108, 50}}, 0x20, 0},
            {{0, 123, 105, 81}, {769, 764, 758}, {785, 780, 774}, {{108, 50}, {73, 85}, {71, 64}}, 0x20, 0},
            {{0, 18, 127, 19}, {795, 813, 796}, {634, 652, 635}, {{231, 5}, {235, 5}, {234, 15}}, 0x00, 3},
            {{0, 73, 126, 72}, {807, 812, 806}, {646, 651, 645}, {{234, 15}, {235, 5}, {231, 5}}, 0x00, 3},
            {{0, 54, 88, 110}, {756, 762, 765}, {772, 778, 781}, {{68, 80}, {55, 101}, {96, 115}}, 0x20, 0},
            {{0, 91, 120, 105}, {763, 768, 764}, {779, 784, 780}, {{96, 115}, {55, 101}, {68, 80}}, 0x20, 0},
        },
        .prims09 = {
            {{124, 125, 68, 44}, {801, 805, 811, 810}, {640, 644, 650, 649}, {{233, 3}, {231, 3}, {231, 6}, {233, 6}}, 0x00, 3, {0, 0}},
            {{107, 108, 70, 62}, {583, 584, 592, 591}, {597, 598, 606, 605}, {{146, 244}, {124, 245}, {124, 255}, {144, 255}}, 0x20, 1, {0, 0}},
            {{57, 62, 70, 71}, {585, 584, 583, 582}, {599, 598, 597, 596}, {{128, 209}, {124, 245}, {146, 244}, {140, 209}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2401, 844}, 0},
    },
    /* node 13: type 1, parent 12, next sibling -1, first child -1, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 56, .normal_base = 816, .group_count_a = 10, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 36, [7] = 36},
            .bbox = {
                {-3786, -9359, -4494, 0}, {3786, 1276, 1348, 0}, {-4369, -9359, -2533, 0},
                {515, -9359, -6156, 0}, {-515, -9359, 2662, 0}, {-4369, 1276, -2533, 0},
            },
        },
        .vertices = {
            {-2913, -9073, -2020, 0}, {0, -6496, -1685, 0}, {-1515, -8675, -870, 0},
            {-1327, -9360, 99, 0}, {1327, -9360, 99, 0}, {1515, -8675, -870, 0},
            {2913, -9073, -2020, 0}, {1690, -8379, -3062, 0}, {1327, -8787, -4139, 0},
            {-1327, -8787, -4139, 0}, {-1690, -8379, -3062, 0}, {0, -8301, -3552, 0},
            {0, -8746, -489, 0}, {-1456, 807, 106, 0}, {-663, 477, 1158, 0}, {663, 477, 1158, 0},
            {1456, 807, 106, 0}, {663, 1136, -945, 0}, {-663, 1136, -945, 0}, {0, 1277, 442, 0},
            {-3786, -6741, -1747, 0}, {-2069, -6945, -560, 0}, {-1725, -7214, 1001, 0},
            {1725, -7214, 1001, 0}, {2069, -6945, -560, 0}, {3786, -6741, -1747, 0},
            {2069, -6536, -2933, 0}, {1725, -6267, -4495, 0}, {-1725, -6267, -4495, 0},
            {-2069, -6536, -2933, 0}, {0, -6419, -3614, 0}, {0, -7062, 120, 0},
            {-2844, -3516, -1148, 0}, {-1554, -3753, -184, 0}, {-1296, -4065, 1085, 0},
            {1296, -4065, 1085, 0}, {1554, -3753, -184, 0}, {2844, -3516, -1148, 0},
            {1554, -3280, -2113, 0}, {1296, -2968, -3382, 0}, {-1296, -2968, -3382, 0},
            {-1554, -3280, -2113, 0}, {0, -3144, -2666, 0}, {0, -3889, 369, 0},
            {-2330, -576, -335, 0}, {-1273, -770, 392, 0}, {-1061, -1026, 1349, 0},
            {1061, -1026, 1349, 0}, {1273, -770, 392, 0}, {2330, -576, -335, 0},
            {1273, -382, -1063, 0}, {1061, -127, -2020, 0}, {-1061, -127, -2020, 0},
            {-1273, -382, -1063, 0}, {0, -271, -1480, 0}, {0, -882, 809, 0},
        },
        .group0 = { {{0, 0, 0, 0}, 7}, {
            {-811, -3945, -746, 0}, {645, -2651, -3055, 0}, {453, -3282, -2408, 0},
            {-2481, -3197, -631, 0}, {-1581, -3726, -630, 0}, {639, -3707, 1621, 0},
            {799, -3340, 2232, 0},
        } },
        .group1 = { {{0, 0, 0, 0}, 18}, {
            {-2289, -1257, 3156, 0}, {1935, -1150, 3422, 0}, {3926, -1094, 414, 0},
            {2385, -397, -3306, 0}, {-1791, -187, -3679, 0}, {-3899, -746, -1007, 0},
            {-2353, -541, 3309, 0}, {-2318, -532, 3335, 0}, {1918, -536, 3579, 0},
            {4021, -494, 604, 0}, {4034, -375, 604, 0}, {2451, 335, -3264, 0},
            {2461, 396, -3250, 0}, {-1850, 490, -3621, 0}, {-3995, -81, -902, 0},
            {-3998, 37, -892, 0}, {-1825, 395, -3646, 0}, {1945, -739, 3528, 0},
        } },
        .group2 = { {{0, 0, 0, 0}, 18}, {
            {-2385, -397, -3306, 0}, {-3926, -1094, 414, 0}, {-1935, -1150, 3422, 0},
            {2289, -1257, 3156, 0}, {3899, -746, -1007, 0}, {1791, -187, -3679, 0},
            {-2451, 335, -3264, 0}, {-4034, -375, 604, 0}, {-4021, -494, 604, 0},
            {-1918, -536, 3579, 0}, {2318, -532, 3335, 0}, {2353, -541, 3309, 0},
            {3998, 37, -892, 0}, {3995, -81, -902, 0}, {1850, 490, -3621, 0},
            {-2461, 396, -3250, 0}, {1825, 395, -3646, 0}, {-1945, -739, 3528, 0},
        } },
        .group3 = { {{0, 0, 0, 0}, 7}, {
            {1581, -3726, -630, 0}, {811, -3945, -746, 0}, {2481, -3197, -631, 0},
            {-453, -3282, -2408, 0}, {-645, -2651, -3055, 0}, {-799, -3340, 2232, 0},
            {-639, -3707, 1621, 0},
        } },
        .group4 = { {{0, 0, 0, 0}, 24}, {
            {-2422, 501, -3265, 0}, {-4014, -212, 788, 0}, {-4019, -93, 786, 0},
            {-1968, -944, 3466, 0}, {2410, -710, 3235, 0}, {2375, -698, 3264, 0},
            {4011, -10, -832, 0}, {4011, 106, -822, 0}, {1919, 295, -3606, 0},
            {-2413, 440, -3281, 0}, {1945, 388, -3584, 0}, {-1946, -739, 3528, 0},
            {-2422, 1122, -3107, 0}, {-3978, 326, 919, 0}, {-3969, 403, 930, 0},
            {-1937, -440, 3582, 0}, {2407, -160, 3310, 0}, {2395, -63, 3322, 0},
            {3969, 760, -667, 0}, {3956, 847, -642, 0}, {1948, 1044, -3449, 0},
            {-2411, 1206, -3084, 0}, {1946, 1183, -3404, 0}, {-1939, -406, 3585, 0},
        } },
        .group5 = { {{0, 0, 0, 0}, 24}, {
            {-2375, -698, 3264, 0}, {-2410, -710, 3235, 0}, {1968, -944, 3466, 0},
            {4019, -93, 786, 0}, {4014, -212, 788, 0}, {2422, 501, -3265, 0}, {2413, 440, -3281, 0},
            {-1919, 295, -3606, 0}, {-4011, 106, -822, 0}, {-4011, -10, -832, 0},
            {-1945, 388, -3584, 0}, {1946, -739, 3528, 0}, {-2395, -63, 3322, 0},
            {-2407, -160, 3310, 0}, {1937, -440, 3582, 0}, {3969, 403, 930, 0}, {3978, 326, 919, 0},
            {2422, 1122, -3107, 0}, {2411, 1206, -3084, 0}, {-1948, 1044, -3449, 0},
            {-3956, 847, -642, 0}, {-3969, 760, -667, 0}, {-1946, 1183, -3404, 0},
            {1939, -406, 3585, 0},
        } },
        .group6 = { {{0, 0, 0, 0}, 24}, {
            {-2393, 1390, -3019, 0}, {-3968, 410, 928, 0}, {-3978, 333, 917, 0},
            {-1963, -372, 3576, 0}, {2414, -245, 3300, 0}, {2424, -343, 3284, 0},
            {3982, 656, -697, 0}, {3992, 568, -722, 0}, {1954, 1319, -3350, 0},
            {-2407, 1308, -3046, 0}, {1958, 1181, -3398, 0}, {-1961, -405, 3573, 0},
            {-2328, 1727, -2894, 0}, {-3912, 844, 874, 0}, {-3939, 560, 975, 0},
            {-1965, -141, 3591, 0}, {2285, 154, 3396, 0}, {2322, -7, 3374, 0},
            {3890, 1240, -326, 0}, {3930, 1016, -545, 0}, {1952, 1757, -3143, 0},
            {-2199, 1942, -2858, 0}, {2075, 1835, -3017, 0}, {-2014, -124, 3564, 0},
        } },
        .group7 = { {{0, 0, 0, 0}, 24}, {
            {-2424, -343, 3284, 0}, {-2414, -245, 3300, 0}, {1963, -372, 3576, 0},
            {3978, 333, 917, 0}, {3968, 410, 928, 0}, {2393, 1390, -3019, 0},
            {2407, 1308, -3046, 0}, {-1954, 1319, -3350, 0}, {-3992, 568, -722, 0},
            {-3982, 656, -697, 0}, {-1958, 1181, -3398, 0}, {1961, -405, 3573, 0},
            {-2322, -7, 3374, 0}, {-2285, 154, 3396, 0}, {1965, -141, 3591, 0}, {3939, 560, 975, 0},
            {3912, 844, 874, 0}, {2328, 1727, -2894, 0}, {2199, 1942, -2858, 0},
            {-1952, 1757, -3143, 0}, {-3930, 1016, -545, 0}, {-3890, 1240, -326, 0},
            {-2075, 1835, -3017, 0}, {2014, -124, 3564, 0},
        } },
        .group8 = { {{0, 0, 0, 0}, 19}, {
            {-1701, 472, 3696, 0}, {2289, 249, 3388, 0}, {3721, 1702, 191, 0},
            {1270, 2629, -2872, 0}, {-2524, 2116, -2435, 0}, {-3777, 1471, 591, 0},
            {-570, 3851, 1275, 0}, {-2405, -83, 3314, 0}, {-1909, -108, 3622, 0},
            {1861, -382, 3629, 0}, {3868, 810, 1076, 0}, {3941, 1089, 237, 0},
            {2350, 1838, -2806, 0}, {1589, 2051, -3170, 0}, {-1844, 1676, -3251, 0},
            {-3878, 1191, -564, 0}, {-3989, 905, 212, 0}, {-2446, 1713, -2804, 0},
            {2253, -119, 3419, 0},
        } },
        .group9 = { {{0, 0, 0, 0}, 19}, {
            {-1270, 2629, -2872, 0}, {-3721, 1702, 191, 0}, {-2289, 249, 3388, 0},
            {1701, 472, 3696, 0}, {3777, 1471, 591, 0}, {2524, 2116, -2435, 0},
            {570, 3851, 1275, 0}, {-2350, 1838, -2806, 0}, {-3941, 1089, 237, 0},
            {-3868, 810, 1076, 0}, {-1861, -382, 3629, 0}, {1909, -108, 3622, 0},
            {2405, -83, 3314, 0}, {3989, 905, 212, 0}, {3878, 1191, -564, 0},
            {1844, 1676, -3251, 0}, {-1589, 2051, -3170, 0}, {2446, 1713, -2804, 0},
            {-2253, -119, 3419, 0},
        } },
        .prims06 = {
            {{0, 10, 1, 11}, {822, 816, 822}, {0, 0}},
            {{0, 11, 1, 7}, {864, 860, 864}, {0, 0}},
            {{0, 5, 6, 7}, {819, 820, 819}, {0, 0}},
            {{0, 10, 0, 2}, {861, 859, 861}, {0, 0}},
            {{0, 2, 1, 10}, {861, 860, 861}, {0, 0}},
            {{0, 7, 8, 11}, {864, 865, 864}, {0, 0}},
            {{0, 2, 3, 12}, {817, 818, 817}, {0, 0}},
            {{0, 12, 1, 2}, {817, 816, 817}, {0, 0}},
            {{0, 7, 1, 5}, {819, 816, 819}, {0, 0}},
            {{0, 12, 4, 5}, {863, 862, 863}, {0, 0}},
            {{0, 5, 1, 12}, {863, 860, 863}, {0, 0}},
            {{0, 11, 9, 10}, {822, 821, 822}, {0, 0}},
            {{0, 53, 52, 18}, {978, 977, 967}, {0, 0}},
            {{0, 13, 19, 45}, {962, 968, 970}, {0, 0}},
            {{0, 16, 19, 50}, {965, 968, 975}, {0, 0}},
            {{0, 13, 44, 53}, {981, 988, 997}, {0, 0}},
            {{0, 48, 47, 15}, {973, 972, 964}, {0, 0}},
            {{0, 55, 46, 14}, {980, 971, 963}, {0, 0}},
            {{0, 54, 51, 17}, {979, 976, 966}, {0, 0}},
            {{0, 54, 19, 18}, {998, 987, 986}, {0, 0}},
            {{0, 45, 19, 14}, {989, 987, 982}, {0, 0}},
            {{0, 50, 19, 17}, {994, 987, 985}, {0, 0}},
            {{0, 45, 44, 13}, {970, 969, 962}, {0, 0}},
            {{0, 55, 19, 15}, {999, 987, 983}, {0, 0}},
            {{0, 53, 19, 13}, {997, 987, 981}, {0, 0}},
            {{0, 48, 19, 16}, {992, 987, 984}, {0, 0}},
            {{0, 17, 19, 54}, {966, 968, 979}, {0, 0}},
            {{0, 15, 47, 55}, {983, 991, 999}, {0, 0}},
            {{0, 16, 49, 48}, {984, 993, 992}, {0, 0}},
            {{0, 14, 46, 45}, {982, 990, 989}, {0, 0}},
            {{0, 18, 52, 54}, {986, 996, 998}, {0, 0}},
            {{0, 18, 19, 53}, {967, 968, 978}, {0, 0}},
            {{0, 17, 51, 50}, {985, 995, 994}, {0, 0}},
            {{0, 15, 19, 48}, {964, 968, 973}, {0, 0}},
            {{0, 50, 49, 16}, {975, 974, 965}, {0, 0}},
            {{0, 14, 19, 55}, {963, 968, 980}, {0, 0}},
        },
        .prims07 = {
            {{12, 3, 22, 31}, {840, 831, 824, 824}},
            {{11, 30, 28, 9}, {846, 855, 857, 846}},
            {{2, 0, 20, 21}, {830, 829, 823, 823}},
            {{7, 26, 27, 8}, {845, 854, 853, 845}},
            {{10, 29, 20, 0}, {841, 847, 856, 841}},
            {{5, 24, 25, 6}, {844, 852, 851, 844}},
            {{2, 21, 22, 3}, {842, 849, 848, 842}},
            {{10, 9, 28, 29}, {838, 837, 828, 828}},
            {{5, 4, 23, 24}, {833, 832, 825, 825}},
            {{12, 31, 23, 4}, {843, 850, 858, 843}},
            {{11, 8, 27, 30}, {839, 836, 827, 827}},
            {{7, 6, 25, 26}, {835, 834, 826, 826}},
            {{36, 37, 25, 24}, {870, 871, 883, 882}},
            {{41, 29, 28, 40}, {910, 898, 899, 911}},
            {{42, 30, 27, 39}, {909, 897, 900, 912}},
            {{34, 43, 31, 22}, {892, 901, 913, 904}},
            {{33, 21, 20, 32}, {902, 890, 891, 903}},
            {{37, 38, 26, 25}, {895, 896, 908, 907}},
            {{35, 36, 24, 23}, {893, 894, 906, 905}},
            {{35, 23, 31, 43}, {889, 877, 869, 881}},
            {{42, 40, 28, 30}, {876, 874, 886, 888}},
            {{38, 39, 27, 26}, {872, 873, 885, 884}},
            {{32, 20, 29, 41}, {887, 875, 866, 878}},
            {{34, 22, 21, 33}, {879, 867, 868, 880}},
            {{54, 52, 40, 42}, {924, 922, 934, 936}},
            {{50, 51, 39, 38}, {920, 921, 933, 932}},
            {{45, 33, 32, 44}, {950, 938, 939, 951}},
            {{49, 50, 38, 37}, {943, 944, 956, 955}},
            {{53, 41, 40, 52}, {958, 946, 947, 959}},
            {{48, 49, 37, 36}, {918, 919, 931, 930}},
            {{47, 48, 36, 35}, {941, 942, 954, 953}},
            {{54, 42, 39, 51}, {957, 945, 948, 960}},
            {{46, 55, 43, 34}, {940, 949, 961, 952}},
            {{46, 34, 33, 45}, {927, 915, 916, 928}},
            {{44, 32, 41, 53}, {935, 923, 914, 926}},
            {{47, 35, 43, 55}, {937, 925, 917, 929}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 7053, -5012}, 0},
    },
    /* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 1000, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
            .prim_count = {[6] = 39, [7] = 4, [8] = 7, [9] = 2},
            .bbox = {
                {-1425, -7993, -1955, 0}, {2503, 1997, 2399, 0}, {-1491, -7993, -1882, 0},
                {2459, -7993, -1979, 0}, {-1385, -7993, 2429, 0}, {-1491, 1997, -1882, 0},
            },
        },
        .vertices = {
            {1997, -400, -1425, 0}, {2315, -5906, -196, 0}, {1901, -5219, -1694, 0},
            {-7, -5219, -1910, 0}, {1769, -6182, 1612, 0}, {2035, -7993, -196, 0},
            {624, -6149, 1987, 0}, {178, -7244, -1518, 0}, {1478, -7244, -1302, 0},
            {-389, -7993, 88, 0}, {2503, -894, -196, 0}, {1905, -1221, 1812, 0},
            {2161, -4426, -196, 0}, {1869, -3317, -1379, 0}, {1615, -3863, 1172, 0},
            {625, -2684, 1604, 0}, {1797, 1271, -52, 0}, {1509, 1216, -1045, 0},
            {1562, 1202, 1442, 0}, {1074, 858, -1651, 0}, {706, 592, 2126, 0}, {58, -1605, 2135, 0},
            {799, -1556, 2172, 0}, {-221, -5753, 1536, 0}, {-755, -4729, 88, 0},
            {264, -1740, -1711, 0}, {-524, -1538, 199, 0}, {1480, -1346, -1955, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 27}, {
            {3210, 687, -2450, 0}, {4093, -146, -65, 0}, {2332, -103, -3366, 0},
            {-2606, -100, -3159, 0}, {3135, 314, 2617, 0}, {4019, -701, -363, 0},
            {-265, 448, 4063, 0}, {-2077, -828, -3432, 0}, {2333, -895, -3245, 0},
            {-4063, -496, -154, 0}, {2997, -105, 2790, 0}, {4070, -173, 425, 0},
            {3042, -195, -2736, 0}, {2521, -560, 3179, 0}, {-875, -627, 3952, 0},
            {2731, 3048, -169, 0}, {1982, 3071, -1850, 0}, {2251, 2774, 2004, 0},
            {899, 1115, -3837, 0}, {427, 1003, 3948, 0}, {1746, -1126, 3530, 0},
            {410, -928, 3968, 0}, {-3268, 239, 2458, 0}, {-4094, -105, -65, 0},
            {-539, -4, -4060, 0}, {-3526, 1068, 1790, 0}, {1066, -46, -3955, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 12}, {
            {3210, 687, -2450, 0}, {4093, -146, -65, 0}, {3135, 314, 2617, 0}, {4072, 412, -172, 0},
            {2997, -105, 2790, 0}, {4070, -173, 425, 0}, {3042, -195, -2736, 0},
            {2521, -560, 3179, 0}, {2731, 3048, -169, 0}, {1982, 3071, -1850, 0},
            {2251, 2774, 2004, 0}, {899, 1115, -3837, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 12}, {
            {3210, 687, -2450, 0}, {4093, -146, -65, 0}, {3135, 314, 2617, 0}, {4072, 412, -172, 0},
            {2997, -105, 2790, 0}, {4070, -173, 425, 0}, {3042, -195, -2736, 0},
            {2521, -560, 3179, 0}, {2731, 3048, -169, 0}, {1982, 3071, -1850, 0},
            {2251, 2774, 2004, 0}, {899, 1115, -3837, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 3590), BAG2_COPY_OUT(23, 3607), BAG2_COPY_OUT(9, 3593),
            BAG2_COPY_OUT(7, 3591), BAG2_COPY_OUT(8, 3592), BAG2_COPY_OUT(5, 3589),
            BAG2_COPY_OUT(4, 3588),
        },
        .copy_in = {
            BAG2_COPY_IN(2560, 28), BAG2_COPY_IN(2577, 29), BAG2_COPY_IN(2570, 30),
            BAG2_COPY_IN(2567, 31), BAG2_COPY_IN(2574, 32), BAG2_COPY_IN(2563, 33),
            BAG2_COPY_IN(2576, 34), BAG2_COPY_IN(2566, 35), BAG2_COPY_IN(2562, 36),
        },
        .prims06 = {
            {{0, 20, 22, 21}, {1019, 1021, 1020}, {0, 0}},
            {{0, 11, 22, 20}, {1010, 1021, 1019}, {0, 0}},
            {{0, 4, 6, 15}, {1004, 1006, 1014}, {0, 0}},
            {{0, 15, 26, 21}, {1014, 1025, 1020}, {0, 0}},
            {{0, 3, 25, 26}, {1003, 1024, 1025}, {0, 0}},
            {{0, 19, 32, 35}, {1018, 433, 429}, {0, 0}},
            {{0, 17, 32, 19}, {1016, 433, 1018}, {0, 0}},
            {{0, 28, 32, 17}, {402, 433, 1016}, {0, 0}},
            {{0, 18, 29, 28}, {1017, 412, 402}, {0, 0}},
            {{0, 26, 25, 31}, {1025, 1024, 430}, {0, 0}},
            {{0, 20, 18, 11}, {1019, 1017, 1010}, {0, 0}},
            {{0, 22, 11, 14}, {1021, 1010, 1013}, {0, 0}},
            {{0, 29, 18, 20}, {412, 1017, 1019}, {0, 0}},
            {{0, 19, 25, 27}, {1018, 1024, 1026}, {0, 0}},
            {{0, 13, 0, 27}, {1012, 1000, 1026}, {0, 0}},
            {{0, 2, 13, 25}, {1002, 1012, 1024}, {0, 0}},
            {{0, 15, 6, 23}, {1014, 1006, 1022}, {0, 0}},
            {{0, 26, 24, 3}, {1025, 1023, 1003}, {0, 0}},
            {{0, 4, 1, 5}, {1004, 1001, 1005}, {0, 0}},
            {{0, 26, 23, 24}, {1025, 1022, 1023}, {0, 0}},
            {{0, 9, 24, 23}, {1009, 1023, 1022}, {0, 0}},
            {{0, 25, 3, 2}, {1024, 1003, 1002}, {0, 0}},
            {{0, 15, 14, 4}, {1014, 1013, 1004}, {0, 0}},
            {{0, 21, 30, 36}, {1020, 431, 426}, {0, 0}},
            {{0, 21, 26, 34}, {1020, 1025, 435}, {0, 0}},
            {{0, 35, 31, 25}, {429, 430, 1024}, {0, 0}},
            {{0, 35, 25, 19}, {429, 1024, 1018}, {0, 0}},
            {{0, 33, 29, 20}, {427, 412, 1019}, {0, 0}},
            {{0, 21, 22, 15}, {1020, 1021, 1014}, {0, 0}},
            {{0, 21, 36, 33}, {1020, 426, 427}, {0, 0}},
            {{0, 31, 34, 26}, {430, 435, 1025}, {0, 0}},
            {{0, 34, 30, 21}, {435, 431, 1020}, {0, 0}},
            {{0, 27, 25, 13}, {1026, 1024, 1012}, {0, 0}},
            {{0, 27, 0, 19}, {1026, 1000, 1018}, {0, 0}},
            {{0, 14, 15, 22}, {1013, 1014, 1021}, {0, 0}},
            {{0, 23, 26, 15}, {1022, 1025, 1014}, {0, 0}},
            {{0, 28, 16, 18}, {402, 1015, 1017}, {0, 0}},
            {{0, 17, 16, 28}, {1016, 1015, 402}, {0, 0}},
            {{0, 21, 33, 20}, {1020, 427, 1019}, {0, 0}},
        },
        .prims07 = {
            {{7, 8, 2, 3}, {1003, 1002, 1008, 1007}},
            {{12, 13, 2, 1}, {1001, 1002, 1012, 1011}},
            {{8, 5, 1, 2}, {1002, 1001, 1005, 1008}},
            {{7, 3, 24, 9}, {1009, 1023, 1003, 1007}},
        },
        .prims08 = {
            {{0, 18, 16, 10}, {1037, 1035, 1030}, {1049, 1047, 1042}, {{14, 158}, {36, 160}, {33, 192}}, 0x20, 2},
            {{0, 0, 17, 19}, {1027, 1036, 1038}, {1039, 1048, 1050}, {{50, 188}, {52, 162}, {68, 168}}, 0x20, 2},
            {{0, 13, 12, 10}, {1033, 1032, 1030}, {1045, 1044, 1042}, {{43, 228}, {21, 241}, {33, 192}}, 0x20, 2},
            {{0, 11, 10, 12}, {1031, 1030, 1032}, {1043, 1042, 1044}, {{3, 190}, {33, 192}, {21, 241}}, 0x20, 2},
            {{0, 10, 11, 18}, {1030, 1031, 1037}, {1042, 1043, 1049}, {{33, 192}, {3, 190}, {14, 158}}, 0x20, 2},
            {{0, 12, 14, 11}, {1032, 1034, 1031}, {1044, 1046, 1043}, {{21, 241}, {3, 229}, {3, 190}}, 0x20, 2},
            {{0, 10, 0, 13}, {1030, 1027, 1033}, {1042, 1039, 1045}, {{33, 192}, {50, 188}, {43, 228}}, 0x20, 2},
        },
        .prims09 = {
            {{17, 0, 10, 16}, {1035, 1030, 1027, 1036}, {1047, 1042, 1039, 1048}, {{36, 160}, {33, 192}, {50, 188}, {52, 162}}, 0x20, 2, {0, 0}},
            {{12, 1, 4, 14}, {1034, 1029, 1028, 1032}, {1046, 1041, 1040, 1044}, {{3, 229}, {0, 255}, {20, 255}, {21, 241}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5326, 1446, -1562}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 55, .normal_base = 1051, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[4] = 6, [5] = 23, [6] = 19, [7] = 4, [8] = 2, [9] = 3},
            .bbox = {
                {-1541, -11599, -1832, 0}, {1768, 2348, 1961, 0}, {-1949, -11599, 1308, 0},
                {-625, -11599, -2122, 0}, {881, -11599, 2399, 0}, {-1949, 2348, 1308, 0},
            },
        },
        .vertices = {
            {487, 418, -1345, 0}, {-601, 418, -1580, 0}, {724, -675, 886, 0}, {1768, -2287, -65, 0},
            {824, -1278, -1553, 0}, {-740, -3085, 1305, 0}, {-1541, -2395, 254, 0},
            {-738, -1286, -1833, 0}, {732, -3144, 1479, 0}, {-153, -1349, 1218, 0},
            {-764, -731, 815, 0}, {892, -9564, -199, 0}, {608, -9564, -1138, 0},
            {-405, -9564, 871, 0}, {-689, -9564, -199, 0}, {-405, -9564, -1138, 0},
            {608, -9564, 871, 0}, {-796, -10147, 1421, 0}, {1402, -8045, 401, 0},
            {759, -10147, -1588, 0}, {1402, -11431, 401, 0}, {1713, -11501, -177, 0},
            {1402, -11431, -755, 0}, {1425, -7876, -177, 0}, {1402, -8045, -755, 0},
            {1574, -9168, 215, 0}, {1275, -9084, -678, 0}, {1275, -9084, 325, 0},
            {1275, -10391, 325, 0}, {1275, -10391, -678, 0}, {1701, -8105, 274, 0},
            {1713, -7975, -177, 0}, {759, -9326, -1588, 0}, {-796, -9326, 1421, 0},
            {-1135, -9326, -177, 0}, {-796, -9326, -1588, 0}, {1425, -11600, -177, 0},
            {759, -10147, 1421, 0}, {-796, -10147, -1588, 0}, {-1135, -10147, -177, 0},
            {1701, -11370, 274, 0}, {1701, -11370, -628, 0}, {1574, -10308, 215, 0},
            {1210, -10228, 762, 0}, {1701, -8105, -628, 0}, {1210, -9248, -1115, 0},
            {1574, -9168, -568, 0}, {1574, -10308, -568, 0}, {1210, -9248, 762, 0},
            {1405, -9328, -1115, 0}, {1210, -10228, -1115, 0}, {1405, -9328, 762, 0},
            {1405, -10148, -1115, 0}, {1405, -10148, 762, 0}, {759, -9326, 1421, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 15}, {
            {2360, 257, -3338, 0}, {-1962, 171, -3591, 0}, {2932, -63, 2859, 0},
            {4086, 182, -218, 0}, {2346, 281, -3346, 0}, {-2252, 260, 3411, 0}, {-4071, 52, 446, 0},
            {-1561, 25, -3787, 0}, {1711, 274, 3711, 0}, {-498, -257, 4057, 0},
            {-2962, -117, 2827, 0}, {2322, -352, -3356, 0}, {-1586, -424, 3753, 0},
            {-2301, -398, -3365, 0}, {2180, -443, 3440, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 12}, {
            {4086, 182, -218, 0}, {2346, 281, -3346, 0}, {-2252, 260, 3411, 0}, {-4071, 52, 446, 0},
            {-1561, 25, -3787, 0}, {1711, 274, 3711, 0}, {4062, -434, 303, 0},
            {2322, -352, -3356, 0}, {-1586, -424, 3753, 0}, {-4073, -407, 142, 0},
            {-2301, -398, -3365, 0}, {2180, -443, 3440, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 12}, {
            {4086, 182, -218, 0}, {2346, 281, -3346, 0}, {-2252, 260, 3411, 0}, {-4071, 52, 446, 0},
            {-1561, 25, -3787, 0}, {1711, 274, 3711, 0}, {4062, -434, 303, 0},
            {2322, -352, -3356, 0}, {-1586, -424, 3753, 0}, {-4073, -407, 142, 0},
            {-2301, -398, -3365, 0}, {2180, -443, 3440, 0},
        } },
        .group3 = { {{140, 140, 140, 0}, 28}, {
            {2523, 3116, 4655, 0}, {2523, -3116, 4655, 0}, {4128, -4551, 0, 0},
            {2523, -3116, -4655, 0}, {1972, 5819, 0, 0}, {2523, 3116, -4655, 0},
            {5570, 954, 2410, 0}, {2628, 2783, -4806, 0}, {2628, 2783, 4806, 0},
            {2628, -2784, 4806, 0}, {2628, -2784, -4806, 0}, {5473, 1243, 2500, 0},
            {4128, 4551, 0, 0}, {1972, -5819, 0, 0}, {5473, -1243, 2500, 0},
            {5473, -1243, -2500, 0}, {5570, -954, 2410, 0}, {2210, -5293, 2202, 0},
            {5473, 1243, -2500, 0}, {2159, 5162, -2539, 0}, {5570, 954, -2410, 0},
            {5570, -954, -2410, 0}, {2213, 5295, 2193, 0}, {4058, 3029, -3479, 0},
            {2155, -5158, -2549, 0}, {4337, 3065, 3089, 0}, {4056, -3027, -3484, 0},
            {4335, -3064, 3094, 0},
        } },
        .group4 = { {{140, 140, 140, 0}, 15}, {
            {-3867, 0, 4774, 0}, {2202, -1953, -5393, 0}, {2206, 1958, -5390, 0},
            {-6143, 0, -82, 0}, {-3803, 0, -4825, 0}, {2654, -2038, 5153, 0},
            {2210, -5293, 2202, 0}, {2159, 5162, -2539, 0}, {2213, 5295, 2193, 0},
            {4058, 3029, -3479, 0}, {2155, -5158, -2549, 0}, {4337, 3065, 3089, 0},
            {4056, -3027, -3484, 0}, {4335, -3064, 3094, 0}, {2657, 2042, 5150, 0},
        } },
        .group5 = { {{253, 184, 128, 0}, 6}, {
            {4062, -434, 303, 0}, {2322, -352, -3356, 0}, {-1586, -424, 3753, 0},
            {-4073, -407, 142, 0}, {-2301, -398, -3365, 0}, {2180, -443, 3440, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(16, 3856), BAG2_COPY_OUT(13, 3853), BAG2_COPY_OUT(14, 3854),
            BAG2_COPY_OUT(15, 3855), BAG2_COPY_OUT(12, 3852), BAG2_COPY_OUT(11, 3851),
        },
        .copy_in = {
            BAG2_COPY_IN(3588, 55), BAG2_COPY_IN(3589, 56), BAG2_COPY_IN(3590, 57),
            BAG2_COPY_IN(3591, 58), BAG2_COPY_IN(3592, 59), BAG2_COPY_IN(3607, 60),
            BAG2_COPY_IN(3593, 61),
        },
        .prims04 = {
            {{0, 50, 52, 19}, {1128, 1130, 1119}, {0, 0}, {{208, 45}, {208, 41}, {177, 45}}, 0x00, 7},
            {{0, 49, 45, 32}, {1127, 1125, 1120}, {0, 0}, {{208, 4}, {208, 0}, {177, 0}}, 0x00, 7},
            {{0, 48, 51, 54}, {1126, 1129, 1132}, {0, 0}, {{208, 0}, {208, 4}, {177, 0}}, 0x00, 7},
            {{0, 41, 21, 40}, {1105, 1092, 1104}, {0, 0}, {{216, 147}, {231, 139}, {246, 147}}, 0x00, 4},
            {{0, 30, 31, 44}, {1101, 1102, 1108}, {0, 0}, {{216, 147}, {231, 139}, {246, 147}}, 0x00, 4},
            {{0, 53, 43, 37}, {1131, 1124, 1123}, {0, 0}, {{208, 41}, {208, 45}, {177, 45}}, 0x00, 7},
        },
        .prims05 = {
            {{48, 27, 25, 51}, {1115, 1096, 1098, 1112}, {{226, 225}, {226, 235}, {236, 235}, {236, 225}}, 0x00, 4, {0, 0}},
            {{31, 30, 18, 23}, {1094, 1090, 1101, 1102}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{31, 23, 24, 44}, {1108, 1095, 1094, 1102}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{26, 46, 44, 24}, {1095, 1108, 1110, 1097}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{54, 51, 53, 37}, {1123, 1131, 1129, 1132}, {{177, 45}, {208, 41}, {208, 4}, {177, 0}}, 0x00, 7, {0, 0}},
            {{46, 25, 30, 44}, {1108, 1101, 1096, 1110}, {{247, 147}, {216, 147}, {216, 172}, {247, 172}}, 0x00, 4, {0, 0}},
            {{28, 42, 40, 20}, {1091, 1104, 1106, 1099}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{34, 39, 38, 35}, {1122, 1122, 1121, 1121}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{52, 47, 46, 49}, {1113, 1110, 1111, 1116}, {{226, 235}, {236, 235}, {236, 225}, {226, 225}}, 0x00, 4, {0, 0}},
            {{21, 41, 22, 36}, {1103, 1093, 1105, 1092}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{29, 22, 41, 47}, {1111, 1105, 1093, 1100}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{21, 36, 20, 40}, {1104, 1091, 1103, 1092}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{45, 49, 46, 26}, {1097, 1110, 1113, 1109}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{42, 47, 41, 40}, {1104, 1105, 1111, 1106}, {{216, 232}, {247, 232}, {247, 208}, {216, 208}}, 0x00, 4, {0, 0}},
            {{19, 52, 49, 32}, {1120, 1127, 1130, 1119}, {{177, 0}, {208, 4}, {208, 41}, {177, 45}}, 0x00, 7, {0, 0}},
            {{25, 46, 47, 42}, {1106, 1111, 1110, 1096}, {{216, 208}, {247, 208}, {247, 172}, {216, 172}}, 0x00, 4, {0, 0}},
            {{51, 25, 42, 53}, {1117, 1106, 1096, 1115}, {{226, 235}, {236, 235}, {236, 225}, {226, 225}}, 0x00, 4, {0, 0}},
            {{35, 38, 19, 32}, {1120, 1119, 1122, 1122}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{50, 29, 47, 52}, {1116, 1111, 1100, 1114}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{27, 18, 30, 25}, {1096, 1101, 1090, 1098}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{33, 17, 39, 34}, {1121, 1121, 1118, 1118}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{54, 37, 17, 33}, {1118, 1118, 1123, 1132}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{43, 53, 42, 28}, {1099, 1106, 1117, 1107}, {{226, 235}, {236, 235}, {236, 225}, {226, 225}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 10, 9, 5}, {1061, 1060, 1056}, {0, 0}},
            {{0, 60, 9, 10}, {1022, 1060, 1061}, {0, 0}},
            {{0, 59, 0, 56}, {1008, 1051, 1005}, {0, 0}},
            {{0, 56, 2, 55}, {1005, 1053, 1029}, {0, 0}},
            {{0, 7, 15, 12}, {1058, 1064, 1062}, {0, 0}},
            {{0, 56, 3, 8}, {1005, 1054, 1059}, {0, 0}},
            {{0, 8, 16, 13}, {1059, 1065, 1063}, {0, 0}},
            {{0, 9, 2, 8}, {1060, 1053, 1059}, {0, 0}},
            {{0, 8, 5, 9}, {1059, 1056, 1060}, {0, 0}},
            {{0, 10, 61, 60}, {1061, 1009, 1022}, {0, 0}},
            {{0, 55, 2, 9}, {1029, 1053, 1060}, {0, 0}},
            {{0, 9, 57, 55}, {1060, 1006, 1029}, {0, 0}},
            {{0, 13, 5, 8}, {1063, 1056, 1059}, {0, 0}},
            {{0, 12, 4, 7}, {1062, 1055, 1058}, {0, 0}},
            {{0, 5, 6, 61}, {1056, 1057, 1009}, {0, 0}},
            {{0, 5, 61, 10}, {1056, 1009, 1061}, {0, 0}},
            {{0, 8, 2, 56}, {1059, 1053, 1005}, {0, 0}},
            {{0, 61, 1, 58}, {1009, 1052, 1007}, {0, 0}},
            {{0, 60, 57, 9}, {1022, 1006, 1060}, {0, 0}},
        },
        .prims07 = {
            {{0, 59, 58, 1}, {1052, 1007, 1008, 1051}},
            {{0, 4, 3, 56}, {1005, 1054, 1055, 1051}},
            {{1, 61, 6, 7}, {1058, 1057, 1009, 1052}},
            {{1, 7, 4, 0}, {1051, 1055, 1058, 1052}},
        },
        .prims08 = {
            {{0, 3, 4, 12}, {1066, 1067, 1073}, {1078, 1079, 1085}, {{82, 166}, {100, 157}, {98, 248}}, 0x20, 2},
            {{0, 12, 11, 3}, {1073, 1072, 1066}, {1085, 1084, 1078}, {{98, 248}, {84, 248}, {82, 166}}, 0x20, 2},
        },
        .prims09 = {
            {{14, 15, 7, 6}, {1069, 1070, 1076, 1075}, {1081, 1082, 1088, 1087}, {{80, 166}, {108, 154}, {98, 248}, {84, 248}}, 0x20, 2, {0, 0}},
            {{13, 14, 6, 5}, {1068, 1069, 1075, 1074}, {1080, 1081, 1087, 1086}, {{69, 172}, {80, 166}, {84, 248}, {68, 248}}, 0x20, 2, {0, 0}},
            {{16, 8, 3, 11}, {1072, 1066, 1071, 1077}, {1084, 1078, 1083, 1089}, {{84, 248}, {82, 166}, {59, 175}, {68, 248}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {879, -8102, 25}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 36, .normal_base = 1139, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 28, [7] = 20, [8] = 8},
            .bbox = {
                {-1634, -7242, -1813, 0}, {1325, 328, 2704, 0}, {-1726, -7242, 2602, 0},
                {-807, -7242, -2019, 0}, {724, -7242, 3089, 0}, {-1726, 328, 2602, 0},
            },
        },
        .vertices = {
            {1326, -3756, -64, 0}, {914, -3665, -1607, 0}, {228, -3408, -1813, 0},
            {1059, -5288, -64, 0}, {699, -4868, -1648, 0}, {128, -4541, -1813, 0},
            {769, -5166, 1510, 0}, {128, -4839, 1633, 0}, {-512, -1718, -1606, 0},
            {228, -3594, 1592, 0}, {1056, -3599, 1420, 0}, {-1392, -2636, 920, 0},
            {-881, -3734, 2704, 0}, {-1581, -2959, 2355, 0}, {-1222, -3543, 1729, 0},
            {-1243, -5184, 2698, 0}, {-1635, -5023, 2511, 0}, {-1346, -4840, 2026, 0},
            {-362, -2418, 2291, 0}, {-968, -4958, 2165, 0}, {-447, -3490, 1907, 0},
            {485, -2933, -44, 0}, {-1111, -1264, 1850, 0}, {-419, -475, 1104, 0},
            {891, -475, -45, 0}, {605, -475, 1104, 0}, {605, -475, -1001, 0},
            {-419, -475, -1001, 0}, {-706, -475, -45, 0}, {324, -4965, -54, 0}, {81, -7242, -69, 0},
            {-140, -6755, -1335, 0}, {-668, -6510, -1503, 0}, {-41, -6986, 1153, 0},
            {-683, -6715, 1256, 0}, {-566, -6997, -64, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 36}, {
            {4092, -79, -163, 0}, {3245, 278, -2484, 0}, {-1601, 112, -3769, 0},
            {3888, -1271, -202, 0}, {2663, -993, -2950, 0}, {-2743, 433, -3011, 0},
            {2666, -1017, 2939, 0}, {-2834, 490, 2916, 0}, {-3389, 48, -2299, 0},
            {-1228, -2462, 3035, 0}, {3153, -102, 2612, 0}, {-3619, -692, -1789, 0},
            {1795, -72, 3681, 0}, {-3865, 334, 1316, 0}, {-1982, -2392, -2670, 0},
            {1260, -2393, 3077, 0}, {-3431, -2192, -452, 0}, {-1340, -2036, -3292, 0},
            {1663, -47, 3743, 0}, {1924, -2878, -2189, 0}, {2376, -3336, -20, 0},
            {-3234, -2264, -1092, 0}, {-2292, 2469, 2330, 0}, {-1722, 1697, 3306, 0},
            {4083, 312, -110, 0}, {2241, 1282, 3180, 0}, {2014, 858, -3462, 0},
            {-1929, 776, -3529, 0}, {-4054, 342, -477, 0}, {-3970, 1007, 53, 0},
            {1475, -3805, -345, 0}, {1222, -2766, -2762, 0}, {-2321, -2004, -2715, 0},
            {1133, -3018, 2527, 0}, {-2540, -2010, 2507, 0}, {-3781, -1571, -116, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 3}, {
            {4083, 312, -110, 0}, {2241, 1282, 3180, 0}, {2014, 858, -3462, 0},
        } },
        .group2 = { {{253, 184, 128, 0}, 3}, {
            {4083, 312, -110, 0}, {2241, 1282, 3180, 0}, {2014, 858, -3462, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 3}, {
            {-1722, 1697, 3306, 0}, {-1929, 776, -3529, 0}, {-4054, 342, -477, 0},
        } },
        .group4 = { {{253, 184, 128, 0}, 3}, {
            {-1722, 1697, 3306, 0}, {-1929, 776, -3529, 0}, {-4054, 342, -477, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3851, 36), BAG2_COPY_IN(3852, 37), BAG2_COPY_IN(3853, 38),
            BAG2_COPY_IN(3854, 39), BAG2_COPY_IN(3855, 40), BAG2_COPY_IN(3856, 41),
        },
        .prims06 = {
            {{0, 20, 18, 9}, {1159, 1157, 1148}, {0, 0}},
            {{0, 27, 26, 37}, {1166, 1165, 1073}, {0, 0}},
            {{0, 1, 0, 24}, {1140, 1139, 1163}, {0, 0}},
            {{0, 18, 22, 25}, {1157, 1161, 1164}, {0, 0}},
            {{0, 10, 9, 18}, {1149, 1148, 1157}, {0, 0}},
            {{0, 10, 25, 24}, {1149, 1164, 1163}, {0, 0}},
            {{0, 21, 2, 8}, {1160, 1141, 1147}, {0, 0}},
            {{0, 22, 13, 11}, {1161, 1152, 1150}, {0, 0}},
            {{0, 20, 12, 18}, {1159, 1151, 1157}, {0, 0}},
            {{0, 2, 1, 26}, {1141, 1140, 1165}, {0, 0}},
            {{0, 21, 28, 11}, {1160, 1167, 1150}, {0, 0}},
            {{0, 26, 27, 8}, {1165, 1166, 1147}, {0, 0}},
            {{0, 8, 27, 28}, {1147, 1166, 1167}, {0, 0}},
            {{0, 28, 23, 22}, {1167, 1162, 1161}, {0, 0}},
            {{0, 24, 26, 1}, {1163, 1165, 1140}, {0, 0}},
            {{0, 20, 9, 21}, {1159, 1148, 1160}, {0, 0}},
            {{0, 23, 38, 41}, {1162, 1074, 1077}, {0, 0}},
            {{0, 21, 14, 20}, {1160, 1153, 1159}, {0, 0}},
            {{0, 11, 28, 22}, {1150, 1167, 1161}, {0, 0}},
            {{0, 41, 25, 23}, {1077, 1164, 1162}, {0, 0}},
            {{0, 37, 40, 27}, {1073, 1076, 1166}, {0, 0}},
            {{0, 26, 8, 2}, {1165, 1147, 1141}, {0, 0}},
            {{0, 25, 22, 23}, {1164, 1161, 1162}, {0, 0}},
            {{0, 11, 13, 14}, {1150, 1152, 1153}, {0, 0}},
            {{0, 24, 0, 10}, {1163, 1139, 1149}, {0, 0}},
            {{0, 28, 21, 8}, {1167, 1160, 1147}, {0, 0}},
            {{0, 14, 21, 11}, {1153, 1160, 1150}, {0, 0}},
            {{0, 18, 25, 10}, {1157, 1164, 1149}, {0, 0}},
        },
        .prims07 = {
            {{12, 13, 22, 18}, {1157, 1161, 1152, 1151}},
            {{34, 35, 29, 7}, {1146, 1168, 1174, 1173}},
            {{0, 3, 6, 10}, {1149, 1145, 1142, 1139}},
            {{1, 4, 3, 0}, {1139, 1142, 1143, 1140}},
            {{5, 4, 1, 2}, {1141, 1140, 1143, 1144}},
            {{17, 16, 15, 19}, {1158, 1154, 1155, 1156}},
            {{15, 16, 13, 12}, {1151, 1152, 1155, 1154}},
            {{19, 15, 12, 20}, {1159, 1151, 1154, 1158}},
            {{17, 19, 20, 14}, {1153, 1159, 1158, 1156}},
            {{31, 4, 5, 32}, {1171, 1144, 1143, 1170}},
            {{31, 30, 3, 4}, {1143, 1142, 1169, 1170}},
            {{33, 6, 3, 30}, {1169, 1142, 1145, 1172}},
            {{33, 34, 7, 6}, {1145, 1146, 1173, 1172}},
            {{31, 32, 35, 30}, {1169, 1174, 1171, 1170}},
            {{32, 5, 29, 35}, {1174, 1168, 1144, 1171}},
            {{9, 7, 29, 21}, {1160, 1168, 1146, 1148}},
            {{33, 30, 35, 34}, {1173, 1174, 1169, 1172}},
            {{7, 9, 10, 6}, {1145, 1149, 1148, 1146}},
            {{17, 14, 13, 16}, {1155, 1152, 1153, 1156}},
            {{5, 2, 21, 29}, {1168, 1160, 1141, 1144}},
        },
        .prims08 = {
            {{0, 24, 36, 37}, {1175, 1072, 1073}, {1178, 1133, 1134}, {{84, 255}, {84, 240}, {97, 240}}, 0x20, 2},
            {{0, 28, 27, 40}, {1183, 1182, 1076}, {1186, 1185, 1137}, {{83, 255}, {70, 255}, {71, 241}}, 0x20, 2},
            {{0, 28, 39, 38}, {1183, 1075, 1074}, {1186, 1136, 1135}, {{83, 255}, {83, 241}, {96, 240}}, 0x20, 2},
            {{0, 24, 25, 41}, {1175, 1176, 1077}, {1178, 1179, 1138}, {{84, 255}, {69, 255}, {69, 240}}, 0x20, 2},
            {{0, 41, 36, 24}, {1077, 1072, 1175}, {1138, 1133, 1178}, {{69, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 38, 23, 28}, {1074, 1181, 1183}, {1135, 1184, 1186}, {{96, 240}, {98, 254}, {83, 255}}, 0x20, 2},
            {{0, 40, 39, 28}, {1076, 1075, 1183}, {1137, 1136, 1186}, {{71, 241}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 37, 26, 24}, {1073, 1177, 1175}, {1134, 1180, 1178}, {{97, 240}, {97, 255}, {84, 255}}, 0x20, 2},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -9892, -172}, 0},
    },
    /* node 17: type 0, parent 16, next sibling -1, first child -1, next root -1 */
    .node17 = {0, {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-872, -5338, 1320}, 0}},
    /* node 18: type 1, parent 9, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 1187, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
            .prim_count = {[6] = 39, [7] = 4, [8] = 7, [9] = 2},
            .bbox = {
                {-1425, -7993, -2399, 0}, {2503, 1997, 1955, 0}, {-1491, -7993, 1882, 0},
                {-1385, -7993, -2429, 0}, {2459, -7993, 1979, 0}, {-1491, 1997, 1882, 0},
            },
        },
        .vertices = {
            {1997, -400, 1425, 0}, {2315, -5906, 196, 0}, {1901, -5219, 1694, 0},
            {-7, -5219, 1910, 0}, {1769, -6182, -1612, 0}, {2035, -7993, 196, 0},
            {624, -6149, -1987, 0}, {178, -7244, 1518, 0}, {1478, -7244, 1302, 0},
            {-389, -7993, -88, 0}, {2503, -894, 196, 0}, {1905, -1221, -1812, 0},
            {2161, -4426, 196, 0}, {1869, -3317, 1379, 0}, {1615, -3863, -1172, 0},
            {625, -2684, -1604, 0}, {1797, 1271, 52, 0}, {1509, 1216, 1045, 0},
            {1562, 1202, -1442, 0}, {1074, 858, 1651, 0}, {706, 592, -2126, 0},
            {58, -1605, -2135, 0}, {799, -1556, -2172, 0}, {-221, -5753, -1536, 0},
            {-755, -4729, -88, 0}, {264, -1740, 1711, 0}, {-524, -1538, -199, 0},
            {1480, -1346, 1955, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 27}, {
            {3210, 687, 2450, 0}, {4093, -146, 65, 0}, {2332, -103, 3366, 0},
            {-2606, -100, 3159, 0}, {3135, 314, -2617, 0}, {4019, -701, 363, 0},
            {-265, 448, -4063, 0}, {-2077, -828, 3432, 0}, {2333, -895, 3245, 0},
            {-4063, -496, 154, 0}, {2997, -105, -2790, 0}, {4070, -173, -425, 0},
            {3042, -195, 2736, 0}, {2521, -560, -3179, 0}, {-875, -627, -3952, 0},
            {2731, 3048, 169, 0}, {1982, 3071, 1850, 0}, {2251, 2774, -2004, 0},
            {899, 1115, 3837, 0}, {427, 1003, -3948, 0}, {1746, -1126, -3530, 0},
            {410, -928, -3968, 0}, {-3268, 239, -2458, 0}, {-4094, -105, 65, 0},
            {-539, -4, 4060, 0}, {-3526, 1068, -1790, 0}, {1066, -46, 3955, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 12}, {
            {3210, 687, 2450, 0}, {4093, -146, 65, 0}, {3135, 314, -2617, 0}, {4072, 412, 172, 0},
            {2997, -105, -2790, 0}, {4070, -173, -425, 0}, {3042, -195, 2736, 0},
            {2521, -560, -3179, 0}, {2731, 3048, 169, 0}, {1982, 3071, 1850, 0},
            {2251, 2774, -2004, 0}, {899, 1115, 3837, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 12}, {
            {3210, 687, 2450, 0}, {4093, -146, 65, 0}, {3135, 314, -2617, 0}, {4072, 412, 172, 0},
            {2997, -105, -2790, 0}, {4070, -173, -425, 0}, {3042, -195, 2736, 0},
            {2521, -560, -3179, 0}, {2731, 3048, 169, 0}, {1982, 3071, 1850, 0},
            {2251, 2774, -2004, 0}, {899, 1115, 3837, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 4614), BAG2_COPY_OUT(23, 4631), BAG2_COPY_OUT(9, 4617),
            BAG2_COPY_OUT(7, 4615), BAG2_COPY_OUT(8, 4616), BAG2_COPY_OUT(5, 4613),
            BAG2_COPY_OUT(4, 4612),
        },
        .copy_in = {
            BAG2_COPY_IN(2304, 28), BAG2_COPY_IN(2321, 29), BAG2_COPY_IN(2314, 30),
            BAG2_COPY_IN(2311, 31), BAG2_COPY_IN(2318, 32), BAG2_COPY_IN(2307, 33),
            BAG2_COPY_IN(2320, 34), BAG2_COPY_IN(2310, 35), BAG2_COPY_IN(2306, 36),
        },
        .prims06 = {
            {{0, 21, 22, 20}, {1207, 1208, 1206}, {0, 0}},
            {{0, 20, 22, 11}, {1206, 1208, 1197}, {0, 0}},
            {{0, 15, 6, 4}, {1201, 1193, 1191}, {0, 0}},
            {{0, 21, 26, 15}, {1207, 1212, 1201}, {0, 0}},
            {{0, 26, 25, 3}, {1212, 1211, 1190}, {0, 0}},
            {{0, 35, 32, 19}, {383, 387, 1205}, {0, 0}},
            {{0, 19, 32, 17}, {1205, 387, 1203}, {0, 0}},
            {{0, 17, 32, 28}, {1203, 387, 356}, {0, 0}},
            {{0, 28, 29, 18}, {356, 366, 1204}, {0, 0}},
            {{0, 31, 25, 26}, {384, 1211, 1212}, {0, 0}},
            {{0, 11, 18, 20}, {1197, 1204, 1206}, {0, 0}},
            {{0, 14, 11, 22}, {1200, 1197, 1208}, {0, 0}},
            {{0, 20, 18, 29}, {1206, 1204, 366}, {0, 0}},
            {{0, 27, 25, 19}, {1213, 1211, 1205}, {0, 0}},
            {{0, 27, 0, 13}, {1213, 1187, 1199}, {0, 0}},
            {{0, 25, 13, 2}, {1211, 1199, 1189}, {0, 0}},
            {{0, 23, 6, 15}, {1209, 1193, 1201}, {0, 0}},
            {{0, 3, 24, 26}, {1190, 1210, 1212}, {0, 0}},
            {{0, 5, 1, 4}, {1192, 1188, 1191}, {0, 0}},
            {{0, 24, 23, 26}, {1210, 1209, 1212}, {0, 0}},
            {{0, 23, 24, 9}, {1209, 1210, 1196}, {0, 0}},
            {{0, 2, 3, 25}, {1189, 1190, 1211}, {0, 0}},
            {{0, 4, 14, 15}, {1191, 1200, 1201}, {0, 0}},
            {{0, 36, 30, 21}, {380, 385, 1207}, {0, 0}},
            {{0, 34, 26, 21}, {389, 1212, 1207}, {0, 0}},
            {{0, 25, 31, 35}, {1211, 384, 383}, {0, 0}},
            {{0, 19, 25, 35}, {1205, 1211, 383}, {0, 0}},
            {{0, 20, 29, 33}, {1206, 366, 381}, {0, 0}},
            {{0, 15, 22, 21}, {1201, 1208, 1207}, {0, 0}},
            {{0, 33, 36, 21}, {381, 380, 1207}, {0, 0}},
            {{0, 26, 34, 31}, {1212, 389, 384}, {0, 0}},
            {{0, 21, 30, 34}, {1207, 385, 389}, {0, 0}},
            {{0, 13, 25, 27}, {1199, 1211, 1213}, {0, 0}},
            {{0, 19, 0, 27}, {1205, 1187, 1213}, {0, 0}},
            {{0, 22, 15, 14}, {1208, 1201, 1200}, {0, 0}},
            {{0, 15, 26, 23}, {1201, 1212, 1209}, {0, 0}},
            {{0, 18, 16, 28}, {1204, 1202, 356}, {0, 0}},
            {{0, 28, 16, 17}, {356, 1202, 1203}, {0, 0}},
            {{0, 20, 33, 21}, {1206, 381, 1207}, {0, 0}},
        },
        .prims07 = {
            {{7, 3, 2, 8}, {1195, 1189, 1190, 1194}},
            {{12, 1, 2, 13}, {1199, 1189, 1188, 1198}},
            {{8, 2, 1, 5}, {1192, 1188, 1189, 1195}},
            {{7, 9, 24, 3}, {1190, 1210, 1196, 1194}},
        },
        .prims08 = {
            {{0, 10, 16, 18}, {1217, 1222, 1224}, {1229, 1234, 1236}, {{33, 192}, {36, 160}, {14, 158}}, 0x20, 2},
            {{0, 19, 17, 0}, {1225, 1223, 1214}, {1237, 1235, 1226}, {{68, 168}, {52, 162}, {50, 188}}, 0x20, 2},
            {{0, 10, 12, 13}, {1217, 1219, 1220}, {1229, 1231, 1232}, {{33, 192}, {21, 241}, {43, 228}}, 0x20, 2},
            {{0, 12, 10, 11}, {1219, 1217, 1218}, {1231, 1229, 1230}, {{21, 241}, {33, 192}, {3, 190}}, 0x20, 2},
            {{0, 18, 11, 10}, {1224, 1218, 1217}, {1236, 1230, 1229}, {{14, 158}, {3, 190}, {33, 192}}, 0x20, 2},
            {{0, 11, 14, 12}, {1218, 1221, 1219}, {1230, 1233, 1231}, {{3, 190}, {3, 229}, {21, 241}}, 0x20, 2},
            {{0, 13, 0, 10}, {1220, 1214, 1217}, {1232, 1226, 1229}, {{43, 228}, {50, 188}, {33, 192}}, 0x20, 2},
        },
        .prims09 = {
            {{17, 16, 10, 0}, {1214, 1217, 1222, 1223}, {1226, 1229, 1234, 1235}, {{50, 188}, {33, 192}, {36, 160}, {52, 162}}, 0x20, 2, {0, 0}},
            {{12, 14, 4, 1}, {1215, 1216, 1221, 1219}, {1227, 1228, 1233, 1231}, {{20, 255}, {0, 255}, {3, 229}, {21, 241}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5326, 1446, 1562}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 17, .normal_base = 1238, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 15, [7] = 4, [8] = 6, [9] = 3},
            .bbox = {
                {-1541, -9564, -1961, 0}, {1768, 2348, 1832, 0}, {-1949, -9564, -1308, 0},
                {825, -9564, -2378, 0}, {-629, -9564, 2113, 0}, {-1949, 2348, -1308, 0},
            },
        },
        .vertices = {
            {487, 418, 1345, 0}, {-601, 418, 1580, 0}, {724, -675, -886, 0}, {1768, -2287, 65, 0},
            {824, -1278, 1553, 0}, {-740, -3085, -1305, 0}, {-1541, -2395, -254, 0},
            {-738, -1286, 1833, 0}, {732, -3144, -1479, 0}, {-153, -1349, -1218, 0},
            {-764, -731, -815, 0}, {892, -9564, 199, 0}, {608, -9564, 1138, 0},
            {-405, -9564, -871, 0}, {-689, -9564, 199, 0}, {-405, -9564, 1138, 0},
            {608, -9564, -871, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 11}, {
            {2360, 257, 3338, 0}, {-1962, 171, 3591, 0}, {2932, -63, -2859, 0}, {4086, 182, 218, 0},
            {2346, 281, 3346, 0}, {-2252, 260, -3411, 0}, {-4071, 52, -446, 0},
            {-1561, 25, 3787, 0}, {1711, 274, -3711, 0}, {-498, -257, -4057, 0},
            {-2962, -117, -2827, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 8}, {
            {-2252, 260, -3411, 0}, {-4071, 52, -446, 0}, {-1561, 25, 3787, 0},
            {1711, 274, -3711, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {-4073, -407, -142, 0}, {-2301, -398, 3365, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 8}, {
            {-2252, 260, -3411, 0}, {-4071, 52, -446, 0}, {-1561, 25, 3787, 0},
            {1711, 274, -3711, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {-4073, -407, -142, 0}, {-2301, -398, 3365, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 8}, {
            {4086, 182, 218, 0}, {2346, 281, 3346, 0}, {-1561, 25, 3787, 0}, {1711, 274, -3711, 0},
            {4062, -434, -303, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {2180, -443, -3440, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 8}, {
            {4086, 182, 218, 0}, {2346, 281, 3346, 0}, {-1561, 25, 3787, 0}, {1711, 274, -3711, 0},
            {4062, -434, -303, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {2180, -443, -3440, 0},
        } },
        .group5 = { {{253, 184, 128, 0}, 6}, {
            {4062, -434, -303, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {-4073, -407, -142, 0}, {-2301, -398, 3365, 0}, {2180, -443, -3440, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(16, 4880), BAG2_COPY_OUT(13, 4877), BAG2_COPY_OUT(14, 4878),
            BAG2_COPY_OUT(15, 4879), BAG2_COPY_OUT(12, 4876), BAG2_COPY_OUT(11, 4875),
        },
        .copy_in = {
            BAG2_COPY_IN(4612, 17), BAG2_COPY_IN(4613, 18), BAG2_COPY_IN(4614, 19),
            BAG2_COPY_IN(4615, 20), BAG2_COPY_IN(4616, 21), BAG2_COPY_IN(4631, 22),
            BAG2_COPY_IN(4617, 23),
        },
        .prims06 = {
            {{0, 5, 9, 10}, {1243, 1247, 1248}, {0, 0}},
            {{0, 10, 9, 22}, {1248, 1247, 1209}, {0, 0}},
            {{0, 18, 0, 21}, {1192, 1238, 1195}, {0, 0}},
            {{0, 17, 2, 18}, {1216, 1240, 1192}, {0, 0}},
            {{0, 8, 3, 18}, {1246, 1241, 1192}, {0, 0}},
            {{0, 8, 2, 9}, {1246, 1240, 1247}, {0, 0}},
            {{0, 9, 5, 8}, {1247, 1243, 1246}, {0, 0}},
            {{0, 22, 23, 10}, {1209, 1196, 1248}, {0, 0}},
            {{0, 9, 2, 17}, {1247, 1240, 1216}, {0, 0}},
            {{0, 17, 19, 9}, {1216, 1193, 1247}, {0, 0}},
            {{0, 23, 6, 5}, {1196, 1244, 1243}, {0, 0}},
            {{0, 10, 23, 5}, {1248, 1196, 1243}, {0, 0}},
            {{0, 18, 2, 8}, {1192, 1240, 1246}, {0, 0}},
            {{0, 20, 1, 23}, {1194, 1239, 1196}, {0, 0}},
            {{0, 9, 19, 22}, {1247, 1193, 1209}, {0, 0}},
        },
        .prims07 = {
            {{0, 1, 20, 21}, {1195, 1194, 1239, 1238}},
            {{0, 18, 3, 4}, {1242, 1241, 1192, 1238}},
            {{1, 7, 6, 23}, {1196, 1244, 1245, 1239}},
            {{1, 0, 4, 7}, {1245, 1242, 1238, 1239}},
        },
        .prims08 = {
            {{0, 12, 15, 7}, {1253, 1256, 1251}, {1261, 1264, 1259}, {{60, 241}, {71, 241}, {62, 132}}, 0x20, 2},
            {{0, 12, 4, 3}, {1270, 1266, 1265}, {1278, 1274, 1273}, {{97, 240}, {104, 130}, {82, 141}}, 0x20, 2},
            {{0, 13, 16, 8}, {1271, 1272, 1268}, {1279, 1280, 1276}, {{58, 242}, {69, 240}, {61, 151}}, 0x20, 2},
            {{0, 8, 5, 13}, {1252, 1249, 1254}, {1260, 1257, 1262}, {{117, 153}, {103, 151}, {96, 240}}, 0x20, 2},
            {{0, 3, 11, 12}, {1265, 1269, 1270}, {1273, 1277, 1278}, {{82, 141}, {84, 240}, {97, 240}}, 0x20, 2},
            {{0, 7, 4, 12}, {1267, 1266, 1270}, {1275, 1274, 1278}, {{124, 131}, {104, 130}, {97, 240}}, 0x20, 2},
        },
        .prims09 = {
            {{14, 6, 7, 15}, {1256, 1251, 1250, 1255}, {1264, 1259, 1258, 1263}, {{71, 241}, {62, 132}, {86, 145}, {83, 241}}, 0x20, 2, {0, 0}},
            {{13, 5, 6, 14}, {1255, 1250, 1249, 1254}, {1263, 1258, 1257, 1262}, {{83, 241}, {86, 145}, {103, 151}, {96, 240}}, 0x20, 2, {0, 0}},
            {{16, 11, 3, 8}, {1268, 1265, 1269, 1272}, {1276, 1273, 1277, 1280}, {{61, 151}, {82, 141}, {84, 240}, {69, 240}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {879, -8102, -25}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 36, .normal_base = 1287, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 28, [7] = 20, [8] = 8},
            .bbox = {
                {-1634, -7242, -2704, 0}, {1325, 328, 1813, 0}, {-1726, -7242, -2602, 0},
                {724, -7242, -3089, 0}, {-807, -7242, 2019, 0}, {-1726, 328, -2602, 0},
            },
        },
        .vertices = {
            {1326, -3756, 64, 0}, {914, -3665, 1607, 0}, {228, -3408, 1813, 0},
            {1059, -5288, 64, 0}, {699, -4868, 1648, 0}, {128, -4541, 1813, 0},
            {769, -5166, -1510, 0}, {128, -4839, -1633, 0}, {-512, -1718, 1606, 0},
            {228, -3594, -1592, 0}, {1056, -3599, -1420, 0}, {-1392, -2636, -920, 0},
            {-881, -3734, -2704, 0}, {-1581, -2959, -2355, 0}, {-1222, -3543, -1729, 0},
            {-1243, -5184, -2698, 0}, {-1635, -5023, -2511, 0}, {-1346, -4840, -2026, 0},
            {-362, -2418, -2291, 0}, {-968, -4958, -2165, 0}, {-447, -3490, -1907, 0},
            {485, -2933, 44, 0}, {-1111, -1264, -1850, 0}, {-419, -475, -1104, 0},
            {891, -475, 45, 0}, {605, -475, -1104, 0}, {605, -475, 1001, 0}, {-419, -475, 1001, 0},
            {-706, -475, 45, 0}, {324, -4965, 54, 0}, {81, -7242, 69, 0}, {-140, -6755, 1335, 0},
            {-668, -6510, 1503, 0}, {-41, -6986, -1153, 0}, {-683, -6715, -1256, 0},
            {-566, -6997, 64, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 36}, {
            {4092, -79, 163, 0}, {3245, 278, 2484, 0}, {-1601, 112, 3769, 0}, {3888, -1271, 202, 0},
            {2663, -993, 2950, 0}, {-2743, 433, 3011, 0}, {2666, -1017, -2939, 0},
            {-2834, 490, -2916, 0}, {-3389, 48, 2299, 0}, {-1228, -2462, -3035, 0},
            {3153, -102, -2612, 0}, {-3619, -692, 1789, 0}, {1795, -72, -3681, 0},
            {-3865, 334, -1316, 0}, {-1982, -2392, 2670, 0}, {1260, -2393, -3077, 0},
            {-3431, -2192, 452, 0}, {-1340, -2036, 3292, 0}, {1663, -47, -3743, 0},
            {1924, -2878, 2189, 0}, {2376, -3336, 20, 0}, {-3234, -2264, 1092, 0},
            {-2292, 2469, -2330, 0}, {-1722, 1697, -3306, 0}, {4083, 312, 110, 0},
            {2241, 1282, -3180, 0}, {2014, 858, 3462, 0}, {-1929, 776, 3529, 0},
            {-4054, 342, 477, 0}, {-3970, 1007, -53, 0}, {1475, -3805, 345, 0},
            {1222, -2766, 2762, 0}, {-2321, -2004, 2715, 0}, {1133, -3018, -2527, 0},
            {-2540, -2010, -2507, 0}, {-3781, -1571, 116, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 3}, {
            {4083, 312, 110, 0}, {2241, 1282, -3180, 0}, {2014, 858, 3462, 0},
        } },
        .group2 = { {{253, 184, 128, 0}, 3}, {
            {4083, 312, 110, 0}, {2241, 1282, -3180, 0}, {2014, 858, 3462, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 3}, {
            {-1722, 1697, -3306, 0}, {-1929, 776, 3529, 0}, {-4054, 342, 477, 0},
        } },
        .group4 = { {{253, 184, 128, 0}, 3}, {
            {-1722, 1697, -3306, 0}, {-1929, 776, 3529, 0}, {-4054, 342, 477, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4875, 36), BAG2_COPY_IN(4876, 37), BAG2_COPY_IN(4877, 38),
            BAG2_COPY_IN(4878, 39), BAG2_COPY_IN(4879, 40), BAG2_COPY_IN(4880, 41),
        },
        .prims06 = {
            {{0, 9, 18, 20}, {1296, 1305, 1307}, {0, 0}},
            {{0, 37, 26, 27}, {1270, 1313, 1314}, {0, 0}},
            {{0, 24, 0, 1}, {1311, 1287, 1288}, {0, 0}},
            {{0, 25, 22, 18}, {1312, 1309, 1305}, {0, 0}},
            {{0, 18, 9, 10}, {1305, 1296, 1297}, {0, 0}},
            {{0, 24, 25, 10}, {1311, 1312, 1297}, {0, 0}},
            {{0, 8, 2, 21}, {1295, 1289, 1308}, {0, 0}},
            {{0, 11, 13, 22}, {1298, 1300, 1309}, {0, 0}},
            {{0, 18, 12, 20}, {1305, 1299, 1307}, {0, 0}},
            {{0, 26, 1, 2}, {1313, 1288, 1289}, {0, 0}},
            {{0, 11, 28, 21}, {1298, 1315, 1308}, {0, 0}},
            {{0, 8, 27, 26}, {1295, 1314, 1313}, {0, 0}},
            {{0, 28, 27, 8}, {1315, 1314, 1295}, {0, 0}},
            {{0, 22, 23, 28}, {1309, 1310, 1315}, {0, 0}},
            {{0, 1, 26, 24}, {1288, 1313, 1311}, {0, 0}},
            {{0, 21, 9, 20}, {1308, 1296, 1307}, {0, 0}},
            {{0, 41, 38, 23}, {1272, 1271, 1310}, {0, 0}},
            {{0, 20, 14, 21}, {1307, 1301, 1308}, {0, 0}},
            {{0, 22, 28, 11}, {1309, 1315, 1298}, {0, 0}},
            {{0, 23, 25, 41}, {1310, 1312, 1272}, {0, 0}},
            {{0, 27, 40, 37}, {1314, 1256, 1270}, {0, 0}},
            {{0, 2, 8, 26}, {1289, 1295, 1313}, {0, 0}},
            {{0, 23, 22, 25}, {1310, 1309, 1312}, {0, 0}},
            {{0, 14, 13, 11}, {1301, 1300, 1298}, {0, 0}},
            {{0, 10, 0, 24}, {1297, 1287, 1311}, {0, 0}},
            {{0, 8, 21, 28}, {1295, 1308, 1315}, {0, 0}},
            {{0, 11, 21, 14}, {1298, 1308, 1301}, {0, 0}},
            {{0, 10, 25, 18}, {1297, 1312, 1305}, {0, 0}},
        },
        .prims07 = {
            {{12, 18, 22, 13}, {1300, 1309, 1305, 1299}},
            {{34, 7, 29, 35}, {1322, 1316, 1294, 1321}},
            {{0, 10, 6, 3}, {1290, 1293, 1297, 1287}},
            {{1, 0, 3, 4}, {1291, 1290, 1287, 1288}},
            {{5, 2, 1, 4}, {1291, 1288, 1289, 1292}},
            {{17, 19, 15, 16}, {1303, 1302, 1306, 1304}},
            {{15, 12, 13, 16}, {1303, 1300, 1299, 1302}},
            {{19, 20, 12, 15}, {1302, 1299, 1307, 1306}},
            {{17, 14, 20, 19}, {1306, 1307, 1301, 1304}},
            {{31, 32, 5, 4}, {1291, 1292, 1319, 1318}},
            {{31, 4, 3, 30}, {1317, 1290, 1291, 1318}},
            {{33, 30, 3, 6}, {1293, 1290, 1317, 1320}},
            {{33, 6, 7, 34}, {1321, 1294, 1293, 1320}},
            {{31, 30, 35, 32}, {1319, 1322, 1317, 1318}},
            {{32, 35, 29, 5}, {1292, 1316, 1322, 1319}},
            {{9, 21, 29, 7}, {1294, 1316, 1308, 1296}},
            {{33, 34, 35, 30}, {1317, 1322, 1321, 1320}},
            {{7, 6, 10, 9}, {1296, 1297, 1293, 1294}},
            {{17, 16, 13, 14}, {1301, 1300, 1303, 1304}},
            {{5, 29, 21, 2}, {1289, 1308, 1316, 1292}},
        },
        .prims08 = {
            {{0, 37, 36, 24}, {1270, 1269, 1323}, {1282, 1281, 1326}, {{97, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 40, 27, 28}, {1256, 1330, 1331}, {1285, 1333, 1334}, {{71, 241}, {70, 255}, {83, 255}}, 0x20, 2},
            {{0, 38, 39, 28}, {1271, 1255, 1331}, {1283, 1284, 1334}, {{96, 240}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 41, 25, 24}, {1272, 1324, 1323}, {1286, 1327, 1326}, {{69, 240}, {69, 255}, {84, 255}}, 0x20, 2},
            {{0, 24, 36, 41}, {1323, 1269, 1272}, {1326, 1281, 1286}, {{84, 255}, {84, 240}, {69, 240}}, 0x20, 2},
            {{0, 28, 23, 38}, {1331, 1329, 1271}, {1334, 1332, 1283}, {{83, 255}, {98, 254}, {96, 240}}, 0x20, 2},
            {{0, 28, 39, 40}, {1331, 1255, 1256}, {1334, 1284, 1285}, {{83, 255}, {83, 241}, {71, 241}}, 0x20, 2},
            {{0, 24, 26, 37}, {1323, 1325, 1270}, {1326, 1328, 1282}, {{84, 255}, {97, 255}, {97, 240}}, 0x20, 2},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -9892, 172}, 0},
    },
    /* node 21: type 0, parent 20, next sibling -1, first child -1, next root -1 */
    .node21 = {0, {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-872, -5338, -1320}, 0}},
    /* node 22: type 1, parent -1, next sibling -1, first child 23, next root 29 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 49, .normal_base = 1335, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 42, [7] = 30},
            .bbox = {
                {-2369, -5660, -1606, 0}, {1191, 328, 1860, 0}, {-2728, -5660, -1332, 0},
                {864, -5660, -1775, 0}, {-2324, -5660, 1939, 0}, {-2728, 328, -1332, 0},
            },
        },
        .vertices = {
            {605, -475, -1001, 0}, {228, -2965, -1525, 0}, {-1722, -1714, 450, 0},
            {-1689, -2938, 1861, 0}, {-2369, -2771, 1576, 0}, {-1962, -2947, 935, 0},
            {-1700, -4670, 1332, 0}, {-2056, -4399, 1214, 0}, {-1723, -4108, 818, 0},
            {-1373, -4321, 904, 0}, {-1228, -3194, 1107, 0}, {-706, -475, -45, 0},
            {-512, -1275, -1606, 0}, {-419, -475, 1104, 0}, {891, -475, -45, 0},
            {-1404, -1156, 1767, 0}, {-980, -2418, 1655, 0}, {94, -3594, 1592, 0},
            {127, -3548, 741, 0}, {1056, -3702, 1420, 0}, {-419, -475, -1001, 0},
            {1191, -3678, 868, 0}, {605, -475, 1104, 0}, {-148, -2393, -44, 0},
            {914, -3070, -1319, 0}, {-178, -4763, 773, 0}, {459, -5504, 995, 0},
            {-235, -4770, 1624, 0}, {349, -5511, 1547, 0}, {-1263, -5649, 1364, 0},
            {-919, -4901, 1544, 0}, {-1326, -5660, 742, 0}, {-903, -4956, 692, 0},
            {-2224, -4967, 1321, 0}, {-1567, -4635, 1493, 0}, {-2287, -4975, 695, 0},
            {-1678, -4630, 641, 0}, {-105, -4834, 576, 0}, {-552, -4193, 617, 0},
            {-543, -3702, -1526, 0}, {-267, -4200, -1453, 0}, {-1116, -4178, 534, 0},
            {-1149, -3718, -1506, 0}, {-1659, -4789, 388, 0}, {-1456, -4265, -1278, 0},
            {-1649, -3710, 567, 0}, {-1659, -3273, -1375, 0}, {-2239, -3916, 415, 0},
            {-2023, -3460, -1170, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 49}, {
            {2106, 877, -3402, 0}, {-1461, 37, -3827, 0}, {-3220, 719, -2427, 0},
            {879, -920, 3893, 0}, {-4025, 319, 691, 0}, {-1905, -1011, -3482, 0},
            {1978, -2643, 2425, 0}, {-3280, -2161, -1161, 0}, {-1291, -967, -3765, 0},
            {1978, -1746, -3133, 0}, {2381, -3318, 317, 0}, {-3966, 824, -605, 0},
            {-3108, 468, -2626, 0}, {-1577, 1857, 3293, 0}, {4086, 291, 5, 0},
            {-1592, 2324, 2974, 0}, {856, -566, 3965, 0}, {-2616, -1474, 2786, 0},
            {-4036, 699, 16, 0}, {2819, 167, 2967, 0}, {-1886, 1065, -3477, 0},
            {3944, -1105, 66, 0}, {1972, 912, 3472, 0}, {-2592, -2116, -2363, 0},
            {3172, -480, -2546, 0}, {-1494, 1633, -3446, 0}, {1966, -2426, -2651, 0},
            {-1871, 1744, 3199, 0}, {1522, -2181, 3115, 0}, {-1008, -2962, 2643, 0},
            {-120, 2701, 3077, 0}, {-528, -3070, -2659, 0}, {494, 2611, -3117, 0},
            {-3030, -258, 2744, 0}, {-501, 3583, 1920, 0}, {-3161, -89, -2603, 0},
            {-187, 3630, -1889, 0}, {821, -3320, 2255, 0}, {-1351, 2126, 3230, 0},
            {-1372, 2615, -2838, 0}, {923, -2112, -3386, 0}, {614, 2200, 3400, 0},
            {407, 2783, -2978, 0}, {-1810, -3048, 2052, 0}, {-1573, -2353, -2961, 0},
            {328, 3021, 2747, 0}, {-249, 3842, -1399, 0}, {-3319, 552, 2336, 0},
            {-3446, 282, -2196, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3853, 49), BAG2_COPY_IN(3851, 50), BAG2_COPY_IN(3854, 51),
            BAG2_COPY_IN(3852, 52), BAG2_COPY_IN(3856, 53), BAG2_COPY_IN(3855, 54),
        },
        .prims06 = {
            {{0, 10, 16, 17}, {1345, 1351, 1352}, {0, 0}},
            {{0, 14, 50, 52}, {1349, 1072, 1073}, {0, 0}},
            {{0, 3, 4, 15}, {1338, 1339, 1350}, {0, 0}},
            {{0, 20, 0, 52}, {1355, 1335, 1073}, {0, 0}},
            {{0, 11, 20, 54}, {1346, 1355, 1076}, {0, 0}},
            {{0, 11, 51, 49}, {1346, 1075, 1074}, {0, 0}},
            {{0, 6, 3, 10}, {1341, 1338, 1345}, {0, 0}},
            {{0, 24, 21, 14}, {1359, 1356, 1349}, {0, 0}},
            {{0, 16, 15, 22}, {1351, 1350, 1357}, {0, 0}},
            {{0, 19, 17, 16}, {1354, 1352, 1351}, {0, 0}},
            {{0, 19, 22, 14}, {1354, 1357, 1349}, {0, 0}},
            {{0, 15, 16, 3}, {1350, 1351, 1338}, {0, 0}},
            {{0, 11, 23, 12}, {1346, 1358, 1347}, {0, 0}},
            {{0, 14, 21, 19}, {1349, 1356, 1354}, {0, 0}},
            {{0, 23, 1, 12}, {1358, 1336, 1347}, {0, 0}},
            {{0, 15, 4, 2}, {1350, 1339, 1337}, {0, 0}},
            {{0, 10, 3, 16}, {1345, 1338, 1351}, {0, 0}},
            {{0, 1, 24, 0}, {1336, 1359, 1335}, {0, 0}},
            {{0, 23, 11, 2}, {1358, 1346, 1337}, {0, 0}},
            {{0, 10, 9, 6}, {1345, 1344, 1341}, {0, 0}},
            {{0, 0, 20, 12}, {1335, 1355, 1347}, {0, 0}},
            {{0, 12, 20, 11}, {1347, 1355, 1346}, {0, 0}},
            {{0, 11, 13, 15}, {1346, 1348, 1350}, {0, 0}},
            {{0, 14, 0, 24}, {1349, 1335, 1359}, {0, 0}},
            {{0, 10, 17, 23}, {1345, 1352, 1358}, {0, 0}},
            {{0, 14, 22, 53}, {1349, 1357, 1077}, {0, 0}},
            {{0, 13, 49, 53}, {1348, 1074, 1077}, {0, 0}},
            {{0, 23, 5, 10}, {1358, 1340, 1345}, {0, 0}},
            {{0, 2, 11, 15}, {1337, 1346, 1350}, {0, 0}},
            {{0, 53, 22, 13}, {1077, 1357, 1348}, {0, 0}},
            {{0, 53, 50, 14}, {1077, 1072, 1349}, {0, 0}},
            {{0, 49, 13, 11}, {1074, 1348, 1346}, {0, 0}},
            {{0, 54, 51, 11}, {1076, 1075, 1346}, {0, 0}},
            {{0, 52, 0, 14}, {1073, 1335, 1349}, {0, 0}},
            {{0, 52, 54, 20}, {1073, 1076, 1355}, {0, 0}},
            {{0, 0, 12, 1}, {1335, 1347, 1336}, {0, 0}},
            {{0, 22, 15, 13}, {1357, 1350, 1348}, {0, 0}},
            {{0, 2, 4, 5}, {1337, 1339, 1340}, {0, 0}},
            {{0, 16, 22, 19}, {1351, 1357, 1354}, {0, 0}},
            {{0, 5, 23, 2}, {1340, 1358, 1337}, {0, 0}},
            {{0, 40, 24, 1}, {1375, 1359, 1336}, {0, 0}},
            {{0, 1, 39, 40}, {1336, 1374, 1375}, {0, 0}},
        },
        .prims07 = {
            {{8, 7, 6, 9}, {1344, 1341, 1342, 1343}},
            {{7, 4, 3, 6}, {1341, 1338, 1339, 1342}},
            {{8, 9, 10, 5}, {1340, 1345, 1344, 1343}},
            {{18, 1, 23, 17}, {1352, 1358, 1336, 1353}},
            {{35, 36, 34, 33}, {1368, 1369, 1371, 1370}},
            {{8, 5, 4, 7}, {1342, 1339, 1340, 1343}},
            {{48, 46, 45, 47}, {1382, 1380, 1381, 1383}},
            {{25, 26, 21, 18}, {1353, 1356, 1361, 1360}},
            {{17, 27, 25, 18}, {1353, 1360, 1362, 1352}},
            {{28, 19, 21, 26}, {1361, 1356, 1354, 1363}},
            {{27, 17, 19, 28}, {1363, 1354, 1352, 1362}},
            {{30, 27, 28, 29}, {1364, 1363, 1362, 1365}},
            {{28, 26, 31, 29}, {1364, 1366, 1361, 1363}},
            {{32, 31, 26, 25}, {1360, 1361, 1366, 1367}},
            {{30, 32, 25, 27}, {1362, 1360, 1367, 1365}},
            {{34, 30, 29, 33}, {1368, 1364, 1365, 1369}},
            {{29, 31, 35, 33}, {1368, 1370, 1366, 1364}},
            {{36, 35, 31, 32}, {1367, 1366, 1370, 1371}},
            {{34, 36, 32, 30}, {1365, 1367, 1371, 1369}},
            {{38, 18, 21, 37}, {1372, 1356, 1353, 1373}},
            {{38, 39, 1, 18}, {1353, 1336, 1374, 1373}},
            {{40, 37, 21, 24}, {1359, 1356, 1372, 1375}},
            {{41, 42, 39, 38}, {1373, 1374, 1377, 1376}},
            {{41, 38, 37, 43}, {1378, 1372, 1373, 1376}},
            {{44, 43, 37, 40}, {1375, 1372, 1378, 1379}},
            {{39, 42, 44, 40}, {1375, 1379, 1377, 1374}},
            {{46, 42, 41, 45}, {1380, 1376, 1377, 1381}},
            {{45, 41, 43, 47}, {1382, 1378, 1376, 1380}},
            {{48, 47, 43, 44}, {1379, 1378, 1382, 1383}},
            {{46, 48, 44, 42}, {1377, 1379, 1383, 1381}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {6205, 26252, -232}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 49, .normal_base = 1384, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 32, [7] = 5, [8] = 10, [9] = 25},
            .bbox = {
                {-2369, -5660, -1860, 0}, {1191, 328, 1606, 0}, {-2728, -5660, 1332, 0},
                {-2324, -5660, -1939, 0}, {864, -5660, 1775, 0}, {-2728, 328, 1332, 0},
            },
        },
        .vertices = {
            {605, -475, 1001, 0}, {228, -2965, 1525, 0}, {-1722, -1714, -450, 0},
            {-1689, -2938, -1861, 0}, {-2369, -2771, -1576, 0}, {-1962, -2947, -935, 0},
            {-1700, -4670, -1332, 0}, {-2056, -4399, -1214, 0}, {-1723, -4108, -818, 0},
            {-1373, -4321, -904, 0}, {-1228, -3194, -1107, 0}, {-706, -475, 45, 0},
            {-512, -1275, 1606, 0}, {-419, -475, -1104, 0}, {891, -475, 45, 0},
            {-1404, -1156, -1767, 0}, {-980, -2418, -1655, 0}, {94, -3594, -1592, 0},
            {127, -3548, -741, 0}, {1056, -3702, -1420, 0}, {-419, -475, 1001, 0},
            {1191, -3678, -868, 0}, {605, -475, -1104, 0}, {-148, -2393, 44, 0},
            {914, -3070, 1319, 0}, {-178, -4763, -773, 0}, {459, -5504, -995, 0},
            {-235, -4770, -1624, 0}, {349, -5511, -1547, 0}, {-1263, -5649, -1364, 0},
            {-919, -4901, -1544, 0}, {-1326, -5660, -742, 0}, {-903, -4956, -692, 0},
            {-2224, -4967, -1321, 0}, {-1567, -4635, -1493, 0}, {-2287, -4975, -695, 0},
            {-1678, -4630, -641, 0}, {-105, -4834, -576, 0}, {-552, -4193, -617, 0},
            {-543, -3702, 1526, 0}, {-267, -4200, 1453, 0}, {-1116, -4178, -534, 0},
            {-1149, -3718, 1506, 0}, {-1659, -4789, -388, 0}, {-1456, -4265, 1278, 0},
            {-1649, -3710, -567, 0}, {-1659, -3273, 1375, 0}, {-2239, -3916, -415, 0},
            {-2023, -3460, 1170, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 25}, {
            {2106, 877, 3402, 0}, {-2108, -1087, 3339, 0}, {-3221, 719, 2427, 0},
            {879, -920, -3893, 0}, {-4025, 319, -691, 0}, {-1905, -1011, 3482, 0},
            {1978, -2643, -2425, 0}, {-3280, -2161, 1161, 0}, {-1291, -967, 3765, 0},
            {1978, -1746, 3133, 0}, {2381, -3318, -317, 0}, {-3903, 733, 1004, 0},
            {-3108, 468, 2626, 0}, {-1577, 1857, -3293, 0}, {4086, 291, -5, 0},
            {-1592, 2324, -2974, 0}, {856, -566, -3965, 0}, {-2206, -2150, -2700, 0},
            {-4084, -86, 306, 0}, {2819, 167, -2967, 0}, {-1120, 1060, 3794, 0},
            {3992, -915, -62, 0}, {1365, 962, -3740, 0}, {-2592, -2116, 2363, 0},
            {3172, -480, 2546, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 33}, {
            {2106, 877, 3402, 0}, {-322, 1543, 3780, 0}, {4086, 291, -5, 0},
            {-3036, -395, -2721, 0}, {-3928, 1143, -204, 0}, {2819, 167, -2967, 0},
            {3889, -1283, -69, 0}, {3960, 352, -988, 0}, {3172, -480, 2546, 0},
            {-1494, 1633, 3446, 0}, {1966, -2426, 2651, 0}, {-1871, 1744, -3199, 0},
            {1522, -2181, -3115, 0}, {-1008, -2962, -2643, 0}, {-120, 2701, -3077, 0},
            {-528, -3070, 2659, 0}, {494, 2611, 3117, 0}, {-3030, -258, -2744, 0},
            {-501, 3583, -1920, 0}, {-3161, -89, 2603, 0}, {-187, 3630, 1889, 0},
            {821, -3320, -2255, 0}, {-1351, 2126, -3230, 0}, {-1372, 2615, 2838, 0},
            {923, -2112, 3386, 0}, {614, 2200, -3400, 0}, {407, 2783, 2978, 0},
            {-1810, -3048, -2052, 0}, {-1573, -2353, 2961, 0}, {328, 3021, -2747, 0},
            {-249, 3842, 1399, 0}, {-3319, 552, -2336, 0}, {-3446, 282, 2196, 0},
        } },
        .group2 = { {{253, 184, 128, 0}, 33}, {
            {2106, 877, 3402, 0}, {-322, 1543, 3780, 0}, {4086, 291, -5, 0},
            {-3036, -395, -2721, 0}, {-3928, 1143, -204, 0}, {2819, 167, -2967, 0},
            {3889, -1283, -69, 0}, {3960, 352, -988, 0}, {3172, -480, 2546, 0},
            {-1494, 1633, 3446, 0}, {1966, -2426, 2651, 0}, {-1871, 1744, -3199, 0},
            {1522, -2181, -3115, 0}, {-1008, -2962, -2643, 0}, {-120, 2701, -3077, 0},
            {-528, -3070, 2659, 0}, {494, 2611, 3117, 0}, {-3030, -258, -2744, 0},
            {-501, 3583, -1920, 0}, {-3161, -89, 2603, 0}, {-187, 3630, 1889, 0},
            {821, -3320, -2255, 0}, {-1351, 2126, -3230, 0}, {-1372, 2615, 2838, 0},
            {923, -2112, 3386, 0}, {614, 2200, -3400, 0}, {407, 2783, 2978, 0},
            {-1810, -3048, -2052, 0}, {-1573, -2353, 2961, 0}, {328, 3021, -2747, 0},
            {-249, 3842, 1399, 0}, {-3319, 552, -2336, 0}, {-3446, 282, 2196, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 3}, {
            {-3990, 915, 155, 0}, {-1577, 1857, -3293, 0}, {-3865, 706, 1159, 0},
        } },
        .group4 = { {{253, 184, 128, 0}, 3}, {
            {-3990, 915, 155, 0}, {-1577, 1857, -3293, 0}, {-3865, 706, 1159, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4877, 49), BAG2_COPY_IN(4875, 50), BAG2_COPY_IN(4878, 51),
            BAG2_COPY_IN(4876, 52), BAG2_COPY_IN(4880, 53), BAG2_COPY_IN(4879, 54),
        },
        .prims06 = {
            {{0, 17, 16, 10}, {1401, 1400, 1394}, {0, 0}},
            {{0, 15, 4, 3}, {1399, 1388, 1387}, {0, 0}},
            {{0, 52, 0, 20}, {1270, 1384, 1404}, {0, 0}},
            {{0, 10, 3, 6}, {1394, 1387, 1390}, {0, 0}},
            {{0, 14, 21, 24}, {1398, 1405, 1408}, {0, 0}},
            {{0, 22, 15, 16}, {1406, 1399, 1400}, {0, 0}},
            {{0, 16, 17, 19}, {1400, 1401, 1403}, {0, 0}},
            {{0, 14, 22, 19}, {1398, 1406, 1403}, {0, 0}},
            {{0, 3, 16, 15}, {1387, 1400, 1399}, {0, 0}},
            {{0, 12, 23, 11}, {1396, 1407, 1395}, {0, 0}},
            {{0, 19, 21, 14}, {1403, 1405, 1398}, {0, 0}},
            {{0, 12, 1, 23}, {1396, 1385, 1407}, {0, 0}},
            {{0, 2, 4, 15}, {1386, 1388, 1399}, {0, 0}},
            {{0, 16, 3, 10}, {1400, 1387, 1394}, {0, 0}},
            {{0, 0, 24, 1}, {1384, 1408, 1385}, {0, 0}},
            {{0, 2, 11, 23}, {1386, 1395, 1407}, {0, 0}},
            {{0, 6, 9, 10}, {1390, 1393, 1394}, {0, 0}},
            {{0, 12, 20, 0}, {1396, 1404, 1384}, {0, 0}},
            {{0, 11, 20, 12}, {1395, 1404, 1396}, {0, 0}},
            {{0, 15, 13, 11}, {1399, 1397, 1395}, {0, 0}},
            {{0, 24, 0, 14}, {1408, 1384, 1398}, {0, 0}},
            {{0, 23, 17, 10}, {1407, 1401, 1394}, {0, 0}},
            {{0, 53, 49, 13}, {1272, 1271, 1397}, {0, 0}},
            {{0, 10, 5, 23}, {1394, 1389, 1407}, {0, 0}},
            {{0, 15, 11, 2}, {1399, 1395, 1386}, {0, 0}},
            {{0, 13, 22, 53}, {1397, 1406, 1272}, {0, 0}},
            {{0, 20, 54, 52}, {1404, 1256, 1270}, {0, 0}},
            {{0, 1, 12, 0}, {1385, 1396, 1384}, {0, 0}},
            {{0, 13, 15, 22}, {1397, 1399, 1406}, {0, 0}},
            {{0, 5, 4, 2}, {1389, 1388, 1386}, {0, 0}},
            {{0, 19, 22, 16}, {1403, 1406, 1400}, {0, 0}},
            {{0, 2, 23, 5}, {1386, 1407, 1389}, {0, 0}},
        },
        .prims07 = {
            {{8, 9, 6, 7}, {1391, 1390, 1393, 1392}},
            {{7, 6, 3, 4}, {1388, 1387, 1390, 1391}},
            {{8, 5, 10, 9}, {1393, 1394, 1389, 1392}},
            {{18, 17, 23, 1}, {1385, 1407, 1401, 1402}},
            {{8, 7, 4, 5}, {1389, 1388, 1391, 1392}},
        },
        .prims08 = {
            {{0, 52, 50, 14}, {1270, 1269, 1411}, {1282, 1281, 1444}, {{97, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 54, 20, 11}, {1256, 1477, 1475}, {1285, 1480, 1478}, {{71, 241}, {70, 255}, {83, 255}}, 0x20, 2},
            {{0, 49, 51, 11}, {1271, 1255, 1475}, {1283, 1284, 1478}, {{96, 240}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 53, 22, 14}, {1272, 1416, 1411}, {1286, 1449, 1444}, {{69, 240}, {69, 255}, {84, 255}}, 0x20, 2},
            {{0, 14, 50, 53}, {1411, 1269, 1272}, {1444, 1281, 1286}, {{84, 255}, {84, 240}, {69, 240}}, 0x20, 2},
            {{0, 11, 13, 49}, {1475, 1476, 1271}, {1478, 1479, 1283}, {{83, 255}, {98, 254}, {96, 240}}, 0x20, 2},
            {{0, 11, 51, 54}, {1475, 1255, 1256}, {1478, 1284, 1285}, {{83, 255}, {83, 241}, {71, 241}}, 0x20, 2},
            {{0, 14, 0, 52}, {1411, 1409, 1270}, {1444, 1442, 1282}, {{84, 255}, {97, 255}, {97, 240}}, 0x20, 2},
            {{0, 1, 24, 40}, {1410, 1417, 1433}, {1443, 1450, 1466}, {{0, 255}, {0, 255}, {0, 255}}, 0x20, 2},
            {{0, 40, 39, 1}, {1433, 1432, 1410}, {1466, 1465, 1443}, {{0, 255}, {0, 255}, {0, 255}}, 0x20, 2},
        },
        .prims09 = {
            {{35, 33, 34, 36}, {1429, 1427, 1426, 1428}, {1462, 1460, 1459, 1461}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{48, 47, 45, 46}, {1439, 1438, 1440, 1441}, {1472, 1471, 1473, 1474}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{25, 18, 21, 26}, {1419, 1415, 1413, 1418}, {1452, 1448, 1446, 1451}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{17, 18, 25, 27}, {1420, 1418, 1413, 1412}, {1453, 1451, 1446, 1445}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{28, 26, 21, 19}, {1414, 1415, 1419, 1421}, {1447, 1448, 1452, 1454}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{27, 28, 19, 17}, {1412, 1414, 1421, 1420}, {1445, 1447, 1454, 1453}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{30, 29, 28, 27}, {1420, 1421, 1422, 1423}, {1453, 1454, 1455, 1456}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{28, 29, 31, 26}, {1419, 1424, 1422, 1421}, {1452, 1457, 1455, 1454}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{32, 25, 26, 31}, {1424, 1419, 1418, 1425}, {1457, 1452, 1451, 1458}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{30, 27, 25, 32}, {1425, 1418, 1420, 1423}, {1458, 1451, 1453, 1456}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{34, 33, 29, 30}, {1423, 1422, 1426, 1427}, {1456, 1455, 1459, 1460}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{29, 33, 35, 31}, {1424, 1428, 1426, 1422}, {1457, 1461, 1459, 1455}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{36, 32, 31, 35}, {1428, 1424, 1425, 1429}, {1461, 1457, 1458, 1462}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{34, 30, 32, 36}, {1429, 1425, 1423, 1427}, {1462, 1458, 1456, 1460}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{38, 37, 21, 18}, {1413, 1415, 1430, 1431}, {1446, 1448, 1463, 1464}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{38, 18, 1, 39}, {1432, 1410, 1413, 1431}, {1465, 1443, 1446, 1464}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{40, 24, 21, 37}, {1430, 1415, 1417, 1433}, {1463, 1448, 1450, 1466}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{41, 38, 39, 42}, {1435, 1432, 1431, 1434}, {1468, 1465, 1464, 1467}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{41, 43, 37, 38}, {1431, 1430, 1436, 1434}, {1464, 1463, 1469, 1467}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{44, 40, 37, 43}, {1436, 1430, 1433, 1437}, {1469, 1463, 1466, 1470}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{39, 40, 44, 42}, {1435, 1437, 1433, 1432}, {1468, 1470, 1466, 1465}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{46, 45, 41, 42}, {1435, 1434, 1438, 1439}, {1468, 1467, 1471, 1472}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{45, 47, 43, 41}, {1434, 1436, 1440, 1438}, {1467, 1469, 1473, 1471}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{48, 44, 43, 47}, {1440, 1436, 1437, 1441}, {1473, 1469, 1470, 1474}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{46, 42, 44, 48}, {1441, 1437, 1435, 1439}, {1474, 1470, 1468, 1472}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-12410, 0, 0}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 44, .normal_base = 1481, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 38, [7] = 27},
            .bbox = {
                {-2286, -7128, -1797, 0}, {1266, 328, 3302, 0}, {-2958, -7128, 1529, 0},
                {-36, -7128, -2214, 0}, {-497, -7128, 3450, 0}, {-2958, 328, 1529, 0},
            },
        },
        .vertices = {
            {-994, -1714, 862, 0}, {-236, -2610, 2726, 0}, {-916, -2443, 2441, 0},
            {-960, -4165, 3089, 0}, {-628, -4064, 2622, 0}, {-277, -4277, 2708, 0},
            {-706, -475, -45, 0}, {686, -3413, -1591, 0}, {-918, -5005, 1544, 0},
            {-951, -5060, 692, 0}, {-2224, -4967, 1321, 0}, {-1567, -4635, 1532, 0},
            {-2287, -4975, 757, 0}, {-1678, -4630, 641, 0}, {605, -475, -1001, 0},
            {228, -3363, -1797, 0}, {-508, -2947, 1878, 0}, {-605, -4436, 3303, 0},
            {-512, -1421, -1606, 0}, {-419, -475, 1104, 0}, {891, -475, -45, 0},
            {-346, -1156, 1901, 0}, {94, -3594, 1592, 0}, {127, -3548, 649, 0},
            {1066, -3678, 1447, 0}, {-419, -475, -1001, 0}, {1191, -3678, 868, 0},
            {605, -475, 1104, 0}, {-148, -2393, -44, 0}, {-178, -4879, 708, 0},
            {459, -5504, 931, 0}, {-235, -4887, 1624, 0}, {349, -5511, 1547, 0},
            {-1263, -5649, 1364, 0}, {-1326, -5660, 821, 0}, {225, -3194, 2050, 0},
            {484, -5165, 521, 0}, {1266, -5296, 741, 0}, {544, -4980, -1620, 0},
            {990, -5086, -1414, 0}, {548, -7129, 408, 0}, {21, -6806, 188, 0},
            {380, -6919, -1244, 0}, {48, -6695, -1450, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 44}, {
            {-4023, -499, -583, 0}, {1461, 1343, 3583, 0}, {-3611, 957, 1681, 0},
            {-3680, -1771, -311, 0}, {-1885, -2381, -2749, 0}, {1021, -3438, -1979, 0},
            {-4078, 131, -356, 0}, {3421, 364, -2223, 0}, {117, 2638, 3131, 0},
            {554, 2416, -3261, 0}, {-3039, -351, 2724, 0}, {-273, 3610, 1916, 0},
            {-3254, -357, -2463, 0}, {-49, 3590, -1971, 0}, {2129, 865, -3390, 0},
            {-2099, -537, -3476, 0}, {-2532, -2514, -2011, 0}, {2268, -1295, 3155, 0},
            {-3207, 471, -2504, 0}, {-2523, 1613, 2795, 0}, {4088, 241, -60, 0},
            {-676, 2506, 3169, 0}, {-3296, -918, 2252, 0}, {-4045, -608, -214, 0},
            {3108, -556, 2609, 0}, {-1898, 948, -3504, 0}, {4086, -284, 29, 0},
            {2602, 1203, 2925, 0}, {-3692, -1652, -646, 0}, {-1533, 1472, -3501, 0},
            {1905, -2533, -2594, 0}, {-1884, 1671, 3231, 0}, {1500, -2235, 3088, 0},
            {-1006, -3005, 2596, 0}, {-679, -3185, -2484, 0}, {2366, -2459, 2265, 0},
            {-3326, -130, 2387, 0}, {2631, -764, 3045, 0}, {-2199, -287, -3444, 0},
            {3208, -529, -2492, 0}, {226, -3530, 2065, 0}, {-3511, -1250, 1699, 0},
            {1863, -2782, -2359, 0}, {-2699, -1955, -2382, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3851, 44), BAG2_COPY_IN(3854, 45), BAG2_COPY_IN(3853, 46),
            BAG2_COPY_IN(3852, 47), BAG2_COPY_IN(3856, 48), BAG2_COPY_IN(3855, 49),
        },
        .prims06 = {
            {{0, 24, 22, 35}, {1505, 1503, 1516}, {0, 0}},
            {{0, 20, 44, 47}, {1501, 1072, 1073}, {0, 0}},
            {{0, 1, 2, 21}, {1482, 1483, 1502}, {0, 0}},
            {{0, 25, 14, 47}, {1506, 1495, 1073}, {0, 0}},
            {{0, 6, 25, 49}, {1487, 1506, 1076}, {0, 0}},
            {{0, 6, 45, 46}, {1487, 1075, 1074}, {0, 0}},
            {{0, 17, 1, 35}, {1498, 1482, 1516}, {0, 0}},
            {{0, 7, 26, 20}, {1488, 1507, 1501}, {0, 0}},
            {{0, 27, 35, 1}, {1508, 1516, 1482}, {0, 0}},
            {{0, 24, 27, 20}, {1505, 1508, 1501}, {0, 0}},
            {{0, 6, 28, 18}, {1487, 1509, 1499}, {0, 0}},
            {{0, 20, 26, 24}, {1501, 1507, 1505}, {0, 0}},
            {{0, 28, 15, 18}, {1509, 1496, 1499}, {0, 0}},
            {{0, 19, 21, 2}, {1500, 1502, 1483}, {0, 0}},
            {{0, 2, 0, 19}, {1483, 1481, 1500}, {0, 0}},
            {{0, 15, 7, 14}, {1496, 1488, 1495}, {0, 0}},
            {{0, 28, 6, 0}, {1509, 1487, 1481}, {0, 0}},
            {{0, 35, 5, 17}, {1516, 1486, 1498}, {0, 0}},
            {{0, 14, 25, 18}, {1495, 1506, 1499}, {0, 0}},
            {{0, 18, 25, 6}, {1499, 1506, 1487}, {0, 0}},
            {{0, 0, 6, 19}, {1481, 1487, 1500}, {0, 0}},
            {{0, 20, 14, 7}, {1501, 1495, 1488}, {0, 0}},
            {{0, 35, 22, 28}, {1516, 1503, 1509}, {0, 0}},
            {{0, 20, 27, 48}, {1501, 1508, 1077}, {0, 0}},
            {{0, 19, 46, 48}, {1500, 1074, 1077}, {0, 0}},
            {{0, 28, 16, 35}, {1509, 1497, 1516}, {0, 0}},
            {{0, 48, 27, 19}, {1077, 1508, 1500}, {0, 0}},
            {{0, 48, 44, 20}, {1077, 1072, 1501}, {0, 0}},
            {{0, 46, 19, 6}, {1074, 1500, 1487}, {0, 0}},
            {{0, 49, 45, 6}, {1076, 1075, 1487}, {0, 0}},
            {{0, 47, 14, 20}, {1073, 1495, 1501}, {0, 0}},
            {{0, 47, 49, 25}, {1073, 1076, 1506}, {0, 0}},
            {{0, 14, 18, 15}, {1495, 1499, 1496}, {0, 0}},
            {{0, 27, 21, 19}, {1508, 1502, 1500}, {0, 0}},
            {{0, 0, 2, 16}, {1481, 1483, 1497}, {0, 0}},
            {{0, 35, 27, 24}, {1516, 1508, 1505}, {0, 0}},
            {{0, 16, 28, 0}, {1497, 1509, 1481}, {0, 0}},
            {{0, 1, 21, 27}, {1482, 1502, 1508}, {0, 0}},
        },
        .prims07 = {
            {{4, 3, 17, 5}, {1486, 1498, 1484, 1485}},
            {{3, 2, 1, 17}, {1498, 1482, 1483, 1484}},
            {{4, 5, 35, 16}, {1497, 1516, 1486, 1485}},
            {{23, 15, 28, 22}, {1503, 1509, 1496, 1504}},
            {{12, 13, 11, 10}, {1491, 1492, 1494, 1493}},
            {{4, 16, 2, 3}, {1484, 1483, 1497, 1485}},
            {{29, 30, 26, 23}, {1504, 1507, 1511, 1510}},
            {{31, 29, 23, 22}, {1503, 1504, 1510, 1512}},
            {{24, 26, 30, 32}, {1513, 1511, 1507, 1505}},
            {{31, 22, 24, 32}, {1513, 1505, 1503, 1512}},
            {{8, 31, 32, 33}, {1514, 1513, 1512, 1489}},
            {{33, 32, 30, 34}, {1515, 1511, 1513, 1514}},
            {{9, 34, 30, 29}, {1510, 1511, 1515, 1490}},
            {{8, 9, 29, 31}, {1512, 1510, 1490, 1489}},
            {{11, 8, 33, 10}, {1491, 1514, 1489, 1492}},
            {{34, 12, 10, 33}, {1514, 1491, 1493, 1515}},
            {{13, 12, 34, 9}, {1490, 1515, 1493, 1494}},
            {{8, 11, 13, 9}, {1490, 1494, 1492, 1489}},
            {{42, 43, 41, 40}, {1521, 1522, 1524, 1523}},
            {{36, 23, 26, 37}, {1518, 1507, 1504, 1517}},
            {{38, 15, 23, 36}, {1517, 1504, 1496, 1519}},
            {{38, 39, 7, 15}, {1496, 1488, 1520, 1519}},
            {{37, 26, 7, 39}, {1520, 1488, 1507, 1518}},
            {{41, 36, 37, 40}, {1521, 1518, 1517, 1522}},
            {{42, 40, 37, 39}, {1520, 1518, 1521, 1523}},
            {{43, 42, 39, 38}, {1519, 1520, 1523, 1524}},
            {{41, 43, 38, 36}, {1517, 1519, 1524, 1522}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-12410, 0, 0}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 44, .normal_base = 1525, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 30, [7] = 5, [8] = 8, [9] = 22},
            .bbox = {
                {-2286, -7128, -3302, 0}, {1266, 328, 1797, 0}, {-2958, -7128, -1529, 0},
                {-497, -7128, -3450, 0}, {-36, -7128, 2214, 0}, {-2958, 328, -1529, 0},
            },
        },
        .vertices = {
            {-994, -1714, -862, 0}, {-236, -2610, -2726, 0}, {-916, -2443, -2441, 0},
            {-960, -4165, -3089, 0}, {-628, -4064, -2622, 0}, {-277, -4277, -2708, 0},
            {-706, -475, 45, 0}, {686, -3413, 1591, 0}, {-918, -5005, -1544, 0},
            {-951, -5060, -692, 0}, {-2224, -4967, -1321, 0}, {-1567, -4635, -1532, 0},
            {-2287, -4975, -757, 0}, {-1678, -4630, -641, 0}, {605, -475, 1001, 0},
            {228, -3363, 1797, 0}, {-508, -2947, -1878, 0}, {-605, -4436, -3303, 0},
            {-512, -1421, 1606, 0}, {-419, -475, -1104, 0}, {891, -475, 45, 0},
            {-346, -1156, -1901, 0}, {94, -3594, -1592, 0}, {127, -3548, -649, 0},
            {1066, -3678, -1447, 0}, {-419, -475, 1001, 0}, {1191, -3678, -868, 0},
            {605, -475, -1104, 0}, {-148, -2393, 44, 0}, {-178, -4879, -708, 0},
            {459, -5504, -931, 0}, {-235, -4887, -1624, 0}, {349, -5511, -1547, 0},
            {-1263, -5649, -1364, 0}, {-1326, -5660, -821, 0}, {225, -3194, -2050, 0},
            {484, -5165, -521, 0}, {1266, -5296, -741, 0}, {544, -4980, 1620, 0},
            {990, -5086, 1414, 0}, {548, -7129, -408, 0}, {21, -6806, -188, 0},
            {380, -6919, 1244, 0}, {48, -6695, 1450, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 24}, {
            {-4023, -499, 583, 0}, {1461, 1343, -3583, 0}, {-3611, 957, -1681, 0},
            {-3680, -1771, 311, 0}, {-1885, -2381, 2749, 0}, {1021, -3438, 1979, 0},
            {-4078, 131, 356, 0}, {3421, 364, 2223, 0}, {2129, 865, 3390, 0},
            {-2099, -537, 3476, 0}, {-2532, -2514, 2011, 0}, {2268, -1295, -3155, 0},
            {-3207, 471, 2504, 0}, {-2523, 1613, -2795, 0}, {4088, 241, 60, 0},
            {-676, 2506, -3169, 0}, {-3586, -720, -1843, 0}, {-4078, -328, 206, 0},
            {3348, -365, -2332, 0}, {-1127, 947, 3822, 0}, {4095, -63, -39, 0},
            {2602, 1203, -2925, 0}, {-3692, -1652, 646, 0}, {2366, -2459, -2265, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 29}, {
            {3421, 364, 2223, 0}, {117, 2638, -3131, 0}, {554, 2416, 3261, 0},
            {-3039, -351, -2724, 0}, {-273, 3610, -1916, 0}, {-3254, -357, 2463, 0},
            {-49, 3590, 1971, 0}, {2129, 865, 3390, 0}, {-2099, -537, 3476, 0}, {4088, 241, 60, 0},
            {-2714, -1202, -2823, 0}, {-4022, -742, 218, 0}, {2501, -938, -3105, 0},
            {4064, -508, -20, 0}, {2602, 1203, -2925, 0}, {-1533, 1472, 3501, 0},
            {1905, -2533, 2594, 0}, {-1884, 1671, -3231, 0}, {1500, -2235, -3088, 0},
            {-1006, -3005, -2596, 0}, {-679, -3185, 2484, 0}, {-3326, -130, -2387, 0},
            {2631, -764, -3045, 0}, {-2199, -287, 3444, 0}, {3208, -529, 2492, 0},
            {226, -3530, -2065, 0}, {-3511, -1250, -1699, 0}, {1863, -2782, 2359, 0},
            {-2699, -1955, 2382, 0},
        } },
        .group2 = { {{253, 184, 128, 0}, 29}, {
            {3421, 364, 2223, 0}, {117, 2638, -3131, 0}, {554, 2416, 3261, 0},
            {-3039, -351, -2724, 0}, {-273, 3610, -1916, 0}, {-3254, -357, 2463, 0},
            {-49, 3590, 1971, 0}, {2129, 865, 3390, 0}, {-2099, -537, 3476, 0}, {4088, 241, 60, 0},
            {-2714, -1202, -2823, 0}, {-4022, -742, 218, 0}, {2501, -938, -3105, 0},
            {4064, -508, -20, 0}, {2602, 1203, -2925, 0}, {-1533, 1472, 3501, 0},
            {1905, -2533, 2594, 0}, {-1884, 1671, -3231, 0}, {1500, -2235, -3088, 0},
            {-1006, -3005, -2596, 0}, {-679, -3185, 2484, 0}, {-3326, -130, -2387, 0},
            {2631, -764, -3045, 0}, {-2199, -287, 3444, 0}, {3208, -529, 2492, 0},
            {226, -3530, -2065, 0}, {-3511, -1250, -1699, 0}, {1863, -2782, 2359, 0},
            {-2699, -1955, 2382, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 3}, {
            {-4078, 131, 356, 0}, {-2523, 1613, -2795, 0}, {-3879, 612, 1164, 0},
        } },
        .group4 = { {{253, 184, 128, 0}, 3}, {
            {-4078, 131, 356, 0}, {-2523, 1613, -2795, 0}, {-3879, 612, 1164, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4875, 44), BAG2_COPY_IN(4878, 45), BAG2_COPY_IN(4877, 46),
            BAG2_COPY_IN(4876, 47), BAG2_COPY_IN(4880, 48), BAG2_COPY_IN(4879, 49),
        },
        .prims06 = {
            {{0, 35, 22, 24}, {1548, 1541, 1543}, {0, 0}},
            {{0, 21, 2, 1}, {1540, 1527, 1526}, {0, 0}},
            {{0, 47, 14, 25}, {1270, 1533, 1544}, {0, 0}},
            {{0, 35, 1, 17}, {1548, 1526, 1536}, {0, 0}},
            {{0, 20, 26, 7}, {1539, 1545, 1532}, {0, 0}},
            {{0, 1, 35, 27}, {1526, 1548, 1546}, {0, 0}},
            {{0, 20, 27, 24}, {1539, 1546, 1543}, {0, 0}},
            {{0, 18, 28, 6}, {1537, 1547, 1531}, {0, 0}},
            {{0, 24, 26, 20}, {1543, 1545, 1539}, {0, 0}},
            {{0, 18, 15, 28}, {1537, 1534, 1547}, {0, 0}},
            {{0, 2, 21, 19}, {1527, 1540, 1538}, {0, 0}},
            {{0, 19, 0, 2}, {1538, 1525, 1527}, {0, 0}},
            {{0, 14, 7, 15}, {1533, 1532, 1534}, {0, 0}},
            {{0, 0, 6, 28}, {1525, 1531, 1547}, {0, 0}},
            {{0, 17, 5, 35}, {1536, 1530, 1548}, {0, 0}},
            {{0, 18, 25, 14}, {1537, 1544, 1533}, {0, 0}},
            {{0, 6, 25, 18}, {1531, 1544, 1537}, {0, 0}},
            {{0, 19, 6, 0}, {1538, 1531, 1525}, {0, 0}},
            {{0, 7, 14, 20}, {1532, 1533, 1539}, {0, 0}},
            {{0, 28, 22, 35}, {1547, 1541, 1548}, {0, 0}},
            {{0, 48, 46, 19}, {1272, 1271, 1538}, {0, 0}},
            {{0, 35, 16, 28}, {1548, 1535, 1547}, {0, 0}},
            {{0, 19, 27, 48}, {1538, 1546, 1272}, {0, 0}},
            {{0, 25, 49, 47}, {1544, 1256, 1270}, {0, 0}},
            {{0, 15, 18, 14}, {1534, 1537, 1533}, {0, 0}},
            {{0, 19, 21, 27}, {1538, 1540, 1546}, {0, 0}},
            {{0, 16, 2, 0}, {1535, 1527, 1525}, {0, 0}},
            {{0, 24, 27, 35}, {1543, 1546, 1548}, {0, 0}},
            {{0, 0, 28, 16}, {1525, 1547, 1535}, {0, 0}},
            {{0, 27, 21, 1}, {1546, 1540, 1526}, {0, 0}},
        },
        .prims07 = {
            {{4, 5, 17, 3}, {1528, 1536, 1530, 1529}},
            {{3, 17, 1, 2}, {1527, 1526, 1536, 1528}},
            {{4, 16, 35, 5}, {1530, 1548, 1535, 1529}},
            {{23, 22, 28, 15}, {1534, 1547, 1541, 1542}},
            {{4, 3, 2, 16}, {1535, 1527, 1528, 1529}},
        },
        .prims08 = {
            {{0, 47, 44, 20}, {1270, 1269, 1558}, {1282, 1281, 1587}, {{97, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 49, 25, 6}, {1256, 1609, 1607}, {1285, 1612, 1610}, {{71, 241}, {70, 255}, {83, 255}}, 0x20, 2},
            {{0, 46, 45, 6}, {1271, 1255, 1607}, {1283, 1284, 1610}, {{96, 240}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 48, 27, 20}, {1272, 1563, 1558}, {1286, 1592, 1587}, {{69, 240}, {69, 255}, {84, 255}}, 0x20, 2},
            {{0, 20, 44, 48}, {1558, 1269, 1272}, {1587, 1281, 1286}, {{84, 255}, {84, 240}, {69, 240}}, 0x20, 2},
            {{0, 6, 19, 46}, {1607, 1608, 1271}, {1610, 1611, 1283}, {{83, 255}, {98, 254}, {96, 240}}, 0x20, 2},
            {{0, 6, 45, 49}, {1607, 1255, 1256}, {1610, 1284, 1285}, {{83, 255}, {83, 241}, {71, 241}}, 0x20, 2},
            {{0, 20, 14, 47}, {1558, 1556, 1270}, {1587, 1585, 1282}, {{84, 255}, {97, 255}, {97, 240}}, 0x20, 2},
        },
        .prims09 = {
            {{12, 10, 11, 13}, {1555, 1553, 1552, 1554}, {1584, 1582, 1581, 1583}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{29, 23, 26, 30}, {1565, 1562, 1560, 1564}, {1594, 1591, 1589, 1593}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{31, 22, 23, 29}, {1564, 1560, 1559, 1566}, {1593, 1589, 1588, 1595}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{24, 32, 30, 26}, {1562, 1565, 1567, 1561}, {1591, 1594, 1596, 1590}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{31, 32, 24, 22}, {1559, 1561, 1567, 1566}, {1588, 1590, 1596, 1595}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{8, 33, 32, 31}, {1566, 1567, 1568, 1550}, {1595, 1596, 1597, 1579}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{33, 34, 30, 32}, {1567, 1565, 1569, 1568}, {1596, 1594, 1598, 1597}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{9, 29, 30, 34}, {1569, 1565, 1564, 1551}, {1598, 1594, 1593, 1580}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{8, 31, 29, 9}, {1551, 1564, 1566, 1550}, {1580, 1593, 1595, 1579}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{11, 10, 33, 8}, {1550, 1568, 1552, 1553}, {1579, 1597, 1581, 1582}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{34, 33, 10, 12}, {1554, 1552, 1568, 1569}, {1583, 1581, 1597, 1598}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{13, 9, 34, 12}, {1554, 1569, 1551, 1555}, {1583, 1598, 1580, 1584}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{8, 9, 13, 11}, {1553, 1555, 1551, 1550}, {1582, 1584, 1580, 1579}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{42, 40, 41, 43}, {1577, 1575, 1574, 1576}, {1606, 1604, 1603, 1605}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{36, 37, 26, 23}, {1560, 1562, 1571, 1570}, {1589, 1591, 1600, 1599}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{38, 36, 23, 15}, {1557, 1560, 1570, 1572}, {1586, 1589, 1599, 1601}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{38, 15, 7, 39}, {1573, 1549, 1557, 1572}, {1602, 1578, 1586, 1601}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{37, 39, 7, 26}, {1562, 1549, 1573, 1571}, {1591, 1578, 1602, 1600}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{41, 40, 37, 36}, {1570, 1571, 1574, 1575}, {1599, 1600, 1603, 1604}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{42, 39, 37, 40}, {1574, 1571, 1573, 1576}, {1603, 1600, 1602, 1605}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{43, 38, 39, 42}, {1576, 1573, 1572, 1577}, {1605, 1602, 1601, 1606}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
            {{41, 36, 38, 43}, {1577, 1572, 1570, 1575}, {1606, 1601, 1599, 1604}, {{0, 255}, {0, 255}, {0, 255}, {0, 255}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-12410, 0, 0}, 0},
    },
    /* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 1613, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[10] = 8, [11] = 32},
            .bbox = {
                {-697, -3424, -2699, 0}, {697, 3462, 2062, 0}, {-697, -3424, -2699, 0},
                {697, -3424, -2699, 0}, {-697, -3424, 2062, 0}, {-697, 3462, -2699, 0},
            },
        },
        .vertices = {
            {252, -610, -865, 0}, {-252, -610, -865, 0}, {252, 729, 624, 0}, {252, -610, 624, 0},
            {-252, -610, 624, 0}, {-252, 729, 624, 0}, {697, -3425, 624, 0}, {697, 3207, 2063, 0},
            {697, -3425, 2063, 0}, {-697, 3207, 2063, 0}, {-697, -3425, 2063, 0},
            {-697, -3425, 624, 0}, {479, 729, 624, 0}, {479, 2555, 624, 0}, {-479, 2555, 624, 0},
            {-479, 729, 624, 0}, {479, 3222, -2700, 0}, {479, 1397, -2700, 0},
            {-479, 1397, -2700, 0}, {-479, 3222, -2700, 0}, {-697, 3426, 984, 0},
            {697, 3426, 984, 0}, {697, 3212, 1089, 0}, {-697, 3212, 1089, 0}, {-697, 3066, 624, 0},
            {697, 3066, 624, 0}, {-252, 375, -865, 0}, {252, 375, -865, 0}, {-252, 922, -363, 0},
            {252, 922, -363, 0}, {697, 3462, 804, 0}, {-697, 3462, 804, 0}, {-697, 733, 624, 0},
            {697, 733, 624, 0}, {252, -448, -562, 0}, {-252, -448, -562, 0}, {252, -448, 320, 0},
            {-252, -448, 320, 0},
        },
        .prims10 = {
            {{0, 36, 3, 2}, {127, 127, 127, 0}, {{148, 41}, {146, 43}, {146, 26}}, 0x00, 6},
            {{0, 12, 2, 3}, {127, 127, 127, 0}, {{155, 57}, {154, 57}, {154, 59}}, 0x00, 6},
            {{0, 10, 11, 32}, {127, 127, 127, 0}, {{135, 62}, {145, 62}, {146, 26}}, 0x00, 6},
            {{0, 4, 5, 15}, {127, 127, 127, 0}, {{152, 59}, {152, 57}, {151, 57}}, 0x00, 6},
            {{0, 33, 6, 8}, {127, 127, 127, 0}, {{146, 26}, {145, 62}, {135, 62}}, 0x00, 6},
            {{0, 8, 7, 33}, {127, 127, 127, 0}, {{135, 62}, {136, 5}, {146, 26}}, 0x00, 6},
            {{0, 32, 9, 10}, {127, 127, 127, 0}, {{146, 26}, {136, 5}, {135, 62}}, 0x00, 6},
            {{0, 5, 4, 37}, {127, 127, 127, 0}, {{146, 26}, {146, 43}, {148, 41}}, 0x00, 6},
        },
        .prims11 = {
            {{1, 0, 27, 26}, {127, 127, 127, 0}, {{154, 56}, {152, 56}, {152, 54}, {154, 54}}, 0x00, 6, {0, 0}},
            {{1, 26, 28, 35}, {127, 127, 127, 0}, {{154, 41}, {153, 24}, {157, 29}, {157, 43}}, 0x00, 6, {0, 0}},
            {{0, 1, 35, 34}, {127, 127, 127, 0}, {{139, 38}, {137, 38}, {137, 40}, {139, 40}}, 0x00, 6, {0, 0}},
            {{21, 30, 25, 22}, {127, 127, 127, 0}, {{142, 5}, {146, 6}, {144, 3}, {143, 3}}, 0x00, 6, {0, 0}},
            {{9, 7, 8, 10}, {127, 127, 127, 0}, {{160, 44}, {176, 44}, {176, 29}, {160, 29}}, 0x00, 6, {0, 0}},
            {{8, 6, 11, 10}, {127, 127, 127, 0}, {{176, 46}, {176, 64}, {160, 64}, {160, 46}}, 0x00, 6, {0, 0}},
            {{7, 9, 23, 22}, {127, 127, 127, 0}, {{141, 30}, {135, 30}, {135, 25}, {141, 25}}, 0x00, 6, {0, 0}},
            {{18, 17, 16, 19}, {127, 127, 127, 0}, {{155, 57}, {151, 57}, {151, 54}, {155, 54}}, 0x00, 6, {0, 0}},
            {{16, 17, 12, 13}, {127, 127, 127, 0}, {{146, 9}, {146, 26}, {176, 17}, {176, 1}}, 0x00, 6, {0, 0}},
            {{19, 16, 13, 14}, {127, 127, 127, 0}, {{150, 47}, {156, 47}, {156, 62}, {150, 62}}, 0x00, 6, {0, 0}},
            {{19, 14, 15, 18}, {127, 127, 127, 0}, {{176, 17}, {146, 26}, {146, 9}, {176, 1}}, 0x00, 6, {0, 0}},
            {{2, 12, 17, 29}, {127, 127, 127, 0}, {{139, 37}, {140, 49}, {140, 32}, {139, 32}}, 0x00, 6, {0, 0}},
            {{30, 31, 24, 25}, {127, 127, 127, 0}, {{156, 53}, {150, 53}, {150, 52}, {156, 53}}, 0x00, 6, {0, 0}},
            {{31, 30, 21, 20}, {127, 127, 127, 0}, {{135, 31}, {141, 31}, {141, 31}, {135, 31}}, 0x00, 6, {0, 0}},
            {{20, 21, 22, 23}, {127, 127, 127, 0}, {{135, 30}, {141, 30}, {141, 31}, {135, 31}}, 0x00, 6, {0, 0}},
            {{29, 28, 26, 27}, {127, 127, 127, 0}, {{152, 56}, {154, 56}, {154, 57}, {152, 57}}, 0x00, 6, {0, 0}},
            {{5, 28, 18, 15}, {127, 127, 127, 0}, {{136, 32}, {136, 49}, {137, 37}, {137, 32}}, 0x00, 6, {0, 0}},
            {{29, 17, 18, 28}, {127, 127, 127, 0}, {{137, 37}, {136, 49}, {140, 49}, {139, 37}}, 0x00, 6, {0, 0}},
            {{4, 11, 6, 3}, {127, 127, 127, 0}, {{154, 59}, {155, 63}, {150, 63}, {152, 59}}, 0x00, 6, {0, 0}},
            {{12, 3, 6, 33}, {127, 127, 127, 0}, {{156, 57}, {155, 63}, {154, 59}, {155, 57}}, 0x00, 6, {0, 0}},
            {{15, 32, 11, 4}, {127, 127, 127, 0}, {{152, 59}, {150, 63}, {150, 56}, {151, 57}}, 0x00, 6, {0, 0}},
            {{13, 25, 24, 14}, {127, 127, 127, 0}, {{151, 54}, {150, 53}, {156, 53}, {155, 54}}, 0x00, 6, {0, 0}},
            {{15, 14, 24, 32}, {127, 127, 127, 0}, {{150, 56}, {150, 53}, {151, 54}, {151, 57}}, 0x00, 6, {0, 0}},
            {{12, 33, 25, 13}, {127, 127, 127, 0}, {{155, 54}, {156, 53}, {156, 57}, {155, 57}}, 0x00, 6, {0, 0}},
            {{20, 23, 24, 31}, {127, 127, 127, 0}, {{144, 3}, {146, 6}, {142, 5}, {143, 3}}, 0x00, 6, {0, 0}},
            {{22, 25, 33, 7}, {127, 127, 127, 0}, {{136, 5}, {146, 26}, {146, 6}, {142, 5}}, 0x00, 6, {0, 0}},
            {{23, 9, 32, 24}, {127, 127, 127, 0}, {{146, 6}, {146, 26}, {136, 5}, {142, 5}}, 0x00, 6, {0, 0}},
            {{4, 3, 36, 37}, {127, 127, 127, 0}, {{137, 34}, {139, 34}, {139, 32}, {137, 32}}, 0x00, 6, {0, 0}},
            {{37, 36, 34, 35}, {127, 127, 127, 0}, {{137, 38}, {139, 38}, {139, 34}, {137, 34}}, 0x00, 6, {0, 0}},
            {{0, 34, 29, 27}, {127, 127, 127, 0}, {{157, 29}, {153, 24}, {154, 41}, {157, 43}}, 0x00, 6, {0, 0}},
            {{37, 35, 28, 5}, {127, 127, 127, 0}, {{146, 26}, {153, 24}, {154, 41}, {148, 41}}, 0x00, 6, {0, 0}},
            {{36, 2, 29, 34}, {127, 127, 127, 0}, {{154, 41}, {153, 24}, {146, 26}, {148, 41}}, 0x00, 6, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-11538, -5338, -1320}, 0},
    },
    /* node 27: type 1, parent 26, next sibling -1, first child 28, next root -1 */
    .node27 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 1613, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[10] = 8, [11] = 32},
            .bbox = {
                {-697, -3424, -2062, 0}, {697, 3462, 2699, 0}, {-697, -3424, -2062, 0},
                {697, -3424, -2062, 0}, {-697, -3424, 2699, 0}, {-697, 3462, -2062, 0},
            },
        },
        .vertices = {
            {252, -610, 865, 0}, {-252, -610, 865, 0}, {252, 729, -624, 0}, {252, -610, -624, 0},
            {-252, -610, -624, 0}, {-252, 729, -624, 0}, {697, -3425, -624, 0},
            {697, 3207, -2063, 0}, {697, -3425, -2063, 0}, {-697, 3207, -2063, 0},
            {-697, -3425, -2063, 0}, {-697, -3425, -624, 0}, {479, 729, -624, 0},
            {479, 2555, -624, 0}, {-479, 2555, -624, 0}, {-479, 729, -624, 0}, {479, 3222, 2700, 0},
            {479, 1397, 2700, 0}, {-479, 1397, 2700, 0}, {-479, 3222, 2700, 0},
            {-697, 3426, -984, 0}, {697, 3426, -984, 0}, {697, 3212, -1089, 0},
            {-697, 3212, -1089, 0}, {-697, 3066, -624, 0}, {697, 3066, -624, 0},
            {-252, 375, 865, 0}, {252, 375, 865, 0}, {-252, 922, 363, 0}, {252, 922, 363, 0},
            {697, 3462, -804, 0}, {-697, 3462, -804, 0}, {-697, 733, -624, 0}, {697, 733, -624, 0},
            {252, -448, 562, 0}, {-252, -448, 562, 0}, {252, -448, -320, 0}, {-252, -448, -320, 0},
        },
        .prims10 = {
            {{0, 2, 3, 36}, {127, 127, 127, 0}, {{146, 26}, {146, 43}, {148, 41}}, 0x00, 6},
            {{0, 3, 2, 12}, {127, 127, 127, 0}, {{154, 59}, {154, 57}, {155, 57}}, 0x00, 6},
            {{0, 32, 11, 10}, {127, 127, 127, 0}, {{146, 26}, {145, 62}, {135, 62}}, 0x00, 6},
            {{0, 15, 5, 4}, {127, 127, 127, 0}, {{151, 57}, {152, 57}, {152, 59}}, 0x00, 6},
            {{0, 8, 6, 33}, {127, 127, 127, 0}, {{135, 62}, {145, 62}, {146, 26}}, 0x00, 6},
            {{0, 33, 7, 8}, {127, 127, 127, 0}, {{146, 26}, {136, 5}, {135, 62}}, 0x00, 6},
            {{0, 10, 9, 32}, {127, 127, 127, 0}, {{135, 62}, {136, 5}, {146, 26}}, 0x00, 6},
            {{0, 37, 4, 5}, {127, 127, 127, 0}, {{148, 41}, {146, 43}, {146, 26}}, 0x00, 6},
        },
        .prims11 = {
            {{0, 1, 26, 27}, {127, 127, 127, 0}, {{152, 56}, {154, 56}, {154, 54}, {152, 54}}, 0x00, 6, {0, 0}},
            {{1, 35, 28, 26}, {127, 127, 127, 0}, {{157, 29}, {153, 24}, {154, 41}, {157, 43}}, 0x00, 6, {0, 0}},
            {{1, 0, 34, 35}, {127, 127, 127, 0}, {{137, 38}, {139, 38}, {139, 40}, {137, 40}}, 0x00, 6, {0, 0}},
            {{21, 22, 25, 30}, {127, 127, 127, 0}, {{144, 3}, {146, 6}, {142, 5}, {143, 3}}, 0x00, 6, {0, 0}},
            {{7, 9, 10, 8}, {127, 127, 127, 0}, {{176, 44}, {160, 44}, {160, 29}, {176, 29}}, 0x00, 6, {0, 0}},
            {{6, 8, 10, 11}, {127, 127, 127, 0}, {{176, 64}, {176, 46}, {160, 46}, {160, 64}}, 0x00, 6, {0, 0}},
            {{9, 7, 22, 23}, {127, 127, 127, 0}, {{135, 30}, {141, 30}, {141, 25}, {135, 25}}, 0x00, 6, {0, 0}},
            {{17, 18, 19, 16}, {127, 127, 127, 0}, {{151, 57}, {155, 57}, {155, 54}, {151, 54}}, 0x00, 6, {0, 0}},
            {{16, 13, 12, 17}, {127, 127, 127, 0}, {{176, 17}, {146, 26}, {146, 9}, {176, 1}}, 0x00, 6, {0, 0}},
            {{16, 19, 14, 13}, {127, 127, 127, 0}, {{156, 47}, {150, 47}, {150, 62}, {156, 62}}, 0x00, 6, {0, 0}},
            {{19, 18, 15, 14}, {127, 127, 127, 0}, {{146, 9}, {146, 26}, {176, 17}, {176, 1}}, 0x00, 6, {0, 0}},
            {{2, 29, 17, 12}, {127, 127, 127, 0}, {{140, 32}, {140, 49}, {139, 37}, {139, 32}}, 0x00, 6, {0, 0}},
            {{31, 30, 25, 24}, {127, 127, 127, 0}, {{150, 53}, {156, 53}, {156, 53}, {150, 52}}, 0x00, 6, {0, 0}},
            {{30, 31, 20, 21}, {127, 127, 127, 0}, {{141, 31}, {135, 31}, {135, 31}, {141, 31}}, 0x00, 6, {0, 0}},
            {{21, 20, 23, 22}, {127, 127, 127, 0}, {{141, 30}, {135, 30}, {135, 31}, {141, 31}}, 0x00, 6, {0, 0}},
            {{28, 29, 27, 26}, {127, 127, 127, 0}, {{154, 56}, {152, 56}, {152, 57}, {154, 57}}, 0x00, 6, {0, 0}},
            {{5, 15, 18, 28}, {127, 127, 127, 0}, {{137, 37}, {136, 49}, {136, 32}, {137, 32}}, 0x00, 6, {0, 0}},
            {{28, 18, 17, 29}, {127, 127, 127, 0}, {{139, 37}, {140, 49}, {136, 49}, {137, 37}}, 0x00, 6, {0, 0}},
            {{3, 6, 11, 4}, {127, 127, 127, 0}, {{152, 59}, {150, 63}, {155, 63}, {154, 59}}, 0x00, 6, {0, 0}},
            {{12, 33, 6, 3}, {127, 127, 127, 0}, {{154, 59}, {155, 63}, {156, 57}, {155, 57}}, 0x00, 6, {0, 0}},
            {{15, 4, 11, 32}, {127, 127, 127, 0}, {{150, 56}, {150, 63}, {152, 59}, {151, 57}}, 0x00, 6, {0, 0}},
            {{14, 24, 25, 13}, {127, 127, 127, 0}, {{155, 54}, {156, 53}, {150, 53}, {151, 54}}, 0x00, 6, {0, 0}},
            {{15, 32, 24, 14}, {127, 127, 127, 0}, {{151, 54}, {150, 53}, {150, 56}, {151, 57}}, 0x00, 6, {0, 0}},
            {{12, 13, 25, 33}, {127, 127, 127, 0}, {{156, 57}, {156, 53}, {155, 54}, {155, 57}}, 0x00, 6, {0, 0}},
            {{20, 31, 24, 23}, {127, 127, 127, 0}, {{142, 5}, {146, 6}, {144, 3}, {143, 3}}, 0x00, 6, {0, 0}},
            {{22, 7, 33, 25}, {127, 127, 127, 0}, {{146, 6}, {146, 26}, {136, 5}, {142, 5}}, 0x00, 6, {0, 0}},
            {{23, 24, 32, 9}, {127, 127, 127, 0}, {{136, 5}, {146, 26}, {146, 6}, {142, 5}}, 0x00, 6, {0, 0}},
            {{3, 4, 37, 36}, {127, 127, 127, 0}, {{139, 34}, {137, 34}, {137, 32}, {139, 32}}, 0x00, 6, {0, 0}},
            {{36, 37, 35, 34}, {127, 127, 127, 0}, {{139, 38}, {137, 38}, {137, 34}, {139, 34}}, 0x00, 6, {0, 0}},
            {{0, 27, 29, 34}, {127, 127, 127, 0}, {{154, 41}, {153, 24}, {157, 29}, {157, 43}}, 0x00, 6, {0, 0}},
            {{37, 5, 28, 35}, {127, 127, 127, 0}, {{154, 41}, {153, 24}, {146, 26}, {148, 41}}, 0x00, 6, {0, 0}},
            {{36, 34, 29, 2}, {127, 127, 127, 0}, {{146, 26}, {153, 24}, {154, 41}, {148, 41}}, 0x00, 6, {0, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-10666, 0, 0}, 0},
    },
    /* node 28: type 1, parent 27, next sibling -1, first child -1, next root -1 */
    .node28 = {
        .header = {
            .type = 1,
            .vertex_count = 17, .normal_base = 1613, .group_count_a = 0, .group_count_b = 2, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 2, [7] = 14},
            .bbox = {
                {-379, -1540, -2779, 0}, {1292, 2492, 3020, 0}, {-379, -1540, -2779, 0},
                {1292, -1540, -2779, 0}, {-379, -1540, 3020, 0}, {-379, 2492, -2779, 0},
            },
        },
        .vertices = {
            {319, 2270, 3020, 0}, {319, 2492, -2340, 0}, {1185, 1373, 3020, 0},
            {1292, 1484, -2340, 0}, {1185, -421, 3020, 0}, {1292, -532, -2340, 0},
            {319, -1318, 3020, 0}, {319, -1540, -2340, 0}, {-302, -658, 3020, 0},
            {-379, -798, -2340, 0}, {-302, 1610, 3020, 0}, {-379, 1750, -2340, 0},
            {-65, 476, 3020, 0}, {-112, 476, -2340, 0}, {1292, 1484, -2780, 0},
            {1292, -532, -2780, 0}, {-112, 476, -2780, 0},
        },
        .group0 = { {{76, 76, 76, 3}, 2}, {
            {0, 0, 7373, 0}, {0, 0, -7373, 0},
        } },
        .group1 = { {{76, 76, 76, 3}, 13}, {
            {-45, 7366, 305, 0}, {6834, 2760, 193, 0}, {6127, 4099, 137, 0}, {6834, -2760, 193, 0},
            {6127, -4099, 137, 0}, {-45, -7366, 305, 0}, {-7096, -1997, 154, 0},
            {-7096, 1997, 154, 0}, {-7373, 0, 65, 0}, {-7373, 0, 41, 0}, {3366, 6560, 0, 0},
            {3366, -6560, 0, 0}, {-7373, 0, 0, 0},
        } },
        .prims06 = {
            {{0, 12, 2, 4}, {1613, 1613, 1613}, {0, 0}},
            {{0, 16, 15, 14}, {1614, 1614, 1614}, {0, 0}},
        },
        .prims07 = {
            {{10, 0, 2, 12}, {1613, 1613, 1613, 1613}},
            {{2, 0, 1, 3}, {1617, 1615, 1615, 1616}},
            {{11, 13, 3, 1}, {1614, 1614, 1614, 1614}},
            {{2, 3, 5, 4}, {1618, 1619, 1617, 1616}},
            {{8, 12, 4, 6}, {1613, 1613, 1613, 1613}},
            {{4, 5, 7, 6}, {1620, 1620, 1619, 1618}},
            {{9, 7, 5, 13}, {1614, 1614, 1614, 1614}},
            {{8, 6, 7, 9}, {1621, 1620, 1620, 1621}},
            {{12, 8, 9, 13}, {1624, 1621, 1621, 1623}},
            {{12, 13, 11, 10}, {1622, 1622, 1624, 1623}},
            {{10, 11, 1, 0}, {1615, 1615, 1622, 1622}},
            {{3, 13, 16, 14}, {1625, 1627, 1624, 1617}},
            {{14, 15, 5, 3}, {1617, 1619, 1626, 1625}},
            {{5, 15, 16, 13}, {1624, 1627, 1626, 1619}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 29: type 4, parent -1, next sibling -1, first child 30, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 11, .tri_count = 6, .quad_count = 6,
            .bbox = {{-4336, -2232, -2539, 0}, {4336, 4715, 3610, 0}, {-4336, -2232, -2539, 0}, {4336, -2232, -2539, 0}, {-4336, -2232, 3610, 0}, {-4336, 4715, -2539, 0}} },
        .vertices = {
            {-3356, 3339, -1457, 0}, {-3356, 3339, 3610, 0}, {3356, 3339, -1457, 0},
            {3356, 3339, 3610, 0}, {-4337, -56, -2539, 0}, {-4337, -56, 3511, 0},
            {4337, -56, -2539, 0}, {4337, -56, 3511, 0}, {0, -2233, 2892, 0}, {0, -2233, -1610, 0},
            {0, 4715, 1076, 0},
        },
        .tris = {
            {{0, 4, 9, 6}, {127, 127, 127, 0}}, {{0, 7, 8, 5}, {127, 127, 127, 0}},
            {{0, 10, 3, 1}, {127, 127, 127, 0}}, {{0, 10, 0, 2}, {127, 127, 127, 0}},
            {{0, 2, 3, 10}, {127, 127, 127, 0}}, {{0, 1, 0, 10}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 0, 4, 6}, {127, 127, 127, 0}}, {{1, 3, 7, 5}, {127, 127, 127, 0}},
            {{8, 7, 6, 9}, {127, 127, 127, 0}}, {{9, 4, 5, 8}, {127, 127, 127, 0}},
            {{2, 6, 7, 3}, {127, 127, 127, 0}}, {{1, 5, 4, 0}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 31470, -422}, 0},
    },
    /* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-3839, -3045, -2279, 0}, {3839, 2718, 3543, 0}, {-3839, -3045, -2279, 0}, {3839, -3045, -2279, 0}, {-3839, -3045, 3543, 0}, {-3839, 2718, -2279, 0}} },
        .vertices = {
            {-3356, -1632, -1837, 0}, {-3356, -1632, 3230, 0}, {3356, -1632, -1837, 0},
            {3356, -1632, 3230, 0}, {-3839, 1421, -2280, 0}, {-3839, 1421, 3543, 0},
            {3839, 1421, 3543, 0}, {3839, 1421, -2280, 0}, {0, 2718, 632, 0}, {0, -3046, 697, 0},
        },
        .tris = {
            {{0, 8, 7, 6}, {127, 127, 127, 0}}, {{0, 9, 2, 0}, {127, 127, 127, 0}},
            {{0, 9, 1, 3}, {127, 127, 127, 0}}, {{0, 8, 5, 4}, {127, 127, 127, 0}},
            {{0, 4, 7, 8}, {127, 127, 127, 0}}, {{0, 6, 5, 8}, {127, 127, 127, 0}},
            {{0, 0, 1, 9}, {127, 127, 127, 0}}, {{0, 3, 2, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 2, 7, 4}, {127, 127, 127, 0}}, {{0, 4, 5, 1}, {127, 127, 127, 0}},
            {{2, 3, 6, 7}, {127, 127, 127, 0}}, {{3, 1, 5, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4971, 380}, 0},
    },
    /* node 31: type 4, parent 29, next sibling 32, first child 34, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1886, -11317, -2735, 0}, {2603, 1330, 3315, 0}, {-1886, -11317, -2735, 0}, {2603, -11317, -2735, 0}, {-1886, -11317, 3315, 0}, {-1886, 1330, -2735, 0}} },
        .vertices = {
            {2365, 951, 3315, 0}, {-1103, 1330, 47, 0}, {2603, -11317, -2388, 0},
            {2365, 951, -2735, 0}, {-1284, -11317, -2388, 0}, {-1887, -1226, -1806, 0},
            {-1284, -11317, 2200, 0}, {-1887, -1226, 2696, 0}, {2603, -11317, 2200, 0},
        },
        .tris = {
            {{0, 1, 5, 3}, {127, 127, 127, 0}}, {{0, 1, 3, 0}, {127, 127, 127, 0}},
            {{0, 1, 7, 5}, {127, 127, 127, 0}}, {{0, 1, 0, 7}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 8, 0, 3}, {127, 127, 127, 0}}, {{4, 2, 3, 5}, {127, 127, 127, 0}},
            {{5, 7, 6, 4}, {127, 127, 127, 0}}, {{6, 7, 0, 8}, {127, 127, 127, 0}},
            {{4, 6, 8, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1887, -1007, 196}, 0},
    },
    /* node 32: type 4, parent 29, next sibling -1, first child 33, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1892, -11317, -3315, 0}, {2552, 1329, 2734, 0}, {-1892, -11317, -3315, 0}, {2552, -11317, -3315, 0}, {-1892, -11317, 2734, 0}, {-1892, 1329, -3315, 0}} },
        .vertices = {
            {2322, 950, -3316, 0}, {-1109, 1329, -47, 0}, {2552, -11318, 2388, 0},
            {2322, 950, 2735, 0}, {-1335, -11318, 2388, 0}, {-1893, -1227, 1806, 0},
            {-1335, -11318, -2200, 0}, {-1893, -1227, -2697, 0}, {2552, -11318, -2200, 0},
        },
        .tris = {
            {{0, 3, 5, 1}, {127, 127, 127, 0}}, {{0, 0, 3, 1}, {127, 127, 127, 0}},
            {{0, 5, 7, 1}, {127, 127, 127, 0}}, {{0, 7, 0, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 3, 0, 8}, {127, 127, 127, 0}}, {{4, 5, 3, 2}, {127, 127, 127, 0}},
            {{5, 4, 6, 7}, {127, 127, 127, 0}}, {{6, 8, 0, 7}, {127, 127, 127, 0}},
            {{4, 2, 8, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1893, -1006, 196}, 0},
    },
    /* node 33: type 4, parent 32, next sibling -1, first child -1, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 2, .quad_count = 11,
            .bbox = {{-2851, -19619, -8854, 0}, {3600, 1269, 4180, 0}, {-2851, -19619, -8854, 0}, {3600, -19619, -8854, 0}, {-2851, -19619, 4180, 0}, {-2851, 1269, -8854, 0}} },
        .vertices = {
            {-2610, -19620, 4181, 0}, {2023, 1269, -2483, 0}, {3601, -14973, -3545, 0},
            {-1863, 1269, -2483, 0}, {-2852, -14973, -3545, 0}, {-1863, 1269, 2105, 0},
            {2023, 1269, 2105, 0}, {-2610, -19620, -3545, 0}, {3538, -19620, -3545, 0},
            {2128, -15878, -7584, 0}, {2536, -19620, -8854, 0}, {-1608, -19620, -8854, 0},
            {-1200, -15878, -7584, 0}, {3538, -19620, 4181, 0},
        },
        .tris = {
            {{0, 4, 0, 7}, {127, 127, 127, 0}}, {{0, 2, 8, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 10, 8, 2}, {127, 127, 127, 0}}, {{3, 4, 2, 1}, {127, 127, 127, 0}},
            {{1, 2, 13, 6}, {127, 127, 127, 0}}, {{12, 11, 10, 9}, {127, 127, 127, 0}},
            {{3, 5, 0, 4}, {127, 127, 127, 0}}, {{12, 4, 7, 11}, {127, 127, 127, 0}},
            {{11, 7, 8, 10}, {127, 127, 127, 0}}, {{6, 13, 0, 5}, {127, 127, 127, 0}},
            {{13, 8, 7, 0}, {127, 127, 127, 0}}, {{9, 2, 4, 12}, {127, 127, 127, 0}},
            {{5, 3, 1, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {497, -10865, 283}, 0},
    },
    /* node 34: type 4, parent 31, next sibling -1, first child -1, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 2, .quad_count = 11,
            .bbox = {{-2850, -19616, -4180, 0}, {3602, 1272, 8854, 0}, {-2850, -19616, -4180, 0}, {3602, -19616, -4180, 0}, {-2850, -19616, 8854, 0}, {-2850, 1272, -4180, 0}} },
        .vertices = {
            {-2609, -19617, -4180, 0}, {2025, 1272, 2483, 0}, {3602, -14970, 3545, 0},
            {-1862, 1272, 2483, 0}, {-2850, -14970, 3545, 0}, {-1862, 1272, -2104, 0},
            {2025, 1272, -2104, 0}, {-2609, -19617, 3545, 0}, {3540, -19617, 3545, 0},
            {2130, -15875, 7585, 0}, {2537, -19617, 8855, 0}, {-1606, -19617, 8855, 0},
            {-1199, -15875, 7585, 0}, {3540, -19617, -4180, 0},
        },
        .tris = {
            {{0, 7, 0, 4}, {127, 127, 127, 0}}, {{0, 13, 8, 2}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 2, 8, 10}, {127, 127, 127, 0}}, {{3, 1, 2, 4}, {127, 127, 127, 0}},
            {{1, 6, 13, 2}, {127, 127, 127, 0}}, {{9, 10, 11, 12}, {127, 127, 127, 0}},
            {{3, 4, 0, 5}, {127, 127, 127, 0}}, {{12, 11, 7, 4}, {127, 127, 127, 0}},
            {{10, 8, 7, 11}, {127, 127, 127, 0}}, {{6, 5, 0, 13}, {127, 127, 127, 0}},
            {{13, 0, 7, 8}, {127, 127, 127, 0}}, {{12, 4, 2, 9}, {127, 127, 127, 0}},
            {{5, 6, 1, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {501, -10867, -283}, 0},
    },
    /* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-4644, -2616, -2972, 0}, {4644, 7473, 4109, 0}, {-4644, -2616, -2972, 0}, {4644, -2616, -2972, 0}, {-4644, -2616, 4109, 0}, {-4644, 7473, -2972, 0}} },
        .vertices = {
            {-4463, 5375, -2074, 0}, {-4463, 5375, 3095, 0}, {4463, 5375, -2074, 0},
            {4463, 5375, 3095, 0}, {-4644, 1492, 4109, 0}, {-4644, 1492, -2973, 0},
            {4644, 1492, -2973, 0}, {4644, 1492, 4109, 0}, {0, 7473, -331, 0},
            {-3839, -1238, -2235, 0}, {-3839, -1238, 3588, 0}, {3839, -1238, 3588, 0},
            {3839, -1238, -2235, 0}, {0, -2617, 677, 0},
        },
        .tris = {
            {{0, 0, 2, 8}, {127, 127, 127, 0}}, {{0, 8, 2, 3}, {127, 127, 127, 0}},
            {{0, 8, 1, 0}, {127, 127, 127, 0}}, {{0, 3, 1, 8}, {127, 127, 127, 0}},
            {{0, 13, 12, 9}, {127, 127, 127, 0}}, {{0, 13, 10, 11}, {127, 127, 127, 0}},
            {{0, 9, 10, 13}, {127, 127, 127, 0}}, {{0, 11, 12, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 1, 4, 5}, {127, 127, 127, 0}}, {{1, 3, 7, 4}, {127, 127, 127, 0}},
            {{3, 2, 6, 7}, {127, 127, 127, 0}}, {{2, 0, 5, 6}, {127, 127, 127, 0}},
            {{12, 6, 5, 9}, {127, 127, 127, 0}}, {{10, 9, 5, 4}, {127, 127, 127, 0}},
            {{11, 7, 6, 12}, {127, 127, 127, 0}}, {{10, 4, 7, 11}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2658, -45}, 0},
    },
    /* node 36: type 4, parent 35, next sibling 37, first child 42, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1236, -8744, -1978, 0}, {2216, 1310, 1978, 0}, {-1479, -8744, -193, 0}, {489, -8744, -1978, 0}, {489, -8744, 1978, 0}, {-1479, 1310, -193, 0}} },
        .vertices = {
            {490, 18, -1979, 0}, {490, 1310, 0, 0}, {-864, -8745, 0, 0}, {-1237, 18, 0, 0},
            {490, -8745, 1650, 0}, {490, 18, 1979, 0}, {1843, -8745, 0, 0}, {2216, 18, 0, 0},
            {490, -8745, -1650, 0},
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
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-5332, 5146, 4}, 0},
    },
    /* node 37: type 4, parent 35, next sibling 38, first child 40, next root -1 */
    .node37 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1228, -8744, -1978, 0}, {2224, 1310, 1978, 0}, {-1471, -8744, 193, 0}, {497, -8744, -1978, 0}, {497, -8744, 1978, 0}, {-1471, 1310, 193, 0}} },
        .vertices = {
            {498, 19, 1979, 0}, {498, 1310, 0, 0}, {-856, -8744, 0, 0}, {-1229, 19, 0, 0},
            {498, -8744, -1650, 0}, {498, 19, -1979, 0}, {1851, -8744, 0, 0}, {2224, 19, 0, 0},
            {498, -8744, 1650, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5324, 5146, 4}, 0},
    },
    /* node 38: type 4, parent 35, next sibling -1, first child 39, next root -1 */
    .node38 = {
        .header = { .type = 4, .vertex_count = 24, .tri_count = 26, .quad_count = 9,
            .bbox = {{-3439, -1751, -2851, 0}, {3439, 9855, 4379, 0}, {-4514, -1751, 2972, 0}, {-1001, -1751, -4006, 0}, {1024, -1751, 5760, 0}, {-4514, 9855, 2972, 0}} },
        .vertices = {
            {-1909, 1655, 1286, 0}, {-2445, 8414, 478, 0}, {1909, 1655, 1286, 0},
            {2445, 8414, 478, 0}, {0, 9855, 707, 0}, {0, 785, 2195, 0}, {-3440, 5412, 836, 0},
            {3440, 5412, 836, 0}, {0, 8414, -1975, 0}, {0, 1020, 3901, 0}, {1223, 8414, 3469, 0},
            {1720, 5172, 4379, 0}, {-1223, 8414, 3469, 0}, {-1720, 5172, 4379, 0},
            {-1077, 2356, -1204, 0}, {-1293, 5659, -2852, 0}, {1293, 5659, -2852, 0},
            {1077, 2356, -1204, 0}, {-985, -354, -1509, 0}, {985, -354, -1509, 0},
            {0, -1090, 1814, 0}, {1970, -672, 312, 0}, {-1970, -672, 312, 0}, {0, -1751, -304, 0},
        },
        .tris = {
            {{0, 16, 3, 8}, {127, 127, 127, 0}}, {{0, 16, 7, 3}, {127, 127, 127, 0}},
            {{0, 10, 12, 4}, {127, 127, 127, 0}}, {{0, 17, 2, 7}, {127, 127, 127, 0}},
            {{0, 4, 1, 8}, {127, 127, 127, 0}}, {{0, 12, 1, 4}, {127, 127, 127, 0}},
            {{0, 1, 6, 15}, {127, 127, 127, 0}}, {{0, 0, 9, 5}, {127, 127, 127, 0}},
            {{0, 5, 9, 2}, {127, 127, 127, 0}}, {{0, 8, 3, 4}, {127, 127, 127, 0}},
            {{0, 11, 7, 2}, {127, 127, 127, 0}}, {{0, 6, 0, 14}, {127, 127, 127, 0}},
            {{0, 0, 6, 13}, {127, 127, 127, 0}}, {{0, 9, 13, 11}, {127, 127, 127, 0}},
            {{0, 4, 3, 10}, {127, 127, 127, 0}}, {{0, 13, 9, 0}, {127, 127, 127, 0}},
            {{0, 2, 9, 11}, {127, 127, 127, 0}}, {{0, 8, 15, 16}, {127, 127, 127, 0}},
            {{0, 8, 1, 15}, {127, 127, 127, 0}}, {{0, 15, 6, 14}, {127, 127, 127, 0}},
            {{0, 17, 7, 16}, {127, 127, 127, 0}}, {{0, 23, 22, 20}, {127, 127, 127, 0}},
            {{0, 23, 21, 19}, {127, 127, 127, 0}}, {{0, 20, 21, 23}, {127, 127, 127, 0}},
            {{0, 18, 22, 23}, {127, 127, 127, 0}}, {{0, 19, 18, 23}, {127, 127, 127, 0}},
        },
        .quads = {
            {{1, 12, 13, 6}, {127, 127, 127, 0}}, {{12, 10, 11, 13}, {127, 127, 127, 0}},
            {{14, 17, 16, 15}, {127, 127, 127, 0}}, {{3, 7, 11, 10}, {127, 127, 127, 0}},
            {{18, 19, 17, 14}, {127, 127, 127, 0}}, {{5, 2, 21, 20}, {127, 127, 127, 0}},
            {{5, 20, 22, 0}, {127, 127, 127, 0}}, {{21, 2, 17, 19}, {127, 127, 127, 0}},
            {{22, 18, 14, 0}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 6988, 336}, 0},
    },
    /* node 39: type 4, parent 38, next sibling -1, first child -1, next root -1 */
    .node39 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-4031, -9472, -4476, 0}, {4031, 546, 3392, 0}, {-4467, -9472, -1075, 0}, {0, -9472, -5542, 0}, {0, -9472, 3392, 0}, {-4467, 546, -1075, 0}} },
        .vertices = {
            {0, 547, 1970, 0}, {0, -9472, -1712, 0}, {4032, -7859, -1511, 0}, {0, -7177, -4476, 0},
            {-4032, -7859, -1511, 0}, {0, -8541, 1114, 0}, {0, -1077, 3392, 0},
            {2287, -688, 1031, 0}, {0, -299, -1009, 0}, {-2287, -688, 1031, 0},
        },
        .tris = {
            {{0, 1, 4, 5}, {127, 127, 127, 0}}, {{0, 0, 8, 7}, {127, 127, 127, 0}},
            {{0, 0, 7, 6}, {127, 127, 127, 0}}, {{0, 1, 5, 2}, {127, 127, 127, 0}},
            {{0, 0, 9, 8}, {127, 127, 127, 0}}, {{0, 0, 6, 9}, {127, 127, 127, 0}},
            {{0, 1, 2, 3}, {127, 127, 127, 0}}, {{0, 1, 3, 4}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 6, 5, 4}, {127, 127, 127, 0}}, {{8, 9, 4, 3}, {127, 127, 127, 0}},
            {{8, 3, 2, 7}, {127, 127, 127, 0}}, {{7, 2, 5, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 9457, -4161}, 0},
    },
    /* node 40: type 4, parent 37, next sibling -1, first child 41, next root -1 */
    .node40 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1736, -10871, -1671, 0}, {970, 4, 1629, 0}, {-2001, -10871, 300, 0}, {-383, -10871, -1671, 0}, {-383, -10871, 1629, 0}, {-2001, 4, 300, 0}} },
        .vertices = {
            {-383, -9958, -1135, 0}, {-383, -10871, -21, 0}, {-1737, 4, -21, 0},
            {-1240, -9958, -21, 0}, {-383, 4, 1629, 0}, {-383, -9958, 1093, 0}, {970, 4, -21, 0},
            {474, -9958, -21, 0}, {-383, 4, -1671, 0},
        },
        .tris = {
            {{0, 7, 0, 1}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 1}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 3, 2, 4}, {127, 127, 127, 0}}, {{5, 4, 6, 7}, {127, 127, 127, 0}},
            {{0, 8, 2, 3}, {127, 127, 127, 0}}, {{0, 7, 6, 8}, {127, 127, 127, 0}},
            {{4, 2, 8, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {881, -8104, 21}, 0},
    },
    /* node 41: type 4, parent 40, next sibling -1, first child -1, next root -1 */
    .node41 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-1164, -7569, -2120, 0}, {323, 512, 2414, 0}, {-1164, -7569, -2120, 0}, {323, -7569, -2120, 0}, {-1164, -7569, 2414, 0}, {-1164, 512, -2120, 0}} },
        .vertices = {
            {-462, -7569, 147, 0}, {-428, 512, 147, 0}, {-1165, -6220, 2414, 0},
            {-1165, -401, 1866, 0}, {-1165, -6220, -2121, 0}, {-1165, -401, -1573, 0},
            {298, -6220, 147, 0}, {324, -401, 147, 0},
        },
        .tris = {
            {{0, 7, 3, 1}, {127, 127, 127, 0}}, {{0, 2, 6, 0}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 2, 0, 4}, {127, 127, 127, 0}}, {{0, 5, 1, 3}, {127, 127, 127, 0}},
        },
        .quads = {
            {{7, 6, 2, 3}, {127, 127, 127, 0}}, {{7, 5, 4, 6}, {127, 127, 127, 0}},
            {{5, 3, 2, 4}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1, -9888, -168}, 0},
    },
    /* node 42: type 4, parent 36, next sibling -1, first child 43, next root -1 */
    .node42 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1734, -10875, -1627, 0}, {972, 0, 1673, 0}, {-1999, -10875, 344, 0}, {-381, -10875, -1627, 0}, {-381, -10875, 1673, 0}, {-1999, 0, 344, 0}} },
        .vertices = {
            {-381, -9963, 1137, 0}, {-381, -10876, 23, 0}, {-1735, 0, 23, 0}, {-1239, -9963, 23, 0},
            {-381, 0, -1627, 0}, {-381, -9963, -1091, 0}, {972, 0, 23, 0}, {476, -9963, 23, 0},
            {-381, 0, 1673, 0},
        },
        .tris = {
            {{0, 1, 0, 7}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 1, 3, 0}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 4, 2, 3}, {127, 127, 127, 0}}, {{5, 7, 6, 4}, {127, 127, 127, 0}},
            {{0, 3, 2, 8}, {127, 127, 127, 0}}, {{0, 8, 6, 7}, {127, 127, 127, 0}},
            {{4, 6, 8, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {871, -8100, -23}, 0},
    },
    /* node 43: type 4, parent 42, next sibling -1, first child -1, next root -1 */
    .node43 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-1164, -7568, -2411, 0}, {323, 513, 2123, 0}, {-1164, -7568, -2411, 0}, {323, -7568, -2411, 0}, {-1164, -7568, 2123, 0}, {-1164, 513, -2411, 0}} },
        .vertices = {
            {-462, -7568, -144, 0}, {-427, 513, -144, 0}, {-1165, -6219, -2412, 0},
            {-1165, -399, -1864, 0}, {-1165, -6219, 2123, 0}, {-1165, -399, 1575, 0},
            {298, -6219, -144, 0}, {324, -399, -144, 0},
        },
        .tris = {
            {{0, 1, 3, 7}, {127, 127, 127, 0}}, {{0, 0, 6, 2}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 4, 0, 2}, {127, 127, 127, 0}}, {{0, 3, 1, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{7, 3, 2, 6}, {127, 127, 127, 0}}, {{7, 6, 4, 5}, {127, 127, 127, 0}},
            {{5, 4, 2, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3, -9894, 167}, 0},
    },
};
