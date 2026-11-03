/* BAG1 Strike costume-2 model: BAG1 PLAYER4/P_STRIA4.DFS child 0 in the BAG2 layout. */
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
    Bag2SVec vertices[110];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[25];
    Bag2Prim06 prims06[56];
    Bag2Prim07 prims07[8];
    Bag2Prim10 prims10[8];
    Bag2Prim11 prims11[34];
    Bag2Prim16 prims16[13];
    Bag2Prim17 prims17[16];
    Bag2NodeTransform transform;
} Strike1AltModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[10];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    u32 copy_out[10];
    u32 copy_in[9];
    Bag2Prim06 prims06[23];
    Bag2NodeTransform transform;
} Strike1AltModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[21];
    Bag2Prim07 prims07[2];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} Strike1AltModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[21];
    Bag2Prim07 prims07[2];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} Strike1AltModelNode03;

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
} Strike1AltModelNode04;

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
} Strike1AltModelNode05;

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
} Strike1AltModelNode06;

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
} Strike1AltModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[8];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    u32 copy_out[8];
    Bag2Prim06 prims06[1];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[1];
    Bag2NodeTransform transform;
} Strike1AltModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    u32 copy_out[11];
    u32 copy_in[11];
    Bag2Prim06 prims06[23];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[3];
    Bag2NodeTransform transform;
} Strike1AltModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    u32 copy_out[11];
    u32 copy_in[11];
    Bag2Prim06 prims06[25];
    Bag2Prim08 prims08[3];
    Bag2NodeTransform transform;
} Strike1AltModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[28];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    u32 copy_out[9];
    u32 copy_in[8];
    Bag2Prim06 prims06[31];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Strike1AltModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[146];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[49]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[55]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group10;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group11;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group12;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group13;  /* B group */
    u32 copy_in[9];
    Bag2Prim04 prims04[14];
    Bag2Prim05 prims05[15];
    Bag2Prim06 prims06[133];
    Bag2Prim07 prims07[20];
    Bag2Prim08 prims08[74];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Strike1AltModelNode12;

/* node 13: type 0, parent 12, next sibling -1, first child -1, next root -1 */
typedef Bag2Node0 Strike1AltModelNode13;

/* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    u32 copy_out[7];
    u32 copy_in[9];
    Bag2Prim06 prims06[35];
    Bag2Prim07 prims07[1];
    Bag2Prim16 prims16[1];
    Bag2Prim17 prims17[6];
    Bag2NodeTransform transform;
} Strike1AltModelNode14;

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
} Strike1AltModelNode15;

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
} Strike1AltModelNode16;

/* node 17: type 0, parent 16, next sibling -1, first child -1, next root -1 */
typedef Bag2Node0 Strike1AltModelNode17;

/* node 18: type 1, parent 9, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    u32 copy_out[7];
    u32 copy_in[9];
    Bag2Prim06 prims06[35];
    Bag2Prim07 prims07[1];
    Bag2Prim16 prims16[1];
    Bag2Prim17 prims17[6];
    Bag2NodeTransform transform;
} Strike1AltModelNode18;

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
} Strike1AltModelNode19;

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
} Strike1AltModelNode20;

/* node 21: type 0, parent 20, next sibling -1, first child -1, next root -1 */
typedef Bag2Node0 Strike1AltModelNode21;

/* node 22: type 1, parent -1, next sibling -1, first child 23, next root 29 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[49];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[49]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[42];
    Bag2Prim07 prims07[30];
    Bag2NodeTransform transform;
} Strike1AltModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[49];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[49]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    u32 copy_in[6];
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[30];
    Bag2Prim08 prims08[8];
    Bag2NodeTransform transform;
} Strike1AltModelNode23;

/* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[44];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[44]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[38];
    Bag2Prim07 prims07[27];
    Bag2NodeTransform transform;
} Strike1AltModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[44];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[44]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    u32 copy_in[6];
    Bag2Prim06 prims06[30];
    Bag2Prim07 prims07[27];
    Bag2Prim08 prims08[8];
    Bag2NodeTransform transform;
} Strike1AltModelNode25;

/* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    Bag2Prim10 prims10[8];
    Bag2Prim11 prims11[32];
    Bag2NodeTransform transform;
} Strike1AltModelNode26;

/* node 27: type 1, parent 26, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    Bag2Prim10 prims10[8];
    Bag2Prim11 prims11[32];
    Bag2NodeTransform transform;
} Strike1AltModelNode27;

/* node 28: type 1, parent 27, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[17];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;  /* B group */
    Bag2Prim06 prims06[2];
    Bag2Prim07 prims07[14];
    Bag2NodeTransform transform;
} Strike1AltModelNode28;

/* node 29: type 4, parent -1, next sibling -1, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[11];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Strike1AltModelNode29;

/* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Strike1AltModelNode30;

/* node 31: type 4, parent 29, next sibling 32, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1AltModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1AltModelNode32;

/* node 33: type 4, parent 32, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Strike1AltModelNode33;

/* node 34: type 4, parent 31, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Strike1AltModelNode34;

/* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Strike1AltModelNode35;

/* node 36: type 4, parent 35, next sibling 37, first child 42, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1AltModelNode36;

/* node 37: type 4, parent 35, next sibling 38, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1AltModelNode37;

/* node 38: type 4, parent 35, next sibling -1, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[26];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Strike1AltModelNode38;

/* node 39: type 4, parent 38, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[3];
    Bag2NodeTransform transform;
} Strike1AltModelNode39;

/* node 40: type 4, parent 37, next sibling -1, first child 41, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1AltModelNode40;

/* node 41: type 4, parent 40, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Strike1AltModelNode41;

/* node 42: type 4, parent 36, next sibling -1, first child 43, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Strike1AltModelNode42;

/* node 43: type 4, parent 42, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Strike1AltModelNode43;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[44];
    Strike1AltModelNode00 node00;
    Strike1AltModelNode01 node01;
    Strike1AltModelNode02 node02;
    Strike1AltModelNode03 node03;
    Strike1AltModelNode04 node04;
    Strike1AltModelNode05 node05;
    Strike1AltModelNode06 node06;
    Strike1AltModelNode07 node07;
    Strike1AltModelNode08 node08;
    Strike1AltModelNode09 node09;
    Strike1AltModelNode10 node10;
    Strike1AltModelNode11 node11;
    Strike1AltModelNode12 node12;
    Strike1AltModelNode13 node13;
    Strike1AltModelNode14 node14;
    Strike1AltModelNode15 node15;
    Strike1AltModelNode16 node16;
    Strike1AltModelNode17 node17;
    Strike1AltModelNode18 node18;
    Strike1AltModelNode19 node19;
    Strike1AltModelNode20 node20;
    Strike1AltModelNode21 node21;
    Strike1AltModelNode22 node22;
    Strike1AltModelNode23 node23;
    Strike1AltModelNode24 node24;
    Strike1AltModelNode25 node25;
    Strike1AltModelNode26 node26;
    Strike1AltModelNode27 node27;
    Strike1AltModelNode28 node28;
    Strike1AltModelNode29 node29;
    Strike1AltModelNode30 node30;
    Strike1AltModelNode31 node31;
    Strike1AltModelNode32 node32;
    Strike1AltModelNode33 node33;
    Strike1AltModelNode34 node34;
    Strike1AltModelNode35 node35;
    Strike1AltModelNode36 node36;
    Strike1AltModelNode37 node37;
    Strike1AltModelNode38 node38;
    Strike1AltModelNode39 node39;
    Strike1AltModelNode40 node40;
    Strike1AltModelNode41 node41;
    Strike1AltModelNode42 node42;
    Strike1AltModelNode43 node43;
} Strike1AltModel;
_Static_assert(sizeof(Strike1AltModel) == 52972, "Strike1AltModel: model block size");

const Strike1AltModel strike1_alt_model = {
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
            .vertex_count = 110, .normal_base = 0, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 25, .copy_in_count = 0,
            .prim_count = {[6] = 56, [7] = 8, [10] = 8, [11] = 34, [16] = 13, [17] = 16},
            .bbox = {
                {-6984, -3790, -4049, 0}, {6984, 3790, 4052, 0}, {-6984, -3790, -4049, 0},
                {6984, -3790, -4049, 0}, {-6984, -3790, 4052, 0}, {-6984, 3790, -4049, 0},
            },
        },
        .vertices = {
            {6747, 1201, 1669, 0}, {6637, -3791, 1348, 0}, {6985, 1200, 1160, 0},
            {6637, -3791, -71, 0}, {6985, 1196, -149, 0}, {6502, 1549, -2465, 0},
            {4496, -2100, -799, 0}, {6023, -3791, -274, 0}, {5410, -3791, -71, 0},
            {5545, 1549, -2465, 0}, {3741, -2346, 3669, 0}, {476, -2751, 2534, 0},
            {4354, -2169, 1432, 0}, {-6747, 1201, 1669, 0}, {-6637, -3791, 1348, 0},
            {-6985, 1200, 1160, 0}, {-6023, -3791, 1564, 0}, {-6637, -3791, -71, 0},
            {-6028, 1201, 1812, 0}, {-6985, 1196, -149, 0}, {-6502, 1549, -2465, 0},
            {-5410, -3791, 1348, 0}, {-5064, -2250, 1460, 0}, {-4724, -2060, -2884, 0},
            {0, 952, 4037, 0}, {0, -2666, 4052, 0}, {5149, -2112, -340, 0}, {529, -2781, -1583, 0},
            {2331, -2822, -2881, 0}, {610, -3453, 1740, 0}, {-476, -2751, 2534, 0},
            {3979, -2108, -1864, 0}, {-3741, -2346, 3669, 0}, {-1920, 2179, -2741, 0},
            {-5149, -2112, -340, 0}, {-4496, -2100, -799, 0}, {-6023, -3791, -274, 0},
            {-5410, -3791, -71, 0}, {-5545, 1549, -2465, 0}, {-4354, -2169, 1432, 0},
            {-4478, 1201, 1597, 0}, {-3979, -2108, -1864, 0}, {4724, -2060, -2884, 0},
            {-529, -2781, -1583, 0}, {-2331, -2822, -2881, 0}, {-211, -3469, -49, 0},
            {-610, -3453, 1740, 0}, {2867, 952, 3733, 0}, {-4674, 1231, -335, 0},
            {6023, -3791, 1564, 0}, {5410, -3791, 1348, 0}, {5064, -2250, 1460, 0},
            {1398, -1380, -3187, 0}, {-2867, 952, 3733, 0}, {-3003, -2009, -3821, 0},
            {3003, -2009, -3821, 0}, {6028, 1201, 1812, 0}, {-1398, -1380, -3187, 0},
            {0, -2009, -4049, 0}, {-2809, -2392, 2873, 0}, {0, -897, -2615, 0},
            {4478, 1201, 1597, 0}, {2809, -2392, 2873, 0}, {211, -3469, -49, 0},
            {4674, 1231, -335, 0}, {1920, 2179, -2741, 0}, {5326, 1198, 1291, 0},
            {5326, 1197, -148, 0}, {-5326, 1198, 1291, 0}, {-5326, 1197, -148, 0},
            {-6502, 2883, -148, 0}, {-6502, 3551, -3472, 0}, {-5545, 1725, -3472, 0},
            {-6502, 1196, -149, 0}, {-6721, 3791, 32, 0}, {-5326, 3791, 32, 0},
            {-5326, 3535, 1291, 0}, {-6721, 3535, 1291, 0}, {-6721, 1198, 1291, 0},
            {-6721, 1197, -148, 0}, {-6721, 3754, 212, 0}, {-5326, 3754, 212, 0},
            {-5326, 3541, 317, 0}, {-6721, 3541, 317, 0}, {-6721, 3394, -148, 0},
            {-5326, 3394, -148, 0}, {-6502, 1725, -3472, 0}, {-5545, 3551, -3472, 0},
            {-5545, 2883, -148, 0}, {-5545, 1197, -148, 0}, {6502, 2883, -148, 0},
            {6502, 3551, -3472, 0}, {5545, 1725, -3472, 0}, {6502, 1196, -149, 0},
            {6721, 3791, 32, 0}, {5326, 3791, 32, 0}, {5326, 3535, 1291, 0}, {6721, 3535, 1291, 0},
            {6721, 1198, 1291, 0}, {6721, 1197, -148, 0}, {6721, 3754, 212, 0},
            {5326, 3754, 212, 0}, {5326, 3541, 317, 0}, {6721, 3541, 317, 0}, {6721, 3394, -148, 0},
            {5326, 3394, -148, 0}, {6502, 1725, -3472, 0}, {5545, 3551, -3472, 0},
            {5545, 2883, -148, 0}, {5545, 1197, -148, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 23}, {
            {-2333, -1271, -3117, 0}, {2570, 484, 3153, 0}, {-3477, 507, 2104, 0},
            {-3180, 1611, -2018, 0}, {0, 17, 4096, 0}, {0, 24, 4096, 0}, {405, -265, -4067, 0},
            {-2570, 484, 3153, 0}, {-1097, 1319, -3720, 0}, {-405, -265, -4067, 0},
            {2333, -1271, -3117, 0}, {-3329, 650, 2297, 0}, {3180, 1611, -2018, 0},
            {1443, 302, 3822, 0}, {-2063, 1559, -3177, 0}, {3477, 507, 2104, 0},
            {-1443, 302, 3822, 0}, {-1671, 1684, -3339, 0}, {1671, 1684, -3339, 0},
            {0, 1138, -3935, 0}, {3329, 650, 2297, 0}, {2063, 1559, -3177, 0},
            {1097, 1319, -3720, 0},
        } },
        .group1 = { {{25, 25, 25, 0}, 21}, {
            {-87, -5935, -212, 0}, {205, -5500, 2232, 0}, {-95, -5926, -382, 0},
            {-3691, -2924, -3620, 0}, {-140, -1318, -5789, 0}, {39, -5238, 2799, 0},
            {-205, -5500, 2232, 0}, {2855, 753, -5153, 0}, {87, -5935, -212, 0},
            {95, -5926, -382, 0}, {-2855, 753, -5153, 0}, {3691, -2924, -3620, 0},
            {140, -1318, -5789, 0}, {1940, -5025, -2501, 0}, {-39, -5238, 2799, 0},
            {-1210, -2091, -5426, 0}, {1210, -2091, -5426, 0}, {-309, -5783, 1317, 0},
            {0, -4006, -4385, 0}, {309, -5783, 1317, 0}, {-1940, -5025, -2501, 0},
        } },
        .group2 = { {{12, 12, 12, 0}, 29}, {
            {4734, -427, 5636, 0}, {4998, -4371, 3206, 0}, {7184, -440, 1596, 0},
            {4694, -5219, -2254, 0}, {7311, -521, -793, 0}, {3675, -2450, -5903, 0},
            {0, -4579, -5778, 0}, {-5188, -4631, -2449, 0}, {-4200, -2288, -5611, 0},
            {-4734, -427, 5636, 0}, {-4998, -4371, 3206, 0}, {-7184, -440, 1596, 0},
            {595, -2857, 6770, 0}, {-4694, -5219, -2254, 0}, {157, -425, 7359, 0},
            {-7311, -521, -793, 0}, {-3675, -2450, -5903, 0}, {3369, -6098, 2413, 0},
            {4912, -1193, 5367, 0}, {-6844, -1262, -2434, 0}, {6844, -1262, -2434, 0},
            {5188, -4631, -2449, 0}, {4200, -2288, -5611, 0}, {1014, -462, 7288, 0},
            {-595, -2857, 6770, 0}, {-3369, -6098, 2413, 0}, {-4912, -1193, 5367, 0},
            {-157, -425, 7359, 0}, {-1014, -462, 7288, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 4}, {
            {-87, -5935, -212, 0}, {-95, -5926, -382, 0}, {87, -5935, -212, 0},
            {95, -5926, -382, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(24, 24), BAG2_COPY_OUT(53, 53), BAG2_COPY_OUT(40, 40),
            BAG2_COPY_OUT(48, 48), BAG2_COPY_OUT(33, 33), BAG2_COPY_OUT(65, 65),
            BAG2_COPY_OUT(64, 64), BAG2_COPY_OUT(61, 61), BAG2_COPY_OUT(47, 47),
            BAG2_COPY_OUT(62, 62), BAG2_COPY_OUT(29, 29), BAG2_COPY_OUT(63, 63),
            BAG2_COPY_OUT(27, 27), BAG2_COPY_OUT(28, 28), BAG2_COPY_OUT(31, 31),
            BAG2_COPY_OUT(6, 6), BAG2_COPY_OUT(12, 12), BAG2_COPY_OUT(59, 59),
            BAG2_COPY_OUT(46, 46), BAG2_COPY_OUT(45, 45), BAG2_COPY_OUT(43, 43),
            BAG2_COPY_OUT(44, 44), BAG2_COPY_OUT(41, 41), BAG2_COPY_OUT(35, 35),
            BAG2_COPY_OUT(39, 39),
        },
        .prims06 = {
            {{0, 42, 26, 64}, {12, 6, 21}, {0, 0}},
            {{0, 46, 59, 30}, {37, 40, 29}, {0, 0}},
            {{0, 55, 65, 58}, {18, 22, 19}, {0, 0}},
            {{0, 58, 65, 33}, {19, 22, 8}, {0, 0}},
            {{0, 55, 42, 64}, {18, 12, 21}, {0, 0}},
            {{0, 22, 34, 37}, {62, 64, 65}, {0, 0}},
            {{0, 58, 33, 54}, {19, 8, 17}, {0, 0}},
            {{0, 14, 15, 13}, {54, 55, 53}, {0, 0}},
            {{0, 54, 33, 48}, {17, 8, 14}, {0, 0}},
            {{0, 7, 3, 5}, {50, 47, 49}, {0, 0}},
            {{0, 38, 20, 36}, {66, 60, 50}, {0, 0}},
            {{0, 49, 50, 51}, {68, 69, 70}, {0, 0}},
            {{0, 36, 37, 38}, {50, 65, 66}, {0, 0}},
            {{0, 38, 37, 34}, {66, 65, 64}, {0, 0}},
            {{0, 27, 52, 60}, {26, 38, 41}, {0, 0}},
            {{0, 28, 52, 27}, {27, 38, 26}, {0, 0}},
            {{0, 17, 20, 19}, {57, 60, 59}, {0, 0}},
            {{0, 28, 31, 52}, {27, 30, 38}, {0, 0}},
            {{0, 18, 40, 22}, {58, 67, 62}, {0, 0}},
            {{0, 27, 60, 63}, {26, 41, 43}, {0, 0}},
            {{0, 37, 21, 22}, {65, 61, 62}, {0, 0}},
            {{0, 20, 17, 36}, {60, 57, 50}, {0, 0}},
            {{0, 53, 32, 40}, {16, 7, 11}, {0, 0}},
            {{0, 10, 61, 51}, {1, 20, 15}, {0, 0}},
            {{0, 47, 10, 25}, {13, 1, 5}, {0, 0}},
            {{0, 22, 21, 16}, {62, 61, 56}, {0, 0}},
            {{0, 60, 57, 43}, {41, 39, 34}, {0, 0}},
            {{0, 43, 57, 44}, {34, 39, 35}, {0, 0}},
            {{0, 3, 7, 8}, {47, 50, 51}, {0, 0}},
            {{0, 57, 41, 44}, {39, 33, 35}, {0, 0}},
            {{0, 51, 56, 49}, {70, 71, 68}, {0, 0}},
            {{0, 48, 34, 23}, {14, 9, 3}, {0, 0}},
            {{0, 50, 49, 1}, {69, 68, 45}, {0, 0}},
            {{0, 9, 64, 26}, {0, 21, 6}, {0, 0}},
            {{0, 25, 53, 24}, {5, 16, 4}, {0, 0}},
            {{0, 45, 60, 43}, {36, 41, 34}, {0, 0}},
            {{0, 61, 10, 47}, {20, 1, 13}, {0, 0}},
            {{0, 22, 40, 32}, {2, 11, 7}, {0, 0}},
            {{0, 24, 47, 25}, {4, 13, 5}, {0, 0}},
            {{0, 25, 32, 53}, {5, 7, 16}, {0, 0}},
            {{0, 37, 36, 17}, {65, 50, 57}, {0, 0}},
            {{0, 51, 50, 8}, {70, 69, 51}, {0, 0}},
            {{0, 51, 61, 56}, {70, 72, 71}, {0, 0}},
            {{0, 4, 5, 3}, {48, 49, 47}, {0, 0}},
            {{0, 26, 8, 9}, {63, 51, 52}, {0, 0}},
            {{0, 9, 8, 7}, {52, 51, 50}, {0, 0}},
            {{0, 7, 5, 9}, {50, 49, 52}, {0, 0}},
            {{0, 0, 2, 1}, {44, 46, 45}, {0, 0}},
            {{0, 45, 63, 60}, {36, 43, 41}, {0, 0}},
            {{0, 8, 26, 51}, {51, 63, 70}, {0, 0}},
            {{0, 65, 55, 64}, {22, 18, 21}, {0, 0}},
            {{0, 16, 18, 22}, {56, 58, 62}, {0, 0}},
            {{0, 14, 16, 21}, {54, 56, 61}, {0, 0}},
            {{0, 34, 48, 38}, {9, 14, 10}, {0, 0}},
            {{0, 62, 29, 11}, {42, 28, 24}, {0, 0}},
            {{0, 23, 54, 48}, {3, 17, 14}, {0, 0}},
        },
        .prims07 = {
            {{45, 46, 29, 63}, {43, 28, 37, 36}},
            {{14, 21, 37, 17}, {57, 65, 61, 54}},
            {{19, 15, 14, 17}, {57, 54, 55, 59}},
            {{11, 29, 46, 30}, {29, 37, 28, 24}},
            {{49, 56, 0, 1}, {45, 44, 71, 68}},
            {{16, 14, 13, 18}, {58, 53, 54, 56}},
            {{4, 3, 1, 2}, {46, 45, 47, 48}},
            {{1, 3, 8, 50}, {69, 51, 47, 45}},
        },
        .prims10 = {
            {{0, 87, 72, 38}, {127, 127, 127, 0}, {{175, 2}, {175, 17}, {166, 19}}, 0x00, 9},
            {{0, 20, 86, 71}, {127, 127, 127, 0}, {{166, 19}, {175, 17}, {175, 2}}, 0x00, 9},
            {{0, 79, 84, 83}, {127, 127, 127, 0}, {{146, 24}, {146, 7}, {142, 6}}, 0x00, 9},
            {{0, 68, 76, 82}, {127, 127, 127, 0}, {{134, 24}, {134, 6}, {142, 6}}, 0x00, 9},
            {{0, 9, 92, 107}, {127, 127, 127, 0}, {{167, 19}, {176, 18}, {176, 1}}, 0x00, 8},
            {{0, 91, 106, 5}, {127, 127, 127, 0}, {{176, 1}, {176, 18}, {167, 19}}, 0x00, 8},
            {{0, 102, 96, 66}, {127, 127, 127, 0}, {{143, 7}, {134, 7}, {134, 25}}, 0x00, 8},
            {{0, 103, 104, 99}, {127, 127, 127, 0}, {{143, 7}, {147, 8}, {147, 25}}, 0x00, 8},
        },
        .prims11 = {
            {{85, 69, 68, 82}, {127, 127, 127, 0}, {{142, 6}, {134, 24}, {146, 24}, {146, 7}}, 0x00, 9, {0, 0}},
            {{89, 88, 87, 38}, {127, 127, 127, 0}, {{166, 19}, {175, 2}, {146, 10}, {146, 24}}, 0x00, 9, {0, 0}},
            {{71, 87, 88, 70}, {127, 127, 127, 0}, {{156, 50}, {150, 50}, {150, 63}, {156, 63}}, 0x00, 9, {0, 0}},
            {{72, 86, 20, 38}, {127, 127, 127, 0}, {{150, 49}, {156, 49}, {156, 58}, {150, 58}}, 0x00, 9, {0, 0}},
            {{71, 86, 72, 87}, {127, 127, 127, 0}, {{160, 29}, {160, 42}, {175, 42}, {175, 29}}, 0x00, 9, {0, 0}},
            {{73, 20, 71, 70}, {127, 127, 127, 0}, {{146, 10}, {175, 2}, {166, 19}, {146, 24}}, 0x00, 9, {0, 0}},
            {{70, 88, 85, 84}, {127, 127, 127, 0}, {{150, 61}, {155, 61}, {154, 58}, {151, 58}}, 0x00, 9, {0, 0}},
            {{70, 84, 79, 73}, {127, 127, 127, 0}, {{154, 47}, {155, 47}, {155, 61}, {154, 58}}, 0x00, 9, {0, 0}},
            {{81, 82, 83, 80}, {127, 127, 127, 0}, {{155, 63}, {155, 61}, {150, 61}, {150, 63}}, 0x00, 9, {0, 0}},
            {{81, 80, 74, 75}, {127, 127, 127, 0}, {{155, 61}, {150, 61}, {150, 63}, {155, 63}}, 0x00, 9, {0, 0}},
            {{76, 77, 83, 82}, {127, 127, 127, 0}, {{156, 55}, {150, 55}, {150, 63}, {156, 63}}, 0x00, 9, {0, 0}},
            {{89, 69, 85, 88}, {127, 127, 127, 0}, {{154, 58}, {155, 61}, {155, 47}, {154, 47}}, 0x00, 9, {0, 0}},
            {{84, 85, 75, 74}, {127, 127, 127, 0}, {{150, 63}, {155, 63}, {155, 61}, {150, 61}}, 0x00, 9, {0, 0}},
            {{76, 68, 78, 77}, {127, 127, 127, 0}, {{160, 29}, {160, 42}, {175, 42}, {175, 29}}, 0x00, 9, {0, 0}},
            {{77, 78, 79, 83}, {127, 127, 127, 0}, {{142, 6}, {146, 24}, {134, 24}, {134, 6}}, 0x00, 9, {0, 0}},
            {{80, 83, 84, 74}, {127, 127, 127, 0}, {{145, 4}, {146, 7}, {142, 6}, {143, 4}}, 0x00, 9, {0, 0}},
            {{81, 75, 85, 82}, {127, 127, 127, 0}, {{142, 6}, {146, 7}, {145, 4}, {143, 4}}, 0x00, 9, {0, 0}},
            {{106, 91, 107, 92}, {127, 127, 127, 0}, {{175, 43}, {175, 29}, {160, 29}, {160, 43}}, 0x00, 8, {0, 0}},
            {{106, 92, 9, 5}, {127, 127, 127, 0}, {{150, 49}, {155, 49}, {155, 59}, {150, 59}}, 0x00, 8, {0, 0}},
            {{91, 90, 108, 107}, {127, 127, 127, 0}, {{156, 63}, {156, 49}, {150, 49}, {150, 63}}, 0x00, 8, {0, 0}},
            {{93, 90, 91, 5}, {127, 127, 127, 0}, {{167, 19}, {176, 1}, {147, 12}, {147, 25}}, 0x00, 8, {0, 0}},
            {{90, 104, 105, 108}, {127, 127, 127, 0}, {{154, 58}, {156, 61}, {150, 61}, {151, 58}}, 0x00, 8, {0, 0}},
            {{90, 93, 99, 104}, {127, 127, 127, 0}, {{156, 61}, {156, 46}, {154, 46}, {154, 58}}, 0x00, 8, {0, 0}},
            {{102, 101, 100, 103}, {127, 127, 127, 0}, {{150, 61}, {150, 63}, {156, 63}, {156, 61}}, 0x00, 8, {0, 0}},
            {{101, 95, 94, 100}, {127, 127, 127, 0}, {{156, 63}, {156, 61}, {150, 61}, {150, 63}}, 0x00, 8, {0, 0}},
            {{96, 102, 103, 97}, {127, 127, 127, 0}, {{156, 63}, {156, 55}, {150, 55}, {150, 63}}, 0x00, 8, {0, 0}},
            {{104, 94, 95, 105}, {127, 127, 127, 0}, {{150, 61}, {150, 63}, {156, 63}, {156, 61}}, 0x00, 8, {0, 0}},
            {{66, 96, 97, 98}, {127, 127, 127, 0}, {{175, 43}, {175, 29}, {160, 29}, {160, 43}}, 0x00, 8, {0, 0}},
            {{109, 9, 107, 108}, {127, 127, 127, 0}, {{147, 12}, {176, 1}, {167, 19}, {147, 25}}, 0x00, 8, {0, 0}},
            {{105, 102, 66, 67}, {127, 127, 127, 0}, {{147, 25}, {134, 25}, {143, 7}, {147, 8}}, 0x00, 8, {0, 0}},
            {{97, 103, 99, 98}, {127, 127, 127, 0}, {{134, 25}, {147, 25}, {143, 7}, {134, 7}}, 0x00, 8, {0, 0}},
            {{100, 94, 104, 103}, {127, 127, 127, 0}, {{143, 7}, {147, 8}, {145, 4}, {144, 5}}, 0x00, 8, {0, 0}},
            {{109, 108, 105, 67}, {127, 127, 127, 0}, {{156, 46}, {156, 61}, {154, 58}, {154, 46}}, 0x00, 8, {0, 0}},
            {{101, 102, 105, 95}, {127, 127, 127, 0}, {{145, 4}, {147, 8}, {143, 7}, {144, 5}}, 0x00, 8, {0, 0}},
        },
        .prims16 = {
            {{0, 60, 52, 58}, {0, 0, 0, 0}},
            {{0, 52, 55, 58}, {0, 0, 0, 0}},
            {{0, 38, 48, 69}, {0, 0, 0, 0}},
            {{0, 42, 55, 31}, {0, 0, 0, 0}},
            {{0, 55, 52, 31}, {0, 0, 0, 0}},
            {{0, 11, 30, 25}, {0, 0, 0, 0}},
            {{0, 41, 54, 23}, {0, 0, 0, 0}},
            {{0, 41, 57, 54}, {0, 0, 0, 0}},
            {{0, 58, 57, 60}, {0, 0, 0, 0}},
            {{0, 58, 54, 57}, {0, 0, 0, 0}},
            {{0, 56, 61, 66}, {0, 0, 0, 0}},
            {{0, 68, 40, 18}, {0, 0, 0, 0}},
            {{0, 67, 64, 9}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{35, 41, 23, 34}, {0, 0, 0, 0}},
            {{12, 62, 10, 51}, {0, 0, 0, 0}},
            {{6, 26, 42, 31}, {0, 0, 0, 0}},
            {{59, 32, 25, 30}, {0, 0, 0, 0}},
            {{69, 48, 40, 68}, {0, 0, 0, 0}},
            {{0, 56, 66, 2}, {0, 0, 0, 0}},
            {{13, 15, 68, 18}, {0, 0, 0, 0}},
            {{62, 11, 25, 10}, {0, 0, 0, 0}},
            {{26, 6, 12, 51}, {0, 0, 0, 0}},
            {{4, 2, 66, 67}, {0, 0, 0, 0}},
            {{5, 4, 67, 9}, {0, 0, 0, 0}},
            {{34, 22, 39, 35}, {0, 0, 0, 0}},
            {{39, 22, 32, 59}, {0, 0, 0, 0}},
            {{19, 69, 68, 15}, {0, 0, 0, 0}},
            {{67, 66, 61, 64}, {0, 0, 0, 0}},
            {{20, 38, 69, 19}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 33262, -348}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 77, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 9,
            .prim_count = {[6] = 23},
            .bbox = {
                {-4674, -2223, -3042, 0}, {4674, 2531, 4139, 0}, {-4674, -2223, -3042, 0},
                {4674, -2223, -3042, 0}, {-4674, -2223, 4139, 0}, {-4674, 2531, -3042, 0},
            },
        },
        .vertices = {
            {1967, 1479, -2829, 0}, {4336, 1207, 1844, 0}, {-4336, 1207, 1844, 0},
            {2534, 2470, 3949, 0}, {0, 2532, 4139, 0}, {-2534, 2470, 3949, 0}, {0, 1479, -2413, 0},
            {4630, 1147, -990, 0}, {-1967, 1479, -2829, 0}, {-4630, 1147, -990, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 10}, {
            {817, 330, -4000, 0}, {3732, -123, 1684, 0}, {-3732, -123, 1684, 0},
            {1895, -310, 3618, 0}, {0, -347, 4081, 0}, {-1895, -310, 3618, 0}, {0, 587, -4054, 0},
            {3762, 40, -1619, 0}, {-1040, 212, -3956, 0}, {-3786, -56, -1562, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {1895, -310, 3618, 0}, {0, -347, 4081, 0}, {-1895, -310, 3618, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(5, 261), BAG2_COPY_OUT(2, 258),
            BAG2_COPY_OUT(9, 265), BAG2_COPY_OUT(8, 264), BAG2_COPY_OUT(6, 262),
            BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(7, 263), BAG2_COPY_OUT(1, 257),
            BAG2_COPY_OUT(3, 259),
        },
        .copy_in = {
            BAG2_COPY_IN(24, 10), BAG2_COPY_IN(53, 11), BAG2_COPY_IN(48, 12), BAG2_COPY_IN(47, 13),
            BAG2_COPY_IN(33, 14), BAG2_COPY_IN(40, 15), BAG2_COPY_IN(61, 16), BAG2_COPY_IN(64, 17),
            BAG2_COPY_IN(65, 18),
        },
        .prims06 = {
            {{0, 14, 8, 9}, {8, 85, 86}, {0, 0}},
            {{0, 9, 2, 15}, {86, 79, 11}, {0, 0}},
            {{0, 16, 13, 3}, {20, 13, 80}, {0, 0}},
            {{0, 7, 0, 18}, {84, 77, 22}, {0, 0}},
            {{0, 16, 1, 7}, {20, 78, 84}, {0, 0}},
            {{0, 3, 13, 10}, {80, 13, 4}, {0, 0}},
            {{0, 7, 17, 16}, {84, 21, 20}, {0, 0}},
            {{0, 7, 17, 16}, {84, 21, 20}, {0, 0}},
            {{0, 15, 12, 9}, {11, 14, 86}, {0, 0}},
            {{0, 3, 1, 16}, {80, 78, 20}, {0, 0}},
            {{0, 10, 10, 10}, {4, 4, 4}, {0, 0}},
            {{0, 9, 12, 14}, {86, 14, 8}, {0, 0}},
            {{0, 15, 2, 5}, {11, 79, 82}, {0, 0}},
            {{0, 10, 10, 10}, {4, 4, 4}, {0, 0}},
            {{0, 14, 8, 9}, {8, 85, 86}, {0, 0}},
            {{0, 14, 18, 6}, {8, 22, 83}, {0, 0}},
            {{0, 18, 17, 7}, {22, 21, 84}, {0, 0}},
            {{0, 6, 8, 14}, {83, 85, 8}, {0, 0}},
            {{0, 0, 6, 18}, {77, 83, 22}, {0, 0}},
            {{0, 5, 11, 15}, {82, 16, 11}, {0, 0}},
            {{0, 10, 11, 5}, {4, 16, 82}, {0, 0}},
            {{0, 5, 4, 10}, {82, 81, 4}, {0, 0}},
            {{0, 10, 4, 3}, {4, 81, 80}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3175, 302}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 90, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 21, [7] = 2, [9] = 2},
            .bbox = {
                {-1813, -11003, -3235, 0}, {3049, 698, 2959, 0}, {-2160, -11003, -2600, 0},
                {2617, -11003, -3551, 0}, {-971, -11003, 3374, 0}, {-2160, 698, -2600, 0},
            },
        },
        .vertices = {
            {2371, -11004, 426, 0}, {1272, -9170, -2807, 0}, {1156, -9477, 2009, 0},
            {2543, -10011, -1654, 0}, {-751, -9167, -2473, 0}, {-1814, -3745, -931, 0},
            {2850, -2809, 1282, 0}, {-1096, -4509, -2812, 0}, {1125, -4459, -3235, 0},
            {-1236, -3678, 1855, 0}, {1114, -3196, 2959, 0}, {-1317, -10808, 12, 0},
            {3049, -2809, -1379, 0}, {-4, -9477, 1987, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 14}, {
            {5441, -571, 2313, 0}, {1715, -398, -5672, 0}, {3027, -778, 5050, 0},
            {5522, -323, -2163, 0}, {-4682, -652, -3596, 0}, {-5890, -128, -752, 0},
            {5216, -127, 2838, 0}, {-3744, 52, -4610, 0}, {1934, 101, -5614, 0},
            {-4681, -159, 3652, 0}, {1395, -163, 5771, 0}, {-5794, -636, 1142, 0},
            {5475, 306, -2281, 0}, {-2548, -775, 5309, 0},
        } },
        .group1 = { {{25, 25, 25, 0}, 4}, {
            {5441, -571, 2313, 0}, {5522, -323, -2163, 0}, {5216, -127, 2838, 0},
            {5475, 306, -2281, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {5441, -571, 2313, 0}, {5522, -323, -2163, 0}, {5216, -127, 2838, 0},
            {5475, 306, -2281, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 525), BAG2_COPY_OUT(11, 523), BAG2_COPY_OUT(4, 516),
            BAG2_COPY_OUT(1, 513), BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(0, 512),
            BAG2_COPY_OUT(2, 514),
        },
        .copy_in = {
            BAG2_COPY_IN(6, 14), BAG2_COPY_IN(27, 15), BAG2_COPY_IN(28, 16), BAG2_COPY_IN(63, 17),
            BAG2_COPY_IN(62, 18), BAG2_COPY_IN(29, 19), BAG2_COPY_IN(12, 20), BAG2_COPY_IN(31, 21),
        },
        .prims06 = {
            {{0, 13, 11, 9}, {103, 101, 99}, {0, 0}},
            {{0, 17, 9, 5}, {43, 99, 95}, {0, 0}},
            {{0, 15, 17, 5}, {26, 43, 95}, {0, 0}},
            {{0, 5, 11, 4}, {95, 101, 94}, {0, 0}},
            {{0, 19, 9, 17}, {28, 99, 43}, {0, 0}},
            {{0, 21, 12, 14}, {30, 102, 23}, {0, 0}},
            {{0, 6, 0, 2}, {96, 90, 92}, {0, 0}},
            {{0, 9, 10, 13}, {99, 100, 103}, {0, 0}},
            {{0, 5, 7, 15}, {95, 97, 26}, {0, 0}},
            {{0, 18, 20, 10}, {42, 25, 100}, {0, 0}},
            {{0, 16, 15, 7}, {27, 26, 97}, {0, 0}},
            {{0, 16, 8, 21}, {27, 98, 30}, {0, 0}},
            {{0, 8, 12, 21}, {98, 102, 30}, {0, 0}},
            {{0, 9, 19, 18}, {99, 28, 42}, {0, 0}},
            {{0, 7, 8, 16}, {97, 98, 27}, {0, 0}},
            {{0, 7, 5, 4}, {97, 95, 94}, {0, 0}},
            {{0, 5, 9, 11}, {95, 99, 101}, {0, 0}},
            {{0, 18, 10, 9}, {42, 100, 99}, {0, 0}},
            {{0, 6, 10, 20}, {96, 100, 25}, {0, 0}},
            {{0, 2, 13, 10}, {92, 103, 100}, {0, 0}},
            {{0, 2, 10, 6}, {92, 100, 96}, {0, 0}},
        },
        .prims07 = {
            {{1, 3, 12, 8}, {98, 102, 93, 91}},
            {{4, 1, 8, 7}, {97, 98, 91, 94}},
        },
        .prims09 = {
            {{20, 14, 12, 6}, {106, 107, 23, 25}, {110, 111, 73, 74}, {{238, 251}, {224, 251}, {225, 248}, {238, 248}}, 0x20, 0, {0, 0}},
            {{3, 0, 6, 12}, {107, 106, 104, 105}, {111, 110, 108, 109}, {{224, 251}, {238, 251}, {238, 254}, {227, 254}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1888, -2798, 122}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 112, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 21, [7] = 2, [9] = 2},
            .bbox = {
                {-1813, -11003, -2959, 0}, {3049, 698, 3235, 0}, {-2160, -11003, 2600, 0},
                {-971, -11003, -3374, 0}, {2617, -11003, 3551, 0}, {-2160, 698, 2600, 0},
            },
        },
        .vertices = {
            {2371, -11004, -426, 0}, {1272, -9170, 2807, 0}, {1156, -9477, -2009, 0},
            {2543, -10011, 1654, 0}, {-751, -9167, 2473, 0}, {-1814, -3745, 931, 0},
            {2850, -2809, -1282, 0}, {-1096, -4509, 2812, 0}, {1125, -4459, 3235, 0},
            {-1236, -3678, -1855, 0}, {1114, -3196, -2959, 0}, {-1317, -10808, -12, 0},
            {3049, -2809, 1379, 0}, {-4, -9477, -1987, 0},
        },
        .group0 = { {{25, 25, 25, 0}, 14}, {
            {5441, -571, -2313, 0}, {1715, -398, 5672, 0}, {3027, -778, -5050, 0},
            {5522, -323, 2163, 0}, {-4682, -652, 3596, 0}, {-5890, -128, 752, 0},
            {5216, -127, -2838, 0}, {-3744, 52, 4610, 0}, {1934, 101, 5614, 0},
            {-4681, -159, -3652, 0}, {1395, -163, -5771, 0}, {-5794, -636, -1142, 0},
            {5475, 306, 2281, 0}, {-2548, -775, -5309, 0},
        } },
        .group1 = { {{25, 25, 25, 0}, 4}, {
            {5441, -571, -2313, 0}, {5522, -323, 2163, 0}, {5216, -127, -2838, 0},
            {5475, 306, 2281, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {5441, -571, -2313, 0}, {5522, -323, 2163, 0}, {5216, -127, -2838, 0},
            {5475, 306, 2281, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 781), BAG2_COPY_OUT(11, 779), BAG2_COPY_OUT(4, 772),
            BAG2_COPY_OUT(1, 769), BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(0, 768),
            BAG2_COPY_OUT(2, 770),
        },
        .copy_in = {
            BAG2_COPY_IN(35, 14), BAG2_COPY_IN(43, 15), BAG2_COPY_IN(44, 16), BAG2_COPY_IN(45, 17),
            BAG2_COPY_IN(59, 18), BAG2_COPY_IN(46, 19), BAG2_COPY_IN(39, 20), BAG2_COPY_IN(41, 21),
        },
        .prims06 = {
            {{0, 9, 11, 13}, {121, 123, 125}, {0, 0}},
            {{0, 5, 9, 17}, {117, 121, 36}, {0, 0}},
            {{0, 5, 17, 15}, {117, 36, 34}, {0, 0}},
            {{0, 4, 11, 5}, {116, 123, 117}, {0, 0}},
            {{0, 17, 9, 19}, {36, 121, 37}, {0, 0}},
            {{0, 14, 12, 21}, {31, 124, 33}, {0, 0}},
            {{0, 2, 0, 6}, {114, 112, 118}, {0, 0}},
            {{0, 13, 10, 9}, {125, 122, 121}, {0, 0}},
            {{0, 15, 7, 5}, {34, 119, 117}, {0, 0}},
            {{0, 10, 20, 18}, {122, 32, 40}, {0, 0}},
            {{0, 7, 15, 16}, {119, 34, 35}, {0, 0}},
            {{0, 21, 8, 16}, {33, 120, 35}, {0, 0}},
            {{0, 21, 12, 8}, {33, 124, 120}, {0, 0}},
            {{0, 18, 19, 9}, {40, 37, 121}, {0, 0}},
            {{0, 16, 8, 7}, {35, 120, 119}, {0, 0}},
            {{0, 4, 5, 7}, {116, 117, 119}, {0, 0}},
            {{0, 11, 9, 5}, {123, 121, 117}, {0, 0}},
            {{0, 9, 10, 18}, {121, 122, 40}, {0, 0}},
            {{0, 20, 10, 6}, {32, 122, 118}, {0, 0}},
            {{0, 10, 13, 2}, {122, 125, 114}, {0, 0}},
            {{0, 6, 10, 2}, {118, 122, 114}, {0, 0}},
        },
        .prims07 = {
            {{1, 8, 12, 3}, {115, 124, 120, 113}},
            {{4, 7, 8, 1}, {113, 120, 119, 116}},
        },
        .prims09 = {
            {{20, 6, 12, 14}, {31, 129, 128, 32}, {75, 133, 132, 76}, {{225, 248}, {224, 251}, {238, 251}, {238, 248}}, 0x20, 0, {0, 0}},
            {{3, 12, 6, 0}, {126, 128, 129, 127}, {130, 132, 133, 131}, {{238, 254}, {238, 251}, {224, 251}, {227, 254}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1888, -2798, 122}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 134, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 7,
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
            BAG2_COPY_IN(781, 20), BAG2_COPY_IN(768, 21), BAG2_COPY_IN(769, 22),
            BAG2_COPY_IN(770, 23), BAG2_COPY_IN(779, 24), BAG2_COPY_IN(771, 25),
            BAG2_COPY_IN(772, 26),
        },
        .prims06 = {
            {{0, 12, 9, 18}, {146, 143, 152}, {0, 0}},
            {{0, 13, 16, 6}, {147, 150, 140}, {0, 0}},
            {{0, 19, 6, 26}, {153, 140, 116}, {0, 0}},
            {{0, 6, 2, 24}, {140, 136, 123}, {0, 0}},
            {{0, 2, 17, 11}, {136, 151, 145}, {0, 0}},
            {{0, 19, 26, 22}, {153, 116, 113}, {0, 0}},
            {{0, 3, 7, 24}, {137, 141, 123}, {0, 0}},
            {{0, 15, 8, 10}, {149, 142, 144}, {0, 0}},
            {{0, 24, 26, 6}, {123, 116, 140}, {0, 0}},
            {{0, 16, 17, 6}, {150, 151, 140}, {0, 0}},
            {{0, 2, 1, 3}, {136, 135, 137}, {0, 0}},
            {{0, 2, 6, 17}, {136, 140, 151}, {0, 0}},
            {{0, 2, 3, 24}, {136, 137, 123}, {0, 0}},
            {{0, 5, 8, 15}, {139, 142, 149}, {0, 0}},
            {{0, 11, 1, 2}, {145, 135, 136}, {0, 0}},
            {{0, 24, 7, 20}, {123, 141, 125}, {0, 0}},
            {{0, 25, 14, 18}, {127, 148, 152}, {0, 0}},
            {{0, 18, 22, 25}, {152, 113, 127}, {0, 0}},
            {{0, 18, 14, 12}, {152, 148, 146}, {0, 0}},
            {{0, 6, 19, 13}, {140, 153, 147}, {0, 0}},
            {{0, 22, 18, 19}, {113, 152, 153}, {0, 0}},
            {{0, 21, 0, 4}, {126, 134, 138}, {0, 0}},
            {{0, 23, 0, 21}, {114, 134, 126}, {0, 0}},
        },
        .prims07 = {
            {{19, 18, 9, 13}, {147, 143, 152, 153}},
            {{1, 11, 8, 5}, {139, 142, 145, 135}},
            {{4, 5, 15, 21}, {126, 149, 139, 138}},
            {{4, 3, 1, 5}, {139, 135, 137, 138}},
            {{4, 0, 7, 3}, {137, 141, 134, 138}},
            {{20, 7, 0, 23}, {114, 134, 141, 125}},
        },
        .prims08 = {
            {{0, 14, 25, 21}, {156, 127, 126}, {160, 131, 130}, {{227, 250}, {226, 248}, {238, 248}}, 0x20, 0},
            {{0, 21, 15, 14}, {126, 157, 156}, {130, 161, 160}, {{238, 248}, {238, 250}, {227, 250}}, 0x20, 0},
            {{0, 14, 15, 10}, {156, 157, 154}, {160, 161, 158}, {{227, 250}, {238, 253}, {238, 250}}, 0x20, 0},
            {{0, 12, 14, 10}, {155, 156, 154}, {159, 160, 158}, {{225, 253}, {227, 250}, {238, 253}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {501, -10866, 284}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 162, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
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
            {5792, -1097, -727, 0}, {4493, -686, 3823, 0},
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
            {{0, 6, 25, 7}, 203, {0, 0}},
        },
        .prims01 = {
            {{7, 19, 18, 6}, 203, {0, 0}},
            {{0, 17, 23, 26}, 203, {0, 0}},
            {{10, 8, 17, 0}, 203, {0, 0}},
            {{23, 18, 19, 26}, 203, {0, 0}},
        },
        .prims04 = {
            {{0, 3, 1, 27}, {175, 173, 197}, {0, 0}, {{221, 25}, {230, 41}, {255, 27}}, 0x00, 3},
            {{0, 20, 14, 15}, {192, 186, 187}, {0, 0}, {{224, 47}, {236, 37}, {255, 63}}, 0x00, 3},
            {{0, 15, 14, 27}, {187, 186, 197}, {0, 0}, {{255, 63}, {236, 37}, {254, 28}}, 0x00, 3},
            {{0, 1, 11, 16}, {173, 183, 188}, {0, 0}, {{230, 41}, {223, 58}, {255, 63}}, 0x00, 3},
            {{0, 16, 11, 12}, {188, 183, 184}, {0, 0}, {{255, 63}, {223, 58}, {225, 98}}, 0x00, 3},
            {{0, 1, 3, 11}, {173, 175, 183}, {0, 0}, {{230, 41}, {221, 25}, {223, 58}}, 0x00, 3},
            {{0, 20, 5, 14}, {192, 177, 186}, {0, 0}, {{224, 47}, {222, 22}, {236, 37}}, 0x00, 3},
            {{0, 27, 14, 5}, {197, 186, 177}, {0, 0}, {{255, 28}, {236, 37}, {222, 22}}, 0x00, 3},
            {{0, 27, 1, 16}, {197, 173, 188}, {0, 0}, {{255, 27}, {230, 41}, {255, 63}}, 0x00, 3},
            {{0, 16, 15, 27}, {188, 187, 197}, {0, 0}, {{255, 63}, {255, 63}, {255, 27}}, 0x00, 3},
            {{0, 27, 24, 3}, {197, 194, 175}, {0, 0}, {{254, 27}, {221, 16}, {221, 25}}, 0x00, 3},
            {{0, 5, 24, 27}, {177, 194, 197}, {0, 0}, {{222, 22}, {221, 16}, {255, 28}}, 0x00, 3},
            {{0, 15, 28, 20}, {187, 198, 192}, {0, 0}, {{255, 63}, {227, 91}, {224, 47}}, 0x00, 3},
        },
        .prims05 = {
            {{8, 10, 2, 9}, {181, 174, 182, 180}, {{228, 136}, {229, 128}, {210, 128}, {210, 136}}, 0x00, 3, {0, 0}},
            {{7, 5, 20, 19}, {191, 192, 177, 179}, {{210, 44}, {224, 47}, {222, 22}, {210, 22}}, 0x00, 3, {0, 0}},
            {{24, 5, 7, 25}, {195, 179, 177, 194}, {{210, 16}, {210, 22}, {222, 22}, {221, 16}}, 0x00, 3, {0, 0}},
            {{17, 8, 9, 13}, {185, 181, 180, 189}, {{227, 128}, {228, 136}, {210, 136}, {210, 129}}, 0x00, 3, {0, 0}},
            {{4, 2, 10, 0}, {172, 182, 174, 176}, {{210, 114}, {210, 128}, {229, 128}, {228, 114}}, 0x00, 3, {0, 0}},
            {{20, 28, 26, 19}, {191, 196, 198, 192}, {{210, 44}, {210, 90}, {227, 91}, {224, 47}}, 0x00, 3, {0, 0}},
            {{3, 24, 25, 6}, {178, 195, 194, 175}, {{210, 25}, {210, 16}, {221, 16}, {221, 25}}, 0x00, 3, {0, 0}},
            {{11, 18, 23, 12}, {184, 193, 190, 183}, {{225, 98}, {210, 98}, {210, 57}, {223, 58}}, 0x00, 3, {0, 0}},
            {{28, 4, 0, 26}, {196, 172, 176, 198}, {{210, 90}, {210, 114}, {228, 114}, {227, 91}}, 0x00, 3, {0, 0}},
            {{6, 18, 11, 3}, {175, 183, 190, 178}, {{221, 25}, {223, 58}, {210, 57}, {210, 25}}, 0x00, 3, {0, 0}},
            {{12, 23, 17, 13}, {185, 189, 193, 184}, {{227, 128}, {210, 129}, {210, 98}, {225, 98}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 21, 22, 30}, {169, 170, 142}, {0, 0}},
            {{0, 21, 33, 29}, {169, 145, 151}, {0, 0}},
            {{0, 28, 29, 36}, {171, 151, 150}, {0, 0}},
            {{0, 2, 4, 36}, {162, 163, 150}, {0, 0}},
            {{0, 32, 30, 22}, {154, 142, 170}, {0, 0}},
            {{0, 34, 13, 31}, {155, 166, 143}, {0, 0}},
            {{0, 13, 9, 31}, {166, 164, 143}, {0, 0}},
            {{0, 9, 2, 35}, {164, 162, 147}, {0, 0}},
            {{0, 31, 9, 35}, {143, 164, 147}, {0, 0}},
            {{0, 30, 33, 21}, {142, 145, 169}, {0, 0}},
            {{0, 36, 35, 2}, {150, 147, 162}, {0, 0}},
            {{0, 36, 4, 28}, {150, 163, 171}, {0, 0}},
            {{0, 28, 15, 21}, {171, 167, 169}, {0, 0}},
            {{0, 12, 32, 22}, {165, 154, 170}, {0, 0}},
            {{0, 22, 16, 12}, {170, 168, 165}, {0, 0}},
            {{0, 29, 28, 21}, {151, 171, 169}, {0, 0}},
        },
        .prims07 = {
            {{16, 22, 21, 15}, {167, 169, 170, 168}},
        },
        .prims08 = {
            {{0, 32, 12, 13}, {154, 199, 200}, {158, 201, 202}, {{238, 251}, {239, 253}, {224, 253}}, 0x20, 0},
            {{0, 13, 34, 32}, {200, 155, 154}, {202, 159, 158}, {{224, 253}, {225, 251}, {238, 251}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {230, -15345, 1431}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 204, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 7,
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
            BAG2_COPY_IN(525, 20), BAG2_COPY_IN(512, 21), BAG2_COPY_IN(513, 22),
            BAG2_COPY_IN(514, 23), BAG2_COPY_IN(523, 24), BAG2_COPY_IN(515, 25),
            BAG2_COPY_IN(516, 26),
        },
        .prims06 = {
            {{0, 18, 9, 12}, {222, 213, 216}, {0, 0}},
            {{0, 6, 16, 13}, {210, 220, 217}, {0, 0}},
            {{0, 26, 6, 19}, {94, 210, 223}, {0, 0}},
            {{0, 24, 2, 6}, {101, 206, 210}, {0, 0}},
            {{0, 11, 17, 2}, {215, 221, 206}, {0, 0}},
            {{0, 22, 26, 19}, {91, 94, 223}, {0, 0}},
            {{0, 24, 7, 3}, {101, 211, 207}, {0, 0}},
            {{0, 10, 8, 15}, {214, 212, 219}, {0, 0}},
            {{0, 6, 26, 24}, {210, 94, 101}, {0, 0}},
            {{0, 6, 17, 16}, {210, 221, 220}, {0, 0}},
            {{0, 3, 1, 2}, {207, 205, 206}, {0, 0}},
            {{0, 17, 6, 2}, {221, 210, 206}, {0, 0}},
            {{0, 24, 3, 2}, {101, 207, 206}, {0, 0}},
            {{0, 15, 8, 5}, {219, 212, 209}, {0, 0}},
            {{0, 2, 1, 11}, {206, 205, 215}, {0, 0}},
            {{0, 20, 7, 24}, {103, 211, 101}, {0, 0}},
            {{0, 18, 14, 25}, {222, 218, 105}, {0, 0}},
            {{0, 25, 22, 18}, {105, 91, 222}, {0, 0}},
            {{0, 12, 14, 18}, {216, 218, 222}, {0, 0}},
            {{0, 13, 19, 6}, {217, 223, 210}, {0, 0}},
            {{0, 19, 18, 22}, {223, 222, 91}, {0, 0}},
            {{0, 4, 0, 21}, {208, 204, 104}, {0, 0}},
            {{0, 21, 0, 23}, {104, 204, 92}, {0, 0}},
        },
        .prims07 = {
            {{19, 13, 9, 18}, {222, 213, 217, 223}},
            {{1, 5, 8, 11}, {215, 212, 209, 205}},
            {{4, 21, 15, 5}, {209, 219, 104, 208}},
            {{4, 5, 1, 3}, {207, 205, 209, 208}},
            {{4, 3, 7, 0}, {204, 211, 207, 208}},
            {{20, 23, 0, 7}, {211, 204, 92, 103}},
        },
        .prims08 = {
            {{0, 21, 25, 14}, {104, 105, 226}, {108, 109, 230}, {{238, 248}, {226, 248}, {227, 250}}, 0x20, 0},
            {{0, 14, 15, 21}, {226, 227, 104}, {230, 231, 108}, {{227, 250}, {238, 250}, {238, 248}}, 0x20, 0},
            {{0, 10, 15, 14}, {224, 227, 226}, {228, 231, 230}, {{238, 250}, {238, 253}, {227, 250}}, 0x20, 0},
            {{0, 10, 14, 12}, {224, 226, 225}, {228, 230, 229}, {{238, 253}, {227, 250}, {225, 253}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {501, -10866, -284}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 232, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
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
            {5792, -1097, 727, 0}, {4493, -686, -3823, 0},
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
            {{0, 7, 25, 6}, 273, {0, 0}},
        },
        .prims01 = {
            {{7, 6, 18, 19}, 273, {0, 0}},
            {{0, 26, 23, 17}, 273, {0, 0}},
            {{10, 0, 17, 8}, 273, {0, 0}},
            {{23, 26, 19, 18}, 273, {0, 0}},
        },
        .prims04 = {
            {{0, 27, 1, 3}, {267, 243, 245}, {0, 0}, {{255, 27}, {230, 41}, {221, 25}}, 0x00, 3},
            {{0, 15, 14, 20}, {257, 256, 262}, {0, 0}, {{255, 63}, {236, 37}, {224, 47}}, 0x00, 3},
            {{0, 27, 14, 15}, {267, 256, 257}, {0, 0}, {{254, 28}, {236, 37}, {255, 63}}, 0x00, 3},
            {{0, 16, 11, 1}, {258, 253, 243}, {0, 0}, {{255, 63}, {223, 58}, {230, 41}}, 0x00, 3},
            {{0, 12, 11, 16}, {254, 253, 258}, {0, 0}, {{225, 98}, {223, 58}, {255, 63}}, 0x00, 3},
            {{0, 11, 3, 1}, {253, 245, 243}, {0, 0}, {{223, 58}, {221, 25}, {230, 41}}, 0x00, 3},
            {{0, 14, 5, 20}, {256, 247, 262}, {0, 0}, {{236, 37}, {222, 22}, {224, 47}}, 0x00, 3},
            {{0, 5, 14, 27}, {247, 256, 267}, {0, 0}, {{222, 22}, {236, 37}, {255, 28}}, 0x00, 3},
            {{0, 16, 1, 27}, {258, 243, 267}, {0, 0}, {{255, 63}, {230, 41}, {255, 27}}, 0x00, 3},
            {{0, 27, 15, 16}, {267, 257, 258}, {0, 0}, {{255, 27}, {255, 63}, {255, 63}}, 0x00, 3},
            {{0, 3, 24, 27}, {245, 264, 267}, {0, 0}, {{221, 25}, {221, 16}, {254, 27}}, 0x00, 3},
            {{0, 27, 24, 5}, {267, 264, 247}, {0, 0}, {{255, 28}, {221, 16}, {222, 22}}, 0x00, 3},
            {{0, 20, 28, 15}, {262, 268, 257}, {0, 0}, {{224, 47}, {227, 91}, {255, 63}}, 0x00, 3},
        },
        .prims05 = {
            {{8, 9, 2, 10}, {252, 244, 251, 250}, {{210, 128}, {229, 128}, {228, 136}, {210, 136}}, 0x00, 3, {0, 0}},
            {{7, 19, 20, 5}, {247, 262, 261, 249}, {{222, 22}, {224, 47}, {210, 44}, {210, 22}}, 0x00, 3, {0, 0}},
            {{24, 25, 7, 5}, {247, 249, 265, 264}, {{222, 22}, {210, 22}, {210, 16}, {221, 16}}, 0x00, 3, {0, 0}},
            {{17, 13, 9, 8}, {250, 251, 255, 259}, {{210, 136}, {228, 136}, {227, 128}, {210, 129}}, 0x00, 3, {0, 0}},
            {{4, 0, 10, 2}, {244, 252, 242, 246}, {{229, 128}, {210, 128}, {210, 114}, {228, 114}}, 0x00, 3, {0, 0}},
            {{20, 19, 26, 28}, {268, 266, 261, 262}, {{227, 91}, {210, 90}, {210, 44}, {224, 47}}, 0x00, 3, {0, 0}},
            {{3, 6, 25, 24}, {264, 265, 248, 245}, {{221, 16}, {210, 16}, {210, 25}, {221, 25}}, 0x00, 3, {0, 0}},
            {{11, 12, 23, 18}, {260, 263, 254, 253}, {{210, 57}, {210, 98}, {225, 98}, {223, 58}}, 0x00, 3, {0, 0}},
            {{28, 26, 0, 4}, {246, 242, 266, 268}, {{228, 114}, {210, 114}, {210, 90}, {227, 91}}, 0x00, 3, {0, 0}},
            {{6, 3, 11, 18}, {260, 253, 245, 248}, {{210, 57}, {223, 58}, {221, 25}, {210, 25}}, 0x00, 3, {0, 0}},
            {{12, 13, 17, 23}, {263, 259, 255, 254}, {{210, 98}, {210, 129}, {227, 128}, {225, 98}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 30, 22, 21}, {212, 240, 239}, {0, 0}},
            {{0, 29, 33, 21}, {221, 215, 239}, {0, 0}},
            {{0, 36, 29, 28}, {220, 221, 241}, {0, 0}},
            {{0, 36, 4, 2}, {220, 233, 232}, {0, 0}},
            {{0, 22, 30, 32}, {240, 212, 224}, {0, 0}},
            {{0, 31, 13, 34}, {213, 236, 225}, {0, 0}},
            {{0, 31, 9, 13}, {213, 234, 236}, {0, 0}},
            {{0, 35, 2, 9}, {217, 232, 234}, {0, 0}},
            {{0, 35, 9, 31}, {217, 234, 213}, {0, 0}},
            {{0, 21, 33, 30}, {239, 215, 212}, {0, 0}},
            {{0, 2, 35, 36}, {232, 217, 220}, {0, 0}},
            {{0, 28, 4, 36}, {241, 233, 220}, {0, 0}},
            {{0, 21, 15, 28}, {239, 237, 241}, {0, 0}},
            {{0, 22, 32, 12}, {240, 224, 235}, {0, 0}},
            {{0, 12, 16, 22}, {235, 238, 240}, {0, 0}},
            {{0, 21, 28, 29}, {239, 241, 221}, {0, 0}},
        },
        .prims07 = {
            {{16, 15, 21, 22}, {240, 239, 237, 238}},
        },
        .prims08 = {
            {{0, 13, 12, 32}, {270, 269, 224}, {272, 271, 228}, {{224, 253}, {239, 253}, {238, 251}}, 0x20, 0},
            {{0, 32, 34, 13}, {224, 225, 270}, {228, 229, 272}, {{238, 251}, {225, 251}, {224, 253}}, 0x20, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {230, -15345, -1431}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 8, .normal_base = 274, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 0,
            .prim_count = {[6] = 1, [7] = 1, [8] = 1},
            .bbox = {
                {-1454, 2052, -2604, 0}, {1454, 6975, 4383, 0}, {-1543, 2052, -2375, 0},
                {1304, 2052, -2797, 0}, {-528, 2052, 4461, 0}, {-1543, 6975, -2375, 0},
            },
        },
        .vertices = {
            {472, 6121, -2138, 0}, {-1455, 6975, -1781, 0}, {1455, 6975, -1781, 0},
            {-472, 6121, -2138, 0}, {0, 2927, -2604, 0}, {0, 2052, 4383, 0}, {-697, 5921, 2970, 0},
            {697, 5921, 2970, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 1}, {
            {0, 1406, 3847, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 1}, {
            {0, 1406, 3847, 0},
        } },
        .group2 = { {{234, 172, 28, 0}, 3}, {
            {0, 1094, -3947, 0}, {0, 1579, -3779, 0}, {0, 592, -4053, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(5, 2053), BAG2_COPY_OUT(6, 2054), BAG2_COPY_OUT(7, 2055),
            BAG2_COPY_OUT(4, 2052), BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(1, 2049),
            BAG2_COPY_OUT(2, 2050), BAG2_COPY_OUT(0, 2048),
        },
        .prims06 = {
            {{0, 4, 0, 3}, {278, 276, 276}, {0, 0}},
        },
        .prims07 = {
            {{3, 0, 2, 1}, {277, 277, 276, 276}},
        },
        .prims08 = {
            {{0, 7, 5, 6}, {274, 274, 274}, {275, 275, 275}, {{39, 6}, {34, 31}, {29, 6}}, 0x00, 13},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2664, -39}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 18, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 279, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 11,
            .prim_count = {[6] = 23, [7] = 1, [8] = 3},
            .bbox = {
                {0, -5215, -2821, 0}, {5788, 3659, 4744, 0}, {0, -5215, 4744, 0},
                {0, -5215, -2821, 0}, {5788, -5215, 4744, 0}, {0, 3659, 4744, 0},
            },
        },
        .vertices = {
            {5158, 54, -953, 0}, {4537, 1443, -609, 0}, {4929, 1159, 3433, 0},
            {4783, -872, -692, 0}, {5451, -1283, 1114, 0}, {5789, -1504, 2849, 0},
            {3908, 3444, 1970, 0}, {3916, 2832, 121, 0}, {2346, -771, 4745, 0},
            {3901, 2941, 3370, 0}, {1631, 2422, 4001, 0}, {3574, -1630, -2479, 0},
            {2681, 2956, -74, 0}, {2987, 3659, 2279, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 14}, {
            {2910, -125, -2880, 0}, {1287, 1868, -3410, 0}, {1631, 359, 3740, 0},
            {3581, -965, -1738, 0}, {3885, -881, -952, 0}, {2865, -808, 2814, 0},
            {973, 3979, 38, 0}, {830, 3135, -2502, 0}, {476, 220, 4062, 0}, {906, 2486, 3127, 0},
            {-132, 1923, 3614, 0}, {2107, 140, -3510, 0}, {650, 3497, -2030, 0},
            {861, 3724, 1472, 0},
        } },
        .group1 = { {{234, 172, 28, 0}, 1}, {
            {2107, 140, -3510, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 1}, {
            {2107, 140, -3510, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(12, 2316), BAG2_COPY_OUT(13, 2317), BAG2_COPY_OUT(6, 2310),
            BAG2_COPY_OUT(9, 2313), BAG2_COPY_OUT(2, 2306), BAG2_COPY_OUT(5, 2309),
            BAG2_COPY_OUT(4, 2308), BAG2_COPY_OUT(3, 2307), BAG2_COPY_OUT(0, 2304),
            BAG2_COPY_OUT(1, 2305), BAG2_COPY_OUT(7, 2311),
        },
        .copy_in = {
            BAG2_COPY_IN(2049, 14), BAG2_COPY_IN(2051, 15), BAG2_COPY_IN(2052, 16),
            BAG2_COPY_IN(260, 17), BAG2_COPY_IN(261, 18), BAG2_COPY_IN(262, 19),
            BAG2_COPY_IN(2053, 20), BAG2_COPY_IN(264, 21), BAG2_COPY_IN(265, 22),
            BAG2_COPY_IN(2054, 23), BAG2_COPY_IN(258, 24),
        },
        .prims06 = {
            {{0, 21, 8, 5}, {85, 287, 284}, {0, 0}},
            {{0, 1, 7, 23}, {280, 286, 274}, {0, 0}},
            {{0, 2, 8, 9}, {281, 287, 288}, {0, 0}},
            {{0, 23, 7, 12}, {274, 286, 291}, {0, 0}},
            {{0, 19, 16, 8}, {83, 278, 287}, {0, 0}},
            {{0, 24, 3, 11}, {79, 282, 290}, {0, 0}},
            {{0, 24, 22, 4}, {79, 86, 283}, {0, 0}},
            {{0, 5, 8, 2}, {284, 287, 281}, {0, 0}},
            {{0, 5, 22, 21}, {284, 86, 85}, {0, 0}},
            {{0, 9, 10, 13}, {288, 289, 292}, {0, 0}},
            {{0, 22, 5, 4}, {86, 284, 283}, {0, 0}},
            {{0, 11, 1, 23}, {290, 280, 274}, {0, 0}},
            {{0, 9, 8, 10}, {288, 287, 289}, {0, 0}},
            {{0, 10, 8, 16}, {289, 287, 278}, {0, 0}},
            {{0, 13, 10, 14}, {292, 289, 277}, {0, 0}},
            {{0, 24, 4, 3}, {79, 283, 282}, {0, 0}},
            {{0, 11, 3, 0}, {290, 282, 279}, {0, 0}},
            {{0, 11, 18, 24}, {290, 82, 79}, {0, 0}},
            {{0, 11, 0, 1}, {290, 279, 280}, {0, 0}},
            {{0, 14, 10, 15}, {277, 289, 276}, {0, 0}},
            {{0, 6, 9, 13}, {285, 288, 292}, {0, 0}},
            {{0, 16, 15, 10}, {278, 276, 289}, {0, 0}},
            {{0, 8, 21, 19}, {287, 85, 83}, {0, 0}},
        },
        .prims07 = {
            {{6, 13, 12, 7}, {286, 291, 292, 285}},
        },
        .prims08 = {
            {{0, 17, 18, 20}, {81, 82, 274}, {88, 89, 275}, {{34, 48}, {18, 48}, {34, 31}}, 0x00, 13},
            {{0, 18, 11, 20}, {82, 293, 274}, {89, 294, 275}, {{18, 48}, {11, 31}, {34, 31}}, 0x00, 13},
            {{0, 23, 20, 11}, {274, 274, 293}, {275, 275, 294}, {{28, 7}, {34, 31}, {11, 31}}, 0x00, 13},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 3699, 1562}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 295, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 11,
            .prim_count = {[6] = 25, [8] = 3},
            .bbox = {
                {0, -5215, -4744, 0}, {5788, 3659, 2821, 0}, {0, -5215, 2821, 0},
                {0, -5215, -4744, 0}, {5788, -5215, 2821, 0}, {0, 3659, 2821, 0},
            },
        },
        .vertices = {
            {4537, 1443, 609, 0}, {4929, 1159, -3433, 0}, {3574, -1630, 2479, 0},
            {3908, 3444, -1970, 0}, {1631, 2422, -4001, 0}, {2681, 2956, 74, 0},
            {5451, -1283, -1114, 0}, {2346, -771, -4745, 0}, {4783, -872, 692, 0},
            {2987, 3659, -2279, 0}, {3916, 2832, -121, 0}, {3901, 2941, -3370, 0},
            {5789, -1504, -2849, 0}, {5158, 54, 953, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 14}, {
            {1287, 1868, 3410, 0}, {1631, 359, -3740, 0}, {2107, 140, 3510, 0}, {938, 3987, -23, 0},
            {-132, 1923, -3614, 0}, {671, 3498, 2022, 0}, {3885, -881, 952, 0},
            {476, 220, -4062, 0}, {3581, -965, 1738, 0}, {818, 3908, -915, 0}, {758, 3364, 2210, 0},
            {906, 2486, -3127, 0}, {2865, -808, -2814, 0}, {2910, -125, 2880, 0},
        } },
        .group1 = { {{234, 172, 28, 0}, 1}, {
            {2107, 140, 3510, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 1}, {
            {2107, 140, 3510, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(5, 2565), BAG2_COPY_OUT(9, 2569), BAG2_COPY_OUT(3, 2563),
            BAG2_COPY_OUT(11, 2571), BAG2_COPY_OUT(1, 2561), BAG2_COPY_OUT(12, 2572),
            BAG2_COPY_OUT(6, 2566), BAG2_COPY_OUT(8, 2568), BAG2_COPY_OUT(13, 2573),
            BAG2_COPY_OUT(0, 2560), BAG2_COPY_OUT(10, 2570),
        },
        .copy_in = {
            BAG2_COPY_IN(256, 14), BAG2_COPY_IN(2048, 15), BAG2_COPY_IN(2050, 16),
            BAG2_COPY_IN(2052, 17), BAG2_COPY_IN(260, 18), BAG2_COPY_IN(262, 19),
            BAG2_COPY_IN(2053, 20), BAG2_COPY_IN(257, 21), BAG2_COPY_IN(263, 22),
            BAG2_COPY_IN(2055, 23), BAG2_COPY_IN(259, 24),
        },
        .prims06 = {
            {{0, 9, 11, 3}, {304, 306, 298}, {0, 0}},
            {{0, 5, 9, 10}, {300, 304, 305}, {0, 0}},
            {{0, 21, 24, 2}, {78, 80, 297}, {0, 0}},
            {{0, 2, 0, 13}, {297, 295, 308}, {0, 0}},
            {{0, 13, 8, 2}, {308, 303, 297}, {0, 0}},
            {{0, 5, 10, 23}, {300, 305, 274}, {0, 0}},
            {{0, 6, 12, 22}, {301, 307, 84}, {0, 0}},
            {{0, 4, 7, 11}, {299, 302, 306}, {0, 0}},
            {{0, 6, 22, 21}, {301, 84, 78}, {0, 0}},
            {{0, 23, 10, 0}, {274, 305, 295}, {0, 0}},
            {{0, 11, 7, 1}, {306, 302, 296}, {0, 0}},
            {{0, 12, 7, 14}, {307, 302, 77}, {0, 0}},
            {{0, 8, 6, 21}, {303, 301, 78}, {0, 0}},
            {{0, 7, 17, 19}, {302, 278, 83}, {0, 0}},
            {{0, 14, 22, 12}, {77, 84, 307}, {0, 0}},
            {{0, 15, 4, 16}, {276, 299, 277}, {0, 0}},
            {{0, 16, 4, 9}, {277, 299, 304}, {0, 0}},
            {{0, 4, 15, 17}, {299, 276, 278}, {0, 0}},
            {{0, 9, 4, 11}, {304, 299, 306}, {0, 0}},
            {{0, 2, 8, 21}, {297, 303, 78}, {0, 0}},
            {{0, 3, 10, 9}, {298, 305, 304}, {0, 0}},
            {{0, 1, 7, 12}, {296, 302, 307}, {0, 0}},
            {{0, 23, 0, 2}, {274, 295, 297}, {0, 0}},
            {{0, 17, 7, 4}, {278, 302, 299}, {0, 0}},
            {{0, 19, 14, 7}, {83, 77, 302}, {0, 0}},
        },
        .prims08 = {
            {{0, 18, 20, 24}, {81, 274, 80}, {88, 275, 87}, {{34, 48}, {34, 31}, {49, 48}}, 0x00, 13},
            {{0, 20, 2, 24}, {274, 309, 80}, {275, 310, 87}, {{34, 31}, {56, 31}, {49, 48}}, 0x00, 13},
            {{0, 2, 20, 23}, {309, 274, 274}, {310, 275, 275}, {{56, 31}, {34, 31}, {39, 7}}, 0x00, 13},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3699, 1562}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 311, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 8,
            .prim_count = {[6] = 31, [7] = 12},
            .bbox = {
                {-2987, -1063, -2115, 0}, {2987, 2011, 2867, 0}, {-2987, -1063, -2115, 0},
                {2987, -1063, -2115, 0}, {-2987, -1063, 2867, 0}, {-2987, 2011, -2115, 0},
            },
        },
        .vertices = {
            {422, 988, 2068, 0}, {0, 1715, -1255, 0}, {-1042, 234, -1173, 0}, {-969, 1842, -747, 0},
            {-1589, 2011, 114, 0}, {1589, 2011, 114, 0}, {-422, 988, 2068, 0}, {674, -507, 2680, 0},
            {-674, -507, 2680, 0}, {-512, -736, 1955, 0}, {-1043, 1247, 1329, 0},
            {-2732, 960, -1005, 0}, {-1403, 642, -1895, 0}, {1042, 234, -1173, 0},
            {0, 234, -1703, 0}, {-1883, 99, -81, 0}, {0, -959, 1753, 0}, {969, 1842, -747, 0},
            {1403, 642, -1895, 0}, {512, -736, 1955, 0}, {-2430, 266, 1450, 0},
            {2732, 960, -1005, 0}, {2430, 266, 1450, 0}, {1883, 99, -81, 0}, {1043, 1247, 1329, 0},
            {-1309, -421, 1104, 0}, {1309, -421, 1104, 0}, {0, -651, 2868, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 19}, {
            {-1060, 3769, -1204, 0}, {915, 2445, 3156, 0}, {-915, 2445, 3156, 0},
            {860, 3588, 1779, 0}, {-1211, 3683, -1320, 0}, {188, 4089, -151, 0},
            {1060, 3769, -1204, 0}, {0, 4096, -32, 0}, {-152, 4033, 696, 0}, {0, 2107, 3512, 0},
            {-160, 3879, -1306, 0}, {-860, 3588, 1779, 0}, {-837, 3693, 1562, 0},
            {1211, 3683, -1320, 0}, {837, 3693, 1562, 0}, {152, 4033, 696, 0},
            {-1084, 3371, 2058, 0}, {1084, 3371, 2058, 0}, {0, 1940, 3607, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 19}, {
            {1790, -963, 3556, 0}, {0, 1158, -3929, 0}, {-1060, 3769, -1204, 0},
            {-2557, 928, -3063, 0}, {-4031, 654, -320, 0}, {4031, 654, -320, 0},
            {-1790, -963, 3556, 0}, {860, 3588, 1779, 0}, {-2481, 291, 3246, 0},
            {1060, 3769, -1204, 0}, {0, 4096, -32, 0}, {-152, 4033, 696, 0}, {0, 2107, 3512, 0},
            {2557, 928, -3063, 0}, {-860, 3588, 1779, 0}, {152, 4033, 696, 0}, {2481, 291, 3246, 0},
            {-1084, 3371, 2058, 0}, {1084, 3371, 2058, 0},
        } },
        .group2 = { {{0, 0, 0, 0}, 5}, {
            {0, 1158, -3929, 0}, {-2557, 928, -3063, 0}, {-4031, 654, -320, 0},
            {4031, 654, -320, 0}, {2557, 928, -3063, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 2822), BAG2_COPY_OUT(10, 2826), BAG2_COPY_OUT(4, 2820),
            BAG2_COPY_OUT(3, 2819), BAG2_COPY_OUT(1, 2817), BAG2_COPY_OUT(17, 2833),
            BAG2_COPY_OUT(5, 2821), BAG2_COPY_OUT(24, 2840), BAG2_COPY_OUT(0, 2816),
        },
        .copy_in = {
            BAG2_COPY_IN(2569, 28), BAG2_COPY_IN(2049, 29), BAG2_COPY_IN(2050, 30),
            BAG2_COPY_IN(2317, 31), BAG2_COPY_IN(2565, 32), BAG2_COPY_IN(2055, 33),
            BAG2_COPY_IN(2054, 34), BAG2_COPY_IN(2316, 35),
        },
        .prims06 = {
            {{0, 30, 28, 21}, {277, 304, 324}, {0, 0}},
            {{0, 11, 29, 12}, {315, 277, 316}, {0, 0}},
            {{0, 21, 22, 23}, {324, 325, 326}, {0, 0}},
            {{0, 20, 11, 15}, {323, 315, 319}, {0, 0}},
            {{0, 14, 2, 12}, {318, 311, 316}, {0, 0}},
            {{0, 32, 33, 7}, {300, 274, 312}, {0, 0}},
            {{0, 31, 29, 11}, {292, 277, 315}, {0, 0}},
            {{0, 10, 16, 9}, {338, 342, 337}, {0, 0}},
            {{0, 28, 32, 22}, {304, 300, 325}, {0, 0}},
            {{0, 18, 13, 14}, {321, 317, 318}, {0, 0}},
            {{0, 29, 30, 18}, {277, 277, 321}, {0, 0}},
            {{0, 8, 34, 35}, {313, 274, 291}, {0, 0}},
            {{0, 6, 16, 10}, {336, 342, 338}, {0, 0}},
            {{0, 6, 0, 16}, {336, 330, 342}, {0, 0}},
            {{0, 18, 14, 12}, {321, 318, 316}, {0, 0}},
            {{0, 34, 8, 27}, {274, 313, 329}, {0, 0}},
            {{0, 31, 11, 20}, {292, 315, 323}, {0, 0}},
            {{0, 16, 0, 24}, {342, 330, 346}, {0, 0}},
            {{0, 19, 16, 24}, {344, 342, 346}, {0, 0}},
            {{0, 26, 23, 22}, {328, 326, 325}, {0, 0}},
            {{0, 26, 19, 24}, {348, 344, 346}, {0, 0}},
            {{0, 10, 9, 25}, {338, 337, 347}, {0, 0}},
            {{0, 20, 15, 25}, {323, 319, 327}, {0, 0}},
            {{0, 27, 7, 33}, {329, 312, 274}, {0, 0}},
            {{0, 33, 34, 27}, {274, 274, 329}, {0, 0}},
            {{0, 35, 20, 8}, {291, 323, 313}, {0, 0}},
            {{0, 7, 22, 32}, {312, 325, 300}, {0, 0}},
            {{0, 20, 35, 31}, {323, 291, 292}, {0, 0}},
            {{0, 22, 21, 28}, {325, 324, 304}, {0, 0}},
            {{0, 21, 18, 30}, {324, 321, 277}, {0, 0}},
            {{0, 18, 12, 29}, {321, 316, 277}, {0, 0}},
        },
        .prims07 = {
            {{9, 8, 20, 25}, {327, 323, 313, 314}},
            {{19, 7, 27, 16}, {320, 329, 312, 322}},
            {{1, 3, 2, 14}, {340, 332, 333, 331}},
            {{1, 14, 13, 17}, {343, 339, 340, 331}},
            {{17, 13, 23, 5}, {335, 345, 339, 343}},
            {{9, 16, 27, 8}, {313, 329, 320, 314}},
            {{25, 15, 4, 10}, {338, 334, 341, 347}},
            {{3, 4, 15, 2}, {332, 341, 334, 333}},
            {{2, 15, 11, 12}, {316, 315, 319, 311}},
            {{19, 26, 22, 7}, {312, 325, 328, 322}},
            {{26, 24, 5, 23}, {345, 335, 346, 348}},
            {{13, 18, 21, 23}, {326, 324, 321, 317}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 6985, 334}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 146, .normal_base = 354, .group_count_a = 13, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 9,
            .prim_count = {[4] = 14, [5] = 15, [6] = 133, [7] = 20, [8] = 74, [9] = 4},
            .bbox = {
                {-3442, -1587, -3648, 0}, {3442, 7131, 4023, 0}, {-4931, -1587, 28, 0},
                {-120, -1587, -5024, 0}, {123, -1587, 4841, 0}, {-4931, 7131, 28, 0},
            },
        },
        .vertices = {
            {-3442, 2831, -1202, 0}, {-3308, 3272, -753, 0}, {-1327, 6468, 907, 0},
            {-2092, 1302, 2307, 0}, {-1781, 3549, 2811, 0}, {-904, 2040, 3331, 0},
            {2725, 5142, -729, 0}, {1327, 6468, 907, 0}, {646, 5612, 2488, 0}, {1410, 978, 2917, 0},
            {1781, 3549, 2811, 0}, {0, 6462, 1614, 0}, {196, 478, 3744, 0}, {-646, 5612, 2488, 0},
            {609, 185, -2260, 0}, {2349, 4760, 1219, 0}, {2051, 5406, 1162, 0},
            {-1052, 23, 2364, 0}, {1788, 3706, 2263, 0}, {-2290, 2565, 1269, 0},
            {-1973, 1302, 2135, 0}, {-645, 676, 2752, 0}, {-1410, 978, 2917, 0},
            {-198, 505, 2911, 0}, {-426, 973, 2993, 0}, {-1758, 2287, 3026, 0},
            {1973, 1302, 2135, 0}, {632, 4205, 3066, 0}, {305, 2731, 3410, 0}, {426, 973, 2993, 0},
            {904, 2040, 3331, 0}, {0, 25, 3006, 0}, {0, 262, 2933, 0}, {-2250, 1234, 1669, 0},
            {-305, 84, 3012, 0}, {321, -396, 2799, 0}, {218, -523, 2597, 0}, {310, 732, 4024, 0},
            {645, 676, 2752, 0}, {305, 84, 3012, 0}, {198, 505, 2911, 0}, {485, -1395, 2468, 0},
            {0, -117, 2787, 0}, {-321, -396, 2799, 0}, {-310, 732, 4024, 0}, {-152, 2776, 3085, 0},
            {-305, 2731, 3410, 0}, {-196, 478, 3744, 0}, {-485, -1395, 2468, 0},
            {-218, -523, 2597, 0}, {-2051, 5406, 1162, 0}, {1052, 23, 2364, 0},
            {-1788, 3706, 2263, 0}, {2290, 2565, 1269, 0}, {-2725, 5142, -729, 0},
            {2366, 1829, 1473, 0}, {-2366, 1829, 1473, 0}, {544, 1241, 3033, 0},
            {-544, 1241, 3033, 0}, {-1589, -70, 2024, 0}, {3442, 2831, -1202, 0},
            {3308, 3272, -753, 0}, {2047, -247, -25, 0}, {1359, -987, 1084, 0},
            {-609, 185, -2260, 0}, {-2040, 5555, -2390, 0}, {-1359, -987, 1084, 0},
            {2446, 4127, -2582, 0}, {2040, 5555, -2390, 0}, {2705, 1008, -530, 0},
            {2250, 1234, 1669, 0}, {0, 7131, 10, 0}, {298, -1587, 2077, 0}, {-298, -1587, 2077, 0},
            {-1313, 3585, -3649, 0}, {-2047, -247, -25, 0}, {-2518, 2579, -2417, 0},
            {-1719, 6600, -619, 0}, {1719, 6600, -619, 0}, {2681, 2137, -19, 0},
            {2429, 1023, -34, 0}, {1589, -70, 2024, 0}, {524, 1268, 2789, 0}, {-524, 1268, 2789, 0},
            {182, 1852, 3350, 0}, {-182, 1852, 3350, 0}, {-2833, 2831, 1376, 0},
            {-1355, 1014, 2610, 0}, {1355, 1014, 2610, 0}, {2667, 1944, 1544, 0},
            {-2667, 1944, 1544, 0}, {-784, 6927, -1792, 0}, {784, 6927, -1792, 0},
            {1671, -360, -84, 0}, {1369, 749, 2630, 0}, {907, 5321, -3377, 0},
            {-907, 5321, -3377, 0}, {909, 1598, -3141, 0}, {-909, 1598, -3141, 0},
            {-1369, 749, 2630, 0}, {2927, 3457, -677, 0}, {784, 6213, -2854, 0},
            {-784, 6213, -2854, 0}, {-244, 2291, 3451, 0}, {244, 2291, 3451, 0},
            {-2705, 1008, -530, 0}, {-3159, 1865, -1100, 0}, {-1099, 3222, 3332, 0},
            {-2433, 3363, 1424, 0}, {2092, 1302, 2307, 0}, {2323, 3604, 2335, 0},
            {2712, 3293, 1462, 0}, {2518, 2628, 2327, 0}, {-2349, 4760, 1219, 0},
            {-2784, 2967, 78, 0}, {-2323, 3604, 2335, 0}, {-1042, 3324, 2958, 0},
            {-1488, 5036, 2360, 0}, {2433, 3363, 1424, 0}, {152, 2776, 3085, 0},
            {1099, 3222, 3332, 0}, {1758, 2287, 3026, 0}, {1488, 5036, 2360, 0},
            {-632, 4205, 3066, 0}, {-2712, 3293, 1462, 0}, {-2518, 2628, 2327, 0},
            {0, 3426, 3188, 0}, {2772, 1886, -1087, 0}, {-2429, 1023, -34, 0},
            {-2681, 2137, -19, 0}, {3159, 1865, -1100, 0}, {-2333, 1033, -527, 0},
            {2518, 2579, -2417, 0}, {1684, 347, -1457, 0}, {-2446, 4127, -2582, 0},
            {2333, 1033, -527, 0}, {1313, 3585, -3649, 0}, {-1684, 347, -1457, 0},
            {-2772, 1886, -1087, 0}, {2784, 2967, 78, 0}, {2833, 2831, 1376, 0},
            {-2927, 3457, -677, 0}, {2874, 2801, -1199, 0}, {-2874, 2801, -1199, 0},
            {-1671, -360, -84, 0}, {1042, 3324, 2958, 0},
        },
        .group0 = { {{0, 0, 0, 0}, 49}, {
            {-1991, 3142, 1714, 0}, {3819, 1480, -14, 0}, {1991, 3142, 1714, 0},
            {1018, 2471, 3104, 0}, {0, 3476, 2166, 0}, {-1018, 2471, 3104, 0},
            {1393, -1775, -3418, 0}, {3644, 919, 1629, 0}, {3230, 2094, 1401, 0},
            {953, 861, 3889, 0}, {-3230, 2094, 1401, 0}, {-3819, 1480, -14, 0},
            {-1393, -1775, -3418, 0}, {-2867, 2172, -1960, 0}, {3654, 526, -1774, 0},
            {2867, 2172, -1960, 0}, {0, 4047, 635, 0}, {-1633, -162, -3753, 0},
            {-3281, -1040, -2220, 0}, {-2662, 3110, 116, 0}, {2662, 3110, 116, 0},
            {-1297, 3679, -1249, 0}, {1297, 3679, -1249, 0}, {1208, 1531, -3602, 0},
            {-1208, 1531, -3602, 0}, {1464, -1821, -3364, 0}, {-1464, -1821, -3364, 0},
            {4094, 70, 92, 0}, {1147, 2738, -2823, 0}, {-1147, 2738, -2823, 0},
            {-3711, 468, 1670, 0}, {-3644, 919, 1629, 0}, {-2643, 1428, 2784, 0},
            {3711, 468, 1670, 0}, {2643, 1428, 2784, 0}, {-953, 861, 3889, 0}, {0, -179, 4092, 0},
            {3592, -1596, -1151, 0}, {-3536, -1918, -770, 0}, {3281, -1040, -2220, 0},
            {2980, -1989, -1986, 0}, {-3654, 526, -1774, 0}, {3536, -1918, -770, 0},
            {1633, -162, -3753, 0}, {-2980, -1989, -1986, 0}, {-3592, -1596, -1151, 0},
            {-4094, 70, 92, 0}, {4033, -190, -689, 0}, {-4033, -190, -689, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 39}, {
            {-3566, -796, 1851, 0}, {-3552, -732, 1903, 0}, {3644, 919, 1629, 0},
            {3230, 2094, 1401, 0}, {-1728, -1462, 3414, 0}, {-1396, -774, 3772, 0},
            {-234, 1075, 3945, 0}, {0, 974, 3978, 0}, {-1227, -1263, 3698, 0},
            {1396, -774, 3772, 0}, {1227, -1263, 3698, 0}, {234, 1075, 3945, 0},
            {-3230, 2094, 1401, 0}, {1728, -1462, 3414, 0}, {-3066, -1608, 2189, 0},
            {3566, -796, 1851, 0}, {3552, -732, 1903, 0}, {2756, -1668, -2530, 0},
            {2515, -3233, 0, 0}, {-2523, -3226, 18, 0}, {3558, -774, 1876, 0},
            {-2756, -1668, -2530, 0}, {3744, -779, 1466, 0}, {3338, -894, -2199, 0},
            {3066, -1608, 2189, 0}, {2265, -1768, -2919, 0}, {2065, -1148, 3346, 0},
            {-2065, -1148, 3346, 0}, {-3558, -774, 1876, 0}, {-3598, -794, 1790, 0},
            {-3644, 919, 1629, 0}, {-3869, -249, 1320, 0}, {-2643, 1428, 2784, 0},
            {2643, 1428, 2784, 0}, {-3338, -894, -2199, 0}, {-3744, -779, 1466, 0},
            {3598, -794, 1790, 0}, {3869, -249, 1320, 0}, {-2265, -1768, -2919, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 34}, {
            {-1515, -3631, -1139, 0}, {179, 3928, 1146, 0}, {-19, -4061, -531, 0},
            {-179, 3928, 1146, 0}, {206, 4064, 468, 0}, {-1819, -2687, -2500, 0},
            {19, -4061, -531, 0}, {1515, -3631, -1139, 0}, {-999, 3854, 963, 0},
            {999, 3854, 963, 0}, {-206, 4064, 468, 0}, {1819, -2687, -2500, 0},
            {1658, -2351, -2916, 0}, {-1658, -2351, -2916, 0}, {-2542, -3209, -125, 0},
            {2542, -3209, -125, 0}, {-3514, -2104, 48, 0}, {3514, -2104, 48, 0},
            {-3891, -1100, -656, 0}, {3901, 1233, 198, 0}, {1447, 3633, 1219, 0},
            {-947, 3976, -263, 0}, {790, 4018, 109, 0}, {2245, 3419, 227, 0},
            {-3509, -2108, -143, 0}, {-790, 4018, 109, 0}, {947, 3976, -263, 0},
            {-1447, 3633, 1219, 0}, {-2245, 3419, 227, 0}, {3509, -2108, -143, 0},
            {3891, -1100, -656, 0}, {-3901, 1233, 198, 0}, {4033, -190, -689, 0},
            {-4033, -190, -689, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 14}, {
            {-1728, -1462, 3414, 0}, {1064, -2232, 3266, 0}, {1772, -2117, 3026, 0},
            {-1772, -2117, 3026, 0}, {-1064, -2232, 3266, 0}, {1728, -1462, 3414, 0},
            {-3066, -1608, 2189, 0}, {3412, -2252, 248, 0}, {2515, -3233, 0, 0},
            {-2523, -3226, 18, 0}, {1058, -3951, 211, 0}, {-1043, -3954, 241, 0},
            {-3412, -2252, 248, 0}, {3066, -1608, 2189, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 14}, {
            {-1728, -1462, 3414, 0}, {1064, -2232, 3266, 0}, {1772, -2117, 3026, 0},
            {-1772, -2117, 3026, 0}, {-1064, -2232, 3266, 0}, {1728, -1462, 3414, 0},
            {-3066, -1608, 2189, 0}, {3412, -2252, 248, 0}, {2515, -3233, 0, 0},
            {-2523, -3226, 18, 0}, {1058, -3951, 211, 0}, {-1043, -3954, 241, 0},
            {-3412, -2252, 248, 0}, {3066, -1608, 2189, 0},
        } },
        .group5 = { {{144, 74, 32, 0}, 8}, {
            {-1594, 61, 3772, 0}, {0, -3439, 2224, 0}, {-1227, -1263, 3698, 0}, {631, 907, 3944, 0},
            {1227, -1263, 3698, 0}, {0, -1976, 3588, 0}, {-631, 907, 3944, 0}, {1594, 61, 3772, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 8}, {
            {-1594, 61, 3772, 0}, {0, -3439, 2224, 0}, {-1227, -1263, 3698, 0}, {631, 907, 3944, 0},
            {1227, -1263, 3698, 0}, {0, -1976, 3588, 0}, {-631, 907, 3944, 0}, {1594, 61, 3772, 0},
        } },
        .group7 = { {{127, 127, 127, 0}, 30}, {
            {-3153, -1056, 2392, 0}, {-2533, 505, 3179, 0}, {-759, -704, 3963, 0},
            {1585, -1115, 3609, 0}, {2533, 505, 3179, 0}, {-1585, -1115, 3609, 0},
            {-2358, -331, 3333, 0}, {428, 187, 4069, 0}, {759, -704, 3963, 0}, {-428, 187, 4069, 0},
            {297, -1542, 3783, 0}, {-297, -1542, 3783, 0}, {235, -374, 4072, 0},
            {-235, -374, 4072, 0}, {-3956, -921, 529, 0}, {3739, -839, 1447, 0},
            {-3739, -839, 1447, 0}, {-301, -317, 4073, 0}, {301, -317, 4073, 0},
            {-1430, 71, 3838, 0}, {3153, -1056, 2392, 0}, {3314, 642, 2321, 0},
            {3860, 811, 1106, 0}, {3467, -29, 2180, 0}, {-3314, 642, 2321, 0}, {1430, 71, 3838, 0},
            {2358, -331, 3333, 0}, {-3860, 811, 1106, 0}, {-3467, -29, 2180, 0},
            {3956, -921, 529, 0},
        } },
        .group8 = { {{144, 74, 32, 0}, 55}, {
            {133, 1357, -3862, 0}, {1576, 3262, -1911, 0}, {1740, -3564, 1023, 0},
            {-2357, -3242, 844, 0}, {-3135, -407, 2605, 0}, {-3206, -1797, 1808, 0},
            {-2380, -3332, -102, 0}, {-2930, 606, 2797, 0}, {3135, -407, 2605, 0},
            {2930, 606, 2797, 0}, {0, -4076, 403, 0}, {-3769, -934, 1303, 0},
            {1249, -3556, 1603, 0}, {1064, -2232, 3266, 0}, {3148, -351, 2597, 0},
            {3206, -1797, 1808, 0}, {2380, -3332, -102, 0}, {-1249, -3556, 1603, 0},
            {-3148, -351, 2597, 0}, {-1740, -3564, 1023, 0}, {-1064, -2232, 3266, 0},
            {2357, -3242, 844, 0}, {3777, 117, 1580, 0}, {-3777, 117, 1580, 0},
            {-3066, -1608, 2189, 0}, {-133, 1357, -3862, 0}, {-1576, 3262, -1911, 0},
            {2515, -3233, 0, 0}, {-2523, -3226, 18, 0}, {-275, -3571, -1988, 0},
            {3769, -934, 1303, 0}, {1058, -3951, 211, 0}, {-1043, -3954, 241, 0},
            {1947, -3575, -453, 0}, {3066, -1608, 2189, 0}, {2649, 1127, 2914, 0},
            {-2649, 1127, 2914, 0}, {3108, 261, 2655, 0}, {-3108, 261, 2655, 0},
            {-1782, 903, 3576, 0}, {1782, 903, 3576, 0}, {3015, -2664, -768, 0},
            {2065, -1148, 3346, 0}, {-2065, -1148, 3346, 0}, {275, -3571, -1988, 0},
            {140, -1349, -3865, 0}, {2692, 3032, -582, 0}, {-140, -1349, -3865, 0},
            {-1947, -3575, -453, 0}, {-1921, -3233, -1624, 0}, {1921, -3233, -1624, 0},
            {-2692, 3032, -582, 0}, {-1229, 2296, -3162, 0}, {1229, 2296, -3162, 0},
            {-3015, -2664, -768, 0},
        } },
        .group9 = { {{144, 74, 32, 0}, 15}, {
            {3644, 919, 1629, 0}, {3121, 502, 2605, 0}, {953, 861, 3889, 0}, {-420, -543, 4038, 0},
            {-3121, 502, 2605, 0}, {-3711, 468, 1670, 0}, {-3644, 919, 1629, 0},
            {-1698, 121, 3726, 0}, {-2643, 1428, 2784, 0}, {3711, 468, 1670, 0},
            {420, -543, 4038, 0}, {2643, 1428, 2784, 0}, {-953, 861, 3889, 0}, {0, -179, 4092, 0},
            {1698, 121, 3726, 0},
        } },
        .group10 = { {{127, 127, 127, 0}, 15}, {
            {3644, 919, 1629, 0}, {3121, 502, 2605, 0}, {953, 861, 3889, 0}, {-420, -543, 4038, 0},
            {-3121, 502, 2605, 0}, {-3711, 468, 1670, 0}, {-3644, 919, 1629, 0},
            {-1698, 121, 3726, 0}, {-2643, 1428, 2784, 0}, {3711, 468, 1670, 0},
            {420, -543, 4038, 0}, {2643, 1428, 2784, 0}, {-953, 861, 3889, 0}, {0, -179, 4092, 0},
            {1698, 121, 3726, 0},
        } },
        .group11 = { {{144, 74, 32, 0}, 16}, {
            {-3587, 864, 1779, 0}, {-3769, -934, 1303, 0}, {3587, 864, 1779, 0},
            {3777, 117, 1580, 0}, {-3777, 117, 1580, 0}, {-3066, -1608, 2189, 0},
            {3412, -2252, 248, 0}, {3769, -934, 1303, 0}, {-3412, -2252, 248, 0},
            {3744, -779, 1466, 0}, {3841, -977, 1033, 0}, {3066, -1608, 2189, 0},
            {-3869, -249, 1320, 0}, {-3841, -977, 1033, 0}, {-3744, -779, 1466, 0},
            {3869, -249, 1320, 0},
        } },
        .group12 = { {{127, 127, 127, 0}, 16}, {
            {-3587, 864, 1779, 0}, {-3769, -934, 1303, 0}, {3587, 864, 1779, 0},
            {3777, 117, 1580, 0}, {-3777, 117, 1580, 0}, {-3066, -1608, 2189, 0},
            {3412, -2252, 248, 0}, {3769, -934, 1303, 0}, {-3412, -2252, 248, 0},
            {3744, -779, 1466, 0}, {3841, -977, 1033, 0}, {3066, -1608, 2189, 0},
            {-3869, -249, 1320, 0}, {-3841, -977, 1033, 0}, {-3744, -779, 1466, 0},
            {3869, -249, 1320, 0},
        } },
        .group13 = { {{89, 89, 89, 3}, 30}, {
            {-5045, -1690, 3827, 0}, {-4053, 807, 5086, 0}, {-1215, -1127, 6341, 0},
            {2536, -1784, 5774, 0}, {4053, 807, 5086, 0}, {-2536, -1784, 5774, 0},
            {-3773, -529, 5332, 0}, {685, 300, 6511, 0}, {1215, -1127, 6341, 0},
            {-685, 300, 6511, 0}, {475, -2467, 6053, 0}, {-475, -2467, 6053, 0},
            {377, -598, 6515, 0}, {-377, -598, 6515, 0}, {-6329, -1474, 846, 0},
            {5983, -1342, 2315, 0}, {-5983, -1342, 2315, 0}, {-481, -507, 6516, 0},
            {481, -507, 6516, 0}, {-2288, 114, 6140, 0}, {5045, -1690, 3827, 0},
            {5302, 1027, 3713, 0}, {6175, 1297, 1770, 0}, {5548, -46, 3488, 0},
            {-5302, 1027, 3713, 0}, {2288, 114, 6140, 0}, {3773, -529, 5332, 0},
            {-6175, 1297, 1770, 0}, {-5548, -46, 3488, 0}, {6329, -1474, 846, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2816, 146), BAG2_COPY_IN(2822, 147), BAG2_COPY_IN(2819, 148),
            BAG2_COPY_IN(2840, 149), BAG2_COPY_IN(2826, 150), BAG2_COPY_IN(2833, 151),
            BAG2_COPY_IN(2817, 152), BAG2_COPY_IN(2820, 153), BAG2_COPY_IN(2821, 154),
        },
        .prims04 = {
            {{0, 19, 114, 86}, {447, 466, 460}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 140, 139, 53}, {472, 471, 453}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
            {{0, 141, 124, 86}, {473, 470, 460}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 143, 141, 114}, {475, 473, 466}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 108, 124, 141}, {463, 470, 473}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 4, 115, 52}, {443, 467, 452}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
            {{0, 83, 58, 85}, {457, 457, 459}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 140, 111, 100}, {472, 465, 461}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 139, 100, 142}, {471, 461, 474}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 86, 114, 141}, {460, 466, 473}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 100, 111, 118}, {461, 465, 468}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
            {{0, 18, 110, 10}, {446, 464, 445}, {0, 0}, {{240, 8}, {240, 6}, {240, 6}}, 0x00, 3},
            {{0, 100, 139, 140}, {461, 471, 472}, {0, 0}, {{240, 1}, {240, 2}, {240, 1}}, 0x00, 3},
            {{0, 84, 57, 82}, {458, 456, 456}, {0, 0}, {{240, 6}, {240, 6}, {240, 8}}, 0x00, 3},
        },
        .prims05 = {
            {{83, 87, 22, 58}, {457, 448, 448, 457}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{46, 107, 116, 45}, {451, 462, 462, 451}, {{240, 8}, {240, 8}, {240, 6}, {240, 6}}, 0x00, 3, {0, 0}},
            {{20, 3, 22, 87}, {448, 448, 442, 442}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{107, 4, 52, 116}, {462, 452, 443, 462}, {{240, 8}, {240, 8}, {240, 6}, {240, 6}}, 0x00, 3, {0, 0}},
            {{108, 52, 115, 124}, {470, 467, 452, 463}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{56, 19, 86, 90}, {455, 460, 447, 455}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{120, 145, 18, 10}, {445, 446, 469, 469}, {{240, 6}, {240, 8}, {240, 8}, {240, 6}}, 0x00, 3, {0, 0}},
            {{45, 119, 28, 46}, {451, 450, 450, 451}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{28, 119, 145, 120}, {469, 469, 450, 450}, {{240, 6}, {240, 8}, {240, 8}, {240, 6}}, 0x00, 3, {0, 0}},
            {{26, 88, 9, 109}, {449, 444, 444, 449}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{118, 111, 110, 18}, {446, 464, 465, 468}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{55, 89, 140, 53}, {453, 472, 454, 454}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{26, 109, 89, 55}, {454, 454, 449, 449}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
            {{20, 56, 90, 3}, {442, 455, 455, 442}, {{240, 6}, {240, 6}, {240, 8}, {240, 8}}, 0x00, 3, {0, 0}},
            {{82, 57, 9, 88}, {444, 444, 456, 456}, {{240, 8}, {240, 6}, {240, 6}, {240, 8}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 91, 92, 71}, {375, 376, 370}, {0, 0}},
            {{0, 14, 64, 152}, {360, 366, 349}, {0, 0}},
            {{0, 99, 17, 59}, {430, 407, 417}, {0, 0}},
            {{0, 54, 50, 113}, {365, 364, 385}, {0, 0}},
            {{0, 94, 70, 81}, {592, 580, 584}, {0, 0}},
            {{0, 24, 21, 99}, {557, 555, 593}, {0, 0}},
            {{0, 71, 92, 78}, {370, 376, 374}, {0, 0}},
            {{0, 44, 21, 24}, {568, 555, 557}, {0, 0}},
            {{0, 27, 8, 122}, {363, 357, 388}, {0, 0}},
            {{0, 77, 2, 50}, {373, 354, 364}, {0, 0}},
            {{0, 134, 54, 141}, {395, 365, 400}, {0, 0}},
            {{0, 54, 134, 65}, {365, 395, 367}, {0, 0}},
            {{0, 141, 54, 113}, {400, 365, 385}, {0, 0}},
            {{0, 76, 143, 138}, {372, 402, 399}, {0, 0}},
            {{0, 23, 47, 32}, {556, 569, 560}, {0, 0}},
            {{0, 65, 96, 102}, {367, 378, 383}, {0, 0}},
            {{0, 148, 152, 64}, {350, 349, 366}, {0, 0}},
            {{0, 105, 106, 129}, {431, 432, 438}, {0, 0}},
            {{0, 97, 14, 133}, {379, 360, 394}, {0, 0}},
            {{0, 94, 38, 29}, {592, 565, 559}, {0, 0}},
            {{0, 144, 128, 75}, {441, 437, 424}, {0, 0}},
            {{0, 93, 149, 63}, {591, 346, 577}, {0, 0}},
            {{0, 137, 64, 98}, {398, 366, 380}, {0, 0}},
            {{0, 102, 91, 65}, {383, 375, 367}, {0, 0}},
            {{0, 148, 64, 137}, {350, 366, 398}, {0, 0}},
            {{0, 98, 74, 76}, {380, 371, 372}, {0, 0}},
            {{0, 99, 21, 17}, {430, 408, 407}, {0, 0}},
            {{0, 129, 128, 105}, {438, 437, 431}, {0, 0}},
            {{0, 23, 21, 47}, {556, 555, 569}, {0, 0}},
            {{0, 1, 0, 143}, {551, 550, 603}, {0, 0}},
            {{0, 66, 147, 150}, {578, 336, 338}, {0, 0}},
            {{0, 132, 136, 97}, {393, 397, 379}, {0, 0}},
            {{0, 132, 133, 127}, {393, 394, 391}, {0, 0}},
            {{0, 144, 75, 66}, {441, 424, 422}, {0, 0}},
            {{0, 143, 76, 134}, {402, 372, 395}, {0, 0}},
            {{0, 56, 20, 33}, {573, 554, 561}, {0, 0}},
            {{0, 150, 153, 144}, {338, 334, 604}, {0, 0}},
            {{0, 98, 76, 137}, {380, 372, 398}, {0, 0}},
            {{0, 43, 49, 17}, {567, 570, 553}, {0, 0}},
            {{0, 50, 54, 77}, {364, 365, 373}, {0, 0}},
            {{0, 59, 33, 99}, {574, 561, 593}, {0, 0}},
            {{0, 11, 2, 71}, {358, 354, 370}, {0, 0}},
            {{0, 138, 137, 76}, {399, 398, 372}, {0, 0}},
            {{0, 77, 91, 71}, {373, 375, 370}, {0, 0}},
            {{0, 0, 129, 106}, {403, 438, 432}, {0, 0}},
            {{0, 138, 131, 137}, {399, 392, 398}, {0, 0}},
            {{0, 131, 105, 128}, {599, 594, 598}, {0, 0}},
            {{0, 2, 11, 13}, {354, 358, 359}, {0, 0}},
            {{0, 147, 66, 73}, {336, 578, 582}, {0, 0}},
            {{0, 74, 134, 76}, {371, 395, 372}, {0, 0}},
            {{0, 137, 153, 148}, {398, 351, 350}, {0, 0}},
            {{0, 2, 13, 117}, {354, 359, 386}, {0, 0}},
            {{0, 71, 2, 77}, {370, 354, 373}, {0, 0}},
            {{0, 34, 17, 21}, {411, 407, 408}, {0, 0}},
            {{0, 20, 87, 99}, {554, 589, 593}, {0, 0}},
            {{0, 44, 47, 21}, {568, 569, 555}, {0, 0}},
            {{0, 143, 114, 1}, {603, 596, 551}, {0, 0}},
            {{0, 21, 23, 34}, {408, 409, 411}, {0, 0}},
            {{0, 113, 108, 141}, {385, 384, 400}, {0, 0}},
            {{0, 85, 44, 24}, {588, 568, 557}, {0, 0}},
            {{0, 81, 51, 94}, {427, 416, 429}, {0, 0}},
            {{0, 29, 37, 84}, {559, 564, 587}, {0, 0}},
            {{0, 117, 13, 123}, {386, 359, 389}, {0, 0}},
            {{0, 123, 27, 126}, {389, 363, 390}, {0, 0}},
            {{0, 66, 150, 144}, {578, 338, 604}, {0, 0}},
            {{0, 94, 88, 26}, {592, 590, 558}, {0, 0}},
            {{0, 65, 91, 77}, {367, 375, 373}, {0, 0}},
            {{0, 127, 142, 132}, {391, 401, 393}, {0, 0}},
            {{0, 100, 118, 15}, {381, 387, 361}, {0, 0}},
            {{0, 39, 40, 38}, {413, 414, 412}, {0, 0}},
            {{0, 82, 29, 84}, {585, 559, 587}, {0, 0}},
            {{0, 133, 135, 127}, {394, 396, 391}, {0, 0}},
            {{0, 29, 38, 37}, {559, 565, 564}, {0, 0}},
            {{0, 100, 6, 67}, {381, 355, 368}, {0, 0}},
            {{0, 68, 67, 6}, {369, 368, 355}, {0, 0}},
            {{0, 15, 6, 100}, {361, 355, 381}, {0, 0}},
            {{0, 101, 95, 68}, {382, 377, 369}, {0, 0}},
            {{0, 32, 12, 40}, {560, 552, 566}, {0, 0}},
            {{0, 14, 152, 151}, {360, 349, 353}, {0, 0}},
            {{0, 47, 12, 32}, {569, 552, 560}, {0, 0}},
            {{0, 79, 130, 69}, {425, 439, 423}, {0, 0}},
            {{0, 13, 11, 8}, {359, 358, 357}, {0, 0}},
            {{0, 93, 62, 80}, {428, 420, 426}, {0, 0}},
            {{0, 135, 133, 154}, {396, 394, 352}, {0, 0}},
            {{0, 133, 14, 151}, {394, 360, 353}, {0, 0}},
            {{0, 99, 33, 20}, {593, 561, 554}, {0, 0}},
            {{0, 94, 51, 38}, {429, 416, 412}, {0, 0}},
            {{0, 69, 80, 79}, {423, 426, 425}, {0, 0}},
            {{0, 12, 38, 40}, {552, 565, 566}, {0, 0}},
            {{0, 142, 60, 61}, {602, 575, 576}, {0, 0}},
            {{0, 149, 146, 63}, {346, 330, 577}, {0, 0}},
            {{0, 144, 153, 131}, {604, 334, 599}, {0, 0}},
            {{0, 63, 62, 93}, {421, 420, 428}, {0, 0}},
            {{0, 67, 132, 142}, {368, 393, 401}, {0, 0}},
            {{0, 93, 154, 149}, {591, 335, 346}, {0, 0}},
            {{0, 133, 132, 97}, {394, 393, 379}, {0, 0}},
            {{0, 51, 36, 35}, {571, 563, 562}, {0, 0}},
            {{0, 16, 7, 78}, {362, 356, 374}, {0, 0}},
            {{0, 78, 6, 16}, {374, 355, 362}, {0, 0}},
            {{0, 71, 7, 11}, {370, 356, 358}, {0, 0}},
            {{0, 93, 80, 135}, {591, 583, 600}, {0, 0}},
            {{0, 60, 130, 79}, {418, 439, 425}, {0, 0}},
            {{0, 117, 50, 2}, {386, 364, 354}, {0, 0}},
            {{0, 80, 69, 135}, {583, 579, 600}, {0, 0}},
            {{0, 8, 11, 7}, {357, 358, 356}, {0, 0}},
            {{0, 72, 63, 146}, {581, 577, 330}, {0, 0}},
            {{0, 68, 92, 101}, {369, 376, 382}, {0, 0}},
            {{0, 132, 67, 136}, {393, 368, 397}, {0, 0}},
            {{0, 151, 154, 133}, {353, 352, 394}, {0, 0}},
            {{0, 122, 8, 7}, {388, 357, 356}, {0, 0}},
            {{0, 78, 7, 71}, {374, 356, 370}, {0, 0}},
            {{0, 38, 51, 39}, {412, 416, 413}, {0, 0}},
            {{0, 38, 12, 37}, {565, 552, 564}, {0, 0}},
            {{0, 55, 70, 26}, {572, 580, 558}, {0, 0}},
            {{0, 6, 15, 16}, {355, 361, 362}, {0, 0}},
            {{0, 6, 78, 68}, {355, 374, 369}, {0, 0}},
            {{0, 61, 139, 142}, {576, 601, 602}, {0, 0}},
            {{0, 153, 137, 131}, {351, 398, 392}, {0, 0}},
            {{0, 7, 16, 122}, {356, 362, 388}, {0, 0}},
            {{0, 77, 54, 65}, {373, 365, 367}, {0, 0}},
            {{0, 78, 92, 68}, {374, 376, 369}, {0, 0}},
            {{0, 85, 24, 83}, {588, 557, 586}, {0, 0}},
            {{0, 113, 50, 117}, {433, 415, 435}, {0, 0}},
            {{0, 122, 16, 15}, {436, 406, 405}, {0, 0}},
            {{0, 26, 70, 94}, {558, 580, 592}, {0, 0}},
            {{0, 142, 100, 67}, {401, 381, 368}, {0, 0}},
            {{0, 134, 141, 143}, {395, 400, 402}, {0, 0}},
            {{0, 135, 154, 93}, {600, 335, 591}, {0, 0}},
            {{0, 131, 128, 144}, {599, 598, 604}, {0, 0}},
            {{0, 29, 82, 88}, {559, 585, 590}, {0, 0}},
            {{0, 24, 99, 87}, {557, 593, 589}, {0, 0}},
            {{0, 87, 83, 24}, {589, 586, 557}, {0, 0}},
            {{0, 88, 94, 29}, {590, 592, 559}, {0, 0}},
        },
        .prims07 = {
            {{64, 14, 97, 98}, {380, 379, 360, 366}},
            {{65, 134, 74, 96}, {378, 371, 395, 367}},
            {{95, 96, 74, 136}, {397, 371, 378, 377}},
            {{92, 91, 102, 101}, {382, 383, 375, 376}},
            {{138, 143, 0, 106}, {595, 550, 603, 595}},
            {{1, 114, 129, 0}, {403, 438, 434, 404}},
            {{131, 138, 106, 105}, {594, 595, 595, 599}},
            {{32, 31, 34, 23}, {409, 411, 410, 410}},
            {{68, 95, 136, 67}, {368, 397, 377, 369}},
            {{127, 130, 60, 142}, {602, 575, 597, 597}},
            {{102, 96, 95, 101}, {382, 377, 378, 383}},
            {{85, 84, 37, 44}, {568, 564, 587, 588}},
            {{49, 43, 35, 36}, {563, 562, 567, 570}},
            {{123, 13, 8, 27}, {363, 357, 359, 389}},
            {{72, 146, 147, 73}, {582, 336, 330, 581}},
            {{61, 60, 79, 139}, {440, 425, 418, 419}},
            {{47, 44, 37, 12}, {552, 564, 568, 569}},
            {{135, 69, 130, 127}, {597, 597, 579, 600}},
            {{98, 97, 136, 74}, {371, 397, 379, 380}},
            {{32, 40, 39, 31}, {410, 413, 414, 410}},
        },
        .prims08 = {
            {{0, 17, 48, 59}, {476, 479, 482}, {490, 493, 496}, {{169, 194}, {146, 244}, {183, 214}}, 0x20, 1},
            {{0, 17, 34, 42}, {504, 506, 509}, {512, 514, 517}, {{167, 191}, {145, 188}, {134, 198}}, 0x00, 5},
            {{0, 5, 46, 103}, {669, 676, 684}, {522, 529, 537}, {{232, 15}, {234, 5}, {236, 10}}, 0x00, 3},
            {{0, 4, 25, 125}, {668, 673, 695}, {521, 526, 548}, {{227, 5}, {232, 14}, {226, 14}}, 0x00, 3},
            {{0, 124, 115, 125}, {694, 691, 695}, {547, 544, 548}, {{234, 5}, {227, 5}, {232, 14}}, 0x00, 3},
            {{0, 125, 115, 4}, {695, 691, 668}, {548, 544, 521}, {{232, 14}, {234, 5}, {227, 5}}, 0x00, 3},
            {{0, 4, 107, 25}, {668, 686, 673}, {521, 539, 526}, {{234, 5}, {227, 5}, {232, 14}}, 0x00, 3},
            {{0, 125, 3, 90}, {695, 667, 683}, {548, 520, 536}, {{232, 14}, {234, 5}, {227, 5}}, 0x00, 3},
            {{0, 25, 22, 3}, {673, 672, 667}, {526, 525, 520}, {{232, 14}, {234, 5}, {227, 5}}, 0x00, 3},
            {{0, 15, 18, 122}, {605, 606, 616}, {620, 621, 631}, {{94, 6}, {102, 27}, {106, 1}}, 0x20, 0},
            {{0, 85, 58, 5}, {680, 678, 669}, {533, 531, 522}, {{234, 5}, {227, 5}, {232, 14}}, 0x00, 3},
            {{0, 33, 129, 114}, {636, 649, 647}, {652, 665, 663}, {{73, 85}, {108, 66}, {108, 50}}, 0x20, 0},
            {{0, 52, 108, 113}, {609, 610, 611}, {624, 625, 626}, {{102, 27}, {87, 31}, {94, 6}}, 0x20, 0},
            {{0, 109, 9, 121}, {687, 670, 693}, {540, 523, 546}, {{227, 5}, {234, 5}, {232, 14}}, 0x00, 3},
            {{0, 126, 116, 123}, {618, 612, 617}, {633, 627, 632}, {{128, 21}, {112, 34}, {119, 5}}, 0x20, 0},
            {{0, 30, 84, 104}, {675, 679, 685}, {528, 532, 538}, {{232, 15}, {234, 5}, {236, 10}}, 0x00, 3},
            {{0, 28, 120, 30}, {674, 692, 675}, {527, 545, 528}, {{227, 5}, {234, 5}, {232, 14}}, 0x00, 3},
            {{0, 111, 140, 112}, {689, 696, 690}, {542, 549, 543}, {{227, 5}, {234, 5}, {232, 14}}, 0x00, 3},
            {{0, 17, 49, 48}, {476, 480, 479}, {490, 494, 493}, {{169, 194}, {140, 209}, {146, 244}}, 0x20, 1},
            {{0, 75, 128, 33}, {643, 648, 636}, {659, 664, 652}, {{96, 115}, {106, 90}, {73, 85}}, 0x20, 0},
            {{0, 73, 66, 48}, {487, 485, 479}, {501, 499, 493}, {{144, 255}, {183, 248}, {146, 244}}, 0x20, 1},
            {{0, 129, 33, 128}, {649, 636, 648}, {665, 652, 664}, {{108, 66}, {73, 85}, {106, 90}}, 0x20, 0},
            {{0, 48, 66, 59}, {479, 485, 482}, {493, 499, 496}, {{146, 244}, {183, 248}, {183, 214}}, 0x20, 1},
            {{0, 22, 25, 5}, {672, 673, 669}, {525, 526, 522}, {{227, 5}, {232, 14}, {226, 14}}, 0x00, 3},
            {{0, 117, 123, 116}, {613, 617, 612}, {628, 632, 627}, {{106, 1}, {119, 5}, {112, 34}}, 0x20, 0},
            {{0, 119, 45, 126}, {615, 608, 618}, {630, 623, 633}, {{127, 41}, {131, 41}, {128, 21}}, 0x20, 0},
            {{0, 43, 17, 42}, {510, 504, 509}, {518, 512, 517}, {{146, 207}, {167, 191}, {134, 198}}, 0x00, 5},
            {{0, 33, 59, 75}, {636, 640, 643}, {652, 656, 659}, {{68, 80}, {55, 101}, {96, 115}}, 0x20, 0},
            {{0, 34, 31, 42}, {506, 505, 509}, {514, 513, 517}, {{145, 188}, {134, 189}, {134, 198}}, 0x00, 5},
            {{0, 45, 116, 126}, {608, 612, 618}, {623, 627, 633}, {{127, 41}, {112, 34}, {128, 21}}, 0x20, 0},
            {{0, 66, 75, 59}, {485, 488, 482}, {499, 502, 496}, {{183, 248}, {201, 238}, {183, 214}}, 0x20, 1},
            {{0, 30, 121, 9}, {675, 693, 670}, {528, 546, 523}, {{226, 14}, {232, 14}, {227, 5}}, 0x00, 3},
            {{0, 5, 107, 46}, {669, 686, 676}, {522, 539, 529}, {{232, 14}, {234, 5}, {227, 5}}, 0x00, 3},
            {{0, 5, 25, 107}, {669, 673, 686}, {522, 526, 539}, {{232, 14}, {226, 14}, {227, 5}}, 0x00, 3},
            {{0, 126, 145, 119}, {618, 619, 615}, {633, 634, 630}, {{128, 21}, {112, 34}, {127, 41}}, 0x20, 0},
            {{0, 117, 52, 113}, {613, 609, 611}, {628, 624, 626}, {{106, 1}, {102, 27}, {94, 6}}, 0x20, 0},
            {{0, 112, 110, 111}, {690, 688, 689}, {543, 541, 542}, {{232, 14}, {227, 5}, {234, 5}}, 0x00, 3},
            {{0, 81, 41, 51}, {489, 478, 481}, {503, 492, 495}, {{183, 214}, {146, 244}, {169, 194}}, 0x20, 1},
            {{0, 42, 39, 51}, {509, 508, 511}, {517, 516, 519}, {{134, 198}, {145, 188}, {167, 191}}, 0x00, 5},
            {{0, 104, 28, 30}, {685, 674, 675}, {538, 527, 528}, {{236, 10}, {234, 5}, {232, 15}}, 0x00, 3},
            {{0, 112, 121, 10}, {690, 693, 671}, {543, 546, 524}, {{226, 14}, {232, 14}, {227, 5}}, 0x00, 3},
            {{0, 10, 110, 112}, {671, 688, 690}, {524, 541, 543}, {{227, 5}, {234, 5}, {232, 14}}, 0x00, 3},
            {{0, 9, 57, 30}, {670, 677, 675}, {523, 530, 528}, {{227, 5}, {234, 5}, {232, 14}}, 0x00, 3},
            {{0, 10, 121, 120}, {671, 693, 692}, {524, 546, 545}, {{234, 5}, {232, 14}, {227, 5}}, 0x00, 3},
            {{0, 89, 109, 112}, {682, 687, 690}, {535, 540, 543}, {{227, 5}, {234, 5}, {232, 14}}, 0x00, 3},
            {{0, 30, 57, 84}, {675, 677, 679}, {528, 530, 532}, {{232, 14}, {227, 5}, {234, 5}}, 0x00, 3},
            {{0, 139, 79, 70}, {650, 644, 642}, {666, 660, 658}, {{108, 50}, {108, 66}, {73, 85}}, 0x20, 0},
            {{0, 15, 118, 18}, {605, 614, 606}, {620, 629, 621}, {{94, 6}, {87, 31}, {102, 27}}, 0x20, 0},
            {{0, 103, 85, 5}, {684, 680, 669}, {537, 533, 522}, {{236, 10}, {234, 5}, {232, 15}}, 0x00, 3},
            {{0, 43, 42, 35}, {510, 509, 507}, {518, 517, 515}, {{134, 207}, {134, 199}, {135, 207}}, 0x00, 5},
            {{0, 125, 86, 124}, {695, 681, 694}, {548, 534, 547}, {{232, 14}, {234, 5}, {227, 5}}, 0x00, 3},
            {{0, 41, 36, 51}, {478, 477, 481}, {492, 491, 495}, {{146, 244}, {140, 209}, {169, 194}}, 0x20, 1},
            {{0, 70, 80, 62}, {642, 645, 641}, {658, 661, 657}, {{73, 85}, {106, 90}, {96, 115}}, 0x20, 0},
            {{0, 41, 63, 72}, {478, 484, 486}, {492, 498, 500}, {{146, 244}, {183, 248}, {144, 255}}, 0x20, 1},
            {{0, 145, 122, 18}, {619, 616, 606}, {634, 631, 621}, {{112, 34}, {106, 1}, {102, 27}}, 0x20, 0},
            {{0, 80, 70, 79}, {645, 642, 644}, {661, 658, 660}, {{106, 90}, {73, 85}, {108, 66}}, 0x20, 0},
            {{0, 81, 63, 41}, {489, 484, 478}, {503, 498, 492}, {{183, 214}, {183, 248}, {146, 244}}, 0x20, 1},
            {{0, 27, 145, 126}, {607, 619, 618}, {622, 634, 633}, {{119, 5}, {112, 34}, {128, 21}}, 0x20, 0},
            {{0, 42, 51, 35}, {509, 511, 507}, {517, 519, 515}, {{134, 198}, {167, 191}, {146, 207}}, 0x00, 5},
            {{0, 22, 5, 58}, {672, 669, 678}, {525, 522, 531}, {{227, 5}, {232, 14}, {234, 5}}, 0x00, 3},
            {{0, 42, 31, 39}, {509, 505, 508}, {517, 513, 516}, {{134, 198}, {134, 189}, {145, 188}}, 0x00, 5},
            {{0, 81, 62, 63}, {489, 483, 484}, {503, 497, 498}, {{183, 214}, {201, 238}, {183, 248}}, 0x20, 1},
            {{0, 145, 27, 122}, {619, 607, 616}, {634, 622, 631}, {{112, 34}, {119, 5}, {106, 1}}, 0x20, 0},
            {{0, 116, 52, 117}, {612, 609, 613}, {627, 624, 628}, {{112, 34}, {102, 27}, {106, 1}}, 0x20, 0},
            {{0, 62, 81, 70}, {641, 646, 642}, {657, 662, 658}, {{96, 115}, {55, 101}, {68, 80}}, 0x20, 0},
            {{0, 114, 19, 56}, {647, 635, 639}, {663, 651, 655}, {{108, 50}, {80, 50}, {71, 64}}, 0x20, 0},
            {{0, 55, 53, 139}, {638, 637, 650}, {654, 653, 666}, {{71, 64}, {80, 50}, {108, 50}}, 0x20, 0},
            {{0, 90, 86, 125}, {683, 681, 695}, {536, 534, 548}, {{234, 5}, {227, 5}, {232, 14}}, 0x00, 3},
            {{0, 112, 140, 89}, {690, 696, 682}, {543, 549, 535}, {{232, 14}, {227, 5}, {234, 5}}, 0x00, 3},
            {{0, 3, 125, 25}, {667, 695, 673}, {520, 548, 526}, {{227, 5}, {232, 14}, {226, 14}}, 0x00, 3},
            {{0, 121, 112, 109}, {693, 690, 687}, {546, 543, 540}, {{226, 14}, {232, 14}, {227, 5}}, 0x00, 3},
            {{0, 56, 33, 114}, {639, 636, 647}, {655, 652, 663}, {{71, 64}, {73, 85}, {108, 50}}, 0x20, 0},
            {{0, 139, 70, 55}, {650, 642, 638}, {666, 658, 654}, {{108, 50}, {73, 85}, {71, 64}}, 0x20, 0},
            {{0, 121, 30, 120}, {693, 675, 692}, {546, 528, 545}, {{232, 14}, {226, 14}, {227, 5}}, 0x00, 3},
        },
        .prims09 = {
            {{104, 103, 46, 28}, {674, 676, 684, 685}, {527, 529, 537, 538}, {{235, 4}, {227, 4}, {227, 11}, {235, 11}}, 0x00, 3, {0, 0}},
            {{84, 85, 103, 104}, {685, 684, 680, 679}, {538, 537, 533, 532}, {{227, 11}, {235, 11}, {235, 4}, {227, 4}}, 0x00, 3, {0, 0}},
            {{72, 73, 48, 41}, {478, 479, 487, 486}, {492, 493, 501, 500}, {{146, 244}, {124, 245}, {124, 255}, {144, 255}}, 0x20, 1, {0, 0}},
            {{36, 41, 48, 49}, {480, 479, 478, 477}, {494, 493, 492, 491}, {{128, 209}, {124, 245}, {146, 244}, {140, 209}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2401, 844}, 0},
    },
    /* node 13: type 0, parent 12, next sibling -1, first child -1, next root -1 */
    .node13 = {0, {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 7053, -5012}, 0}},
    /* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 697, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
            .prim_count = {[6] = 35, [7] = 1, [16] = 1, [17] = 6},
            .bbox = {
                {-1576, -7557, -2953, 0}, {3068, 1997, 3123, 0}, {-1576, -7557, -2953, 0},
                {3068, -7557, -2953, 0}, {-1576, -7557, 3123, 0}, {-1576, 1997, -2953, 0},
            },
        },
        .vertices = {
            {2001, 921, -52, 0}, {1713, 866, -1045, 0}, {1766, 852, 1442, 0}, {1074, 858, -1651, 0},
            {706, 592, 2126, 0}, {-1355, -1538, 199, 0}, {-160, -1605, 2484, 0},
            {1905, -1221, 2161, 0}, {-702, -1518, -2212, 0}, {2503, -894, -196, 0},
            {2053, -497, -1799, 0}, {1907, -7557, -2954, 0}, {-415, -7557, -2954, 0},
            {1907, -7557, 3123, 0}, {3068, -7557, 85, 0}, {-1576, -7557, 85, 0},
            {-415, -7557, 3123, 0}, {1681, -7557, 1241, 0}, {-47, -7557, 1175, 0},
            {1398, -7557, -1315, 0}, {1828, -7557, -149, 0}, {-276, -7557, 116, 0},
            {249, -7557, -1544, 0}, {817, -7557, 1845, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 17}, {
            {2912, 2877, -134, 0}, {2101, 3208, -1438, 0}, {2399, 2803, 1779, 0},
            {870, 1819, -3566, 0}, {487, 1627, 3727, 0}, {-1468, 3744, 776, 0}, {827, 485, 3982, 0},
            {2811, 691, 2897, 0}, {-1668, 1229, -3534, 0}, {4024, 742, 174, 0},
            {2872, 995, -2745, 0}, {1631, 511, -3723, 0}, {-1534, -3085, -2216, 0},
            {1681, 493, 3703, 0}, {4087, 277, 4, 0}, {-3374, -2302, -311, 0}, {-2886, 353, 2885, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 7}, {
            {0, -4096, 0, 0}, {0, -4096, 0, 0}, {0, -4096, 0, 0}, {0, -4096, 0, 0},
            {0, -4096, 0, 0}, {0, -4096, 0, 0}, {0, -4096, 0, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(23, 3607), BAG2_COPY_OUT(18, 3602), BAG2_COPY_OUT(21, 3605),
            BAG2_COPY_OUT(22, 3606), BAG2_COPY_OUT(19, 3603), BAG2_COPY_OUT(20, 3604),
            BAG2_COPY_OUT(17, 3601),
        },
        .copy_in = {
            BAG2_COPY_IN(2563, 24), BAG2_COPY_IN(2570, 25), BAG2_COPY_IN(2568, 26),
            BAG2_COPY_IN(2572, 27), BAG2_COPY_IN(2571, 28), BAG2_COPY_IN(2560, 29),
            BAG2_COPY_IN(2566, 30), BAG2_COPY_IN(2561, 31), BAG2_COPY_IN(2573, 32),
        },
        .prims06 = {
            {{0, 4, 7, 6}, {701, 704, 703}, {0, 0}},
            {{0, 2, 0, 9}, {699, 697, 706}, {0, 0}},
            {{0, 6, 29, 4}, {703, 295, 701}, {0, 0}},
            {{0, 6, 7, 13}, {703, 704, 710}, {0, 0}},
            {{0, 15, 5, 16}, {712, 702, 713}, {0, 0}},
            {{0, 8, 5, 15}, {705, 702, 712}, {0, 0}},
            {{0, 10, 1, 3}, {707, 698, 700}, {0, 0}},
            {{0, 3, 28, 31}, {700, 306, 296}, {0, 0}},
            {{0, 1, 28, 3}, {698, 306, 700}, {0, 0}},
            {{0, 24, 28, 1}, {298, 306, 698}, {0, 0}},
            {{0, 2, 25, 24}, {699, 305, 298}, {0, 0}},
            {{0, 5, 8, 27}, {702, 705, 307}, {0, 0}},
            {{0, 11, 10, 8}, {708, 707, 705}, {0, 0}},
            {{0, 7, 9, 14}, {704, 706, 711}, {0, 0}},
            {{0, 4, 2, 7}, {701, 699, 704}, {0, 0}},
            {{0, 9, 7, 2}, {706, 704, 699}, {0, 0}},
            {{0, 16, 5, 6}, {713, 702, 703}, {0, 0}},
            {{0, 25, 2, 4}, {305, 699, 701}, {0, 0}},
            {{0, 3, 8, 10}, {700, 705, 707}, {0, 0}},
            {{0, 1, 0, 24}, {698, 697, 298}, {0, 0}},
            {{0, 15, 12, 8}, {712, 709, 705}, {0, 0}},
            {{0, 24, 0, 2}, {298, 697, 699}, {0, 0}},
            {{0, 14, 9, 10}, {711, 706, 707}, {0, 0}},
            {{0, 27, 30, 5}, {307, 301, 702}, {0, 0}},
            {{0, 6, 32, 29}, {703, 308, 295}, {0, 0}},
            {{0, 29, 25, 4}, {295, 305, 701}, {0, 0}},
            {{0, 31, 8, 3}, {296, 705, 700}, {0, 0}},
            {{0, 31, 27, 8}, {296, 307, 705}, {0, 0}},
            {{0, 30, 26, 6}, {301, 303, 703}, {0, 0}},
            {{0, 6, 5, 30}, {703, 702, 301}, {0, 0}},
            {{0, 6, 26, 32}, {703, 303, 308}, {0, 0}},
            {{0, 8, 12, 11}, {705, 709, 708}, {0, 0}},
            {{0, 10, 11, 14}, {707, 708, 711}, {0, 0}},
            {{0, 14, 13, 7}, {711, 710, 704}, {0, 0}},
            {{0, 13, 16, 6}, {710, 713, 703}, {0, 0}},
        },
        .prims07 = {
            {{1, 10, 9, 0}, {697, 706, 707, 698}},
        },
        .prims16 = {
            {{0, 23, 18, 16}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{18, 21, 15, 16}, {0, 0, 0, 0}},
            {{17, 13, 14, 20}, {0, 0, 0, 0}},
            {{23, 16, 13, 17}, {0, 0, 0, 0}},
            {{22, 12, 15, 21}, {0, 0, 0, 0}},
            {{19, 20, 14, 11}, {0, 0, 0, 0}},
            {{22, 19, 11, 12}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {5326, 1446, -1562}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 55, .normal_base = 721, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[4] = 6, [5] = 23, [6] = 19, [7] = 4, [8] = 2, [9] = 3},
            .bbox = {
                {-1541, -11599, -1832, 0}, {1768, 545, 1819, 0}, {-1876, -11599, 1119, 0},
                {-625, -11599, -2122, 0}, {953, -11599, 2211, 0}, {-1876, 545, 1119, 0},
            },
        },
        .vertices = {
            {487, 147, -1345, 0}, {-601, 147, -1580, 0}, {724, -675, 886, 0}, {1768, -2287, -65, 0},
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
            {2577, 427, -3155, 0}, {-2063, 338, -3522, 0}, {3164, -54, 2601, 0},
            {4085, 227, -189, 0}, {2362, 358, -3328, 0}, {-2263, 259, 3404, 0}, {-4069, 82, 465, 0},
            {-1571, 77, -3782, 0}, {1779, 260, 3681, 0}, {-399, -352, 4061, 0},
            {-3128, -147, 2640, 0}, {2322, -352, -3356, 0}, {-1586, -424, 3753, 0},
            {-2301, -398, -3365, 0}, {2180, -443, 3440, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 12}, {
            {4085, 227, -189, 0}, {2362, 358, -3328, 0}, {-2263, 259, 3404, 0}, {-4069, 82, 465, 0},
            {-1571, 77, -3782, 0}, {1779, 260, 3681, 0}, {4062, -434, 303, 0},
            {2322, -352, -3356, 0}, {-1586, -424, 3753, 0}, {-4073, -407, 142, 0},
            {-2301, -398, -3365, 0}, {2180, -443, 3440, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 12}, {
            {4085, 227, -189, 0}, {2362, 358, -3328, 0}, {-2263, 259, 3404, 0}, {-4069, 82, 465, 0},
            {-1571, 77, -3782, 0}, {1779, 260, 3681, 0}, {4062, -434, 303, 0},
            {2322, -352, -3356, 0}, {-1586, -424, 3753, 0}, {-4073, -407, 142, 0},
            {-2301, -398, -3365, 0}, {2180, -443, 3440, 0},
        } },
        .group3 = { {{140, 140, 140, 0}, 28}, {
            {2523, 3116, 4655, 0}, {2523, -3116, 4655, 0}, {4187, -4497, 0, 0},
            {2523, -3116, -4655, 0}, {1972, 5819, 0, 0}, {2523, 3116, -4655, 0},
            {5563, 963, 2424, 0}, {2628, 2783, -4806, 0}, {2628, 2783, 4806, 0},
            {2628, -2784, 4806, 0}, {2628, -2784, -4806, 0}, {5473, 1244, 2500, 0},
            {4187, 4497, 0, 0}, {1972, -5819, 0, 0}, {5473, -1244, 2500, 0},
            {5473, -1244, -2500, 0}, {5563, -964, 2424, 0}, {2210, -5293, 2202, 0},
            {5473, 1244, -2500, 0}, {2159, 5162, -2539, 0}, {5563, 963, -2424, 0},
            {5563, -964, -2424, 0}, {2213, 5295, 2193, 0}, {4058, 3029, -3479, 0},
            {2155, -5158, -2549, 0}, {4312, 3109, 3081, 0}, {4056, -3027, -3484, 0},
            {4310, -3107, 3086, 0},
        } },
        .group4 = { {{140, 140, 140, 0}, 15}, {
            {-3867, 0, 4774, 0}, {2202, -1953, -5393, 0}, {2206, 1958, -5390, 0},
            {-6143, 0, -82, 0}, {-3803, 0, -4825, 0}, {2660, -2159, 5100, 0},
            {2210, -5293, 2202, 0}, {2159, 5162, -2539, 0}, {2213, 5295, 2193, 0},
            {4058, 3029, -3479, 0}, {2155, -5158, -2549, 0}, {4312, 3109, 3081, 0},
            {4056, -3027, -3484, 0}, {4310, -3107, 3086, 0}, {2664, 2163, 5097, 0},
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
            BAG2_COPY_IN(3601, 55), BAG2_COPY_IN(3604, 56), BAG2_COPY_IN(3607, 57),
            BAG2_COPY_IN(3606, 58), BAG2_COPY_IN(3603, 59), BAG2_COPY_IN(3602, 60),
            BAG2_COPY_IN(3605, 61),
        },
        .prims04 = {
            {{0, 50, 52, 19}, {798, 800, 789}, {0, 0}, {{208, 45}, {208, 41}, {177, 45}}, 0x00, 7},
            {{0, 49, 45, 32}, {797, 795, 790}, {0, 0}, {{208, 4}, {208, 0}, {177, 0}}, 0x00, 7},
            {{0, 48, 51, 54}, {796, 799, 802}, {0, 0}, {{208, 0}, {208, 4}, {177, 0}}, 0x00, 7},
            {{0, 41, 21, 40}, {775, 762, 774}, {0, 0}, {{216, 147}, {231, 139}, {246, 147}}, 0x00, 4},
            {{0, 30, 31, 44}, {771, 772, 778}, {0, 0}, {{216, 147}, {231, 139}, {246, 147}}, 0x00, 4},
            {{0, 53, 43, 37}, {801, 794, 793}, {0, 0}, {{208, 41}, {208, 45}, {177, 45}}, 0x00, 7},
        },
        .prims05 = {
            {{48, 27, 25, 51}, {785, 766, 768, 782}, {{226, 225}, {226, 235}, {236, 235}, {236, 225}}, 0x00, 4, {0, 0}},
            {{31, 30, 18, 23}, {764, 760, 771, 772}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{31, 23, 24, 44}, {778, 765, 764, 772}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{26, 46, 44, 24}, {765, 778, 780, 767}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{54, 51, 53, 37}, {793, 801, 799, 802}, {{177, 45}, {208, 41}, {208, 4}, {177, 0}}, 0x00, 7, {0, 0}},
            {{46, 25, 30, 44}, {778, 771, 766, 780}, {{247, 147}, {216, 147}, {216, 172}, {247, 172}}, 0x00, 4, {0, 0}},
            {{28, 42, 40, 20}, {761, 774, 776, 769}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{34, 39, 38, 35}, {792, 792, 791, 791}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{52, 47, 46, 49}, {783, 780, 781, 786}, {{226, 235}, {236, 235}, {236, 225}, {226, 225}}, 0x00, 4, {0, 0}},
            {{21, 41, 22, 36}, {773, 763, 775, 762}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{29, 22, 41, 47}, {781, 775, 763, 770}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{21, 36, 20, 40}, {774, 761, 773, 762}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{45, 49, 46, 26}, {767, 780, 783, 779}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{42, 47, 41, 40}, {774, 775, 781, 776}, {{216, 232}, {247, 232}, {247, 208}, {216, 208}}, 0x00, 4, {0, 0}},
            {{19, 52, 49, 32}, {790, 797, 800, 789}, {{177, 0}, {208, 4}, {208, 41}, {177, 45}}, 0x00, 7, {0, 0}},
            {{25, 46, 47, 42}, {776, 781, 780, 766}, {{216, 208}, {247, 208}, {247, 172}, {216, 172}}, 0x00, 4, {0, 0}},
            {{51, 25, 42, 53}, {787, 776, 766, 785}, {{226, 235}, {236, 235}, {236, 225}, {226, 225}}, 0x00, 4, {0, 0}},
            {{35, 38, 19, 32}, {790, 789, 792, 792}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{50, 29, 47, 52}, {786, 781, 770, 784}, {{236, 225}, {226, 225}, {226, 235}, {236, 235}}, 0x00, 4, {0, 0}},
            {{27, 18, 30, 25}, {766, 771, 760, 768}, {{236, 235}, {236, 225}, {226, 225}, {226, 235}}, 0x00, 4, {0, 0}},
            {{33, 17, 39, 34}, {791, 791, 788, 788}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{54, 37, 17, 33}, {788, 788, 793, 802}, {{177, 0}, {177, 45}, {208, 45}, {208, 0}}, 0x00, 7, {0, 0}},
            {{43, 53, 42, 28}, {769, 776, 787, 777}, {{226, 235}, {236, 235}, {236, 225}, {226, 225}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 10, 9, 5}, {731, 730, 726}, {0, 0}},
            {{0, 60, 9, 10}, {715, 730, 731}, {0, 0}},
            {{0, 59, 0, 56}, {716, 721, 717}, {0, 0}},
            {{0, 56, 2, 55}, {717, 723, 714}, {0, 0}},
            {{0, 7, 15, 12}, {728, 734, 732}, {0, 0}},
            {{0, 56, 3, 8}, {717, 724, 729}, {0, 0}},
            {{0, 8, 16, 13}, {729, 735, 733}, {0, 0}},
            {{0, 9, 2, 8}, {730, 723, 729}, {0, 0}},
            {{0, 8, 5, 9}, {729, 726, 730}, {0, 0}},
            {{0, 10, 61, 60}, {731, 718, 715}, {0, 0}},
            {{0, 55, 2, 9}, {714, 723, 730}, {0, 0}},
            {{0, 9, 57, 55}, {730, 720, 714}, {0, 0}},
            {{0, 13, 5, 8}, {733, 726, 729}, {0, 0}},
            {{0, 12, 4, 7}, {732, 725, 728}, {0, 0}},
            {{0, 5, 6, 61}, {726, 727, 718}, {0, 0}},
            {{0, 5, 61, 10}, {726, 718, 731}, {0, 0}},
            {{0, 8, 2, 56}, {729, 723, 717}, {0, 0}},
            {{0, 61, 1, 58}, {718, 722, 719}, {0, 0}},
            {{0, 60, 57, 9}, {715, 720, 730}, {0, 0}},
        },
        .prims07 = {
            {{0, 59, 58, 1}, {722, 719, 716, 721}},
            {{0, 4, 3, 56}, {717, 724, 725, 721}},
            {{1, 61, 6, 7}, {728, 727, 718, 722}},
            {{1, 7, 4, 0}, {721, 725, 728, 722}},
        },
        .prims08 = {
            {{0, 3, 4, 12}, {736, 737, 743}, {748, 749, 755}, {{82, 166}, {100, 157}, {98, 248}}, 0x20, 2},
            {{0, 12, 11, 3}, {743, 742, 736}, {755, 754, 748}, {{98, 248}, {84, 248}, {82, 166}}, 0x20, 2},
        },
        .prims09 = {
            {{14, 15, 7, 6}, {739, 740, 746, 745}, {751, 752, 758, 757}, {{80, 166}, {108, 154}, {98, 248}, {84, 248}}, 0x20, 2, {0, 0}},
            {{13, 14, 6, 5}, {738, 739, 745, 744}, {750, 751, 757, 756}, {{69, 172}, {80, 166}, {84, 248}, {68, 248}}, 0x20, 2, {0, 0}},
            {{16, 8, 3, 11}, {742, 736, 741, 747}, {754, 748, 753, 759}, {{84, 248}, {82, 166}, {59, 175}, {68, 248}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {879, -8102, 25}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 36, .normal_base = 809, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 20, 18, 9}, {829, 827, 818}, {0, 0}},
            {{0, 27, 26, 37}, {836, 835, 743}, {0, 0}},
            {{0, 1, 0, 24}, {810, 809, 833}, {0, 0}},
            {{0, 18, 22, 25}, {827, 831, 834}, {0, 0}},
            {{0, 10, 9, 18}, {819, 818, 827}, {0, 0}},
            {{0, 10, 25, 24}, {819, 834, 833}, {0, 0}},
            {{0, 21, 2, 8}, {830, 811, 817}, {0, 0}},
            {{0, 22, 13, 11}, {831, 822, 820}, {0, 0}},
            {{0, 20, 12, 18}, {829, 821, 827}, {0, 0}},
            {{0, 2, 1, 26}, {811, 810, 835}, {0, 0}},
            {{0, 21, 28, 11}, {830, 837, 820}, {0, 0}},
            {{0, 26, 27, 8}, {835, 836, 817}, {0, 0}},
            {{0, 8, 27, 28}, {817, 836, 837}, {0, 0}},
            {{0, 28, 23, 22}, {837, 832, 831}, {0, 0}},
            {{0, 24, 26, 1}, {833, 835, 810}, {0, 0}},
            {{0, 20, 9, 21}, {829, 818, 830}, {0, 0}},
            {{0, 23, 38, 41}, {832, 744, 747}, {0, 0}},
            {{0, 21, 14, 20}, {830, 823, 829}, {0, 0}},
            {{0, 11, 28, 22}, {820, 837, 831}, {0, 0}},
            {{0, 41, 25, 23}, {747, 834, 832}, {0, 0}},
            {{0, 37, 40, 27}, {743, 746, 836}, {0, 0}},
            {{0, 26, 8, 2}, {835, 817, 811}, {0, 0}},
            {{0, 25, 22, 23}, {834, 831, 832}, {0, 0}},
            {{0, 11, 13, 14}, {820, 822, 823}, {0, 0}},
            {{0, 24, 0, 10}, {833, 809, 819}, {0, 0}},
            {{0, 28, 21, 8}, {837, 830, 817}, {0, 0}},
            {{0, 14, 21, 11}, {823, 830, 820}, {0, 0}},
            {{0, 18, 25, 10}, {827, 834, 819}, {0, 0}},
        },
        .prims07 = {
            {{12, 13, 22, 18}, {827, 831, 822, 821}},
            {{34, 35, 29, 7}, {816, 838, 844, 843}},
            {{0, 3, 6, 10}, {819, 815, 812, 809}},
            {{1, 4, 3, 0}, {809, 812, 813, 810}},
            {{5, 4, 1, 2}, {811, 810, 813, 814}},
            {{17, 16, 15, 19}, {828, 824, 825, 826}},
            {{15, 16, 13, 12}, {821, 822, 825, 824}},
            {{19, 15, 12, 20}, {829, 821, 824, 828}},
            {{17, 19, 20, 14}, {823, 829, 828, 826}},
            {{31, 4, 5, 32}, {841, 814, 813, 840}},
            {{31, 30, 3, 4}, {813, 812, 839, 840}},
            {{33, 6, 3, 30}, {839, 812, 815, 842}},
            {{33, 34, 7, 6}, {815, 816, 843, 842}},
            {{31, 32, 35, 30}, {839, 844, 841, 840}},
            {{32, 5, 29, 35}, {844, 838, 814, 841}},
            {{9, 7, 29, 21}, {830, 838, 816, 818}},
            {{33, 30, 35, 34}, {843, 844, 839, 842}},
            {{7, 9, 10, 6}, {815, 819, 818, 816}},
            {{17, 14, 13, 16}, {825, 822, 823, 826}},
            {{5, 2, 21, 29}, {838, 830, 811, 814}},
        },
        .prims08 = {
            {{0, 24, 36, 37}, {845, 742, 743}, {848, 803, 804}, {{84, 255}, {84, 240}, {97, 240}}, 0x20, 2},
            {{0, 28, 27, 40}, {853, 852, 746}, {856, 855, 807}, {{83, 255}, {70, 255}, {71, 241}}, 0x20, 2},
            {{0, 28, 39, 38}, {853, 745, 744}, {856, 806, 805}, {{83, 255}, {83, 241}, {96, 240}}, 0x20, 2},
            {{0, 24, 25, 41}, {845, 846, 747}, {848, 849, 808}, {{84, 255}, {69, 255}, {69, 240}}, 0x20, 2},
            {{0, 41, 36, 24}, {747, 742, 845}, {808, 803, 848}, {{69, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 38, 23, 28}, {744, 851, 853}, {805, 854, 856}, {{96, 240}, {98, 254}, {83, 255}}, 0x20, 2},
            {{0, 40, 39, 28}, {746, 745, 853}, {807, 806, 856}, {{71, 241}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 37, 26, 24}, {743, 847, 845}, {804, 850, 848}, {{97, 240}, {97, 255}, {84, 255}}, 0x20, 2},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -9892, -172}, 0},
    },
    /* node 17: type 0, parent 16, next sibling -1, first child -1, next root -1 */
    .node17 = {0, {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-872, -5338, 1320}, 0}},
    /* node 18: type 1, parent 9, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 857, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
            .prim_count = {[6] = 35, [7] = 1, [16] = 1, [17] = 6},
            .bbox = {
                {-1576, -7557, -3123, 0}, {3068, 1997, 2953, 0}, {-1576, -7557, -3123, 0},
                {3068, -7557, -3123, 0}, {-1576, -7557, 2953, 0}, {-1576, 1997, -3123, 0},
            },
        },
        .vertices = {
            {2001, 921, 52, 0}, {1713, 866, 1045, 0}, {1766, 852, -1442, 0}, {1074, 858, 1651, 0},
            {706, 592, -2126, 0}, {-1355, -1538, -199, 0}, {-160, -1605, -2484, 0},
            {1905, -1221, -2161, 0}, {-702, -1518, 2212, 0}, {2503, -894, 196, 0},
            {2053, -497, 1799, 0}, {1907, -7557, 2954, 0}, {-415, -7557, 2954, 0},
            {1907, -7557, -3123, 0}, {3068, -7557, -85, 0}, {-1576, -7557, -85, 0},
            {-415, -7557, -3123, 0}, {1681, -7557, -1241, 0}, {-47, -7557, -1175, 0},
            {1398, -7557, 1315, 0}, {1828, -7557, 149, 0}, {-276, -7557, -116, 0},
            {249, -7557, 1544, 0}, {817, -7557, -1845, 0},
        },
        .group0 = { {{234, 172, 28, 0}, 17}, {
            {2912, 2877, 134, 0}, {2101, 3208, 1438, 0}, {2399, 2803, -1779, 0},
            {870, 1819, 3566, 0}, {487, 1627, -3727, 0}, {-1468, 3744, -776, 0},
            {827, 485, -3982, 0}, {2811, 691, -2897, 0}, {-1668, 1229, 3534, 0},
            {4024, 742, -174, 0}, {2872, 995, 2745, 0}, {1631, 511, 3723, 0},
            {-1534, -3085, 2216, 0}, {1681, 493, -3703, 0}, {4087, 277, -4, 0},
            {-3374, -2302, 311, 0}, {-2886, 353, -2885, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 7}, {
            {0, -4096, 0, 0}, {0, -4096, 0, 0}, {0, -4096, 0, 0}, {0, -4096, 0, 0},
            {0, -4096, 0, 0}, {0, -4096, 0, 0}, {0, -4096, 0, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(23, 4631), BAG2_COPY_OUT(18, 4626), BAG2_COPY_OUT(21, 4629),
            BAG2_COPY_OUT(22, 4630), BAG2_COPY_OUT(19, 4627), BAG2_COPY_OUT(20, 4628),
            BAG2_COPY_OUT(17, 4625),
        },
        .copy_in = {
            BAG2_COPY_IN(2310, 24), BAG2_COPY_IN(2311, 25), BAG2_COPY_IN(2307, 26),
            BAG2_COPY_IN(2309, 27), BAG2_COPY_IN(2313, 28), BAG2_COPY_IN(2305, 29),
            BAG2_COPY_IN(2308, 30), BAG2_COPY_IN(2306, 31), BAG2_COPY_IN(2304, 32),
        },
        .prims06 = {
            {{0, 6, 7, 4}, {863, 864, 861}, {0, 0}},
            {{0, 9, 0, 2}, {866, 857, 859}, {0, 0}},
            {{0, 4, 29, 6}, {861, 280, 863}, {0, 0}},
            {{0, 13, 7, 6}, {870, 864, 863}, {0, 0}},
            {{0, 16, 5, 15}, {873, 862, 872}, {0, 0}},
            {{0, 15, 5, 8}, {872, 862, 865}, {0, 0}},
            {{0, 3, 1, 10}, {860, 858, 867}, {0, 0}},
            {{0, 31, 28, 3}, {281, 288, 860}, {0, 0}},
            {{0, 3, 28, 1}, {860, 288, 858}, {0, 0}},
            {{0, 1, 28, 24}, {858, 288, 285}, {0, 0}},
            {{0, 24, 25, 2}, {285, 286, 859}, {0, 0}},
            {{0, 27, 8, 5}, {284, 865, 862}, {0, 0}},
            {{0, 8, 10, 11}, {865, 867, 868}, {0, 0}},
            {{0, 14, 9, 7}, {871, 866, 864}, {0, 0}},
            {{0, 7, 2, 4}, {864, 859, 861}, {0, 0}},
            {{0, 2, 7, 9}, {859, 864, 866}, {0, 0}},
            {{0, 6, 5, 16}, {863, 862, 873}, {0, 0}},
            {{0, 4, 2, 25}, {861, 859, 286}, {0, 0}},
            {{0, 10, 8, 3}, {867, 865, 860}, {0, 0}},
            {{0, 24, 0, 1}, {285, 857, 858}, {0, 0}},
            {{0, 8, 12, 15}, {865, 869, 872}, {0, 0}},
            {{0, 2, 0, 24}, {859, 857, 285}, {0, 0}},
            {{0, 10, 9, 14}, {867, 866, 871}, {0, 0}},
            {{0, 5, 30, 27}, {862, 283, 284}, {0, 0}},
            {{0, 29, 32, 6}, {280, 279, 863}, {0, 0}},
            {{0, 4, 25, 29}, {861, 286, 280}, {0, 0}},
            {{0, 3, 8, 31}, {860, 865, 281}, {0, 0}},
            {{0, 8, 27, 31}, {865, 284, 281}, {0, 0}},
            {{0, 6, 26, 30}, {863, 282, 283}, {0, 0}},
            {{0, 30, 5, 6}, {283, 862, 863}, {0, 0}},
            {{0, 32, 26, 6}, {279, 282, 863}, {0, 0}},
            {{0, 11, 12, 8}, {868, 869, 865}, {0, 0}},
            {{0, 14, 11, 10}, {871, 868, 867}, {0, 0}},
            {{0, 7, 13, 14}, {864, 870, 871}, {0, 0}},
            {{0, 6, 16, 13}, {863, 873, 870}, {0, 0}},
        },
        .prims07 = {
            {{1, 0, 9, 10}, {867, 866, 857, 858}},
        },
        .prims16 = {
            {{0, 16, 18, 23}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{18, 16, 15, 21}, {0, 0, 0, 0}},
            {{17, 20, 14, 13}, {0, 0, 0, 0}},
            {{23, 17, 13, 16}, {0, 0, 0, 0}},
            {{22, 21, 15, 12}, {0, 0, 0, 0}},
            {{19, 11, 14, 20}, {0, 0, 0, 0}},
            {{22, 12, 11, 19}, {0, 0, 0, 0}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {5326, 1446, 1562}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 17, .normal_base = 881, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 15, [7] = 4, [8] = 6, [9] = 3},
            .bbox = {
                {-1541, -9564, -1819, 0}, {1768, 545, 1832, 0}, {-2216, -9564, -380, 0},
                {332, -9564, -2083, 0}, {-384, -9564, 2360, 0}, {-2216, 545, -380, 0},
            },
        },
        .vertices = {
            {487, 147, 1345, 0}, {-601, 147, 1580, 0}, {724, -675, -886, 0}, {1768, -2287, 65, 0},
            {824, -1278, 1553, 0}, {-740, -3085, -1305, 0}, {-1541, -2395, -254, 0},
            {-738, -1286, 1833, 0}, {732, -3144, -1479, 0}, {-153, -1349, -1218, 0},
            {-764, -731, -815, 0}, {892, -9564, 199, 0}, {608, -9564, 1138, 0},
            {-405, -9564, -871, 0}, {-689, -9564, 199, 0}, {-405, -9564, 1138, 0},
            {608, -9564, -871, 0},
        },
        .group0 = { {{144, 74, 32, 0}, 11}, {
            {2577, 427, 3155, 0}, {-2063, 338, 3522, 0}, {3164, -54, -2601, 0}, {4085, 227, 189, 0},
            {2362, 358, 3328, 0}, {-2263, 259, -3404, 0}, {-4069, 82, -465, 0},
            {-1571, 77, 3782, 0}, {1779, 260, -3681, 0}, {-399, -352, -4061, 0},
            {-3128, -147, -2640, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 8}, {
            {-2263, 259, -3404, 0}, {-4069, 82, -465, 0}, {-1571, 77, 3782, 0},
            {1779, 260, -3681, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {-4073, -407, -142, 0}, {-2301, -398, 3365, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 8}, {
            {-2263, 259, -3404, 0}, {-4069, 82, -465, 0}, {-1571, 77, 3782, 0},
            {1779, 260, -3681, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {-4073, -407, -142, 0}, {-2301, -398, 3365, 0},
        } },
        .group3 = { {{144, 74, 32, 0}, 8}, {
            {4085, 227, 189, 0}, {2362, 358, 3328, 0}, {-1571, 77, 3782, 0}, {1779, 260, -3681, 0},
            {4062, -434, -303, 0}, {2322, -352, 3356, 0}, {-1586, -424, -3753, 0},
            {2180, -443, -3440, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 8}, {
            {4085, 227, 189, 0}, {2362, 358, 3328, 0}, {-1571, 77, 3782, 0}, {1779, 260, -3681, 0},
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
            BAG2_COPY_IN(4625, 17), BAG2_COPY_IN(4628, 18), BAG2_COPY_IN(4631, 19),
            BAG2_COPY_IN(4630, 20), BAG2_COPY_IN(4627, 21), BAG2_COPY_IN(4626, 22),
            BAG2_COPY_IN(4629, 23),
        },
        .prims06 = {
            {{0, 5, 9, 10}, {886, 890, 891}, {0, 0}},
            {{0, 10, 9, 22}, {891, 890, 875}, {0, 0}},
            {{0, 18, 0, 21}, {877, 881, 876}, {0, 0}},
            {{0, 17, 2, 18}, {874, 883, 877}, {0, 0}},
            {{0, 8, 3, 18}, {889, 884, 877}, {0, 0}},
            {{0, 8, 2, 9}, {889, 883, 890}, {0, 0}},
            {{0, 9, 5, 8}, {890, 886, 889}, {0, 0}},
            {{0, 22, 23, 10}, {875, 878, 891}, {0, 0}},
            {{0, 9, 2, 17}, {890, 883, 874}, {0, 0}},
            {{0, 17, 19, 9}, {874, 880, 890}, {0, 0}},
            {{0, 23, 6, 5}, {878, 887, 886}, {0, 0}},
            {{0, 10, 23, 5}, {891, 878, 886}, {0, 0}},
            {{0, 18, 2, 8}, {877, 883, 889}, {0, 0}},
            {{0, 20, 1, 23}, {879, 882, 878}, {0, 0}},
            {{0, 9, 19, 22}, {890, 880, 875}, {0, 0}},
        },
        .prims07 = {
            {{0, 1, 20, 21}, {876, 879, 882, 881}},
            {{0, 18, 3, 4}, {885, 884, 877, 881}},
            {{1, 7, 6, 23}, {878, 887, 888, 882}},
            {{1, 0, 4, 7}, {888, 885, 881, 882}},
        },
        .prims08 = {
            {{0, 12, 15, 7}, {896, 899, 894}, {904, 907, 902}, {{60, 241}, {71, 241}, {62, 132}}, 0x20, 2},
            {{0, 12, 4, 3}, {913, 909, 908}, {921, 917, 916}, {{97, 240}, {104, 130}, {82, 141}}, 0x20, 2},
            {{0, 13, 16, 8}, {914, 915, 911}, {922, 923, 919}, {{58, 242}, {69, 240}, {61, 151}}, 0x20, 2},
            {{0, 8, 5, 13}, {895, 892, 897}, {903, 900, 905}, {{117, 153}, {103, 151}, {96, 240}}, 0x20, 2},
            {{0, 3, 11, 12}, {908, 912, 913}, {916, 920, 921}, {{82, 141}, {84, 240}, {97, 240}}, 0x20, 2},
            {{0, 7, 4, 12}, {910, 909, 913}, {918, 917, 921}, {{124, 131}, {104, 130}, {97, 240}}, 0x20, 2},
        },
        .prims09 = {
            {{14, 6, 7, 15}, {899, 894, 893, 898}, {907, 902, 901, 906}, {{71, 241}, {62, 132}, {86, 145}, {83, 241}}, 0x20, 2, {0, 0}},
            {{13, 5, 6, 14}, {898, 893, 892, 897}, {906, 901, 900, 905}, {{83, 241}, {86, 145}, {103, 151}, {96, 240}}, 0x20, 2, {0, 0}},
            {{16, 11, 3, 8}, {911, 908, 912, 915}, {919, 916, 920, 923}, {{61, 151}, {82, 141}, {84, 240}, {69, 240}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {879, -8102, -25}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 36, .normal_base = 930, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 9, 18, 20}, {939, 948, 950}, {0, 0}},
            {{0, 37, 26, 27}, {913, 956, 957}, {0, 0}},
            {{0, 24, 0, 1}, {954, 930, 931}, {0, 0}},
            {{0, 25, 22, 18}, {955, 952, 948}, {0, 0}},
            {{0, 18, 9, 10}, {948, 939, 940}, {0, 0}},
            {{0, 24, 25, 10}, {954, 955, 940}, {0, 0}},
            {{0, 8, 2, 21}, {938, 932, 951}, {0, 0}},
            {{0, 11, 13, 22}, {941, 943, 952}, {0, 0}},
            {{0, 18, 12, 20}, {948, 942, 950}, {0, 0}},
            {{0, 26, 1, 2}, {956, 931, 932}, {0, 0}},
            {{0, 11, 28, 21}, {941, 958, 951}, {0, 0}},
            {{0, 8, 27, 26}, {938, 957, 956}, {0, 0}},
            {{0, 28, 27, 8}, {958, 957, 938}, {0, 0}},
            {{0, 22, 23, 28}, {952, 953, 958}, {0, 0}},
            {{0, 1, 26, 24}, {931, 956, 954}, {0, 0}},
            {{0, 21, 9, 20}, {951, 939, 950}, {0, 0}},
            {{0, 41, 38, 23}, {915, 914, 953}, {0, 0}},
            {{0, 20, 14, 21}, {950, 944, 951}, {0, 0}},
            {{0, 22, 28, 11}, {952, 958, 941}, {0, 0}},
            {{0, 23, 25, 41}, {953, 955, 915}, {0, 0}},
            {{0, 27, 40, 37}, {957, 899, 913}, {0, 0}},
            {{0, 2, 8, 26}, {932, 938, 956}, {0, 0}},
            {{0, 23, 22, 25}, {953, 952, 955}, {0, 0}},
            {{0, 14, 13, 11}, {944, 943, 941}, {0, 0}},
            {{0, 10, 0, 24}, {940, 930, 954}, {0, 0}},
            {{0, 8, 21, 28}, {938, 951, 958}, {0, 0}},
            {{0, 11, 21, 14}, {941, 951, 944}, {0, 0}},
            {{0, 10, 25, 18}, {940, 955, 948}, {0, 0}},
        },
        .prims07 = {
            {{12, 18, 22, 13}, {943, 952, 948, 942}},
            {{34, 7, 29, 35}, {965, 959, 937, 964}},
            {{0, 10, 6, 3}, {933, 936, 940, 930}},
            {{1, 0, 3, 4}, {934, 933, 930, 931}},
            {{5, 2, 1, 4}, {934, 931, 932, 935}},
            {{17, 19, 15, 16}, {946, 945, 949, 947}},
            {{15, 12, 13, 16}, {946, 943, 942, 945}},
            {{19, 20, 12, 15}, {945, 942, 950, 949}},
            {{17, 14, 20, 19}, {949, 950, 944, 947}},
            {{31, 32, 5, 4}, {934, 935, 962, 961}},
            {{31, 4, 3, 30}, {960, 933, 934, 961}},
            {{33, 30, 3, 6}, {936, 933, 960, 963}},
            {{33, 6, 7, 34}, {964, 937, 936, 963}},
            {{31, 30, 35, 32}, {962, 965, 960, 961}},
            {{32, 35, 29, 5}, {935, 959, 965, 962}},
            {{9, 21, 29, 7}, {937, 959, 951, 939}},
            {{33, 34, 35, 30}, {960, 965, 964, 963}},
            {{7, 6, 10, 9}, {939, 940, 936, 937}},
            {{17, 16, 13, 14}, {944, 943, 946, 947}},
            {{5, 29, 21, 2}, {932, 951, 959, 935}},
        },
        .prims08 = {
            {{0, 37, 36, 24}, {913, 912, 966}, {925, 924, 969}, {{97, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 40, 27, 28}, {899, 973, 974}, {928, 976, 977}, {{71, 241}, {70, 255}, {83, 255}}, 0x20, 2},
            {{0, 38, 39, 28}, {914, 898, 974}, {926, 927, 977}, {{96, 240}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 41, 25, 24}, {915, 967, 966}, {929, 970, 969}, {{69, 240}, {69, 255}, {84, 255}}, 0x20, 2},
            {{0, 24, 36, 41}, {966, 912, 915}, {969, 924, 929}, {{84, 255}, {84, 240}, {69, 240}}, 0x20, 2},
            {{0, 28, 23, 38}, {974, 972, 914}, {977, 975, 926}, {{83, 255}, {98, 254}, {96, 240}}, 0x20, 2},
            {{0, 28, 39, 40}, {974, 898, 899}, {977, 927, 928}, {{83, 255}, {83, 241}, {71, 241}}, 0x20, 2},
            {{0, 24, 26, 37}, {966, 968, 913}, {969, 971, 925}, {{84, 255}, {97, 255}, {97, 240}}, 0x20, 2},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, -9892, 172}, 0},
    },
    /* node 21: type 0, parent 20, next sibling -1, first child -1, next root -1 */
    .node21 = {0, {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-872, -5338, -1320}, 0}},
    /* node 22: type 1, parent -1, next sibling -1, first child 23, next root 29 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 49, .normal_base = 978, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 10, 16, 17}, {988, 994, 995}, {0, 0}},
            {{0, 14, 50, 52}, {992, 742, 743}, {0, 0}},
            {{0, 3, 4, 15}, {981, 982, 993}, {0, 0}},
            {{0, 20, 0, 52}, {998, 978, 743}, {0, 0}},
            {{0, 11, 20, 54}, {989, 998, 746}, {0, 0}},
            {{0, 11, 51, 49}, {989, 745, 744}, {0, 0}},
            {{0, 6, 3, 10}, {984, 981, 988}, {0, 0}},
            {{0, 24, 21, 14}, {1002, 999, 992}, {0, 0}},
            {{0, 16, 15, 22}, {994, 993, 1000}, {0, 0}},
            {{0, 19, 17, 16}, {997, 995, 994}, {0, 0}},
            {{0, 19, 22, 14}, {997, 1000, 992}, {0, 0}},
            {{0, 15, 16, 3}, {993, 994, 981}, {0, 0}},
            {{0, 11, 23, 12}, {989, 1001, 990}, {0, 0}},
            {{0, 14, 21, 19}, {992, 999, 997}, {0, 0}},
            {{0, 23, 1, 12}, {1001, 979, 990}, {0, 0}},
            {{0, 15, 4, 2}, {993, 982, 980}, {0, 0}},
            {{0, 10, 3, 16}, {988, 981, 994}, {0, 0}},
            {{0, 1, 24, 0}, {979, 1002, 978}, {0, 0}},
            {{0, 23, 11, 2}, {1001, 989, 980}, {0, 0}},
            {{0, 10, 9, 6}, {988, 987, 984}, {0, 0}},
            {{0, 0, 20, 12}, {978, 998, 990}, {0, 0}},
            {{0, 12, 20, 11}, {990, 998, 989}, {0, 0}},
            {{0, 11, 13, 15}, {989, 991, 993}, {0, 0}},
            {{0, 14, 0, 24}, {992, 978, 1002}, {0, 0}},
            {{0, 10, 17, 23}, {988, 995, 1001}, {0, 0}},
            {{0, 14, 22, 53}, {992, 1000, 747}, {0, 0}},
            {{0, 13, 49, 53}, {991, 744, 747}, {0, 0}},
            {{0, 23, 5, 10}, {1001, 983, 988}, {0, 0}},
            {{0, 2, 11, 15}, {980, 989, 993}, {0, 0}},
            {{0, 53, 22, 13}, {747, 1000, 991}, {0, 0}},
            {{0, 53, 50, 14}, {747, 742, 992}, {0, 0}},
            {{0, 49, 13, 11}, {744, 991, 989}, {0, 0}},
            {{0, 54, 51, 11}, {746, 745, 989}, {0, 0}},
            {{0, 52, 0, 14}, {743, 978, 992}, {0, 0}},
            {{0, 52, 54, 20}, {743, 746, 998}, {0, 0}},
            {{0, 0, 12, 1}, {978, 990, 979}, {0, 0}},
            {{0, 22, 15, 13}, {1000, 993, 991}, {0, 0}},
            {{0, 2, 4, 5}, {980, 982, 983}, {0, 0}},
            {{0, 16, 22, 19}, {994, 1000, 997}, {0, 0}},
            {{0, 5, 23, 2}, {983, 1001, 980}, {0, 0}},
            {{0, 40, 24, 1}, {1018, 1002, 979}, {0, 0}},
            {{0, 1, 39, 40}, {979, 1017, 1018}, {0, 0}},
        },
        .prims07 = {
            {{8, 7, 6, 9}, {987, 984, 985, 986}},
            {{7, 4, 3, 6}, {984, 981, 982, 985}},
            {{8, 9, 10, 5}, {983, 988, 987, 986}},
            {{18, 1, 23, 17}, {995, 1001, 979, 996}},
            {{35, 36, 34, 33}, {1011, 1012, 1014, 1013}},
            {{8, 5, 4, 7}, {985, 982, 983, 986}},
            {{48, 46, 45, 47}, {1025, 1023, 1024, 1026}},
            {{25, 26, 21, 18}, {996, 999, 1004, 1003}},
            {{17, 27, 25, 18}, {996, 1003, 1005, 995}},
            {{28, 19, 21, 26}, {1004, 999, 997, 1006}},
            {{27, 17, 19, 28}, {1006, 997, 995, 1005}},
            {{30, 27, 28, 29}, {1007, 1006, 1005, 1008}},
            {{28, 26, 31, 29}, {1007, 1009, 1004, 1006}},
            {{32, 31, 26, 25}, {1003, 1004, 1009, 1010}},
            {{30, 32, 25, 27}, {1005, 1003, 1010, 1008}},
            {{34, 30, 29, 33}, {1011, 1007, 1008, 1012}},
            {{29, 31, 35, 33}, {1011, 1013, 1009, 1007}},
            {{36, 35, 31, 32}, {1010, 1009, 1013, 1014}},
            {{34, 36, 32, 30}, {1008, 1010, 1014, 1012}},
            {{38, 18, 21, 37}, {1015, 999, 996, 1016}},
            {{38, 39, 1, 18}, {996, 979, 1017, 1016}},
            {{40, 37, 21, 24}, {1002, 999, 1015, 1018}},
            {{41, 42, 39, 38}, {1016, 1017, 1020, 1019}},
            {{41, 38, 37, 43}, {1021, 1015, 1016, 1019}},
            {{44, 43, 37, 40}, {1018, 1015, 1021, 1022}},
            {{39, 42, 44, 40}, {1018, 1022, 1020, 1017}},
            {{46, 42, 41, 45}, {1023, 1019, 1020, 1024}},
            {{45, 41, 43, 47}, {1025, 1021, 1019, 1023}},
            {{48, 47, 43, 44}, {1022, 1021, 1025, 1026}},
            {{46, 48, 44, 42}, {1020, 1022, 1026, 1024}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {6205, 26252, -232}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 49, .normal_base = 1027, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 34, [7] = 30, [8] = 8},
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
        .group0 = { {{144, 74, 32, 0}, 49}, {
            {2106, 877, 3402, 0}, {-1461, 37, 3827, 0}, {-3221, 719, 2427, 0},
            {879, -920, -3893, 0}, {-4025, 319, -691, 0}, {-1905, -1011, 3482, 0},
            {1978, -2643, -2425, 0}, {-3280, -2161, 1161, 0}, {-1291, -967, 3765, 0},
            {1978, -1746, 3133, 0}, {2381, -3318, -317, 0}, {-3903, 733, 1004, 0},
            {-3108, 468, 2626, 0}, {-1577, 1857, -3293, 0}, {4086, 291, -5, 0},
            {-1592, 2324, -2974, 0}, {856, -566, -3965, 0}, {-2616, -1474, -2786, 0},
            {-4036, 699, -16, 0}, {2819, 167, -2967, 0}, {-1120, 1060, 3794, 0},
            {3944, -1105, -66, 0}, {1365, 962, -3740, 0}, {-2592, -2116, 2363, 0},
            {3172, -480, 2546, 0}, {-1494, 1633, 3446, 0}, {1966, -2426, 2651, 0},
            {-1871, 1744, -3199, 0}, {1522, -2181, -3115, 0}, {-1008, -2962, -2643, 0},
            {-120, 2701, -3077, 0}, {-528, -3070, 2659, 0}, {494, 2611, 3117, 0},
            {-3030, -258, -2744, 0}, {-501, 3583, -1920, 0}, {-3161, -89, 2603, 0},
            {-187, 3630, 1889, 0}, {821, -3320, -2255, 0}, {-1351, 2126, -3230, 0},
            {-1372, 2615, 2838, 0}, {923, -2112, 3386, 0}, {614, 2200, -3400, 0},
            {407, 2783, 2978, 0}, {-1810, -3048, -2052, 0}, {-1573, -2353, 2961, 0},
            {328, 3021, -2747, 0}, {-249, 3842, 1399, 0}, {-3319, 552, -2336, 0},
            {-3446, 282, 2196, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 3}, {
            {2106, 877, 3402, 0}, {4086, 291, -5, 0}, {3960, 352, -988, 0},
        } },
        .group2 = { {{253, 184, 128, 0}, 3}, {
            {2106, 877, 3402, 0}, {4086, 291, -5, 0}, {3960, 352, -988, 0},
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
            {{0, 17, 16, 10}, {1044, 1043, 1037}, {0, 0}},
            {{0, 15, 4, 3}, {1042, 1031, 1030}, {0, 0}},
            {{0, 52, 0, 20}, {913, 1027, 1047}, {0, 0}},
            {{0, 10, 3, 6}, {1037, 1030, 1033}, {0, 0}},
            {{0, 14, 21, 24}, {1041, 1048, 1051}, {0, 0}},
            {{0, 22, 15, 16}, {1049, 1042, 1043}, {0, 0}},
            {{0, 16, 17, 19}, {1043, 1044, 1046}, {0, 0}},
            {{0, 14, 22, 19}, {1041, 1049, 1046}, {0, 0}},
            {{0, 3, 16, 15}, {1030, 1043, 1042}, {0, 0}},
            {{0, 12, 23, 11}, {1039, 1050, 1038}, {0, 0}},
            {{0, 19, 21, 14}, {1046, 1048, 1041}, {0, 0}},
            {{0, 12, 1, 23}, {1039, 1028, 1050}, {0, 0}},
            {{0, 2, 4, 15}, {1029, 1031, 1042}, {0, 0}},
            {{0, 16, 3, 10}, {1043, 1030, 1037}, {0, 0}},
            {{0, 0, 24, 1}, {1027, 1051, 1028}, {0, 0}},
            {{0, 2, 11, 23}, {1029, 1038, 1050}, {0, 0}},
            {{0, 6, 9, 10}, {1033, 1036, 1037}, {0, 0}},
            {{0, 12, 20, 0}, {1039, 1047, 1027}, {0, 0}},
            {{0, 11, 20, 12}, {1038, 1047, 1039}, {0, 0}},
            {{0, 15, 13, 11}, {1042, 1040, 1038}, {0, 0}},
            {{0, 24, 0, 14}, {1051, 1027, 1041}, {0, 0}},
            {{0, 23, 17, 10}, {1050, 1044, 1037}, {0, 0}},
            {{0, 53, 49, 13}, {915, 914, 1040}, {0, 0}},
            {{0, 10, 5, 23}, {1037, 1032, 1050}, {0, 0}},
            {{0, 15, 11, 2}, {1042, 1038, 1029}, {0, 0}},
            {{0, 13, 22, 53}, {1040, 1049, 915}, {0, 0}},
            {{0, 20, 54, 52}, {1047, 899, 913}, {0, 0}},
            {{0, 1, 12, 0}, {1028, 1039, 1027}, {0, 0}},
            {{0, 13, 15, 22}, {1040, 1042, 1049}, {0, 0}},
            {{0, 5, 4, 2}, {1032, 1031, 1029}, {0, 0}},
            {{0, 19, 22, 16}, {1046, 1049, 1043}, {0, 0}},
            {{0, 2, 23, 5}, {1029, 1050, 1032}, {0, 0}},
            {{0, 1, 24, 40}, {1028, 1051, 1067}, {0, 0}},
            {{0, 40, 39, 1}, {1067, 1066, 1028}, {0, 0}},
        },
        .prims07 = {
            {{8, 9, 6, 7}, {1034, 1033, 1036, 1035}},
            {{7, 6, 3, 4}, {1031, 1030, 1033, 1034}},
            {{8, 5, 10, 9}, {1036, 1037, 1032, 1035}},
            {{18, 17, 23, 1}, {1028, 1050, 1044, 1045}},
            {{35, 33, 34, 36}, {1063, 1061, 1060, 1062}},
            {{8, 7, 4, 5}, {1032, 1031, 1034, 1035}},
            {{48, 47, 45, 46}, {1073, 1072, 1074, 1075}},
            {{25, 18, 21, 26}, {1053, 1048, 1045, 1052}},
            {{17, 18, 25, 27}, {1054, 1052, 1045, 1044}},
            {{28, 26, 21, 19}, {1046, 1048, 1053, 1055}},
            {{27, 28, 19, 17}, {1044, 1046, 1055, 1054}},
            {{30, 29, 28, 27}, {1054, 1055, 1056, 1057}},
            {{28, 29, 31, 26}, {1053, 1058, 1056, 1055}},
            {{32, 25, 26, 31}, {1058, 1053, 1052, 1059}},
            {{30, 27, 25, 32}, {1059, 1052, 1054, 1057}},
            {{34, 33, 29, 30}, {1057, 1056, 1060, 1061}},
            {{29, 33, 35, 31}, {1058, 1062, 1060, 1056}},
            {{36, 32, 31, 35}, {1062, 1058, 1059, 1063}},
            {{34, 30, 32, 36}, {1063, 1059, 1057, 1061}},
            {{38, 37, 21, 18}, {1045, 1048, 1064, 1065}},
            {{38, 18, 1, 39}, {1066, 1028, 1045, 1065}},
            {{40, 24, 21, 37}, {1064, 1048, 1051, 1067}},
            {{41, 38, 39, 42}, {1069, 1066, 1065, 1068}},
            {{41, 43, 37, 38}, {1065, 1064, 1070, 1068}},
            {{44, 40, 37, 43}, {1070, 1064, 1067, 1071}},
            {{39, 40, 44, 42}, {1069, 1071, 1067, 1066}},
            {{46, 45, 41, 42}, {1069, 1068, 1072, 1073}},
            {{45, 47, 43, 41}, {1068, 1070, 1074, 1072}},
            {{48, 44, 43, 47}, {1074, 1070, 1071, 1075}},
            {{46, 42, 44, 48}, {1075, 1071, 1069, 1073}},
        },
        .prims08 = {
            {{0, 52, 50, 14}, {913, 912, 1077}, {925, 924, 1080}, {{97, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 54, 20, 11}, {899, 1084, 1082}, {928, 1087, 1085}, {{71, 241}, {70, 255}, {83, 255}}, 0x20, 2},
            {{0, 49, 51, 11}, {914, 898, 1082}, {926, 927, 1085}, {{96, 240}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 53, 22, 14}, {915, 1078, 1077}, {929, 1081, 1080}, {{69, 240}, {69, 255}, {84, 255}}, 0x20, 2},
            {{0, 14, 50, 53}, {1077, 912, 915}, {1080, 924, 929}, {{84, 255}, {84, 240}, {69, 240}}, 0x20, 2},
            {{0, 11, 13, 49}, {1082, 1083, 914}, {1085, 1086, 926}, {{83, 255}, {98, 254}, {96, 240}}, 0x20, 2},
            {{0, 11, 51, 54}, {1082, 898, 899}, {1085, 927, 928}, {{83, 255}, {83, 241}, {71, 241}}, 0x20, 2},
            {{0, 14, 0, 52}, {1077, 1076, 913}, {1080, 1079, 925}, {{84, 255}, {97, 255}, {97, 240}}, 0x20, 2},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-12410, 0, 0}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 44, .normal_base = 1088, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 24, 22, 35}, {1112, 1110, 1123}, {0, 0}},
            {{0, 20, 44, 47}, {1108, 742, 743}, {0, 0}},
            {{0, 1, 2, 21}, {1089, 1090, 1109}, {0, 0}},
            {{0, 25, 14, 47}, {1113, 1102, 743}, {0, 0}},
            {{0, 6, 25, 49}, {1094, 1113, 746}, {0, 0}},
            {{0, 6, 45, 46}, {1094, 745, 744}, {0, 0}},
            {{0, 17, 1, 35}, {1105, 1089, 1123}, {0, 0}},
            {{0, 7, 26, 20}, {1095, 1114, 1108}, {0, 0}},
            {{0, 27, 35, 1}, {1115, 1123, 1089}, {0, 0}},
            {{0, 24, 27, 20}, {1112, 1115, 1108}, {0, 0}},
            {{0, 6, 28, 18}, {1094, 1116, 1106}, {0, 0}},
            {{0, 20, 26, 24}, {1108, 1114, 1112}, {0, 0}},
            {{0, 28, 15, 18}, {1116, 1103, 1106}, {0, 0}},
            {{0, 19, 21, 2}, {1107, 1109, 1090}, {0, 0}},
            {{0, 2, 0, 19}, {1090, 1088, 1107}, {0, 0}},
            {{0, 15, 7, 14}, {1103, 1095, 1102}, {0, 0}},
            {{0, 28, 6, 0}, {1116, 1094, 1088}, {0, 0}},
            {{0, 35, 5, 17}, {1123, 1093, 1105}, {0, 0}},
            {{0, 14, 25, 18}, {1102, 1113, 1106}, {0, 0}},
            {{0, 18, 25, 6}, {1106, 1113, 1094}, {0, 0}},
            {{0, 0, 6, 19}, {1088, 1094, 1107}, {0, 0}},
            {{0, 20, 14, 7}, {1108, 1102, 1095}, {0, 0}},
            {{0, 35, 22, 28}, {1123, 1110, 1116}, {0, 0}},
            {{0, 20, 27, 48}, {1108, 1115, 747}, {0, 0}},
            {{0, 19, 46, 48}, {1107, 744, 747}, {0, 0}},
            {{0, 28, 16, 35}, {1116, 1104, 1123}, {0, 0}},
            {{0, 48, 27, 19}, {747, 1115, 1107}, {0, 0}},
            {{0, 48, 44, 20}, {747, 742, 1108}, {0, 0}},
            {{0, 46, 19, 6}, {744, 1107, 1094}, {0, 0}},
            {{0, 49, 45, 6}, {746, 745, 1094}, {0, 0}},
            {{0, 47, 14, 20}, {743, 1102, 1108}, {0, 0}},
            {{0, 47, 49, 25}, {743, 746, 1113}, {0, 0}},
            {{0, 14, 18, 15}, {1102, 1106, 1103}, {0, 0}},
            {{0, 27, 21, 19}, {1115, 1109, 1107}, {0, 0}},
            {{0, 0, 2, 16}, {1088, 1090, 1104}, {0, 0}},
            {{0, 35, 27, 24}, {1123, 1115, 1112}, {0, 0}},
            {{0, 16, 28, 0}, {1104, 1116, 1088}, {0, 0}},
            {{0, 1, 21, 27}, {1089, 1109, 1115}, {0, 0}},
        },
        .prims07 = {
            {{4, 3, 17, 5}, {1093, 1105, 1091, 1092}},
            {{3, 2, 1, 17}, {1105, 1089, 1090, 1091}},
            {{4, 5, 35, 16}, {1104, 1123, 1093, 1092}},
            {{23, 15, 28, 22}, {1110, 1116, 1103, 1111}},
            {{12, 13, 11, 10}, {1098, 1099, 1101, 1100}},
            {{4, 16, 2, 3}, {1091, 1090, 1104, 1092}},
            {{29, 30, 26, 23}, {1111, 1114, 1118, 1117}},
            {{31, 29, 23, 22}, {1110, 1111, 1117, 1119}},
            {{24, 26, 30, 32}, {1120, 1118, 1114, 1112}},
            {{31, 22, 24, 32}, {1120, 1112, 1110, 1119}},
            {{8, 31, 32, 33}, {1121, 1120, 1119, 1096}},
            {{33, 32, 30, 34}, {1122, 1118, 1120, 1121}},
            {{9, 34, 30, 29}, {1117, 1118, 1122, 1097}},
            {{8, 9, 29, 31}, {1119, 1117, 1097, 1096}},
            {{11, 8, 33, 10}, {1098, 1121, 1096, 1099}},
            {{34, 12, 10, 33}, {1121, 1098, 1100, 1122}},
            {{13, 12, 34, 9}, {1097, 1122, 1100, 1101}},
            {{8, 11, 13, 9}, {1097, 1101, 1099, 1096}},
            {{42, 43, 41, 40}, {1128, 1129, 1131, 1130}},
            {{36, 23, 26, 37}, {1125, 1114, 1111, 1124}},
            {{38, 15, 23, 36}, {1124, 1111, 1103, 1126}},
            {{38, 39, 7, 15}, {1103, 1095, 1127, 1126}},
            {{37, 26, 7, 39}, {1127, 1095, 1114, 1125}},
            {{41, 36, 37, 40}, {1128, 1125, 1124, 1129}},
            {{42, 40, 37, 39}, {1127, 1125, 1128, 1130}},
            {{43, 42, 39, 38}, {1126, 1127, 1130, 1131}},
            {{41, 43, 38, 36}, {1124, 1126, 1131, 1129}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-12410, 0, 0}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 44, .normal_base = 1132, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 30, [7] = 27, [8] = 8},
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
        .group0 = { {{144, 74, 32, 0}, 44}, {
            {-4023, -499, 583, 0}, {1461, 1343, -3583, 0}, {-3611, 957, -1681, 0},
            {-3680, -1771, 311, 0}, {-1885, -2381, 2749, 0}, {1021, -3438, 1979, 0},
            {-4078, 131, 356, 0}, {3421, 364, 2223, 0}, {117, 2638, -3131, 0}, {554, 2416, 3261, 0},
            {-3039, -351, -2724, 0}, {-273, 3610, -1916, 0}, {-3254, -357, 2463, 0},
            {-49, 3590, 1971, 0}, {2129, 865, 3390, 0}, {-2099, -537, 3476, 0},
            {-2532, -2514, 2011, 0}, {2268, -1295, -3155, 0}, {-3207, 471, 2504, 0},
            {-2523, 1613, -2795, 0}, {4088, 241, 60, 0}, {-676, 2506, -3169, 0},
            {-3296, -918, -2252, 0}, {-4045, -608, 214, 0}, {3108, -556, -2609, 0},
            {-1127, 947, 3822, 0}, {4086, -284, -29, 0}, {2602, 1203, -2925, 0},
            {-3692, -1652, 646, 0}, {-1533, 1472, 3501, 0}, {1905, -2533, 2594, 0},
            {-1884, 1671, -3231, 0}, {1500, -2235, -3088, 0}, {-1006, -3005, -2596, 0},
            {-679, -3185, 2484, 0}, {2366, -2459, -2265, 0}, {-3326, -130, -2387, 0},
            {2631, -764, -3045, 0}, {-2199, -287, 3444, 0}, {3208, -529, 2492, 0},
            {226, -3530, -2065, 0}, {-3511, -1250, -1699, 0}, {1863, -2782, 2359, 0},
            {-2699, -1955, 2382, 0},
        } },
        .group1 = { {{144, 74, 32, 0}, 3}, {
            {2129, 865, 3390, 0}, {4088, 241, 60, 0}, {2602, 1203, -2925, 0},
        } },
        .group2 = { {{253, 184, 128, 0}, 3}, {
            {2129, 865, 3390, 0}, {4088, 241, 60, 0}, {2602, 1203, -2925, 0},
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
            {{0, 35, 22, 24}, {1167, 1154, 1156}, {0, 0}},
            {{0, 21, 2, 1}, {1153, 1134, 1133}, {0, 0}},
            {{0, 47, 14, 25}, {913, 1146, 1157}, {0, 0}},
            {{0, 35, 1, 17}, {1167, 1133, 1149}, {0, 0}},
            {{0, 20, 26, 7}, {1152, 1158, 1139}, {0, 0}},
            {{0, 1, 35, 27}, {1133, 1167, 1159}, {0, 0}},
            {{0, 20, 27, 24}, {1152, 1159, 1156}, {0, 0}},
            {{0, 18, 28, 6}, {1150, 1160, 1138}, {0, 0}},
            {{0, 24, 26, 20}, {1156, 1158, 1152}, {0, 0}},
            {{0, 18, 15, 28}, {1150, 1147, 1160}, {0, 0}},
            {{0, 2, 21, 19}, {1134, 1153, 1151}, {0, 0}},
            {{0, 19, 0, 2}, {1151, 1132, 1134}, {0, 0}},
            {{0, 14, 7, 15}, {1146, 1139, 1147}, {0, 0}},
            {{0, 0, 6, 28}, {1132, 1138, 1160}, {0, 0}},
            {{0, 17, 5, 35}, {1149, 1137, 1167}, {0, 0}},
            {{0, 18, 25, 14}, {1150, 1157, 1146}, {0, 0}},
            {{0, 6, 25, 18}, {1138, 1157, 1150}, {0, 0}},
            {{0, 19, 6, 0}, {1151, 1138, 1132}, {0, 0}},
            {{0, 7, 14, 20}, {1139, 1146, 1152}, {0, 0}},
            {{0, 28, 22, 35}, {1160, 1154, 1167}, {0, 0}},
            {{0, 48, 46, 19}, {915, 914, 1151}, {0, 0}},
            {{0, 35, 16, 28}, {1167, 1148, 1160}, {0, 0}},
            {{0, 19, 27, 48}, {1151, 1159, 915}, {0, 0}},
            {{0, 25, 49, 47}, {1157, 899, 913}, {0, 0}},
            {{0, 15, 18, 14}, {1147, 1150, 1146}, {0, 0}},
            {{0, 19, 21, 27}, {1151, 1153, 1159}, {0, 0}},
            {{0, 16, 2, 0}, {1148, 1134, 1132}, {0, 0}},
            {{0, 24, 27, 35}, {1156, 1159, 1167}, {0, 0}},
            {{0, 0, 28, 16}, {1132, 1160, 1148}, {0, 0}},
            {{0, 27, 21, 1}, {1159, 1153, 1133}, {0, 0}},
        },
        .prims07 = {
            {{4, 5, 17, 3}, {1135, 1149, 1137, 1136}},
            {{3, 17, 1, 2}, {1134, 1133, 1149, 1135}},
            {{4, 16, 35, 5}, {1137, 1167, 1148, 1136}},
            {{23, 22, 28, 15}, {1147, 1160, 1154, 1155}},
            {{12, 10, 11, 13}, {1145, 1143, 1142, 1144}},
            {{4, 3, 2, 16}, {1148, 1134, 1135, 1136}},
            {{29, 23, 26, 30}, {1162, 1158, 1155, 1161}},
            {{31, 22, 23, 29}, {1161, 1155, 1154, 1163}},
            {{24, 32, 30, 26}, {1158, 1162, 1164, 1156}},
            {{31, 32, 24, 22}, {1154, 1156, 1164, 1163}},
            {{8, 33, 32, 31}, {1163, 1164, 1165, 1140}},
            {{33, 34, 30, 32}, {1164, 1162, 1166, 1165}},
            {{9, 29, 30, 34}, {1166, 1162, 1161, 1141}},
            {{8, 31, 29, 9}, {1141, 1161, 1163, 1140}},
            {{11, 10, 33, 8}, {1140, 1165, 1142, 1143}},
            {{34, 33, 10, 12}, {1144, 1142, 1165, 1166}},
            {{13, 9, 34, 12}, {1144, 1166, 1141, 1145}},
            {{8, 9, 13, 11}, {1143, 1145, 1141, 1140}},
            {{42, 40, 41, 43}, {1175, 1173, 1172, 1174}},
            {{36, 37, 26, 23}, {1155, 1158, 1169, 1168}},
            {{38, 36, 23, 15}, {1147, 1155, 1168, 1170}},
            {{38, 15, 7, 39}, {1171, 1139, 1147, 1170}},
            {{37, 39, 7, 26}, {1158, 1139, 1171, 1169}},
            {{41, 40, 37, 36}, {1168, 1169, 1172, 1173}},
            {{42, 39, 37, 40}, {1172, 1169, 1171, 1174}},
            {{43, 38, 39, 42}, {1174, 1171, 1170, 1175}},
            {{41, 36, 38, 43}, {1175, 1170, 1168, 1173}},
        },
        .prims08 = {
            {{0, 47, 44, 20}, {913, 912, 1177}, {925, 924, 1180}, {{97, 240}, {84, 240}, {84, 255}}, 0x20, 2},
            {{0, 49, 25, 6}, {899, 1184, 1182}, {928, 1187, 1185}, {{71, 241}, {70, 255}, {83, 255}}, 0x20, 2},
            {{0, 46, 45, 6}, {914, 898, 1182}, {926, 927, 1185}, {{96, 240}, {83, 241}, {83, 255}}, 0x20, 2},
            {{0, 48, 27, 20}, {915, 1178, 1177}, {929, 1181, 1180}, {{69, 240}, {69, 255}, {84, 255}}, 0x20, 2},
            {{0, 20, 44, 48}, {1177, 912, 915}, {1180, 924, 929}, {{84, 255}, {84, 240}, {69, 240}}, 0x20, 2},
            {{0, 6, 19, 46}, {1182, 1183, 914}, {1185, 1186, 926}, {{83, 255}, {98, 254}, {96, 240}}, 0x20, 2},
            {{0, 6, 45, 49}, {1182, 898, 899}, {1185, 927, 928}, {{83, 255}, {83, 241}, {71, 241}}, 0x20, 2},
            {{0, 20, 14, 47}, {1177, 1176, 913}, {1180, 1179, 925}, {{84, 255}, {97, 255}, {97, 240}}, 0x20, 2},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-12410, 0, 0}, 0},
    },
    /* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 1188, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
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
            .vertex_count = 38, .normal_base = 1188, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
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
            .vertex_count = 17, .normal_base = 1188, .group_count_a = 0, .group_count_b = 2, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 12, 2, 4}, {1188, 1188, 1188}, {0, 0}},
            {{0, 16, 15, 14}, {1189, 1189, 1189}, {0, 0}},
        },
        .prims07 = {
            {{10, 0, 2, 12}, {1188, 1188, 1188, 1188}},
            {{2, 0, 1, 3}, {1192, 1190, 1190, 1191}},
            {{11, 13, 3, 1}, {1189, 1189, 1189, 1189}},
            {{2, 3, 5, 4}, {1193, 1194, 1192, 1191}},
            {{8, 12, 4, 6}, {1188, 1188, 1188, 1188}},
            {{4, 5, 7, 6}, {1195, 1195, 1194, 1193}},
            {{9, 7, 5, 13}, {1189, 1189, 1189, 1189}},
            {{8, 6, 7, 9}, {1196, 1195, 1195, 1196}},
            {{12, 8, 9, 13}, {1199, 1196, 1196, 1198}},
            {{12, 13, 11, 10}, {1197, 1197, 1199, 1198}},
            {{10, 11, 1, 0}, {1190, 1190, 1197, 1197}},
            {{3, 13, 16, 14}, {1200, 1202, 1199, 1192}},
            {{14, 15, 5, 3}, {1192, 1194, 1201, 1200}},
            {{5, 15, 16, 13}, {1199, 1202, 1201, 1194}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 29: type 4, parent -1, next sibling -1, first child 30, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 11, .tri_count = 6, .quad_count = 6,
            .bbox = {{-4787, -2232, -3011, 0}, {4787, 4715, 4164, 0}, {-4787, -2232, -3011, 0}, {4787, -2232, -3011, 0}, {-4787, -2232, 4164, 0}, {-4787, 4715, -3011, 0}} },
        .vertices = {
            {-4027, 3339, -2092, 0}, {-4027, 3339, 4025, 0}, {4027, 3339, -2092, 0},
            {4027, 3339, 4025, 0}, {-4788, -713, -3012, 0}, {-4788, -713, 4164, 0},
            {4788, -713, -3012, 0}, {4788, -713, 4164, 0}, {0, -2233, 2892, 0},
            {0, -2233, -1610, 0}, {0, 4715, 1076, 0},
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
            .bbox = {{-4192, -3045, -2553, 0}, {4192, 2718, 3968, 0}, {-4192, -3045, -2553, 0}, {4192, -3045, -2553, 0}, {-4192, -3045, 3968, 0}, {-4192, 2718, -2553, 0}} },
        .vertices = {
            {-4027, -1632, -2550, 0}, {-4027, -1632, 3566, 0}, {4027, -1632, -2550, 0},
            {4027, -1632, 3566, 0}, {-4192, 1421, -2553, 0}, {-4192, 1421, 3968, 0},
            {4192, 1421, 3968, 0}, {4192, 1421, -2553, 0}, {0, 2718, 632, 0}, {0, -3046, 697, 0},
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
            {-4192, -1238, -2503, 0}, {-4192, -1238, 4019, 0}, {4192, -1238, 4019, 0},
            {4192, -1238, -2503, 0}, {0, -2617, 677, 0},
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
            .bbox = {{-1729, -8744, -3131, 0}, {3689, 1310, 3131, 0}, {-2122, -8744, 455, 0}, {975, -8744, -3135, 0}, {984, -8744, 3135, 0}, {-2122, 1310, 455, 0}} },
        .vertices = {
            {490, 18, -1979, 0}, {490, 1310, 0, 0}, {-1730, -8745, 0, 0}, {-1237, 18, 0, 0},
            {980, -8745, 3131, 0}, {490, 18, 1979, 0}, {3690, -8745, 0, 0}, {2216, 18, 0, 0},
            {980, -8745, -3131, 0},
        },
        .tris = {
            {{0, 1, 0, 7}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 1, 3, 0}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 5, 4, 2}, {127, 127, 127, 0}}, {{7, 6, 4, 5}, {127, 127, 127, 0}},
            {{3, 2, 8, 0}, {127, 127, 127, 0}}, {{7, 0, 8, 6}, {127, 127, 127, 0}},
            {{2, 4, 6, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-5332, 5146, 4}, 0},
    },
    /* node 37: type 4, parent 35, next sibling 38, first child 40, next root -1 */
    .node37 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1713, -8744, -3131, 0}, {3706, 1310, 3131, 0}, {-2105, -8744, -455, 0}, {1001, -8744, -3135, 0}, {991, -8744, 3135, 0}, {-2105, 1310, -455, 0}} },
        .vertices = {
            {498, 19, 1979, 0}, {498, 1310, 0, 0}, {-1713, -8744, 0, 0}, {-1229, 19, 0, 0},
            {996, -8744, -3131, 0}, {498, 19, -1979, 0}, {3706, -8744, 0, 0}, {2224, 19, 0, 0},
            {996, -8744, 3131, 0},
        },
        .tris = {
            {{0, 7, 0, 1}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 1}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 2, 4, 5}, {127, 127, 127, 0}}, {{7, 5, 4, 6}, {127, 127, 127, 0}},
            {{3, 0, 8, 2}, {127, 127, 127, 0}}, {{7, 6, 8, 0}, {127, 127, 127, 0}},
            {{8, 6, 4, 2}, {127, 127, 127, 0}},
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
        .header = { .type = 4, .vertex_count = 3, .tri_count = 0, .quad_count = 0,
            .bbox = {{0, -128, -128, 0}, {0, 128, 128, 0}, {0, -128, -128, 0}, {0, -128, -128, 0}, {0, -128, 128, 0}, {0, 128, -128, 0}} },
        .vertices = {
            {0, 128, -128, 0}, {0, -128, 128, 0}, {0, -128, -128, 0},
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
