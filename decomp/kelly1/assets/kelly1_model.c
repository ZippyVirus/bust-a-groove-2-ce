/* BAG1 Kelly model: BAG1 PLAYER2/P_KERYA2.DFS child 0 in the BAG2 layout (bag1conv). */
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
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[27]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group4;
    u32 copy_out[22];
    Bag2Prim06 prims06[25];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[7];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Kelly1ModelNode00;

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
} Kelly1ModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[31];
    Bag2NodeTransform transform;
} Kelly1ModelNode02;

/* node 3: type 1, parent 0, next sibling 4, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[31];
    Bag2NodeTransform transform;
} Kelly1ModelNode03;

/* node 4: type 1, parent 0, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    Bag2Prim06 prims06[12];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Kelly1ModelNode04;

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
} Kelly1ModelNode05;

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
} Kelly1ModelNode06;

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
} Kelly1ModelNode07;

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
} Kelly1ModelNode08;

/* node 9: type 1, parent 1, next sibling -1, first child 10, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[11];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    u32 copy_out[11];
    u32 copy_in[2];
    Bag2Prim06 prims06[4];
    Bag2Prim08 prims08[1];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Kelly1ModelNode09;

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
} Kelly1ModelNode10;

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
} Kelly1ModelNode11;

/* node 12: type 1, parent 9, next sibling -1, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[12];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    u32 copy_out[8];
    u32 copy_in[8];
    Bag2Prim06 prims06[18];
    Bag2Prim07 prims07[4];
    Bag2NodeTransform transform;
} Kelly1ModelNode12;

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
} Kelly1ModelNode13;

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
} Kelly1ModelNode14;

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
} Kelly1ModelNode15;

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
} Kelly1ModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[13];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Kelly1ModelNode17;

/* node 18: type 1, parent 11, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[42];
    Bag2NodeTransform transform;
} Kelly1ModelNode18;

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
} Kelly1ModelNode19;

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
} Kelly1ModelNode20;

/* node 21: type 1, parent 10, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[42];
    Bag2NodeTransform transform;
} Kelly1ModelNode21;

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
} Kelly1ModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[35];
    Bag2Prim07 prims07[7];
    Bag2NodeTransform transform;
} Kelly1ModelNode23;

/* node 24: type 1, parent -1, next sibling -1, first child 25, next root 28 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[34];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[31];
    Bag2Prim07 prims07[20];
    Bag2NodeTransform transform;
} Kelly1ModelNode24;

/* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[34];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[27];
    Bag2Prim07 prims07[22];
    Bag2NodeTransform transform;
} Kelly1ModelNode25;

/* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[31];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} Kelly1ModelNode26;

/* node 27: type 1, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[31];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} Kelly1ModelNode27;

/* node 28: type 4, parent -1, next sibling -1, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[13];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[7];
    Bag2NodeTransform transform;
} Kelly1ModelNode28;

/* node 29: type 4, parent 28, next sibling 30, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kelly1ModelNode29;

/* node 30: type 4, parent 28, next sibling 31, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kelly1ModelNode30;

/* node 31: type 4, parent 28, next sibling -1, first child 32, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Kelly1ModelNode31;

/* node 32: type 4, parent 31, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[20];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[16];
    Bag2NodeTransform transform;
} Kelly1ModelNode32;

/* node 33: type 4, parent 30, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[20];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[16];
    Bag2NodeTransform transform;
} Kelly1ModelNode33;

/* node 34: type 4, parent 29, next sibling -1, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Kelly1ModelNode34;

/* node 35: type 4, parent 34, next sibling 36, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1ModelNode35;

/* node 36: type 4, parent 34, next sibling 37, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1ModelNode36;

/* node 37: type 4, parent 34, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[26];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Kelly1ModelNode37;

/* node 38: type 4, parent 36, next sibling -1, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1ModelNode38;

/* node 39: type 4, parent 38, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kelly1ModelNode39;

/* node 40: type 4, parent 35, next sibling -1, first child 41, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Kelly1ModelNode40;

/* node 41: type 4, parent 40, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Kelly1ModelNode41;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[42];
    Kelly1ModelNode00 node00;
    Kelly1ModelNode01 node01;
    Kelly1ModelNode02 node02;
    Kelly1ModelNode03 node03;
    Kelly1ModelNode04 node04;
    Kelly1ModelNode05 node05;
    Kelly1ModelNode06 node06;
    Kelly1ModelNode07 node07;
    Kelly1ModelNode08 node08;
    Kelly1ModelNode09 node09;
    Kelly1ModelNode10 node10;
    Kelly1ModelNode11 node11;
    Kelly1ModelNode12 node12;
    Kelly1ModelNode13 node13;
    Kelly1ModelNode14 node14;
    Kelly1ModelNode15 node15;
    Kelly1ModelNode16 node16;
    Kelly1ModelNode17 node17;
    Kelly1ModelNode18 node18;
    Kelly1ModelNode19 node19;
    Kelly1ModelNode20 node20;
    Kelly1ModelNode21 node21;
    Kelly1ModelNode22 node22;
    Kelly1ModelNode23 node23;
    Kelly1ModelNode24 node24;
    Kelly1ModelNode25 node25;
    Kelly1ModelNode26 node26;
    Kelly1ModelNode27 node27;
    Kelly1ModelNode28 node28;
    Kelly1ModelNode29 node29;
    Kelly1ModelNode30 node30;
    Kelly1ModelNode31 node31;
    Kelly1ModelNode32 node32;
    Kelly1ModelNode33 node33;
    Kelly1ModelNode34 node34;
    Kelly1ModelNode35 node35;
    Kelly1ModelNode36 node36;
    Kelly1ModelNode37 node37;
    Kelly1ModelNode38 node38;
    Kelly1ModelNode39 node39;
    Kelly1ModelNode40 node40;
    Kelly1ModelNode41 node41;
} Kelly1Model;
_Static_assert(sizeof(Kelly1Model) == 48396, "Kelly1Model: model block size");

const Kelly1Model kelly1_model = {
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
        .group0 = { {{121, 184, 236, 0}, 7}, {
            {-1815, 153, -3669, 0}, {-10, -3743, -1664, 0}, {-869, -2360, -3233, 0},
            {-1081, 2885, -2699, 0}, {945, -2346, -3222, 0}, {1932, 84, -3611, 0},
            {1077, 2886, -2700, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 7}, {
            {-1815, 153, -3669, 0}, {-10, -3743, -1664, 0}, {-869, -2360, -3233, 0},
            {-1081, 2885, -2699, 0}, {945, -2346, -3222, 0}, {1932, 84, -3611, 0},
            {1077, 2886, -2700, 0},
        } },
        .group2 = { {{121, 184, 236, 0}, 27}, {
            {-3440, 2096, 742, 0}, {3537, -244, -2052, 0}, {-3400, 90, -2283, 0},
            {-1815, 153, -3669, 0}, {-1946, 3311, -1424, 0}, {0, 3604, -1946, 0},
            {8, -4096, -21, 0}, {-10, -3743, -1664, 0}, {-869, -2360, -3233, 0},
            {-2159, -1659, 3060, 0}, {-2246, -478, 3392, 0}, {-1081, 2885, -2699, 0},
            {-3336, 1998, -1287, 0}, {-3824, 654, 1315, 0}, {3533, 1921, 778, 0},
            {2252, -1648, 2999, 0}, {2317, -581, 3327, 0}, {945, -2346, -3222, 0},
            {1932, 84, -3611, 0}, {3500, 1752, -1207, 0}, {3863, 275, 1332, 0},
            {1077, 2886, -2700, 0}, {795, -3549, 1885, 0}, {1943, 3311, -1428, 0},
            {-765, -3550, 1895, 0}, {-3611, 1457, 1270, 0}, {3714, 1102, 1331, 0},
        } },
        .group3 = { {{121, 184, 236, 0}, 9}, {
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
            {{0, 14, 30, 10}, {27, 39, 24}, {0, 0}},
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
            {{0, 13, 0, 30}, {26, 14, 39}, {0, 0}},
            {{0, 31, 15, 20}, {40, 28, 33}, {0, 0}},
            {{0, 17, 15, 31}, {30, 28, 40}, {0, 0}},
            {{0, 30, 0, 10}, {39, 14, 24}, {0, 0}},
            {{0, 21, 31, 20}, {34, 40, 33}, {0, 0}},
            {{0, 19, 1, 20}, {32, 15, 33}, {0, 0}},
            {{0, 3, 12, 13}, {17, 25, 26}, {0, 0}},
            {{0, 13, 30, 14}, {26, 39, 27}, {0, 0}},
            {{0, 20, 1, 21}, {33, 15, 34}, {0, 0}},
            {{0, 10, 9, 14}, {24, 23, 27}, {0, 0}},
            {{0, 17, 31, 21}, {30, 40, 34}, {0, 0}},
        },
        .prims07 = {
            {{22, 6, 26, 24}, {36, 38, 20, 20}},
            {{11, 7, 6, 22}, {20, 20, 21, 21}},
        },
        .prims08 = {
            {{0, 28, 26, 9}, {48, 46, 41}, {57, 55, 50}, {{37, 144}, {34, 158}, {3, 118}}, 0x00, 4},
            {{0, 29, 27, 17}, {49, 47, 44}, {58, 56, 53}, {{54, 144}, {45, 89}, {77, 87}}, 0x00, 4},
            {{0, 16, 24, 29}, {43, 45, 49}, {52, 54, 58}, {{88, 118}, {57, 158}, {54, 144}}, 0x00, 4},
            {{0, 28, 27, 29}, {48, 47, 49}, {57, 56, 58}, {{37, 144}, {45, 89}, {54, 144}}, 0x00, 4},
            {{0, 10, 27, 28}, {42, 47, 48}, {51, 56, 57}, {{14, 87}, {45, 89}, {37, 144}}, 0x00, 4},
            {{0, 9, 10, 28}, {41, 42, 48}, {50, 51, 57}, {{3, 118}, {14, 87}, {37, 144}}, 0x00, 4},
            {{0, 29, 17, 16}, {49, 44, 43}, {58, 53, 52}, {{54, 144}, {77, 87}, {88, 118}}, 0x00, 4},
        },
        .prims09 = {
            {{23, 12, 3, 19}, {5, 0, 3, 6}, {12, 7, 10, 13}, {{161, 120}, {87, 120}, {90, 87}, {158, 87}}, 0x00, 5, {0, 0}},
            {{7, 11, 18, 8}, {2, 4, 1, 1}, {9, 11, 8, 8}, {{87, 151}, {162, 151}, {131, 162}, {117, 162}}, 0x00, 5, {0, 0}},
            {{28, 29, 24, 26}, {46, 45, 49, 48}, {55, 54, 58, 57}, {{34, 158}, {57, 158}, {54, 144}, {37, 144}}, 0x00, 4, {0, 0}},
            {{18, 19, 3, 8}, {2, 0, 5, 4}, {9, 7, 12, 11}, {{87, 151}, {87, 120}, {161, 120}, {162, 151}}, 0x00, 5, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 25558, 1284}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 9, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 59, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 8,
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
            {-2429, 1712, -1484, 0}, {2429, 1712, -1484, 0}, {24, 2369, -1867, 0},
            {-2279, 874, 867, 0}, {297, 664, 1832, 0}, {2279, 874, 867, 0}, {12, 904, -1453, 0},
            {2085, 558, -1411, 0}, {-2085, 558, -1411, 0},
        },
        .group0 = { {{121, 184, 236, 0}, 19}, {
            {-2719, -408, 3036, 0}, {2715, -417, 3038, 0}, {646, -154, 4042, 0},
            {-3882, 103, 1302, 0}, {3881, 102, 1306, 0}, {-2, -235, 4089, 0}, {-1274, -87, 3892, 0},
            {-43, -100, 4095, 0}, {41, -103, 4094, 0}, {1267, -90, 3894, 0},
            {-3450, -1030, -1953, 0}, {3450, -1031, -1953, 0}, {1, -775, -4022, 0},
            {-3689, -787, 1597, 0}, {-646, -154, 4042, 0}, {3689, -787, 1597, 0},
            {0, -752, -4026, 0}, {2564, -1081, -3006, 0}, {-2564, -1081, -3006, 0},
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
            {{0, 19, 23, 3}, {14, 18, 62}, {0, 0}},
            {{0, 6, 0, 7}, {65, 59, 66}, {0, 0}},
            {{0, 3, 0, 6}, {62, 59, 65}, {0, 0}},
            {{0, 24, 21, 4}, {37, 28, 63}, {0, 0}},
            {{0, 1, 15, 4}, {60, 74, 63}, {0, 0}},
            {{0, 4, 21, 22}, {63, 28, 44}, {0, 0}},
            {{0, 5, 6, 7}, {64, 65, 66}, {0, 0}},
            {{0, 22, 9, 4}, {44, 68, 63}, {0, 0}},
            {{0, 4, 9, 1}, {63, 68, 60}, {0, 0}},
            {{0, 8, 1, 9}, {67, 60, 68}, {0, 0}},
            {{0, 3, 13, 0}, {62, 72, 59}, {0, 0}},
            {{0, 10, 13, 3}, {69, 72, 62}, {0, 0}},
            {{0, 4, 15, 11}, {63, 74, 70}, {0, 0}},
            {{0, 8, 9, 5}, {67, 68, 64}, {0, 0}},
            {{0, 26, 20, 6}, {47, 42, 65}, {0, 0}},
            {{0, 2, 14, 5}, {61, 73, 64}, {0, 0}},
            {{0, 5, 14, 8}, {64, 73, 67}, {0, 0}},
            {{0, 7, 2, 5}, {66, 61, 64}, {0, 0}},
            {{0, 9, 22, 26}, {68, 44, 47}, {0, 0}},
            {{0, 26, 5, 9}, {47, 64, 68}, {0, 0}},
            {{0, 6, 5, 26}, {65, 64, 47}, {0, 0}},
            {{0, 4, 11, 17}, {63, 70, 76}, {0, 0}},
            {{0, 18, 10, 3}, {77, 69, 62}, {0, 0}},
            {{0, 3, 20, 19}, {62, 42, 14}, {0, 0}},
            {{0, 6, 20, 3}, {65, 42, 62}, {0, 0}},
            {{0, 17, 24, 4}, {76, 37, 63}, {0, 0}},
            {{0, 3, 23, 18}, {62, 18, 77}, {0, 0}},
        },
        .prims07 = {
            {{24, 17, 16, 25}, {19, 75, 76, 37}},
            {{23, 25, 16, 18}, {77, 75, 19, 18}},
            {{17, 11, 12, 16}, {75, 71, 70, 76}},
            {{18, 16, 12, 10}, {69, 71, 75, 77}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 5207, 308}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 7, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 78, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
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
        .group0 = { {{121, 184, 236, 0}, 15}, {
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
            {{0, 1, 5, 12}, {79, 83, 90}, {0, 0}},
            {{0, 8, 17, 15}, {86, 45, 43}, {0, 0}},
            {{0, 13, 4, 10}, {91, 82, 88}, {0, 0}},
            {{0, 14, 7, 0}, {92, 85, 78}, {0, 0}},
            {{0, 5, 1, 2}, {83, 79, 80}, {0, 0}},
            {{0, 3, 0, 7}, {81, 78, 85}, {0, 0}},
            {{0, 4, 18, 17}, {82, 20, 45}, {0, 0}},
            {{0, 2, 10, 4}, {80, 88, 82}, {0, 0}},
            {{0, 6, 16, 19}, {84, 34, 15}, {0, 0}},
            {{0, 18, 4, 13}, {20, 82, 91}, {0, 0}},
            {{0, 11, 7, 21}, {89, 85, 31}, {0, 0}},
            {{0, 14, 19, 21}, {92, 15, 31}, {0, 0}},
            {{0, 12, 6, 9}, {90, 84, 87}, {0, 0}},
            {{0, 16, 6, 12}, {34, 84, 90}, {0, 0}},
            {{0, 9, 6, 14}, {87, 84, 92}, {0, 0}},
            {{0, 14, 0, 9}, {92, 78, 87}, {0, 0}},
            {{0, 17, 8, 4}, {45, 86, 82}, {0, 0}},
            {{0, 15, 16, 12}, {43, 34, 90}, {0, 0}},
            {{0, 11, 13, 10}, {89, 91, 88}, {0, 0}},
            {{0, 12, 5, 15}, {90, 83, 43}, {0, 0}},
            {{0, 21, 7, 14}, {31, 85, 92}, {0, 0}},
            {{0, 19, 14, 6}, {15, 92, 84}, {0, 0}},
            {{0, 20, 13, 11}, {21, 91, 89}, {0, 0}},
            {{0, 11, 21, 20}, {89, 31, 21}, {0, 0}},
            {{0, 2, 8, 5}, {80, 86, 83}, {0, 0}},
            {{0, 7, 11, 3}, {85, 89, 81}, {0, 0}},
            {{0, 10, 3, 11}, {88, 81, 89}, {0, 0}},
            {{0, 4, 8, 2}, {82, 86, 80}, {0, 0}},
            {{0, 9, 1, 12}, {87, 79, 90}, {0, 0}},
            {{0, 15, 5, 8}, {43, 83, 86}, {0, 0}},
            {{0, 13, 20, 18}, {91, 21, 20}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4039}, 0, {2067, 375, -988}, 0},
    },
    /* node 3: type 1, parent 0, next sibling 4, first child 5, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 93, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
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
        .group0 = { {{121, 184, 236, 0}, 15}, {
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
            {{0, 8, 5, 15}, {101, 98, 41}, {0, 0}},
            {{0, 10, 4, 13}, {103, 97, 106}, {0, 0}},
            {{0, 14, 6, 9}, {107, 99, 102}, {0, 0}},
            {{0, 5, 8, 2}, {98, 101, 95}, {0, 0}},
            {{0, 1, 12, 5}, {94, 105, 98}, {0, 0}},
            {{0, 7, 0, 3}, {100, 93, 96}, {0, 0}},
            {{0, 2, 8, 4}, {95, 101, 97}, {0, 0}},
            {{0, 21, 19, 14}, {22, 16, 107}, {0, 0}},
            {{0, 17, 18, 4}, {46, 20, 97}, {0, 0}},
            {{0, 11, 3, 10}, {104, 96, 103}, {0, 0}},
            {{0, 4, 8, 17}, {97, 101, 46}, {0, 0}},
            {{0, 13, 4, 18}, {106, 97, 20}, {0, 0}},
            {{0, 11, 13, 20}, {104, 106, 21}, {0, 0}},
            {{0, 6, 14, 19}, {99, 107, 16}, {0, 0}},
            {{0, 15, 5, 12}, {41, 98, 105}, {0, 0}},
            {{0, 0, 7, 14}, {93, 100, 107}, {0, 0}},
            {{0, 9, 0, 14}, {102, 93, 107}, {0, 0}},
            {{0, 12, 6, 16}, {105, 99, 27}, {0, 0}},
            {{0, 12, 1, 9}, {105, 94, 102}, {0, 0}},
            {{0, 12, 16, 15}, {105, 27, 41}, {0, 0}},
            {{0, 14, 7, 21}, {107, 100, 22}, {0, 0}},
            {{0, 19, 16, 6}, {16, 27, 99}, {0, 0}},
            {{0, 21, 7, 11}, {22, 100, 104}, {0, 0}},
            {{0, 11, 20, 21}, {104, 21, 22}, {0, 0}},
            {{0, 3, 11, 7}, {96, 104, 100}, {0, 0}},
            {{0, 10, 13, 11}, {103, 106, 104}, {0, 0}},
            {{0, 5, 2, 1}, {98, 95, 94}, {0, 0}},
            {{0, 4, 10, 2}, {97, 103, 95}, {0, 0}},
            {{0, 9, 6, 12}, {102, 99, 105}, {0, 0}},
            {{0, 15, 17, 8}, {41, 46, 101}, {0, 0}},
            {{0, 18, 20, 13}, {20, 21, 106}, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4039}, 0, {-2067, 375, -988}, 0},
    },
    /* node 4: type 1, parent 0, next sibling -1, first child -1, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 108, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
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
        .group0 = { {{204, 227, 240, 0}, 20}, {
            {0, -4096, 0, 0}, {0, 4096, 0, 0}, {2835, -2956, 0, 0}, {4096, 0, 0, 0},
            {2835, 2956, 0, 0}, {1417, -2956, -2455, 0}, {2048, 0, -3547, 0},
            {1417, 2956, -2455, 0}, {-1417, -2956, -2455, 0}, {-2048, 0, -3547, 0},
            {-1417, 2956, -2455, 0}, {-2835, -2956, 0, 0}, {-4096, 0, 0, 0}, {-2835, 2956, 0, 0},
            {-1417, -2956, 2455, 0}, {-2048, 0, 3547, 0}, {-1417, 2956, 2455, 0},
            {1417, -2956, 2455, 0}, {2048, 0, 3547, 0}, {1417, 2956, 2455, 0},
        } },
        .prims06 = {
            {{0, 0, 2, 5}, {108, 110, 113}, {0, 0}},
            {{0, 1, 7, 4}, {109, 115, 112}, {0, 0}},
            {{0, 0, 5, 8}, {108, 113, 116}, {0, 0}},
            {{0, 1, 10, 7}, {109, 118, 115}, {0, 0}},
            {{0, 0, 8, 11}, {108, 116, 119}, {0, 0}},
            {{0, 1, 13, 10}, {109, 121, 118}, {0, 0}},
            {{0, 0, 11, 14}, {108, 119, 122}, {0, 0}},
            {{0, 1, 16, 13}, {109, 124, 121}, {0, 0}},
            {{0, 0, 14, 17}, {108, 122, 125}, {0, 0}},
            {{0, 1, 19, 16}, {109, 127, 124}, {0, 0}},
            {{0, 0, 17, 2}, {108, 125, 110}, {0, 0}},
            {{0, 1, 4, 19}, {109, 112, 127}, {0, 0}},
        },
        .prims07 = {
            {{2, 3, 6, 5}, {113, 114, 111, 110}},
            {{7, 6, 3, 4}, {112, 111, 114, 115}},
            {{8, 5, 6, 9}, {117, 114, 113, 116}},
            {{10, 9, 6, 7}, {115, 114, 117, 118}},
            {{11, 8, 9, 12}, {120, 117, 116, 119}},
            {{10, 13, 12, 9}, {117, 120, 121, 118}},
            {{11, 12, 15, 14}, {122, 123, 120, 119}},
            {{13, 16, 15, 12}, {120, 123, 124, 121}},
            {{17, 14, 15, 18}, {126, 123, 122, 125}},
            {{16, 19, 18, 15}, {123, 126, 127, 124}},
            {{2, 17, 18, 3}, {111, 126, 125, 110}},
            {{19, 4, 3, 18}, {126, 111, 112, 127}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4680, -3269}, 0},
    },
    /* node 5: type 1, parent 3, next sibling -1, first child 6, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 128, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 16}, {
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
            {{0, 4, 11, 14}, {132, 139, 142}, {0, 0}},
            {{0, 0, 14, 11}, {128, 142, 139}, {0, 0}},
            {{0, 21, 16, 5}, {96, 93, 133}, {0, 0}},
            {{0, 0, 1, 5}, {128, 129, 133}, {0, 0}},
            {{0, 19, 17, 3}, {102, 94, 131}, {0, 0}},
            {{0, 20, 9, 18}, {103, 137, 95}, {0, 0}},
            {{0, 4, 19, 3}, {132, 102, 131}, {0, 0}},
            {{0, 10, 9, 20}, {138, 137, 103}, {0, 0}},
            {{0, 10, 20, 12}, {138, 103, 140}, {0, 0}},
            {{0, 14, 19, 4}, {142, 102, 132}, {0, 0}},
            {{0, 19, 14, 5}, {102, 142, 133}, {0, 0}},
            {{0, 20, 21, 15}, {103, 96, 143}, {0, 0}},
            {{0, 6, 2, 12}, {134, 130, 140}, {0, 0}},
            {{0, 11, 8, 0}, {139, 136, 128}, {0, 0}},
            {{0, 12, 13, 6}, {140, 141, 134}, {0, 0}},
            {{0, 5, 16, 19}, {133, 93, 102}, {0, 0}},
            {{0, 6, 13, 15}, {134, 141, 143}, {0, 0}},
            {{0, 15, 7, 6}, {143, 135, 134}, {0, 0}},
            {{0, 5, 15, 21}, {133, 143, 96}, {0, 0}},
            {{0, 5, 14, 0}, {133, 142, 128}, {0, 0}},
            {{0, 13, 12, 20}, {141, 140, 103}, {0, 0}},
            {{0, 10, 12, 11}, {138, 140, 139}, {0, 0}},
            {{0, 15, 13, 20}, {143, 141, 103}, {0, 0}},
            {{0, 11, 4, 10}, {139, 132, 138}, {0, 0}},
        },
        .prims07 = {
            {{2, 8, 11, 12}, {140, 139, 136, 130}},
            {{7, 15, 5, 1}, {129, 133, 143, 135}},
            {{9, 3, 17, 18}, {95, 94, 131, 137}},
            {{3, 9, 10, 4}, {132, 138, 137, 131}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-349, -8995, 24}, 0},
    },
    /* node 6: type 1, parent 5, next sibling -1, first child -1, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 42, .normal_base = 144, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 31}, {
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
        .group1 = { {{179, 188, 207, 0}, 17}, {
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
            {{0, 0, 1, 12}, {144, 145, 150}, {0, 0}},
            {{0, 3, 4, 41}, {175, 176, 191}, {0, 0}},
            {{0, 5, 6, 7}, {177, 178, 179}, {0, 0}},
            {{0, 7, 6, 10}, {179, 178, 181}, {0, 0}},
            {{0, 5, 7, 4}, {177, 179, 176}, {0, 0}},
            {{0, 5, 4, 9}, {177, 176, 180}, {0, 0}},
            {{0, 11, 42, 12}, {149, 134, 150}, {0, 0}},
            {{0, 13, 14, 15}, {151, 152, 153}, {0, 0}},
            {{0, 15, 14, 16}, {153, 152, 154}, {0, 0}},
            {{0, 15, 17, 18}, {153, 155, 156}, {0, 0}},
            {{0, 13, 15, 18}, {151, 153, 156}, {0, 0}},
            {{0, 19, 21, 22}, {182, 183, 184}, {0, 0}},
            {{0, 25, 26, 6}, {186, 187, 178}, {0, 0}},
            {{0, 26, 27, 6}, {187, 188, 178}, {0, 0}},
            {{0, 27, 10, 6}, {188, 181, 178}, {0, 0}},
            {{0, 5, 25, 6}, {177, 186, 178}, {0, 0}},
            {{0, 22, 21, 27}, {184, 183, 188}, {0, 0}},
            {{0, 22, 27, 26}, {184, 188, 187}, {0, 0}},
            {{0, 31, 26, 25}, {189, 187, 186}, {0, 0}},
            {{0, 31, 22, 26}, {189, 184, 187}, {0, 0}},
            {{0, 9, 31, 25}, {180, 189, 186}, {0, 0}},
            {{0, 9, 25, 5}, {180, 186, 177}, {0, 0}},
            {{0, 21, 19, 28}, {159, 157, 162}, {0, 0}},
            {{0, 37, 38, 43}, {170, 171, 128}, {0, 0}},
            {{0, 37, 43, 39}, {170, 128, 172}, {0, 0}},
            {{0, 39, 43, 40}, {172, 128, 173}, {0, 0}},
            {{0, 38, 37, 1}, {171, 170, 145}, {0, 0}},
            {{0, 38, 1, 0}, {171, 145, 144}, {0, 0}},
            {{0, 39, 40, 21}, {172, 173, 159}, {0, 0}},
            {{0, 20, 13, 12}, {158, 151, 150}, {0, 0}},
            {{0, 37, 2, 20}, {170, 146, 158}, {0, 0}},
            {{0, 37, 20, 1}, {170, 158, 145}, {0, 0}},
            {{0, 13, 20, 2}, {151, 158, 146}, {0, 0}},
            {{0, 28, 16, 14}, {162, 154, 152}, {0, 0}},
            {{0, 28, 14, 39}, {162, 152, 172}, {0, 0}},
            {{0, 2, 37, 14}, {146, 170, 152}, {0, 0}},
            {{0, 14, 37, 39}, {152, 170, 172}, {0, 0}},
            {{0, 13, 2, 14}, {151, 146, 152}, {0, 0}},
            {{0, 23, 30, 29}, {160, 164, 163}, {0, 0}},
            {{0, 23, 29, 8}, {160, 163, 148}, {0, 0}},
            {{0, 29, 30, 17}, {163, 164, 155}, {0, 0}},
            {{0, 34, 8, 33}, {167, 148, 166}, {0, 0}},
            {{0, 33, 8, 29}, {166, 148, 163}, {0, 0}},
            {{0, 8, 34, 23}, {148, 167, 160}, {0, 0}},
            {{0, 23, 34, 35}, {160, 167, 168}, {0, 0}},
            {{0, 34, 36, 35}, {167, 169, 168}, {0, 0}},
            {{0, 17, 30, 18}, {155, 164, 156}, {0, 0}},
            {{0, 16, 28, 35}, {154, 162, 168}, {0, 0}},
            {{0, 16, 35, 36}, {154, 168, 169}, {0, 0}},
            {{0, 13, 18, 12}, {151, 156, 150}, {0, 0}},
            {{0, 12, 18, 11}, {150, 156, 149}, {0, 0}},
            {{0, 28, 19, 32}, {162, 157, 165}, {0, 0}},
            {{0, 32, 24, 23}, {165, 161, 160}, {0, 0}},
            {{0, 30, 23, 24}, {164, 160, 161}, {0, 0}},
            {{0, 32, 23, 35}, {165, 160, 168}, {0, 0}},
            {{0, 24, 18, 30}, {161, 156, 164}, {0, 0}},
            {{0, 35, 28, 32}, {168, 162, 165}, {0, 0}},
            {{0, 18, 24, 3}, {156, 161, 147}, {0, 0}},
            {{0, 34, 33, 29}, {167, 166, 163}, {0, 0}},
            {{0, 0, 42, 44}, {144, 134, 135}, {0, 0}},
            {{0, 42, 11, 46}, {134, 149, 130}, {0, 0}},
            {{0, 43, 38, 47}, {128, 171, 129}, {0, 0}},
            {{0, 40, 43, 45}, {173, 128, 136}, {0, 0}},
            {{0, 21, 28, 39}, {159, 162, 172}, {0, 0}},
            {{0, 12, 42, 0}, {150, 134, 144}, {0, 0}},
            {{0, 12, 1, 20}, {150, 145, 158}, {0, 0}},
        },
        .prims07 = {
            {{3, 24, 9, 4}, {176, 180, 185, 175}},
            {{10, 41, 4, 7}, {179, 176, 191, 181}},
            {{10, 27, 21, 41}, {191, 183, 188, 181}},
            {{19, 22, 31, 32}, {190, 189, 184, 182}},
            {{32, 31, 9, 24}, {185, 180, 189, 190}},
            {{41, 21, 40, 11}, {149, 173, 159, 174}},
            {{17, 15, 16, 36}, {169, 154, 153, 155}},
            {{29, 17, 36, 34}, {167, 169, 155, 163}},
            {{3, 41, 11, 18}, {156, 149, 174, 147}},
            {{45, 46, 11, 40}, {173, 149, 130, 136}},
            {{44, 47, 38, 0}, {144, 171, 129, 135}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-507, -12948, 1008}, 0},
    },
    /* node 7: type 1, parent 2, next sibling -1, first child 8, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 192, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 16}, {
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
            {{0, 14, 11, 4}, {206, 203, 196}, {0, 0}},
            {{0, 11, 14, 0}, {203, 206, 192}, {0, 0}},
            {{0, 5, 16, 21}, {197, 78, 81}, {0, 0}},
            {{0, 5, 1, 0}, {197, 193, 192}, {0, 0}},
            {{0, 3, 17, 19}, {195, 79, 87}, {0, 0}},
            {{0, 18, 9, 20}, {80, 201, 88}, {0, 0}},
            {{0, 3, 19, 4}, {195, 87, 196}, {0, 0}},
            {{0, 20, 9, 10}, {88, 201, 202}, {0, 0}},
            {{0, 12, 20, 10}, {204, 88, 202}, {0, 0}},
            {{0, 4, 19, 14}, {196, 87, 206}, {0, 0}},
            {{0, 5, 14, 19}, {197, 206, 87}, {0, 0}},
            {{0, 20, 13, 15}, {88, 205, 207}, {0, 0}},
            {{0, 12, 2, 6}, {204, 194, 198}, {0, 0}},
            {{0, 0, 8, 11}, {192, 200, 203}, {0, 0}},
            {{0, 6, 13, 12}, {198, 205, 204}, {0, 0}},
            {{0, 19, 16, 5}, {87, 78, 197}, {0, 0}},
            {{0, 15, 13, 6}, {207, 205, 198}, {0, 0}},
            {{0, 6, 7, 15}, {198, 199, 207}, {0, 0}},
            {{0, 21, 15, 5}, {81, 207, 197}, {0, 0}},
            {{0, 0, 14, 5}, {192, 206, 197}, {0, 0}},
            {{0, 13, 20, 12}, {205, 88, 204}, {0, 0}},
            {{0, 11, 12, 10}, {203, 204, 202}, {0, 0}},
            {{0, 15, 21, 20}, {207, 81, 88}, {0, 0}},
            {{0, 10, 4, 11}, {202, 196, 203}, {0, 0}},
        },
        .prims07 = {
            {{2, 12, 11, 8}, {200, 203, 204, 194}},
            {{7, 1, 5, 15}, {207, 197, 193, 199}},
            {{18, 17, 3, 9}, {201, 195, 79, 80}},
            {{3, 4, 10, 9}, {201, 202, 196, 195}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-349, -8995, 24}, 0},
    },
    /* node 8: type 1, parent 7, next sibling -1, first child -1, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 42, .normal_base = 208, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 31}, {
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
        .group1 = { {{179, 188, 207, 0}, 17}, {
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
            {{0, 12, 1, 0}, {214, 209, 208}, {0, 0}},
            {{0, 41, 4, 3}, {255, 240, 239}, {0, 0}},
            {{0, 7, 6, 5}, {243, 242, 241}, {0, 0}},
            {{0, 10, 6, 7}, {245, 242, 243}, {0, 0}},
            {{0, 4, 7, 5}, {240, 243, 241}, {0, 0}},
            {{0, 9, 4, 5}, {244, 240, 241}, {0, 0}},
            {{0, 12, 42, 11}, {214, 198, 213}, {0, 0}},
            {{0, 15, 14, 13}, {217, 216, 215}, {0, 0}},
            {{0, 16, 14, 15}, {218, 216, 217}, {0, 0}},
            {{0, 18, 17, 15}, {220, 219, 217}, {0, 0}},
            {{0, 18, 15, 13}, {220, 217, 215}, {0, 0}},
            {{0, 22, 21, 19}, {248, 247, 246}, {0, 0}},
            {{0, 6, 26, 25}, {242, 251, 250}, {0, 0}},
            {{0, 6, 27, 26}, {242, 252, 251}, {0, 0}},
            {{0, 6, 10, 27}, {242, 245, 252}, {0, 0}},
            {{0, 6, 25, 5}, {242, 250, 241}, {0, 0}},
            {{0, 27, 21, 22}, {252, 247, 248}, {0, 0}},
            {{0, 26, 27, 22}, {251, 252, 248}, {0, 0}},
            {{0, 25, 26, 31}, {250, 251, 253}, {0, 0}},
            {{0, 26, 22, 31}, {251, 248, 253}, {0, 0}},
            {{0, 25, 31, 9}, {250, 253, 244}, {0, 0}},
            {{0, 5, 25, 9}, {241, 250, 244}, {0, 0}},
            {{0, 28, 19, 21}, {226, 221, 223}, {0, 0}},
            {{0, 43, 38, 37}, {192, 235, 234}, {0, 0}},
            {{0, 39, 43, 37}, {236, 192, 234}, {0, 0}},
            {{0, 40, 43, 39}, {237, 192, 236}, {0, 0}},
            {{0, 1, 37, 38}, {209, 234, 235}, {0, 0}},
            {{0, 0, 1, 38}, {208, 209, 235}, {0, 0}},
            {{0, 21, 40, 39}, {223, 237, 236}, {0, 0}},
            {{0, 20, 1, 12}, {222, 209, 214}, {0, 0}},
            {{0, 20, 2, 37}, {222, 210, 234}, {0, 0}},
            {{0, 1, 20, 37}, {209, 222, 234}, {0, 0}},
            {{0, 2, 20, 13}, {210, 222, 215}, {0, 0}},
            {{0, 14, 16, 28}, {216, 218, 226}, {0, 0}},
            {{0, 39, 14, 28}, {236, 216, 226}, {0, 0}},
            {{0, 14, 37, 2}, {216, 234, 210}, {0, 0}},
            {{0, 39, 37, 14}, {236, 234, 216}, {0, 0}},
            {{0, 14, 2, 13}, {216, 210, 215}, {0, 0}},
            {{0, 29, 30, 23}, {227, 228, 224}, {0, 0}},
            {{0, 8, 29, 23}, {212, 227, 224}, {0, 0}},
            {{0, 17, 30, 29}, {219, 228, 227}, {0, 0}},
            {{0, 33, 8, 34}, {230, 212, 231}, {0, 0}},
            {{0, 29, 8, 33}, {227, 212, 230}, {0, 0}},
            {{0, 23, 34, 8}, {224, 231, 212}, {0, 0}},
            {{0, 35, 34, 23}, {232, 231, 224}, {0, 0}},
            {{0, 35, 36, 34}, {232, 233, 231}, {0, 0}},
            {{0, 18, 30, 17}, {220, 228, 219}, {0, 0}},
            {{0, 35, 28, 16}, {232, 226, 218}, {0, 0}},
            {{0, 36, 35, 16}, {233, 232, 218}, {0, 0}},
            {{0, 12, 18, 13}, {214, 220, 215}, {0, 0}},
            {{0, 11, 18, 12}, {213, 220, 214}, {0, 0}},
            {{0, 32, 19, 28}, {229, 221, 226}, {0, 0}},
            {{0, 23, 24, 32}, {224, 225, 229}, {0, 0}},
            {{0, 24, 23, 30}, {225, 224, 228}, {0, 0}},
            {{0, 35, 23, 32}, {232, 224, 229}, {0, 0}},
            {{0, 30, 18, 24}, {228, 220, 225}, {0, 0}},
            {{0, 32, 28, 35}, {229, 226, 232}, {0, 0}},
            {{0, 3, 24, 18}, {211, 225, 220}, {0, 0}},
            {{0, 29, 33, 34}, {227, 230, 231}, {0, 0}},
            {{0, 44, 42, 0}, {199, 198, 208}, {0, 0}},
            {{0, 46, 11, 42}, {194, 213, 198}, {0, 0}},
            {{0, 47, 38, 43}, {193, 235, 192}, {0, 0}},
            {{0, 45, 43, 40}, {200, 192, 237}, {0, 0}},
            {{0, 39, 28, 21}, {236, 226, 223}, {0, 0}},
            {{0, 0, 42, 12}, {208, 198, 214}, {0, 0}},
            {{0, 12, 13, 20}, {214, 215, 222}, {0, 0}},
        },
        .prims07 = {
            {{3, 4, 9, 24}, {249, 244, 240, 239}},
            {{10, 7, 4, 41}, {255, 240, 243, 245}},
            {{10, 41, 21, 27}, {252, 247, 255, 245}},
            {{19, 32, 31, 22}, {248, 253, 254, 246}},
            {{32, 24, 9, 31}, {253, 244, 249, 254}},
            {{41, 11, 40, 21}, {223, 237, 213, 238}},
            {{17, 36, 16, 15}, {217, 218, 233, 219}},
            {{29, 34, 36, 17}, {219, 233, 231, 227}},
            {{3, 18, 11, 41}, {238, 213, 220, 211}},
            {{45, 40, 11, 46}, {194, 213, 237, 200}},
            {{44, 0, 38, 47}, {193, 235, 208, 199}},
        },
        .transform = {{-4096, 0, 0}, 0, {4096, 4096, 4096}, 0, {-507, -12948, -1055}, 0},
    },
    /* node 9: type 1, parent 1, next sibling -1, first child 10, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 11, .normal_base = 256, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 2,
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
        .group0 = { {{121, 184, 236, 0}, 3}, {
            {11, 1875, 3642, 0}, {0, 1213, 3912, 0}, {66, 3575, 1999, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {11, 1875, 3642, 0}, {0, 1213, 3912, 0}, {66, 3575, 1999, 0},
        } },
        .group2 = { {{121, 184, 236, 0}, 5}, {
            {99, 4075, 404, 0}, {0, 906, -3995, 0}, {0, 164, -4093, 0}, {66, 3575, 1999, 0},
            {0, -583, -4054, 0},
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
            {{0, 3, 11, 12}, {73, 73, 61}, {0, 0}},
            {{0, 4, 10, 8}, {264, 266, 264}, {0, 0}},
            {{0, 2, 4, 8}, {263, 264, 264}, {0, 0}},
            {{0, 1, 9, 7}, {262, 265, 265}, {0, 0}},
        },
        .prims08 = {
            {{0, 6, 5, 0}, {256, 257, 256}, {259, 260, 259}, {{238, 60}, {226, 82}, {213, 60}}, 0x00, 3},
        },
        .prims09 = {
            {{9, 6, 0, 7}, {258, 256, 256, 258}, {261, 259, 259, 261}, {{218, 5}, {213, 60}, {238, 60}, {231, 5}}, 0x00, 3, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2345, 0}, 0},
    },
    /* node 10: type 1, parent 9, next sibling 11, first child 21, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 267, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 14,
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
        .group0 = { {{121, 184, 236, 0}, 29}, {
            {-2794, 1426, -2634, 0}, {1940, 3031, 1956, 0}, {413, 3645, -1823, 0},
            {831, -2816, -2856, 0}, {3530, -1880, 885, 0}, {3986, 717, -613, 0},
            {1786, 2678, -2533, 0}, {3918, 60, -1192, 0}, {-140, 2903, -2887, 0},
            {-1824, -1372, -3401, 0}, {1408, 3843, -165, 0}, {-815, 3615, -1745, 0},
            {1159, 2212, 3247, 0}, {-918, -2243, -3302, 0}, {310, 2329, -3355, 0},
            {2643, -2852, -1287, 0}, {3860, 1187, -682, 0}, {1486, 3030, -2322, 0},
            {-679, 3089, -2603, 0}, {2694, 2370, -1976, 0}, {2089, 264, 3513, 0},
            {165, -244, 4085, 0}, {1178, 516, 3889, 0}, {3553, -2039, 4, 0},
            {1854, -2818, -2324, 0}, {2993, -133, -2794, 0}, {535, -294, -4050, 0},
            {3779, -1568, -205, 0}, {3695, -1204, 1295, 0},
        } },
        .group1 = { {{121, 184, 236, 0}, 3}, {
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
            {{0, 14, 19, 17}, {281, 286, 284}, {0, 0}},
            {{0, 36, 0, 33}, {73, 267, 257}, {0, 0}},
            {{0, 15, 3, 24}, {282, 270, 291}, {0, 0}},
            {{0, 2, 10, 11}, {269, 277, 278}, {0, 0}},
            {{0, 21, 42, 38}, {288, 264, 263}, {0, 0}},
            {{0, 21, 40, 34}, {288, 71, 266}, {0, 0}},
            {{0, 11, 8, 2}, {278, 275, 269}, {0, 0}},
            {{0, 13, 9, 36}, {280, 276, 73}, {0, 0}},
            {{0, 9, 0, 36}, {276, 267, 73}, {0, 0}},
            {{0, 35, 29, 24}, {66, 59, 291}, {0, 0}},
            {{0, 1, 20, 22}, {268, 287, 289}, {0, 0}},
            {{0, 5, 19, 25}, {272, 286, 292}, {0, 0}},
            {{0, 6, 17, 16}, {273, 284, 283}, {0, 0}},
            {{0, 23, 7, 16}, {290, 274, 283}, {0, 0}},
            {{0, 9, 3, 26}, {276, 270, 293}, {0, 0}},
            {{0, 14, 0, 9}, {281, 267, 276}, {0, 0}},
            {{0, 14, 26, 25}, {281, 293, 292}, {0, 0}},
            {{0, 11, 37, 31}, {278, 262, 265}, {0, 0}},
            {{0, 10, 2, 1}, {277, 269, 268}, {0, 0}},
            {{0, 16, 17, 19}, {283, 284, 286}, {0, 0}},
            {{0, 6, 2, 8}, {273, 269, 275}, {0, 0}},
            {{0, 8, 11, 31}, {275, 278, 265}, {0, 0}},
            {{0, 34, 42, 21}, {266, 264, 288}, {0, 0}},
            {{0, 38, 12, 21}, {263, 279, 288}, {0, 0}},
            {{0, 21, 22, 39}, {288, 289, 69}, {0, 0}},
            {{0, 0, 14, 18}, {267, 281, 285}, {0, 0}},
            {{0, 22, 21, 12}, {289, 288, 279}, {0, 0}},
            {{0, 12, 1, 22}, {279, 268, 289}, {0, 0}},
            {{0, 41, 23, 24}, {72, 290, 291}, {0, 0}},
            {{0, 3, 9, 13}, {270, 276, 280}, {0, 0}},
            {{0, 23, 39, 4}, {290, 69, 271}, {0, 0}},
            {{0, 24, 23, 15}, {291, 290, 282}, {0, 0}},
            {{0, 13, 24, 3}, {280, 291, 270}, {0, 0}},
            {{0, 32, 35, 13}, {61, 66, 280}, {0, 0}},
            {{0, 13, 36, 32}, {280, 73, 61}, {0, 0}},
            {{0, 17, 18, 14}, {284, 285, 281}, {0, 0}},
            {{0, 8, 18, 17}, {275, 285, 284}, {0, 0}},
            {{0, 17, 6, 8}, {284, 273, 275}, {0, 0}},
            {{0, 16, 7, 6}, {283, 274, 273}, {0, 0}},
            {{0, 24, 13, 35}, {291, 280, 66}, {0, 0}},
            {{0, 23, 41, 39}, {290, 72, 69}, {0, 0}},
            {{0, 19, 5, 16}, {286, 272, 283}, {0, 0}},
            {{0, 39, 40, 21}, {69, 71, 288}, {0, 0}},
            {{0, 27, 15, 23}, {294, 282, 290}, {0, 0}},
            {{0, 23, 4, 7}, {290, 271, 274}, {0, 0}},
            {{0, 16, 5, 28}, {283, 272, 295}, {0, 0}},
            {{0, 24, 29, 41}, {291, 59, 72}, {0, 0}},
            {{0, 1, 12, 10}, {268, 279, 277}, {0, 0}},
            {{0, 26, 14, 9}, {293, 281, 276}, {0, 0}},
            {{0, 3, 15, 25}, {270, 282, 292}, {0, 0}},
            {{0, 25, 15, 27}, {292, 282, 294}, {0, 0}},
            {{0, 25, 26, 3}, {292, 293, 270}, {0, 0}},
            {{0, 25, 19, 14}, {292, 286, 281}, {0, 0}},
            {{0, 27, 5, 25}, {294, 272, 292}, {0, 0}},
            {{0, 28, 5, 27}, {295, 272, 294}, {0, 0}},
            {{0, 27, 23, 28}, {294, 290, 295}, {0, 0}},
            {{0, 28, 23, 16}, {295, 290, 283}, {0, 0}},
        },
        .prims07 = {
            {{20, 4, 39, 22}, {289, 69, 271, 287}},
        },
        .prims08 = {
            {{0, 0, 30, 33}, {296, 256, 257}, {299, 259, 260}, {{240, 82}, {239, 59}, {221, 82}}, 0x00, 3},
            {{0, 30, 18, 8}, {256, 298, 297}, {259, 301, 300}, {{239, 59}, {255, 46}, {255, 0}}, 0x00, 3},
            {{0, 8, 31, 30}, {297, 265, 256}, {300, 261, 259}, {{255, 0}, {232, 5}, {239, 59}}, 0x00, 3},
            {{0, 18, 30, 0}, {298, 256, 296}, {301, 259, 299}, {{255, 46}, {239, 59}, {240, 82}}, 0x00, 3},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 1911, 0}, 0},
    },
    /* node 11: type 1, parent 9, next sibling 12, first child 18, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 302, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 14,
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
        .group0 = { {{121, 184, 236, 0}, 29}, {
            {-2747, 1427, 2683, 0}, {1986, 3061, -1860, 0}, {476, 3639, 1819, 0},
            {838, -2847, 2823, 0}, {3631, -1863, -347, 0}, {3982, 720, 632, 0},
            {1627, 2557, 2755, 0}, {3888, 23, 1289, 0}, {22, 2918, 2874, 0},
            {-1864, -1387, 3373, 0}, {1436, 3832, 174, 0}, {-652, 3644, 1752, 0},
            {1187, 2281, -3188, 0}, {3566, -2016, 22, 0}, {336, 2372, 3323, 0},
            {2676, -2847, 1228, 0}, {3783, 1210, 1001, 0}, {1332, 3051, 2386, 0},
            {-509, 3112, 2614, 0}, {2641, 2478, 1914, 0}, {2462, -375, -3252, 0},
            {149, -198, -4088, 0}, {973, 636, -3928, 0}, {-955, -2274, 3270, 0},
            {1847, -2855, 2283, 0}, {556, -294, 4047, 0}, {3047, -123, 2735, 0},
            {3826, -1456, 141, 0}, {3782, -1103, -1121, 0},
        } },
        .group1 = { {{121, 184, 236, 0}, 3}, {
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
            {{0, 14, 18, 17}, {316, 320, 319}, {0, 0}},
            {{0, 33, 0, 36}, {257, 302, 73}, {0, 0}},
            {{0, 41, 29, 24}, {74, 60, 326}, {0, 0}},
            {{0, 11, 10, 2}, {313, 312, 304}, {0, 0}},
            {{0, 38, 42, 21}, {263, 264, 323}, {0, 0}},
            {{0, 8, 6, 17}, {310, 308, 319}, {0, 0}},
            {{0, 34, 40, 21}, {266, 71, 323}, {0, 0}},
            {{0, 13, 7, 4}, {315, 309, 306}, {0, 0}},
            {{0, 2, 8, 11}, {304, 310, 313}, {0, 0}},
            {{0, 23, 35, 32}, {325, 67, 73}, {0, 0}},
            {{0, 36, 0, 9}, {73, 302, 311}, {0, 0}},
            {{0, 24, 29, 35}, {326, 60, 67}, {0, 0}},
            {{0, 24, 3, 15}, {326, 305, 317}, {0, 0}},
            {{0, 26, 19, 5}, {328, 321, 307}, {0, 0}},
            {{0, 16, 17, 6}, {318, 319, 308}, {0, 0}},
            {{0, 13, 15, 27}, {315, 317, 329}, {0, 0}},
            {{0, 25, 3, 9}, {327, 305, 311}, {0, 0}},
            {{0, 9, 0, 14}, {311, 302, 316}, {0, 0}},
            {{0, 14, 19, 26}, {316, 321, 328}, {0, 0}},
            {{0, 31, 37, 11}, {265, 262, 313}, {0, 0}},
            {{0, 10, 12, 1}, {312, 314, 303}, {0, 0}},
            {{0, 19, 17, 16}, {321, 319, 318}, {0, 0}},
            {{0, 6, 8, 2}, {308, 310, 304}, {0, 0}},
            {{0, 31, 11, 8}, {265, 313, 310}, {0, 0}},
            {{0, 20, 22, 39}, {322, 324, 70}, {0, 0}},
            {{0, 22, 20, 1}, {324, 322, 303}, {0, 0}},
            {{0, 21, 42, 34}, {323, 264, 266}, {0, 0}},
            {{0, 21, 40, 39}, {323, 71, 70}, {0, 0}},
            {{0, 18, 14, 0}, {320, 316, 302}, {0, 0}},
            {{0, 22, 1, 12}, {324, 303, 314}, {0, 0}},
            {{0, 12, 38, 21}, {314, 263, 323}, {0, 0}},
            {{0, 12, 21, 22}, {314, 323, 324}, {0, 0}},
            {{0, 39, 4, 20}, {70, 306, 322}, {0, 0}},
            {{0, 39, 22, 21}, {70, 324, 323}, {0, 0}},
            {{0, 23, 9, 3}, {325, 311, 305}, {0, 0}},
            {{0, 24, 15, 13}, {326, 317, 315}, {0, 0}},
            {{0, 39, 41, 13}, {70, 74, 315}, {0, 0}},
            {{0, 3, 24, 23}, {305, 326, 325}, {0, 0}},
            {{0, 36, 9, 23}, {73, 311, 325}, {0, 0}},
            {{0, 32, 36, 23}, {73, 73, 325}, {0, 0}},
            {{0, 17, 19, 14}, {319, 321, 316}, {0, 0}},
            {{0, 17, 18, 8}, {319, 320, 310}, {0, 0}},
            {{0, 6, 7, 16}, {308, 309, 318}, {0, 0}},
            {{0, 35, 23, 24}, {67, 325, 326}, {0, 0}},
            {{0, 16, 5, 19}, {318, 307, 321}, {0, 0}},
            {{0, 16, 7, 13}, {318, 309, 315}, {0, 0}},
            {{0, 28, 5, 16}, {330, 307, 318}, {0, 0}},
            {{0, 4, 39, 13}, {306, 70, 315}, {0, 0}},
            {{0, 24, 13, 41}, {326, 315, 74}, {0, 0}},
            {{0, 1, 2, 10}, {303, 304, 312}, {0, 0}},
            {{0, 26, 15, 3}, {328, 317, 305}, {0, 0}},
            {{0, 27, 15, 26}, {329, 317, 328}, {0, 0}},
            {{0, 9, 14, 25}, {311, 316, 327}, {0, 0}},
            {{0, 3, 25, 26}, {305, 327, 328}, {0, 0}},
            {{0, 26, 25, 14}, {328, 327, 316}, {0, 0}},
            {{0, 26, 5, 27}, {328, 307, 329}, {0, 0}},
            {{0, 27, 5, 28}, {329, 307, 330}, {0, 0}},
            {{0, 28, 13, 27}, {330, 315, 329}, {0, 0}},
            {{0, 16, 13, 28}, {318, 315, 330}, {0, 0}},
        },
        .prims08 = {
            {{0, 33, 30, 0}, {257, 256, 331}, {260, 259, 334}, {{221, 82}, {239, 59}, {240, 82}}, 0x00, 3},
            {{0, 8, 18, 30}, {332, 333, 256}, {335, 336, 259}, {{255, 0}, {255, 48}, {239, 59}}, 0x00, 3},
            {{0, 30, 31, 8}, {256, 265, 332}, {259, 261, 335}, {{239, 59}, {233, 5}, {255, 0}}, 0x00, 3},
            {{0, 0, 30, 18}, {331, 256, 333}, {334, 259, 336}, {{240, 82}, {239, 59}, {255, 48}}, 0x00, 3},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1911, 0}, 0},
    },
    /* node 12: type 1, parent 9, next sibling -1, first child 13, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 337, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 8,
            .prim_count = {[6] = 18, [7] = 4},
            .bbox = {
                {-1372, -949, -1074, 0}, {1372, 2221, 828, 0}, {-1546, -949, 598, 0},
                {-1269, -949, -1270, 0}, {1140, -949, 996, 0}, {-1546, 2221, 598, 0},
            },
        },
        .vertices = {
            {-1249, 1514, -176, 0}, {-576, 948, 664, 0}, {-707, 2198, -865, 0},
            {1253, 1561, -176, 0}, {576, 948, 664, 0}, {713, 2222, -864, 0}, {-695, 457, 650, 0},
            {694, 457, 650, 0}, {1269, 781, -388, 0}, {727, 988, -975, 0}, {-728, 988, -975, 0},
            {-1270, 781, -453, 0},
        },
        .group0 = { {{237, 167, 138, 0}, 12}, {
            {-4069, 450, -146, 0}, {-1607, 283, 3757, 0}, {-1879, 360, -3622, 0},
            {4077, 381, -86, 0}, {1590, 279, 3765, 0}, {1871, 348, -3627, 0}, {-2345, 76, 3357, 0},
            {2315, 75, 3379, 0}, {4037, 563, -399, 0}, {2159, 742, -3401, 0},
            {-2103, 796, -3424, 0}, {-4011, 645, -526, 0},
        } },
        .group1 = { {{121, 184, 236, 0}, 6}, {
            {-2345, 76, 3357, 0}, {2315, 75, 3379, 0}, {4037, 563, -399, 0}, {2159, 742, -3401, 0},
            {-2103, 796, -3424, 0}, {-4011, 645, -526, 0},
        } },
        .group2 = { {{182, 144, 0, 0}, 2}, {
            {-1879, 360, -3622, 0}, {1871, 348, -3627, 0},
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
            {{0, 3, 8, 7}, {340, 345, 344}, {0, 0}},
            {{0, 9, 17, 15}, {352, 314, 312}, {0, 0}},
            {{0, 10, 2, 0}, {347, 339, 337}, {0, 0}},
            {{0, 6, 11, 0}, {343, 348, 337}, {0, 0}},
            {{0, 18, 13, 6}, {262, 278, 349}, {0, 0}},
            {{0, 7, 16, 18}, {350, 313, 262}, {0, 0}},
            {{0, 18, 6, 7}, {262, 349, 350}, {0, 0}},
            {{0, 3, 5, 9}, {340, 342, 346}, {0, 0}},
            {{0, 19, 17, 9}, {263, 314, 352}, {0, 0}},
            {{0, 12, 14, 10}, {277, 279, 353}, {0, 0}},
            {{0, 10, 14, 19}, {353, 279, 263}, {0, 0}},
            {{0, 19, 9, 10}, {263, 352, 353}, {0, 0}},
            {{0, 15, 8, 9}, {312, 351, 352}, {0, 0}},
            {{0, 10, 11, 12}, {353, 354, 277}, {0, 0}},
            {{0, 0, 11, 10}, {337, 348, 347}, {0, 0}},
            {{0, 9, 8, 3}, {346, 345, 340}, {0, 0}},
            {{0, 0, 1, 6}, {337, 338, 343}, {0, 0}},
            {{0, 7, 4, 3}, {344, 341, 340}, {0, 0}},
        },
        .prims07 = {
            {{2, 10, 9, 5}, {342, 346, 347, 339}},
            {{4, 7, 6, 1}, {338, 343, 344, 341}},
            {{12, 11, 6, 13}, {278, 349, 354, 277}},
            {{15, 16, 7, 8}, {351, 350, 313, 312}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4210, -935}, 0},
    },
    /* node 13: type 1, parent 12, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 148, .normal_base = 357, .group_count_a = 11, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 6,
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
            {{0, 57, 33, 83}, {369, 363, 373}, {0, 0}},
            {{0, 51, 133, 111}, {397, 432, 428}, {0, 0}},
            {{0, 18, 112, 134}, {384, 429, 433}, {0, 0}},
            {{0, 102, 14, 105}, {478, 444, 481}, {0, 0}},
            {{0, 84, 6, 5}, {413, 379, 378}, {0, 0}},
            {{0, 104, 50, 128}, {480, 461, 498}, {0, 0}},
            {{0, 53, 56, 108}, {463, 465, 484}, {0, 0}},
            {{0, 53, 54, 56}, {463, 464, 465}, {0, 0}},
            {{0, 39, 67, 100}, {393, 405, 426}, {0, 0}},
            {{0, 138, 2, 88}, {434, 377, 417}, {0, 0}},
            {{0, 57, 83, 51}, {369, 373, 368}, {0, 0}},
            {{0, 131, 151, 152}, {501, 340, 341}, {0, 0}},
            {{0, 140, 17, 134}, {507, 446, 503}, {0, 0}},
            {{0, 78, 45, 137}, {471, 459, 506}, {0, 0}},
            {{0, 72, 87, 64}, {409, 416, 402}, {0, 0}},
            {{0, 64, 65, 75}, {402, 403, 411}, {0, 0}},
            {{0, 5, 85, 84}, {378, 414, 413}, {0, 0}},
            {{0, 71, 34, 47}, {408, 390, 395}, {0, 0}},
            {{0, 10, 24, 107}, {443, 450, 483}, {0, 0}},
            {{0, 121, 8, 120}, {491, 441, 490}, {0, 0}},
            {{0, 72, 139, 138}, {409, 435, 434}, {0, 0}},
            {{0, 6, 76, 68}, {379, 412, 406}, {0, 0}},
            {{0, 129, 143, 127}, {499, 510, 497}, {0, 0}},
            {{0, 120, 8, 7}, {490, 441, 440}, {0, 0}},
            {{0, 24, 10, 7}, {450, 443, 440}, {0, 0}},
            {{0, 133, 51, 141}, {502, 462, 508}, {0, 0}},
            {{0, 34, 73, 139}, {390, 410, 435}, {0, 0}},
            {{0, 135, 98, 127}, {504, 476, 497}, {0, 0}},
            {{0, 2, 1, 12}, {377, 376, 380}, {0, 0}},
            {{0, 13, 3, 0}, {361, 358, 357}, {0, 0}},
            {{0, 1, 13, 12}, {376, 381, 380}, {0, 0}},
            {{0, 46, 34, 35}, {394, 390, 391}, {0, 0}},
            {{0, 12, 82, 17}, {360, 372, 362}, {0, 0}},
            {{0, 51, 83, 46}, {368, 373, 366}, {0, 0}},
            {{0, 84, 85, 38}, {413, 414, 392}, {0, 0}},
            {{0, 130, 45, 78}, {500, 459, 471}, {0, 0}},
            {{0, 4, 126, 8}, {439, 496, 441}, {0, 0}},
            {{0, 72, 88, 28}, {409, 417, 386}, {0, 0}},
            {{0, 48, 106, 110}, {460, 482, 486}, {0, 0}},
            {{0, 60, 108, 124}, {466, 484, 494}, {0, 0}},
            {{0, 138, 139, 73}, {434, 435, 410}, {0, 0}},
            {{0, 1, 73, 71}, {376, 410, 408}, {0, 0}},
            {{0, 102, 24, 8}, {478, 450, 441}, {0, 0}},
            {{0, 109, 105, 14}, {485, 481, 444}, {0, 0}},
            {{0, 0, 3, 5}, {357, 358, 359}, {0, 0}},
            {{0, 28, 88, 86}, {386, 417, 415}, {0, 0}},
            {{0, 6, 101, 69}, {379, 427, 407}, {0, 0}},
            {{0, 0, 12, 13}, {357, 360, 361}, {0, 0}},
            {{0, 82, 0, 113}, {372, 357, 375}, {0, 0}},
            {{0, 140, 86, 12}, {436, 415, 380}, {0, 0}},
            {{0, 12, 86, 2}, {380, 415, 377}, {0, 0}},
            {{0, 16, 127, 149}, {445, 497, 338}, {0, 0}},
            {{0, 76, 6, 84}, {412, 379, 413}, {0, 0}},
            {{0, 144, 149, 127}, {511, 338, 497}, {0, 0}},
            {{0, 63, 18, 69}, {401, 384, 407}, {0, 0}},
            {{0, 3, 70, 85}, {358, 370, 374}, {0, 0}},
            {{0, 69, 101, 90}, {407, 427, 419}, {0, 0}},
            {{0, 127, 16, 135}, {497, 445, 504}, {0, 0}},
            {{0, 69, 18, 113}, {407, 384, 430}, {0, 0}},
            {{0, 89, 101, 68}, {418, 427, 406}, {0, 0}},
            {{0, 97, 39, 76}, {425, 393, 412}, {0, 0}},
            {{0, 36, 38, 85}, {364, 365, 374}, {0, 0}},
            {{0, 135, 134, 112}, {504, 503, 488}, {0, 0}},
            {{0, 104, 42, 111}, {480, 457, 487}, {0, 0}},
            {{0, 68, 101, 6}, {406, 427, 379}, {0, 0}},
            {{0, 77, 143, 129}, {470, 510, 499}, {0, 0}},
            {{0, 71, 70, 3}, {371, 370, 358}, {0, 0}},
            {{0, 113, 6, 69}, {430, 379, 407}, {0, 0}},
            {{0, 12, 0, 82}, {360, 357, 372}, {0, 0}},
            {{0, 86, 88, 2}, {415, 417, 377}, {0, 0}},
            {{0, 71, 13, 1}, {408, 381, 376}, {0, 0}},
            {{0, 35, 32, 75}, {391, 389, 411}, {0, 0}},
            {{0, 83, 33, 46}, {373, 363, 366}, {0, 0}},
            {{0, 36, 70, 71}, {364, 370, 371}, {0, 0}},
            {{0, 33, 57, 38}, {363, 369, 365}, {0, 0}},
            {{0, 46, 75, 141}, {394, 411, 437}, {0, 0}},
            {{0, 35, 75, 46}, {391, 411, 394}, {0, 0}},
            {{0, 103, 48, 125}, {479, 460, 495}, {0, 0}},
            {{0, 52, 57, 51}, {398, 399, 397}, {0, 0}},
            {{0, 126, 14, 102}, {496, 444, 478}, {0, 0}},
            {{0, 102, 8, 126}, {478, 441, 496}, {0, 0}},
            {{0, 125, 41, 103}, {495, 456, 479}, {0, 0}},
            {{0, 40, 43, 60}, {455, 458, 466}, {0, 0}},
            {{0, 108, 60, 43}, {484, 466, 458}, {0, 0}},
            {{0, 46, 47, 34}, {394, 395, 390}, {0, 0}},
            {{0, 98, 9, 14}, {476, 442, 444}, {0, 0}},
            {{0, 16, 134, 135}, {445, 503, 504}, {0, 0}},
            {{0, 47, 46, 33}, {367, 366, 363}, {0, 0}},
            {{0, 57, 52, 39}, {399, 398, 393}, {0, 0}},
            {{0, 110, 42, 48}, {486, 457, 460}, {0, 0}},
            {{0, 103, 41, 60}, {479, 456, 466}, {0, 0}},
            {{0, 73, 1, 138}, {410, 376, 434}, {0, 0}},
            {{0, 71, 73, 34}, {408, 410, 390}, {0, 0}},
            {{0, 123, 107, 24}, {493, 483, 450}, {0, 0}},
            {{0, 139, 72, 32}, {435, 409, 389}, {0, 0}},
            {{0, 41, 125, 37}, {456, 495, 454}, {0, 0}},
            {{0, 33, 36, 47}, {363, 364, 367}, {0, 0}},
            {{0, 119, 41, 122}, {489, 456, 492}, {0, 0}},
            {{0, 139, 32, 35}, {435, 389, 391}, {0, 0}},
            {{0, 107, 22, 19}, {483, 449, 447}, {0, 0}},
            {{0, 22, 20, 19}, {449, 448, 447}, {0, 0}},
            {{0, 31, 4, 74}, {453, 439, 469}, {0, 0}},
            {{0, 74, 37, 31}, {469, 454, 453}, {0, 0}},
            {{0, 100, 76, 39}, {426, 412, 393}, {0, 0}},
            {{0, 132, 67, 59}, {431, 405, 400}, {0, 0}},
            {{0, 100, 67, 132}, {426, 405, 431}, {0, 0}},
            {{0, 48, 42, 99}, {460, 457, 477}, {0, 0}},
            {{0, 64, 32, 72}, {402, 389, 409}, {0, 0}},
            {{0, 28, 87, 72}, {386, 416, 409}, {0, 0}},
            {{0, 128, 99, 104}, {498, 477, 480}, {0, 0}},
            {{0, 24, 102, 123}, {450, 478, 493}, {0, 0}},
            {{0, 124, 103, 60}, {494, 479, 466}, {0, 0}},
            {{0, 14, 126, 98}, {444, 496, 476}, {0, 0}},
            {{0, 15, 153, 66}, {382, 356, 404}, {0, 0}},
            {{0, 104, 133, 50}, {480, 502, 461}, {0, 0}},
            {{0, 148, 150, 30}, {337, 339, 452}, {0, 0}},
            {{0, 30, 150, 49}, {388, 355, 396}, {0, 0}},
            {{0, 94, 66, 133}, {474, 468, 502}, {0, 0}},
            {{0, 94, 65, 15}, {422, 403, 382}, {0, 0}},
            {{0, 65, 94, 141}, {403, 422, 437}, {0, 0}},
            {{0, 92, 134, 30}, {472, 503, 452}, {0, 0}},
            {{0, 49, 29, 92}, {396, 387, 420}, {0, 0}},
            {{0, 140, 92, 29}, {436, 420, 387}, {0, 0}},
            {{0, 95, 51, 46}, {423, 397, 394}, {0, 0}},
            {{0, 12, 17, 93}, {380, 383, 421}, {0, 0}},
            {{0, 46, 141, 95}, {394, 437, 423}, {0, 0}},
            {{0, 93, 140, 12}, {421, 436, 380}, {0, 0}},
            {{0, 29, 86, 140}, {387, 415, 436}, {0, 0}},
            {{0, 141, 75, 65}, {437, 411, 403}, {0, 0}},
            {{0, 92, 30, 49}, {420, 388, 396}, {0, 0}},
            {{0, 15, 66, 94}, {382, 404, 422}, {0, 0}},
            {{0, 75, 32, 64}, {411, 389, 402}, {0, 0}},
            {{0, 86, 29, 28}, {415, 387, 386}, {0, 0}},
            {{0, 1, 2, 138}, {376, 377, 434}, {0, 0}},
            {{0, 141, 51, 95}, {508, 462, 475}, {0, 0}},
            {{0, 139, 35, 34}, {435, 391, 390}, {0, 0}},
            {{0, 93, 17, 140}, {473, 446, 507}, {0, 0}},
            {{0, 141, 94, 133}, {508, 474, 502}, {0, 0}},
            {{0, 134, 92, 140}, {503, 472, 507}, {0, 0}},
            {{0, 149, 148, 136}, {338, 337, 505}, {0, 0}},
            {{0, 152, 128, 50}, {341, 498, 461}, {0, 0}},
            {{0, 63, 69, 90}, {401, 407, 419}, {0, 0}},
            {{0, 27, 52, 111}, {385, 398, 428}, {0, 0}},
            {{0, 112, 18, 63}, {429, 384, 401}, {0, 0}},
            {{0, 102, 105, 123}, {478, 481, 493}, {0, 0}},
            {{0, 113, 17, 82}, {375, 362, 372}, {0, 0}},
            {{0, 17, 113, 18}, {383, 430, 384}, {0, 0}},
            {{0, 112, 63, 109}, {488, 467, 485}, {0, 0}},
            {{0, 57, 39, 97}, {399, 393, 425}, {0, 0}},
            {{0, 110, 27, 111}, {486, 451, 487}, {0, 0}},
            {{0, 9, 98, 135}, {442, 476, 504}, {0, 0}},
            {{0, 104, 99, 42}, {480, 477, 457}, {0, 0}},
            {{0, 9, 112, 109}, {442, 488, 485}, {0, 0}},
            {{0, 110, 111, 42}, {486, 487, 457}, {0, 0}},
            {{0, 68, 59, 146}, {406, 400, 438}, {0, 0}},
            {{0, 84, 38, 97}, {413, 392, 425}, {0, 0}},
            {{0, 96, 59, 39}, {424, 400, 393}, {0, 0}},
            {{0, 96, 52, 27}, {424, 398, 385}, {0, 0}},
            {{0, 39, 52, 96}, {393, 398, 424}, {0, 0}},
            {{0, 39, 59, 67}, {393, 400, 405}, {0, 0}},
            {{0, 7, 8, 24}, {440, 441, 450}, {0, 0}},
            {{0, 60, 41, 40}, {466, 456, 455}, {0, 0}},
            {{0, 107, 19, 10}, {483, 447, 443}, {0, 0}},
            {{0, 43, 53, 108}, {458, 463, 484}, {0, 0}},
            {{0, 99, 125, 48}, {477, 495, 460}, {0, 0}},
            {{0, 103, 124, 106}, {479, 494, 482}, {0, 0}},
            {{0, 85, 5, 3}, {374, 359, 358}, {0, 0}},
            {{0, 85, 70, 36}, {374, 370, 364}, {0, 0}},
            {{0, 5, 113, 0}, {359, 375, 357}, {0, 0}},
            {{0, 38, 36, 33}, {365, 364, 363}, {0, 0}},
            {{0, 71, 47, 36}, {371, 367, 364}, {0, 0}},
            {{0, 3, 13, 71}, {358, 361, 371}, {0, 0}},
            {{0, 113, 5, 6}, {430, 378, 379}, {0, 0}},
            {{0, 51, 111, 52}, {397, 428, 398}, {0, 0}},
            {{0, 97, 38, 57}, {425, 392, 399}, {0, 0}},
            {{0, 76, 84, 97}, {412, 413, 425}, {0, 0}},
            {{0, 40, 41, 119}, {455, 456, 489}, {0, 0}},
            {{0, 74, 120, 119}, {469, 490, 489}, {0, 0}},
            {{0, 120, 74, 121}, {490, 469, 491}, {0, 0}},
            {{0, 122, 74, 119}, {492, 469, 489}, {0, 0}},
            {{0, 129, 98, 126}, {499, 476, 496}, {0, 0}},
            {{0, 130, 99, 128}, {500, 477, 498}, {0, 0}},
            {{0, 127, 98, 129}, {497, 476, 499}, {0, 0}},
            {{0, 125, 99, 130}, {495, 477, 500}, {0, 0}},
            {{0, 128, 45, 130}, {498, 459, 500}, {0, 0}},
            {{0, 147, 54, 53}, {513, 464, 463}, {0, 0}},
            {{0, 68, 76, 100}, {406, 412, 426}, {0, 0}},
            {{0, 100, 132, 68}, {426, 431, 406}, {0, 0}},
            {{0, 134, 17, 18}, {433, 383, 384}, {0, 0}},
            {{0, 14, 9, 109}, {444, 442, 485}, {0, 0}},
            {{0, 136, 148, 30}, {505, 337, 452}, {0, 0}},
            {{0, 152, 50, 131}, {341, 461, 501}, {0, 0}},
            {{0, 136, 16, 149}, {505, 445, 338}, {0, 0}},
            {{0, 145, 144, 137}, {512, 511, 506}, {0, 0}},
            {{0, 137, 142, 78}, {506, 509, 471}, {0, 0}},
            {{0, 77, 142, 137}, {470, 509, 506}, {0, 0}},
            {{0, 66, 153, 151}, {468, 342, 340}, {0, 0}},
            {{0, 151, 131, 66}, {340, 501, 468}, {0, 0}},
            {{0, 88, 72, 138}, {417, 409, 434}, {0, 0}},
            {{0, 111, 133, 104}, {487, 502, 480}, {0, 0}},
            {{0, 112, 9, 135}, {488, 442, 504}, {0, 0}},
            {{0, 106, 48, 103}, {482, 460, 479}, {0, 0}},
            {{0, 78, 125, 130}, {471, 495, 500}, {0, 0}},
            {{0, 129, 126, 77}, {499, 496, 470}, {0, 0}},
            {{0, 137, 143, 77}, {506, 510, 470}, {0, 0}},
            {{0, 145, 45, 128}, {512, 459, 498}, {0, 0}},
            {{0, 137, 45, 145}, {506, 459, 512}, {0, 0}},
            {{0, 128, 152, 145}, {498, 341, 512}, {0, 0}},
            {{0, 144, 127, 143}, {511, 497, 510}, {0, 0}},
            {{0, 144, 143, 137}, {511, 510, 506}, {0, 0}},
            {{0, 146, 89, 68}, {438, 418, 406}, {0, 0}},
            {{0, 59, 68, 132}, {400, 406, 431}, {0, 0}},
            {{0, 19, 20, 147}, {447, 448, 513}, {0, 0}},
            {{0, 53, 19, 147}, {463, 447, 513}, {0, 0}},
        },
        .prims07 = {
            {{40, 7, 10, 43}, {458, 443, 440, 455}},
            {{145, 152, 149, 144}, {511, 338, 341, 512}},
            {{122, 41, 37, 74}, {469, 454, 456, 492}},
            {{121, 74, 4, 8}, {441, 439, 469, 491}},
            {{120, 7, 40, 119}, {489, 455, 440, 490}},
            {{53, 43, 10, 19}, {447, 443, 458, 463}},
            {{50, 133, 66, 131}, {501, 468, 502, 461}},
            {{16, 136, 30, 134}, {503, 452, 505, 445}},
        },
        .prims08 = {
            {{0, 79, 114, 91}, {521, 523, 522}, {534, 536, 535}, {{144, 60}, {134, 50}, {153, 50}}, 0x20, 1},
            {{0, 58, 110, 118}, {550, 561, 565}, {578, 589, 593}, {{22, 32}, {7, 63}, {29, 42}}, 0x20, 2},
            {{0, 54, 55, 61}, {547, 548, 551}, {575, 576, 579}, {{77, 41}, {55, 31}, {51, 35}}, 0x20, 2},
            {{0, 108, 56, 81}, {559, 549, 555}, {587, 577, 583}, {{86, 79}, {89, 52}, {52, 57}}, 0x20, 2},
            {{0, 110, 106, 62}, {561, 557, 552}, {589, 585, 580}, {{7, 63}, {32, 76}, {30, 57}}, 0x20, 2},
            {{0, 105, 26, 80}, {556, 545, 554}, {584, 573, 582}, {{32, 76}, {30, 57}, {52, 57}}, 0x20, 2},
            {{0, 110, 58, 27}, {561, 550, 546}, {589, 578, 574}, {{7, 63}, {22, 32}, {1, 35}}, 0x20, 2},
            {{0, 106, 124, 81}, {557, 567, 555}, {585, 595, 583}, {{32, 76}, {55, 78}, {52, 57}}, 0x20, 2},
            {{0, 125, 78, 44}, {524, 520, 518}, {537, 533, 531}, {{101, 40}, {125, 69}, {127, 59}}, 0x20, 1},
            {{0, 81, 56, 115}, {555, 549, 562}, {583, 577, 590}, {{52, 57}, {89, 52}, {74, 43}}, 0x20, 2},
            {{0, 23, 90, 101}, {598, 601, 602}, {607, 610, 611}, {{169, 213}, {154, 186}, {171, 144}}, 0x00, 0},
            {{0, 58, 55, 59}, {617, 616, 618}, {625, 624, 626}, {{166, 216}, {194, 216}, {194, 168}}, 0x00, 0},
            {{0, 80, 26, 25}, {554, 545, 544}, {582, 573, 572}, {{52, 57}, {30, 57}, {51, 35}}, 0x20, 2},
            {{0, 114, 4, 31}, {523, 514, 516}, {536, 527, 529}, {{134, 50}, {130, 35}, {144, 37}}, 0x20, 1},
            {{0, 79, 11, 114}, {521, 515, 523}, {534, 528, 536}, {{144, 60}, {127, 59}, {134, 50}}, 0x20, 1},
            {{0, 31, 37, 91}, {516, 517, 522}, {529, 530, 535}, {{144, 37}, {130, 35}, {134, 50}}, 0x20, 1},
            {{0, 80, 22, 107}, {554, 542, 558}, {582, 570, 586}, {{52, 57}, {89, 52}, {86, 79}}, 0x20, 2},
            {{0, 89, 21, 23}, {600, 597, 598}, {609, 606, 607}, {{212, 152}, {197, 211}, {169, 213}}, 0x00, 0},
            {{0, 117, 109, 23}, {564, 560, 543}, {592, 588, 571}, {{29, 42}, {7, 63}, {22, 32}}, 0x20, 2},
            {{0, 23, 101, 89}, {598, 602, 600}, {607, 611, 609}, {{169, 213}, {171, 144}, {212, 152}}, 0x00, 0},
            {{0, 20, 22, 116}, {540, 542, 563}, {568, 570, 591}, {{89, 53}, {77, 41}, {74, 43}}, 0x20, 2},
            {{0, 105, 109, 26}, {556, 560, 545}, {584, 588, 573}, {{32, 76}, {7, 63}, {30, 57}}, 0x20, 2},
            {{0, 26, 109, 117}, {545, 560, 564}, {573, 588, 592}, {{30, 57}, {7, 63}, {29, 42}}, 0x20, 2},
            {{0, 4, 114, 126}, {514, 523, 525}, {527, 536, 538}, {{130, 35}, {134, 50}, {101, 40}}, 0x20, 1},
            {{0, 118, 110, 62}, {565, 561, 552}, {593, 589, 580}, {{29, 42}, {7, 63}, {30, 57}}, 0x20, 2},
            {{0, 115, 56, 54}, {562, 549, 547}, {590, 577, 575}, {{89, 53}, {77, 41}, {74, 43}}, 0x20, 2},
            {{0, 61, 62, 81}, {551, 552, 555}, {579, 580, 583}, {{51, 35}, {30, 57}, {52, 57}}, 0x20, 2},
            {{0, 63, 23, 109}, {553, 543, 560}, {581, 571, 588}, {{1, 35}, {22, 32}, {7, 63}}, 0x20, 2},
            {{0, 25, 21, 20}, {544, 541, 540}, {572, 569, 568}, {{51, 35}, {55, 31}, {77, 41}}, 0x20, 2},
            {{0, 23, 21, 25}, {543, 541, 544}, {571, 569, 572}, {{22, 32}, {55, 31}, {51, 35}}, 0x20, 2},
            {{0, 116, 22, 80}, {563, 542, 554}, {591, 570, 582}, {{74, 43}, {89, 52}, {52, 57}}, 0x20, 2},
            {{0, 125, 91, 37}, {524, 522, 517}, {537, 535, 530}, {{101, 40}, {134, 50}, {130, 35}}, 0x20, 1},
            {{0, 91, 44, 79}, {522, 518, 521}, {535, 531, 534}, {{134, 50}, {127, 59}, {144, 60}}, 0x20, 1},
            {{0, 11, 126, 114}, {515, 525, 523}, {528, 538, 536}, {{127, 59}, {101, 40}, {134, 50}}, 0x20, 1},
            {{0, 91, 125, 44}, {522, 524, 518}, {535, 537, 531}, {{134, 50}, {101, 40}, {127, 59}}, 0x20, 1},
            {{0, 11, 77, 126}, {515, 519, 525}, {528, 532, 538}, {{127, 59}, {125, 69}, {101, 40}}, 0x20, 1},
            {{0, 91, 114, 31}, {522, 523, 516}, {535, 536, 529}, {{153, 50}, {134, 50}, {144, 37}}, 0x20, 1},
            {{0, 27, 58, 96}, {614, 617, 619}, {622, 625, 627}, {{143, 206}, {166, 216}, {166, 182}}, 0x00, 0},
            {{0, 61, 55, 58}, {551, 548, 550}, {579, 576, 578}, {{51, 35}, {55, 31}, {22, 32}}, 0x20, 2},
            {{0, 90, 23, 63}, {601, 598, 599}, {610, 607, 608}, {{154, 186}, {169, 213}, {149, 214}}, 0x00, 0},
            {{0, 59, 96, 58}, {618, 619, 617}, {626, 627, 625}, {{194, 168}, {166, 182}, {166, 216}}, 0x00, 0},
            {{0, 116, 25, 20}, {563, 544, 540}, {591, 572, 568}, {{74, 43}, {51, 35}, {77, 41}}, 0x20, 2},
            {{0, 54, 61, 115}, {547, 551, 562}, {575, 579, 590}, {{77, 41}, {51, 35}, {74, 43}}, 0x20, 2},
            {{0, 80, 25, 116}, {554, 544, 563}, {582, 572, 591}, {{52, 57}, {51, 35}, {74, 43}}, 0x20, 2},
            {{0, 115, 61, 81}, {562, 551, 555}, {590, 579, 583}, {{74, 43}, {51, 35}, {52, 57}}, 0x20, 2},
            {{0, 62, 61, 118}, {552, 551, 565}, {580, 579, 593}, {{30, 57}, {51, 35}, {29, 42}}, 0x20, 2},
            {{0, 118, 61, 58}, {565, 551, 550}, {593, 579, 578}, {{29, 42}, {51, 35}, {22, 32}}, 0x20, 2},
            {{0, 23, 25, 117}, {543, 544, 564}, {571, 572, 592}, {{22, 32}, {51, 35}, {29, 42}}, 0x20, 2},
            {{0, 117, 25, 26}, {564, 544, 545}, {592, 572, 573}, {{29, 42}, {51, 35}, {30, 57}}, 0x20, 2},
            {{0, 80, 123, 105}, {554, 566, 556}, {582, 594, 584}, {{52, 57}, {55, 78}, {32, 76}}, 0x20, 2},
            {{0, 81, 62, 106}, {555, 552, 557}, {583, 580, 585}, {{52, 57}, {30, 57}, {32, 76}}, 0x20, 2},
            {{0, 107, 123, 80}, {558, 566, 554}, {586, 594, 582}, {{86, 79}, {55, 78}, {52, 57}}, 0x20, 2},
            {{0, 81, 124, 108}, {555, 567, 559}, {583, 595, 587}, {{52, 57}, {55, 78}, {86, 79}}, 0x20, 2},
            {{0, 146, 147, 20}, {603, 604, 596}, {612, 613, 605}, {{249, 154}, {249, 233}, {225, 225}}, 0x00, 0},
            {{0, 59, 55, 54}, {618, 616, 615}, {626, 624, 623}, {{194, 168}, {194, 216}, {224, 224}}, 0x00, 0},
            {{0, 146, 54, 147}, {620, 615, 621}, {628, 623, 629}, {{246, 148}, {224, 224}, {245, 232}}, 0x00, 0},
            {{0, 20, 21, 89}, {596, 597, 600}, {605, 606, 609}, {{225, 225}, {197, 211}, {212, 152}}, 0x00, 0},
            {{0, 20, 89, 146}, {596, 600, 603}, {605, 609, 612}, {{225, 225}, {212, 152}, {249, 154}}, 0x00, 0},
            {{0, 54, 146, 59}, {615, 620, 618}, {623, 628, 626}, {{224, 224}, {246, 148}, {194, 168}}, 0x00, 0},
        },
        .prims09 = {
            {{44, 78, 142, 79}, {521, 526, 520, 518}, {534, 539, 533, 531}, {{144, 60}, {144, 73}, {125, 69}, {127, 59}}, 0x20, 1, {0, 0}},
            {{11, 79, 142, 77}, {519, 526, 521, 515}, {532, 539, 534, 528}, {{125, 69}, {144, 73}, {144, 60}, {127, 59}}, 0x20, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1262, 79}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 630, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 9,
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
            {{0, 24, 21, 8}, {382, 403, 638}, {0, 0}},
            {{0, 3, 23, 12}, {633, 396, 642}, {0, 0}},
            {{0, 15, 8, 21}, {645, 638, 403}, {0, 0}},
            {{0, 5, 6, 7}, {635, 636, 637}, {0, 0}},
            {{0, 20, 18, 5}, {402, 416, 635}, {0, 0}},
            {{0, 15, 5, 7}, {645, 635, 637}, {0, 0}},
            {{0, 18, 0, 5}, {416, 630, 635}, {0, 0}},
            {{0, 14, 3, 4}, {644, 633, 634}, {0, 0}},
            {{0, 2, 0, 14}, {632, 630, 644}, {0, 0}},
            {{0, 0, 18, 16}, {630, 416, 386}, {0, 0}},
            {{0, 2, 1, 0}, {632, 631, 630}, {0, 0}},
            {{0, 17, 3, 14}, {387, 633, 644}, {0, 0}},
            {{0, 8, 10, 9}, {638, 640, 639}, {0, 0}},
            {{0, 3, 17, 23}, {633, 387, 396}, {0, 0}},
            {{0, 13, 24, 8}, {643, 382, 638}, {0, 0}},
            {{0, 11, 4, 3}, {641, 634, 633}, {0, 0}},
            {{0, 12, 11, 3}, {642, 641, 633}, {0, 0}},
            {{0, 12, 23, 19}, {642, 396, 355}, {0, 0}},
            {{0, 22, 24, 13}, {356, 382, 643}, {0, 0}},
            {{0, 8, 9, 13}, {638, 639, 643}, {0, 0}},
            {{0, 14, 0, 16}, {644, 630, 386}, {0, 0}},
            {{0, 20, 5, 15}, {402, 635, 645}, {0, 0}},
            {{0, 15, 7, 10}, {645, 637, 640}, {0, 0}},
            {{0, 16, 17, 14}, {386, 387, 644}, {0, 0}},
            {{0, 15, 21, 20}, {645, 403, 402}, {0, 0}},
            {{0, 10, 8, 15}, {640, 638, 645}, {0, 0}},
            {{0, 4, 2, 14}, {634, 632, 644}, {0, 0}},
        },
        .prims07 = {
            {{12, 13, 9, 11}, {641, 639, 643, 642}},
            {{6, 5, 0, 1}, {631, 630, 635, 636}},
            {{19, 22, 13, 12}, {642, 643, 356, 355}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {161, 1153, -1732}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 646, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 8,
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
            {{0, 0, 3, 13}, {646, 649, 632}, {0, 0}},
            {{0, 6, 17, 16}, {652, 640, 637}, {0, 0}},
            {{0, 1, 5, 3}, {647, 651, 649}, {0, 0}},
            {{0, 7, 6, 9}, {653, 652, 655}, {0, 0}},
            {{0, 0, 14, 18}, {646, 634, 641}, {0, 0}},
            {{0, 12, 13, 3}, {631, 632, 649}, {0, 0}},
            {{0, 18, 4, 0}, {641, 650, 646}, {0, 0}},
            {{0, 8, 6, 7}, {654, 652, 653}, {0, 0}},
            {{0, 6, 10, 19}, {652, 656, 639}, {0, 0}},
            {{0, 6, 8, 10}, {652, 654, 656}, {0, 0}},
            {{0, 9, 16, 15}, {655, 637, 636}, {0, 0}},
            {{0, 3, 0, 1}, {649, 646, 647}, {0, 0}},
            {{0, 13, 14, 0}, {632, 634, 646}, {0, 0}},
            {{0, 6, 19, 17}, {652, 639, 640}, {0, 0}},
            {{0, 1, 0, 2}, {647, 646, 648}, {0, 0}},
            {{0, 4, 2, 0}, {650, 648, 646}, {0, 0}},
            {{0, 16, 9, 6}, {637, 655, 652}, {0, 0}},
            {{0, 9, 11, 7}, {655, 657, 653}, {0, 0}},
        },
        .prims07 = {
            {{19, 10, 4, 18}, {641, 650, 656, 639}},
            {{3, 5, 11, 9}, {655, 657, 651, 649}},
            {{12, 3, 9, 15}, {636, 655, 649, 631}},
            {{10, 8, 2, 4}, {650, 648, 654, 656}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-161, -3172, -1794}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 6, .normal_base = 658, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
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
            {{0, 4, 2, 8}, {662, 660, 651}, {0, 0}},
            {{0, 7, 4, 6}, {648, 662, 647}, {0, 0}},
            {{0, 11, 3, 5}, {657, 661, 663}, {0, 0}},
            {{0, 8, 6, 4}, {651, 647, 662}, {0, 0}},
            {{0, 10, 5, 1}, {654, 663, 659}, {0, 0}},
            {{0, 9, 5, 10}, {653, 663, 654}, {0, 0}},
            {{0, 5, 9, 11}, {663, 653, 657}, {0, 0}},
            {{0, 0, 4, 7}, {658, 662, 648}, {0, 0}},
        },
        .prims07 = {
            {{0, 7, 10, 1}, {659, 654, 648, 658}},
            {{2, 3, 11, 8}, {651, 657, 661, 660}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -4756, 321}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child -1, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 13, .normal_base = 664, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 3, 0, 17}, {667, 664, 662}, {0, 0}},
            {{0, 3, 1, 0}, {667, 665, 664}, {0, 0}},
            {{0, 3, 9, 12}, {667, 673, 676}, {0, 0}},
            {{0, 5, 12, 11}, {669, 676, 675}, {0, 0}},
            {{0, 17, 13, 3}, {662, 658, 667}, {0, 0}},
            {{0, 17, 0, 2}, {662, 664, 666}, {0, 0}},
            {{0, 1, 3, 2}, {665, 667, 666}, {0, 0}},
            {{0, 4, 5, 2}, {668, 669, 666}, {0, 0}},
            {{0, 2, 15, 17}, {666, 660, 662}, {0, 0}},
            {{0, 3, 12, 5}, {667, 676, 669}, {0, 0}},
            {{0, 2, 3, 4}, {666, 667, 668}, {0, 0}},
            {{0, 9, 14, 18}, {673, 659, 663}, {0, 0}},
            {{0, 15, 2, 5}, {660, 666, 669}, {0, 0}},
            {{0, 11, 12, 9}, {675, 676, 673}, {0, 0}},
            {{0, 10, 9, 8}, {674, 673, 672}, {0, 0}},
            {{0, 7, 6, 8}, {671, 670, 672}, {0, 0}},
            {{0, 9, 10, 11}, {673, 674, 675}, {0, 0}},
            {{0, 11, 8, 16}, {675, 672, 661}, {0, 0}},
            {{0, 5, 4, 3}, {669, 668, 667}, {0, 0}},
            {{0, 18, 16, 8}, {663, 661, 672}, {0, 0}},
            {{0, 18, 6, 9}, {663, 670, 673}, {0, 0}},
            {{0, 6, 7, 9}, {670, 671, 673}, {0, 0}},
            {{0, 8, 6, 18}, {672, 670, 663}, {0, 0}},
            {{0, 8, 9, 7}, {672, 673, 671}, {0, 0}},
            {{0, 2, 0, 1}, {666, 664, 665}, {0, 0}},
            {{0, 8, 11, 10}, {672, 675, 674}, {0, 0}},
        },
        .prims07 = {
            {{13, 14, 9, 3}, {667, 673, 659, 658}},
            {{5, 11, 16, 15}, {660, 661, 675, 669}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -1390, -1384}, 0},
    },
    /* node 18: type 1, parent 11, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 677, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 21}, {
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
            {{0, 21, 5, 3}, {322, 682, 680}, {0, 0}},
            {{0, 26, 25, 2}, {308, 304, 679}, {0, 0}},
            {{0, 20, 6, 19}, {697, 683, 696}, {0, 0}},
            {{0, 15, 11, 18}, {692, 688, 695}, {0, 0}},
            {{0, 15, 14, 8}, {692, 691, 685}, {0, 0}},
            {{0, 8, 14, 13}, {685, 691, 690}, {0, 0}},
            {{0, 0, 2, 3}, {677, 679, 680}, {0, 0}},
            {{0, 12, 10, 9}, {689, 687, 686}, {0, 0}},
            {{0, 18, 11, 10}, {695, 688, 687}, {0, 0}},
            {{0, 7, 4, 17}, {684, 681, 694}, {0, 0}},
            {{0, 9, 10, 11}, {686, 687, 688}, {0, 0}},
            {{0, 16, 10, 12}, {693, 687, 689}, {0, 0}},
            {{0, 7, 13, 14}, {684, 690, 691}, {0, 0}},
            {{0, 4, 7, 6}, {681, 684, 683}, {0, 0}},
            {{0, 3, 1, 0}, {680, 678, 677}, {0, 0}},
            {{0, 22, 23, 6}, {306, 309, 683}, {0, 0}},
            {{0, 2, 0, 4}, {679, 677, 681}, {0, 0}},
            {{0, 23, 26, 4}, {309, 308, 681}, {0, 0}},
            {{0, 3, 2, 25}, {680, 679, 304}, {0, 0}},
            {{0, 3, 24, 21}, {680, 303, 322}, {0, 0}},
            {{0, 1, 3, 5}, {678, 680, 682}, {0, 0}},
            {{0, 2, 4, 26}, {679, 681, 308}, {0, 0}},
            {{0, 18, 1, 5}, {695, 678, 682}, {0, 0}},
            {{0, 16, 0, 1}, {693, 677, 678}, {0, 0}},
            {{0, 17, 4, 0}, {694, 681, 677}, {0, 0}},
            {{0, 17, 12, 13}, {694, 689, 690}, {0, 0}},
            {{0, 14, 15, 18}, {691, 692, 695}, {0, 0}},
            {{0, 13, 7, 17}, {690, 684, 694}, {0, 0}},
            {{0, 12, 17, 16}, {689, 694, 693}, {0, 0}},
            {{0, 0, 16, 17}, {677, 693, 694}, {0, 0}},
            {{0, 1, 18, 16}, {678, 695, 693}, {0, 0}},
            {{0, 10, 16, 18}, {687, 693, 695}, {0, 0}},
            {{0, 18, 5, 19}, {695, 682, 696}, {0, 0}},
            {{0, 14, 18, 19}, {691, 695, 696}, {0, 0}},
            {{0, 19, 6, 7}, {696, 683, 684}, {0, 0}},
            {{0, 19, 7, 14}, {696, 684, 691}, {0, 0}},
            {{0, 22, 6, 20}, {306, 683, 697}, {0, 0}},
            {{0, 25, 24, 3}, {304, 303, 680}, {0, 0}},
            {{0, 6, 23, 4}, {683, 309, 681}, {0, 0}},
            {{0, 20, 5, 21}, {697, 682, 322}, {0, 0}},
            {{0, 19, 5, 20}, {696, 682, 697}, {0, 0}},
            {{0, 20, 21, 22}, {697, 322, 306}, {0, 0}},
        },
        .transform = {{4096, 0, 0}, 0, {4096, 4096, 4096}, 0, {3468, 747, -887}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 698, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 5, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 16}, {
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
            {{0, 20, 11, 16}, {690, 709, 685}, {0, 0}},
            {{0, 10, 12, 1}, {708, 710, 699}, {0, 0}},
            {{0, 12, 16, 1}, {710, 685, 699}, {0, 0}},
            {{0, 9, 7, 3}, {707, 705, 701}, {0, 0}},
            {{0, 16, 11, 8}, {685, 709, 706}, {0, 0}},
            {{0, 19, 3, 11}, {689, 701, 709}, {0, 0}},
            {{0, 15, 10, 17}, {713, 708, 686}, {0, 0}},
            {{0, 6, 4, 1}, {704, 702, 699}, {0, 0}},
            {{0, 17, 3, 19}, {686, 701, 689}, {0, 0}},
            {{0, 7, 14, 6}, {705, 712, 704}, {0, 0}},
            {{0, 13, 14, 9}, {711, 712, 707}, {0, 0}},
            {{0, 11, 3, 7}, {709, 701, 705}, {0, 0}},
            {{0, 16, 12, 0}, {685, 710, 698}, {0, 0}},
            {{0, 9, 17, 10}, {707, 686, 708}, {0, 0}},
            {{0, 1, 2, 10}, {699, 700, 708}, {0, 0}},
            {{0, 9, 2, 13}, {707, 700, 711}, {0, 0}},
            {{0, 3, 17, 9}, {701, 686, 707}, {0, 0}},
            {{0, 7, 9, 14}, {705, 707, 712}, {0, 0}},
            {{0, 1, 8, 6}, {699, 706, 704}, {0, 0}},
            {{0, 6, 8, 7}, {704, 706, 705}, {0, 0}},
            {{0, 7, 8, 11}, {705, 706, 709}, {0, 0}},
            {{0, 8, 1, 16}, {706, 699, 685}, {0, 0}},
            {{0, 11, 20, 19}, {709, 690, 689}, {0, 0}},
            {{0, 17, 18, 15}, {686, 688, 713}, {0, 0}},
            {{0, 0, 21, 16}, {698, 692, 685}, {0, 0}},
            {{0, 1, 13, 2}, {699, 711, 700}, {0, 0}},
            {{0, 10, 2, 9}, {708, 700, 707}, {0, 0}},
        },
        .prims07 = {
            {{0, 15, 18, 21}, {692, 688, 713, 698}},
            {{0, 12, 10, 15}, {713, 708, 710, 698}},
            {{5, 13, 1, 4}, {702, 699, 711, 703}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {311, -6423, 100}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child -1, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 66, .normal_base = 714, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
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
        .group1 = { {{227, 108, 191, 0}, 31}, {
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
        .group2 = { {{121, 184, 236, 0}, 29}, {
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
            {{0, 12, 4, 49}, {751, 748, 765}, {0, 0}},
            {{0, 67, 69, 43}, {702, 704, 785}, {0, 0}},
            {{0, 61, 41, 68}, {800, 783, 703}, {0, 0}},
            {{0, 59, 46, 40}, {771, 763, 761}, {0, 0}},
            {{0, 45, 57, 63}, {787, 796, 802}, {0, 0}},
            {{0, 13, 41, 61}, {780, 783, 800}, {0, 0}},
            {{0, 40, 45, 63}, {761, 762, 775}, {0, 0}},
            {{0, 39, 55, 51}, {760, 769, 767}, {0, 0}},
            {{0, 49, 50, 48}, {765, 766, 764}, {0, 0}},
            {{0, 70, 42, 55}, {712, 784, 794}, {0, 0}},
            {{0, 5, 7, 6}, {776, 778, 777}, {0, 0}},
            {{0, 50, 51, 55}, {766, 767, 769}, {0, 0}},
            {{0, 43, 7, 46}, {785, 778, 788}, {0, 0}},
            {{0, 45, 5, 64}, {787, 776, 803}, {0, 0}},
            {{0, 13, 62, 60}, {780, 801, 799}, {0, 0}},
            {{0, 52, 54, 12}, {791, 793, 779}, {0, 0}},
            {{0, 57, 21, 63}, {796, 781, 802}, {0, 0}},
            {{0, 46, 59, 43}, {788, 798, 785}, {0, 0}},
            {{0, 69, 70, 39}, {704, 712, 782}, {0, 0}},
            {{0, 7, 52, 6}, {778, 791, 777}, {0, 0}},
            {{0, 22, 17, 0}, {754, 752, 745}, {0, 0}},
            {{0, 23, 22, 0}, {755, 754, 745}, {0, 0}},
            {{0, 43, 59, 67}, {785, 798, 702}, {0, 0}},
            {{0, 26, 25, 24}, {732, 731, 730}, {0, 0}},
            {{0, 8, 26, 24}, {718, 732, 730}, {0, 0}},
            {{0, 7, 5, 45}, {778, 776, 787}, {0, 0}},
            {{0, 54, 39, 20}, {768, 760, 753}, {0, 0}},
            {{0, 39, 54, 69}, {782, 793, 704}, {0, 0}},
            {{0, 54, 52, 69}, {793, 791, 704}, {0, 0}},
            {{0, 10, 25, 26}, {720, 731, 732}, {0, 0}},
            {{0, 9, 30, 28}, {749, 757, 756}, {0, 0}},
            {{0, 55, 39, 70}, {794, 782, 712}, {0, 0}},
            {{0, 68, 67, 59}, {703, 702, 798}, {0, 0}},
            {{0, 66, 41, 47}, {711, 783, 789}, {0, 0}},
            {{0, 68, 41, 66}, {703, 783, 711}, {0, 0}},
            {{0, 68, 59, 61}, {703, 798, 800}, {0, 0}},
            {{0, 70, 66, 47}, {712, 711, 789}, {0, 0}},
            {{0, 47, 42, 70}, {789, 784, 712}, {0, 0}},
            {{0, 32, 31, 24}, {738, 737, 730}, {0, 0}},
            {{0, 25, 32, 24}, {731, 738, 730}, {0, 0}},
            {{0, 23, 24, 31}, {729, 730, 737}, {0, 0}},
            {{0, 22, 23, 31}, {728, 729, 737}, {0, 0}},
            {{0, 65, 58, 57}, {804, 797, 796}, {0, 0}},
            {{0, 8, 24, 23}, {718, 730, 729}, {0, 0}},
            {{0, 11, 27, 28}, {721, 733, 734}, {0, 0}},
            {{0, 34, 27, 11}, {740, 733, 721}, {0, 0}},
            {{0, 29, 27, 34}, {735, 733, 740}, {0, 0}},
            {{0, 33, 29, 34}, {739, 735, 740}, {0, 0}},
            {{0, 48, 56, 49}, {764, 770, 765}, {0, 0}},
            {{0, 65, 6, 56}, {804, 777, 795}, {0, 0}},
            {{0, 42, 44, 48}, {784, 786, 790}, {0, 0}},
            {{0, 57, 58, 21}, {796, 797, 781}, {0, 0}},
            {{0, 51, 50, 2}, {717, 717, 716}, {0, 0}},
            {{0, 20, 3, 54}, {753, 747, 768}, {0, 0}},
            {{0, 30, 35, 11}, {757, 758, 750}, {0, 0}},
            {{0, 28, 30, 11}, {756, 757, 750}, {0, 0}},
            {{0, 2, 19, 51}, {716, 727, 717}, {0, 0}},
            {{0, 38, 22, 31}, {744, 728, 737}, {0, 0}},
            {{0, 36, 22, 38}, {742, 728, 744}, {0, 0}},
            {{0, 31, 37, 38}, {737, 743, 744}, {0, 0}},
            {{0, 32, 37, 31}, {738, 743, 737}, {0, 0}},
            {{0, 58, 56, 48}, {797, 795, 790}, {0, 0}},
            {{0, 45, 40, 46}, {762, 761, 763}, {0, 0}},
            {{0, 36, 11, 35}, {759, 750, 758}, {0, 0}},
            {{0, 51, 20, 39}, {767, 753, 760}, {0, 0}},
            {{0, 55, 48, 50}, {769, 764, 766}, {0, 0}},
            {{0, 44, 58, 48}, {786, 797, 790}, {0, 0}},
            {{0, 44, 42, 53}, {786, 784, 792}, {0, 0}},
            {{0, 48, 55, 42}, {790, 794, 784}, {0, 0}},
            {{0, 58, 44, 53}, {797, 786, 792}, {0, 0}},
            {{0, 60, 63, 21}, {799, 802, 781}, {0, 0}},
            {{0, 53, 42, 47}, {792, 784, 789}, {0, 0}},
            {{0, 7, 45, 46}, {778, 787, 788}, {0, 0}},
            {{0, 53, 41, 13}, {792, 783, 780}, {0, 0}},
            {{0, 61, 62, 13}, {800, 801, 780}, {0, 0}},
            {{0, 69, 52, 43}, {704, 791, 785}, {0, 0}},
            {{0, 60, 21, 13}, {799, 781, 780}, {0, 0}},
            {{0, 21, 53, 13}, {781, 792, 780}, {0, 0}},
            {{0, 43, 52, 7}, {785, 791, 778}, {0, 0}},
            {{0, 21, 58, 53}, {781, 797, 792}, {0, 0}},
            {{0, 47, 41, 53}, {789, 783, 792}, {0, 0}},
            {{0, 56, 12, 49}, {770, 751, 765}, {0, 0}},
            {{0, 12, 56, 6}, {779, 795, 777}, {0, 0}},
            {{0, 12, 6, 52}, {779, 777, 791}, {0, 0}},
            {{0, 5, 6, 65}, {776, 777, 804}, {0, 0}},
            {{0, 56, 58, 65}, {795, 797, 804}, {0, 0}},
            {{0, 64, 57, 45}, {803, 796, 787}, {0, 0}},
            {{0, 65, 64, 5}, {804, 803, 776}, {0, 0}},
            {{0, 57, 64, 65}, {796, 803, 804}, {0, 0}},
        },
        .prims07 = {
            {{15, 14, 1, 0}, {714, 715, 722, 723}},
            {{15, 0, 17, 16}, {724, 725, 714, 723}},
            {{3, 20, 18, 14}, {722, 726, 717, 717}},
            {{12, 54, 3, 4}, {748, 747, 768, 751}},
            {{60, 62, 61, 63}, {775, 773, 774, 772}},
            {{49, 16, 2, 50}, {717, 716, 724, 717}},
            {{23, 0, 1, 8}, {746, 746, 745, 755}},
            {{18, 9, 1, 14}, {722, 715, 719, 726}},
            {{8, 28, 27, 26}, {732, 733, 734, 718}},
            {{10, 26, 27, 29}, {735, 733, 732, 720}},
            {{28, 8, 1, 9}, {749, 746, 746, 756}},
            {{18, 19, 30, 9}, {719, 736, 727, 726}},
            {{3, 14, 15, 4}, {717, 723, 722, 717}},
            {{29, 33, 25, 10}, {720, 731, 739, 735}},
            {{37, 32, 25, 33}, {739, 731, 738, 743}},
            {{59, 40, 63, 61}, {773, 775, 761, 771}},
            {{22, 36, 35, 17}, {752, 758, 759, 754}},
            {{2, 16, 17, 35}, {741, 725, 724, 716}},
            {{36, 38, 34, 11}, {721, 740, 744, 742}},
            {{37, 33, 34, 38}, {744, 740, 739, 743}},
            {{19, 2, 35, 30}, {736, 741, 716, 727}},
            {{49, 4, 15, 16}, {724, 723, 717, 717}},
            {{20, 51, 19, 18}, {726, 727, 717, 717}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {51, -5533, 7}, 0},
    },
    /* node 21: type 1, parent 10, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 805, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 21}, {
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
            {{0, 3, 5, 21}, {808, 810, 287}, {0, 0}},
            {{0, 2, 25, 26}, {807, 269, 273}, {0, 0}},
            {{0, 20, 5, 19}, {825, 810, 824}, {0, 0}},
            {{0, 18, 11, 15}, {823, 816, 820}, {0, 0}},
            {{0, 8, 14, 15}, {813, 819, 820}, {0, 0}},
            {{0, 13, 14, 8}, {818, 819, 813}, {0, 0}},
            {{0, 3, 2, 0}, {808, 807, 805}, {0, 0}},
            {{0, 9, 10, 12}, {814, 815, 817}, {0, 0}},
            {{0, 10, 11, 18}, {815, 816, 823}, {0, 0}},
            {{0, 17, 4, 7}, {822, 809, 812}, {0, 0}},
            {{0, 11, 10, 9}, {816, 815, 814}, {0, 0}},
            {{0, 12, 10, 16}, {817, 815, 821}, {0, 0}},
            {{0, 14, 13, 7}, {819, 818, 812}, {0, 0}},
            {{0, 6, 7, 4}, {811, 812, 809}, {0, 0}},
            {{0, 0, 1, 3}, {805, 806, 808}, {0, 0}},
            {{0, 6, 23, 22}, {811, 274, 271}, {0, 0}},
            {{0, 4, 0, 2}, {809, 805, 807}, {0, 0}},
            {{0, 4, 26, 23}, {809, 273, 274}, {0, 0}},
            {{0, 25, 2, 3}, {269, 807, 808}, {0, 0}},
            {{0, 21, 24, 3}, {287, 268, 808}, {0, 0}},
            {{0, 5, 3, 1}, {810, 808, 806}, {0, 0}},
            {{0, 26, 4, 2}, {273, 809, 807}, {0, 0}},
            {{0, 5, 1, 18}, {810, 806, 823}, {0, 0}},
            {{0, 1, 0, 16}, {806, 805, 821}, {0, 0}},
            {{0, 0, 4, 17}, {805, 809, 822}, {0, 0}},
            {{0, 13, 12, 17}, {818, 817, 822}, {0, 0}},
            {{0, 18, 15, 14}, {823, 820, 819}, {0, 0}},
            {{0, 17, 7, 13}, {822, 812, 818}, {0, 0}},
            {{0, 16, 17, 12}, {821, 822, 817}, {0, 0}},
            {{0, 17, 16, 0}, {822, 821, 805}, {0, 0}},
            {{0, 16, 18, 1}, {821, 823, 806}, {0, 0}},
            {{0, 18, 16, 10}, {823, 821, 815}, {0, 0}},
            {{0, 19, 5, 18}, {824, 810, 823}, {0, 0}},
            {{0, 19, 18, 14}, {824, 823, 819}, {0, 0}},
            {{0, 7, 6, 19}, {812, 811, 824}, {0, 0}},
            {{0, 14, 7, 19}, {819, 812, 824}, {0, 0}},
            {{0, 20, 6, 22}, {825, 811, 271}, {0, 0}},
            {{0, 3, 24, 25}, {808, 268, 269}, {0, 0}},
            {{0, 4, 23, 6}, {809, 274, 811}, {0, 0}},
            {{0, 19, 6, 20}, {824, 811, 825}, {0, 0}},
            {{0, 21, 5, 20}, {287, 810, 825}, {0, 0}},
            {{0, 22, 21, 20}, {271, 287, 825}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3468, 747, 887}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 826, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 5, .copy_in_count = 6,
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
        .group0 = { {{121, 184, 236, 0}, 16}, {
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
            {{0, 16, 11, 20}, {813, 837, 818}, {0, 0}},
            {{0, 1, 12, 10}, {827, 838, 836}, {0, 0}},
            {{0, 1, 16, 12}, {827, 813, 838}, {0, 0}},
            {{0, 3, 7, 9}, {829, 833, 835}, {0, 0}},
            {{0, 8, 11, 16}, {834, 837, 813}, {0, 0}},
            {{0, 11, 3, 19}, {837, 829, 817}, {0, 0}},
            {{0, 17, 10, 15}, {814, 836, 841}, {0, 0}},
            {{0, 1, 4, 6}, {827, 830, 832}, {0, 0}},
            {{0, 19, 3, 17}, {817, 829, 814}, {0, 0}},
            {{0, 6, 14, 7}, {832, 840, 833}, {0, 0}},
            {{0, 9, 14, 13}, {835, 840, 839}, {0, 0}},
            {{0, 7, 3, 11}, {833, 829, 837}, {0, 0}},
            {{0, 0, 12, 16}, {826, 838, 813}, {0, 0}},
            {{0, 10, 17, 9}, {836, 814, 835}, {0, 0}},
            {{0, 10, 2, 1}, {836, 828, 827}, {0, 0}},
            {{0, 13, 2, 9}, {839, 828, 835}, {0, 0}},
            {{0, 9, 17, 3}, {835, 814, 829}, {0, 0}},
            {{0, 14, 9, 7}, {840, 835, 833}, {0, 0}},
            {{0, 6, 8, 1}, {832, 834, 827}, {0, 0}},
            {{0, 7, 8, 6}, {833, 834, 832}, {0, 0}},
            {{0, 11, 8, 7}, {837, 834, 833}, {0, 0}},
            {{0, 16, 1, 8}, {813, 827, 834}, {0, 0}},
            {{0, 19, 20, 11}, {817, 818, 837}, {0, 0}},
            {{0, 15, 18, 17}, {841, 816, 814}, {0, 0}},
            {{0, 16, 21, 0}, {813, 820, 826}, {0, 0}},
            {{0, 5, 4, 1}, {831, 830, 827}, {0, 0}},
            {{0, 9, 2, 10}, {835, 828, 836}, {0, 0}},
            {{0, 2, 13, 5}, {828, 839, 831}, {0, 0}},
            {{0, 5, 1, 2}, {831, 827, 828}, {0, 0}},
        },
        .prims07 = {
            {{0, 21, 18, 15}, {841, 816, 820, 826}},
            {{0, 15, 10, 12}, {838, 836, 841, 826}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {311, -6423, -100}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child -1, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 842, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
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
        .group0 = { {{121, 184, 236, 0}, 23}, {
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
            {{0, 27, 25, 17}, {840, 832, 859}, {0, 0}},
            {{0, 11, 21, 18}, {853, 863, 860}, {0, 0}},
            {{0, 3, 0, 1}, {845, 842, 843}, {0, 0}},
            {{0, 25, 12, 17}, {832, 854, 859}, {0, 0}},
            {{0, 12, 8, 10}, {854, 850, 852}, {0, 0}},
            {{0, 24, 26, 22}, {831, 839, 864}, {0, 0}},
            {{0, 15, 14, 19}, {857, 856, 861}, {0, 0}},
            {{0, 9, 10, 13}, {851, 852, 855}, {0, 0}},
            {{0, 18, 19, 9}, {860, 861, 851}, {0, 0}},
            {{0, 10, 17, 12}, {852, 859, 854}, {0, 0}},
            {{0, 19, 17, 10}, {861, 859, 852}, {0, 0}},
            {{0, 12, 25, 21}, {854, 832, 863}, {0, 0}},
            {{0, 14, 6, 1}, {856, 848, 843}, {0, 0}},
            {{0, 20, 21, 23}, {862, 863, 830}, {0, 0}},
            {{0, 7, 15, 0}, {849, 857, 842}, {0, 0}},
            {{0, 6, 5, 1}, {848, 847, 843}, {0, 0}},
            {{0, 18, 21, 20}, {860, 863, 862}, {0, 0}},
            {{0, 15, 18, 20}, {857, 860, 862}, {0, 0}},
            {{0, 25, 23, 21}, {832, 830, 863}, {0, 0}},
            {{0, 23, 24, 20}, {830, 831, 862}, {0, 0}},
            {{0, 18, 9, 11}, {860, 851, 853}, {0, 0}},
            {{0, 16, 4, 11}, {858, 846, 853}, {0, 0}},
            {{0, 13, 16, 9}, {855, 858, 851}, {0, 0}},
            {{0, 8, 2, 13}, {850, 844, 855}, {0, 0}},
            {{0, 1, 5, 3}, {843, 847, 845}, {0, 0}},
            {{0, 0, 3, 7}, {842, 845, 849}, {0, 0}},
            {{0, 27, 17, 19}, {840, 859, 861}, {0, 0}},
            {{0, 1, 22, 14}, {843, 864, 856}, {0, 0}},
            {{0, 13, 10, 8}, {855, 852, 850}, {0, 0}},
            {{0, 10, 9, 19}, {852, 851, 861}, {0, 0}},
            {{0, 27, 19, 14}, {840, 861, 856}, {0, 0}},
            {{0, 20, 0, 15}, {862, 842, 857}, {0, 0}},
            {{0, 22, 20, 24}, {864, 862, 831}, {0, 0}},
            {{0, 11, 9, 16}, {853, 851, 858}, {0, 0}},
            {{0, 19, 18, 15}, {861, 860, 857}, {0, 0}},
        },
        .prims07 = {
            {{8, 12, 21, 11}, {853, 863, 854, 850}},
            {{26, 27, 14, 22}, {864, 856, 840, 839}},
            {{5, 6, 7, 3}, {845, 849, 848, 847}},
            {{4, 2, 8, 11}, {853, 850, 844, 846}},
            {{2, 4, 16, 13}, {855, 858, 846, 844}},
            {{7, 6, 14, 15}, {857, 856, 848, 849}},
            {{20, 22, 1, 0}, {842, 843, 864, 862}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {68, -5532, 77}, 0},
    },
    /* node 24: type 1, parent -1, next sibling -1, first child 25, next root 28 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 34, .normal_base = 865, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 31, [7] = 20},
            .bbox = {
                {-1722, -3746, -1448, 0}, {1210, 96, 1718, 0}, {-1926, -3746, -1212, 0},
                {1037, -3746, -1578, 0}, {-1556, -3746, 1793, 0}, {-1926, 96, -1212, 0},
            },
        },
        .vertices = {
            {-830, -2483, 1242, 0}, {1210, -2714, -180, 0}, {922, -2531, -1299, 0},
            {331, -2309, -1449, 0}, {291, -3414, -180, 0}, {236, -2827, -1329, 0},
            {-13, -2243, -1449, 0}, {144, -3746, 961, 0}, {-1017, -3483, -164, 0},
            {-706, -2897, -1196, 0}, {-431, -2344, -1331, 0}, {-966, -3722, 863, 0},
            {-262, -1256, -1265, 0}, {77, -2526, 1129, 0}, {994, -2531, 998, 0},
            {-1155, -1447, 533, 0}, {-968, -2059, 1719, 0}, {-1479, -1158, 1502, 0},
            {-1537, -2295, 898, 0}, {-1406, -3568, 1216, 0}, {-1638, -3459, 1127, 0},
            {-1596, -3139, 801, 0}, {-142, -831, 1619, 0}, {-1105, -3233, 1022, 0},
            {-297, -2075, 1349, 0}, {-7, -1757, -30, 0}, {-1723, -2497, -19, 0},
            {-1174, -2204, -1102, 0}, {-792, -1797, -1224, 0}, {-1516, -2950, 755, 0},
            {-1133, -2682, 836, 0}, {-1471, -2069, -44, 0}, {-154, -3012, 1050, 0},
            {-768, -3096, 952, 0},
        },
        .group0 = { {{121, 184, 236, 0}, 34}, {
            {3301, -2312, 731, 0}, {3911, -1170, -331, 0}, {2285, -122, -3398, 0},
            {-3230, 191, -2512, 0}, {1231, -3680, -1312, 0}, {528, -2486, -3212, 0},
            {-1581, 2479, -2852, 0}, {1677, -3067, 2135, 0}, {-1759, -3361, -1544, 0},
            {-1378, -1868, -3375, 0}, {701, 3050, -2643, 0}, {-1814, -2679, 2512, 0},
            {-1783, 803, -3599, 0}, {-3524, -630, 1990, 0}, {2430, -658, 3231, 0},
            {-3032, -443, -2718, 0}, {903, -1216, 3806, 0}, {-3467, 1391, 1679, 0},
            {-1841, -341, -3643, 0}, {997, -3072, 2519, 0}, {-3737, -1614, 456, 0},
            {-822, -1330, -3786, 0}, {946, 1080, 3836, 0}, {2568, -2149, -2359, 0},
            {646, -4015, 486, 0}, {-3426, -1939, -1131, 0}, {-4070, 75, -453, 0},
            {-2977, 77, -2812, 0}, {1212, 3905, -237, 0}, {-3150, -104, 2616, 0},
            {181, 2669, 3101, 0}, {-1853, 3438, 1235, 0}, {-1088, 2089, 3351, 0},
            {1051, 2203, 3290, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4868, 34), BAG2_COPY_IN(4869, 35), BAG2_COPY_IN(4877, 36),
            BAG2_COPY_IN(4878, 37), BAG2_COPY_IN(4870, 38),
        },
        .prims06 = {
            {{0, 24, 22, 14}, {889, 887, 879}, {0, 0}},
            {{0, 16, 24, 0}, {881, 889, 865}, {0, 0}},
            {{0, 24, 25, 15}, {889, 890, 880}, {0, 0}},
            {{0, 1, 4, 7}, {866, 869, 872}, {0, 0}},
            {{0, 36, 35, 12}, {711, 703, 877}, {0, 0}},
            {{0, 18, 0, 24}, {883, 865, 889}, {0, 0}},
            {{0, 15, 25, 34}, {880, 890, 702}, {0, 0}},
            {{0, 12, 3, 2}, {877, 868, 867}, {0, 0}},
            {{0, 36, 2, 1}, {711, 867, 866}, {0, 0}},
            {{0, 24, 16, 22}, {889, 881, 887}, {0, 0}},
            {{0, 38, 17, 15}, {704, 882, 880}, {0, 0}},
            {{0, 25, 3, 12}, {890, 868, 877}, {0, 0}},
            {{0, 7, 14, 1}, {872, 879, 866}, {0, 0}},
            {{0, 14, 13, 24}, {879, 878, 889}, {0, 0}},
            {{0, 33, 30, 28}, {898, 895, 893}, {0, 0}},
            {{0, 30, 31, 28}, {895, 896, 893}, {0, 0}},
            {{0, 37, 14, 22}, {712, 879, 887}, {0, 0}},
            {{0, 15, 18, 24}, {880, 883, 889}, {0, 0}},
            {{0, 3, 25, 13}, {868, 890, 878}, {0, 0}},
            {{0, 34, 25, 12}, {702, 890, 877}, {0, 0}},
            {{0, 24, 13, 25}, {889, 878, 890}, {0, 0}},
            {{0, 15, 17, 18}, {880, 882, 883}, {0, 0}},
            {{0, 28, 10, 33}, {893, 875, 898}, {0, 0}},
            {{0, 22, 16, 17}, {887, 881, 882}, {0, 0}},
            {{0, 12, 35, 34}, {877, 703, 702}, {0, 0}},
            {{0, 22, 17, 38}, {887, 882, 704}, {0, 0}},
            {{0, 12, 2, 36}, {877, 867, 711}, {0, 0}},
            {{0, 1, 14, 37}, {866, 879, 712}, {0, 0}},
            {{0, 1, 37, 36}, {866, 712, 711}, {0, 0}},
            {{0, 22, 38, 37}, {887, 704, 712}, {0, 0}},
            {{0, 15, 34, 38}, {880, 702, 704}, {0, 0}},
        },
        .prims07 = {
            {{6, 3, 13, 32}, {897, 878, 868, 871}},
            {{23, 0, 18, 21}, {886, 883, 865, 888}},
            {{23, 19, 16, 0}, {865, 881, 884, 888}},
            {{19, 20, 17, 16}, {881, 882, 885, 884}},
            {{20, 19, 23, 21}, {886, 888, 884, 885}},
            {{3, 6, 5, 2}, {867, 870, 871, 868}},
            {{2, 5, 4, 1}, {866, 869, 870, 867}},
            {{9, 27, 26, 8}, {873, 891, 892, 874}},
            {{28, 27, 9, 10}, {875, 874, 892, 893}},
            {{30, 33, 11, 29}, {894, 876, 898, 895}},
            {{29, 11, 8, 26}, {891, 873, 876, 894}},
            {{21, 18, 17, 20}, {885, 882, 883, 886}},
            {{32, 13, 14, 7}, {872, 879, 878, 897}},
            {{26, 31, 30, 29}, {894, 895, 896, 891}},
            {{10, 6, 32, 33}, {898, 897, 871, 875}},
            {{27, 28, 31, 26}, {891, 896, 893, 892}},
            {{33, 32, 7, 11}, {876, 872, 897, 898}},
            {{11, 7, 4, 8}, {873, 869, 872, 876}},
            {{9, 8, 4, 5}, {870, 869, 873, 874}},
            {{10, 9, 5, 6}, {871, 870, 874, 875}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3832, 23811, 810}, 0},
    },
    /* node 25: type 1, parent 24, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 34, .normal_base = 899, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 27, [7] = 22},
            .bbox = {
                {-1738, -3740, -1795, 0}, {1194, 102, 1372, 0}, {-1942, -3740, 1136, 0},
                {-1571, -3740, -1870, 0}, {1022, -3740, 1501, 0}, {-1942, 102, 1136, 0},
            },
        },
        .vertices = {
            {-846, -2476, -1319, 0}, {1194, -2708, 104, 0}, {906, -2525, 1223, 0},
            {315, -2303, 1372, 0}, {276, -3407, 104, 0}, {220, -2821, 1252, 0},
            {-29, -2237, 1372, 0}, {129, -3740, -1038, 0}, {-1032, -3476, 88, 0},
            {-722, -2891, 1119, 0}, {-447, -2338, 1254, 0}, {-982, -3716, -940, 0},
            {-277, -1250, 1188, 0}, {61, -2519, -1206, 0}, {978, -2525, -1074, 0},
            {-1170, -1441, -610, 0}, {-984, -2052, -1796, 0}, {-1495, -1151, -1579, 0},
            {-1552, -2288, -975, 0}, {-1422, -3561, -1293, 0}, {-1654, -3453, -1204, 0},
            {-1612, -3132, -878, 0}, {-157, -824, -1696, 0}, {-1121, -3227, -1099, 0},
            {-313, -2069, -1426, 0}, {-22, -1751, -46, 0}, {-1739, -2491, -58, 0},
            {-1190, -2197, 1025, 0}, {-807, -1791, 1147, 0}, {-1531, -2944, -832, 0},
            {-1149, -2676, -912, 0}, {-1486, -2063, -33, 0}, {-170, -3006, -1127, 0},
            {-784, -3089, -1029, 0},
        },
        .group0 = { {{121, 184, 236, 0}, 34}, {
            {3301, -2312, -731, 0}, {3742, -1646, 261, 0}, {2323, -117, 3371, 0},
            {-3230, 191, 2512, 0}, {1231, -3680, 1312, 0}, {528, -2486, 3212, 0},
            {-1581, 2479, 2852, 0}, {1677, -3067, -2135, 0}, {-1759, -3361, 1544, 0},
            {-1378, -1868, 3375, 0}, {701, 3050, 2643, 0}, {-1814, -2679, -2512, 0},
            {-2632, 536, 3093, 0}, {-3524, -630, -1990, 0}, {2430, -658, -3231, 0},
            {-2528, -1123, 3021, 0}, {903, -1216, -3806, 0}, {-3550, 1530, -1354, 0},
            {-1841, -341, 3643, 0}, {997, -3072, -2519, 0}, {-3737, -1614, -456, 0},
            {-822, -1330, 3786, 0}, {946, 1080, -3836, 0}, {2568, -2149, 2359, 0},
            {646, -4015, -486, 0}, {-3426, -1939, 1131, 0}, {-4070, 75, 453, 0},
            {-2977, 77, 2812, 0}, {1212, 3905, 237, 0}, {-3150, -104, -2616, 0},
            {181, 2669, -3101, 0}, {-1853, 3438, -1235, 0}, {-1088, 2089, -3351, 0},
            {1051, 2203, -3290, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5646, 34), BAG2_COPY_IN(5645, 35), BAG2_COPY_IN(5637, 36),
            BAG2_COPY_IN(5636, 37), BAG2_COPY_IN(5638, 38),
        },
        .prims06 = {
            {{0, 14, 22, 24}, {913, 921, 923}, {0, 0}},
            {{0, 0, 24, 16}, {899, 923, 915}, {0, 0}},
            {{0, 15, 25, 24}, {914, 924, 923}, {0, 0}},
            {{0, 7, 4, 1}, {906, 903, 900}, {0, 0}},
            {{0, 24, 21, 18}, {923, 920, 917}, {0, 0}},
            {{0, 37, 25, 15}, {830, 924, 914}, {0, 0}},
            {{0, 2, 3, 12}, {901, 902, 911}, {0, 0}},
            {{0, 22, 16, 24}, {921, 915, 923}, {0, 0}},
            {{0, 12, 3, 25}, {911, 902, 924}, {0, 0}},
            {{0, 1, 14, 7}, {900, 913, 906}, {0, 0}},
            {{0, 24, 13, 14}, {923, 912, 913}, {0, 0}},
            {{0, 28, 30, 33}, {927, 929, 932}, {0, 0}},
            {{0, 28, 31, 30}, {927, 930, 929}, {0, 0}},
            {{0, 38, 17, 22}, {832, 916, 921}, {0, 0}},
            {{0, 24, 18, 15}, {923, 917, 914}, {0, 0}},
            {{0, 13, 25, 3}, {912, 924, 902}, {0, 0}},
            {{0, 37, 12, 25}, {830, 911, 924}, {0, 0}},
            {{0, 25, 13, 24}, {924, 912, 923}, {0, 0}},
            {{0, 18, 17, 15}, {917, 916, 914}, {0, 0}},
            {{0, 33, 10, 28}, {932, 909, 927}, {0, 0}},
            {{0, 17, 16, 22}, {916, 915, 921}, {0, 0}},
            {{0, 37, 36, 12}, {830, 831, 911}, {0, 0}},
            {{0, 17, 38, 37}, {916, 832, 830}, {0, 0}},
            {{0, 15, 17, 37}, {914, 916, 830}, {0, 0}},
            {{0, 34, 14, 1}, {840, 913, 900}, {0, 0}},
            {{0, 22, 14, 34}, {921, 913, 840}, {0, 0}},
            {{0, 34, 38, 22}, {840, 832, 921}, {0, 0}},
        },
        .prims07 = {
            {{6, 32, 13, 3}, {902, 912, 931, 905}},
            {{36, 35, 2, 12}, {911, 901, 839, 831}},
            {{0, 23, 21, 24}, {923, 920, 922, 899}},
            {{23, 0, 16, 19}, {918, 915, 899, 922}},
            {{19, 16, 17, 20}, {919, 916, 915, 918}},
            {{20, 21, 23, 19}, {918, 922, 920, 919}},
            {{35, 34, 1, 2}, {901, 900, 840, 839}},
            {{3, 2, 5, 6}, {905, 904, 901, 902}},
            {{2, 1, 4, 5}, {904, 903, 900, 901}},
            {{9, 8, 26, 27}, {926, 925, 907, 908}},
            {{28, 10, 9, 27}, {926, 908, 909, 927}},
            {{30, 29, 11, 33}, {932, 910, 928, 929}},
            {{29, 26, 8, 11}, {910, 907, 925, 928}},
            {{21, 20, 17, 18}, {917, 916, 919, 920}},
            {{32, 7, 14, 13}, {912, 913, 906, 931}},
            {{26, 29, 30, 31}, {930, 929, 928, 925}},
            {{10, 33, 32, 6}, {905, 931, 932, 909}},
            {{27, 26, 31, 28}, {927, 930, 925, 926}},
            {{33, 11, 7, 32}, {931, 906, 910, 932}},
            {{11, 8, 4, 7}, {906, 903, 907, 910}},
            {{9, 5, 4, 8}, {907, 903, 904, 908}},
            {{10, 6, 5, 9}, {908, 904, 905, 909}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7680, -6, -77}, 0},
    },
    /* node 26: type 1, parent 25, next sibling -1, first child 27, next root -1 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 933, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 31, [7] = 24},
            .bbox = {
                {-1865, -5370, -1579, 0}, {1255, 96, 1621, 0}, {-1869, -5370, 1555, 0},
                {-1791, -5370, -1630, 0}, {1240, -5370, 1632, 0}, {-1869, 96, 1555, 0},
            },
        },
        .vertices = {
            {-1466, -3284, 1566, 0}, {804, -2259, -1489, 0}, {300, -2047, -1579, 0},
            {235, -3228, -1501, 0}, {-177, -2746, -1567, 0}, {371, -2549, 640, 0},
            {-157, -3401, 627, 0}, {-788, -3302, -1090, 0}, {-451, -2639, -1363, 0},
            {-1528, -2764, 596, 0}, {-1051, -2511, 769, 0}, {-454, -1311, -1376, 0},
            {300, -2522, 1157, 0}, {933, -2528, 1161, 0}, {-957, -1494, 312, 0},
            {-1139, -1839, 530, 0}, {-1203, -880, 1064, 0}, {605, -3422, 737, 0},
            {473, -3994, 1324, 0}, {1013, -4102, 1412, 0}, {-385, -1755, 760, 0},
            {0, -1790, -226, 0}, {-1220, -2486, -971, 0}, {-762, -2269, -1088, 0},
            {-1092, -3584, 570, 0}, {-669, -3194, 723, 0}, {1036, -2611, 457, 0},
            {44, -4071, 454, 0}, {-339, -1046, 1260, 0}, {550, -4020, 854, 0},
            {1123, -4153, 744, 0}, {-1865, -3116, 1379, 0}, {-1687, -3083, 1069, 0},
            {-1378, -3218, 1259, 0}, {761, -5138, 1533, 0}, {1152, -5320, 1622, 0},
            {833, -5164, 1151, 0}, {1255, -5371, 1040, 0},
        },
        .group0 = { {{121, 184, 236, 0}, 38}, {
            {2065, -2785, 2181, 0}, {3550, -203, -2033, 0}, {-2899, -1414, -2525, 0},
            {1343, -2590, -2875, 0}, {-1552, 2772, -2586, 0}, {-3934, -854, 754, 0},
            {-829, 1578, 3688, 0}, {-2125, -2493, -2459, 0}, {48, 2107, -3512, 0},
            {-3612, 663, 1814, 0}, {394, 2872, 2893, 0}, {-2209, 206, -3443, 0},
            {-2889, -1387, 2551, 0}, {2496, 680, 3176, 0}, {-2695, -1300, -2797, 0},
            {-1687, -1059, -3579, 0}, {-3600, 1877, 542, 0}, {-1233, -2920, -2594, 0},
            {-3758, -197, 1618, 0}, {1851, 684, 3589, 0}, {518, -3992, -755, 0},
            {-3315, -2256, -838, 0}, {-2983, 910, -2656, 0}, {41, 3865, -1357, 0},
            {-2232, -2668, 2162, 0}, {1609, 1359, 3513, 0}, {3947, -245, -1066, 0},
            {187, -3789, 1546, 0}, {318, 533, 4049, 0}, {-3016, -822, -2646, 0},
            {2732, -474, -3014, 0}, {-3752, -1642, 20, 0}, {-1587, -2355, -2952, 0},
            {1546, -3406, -1669, 0}, {-3131, -2154, 1527, 0}, {1665, -1136, 3566, 0},
            {-2792, -2417, -1772, 0}, {263, -3287, -2430, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4878, 38), BAG2_COPY_IN(4877, 39), BAG2_COPY_IN(4869, 40),
            BAG2_COPY_IN(4868, 41), BAG2_COPY_IN(4870, 42),
        },
        .prims06 = {
            {{0, 20, 33, 0}, {953, 966, 933}, {0, 0}},
            {{0, 0, 28, 20}, {933, 961, 953}, {0, 0}},
            {{0, 39, 40, 11}, {711, 703, 944}, {0, 0}},
            {{0, 20, 21, 14}, {953, 954, 947}, {0, 0}},
            {{0, 14, 15, 20}, {947, 948, 953}, {0, 0}},
            {{0, 28, 16, 42}, {961, 949, 704}, {0, 0}},
            {{0, 21, 41, 14}, {954, 702, 947}, {0, 0}},
            {{0, 38, 39, 1}, {712, 711, 934}, {0, 0}},
            {{0, 7, 24, 27}, {940, 957, 960}, {0, 0}},
            {{0, 8, 23, 22}, {941, 956, 955}, {0, 0}},
            {{0, 21, 2, 11}, {954, 935, 944}, {0, 0}},
            {{0, 3, 27, 17}, {936, 960, 950}, {0, 0}},
            {{0, 41, 42, 16}, {702, 704, 949}, {0, 0}},
            {{0, 13, 12, 28}, {946, 945, 961}, {0, 0}},
            {{0, 22, 7, 8}, {955, 940, 941}, {0, 0}},
            {{0, 12, 20, 28}, {945, 953, 961}, {0, 0}},
            {{0, 38, 13, 28}, {712, 946, 961}, {0, 0}},
            {{0, 2, 21, 5}, {935, 954, 938}, {0, 0}},
            {{0, 41, 21, 11}, {702, 954, 944}, {0, 0}},
            {{0, 16, 15, 14}, {949, 948, 947}, {0, 0}},
            {{0, 20, 12, 21}, {953, 945, 954}, {0, 0}},
            {{0, 12, 13, 19}, {945, 946, 952}, {0, 0}},
            {{0, 5, 21, 12}, {938, 954, 945}, {0, 0}},
            {{0, 27, 3, 7}, {960, 936, 940}, {0, 0}},
            {{0, 19, 18, 12}, {952, 951, 945}, {0, 0}},
            {{0, 18, 29, 17}, {951, 962, 950}, {0, 0}},
            {{0, 38, 1, 26}, {712, 934, 959}, {0, 0}},
            {{0, 11, 40, 41}, {944, 703, 702}, {0, 0}},
            {{0, 41, 16, 14}, {702, 949, 947}, {0, 0}},
            {{0, 42, 38, 28}, {704, 712, 961}, {0, 0}},
            {{0, 26, 13, 38}, {959, 946, 712}, {0, 0}},
        },
        .prims07 = {
            {{32, 33, 20, 15}, {948, 953, 966, 965}},
            {{31, 16, 28, 0}, {933, 961, 949, 964}},
            {{32, 15, 16, 31}, {964, 949, 948, 965}},
            {{2, 4, 3, 1}, {934, 936, 937, 935}},
            {{33, 32, 31, 0}, {933, 964, 965, 966}},
            {{23, 8, 25, 10}, {943, 958, 941, 956}},
            {{9, 24, 7, 22}, {955, 940, 957, 942}},
            {{26, 1, 3, 17}, {950, 936, 934, 959}},
            {{5, 12, 18, 17}, {950, 951, 945, 938}},
            {{10, 25, 24, 9}, {942, 957, 958, 943}},
            {{4, 8, 7, 3}, {936, 940, 941, 937}},
            {{4, 2, 5, 6}, {939, 938, 935, 937}},
            {{8, 4, 6, 25}, {958, 939, 937, 941}},
            {{22, 23, 10, 9}, {942, 943, 956, 955}},
            {{6, 5, 17, 27}, {960, 950, 938, 939}},
            {{17, 29, 30, 26}, {959, 963, 962, 950}},
            {{36, 34, 35, 37}, {970, 968, 967, 969}},
            {{6, 27, 24, 25}, {958, 957, 960, 939}},
            {{30, 19, 13, 26}, {959, 946, 952, 963}},
            {{34, 36, 29, 18}, {951, 962, 969, 967}},
            {{36, 37, 30, 29}, {962, 963, 970, 969}},
            {{34, 18, 19, 35}, {968, 952, 951, 967}},
            {{35, 19, 30, 37}, {970, 963, 952, 968}},
            {{2, 1, 39, 11}, {944, 711, 934, 935}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7680, 6, -81}, 0},
    },
    /* node 27: type 1, parent 26, next sibling -1, first child -1, next root -1 */
    .node27 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 971, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 31, [7] = 24},
            .bbox = {
                {-1880, -5365, -1708, 0}, {1239, 101, 1491, 0}, {-1885, -5365, -1643, 0},
                {1225, -5365, -1719, 0}, {-1806, -5365, 1543, 0}, {-1885, 101, -1643, 0},
            },
        },
        .vertices = {
            {-1481, -3279, -1653, 0}, {788, -2254, 1402, 0}, {284, -2043, 1492, 0},
            {219, -3224, 1414, 0}, {-193, -2741, 1480, 0}, {356, -2544, -727, 0},
            {-172, -3396, -715, 0}, {-803, -3297, 1002, 0}, {-466, -2634, 1276, 0},
            {-1544, -2759, -683, 0}, {-1066, -2506, -856, 0}, {-469, -1306, 1288, 0},
            {284, -2518, -1245, 0}, {917, -2523, -1248, 0}, {-972, -1489, -399, 0},
            {-1155, -1835, -617, 0}, {-1218, -875, -1151, 0}, {590, -3417, -824, 0},
            {457, -3989, -1411, 0}, {997, -4097, -1499, 0}, {-400, -1751, -847, 0},
            {-16, -1785, 138, 0}, {-1236, -2481, 884, 0}, {-777, -2264, 1000, 0},
            {-1108, -3579, -657, 0}, {-684, -3189, -811, 0}, {1020, -2607, -544, 0},
            {28, -4066, -541, 0}, {-355, -1041, -1348, 0}, {534, -4015, -942, 0},
            {1108, -4148, -831, 0}, {-1881, -3111, -1466, 0}, {-1703, -3079, -1156, 0},
            {-1393, -3213, -1346, 0}, {746, -5133, -1621, 0}, {1137, -5315, -1709, 0},
            {818, -5160, -1238, 0}, {1240, -5366, -1127, 0},
        },
        .group0 = { {{121, 184, 236, 0}, 38}, {
            {2065, -2785, -2181, 0}, {3638, -404, 1838, 0}, {-2899, -1414, 2525, 0},
            {1343, -2590, 2875, 0}, {-1552, 2772, 2586, 0}, {-3934, -854, -754, 0},
            {-829, 1578, -3688, 0}, {-2125, -2493, 2459, 0}, {48, 2107, 3512, 0},
            {-3612, 664, -1814, 0}, {394, 2872, -2893, 0}, {-2209, 206, 3443, 0},
            {-2889, -1387, -2551, 0}, {3136, 671, -2548, 0}, {-2587, -1365, 2867, 0},
            {-1687, -1059, 3579, 0}, {-3641, 1825, -434, 0}, {-1233, -2920, 2594, 0},
            {-3758, -197, -1618, 0}, {1851, 684, -3589, 0}, {518, -3992, 755, 0},
            {-3267, -2306, 885, 0}, {-2983, 910, 2656, 0}, {41, 3864, 1357, 0},
            {-2232, -2668, -2162, 0}, {1609, 1359, -3513, 0}, {3990, -451, 807, 0},
            {187, -3789, -1546, 0}, {269, 479, -4059, 0}, {-3016, -822, 2646, 0},
            {2732, -474, 3014, 0}, {-3752, -1642, -20, 0}, {-1587, -2355, 2952, 0},
            {1546, -3406, 1669, 0}, {-3131, -2154, -1527, 0}, {1665, -1136, -3566, 0},
            {-2792, -2417, 1772, 0}, {263, -3287, 2430, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5637, 38), BAG2_COPY_IN(5645, 39), BAG2_COPY_IN(5636, 40),
            BAG2_COPY_IN(5638, 41), BAG2_COPY_IN(5646, 42),
        },
        .prims06 = {
            {{0, 0, 33, 20}, {971, 1004, 991}, {0, 0}},
            {{0, 20, 28, 0}, {991, 999, 971}, {0, 0}},
            {{0, 11, 38, 39}, {982, 831, 839}, {0, 0}},
            {{0, 14, 21, 20}, {985, 992, 991}, {0, 0}},
            {{0, 20, 15, 14}, {991, 986, 985}, {0, 0}},
            {{0, 16, 28, 41}, {987, 999, 832}, {0, 0}},
            {{0, 1, 39, 42}, {972, 839, 840}, {0, 0}},
            {{0, 27, 24, 7}, {998, 995, 978}, {0, 0}},
            {{0, 22, 23, 8}, {993, 994, 979}, {0, 0}},
            {{0, 11, 2, 21}, {982, 973, 992}, {0, 0}},
            {{0, 17, 27, 3}, {988, 998, 974}, {0, 0}},
            {{0, 28, 12, 13}, {999, 983, 984}, {0, 0}},
            {{0, 8, 7, 22}, {979, 978, 993}, {0, 0}},
            {{0, 28, 20, 12}, {999, 991, 983}, {0, 0}},
            {{0, 42, 13, 26}, {840, 984, 997}, {0, 0}},
            {{0, 5, 21, 2}, {976, 992, 973}, {0, 0}},
            {{0, 40, 11, 21}, {830, 982, 992}, {0, 0}},
            {{0, 14, 15, 16}, {985, 986, 987}, {0, 0}},
            {{0, 21, 12, 20}, {992, 983, 991}, {0, 0}},
            {{0, 19, 13, 12}, {990, 984, 983}, {0, 0}},
            {{0, 12, 21, 5}, {983, 992, 976}, {0, 0}},
            {{0, 7, 3, 27}, {978, 974, 998}, {0, 0}},
            {{0, 12, 18, 19}, {983, 989, 990}, {0, 0}},
            {{0, 17, 29, 18}, {988, 1000, 989}, {0, 0}},
            {{0, 40, 38, 11}, {830, 831, 982}, {0, 0}},
            {{0, 14, 16, 40}, {985, 987, 830}, {0, 0}},
            {{0, 40, 21, 14}, {830, 992, 985}, {0, 0}},
            {{0, 41, 40, 16}, {832, 830, 987}, {0, 0}},
            {{0, 42, 41, 28}, {840, 832, 999}, {0, 0}},
            {{0, 42, 26, 1}, {840, 997, 972}, {0, 0}},
            {{0, 42, 28, 13}, {840, 999, 984}, {0, 0}},
        },
        .prims07 = {
            {{32, 15, 20, 33}, {1004, 991, 986, 1003}},
            {{31, 0, 28, 16}, {987, 999, 971, 1002}},
            {{32, 31, 16, 15}, {986, 987, 1002, 1003}},
            {{2, 1, 3, 4}, {975, 974, 972, 973}},
            {{33, 0, 31, 32}, {1003, 1002, 971, 1004}},
            {{23, 10, 25, 8}, {979, 996, 981, 994}},
            {{9, 22, 7, 24}, {995, 978, 993, 980}},
            {{26, 17, 3, 1}, {972, 974, 988, 997}},
            {{5, 17, 18, 12}, {983, 989, 988, 976}},
            {{10, 9, 24, 25}, {996, 995, 980, 981}},
            {{4, 3, 7, 8}, {979, 978, 974, 975}},
            {{4, 6, 5, 2}, {973, 976, 977, 975}},
            {{8, 25, 6, 4}, {975, 977, 996, 979}},
            {{22, 9, 10, 23}, {994, 981, 980, 993}},
            {{6, 27, 17, 5}, {976, 988, 998, 977}},
            {{17, 26, 30, 29}, {1000, 1001, 997, 988}},
            {{36, 37, 35, 34}, {1005, 1006, 1008, 1007}},
            {{6, 25, 24, 27}, {998, 995, 996, 977}},
            {{30, 26, 13, 19}, {990, 984, 997, 1001}},
            {{34, 18, 29, 36}, {1007, 1000, 989, 1005}},
            {{36, 29, 30, 37}, {1008, 1001, 1000, 1007}},
            {{34, 35, 19, 18}, {989, 990, 1006, 1005}},
            {{35, 37, 30, 19}, {990, 1001, 1008, 1006}},
            {{2, 11, 39, 1}, {972, 839, 982, 973}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7680, -5, -87}, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3467, -121}, 0},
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
