/* BAG1 Kelly costume-2 model: BAG1 PLAYER4/P_KERYA4.DFS child 0 in the BAG2 layout. */
/* Generated once by tools/kelly1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 24 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[32];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group4;
    u32 copy_out[22];
    Bag2Prim06 prims06[25];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[7];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group0;
    u32 copy_out[11];
    u32 copy_in[8];
    Bag2Prim06 prims06[27];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[31];
    Bag2NodeTransform transform;
} Kelly1AltModelNode02;

/* node 3: type 1, parent 0, next sibling 4, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[31];
    Bag2NodeTransform transform;
} Kelly1AltModelNode03;

/* node 4: type 1, parent 0, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    Bag2Prim06 prims06[12];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Kelly1AltModelNode04;

/* node 5: type 1, parent 3, next sibling -1, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[24];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode05;

/* node 6: type 1, parent 5, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[42];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[31]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;
    u32 copy_in[6];
    Bag2Prim06 prims06[66];
    Bag2Prim07 prims07[11];
    Bag2NodeTransform transform;
} Kelly1AltModelNode06;

/* node 7: type 1, parent 2, next sibling -1, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[24];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode07;

/* node 8: type 1, parent 7, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[42];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[31]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;
    u32 copy_in[6];
    Bag2Prim06 prims06[66];
    Bag2Prim07 prims07[11];
    Bag2NodeTransform transform;
} Kelly1AltModelNode08;

/* node 9: type 1, parent 1, next sibling -1, first child 10, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[11];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    u32 copy_out[11];
    u32 copy_in[2];
    Bag2Prim06 prims06[4];
    Bag2Prim08 prims08[1];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kelly1AltModelNode09;

/* node 10: type 1, parent 9, next sibling 11, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    u32 copy_out[9];
    u32 copy_in[14];
    Bag2Prim06 prims06[57];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode10;

/* node 11: type 1, parent 9, next sibling 12, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    u32 copy_out[9];
    u32 copy_in[14];
    Bag2Prim06 prims06[59];
    Bag2Prim08 prims08[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode11;

/* node 12: type 1, parent 9, next sibling -1, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[12];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    u32 copy_out[8];
    u32 copy_in[8];
    Bag2Prim06 prims06[18];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode12;

/* node 13: type 1, parent 12, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[148];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[63]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[75]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group10;
    u32 copy_out[7];
    u32 copy_in[6];
    Bag2Prim06 prims06[214];
    Bag2Prim07 prims07[8];
    Bag2Prim08 prims08[59];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} Kelly1AltModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    u32 copy_out[8];
    u32 copy_in[9];
    Bag2Prim06 prims06[27];
    Bag2Prim07 prims07[3];
    Bag2NodeTransform transform;
} Kelly1AltModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[12];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    u32 copy_out[6];
    u32 copy_in[8];
    Bag2Prim06 prims06[18];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode15;

/* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[6];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[8];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kelly1AltModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[13];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kelly1AltModelNode17;

/* node 18: type 1, parent 11, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[42];
    Bag2NodeTransform transform;
} Kelly1AltModelNode18;

/* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    u32 copy_out[5];
    u32 copy_in[6];
    Bag2Prim06 prims06[27];
    Bag2Prim07 prims07[3];
    Bag2NodeTransform transform;
} Kelly1AltModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[66];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[31]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[31]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group2;
    u32 copy_in[5];
    Bag2Prim06 prims06[89];
    Bag2Prim07 prims07[23];
    Bag2NodeTransform transform;
} Kelly1AltModelNode20;

/* node 21: type 1, parent 10, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[42];
    Bag2NodeTransform transform;
} Kelly1AltModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    u32 copy_out[5];
    u32 copy_in[6];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kelly1AltModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[35];
    Bag2Prim07 prims07[7];
    Bag2NodeTransform transform;
} Kelly1AltModelNode23;

/* node 24: type 1, parent -1, next sibling -1, first child 25, next root 28 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[26];
    Bag2NodeTransform transform;
} Kelly1AltModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[26];
    Bag2NodeTransform transform;
} Kelly1AltModelNode25;

/* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[43];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[43]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[31];
    Bag2Prim07 prims07[29];
    Bag2NodeTransform transform;
} Kelly1AltModelNode26;

/* node 27: type 1, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[43];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[43]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[31];
    Bag2Prim07 prims07[29];
    Bag2NodeTransform transform;
} Kelly1AltModelNode27;

/* node 28: type 4, parent -1, next sibling -1, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[13];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[7];
    Bag2NodeTransform transform;
} Kelly1AltModelNode28;

/* node 29: type 4, parent 28, next sibling 30, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode29;

/* node 30: type 4, parent 28, next sibling 31, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode30;

/* node 31: type 4, parent 28, next sibling -1, first child 32, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kelly1AltModelNode31;

/* node 32: type 4, parent 31, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[20];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[16];
    Bag2NodeTransform transform;
} Kelly1AltModelNode32;

/* node 33: type 4, parent 30, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[20];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[16];
    Bag2NodeTransform transform;
} Kelly1AltModelNode33;

/* node 34: type 4, parent 29, next sibling -1, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Kelly1AltModelNode34;

/* node 35: type 4, parent 34, next sibling 36, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1AltModelNode35;

/* node 36: type 4, parent 34, next sibling 37, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1AltModelNode36;

/* node 37: type 4, parent 34, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[26];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kelly1AltModelNode37;

/* node 38: type 4, parent 36, next sibling -1, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1AltModelNode38;

/* node 39: type 4, parent 38, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kelly1AltModelNode39;

/* node 40: type 4, parent 35, next sibling -1, first child 41, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1AltModelNode40;

/* node 41: type 4, parent 40, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kelly1AltModelNode41;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[42];
    Kelly1AltModelNode00 node00;
    Kelly1AltModelNode01 node01;
    Kelly1AltModelNode02 node02;
    Kelly1AltModelNode03 node03;
    Kelly1AltModelNode04 node04;
    Kelly1AltModelNode05 node05;
    Kelly1AltModelNode06 node06;
    Kelly1AltModelNode07 node07;
    Kelly1AltModelNode08 node08;
    Kelly1AltModelNode09 node09;
    Kelly1AltModelNode10 node10;
    Kelly1AltModelNode11 node11;
    Kelly1AltModelNode12 node12;
    Kelly1AltModelNode13 node13;
    Kelly1AltModelNode14 node14;
    Kelly1AltModelNode15 node15;
    Kelly1AltModelNode16 node16;
    Kelly1AltModelNode17 node17;
    Kelly1AltModelNode18 node18;
    Kelly1AltModelNode19 node19;
    Kelly1AltModelNode20 node20;
    Kelly1AltModelNode21 node21;
    Kelly1AltModelNode22 node22;
    Kelly1AltModelNode23 node23;
    Kelly1AltModelNode24 node24;
    Kelly1AltModelNode25 node25;
    Kelly1AltModelNode26 node26;
    Kelly1AltModelNode27 node27;
    Kelly1AltModelNode28 node28;
    Kelly1AltModelNode29 node29;
    Kelly1AltModelNode30 node30;
    Kelly1AltModelNode31 node31;
    Kelly1AltModelNode32 node32;
    Kelly1AltModelNode33 node33;
    Kelly1AltModelNode34 node34;
    Kelly1AltModelNode35 node35;
    Kelly1AltModelNode36 node36;
    Kelly1AltModelNode37 node37;
    Kelly1AltModelNode38 node38;
    Kelly1AltModelNode39 node39;
    Kelly1AltModelNode40 node40;
    Kelly1AltModelNode41 node41;
} Kelly1AltModel;
_Static_assert(sizeof(Kelly1AltModel) == 49028, "Kelly1AltModel: model block size");

const Kelly1AltModel kelly1_alt_model = {
    .node_count = 42,
    .links = {
        {-1, -1, 1, 24}, {0, 2, 9, -1}, {0, 3, 7, -1}, {0, 4, 5, -1}, {0, -1, -1, -1},
        {3, -1, 6, -1}, {5, -1, -1, -1}, {2, -1, 8, -1}, {7, -1, -1, -1}, {1, -1, 10, -1},
        {9, 11, 21, -1}, {9, 12, 18, -1}, {9, -1, 13, -1}, {12, -1, 14, -1}, {13, -1, 15, -1},
        {14, -1, 16, -1}, {15, -1, 17, -1}, {16, -1, -1, -1}, {11, -1, 19, -1}, {18, -1, 20, -1},
        {19, -1, -1, -1}, {10, -1, 22, -1}, {21, -1, 23, -1}, {22, -1, -1, -1}, {-1, -1, 25, 28},
        {24, -1, 26, -1}, {25, -1, 27, -1}, {26, -1, -1, -1}, {-1, -1, 29, -1}, {28, 30, 34, -1},
        {28, 31, 33, -1}, {28, -1, 32, -1}, {31, -1, -1, -1}, {30, -1, -1, -1}, {29, -1, 35, -1},
        {34, 36, 40, -1}, {34, 37, 38, -1}, {34, -1, -1, -1}, {36, -1, 39, -1}, {38, -1, -1, -1},
        {35, -1, 41, -1}, {40, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 24 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 32, .normal_base = 0, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 22, .copy_in_count = 0,
            .prim_count = {[6] = 25, [7] = 2, [8] = 7, [9] = 4},
            .bbox = {
                {-3786, -1176, -4032, 0}, {3595, 4646, 2000, 0}, {-3786, -1176, -4032, 0},
                {3595, -1176, -4032, 0}, {-3786, -1176, 2000, 0}, {-3786, 4646, -4032, 0},
            },
        },
        .vertices = {
            {-2692, 3846, 709, 0}, {3439, 1045, -2433, 0}, {-3686, 1045, -2453, 0},
            {-2015, 1380, -4033, 0}, {-1925, 4612, -1030, 0}, {0, 4646, -731, 0},
            {-373, -1177, -1066, 0}, {-368, -899, -2437, 0}, {-1755, -233, -3299, 0},
            {-2199, 1150, 1062, 0}, {-1733, 3169, 2001, 0}, {368, -899, -2420, 0},
            {-1859, 3383, -3225, 0}, {-3388, 2769, -2056, 0}, {-3786, 1988, -293, 0},
            {2692, 3846, 709, 0}, {2199, 1150, 1035, 0}, {1733, 3169, 2001, 0},
            {1755, -233, -3364, 0}, {2015, 1380, -4030, 0}, {3388, 2769, -2056, 0},
            {3595, 1966, -294, 0}, {373, -1177, -1069, 0}, {1848, 3383, -3225, 0},
            {563, -931, 190, 0}, {1925, 4612, -1030, 0}, {-563, -931, 205, 0}, {0, 3056, 1949, 0},
            {-413, -334, 1057, 0}, {413, -334, 1055, 0}, {-3349, 3038, 0, 0}, {3279, 3027, 0, 0},
        },
        .group0 = { {{255, 197, 205, 0}, 7}, {
            {-1815, 153, -3669, 0}, {-10, -3743, -1664, 0}, {-869, -2360, -3233, 0},
            {-1081, 2885, -2699, 0}, {945, -2346, -3222, 0}, {1932, 84, -3611, 0},
            {1077, 2886, -2700, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 7}, {
            {-1815, 153, -3669, 0}, {-10, -3743, -1664, 0}, {-869, -2360, -3233, 0},
            {-1081, 2885, -2699, 0}, {945, -2346, -3222, 0}, {1932, 84, -3611, 0},
            {1077, 2886, -2700, 0},
        } },
        .group2 = { {{255, 140, 178, 0}, 28}, {
            {-3440, 2096, 742, 0}, {3537, -244, -2052, 0}, {-3400, 90, -2283, 0},
            {-1815, 153, -3669, 0}, {-1946, 3311, -1424, 0}, {0, 3604, -1946, 0},
            {8, -4096, -21, 0}, {-10, -3743, -1664, 0}, {-869, -2360, -3233, 0},
            {-2159, -1659, 3060, 0}, {-2246, -478, 3392, 0}, {-1081, 2885, -2699, 0},
            {-3336, 1998, -1287, 0}, {-3824, 654, 1315, 0}, {3533, 1921, 778, 0},
            {2252, -1648, 2999, 0}, {2317, -581, 3327, 0}, {945, -2346, -3222, 0},
            {1932, 84, -3611, 0}, {3500, 1752, -1207, 0}, {3863, 275, 1332, 0},
            {1077, 2886, -2700, 0}, {795, -3549, 1885, 0}, {1943, 3311, -1428, 0},
            {-765, -3550, 1895, 0}, {3, -1047, 3960, 0}, {-3611, 1457, 1270, 0},
            {3714, 1102, 1331, 0},
        } },
        .group3 = { {{255, 127, 178, 0}, 9}, {
            {-2159, -1659, 3060, 0}, {-2246, -478, 3392, 0}, {2252, -1648, 2999, 0},
            {2317, -581, 3327, 0}, {795, -3549, 1885, 0}, {-765, -3550, 1895, 0},
            {3, -1047, 3960, 0}, {-707, -2049, 3475, 0}, {741, -2055, 3465, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 9}, {
            {-2159, -1659, 3060, 0}, {-2246, -478, 3392, 0}, {2252, -1648, 2999, 0},
            {2317, -581, 3327, 0}, {795, -3549, 1885, 0}, {-765, -3550, 1895, 0},
            {3, -1047, 3960, 0}, {-707, -2049, 3475, 0}, {741, -2055, 3465, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 6), BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(9, 9), BAG2_COPY_OUT(14, 14),
            BAG2_COPY_OUT(2, 2), BAG2_COPY_OUT(8, 8), BAG2_COPY_OUT(7, 7), BAG2_COPY_OUT(22, 22),
            BAG2_COPY_OUT(11, 11), BAG2_COPY_OUT(18, 18), BAG2_COPY_OUT(1, 1),
            BAG2_COPY_OUT(21, 21), BAG2_COPY_OUT(16, 16), BAG2_COPY_OUT(24, 24),
            BAG2_COPY_OUT(10, 10), BAG2_COPY_OUT(0, 0), BAG2_COPY_OUT(4, 4), BAG2_COPY_OUT(5, 5),
            BAG2_COPY_OUT(25, 25), BAG2_COPY_OUT(15, 15), BAG2_COPY_OUT(17, 17),
            BAG2_COPY_OUT(27, 27),
        },
        .prims06 = {
            {{0, 14, 30, 10}, {27, 40, 24}, {0, 0}},
            {{0, 5, 12, 23}, {19, 25, 35}, {0, 0}},
            {{0, 20, 23, 19}, {33, 35, 32}, {0, 0}},
            {{0, 15, 25, 20}, {28, 37, 33}, {0, 0}},
            {{0, 4, 13, 12}, {18, 26, 25}, {0, 0}},
            {{0, 21, 16, 17}, {34, 29, 30}, {0, 0}},
            {{0, 14, 2, 13}, {27, 16, 26}, {0, 0}},
            {{0, 19, 18, 1}, {32, 31, 15}, {0, 0}},
            {{0, 13, 2, 3}, {26, 16, 17}, {0, 0}},
            {{0, 2, 8, 3}, {16, 22, 17}, {0, 0}},
            {{0, 23, 20, 25}, {35, 33, 37}, {0, 0}},
            {{0, 23, 25, 5}, {35, 37, 19}, {0, 0}},
            {{0, 5, 4, 12}, {19, 18, 25}, {0, 0}},
            {{0, 13, 4, 0}, {26, 18, 14}, {0, 0}},
            {{0, 13, 0, 30}, {26, 14, 40}, {0, 0}},
            {{0, 31, 15, 20}, {41, 28, 33}, {0, 0}},
            {{0, 17, 15, 31}, {30, 28, 41}, {0, 0}},
            {{0, 30, 0, 10}, {40, 14, 24}, {0, 0}},
            {{0, 21, 31, 20}, {34, 41, 33}, {0, 0}},
            {{0, 19, 1, 20}, {32, 15, 33}, {0, 0}},
            {{0, 3, 12, 13}, {17, 25, 26}, {0, 0}},
            {{0, 13, 30, 14}, {26, 40, 27}, {0, 0}},
            {{0, 20, 1, 21}, {33, 15, 34}, {0, 0}},
            {{0, 10, 9, 14}, {24, 23, 27}, {0, 0}},
            {{0, 17, 31, 21}, {30, 41, 34}, {0, 0}},
        },
        .prims07 = {
            {{22, 6, 26, 24}, {36, 38, 20, 20}},
            {{11, 7, 6, 22}, {20, 20, 21, 21}},
        },
        .prims08 = {
            {{0, 28, 26, 9}, {49, 47, 42}, {58, 56, 51}, {{37, 144}, {34, 158}, {3, 118}}, 0x00, 4},
            {{0, 29, 27, 17}, {50, 48, 45}, {59, 57, 54}, {{54, 144}, {45, 89}, {77, 87}}, 0x00, 4},
            {{0, 16, 24, 29}, {44, 46, 50}, {53, 55, 59}, {{88, 118}, {57, 158}, {54, 144}}, 0x00, 4},
            {{0, 28, 27, 29}, {49, 48, 50}, {58, 57, 59}, {{37, 144}, {45, 89}, {54, 144}}, 0x00, 4},
            {{0, 10, 27, 28}, {43, 48, 49}, {52, 57, 58}, {{14, 87}, {45, 89}, {37, 144}}, 0x00, 4},
            {{0, 9, 10, 28}, {42, 43, 49}, {51, 52, 58}, {{3, 118}, {14, 87}, {37, 144}}, 0x00, 4},
            {{0, 29, 17, 16}, {50, 45, 44}, {59, 54, 53}, {{54, 144}, {77, 87}, {88, 118}}, 0x00, 4},
        },
        .prims09 = {
            {{23, 12, 3, 19}, {5, 0, 3, 6}, {12, 7, 10, 13}, {{161, 120}, {87, 120}, {90, 87}, {158, 87}}, 0x00, 5, {0, 0}},
            {{7, 11, 18, 8}, {2, 4, 1, 1}, {9, 11, 8, 8}, {{87, 151}, {162, 151}, {131, 162}, {117, 162}}, 0x00, 5, {0, 0}},
            {{28, 29, 24, 26}, {47, 46, 50, 49}, {56, 55, 59, 58}, {{34, 158}, {57, 158}, {54, 144}, {37, 144}}, 0x00, 4, {0, 0}},
            {{18, 19, 3, 8}, {2, 0, 5, 4}, {9, 7, 12, 11}, {{87, 151}, {87, 120}, {161, 120}, {162, 151}}, 0x00, 5, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 25558, 1284}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 9, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 60, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 8,
            .prim_count = {[6] = 27, [7] = 4},
            .bbox = {
                {-2692, -2151, -1866, 0}, {2692, 2369, 2000, 0}, {-2692, -2151, -1866, 0},
                {2692, -2151, -1866, 0}, {-2692, -2151, 2000, 0}, {-2692, 2369, -1866, 0},
            },
        },
        .vertices = {
            {-1376, 696, 1675, 0}, {1376, 696, 1675, 0}, {-297, 664, 1832, 0},
            {-2143, -381, 562, 0}, {2143, -381, 562, 0}, {0, -824, 1728, 0}, {-1052, -701, 1907, 0},
            {-809, 691, 2000, 0}, {809, 691, 2000, 0}, {1043, -701, 1907, 0},
            {-2245, 1712, -1484, 0}, {2244, 1712, -1484, 0}, {24, 2369, -1867, 0},
            {-2279, 874, 867, 0}, {297, 664, 1832, 0}, {2279, 874, 867, 0}, {12, 904, -1453, 0},
            {2085, 558, -1411, 0}, {-2085, 558, -1411, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 19}, {
            {-2719, -408, 3036, 0}, {2715, -417, 3038, 0}, {646, -154, 4042, 0},
            {-3882, 199, 1292, 0}, {3881, 198, 1296, 0}, {-2, -235, 4089, 0}, {-1274, -87, 3892, 0},
            {-43, -100, 4095, 0}, {41, -103, 4094, 0}, {1267, -90, 3894, 0},
            {-3524, -735, -1954, 0}, {3524, -735, -1953, 0}, {2, -762, -4025, 0},
            {-3750, -760, 1462, 0}, {-646, -154, 4042, 0}, {3750, -760, 1462, 0},
            {0, -746, -4028, 0}, {2677, -892, -2969, 0}, {-2677, -893, -2969, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(7, 263), BAG2_COPY_OUT(0, 256),
            BAG2_COPY_OUT(10, 266), BAG2_COPY_OUT(12, 268), BAG2_COPY_OUT(11, 267),
            BAG2_COPY_OUT(15, 271), BAG2_COPY_OUT(1, 257), BAG2_COPY_OUT(8, 264),
            BAG2_COPY_OUT(14, 270), BAG2_COPY_OUT(13, 269),
        },
        .copy_in = {
            BAG2_COPY_IN(0, 19), BAG2_COPY_IN(10, 20), BAG2_COPY_IN(15, 21), BAG2_COPY_IN(17, 22),
            BAG2_COPY_IN(4, 23), BAG2_COPY_IN(25, 24), BAG2_COPY_IN(5, 25), BAG2_COPY_IN(27, 26),
        },
        .prims06 = {
            {{0, 19, 23, 3}, {14, 18, 63}, {0, 0}},
            {{0, 6, 0, 7}, {66, 60, 67}, {0, 0}},
            {{0, 3, 0, 6}, {63, 60, 66}, {0, 0}},
            {{0, 24, 21, 4}, {37, 28, 64}, {0, 0}},
            {{0, 1, 15, 4}, {61, 75, 64}, {0, 0}},
            {{0, 4, 21, 22}, {64, 28, 30}, {0, 0}},
            {{0, 5, 6, 7}, {65, 66, 67}, {0, 0}},
            {{0, 22, 9, 4}, {30, 69, 64}, {0, 0}},
            {{0, 4, 9, 1}, {64, 69, 61}, {0, 0}},
            {{0, 8, 1, 9}, {68, 61, 69}, {0, 0}},
            {{0, 3, 13, 0}, {63, 73, 60}, {0, 0}},
            {{0, 10, 13, 3}, {70, 73, 63}, {0, 0}},
            {{0, 4, 15, 11}, {64, 75, 71}, {0, 0}},
            {{0, 8, 9, 5}, {68, 69, 65}, {0, 0}},
            {{0, 26, 20, 6}, {39, 24, 66}, {0, 0}},
            {{0, 2, 14, 5}, {62, 74, 65}, {0, 0}},
            {{0, 5, 14, 8}, {65, 74, 68}, {0, 0}},
            {{0, 7, 2, 5}, {67, 62, 65}, {0, 0}},
            {{0, 9, 22, 26}, {69, 30, 39}, {0, 0}},
            {{0, 26, 5, 9}, {39, 65, 69}, {0, 0}},
            {{0, 6, 5, 26}, {66, 65, 39}, {0, 0}},
            {{0, 4, 11, 17}, {64, 71, 77}, {0, 0}},
            {{0, 18, 10, 3}, {78, 70, 63}, {0, 0}},
            {{0, 3, 20, 19}, {63, 24, 14}, {0, 0}},
            {{0, 6, 20, 3}, {66, 24, 63}, {0, 0}},
            {{0, 17, 24, 4}, {77, 37, 64}, {0, 0}},
            {{0, 3, 23, 18}, {63, 18, 78}, {0, 0}},
        },
        .prims07 = {
            {{24, 17, 16, 25}, {19, 76, 77, 37}},
            {{23, 25, 16, 18}, {78, 76, 19, 18}},
            {{17, 11, 12, 16}, {76, 72, 71, 77}},
            {{18, 16, 12, 10}, {70, 72, 76, 78}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 5207, 308}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 7, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 79, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 31},
            .bbox = {
                {-1987, -9291, -2410, 0}, {1963, 1590, 2051, 0}, {-2697, -9291, 797, 0},
                {-1058, -9291, -2899, 0}, {949, -9291, 2413, 0}, {-2697, 1590, 797, 0},
            },
        },
        .vertices = {
            {369, -7384, -1569, 0}, {-19, -8183, 1062, 0}, {-1216, -8235, 1108, 0},
            {-1156, -7421, -1435, 0}, {-1988, -2931, 204, 0}, {111, -2132, 1934, 0},
            {1963, -774, 126, 0}, {287, -2179, -2251, 0}, {-1102, -2796, 1435, 0},
            {886, -8906, -302, 0}, {-1678, -9291, -393, 0}, {-1083, -2856, -1893, 0},
            {1457, -1402, 1241, 0}, {-1930, -2947, -860, 0}, {1635, -1278, -1705, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 15}, {
            {1751, -633, -3649, 0}, {1924, -669, 3554, 0}, {-2391, -334, 3309, 0},
            {-1737, -391, -3689, 0}, {-3948, 118, 1085, 0}, {273, -355, 4071, 0},
            {4087, 144, 226, 0}, {276, -393, -4068, 0}, {-2384, -178, 3326, 0},
            {4021, -723, 298, 0}, {-3978, -262, -942, 0}, {-2422, -352, -3284, 0},
            {3019, -229, 2759, 0}, {-3923, 91, -1176, 0}, {3004, -41, -2784, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 514), BAG2_COPY_OUT(10, 522), BAG2_COPY_OUT(3, 515),
            BAG2_COPY_OUT(0, 512), BAG2_COPY_OUT(9, 521), BAG2_COPY_OUT(1, 513),
        },
        .copy_in = {
            BAG2_COPY_IN(16, 15), BAG2_COPY_IN(21, 16), BAG2_COPY_IN(24, 17), BAG2_COPY_IN(22, 18),
            BAG2_COPY_IN(1, 19), BAG2_COPY_IN(11, 20), BAG2_COPY_IN(18, 21),
        },
        .prims06 = {
            {{0, 1, 5, 12}, {80, 84, 91}, {0, 0}},
            {{0, 8, 17, 15}, {87, 36, 29}, {0, 0}},
            {{0, 13, 4, 10}, {92, 83, 89}, {0, 0}},
            {{0, 14, 7, 0}, {93, 86, 79}, {0, 0}},
            {{0, 5, 1, 2}, {84, 80, 81}, {0, 0}},
            {{0, 3, 0, 7}, {82, 79, 86}, {0, 0}},
            {{0, 4, 18, 17}, {83, 20, 36}, {0, 0}},
            {{0, 2, 10, 4}, {81, 89, 83}, {0, 0}},
            {{0, 6, 16, 19}, {85, 34, 15}, {0, 0}},
            {{0, 18, 4, 13}, {20, 83, 92}, {0, 0}},
            {{0, 11, 7, 21}, {90, 86, 31}, {0, 0}},
            {{0, 14, 19, 21}, {93, 15, 31}, {0, 0}},
            {{0, 12, 6, 9}, {91, 85, 88}, {0, 0}},
            {{0, 16, 6, 12}, {34, 85, 91}, {0, 0}},
            {{0, 9, 6, 14}, {88, 85, 93}, {0, 0}},
            {{0, 14, 0, 9}, {93, 79, 88}, {0, 0}},
            {{0, 17, 8, 4}, {36, 87, 83}, {0, 0}},
            {{0, 15, 16, 12}, {29, 34, 91}, {0, 0}},
            {{0, 11, 13, 10}, {90, 92, 89}, {0, 0}},
            {{0, 12, 5, 15}, {91, 84, 29}, {0, 0}},
            {{0, 21, 7, 14}, {31, 86, 93}, {0, 0}},
            {{0, 19, 14, 6}, {15, 93, 85}, {0, 0}},
            {{0, 20, 13, 11}, {21, 92, 90}, {0, 0}},
            {{0, 11, 21, 20}, {90, 31, 21}, {0, 0}},
            {{0, 2, 8, 5}, {81, 87, 84}, {0, 0}},
            {{0, 7, 11, 3}, {86, 90, 82}, {0, 0}},
            {{0, 10, 3, 11}, {89, 82, 90}, {0, 0}},
            {{0, 4, 8, 2}, {83, 87, 81}, {0, 0}},
            {{0, 9, 1, 12}, {88, 80, 91}, {0, 0}},
            {{0, 15, 5, 8}, {29, 84, 87}, {0, 0}},
            {{0, 13, 20, 18}, {92, 21, 20}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4039}, 0, {2067, 375, -988}, 0},
    },
    /* node 3: type 1, parent 0, next sibling 4, first child 5, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 94, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 31},
            .bbox = {
                {-1993, -9291, -2078, 0}, {2036, 1612, 2344, 0}, {-2754, -9291, -625, 0},
                {874, -9291, -2452, 0}, {-938, -9291, 2983, 0}, {-2754, 1612, -625, 0},
            },
        },
        .vertices = {
            {159, -7419, 1572, 0}, {197, -8183, -1065, 0}, {-1217, -8235, -1111, 0},
            {-1157, -7421, 1438, 0}, {-1994, -2928, -224, 0}, {111, -2132, -1917, 0},
            {2036, -773, -145, 0}, {276, -2189, 2236, 0}, {-1091, -2785, -1458, 0},
            {1041, -8933, 303, 0}, {-1836, -9291, 393, 0}, {-1113, -2864, 1877, 0},
            {1220, -1524, -1242, 0}, {-1936, -2950, 843, 0}, {1635, -1283, 1688, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 15}, {
            {1509, -621, 3757, 0}, {2057, -566, -3497, 0}, {-2301, -313, -3374, 0},
            {-1606, -388, 3748, 0}, {-3929, 150, -1148, 0}, {422, -358, -4058, 0},
            {4061, -72, -531, 0}, {244, -353, 4073, 0}, {-2336, -197, -3359, 0},
            {4030, -680, -275, 0}, {-3969, -217, 990, 0}, {-2352, -318, 3338, 0},
            {2917, -299, -2860, 0}, {-3928, 132, 1152, 0}, {2859, -167, 2928, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 769), BAG2_COPY_OUT(9, 777), BAG2_COPY_OUT(0, 768),
            BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(10, 778), BAG2_COPY_OUT(2, 770),
        },
        .copy_in = {
            BAG2_COPY_IN(9, 15), BAG2_COPY_IN(14, 16), BAG2_COPY_IN(26, 17), BAG2_COPY_IN(6, 18),
            BAG2_COPY_IN(2, 19), BAG2_COPY_IN(7, 20), BAG2_COPY_IN(8, 21),
        },
        .prims06 = {
            {{0, 8, 5, 15}, {102, 99, 23}, {0, 0}},
            {{0, 10, 4, 13}, {104, 98, 107}, {0, 0}},
            {{0, 14, 6, 9}, {108, 100, 103}, {0, 0}},
            {{0, 5, 8, 2}, {99, 102, 96}, {0, 0}},
            {{0, 1, 12, 5}, {95, 106, 99}, {0, 0}},
            {{0, 7, 0, 3}, {101, 94, 97}, {0, 0}},
            {{0, 2, 8, 4}, {96, 102, 98}, {0, 0}},
            {{0, 21, 19, 14}, {22, 16, 108}, {0, 0}},
            {{0, 17, 18, 4}, {38, 20, 98}, {0, 0}},
            {{0, 11, 3, 10}, {105, 97, 104}, {0, 0}},
            {{0, 4, 8, 17}, {98, 102, 38}, {0, 0}},
            {{0, 13, 4, 18}, {107, 98, 20}, {0, 0}},
            {{0, 11, 13, 20}, {105, 107, 21}, {0, 0}},
            {{0, 6, 14, 19}, {100, 108, 16}, {0, 0}},
            {{0, 15, 5, 12}, {23, 99, 106}, {0, 0}},
            {{0, 0, 7, 14}, {94, 101, 108}, {0, 0}},
            {{0, 9, 0, 14}, {103, 94, 108}, {0, 0}},
            {{0, 12, 6, 16}, {106, 100, 27}, {0, 0}},
            {{0, 12, 1, 9}, {106, 95, 103}, {0, 0}},
            {{0, 12, 16, 15}, {106, 27, 23}, {0, 0}},
            {{0, 14, 7, 21}, {108, 101, 22}, {0, 0}},
            {{0, 19, 16, 6}, {16, 27, 100}, {0, 0}},
            {{0, 21, 7, 11}, {22, 101, 105}, {0, 0}},
            {{0, 11, 20, 21}, {105, 21, 22}, {0, 0}},
            {{0, 3, 11, 7}, {97, 105, 101}, {0, 0}},
            {{0, 10, 13, 11}, {104, 107, 105}, {0, 0}},
            {{0, 5, 2, 1}, {99, 96, 95}, {0, 0}},
            {{0, 4, 10, 2}, {98, 104, 96}, {0, 0}},
            {{0, 9, 6, 12}, {103, 100, 106}, {0, 0}},
            {{0, 15, 17, 8}, {23, 38, 102}, {0, 0}},
            {{0, 18, 20, 13}, {20, 21, 107}, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4039}, 0, {-2067, 375, -988}, 0},
    },
    /* node 4: type 1, parent 0, next sibling -1, first child -1, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 109, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 12, [7] = 12},
            .bbox = {
                {-1280, -1280, -1108, 0}, {1280, 1280, 1108, 0}, {-1280, -1280, -1108, 0},
                {1280, -1280, -1108, 0}, {-1280, -1280, 1108, 0}, {-1280, 1280, -1108, 0},
            },
        },
        .vertices = {
            {0, -1280, 0, 0}, {0, 1280, 0, 0}, {905, -905, 0, 0}, {1280, 0, 0, 0}, {905, 905, 0, 0},
            {453, -905, -784, 0}, {640, 0, -1109, 0}, {453, 905, -784, 0}, {-453, -905, -784, 0},
            {-640, 0, -1109, 0}, {-453, 905, -784, 0}, {-905, -905, 0, 0}, {-1280, 0, 0, 0},
            {-905, 905, 0, 0}, {-453, -905, 784, 0}, {-640, 0, 1109, 0}, {-453, 905, 784, 0},
            {453, -905, 784, 0}, {640, 0, 1109, 0}, {453, 905, 784, 0},
        },
        .group0 = { {{229, 191, 204, 0}, 20}, {
            {0, -4096, 0, 0}, {0, 4096, 0, 0}, {2835, -2956, 0, 0}, {4096, 0, 0, 0},
            {2835, 2956, 0, 0}, {1417, -2956, -2455, 0}, {2048, 0, -3547, 0},
            {1417, 2956, -2455, 0}, {-1417, -2956, -2455, 0}, {-2048, 0, -3547, 0},
            {-1417, 2956, -2455, 0}, {-2835, -2956, 0, 0}, {-4096, 0, 0, 0}, {-2835, 2956, 0, 0},
            {-1417, -2956, 2455, 0}, {-2048, 0, 3547, 0}, {-1417, 2956, 2455, 0},
            {1417, -2956, 2455, 0}, {2048, 0, 3547, 0}, {1417, 2956, 2455, 0},
        } },
        .prims06 = {
            {{0, 0, 2, 5}, {109, 111, 114}, {0, 0}},
            {{0, 1, 7, 4}, {110, 116, 113}, {0, 0}},
            {{0, 0, 5, 8}, {109, 114, 117}, {0, 0}},
            {{0, 1, 10, 7}, {110, 119, 116}, {0, 0}},
            {{0, 0, 8, 11}, {109, 117, 120}, {0, 0}},
            {{0, 1, 13, 10}, {110, 122, 119}, {0, 0}},
            {{0, 0, 11, 14}, {109, 120, 123}, {0, 0}},
            {{0, 1, 16, 13}, {110, 125, 122}, {0, 0}},
            {{0, 0, 14, 17}, {109, 123, 126}, {0, 0}},
            {{0, 1, 19, 16}, {110, 128, 125}, {0, 0}},
            {{0, 0, 17, 2}, {109, 126, 111}, {0, 0}},
            {{0, 1, 4, 19}, {110, 113, 128}, {0, 0}},
        },
        .prims07 = {
            {{2, 3, 6, 5}, {114, 115, 112, 111}},
            {{7, 6, 3, 4}, {113, 112, 115, 116}},
            {{8, 5, 6, 9}, {118, 115, 114, 117}},
            {{10, 9, 6, 7}, {116, 115, 118, 119}},
            {{11, 8, 9, 12}, {121, 118, 117, 120}},
            {{10, 13, 12, 9}, {118, 121, 122, 119}},
            {{11, 12, 15, 14}, {123, 124, 121, 120}},
            {{13, 16, 15, 12}, {121, 124, 125, 122}},
            {{17, 14, 15, 18}, {127, 124, 123, 126}},
            {{16, 19, 18, 15}, {124, 127, 128, 125}},
            {{2, 17, 18, 3}, {112, 127, 126, 111}},
            {{19, 4, 3, 18}, {127, 112, 113, 128}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4680, -3269}, 0},
    },
    /* node 5: type 1, parent 3, next sibling -1, first child 6, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 129, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 24, [7] = 4},
            .bbox = {
                {-1728, -13275, -1181, 0}, {1726, 1576, 2709, 0}, {-2242, -13275, -565, 0},
                {770, -13275, -1813, 0}, {-730, -13275, 3084, 0}, {-2242, 1576, -565, 0},
            },
        },
        .vertices = {
            {519, -13276, 977, 0}, {16, -12632, 1988, 0}, {-953, -12315, -73, 0},
            {603, -421, -1181, 0}, {804, -1266, -947, 0}, {1065, -2229, 2340, 0},
            {-1517, -13137, 1038, 0}, {-910, -12640, 2039, 0}, {16, -12324, -83, 0},
            {-792, -416, -1027, 0}, {-743, -1267, -795, 0}, {870, -3135, -804, 0},
            {-985, -3237, -508, 0}, {-1728, -2005, 676, 0}, {1727, -1776, 496, 0},
            {-872, -2367, 2710, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 16}, {
            {4063, -483, -184, 0}, {2297, -365, 3372, 0}, {-2295, -194, -3387, 0},
            {1954, -168, -3596, 0}, {2294, -196, -3387, 0}, {2643, 463, 3095, 0},
            {-4094, -110, -67, 0}, {-1714, -216, 3714, 0}, {1810, -430, -3649, 0},
            {-2276, -653, -3342, 0}, {-1898, -575, -3584, 0}, {1809, -411, -3652, 0},
            {-2751, -149, -3031, 0}, {-4080, 211, -297, 0}, {4026, 87, -749, 0},
            {-2734, 455, 3015, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(8, 1288), BAG2_COPY_OUT(0, 1280), BAG2_COPY_OUT(1, 1281),
            BAG2_COPY_OUT(7, 1287), BAG2_COPY_OUT(6, 1286), BAG2_COPY_OUT(2, 1282),
        },
        .copy_in = {
            BAG2_COPY_IN(768, 16), BAG2_COPY_IN(769, 17), BAG2_COPY_IN(770, 18),
            BAG2_COPY_IN(777, 19), BAG2_COPY_IN(778, 20), BAG2_COPY_IN(771, 21),
        },
        .prims06 = {
            {{0, 4, 11, 14}, {133, 140, 143}, {0, 0}},
            {{0, 0, 14, 11}, {129, 143, 140}, {0, 0}},
            {{0, 21, 16, 5}, {97, 94, 134}, {0, 0}},
            {{0, 0, 1, 5}, {129, 130, 134}, {0, 0}},
            {{0, 19, 17, 3}, {103, 95, 132}, {0, 0}},
            {{0, 20, 9, 18}, {104, 138, 96}, {0, 0}},
            {{0, 4, 19, 3}, {133, 103, 132}, {0, 0}},
            {{0, 10, 9, 20}, {139, 138, 104}, {0, 0}},
            {{0, 10, 20, 12}, {139, 104, 141}, {0, 0}},
            {{0, 14, 19, 4}, {143, 103, 133}, {0, 0}},
            {{0, 19, 14, 5}, {103, 143, 134}, {0, 0}},
            {{0, 20, 21, 15}, {104, 97, 144}, {0, 0}},
            {{0, 6, 2, 12}, {135, 131, 141}, {0, 0}},
            {{0, 11, 8, 0}, {140, 137, 129}, {0, 0}},
            {{0, 12, 13, 6}, {141, 142, 135}, {0, 0}},
            {{0, 5, 16, 19}, {134, 94, 103}, {0, 0}},
            {{0, 6, 13, 15}, {135, 142, 144}, {0, 0}},
            {{0, 15, 7, 6}, {144, 136, 135}, {0, 0}},
            {{0, 5, 15, 21}, {134, 144, 97}, {0, 0}},
            {{0, 5, 14, 0}, {134, 143, 129}, {0, 0}},
            {{0, 13, 12, 20}, {142, 141, 104}, {0, 0}},
            {{0, 10, 12, 11}, {139, 141, 140}, {0, 0}},
            {{0, 15, 13, 20}, {144, 142, 104}, {0, 0}},
            {{0, 11, 4, 10}, {140, 133, 139}, {0, 0}},
        },
        .prims07 = {
            {{2, 8, 11, 12}, {141, 140, 137, 131}},
            {{7, 15, 5, 1}, {130, 134, 144, 136}},
            {{9, 3, 17, 18}, {96, 95, 132, 138}},
            {{3, 9, 10, 4}, {133, 139, 138, 132}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-349, -8995, 24}, 0},
    },
    /* node 6: type 1, parent 5, next sibling -1, first child -1, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 42, .normal_base = 145, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 66, [7] = 11},
            .bbox = {
                {-1165, -3979, -9240, 0}, {2583, 716, 2190, 0}, {-1165, -3979, -9240, 0},
                {2583, -3979, -9240, 0}, {-1165, -3979, 2190, 0}, {-1165, 716, -9240, 0},
            },
        },
        .vertices = {
            {-542, -140, 1135, 0}, {-608, -2095, 2094, 0}, {722, -3979, 2185, 0},
            {-441, -1617, -3151, 0}, {-739, -918, -3151, 0}, {298, 238, -4117, 0},
            {794, 716, -3151, 0}, {-246, 238, -3151, 0}, {1202, -3570, -7389, 0},
            {87, -918, -4517, 0}, {298, 238, -2185, 0}, {-751, 185, -1096, 0},
            {-1136, -1864, 736, 0}, {-1062, -3979, -466, 0}, {2408, -3979, -456, 0},
            {-1090, -3979, -3751, 0}, {2583, -3979, -2680, 0}, {-577, -3979, -5859, 0},
            {-1166, -2094, -3848, 0}, {1888, -1778, -3151, 0}, {-632, -3979, 2190, 0},
            {1481, -918, -1785, 0}, {2171, -918, -3151, 0}, {1203, -2606, -6076, 0},
            {269, -1915, -4171, 0}, {1280, 238, -4117, 0}, {1791, 238, -3151, 0},
            {1280, 238, -2185, 0}, {2436, -2008, -2928, 0}, {432, -3979, -6917, 0},
            {-573, -2605, -5863, 0}, {1481, -918, -4517, 0}, {1317, -1858, -4191, 0},
            {1202, -3979, -9241, 0}, {1857, -3979, -6898, 0}, {2403, -2975, -5294, 0},
            {2403, -3979, -5292, 0}, {680, -2107, 2007, 0}, {643, -132, 1084, 0},
            {2176, -1787, -550, 0}, {643, 176, -1105, 0}, {109, -801, -1825, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 31}, {
            {-2517, 1418, 2904, 0}, {-1661, 1165, 3558, 0}, {1462, -2757, 2652, 0},
            {53, 3476, -2167, 0}, {178, 3740, -1660, 0}, {-2407, 2028, -2621, 0},
            {-4036, 283, 640, 0}, {-2791, -2994, 165, 0}, {3248, -2248, 1083, 0},
            {-2208, -3440, -255, 0}, {3487, -2148, -38, 0}, {-3077, -2312, -1402, 0},
            {-3463, 1799, -1243, 0}, {3708, 1454, -956, 0}, {-2352, -932, 3222, 0},
            {2391, 3043, -1342, 0}, {603, 3373, -2244, 0}, {-499, 3796, -1456, 0},
            {3414, 2191, -567, 0}, {-2766, 322, -3004, 0}, {-2061, 2496, -2511, 0},
            {2040, 2506, -2517, 0}, {315, 3720, -1685, 0}, {3614, 125, -1924, 0},
            {3455, 1772, -1306, 0}, {2840, -2896, -571, 0}, {2388, 898, 3204, 0},
            {1961, 1516, 3261, 0}, {3577, 1822, 815, 0}, {2689, 2223, -2145, 0},
            {546, 2757, -2979, 0},
        } },
        .group1 = { {{229, 191, 204, 0}, 17}, {
            {-3782, -1570, 111, 0}, {-4059, 339, -430, 0}, {-1941, 2646, -2451, 0},
            {24, 4096, 0, 0}, {-2894, 2899, 21, 0}, {-1602, 313, -3757, 0}, {-1453, 2904, 2496, 0},
            {3708, 1454, -956, 0}, {2787, 559, 2950, 0}, {4065, 273, 422, 0},
            {-1882, -1518, -3306, 0}, {1219, 2630, -2894, 0}, {3226, 2491, -409, 0},
            {2056, 2594, 2413, 0}, {2544, 292, -3197, 0}, {2040, 2506, -2517, 0},
            {-2570, 525, 3146, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1286, 42), BAG2_COPY_IN(1280, 43), BAG2_COPY_IN(1287, 44),
            BAG2_COPY_IN(1288, 45), BAG2_COPY_IN(1282, 46), BAG2_COPY_IN(1281, 47),
        },
        .prims06 = {
            {{0, 0, 1, 12}, {145, 146, 151}, {0, 0}},
            {{0, 3, 4, 41}, {176, 177, 192}, {0, 0}},
            {{0, 5, 6, 7}, {178, 179, 180}, {0, 0}},
            {{0, 7, 6, 10}, {180, 179, 182}, {0, 0}},
            {{0, 5, 7, 4}, {178, 180, 177}, {0, 0}},
            {{0, 5, 4, 9}, {178, 177, 181}, {0, 0}},
            {{0, 11, 42, 12}, {150, 135, 151}, {0, 0}},
            {{0, 13, 14, 15}, {152, 153, 154}, {0, 0}},
            {{0, 15, 14, 16}, {154, 153, 155}, {0, 0}},
            {{0, 15, 17, 18}, {154, 156, 157}, {0, 0}},
            {{0, 13, 15, 18}, {152, 154, 157}, {0, 0}},
            {{0, 19, 21, 22}, {183, 184, 185}, {0, 0}},
            {{0, 25, 26, 6}, {187, 188, 179}, {0, 0}},
            {{0, 26, 27, 6}, {188, 189, 179}, {0, 0}},
            {{0, 27, 10, 6}, {189, 182, 179}, {0, 0}},
            {{0, 5, 25, 6}, {178, 187, 179}, {0, 0}},
            {{0, 22, 21, 27}, {185, 184, 189}, {0, 0}},
            {{0, 22, 27, 26}, {185, 189, 188}, {0, 0}},
            {{0, 31, 26, 25}, {190, 188, 187}, {0, 0}},
            {{0, 31, 22, 26}, {190, 185, 188}, {0, 0}},
            {{0, 9, 31, 25}, {181, 190, 187}, {0, 0}},
            {{0, 9, 25, 5}, {181, 187, 178}, {0, 0}},
            {{0, 21, 19, 28}, {160, 158, 163}, {0, 0}},
            {{0, 37, 38, 43}, {171, 172, 129}, {0, 0}},
            {{0, 37, 43, 39}, {171, 129, 173}, {0, 0}},
            {{0, 39, 43, 40}, {173, 129, 174}, {0, 0}},
            {{0, 38, 37, 1}, {172, 171, 146}, {0, 0}},
            {{0, 38, 1, 0}, {172, 146, 145}, {0, 0}},
            {{0, 39, 40, 21}, {173, 174, 160}, {0, 0}},
            {{0, 20, 13, 12}, {159, 152, 151}, {0, 0}},
            {{0, 37, 2, 20}, {171, 147, 159}, {0, 0}},
            {{0, 37, 20, 1}, {171, 159, 146}, {0, 0}},
            {{0, 13, 20, 2}, {152, 159, 147}, {0, 0}},
            {{0, 28, 16, 14}, {163, 155, 153}, {0, 0}},
            {{0, 28, 14, 39}, {163, 153, 173}, {0, 0}},
            {{0, 2, 37, 14}, {147, 171, 153}, {0, 0}},
            {{0, 14, 37, 39}, {153, 171, 173}, {0, 0}},
            {{0, 13, 2, 14}, {152, 147, 153}, {0, 0}},
            {{0, 23, 30, 29}, {161, 165, 164}, {0, 0}},
            {{0, 23, 29, 8}, {161, 164, 149}, {0, 0}},
            {{0, 29, 30, 17}, {164, 165, 156}, {0, 0}},
            {{0, 34, 8, 33}, {168, 149, 167}, {0, 0}},
            {{0, 33, 8, 29}, {167, 149, 164}, {0, 0}},
            {{0, 8, 34, 23}, {149, 168, 161}, {0, 0}},
            {{0, 23, 34, 35}, {161, 168, 169}, {0, 0}},
            {{0, 34, 36, 35}, {168, 170, 169}, {0, 0}},
            {{0, 17, 30, 18}, {156, 165, 157}, {0, 0}},
            {{0, 16, 28, 35}, {155, 163, 169}, {0, 0}},
            {{0, 16, 35, 36}, {155, 169, 170}, {0, 0}},
            {{0, 13, 18, 12}, {152, 157, 151}, {0, 0}},
            {{0, 12, 18, 11}, {151, 157, 150}, {0, 0}},
            {{0, 28, 19, 32}, {163, 158, 166}, {0, 0}},
            {{0, 32, 24, 23}, {166, 162, 161}, {0, 0}},
            {{0, 30, 23, 24}, {165, 161, 162}, {0, 0}},
            {{0, 32, 23, 35}, {166, 161, 169}, {0, 0}},
            {{0, 24, 18, 30}, {162, 157, 165}, {0, 0}},
            {{0, 35, 28, 32}, {169, 163, 166}, {0, 0}},
            {{0, 18, 24, 3}, {157, 162, 148}, {0, 0}},
            {{0, 34, 33, 29}, {168, 167, 164}, {0, 0}},
            {{0, 0, 42, 44}, {145, 135, 136}, {0, 0}},
            {{0, 42, 11, 46}, {135, 150, 131}, {0, 0}},
            {{0, 43, 38, 47}, {129, 172, 130}, {0, 0}},
            {{0, 40, 43, 45}, {174, 129, 137}, {0, 0}},
            {{0, 21, 28, 39}, {160, 163, 173}, {0, 0}},
            {{0, 12, 42, 0}, {151, 135, 145}, {0, 0}},
            {{0, 12, 1, 20}, {151, 146, 159}, {0, 0}},
        },
        .prims07 = {
            {{3, 24, 9, 4}, {177, 181, 186, 176}},
            {{10, 41, 4, 7}, {180, 177, 192, 182}},
            {{10, 27, 21, 41}, {192, 184, 189, 182}},
            {{19, 22, 31, 32}, {191, 190, 185, 183}},
            {{32, 31, 9, 24}, {186, 181, 190, 191}},
            {{41, 21, 40, 11}, {150, 174, 160, 175}},
            {{17, 15, 16, 36}, {170, 155, 154, 156}},
            {{29, 17, 36, 34}, {168, 170, 156, 164}},
            {{3, 41, 11, 18}, {157, 150, 175, 148}},
            {{45, 46, 11, 40}, {174, 150, 131, 137}},
            {{44, 47, 38, 0}, {145, 172, 130, 136}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-507, -12948, 1008}, 0},
    },
    /* node 7: type 1, parent 2, next sibling -1, first child 8, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 193, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 24, [7] = 4},
            .bbox = {
                {-1651, -13278, -2756, 0}, {1727, 1610, 1134, 0}, {-1967, -13278, 865, 0},
                {-1229, -13278, -2844, 0}, {1316, -13278, 1519, 0}, {-1967, 1610, 865, 0},
            },
        },
        .vertices = {
            {473, -13279, -1024, 0}, {15, -12635, -2035, 0}, {-867, -12318, 26, 0},
            {603, -421, 1134, 0}, {805, -1266, 900, 0}, {1066, -2239, -2388, 0},
            {-1380, -13140, -1085, 0}, {-828, -12643, -2086, 0}, {15, -12327, 36, 0},
            {-792, -416, 980, 0}, {-743, -1267, 748, 0}, {871, -3135, 757, 0},
            {-985, -3237, 461, 0}, {-1651, -2006, -723, 0}, {1727, -1776, -544, 0},
            {-871, -2361, -2757, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 16}, {
            {4063, -487, 182, 0}, {2362, -368, -3326, 0}, {-2354, -213, 3345, 0},
            {2036, 46, 3554, 0}, {2362, -100, 3345, 0}, {2729, 465, -3019, 0}, {-4093, -133, 54, 0},
            {-1778, -229, -3683, 0}, {1866, -435, 3620, 0}, {-2438, -640, 3229, 0},
            {-2022, -554, 3519, 0}, {1829, -416, 3641, 0}, {-2848, -115, 2941, 0},
            {-4075, 288, 297, 0}, {4027, 210, 719, 0}, {-2832, 466, -2923, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 1794), BAG2_COPY_OUT(6, 1798), BAG2_COPY_OUT(7, 1799),
            BAG2_COPY_OUT(1, 1793), BAG2_COPY_OUT(0, 1792), BAG2_COPY_OUT(8, 1800),
        },
        .copy_in = {
            BAG2_COPY_IN(512, 16), BAG2_COPY_IN(513, 17), BAG2_COPY_IN(514, 18),
            BAG2_COPY_IN(521, 19), BAG2_COPY_IN(522, 20), BAG2_COPY_IN(515, 21),
        },
        .prims06 = {
            {{0, 14, 11, 4}, {207, 204, 197}, {0, 0}},
            {{0, 11, 14, 0}, {204, 207, 193}, {0, 0}},
            {{0, 5, 16, 21}, {198, 79, 82}, {0, 0}},
            {{0, 5, 1, 0}, {198, 194, 193}, {0, 0}},
            {{0, 3, 17, 19}, {196, 80, 88}, {0, 0}},
            {{0, 18, 9, 20}, {81, 202, 89}, {0, 0}},
            {{0, 3, 19, 4}, {196, 88, 197}, {0, 0}},
            {{0, 20, 9, 10}, {89, 202, 203}, {0, 0}},
            {{0, 12, 20, 10}, {205, 89, 203}, {0, 0}},
            {{0, 4, 19, 14}, {197, 88, 207}, {0, 0}},
            {{0, 5, 14, 19}, {198, 207, 88}, {0, 0}},
            {{0, 20, 13, 15}, {89, 206, 208}, {0, 0}},
            {{0, 12, 2, 6}, {205, 195, 199}, {0, 0}},
            {{0, 0, 8, 11}, {193, 201, 204}, {0, 0}},
            {{0, 6, 13, 12}, {199, 206, 205}, {0, 0}},
            {{0, 19, 16, 5}, {88, 79, 198}, {0, 0}},
            {{0, 15, 13, 6}, {208, 206, 199}, {0, 0}},
            {{0, 6, 7, 15}, {199, 200, 208}, {0, 0}},
            {{0, 21, 15, 5}, {82, 208, 198}, {0, 0}},
            {{0, 0, 14, 5}, {193, 207, 198}, {0, 0}},
            {{0, 13, 20, 12}, {206, 89, 205}, {0, 0}},
            {{0, 11, 12, 10}, {204, 205, 203}, {0, 0}},
            {{0, 15, 21, 20}, {208, 82, 89}, {0, 0}},
            {{0, 10, 4, 11}, {203, 197, 204}, {0, 0}},
        },
        .prims07 = {
            {{2, 12, 11, 8}, {201, 204, 205, 195}},
            {{7, 1, 5, 15}, {208, 198, 194, 200}},
            {{18, 17, 3, 9}, {202, 196, 80, 81}},
            {{3, 4, 10, 9}, {202, 203, 197, 196}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-349, -8995, 24}, 0},
    },
    /* node 8: type 1, parent 7, next sibling -1, first child -1, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 42, .normal_base = 209, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 66, [7] = 11},
            .bbox = {
                {-1165, -3979, -2190, 0}, {2583, 716, 9240, 0}, {-1165, -3979, 9240, 0},
                {-1165, -3979, -2190, 0}, {2583, -3979, 9240, 0}, {-1165, 716, 9240, 0},
            },
        },
        .vertices = {
            {-542, -140, -1135, 0}, {-608, -2095, -2094, 0}, {722, -3979, -2185, 0},
            {-441, -1617, 3151, 0}, {-739, -918, 3151, 0}, {298, 238, 4116, 0}, {795, 716, 3151, 0},
            {-246, 238, 3151, 0}, {1203, -3570, 7388, 0}, {88, -918, 4517, 0}, {298, 238, 2185, 0},
            {-751, 185, 1096, 0}, {-1135, -1864, -736, 0}, {-1062, -3979, 466, 0},
            {2409, -3979, 456, 0}, {-1089, -3979, 3751, 0}, {2584, -3979, 2680, 0},
            {-577, -3979, 5858, 0}, {-1166, -2095, 3847, 0}, {1888, -1778, 3151, 0},
            {-631, -3979, -2190, 0}, {1481, -918, 1785, 0}, {2171, -918, 3151, 0},
            {1203, -2606, 6076, 0}, {269, -1915, 4171, 0}, {1280, 238, 4116, 0},
            {1791, 238, 3151, 0}, {1280, 238, 2185, 0}, {2436, -2009, 2928, 0},
            {432, -3979, 6917, 0}, {-572, -2605, 5863, 0}, {1481, -918, 4517, 0},
            {1317, -1858, 4191, 0}, {1202, -3979, 9240, 0}, {1858, -3979, 6897, 0},
            {2403, -2976, 5294, 0}, {2404, -3979, 5292, 0}, {680, -2107, -2007, 0},
            {643, -132, -1084, 0}, {2176, -1787, 550, 0}, {643, 176, 1105, 0}, {109, -801, 1825, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 31}, {
            {-2581, 1606, -2745, 0}, {-1661, 1165, -3558, 0}, {1462, -2757, -2653, 0},
            {53, 3476, 2167, 0}, {178, 3740, 1660, 0}, {-2401, 2312, 2381, 0},
            {-4022, 392, -671, 0}, {-2791, -2994, -165, 0}, {3248, -2248, -1083, 0},
            {-2208, -3440, 255, 0}, {3487, -2148, 38, 0}, {-3077, -2312, 1402, 0},
            {-3463, 1799, 1244, 0}, {3708, 1454, 956, 0}, {-2351, -932, -3222, 0},
            {2391, 3043, 1342, 0}, {603, 3373, 2244, 0}, {-499, 3796, 1456, 0},
            {3414, 2191, 567, 0}, {-2766, 322, 3004, 0}, {-2060, 2496, 2511, 0},
            {2040, 2506, 2517, 0}, {315, 3720, 1685, 0}, {3614, 125, 1924, 0},
            {3454, 1772, 1306, 0}, {2840, -2896, 571, 0}, {2389, 899, -3203, 0},
            {1968, 1517, -3257, 0}, {3574, 1825, -819, 0}, {2691, 2232, 2133, 0},
            {546, 2757, 2979, 0},
        } },
        .group1 = { {{229, 191, 204, 0}, 17}, {
            {-3782, -1570, -111, 0}, {-4059, 339, 430, 0}, {-1941, 2646, 2451, 0}, {23, 4096, 0, 0},
            {-2894, 2899, -21, 0}, {-1602, 313, 3757, 0}, {-1453, 2904, -2496, 0},
            {3708, 1454, 956, 0}, {2786, 559, -2950, 0}, {4065, 273, -422, 0},
            {-1882, -1518, 3306, 0}, {1219, 2630, 2894, 0}, {3226, 2491, 409, 0},
            {2056, 2594, -2413, 0}, {2544, 292, 3197, 0}, {2040, 2506, 2517, 0},
            {-2570, 525, -3146, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1798, 42), BAG2_COPY_IN(1792, 43), BAG2_COPY_IN(1799, 44),
            BAG2_COPY_IN(1800, 45), BAG2_COPY_IN(1794, 46), BAG2_COPY_IN(1793, 47),
        },
        .prims06 = {
            {{0, 12, 1, 0}, {215, 210, 209}, {0, 0}},
            {{0, 41, 4, 3}, {256, 241, 240}, {0, 0}},
            {{0, 7, 6, 5}, {244, 243, 242}, {0, 0}},
            {{0, 10, 6, 7}, {246, 243, 244}, {0, 0}},
            {{0, 4, 7, 5}, {241, 244, 242}, {0, 0}},
            {{0, 9, 4, 5}, {245, 241, 242}, {0, 0}},
            {{0, 12, 42, 11}, {215, 199, 214}, {0, 0}},
            {{0, 15, 14, 13}, {218, 217, 216}, {0, 0}},
            {{0, 16, 14, 15}, {219, 217, 218}, {0, 0}},
            {{0, 18, 17, 15}, {221, 220, 218}, {0, 0}},
            {{0, 18, 15, 13}, {221, 218, 216}, {0, 0}},
            {{0, 22, 21, 19}, {249, 248, 247}, {0, 0}},
            {{0, 6, 26, 25}, {243, 252, 251}, {0, 0}},
            {{0, 6, 27, 26}, {243, 253, 252}, {0, 0}},
            {{0, 6, 10, 27}, {243, 246, 253}, {0, 0}},
            {{0, 6, 25, 5}, {243, 251, 242}, {0, 0}},
            {{0, 27, 21, 22}, {253, 248, 249}, {0, 0}},
            {{0, 26, 27, 22}, {252, 253, 249}, {0, 0}},
            {{0, 25, 26, 31}, {251, 252, 254}, {0, 0}},
            {{0, 26, 22, 31}, {252, 249, 254}, {0, 0}},
            {{0, 25, 31, 9}, {251, 254, 245}, {0, 0}},
            {{0, 5, 25, 9}, {242, 251, 245}, {0, 0}},
            {{0, 28, 19, 21}, {227, 222, 224}, {0, 0}},
            {{0, 43, 38, 37}, {193, 236, 235}, {0, 0}},
            {{0, 39, 43, 37}, {237, 193, 235}, {0, 0}},
            {{0, 40, 43, 39}, {238, 193, 237}, {0, 0}},
            {{0, 1, 37, 38}, {210, 235, 236}, {0, 0}},
            {{0, 0, 1, 38}, {209, 210, 236}, {0, 0}},
            {{0, 21, 40, 39}, {224, 238, 237}, {0, 0}},
            {{0, 20, 1, 12}, {223, 210, 215}, {0, 0}},
            {{0, 20, 2, 37}, {223, 211, 235}, {0, 0}},
            {{0, 1, 20, 37}, {210, 223, 235}, {0, 0}},
            {{0, 2, 20, 13}, {211, 223, 216}, {0, 0}},
            {{0, 14, 16, 28}, {217, 219, 227}, {0, 0}},
            {{0, 39, 14, 28}, {237, 217, 227}, {0, 0}},
            {{0, 14, 37, 2}, {217, 235, 211}, {0, 0}},
            {{0, 39, 37, 14}, {237, 235, 217}, {0, 0}},
            {{0, 14, 2, 13}, {217, 211, 216}, {0, 0}},
            {{0, 29, 30, 23}, {228, 229, 225}, {0, 0}},
            {{0, 8, 29, 23}, {213, 228, 225}, {0, 0}},
            {{0, 17, 30, 29}, {220, 229, 228}, {0, 0}},
            {{0, 33, 8, 34}, {231, 213, 232}, {0, 0}},
            {{0, 29, 8, 33}, {228, 213, 231}, {0, 0}},
            {{0, 23, 34, 8}, {225, 232, 213}, {0, 0}},
            {{0, 35, 34, 23}, {233, 232, 225}, {0, 0}},
            {{0, 35, 36, 34}, {233, 234, 232}, {0, 0}},
            {{0, 18, 30, 17}, {221, 229, 220}, {0, 0}},
            {{0, 35, 28, 16}, {233, 227, 219}, {0, 0}},
            {{0, 36, 35, 16}, {234, 233, 219}, {0, 0}},
            {{0, 12, 18, 13}, {215, 221, 216}, {0, 0}},
            {{0, 11, 18, 12}, {214, 221, 215}, {0, 0}},
            {{0, 32, 19, 28}, {230, 222, 227}, {0, 0}},
            {{0, 23, 24, 32}, {225, 226, 230}, {0, 0}},
            {{0, 24, 23, 30}, {226, 225, 229}, {0, 0}},
            {{0, 35, 23, 32}, {233, 225, 230}, {0, 0}},
            {{0, 30, 18, 24}, {229, 221, 226}, {0, 0}},
            {{0, 32, 28, 35}, {230, 227, 233}, {0, 0}},
            {{0, 3, 24, 18}, {212, 226, 221}, {0, 0}},
            {{0, 29, 33, 34}, {228, 231, 232}, {0, 0}},
            {{0, 44, 42, 0}, {200, 199, 209}, {0, 0}},
            {{0, 46, 11, 42}, {195, 214, 199}, {0, 0}},
            {{0, 47, 38, 43}, {194, 236, 193}, {0, 0}},
            {{0, 45, 43, 40}, {201, 193, 238}, {0, 0}},
            {{0, 39, 28, 21}, {237, 227, 224}, {0, 0}},
            {{0, 0, 42, 12}, {209, 199, 215}, {0, 0}},
            {{0, 12, 13, 20}, {215, 216, 223}, {0, 0}},
        },
        .prims07 = {
            {{3, 4, 9, 24}, {250, 245, 241, 240}},
            {{10, 7, 4, 41}, {256, 241, 244, 246}},
            {{10, 41, 21, 27}, {253, 248, 256, 246}},
            {{19, 32, 31, 22}, {249, 254, 255, 247}},
            {{32, 24, 9, 31}, {254, 245, 250, 255}},
            {{41, 11, 40, 21}, {224, 238, 214, 239}},
            {{17, 36, 16, 15}, {218, 219, 234, 220}},
            {{29, 34, 36, 17}, {220, 234, 232, 228}},
            {{3, 18, 11, 41}, {239, 214, 221, 212}},
            {{45, 40, 11, 46}, {195, 214, 238, 201}},
            {{44, 0, 38, 47}, {194, 236, 209, 200}},
        },
        .transform = {{-4096, 0, 0}, 0, {4096, 4096, 4096}, 0, {-507, -12948, -1055}, 0},
    },
    /* node 9: type 1, parent 1, next sibling -1, first child 10, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 11, .normal_base = 257, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 2,
            .prim_count = {[6] = 4, [8] = 1, [9] = 1},
            .bbox = {
                {-369, -1681, -2471, 0}, {369, 4459, 2142, 0}, {-394, -1681, 2122, 0},
                {-168, -1681, -2485, 0}, {342, -1681, 2159, 0}, {-394, 4459, 2122, 0},
            },
        },
        .vertices = {
            {-370, 1780, 1620, 0}, {5, 3260, -107, 0}, {-5, 4460, -2010, 0}, {5, -160, 2143, 0},
            {-135, 2427, -2471, 0}, {0, 595, 1988, 0}, {369, 1780, 1620, 0}, {-222, 3201, 544, 0},
            {135, 2427, -2471, 0}, {221, 3190, 544, 0}, {0, 741, -2229, 0},
        },
        .group0 = { {{255, 127, 178, 0}, 3}, {
            {11, 1875, 3642, 0}, {0, 1213, 3912, 0}, {66, 3575, 1999, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {11, 1875, 3642, 0}, {0, 1213, 3912, 0}, {66, 3575, 1999, 0},
        } },
        .group2 = { {{255, 140, 178, 0}, 6}, {
            {99, 4075, 404, 0}, {0, 906, -3995, 0}, {0, 164, -4093, 0}, {0, 1213, 3912, 0},
            {66, 3575, 1999, 0}, {0, -583, -4054, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 2305), BAG2_COPY_OUT(7, 2311), BAG2_COPY_OUT(0, 2304),
            BAG2_COPY_OUT(5, 2309), BAG2_COPY_OUT(6, 2310), BAG2_COPY_OUT(9, 2313),
            BAG2_COPY_OUT(3, 2307), BAG2_COPY_OUT(2, 2306), BAG2_COPY_OUT(8, 2312),
            BAG2_COPY_OUT(10, 2314), BAG2_COPY_OUT(4, 2308),
        },
        .copy_in = {
            BAG2_COPY_IN(270, 11), BAG2_COPY_IN(258, 12),
        },
        .prims06 = {
            {{0, 3, 11, 12}, {74, 74, 62}, {0, 0}},
            {{0, 4, 10, 8}, {265, 268, 265}, {0, 0}},
            {{0, 2, 4, 8}, {264, 265, 265}, {0, 0}},
            {{0, 1, 9, 7}, {263, 267, 267}, {0, 0}},
        },
        .prims08 = {
            {{0, 6, 5, 0}, {257, 258, 257}, {260, 261, 260}, {{238, 60}, {226, 82}, {213, 60}}, 0x00, 3},
        },
        .prims09 = {
            {{9, 6, 0, 7}, {259, 257, 257, 259}, {262, 260, 260, 262}, {{218, 5}, {213, 60}, {238, 60}, {231, 5}}, 0x00, 3, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2345, 0}, 0},
    },
    /* node 10: type 1, parent 9, next sibling 11, first child 21, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 269, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 14,
            .prim_count = {[6] = 57, [7] = 1, [8] = 4},
            .bbox = {
                {-24, -3591, -3364, 0}, {3488, 2549, 2626, 0}, {-276, -3591, -3263, 0},
                {3215, -3591, -3434, 0}, {18, -3591, 2737, 0}, {-276, 2549, -3263, 0},
            },
        },
        .vertices = {
            {331, -1157, -2819, 0}, {2331, 1874, 1616, 0}, {1896, 2071, 198, 0},
            {1832, -2422, -2855, 0}, {3418, -908, 1105, 0}, {3193, -971, -1714, 0},
            {2217, 905, -727, 0}, {3336, -545, -420, 0}, {800, 1486, -334, 0},
            {529, -2122, -2932, 0}, {1373, 2438, 1505, 0}, {1046, 2189, 643, 0},
            {1209, 2455, 1833, 0}, {767, -2750, -2146, 0}, {1719, -598, -3003, 0},
            {2731, -2330, -2220, 0}, {3144, -417, -832, 0}, {2320, 241, -1276, 0},
            {979, 369, -1444, 0}, {2700, -654, -2431, 0}, {3489, 268, 2132, 0}, {555, 286, 2586, 0},
            {2288, 277, 2626, 0}, {2489, -2444, -1272, 0}, {1842, -2948, -1958, 0},
            {2954, -1484, -2669, 0}, {1776, -1510, -3364, 0}, {3176, -1833, -1967, 0},
            {3100, -1739, -1493, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 29}, {
            {-2794, 1426, -2634, 0}, {1940, 3031, 1956, 0}, {413, 3645, -1823, 0},
            {831, -2816, -2856, 0}, {3437, -2007, 968, 0}, {3986, 717, -613, 0},
            {1786, 2678, -2533, 0}, {3918, 60, -1192, 0}, {-140, 2903, -2887, 0},
            {-1824, -1372, -3401, 0}, {1408, 3843, -165, 0}, {-815, 3615, -1745, 0},
            {1159, 2212, 3247, 0}, {-918, -2243, -3302, 0}, {310, 2329, -3355, 0},
            {2643, -2852, -1287, 0}, {3860, 1187, -682, 0}, {1486, 3030, -2322, 0},
            {-679, 3089, -2603, 0}, {2694, 2370, -1976, 0}, {2046, 202, 3543, 0},
            {168, -244, 4085, 0}, {1157, 492, 3898, 0}, {3542, -2057, 63, 0},
            {1854, -2818, -2324, 0}, {2993, -133, -2794, 0}, {535, -294, -4050, 0},
            {3779, -1568, -205, 0}, {3695, -1204, 1295, 0},
        } },
        .group1 = { {{255, 127, 178, 0}, 3}, {
            {-2794, 1426, -2634, 0}, {-140, 2903, -2887, 0}, {-679, 3089, -2603, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {-2794, 1426, -2634, 0}, {-140, 2903, -2887, 0}, {-679, 3089, -2603, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 2571), BAG2_COPY_OUT(10, 2570), BAG2_COPY_OUT(12, 2572),
            BAG2_COPY_OUT(1, 2561), BAG2_COPY_OUT(20, 2580), BAG2_COPY_OUT(4, 2564),
            BAG2_COPY_OUT(7, 2567), BAG2_COPY_OUT(6, 2566), BAG2_COPY_OUT(2, 2562),
        },
        .copy_in = {
            BAG2_COPY_IN(256, 29), BAG2_COPY_IN(2304, 30), BAG2_COPY_IN(2311, 31),
            BAG2_COPY_IN(258, 32), BAG2_COPY_IN(2309, 33), BAG2_COPY_IN(2314, 34),
            BAG2_COPY_IN(263, 35), BAG2_COPY_IN(2307, 36), BAG2_COPY_IN(2305, 37),
            BAG2_COPY_IN(2306, 38), BAG2_COPY_IN(266, 39), BAG2_COPY_IN(268, 40),
            BAG2_COPY_IN(269, 41), BAG2_COPY_IN(2308, 42),
        },
        .prims06 = {
            {{0, 14, 19, 17}, {283, 288, 286}, {0, 0}},
            {{0, 36, 0, 33}, {74, 269, 266}, {0, 0}},
            {{0, 15, 3, 24}, {284, 272, 293}, {0, 0}},
            {{0, 2, 10, 11}, {271, 279, 280}, {0, 0}},
            {{0, 21, 42, 38}, {290, 265, 264}, {0, 0}},
            {{0, 21, 40, 34}, {290, 72, 268}, {0, 0}},
            {{0, 11, 8, 2}, {280, 277, 271}, {0, 0}},
            {{0, 13, 9, 36}, {282, 278, 74}, {0, 0}},
            {{0, 9, 0, 36}, {278, 269, 74}, {0, 0}},
            {{0, 35, 29, 24}, {67, 60, 293}, {0, 0}},
            {{0, 1, 20, 22}, {270, 289, 291}, {0, 0}},
            {{0, 5, 19, 25}, {274, 288, 294}, {0, 0}},
            {{0, 6, 17, 16}, {275, 286, 285}, {0, 0}},
            {{0, 23, 7, 16}, {292, 276, 285}, {0, 0}},
            {{0, 9, 3, 26}, {278, 272, 295}, {0, 0}},
            {{0, 14, 0, 9}, {283, 269, 278}, {0, 0}},
            {{0, 14, 26, 25}, {283, 295, 294}, {0, 0}},
            {{0, 11, 37, 31}, {280, 263, 267}, {0, 0}},
            {{0, 10, 2, 1}, {279, 271, 270}, {0, 0}},
            {{0, 16, 17, 19}, {285, 286, 288}, {0, 0}},
            {{0, 6, 2, 8}, {275, 271, 277}, {0, 0}},
            {{0, 8, 11, 31}, {277, 280, 267}, {0, 0}},
            {{0, 34, 42, 21}, {268, 265, 290}, {0, 0}},
            {{0, 38, 12, 21}, {264, 281, 290}, {0, 0}},
            {{0, 21, 22, 39}, {290, 291, 70}, {0, 0}},
            {{0, 0, 14, 18}, {269, 283, 287}, {0, 0}},
            {{0, 22, 21, 12}, {291, 290, 281}, {0, 0}},
            {{0, 12, 1, 22}, {281, 270, 291}, {0, 0}},
            {{0, 41, 23, 24}, {73, 292, 293}, {0, 0}},
            {{0, 3, 9, 13}, {272, 278, 282}, {0, 0}},
            {{0, 23, 39, 4}, {292, 70, 273}, {0, 0}},
            {{0, 24, 23, 15}, {293, 292, 284}, {0, 0}},
            {{0, 13, 24, 3}, {282, 293, 272}, {0, 0}},
            {{0, 32, 35, 13}, {62, 67, 282}, {0, 0}},
            {{0, 13, 36, 32}, {282, 74, 62}, {0, 0}},
            {{0, 17, 18, 14}, {286, 287, 283}, {0, 0}},
            {{0, 8, 18, 17}, {277, 287, 286}, {0, 0}},
            {{0, 17, 6, 8}, {286, 275, 277}, {0, 0}},
            {{0, 16, 7, 6}, {285, 276, 275}, {0, 0}},
            {{0, 24, 13, 35}, {293, 282, 67}, {0, 0}},
            {{0, 23, 41, 39}, {292, 73, 70}, {0, 0}},
            {{0, 19, 5, 16}, {288, 274, 285}, {0, 0}},
            {{0, 39, 40, 21}, {70, 72, 290}, {0, 0}},
            {{0, 27, 15, 23}, {296, 284, 292}, {0, 0}},
            {{0, 23, 4, 7}, {292, 273, 276}, {0, 0}},
            {{0, 16, 5, 28}, {285, 274, 297}, {0, 0}},
            {{0, 24, 29, 41}, {293, 60, 73}, {0, 0}},
            {{0, 1, 12, 10}, {270, 281, 279}, {0, 0}},
            {{0, 26, 14, 9}, {295, 283, 278}, {0, 0}},
            {{0, 3, 15, 25}, {272, 284, 294}, {0, 0}},
            {{0, 25, 15, 27}, {294, 284, 296}, {0, 0}},
            {{0, 25, 26, 3}, {294, 295, 272}, {0, 0}},
            {{0, 25, 19, 14}, {294, 288, 283}, {0, 0}},
            {{0, 27, 5, 25}, {296, 274, 294}, {0, 0}},
            {{0, 28, 5, 27}, {297, 274, 296}, {0, 0}},
            {{0, 27, 23, 28}, {296, 292, 297}, {0, 0}},
            {{0, 28, 23, 16}, {297, 292, 285}, {0, 0}},
        },
        .prims07 = {
            {{20, 4, 39, 22}, {291, 70, 273, 289}},
        },
        .prims08 = {
            {{0, 0, 30, 33}, {298, 257, 258}, {301, 260, 261}, {{240, 82}, {239, 59}, {221, 82}}, 0x00, 3},
            {{0, 30, 18, 8}, {257, 300, 299}, {260, 303, 302}, {{239, 59}, {255, 46}, {255, 0}}, 0x00, 3},
            {{0, 8, 31, 30}, {299, 259, 257}, {302, 262, 260}, {{255, 0}, {232, 5}, {239, 59}}, 0x00, 3},
            {{0, 18, 30, 0}, {300, 257, 298}, {303, 260, 301}, {{255, 46}, {239, 59}, {240, 82}}, 0x00, 3},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 1911, 0}, 0},
    },
    /* node 11: type 1, parent 9, next sibling 12, first child 18, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 304, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 14,
            .prim_count = {[6] = 59, [8] = 4},
            .bbox = {
                {-5, -3591, -2626, 0}, {3519, 2549, 3364, 0}, {-5, -3591, -2626, 0},
                {3519, -3591, -2626, 0}, {-5, -3591, 3364, 0}, {-5, 2549, -2626, 0},
            },
        },
        .vertices = {
            {331, -1209, 2819, 0}, {2358, 1779, -1616, 0}, {1920, 1975, -198, 0},
            {1832, -2466, 2855, 0}, {3413, -960, -1053, 0}, {3127, -1019, 1775, 0},
            {2244, 812, 727, 0}, {3367, -629, 420, 0}, {800, 1423, 334, 0}, {529, -2166, 2932, 0},
            {1373, 2360, -1505, 0}, {1046, 2113, -643, 0}, {1209, 2377, -1833, 0},
            {2489, -2465, 1230, 0}, {1719, -650, 3003, 0}, {2731, -2374, 2205, 0},
            {3144, -471, 832, 0}, {2021, 186, 1276, 0}, {979, 313, 1444, 0}, {2700, -705, 2416, 0},
            {3520, 178, -2132, 0}, {555, 366, -2586, 0}, {2288, 357, -2626, 0},
            {767, -2772, 2146, 0}, {1842, -2970, 1958, 0}, {1776, -1558, 3364, 0},
            {2954, -1531, 2653, 0}, {3139, -1878, 1990, 0}, {3063, -1773, 1503, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 29}, {
            {-2747, 1427, 2683, 0}, {1986, 3061, -1860, 0}, {476, 3639, 1819, 0},
            {838, -2847, 2823, 0}, {3530, -2018, -498, 0}, {3982, 720, 632, 0},
            {1627, 2557, 2755, 0}, {3888, 23, 1289, 0}, {22, 2918, 2874, 0},
            {-1864, -1387, 3373, 0}, {1436, 3832, 174, 0}, {-652, 3644, 1752, 0},
            {1187, 2281, -3188, 0}, {3555, -2035, -37, 0}, {336, 2372, 3323, 0},
            {2676, -2847, 1228, 0}, {3783, 1210, 1001, 0}, {1332, 3051, 2386, 0},
            {-509, 3112, 2614, 0}, {2641, 2478, 1914, 0}, {2362, -474, -3312, 0},
            {152, -198, -4088, 0}, {971, 622, -3930, 0}, {-955, -2274, 3270, 0},
            {1847, -2855, 2283, 0}, {556, -294, 4047, 0}, {3047, -123, 2735, 0},
            {3826, -1456, 141, 0}, {3782, -1103, -1121, 0},
        } },
        .group1 = { {{255, 127, 178, 0}, 3}, {
            {-2747, 1427, 2683, 0}, {22, 2918, 2874, 0}, {-509, 3112, 2614, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {-2747, 1427, 2683, 0}, {22, 2918, 2874, 0}, {-509, 3112, 2614, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(12, 2828), BAG2_COPY_OUT(10, 2826), BAG2_COPY_OUT(11, 2827),
            BAG2_COPY_OUT(2, 2818), BAG2_COPY_OUT(6, 2822), BAG2_COPY_OUT(7, 2823),
            BAG2_COPY_OUT(4, 2820), BAG2_COPY_OUT(20, 2836), BAG2_COPY_OUT(1, 2817),
        },
        .copy_in = {
            BAG2_COPY_IN(257, 29), BAG2_COPY_IN(2310, 30), BAG2_COPY_IN(2313, 31),
            BAG2_COPY_IN(270, 32), BAG2_COPY_IN(2309, 33), BAG2_COPY_IN(2314, 34),
            BAG2_COPY_IN(264, 35), BAG2_COPY_IN(2307, 36), BAG2_COPY_IN(2305, 37),
            BAG2_COPY_IN(2306, 38), BAG2_COPY_IN(267, 39), BAG2_COPY_IN(268, 40),
            BAG2_COPY_IN(271, 41), BAG2_COPY_IN(2312, 42),
        },
        .prims06 = {
            {{0, 14, 18, 17}, {318, 322, 321}, {0, 0}},
            {{0, 33, 0, 36}, {266, 304, 74}, {0, 0}},
            {{0, 41, 29, 24}, {75, 61, 328}, {0, 0}},
            {{0, 11, 10, 2}, {315, 314, 306}, {0, 0}},
            {{0, 38, 42, 21}, {264, 265, 325}, {0, 0}},
            {{0, 8, 6, 17}, {312, 310, 321}, {0, 0}},
            {{0, 34, 40, 21}, {268, 72, 325}, {0, 0}},
            {{0, 13, 7, 4}, {317, 311, 308}, {0, 0}},
            {{0, 2, 8, 11}, {306, 312, 315}, {0, 0}},
            {{0, 23, 35, 32}, {327, 68, 74}, {0, 0}},
            {{0, 36, 0, 9}, {74, 304, 313}, {0, 0}},
            {{0, 24, 29, 35}, {328, 61, 68}, {0, 0}},
            {{0, 24, 3, 15}, {328, 307, 319}, {0, 0}},
            {{0, 26, 19, 5}, {330, 323, 309}, {0, 0}},
            {{0, 16, 17, 6}, {320, 321, 310}, {0, 0}},
            {{0, 13, 15, 27}, {317, 319, 331}, {0, 0}},
            {{0, 25, 3, 9}, {329, 307, 313}, {0, 0}},
            {{0, 9, 0, 14}, {313, 304, 318}, {0, 0}},
            {{0, 14, 19, 26}, {318, 323, 330}, {0, 0}},
            {{0, 31, 37, 11}, {267, 263, 315}, {0, 0}},
            {{0, 10, 12, 1}, {314, 316, 305}, {0, 0}},
            {{0, 19, 17, 16}, {323, 321, 320}, {0, 0}},
            {{0, 6, 8, 2}, {310, 312, 306}, {0, 0}},
            {{0, 31, 11, 8}, {267, 315, 312}, {0, 0}},
            {{0, 20, 22, 39}, {324, 326, 71}, {0, 0}},
            {{0, 22, 20, 1}, {326, 324, 305}, {0, 0}},
            {{0, 21, 42, 34}, {325, 265, 268}, {0, 0}},
            {{0, 21, 40, 39}, {325, 72, 71}, {0, 0}},
            {{0, 18, 14, 0}, {322, 318, 304}, {0, 0}},
            {{0, 22, 1, 12}, {326, 305, 316}, {0, 0}},
            {{0, 12, 38, 21}, {316, 264, 325}, {0, 0}},
            {{0, 12, 21, 22}, {316, 325, 326}, {0, 0}},
            {{0, 39, 4, 20}, {71, 308, 324}, {0, 0}},
            {{0, 39, 22, 21}, {71, 326, 325}, {0, 0}},
            {{0, 23, 9, 3}, {327, 313, 307}, {0, 0}},
            {{0, 24, 15, 13}, {328, 319, 317}, {0, 0}},
            {{0, 39, 41, 13}, {71, 75, 317}, {0, 0}},
            {{0, 3, 24, 23}, {307, 328, 327}, {0, 0}},
            {{0, 36, 9, 23}, {74, 313, 327}, {0, 0}},
            {{0, 32, 36, 23}, {74, 74, 327}, {0, 0}},
            {{0, 17, 19, 14}, {321, 323, 318}, {0, 0}},
            {{0, 17, 18, 8}, {321, 322, 312}, {0, 0}},
            {{0, 6, 7, 16}, {310, 311, 320}, {0, 0}},
            {{0, 35, 23, 24}, {68, 327, 328}, {0, 0}},
            {{0, 16, 5, 19}, {320, 309, 323}, {0, 0}},
            {{0, 16, 7, 13}, {320, 311, 317}, {0, 0}},
            {{0, 28, 5, 16}, {332, 309, 320}, {0, 0}},
            {{0, 4, 39, 13}, {308, 71, 317}, {0, 0}},
            {{0, 24, 13, 41}, {328, 317, 75}, {0, 0}},
            {{0, 1, 2, 10}, {305, 306, 314}, {0, 0}},
            {{0, 26, 15, 3}, {330, 319, 307}, {0, 0}},
            {{0, 27, 15, 26}, {331, 319, 330}, {0, 0}},
            {{0, 9, 14, 25}, {313, 318, 329}, {0, 0}},
            {{0, 3, 25, 26}, {307, 329, 330}, {0, 0}},
            {{0, 26, 25, 14}, {330, 329, 318}, {0, 0}},
            {{0, 26, 5, 27}, {330, 309, 331}, {0, 0}},
            {{0, 27, 5, 28}, {331, 309, 332}, {0, 0}},
            {{0, 28, 13, 27}, {332, 317, 331}, {0, 0}},
            {{0, 16, 13, 28}, {320, 317, 332}, {0, 0}},
        },
        .prims08 = {
            {{0, 33, 30, 0}, {258, 257, 333}, {261, 260, 336}, {{221, 82}, {239, 59}, {240, 82}}, 0x00, 3},
            {{0, 8, 18, 30}, {334, 335, 257}, {337, 338, 260}, {{255, 0}, {255, 48}, {239, 59}}, 0x00, 3},
            {{0, 30, 31, 8}, {257, 259, 334}, {260, 262, 337}, {{239, 59}, {233, 5}, {255, 0}}, 0x00, 3},
            {{0, 0, 30, 18}, {333, 257, 335}, {336, 260, 338}, {{240, 82}, {239, 59}, {255, 48}}, 0x00, 3},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1911, 0}, 0},
    },
    /* node 12: type 1, parent 9, next sibling -1, first child 13, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 339, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 8,
            .prim_count = {[6] = 18, [7] = 4},
            .bbox = {
                {-1372, -949, -1074, 0}, {1372, 2221, 828, 0}, {-1546, -949, 598, 0},
                {-1269, -949, -1270, 0}, {1140, -949, 996, 0}, {-1546, 2221, 598, 0},
            },
        },
        .vertices = {
            {-1249, 1514, -176, 0}, {-576, 948, 664, 0}, {-707, 2198, -865, 0},
            {1253, 1561, -176, 0}, {576, 948, 664, 0}, {713, 2222, -864, 0}, {-695, 457, 650, 0},
            {694, 457, 650, 0}, {1207, 699, -206, 0}, {727, 875, -975, 0}, {-728, 875, -975, 0},
            {-1207, 699, -271, 0},
        },
        .group0 = { {{188, 137, 103, 0}, 12}, {
            {-4092, 174, 5, 0}, {-1607, 283, 3757, 0}, {-1872, 330, -3628, 0}, {4092, 150, 88, 0},
            {1590, 279, 3765, 0}, {1865, 319, -3633, 0}, {-2323, 92, 3372, 0}, {2287, 93, 3397, 0},
            {4061, 532, 28, 0}, {2307, 779, -3294, 0}, {-2266, 851, -3304, 0}, {-4048, 623, -76, 0},
        } },
        .group1 = { {{255, 140, 178, 0}, 6}, {
            {-2323, 92, 3372, 0}, {2287, 93, 3397, 0}, {4061, 532, 28, 0}, {2307, 779, -3294, 0},
            {-2266, 851, -3304, 0}, {-4048, 623, -76, 0},
        } },
        .group2 = { {{237, 167, 138, 0}, 6}, {
            {-4092, 174, 5, 0}, {-1607, 283, 3757, 0}, {-1872, 330, -3628, 0}, {4092, 150, 88, 0},
            {1590, 279, 3765, 0}, {1865, 319, -3633, 0},
        } },
        .group3 = { {{182, 144, 0, 0}, 2}, {
            {-1872, 330, -3628, 0}, {1865, 319, -3633, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 3073), BAG2_COPY_OUT(0, 3072), BAG2_COPY_OUT(3, 3075),
            BAG2_COPY_OUT(4, 3076), BAG2_COPY_OUT(2, 3074), BAG2_COPY_OUT(5, 3077),
            BAG2_COPY_OUT(3, 3075), BAG2_COPY_OUT(4, 3076),
        },
        .copy_in = {
            BAG2_COPY_IN(2570, 12), BAG2_COPY_IN(2571, 13), BAG2_COPY_IN(2572, 14),
            BAG2_COPY_IN(2826, 15), BAG2_COPY_IN(2827, 16), BAG2_COPY_IN(2828, 17),
            BAG2_COPY_IN(2305, 18), BAG2_COPY_IN(2306, 19),
        },
        .prims06 = {
            {{0, 3, 8, 7}, {342, 347, 346}, {0, 0}},
            {{0, 9, 17, 15}, {354, 316, 314}, {0, 0}},
            {{0, 10, 2, 0}, {349, 341, 339}, {0, 0}},
            {{0, 6, 11, 0}, {345, 350, 339}, {0, 0}},
            {{0, 18, 13, 6}, {263, 280, 351}, {0, 0}},
            {{0, 7, 16, 18}, {352, 315, 263}, {0, 0}},
            {{0, 18, 6, 7}, {263, 351, 352}, {0, 0}},
            {{0, 3, 5, 9}, {342, 344, 348}, {0, 0}},
            {{0, 19, 17, 9}, {264, 316, 354}, {0, 0}},
            {{0, 12, 14, 10}, {279, 281, 355}, {0, 0}},
            {{0, 10, 14, 19}, {355, 281, 264}, {0, 0}},
            {{0, 19, 9, 10}, {264, 354, 355}, {0, 0}},
            {{0, 15, 8, 9}, {314, 353, 354}, {0, 0}},
            {{0, 10, 11, 12}, {355, 356, 279}, {0, 0}},
            {{0, 0, 11, 10}, {339, 350, 349}, {0, 0}},
            {{0, 9, 8, 3}, {348, 347, 342}, {0, 0}},
            {{0, 0, 1, 6}, {339, 340, 345}, {0, 0}},
            {{0, 7, 4, 3}, {346, 343, 342}, {0, 0}},
        },
        .prims07 = {
            {{2, 10, 9, 5}, {344, 348, 349, 341}},
            {{4, 7, 6, 1}, {340, 345, 346, 343}},
            {{12, 11, 6, 13}, {280, 351, 356, 279}},
            {{15, 16, 7, 8}, {353, 352, 315, 314}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4210, -935}, 0},
    },
    /* node 13: type 1, parent 12, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 148, .normal_base = 365, .group_count_a = 11, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 6,
            .prim_count = {[6] = 214, [7] = 8, [8] = 59, [9] = 2},
            .bbox = {
                {-3322, -460, -2769, 0}, {3322, 6307, 3374, 0}, {-3444, -460, -1842, 0},
                {2727, -460, -3550, 0}, {-1867, -460, 3857, 0}, {-3444, 6307, -1842, 0},
            },
        },
        .vertices = {
            {-2495, 5268, 1483, 0}, {-1158, 5734, -329, 0}, {-1577, 4832, -1636, 0},
            {-1775, 5957, 2086, 0}, {-234, 879, 2427, 0}, {-1306, 5203, 1149, 0},
            {-1364, 4780, 1781, 0}, {-192, 1329, 3110, 0}, {-449, 1174, 2289, 0},
            {-1634, 1712, 1720, 0}, {-192, 1760, 2863, 0}, {-338, 370, 2230, 0},
            {-2085, 4470, 218, 0}, {-1425, 5434, 621, 0}, {-1264, 1501, 2085, 0},
            {2361, 561, -451, 0}, {-1455, 464, 368, 0}, {-2065, 2529, 323, 0},
            {-2197, 2941, 882, 0}, {-145, 2414, 2609, 0}, {-452, 2633, 2635, 0},
            {-953, 2806, 2512, 0}, {-328, 2437, 2268, 0}, {-1463, 2805, 2118, 0},
            {-337, 1384, 2350, 0}, {-877, 2707, 2350, 0}, {-1330, 2386, 2012, 0},
            {1889, 2967, 1358, 0}, {-2269, 1350, -2168, 0}, {-3322, 895, -1400, 0},
            {-1486, 1242, 241, 0}, {0, 793, 2446, 0}, {1699, 2894, -2178, 0}, {2494, 5268, 1483, 0},
            {1157, 5734, -329, 0}, {1577, 4832, -1636, 0}, {1774, 5957, 2086, 0},
            {234, 879, 2427, 0}, {1362, 5241, 1150, 0}, {1551, 3753, 2599, 0}, {191, 1329, 3110, 0},
            {448, 1174, 2289, 0}, {1634, 1712, 1720, 0}, {191, 1760, 2863, 0}, {337, 370, 2230, 0},
            {422, -254, 1874, 0}, {2084, 4470, 218, 0}, {1424, 5434, 621, 0}, {1264, 1501, 2085, 0},
            {-2361, 561, -451, 0}, {1455, 464, 368, 0}, {2064, 2529, 323, 0}, {2029, 3120, 1215, 0},
            {145, 2414, 2609, 0}, {451, 2633, 2635, 0}, {953, 2806, 2512, 0}, {327, 2437, 2268, 0},
            {2033, 4240, 477, 0}, {1462, 2805, 2118, 0}, {961, 3486, 2457, 0}, {337, 1384, 2350, 0},
            {877, 2707, 2350, 0}, {1329, 2386, 2012, 0}, {-1816, 2808, 1496, 0},
            {2269, 1350, -2168, 0}, {3322, 895, -1400, 0}, {1486, 1242, 241, 0},
            {-260, 3133, 3267, 0}, {-973, 4195, 2908, 0}, {-1871, 3666, 1554, 0},
            {0, 6308, 2729, 0}, {0, 5837, 978, 0}, {0, 3071, -2769, 0}, {0, 5925, -455, 0},
            {0, 951, 2417, 0}, {2358, 2587, -1357, 0}, {17, 4537, 3198, 0}, {-359, 240, 2085, 0},
            {358, 240, 2085, 0}, {0, 331, 2307, 0}, {-888, 2383, 2299, 0}, {887, 2383, 2299, 0},
            {-2744, 3538, 618, 0}, {2743, 3538, 618, 0}, {7, 5148, 2596, 0}, {0, 5632, 1531, 0},
            {-2358, 2587, -1357, 0}, {-6, 1907, -2653, 0}, {-1700, 2894, -2178, 0},
            {-966, 3964, 2379, 0}, {-1539, 3332, 1862, 0}, {130, 616, 2238, 0},
            {-2189, 1392, -49, 0}, {-2437, 2709, 43, 0}, {2189, 1392, -49, 0}, {2437, 2709, 43, 0},
            {1471, 3341, 2020, 0}, {1484, 4626, 1874, 0}, {-1106, 602, 1718, 0},
            {1106, 602, 1718, 0}, {-122, 3772, 3374, 0}, {-1370, 4140, 1909, 0},
            {-839, 1370, 2271, 0}, {838, 1370, 2271, 0}, {1527, 888, 1118, 0},
            {-1294, 2018, 1886, 0}, {1293, 2018, 1886, 0}, {-402, 1983, 2088, 0},
            {402, 1983, 2088, 0}, {-1613, 2388, 1704, 0}, {1613, 2388, 1704, 0},
            {1930, 2146, 1066, 0}, {-1930, 2146, 1066, 0}, {-2036, 4240, 477, 0},
            {-130, 616, 2238, 0}, {521, 2583, 2296, 0}, {-521, 2583, 2296, 0},
            {-1364, 2671, 2054, 0}, {1364, 2671, 2054, 0}, {134, 1152, 2991, 0},
            {-135, 1152, 2991, 0}, {-123, 1077, 2368, 0}, {123, 1077, 2368, 0},
            {-849, 1917, 2129, 0}, {849, 1917, 2129, 0}, {891, 814, 2015, 0}, {-891, 814, 2015, 0},
            {-987, -43, 1001, 0}, {987, -43, 1001, 0}, {-714, 81, 1829, 0}, {714, 81, 1829, 0},
            {1284, 382, 256, 0}, {-334, 3664, 3088, 0}, {1830, 1271, 354, 0}, {-1831, 1271, 354, 0},
            {-1527, 888, 1118, 0}, {-1284, 382, 256, 0}, {0, -344, 2014, 0}, {-789, 5097, -2113, 0},
            {788, 5097, -2113, 0}, {-2615, 2424, -286, 0}, {2615, 2424, -286, 0}, {0, 121, 2156, 0},
            {-422, -254, 1874, 0}, {-250, -460, 1796, 0}, {250, -460, 1796, 0}, {-2, 3881, 2550, 0},
            {0, 2633, 2632, 0},
        },
        .group0 = { {{206, 193, 226, 0}, 19}, {
            {-3321, -112, 2394, 0}, {-2117, 1409, 3211, 0}, {520, -2937, 2807, 0},
            {-3728, 1540, -710, 0}, {-2029, 3404, -1035, 0}, {-3079, -2423, 1192, 0},
            {3286, -101, 2443, 0}, {2169, 1352, 3201, 0}, {-585, -2970, 2759, 0},
            {3728, 1541, -710, 0}, {2029, 3404, -1035, 0}, {3080, -2423, 1191, 0},
            {-1500, -1658, 3432, 0}, {0, 1552, 3791, 0}, {0, 4078, -387, 0},
            {-3290, -1561, 1875, 0}, {3292, -1559, 1874, 0}, {11, -3380, 2313, 0},
            {1463, -1679, 3438, 0},
        } },
        .group1 = { {{182, 144, 0, 0}, 63}, {
            {-2066, 3504, -477, 0}, {-3181, 1848, -1801, 0}, {-2421, 2927, 1532, 0},
            {-2963, 1962, 2036, 0}, {-3728, 1540, -710, 0}, {-2029, 3404, -1035, 0},
            {1334, -2207, 3182, 0}, {-3693, -541, 1688, 0}, {-4003, -347, 794, 0},
            {3449, -437, 2165, 0}, {-2155, 764, -3398, 0}, {-3961, 745, 732, 0},
            {-2880, -2879, -445, 0}, {2416, 887, -3187, 0}, {2066, 3504, -477, 0},
            {3181, 1848, -1801, 0}, {2468, 2850, 1602, 0}, {2832, -1048, 2767, 0},
            {3728, 1541, -710, 0}, {2029, 3404, -1035, 0}, {-1334, -2207, 3182, 0},
            {3661, -528, 1760, 0}, {3703, -789, 1563, 0}, {3899, 953, 815, 0},
            {985, -3165, 2406, 0}, {-3450, -402, 2171, 0}, {2154, 763, -3399, 0},
            {3961, 745, 732, 0}, {2880, -2878, -445, 0}, {-1177, -3417, 1927, 0},
            {-3079, -2051, 1758, 0}, {-3348, 420, 2322, 0}, {0, 4078, -387, 0}, {-1, 422, -4074, 0},
            {0, 3996, -899, 0}, {3508, 1387, -1596, 0}, {140, 2341, 3358, 0}, {-18, 3386, 2305, 0},
            {-77, 3729, 1693, 0}, {-3509, 1386, -1596, 0}, {-3, -405, -4076, 0},
            {-2416, 886, -3187, 0}, {-2067, -940, 3409, 0}, {-3168, 260, 2583, 0},
            {-2685, -1738, 2559, 0}, {-3121, -236, 2643, 0}, {2685, -1737, 2559, 0},
            {3120, -236, 2644, 0}, {2753, -1440, 2669, 0}, {2848, 2229, 1923, 0},
            {-964, -262, 3972, 0}, {-3252, -61, 2489, 0}, {3826, -681, 1293, 0},
            {-3753, -799, 1434, 0}, {-3896, 1120, 585, 0}, {-3433, -2204, -366, 0},
            {3667, -1746, 527, 0}, {-3717, -1658, 461, 0}, {-1218, 2551, -2964, 0},
            {1218, 2551, -2964, 0}, {-3692, 93, 1770, 0}, {3692, 94, 1771, 0},
            {-523, -1331, 3838, 0},
        } },
        .group2 = { {{237, 167, 138, 0}, 75}, {
            {-1203, -681, 3856, 0}, {-3025, -27, 2762, 0}, {-2288, -958, 3260, 0},
            {-3488, -821, 1984, 0}, {-2923, 1188, 2612, 0}, {-2171, -272, 3462, 0},
            {-3136, -2459, -947, 0}, {-3693, -541, 1688, 0}, {-2093, -442, 3493, 0},
            {-1396, -2081, 3240, 0}, {-1888, -2161, 2923, 0}, {-2663, 839, 2997, 0},
            {3449, -437, 2165, 0}, {-2880, -2879, -445, 0}, {0, -1554, 3790, 0},
            {1203, -680, 3856, 0}, {3025, -28, 2762, 0}, {2288, -958, 3260, 0},
            {3488, -821, 1985, 0}, {2923, 1188, 2611, 0}, {2269, -2149, 2648, 0},
            {2171, -272, 3463, 0}, {3137, -2458, -946, 0}, {3661, -528, 1760, 0},
            {2092, -442, 3493, 0}, {1386, -2099, 3232, 0}, {1887, -2161, 2923, 0},
            {2663, 839, 2997, 0}, {-3450, -402, 2171, 0}, {2880, -2878, -445, 0},
            {-1, -1600, 3771, 0}, {-1742, -1654, 3318, 0}, {1741, -1654, 3318, 0},
            {-2685, -1738, 2559, 0}, {-3121, -236, 2643, 0}, {2685, -1737, 2559, 0},
            {3120, -236, 2644, 0}, {-3058, -1741, 2096, 0}, {3058, -1741, 2097, 0},
            {-1243, -95, 3902, 0}, {1243, -94, 3902, 0}, {3597, -1655, 1050, 0},
            {-1895, -34, 3631, 0}, {1894, -34, 3632, 0}, {-2267, -136, 3409, 0},
            {2266, -137, 3409, 0}, {-2896, -552, 2843, 0}, {2918, -511, 2829, 0},
            {3826, -681, 1293, 0}, {-3753, -799, 1434, 0}, {1714, -3374, 1567, 0},
            {-1715, -3374, 1567, 0}, {-2278, -2616, 2178, 0}, {2277, -2617, 2179, 0},
            {-841, 182, 4005, 0}, {841, 182, 4005, 0}, {1980, -1309, 3338, 0},
            {-1981, -1309, 3338, 0}, {-2992, -2680, 802, 0}, {2992, -2680, 801, 0},
            {-2635, -1766, 2592, 0}, {2633, -1765, 2594, 0}, {3163, -2214, -1368, 0},
            {3667, -1746, 527, 0}, {-3717, -1658, 461, 0}, {-3597, -1655, 1051, 0},
            {-3162, -2214, -1370, 0}, {0, -2083, 3527, 0}, {-3692, 93, 1770, 0},
            {3692, 94, 1771, 0}, {0, -1960, 3597, 0}, {-2269, -2150, 2647, 0},
            {-1414, -3635, 1250, 0}, {1414, -3635, 1250, 0}, {0, -149, 4093, 0},
        } },
        .group3 = { {{237, 167, 138, 0}, 13}, {
            {-1203, -681, 3856, 0}, {-1565, -944, 3665, 0}, {0, -1554, 3790, 0},
            {1203, -680, 3856, 0}, {1567, -947, 3664, 0}, {-1742, -1654, 3318, 0},
            {1741, -1654, 3318, 0}, {0, -662, 4042, 0}, {851, -1152, 3838, 0},
            {-851, -1152, 3838, 0}, {1980, -1309, 3338, 0}, {-1981, -1309, 3338, 0},
            {0, -1960, 3597, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 13}, {
            {-1203, -681, 3856, 0}, {-1565, -944, 3665, 0}, {0, -1554, 3790, 0},
            {1203, -680, 3856, 0}, {1567, -947, 3664, 0}, {-1742, -1654, 3318, 0},
            {1741, -1654, 3318, 0}, {0, -662, 4042, 0}, {851, -1152, 3838, 0},
            {-851, -1152, 3838, 0}, {1980, -1309, 3338, 0}, {-1981, -1309, 3338, 0},
            {0, -1960, 3597, 0},
        } },
        .group5 = { {{237, 167, 138, 0}, 28}, {
            {-1396, -2081, 3240, 0}, {-1856, -1912, 3111, 0}, {-1888, -2161, 2923, 0},
            {-2836, -1017, 2775, 0}, {-1537, -2489, 2867, 0}, {-2477, -905, 3134, 0},
            {3449, -437, 2165, 0}, {1386, -2099, 3232, 0}, {1852, -1965, 3080, 0},
            {1887, -2161, 2923, 0}, {2659, -1292, 2834, 0}, {1536, -2490, 2867, 0},
            {2474, -908, 3135, 0}, {-3450, -402, 2171, 0}, {-738, -1077, 3882, 0},
            {738, -1077, 3882, 0}, {-1895, -34, 3631, 0}, {1894, -34, 3632, 0},
            {-2267, -136, 3409, 0}, {2266, -137, 3409, 0}, {-2896, -552, 2843, 0},
            {2918, -511, 2829, 0}, {897, -2542, 3084, 0}, {-897, -2542, 3084, 0},
            {-2064, -1676, 3116, 0}, {2062, -1676, 3117, 0}, {-841, 182, 4005, 0},
            {841, 182, 4005, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 28}, {
            {-1396, -2081, 3240, 0}, {-1856, -1912, 3111, 0}, {-1888, -2161, 2923, 0},
            {-2836, -1017, 2775, 0}, {-1537, -2489, 2867, 0}, {-2477, -905, 3134, 0},
            {3449, -437, 2165, 0}, {1386, -2099, 3232, 0}, {1852, -1965, 3080, 0},
            {1887, -2161, 2923, 0}, {2659, -1292, 2834, 0}, {1536, -2490, 2867, 0},
            {2474, -908, 3135, 0}, {-3450, -402, 2171, 0}, {-738, -1077, 3882, 0},
            {738, -1077, 3882, 0}, {-1895, -34, 3631, 0}, {1894, -34, 3632, 0},
            {-2267, -136, 3409, 0}, {2266, -137, 3409, 0}, {-2896, -552, 2843, 0},
            {2918, -511, 2829, 0}, {897, -2542, 3084, 0}, {-897, -2542, 3084, 0},
            {-2064, -1676, 3116, 0}, {2062, -1676, 3117, 0}, {-841, 182, 4005, 0},
            {841, 182, 4005, 0},
        } },
        .group7 = { {{237, 167, 138, 0}, 9}, {
            {-1396, -2081, 3240, 0}, {-1856, -1912, 3111, 0}, {-2836, -1017, 2775, 0},
            {-3450, -402, 2171, 0}, {-2067, -940, 3409, 0}, {-3168, 260, 2583, 0},
            {-3252, -61, 2489, 0}, {-523, -1331, 3838, 0}, {0, -149, 4093, 0},
        } },
        .group8 = { {{127, 127, 127, 0}, 9}, {
            {-1396, -2081, 3240, 0}, {-1856, -1912, 3111, 0}, {-2836, -1017, 2775, 0},
            {-3450, -402, 2171, 0}, {-2067, -940, 3409, 0}, {-3168, 260, 2583, 0},
            {-3252, -61, 2489, 0}, {-523, -1331, 3838, 0}, {0, -149, 4093, 0},
        } },
        .group9 = { {{237, 167, 138, 0}, 8}, {
            {3449, -437, 2165, 0}, {1386, -2099, 3232, 0}, {1852, -1965, 3080, 0},
            {2659, -1292, 2834, 0}, {985, -3165, 2406, 0}, {2753, -1440, 2669, 0},
            {-523, -1331, 3838, 0}, {0, -149, 4093, 0},
        } },
        .group10 = { {{127, 127, 127, 0}, 8}, {
            {3449, -437, 2165, 0}, {1386, -2099, 3232, 0}, {1852, -1965, 3080, 0},
            {2659, -1292, 2834, 0}, {985, -3165, 2406, 0}, {2753, -1440, 2669, 0},
            {-523, -1331, 3838, 0}, {0, -149, 4093, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(87, 3415), BAG2_COPY_OUT(64, 3392), BAG2_COPY_OUT(65, 3393),
            BAG2_COPY_OUT(15, 3343), BAG2_COPY_OUT(49, 3377), BAG2_COPY_OUT(29, 3357),
            BAG2_COPY_OUT(28, 3356),
        },
        .copy_in = {
            BAG2_COPY_IN(3072, 148), BAG2_COPY_IN(3073, 149), BAG2_COPY_IN(3074, 150),
            BAG2_COPY_IN(3075, 151), BAG2_COPY_IN(3076, 152), BAG2_COPY_IN(3077, 153),
        },
        .prims06 = {
            {{0, 57, 33, 83}, {377, 371, 381}, {0, 0}},
            {{0, 51, 133, 111}, {405, 440, 436}, {0, 0}},
            {{0, 18, 112, 134}, {392, 437, 441}, {0, 0}},
            {{0, 102, 14, 105}, {486, 452, 489}, {0, 0}},
            {{0, 84, 6, 5}, {421, 387, 386}, {0, 0}},
            {{0, 104, 50, 128}, {488, 469, 506}, {0, 0}},
            {{0, 53, 56, 108}, {471, 473, 492}, {0, 0}},
            {{0, 53, 54, 56}, {471, 472, 473}, {0, 0}},
            {{0, 39, 67, 100}, {401, 413, 434}, {0, 0}},
            {{0, 138, 2, 88}, {442, 385, 425}, {0, 0}},
            {{0, 57, 83, 51}, {377, 381, 376}, {0, 0}},
            {{0, 131, 151, 152}, {509, 360, 361}, {0, 0}},
            {{0, 140, 17, 134}, {515, 454, 511}, {0, 0}},
            {{0, 78, 45, 137}, {479, 467, 514}, {0, 0}},
            {{0, 72, 87, 64}, {417, 424, 410}, {0, 0}},
            {{0, 64, 65, 75}, {410, 411, 419}, {0, 0}},
            {{0, 5, 85, 84}, {386, 422, 421}, {0, 0}},
            {{0, 71, 34, 47}, {416, 398, 403}, {0, 0}},
            {{0, 10, 24, 107}, {451, 458, 491}, {0, 0}},
            {{0, 121, 8, 120}, {499, 449, 498}, {0, 0}},
            {{0, 72, 139, 138}, {417, 443, 442}, {0, 0}},
            {{0, 6, 76, 68}, {387, 420, 414}, {0, 0}},
            {{0, 129, 143, 127}, {507, 518, 505}, {0, 0}},
            {{0, 120, 8, 7}, {498, 449, 448}, {0, 0}},
            {{0, 24, 10, 7}, {458, 451, 448}, {0, 0}},
            {{0, 133, 51, 141}, {510, 470, 516}, {0, 0}},
            {{0, 34, 73, 139}, {398, 418, 443}, {0, 0}},
            {{0, 135, 98, 127}, {512, 484, 505}, {0, 0}},
            {{0, 2, 1, 12}, {385, 384, 388}, {0, 0}},
            {{0, 13, 3, 0}, {369, 366, 365}, {0, 0}},
            {{0, 1, 13, 12}, {384, 389, 388}, {0, 0}},
            {{0, 46, 34, 35}, {402, 398, 399}, {0, 0}},
            {{0, 12, 82, 17}, {368, 380, 370}, {0, 0}},
            {{0, 51, 83, 46}, {376, 381, 374}, {0, 0}},
            {{0, 84, 85, 38}, {421, 422, 400}, {0, 0}},
            {{0, 130, 45, 78}, {508, 467, 479}, {0, 0}},
            {{0, 4, 126, 8}, {447, 504, 449}, {0, 0}},
            {{0, 72, 88, 28}, {417, 425, 394}, {0, 0}},
            {{0, 48, 106, 110}, {468, 490, 494}, {0, 0}},
            {{0, 60, 108, 124}, {474, 492, 502}, {0, 0}},
            {{0, 138, 139, 73}, {442, 443, 418}, {0, 0}},
            {{0, 1, 73, 71}, {384, 418, 416}, {0, 0}},
            {{0, 102, 24, 8}, {486, 458, 449}, {0, 0}},
            {{0, 109, 105, 14}, {493, 489, 452}, {0, 0}},
            {{0, 0, 3, 5}, {365, 366, 367}, {0, 0}},
            {{0, 28, 88, 86}, {394, 425, 423}, {0, 0}},
            {{0, 6, 101, 69}, {387, 435, 415}, {0, 0}},
            {{0, 0, 12, 13}, {365, 368, 369}, {0, 0}},
            {{0, 82, 0, 113}, {380, 365, 383}, {0, 0}},
            {{0, 140, 86, 12}, {444, 423, 388}, {0, 0}},
            {{0, 12, 86, 2}, {388, 423, 385}, {0, 0}},
            {{0, 16, 127, 149}, {453, 505, 358}, {0, 0}},
            {{0, 76, 6, 84}, {420, 387, 421}, {0, 0}},
            {{0, 144, 149, 127}, {519, 358, 505}, {0, 0}},
            {{0, 63, 18, 69}, {409, 392, 415}, {0, 0}},
            {{0, 3, 70, 85}, {366, 378, 382}, {0, 0}},
            {{0, 69, 101, 90}, {415, 435, 427}, {0, 0}},
            {{0, 127, 16, 135}, {505, 453, 512}, {0, 0}},
            {{0, 69, 18, 113}, {415, 392, 438}, {0, 0}},
            {{0, 89, 101, 68}, {426, 435, 414}, {0, 0}},
            {{0, 97, 39, 76}, {433, 401, 420}, {0, 0}},
            {{0, 36, 38, 85}, {372, 373, 382}, {0, 0}},
            {{0, 135, 134, 112}, {512, 511, 496}, {0, 0}},
            {{0, 104, 42, 111}, {488, 465, 495}, {0, 0}},
            {{0, 68, 101, 6}, {414, 435, 387}, {0, 0}},
            {{0, 77, 143, 129}, {478, 518, 507}, {0, 0}},
            {{0, 71, 70, 3}, {379, 378, 366}, {0, 0}},
            {{0, 113, 6, 69}, {438, 387, 415}, {0, 0}},
            {{0, 12, 0, 82}, {368, 365, 380}, {0, 0}},
            {{0, 86, 88, 2}, {423, 425, 385}, {0, 0}},
            {{0, 71, 13, 1}, {416, 389, 384}, {0, 0}},
            {{0, 35, 32, 75}, {399, 397, 419}, {0, 0}},
            {{0, 83, 33, 46}, {381, 371, 374}, {0, 0}},
            {{0, 36, 70, 71}, {372, 378, 379}, {0, 0}},
            {{0, 33, 57, 38}, {371, 377, 373}, {0, 0}},
            {{0, 46, 75, 141}, {402, 419, 445}, {0, 0}},
            {{0, 35, 75, 46}, {399, 419, 402}, {0, 0}},
            {{0, 103, 48, 125}, {487, 468, 503}, {0, 0}},
            {{0, 52, 57, 51}, {406, 407, 405}, {0, 0}},
            {{0, 126, 14, 102}, {504, 452, 486}, {0, 0}},
            {{0, 102, 8, 126}, {486, 449, 504}, {0, 0}},
            {{0, 125, 41, 103}, {503, 464, 487}, {0, 0}},
            {{0, 40, 43, 60}, {463, 466, 474}, {0, 0}},
            {{0, 108, 60, 43}, {492, 474, 466}, {0, 0}},
            {{0, 46, 47, 34}, {402, 403, 398}, {0, 0}},
            {{0, 98, 9, 14}, {484, 450, 452}, {0, 0}},
            {{0, 16, 134, 135}, {453, 511, 512}, {0, 0}},
            {{0, 47, 46, 33}, {375, 374, 371}, {0, 0}},
            {{0, 57, 52, 39}, {407, 406, 401}, {0, 0}},
            {{0, 110, 42, 48}, {494, 465, 468}, {0, 0}},
            {{0, 103, 41, 60}, {487, 464, 474}, {0, 0}},
            {{0, 73, 1, 138}, {418, 384, 442}, {0, 0}},
            {{0, 71, 73, 34}, {416, 418, 398}, {0, 0}},
            {{0, 123, 107, 24}, {501, 491, 458}, {0, 0}},
            {{0, 139, 72, 32}, {443, 417, 397}, {0, 0}},
            {{0, 41, 125, 37}, {464, 503, 462}, {0, 0}},
            {{0, 33, 36, 47}, {371, 372, 375}, {0, 0}},
            {{0, 119, 41, 122}, {497, 464, 500}, {0, 0}},
            {{0, 139, 32, 35}, {443, 397, 399}, {0, 0}},
            {{0, 107, 22, 19}, {491, 457, 455}, {0, 0}},
            {{0, 22, 20, 19}, {457, 456, 455}, {0, 0}},
            {{0, 31, 4, 74}, {461, 447, 477}, {0, 0}},
            {{0, 74, 37, 31}, {477, 462, 461}, {0, 0}},
            {{0, 100, 76, 39}, {434, 420, 401}, {0, 0}},
            {{0, 132, 67, 59}, {439, 413, 408}, {0, 0}},
            {{0, 100, 67, 132}, {434, 413, 439}, {0, 0}},
            {{0, 48, 42, 99}, {468, 465, 485}, {0, 0}},
            {{0, 64, 32, 72}, {410, 397, 417}, {0, 0}},
            {{0, 28, 87, 72}, {394, 424, 417}, {0, 0}},
            {{0, 128, 99, 104}, {506, 485, 488}, {0, 0}},
            {{0, 24, 102, 123}, {458, 486, 501}, {0, 0}},
            {{0, 124, 103, 60}, {502, 487, 474}, {0, 0}},
            {{0, 14, 126, 98}, {452, 504, 484}, {0, 0}},
            {{0, 15, 153, 66}, {390, 364, 412}, {0, 0}},
            {{0, 104, 133, 50}, {488, 510, 469}, {0, 0}},
            {{0, 148, 150, 30}, {357, 359, 460}, {0, 0}},
            {{0, 30, 150, 49}, {396, 363, 404}, {0, 0}},
            {{0, 94, 66, 133}, {482, 476, 510}, {0, 0}},
            {{0, 94, 65, 15}, {430, 411, 390}, {0, 0}},
            {{0, 65, 94, 141}, {411, 430, 445}, {0, 0}},
            {{0, 92, 134, 30}, {480, 511, 460}, {0, 0}},
            {{0, 49, 29, 92}, {404, 395, 428}, {0, 0}},
            {{0, 140, 92, 29}, {444, 428, 395}, {0, 0}},
            {{0, 95, 51, 46}, {431, 405, 402}, {0, 0}},
            {{0, 12, 17, 93}, {388, 391, 429}, {0, 0}},
            {{0, 46, 141, 95}, {402, 445, 431}, {0, 0}},
            {{0, 93, 140, 12}, {429, 444, 388}, {0, 0}},
            {{0, 29, 86, 140}, {395, 423, 444}, {0, 0}},
            {{0, 141, 75, 65}, {445, 419, 411}, {0, 0}},
            {{0, 92, 30, 49}, {428, 396, 404}, {0, 0}},
            {{0, 15, 66, 94}, {390, 412, 430}, {0, 0}},
            {{0, 75, 32, 64}, {419, 397, 410}, {0, 0}},
            {{0, 86, 29, 28}, {423, 395, 394}, {0, 0}},
            {{0, 1, 2, 138}, {384, 385, 442}, {0, 0}},
            {{0, 141, 51, 95}, {516, 470, 483}, {0, 0}},
            {{0, 139, 35, 34}, {443, 399, 398}, {0, 0}},
            {{0, 93, 17, 140}, {481, 454, 515}, {0, 0}},
            {{0, 141, 94, 133}, {516, 482, 510}, {0, 0}},
            {{0, 134, 92, 140}, {511, 480, 515}, {0, 0}},
            {{0, 149, 148, 136}, {358, 357, 513}, {0, 0}},
            {{0, 152, 128, 50}, {361, 506, 469}, {0, 0}},
            {{0, 63, 69, 90}, {409, 415, 427}, {0, 0}},
            {{0, 27, 52, 111}, {393, 406, 436}, {0, 0}},
            {{0, 112, 18, 63}, {437, 392, 409}, {0, 0}},
            {{0, 102, 105, 123}, {486, 489, 501}, {0, 0}},
            {{0, 113, 17, 82}, {383, 370, 380}, {0, 0}},
            {{0, 17, 113, 18}, {391, 438, 392}, {0, 0}},
            {{0, 112, 63, 109}, {496, 475, 493}, {0, 0}},
            {{0, 57, 39, 97}, {407, 401, 433}, {0, 0}},
            {{0, 110, 27, 111}, {494, 459, 495}, {0, 0}},
            {{0, 9, 98, 135}, {450, 484, 512}, {0, 0}},
            {{0, 104, 99, 42}, {488, 485, 465}, {0, 0}},
            {{0, 9, 112, 109}, {450, 496, 493}, {0, 0}},
            {{0, 110, 111, 42}, {494, 495, 465}, {0, 0}},
            {{0, 68, 59, 146}, {414, 408, 446}, {0, 0}},
            {{0, 84, 38, 97}, {421, 400, 433}, {0, 0}},
            {{0, 96, 59, 39}, {432, 408, 401}, {0, 0}},
            {{0, 96, 52, 27}, {432, 406, 393}, {0, 0}},
            {{0, 39, 52, 96}, {401, 406, 432}, {0, 0}},
            {{0, 39, 59, 67}, {401, 408, 413}, {0, 0}},
            {{0, 7, 8, 24}, {448, 449, 458}, {0, 0}},
            {{0, 60, 41, 40}, {474, 464, 463}, {0, 0}},
            {{0, 107, 19, 10}, {491, 455, 451}, {0, 0}},
            {{0, 43, 53, 108}, {466, 471, 492}, {0, 0}},
            {{0, 99, 125, 48}, {485, 503, 468}, {0, 0}},
            {{0, 103, 124, 106}, {487, 502, 490}, {0, 0}},
            {{0, 85, 5, 3}, {382, 367, 366}, {0, 0}},
            {{0, 85, 70, 36}, {382, 378, 372}, {0, 0}},
            {{0, 5, 113, 0}, {367, 383, 365}, {0, 0}},
            {{0, 38, 36, 33}, {373, 372, 371}, {0, 0}},
            {{0, 71, 47, 36}, {379, 375, 372}, {0, 0}},
            {{0, 3, 13, 71}, {366, 369, 379}, {0, 0}},
            {{0, 113, 5, 6}, {438, 386, 387}, {0, 0}},
            {{0, 51, 111, 52}, {405, 436, 406}, {0, 0}},
            {{0, 97, 38, 57}, {433, 400, 407}, {0, 0}},
            {{0, 76, 84, 97}, {420, 421, 433}, {0, 0}},
            {{0, 40, 41, 119}, {463, 464, 497}, {0, 0}},
            {{0, 74, 120, 119}, {477, 498, 497}, {0, 0}},
            {{0, 120, 74, 121}, {498, 477, 499}, {0, 0}},
            {{0, 122, 74, 119}, {500, 477, 497}, {0, 0}},
            {{0, 129, 98, 126}, {507, 484, 504}, {0, 0}},
            {{0, 130, 99, 128}, {508, 485, 506}, {0, 0}},
            {{0, 127, 98, 129}, {505, 484, 507}, {0, 0}},
            {{0, 125, 99, 130}, {503, 485, 508}, {0, 0}},
            {{0, 128, 45, 130}, {506, 467, 508}, {0, 0}},
            {{0, 147, 54, 53}, {521, 472, 471}, {0, 0}},
            {{0, 68, 76, 100}, {414, 420, 434}, {0, 0}},
            {{0, 100, 132, 68}, {434, 439, 414}, {0, 0}},
            {{0, 134, 17, 18}, {441, 391, 392}, {0, 0}},
            {{0, 14, 9, 109}, {452, 450, 493}, {0, 0}},
            {{0, 136, 148, 30}, {513, 357, 460}, {0, 0}},
            {{0, 152, 50, 131}, {361, 469, 509}, {0, 0}},
            {{0, 136, 16, 149}, {513, 453, 358}, {0, 0}},
            {{0, 145, 144, 137}, {520, 519, 514}, {0, 0}},
            {{0, 137, 142, 78}, {514, 517, 479}, {0, 0}},
            {{0, 77, 142, 137}, {478, 517, 514}, {0, 0}},
            {{0, 66, 153, 151}, {476, 362, 360}, {0, 0}},
            {{0, 151, 131, 66}, {360, 509, 476}, {0, 0}},
            {{0, 88, 72, 138}, {425, 417, 442}, {0, 0}},
            {{0, 111, 133, 104}, {495, 510, 488}, {0, 0}},
            {{0, 112, 9, 135}, {496, 450, 512}, {0, 0}},
            {{0, 106, 48, 103}, {490, 468, 487}, {0, 0}},
            {{0, 78, 125, 130}, {479, 503, 508}, {0, 0}},
            {{0, 129, 126, 77}, {507, 504, 478}, {0, 0}},
            {{0, 137, 143, 77}, {514, 518, 478}, {0, 0}},
            {{0, 145, 45, 128}, {520, 467, 506}, {0, 0}},
            {{0, 137, 45, 145}, {514, 467, 520}, {0, 0}},
            {{0, 128, 152, 145}, {506, 361, 520}, {0, 0}},
            {{0, 144, 127, 143}, {519, 505, 518}, {0, 0}},
            {{0, 144, 143, 137}, {519, 518, 514}, {0, 0}},
            {{0, 146, 89, 68}, {446, 426, 414}, {0, 0}},
            {{0, 59, 68, 132}, {408, 414, 439}, {0, 0}},
            {{0, 19, 20, 147}, {455, 456, 521}, {0, 0}},
            {{0, 53, 19, 147}, {471, 455, 521}, {0, 0}},
        },
        .prims07 = {
            {{40, 7, 10, 43}, {466, 451, 448, 463}},
            {{145, 152, 149, 144}, {519, 358, 361, 520}},
            {{122, 41, 37, 74}, {477, 462, 464, 500}},
            {{121, 74, 4, 8}, {449, 447, 477, 499}},
            {{120, 7, 40, 119}, {497, 463, 448, 498}},
            {{53, 43, 10, 19}, {455, 451, 466, 471}},
            {{50, 133, 66, 131}, {509, 476, 510, 469}},
            {{16, 136, 30, 134}, {511, 460, 513, 453}},
        },
        .prims08 = {
            {{0, 79, 114, 91}, {529, 531, 530}, {542, 544, 543}, {{144, 60}, {134, 50}, {153, 50}}, 0x20, 1},
            {{0, 58, 110, 118}, {558, 569, 573}, {586, 597, 601}, {{22, 32}, {7, 63}, {29, 42}}, 0x20, 2},
            {{0, 54, 55, 61}, {555, 556, 559}, {583, 584, 587}, {{77, 41}, {55, 31}, {51, 35}}, 0x20, 2},
            {{0, 108, 56, 81}, {567, 557, 563}, {595, 585, 591}, {{86, 79}, {89, 52}, {52, 57}}, 0x20, 2},
            {{0, 110, 106, 62}, {569, 565, 560}, {597, 593, 588}, {{7, 63}, {32, 76}, {30, 57}}, 0x20, 2},
            {{0, 105, 26, 80}, {564, 553, 562}, {592, 581, 590}, {{32, 76}, {30, 57}, {52, 57}}, 0x20, 2},
            {{0, 110, 58, 27}, {569, 558, 554}, {597, 586, 582}, {{7, 63}, {22, 32}, {1, 35}}, 0x20, 2},
            {{0, 106, 124, 81}, {565, 575, 563}, {593, 603, 591}, {{32, 76}, {55, 78}, {52, 57}}, 0x20, 2},
            {{0, 125, 78, 44}, {532, 528, 526}, {545, 541, 539}, {{101, 40}, {125, 69}, {127, 59}}, 0x20, 1},
            {{0, 81, 56, 115}, {563, 557, 570}, {591, 585, 598}, {{52, 57}, {89, 52}, {74, 43}}, 0x20, 2},
            {{0, 23, 90, 101}, {606, 609, 610}, {615, 618, 619}, {{169, 213}, {154, 186}, {171, 144}}, 0x00, 0},
            {{0, 58, 55, 59}, {625, 624, 626}, {633, 632, 634}, {{166, 216}, {194, 216}, {194, 168}}, 0x00, 0},
            {{0, 80, 26, 25}, {562, 553, 552}, {590, 581, 580}, {{52, 57}, {30, 57}, {51, 35}}, 0x20, 2},
            {{0, 114, 4, 31}, {531, 522, 524}, {544, 535, 537}, {{134, 50}, {130, 35}, {144, 37}}, 0x20, 1},
            {{0, 79, 11, 114}, {529, 523, 531}, {542, 536, 544}, {{144, 60}, {127, 59}, {134, 50}}, 0x20, 1},
            {{0, 31, 37, 91}, {524, 525, 530}, {537, 538, 543}, {{144, 37}, {130, 35}, {134, 50}}, 0x20, 1},
            {{0, 80, 22, 107}, {562, 550, 566}, {590, 578, 594}, {{52, 57}, {89, 52}, {86, 79}}, 0x20, 2},
            {{0, 89, 21, 23}, {608, 605, 606}, {617, 614, 615}, {{212, 152}, {197, 211}, {169, 213}}, 0x00, 0},
            {{0, 117, 109, 23}, {572, 568, 551}, {600, 596, 579}, {{29, 42}, {7, 63}, {22, 32}}, 0x20, 2},
            {{0, 23, 101, 89}, {606, 610, 608}, {615, 619, 617}, {{169, 213}, {171, 144}, {212, 152}}, 0x00, 0},
            {{0, 20, 22, 116}, {548, 550, 571}, {576, 578, 599}, {{89, 53}, {77, 41}, {74, 43}}, 0x20, 2},
            {{0, 105, 109, 26}, {564, 568, 553}, {592, 596, 581}, {{32, 76}, {7, 63}, {30, 57}}, 0x20, 2},
            {{0, 26, 109, 117}, {553, 568, 572}, {581, 596, 600}, {{30, 57}, {7, 63}, {29, 42}}, 0x20, 2},
            {{0, 4, 114, 126}, {522, 531, 533}, {535, 544, 546}, {{130, 35}, {134, 50}, {101, 40}}, 0x20, 1},
            {{0, 118, 110, 62}, {573, 569, 560}, {601, 597, 588}, {{29, 42}, {7, 63}, {30, 57}}, 0x20, 2},
            {{0, 115, 56, 54}, {570, 557, 555}, {598, 585, 583}, {{89, 53}, {77, 41}, {74, 43}}, 0x20, 2},
            {{0, 61, 62, 81}, {559, 560, 563}, {587, 588, 591}, {{51, 35}, {30, 57}, {52, 57}}, 0x20, 2},
            {{0, 63, 23, 109}, {561, 551, 568}, {589, 579, 596}, {{1, 35}, {22, 32}, {7, 63}}, 0x20, 2},
            {{0, 25, 21, 20}, {552, 549, 548}, {580, 577, 576}, {{51, 35}, {55, 31}, {77, 41}}, 0x20, 2},
            {{0, 23, 21, 25}, {551, 549, 552}, {579, 577, 580}, {{22, 32}, {55, 31}, {51, 35}}, 0x20, 2},
            {{0, 116, 22, 80}, {571, 550, 562}, {599, 578, 590}, {{74, 43}, {89, 52}, {52, 57}}, 0x20, 2},
            {{0, 125, 91, 37}, {532, 530, 525}, {545, 543, 538}, {{101, 40}, {134, 50}, {130, 35}}, 0x20, 1},
            {{0, 91, 44, 79}, {530, 526, 529}, {543, 539, 542}, {{134, 50}, {127, 59}, {144, 60}}, 0x20, 1},
            {{0, 11, 126, 114}, {523, 533, 531}, {536, 546, 544}, {{127, 59}, {101, 40}, {134, 50}}, 0x20, 1},
            {{0, 91, 125, 44}, {530, 532, 526}, {543, 545, 539}, {{134, 50}, {101, 40}, {127, 59}}, 0x20, 1},
            {{0, 11, 77, 126}, {523, 527, 533}, {536, 540, 546}, {{127, 59}, {125, 69}, {101, 40}}, 0x20, 1},
            {{0, 91, 114, 31}, {530, 531, 524}, {543, 544, 537}, {{153, 50}, {134, 50}, {144, 37}}, 0x20, 1},
            {{0, 27, 58, 96}, {622, 625, 627}, {630, 633, 635}, {{143, 206}, {166, 216}, {166, 182}}, 0x00, 0},
            {{0, 61, 55, 58}, {559, 556, 558}, {587, 584, 586}, {{51, 35}, {55, 31}, {22, 32}}, 0x20, 2},
            {{0, 90, 23, 63}, {609, 606, 607}, {618, 615, 616}, {{154, 186}, {169, 213}, {149, 214}}, 0x00, 0},
            {{0, 59, 96, 58}, {626, 627, 625}, {634, 635, 633}, {{194, 168}, {166, 182}, {166, 216}}, 0x00, 0},
            {{0, 116, 25, 20}, {571, 552, 548}, {599, 580, 576}, {{74, 43}, {51, 35}, {77, 41}}, 0x20, 2},
            {{0, 54, 61, 115}, {555, 559, 570}, {583, 587, 598}, {{77, 41}, {51, 35}, {74, 43}}, 0x20, 2},
            {{0, 80, 25, 116}, {562, 552, 571}, {590, 580, 599}, {{52, 57}, {51, 35}, {74, 43}}, 0x20, 2},
            {{0, 115, 61, 81}, {570, 559, 563}, {598, 587, 591}, {{74, 43}, {51, 35}, {52, 57}}, 0x20, 2},
            {{0, 62, 61, 118}, {560, 559, 573}, {588, 587, 601}, {{30, 57}, {51, 35}, {29, 42}}, 0x20, 2},
            {{0, 118, 61, 58}, {573, 559, 558}, {601, 587, 586}, {{29, 42}, {51, 35}, {22, 32}}, 0x20, 2},
            {{0, 23, 25, 117}, {551, 552, 572}, {579, 580, 600}, {{22, 32}, {51, 35}, {29, 42}}, 0x20, 2},
            {{0, 117, 25, 26}, {572, 552, 553}, {600, 580, 581}, {{29, 42}, {51, 35}, {30, 57}}, 0x20, 2},
            {{0, 80, 123, 105}, {562, 574, 564}, {590, 602, 592}, {{52, 57}, {55, 78}, {32, 76}}, 0x20, 2},
            {{0, 81, 62, 106}, {563, 560, 565}, {591, 588, 593}, {{52, 57}, {30, 57}, {32, 76}}, 0x20, 2},
            {{0, 107, 123, 80}, {566, 574, 562}, {594, 602, 590}, {{86, 79}, {55, 78}, {52, 57}}, 0x20, 2},
            {{0, 81, 124, 108}, {563, 575, 567}, {591, 603, 595}, {{52, 57}, {55, 78}, {86, 79}}, 0x20, 2},
            {{0, 146, 147, 20}, {611, 612, 604}, {620, 621, 613}, {{249, 154}, {249, 233}, {225, 225}}, 0x00, 0},
            {{0, 59, 55, 54}, {626, 624, 623}, {634, 632, 631}, {{194, 168}, {194, 216}, {224, 224}}, 0x00, 0},
            {{0, 146, 54, 147}, {628, 623, 629}, {636, 631, 637}, {{246, 148}, {224, 224}, {245, 232}}, 0x00, 0},
            {{0, 20, 21, 89}, {604, 605, 608}, {613, 614, 617}, {{225, 225}, {197, 211}, {212, 152}}, 0x00, 0},
            {{0, 20, 89, 146}, {604, 608, 611}, {613, 617, 620}, {{225, 225}, {212, 152}, {249, 154}}, 0x00, 0},
            {{0, 54, 146, 59}, {623, 628, 626}, {631, 636, 634}, {{224, 224}, {246, 148}, {194, 168}}, 0x00, 0},
        },
        .prims09 = {
            {{44, 78, 142, 79}, {529, 534, 528, 526}, {542, 547, 541, 539}, {{144, 60}, {144, 73}, {125, 69}, {127, 59}}, 0x20, 1, {0, 0}},
            {{11, 79, 142, 77}, {527, 534, 529, 523}, {540, 547, 542, 536}, {{125, 69}, {144, 73}, {144, 60}, {127, 59}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1262, 79}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 638, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 9,
            .prim_count = {[6] = 27, [7] = 3},
            .bbox = {
                {-3849, -3781, -2428, 0}, {3544, 754, 1287, 0}, {-3849, -3781, -2428, 0},
                {3544, -3781, -2428, 0}, {-3849, -3781, 1287, 0}, {-3849, 754, -2428, 0},
            },
        },
        .vertices = {
            {-2071, -817, -2309, 0}, {-2053, -2645, -2428, 0}, {-3386, -2994, -1938, 0},
            {-3849, -1290, 443, 0}, {-3845, -3289, -1348, 0}, {1749, -817, -2309, 0},
            {1731, -2553, -2428, 0}, {3063, -2994, -1938, 0}, {3544, -1290, 443, 0},
            {2139, -3781, -1091, 0}, {3522, -3289, -1348, 0}, {-2462, -3781, -1091, 0},
            {-1371, -1412, -372, 0}, {1185, -1408, -375, 0}, {-3298, -1053, -1371, 0},
            {2948, -1053, -1371, 0},
        },
        .group0 = { {{182, 144, 0, 0}, 16}, {
            {-1358, 1938, -3343, 0}, {-747, 258, -4019, 0}, {-2539, 705, -3136, 0},
            {-2843, -1224, 2683, 0}, {-4073, -391, -191, 0}, {1373, 1943, -3334, 0},
            {753, 264, -4018, 0}, {2557, 732, -3115, 0}, {2843, -1197, 2694, 0},
            {97, -1867, 3644, 0}, {4074, -347, -238, 0}, {-118, -1876, 3639, 0},
            {637, -2539, 3150, 0}, {-657, -2550, 3138, 0}, {-3179, 1724, -1922, 0},
            {3166, 1734, -1935, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 3595), BAG2_COPY_OUT(4, 3588), BAG2_COPY_OUT(2, 3586),
            BAG2_COPY_OUT(1, 3585), BAG2_COPY_OUT(6, 3590), BAG2_COPY_OUT(7, 3591),
            BAG2_COPY_OUT(10, 3594), BAG2_COPY_OUT(9, 3593),
        },
        .copy_in = {
            BAG2_COPY_IN(3356, 16), BAG2_COPY_IN(3357, 17), BAG2_COPY_IN(3415, 18),
            BAG2_COPY_IN(3074, 19), BAG2_COPY_IN(3392, 20), BAG2_COPY_IN(3393, 21),
            BAG2_COPY_IN(3077, 22), BAG2_COPY_IN(3377, 23), BAG2_COPY_IN(3343, 24),
        },
        .prims06 = {
            {{0, 24, 21, 8}, {390, 411, 646}, {0, 0}},
            {{0, 3, 23, 12}, {641, 404, 650}, {0, 0}},
            {{0, 15, 8, 21}, {653, 646, 411}, {0, 0}},
            {{0, 5, 6, 7}, {643, 644, 645}, {0, 0}},
            {{0, 20, 18, 5}, {410, 424, 643}, {0, 0}},
            {{0, 15, 5, 7}, {653, 643, 645}, {0, 0}},
            {{0, 18, 0, 5}, {424, 638, 643}, {0, 0}},
            {{0, 14, 3, 4}, {652, 641, 642}, {0, 0}},
            {{0, 2, 0, 14}, {640, 638, 652}, {0, 0}},
            {{0, 0, 18, 16}, {638, 424, 394}, {0, 0}},
            {{0, 2, 1, 0}, {640, 639, 638}, {0, 0}},
            {{0, 17, 3, 14}, {395, 641, 652}, {0, 0}},
            {{0, 8, 10, 9}, {646, 648, 647}, {0, 0}},
            {{0, 3, 17, 23}, {641, 395, 404}, {0, 0}},
            {{0, 13, 24, 8}, {651, 390, 646}, {0, 0}},
            {{0, 11, 4, 3}, {649, 642, 641}, {0, 0}},
            {{0, 12, 11, 3}, {650, 649, 641}, {0, 0}},
            {{0, 12, 23, 19}, {650, 404, 363}, {0, 0}},
            {{0, 22, 24, 13}, {364, 390, 651}, {0, 0}},
            {{0, 8, 9, 13}, {646, 647, 651}, {0, 0}},
            {{0, 14, 0, 16}, {652, 638, 394}, {0, 0}},
            {{0, 20, 5, 15}, {410, 643, 653}, {0, 0}},
            {{0, 15, 7, 10}, {653, 645, 648}, {0, 0}},
            {{0, 16, 17, 14}, {394, 395, 652}, {0, 0}},
            {{0, 15, 21, 20}, {653, 411, 410}, {0, 0}},
            {{0, 10, 8, 15}, {648, 646, 653}, {0, 0}},
            {{0, 4, 2, 14}, {642, 640, 652}, {0, 0}},
        },
        .prims07 = {
            {{12, 13, 9, 11}, {649, 647, 651, 650}},
            {{6, 5, 0, 1}, {639, 638, 643, 644}},
            {{19, 22, 13, 12}, {650, 651, 364, 363}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {161, 1152, -1732}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 654, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 8,
            .prim_count = {[6] = 18, [7] = 4},
            .bbox = {
                {-4707, -5420, -1399, 0}, {4707, 526, 1097, 0}, {-4707, -5420, -1399, 0},
                {4707, -5420, -1399, 0}, {-4707, -5420, 1097, 0}, {-4707, 526, -1399, 0},
            },
        },
        .vertices = {
            {-4344, -1641, -489, 0}, {-4707, -4562, 369, 0}, {-3007, -5421, 1098, 0},
            {-2509, -1549, -1400, 0}, {-2507, -1712, 807, 0}, {-2691, -3732, -260, 0},
            {4344, -1641, -489, 0}, {4707, -4562, 369, 0}, {3007, -5421, 1098, 0},
            {2509, -1549, -1400, 0}, {2507, -1712, 807, 0}, {2691, -3732, -260, 0},
        },
        .group0 = { {{182, 144, 0, 0}, 12}, {
            {-3695, 1103, 1382, 0}, {-2563, -1246, -2942, 0}, {-1147, 734, 3863, 0},
            {-1024, 42, -3966, 0}, {-1213, 531, 3876, 0}, {-182, -1882, -3634, 0},
            {3695, 1103, 1382, 0}, {2563, -1246, -2942, 0}, {1147, 734, 3863, 0},
            {1024, 42, -3966, 0}, {1213, 531, 3876, 0}, {182, -1882, -3634, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 3842), BAG2_COPY_OUT(1, 3841), BAG2_COPY_OUT(5, 3845),
            BAG2_COPY_OUT(11, 3851), BAG2_COPY_OUT(7, 3847), BAG2_COPY_OUT(8, 3848),
        },
        .copy_in = {
            BAG2_COPY_IN(3585, 12), BAG2_COPY_IN(3586, 13), BAG2_COPY_IN(3588, 14),
            BAG2_COPY_IN(3590, 15), BAG2_COPY_IN(3591, 16), BAG2_COPY_IN(3594, 17),
            BAG2_COPY_IN(3595, 18), BAG2_COPY_IN(3593, 19),
        },
        .prims06 = {
            {{0, 0, 3, 13}, {654, 657, 640}, {0, 0}},
            {{0, 6, 17, 16}, {660, 648, 645}, {0, 0}},
            {{0, 1, 5, 3}, {655, 659, 657}, {0, 0}},
            {{0, 7, 6, 9}, {661, 660, 663}, {0, 0}},
            {{0, 0, 14, 18}, {654, 642, 649}, {0, 0}},
            {{0, 12, 13, 3}, {639, 640, 657}, {0, 0}},
            {{0, 18, 4, 0}, {649, 658, 654}, {0, 0}},
            {{0, 8, 6, 7}, {662, 660, 661}, {0, 0}},
            {{0, 6, 10, 19}, {660, 664, 647}, {0, 0}},
            {{0, 6, 8, 10}, {660, 662, 664}, {0, 0}},
            {{0, 9, 16, 15}, {663, 645, 644}, {0, 0}},
            {{0, 3, 0, 1}, {657, 654, 655}, {0, 0}},
            {{0, 13, 14, 0}, {640, 642, 654}, {0, 0}},
            {{0, 6, 19, 17}, {660, 647, 648}, {0, 0}},
            {{0, 1, 0, 2}, {655, 654, 656}, {0, 0}},
            {{0, 4, 2, 0}, {658, 656, 654}, {0, 0}},
            {{0, 16, 9, 6}, {645, 663, 660}, {0, 0}},
            {{0, 9, 11, 7}, {663, 665, 661}, {0, 0}},
        },
        .prims07 = {
            {{19, 10, 4, 18}, {649, 658, 664, 647}},
            {{3, 5, 11, 9}, {663, 665, 659, 657}},
            {{12, 3, 9, 15}, {644, 663, 657, 639}},
            {{10, 8, 2, 4}, {658, 656, 662, 664}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-161, -3172, -1794}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 6, .normal_base = 666, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 8, [7] = 2},
            .bbox = {
                {-4707, -2551, -1985, 0}, {4707, 1024, 776, 0}, {-4707, -2551, 776, 0},
                {-4707, -2551, -1985, 0}, {4707, -2551, 776, 0}, {-4707, 1024, 776, 0},
            },
        },
        .vertices = {
            {-2062, -2552, -1311, 0}, {2062, -2552, -1311, 0}, {-2245, -712, -1986, 0},
            {2245, -712, -1986, 0}, {-3753, -995, -1302, 0}, {3753, -995, -1302, 0},
        },
        .group0 = { {{182, 144, 0, 0}, 6}, {
            {-1397, -3149, 2215, 0}, {1397, -3149, 2215, 0}, {-913, 2367, -3216, 0},
            {913, 2367, -3216, 0}, {-3697, -883, -1527, 0}, {3697, -883, -1527, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 4096), BAG2_COPY_OUT(4, 4100), BAG2_COPY_OUT(2, 4098),
            BAG2_COPY_OUT(3, 4099), BAG2_COPY_OUT(5, 4101), BAG2_COPY_OUT(1, 4097),
        },
        .copy_in = {
            BAG2_COPY_IN(3841, 6), BAG2_COPY_IN(3842, 7), BAG2_COPY_IN(3845, 8),
            BAG2_COPY_IN(3847, 9), BAG2_COPY_IN(3848, 10), BAG2_COPY_IN(3851, 11),
        },
        .prims06 = {
            {{0, 4, 2, 8}, {670, 668, 659}, {0, 0}},
            {{0, 7, 4, 6}, {656, 670, 655}, {0, 0}},
            {{0, 11, 3, 5}, {665, 669, 671}, {0, 0}},
            {{0, 8, 6, 4}, {659, 655, 670}, {0, 0}},
            {{0, 10, 5, 1}, {662, 671, 667}, {0, 0}},
            {{0, 9, 5, 10}, {661, 671, 662}, {0, 0}},
            {{0, 5, 9, 11}, {671, 661, 665}, {0, 0}},
            {{0, 0, 4, 7}, {666, 670, 656}, {0, 0}},
        },
        .prims07 = {
            {{0, 7, 10, 1}, {667, 662, 656, 666}},
            {{2, 3, 11, 8}, {659, 665, 669, 668}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -4756, 321}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child -1, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 13, .normal_base = 672, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 26, [7] = 2},
            .bbox = {
                {-5059, -1161, -3677, 0}, {5059, 3133, 81, 0}, {-5059, -1161, -3677, 0},
                {5059, -1161, -3677, 0}, {-5059, -1161, 81, 0}, {-5059, 3133, -3677, 0},
            },
        },
        .vertices = {
            {-4695, 484, -1976, 0}, {-5059, 2342, -2944, 0}, {-3408, 1421, -2059, 0},
            {-2201, -15, -2624, 0}, {-2799, 3134, -3677, 0}, {-1316, 1318, -2146, 0},
            {4695, 484, -1976, 0}, {5059, 2342, -2944, 0}, {3408, 1421, -2059, 0},
            {2201, -15, -2624, 0}, {2799, 3134, -3677, 0}, {1316, 1318, -2146, 0},
            {0, 2119, -3537, 0},
        },
        .group0 = { {{182, 144, 0, 0}, 13}, {
            {-3827, -1078, 983, 0}, {306, 3496, -2112, 0}, {-675, 3689, 1646, 0},
            {-1134, -2160, -3290, 0}, {-139, 78, -4093, 0}, {-55, 3959, 1051, 0},
            {3827, -1078, 983, 0}, {-306, 3496, -2112, 0}, {675, 3689, 1646, 0},
            {1134, -2160, -3290, 0}, {139, 78, -4093, 0}, {55, 3959, 1051, 0}, {0, 3429, -2241, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4096, 13), BAG2_COPY_IN(4097, 14), BAG2_COPY_IN(4098, 15),
            BAG2_COPY_IN(4099, 16), BAG2_COPY_IN(4100, 17), BAG2_COPY_IN(4101, 18),
        },
        .prims06 = {
            {{0, 3, 0, 17}, {675, 672, 670}, {0, 0}},
            {{0, 3, 1, 0}, {675, 673, 672}, {0, 0}},
            {{0, 3, 9, 12}, {675, 681, 684}, {0, 0}},
            {{0, 5, 12, 11}, {677, 684, 683}, {0, 0}},
            {{0, 17, 13, 3}, {670, 666, 675}, {0, 0}},
            {{0, 17, 0, 2}, {670, 672, 674}, {0, 0}},
            {{0, 1, 3, 2}, {673, 675, 674}, {0, 0}},
            {{0, 4, 5, 2}, {676, 677, 674}, {0, 0}},
            {{0, 2, 15, 17}, {674, 668, 670}, {0, 0}},
            {{0, 3, 12, 5}, {675, 684, 677}, {0, 0}},
            {{0, 2, 3, 4}, {674, 675, 676}, {0, 0}},
            {{0, 9, 14, 18}, {681, 667, 671}, {0, 0}},
            {{0, 15, 2, 5}, {668, 674, 677}, {0, 0}},
            {{0, 11, 12, 9}, {683, 684, 681}, {0, 0}},
            {{0, 10, 9, 8}, {682, 681, 680}, {0, 0}},
            {{0, 7, 6, 8}, {679, 678, 680}, {0, 0}},
            {{0, 9, 10, 11}, {681, 682, 683}, {0, 0}},
            {{0, 11, 8, 16}, {683, 680, 669}, {0, 0}},
            {{0, 5, 4, 3}, {677, 676, 675}, {0, 0}},
            {{0, 18, 16, 8}, {671, 669, 680}, {0, 0}},
            {{0, 18, 6, 9}, {671, 678, 681}, {0, 0}},
            {{0, 6, 7, 9}, {678, 679, 681}, {0, 0}},
            {{0, 8, 6, 18}, {680, 678, 671}, {0, 0}},
            {{0, 8, 9, 7}, {680, 681, 679}, {0, 0}},
            {{0, 2, 0, 1}, {674, 672, 673}, {0, 0}},
            {{0, 8, 11, 10}, {680, 683, 682}, {0, 0}},
        },
        .prims07 = {
            {{13, 14, 9, 3}, {675, 681, 667, 666}},
            {{5, 11, 16, 15}, {668, 669, 683, 677}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -1390, -1384}, 0},
    },
    /* node 18: type 1, parent 11, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 685, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 42},
            .bbox = {
                {-1548, -5968, -1245, 0}, {1415, 1228, 1614, 0}, {-1759, -5968, -1021, 0},
                {1190, -5968, -1385, 0}, {-1431, -5968, 1639, 0}, {-1759, 1228, -1021, 0},
            },
        },
        .vertices = {
            {1415, -455, 433, 0}, {1296, -516, -488, 0}, {1042, 590, 519, 0}, {1021, 497, -472, 0},
            {139, -369, 1242, 0}, {255, -555, -1245, 0}, {-513, -209, 417, 0},
            {-134, -1159, 915, 0}, {-294, -5904, 263, 0}, {1052, -5968, 245, 0},
            {1334, -3458, -18, 0}, {753, -5250, -766, 0}, {787, -4174, 1225, 0},
            {-99, -4190, 1173, 0}, {-380, -3575, -56, 0}, {-62, -5265, -632, 0},
            {1203, -1708, 376, 0}, {559, -1768, 1382, 0}, {559, -1653, -1233, 0},
            {-127, -1322, -737, 0}, {-485, -248, -675, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 21}, {
            {3787, 506, 1477, 0}, {3573, 82, -2001, 0}, {2301, 2451, 2340, 0},
            {2270, 2731, -2041, 0}, {811, 387, 3996, 0}, {-143, -104, -4092, 0},
            {672, -4017, -439, 0}, {-3633, -204, 1881, 0}, {-4089, -175, -171, 0},
            {4070, -457, -4, 0}, {4066, -95, -487, 0}, {2585, -501, -3137, 0},
            {3081, -130, 2696, 0}, {-3029, -2, 2757, 0}, {-3994, -62, -904, 0},
            {-2942, -257, -2838, 0}, {4053, -362, 468, 0}, {899, 7, 3996, 0}, {744, -382, -4010, 0},
            {-3630, -820, -1712, 0}, {627, -3815, 1354, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 4621), BAG2_COPY_OUT(8, 4616), BAG2_COPY_OUT(15, 4623),
            BAG2_COPY_OUT(11, 4619), BAG2_COPY_OUT(9, 4617), BAG2_COPY_OUT(12, 4620),
        },
        .copy_in = {
            BAG2_COPY_IN(2836, 21), BAG2_COPY_IN(2820, 22), BAG2_COPY_IN(2823, 23),
            BAG2_COPY_IN(2817, 24), BAG2_COPY_IN(2818, 25), BAG2_COPY_IN(2822, 26),
        },
        .prims06 = {
            {{0, 21, 5, 3}, {324, 690, 688}, {0, 0}},
            {{0, 26, 25, 2}, {310, 306, 687}, {0, 0}},
            {{0, 20, 6, 19}, {705, 691, 704}, {0, 0}},
            {{0, 15, 11, 18}, {700, 696, 703}, {0, 0}},
            {{0, 15, 14, 8}, {700, 699, 693}, {0, 0}},
            {{0, 8, 14, 13}, {693, 699, 698}, {0, 0}},
            {{0, 0, 2, 3}, {685, 687, 688}, {0, 0}},
            {{0, 12, 10, 9}, {697, 695, 694}, {0, 0}},
            {{0, 18, 11, 10}, {703, 696, 695}, {0, 0}},
            {{0, 7, 4, 17}, {692, 689, 702}, {0, 0}},
            {{0, 9, 10, 11}, {694, 695, 696}, {0, 0}},
            {{0, 16, 10, 12}, {701, 695, 697}, {0, 0}},
            {{0, 7, 13, 14}, {692, 698, 699}, {0, 0}},
            {{0, 4, 7, 6}, {689, 692, 691}, {0, 0}},
            {{0, 3, 1, 0}, {688, 686, 685}, {0, 0}},
            {{0, 22, 23, 6}, {308, 311, 691}, {0, 0}},
            {{0, 2, 0, 4}, {687, 685, 689}, {0, 0}},
            {{0, 23, 26, 4}, {311, 310, 689}, {0, 0}},
            {{0, 3, 2, 25}, {688, 687, 306}, {0, 0}},
            {{0, 3, 24, 21}, {688, 305, 324}, {0, 0}},
            {{0, 1, 3, 5}, {686, 688, 690}, {0, 0}},
            {{0, 2, 4, 26}, {687, 689, 310}, {0, 0}},
            {{0, 18, 1, 5}, {703, 686, 690}, {0, 0}},
            {{0, 16, 0, 1}, {701, 685, 686}, {0, 0}},
            {{0, 17, 4, 0}, {702, 689, 685}, {0, 0}},
            {{0, 17, 12, 13}, {702, 697, 698}, {0, 0}},
            {{0, 14, 15, 18}, {699, 700, 703}, {0, 0}},
            {{0, 13, 7, 17}, {698, 692, 702}, {0, 0}},
            {{0, 12, 17, 16}, {697, 702, 701}, {0, 0}},
            {{0, 0, 16, 17}, {685, 701, 702}, {0, 0}},
            {{0, 1, 18, 16}, {686, 703, 701}, {0, 0}},
            {{0, 10, 16, 18}, {695, 701, 703}, {0, 0}},
            {{0, 18, 5, 19}, {703, 690, 704}, {0, 0}},
            {{0, 14, 18, 19}, {699, 703, 704}, {0, 0}},
            {{0, 19, 6, 7}, {704, 691, 692}, {0, 0}},
            {{0, 19, 7, 14}, {704, 692, 699}, {0, 0}},
            {{0, 22, 6, 20}, {308, 691, 705}, {0, 0}},
            {{0, 25, 24, 3}, {306, 305, 688}, {0, 0}},
            {{0, 6, 23, 4}, {691, 311, 689}, {0, 0}},
            {{0, 20, 5, 21}, {705, 690, 324}, {0, 0}},
            {{0, 19, 5, 20}, {704, 690, 705}, {0, 0}},
            {{0, 20, 21, 22}, {705, 324, 308}, {0, 0}},
        },
        .transform = {{4096, 0, 0}, 0, {4096, 4096, 4096}, 0, {3468, 747, -887}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 706, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 5, .copy_in_count = 6,
            .prim_count = {[6] = 27, [7] = 3},
            .bbox = {
                {-829, -5447, -931, 0}, {915, 2248, 1124, 0}, {-856, -5447, -772, 0},
                {790, -5447, -975, 0}, {-605, -5447, 1258, 0}, {-856, 2248, -772, 0},
            },
        },
        .vertices = {
            {-320, 549, -592, 0}, {-829, -1640, -731, 0}, {431, -1658, -932, 0}, {308, 476, 877, 0},
            {-353, -5447, -92, 0}, {98, -5443, -672, 0}, {-409, -5444, 684, 0},
            {449, -1799, 1007, 0}, {-668, -1738, 752, 0}, {916, -1742, 42, 0}, {486, -77, -663, 0},
            {-369, 512, 762, 0}, {-284, -63, -556, 0}, {469, -5437, -521, 0}, {550, -5437, 461, 0},
            {380, 550, -713, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 16}, {
            {-2558, -649, -3132, 0}, {-3220, 286, -2515, 0}, {1768, 77, -3694, 0},
            {2264, -100, 3412, 0}, {-3161, -625, -2528, 0}, {-1182, -478, -3893, 0},
            {-2876, -550, 2864, 0}, {1162, -50, 3927, 0}, {-3270, 96, 2465, 0}, {4096, 47, 34, 0},
            {1994, 432, -3552, 0}, {-1916, -151, 3617, 0}, {-2281, 366, -3383, 0},
            {2981, -493, -2765, 0}, {3455, -467, 2149, 0}, {1969, -491, -3558, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 4870), BAG2_COPY_OUT(4, 4868), BAG2_COPY_OUT(5, 4869),
            BAG2_COPY_OUT(13, 4877), BAG2_COPY_OUT(14, 4878),
        },
        .copy_in = {
            BAG2_COPY_IN(4616, 16), BAG2_COPY_IN(4617, 17), BAG2_COPY_IN(4619, 18),
            BAG2_COPY_IN(4620, 19), BAG2_COPY_IN(4621, 20), BAG2_COPY_IN(4623, 21),
        },
        .prims06 = {
            {{0, 20, 11, 16}, {698, 717, 693}, {0, 0}},
            {{0, 10, 12, 1}, {716, 718, 707}, {0, 0}},
            {{0, 12, 16, 1}, {718, 693, 707}, {0, 0}},
            {{0, 9, 7, 3}, {715, 713, 709}, {0, 0}},
            {{0, 16, 11, 8}, {693, 717, 714}, {0, 0}},
            {{0, 19, 3, 11}, {697, 709, 717}, {0, 0}},
            {{0, 15, 10, 17}, {721, 716, 694}, {0, 0}},
            {{0, 6, 4, 1}, {712, 710, 707}, {0, 0}},
            {{0, 17, 3, 19}, {694, 709, 697}, {0, 0}},
            {{0, 7, 14, 6}, {713, 720, 712}, {0, 0}},
            {{0, 13, 14, 9}, {719, 720, 715}, {0, 0}},
            {{0, 11, 3, 7}, {717, 709, 713}, {0, 0}},
            {{0, 16, 12, 0}, {693, 718, 706}, {0, 0}},
            {{0, 9, 17, 10}, {715, 694, 716}, {0, 0}},
            {{0, 1, 2, 10}, {707, 708, 716}, {0, 0}},
            {{0, 9, 2, 13}, {715, 708, 719}, {0, 0}},
            {{0, 3, 17, 9}, {709, 694, 715}, {0, 0}},
            {{0, 7, 9, 14}, {713, 715, 720}, {0, 0}},
            {{0, 1, 8, 6}, {707, 714, 712}, {0, 0}},
            {{0, 6, 8, 7}, {712, 714, 713}, {0, 0}},
            {{0, 7, 8, 11}, {713, 714, 717}, {0, 0}},
            {{0, 8, 1, 16}, {714, 707, 693}, {0, 0}},
            {{0, 11, 20, 19}, {717, 698, 697}, {0, 0}},
            {{0, 17, 18, 15}, {694, 696, 721}, {0, 0}},
            {{0, 0, 21, 16}, {706, 700, 693}, {0, 0}},
            {{0, 1, 13, 2}, {707, 719, 708}, {0, 0}},
            {{0, 10, 2, 9}, {716, 708, 715}, {0, 0}},
        },
        .prims07 = {
            {{0, 15, 18, 21}, {700, 696, 721, 706}},
            {{0, 12, 10, 15}, {721, 716, 718, 706}},
            {{5, 13, 1, 4}, {710, 707, 719, 711}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {311, -6423, 100}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child -1, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 66, .normal_base = 722, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 89, [7] = 23},
            .bbox = {
                {-2010, -4314, -1790, 0}, {1584, 96, 7003, 0}, {-2067, -4314, 6940, 0},
                {-1633, -4314, -1880, 0}, {1274, -4314, 7104, 0}, {-2067, 96, 6940, 0},
            },
        },
        .vertices = {
            {-2010, -2465, 5782, 0}, {-1173, -1015, 5782, 0}, {217, -3423, 2380, 0},
            {-612, -1987, 2380, 0}, {-888, -2465, 2380, 0}, {-1428, -2605, 1056, 0},
            {-1278, -2676, 1632, 0}, {-1376, -2038, 1176, 0}, {-562, -2072, 6092, 0},
            {502, -1015, 5782, 0}, {-562, -2072, 7003, 0}, {119, -2465, 6092, 0},
            {-888, -2465, 1855, 0}, {-99, -3895, -1405, 0}, {-888, -1508, 2380, 0},
            {-1441, -2465, 2380, 0}, {-888, -3423, 2380, 0}, {-1173, -3916, 5782, 0},
            {217, -1508, 2380, 0}, {770, -2465, 2380, 0}, {-59, -1987, 2380, 0},
            {-1225, -3531, -1260, 0}, {-562, -2858, 6092, 0}, {-789, -2465, 6092, 0},
            {-1044, -2465, 6557, 0}, {-789, -2465, 7003, 0}, {-690, -1852, 6557, 0},
            {19, -1852, 6557, 0}, {-108, -2072, 6092, 0}, {-108, -2072, 7003, 0},
            {1340, -2465, 5782, 0}, {-690, -3079, 6557, 0}, {-562, -2858, 7003, 0},
            {119, -2465, 7003, 0}, {373, -2465, 6557, 0}, {502, -3916, 5782, 0},
            {-108, -2858, 6092, 0}, {-108, -2858, 7003, 0}, {19, -3079, 6557, 0},
            {-59, -1987, 1733, 0}, {-612, -1987, -1790, 0}, {1344, -2519, -1351, 0},
            {1423, -2760, 1029, 0}, {-1048, -1240, 380, 0}, {119, -4180, 843, 0},
            {-888, -2465, 1027, 0}, {-612, -1987, 1052, 0}, {1584, -2646, -293, 0},
            {-59, -2944, 1409, 0}, {-612, -2944, 2380, 0}, {-59, -2944, 2380, 0},
            {217, -2465, 2380, 0}, {-1221, -1267, 1412, 0}, {214, -4314, -392, 0},
            {-616, -1993, 1801, 0}, {217, -2465, 1517, 0}, {-716, -2944, 1736, 0},
            {-1328, -3138, 300, 0}, {-1257, -3261, 684, 0}, {-59, -1987, -1790, 0},
            {-612, -2944, -1790, 0}, {217, -2465, -1790, 0}, {-59, -2944, -1790, 0},
            {-888, -2465, -1790, 0}, {-1731, -2975, 259, 0}, {-1620, -3072, 739, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 31}, {
            {-4040, 0, -676, 0}, {-2020, 3499, -676, 0}, {1044, -1808, -3524, 0}, {0, 0, -4096, 0},
            {-2362, 2727, -1940, 0}, {2020, 3499, -676, 0}, {-1347, 2333, 3086, 0},
            {3543, 682, -1940, 0}, {-1323, 2292, -3126, 0}, {-2646, 0, -3126, 0},
            {-868, -2505, -3122, 0}, {-2020, -3499, -676, 0}, {1323, 2292, -3126, 0},
            {2646, 0, -3126, 0}, {-1181, -3409, -1940, 0}, {-3543, -682, -1940, 0},
            {-4096, 3, 37, 0}, {-2424, 467, 3268, 0}, {-2423, 3266, 489, 0}, {2430, 3271, -415, 0},
            {1796, 3111, -1967, 0}, {1952, 2254, 2808, 0}, {4040, 0, -676, 0},
            {-2051, -3546, 37, 0}, {-1952, -2254, 2808, 0}, {2058, 0, 3542, 0}, {4040, 465, 489, 0},
            {1323, -3819, -664, 0}, {1796, -3111, -1967, 0}, {976, -2818, 2808, 0},
            {1618, -3740, -415, 0},
        } },
        .group1 = { {{115, 155, 255, 0}, 31}, {
            {-1007, -194, 3966, 0}, {-504, 873, 3970, 0}, {-2048, 3547, -28, 0}, {-4096, 0, 0, 0},
            {504, 873, 3970, 0}, {1007, -194, 3966, 0}, {-3526, 180, 2076, 0},
            {-504, -873, 3970, 0}, {1324, 3876, -18, 0}, {-671, -775, 3966, 0}, {-1008, 0, 3970, 0},
            {671, 775, 3966, 0}, {1007, 194, 3966, 0}, {671, -775, 3966, 0}, {504, -873, 3970, 0},
            {2041, 3103, 1727, 0}, {-2508, 2896, -1448, 0}, {-3508, 2114, 0, 0},
            {-2048, 3547, 0, 0}, {1532, -3361, 1770, 0}, {-2168, -3470, 181, 0},
            {2681, -3096, 0, 0}, {4022, 774, 0, 0}, {-1357, 3864, -18, 0}, {3531, -332, 2049, 0},
            {-1539, -3369, 1749, 0}, {871, 3159, -2458, 0}, {-779, -1200, -3838, 0},
            {1377, 75, -3857, 0}, {825, -1020, -3880, 0}, {-2120, 430, -3478, 0},
        } },
        .group2 = { {{255, 140, 178, 0}, 29}, {
            {-3558, 1887, -749, 0}, {-3281, -474, 2406, 0}, {-3268, 13, -2469, 0},
            {-2920, -785, 2763, 0}, {734, -2386, -3247, 0}, {-2971, -2284, -1654, 0},
            {2718, 2048, 2280, 0}, {2825, -339, -2946, 0}, {2952, -1222, 2562, 0},
            {-3827, 32, -1461, 0}, {75, -3171, 2591, 0}, {-1014, 2426, -3141, 0},
            {-1749, -1943, -3153, 0}, {4083, -145, -287, 0}, {229, -3371, 2315, 0},
            {-3098, 1410, 2278, 0}, {1128, -3906, -496, 0}, {-235, 1677, 3729, 0},
            {3531, -332, 2049, 0}, {-1539, -3369, 1749, 0}, {-3799, -1081, -1084, 0},
            {-2051, -3405, 987, 0}, {-2939, 223, -2844, 0}, {-779, -1200, -3838, 0},
            {1377, 75, -3857, 0}, {825, -1020, -3880, 0}, {-3398, 1346, -1849, 0},
            {-2761, 2042, -2232, 0}, {-3008, -2593, 1003, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4877, 66), BAG2_COPY_IN(4868, 67), BAG2_COPY_IN(4869, 68),
            BAG2_COPY_IN(4870, 69), BAG2_COPY_IN(4878, 70),
        },
        .prims06 = {
            {{0, 12, 4, 49}, {759, 756, 773}, {0, 0}},
            {{0, 67, 69, 43}, {710, 712, 793}, {0, 0}},
            {{0, 61, 41, 68}, {808, 791, 711}, {0, 0}},
            {{0, 59, 46, 40}, {779, 771, 769}, {0, 0}},
            {{0, 45, 57, 63}, {795, 804, 810}, {0, 0}},
            {{0, 13, 41, 61}, {788, 791, 808}, {0, 0}},
            {{0, 40, 45, 63}, {769, 770, 783}, {0, 0}},
            {{0, 39, 55, 51}, {768, 777, 775}, {0, 0}},
            {{0, 49, 50, 48}, {773, 774, 772}, {0, 0}},
            {{0, 70, 42, 55}, {720, 792, 802}, {0, 0}},
            {{0, 5, 7, 6}, {784, 786, 785}, {0, 0}},
            {{0, 50, 51, 55}, {774, 775, 777}, {0, 0}},
            {{0, 43, 7, 46}, {793, 786, 796}, {0, 0}},
            {{0, 45, 5, 64}, {795, 784, 811}, {0, 0}},
            {{0, 13, 62, 60}, {788, 809, 807}, {0, 0}},
            {{0, 52, 54, 12}, {799, 801, 787}, {0, 0}},
            {{0, 57, 21, 63}, {804, 789, 810}, {0, 0}},
            {{0, 46, 59, 43}, {796, 806, 793}, {0, 0}},
            {{0, 69, 70, 39}, {712, 720, 790}, {0, 0}},
            {{0, 7, 52, 6}, {786, 799, 785}, {0, 0}},
            {{0, 22, 17, 0}, {762, 760, 753}, {0, 0}},
            {{0, 23, 22, 0}, {763, 762, 753}, {0, 0}},
            {{0, 43, 59, 67}, {793, 806, 710}, {0, 0}},
            {{0, 26, 25, 24}, {740, 739, 738}, {0, 0}},
            {{0, 8, 26, 24}, {726, 740, 738}, {0, 0}},
            {{0, 7, 5, 45}, {786, 784, 795}, {0, 0}},
            {{0, 54, 39, 20}, {776, 768, 761}, {0, 0}},
            {{0, 39, 54, 69}, {790, 801, 712}, {0, 0}},
            {{0, 54, 52, 69}, {801, 799, 712}, {0, 0}},
            {{0, 10, 25, 26}, {728, 739, 740}, {0, 0}},
            {{0, 9, 30, 28}, {757, 765, 764}, {0, 0}},
            {{0, 55, 39, 70}, {802, 790, 720}, {0, 0}},
            {{0, 68, 67, 59}, {711, 710, 806}, {0, 0}},
            {{0, 66, 41, 47}, {719, 791, 797}, {0, 0}},
            {{0, 68, 41, 66}, {711, 791, 719}, {0, 0}},
            {{0, 68, 59, 61}, {711, 806, 808}, {0, 0}},
            {{0, 70, 66, 47}, {720, 719, 797}, {0, 0}},
            {{0, 47, 42, 70}, {797, 792, 720}, {0, 0}},
            {{0, 32, 31, 24}, {746, 745, 738}, {0, 0}},
            {{0, 25, 32, 24}, {739, 746, 738}, {0, 0}},
            {{0, 23, 24, 31}, {737, 738, 745}, {0, 0}},
            {{0, 22, 23, 31}, {736, 737, 745}, {0, 0}},
            {{0, 65, 58, 57}, {812, 805, 804}, {0, 0}},
            {{0, 8, 24, 23}, {726, 738, 737}, {0, 0}},
            {{0, 11, 27, 28}, {729, 741, 742}, {0, 0}},
            {{0, 34, 27, 11}, {748, 741, 729}, {0, 0}},
            {{0, 29, 27, 34}, {743, 741, 748}, {0, 0}},
            {{0, 33, 29, 34}, {747, 743, 748}, {0, 0}},
            {{0, 48, 56, 49}, {772, 778, 773}, {0, 0}},
            {{0, 65, 6, 56}, {812, 785, 803}, {0, 0}},
            {{0, 42, 44, 48}, {792, 794, 798}, {0, 0}},
            {{0, 57, 58, 21}, {804, 805, 789}, {0, 0}},
            {{0, 51, 50, 2}, {725, 725, 724}, {0, 0}},
            {{0, 20, 3, 54}, {761, 755, 776}, {0, 0}},
            {{0, 30, 35, 11}, {765, 766, 758}, {0, 0}},
            {{0, 28, 30, 11}, {764, 765, 758}, {0, 0}},
            {{0, 2, 19, 51}, {724, 735, 725}, {0, 0}},
            {{0, 38, 22, 31}, {752, 736, 745}, {0, 0}},
            {{0, 36, 22, 38}, {750, 736, 752}, {0, 0}},
            {{0, 31, 37, 38}, {745, 751, 752}, {0, 0}},
            {{0, 32, 37, 31}, {746, 751, 745}, {0, 0}},
            {{0, 58, 56, 48}, {805, 803, 798}, {0, 0}},
            {{0, 45, 40, 46}, {770, 769, 771}, {0, 0}},
            {{0, 36, 11, 35}, {767, 758, 766}, {0, 0}},
            {{0, 51, 20, 39}, {775, 761, 768}, {0, 0}},
            {{0, 55, 48, 50}, {777, 772, 774}, {0, 0}},
            {{0, 44, 58, 48}, {794, 805, 798}, {0, 0}},
            {{0, 44, 42, 53}, {794, 792, 800}, {0, 0}},
            {{0, 48, 55, 42}, {798, 802, 792}, {0, 0}},
            {{0, 58, 44, 53}, {805, 794, 800}, {0, 0}},
            {{0, 60, 63, 21}, {807, 810, 789}, {0, 0}},
            {{0, 53, 42, 47}, {800, 792, 797}, {0, 0}},
            {{0, 7, 45, 46}, {786, 795, 796}, {0, 0}},
            {{0, 53, 41, 13}, {800, 791, 788}, {0, 0}},
            {{0, 61, 62, 13}, {808, 809, 788}, {0, 0}},
            {{0, 69, 52, 43}, {712, 799, 793}, {0, 0}},
            {{0, 60, 21, 13}, {807, 789, 788}, {0, 0}},
            {{0, 21, 53, 13}, {789, 800, 788}, {0, 0}},
            {{0, 43, 52, 7}, {793, 799, 786}, {0, 0}},
            {{0, 21, 58, 53}, {789, 805, 800}, {0, 0}},
            {{0, 47, 41, 53}, {797, 791, 800}, {0, 0}},
            {{0, 56, 12, 49}, {778, 759, 773}, {0, 0}},
            {{0, 12, 56, 6}, {787, 803, 785}, {0, 0}},
            {{0, 12, 6, 52}, {787, 785, 799}, {0, 0}},
            {{0, 5, 6, 65}, {784, 785, 812}, {0, 0}},
            {{0, 56, 58, 65}, {803, 805, 812}, {0, 0}},
            {{0, 64, 57, 45}, {811, 804, 795}, {0, 0}},
            {{0, 65, 64, 5}, {812, 811, 784}, {0, 0}},
            {{0, 57, 64, 65}, {804, 811, 812}, {0, 0}},
        },
        .prims07 = {
            {{15, 14, 1, 0}, {722, 723, 730, 731}},
            {{15, 0, 17, 16}, {732, 733, 722, 731}},
            {{3, 20, 18, 14}, {730, 734, 725, 725}},
            {{12, 54, 3, 4}, {756, 755, 776, 759}},
            {{60, 62, 61, 63}, {783, 781, 782, 780}},
            {{49, 16, 2, 50}, {725, 724, 732, 725}},
            {{23, 0, 1, 8}, {754, 754, 753, 763}},
            {{18, 9, 1, 14}, {730, 723, 727, 734}},
            {{8, 28, 27, 26}, {740, 741, 742, 726}},
            {{10, 26, 27, 29}, {743, 741, 740, 728}},
            {{28, 8, 1, 9}, {757, 754, 754, 764}},
            {{18, 19, 30, 9}, {727, 744, 735, 734}},
            {{3, 14, 15, 4}, {725, 731, 730, 725}},
            {{29, 33, 25, 10}, {728, 739, 747, 743}},
            {{37, 32, 25, 33}, {747, 739, 746, 751}},
            {{59, 40, 63, 61}, {781, 783, 769, 779}},
            {{22, 36, 35, 17}, {760, 766, 767, 762}},
            {{2, 16, 17, 35}, {749, 733, 732, 724}},
            {{36, 38, 34, 11}, {729, 748, 752, 750}},
            {{37, 33, 34, 38}, {752, 748, 747, 751}},
            {{19, 2, 35, 30}, {744, 749, 724, 735}},
            {{49, 4, 15, 16}, {732, 731, 725, 725}},
            {{20, 51, 19, 18}, {734, 735, 725, 725}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {51, -5533, 7}, 0},
    },
    /* node 21: type 1, parent 10, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 813, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 42},
            .bbox = {
                {-1571, -5968, -1614, 0}, {1414, 1324, 1245, 0}, {-1783, -5968, 1022, 0},
                {-1454, -5968, -1639, 0}, {1190, -5968, 1388, 0}, {-1783, 1324, 1022, 0},
            },
        },
        .vertices = {
            {1415, -451, -433, 0}, {1296, -511, 488, 0}, {1091, 575, -519, 0}, {1070, 482, 472, 0},
            {139, -364, -1242, 0}, {255, -550, 1245, 0}, {-513, -205, -417, 0},
            {-134, -1156, -915, 0}, {-294, -5904, -263, 0}, {1052, -5968, -245, 0},
            {1334, -3458, 18, 0}, {753, -5250, 766, 0}, {787, -4174, -1225, 0},
            {-99, -4190, -1173, 0}, {-380, -3575, 56, 0}, {-62, -5265, 632, 0},
            {1203, -1705, -376, 0}, {559, -1767, -1382, 0}, {559, -1650, 1233, 0},
            {-127, -1319, 737, 0}, {-485, -243, 675, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 21}, {
            {3796, 427, -1479, 0}, {3576, 24, 1997, 0}, {2379, 2368, -2347, 0},
            {2467, 2551, 2046, 0}, {805, 313, -4004, 0}, {-272, -528, 4053, 0},
            {705, -4027, 255, 0}, {-3633, -204, -1881, 0}, {-4089, -175, 171, 0},
            {4070, -457, 4, 0}, {4066, -95, 487, 0}, {2585, -501, 3137, 0}, {3081, -130, -2696, 0},
            {-3029, -2, -2757, 0}, {-3994, -62, 904, 0}, {-2942, -257, 2838, 0},
            {4053, -362, -468, 0}, {899, 7, -3996, 0}, {744, -382, 4010, 0}, {-3630, -819, 1712, 0},
            {-1823, -3589, 758, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 5389), BAG2_COPY_OUT(8, 5384), BAG2_COPY_OUT(15, 5391),
            BAG2_COPY_OUT(11, 5387), BAG2_COPY_OUT(9, 5385), BAG2_COPY_OUT(12, 5388),
        },
        .copy_in = {
            BAG2_COPY_IN(2580, 21), BAG2_COPY_IN(2564, 22), BAG2_COPY_IN(2567, 23),
            BAG2_COPY_IN(2561, 24), BAG2_COPY_IN(2562, 25), BAG2_COPY_IN(2566, 26),
        },
        .prims06 = {
            {{0, 3, 5, 21}, {816, 818, 289}, {0, 0}},
            {{0, 2, 25, 26}, {815, 271, 275}, {0, 0}},
            {{0, 20, 5, 19}, {833, 818, 832}, {0, 0}},
            {{0, 18, 11, 15}, {831, 824, 828}, {0, 0}},
            {{0, 8, 14, 15}, {821, 827, 828}, {0, 0}},
            {{0, 13, 14, 8}, {826, 827, 821}, {0, 0}},
            {{0, 3, 2, 0}, {816, 815, 813}, {0, 0}},
            {{0, 9, 10, 12}, {822, 823, 825}, {0, 0}},
            {{0, 10, 11, 18}, {823, 824, 831}, {0, 0}},
            {{0, 17, 4, 7}, {830, 817, 820}, {0, 0}},
            {{0, 11, 10, 9}, {824, 823, 822}, {0, 0}},
            {{0, 12, 10, 16}, {825, 823, 829}, {0, 0}},
            {{0, 14, 13, 7}, {827, 826, 820}, {0, 0}},
            {{0, 6, 7, 4}, {819, 820, 817}, {0, 0}},
            {{0, 0, 1, 3}, {813, 814, 816}, {0, 0}},
            {{0, 6, 23, 22}, {819, 276, 273}, {0, 0}},
            {{0, 4, 0, 2}, {817, 813, 815}, {0, 0}},
            {{0, 4, 26, 23}, {817, 275, 276}, {0, 0}},
            {{0, 25, 2, 3}, {271, 815, 816}, {0, 0}},
            {{0, 21, 24, 3}, {289, 270, 816}, {0, 0}},
            {{0, 5, 3, 1}, {818, 816, 814}, {0, 0}},
            {{0, 26, 4, 2}, {275, 817, 815}, {0, 0}},
            {{0, 5, 1, 18}, {818, 814, 831}, {0, 0}},
            {{0, 1, 0, 16}, {814, 813, 829}, {0, 0}},
            {{0, 0, 4, 17}, {813, 817, 830}, {0, 0}},
            {{0, 13, 12, 17}, {826, 825, 830}, {0, 0}},
            {{0, 18, 15, 14}, {831, 828, 827}, {0, 0}},
            {{0, 17, 7, 13}, {830, 820, 826}, {0, 0}},
            {{0, 16, 17, 12}, {829, 830, 825}, {0, 0}},
            {{0, 17, 16, 0}, {830, 829, 813}, {0, 0}},
            {{0, 16, 18, 1}, {829, 831, 814}, {0, 0}},
            {{0, 18, 16, 10}, {831, 829, 823}, {0, 0}},
            {{0, 19, 5, 18}, {832, 818, 831}, {0, 0}},
            {{0, 19, 18, 14}, {832, 831, 827}, {0, 0}},
            {{0, 7, 6, 19}, {820, 819, 832}, {0, 0}},
            {{0, 14, 7, 19}, {827, 820, 832}, {0, 0}},
            {{0, 20, 6, 22}, {833, 819, 273}, {0, 0}},
            {{0, 3, 24, 25}, {816, 270, 271}, {0, 0}},
            {{0, 4, 23, 6}, {817, 276, 819}, {0, 0}},
            {{0, 19, 6, 20}, {832, 819, 833}, {0, 0}},
            {{0, 21, 5, 20}, {289, 818, 833}, {0, 0}},
            {{0, 22, 21, 20}, {273, 289, 833}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3468, 747, 887}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 834, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 5, .copy_in_count = 6,
            .prim_count = {[6] = 29, [7] = 2},
            .bbox = {
                {-829, -5447, -1124, 0}, {915, 2248, 931, 0}, {-856, -5447, 772, 0},
                {-605, -5447, -1258, 0}, {790, -5447, 975, 0}, {-856, 2248, 772, 0},
            },
        },
        .vertices = {
            {-320, 549, 592, 0}, {-829, -1640, 731, 0}, {431, -1658, 932, 0}, {308, 476, -877, 0},
            {-353, -5447, 92, 0}, {98, -5444, 672, 0}, {-409, -5444, -684, 0},
            {449, -1799, -1007, 0}, {-668, -1738, -752, 0}, {916, -1742, -42, 0},
            {486, -77, 663, 0}, {-370, 512, -762, 0}, {-285, -63, 556, 0}, {469, -5437, 521, 0},
            {550, -5437, -461, 0}, {380, 550, 713, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 16}, {
            {-2558, -649, 3132, 0}, {-3183, 159, 2574, 0}, {1808, 25, 3675, 0},
            {2264, -100, -3412, 0}, {-3767, -713, 1441, 0}, {-874, -549, 3964, 0},
            {-2876, -550, -2864, 0}, {1162, -50, -3927, 0}, {-3270, 96, -2465, 0},
            {4096, 47, -34, 0}, {1994, 432, 3552, 0}, {-1916, -151, -3617, 0},
            {-2281, 366, 3383, 0}, {3434, -369, 2203, 0}, {3455, -467, -2149, 0},
            {1969, -491, 3558, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 5638), BAG2_COPY_OUT(4, 5636), BAG2_COPY_OUT(5, 5637),
            BAG2_COPY_OUT(13, 5645), BAG2_COPY_OUT(14, 5646),
        },
        .copy_in = {
            BAG2_COPY_IN(5384, 16), BAG2_COPY_IN(5385, 17), BAG2_COPY_IN(5387, 18),
            BAG2_COPY_IN(5388, 19), BAG2_COPY_IN(5389, 20), BAG2_COPY_IN(5391, 21),
        },
        .prims06 = {
            {{0, 16, 11, 20}, {821, 845, 826}, {0, 0}},
            {{0, 1, 12, 10}, {835, 846, 844}, {0, 0}},
            {{0, 1, 16, 12}, {835, 821, 846}, {0, 0}},
            {{0, 3, 7, 9}, {837, 841, 843}, {0, 0}},
            {{0, 8, 11, 16}, {842, 845, 821}, {0, 0}},
            {{0, 11, 3, 19}, {845, 837, 825}, {0, 0}},
            {{0, 17, 10, 15}, {822, 844, 849}, {0, 0}},
            {{0, 1, 4, 6}, {835, 838, 840}, {0, 0}},
            {{0, 19, 3, 17}, {825, 837, 822}, {0, 0}},
            {{0, 6, 14, 7}, {840, 848, 841}, {0, 0}},
            {{0, 9, 14, 13}, {843, 848, 847}, {0, 0}},
            {{0, 7, 3, 11}, {841, 837, 845}, {0, 0}},
            {{0, 0, 12, 16}, {834, 846, 821}, {0, 0}},
            {{0, 10, 17, 9}, {844, 822, 843}, {0, 0}},
            {{0, 10, 2, 1}, {844, 836, 835}, {0, 0}},
            {{0, 13, 2, 9}, {847, 836, 843}, {0, 0}},
            {{0, 9, 17, 3}, {843, 822, 837}, {0, 0}},
            {{0, 14, 9, 7}, {848, 843, 841}, {0, 0}},
            {{0, 6, 8, 1}, {840, 842, 835}, {0, 0}},
            {{0, 7, 8, 6}, {841, 842, 840}, {0, 0}},
            {{0, 11, 8, 7}, {845, 842, 841}, {0, 0}},
            {{0, 16, 1, 8}, {821, 835, 842}, {0, 0}},
            {{0, 19, 20, 11}, {825, 826, 845}, {0, 0}},
            {{0, 15, 18, 17}, {849, 824, 822}, {0, 0}},
            {{0, 16, 21, 0}, {821, 828, 834}, {0, 0}},
            {{0, 5, 4, 1}, {839, 838, 835}, {0, 0}},
            {{0, 9, 2, 10}, {843, 836, 844}, {0, 0}},
            {{0, 2, 13, 5}, {836, 847, 839}, {0, 0}},
            {{0, 5, 1, 2}, {839, 835, 836}, {0, 0}},
        },
        .prims07 = {
            {{0, 21, 18, 15}, {849, 824, 828, 834}},
            {{0, 15, 10, 12}, {846, 844, 849, 834}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {311, -6423, -100}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child -1, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 850, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 35, [7] = 7},
            .bbox = {
                {-1261, -5475, -2603, 0}, {1090, 95, 1415, 0}, {-1322, -5475, -2543, 0},
                {869, -5475, -2869, 0}, {-710, -5475, 1584, 0}, {-1322, 95, -2543, 0},
            },
        },
        .vertices = {
            {-131, -3108, 1322, 0}, {431, -3100, 1416, 0}, {-1262, -3780, -2497, 0},
            {-620, -4489, 1041, 0}, {-1250, -3662, -2057, 0}, {-288, -4744, 728, 0},
            {-156, -5476, -1170, 0}, {-477, -5208, -1059, 0}, {-1216, -2030, -2423, 0},
            {-692, -2709, -1920, 0}, {-599, -2038, -2562, 0}, {-1110, -2615, -1836, 0},
            {-1078, -1270, -1966, 0}, {-922, -3773, -2603, 0}, {1091, -3095, -1377, 0},
            {242, -3100, -1232, 0}, {-811, -3660, -2071, 0}, {-84, -1259, -1845, 0},
            {-490, -1883, -1411, 0}, {242, -2062, -1583, 0}, {52, -2066, 1267, 0},
            {-978, -1315, -321, 0}, {568, -2058, 1361, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 23}, {
            {-3617, 882, 1708, 0}, {2398, -1392, 3015, 0}, {-3312, -1704, -1703, 0},
            {-1995, -1830, 3074, 0}, {-1883, -2348, 2778, 0}, {1274, -3152, 2284, 0},
            {2156, -3483, -38, 0}, {-3792, -220, -1532, 0}, {-2930, 795, -2750, 0},
            {2954, -2149, 1854, 0}, {1916, 529, -3581, 0}, {-1297, -1524, 3574, 0},
            {-2168, 2466, -2449, 0}, {2623, -1903, -2505, 0}, {3327, -450, -2347, 0},
            {-3073, -567, -2649, 0}, {1813, -2163, 2968, 0}, {1748, 1987, -3126, 0},
            {-1332, -3501, 1658, 0}, {2167, -997, -3330, 0}, {-3310, -260, 2399, 0},
            {-3798, -514, 1446, 0}, {2114, 859, 3401, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5636, 23), BAG2_COPY_IN(5637, 24), BAG2_COPY_IN(5638, 25),
            BAG2_COPY_IN(5645, 26), BAG2_COPY_IN(5646, 27),
        },
        .prims06 = {
            {{0, 27, 25, 17}, {848, 840, 867}, {0, 0}},
            {{0, 11, 21, 18}, {861, 871, 868}, {0, 0}},
            {{0, 3, 0, 1}, {853, 850, 851}, {0, 0}},
            {{0, 25, 12, 17}, {840, 862, 867}, {0, 0}},
            {{0, 12, 8, 10}, {862, 858, 860}, {0, 0}},
            {{0, 24, 26, 22}, {839, 847, 872}, {0, 0}},
            {{0, 15, 14, 19}, {865, 864, 869}, {0, 0}},
            {{0, 9, 10, 13}, {859, 860, 863}, {0, 0}},
            {{0, 18, 19, 9}, {868, 869, 859}, {0, 0}},
            {{0, 10, 17, 12}, {860, 867, 862}, {0, 0}},
            {{0, 19, 17, 10}, {869, 867, 860}, {0, 0}},
            {{0, 12, 25, 21}, {862, 840, 871}, {0, 0}},
            {{0, 14, 6, 1}, {864, 856, 851}, {0, 0}},
            {{0, 20, 21, 23}, {870, 871, 838}, {0, 0}},
            {{0, 7, 15, 0}, {857, 865, 850}, {0, 0}},
            {{0, 6, 5, 1}, {856, 855, 851}, {0, 0}},
            {{0, 18, 21, 20}, {868, 871, 870}, {0, 0}},
            {{0, 15, 18, 20}, {865, 868, 870}, {0, 0}},
            {{0, 25, 23, 21}, {840, 838, 871}, {0, 0}},
            {{0, 23, 24, 20}, {838, 839, 870}, {0, 0}},
            {{0, 18, 9, 11}, {868, 859, 861}, {0, 0}},
            {{0, 16, 4, 11}, {866, 854, 861}, {0, 0}},
            {{0, 13, 16, 9}, {863, 866, 859}, {0, 0}},
            {{0, 8, 2, 13}, {858, 852, 863}, {0, 0}},
            {{0, 1, 5, 3}, {851, 855, 853}, {0, 0}},
            {{0, 0, 3, 7}, {850, 853, 857}, {0, 0}},
            {{0, 27, 17, 19}, {848, 867, 869}, {0, 0}},
            {{0, 1, 22, 14}, {851, 872, 864}, {0, 0}},
            {{0, 13, 10, 8}, {863, 860, 858}, {0, 0}},
            {{0, 10, 9, 19}, {860, 859, 869}, {0, 0}},
            {{0, 27, 19, 14}, {848, 869, 864}, {0, 0}},
            {{0, 20, 0, 15}, {870, 850, 865}, {0, 0}},
            {{0, 22, 20, 24}, {872, 870, 839}, {0, 0}},
            {{0, 11, 9, 16}, {861, 859, 866}, {0, 0}},
            {{0, 19, 18, 15}, {869, 868, 865}, {0, 0}},
        },
        .prims07 = {
            {{8, 12, 21, 11}, {861, 871, 862, 858}},
            {{26, 27, 14, 22}, {872, 864, 848, 847}},
            {{5, 6, 7, 3}, {853, 857, 856, 855}},
            {{4, 2, 8, 11}, {861, 858, 852, 854}},
            {{2, 4, 16, 13}, {863, 866, 854, 852}},
            {{7, 6, 14, 15}, {865, 864, 856, 857}},
            {{20, 22, 1, 0}, {850, 851, 872, 870}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {68, -5532, 77}, 0},
    },
    /* node 24: type 1, parent -1, next sibling -1, first child 25, next root 28 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 873, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 29, [7] = 26},
            .bbox = {
                {-1738, -3768, -1372, 0}, {1194, 74, 1795, 0}, {-1942, -3768, -1136, 0},
                {1022, -3768, -1501, 0}, {-1571, -3768, 1870, 0}, {-1942, 74, -1136, 0},
            },
        },
        .vertices = {
            {-846, -2505, 1319, 0}, {416, -121, -439, 0}, {470, -121, 545, 0},
            {1194, -2736, -104, 0}, {906, -2553, -1223, 0}, {315, -2331, -1372, 0},
            {276, -3436, -104, 0}, {220, -2849, -1252, 0}, {-29, -2265, -1372, 0},
            {129, -3768, 1038, 0}, {-1032, -3505, -88, 0}, {-722, -2919, -1119, 0},
            {-447, -2366, -1254, 0}, {-982, -3744, 940, 0}, {-277, -1278, -1188, 0},
            {61, -2547, 1206, 0}, {978, -2553, 1074, 0}, {-1170, -1469, 610, 0},
            {-984, -2081, 1796, 0}, {-1495, -1180, 1579, 0}, {-408, -140, -50, 0},
            {-1552, -2317, 975, 0}, {-1422, -3590, 1293, 0}, {-1654, -3481, 1204, 0},
            {-1612, -3161, 878, 0}, {-157, -853, 1696, 0}, {-1121, -3255, 1098, 0},
            {-313, -2097, 1426, 0}, {7, -140, -579, 0}, {-22, -1779, 46, 0}, {-1739, -2519, 58, 0},
            {-1190, -2226, -1025, 0}, {-807, -1819, -1147, 0}, {-1531, -2972, 832, 0},
            {-1149, -2704, 912, 0}, {-1486, -2091, 33, 0}, {-451, -138, 737, 0},
            {-170, -3034, 1127, 0}, {-784, -3118, 1029, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 39}, {
            {3301, -2312, 731, 0}, {2855, 911, -2792, 0}, {3422, 1370, 1787, 0},
            {3754, -1620, -252, 0}, {2357, -70, -3349, 0}, {-3230, 191, -2512, 0},
            {1231, -3680, -1312, 0}, {528, -2486, -3212, 0}, {-1581, 2479, -2852, 0},
            {1677, -3067, 2135, 0}, {-1759, -3361, -1544, 0}, {-1378, -1868, -3375, 0},
            {701, 3050, -2643, 0}, {-1814, -2679, 2512, 0}, {-1796, 989, -3546, 0},
            {-3524, -630, 1990, 0}, {2451, -629, 3221, 0}, {-2523, -1121, -3025, 0},
            {903, -1216, 3806, 0}, {-3498, 1695, 1292, 0}, {-3701, 684, -1617, 0},
            {-1841, -341, -3643, 0}, {997, -3072, 2519, 0}, {-3737, -1614, 456, 0},
            {-822, -1330, -3786, 0}, {940, 1267, 3780, 0}, {2568, -2149, -2359, 0},
            {646, -4015, 486, 0}, {-1091, 1036, -3810, 0}, {-3413, -1965, -1126, 0},
            {-4070, 75, -453, 0}, {-2977, 77, -2812, 0}, {1212, 3905, -237, 0},
            {-3150, -104, 2616, 0}, {181, 2669, 3101, 0}, {-1853, 3438, 1235, 0},
            {-1965, 2586, 2496, 0}, {-1088, 2089, 3351, 0}, {1051, 2203, 3290, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4877, 39), BAG2_COPY_IN(4878, 40), BAG2_COPY_IN(4868, 41),
            BAG2_COPY_IN(4869, 42), BAG2_COPY_IN(4870, 43),
        },
        .prims06 = {
            {{0, 27, 25, 16}, {900, 898, 889}, {0, 0}},
            {{0, 18, 27, 0}, {891, 900, 873}, {0, 0}},
            {{0, 27, 29, 17}, {900, 902, 890}, {0, 0}},
            {{0, 3, 6, 9}, {876, 879, 882}, {0, 0}},
            {{0, 1, 28, 14}, {874, 901, 887}, {0, 0}},
            {{0, 21, 0, 27}, {894, 873, 900}, {0, 0}},
            {{0, 29, 20, 17}, {902, 893, 890}, {0, 0}},
            {{0, 14, 5, 4}, {887, 878, 877}, {0, 0}},
            {{0, 27, 18, 25}, {900, 891, 898}, {0, 0}},
            {{0, 20, 36, 19}, {893, 909, 892}, {0, 0}},
            {{0, 29, 5, 14}, {902, 878, 887}, {0, 0}},
            {{0, 9, 16, 3}, {882, 889, 876}, {0, 0}},
            {{0, 19, 17, 20}, {892, 890, 893}, {0, 0}},
            {{0, 16, 15, 27}, {889, 888, 900}, {0, 0}},
            {{0, 38, 34, 32}, {911, 907, 905}, {0, 0}},
            {{0, 34, 35, 32}, {907, 908, 905}, {0, 0}},
            {{0, 19, 36, 25}, {892, 909, 898}, {0, 0}},
            {{0, 25, 2, 16}, {898, 875, 889}, {0, 0}},
            {{0, 17, 21, 27}, {890, 894, 900}, {0, 0}},
            {{0, 5, 29, 15}, {878, 902, 888}, {0, 0}},
            {{0, 25, 36, 2}, {898, 909, 875}, {0, 0}},
            {{0, 14, 28, 20}, {887, 901, 893}, {0, 0}},
            {{0, 27, 15, 29}, {900, 888, 902}, {0, 0}},
            {{0, 20, 29, 14}, {893, 902, 887}, {0, 0}},
            {{0, 17, 19, 21}, {890, 892, 894}, {0, 0}},
            {{0, 32, 12, 38}, {905, 885, 911}, {0, 0}},
            {{0, 25, 18, 19}, {898, 891, 892}, {0, 0}},
            {{0, 3, 16, 2}, {876, 889, 875}, {0, 0}},
            {{0, 4, 1, 14}, {877, 874, 887}, {0, 0}},
        },
        .prims07 = {
            {{8, 5, 15, 37}, {910, 888, 878, 881}},
            {{26, 0, 21, 24}, {897, 894, 873, 899}},
            {{26, 22, 18, 0}, {873, 891, 895, 899}},
            {{22, 23, 19, 18}, {891, 892, 896, 895}},
            {{23, 22, 26, 24}, {897, 899, 895, 896}},
            {{1, 4, 3, 2}, {875, 876, 877, 874}},
            {{5, 8, 7, 4}, {877, 880, 881, 878}},
            {{4, 7, 6, 3}, {876, 879, 880, 877}},
            {{11, 31, 30, 10}, {883, 903, 904, 884}},
            {{32, 31, 11, 12}, {885, 884, 904, 905}},
            {{34, 38, 13, 33}, {906, 886, 911, 907}},
            {{33, 13, 10, 30}, {903, 883, 886, 906}},
            {{24, 21, 19, 23}, {896, 892, 894, 897}},
            {{37, 15, 16, 9}, {882, 889, 888, 910}},
            {{30, 35, 34, 33}, {906, 907, 908, 903}},
            {{12, 8, 37, 38}, {911, 910, 881, 885}},
            {{31, 32, 35, 30}, {903, 908, 905, 904}},
            {{38, 37, 9, 13}, {886, 882, 910, 911}},
            {{13, 9, 6, 10}, {883, 879, 882, 886}},
            {{11, 10, 6, 7}, {880, 879, 883, 884}},
            {{12, 11, 7, 8}, {881, 880, 884, 885}},
            {{2, 40, 39, 1}, {874, 719, 720, 875}},
            {{39, 42, 28, 1}, {874, 901, 711, 719}},
            {{20, 28, 42, 41}, {710, 711, 901, 893}},
            {{41, 43, 36, 20}, {893, 909, 712, 710}},
            {{2, 36, 43, 40}, {720, 712, 909, 875}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3848, 23833, 733}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 912, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 29, [7] = 26},
            .bbox = {
                {-1738, -3763, -1795, 0}, {1194, 79, 1372, 0}, {-1942, -3763, 1136, 0},
                {-1571, -3763, -1870, 0}, {1022, -3763, 1501, 0}, {-1942, 79, 1136, 0},
            },
        },
        .vertices = {
            {-846, -2499, -1319, 0}, {416, -116, 439, 0}, {470, -116, -545, 0},
            {1194, -2731, 104, 0}, {906, -2548, 1223, 0}, {315, -2326, 1372, 0},
            {276, -3430, 104, 0}, {220, -2844, 1252, 0}, {-29, -2260, 1372, 0},
            {129, -3763, -1038, 0}, {-1032, -3499, 88, 0}, {-722, -2914, 1119, 0},
            {-447, -2361, 1254, 0}, {-982, -3739, -940, 0}, {-277, -1273, 1188, 0},
            {61, -2542, -1206, 0}, {978, -2548, -1074, 0}, {-1170, -1464, -610, 0},
            {-984, -2076, -1796, 0}, {-1495, -1175, -1579, 0}, {-408, -135, 50, 0},
            {-1552, -2311, -975, 0}, {-1422, -3584, -1293, 0}, {-1654, -3476, -1204, 0},
            {-1612, -3155, -878, 0}, {-157, -847, -1696, 0}, {-1121, -3250, -1098, 0},
            {-313, -2092, -1426, 0}, {7, -134, 579, 0}, {-22, -1774, -46, 0},
            {-1739, -2514, -58, 0}, {-1190, -2220, 1025, 0}, {-807, -1814, 1147, 0},
            {-1531, -2967, -832, 0}, {-1149, -2699, -912, 0}, {-1486, -2086, -33, 0},
            {-451, -133, -737, 0}, {-170, -3029, -1127, 0}, {-784, -3113, -1029, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 39}, {
            {3301, -2312, -731, 0}, {2855, 911, 2792, 0}, {3422, 1370, -1787, 0},
            {3754, -1620, 252, 0}, {2357, -70, 3349, 0}, {-3230, 191, 2512, 0},
            {1231, -3680, 1312, 0}, {528, -2486, 3212, 0}, {-1581, 2479, 2852, 0},
            {1677, -3067, -2135, 0}, {-1759, -3361, 1544, 0}, {-1378, -1868, 3375, 0},
            {701, 3050, 2643, 0}, {-1814, -2679, -2512, 0}, {-1796, 989, 3546, 0},
            {-3524, -630, -1990, 0}, {2451, -629, -3221, 0}, {-2523, -1121, 3025, 0},
            {903, -1216, -3806, 0}, {-3498, 1695, -1292, 0}, {-3701, 684, 1617, 0},
            {-1841, -341, 3643, 0}, {997, -3072, -2519, 0}, {-3737, -1614, -456, 0},
            {-822, -1330, 3786, 0}, {940, 1267, -3780, 0}, {2568, -2149, 2359, 0},
            {646, -4015, -486, 0}, {-1091, 1036, 3810, 0}, {-3413, -1965, 1126, 0},
            {-4070, 75, 453, 0}, {-2977, 77, 2812, 0}, {1212, 3905, 237, 0},
            {-3150, -104, -2616, 0}, {181, 2669, -3101, 0}, {-1853, 3438, -1235, 0},
            {-1965, 2586, -2496, 0}, {-1088, 2089, -3351, 0}, {1051, 2203, -3290, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5645, 39), BAG2_COPY_IN(5646, 40), BAG2_COPY_IN(5636, 41),
            BAG2_COPY_IN(5637, 42), BAG2_COPY_IN(5638, 43),
        },
        .prims06 = {
            {{0, 16, 25, 27}, {928, 937, 939}, {0, 0}},
            {{0, 0, 27, 18}, {912, 939, 930}, {0, 0}},
            {{0, 17, 29, 27}, {929, 941, 939}, {0, 0}},
            {{0, 9, 6, 3}, {921, 918, 915}, {0, 0}},
            {{0, 14, 28, 1}, {926, 940, 913}, {0, 0}},
            {{0, 27, 24, 21}, {939, 936, 933}, {0, 0}},
            {{0, 17, 20, 29}, {929, 932, 941}, {0, 0}},
            {{0, 4, 5, 14}, {916, 917, 926}, {0, 0}},
            {{0, 25, 18, 27}, {937, 930, 939}, {0, 0}},
            {{0, 19, 36, 20}, {931, 948, 932}, {0, 0}},
            {{0, 14, 5, 29}, {926, 917, 941}, {0, 0}},
            {{0, 3, 16, 9}, {915, 928, 921}, {0, 0}},
            {{0, 20, 17, 19}, {932, 929, 931}, {0, 0}},
            {{0, 27, 15, 16}, {939, 927, 928}, {0, 0}},
            {{0, 32, 34, 38}, {944, 946, 950}, {0, 0}},
            {{0, 32, 35, 34}, {944, 947, 946}, {0, 0}},
            {{0, 25, 36, 19}, {937, 948, 931}, {0, 0}},
            {{0, 16, 2, 25}, {928, 914, 937}, {0, 0}},
            {{0, 27, 21, 17}, {939, 933, 929}, {0, 0}},
            {{0, 15, 29, 5}, {927, 941, 917}, {0, 0}},
            {{0, 2, 36, 25}, {914, 948, 937}, {0, 0}},
            {{0, 20, 28, 14}, {932, 940, 926}, {0, 0}},
            {{0, 29, 15, 27}, {941, 927, 939}, {0, 0}},
            {{0, 14, 29, 20}, {926, 941, 932}, {0, 0}},
            {{0, 21, 19, 17}, {933, 931, 929}, {0, 0}},
            {{0, 38, 12, 32}, {950, 924, 944}, {0, 0}},
            {{0, 19, 18, 25}, {931, 930, 937}, {0, 0}},
            {{0, 2, 16, 3}, {914, 928, 915}, {0, 0}},
            {{0, 14, 1, 4}, {926, 913, 916}, {0, 0}},
        },
        .prims07 = {
            {{8, 37, 15, 5}, {917, 927, 949, 920}},
            {{0, 26, 24, 27}, {939, 936, 938, 912}},
            {{26, 0, 18, 22}, {934, 930, 912, 938}},
            {{22, 18, 19, 23}, {935, 931, 930, 934}},
            {{23, 24, 26, 22}, {934, 938, 936, 935}},
            {{1, 2, 3, 4}, {916, 915, 914, 913}},
            {{5, 4, 7, 8}, {920, 919, 916, 917}},
            {{4, 3, 6, 7}, {919, 918, 915, 916}},
            {{11, 10, 30, 31}, {943, 942, 922, 923}},
            {{32, 12, 11, 31}, {943, 923, 924, 944}},
            {{34, 33, 13, 38}, {950, 925, 945, 946}},
            {{33, 30, 10, 13}, {925, 922, 942, 945}},
            {{24, 23, 19, 21}, {933, 931, 935, 936}},
            {{37, 9, 16, 15}, {927, 928, 921, 949}},
            {{30, 33, 34, 35}, {947, 946, 945, 942}},
            {{12, 38, 37, 8}, {920, 949, 950, 924}},
            {{31, 30, 35, 32}, {944, 947, 942, 943}},
            {{38, 13, 9, 37}, {949, 921, 925, 950}},
            {{13, 10, 6, 9}, {921, 918, 922, 925}},
            {{11, 7, 6, 10}, {922, 918, 919, 923}},
            {{12, 8, 7, 11}, {923, 919, 920, 924}},
            {{2, 1, 39, 40}, {848, 847, 913, 914}},
            {{39, 1, 28, 42}, {839, 940, 913, 847}},
            {{20, 41, 42, 28}, {940, 839, 838, 932}},
            {{41, 20, 36, 43}, {840, 948, 932, 838}},
            {{2, 40, 43, 36}, {948, 840, 848, 914}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7696, -5, 0}, 0},
    },
    /* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 43, .normal_base = 951, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 31, [7] = 29},
            .bbox = {
                {-1880, -5406, -1498, 0}, {1239, 60, 1702, 0}, {-1885, -5406, 1636, 0},
                {-1807, -5406, -1549, 0}, {1225, -5406, 1713, 0}, {-1885, 60, 1636, 0},
            },
        },
        .vertices = {
            {-1481, -3320, 1647, 0}, {381, -145, -458, 0}, {482, -145, 525, 0},
            {788, -2296, -1408, 0}, {284, -2084, -1498, 0}, {219, -3265, -1421, 0},
            {-193, -2782, -1486, 0}, {356, -2585, 721, 0}, {-173, -3437, 708, 0},
            {-804, -3339, -1009, 0}, {-466, -2675, -1282, 0}, {-1544, -2800, 677, 0},
            {-1067, -2547, 850, 0}, {-469, -1348, -1295, 0}, {284, -2559, 1238, 0},
            {917, -2564, 1242, 0}, {-972, -1530, 393, 0}, {-417, -163, -26, 0},
            {-1155, -1876, 611, 0}, {-1218, -916, 1145, 0}, {589, -3459, 818, 0},
            {457, -4030, 1405, 0}, {997, -4138, 1493, 0}, {-401, -1792, 841, 0},
            {25, -163, -612, 0}, {-16, -1826, -145, 0}, {-1236, -2523, -891, 0},
            {-777, -2305, -1007, 0}, {-1108, -3620, 651, 0}, {-684, -3230, 804, 0},
            {1020, -2648, 538, 0}, {28, -4107, 535, 0}, {-355, -1082, 1341, 0},
            {-491, -161, 763, 0}, {534, -4057, 935, 0}, {1108, -4189, 824, 0},
            {-1881, -3152, 1460, 0}, {-1703, -3120, 1150, 0}, {-1394, -3254, 1340, 0},
            {746, -5174, 1614, 0}, {1136, -5356, 1702, 0}, {817, -5201, 1232, 0},
            {1240, -5407, 1121, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 43}, {
            {2065, -2785, 2181, 0}, {2876, 969, -2751, 0}, {3511, 1076, 1815, 0},
            {3345, 328, -2341, 0}, {-3246, -585, -2429, 0}, {1343, -2590, -2875, 0},
            {-1552, 2772, -2586, 0}, {-3934, -854, 754, 0}, {-829, 1578, 3688, 0},
            {-2125, -2493, -2459, 0}, {48, 2107, -3512, 0}, {-3612, 664, 1814, 0},
            {394, 2872, 2893, 0}, {-2622, 629, -3083, 0}, {-2889, -1387, 2551, 0},
            {2473, 723, 3184, 0}, {-2567, -1349, -2893, 0}, {-3703, 800, -1559, 0},
            {-1687, -1059, -3579, 0}, {-3580, 1956, 365, 0}, {-1233, -2920, -2594, 0},
            {-3758, -197, 1618, 0}, {1851, 684, 3589, 0}, {518, -3992, -755, 0},
            {-931, 1248, -3789, 0}, {-3201, -2444, -749, 0}, {-2983, 910, -2656, 0},
            {41, 3864, -1357, 0}, {-2232, -2668, 2162, 0}, {1609, 1359, 3513, 0},
            {3949, -212, -1067, 0}, {187, -3789, 1546, 0}, {297, 610, 4039, 0},
            {-1717, 2137, 3044, 0}, {-3016, -822, -2646, 0}, {2732, -474, -3014, 0},
            {-3752, -1642, 20, 0}, {-1587, -2355, -2952, 0}, {1546, -3406, -1669, 0},
            {-3131, -2154, 1527, 0}, {1665, -1136, 3566, 0}, {-2792, -2417, -1772, 0},
            {263, -3287, -2430, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4877, 43), BAG2_COPY_IN(4878, 44), BAG2_COPY_IN(4868, 45),
            BAG2_COPY_IN(4869, 46), BAG2_COPY_IN(4870, 47),
        },
        .prims06 = {
            {{0, 23, 38, 0}, {974, 989, 951}, {0, 0}},
            {{0, 0, 32, 23}, {951, 983, 974}, {0, 0}},
            {{0, 1, 24, 13}, {952, 975, 964}, {0, 0}},
            {{0, 23, 25, 16}, {974, 976, 967}, {0, 0}},
            {{0, 16, 18, 23}, {967, 969, 974}, {0, 0}},
            {{0, 19, 33, 32}, {970, 984, 983}, {0, 0}},
            {{0, 19, 16, 17}, {970, 967, 968}, {0, 0}},
            {{0, 25, 17, 16}, {976, 968, 967}, {0, 0}},
            {{0, 2, 1, 3}, {953, 952, 954}, {0, 0}},
            {{0, 9, 28, 31}, {960, 979, 982}, {0, 0}},
            {{0, 10, 27, 26}, {961, 978, 977}, {0, 0}},
            {{0, 25, 4, 13}, {976, 955, 964}, {0, 0}},
            {{0, 5, 31, 20}, {956, 982, 971}, {0, 0}},
            {{0, 17, 33, 19}, {968, 984, 970}, {0, 0}},
            {{0, 15, 14, 32}, {966, 965, 983}, {0, 0}},
            {{0, 26, 9, 10}, {977, 960, 961}, {0, 0}},
            {{0, 14, 23, 32}, {965, 974, 983}, {0, 0}},
            {{0, 32, 2, 15}, {983, 953, 966}, {0, 0}},
            {{0, 4, 25, 7}, {955, 976, 958}, {0, 0}},
            {{0, 32, 33, 2}, {983, 984, 953}, {0, 0}},
            {{0, 13, 24, 17}, {964, 975, 968}, {0, 0}},
            {{0, 19, 18, 16}, {970, 969, 967}, {0, 0}},
            {{0, 23, 14, 25}, {974, 965, 976}, {0, 0}},
            {{0, 14, 15, 22}, {965, 966, 973}, {0, 0}},
            {{0, 7, 25, 14}, {958, 976, 965}, {0, 0}},
            {{0, 17, 25, 13}, {968, 976, 964}, {0, 0}},
            {{0, 31, 5, 9}, {982, 956, 960}, {0, 0}},
            {{0, 22, 21, 14}, {973, 972, 965}, {0, 0}},
            {{0, 21, 34, 20}, {972, 985, 971}, {0, 0}},
            {{0, 30, 15, 2}, {981, 966, 953}, {0, 0}},
            {{0, 3, 30, 2}, {954, 981, 953}, {0, 0}},
        },
        .prims07 = {
            {{37, 38, 23, 18}, {969, 974, 989, 988}},
            {{36, 19, 32, 0}, {951, 983, 970, 987}},
            {{37, 18, 19, 36}, {987, 970, 969, 988}},
            {{4, 3, 1, 13}, {964, 952, 954, 955}},
            {{4, 6, 5, 3}, {954, 956, 957, 955}},
            {{38, 37, 36, 0}, {951, 987, 988, 989}},
            {{27, 10, 29, 12}, {963, 980, 961, 978}},
            {{11, 28, 9, 26}, {977, 960, 979, 962}},
            {{30, 3, 5, 20}, {971, 956, 954, 981}},
            {{7, 14, 21, 20}, {971, 972, 965, 958}},
            {{12, 29, 28, 11}, {962, 979, 980, 963}},
            {{6, 10, 9, 5}, {956, 960, 961, 957}},
            {{6, 4, 7, 8}, {959, 958, 955, 957}},
            {{10, 6, 8, 29}, {980, 959, 957, 961}},
            {{26, 27, 12, 11}, {962, 963, 978, 977}},
            {{8, 7, 20, 31}, {982, 971, 958, 959}},
            {{20, 34, 35, 30}, {981, 986, 985, 971}},
            {{41, 39, 40, 42}, {993, 991, 990, 992}},
            {{8, 31, 28, 29}, {980, 979, 982, 959}},
            {{35, 22, 15, 30}, {981, 966, 973, 986}},
            {{39, 41, 34, 21}, {972, 985, 992, 990}},
            {{41, 42, 35, 34}, {985, 986, 993, 992}},
            {{39, 21, 22, 40}, {991, 973, 972, 990}},
            {{40, 22, 35, 42}, {993, 986, 973, 991}},
            {{44, 43, 1, 2}, {953, 952, 719, 720}},
            {{1, 43, 46, 24}, {975, 711, 719, 952}},
            {{17, 24, 46, 45}, {710, 711, 975, 968}},
            {{45, 47, 33, 17}, {968, 984, 712, 710}},
            {{44, 2, 33, 47}, {712, 984, 953, 720}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7696, 20, 0}, 0},
    },
    /* node 27: type 1, parent 26, next sibling -1, first child -1, next root -1 */
    .node27 = {
        .header = {
            .type = 1,
            .vertex_count = 43, .normal_base = 994, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 31, [7] = 29},
            .bbox = {
                {-1880, -5342, -1702, 0}, {1239, 124, 1498, 0}, {-1885, -5342, -1636, 0},
                {1224, -5342, -1713, 0}, {-1807, -5342, 1549, 0}, {-1885, 124, -1636, 0},
            },
        },
        .vertices = {
            {-1481, -3256, -1647, 0}, {381, -80, 458, 0}, {482, -80, -525, 0},
            {788, -2231, 1408, 0}, {284, -2019, 1498, 0}, {219, -3200, 1421, 0},
            {-193, -2718, 1486, 0}, {356, -2521, -721, 0}, {-173, -3373, -708, 0},
            {-804, -3274, 1009, 0}, {-466, -2611, 1282, 0}, {-1544, -2735, -677, 0},
            {-1067, -2483, -850, 0}, {-469, -1283, 1295, 0}, {284, -2494, -1238, 0},
            {917, -2500, -1242, 0}, {-972, -1465, -393, 0}, {-417, -99, 26, 0},
            {-1155, -1811, -611, 0}, {-1218, -852, -1145, 0}, {589, -3394, -818, 0},
            {457, -3966, -1405, 0}, {997, -4074, -1493, 0}, {-401, -1727, -841, 0},
            {24, -98, 612, 0}, {-16, -1761, 145, 0}, {-1236, -2458, 891, 0}, {-777, -2241, 1007, 0},
            {-1108, -3556, -651, 0}, {-684, -3166, -804, 0}, {1020, -2583, -538, 0},
            {28, -4043, -535, 0}, {-355, -1018, -1341, 0}, {-491, -97, -763, 0},
            {534, -3992, -935, 0}, {1108, -4124, -824, 0}, {-1881, -3088, -1460, 0},
            {-1703, -3055, -1150, 0}, {-1394, -3190, -1340, 0}, {746, -5110, -1614, 0},
            {1136, -5292, -1702, 0}, {817, -5136, -1232, 0}, {1240, -5343, -1121, 0},
        },
        .group0 = { {{255, 140, 178, 0}, 43}, {
            {2065, -2785, -2181, 0}, {2876, 969, 2751, 0}, {3511, 1076, -1815, 0},
            {3345, 328, 2341, 0}, {-3246, -585, 2429, 0}, {1343, -2590, 2875, 0},
            {-1552, 2772, 2586, 0}, {-3934, -854, -754, 0}, {-829, 1578, -3688, 0},
            {-2125, -2493, 2459, 0}, {48, 2107, 3512, 0}, {-3612, 663, -1814, 0},
            {394, 2872, -2893, 0}, {-2622, 629, 3083, 0}, {-2889, -1387, -2551, 0},
            {2473, 723, -3184, 0}, {-2567, -1349, 2893, 0}, {-3703, 800, 1559, 0},
            {-1687, -1059, 3579, 0}, {-3580, 1956, -365, 0}, {-1233, -2920, 2594, 0},
            {-3758, -197, -1618, 0}, {1851, 684, -3589, 0}, {518, -3992, 755, 0},
            {-931, 1248, 3789, 0}, {-3201, -2444, 749, 0}, {-2983, 910, 2656, 0},
            {41, 3865, 1357, 0}, {-2232, -2668, -2162, 0}, {1609, 1359, -3513, 0},
            {3949, -212, 1067, 0}, {187, -3789, -1546, 0}, {297, 610, -4039, 0},
            {-1717, 2137, -3044, 0}, {-3016, -822, 2646, 0}, {2732, -474, 3014, 0},
            {-3752, -1642, -20, 0}, {-1587, -2355, 2952, 0}, {1546, -3406, 1669, 0},
            {-3131, -2154, -1527, 0}, {1665, -1136, -3566, 0}, {-2792, -2417, 1772, 0},
            {263, -3287, 2430, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5645, 43), BAG2_COPY_IN(5646, 44), BAG2_COPY_IN(5636, 45),
            BAG2_COPY_IN(5637, 46), BAG2_COPY_IN(5638, 47),
        },
        .prims06 = {
            {{0, 0, 38, 23}, {994, 1032, 1017}, {0, 0}},
            {{0, 23, 32, 0}, {1017, 1026, 994}, {0, 0}},
            {{0, 13, 24, 1}, {1007, 1018, 995}, {0, 0}},
            {{0, 16, 25, 23}, {1010, 1019, 1017}, {0, 0}},
            {{0, 23, 18, 16}, {1017, 1012, 1010}, {0, 0}},
            {{0, 32, 33, 19}, {1026, 1027, 1013}, {0, 0}},
            {{0, 17, 16, 19}, {1011, 1010, 1013}, {0, 0}},
            {{0, 16, 17, 25}, {1010, 1011, 1019}, {0, 0}},
            {{0, 3, 1, 2}, {997, 995, 996}, {0, 0}},
            {{0, 31, 28, 9}, {1025, 1022, 1003}, {0, 0}},
            {{0, 26, 27, 10}, {1020, 1021, 1004}, {0, 0}},
            {{0, 13, 4, 25}, {1007, 998, 1019}, {0, 0}},
            {{0, 20, 31, 5}, {1014, 1025, 999}, {0, 0}},
            {{0, 19, 33, 17}, {1013, 1027, 1011}, {0, 0}},
            {{0, 32, 14, 15}, {1026, 1008, 1009}, {0, 0}},
            {{0, 10, 9, 26}, {1004, 1003, 1020}, {0, 0}},
            {{0, 32, 23, 14}, {1026, 1017, 1008}, {0, 0}},
            {{0, 15, 2, 32}, {1009, 996, 1026}, {0, 0}},
            {{0, 7, 25, 4}, {1001, 1019, 998}, {0, 0}},
            {{0, 2, 33, 32}, {996, 1027, 1026}, {0, 0}},
            {{0, 17, 24, 13}, {1011, 1018, 1007}, {0, 0}},
            {{0, 16, 18, 19}, {1010, 1012, 1013}, {0, 0}},
            {{0, 25, 14, 23}, {1019, 1008, 1017}, {0, 0}},
            {{0, 22, 15, 14}, {1016, 1009, 1008}, {0, 0}},
            {{0, 14, 25, 7}, {1008, 1019, 1001}, {0, 0}},
            {{0, 13, 25, 17}, {1007, 1019, 1011}, {0, 0}},
            {{0, 9, 5, 31}, {1003, 999, 1025}, {0, 0}},
            {{0, 14, 21, 22}, {1008, 1015, 1016}, {0, 0}},
            {{0, 20, 34, 21}, {1014, 1028, 1015}, {0, 0}},
            {{0, 2, 15, 30}, {996, 1009, 1024}, {0, 0}},
            {{0, 2, 30, 3}, {996, 1024, 997}, {0, 0}},
        },
        .prims07 = {
            {{37, 18, 23, 38}, {1032, 1017, 1012, 1031}},
            {{36, 0, 32, 19}, {1013, 1026, 994, 1030}},
            {{37, 36, 19, 18}, {1012, 1013, 1030, 1031}},
            {{4, 13, 1, 3}, {997, 995, 1007, 998}},
            {{4, 3, 5, 6}, {1000, 999, 997, 998}},
            {{38, 0, 36, 37}, {1031, 1030, 994, 1032}},
            {{27, 12, 29, 10}, {1004, 1023, 1006, 1021}},
            {{11, 26, 9, 28}, {1022, 1003, 1020, 1005}},
            {{30, 20, 5, 3}, {997, 999, 1014, 1024}},
            {{7, 20, 21, 14}, {1008, 1015, 1014, 1001}},
            {{12, 11, 28, 29}, {1023, 1022, 1005, 1006}},
            {{6, 5, 9, 10}, {1004, 1003, 999, 1000}},
            {{6, 8, 7, 4}, {998, 1001, 1002, 1000}},
            {{10, 29, 8, 6}, {1000, 1002, 1023, 1004}},
            {{26, 11, 12, 27}, {1021, 1006, 1005, 1020}},
            {{8, 31, 20, 7}, {1001, 1014, 1025, 1002}},
            {{20, 30, 35, 34}, {1028, 1029, 1024, 1014}},
            {{41, 42, 40, 39}, {1033, 1034, 1036, 1035}},
            {{8, 29, 28, 31}, {1025, 1022, 1023, 1002}},
            {{35, 30, 15, 22}, {1016, 1009, 1024, 1029}},
            {{39, 21, 34, 41}, {1035, 1028, 1015, 1033}},
            {{41, 34, 35, 42}, {1036, 1029, 1028, 1035}},
            {{39, 40, 22, 21}, {1015, 1016, 1034, 1033}},
            {{40, 42, 35, 22}, {1016, 1029, 1036, 1034}},
            {{44, 2, 1, 43}, {847, 995, 996, 848}},
            {{1, 24, 46, 43}, {847, 839, 1018, 995}},
            {{17, 45, 46, 24}, {1018, 839, 838, 1011}},
            {{45, 17, 33, 47}, {840, 1027, 1011, 838}},
            {{44, 47, 33, 2}, {996, 1027, 840, 848}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-7696, -65, 0}, 0},
    },
    /* node 28: type 4, parent -1, next sibling -1, first child 29, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 13, .tri_count = 8, .quad_count = 7,
            .bbox = {{-3830, -1260, -3571, 0}, {3830, 4279, 2502, 0}, {-3830, -1260, -3571, 0}, {3830, -1260, -3571, 0}, {-3830, -1260, 2502, 0}, {-3830, 4279, -3571, 0}} },
        .vertices = {
            {-2345, 4025, -737, 0}, {-2307, 2771, 2502, 0}, {2345, 4025, -737, 0},
            {2307, 2771, 2502, 0}, {-3831, 1534, -3571, 0}, {-3464, 316, 1788, 0},
            {3831, 1534, -3571, 0}, {3464, 316, 1788, 0}, {0, -1040, 1005, 0}, {0, -1261, -2623, 0},
            {0, 4279, 1000, 0}, {3253, 2961, -2568, 0}, {-3253, 2961, -2568, 0},
        },
        .tris = {
            {{0, 4, 9, 6}, {127, 127, 127, 0}}, {{0, 11, 3, 2}, {127, 127, 127, 0}},
            {{0, 7, 8, 5}, {127, 127, 127, 0}}, {{0, 5, 0, 1}, {127, 127, 127, 0}},
            {{0, 10, 3, 1}, {127, 127, 127, 0}}, {{0, 10, 0, 2}, {127, 127, 127, 0}},
            {{0, 2, 3, 10}, {127, 127, 127, 0}}, {{0, 1, 0, 10}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 0, 12, 11}, {127, 127, 127, 0}}, {{1, 3, 7, 5}, {127, 127, 127, 0}},
            {{8, 7, 6, 9}, {127, 127, 127, 0}}, {{8, 9, 4, 5}, {127, 127, 127, 0}},
            {{11, 6, 7, 3}, {127, 127, 127, 0}}, {{12, 0, 5, 4}, {127, 127, 127, 0}},
            {{12, 4, 6, 11}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 26052, 835}, 0},
    },
    /* node 29: type 4, parent 28, next sibling 30, first child 34, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-2602, -2444, -1947, 0}, {2602, 2474, 2239, 0}, {-2602, -2444, -1947, 0}, {2602, -2444, -1947, 0}, {-2602, -2444, 2239, 0}, {-2602, 2474, -1947, 0}} },
        .vertices = {
            {-2261, -1045, -1947, 0}, {-2224, -1748, 1623, 0}, {2261, -1045, -1947, 0},
            {2224, -1748, 1623, 0}, {-2603, 1667, -1724, 0}, {-2603, 1263, 2239, 0},
            {2603, 1263, 2239, 0}, {2603, 1667, -1724, 0}, {0, 2474, 27, 0}, {0, -2445, -383, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3591, 879}, 0},
    },
    /* node 30: type 4, parent 28, next sibling 31, first child 33, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 6, .quad_count = 4,
            .bbox = {{-1515, -9487, -2361, 0}, {1948, 2082, 2418, 0}, {-1515, -9487, -2361, 0}, {1948, -9487, -2361, 0}, {-1515, -9487, 2418, 0}, {-1515, 2082, -2361, 0}} },
        .vertices = {
            {1948, 218, 2418, 0}, {-501, 2083, -37, 0}, {1285, -8737, -1621, 0},
            {1917, 1026, -2362, 0}, {-1029, -8737, -1621, 0}, {-1516, -1138, -1965, 0},
            {-1029, -9487, 1019, 0}, {-1516, -1138, 1635, 0}, {1285, -9487, 1019, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1516, 181, -437}, 0},
    },
    /* node 31: type 4, parent 28, next sibling -1, first child 32, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 6, .quad_count = 4,
            .bbox = {{-1515, -9487, -2418, 0}, {1948, 2082, 2361, 0}, {-1515, -9487, 2361, 0}, {-1515, -9487, -2418, 0}, {1948, -9487, 2361, 0}, {-1515, 2082, 2361, 0}} },
        .vertices = {
            {1948, 218, -2418, 0}, {-501, 2083, 37, 0}, {1285, -8737, 1621, 0},
            {1917, 1026, 2362, 0}, {-1029, -8737, 1621, 0}, {-1516, -1138, 1965, 0},
            {-1029, -9487, -1019, 0}, {-1516, -1138, -1635, 0}, {1285, -9487, -1019, 0},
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
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1516, 181, -437}, 0},
    },
    /* node 32: type 4, parent 31, next sibling -1, first child -1, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 20, .tri_count = 4, .quad_count = 16,
            .bbox = {{-1593, -16950, -6444, 0}, {2260, 556, 3012, 0}, {-1593, -16950, -6444, 0}, {2260, -16950, -6444, 0}, {-1593, -16950, 3012, 0}, {-1593, 556, -6444, 0}} },
        .vertices = {
            {-1035, -16951, 3013, 0}, {1234, -193, -1389, 0}, {1580, -14651, -2620, 0},
            {-1081, -193, -1389, 0}, {-1332, -14651, -2620, 0}, {-1081, 557, 1251, 0},
            {1234, 557, 1251, 0}, {-1593, -16951, -1707, 0}, {2261, -16951, -1707, 0},
            {1377, -15658, -5268, 0}, {1633, -16951, -6445, 0}, {-965, -16951, -6445, 0},
            {-710, -15658, -5268, 0}, {1031, -16951, 3013, 0}, {742, -12491, -187, 0},
            {732, -13454, 2005, 0}, {-873, -12491, -187, 0}, {-834, -13454, 2005, 0},
            {1732, -2412, 2405, 0}, {-1497, -2412, 2405, 0},
        },
        .tris = {
            {{0, 4, 0, 7}, {127, 127, 127, 0}}, {{0, 2, 8, 13}, {127, 127, 127, 0}},
            {{0, 18, 6, 1}, {127, 127, 127, 0}}, {{0, 3, 5, 19}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 10, 8, 2}, {127, 127, 127, 0}}, {{16, 4, 2, 14}, {127, 127, 127, 0}},
            {{15, 14, 2, 13}, {127, 127, 127, 0}}, {{12, 11, 10, 9}, {127, 127, 127, 0}},
            {{17, 0, 4, 16}, {127, 127, 127, 0}}, {{12, 4, 7, 11}, {127, 127, 127, 0}},
            {{10, 11, 7, 8}, {127, 127, 127, 0}}, {{15, 13, 0, 17}, {127, 127, 127, 0}},
            {{13, 8, 7, 0}, {127, 127, 127, 0}}, {{9, 2, 4, 12}, {127, 127, 127, 0}},
            {{6, 5, 3, 1}, {127, 127, 127, 0}}, {{14, 1, 3, 16}, {127, 127, 127, 0}},
            {{6, 18, 19, 5}, {127, 127, 127, 0}}, {{17, 19, 18, 15}, {127, 127, 127, 0}},
            {{15, 18, 1, 14}, {127, 127, 127, 0}}, {{17, 16, 3, 19}, {127, 127, 127, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {52, -9294, 370}, 0},
    },
    /* node 33: type 4, parent 30, next sibling -1, first child -1, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 20, .tri_count = 4, .quad_count = 16,
            .bbox = {{-1593, -16950, -3012, 0}, {2260, 556, 6444, 0}, {-1593, -16950, -3012, 0}, {2260, -16950, -3012, 0}, {-1593, -16950, 6444, 0}, {-1593, 556, -3012, 0}} },
        .vertices = {
            {-1035, -16951, -3013, 0}, {1234, -193, 1389, 0}, {1580, -14651, 2620, 0},
            {-1081, -193, 1389, 0}, {-1332, -14651, 2620, 0}, {-1081, 557, -1251, 0},
            {1234, 557, -1251, 0}, {-1593, -16951, 1707, 0}, {2261, -16951, 1707, 0},
            {1377, -15658, 5268, 0}, {1633, -16951, 6445, 0}, {-965, -16951, 6445, 0},
            {-710, -15658, 5268, 0}, {1031, -16951, -3013, 0}, {742, -12491, 187, 0},
            {732, -13454, -2005, 0}, {-873, -12491, 187, 0}, {-834, -13454, -2005, 0},
            {1732, -2412, -2405, 0}, {-1497, -2412, -2405, 0},
        },
        .tris = {
            {{0, 7, 0, 4}, {127, 127, 127, 0}}, {{0, 13, 8, 2}, {127, 127, 127, 0}},
            {{0, 1, 6, 18}, {127, 127, 127, 0}}, {{0, 19, 5, 3}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 2, 8, 10}, {127, 127, 127, 0}}, {{14, 2, 4, 16}, {127, 127, 127, 0}},
            {{15, 13, 2, 14}, {127, 127, 127, 0}}, {{9, 10, 11, 12}, {127, 127, 127, 0}},
            {{17, 16, 4, 0}, {127, 127, 127, 0}}, {{12, 11, 7, 4}, {127, 127, 127, 0}},
            {{10, 8, 7, 11}, {127, 127, 127, 0}}, {{17, 0, 13, 15}, {127, 127, 127, 0}},
            {{13, 0, 7, 8}, {127, 127, 127, 0}}, {{12, 4, 2, 9}, {127, 127, 127, 0}},
            {{6, 1, 3, 5}, {127, 127, 127, 0}}, {{14, 16, 3, 1}, {127, 127, 127, 0}},
            {{6, 5, 19, 18}, {127, 127, 127, 0}}, {{17, 15, 18, 19}, {127, 127, 127, 0}},
            {{15, 14, 1, 18}, {127, 127, 127, 0}}, {{17, 19, 3, 16}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {52, -9294, -370}, 0},
    },
    /* node 34: type 4, parent 29, next sibling -1, first child 35, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-3257, -2202, -2540, 0}, {3257, 4769, 3749, 0}, {-3257, -2202, -2540, 0}, {3257, -2202, -2540, 0}, {-3257, -2202, 3749, 0}, {-3257, 4769, -2540, 0}} },
        .vertices = {
            {-2813, 3739, -2399, 0}, {-2813, 3381, 436, 0}, {2813, 3739, -2399, 0},
            {2813, 3381, 436, 0}, {-3246, 707, 3750, 0}, {-3257, 1083, -2540, 0},
            {3257, 1083, -2540, 0}, {3246, 707, 3750, 0}, {0, 4770, -1351, 0},
            {-2683, -1100, -1604, 0}, {-2683, -1504, 2360, 0}, {2683, -1504, 2360, 0},
            {2683, -1100, -1604, 0}, {0, -2202, 147, 0},
        },
        .tris = {
            {{0, 0, 2, 8}, {127, 127, 127, 0}}, {{0, 8, 2, 3}, {127, 127, 127, 0}},
            {{0, 8, 1, 0}, {127, 127, 127, 0}}, {{0, 3, 1, 8}, {127, 127, 127, 0}},
            {{0, 13, 12, 9}, {127, 127, 127, 0}}, {{0, 13, 10, 11}, {127, 127, 127, 0}},
            {{0, 9, 10, 13}, {127, 127, 127, 0}}, {{0, 11, 12, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{1, 4, 5, 0}, {127, 127, 127, 0}}, {{1, 3, 7, 4}, {127, 127, 127, 0}},
            {{3, 2, 6, 7}, {127, 127, 127, 0}}, {{2, 0, 5, 6}, {127, 127, 127, 0}},
            {{12, 6, 5, 9}, {127, 127, 127, 0}}, {{9, 5, 4, 10}, {127, 127, 127, 0}},
            {{12, 11, 7, 6}, {127, 127, 127, 0}}, {{10, 4, 7, 11}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3467, -120}, 0},
    },
    /* node 35: type 4, parent 34, next sibling 36, first child 40, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-625, -5870, -1112, 0}, {1604, 1077, 1112, 0}, {-625, -5870, 0, 0}, {489, -5870, -1114, 0}, {489, -5870, 1114, 0}, {-625, 1077, 0, 0}} },
        .vertices = {
            {489, 320, -1112, 0}, {489, 1078, 0, 0}, {-385, -5871, 0, 0}, {-625, 320, 0, 0},
            {489, -5871, 928, 0}, {489, 320, 1112, 0}, {1363, -5871, 0, 0}, {1604, 320, 0, 0},
            {489, -5871, -928, 0},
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
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-3225, 2527, -725}, 0},
    },
    /* node 36: type 4, parent 34, next sibling 37, first child 38, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-625, -5870, -1112, 0}, {1604, 1077, 1112, 0}, {-625, -5870, 0, 0}, {489, -5870, -1114, 0}, {489, -5870, 1114, 0}, {-625, 1077, 0, 0}} },
        .vertices = {
            {489, 320, 1112, 0}, {489, 1078, 0, 0}, {-385, -5871, 0, 0}, {-625, 320, 0, 0},
            {489, -5871, -928, 0}, {489, 320, -1112, 0}, {1363, -5871, 0, 0}, {1604, 320, 0, 0},
            {489, -5871, 928, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3225, 2527, -725}, 0},
    },
    /* node 37: type 4, parent 34, next sibling -1, first child -1, next root -1 */
    .node37 = {
        .header = { .type = 4, .vertex_count = 24, .tri_count = 26, .quad_count = 9,
            .bbox = {{-2383, -604, -2161, 0}, {2383, 7492, 3124, 0}, {-3172, -604, 2188, 0}, {-747, -604, -2938, 0}, {756, -604, 4045, 0}, {-3172, 7492, 2188, 0}} },
        .vertices = {
            {-1021, 1625, 587, 0}, {-1694, 6548, 315, 0}, {1021, 1625, 587, 0},
            {1694, 6548, 315, 0}, {0, 7492, 252, 0}, {0, 1055, 1101, 0}, {-2384, 4087, 521, 0},
            {2384, 4087, 521, 0}, {0, 6935, -1490, 0}, {0, 905, 2552, 0}, {847, 6244, 2795, 0},
            {1192, 3736, 3125, 0}, {-847, 6244, 2795, 0}, {-1192, 3736, 3125, 0},
            {-747, 1826, -608, 0}, {-896, 4194, -2161, 0}, {896, 4194, -2161, 0},
            {747, 1826, -608, 0}, {-454, 185, -598, 0}, {454, 185, -598, 0}, {0, -231, 1024, 0},
            {908, 5, 291, 0}, {-908, 5, 291, 0}, {0, -605, -10, 0},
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
            {{12, 13, 6, 1}, {127, 127, 127, 0}}, {{12, 10, 11, 13}, {127, 127, 127, 0}},
            {{14, 17, 16, 15}, {127, 127, 127, 0}}, {{10, 3, 7, 11}, {127, 127, 127, 0}},
            {{19, 17, 14, 18}, {127, 127, 127, 0}}, {{5, 2, 21, 20}, {127, 127, 127, 0}},
            {{5, 20, 22, 0}, {127, 127, 127, 0}}, {{21, 2, 17, 19}, {127, 127, 127, 0}},
            {{22, 18, 14, 0}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3933, -1100}, 0},
    },
    /* node 38: type 4, parent 36, next sibling -1, first child 39, next root -1 */
    .node38 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-874, -6685, -927, 0}, {874, 712, 927, 0}, {-926, -6685, 45, 0}, {0, -6685, -927, 0}, {0, -6685, 927, 0}, {-926, 712, 45, 0}} },
        .vertices = {
            {0, -6182, -638, 0}, {0, -6685, 0, 0}, {-874, 713, 0, 0}, {-564, -6182, 0, 0},
            {0, 713, 928, 0}, {0, -6182, 638, 0}, {874, 713, 0, 0}, {564, -6182, 0, 0},
            {0, 713, -928, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {489, -5835, 0}, 0},
    },
    /* node 39: type 4, parent 38, next sibling -1, first child -1, next root -1 */
    .node39 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-515, -5282, -1274, 0}, {445, 1142, 1274, 0}, {-515, -5282, 1274, 0}, {-515, -5282, -1274, 0}, {445, -5282, 1274, 0}, {-515, 1142, 1274, 0}} },
        .vertices = {
            {-61, -5282, 0, 0}, {-39, 1143, 0, 0}, {-515, -4203, 1275, 0}, {-515, 653, 967, 0},
            {-515, -4203, -1275, 0}, {-515, 653, -967, 0}, {429, -4203, 0, 0}, {446, 653, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {11, -5757, 0}, 0},
    },
    /* node 40: type 4, parent 35, next sibling -1, first child 41, next root -1 */
    .node40 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-874, -6685, -927, 0}, {874, 712, 927, 0}, {-926, -6685, -45, 0}, {0, -6685, -927, 0}, {0, -6685, 927, 0}, {-926, 712, -45, 0}} },
        .vertices = {
            {0, -6182, 638, 0}, {0, -6685, 0, 0}, {-874, 713, 0, 0}, {-564, -6182, 0, 0},
            {0, 713, -928, 0}, {0, -6182, -638, 0}, {874, 713, 0, 0}, {564, -6182, 0, 0},
            {0, 713, 928, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {489, -5835, 0}, 0},
    },
    /* node 41: type 4, parent 40, next sibling -1, first child -1, next root -1 */
    .node41 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-515, -5282, -1274, 0}, {445, 1142, 1274, 0}, {-515, -5282, -1274, 0}, {445, -5282, -1274, 0}, {-515, -5282, 1274, 0}, {-515, 1142, -1274, 0}} },
        .vertices = {
            {-61, -5282, 0, 0}, {-39, 1143, 0, 0}, {-515, -4203, -1275, 0}, {-515, 653, -967, 0},
            {-515, -4203, 1275, 0}, {-515, 653, 967, 0}, {429, -4203, 0, 0}, {446, 653, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {11, -5757, 0}, 0},
    },
};
