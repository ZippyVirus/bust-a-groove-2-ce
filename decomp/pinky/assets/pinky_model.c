/* Pinky model: BAG1 PLAYER2/P_PINKA2.DFS child 0 in the BAG2 layout (bag1conv). */
/* Generated once by tools/pinky_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: include/bag2_assets.h. */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 19 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group1;
    u32 copy_out[25];
    Bag2Prim08 prims08[49];
    Bag2Prim09 prims09[2];
    Bag2NodeTransform transform;
} PinkyModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    u32 copy_out[13];
    u32 copy_in[9];
    Bag2Prim06 prims06[24];
    Bag2Prim07 prims07[1];
    Bag2NodeTransform transform;
} PinkyModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group4;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[10];
    Bag2Prim07 prims07[3];
    Bag2Prim08 prims08[17];
    Bag2NodeTransform transform;
} PinkyModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group4;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[10];
    Bag2Prim07 prims07[3];
    Bag2Prim08 prims08[17];
    Bag2NodeTransform transform;
} PinkyModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[22];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[21];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} PinkyModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[30];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[28];
    Bag2Prim07 prims07[18];
    Bag2NodeTransform transform;
} PinkyModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[22];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[21];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} PinkyModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[30];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group0;
    u32 copy_in[6];
    Bag2Prim06 prims06[28];
    Bag2Prim07 prims07[18];
    Bag2NodeTransform transform;
} PinkyModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[9];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group4;  /* B group */
    u32 copy_out[7];
    u32 copy_in[2];
    Bag2Prim05 prims05[1];
    Bag2Prim06 prims06[3];
    Bag2Prim08 prims08[1];
    Bag2NodeTransform transform;
} PinkyModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group6;
    u32 copy_out[5];
    u32 copy_in[12];
    Bag2Prim05 prims05[6];
    Bag2Prim06 prims06[9];
    Bag2Prim08 prims08[34];
    Bag2NodeTransform transform;
} PinkyModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group6;
    u32 copy_out[5];
    u32 copy_in[12];
    Bag2Prim05 prims05[6];
    Bag2Prim06 prims06[9];
    Bag2Prim08 prims08[34];
    Bag2NodeTransform transform;
} PinkyModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[38];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group2;  /* B group */
    u32 copy_out[9];
    u32 copy_in[7];
    Bag2Prim06 prims06[28];
    Bag2Prim07 prims07[23];
    Bag2NodeTransform transform;
} PinkyModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[248];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[79]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[82]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[48]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[48]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[36]; } group9;  /* B group */
    u32 copy_in[7];
    Bag2Prim04 prims04[143];
    Bag2Prim05 prims05[23];
    Bag2Prim06 prims06[81];
    Bag2Prim07 prims07[74];
    Bag2Prim08 prims08[75];
    Bag2Prim09 prims09[8];
    Bag2NodeTransform transform;
} PinkyModelNode12;

/* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[40];
    Bag2NodeTransform transform;
} PinkyModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[31];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group1;  /* B group */
    u32 copy_out[5];
    u32 copy_in[6];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[22];
    Bag2NodeTransform transform;
} PinkyModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[30];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} PinkyModelNode15;

/* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[40];
    Bag2NodeTransform transform;
} PinkyModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[31];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group1;  /* B group */
    u32 copy_out[5];
    u32 copy_in[6];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[22];
    Bag2NodeTransform transform;
} PinkyModelNode17;

/* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[30];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} PinkyModelNode18;

/* node 19: type 1, parent -1, next sibling -1, first child 20, next root 23 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} PinkyModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[39];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[39];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} PinkyModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[43];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[43]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[41];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} PinkyModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[43];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[43]; } group0;
    u32 copy_in[5];
    Bag2Prim06 prims06[41];
    Bag2Prim07 prims07[24];
    Bag2NodeTransform transform;
} PinkyModelNode22;

/* node 23: type 4, parent -1, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[13];
    Bag2FlatPrim tris[18];
    Bag2FlatPrim quads[2];
    Bag2NodeTransform transform;
} PinkyModelNode23;

/* node 24: type 4, parent 23, next sibling 25, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} PinkyModelNode24;

/* node 25: type 4, parent 23, next sibling 26, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} PinkyModelNode25;

/* node 26: type 4, parent 23, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} PinkyModelNode26;

/* node 27: type 4, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[19];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} PinkyModelNode27;

/* node 28: type 4, parent 25, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[19];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} PinkyModelNode28;

/* node 29: type 4, parent 24, next sibling -1, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} PinkyModelNode29;

/* node 30: type 4, parent 29, next sibling 31, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} PinkyModelNode30;

/* node 31: type 4, parent 29, next sibling 32, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} PinkyModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[31];
    Bag2FlatPrim tris[40];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} PinkyModelNode32;

/* node 33: type 4, parent 32, next sibling -1, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} PinkyModelNode33;

/* node 34: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} PinkyModelNode34;

/* node 35: type 4, parent 31, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} PinkyModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} PinkyModelNode36;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[37];
    PinkyModelNode00 node00;
    PinkyModelNode01 node01;
    PinkyModelNode02 node02;
    PinkyModelNode03 node03;
    PinkyModelNode04 node04;
    PinkyModelNode05 node05;
    PinkyModelNode06 node06;
    PinkyModelNode07 node07;
    PinkyModelNode08 node08;
    PinkyModelNode09 node09;
    PinkyModelNode10 node10;
    PinkyModelNode11 node11;
    PinkyModelNode12 node12;
    PinkyModelNode13 node13;
    PinkyModelNode14 node14;
    PinkyModelNode15 node15;
    PinkyModelNode16 node16;
    PinkyModelNode17 node17;
    PinkyModelNode18 node18;
    PinkyModelNode19 node19;
    PinkyModelNode20 node20;
    PinkyModelNode21 node21;
    PinkyModelNode22 node22;
    PinkyModelNode23 node23;
    PinkyModelNode24 node24;
    PinkyModelNode25 node25;
    PinkyModelNode26 node26;
    PinkyModelNode27 node27;
    PinkyModelNode28 node28;
    PinkyModelNode29 node29;
    PinkyModelNode30 node30;
    PinkyModelNode31 node31;
    PinkyModelNode32 node32;
    PinkyModelNode33 node33;
    PinkyModelNode34 node34;
    PinkyModelNode35 node35;
    PinkyModelNode36 node36;
} PinkyModel;
_Static_assert(sizeof(PinkyModel) == 51924, "PinkyModel: model block size");

const PinkyModel pinky_model = {
    .node_count = 37,
    .links = {
        {-1, -1, 1, 19}, {0, 2, 8, -1}, {0, 3, 6, -1}, {0, -1, 4, -1}, {3, -1, 5, -1},
        {4, -1, -1, -1}, {2, -1, 7, -1}, {6, -1, -1, -1}, {1, -1, 9, -1}, {8, 10, 16, -1},
        {8, 11, 13, -1}, {8, -1, 12, -1}, {11, -1, -1, -1}, {10, -1, 14, -1}, {13, -1, 15, -1},
        {14, -1, -1, -1}, {9, -1, 17, -1}, {16, -1, 18, -1}, {17, -1, -1, -1}, {-1, -1, 20, 23},
        {19, -1, 21, -1}, {20, -1, 22, -1}, {21, -1, -1, -1}, {-1, -1, 24, -1}, {23, 25, 29, -1},
        {23, 26, 28, -1}, {23, -1, 27, -1}, {26, -1, -1, -1}, {25, -1, -1, -1}, {24, -1, 30, -1},
        {29, 31, -1, -1}, {29, 32, 35, -1}, {29, -1, 33, -1}, {32, -1, 34, -1}, {33, -1, -1, -1},
        {31, -1, 36, -1}, {35, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 19 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 0, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 25, .copy_in_count = 0,
            .prim_count = {[8] = 49, [9] = 2},
            .bbox = {
                {-4035, -2066, -2963, 0}, {4035, 4433, 2986, 0}, {-4035, -2066, -2963, 0},
                {4035, -2066, -2963, 0}, {-4035, -2066, 2986, 0}, {-4035, 4433, -2963, 0},
            },
        },
        .vertices = {
            {-3314, 2414, 569, 0}, {-3979, -864, -1913, 0}, {-2100, 675, 2224, 0},
            {-4036, 1089, -62, 0}, {-2734, -99, -2862, 0}, {-3177, 1492, -1589, 0},
            {-276, -2008, 894, 0}, {-732, -2066, -1289, 0}, {-2548, -1731, -2314, 0},
            {-445, -1774, 1505, 0}, {-2150, 4021, 690, 0}, {-1098, 3134, 2987, 0},
            {-3169, 1262, 1855, 0}, {-1324, 4370, -229, 0}, {3314, 2414, 569, 0},
            {3979, -864, -1913, 0}, {2100, 675, 2224, 0}, {4036, 1089, -62, 0},
            {2734, -31, -2862, 0}, {3177, 1492, -1589, 0}, {276, -2008, 894, 0},
            {732, -2066, -1289, 0}, {2548, -1731, -2314, 0}, {445, -1774, 1505, 0},
            {2150, 4021, 690, 0}, {1098, 3134, 2987, 0}, {3169, 1262, 1855, 0},
            {1324, 4370, -229, 0}, {0, 1266, -2813, 0}, {0, 2678, -1726, 0}, {0, -1465, -2179, 0},
            {0, -199, -2964, 0}, {0, 4434, -421, 0}, {0, -2023, 1435, 0}, {-2003, 3500, 2121, 0},
            {2003, 3500, 2121, 0}, {2651, 1826, 2437, 0}, {-2651, 1826, 2437, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 38}, {
            {-3486, 2147, 130, 0}, {-2953, 504, -2793, 0}, {-646, -1256, 3845, 0},
            {-3668, 1765, -451, 0}, {-1347, 303, -3856, 0}, {-2378, 2205, -2502, 0},
            {-1311, -3840, 562, 0}, {691, -3954, -817, 0}, {-292, -2238, -3418, 0},
            {-714, -2237, 3356, 0}, {-3477, 2140, 333, 0}, {-1042, -267, 3952, 0},
            {-3317, 416, 2367, 0}, {-1987, 2500, -2565, 0}, {3486, 2147, 130, 0},
            {2959, 523, -2784, 0}, {646, -1256, 3845, 0}, {3668, 1765, -451, 0},
            {1353, 342, -3851, 0}, {2381, 2217, -2488, 0}, {1311, -3840, 562, 0},
            {-691, -3954, -817, 0}, {295, -2215, -3432, 0}, {714, -2237, 3356, 0},
            {3477, 2140, 333, 0}, {1042, -267, 3952, 0}, {3317, 416, 2367, 0},
            {1987, 2500, -2565, 0}, {-6, 1816, -3671, 0}, {0, 2399, -3320, 0}, {0, -3422, -2251, 0},
            {3, -1049, -3959, 0}, {0, 2444, -3287, 0}, {0, -4000, 882, 0}, {-3130, 1608, 2097, 0},
            {3130, 1608, 2097, 0}, {2882, 778, 2804, 0}, {-2882, 778, 2804, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 38}, {
            {-4531, 2791, 169, 0}, {-3839, 655, -3631, 0}, {-840, -1632, 4998, 0},
            {-4769, 2295, -586, 0}, {-1751, 394, -5013, 0}, {-3091, 2866, -3253, 0},
            {-1705, -4991, 730, 0}, {899, -5140, -1062, 0}, {-380, -2909, -4443, 0},
            {-929, -2908, 4363, 0}, {-4520, 2782, 433, 0}, {-1354, -347, 5138, 0},
            {-4312, 540, 3078, 0}, {-2583, 3250, -3334, 0}, {4531, 2791, 169, 0},
            {3846, 681, -3619, 0}, {840, -1632, 4998, 0}, {4769, 2295, -586, 0},
            {1759, 444, -5006, 0}, {3095, 2882, -3235, 0}, {1705, -4991, 730, 0},
            {-899, -5140, -1062, 0}, {384, -2880, -4462, 0}, {929, -2908, 4363, 0},
            {4520, 2782, 433, 0}, {1354, -347, 5138, 0}, {4312, 540, 3078, 0},
            {2583, 3250, -3334, 0}, {-7, 2361, -4773, 0}, {0, 3119, -4316, 0}, {0, -4449, -2926, 0},
            {5, -1364, -5147, 0}, {0, 3177, -4273, 0}, {0, -5200, 1147, 0}, {-4069, 2091, 2726, 0},
            {4069, 2091, 2726, 0}, {3747, 1012, 3645, 0}, {-3747, 1012, 3645, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(25, 25), BAG2_COPY_OUT(35, 35), BAG2_COPY_OUT(24, 24),
            BAG2_COPY_OUT(27, 27), BAG2_COPY_OUT(32, 32), BAG2_COPY_OUT(13, 13),
            BAG2_COPY_OUT(10, 10), BAG2_COPY_OUT(34, 34), BAG2_COPY_OUT(11, 11),
            BAG2_COPY_OUT(20, 20), BAG2_COPY_OUT(23, 23), BAG2_COPY_OUT(16, 16),
            BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(17, 17), BAG2_COPY_OUT(15, 15),
            BAG2_COPY_OUT(22, 22), BAG2_COPY_OUT(21, 21), BAG2_COPY_OUT(6, 6), BAG2_COPY_OUT(9, 9),
            BAG2_COPY_OUT(2, 2), BAG2_COPY_OUT(12, 12), BAG2_COPY_OUT(3, 3), BAG2_COPY_OUT(1, 1),
            BAG2_COPY_OUT(8, 8), BAG2_COPY_OUT(7, 7),
        },
        .prims08 = {
            {{0, 1, 8, 4}, {1, 8, 4}, {39, 46, 42}, {{160, 152}, {178, 168}, {179, 141}}, 0x00, 2},
            {{0, 37, 2, 12}, {37, 2, 12}, {75, 40, 50}, {{174, 96}, {182, 115}, {168, 107}}, 0x00, 2},
            {{0, 30, 21, 22}, {30, 21, 22}, {68, 59, 60}, {{203, 163}, {203, 170}, {234, 168}}, 0x00, 2},
            {{0, 7, 6, 33}, {7, 6, 33}, {45, 44, 71}, {{203, 171}, {200, 164}, {203, 162}}, 0x00, 2},
            {{0, 31, 30, 22}, {31, 30, 22}, {69, 68, 60}, {{203, 159}, {203, 163}, {234, 168}}, 0x00, 2},
            {{0, 24, 27, 14}, {24, 27, 14}, {62, 65, 52}, {{227, 67}, {218, 65}, {239, 93}}, 0x00, 2},
            {{0, 33, 20, 21}, {33, 20, 21}, {71, 58, 59}, {{203, 162}, {206, 164}, {203, 171}}, 0x00, 2},
            {{0, 33, 23, 20}, {33, 23, 20}, {71, 61, 58}, {{203, 162}, {208, 158}, {206, 164}}, 0x00, 2},
            {{0, 28, 31, 18}, {28, 31, 18}, {66, 69, 56}, {{203, 122}, {203, 159}, {228, 141}}, 0x00, 2},
            {{0, 31, 22, 18}, {31, 22, 18}, {69, 60, 56}, {{203, 159}, {234, 168}, {228, 141}}, 0x00, 2},
            {{0, 14, 27, 19}, {14, 27, 19}, {52, 65, 57}, {{239, 93}, {218, 65}, {230, 118}}, 0x00, 2},
            {{0, 4, 8, 31}, {4, 8, 31}, {42, 46, 69}, {{179, 141}, {178, 168}, {203, 159}}, 0x00, 2},
            {{0, 32, 29, 27}, {32, 29, 27}, {70, 67, 65}, {{203, 65}, {203, 100}, {218, 65}}, 0x00, 2},
            {{0, 33, 21, 30}, {33, 21, 30}, {71, 59, 68}, {{203, 162}, {203, 170}, {203, 163}}, 0x00, 2},
            {{0, 15, 17, 19}, {15, 17, 19}, {53, 55, 57}, {{247, 158}, {247, 118}, {230, 118}}, 0x00, 2},
            {{0, 4, 31, 28}, {4, 31, 28}, {42, 69, 66}, {{179, 141}, {203, 159}, {203, 122}}, 0x00, 2},
            {{0, 0, 13, 10}, {0, 13, 10}, {38, 51, 48}, {{167, 94}, {188, 65}, {179, 67}}, 0x00, 2},
            {{0, 8, 7, 30}, {8, 7, 30}, {46, 45, 68}, {{178, 168}, {203, 170}, {203, 163}}, 0x00, 2},
            {{0, 8, 30, 31}, {8, 30, 31}, {46, 68, 69}, {{178, 168}, {203, 163}, {203, 159}}, 0x00, 2},
            {{0, 30, 7, 33}, {30, 7, 33}, {68, 45, 71}, {{203, 163}, {203, 170}, {203, 162}}, 0x00, 2},
            {{0, 29, 19, 27}, {29, 19, 27}, {67, 57, 65}, {{203, 100}, {230, 118}, {218, 65}}, 0x00, 2},
            {{0, 26, 14, 17}, {26, 14, 17}, {64, 52, 55}, {{232, 115}, {239, 93}, {247, 119}}, 0x00, 2},
            {{0, 18, 22, 15}, {18, 22, 15}, {56, 60, 53}, {{228, 141}, {234, 168}, {247, 158}}, 0x00, 2},
            {{0, 6, 9, 33}, {6, 9, 33}, {44, 47, 71}, {{200, 164}, {198, 158}, {203, 162}}, 0x00, 2},
            {{0, 13, 29, 32}, {13, 29, 32}, {51, 67, 70}, {{188, 65}, {203, 100}, {203, 65}}, 0x00, 2},
            {{0, 29, 28, 19}, {29, 28, 19}, {67, 66, 57}, {{203, 100}, {203, 122}, {230, 118}}, 0x00, 2},
            {{0, 14, 19, 17}, {14, 19, 17}, {52, 57, 55}, {{239, 93}, {230, 118}, {247, 118}}, 0x00, 2},
            {{0, 5, 13, 0}, {5, 13, 0}, {43, 51, 38}, {{177, 120}, {188, 65}, {167, 94}}, 0x00, 2},
            {{0, 33, 9, 23}, {33, 9, 23}, {71, 47, 61}, {{201, 162}, {196, 158}, {206, 158}}, 0x00, 2},
            {{0, 13, 5, 29}, {13, 5, 29}, {51, 43, 67}, {{188, 65}, {177, 120}, {203, 100}}, 0x00, 2},
            {{0, 3, 5, 0}, {3, 5, 0}, {41, 43, 38}, {{161, 117}, {177, 120}, {167, 94}}, 0x00, 2},
            {{0, 5, 28, 29}, {5, 28, 29}, {43, 66, 67}, {{177, 120}, {203, 122}, {203, 100}}, 0x00, 2},
            {{0, 1, 4, 5}, {1, 4, 5}, {39, 42, 43}, {{160, 152}, {179, 141}, {177, 120}}, 0x00, 2},
            {{0, 3, 0, 12}, {3, 0, 12}, {41, 38, 50}, {{161, 117}, {167, 94}, {168, 107}}, 0x00, 2},
            {{0, 36, 14, 26}, {36, 14, 26}, {74, 52, 64}, {{226, 96}, {239, 93}, {232, 115}}, 0x00, 2},
            {{0, 18, 19, 28}, {18, 19, 28}, {56, 57, 66}, {{228, 141}, {230, 118}, {203, 122}}, 0x00, 2},
            {{0, 28, 5, 4}, {28, 5, 4}, {66, 43, 42}, {{203, 122}, {177, 120}, {179, 141}}, 0x00, 2},
            {{0, 5, 3, 1}, {5, 3, 1}, {43, 41, 39}, {{177, 120}, {161, 117}, {160, 152}}, 0x00, 2},
            {{0, 19, 18, 15}, {19, 18, 15}, {57, 56, 53}, {{230, 118}, {228, 141}, {247, 158}}, 0x00, 2},
            {{0, 11, 2, 37}, {11, 2, 37}, {49, 40, 75}, {{191, 72}, {182, 115}, {174, 96}}, 0x00, 2},
            {{0, 36, 16, 25}, {36, 16, 25}, {74, 54, 63}, {{226, 96}, {223, 115}, {215, 72}}, 0x00, 2},
            {{0, 24, 14, 36}, {24, 14, 36}, {62, 52, 74}, {{227, 67}, {239, 93}, {226, 96}}, 0x00, 2},
            {{0, 37, 0, 10}, {37, 0, 10}, {75, 38, 48}, {{174, 96}, {167, 94}, {179, 67}}, 0x00, 2},
            {{0, 34, 11, 37}, {34, 11, 37}, {72, 49, 75}, {{181, 70}, {191, 72}, {174, 96}}, 0x00, 2},
            {{0, 36, 25, 35}, {36, 25, 35}, {74, 63, 73}, {{226, 96}, {215, 72}, {225, 70}}, 0x00, 2},
            {{0, 36, 35, 24}, {36, 35, 24}, {74, 73, 62}, {{226, 96}, {225, 70}, {227, 67}}, 0x00, 2},
            {{0, 10, 34, 37}, {10, 34, 37}, {48, 72, 75}, {{179, 67}, {181, 70}, {174, 96}}, 0x00, 2},
            {{0, 12, 0, 37}, {12, 0, 37}, {50, 38, 75}, {{168, 107}, {167, 94}, {174, 96}}, 0x00, 2},
            {{0, 26, 16, 36}, {26, 16, 36}, {64, 54, 74}, {{232, 115}, {223, 115}, {226, 96}}, 0x00, 2},
        },
        .prims09 = {
            {{23, 9, 2, 16}, {16, 2, 9, 23}, {54, 40, 47, 61}, {{223, 115}, {182, 115}, {196, 158}, {206, 158}}, 0x00, 2, {0, 0}},
            {{11, 25, 16, 2}, {2, 16, 25, 11}, {40, 54, 63, 49}, {{182, 115}, {223, 115}, {215, 72}, {191, 72}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 30163, 0}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 76, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 9,
            .prim_count = {[6] = 24, [7] = 1},
            .bbox = {
                {-3033, -1789, -2186, 0}, {3033, 1678, 2186, 0}, {-3033, -1789, -2186, 0},
                {3033, -1789, -2186, 0}, {-3033, -1789, 2186, 0}, {-3033, 1678, -2186, 0},
            },
        },
        .vertices = {
            {-3033, 1679, -833, 0}, {-2699, 1029, -719, 0}, {-1860, 1406, -2186, 0},
            {-2166, 543, 1908, 0}, {-2817, 1000, 809, 0}, {-1346, 513, 2186, 0},
            {3033, 1679, -833, 0}, {2699, 1029, -719, 0}, {1860, 1406, -2186, 0},
            {2166, 543, 1908, 0}, {2817, 1000, 809, 0}, {1346, 513, 2186, 0}, {283, 906, 2151, 0},
            {0, 1419, -2086, 0}, {-283, 906, 2151, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 15}, {
            {-3365, -1957, -1274, 0}, {-3664, -1514, -1031, 0}, {-1958, -1490, -3275, 0},
            {-2751, -1297, 2744, 0}, {-3792, -1511, 336, 0}, {-453, -893, 3972, 0},
            {3365, -1957, -1274, 0}, {3664, -1514, -1031, 0}, {1958, -1490, -3275, 0},
            {2751, -1297, 2744, 0}, {3792, -1511, 336, 0}, {453, -893, 3972, 0},
            {-214, -743, 4022, 0}, {0, -790, -4019, 0}, {214, -743, 4022, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 13}, {
            {-4375, -2544, -1656, 0}, {-2545, -1937, -4257, 0}, {-3576, -1686, 3567, 0},
            {-4930, -1964, 437, 0}, {-589, -1161, 5163, 0}, {4375, -2544, -1656, 0},
            {2545, -1937, -4257, 0}, {3576, -1686, 3567, 0}, {4930, -1964, 437, 0},
            {589, -1161, 5163, 0}, {-279, -966, 5229, 0}, {0, -1027, -5225, 0},
            {279, -966, 5229, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(12, 268), BAG2_COPY_OUT(11, 267), BAG2_COPY_OUT(9, 265),
            BAG2_COPY_OUT(10, 266), BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(8, 264),
            BAG2_COPY_OUT(13, 269), BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(0, 256),
            BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(3, 259), BAG2_COPY_OUT(5, 261),
            BAG2_COPY_OUT(14, 270),
        },
        .copy_in = {
            BAG2_COPY_IN(10, 15), BAG2_COPY_IN(11, 16), BAG2_COPY_IN(13, 17), BAG2_COPY_IN(24, 18),
            BAG2_COPY_IN(25, 19), BAG2_COPY_IN(27, 20), BAG2_COPY_IN(32, 21), BAG2_COPY_IN(34, 22),
            BAG2_COPY_IN(35, 23),
        },
        .prims06 = {
            {{0, 18, 7, 8}, {24, 83, 84}, {0, 0}},
            {{0, 2, 1, 15}, {78, 77, 10}, {0, 0}},
            {{0, 7, 18, 23}, {83, 24, 35}, {0, 0}},
            {{0, 23, 9, 10}, {35, 85, 86}, {0, 0}},
            {{0, 1, 4, 22}, {77, 80, 34}, {0, 0}},
            {{0, 4, 3, 22}, {80, 79, 34}, {0, 0}},
            {{0, 9, 23, 19}, {85, 35, 25}, {0, 0}},
            {{0, 16, 22, 3}, {11, 34, 79}, {0, 0}},
            {{0, 3, 5, 16}, {79, 81, 11}, {0, 0}},
            {{0, 4, 1, 0}, {80, 77, 76}, {0, 0}},
            {{0, 0, 1, 2}, {76, 77, 78}, {0, 0}},
            {{0, 14, 16, 5}, {90, 11, 81}, {0, 0}},
            {{0, 2, 17, 21}, {78, 13, 32}, {0, 0}},
            {{0, 12, 11, 19}, {88, 87, 25}, {0, 0}},
            {{0, 8, 7, 6}, {84, 83, 82}, {0, 0}},
            {{0, 6, 7, 10}, {82, 83, 86}, {0, 0}},
            {{0, 8, 20, 18}, {84, 27, 24}, {0, 0}},
            {{0, 19, 11, 9}, {25, 87, 85}, {0, 0}},
            {{0, 21, 20, 8}, {32, 27, 84}, {0, 0}},
            {{0, 23, 10, 7}, {35, 86, 83}, {0, 0}},
            {{0, 13, 21, 8}, {89, 32, 84}, {0, 0}},
            {{0, 22, 15, 1}, {34, 10, 77}, {0, 0}},
            {{0, 2, 21, 13}, {78, 32, 89}, {0, 0}},
            {{0, 15, 17, 2}, {10, 13, 78}, {0, 0}},
        },
        .prims07 = {
            {{12, 19, 16, 14}, {90, 11, 25, 88}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4924, 1290}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 104, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 10, [7] = 3, [8] = 17},
            .bbox = {
                {-2907, -11378, -2570, 0}, {1491, 1152, 2059, 0}, {-3305, -11378, 1547, 0},
                {-2031, -11378, -3058, 0}, {665, -11378, 2646, 0}, {-3305, 1152, 1547, 0},
            },
        },
        .vertices = {
            {-1683, -5318, 1997, 0}, {-1643, -10876, 1291, 0}, {-2211, -5316, -2410, 0},
            {-620, -10873, 1298, 0}, {172, -5317, 1682, 0}, {1096, -5324, -235, 0},
            {241, -5317, -2221, 0}, {-2513, -11379, 241, 0}, {-697, -10699, -1436, 0},
            {-1583, -10684, -1411, 0}, {-2363, -10684, -1304, 0}, {-26, -11374, 25, 0},
            {575, -2288, 1748, 0}, {1492, -636, -338, 0}, {-2908, -5324, 242, 0},
            {-469, -3624, 2059, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 15}, {
            {-1491, -209, 3809, 0}, {-2258, -357, 3399, 0}, {-2033, -99, -3555, 0},
            {2301, -593, 3336, 0}, {2188, -550, 3419, 0}, {4047, -594, 214, 0},
            {2384, -694, -3258, 0}, {-3915, -255, 1178, 0}, {2070, -890, -3421, 0},
            {-176, -743, -4024, 0}, {-3418, -467, -2209, 0}, {3957, -832, -653, 0},
            {2714, -71, 3067, 0}, {-4041, 39, 665, 0}, {726, -177, 4027, 0},
        } },
        .group1 = { {{127, 51, 25, 0}, 6}, {
            {-1491, -209, 3809, 0}, {4047, -594, 214, 0}, {2714, -71, 3067, 0}, {4027, 200, 721, 0},
            {-4041, 39, 665, 0}, {726, -177, 4027, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {-1939, -272, 4952, 0}, {5261, -772, 278, 0}, {3529, -93, 3987, 0}, {5235, 260, 938, 0},
            {-5254, 50, 864, 0}, {943, -230, 5236, 0},
        } },
        .group3 = { {{127, 51, 25, 0}, 5}, {
            {-2033, -99, -3555, 0}, {4047, -594, 214, 0}, {2384, -694, -3258, 0},
            {4027, 200, 721, 0}, {-4041, 39, 665, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 5}, {
            {-2643, -129, -4621, 0}, {5261, -772, 278, 0}, {3099, -903, -4235, 0},
            {5235, 260, 938, 0}, {-5254, 50, 864, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 513), BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(11, 523),
            BAG2_COPY_OUT(8, 520), BAG2_COPY_OUT(9, 521), BAG2_COPY_OUT(10, 522),
            BAG2_COPY_OUT(7, 519),
        },
        .copy_in = {
            BAG2_COPY_IN(15, 16), BAG2_COPY_IN(16, 17), BAG2_COPY_IN(17, 18), BAG2_COPY_IN(20, 19),
            BAG2_COPY_IN(21, 20), BAG2_COPY_IN(22, 21), BAG2_COPY_IN(23, 22), BAG2_COPY_IN(26, 23),
        },
        .prims06 = {
            {{0, 6, 8, 11}, {110, 112, 115}, {0, 0}},
            {{0, 10, 9, 2}, {114, 113, 106}, {0, 0}},
            {{0, 7, 10, 14}, {111, 114, 117}, {0, 0}},
            {{0, 14, 1, 7}, {117, 105, 111}, {0, 0}},
            {{0, 5, 4, 12}, {109, 108, 116}, {0, 0}},
            {{0, 2, 14, 10}, {106, 117, 114}, {0, 0}},
            {{0, 12, 4, 15}, {116, 108, 118}, {0, 0}},
            {{0, 6, 11, 5}, {110, 115, 109}, {0, 0}},
            {{0, 0, 1, 14}, {104, 105, 117}, {0, 0}},
            {{0, 15, 4, 0}, {118, 108, 104}, {0, 0}},
        },
        .prims07 = {
            {{8, 6, 2, 9}, {113, 106, 110, 112}},
            {{3, 4, 5, 11}, {115, 109, 108, 107}},
            {{3, 1, 0, 4}, {108, 104, 105, 107}},
        },
        .prims08 = {
            {{0, 17, 15, 0}, {16, 124, 119}, {54, 130, 125}, {{208, 147}, {208, 197}, {190, 214}}, 0x00, 2},
            {{0, 16, 6, 5}, {15, 133, 132}, {53, 138, 137}, {{218, 160}, {216, 211}, {232, 211}}, 0x00, 2},
            {{0, 21, 6, 16}, {22, 133, 15}, {60, 138, 53}, {{201, 169}, {216, 211}, {218, 160}}, 0x00, 2},
            {{0, 21, 2, 6}, {22, 131, 133}, {60, 136, 138}, {{201, 169}, {182, 211}, {216, 211}}, 0x00, 2},
            {{0, 14, 2, 20}, {135, 131, 21}, {140, 136, 59}, {{162, 211}, {182, 211}, {183, 171}}, 0x00, 2},
            {{0, 20, 2, 21}, {21, 131, 22}, {59, 136, 60}, {{183, 171}, {182, 211}, {201, 169}}, 0x00, 2},
            {{0, 17, 23, 12}, {16, 26, 121}, {54, 64, 127}, {{208, 147}, {221, 134}, {225, 182}}, 0x00, 2},
            {{0, 14, 19, 22}, {123, 20, 23}, {129, 58, 61}, {{172, 212}, {177, 173}, {184, 173}}, 0x00, 2},
            {{0, 22, 0, 14}, {23, 119, 123}, {61, 125, 129}, {{184, 173}, {190, 214}, {172, 212}}, 0x00, 2},
            {{0, 23, 18, 13}, {26, 17, 122}, {64, 55, 128}, {{221, 134}, {249, 129}, {249, 159}}, 0x00, 2},
            {{0, 13, 18, 16}, {134, 17, 15}, {139, 55, 53}, {{235, 158}, {234, 135}, {218, 160}}, 0x00, 2},
            {{0, 15, 17, 12}, {124, 16, 121}, {130, 54, 127}, {{208, 197}, {208, 147}, {225, 182}}, 0x00, 2},
            {{0, 5, 13, 16}, {132, 134, 15}, {137, 139, 53}, {{232, 211}, {235, 158}, {218, 160}}, 0x00, 2},
            {{0, 0, 22, 17}, {119, 23, 16}, {125, 61, 54}, {{190, 214}, {184, 173}, {208, 147}}, 0x00, 2},
            {{0, 13, 12, 23}, {122, 121, 26}, {128, 127, 64}, {{249, 159}, {225, 182}, {221, 134}}, 0x00, 2},
            {{0, 20, 19, 14}, {21, 20, 135}, {59, 58, 140}, {{183, 171}, {162, 173}, {162, 211}}, 0x00, 2},
            {{0, 12, 13, 5}, {121, 122, 120}, {127, 128, 126}, {{225, 182}, {249, 159}, {249, 210}}, 0x00, 2},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {2816, 109, 256}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 141, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 10, [7] = 3, [8] = 17},
            .bbox = {
                {-2907, -11378, -2059, 0}, {1491, 1152, 2570, 0}, {-3305, -11378, -1547, 0},
                {665, -11378, -2646, 0}, {-2031, -11378, 3058, 0}, {-3305, 1152, -1547, 0},
            },
        },
        .vertices = {
            {-1683, -5318, -1997, 0}, {-1643, -10876, -1291, 0}, {-2211, -5316, 2410, 0},
            {-620, -10873, -1298, 0}, {172, -5317, -1682, 0}, {1096, -5324, 235, 0},
            {241, -5317, 2221, 0}, {-2513, -11379, -241, 0}, {-697, -10699, 1436, 0},
            {-1583, -10684, 1411, 0}, {-2363, -10684, 1304, 0}, {-26, -11374, -25, 0},
            {575, -2288, -1748, 0}, {1492, -636, 338, 0}, {-2908, -5324, -242, 0},
            {-469, -3624, -2059, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 15}, {
            {-1491, -209, -3809, 0}, {-2258, -357, -3399, 0}, {-2033, -99, 3555, 0},
            {2301, -593, -3336, 0}, {2188, -550, -3419, 0}, {4047, -594, -214, 0},
            {2384, -694, 3258, 0}, {-3915, -255, -1178, 0}, {2070, -890, 3421, 0},
            {-176, -743, 4024, 0}, {-3418, -467, 2209, 0}, {3957, -832, 653, 0},
            {2714, -71, -3067, 0}, {-4041, 39, -665, 0}, {726, -177, -4027, 0},
        } },
        .group1 = { {{127, 51, 25, 0}, 6}, {
            {-1491, -209, -3809, 0}, {4047, -594, -214, 0}, {2714, -71, -3067, 0},
            {4027, 200, -721, 0}, {-4041, 39, -665, 0}, {726, -177, -4027, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {-1939, -272, -4952, 0}, {5261, -772, -278, 0}, {3529, -93, -3987, 0},
            {5235, 260, -938, 0}, {-5254, 50, -864, 0}, {943, -230, -5236, 0},
        } },
        .group3 = { {{127, 51, 25, 0}, 5}, {
            {-2033, -99, 3555, 0}, {4047, -594, -214, 0}, {2384, -694, 3258, 0},
            {4027, 200, -721, 0}, {-4041, 39, -665, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 5}, {
            {-2643, -129, 4621, 0}, {5261, -772, -278, 0}, {3099, -903, 4235, 0},
            {5235, 260, -938, 0}, {-5254, 50, -864, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 769), BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(11, 779),
            BAG2_COPY_OUT(8, 776), BAG2_COPY_OUT(9, 777), BAG2_COPY_OUT(10, 778),
            BAG2_COPY_OUT(7, 775),
        },
        .copy_in = {
            BAG2_COPY_IN(1, 16), BAG2_COPY_IN(2, 17), BAG2_COPY_IN(3, 18), BAG2_COPY_IN(6, 19),
            BAG2_COPY_IN(7, 20), BAG2_COPY_IN(8, 21), BAG2_COPY_IN(9, 22), BAG2_COPY_IN(12, 23),
        },
        .prims06 = {
            {{0, 11, 8, 6}, {152, 149, 147}, {0, 0}},
            {{0, 2, 9, 10}, {143, 150, 151}, {0, 0}},
            {{0, 14, 10, 7}, {154, 151, 148}, {0, 0}},
            {{0, 7, 1, 14}, {148, 142, 154}, {0, 0}},
            {{0, 12, 4, 5}, {153, 145, 146}, {0, 0}},
            {{0, 10, 14, 2}, {151, 154, 143}, {0, 0}},
            {{0, 15, 4, 12}, {155, 145, 153}, {0, 0}},
            {{0, 5, 11, 6}, {146, 152, 147}, {0, 0}},
            {{0, 14, 1, 0}, {154, 142, 141}, {0, 0}},
            {{0, 0, 4, 15}, {141, 145, 155}, {0, 0}},
        },
        .prims07 = {
            {{8, 9, 2, 6}, {147, 143, 150, 149}},
            {{3, 11, 5, 4}, {145, 146, 152, 144}},
            {{3, 4, 0, 1}, {142, 141, 145, 144}},
        },
        .prims08 = {
            {{0, 0, 15, 17}, {156, 161, 2}, {162, 167, 40}, {{190, 214}, {208, 197}, {208, 147}}, 0x00, 2},
            {{0, 5, 6, 16}, {169, 170, 1}, {174, 175, 39}, {{232, 211}, {216, 211}, {218, 160}}, 0x00, 2},
            {{0, 16, 6, 21}, {1, 170, 8}, {39, 175, 46}, {{218, 160}, {216, 211}, {201, 169}}, 0x00, 2},
            {{0, 6, 2, 21}, {170, 168, 8}, {175, 173, 46}, {{216, 211}, {182, 211}, {201, 169}}, 0x00, 2},
            {{0, 20, 2, 14}, {7, 168, 172}, {45, 173, 177}, {{183, 171}, {182, 211}, {162, 211}}, 0x00, 2},
            {{0, 21, 2, 20}, {8, 168, 7}, {46, 173, 45}, {{201, 169}, {182, 211}, {183, 171}}, 0x00, 2},
            {{0, 12, 23, 17}, {158, 12, 2}, {164, 50, 40}, {{225, 182}, {221, 134}, {208, 147}}, 0x00, 2},
            {{0, 22, 19, 14}, {9, 6, 160}, {47, 44, 166}, {{184, 173}, {177, 173}, {172, 212}}, 0x00, 2},
            {{0, 14, 0, 22}, {160, 156, 9}, {166, 162, 47}, {{172, 212}, {190, 214}, {184, 173}}, 0x00, 2},
            {{0, 13, 18, 23}, {159, 3, 12}, {165, 41, 50}, {{249, 159}, {249, 129}, {221, 134}}, 0x00, 2},
            {{0, 16, 18, 13}, {1, 3, 171}, {39, 41, 176}, {{218, 160}, {234, 135}, {235, 158}}, 0x00, 2},
            {{0, 12, 17, 15}, {158, 2, 161}, {164, 40, 167}, {{225, 182}, {208, 147}, {208, 197}}, 0x00, 2},
            {{0, 16, 13, 5}, {1, 171, 169}, {39, 176, 174}, {{218, 160}, {235, 158}, {232, 211}}, 0x00, 2},
            {{0, 17, 22, 0}, {2, 9, 156}, {40, 47, 162}, {{208, 147}, {184, 173}, {190, 214}}, 0x00, 2},
            {{0, 23, 12, 13}, {12, 158, 159}, {50, 164, 165}, {{221, 134}, {225, 182}, {249, 159}}, 0x00, 2},
            {{0, 14, 19, 20}, {172, 6, 7}, {177, 44, 45}, {{162, 211}, {162, 173}, {183, 171}}, 0x00, 2},
            {{0, 5, 13, 12}, {157, 159, 158}, {163, 165, 164}, {{249, 210}, {249, 159}, {225, 182}}, 0x00, 2},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-2816, 109, 256}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 22, .normal_base = 178, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 21, [7] = 12},
            .bbox = {
                {-1545, -12530, -1185, 0}, {1788, 829, 2940, 0}, {-1545, -12530, 2940, 0},
                {-1545, -12530, -1185, 0}, {1788, -12530, 2940, 0}, {-1545, 829, 2940, 0},
            },
        },
        .vertices = {
            {934, -4215, -660, 0}, {-1458, -3525, 736, 0}, {-402, -4220, -675, 0},
            {-1084, -2875, 2543, 0}, {-945, -12500, 1316, 0}, {-1106, -3965, -133, 0},
            {861, -2718, 2940, 0}, {-1546, -3243, 1506, 0}, {-598, -11511, 1944, 0},
            {159, -11518, 2018, 0}, {536, -12531, 1405, 0}, {358, -12230, 166, 0},
            {-733, -12232, -179, 0}, {1523, -3956, 176, 0}, {1788, -3473, 1334, 0},
            {1363, -3012, 2235, 0}, {-401, -2711, 2930, 0}, {756, 176, -1186, 0},
            {-391, 180, -1181, 0}, {640, -1109, -901, 0}, {-393, -1110, -902, 0},
            {123, -2028, -900, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 16}, {
            {1736, -306, -3697, 0}, {-4030, -25, -734, 0}, {-1447, -240, -3824, 0},
            {-2877, 286, 2901, 0}, {-3357, -85, -2345, 0}, {1978, 419, 3562, 0},
            {-4018, 90, 792, 0}, {3831, -253, -1427, 0}, {4064, 18, 513, 0}, {3591, 215, 1959, 0},
            {-922, 488, 3961, 0}, {2285, -57, -3399, 0}, {-1920, 144, -3615, 0},
            {1737, -386, -3689, 0}, {-1551, -409, -3769, 0}, {5, -252, -4088, 0},
        } },
        .group1 = { {{193, 89, 119, 0}, 17}, {
            {2952, -520, -6285, 0}, {-6850, -42, -1248, 0}, {-2459, -409, -6502, 0},
            {-4891, 487, 4932, 0}, {-6935, -474, 405, 0}, {-5707, -144, -3987, 0},
            {3362, 712, 6056, 0}, {-6830, 152, 1346, 0}, {-3522, -678, 5968, 0},
            {4052, -911, 5589, 0}, {6874, -974, 528, 0}, {5193, -913, -4548, 0},
            {-4059, -479, -5637, 0}, {6513, -431, -2426, 0}, {6908, 31, 872, 0},
            {6104, 366, 3330, 0}, {-1567, 830, 6734, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 1028), BAG2_COPY_OUT(8, 1032), BAG2_COPY_OUT(9, 1033),
            BAG2_COPY_OUT(10, 1034), BAG2_COPY_OUT(11, 1035), BAG2_COPY_OUT(12, 1036),
        },
        .copy_in = {
            BAG2_COPY_IN(769, 22), BAG2_COPY_IN(771, 23), BAG2_COPY_IN(775, 24),
            BAG2_COPY_IN(776, 25), BAG2_COPY_IN(777, 26), BAG2_COPY_IN(778, 27),
            BAG2_COPY_IN(779, 28),
        },
        .prims06 = {
            {{0, 27, 3, 7}, {151, 181, 184}, {0, 0}},
            {{0, 5, 12, 2}, {199, 206, 196}, {0, 0}},
            {{0, 19, 28, 17}, {191, 152, 189}, {0, 0}},
            {{0, 7, 4, 1}, {201, 198, 195}, {0, 0}},
            {{0, 20, 21, 19}, {192, 193, 191}, {0, 0}},
            {{0, 16, 8, 3}, {210, 202, 197}, {0, 0}},
            {{0, 24, 1, 5}, {148, 179, 182}, {0, 0}},
            {{0, 20, 18, 24}, {192, 190, 148}, {0, 0}},
            {{0, 13, 14, 28}, {185, 186, 152}, {0, 0}},
            {{0, 11, 10, 13}, {205, 204, 207}, {0, 0}},
            {{0, 28, 23, 17}, {152, 144, 189}, {0, 0}},
            {{0, 24, 18, 22}, {148, 190, 142}, {0, 0}},
            {{0, 28, 14, 15}, {152, 186, 187}, {0, 0}},
            {{0, 13, 10, 14}, {207, 204, 208}, {0, 0}},
            {{0, 15, 9, 6}, {209, 203, 200}, {0, 0}},
            {{0, 24, 5, 2}, {148, 182, 180}, {0, 0}},
            {{0, 0, 19, 21}, {178, 191, 193}, {0, 0}},
            {{0, 13, 0, 11}, {207, 194, 205}, {0, 0}},
            {{0, 2, 20, 24}, {180, 192, 148}, {0, 0}},
            {{0, 21, 20, 2}, {193, 192, 180}, {0, 0}},
            {{0, 21, 2, 0}, {193, 180, 178}, {0, 0}},
        },
        .prims07 = {
            {{12, 11, 0, 2}, {196, 194, 205, 206}},
            {{16, 3, 27, 26}, {150, 151, 181, 188}},
            {{9, 15, 14, 10}, {204, 208, 209, 203}},
            {{5, 1, 4, 12}, {206, 198, 195, 199}},
            {{8, 4, 7, 3}, {197, 201, 198, 202}},
            {{22, 18, 17, 23}, {144, 189, 190, 142}},
            {{15, 6, 25, 28}, {152, 149, 183, 187}},
            {{25, 6, 16, 26}, {150, 188, 183, 149}},
            {{0, 13, 28, 19}, {191, 152, 185, 178}},
            {{9, 8, 16, 6}, {200, 210, 202, 203}},
            {{1, 24, 27, 7}, {184, 151, 148, 179}},
            {{19, 17, 18, 20}, {192, 190, 189, 191}},
        },
        .transform = {{1, 0, 0}, 0, {4096, 4096, 4096}, 0, {-1341, -11511, -202}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 30, .normal_base = 211, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 28, [7] = 18},
            .bbox = {
                {-928, -5857, -6960, 0}, {2732, 1393, 1702, 0}, {-1450, -5857, 1393, 0},
                {36, -5857, -7177, 0}, {1844, -5857, 1964, 0}, {-1450, 1393, 1393, 0},
            },
        },
        .vertices = {
            {489, -5857, 434, 0}, {89, -5857, 414, 0}, {99, -5857, 745, 0}, {-195, -2641, 1442, 0},
            {786, -2886, 563, 0}, {-162, -2803, 568, 0}, {1936, -5848, -6689, 0},
            {2056, -5330, -6827, 0}, {477, -5857, 731, 0}, {726, -5848, -6807, 0},
            {732, -5332, -6961, 0}, {773, -1688, -2700, 0}, {-928, -1483, -1617, 0},
            {-485, -1680, -2690, 0}, {1461, -2247, 372, 0}, {1273, -823, 1009, 0},
            {-919, -830, 690, 0}, {-758, -2282, -1226, 0}, {736, -2649, 1436, 0},
            {1255, -1579, 1144, 0}, {-913, -1569, 827, 0}, {-394, -4512, -4631, 0},
            {2732, -4705, -3154, 0}, {-231, -828, 1469, 0}, {1625, -1651, -1045, 0},
            {-230, -1572, 1605, 0}, {946, -1577, 1702, 0}, {959, -825, 1567, 0},
            {-605, -5853, -3353, 0}, {2518, -5852, -2028, 0},
        },
        .group0 = { {{193, 89, 119, 0}, 30}, {
            {4344, -4608, -2895, 0}, {-4233, -4514, -3192, 0}, {-3609, -4772, 3562, 0},
            {-5010, -2547, 4111, 0}, {4886, -3959, -2991, 0}, {-4175, -4059, -3819, 0},
            {3359, -5022, -3462, 0}, {4652, 858, -5110, 0}, {3579, -4666, 3729, 0},
            {-2680, -4759, -4319, 0}, {-2959, 1345, -6158, 0}, {2828, 3632, -5225, 0},
            {-6876, 294, -1061, 0}, {-4918, 1872, -4560, 0}, {5582, -3605, 2082, 0},
            {6584, 1487, 1711, 0}, {-6554, 1296, 1964, 0}, {-5676, -3950, 819, 0},
            {4389, -2558, 4762, 0}, {6574, -160, 2289, 0}, {-6529, -1103, 2155, 0},
            {-2912, 3823, -5039, 0}, {5765, 3172, -2278, 0}, {-3078, 1528, 6056, 0},
            {6726, 1800, -21, 0}, {-3084, -41, 6243, 0}, {3322, -471, 6101, 0},
            {3158, 1791, 5942, 0}, {-5618, -4045, 744, 0}, {4156, -4177, 3710, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1028, 30), BAG2_COPY_IN(1032, 31), BAG2_COPY_IN(1033, 32),
            BAG2_COPY_IN(1034, 33), BAG2_COPY_IN(1035, 34), BAG2_COPY_IN(1036, 35),
        },
        .prims06 = {
            {{0, 24, 11, 22}, {235, 222, 233}, {0, 0}},
            {{0, 34, 11, 24}, {205, 222, 235}, {0, 0}},
            {{0, 33, 34, 24}, {204, 205, 235}, {0, 0}},
            {{0, 35, 13, 11}, {206, 224, 222}, {0, 0}},
            {{0, 29, 14, 24}, {240, 225, 235}, {0, 0}},
            {{0, 19, 15, 24}, {230, 226, 235}, {0, 0}},
            {{0, 3, 5, 17}, {214, 216, 228}, {0, 0}},
            {{0, 35, 30, 12}, {206, 198, 223}, {0, 0}},
            {{0, 30, 31, 16}, {198, 202, 227}, {0, 0}},
            {{0, 11, 34, 35}, {222, 205, 206}, {0, 0}},
            {{0, 17, 14, 29}, {228, 225, 240}, {0, 0}},
            {{0, 3, 20, 25}, {214, 231, 236}, {0, 0}},
            {{0, 15, 32, 33}, {226, 203, 204}, {0, 0}},
            {{0, 12, 16, 20}, {223, 227, 231}, {0, 0}},
            {{0, 11, 13, 21}, {222, 224, 232}, {0, 0}},
            {{0, 21, 22, 11}, {232, 233, 222}, {0, 0}},
            {{0, 13, 12, 17}, {224, 223, 228}, {0, 0}},
            {{0, 17, 20, 3}, {228, 231, 214}, {0, 0}},
            {{0, 23, 16, 31}, {234, 227, 202}, {0, 0}},
            {{0, 29, 28, 17}, {240, 239, 228}, {0, 0}},
            {{0, 16, 12, 30}, {227, 223, 198}, {0, 0}},
            {{0, 14, 19, 24}, {225, 230, 235}, {0, 0}},
            {{0, 32, 15, 27}, {203, 226, 238}, {0, 0}},
            {{0, 24, 22, 29}, {235, 233, 240}, {0, 0}},
            {{0, 14, 4, 18}, {225, 215, 229}, {0, 0}},
            {{0, 20, 17, 12}, {231, 228, 223}, {0, 0}},
            {{0, 12, 13, 35}, {223, 224, 206}, {0, 0}},
            {{0, 24, 15, 33}, {235, 226, 204}, {0, 0}},
        },
        .prims07 = {
            {{9, 28, 29, 6}, {217, 240, 239, 220}},
            {{0, 4, 5, 1}, {212, 216, 215, 211}},
            {{13, 17, 28, 21}, {232, 239, 228, 224}},
            {{0, 8, 18, 4}, {215, 229, 219, 211}},
            {{25, 23, 27, 26}, {237, 238, 234, 236}},
            {{3, 25, 26, 18}, {229, 237, 236, 214}},
            {{26, 27, 15, 19}, {230, 226, 238, 237}},
            {{7, 6, 29, 22}, {233, 240, 217, 218}},
            {{10, 21, 28, 9}, {220, 239, 232, 221}},
            {{10, 7, 22, 21}, {232, 233, 218, 221}},
            {{19, 14, 18, 26}, {237, 229, 225, 230}},
            {{8, 2, 3, 18}, {229, 214, 213, 219}},
            {{20, 16, 23, 25}, {236, 234, 227, 231}},
            {{1, 5, 3, 2}, {213, 214, 216, 212}},
            {{32, 27, 23, 31}, {202, 234, 238, 203}},
            {{9, 6, 7, 10}, {221, 218, 217, 220}},
            {{8, 0, 1, 2}, {213, 212, 211, 219}},
            {{4, 14, 17, 5}, {216, 228, 225, 215}},
        },
        .transform = {{-1, 0, 0}, 0, {4096, 4096, 4096}, 0, {-374, -12906, 1195}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 22, .normal_base = 241, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 21, [7] = 12},
            .bbox = {
                {-1545, -12530, -2940, 0}, {1788, 829, 1185, 0}, {-1545, -12530, -2940, 0},
                {1788, -12530, -2940, 0}, {-1545, -12530, 1185, 0}, {-1545, 829, -2940, 0},
            },
        },
        .vertices = {
            {934, -4215, 660, 0}, {-1458, -3525, -736, 0}, {-402, -4220, 675, 0},
            {-1084, -2875, -2543, 0}, {-945, -12500, -1316, 0}, {-1106, -3965, 133, 0},
            {861, -2718, -2940, 0}, {-1546, -3243, -1506, 0}, {-598, -11511, -1944, 0},
            {159, -11518, -2018, 0}, {536, -12531, -1405, 0}, {358, -12230, -166, 0},
            {-733, -12232, 179, 0}, {1523, -3956, -176, 0}, {1788, -3473, -1334, 0},
            {1363, -3012, -2235, 0}, {-401, -2711, -2930, 0}, {756, 176, 1186, 0},
            {-391, 180, 1181, 0}, {640, -1109, 901, 0}, {-393, -1110, 902, 0}, {123, -2028, 900, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 16}, {
            {1773, -304, 3680, 0}, {-4030, -25, 734, 0}, {-1469, -239, 3816, 0},
            {-2877, 286, -2901, 0}, {-3357, -85, 2345, 0}, {2028, 418, -3534, 0},
            {-4018, 90, -792, 0}, {3833, -254, 1420, 0}, {4065, 19, -502, 0}, {3592, 220, -1956, 0},
            {-926, 487, -3960, 0}, {2347, -57, 3356, 0}, {-1961, 148, 3593, 0},
            {1787, -386, 3666, 0}, {-1586, -409, 3754, 0}, {5, -252, 4088, 0},
        } },
        .group1 = { {{193, 89, 119, 0}, 17}, {
            {3014, -517, 6256, 0}, {-6850, -42, 1248, 0}, {-2498, -405, 6487, 0},
            {-4891, 487, -4932, 0}, {-6935, -474, -405, 0}, {-5707, -144, 3987, 0},
            {3447, 710, -6008, 0}, {-6830, 152, -1346, 0}, {-3522, -678, -5968, 0},
            {4107, -911, -5549, 0}, {6876, -974, -505, 0}, {5258, -916, 4472, 0},
            {-4059, -479, 5637, 0}, {6517, -432, 2414, 0}, {6911, 32, -854, 0},
            {6107, 374, -3325, 0}, {-1575, 827, -6732, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 1540), BAG2_COPY_OUT(8, 1544), BAG2_COPY_OUT(9, 1545),
            BAG2_COPY_OUT(10, 1546), BAG2_COPY_OUT(11, 1547), BAG2_COPY_OUT(12, 1548),
        },
        .copy_in = {
            BAG2_COPY_IN(513, 22), BAG2_COPY_IN(515, 23), BAG2_COPY_IN(519, 24),
            BAG2_COPY_IN(520, 25), BAG2_COPY_IN(521, 26), BAG2_COPY_IN(522, 27),
            BAG2_COPY_IN(523, 28),
        },
        .prims06 = {
            {{0, 7, 3, 27}, {247, 244, 114}, {0, 0}},
            {{0, 2, 12, 5}, {259, 269, 262}, {0, 0}},
            {{0, 17, 28, 19}, {252, 115, 254}, {0, 0}},
            {{0, 1, 4, 7}, {258, 261, 264}, {0, 0}},
            {{0, 19, 21, 20}, {254, 256, 255}, {0, 0}},
            {{0, 3, 8, 16}, {260, 265, 273}, {0, 0}},
            {{0, 5, 1, 24}, {245, 242, 111}, {0, 0}},
            {{0, 24, 18, 20}, {111, 253, 255}, {0, 0}},
            {{0, 28, 14, 13}, {115, 249, 248}, {0, 0}},
            {{0, 13, 10, 11}, {270, 267, 268}, {0, 0}},
            {{0, 17, 23, 28}, {252, 107, 115}, {0, 0}},
            {{0, 22, 18, 24}, {105, 253, 111}, {0, 0}},
            {{0, 15, 14, 28}, {250, 249, 115}, {0, 0}},
            {{0, 14, 10, 13}, {271, 267, 270}, {0, 0}},
            {{0, 6, 9, 15}, {263, 266, 272}, {0, 0}},
            {{0, 2, 5, 24}, {243, 245, 111}, {0, 0}},
            {{0, 21, 19, 0}, {256, 254, 241}, {0, 0}},
            {{0, 11, 0, 13}, {268, 257, 270}, {0, 0}},
            {{0, 24, 20, 2}, {111, 255, 243}, {0, 0}},
            {{0, 2, 20, 21}, {243, 255, 256}, {0, 0}},
            {{0, 0, 2, 21}, {241, 243, 256}, {0, 0}},
        },
        .prims07 = {
            {{12, 2, 0, 11}, {268, 257, 259, 269}},
            {{16, 26, 27, 3}, {244, 114, 113, 251}},
            {{9, 10, 14, 15}, {272, 271, 267, 266}},
            {{5, 12, 4, 1}, {258, 261, 269, 262}},
            {{8, 3, 7, 4}, {261, 264, 260, 265}},
            {{22, 23, 17, 18}, {253, 252, 107, 105}},
            {{15, 28, 25, 6}, {246, 112, 115, 250}},
            {{25, 26, 16, 6}, {246, 251, 113, 112}},
            {{0, 19, 28, 13}, {248, 115, 254, 241}},
            {{9, 6, 16, 8}, {265, 273, 263, 266}},
            {{1, 7, 27, 24}, {111, 114, 247, 242}},
            {{19, 20, 18, 17}, {252, 253, 255, 254}},
        },
        .transform = {{-1, 0, 0}, 0, {4096, 4096, 4096}, 0, {-1341, -11511, 202}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 30, .normal_base = 274, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 28, [7] = 18},
            .bbox = {
                {-928, -5857, -1702, 0}, {2732, 1393, 6960, 0}, {-1450, -5857, -1393, 0},
                {1844, -5857, -1964, 0}, {36, -5857, 7177, 0}, {-1450, 1393, -1393, 0},
            },
        },
        .vertices = {
            {489, -5857, -434, 0}, {89, -5857, -414, 0}, {99, -5857, -745, 0},
            {-195, -2641, -1442, 0}, {786, -2886, -563, 0}, {-162, -2803, -568, 0},
            {1936, -5848, 6689, 0}, {2056, -5330, 6827, 0}, {477, -5857, -731, 0},
            {726, -5848, 6807, 0}, {732, -5332, 6961, 0}, {773, -1688, 2700, 0},
            {-928, -1483, 1617, 0}, {-485, -1680, 2690, 0}, {1461, -2247, -372, 0},
            {1273, -823, -1009, 0}, {-919, -830, -690, 0}, {-758, -2282, 1226, 0},
            {736, -2649, -1436, 0}, {1255, -1579, -1144, 0}, {-913, -1569, -827, 0},
            {-394, -4512, 4631, 0}, {2732, -4705, 3154, 0}, {-231, -828, -1469, 0},
            {1625, -1651, 1045, 0}, {-230, -1572, -1605, 0}, {946, -1577, -1702, 0},
            {959, -825, -1567, 0}, {-605, -5853, 3353, 0}, {2518, -5852, 2028, 0},
        },
        .group0 = { {{193, 89, 119, 0}, 30}, {
            {4535, -4428, 2882, 0}, {-4423, -4328, 3192, 0}, {-3845, -4663, -3457, 0},
            {-5110, -2547, -3985, 0}, {5008, -3914, 2843, 0}, {-4363, -4011, 3656, 0},
            {3519, -4955, 3399, 0}, {4796, 859, 4974, 0}, {3798, -4560, -3642, 0},
            {-2841, -4681, 4302, 0}, {-3118, 1364, 6075, 0}, {2890, 3626, 5195, 0},
            {-6877, 294, 1051, 0}, {-5053, 1780, 4448, 0}, {5671, -3456, -2094, 0},
            {6588, 1484, -1698, 0}, {-6568, 1294, -1918, 0}, {-5741, -3865, -768, 0},
            {4513, -2551, -4648, 0}, {6579, -152, -2276, 0}, {-6541, -1106, -2116, 0},
            {-3146, 3698, 4991, 0}, {5854, 3061, 2202, 0}, {-3137, 1521, -6028, 0},
            {6730, 1786, -1, 0}, {-3147, -41, -6212, 0}, {3447, -482, -6031, 0},
            {3281, 1783, -5877, 0}, {-5747, -3882, -627, 0}, {4402, -3996, -3625, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1540, 30), BAG2_COPY_IN(1544, 31), BAG2_COPY_IN(1545, 32),
            BAG2_COPY_IN(1546, 33), BAG2_COPY_IN(1547, 34), BAG2_COPY_IN(1548, 35),
        },
        .prims06 = {
            {{0, 22, 11, 24}, {296, 285, 298}, {0, 0}},
            {{0, 24, 11, 34}, {298, 285, 268}, {0, 0}},
            {{0, 24, 34, 33}, {298, 268, 267}, {0, 0}},
            {{0, 11, 13, 35}, {285, 287, 269}, {0, 0}},
            {{0, 24, 14, 29}, {298, 288, 303}, {0, 0}},
            {{0, 24, 15, 19}, {298, 289, 293}, {0, 0}},
            {{0, 17, 5, 3}, {291, 279, 277}, {0, 0}},
            {{0, 12, 30, 35}, {286, 261, 269}, {0, 0}},
            {{0, 16, 31, 30}, {290, 265, 261}, {0, 0}},
            {{0, 35, 34, 11}, {269, 268, 285}, {0, 0}},
            {{0, 29, 14, 17}, {303, 288, 291}, {0, 0}},
            {{0, 25, 20, 3}, {299, 294, 277}, {0, 0}},
            {{0, 33, 32, 15}, {267, 266, 289}, {0, 0}},
            {{0, 20, 16, 12}, {294, 290, 286}, {0, 0}},
            {{0, 21, 13, 11}, {295, 287, 285}, {0, 0}},
            {{0, 11, 22, 21}, {285, 296, 295}, {0, 0}},
            {{0, 17, 12, 13}, {291, 286, 287}, {0, 0}},
            {{0, 3, 20, 17}, {277, 294, 291}, {0, 0}},
            {{0, 31, 16, 23}, {265, 290, 297}, {0, 0}},
            {{0, 17, 28, 29}, {291, 302, 303}, {0, 0}},
            {{0, 30, 12, 16}, {261, 286, 290}, {0, 0}},
            {{0, 24, 19, 14}, {298, 293, 288}, {0, 0}},
            {{0, 27, 15, 32}, {301, 289, 266}, {0, 0}},
            {{0, 29, 22, 24}, {303, 296, 298}, {0, 0}},
            {{0, 18, 4, 14}, {292, 278, 288}, {0, 0}},
            {{0, 12, 17, 20}, {286, 291, 294}, {0, 0}},
            {{0, 35, 13, 12}, {269, 287, 286}, {0, 0}},
            {{0, 33, 15, 24}, {267, 289, 298}, {0, 0}},
        },
        .prims07 = {
            {{9, 6, 29, 28}, {302, 303, 280, 283}},
            {{0, 1, 5, 4}, {278, 279, 275, 274}},
            {{13, 21, 28, 17}, {291, 302, 295, 287}},
            {{0, 4, 18, 8}, {282, 292, 278, 274}},
            {{25, 26, 27, 23}, {297, 301, 300, 299}},
            {{3, 18, 26, 25}, {299, 300, 292, 277}},
            {{26, 19, 15, 27}, {301, 289, 293, 300}},
            {{7, 22, 29, 6}, {280, 303, 296, 281}},
            {{10, 9, 28, 21}, {295, 302, 283, 284}},
            {{10, 21, 22, 7}, {281, 296, 295, 284}},
            {{19, 26, 18, 14}, {288, 292, 300, 293}},
            {{8, 18, 3, 2}, {276, 277, 292, 282}},
            {{20, 25, 23, 16}, {290, 297, 299, 294}},
            {{1, 2, 3, 5}, {279, 277, 276, 275}},
            {{32, 31, 23, 27}, {301, 297, 265, 266}},
            {{9, 10, 7, 6}, {280, 281, 284, 283}},
            {{8, 2, 1, 0}, {274, 275, 276, 282}},
            {{4, 5, 17, 14}, {288, 291, 279, 278}},
        },
        .transform = {{1, 0, 0}, 0, {4096, 4096, 4096}, 0, {-374, -12906, -1195}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 9, .normal_base = 304, .group_count_a = 4, .group_count_b = 1, .copy_out_count = 7, .copy_in_count = 2,
            .prim_count = {[5] = 1, [6] = 3, [8] = 1},
            .bbox = {
                {-297, -3397, -2510, 0}, {297, 3292, 2639, 0}, {-297, -3397, -2510, 0},
                {297, -3397, -2510, 0}, {-297, -3397, 2639, 0}, {-297, 3292, -2510, 0},
            },
        },
        .vertices = {
            {297, -3397, 2639, 0}, {-297, -3397, 2639, 0}, {-148, 3292, -2070, 0},
            {256, 786, 2029, 0}, {0, -796, 2398, 0}, {-256, 786, 2029, 0}, {148, 3293, -2070, 0},
            {0, 913, -2511, 0}, {20, 2329, 920, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 1}, {
            {0, 173, 5322, 0},
        } },
        .group1 = { {{127, 51, 25, 0}, 4}, {
            {-3, 746, -4027, 0}, {0, 1694, 3729, 0}, {0, 931, 3989, 0}, {0, 2391, 3326, 0},
        } },
        .group2 = { {{127, 51, 25, 0}, 1}, {
            {0, 622, 4048, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 4}, {
            {0, 2202, 4848, 0}, {0, 809, 5263, 0}, {0, 2202, 4848, 0}, {-4, 970, -5236, 0},
        } },
        .group4 = { {{191, 191, 191, 2}, 2}, {
            {-4, 970, -5236, 0}, {-4, 970, -5236, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 2052), BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(5, 2053),
            BAG2_COPY_OUT(8, 2056), BAG2_COPY_OUT(6, 2054), BAG2_COPY_OUT(2, 2050),
            BAG2_COPY_OUT(7, 2055),
        },
        .copy_in = {
            BAG2_COPY_IN(268, 9), BAG2_COPY_IN(270, 10),
        },
        .prims05 = {
            {{9, 0, 1, 10}, {103, 304, 304, 101}, {{202, 173}, {202, 181}, {209, 181}, {209, 173}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 7, 6, 2}, {305, 305, 305}, {0, 0}},
            {{0, 8, 3, 5}, {308, 306, 306}, {0, 0}},
            {{0, 4, 5, 3}, {307, 306, 306}, {0, 0}},
        },
        .prims08 = {
            {{0, 9, 10, 4}, {88, 90, 309}, {101, 103, 311}, {{6, 203}, {1, 203}, {4, 187}}, 0x00, 2},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2997, -446}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 316, .group_count_a = 7, .group_count_b = 0, .copy_out_count = 5, .copy_in_count = 12,
            .prim_count = {[5] = 6, [6] = 9, [8] = 34},
            .bbox = {
                {-1704, -3479, -3199, 0}, {1685, 3375, 3723, 0}, {-1841, -3479, -3147, 0},
                {1544, -3479, -3230, 0}, {-1672, -3479, 3757, 0}, {-1841, 3375, -3147, 0},
            },
        },
        .vertices = {
            {1272, -2487, 1189, 0}, {227, -2543, 2600, 0}, {500, -3449, -1670, 0},
            {1080, -2969, -523, 0}, {-329, -3480, -1960, 0}, {-1388, -3315, -1924, 0},
            {-1685, -2528, 2496, 0}, {1525, -888, -1433, 0}, {1309, -1230, -2501, 0},
            {-1056, -1880, -2034, 0}, {224, 301, -2886, 0}, {295, -686, -3200, 0},
            {1454, -278, -2316, 0}, {-270, 977, 3723, 0}, {-691, -1395, -2842, 0},
            {300, -1795, -2771, 0}, {-757, -213, -3074, 0}, {-311, 1466, -995, 0},
            {1312, 429, -2001, 0}, {1564, 65, 108, 0}, {1685, 397, 2505, 0}, {1206, 1313, -489, 0},
            {1140, -1775, -1920, 0}, {63, 927, -2219, 0}, {222, 2704, 532, 0}, {943, 2895, 2557, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {5102, -19, 1524, 0}, {3437, 97, -4066, 0}, {5084, -182, -1572, 0},
            {816, 221, -5257, 0}, {-124, 213, -5319, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {5102, -19, 1524, 0}, {2160, 545, 4836, 0}, {-281, 692, 5272, 0},
        } },
        .group2 = { {{127, 51, 25, 0}, 15}, {
            {4075, -399, 95, 0}, {3180, -1331, -2212, 0}, {-2041, -1558, -3192, 0},
            {1091, 2142, -3316, 0}, {942, -168, -3983, 0}, {3324, 783, -2262, 0},
            {-1875, -1777, -3178, 0}, {958, -2749, -2882, 0}, {-1934, 1266, -3381, 0},
            {3094, 2143, -1616, 0}, {3968, -554, -853, 0}, {3081, -1094, 2468, 0},
            {3166, 2187, -1405, 0}, {3045, -2557, -984, 0}, {49, 3410, -2268, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 15}, {
            {5298, -519, 124, 0}, {4134, -1731, -2875, 0}, {-2653, -2025, -4149, 0},
            {1418, 2785, -4311, 0}, {1225, -219, -5177, 0}, {4321, 1018, -2940, 0},
            {-2438, -2311, -4132, 0}, {1245, -3573, -3746, 0}, {-2515, 1645, -4396, 0},
            {4022, 2786, -2101, 0}, {5158, -721, -1109, 0}, {4005, -1422, 3208, 0},
            {4115, 2843, -1826, 0}, {3958, -3325, -1279, 0}, {64, 4434, -2948, 0},
        } },
        .group4 = { {{127, 51, 25, 0}, 8}, {
            {496, -49, 4066, 0}, {205, 3225, -2517, 0}, {3094, 2143, -1616, 0},
            {3081, -1094, 2468, 0}, {3166, 2187, -1405, 0}, {49, 3410, -2268, 0},
            {872, 2954, -2700, 0}, {1523, 1226, 3599, 0},
        } },
        .group5 = { {{127, 51, 25, 0}, 2}, {
            {496, -49, 4066, 0}, {3081, -1094, 2468, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 2}, {
            {645, -64, 5285, 0}, {4005, -1422, 3208, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(25, 2329), BAG2_COPY_OUT(20, 2324), BAG2_COPY_OUT(19, 2323),
            BAG2_COPY_OUT(21, 2325), BAG2_COPY_OUT(24, 2328),
        },
        .copy_in = {
            BAG2_COPY_IN(2056, 26), BAG2_COPY_IN(2053, 27), BAG2_COPY_IN(2052, 28),
            BAG2_COPY_IN(2050, 29), BAG2_COPY_IN(256, 30), BAG2_COPY_IN(258, 31),
            BAG2_COPY_IN(259, 32), BAG2_COPY_IN(260, 33), BAG2_COPY_IN(261, 34),
            BAG2_COPY_IN(270, 35), BAG2_COPY_IN(269, 36), BAG2_COPY_IN(2055, 37),
        },
        .prims05 = {
            {{33, 3, 0, 30}, {91, 316, 318, 94}, {{174, 173}, {173, 182}, {192, 182}, {191, 173}}, 0x00, 2, {0, 0}},
            {{1, 31, 30, 0}, {321, 91, 92, 322}, {{185, 182}, {185, 173}, {208, 173}, {208, 182}}, 0x00, 2, {0, 0}},
            {{33, 32, 2, 3}, {318, 317, 93, 94}, {{192, 182}, {210, 182}, {210, 173}, {191, 173}}, 0x00, 2, {0, 0}},
            {{4, 34, 35, 5}, {320, 103, 95, 319}, {{237, 182}, {237, 173}, {220, 173}, {220, 182}}, 0x00, 2, {0, 0}},
            {{36, 31, 1, 6}, {323, 322, 92, 102}, {{237, 182}, {208, 182}, {208, 173}, {237, 173}}, 0x00, 2, {0, 0}},
            {{32, 34, 4, 2}, {317, 319, 95, 93}, {{210, 182}, {220, 182}, {220, 173}, {210, 173}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 29, 25, 13}, {305, 361, 354}, {0, 0}},
            {{0, 17, 24, 26}, {355, 360, 308}, {0, 0}},
            {{0, 21, 17, 23}, {358, 355, 359}, {0, 0}},
            {{0, 23, 17, 27}, {359, 355, 306}, {0, 0}},
            {{0, 17, 21, 24}, {355, 358, 360}, {0, 0}},
            {{0, 27, 17, 26}, {306, 355, 308}, {0, 0}},
            {{0, 21, 23, 18}, {358, 359, 356}, {0, 0}},
            {{0, 13, 37, 29}, {354, 305, 305}, {0, 0}},
            {{0, 25, 20, 13}, {361, 357, 354}, {0, 0}},
        },
        .prims08 = {
            {{0, 21, 7, 33}, {336, 324, 80}, {351, 339, 94}, {{71, 162}, {54, 189}, {52, 201}}, 0x00, 2},
            {{0, 7, 8, 22}, {324, 325, 337}, {339, 340, 352}, {{54, 189}, {42, 193}, {44, 202}}, 0x00, 2},
            {{0, 33, 19, 21}, {80, 334, 336}, {94, 349, 351}, {{52, 201}, {67, 180}, {71, 162}}, 0x00, 2},
            {{0, 30, 31, 20}, {76, 78, 363}, {91, 92, 365}, {{62, 196}, {94, 200}, {77, 180}}, 0x00, 2},
            {{0, 20, 31, 13}, {363, 78, 362}, {365, 92, 364}, {{77, 180}, {94, 200}, {101, 175}}, 0x00, 2},
            {{0, 31, 36, 37}, {78, 89, 305}, {92, 102, 313}, {{94, 200}, {124, 200}, {131, 174}}, 0x00, 2},
            {{0, 30, 19, 33}, {76, 334, 80}, {91, 349, 94}, {{63, 196}, {67, 180}, {52, 201}}, 0x00, 2},
            {{0, 32, 33, 22}, {79, 80, 337}, {93, 94, 352}, {{39, 208}, {52, 201}, {44, 202}}, 0x00, 2},
            {{0, 11, 10, 16}, {328, 327, 332}, {343, 342, 347}, {{30, 185}, {30, 166}, {18, 175}}, 0x00, 2},
            {{0, 15, 34, 32}, {331, 81, 79}, {346, 95, 93}, {{29, 202}, {24, 211}, {39, 208}}, 0x00, 2},
            {{0, 32, 22, 15}, {79, 337, 331}, {93, 352, 346}, {{39, 208}, {44, 202}, {29, 202}}, 0x00, 2},
            {{0, 9, 35, 34}, {326, 90, 81}, {341, 103, 95}, {{11, 203}, {9, 205}, {24, 211}}, 0x00, 2},
            {{0, 7, 12, 8}, {324, 329, 325}, {339, 344, 340}, {{54, 189}, {44, 181}, {42, 193}}, 0x00, 2},
            {{0, 14, 9, 34}, {330, 326, 81}, {345, 341, 95}, {{16, 194}, {11, 203}, {24, 211}}, 0x00, 2},
            {{0, 8, 12, 11}, {325, 329, 328}, {340, 344, 343}, {{42, 193}, {44, 181}, {30, 185}}, 0x00, 2},
            {{0, 14, 16, 28}, {330, 332, 309}, {345, 347, 311}, {{16, 194}, {18, 175}, {2, 185}}, 0x00, 2},
            {{0, 11, 14, 15}, {328, 330, 331}, {343, 345, 346}, {{30, 185}, {16, 194}, {29, 202}}, 0x00, 2},
            {{0, 12, 18, 10}, {329, 333, 327}, {344, 348, 342}, {{44, 181}, {43, 164}, {30, 166}}, 0x00, 2},
            {{0, 22, 33, 7}, {337, 80, 324}, {352, 94, 339}, {{44, 202}, {52, 201}, {54, 189}}, 0x00, 2},
            {{0, 14, 28, 9}, {330, 309, 326}, {345, 311, 341}, {{16, 194}, {2, 185}, {11, 203}}, 0x00, 2},
            {{0, 35, 9, 28}, {90, 326, 309}, {103, 341, 311}, {{9, 205}, {11, 203}, {2, 185}}, 0x00, 2},
            {{0, 16, 14, 11}, {332, 330, 328}, {347, 345, 343}, {{18, 175}, {16, 194}, {30, 185}}, 0x00, 2},
            {{0, 18, 7, 21}, {333, 324, 336}, {348, 339, 351}, {{43, 164}, {54, 189}, {71, 162}}, 0x00, 2},
            {{0, 18, 12, 7}, {333, 329, 324}, {348, 344, 339}, {{43, 164}, {44, 181}, {54, 189}}, 0x00, 2},
            {{0, 22, 8, 15}, {337, 325, 331}, {352, 340, 346}, {{44, 202}, {42, 193}, {29, 202}}, 0x00, 2},
            {{0, 10, 18, 23}, {327, 333, 338}, {342, 348, 353}, {{30, 166}, {43, 164}, {29, 150}}, 0x00, 2},
            {{0, 37, 13, 31}, {305, 362, 78}, {313, 364, 92}, {{131, 174}, {101, 175}, {94, 200}}, 0x00, 2},
            {{0, 20, 19, 30}, {335, 334, 76}, {350, 349, 91}, {{77, 180}, {67, 180}, {63, 196}}, 0x00, 2},
            {{0, 28, 16, 27}, {309, 332, 306}, {311, 347, 312}, {{2, 185}, {18, 175}, {5, 146}}, 0x00, 2},
            {{0, 16, 10, 23}, {332, 327, 338}, {347, 342, 353}, {{18, 175}, {30, 166}, {29, 150}}, 0x00, 2},
            {{0, 10, 11, 12}, {327, 328, 329}, {342, 343, 344}, {{30, 166}, {30, 185}, {44, 181}}, 0x00, 2},
            {{0, 34, 15, 14}, {81, 331, 330}, {95, 346, 345}, {{24, 211}, {29, 202}, {16, 194}}, 0x00, 2},
            {{0, 11, 15, 8}, {328, 331, 325}, {343, 346, 340}, {{30, 185}, {29, 202}, {42, 193}}, 0x00, 2},
            {{0, 23, 27, 16}, {338, 306, 332}, {353, 312, 347}, {{29, 150}, {5, 146}, {18, 175}}, 0x00, 2},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-1685, -82, 721}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 366, .group_count_a = 7, .group_count_b = 0, .copy_out_count = 5, .copy_in_count = 12,
            .prim_count = {[5] = 6, [6] = 9, [8] = 34},
            .bbox = {
                {-1685, -3479, -3723, 0}, {1685, 3375, 3199, 0}, {-1685, -3479, -3723, 0},
                {1685, -3479, -3723, 0}, {-1685, -3479, 3199, 0}, {-1685, 3375, -3723, 0},
            },
        },
        .vertices = {
            {1272, -2487, -1189, 0}, {227, -2543, -2600, 0}, {500, -3449, 1670, 0},
            {1080, -2969, 523, 0}, {-329, -3480, 1960, 0}, {-1388, -3315, 1924, 0},
            {-1685, -2528, -2496, 0}, {1525, -888, 1433, 0}, {1309, -1230, 2501, 0},
            {-1056, -1880, 2034, 0}, {224, 301, 2886, 0}, {295, -686, 3200, 0},
            {1454, -278, 2316, 0}, {-270, 977, -3723, 0}, {-691, -1395, 2842, 0},
            {300, -1795, 2771, 0}, {-757, -213, 3074, 0}, {-311, 1466, 995, 0},
            {1312, 429, 2001, 0}, {1564, 65, -108, 0}, {1685, 397, -2505, 0}, {1206, 1313, 489, 0},
            {1140, -1775, 1920, 0}, {63, 927, 2219, 0}, {222, 2704, -532, 0}, {943, 2895, -2557, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {5102, -19, -1524, 0}, {3437, 97, 4066, 0}, {5084, -182, 1572, 0}, {816, 221, 5257, 0},
            {-124, 213, 5319, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {5102, -19, -1524, 0}, {2160, 545, -4836, 0}, {-281, 692, -5272, 0},
        } },
        .group2 = { {{127, 51, 25, 0}, 15}, {
            {4075, -399, -95, 0}, {3180, -1331, 2212, 0}, {-2041, -1558, 3192, 0},
            {1091, 2142, 3316, 0}, {942, -168, 3983, 0}, {3324, 783, 2262, 0},
            {-1875, -1777, 3178, 0}, {958, -2749, 2882, 0}, {-1934, 1266, 3381, 0},
            {3094, 2143, 1616, 0}, {3968, -554, 853, 0}, {3081, -1094, -2468, 0},
            {3166, 2187, 1405, 0}, {3045, -2557, 984, 0}, {49, 3410, 2268, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 15}, {
            {5298, -519, -124, 0}, {4134, -1731, 2875, 0}, {-2653, -2025, 4149, 0},
            {1418, 2785, 4311, 0}, {1225, -219, 5177, 0}, {4321, 1018, 2940, 0},
            {-2438, -2311, 4132, 0}, {1245, -3573, 3746, 0}, {-2515, 1645, 4396, 0},
            {4022, 2786, 2101, 0}, {5158, -721, 1109, 0}, {4005, -1422, -3208, 0},
            {4115, 2843, 1826, 0}, {3958, -3325, 1279, 0}, {64, 4434, 2948, 0},
        } },
        .group4 = { {{127, 51, 25, 0}, 8}, {
            {496, -49, -4066, 0}, {207, 3225, 2517, 0}, {3094, 2143, 1616, 0},
            {3081, -1094, -2468, 0}, {3166, 2187, 1405, 0}, {49, 3410, 2268, 0},
            {878, 2952, 2700, 0}, {1523, 1226, -3599, 0},
        } },
        .group5 = { {{127, 51, 25, 0}, 2}, {
            {496, -49, -4066, 0}, {3081, -1094, -2468, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 2}, {
            {645, -64, -5285, 0}, {4005, -1422, -3208, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(25, 2585), BAG2_COPY_OUT(20, 2580), BAG2_COPY_OUT(19, 2579),
            BAG2_COPY_OUT(21, 2581), BAG2_COPY_OUT(24, 2584),
        },
        .copy_in = {
            BAG2_COPY_IN(2056, 26), BAG2_COPY_IN(2051, 27), BAG2_COPY_IN(2052, 28),
            BAG2_COPY_IN(2054, 29), BAG2_COPY_IN(262, 30), BAG2_COPY_IN(264, 31),
            BAG2_COPY_IN(265, 32), BAG2_COPY_IN(266, 33), BAG2_COPY_IN(267, 34),
            BAG2_COPY_IN(268, 35), BAG2_COPY_IN(269, 36), BAG2_COPY_IN(2055, 37),
        },
        .prims05 = {
            {{33, 30, 0, 3}, {368, 366, 96, 99}, {{192, 182}, {173, 182}, {174, 173}, {191, 173}}, 0x00, 2, {0, 0}},
            {{1, 0, 30, 31}, {97, 96, 371, 372}, {{208, 173}, {185, 173}, {185, 182}, {208, 182}}, 0x00, 2, {0, 0}},
            {{33, 3, 2, 32}, {98, 367, 368, 99}, {{210, 173}, {210, 182}, {192, 182}, {191, 173}}, 0x00, 2, {0, 0}},
            {{4, 5, 35, 34}, {100, 101, 370, 369}, {{220, 173}, {237, 173}, {237, 182}, {220, 182}}, 0x00, 2, {0, 0}},
            {{36, 6, 1, 31}, {97, 372, 373, 102}, {{208, 173}, {208, 182}, {237, 182}, {237, 173}}, 0x00, 2, {0, 0}},
            {{32, 2, 4, 34}, {100, 369, 367, 98}, {{220, 173}, {220, 182}, {210, 182}, {210, 173}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 13, 25, 29}, {404, 411, 305}, {0, 0}},
            {{0, 26, 24, 17}, {308, 410, 405}, {0, 0}},
            {{0, 23, 17, 21}, {409, 405, 408}, {0, 0}},
            {{0, 27, 17, 23}, {306, 405, 409}, {0, 0}},
            {{0, 24, 21, 17}, {410, 408, 405}, {0, 0}},
            {{0, 26, 17, 27}, {308, 405, 306}, {0, 0}},
            {{0, 18, 23, 21}, {406, 409, 408}, {0, 0}},
            {{0, 29, 37, 13}, {305, 305, 404}, {0, 0}},
            {{0, 13, 20, 25}, {404, 407, 411}, {0, 0}},
        },
        .prims08 = {
            {{0, 33, 7, 21}, {86, 374, 386}, {99, 389, 401}, {{52, 201}, {54, 189}, {71, 162}}, 0x00, 2},
            {{0, 22, 8, 7}, {387, 375, 374}, {402, 390, 389}, {{44, 202}, {42, 193}, {54, 189}}, 0x00, 2},
            {{0, 21, 19, 33}, {386, 384, 86}, {401, 399, 99}, {{71, 162}, {67, 180}, {52, 201}}, 0x00, 2},
            {{0, 20, 31, 30}, {413, 84, 82}, {415, 97, 96}, {{77, 180}, {94, 200}, {62, 196}}, 0x00, 2},
            {{0, 13, 31, 20}, {412, 84, 413}, {414, 97, 415}, {{101, 175}, {94, 200}, {77, 180}}, 0x00, 2},
            {{0, 37, 36, 31}, {305, 89, 84}, {313, 102, 97}, {{131, 174}, {124, 200}, {94, 200}}, 0x00, 2},
            {{0, 33, 19, 30}, {86, 384, 82}, {99, 399, 96}, {{52, 201}, {67, 180}, {63, 196}}, 0x00, 2},
            {{0, 22, 33, 32}, {387, 86, 85}, {402, 99, 98}, {{44, 202}, {52, 201}, {39, 208}}, 0x00, 2},
            {{0, 16, 10, 11}, {382, 377, 378}, {397, 392, 393}, {{18, 175}, {30, 166}, {30, 185}}, 0x00, 2},
            {{0, 32, 34, 15}, {85, 87, 381}, {98, 100, 396}, {{39, 208}, {24, 211}, {29, 202}}, 0x00, 2},
            {{0, 15, 22, 32}, {381, 387, 85}, {396, 402, 98}, {{29, 202}, {44, 202}, {39, 208}}, 0x00, 2},
            {{0, 34, 35, 9}, {87, 88, 376}, {100, 101, 391}, {{24, 211}, {9, 205}, {11, 203}}, 0x00, 2},
            {{0, 8, 12, 7}, {375, 379, 374}, {390, 394, 389}, {{42, 193}, {44, 181}, {54, 189}}, 0x00, 2},
            {{0, 34, 9, 14}, {87, 376, 380}, {100, 391, 395}, {{24, 211}, {11, 203}, {16, 194}}, 0x00, 2},
            {{0, 11, 12, 8}, {378, 379, 375}, {393, 394, 390}, {{30, 185}, {44, 181}, {42, 193}}, 0x00, 2},
            {{0, 28, 16, 14}, {309, 382, 380}, {311, 397, 395}, {{2, 185}, {18, 175}, {16, 194}}, 0x00, 2},
            {{0, 15, 14, 11}, {381, 380, 378}, {396, 395, 393}, {{29, 202}, {16, 194}, {30, 185}}, 0x00, 2},
            {{0, 10, 18, 12}, {377, 383, 379}, {392, 398, 394}, {{30, 166}, {43, 164}, {44, 181}}, 0x00, 2},
            {{0, 7, 33, 22}, {374, 86, 387}, {389, 99, 402}, {{54, 189}, {52, 201}, {44, 202}}, 0x00, 2},
            {{0, 9, 28, 14}, {376, 309, 380}, {391, 311, 395}, {{11, 203}, {2, 185}, {16, 194}}, 0x00, 2},
            {{0, 28, 9, 35}, {309, 376, 88}, {311, 391, 101}, {{2, 185}, {11, 203}, {9, 205}}, 0x00, 2},
            {{0, 11, 14, 16}, {378, 380, 382}, {393, 395, 397}, {{30, 185}, {16, 194}, {18, 175}}, 0x00, 2},
            {{0, 21, 7, 18}, {386, 374, 383}, {401, 389, 398}, {{71, 162}, {54, 189}, {43, 164}}, 0x00, 2},
            {{0, 7, 12, 18}, {374, 379, 383}, {389, 394, 398}, {{54, 189}, {44, 181}, {43, 164}}, 0x00, 2},
            {{0, 15, 8, 22}, {381, 375, 387}, {396, 390, 402}, {{29, 202}, {42, 193}, {44, 202}}, 0x00, 2},
            {{0, 23, 18, 10}, {388, 383, 377}, {403, 398, 392}, {{29, 150}, {43, 164}, {30, 166}}, 0x00, 2},
            {{0, 31, 13, 37}, {84, 412, 305}, {97, 414, 313}, {{94, 200}, {101, 175}, {131, 174}}, 0x00, 2},
            {{0, 30, 19, 20}, {82, 384, 385}, {96, 399, 400}, {{63, 196}, {67, 180}, {77, 180}}, 0x00, 2},
            {{0, 27, 16, 28}, {306, 382, 309}, {310, 397, 311}, {{5, 146}, {18, 175}, {2, 185}}, 0x00, 2},
            {{0, 23, 10, 16}, {388, 377, 382}, {403, 392, 397}, {{29, 150}, {30, 166}, {18, 175}}, 0x00, 2},
            {{0, 12, 11, 10}, {379, 378, 377}, {394, 393, 392}, {{44, 181}, {30, 185}, {30, 166}}, 0x00, 2},
            {{0, 14, 15, 34}, {380, 381, 87}, {395, 396, 100}, {{16, 194}, {29, 202}, {24, 211}}, 0x00, 2},
            {{0, 8, 15, 11}, {375, 381, 378}, {390, 396, 393}, {{42, 193}, {29, 202}, {30, 185}}, 0x00, 2},
            {{0, 16, 27, 23}, {382, 306, 388}, {397, 310, 403}, {{18, 175}, {5, 146}, {29, 150}}, 0x00, 2},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1685, -82, 721}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 38, .normal_base = 416, .group_count_a = 2, .group_count_b = 1, .copy_out_count = 9, .copy_in_count = 7,
            .prim_count = {[6] = 28, [7] = 23},
            .bbox = {
                {-2628, 136, -841, 0}, {2628, 3088, 2148, 0}, {-2815, 136, 1939, 0},
                {-2595, 136, -1044, 0}, {2411, 136, 2324, 0}, {-2815, 3088, 1939, 0},
            },
        },
        .vertices = {
            {-1069, 1844, 718, 0}, {-1342, 1587, 685, 0}, {-396, 1918, 1719, 0},
            {-1062, 2493, 735, 0}, {-381, 1650, 1644, 0}, {-939, 1974, -142, 0},
            {-1160, 1794, -354, 0}, {-473, 1304, 1934, 0}, {-1208, 1330, 677, 0},
            {-1061, 1468, -96, 0}, {-431, 1126, 1636, 0}, {-1100, 3089, -39, 0},
            {-544, 709, 2102, 0}, {-532, 449, 1732, 0}, {1069, 1844, 718, 0}, {1342, 1587, 685, 0},
            {396, 1918, 1719, 0}, {1062, 2493, 735, 0}, {381, 1650, 1644, 0}, {939, 1974, -142, 0},
            {1160, 1794, -354, 0}, {473, 1304, 1934, 0}, {1208, 1330, 677, 0}, {1061, 1468, -96, 0},
            {431, 1126, 1636, 0}, {1100, 3089, -39, 0}, {544, 709, 2102, 0}, {532, 449, 1732, 0},
            {0, 1519, -500, 0}, {0, 1866, -787, 0}, {0, 2017, -484, 0}, {0, 2683, -466, 0},
            {2286, 755, 285, 0}, {1545, 1057, 611, 0}, {1213, 1146, -382, 0},
            {-1213, 1152, -382, 0}, {-1545, 1057, 611, 0}, {-2286, 755, 285, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 22}, {
            {-3583, 1579, 1201, 0}, {-2030, -1067, 3394, 0}, {-3971, -339, 945, 0},
            {-2244, 771, 3339, 0}, {-3151, 1369, -2230, 0}, {-3284, -250, -2435, 0},
            {-1374, 1158, 3681, 0}, {3583, 1579, 1201, 0}, {2030, -1067, 3394, 0},
            {3971, -339, 945, 0}, {2244, 771, 3339, 0}, {3151, 1369, -2230, 0},
            {3284, -250, -2435, 0}, {1374, 1176, 3675, 0}, {0, 2193, -3459, 0}, {0, 133, -4094, 0},
            {1677, 3706, 476, 0}, {2579, 2826, 1464, 0}, {1689, 3526, -1223, 0},
            {-1690, 3525, -1222, 0}, {-2576, 2825, 1470, 0}, {-1685, 3701, 486, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {-3284, -250, -2435, 0}, {3284, -250, -2435, 0}, {0, 133, -4094, 0},
        } },
        .group2 = { {{191, 191, 191, 2}, 29}, {
            {-4658, 2053, 1561, 0}, {-5123, 571, 1334, 0}, {-2917, 1002, 4340, 0},
            {-4096, 1779, -2899, 0}, {-4242, 1124, -3016, 0}, {-2672, -409, 4588, 0},
            {-5184, 568, 1074, 0}, {-4066, 542, -3395, 0}, {-2698, -62, 4590, 0},
            {-2722, 52, 4576, 0}, {-1787, 1506, 4785, 0}, {4658, 2053, 1561, 0},
            {5123, 571, 1334, 0}, {2917, 1002, 4340, 0}, {4096, 1779, -2900, 0},
            {4242, 1124, -3016, 0}, {2672, -409, 4588, 0}, {5186, 562, 1067, 0},
            {4067, 529, -3396, 0}, {2698, -62, 4590, 0}, {2722, 52, 4576, 0}, {1787, 1529, 4777, 0},
            {1, 1073, -5216, 0}, {0, 1005, -5229, 0}, {0, 2851, -4497, 0}, {3352, 3673, 1903, 0},
            {2196, 4583, -1589, 0}, {-2198, 4583, -1589, 0}, {-3349, 3673, 1911, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(32, 2848), BAG2_COPY_OUT(37, 2853), BAG2_COPY_OUT(16, 2832),
            BAG2_COPY_OUT(17, 2833), BAG2_COPY_OUT(25, 2841), BAG2_COPY_OUT(31, 2847),
            BAG2_COPY_OUT(11, 2827), BAG2_COPY_OUT(3, 2819), BAG2_COPY_OUT(2, 2818),
        },
        .copy_in = {
            BAG2_COPY_IN(2328, 38), BAG2_COPY_IN(2584, 39), BAG2_COPY_IN(2585, 40),
            BAG2_COPY_IN(2050, 41), BAG2_COPY_IN(2329, 42), BAG2_COPY_IN(2056, 43),
            BAG2_COPY_IN(2054, 44),
        },
        .prims06 = {
            {{0, 43, 27, 39}, {308, 429, 410}, {0, 0}},
            {{0, 39, 27, 33}, {410, 429, 433}, {0, 0}},
            {{0, 11, 3, 5}, {421, 418, 420}, {0, 0}},
            {{0, 18, 16, 17}, {426, 424, 425}, {0, 0}},
            {{0, 25, 31, 19}, {428, 431, 427}, {0, 0}},
            {{0, 14, 17, 19}, {423, 425, 427}, {0, 0}},
            {{0, 19, 17, 25}, {427, 425, 428}, {0, 0}},
            {{0, 33, 34, 32}, {433, 434, 432}, {0, 0}},
            {{0, 32, 39, 33}, {432, 410, 433}, {0, 0}},
            {{0, 41, 44, 28}, {314, 315, 463}, {0, 0}},
            {{0, 27, 26, 33}, {462, 461, 466}, {0, 0}},
            {{0, 36, 12, 13}, {469, 450, 451}, {0, 0}},
            {{0, 30, 19, 31}, {430, 427, 431}, {0, 0}},
            {{0, 34, 44, 40}, {434, 305, 411}, {0, 0}},
            {{0, 40, 32, 34}, {411, 432, 434}, {0, 0}},
            {{0, 43, 38, 13}, {308, 360, 422}, {0, 0}},
            {{0, 0, 3, 4}, {416, 418, 419}, {0, 0}},
            {{0, 43, 13, 27}, {308, 422, 429}, {0, 0}},
            {{0, 5, 31, 11}, {420, 431, 421}, {0, 0}},
            {{0, 31, 5, 30}, {431, 420, 430}, {0, 0}},
            {{0, 36, 13, 38}, {436, 422, 360}, {0, 0}},
            {{0, 5, 3, 0}, {420, 418, 416}, {0, 0}},
            {{0, 18, 17, 14}, {426, 425, 423}, {0, 0}},
            {{0, 3, 2, 4}, {418, 417, 419}, {0, 0}},
            {{0, 37, 42, 35}, {437, 361, 435}, {0, 0}},
            {{0, 42, 41, 35}, {361, 305, 435}, {0, 0}},
            {{0, 36, 38, 37}, {436, 360, 437}, {0, 0}},
            {{0, 35, 36, 37}, {435, 436, 437}, {0, 0}},
        },
        .prims07 = {
            {{9, 8, 36, 35}, {468, 469, 447, 448}},
            {{22, 33, 26, 24}, {460, 461, 466, 458}},
            {{23, 20, 29, 28}, {463, 464, 456, 459}},
            {{23, 34, 33, 22}, {458, 466, 467, 459}},
            {{24, 26, 12, 10}, {449, 450, 461, 460}},
            {{8, 10, 12, 36}, {469, 450, 449, 447}},
            {{13, 12, 26, 27}, {462, 461, 450, 451}},
            {{14, 15, 21, 18}, {454, 457, 453, 452}},
            {{22, 24, 21, 15}, {453, 457, 460, 458}},
            {{22, 15, 20, 23}, {459, 456, 453, 458}},
            {{5, 6, 29, 30}, {465, 464, 445, 444}},
            {{5, 0, 1, 6}, {445, 442, 441, 444}},
            {{10, 7, 21, 24}, {460, 457, 446, 449}},
            {{8, 9, 6, 1}, {442, 445, 448, 447}},
            {{19, 20, 15, 14}, {452, 453, 456, 455}},
            {{19, 30, 29, 20}, {456, 464, 465, 455}},
            {{9, 28, 29, 6}, {445, 464, 463, 448}},
            {{0, 4, 7, 1}, {442, 446, 443, 441}},
            {{8, 1, 7, 10}, {449, 446, 442, 447}},
            {{18, 21, 7, 4}, {443, 446, 457, 454}},
            {{18, 4, 2, 16}, {424, 417, 419, 426}},
            {{23, 28, 44, 34}, {467, 315, 463, 459}},
            {{9, 35, 41, 28}, {463, 314, 468, 448}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2192, -1228}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 248, .normal_base = 470, .group_count_a = 9, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 7,
            .prim_count = {[4] = 143, [5] = 23, [6] = 81, [7] = 74, [8] = 75, [9] = 8},
            .bbox = {
                {-3354, -1238, -4719, 0}, {3354, 9329, 4012, 0}, {-4368, -1238, 2978, 0},
                {-2228, -1238, -5568, 0}, {1944, -1238, 4559, 0}, {-4368, 9329, 2978, 0},
            },
        },
        .vertices = {
            {-2042, 7449, 2056, 0}, {-1580, 7425, 1245, 0}, {-391, 7362, 1771, 0},
            {-897, 3827, 3618, 0}, {-1005, 3571, 3490, 0}, {-327, -1078, 2818, 0},
            {-1917, 7196, -4307, 0}, {-1023, 7507, 1718, 0}, {-806, 9330, -2288, 0},
            {-244, 6545, 2690, 0}, {-2503, 6127, 1715, 0}, {244, 6545, 2690, 0},
            {-2196, 8584, -1000, 0}, {-2401, 7968, 508, 0}, {-1508, 8645, -1441, 0},
            {-1234, 3028, -3969, 0}, {-1587, 424, 559, 0}, {-1221, -509, 1563, 0},
            {-374, -1239, 2362, 0}, {-1697, 2155, -1651, 0}, {-506, -114, 3318, 0},
            {-2630, 3239, 789, 0}, {-2910, 2375, 459, 0}, {-2590, 3168, -938, 0},
            {-2662, 5965, -3804, 0}, {-481, 902, 3159, 0}, {-146, 1418, 3687, 0},
            {-192, 882, 4000, 0}, {165, 6789, 2522, 0}, {-1604, 36, 2369, 0}, {-432, 1209, 3064, 0},
            {-259, 851, 3339, 0}, {-1033, 392, 2908, 0}, {-365, 439, 3588, 0},
            {-241, 1122, 4013, 0}, {2234, 5918, 2474, 0}, {-1956, 2059, 2202, 0},
            {-2569, 6877, -1783, 0}, {-2087, 2835, -3257, 0}, {-1382, 8006, -3203, 0},
            {-1877, 1103, 2116, 0}, {-2096, 3149, 1109, 0}, {-165, 6543, 2162, 0},
            {-2570, 6250, 3, 0}, {-2001, 4037, 1911, 0}, {-1350, 4639, -4139, 0},
            {-3355, 4910, -1070, 0}, {1023, 7507, 1718, 0}, {-253, 127, 3384, 0},
            {-587, 5025, 3385, 0}, {2042, 7449, 2056, 0}, {-2546, 6769, 1529, 0},
            {-2631, 5170, 374, 0}, {1364, 6787, 2094, 0}, {-1326, 8800, 235, 0},
            {1549, 5625, 3001, 0}, {-2370, 4618, -2865, 0}, {-1383, 5925, -4719, 0},
            {-909, 2270, -3372, 0}, {1021, 7752, 2078, 0}, {-2233, 5663, 2097, 0},
            {-2243, 2252, 478, 0}, {-1868, 1236, 755, 0}, {-1364, 6787, 2094, 0},
            {-1484, 4773, 2812, 0}, {-666, 1681, 2857, 0}, {-1111, 2476, 3141, 0},
            {-1666, 2406, 2723, 0}, {-2052, 7203, 1698, 0}, {1580, 7425, 1245, 0},
            {391, 7362, 1771, 0}, {897, 3827, 3618, 0}, {993, 3571, 3490, 0}, {327, -1078, 2818, 0},
            {1917, 7196, -4307, 0}, {-1021, 7752, 2078, 0}, {806, 9330, -2288, 0},
            {2533, 7016, 1886, 0}, {2503, 6127, 1715, 0}, {-165, 6789, 2522, 0},
            {2254, 8584, -1000, 0}, {2401, 7968, 508, 0}, {1508, 8645, -1441, 0},
            {1234, 3028, -3969, 0}, {1587, 424, 559, 0}, {1221, -509, 1563, 0},
            {374, -1239, 2362, 0}, {1697, 2155, -1651, 0}, {506, -114, 3318, 0},
            {2630, 3239, 789, 0}, {2910, 2375, 459, 0}, {2590, 3168, -938, 0},
            {2662, 5965, -3804, 0}, {481, 902, 3159, 0}, {146, 1418, 3687, 0}, {192, 882, 4000, 0},
            {391, 7607, 2132, 0}, {1604, 36, 2369, 0}, {432, 1209, 3064, 0}, {259, 851, 3339, 0},
            {1033, 392, 2908, 0}, {365, 439, 3588, 0}, {241, 1122, 4013, 0}, {2503, 6369, 2078, 0},
            {1956, 2059, 2202, 0}, {2569, 6877, -1783, 0}, {2087, 2835, -3257, 0},
            {1382, 8006, -3203, 0}, {1877, 1103, 2116, 0}, {2096, 3149, 1109, 0},
            {165, 6543, 2162, 0}, {2570, 6250, 3, 0}, {2001, 4037, 1911, 0}, {1350, 4639, -4139, 0},
            {3355, 4910, -1070, 0}, {0, 6316, -4337, 0}, {253, 127, 3384, 0}, {587, 5025, 3385, 0},
            {1122, 5873, 3353, 0}, {2546, 6769, 1529, 0}, {2631, 5170, 374, 0},
            {1359, 7033, 2454, 0}, {1326, 8800, 235, 0}, {-1549, 5625, 3001, 0},
            {2370, 4618, -2865, 0}, {1162, 5925, -4719, 0}, {909, 2270, -3372, 0},
            {2052, 7203, 1698, 0}, {2233, 5663, 2097, 0}, {2243, 2252, 478, 0},
            {1868, 1236, 755, 0}, {-1359, 7033, 2454, 0}, {1484, 4773, 2812, 0},
            {666, 1681, 2857, 0}, {1111, 2476, 3141, 0}, {1666, 2406, 2723, 0},
            {-610, 2310, 3197, 0}, {0, 350, 3612, 0}, {-31, 6080, 3504, 0}, {0, 700, 3450, 0},
            {-1122, 5873, 3353, 0}, {0, 7749, 985, 0}, {0, 8845, -3437, 0}, {0, 7512, -3882, 0},
            {0, 3969, 3750, 0}, {0, 2270, -3372, 0}, {0, 4575, -3835, 0}, {0, 8796, -618, 0},
            {0, 1471, -1993, 0}, {610, 2310, 3197, 0}, {-493, 3310, 3783, 0}, {493, 3310, 3783, 0},
            {-1660, 1754, 2504, 0}, {1660, 1754, 2504, 0}, {-756, 3133, 3559, 0},
            {756, 3133, 3559, 0}, {-1504, 3648, 3203, 0}, {1504, 3648, 3203, 0},
            {1879, 3202, 2716, 0}, {-1879, 3202, 2716, 0}, {-2012, 1670, 1425, 0},
            {-122, 1951, 3372, 0}, {2012, 1670, 1425, 0}, {122, 1951, 3372, 0},
            {-1461, 861, 2791, 0}, {1461, 861, 2791, 0}, {-403, -321, 3181, 0},
            {403, -321, 3181, 0}, {751, -139, 2874, 0}, {-729, -139, 2874, 0},
            {-253, -378, 2970, 0}, {253, -378, 2970, 0}, {-1815, 531, 1442, 0},
            {1815, 531, 1442, 0}, {2585, 1429, 608, 0}, {-2585, 1429, 608, 0}, {2072, 2193, 932, 0},
            {-2072, 2193, 932, 0}, {2145, 1510, 590, 0}, {-2145, 1510, 590, 0},
            {2432, 626, -889, 0}, {2586, 609, -736, 0}, {2432, 592, -583, 0}, {2278, 609, -736, 0},
            {2432, 1780, -37, 0}, {2586, 1639, 24, 0}, {2432, 1498, 85, 0}, {2278, 1639, 24, 0},
            {2432, 1619, 1387, 0}, {2586, 1496, 1296, 0}, {2432, 1372, 1205, 0},
            {2278, 1496, 1296, 0}, {2432, 398, 1961, 0}, {2586, 323, 1808, 0}, {2432, 340, 1655, 0},
            {2278, 323, 1808, 0}, {2432, -848, 1110, 0}, {2586, -707, 1048, 0},
            {2432, -567, 987, 0}, {2278, -707, 1048, 0}, {2432, -688, -315, 0},
            {2586, -564, -224, 0}, {2432, -441, -133, 0}, {2278, -564, -224, 0},
            {-2432, 626, -889, 0}, {-2278, 609, -736, 0}, {-2432, 592, -583, 0},
            {-2586, 609, -736, 0}, {-2432, 1780, -37, 0}, {-2278, 1639, 24, 0},
            {-2432, 1498, 85, 0}, {-2586, 1639, 24, 0}, {-2432, 1619, 1387, 0},
            {-2278, 1496, 1296, 0}, {-2432, 1372, 1205, 0}, {-2586, 1496, 1296, 0},
            {-2432, 398, 1961, 0}, {-2278, 323, 1808, 0}, {-2432, 340, 1655, 0},
            {-2586, 323, 1808, 0}, {-2432, -848, 1110, 0}, {-2278, -707, 1048, 0},
            {-2432, -567, 987, 0}, {-2586, -707, 1048, 0}, {-2432, -688, -315, 0},
            {-2278, -564, -224, 0}, {-2432, -441, -133, 0}, {-2586, -564, -224, 0},
            {2422, 1682, 828, 0}, {2268, 1550, 813, 0}, {-2289, 1550, 813, 0},
            {-2442, 1682, 828, 0}, {-2596, 1550, 813, 0}, {-2442, 1418, 798, 0},
            {2575, 1550, 813, 0}, {2422, 1418, 798, 0}, {2422, 1713, 558, 0}, {2575, 1576, 581, 0},
            {2422, 1440, 604, 0}, {2268, 1576, 581, 0}, {-2596, 1576, 581, 0},
            {-2442, 1440, 604, 0}, {-2289, 1576, 581, 0}, {-2442, 1713, 558, 0},
            {-2234, 5918, 2474, 0}, {-2503, 6369, 2078, 0}, {-2533, 7016, 1886, 0},
            {-391, 7607, 2132, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 79}, {
            {-1814, -2340, 2831, 0}, {-3625, -1635, -982, 0}, {-3011, -2765, -256, 0},
            {-1440, -3834, 64, 0}, {-2339, 3359, -148, 0}, {-4066, 209, 445, 0},
            {-3185, 386, 2546, 0}, {-2122, 2421, 2533, 0}, {-1956, -3043, 1920, 0},
            {-3212, -1596, 1978, 0}, {-2781, 890, 2872, 0}, {-1675, -3722, 346, 0},
            {-2478, -415, 3235, 0}, {-2409, 1647, 2874, 0}, {-3781, -460, 1507, 0},
            {-3832, -517, 1352, 0}, {-2456, 1976, -2616, 0}, {-1962, -389, -3574, 0},
            {-3493, -2136, 124, 0}, {-1823, -912, 3552, 0}, {1812, -2353, 2821, 0},
            {3625, -1635, -982, 0}, {3011, -2765, -256, 0}, {1440, -3834, 64, 0},
            {2384, 3320, -261, 0}, {4087, 159, 214, 0}, {3185, 386, 2546, 0}, {2122, 2421, 2533, 0},
            {1956, -3043, 1920, 0}, {3220, -1594, 1967, 0}, {2781, 890, 2872, 0},
            {1675, -3722, 346, 0}, {2473, -387, 3242, 0}, {2409, 1647, 2874, 0},
            {3781, -460, 1507, 0}, {3832, -517, 1352, 0}, {2459, 2046, -2558, 0},
            {1962, -390, -3574, 0}, {3493, -2134, 151, 0}, {1823, -912, 3552, 0},
            {-1632, -1687, 3357, 0}, {0, -4024, 766, 0}, {1632, -1687, 3357, 0},
            {-2466, -385, 3248, 0}, {2466, -385, 3248, 0}, {-4066, -481, 105, 0},
            {-2128, -235, 3492, 0}, {4066, -481, 105, 0}, {2128, -235, 3492, 0},
            {-2500, -176, 3239, 0}, {2500, -176, 3239, 0}, {2440, -2093, 2538, 0},
            {-2467, -2111, 2497, 0}, {-924, -2908, 2732, 0}, {889, -2910, 2742, 0},
            {-3881, -1281, -268, 0}, {3881, -1281, -268, 0}, {1895, -2910, -2173, 0},
            {-1859, -2851, -2279, 0}, {2597, -717, 3085, 0}, {-2585, -667, 3107, 0},
            {1288, -1603, -3543, 0}, {-1289, -1593, -3546, 0}, {1373, 1393, 3599, 0},
            {-806, -1595, 3686, 0}, {819, -1597, 3682, 0}, {-1036, 1868, 3495, 0},
            {-3630, -871, 1685, 0}, {-927, -3683, 1534, 0}, {3596, -827, 1778, 0},
            {919, -3647, 1622, 0}, {8, -623, -4048, 0}, {1144, -1836, -3478, 0},
            {-46, -2948, -2844, 0}, {-1152, -2212, -3249, 0}, {-1127, -1824, -3490, 0},
            {58, -2942, -2849, 0}, {1168, -2217, -3240, 0}, {-9, -622, -4048, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 82}, {
            {-1769, 3172, 1894, 0}, {1520, 3575, 1298, 0}, {-1165, 2120, -3305, 0},
            {-1409, 3825, 404, 0}, {-1562, 3753, -498, 0}, {45, 2920, 2872, 0},
            {-3965, -737, 716, 0}, {-57, 2912, 2880, 0}, {-2635, 3082, -580, 0},
            {-3420, 1543, 1643, 0}, {-1454, 3817, -299, 0}, {-417, -1550, -3768, 0},
            {-2381, -2804, -1802, 0}, {-3846, -1405, -99, 0}, {-3671, 80, -1816, 0},
            {-3924, 1044, -541, 0}, {-3071, -1842, -1989, 0}, {-2520, 2630, -1873, 0},
            {-3940, -309, 1075, 0}, {0, 1764, 3697, 0}, {-3881, 1051, 781, 0},
            {-3852, -255, 1368, 0}, {-1717, -1143, -3539, 0}, {-4094, 44, 133, 0},
            {1409, 3825, 404, 0}, {-970, 316, 3967, 0}, {-3644, 1757, -640, 0},
            {-3922, -465, 1084, 0}, {1146, 3849, 807, 0}, {-521, 3700, 1678, 0},
            {2751, -1093, 2831, 0}, {-3717, -722, -1562, 0}, {-444, -596, -4028, 0},
            {-1057, -3358, -2094, 0}, {-3500, -1082, 1832, 0}, {-1962, -389, -3574, 0},
            {-1146, 3849, 807, 0}, {-2979, 58, 2811, 0}, {-365, 3995, -825, 0},
            {1769, 3172, 1894, 0}, {-1520, 3575, 1298, 0}, {1092, 2103, -3341, 0},
            {1562, 3753, -498, 0}, {3965, -736, 715, 0}, {2646, 3074, -567, 0},
            {3420, 1501, 1681, 0}, {1427, 3828, -301, 0}, {417, -1550, -3768, 0},
            {2381, -2804, -1802, 0}, {3846, -1405, -99, 0}, {3619, 89, -1917, 0},
            {3933, 1007, -540, 0}, {3071, -1842, -1989, 0}, {2513, 2628, -1886, 0},
            {3927, -270, 1134, 0}, {3881, 1051, 781, 0}, {3852, -256, 1368, 0},
            {1679, -1113, -3567, 0}, {4094, 44, 133, 0}, {-50, 693, -4037, 0}, {965, 319, 3968, 0},
            {1384, 1134, 3685, 0}, {3644, 1757, -640, 0}, {3922, -465, 1084, 0},
            {508, 3696, 1692, 0}, {-2751, -1093, 2831, 0}, {3717, -722, -1562, 0},
            {280, -574, -4046, 0}, {1057, -3358, -2094, 0}, {365, 3995, -825, 0},
            {3500, -1082, 1832, 0}, {1962, -390, -3574, 0}, {2979, 58, 2811, 0},
            {-14, 1857, 3651, 0}, {-1392, 1134, 3682, 0}, {0, 3555, 2035, 0}, {0, 2597, -3168, 0},
            {0, 2120, -3505, 0}, {0, -2468, -3269, 0}, {-27, -1017, -3968, 0}, {0, 3897, 1260, 0},
            {0, -3351, -2355, 0},
        } },
        .group2 = { {{127, 51, 25, 0}, 48}, {
            {-1845, 423, 3632, 0}, {-2236, -828, 3331, 0}, {-1834, -1581, 3304, 0},
            {-3185, 386, 2546, 0}, {-1054, 2245, 3260, 0}, {-2478, -415, 3235, 0},
            {-1567, 613, 3734, 0}, {-3781, -460, 1507, 0}, {-3852, -255, 1368, 0},
            {-1089, -1740, 3545, 0}, {-970, 316, 3967, 0}, {-2979, 58, 2811, 0},
            {-1823, -912, 3552, 0}, {-1723, -1416, 3436, 0}, {-2798, -894, 2855, 0},
            {1849, 404, 3633, 0}, {2244, -846, 3321, 0}, {1801, -1547, 3338, 0},
            {3185, 386, 2546, 0}, {1054, 2245, 3260, 0}, {2473, -387, 3242, 0},
            {1567, 613, 3734, 0}, {3852, -256, 1368, 0}, {1089, -1740, 3545, 0},
            {965, 319, 3968, 0}, {2979, 58, 2811, 0}, {-1632, -1687, 3357, 0}, {0, -1013, 3969, 0},
            {0, 1945, 3605, 0}, {0, 825, 4012, 0}, {1632, -1687, 3357, 0}, {-1213, -760, 3838, 0},
            {1221, -761, 3835, 0}, {-2466, -385, 3248, 0}, {-1843, -1285, 3425, 0},
            {1865, -1278, 3415, 0}, {-2725, -127, 3055, 0}, {2718, -149, 3060, 0},
            {3727, -1, 1699, 0}, {-3727, -1, 1699, 0}, {-2128, -235, 3492, 0},
            {2128, -235, 3492, 0}, {-1321, -3511, 1644, 0}, {1276, -3511, 1678, 0},
            {2440, -2093, 2538, 0}, {-2467, -2111, 2497, 0}, {-924, -2908, 2732, 0},
            {889, -2910, 2742, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 48}, {
            {-1845, 423, 3632, 0}, {-2236, -828, 3331, 0}, {-1834, -1581, 3304, 0},
            {-3185, 386, 2546, 0}, {-1054, 2245, 3260, 0}, {-2478, -415, 3235, 0},
            {-1567, 613, 3734, 0}, {-3781, -460, 1507, 0}, {-3852, -255, 1368, 0},
            {-1089, -1740, 3545, 0}, {-970, 316, 3967, 0}, {-2979, 58, 2811, 0},
            {-1823, -912, 3552, 0}, {-1723, -1416, 3436, 0}, {-2798, -894, 2855, 0},
            {1849, 404, 3633, 0}, {2244, -846, 3321, 0}, {1801, -1547, 3338, 0},
            {3185, 386, 2546, 0}, {1054, 2245, 3260, 0}, {2473, -387, 3242, 0},
            {1567, 613, 3734, 0}, {3852, -256, 1368, 0}, {1089, -1740, 3545, 0},
            {965, 319, 3968, 0}, {2979, 58, 2811, 0}, {-1632, -1687, 3357, 0}, {0, -1013, 3969, 0},
            {0, 1945, 3605, 0}, {0, 825, 4012, 0}, {1632, -1687, 3357, 0}, {-1213, -760, 3838, 0},
            {1221, -761, 3835, 0}, {-2466, -385, 3248, 0}, {-1843, -1285, 3425, 0},
            {1865, -1278, 3415, 0}, {-2725, -127, 3055, 0}, {2718, -149, 3060, 0},
            {3727, -1, 1699, 0}, {-3727, -1, 1699, 0}, {-2128, -235, 3492, 0},
            {2128, -235, 3492, 0}, {-1321, -3511, 1644, 0}, {1276, -3511, 1678, 0},
            {2440, -2093, 2538, 0}, {-2467, -2111, 2497, 0}, {-924, -2908, 2732, 0},
            {889, -2910, 2742, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 40}, {
            {-823, 3863, 1084, 0}, {1520, 3575, 1298, 0}, {-1409, 3825, 404, 0},
            {45, 2920, 2872, 0}, {-3965, -737, 716, 0}, {-57, 2912, 2880, 0},
            {-1956, 3265, 1514, 0}, {3231, -716, 2413, 0}, {2518, 2667, -1823, 0},
            {1409, 3825, 404, 0}, {823, 3863, 1084, 0}, {-3644, 1757, -640, 0},
            {-3922, -465, 1084, 0}, {1146, 3849, 807, 0}, {2751, -1093, 2831, 0},
            {1480, 3569, 1360, 0}, {-3500, -1082, 1832, 0}, {-1146, 3849, 807, 0},
            {-365, 3995, -825, 0}, {-1520, 3575, 1298, 0}, {-1480, 3569, 1360, 0},
            {3470, 1637, 1434, 0}, {3965, -736, 715, 0}, {1956, 3265, 1514, 0},
            {-2292, 3061, 1469, 0}, {3786, -223, 1548, 0}, {-2518, 2667, -1823, 0},
            {1384, 1134, 3685, 0}, {3644, 1757, -640, 0}, {3922, -465, 1084, 0},
            {1397, 3425, 1758, 0}, {-2751, -1093, 2831, 0}, {365, 3995, -825, 0},
            {3500, -1082, 1832, 0}, {-1397, 3425, 1758, 0}, {-1392, 1134, 3682, 0},
            {-3231, -717, 2413, 0}, {-3786, -223, 1548, 0}, {-3470, 1637, 1434, 0},
            {2292, 3061, 1469, 0},
        } },
        .group5 = { {{127, 51, 25, 0}, 22}, {
            {-3212, -1596, 1978, 0}, {-3781, -460, 1507, 0}, {-3832, -517, 1352, 0},
            {-3940, -309, 1075, 0}, {-3852, -255, 1368, 0}, {-3493, -2136, 124, 0},
            {3220, -1594, 1967, 0}, {3781, -460, 1507, 0}, {3832, -517, 1352, 0},
            {3927, -270, 1134, 0}, {3852, -256, 1368, 0}, {3493, -2134, 151, 0},
            {3727, -1, 1699, 0}, {-3727, -1, 1699, 0}, {-4066, -481, 105, 0}, {4066, -481, 105, 0},
            {-2500, -176, 3239, 0}, {2500, -176, 3239, 0}, {-3881, -1281, -268, 0},
            {3881, -1281, -268, 0}, {2597, -717, 3085, 0}, {-2585, -667, 3107, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 22}, {
            {-3212, -1596, 1978, 0}, {-3781, -460, 1507, 0}, {-3832, -517, 1352, 0},
            {-3940, -309, 1075, 0}, {-3852, -255, 1368, 0}, {-3493, -2136, 124, 0},
            {3220, -1594, 1967, 0}, {3781, -460, 1507, 0}, {3832, -517, 1352, 0},
            {3927, -270, 1134, 0}, {3852, -256, 1368, 0}, {3493, -2134, 151, 0},
            {3727, -1, 1699, 0}, {-3727, -1, 1699, 0}, {-4066, -481, 105, 0}, {4066, -481, 105, 0},
            {-2500, -176, 3239, 0}, {2500, -176, 3239, 0}, {-3881, -1281, -268, 0},
            {3881, -1281, -268, 0}, {2597, -717, 3085, 0}, {-2585, -667, 3107, 0},
        } },
        .group7 = { {{127, 51, 22, 0}, 10}, {
            {2244, -846, 3321, 0}, {3781, -460, 1507, 0}, {1823, -912, 3552, 0},
            {1728, -1409, 3436, 0}, {2795, -893, 2858, 0}, {1632, -1687, 3357, 0},
            {2466, -385, 3248, 0}, {1865, -1278, 3415, 0}, {2718, -149, 3060, 0},
            {3727, -1, 1699, 0},
        } },
        .group8 = { {{127, 127, 127, 0}, 10}, {
            {2244, -846, 3321, 0}, {3781, -460, 1507, 0}, {1823, -912, 3552, 0},
            {1728, -1409, 3436, 0}, {2795, -893, 2858, 0}, {1632, -1687, 3357, 0},
            {2466, -385, 3248, 0}, {1865, -1278, 3415, 0}, {2718, -149, 3060, 0},
            {3727, -1, 1699, 0},
        } },
        .group9 = { {{191, 191, 191, 2}, 36}, {
            {0, 595, -5291, 0}, {5325, 0, 0, 0}, {0, -595, 5291, 0}, {-5325, 0, 0, 0},
            {-10, 4880, -2131, 0}, {5325, 16, 44, 0}, {11, -4880, 2131, 0}, {-5325, -16, -44, 0},
            {-8, 4361, 3055, 0}, {5323, -7, -146, 0}, {9, -4285, -3161, 0}, {-5324, -55, -55, 0},
            {0, -727, 5275, 0}, {5324, -75, 51, 0}, {-5324, -75, 51, 0}, {0, -4803, 2299, 0},
            {5322, -87, 147, 0}, {0, 4880, -2130, 0}, {-5322, -87, 147, 0}, {0, -4285, -3161, 0},
            {0, 4285, 3161, 0}, {1784, 1811, 4679, 0}, {-3340, 1405, 3902, 0},
            {3382, 1444, 3851, 0}, {-1347, 2429, 4543, 0}, {-4719, -1133, 2190, 0},
            {-1205, -4788, 1994, 0}, {4675, -1075, 2311, 0}, {1195, -4741, 2108, 0},
            {-17, 5291, 595, 0}, {4014, 1309, -3245, 0}, {-60, -3832, -3697, 0},
            {-4158, 932, -3193, 0}, {-3963, 1296, -3312, 0}, {75, -3825, -3704, 0},
            {4209, 946, -3121, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2818, 248), BAG2_COPY_IN(2819, 249), BAG2_COPY_IN(2827, 250),
            BAG2_COPY_IN(2832, 251), BAG2_COPY_IN(2833, 252), BAG2_COPY_IN(2841, 253),
            BAG2_COPY_IN(2847, 254),
        },
        .prims04 = {
            {{0, 57, 146, 115}, {581, 628, 608}, {0, 0}, {{81, 4}, {84, 7}, {84, 4}}, 0x00, 0},
            {{0, 6, 24, 57}, {551, 563, 581}, {0, 0}, {{80, 3}, {78, 5}, {81, 4}}, 0x00, 0},
            {{0, 44, 52, 60}, {570, 576, 583}, {0, 0}, {{80, 14}, {79, 11}, {79, 12}}, 0x00, 0},
            {{0, 143, 142, 39}, {626, 625, 566}, {0, 0}, {{84, 3}, {84, 2}, {81, 4}}, 0x00, 0},
            {{0, 23, 38, 56}, {562, 565, 580}, {0, 0}, {{79, 12}, {80, 9}, {79, 8}}, 0x00, 0},
            {{0, 10, 60, 52}, {731, 743, 739}, {0, 0}, {{118, 49}, {114, 41}, {114, 41}}, 0x00, 1},
            {{0, 132, 55, 128}, {621, 579, 619}, {0, 0}, {{86, 14}, {86, 13}, {88, 12}}, 0x00, 0},
            {{0, 105, 111, 81}, {600, 604, 594}, {0, 0}, {{88, 6}, {88, 9}, {88, 8}}, 0x00, 0},
            {{0, 38, 23, 19}, {565, 562, 561}, {0, 0}, {{80, 9}, {79, 12}, {80, 12}}, 0x00, 0},
            {{0, 57, 24, 45}, {581, 563, 571}, {0, 0}, {{81, 4}, {78, 5}, {81, 6}}, 0x00, 0},
            {{0, 145, 146, 15}, {627, 628, 560}, {0, 0}, {{84, 10}, {84, 7}, {81, 8}}, 0x00, 0},
            {{0, 8, 14, 39}, {553, 559, 566}, {0, 0}, {{82, 3}, {81, 5}, {81, 4}}, 0x00, 0},
            {{0, 15, 146, 45}, {560, 628, 571}, {0, 0}, {{81, 8}, {84, 7}, {81, 6}}, 0x00, 0},
            {{0, 1, 54, 141}, {549, 578, 624}, {0, 0}, {{81, 9}, {81, 6}, {83, 8}}, 0x00, 0},
            {{0, 39, 14, 12}, {566, 559, 557}, {0, 0}, {{81, 4}, {81, 5}, {79, 5}}, 0x00, 0},
            {{0, 49, 138, 117}, {574, 622, 609}, {0, 0}, {{82, 14}, {83, 13}, {85, 14}}, 0x00, 0},
            {{0, 56, 46, 23}, {580, 572, 562}, {0, 0}, {{79, 8}, {77, 9}, {79, 12}}, 0x00, 0},
            {{0, 141, 69, 47}, {624, 588, 573}, {0, 0}, {{83, 8}, {86, 9}, {85, 10}}, 0x00, 0},
            {{0, 60, 123, 64}, {583, 614, 586}, {0, 0}, {{79, 12}, {81, 13}, {81, 14}}, 0x00, 0},
            {{0, 38, 45, 56}, {565, 571, 580}, {0, 0}, {{80, 9}, {81, 6}, {79, 8}}, 0x00, 0},
            {{0, 115, 143, 6}, {608, 626, 551}, {0, 0}, {{84, 4}, {84, 3}, {80, 3}}, 0x00, 0},
            {{0, 38, 58, 15}, {565, 582, 560}, {0, 0}, {{80, 9}, {82, 10}, {81, 8}}, 0x00, 0},
            {{0, 124, 113, 106}, {615, 606, 601}, {0, 0}, {{88, 8}, {86, 6}, {87, 9}}, 0x00, 0},
            {{0, 8, 76, 147}, {553, 591, 629}, {0, 0}, {{82, 3}, {85, 3}, {83, 6}}, 0x00, 0},
            {{0, 23, 46, 52}, {562, 572, 576}, {0, 0}, {{79, 12}, {77, 9}, {79, 11}}, 0x00, 0},
            {{0, 37, 43, 46}, {564, 569, 572}, {0, 0}, {{79, 6}, {79, 9}, {77, 9}}, 0x00, 0},
            {{0, 8, 142, 76}, {553, 625, 591}, {0, 0}, {{82, 3}, {84, 2}, {85, 3}}, 0x00, 0},
            {{0, 91, 114, 124}, {598, 607, 615}, {0, 0}, {{88, 12}, {90, 9}, {88, 8}}, 0x00, 0},
            {{0, 14, 8, 147}, {559, 553, 629}, {0, 0}, {{81, 5}, {82, 3}, {83, 6}}, 0x00, 0},
            {{0, 45, 146, 57}, {571, 628, 581}, {0, 0}, {{81, 6}, {84, 7}, {81, 4}}, 0x00, 0},
            {{0, 250, 19, 23}, {438, 561, 562}, {0, 0}, {{81, 15}, {80, 12}, {79, 12}}, 0x00, 0},
            {{0, 46, 56, 37}, {572, 580, 564}, {0, 0}, {{77, 9}, {79, 8}, {79, 6}}, 0x00, 0},
            {{0, 7, 1, 141}, {552, 549, 624}, {0, 0}, {{82, 10}, {81, 9}, {83, 8}}, 0x00, 0},
            {{0, 41, 61, 23}, {567, 584, 562}, {0, 0}, {{80, 14}, {79, 14}, {79, 12}}, 0x00, 0},
            {{0, 138, 49, 140}, {622, 574, 623}, {0, 0}, {{83, 13}, {82, 14}, {81, 13}}, 0x00, 0},
            {{0, 44, 41, 52}, {570, 567, 576}, {0, 0}, {{80, 14}, {80, 14}, {79, 11}}, 0x00, 0},
            {{0, 81, 111, 69}, {594, 604, 588}, {0, 0}, {{88, 8}, {88, 9}, {86, 9}}, 0x00, 0},
            {{0, 38, 15, 45}, {565, 560, 571}, {0, 0}, {{80, 9}, {81, 8}, {81, 6}}, 0x00, 0},
            {{0, 43, 37, 13}, {569, 564, 558}, {0, 0}, {{79, 9}, {79, 6}, {79, 8}}, 0x00, 0},
            {{0, 141, 54, 147}, {624, 578, 629}, {0, 0}, {{83, 8}, {81, 6}, {83, 6}}, 0x00, 0},
            {{0, 64, 44, 60}, {586, 570, 583}, {0, 0}, {{81, 14}, {80, 14}, {79, 12}}, 0x00, 0},
            {{0, 19, 250, 254}, {561, 438, 440}, {0, 0}, {{80, 12}, {81, 15}, {84, 15}}, 0x00, 0},
            {{0, 23, 61, 250}, {562, 584, 438}, {0, 0}, {{79, 12}, {79, 14}, {81, 15}}, 0x00, 0},
            {{0, 52, 41, 23}, {576, 567, 562}, {0, 0}, {{79, 11}, {80, 14}, {79, 12}}, 0x00, 0},
            {{0, 115, 125, 74}, {608, 616, 590}, {0, 0}, {{84, 4}, {86, 4}, {87, 3}}, 0x00, 0},
            {{0, 14, 147, 54}, {559, 629, 578}, {0, 0}, {{81, 5}, {83, 6}, {81, 6}}, 0x00, 0},
            {{0, 6, 57, 115}, {551, 581, 608}, {0, 0}, {{80, 3}, {81, 4}, {84, 4}}, 0x00, 0},
            {{0, 148, 145, 58}, {630, 627, 582}, {0, 0}, {{84, 12}, {84, 10}, {82, 10}}, 0x00, 0},
            {{0, 74, 143, 115}, {590, 626, 608}, {0, 0}, {{87, 3}, {84, 3}, {84, 4}}, 0x00, 0},
            {{0, 125, 92, 74}, {616, 599, 590}, {0, 0}, {{86, 4}, {89, 5}, {87, 3}}, 0x00, 0},
            {{0, 120, 128, 78}, {756, 760, 749}, {0, 0}, {{118, 48}, {118, 49}, {114, 41}}, 0x00, 1},
            {{0, 143, 74, 107}, {626, 590, 602}, {0, 0}, {{84, 3}, {87, 3}, {86, 4}}, 0x00, 0},
            {{0, 124, 106, 91}, {615, 601, 598}, {0, 0}, {{88, 8}, {87, 9}, {88, 12}}, 0x00, 0},
            {{0, 120, 114, 91}, {612, 607, 598}, {0, 0}, {{88, 11}, {90, 9}, {88, 12}}, 0x00, 0},
            {{0, 132, 117, 118}, {621, 609, 610}, {0, 0}, {{86, 14}, {85, 14}, {86, 13}}, 0x00, 0},
            {{0, 87, 91, 106}, {597, 598, 601}, {0, 0}, {{87, 12}, {88, 12}, {87, 9}}, 0x00, 0},
            {{0, 113, 92, 125}, {606, 599, 616}, {0, 0}, {{86, 6}, {89, 5}, {86, 4}}, 0x00, 0},
            {{0, 115, 146, 125}, {608, 628, 616}, {0, 0}, {{84, 4}, {84, 7}, {86, 4}}, 0x00, 0},
            {{0, 83, 146, 145}, {596, 628, 627}, {0, 0}, {{86, 8}, {84, 7}, {84, 10}}, 0x00, 0},
            {{0, 113, 146, 83}, {606, 628, 596}, {0, 0}, {{86, 6}, {84, 7}, {86, 8}}, 0x00, 0},
            {{0, 141, 122, 69}, {624, 613, 588}, {0, 0}, {{83, 8}, {86, 6}, {86, 9}}, 0x00, 0},
            {{0, 80, 82, 107}, {593, 595, 602}, {0, 0}, {{88, 5}, {86, 5}, {86, 4}}, 0x00, 0},
            {{0, 81, 69, 122}, {594, 588, 613}, {0, 0}, {{88, 8}, {86, 9}, {86, 6}}, 0x00, 0},
            {{0, 122, 82, 80}, {613, 595, 593}, {0, 0}, {{86, 6}, {86, 5}, {88, 5}}, 0x00, 0},
            {{0, 12, 13, 37}, {557, 558, 564}, {0, 0}, {{79, 5}, {79, 8}, {79, 6}}, 0x00, 0},
            {{0, 122, 80, 81}, {613, 593, 594}, {0, 0}, {{86, 6}, {88, 5}, {88, 8}}, 0x00, 0},
            {{0, 54, 13, 12}, {578, 558, 557}, {0, 0}, {{81, 6}, {79, 8}, {79, 5}}, 0x00, 0},
            {{0, 83, 126, 106}, {596, 617, 601}, {0, 0}, {{86, 8}, {85, 10}, {87, 9}}, 0x00, 0},
            {{0, 54, 1, 13}, {578, 549, 558}, {0, 0}, {{81, 6}, {81, 9}, {79, 8}}, 0x00, 0},
            {{0, 114, 111, 105}, {607, 604, 600}, {0, 0}, {{90, 9}, {88, 9}, {88, 6}}, 0x00, 0},
            {{0, 24, 6, 39}, {563, 551, 566}, {0, 0}, {{78, 5}, {80, 3}, {81, 4}}, 0x00, 0},
            {{0, 147, 76, 82}, {629, 591, 595}, {0, 0}, {{83, 6}, {85, 3}, {86, 5}}, 0x00, 0},
            {{0, 125, 146, 113}, {616, 628, 606}, {0, 0}, {{86, 4}, {84, 7}, {86, 6}}, 0x00, 0},
            {{0, 91, 87, 253}, {598, 597, 439}, {0, 0}, {{88, 12}, {87, 12}, {86, 15}}, 0x00, 0},
            {{0, 105, 124, 114}, {600, 615, 607}, {0, 0}, {{88, 6}, {88, 8}, {90, 9}}, 0x00, 0},
            {{0, 47, 70, 141}, {573, 589, 624}, {0, 0}, {{85, 10}, {84, 10}, {83, 8}}, 0x00, 0},
            {{0, 91, 129, 109}, {598, 620, 603}, {0, 0}, {{88, 12}, {88, 14}, {87, 14}}, 0x00, 0},
            {{0, 120, 109, 112}, {612, 603, 605}, {0, 0}, {{88, 11}, {87, 14}, {87, 14}}, 0x00, 0},
            {{0, 1, 43, 13}, {549, 569, 558}, {0, 0}, {{81, 9}, {79, 9}, {79, 8}}, 0x00, 0},
            {{0, 120, 111, 114}, {612, 604, 607}, {0, 0}, {{88, 11}, {88, 9}, {90, 9}}, 0x00, 0},
            {{0, 113, 83, 106}, {606, 596, 601}, {0, 0}, {{86, 6}, {86, 8}, {87, 9}}, 0x00, 0},
            {{0, 80, 107, 105}, {593, 602, 600}, {0, 0}, {{88, 5}, {86, 4}, {88, 6}}, 0x00, 0},
            {{0, 147, 122, 141}, {629, 613, 624}, {0, 0}, {{83, 6}, {86, 6}, {83, 8}}, 0x00, 0},
            {{0, 128, 112, 132}, {619, 605, 621}, {0, 0}, {{88, 12}, {87, 14}, {86, 14}}, 0x00, 0},
            {{0, 87, 148, 254}, {597, 630, 440}, {0, 0}, {{87, 12}, {84, 12}, {84, 15}}, 0x00, 0},
            {{0, 253, 129, 91}, {439, 620, 598}, {0, 0}, {{86, 15}, {88, 14}, {88, 12}}, 0x00, 0},
            {{0, 12, 14, 54}, {557, 559, 578}, {0, 0}, {{79, 5}, {81, 5}, {81, 6}}, 0x00, 0},
            {{0, 107, 74, 92}, {602, 590, 599}, {0, 0}, {{86, 4}, {87, 3}, {89, 5}}, 0x00, 0},
            {{0, 122, 147, 82}, {613, 629, 595}, {0, 0}, {{86, 6}, {83, 6}, {86, 5}}, 0x00, 0},
            {{0, 91, 109, 120}, {598, 603, 612}, {0, 0}, {{88, 12}, {87, 14}, {88, 11}}, 0x00, 0},
            {{0, 126, 145, 148}, {617, 627, 630}, {0, 0}, {{85, 10}, {84, 10}, {84, 12}}, 0x00, 0},
            {{0, 19, 58, 38}, {561, 582, 565}, {0, 0}, {{80, 12}, {82, 10}, {80, 9}}, 0x00, 0},
            {{0, 106, 126, 87}, {601, 617, 597}, {0, 0}, {{87, 9}, {85, 10}, {87, 12}}, 0x00, 0},
            {{0, 254, 148, 19}, {440, 630, 561}, {0, 0}, {{84, 15}, {84, 12}, {80, 12}}, 0x00, 0},
            {{0, 254, 253, 87}, {440, 439, 597}, {0, 0}, {{84, 15}, {86, 15}, {87, 12}}, 0x00, 0},
            {{0, 148, 87, 126}, {630, 597, 617}, {0, 0}, {{84, 12}, {87, 12}, {85, 10}}, 0x00, 0},
            {{0, 58, 19, 148}, {582, 561, 630}, {0, 0}, {{82, 10}, {80, 12}, {84, 12}}, 0x00, 0},
            {{0, 145, 126, 83}, {627, 617, 596}, {0, 0}, {{84, 10}, {85, 10}, {86, 8}}, 0x00, 0},
            {{0, 15, 58, 145}, {560, 582, 627}, {0, 0}, {{81, 8}, {82, 10}, {84, 10}}, 0x00, 0},
            {{0, 140, 49, 64}, {623, 574, 586}, {0, 0}, {{81, 13}, {82, 14}, {81, 14}}, 0x00, 0},
            {{0, 11, 138, 9}, {556, 622, 554}, {0, 0}, {{84, 12}, {83, 13}, {83, 12}}, 0x00, 0},
            {{0, 118, 117, 138}, {610, 609, 622}, {0, 0}, {{86, 13}, {85, 14}, {83, 13}}, 0x00, 0},
            {{0, 140, 131, 75}, {762, 761, 747}, {0, 0}, {{144, 59}, {132, 25}, {136, 9}}, 0x00, 1},
            {{0, 63, 68, 1}, {585, 587, 549}, {0, 0}, {{81, 11}, {80, 10}, {81, 9}}, 0x00, 0},
            {{0, 7, 63, 1}, {552, 585, 549}, {0, 0}, {{82, 10}, {81, 11}, {81, 9}}, 0x00, 0},
            {{0, 69, 119, 127}, {588, 611, 618}, {0, 0}, {{86, 9}, {88, 10}, {87, 10}}, 0x00, 0},
            {{0, 53, 47, 69}, {577, 573, 588}, {0, 0}, {{86, 11}, {85, 10}, {86, 9}}, 0x00, 0},
            {{0, 127, 53, 69}, {618, 577, 588}, {0, 0}, {{87, 10}, {86, 11}, {86, 9}}, 0x00, 0},
            {{0, 1, 68, 51}, {549, 587, 575}, {0, 0}, {{81, 9}, {80, 10}, {79, 10}}, 0x00, 0},
            {{0, 107, 82, 76}, {602, 595, 591}, {0, 0}, {{86, 4}, {86, 5}, {85, 3}}, 0x00, 0},
            {{0, 107, 76, 142}, {602, 591, 625}, {0, 0}, {{86, 4}, {85, 3}, {84, 2}}, 0x00, 0},
            {{0, 142, 143, 107}, {625, 626, 602}, {0, 0}, {{84, 2}, {84, 3}, {86, 4}}, 0x00, 0},
            {{0, 39, 6, 143}, {566, 551, 626}, {0, 0}, {{81, 4}, {80, 3}, {84, 3}}, 0x00, 0},
            {{0, 39, 142, 8}, {566, 625, 553}, {0, 0}, {{81, 4}, {84, 2}, {82, 3}}, 0x00, 0},
            {{0, 138, 11, 118}, {622, 556, 610}, {0, 0}, {{83, 13}, {84, 12}, {86, 13}}, 0x00, 0},
            {{0, 140, 9, 138}, {623, 554, 622}, {0, 0}, {{81, 13}, {83, 12}, {83, 13}}, 0x00, 0},
            {{0, 59, 121, 118}, {742, 757, 754}, {0, 0}, {{121, 14}, {132, 25}, {144, 59}}, 0x00, 1},
            {{0, 0, 131, 140}, {727, 761, 762}, {0, 0}, {{121, 14}, {132, 25}, {144, 59}}, 0x00, 1},
            {{0, 96, 59, 118}, {751, 742, 754}, {0, 0}, {{109, 24}, {121, 14}, {144, 59}}, 0x00, 1},
            {{0, 140, 75, 247}, {762, 747, 766}, {0, 0}, {{144, 59}, {136, 9}, {150, 6}}, 0x00, 1},
            {{0, 118, 121, 50}, {754, 757, 737}, {0, 0}, {{144, 59}, {132, 25}, {136, 9}}, 0x00, 1},
            {{0, 118, 50, 77}, {754, 737, 748}, {0, 0}, {{144, 59}, {136, 9}, {150, 6}}, 0x00, 1},
            {{0, 246, 0, 140}, {765, 727, 762}, {0, 0}, {{109, 24}, {121, 14}, {144, 59}}, 0x00, 1},
            {{0, 140, 64, 123}, {623, 586, 614}, {0, 0}, {{81, 13}, {81, 14}, {81, 13}}, 0x00, 0},
            {{0, 55, 132, 118}, {579, 621, 610}, {0, 0}, {{86, 13}, {86, 14}, {86, 13}}, 0x00, 0},
            {{0, 141, 2, 7}, {624, 550, 552}, {0, 0}, {{83, 8}, {83, 10}, {82, 10}}, 0x00, 0},
            {{0, 70, 2, 141}, {589, 550, 624}, {0, 0}, {{84, 10}, {83, 10}, {83, 8}}, 0x00, 0},
            {{0, 56, 45, 24}, {580, 571, 563}, {0, 0}, {{79, 8}, {81, 6}, {78, 5}}, 0x00, 0},
            {{0, 113, 124, 92}, {606, 615, 599}, {0, 0}, {{86, 6}, {88, 8}, {89, 5}}, 0x00, 0},
            {{0, 107, 92, 105}, {602, 599, 600}, {0, 0}, {{86, 4}, {89, 5}, {88, 6}}, 0x00, 0},
            {{0, 37, 24, 39}, {564, 563, 566}, {0, 0}, {{79, 6}, {78, 5}, {81, 4}}, 0x00, 0},
            {{0, 37, 56, 24}, {564, 580, 563}, {0, 0}, {{79, 6}, {79, 8}, {78, 5}}, 0x00, 0},
            {{0, 92, 124, 105}, {599, 615, 600}, {0, 0}, {{89, 5}, {88, 8}, {88, 6}}, 0x00, 0},
            {{0, 120, 112, 128}, {612, 605, 619}, {0, 0}, {{88, 11}, {87, 14}, {88, 12}}, 0x00, 0},
            {{0, 52, 46, 43}, {576, 572, 569}, {0, 0}, {{79, 11}, {77, 9}, {79, 9}}, 0x00, 0},
            {{0, 105, 81, 80}, {600, 594, 593}, {0, 0}, {{88, 6}, {88, 8}, {88, 5}}, 0x00, 0},
            {{0, 37, 39, 12}, {564, 566, 557}, {0, 0}, {{79, 6}, {81, 4}, {79, 5}}, 0x00, 0},
            {{0, 119, 69, 111}, {611, 588, 604}, {0, 0}, {{88, 10}, {86, 9}, {88, 9}}, 0x00, 0},
            {{0, 120, 78, 119}, {612, 592, 611}, {0, 0}, {{88, 11}, {88, 11}, {88, 10}}, 0x00, 0},
            {{0, 43, 1, 51}, {569, 549, 575}, {0, 0}, {{79, 9}, {81, 9}, {79, 10}}, 0x00, 0},
            {{0, 51, 10, 52}, {575, 555, 576}, {0, 0}, {{79, 10}, {79, 11}, {79, 11}}, 0x00, 0},
            {{0, 51, 52, 43}, {575, 576, 569}, {0, 0}, {{79, 10}, {79, 11}, {79, 9}}, 0x00, 0},
            {{0, 111, 120, 119}, {604, 612, 611}, {0, 0}, {{88, 9}, {88, 11}, {88, 10}}, 0x00, 0},
        },
        .prims05 = {
            {{51, 246, 245, 10}, {731, 764, 765, 738}, {{116, 46}, {116, 45}, {109, 24}, {109, 23}}, 0x00, 1, {0, 0}},
            {{79, 42, 110, 28}, {733, 753, 735, 750}, {{163, 27}, {163, 32}, {158, 32}, {158, 27}}, 0x00, 1, {0, 0}},
            {{42, 2, 70, 110}, {568, 589, 550, 568}, {{84, 11}, {84, 10}, {83, 10}, {83, 11}}, 0x00, 0, {0, 0}},
            {{246, 51, 68, 0}, {727, 745, 738, 765}, {{121, 14}, {121, 14}, {109, 24}, {109, 23}}, 0x00, 1, {0, 0}},
            {{245, 244, 60, 10}, {731, 743, 763, 764}, {{116, 45}, {118, 49}, {118, 48}, {116, 46}}, 0x00, 1, {0, 0}},
            {{59, 96, 70, 47}, {736, 746, 751, 742}, {{137, 9}, {150, 6}, {150, 6}, {136, 10}}, 0x00, 1, {0, 0}},
            {{247, 2, 42, 79}, {750, 735, 728, 766}, {{158, 27}, {158, 32}, {150, 6}, {150, 6}}, 0x00, 1, {0, 0}},
            {{96, 28, 110, 70}, {746, 753, 733, 751}, {{150, 6}, {150, 6}, {158, 27}, {158, 32}}, 0x00, 1, {0, 0}},
            {{119, 78, 103, 77}, {748, 752, 749, 755}, {{121, 14}, {121, 14}, {109, 24}, {109, 23}}, 0x00, 1, {0, 0}},
            {{103, 78, 128, 35}, {734, 760, 749, 752}, {{116, 46}, {116, 45}, {118, 49}, {118, 48}}, 0x00, 1, {0, 0}},
            {{28, 11, 9, 79}, {750, 730, 732, 733}, {{158, 27}, {157, 31}, {163, 32}, {163, 27}}, 0x00, 1, {0, 0}},
            {{55, 118, 35, 128}, {760, 734, 754, 741}, {{118, 49}, {118, 49}, {142, 59}, {144, 59}}, 0x00, 1, {0, 0}},
            {{123, 60, 244, 140}, {762, 763, 743, 758}, {{144, 59}, {118, 49}, {118, 49}, {142, 59}}, 0x00, 1, {0, 0}},
            {{75, 7, 2, 247}, {766, 728, 729, 747}, {{150, 6}, {150, 6}, {136, 10}, {137, 9}}, 0x00, 1, {0, 0}},
            {{77, 50, 127, 119}, {755, 759, 737, 748}, {{109, 23}, {121, 14}, {121, 14}, {109, 24}}, 0x00, 1, {0, 0}},
            {{121, 59, 47, 53}, {740, 736, 742, 757}, {{133, 25}, {136, 10}, {137, 9}, {133, 26}}, 0x00, 1, {0, 0}},
            {{50, 121, 53, 127}, {759, 740, 757, 737}, {{121, 14}, {133, 26}, {133, 25}, {121, 14}}, 0x00, 1, {0, 0}},
            {{0, 68, 63, 131}, {761, 744, 745, 727}, {{133, 26}, {133, 25}, {121, 14}, {121, 14}}, 0x00, 1, {0, 0}},
            {{131, 63, 7, 75}, {747, 729, 744, 761}, {{136, 10}, {137, 9}, {133, 26}, {133, 25}}, 0x00, 1, {0, 0}},
            {{28, 96, 118, 11}, {732, 754, 751, 733}, {{118, 49}, {144, 59}, {109, 24}, {116, 46}}, 0x00, 1, {0, 0}},
            {{103, 35, 118, 77}, {748, 754, 734, 752}, {{150, 6}, {144, 59}, {157, 31}, {158, 27}}, 0x00, 1, {0, 0}},
            {{245, 246, 140, 244}, {763, 762, 765, 764}, {{118, 49}, {144, 59}, {109, 24}, {116, 46}}, 0x00, 1, {0, 0}},
            {{79, 9, 140, 247}, {766, 762, 730, 750}, {{150, 6}, {144, 59}, {157, 31}, {158, 27}}, 0x00, 1, {0, 0}},
        },
        .prims06 = {
            {{0, 21, 41, 177}, {474, 486, 530}, {0, 0}},
            {{0, 27, 95, 139}, {478, 498, 511}, {0, 0}},
            {{0, 164, 40, 152}, {519, 485, 513}, {0, 0}},
            {{0, 36, 152, 40}, {484, 513, 485}, {0, 0}},
            {{0, 18, 248, 17}, {473, 417, 472}, {0, 0}},
            {{0, 5, 18, 17}, {470, 473, 472}, {0, 0}},
            {{0, 30, 152, 65}, {480, 513, 489}, {0, 0}},
            {{0, 61, 21, 22}, {487, 474, 475}, {0, 0}},
            {{0, 250, 62, 16}, {421, 488, 471}, {0, 0}},
            {{0, 61, 41, 21}, {487, 486, 474}, {0, 0}},
            {{0, 31, 27, 139}, {481, 478, 511}, {0, 0}},
            {{0, 27, 31, 25}, {478, 481, 476}, {0, 0}},
            {{0, 30, 65, 161}, {480, 489, 516}, {0, 0}},
            {{0, 249, 16, 17}, {418, 471, 472}, {0, 0}},
            {{0, 17, 248, 249}, {472, 417, 418}, {0, 0}},
            {{0, 29, 32, 169}, {479, 482, 522}, {0, 0}},
            {{0, 164, 32, 29}, {519, 482, 479}, {0, 0}},
            {{0, 164, 30, 32}, {519, 480, 482}, {0, 0}},
            {{0, 32, 30, 25}, {482, 480, 476}, {0, 0}},
            {{0, 240, 22, 175}, {545, 475, 528}, {0, 0}},
            {{0, 65, 136, 161}, {489, 510, 516}, {0, 0}},
            {{0, 233, 230, 62}, {538, 535, 488}, {0, 0}},
            {{0, 163, 149, 133}, {518, 512, 509}, {0, 0}},
            {{0, 161, 26, 30}, {516, 477, 480}, {0, 0}},
            {{0, 165, 98, 153}, {520, 500, 514}, {0, 0}},
            {{0, 108, 153, 104}, {505, 514, 504}, {0, 0}},
            {{0, 85, 251, 86}, {492, 424, 493}, {0, 0}},
            {{0, 73, 97, 85}, {490, 499, 492}, {0, 0}},
            {{0, 133, 153, 98}, {509, 514, 500}, {0, 0}},
            {{0, 90, 89, 129}, {495, 494, 507}, {0, 0}},
            {{0, 84, 130, 253}, {491, 508, 428}, {0, 0}},
            {{0, 89, 109, 129}, {494, 506, 507}, {0, 0}},
            {{0, 139, 95, 99}, {511, 498, 501}, {0, 0}},
            {{0, 93, 99, 95}, {496, 501, 498}, {0, 0}},
            {{0, 102, 94, 98}, {503, 497, 500}, {0, 0}},
            {{0, 85, 84, 252}, {492, 491, 425}, {0, 0}},
            {{0, 73, 171, 168}, {490, 524, 521}, {0, 0}},
            {{0, 252, 251, 85}, {425, 424, 492}, {0, 0}},
            {{0, 163, 98, 94}, {518, 500, 497}, {0, 0}},
            {{0, 97, 100, 165}, {499, 502, 520}, {0, 0}},
            {{0, 93, 98, 100}, {496, 500, 502}, {0, 0}},
            {{0, 236, 90, 129}, {541, 495, 507}, {0, 0}},
            {{0, 228, 89, 90}, {533, 494, 495}, {0, 0}},
            {{0, 104, 162, 108}, {504, 517, 505}, {0, 0}},
            {{0, 40, 160, 36}, {485, 515, 484}, {0, 0}},
            {{0, 26, 34, 30}, {477, 483, 480}, {0, 0}},
            {{0, 98, 163, 133}, {500, 518, 509}, {0, 0}},
            {{0, 152, 30, 164}, {513, 480, 519}, {0, 0}},
            {{0, 153, 108, 165}, {514, 505, 520}, {0, 0}},
            {{0, 100, 98, 165}, {502, 500, 520}, {0, 0}},
            {{0, 85, 97, 173}, {492, 499, 526}, {0, 0}},
            {{0, 172, 29, 17}, {525, 479, 472}, {0, 0}},
            {{0, 253, 252, 84}, {428, 425, 491}, {0, 0}},
            {{0, 16, 249, 250}, {471, 418, 421}, {0, 0}},
            {{0, 130, 84, 173}, {508, 491, 526}, {0, 0}},
            {{0, 172, 16, 62}, {525, 471, 488}, {0, 0}},
            {{0, 173, 84, 85}, {526, 491, 492}, {0, 0}},
            {{0, 169, 170, 5}, {522, 523, 470}, {0, 0}},
            {{0, 168, 100, 97}, {521, 502, 499}, {0, 0}},
            {{0, 97, 73, 168}, {499, 490, 521}, {0, 0}},
            {{0, 169, 5, 29}, {522, 470, 479}, {0, 0}},
            {{0, 238, 130, 174}, {543, 508, 527}, {0, 0}},
            {{0, 242, 62, 179}, {547, 488, 532}, {0, 0}},
            {{0, 229, 130, 176}, {534, 508, 529}, {0, 0}},
            {{0, 176, 228, 229}, {529, 533, 534}, {0, 0}},
            {{0, 235, 174, 130}, {540, 527, 508}, {0, 0}},
            {{0, 232, 175, 22}, {537, 528, 475}, {0, 0}},
            {{0, 177, 62, 230}, {530, 488, 535}, {0, 0}},
            {{0, 230, 231, 177}, {535, 536, 530}, {0, 0}},
            {{0, 233, 175, 232}, {538, 528, 537}, {0, 0}},
            {{0, 234, 174, 235}, {539, 527, 540}, {0, 0}},
            {{0, 238, 174, 237}, {543, 527, 542}, {0, 0}},
            {{0, 240, 175, 241}, {545, 528, 546}, {0, 0}},
            {{0, 130, 229, 235}, {508, 534, 540}, {0, 0}},
            {{0, 62, 175, 233}, {488, 528, 538}, {0, 0}},
            {{0, 90, 174, 234}, {495, 527, 539}, {0, 0}},
            {{0, 90, 234, 228}, {495, 539, 533}, {0, 0}},
            {{0, 231, 232, 22}, {536, 537, 475}, {0, 0}},
            {{0, 85, 86, 73}, {492, 493, 490}, {0, 0}},
            {{0, 17, 29, 5}, {472, 479, 470}, {0, 0}},
            {{0, 17, 16, 172}, {472, 471, 525}, {0, 0}},
        },
        .prims07 = {
            {{86, 251, 248, 18}, {473, 417, 424, 493}},
            {{73, 86, 18, 5}, {470, 473, 493, 490}},
            {{95, 27, 34, 102}, {503, 483, 478, 498}},
            {{94, 102, 34, 26}, {477, 483, 503, 497}},
            {{161, 163, 94, 26}, {477, 497, 518, 516}},
            {{179, 62, 250, 61}, {487, 421, 488, 532}},
            {{27, 25, 30, 34}, {483, 480, 476, 478}},
            {{243, 61, 22, 240}, {545, 475, 487, 548}},
            {{176, 109, 89, 228}, {533, 494, 506, 529}},
            {{178, 129, 253, 130}, {508, 428, 507, 531}},
            {{95, 102, 98, 93}, {496, 500, 503, 498}},
            {{237, 174, 90, 236}, {541, 495, 527, 542}},
            {{170, 171, 73, 5}, {470, 490, 524, 523}},
            {{178, 130, 238, 239}, {544, 543, 508, 531}},
            {{241, 175, 62, 242}, {547, 488, 528, 546}},
            {{242, 179, 61, 243}, {548, 487, 532, 547}},
            {{239, 236, 129, 178}, {531, 507, 541, 544}},
            {{181, 185, 184, 180}, {831, 835, 836, 832}},
            {{186, 185, 181, 182}, {833, 832, 836, 837}},
            {{186, 182, 183, 187}, {838, 834, 833, 837}},
            {{183, 180, 184, 187}, {838, 835, 831, 834}},
            {{234, 189, 188, 228}, {852, 839, 840, 858}},
            {{190, 189, 234, 235}, {859, 858, 840, 841}},
            {{235, 229, 191, 190}, {841, 842, 853, 859}},
            {{191, 229, 228, 188}, {839, 852, 853, 842}},
            {{189, 193, 192, 188}, {839, 843, 844, 840}},
            {{190, 194, 193, 189}, {840, 844, 831, 841}},
            {{190, 191, 195, 194}, {831, 845, 842, 841}},
            {{191, 188, 192, 195}, {845, 843, 839, 842}},
            {{193, 197, 196, 192}, {843, 846, 847, 844}},
            {{198, 197, 193, 194}, {831, 844, 847, 848}},
            {{198, 194, 195, 199}, {849, 845, 831, 848}},
            {{195, 192, 196, 199}, {849, 846, 843, 845}},
            {{197, 201, 200, 196}, {846, 850, 832, 847}},
            {{198, 202, 201, 197}, {847, 832, 851, 848}},
            {{198, 199, 203, 202}, {851, 834, 849, 848}},
            {{199, 196, 200, 203}, {834, 850, 846, 849}},
            {{181, 180, 200, 201}, {832, 850, 831, 832}},
            {{202, 182, 181, 201}, {832, 832, 833, 851}},
            {{202, 203, 183, 182}, {833, 834, 834, 851}},
            {{183, 203, 200, 180}, {831, 850, 834, 834}},
            {{238, 186, 187, 239}, {863, 838, 837, 862}},
            {{186, 238, 237, 185}, {836, 861, 862, 837}},
            {{237, 236, 184, 185}, {836, 835, 860, 861}},
            {{187, 184, 236, 239}, {863, 860, 835, 838}},
            {{205, 209, 208, 204}, {831, 835, 836, 832}},
            {{210, 209, 205, 206}, {833, 832, 836, 837}},
            {{210, 206, 207, 211}, {838, 834, 833, 837}},
            {{207, 204, 208, 211}, {838, 835, 831, 834}},
            {{230, 213, 212, 231}, {855, 839, 840, 854}},
            {{214, 213, 230, 233}, {857, 854, 840, 841}},
            {{233, 232, 215, 214}, {841, 842, 856, 857}},
            {{215, 232, 231, 212}, {839, 855, 856, 842}},
            {{213, 217, 216, 212}, {839, 843, 844, 840}},
            {{214, 218, 217, 213}, {840, 844, 831, 841}},
            {{214, 215, 219, 218}, {831, 845, 842, 841}},
            {{215, 212, 216, 219}, {845, 843, 839, 842}},
            {{217, 221, 220, 216}, {843, 846, 847, 844}},
            {{222, 221, 217, 218}, {831, 844, 847, 848}},
            {{222, 218, 219, 223}, {849, 845, 831, 848}},
            {{219, 216, 220, 223}, {849, 846, 843, 845}},
            {{225, 224, 220, 221}, {847, 846, 850, 832}},
            {{222, 226, 225, 221}, {847, 832, 851, 848}},
            {{222, 223, 227, 226}, {851, 834, 849, 848}},
            {{223, 220, 224, 227}, {834, 850, 846, 849}},
            {{205, 204, 224, 225}, {832, 850, 831, 832}},
            {{226, 206, 205, 225}, {832, 832, 833, 851}},
            {{226, 227, 207, 206}, {833, 834, 834, 851}},
            {{207, 227, 224, 204}, {831, 850, 834, 834}},
            {{241, 210, 211, 240}, {864, 838, 837, 865}},
            {{210, 241, 242, 209}, {836, 866, 865, 837}},
            {{242, 243, 208, 209}, {836, 835, 860, 866}},
            {{211, 208, 243, 240}, {864, 860, 835, 838}},
            {{231, 22, 21, 177}, {530, 474, 475, 536}},
        },
        .prims08 = {
            {{0, 67, 36, 159}, {645, 638, 670}, {693, 686, 718}, {{15, 71}, {6, 78}, {4, 51}}, 0x20, 0},
            {{0, 33, 139, 137}, {637, 659, 658}, {685, 707, 706}, {{46, 103}, {53, 102}, {53, 107}}, 0x20, 0},
            {{0, 100, 101, 93}, {651, 652, 649}, {699, 700, 697}, {{27, 108}, {46, 103}, {44, 99}}, 0x20, 0},
            {{0, 159, 36, 41}, {780, 768, 770}, {802, 790, 792}, {{129, 75}, {131, 107}, {141, 88}}, 0x20, 4},
            {{0, 48, 137, 116}, {640, 658, 654}, {688, 706, 702}, {{47, 116}, {53, 107}, {57, 117}}, 0x20, 0},
            {{0, 150, 3, 144}, {662, 631, 660}, {710, 679, 708}, {{51, 35}, {36, 26}, {66, 19}}, 0x20, 0},
            {{0, 144, 3, 49}, {660, 631, 641}, {708, 679, 689}, {{66, 19}, {36, 26}, {58, 1}}, 0x20, 0},
            {{0, 136, 154, 150}, {657, 665, 662}, {705, 713, 710}, {{39, 57}, {38, 51}, {46, 47}}, 0x20, 0},
            {{0, 151, 155, 149}, {663, 666, 661}, {711, 714, 709}, {{97, 45}, {82, 53}, {90, 90}}, 0x20, 0},
            {{0, 64, 156, 159}, {642, 667, 670}, {690, 715, 718}, {{12, 6}, {19, 40}, {11, 53}}, 0x20, 0},
            {{0, 160, 41, 36}, {781, 770, 768}, {803, 792, 790}, {{139, 114}, {141, 88}, {131, 107}}, 0x20, 4},
            {{0, 150, 161, 136}, {662, 671, 657}, {710, 719, 705}, {{51, 35}, {60, 77}, {43, 54}}, 0x20, 0},
            {{0, 173, 162, 130}, {786, 782, 778}, {808, 804, 800}, {{135, 133}, {139, 114}, {144, 127}}, 0x20, 4},
            {{0, 172, 160, 40}, {785, 781, 769}, {807, 803, 791}, {{135, 133}, {139, 114}, {131, 118}}, 0x20, 4},
            {{0, 177, 41, 160}, {788, 770, 781}, {810, 792, 803}, {{145, 109}, {141, 88}, {139, 114}}, 0x20, 4},
            {{0, 48, 33, 137}, {640, 637, 658}, {688, 685, 706}, {{47, 116}, {46, 103}, {53, 107}}, 0x20, 0},
            {{0, 62, 160, 172}, {772, 781, 785}, {794, 803, 807}, {{144, 127}, {139, 114}, {135, 133}}, 0x20, 4},
            {{0, 20, 166, 169}, {633, 673, 676}, {681, 721, 724}, {{45, 120}, {46, 124}, {35, 121}}, 0x20, 0},
            {{0, 66, 4, 154}, {644, 632, 665}, {692, 680, 713}, {{29, 68}, {30, 45}, {36, 53}}, 0x20, 0},
            {{0, 169, 166, 170}, {676, 673, 677}, {724, 721, 725}, {{35, 121}, {46, 124}, {47, 128}}, 0x20, 0},
            {{0, 3, 156, 64}, {631, 667, 642}, {679, 715, 690}, {{34, 34}, {19, 40}, {12, 6}}, 0x20, 0},
            {{0, 33, 31, 139}, {637, 635, 659}, {685, 683, 707}, {{46, 103}, {50, 98}, {53, 102}}, 0x20, 0},
            {{0, 101, 99, 93}, {652, 650, 649}, {700, 698, 697}, {{46, 103}, {50, 98}, {44, 99}}, 0x20, 0},
            {{0, 32, 48, 20}, {636, 640, 633}, {684, 688, 681}, {{27, 108}, {47, 116}, {45, 120}}, 0x20, 0},
            {{0, 32, 33, 48}, {636, 637, 640}, {684, 685, 688}, {{27, 108}, {46, 103}, {47, 116}}, 0x20, 0},
            {{0, 65, 152, 66}, {643, 664, 644}, {691, 712, 692}, {{41, 85}, {12, 88}, {29, 68}}, 0x20, 0},
            {{0, 67, 152, 36}, {645, 664, 638}, {693, 712, 686}, {{15, 71}, {12, 88}, {6, 78}}, 0x20, 0},
            {{0, 135, 157, 158}, {815, 819, 820}, {825, 829, 830}, {{14, 47}, {16, 18}, {3, 29}}, 0x21, 0},
            {{0, 137, 139, 101}, {658, 659, 652}, {706, 707, 700}, {{53, 107}, {53, 102}, {46, 103}}, 0x20, 0},
            {{0, 109, 104, 158}, {776, 774, 779}, {798, 796, 801}, {{141, 88}, {131, 107}, {129, 75}}, 0x20, 4},
            {{0, 157, 72, 71}, {668, 647, 646}, {716, 695, 694}, {{19, 40}, {29, 40}, {34, 34}}, 0x20, 0},
            {{0, 158, 157, 132}, {669, 668, 656}, {717, 716, 704}, {{11, 53}, {19, 40}, {12, 6}}, 0x20, 0},
            {{0, 104, 109, 162}, {774, 776, 782}, {796, 798, 804}, {{131, 107}, {141, 88}, {139, 114}}, 0x20, 4},
            {{0, 64, 49, 3}, {642, 641, 631}, {690, 689, 679}, {{37, 1}, {58, 1}, {36, 26}}, 0x20, 0},
            {{0, 176, 130, 162}, {787, 778, 782}, {809, 800, 804}, {{145, 109}, {144, 127}, {139, 114}}, 0x20, 4},
            {{0, 137, 101, 116}, {658, 652, 654}, {706, 700, 702}, {{53, 107}, {46, 103}, {47, 116}}, 0x20, 0},
            {{0, 132, 157, 71}, {656, 668, 646}, {704, 716, 694}, {{12, 6}, {19, 40}, {34, 34}}, 0x20, 0},
            {{0, 149, 163, 151}, {661, 672, 663}, {709, 720, 711}, {{90, 90}, {99, 98}, {97, 45}}, 0x20, 0},
            {{0, 168, 167, 88}, {675, 674, 648}, {723, 722, 696}, {{70, 122}, {60, 124}, {62, 120}}, 0x20, 0},
            {{0, 134, 149, 155}, {814, 816, 818}, {824, 826, 828}, {{30, 46}, {42, 49}, {36, 31}}, 0x21, 0},
            {{0, 71, 117, 132}, {646, 655, 656}, {694, 703, 704}, {{97, 29}, {79, 1}, {101, 2}}, 0x20, 0},
            {{0, 139, 99, 101}, {659, 650, 652}, {707, 698, 700}, {{53, 102}, {50, 98}, {46, 103}}, 0x20, 0},
            {{0, 25, 33, 32}, {634, 637, 636}, {682, 685, 684}, {{44, 99}, {46, 103}, {27, 108}}, 0x20, 0},
            {{0, 88, 116, 100}, {648, 654, 651}, {696, 702, 699}, {{62, 120}, {57, 117}, {81, 108}}, 0x20, 0},
            {{0, 116, 101, 100}, {654, 652, 651}, {702, 700, 699}, {{47, 116}, {46, 103}, {27, 108}}, 0x20, 0},
            {{0, 133, 149, 134}, {813, 816, 814}, {823, 826, 824}, {{42, 61}, {42, 49}, {30, 46}}, 0x21, 0},
            {{0, 104, 153, 135}, {812, 817, 815}, {822, 827, 825}, {{5, 51}, {16, 65}, {14, 47}}, 0x21, 0},
            {{0, 152, 67, 66}, {664, 645, 644}, {712, 693, 692}, {{12, 88}, {15, 71}, {29, 68}}, 0x20, 0},
            {{0, 144, 71, 151}, {660, 646, 663}, {708, 694, 711}, {{66, 19}, {97, 29}, {82, 39}}, 0x20, 0},
            {{0, 151, 150, 144}, {663, 662, 660}, {711, 710, 708}, {{82, 39}, {51, 35}, {66, 19}}, 0x20, 0},
            {{0, 117, 71, 144}, {655, 646, 660}, {703, 694, 708}, {{79, 1}, {97, 29}, {66, 19}}, 0x20, 0},
            {{0, 144, 49, 117}, {660, 641, 655}, {708, 689, 703}, {{66, 19}, {58, 1}, {79, 1}}, 0x20, 0},
            {{0, 3, 4, 156}, {631, 632, 667}, {679, 680, 715}, {{34, 34}, {29, 40}, {19, 40}}, 0x20, 0},
            {{0, 171, 167, 168}, {678, 674, 675}, {726, 722, 723}, {{59, 128}, {60, 124}, {70, 122}}, 0x20, 0},
            {{0, 25, 31, 33}, {634, 635, 637}, {682, 683, 685}, {{44, 99}, {50, 98}, {46, 103}}, 0x20, 0},
            {{0, 88, 100, 168}, {648, 651, 675}, {696, 699, 723}, {{62, 120}, {81, 108}, {70, 122}}, 0x20, 0},
            {{0, 169, 32, 20}, {676, 636, 633}, {724, 684, 681}, {{35, 121}, {27, 108}, {45, 120}}, 0x20, 0},
            {{0, 159, 44, 64}, {670, 639, 642}, {718, 687, 690}, {{11, 53}, {0, 37}, {12, 6}}, 0x20, 0},
            {{0, 41, 44, 159}, {770, 771, 780}, {792, 793, 802}, {{141, 88}, {143, 66}, {129, 75}}, 0x20, 4},
            {{0, 132, 112, 158}, {656, 653, 669}, {704, 701, 717}, {{12, 6}, {0, 37}, {11, 53}}, 0x20, 0},
            {{0, 158, 112, 109}, {779, 777, 776}, {801, 799, 798}, {{129, 75}, {143, 66}, {141, 88}}, 0x20, 4},
            {{0, 29, 40, 164}, {767, 769, 783}, {789, 791, 805}, {{118, 132}, {131, 118}, {115, 107}}, 0x20, 4},
            {{0, 165, 108, 97}, {784, 775, 773}, {806, 797, 795}, {{115, 107}, {131, 118}, {118, 132}}, 0x20, 4},
            {{0, 173, 97, 108}, {786, 773, 775}, {808, 795, 797}, {{135, 133}, {118, 132}, {131, 118}}, 0x20, 4},
            {{0, 108, 162, 173}, {775, 782, 786}, {797, 804, 808}, {{131, 118}, {139, 114}, {135, 133}}, 0x20, 4},
            {{0, 40, 29, 172}, {769, 767, 785}, {791, 789, 807}, {{131, 118}, {118, 132}, {135, 133}}, 0x20, 4},
            {{0, 162, 109, 176}, {782, 776, 787}, {804, 798, 809}, {{139, 114}, {141, 88}, {145, 109}}, 0x20, 4},
            {{0, 160, 62, 177}, {781, 772, 788}, {803, 794, 810}, {{139, 114}, {144, 127}, {145, 109}}, 0x20, 4},
            {{0, 155, 72, 134}, {818, 811, 814}, {828, 821, 824}, {{36, 31}, {30, 20}, {30, 46}}, 0x21, 0},
            {{0, 158, 104, 135}, {820, 812, 815}, {830, 822, 825}, {{3, 29}, {5, 51}, {14, 47}}, 0x21, 0},
            {{0, 154, 136, 66}, {665, 657, 644}, {713, 705, 692}, {{36, 53}, {41, 70}, {29, 68}}, 0x20, 0},
            {{0, 159, 156, 67}, {670, 667, 645}, {718, 715, 693}, {{4, 51}, {17, 42}, {15, 71}}, 0x20, 0},
            {{0, 134, 135, 153}, {814, 815, 817}, {824, 825, 827}, {{30, 46}, {14, 47}, {16, 65}}, 0x21, 0},
            {{0, 66, 136, 65}, {644, 657, 643}, {692, 705, 691}, {{29, 68}, {41, 70}, {41, 85}}, 0x20, 0},
            {{0, 134, 153, 133}, {814, 817, 813}, {824, 827, 823}, {{30, 46}, {16, 65}, {42, 61}}, 0x21, 0},
        },
        .prims09 = {
            {{171, 170, 166, 167}, {674, 673, 677, 678}, {722, 721, 725, 726}, {{60, 124}, {46, 124}, {47, 128}, {59, 128}}, 0x20, 0, {0, 0}},
            {{166, 20, 88, 167}, {674, 648, 633, 673}, {722, 696, 681, 721}, {{60, 124}, {62, 120}, {45, 120}, {46, 124}}, 0x20, 0, {0, 0}},
            {{116, 88, 20, 48}, {640, 633, 648, 654}, {688, 681, 696, 702}, {{47, 116}, {45, 120}, {62, 120}, {57, 117}}, 0x20, 0, {0, 0}},
            {{4, 3, 150, 154}, {665, 662, 631, 632}, {713, 710, 679, 680}, {{38, 51}, {46, 47}, {34, 34}, {29, 40}}, 0x20, 0, {0, 0}},
            {{4, 66, 67, 156}, {667, 645, 644, 632}, {715, 693, 692, 680}, {{17, 42}, {15, 71}, {29, 68}, {30, 45}}, 0x20, 0, {0, 0}},
            {{72, 157, 135, 134}, {814, 815, 819, 811}, {824, 825, 829, 821}, {{30, 46}, {14, 47}, {16, 18}, {30, 20}}, 0x21, 0, {0, 0}},
            {{72, 155, 151, 71}, {646, 663, 666, 647}, {694, 711, 714, 695}, {{34, 34}, {46, 47}, {38, 51}, {29, 40}}, 0x20, 0, {0, 0}},
            {{163, 161, 150, 151}, {663, 662, 671, 672}, {711, 710, 719, 720}, {{82, 39}, {51, 35}, {60, 77}, {70, 77}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2756, 636}, 0},
    },
    /* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 867, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 40},
            .bbox = {
                {-1313, -5962, -1268, 0}, {1656, 1620, 2215, 0}, {-1763, -5962, 1493, 0},
                {-194, -5962, -1623, 0}, {481, -5962, 2624, 0}, {-1763, 1620, 1493, 0},
            },
        },
        .vertices = {
            {190, -1792, -954, 0}, {604, -5954, 880, 0}, {1042, 1223, -502, 0},
            {1078, 1153, 792, 0}, {1507, -1905, 387, 0}, {-504, -3790, 493, 0},
            {1220, -1913, -370, 0}, {1657, 158, 286, 0}, {892, 60, -1057, 0},
            {1001, -1865, 1460, 0}, {-349, -140, -1268, 0}, {-531, -1673, 679, 0},
            {-116, -5581, -489, 0}, {1263, -5520, -509, 0}, {1481, -5521, 282, 0},
            {-348, -3790, -691, 0}, {-309, -1720, -169, 0}, {750, -5962, -1148, 0},
            {-56, -5576, 401, 0}, {972, 36, 1649, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 20}, {
            {-770, -392, -4004, 0}, {-788, -625, 3971, 0}, {2376, 3013, -1433, 0},
            {1959, 3094, 1835, 0}, {4087, -111, 242, 0}, {-4040, -413, 535, 0},
            {3202, -121, -2552, 0}, {4042, 567, -341, 0}, {2064, 317, -3524, 0},
            {1713, -871, 3617, 0}, {-2889, 279, -2890, 0}, {-2815, 628, 2908, 0},
            {-3830, -820, -1198, 0}, {3703, 82, -1749, 0}, {3823, -289, 1442, 0},
            {-3449, -105, -2207, 0}, {-3734, 1582, -576, 0}, {285, -49, -4086, 0},
            {-2794, -744, 2901, 0}, {3007, 610, 2714, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(12, 3340), BAG2_COPY_OUT(17, 3345), BAG2_COPY_OUT(13, 3341),
            BAG2_COPY_OUT(14, 3342), BAG2_COPY_OUT(1, 3329), BAG2_COPY_OUT(18, 3346),
        },
        .copy_in = {
            BAG2_COPY_IN(2579, 20), BAG2_COPY_IN(2848, 21), BAG2_COPY_IN(2580, 22),
            BAG2_COPY_IN(2585, 23), BAG2_COPY_IN(2584, 24), BAG2_COPY_IN(2581, 25),
        },
        .prims06 = {
            {{0, 6, 4, 7}, {873, 871, 874}, {0, 0}},
            {{0, 14, 1, 9}, {881, 868, 876}, {0, 0}},
            {{0, 5, 15, 16}, {872, 882, 883}, {0, 0}},
            {{0, 15, 5, 12}, {882, 872, 879}, {0, 0}},
            {{0, 0, 6, 8}, {867, 873, 875}, {0, 0}},
            {{0, 11, 25, 9}, {878, 408, 876}, {0, 0}},
            {{0, 19, 9, 25}, {886, 876, 408}, {0, 0}},
            {{0, 16, 0, 10}, {883, 867, 877}, {0, 0}},
            {{0, 13, 14, 4}, {880, 881, 871}, {0, 0}},
            {{0, 19, 3, 7}, {886, 870, 874}, {0, 0}},
            {{0, 11, 18, 5}, {878, 885, 872}, {0, 0}},
            {{0, 12, 17, 15}, {879, 884, 882}, {0, 0}},
            {{0, 25, 11, 20}, {408, 878, 384}, {0, 0}},
            {{0, 22, 20, 16}, {413, 384, 883}, {0, 0}},
            {{0, 24, 21, 3}, {410, 432, 870}, {0, 0}},
            {{0, 10, 23, 22}, {877, 411, 413}, {0, 0}},
            {{0, 1, 18, 11}, {868, 885, 878}, {0, 0}},
            {{0, 7, 3, 2}, {874, 870, 869}, {0, 0}},
            {{0, 10, 22, 16}, {877, 413, 883}, {0, 0}},
            {{0, 2, 3, 21}, {869, 870, 432}, {0, 0}},
            {{0, 2, 8, 7}, {869, 875, 874}, {0, 0}},
            {{0, 9, 4, 14}, {876, 871, 881}, {0, 0}},
            {{0, 5, 16, 11}, {872, 883, 878}, {0, 0}},
            {{0, 8, 2, 23}, {875, 869, 411}, {0, 0}},
            {{0, 16, 20, 11}, {883, 384, 878}, {0, 0}},
            {{0, 11, 9, 1}, {878, 876, 868}, {0, 0}},
            {{0, 0, 16, 15}, {867, 883, 882}, {0, 0}},
            {{0, 17, 13, 6}, {884, 880, 873}, {0, 0}},
            {{0, 0, 15, 17}, {867, 882, 884}, {0, 0}},
            {{0, 18, 12, 5}, {885, 879, 872}, {0, 0}},
            {{0, 4, 6, 13}, {871, 873, 880}, {0, 0}},
            {{0, 6, 0, 17}, {873, 867, 884}, {0, 0}},
            {{0, 21, 23, 2}, {432, 411, 869}, {0, 0}},
            {{0, 23, 10, 8}, {411, 877, 875}, {0, 0}},
            {{0, 25, 24, 3}, {408, 410, 870}, {0, 0}},
            {{0, 19, 7, 4}, {886, 874, 871}, {0, 0}},
            {{0, 4, 9, 19}, {871, 876, 886}, {0, 0}},
            {{0, 3, 19, 25}, {870, 886, 408}, {0, 0}},
            {{0, 8, 10, 0}, {875, 877, 867}, {0, 0}},
            {{0, 7, 8, 6}, {874, 875, 873}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1536, 1408, -1726}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 31, .normal_base = 887, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 5, .copy_in_count = 6,
            .prim_count = {[6] = 19, [7] = 22},
            .bbox = {
                {-1089, -6407, -1904, 0}, {1451, 790, 1015, 0}, {-1559, -6407, 86, 0},
                {-224, -6407, -2270, 0}, {711, -6407, 1372, 0}, {-1559, 790, 86, 0},
            },
        },
        .vertices = {
            {-474, -5785, -186, 0}, {-42, -5781, -1507, 0}, {1045, -5780, -1210, 0},
            {-1090, -1558, -742, 0}, {-156, -6097, 822, 0}, {-674, -6097, -116, 0},
            {-754, -5474, -112, 0}, {-266, -5470, -1831, 0}, {-231, -6093, -1904, 0},
            {1226, -5468, -1383, 0}, {1451, -6093, 68, 0}, {1254, -6091, -1433, 0},
            {836, -834, -561, 0}, {-42, -5785, 513, 0}, {1224, -5782, -150, 0},
            {-166, -5474, 872, 0}, {1420, -5470, 49, 0}, {77, -604, -1359, 0}, {82, -1125, 1016, 0},
            {-1019, -1559, 385, 0}, {1005, -831, 223, 0}, {-488, -5162, -182, 0},
            {-55, -5162, 551, 0}, {-78, -5159, -1457, 0}, {1108, -5158, -164, 0},
            {944, -5157, -1176, 0}, {-380, -6407, -190, 0}, {-7, -6404, -1575, 0},
            {-35, -6408, 471, 0}, {953, -6403, -1257, 0}, {1117, -6405, -136, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 16}, {
            {-3506, -21, -2117, 0}, {3589, 560, -1892, 0}, {959, 531, -3947, 0},
            {1053, 61, 3958, 0}, {-3302, -204, 2415, 0}, {3986, 308, 893, 0}, {-4014, 700, 417, 0},
            {-1256, 1049, 3755, 0}, {-1678, 1436, -3449, 0}, {3328, 1260, 2028, 0},
            {3285, 1473, -1953, 0}, {-2905, -2866, 350, 0}, {-1171, -3199, -2274, 0},
            {-780, -3243, 2377, 0}, {2094, -2984, -1868, 0}, {2302, -3151, 1244, 0},
        } },
        .group1 = { {{191, 191, 191, 2}, 25}, {
            {-5276, -281, 659, 0}, {-2599, 69, -4647, 0}, {4120, 314, -3359, 0},
            {-1655, -304, 5052, 0}, {-5276, -290, 655, 0}, {-5284, -111, 650, 0},
            {-2518, 153, -4690, 0}, {-2639, -26, -4625, 0}, {4031, 531, -3439, 0},
            {4717, -399, 2437, 0}, {4074, -147, -3426, 0}, {-1505, -202, 5104, 0},
            {4810, 118, 2282, 0}, {-1409, -22, 5135, 0}, {4790, 422, 2286, 0}, {-5218, 910, 542, 0},
            {-1633, 1363, 4881, 0}, {-2182, 1867, -4484, 0}, {4327, 1638, 2636, 0},
            {4271, 1915, -2538, 0}, {-3777, -3726, 455, 0}, {-1522, -4159, -2957, 0},
            {-1014, -4216, 3090, 0}, {2722, -3879, -2429, 0}, {2993, -4096, 1617, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(26, 3610), BAG2_COPY_OUT(27, 3611), BAG2_COPY_OUT(29, 3613),
            BAG2_COPY_OUT(30, 3614), BAG2_COPY_OUT(28, 3612),
        },
        .copy_in = {
            BAG2_COPY_IN(3329, 31), BAG2_COPY_IN(3340, 32), BAG2_COPY_IN(3341, 33),
            BAG2_COPY_IN(3346, 34), BAG2_COPY_IN(3342, 35), BAG2_COPY_IN(3345, 36),
        },
        .prims06 = {
            {{0, 3, 17, 36}, {887, 889, 884}, {0, 0}},
            {{0, 31, 18, 19}, {868, 890, 891}, {0, 0}},
            {{0, 21, 23, 3}, {893, 895, 887}, {0, 0}},
            {{0, 17, 3, 23}, {889, 887, 895}, {0, 0}},
            {{0, 24, 18, 20}, {896, 890, 892}, {0, 0}},
            {{0, 20, 25, 24}, {892, 897, 896}, {0, 0}},
            {{0, 21, 3, 19}, {893, 887, 891}, {0, 0}},
            {{0, 24, 22, 18}, {896, 894, 890}, {0, 0}},
            {{0, 22, 19, 18}, {894, 891, 890}, {0, 0}},
            {{0, 20, 12, 25}, {892, 888, 897}, {0, 0}},
            {{0, 35, 20, 18}, {881, 892, 890}, {0, 0}},
            {{0, 12, 20, 35}, {888, 892, 881}, {0, 0}},
            {{0, 35, 33, 12}, {881, 880, 888}, {0, 0}},
            {{0, 33, 36, 17}, {880, 884, 889}, {0, 0}},
            {{0, 36, 32, 3}, {884, 879, 887}, {0, 0}},
            {{0, 19, 34, 31}, {891, 885, 868}, {0, 0}},
            {{0, 19, 22, 21}, {891, 894, 893}, {0, 0}},
            {{0, 18, 31, 35}, {890, 868, 881}, {0, 0}},
            {{0, 17, 12, 33}, {889, 888, 880}, {0, 0}},
        },
        .prims07 = {
            {{0, 5, 8, 1}, {904, 910, 907, 903}},
            {{26, 27, 8, 5}, {907, 910, 924, 923}},
            {{22, 15, 6, 21}, {918, 908, 916, 919}},
            {{14, 2, 11, 10}, {912, 913, 905, 915}},
            {{14, 16, 9, 2}, {905, 911, 917, 915}},
            {{0, 13, 4, 5}, {907, 906, 914, 903}},
            {{13, 14, 10, 4}, {906, 912, 915, 914}},
            {{25, 12, 17, 23}, {895, 889, 888, 897}},
            {{24, 25, 9, 16}, {917, 911, 922, 921}},
            {{0, 6, 15, 13}, {914, 916, 908, 903}},
            {{25, 23, 7, 9}, {911, 909, 920, 922}},
            {{22, 24, 16, 15}, {916, 917, 921, 919}},
            {{2, 9, 7, 1}, {904, 909, 911, 905}},
            {{13, 15, 16, 14}, {915, 917, 916, 914}},
            {{28, 26, 5, 4}, {906, 907, 923, 925}},
            {{21, 6, 7, 23}, {920, 909, 908, 918}},
            {{32, 34, 19, 3}, {887, 891, 885, 879}},
            {{2, 1, 8, 11}, {913, 910, 904, 905}},
            {{30, 10, 11, 29}, {926, 913, 912, 927}},
            {{0, 1, 7, 6}, {908, 909, 904, 903}},
            {{27, 29, 11, 8}, {910, 913, 926, 924}},
            {{28, 4, 10, 30}, {927, 912, 906, 925}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {768, -6311, 54}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 30, .normal_base = 928, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 39, [7] = 12},
            .bbox = {
                {-1196, -6660, -1784, 0}, {1274, 342, 2592, 0}, {-1217, -6660, -1752, 0},
                {1225, -6660, -1812, 0}, {-1110, -6660, 2616, 0}, {-1217, 342, -1752, 0},
            },
        },
        .vertices = {
            {-506, -4646, -1770, 0}, {299, -4646, -1784, 0}, {-456, -4758, 2438, 0},
            {-1196, -6045, -892, 0}, {-389, -4895, 2089, 0}, {-581, -6045, -907, 0},
            {-26, -6661, 1153, 0}, {-597, -6651, 1299, 0}, {-765, -238, 375, 0},
            {-392, -237, -1010, 0}, {-420, -237, 1036, 0}, {-992, -1399, 582, 0},
            {-545, -3090, 2273, 0}, {167, -3631, 1954, 0}, {-73, -3244, 2401, 0},
            {-420, -3404, 1876, 0}, {562, -3312, -1734, 0}, {-1096, -1362, 1850, 0},
            {-114, -4755, 2592, 0}, {824, -4646, 1483, 0}, {299, -4646, 1597, 0},
            {-31, -4896, 2246, 0}, {59, -2006, 1738, 0}, {245, -3222, 1630, 0},
            {907, -3131, 1541, 0}, {1275, -3472, 202, 0}, {-243, -3312, -1720, 0},
            {-611, -2585, 80, 0}, {568, -235, -692, 0}, {732, -235, 430, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 30}, {
            {-3919, 671, -983, 0}, {2791, -1800, -2398, 0}, {-2936, -1827, 2195, 0},
            {-2278, -2610, -2185, 0}, {-2211, -2811, -1997, 0}, {921, -3275, -2281, 0},
            {2540, -3205, 229, 0}, {-3072, -532, 2656, 0}, {-4039, 544, -411, 0},
            {-2186, 516, -3426, 0}, {-637, 1239, 3852, 0}, {-3970, -435, -909, 0},
            {-3403, -148, 2275, 0}, {3435, -2000, -990, 0}, {1282, 832, 3800, 0},
            {-2985, -1952, -2014, 0}, {2077, 504, -3494, 0}, {-2277, 1607, 3002, 0},
            {2203, -1396, 3158, 0}, {3323, -1258, 2037, 0}, {-2167, 77, 3475, 0},
            {2557, -3067, -910, 0}, {1910, 1447, 3322, 0}, {-3151, -2606, 241, 0},
            {3412, -109, 2263, 0}, {4077, -207, -336, 0}, {-3528, -240, -2067, 0},
            {-3419, -1867, -1266, 0}, {3032, 468, -2714, 0}, {3727, 738, 1531, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3610, 30), BAG2_COPY_IN(3611, 31), BAG2_COPY_IN(3613, 32),
            BAG2_COPY_IN(3614, 33), BAG2_COPY_IN(3612, 34),
        },
        .prims06 = {
            {{0, 8, 10, 17}, {936, 938, 945}, {0, 0}},
            {{0, 27, 11, 15}, {955, 939, 943}, {0, 0}},
            {{0, 22, 10, 29}, {950, 938, 957}, {0, 0}},
            {{0, 22, 17, 10}, {950, 945, 938}, {0, 0}},
            {{0, 14, 12, 17}, {942, 940, 945}, {0, 0}},
            {{0, 16, 28, 9}, {944, 956, 937}, {0, 0}},
            {{0, 18, 14, 13}, {946, 942, 941}, {0, 0}},
            {{0, 13, 24, 23}, {941, 952, 951}, {0, 0}},
            {{0, 17, 22, 14}, {945, 950, 942}, {0, 0}},
            {{0, 17, 11, 8}, {945, 939, 936}, {0, 0}},
            {{0, 25, 19, 24}, {953, 947, 952}, {0, 0}},
            {{0, 24, 22, 29}, {952, 950, 957}, {0, 0}},
            {{0, 25, 29, 28}, {953, 957, 956}, {0, 0}},
            {{0, 28, 16, 25}, {956, 944, 953}, {0, 0}},
            {{0, 23, 20, 0}, {951, 948, 928}, {0, 0}},
            {{0, 19, 25, 1}, {947, 953, 929}, {0, 0}},
            {{0, 7, 3, 0}, {935, 931, 928}, {0, 0}},
            {{0, 13, 21, 18}, {941, 949, 946}, {0, 0}},
            {{0, 8, 11, 27}, {936, 939, 955}, {0, 0}},
            {{0, 26, 9, 8}, {954, 937, 936}, {0, 0}},
            {{0, 23, 0, 26}, {951, 928, 954}, {0, 0}},
            {{0, 26, 27, 23}, {954, 955, 951}, {0, 0}},
            {{0, 25, 16, 1}, {953, 944, 929}, {0, 0}},
            {{0, 1, 5, 6}, {929, 933, 934}, {0, 0}},
            {{0, 0, 20, 7}, {928, 948, 935}, {0, 0}},
            {{0, 8, 27, 26}, {936, 955, 954}, {0, 0}},
            {{0, 29, 25, 24}, {957, 953, 952}, {0, 0}},
            {{0, 1, 6, 19}, {929, 934, 947}, {0, 0}},
            {{0, 9, 31, 30}, {937, 899, 898}, {0, 0}},
            {{0, 30, 8, 9}, {898, 936, 937}, {0, 0}},
            {{0, 32, 28, 29}, {901, 956, 957}, {0, 0}},
            {{0, 31, 9, 28}, {899, 937, 956}, {0, 0}},
            {{0, 33, 29, 10}, {902, 957, 938}, {0, 0}},
            {{0, 30, 34, 10}, {898, 900, 938}, {0, 0}},
            {{0, 29, 33, 32}, {957, 902, 901}, {0, 0}},
            {{0, 9, 26, 16}, {937, 954, 944}, {0, 0}},
            {{0, 28, 32, 31}, {956, 901, 899}, {0, 0}},
            {{0, 10, 34, 33}, {938, 900, 902}, {0, 0}},
            {{0, 10, 8, 30}, {938, 936, 898}, {0, 0}},
        },
        .prims07 = {
            {{20, 23, 24, 19}, {947, 952, 951, 948}},
            {{13, 14, 22, 24}, {952, 950, 942, 941}},
            {{12, 15, 11, 17}, {945, 939, 943, 940}},
            {{0, 1, 16, 26}, {954, 944, 929, 928}},
            {{20, 19, 6, 7}, {935, 934, 947, 948}},
            {{5, 1, 0, 3}, {931, 928, 929, 933}},
            {{2, 18, 21, 4}, {932, 949, 946, 930}},
            {{18, 2, 12, 14}, {942, 940, 930, 946}},
            {{4, 15, 12, 2}, {930, 940, 943, 932}},
            {{21, 13, 15, 4}, {932, 943, 941, 949}},
            {{13, 23, 27, 15}, {943, 955, 951, 941}},
            {{6, 5, 3, 7}, {935, 931, 933, 934}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {385, -6748, -549}, 0},
    },
    /* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 958, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 40},
            .bbox = {
                {-1313, -5962, -2215, 0}, {1656, 1620, 1268, 0}, {-1763, -5962, -1493, 0},
                {481, -5962, -2624, 0}, {-194, -5962, 1623, 0}, {-1763, 1620, -1493, 0},
            },
        },
        .vertices = {
            {190, -1792, 954, 0}, {604, -5954, -880, 0}, {1042, 1223, 502, 0},
            {1078, 1153, -792, 0}, {1507, -1905, -387, 0}, {-504, -3790, -493, 0},
            {1220, -1913, 370, 0}, {1657, 158, -286, 0}, {892, 60, 1057, 0},
            {1001, -1865, -1460, 0}, {-349, -140, 1268, 0}, {-531, -1673, -679, 0},
            {-116, -5581, 489, 0}, {1263, -5520, 509, 0}, {1481, -5521, -282, 0},
            {-348, -3790, 691, 0}, {-309, -1720, 169, 0}, {750, -5962, 1148, 0},
            {-56, -5576, -401, 0}, {972, 36, -1649, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 20}, {
            {-770, -392, 4004, 0}, {-788, -625, -3971, 0}, {2376, 3013, 1433, 0},
            {1959, 3094, -1835, 0}, {4087, -111, -242, 0}, {-4040, -413, -535, 0},
            {3202, -121, 2552, 0}, {4042, 567, 341, 0}, {2064, 317, 3524, 0},
            {1713, -871, -3617, 0}, {-2889, 279, 2890, 0}, {-2815, 628, -2908, 0},
            {-3830, -820, 1198, 0}, {3703, 82, 1749, 0}, {3823, -289, -1442, 0},
            {-3449, -105, 2207, 0}, {-3734, 1582, 576, 0}, {285, -49, 4086, 0},
            {-2794, -744, -2901, 0}, {3007, 610, -2714, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(12, 4108), BAG2_COPY_OUT(17, 4113), BAG2_COPY_OUT(13, 4109),
            BAG2_COPY_OUT(14, 4110), BAG2_COPY_OUT(1, 4097), BAG2_COPY_OUT(18, 4114),
        },
        .copy_in = {
            BAG2_COPY_IN(2323, 20), BAG2_COPY_IN(2853, 21), BAG2_COPY_IN(2324, 22),
            BAG2_COPY_IN(2329, 23), BAG2_COPY_IN(2328, 24), BAG2_COPY_IN(2325, 25),
        },
        .prims06 = {
            {{0, 6, 8, 7}, {964, 966, 965}, {0, 0}},
            {{0, 9, 1, 14}, {967, 959, 972}, {0, 0}},
            {{0, 16, 15, 5}, {974, 973, 963}, {0, 0}},
            {{0, 12, 5, 15}, {970, 963, 973}, {0, 0}},
            {{0, 0, 10, 8}, {958, 968, 966}, {0, 0}},
            {{0, 9, 25, 11}, {967, 358, 969}, {0, 0}},
            {{0, 25, 9, 19}, {358, 967, 977}, {0, 0}},
            {{0, 10, 0, 16}, {968, 958, 974}, {0, 0}},
            {{0, 4, 14, 13}, {962, 972, 971}, {0, 0}},
            {{0, 7, 3, 19}, {965, 961, 977}, {0, 0}},
            {{0, 5, 18, 11}, {963, 976, 969}, {0, 0}},
            {{0, 15, 17, 12}, {973, 975, 970}, {0, 0}},
            {{0, 20, 11, 25}, {334, 969, 358}, {0, 0}},
            {{0, 16, 20, 22}, {974, 334, 363}, {0, 0}},
            {{0, 3, 21, 24}, {961, 437, 360}, {0, 0}},
            {{0, 22, 23, 10}, {363, 361, 968}, {0, 0}},
            {{0, 11, 18, 1}, {969, 976, 959}, {0, 0}},
            {{0, 2, 3, 7}, {960, 961, 965}, {0, 0}},
            {{0, 16, 22, 10}, {974, 363, 968}, {0, 0}},
            {{0, 21, 3, 2}, {437, 961, 960}, {0, 0}},
            {{0, 7, 8, 2}, {965, 966, 960}, {0, 0}},
            {{0, 14, 4, 9}, {972, 962, 967}, {0, 0}},
            {{0, 11, 16, 5}, {969, 974, 963}, {0, 0}},
            {{0, 23, 2, 8}, {361, 960, 966}, {0, 0}},
            {{0, 11, 20, 16}, {969, 334, 974}, {0, 0}},
            {{0, 1, 9, 11}, {959, 967, 969}, {0, 0}},
            {{0, 15, 16, 0}, {973, 974, 958}, {0, 0}},
            {{0, 6, 13, 17}, {964, 971, 975}, {0, 0}},
            {{0, 17, 15, 0}, {975, 973, 958}, {0, 0}},
            {{0, 5, 12, 18}, {963, 970, 976}, {0, 0}},
            {{0, 13, 6, 4}, {971, 964, 962}, {0, 0}},
            {{0, 17, 0, 6}, {975, 958, 964}, {0, 0}},
            {{0, 2, 23, 21}, {960, 361, 437}, {0, 0}},
            {{0, 8, 10, 23}, {966, 968, 361}, {0, 0}},
            {{0, 25, 19, 3}, {358, 977, 961}, {0, 0}},
            {{0, 4, 7, 19}, {962, 965, 977}, {0, 0}},
            {{0, 19, 9, 4}, {977, 967, 962}, {0, 0}},
            {{0, 3, 24, 25}, {961, 360, 358}, {0, 0}},
            {{0, 8, 6, 0}, {966, 964, 958}, {0, 0}},
            {{0, 7, 4, 6}, {965, 962, 964}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1536, 1408, 1726}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 31, .normal_base = 978, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 5, .copy_in_count = 6,
            .prim_count = {[6] = 19, [7] = 22},
            .bbox = {
                {-1089, -6407, -1015, 0}, {1451, 790, 1904, 0}, {-1559, -6407, -86, 0},
                {711, -6407, -1372, 0}, {-224, -6407, 2270, 0}, {-1559, 790, -86, 0},
            },
        },
        .vertices = {
            {-474, -5785, 186, 0}, {-42, -5781, 1507, 0}, {1045, -5780, 1210, 0},
            {-1090, -1558, 742, 0}, {-156, -6097, -822, 0}, {-674, -6097, 116, 0},
            {-754, -5474, 112, 0}, {-266, -5470, 1831, 0}, {-231, -6093, 1904, 0},
            {1226, -5468, 1383, 0}, {1451, -6093, -68, 0}, {1254, -6091, 1433, 0},
            {836, -834, 561, 0}, {-42, -5785, -513, 0}, {1224, -5782, 150, 0},
            {-166, -5474, -872, 0}, {1420, -5470, -49, 0}, {77, -604, 1359, 0},
            {82, -1125, -1016, 0}, {-1019, -1559, -385, 0}, {1005, -831, -223, 0},
            {-488, -5162, 182, 0}, {-55, -5162, -551, 0}, {-78, -5159, 1457, 0},
            {1108, -5158, 164, 0}, {944, -5157, 1176, 0}, {-380, -6407, 190, 0},
            {-7, -6404, 1575, 0}, {-35, -6408, -471, 0}, {953, -6403, 1257, 0},
            {1117, -6405, 136, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 16}, {
            {-3506, -21, 2117, 0}, {3589, 560, 1892, 0}, {959, 531, 3947, 0}, {1053, 61, -3958, 0},
            {-3302, -204, -2415, 0}, {3986, 308, -893, 0}, {-4014, 700, -417, 0},
            {-1256, 1049, -3755, 0}, {-1678, 1436, 3449, 0}, {3328, 1260, -2028, 0},
            {3285, 1473, 1953, 0}, {-2905, -2866, -350, 0}, {-1171, -3199, 2274, 0},
            {-780, -3243, -2377, 0}, {2094, -2984, 1868, 0}, {2302, -3151, -1244, 0},
        } },
        .group1 = { {{191, 191, 191, 2}, 25}, {
            {-5276, -281, -659, 0}, {-2599, 69, 4647, 0}, {4120, 314, 3359, 0},
            {-1655, -304, -5052, 0}, {-5276, -290, -655, 0}, {-5284, -111, -650, 0},
            {-2518, 153, 4690, 0}, {-2639, -26, 4625, 0}, {4031, 531, 3439, 0},
            {4717, -399, -2437, 0}, {4074, -147, 3426, 0}, {-1505, -202, -5104, 0},
            {4810, 118, -2282, 0}, {-1409, -22, -5135, 0}, {4790, 422, -2286, 0},
            {-5218, 910, -542, 0}, {-1633, 1363, -4881, 0}, {-2182, 1867, 4484, 0},
            {4327, 1638, -2636, 0}, {4271, 1915, 2538, 0}, {-3777, -3726, -455, 0},
            {-1522, -4159, 2957, 0}, {-1014, -4216, -3090, 0}, {2722, -3879, 2429, 0},
            {2993, -4096, -1617, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(26, 4378), BAG2_COPY_OUT(27, 4379), BAG2_COPY_OUT(29, 4381),
            BAG2_COPY_OUT(30, 4382), BAG2_COPY_OUT(28, 4380),
        },
        .copy_in = {
            BAG2_COPY_IN(4097, 31), BAG2_COPY_IN(4108, 32), BAG2_COPY_IN(4109, 33),
            BAG2_COPY_IN(4114, 34), BAG2_COPY_IN(4110, 35), BAG2_COPY_IN(4113, 36),
        },
        .prims06 = {
            {{0, 36, 17, 3}, {975, 980, 978}, {0, 0}},
            {{0, 19, 18, 31}, {982, 981, 959}, {0, 0}},
            {{0, 3, 23, 21}, {978, 986, 984}, {0, 0}},
            {{0, 23, 3, 17}, {986, 978, 980}, {0, 0}},
            {{0, 20, 18, 24}, {983, 981, 987}, {0, 0}},
            {{0, 24, 25, 20}, {987, 988, 983}, {0, 0}},
            {{0, 19, 3, 21}, {982, 978, 984}, {0, 0}},
            {{0, 18, 22, 24}, {981, 985, 987}, {0, 0}},
            {{0, 18, 19, 22}, {981, 982, 985}, {0, 0}},
            {{0, 25, 12, 20}, {988, 979, 983}, {0, 0}},
            {{0, 35, 31, 18}, {972, 959, 981}, {0, 0}},
            {{0, 35, 20, 12}, {972, 983, 979}, {0, 0}},
            {{0, 12, 33, 35}, {979, 971, 972}, {0, 0}},
            {{0, 33, 12, 17}, {971, 979, 980}, {0, 0}},
            {{0, 3, 32, 36}, {978, 970, 975}, {0, 0}},
            {{0, 31, 34, 19}, {959, 976, 982}, {0, 0}},
            {{0, 21, 22, 19}, {984, 985, 982}, {0, 0}},
            {{0, 18, 20, 35}, {981, 983, 972}, {0, 0}},
            {{0, 17, 36, 33}, {980, 975, 971}, {0, 0}},
        },
        .prims07 = {
            {{0, 1, 8, 5}, {998, 1001, 995, 994}},
            {{26, 5, 8, 27}, {1015, 1001, 998, 1014}},
            {{22, 21, 6, 15}, {1007, 999, 1009, 1010}},
            {{14, 10, 11, 2}, {996, 1004, 1003, 1006}},
            {{14, 2, 9, 16}, {1008, 1002, 996, 1006}},
            {{0, 5, 4, 13}, {1005, 997, 998, 994}},
            {{13, 4, 10, 14}, {1006, 1003, 997, 1005}},
            {{25, 23, 17, 12}, {979, 980, 986, 988}},
            {{24, 16, 9, 25}, {1013, 1002, 1008, 1012}},
            {{0, 13, 15, 6}, {999, 1007, 1005, 994}},
            {{25, 9, 7, 23}, {1011, 1000, 1002, 1013}},
            {{22, 15, 16, 24}, {1012, 1008, 1007, 1010}},
            {{2, 1, 7, 9}, {1002, 1000, 995, 996}},
            {{13, 14, 16, 15}, {1007, 1008, 1006, 1005}},
            {{28, 4, 5, 26}, {1014, 998, 997, 1016}},
            {{21, 23, 7, 6}, {999, 1000, 1011, 1009}},
            {{32, 3, 19, 34}, {976, 982, 978, 970}},
            {{2, 11, 8, 1}, {995, 1001, 1004, 996}},
            {{30, 29, 11, 10}, {1003, 1004, 1017, 1018}},
            {{0, 6, 7, 1}, {995, 1000, 999, 994}},
            {{27, 8, 11, 29}, {1017, 1004, 1001, 1015}},
            {{28, 30, 10, 4}, {997, 1003, 1018, 1016}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {768, -6311, -54}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 30, .normal_base = 1019, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 39, [7] = 12},
            .bbox = {
                {-1196, -6660, -2592, 0}, {1274, 342, 1784, 0}, {-1217, -6660, 1752, 0},
                {-1110, -6660, -2616, 0}, {1225, -6660, 1812, 0}, {-1217, 342, 1752, 0},
            },
        },
        .vertices = {
            {-506, -4646, 1770, 0}, {299, -4646, 1784, 0}, {-456, -4758, -2438, 0},
            {-1196, -6045, 892, 0}, {-389, -4895, -2089, 0}, {-581, -6045, 907, 0},
            {-26, -6661, -1153, 0}, {-597, -6651, -1299, 0}, {-765, -238, -375, 0},
            {-392, -237, 1010, 0}, {-420, -237, -1036, 0}, {-992, -1399, -582, 0},
            {-545, -3090, -2273, 0}, {167, -3631, -1954, 0}, {-73, -3244, -2401, 0},
            {-420, -3404, -1876, 0}, {562, -3312, 1734, 0}, {-1096, -1362, -1850, 0},
            {-114, -4755, -2592, 0}, {824, -4646, -1483, 0}, {299, -4646, -1597, 0},
            {-31, -4896, -2246, 0}, {59, -2006, -1738, 0}, {245, -3222, -1630, 0},
            {907, -3131, -1541, 0}, {1275, -3472, -202, 0}, {-243, -3312, 1720, 0},
            {-611, -2585, -80, 0}, {568, -235, 692, 0}, {732, -235, -430, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 30}, {
            {-3919, 671, 983, 0}, {2791, -1800, 2398, 0}, {-2936, -1827, -2195, 0},
            {-2278, -2610, 2185, 0}, {-2211, -2811, 1997, 0}, {921, -3275, 2281, 0},
            {2540, -3205, -229, 0}, {-3072, -532, -2656, 0}, {-4039, 544, 411, 0},
            {-2186, 516, 3426, 0}, {-637, 1239, -3852, 0}, {-3970, -435, 909, 0},
            {-3403, -148, -2275, 0}, {3435, -2000, 990, 0}, {1282, 832, -3800, 0},
            {-2985, -1952, 2014, 0}, {2077, 504, 3494, 0}, {-2277, 1607, -3002, 0},
            {2203, -1396, -3158, 0}, {3323, -1258, -2037, 0}, {-2167, 77, -3475, 0},
            {2557, -3067, 910, 0}, {1910, 1447, -3322, 0}, {-3151, -2606, -241, 0},
            {3412, -109, -2263, 0}, {4077, -207, 336, 0}, {-3528, -240, 2067, 0},
            {-3419, -1867, 1266, 0}, {3032, 468, 2714, 0}, {3727, 738, -1531, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4378, 30), BAG2_COPY_IN(4379, 31), BAG2_COPY_IN(4381, 32),
            BAG2_COPY_IN(4382, 33), BAG2_COPY_IN(4380, 34),
        },
        .prims06 = {
            {{0, 17, 10, 8}, {1036, 1029, 1027}, {0, 0}},
            {{0, 15, 11, 27}, {1034, 1030, 1046}, {0, 0}},
            {{0, 29, 10, 22}, {1048, 1029, 1041}, {0, 0}},
            {{0, 10, 17, 22}, {1029, 1036, 1041}, {0, 0}},
            {{0, 17, 12, 14}, {1036, 1031, 1033}, {0, 0}},
            {{0, 9, 28, 16}, {1028, 1047, 1035}, {0, 0}},
            {{0, 13, 14, 18}, {1032, 1033, 1037}, {0, 0}},
            {{0, 23, 24, 13}, {1042, 1043, 1032}, {0, 0}},
            {{0, 14, 22, 17}, {1033, 1041, 1036}, {0, 0}},
            {{0, 8, 11, 17}, {1027, 1030, 1036}, {0, 0}},
            {{0, 24, 19, 25}, {1043, 1038, 1044}, {0, 0}},
            {{0, 29, 22, 24}, {1048, 1041, 1043}, {0, 0}},
            {{0, 28, 29, 25}, {1047, 1048, 1044}, {0, 0}},
            {{0, 25, 16, 28}, {1044, 1035, 1047}, {0, 0}},
            {{0, 0, 20, 23}, {1019, 1039, 1042}, {0, 0}},
            {{0, 1, 25, 19}, {1020, 1044, 1038}, {0, 0}},
            {{0, 0, 3, 7}, {1019, 1022, 1026}, {0, 0}},
            {{0, 18, 21, 13}, {1037, 1040, 1032}, {0, 0}},
            {{0, 27, 11, 8}, {1046, 1030, 1027}, {0, 0}},
            {{0, 8, 9, 26}, {1027, 1028, 1045}, {0, 0}},
            {{0, 26, 0, 23}, {1045, 1019, 1042}, {0, 0}},
            {{0, 23, 27, 26}, {1042, 1046, 1045}, {0, 0}},
            {{0, 1, 16, 25}, {1020, 1035, 1044}, {0, 0}},
            {{0, 6, 5, 1}, {1025, 1024, 1020}, {0, 0}},
            {{0, 7, 20, 0}, {1026, 1039, 1019}, {0, 0}},
            {{0, 26, 27, 8}, {1045, 1046, 1027}, {0, 0}},
            {{0, 24, 25, 29}, {1043, 1044, 1048}, {0, 0}},
            {{0, 19, 6, 1}, {1038, 1025, 1020}, {0, 0}},
            {{0, 30, 31, 9}, {989, 990, 1028}, {0, 0}},
            {{0, 9, 8, 30}, {1028, 1027, 989}, {0, 0}},
            {{0, 29, 28, 32}, {1048, 1047, 992}, {0, 0}},
            {{0, 28, 9, 31}, {1047, 1028, 990}, {0, 0}},
            {{0, 10, 29, 33}, {1029, 1048, 993}, {0, 0}},
            {{0, 10, 34, 30}, {1029, 991, 989}, {0, 0}},
            {{0, 32, 33, 29}, {992, 993, 1048}, {0, 0}},
            {{0, 16, 26, 9}, {1035, 1045, 1028}, {0, 0}},
            {{0, 31, 32, 28}, {990, 992, 1047}, {0, 0}},
            {{0, 33, 34, 10}, {993, 991, 1029}, {0, 0}},
            {{0, 30, 8, 10}, {989, 1027, 1029}, {0, 0}},
        },
        .prims07 = {
            {{20, 19, 24, 23}, {1042, 1043, 1038, 1039}},
            {{13, 24, 22, 14}, {1033, 1041, 1043, 1032}},
            {{12, 17, 11, 15}, {1034, 1030, 1036, 1031}},
            {{0, 26, 16, 1}, {1020, 1035, 1045, 1019}},
            {{20, 7, 6, 19}, {1038, 1025, 1026, 1039}},
            {{5, 3, 0, 1}, {1020, 1019, 1022, 1024}},
            {{2, 4, 21, 18}, {1037, 1040, 1023, 1021}},
            {{18, 14, 12, 2}, {1021, 1031, 1033, 1037}},
            {{4, 2, 12, 15}, {1034, 1031, 1021, 1023}},
            {{21, 4, 15, 13}, {1032, 1034, 1023, 1040}},
            {{13, 15, 27, 23}, {1042, 1046, 1034, 1032}},
            {{6, 7, 3, 5}, {1024, 1022, 1026, 1025}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {385, -6748, 549}, 0},
    },
    /* node 19: type 1, parent -1, next sibling -1, first child 20, next root 23 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 1049, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 39, [7] = 21},
            .bbox = {
                {-1862, -3846, -1485, 0}, {1070, 286, 1682, 0}, {-2066, -3846, -1249, 0},
                {898, -3846, -1615, 0}, {-1695, -3846, 1756, 0}, {-2066, 286, -1249, 0},
            },
        },
        .vertices = {
            {-969, -2583, 1205, 0}, {472, -194, -590, 0}, {609, -195, 344, 0},
            {1071, -2815, -217, 0}, {783, -2632, -1336, 0}, {192, -2410, -1486, 0},
            {152, -3514, -217, 0}, {97, -2927, -1366, 0}, {-152, -2343, -1486, 0},
            {5, -3847, 924, 0}, {-1156, -3583, -201, 0}, {-845, -2997, -1233, 0},
            {-570, -2445, -1368, 0}, {-1105, -3823, 826, 0}, {-401, -1356, -1302, 0},
            {-62, -2626, 1092, 0}, {855, -2632, 961, 0}, {-1294, -1547, 496, 0},
            {-1107, -2159, 1682, 0}, {-1618, -1258, 1465, 0}, {-636, -198, 298, 0},
            {-1676, -2395, 861, 0}, {-1545, -3668, 1179, 0}, {-1777, -3560, 1091, 0},
            {-1735, -3239, 764, 0}, {-281, -931, 1582, 0}, {-1244, -3334, 985, 0},
            {-436, -2176, 1312, 0}, {-326, -195, -854, 0}, {-146, -1858, -67, 0},
            {-1862, -2598, -56, 0}, {-1313, -2304, -1139, 0}, {-931, -1898, -1261, 0},
            {-1655, -3050, 718, 0}, {-1272, -2783, 799, 0}, {-1610, -2169, -81, 0},
            {-350, -198, 848, 0}, {-293, -3113, 1013, 0}, {-908, -3196, 915, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 39}, {
            {3318, -2306, 673, 0}, {2514, 658, -3166, 0}, {3784, 871, 1304, 0},
            {3695, -1745, -279, 0}, {2294, -182, -3388, 0}, {-2986, 207, -2796, 0},
            {1231, -3680, -1312, 0}, {528, -2486, -3212, 0}, {-1565, 2428, -2904, 0},
            {1677, -3067, 2135, 0}, {-1759, -3361, -1544, 0}, {-1378, -1868, -3375, 0},
            {473, 2668, -3072, 0}, {-1814, -2679, 2512, 0}, {-2184, 439, -3437, 0},
            {-3204, -733, 2444, 0}, {2396, -736, 3240, 0}, {-2500, -820, -3139, 0},
            {903, -1216, 3806, 0}, {-3327, 1771, 1604, 0}, {-3959, 777, -707, 0},
            {-1879, -329, -3625, 0}, {1065, -3466, 1906, 0}, {-3648, -1856, 161, 0},
            {-968, -1306, -3760, 0}, {1072, 1028, 3817, 0}, {2638, -2178, -2252, 0},
            {843, -3792, 1299, 0}, {-2657, 569, -3065, 0}, {-3434, -1880, -1204, 0},
            {-4070, 75, -453, 0}, {-2977, 77, -2812, 0}, {1212, 3905, -237, 0},
            {-3150, -104, 2616, 0}, {181, 2669, 3101, 0}, {-1853, 3438, 1235, 0},
            {-1036, 1772, 3545, 0}, {-1088, 2089, 3351, 0}, {1051, 2203, 3290, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3610, 39), BAG2_COPY_IN(3611, 40), BAG2_COPY_IN(3614, 41),
            BAG2_COPY_IN(3612, 42), BAG2_COPY_IN(3613, 43),
        },
        .prims06 = {
            {{0, 27, 25, 16}, {1076, 1074, 1065}, {0, 0}},
            {{0, 18, 27, 0}, {1067, 1076, 1049}, {0, 0}},
            {{0, 27, 29, 17}, {1076, 1078, 1066}, {0, 0}},
            {{0, 3, 6, 9}, {1052, 1055, 1058}, {0, 0}},
            {{0, 1, 28, 14}, {1050, 1077, 1063}, {0, 0}},
            {{0, 21, 0, 27}, {1070, 1049, 1076}, {0, 0}},
            {{0, 29, 20, 17}, {1078, 1069, 1066}, {0, 0}},
            {{0, 14, 5, 4}, {1063, 1054, 1053}, {0, 0}},
            {{0, 27, 18, 25}, {1076, 1067, 1074}, {0, 0}},
            {{0, 20, 36, 19}, {1069, 1085, 1068}, {0, 0}},
            {{0, 29, 5, 14}, {1078, 1054, 1063}, {0, 0}},
            {{0, 9, 16, 3}, {1058, 1065, 1052}, {0, 0}},
            {{0, 19, 17, 20}, {1068, 1066, 1069}, {0, 0}},
            {{0, 16, 15, 27}, {1065, 1064, 1076}, {0, 0}},
            {{0, 38, 34, 32}, {1087, 1083, 1081}, {0, 0}},
            {{0, 34, 35, 32}, {1083, 1084, 1081}, {0, 0}},
            {{0, 19, 36, 25}, {1068, 1085, 1074}, {0, 0}},
            {{0, 25, 2, 16}, {1074, 1051, 1065}, {0, 0}},
            {{0, 17, 21, 27}, {1066, 1070, 1076}, {0, 0}},
            {{0, 5, 29, 15}, {1054, 1078, 1064}, {0, 0}},
            {{0, 25, 36, 2}, {1074, 1085, 1051}, {0, 0}},
            {{0, 14, 28, 20}, {1063, 1077, 1069}, {0, 0}},
            {{0, 27, 15, 29}, {1076, 1064, 1078}, {0, 0}},
            {{0, 20, 29, 14}, {1069, 1078, 1063}, {0, 0}},
            {{0, 17, 19, 21}, {1066, 1068, 1070}, {0, 0}},
            {{0, 32, 12, 38}, {1081, 1061, 1087}, {0, 0}},
            {{0, 25, 18, 19}, {1074, 1067, 1068}, {0, 0}},
            {{0, 3, 16, 2}, {1052, 1065, 1051}, {0, 0}},
            {{0, 4, 1, 14}, {1053, 1050, 1063}, {0, 0}},
            {{0, 40, 28, 1}, {899, 1077, 1050}, {0, 0}},
            {{0, 39, 20, 28}, {898, 1069, 1077}, {0, 0}},
            {{0, 41, 2, 36}, {902, 1051, 1085}, {0, 0}},
            {{0, 39, 42, 36}, {898, 900, 1085}, {0, 0}},
            {{0, 43, 1, 2}, {901, 1050, 1051}, {0, 0}},
            {{0, 36, 20, 39}, {1085, 1069, 898}, {0, 0}},
            {{0, 36, 42, 41}, {1085, 900, 902}, {0, 0}},
            {{0, 1, 43, 40}, {1050, 901, 899}, {0, 0}},
            {{0, 28, 40, 39}, {1077, 899, 898}, {0, 0}},
            {{0, 2, 41, 43}, {1051, 902, 901}, {0, 0}},
        },
        .prims07 = {
            {{8, 5, 15, 37}, {1086, 1064, 1054, 1057}},
            {{26, 0, 21, 24}, {1073, 1070, 1049, 1075}},
            {{26, 22, 18, 0}, {1049, 1067, 1071, 1075}},
            {{22, 23, 19, 18}, {1067, 1068, 1072, 1071}},
            {{23, 22, 26, 24}, {1073, 1075, 1071, 1072}},
            {{1, 4, 3, 2}, {1051, 1052, 1053, 1050}},
            {{5, 8, 7, 4}, {1053, 1056, 1057, 1054}},
            {{4, 7, 6, 3}, {1052, 1055, 1056, 1053}},
            {{11, 31, 30, 10}, {1059, 1079, 1080, 1060}},
            {{32, 31, 11, 12}, {1061, 1060, 1080, 1081}},
            {{34, 38, 13, 33}, {1082, 1062, 1087, 1083}},
            {{33, 13, 10, 30}, {1079, 1059, 1062, 1082}},
            {{24, 21, 19, 23}, {1072, 1068, 1070, 1073}},
            {{37, 15, 16, 9}, {1058, 1065, 1064, 1086}},
            {{30, 35, 34, 33}, {1082, 1083, 1084, 1079}},
            {{12, 8, 37, 38}, {1087, 1086, 1057, 1061}},
            {{31, 32, 35, 30}, {1079, 1084, 1081, 1080}},
            {{38, 37, 9, 13}, {1062, 1058, 1086, 1087}},
            {{13, 9, 6, 10}, {1059, 1055, 1058, 1062}},
            {{11, 10, 6, 7}, {1056, 1055, 1059, 1060}},
            {{12, 11, 7, 8}, {1057, 1056, 1060, 1061}},
        },
        .transform = {{0, 0, 0}, 0, {4923, 4923, 4923}, 0, {4374, 26350, -657}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 39, .normal_base = 1088, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 39, [7] = 21},
            .bbox = {
                {-1862, -3846, -1682, 0}, {1070, 286, 1485, 0}, {-2066, -3846, 1249, 0},
                {-1695, -3846, -1756, 0}, {898, -3846, 1615, 0}, {-2066, 286, 1249, 0},
            },
        },
        .vertices = {
            {-969, -2583, -1205, 0}, {472, -194, 590, 0}, {609, -195, -344, 0},
            {1071, -2815, 217, 0}, {783, -2632, 1336, 0}, {192, -2410, 1486, 0},
            {152, -3514, 217, 0}, {97, -2927, 1366, 0}, {-152, -2343, 1486, 0}, {5, -3847, -924, 0},
            {-1156, -3583, 201, 0}, {-845, -2997, 1233, 0}, {-570, -2445, 1368, 0},
            {-1105, -3823, -826, 0}, {-401, -1356, 1302, 0}, {-62, -2626, -1092, 0},
            {855, -2632, -961, 0}, {-1294, -1547, -496, 0}, {-1107, -2159, -1682, 0},
            {-1618, -1258, -1465, 0}, {-636, -198, -298, 0}, {-1676, -2395, -861, 0},
            {-1545, -3668, -1179, 0}, {-1777, -3560, -1091, 0}, {-1735, -3239, -764, 0},
            {-281, -931, -1582, 0}, {-1244, -3334, -985, 0}, {-436, -2176, -1312, 0},
            {-326, -195, 854, 0}, {-146, -1858, 67, 0}, {-1862, -2598, 56, 0},
            {-1313, -2304, 1139, 0}, {-931, -1898, 1261, 0}, {-1655, -3050, -718, 0},
            {-1272, -2783, -799, 0}, {-1610, -2169, 81, 0}, {-350, -198, -848, 0},
            {-293, -3113, -1013, 0}, {-908, -3196, -915, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 39}, {
            {3318, -2306, -673, 0}, {2514, 658, 3166, 0}, {3784, 871, -1304, 0},
            {3695, -1745, 279, 0}, {2294, -182, 3388, 0}, {-2986, 207, 2796, 0},
            {1231, -3680, 1312, 0}, {528, -2486, 3212, 0}, {-1565, 2428, 2904, 0},
            {1677, -3067, -2135, 0}, {-1759, -3361, 1544, 0}, {-1378, -1868, 3375, 0},
            {473, 2668, 3072, 0}, {-1814, -2679, -2512, 0}, {-2184, 439, 3437, 0},
            {-3204, -733, -2444, 0}, {2396, -736, -3240, 0}, {-2500, -820, 3139, 0},
            {903, -1216, -3806, 0}, {-3327, 1771, -1604, 0}, {-3959, 777, 707, 0},
            {-1879, -329, 3625, 0}, {1065, -3466, -1906, 0}, {-3648, -1856, -161, 0},
            {-968, -1306, 3760, 0}, {1072, 1028, -3817, 0}, {2638, -2178, 2252, 0},
            {843, -3792, -1299, 0}, {-2657, 569, 3065, 0}, {-3434, -1880, 1204, 0},
            {-4070, 75, 453, 0}, {-2977, 77, 2812, 0}, {1212, 3905, 237, 0},
            {-3150, -104, -2616, 0}, {181, 2669, -3101, 0}, {-1853, 3438, -1235, 0},
            {-1036, 1772, -3545, 0}, {-1088, 2089, -3351, 0}, {1051, 2203, -3290, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4378, 39), BAG2_COPY_IN(4379, 40), BAG2_COPY_IN(4382, 41),
            BAG2_COPY_IN(4380, 42), BAG2_COPY_IN(4381, 43),
        },
        .prims06 = {
            {{0, 16, 25, 27}, {1104, 1113, 1115}, {0, 0}},
            {{0, 0, 27, 18}, {1088, 1115, 1106}, {0, 0}},
            {{0, 17, 29, 27}, {1105, 1117, 1115}, {0, 0}},
            {{0, 9, 6, 3}, {1097, 1094, 1091}, {0, 0}},
            {{0, 14, 28, 1}, {1102, 1116, 1089}, {0, 0}},
            {{0, 27, 24, 21}, {1115, 1112, 1109}, {0, 0}},
            {{0, 17, 20, 29}, {1105, 1108, 1117}, {0, 0}},
            {{0, 4, 5, 14}, {1092, 1093, 1102}, {0, 0}},
            {{0, 25, 18, 27}, {1113, 1106, 1115}, {0, 0}},
            {{0, 19, 36, 20}, {1107, 1124, 1108}, {0, 0}},
            {{0, 14, 5, 29}, {1102, 1093, 1117}, {0, 0}},
            {{0, 3, 16, 9}, {1091, 1104, 1097}, {0, 0}},
            {{0, 20, 17, 19}, {1108, 1105, 1107}, {0, 0}},
            {{0, 27, 15, 16}, {1115, 1103, 1104}, {0, 0}},
            {{0, 32, 34, 38}, {1120, 1122, 1126}, {0, 0}},
            {{0, 32, 35, 34}, {1120, 1123, 1122}, {0, 0}},
            {{0, 25, 36, 19}, {1113, 1124, 1107}, {0, 0}},
            {{0, 16, 2, 25}, {1104, 1090, 1113}, {0, 0}},
            {{0, 27, 21, 17}, {1115, 1109, 1105}, {0, 0}},
            {{0, 15, 29, 5}, {1103, 1117, 1093}, {0, 0}},
            {{0, 2, 36, 25}, {1090, 1124, 1113}, {0, 0}},
            {{0, 20, 28, 14}, {1108, 1116, 1102}, {0, 0}},
            {{0, 29, 15, 27}, {1117, 1103, 1115}, {0, 0}},
            {{0, 14, 29, 20}, {1102, 1117, 1108}, {0, 0}},
            {{0, 21, 19, 17}, {1109, 1107, 1105}, {0, 0}},
            {{0, 38, 12, 32}, {1126, 1100, 1120}, {0, 0}},
            {{0, 19, 18, 25}, {1107, 1106, 1113}, {0, 0}},
            {{0, 2, 16, 3}, {1090, 1104, 1091}, {0, 0}},
            {{0, 14, 1, 4}, {1102, 1089, 1092}, {0, 0}},
            {{0, 1, 28, 40}, {1089, 1116, 990}, {0, 0}},
            {{0, 28, 20, 39}, {1116, 1108, 989}, {0, 0}},
            {{0, 36, 2, 41}, {1124, 1090, 993}, {0, 0}},
            {{0, 36, 42, 39}, {1124, 991, 989}, {0, 0}},
            {{0, 2, 1, 43}, {1090, 1089, 992}, {0, 0}},
            {{0, 39, 20, 36}, {989, 1108, 1124}, {0, 0}},
            {{0, 41, 42, 36}, {993, 991, 1124}, {0, 0}},
            {{0, 40, 43, 1}, {990, 992, 1089}, {0, 0}},
            {{0, 39, 40, 28}, {989, 990, 1116}, {0, 0}},
            {{0, 43, 41, 2}, {992, 993, 1090}, {0, 0}},
        },
        .prims07 = {
            {{8, 37, 15, 5}, {1093, 1103, 1125, 1096}},
            {{0, 26, 24, 27}, {1115, 1112, 1114, 1088}},
            {{26, 0, 18, 22}, {1110, 1106, 1088, 1114}},
            {{22, 18, 19, 23}, {1111, 1107, 1106, 1110}},
            {{23, 24, 26, 22}, {1110, 1114, 1112, 1111}},
            {{1, 2, 3, 4}, {1092, 1091, 1090, 1089}},
            {{5, 4, 7, 8}, {1096, 1095, 1092, 1093}},
            {{4, 3, 6, 7}, {1095, 1094, 1091, 1092}},
            {{11, 10, 30, 31}, {1119, 1118, 1098, 1099}},
            {{32, 12, 11, 31}, {1119, 1099, 1100, 1120}},
            {{34, 33, 13, 38}, {1126, 1101, 1121, 1122}},
            {{33, 30, 10, 13}, {1101, 1098, 1118, 1121}},
            {{24, 23, 19, 21}, {1109, 1107, 1111, 1112}},
            {{37, 9, 16, 15}, {1103, 1104, 1097, 1125}},
            {{30, 33, 34, 35}, {1123, 1122, 1121, 1118}},
            {{12, 38, 37, 8}, {1096, 1125, 1126, 1100}},
            {{31, 30, 35, 32}, {1120, 1123, 1118, 1119}},
            {{38, 13, 9, 37}, {1125, 1097, 1101, 1126}},
            {{13, 10, 6, 9}, {1097, 1094, 1098, 1101}},
            {{11, 7, 6, 10}, {1098, 1094, 1095, 1099}},
            {{12, 8, 7, 11}, {1099, 1095, 1096, 1100}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7278, 0, 0}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 43, .normal_base = 1127, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 41, [7] = 24},
            .bbox = {
                {-1811, -5454, -1443, 0}, {1309, 286, 1756, 0}, {-1815, -5454, 1691, 0},
                {-1737, -5454, -1495, 0}, {1294, -5454, 1767, 0}, {-1815, 286, 1691, 0},
            },
        },
        .vertices = {
            {-1412, -3368, 1701, 0}, {472, -194, -590, 0}, {609, -195, 344, 0},
            {858, -2343, -1354, 0}, {354, -2131, -1444, 0}, {289, -3312, -1366, 0},
            {-123, -2830, -1432, 0}, {426, -2633, 775, 0}, {-103, -3485, 763, 0},
            {-734, -3386, -954, 0}, {-397, -2723, -1228, 0}, {-1474, -2848, 731, 0},
            {-997, -2595, 904, 0}, {-400, -1395, -1240, 0}, {354, -2606, 1293, 0},
            {987, -2612, 1296, 0}, {-903, -1578, 447, 0}, {-636, -198, 298, 0},
            {-1085, -1923, 665, 0}, {-1149, -964, 1199, 0}, {501, -3506, 872, 0},
            {527, -4078, 1459, 0}, {1067, -4186, 1547, 0}, {-331, -1839, 895, 0},
            {-326, -195, -854, 0}, {54, -1874, -90, 0}, {-1166, -2570, -836, 0},
            {-708, -2353, -952, 0}, {-1038, -3668, 705, 0}, {-614, -3278, 859, 0},
            {1090, -2695, 592, 0}, {98, -4155, 589, 0}, {-285, -1130, 1396, 0},
            {-350, -198, 848, 0}, {604, -4104, 990, 0}, {1177, -4237, 879, 0},
            {-1811, -3200, 1514, 0}, {-1633, -3167, 1204, 0}, {-1324, -3302, 1394, 0},
            {816, -5222, 1669, 0}, {1206, -5404, 1757, 0}, {887, -5248, 1286, 0},
            {1309, -5455, 1175, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 43}, {
            {2065, -2785, 2181, 0}, {2469, 704, -3191, 0}, {3803, 890, 1234, 0},
            {3293, 171, -2429, 0}, {-3023, -561, -2706, 0}, {1436, -2578, -2841, 0},
            {-1484, 2242, -3090, 0}, {-3924, -740, 912, 0}, {-884, 1588, 3671, 0},
            {-2125, -2493, -2459, 0}, {42, 2101, -3516, 0}, {-3612, 664, 1814, 0},
            {394, 2872, 2893, 0}, {-2973, -469, -2778, 0}, {-2859, -1288, 2636, 0},
            {2538, 771, 3121, 0}, {-2602, -1374, -2850, 0}, {-4029, 435, -598, 0},
            {-1687, -1059, -3579, 0}, {-3512, 1950, 801, 0}, {-1481, -3647, -1132, 0},
            {-3659, -389, 1800, 0}, {1851, 684, 3589, 0}, {518, -3992, -755, 0},
            {-2653, 487, -3082, 0}, {-3145, -2497, -805, 0}, {-2983, 910, -2656, 0},
            {41, 3865, -1357, 0}, {-2232, -2668, 2162, 0}, {1574, 1317, 3544, 0},
            {3947, -330, -1042, 0}, {261, -3733, 1666, 0}, {504, 600, 4020, 0},
            {-905, 1399, 3742, 0}, {-2933, -1146, -2620, 0}, {2770, -496, -2977, 0},
            {-3780, -1441, 643, 0}, {-1587, -2355, -2952, 0}, {1546, -3406, -1669, 0},
            {-3099, -2087, 1679, 0}, {1237, -1863, 3431, 0}, {-2792, -2417, -1772, 0},
            {774, -3247, -2374, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3610, 43), BAG2_COPY_IN(3611, 44), BAG2_COPY_IN(3614, 45),
            BAG2_COPY_IN(3612, 46), BAG2_COPY_IN(3613, 47),
        },
        .prims06 = {
            {{0, 23, 38, 0}, {1150, 1165, 1127}, {0, 0}},
            {{0, 0, 32, 23}, {1127, 1159, 1150}, {0, 0}},
            {{0, 1, 24, 13}, {1128, 1151, 1140}, {0, 0}},
            {{0, 23, 25, 16}, {1150, 1152, 1143}, {0, 0}},
            {{0, 16, 18, 23}, {1143, 1145, 1150}, {0, 0}},
            {{0, 19, 33, 32}, {1146, 1160, 1159}, {0, 0}},
            {{0, 19, 16, 17}, {1146, 1143, 1144}, {0, 0}},
            {{0, 25, 17, 16}, {1152, 1144, 1143}, {0, 0}},
            {{0, 2, 1, 3}, {1129, 1128, 1130}, {0, 0}},
            {{0, 9, 28, 31}, {1136, 1155, 1158}, {0, 0}},
            {{0, 10, 27, 26}, {1137, 1154, 1153}, {0, 0}},
            {{0, 25, 4, 13}, {1152, 1131, 1140}, {0, 0}},
            {{0, 5, 31, 20}, {1132, 1158, 1147}, {0, 0}},
            {{0, 17, 33, 19}, {1144, 1160, 1146}, {0, 0}},
            {{0, 15, 14, 32}, {1142, 1141, 1159}, {0, 0}},
            {{0, 26, 9, 10}, {1153, 1136, 1137}, {0, 0}},
            {{0, 14, 23, 32}, {1141, 1150, 1159}, {0, 0}},
            {{0, 32, 2, 15}, {1159, 1129, 1142}, {0, 0}},
            {{0, 4, 25, 7}, {1131, 1152, 1134}, {0, 0}},
            {{0, 32, 33, 2}, {1159, 1160, 1129}, {0, 0}},
            {{0, 13, 24, 17}, {1140, 1151, 1144}, {0, 0}},
            {{0, 19, 18, 16}, {1146, 1145, 1143}, {0, 0}},
            {{0, 23, 14, 25}, {1150, 1141, 1152}, {0, 0}},
            {{0, 14, 15, 22}, {1141, 1142, 1149}, {0, 0}},
            {{0, 7, 25, 14}, {1134, 1152, 1141}, {0, 0}},
            {{0, 17, 25, 13}, {1144, 1152, 1140}, {0, 0}},
            {{0, 31, 5, 9}, {1158, 1132, 1136}, {0, 0}},
            {{0, 22, 21, 14}, {1149, 1148, 1141}, {0, 0}},
            {{0, 21, 34, 20}, {1148, 1161, 1147}, {0, 0}},
            {{0, 30, 15, 2}, {1157, 1142, 1129}, {0, 0}},
            {{0, 3, 30, 2}, {1130, 1157, 1129}, {0, 0}},
            {{0, 44, 24, 1}, {899, 1151, 1128}, {0, 0}},
            {{0, 43, 17, 24}, {898, 1144, 1151}, {0, 0}},
            {{0, 45, 2, 33}, {902, 1129, 1160}, {0, 0}},
            {{0, 43, 46, 33}, {898, 900, 1160}, {0, 0}},
            {{0, 47, 1, 2}, {901, 1128, 1129}, {0, 0}},
            {{0, 1, 47, 44}, {1128, 901, 899}, {0, 0}},
            {{0, 33, 46, 45}, {1160, 900, 902}, {0, 0}},
            {{0, 33, 17, 43}, {1160, 1144, 898}, {0, 0}},
            {{0, 24, 44, 43}, {1151, 899, 898}, {0, 0}},
            {{0, 2, 45, 47}, {1129, 902, 901}, {0, 0}},
        },
        .prims07 = {
            {{37, 38, 23, 18}, {1145, 1150, 1165, 1164}},
            {{36, 19, 32, 0}, {1127, 1159, 1146, 1163}},
            {{37, 18, 19, 36}, {1163, 1146, 1145, 1164}},
            {{4, 3, 1, 13}, {1140, 1128, 1130, 1131}},
            {{4, 6, 5, 3}, {1130, 1132, 1133, 1131}},
            {{38, 37, 36, 0}, {1127, 1163, 1164, 1165}},
            {{27, 10, 29, 12}, {1139, 1156, 1137, 1154}},
            {{11, 28, 9, 26}, {1153, 1136, 1155, 1138}},
            {{30, 3, 5, 20}, {1147, 1132, 1130, 1157}},
            {{20, 7, 14, 21}, {1148, 1141, 1134, 1147}},
            {{12, 29, 28, 11}, {1138, 1155, 1156, 1139}},
            {{6, 10, 9, 5}, {1132, 1136, 1137, 1133}},
            {{6, 4, 7, 8}, {1135, 1134, 1131, 1133}},
            {{10, 6, 8, 29}, {1156, 1135, 1133, 1137}},
            {{26, 27, 12, 11}, {1138, 1139, 1154, 1153}},
            {{20, 31, 8, 7}, {1134, 1135, 1158, 1147}},
            {{34, 35, 30, 20}, {1147, 1157, 1162, 1161}},
            {{41, 39, 40, 42}, {1169, 1167, 1166, 1168}},
            {{8, 31, 28, 29}, {1156, 1155, 1158, 1135}},
            {{35, 22, 15, 30}, {1157, 1142, 1149, 1162}},
            {{39, 41, 34, 21}, {1148, 1161, 1168, 1166}},
            {{41, 42, 35, 34}, {1161, 1162, 1169, 1168}},
            {{39, 21, 22, 40}, {1167, 1149, 1148, 1166}},
            {{40, 22, 35, 42}, {1169, 1162, 1149, 1167}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-7278, 0, 0}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 43, .normal_base = 1170, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[6] = 41, [7] = 24},
            .bbox = {
                {-1811, -5454, -1756, 0}, {1309, 286, 1443, 0}, {-1815, -5454, -1691, 0},
                {1294, -5454, -1767, 0}, {-1737, -5454, 1495, 0}, {-1815, 286, -1691, 0},
            },
        },
        .vertices = {
            {-1412, -3368, -1701, 0}, {472, -194, 590, 0}, {609, -195, -344, 0},
            {858, -2343, 1354, 0}, {354, -2131, 1444, 0}, {289, -3312, 1366, 0},
            {-123, -2830, 1432, 0}, {426, -2633, -775, 0}, {-103, -3485, -763, 0},
            {-734, -3386, 954, 0}, {-397, -2723, 1228, 0}, {-1474, -2848, -731, 0},
            {-997, -2595, -904, 0}, {-400, -1395, 1240, 0}, {354, -2606, -1293, 0},
            {987, -2612, -1296, 0}, {-903, -1578, -447, 0}, {-636, -198, -298, 0},
            {-1085, -1923, -665, 0}, {-1149, -964, -1199, 0}, {501, -3506, -872, 0},
            {527, -4078, -1459, 0}, {1067, -4186, -1547, 0}, {-331, -1839, -895, 0},
            {-326, -195, 854, 0}, {54, -1874, 90, 0}, {-1166, -2570, 836, 0}, {-708, -2353, 952, 0},
            {-1038, -3668, -705, 0}, {-614, -3278, -859, 0}, {1090, -2695, -592, 0},
            {98, -4155, -589, 0}, {-285, -1130, -1396, 0}, {-350, -198, -848, 0},
            {604, -4104, -990, 0}, {1177, -4237, -879, 0}, {-1811, -3200, -1514, 0},
            {-1633, -3167, -1204, 0}, {-1324, -3302, -1394, 0}, {816, -5222, -1669, 0},
            {1206, -5404, -1757, 0}, {887, -5248, -1286, 0}, {1309, -5455, -1175, 0},
        },
        .group0 = { {{127, 51, 25, 0}, 43}, {
            {2065, -2785, -2181, 0}, {2469, 704, 3191, 0}, {3803, 890, -1234, 0},
            {3293, 171, 2429, 0}, {-3023, -561, 2706, 0}, {1436, -2578, 2841, 0},
            {-1484, 2242, 3090, 0}, {-3924, -740, -912, 0}, {-884, 1588, -3671, 0},
            {-2125, -2493, 2459, 0}, {42, 2101, 3516, 0}, {-3612, 664, -1814, 0},
            {394, 2872, -2893, 0}, {-2973, -469, 2778, 0}, {-2859, -1288, -2636, 0},
            {2538, 771, -3121, 0}, {-2602, -1374, 2850, 0}, {-4029, 435, 598, 0},
            {-1687, -1059, 3579, 0}, {-3512, 1950, -801, 0}, {-1481, -3647, 1132, 0},
            {-3659, -389, -1800, 0}, {1851, 684, -3589, 0}, {518, -3992, 755, 0},
            {-2653, 487, 3082, 0}, {-3145, -2497, 805, 0}, {-2983, 910, 2656, 0},
            {41, 3865, 1357, 0}, {-2232, -2668, -2162, 0}, {1574, 1317, -3544, 0},
            {3947, -330, 1042, 0}, {261, -3733, -1666, 0}, {504, 600, -4020, 0},
            {-905, 1399, -3742, 0}, {-2933, -1146, 2620, 0}, {2770, -496, 2977, 0},
            {-3780, -1441, -643, 0}, {-1587, -2355, 2952, 0}, {1546, -3406, 1669, 0},
            {-3099, -2087, -1679, 0}, {1237, -1863, -3431, 0}, {-2792, -2417, 1772, 0},
            {774, -3247, 2374, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4378, 43), BAG2_COPY_IN(4379, 44), BAG2_COPY_IN(4382, 45),
            BAG2_COPY_IN(4380, 46), BAG2_COPY_IN(4381, 47),
        },
        .prims06 = {
            {{0, 0, 38, 23}, {1170, 1208, 1193}, {0, 0}},
            {{0, 23, 32, 0}, {1193, 1202, 1170}, {0, 0}},
            {{0, 13, 24, 1}, {1183, 1194, 1171}, {0, 0}},
            {{0, 16, 25, 23}, {1186, 1195, 1193}, {0, 0}},
            {{0, 23, 18, 16}, {1193, 1188, 1186}, {0, 0}},
            {{0, 32, 33, 19}, {1202, 1203, 1189}, {0, 0}},
            {{0, 17, 16, 19}, {1187, 1186, 1189}, {0, 0}},
            {{0, 16, 17, 25}, {1186, 1187, 1195}, {0, 0}},
            {{0, 3, 1, 2}, {1173, 1171, 1172}, {0, 0}},
            {{0, 31, 28, 9}, {1201, 1198, 1179}, {0, 0}},
            {{0, 26, 27, 10}, {1196, 1197, 1180}, {0, 0}},
            {{0, 13, 4, 25}, {1183, 1174, 1195}, {0, 0}},
            {{0, 20, 31, 5}, {1190, 1201, 1175}, {0, 0}},
            {{0, 19, 33, 17}, {1189, 1203, 1187}, {0, 0}},
            {{0, 32, 14, 15}, {1202, 1184, 1185}, {0, 0}},
            {{0, 10, 9, 26}, {1180, 1179, 1196}, {0, 0}},
            {{0, 32, 23, 14}, {1202, 1193, 1184}, {0, 0}},
            {{0, 15, 2, 32}, {1185, 1172, 1202}, {0, 0}},
            {{0, 7, 25, 4}, {1177, 1195, 1174}, {0, 0}},
            {{0, 2, 33, 32}, {1172, 1203, 1202}, {0, 0}},
            {{0, 17, 24, 13}, {1187, 1194, 1183}, {0, 0}},
            {{0, 16, 18, 19}, {1186, 1188, 1189}, {0, 0}},
            {{0, 25, 14, 23}, {1195, 1184, 1193}, {0, 0}},
            {{0, 22, 15, 14}, {1192, 1185, 1184}, {0, 0}},
            {{0, 14, 25, 7}, {1184, 1195, 1177}, {0, 0}},
            {{0, 13, 25, 17}, {1183, 1195, 1187}, {0, 0}},
            {{0, 9, 5, 31}, {1179, 1175, 1201}, {0, 0}},
            {{0, 14, 21, 22}, {1184, 1191, 1192}, {0, 0}},
            {{0, 20, 34, 21}, {1190, 1204, 1191}, {0, 0}},
            {{0, 2, 15, 30}, {1172, 1185, 1200}, {0, 0}},
            {{0, 2, 30, 3}, {1172, 1200, 1173}, {0, 0}},
            {{0, 1, 24, 44}, {1171, 1194, 990}, {0, 0}},
            {{0, 24, 17, 43}, {1194, 1187, 989}, {0, 0}},
            {{0, 33, 2, 45}, {1203, 1172, 993}, {0, 0}},
            {{0, 33, 46, 43}, {1203, 991, 989}, {0, 0}},
            {{0, 2, 1, 47}, {1172, 1171, 992}, {0, 0}},
            {{0, 44, 47, 1}, {990, 992, 1171}, {0, 0}},
            {{0, 45, 46, 33}, {993, 991, 1203}, {0, 0}},
            {{0, 43, 17, 33}, {989, 1187, 1203}, {0, 0}},
            {{0, 43, 44, 24}, {989, 990, 1194}, {0, 0}},
            {{0, 47, 45, 2}, {992, 993, 1172}, {0, 0}},
        },
        .prims07 = {
            {{37, 18, 23, 38}, {1208, 1193, 1188, 1207}},
            {{36, 0, 32, 19}, {1189, 1202, 1170, 1206}},
            {{37, 36, 19, 18}, {1188, 1189, 1206, 1207}},
            {{4, 13, 1, 3}, {1173, 1171, 1183, 1174}},
            {{4, 3, 5, 6}, {1176, 1175, 1173, 1174}},
            {{38, 0, 36, 37}, {1207, 1206, 1170, 1208}},
            {{27, 12, 29, 10}, {1180, 1199, 1182, 1197}},
            {{11, 26, 9, 28}, {1198, 1179, 1196, 1181}},
            {{30, 20, 5, 3}, {1173, 1175, 1190, 1200}},
            {{20, 21, 14, 7}, {1177, 1184, 1191, 1190}},
            {{12, 11, 28, 29}, {1199, 1198, 1181, 1182}},
            {{6, 5, 9, 10}, {1180, 1179, 1175, 1176}},
            {{6, 8, 7, 4}, {1174, 1177, 1178, 1176}},
            {{10, 29, 8, 6}, {1176, 1178, 1199, 1180}},
            {{26, 11, 12, 27}, {1197, 1182, 1181, 1196}},
            {{20, 7, 8, 31}, {1201, 1178, 1177, 1190}},
            {{34, 20, 30, 35}, {1205, 1200, 1190, 1204}},
            {{41, 42, 40, 39}, {1209, 1210, 1212, 1211}},
            {{8, 29, 28, 31}, {1201, 1198, 1199, 1178}},
            {{35, 30, 15, 22}, {1192, 1185, 1200, 1205}},
            {{39, 21, 34, 41}, {1211, 1204, 1191, 1209}},
            {{41, 34, 35, 42}, {1212, 1205, 1204, 1211}},
            {{39, 40, 22, 21}, {1191, 1192, 1210, 1209}},
            {{40, 42, 35, 22}, {1192, 1205, 1212, 1210}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-7278, 0, 0}, 0},
    },
    /* node 23: type 4, parent -1, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = { .type = 4, .vertex_count = 13, .tri_count = 18, .quad_count = 2,
            .bbox = {{-3830, -1930, -2862, 0}, {3830, 4797, 2962, 0}, {-3830, -1930, -2862, 0}, {3830, -1930, -2862, 0}, {-3830, -1930, 2962, 0}, {-3830, 4797, -2862, 0}} },
        .vertices = {
            {-2307, 3025, 2963, 0}, {2307, 3025, 2963, 0}, {-3831, 635, -2862, 0},
            {-3464, 1192, 2635, 0}, {3831, 635, -2862, 0}, {3464, 1192, 2635, 0},
            {0, -1931, 1410, 0}, {0, -1866, -2217, 0}, {0, 4797, 1930, 0}, {-2985, -1022, 5, 0},
            {2985, -1022, 5, 0}, {-2345, 4301, -442, 0}, {2345, 4301, -442, 0},
        },
        .tris = {
            {{0, 5, 4, 10}, {127, 127, 127, 0}}, {{0, 10, 6, 5}, {127, 127, 127, 0}},
            {{0, 2, 7, 4}, {127, 127, 127, 0}}, {{0, 9, 2, 3}, {127, 127, 127, 0}},
            {{0, 12, 4, 5}, {127, 127, 127, 0}}, {{0, 5, 6, 3}, {127, 127, 127, 0}},
            {{0, 3, 2, 11}, {127, 127, 127, 0}}, {{0, 8, 1, 0}, {127, 127, 127, 0}},
            {{0, 8, 11, 12}, {127, 127, 127, 0}}, {{0, 12, 1, 8}, {127, 127, 127, 0}},
            {{0, 0, 11, 8}, {127, 127, 127, 0}}, {{0, 11, 0, 3}, {127, 127, 127, 0}},
            {{0, 5, 1, 12}, {127, 127, 127, 0}}, {{0, 7, 6, 10}, {127, 127, 127, 0}},
            {{0, 7, 2, 9}, {127, 127, 127, 0}}, {{0, 10, 4, 7}, {127, 127, 127, 0}},
            {{0, 9, 6, 7}, {127, 127, 127, 0}}, {{0, 3, 6, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 1, 5, 3}, {127, 127, 127, 0}}, {{11, 2, 4, 12}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 30230, 15}, 0},
    },
    /* node 24: type 4, parent 23, next sibling 25, first child 29, next root -1 */
    .node24 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-2602, -2284, -2115, 0}, {2602, 2020, 2041, 0}, {-2602, -2284, -2115, 0}, {2602, -2284, -2115, 0}, {-2602, -2284, 2041, 0}, {-2602, 2020, -2115, 0}} },
        .vertices = {
            {-2261, -365, -1869, 0}, {-2224, -1567, 1674, 0}, {2261, -365, -1869, 0},
            {2224, -1567, 1674, 0}, {-2603, 1030, -2115, 0}, {-2603, 510, 2042, 0},
            {2603, 510, 2042, 0}, {2603, 1030, -2115, 0}, {0, 2021, 188, 0}, {0, -2285, -552, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4868, 1289}, 0},
    },
    /* node 25: type 4, parent 23, next sibling 26, first child 28, next root -1 */
    .node25 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 6, .quad_count = 4,
            .bbox = {{-2582, -11804, -2791, 0}, {1128, 1461, 1988, 0}, {-2582, -11804, -2791, 0}, {1128, -11804, -2791, 0}, {-2582, -11804, 1988, 0}, {-2582, 1461, -2791, 0}} },
        .vertices = {
            {1129, -190, 1988, 0}, {-1568, 1461, -99, 0}, {218, -10992, -1361, 0},
            {1097, 685, -2792, 0}, {-2096, -10992, -1361, 0}, {-2583, -1659, -2395, 0},
            {-2096, -11804, 1279, 0}, {-2583, -1659, 1205, 0}, {218, -11804, 1279, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {2583, 49, 233}, 0},
    },
    /* node 26: type 4, parent 23, next sibling -1, first child 27, next root -1 */
    .node26 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 6, .quad_count = 4,
            .bbox = {{-2582, -11804, -1988, 0}, {1128, 1461, 2791, 0}, {-2582, -11804, 2791, 0}, {-2582, -11804, -1988, 0}, {1128, -11804, 2791, 0}, {-2582, 1461, 2791, 0}} },
        .vertices = {
            {1129, -190, -1988, 0}, {-1568, 1461, 99, 0}, {218, -10992, 1361, 0},
            {1097, 685, 2792, 0}, {-2096, -10992, 1361, 0}, {-2583, -1659, 2395, 0},
            {-2096, -11804, -1279, 0}, {-2583, -1659, -1205, 0}, {218, -11804, -1279, 0},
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
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-2583, 49, 233}, 0},
    },
    /* node 27: type 4, parent 26, next sibling -1, first child -1, next root -1 */
    .node27 = {
        .header = { .type = 4, .vertex_count = 19, .tri_count = 10, .quad_count = 12,
            .bbox = {{-1593, -18970, -6114, 0}, {2260, 1558, 2701, 0}, {-1593, -18970, -6114, 0}, {2260, -18970, -6114, 0}, {-1593, -18970, 2701, 0}, {-1593, 1558, -6114, 0}} },
        .vertices = {
            {1234, 746, -1259, 0}, {-1081, 746, -1259, 0}, {-1081, 1558, 1381, 0},
            {1234, 1558, 1381, 0}, {-1593, -18971, -1091, 0}, {2261, -18971, -1091, 0},
            {1633, -18971, -6115, 0}, {-965, -18971, -6115, 0}, {346, -12387, -346, 0},
            {339, -11801, 1764, 0}, {-868, -12387, -346, 0}, {-839, -11801, 1764, 0},
            {1732, -2407, 2327, 0}, {-1497, -2407, 2327, 0}, {-1, -18967, 1777, 0},
            {992, -14510, 2702, 0}, {-1277, -14510, 2702, 0}, {1377, -17652, -3633, 0},
            {-710, -17652, -3633, 0},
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
            {{7, 4, 5, 6}, {127, 127, 127, 0}}, {{3, 2, 1, 0}, {127, 127, 127, 0}},
            {{8, 0, 1, 10}, {127, 127, 127, 0}}, {{3, 12, 13, 2}, {127, 127, 127, 0}},
            {{11, 13, 12, 9}, {127, 127, 127, 0}}, {{9, 12, 0, 8}, {127, 127, 127, 0}},
            {{11, 10, 1, 13}, {127, 127, 127, 0}}, {{11, 9, 15, 16}, {127, 127, 127, 0}},
            {{9, 8, 17, 15}, {127, 127, 127, 0}}, {{11, 16, 18, 10}, {127, 127, 127, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {-1016, -11272, -19}, 0},
    },
    /* node 28: type 4, parent 25, next sibling -1, first child -1, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 19, .tri_count = 10, .quad_count = 12,
            .bbox = {{-1593, -18970, -2701, 0}, {2260, 1558, 6114, 0}, {-1593, -18970, -2701, 0}, {2260, -18970, -2701, 0}, {-1593, -18970, 6114, 0}, {-1593, 1558, -2701, 0}} },
        .vertices = {
            {1234, 746, 1259, 0}, {-1081, 746, 1259, 0}, {-1081, 1558, -1381, 0},
            {1234, 1558, -1381, 0}, {-1593, -18971, 1091, 0}, {2261, -18971, 1091, 0},
            {1633, -18971, 6115, 0}, {-965, -18971, 6115, 0}, {346, -12387, 346, 0},
            {339, -11801, -1764, 0}, {-868, -12387, 346, 0}, {-839, -11801, -1764, 0},
            {1732, -2407, -2327, 0}, {-1497, -2407, -2327, 0}, {-1, -18967, -1777, 0},
            {992, -14510, -2702, 0}, {-1277, -14510, -2702, 0}, {1377, -17652, 3633, 0},
            {-710, -17652, 3633, 0},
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
            {{7, 6, 5, 4}, {127, 127, 127, 0}}, {{3, 0, 1, 2}, {127, 127, 127, 0}},
            {{8, 10, 1, 0}, {127, 127, 127, 0}}, {{3, 2, 13, 12}, {127, 127, 127, 0}},
            {{11, 9, 12, 13}, {127, 127, 127, 0}}, {{9, 8, 0, 12}, {127, 127, 127, 0}},
            {{11, 13, 1, 10}, {127, 127, 127, 0}}, {{9, 11, 16, 15}, {127, 127, 127, 0}},
            {{9, 15, 17, 8}, {127, 127, 127, 0}}, {{11, 10, 18, 16}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-1016, -11272, 19}, 0},
    },
    /* node 29: type 4, parent 24, next sibling -1, first child 30, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-3257, -3252, -2776, 0}, {3257, 3420, 3541, 0}, {-3257, -3252, -2776, 0}, {3257, -3252, -2776, 0}, {-3257, -3252, 3541, 0}, {-3257, 3420, -2776, 0}} },
        .vertices = {
            {-2813, 2359, -2607, 0}, {-2813, 1971, 724, 0}, {2813, 2359, -2607, 0},
            {2813, 1971, 724, 0}, {-3246, -208, 3542, 0}, {-3257, 751, -2776, 0},
            {3257, 751, -2776, 0}, {3246, -208, 3542, 0}, {0, 3420, -1256, 0},
            {-2683, -1952, -2088, 0}, {-2683, -2334, 2124, 0}, {2683, -2334, 2124, 0},
            {2683, -1952, -2088, 0}, {0, -3252, -89, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2975, 28}, 0},
    },
    /* node 30: type 4, parent 29, next sibling 31, first child -1, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-625, -6447, -1112, 0}, {1604, 1167, 1112, 0}, {-625, -6447, 0, 0}, {489, -6447, -1114, 0}, {489, -6447, 1114, 0}, {-625, 1167, 0, 0}} },
        .vertices = {
            {489, 346, -1112, 0}, {489, 1168, 0, 0}, {-385, -6447, 0, 0}, {-625, 346, 0, 0},
            {489, -6447, 928, 0}, {489, 346, 1112, 0}, {1363, -6447, 0, 0}, {1604, 346, 0, 0},
            {489, -6447, -928, 0},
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
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-3225, 1598, -1418}, 0},
    },
    /* node 31: type 4, parent 29, next sibling 32, first child 35, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-625, -6447, -1112, 0}, {1604, 1167, 1112, 0}, {-625, -6447, 0, 0}, {489, -6447, -1114, 0}, {489, -6447, 1114, 0}, {-625, 1167, 0, 0}} },
        .vertices = {
            {489, 346, 1112, 0}, {489, 1168, 0, 0}, {-385, -6447, 0, 0}, {-625, 346, 0, 0},
            {489, -6447, -928, 0}, {489, 346, -1112, 0}, {1363, -6447, 0, 0}, {1604, 346, 0, 0},
            {489, -6447, 928, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3225, 1598, -1418}, 0},
    },
    /* node 32: type 4, parent 29, next sibling -1, first child 33, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 31, .tri_count = 40, .quad_count = 9,
            .bbox = {{-3164, -590, -4109, 0}, {3231, 11055, 3935, 0}, {-3164, -590, -4109, 0}, {3231, -590, -4109, 0}, {-3164, -590, 3935, 0}, {-3164, 11055, -4109, 0}} },
        .vertices = {
            {-1356, 1777, 428, 0}, {-2342, 10412, -1272, 0}, {1356, 1777, 428, 0},
            {2342, 10412, -1272, 0}, {0, 11055, 508, 0}, {0, 924, 1647, 0}, {-2179, 4874, 398, 0},
            {2275, 4874, 398, 0}, {0, 10208, -3405, 0}, {0, 699, 3145, 0}, {1171, 7849, 3541, 0},
            {1161, 3807, 3936, 0}, {-1171, 7849, 3541, 0}, {-1066, 3807, 3936, 0},
            {-609, 2499, -621, 0}, {-1337, 4431, -3309, 0}, {1499, 4431, -3309, 0},
            {609, 2499, -621, 0}, {-581, 116, -639, 0}, {581, 116, -639, 0}, {0, -334, 1227, 0},
            {1162, -79, 494, 0}, {-1162, -79, 494, 0}, {0, -591, 194, 0}, {-1867, 2792, 2182, 0},
            {1940, 2792, 2182, 0}, {-3164, 7010, 225, 0}, {3231, 7010, 225, 0},
            {40, 7922, -4110, 0}, {2919, 7422, -3164, 0}, {-2796, 7422, -3164, 0},
        },
        .tris = {
            {{0, 13, 6, 26}, {127, 127, 127, 0}}, {{0, 10, 12, 4}, {127, 127, 127, 0}},
            {{0, 17, 2, 7}, {127, 127, 127, 0}}, {{0, 4, 1, 8}, {127, 127, 127, 0}},
            {{0, 12, 1, 4}, {127, 127, 127, 0}}, {{0, 30, 1, 26}, {127, 127, 127, 0}},
            {{0, 0, 9, 5}, {127, 127, 127, 0}}, {{0, 5, 9, 2}, {127, 127, 127, 0}},
            {{0, 8, 3, 4}, {127, 127, 127, 0}}, {{0, 25, 11, 7}, {127, 127, 127, 0}},
            {{0, 6, 0, 14}, {127, 127, 127, 0}}, {{0, 24, 0, 6}, {127, 127, 127, 0}},
            {{0, 9, 13, 11}, {127, 127, 127, 0}}, {{0, 4, 3, 10}, {127, 127, 127, 0}},
            {{0, 27, 7, 11}, {127, 127, 127, 0}}, {{0, 24, 13, 9}, {127, 127, 127, 0}},
            {{0, 25, 2, 9}, {127, 127, 127, 0}}, {{0, 28, 15, 16}, {127, 127, 127, 0}},
            {{0, 15, 6, 14}, {127, 127, 127, 0}}, {{0, 17, 7, 16}, {127, 127, 127, 0}},
            {{0, 23, 22, 20}, {127, 127, 127, 0}}, {{0, 23, 21, 19}, {127, 127, 127, 0}},
            {{0, 20, 21, 23}, {127, 127, 127, 0}}, {{0, 18, 22, 23}, {127, 127, 127, 0}},
            {{0, 19, 18, 23}, {127, 127, 127, 0}}, {{0, 6, 13, 24}, {127, 127, 127, 0}},
            {{0, 7, 2, 25}, {127, 127, 127, 0}}, {{0, 9, 0, 24}, {127, 127, 127, 0}},
            {{0, 9, 11, 25}, {127, 127, 127, 0}}, {{0, 29, 3, 8}, {127, 127, 127, 0}},
            {{0, 30, 15, 28}, {127, 127, 127, 0}}, {{0, 27, 3, 29}, {127, 127, 127, 0}},
            {{0, 28, 16, 29}, {127, 127, 127, 0}}, {{0, 8, 1, 30}, {127, 127, 127, 0}},
            {{0, 26, 1, 12}, {127, 127, 127, 0}}, {{0, 10, 3, 27}, {127, 127, 127, 0}},
            {{0, 12, 13, 26}, {127, 127, 127, 0}}, {{0, 27, 11, 10}, {127, 127, 127, 0}},
            {{0, 30, 28, 8}, {127, 127, 127, 0}}, {{0, 8, 28, 29}, {127, 127, 127, 0}},
        },
        .quads = {
            {{27, 29, 16, 7}, {127, 127, 127, 0}}, {{13, 12, 10, 11}, {127, 127, 127, 0}},
            {{14, 17, 16, 15}, {127, 127, 127, 0}}, {{18, 19, 17, 14}, {127, 127, 127, 0}},
            {{20, 5, 2, 21}, {127, 127, 127, 0}}, {{20, 22, 0, 5}, {127, 127, 127, 0}},
            {{21, 2, 17, 19}, {127, 127, 127, 0}}, {{22, 18, 14, 0}, {127, 127, 127, 0}},
            {{26, 6, 15, 30}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3039, -1369}, 0},
    },
    /* node 33: type 4, parent 32, next sibling -1, first child 34, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-874, -6880, -981, 0}, {874, 795, 873, 0}, {-926, -6880, -99, 0}, {0, -6880, -981, 0}, {0, -6880, 873, 0}, {-926, 795, -99, 0}} },
        .vertices = {
            {0, -6470, 847, 0}, {0, -6880, -54, 0}, {-874, 796, -54, 0}, {-725, -6470, -54, 0},
            {0, 796, -982, 0}, {0, -6470, -955, 0}, {874, 796, -54, 0}, {725, -6470, -54, 0},
            {0, 796, 874, 0},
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
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-3714, -8032, -102}, 0},
    },
    /* node 34: type 4, parent 33, next sibling -1, first child -1, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-675, -5564, -1833, 0}, {583, 905, 1833, 0}, {-675, -5564, -1833, 0}, {583, -5564, -1833, 0}, {-675, -5564, 1833, 0}, {-675, 905, -1833, 0}} },
        .vertices = {
            {-80, -5565, 0, 0}, {-52, 906, 0, 0}, {-675, -4591, -1833, 0}, {-675, 305, -1390, 0},
            {-675, -4591, 1833, 0}, {-675, 305, 1390, 0}, {562, -4591, 0, 0}, {584, 305, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {11, -6685, -54}, 0},
    },
    /* node 35: type 4, parent 31, next sibling -1, first child 36, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-874, -6880, -873, 0}, {874, 795, 981, 0}, {-926, -6880, 99, 0}, {0, -6880, -873, 0}, {0, -6880, 981, 0}, {-926, 795, 99, 0}} },
        .vertices = {
            {0, -6470, -847, 0}, {0, -6880, 54, 0}, {-874, 796, 54, 0}, {-725, -6470, 54, 0},
            {0, 796, 982, 0}, {0, -6470, 955, 0}, {874, 796, 54, 0}, {725, -6470, 54, 0},
            {0, 796, -874, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {489, -6591, -54}, 0},
    },
    /* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-675, -5564, -1833, 0}, {583, 905, 1833, 0}, {-675, -5564, -1833, 0}, {583, -5564, -1833, 0}, {-675, -5564, 1833, 0}, {-675, 905, -1833, 0}} },
        .vertices = {
            {-80, -5565, 0, 0}, {-52, 906, 0, 0}, {-675, -4591, 1833, 0}, {-675, 305, 1390, 0},
            {-675, -4591, -1833, 0}, {-675, 305, -1390, 0}, {562, -4591, 0, 0}, {584, 305, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {11, -6685, 54}, 0},
    },
};
