/* BAG1 Kitty-N costume-2 model (USA): BAG1 PLAYER4/P_KITYA4.DFS child 0 in the BAG2 layout. */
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
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group2;
    u32 copy_out[32];
    Bag2Prim06 prims06[45];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[9];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode00;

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
} Kittyn1AltModelNode01;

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
} Kittyn1AltModelNode02;

/* node 3: type 1, parent 0, next sibling 4, first child 11, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;  /* B group */
    u32 copy_out[6];
    u32 copy_in[9];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode03;

/* node 4: type 1, parent 0, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode05;

/* node 6: type 1, parent 5, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode07;

/* node 8: type 1, parent 7, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode08;

/* node 9: type 1, parent 8, next sibling -1, first child 10, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    u32 copy_out[4];
    u32 copy_in[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode09;

/* node 10: type 1, parent 9, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[5];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    u32 copy_in[4];
    Bag2Prim06 prims06[4];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode10;

/* node 11: type 1, parent 3, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group4;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group5;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group6;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[20];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[19];
    Bag2Prim16 prims16[5];
    Bag2Prim17 prims17[2];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[33];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group3;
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
} Kittyn1AltModelNode12;

/* node 13: type 1, parent 2, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group4;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group5;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[20];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[19];
    Bag2Prim16 prims16[5];
    Bag2Prim17 prims17[2];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[33];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group3;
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
} Kittyn1AltModelNode14;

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
} Kittyn1AltModelNode15;

/* node 16: type 1, parent 15, next sibling 17, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group3;
    u32 copy_out[7];
    u32 copy_in[11];
    Bag2Prim06 prims06[14];
    Bag2Prim08 prims08[28];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode16;

/* node 17: type 1, parent 15, next sibling 18, first child 20, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group3;
    u32 copy_out[7];
    u32 copy_in[11];
    Bag2Prim06 prims06[14];
    Bag2Prim08 prims08[28];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode17;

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
} Kittyn1AltModelNode18;

/* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[174];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[58]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[63]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[32]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group10;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group11;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group12;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group13;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group14;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group15;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group16;
    u32 copy_in[9];
    Bag2Prim06 prims06[222];
    Bag2Prim07 prims07[36];
    Bag2Prim08 prims08[53];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode19;

/* node 20: type 1, parent 17, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[7];
    u32 copy_in[7];
    Bag2Prim06 prims06[44];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;  /* B group */
    u32 copy_out[5];
    u32 copy_in[7];
    Bag2Prim06 prims06[24];
    Bag2Prim07 prims07[5];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[33];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode22;

/* node 23: type 1, parent 16, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[7];
    u32 copy_in[7];
    Bag2Prim06 prims06[44];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode23;

/* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;  /* B group */
    u32 copy_out[5];
    u32 copy_in[7];
    Bag2Prim06 prims06[24];
    Bag2Prim07 prims07[5];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[33];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode25;

/* node 26: type 1, parent -1, next sibling -1, first child 27, next root 30 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[37];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode26;

/* node 27: type 1, parent 26, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[37];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode27;

/* node 28: type 1, parent 27, next sibling -1, first child 29, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[18];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode28;

/* node 29: type 1, parent 28, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group0;  /* B group */
    u32 copy_in[5];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[18];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode29;

/* node 30: type 4, parent -1, next sibling -1, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[22];
    Bag2FlatPrim tris[22];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode30;

/* node 31: type 4, parent 30, next sibling 32, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode31;

/* node 32: type 4, parent 30, next sibling 33, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode32;

/* node 33: type 4, parent 30, next sibling 34, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode33;

/* node 34: type 4, parent 30, next sibling -1, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode34;

/* node 35: type 4, parent 34, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[12];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[13];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode36;

/* node 37: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[19];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode37;

/* node 38: type 4, parent 32, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[19];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode38;

/* node 39: type 4, parent 31, next sibling -1, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode39;

/* node 40: type 4, parent 39, next sibling 41, first child 45, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode40;

/* node 41: type 4, parent 39, next sibling 42, first child 43, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode41;

/* node 42: type 4, parent 39, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[28];
    Bag2FlatPrim tris[30];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode42;

/* node 43: type 4, parent 41, next sibling -1, first child 44, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode43;

/* node 44: type 4, parent 43, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode44;

/* node 45: type 4, parent 40, next sibling -1, first child 46, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode45;

/* node 46: type 4, parent 45, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kittyn1AltModelNode46;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[47];
    Kittyn1AltModelNode00 node00;
    Kittyn1AltModelNode01 node01;
    Kittyn1AltModelNode02 node02;
    Kittyn1AltModelNode03 node03;
    Kittyn1AltModelNode04 node04;
    Kittyn1AltModelNode05 node05;
    Kittyn1AltModelNode06 node06;
    Kittyn1AltModelNode07 node07;
    Kittyn1AltModelNode08 node08;
    Kittyn1AltModelNode09 node09;
    Kittyn1AltModelNode10 node10;
    Kittyn1AltModelNode11 node11;
    Kittyn1AltModelNode12 node12;
    Kittyn1AltModelNode13 node13;
    Kittyn1AltModelNode14 node14;
    Kittyn1AltModelNode15 node15;
    Kittyn1AltModelNode16 node16;
    Kittyn1AltModelNode17 node17;
    Kittyn1AltModelNode18 node18;
    Kittyn1AltModelNode19 node19;
    Kittyn1AltModelNode20 node20;
    Kittyn1AltModelNode21 node21;
    Kittyn1AltModelNode22 node22;
    Kittyn1AltModelNode23 node23;
    Kittyn1AltModelNode24 node24;
    Kittyn1AltModelNode25 node25;
    Kittyn1AltModelNode26 node26;
    Kittyn1AltModelNode27 node27;
    Kittyn1AltModelNode28 node28;
    Kittyn1AltModelNode29 node29;
    Kittyn1AltModelNode30 node30;
    Kittyn1AltModelNode31 node31;
    Kittyn1AltModelNode32 node32;
    Kittyn1AltModelNode33 node33;
    Kittyn1AltModelNode34 node34;
    Kittyn1AltModelNode35 node35;
    Kittyn1AltModelNode36 node36;
    Kittyn1AltModelNode37 node37;
    Kittyn1AltModelNode38 node38;
    Kittyn1AltModelNode39 node39;
    Kittyn1AltModelNode40 node40;
    Kittyn1AltModelNode41 node41;
    Kittyn1AltModelNode42 node42;
    Kittyn1AltModelNode43 node43;
    Kittyn1AltModelNode44 node44;
    Kittyn1AltModelNode45 node45;
    Kittyn1AltModelNode46 node46;
} Kittyn1AltModel;
_Static_assert(sizeof(Kittyn1AltModel) == 53612, "Kittyn1AltModel: model block size");

const Kittyn1AltModel kittyn1_alt_model = {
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
            .vertex_count = 44, .normal_base = 0, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 32, .copy_in_count = 0,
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
        .group0 = { {{19, 19, 12, 0}, 11}, {
            {-1538, -2325, 4537, 0}, {1535, -1438, 4892, 0}, {-1535, -1438, 4892, 0},
            {-2742, -72, 4564, 0}, {-2539, -1815, 4314, 0}, {2539, -1815, 4314, 0},
            {-1121, -4507, 2604, 0}, {1538, -2325, 4537, 0}, {1121, -4507, 2604, 0},
            {2742, -72, 4564, 0}, {0, -1831, 5000, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 11}, {
            {-1538, -2325, 4537, 0}, {1535, -1438, 4892, 0}, {-1535, -1438, 4892, 0},
            {-2742, -72, 4564, 0}, {-2539, -1815, 4314, 0}, {2539, -1815, 4314, 0},
            {-1121, -4507, 2604, 0}, {1538, -2325, 4537, 0}, {1121, -4507, 2604, 0},
            {2742, -72, 4564, 0}, {0, -1831, 5000, 0},
        } },
        .group2 = { {{19, 19, 12, 0}, 38}, {
            {-1139, -802, -5139, 0}, {0, -5271, -752, 0}, {-2569, -6, 4664, 0},
            {-4086, 2857, -1870, 0}, {1139, -802, -5139, 0}, {3297, -1429, -3930, 0},
            {4086, 2857, -1870, 0}, {2569, -6, 4664, 0}, {-4550, 1730, 2158, 0},
            {-3297, -1429, -3930, 0}, {-457, -3012, -4368, 0}, {5103, 901, -1225, 0},
            {0, 2562, -4668, 0}, {1535, -1438, 4892, 0}, {-1535, -1438, 4892, 0},
            {-765, 3439, -3992, 0}, {-2742, -72, 4564, 0}, {0, 2749, -4561, 0},
            {765, 3439, -3992, 0}, {-4251, 3161, 540, 0}, {2085, -990, -4798, 0},
            {457, -3012, -4368, 0}, {-5103, 901, -1225, 0}, {3685, 1023, -3705, 0},
            {-1121, -4507, 2604, 0}, {-3685, 1023, -3705, 0}, {-673, 2129, -4834, 0},
            {1960, -3477, -3525, 0}, {673, 2129, -4834, 0}, {-2085, -990, -4798, 0},
            {4550, 1730, 2158, 0}, {1121, -4507, 2604, 0}, {-1960, -3477, -3525, 0},
            {0, -894, -5249, 0}, {1715, 1924, -4659, 0}, {-1715, 1924, -4659, 0},
            {4251, 3161, 540, 0}, {2742, -72, 4564, 0},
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
            {{0, 35, 7, 42}, {52, 29, 59}, {0, 0}},
            {{0, 24, 38, 39}, {42, 55, 56}, {0, 0}},
            {{0, 40, 38, 34}, {57, 55, 51}, {0, 0}},
            {{0, 17, 30, 39}, {37, 48, 56}, {0, 0}},
            {{0, 21, 20, 40}, {40, 39, 57}, {0, 0}},
            {{0, 39, 20, 17}, {56, 39, 37}, {0, 0}},
            {{0, 20, 14, 40}, {39, 34, 57}, {0, 0}},
            {{0, 39, 14, 20}, {56, 34, 39}, {0, 0}},
            {{0, 6, 27, 12}, {28, 45, 33}, {0, 0}},
            {{0, 25, 24, 0}, {43, 42, 22}, {0, 0}},
            {{0, 39, 30, 24}, {56, 48, 42}, {0, 0}},
            {{0, 26, 9, 29}, {44, 31, 47}, {0, 0}},
            {{0, 17, 23, 3}, {37, 41, 25}, {0, 0}},
            {{0, 30, 29, 0}, {48, 47, 22}, {0, 0}},
            {{0, 24, 25, 32}, {42, 43, 49}, {0, 0}},
            {{0, 8, 23, 18}, {30, 41, 38}, {0, 0}},
            {{0, 21, 33, 6}, {40, 50, 28}, {0, 0}},
            {{0, 26, 29, 3}, {44, 47, 25}, {0, 0}},
            {{0, 3, 29, 30}, {25, 47, 48}, {0, 0}},
            {{0, 3, 30, 17}, {25, 48, 37}, {0, 0}},
            {{0, 0, 24, 30}, {22, 42, 48}, {0, 0}},
            {{0, 34, 33, 40}, {51, 50, 57}, {0, 0}},
            {{0, 33, 34, 4}, {50, 51, 26}, {0, 0}},
            {{0, 3, 23, 8}, {25, 41, 30}, {0, 0}},
            {{0, 0, 29, 9}, {22, 47, 31}, {0, 0}},
            {{0, 9, 25, 0}, {31, 43, 22}, {0, 0}},
            {{0, 24, 32, 38}, {42, 49, 55}, {0, 0}},
            {{0, 40, 33, 21}, {57, 50, 40}, {0, 0}},
            {{0, 4, 34, 10}, {26, 51, 32}, {0, 0}},
            {{0, 42, 7, 15}, {59, 29, 35}, {0, 0}},
            {{0, 6, 12, 35}, {28, 33, 52}, {0, 0}},
            {{0, 16, 2, 18}, {36, 24, 38}, {0, 0}},
            {{0, 8, 26, 3}, {30, 44, 25}, {0, 0}},
            {{0, 5, 27, 4}, {27, 45, 26}, {0, 0}},
            {{0, 27, 5, 12}, {45, 27, 33}, {0, 0}},
            {{0, 35, 41, 6}, {52, 58, 28}, {0, 0}},
            {{0, 4, 27, 33}, {26, 45, 50}, {0, 0}},
            {{0, 37, 10, 34}, {54, 32, 51}, {0, 0}},
            {{0, 18, 2, 8}, {38, 24, 30}, {0, 0}},
            {{0, 4, 10, 5}, {26, 32, 27}, {0, 0}},
            {{0, 6, 41, 21}, {28, 58, 40}, {0, 0}},
            {{0, 33, 27, 6}, {50, 45, 28}, {0, 0}},
            {{0, 42, 41, 35}, {59, 58, 52}, {0, 0}},
            {{0, 38, 37, 34}, {55, 54, 51}, {0, 0}},
            {{0, 37, 38, 32}, {54, 55, 49}, {0, 0}},
        },
        .prims07 = {
            {{1, 28, 36, 11}, {23, 53, 46, 23}},
            {{37, 32, 1, 11}, {23, 23, 49, 54}},
        },
        .prims08 = {
            {{0, 18, 13, 16}, {3, 0, 2}, {14, 11, 13}, {{184, 143}, {154, 189}, {167, 189}}, 0x20, 4},
            {{0, 13, 28, 16}, {0, 6, 2}, {11, 17, 13}, {{154, 189}, {154, 196}, {167, 189}}, 0x20, 4},
            {{0, 13, 18, 19}, {0, 3, 4}, {11, 14, 15}, {{154, 189}, {184, 143}, {169, 143}}, 0x20, 4},
            {{0, 43, 22, 31}, {10, 5, 7}, {21, 16, 18}, {{154, 138}, {169, 143}, {154, 189}}, 0x20, 4},
            {{0, 13, 19, 43}, {0, 4, 10}, {11, 15, 21}, {{154, 189}, {169, 143}, {154, 138}}, 0x20, 4},
            {{0, 43, 31, 13}, {10, 7, 0}, {21, 18, 11}, {{154, 138}, {154, 189}, {153, 189}}, 0x20, 4},
            {{0, 15, 36, 31}, {1, 8, 7}, {12, 19, 18}, {{167, 189}, {154, 196}, {154, 189}}, 0x20, 4},
            {{0, 22, 42, 31}, {5, 9, 7}, {16, 20, 18}, {{169, 143}, {184, 143}, {154, 189}}, 0x20, 4},
            {{0, 15, 31, 42}, {1, 7, 9}, {12, 18, 20}, {{167, 189}, {154, 189}, {184, 143}}, 0x20, 4},
        },
        .prims09 = {
            {{31, 36, 28, 13}, {0, 6, 8, 7}, {11, 17, 19, 18}, {{153, 189}, {152, 196}, {154, 196}, {154, 189}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 31434, 231}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 15, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 60, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 10,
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
        .group0 = { {{19, 19, 12, 0}, 9}, {
            {0, -396, -5310, 0}, {-4886, -442, 2071, 0}, {-2731, -840, 4494, 0},
            {-2089, -423, -4880, 0}, {4886, -442, 2071, 0}, {2089, -423, -4880, 0},
            {-5138, -281, -1369, 0}, {2731, -840, 4494, 0}, {5138, -281, -1369, 0},
        } },
        .group1 = { {{19, 19, 12, 0}, 3}, {
            {-2731, -840, 4494, 0}, {0, -724, 5275, 0}, {2731, -840, 4494, 0},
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
            {{0, 16, 10, 3}, {41, 37, 63}, {0, 0}},
            {{0, 12, 11, 2}, {4, 38, 62}, {0, 0}},
            {{0, 18, 8, 5}, {59, 67, 64}, {0, 0}},
            {{0, 0, 14, 6}, {60, 40, 65}, {0, 0}},
            {{0, 17, 9, 6}, {58, 68, 65}, {0, 0}},
            {{0, 5, 9, 17}, {64, 68, 58}, {0, 0}},
            {{0, 17, 18, 5}, {58, 59, 64}, {0, 0}},
            {{0, 0, 13, 14}, {60, 39, 40}, {0, 0}},
            {{0, 8, 18, 15}, {67, 59, 5}, {0, 0}},
            {{0, 6, 14, 17}, {65, 40, 58}, {0, 0}},
            {{0, 1, 2, 11}, {61, 62, 38}, {0, 0}},
            {{0, 3, 10, 0}, {63, 37, 60}, {0, 0}},
            {{0, 3, 7, 16}, {63, 66, 41}, {0, 0}},
            {{0, 1, 11, 16}, {61, 38, 41}, {0, 0}},
            {{0, 16, 7, 1}, {41, 66, 61}, {0, 0}},
            {{0, 10, 13, 0}, {37, 39, 60}, {0, 0}},
        },
        .prims08 = {
            {{0, 2, 4, 19}, {69, 70, 10}, {72, 73, 21}, {{175, 101}, {154, 91}, {154, 138}}, 0x20, 4},
            {{0, 15, 19, 8}, {5, 10, 71}, {16, 21, 74}, {{169, 143}, {154, 138}, {175, 101}}, 0x20, 4},
            {{0, 19, 4, 8}, {10, 70, 71}, {21, 73, 74}, {{154, 138}, {154, 91}, {175, 101}}, 0x20, 4},
            {{0, 2, 19, 12}, {69, 10, 4}, {72, 21, 15}, {{175, 101}, {154, 138}, {169, 143}}, 0x20, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3282, 821}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 13, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 75, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 9,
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
        .group0 = { {{19, 19, 12, 0}, 15}, {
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
            {{0, 16, 22, 1}, {52, 33, 76}, {0, 0}},
            {{0, 22, 2, 1}, {33, 77, 76}, {0, 0}},
            {{0, 13, 18, 19}, {88, 27, 32}, {0, 0}},
            {{0, 14, 8, 7}, {89, 83, 82}, {0, 0}},
            {{0, 12, 21, 17}, {87, 23, 53}, {0, 0}},
            {{0, 11, 12, 17}, {86, 87, 53}, {0, 0}},
            {{0, 12, 0, 20}, {87, 75, 54}, {0, 0}},
            {{0, 1, 2, 6}, {76, 77, 81}, {0, 0}},
            {{0, 10, 12, 11}, {85, 87, 86}, {0, 0}},
            {{0, 16, 1, 5}, {52, 76, 80}, {0, 0}},
            {{0, 9, 5, 4}, {84, 80, 79}, {0, 0}},
            {{0, 23, 15, 9}, {35, 29, 84}, {0, 0}},
            {{0, 7, 13, 14}, {82, 88, 89}, {0, 0}},
            {{0, 5, 9, 15}, {80, 84, 29}, {0, 0}},
            {{0, 20, 0, 14}, {54, 75, 89}, {0, 0}},
            {{0, 14, 19, 20}, {89, 32, 54}, {0, 0}},
            {{0, 5, 1, 6}, {80, 76, 81}, {0, 0}},
            {{0, 6, 4, 5}, {81, 79, 80}, {0, 0}},
            {{0, 2, 22, 18}, {77, 33, 27}, {0, 0}},
            {{0, 18, 13, 2}, {27, 88, 77}, {0, 0}},
            {{0, 19, 14, 13}, {32, 89, 88}, {0, 0}},
            {{0, 0, 12, 10}, {75, 87, 85}, {0, 0}},
            {{0, 11, 3, 10}, {86, 78, 85}, {0, 0}},
            {{0, 11, 9, 3}, {86, 84, 78}, {0, 0}},
            {{0, 4, 3, 9}, {79, 78, 84}, {0, 0}},
            {{0, 12, 20, 21}, {87, 54, 23}, {0, 0}},
            {{0, 15, 16, 5}, {29, 52, 80}, {0, 0}},
            {{0, 23, 9, 11}, {35, 84, 86}, {0, 0}},
            {{0, 11, 17, 23}, {86, 53, 35}, {0, 0}},
        },
        .prims07 = {
            {{13, 7, 6, 2}, {77, 81, 82, 88}},
            {{8, 14, 0, 10}, {85, 75, 89, 83}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1409, -988, 271}, 0},
    },
    /* node 3: type 1, parent 0, next sibling 4, first child 11, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 90, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 9,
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
        .group0 = { {{19, 19, 12, 0}, 15}, {
            {-3873, -157, 2454, 0}, {4483, 343, -913, 0}, {4064, 218, 2116, 0},
            {-2067, -710, -4033, 0}, {2174, -792, -3961, 0}, {3321, 12, -3165, 0},
            {4505, -686, -530, 0}, {1319, -628, 4349, 0}, {-1941, -558, 4119, 0},
            {35, -296, -4578, 0}, {-4557, -476, 237, 0}, {-3422, -371, -3033, 0},
            {-4582, -65, -210, 0}, {1707, 279, 4249, 0}, {-1569, 187, 4307, 0},
        } },
        .group1 = { {{19, 19, 12, 1}, 6}, {
            {-2399, -824, -4682, 0}, {2523, -919, -4598, 0}, {5229, -796, -615, 0},
            {1531, -729, 5048, 0}, {-2253, -647, 4781, 0}, {-5289, -552, 275, 0},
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
            {{0, 1, 22, 16}, {91, 44, 30}, {0, 0}},
            {{0, 1, 2, 22}, {91, 92, 44}, {0, 0}},
            {{0, 19, 18, 13}, {43, 31, 103}, {0, 0}},
            {{0, 7, 8, 14}, {97, 98, 104}, {0, 0}},
            {{0, 17, 21, 12}, {46, 23, 102}, {0, 0}},
            {{0, 17, 12, 11}, {46, 102, 101}, {0, 0}},
            {{0, 20, 0, 12}, {49, 90, 102}, {0, 0}},
            {{0, 6, 2, 1}, {96, 92, 91}, {0, 0}},
            {{0, 11, 12, 10}, {101, 102, 100}, {0, 0}},
            {{0, 5, 1, 16}, {95, 91, 30}, {0, 0}},
            {{0, 4, 5, 9}, {94, 95, 99}, {0, 0}},
            {{0, 9, 15, 23}, {99, 24, 36}, {0, 0}},
            {{0, 14, 13, 7}, {104, 103, 97}, {0, 0}},
            {{0, 15, 9, 5}, {24, 99, 95}, {0, 0}},
            {{0, 14, 0, 20}, {104, 90, 49}, {0, 0}},
            {{0, 20, 19, 14}, {49, 43, 104}, {0, 0}},
            {{0, 6, 1, 5}, {96, 91, 95}, {0, 0}},
            {{0, 5, 4, 6}, {95, 94, 96}, {0, 0}},
            {{0, 18, 22, 2}, {31, 44, 92}, {0, 0}},
            {{0, 2, 13, 18}, {92, 103, 31}, {0, 0}},
            {{0, 13, 14, 19}, {103, 104, 43}, {0, 0}},
            {{0, 10, 12, 0}, {100, 102, 90}, {0, 0}},
            {{0, 10, 3, 11}, {100, 93, 101}, {0, 0}},
            {{0, 3, 9, 11}, {93, 99, 101}, {0, 0}},
            {{0, 9, 3, 4}, {99, 93, 94}, {0, 0}},
            {{0, 21, 20, 12}, {23, 49, 102}, {0, 0}},
            {{0, 5, 16, 15}, {95, 30, 24}, {0, 0}},
            {{0, 11, 9, 23}, {101, 99, 36}, {0, 0}},
            {{0, 23, 17, 11}, {36, 46, 101}, {0, 0}},
        },
        .prims07 = {
            {{13, 2, 6, 7}, {97, 96, 92, 103}},
            {{8, 10, 0, 14}, {104, 90, 100, 98}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1409, -988, 271}, 0},
    },
    /* node 4: type 1, parent 0, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 111, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[9] = 4},
            .bbox = {
                {-512, -421, -1770, 0}, {512, 1163, 299, 0}, {-512, -421, -1770, 0},
                {512, -421, -1770, 0}, {-512, -421, 299, 0}, {-512, 1163, -1770, 0},
            },
        },
        .vertices = {
            {-512, 668, -1642, 0}, {0, 1163, -1513, 0}, {0, 172, -1770, 0}, {512, 668, -1642, 0},
        },
        .group0 = { {{19, 19, 12, 0}, 3}, {
            {-5323, -140, -62, 0}, {0, 4969, 1914, 0}, {5323, -140, -62, 0},
        } },
        .group1 = { {{19, 19, 12, 0}, 3}, {
            {-4586, -121, -54, 0}, {0, 4281, 1649, 0}, {4586, -121, -54, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 1025), BAG2_COPY_OUT(3, 1027), BAG2_COPY_OUT(2, 1026),
            BAG2_COPY_OUT(0, 1024),
        },
        .copy_in = {
            BAG2_COPY_IN(38, 4), BAG2_COPY_IN(14, 5), BAG2_COPY_IN(39, 6), BAG2_COPY_IN(40, 7),
        },
        .prims09 = {
            {{3, 7, 5, 1}, {112, 34, 57, 113}, {115, 34, 57, 116}, {{205, 196}, {205, 222}, {221, 222}, {221, 196}}, 0x20, 1, {0, 0}},
            {{6, 4, 2, 0}, {111, 55, 55, 56}, {114, 55, 55, 56}, {{221, 196}, {205, 196}, {205, 222}, {221, 222}}, 0x20, 1, {0, 0}},
            {{0, 1, 5, 6}, {56, 34, 112, 111}, {56, 34, 115, 114}, {{205, 222}, {221, 222}, {221, 196}, {205, 196}}, 0x20, 1, {0, 0}},
            {{7, 3, 2, 4}, {55, 55, 113, 57}, {55, 55, 116, 57}, {{221, 222}, {221, 196}, {205, 196}, {205, 222}}, 0x20, 1, {0, 0}},
        },
        .transform = {{3, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1349, -1763}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child 6, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 117, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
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
            {{2, 1, 5, 4}, {114, 115, 115, 114}},
            {{6, 3, 2, 4}, {114, 114, 55, 55}},
            {{6, 7, 0, 3}, {55, 116, 116, 55}},
            {{0, 7, 5, 1}, {115, 115, 116, 116}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 654, -1654}, 0},
    },
    /* node 6: type 1, parent 5, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 117, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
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
        .group0 = { {{19, 19, 12, 0}, 4}, {
            {0, 2121, -4884, 0}, {5325, 3, -19, 0}, {-5325, 3, -19, 0}, {0, -2129, 4881, 0},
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
            {{1, 4, 5, 0}, {117, 115, 116, 118}},
            {{3, 7, 4, 1}, {118, 116, 55, 120}},
            {{2, 0, 5, 6}, {114, 115, 117, 119}},
            {{3, 2, 6, 7}, {55, 114, 119, 120}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 21, -3440}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child 8, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 121, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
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
        .group0 = { {{19, 19, 12, 0}, 1}, {
            {1, 623, 5288, 0},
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
            {{5, 4, 2, 3}, {118, 117, 117, 118}},
            {{7, 0, 1, 6}, {119, 119, 121, 120}},
            {{6, 1, 2, 4}, {117, 117, 119, 119}},
            {{7, 5, 3, 0}, {121, 118, 118, 120}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -4193, -1809}, 0},
    },
    /* node 8: type 1, parent 7, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 122, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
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
        .group0 = { {{19, 19, 12, 0}, 4}, {
            {5323, 122, -1, 0}, {1, 343, 5314, 0}, {-5322, 163, -1, 0}, {0, -61, -5324, 0},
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
            {{7, 0, 1, 4}, {121, 123, 122, 118}},
            {{6, 3, 0, 7}, {118, 122, 125, 117}},
            {{6, 5, 2, 3}, {125, 124, 119, 117}},
            {{5, 4, 1, 2}, {124, 123, 121, 119}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -5151, 474}, 0},
    },
    /* node 9: type 1, parent 8, next sibling -1, first child 10, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 126, .group_count_a = 0, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 4,
            .prim_count = {[7] = 4},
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
        .prims07 = {
            {{7, 6, 2, 3}, {125, 124, 124, 125}},
            {{4, 0, 1, 5}, {123, 123, 122, 122}},
            {{7, 3, 0, 4}, {122, 122, 125, 125}},
            {{6, 5, 1, 2}, {124, 123, 123, 124}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -7950, 294}, 0},
    },
    /* node 10: type 1, parent 9, next sibling -1, first child -1, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 5, .normal_base = 126, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 4,
            .prim_count = {[6] = 4, [7] = 4},
            .bbox = {
                {-1375, -4799, -4695, 0}, {1172, 813, 1003, 0}, {-1375, -4799, -4695, 0},
                {1172, -4799, -4695, 0}, {-1375, -4799, 1003, 0}, {-1375, 813, -4695, 0},
            },
        },
        .vertices = {
            {-102, -4799, -3082, 0}, {1172, -3730, -3775, 0}, {-102, -2662, -4468, 0},
            {-1375, -3730, -3775, 0}, {-102, -4328, -4696, 0},
        },
        .group0 = { {{19, 19, 12, 0}, 5}, {
            {0, -5218, 1060, 0}, {4750, -1412, -1948, 0}, {0, 2241, -4830, 0},
            {-4750, -1412, -1948, 0}, {0, -2898, -4467, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2304, 5), BAG2_COPY_IN(2305, 6), BAG2_COPY_IN(2306, 7),
            BAG2_COPY_IN(2307, 8),
        },
        .prims06 = {
            {{0, 4, 2, 3}, {130, 128, 129}, {0, 0}},
            {{0, 4, 1, 2}, {130, 127, 128}, {0, 0}},
            {{0, 4, 3, 0}, {130, 129, 126}, {0, 0}},
            {{0, 1, 4, 0}, {127, 130, 126}, {0, 0}},
        },
        .prims07 = {
            {{3, 7, 6, 0}, {126, 123, 124, 129}},
            {{1, 0, 6, 5}, {122, 123, 126, 127}},
            {{2, 1, 5, 8}, {125, 122, 127, 128}},
            {{2, 8, 7, 3}, {129, 124, 125, 128}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -6161, -1019}, 0},
    },
    /* node 11: type 1, parent 3, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 131, .group_count_a = 3, .group_count_b = 4, .copy_out_count = 6, .copy_in_count = 6,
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
        .group0 = { {{153, 153, 153, 0}, 11}, {
            {-4340, -558, -3035, 0}, {-906, 408, -5231, 0}, {211, -631, -5283, 0},
            {-4915, -656, 1941, 0}, {-1083, -460, 5193, 0}, {-5216, -211, 1050, 0},
            {-3024, 474, 4357, 0}, {-4004, 1659, -3094, 0}, {-3760, 3715, -645, 0},
            {-5279, -356, -599, 0}, {-4943, -388, -1940, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 9}, {
            {-906, 408, -5231, 0}, {211, -631, -5283, 0}, {2717, -535, 4548, 0},
            {4955, -596, -1858, 0}, {4252, -394, 3181, 0}, {3783, -84, 3747, 0},
            {3866, 177, -3657, 0}, {4902, 1933, -763, 0}, {5278, -557, 435, 0},
        } },
        .group2 = { {{19, 19, 12, 0}, 6}, {
            {211, -631, -5283, 0}, {301, -144, 5314, 0}, {4955, -596, -1858, 0},
            {4252, -394, 3181, 0}, {-5109, -352, 1459, 0}, {-4943, -388, -1940, 0},
        } },
        .group3 = { {{19, 19, 12, 1}, 11}, {
            {-4340, -558, -3035, 0}, {-906, 408, -5231, 0}, {211, -631, -5283, 0},
            {-4915, -656, 1941, 0}, {-1083, -460, 5193, 0}, {-5216, -211, 1050, 0},
            {-3024, 474, 4357, 0}, {-4004, 1659, -3094, 0}, {-3760, 3715, -645, 0},
            {-5279, -356, -599, 0}, {-4943, -388, -1940, 0},
        } },
        .group4 = { {{19, 19, 12, 1}, 10}, {
            {-3023, 486, -4357, 0}, {2576, 396, -4643, 0}, {-3288, -693, -4130, 0},
            {2131, -229, -4874, 0}, {-5135, -835, -1133, 0}, {-906, 408, -5231, 0},
            {3281, 802, 4117, 0}, {-3529, -54, 3987, 0}, {4555, 2751, 188, 0},
            {3866, 177, -3657, 0},
        } },
        .group5 = { {{19, 19, 12, 1}, 9}, {
            {-906, 408, -5231, 0}, {211, -631, -5283, 0}, {2717, -535, 4548, 0},
            {4955, -596, -1858, 0}, {4252, -394, 3181, 0}, {3783, -84, 3747, 0},
            {3866, 177, -3657, 0}, {4902, 1933, -763, 0}, {5278, -557, 435, 0},
        } },
        .group6 = { {{19, 19, 12, 1}, 11}, {
            {-4915, -656, 1941, 0}, {-562, -608, 5260, 0}, {2717, -535, 4548, 0},
            {301, -144, 5314, 0}, {4252, -394, 3181, 0}, {2951, 781, 4363, 0}, {3783, -84, 3747, 0},
            {-1083, -460, 5193, 0}, {-3024, 474, 4357, 0}, {4902, 1933, -763, 0},
            {-2207, -167, 4843, 0},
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
            {{0, 31, 30, 2}, {107, 106, 169}, {0, 0}},
            {{0, 3, 6, 4}, {170, 173, 171}, {0, 0}},
            {{0, 6, 3, 5}, {173, 170, 172}, {0, 0}},
            {{0, 31, 20, 32}, {107, 174, 108}, {0, 0}},
            {{0, 33, 21, 34}, {109, 175, 110}, {0, 0}},
            {{0, 11, 9, 10}, {190, 188, 189}, {0, 0}},
            {{0, 3, 34, 5}, {170, 110, 172}, {0, 0}},
            {{0, 10, 13, 11}, {189, 191, 190}, {0, 0}},
            {{0, 5, 34, 21}, {172, 110, 175}, {0, 0}},
            {{0, 16, 9, 8}, {194, 188, 187}, {0, 0}},
            {{0, 3, 1, 34}, {170, 168, 110}, {0, 0}},
            {{0, 31, 2, 4}, {107, 169, 171}, {0, 0}},
            {{0, 1, 29, 34}, {168, 105, 110}, {0, 0}},
            {{0, 16, 15, 10}, {194, 193, 189}, {0, 0}},
            {{0, 10, 9, 16}, {189, 188, 194}, {0, 0}},
            {{0, 22, 31, 23}, {176, 107, 177}, {0, 0}},
            {{0, 23, 31, 4}, {177, 107, 171}, {0, 0}},
            {{0, 15, 14, 24}, {193, 192, 196}, {0, 0}},
            {{0, 20, 31, 22}, {174, 107, 176}, {0, 0}},
            {{0, 4, 6, 23}, {171, 173, 177}, {0, 0}},
        },
        .prims07 = {
            {{32, 20, 21, 33}, {109, 175, 174, 108}},
            {{3, 4, 2, 1}, {168, 169, 171, 170}},
            {{30, 29, 1, 2}, {169, 168, 105, 106}},
            {{14, 15, 16, 18}, {195, 194, 193, 192}},
            {{11, 27, 8, 9}, {188, 187, 197, 190}},
        },
        .prims08 = {
            {{0, 19, 26, 17}, {164, 165, 162}, {138, 139, 136}, {{131, 83}, {116, 77}, {114, 106}}, 0x20, 4},
            {{0, 27, 28, 8}, {166, 167, 160}, {140, 141, 134}, {{117, 187}, {129, 189}, {113, 126}}, 0x20, 4},
            {{0, 0, 7, 6}, {157, 159, 158}, {131, 133, 132}, {{136, 101}, {140, 186}, {147, 95}}, 0x20, 4},
            {{0, 12, 13, 25}, {181, 182, 186}, {145, 146, 150}, {{227, 110}, {241, 109}, {235, 27}}, 0x20, 3},
            {{0, 7, 12, 23}, {179, 181, 184}, {143, 145, 148}, {{215, 109}, {227, 110}, {217, 10}}, 0x20, 3},
            {{0, 23, 6, 7}, {184, 178, 179}, {148, 142, 143}, {{217, 10}, {208, 17}, {215, 109}}, 0x20, 3},
            {{0, 15, 24, 25}, {183, 185, 186}, {147, 149, 150}, {{248, 20}, {233, 0}, {235, 27}}, 0x20, 3},
            {{0, 0, 28, 7}, {157, 167, 159}, {131, 141, 133}, {{136, 101}, {129, 189}, {140, 186}}, 0x20, 4},
            {{0, 0, 17, 8}, {157, 162, 160}, {131, 136, 134}, {{136, 101}, {114, 106}, {113, 126}}, 0x20, 4},
            {{0, 8, 17, 16}, {160, 162, 161}, {134, 136, 135}, {{113, 126}, {114, 106}, {96, 104}}, 0x20, 4},
            {{0, 8, 28, 0}, {160, 167, 157}, {134, 141, 131}, {{113, 126}, {129, 189}, {136, 101}}, 0x20, 4},
            {{0, 18, 16, 17}, {163, 161, 162}, {137, 135, 136}, {{101, 76}, {96, 104}, {114, 106}}, 0x20, 4},
            {{0, 18, 17, 26}, {163, 162, 165}, {137, 136, 139}, {{101, 76}, {114, 106}, {116, 77}}, 0x20, 4},
            {{0, 0, 6, 19}, {157, 158, 164}, {131, 132, 138}, {{136, 101}, {147, 95}, {131, 83}}, 0x20, 4},
            {{0, 17, 0, 19}, {162, 157, 164}, {136, 131, 138}, {{114, 106}, {136, 101}, {131, 83}}, 0x20, 4},
            {{0, 23, 12, 25}, {184, 181, 186}, {148, 145, 150}, {{217, 10}, {227, 110}, {235, 27}}, 0x20, 3},
            {{0, 25, 13, 10}, {186, 182, 180}, {150, 146, 144}, {{235, 27}, {241, 109}, {247, 47}}, 0x20, 3},
            {{0, 25, 10, 15}, {186, 180, 183}, {150, 144, 147}, {{235, 27}, {247, 47}, {248, 20}}, 0x20, 3},
            {{0, 25, 24, 23}, {186, 185, 184}, {150, 149, 148}, {{235, 27}, {233, 0}, {217, 10}}, 0x20, 3},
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
            .vertex_count = 33, .normal_base = 198, .group_count_a = 4, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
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
        .group1 = { {{19, 19, 12, 0}, 4}, {
            {0, -388, -4571, 0}, {0, -4248, 1732, 0}, {0, -4588, 0, 0}, {0, -1436, 4357, 0},
        } },
        .group2 = { {{19, 19, 12, 0}, 8}, {
            {5034, 1669, 476, 0}, {4009, 3311, -1148, 0}, {-3486, 3332, -2258, 0},
            {3446, 3439, -2157, 0}, {8, 3818, -3711, 0}, {152, 4794, -2312, 0},
            {-4377, 2770, -1236, 0}, {-362, 1463, 5107, 0},
        } },
        .group3 = { {{19, 19, 12, 0}, 16}, {
            {5034, 1669, 476, 0}, {3979, 684, -3472, 0}, {-209, 961, -5233, 0},
            {-4090, 705, -3336, 0}, {-4762, 419, 2345, 0}, {4009, 3311, -1148, 0},
            {-3486, 3332, -2258, 0}, {3446, 3439, -2157, 0}, {8, 3818, -3711, 0},
            {-961, 110, 5236, 0}, {5214, 1065, 174, 0}, {-5277, 685, -188, 0}, {-5283, 635, 191, 0},
            {-4377, 2770, -1236, 0}, {-362, 1463, 5107, 0}, {4265, 571, 3136, 0},
        } },
        .group4 = { {{19, 19, 12, 1}, 16}, {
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
            {{0, 7, 6, 5}, 225, {0, 0}},
            {{0, 3, 2, 1}, 225, {0, 0}},
        },
        .prims01 = {
            {{24, 26, 27, 25}, 223, {0, 0}},
            {{26, 30, 31, 27}, 224, {0, 0}},
            {{3, 1, 24, 25}, 225, {0, 0}},
            {{30, 23, 28, 31}, 226, {0, 0}},
            {{23, 8, 4, 28}, 225, {0, 0}},
            {{5, 4, 8, 7}, 225, {0, 0}},
        },
        .prims04 = {
            {{0, 19, 20, 31}, {212, 213, 221}, {0, 0}, {{214, 223}, {207, 223}, {207, 231}}, 0x00, 2},
            {{0, 8, 23, 30}, {205, 214, 220}, {0, 0}, {{215, 250}, {208, 250}, {207, 231}}, 0x00, 2},
            {{0, 30, 18, 8}, {220, 211, 205}, {0, 0}, {{207, 231}, {214, 223}, {215, 250}}, 0x00, 2},
        },
        .prims05 = {
            {{27, 31, 20, 12}, {209, 213, 221, 218}, {{201, 223}, {207, 223}, {207, 231}, {205, 228}}, 0x00, 2, {0, 0}},
            {{28, 4, 19, 31}, {221, 212, 201, 219}, {{207, 231}, {214, 223}, {215, 250}, {208, 250}}, 0x00, 2, {0, 0}},
            {{10, 11, 5, 6}, {203, 202, 208, 207}, {{215, 250}, {223, 250}, {223, 223}, {214, 223}}, 0x00, 2, {0, 0}},
            {{9, 7, 8, 18}, {211, 205, 204, 206}, {{214, 223}, {215, 250}, {223, 250}, {223, 223}}, 0x00, 2, {0, 0}},
            {{10, 6, 7, 9}, {206, 204, 203, 207}, {{214, 223}, {215, 250}, {223, 250}, {223, 223}}, 0x00, 2, {0, 0}},
            {{11, 19, 4, 5}, {202, 201, 212, 208}, {{223, 250}, {215, 250}, {214, 223}, {223, 223}}, 0x00, 2, {0, 0}},
            {{25, 27, 12, 3}, {200, 209, 218, 216}, {{201, 250}, {201, 223}, {205, 228}, {203, 250}}, 0x00, 2, {0, 0}},
            {{24, 1, 32, 26}, {217, 222, 198, 215}, {{204, 230}, {199, 223}, {200, 250}, {204, 250}}, 0x00, 2, {0, 0}},
            {{12, 17, 2, 3}, {200, 199, 210, 209}, {{201, 250}, {199, 250}, {198, 223}, {201, 223}}, 0x00, 2, {0, 0}},
            {{32, 1, 2, 17}, {210, 199, 198, 222}, {{201, 223}, {201, 250}, {199, 250}, {198, 223}}, 0x00, 2, {0, 0}},
            {{26, 32, 18, 30}, {220, 211, 222, 217}, {{207, 231}, {214, 223}, {199, 223}, {204, 230}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 34, 35, 29}, {155, 152, 234}, {0, 0}},
            {{0, 14, 16, 21}, {229, 231, 232}, {0, 0}},
            {{0, 15, 13, 21}, {230, 228, 232}, {0, 0}},
            {{0, 0, 37, 36}, {227, 154, 153}, {0, 0}},
            {{0, 21, 22, 14}, {232, 233, 229}, {0, 0}},
            {{0, 21, 16, 15}, {232, 231, 230}, {0, 0}},
            {{0, 36, 33, 13}, {153, 151, 228}, {0, 0}},
            {{0, 33, 22, 21}, {151, 233, 232}, {0, 0}},
            {{0, 29, 35, 37}, {234, 152, 154}, {0, 0}},
            {{0, 21, 13, 33}, {232, 228, 151}, {0, 0}},
            {{0, 13, 0, 36}, {228, 227, 153}, {0, 0}},
            {{0, 22, 33, 38}, {233, 151, 156}, {0, 0}},
        },
        .prims08 = {
            {{0, 37, 32, 29}, {191, 266, 265}, {154, 250, 249}, {{196, 175}, {206, 223}, {196, 198}}, 0x20, 1},
            {{0, 34, 12, 20}, {197, 255, 263}, {155, 239, 247}, {{225, 181}, {228, 223}, {219, 223}}, 0x20, 1},
            {{0, 19, 22, 20}, {262, 264, 263}, {246, 248, 247}, {{219, 223}, {223, 201}, {228, 223}}, 0x20, 1},
            {{0, 32, 37, 0}, {266, 191, 251}, {250, 154, 235}, {{206, 223}, {196, 175}, {206, 201}}, 0x20, 1},
            {{0, 14, 22, 19}, {257, 264, 262}, {241, 248, 246}, {{217, 205}, {226, 201}, {219, 223}}, 0x20, 1},
            {{0, 32, 17, 29}, {266, 260, 265}, {250, 244, 249}, {{206, 223}, {198, 223}, {195, 198}}, 0x20, 1},
            {{0, 0, 18, 32}, {251, 261, 266}, {235, 245, 250}, {{206, 201}, {219, 223}, {206, 223}}, 0x20, 1},
            {{0, 29, 12, 34}, {265, 255, 197}, {249, 239, 155}, {{223, 197}, {219, 223}, {216, 180}}, 0x20, 1},
            {{0, 29, 17, 12}, {265, 260, 255}, {249, 244, 239}, {{205, 197}, {206, 223}, {198, 223}}, 0x20, 1},
            {{0, 15, 9, 18}, {258, 252, 261}, {242, 236, 245}, {{226, 206}, {228, 223}, {219, 223}}, 0x20, 1},
            {{0, 11, 14, 19}, {254, 257, 262}, {238, 241, 246}, {{219, 223}, {226, 206}, {228, 223}}, 0x20, 1},
            {{0, 18, 13, 15}, {261, 256, 258}, {245, 240, 242}, {{219, 223}, {217, 205}, {226, 206}}, 0x20, 1},
            {{0, 0, 13, 18}, {251, 256, 261}, {235, 240, 245}, {{206, 201}, {217, 205}, {219, 223}}, 0x20, 1},
            {{0, 20, 38, 34}, {263, 167, 197}, {247, 156, 155}, {{219, 223}, {217, 180}, {222, 180}}, 0x20, 1},
            {{0, 38, 20, 22}, {167, 263, 264}, {156, 247, 248}, {{224, 181}, {219, 223}, {216, 201}}, 0x20, 1},
        },
        .prims09 = {
            {{14, 11, 10, 16}, {259, 253, 254, 257}, {243, 237, 238, 241}, {{206, 205}, {206, 223}, {199, 223}, {200, 205}}, 0x20, 1, {0, 0}},
            {{15, 16, 10, 9}, {252, 253, 259, 258}, {236, 237, 243, 242}, {{206, 223}, {219, 223}, {209, 205}, {206, 207}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {156, -15818, 697}, 0},
    },
    /* node 13: type 1, parent 2, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 267, .group_count_a = 3, .group_count_b = 3, .copy_out_count = 6, .copy_in_count = 6,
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
        .group0 = { {{153, 153, 153, 0}, 11}, {
            {-4340, -558, 3035, 0}, {-906, 408, 5231, 0}, {211, -631, 5283, 0},
            {-4915, -656, -1941, 0}, {-1083, -460, -5193, 0}, {-5216, -211, -1050, 0},
            {-3024, 474, -4357, 0}, {-4004, 1659, 3094, 0}, {-3760, 3715, 645, 0},
            {-5279, -356, 599, 0}, {-4943, -388, 1940, 0},
        } },
        .group1 = { {{19, 19, 12, 0}, 16}, {
            {-3023, 486, 4357, 0}, {2576, 396, 4643, 0}, {-3288, -693, 4130, 0},
            {2131, -229, 4874, 0}, {-5135, -835, 1133, 0}, {-906, 408, 5231, 0},
            {211, -631, 5283, 0}, {301, -144, -5314, 0}, {4955, -596, 1858, 0},
            {4252, -394, -3181, 0}, {3281, 802, -4117, 0}, {-3529, -54, -3987, 0},
            {4555, 2751, -188, 0}, {3866, 177, 3657, 0}, {-5109, -352, -1459, 0},
            {-4943, -388, 1940, 0},
        } },
        .group2 = { {{153, 153, 153, 0}, 9}, {
            {-906, 408, 5231, 0}, {211, -631, 5283, 0}, {2717, -535, -4548, 0},
            {4955, -596, 1858, 0}, {4252, -394, -3181, 0}, {3783, -84, -3747, 0},
            {3866, 177, 3657, 0}, {4902, 1933, 763, 0}, {5278, -557, -435, 0},
        } },
        .group3 = { {{19, 19, 12, 1}, 11}, {
            {-4340, -558, 3035, 0}, {-906, 408, 5231, 0}, {211, -631, 5283, 0},
            {-4915, -656, -1941, 0}, {-1083, -460, -5193, 0}, {-5216, -211, -1050, 0},
            {-3024, 474, -4357, 0}, {-4004, 1659, 3094, 0}, {-3760, 3715, 645, 0},
            {-5279, -356, 599, 0}, {-4943, -388, 1940, 0},
        } },
        .group4 = { {{19, 19, 12, 1}, 9}, {
            {-906, 408, 5231, 0}, {211, -631, 5283, 0}, {2717, -535, -4548, 0},
            {4955, -596, 1858, 0}, {4252, -394, -3181, 0}, {3783, -84, -3747, 0},
            {3866, 177, 3657, 0}, {4902, 1933, 763, 0}, {5278, -557, -435, 0},
        } },
        .group5 = { {{19, 19, 12, 1}, 11}, {
            {-4915, -656, -1941, 0}, {-562, -608, -5260, 0}, {2717, -535, -4548, 0},
            {301, -144, -5314, 0}, {4252, -394, -3181, 0}, {2951, 781, -4363, 0},
            {3783, -84, -3747, 0}, {-1083, -460, -5193, 0}, {-3024, 474, -4357, 0},
            {4902, 1933, 763, 0}, {-2207, -167, -4843, 0},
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
            {{0, 2, 30, 31}, {279, 79, 81}, {0, 0}},
            {{0, 4, 6, 3}, {281, 283, 280}, {0, 0}},
            {{0, 5, 3, 6}, {282, 280, 283}, {0, 0}},
            {{0, 32, 20, 31}, {82, 288, 81}, {0, 0}},
            {{0, 34, 21, 33}, {85, 289, 83}, {0, 0}},
            {{0, 10, 9, 11}, {325, 324, 326}, {0, 0}},
            {{0, 5, 34, 3}, {282, 85, 280}, {0, 0}},
            {{0, 11, 13, 10}, {326, 327, 325}, {0, 0}},
            {{0, 21, 34, 5}, {289, 85, 282}, {0, 0}},
            {{0, 8, 9, 16}, {323, 324, 330}, {0, 0}},
            {{0, 34, 1, 3}, {85, 278, 280}, {0, 0}},
            {{0, 4, 2, 31}, {281, 279, 81}, {0, 0}},
            {{0, 34, 29, 1}, {85, 78, 278}, {0, 0}},
            {{0, 10, 15, 16}, {325, 329, 330}, {0, 0}},
            {{0, 16, 9, 10}, {330, 324, 325}, {0, 0}},
            {{0, 23, 31, 22}, {291, 81, 290}, {0, 0}},
            {{0, 4, 31, 23}, {281, 81, 291}, {0, 0}},
            {{0, 24, 14, 15}, {332, 328, 329}, {0, 0}},
            {{0, 22, 31, 20}, {290, 81, 288}, {0, 0}},
            {{0, 23, 6, 4}, {291, 283, 281}, {0, 0}},
        },
        .prims07 = {
            {{32, 33, 21, 20}, {288, 289, 83, 82}},
            {{3, 1, 2, 4}, {281, 279, 278, 280}},
            {{30, 2, 1, 29}, {78, 278, 279, 79}},
            {{14, 18, 16, 15}, {329, 330, 331, 328}},
            {{11, 9, 8, 27}, {333, 323, 324, 326}},
        },
        .prims08 = {
            {{0, 17, 26, 19}, {308, 311, 310}, {272, 275, 274}, {{114, 106}, {116, 77}, {131, 83}}, 0x20, 4},
            {{0, 8, 28, 27}, {306, 313, 312}, {270, 277, 276}, {{113, 126}, {129, 189}, {117, 187}}, 0x20, 4},
            {{0, 6, 7, 0}, {304, 305, 303}, {268, 269, 267}, {{147, 95}, {140, 186}, {136, 101}}, 0x20, 4},
            {{0, 25, 13, 12}, {322, 318, 317}, {302, 298, 297}, {{235, 27}, {241, 109}, {227, 110}}, 0x20, 3},
            {{0, 23, 12, 7}, {320, 317, 315}, {300, 297, 295}, {{217, 10}, {227, 110}, {215, 109}}, 0x20, 3},
            {{0, 7, 6, 23}, {315, 314, 320}, {295, 294, 300}, {{215, 109}, {208, 17}, {217, 10}}, 0x20, 3},
            {{0, 25, 24, 15}, {322, 321, 319}, {302, 301, 299}, {{235, 27}, {233, 0}, {248, 20}}, 0x20, 3},
            {{0, 7, 28, 0}, {305, 313, 303}, {269, 277, 267}, {{140, 186}, {129, 189}, {136, 101}}, 0x20, 4},
            {{0, 8, 17, 0}, {306, 308, 303}, {270, 272, 267}, {{113, 126}, {114, 106}, {136, 101}}, 0x20, 4},
            {{0, 16, 17, 8}, {307, 308, 306}, {271, 272, 270}, {{96, 104}, {114, 106}, {113, 126}}, 0x20, 4},
            {{0, 0, 28, 8}, {303, 313, 306}, {267, 277, 270}, {{136, 101}, {129, 189}, {113, 126}}, 0x20, 4},
            {{0, 17, 16, 18}, {308, 307, 309}, {272, 271, 273}, {{114, 106}, {96, 104}, {101, 76}}, 0x20, 4},
            {{0, 26, 17, 18}, {311, 308, 309}, {275, 272, 273}, {{116, 77}, {114, 106}, {101, 76}}, 0x20, 4},
            {{0, 19, 6, 0}, {310, 304, 303}, {274, 268, 267}, {{131, 83}, {147, 95}, {136, 101}}, 0x20, 4},
            {{0, 19, 0, 17}, {310, 303, 308}, {274, 267, 272}, {{131, 83}, {136, 101}, {114, 106}}, 0x20, 4},
            {{0, 25, 12, 23}, {322, 317, 320}, {302, 297, 300}, {{235, 27}, {227, 110}, {217, 10}}, 0x20, 3},
            {{0, 10, 13, 25}, {316, 318, 322}, {296, 298, 302}, {{247, 47}, {241, 109}, {235, 27}}, 0x20, 3},
            {{0, 15, 10, 25}, {319, 316, 322}, {299, 296, 302}, {{248, 20}, {247, 47}, {235, 27}}, 0x20, 3},
            {{0, 23, 24, 25}, {320, 321, 322}, {300, 301, 302}, {{217, 10}, {233, 0}, {235, 27}}, 0x20, 3},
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
            .vertex_count = 33, .normal_base = 334, .group_count_a = 4, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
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
        .group1 = { {{19, 19, 12, 0}, 4}, {
            {0, -388, 4571, 0}, {0, -4248, -1732, 0}, {0, -4588, 0, 0}, {0, -1436, -4357, 0},
        } },
        .group2 = { {{19, 19, 12, 0}, 8}, {
            {5034, 1669, -476, 0}, {4009, 3311, 1148, 0}, {-3486, 3332, 2258, 0},
            {3446, 3439, 2157, 0}, {8, 3818, 3711, 0}, {152, 4794, 2312, 0}, {-4377, 2770, 1236, 0},
            {-362, 1463, -5107, 0},
        } },
        .group3 = { {{19, 19, 12, 0}, 16}, {
            {5034, 1669, -476, 0}, {3979, 684, 3472, 0}, {-209, 961, 5233, 0},
            {-4090, 705, 3336, 0}, {-4762, 419, -2345, 0}, {4009, 3311, 1148, 0},
            {-3486, 3332, 2258, 0}, {3446, 3439, 2157, 0}, {8, 3818, 3711, 0},
            {-961, 110, -5236, 0}, {5214, 1065, -174, 0}, {-5277, 685, 188, 0},
            {-5283, 635, -191, 0}, {-4377, 2770, 1236, 0}, {-362, 1463, -5107, 0},
            {4265, 571, -3136, 0},
        } },
        .group4 = { {{19, 19, 12, 1}, 16}, {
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
            {{0, 5, 6, 7}, 361, {0, 0}},
            {{0, 1, 2, 3}, 361, {0, 0}},
        },
        .prims01 = {
            {{24, 25, 27, 26}, 359, {0, 0}},
            {{27, 31, 30, 26}, 360, {0, 0}},
            {{3, 25, 24, 1}, 361, {0, 0}},
            {{31, 28, 23, 30}, 362, {0, 0}},
            {{23, 28, 4, 8}, 361, {0, 0}},
            {{5, 7, 8, 4}, 361, {0, 0}},
        },
        .prims04 = {
            {{0, 31, 20, 19}, {357, 349, 348}, {0, 0}, {{207, 231}, {207, 223}, {214, 223}}, 0x00, 2},
            {{0, 30, 23, 8}, {356, 350, 341}, {0, 0}, {{207, 231}, {208, 250}, {215, 250}}, 0x00, 2},
            {{0, 8, 18, 30}, {341, 347, 356}, {0, 0}, {{215, 250}, {214, 223}, {207, 231}}, 0x00, 2},
        },
        .prims05 = {
            {{27, 12, 20, 31}, {357, 349, 345, 354}, {{207, 231}, {207, 223}, {201, 223}, {205, 228}}, 0x00, 2, {0, 0}},
            {{28, 31, 19, 4}, {337, 348, 357, 355}, {{215, 250}, {214, 223}, {207, 231}, {208, 250}}, 0x00, 2, {0, 0}},
            {{10, 6, 5, 11}, {344, 338, 339, 343}, {{223, 223}, {223, 250}, {215, 250}, {214, 223}}, 0x00, 2, {0, 0}},
            {{9, 18, 8, 7}, {340, 341, 347, 342}, {{223, 250}, {215, 250}, {214, 223}, {223, 223}}, 0x00, 2, {0, 0}},
            {{10, 9, 7, 6}, {339, 340, 342, 343}, {{223, 250}, {215, 250}, {214, 223}, {223, 223}}, 0x00, 2, {0, 0}},
            {{11, 5, 4, 19}, {348, 337, 338, 344}, {{214, 223}, {215, 250}, {223, 250}, {223, 223}}, 0x00, 2, {0, 0}},
            {{25, 3, 12, 27}, {354, 345, 336, 352}, {{205, 228}, {201, 223}, {201, 250}, {203, 250}}, 0x00, 2, {0, 0}},
            {{24, 26, 32, 1}, {334, 358, 353, 351}, {{200, 250}, {199, 223}, {204, 230}, {204, 250}}, 0x00, 2, {0, 0}},
            {{12, 3, 2, 17}, {346, 335, 336, 345}, {{198, 223}, {199, 250}, {201, 250}, {201, 223}}, 0x00, 2, {0, 0}},
            {{32, 17, 2, 1}, {334, 335, 346, 358}, {{199, 250}, {201, 250}, {201, 223}, {198, 223}}, 0x00, 2, {0, 0}},
            {{26, 30, 18, 32}, {358, 347, 356, 353}, {{199, 223}, {214, 223}, {207, 231}, {204, 230}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 29, 35, 34}, {370, 285, 292}, {0, 0}},
            {{0, 21, 16, 14}, {368, 367, 365}, {0, 0}},
            {{0, 21, 13, 15}, {368, 364, 366}, {0, 0}},
            {{0, 36, 37, 0}, {286, 287, 363}, {0, 0}},
            {{0, 14, 22, 21}, {365, 369, 368}, {0, 0}},
            {{0, 15, 16, 21}, {366, 367, 368}, {0, 0}},
            {{0, 13, 33, 36}, {364, 284, 286}, {0, 0}},
            {{0, 21, 22, 33}, {368, 369, 284}, {0, 0}},
            {{0, 37, 35, 29}, {287, 285, 370}, {0, 0}},
            {{0, 33, 13, 21}, {284, 364, 368}, {0, 0}},
            {{0, 36, 0, 13}, {286, 363, 364}, {0, 0}},
            {{0, 38, 33, 22}, {293, 284, 369}, {0, 0}},
        },
        .prims08 = {
            {{0, 29, 32, 37}, {401, 402, 327}, {385, 386, 287}, {{196, 198}, {206, 223}, {196, 175}}, 0x20, 1},
            {{0, 20, 12, 34}, {399, 391, 333}, {383, 375, 292}, {{219, 223}, {228, 223}, {225, 181}}, 0x20, 1},
            {{0, 20, 22, 19}, {399, 400, 398}, {383, 384, 382}, {{228, 223}, {223, 201}, {219, 223}}, 0x20, 1},
            {{0, 0, 37, 32}, {387, 327, 402}, {371, 287, 386}, {{206, 201}, {196, 175}, {206, 223}}, 0x20, 1},
            {{0, 19, 22, 14}, {398, 400, 393}, {382, 384, 377}, {{219, 223}, {226, 201}, {217, 205}}, 0x20, 1},
            {{0, 29, 17, 32}, {401, 396, 402}, {385, 380, 386}, {{195, 198}, {198, 223}, {206, 223}}, 0x20, 1},
            {{0, 32, 18, 0}, {402, 397, 387}, {386, 381, 371}, {{206, 223}, {219, 223}, {206, 201}}, 0x20, 1},
            {{0, 34, 12, 29}, {333, 391, 401}, {292, 375, 385}, {{216, 180}, {219, 223}, {223, 197}}, 0x20, 1},
            {{0, 12, 17, 29}, {391, 396, 401}, {375, 380, 385}, {{198, 223}, {206, 223}, {205, 197}}, 0x20, 1},
            {{0, 18, 9, 15}, {397, 388, 394}, {381, 372, 378}, {{219, 223}, {228, 223}, {226, 206}}, 0x20, 1},
            {{0, 19, 14, 11}, {398, 393, 390}, {382, 377, 374}, {{228, 223}, {226, 206}, {219, 223}}, 0x20, 1},
            {{0, 15, 13, 18}, {394, 392, 397}, {378, 376, 381}, {{226, 206}, {217, 205}, {219, 223}}, 0x20, 1},
            {{0, 18, 13, 0}, {397, 392, 387}, {381, 376, 371}, {{219, 223}, {217, 205}, {206, 201}}, 0x20, 1},
            {{0, 34, 38, 20}, {333, 313, 399}, {292, 293, 383}, {{222, 180}, {217, 180}, {219, 223}}, 0x20, 1},
            {{0, 22, 20, 38}, {400, 399, 313}, {384, 383, 293}, {{216, 201}, {219, 223}, {224, 181}}, 0x20, 1},
        },
        .prims09 = {
            {{14, 16, 10, 11}, {390, 389, 395, 393}, {374, 373, 379, 377}, {{199, 223}, {206, 223}, {206, 205}, {200, 205}}, 0x20, 1, {0, 0}},
            {{15, 9, 10, 16}, {395, 389, 388, 394}, {379, 373, 372, 378}, {{209, 205}, {219, 223}, {206, 223}, {206, 207}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {156, -15818, -697}, 0},
    },
    /* node 15: type 1, parent 1, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 8, .normal_base = 403, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 0,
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
            {0, 1237, -4418, 0}, {0, 1237, -4418, 0}, {0, 3204, 4253, 0}, {0, 2248, 4827, 0},
            {0, 1194, 5189, 0},
        } },
        .group1 = { {{19, 19, 12, 0}, 6}, {
            {0, 1436, -5128, 0}, {0, 2760, 3664, 0}, {0, 1937, 4159, 0}, {0, 3204, 4253, 0},
            {0, 2248, 4827, 0}, {0, 1028, 4471, 0},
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
            {{0, 6, 7, 4}, {406, 407, 406}, {0, 0}, {{155, 60}, {154, 72}, {154, 60}}, 0x00, 4},
        },
        .prims05 = {
            {{4, 3, 5, 6}, {406, 405, 405, 406}, {{155, 60}, {155, 12}, {154, 12}, {154, 60}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 2, 1, 0}, {408, 408, 408}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1697, 201}, 0},
    },
    /* node 16: type 1, parent 15, next sibling 17, first child 23, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 418, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 11,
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
        .group0 = { {{19, 19, 12, 0}, 17}, {
            {3290, 893, -3070, 0}, {726, 3602, -2746, 0}, {1984, 2719, -3117, 0},
            {2444, 1024, -3745, 0}, {-1639, 4074, -1327, 0}, {-1992, 706, -4071, 0},
            {-197, -1926, -4159, 0}, {2158, -3208, -2470, 0}, {4194, 484, -1795, 0},
            {697, 3189, -3223, 0}, {798, -2396, -3829, 0}, {-930, 3324, -3022, 0},
            {3300, -2515, -1957, 0}, {752, 759, -4461, 0}, {4255, -1716, -3, 0},
            {4449, -1114, -111, 0}, {-524, 3188, -3257, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 18}, {
            {3818, 1036, -3564, 0}, {843, 4181, -3188, 0}, {2303, 3156, -3618, 0},
            {2837, 1188, -4346, 0}, {1422, 1651, 4037, 0}, {-1902, 4729, -1540, 0},
            {-2313, 819, -4726, 0}, {-229, -2235, -4827, 0}, {2504, -3723, -2867, 0},
            {4868, 561, -2083, 0}, {809, 3702, -3741, 0}, {927, -2782, -4445, 0},
            {-1080, 3858, -3508, 0}, {3830, -2920, -2272, 0}, {873, 880, -5178, 0},
            {4938, -1992, -4, 0}, {5164, -1293, -129, 0}, {-608, 3700, -3780, 0},
        } },
        .group2 = { {{19, 19, 12, 0}, 8}, {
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
            {{0, 11, 17, 2}, {458, 459, 454}, {0, 0}},
            {{0, 10, 9, 27}, {457, 456, 69}, {0, 0}},
            {{0, 1, 6, 20}, {453, 455, 460}, {0, 0}},
            {{0, 21, 1, 24}, {408, 453, 408}, {0, 0}},
            {{0, 28, 17, 10}, {66, 459, 457}, {0, 0}},
            {{0, 28, 20, 2}, {66, 460, 454}, {0, 0}},
            {{0, 10, 25, 28}, {457, 61, 66}, {0, 0}},
            {{0, 21, 6, 1}, {408, 455, 453}, {0, 0}},
            {{0, 1, 26, 22}, {453, 63, 60}, {0, 0}},
            {{0, 27, 25, 10}, {69, 61, 457}, {0, 0}},
            {{0, 28, 26, 1}, {66, 63, 453}, {0, 0}},
            {{0, 2, 17, 28}, {454, 459, 66}, {0, 0}},
            {{0, 22, 24, 1}, {60, 408, 453}, {0, 0}},
            {{0, 1, 20, 28}, {453, 460, 66}, {0, 0}},
        },
        .prims08 = {
            {{0, 14, 3, 7}, {429, 419, 422}, {447, 436, 440}, {{162, 15}, {198, 9}, {161, 14}}, 0x20, 4},
            {{0, 4, 3, 14}, {420, 419, 429}, {437, 436, 447}, {{196, 46}, {198, 9}, {162, 15}}, 0x20, 4},
            {{0, 12, 0, 4}, {427, 418, 420}, {445, 435, 437}, {{187, 53}, {202, 70}, {196, 46}}, 0x20, 4},
            {{0, 8, 30, 31}, {423, 410, 413}, {441, 406, 407}, {{168, 67}, {155, 61}, {154, 72}}, 0x20, 4},
            {{0, 16, 12, 8}, {431, 427, 423}, {449, 445, 441}, {{189, 67}, {187, 53}, {168, 67}}, 0x20, 4},
            {{0, 0, 12, 16}, {418, 427, 431}, {435, 445, 449}, {{202, 70}, {187, 53}, {189, 67}}, 0x20, 4},
            {{0, 9, 10, 13}, {424, 425, 428}, {442, 443, 446}, {{172, 96}, {193, 99}, {185, 84}}, 0x20, 4},
            {{0, 17, 11, 18}, {432, 426, 433}, {450, 444, 451}, {{202, 82}, {212, 48}, {212, 71}}, 0x20, 4},
            {{0, 8, 19, 30}, {423, 434, 410}, {441, 452, 406}, {{168, 67}, {171, 36}, {155, 60}}, 0x20, 4},
            {{0, 4, 14, 19}, {420, 429, 434}, {437, 447, 452}, {{196, 46}, {162, 15}, {171, 36}}, 0x20, 4},
            {{0, 27, 9, 23}, {69, 424, 70}, {72, 442, 73}, {{175, 101}, {172, 82}, {154, 91}}, 0x20, 4},
            {{0, 8, 13, 16}, {423, 428, 431}, {441, 446, 449}, {{168, 67}, {183, 76}, {189, 67}}, 0x20, 4},
            {{0, 14, 29, 30}, {429, 409, 410}, {447, 405, 406}, {{162, 15}, {155, 12}, {155, 61}}, 0x20, 4},
            {{0, 13, 15, 0}, {428, 430, 418}, {446, 448, 435}, {{185, 84}, {205, 87}, {206, 68}}, 0x20, 4},
            {{0, 0, 16, 13}, {418, 431, 428}, {435, 449, 446}, {{202, 70}, {189, 67}, {183, 76}}, 0x20, 4},
            {{0, 12, 4, 19}, {427, 420, 434}, {445, 437, 452}, {{187, 53}, {196, 46}, {171, 36}}, 0x20, 4},
            {{0, 13, 10, 15}, {428, 425, 430}, {446, 443, 448}, {{185, 84}, {193, 99}, {205, 87}}, 0x20, 4},
            {{0, 4, 11, 5}, {420, 426, 421}, {437, 444, 438}, {{196, 46}, {207, 46}, {204, 36}}, 0x20, 4},
            {{0, 11, 4, 0}, {426, 420, 418}, {444, 437, 435}, {{207, 46}, {196, 46}, {202, 70}}, 0x20, 4},
            {{0, 7, 29, 14}, {422, 409, 429}, {440, 405, 447}, {{161, 14}, {155, 12}, {162, 15}}, 0x20, 4},
            {{0, 8, 9, 13}, {423, 424, 428}, {441, 442, 446}, {{168, 67}, {172, 82}, {183, 76}}, 0x20, 4},
            {{0, 5, 3, 4}, {421, 419, 420}, {438, 436, 437}, {{204, 36}, {198, 9}, {196, 46}}, 0x20, 4},
            {{0, 0, 18, 11}, {418, 433, 426}, {435, 451, 444}, {{200, 68}, {212, 71}, {209, 49}}, 0x20, 4},
            {{0, 15, 18, 0}, {430, 433, 418}, {448, 451, 435}, {{205, 87}, {212, 71}, {206, 68}}, 0x20, 4},
            {{0, 19, 14, 30}, {434, 429, 410}, {452, 447, 406}, {{171, 36}, {162, 15}, {155, 60}}, 0x20, 4},
            {{0, 9, 31, 23}, {424, 413, 70}, {442, 407, 73}, {{172, 82}, {154, 72}, {154, 91}}, 0x20, 4},
            {{0, 31, 9, 8}, {413, 424, 423}, {407, 442, 441}, {{154, 72}, {172, 82}, {168, 67}}, 0x20, 4},
            {{0, 19, 8, 12}, {434, 423, 427}, {452, 441, 445}, {{171, 36}, {168, 67}, {187, 53}}, 0x20, 4},
        },
        .prims09 = {
            {{15, 10, 17, 18}, {433, 432, 425, 430}, {451, 450, 443, 448}, {{212, 71}, {202, 82}, {193, 99}, {205, 87}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 2989, -517}, 0},
    },
    /* node 17: type 1, parent 15, next sibling 18, first child 20, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 462, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 11,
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
        .group0 = { {{19, 19, 12, 0}, 17}, {
            {3818, 1036, 3564, 0}, {843, 4181, 3188, 0}, {2303, 3156, 3618, 0},
            {2837, 1188, 4346, 0}, {-1902, 4729, 1540, 0}, {-2313, 819, 4726, 0},
            {-229, -2235, 4827, 0}, {2504, -3723, 2867, 0}, {4868, 561, 2083, 0},
            {809, 3702, 3741, 0}, {927, -2782, 4445, 0}, {-1080, 3858, 3508, 0},
            {3830, -2920, 2272, 0}, {873, 880, 5178, 0}, {4938, -1992, 4, 0}, {5164, -1293, 129, 0},
            {-608, 3700, 3780, 0},
        } },
        .group1 = { {{153, 153, 153, 0}, 18}, {
            {3818, 1036, 3564, 0}, {843, 4181, 3188, 0}, {2303, 3156, 3618, 0},
            {2837, 1188, 4346, 0}, {1422, 1651, -4037, 0}, {-1902, 4729, 1540, 0},
            {-2313, 819, 4726, 0}, {-229, -2235, 4827, 0}, {2504, -3723, 2867, 0},
            {4868, 561, 2083, 0}, {809, 3702, 3741, 0}, {927, -2782, 4445, 0},
            {-1080, 3858, 3508, 0}, {3830, -2920, 2272, 0}, {873, 880, 5178, 0},
            {4938, -1992, 4, 0}, {5164, -1293, 129, 0}, {-608, 3700, 3780, 0},
        } },
        .group2 = { {{19, 19, 12, 0}, 8}, {
            {743, -458, -5253, 0}, {5006, -1772, -394, 0}, {1651, 1916, -4686, 0},
            {1356, -266, 5142, 0}, {4459, -2085, 2030, 0}, {5062, -1605, -391, 0},
            {4938, -1991, 4, 0}, {3064, -987, -4241, 0},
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
            {{0, 2, 17, 11}, {498, 503, 502}, {0, 0}},
            {{0, 27, 9, 10}, {71, 500, 501}, {0, 0}},
            {{0, 20, 6, 1}, {504, 499, 497}, {0, 0}},
            {{0, 24, 1, 21}, {408, 497, 408}, {0, 0}},
            {{0, 10, 17, 28}, {501, 503, 68}, {0, 0}},
            {{0, 2, 20, 28}, {498, 504, 68}, {0, 0}},
            {{0, 28, 25, 10}, {68, 64, 501}, {0, 0}},
            {{0, 1, 6, 21}, {497, 499, 408}, {0, 0}},
            {{0, 1, 24, 22}, {497, 408, 60}, {0, 0}},
            {{0, 10, 25, 27}, {501, 64, 71}, {0, 0}},
            {{0, 28, 20, 1}, {68, 504, 497}, {0, 0}},
            {{0, 28, 17, 2}, {68, 503, 498}, {0, 0}},
            {{0, 1, 26, 28}, {497, 65, 68}, {0, 0}},
            {{0, 22, 26, 1}, {60, 65, 497}, {0, 0}},
        },
        .prims08 = {
            {{0, 7, 3, 14}, {466, 463, 473}, {484, 480, 491}, {{161, 14}, {198, 9}, {162, 15}}, 0x20, 4},
            {{0, 14, 3, 4}, {473, 463, 464}, {491, 480, 481}, {{162, 15}, {198, 9}, {196, 46}}, 0x20, 4},
            {{0, 4, 0, 12}, {464, 462, 471}, {481, 479, 489}, {{196, 46}, {202, 70}, {187, 53}}, 0x20, 4},
            {{0, 31, 30, 8}, {413, 412, 467}, {407, 406, 485}, {{154, 72}, {155, 61}, {168, 67}}, 0x20, 4},
            {{0, 8, 12, 16}, {467, 471, 475}, {485, 489, 493}, {{168, 67}, {187, 53}, {189, 67}}, 0x20, 4},
            {{0, 16, 12, 0}, {475, 471, 462}, {493, 489, 479}, {{189, 67}, {187, 53}, {202, 70}}, 0x20, 4},
            {{0, 13, 10, 9}, {472, 469, 468}, {490, 487, 486}, {{185, 84}, {193, 99}, {172, 96}}, 0x20, 4},
            {{0, 18, 11, 17}, {477, 470, 476}, {495, 488, 494}, {{212, 71}, {212, 48}, {202, 82}}, 0x20, 4},
            {{0, 30, 19, 8}, {412, 478, 467}, {406, 496, 485}, {{155, 60}, {171, 36}, {168, 67}}, 0x20, 4},
            {{0, 19, 14, 4}, {478, 473, 464}, {496, 491, 481}, {{171, 36}, {162, 15}, {196, 46}}, 0x20, 4},
            {{0, 23, 9, 27}, {70, 468, 71}, {73, 486, 74}, {{154, 91}, {172, 82}, {175, 101}}, 0x20, 4},
            {{0, 16, 13, 8}, {475, 472, 467}, {493, 490, 485}, {{189, 67}, {183, 76}, {168, 67}}, 0x20, 4},
            {{0, 30, 29, 14}, {412, 411, 473}, {406, 405, 491}, {{155, 61}, {155, 12}, {162, 15}}, 0x20, 4},
            {{0, 0, 15, 13}, {462, 474, 472}, {479, 492, 490}, {{206, 68}, {205, 87}, {185, 84}}, 0x20, 4},
            {{0, 13, 16, 0}, {472, 475, 462}, {490, 493, 479}, {{183, 76}, {189, 67}, {202, 70}}, 0x20, 4},
            {{0, 19, 4, 12}, {478, 464, 471}, {496, 481, 489}, {{171, 36}, {196, 46}, {187, 53}}, 0x20, 4},
            {{0, 15, 10, 13}, {474, 469, 472}, {492, 487, 490}, {{205, 87}, {193, 99}, {185, 84}}, 0x20, 4},
            {{0, 5, 11, 4}, {465, 470, 464}, {482, 488, 481}, {{204, 36}, {207, 46}, {196, 46}}, 0x20, 4},
            {{0, 0, 4, 11}, {462, 464, 470}, {479, 481, 488}, {{202, 70}, {196, 46}, {207, 46}}, 0x20, 4},
            {{0, 14, 29, 7}, {473, 411, 466}, {491, 405, 484}, {{162, 15}, {155, 12}, {161, 14}}, 0x20, 4},
            {{0, 13, 9, 8}, {472, 468, 467}, {490, 486, 485}, {{183, 76}, {172, 82}, {168, 67}}, 0x20, 4},
            {{0, 4, 3, 5}, {464, 463, 465}, {481, 480, 482}, {{196, 46}, {198, 9}, {204, 36}}, 0x20, 4},
            {{0, 11, 18, 0}, {470, 477, 462}, {488, 495, 479}, {{209, 49}, {212, 71}, {200, 68}}, 0x20, 4},
            {{0, 0, 18, 15}, {462, 477, 474}, {479, 495, 492}, {{206, 68}, {212, 71}, {205, 87}}, 0x20, 4},
            {{0, 30, 14, 19}, {412, 473, 478}, {406, 491, 496}, {{155, 60}, {162, 15}, {171, 36}}, 0x20, 4},
            {{0, 23, 31, 9}, {70, 413, 468}, {73, 407, 486}, {{154, 91}, {154, 72}, {172, 82}}, 0x20, 4},
            {{0, 8, 9, 31}, {467, 468, 413}, {485, 486, 407}, {{168, 67}, {172, 82}, {154, 72}}, 0x20, 4},
            {{0, 12, 8, 19}, {471, 467, 478}, {489, 485, 496}, {{187, 53}, {168, 67}, {171, 36}}, 0x20, 4},
        },
        .prims09 = {
            {{15, 18, 17, 10}, {469, 476, 477, 474}, {487, 494, 495, 492}, {{193, 99}, {202, 82}, {212, 71}, {205, 87}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2989, -517}, 0},
    },
    /* node 18: type 1, parent 15, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 506, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 10,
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
        .group2 = { {{19, 19, 12, 0}, 6}, {
            {-4108, 3310, 721, 0}, {4108, 3310, 721, 0}, {2677, 3049, -3448, 0},
            {1823, 4878, -1110, 0}, {-1824, 4878, -1110, 0}, {-2677, 3049, -3448, 0},
        } },
        .group3 = { {{153, 153, 153, 0}, 6}, {
            {-3539, 2852, 621, 0}, {3539, 2852, 621, 0}, {2307, 2627, -2970, 0},
            {1571, 4203, -956, 0}, {-1571, 4203, -956, 0}, {-2307, 2627, -2970, 0},
        } },
        .group4 = { {{247, 132, 43, 0}, 3}, {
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
            {{0, 5, 12, 6}, {511, 516, 512}, {524, 529, 525}, {{182, 225}, {174, 227}, {180, 252}}, 0x20, 4},
            {{0, 15, 24, 11}, {505, 417, 515}, {484, 405, 528}, {{197, 251}, {197, 254}, {188, 229}}, 0x20, 4},
            {{0, 5, 15, 11}, {511, 505, 515}, {524, 484, 528}, {{182, 225}, {197, 251}, {188, 229}}, 0x20, 4},
            {{0, 13, 17, 7}, {517, 415, 513}, {530, 404, 526}, {{166, 232}, {166, 254}, {173, 254}}, 0x20, 4},
            {{0, 14, 16, 13}, {518, 414, 517}, {531, 403, 530}, {{173, 254}, {166, 254}, {166, 232}}, 0x20, 4},
            {{0, 24, 4, 11}, {417, 510, 515}, {405, 523, 528}, {{197, 254}, {191, 231}, {188, 229}}, 0x20, 4},
            {{0, 5, 6, 15}, {511, 512, 505}, {524, 525, 484}, {{182, 225}, {180, 252}, {197, 251}}, 0x20, 4},
            {{0, 10, 22, 0}, {514, 461, 506}, {527, 440, 519}, {{188, 229}, {197, 251}, {182, 225}}, 0x20, 4},
            {{0, 10, 23, 22}, {514, 416, 461}, {527, 405, 440}, {{188, 229}, {197, 254}, {197, 251}}, 0x20, 4},
            {{0, 10, 3, 23}, {514, 509, 416}, {527, 522, 405}, {{188, 229}, {191, 231}, {197, 254}}, 0x20, 4},
            {{0, 22, 1, 0}, {461, 507, 506}, {440, 520, 519}, {{197, 251}, {180, 252}, {182, 225}}, 0x20, 4},
            {{0, 1, 2, 0}, {507, 508, 506}, {520, 521, 519}, {{180, 252}, {174, 227}, {182, 225}}, 0x20, 4},
            {{0, 16, 17, 13}, {414, 415, 517}, {403, 404, 530}, {{167, 254}, {166, 254}, {166, 232}}, 0x20, 4},
            {{0, 18, 15, 6}, {463, 466, 533}, {480, 484, 539}, {{198, 3}, {161, 6}, {180, 13}}, 0x20, 4},
            {{0, 7, 6, 12}, {513, 512, 516}, {526, 525, 529}, {{173, 254}, {180, 252}, {174, 227}}, 0x20, 4},
            {{0, 7, 12, 13}, {513, 516, 517}, {526, 529, 530}, {{173, 254}, {174, 227}, {166, 232}}, 0x20, 4},
            {{0, 2, 1, 14}, {508, 507, 518}, {521, 520, 531}, {{174, 227}, {180, 252}, {173, 254}}, 0x20, 4},
            {{0, 14, 13, 2}, {518, 517, 508}, {531, 530, 521}, {{173, 254}, {166, 232}, {174, 227}}, 0x20, 4},
            {{0, 8, 18, 6}, {535, 463, 533}, {541, 480, 539}, {{200, 11}, {198, 3}, {180, 13}}, 0x20, 4},
            {{0, 8, 6, 7}, {535, 533, 534}, {541, 539, 540}, {{200, 11}, {180, 13}, {182, 20}}, 0x20, 4},
            {{0, 19, 8, 7}, {499, 535, 534}, {483, 541, 540}, {{211, 14}, {200, 11}, {182, 20}}, 0x20, 4},
            {{0, 20, 1, 22}, {419, 532, 422}, {436, 538, 440}, {{198, 3}, {180, 13}, {161, 6}}, 0x20, 4},
            {{0, 9, 14, 1}, {536, 537, 532}, {542, 543, 538}, {{200, 11}, {182, 20}, {180, 13}}, 0x20, 4},
            {{0, 21, 16, 14}, {455, 408, 537}, {439, 403, 543}, {{211, 14}, {191, 26}, {182, 20}}, 0x20, 4},
            {{0, 1, 20, 9}, {532, 419, 536}, {538, 436, 542}, {{180, 13}, {198, 3}, {200, 11}}, 0x20, 4},
            {{0, 7, 17, 19}, {534, 408, 499}, {540, 404, 483}, {{182, 20}, {191, 26}, {211, 14}}, 0x20, 4},
            {{0, 14, 9, 21}, {537, 536, 455}, {543, 542, 439}, {{182, 20}, {200, 11}, {211, 14}}, 0x20, 4},
        },
        .prims09 = {
            {{24, 23, 3, 4}, {510, 509, 416, 417}, {523, 522, 405, 405}, {{191, 231}, {196, 231}, {197, 254}, {196, 254}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 5205, -1064}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 174, .normal_base = 547, .group_count_a = 17, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 9,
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
        .group0 = { {{247, 132, 43, 0}, 58}, {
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
        .group1 = { {{19, 19, 12, 0}, 63}, {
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
        .group2 = { {{255, 170, 139, 0}, 18}, {
            {-3038, -2647, -739, 0}, {-2764, -2779, -1188, 0}, {-2544, -3198, 281, 0},
            {1184, 17, 3921, 0}, {1106, -3925, 390, 0}, {-1106, -3925, 390, 0},
            {-1655, -1539, 3416, 0}, {-1184, 17, 3921, 0}, {-2263, -1082, 3238, 0},
            {-2823, -2705, -1221, 0}, {1655, -1539, 3416, 0}, {2263, -1082, 3238, 0},
            {3038, -2647, -739, 0}, {2823, -2705, -1221, 0}, {2764, -2779, -1188, 0},
            {0, -560, 4058, 0}, {0, -215, 4090, 0}, {2544, -3198, 281, 0},
        } },
        .group3 = { {{255, 170, 139, 0}, 40}, {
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
        .group4 = { {{247, 131, 43, 0}, 32}, {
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
        .group5 = { {{19, 19, 12, 0}, 16}, {
            {-39, -617, -5289, 0}, {-2771, 4524, -459, 0}, {-2226, 3015, -3783, 0},
            {2771, 4524, -459, 0}, {-4570, -1148, -2480, 0}, {700, 832, -5213, 0},
            {-1121, 1756, -4900, 0}, {2226, 3015, -3783, 0}, {2707, 4493, 919, 0},
            {4570, -1148, -2480, 0}, {-700, 832, -5213, 0}, {1121, 1756, -4900, 0},
            {39, -617, -5289, 0}, {-2707, 4493, 919, 0}, {2819, 4144, -1799, 0},
            {-2819, 4144, -1799, 0},
        } },
        .group6 = { {{19, 19, 12, 0}, 14}, {
            {-3141, 473, 3310, 0}, {-4123, 55, 2011, 0}, {-3686, -1300, 2402, 0},
            {-2975, 1762, 3015, 0}, {2026, 2188, 3486, 0}, {3686, -1300, 2402, 0},
            {-2026, 2188, 3486, 0}, {3141, 473, 3310, 0}, {4123, 55, 2011, 0},
            {2975, 1762, 3015, 0}, {-4255, 744, 1546, 0}, {4255, 744, 1546, 0},
            {-4338, -532, 1393, 0}, {4338, -532, 1393, 0},
        } },
        .group7 = { {{153, 153, 153, 0}, 14}, {
            {-3141, 473, 3310, 0}, {-4123, 55, 2011, 0}, {-3686, -1300, 2402, 0},
            {-2975, 1762, 3015, 0}, {2026, 2188, 3486, 0}, {3686, -1300, 2402, 0},
            {-2026, 2188, 3486, 0}, {3141, 473, 3310, 0}, {4123, 55, 2011, 0},
            {2975, 1762, 3015, 0}, {-4255, 744, 1546, 0}, {4255, 744, 1546, 0},
            {-4338, -532, 1393, 0}, {4338, -532, 1393, 0},
        } },
        .group8 = { {{19, 19, 12, 0}, 16}, {
            {-4143, -864, 3231, 0}, {4143, -864, 3231, 0}, {2802, 301, 4518, 0},
            {-4005, 1460, 3191, 0}, {-4523, -470, 2771, 0}, {4523, -470, 2771, 0},
            {-4850, -1520, 1587, 0}, {4850, -1520, 1587, 0}, {-2802, 301, 4518, 0},
            {4005, 1460, 3191, 0}, {-2500, 2572, 3936, 0}, {2500, 2572, 3936, 0},
            {-4938, 863, 1795, 0}, {4938, 863, 1795, 0}, {-5229, -796, 613, 0},
            {5229, -796, 613, 0},
        } },
        .group9 = { {{153, 153, 153, 0}, 16}, {
            {-4143, -864, 3231, 0}, {4143, -864, 3231, 0}, {2802, 301, 4518, 0},
            {-4005, 1460, 3191, 0}, {-4523, -470, 2771, 0}, {4523, -470, 2771, 0},
            {-4850, -1520, 1587, 0}, {4850, -1520, 1587, 0}, {-2802, 301, 4518, 0},
            {4005, 1460, 3191, 0}, {-2500, 2572, 3936, 0}, {2500, 2572, 3936, 0},
            {-4938, 863, 1795, 0}, {4938, 863, 1795, 0}, {-5229, -796, 613, 0},
            {5229, -796, 613, 0},
        } },
        .group10 = { {{255, 170, 139, 0}, 16}, {
            {-3187, -664, 2485, 0}, {2298, -1686, 2942, 0}, {2578, -1318, 2897, 0},
            {-1909, -368, 3605, 0}, {-2298, -1686, 2942, 0}, {1943, -580, 3559, 0},
            {1909, -368, 3605, 0}, {3187, -664, 2485, 0}, {-1943, -580, 3559, 0},
            {-2578, -1318, 2897, 0}, {2155, 231, 3475, 0}, {-3081, 1123, 2454, 0},
            {-3479, -361, 2132, 0}, {3479, -361, 2132, 0}, {-2155, 231, 3475, 0},
            {3081, 1123, 2454, 0},
        } },
        .group11 = { {{127, 127, 127, 0}, 16}, {
            {-3187, -664, 2485, 0}, {2298, -1686, 2942, 0}, {2578, -1318, 2897, 0},
            {-1909, -368, 3605, 0}, {-2298, -1686, 2942, 0}, {1943, -580, 3559, 0},
            {1909, -368, 3605, 0}, {3187, -664, 2485, 0}, {-1943, -580, 3559, 0},
            {-2578, -1318, 2897, 0}, {2155, 231, 3475, 0}, {-3081, 1123, 2454, 0},
            {-3479, -361, 2132, 0}, {3479, -361, 2132, 0}, {-2155, 231, 3475, 0},
            {3081, 1123, 2454, 0},
        } },
        .group12 = { {{255, 170, 139, 0}, 16}, {
            {-2556, -1968, 2525, 0}, {-1625, -2341, 2942, 0}, {-1655, -1539, 3416, 0},
            {-2263, -1082, 3238, 0}, {-2007, -1341, 3309, 0}, {1655, -1539, 3416, 0},
            {1184, -2169, 3267, 0}, {2263, -1082, 3238, 0}, {2007, -1341, 3309, 0},
            {1312, -1333, 3644, 0}, {2556, -1968, 2525, 0}, {1625, -2341, 2942, 0},
            {0, -3434, 2233, 0}, {0, -2018, 3564, 0}, {-1184, -2169, 3267, 0},
            {-1312, -1333, 3644, 0},
        } },
        .group13 = { {{127, 127, 127, 0}, 16}, {
            {-2556, -1968, 2525, 0}, {-1625, -2341, 2942, 0}, {-1655, -1539, 3416, 0},
            {-2263, -1082, 3238, 0}, {-2007, -1341, 3309, 0}, {1655, -1539, 3416, 0},
            {1184, -2169, 3267, 0}, {2263, -1082, 3238, 0}, {2007, -1341, 3309, 0},
            {1312, -1333, 3644, 0}, {2556, -1968, 2525, 0}, {1625, -2341, 2942, 0},
            {0, -3434, 2233, 0}, {0, -2018, 3564, 0}, {-1184, -2169, 3267, 0},
            {-1312, -1333, 3644, 0},
        } },
        .group14 = { {{19, 19, 12, 0}, 10}, {
            {0, 1565, 5090, 0}, {0, -731, 5274, 0}, {2802, 301, 4518, 0}, {-2802, 301, 4518, 0},
            {0, 3122, 4314, 0}, {-2500, 2572, 3936, 0}, {2500, 2572, 3936, 0},
            {-1902, -682, 4927, 0}, {1902, -682, 4927, 0}, {0, -1776, 5020, 0},
        } },
        .group15 = { {{153, 153, 153, 0}, 10}, {
            {0, 1565, 5090, 0}, {0, -731, 5274, 0}, {2802, 301, 4518, 0}, {-2802, 301, 4518, 0},
            {0, 3122, 4314, 0}, {-2500, 2572, 3936, 0}, {2500, 2572, 3936, 0},
            {-1902, -682, 4927, 0}, {1902, -682, 4927, 0}, {0, -1776, 5020, 0},
        } },
        .group16 = { {{19, 19, 12, 0}, 22}, {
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
            {{0, 138, 34, 182}, {600, 569, 546}, {0, 0}},
            {{0, 27, 137, 123}, {606, 637, 634}, {0, 0}},
            {{0, 63, 174, 31}, {677, 506, 669}, {0, 0}},
            {{0, 104, 102, 119}, {681, 680, 682}, {0, 0}},
            {{0, 119, 175, 104}, {682, 511, 681}, {0, 0}},
            {{0, 31, 19, 63}, {669, 668, 677}, {0, 0}},
            {{0, 19, 62, 61}, {605, 615, 614}, {0, 0}},
            {{0, 100, 103, 102}, {624, 626, 625}, {0, 0}},
            {{0, 96, 120, 99}, {705, 713, 707}, {0, 0}},
            {{0, 18, 121, 59}, {686, 714, 698}, {0, 0}},
            {{0, 145, 139, 112}, {603, 601, 595}, {0, 0}},
            {{0, 113, 86, 144}, {596, 586, 602}, {0, 0}},
            {{0, 112, 139, 38}, {595, 601, 571}, {0, 0}},
            {{0, 112, 113, 145}, {595, 596, 603}, {0, 0}},
            {{0, 146, 113, 112}, {757, 753, 752}, {0, 0}},
            {{0, 24, 25, 53}, {733, 734, 741}, {0, 0}},
            {{0, 156, 158, 33}, {650, 652, 608}, {0, 0}},
            {{0, 110, 105, 111}, {769, 767, 770}, {0, 0}},
            {{0, 108, 137, 103}, {628, 637, 626}, {0, 0}},
            {{0, 119, 45, 95}, {599, 573, 593}, {0, 0}},
            {{0, 117, 182, 109}, {598, 546, 594}, {0, 0}},
            {{0, 109, 91, 88}, {594, 590, 587}, {0, 0}},
            {{0, 83, 43, 81}, {747, 739, 745}, {0, 0}},
            {{0, 61, 63, 19}, {700, 701, 687}, {0, 0}},
            {{0, 85, 80, 95}, {748, 744, 751}, {0, 0}},
            {{0, 93, 95, 80}, {591, 593, 581}, {0, 0}},
            {{0, 66, 27, 123}, {617, 606, 634}, {0, 0}},
            {{0, 117, 95, 45}, {755, 751, 740}, {0, 0}},
            {{0, 110, 143, 141}, {629, 642, 640}, {0, 0}},
            {{0, 115, 108, 105}, {631, 628, 627}, {0, 0}},
            {{0, 33, 158, 148}, {608, 652, 644}, {0, 0}},
            {{0, 161, 131, 143}, {655, 636, 642}, {0, 0}},
            {{0, 141, 46, 115}, {640, 612, 631}, {0, 0}},
            {{0, 131, 141, 143}, {636, 640, 642}, {0, 0}},
            {{0, 8, 49, 24}, {553, 574, 563}, {0, 0}},
            {{0, 154, 159, 122}, {648, 653, 633}, {0, 0}},
            {{0, 92, 96, 35}, {704, 705, 690}, {0, 0}},
            {{0, 103, 105, 108}, {626, 627, 628}, {0, 0}},
            {{0, 86, 116, 117}, {586, 597, 598}, {0, 0}},
            {{0, 93, 182, 181}, {591, 546, 545}, {0, 0}},
            {{0, 181, 119, 93}, {545, 599, 591}, {0, 0}},
            {{0, 89, 117, 109}, {588, 598, 594}, {0, 0}},
            {{0, 16, 17, 2}, {560, 561, 548}, {0, 0}},
            {{0, 88, 91, 37}, {587, 590, 570}, {0, 0}},
            {{0, 182, 34, 29}, {546, 569, 567}, {0, 0}},
            {{0, 37, 38, 88}, {570, 571, 587}, {0, 0}},
            {{0, 58, 133, 124}, {697, 718, 715}, {0, 0}},
            {{0, 162, 71, 153}, {656, 621, 647}, {0, 0}},
            {{0, 133, 58, 59}, {718, 697, 698}, {0, 0}},
            {{0, 133, 59, 135}, {718, 698, 719}, {0, 0}},
            {{0, 172, 171, 135}, {724, 723, 719}, {0, 0}},
            {{0, 88, 38, 139}, {587, 571, 601}, {0, 0}},
            {{0, 38, 37, 43}, {571, 570, 572}, {0, 0}},
            {{0, 139, 90, 88}, {601, 589, 587}, {0, 0}},
            {{0, 125, 58, 124}, {684, 675, 683}, {0, 0}},
            {{0, 67, 142, 68}, {764, 772, 765}, {0, 0}},
            {{0, 55, 59, 58}, {674, 676, 675}, {0, 0}},
            {{0, 55, 58, 125}, {674, 675, 684}, {0, 0}},
            {{0, 43, 37, 81}, {572, 570, 582}, {0, 0}},
            {{0, 79, 84, 91}, {580, 584, 590}, {0, 0}},
            {{0, 38, 43, 112}, {571, 572, 595}, {0, 0}},
            {{0, 121, 30, 130}, {714, 688, 716}, {0, 0}},
            {{0, 130, 59, 121}, {716, 698, 714}, {0, 0}},
            {{0, 59, 60, 18}, {698, 699, 686}, {0, 0}},
            {{0, 91, 84, 37}, {590, 584, 570}, {0, 0}},
            {{0, 62, 166, 151}, {615, 660, 645}, {0, 0}},
            {{0, 32, 61, 18}, {689, 700, 686}, {0, 0}},
            {{0, 37, 84, 81}, {570, 584, 582}, {0, 0}},
            {{0, 32, 18, 47}, {689, 686, 693}, {0, 0}},
            {{0, 121, 151, 30}, {714, 721, 688}, {0, 0}},
            {{0, 79, 91, 109}, {580, 590, 594}, {0, 0}},
            {{0, 173, 50, 75}, {725, 695, 703}, {0, 0}},
            {{0, 54, 59, 130}, {696, 698, 716}, {0, 0}},
            {{0, 155, 114, 122}, {649, 630, 633}, {0, 0}},
            {{0, 32, 47, 48}, {689, 693, 694}, {0, 0}},
            {{0, 84, 79, 81}, {584, 580, 582}, {0, 0}},
            {{0, 142, 69, 56}, {772, 766, 761}, {0, 0}},
            {{0, 86, 113, 146}, {749, 753, 757}, {0, 0}},
            {{0, 160, 127, 156}, {654, 635, 650}, {0, 0}},
            {{0, 145, 90, 139}, {603, 589, 601}, {0, 0}},
            {{0, 48, 176, 32}, {673, 509, 670}, {0, 0}},
            {{0, 32, 176, 177}, {670, 509, 514}, {0, 0}},
            {{0, 57, 74, 31}, {578, 579, 568}, {0, 0}},
            {{0, 174, 178, 31}, {506, 508, 669}, {0, 0}},
            {{0, 177, 174, 63}, {514, 506, 677}, {0, 0}},
            {{0, 177, 63, 32}, {514, 677, 670}, {0, 0}},
            {{0, 43, 83, 146}, {739, 747, 757}, {0, 0}},
            {{0, 63, 61, 32}, {701, 700, 689}, {0, 0}},
            {{0, 146, 83, 82}, {604, 583, 583}, {0, 0}},
            {{0, 25, 52, 51}, {564, 576, 575}, {0, 0}},
            {{0, 64, 169, 166}, {616, 663, 660}, {0, 0}},
            {{0, 112, 43, 146}, {752, 739, 757}, {0, 0}},
            {{0, 64, 166, 62}, {616, 660, 615}, {0, 0}},
            {{0, 151, 61, 62}, {645, 614, 615}, {0, 0}},
            {{0, 96, 39, 35}, {705, 691, 690}, {0, 0}},
            {{0, 24, 49, 52}, {563, 574, 576}, {0, 0}},
            {{0, 124, 35, 39}, {715, 690, 691}, {0, 0}},
            {{0, 116, 86, 146}, {754, 749, 757}, {0, 0}},
            {{0, 56, 69, 33}, {926, 930, 922}, {0, 0}},
            {{0, 142, 56, 68}, {772, 761, 765}, {0, 0}},
            {{0, 81, 79, 80}, {582, 580, 581}, {0, 0}},
            {{0, 20, 65, 68}, {919, 928, 929}, {0, 0}},
            {{0, 160, 142, 131}, {654, 641, 636}, {0, 0}},
            {{0, 146, 82, 87}, {757, 746, 750}, {0, 0}},
            {{0, 142, 160, 69}, {641, 654, 619}, {0, 0}},
            {{0, 156, 69, 160}, {650, 619, 654}, {0, 0}},
            {{0, 1, 2, 17}, {547, 548, 561}, {0, 0}},
            {{0, 1, 17, 22}, {547, 561, 562}, {0, 0}},
            {{0, 11, 53, 28}, {732, 741, 736}, {0, 0}},
            {{0, 13, 29, 51}, {557, 567, 575}, {0, 0}},
            {{0, 57, 9, 29}, {742, 730, 737}, {0, 0}},
            {{0, 11, 4, 53}, {732, 728, 741}, {0, 0}},
            {{0, 2, 1, 3}, {548, 547, 549}, {0, 0}},
            {{0, 53, 10, 28}, {741, 731, 736}, {0, 0}},
            {{0, 117, 138, 182}, {598, 600, 546}, {0, 0}},
            {{0, 53, 26, 24}, {741, 735, 733}, {0, 0}},
            {{0, 53, 4, 5}, {577, 550, 550}, {0, 0}},
            {{0, 53, 5, 26}, {741, 729, 735}, {0, 0}},
            {{0, 52, 49, 14}, {576, 574, 558}, {0, 0}},
            {{0, 53, 25, 10}, {741, 734, 731}, {0, 0}},
            {{0, 3, 1, 6}, {549, 547, 551}, {0, 0}},
            {{0, 22, 15, 1}, {562, 559, 547}, {0, 0}},
            {{0, 3, 6, 7}, {549, 551, 552}, {0, 0}},
            {{0, 7, 6, 15}, {552, 551, 559}, {0, 0}},
            {{0, 24, 26, 8}, {563, 565, 553}, {0, 0}},
            {{0, 15, 6, 1}, {559, 551, 547}, {0, 0}},
            {{0, 117, 85, 95}, {755, 748, 751}, {0, 0}},
            {{0, 3, 7, 26}, {549, 552, 565}, {0, 0}},
            {{0, 12, 14, 49}, {556, 558, 574}, {0, 0}},
            {{0, 26, 7, 8}, {565, 552, 553}, {0, 0}},
            {{0, 49, 8, 12}, {574, 553, 556}, {0, 0}},
            {{0, 12, 8, 7}, {556, 553, 552}, {0, 0}},
            {{0, 7, 15, 12}, {552, 559, 556}, {0, 0}},
            {{0, 22, 29, 13}, {562, 567, 557}, {0, 0}},
            {{0, 16, 57, 31}, {560, 578, 568}, {0, 0}},
            {{0, 178, 182, 16}, {544, 546, 560}, {0, 0}},
            {{0, 29, 28, 10}, {567, 566, 555}, {0, 0}},
            {{0, 66, 64, 62}, {617, 616, 615}, {0, 0}},
            {{0, 131, 73, 141}, {636, 622, 640}, {0, 0}},
            {{0, 147, 44, 163}, {643, 610, 657}, {0, 0}},
            {{0, 142, 73, 131}, {641, 622, 636}, {0, 0}},
            {{0, 73, 70, 46}, {622, 620, 612}, {0, 0}},
            {{0, 74, 57, 29}, {743, 742, 737}, {0, 0}},
            {{0, 73, 142, 67}, {622, 641, 618}, {0, 0}},
            {{0, 64, 66, 70}, {616, 617, 620}, {0, 0}},
            {{0, 2, 57, 16}, {548, 578, 560}, {0, 0}},
            {{0, 57, 2, 9}, {742, 726, 730}, {0, 0}},
            {{0, 3, 26, 5}, {727, 735, 729}, {0, 0}},
            {{0, 12, 15, 22}, {556, 559, 562}, {0, 0}},
            {{0, 22, 182, 29}, {562, 546, 567}, {0, 0}},
            {{0, 144, 117, 89}, {602, 598, 588}, {0, 0}},
            {{0, 116, 146, 87}, {754, 757, 750}, {0, 0}},
            {{0, 109, 94, 79}, {594, 592, 580}, {0, 0}},
            {{0, 94, 80, 79}, {592, 581, 580}, {0, 0}},
            {{0, 155, 127, 161}, {649, 635, 655}, {0, 0}},
            {{0, 114, 161, 143}, {630, 655, 642}, {0, 0}},
            {{0, 62, 27, 66}, {615, 606, 617}, {0, 0}},
            {{0, 42, 107, 106}, {925, 934, 933}, {0, 0}},
            {{0, 123, 137, 108}, {634, 637, 628}, {0, 0}},
            {{0, 42, 36, 143}, {760, 759, 773}, {0, 0}},
            {{0, 122, 114, 36}, {937, 936, 923}, {0, 0}},
            {{0, 51, 10, 25}, {575, 555, 564}, {0, 0}},
            {{0, 52, 25, 24}, {576, 564, 563}, {0, 0}},
            {{0, 23, 64, 67}, {758, 762, 764}, {0, 0}},
            {{0, 152, 167, 103}, {646, 661, 626}, {0, 0}},
            {{0, 133, 35, 124}, {718, 690, 715}, {0, 0}},
            {{0, 165, 170, 167}, {659, 664, 661}, {0, 0}},
            {{0, 103, 167, 105}, {626, 661, 627}, {0, 0}},
            {{0, 167, 170, 105}, {661, 664, 627}, {0, 0}},
            {{0, 144, 145, 113}, {602, 603, 596}, {0, 0}},
            {{0, 132, 100, 104}, {717, 708, 711}, {0, 0}},
            {{0, 132, 104, 180}, {685, 681, 515}, {0, 0}},
            {{0, 104, 175, 180}, {681, 511, 515}, {0, 0}},
            {{0, 104, 100, 102}, {711, 708, 710}, {0, 0}},
            {{0, 175, 119, 181}, {511, 682, 516}, {0, 0}},
            {{0, 180, 179, 132}, {515, 510, 685}, {0, 0}},
            {{0, 132, 179, 40}, {685, 510, 672}, {0, 0}},
            {{0, 36, 114, 143}, {759, 771, 773}, {0, 0}},
            {{0, 40, 101, 132}, {692, 709, 717}, {0, 0}},
            {{0, 80, 94, 93}, {581, 592, 591}, {0, 0}},
            {{0, 72, 96, 75}, {702, 705, 703}, {0, 0}},
            {{0, 10, 51, 29}, {555, 575, 567}, {0, 0}},
            {{0, 135, 171, 92}, {719, 723, 704}, {0, 0}},
            {{0, 117, 144, 86}, {598, 602, 586}, {0, 0}},
            {{0, 164, 166, 169}, {658, 660, 663}, {0, 0}},
            {{0, 118, 152, 120}, {712, 722, 713}, {0, 0}},
            {{0, 101, 99, 132}, {709, 707, 717}, {0, 0}},
            {{0, 99, 100, 132}, {707, 708, 717}, {0, 0}},
            {{0, 103, 100, 152}, {626, 624, 646}, {0, 0}},
            {{0, 42, 143, 110}, {760, 773, 769}, {0, 0}},
            {{0, 99, 97, 96}, {707, 706, 705}, {0, 0}},
            {{0, 120, 96, 72}, {713, 705, 702}, {0, 0}},
            {{0, 72, 118, 120}, {702, 712, 713}, {0, 0}},
            {{0, 125, 39, 76}, {684, 671, 678}, {0, 0}},
            {{0, 39, 96, 76}, {671, 679, 678}, {0, 0}},
            {{0, 124, 39, 125}, {683, 671, 684}, {0, 0}},
            {{0, 46, 141, 73}, {612, 640, 622}, {0, 0}},
            {{0, 110, 111, 107}, {769, 770, 768}, {0, 0}},
            {{0, 65, 23, 67}, {763, 758, 764}, {0, 0}},
            {{0, 67, 70, 73}, {618, 620, 622}, {0, 0}},
            {{0, 141, 115, 110}, {640, 631, 629}, {0, 0}},
            {{0, 161, 114, 155}, {655, 630, 649}, {0, 0}},
            {{0, 105, 110, 115}, {627, 629, 631}, {0, 0}},
            {{0, 70, 67, 64}, {620, 618, 616}, {0, 0}},
            {{0, 110, 107, 42}, {769, 768, 760}, {0, 0}},
            {{0, 68, 65, 67}, {765, 763, 764}, {0, 0}},
            {{0, 119, 95, 93}, {599, 593, 591}, {0, 0}},
            {{0, 31, 178, 16}, {568, 544, 560}, {0, 0}},
            {{0, 45, 138, 117}, {740, 756, 755}, {0, 0}},
            {{0, 29, 34, 74}, {737, 738, 743}, {0, 0}},
            {{0, 148, 164, 33}, {644, 658, 608}, {0, 0}},
            {{0, 122, 165, 154}, {633, 659, 648}, {0, 0}},
            {{0, 160, 131, 127}, {654, 636, 635}, {0, 0}},
            {{0, 161, 127, 131}, {655, 635, 636}, {0, 0}},
            {{0, 168, 156, 127}, {662, 650, 635}, {0, 0}},
            {{0, 33, 69, 156}, {608, 619, 650}, {0, 0}},
            {{0, 122, 159, 155}, {633, 653, 649}, {0, 0}},
            {{0, 127, 155, 168}, {635, 649, 662}, {0, 0}},
            {{0, 92, 171, 173}, {704, 723, 725}, {0, 0}},
            {{0, 54, 140, 172}, {696, 720, 724}, {0, 0}},
            {{0, 173, 171, 163}, {667, 665, 657}, {0, 0}},
            {{0, 162, 171, 172}, {656, 665, 666}, {0, 0}},
        },
        .prims07 = {
            {{34, 138, 137, 27}, {606, 637, 638, 609}},
            {{83, 81, 80, 85}, {748, 744, 745, 747}},
            {{46, 123, 108, 115}, {631, 628, 634, 612}},
            {{140, 71, 162, 172}, {666, 656, 621, 639}},
            {{121, 18, 61, 151}, {721, 700, 686, 714}},
            {{133, 135, 92, 35}, {690, 704, 719, 718}},
            {{56, 0, 20, 68}, {929, 919, 918, 926}},
            {{74, 62, 19, 31}, {607, 605, 615, 623}},
            {{21, 23, 65, 20}, {919, 928, 921, 920}},
            {{21, 169, 64, 23}, {921, 927, 938, 920}},
            {{34, 27, 62, 74}, {623, 615, 606, 609}},
            {{156, 168, 157, 158}, {652, 651, 662, 650}},
            {{17, 16, 182, 22}, {562, 546, 560, 561}},
            {{14, 12, 22, 13}, {557, 562, 556, 558}},
            {{11, 9, 5, 4}, {550, 550, 554, 554}},
            {{11, 28, 29, 9}, {554, 567, 566, 554}},
            {{13, 51, 52, 14}, {558, 576, 575, 557}},
            {{89, 90, 145, 144}, {602, 603, 589, 588}},
            {{46, 70, 66, 123}, {634, 617, 620, 612}},
            {{87, 85, 117, 116}, {597, 598, 585, 585}},
            {{87, 82, 83, 85}, {585, 583, 583, 585}},
            {{90, 89, 109, 88}, {587, 594, 588, 589}},
            {{94, 109, 182, 93}, {591, 546, 594, 592}},
            {{36, 42, 106, 78}, {931, 933, 925, 923}},
            {{138, 45, 103, 137}, {637, 626, 611, 638}},
            {{41, 111, 105, 170}, {939, 932, 935, 924}},
            {{41, 106, 107, 111}, {935, 934, 933, 924}},
            {{5, 9, 2, 3}, {727, 726, 730, 729}},
            {{45, 119, 102, 103}, {626, 625, 632, 611}},
            {{40, 179, 176, 48}, {673, 509, 510, 672}},
            {{48, 47, 101, 40}, {692, 709, 693, 694}},
            {{120, 152, 100, 99}, {707, 708, 722, 713}},
            {{50, 173, 163, 44}, {610, 657, 667, 613}},
            {{155, 159, 157, 168}, {662, 651, 653, 649}},
            {{54, 172, 135, 59}, {698, 719, 724, 696}},
            {{75, 96, 92, 173}, {725, 704, 705, 703}},
        },
        .prims08 = {
            {{0, 122, 78, 41}, {783, 781, 779}, {797, 795, 793}, {{110, 236}, {120, 192}, {149, 223}}, 0x20, 2},
            {{0, 150, 165, 167}, {807, 815, 817}, {823, 831, 833}, {{32, 22}, {1, 2}, {1, 63}}, 0x20, 0},
            {{0, 54, 130, 71}, {837, 842, 838}, {853, 858, 854}, {{87, 177}, {61, 171}, {86, 145}}, 0x20, 0},
            {{0, 21, 20, 0}, {776, 775, 774}, {790, 789, 788}, {{149, 223}, {137, 195}, {120, 192}}, 0x20, 2},
            {{0, 60, 59, 55}, {870, 869, 868}, {886, 885, 884}, {{12, 218}, {30, 195}, {33, 215}}, 0x20, 0},
            {{0, 60, 55, 128}, {870, 868, 879}, {886, 884, 895}, {{12, 218}, {33, 215}, {41, 225}}, 0x20, 0},
            {{0, 128, 55, 125}, {879, 868, 878}, {895, 884, 894}, {{41, 225}, {33, 215}, {41, 217}}, 0x20, 0},
            {{0, 171, 162, 129}, {907, 905, 899}, {917, 915, 909}, {{106, 82}, {131, 58}, {106, 55}}, 0x20, 4},
            {{0, 136, 134, 60}, {881, 880, 870}, {897, 896, 886}, {{32, 232}, {34, 241}, {12, 218}}, 0x20, 0},
            {{0, 136, 60, 128}, {881, 870, 879}, {897, 886, 895}, {{32, 232}, {12, 218}, {41, 225}}, 0x20, 0},
            {{0, 152, 118, 150}, {809, 803, 807}, {825, 819, 823}, {{20, 81}, {38, 69}, {32, 22}}, 0x20, 0},
            {{0, 158, 153, 148}, {812, 810, 805}, {828, 826, 821}, {{97, 88}, {78, 123}, {56, 94}}, 0x20, 0},
            {{0, 60, 134, 47}, {870, 880, 867}, {886, 896, 883}, {{12, 218}, {34, 241}, {33, 255}}, 0x20, 0},
            {{0, 47, 18, 60}, {867, 866, 870}, {883, 882, 886}, {{33, 255}, {1, 220}, {12, 218}}, 0x20, 0},
            {{0, 149, 151, 166}, {806, 808, 816}, {822, 824, 832}, {{32, 110}, {20, 169}, {1, 151}}, 0x20, 0},
            {{0, 149, 130, 30}, {846, 842, 834}, {862, 858, 850}, {{36, 111}, {61, 171}, {39, 156}}, 0x20, 0},
            {{0, 126, 153, 158}, {898, 901, 903}, {908, 911, 913}, {{106, 34}, {140, 37}, {131, 3}}, 0x20, 4},
            {{0, 71, 140, 54}, {838, 843, 837}, {854, 859, 853}, {{86, 145}, {94, 158}, {87, 177}}, 0x20, 0},
            {{0, 130, 153, 71}, {842, 848, 838}, {858, 864, 854}, {{61, 171}, {63, 105}, {86, 145}}, 0x20, 0},
            {{0, 44, 72, 75}, {835, 839, 840}, {851, 855, 856}, {{86, 57}, {61, 83}, {87, 89}}, 0x20, 0},
            {{0, 78, 106, 41}, {781, 782, 779}, {795, 796, 793}, {{120, 192}, {137, 195}, {149, 223}}, 0x20, 2},
            {{0, 44, 147, 72}, {835, 844, 839}, {851, 860, 855}, {{86, 57}, {63, 18}, {61, 83}}, 0x20, 0},
            {{0, 75, 50, 44}, {840, 836, 835}, {856, 852, 851}, {{87, 89}, {94, 71}, {86, 57}}, 0x20, 0},
            {{0, 159, 154, 147}, {813, 811, 804}, {829, 827, 820}, {{97, 1}, {56, 7}, {78, 36}}, 0x20, 0},
            {{0, 97, 99, 101}, {874, 876, 877}, {890, 892, 893}, {{70, 218}, {81, 220}, {48, 255}}, 0x20, 0},
            {{0, 101, 77, 97}, {877, 872, 874}, {893, 888, 890}, {{48, 255}, {48, 241}, {70, 218}}, 0x20, 0},
            {{0, 149, 30, 151}, {806, 802, 808}, {822, 818, 824}, {{32, 110}, {38, 157}, {20, 169}}, 0x20, 0},
            {{0, 128, 97, 98}, {879, 874, 875}, {895, 890, 891}, {{41, 225}, {70, 218}, {50, 232}}, 0x20, 0},
            {{0, 97, 77, 98}, {874, 872, 875}, {890, 888, 891}, {{70, 218}, {48, 241}, {50, 232}}, 0x20, 0},
            {{0, 128, 98, 136}, {879, 875, 881}, {895, 891, 897}, {{41, 225}, {50, 232}, {32, 232}}, 0x20, 0},
            {{0, 129, 163, 171}, {899, 906, 907}, {909, 916, 917}, {{106, 55}, {131, 58}, {106, 82}}, 0x20, 4},
            {{0, 125, 76, 128}, {878, 871, 879}, {894, 887, 895}, {{41, 217}, {49, 215}, {41, 225}}, 0x20, 0},
            {{0, 128, 76, 97}, {879, 871, 874}, {895, 887, 890}, {{41, 225}, {49, 215}, {70, 218}}, 0x20, 0},
            {{0, 76, 96, 97}, {871, 873, 874}, {887, 889, 890}, {{49, 215}, {51, 195}, {70, 218}}, 0x20, 0},
            {{0, 164, 169, 33}, {784, 786, 777}, {798, 800, 791}, {{113, 254}, {152, 251}, {110, 236}}, 0x20, 2},
            {{0, 122, 170, 165}, {783, 787, 785}, {797, 801, 799}, {{110, 236}, {152, 251}, {113, 254}}, 0x20, 2},
            {{0, 150, 147, 154}, {847, 844, 849}, {863, 860, 865}, {{36, 23}, {63, 18}, {43, 8}}, 0x20, 0},
            {{0, 148, 153, 149}, {845, 848, 846}, {861, 864, 862}, {{43, 96}, {63, 105}, {36, 111}}, 0x20, 0},
            {{0, 149, 153, 130}, {846, 848, 842}, {862, 864, 858}, {{36, 111}, {63, 105}, {61, 171}}, 0x20, 0},
            {{0, 150, 72, 147}, {847, 839, 844}, {863, 855, 860}, {{36, 23}, {61, 83}, {63, 18}}, 0x20, 0},
            {{0, 118, 72, 150}, {841, 839, 847}, {857, 855, 863}, {{39, 69}, {61, 83}, {36, 23}}, 0x20, 0},
            {{0, 164, 148, 149}, {814, 805, 806}, {830, 821, 822}, {{0, 89}, {43, 96}, {34, 117}}, 0x20, 0},
            {{0, 150, 154, 165}, {807, 811, 815}, {823, 827, 831}, {{34, 29}, {43, 8}, {0, 1}}, 0x20, 0},
            {{0, 126, 157, 159}, {898, 902, 904}, {908, 912, 914}, {{106, 34}, {106, 7}, {131, 3}}, 0x20, 4},
            {{0, 158, 157, 126}, {903, 902, 898}, {913, 912, 908}, {{131, 3}, {106, 7}, {106, 34}}, 0x20, 4},
            {{0, 159, 147, 126}, {904, 900, 898}, {914, 910, 908}, {{131, 3}, {140, 37}, {106, 34}}, 0x20, 4},
            {{0, 41, 170, 122}, {779, 787, 783}, {793, 801, 797}, {{149, 223}, {152, 251}, {110, 236}}, 0x20, 2},
            {{0, 33, 169, 21}, {777, 786, 776}, {791, 800, 790}, {{110, 236}, {152, 251}, {149, 223}}, 0x20, 2},
            {{0, 21, 0, 33}, {776, 774, 777}, {790, 788, 791}, {{149, 223}, {120, 192}, {110, 236}}, 0x20, 2},
            {{0, 167, 152, 150}, {817, 809, 807}, {833, 825, 823}, {{1, 63}, {20, 81}, {32, 22}}, 0x20, 0},
            {{0, 166, 164, 149}, {816, 814, 806}, {832, 830, 822}, {{1, 151}, {1, 90}, {32, 110}}, 0x20, 0},
            {{0, 33, 0, 56}, {777, 774, 780}, {791, 788, 794}, {{110, 236}, {120, 192}, {110, 183}}, 0x20, 2},
            {{0, 36, 78, 122}, {778, 781, 783}, {792, 795, 797}, {{110, 183}, {120, 192}, {110, 236}}, 0x20, 2},
        },
        .prims09 = {
            {{163, 129, 126, 147}, {900, 898, 899, 906}, {910, 908, 909, 916}, {{140, 37}, {106, 34}, {106, 55}, {131, 58}}, 0x20, 4, {0, 0}},
            {{162, 153, 126, 129}, {899, 898, 901, 905}, {909, 908, 911, 915}, {{106, 55}, {106, 34}, {140, 37}, {131, 58}}, 0x20, 4, {0, 0}},
            {{77, 101, 47, 134}, {880, 867, 877, 872}, {896, 883, 893, 888}, {{34, 241}, {33, 255}, {48, 255}, {48, 241}}, 0x20, 0, {0, 0}},
            {{134, 136, 98, 77}, {872, 875, 881, 880}, {888, 891, 897, 896}, {{48, 241}, {50, 232}, {32, 232}, {34, 241}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4309, 4096, 4096}, 0, {0, 2038, 861}, 0},
    },
    /* node 20: type 1, parent 17, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 940, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 7,
            .prim_count = {[6] = 44, [7] = 2},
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
        .group0 = { {{19, 19, 12, 0}, 24}, {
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
        .prims06 = {
            {{0, 4, 18, 15}, {944, 958, 955}, {0, 0}},
            {{0, 12, 13, 2}, {952, 953, 942}, {0, 0}},
            {{0, 26, 22, 24}, {465, 962, 502}, {0, 0}},
            {{0, 12, 1, 16}, {952, 941, 956}, {0, 0}},
            {{0, 22, 9, 27}, {962, 949, 498}, {0, 0}},
            {{0, 30, 9, 18}, {504, 949, 958}, {0, 0}},
            {{0, 8, 3, 20}, {948, 943, 960}, {0, 0}},
            {{0, 16, 22, 19}, {956, 962, 959}, {0, 0}},
            {{0, 28, 23, 22}, {463, 963, 962}, {0, 0}},
            {{0, 22, 23, 19}, {962, 963, 959}, {0, 0}},
            {{0, 28, 29, 7}, {463, 535, 947}, {0, 0}},
            {{0, 8, 20, 7}, {948, 960, 947}, {0, 0}},
            {{0, 14, 11, 0}, {954, 951, 940}, {0, 0}},
            {{0, 27, 24, 22}, {498, 502, 962}, {0, 0}},
            {{0, 10, 21, 18}, {950, 961, 958}, {0, 0}},
            {{0, 22, 16, 9}, {962, 956, 949}, {0, 0}},
            {{0, 23, 20, 19}, {963, 960, 959}, {0, 0}},
            {{0, 9, 16, 0}, {949, 956, 940}, {0, 0}},
            {{0, 10, 4, 13}, {950, 944, 953}, {0, 0}},
            {{0, 2, 13, 4}, {942, 953, 944}, {0, 0}},
            {{0, 8, 21, 3}, {948, 961, 943}, {0, 0}},
            {{0, 30, 27, 9}, {504, 498, 949}, {0, 0}},
            {{0, 15, 11, 14}, {955, 951, 954}, {0, 0}},
            {{0, 14, 6, 15}, {954, 946, 955}, {0, 0}},
            {{0, 20, 3, 10}, {960, 943, 950}, {0, 0}},
            {{0, 16, 17, 12}, {956, 957, 952}, {0, 0}},
            {{0, 13, 12, 17}, {953, 952, 957}, {0, 0}},
            {{0, 21, 10, 3}, {961, 950, 943}, {0, 0}},
            {{0, 25, 30, 21}, {499, 504, 961}, {0, 0}},
            {{0, 10, 17, 20}, {950, 957, 960}, {0, 0}},
            {{0, 13, 17, 10}, {953, 957, 950}, {0, 0}},
            {{0, 17, 19, 20}, {957, 959, 960}, {0, 0}},
            {{0, 18, 4, 10}, {958, 944, 950}, {0, 0}},
            {{0, 0, 11, 9}, {940, 951, 949}, {0, 0}},
            {{0, 1, 0, 16}, {941, 940, 956}, {0, 0}},
            {{0, 7, 20, 23}, {947, 960, 963}, {0, 0}},
            {{0, 29, 25, 8}, {535, 499, 948}, {0, 0}},
            {{0, 28, 22, 26}, {463, 962, 465}, {0, 0}},
            {{0, 7, 23, 28}, {947, 963, 463}, {0, 0}},
            {{0, 21, 8, 25}, {961, 948, 499}, {0, 0}},
            {{0, 8, 7, 29}, {948, 947, 535}, {0, 0}},
            {{0, 19, 17, 16}, {959, 957, 956}, {0, 0}},
            {{0, 4, 5, 2}, {944, 945, 942}, {0, 0}},
            {{0, 18, 21, 30}, {958, 961, 504}, {0, 0}},
        },
        .prims07 = {
            {{18, 9, 11, 15}, {955, 951, 949, 958}},
            {{6, 5, 4, 15}, {955, 944, 945, 946}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3578, 1393, -988}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 964, .group_count_a = 1, .group_count_b = 2, .copy_out_count = 5, .copy_in_count = 7,
            .prim_count = {[6] = 24, [7] = 5},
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
        .group0 = { {{19, 19, 12, 0}, 11}, {
            {-3420, 114, 3056, 0}, {685, -288, 4527, 0}, {3784, 80, 2592, 0}, {2384, 615, -3871, 0},
            {-483, 283, 4553, 0}, {689, 182, -4532, 0}, {-1911, 512, -4139, 0},
            {4095, 457, 2016, 0}, {-3775, 94, -2604, 0}, {4134, 368, -1954, 0},
            {-4003, 75, 2240, 0},
        } },
        .group1 = { {{19, 19, 12, 1}, 11}, {
            {4776, -394, 2322, 0}, {-1499, -653, 5067, 0}, {-5274, -719, 158, 0},
            {-561, 328, 5285, 0}, {799, 211, -5260, 0}, {4754, 530, 2340, 0},
            {-4382, 110, -3023, 0}, {4799, 427, -2268, 0}, {-4646, 87, 2601, 0},
            {3773, -417, -3734, 0}, {-2155, -536, -4840, 0},
        } },
        .group2 = { {{38, 38, 25, 1}, 5}, {
            {4776, -394, 2322, 0}, {-1499, -653, 5067, 0}, {-5274, -719, 158, 0},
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
        .prims06 = {
            {{0, 15, 8, 11}, {985, 979, 981}, {0, 0}},
            {{0, 12, 20, 6}, {973, 942, 967}, {0, 0}},
            {{0, 2, 15, 11}, {977, 985, 981}, {0, 0}},
            {{0, 1, 2, 13}, {976, 977, 983}, {0, 0}},
            {{0, 3, 4, 7}, {964, 965, 968}, {0, 0}},
            {{0, 4, 17, 18}, {965, 941, 952}, {0, 0}},
            {{0, 10, 5, 20}, {971, 966, 942}, {0, 0}},
            {{0, 20, 5, 18}, {942, 966, 952}, {0, 0}},
            {{0, 21, 6, 20}, {945, 967, 942}, {0, 0}},
            {{0, 11, 13, 2}, {981, 983, 977}, {0, 0}},
            {{0, 14, 12, 8}, {984, 982, 979}, {0, 0}},
            {{0, 13, 7, 1}, {983, 978, 976}, {0, 0}},
            {{0, 19, 9, 22}, {954, 970, 946}, {0, 0}},
            {{0, 6, 9, 8}, {967, 970, 969}, {0, 0}},
            {{0, 7, 13, 3}, {968, 974, 964}, {0, 0}},
            {{0, 8, 12, 6}, {969, 973, 967}, {0, 0}},
            {{0, 19, 13, 11}, {954, 974, 972}, {0, 0}},
            {{0, 13, 19, 3}, {974, 954, 964}, {0, 0}},
            {{0, 20, 12, 10}, {942, 973, 971}, {0, 0}},
            {{0, 8, 15, 14}, {979, 985, 984}, {0, 0}},
            {{0, 18, 5, 4}, {952, 966, 965}, {0, 0}},
            {{0, 16, 3, 19}, {940, 964, 954}, {0, 0}},
            {{0, 11, 9, 19}, {972, 970, 954}, {0, 0}},
            {{0, 11, 8, 9}, {972, 969, 970}, {0, 0}},
        },
        .prims07 = {
            {{9, 6, 21, 22}, {946, 945, 967, 970}},
            {{3, 16, 17, 4}, {965, 941, 940, 964}},
            {{1, 7, 10, 0}, {975, 980, 978, 976}},
            {{0, 10, 12, 14}, {984, 982, 980, 975}},
            {{4, 5, 10, 7}, {968, 971, 966, 965}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {195, -6708, 323}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 991, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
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
        .group0 = { {{19, 19, 12, 1}, 39}, {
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
            {{0, 34, 37, 42}, {1025, 1028, 984}, {0, 0}},
            {{0, 4, 21, 14}, {995, 1012, 1005}, {0, 0}},
            {{0, 26, 4, 23}, {1017, 995, 1014}, {0, 0}},
            {{0, 25, 36, 30}, {1016, 1027, 1021}, {0, 0}},
            {{0, 20, 34, 35}, {1011, 1025, 1026}, {0, 0}},
            {{0, 34, 43, 41}, {1025, 985, 977}, {0, 0}},
            {{0, 37, 8, 7}, {1028, 999, 998}, {0, 0}},
            {{0, 30, 24, 25}, {1021, 1015, 1016}, {0, 0}},
            {{0, 41, 40, 36}, {977, 976, 1027}, {0, 0}},
            {{0, 35, 4, 20}, {1026, 995, 1011}, {0, 0}},
            {{0, 41, 35, 34}, {977, 1026, 1025}, {0, 0}},
            {{0, 32, 21, 4}, {1023, 1012, 995}, {0, 0}},
            {{0, 36, 35, 41}, {1027, 1026, 977}, {0, 0}},
            {{0, 38, 36, 40}, {1029, 1027, 976}, {0, 0}},
            {{0, 4, 26, 32}, {995, 1017, 1023}, {0, 0}},
            {{0, 39, 42, 37}, {975, 984, 1028}, {0, 0}},
            {{0, 30, 36, 38}, {1021, 1027, 1029}, {0, 0}},
            {{0, 30, 38, 22}, {1021, 1029, 1013}, {0, 0}},
            {{0, 37, 34, 20}, {1028, 1025, 1011}, {0, 0}},
            {{0, 4, 12, 9}, {995, 1003, 1000}, {0, 0}},
            {{0, 38, 7, 22}, {1029, 998, 1013}, {0, 0}},
            {{0, 21, 32, 30}, {1012, 1023, 1021}, {0, 0}},
            {{0, 4, 35, 23}, {995, 1026, 1014}, {0, 0}},
            {{0, 7, 38, 37}, {998, 1029, 1028}, {0, 0}},
            {{0, 32, 24, 30}, {1023, 1015, 1021}, {0, 0}},
            {{0, 35, 36, 25}, {1026, 1027, 1016}, {0, 0}},
            {{0, 4, 9, 20}, {995, 1000, 1011}, {0, 0}},
            {{0, 22, 21, 30}, {1013, 1012, 1021}, {0, 0}},
            {{0, 23, 25, 26}, {1014, 1016, 1017}, {0, 0}},
            {{0, 25, 23, 35}, {1016, 1014, 1026}, {0, 0}},
            {{0, 40, 39, 38}, {976, 975, 1029}, {0, 0}},
            {{0, 37, 38, 39}, {1028, 1029, 975}, {0, 0}},
            {{0, 42, 43, 34}, {984, 985, 1025}, {0, 0}},
        },
        .prims07 = {
            {{27, 24, 32, 31}, {1022, 1023, 1015, 1018}},
            {{0, 1, 17, 33}, {1024, 1008, 992, 991}},
            {{6, 3, 15, 16}, {1007, 1006, 994, 997}},
            {{29, 26, 25, 28}, {1019, 1016, 1017, 1020}},
            {{5, 3, 0, 2}, {993, 991, 994, 996}},
            {{19, 33, 4, 14}, {1005, 995, 1024, 1010}},
            {{5, 2, 19, 18}, {1009, 1010, 993, 996}},
            {{6, 1, 0, 3}, {994, 991, 992, 997}},
            {{17, 12, 4, 33}, {1024, 995, 1003, 1008}},
            {{18, 19, 14, 13}, {1004, 1005, 1010, 1009}},
            {{12, 17, 16, 11}, {1002, 1007, 1008, 1003}},
            {{16, 15, 10, 11}, {1002, 1001, 1006, 1007}},
            {{18, 13, 10, 15}, {1006, 1001, 1004, 1009}},
            {{5, 18, 15, 3}, {994, 1006, 1009, 996}},
            {{14, 21, 22, 13}, {1004, 1013, 1012, 1005}},
            {{29, 31, 32, 26}, {1017, 1023, 1022, 1020}},
            {{27, 28, 25, 24}, {1015, 1016, 1019, 1018}},
            {{31, 29, 28, 27}, {1018, 1019, 1020, 1022}},
            {{9, 8, 37, 20}, {1011, 1028, 999, 1000}},
            {{6, 16, 17, 1}, {992, 1008, 1007, 997}},
            {{2, 0, 33, 19}, {1010, 1024, 991, 993}},
            {{12, 11, 8, 9}, {1000, 999, 1002, 1003}},
            {{8, 11, 10, 7}, {998, 1001, 1002, 999}},
            {{7, 10, 13, 22}, {1013, 1004, 1001, 998}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {104, -6957, -170}, 0},
    },
    /* node 23: type 1, parent 16, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 1030, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 7,
            .prim_count = {[6] = 44, [7] = 2},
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
        .group0 = { {{19, 19, 12, 0}, 24}, {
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
        .prims06 = {
            {{0, 15, 18, 4}, {1045, 1048, 1034}, {0, 0}},
            {{0, 2, 13, 12}, {1032, 1043, 1042}, {0, 0}},
            {{0, 24, 22, 26}, {458, 1052, 421}, {0, 0}},
            {{0, 16, 1, 12}, {1046, 1031, 1042}, {0, 0}},
            {{0, 27, 9, 22}, {454, 1039, 1052}, {0, 0}},
            {{0, 18, 9, 30}, {1048, 1039, 460}, {0, 0}},
            {{0, 20, 3, 8}, {1050, 1033, 1038}, {0, 0}},
            {{0, 19, 22, 16}, {1049, 1052, 1046}, {0, 0}},
            {{0, 22, 23, 28}, {1052, 1053, 419}, {0, 0}},
            {{0, 19, 23, 22}, {1049, 1053, 1052}, {0, 0}},
            {{0, 7, 29, 28}, {1037, 536, 419}, {0, 0}},
            {{0, 7, 20, 8}, {1037, 1050, 1038}, {0, 0}},
            {{0, 0, 11, 14}, {1030, 1041, 1044}, {0, 0}},
            {{0, 22, 24, 27}, {1052, 458, 454}, {0, 0}},
            {{0, 18, 21, 10}, {1048, 1051, 1040}, {0, 0}},
            {{0, 9, 16, 22}, {1039, 1046, 1052}, {0, 0}},
            {{0, 19, 20, 23}, {1049, 1050, 1053}, {0, 0}},
            {{0, 0, 16, 9}, {1030, 1046, 1039}, {0, 0}},
            {{0, 13, 4, 10}, {1043, 1034, 1040}, {0, 0}},
            {{0, 4, 13, 2}, {1034, 1043, 1032}, {0, 0}},
            {{0, 3, 21, 8}, {1033, 1051, 1038}, {0, 0}},
            {{0, 9, 27, 30}, {1039, 454, 460}, {0, 0}},
            {{0, 14, 11, 15}, {1044, 1041, 1045}, {0, 0}},
            {{0, 15, 6, 14}, {1045, 1036, 1044}, {0, 0}},
            {{0, 10, 3, 20}, {1040, 1033, 1050}, {0, 0}},
            {{0, 12, 17, 16}, {1042, 1047, 1046}, {0, 0}},
            {{0, 17, 12, 13}, {1047, 1042, 1043}, {0, 0}},
            {{0, 3, 10, 21}, {1033, 1040, 1051}, {0, 0}},
            {{0, 21, 30, 25}, {1051, 460, 455}, {0, 0}},
            {{0, 20, 17, 10}, {1050, 1047, 1040}, {0, 0}},
            {{0, 10, 17, 13}, {1040, 1047, 1043}, {0, 0}},
            {{0, 20, 19, 17}, {1050, 1049, 1047}, {0, 0}},
            {{0, 10, 4, 18}, {1040, 1034, 1048}, {0, 0}},
            {{0, 9, 11, 0}, {1039, 1041, 1030}, {0, 0}},
            {{0, 16, 0, 1}, {1046, 1030, 1031}, {0, 0}},
            {{0, 23, 20, 7}, {1053, 1050, 1037}, {0, 0}},
            {{0, 8, 25, 29}, {1038, 455, 536}, {0, 0}},
            {{0, 26, 22, 28}, {421, 1052, 419}, {0, 0}},
            {{0, 28, 23, 7}, {419, 1053, 1037}, {0, 0}},
            {{0, 25, 8, 21}, {455, 1038, 1051}, {0, 0}},
            {{0, 29, 7, 8}, {536, 1037, 1038}, {0, 0}},
            {{0, 16, 17, 19}, {1046, 1047, 1049}, {0, 0}},
            {{0, 2, 5, 4}, {1032, 1035, 1034}, {0, 0}},
            {{0, 30, 21, 18}, {460, 1051, 1048}, {0, 0}},
        },
        .prims07 = {
            {{18, 15, 11, 9}, {1039, 1041, 1045, 1048}},
            {{6, 15, 4, 5}, {1035, 1034, 1045, 1036}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3578, 1393, 988}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child 25, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 1054, .group_count_a = 1, .group_count_b = 2, .copy_out_count = 5, .copy_in_count = 7,
            .prim_count = {[6] = 24, [7] = 5},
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
        .group0 = { {{19, 19, 12, 0}, 11}, {
            {-3969, 133, -3547, 0}, {795, -334, -5255, 0}, {4393, 93, -3008, 0},
            {2767, 714, 4493, 0}, {-561, 328, -5285, 0}, {799, 211, 5260, 0}, {-2218, 595, 4804, 0},
            {4754, 530, -2340, 0}, {-4382, 110, 3023, 0}, {4798, 427, 2268, 0},
            {-4646, 87, -2601, 0},
        } },
        .group1 = { {{19, 19, 12, 1}, 11}, {
            {4776, -394, -2322, 0}, {-1499, -653, -5067, 0}, {-5274, -719, -158, 0},
            {-561, 328, -5285, 0}, {799, 211, 5260, 0}, {4754, 530, -2340, 0},
            {-4382, 110, 3023, 0}, {4798, 427, 2268, 0}, {-4646, 87, -2601, 0},
            {3773, -417, 3734, 0}, {-2155, -536, 4840, 0},
        } },
        .group2 = { {{38, 38, 25, 1}, 5}, {
            {4776, -394, -2322, 0}, {-1499, -653, -5067, 0}, {-5274, -719, -158, 0},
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
        .prims06 = {
            {{0, 11, 8, 15}, {1071, 1069, 1075}, {0, 0}},
            {{0, 6, 20, 12}, {1057, 1032, 1063}, {0, 0}},
            {{0, 11, 15, 2}, {1071, 1075, 1067}, {0, 0}},
            {{0, 13, 2, 1}, {1073, 1067, 1066}, {0, 0}},
            {{0, 7, 4, 3}, {1058, 1055, 1054}, {0, 0}},
            {{0, 18, 17, 4}, {1042, 1031, 1055}, {0, 0}},
            {{0, 20, 5, 10}, {1032, 1056, 1061}, {0, 0}},
            {{0, 18, 5, 20}, {1042, 1056, 1032}, {0, 0}},
            {{0, 20, 6, 21}, {1032, 1057, 1035}, {0, 0}},
            {{0, 2, 13, 11}, {1067, 1073, 1071}, {0, 0}},
            {{0, 8, 12, 14}, {1069, 1072, 1074}, {0, 0}},
            {{0, 1, 7, 13}, {1066, 1068, 1073}, {0, 0}},
            {{0, 22, 9, 19}, {1036, 1060, 1044}, {0, 0}},
            {{0, 8, 9, 6}, {1059, 1060, 1057}, {0, 0}},
            {{0, 3, 13, 7}, {1054, 1064, 1058}, {0, 0}},
            {{0, 6, 12, 8}, {1057, 1063, 1059}, {0, 0}},
            {{0, 11, 13, 19}, {1062, 1064, 1044}, {0, 0}},
            {{0, 3, 19, 13}, {1054, 1044, 1064}, {0, 0}},
            {{0, 10, 12, 20}, {1061, 1063, 1032}, {0, 0}},
            {{0, 14, 15, 8}, {1074, 1075, 1069}, {0, 0}},
            {{0, 4, 5, 18}, {1055, 1056, 1042}, {0, 0}},
            {{0, 19, 3, 16}, {1044, 1054, 1030}, {0, 0}},
            {{0, 19, 9, 11}, {1044, 1060, 1062}, {0, 0}},
            {{0, 9, 8, 11}, {1060, 1059, 1062}, {0, 0}},
        },
        .prims07 = {
            {{9, 22, 21, 6}, {1057, 1035, 1036, 1060}},
            {{3, 4, 17, 16}, {1030, 1031, 1055, 1054}},
            {{1, 0, 10, 7}, {1068, 1070, 1065, 1066}},
            {{0, 14, 12, 10}, {1070, 1072, 1074, 1065}},
            {{4, 7, 10, 5}, {1056, 1061, 1058, 1055}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {195, -6708, -323}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child -1, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 1081, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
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
        .group0 = { {{19, 19, 12, 1}, 39}, {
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
            {{0, 42, 37, 34}, {1074, 1118, 1115}, {0, 0}},
            {{0, 14, 21, 4}, {1095, 1102, 1085}, {0, 0}},
            {{0, 23, 4, 26}, {1104, 1085, 1107}, {0, 0}},
            {{0, 30, 36, 25}, {1111, 1117, 1106}, {0, 0}},
            {{0, 35, 34, 20}, {1116, 1115, 1101}, {0, 0}},
            {{0, 41, 43, 34}, {1067, 1075, 1115}, {0, 0}},
            {{0, 7, 8, 37}, {1088, 1089, 1118}, {0, 0}},
            {{0, 25, 24, 30}, {1106, 1105, 1111}, {0, 0}},
            {{0, 36, 40, 41}, {1117, 1066, 1067}, {0, 0}},
            {{0, 20, 4, 35}, {1101, 1085, 1116}, {0, 0}},
            {{0, 34, 35, 41}, {1115, 1116, 1067}, {0, 0}},
            {{0, 4, 21, 32}, {1085, 1102, 1113}, {0, 0}},
            {{0, 41, 35, 36}, {1067, 1116, 1117}, {0, 0}},
            {{0, 40, 36, 38}, {1066, 1117, 1119}, {0, 0}},
            {{0, 32, 26, 4}, {1113, 1107, 1085}, {0, 0}},
            {{0, 37, 42, 39}, {1118, 1074, 1065}, {0, 0}},
            {{0, 38, 36, 30}, {1119, 1117, 1111}, {0, 0}},
            {{0, 22, 38, 30}, {1103, 1119, 1111}, {0, 0}},
            {{0, 20, 34, 37}, {1101, 1115, 1118}, {0, 0}},
            {{0, 9, 12, 4}, {1090, 1093, 1085}, {0, 0}},
            {{0, 22, 7, 38}, {1103, 1088, 1119}, {0, 0}},
            {{0, 30, 32, 21}, {1111, 1113, 1102}, {0, 0}},
            {{0, 23, 35, 4}, {1104, 1116, 1085}, {0, 0}},
            {{0, 37, 38, 7}, {1118, 1119, 1088}, {0, 0}},
            {{0, 30, 24, 32}, {1111, 1105, 1113}, {0, 0}},
            {{0, 25, 36, 35}, {1106, 1117, 1116}, {0, 0}},
            {{0, 20, 9, 4}, {1101, 1090, 1085}, {0, 0}},
            {{0, 30, 21, 22}, {1111, 1102, 1103}, {0, 0}},
            {{0, 26, 25, 23}, {1107, 1106, 1104}, {0, 0}},
            {{0, 35, 23, 25}, {1116, 1104, 1106}, {0, 0}},
            {{0, 38, 39, 40}, {1119, 1065, 1066}, {0, 0}},
            {{0, 39, 38, 37}, {1065, 1119, 1118}, {0, 0}},
            {{0, 34, 43, 42}, {1115, 1075, 1074}, {0, 0}},
        },
        .prims07 = {
            {{27, 31, 32, 24}, {1105, 1113, 1112, 1108}},
            {{0, 33, 17, 1}, {1082, 1098, 1114, 1081}},
            {{6, 16, 15, 3}, {1084, 1096, 1097, 1087}},
            {{29, 28, 25, 26}, {1107, 1106, 1109, 1110}},
            {{5, 2, 0, 3}, {1084, 1081, 1083, 1086}},
            {{19, 14, 4, 33}, {1114, 1085, 1095, 1100}},
            {{5, 18, 19, 2}, {1083, 1100, 1099, 1086}},
            {{6, 3, 0, 1}, {1082, 1081, 1084, 1087}},
            {{17, 33, 4, 12}, {1093, 1085, 1114, 1098}},
            {{18, 13, 14, 19}, {1100, 1095, 1094, 1099}},
            {{12, 11, 16, 17}, {1098, 1097, 1092, 1093}},
            {{16, 11, 10, 15}, {1096, 1091, 1092, 1097}},
            {{18, 15, 10, 13}, {1094, 1091, 1096, 1099}},
            {{5, 3, 15, 18}, {1099, 1096, 1084, 1086}},
            {{14, 13, 22, 21}, {1102, 1103, 1094, 1095}},
            {{29, 26, 32, 31}, {1112, 1113, 1107, 1110}},
            {{27, 24, 25, 28}, {1109, 1106, 1105, 1108}},
            {{31, 27, 28, 29}, {1110, 1109, 1108, 1112}},
            {{9, 20, 37, 8}, {1089, 1118, 1101, 1090}},
            {{6, 1, 17, 16}, {1097, 1098, 1082, 1087}},
            {{2, 19, 33, 0}, {1081, 1114, 1100, 1083}},
            {{12, 9, 8, 11}, {1092, 1089, 1090, 1093}},
            {{8, 7, 10, 11}, {1092, 1091, 1088, 1089}},
            {{7, 22, 13, 10}, {1091, 1094, 1103, 1088}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {104, -6957, 170}, 0},
    },
    /* node 26: type 1, parent -1, next sibling -1, first child 27, next root 30 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 37, .normal_base = 1120, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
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
        .group0 = { {{38, 38, 25, 1}, 39}, {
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
            {{0, 32, 35, 41}, {1153, 1156, 989}, {0, 0}},
            {{0, 4, 20, 14}, {1124, 1141, 1134}, {0, 0}},
            {{0, 25, 4, 22}, {1146, 1124, 1143}, {0, 0}},
            {{0, 24, 34, 29}, {1145, 1155, 1150}, {0, 0}},
            {{0, 0, 1, 17}, {1120, 1121, 1137}, {0, 0}},
            {{0, 19, 32, 33}, {1140, 1153, 1154}, {0, 0}},
            {{0, 32, 40, 39}, {1153, 990, 988}, {0, 0}},
            {{0, 35, 8, 7}, {1156, 1128, 1127}, {0, 0}},
            {{0, 29, 23, 24}, {1150, 1144, 1145}, {0, 0}},
            {{0, 39, 38, 34}, {988, 987, 1155}, {0, 0}},
            {{0, 17, 14, 14}, {1137, 1158, 1139}, {0, 0}},
            {{0, 33, 4, 19}, {1154, 1124, 1140}, {0, 0}},
            {{0, 39, 33, 32}, {988, 1154, 1153}, {0, 0}},
            {{0, 31, 20, 4}, {1152, 1141, 1124}, {0, 0}},
            {{0, 34, 33, 39}, {1155, 1154, 988}, {0, 0}},
            {{0, 36, 34, 38}, {1157, 1155, 987}, {0, 0}},
            {{0, 4, 25, 31}, {1124, 1146, 1152}, {0, 0}},
            {{0, 37, 41, 35}, {986, 989, 1156}, {0, 0}},
            {{0, 29, 34, 36}, {1150, 1155, 1157}, {0, 0}},
            {{0, 29, 36, 21}, {1150, 1157, 1142}, {0, 0}},
            {{0, 35, 32, 19}, {1156, 1153, 1140}, {0, 0}},
            {{0, 4, 12, 9}, {1124, 1132, 1129}, {0, 0}},
            {{0, 36, 7, 21}, {1157, 1127, 1142}, {0, 0}},
            {{0, 20, 31, 29}, {1141, 1152, 1150}, {0, 0}},
            {{0, 4, 33, 22}, {1124, 1154, 1143}, {0, 0}},
            {{0, 7, 36, 35}, {1127, 1157, 1156}, {0, 0}},
            {{0, 31, 23, 29}, {1152, 1144, 1150}, {0, 0}},
            {{0, 33, 34, 24}, {1154, 1155, 1145}, {0, 0}},
            {{0, 2, 0, 14}, {1122, 1120, 1139}, {0, 0}},
            {{0, 4, 9, 19}, {1124, 1129, 1140}, {0, 0}},
            {{0, 21, 20, 29}, {1142, 1141, 1150}, {0, 0}},
            {{0, 22, 24, 25}, {1143, 1145, 1146}, {0, 0}},
            {{0, 24, 22, 33}, {1145, 1143, 1154}, {0, 0}},
            {{0, 12, 4, 14}, {1132, 1124, 1134}, {0, 0}},
            {{0, 0, 17, 14}, {1120, 1137, 1139}, {0, 0}},
            {{0, 13, 18, 14}, {1133, 1138, 1139}, {0, 0}},
            {{0, 38, 37, 36}, {987, 986, 1157}, {0, 0}},
            {{0, 35, 36, 37}, {1156, 1157, 986}, {0, 0}},
            {{0, 41, 40, 32}, {989, 990, 1153}, {0, 0}},
        },
        .prims07 = {
            {{26, 23, 31, 30}, {1151, 1152, 1144, 1147}},
            {{6, 3, 15, 16}, {1136, 1135, 1123, 1126}},
            {{28, 25, 24, 27}, {1148, 1145, 1146, 1149}},
            {{5, 3, 0, 2}, {1122, 1120, 1123, 1125}},
            {{14, 17, 12, 14}, {1134, 1132, 1137, 1158}},
            {{2, 14, 18, 5}, {1125, 1138, 1139, 1122}},
            {{6, 1, 0, 3}, {1123, 1120, 1121, 1126}},
            {{14, 13, 14, 14}, {1158, 1139, 1133, 1134}},
            {{12, 17, 16, 11}, {1131, 1136, 1137, 1132}},
            {{16, 15, 10, 11}, {1131, 1130, 1135, 1136}},
            {{18, 13, 10, 15}, {1135, 1130, 1133, 1138}},
            {{5, 18, 15, 3}, {1123, 1135, 1138, 1125}},
            {{14, 20, 21, 13}, {1133, 1142, 1141, 1134}},
            {{28, 30, 31, 25}, {1146, 1152, 1151, 1149}},
            {{26, 27, 24, 23}, {1144, 1145, 1148, 1147}},
            {{26, 30, 28, 27}, {1148, 1149, 1151, 1147}},
            {{9, 8, 35, 19}, {1140, 1156, 1128, 1129}},
            {{1, 6, 16, 17}, {1137, 1136, 1126, 1121}},
            {{12, 11, 8, 9}, {1129, 1128, 1131, 1132}},
            {{11, 10, 7, 8}, {1128, 1127, 1130, 1131}},
            {{13, 21, 7, 10}, {1130, 1127, 1142, 1133}},
        },
        .transform = {{0, 0, 47}, 0, {4096, 4096, 4096}, 0, {3990, 27141, -244}, 0},
    },
    /* node 27: type 1, parent 26, next sibling -1, first child 28, next root -1 */
    .node27 = {
        .header = {
            .type = 1,
            .vertex_count = 37, .normal_base = 1159, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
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
        .group0 = { {{38, 38, 25, 1}, 39}, {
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
            {{0, 41, 35, 32}, {1079, 1195, 1192}, {0, 0}},
            {{0, 14, 20, 4}, {1173, 1180, 1163}, {0, 0}},
            {{0, 22, 4, 25}, {1182, 1163, 1185}, {0, 0}},
            {{0, 29, 34, 24}, {1189, 1194, 1184}, {0, 0}},
            {{0, 17, 1, 0}, {1176, 1160, 1159}, {0, 0}},
            {{0, 33, 32, 19}, {1193, 1192, 1179}, {0, 0}},
            {{0, 39, 40, 32}, {1078, 1080, 1192}, {0, 0}},
            {{0, 7, 8, 35}, {1166, 1167, 1195}, {0, 0}},
            {{0, 24, 23, 29}, {1184, 1183, 1189}, {0, 0}},
            {{0, 34, 38, 39}, {1194, 1077, 1078}, {0, 0}},
            {{0, 14, 12, 17}, {1178, 1171, 1176}, {0, 0}},
            {{0, 19, 4, 33}, {1179, 1163, 1193}, {0, 0}},
            {{0, 32, 33, 39}, {1192, 1193, 1078}, {0, 0}},
            {{0, 4, 20, 31}, {1163, 1180, 1191}, {0, 0}},
            {{0, 39, 33, 34}, {1078, 1193, 1194}, {0, 0}},
            {{0, 38, 34, 36}, {1077, 1194, 1196}, {0, 0}},
            {{0, 31, 25, 4}, {1191, 1185, 1163}, {0, 0}},
            {{0, 35, 41, 37}, {1195, 1079, 1076}, {0, 0}},
            {{0, 36, 34, 29}, {1196, 1194, 1189}, {0, 0}},
            {{0, 21, 36, 29}, {1181, 1196, 1189}, {0, 0}},
            {{0, 19, 32, 35}, {1179, 1192, 1195}, {0, 0}},
            {{0, 9, 12, 4}, {1168, 1171, 1163}, {0, 0}},
            {{0, 21, 7, 36}, {1181, 1166, 1196}, {0, 0}},
            {{0, 29, 31, 20}, {1189, 1191, 1180}, {0, 0}},
            {{0, 22, 33, 4}, {1182, 1193, 1163}, {0, 0}},
            {{0, 35, 36, 7}, {1195, 1196, 1166}, {0, 0}},
            {{0, 29, 23, 31}, {1189, 1183, 1191}, {0, 0}},
            {{0, 24, 34, 33}, {1184, 1194, 1193}, {0, 0}},
            {{0, 14, 0, 2}, {1178, 1159, 1161}, {0, 0}},
            {{0, 19, 9, 4}, {1179, 1168, 1163}, {0, 0}},
            {{0, 29, 20, 21}, {1189, 1180, 1181}, {0, 0}},
            {{0, 25, 24, 22}, {1185, 1184, 1182}, {0, 0}},
            {{0, 33, 22, 24}, {1193, 1182, 1184}, {0, 0}},
            {{0, 14, 4, 12}, {1173, 1163, 1171}, {0, 0}},
            {{0, 14, 17, 0}, {1178, 1176, 1159}, {0, 0}},
            {{0, 14, 18, 13}, {1178, 1177, 1172}, {0, 0}},
            {{0, 36, 37, 38}, {1196, 1076, 1077}, {0, 0}},
            {{0, 37, 36, 35}, {1076, 1196, 1195}, {0, 0}},
            {{0, 32, 40, 41}, {1192, 1080, 1079}, {0, 0}},
        },
        .prims07 = {
            {{26, 30, 31, 23}, {1183, 1191, 1190, 1186}},
            {{6, 16, 15, 3}, {1162, 1174, 1175, 1165}},
            {{28, 27, 24, 25}, {1185, 1184, 1187, 1188}},
            {{5, 2, 0, 3}, {1162, 1159, 1161, 1164}},
            {{14, 12, 14, 14}, {1197, 1178, 1171, 1173}},
            {{2, 5, 18, 14}, {1178, 1177, 1164, 1161}},
            {{6, 3, 0, 1}, {1160, 1159, 1162, 1165}},
            {{14, 14, 14, 13}, {1172, 1178, 1197, 1173}},
            {{12, 11, 16, 17}, {1176, 1175, 1170, 1171}},
            {{16, 11, 10, 15}, {1174, 1169, 1170, 1175}},
            {{18, 15, 10, 13}, {1172, 1169, 1174, 1177}},
            {{5, 3, 15, 18}, {1177, 1174, 1162, 1164}},
            {{14, 13, 21, 20}, {1180, 1181, 1172, 1173}},
            {{28, 25, 31, 30}, {1190, 1191, 1185, 1188}},
            {{26, 23, 24, 27}, {1187, 1184, 1183, 1186}},
            {{26, 27, 28, 30}, {1190, 1188, 1187, 1186}},
            {{9, 19, 35, 8}, {1167, 1195, 1179, 1168}},
            {{1, 17, 16, 6}, {1165, 1175, 1176, 1160}},
            {{12, 9, 8, 11}, {1170, 1167, 1168, 1171}},
            {{11, 8, 7, 10}, {1169, 1166, 1167, 1170}},
            {{13, 10, 7, 21}, {1181, 1166, 1169, 1172}},
        },
        .transform = {{0, -2048, -94}, 0, {4096, 4096, 4096}, 0, {-7959, 574, 0}, 0},
    },
    /* node 28: type 1, parent 27, next sibling -1, first child 29, next root -1 */
    .node28 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 1198, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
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
        .group0 = { {{38, 38, 25, 1}, 38}, {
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
            {{0, 14, 17, 40}, {1212, 1215, 989}, {0, 0}},
            {{0, 13, 26, 36}, {1211, 1224, 1234}, {0, 0}},
            {{0, 7, 16, 11}, {1205, 1214, 1209}, {0, 0}},
            {{0, 32, 30, 23}, {1230, 1228, 1221}, {0, 0}},
            {{0, 28, 14, 15}, {1226, 1212, 1213}, {0, 0}},
            {{0, 14, 41, 39}, {1212, 990, 988}, {0, 0}},
            {{0, 17, 33, 2}, {1215, 1231, 1200}, {0, 0}},
            {{0, 11, 6, 7}, {1209, 1204, 1205}, {0, 0}},
            {{0, 39, 38, 16}, {988, 987, 1214}, {0, 0}},
            {{0, 9, 10, 35}, {1207, 1208, 1233}, {0, 0}},
            {{0, 15, 37, 28}, {1213, 1235, 1226}, {0, 0}},
            {{0, 39, 15, 14}, {988, 1213, 1212}, {0, 0}},
            {{0, 16, 15, 39}, {1214, 1213, 988}, {0, 0}},
            {{0, 18, 16, 38}, {1216, 1214, 987}, {0, 0}},
            {{0, 37, 35, 13}, {1235, 1233, 1211}, {0, 0}},
            {{0, 42, 40, 17}, {986, 989, 1215}, {0, 0}},
            {{0, 23, 29, 32}, {1221, 1227, 1230}, {0, 0}},
            {{0, 11, 16, 18}, {1209, 1214, 1216}, {0, 0}},
            {{0, 11, 18, 25}, {1209, 1216, 1223}, {0, 0}},
            {{0, 2, 33, 3}, {1200, 1231, 1201}, {0, 0}},
            {{0, 17, 14, 28}, {1215, 1212, 1226}, {0, 0}},
            {{0, 18, 2, 25}, {1216, 1200, 1223}, {0, 0}},
            {{0, 26, 13, 11}, {1224, 1211, 1209}, {0, 0}},
            {{0, 37, 15, 35}, {1235, 1213, 1233}, {0, 0}},
            {{0, 36, 27, 23}, {1234, 1225, 1221}, {0, 0}},
            {{0, 2, 18, 17}, {1200, 1216, 1215}, {0, 0}},
            {{0, 13, 6, 11}, {1211, 1204, 1209}, {0, 0}},
            {{0, 15, 16, 7}, {1213, 1214, 1205}, {0, 0}},
            {{0, 28, 37, 31}, {1226, 1235, 1229}, {0, 0}},
            {{0, 31, 34, 28}, {1229, 1232, 1226}, {0, 0}},
            {{0, 36, 37, 13}, {1234, 1235, 1211}, {0, 0}},
            {{0, 25, 26, 11}, {1223, 1224, 1209}, {0, 0}},
            {{0, 24, 3, 27}, {1222, 1201, 1225}, {0, 0}},
            {{0, 23, 27, 3}, {1221, 1225, 1201}, {0, 0}},
            {{0, 7, 35, 15}, {1205, 1233, 1213}, {0, 0}},
            {{0, 27, 36, 26}, {1225, 1234, 1224}, {0, 0}},
            {{0, 35, 7, 9}, {1233, 1205, 1207}, {0, 0}},
            {{0, 3, 24, 2}, {1201, 1222, 1200}, {0, 0}},
            {{0, 25, 2, 24}, {1223, 1200, 1222}, {0, 0}},
            {{0, 29, 23, 3}, {1227, 1221, 1201}, {0, 0}},
            {{0, 38, 42, 18}, {987, 986, 1216}, {0, 0}},
            {{0, 17, 18, 42}, {1215, 1216, 986}, {0, 0}},
            {{0, 40, 41, 14}, {989, 990, 1212}, {0, 0}},
        },
        .prims07 = {
            {{8, 6, 13, 12}, {1210, 1211, 1204, 1206}},
            {{19, 20, 24, 27}, {1225, 1222, 1218, 1217}},
            {{30, 37, 36, 23}, {1221, 1234, 1235, 1228}},
            {{1, 22, 21, 0}, {1198, 1219, 1220, 1199}},
            {{0, 5, 4, 1}, {1199, 1202, 1203, 1198}},
            {{5, 26, 25, 4}, {1202, 1223, 1224, 1203}},
            {{34, 29, 3, 33}, {1231, 1201, 1227, 1232}},
            {{20, 4, 25, 24}, {1222, 1223, 1202, 1218}},
            {{1, 4, 20, 22}, {1220, 1218, 1202, 1199}},
            {{19, 27, 26, 5}, {1203, 1224, 1225, 1217}},
            {{34, 33, 17, 28}, {1226, 1215, 1231, 1232}},
            {{10, 12, 13, 35}, {1233, 1211, 1210, 1208}},
            {{8, 9, 7, 6}, {1204, 1205, 1207, 1206}},
            {{12, 10, 9, 8}, {1206, 1207, 1208, 1210}},
            {{0, 21, 19, 5}, {1203, 1217, 1219, 1198}},
            {{21, 22, 20, 19}, {1217, 1218, 1220, 1219}},
            {{34, 31, 32, 29}, {1227, 1230, 1229, 1232}},
            {{30, 32, 31, 37}, {1235, 1229, 1230, 1228}},
        },
        .transform = {{-85, 2048, -47}, 0, {4096, 4096, 4096}, 0, {-7894, 543, -53}, 0},
    },
    /* node 29: type 1, parent 28, next sibling -1, first child -1, next root -1 */
    .node29 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 1236, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 5,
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
        .group0 = { {{38, 38, 25, 1}, 38}, {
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
            {{0, 40, 17, 14}, {1079, 1253, 1250}, {0, 0}},
            {{0, 36, 26, 13}, {1272, 1262, 1249}, {0, 0}},
            {{0, 11, 16, 7}, {1247, 1252, 1243}, {0, 0}},
            {{0, 23, 30, 32}, {1259, 1266, 1268}, {0, 0}},
            {{0, 15, 14, 28}, {1251, 1250, 1264}, {0, 0}},
            {{0, 39, 41, 14}, {1078, 1080, 1250}, {0, 0}},
            {{0, 2, 33, 17}, {1238, 1269, 1253}, {0, 0}},
            {{0, 7, 6, 11}, {1243, 1242, 1247}, {0, 0}},
            {{0, 16, 38, 39}, {1252, 1077, 1078}, {0, 0}},
            {{0, 35, 10, 9}, {1271, 1246, 1245}, {0, 0}},
            {{0, 28, 37, 15}, {1264, 1273, 1251}, {0, 0}},
            {{0, 14, 15, 39}, {1250, 1251, 1078}, {0, 0}},
            {{0, 39, 15, 16}, {1078, 1251, 1252}, {0, 0}},
            {{0, 38, 16, 18}, {1077, 1252, 1254}, {0, 0}},
            {{0, 13, 35, 37}, {1249, 1271, 1273}, {0, 0}},
            {{0, 17, 40, 42}, {1253, 1079, 1076}, {0, 0}},
            {{0, 32, 29, 23}, {1268, 1265, 1259}, {0, 0}},
            {{0, 18, 16, 11}, {1254, 1252, 1247}, {0, 0}},
            {{0, 25, 18, 11}, {1261, 1254, 1247}, {0, 0}},
            {{0, 3, 33, 2}, {1239, 1269, 1238}, {0, 0}},
            {{0, 28, 14, 17}, {1264, 1250, 1253}, {0, 0}},
            {{0, 25, 2, 18}, {1261, 1238, 1254}, {0, 0}},
            {{0, 11, 13, 26}, {1247, 1249, 1262}, {0, 0}},
            {{0, 35, 15, 37}, {1271, 1251, 1273}, {0, 0}},
            {{0, 23, 27, 36}, {1259, 1263, 1272}, {0, 0}},
            {{0, 17, 18, 2}, {1253, 1254, 1238}, {0, 0}},
            {{0, 11, 6, 13}, {1247, 1242, 1249}, {0, 0}},
            {{0, 7, 16, 15}, {1243, 1252, 1251}, {0, 0}},
            {{0, 31, 37, 28}, {1267, 1273, 1264}, {0, 0}},
            {{0, 28, 34, 31}, {1264, 1270, 1267}, {0, 0}},
            {{0, 13, 37, 36}, {1249, 1273, 1272}, {0, 0}},
            {{0, 11, 26, 25}, {1247, 1262, 1261}, {0, 0}},
            {{0, 27, 3, 24}, {1263, 1239, 1260}, {0, 0}},
            {{0, 3, 27, 23}, {1239, 1263, 1259}, {0, 0}},
            {{0, 15, 35, 7}, {1251, 1271, 1243}, {0, 0}},
            {{0, 26, 36, 27}, {1262, 1272, 1263}, {0, 0}},
            {{0, 9, 7, 35}, {1245, 1243, 1271}, {0, 0}},
            {{0, 2, 24, 3}, {1238, 1260, 1239}, {0, 0}},
            {{0, 24, 2, 25}, {1260, 1238, 1261}, {0, 0}},
            {{0, 3, 23, 29}, {1239, 1259, 1265}, {0, 0}},
            {{0, 18, 42, 38}, {1254, 1076, 1077}, {0, 0}},
            {{0, 42, 18, 17}, {1076, 1254, 1253}, {0, 0}},
            {{0, 14, 41, 40}, {1250, 1080, 1079}, {0, 0}},
        },
        .prims07 = {
            {{8, 12, 13, 6}, {1242, 1249, 1248, 1244}},
            {{19, 27, 24, 20}, {1256, 1260, 1263, 1255}},
            {{30, 23, 36, 37}, {1273, 1272, 1259, 1266}},
            {{1, 0, 21, 22}, {1258, 1257, 1236, 1237}},
            {{0, 1, 4, 5}, {1241, 1240, 1237, 1236}},
            {{5, 4, 25, 26}, {1262, 1261, 1240, 1241}},
            {{34, 33, 3, 29}, {1265, 1239, 1269, 1270}},
            {{20, 24, 25, 4}, {1240, 1261, 1260, 1256}},
            {{1, 22, 20, 4}, {1240, 1256, 1258, 1237}},
            {{19, 5, 26, 27}, {1263, 1262, 1241, 1255}},
            {{34, 28, 17, 33}, {1269, 1253, 1264, 1270}},
            {{10, 35, 13, 12}, {1248, 1249, 1271, 1246}},
            {{8, 6, 7, 9}, {1245, 1243, 1242, 1244}},
            {{12, 8, 9, 10}, {1246, 1245, 1244, 1248}},
            {{0, 5, 19, 21}, {1257, 1255, 1241, 1236}},
            {{21, 19, 20, 22}, {1258, 1256, 1255, 1257}},
            {{34, 29, 32, 31}, {1267, 1268, 1265, 1270}},
            {{30, 37, 31, 32}, {1268, 1267, 1273, 1266}},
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
