/* BAG1 Kitty-N model (USA): BAG1 PLAYER2/P_KITYA2.DFS child 0 in the BAG2 layout (bag1conv). */
/* Generated once by tools/kittyn1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 26 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[44];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[32];
    Bag2Prim06 prims06[45];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[9];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kittyn1ModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[10];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    u32 copy_out[10];
    u32 copy_in[10];
    Bag2Prim06 prims06[16];
    Bag2Prim08 prims08[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    u32 copy_out[6];
    u32 copy_in[9];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode02;

/* node 3: type 1, parent 0, next sibling 4, first child 11, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    u32 copy_out[6];
    u32 copy_in[9];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode03;

/* node 4: type 1, parent 0, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode05;

/* node 6: type 1, parent 5, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode07;

/* node 8: type 1, parent 7, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode08;

/* node 9: type 1, parent 8, next sibling -1, first child 10, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode09;

/* node 10: type 1, parent 9, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[5];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    u32 copy_in[4];
    Bag2Prim04 prims04[4];
    Bag2Prim05 prims05[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode10;

/* node 11: type 1, parent 3, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group2;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group4;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group5;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[20];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[19];
    Bag2Prim16 prims16[5];
    Bag2Prim17 prims17[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[33];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group4;  /* B group */
    u32 copy_in[6];
    Bag2Prim00 prims00[2];
    Bag2Prim01 prims01[6];
    Bag2Prim04 prims04[3];
    Bag2Prim05 prims05[11];
    Bag2Prim06 prims06[12];
    Bag2Prim08 prims08[15];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode12;

/* node 13: type 1, parent 2, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group2;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group4;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group5;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[20];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[19];
    Bag2Prim16 prims16[5];
    Bag2Prim17 prims17[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[33];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group4;  /* B group */
    u32 copy_in[6];
    Bag2Prim00 prims00[2];
    Bag2Prim01 prims01[6];
    Bag2Prim04 prims04[3];
    Bag2Prim05 prims05[11];
    Bag2Prim06 prims06[12];
    Bag2Prim08 prims08[15];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode14;

/* node 15: type 1, parent 1, next sibling -1, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[8];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[8];
    Bag2Prim04 prims04[1];
    Bag2Prim05 prims05[1];
    Bag2Prim06 prims06[1];
    Bag2NodeTransform transform;
} Kittyn1ModelNode15;

/* node 16: type 1, parent 15, next sibling 17, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group3;
    u32 copy_out[7];
    u32 copy_in[11];
    Bag2Prim06 prims06[14];
    Bag2Prim08 prims08[28];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kittyn1ModelNode16;

/* node 17: type 1, parent 15, next sibling 18, first child 20, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group3;
    u32 copy_out[7];
    u32 copy_in[11];
    Bag2Prim06 prims06[14];
    Bag2Prim08 prims08[28];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kittyn1ModelNode17;

/* node 18: type 1, parent 15, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    u32 copy_out[11];
    u32 copy_in[10];
    Bag2Prim08 prims08[27];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kittyn1ModelNode18;

/* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[174];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[58]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[32]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[63]; } group10;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group11;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group12;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group13;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group14;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group15;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group16;  /* B group */
    u32 copy_in[9];
    Bag2Prim06 prims06[222];
    Bag2Prim07 prims07[36];
    Bag2Prim08 prims08[53];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode19;

/* node 20: type 1, parent 17, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[7];
    u32 copy_in[7];
    Bag2Prim04 prims04[44];
    Bag2Prim05 prims05[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;  /* B group */
    u32 copy_out[5];
    u32 copy_in[7];
    Bag2Prim04 prims04[17];
    Bag2Prim05 prims05[3];
    Bag2Prim06 prims06[7];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[33];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} Kittyn1ModelNode22;

/* node 23: type 1, parent 16, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[7];
    u32 copy_in[7];
    Bag2Prim04 prims04[44];
    Bag2Prim05 prims05[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode23;

/* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;  /* B group */
    u32 copy_out[5];
    u32 copy_in[7];
    Bag2Prim04 prims04[17];
    Bag2Prim05 prims05[3];
    Bag2Prim06 prims06[7];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kittyn1ModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[33];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} Kittyn1ModelNode25;

/* node 26: type 1, parent -1, next sibling -1, first child 27, next root 30 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[37];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Kittyn1ModelNode26;

/* node 27: type 1, parent 26, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[37];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Kittyn1ModelNode27;

/* node 28: type 1, parent 27, next sibling -1, first child 29, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[18];
    Bag2NodeTransform transform;
} Kittyn1ModelNode28;

/* node 29: type 1, parent 28, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[18];
    Bag2NodeTransform transform;
} Kittyn1ModelNode29;

/* node 30: type 4, parent -1, next sibling -1, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[22];
    Bag2FlatPrim tris[22];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kittyn1ModelNode30;

/* node 31: type 4, parent 30, next sibling 32, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode31;

/* node 32: type 4, parent 30, next sibling 33, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode32;

/* node 33: type 4, parent 30, next sibling 34, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kittyn1ModelNode33;

/* node 34: type 4, parent 30, next sibling -1, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Kittyn1ModelNode34;

/* node 35: type 4, parent 34, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[12];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kittyn1ModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[13];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kittyn1ModelNode36;

/* node 37: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[19];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Kittyn1ModelNode37;

/* node 38: type 4, parent 32, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[19];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Kittyn1ModelNode38;

/* node 39: type 4, parent 31, next sibling -1, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Kittyn1ModelNode39;

/* node 40: type 4, parent 39, next sibling 41, first child 45, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1ModelNode40;

/* node 41: type 4, parent 39, next sibling 42, first child 43, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1ModelNode41;

/* node 42: type 4, parent 39, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[28];
    Bag2FlatPrim tris[30];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Kittyn1ModelNode42;

/* node 43: type 4, parent 41, next sibling -1, first child 44, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1ModelNode43;

/* node 44: type 4, parent 43, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kittyn1ModelNode44;

/* node 45: type 4, parent 40, next sibling -1, first child 46, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1ModelNode45;

/* node 46: type 4, parent 45, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kittyn1ModelNode46;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[47];
    Kittyn1ModelNode00 node00;
    Kittyn1ModelNode01 node01;
    Kittyn1ModelNode02 node02;
    Kittyn1ModelNode03 node03;
    Kittyn1ModelNode04 node04;
    Kittyn1ModelNode05 node05;
    Kittyn1ModelNode06 node06;
    Kittyn1ModelNode07 node07;
    Kittyn1ModelNode08 node08;
    Kittyn1ModelNode09 node09;
    Kittyn1ModelNode10 node10;
    Kittyn1ModelNode11 node11;
    Kittyn1ModelNode12 node12;
    Kittyn1ModelNode13 node13;
    Kittyn1ModelNode14 node14;
    Kittyn1ModelNode15 node15;
    Kittyn1ModelNode16 node16;
    Kittyn1ModelNode17 node17;
    Kittyn1ModelNode18 node18;
    Kittyn1ModelNode19 node19;
    Kittyn1ModelNode20 node20;
    Kittyn1ModelNode21 node21;
    Kittyn1ModelNode22 node22;
    Kittyn1ModelNode23 node23;
    Kittyn1ModelNode24 node24;
    Kittyn1ModelNode25 node25;
    Kittyn1ModelNode26 node26;
    Kittyn1ModelNode27 node27;
    Kittyn1ModelNode28 node28;
    Kittyn1ModelNode29 node29;
    Kittyn1ModelNode30 node30;
    Kittyn1ModelNode31 node31;
    Kittyn1ModelNode32 node32;
    Kittyn1ModelNode33 node33;
    Kittyn1ModelNode34 node34;
    Kittyn1ModelNode35 node35;
    Kittyn1ModelNode36 node36;
    Kittyn1ModelNode37 node37;
    Kittyn1ModelNode38 node38;
    Kittyn1ModelNode39 node39;
    Kittyn1ModelNode40 node40;
    Kittyn1ModelNode41 node41;
    Kittyn1ModelNode42 node42;
    Kittyn1ModelNode43 node43;
    Kittyn1ModelNode44 node44;
    Kittyn1ModelNode45 node45;
    Kittyn1ModelNode46 node46;
} Kittyn1Model;
_Static_assert(sizeof(Kittyn1Model) == 54884, "Kittyn1Model: model block size");

const Kittyn1Model kittyn1_model = {
    .node_count = 47,
    .links = {
        {-1, -1, 1, 26}, {0, 2, 15, -1}, {0, 3, 13, -1}, {0, 4, 11, -1}, {0, -1, 5, -1},
        {4, -1, 6, -1}, {5, -1, 7, -1}, {6, -1, 8, -1}, {7, -1, 9, -1}, {8, -1, 10, -1},
        {9, -1, -1, -1}, {3, -1, 12, -1}, {11, -1, -1, -1}, {2, -1, 14, -1}, {13, -1, -1, -1},
        {1, -1, 16, -1}, {15, 17, 23, -1}, {15, 18, 20, -1}, {15, -1, 19, -1}, {18, -1, -1, -1},
        {17, -1, 21, -1}, {20, -1, 22, -1}, {21, -1, -1, -1}, {16, -1, 24, -1}, {23, -1, 25, -1},
        {24, -1, -1, -1}, {-1, -1, 27, 30}, {26, -1, 28, -1}, {27, -1, 29, -1}, {28, -1, -1, -1},
        {-1, -1, 31, -1}, {30, 32, 39, -1}, {30, 33, 38, -1}, {30, 34, 37, -1}, {30, -1, 35, -1},
        {34, -1, 36, -1}, {35, -1, -1, -1}, {33, -1, -1, -1}, {32, -1, -1, -1}, {31, -1, 40, -1},
        {39, 41, 45, -1}, {39, 42, 43, -1}, {39, -1, -1, -1}, {41, -1, 44, -1}, {43, -1, -1, -1},
        {40, -1, 46, -1}, {45, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 26 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 44, .normal_base = 0, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 32, .copy_in_count = 0,
            .prim_count = {[6] = 45, [7] = 2, [8] = 9, [9] = 1},
            .bbox = {
                {-3752, -1845, -2601, 0}, {3752, 3691, 3111, 0}, {-4687, -1845, 570, 0},
                {-1469, -1845, -4799, 0}, {1101, -1845, 4039, 0}, {-4687, 3691, 570, 0},
            },
        },
        .vertices = {
            {-2187, -289, -2601, 0}, {-184, -1846, 226, 0}, {-2091, 1133, 2108, 0},
            {-3226, 2123, -476, 0}, {2187, -289, -2601, 0}, {3001, -1044, -1916, 0},
            {3226, 2123, -476, 0}, {2091, 1133, 2108, 0}, {-3030, 2000, 821, 0},
            {-3001, -1044, -1916, 0}, {1712, -1506, -2015, 0}, {184, -1846, 226, 0},
            {3752, 466, -644, 0}, {-158, -1343, 2012, 0}, {0, 1847, -1464, 0},
            {1184, -105, 2062, 0}, {-1184, -105, 2062, 0}, {-858, 3537, -781, 0},
            {-1758, 2098, 2293, 0}, {-918, 1662, 2830, 0}, {0, 3691, -452, 0}, {858, 3537, -781, 0},
            {918, 1662, 2830, 0}, {-2493, 3297, 526, 0}, {-722, -531, -2417, 0},
            {-1712, -1506, -2015, 0}, {-3752, 466, -644, 0}, {3117, 300, -2051, 0},
            {-424, -1773, 1453, 0}, {-3117, 300, -2051, 0}, {-1552, 1316, -2375, 0},
            {158, -1343, 2012, 0}, {-175, -1430, -938, 0}, {1552, 1316, -2375, 0},
            {722, -531, -2417, 0}, {3030, 2000, 821, 0}, {424, -1773, 1453, 0},
            {175, -1430, -938, 0}, {0, 928, -1931, 0}, {-512, 1458, -2043, 0},
            {512, 1458, -2043, 0}, {2493, 3297, 526, 0}, {1758, 2098, 2293, 0}, {0, 1559, 3112, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 11}, {
            {-1325, -2003, 3909, 0}, {1322, -1239, 4215, 0}, {-1322, -1239, 4215, 0},
            {-2362, -62, 3932, 0}, {-2188, -1564, 3717, 0}, {2188, -1564, 3717, 0},
            {-966, -3883, 2244, 0}, {1325, -2003, 3909, 0}, {966, -3883, 2244, 0},
            {2362, -62, 3932, 0}, {0, -1578, 4308, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 15}, {
            {-1325, -2003, 3909, 0}, {0, 2207, -4021, 0}, {1322, -1239, 4215, 0},
            {-1322, -1239, 4215, 0}, {-2362, -62, 3932, 0}, {-2188, -1564, 3717, 0},
            {2188, -1564, 3717, 0}, {-966, -3883, 2244, 0}, {1325, -2003, 3909, 0},
            {966, -3883, 2244, 0}, {0, -770, -4522, 0}, {1478, 1657, -4014, 0},
            {-1478, 1657, -4014, 0}, {2362, -62, 3932, 0}, {0, -1578, 4308, 0},
        } },
        .group2 = { {{209, 204, 204, 0}, 38}, {
            {-981, -691, -4428, 0}, {0, -4542, -648, 0}, {-2214, -5, 4018, 0},
            {-3520, 2462, -1611, 0}, {981, -691, -4428, 0}, {2840, -1231, -3386, 0},
            {3520, 2462, -1611, 0}, {2214, -5, 4018, 0}, {-3920, 1490, 1860, 0},
            {-2840, -1231, -3386, 0}, {-394, -2595, -3763, 0}, {4397, 776, -1055, 0},
            {0, 2207, -4021, 0}, {1322, -1239, 4215, 0}, {-1322, -1239, 4215, 0},
            {-659, 2963, -3440, 0}, {-2362, -62, 3932, 0}, {0, 2368, -3929, 0},
            {659, 2963, -3440, 0}, {-3662, 2724, 465, 0}, {1797, -853, -4134, 0},
            {394, -2595, -3763, 0}, {-4397, 776, -1055, 0}, {3175, 881, -3192, 0},
            {-966, -3883, 2244, 0}, {-3175, 881, -3192, 0}, {-580, 1834, -4165, 0},
            {1689, -2995, -3037, 0}, {580, 1834, -4165, 0}, {-1797, -853, -4134, 0},
            {3920, 1490, 1860, 0}, {966, -3883, 2244, 0}, {-1689, -2995, -3037, 0},
            {0, -770, -4522, 0}, {1478, 1657, -4014, 0}, {-1478, 1657, -4014, 0},
            {3662, 2724, 465, 0}, {2362, -62, 3932, 0},
        } },
        .group3 = { {{198, 191, 191, 0}, 4}, {
            {0, 2207, -4021, 0}, {0, -770, -4522, 0}, {1478, 1657, -4014, 0},
            {-1478, 1657, -4014, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(43, 43), BAG2_COPY_OUT(19, 19), BAG2_COPY_OUT(18, 18),
            BAG2_COPY_OUT(23, 23), BAG2_COPY_OUT(17, 17), BAG2_COPY_OUT(20, 20),
            BAG2_COPY_OUT(21, 21), BAG2_COPY_OUT(41, 41), BAG2_COPY_OUT(42, 42),
            BAG2_COPY_OUT(22, 22), BAG2_COPY_OUT(7, 7), BAG2_COPY_OUT(15, 15),
            BAG2_COPY_OUT(36, 36), BAG2_COPY_OUT(11, 11), BAG2_COPY_OUT(37, 37),
            BAG2_COPY_OUT(10, 10), BAG2_COPY_OUT(5, 5), BAG2_COPY_OUT(12, 12),
            BAG2_COPY_OUT(35, 35), BAG2_COPY_OUT(2, 2), BAG2_COPY_OUT(16, 16),
            BAG2_COPY_OUT(28, 28), BAG2_COPY_OUT(1, 1), BAG2_COPY_OUT(32, 32),
            BAG2_COPY_OUT(25, 25), BAG2_COPY_OUT(9, 9), BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(8, 8),
            BAG2_COPY_OUT(14, 14), BAG2_COPY_OUT(38, 38), BAG2_COPY_OUT(40, 40),
            BAG2_COPY_OUT(39, 39),
        },
        .prims06 = {
            {{0, 35, 7, 42}, {56, 33, 63}, {0, 0}},
            {{0, 24, 38, 39}, {46, 59, 60}, {0, 0}},
            {{0, 40, 38, 34}, {61, 59, 55}, {0, 0}},
            {{0, 17, 30, 39}, {41, 52, 60}, {0, 0}},
            {{0, 21, 20, 40}, {44, 43, 61}, {0, 0}},
            {{0, 39, 20, 17}, {60, 43, 41}, {0, 0}},
            {{0, 20, 14, 40}, {43, 38, 61}, {0, 0}},
            {{0, 39, 14, 20}, {60, 38, 43}, {0, 0}},
            {{0, 6, 27, 12}, {32, 49, 37}, {0, 0}},
            {{0, 25, 24, 0}, {47, 46, 26}, {0, 0}},
            {{0, 39, 30, 24}, {60, 52, 46}, {0, 0}},
            {{0, 26, 9, 29}, {48, 35, 51}, {0, 0}},
            {{0, 17, 23, 3}, {41, 45, 29}, {0, 0}},
            {{0, 30, 29, 0}, {52, 51, 26}, {0, 0}},
            {{0, 24, 25, 32}, {46, 47, 53}, {0, 0}},
            {{0, 8, 23, 18}, {34, 45, 42}, {0, 0}},
            {{0, 21, 33, 6}, {44, 54, 32}, {0, 0}},
            {{0, 26, 29, 3}, {48, 51, 29}, {0, 0}},
            {{0, 3, 29, 30}, {29, 51, 52}, {0, 0}},
            {{0, 3, 30, 17}, {29, 52, 41}, {0, 0}},
            {{0, 0, 24, 30}, {26, 46, 52}, {0, 0}},
            {{0, 34, 33, 40}, {55, 54, 61}, {0, 0}},
            {{0, 33, 34, 4}, {54, 55, 30}, {0, 0}},
            {{0, 3, 23, 8}, {29, 45, 34}, {0, 0}},
            {{0, 0, 29, 9}, {26, 51, 35}, {0, 0}},
            {{0, 9, 25, 0}, {35, 47, 26}, {0, 0}},
            {{0, 24, 32, 38}, {46, 53, 59}, {0, 0}},
            {{0, 40, 33, 21}, {61, 54, 44}, {0, 0}},
            {{0, 4, 34, 10}, {30, 55, 36}, {0, 0}},
            {{0, 42, 7, 15}, {63, 33, 39}, {0, 0}},
            {{0, 6, 12, 35}, {32, 37, 56}, {0, 0}},
            {{0, 16, 2, 18}, {40, 28, 42}, {0, 0}},
            {{0, 8, 26, 3}, {34, 48, 29}, {0, 0}},
            {{0, 5, 27, 4}, {31, 49, 30}, {0, 0}},
            {{0, 27, 5, 12}, {49, 31, 37}, {0, 0}},
            {{0, 35, 41, 6}, {56, 62, 32}, {0, 0}},
            {{0, 4, 27, 33}, {30, 49, 54}, {0, 0}},
            {{0, 37, 10, 34}, {58, 36, 55}, {0, 0}},
            {{0, 18, 2, 8}, {42, 28, 34}, {0, 0}},
            {{0, 4, 10, 5}, {30, 36, 31}, {0, 0}},
            {{0, 6, 41, 21}, {32, 62, 44}, {0, 0}},
            {{0, 33, 27, 6}, {54, 49, 32}, {0, 0}},
            {{0, 42, 41, 35}, {63, 62, 56}, {0, 0}},
            {{0, 38, 37, 34}, {59, 58, 55}, {0, 0}},
            {{0, 37, 38, 32}, {58, 59, 53}, {0, 0}},
        },
        .prims07 = {
            {{1, 28, 36, 11}, {27, 57, 50, 27}},
            {{37, 32, 1, 11}, {27, 27, 53, 58}},
        },
        .prims08 = {
            {{0, 18, 13, 16}, {3, 0, 2}, {15, 11, 14}, {{184, 143}, {154, 189}, {167, 189}}, 0x20, 4},
            {{0, 13, 28, 16}, {0, 6, 2}, {11, 18, 14}, {{154, 189}, {154, 196}, {167, 189}}, 0x20, 4},
            {{0, 13, 18, 19}, {0, 3, 4}, {11, 15, 16}, {{154, 189}, {184, 143}, {169, 143}}, 0x20, 4},
            {{0, 43, 22, 31}, {10, 5, 7}, {25, 17, 19}, {{154, 138}, {169, 143}, {154, 189}}, 0x20, 4},
            {{0, 13, 19, 43}, {0, 4, 10}, {11, 16, 25}, {{154, 189}, {169, 143}, {154, 138}}, 0x20, 4},
            {{0, 43, 31, 13}, {10, 7, 0}, {25, 19, 11}, {{154, 138}, {154, 189}, {153, 189}}, 0x20, 4},
            {{0, 15, 36, 31}, {1, 8, 7}, {13, 20, 19}, {{167, 189}, {154, 196}, {154, 189}}, 0x20, 4},
            {{0, 22, 42, 31}, {5, 9, 7}, {17, 24, 19}, {{169, 143}, {184, 143}, {154, 189}}, 0x20, 4},
            {{0, 15, 31, 42}, {1, 7, 9}, {13, 19, 24}, {{167, 189}, {154, 189}, {184, 143}}, 0x20, 4},
        },
        .prims09 = {
            {{31, 36, 28, 13}, {0, 6, 8, 7}, {11, 18, 20, 19}, {{153, 189}, {152, 196}, {154, 196}, {154, 189}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 31434, 231}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 15, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 68, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 10,
            .prim_count = {[6] = 16, [8] = 4},
            .bbox = {
                {-2568, -1722, -1744, 0}, {2568, 2707, 2777, 0}, {-3371, -1722, 491, 0},
                {0, -1722, -2879, 0}, {0, -1722, 3862, 0}, {-3371, 2707, 491, 0},
            },
        },
        .vertices = {
            {0, 2707, -1514, 0}, {-1993, 987, 1494, 0}, {-1457, 1506, 2406, 0},
            {-1087, 2222, -1745, 0}, {0, 1819, 2777, 0}, {1993, 987, 1494, 0},
            {1087, 2222, -1745, 0}, {-2568, 1466, -311, 0}, {1457, 1506, 2406, 0},
            {2568, 1466, -311, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 9}, {
            {0, -341, -4575, 0}, {-4209, -381, 1784, 0}, {-2353, -723, 3871, 0},
            {-1799, -365, -4204, 0}, {4209, -381, 1784, 0}, {1799, -365, -4204, 0},
            {-4427, -242, -1179, 0}, {2353, -723, 3871, 0}, {4427, -242, -1179, 0},
        } },
        .group1 = { {{209, 204, 204, 0}, 3}, {
            {-2353, -723, 3871, 0}, {0, -624, 4545, 0}, {2353, -723, 3871, 0},
        } },
        .group2 = { {{153, 153, 153, 0}, 3}, {
            {-2353, -723, 3871, 0}, {0, -624, 4545, 0}, {2353, -723, 3871, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(1, 257),
            BAG2_COPY_OUT(7, 263), BAG2_COPY_OUT(3, 259), BAG2_COPY_OUT(0, 256),
            BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(9, 265), BAG2_COPY_OUT(5, 261),
            BAG2_COPY_OUT(8, 264),
        },
        .copy_in = {
            BAG2_COPY_IN(17, 10), BAG2_COPY_IN(18, 11), BAG2_COPY_IN(19, 12), BAG2_COPY_IN(20, 13),
            BAG2_COPY_IN(21, 14), BAG2_COPY_IN(22, 15), BAG2_COPY_IN(23, 16), BAG2_COPY_IN(41, 17),
            BAG2_COPY_IN(42, 18), BAG2_COPY_IN(43, 19),
        },
        .prims06 = {
            {{0, 16, 10, 3}, {45, 41, 71}, {0, 0}},
            {{0, 12, 11, 2}, {4, 42, 70}, {0, 0}},
            {{0, 18, 8, 5}, {63, 75, 72}, {0, 0}},
            {{0, 0, 14, 6}, {68, 44, 73}, {0, 0}},
            {{0, 17, 9, 6}, {62, 76, 73}, {0, 0}},
            {{0, 5, 9, 17}, {72, 76, 62}, {0, 0}},
            {{0, 17, 18, 5}, {62, 63, 72}, {0, 0}},
            {{0, 0, 13, 14}, {68, 43, 44}, {0, 0}},
            {{0, 8, 18, 15}, {75, 63, 5}, {0, 0}},
            {{0, 6, 14, 17}, {73, 44, 62}, {0, 0}},
            {{0, 1, 2, 11}, {69, 70, 42}, {0, 0}},
            {{0, 3, 10, 0}, {71, 41, 68}, {0, 0}},
            {{0, 3, 7, 16}, {71, 74, 45}, {0, 0}},
            {{0, 1, 11, 16}, {69, 42, 45}, {0, 0}},
            {{0, 16, 7, 1}, {45, 74, 69}, {0, 0}},
            {{0, 10, 13, 0}, {41, 43, 68}, {0, 0}},
        },
        .prims08 = {
            {{0, 2, 4, 19}, {77, 78, 10}, {80, 81, 25}, {{175, 101}, {154, 91}, {154, 138}}, 0x20, 4},
            {{0, 15, 19, 8}, {5, 10, 79}, {17, 25, 82}, {{169, 143}, {154, 138}, {175, 101}}, 0x20, 4},
            {{0, 19, 4, 8}, {10, 78, 79}, {25, 81, 82}, {{154, 138}, {154, 91}, {175, 101}}, 0x20, 4},
            {{0, 2, 19, 12}, {77, 10, 4}, {80, 25, 16}, {{175, 101}, {154, 138}, {169, 143}}, 0x20, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3282, 821}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 13, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 83, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 9,
            .prim_count = {[6] = 29, [7] = 2},
            .bbox = {
                {-1376, -9615, -2628, 0}, {2768, 2987, 2116, 0}, {-2406, -9615, -310, 0},
                {800, -9615, -3364, 0}, {536, -9615, 2780, 0}, {-2406, 2987, -310, 0},
            },
        },
        .vertices = {
            {-915, -2156, -1722, 0}, {2768, -801, 139, 0}, {2562, -750, -1331, 0},
            {-5, -8448, 934, 0}, {847, -8448, 897, 0}, {2061, -1312, 1328, 0},
            {1913, -8823, -436, 0}, {961, -7764, -1981, 0}, {40, -7436, -1887, 0},
            {772, -1780, 2116, 0}, {-939, -9615, -786, 0}, {-894, -2107, 1228, 0},
            {-1377, -2327, -240, 0}, {1635, -1826, -2488, 0}, {28, -2097, -2629, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 15}, {
            {-3873, -157, -2454, 0}, {4483, 343, 913, 0}, {4064, 218, -2116, 0},
            {-2067, -710, 4033, 0}, {2174, -792, 3961, 0}, {3321, 12, 3165, 0},
            {4505, -686, 530, 0}, {1319, -628, -4349, 0}, {-1941, -558, -4119, 0},
            {35, -296, 4578, 0}, {-4557, -476, -237, 0}, {-3422, -371, 3033, 0},
            {-4582, -65, 210, 0}, {1707, 279, -4249, 0}, {-1569, 187, -4307, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 516), BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(10, 522),
            BAG2_COPY_OUT(8, 520), BAG2_COPY_OUT(7, 519), BAG2_COPY_OUT(6, 518),
        },
        .copy_in = {
            BAG2_COPY_IN(7, 15), BAG2_COPY_IN(35, 16), BAG2_COPY_IN(36, 17), BAG2_COPY_IN(5, 18),
            BAG2_COPY_IN(10, 19), BAG2_COPY_IN(37, 20), BAG2_COPY_IN(11, 21), BAG2_COPY_IN(12, 22),
            BAG2_COPY_IN(15, 23),
        },
        .prims06 = {
            {{0, 16, 22, 1}, {56, 37, 84}, {0, 0}},
            {{0, 22, 2, 1}, {37, 85, 84}, {0, 0}},
            {{0, 13, 18, 19}, {96, 31, 36}, {0, 0}},
            {{0, 14, 8, 7}, {97, 91, 90}, {0, 0}},
            {{0, 12, 21, 17}, {95, 27, 57}, {0, 0}},
            {{0, 11, 12, 17}, {94, 95, 57}, {0, 0}},
            {{0, 12, 0, 20}, {95, 83, 58}, {0, 0}},
            {{0, 1, 2, 6}, {84, 85, 89}, {0, 0}},
            {{0, 10, 12, 11}, {93, 95, 94}, {0, 0}},
            {{0, 16, 1, 5}, {56, 84, 88}, {0, 0}},
            {{0, 9, 5, 4}, {92, 88, 87}, {0, 0}},
            {{0, 23, 15, 9}, {39, 33, 92}, {0, 0}},
            {{0, 7, 13, 14}, {90, 96, 97}, {0, 0}},
            {{0, 5, 9, 15}, {88, 92, 33}, {0, 0}},
            {{0, 20, 0, 14}, {58, 83, 97}, {0, 0}},
            {{0, 14, 19, 20}, {97, 36, 58}, {0, 0}},
            {{0, 5, 1, 6}, {88, 84, 89}, {0, 0}},
            {{0, 6, 4, 5}, {89, 87, 88}, {0, 0}},
            {{0, 2, 22, 18}, {85, 37, 31}, {0, 0}},
            {{0, 18, 13, 2}, {31, 96, 85}, {0, 0}},
            {{0, 19, 14, 13}, {36, 97, 96}, {0, 0}},
            {{0, 0, 12, 10}, {83, 95, 93}, {0, 0}},
            {{0, 11, 3, 10}, {94, 86, 93}, {0, 0}},
            {{0, 11, 9, 3}, {94, 92, 86}, {0, 0}},
            {{0, 4, 3, 9}, {87, 86, 92}, {0, 0}},
            {{0, 12, 20, 21}, {95, 58, 27}, {0, 0}},
            {{0, 15, 16, 5}, {33, 56, 88}, {0, 0}},
            {{0, 23, 9, 11}, {39, 92, 94}, {0, 0}},
            {{0, 11, 17, 23}, {94, 57, 39}, {0, 0}},
        },
        .prims07 = {
            {{13, 7, 6, 2}, {85, 89, 90, 96}},
            {{8, 14, 0, 10}, {93, 83, 97, 91}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1409, -988, 271}, 0},
    },
    /* node 3: type 1, parent 0, next sibling 4, first child 11, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 98, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 9,
            .prim_count = {[6] = 29, [7] = 2},
            .bbox = {
                {-1376, -9615, -2116, 0}, {2768, 2987, 2628, 0}, {-2406, -9615, 310, 0},
                {536, -9615, -2780, 0}, {800, -9615, 3364, 0}, {-2406, 2987, 310, 0},
            },
        },
        .vertices = {
            {-915, -2156, 1722, 0}, {2768, -801, -139, 0}, {2562, -750, 1331, 0},
            {-5, -8448, -934, 0}, {847, -8448, -897, 0}, {2061, -1312, -1328, 0},
            {1913, -8823, 436, 0}, {961, -7764, 1981, 0}, {40, -7436, 1887, 0},
            {772, -1780, -2116, 0}, {-939, -9615, 786, 0}, {-894, -2107, -1228, 0},
            {-1377, -2327, 240, 0}, {1635, -1826, 2488, 0}, {28, -2097, 2629, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 15}, {
            {-3873, -157, 2454, 0}, {4483, 343, -913, 0}, {4064, 218, 2116, 0},
            {-2067, -710, -4033, 0}, {2174, -792, -3961, 0}, {3321, 12, -3165, 0},
            {4505, -686, -530, 0}, {1319, -628, 4349, 0}, {-1941, -558, 4119, 0},
            {35, -296, -4578, 0}, {-4557, -476, 237, 0}, {-3422, -371, -3033, 0},
            {-4582, -65, -210, 0}, {1707, 279, 4249, 0}, {-1569, 187, 4307, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 772), BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(10, 778),
            BAG2_COPY_OUT(8, 776), BAG2_COPY_OUT(7, 775), BAG2_COPY_OUT(6, 774),
        },
        .copy_in = {
            BAG2_COPY_IN(2, 15), BAG2_COPY_IN(8, 16), BAG2_COPY_IN(28, 17), BAG2_COPY_IN(9, 18),
            BAG2_COPY_IN(25, 19), BAG2_COPY_IN(32, 20), BAG2_COPY_IN(1, 21), BAG2_COPY_IN(26, 22),
            BAG2_COPY_IN(16, 23),
        },
        .prims06 = {
            {{0, 1, 22, 16}, {99, 48, 34}, {0, 0}},
            {{0, 1, 2, 22}, {99, 100, 48}, {0, 0}},
            {{0, 19, 18, 13}, {47, 35, 111}, {0, 0}},
            {{0, 7, 8, 14}, {105, 106, 112}, {0, 0}},
            {{0, 17, 21, 12}, {50, 27, 110}, {0, 0}},
            {{0, 17, 12, 11}, {50, 110, 109}, {0, 0}},
            {{0, 20, 0, 12}, {53, 98, 110}, {0, 0}},
            {{0, 6, 2, 1}, {104, 100, 99}, {0, 0}},
            {{0, 11, 12, 10}, {109, 110, 108}, {0, 0}},
            {{0, 5, 1, 16}, {103, 99, 34}, {0, 0}},
            {{0, 4, 5, 9}, {102, 103, 107}, {0, 0}},
            {{0, 9, 15, 23}, {107, 28, 40}, {0, 0}},
            {{0, 14, 13, 7}, {112, 111, 105}, {0, 0}},
            {{0, 15, 9, 5}, {28, 107, 103}, {0, 0}},
            {{0, 14, 0, 20}, {112, 98, 53}, {0, 0}},
            {{0, 20, 19, 14}, {53, 47, 112}, {0, 0}},
            {{0, 6, 1, 5}, {104, 99, 103}, {0, 0}},
            {{0, 5, 4, 6}, {103, 102, 104}, {0, 0}},
            {{0, 18, 22, 2}, {35, 48, 100}, {0, 0}},
            {{0, 2, 13, 18}, {100, 111, 35}, {0, 0}},
            {{0, 13, 14, 19}, {111, 112, 47}, {0, 0}},
            {{0, 10, 12, 0}, {108, 110, 98}, {0, 0}},
            {{0, 10, 3, 11}, {108, 101, 109}, {0, 0}},
            {{0, 3, 9, 11}, {101, 107, 109}, {0, 0}},
            {{0, 9, 3, 4}, {107, 101, 102}, {0, 0}},
            {{0, 21, 20, 12}, {27, 53, 110}, {0, 0}},
            {{0, 5, 16, 15}, {103, 34, 28}, {0, 0}},
            {{0, 11, 9, 23}, {109, 107, 40}, {0, 0}},
            {{0, 23, 17, 11}, {40, 50, 109}, {0, 0}},
        },
        .prims07 = {
            {{13, 2, 6, 7}, {105, 104, 100, 111}},
            {{8, 10, 0, 14}, {112, 98, 108, 106}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1409, -988, 271}, 0},
    },
    /* node 4: type 1, parent 0, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 113, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[9] = 4},
            .bbox = {
                {-512, -421, -1770, 0}, {512, 1163, 299, 0}, {-512, -421, -1770, 0},
                {512, -421, -1770, 0}, {-512, -421, 299, 0}, {-512, 1163, -1770, 0},
            },
        },
        .vertices = {
            {-512, 668, -1642, 0}, {0, 1163, -1513, 0}, {0, 172, -1770, 0}, {512, 668, -1642, 0},
        },
        .group0 = { {{198, 191, 191, 0}, 3}, {
            {-4586, -121, -54, 0}, {0, 4281, 1649, 0}, {4586, -121, -54, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 3}, {
            {-4586, -121, -54, 0}, {0, 4281, 1649, 0}, {4586, -121, -54, 0},
        } },
        .group2 = { {{209, 204, 204, 0}, 4}, {
            {-4586, -121, -54, 0}, {0, 4281, 1649, 0}, {0, -4276, -1661, 0}, {4586, -121, -54, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 1025), BAG2_COPY_OUT(3, 1027), BAG2_COPY_OUT(2, 1026),
            BAG2_COPY_OUT(0, 1024),
        },
        .copy_in = {
            BAG2_COPY_IN(38, 4), BAG2_COPY_IN(14, 5), BAG2_COPY_IN(39, 6), BAG2_COPY_IN(40, 7),
        },
        .prims09 = {
            {{3, 7, 5, 1}, {114, 64, 67, 115}, {117, 12, 23, 118}, {{205, 196}, {205, 222}, {221, 222}, {221, 196}}, 0x20, 1, {0, 0}},
            {{6, 4, 2, 0}, {113, 65, 65, 66}, {116, 21, 21, 22}, {{221, 196}, {205, 196}, {205, 222}, {221, 222}}, 0x20, 1, {0, 0}},
            {{0, 1, 5, 6}, {66, 64, 114, 113}, {22, 12, 117, 116}, {{205, 222}, {221, 222}, {221, 196}, {205, 196}}, 0x20, 1, {0, 0}},
            {{7, 3, 2, 4}, {65, 65, 115, 67}, {21, 21, 118, 23}, {{221, 222}, {221, 196}, {205, 196}, {205, 222}}, 0x20, 1, {0, 0}},
        },
        .transform = {{3, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1349, -1763}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child 6, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 123, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[7] = 4},
            .bbox = {
                {-512, -498, -3748, 0}, {512, 515, 140, 0}, {-512, -498, -3748, 0},
                {512, -498, -3748, 0}, {-512, -498, 140, 0}, {-512, 515, -3748, 0},
            },
        },
        .vertices = {
            {512, 24, -3442, 0}, {0, 516, -3748, 0}, {-512, 24, -3442, 0}, {0, -498, -3135, 0},
        },
        .copy_out = {
            BAG2_COPY_OUT(1, 1281), BAG2_COPY_OUT(0, 1280), BAG2_COPY_OUT(3, 1283),
            BAG2_COPY_OUT(2, 1282),
        },
        .copy_in = {
            BAG2_COPY_IN(1024, 4), BAG2_COPY_IN(1025, 5), BAG2_COPY_IN(1026, 6),
            BAG2_COPY_IN(1027, 7),
        },
        .prims07 = {
            {{2, 1, 5, 4}, {119, 120, 120, 119}},
            {{6, 3, 2, 4}, {119, 119, 121, 121}},
            {{6, 7, 0, 3}, {121, 122, 122, 121}},
            {{0, 7, 5, 1}, {120, 120, 122, 122}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 654, -1654}, 0},
    },
    /* node 6: type 1, parent 5, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 123, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[7] = 4},
            .bbox = {
                {-512, -4204, -2334, 0}, {512, 495, 305, 0}, {-512, -4204, -2334, 0},
                {512, -4204, -2334, 0}, {-512, -4204, 305, 0}, {-512, 495, -2334, 0},
            },
        },
        .vertices = {
            {0, -4173, -2334, 0}, {512, -4188, -1823, 0}, {-512, -4188, -1823, 0},
            {0, -4204, -1311, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 4}, {
            {0, 1827, -4208, 0}, {4587, 3, -17, 0}, {-4587, 3, -17, 0}, {0, -1834, 4205, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 1536), BAG2_COPY_OUT(1, 1537), BAG2_COPY_OUT(3, 1539),
            BAG2_COPY_OUT(2, 1538),
        },
        .copy_in = {
            BAG2_COPY_IN(1280, 4), BAG2_COPY_IN(1281, 5), BAG2_COPY_IN(1282, 6),
            BAG2_COPY_IN(1283, 7),
        },
        .prims07 = {
            {{1, 4, 5, 0}, {123, 120, 122, 124}},
            {{3, 7, 4, 1}, {124, 122, 121, 126}},
            {{2, 0, 5, 6}, {119, 120, 123, 125}},
            {{3, 2, 6, 7}, {121, 119, 125, 126}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 21, -3440}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child 8, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 127, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[7] = 4},
            .bbox = {
                {-661, -5237, -524, 0}, {622, 20, 1101, 0}, {-824, -5237, 299, 0},
                {0, -5237, -525, 0}, {-19, -5237, 1105, 0}, {-824, 20, 299, 0},
            },
        },
        .vertices = {
            {-19, -5098, 1101, 0}, {-661, -5168, 463, 0}, {-19, -5238, -175, 0},
            {623, -5168, 463, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 1}, {
            {1, 537, 4556, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 1794), BAG2_COPY_OUT(3, 1795), BAG2_COPY_OUT(0, 1792),
            BAG2_COPY_OUT(1, 1793),
        },
        .copy_in = {
            BAG2_COPY_IN(1536, 4), BAG2_COPY_IN(1537, 5), BAG2_COPY_IN(1538, 6),
            BAG2_COPY_IN(1539, 7),
        },
        .prims07 = {
            {{5, 4, 2, 3}, {124, 123, 123, 124}},
            {{7, 0, 1, 6}, {125, 125, 127, 126}},
            {{6, 1, 2, 4}, {123, 123, 125, 125}},
            {{7, 5, 3, 0}, {127, 124, 124, 126}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -4193, -1809}, 0},
    },
    /* node 8: type 1, parent 7, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 128, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[7] = 4},
            .bbox = {
                {-908, -8053, -648, 0}, {808, 53, 1144, 0}, {-936, -8053, 264, 0},
                {-19, -8053, -652, 0}, {-50, -8053, 1151, 0}, {-936, 53, 264, 0},
            },
        },
        .vertices = {
            {809, -7944, 293, 0}, {-50, -8053, 1144, 0}, {-909, -7944, 293, 0},
            {-50, -7834, -559, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 4}, {
            {4586, 105, -1, 0}, {1, 295, 4578, 0}, {-4585, 141, -1, 0}, {0, -52, -4587, 0},
        } },
        .group1 = { {{198, 191, 191, 0}, 4}, {
            {4586, 105, -1, 0}, {1, 295, 4578, 0}, {-4585, 141, -1, 0}, {0, -52, -4587, 0},
        } },
        .group2 = { {{153, 153, 153, 0}, 4}, {
            {4586, 105, -1, 0}, {1, 295, 4578, 0}, {-4585, 141, -1, 0}, {0, -52, -4587, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(0, 2048), BAG2_COPY_OUT(1, 2049),
            BAG2_COPY_OUT(2, 2050),
        },
        .copy_in = {
            BAG2_COPY_IN(1792, 4), BAG2_COPY_IN(1793, 5), BAG2_COPY_IN(1794, 6),
            BAG2_COPY_IN(1795, 7),
        },
        .prims07 = {
            {{7, 0, 1, 4}, {127, 129, 128, 124}},
            {{6, 3, 0, 7}, {124, 128, 131, 123}},
            {{6, 5, 2, 3}, {131, 130, 125, 123}},
            {{5, 4, 1, 2}, {130, 129, 127, 125}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -5151, 474}, 0},
    },
    /* node 9: type 1, parent 8, next sibling -1, first child 10, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 140, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[9] = 4},
            .bbox = {
                {-1375, -6930, -2011, 0}, {1172, 116, 849, 0}, {-1647, -6930, -740, 0},
                {-101, -6930, -2287, 0}, {-50, -6930, 856, 0}, {-1647, 116, -740, 0},
            },
        },
        .vertices = {
            {1172, -6139, -1014, 0}, {-102, -6930, -16, 0}, {-1375, -6139, -1014, 0},
            {-102, -5347, -2012, 0},
        },
        .copy_out = {
            BAG2_COPY_OUT(3, 2307), BAG2_COPY_OUT(0, 2304), BAG2_COPY_OUT(1, 2305),
            BAG2_COPY_OUT(2, 2306),
        },
        .copy_in = {
            BAG2_COPY_IN(2048, 4), BAG2_COPY_IN(2049, 5), BAG2_COPY_IN(2050, 6),
            BAG2_COPY_IN(2051, 7),
        },
        .prims09 = {
            {{7, 6, 2, 3}, {135, 134, 134, 135}, {139, 138, 138, 139}, {{200, 222}, {211, 222}, {211, 193}, {200, 193}}, 0x20, 1, {0, 0}},
            {{4, 0, 1, 5}, {133, 133, 132, 132}, {137, 137, 136, 136}, {{200, 193}, {200, 222}, {211, 222}, {211, 193}}, 0x20, 1, {0, 0}},
            {{7, 3, 0, 4}, {132, 132, 135, 135}, {136, 136, 139, 139}, {{200, 193}, {200, 222}, {211, 222}, {211, 193}}, 0x20, 1, {0, 0}},
            {{6, 5, 1, 2}, {134, 133, 133, 134}, {138, 137, 137, 138}, {{200, 222}, {211, 222}, {211, 193}, {200, 193}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -7950, 294}, 0},
    },
    /* node 10: type 1, parent 9, next sibling -1, first child -1, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 5, .normal_base = 140, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 4,
            .prim_count = {[4] = 4, [5] = 4},
            .bbox = {
                {-1375, -4799, -4695, 0}, {1172, 813, 1003, 0}, {-1375, -4799, -4695, 0},
                {1172, -4799, -4695, 0}, {-1375, -4799, 1003, 0}, {-1375, 813, -4695, 0},
            },
        },
        .vertices = {
            {-102, -4799, -3082, 0}, {1172, -3730, -3775, 0}, {-102, -2662, -4468, 0},
            {-1375, -3730, -3775, 0}, {-102, -4328, -4696, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 5}, {
            {0, -4496, 914, 0}, {4092, -1217, -1678, 0}, {0, 1930, -4162, 0},
            {-4092, -1217, -1678, 0}, {0, -2496, -3849, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2304, 5), BAG2_COPY_IN(2305, 6), BAG2_COPY_IN(2306, 7),
            BAG2_COPY_IN(2307, 8),
        },
        .prims04 = {
            {{0, 4, 2, 3}, {144, 142, 143}, {0, 0}, {{98, 236}, {98, 230}, {103, 234}}, 0x00, 2},
            {{0, 4, 1, 2}, {144, 141, 142}, {0, 0}, {{98, 236}, {98, 230}, {103, 234}}, 0x00, 2},
            {{0, 4, 3, 0}, {144, 143, 140}, {0, 0}, {{98, 236}, {98, 230}, {103, 234}}, 0x00, 2},
            {{0, 1, 4, 0}, {141, 144, 140}, {0, 0}, {{98, 236}, {98, 230}, {103, 234}}, 0x00, 2},
        },
        .prims05 = {
            {{3, 7, 6, 0}, {140, 137, 138, 143}, {{104, 224}, {104, 254}, {98, 254}, {98, 224}}, 0x00, 2, {0, 0}},
            {{1, 0, 6, 5}, {136, 137, 140, 141}, {{104, 254}, {98, 254}, {98, 224}, {104, 224}}, 0x00, 2, {0, 0}},
            {{2, 1, 5, 8}, {139, 136, 141, 142}, {{104, 254}, {98, 254}, {98, 224}, {104, 224}}, 0x00, 2, {0, 0}},
            {{2, 8, 7, 3}, {143, 138, 139, 142}, {{104, 224}, {104, 254}, {98, 254}, {98, 224}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -6161, -1019}, 0},
    },
    /* node 11: type 1, parent 3, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 145, .group_count_a = 1, .group_count_b = 5, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 20, [7] = 5, [8] = 19, [16] = 5, [17] = 2},
            .bbox = {
                {-1565, -14894, -1674, 0}, {2340, 1703, 2763, 0}, {-2534, -14894, 326, 0},
                {109, -14894, -2190, 0}, {388, -14894, 3396, 0}, {-2534, 1703, 326, 0},
            },
        },
        .vertices = {
            {-954, -4479, -475, 0}, {-433, 129, -1674, 0}, {612, 192, -1664, 0},
            {-406, -1536, -1180, 0}, {386, -1528, -1215, 0}, {-1062, -1910, 85, 0},
            {266, -3643, -1441, 0}, {276, -14520, -410, 0}, {-1214, -7329, 1486, 0},
            {105, -7975, 2078, 0}, {1192, -7167, 1864, 0}, {332, -13851, 1965, 0},
            {948, -14735, 688, 0}, {955, -14531, 1690, 0}, {1349, -1268, 2028, 0},
            {1766, -3979, 2085, 0}, {-185, -4644, 2763, 0}, {-1565, -5092, 1332, 0},
            {-750, -1308, 2200, 0}, {-1307, -2392, -401, 0}, {993, -1308, 1383, 0},
            {-523, -1308, 1587, 0}, {2033, -1696, 314, 0}, {1507, -2901, -696, 0},
            {2340, -1680, 575, 0}, {2168, -4893, 853, 0}, {-1308, -1571, 1029, 0},
            {-724, -14560, 1473, 0}, {-586, -14894, 452, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 10}, {
            {-2604, 419, -3753, 0}, {2220, 341, -4000, 0}, {-2833, -597, -3558, 0},
            {1836, -198, -4199, 0}, {-4424, -720, -976, 0}, {-780, 351, -4507, 0},
            {2826, 691, 3547, 0}, {-3041, -46, 3435, 0}, {3924, 2370, 162, 0},
            {3331, 152, -3151, 0},
        } },
        .group1 = { {{214, 211, 225, 1}, 11}, {
            {-4340, -558, -3035, 0}, {-906, 408, -5231, 0}, {211, -631, -5283, 0},
            {-4915, -656, 1941, 0}, {-1083, -460, 5193, 0}, {-5216, -211, 1050, 0},
            {-3024, 474, 4357, 0}, {-4004, 1659, -3094, 0}, {-3760, 3715, -645, 0},
            {-5279, -356, -599, 0}, {-4943, -388, -1940, 0},
        } },
        .group2 = { {{153, 153, 153, 1}, 11}, {
            {-4340, -558, -3035, 0}, {-906, 408, -5231, 0}, {211, -631, -5283, 0},
            {-4915, -656, 1941, 0}, {-1083, -460, 5193, 0}, {-5216, -211, 1050, 0},
            {-3024, 474, 4357, 0}, {-4004, 1659, -3094, 0}, {-3760, 3715, -645, 0},
            {-5279, -356, -599, 0}, {-4943, -388, -1940, 0},
        } },
        .group3 = { {{214, 211, 225, 1}, 9}, {
            {-906, 408, -5231, 0}, {211, -631, -5283, 0}, {2717, -535, 4548, 0},
            {4955, -596, -1858, 0}, {4252, -394, 3181, 0}, {3783, -84, 3747, 0},
            {3866, 177, -3657, 0}, {4902, 1933, -763, 0}, {5278, -557, 435, 0},
        } },
        .group4 = { {{153, 153, 153, 1}, 9}, {
            {-906, 408, -5231, 0}, {211, -631, -5283, 0}, {2717, -535, 4548, 0},
            {4955, -596, -1858, 0}, {4252, -394, 3181, 0}, {3783, -84, 3747, 0},
            {3866, 177, -3657, 0}, {4902, 1933, -763, 0}, {5278, -557, 435, 0},
        } },
        .group5 = { {{215, 211, 226, 1}, 14}, {
            {211, -631, -5283, 0}, {-4915, -656, 1941, 0}, {-562, -608, 5260, 0},
            {2717, -535, 4548, 0}, {301, -144, 5314, 0}, {4955, -596, -1858, 0},
            {4252, -394, 3181, 0}, {2951, 781, 4363, 0}, {3783, -84, 3747, 0},
            {-1083, -460, 5193, 0}, {-3024, 474, 4357, 0}, {4902, 1933, -763, 0},
            {-2207, -167, 4843, 0}, {-4943, -388, -1940, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 2823), BAG2_COPY_OUT(12, 2828), BAG2_COPY_OUT(13, 2829),
            BAG2_COPY_OUT(11, 2827), BAG2_COPY_OUT(27, 2843), BAG2_COPY_OUT(28, 2844),
        },
        .copy_in = {
            BAG2_COPY_IN(771, 29), BAG2_COPY_IN(772, 30), BAG2_COPY_IN(774, 31),
            BAG2_COPY_IN(775, 32), BAG2_COPY_IN(776, 33), BAG2_COPY_IN(778, 34),
        },
        .prims06 = {
            {{0, 31, 30, 2}, {104, 102, 146}, {0, 0}},
            {{0, 3, 6, 4}, {147, 150, 148}, {0, 0}},
            {{0, 6, 3, 5}, {150, 147, 149}, {0, 0}},
            {{0, 31, 20, 32}, {104, 151, 105}, {0, 0}},
            {{0, 33, 21, 34}, {106, 152, 108}, {0, 0}},
            {{0, 11, 9, 10}, {199, 197, 198}, {0, 0}},
            {{0, 3, 34, 5}, {147, 108, 149}, {0, 0}},
            {{0, 10, 13, 11}, {198, 201, 199}, {0, 0}},
            {{0, 5, 34, 21}, {149, 108, 152}, {0, 0}},
            {{0, 16, 9, 8}, {204, 197, 196}, {0, 0}},
            {{0, 3, 1, 34}, {147, 145, 108}, {0, 0}},
            {{0, 31, 2, 4}, {104, 146, 148}, {0, 0}},
            {{0, 1, 29, 34}, {145, 101, 108}, {0, 0}},
            {{0, 16, 15, 10}, {204, 203, 198}, {0, 0}},
            {{0, 10, 9, 16}, {198, 197, 204}, {0, 0}},
            {{0, 22, 31, 23}, {153, 104, 154}, {0, 0}},
            {{0, 23, 31, 4}, {154, 104, 148}, {0, 0}},
            {{0, 15, 14, 24}, {203, 202, 206}, {0, 0}},
            {{0, 20, 31, 22}, {151, 104, 153}, {0, 0}},
            {{0, 4, 6, 23}, {148, 150, 154}, {0, 0}},
        },
        .prims07 = {
            {{32, 20, 21, 33}, {106, 152, 151, 105}},
            {{3, 4, 2, 1}, {145, 146, 148, 147}},
            {{30, 29, 1, 2}, {146, 145, 101, 102}},
            {{14, 15, 16, 18}, {205, 204, 203, 202}},
            {{11, 27, 8, 9}, {197, 196, 207, 199}},
        },
        .prims08 = {
            {{0, 19, 26, 17}, {162, 163, 160}, {173, 174, 171}, {{131, 83}, {116, 77}, {114, 106}}, 0x20, 4},
            {{0, 27, 28, 8}, {164, 165, 158}, {175, 176, 169}, {{117, 187}, {129, 189}, {113, 126}}, 0x20, 4},
            {{0, 0, 7, 6}, {155, 157, 156}, {166, 168, 167}, {{136, 101}, {140, 186}, {147, 95}}, 0x20, 4},
            {{0, 12, 13, 25}, {180, 181, 185}, {189, 190, 194}, {{227, 110}, {241, 109}, {235, 27}}, 0x20, 3},
            {{0, 7, 12, 23}, {178, 180, 183}, {187, 189, 192}, {{215, 109}, {227, 110}, {217, 10}}, 0x20, 3},
            {{0, 23, 6, 7}, {183, 177, 178}, {192, 186, 187}, {{217, 10}, {208, 17}, {215, 109}}, 0x20, 3},
            {{0, 15, 24, 25}, {182, 184, 185}, {191, 193, 194}, {{248, 20}, {233, 0}, {235, 27}}, 0x20, 3},
            {{0, 0, 28, 7}, {155, 165, 157}, {166, 176, 168}, {{136, 101}, {129, 189}, {140, 186}}, 0x20, 4},
            {{0, 0, 17, 8}, {155, 160, 158}, {166, 171, 169}, {{136, 101}, {114, 106}, {113, 126}}, 0x20, 4},
            {{0, 8, 17, 16}, {158, 160, 159}, {169, 171, 170}, {{113, 126}, {114, 106}, {96, 104}}, 0x20, 4},
            {{0, 8, 28, 0}, {158, 165, 155}, {169, 176, 166}, {{113, 126}, {129, 189}, {136, 101}}, 0x20, 4},
            {{0, 18, 16, 17}, {161, 159, 160}, {172, 170, 171}, {{101, 76}, {96, 104}, {114, 106}}, 0x20, 4},
            {{0, 18, 17, 26}, {161, 160, 163}, {172, 171, 174}, {{101, 76}, {114, 106}, {116, 77}}, 0x20, 4},
            {{0, 0, 6, 19}, {155, 156, 162}, {166, 167, 173}, {{136, 101}, {147, 95}, {131, 83}}, 0x20, 4},
            {{0, 17, 0, 19}, {160, 155, 162}, {171, 166, 173}, {{114, 106}, {136, 101}, {131, 83}}, 0x20, 4},
            {{0, 23, 12, 25}, {183, 180, 185}, {192, 189, 194}, {{217, 10}, {227, 110}, {235, 27}}, 0x20, 3},
            {{0, 25, 13, 10}, {185, 181, 179}, {194, 190, 188}, {{235, 27}, {241, 109}, {247, 47}}, 0x20, 3},
            {{0, 25, 10, 15}, {185, 179, 182}, {194, 188, 191}, {{235, 27}, {247, 47}, {248, 20}}, 0x20, 3},
            {{0, 25, 24, 23}, {185, 184, 183}, {194, 193, 192}, {{235, 27}, {233, 0}, {217, 10}}, 0x20, 3},
        },
        .prims16 = {
            {{0, 22, 23, 24}, {0, 0, 0, 0}},
            {{0, 5, 26, 19}, {0, 0, 0, 0}},
            {{0, 21, 18, 26}, {0, 0, 0, 0}},
            {{0, 19, 6, 5}, {0, 0, 0, 0}},
            {{0, 26, 5, 21}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{21, 20, 14, 18}, {0, 0, 0, 0}},
            {{22, 24, 14, 20}, {0, 0, 0, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {308, -9140, 526}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 33, .normal_base = 209, .group_count_a = 2, .group_count_b = 3, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[0] = 2, [1] = 6, [4] = 3, [5] = 11, [6] = 12, [8] = 15, [9] = 2},
            .bbox = {
                {-1778, -5489, -6628, 0}, {2845, 1966, 2403, 0}, {-2118, -5489, -6331, 0},
                {2380, -5489, -6886, 0}, {-1025, -5489, 2536, 0}, {-2118, 1966, -6331, 0},
            },
        },
        .vertices = {
            {1485, -943, 254, 0}, {1270, -5489, 1643, 0}, {49, -5489, 2057, 0},
            {-1123, -5489, 1127, 0}, {-1778, -5489, -3877, 0}, {-1241, -5489, -5833, 0},
            {289, -5489, -6628, 0}, {2118, -5489, -5850, 0}, {2846, -5489, -3117, 0},
            {2118, -3651, -5800, 0}, {289, -3712, -6579, 0}, {-1241, -3683, -5783, 0},
            {-1123, -2579, 1474, 0}, {1897, -1776, -2875, 0}, {-1119, -2148, -5324, 0},
            {2066, -2386, -5396, 0}, {293, -2159, -6029, 0}, {49, -1992, 2404, 0},
            {2846, -3428, -3117, 0}, {-1778, -3547, -3877, 0}, {-1221, -3125, -590, 0},
            {295, -1279, -3518, 0}, {-1231, -1585, -2788, 0}, {2131, -5489, -956, 0},
            {1662, -5489, 484, 0}, {-1278, -5489, 484, 0}, {1793, -3439, 310, 0},
            {-1278, -3439, 310, 0}, {-1293, -5489, -956, 0}, {194, -340, 2184, 0},
            {2003, -3718, -372, 0}, {-1235, -3718, -372, 0}, {1270, -2061, 1990, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 25}, {
            {2087, -3512, 2087, 0}, {-626, -2557, 3757, 0}, {-2608, -3428, 1579, 0},
            {-3196, -3286, -181, 0}, {-3563, 70, -2889, 0}, {-178, 126, -4582, 0},
            {3462, 73, -3009, 0}, {3727, -2637, 451, 0}, {3428, 589, -2991, 0},
            {-180, 828, -4509, 0}, {-3524, 607, -2874, 0}, {-4103, 361, 2020, 0},
            {-828, 95, 4511, 0}, {4492, 917, 150, 0}, {-4547, 590, -162, 0}, {-4552, 547, 165, 0},
            {2096, -2977, 2791, 0}, {2693, -3178, -1922, 0}, {-2682, -2970, -2243, 0},
            {3716, -1865, 1938, 0}, {-4565, 281, 357, 0}, {-2279, -3052, 2556, 0},
            {3416, -1516, 2661, 0}, {-3845, -1350, 2106, 0}, {3675, 492, 2702, 0},
        } },
        .group1 = { {{106, 32, 73, 0}, 4}, {
            {0, -388, -4571, 0}, {0, -4248, 1732, 0}, {0, -4588, 0, 0}, {0, -1436, 4357, 0},
        } },
        .group2 = { {{215, 211, 226, 1}, 8}, {
            {5034, 1669, 476, 0}, {4009, 3311, -1148, 0}, {-3486, 3332, -2258, 0},
            {3446, 3439, -2157, 0}, {8, 3818, -3711, 0}, {152, 4794, -2312, 0},
            {-4377, 2770, -1236, 0}, {-362, 1463, 5107, 0},
        } },
        .group3 = { {{214, 211, 225, 1}, 16}, {
            {5034, 1669, 476, 0}, {3979, 684, -3472, 0}, {-209, 961, -5233, 0},
            {-4090, 705, -3336, 0}, {-4762, 419, 2345, 0}, {4009, 3311, -1148, 0},
            {-3486, 3332, -2258, 0}, {3446, 3439, -2157, 0}, {8, 3818, -3711, 0},
            {-961, 110, 5236, 0}, {5214, 1065, 174, 0}, {-5277, 685, -188, 0}, {-5283, 635, 191, 0},
            {-4377, 2770, -1236, 0}, {-362, 1463, 5107, 0}, {4265, 571, 3136, 0},
        } },
        .group4 = { {{153, 153, 153, 1}, 16}, {
            {5034, 1669, 476, 0}, {3979, 684, -3472, 0}, {-209, 961, -5233, 0},
            {-4090, 705, -3336, 0}, {-4762, 419, 2345, 0}, {4009, 3311, -1148, 0},
            {-3486, 3332, -2258, 0}, {3446, 3439, -2157, 0}, {8, 3818, -3711, 0},
            {-961, 110, 5236, 0}, {5214, 1065, 174, 0}, {-5277, 685, -188, 0}, {-5283, 635, 191, 0},
            {-4377, 2770, -1236, 0}, {-362, 1463, 5107, 0}, {4265, 571, 3136, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2823, 33), BAG2_COPY_IN(2843, 34), BAG2_COPY_IN(2827, 35),
            BAG2_COPY_IN(2828, 36), BAG2_COPY_IN(2829, 37), BAG2_COPY_IN(2844, 38),
        },
        .prims00 = {
            {{0, 7, 6, 5}, 236, {0, 0}},
            {{0, 3, 2, 1}, 236, {0, 0}},
        },
        .prims01 = {
            {{24, 26, 27, 25}, 234, {0, 0}},
            {{26, 30, 31, 27}, 235, {0, 0}},
            {{3, 1, 24, 25}, 236, {0, 0}},
            {{30, 23, 28, 31}, 237, {0, 0}},
            {{23, 8, 4, 28}, 236, {0, 0}},
            {{5, 4, 8, 7}, 236, {0, 0}},
        },
        .prims04 = {
            {{0, 19, 20, 31}, {223, 224, 232}, {0, 0}, {{214, 223}, {207, 223}, {207, 231}}, 0x00, 2},
            {{0, 8, 23, 30}, {216, 225, 231}, {0, 0}, {{215, 250}, {208, 250}, {207, 231}}, 0x00, 2},
            {{0, 30, 18, 8}, {231, 222, 216}, {0, 0}, {{207, 231}, {214, 223}, {215, 250}}, 0x00, 2},
        },
        .prims05 = {
            {{27, 31, 20, 12}, {220, 224, 232, 229}, {{201, 223}, {207, 223}, {207, 231}, {205, 228}}, 0x00, 2, {0, 0}},
            {{28, 4, 19, 31}, {232, 223, 212, 230}, {{207, 231}, {214, 223}, {215, 250}, {208, 250}}, 0x00, 2, {0, 0}},
            {{10, 11, 5, 6}, {214, 213, 219, 218}, {{215, 250}, {223, 250}, {223, 223}, {214, 223}}, 0x00, 2, {0, 0}},
            {{9, 7, 8, 18}, {222, 216, 215, 217}, {{214, 223}, {215, 250}, {223, 250}, {223, 223}}, 0x00, 2, {0, 0}},
            {{10, 6, 7, 9}, {217, 215, 214, 218}, {{214, 223}, {215, 250}, {223, 250}, {223, 223}}, 0x00, 2, {0, 0}},
            {{11, 19, 4, 5}, {213, 212, 223, 219}, {{223, 250}, {215, 250}, {214, 223}, {223, 223}}, 0x00, 2, {0, 0}},
            {{25, 27, 12, 3}, {211, 220, 229, 227}, {{201, 250}, {201, 223}, {205, 228}, {203, 250}}, 0x00, 2, {0, 0}},
            {{24, 1, 32, 26}, {228, 233, 209, 226}, {{204, 230}, {199, 223}, {200, 250}, {204, 250}}, 0x00, 2, {0, 0}},
            {{12, 17, 2, 3}, {211, 210, 221, 220}, {{201, 250}, {199, 250}, {198, 223}, {201, 223}}, 0x00, 2, {0, 0}},
            {{32, 1, 2, 17}, {221, 210, 209, 233}, {{201, 223}, {201, 250}, {199, 250}, {198, 223}}, 0x00, 2, {0, 0}},
            {{26, 32, 18, 30}, {231, 222, 233, 228}, {{207, 231}, {214, 223}, {199, 223}, {204, 230}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 34, 35, 29}, {207, 199, 245}, {0, 0}},
            {{0, 14, 16, 21}, {240, 242, 243}, {0, 0}},
            {{0, 15, 13, 21}, {241, 239, 243}, {0, 0}},
            {{0, 0, 37, 36}, {238, 201, 200}, {0, 0}},
            {{0, 21, 22, 14}, {243, 244, 240}, {0, 0}},
            {{0, 21, 16, 15}, {243, 242, 241}, {0, 0}},
            {{0, 36, 33, 13}, {200, 195, 239}, {0, 0}},
            {{0, 33, 22, 21}, {195, 244, 243}, {0, 0}},
            {{0, 29, 35, 37}, {245, 199, 201}, {0, 0}},
            {{0, 21, 13, 33}, {243, 239, 195}, {0, 0}},
            {{0, 13, 0, 36}, {239, 238, 200}, {0, 0}},
            {{0, 22, 33, 38}, {244, 195, 208}, {0, 0}},
        },
        .prims08 = {
            {{0, 37, 32, 29}, {181, 261, 260}, {190, 277, 276}, {{196, 175}, {206, 223}, {196, 198}}, 0x20, 1},
            {{0, 34, 12, 20}, {164, 250, 258}, {175, 266, 274}, {{225, 181}, {228, 223}, {219, 223}}, 0x20, 1},
            {{0, 19, 22, 20}, {257, 259, 258}, {273, 275, 274}, {{219, 223}, {223, 201}, {228, 223}}, 0x20, 1},
            {{0, 32, 37, 0}, {261, 181, 246}, {277, 190, 262}, {{206, 223}, {196, 175}, {206, 201}}, 0x20, 1},
            {{0, 14, 22, 19}, {252, 259, 257}, {268, 275, 273}, {{217, 205}, {226, 201}, {219, 223}}, 0x20, 1},
            {{0, 32, 17, 29}, {261, 255, 260}, {277, 271, 276}, {{206, 223}, {198, 223}, {195, 198}}, 0x20, 1},
            {{0, 0, 18, 32}, {246, 256, 261}, {262, 272, 277}, {{206, 201}, {219, 223}, {206, 223}}, 0x20, 1},
            {{0, 29, 12, 34}, {260, 250, 164}, {276, 266, 175}, {{223, 197}, {219, 223}, {216, 180}}, 0x20, 1},
            {{0, 29, 17, 12}, {260, 255, 250}, {276, 271, 266}, {{205, 197}, {206, 223}, {198, 223}}, 0x20, 1},
            {{0, 15, 9, 18}, {253, 247, 256}, {269, 263, 272}, {{226, 206}, {228, 223}, {219, 223}}, 0x20, 1},
            {{0, 11, 14, 19}, {249, 252, 257}, {265, 268, 273}, {{219, 223}, {226, 206}, {228, 223}}, 0x20, 1},
            {{0, 18, 13, 15}, {256, 251, 253}, {272, 267, 269}, {{219, 223}, {217, 205}, {226, 206}}, 0x20, 1},
            {{0, 0, 13, 18}, {246, 251, 256}, {262, 267, 272}, {{206, 201}, {217, 205}, {219, 223}}, 0x20, 1},
            {{0, 20, 38, 34}, {258, 165, 164}, {274, 176, 175}, {{219, 223}, {217, 180}, {222, 180}}, 0x20, 1},
            {{0, 38, 20, 22}, {165, 258, 259}, {176, 274, 275}, {{224, 181}, {219, 223}, {216, 201}}, 0x20, 1},
        },
        .prims09 = {
            {{14, 11, 10, 16}, {254, 248, 249, 252}, {270, 264, 265, 268}, {{206, 205}, {206, 223}, {199, 223}, {200, 205}}, 0x20, 1, {0, 0}},
            {{15, 16, 10, 9}, {247, 248, 254, 253}, {263, 264, 270, 269}, {{206, 223}, {219, 223}, {209, 205}, {206, 207}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {156, -15818, 697}, 0},
    },
    /* node 13: type 1, parent 2, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 278, .group_count_a = 1, .group_count_b = 5, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 20, [7] = 5, [8] = 19, [16] = 5, [17] = 2},
            .bbox = {
                {-1565, -14894, -2763, 0}, {2340, 1703, 1674, 0}, {-2534, -14894, -326, 0},
                {388, -14894, -3396, 0}, {109, -14894, 2190, 0}, {-2534, 1703, -326, 0},
            },
        },
        .vertices = {
            {-954, -4479, 475, 0}, {-433, 129, 1674, 0}, {612, 192, 1664, 0},
            {-406, -1536, 1180, 0}, {386, -1528, 1215, 0}, {-1062, -1910, -85, 0},
            {266, -3643, 1441, 0}, {276, -14520, 410, 0}, {-1214, -7329, -1486, 0},
            {105, -7975, -2078, 0}, {1192, -7167, -1864, 0}, {332, -13851, -1965, 0},
            {948, -14735, -688, 0}, {955, -14531, -1690, 0}, {1349, -1268, -2028, 0},
            {1766, -3979, -2085, 0}, {-185, -4644, -2763, 0}, {-1565, -5092, -1332, 0},
            {-750, -1308, -2200, 0}, {-1307, -2392, 401, 0}, {993, -1308, -1383, 0},
            {-523, -1308, -1587, 0}, {2033, -1696, -314, 0}, {1507, -2901, 696, 0},
            {2340, -1680, -575, 0}, {2168, -4893, -853, 0}, {-1308, -1571, -1029, 0},
            {-724, -14560, -1473, 0}, {-586, -14894, -452, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 10}, {
            {-2604, 419, 3753, 0}, {2220, 341, 4000, 0}, {-2833, -597, 3558, 0},
            {1836, -198, 4199, 0}, {-4424, -720, 976, 0}, {-780, 351, 4507, 0},
            {2826, 691, -3547, 0}, {-3041, -46, -3435, 0}, {3924, 2370, -162, 0},
            {3331, 152, 3151, 0},
        } },
        .group1 = { {{214, 211, 225, 1}, 11}, {
            {-4340, -558, 3035, 0}, {-906, 408, 5231, 0}, {211, -631, 5283, 0},
            {-4915, -656, -1941, 0}, {-1083, -460, -5193, 0}, {-5216, -211, -1050, 0},
            {-3024, 474, -4357, 0}, {-4004, 1659, 3094, 0}, {-3760, 3715, 645, 0},
            {-5279, -356, 599, 0}, {-4943, -388, 1940, 0},
        } },
        .group2 = { {{153, 153, 153, 1}, 11}, {
            {-4340, -558, 3035, 0}, {-906, 408, 5231, 0}, {211, -631, 5283, 0},
            {-4915, -656, -1941, 0}, {-1083, -460, -5193, 0}, {-5216, -211, -1050, 0},
            {-3024, 474, -4357, 0}, {-4004, 1659, 3094, 0}, {-3760, 3715, 645, 0},
            {-5279, -356, 599, 0}, {-4943, -388, 1940, 0},
        } },
        .group3 = { {{214, 211, 225, 1}, 9}, {
            {-906, 408, 5231, 0}, {211, -631, 5283, 0}, {2717, -535, -4548, 0},
            {4955, -596, 1858, 0}, {4252, -394, -3181, 0}, {3783, -84, -3747, 0},
            {3866, 177, 3657, 0}, {4902, 1933, 763, 0}, {5278, -557, -435, 0},
        } },
        .group4 = { {{153, 153, 153, 1}, 9}, {
            {-906, 408, 5231, 0}, {211, -631, 5283, 0}, {2717, -535, -4548, 0},
            {4955, -596, 1858, 0}, {4252, -394, -3181, 0}, {3783, -84, -3747, 0},
            {3866, 177, 3657, 0}, {4902, 1933, 763, 0}, {5278, -557, -435, 0},
        } },
        .group5 = { {{215, 211, 226, 1}, 14}, {
            {211, -631, 5283, 0}, {-4915, -656, -1941, 0}, {-562, -608, -5260, 0},
            {2717, -535, -4548, 0}, {301, -144, -5314, 0}, {4955, -596, 1858, 0},
            {4252, -394, -3181, 0}, {2951, 781, -4363, 0}, {3783, -84, -3747, 0},
            {-1083, -460, -5193, 0}, {-3024, 474, -4357, 0}, {4902, 1933, 763, 0},
            {-2207, -167, -4843, 0}, {-4943, -388, 1940, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 3335), BAG2_COPY_OUT(28, 3356), BAG2_COPY_OUT(27, 3355),
            BAG2_COPY_OUT(11, 3339), BAG2_COPY_OUT(13, 3341), BAG2_COPY_OUT(12, 3340),
        },
        .copy_in = {
            BAG2_COPY_IN(515, 29), BAG2_COPY_IN(516, 30), BAG2_COPY_IN(518, 31),
            BAG2_COPY_IN(519, 32), BAG2_COPY_IN(520, 33), BAG2_COPY_IN(522, 34),
        },
        .prims06 = {
            {{0, 2, 30, 31}, {279, 87, 89}, {0, 0}},
            {{0, 4, 6, 3}, {281, 283, 280}, {0, 0}},
            {{0, 5, 3, 6}, {282, 280, 283}, {0, 0}},
            {{0, 32, 20, 31}, {90, 284, 89}, {0, 0}},
            {{0, 34, 21, 33}, {93, 285, 91}, {0, 0}},
            {{0, 10, 9, 11}, {331, 330, 332}, {0, 0}},
            {{0, 5, 34, 3}, {282, 93, 280}, {0, 0}},
            {{0, 11, 13, 10}, {332, 334, 331}, {0, 0}},
            {{0, 21, 34, 5}, {285, 93, 282}, {0, 0}},
            {{0, 8, 9, 16}, {329, 330, 337}, {0, 0}},
            {{0, 34, 1, 3}, {93, 278, 280}, {0, 0}},
            {{0, 4, 2, 31}, {281, 279, 89}, {0, 0}},
            {{0, 34, 29, 1}, {93, 86, 278}, {0, 0}},
            {{0, 10, 15, 16}, {331, 336, 337}, {0, 0}},
            {{0, 16, 9, 10}, {337, 330, 331}, {0, 0}},
            {{0, 23, 31, 22}, {287, 89, 286}, {0, 0}},
            {{0, 4, 31, 23}, {281, 89, 287}, {0, 0}},
            {{0, 24, 14, 15}, {339, 335, 336}, {0, 0}},
            {{0, 22, 31, 20}, {286, 89, 284}, {0, 0}},
            {{0, 23, 6, 4}, {287, 283, 281}, {0, 0}},
        },
        .prims07 = {
            {{32, 33, 21, 20}, {284, 285, 91, 90}},
            {{3, 1, 2, 4}, {281, 279, 278, 280}},
            {{30, 2, 1, 29}, {86, 278, 279, 87}},
            {{14, 18, 16, 15}, {336, 337, 338, 335}},
            {{11, 9, 8, 27}, {340, 329, 330, 332}},
        },
        .prims08 = {
            {{0, 17, 26, 19}, {293, 296, 295}, {304, 307, 306}, {{114, 106}, {116, 77}, {131, 83}}, 0x20, 4},
            {{0, 8, 28, 27}, {291, 298, 297}, {302, 309, 308}, {{113, 126}, {129, 189}, {117, 187}}, 0x20, 4},
            {{0, 6, 7, 0}, {289, 290, 288}, {300, 301, 299}, {{147, 95}, {140, 186}, {136, 101}}, 0x20, 4},
            {{0, 25, 13, 12}, {318, 314, 313}, {327, 323, 322}, {{235, 27}, {241, 109}, {227, 110}}, 0x20, 3},
            {{0, 23, 12, 7}, {316, 313, 311}, {325, 322, 320}, {{217, 10}, {227, 110}, {215, 109}}, 0x20, 3},
            {{0, 7, 6, 23}, {311, 310, 316}, {320, 319, 325}, {{215, 109}, {208, 17}, {217, 10}}, 0x20, 3},
            {{0, 25, 24, 15}, {318, 317, 315}, {327, 326, 324}, {{235, 27}, {233, 0}, {248, 20}}, 0x20, 3},
            {{0, 7, 28, 0}, {290, 298, 288}, {301, 309, 299}, {{140, 186}, {129, 189}, {136, 101}}, 0x20, 4},
            {{0, 8, 17, 0}, {291, 293, 288}, {302, 304, 299}, {{113, 126}, {114, 106}, {136, 101}}, 0x20, 4},
            {{0, 16, 17, 8}, {292, 293, 291}, {303, 304, 302}, {{96, 104}, {114, 106}, {113, 126}}, 0x20, 4},
            {{0, 0, 28, 8}, {288, 298, 291}, {299, 309, 302}, {{136, 101}, {129, 189}, {113, 126}}, 0x20, 4},
            {{0, 17, 16, 18}, {293, 292, 294}, {304, 303, 305}, {{114, 106}, {96, 104}, {101, 76}}, 0x20, 4},
            {{0, 26, 17, 18}, {296, 293, 294}, {307, 304, 305}, {{116, 77}, {114, 106}, {101, 76}}, 0x20, 4},
            {{0, 19, 6, 0}, {295, 289, 288}, {306, 300, 299}, {{131, 83}, {147, 95}, {136, 101}}, 0x20, 4},
            {{0, 19, 0, 17}, {295, 288, 293}, {306, 299, 304}, {{131, 83}, {136, 101}, {114, 106}}, 0x20, 4},
            {{0, 25, 12, 23}, {318, 313, 316}, {327, 322, 325}, {{235, 27}, {227, 110}, {217, 10}}, 0x20, 3},
            {{0, 10, 13, 25}, {312, 314, 318}, {321, 323, 327}, {{247, 47}, {241, 109}, {235, 27}}, 0x20, 3},
            {{0, 15, 10, 25}, {315, 312, 318}, {324, 321, 327}, {{248, 20}, {247, 47}, {235, 27}}, 0x20, 3},
            {{0, 23, 24, 25}, {316, 317, 318}, {325, 326, 327}, {{217, 10}, {233, 0}, {235, 27}}, 0x20, 3},
        },
        .prims16 = {
            {{0, 24, 23, 22}, {0, 0, 0, 0}},
            {{0, 19, 26, 5}, {0, 0, 0, 0}},
            {{0, 26, 18, 21}, {0, 0, 0, 0}},
            {{0, 5, 6, 19}, {0, 0, 0, 0}},
            {{0, 21, 5, 26}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{21, 18, 14, 20}, {0, 0, 0, 0}},
            {{22, 20, 14, 24}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {308, -9140, -526}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child -1, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 33, .normal_base = 342, .group_count_a = 2, .group_count_b = 3, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[0] = 2, [1] = 6, [4] = 3, [5] = 11, [6] = 12, [8] = 15, [9] = 2},
            .bbox = {
                {-1778, -5489, -2403, 0}, {2845, 1966, 6628, 0}, {-2118, -5489, 6331, 0},
                {-1025, -5489, -2536, 0}, {2380, -5489, 6886, 0}, {-2118, 1966, 6331, 0},
            },
        },
        .vertices = {
            {1485, -943, -254, 0}, {1270, -5489, -1643, 0}, {49, -5489, -2057, 0},
            {-1123, -5489, -1127, 0}, {-1778, -5489, 3877, 0}, {-1241, -5489, 5833, 0},
            {289, -5489, 6628, 0}, {2118, -5489, 5850, 0}, {2846, -5489, 3117, 0},
            {2118, -3651, 5800, 0}, {289, -3712, 6579, 0}, {-1241, -3683, 5783, 0},
            {-1123, -2579, -1474, 0}, {1897, -1776, 2875, 0}, {-1119, -2148, 5324, 0},
            {2066, -2386, 5396, 0}, {293, -2159, 6029, 0}, {49, -1992, -2404, 0},
            {2846, -3428, 3117, 0}, {-1778, -3547, 3877, 0}, {-1221, -3125, 590, 0},
            {295, -1279, 3518, 0}, {-1231, -1585, 2788, 0}, {2131, -5489, 956, 0},
            {1662, -5489, -484, 0}, {-1278, -5489, -484, 0}, {1793, -3439, -310, 0},
            {-1278, -3439, -310, 0}, {-1293, -5489, 956, 0}, {194, -340, -2184, 0},
            {2003, -3718, 372, 0}, {-1235, -3718, 372, 0}, {1270, -2061, -1990, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 25}, {
            {2087, -3512, -2087, 0}, {-626, -2557, -3757, 0}, {-2608, -3428, -1579, 0},
            {-3196, -3286, 181, 0}, {-3563, 70, 2889, 0}, {-178, 126, 4582, 0}, {3462, 73, 3009, 0},
            {3727, -2637, -451, 0}, {3428, 589, 2991, 0}, {-180, 828, 4509, 0},
            {-3524, 607, 2874, 0}, {-4103, 361, -2020, 0}, {-828, 95, -4511, 0},
            {4492, 917, -150, 0}, {-4547, 590, 162, 0}, {-4552, 547, -165, 0},
            {2096, -2977, -2791, 0}, {2693, -3178, 1922, 0}, {-2682, -2970, 2243, 0},
            {3716, -1865, -1938, 0}, {-4565, 281, -357, 0}, {-2279, -3052, -2556, 0},
            {3416, -1516, -2661, 0}, {-3845, -1350, -2106, 0}, {3675, 492, -2702, 0},
        } },
        .group1 = { {{106, 32, 73, 0}, 4}, {
            {0, -388, 4571, 0}, {0, -4248, -1732, 0}, {0, -4588, 0, 0}, {0, -1436, -4357, 0},
        } },
        .group2 = { {{215, 211, 226, 1}, 8}, {
            {5034, 1669, -476, 0}, {4009, 3311, 1148, 0}, {-3486, 3332, 2258, 0},
            {3446, 3439, 2157, 0}, {8, 3818, 3711, 0}, {152, 4794, 2312, 0}, {-4377, 2770, 1236, 0},
            {-362, 1463, -5107, 0},
        } },
        .group3 = { {{214, 211, 225, 1}, 16}, {
            {5034, 1669, -476, 0}, {3979, 684, 3472, 0}, {-209, 961, 5233, 0},
            {-4090, 705, 3336, 0}, {-4762, 419, -2345, 0}, {4009, 3311, 1148, 0},
            {-3486, 3332, 2258, 0}, {3446, 3439, 2157, 0}, {8, 3818, 3711, 0},
            {-961, 110, -5236, 0}, {5214, 1065, -174, 0}, {-5277, 685, 188, 0},
            {-5283, 635, -191, 0}, {-4377, 2770, 1236, 0}, {-362, 1463, -5107, 0},
            {4265, 571, -3136, 0},
        } },
        .group4 = { {{153, 153, 153, 1}, 16}, {
            {5034, 1669, -476, 0}, {3979, 684, 3472, 0}, {-209, 961, 5233, 0},
            {-4090, 705, 3336, 0}, {-4762, 419, -2345, 0}, {4009, 3311, 1148, 0},
            {-3486, 3332, 2258, 0}, {3446, 3439, 2157, 0}, {8, 3818, 3711, 0},
            {-961, 110, -5236, 0}, {5214, 1065, -174, 0}, {-5277, 685, 188, 0},
            {-5283, 635, -191, 0}, {-4377, 2770, 1236, 0}, {-362, 1463, -5107, 0},
            {4265, 571, -3136, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3335, 33), BAG2_COPY_IN(3355, 34), BAG2_COPY_IN(3339, 35),
            BAG2_COPY_IN(3340, 36), BAG2_COPY_IN(3341, 37), BAG2_COPY_IN(3356, 38),
        },
        .prims00 = {
            {{0, 5, 6, 7}, 369, {0, 0}},
            {{0, 1, 2, 3}, 369, {0, 0}},
        },
        .prims01 = {
            {{24, 25, 27, 26}, 367, {0, 0}},
            {{27, 31, 30, 26}, 368, {0, 0}},
            {{3, 25, 24, 1}, 369, {0, 0}},
            {{31, 28, 23, 30}, 370, {0, 0}},
            {{23, 28, 4, 8}, 369, {0, 0}},
            {{5, 7, 8, 4}, 369, {0, 0}},
        },
        .prims04 = {
            {{0, 31, 20, 19}, {365, 357, 356}, {0, 0}, {{207, 231}, {207, 223}, {214, 223}}, 0x00, 2},
            {{0, 30, 23, 8}, {364, 358, 349}, {0, 0}, {{207, 231}, {208, 250}, {215, 250}}, 0x00, 2},
            {{0, 8, 18, 30}, {349, 355, 364}, {0, 0}, {{215, 250}, {214, 223}, {207, 231}}, 0x00, 2},
        },
        .prims05 = {
            {{27, 12, 20, 31}, {365, 357, 353, 362}, {{207, 231}, {207, 223}, {201, 223}, {205, 228}}, 0x00, 2, {0, 0}},
            {{28, 31, 19, 4}, {345, 356, 365, 363}, {{215, 250}, {214, 223}, {207, 231}, {208, 250}}, 0x00, 2, {0, 0}},
            {{10, 6, 5, 11}, {352, 346, 347, 351}, {{223, 223}, {223, 250}, {215, 250}, {214, 223}}, 0x00, 2, {0, 0}},
            {{9, 18, 8, 7}, {348, 349, 355, 350}, {{223, 250}, {215, 250}, {214, 223}, {223, 223}}, 0x00, 2, {0, 0}},
            {{10, 9, 7, 6}, {347, 348, 350, 351}, {{223, 250}, {215, 250}, {214, 223}, {223, 223}}, 0x00, 2, {0, 0}},
            {{11, 5, 4, 19}, {356, 345, 346, 352}, {{214, 223}, {215, 250}, {223, 250}, {223, 223}}, 0x00, 2, {0, 0}},
            {{25, 3, 12, 27}, {362, 353, 344, 360}, {{205, 228}, {201, 223}, {201, 250}, {203, 250}}, 0x00, 2, {0, 0}},
            {{24, 26, 32, 1}, {342, 366, 361, 359}, {{200, 250}, {199, 223}, {204, 230}, {204, 250}}, 0x00, 2, {0, 0}},
            {{12, 3, 2, 17}, {354, 343, 344, 353}, {{198, 223}, {199, 250}, {201, 250}, {201, 223}}, 0x00, 2, {0, 0}},
            {{32, 17, 2, 1}, {342, 343, 354, 366}, {{199, 250}, {201, 250}, {201, 223}, {198, 223}}, 0x00, 2, {0, 0}},
            {{26, 30, 18, 32}, {366, 355, 364, 361}, {{199, 223}, {214, 223}, {207, 231}, {204, 230}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 29, 35, 34}, {378, 332, 340}, {0, 0}},
            {{0, 21, 16, 14}, {376, 375, 373}, {0, 0}},
            {{0, 21, 13, 15}, {376, 372, 374}, {0, 0}},
            {{0, 36, 37, 0}, {333, 334, 371}, {0, 0}},
            {{0, 14, 22, 21}, {373, 377, 376}, {0, 0}},
            {{0, 15, 16, 21}, {374, 375, 376}, {0, 0}},
            {{0, 13, 33, 36}, {372, 328, 333}, {0, 0}},
            {{0, 21, 22, 33}, {376, 377, 328}, {0, 0}},
            {{0, 37, 35, 29}, {334, 332, 378}, {0, 0}},
            {{0, 33, 13, 21}, {328, 372, 376}, {0, 0}},
            {{0, 36, 0, 13}, {333, 371, 372}, {0, 0}},
            {{0, 38, 33, 22}, {341, 328, 377}, {0, 0}},
        },
        .prims08 = {
            {{0, 29, 32, 37}, {393, 394, 314}, {409, 410, 323}, {{196, 198}, {206, 223}, {196, 175}}, 0x20, 1},
            {{0, 20, 12, 34}, {391, 383, 297}, {407, 399, 308}, {{219, 223}, {228, 223}, {225, 181}}, 0x20, 1},
            {{0, 20, 22, 19}, {391, 392, 390}, {407, 408, 406}, {{228, 223}, {223, 201}, {219, 223}}, 0x20, 1},
            {{0, 0, 37, 32}, {379, 314, 394}, {395, 323, 410}, {{206, 201}, {196, 175}, {206, 223}}, 0x20, 1},
            {{0, 19, 22, 14}, {390, 392, 385}, {406, 408, 401}, {{219, 223}, {226, 201}, {217, 205}}, 0x20, 1},
            {{0, 29, 17, 32}, {393, 388, 394}, {409, 404, 410}, {{195, 198}, {198, 223}, {206, 223}}, 0x20, 1},
            {{0, 32, 18, 0}, {394, 389, 379}, {410, 405, 395}, {{206, 223}, {219, 223}, {206, 201}}, 0x20, 1},
            {{0, 34, 12, 29}, {297, 383, 393}, {308, 399, 409}, {{216, 180}, {219, 223}, {223, 197}}, 0x20, 1},
            {{0, 12, 17, 29}, {383, 388, 393}, {399, 404, 409}, {{198, 223}, {206, 223}, {205, 197}}, 0x20, 1},
            {{0, 18, 9, 15}, {389, 380, 386}, {405, 396, 402}, {{219, 223}, {228, 223}, {226, 206}}, 0x20, 1},
            {{0, 19, 14, 11}, {390, 385, 382}, {406, 401, 398}, {{228, 223}, {226, 206}, {219, 223}}, 0x20, 1},
            {{0, 15, 13, 18}, {386, 384, 389}, {402, 400, 405}, {{226, 206}, {217, 205}, {219, 223}}, 0x20, 1},
            {{0, 18, 13, 0}, {389, 384, 379}, {405, 400, 395}, {{219, 223}, {217, 205}, {206, 201}}, 0x20, 1},
            {{0, 34, 38, 20}, {297, 298, 391}, {308, 309, 407}, {{222, 180}, {217, 180}, {219, 223}}, 0x20, 1},
            {{0, 22, 20, 38}, {392, 391, 298}, {408, 407, 309}, {{216, 201}, {219, 223}, {224, 181}}, 0x20, 1},
        },
        .prims09 = {
            {{14, 16, 10, 11}, {382, 381, 387, 385}, {398, 397, 403, 401}, {{199, 223}, {206, 223}, {206, 205}, {200, 205}}, 0x20, 1, {0, 0}},
            {{15, 9, 10, 16}, {387, 381, 380, 386}, {403, 397, 396, 402}, {{209, 205}, {219, 223}, {206, 223}, {206, 207}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {156, -15818, -697}, 0},
    },
    /* node 15: type 1, parent 1, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 8, .normal_base = 411, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 0,
            .prim_count = {[4] = 1, [5] = 1, [6] = 1},
            .bbox = {
                {-95, 1771, -2858, 0}, {95, 5829, 2448, 0}, {-95, 1771, -2858, 0},
                {95, 1771, -2858, 0}, {-95, 1771, 2448, 0}, {-95, 5829, -2858, 0},
            },
        },
        .vertices = {
            {-73, 5829, -2323, 0}, {73, 5829, -2323, 0}, {0, 3916, -2859, 0}, {-95, 5073, 321, 0},
            {-52, 2457, 2291, 0}, {95, 5073, 321, 0}, {52, 2457, 2291, 0}, {0, 1771, 2448, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 5}, {
            {0, 1237, -4418, 0}, {0, 1237, -4418, 0}, {0, 2760, 3664, 0}, {0, 1937, 4159, 0},
            {0, 1028, 4471, 0},
        } },
        .group1 = { {{209, 204, 204, 0}, 6}, {
            {0, 1237, -4418, 0}, {0, 2760, 3664, 0}, {0, 1937, 4159, 0}, {0, 2760, 3664, 0},
            {0, 1937, 4159, 0}, {0, 1028, 4471, 0},
        } },
        .group2 = { {{255, 170, 139, 0}, 4}, {
            {0, 1105, -3944, 0}, {0, 1105, -3944, 0}, {0, 2464, 3272, 0}, {0, 2464, 3272, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 3847), BAG2_COPY_OUT(4, 3844), BAG2_COPY_OUT(3, 3843),
            BAG2_COPY_OUT(5, 3845), BAG2_COPY_OUT(6, 3846), BAG2_COPY_OUT(2, 3842),
            BAG2_COPY_OUT(0, 3840), BAG2_COPY_OUT(1, 3841),
        },
        .prims04 = {
            {{0, 6, 7, 4}, {414, 415, 414}, {0, 0}, {{155, 60}, {154, 72}, {154, 60}}, 0x00, 4},
        },
        .prims05 = {
            {{4, 3, 5, 6}, {414, 413, 413, 414}, {{155, 60}, {155, 12}, {154, 12}, {154, 60}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 2, 1, 0}, {416, 416, 416}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1697, 201}, 0},
    },
    /* node 16: type 1, parent 15, next sibling 17, first child 23, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 426, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 11,
            .prim_count = {[6] = 14, [8] = 28, [9] = 1},
            .bbox = {
                {0, -3699, -3880, 0}, {3835, 2840, 2654, 0}, {0, -3699, -3880, 0},
                {3835, -3699, -3880, 0}, {0, -3699, 2654, 0}, {0, 2840, -3880, 0},
            },
        },
        .vertices = {
            {3055, -727, -3413, 0}, {1473, 385, 2654, 0}, {3835, 161, 659, 0},
            {2490, 2608, -342, 0}, {2747, 672, -1871, 0}, {3353, 935, -1404, 0},
            {2296, 2421, 1532, 0}, {427, 2317, -933, 0}, {813, -767, -3742, 0},
            {1069, -2322, -2967, 0}, {2346, -2524, -2286, 0}, {3448, 406, -1159, 0},
            {1969, 123, -3370, 0}, {1871, -1639, -3719, 0}, {530, 2262, -1227, 0},
            {3000, -1802, -2881, 0}, {2093, -742, -3880, 0}, {2873, -1540, -1700, 0},
            {3428, -932, -2400, 0}, {1027, 1045, -2025, 0}, {3146, 562, 1757, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 17}, {
            {3290, 893, -3070, 0}, {726, 3602, -2746, 0}, {1984, 2719, -3117, 0},
            {2444, 1024, -3745, 0}, {-1639, 4074, -1327, 0}, {-1992, 706, -4071, 0},
            {-197, -1926, -4159, 0}, {2158, -3208, -2470, 0}, {4194, 484, -1795, 0},
            {697, 3189, -3223, 0}, {798, -2396, -3829, 0}, {-930, 3324, -3022, 0},
            {3300, -2515, -1957, 0}, {752, 759, -4461, 0}, {4255, -1716, -3, 0},
            {4449, -1114, -111, 0}, {-524, 3188, -3257, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 20}, {
            {3290, 893, -3070, 0}, {4313, -1527, 340, 0}, {726, 3602, -2746, 0},
            {1984, 2719, -3117, 0}, {2444, 1024, -3745, 0}, {1422, 1651, 4037, 0},
            {-1639, 4074, -1327, 0}, {-1992, 706, -4071, 0}, {-197, -1926, -4159, 0},
            {2158, -3208, -2470, 0}, {4194, 484, -1795, 0}, {697, 3189, -3223, 0},
            {798, -2396, -3829, 0}, {-930, 3324, -3022, 0}, {3300, -2515, -1957, 0},
            {752, 759, -4461, 0}, {4255, -1716, -3, 0}, {4449, -1114, -111, 0},
            {-524, 3188, -3257, 0}, {2640, -851, 3654, 0},
        } },
        .group2 = { {{209, 204, 204, 0}, 8}, {
            {640, -395, 4525, 0}, {4313, -1527, 340, 0}, {1422, 1651, 4037, 0},
            {1169, -229, -4430, 0}, {3842, -1796, -1749, 0}, {4361, -1383, 337, 0},
            {4255, -1716, -3, 0}, {2640, -851, 3654, 0},
        } },
        .group3 = { {{255, 170, 139, 0}, 1}, {
            {-1463, 3638, -1185, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 4103), BAG2_COPY_OUT(3, 4099), BAG2_COPY_OUT(5, 4101),
            BAG2_COPY_OUT(11, 4107), BAG2_COPY_OUT(2, 4098), BAG2_COPY_OUT(20, 4116),
            BAG2_COPY_OUT(6, 4102),
        },
        .copy_in = {
            BAG2_COPY_IN(3840, 21), BAG2_COPY_IN(256, 22), BAG2_COPY_IN(260, 23),
            BAG2_COPY_IN(3842, 24), BAG2_COPY_IN(257, 25), BAG2_COPY_IN(259, 26),
            BAG2_COPY_IN(258, 27), BAG2_COPY_IN(263, 28), BAG2_COPY_IN(3843, 29),
            BAG2_COPY_IN(3844, 30), BAG2_COPY_IN(3847, 31),
        },
        .prims06 = {
            {{0, 11, 17, 2}, {468, 469, 464}, {0, 0}},
            {{0, 10, 9, 27}, {467, 466, 77}, {0, 0}},
            {{0, 1, 6, 20}, {463, 465, 470}, {0, 0}},
            {{0, 21, 1, 24}, {416, 463, 416}, {0, 0}},
            {{0, 28, 17, 10}, {74, 469, 467}, {0, 0}},
            {{0, 28, 20, 2}, {74, 470, 464}, {0, 0}},
            {{0, 10, 25, 28}, {467, 69, 74}, {0, 0}},
            {{0, 21, 6, 1}, {416, 465, 463}, {0, 0}},
            {{0, 1, 26, 22}, {463, 71, 68}, {0, 0}},
            {{0, 27, 25, 10}, {77, 69, 467}, {0, 0}},
            {{0, 28, 26, 1}, {74, 71, 463}, {0, 0}},
            {{0, 2, 17, 28}, {464, 469, 74}, {0, 0}},
            {{0, 22, 24, 1}, {68, 416, 463}, {0, 0}},
            {{0, 1, 20, 28}, {463, 470, 74}, {0, 0}},
        },
        .prims08 = {
            {{0, 14, 3, 7}, {437, 427, 430}, {456, 445, 449}, {{162, 15}, {198, 9}, {161, 14}}, 0x20, 4},
            {{0, 4, 3, 14}, {428, 427, 437}, {446, 445, 456}, {{196, 46}, {198, 9}, {162, 15}}, 0x20, 4},
            {{0, 12, 0, 4}, {435, 426, 428}, {454, 443, 446}, {{187, 53}, {202, 70}, {196, 46}}, 0x20, 4},
            {{0, 8, 30, 31}, {431, 418, 421}, {450, 414, 415}, {{168, 67}, {155, 61}, {154, 72}}, 0x20, 4},
            {{0, 16, 12, 8}, {439, 435, 431}, {458, 454, 450}, {{189, 67}, {187, 53}, {168, 67}}, 0x20, 4},
            {{0, 0, 12, 16}, {426, 435, 439}, {443, 454, 458}, {{202, 70}, {187, 53}, {189, 67}}, 0x20, 4},
            {{0, 9, 10, 13}, {432, 433, 436}, {451, 452, 455}, {{172, 96}, {193, 99}, {185, 84}}, 0x20, 4},
            {{0, 17, 11, 18}, {440, 434, 441}, {459, 453, 460}, {{202, 82}, {212, 48}, {212, 71}}, 0x20, 4},
            {{0, 8, 19, 30}, {431, 442, 418}, {450, 461, 414}, {{168, 67}, {171, 36}, {155, 60}}, 0x20, 4},
            {{0, 4, 14, 19}, {428, 437, 442}, {446, 456, 461}, {{196, 46}, {162, 15}, {171, 36}}, 0x20, 4},
            {{0, 27, 9, 23}, {77, 432, 78}, {80, 451, 81}, {{175, 101}, {172, 82}, {154, 91}}, 0x20, 4},
            {{0, 8, 13, 16}, {431, 436, 439}, {450, 455, 458}, {{168, 67}, {183, 76}, {189, 67}}, 0x20, 4},
            {{0, 14, 29, 30}, {437, 417, 418}, {456, 413, 414}, {{162, 15}, {155, 12}, {155, 61}}, 0x20, 4},
            {{0, 13, 15, 0}, {436, 438, 426}, {455, 457, 443}, {{185, 84}, {205, 87}, {206, 68}}, 0x20, 4},
            {{0, 0, 16, 13}, {426, 439, 436}, {443, 458, 455}, {{202, 70}, {189, 67}, {183, 76}}, 0x20, 4},
            {{0, 12, 4, 19}, {435, 428, 442}, {454, 446, 461}, {{187, 53}, {196, 46}, {171, 36}}, 0x20, 4},
            {{0, 13, 10, 15}, {436, 433, 438}, {455, 452, 457}, {{185, 84}, {193, 99}, {205, 87}}, 0x20, 4},
            {{0, 4, 11, 5}, {428, 434, 429}, {446, 453, 447}, {{196, 46}, {207, 46}, {204, 36}}, 0x20, 4},
            {{0, 11, 4, 0}, {434, 428, 426}, {453, 446, 443}, {{207, 46}, {196, 46}, {202, 70}}, 0x20, 4},
            {{0, 7, 29, 14}, {430, 417, 437}, {449, 413, 456}, {{161, 14}, {155, 12}, {162, 15}}, 0x20, 4},
            {{0, 8, 9, 13}, {431, 432, 436}, {450, 451, 455}, {{168, 67}, {172, 82}, {183, 76}}, 0x20, 4},
            {{0, 5, 3, 4}, {429, 427, 428}, {447, 445, 446}, {{204, 36}, {198, 9}, {196, 46}}, 0x20, 4},
            {{0, 0, 18, 11}, {426, 441, 434}, {443, 460, 453}, {{200, 68}, {212, 71}, {209, 49}}, 0x20, 4},
            {{0, 15, 18, 0}, {438, 441, 426}, {457, 460, 443}, {{205, 87}, {212, 71}, {206, 68}}, 0x20, 4},
            {{0, 19, 14, 30}, {442, 437, 418}, {461, 456, 414}, {{171, 36}, {162, 15}, {155, 60}}, 0x20, 4},
            {{0, 9, 31, 23}, {432, 421, 78}, {451, 415, 81}, {{172, 82}, {154, 72}, {154, 91}}, 0x20, 4},
            {{0, 31, 9, 8}, {421, 432, 431}, {415, 451, 450}, {{154, 72}, {172, 82}, {168, 67}}, 0x20, 4},
            {{0, 19, 8, 12}, {442, 431, 435}, {461, 450, 454}, {{171, 36}, {168, 67}, {187, 53}}, 0x20, 4},
        },
        .prims09 = {
            {{15, 10, 17, 18}, {441, 440, 433, 438}, {460, 459, 452, 457}, {{212, 71}, {202, 82}, {193, 99}, {205, 87}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 2989, -517}, 0},
    },
    /* node 17: type 1, parent 15, next sibling 18, first child 20, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 472, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 11,
            .prim_count = {[6] = 14, [8] = 28, [9] = 1},
            .bbox = {
                {0, -3699, -2654, 0}, {3835, 2840, 3880, 0}, {0, -3699, 3880, 0},
                {0, -3699, -2654, 0}, {3835, -3699, 3880, 0}, {0, 2840, 3880, 0},
            },
        },
        .vertices = {
            {3055, -727, 3413, 0}, {1473, 385, -2654, 0}, {3835, 161, -659, 0},
            {2490, 2608, 342, 0}, {2747, 672, 1871, 0}, {3353, 935, 1404, 0},
            {2296, 2421, -1532, 0}, {427, 2317, 933, 0}, {813, -767, 3742, 0},
            {1069, -2322, 2967, 0}, {2346, -2524, 2286, 0}, {3448, 406, 1159, 0},
            {1969, 123, 3370, 0}, {1871, -1639, 3719, 0}, {530, 2262, 1227, 0},
            {3000, -1802, 2881, 0}, {2093, -742, 3880, 0}, {2873, -1540, 1700, 0},
            {3428, -932, 2400, 0}, {1027, 1045, 2025, 0}, {3146, 562, -1757, 0},
        },
        .group0 = { {{209, 204, 204, 0}, 17}, {
            {3290, 893, 3070, 0}, {726, 3602, 2746, 0}, {1984, 2719, 3117, 0},
            {2444, 1024, 3745, 0}, {-1639, 4074, 1327, 0}, {-1992, 706, 4071, 0},
            {-197, -1926, 4159, 0}, {2158, -3208, 2470, 0}, {4194, 484, 1795, 0},
            {697, 3189, 3223, 0}, {798, -2396, 3829, 0}, {-930, 3324, 3022, 0},
            {3300, -2515, 1957, 0}, {752, 759, 4461, 0}, {4255, -1716, 3, 0}, {4449, -1114, 111, 0},
            {-524, 3188, 3257, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 20}, {
            {3290, 893, 3070, 0}, {4313, -1527, -340, 0}, {726, 3602, 2746, 0},
            {1984, 2719, 3117, 0}, {2444, 1024, 3745, 0}, {1422, 1651, -4037, 0},
            {-1639, 4074, 1327, 0}, {-1992, 706, 4071, 0}, {-197, -1926, 4159, 0},
            {2158, -3208, 2470, 0}, {4194, 484, 1795, 0}, {697, 3189, 3223, 0},
            {798, -2396, 3829, 0}, {-930, 3324, 3022, 0}, {3300, -2515, 1957, 0},
            {752, 759, 4461, 0}, {4255, -1716, 3, 0}, {4449, -1114, 111, 0}, {-524, 3188, 3257, 0},
            {2640, -851, -3654, 0},
        } },
        .group2 = { {{209, 204, 204, 0}, 8}, {
            {640, -395, -4525, 0}, {4313, -1527, -340, 0}, {1422, 1651, -4037, 0},
            {1169, -229, 4430, 0}, {3842, -1796, 1749, 0}, {4361, -1383, -337, 0},
            {4255, -1716, 3, 0}, {2640, -851, -3654, 0},
        } },
        .group3 = { {{255, 170, 139, 0}, 1}, {
            {-1463, 3638, 1185, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 4359), BAG2_COPY_OUT(3, 4355), BAG2_COPY_OUT(5, 4357),
            BAG2_COPY_OUT(11, 4363), BAG2_COPY_OUT(2, 4354), BAG2_COPY_OUT(20, 4372),
            BAG2_COPY_OUT(6, 4358),
        },
        .copy_in = {
            BAG2_COPY_IN(3841, 21), BAG2_COPY_IN(256, 22), BAG2_COPY_IN(260, 23),
            BAG2_COPY_IN(3842, 24), BAG2_COPY_IN(261, 25), BAG2_COPY_IN(262, 26),
            BAG2_COPY_IN(264, 27), BAG2_COPY_IN(265, 28), BAG2_COPY_IN(3845, 29),
            BAG2_COPY_IN(3846, 30), BAG2_COPY_IN(3847, 31),
        },
        .prims06 = {
            {{0, 2, 17, 11}, {510, 515, 514}, {0, 0}},
            {{0, 27, 9, 10}, {79, 512, 513}, {0, 0}},
            {{0, 20, 6, 1}, {516, 511, 509}, {0, 0}},
            {{0, 24, 1, 21}, {416, 509, 416}, {0, 0}},
            {{0, 10, 17, 28}, {513, 515, 76}, {0, 0}},
            {{0, 2, 20, 28}, {510, 516, 76}, {0, 0}},
            {{0, 28, 25, 10}, {76, 72, 513}, {0, 0}},
            {{0, 1, 6, 21}, {509, 511, 416}, {0, 0}},
            {{0, 22, 26, 1}, {68, 73, 509}, {0, 0}},
            {{0, 10, 25, 27}, {513, 72, 79}, {0, 0}},
            {{0, 1, 26, 28}, {509, 73, 76}, {0, 0}},
            {{0, 28, 17, 2}, {76, 515, 510}, {0, 0}},
            {{0, 1, 24, 22}, {509, 416, 68}, {0, 0}},
            {{0, 28, 20, 1}, {76, 516, 509}, {0, 0}},
        },
        .prims08 = {
            {{0, 7, 3, 14}, {476, 473, 483}, {495, 491, 502}, {{161, 14}, {198, 9}, {162, 15}}, 0x20, 4},
            {{0, 14, 3, 4}, {483, 473, 474}, {502, 491, 492}, {{162, 15}, {198, 9}, {196, 46}}, 0x20, 4},
            {{0, 4, 0, 12}, {474, 472, 481}, {492, 489, 500}, {{196, 46}, {202, 70}, {187, 53}}, 0x20, 4},
            {{0, 31, 30, 8}, {421, 420, 477}, {415, 414, 496}, {{154, 72}, {155, 61}, {168, 67}}, 0x20, 4},
            {{0, 8, 12, 16}, {477, 481, 485}, {496, 500, 504}, {{168, 67}, {187, 53}, {189, 67}}, 0x20, 4},
            {{0, 16, 12, 0}, {485, 481, 472}, {504, 500, 489}, {{189, 67}, {187, 53}, {202, 70}}, 0x20, 4},
            {{0, 13, 10, 9}, {482, 479, 478}, {501, 498, 497}, {{185, 84}, {193, 99}, {172, 96}}, 0x20, 4},
            {{0, 18, 11, 17}, {487, 480, 486}, {506, 499, 505}, {{212, 71}, {212, 48}, {202, 82}}, 0x20, 4},
            {{0, 30, 19, 8}, {420, 488, 477}, {414, 507, 496}, {{155, 60}, {171, 36}, {168, 67}}, 0x20, 4},
            {{0, 19, 14, 4}, {488, 483, 474}, {507, 502, 492}, {{171, 36}, {162, 15}, {196, 46}}, 0x20, 4},
            {{0, 23, 9, 27}, {78, 478, 79}, {81, 497, 82}, {{154, 91}, {172, 82}, {175, 101}}, 0x20, 4},
            {{0, 16, 13, 8}, {485, 482, 477}, {504, 501, 496}, {{189, 67}, {183, 76}, {168, 67}}, 0x20, 4},
            {{0, 30, 29, 14}, {420, 419, 483}, {414, 413, 502}, {{155, 61}, {155, 12}, {162, 15}}, 0x20, 4},
            {{0, 0, 15, 13}, {472, 484, 482}, {489, 503, 501}, {{206, 68}, {205, 87}, {185, 84}}, 0x20, 4},
            {{0, 13, 16, 0}, {482, 485, 472}, {501, 504, 489}, {{183, 76}, {189, 67}, {202, 70}}, 0x20, 4},
            {{0, 19, 4, 12}, {488, 474, 481}, {507, 492, 500}, {{171, 36}, {196, 46}, {187, 53}}, 0x20, 4},
            {{0, 15, 10, 13}, {484, 479, 482}, {503, 498, 501}, {{205, 87}, {193, 99}, {185, 84}}, 0x20, 4},
            {{0, 5, 11, 4}, {475, 480, 474}, {493, 499, 492}, {{204, 36}, {207, 46}, {196, 46}}, 0x20, 4},
            {{0, 0, 4, 11}, {472, 474, 480}, {489, 492, 499}, {{202, 70}, {196, 46}, {207, 46}}, 0x20, 4},
            {{0, 14, 29, 7}, {483, 419, 476}, {502, 413, 495}, {{162, 15}, {155, 12}, {161, 14}}, 0x20, 4},
            {{0, 13, 9, 8}, {482, 478, 477}, {501, 497, 496}, {{183, 76}, {172, 82}, {168, 67}}, 0x20, 4},
            {{0, 4, 3, 5}, {474, 473, 475}, {492, 491, 493}, {{196, 46}, {198, 9}, {204, 36}}, 0x20, 4},
            {{0, 11, 18, 0}, {480, 487, 472}, {499, 506, 489}, {{209, 49}, {212, 71}, {200, 68}}, 0x20, 4},
            {{0, 0, 18, 15}, {472, 487, 484}, {489, 506, 503}, {{206, 68}, {212, 71}, {205, 87}}, 0x20, 4},
            {{0, 30, 14, 19}, {420, 483, 488}, {414, 502, 507}, {{155, 60}, {162, 15}, {171, 36}}, 0x20, 4},
            {{0, 23, 31, 9}, {78, 421, 478}, {81, 415, 497}, {{154, 91}, {154, 72}, {172, 82}}, 0x20, 4},
            {{0, 8, 9, 31}, {477, 478, 421}, {496, 497, 415}, {{168, 67}, {172, 82}, {154, 72}}, 0x20, 4},
            {{0, 12, 8, 19}, {481, 477, 488}, {500, 496, 507}, {{187, 53}, {168, 67}, {171, 36}}, 0x20, 4},
        },
        .prims09 = {
            {{15, 18, 17, 10}, {479, 486, 487, 484}, {498, 505, 506, 503}, {{193, 99}, {202, 82}, {212, 71}, {205, 87}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2989, -517}, 0},
    },
    /* node 18: type 1, parent 15, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 518, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 10,
            .prim_count = {[8] = 27, [9] = 1},
            .bbox = {
                {-2490, -132, -1259, 0}, {2490, 2400, 1479, 0}, {-2490, -132, -1259, 0},
                {2490, -132, -1259, 0}, {-2490, -132, 1479, 0}, {-2490, 2400, -1259, 0},
            },
        },
        .vertices = {
            {-1018, 2257, 850, 0}, {-1407, 899, 7, 0}, {-1309, 2401, -46, 0}, {-212, 1639, 1468, 0},
            {212, 1639, 1468, 0}, {1018, 2257, 850, 0}, {1407, 899, 7, 0}, {1014, 761, -747, 0},
            {2381, 506, -152, 0}, {-2381, 506, -152, 0}, {-590, 1828, 1146, 0},
            {590, 1828, 1146, 0}, {1309, 2401, -46, 0}, {0, 1982, -979, 0}, {-1014, 762, -747, 0},
        },
        .group0 = { {{255, 170, 139, 0}, 13}, {
            {-3271, 166, 2460, 0}, {-3160, 2546, 554, 0}, {-3739, 605, -1560, 0},
            {-1468, -277, 3814, 0}, {1468, -277, 3814, 0}, {3271, 166, 2460, 0},
            {3160, 2546, 554, 0}, {2059, 2346, -2652, 0}, {-1166, 395, 3907, 0},
            {1166, 395, 3907, 0}, {3739, 605, -1560, 0}, {0, 1029, -3965, 0},
            {-2059, 2346, -2652, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 13}, {
            {-3663, 186, 2755, 0}, {-3539, 2852, 621, 0}, {-4187, 677, -1748, 0},
            {-1644, -310, 4272, 0}, {1644, -310, 4272, 0}, {3663, 186, 2755, 0},
            {3539, 2852, 621, 0}, {2307, 2627, -2970, 0}, {-1305, 443, 4376, 0},
            {1305, 443, 4376, 0}, {4187, 677, -1748, 0}, {0, 1152, -4440, 0},
            {-2307, 2627, -2970, 0},
        } },
        .group2 = { {{209, 204, 204, 0}, 6}, {
            {-3539, 2852, 621, 0}, {3539, 2852, 621, 0}, {2307, 2627, -2970, 0},
            {1571, 4203, -956, 0}, {-1571, 4203, -956, 0}, {-2307, 2627, -2970, 0},
        } },
        .group3 = { {{153, 153, 153, 0}, 6}, {
            {-3539, 2852, 621, 0}, {3539, 2852, 621, 0}, {2307, 2627, -2970, 0},
            {1571, 4203, -956, 0}, {-1571, 4203, -956, 0}, {-2307, 2627, -2970, 0},
        } },
        .group4 = { {{121, 197, 32, 0}, 3}, {
            {-3739, 605, -1560, 0}, {3739, 605, -1560, 0}, {0, 1029, -3965, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(9, 4617), BAG2_COPY_OUT(8, 4616), BAG2_COPY_OUT(3, 4611),
            BAG2_COPY_OUT(10, 4618), BAG2_COPY_OUT(0, 4608), BAG2_COPY_OUT(2, 4610),
            BAG2_COPY_OUT(13, 4621), BAG2_COPY_OUT(12, 4620), BAG2_COPY_OUT(5, 4613),
            BAG2_COPY_OUT(11, 4619), BAG2_COPY_OUT(4, 4612),
        },
        .copy_in = {
            BAG2_COPY_IN(4359, 15), BAG2_COPY_IN(3840, 16), BAG2_COPY_IN(3841, 17),
            BAG2_COPY_IN(4355, 18), BAG2_COPY_IN(4358, 19), BAG2_COPY_IN(4099, 20),
            BAG2_COPY_IN(4102, 21), BAG2_COPY_IN(4103, 22), BAG2_COPY_IN(3843, 23),
            BAG2_COPY_IN(3845, 24),
        },
        .prims08 = {
            {{0, 5, 12, 6}, {523, 528, 524}, {536, 541, 537}, {{182, 225}, {174, 227}, {180, 252}}, 0x20, 4},
            {{0, 15, 24, 11}, {517, 425, 527}, {495, 413, 540}, {{197, 251}, {197, 254}, {188, 229}}, 0x20, 4},
            {{0, 5, 15, 11}, {523, 517, 527}, {536, 495, 540}, {{182, 225}, {197, 251}, {188, 229}}, 0x20, 4},
            {{0, 13, 17, 7}, {529, 423, 525}, {542, 412, 538}, {{166, 232}, {166, 254}, {173, 254}}, 0x20, 4},
            {{0, 14, 16, 13}, {530, 422, 529}, {543, 411, 542}, {{173, 254}, {166, 254}, {166, 232}}, 0x20, 4},
            {{0, 24, 4, 11}, {425, 522, 527}, {413, 535, 540}, {{197, 254}, {191, 231}, {188, 229}}, 0x20, 4},
            {{0, 5, 6, 15}, {523, 524, 517}, {536, 537, 495}, {{182, 225}, {180, 252}, {197, 251}}, 0x20, 4},
            {{0, 10, 22, 0}, {526, 471, 518}, {539, 449, 531}, {{188, 229}, {197, 251}, {182, 225}}, 0x20, 4},
            {{0, 10, 23, 22}, {526, 424, 471}, {539, 413, 449}, {{188, 229}, {197, 254}, {197, 251}}, 0x20, 4},
            {{0, 10, 3, 23}, {526, 521, 424}, {539, 534, 413}, {{188, 229}, {191, 231}, {197, 254}}, 0x20, 4},
            {{0, 22, 1, 0}, {471, 519, 518}, {449, 532, 531}, {{197, 251}, {180, 252}, {182, 225}}, 0x20, 4},
            {{0, 1, 2, 0}, {519, 520, 518}, {532, 533, 531}, {{180, 252}, {174, 227}, {182, 225}}, 0x20, 4},
            {{0, 16, 17, 13}, {422, 423, 529}, {411, 412, 542}, {{167, 254}, {166, 254}, {166, 232}}, 0x20, 4},
            {{0, 18, 15, 6}, {473, 476, 545}, {491, 495, 551}, {{198, 3}, {161, 6}, {180, 13}}, 0x20, 4},
            {{0, 7, 6, 12}, {525, 524, 528}, {538, 537, 541}, {{173, 254}, {180, 252}, {174, 227}}, 0x20, 4},
            {{0, 7, 12, 13}, {525, 528, 529}, {538, 541, 542}, {{173, 254}, {174, 227}, {166, 232}}, 0x20, 4},
            {{0, 2, 1, 14}, {520, 519, 530}, {533, 532, 543}, {{174, 227}, {180, 252}, {173, 254}}, 0x20, 4},
            {{0, 14, 13, 2}, {530, 529, 520}, {543, 542, 533}, {{173, 254}, {166, 232}, {174, 227}}, 0x20, 4},
            {{0, 8, 18, 6}, {547, 473, 545}, {553, 491, 551}, {{200, 11}, {198, 3}, {180, 13}}, 0x20, 4},
            {{0, 8, 6, 7}, {547, 545, 546}, {553, 551, 552}, {{200, 11}, {180, 13}, {182, 20}}, 0x20, 4},
            {{0, 19, 8, 7}, {511, 547, 546}, {494, 553, 552}, {{211, 14}, {200, 11}, {182, 20}}, 0x20, 4},
            {{0, 20, 1, 22}, {427, 544, 430}, {445, 550, 449}, {{198, 3}, {180, 13}, {161, 6}}, 0x20, 4},
            {{0, 9, 14, 1}, {548, 549, 544}, {554, 555, 550}, {{200, 11}, {182, 20}, {180, 13}}, 0x20, 4},
            {{0, 21, 16, 14}, {465, 416, 549}, {448, 411, 555}, {{211, 14}, {191, 26}, {182, 20}}, 0x20, 4},
            {{0, 1, 20, 9}, {544, 427, 548}, {550, 445, 554}, {{180, 13}, {198, 3}, {200, 11}}, 0x20, 4},
            {{0, 7, 17, 19}, {546, 416, 511}, {552, 412, 494}, {{182, 20}, {191, 26}, {211, 14}}, 0x20, 4},
            {{0, 14, 9, 21}, {549, 548, 465}, {555, 554, 448}, {{182, 20}, {200, 11}, {211, 14}}, 0x20, 4},
        },
        .prims09 = {
            {{24, 23, 3, 4}, {522, 521, 424, 425}, {535, 534, 413, 413}, {{191, 231}, {196, 231}, {197, 254}, {196, 254}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 5205, -1064}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 174, .normal_base = 559, .group_count_a = 10, .group_count_b = 7, .copy_out_count = 0, .copy_in_count = 9,
            .prim_count = {[6] = 222, [7] = 36, [8] = 53, [9] = 4},
            .bbox = {
                {-5000, -2283, -7584, 0}, {5000, 8893, 3627, 0}, {-5000, -2283, -7584, 0},
                {5000, -2283, -7584, 0}, {-5000, -2283, 3627, 0}, {-5000, 8893, -7584, 0},
            },
        },
        .vertices = {
            {-4267, 8052, -711, 0}, {-3577, -1798, -6150, 0}, {-3877, -1628, -4028, 0},
            {-4959, -184, -5311, 0}, {-4270, 411, -4070, 0}, {-4163, 132, -5077, 0},
            {-4087, -361, -7222, 0}, {-4223, 1309, -7584, 0}, {-3908, 2858, -6968, 0},
            {-3406, -829, -4276, 0}, {-3484, 1075, -3111, 0}, {-3913, -67, -3795, 0},
            {-1778, 1745, -6584, 0}, {-985, 1075, -3887, 0}, {-1168, 2025, -4852, 0},
            {-2162, -184, -6931, 0}, {-1827, -1254, -1981, 0}, {-2863, -2283, -4648, 0},
            {-1203, 688, 2211, 0}, {-1643, 814, 202, 0}, {-4681, 7735, -1264, 0},
            {-4422, 6602, -1275, 0}, {-1352, -1628, -5001, 0}, {-4636, 6499, -2269, 0},
            {-4583, 2167, -4096, 0}, {-4030, 1787, -3459, 0}, {-4970, 1497, -5097, 0},
            {-830, 1874, -2592, 0}, {-3432, 321, -3179, 0}, {-1888, 472, -2598, 0},
            {-2027, 2482, 1948, 0}, {-1327, 543, 156, 0}, {-768, -301, 1246, 0},
            {-1995, 6259, 1015, 0}, {-752, 1547, -2253, 0}, {94, 1038, 3414, 0},
            {4323, 8894, -1233, 0}, {4223, 1309, -7584, 0}, {3908, 2858, -6968, 0},
            {170, 1035, 2892, 0}, {145, -646, 1918, 0}, {4422, 6602, -1275, 0},
            {4710, 8832, -1947, 0}, {4970, 1497, -5097, 0}, {621, 2667, 2980, 0},
            {1715, 891, -998, 0}, {0, 5123, -3634, 0}, {-227, -453, 2288, 0}, {-145, -646, 1918, 0},
            {-3098, 3624, -5424, 0}, {388, 2260, 2923, 0}, {-1939, 2000, -2778, 0},
            {-2277, 3160, -3706, 0}, {-3468, 906, -4442, 0}, {-632, 1632, 2667, 0},
            {-243, 753, 2894, 0}, {-4323, 8894, -1233, 0}, {-2350, -258, -1823, 0},
            {-170, 1035, 2892, 0}, {-482, 1167, 2734, 0}, {-764, 722, 2414, 0},
            {-2019, 1304, 963, 0}, {-2113, 1229, -1192, 0}, {-1321, 179, 474, 0},
            {-2864, 4156, -1799, 0}, {-5001, 8055, -2297, 0}, {-1837, 3618, -2840, 0},
            {-2120, 6028, -2233, 0}, {-4710, 8832, -1947, 0}, {-1550, 6831, 687, 0},
            {-1630, 5498, -2997, 0}, {-621, 2667, 2980, 0}, {1402, 1871, 2516, 0},
            {-830, 6775, -2747, 0}, {-1715, 891, -998, 0}, {632, 1632, 2667, 0},
            {243, 753, 2894, 0}, {205, 48, 2424, 0}, {4267, 8052, -711, 0}, {3577, -1798, -6150, 0},
            {3877, -1628, -4028, 0}, {4959, -184, -5311, 0}, {4270, 411, -4070, 0},
            {4163, 132, -5077, 0}, {4087, -361, -7222, 0}, {3406, -829, -4276, 0},
            {3484, 1075, -3111, 0}, {3913, -67, -3795, 0}, {1778, 1745, -6584, 0},
            {985, 1075, -3887, 0}, {1168, 2025, -4852, 0}, {2162, -184, -6931, 0},
            {147, 1197, 3502, 0}, {1827, -1254, -1981, 0}, {2863, -2283, -4648, 0},
            {2350, -258, -1823, 0}, {482, 1167, 2734, 0}, {764, 722, 2414, 0}, {261, 287, 2730, 0},
            {1203, 688, 2211, 0}, {2019, 1304, 963, 0}, {227, -453, 2288, 0}, {1643, 814, 202, 0},
            {2113, 1229, -1192, 0}, {1321, 179, 474, 0}, {2864, 4156, -1799, 0},
            {4681, 7735, -1264, 0}, {5001, 8055, -2297, 0}, {1837, 3618, -2840, 0},
            {1352, -1628, -5001, 0}, {2120, 6028, -2233, 0}, {4636, 6499, -2269, 0},
            {4583, 2167, -4096, 0}, {4030, 1787, -3459, 0}, {1550, 6831, 687, 0},
            {1630, 5498, -2997, 0}, {3432, 321, -3179, 0}, {1888, 472, -2598, 0},
            {2027, 2482, 1948, 0}, {1327, 543, 156, 0}, {1543, 1447, 2408, 0},
            {-1543, 1447, 2408, 0}, {1995, 6259, 1015, 0}, {0, 3371, -3566, 0}, {0, 883, 2940, 0},
            {0, 692, 2913, 0}, {0, 4565, 3526, 0}, {0, 7514, 229, 0}, {0, 567, 2720, 0},
            {0, 2730, 3627, 0}, {-1402, 1871, 2516, 0}, {0, 7530, -1417, 0}, {768, -301, 1246, 0},
            {-94, 1038, 3414, 0}, {-205, 48, 2424, 0}, {-147, 1197, 3502, 0}, {-261, 287, 2730, 0},
            {830, 1874, -2592, 0}, {752, 1547, -2253, 0}, {3098, 3624, -5424, 0},
            {-388, 2260, 2923, 0}, {830, 6775, -2747, 0}, {-1509, 7179, -1140, 0},
            {1509, 7179, -1140, 0}, {1939, 2000, -2778, 0}, {2277, 3160, -3706, 0},
            {3468, 906, -4442, 0}, {1455, 4057, 3015, 0}, {-1946, 4426, 2482, 0},
            {-2242, 3741, 2218, 0}, {2242, 3741, 2218, 0}, {-2387, 2224, 1294, 0},
            {2387, 2224, 1294, 0}, {-1455, 4057, 3015, 0}, {1946, 4426, 2482, 0},
            {784, 6777, 1661, 0}, {-784, 6777, 1661, 0}, {0, 5766, 2889, 0}, {-1056, 5654, 2642, 0},
            {1056, 5654, 2642, 0}, {-996, 7353, -180, 0}, {996, 7353, -180, 0},
            {-636, 2838, 3404, 0}, {636, 2838, 3404, 0}, {-2619, 4650, 1119, 0},
            {2619, 4650, 1119, 0}, {-2761, 3141, 148, 0}, {2761, 3141, 148, 0}, {0, 6902, 1792, 0},
            {-2926, 4897, -314, 0}, {2926, 4897, -314, 0}, {0, 1773, 3288, 0},
            {-130, 2017, 3131, 0}, {130, 2017, 3131, 0},
        },
        .group0 = { {{121, 197, 32, 0}, 58}, {
            {-1085, -3448, -1927, 0}, {-2458, -3061, 1170, 0}, {-3686, -1374, -1140, 0},
            {-4022, 511, -584, 0}, {-1753, -1832, -3217, 0}, {-1843, 351, -3641, 0},
            {-1897, 2952, -2113, 0}, {-2378, -2841, 1747, 0}, {-1283, 278, 3880, 0},
            {2821, 1243, -2698, 0}, {3899, 277, 1225, 0}, {3481, 2104, -485, 0},
            {1793, -1271, -3456, 0}, {124, -3272, 2461, 0}, {-77, -4088, 237, 0},
            {3427, -1814, -1320, 0}, {-2558, 2977, 1173, 0}, {-1411, 1887, 3350, 0},
            {-3789, 1263, -906, 0}, {-1241, -1685, 3521, 0}, {2442, -300, 3275, 0},
            {-2185, -1746, 2992, 0}, {44, -1971, -3590, 0}, {1843, 351, -3641, 0},
            {1897, 2952, -2113, 0}, {3789, 1263, -906, 0}, {3489, 2123, 304, 0},
            {706, 3982, -652, 0}, {758, 1491, 3739, 0}, {413, 3408, 2234, 0},
            {-2431, 3100, -1120, 0}, {-3693, 842, 1559, 0}, {-3489, 2123, 304, 0},
            {1085, -3448, -1927, 0}, {2458, -3061, 1170, 0}, {3686, -1374, -1140, 0},
            {4022, 511, -584, 0}, {1753, -1832, -3217, 0}, {2378, -2841, 1747, 0},
            {1283, 278, 3880, 0}, {-2821, 1243, -2698, 0}, {-3899, 277, 1225, 0},
            {-3481, 2104, -485, 0}, {-1793, -1271, -3456, 0}, {-124, -3272, 2461, 0},
            {77, -4088, 237, 0}, {3693, 842, 1559, 0}, {-3427, -1814, -1320, 0},
            {2558, 2977, 1173, 0}, {1411, 1887, 3350, 0}, {1241, -1685, 3521, 0},
            {-2442, -300, 3275, 0}, {2185, -1746, 2992, 0}, {-44, -1971, -3590, 0},
            {-706, 3982, -652, 0}, {-758, 1491, 3739, 0}, {-413, 3408, 2234, 0},
            {2431, 3100, -1120, 0},
        } },
        .group1 = { {{255, 170, 139, 0}, 18}, {
            {-3038, -2647, -739, 0}, {-2764, -2779, -1188, 0}, {-2544, -3198, 281, 0},
            {1184, 17, 3921, 0}, {1106, -3925, 390, 0}, {-1106, -3925, 390, 0},
            {-1655, -1539, 3416, 0}, {-1184, 17, 3921, 0}, {-2263, -1082, 3238, 0},
            {-2823, -2705, -1221, 0}, {1655, -1539, 3416, 0}, {2263, -1082, 3238, 0},
            {3038, -2647, -739, 0}, {2823, -2705, -1221, 0}, {2764, -2779, -1188, 0},
            {0, -560, 4058, 0}, {0, -215, 4090, 0}, {2544, -3198, 281, 0},
        } },
        .group2 = { {{255, 170, 139, 0}, 40}, {
            {-2556, -1968, 2525, 0}, {-3038, -2647, -739, 0}, {-3187, -664, 2485, 0},
            {-2544, -3198, 281, 0}, {1777, -3318, 1614, 0}, {2275, -3388, 353, 0},
            {1106, -3925, 390, 0}, {-1625, -2341, 2942, 0}, {-1106, -3925, 390, 0},
            {2578, -1318, 2897, 0}, {-1909, -368, 3605, 0}, {-2275, -3388, 353, 0},
            {-2263, -1082, 3238, 0}, {-2056, -1791, 3056, 0}, {-3430, -2177, 522, 0},
            {-2823, -2705, -1221, 0}, {1943, -580, 3559, 0}, {1909, -368, 3605, 0},
            {1951, -117, 3600, 0}, {2263, -1082, 3238, 0}, {2056, -1791, 3056, 0},
            {2556, -1968, 2525, 0}, {3430, -2177, 522, 0}, {1625, -2341, 2942, 0},
            {3038, -2647, -739, 0}, {2823, -2705, -1221, 0}, {3187, -664, 2485, 0},
            {2647, -963, 2973, 0}, {-2647, -963, 2973, 0}, {0, -4004, 863, 0},
            {-1943, -580, 3559, 0}, {2544, -3198, 281, 0}, {-1777, -3318, 1614, 0},
            {-1951, -117, 3600, 0}, {-2578, -1318, 2897, 0}, {-3731, -1169, 1221, 0},
            {3731, -1169, 1221, 0}, {0, 1613, 3765, 0}, {-3362, -593, 2264, 0},
            {3362, -593, 2264, 0},
        } },
        .group3 = { {{121, 197, 32, 0}, 32}, {
            {-2607, 2157, 2309, 0}, {-1297, 655, 3830, 0}, {258, 2181, 3457, 0},
            {-1552, 57, 3790, 0}, {-2818, 2382, 1778, 0}, {-3848, -1397, 130, 0},
            {-1741, 2572, 2671, 0}, {-2544, -2717, 1709, 0}, {-3111, -2605, 558, 0},
            {-1724, -1428, 3430, 0}, {-3917, 1042, 593, 0}, {-3144, 2625, 11, 0},
            {-2714, 3027, -498, 0}, {1724, -1428, 3430, 0}, {3489, 2123, 304, 0},
            {-3355, -972, 2138, 0}, {-3693, 842, 1559, 0}, {-3489, 2123, 304, 0},
            {2607, 2157, 2309, 0}, {1297, 655, 3830, 0}, {-258, 2181, 3457, 0}, {1552, 57, 3790, 0},
            {2818, 2382, 1778, 0}, {3848, -1397, 130, 0}, {1741, 2572, 2671, 0},
            {3693, 842, 1559, 0}, {2544, -2717, 1709, 0}, {3111, -2605, 558, 0},
            {3917, 1042, 593, 0}, {3144, 2625, 11, 0}, {2714, 3027, -498, 0}, {3355, -972, 2138, 0},
        } },
        .group4 = { {{153, 153, 153, 0}, 14}, {
            {-3141, 473, 3310, 0}, {-4123, 55, 2011, 0}, {-3686, -1300, 2402, 0},
            {-2975, 1762, 3015, 0}, {2026, 2188, 3486, 0}, {3686, -1300, 2402, 0},
            {-2026, 2188, 3486, 0}, {3141, 473, 3310, 0}, {4123, 55, 2011, 0},
            {2975, 1762, 3015, 0}, {-4255, 744, 1546, 0}, {4255, 744, 1546, 0},
            {-4338, -532, 1393, 0}, {4338, -532, 1393, 0},
        } },
        .group5 = { {{255, 170, 139, 0}, 16}, {
            {-3187, -664, 2485, 0}, {2298, -1686, 2942, 0}, {2578, -1318, 2897, 0},
            {-1909, -368, 3605, 0}, {-2298, -1686, 2942, 0}, {1943, -580, 3559, 0},
            {1909, -368, 3605, 0}, {3187, -664, 2485, 0}, {-1943, -580, 3559, 0},
            {-2578, -1318, 2897, 0}, {2155, 231, 3475, 0}, {-3081, 1123, 2454, 0},
            {-3479, -361, 2132, 0}, {3479, -361, 2132, 0}, {-2155, 231, 3475, 0},
            {3081, 1123, 2454, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 16}, {
            {-3187, -664, 2485, 0}, {2298, -1686, 2942, 0}, {2578, -1318, 2897, 0},
            {-1909, -368, 3605, 0}, {-2298, -1686, 2942, 0}, {1943, -580, 3559, 0},
            {1909, -368, 3605, 0}, {3187, -664, 2485, 0}, {-1943, -580, 3559, 0},
            {-2578, -1318, 2897, 0}, {2155, 231, 3475, 0}, {-3081, 1123, 2454, 0},
            {-3479, -361, 2132, 0}, {3479, -361, 2132, 0}, {-2155, 231, 3475, 0},
            {3081, 1123, 2454, 0},
        } },
        .group7 = { {{255, 170, 139, 0}, 16}, {
            {-2556, -1968, 2525, 0}, {-1625, -2341, 2942, 0}, {-1655, -1539, 3416, 0},
            {-2263, -1082, 3238, 0}, {-2007, -1341, 3309, 0}, {1655, -1539, 3416, 0},
            {1184, -2169, 3267, 0}, {2263, -1082, 3238, 0}, {2007, -1341, 3309, 0},
            {1312, -1333, 3644, 0}, {2556, -1968, 2525, 0}, {1625, -2341, 2942, 0},
            {0, -3434, 2233, 0}, {0, -2018, 3564, 0}, {-1184, -2169, 3267, 0},
            {-1312, -1333, 3644, 0},
        } },
        .group8 = { {{127, 127, 127, 0}, 16}, {
            {-2556, -1968, 2525, 0}, {-1625, -2341, 2942, 0}, {-1655, -1539, 3416, 0},
            {-2263, -1082, 3238, 0}, {-2007, -1341, 3309, 0}, {1655, -1539, 3416, 0},
            {1184, -2169, 3267, 0}, {2263, -1082, 3238, 0}, {2007, -1341, 3309, 0},
            {1312, -1333, 3644, 0}, {2556, -1968, 2525, 0}, {1625, -2341, 2942, 0},
            {0, -3434, 2233, 0}, {0, -2018, 3564, 0}, {-1184, -2169, 3267, 0},
            {-1312, -1333, 3644, 0},
        } },
        .group9 = { {{153, 153, 153, 0}, 10}, {
            {0, 1348, 4385, 0}, {0, -629, 4544, 0}, {2414, 259, 3893, 0}, {-2414, 259, 3893, 0},
            {0, 2689, 3716, 0}, {-2154, 2215, 3391, 0}, {2154, 2215, 3391, 0},
            {-1638, -588, 4244, 0}, {1638, -588, 4244, 0}, {0, -1530, 4325, 0},
        } },
        .group10 = { {{215, 211, 226, 1}, 63}, {
            {-3949, -3441, -960, 0}, {-1399, -3058, -4129, 0}, {-3594, -3613, -1545, 0},
            {-3453, 2045, 3500, 0}, {57, -2562, -4667, 0}, {2987, -2192, 3824, 0},
            {2732, -4208, -1785, 0}, {0, 1248, -5176, 0}, {3351, -1714, 3766, 0},
            {-4459, -2830, 678, 0}, {-4289, -2844, -1368, 0}, {-4570, -1148, -2480, 0},
            {-3067, -1215, -4179, 0}, {-1121, 1756, -4900, 0}, {-2213, 4180, 2445, 0},
            {-2984, 1086, -4274, 0}, {-2987, -2192, 3824, 0}, {-1599, 3617, -3566, 0},
            {-2732, -4208, -1785, 0}, {4459, -2830, 678, 0}, {3949, -3441, -960, 0},
            {4289, -2844, -1368, 0}, {4570, -1148, -2480, 0}, {3067, -1215, -4179, 0},
            {1121, 1756, -4900, 0}, {2213, 4180, 2445, 0}, {2984, 1086, -4274, 0},
            {3594, -3613, -1545, 0}, {3453, 2045, 3500, 0}, {0, -1513, -5105, 0},
            {0, 5174, 1258, 0}, {0, 5230, -1000, 0}, {1399, -3058, -4129, 0},
            {-57, -2562, -4667, 0}, {-3351, -1714, 3766, 0}, {1599, 3617, -3566, 0},
            {-2270, 4726, -929, 0}, {2270, 4726, -929, 0}, {4485, -2716, 930, 0},
            {-4005, 1460, 3190, 0}, {-4850, -1520, 1587, 0}, {4850, -1520, 1587, 0},
            {-4485, -2716, 930, 0}, {4005, 1460, 3190, 0}, {1971, 4282, 2476, 0},
            {-1971, 4282, 2476, 0}, {0, 3122, 4314, 0}, {-2500, 2572, 3936, 0},
            {2500, 2572, 3936, 0}, {-1705, 4980, 801, 0}, {1705, 4980, 801, 0},
            {-4486, -2801, 623, 0}, {4486, -2801, 623, 0}, {-4938, 863, 1794, 0},
            {4938, 863, 1795, 0}, {-5229, -796, 613, 0}, {5229, -796, 613, 0}, {0, 4427, 2958, 0},
            {-5036, -618, 1617, 0}, {5036, -618, 1617, 0}, {0, -5273, -744, 0},
            {-4370, -770, 2943, 0}, {4370, -770, 2943, 0},
        } },
        .group11 = { {{215, 211, 226, 1}, 16}, {
            {-39, -617, -5289, 0}, {-2771, 4524, -459, 0}, {-2226, 3015, -3783, 0},
            {2771, 4524, -459, 0}, {-4570, -1148, -2480, 0}, {700, 832, -5213, 0},
            {-1121, 1756, -4900, 0}, {2226, 3015, -3783, 0}, {2707, 4493, 919, 0},
            {4570, -1148, -2480, 0}, {-700, 832, -5213, 0}, {1121, 1756, -4900, 0},
            {39, -617, -5289, 0}, {-2707, 4493, 919, 0}, {2819, 4144, -1799, 0},
            {-2819, 4144, -1799, 0},
        } },
        .group12 = { {{214, 211, 225, 1}, 14}, {
            {-3646, 548, 3842, 0}, {-4786, 64, 2334, 0}, {-4278, -1509, 2788, 0},
            {-3453, 2045, 3500, 0}, {2352, 2540, 4046, 0}, {4278, -1509, 2788, 0},
            {-2352, 2540, 4046, 0}, {3646, 548, 3842, 0}, {4786, 64, 2334, 0},
            {3453, 2045, 3500, 0}, {-4938, 863, 1794, 0}, {4938, 863, 1794, 0},
            {-5036, -618, 1617, 0}, {5036, -618, 1617, 0},
        } },
        .group13 = { {{214, 211, 225, 1}, 16}, {
            {-4143, -864, 3231, 0}, {4143, -864, 3231, 0}, {2802, 301, 4518, 0},
            {-4005, 1460, 3191, 0}, {-4523, -470, 2771, 0}, {4523, -470, 2771, 0},
            {-4850, -1520, 1587, 0}, {4850, -1520, 1587, 0}, {-2802, 301, 4518, 0},
            {4005, 1460, 3191, 0}, {-2500, 2572, 3936, 0}, {2500, 2572, 3936, 0},
            {-4938, 863, 1795, 0}, {4938, 863, 1795, 0}, {-5229, -796, 613, 0},
            {5229, -796, 613, 0},
        } },
        .group14 = { {{127, 127, 127, 1}, 16}, {
            {-4143, -864, 3231, 0}, {4143, -864, 3231, 0}, {2802, 301, 4518, 0},
            {-4005, 1460, 3191, 0}, {-4523, -470, 2771, 0}, {4523, -470, 2771, 0},
            {-4850, -1520, 1587, 0}, {4850, -1520, 1587, 0}, {-2802, 301, 4518, 0},
            {4005, 1460, 3191, 0}, {-2500, 2572, 3936, 0}, {2500, 2572, 3936, 0},
            {-4938, 863, 1795, 0}, {4938, 863, 1795, 0}, {-5229, -796, 613, 0},
            {5229, -796, 613, 0},
        } },
        .group15 = { {{214, 211, 225, 1}, 10}, {
            {0, 1565, 5090, 0}, {0, -731, 5274, 0}, {2802, 301, 4518, 0}, {-2802, 301, 4518, 0},
            {0, 3122, 4314, 0}, {-2500, 2572, 3936, 0}, {2500, 2572, 3936, 0},
            {-1902, -682, 4927, 0}, {1902, -682, 4927, 0}, {0, -1776, 5020, 0},
        } },
        .group16 = { {{215, 211, 226, 1}, 22}, {
            {-3646, 548, 3842, 0}, {-4786, 64, 2334, 0}, {-4278, -1509, 2788, 0},
            {-4726, -2104, 1261, 0}, {-3453, 2045, 3500, 0}, {2352, 2540, 4046, 0},
            {4278, -1509, 2788, 0}, {4726, 1174, 2154, 0}, {-2352, 2540, 4046, 0},
            {-4570, -1148, -2480, 0}, {-5092, -80, 1554, 0}, {-4726, 1174, 2154, 0},
            {-2213, 4181, 2445, 0}, {3646, 548, 3842, 0}, {4570, -1148, -2480, 0},
            {4786, 64, 2334, 0}, {5092, -80, 1554, 0}, {4726, -2104, 1261, 0},
            {2213, 4181, 2445, 0}, {3453, 2045, 3500, 0}, {-5036, -618, 1617, 0},
            {5036, -618, 1617, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4608, 174), BAG2_COPY_IN(4613, 175), BAG2_COPY_IN(4611, 176),
            BAG2_COPY_IN(4618, 177), BAG2_COPY_IN(4610, 178), BAG2_COPY_IN(4612, 179),
            BAG2_COPY_IN(4619, 180), BAG2_COPY_IN(4620, 181), BAG2_COPY_IN(4621, 182),
        },
        .prims06 = {
            {{0, 138, 34, 182}, {612, 581, 558}, {0, 0}},
            {{0, 27, 137, 123}, {796, 827, 824}, {0, 0}},
            {{0, 63, 174, 31}, {626, 518, 618}, {0, 0}},
            {{0, 104, 102, 119}, {630, 629, 631}, {0, 0}},
            {{0, 119, 175, 104}, {631, 523, 630}, {0, 0}},
            {{0, 31, 19, 63}, {618, 617, 626}, {0, 0}},
            {{0, 19, 62, 61}, {795, 805, 804}, {0, 0}},
            {{0, 100, 103, 102}, {814, 816, 815}, {0, 0}},
            {{0, 96, 120, 99}, {654, 662, 656}, {0, 0}},
            {{0, 18, 121, 59}, {635, 663, 647}, {0, 0}},
            {{0, 145, 139, 112}, {615, 613, 607}, {0, 0}},
            {{0, 113, 86, 144}, {608, 598, 614}, {0, 0}},
            {{0, 112, 139, 38}, {607, 613, 583}, {0, 0}},
            {{0, 112, 113, 145}, {607, 608, 615}, {0, 0}},
            {{0, 146, 113, 112}, {706, 702, 701}, {0, 0}},
            {{0, 24, 25, 53}, {682, 683, 690}, {0, 0}},
            {{0, 156, 158, 33}, {840, 842, 798}, {0, 0}},
            {{0, 110, 105, 111}, {869, 867, 870}, {0, 0}},
            {{0, 108, 137, 103}, {818, 827, 816}, {0, 0}},
            {{0, 119, 45, 95}, {611, 585, 605}, {0, 0}},
            {{0, 117, 182, 109}, {610, 558, 606}, {0, 0}},
            {{0, 109, 91, 88}, {606, 602, 599}, {0, 0}},
            {{0, 83, 43, 81}, {696, 688, 694}, {0, 0}},
            {{0, 61, 63, 19}, {649, 650, 636}, {0, 0}},
            {{0, 85, 80, 95}, {697, 693, 700}, {0, 0}},
            {{0, 93, 95, 80}, {603, 605, 593}, {0, 0}},
            {{0, 66, 27, 123}, {807, 796, 824}, {0, 0}},
            {{0, 117, 95, 45}, {704, 700, 689}, {0, 0}},
            {{0, 110, 143, 141}, {819, 832, 830}, {0, 0}},
            {{0, 115, 108, 105}, {821, 818, 817}, {0, 0}},
            {{0, 33, 158, 148}, {798, 842, 834}, {0, 0}},
            {{0, 161, 131, 143}, {845, 826, 832}, {0, 0}},
            {{0, 141, 46, 115}, {830, 802, 821}, {0, 0}},
            {{0, 131, 141, 143}, {826, 830, 832}, {0, 0}},
            {{0, 8, 49, 24}, {565, 586, 575}, {0, 0}},
            {{0, 154, 159, 122}, {838, 843, 823}, {0, 0}},
            {{0, 92, 96, 35}, {653, 654, 639}, {0, 0}},
            {{0, 103, 105, 108}, {816, 817, 818}, {0, 0}},
            {{0, 86, 116, 117}, {598, 609, 610}, {0, 0}},
            {{0, 93, 182, 181}, {603, 558, 557}, {0, 0}},
            {{0, 181, 119, 93}, {557, 611, 603}, {0, 0}},
            {{0, 89, 117, 109}, {600, 610, 606}, {0, 0}},
            {{0, 16, 17, 2}, {572, 573, 560}, {0, 0}},
            {{0, 88, 91, 37}, {599, 602, 582}, {0, 0}},
            {{0, 182, 34, 29}, {558, 581, 579}, {0, 0}},
            {{0, 37, 38, 88}, {582, 583, 599}, {0, 0}},
            {{0, 58, 133, 124}, {646, 667, 664}, {0, 0}},
            {{0, 162, 71, 153}, {846, 811, 837}, {0, 0}},
            {{0, 133, 58, 59}, {667, 646, 647}, {0, 0}},
            {{0, 133, 59, 135}, {667, 647, 668}, {0, 0}},
            {{0, 172, 171, 135}, {673, 672, 668}, {0, 0}},
            {{0, 88, 38, 139}, {599, 583, 613}, {0, 0}},
            {{0, 38, 37, 43}, {583, 582, 584}, {0, 0}},
            {{0, 139, 90, 88}, {613, 601, 599}, {0, 0}},
            {{0, 125, 58, 124}, {633, 624, 632}, {0, 0}},
            {{0, 67, 142, 68}, {864, 872, 865}, {0, 0}},
            {{0, 55, 59, 58}, {623, 625, 624}, {0, 0}},
            {{0, 55, 58, 125}, {623, 624, 633}, {0, 0}},
            {{0, 43, 37, 81}, {584, 582, 594}, {0, 0}},
            {{0, 79, 84, 91}, {592, 596, 602}, {0, 0}},
            {{0, 38, 43, 112}, {583, 584, 607}, {0, 0}},
            {{0, 121, 30, 130}, {663, 637, 665}, {0, 0}},
            {{0, 130, 59, 121}, {665, 647, 663}, {0, 0}},
            {{0, 59, 60, 18}, {647, 648, 635}, {0, 0}},
            {{0, 91, 84, 37}, {602, 596, 582}, {0, 0}},
            {{0, 62, 166, 151}, {805, 850, 835}, {0, 0}},
            {{0, 32, 61, 18}, {638, 649, 635}, {0, 0}},
            {{0, 37, 84, 81}, {582, 596, 594}, {0, 0}},
            {{0, 32, 18, 47}, {638, 635, 642}, {0, 0}},
            {{0, 121, 151, 30}, {663, 670, 637}, {0, 0}},
            {{0, 79, 91, 109}, {592, 602, 606}, {0, 0}},
            {{0, 173, 50, 75}, {674, 644, 652}, {0, 0}},
            {{0, 54, 59, 130}, {645, 647, 665}, {0, 0}},
            {{0, 155, 114, 122}, {839, 820, 823}, {0, 0}},
            {{0, 32, 47, 48}, {638, 642, 643}, {0, 0}},
            {{0, 84, 79, 81}, {596, 592, 594}, {0, 0}},
            {{0, 142, 69, 56}, {872, 866, 861}, {0, 0}},
            {{0, 86, 113, 146}, {698, 702, 706}, {0, 0}},
            {{0, 160, 127, 156}, {844, 825, 840}, {0, 0}},
            {{0, 145, 90, 139}, {615, 601, 613}, {0, 0}},
            {{0, 48, 176, 32}, {622, 521, 619}, {0, 0}},
            {{0, 32, 176, 177}, {619, 521, 526}, {0, 0}},
            {{0, 57, 74, 31}, {590, 591, 580}, {0, 0}},
            {{0, 174, 178, 31}, {518, 520, 618}, {0, 0}},
            {{0, 177, 174, 63}, {526, 518, 626}, {0, 0}},
            {{0, 177, 63, 32}, {526, 626, 619}, {0, 0}},
            {{0, 43, 83, 146}, {688, 696, 706}, {0, 0}},
            {{0, 63, 61, 32}, {650, 649, 638}, {0, 0}},
            {{0, 146, 83, 82}, {616, 595, 595}, {0, 0}},
            {{0, 25, 52, 51}, {576, 588, 587}, {0, 0}},
            {{0, 64, 169, 166}, {806, 853, 850}, {0, 0}},
            {{0, 112, 43, 146}, {701, 688, 706}, {0, 0}},
            {{0, 64, 166, 62}, {806, 850, 805}, {0, 0}},
            {{0, 151, 61, 62}, {835, 804, 805}, {0, 0}},
            {{0, 96, 39, 35}, {654, 640, 639}, {0, 0}},
            {{0, 24, 49, 52}, {575, 586, 588}, {0, 0}},
            {{0, 124, 35, 39}, {664, 639, 640}, {0, 0}},
            {{0, 116, 86, 146}, {703, 698, 706}, {0, 0}},
            {{0, 56, 69, 33}, {938, 942, 934}, {0, 0}},
            {{0, 142, 56, 68}, {872, 861, 865}, {0, 0}},
            {{0, 81, 79, 80}, {594, 592, 593}, {0, 0}},
            {{0, 20, 65, 68}, {931, 940, 941}, {0, 0}},
            {{0, 160, 142, 131}, {844, 831, 826}, {0, 0}},
            {{0, 146, 82, 87}, {706, 695, 699}, {0, 0}},
            {{0, 142, 160, 69}, {831, 844, 809}, {0, 0}},
            {{0, 156, 69, 160}, {840, 809, 844}, {0, 0}},
            {{0, 1, 2, 17}, {559, 560, 573}, {0, 0}},
            {{0, 1, 17, 22}, {559, 573, 574}, {0, 0}},
            {{0, 11, 53, 28}, {681, 690, 685}, {0, 0}},
            {{0, 13, 29, 51}, {569, 579, 587}, {0, 0}},
            {{0, 57, 9, 29}, {691, 679, 686}, {0, 0}},
            {{0, 11, 4, 53}, {681, 677, 690}, {0, 0}},
            {{0, 2, 1, 3}, {560, 559, 561}, {0, 0}},
            {{0, 53, 10, 28}, {690, 680, 685}, {0, 0}},
            {{0, 117, 138, 182}, {610, 612, 558}, {0, 0}},
            {{0, 53, 26, 24}, {690, 684, 682}, {0, 0}},
            {{0, 53, 4, 5}, {589, 562, 562}, {0, 0}},
            {{0, 53, 5, 26}, {690, 678, 684}, {0, 0}},
            {{0, 52, 49, 14}, {588, 586, 570}, {0, 0}},
            {{0, 53, 25, 10}, {690, 683, 680}, {0, 0}},
            {{0, 3, 1, 6}, {561, 559, 563}, {0, 0}},
            {{0, 22, 15, 1}, {574, 571, 559}, {0, 0}},
            {{0, 3, 6, 7}, {561, 563, 564}, {0, 0}},
            {{0, 7, 6, 15}, {564, 563, 571}, {0, 0}},
            {{0, 24, 26, 8}, {575, 577, 565}, {0, 0}},
            {{0, 15, 6, 1}, {571, 563, 559}, {0, 0}},
            {{0, 117, 85, 95}, {704, 697, 700}, {0, 0}},
            {{0, 3, 7, 26}, {561, 564, 577}, {0, 0}},
            {{0, 12, 14, 49}, {568, 570, 586}, {0, 0}},
            {{0, 26, 7, 8}, {577, 564, 565}, {0, 0}},
            {{0, 49, 8, 12}, {586, 565, 568}, {0, 0}},
            {{0, 12, 8, 7}, {568, 565, 564}, {0, 0}},
            {{0, 7, 15, 12}, {564, 571, 568}, {0, 0}},
            {{0, 22, 29, 13}, {574, 579, 569}, {0, 0}},
            {{0, 16, 57, 31}, {572, 590, 580}, {0, 0}},
            {{0, 178, 182, 16}, {556, 558, 572}, {0, 0}},
            {{0, 29, 28, 10}, {579, 578, 567}, {0, 0}},
            {{0, 66, 64, 62}, {807, 806, 805}, {0, 0}},
            {{0, 131, 73, 141}, {826, 812, 830}, {0, 0}},
            {{0, 147, 44, 163}, {833, 800, 847}, {0, 0}},
            {{0, 142, 73, 131}, {831, 812, 826}, {0, 0}},
            {{0, 73, 70, 46}, {812, 810, 802}, {0, 0}},
            {{0, 74, 57, 29}, {692, 691, 686}, {0, 0}},
            {{0, 73, 142, 67}, {812, 831, 808}, {0, 0}},
            {{0, 64, 66, 70}, {806, 807, 810}, {0, 0}},
            {{0, 2, 57, 16}, {560, 590, 572}, {0, 0}},
            {{0, 57, 2, 9}, {691, 675, 679}, {0, 0}},
            {{0, 3, 26, 5}, {676, 684, 678}, {0, 0}},
            {{0, 12, 15, 22}, {568, 571, 574}, {0, 0}},
            {{0, 22, 182, 29}, {574, 558, 579}, {0, 0}},
            {{0, 144, 117, 89}, {614, 610, 600}, {0, 0}},
            {{0, 116, 146, 87}, {703, 706, 699}, {0, 0}},
            {{0, 109, 94, 79}, {606, 604, 592}, {0, 0}},
            {{0, 94, 80, 79}, {604, 593, 592}, {0, 0}},
            {{0, 155, 127, 161}, {839, 825, 845}, {0, 0}},
            {{0, 114, 161, 143}, {820, 845, 832}, {0, 0}},
            {{0, 62, 27, 66}, {805, 796, 807}, {0, 0}},
            {{0, 42, 107, 106}, {937, 946, 945}, {0, 0}},
            {{0, 123, 137, 108}, {824, 827, 818}, {0, 0}},
            {{0, 42, 36, 143}, {860, 859, 873}, {0, 0}},
            {{0, 122, 114, 36}, {949, 948, 935}, {0, 0}},
            {{0, 51, 10, 25}, {587, 567, 576}, {0, 0}},
            {{0, 52, 25, 24}, {588, 576, 575}, {0, 0}},
            {{0, 23, 64, 67}, {858, 862, 864}, {0, 0}},
            {{0, 152, 167, 103}, {836, 851, 816}, {0, 0}},
            {{0, 133, 35, 124}, {667, 639, 664}, {0, 0}},
            {{0, 165, 170, 167}, {849, 854, 851}, {0, 0}},
            {{0, 103, 167, 105}, {816, 851, 817}, {0, 0}},
            {{0, 167, 170, 105}, {851, 854, 817}, {0, 0}},
            {{0, 144, 145, 113}, {614, 615, 608}, {0, 0}},
            {{0, 132, 100, 104}, {666, 657, 660}, {0, 0}},
            {{0, 132, 104, 180}, {634, 630, 527}, {0, 0}},
            {{0, 104, 175, 180}, {630, 523, 527}, {0, 0}},
            {{0, 104, 100, 102}, {660, 657, 659}, {0, 0}},
            {{0, 175, 119, 181}, {523, 631, 528}, {0, 0}},
            {{0, 180, 179, 132}, {527, 522, 634}, {0, 0}},
            {{0, 132, 179, 40}, {634, 522, 621}, {0, 0}},
            {{0, 36, 114, 143}, {859, 871, 873}, {0, 0}},
            {{0, 40, 101, 132}, {641, 658, 666}, {0, 0}},
            {{0, 80, 94, 93}, {593, 604, 603}, {0, 0}},
            {{0, 72, 96, 75}, {651, 654, 652}, {0, 0}},
            {{0, 10, 51, 29}, {567, 587, 579}, {0, 0}},
            {{0, 135, 171, 92}, {668, 672, 653}, {0, 0}},
            {{0, 117, 144, 86}, {610, 614, 598}, {0, 0}},
            {{0, 164, 166, 169}, {848, 850, 853}, {0, 0}},
            {{0, 118, 152, 120}, {661, 671, 662}, {0, 0}},
            {{0, 101, 99, 132}, {658, 656, 666}, {0, 0}},
            {{0, 99, 100, 132}, {656, 657, 666}, {0, 0}},
            {{0, 103, 100, 152}, {816, 814, 836}, {0, 0}},
            {{0, 42, 143, 110}, {860, 873, 869}, {0, 0}},
            {{0, 99, 97, 96}, {656, 655, 654}, {0, 0}},
            {{0, 120, 96, 72}, {662, 654, 651}, {0, 0}},
            {{0, 72, 118, 120}, {651, 661, 662}, {0, 0}},
            {{0, 125, 39, 76}, {633, 620, 627}, {0, 0}},
            {{0, 39, 96, 76}, {620, 628, 627}, {0, 0}},
            {{0, 124, 39, 125}, {632, 620, 633}, {0, 0}},
            {{0, 46, 141, 73}, {802, 830, 812}, {0, 0}},
            {{0, 110, 111, 107}, {869, 870, 868}, {0, 0}},
            {{0, 65, 23, 67}, {863, 858, 864}, {0, 0}},
            {{0, 67, 70, 73}, {808, 810, 812}, {0, 0}},
            {{0, 141, 115, 110}, {830, 821, 819}, {0, 0}},
            {{0, 161, 114, 155}, {845, 820, 839}, {0, 0}},
            {{0, 105, 110, 115}, {817, 819, 821}, {0, 0}},
            {{0, 70, 67, 64}, {810, 808, 806}, {0, 0}},
            {{0, 110, 107, 42}, {869, 868, 860}, {0, 0}},
            {{0, 68, 65, 67}, {865, 863, 864}, {0, 0}},
            {{0, 119, 95, 93}, {611, 605, 603}, {0, 0}},
            {{0, 31, 178, 16}, {580, 556, 572}, {0, 0}},
            {{0, 45, 138, 117}, {689, 705, 704}, {0, 0}},
            {{0, 29, 34, 74}, {686, 687, 692}, {0, 0}},
            {{0, 148, 164, 33}, {834, 848, 798}, {0, 0}},
            {{0, 122, 165, 154}, {823, 849, 838}, {0, 0}},
            {{0, 160, 131, 127}, {844, 826, 825}, {0, 0}},
            {{0, 161, 127, 131}, {845, 825, 826}, {0, 0}},
            {{0, 168, 156, 127}, {852, 840, 825}, {0, 0}},
            {{0, 33, 69, 156}, {798, 809, 840}, {0, 0}},
            {{0, 122, 159, 155}, {823, 843, 839}, {0, 0}},
            {{0, 127, 155, 168}, {825, 839, 852}, {0, 0}},
            {{0, 92, 171, 173}, {653, 672, 674}, {0, 0}},
            {{0, 54, 140, 172}, {645, 669, 673}, {0, 0}},
            {{0, 173, 171, 163}, {857, 855, 847}, {0, 0}},
            {{0, 162, 171, 172}, {846, 855, 856}, {0, 0}},
        },
        .prims07 = {
            {{34, 138, 137, 27}, {796, 827, 828, 799}},
            {{83, 81, 80, 85}, {697, 693, 694, 696}},
            {{46, 123, 108, 115}, {821, 818, 824, 802}},
            {{140, 71, 162, 172}, {856, 846, 811, 829}},
            {{121, 18, 61, 151}, {670, 649, 635, 663}},
            {{133, 135, 92, 35}, {639, 653, 668, 667}},
            {{56, 0, 20, 68}, {941, 931, 930, 938}},
            {{74, 62, 19, 31}, {797, 795, 805, 813}},
            {{21, 23, 65, 20}, {931, 940, 933, 932}},
            {{21, 169, 64, 23}, {933, 939, 950, 932}},
            {{34, 27, 62, 74}, {813, 805, 796, 799}},
            {{156, 168, 157, 158}, {842, 841, 852, 840}},
            {{17, 16, 182, 22}, {574, 558, 572, 573}},
            {{14, 12, 22, 13}, {569, 574, 568, 570}},
            {{11, 9, 5, 4}, {562, 562, 566, 566}},
            {{11, 28, 29, 9}, {566, 579, 578, 566}},
            {{13, 51, 52, 14}, {570, 588, 587, 569}},
            {{89, 90, 145, 144}, {614, 615, 601, 600}},
            {{46, 70, 66, 123}, {824, 807, 810, 802}},
            {{87, 85, 117, 116}, {609, 610, 597, 597}},
            {{87, 82, 83, 85}, {597, 595, 595, 597}},
            {{90, 89, 109, 88}, {599, 606, 600, 601}},
            {{94, 109, 182, 93}, {603, 558, 606, 604}},
            {{36, 42, 106, 78}, {943, 945, 937, 935}},
            {{138, 45, 103, 137}, {827, 816, 801, 828}},
            {{41, 111, 105, 170}, {951, 944, 947, 936}},
            {{41, 106, 107, 111}, {947, 946, 945, 936}},
            {{5, 9, 2, 3}, {676, 675, 679, 678}},
            {{45, 119, 102, 103}, {816, 815, 822, 801}},
            {{40, 179, 176, 48}, {622, 521, 522, 621}},
            {{48, 47, 101, 40}, {641, 658, 642, 643}},
            {{120, 152, 100, 99}, {656, 657, 671, 662}},
            {{50, 173, 163, 44}, {800, 847, 857, 803}},
            {{155, 159, 157, 168}, {852, 841, 843, 839}},
            {{54, 172, 135, 59}, {647, 668, 673, 645}},
            {{75, 96, 92, 173}, {674, 653, 654, 652}},
        },
        .prims08 = {
            {{0, 122, 78, 41}, {883, 881, 879}, {716, 714, 712}, {{110, 236}, {120, 192}, {149, 223}}, 0x20, 2},
            {{0, 150, 165, 167}, {893, 901, 903}, {909, 917, 919}, {{32, 22}, {1, 2}, {1, 63}}, 0x20, 0},
            {{0, 54, 130, 71}, {724, 729, 725}, {740, 745, 741}, {{87, 177}, {61, 171}, {86, 145}}, 0x20, 0},
            {{0, 21, 20, 0}, {876, 875, 874}, {709, 708, 707}, {{149, 223}, {137, 195}, {120, 192}}, 0x20, 2},
            {{0, 60, 59, 55}, {757, 756, 755}, {773, 772, 771}, {{12, 218}, {30, 195}, {33, 215}}, 0x20, 0},
            {{0, 60, 55, 128}, {757, 755, 766}, {773, 771, 782}, {{12, 218}, {33, 215}, {41, 225}}, 0x20, 0},
            {{0, 128, 55, 125}, {766, 755, 765}, {782, 771, 781}, {{41, 225}, {33, 215}, {41, 217}}, 0x20, 0},
            {{0, 171, 162, 129}, {929, 927, 921}, {794, 792, 786}, {{106, 82}, {131, 58}, {106, 55}}, 0x20, 4},
            {{0, 136, 134, 60}, {768, 767, 757}, {784, 783, 773}, {{32, 232}, {34, 241}, {12, 218}}, 0x20, 0},
            {{0, 136, 60, 128}, {768, 757, 766}, {784, 773, 782}, {{32, 232}, {12, 218}, {41, 225}}, 0x20, 0},
            {{0, 152, 118, 150}, {895, 889, 893}, {911, 905, 909}, {{20, 81}, {38, 69}, {32, 22}}, 0x20, 0},
            {{0, 158, 153, 148}, {898, 896, 891}, {914, 912, 907}, {{97, 88}, {78, 123}, {56, 94}}, 0x20, 0},
            {{0, 60, 134, 47}, {757, 767, 754}, {773, 783, 770}, {{12, 218}, {34, 241}, {33, 255}}, 0x20, 0},
            {{0, 47, 18, 60}, {754, 753, 757}, {770, 769, 773}, {{33, 255}, {1, 220}, {12, 218}}, 0x20, 0},
            {{0, 149, 151, 166}, {892, 894, 902}, {908, 910, 918}, {{32, 110}, {20, 169}, {1, 151}}, 0x20, 0},
            {{0, 149, 130, 30}, {733, 729, 721}, {749, 745, 737}, {{36, 111}, {61, 171}, {39, 156}}, 0x20, 0},
            {{0, 126, 153, 158}, {920, 923, 925}, {785, 788, 790}, {{106, 34}, {140, 37}, {131, 3}}, 0x20, 4},
            {{0, 71, 140, 54}, {725, 730, 724}, {741, 746, 740}, {{86, 145}, {94, 158}, {87, 177}}, 0x20, 0},
            {{0, 130, 153, 71}, {729, 735, 725}, {745, 751, 741}, {{61, 171}, {63, 105}, {86, 145}}, 0x20, 0},
            {{0, 44, 72, 75}, {722, 726, 727}, {738, 742, 743}, {{86, 57}, {61, 83}, {87, 89}}, 0x20, 0},
            {{0, 78, 106, 41}, {881, 882, 879}, {714, 715, 712}, {{120, 192}, {137, 195}, {149, 223}}, 0x20, 2},
            {{0, 44, 147, 72}, {722, 731, 726}, {738, 747, 742}, {{86, 57}, {63, 18}, {61, 83}}, 0x20, 0},
            {{0, 75, 50, 44}, {727, 723, 722}, {743, 739, 738}, {{87, 89}, {94, 71}, {86, 57}}, 0x20, 0},
            {{0, 159, 154, 147}, {899, 897, 890}, {915, 913, 906}, {{97, 1}, {56, 7}, {78, 36}}, 0x20, 0},
            {{0, 97, 99, 101}, {761, 763, 764}, {777, 779, 780}, {{70, 218}, {81, 220}, {48, 255}}, 0x20, 0},
            {{0, 101, 77, 97}, {764, 759, 761}, {780, 775, 777}, {{48, 255}, {48, 241}, {70, 218}}, 0x20, 0},
            {{0, 149, 30, 151}, {892, 888, 894}, {908, 904, 910}, {{32, 110}, {38, 157}, {20, 169}}, 0x20, 0},
            {{0, 128, 97, 98}, {766, 761, 762}, {782, 777, 778}, {{41, 225}, {70, 218}, {50, 232}}, 0x20, 0},
            {{0, 97, 77, 98}, {761, 759, 762}, {777, 775, 778}, {{70, 218}, {48, 241}, {50, 232}}, 0x20, 0},
            {{0, 128, 98, 136}, {766, 762, 768}, {782, 778, 784}, {{41, 225}, {50, 232}, {32, 232}}, 0x20, 0},
            {{0, 129, 163, 171}, {921, 928, 929}, {786, 793, 794}, {{106, 55}, {131, 58}, {106, 82}}, 0x20, 4},
            {{0, 125, 76, 128}, {765, 758, 766}, {781, 774, 782}, {{41, 217}, {49, 215}, {41, 225}}, 0x20, 0},
            {{0, 128, 76, 97}, {766, 758, 761}, {782, 774, 777}, {{41, 225}, {49, 215}, {70, 218}}, 0x20, 0},
            {{0, 76, 96, 97}, {758, 760, 761}, {774, 776, 777}, {{49, 215}, {51, 195}, {70, 218}}, 0x20, 0},
            {{0, 164, 169, 33}, {884, 886, 877}, {717, 719, 710}, {{113, 254}, {152, 251}, {110, 236}}, 0x20, 2},
            {{0, 122, 170, 165}, {883, 887, 885}, {716, 720, 718}, {{110, 236}, {152, 251}, {113, 254}}, 0x20, 2},
            {{0, 150, 147, 154}, {734, 731, 736}, {750, 747, 752}, {{36, 23}, {63, 18}, {43, 8}}, 0x20, 0},
            {{0, 148, 153, 149}, {732, 735, 733}, {748, 751, 749}, {{43, 96}, {63, 105}, {36, 111}}, 0x20, 0},
            {{0, 149, 153, 130}, {733, 735, 729}, {749, 751, 745}, {{36, 111}, {63, 105}, {61, 171}}, 0x20, 0},
            {{0, 150, 72, 147}, {734, 726, 731}, {750, 742, 747}, {{36, 23}, {61, 83}, {63, 18}}, 0x20, 0},
            {{0, 118, 72, 150}, {728, 726, 734}, {744, 742, 750}, {{39, 69}, {61, 83}, {36, 23}}, 0x20, 0},
            {{0, 164, 148, 149}, {900, 891, 892}, {916, 907, 908}, {{0, 89}, {43, 96}, {34, 117}}, 0x20, 0},
            {{0, 150, 154, 165}, {893, 897, 901}, {909, 913, 917}, {{34, 29}, {43, 8}, {0, 1}}, 0x20, 0},
            {{0, 126, 157, 159}, {920, 924, 926}, {785, 789, 791}, {{106, 34}, {106, 7}, {131, 3}}, 0x20, 4},
            {{0, 158, 157, 126}, {925, 924, 920}, {790, 789, 785}, {{131, 3}, {106, 7}, {106, 34}}, 0x20, 4},
            {{0, 159, 147, 126}, {926, 922, 920}, {791, 787, 785}, {{131, 3}, {140, 37}, {106, 34}}, 0x20, 4},
            {{0, 41, 170, 122}, {879, 887, 883}, {712, 720, 716}, {{149, 223}, {152, 251}, {110, 236}}, 0x20, 2},
            {{0, 33, 169, 21}, {877, 886, 876}, {710, 719, 709}, {{110, 236}, {152, 251}, {149, 223}}, 0x20, 2},
            {{0, 21, 0, 33}, {876, 874, 877}, {709, 707, 710}, {{149, 223}, {120, 192}, {110, 236}}, 0x20, 2},
            {{0, 167, 152, 150}, {903, 895, 893}, {919, 911, 909}, {{1, 63}, {20, 81}, {32, 22}}, 0x20, 0},
            {{0, 166, 164, 149}, {902, 900, 892}, {918, 916, 908}, {{1, 151}, {1, 90}, {32, 110}}, 0x20, 0},
            {{0, 33, 0, 56}, {877, 874, 880}, {710, 707, 713}, {{110, 236}, {120, 192}, {110, 183}}, 0x20, 2},
            {{0, 36, 78, 122}, {878, 881, 883}, {711, 714, 716}, {{110, 183}, {120, 192}, {110, 236}}, 0x20, 2},
        },
        .prims09 = {
            {{163, 129, 126, 147}, {922, 920, 921, 928}, {787, 785, 786, 793}, {{140, 37}, {106, 34}, {106, 55}, {131, 58}}, 0x20, 4, {0, 0}},
            {{162, 153, 126, 129}, {921, 920, 923, 927}, {786, 785, 788, 792}, {{106, 55}, {106, 34}, {140, 37}, {131, 58}}, 0x20, 4, {0, 0}},
            {{77, 101, 47, 134}, {767, 754, 764, 759}, {783, 770, 780, 775}, {{34, 241}, {33, 255}, {48, 255}, {48, 241}}, 0x20, 0, {0, 0}},
            {{134, 136, 98, 77}, {759, 762, 768, 767}, {775, 778, 784, 783}, {{48, 241}, {50, 232}, {32, 232}, {34, 241}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4309, 4096, 4096}, 0, {0, 2038, 861}, 0},
    },
    /* node 20: type 1, parent 17, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 952, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 7,
            .prim_count = {[4] = 44, [5] = 2},
            .bbox = {
                {-1281, -6525, -1024, 0}, {1602, 1329, 2392, 0}, {-1847, -6525, -276, 0},
                {758, -6525, -1508, 0}, {-519, -6525, 2531, 0}, {-1847, 1329, -276, 0},
            },
        },
        .vertices = {
            {-679, -4532, 1180, 0}, {135, -4689, 1639, 0}, {1070, -6526, -88, 0},
            {1121, -425, -744, 0}, {711, -3801, -961, 0}, {622, -5914, -639, 0},
            {-148, -5877, -647, 0}, {1300, 676, 246, 0}, {954, 613, -564, 0}, {-714, -961, 401, 0},
            {1106, -2414, -317, 0}, {-898, -4218, 260, 0}, {1091, -4550, 1231, 0},
            {1329, -4153, 71, 0}, {-596, -6526, -88, 0}, {-250, -3832, -1005, 0},
            {43, -1326, 1714, 0}, {1247, -2517, 1057, 0}, {-127, -1806, -836, 0},
            {1363, -858, 1558, 0}, {1603, -705, 307, 0}, {111, -685, -1025, 0},
            {-195, -381, 1925, 0}, {1200, 601, 1387, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 24}, {
            {-4018, -47, 2214, 0}, {-262, -109, 4579, 0}, {4188, -520, -1799, 0},
            {3005, 136, -3464, 0}, {2481, -22, -3859, 0}, {1760, -734, -4172, 0},
            {-1587, -795, -4230, 0}, {2862, 3569, -341, 0}, {2325, 2589, -2989, 0},
            {-4332, 1488, 258, 0}, {3560, -300, -2878, 0}, {-4546, -95, -607, 0},
            {3681, -195, 2731, 0}, {4520, -129, -772, 0}, {-4222, -602, -1691, 0},
            {-2507, -220, -3835, 0}, {-749, -556, 4492, 0}, {4206, -520, 1756, 0},
            {-1412, -143, -4362, 0}, {2874, -348, 3558, 0}, {4547, 192, -580, 0},
            {32, -47, -4587, 0}, {2690, 1774, 3265, 0}, {3020, 2182, 2677, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 5121), BAG2_COPY_OUT(0, 5120), BAG2_COPY_OUT(14, 5134),
            BAG2_COPY_OUT(6, 5126), BAG2_COPY_OUT(5, 5125), BAG2_COPY_OUT(2, 5122),
            BAG2_COPY_OUT(12, 5132),
        },
        .copy_in = {
            BAG2_COPY_IN(4363, 24), BAG2_COPY_IN(4358, 25), BAG2_COPY_IN(4357, 26),
            BAG2_COPY_IN(4354, 27), BAG2_COPY_IN(4355, 28), BAG2_COPY_IN(4616, 29),
            BAG2_COPY_IN(4372, 30),
        },
        .prims04 = {
            {{0, 4, 18, 15}, {956, 970, 967}, {0, 0}, {{100, 240}, {99, 237}, {99, 241}}, 0x00, 2},
            {{0, 12, 13, 2}, {964, 965, 954}, {0, 0}, {{101, 242}, {101, 241}, {101, 245}}, 0x00, 2},
            {{0, 26, 22, 24}, {493, 974, 499}, {0, 0}, {{99, 235}, {99, 235}, {99, 236}}, 0x00, 2},
            {{0, 12, 1, 16}, {964, 953, 968}, {0, 0}, {{101, 242}, {99, 242}, {99, 236}}, 0x00, 2},
            {{0, 22, 9, 27}, {974, 961, 490}, {0, 0}, {{99, 235}, {98, 236}, {100, 236}}, 0x00, 2},
            {{0, 30, 9, 18}, {508, 961, 970}, {0, 0}, {{99, 236}, {98, 236}, {99, 237}}, 0x00, 2},
            {{0, 8, 3, 20}, {960, 955, 972}, {0, 0}, {{101, 233}, {101, 235}, {102, 235}}, 0x00, 2},
            {{0, 16, 22, 19}, {968, 974, 971}, {0, 0}, {{99, 236}, {99, 235}, {101, 236}}, 0x00, 2},
            {{0, 28, 23, 22}, {491, 975, 974}, {0, 0}, {{98, 232}, {101, 233}, {99, 235}}, 0x00, 2},
            {{0, 22, 23, 19}, {974, 975, 971}, {0, 0}, {{99, 235}, {101, 233}, {101, 236}}, 0x00, 2},
            {{0, 28, 29, 7}, {491, 553, 959}, {0, 0}, {{98, 232}, {97, 232}, {101, 233}}, 0x00, 2},
            {{0, 8, 20, 7}, {960, 972, 959}, {0, 0}, {{101, 233}, {102, 235}, {101, 233}}, 0x00, 2},
            {{0, 14, 11, 0}, {966, 963, 952}, {0, 0}, {{98, 245}, {98, 241}, {98, 242}}, 0x00, 2},
            {{0, 27, 24, 22}, {490, 499, 974}, {0, 0}, {{100, 236}, {99, 236}, {99, 235}}, 0x00, 2},
            {{0, 10, 21, 18}, {962, 973, 970}, {0, 0}, {{101, 238}, {99, 235}, {99, 237}}, 0x00, 2},
            {{0, 22, 16, 9}, {974, 968, 961}, {0, 0}, {{99, 235}, {99, 236}, {98, 236}}, 0x00, 2},
            {{0, 23, 20, 19}, {975, 972, 971}, {0, 0}, {{101, 233}, {102, 235}, {101, 236}}, 0x00, 2},
            {{0, 9, 16, 0}, {961, 968, 952}, {0, 0}, {{98, 236}, {99, 236}, {98, 242}}, 0x00, 2},
            {{0, 10, 4, 13}, {962, 956, 965}, {0, 0}, {{101, 238}, {100, 240}, {101, 241}}, 0x00, 2},
            {{0, 2, 13, 4}, {954, 965, 956}, {0, 0}, {{101, 245}, {101, 241}, {100, 240}}, 0x00, 2},
            {{0, 8, 21, 3}, {960, 973, 955}, {0, 0}, {{101, 233}, {99, 235}, {101, 235}}, 0x00, 2},
            {{0, 30, 27, 9}, {508, 490, 961}, {0, 0}, {{99, 236}, {100, 236}, {98, 236}}, 0x00, 2},
            {{0, 15, 11, 14}, {967, 963, 966}, {0, 0}, {{99, 241}, {98, 241}, {98, 245}}, 0x00, 2},
            {{0, 14, 6, 15}, {966, 958, 967}, {0, 0}, {{98, 245}, {99, 244}, {99, 241}}, 0x00, 2},
            {{0, 20, 3, 10}, {972, 955, 962}, {0, 0}, {{102, 235}, {101, 235}, {101, 238}}, 0x00, 2},
            {{0, 16, 17, 12}, {968, 969, 964}, {0, 0}, {{99, 236}, {101, 238}, {101, 242}}, 0x00, 2},
            {{0, 13, 12, 17}, {965, 964, 969}, {0, 0}, {{101, 241}, {101, 242}, {101, 238}}, 0x00, 2},
            {{0, 21, 10, 3}, {973, 962, 955}, {0, 0}, {{99, 235}, {101, 238}, {101, 235}}, 0x00, 2},
            {{0, 25, 30, 21}, {494, 508, 973}, {0, 0}, {{97, 232}, {99, 236}, {99, 235}}, 0x00, 2},
            {{0, 10, 17, 20}, {962, 969, 972}, {0, 0}, {{101, 238}, {101, 238}, {102, 235}}, 0x00, 2},
            {{0, 13, 17, 10}, {965, 969, 962}, {0, 0}, {{101, 241}, {101, 238}, {101, 238}}, 0x00, 2},
            {{0, 17, 19, 20}, {969, 971, 972}, {0, 0}, {{101, 238}, {101, 236}, {102, 235}}, 0x00, 2},
            {{0, 18, 4, 10}, {970, 956, 962}, {0, 0}, {{99, 237}, {100, 240}, {101, 238}}, 0x00, 2},
            {{0, 0, 11, 9}, {952, 963, 961}, {0, 0}, {{98, 242}, {98, 241}, {98, 236}}, 0x00, 2},
            {{0, 1, 0, 16}, {953, 952, 968}, {0, 0}, {{99, 242}, {98, 242}, {99, 236}}, 0x00, 2},
            {{0, 7, 20, 23}, {959, 972, 975}, {0, 0}, {{101, 233}, {102, 235}, {101, 233}}, 0x00, 2},
            {{0, 29, 25, 8}, {553, 494, 960}, {0, 0}, {{97, 232}, {97, 232}, {101, 233}}, 0x00, 2},
            {{0, 28, 22, 26}, {491, 974, 493}, {0, 0}, {{98, 232}, {99, 235}, {99, 235}}, 0x00, 2},
            {{0, 7, 23, 28}, {959, 975, 491}, {0, 0}, {{101, 233}, {101, 233}, {98, 232}}, 0x00, 2},
            {{0, 21, 8, 25}, {973, 960, 494}, {0, 0}, {{99, 235}, {101, 233}, {97, 232}}, 0x00, 2},
            {{0, 8, 7, 29}, {960, 959, 553}, {0, 0}, {{101, 233}, {101, 233}, {97, 232}}, 0x00, 2},
            {{0, 19, 17, 16}, {971, 969, 968}, {0, 0}, {{101, 236}, {101, 238}, {99, 236}}, 0x00, 2},
            {{0, 4, 5, 2}, {956, 957, 954}, {0, 0}, {{100, 240}, {100, 244}, {101, 245}}, 0x00, 2},
            {{0, 18, 21, 30}, {970, 973, 508}, {0, 0}, {{99, 237}, {99, 235}, {99, 236}}, 0x00, 2},
        },
        .prims05 = {
            {{18, 9, 11, 15}, {967, 963, 961, 970}, {{99, 241}, {98, 241}, {98, 236}, {99, 237}}, 0x00, 2, {0, 0}},
            {{6, 5, 4, 15}, {967, 956, 957, 958}, {{99, 241}, {100, 240}, {100, 244}, {99, 244}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3578, 1393, -988}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 976, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 5, .copy_in_count = 7,
            .prim_count = {[4] = 17, [5] = 3, [6] = 7, [7] = 2},
            .bbox = {
                {-981, -6616, -1345, 0}, {1100, 2176, 1316, 0}, {-1473, -6616, -588, 0},
                {739, -6616, -1505, 0}, {-592, -6616, 1536, 0}, {-1473, 2176, -588, 0},
            },
        },
        .vertices = {
            {798, -6617, 194, 0}, {214, -6617, 553, 0}, {-552, -6617, -217, 0},
            {-578, -258, 437, 0}, {25, -571, 788, 0}, {678, -161, 327, 0}, {422, 454, -970, 0},
            {126, -1830, 1060, 0}, {400, -1238, -1345, 0}, {-315, 501, -994, 0},
            {1101, -1627, 331, 0}, {-951, -1318, -805, 0}, {1087, -1401, -664, 0},
            {-982, -1730, 310, 0}, {729, -6617, -778, 0}, {-117, -6617, -844, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 11}, {
            {-3420, 114, 3056, 0}, {685, -288, 4527, 0}, {3784, 80, 2592, 0}, {2384, 615, -3871, 0},
            {-483, 283, 4553, 0}, {689, 182, -4532, 0}, {-1911, 512, -4139, 0},
            {4095, 457, 2016, 0}, {-3775, 94, -2604, 0}, {4134, 368, -1954, 0},
            {-4003, 75, 2240, 0},
        } },
        .group1 = { {{215, 211, 226, 1}, 11}, {
            {4776, -394, 2322, 0}, {-1499, -653, 5067, 0}, {-5274, -719, 158, 0},
            {-561, 328, 5285, 0}, {799, 211, -5260, 0}, {4754, 530, 2340, 0},
            {-4382, 110, -3023, 0}, {4799, 427, -2268, 0}, {-4646, 87, 2601, 0},
            {3773, -417, -3734, 0}, {-2155, -536, -4840, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 5377), BAG2_COPY_OUT(2, 5378), BAG2_COPY_OUT(15, 5391),
            BAG2_COPY_OUT(14, 5390), BAG2_COPY_OUT(0, 5376),
        },
        .copy_in = {
            BAG2_COPY_IN(5120, 16), BAG2_COPY_IN(5121, 17), BAG2_COPY_IN(5132, 18),
            BAG2_COPY_IN(5134, 19), BAG2_COPY_IN(5122, 20), BAG2_COPY_IN(5125, 21),
            BAG2_COPY_IN(5126, 22),
        },
        .prims04 = {
            {{0, 12, 20, 6}, {985, 954, 979}, {0, 0}, {{99, 253}, {99, 241}, {98, 240}}, 0x00, 2},
            {{0, 3, 4, 7}, {976, 977, 980}, {0, 0}, {{101, 243}, {102, 245}, {103, 253}}, 0x00, 2},
            {{0, 4, 17, 18}, {977, 953, 964}, {0, 0}, {{102, 245}, {102, 226}, {101, 225}}, 0x00, 2},
            {{0, 10, 5, 20}, {983, 978, 954}, {0, 0}, {{101, 253}, {101, 243}, {99, 241}}, 0x00, 2},
            {{0, 20, 5, 18}, {954, 978, 964}, {0, 0}, {{99, 241}, {101, 243}, {101, 225}}, 0x00, 2},
            {{0, 21, 6, 20}, {957, 979, 954}, {0, 0}, {{97, 238}, {98, 240}, {99, 241}}, 0x00, 2},
            {{0, 19, 9, 22}, {966, 982, 958}, {0, 0}, {{99, 241}, {98, 240}, {97, 238}}, 0x00, 2},
            {{0, 6, 9, 8}, {979, 982, 981}, {0, 0}, {{98, 240}, {98, 240}, {98, 253}}, 0x00, 2},
            {{0, 7, 13, 3}, {980, 986, 976}, {0, 0}, {{103, 253}, {101, 254}, {101, 243}}, 0x00, 2},
            {{0, 8, 12, 6}, {981, 985, 979}, {0, 0}, {{98, 253}, {99, 253}, {98, 240}}, 0x00, 2},
            {{0, 19, 13, 11}, {966, 986, 984}, {0, 0}, {{99, 241}, {101, 254}, {99, 253}}, 0x00, 2},
            {{0, 13, 19, 3}, {986, 966, 976}, {0, 0}, {{101, 254}, {99, 241}, {101, 243}}, 0x00, 2},
            {{0, 20, 12, 10}, {954, 985, 983}, {0, 0}, {{99, 241}, {99, 253}, {101, 253}}, 0x00, 2},
            {{0, 18, 5, 4}, {964, 978, 977}, {0, 0}, {{101, 225}, {101, 243}, {102, 245}}, 0x00, 2},
            {{0, 16, 3, 19}, {952, 976, 966}, {0, 0}, {{101, 225}, {101, 243}, {99, 241}}, 0x00, 2},
            {{0, 11, 9, 19}, {984, 982, 966}, {0, 0}, {{99, 253}, {98, 240}, {99, 241}}, 0x00, 2},
            {{0, 11, 8, 9}, {984, 981, 982}, {0, 0}, {{99, 253}, {98, 253}, {98, 240}}, 0x00, 2},
        },
        .prims05 = {
            {{9, 6, 21, 22}, {958, 957, 979, 982}, {{97, 238}, {97, 238}, {98, 240}, {98, 240}}, 0x00, 2, {0, 0}},
            {{3, 16, 17, 4}, {977, 953, 952, 976}, {{102, 245}, {102, 226}, {101, 225}, {101, 243}}, 0x00, 2, {0, 0}},
            {{4, 5, 10, 7}, {980, 983, 978, 977}, {{103, 253}, {101, 253}, {101, 243}, {102, 245}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 15, 8, 11}, {997, 991, 993}, {0, 0}},
            {{0, 2, 15, 11}, {989, 997, 993}, {0, 0}},
            {{0, 1, 2, 13}, {988, 989, 995}, {0, 0}},
            {{0, 11, 13, 2}, {993, 995, 989}, {0, 0}},
            {{0, 14, 12, 8}, {996, 994, 991}, {0, 0}},
            {{0, 13, 7, 1}, {995, 990, 988}, {0, 0}},
            {{0, 8, 15, 14}, {991, 997, 996}, {0, 0}},
        },
        .prims07 = {
            {{1, 7, 10, 0}, {987, 992, 990, 988}},
            {{0, 10, 12, 14}, {996, 994, 992, 987}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {195, -6708, 323}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 998, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 33, [7] = 24},
            .bbox = {
                {-1579, -7122, -1463, 0}, {1309, 340, 2155, 0}, {-1579, -7122, 2038, 0},
                {-541, -7122, -1711, 0}, {632, -7122, 2651, 0}, {-1579, 340, 2038, 0},
            },
        },
        .vertices = {
            {-531, -6983, -56, 0}, {-636, -6249, -1212, 0}, {-636, -6485, 1088, 0},
            {189, -7122, -23, 0}, {488, -2682, 121, 0}, {-56, -6665, 998, 0},
            {-56, -6429, -1076, 0}, {1309, -3401, -46, 0}, {958, -3264, -1296, 0},
            {238, -3097, -1463, 0}, {1049, -4740, -46, 0}, {698, -4373, -1329, 0},
            {141, -4087, -1463, 0}, {766, -4633, 1228, 0}, {140, -4347, 1328, 0},
            {557, -6274, -29, 0}, {446, -5814, -1181, 0}, {-134, -5193, -1331, 0},
            {446, -6051, 1119, 0}, {-134, -5870, 1219, 0}, {-267, -1528, -1244, 0},
            {238, -3260, 1295, 0}, {1046, -3264, 1155, 0}, {-1126, -1962, 658, 0},
            {-819, -3382, 2155, 0}, {-1527, -2704, 1913, 0}, {-1177, -2729, 1313, 0},
            {-1198, -4497, 2138, 0}, {-1580, -4509, 2039, 0}, {-1272, -4085, 1646, 0},
            {-337, -2232, 1861, 0}, {-931, -4189, 1758, 0}, {-396, -2808, 1510, 0},
            {-28, -6059, -56, 0}, {-386, -235, -738, 0}, {-631, -267, 16, 0}, {11, -251, 764, 0},
            {653, -242, -648, 0}, {678, -232, 393, 0},
        },
        .group0 = { {{215, 211, 226, 1}, 39}, {
            {-4873, -2146, -75, 0}, {-2697, -2196, -4032, 0}, {-2874, -2317, 3837, 0},
            {2191, -4833, -436, 0}, {-4882, -1763, -1187, 0}, {1494, -3669, 3558, 0},
            {1569, -3211, -3947, 0}, {5320, 150, -170, 0}, {3710, 246, -3812, 0},
            {-3626, -78, -3898, 0}, {5178, -1227, -193, 0}, {3474, -938, -3925, 0},
            {-3644, 249, -3874, 0}, {3552, -862, 3872, 0}, {-3701, 365, 3811, 0},
            {4877, -2126, -230, 0}, {3040, -1666, -4042, 0}, {-3885, 710, -3572, 0},
            {3141, -1811, 3900, 0}, {-3710, 838, 3727, 0}, {-4273, -194, -3171, 0},
            {-2637, -2721, 3741, 0}, {3606, -189, 3913, 0}, {-3946, -1351, -3310, 0},
            {2607, -424, 4624, 0}, {-4443, 1551, 2492, 0}, {-2585, -2867, -3668, 0},
            {2794, -3751, 2546, 0}, {-3939, -3101, -1795, 0}, {-1113, -2283, -4680, 0},
            {1644, 180, 5061, 0}, {2958, -3201, -3059, 0}, {2003, -4933, -68, 0},
            {-4992, 1836, 244, 0}, {-2699, 863, -4508, 0}, {-5309, 186, -370, 0},
            {-1415, 1824, 4798, 0}, {4211, 1003, -3100, 0}, {4324, 850, 2989, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5376, 39), BAG2_COPY_IN(5377, 40), BAG2_COPY_IN(5378, 41),
            BAG2_COPY_IN(5390, 42), BAG2_COPY_IN(5391, 43),
        },
        .prims06 = {
            {{0, 34, 37, 42}, {1032, 1035, 996}, {0, 0}},
            {{0, 4, 21, 14}, {1002, 1019, 1012}, {0, 0}},
            {{0, 26, 4, 23}, {1024, 1002, 1021}, {0, 0}},
            {{0, 25, 36, 30}, {1023, 1034, 1028}, {0, 0}},
            {{0, 20, 34, 35}, {1018, 1032, 1033}, {0, 0}},
            {{0, 34, 43, 41}, {1032, 997, 989}, {0, 0}},
            {{0, 37, 8, 7}, {1035, 1006, 1005}, {0, 0}},
            {{0, 30, 24, 25}, {1028, 1022, 1023}, {0, 0}},
            {{0, 41, 40, 36}, {989, 988, 1034}, {0, 0}},
            {{0, 35, 4, 20}, {1033, 1002, 1018}, {0, 0}},
            {{0, 41, 35, 34}, {989, 1033, 1032}, {0, 0}},
            {{0, 32, 21, 4}, {1030, 1019, 1002}, {0, 0}},
            {{0, 36, 35, 41}, {1034, 1033, 989}, {0, 0}},
            {{0, 38, 36, 40}, {1036, 1034, 988}, {0, 0}},
            {{0, 4, 26, 32}, {1002, 1024, 1030}, {0, 0}},
            {{0, 39, 42, 37}, {987, 996, 1035}, {0, 0}},
            {{0, 30, 36, 38}, {1028, 1034, 1036}, {0, 0}},
            {{0, 30, 38, 22}, {1028, 1036, 1020}, {0, 0}},
            {{0, 37, 34, 20}, {1035, 1032, 1018}, {0, 0}},
            {{0, 4, 12, 9}, {1002, 1010, 1007}, {0, 0}},
            {{0, 38, 7, 22}, {1036, 1005, 1020}, {0, 0}},
            {{0, 21, 32, 30}, {1019, 1030, 1028}, {0, 0}},
            {{0, 4, 35, 23}, {1002, 1033, 1021}, {0, 0}},
            {{0, 7, 38, 37}, {1005, 1036, 1035}, {0, 0}},
            {{0, 32, 24, 30}, {1030, 1022, 1028}, {0, 0}},
            {{0, 35, 36, 25}, {1033, 1034, 1023}, {0, 0}},
            {{0, 4, 9, 20}, {1002, 1007, 1018}, {0, 0}},
            {{0, 22, 21, 30}, {1020, 1019, 1028}, {0, 0}},
            {{0, 23, 25, 26}, {1021, 1023, 1024}, {0, 0}},
            {{0, 25, 23, 35}, {1023, 1021, 1033}, {0, 0}},
            {{0, 40, 39, 38}, {988, 987, 1036}, {0, 0}},
            {{0, 37, 38, 39}, {1035, 1036, 987}, {0, 0}},
            {{0, 42, 43, 34}, {996, 997, 1032}, {0, 0}},
        },
        .prims07 = {
            {{27, 24, 32, 31}, {1029, 1030, 1022, 1025}},
            {{0, 1, 17, 33}, {1031, 1015, 999, 998}},
            {{6, 3, 15, 16}, {1014, 1013, 1001, 1004}},
            {{29, 26, 25, 28}, {1026, 1023, 1024, 1027}},
            {{5, 3, 0, 2}, {1000, 998, 1001, 1003}},
            {{19, 33, 4, 14}, {1012, 1002, 1031, 1017}},
            {{5, 2, 19, 18}, {1016, 1017, 1000, 1003}},
            {{6, 1, 0, 3}, {1001, 998, 999, 1004}},
            {{17, 12, 4, 33}, {1031, 1002, 1010, 1015}},
            {{18, 19, 14, 13}, {1011, 1012, 1017, 1016}},
            {{12, 17, 16, 11}, {1009, 1014, 1015, 1010}},
            {{16, 15, 10, 11}, {1009, 1008, 1013, 1014}},
            {{18, 13, 10, 15}, {1013, 1008, 1011, 1016}},
            {{5, 18, 15, 3}, {1001, 1013, 1016, 1003}},
            {{14, 21, 22, 13}, {1011, 1020, 1019, 1012}},
            {{29, 31, 32, 26}, {1024, 1030, 1029, 1027}},
            {{27, 28, 25, 24}, {1022, 1023, 1026, 1025}},
            {{31, 29, 28, 27}, {1025, 1026, 1027, 1029}},
            {{9, 8, 37, 20}, {1018, 1035, 1006, 1007}},
            {{6, 16, 17, 1}, {999, 1015, 1014, 1004}},
            {{2, 0, 33, 19}, {1017, 1031, 998, 1000}},
            {{12, 11, 8, 9}, {1007, 1006, 1009, 1010}},
            {{8, 11, 10, 7}, {1005, 1008, 1009, 1006}},
            {{7, 10, 13, 22}, {1020, 1011, 1008, 1005}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {104, -6957, -170}, 0},
    },
    /* node 23: type 1, parent 16, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 1037, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 7,
            .prim_count = {[4] = 44, [5] = 2},
            .bbox = {
                {-1281, -6525, -2392, 0}, {1602, 1329, 1024, 0}, {-1847, -6525, 276, 0},
                {-519, -6525, -2531, 0}, {758, -6525, 1508, 0}, {-1847, 1329, 276, 0},
            },
        },
        .vertices = {
            {-679, -4532, -1180, 0}, {135, -4689, -1639, 0}, {1070, -6526, 88, 0},
            {1121, -425, 744, 0}, {711, -3801, 961, 0}, {622, -5914, 639, 0}, {-148, -5877, 647, 0},
            {1300, 676, -246, 0}, {954, 613, 564, 0}, {-714, -961, -401, 0}, {1106, -2414, 317, 0},
            {-898, -4218, -260, 0}, {1091, -4550, -1231, 0}, {1329, -4153, -71, 0},
            {-596, -6526, 88, 0}, {-250, -3832, 1005, 0}, {43, -1326, -1714, 0},
            {1247, -2517, -1057, 0}, {-127, -1806, 836, 0}, {1363, -858, -1558, 0},
            {1603, -705, -307, 0}, {111, -685, 1025, 0}, {-195, -381, -1925, 0},
            {1200, 601, -1387, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 24}, {
            {-4018, -47, -2214, 0}, {-262, -109, -4579, 0}, {4188, -520, 1799, 0},
            {3005, 136, 3464, 0}, {2481, -22, 3859, 0}, {1760, -734, 4172, 0},
            {-1587, -795, 4230, 0}, {2862, 3569, 341, 0}, {2325, 2589, 2989, 0},
            {-4332, 1488, -258, 0}, {3560, -300, 2878, 0}, {-4546, -95, 607, 0},
            {3681, -195, -2731, 0}, {4520, -129, 772, 0}, {-4222, -602, 1691, 0},
            {-2507, -220, 3835, 0}, {-749, -556, -4492, 0}, {4206, -520, -1756, 0},
            {-1412, -143, 4362, 0}, {2874, -348, -3558, 0}, {4547, 192, 580, 0}, {32, -47, 4587, 0},
            {2690, 1774, -3265, 0}, {3020, 2182, -2677, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 5889), BAG2_COPY_OUT(0, 5888), BAG2_COPY_OUT(14, 5902),
            BAG2_COPY_OUT(6, 5894), BAG2_COPY_OUT(5, 5893), BAG2_COPY_OUT(2, 5890),
            BAG2_COPY_OUT(12, 5900),
        },
        .copy_in = {
            BAG2_COPY_IN(4107, 24), BAG2_COPY_IN(4102, 25), BAG2_COPY_IN(4101, 26),
            BAG2_COPY_IN(4098, 27), BAG2_COPY_IN(4099, 28), BAG2_COPY_IN(4617, 29),
            BAG2_COPY_IN(4116, 30),
        },
        .prims04 = {
            {{0, 15, 18, 4}, {1052, 1055, 1041}, {0, 0}, {{99, 241}, {99, 237}, {100, 240}}, 0x00, 2},
            {{0, 2, 13, 12}, {1039, 1050, 1049}, {0, 0}, {{101, 245}, {101, 241}, {101, 242}}, 0x00, 2},
            {{0, 24, 22, 26}, {453, 1059, 447}, {0, 0}, {{99, 236}, {99, 235}, {99, 235}}, 0x00, 2},
            {{0, 16, 1, 12}, {1053, 1038, 1049}, {0, 0}, {{99, 236}, {99, 242}, {101, 242}}, 0x00, 2},
            {{0, 27, 9, 22}, {444, 1046, 1059}, {0, 0}, {{100, 236}, {98, 236}, {99, 235}}, 0x00, 2},
            {{0, 18, 9, 30}, {1055, 1046, 462}, {0, 0}, {{99, 237}, {98, 236}, {99, 236}}, 0x00, 2},
            {{0, 20, 3, 8}, {1057, 1040, 1045}, {0, 0}, {{102, 235}, {101, 235}, {101, 233}}, 0x00, 2},
            {{0, 19, 22, 16}, {1056, 1059, 1053}, {0, 0}, {{101, 236}, {99, 235}, {99, 236}}, 0x00, 2},
            {{0, 22, 23, 28}, {1059, 1060, 445}, {0, 0}, {{99, 235}, {101, 233}, {98, 232}}, 0x00, 2},
            {{0, 19, 23, 22}, {1056, 1060, 1059}, {0, 0}, {{101, 236}, {101, 233}, {99, 235}}, 0x00, 2},
            {{0, 7, 29, 28}, {1044, 554, 445}, {0, 0}, {{101, 233}, {97, 232}, {98, 232}}, 0x00, 2},
            {{0, 7, 20, 8}, {1044, 1057, 1045}, {0, 0}, {{101, 233}, {102, 235}, {101, 233}}, 0x00, 2},
            {{0, 0, 11, 14}, {1037, 1048, 1051}, {0, 0}, {{98, 242}, {98, 241}, {98, 245}}, 0x00, 2},
            {{0, 22, 24, 27}, {1059, 453, 444}, {0, 0}, {{99, 235}, {99, 236}, {100, 236}}, 0x00, 2},
            {{0, 18, 21, 10}, {1055, 1058, 1047}, {0, 0}, {{99, 237}, {99, 235}, {101, 238}}, 0x00, 2},
            {{0, 9, 16, 22}, {1046, 1053, 1059}, {0, 0}, {{98, 236}, {99, 236}, {99, 235}}, 0x00, 2},
            {{0, 19, 20, 23}, {1056, 1057, 1060}, {0, 0}, {{101, 236}, {102, 235}, {101, 233}}, 0x00, 2},
            {{0, 0, 16, 9}, {1037, 1053, 1046}, {0, 0}, {{98, 242}, {99, 236}, {98, 236}}, 0x00, 2},
            {{0, 13, 4, 10}, {1050, 1041, 1047}, {0, 0}, {{101, 241}, {100, 240}, {101, 238}}, 0x00, 2},
            {{0, 4, 13, 2}, {1041, 1050, 1039}, {0, 0}, {{100, 240}, {101, 241}, {101, 245}}, 0x00, 2},
            {{0, 3, 21, 8}, {1040, 1058, 1045}, {0, 0}, {{101, 235}, {99, 235}, {101, 233}}, 0x00, 2},
            {{0, 9, 27, 30}, {1046, 444, 462}, {0, 0}, {{98, 236}, {100, 236}, {99, 236}}, 0x00, 2},
            {{0, 14, 11, 15}, {1051, 1048, 1052}, {0, 0}, {{98, 245}, {98, 241}, {99, 241}}, 0x00, 2},
            {{0, 15, 6, 14}, {1052, 1043, 1051}, {0, 0}, {{99, 241}, {99, 244}, {98, 245}}, 0x00, 2},
            {{0, 10, 3, 20}, {1047, 1040, 1057}, {0, 0}, {{101, 238}, {101, 235}, {102, 235}}, 0x00, 2},
            {{0, 12, 17, 16}, {1049, 1054, 1053}, {0, 0}, {{101, 242}, {101, 238}, {99, 236}}, 0x00, 2},
            {{0, 17, 12, 13}, {1054, 1049, 1050}, {0, 0}, {{101, 238}, {101, 242}, {101, 241}}, 0x00, 2},
            {{0, 3, 10, 21}, {1040, 1047, 1058}, {0, 0}, {{101, 235}, {101, 238}, {99, 235}}, 0x00, 2},
            {{0, 21, 30, 25}, {1058, 462, 448}, {0, 0}, {{99, 235}, {99, 236}, {97, 232}}, 0x00, 2},
            {{0, 20, 17, 10}, {1057, 1054, 1047}, {0, 0}, {{102, 235}, {101, 238}, {101, 238}}, 0x00, 2},
            {{0, 10, 17, 13}, {1047, 1054, 1050}, {0, 0}, {{101, 238}, {101, 238}, {101, 241}}, 0x00, 2},
            {{0, 20, 19, 17}, {1057, 1056, 1054}, {0, 0}, {{102, 235}, {101, 236}, {101, 238}}, 0x00, 2},
            {{0, 10, 4, 18}, {1047, 1041, 1055}, {0, 0}, {{101, 238}, {100, 240}, {99, 237}}, 0x00, 2},
            {{0, 9, 11, 0}, {1046, 1048, 1037}, {0, 0}, {{98, 236}, {98, 241}, {98, 242}}, 0x00, 2},
            {{0, 16, 0, 1}, {1053, 1037, 1038}, {0, 0}, {{99, 236}, {98, 242}, {99, 242}}, 0x00, 2},
            {{0, 23, 20, 7}, {1060, 1057, 1044}, {0, 0}, {{101, 233}, {102, 235}, {101, 233}}, 0x00, 2},
            {{0, 8, 25, 29}, {1045, 448, 554}, {0, 0}, {{101, 233}, {97, 232}, {97, 232}}, 0x00, 2},
            {{0, 26, 22, 28}, {447, 1059, 445}, {0, 0}, {{99, 235}, {99, 235}, {98, 232}}, 0x00, 2},
            {{0, 28, 23, 7}, {445, 1060, 1044}, {0, 0}, {{98, 232}, {101, 233}, {101, 233}}, 0x00, 2},
            {{0, 25, 8, 21}, {448, 1045, 1058}, {0, 0}, {{97, 232}, {101, 233}, {99, 235}}, 0x00, 2},
            {{0, 29, 7, 8}, {554, 1044, 1045}, {0, 0}, {{97, 232}, {101, 233}, {101, 233}}, 0x00, 2},
            {{0, 16, 17, 19}, {1053, 1054, 1056}, {0, 0}, {{99, 236}, {101, 238}, {101, 236}}, 0x00, 2},
            {{0, 2, 5, 4}, {1039, 1042, 1041}, {0, 0}, {{101, 245}, {100, 244}, {100, 240}}, 0x00, 2},
            {{0, 30, 21, 18}, {462, 1058, 1055}, {0, 0}, {{99, 236}, {99, 235}, {99, 237}}, 0x00, 2},
        },
        .prims05 = {
            {{18, 15, 11, 9}, {1046, 1048, 1052, 1055}, {{98, 236}, {98, 241}, {99, 241}, {99, 237}}, 0x00, 2, {0, 0}},
            {{6, 15, 4, 5}, {1042, 1041, 1052, 1043}, {{100, 244}, {100, 240}, {99, 241}, {99, 244}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3578, 1393, 988}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 1061, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 5, .copy_in_count = 7,
            .prim_count = {[4] = 17, [5] = 3, [6] = 7, [7] = 2},
            .bbox = {
                {-981, -6616, -1316, 0}, {1100, 2176, 1345, 0}, {-1473, -6616, 588, 0},
                {-592, -6616, -1536, 0}, {739, -6616, 1505, 0}, {-1473, 2176, 588, 0},
            },
        },
        .vertices = {
            {798, -6617, -194, 0}, {214, -6617, -553, 0}, {-552, -6617, 217, 0},
            {-578, -258, -437, 0}, {25, -571, -788, 0}, {678, -161, -327, 0}, {422, 454, 970, 0},
            {126, -1830, -1060, 0}, {400, -1238, 1345, 0}, {-315, 501, 994, 0},
            {1101, -1627, -331, 0}, {-951, -1318, 805, 0}, {1087, -1401, 664, 0},
            {-982, -1730, -310, 0}, {729, -6617, 778, 0}, {-117, -6617, 844, 0},
        },
        .group0 = { {{153, 153, 153, 0}, 11}, {
            {-3420, 114, -3056, 0}, {685, -288, -4527, 0}, {3784, 80, -2592, 0},
            {2384, 615, 3871, 0}, {-483, 283, -4553, 0}, {689, 182, 4532, 0}, {-1911, 512, 4139, 0},
            {4095, 457, -2016, 0}, {-3775, 94, 2604, 0}, {4134, 368, 1954, 0},
            {-4003, 75, -2240, 0},
        } },
        .group1 = { {{215, 211, 226, 1}, 11}, {
            {4776, -394, -2322, 0}, {-1499, -653, -5067, 0}, {-5274, -719, -158, 0},
            {-561, 328, -5285, 0}, {799, 211, 5260, 0}, {4754, 530, -2340, 0},
            {-4382, 110, 3023, 0}, {4798, 427, 2268, 0}, {-4646, 87, -2601, 0},
            {3773, -417, 3734, 0}, {-2155, -536, 4840, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 6145), BAG2_COPY_OUT(2, 6146), BAG2_COPY_OUT(15, 6159),
            BAG2_COPY_OUT(14, 6158), BAG2_COPY_OUT(0, 6144),
        },
        .copy_in = {
            BAG2_COPY_IN(5888, 16), BAG2_COPY_IN(5889, 17), BAG2_COPY_IN(5900, 18),
            BAG2_COPY_IN(5902, 19), BAG2_COPY_IN(5890, 20), BAG2_COPY_IN(5893, 21),
            BAG2_COPY_IN(5894, 22),
        },
        .prims04 = {
            {{0, 6, 20, 12}, {1064, 1039, 1070}, {0, 0}, {{98, 240}, {99, 241}, {99, 253}}, 0x00, 2},
            {{0, 7, 4, 3}, {1065, 1062, 1061}, {0, 0}, {{103, 253}, {102, 245}, {101, 243}}, 0x00, 2},
            {{0, 18, 17, 4}, {1049, 1038, 1062}, {0, 0}, {{101, 225}, {102, 226}, {102, 245}}, 0x00, 2},
            {{0, 20, 5, 10}, {1039, 1063, 1068}, {0, 0}, {{99, 241}, {101, 243}, {101, 253}}, 0x00, 2},
            {{0, 18, 5, 20}, {1049, 1063, 1039}, {0, 0}, {{101, 225}, {101, 243}, {99, 241}}, 0x00, 2},
            {{0, 20, 6, 21}, {1039, 1064, 1042}, {0, 0}, {{99, 241}, {98, 240}, {97, 238}}, 0x00, 2},
            {{0, 22, 9, 19}, {1043, 1067, 1051}, {0, 0}, {{97, 238}, {98, 240}, {99, 241}}, 0x00, 2},
            {{0, 8, 9, 6}, {1066, 1067, 1064}, {0, 0}, {{98, 253}, {98, 240}, {98, 240}}, 0x00, 2},
            {{0, 3, 13, 7}, {1061, 1071, 1065}, {0, 0}, {{101, 243}, {101, 254}, {103, 253}}, 0x00, 2},
            {{0, 6, 12, 8}, {1064, 1070, 1066}, {0, 0}, {{98, 240}, {99, 253}, {98, 253}}, 0x00, 2},
            {{0, 11, 13, 19}, {1069, 1071, 1051}, {0, 0}, {{99, 253}, {101, 254}, {99, 241}}, 0x00, 2},
            {{0, 3, 19, 13}, {1061, 1051, 1071}, {0, 0}, {{101, 243}, {99, 241}, {101, 254}}, 0x00, 2},
            {{0, 10, 12, 20}, {1068, 1070, 1039}, {0, 0}, {{101, 253}, {99, 253}, {99, 241}}, 0x00, 2},
            {{0, 4, 5, 18}, {1062, 1063, 1049}, {0, 0}, {{102, 245}, {101, 243}, {101, 225}}, 0x00, 2},
            {{0, 19, 3, 16}, {1051, 1061, 1037}, {0, 0}, {{99, 241}, {101, 243}, {101, 225}}, 0x00, 2},
            {{0, 19, 9, 11}, {1051, 1067, 1069}, {0, 0}, {{99, 241}, {98, 240}, {99, 253}}, 0x00, 2},
            {{0, 9, 8, 11}, {1067, 1066, 1069}, {0, 0}, {{98, 240}, {98, 253}, {99, 253}}, 0x00, 2},
        },
        .prims05 = {
            {{9, 22, 21, 6}, {1064, 1042, 1043, 1067}, {{98, 240}, {97, 238}, {97, 238}, {98, 240}}, 0x00, 2, {0, 0}},
            {{3, 4, 17, 16}, {1037, 1038, 1062, 1061}, {{101, 225}, {102, 226}, {102, 245}, {101, 243}}, 0x00, 2, {0, 0}},
            {{4, 7, 10, 5}, {1063, 1068, 1065, 1062}, {{101, 243}, {101, 253}, {103, 253}, {102, 245}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 11, 8, 15}, {1078, 1076, 1082}, {0, 0}},
            {{0, 11, 15, 2}, {1078, 1082, 1074}, {0, 0}},
            {{0, 13, 2, 1}, {1080, 1074, 1073}, {0, 0}},
            {{0, 2, 13, 11}, {1074, 1080, 1078}, {0, 0}},
            {{0, 8, 12, 14}, {1076, 1079, 1081}, {0, 0}},
            {{0, 1, 7, 13}, {1073, 1075, 1080}, {0, 0}},
            {{0, 14, 15, 8}, {1081, 1082, 1076}, {0, 0}},
        },
        .prims07 = {
            {{1, 0, 10, 7}, {1075, 1077, 1072, 1073}},
            {{0, 14, 12, 10}, {1077, 1079, 1081, 1072}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {195, -6708, -323}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child -1, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 1083, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 33, [7] = 24},
            .bbox = {
                {-1579, -7122, -2155, 0}, {1309, 340, 1463, 0}, {-1579, -7122, -2038, 0},
                {632, -7122, -2651, 0}, {-541, -7122, 1711, 0}, {-1579, 340, -2038, 0},
            },
        },
        .vertices = {
            {-531, -6983, 56, 0}, {-636, -6249, 1212, 0}, {-636, -6485, -1088, 0},
            {189, -7122, 23, 0}, {488, -2682, -121, 0}, {-56, -6665, -998, 0},
            {-56, -6429, 1076, 0}, {1309, -3401, 46, 0}, {958, -3264, 1296, 0},
            {238, -3097, 1463, 0}, {1049, -4740, 46, 0}, {698, -4373, 1329, 0},
            {141, -4087, 1463, 0}, {766, -4633, -1228, 0}, {140, -4347, -1328, 0},
            {557, -6274, 29, 0}, {446, -5814, 1181, 0}, {-134, -5193, 1331, 0},
            {446, -6051, -1119, 0}, {-134, -5870, -1219, 0}, {-267, -1528, 1244, 0},
            {238, -3260, -1295, 0}, {1046, -3264, -1155, 0}, {-1126, -1962, -658, 0},
            {-819, -3382, -2155, 0}, {-1527, -2704, -1913, 0}, {-1177, -2729, -1313, 0},
            {-1198, -4497, -2138, 0}, {-1580, -4509, -2039, 0}, {-1272, -4085, -1646, 0},
            {-337, -2232, -1861, 0}, {-931, -4189, -1758, 0}, {-396, -2808, -1510, 0},
            {-28, -6059, 56, 0}, {-386, -235, 738, 0}, {-631, -267, -16, 0}, {11, -251, -764, 0},
            {653, -242, 648, 0}, {678, -232, -393, 0},
        },
        .group0 = { {{215, 211, 226, 1}, 39}, {
            {-4873, -2146, 75, 0}, {-2697, -2196, 4032, 0}, {-2874, -2317, -3837, 0},
            {2191, -4833, 436, 0}, {-4882, -1763, 1187, 0}, {1494, -3669, -3558, 0},
            {1569, -3211, 3947, 0}, {5320, 150, 170, 0}, {3710, 246, 3812, 0},
            {-3626, -78, 3898, 0}, {5178, -1227, 193, 0}, {3474, -938, 3925, 0},
            {-3644, 249, 3874, 0}, {3552, -862, -3872, 0}, {-3701, 365, -3811, 0},
            {4877, -2126, 230, 0}, {3040, -1666, 4042, 0}, {-3885, 710, 3572, 0},
            {3141, -1811, -3900, 0}, {-3710, 838, -3727, 0}, {-4273, -194, 3171, 0},
            {-2637, -2721, -3741, 0}, {3606, -189, -3913, 0}, {-3946, -1351, 3310, 0},
            {2607, -424, -4624, 0}, {-4443, 1551, -2492, 0}, {-2585, -2867, 3668, 0},
            {2794, -3751, -2546, 0}, {-3939, -3101, 1795, 0}, {-1113, -2283, 4680, 0},
            {1644, 180, -5061, 0}, {2958, -3201, 3059, 0}, {2003, -4933, 68, 0},
            {-4992, 1836, -244, 0}, {-2699, 863, 4508, 0}, {-5309, 186, 370, 0},
            {-1415, 1824, -4798, 0}, {4211, 1003, 3100, 0}, {4324, 850, -2989, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(6144, 39), BAG2_COPY_IN(6145, 40), BAG2_COPY_IN(6146, 41),
            BAG2_COPY_IN(6158, 42), BAG2_COPY_IN(6159, 43),
        },
        .prims06 = {
            {{0, 42, 37, 34}, {1081, 1120, 1117}, {0, 0}},
            {{0, 14, 21, 4}, {1097, 1104, 1087}, {0, 0}},
            {{0, 23, 4, 26}, {1106, 1087, 1109}, {0, 0}},
            {{0, 30, 36, 25}, {1113, 1119, 1108}, {0, 0}},
            {{0, 35, 34, 20}, {1118, 1117, 1103}, {0, 0}},
            {{0, 41, 43, 34}, {1074, 1082, 1117}, {0, 0}},
            {{0, 7, 8, 37}, {1090, 1091, 1120}, {0, 0}},
            {{0, 25, 24, 30}, {1108, 1107, 1113}, {0, 0}},
            {{0, 36, 40, 41}, {1119, 1073, 1074}, {0, 0}},
            {{0, 20, 4, 35}, {1103, 1087, 1118}, {0, 0}},
            {{0, 34, 35, 41}, {1117, 1118, 1074}, {0, 0}},
            {{0, 4, 21, 32}, {1087, 1104, 1115}, {0, 0}},
            {{0, 41, 35, 36}, {1074, 1118, 1119}, {0, 0}},
            {{0, 40, 36, 38}, {1073, 1119, 1121}, {0, 0}},
            {{0, 32, 26, 4}, {1115, 1109, 1087}, {0, 0}},
            {{0, 37, 42, 39}, {1120, 1081, 1072}, {0, 0}},
            {{0, 38, 36, 30}, {1121, 1119, 1113}, {0, 0}},
            {{0, 22, 38, 30}, {1105, 1121, 1113}, {0, 0}},
            {{0, 20, 34, 37}, {1103, 1117, 1120}, {0, 0}},
            {{0, 9, 12, 4}, {1092, 1095, 1087}, {0, 0}},
            {{0, 22, 7, 38}, {1105, 1090, 1121}, {0, 0}},
            {{0, 30, 32, 21}, {1113, 1115, 1104}, {0, 0}},
            {{0, 23, 35, 4}, {1106, 1118, 1087}, {0, 0}},
            {{0, 37, 38, 7}, {1120, 1121, 1090}, {0, 0}},
            {{0, 30, 24, 32}, {1113, 1107, 1115}, {0, 0}},
            {{0, 25, 36, 35}, {1108, 1119, 1118}, {0, 0}},
            {{0, 20, 9, 4}, {1103, 1092, 1087}, {0, 0}},
            {{0, 30, 21, 22}, {1113, 1104, 1105}, {0, 0}},
            {{0, 26, 25, 23}, {1109, 1108, 1106}, {0, 0}},
            {{0, 35, 23, 25}, {1118, 1106, 1108}, {0, 0}},
            {{0, 38, 39, 40}, {1121, 1072, 1073}, {0, 0}},
            {{0, 39, 38, 37}, {1072, 1121, 1120}, {0, 0}},
            {{0, 34, 43, 42}, {1117, 1082, 1081}, {0, 0}},
        },
        .prims07 = {
            {{27, 31, 32, 24}, {1107, 1115, 1114, 1110}},
            {{0, 33, 17, 1}, {1084, 1100, 1116, 1083}},
            {{6, 16, 15, 3}, {1086, 1098, 1099, 1089}},
            {{29, 28, 25, 26}, {1109, 1108, 1111, 1112}},
            {{5, 2, 0, 3}, {1086, 1083, 1085, 1088}},
            {{19, 14, 4, 33}, {1116, 1087, 1097, 1102}},
            {{5, 18, 19, 2}, {1085, 1102, 1101, 1088}},
            {{6, 3, 0, 1}, {1084, 1083, 1086, 1089}},
            {{17, 33, 4, 12}, {1095, 1087, 1116, 1100}},
            {{18, 13, 14, 19}, {1102, 1097, 1096, 1101}},
            {{12, 11, 16, 17}, {1100, 1099, 1094, 1095}},
            {{16, 11, 10, 15}, {1098, 1093, 1094, 1099}},
            {{18, 15, 10, 13}, {1096, 1093, 1098, 1101}},
            {{5, 3, 15, 18}, {1101, 1098, 1086, 1088}},
            {{14, 13, 22, 21}, {1104, 1105, 1096, 1097}},
            {{29, 26, 32, 31}, {1114, 1115, 1109, 1112}},
            {{27, 24, 25, 28}, {1111, 1108, 1107, 1110}},
            {{31, 27, 28, 29}, {1112, 1111, 1110, 1114}},
            {{9, 20, 37, 8}, {1091, 1120, 1103, 1092}},
            {{6, 1, 17, 16}, {1099, 1100, 1084, 1089}},
            {{2, 19, 33, 0}, {1083, 1116, 1102, 1085}},
            {{12, 9, 8, 11}, {1094, 1091, 1092, 1095}},
            {{8, 7, 10, 11}, {1094, 1093, 1090, 1091}},
            {{7, 22, 13, 10}, {1093, 1096, 1105, 1090}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {104, -6957, 170}, 0},
    },
    /* node 26: type 1, parent -1, next sibling -1, first child 27, next root 30 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 37, .normal_base = 1122, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 39, [7] = 21},
            .bbox = {
                {-1683, -4923, -1249, 0}, {1074, 384, 1872, 0}, {-1728, -4923, 1673, 0},
                {-1102, -4923, -1474, 0}, {679, -4923, 2152, 0}, {-1728, 384, 1673, 0},
            },
        },
        .vertices = {
            {-811, -3435, 110, 0}, {-789, -3550, -882, 0}, {-666, -3628, 969, 0},
            {-1371, -3747, 146, 0}, {-66, -2885, 571, 0}, {-1132, -3829, 900, 0},
            {-1218, -3752, -796, 0}, {1075, -3468, 167, 0}, {735, -3305, -1082, 0},
            {28, -3087, -1249, 0}, {72, -4923, 141, 0}, {-123, -4671, -1001, 0},
            {-398, -4081, -1169, 0}, {-103, -4651, 1252, 0}, {-344, -4153, 1204, 0},
            {-1262, -4815, 180, 0}, {-1136, -4590, -799, 0}, {-609, -4045, -1113, 0},
            {-998, -4599, 1027, 0}, {-490, -1507, -1100, 0}, {42, -3200, 1204, 0},
            {822, -3312, 1369, 0}, {-1377, -1878, 802, 0}, {-816, -3356, 1822, 0},
            {-1426, -2526, 1734, 0}, {-1104, -2809, 1003, 0}, {-1413, -4433, 1488, 0},
            {-1684, -4279, 1447, 0}, {-1418, -4074, 1061, 0}, {-457, -2214, 1873, 0},
            {-1085, -4224, 1140, 0}, {-409, -2908, 1381, 0}, {-515, -209, -594, 0},
            {-761, -223, 160, 0}, {-120, -253, 909, 0}, {521, -290, -504, 0}, {547, -283, 537, 0},
        },
        .group0 = { {{215, 211, 226, 1}, 39}, {
            {2674, 4605, 38, 0}, {-433, 4110, -3358, 0}, {331, 4234, 3212, 0},
            {-4659, 2529, 503, 0}, {-4894, -1494, -1475, 0}, {-3682, 2016, 3275, 0},
            {-4242, 1913, -2589, 0}, {5265, -783, -126, 0}, {3605, -627, -3868, 0},
            {-3136, 226, -4298, 0}, {2237, -4832, 12, 0}, {1116, -3372, -3967, 0},
            {-3549, 2422, -3144, 0}, {639, -3551, 3916, 0}, {-3934, 3299, 1413, 0},
            {-3743, -3774, 319, 0}, {-2995, -2301, -3753, 0}, {2736, 3033, -3416, 0},
            {-2741, -1616, 4269, 0}, {2957, 4137, 1580, 0}, {-4014, 169, -3495, 0},
            {-2889, -2305, 3833, 0}, {2804, -1082, 4395, 0}, {-4269, -742, -3094, 0},
            {2053, -1545, 4664, 0}, {-4197, 1263, 3024, 0}, {-2809, -2263, -3917, 0},
            {1194, -4296, 2910, 0}, {-4701, -2264, -1064, 0}, {-1733, -1503, -4805, 0},
            {1072, -414, 5199, 0}, {2461, -3489, -3183, 0}, {1948, -4926, 544, 0},
            {-2630, 1055, -4508, 0}, {-5282, 670, -38, 0}, {-1491, 1726, 4812, 0},
            {4267, 758, -3094, 0}, {4333, 636, 3028, 0}, {696, 3570, -3889, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5376, 37), BAG2_COPY_IN(5377, 38), BAG2_COPY_IN(5378, 39),
            BAG2_COPY_IN(5391, 40), BAG2_COPY_IN(5390, 41),
        },
        .prims06 = {
            {{0, 32, 35, 41}, {1155, 1158, 996}, {0, 0}},
            {{0, 4, 20, 14}, {1126, 1143, 1136}, {0, 0}},
            {{0, 25, 4, 22}, {1148, 1126, 1145}, {0, 0}},
            {{0, 24, 34, 29}, {1147, 1157, 1152}, {0, 0}},
            {{0, 0, 1, 17}, {1122, 1123, 1139}, {0, 0}},
            {{0, 19, 32, 33}, {1142, 1155, 1156}, {0, 0}},
            {{0, 32, 40, 39}, {1155, 997, 989}, {0, 0}},
            {{0, 35, 8, 7}, {1158, 1130, 1129}, {0, 0}},
            {{0, 29, 23, 24}, {1152, 1146, 1147}, {0, 0}},
            {{0, 39, 38, 34}, {989, 988, 1157}, {0, 0}},
            {{0, 17, 14, 14}, {1139, 1160, 1141}, {0, 0}},
            {{0, 33, 4, 19}, {1156, 1126, 1142}, {0, 0}},
            {{0, 39, 33, 32}, {989, 1156, 1155}, {0, 0}},
            {{0, 31, 20, 4}, {1154, 1143, 1126}, {0, 0}},
            {{0, 34, 33, 39}, {1157, 1156, 989}, {0, 0}},
            {{0, 36, 34, 38}, {1159, 1157, 988}, {0, 0}},
            {{0, 4, 25, 31}, {1126, 1148, 1154}, {0, 0}},
            {{0, 37, 41, 35}, {987, 996, 1158}, {0, 0}},
            {{0, 29, 34, 36}, {1152, 1157, 1159}, {0, 0}},
            {{0, 29, 36, 21}, {1152, 1159, 1144}, {0, 0}},
            {{0, 35, 32, 19}, {1158, 1155, 1142}, {0, 0}},
            {{0, 4, 12, 9}, {1126, 1134, 1131}, {0, 0}},
            {{0, 36, 7, 21}, {1159, 1129, 1144}, {0, 0}},
            {{0, 20, 31, 29}, {1143, 1154, 1152}, {0, 0}},
            {{0, 4, 33, 22}, {1126, 1156, 1145}, {0, 0}},
            {{0, 7, 36, 35}, {1129, 1159, 1158}, {0, 0}},
            {{0, 31, 23, 29}, {1154, 1146, 1152}, {0, 0}},
            {{0, 33, 34, 24}, {1156, 1157, 1147}, {0, 0}},
            {{0, 2, 0, 14}, {1124, 1122, 1141}, {0, 0}},
            {{0, 4, 9, 19}, {1126, 1131, 1142}, {0, 0}},
            {{0, 21, 20, 29}, {1144, 1143, 1152}, {0, 0}},
            {{0, 22, 24, 25}, {1145, 1147, 1148}, {0, 0}},
            {{0, 24, 22, 33}, {1147, 1145, 1156}, {0, 0}},
            {{0, 12, 4, 14}, {1134, 1126, 1136}, {0, 0}},
            {{0, 0, 17, 14}, {1122, 1139, 1141}, {0, 0}},
            {{0, 13, 18, 14}, {1135, 1140, 1141}, {0, 0}},
            {{0, 38, 37, 36}, {988, 987, 1159}, {0, 0}},
            {{0, 35, 36, 37}, {1158, 1159, 987}, {0, 0}},
            {{0, 41, 40, 32}, {996, 997, 1155}, {0, 0}},
        },
        .prims07 = {
            {{26, 23, 31, 30}, {1153, 1154, 1146, 1149}},
            {{6, 3, 15, 16}, {1138, 1137, 1125, 1128}},
            {{28, 25, 24, 27}, {1150, 1147, 1148, 1151}},
            {{5, 3, 0, 2}, {1124, 1122, 1125, 1127}},
            {{14, 17, 12, 14}, {1136, 1134, 1139, 1160}},
            {{2, 14, 18, 5}, {1127, 1140, 1141, 1124}},
            {{6, 1, 0, 3}, {1125, 1122, 1123, 1128}},
            {{14, 13, 14, 14}, {1160, 1141, 1135, 1136}},
            {{12, 17, 16, 11}, {1133, 1138, 1139, 1134}},
            {{16, 15, 10, 11}, {1133, 1132, 1137, 1138}},
            {{18, 13, 10, 15}, {1137, 1132, 1135, 1140}},
            {{5, 18, 15, 3}, {1125, 1137, 1140, 1127}},
            {{14, 20, 21, 13}, {1135, 1144, 1143, 1136}},
            {{28, 30, 31, 25}, {1148, 1154, 1153, 1151}},
            {{26, 27, 24, 23}, {1146, 1147, 1150, 1149}},
            {{26, 30, 28, 27}, {1150, 1151, 1153, 1149}},
            {{9, 8, 35, 19}, {1142, 1158, 1130, 1131}},
            {{1, 6, 16, 17}, {1139, 1138, 1128, 1123}},
            {{12, 11, 8, 9}, {1131, 1130, 1133, 1134}},
            {{11, 10, 7, 8}, {1130, 1129, 1132, 1133}},
            {{13, 21, 7, 10}, {1132, 1129, 1144, 1135}},
        },
        .transform = {{0, 0, 47}, 0, {4096, 4096, 4096}, 0, {3990, 27141, -244}, 0},
    },
    /* node 27: type 1, parent 26, next sibling -1, first child 28, next root -1 */
    .node27 = {
        .header = {
            .type = 1,
            .vertex_count = 37, .normal_base = 1161, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 39, [7] = 21},
            .bbox = {
                {-1683, -4923, -1872, 0}, {1074, 384, 1249, 0}, {-1728, -4923, -1673, 0},
                {679, -4923, -2152, 0}, {-1102, -4923, 1474, 0}, {-1728, 384, -1673, 0},
            },
        },
        .vertices = {
            {-811, -3435, -110, 0}, {-789, -3550, 882, 0}, {-666, -3628, -969, 0},
            {-1371, -3747, -146, 0}, {-66, -2885, -571, 0}, {-1132, -3829, -900, 0},
            {-1218, -3752, 796, 0}, {1075, -3468, -167, 0}, {735, -3305, 1082, 0},
            {28, -3087, 1249, 0}, {72, -4923, -141, 0}, {-123, -4671, 1001, 0},
            {-398, -4081, 1169, 0}, {-103, -4651, -1252, 0}, {-344, -4153, -1204, 0},
            {-1262, -4815, -180, 0}, {-1136, -4590, 799, 0}, {-609, -4045, 1113, 0},
            {-998, -4599, -1027, 0}, {-490, -1507, 1100, 0}, {42, -3200, -1204, 0},
            {822, -3312, -1369, 0}, {-1377, -1878, -802, 0}, {-816, -3356, -1822, 0},
            {-1426, -2526, -1734, 0}, {-1104, -2809, -1003, 0}, {-1413, -4433, -1488, 0},
            {-1684, -4279, -1447, 0}, {-1418, -4074, -1061, 0}, {-457, -2214, -1873, 0},
            {-1085, -4224, -1140, 0}, {-409, -2908, -1381, 0}, {-515, -209, 594, 0},
            {-761, -223, -160, 0}, {-120, -253, -909, 0}, {521, -290, 504, 0}, {547, -283, -537, 0},
        },
        .group0 = { {{215, 211, 226, 1}, 39}, {
            {2674, 4605, -38, 0}, {-433, 4110, 3358, 0}, {331, 4234, -3212, 0},
            {-4659, 2529, -503, 0}, {-4894, -1494, 1475, 0}, {-3682, 2016, -3275, 0},
            {-4242, 1913, 2589, 0}, {5265, -783, 126, 0}, {3605, -627, 3868, 0},
            {-3136, 226, 4298, 0}, {2237, -4832, -12, 0}, {1116, -3372, 3967, 0},
            {-3549, 2422, 3144, 0}, {639, -3551, -3916, 0}, {-3934, 3299, -1413, 0},
            {-3743, -3774, -319, 0}, {-2995, -2301, 3753, 0}, {2736, 3033, 3416, 0},
            {-2741, -1616, -4269, 0}, {2957, 4137, -1580, 0}, {-4014, 169, 3495, 0},
            {-2889, -2305, -3833, 0}, {2804, -1082, -4395, 0}, {-4269, -742, 3094, 0},
            {2053, -1545, -4664, 0}, {-4197, 1263, -3024, 0}, {-2809, -2263, 3917, 0},
            {1194, -4296, -2910, 0}, {-4701, -2264, 1064, 0}, {-1733, -1503, 4805, 0},
            {1072, -414, -5199, 0}, {2461, -3489, 3183, 0}, {1948, -4926, -544, 0},
            {-2630, 1055, 4508, 0}, {-5282, 670, 38, 0}, {-1491, 1726, -4812, 0},
            {4267, 758, 3094, 0}, {4333, 636, -3028, 0}, {696, 3570, 3889, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(6144, 37), BAG2_COPY_IN(6145, 38), BAG2_COPY_IN(6146, 39),
            BAG2_COPY_IN(6159, 40), BAG2_COPY_IN(6158, 41),
        },
        .prims06 = {
            {{0, 41, 35, 32}, {1081, 1197, 1194}, {0, 0}},
            {{0, 14, 20, 4}, {1175, 1182, 1165}, {0, 0}},
            {{0, 22, 4, 25}, {1184, 1165, 1187}, {0, 0}},
            {{0, 29, 34, 24}, {1191, 1196, 1186}, {0, 0}},
            {{0, 17, 1, 0}, {1178, 1162, 1161}, {0, 0}},
            {{0, 33, 32, 19}, {1195, 1194, 1181}, {0, 0}},
            {{0, 39, 40, 32}, {1074, 1082, 1194}, {0, 0}},
            {{0, 7, 8, 35}, {1168, 1169, 1197}, {0, 0}},
            {{0, 24, 23, 29}, {1186, 1185, 1191}, {0, 0}},
            {{0, 34, 38, 39}, {1196, 1073, 1074}, {0, 0}},
            {{0, 14, 12, 17}, {1180, 1173, 1178}, {0, 0}},
            {{0, 19, 4, 33}, {1181, 1165, 1195}, {0, 0}},
            {{0, 32, 33, 39}, {1194, 1195, 1074}, {0, 0}},
            {{0, 4, 20, 31}, {1165, 1182, 1193}, {0, 0}},
            {{0, 39, 33, 34}, {1074, 1195, 1196}, {0, 0}},
            {{0, 38, 34, 36}, {1073, 1196, 1198}, {0, 0}},
            {{0, 31, 25, 4}, {1193, 1187, 1165}, {0, 0}},
            {{0, 35, 41, 37}, {1197, 1081, 1072}, {0, 0}},
            {{0, 36, 34, 29}, {1198, 1196, 1191}, {0, 0}},
            {{0, 21, 36, 29}, {1183, 1198, 1191}, {0, 0}},
            {{0, 19, 32, 35}, {1181, 1194, 1197}, {0, 0}},
            {{0, 9, 12, 4}, {1170, 1173, 1165}, {0, 0}},
            {{0, 21, 7, 36}, {1183, 1168, 1198}, {0, 0}},
            {{0, 29, 31, 20}, {1191, 1193, 1182}, {0, 0}},
            {{0, 22, 33, 4}, {1184, 1195, 1165}, {0, 0}},
            {{0, 35, 36, 7}, {1197, 1198, 1168}, {0, 0}},
            {{0, 29, 23, 31}, {1191, 1185, 1193}, {0, 0}},
            {{0, 24, 34, 33}, {1186, 1196, 1195}, {0, 0}},
            {{0, 14, 0, 2}, {1180, 1161, 1163}, {0, 0}},
            {{0, 19, 9, 4}, {1181, 1170, 1165}, {0, 0}},
            {{0, 29, 20, 21}, {1191, 1182, 1183}, {0, 0}},
            {{0, 25, 24, 22}, {1187, 1186, 1184}, {0, 0}},
            {{0, 33, 22, 24}, {1195, 1184, 1186}, {0, 0}},
            {{0, 14, 4, 12}, {1175, 1165, 1173}, {0, 0}},
            {{0, 14, 17, 0}, {1180, 1178, 1161}, {0, 0}},
            {{0, 14, 18, 13}, {1180, 1179, 1174}, {0, 0}},
            {{0, 36, 37, 38}, {1198, 1072, 1073}, {0, 0}},
            {{0, 37, 36, 35}, {1072, 1198, 1197}, {0, 0}},
            {{0, 32, 40, 41}, {1194, 1082, 1081}, {0, 0}},
        },
        .prims07 = {
            {{26, 30, 31, 23}, {1185, 1193, 1192, 1188}},
            {{6, 16, 15, 3}, {1164, 1176, 1177, 1167}},
            {{28, 27, 24, 25}, {1187, 1186, 1189, 1190}},
            {{5, 2, 0, 3}, {1164, 1161, 1163, 1166}},
            {{14, 12, 14, 14}, {1199, 1180, 1173, 1175}},
            {{2, 5, 18, 14}, {1180, 1179, 1166, 1163}},
            {{6, 3, 0, 1}, {1162, 1161, 1164, 1167}},
            {{14, 14, 14, 13}, {1174, 1180, 1199, 1175}},
            {{12, 11, 16, 17}, {1178, 1177, 1172, 1173}},
            {{16, 11, 10, 15}, {1176, 1171, 1172, 1177}},
            {{18, 15, 10, 13}, {1174, 1171, 1176, 1179}},
            {{5, 3, 15, 18}, {1179, 1176, 1164, 1166}},
            {{14, 13, 21, 20}, {1182, 1183, 1174, 1175}},
            {{28, 25, 31, 30}, {1192, 1193, 1187, 1190}},
            {{26, 23, 24, 27}, {1189, 1186, 1185, 1188}},
            {{26, 27, 28, 30}, {1192, 1190, 1189, 1188}},
            {{9, 19, 35, 8}, {1169, 1197, 1181, 1170}},
            {{1, 17, 16, 6}, {1167, 1177, 1178, 1162}},
            {{12, 9, 8, 11}, {1172, 1169, 1170, 1173}},
            {{11, 8, 7, 10}, {1171, 1168, 1169, 1172}},
            {{13, 10, 7, 21}, {1183, 1168, 1171, 1174}},
        },
        .transform = {{0, -2048, -94}, 0, {4096, 4096, 4096}, 0, {-7959, 574, 0}, 0},
    },
    /* node 28: type 1, parent 27, next sibling -1, first child 29, next root -1 */
    .node28 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 1200, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 43, [7] = 18},
            .bbox = {
                {-1347, -7183, -1999, 0}, {1264, 428, 1549, 0}, {-1562, -7183, 1443, 0},
                {-1039, -7183, -2080, 0}, {936, -7183, 1814, 0}, {-1562, 428, 1443, 0},
            },
        },
        .vertices = {
            {-2, -6982, 115, 0}, {374, -7183, -10, 0}, {1264, -3363, -395, 0},
            {204, -3911, -1760, 0}, {533, -5853, 235, 0}, {-48, -5688, 357, 0},
            {-699, -4127, 950, 0}, {-1241, -2743, 1491, 0}, {-886, -4773, 311, 0},
            {-1270, -4700, 258, 0}, {-1189, -4166, 87, 0}, {-340, -2437, 1549, 0},
            {-864, -4307, 173, 0}, {-460, -2935, 813, 0}, {-431, -134, -670, 0},
            {-676, -263, 73, 0}, {-34, -344, 818, 0}, {608, -152, -582, 0}, {633, -277, 452, 0},
            {-18, -5611, -299, 0}, {565, -5802, -360, 0}, {24, -6962, -431, 0},
            {416, -7167, -490, 0}, {-1336, -3815, -4, 0}, {905, -4020, 9, 0}, {981, -3426, 983, 0},
            {173, -3440, 1122, 0}, {106, -4415, -32, 0}, {-312, -1350, -1339, 0},
            {-492, -3196, -1999, 0}, {-1341, -2532, -52, 0}, {-311, -2281, -1145, 0},
            {-1146, -2605, -1349, 0}, {913, -3065, -1616, 0}, {6, -3004, -1873, 0},
            {-1347, -2825, 583, 0}, {83, -3705, 485, 0}, {-632, -2252, 180, 0},
        },
        .group0 = { {{215, 211, 226, 1}, 38}, {
            {-3815, -3068, 2095, 0}, {2190, -3764, 3063, 0}, {5200, -1016, -526, 0},
            {1429, -4187, -2963, 0}, {3865, -1396, 3386, 0}, {-3553, -905, 3862, 0},
            {3304, -2626, 3247, 0}, {-3576, 215, 3940, 0}, {2818, -4256, -1517, 0},
            {-4991, -1764, -574, 0}, {-1139, 155, -5199, 0}, {1187, -620, 5154, 0},
            {2920, -285, -4444, 0}, {45, -4774, -2358, 0}, {-2699, 1440, -4358, 0},
            {-5277, 612, -366, 0}, {-1453, 1048, 5015, 0}, {4212, 1397, -2943, 0},
            {4283, 465, 3129, 0}, {-3795, 712, -3667, 0}, {3737, -3, -3793, 0},
            {-4120, -2171, -2583, 0}, {1625, -3401, -3761, 0}, {-4215, -3229, 407, 0},
            {4277, -2632, -1771, 0}, {3987, -960, 3396, 0}, {-3489, -2209, 3362, 0},
            {-3563, -3849, -918, 0}, {-4046, 879, -3348, 0}, {-2067, -702, -4857, 0},
            {-4325, 2520, 1816, 0}, {-3923, 2678, -2406, 0}, {-4016, 2315, -2620, 0},
            {3610, -157, -3911, 0}, {-717, 1580, -5034, 0}, {-3895, -262, -3622, 0},
            {-3963, -2399, 2625, 0}, {-4793, -550, -2254, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5377, 38), BAG2_COPY_IN(5378, 39), BAG2_COPY_IN(5390, 40),
            BAG2_COPY_IN(5391, 41), BAG2_COPY_IN(5376, 42),
        },
        .prims06 = {
            {{0, 14, 17, 40}, {1214, 1217, 996}, {0, 0}},
            {{0, 13, 26, 36}, {1213, 1226, 1236}, {0, 0}},
            {{0, 7, 16, 11}, {1207, 1216, 1211}, {0, 0}},
            {{0, 32, 30, 23}, {1232, 1230, 1223}, {0, 0}},
            {{0, 28, 14, 15}, {1228, 1214, 1215}, {0, 0}},
            {{0, 14, 41, 39}, {1214, 997, 989}, {0, 0}},
            {{0, 17, 33, 2}, {1217, 1233, 1202}, {0, 0}},
            {{0, 11, 6, 7}, {1211, 1206, 1207}, {0, 0}},
            {{0, 39, 38, 16}, {989, 988, 1216}, {0, 0}},
            {{0, 9, 10, 35}, {1209, 1210, 1235}, {0, 0}},
            {{0, 15, 37, 28}, {1215, 1237, 1228}, {0, 0}},
            {{0, 39, 15, 14}, {989, 1215, 1214}, {0, 0}},
            {{0, 16, 15, 39}, {1216, 1215, 989}, {0, 0}},
            {{0, 18, 16, 38}, {1218, 1216, 988}, {0, 0}},
            {{0, 37, 35, 13}, {1237, 1235, 1213}, {0, 0}},
            {{0, 42, 40, 17}, {987, 996, 1217}, {0, 0}},
            {{0, 23, 29, 32}, {1223, 1229, 1232}, {0, 0}},
            {{0, 11, 16, 18}, {1211, 1216, 1218}, {0, 0}},
            {{0, 11, 18, 25}, {1211, 1218, 1225}, {0, 0}},
            {{0, 2, 33, 3}, {1202, 1233, 1203}, {0, 0}},
            {{0, 17, 14, 28}, {1217, 1214, 1228}, {0, 0}},
            {{0, 18, 2, 25}, {1218, 1202, 1225}, {0, 0}},
            {{0, 26, 13, 11}, {1226, 1213, 1211}, {0, 0}},
            {{0, 37, 15, 35}, {1237, 1215, 1235}, {0, 0}},
            {{0, 36, 27, 23}, {1236, 1227, 1223}, {0, 0}},
            {{0, 2, 18, 17}, {1202, 1218, 1217}, {0, 0}},
            {{0, 13, 6, 11}, {1213, 1206, 1211}, {0, 0}},
            {{0, 15, 16, 7}, {1215, 1216, 1207}, {0, 0}},
            {{0, 28, 37, 31}, {1228, 1237, 1231}, {0, 0}},
            {{0, 31, 34, 28}, {1231, 1234, 1228}, {0, 0}},
            {{0, 36, 37, 13}, {1236, 1237, 1213}, {0, 0}},
            {{0, 25, 26, 11}, {1225, 1226, 1211}, {0, 0}},
            {{0, 24, 3, 27}, {1224, 1203, 1227}, {0, 0}},
            {{0, 23, 27, 3}, {1223, 1227, 1203}, {0, 0}},
            {{0, 7, 35, 15}, {1207, 1235, 1215}, {0, 0}},
            {{0, 27, 36, 26}, {1227, 1236, 1226}, {0, 0}},
            {{0, 35, 7, 9}, {1235, 1207, 1209}, {0, 0}},
            {{0, 3, 24, 2}, {1203, 1224, 1202}, {0, 0}},
            {{0, 25, 2, 24}, {1225, 1202, 1224}, {0, 0}},
            {{0, 29, 23, 3}, {1229, 1223, 1203}, {0, 0}},
            {{0, 38, 42, 18}, {988, 987, 1218}, {0, 0}},
            {{0, 17, 18, 42}, {1217, 1218, 987}, {0, 0}},
            {{0, 40, 41, 14}, {996, 997, 1214}, {0, 0}},
        },
        .prims07 = {
            {{8, 6, 13, 12}, {1212, 1213, 1206, 1208}},
            {{19, 20, 24, 27}, {1227, 1224, 1220, 1219}},
            {{30, 37, 36, 23}, {1223, 1236, 1237, 1230}},
            {{1, 22, 21, 0}, {1200, 1221, 1222, 1201}},
            {{0, 5, 4, 1}, {1201, 1204, 1205, 1200}},
            {{5, 26, 25, 4}, {1204, 1225, 1226, 1205}},
            {{34, 29, 3, 33}, {1233, 1203, 1229, 1234}},
            {{20, 4, 25, 24}, {1224, 1225, 1204, 1220}},
            {{1, 4, 20, 22}, {1222, 1220, 1204, 1201}},
            {{19, 27, 26, 5}, {1205, 1226, 1227, 1219}},
            {{34, 33, 17, 28}, {1228, 1217, 1233, 1234}},
            {{10, 12, 13, 35}, {1235, 1213, 1212, 1210}},
            {{8, 9, 7, 6}, {1206, 1207, 1209, 1208}},
            {{12, 10, 9, 8}, {1208, 1209, 1210, 1212}},
            {{0, 21, 19, 5}, {1205, 1219, 1221, 1200}},
            {{21, 22, 20, 19}, {1219, 1220, 1222, 1221}},
            {{34, 31, 32, 29}, {1229, 1232, 1231, 1234}},
            {{30, 32, 31, 37}, {1237, 1231, 1232, 1230}},
        },
        .transform = {{-85, 2048, -47}, 0, {4096, 4096, 4096}, 0, {-7894, 543, -53}, 0},
    },
    /* node 29: type 1, parent 28, next sibling -1, first child -1, next root -1 */
    .node29 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 1238, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 43, [7] = 18},
            .bbox = {
                {-1347, -7183, -1549, 0}, {1264, 428, 1999, 0}, {-1562, -7183, -1443, 0},
                {936, -7183, -1814, 0}, {-1039, -7183, 2080, 0}, {-1562, 428, -1443, 0},
            },
        },
        .vertices = {
            {-2, -6982, -115, 0}, {374, -7183, 10, 0}, {1264, -3363, 395, 0}, {204, -3911, 1760, 0},
            {533, -5853, -235, 0}, {-48, -5688, -357, 0}, {-699, -4127, -950, 0},
            {-1241, -2743, -1491, 0}, {-886, -4773, -311, 0}, {-1270, -4700, -258, 0},
            {-1189, -4166, -87, 0}, {-340, -2437, -1549, 0}, {-864, -4307, -173, 0},
            {-460, -2935, -813, 0}, {-431, -134, 670, 0}, {-676, -263, -73, 0},
            {-34, -344, -818, 0}, {608, -152, 582, 0}, {633, -277, -452, 0}, {-18, -5611, 299, 0},
            {565, -5802, 360, 0}, {24, -6962, 431, 0}, {416, -7167, 490, 0}, {-1336, -3815, 4, 0},
            {905, -4020, -9, 0}, {981, -3426, -983, 0}, {173, -3440, -1122, 0}, {106, -4415, 32, 0},
            {-312, -1350, 1339, 0}, {-492, -3196, 1999, 0}, {-1341, -2532, 52, 0},
            {-311, -2281, 1145, 0}, {-1146, -2605, 1349, 0}, {913, -3065, 1616, 0},
            {6, -3004, 1873, 0}, {-1347, -2825, -583, 0}, {83, -3705, -485, 0},
            {-632, -2252, -180, 0},
        },
        .group0 = { {{215, 211, 226, 1}, 38}, {
            {-3815, -3068, -2095, 0}, {2190, -3764, -3063, 0}, {5200, -1016, 526, 0},
            {1429, -4188, 2963, 0}, {3865, -1396, -3386, 0}, {-3553, -905, -3862, 0},
            {3304, -2626, -3247, 0}, {-3576, 215, -3940, 0}, {2818, -4256, 1517, 0},
            {-4991, -1764, 574, 0}, {-1139, 155, 5199, 0}, {1187, -620, -5154, 0},
            {2920, -285, 4444, 0}, {45, -4774, 2358, 0}, {-2699, 1440, 4358, 0},
            {-5277, 612, 366, 0}, {-1453, 1048, -5015, 0}, {4212, 1397, 2943, 0},
            {4283, 465, -3129, 0}, {-3795, 712, 3667, 0}, {3737, -3, 3793, 0},
            {-4120, -2171, 2583, 0}, {1625, -3401, 3761, 0}, {-4215, -3229, -407, 0},
            {4277, -2632, 1771, 0}, {3987, -960, -3396, 0}, {-3489, -2209, -3362, 0},
            {-3563, -3849, 918, 0}, {-4046, 879, 3348, 0}, {-2067, -702, 4857, 0},
            {-4325, 2520, -1816, 0}, {-3923, 2678, 2406, 0}, {-4016, 2315, 2620, 0},
            {3610, -157, 3911, 0}, {-717, 1580, 5034, 0}, {-3895, -262, 3622, 0},
            {-3963, -2399, -2625, 0}, {-4793, -550, 2254, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(6145, 38), BAG2_COPY_IN(6146, 39), BAG2_COPY_IN(6158, 40),
            BAG2_COPY_IN(6159, 41), BAG2_COPY_IN(6144, 42),
        },
        .prims06 = {
            {{0, 40, 17, 14}, {1081, 1255, 1252}, {0, 0}},
            {{0, 36, 26, 13}, {1274, 1264, 1251}, {0, 0}},
            {{0, 11, 16, 7}, {1249, 1254, 1245}, {0, 0}},
            {{0, 23, 30, 32}, {1261, 1268, 1270}, {0, 0}},
            {{0, 15, 14, 28}, {1253, 1252, 1266}, {0, 0}},
            {{0, 39, 41, 14}, {1074, 1082, 1252}, {0, 0}},
            {{0, 2, 33, 17}, {1240, 1271, 1255}, {0, 0}},
            {{0, 7, 6, 11}, {1245, 1244, 1249}, {0, 0}},
            {{0, 16, 38, 39}, {1254, 1073, 1074}, {0, 0}},
            {{0, 35, 10, 9}, {1273, 1248, 1247}, {0, 0}},
            {{0, 28, 37, 15}, {1266, 1275, 1253}, {0, 0}},
            {{0, 14, 15, 39}, {1252, 1253, 1074}, {0, 0}},
            {{0, 39, 15, 16}, {1074, 1253, 1254}, {0, 0}},
            {{0, 38, 16, 18}, {1073, 1254, 1256}, {0, 0}},
            {{0, 13, 35, 37}, {1251, 1273, 1275}, {0, 0}},
            {{0, 17, 40, 42}, {1255, 1081, 1072}, {0, 0}},
            {{0, 32, 29, 23}, {1270, 1267, 1261}, {0, 0}},
            {{0, 18, 16, 11}, {1256, 1254, 1249}, {0, 0}},
            {{0, 25, 18, 11}, {1263, 1256, 1249}, {0, 0}},
            {{0, 3, 33, 2}, {1241, 1271, 1240}, {0, 0}},
            {{0, 28, 14, 17}, {1266, 1252, 1255}, {0, 0}},
            {{0, 25, 2, 18}, {1263, 1240, 1256}, {0, 0}},
            {{0, 11, 13, 26}, {1249, 1251, 1264}, {0, 0}},
            {{0, 35, 15, 37}, {1273, 1253, 1275}, {0, 0}},
            {{0, 23, 27, 36}, {1261, 1265, 1274}, {0, 0}},
            {{0, 17, 18, 2}, {1255, 1256, 1240}, {0, 0}},
            {{0, 11, 6, 13}, {1249, 1244, 1251}, {0, 0}},
            {{0, 7, 16, 15}, {1245, 1254, 1253}, {0, 0}},
            {{0, 31, 37, 28}, {1269, 1275, 1266}, {0, 0}},
            {{0, 28, 34, 31}, {1266, 1272, 1269}, {0, 0}},
            {{0, 13, 37, 36}, {1251, 1275, 1274}, {0, 0}},
            {{0, 11, 26, 25}, {1249, 1264, 1263}, {0, 0}},
            {{0, 27, 3, 24}, {1265, 1241, 1262}, {0, 0}},
            {{0, 3, 27, 23}, {1241, 1265, 1261}, {0, 0}},
            {{0, 15, 35, 7}, {1253, 1273, 1245}, {0, 0}},
            {{0, 26, 36, 27}, {1264, 1274, 1265}, {0, 0}},
            {{0, 9, 7, 35}, {1247, 1245, 1273}, {0, 0}},
            {{0, 2, 24, 3}, {1240, 1262, 1241}, {0, 0}},
            {{0, 24, 2, 25}, {1262, 1240, 1263}, {0, 0}},
            {{0, 3, 23, 29}, {1241, 1261, 1267}, {0, 0}},
            {{0, 18, 42, 38}, {1256, 1072, 1073}, {0, 0}},
            {{0, 42, 18, 17}, {1072, 1256, 1255}, {0, 0}},
            {{0, 14, 41, 40}, {1252, 1082, 1081}, {0, 0}},
        },
        .prims07 = {
            {{8, 12, 13, 6}, {1244, 1251, 1250, 1246}},
            {{19, 27, 24, 20}, {1258, 1262, 1265, 1257}},
            {{30, 23, 36, 37}, {1275, 1274, 1261, 1268}},
            {{1, 0, 21, 22}, {1260, 1259, 1238, 1239}},
            {{0, 1, 4, 5}, {1243, 1242, 1239, 1238}},
            {{5, 4, 25, 26}, {1264, 1263, 1242, 1243}},
            {{34, 33, 3, 29}, {1267, 1241, 1271, 1272}},
            {{20, 24, 25, 4}, {1242, 1263, 1262, 1258}},
            {{1, 22, 20, 4}, {1242, 1258, 1260, 1239}},
            {{19, 5, 26, 27}, {1265, 1264, 1243, 1257}},
            {{34, 28, 17, 33}, {1271, 1255, 1266, 1272}},
            {{10, 35, 13, 12}, {1250, 1251, 1273, 1248}},
            {{8, 6, 7, 9}, {1247, 1245, 1244, 1246}},
            {{12, 8, 9, 10}, {1248, 1247, 1246, 1250}},
            {{0, 5, 19, 21}, {1259, 1257, 1243, 1238}},
            {{21, 19, 20, 22}, {1260, 1258, 1257, 1259}},
            {{34, 29, 32, 31}, {1269, 1270, 1267, 1272}},
            {{30, 37, 31, 32}, {1270, 1269, 1275, 1268}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7845, 0, 0}, 0},
    },
    /* node 30: type 4, parent -1, next sibling -1, first child 31, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 22, .tri_count = 22, .quad_count = 9,
            .bbox = {{-3419, -2003, -7209, 0}, {3419, 4979, 3075, 0}, {-3419, -2003, -7209, 0}, {3419, -2003, -7209, 0}, {-3419, -2003, 3075, 0}, {-3419, 4979, -7209, 0}} },
        .vertices = {
            {0, 2670, -6944, 0}, {-512, 2177, -6640, 0}, {0, 1657, -2604, 0}, {0, 1654, -6335, 0},
            {512, 2177, -6640, 0}, {0, 4979, 2003, 0}, {2395, 3140, 3075, 0}, {2435, 4464, -459, 0},
            {0, -1937, -2301, 0}, {3420, 1177, -2971, 0}, {3099, -1061, 5, 0},
            {-3092, 1754, 2735, 0}, {-2395, 3140, 3075, 0}, {-2435, 4464, -459, 0},
            {-3099, -1061, 5, 0}, {-3420, 1177, -2971, 0}, {3092, 1754, 2735, 0},
            {0, -2004, 1464, 0}, {0, 2651, -1845, 0}, {512, 2157, -2222, 0}, {-512, 2157, -2222, 0},
            {0, 1781, -7210, 0},
        },
        .tris = {
            {{0, 7, 6, 5}, {127, 127, 127, 0}}, {{0, 10, 9, 8}, {127, 127, 127, 0}},
            {{0, 13, 12, 11}, {127, 127, 127, 0}}, {{0, 8, 15, 14}, {127, 127, 127, 0}},
            {{0, 16, 6, 7}, {127, 127, 127, 0}}, {{0, 12, 13, 5}, {127, 127, 127, 0}},
            {{0, 10, 17, 16}, {127, 127, 127, 0}}, {{0, 11, 17, 14}, {127, 127, 127, 0}},
            {{0, 14, 17, 8}, {127, 127, 127, 0}}, {{0, 8, 17, 10}, {127, 127, 127, 0}},
            {{0, 16, 9, 10}, {127, 127, 127, 0}}, {{0, 5, 6, 12}, {127, 127, 127, 0}},
            {{0, 7, 9, 16}, {127, 127, 127, 0}}, {{0, 5, 13, 7}, {127, 127, 127, 0}},
            {{0, 11, 15, 13}, {127, 127, 127, 0}}, {{0, 14, 15, 11}, {127, 127, 127, 0}},
            {{0, 16, 17, 11}, {127, 127, 127, 0}}, {{0, 8, 9, 15}, {127, 127, 127, 0}},
            {{0, 9, 19, 2}, {127, 127, 127, 0}}, {{0, 15, 9, 2}, {127, 127, 127, 0}},
            {{0, 15, 2, 20}, {127, 127, 127, 0}}, {{0, 18, 7, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 19, 18, 0}, {127, 127, 127, 0}}, {{1, 0, 18, 20}, {127, 127, 127, 0}},
            {{2, 3, 1, 20}, {127, 127, 127, 0}}, {{2, 19, 4, 3}, {127, 127, 127, 0}},
            {{4, 0, 21, 3}, {127, 127, 127, 0}}, {{1, 3, 21, 0}, {127, 127, 127, 0}},
            {{12, 6, 16, 11}, {127, 127, 127, 0}}, {{19, 9, 7, 18}, {127, 127, 127, 0}},
            {{20, 18, 13, 15}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 31305, 15}, 0},
    },
    /* node 31: type 4, parent 30, next sibling 32, first child 39, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-2701, -742, -2195, 0}, {2701, 3727, 2119, 0}, {-2701, -742, -2195, 0}, {2701, -742, -2195, 0}, {-2701, -742, 2119, 0}, {-2701, 3727, -2195, 0}} },
        .vertices = {
            {-2347, 1250, -1940, 0}, {-2309, 2, 1737, 0}, {2347, 1250, -1940, 0},
            {2309, 2, 1737, 0}, {-2701, 2699, -2196, 0}, {-2701, 2159, 2119, 0},
            {2701, 2159, 2119, 0}, {2701, 2699, -2196, 0}, {0, 3727, 195, 0}, {0, -742, -573, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3424, 1338}, 0},
    },
    /* node 32: type 4, parent 30, next sibling 33, first child 38, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 6, .quad_count = 4,
            .bbox = {{-1573, -11603, -2898, 0}, {2279, 1491, 2063, 0}, {-1573, -11603, -2898, 0}, {2279, -11603, -2898, 0}, {-1573, -11603, 2063, 0}, {-1573, 1491, -2898, 0}} },
        .vertices = {
            {2279, -605, 2064, 0}, {-520, 1491, -102, 0}, {1334, -10760, -2014, 0},
            {2247, 303, -2898, 0}, {-1068, -10760, -2014, 0}, {-1573, -2130, -2486, 0},
            {-1068, -11603, 1054, 0}, {-1573, -2130, 1251, 0}, {1334, -11603, 1054, 0},
        },
        .tris = {
            {{0, 1, 5, 3}, {127, 127, 127, 0}}, {{0, 1, 3, 0}, {127, 127, 127, 0}},
            {{0, 1, 7, 5}, {127, 127, 127, 0}}, {{0, 1, 0, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 6}, {127, 127, 127, 0}}, {{0, 6, 7, 0}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 8, 0, 3}, {127, 127, 127, 0}}, {{4, 2, 3, 5}, {127, 127, 127, 0}},
            {{4, 5, 7, 6}, {127, 127, 127, 0}}, {{4, 6, 8, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1573, 76, 242}, 0},
    },
    /* node 33: type 4, parent 30, next sibling 34, first child 37, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 6, .quad_count = 4,
            .bbox = {{-1573, -11603, -2063, 0}, {2279, 1491, 2898, 0}, {-1573, -11603, 2898, 0}, {-1573, -11603, -2063, 0}, {2279, -11603, 2898, 0}, {-1573, 1491, 2898, 0}} },
        .vertices = {
            {2279, -605, -2064, 0}, {-520, 1491, 102, 0}, {1334, -10760, 2014, 0},
            {2247, 303, 2898, 0}, {-1068, -10760, 2014, 0}, {-1573, -2130, 2486, 0},
            {-1068, -11603, -1054, 0}, {-1573, -2130, -1251, 0}, {1334, -11603, -1054, 0},
        },
        .tris = {
            {{0, 3, 5, 1}, {127, 127, 127, 0}}, {{0, 0, 3, 1}, {127, 127, 127, 0}},
            {{0, 5, 7, 1}, {127, 127, 127, 0}}, {{0, 7, 0, 1}, {127, 127, 127, 0}},
            {{0, 6, 8, 0}, {127, 127, 127, 0}}, {{0, 0, 7, 6}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 3, 0, 8}, {127, 127, 127, 0}}, {{4, 5, 3, 2}, {127, 127, 127, 0}},
            {{4, 6, 7, 5}, {127, 127, 127, 0}}, {{4, 2, 8, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1573, 76, 242}, 0},
    },
    /* node 34: type 4, parent 30, next sibling -1, first child 35, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 0, .quad_count = 6,
            .bbox = {{-512, -4202, -2349, 0}, {512, 492, 305, 0}, {-512, -4202, -2349, 0}, {512, -4202, -2349, 0}, {-512, -4202, 305, 0}, {-512, 492, -2349, 0}} },
        .vertices = {
            {0, -4167, -2349, 0}, {512, -4184, -1837, 0}, {-512, -4184, -1837, 0},
            {0, -4202, -1326, 0}, {512, 0, 0, 0}, {0, 493, -304, 0}, {-512, 0, 0, 0},
            {0, -523, 305, 0},
        },
        .quads = {
            {{0, 2, 3, 1}, {127, 127, 127, 0}}, {{3, 7, 4, 1}, {127, 127, 127, 0}},
            {{3, 2, 6, 7}, {127, 127, 127, 0}}, {{2, 0, 5, 6}, {127, 127, 127, 0}},
            {{1, 4, 5, 0}, {127, 127, 127, 0}}, {{5, 4, 7, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2177, -6640}, 0},
    },
    /* node 35: type 4, parent 34, next sibling -1, first child 36, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 12, .tri_count = 2, .quad_count = 9,
            .bbox = {{-908, -13210, -524, 0}, {808, 23, 1565, 0}, {-1074, -13210, 548, 0}, {0, -13210, -525, 0}, {-50, -13210, 1572, 0}, {-1074, 23, 548, 0}} },
        .vertices = {
            {0, 23, -525, 0}, {-512, 5, -13, 0}, {0, -13, 499, 0}, {809, -13098, 714, 0},
            {-50, -13210, 1565, 0}, {-909, -13098, 714, 0}, {-50, -12985, -137, 0},
            {-19, -5102, 1081, 0}, {-661, -5170, 443, 0}, {-19, -5237, -196, 0},
            {623, -5170, 443, 0}, {512, 5, -13, 0},
        },
        .tris = {
            {{0, 11, 2, 1}, {127, 127, 127, 0}}, {{0, 0, 11, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{11, 0, 9, 10}, {127, 127, 127, 0}}, {{2, 7, 8, 1}, {127, 127, 127, 0}},
            {{1, 8, 9, 0}, {127, 127, 127, 0}}, {{2, 11, 10, 7}, {127, 127, 127, 0}},
            {{10, 3, 4, 7}, {127, 127, 127, 0}}, {{9, 6, 3, 10}, {127, 127, 127, 0}},
            {{9, 8, 5, 6}, {127, 127, 127, 0}}, {{8, 7, 4, 5}, {127, 127, 127, 0}},
            {{6, 5, 4, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -4189, -1824}, 0},
    },
    /* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 13, .tri_count = 4, .quad_count = 9,
            .bbox = {{-1375, -10943, -5756, 0}, {1172, 119, 849, 0}, {-1375, -10943, -5756, 0}, {1172, -10943, -5756, 0}, {-1375, -10943, 849, 0}, {-1375, 119, -5756, 0}} },
        .vertices = {
            {809, 7, -2, 0}, {-50, -106, 849, 0}, {-909, 7, -2, 0}, {-50, 120, -853, 0},
            {-102, -10943, -4144, 0}, {1172, -9872, -4833, 0}, {-102, -8801, -5522, 0},
            {-1375, -9872, -4833, 0}, {-102, -10466, -5756, 0}, {1172, -6135, -1038, 0},
            {-102, -6930, -43, 0}, {-1375, -6135, -1038, 0}, {-102, -5339, -2033, 0},
        },
        .tris = {
            {{0, 8, 6, 7}, {127, 127, 127, 0}}, {{0, 8, 5, 6}, {127, 127, 127, 0}},
            {{0, 8, 7, 4}, {127, 127, 127, 0}}, {{0, 5, 8, 4}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 2, 11, 12}, {127, 127, 127, 0}}, {{0, 9, 10, 1}, {127, 127, 127, 0}},
            {{3, 12, 9, 0}, {127, 127, 127, 0}}, {{2, 1, 10, 11}, {127, 127, 127, 0}},
            {{7, 11, 10, 4}, {127, 127, 127, 0}}, {{5, 4, 10, 9}, {127, 127, 127, 0}},
            {{6, 5, 9, 12}, {127, 127, 127, 0}}, {{6, 12, 11, 7}, {127, 127, 127, 0}},
            {{3, 0, 1, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -13104, 716}, 0},
    },
    /* node 37: type 4, parent 33, next sibling -1, first child -1, next root -1 */
    .node37 = {
        .header = { .type = 4, .vertex_count = 19, .tri_count = 10, .quad_count = 12,
            .bbox = {{-2157, -19691, -5746, 0}, {3060, 965, 3405, 0}, {-2157, -19691, -5746, 0}, {3060, -19691, -5746, 0}, {-2157, -19691, 3405, 0}, {-2157, 965, -5746, 0}} },
        .vertices = {
            {1281, 122, -1034, 0}, {-1122, 122, -1034, 0}, {-1122, 965, 2034, 0},
            {1281, 965, 2034, 0}, {-2157, -19692, -532, 0}, {3061, -19692, -532, 0},
            {2210, -19692, -5746, 0}, {-1307, -19692, -5746, 0}, {967, -12858, 242, 0},
            {957, -12249, 2432, 0}, {-648, -12858, 242, 0}, {-610, -12249, 2432, 0},
            {1798, -2498, 3017, 0}, {-1554, -2498, 3017, 0}, {-2, -19627, 2866, 0},
            {1849, -15062, 3405, 0}, {-1222, -15062, 3405, 0}, {1864, -16456, -5218, 0},
            {-961, -16456, -5218, 0},
        },
        .tris = {
            {{0, 5, 17, 6}, {127, 127, 127, 0}}, {{0, 5, 14, 15}, {127, 127, 127, 0}},
            {{0, 16, 14, 4}, {127, 127, 127, 0}}, {{0, 4, 7, 18}, {127, 127, 127, 0}},
            {{0, 15, 14, 16}, {127, 127, 127, 0}}, {{0, 5, 4, 14}, {127, 127, 127, 0}},
            {{0, 17, 5, 15}, {127, 127, 127, 0}}, {{0, 12, 3, 0}, {127, 127, 127, 0}},
            {{0, 1, 2, 13}, {127, 127, 127, 0}}, {{0, 16, 4, 18}, {127, 127, 127, 0}},
        },
        .quads = {
            {{10, 18, 17, 8}, {127, 127, 127, 0}}, {{18, 7, 6, 17}, {127, 127, 127, 0}},
            {{6, 7, 4, 5}, {127, 127, 127, 0}}, {{3, 2, 1, 0}, {127, 127, 127, 0}},
            {{8, 0, 1, 10}, {127, 127, 127, 0}}, {{3, 12, 13, 2}, {127, 127, 127, 0}},
            {{11, 13, 12, 9}, {127, 127, 127, 0}}, {{9, 12, 0, 8}, {127, 127, 127, 0}},
            {{11, 10, 1, 13}, {127, 127, 127, 0}}, {{11, 9, 15, 16}, {127, 127, 127, 0}},
            {{8, 17, 15, 9}, {127, 127, 127, 0}}, {{10, 11, 16, 18}, {127, 127, 127, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {53, -11725, -20}, 0},
    },
    /* node 38: type 4, parent 32, next sibling -1, first child -1, next root -1 */
    .node38 = {
        .header = { .type = 4, .vertex_count = 19, .tri_count = 10, .quad_count = 12,
            .bbox = {{-2157, -19691, -3405, 0}, {3060, 965, 5746, 0}, {-2157, -19691, -3405, 0}, {3060, -19691, -3405, 0}, {-2157, -19691, 5746, 0}, {-2157, 965, -3405, 0}} },
        .vertices = {
            {1281, 122, 1034, 0}, {-1122, 122, 1034, 0}, {-1122, 965, -2034, 0},
            {1281, 965, -2034, 0}, {-2157, -19692, 532, 0}, {3061, -19692, 532, 0},
            {2210, -19692, 5746, 0}, {-1307, -19692, 5746, 0}, {967, -12858, -242, 0},
            {957, -12249, -2432, 0}, {-648, -12858, -242, 0}, {-610, -12249, -2432, 0},
            {1798, -2498, -3017, 0}, {-1554, -2498, -3017, 0}, {-2, -19627, -2866, 0},
            {1849, -15062, -3405, 0}, {-1222, -15062, -3405, 0}, {1864, -16456, 5218, 0},
            {-961, -16456, 5218, 0},
        },
        .tris = {
            {{0, 6, 17, 5}, {127, 127, 127, 0}}, {{0, 15, 14, 5}, {127, 127, 127, 0}},
            {{0, 4, 14, 16}, {127, 127, 127, 0}}, {{0, 18, 7, 4}, {127, 127, 127, 0}},
            {{0, 16, 14, 15}, {127, 127, 127, 0}}, {{0, 14, 4, 5}, {127, 127, 127, 0}},
            {{0, 15, 5, 17}, {127, 127, 127, 0}}, {{0, 0, 3, 12}, {127, 127, 127, 0}},
            {{0, 13, 2, 1}, {127, 127, 127, 0}}, {{0, 18, 4, 16}, {127, 127, 127, 0}},
        },
        .quads = {
            {{8, 17, 18, 10}, {127, 127, 127, 0}}, {{17, 6, 7, 18}, {127, 127, 127, 0}},
            {{6, 5, 4, 7}, {127, 127, 127, 0}}, {{3, 0, 1, 2}, {127, 127, 127, 0}},
            {{8, 10, 1, 0}, {127, 127, 127, 0}}, {{3, 2, 13, 12}, {127, 127, 127, 0}},
            {{11, 9, 12, 13}, {127, 127, 127, 0}}, {{9, 8, 0, 12}, {127, 127, 127, 0}},
            {{11, 13, 1, 10}, {127, 127, 127, 0}}, {{9, 11, 16, 15}, {127, 127, 127, 0}},
            {{8, 9, 15, 17}, {127, 127, 127, 0}}, {{10, 18, 16, 11}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {53, -11725, 20}, 0},
    },
    /* node 39: type 4, parent 31, next sibling -1, first child 40, next root -1 */
    .node39 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-3380, -384, -2881, 0}, {3380, 6541, 3512, 0}, {-3380, -384, -2881, 0}, {3380, -384, -2881, 0}, {-3380, -384, 3512, 0}, {-3380, 6541, -2881, 0}} },
        .vertices = {
            {-2920, 5440, -2706, 0}, {-2920, 5037, 752, 0}, {2920, 5440, -2706, 0},
            {2920, 5037, 752, 0}, {-3369, 2120, 3512, 0}, {-3381, 3771, -2882, 0},
            {3381, 3771, -2882, 0}, {3369, 2120, 3512, 0}, {0, 6542, -1304, 0},
            {-2612, 748, -2033, 0}, {-2612, 376, 2068, 0}, {2612, 376, 2068, 0},
            {2612, 748, -2033, 0}, {0, -385, -92, 0},
        },
        .tris = {
            {{0, 0, 2, 8}, {127, 127, 127, 0}}, {{0, 8, 2, 3}, {127, 127, 127, 0}},
            {{0, 8, 1, 0}, {127, 127, 127, 0}}, {{0, 3, 1, 8}, {127, 127, 127, 0}},
            {{0, 13, 12, 9}, {127, 127, 127, 0}}, {{0, 13, 10, 11}, {127, 127, 127, 0}},
            {{0, 9, 10, 13}, {127, 127, 127, 0}}, {{0, 11, 12, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 1, 4, 5}, {127, 127, 127, 0}}, {{1, 3, 7, 4}, {127, 127, 127, 0}},
            {{2, 6, 7, 3}, {127, 127, 127, 0}}, {{2, 0, 5, 6}, {127, 127, 127, 0}},
            {{12, 6, 5, 9}, {127, 127, 127, 0}}, {{10, 9, 5, 4}, {127, 127, 127, 0}},
            {{11, 7, 6, 12}, {127, 127, 127, 0}}, {{10, 4, 7, 11}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1726, 29}, 0},
    },
    /* node 40: type 4, parent 39, next sibling 41, first child 45, next root -1 */
    .node40 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-649, -6909, -1154, 0}, {1665, 1212, 1154, 0}, {-649, -6909, 0, 0}, {508, -6909, -1157, 0}, {508, -6909, 1157, 0}, {-649, 1212, 0, 0}} },
        .vertices = {
            {508, 360, -1155, 0}, {508, 1212, 0, 0}, {-399, -6909, 0, 0}, {-649, 360, 0, 0},
            {508, -6909, 963, 0}, {508, 360, 1155, 0}, {1415, -6909, 0, 0}, {1665, 360, 0, 0},
            {508, -6909, -963, 0},
        },
        .tris = {
            {{0, 1, 0, 7}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 1, 3, 0}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 2, 3, 5}, {127, 127, 127, 0}}, {{4, 5, 7, 6}, {127, 127, 127, 0}},
            {{8, 0, 3, 2}, {127, 127, 127, 0}}, {{8, 6, 7, 0}, {127, 127, 127, 0}},
            {{4, 6, 8, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-3348, 4419, -1472}, 0},
    },
    /* node 41: type 4, parent 39, next sibling 42, first child 43, next root -1 */
    .node41 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-649, -6909, -1154, 0}, {1665, 1212, 1154, 0}, {-649, -6909, 0, 0}, {508, -6909, -1157, 0}, {508, -6909, 1157, 0}, {-649, 1212, 0, 0}} },
        .vertices = {
            {508, 360, 1155, 0}, {508, 1212, 0, 0}, {-399, -6909, 0, 0}, {-649, 360, 0, 0},
            {508, -6909, -963, 0}, {508, 360, -1155, 0}, {1415, -6909, 0, 0}, {1665, 360, 0, 0},
            {508, -6909, 963, 0},
        },
        .tris = {
            {{0, 7, 0, 1}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 1}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 5, 3, 2}, {127, 127, 127, 0}}, {{4, 6, 7, 5}, {127, 127, 127, 0}},
            {{8, 2, 3, 0}, {127, 127, 127, 0}}, {{8, 0, 7, 6}, {127, 127, 127, 0}},
            {{4, 2, 8, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3348, 4419, -1472}, 0},
    },
    /* node 42: type 4, parent 39, next sibling -1, first child -1, next root -1 */
    .node42 = {
        .header = { .type = 4, .vertex_count = 28, .tri_count = 30, .quad_count = 11,
            .bbox = {{-5125, -640, -2448, 0}, {5125, 10813, 4946, 0}, {-5125, -640, -2448, 0}, {5125, -640, -2448, 0}, {-5125, -640, 4946, 0}, {-5125, 10813, -2448, 0}} },
        .vertices = {
            {-1401, 2057, 1371, 0}, {-2662, 8199, 1303, 0}, {1401, 2057, 1371, 0},
            {2662, 8199, 1303, 0}, {0, 9281, 1023, 0}, {0, 1337, 1648, 0}, {-3005, 5339, 1515, 0},
            {3005, 5339, 1515, 0}, {0, 8957, -961, 0}, {0, 1200, 3589, 0}, {1068, 7886, 4232, 0},
            {1407, 4659, 4947, 0}, {-1068, 7886, 4232, 0}, {-1407, 4659, 4947, 0},
            {-941, 2669, -737, 0}, {-1840, 5992, -2448, 0}, {1840, 5992, -2448, 0},
            {941, 2669, -737, 0}, {-779, 466, -970, 0}, {779, 466, -970, 0}, {0, -116, 1660, 0},
            {1559, 214, 471, 0}, {-1559, 214, 471, 0}, {0, -640, -16, 0}, {5126, 10814, -775, 0},
            {4283, 8414, -2254, 0}, {-4283, 8414, -2254, 0}, {-5126, 10814, -775, 0},
        },
        .tris = {
            {{0, 27, 4, 1}, {127, 127, 127, 0}}, {{0, 16, 7, 3}, {127, 127, 127, 0}},
            {{0, 10, 12, 4}, {127, 127, 127, 0}}, {{0, 17, 2, 7}, {127, 127, 127, 0}},
            {{0, 27, 8, 4}, {127, 127, 127, 0}}, {{0, 12, 1, 4}, {127, 127, 127, 0}},
            {{0, 1, 6, 15}, {127, 127, 127, 0}}, {{0, 0, 9, 5}, {127, 127, 127, 0}},
            {{0, 5, 9, 2}, {127, 127, 127, 0}}, {{0, 26, 1, 15}, {127, 127, 127, 0}},
            {{0, 11, 7, 2}, {127, 127, 127, 0}}, {{0, 6, 0, 14}, {127, 127, 127, 0}},
            {{0, 0, 6, 13}, {127, 127, 127, 0}}, {{0, 9, 13, 11}, {127, 127, 127, 0}},
            {{0, 4, 3, 10}, {127, 127, 127, 0}}, {{0, 13, 9, 0}, {127, 127, 127, 0}},
            {{0, 2, 9, 11}, {127, 127, 127, 0}}, {{0, 8, 15, 16}, {127, 127, 127, 0}},
            {{0, 15, 6, 14}, {127, 127, 127, 0}}, {{0, 17, 7, 16}, {127, 127, 127, 0}},
            {{0, 23, 22, 20}, {127, 127, 127, 0}}, {{0, 23, 21, 19}, {127, 127, 127, 0}},
            {{0, 20, 21, 23}, {127, 127, 127, 0}}, {{0, 18, 22, 23}, {127, 127, 127, 0}},
            {{0, 19, 18, 23}, {127, 127, 127, 0}}, {{0, 24, 25, 3}, {127, 127, 127, 0}},
            {{0, 24, 4, 8}, {127, 127, 127, 0}}, {{0, 25, 16, 3}, {127, 127, 127, 0}},
            {{0, 3, 4, 24}, {127, 127, 127, 0}}, {{0, 1, 26, 27}, {127, 127, 127, 0}},
        },
        .quads = {
            {{1, 12, 13, 6}, {127, 127, 127, 0}}, {{12, 10, 11, 13}, {127, 127, 127, 0}},
            {{14, 17, 16, 15}, {127, 127, 127, 0}}, {{3, 7, 11, 10}, {127, 127, 127, 0}},
            {{26, 15, 8, 27}, {127, 127, 127, 0}}, {{18, 19, 17, 14}, {127, 127, 127, 0}},
            {{5, 2, 21, 20}, {127, 127, 127, 0}}, {{5, 20, 22, 0}, {127, 127, 127, 0}},
            {{21, 2, 17, 19}, {127, 127, 127, 0}}, {{22, 18, 14, 0}, {127, 127, 127, 0}},
            {{25, 24, 8, 16}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 5104, -1419}, 0},
    },
    /* node 43: type 4, parent 41, next sibling -1, first child 44, next root -1 */
    .node43 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-907, -7958, -962, 0}, {907, 42, 962, 0}, {-961, -7958, 47, 0}, {0, -7958, -962, 0}, {0, -7958, 962, 0}, {-961, 42, 47, 0}} },
        .vertices = {
            {0, -7138, -935, 0}, {0, -7959, 0, 0}, {-907, 43, 0, 0}, {-753, -7138, 0, 0},
            {0, 43, 963, 0}, {0, -7138, 935, 0}, {907, 43, 0, 0}, {753, -7138, 0, 0},
            {0, 43, -963, 0},
        },
        .tris = {
            {{0, 7, 0, 1}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 1}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 3, 2, 4}, {127, 127, 127, 0}}, {{5, 4, 6, 7}, {127, 127, 127, 0}},
            {{0, 8, 2, 3}, {127, 127, 127, 0}}, {{0, 7, 6, 8}, {127, 127, 127, 0}},
            {{2, 8, 6, 4}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {508, -6721, 0}, 0},
    },
    /* node 44: type 4, parent 43, next sibling -1, first child -1, next root -1 */
    .node44 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-700, -5939, -1792, 0}, {606, 494, 1792, 0}, {-700, -5939, -1792, 0}, {606, -5939, -1792, 0}, {-700, -5939, 1792, 0}, {-700, 494, -1792, 0}} },
        .vertices = {
            {-84, -5939, 0, 0}, {-54, 495, 0, 0}, {-701, -4726, 1792, 0}, {-701, -326, 1359, 0},
            {-701, -4726, -1792, 0}, {-701, -326, -1359, 0}, {584, -4726, 0, 0}, {606, -326, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {12, -7591, 0}, 0},
    },
    /* node 45: type 4, parent 40, next sibling -1, first child 46, next root -1 */
    .node45 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-907, -7958, -962, 0}, {907, 42, 962, 0}, {-961, -7958, -47, 0}, {0, -7958, -962, 0}, {0, -7958, 962, 0}, {-961, 42, -47, 0}} },
        .vertices = {
            {0, -7138, 935, 0}, {0, -7959, 0, 0}, {-907, 43, 0, 0}, {-753, -7138, 0, 0},
            {0, 43, -963, 0}, {0, -7138, -935, 0}, {907, 43, 0, 0}, {753, -7138, 0, 0},
            {0, 43, 963, 0},
        },
        .tris = {
            {{0, 1, 0, 7}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 1, 3, 0}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 4, 2, 3}, {127, 127, 127, 0}}, {{5, 7, 6, 4}, {127, 127, 127, 0}},
            {{0, 3, 2, 8}, {127, 127, 127, 0}}, {{0, 8, 6, 7}, {127, 127, 127, 0}},
            {{2, 4, 6, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {508, -6721, 0}, 0},
    },
    /* node 46: type 4, parent 45, next sibling -1, first child -1, next root -1 */
    .node46 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-700, -5939, -1792, 0}, {606, 494, 1792, 0}, {-700, -5939, -1792, 0}, {606, -5939, -1792, 0}, {-700, -5939, 1792, 0}, {-700, 494, -1792, 0}} },
        .vertices = {
            {-84, -5939, 0, 0}, {-54, 495, 0, 0}, {-701, -4726, -1792, 0}, {-701, -326, -1359, 0},
            {-701, -4726, 1792, 0}, {-701, -326, 1359, 0}, {584, -4726, 0, 0}, {606, -326, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {12, -7591, 0}, 0},
    },
};
