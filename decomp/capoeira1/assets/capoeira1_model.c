/* BAG1 Capoeira model (USA): BAG1 PLAYER2/P_KAPOA2.DFS child 0 in the BAG2 layout (bag1conv). */
/* Generated once by tools/capoeira1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 19 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[33];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[33]; } group0;  /* B group */
    u32 copy_out[20];
    Bag2Prim06 prims06[44];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Capoeira1ModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[8];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group0;  /* B group */
    u32 copy_out[8];
    u32 copy_in[8];
    Bag2Prim06 prims06[12];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Capoeira1ModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[13];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[5];
    Bag2NodeTransform transform;
} Capoeira1ModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[13];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[5];
    Bag2NodeTransform transform;
} Capoeira1ModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[12];
    Bag2Prim07 prims07[10];
    Bag2NodeTransform transform;
} Capoeira1ModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[40];
    Bag2Prim07 prims07[1];
    Bag2NodeTransform transform;
} Capoeira1ModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[12];
    Bag2Prim07 prims07[10];
    Bag2NodeTransform transform;
} Capoeira1ModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[40];
    Bag2Prim07 prims07[1];
    Bag2NodeTransform transform;
} Capoeira1ModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[9];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;  /* B group */
    u32 copy_out[8];
    Bag2Prim06 prims06[4];
    Bag2Prim12 prims12[2];
    Bag2NodeTransform transform;
} Capoeira1ModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[25];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group1;  /* B group */
    u32 copy_out[11];
    u32 copy_in[11];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[1];
    Bag2Prim12 prims12[5];
    Bag2NodeTransform transform;
} Capoeira1ModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[22];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;  /* B group */
    u32 copy_out[8];
    u32 copy_in[14];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[1];
    Bag2Prim12 prims12[5];
    Bag2NodeTransform transform;
} Capoeira1ModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[4];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;  /* B group */
    u32 copy_out[4];
    u32 copy_in[6];
    Bag2Prim06 prims06[10];
    Bag2NodeTransform transform;
} Capoeira1ModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[71];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[69]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group1;  /* B group */
    u32 copy_in[4];
    Bag2Prim06 prims06[42];
    Bag2Prim07 prims07[44];
    Bag2Prim12 prims12[2];
    Bag2Prim13 prims13[6];
    Bag2NodeTransform transform;
} Capoeira1ModelNode12;

/* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[22];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[9];
    Bag2NodeTransform transform;
} Capoeira1ModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Capoeira1ModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[46];
    Bag2NodeTransform transform;
} Capoeira1ModelNode15;

/* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[22];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[9];
    Bag2NodeTransform transform;
} Capoeira1ModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;  /* B group */
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Capoeira1ModelNode17;

/* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[46];
    Bag2NodeTransform transform;
} Capoeira1ModelNode18;

/* node 19: type 1, parent -1, next sibling -1, first child 20, next root 23 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[46];
    Bag2Prim07 prims07[8];
    Bag2NodeTransform transform;
} Capoeira1ModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[46];
    Bag2Prim07 prims07[8];
    Bag2NodeTransform transform;
} Capoeira1ModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[46];
    Bag2NodeTransform transform;
} Capoeira1ModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;  /* B group */
    u32 copy_in[6];
    Bag2Prim06 prims06[46];
    Bag2NodeTransform transform;
} Capoeira1ModelNode22;

/* node 23: type 4, parent -1, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[18];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Capoeira1ModelNode23;

/* node 24: type 4, parent 23, next sibling 25, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Capoeira1ModelNode24;

/* node 25: type 4, parent 23, next sibling 26, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Capoeira1ModelNode25;

/* node 26: type 4, parent 23, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Capoeira1ModelNode26;

/* node 27: type 4, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[29];
    Bag2FlatPrim tris[24];
    Bag2FlatPrim quads[15];
    Bag2NodeTransform transform;
} Capoeira1ModelNode27;

/* node 28: type 4, parent 25, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[29];
    Bag2FlatPrim tris[24];
    Bag2FlatPrim quads[15];
    Bag2NodeTransform transform;
} Capoeira1ModelNode28;

/* node 29: type 4, parent 24, next sibling -1, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[12];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Capoeira1ModelNode29;

/* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Capoeira1ModelNode30;

/* node 31: type 4, parent 29, next sibling 32, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Capoeira1ModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[22];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[16];
    Bag2NodeTransform transform;
} Capoeira1ModelNode32;

/* node 33: type 4, parent 31, next sibling -1, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Capoeira1ModelNode33;

/* node 34: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Capoeira1ModelNode34;

/* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Capoeira1ModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Capoeira1ModelNode36;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[37];
    Capoeira1ModelNode00 node00;
    Capoeira1ModelNode01 node01;
    Capoeira1ModelNode02 node02;
    Capoeira1ModelNode03 node03;
    Capoeira1ModelNode04 node04;
    Capoeira1ModelNode05 node05;
    Capoeira1ModelNode06 node06;
    Capoeira1ModelNode07 node07;
    Capoeira1ModelNode08 node08;
    Capoeira1ModelNode09 node09;
    Capoeira1ModelNode10 node10;
    Capoeira1ModelNode11 node11;
    Capoeira1ModelNode12 node12;
    Capoeira1ModelNode13 node13;
    Capoeira1ModelNode14 node14;
    Capoeira1ModelNode15 node15;
    Capoeira1ModelNode16 node16;
    Capoeira1ModelNode17 node17;
    Capoeira1ModelNode18 node18;
    Capoeira1ModelNode19 node19;
    Capoeira1ModelNode20 node20;
    Capoeira1ModelNode21 node21;
    Capoeira1ModelNode22 node22;
    Capoeira1ModelNode23 node23;
    Capoeira1ModelNode24 node24;
    Capoeira1ModelNode25 node25;
    Capoeira1ModelNode26 node26;
    Capoeira1ModelNode27 node27;
    Capoeira1ModelNode28 node28;
    Capoeira1ModelNode29 node29;
    Capoeira1ModelNode30 node30;
    Capoeira1ModelNode31 node31;
    Capoeira1ModelNode32 node32;
    Capoeira1ModelNode33 node33;
    Capoeira1ModelNode34 node34;
    Capoeira1ModelNode35 node35;
    Capoeira1ModelNode36 node36;
} Capoeira1Model;
_Static_assert(sizeof(Capoeira1Model) == 33188, "Capoeira1Model: model block size");

const Capoeira1Model capoeira1_model = {
    .node_count = 37,
    .links = {
        {-1, -1, 1, 19}, {0, 2, 8, -1}, {0, 3, 6, -1}, {0, -1, 4, -1}, {3, -1, 5, -1},
        {4, -1, -1, -1}, {2, -1, 7, -1}, {6, -1, -1, -1}, {1, -1, 9, -1}, {8, 10, 16, -1},
        {8, 11, 13, -1}, {8, -1, 12, -1}, {11, -1, -1, -1}, {10, -1, 14, -1}, {13, -1, 15, -1},
        {14, -1, -1, -1}, {9, -1, 17, -1}, {16, -1, 18, -1}, {17, -1, -1, -1}, {-1, -1, 20, 23},
        {19, -1, 21, -1}, {20, -1, 22, -1}, {21, -1, -1, -1}, {-1, -1, 24, -1}, {23, 25, 29, -1},
        {23, 26, 28, -1}, {23, -1, 27, -1}, {26, -1, -1, -1}, {25, -1, -1, -1}, {24, -1, 30, -1},
        {29, 31, 35, -1}, {29, 32, 33, -1}, {29, -1, -1, -1}, {31, -1, 34, -1}, {33, -1, -1, -1},
        {30, -1, 36, -1}, {35, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 19 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 33, .normal_base = 0, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 20, .copy_in_count = 0,
            .prim_count = {[6] = 44, [7] = 2},
            .bbox = {
                {-3017, -1400, -2139, 0}, {3017, 2816, 1928, 0}, {-3017, -1400, 1928, 0},
                {-3017, -1400, -2139, 0}, {3017, -1400, 1928, 0}, {-3017, 2816, 1928, 0},
            },
        },
        .vertices = {
            {0, 2658, -597, 0}, {-346, -1355, 204, 0}, {1724, -238, -2139, 0},
            {-324, -1400, -1231, 0}, {2591, 1199, -1258, 0}, {288, 131, -1905, 0},
            {-1541, 1457, -1996, 0}, {-1724, -238, -2139, 0}, {-288, 131, -1905, 0},
            {-1638, -1135, -1671, 0}, {-2591, 1199, -1258, 0}, {1638, -1135, -1671, 0},
            {-848, 2817, -1036, 0}, {-2080, 2402, -84, 0}, {1541, 1457, -1996, 0},
            {0, 262, -1536, 0}, {0, -1094, -882, 0}, {0, 1451, -1479, 0}, {346, -1355, 204, 0},
            {0, 287, 1929, 0}, {324, -1400, -1231, 0}, {0, 1440, 1873, 0}, {0, -857, 1593, 0},
            {848, 2817, -1036, 0}, {2080, 2402, -84, 0}, {-3018, -115, -1201, 0},
            {3018, -115, -1201, 0}, {-2589, 587, 302, 0}, {2596, 580, 313, 0},
            {-1291, -41, 1250, 0}, {1291, -41, 1250, 0}, {-994, 1612, 1662, 0},
            {994, 1612, 1662, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 33}, {
            {0, 3619, -6423, 0}, {224, -7278, 1154, 0}, {2218, -843, -6981, 0},
            {4804, -3964, -3946, 0}, {6082, 2701, -3172, 0}, {-3375, -1010, -6477, 0},
            {-623, 3318, -6554, 0}, {-2218, -843, -6981, 0}, {3375, -1010, -6477, 0},
            {-233, -3328, -6575, 0}, {-6088, 2699, -3164, 0}, {233, -3328, -6575, 0},
            {-497, 4407, -5890, 0}, {-6006, 4239, -561, 0}, {623, 3318, -6554, 0},
            {0, -1411, -7237, 0}, {0, -6811, -2824, 0}, {0, 2480, -6943, 0}, {-224, -7278, 1154, 0},
            {0, -945, 7312, 0}, {-4804, -3964, -3946, 0}, {0, 352, 7364, 0}, {0, -5220, 5207, 0},
            {497, 4407, -5890, 0}, {5996, 4252, -566, 0}, {-6112, 109, -4122, 0},
            {6107, 108, -4129, 0}, {-6414, 1684, 3223, 0}, {6408, 1697, 3227, 0},
            {-3921, -2367, 5777, 0}, {3908, -2371, 5785, 0}, {-3816, 288, 6302, 0},
            {3799, 293, 6312, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(30, 30), BAG2_COPY_OUT(28, 28), BAG2_COPY_OUT(26, 26),
            BAG2_COPY_OUT(11, 11), BAG2_COPY_OUT(20, 20), BAG2_COPY_OUT(18, 18),
            BAG2_COPY_OUT(29, 29), BAG2_COPY_OUT(1, 1), BAG2_COPY_OUT(3, 3), BAG2_COPY_OUT(9, 9),
            BAG2_COPY_OUT(25, 25), BAG2_COPY_OUT(27, 27), BAG2_COPY_OUT(21, 21),
            BAG2_COPY_OUT(32, 32), BAG2_COPY_OUT(24, 24), BAG2_COPY_OUT(23, 23),
            BAG2_COPY_OUT(0, 0), BAG2_COPY_OUT(12, 12), BAG2_COPY_OUT(13, 13),
            BAG2_COPY_OUT(31, 31),
        },
        .prims06 = {
            {{0, 9, 7, 25}, {9, 7, 25}, {0, 0}},
            {{0, 4, 26, 28}, {4, 26, 28}, {0, 0}},
            {{0, 27, 13, 31}, {27, 13, 31}, {0, 0}},
            {{0, 19, 29, 31}, {19, 29, 31}, {0, 0}},
            {{0, 31, 21, 19}, {31, 21, 19}, {0, 0}},
            {{0, 6, 0, 12}, {6, 0, 12}, {0, 0}},
            {{0, 5, 2, 14}, {5, 2, 14}, {0, 0}},
            {{0, 9, 3, 8}, {9, 3, 8}, {0, 0}},
            {{0, 29, 27, 31}, {29, 27, 31}, {0, 0}},
            {{0, 7, 6, 10}, {7, 6, 10}, {0, 0}},
            {{0, 32, 24, 28}, {32, 24, 28}, {0, 0}},
            {{0, 6, 7, 8}, {6, 7, 8}, {0, 0}},
            {{0, 6, 12, 13}, {6, 12, 13}, {0, 0}},
            {{0, 4, 28, 24}, {4, 28, 24}, {0, 0}},
            {{0, 13, 27, 10}, {13, 27, 10}, {0, 0}},
            {{0, 14, 4, 24}, {14, 4, 24}, {0, 0}},
            {{0, 1, 22, 18}, {1, 22, 18}, {0, 0}},
            {{0, 23, 0, 14}, {23, 0, 14}, {0, 0}},
            {{0, 29, 22, 1}, {29, 22, 1}, {0, 0}},
            {{0, 26, 2, 11}, {26, 2, 11}, {0, 0}},
            {{0, 4, 14, 2}, {4, 14, 2}, {0, 0}},
            {{0, 2, 5, 11}, {2, 5, 11}, {0, 0}},
            {{0, 5, 20, 11}, {5, 20, 11}, {0, 0}},
            {{0, 17, 15, 5}, {17, 15, 5}, {0, 0}},
            {{0, 16, 18, 20}, {16, 18, 20}, {0, 0}},
            {{0, 14, 17, 5}, {14, 17, 5}, {0, 0}},
            {{0, 17, 14, 0}, {17, 14, 0}, {0, 0}},
            {{0, 8, 15, 17}, {8, 15, 17}, {0, 0}},
            {{0, 10, 25, 7}, {10, 25, 7}, {0, 0}},
            {{0, 3, 1, 16}, {3, 1, 16}, {0, 0}},
            {{0, 2, 26, 4}, {2, 26, 4}, {0, 0}},
            {{0, 0, 6, 17}, {0, 6, 17}, {0, 0}},
            {{0, 27, 25, 10}, {27, 25, 10}, {0, 0}},
            {{0, 1, 18, 16}, {1, 18, 16}, {0, 0}},
            {{0, 22, 29, 19}, {22, 29, 19}, {0, 0}},
            {{0, 13, 10, 6}, {13, 10, 6}, {0, 0}},
            {{0, 32, 28, 30}, {32, 28, 30}, {0, 0}},
            {{0, 18, 22, 30}, {18, 22, 30}, {0, 0}},
            {{0, 19, 21, 32}, {19, 21, 32}, {0, 0}},
            {{0, 19, 32, 30}, {19, 32, 30}, {0, 0}},
            {{0, 9, 8, 7}, {9, 8, 7}, {0, 0}},
            {{0, 19, 30, 22}, {19, 30, 22}, {0, 0}},
            {{0, 8, 17, 6}, {8, 17, 6}, {0, 0}},
            {{0, 24, 23, 14}, {24, 23, 14}, {0, 0}},
        },
        .prims07 = {
            {{15, 8, 3, 16}, {16, 3, 8, 15}},
            {{15, 16, 20, 5}, {5, 20, 16, 15}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 23236, 0}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 8, .normal_base = 33, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 8, .copy_in_count = 8,
            .prim_count = {[6] = 12, [7] = 2},
            .bbox = {
                {-2501, -1684, -1450, 0}, {2501, 1431, 2105, 0}, {-2963, -1684, 256, 0},
                {-1020, -1684, -2811, 0}, {695, -1684, 2574, 0}, {-2963, 1431, 256, 0},
            },
        },
        .vertices = {
            {0, 1381, -1082, 0}, {-2501, 1246, -474, 0}, {-1627, 808, 1103, 0}, {0, 556, 2106, 0},
            {-1322, 1431, -1328, 0}, {2501, 1246, -474, 0}, {1627, 808, 1103, 0},
            {1322, 1431, -1328, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 8}, {
            {0, 419, -7361, 0}, {-7001, -1488, -1770, 0}, {-5412, -1174, 4867, 0},
            {0, -1474, 7224, 0}, {-1106, -185, -7287, 0}, {7001, -1488, -1770, 0},
            {5412, -1174, 4867, 0}, {1106, -185, -7287, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 259), BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(5, 261),
            BAG2_COPY_OUT(7, 263), BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(4, 260),
            BAG2_COPY_OUT(1, 257), BAG2_COPY_OUT(2, 258),
        },
        .copy_in = {
            BAG2_COPY_IN(13, 8), BAG2_COPY_IN(31, 9), BAG2_COPY_IN(12, 10), BAG2_COPY_IN(0, 11),
            BAG2_COPY_IN(21, 12), BAG2_COPY_IN(24, 13), BAG2_COPY_IN(32, 14), BAG2_COPY_IN(23, 15),
        },
        .prims06 = {
            {{0, 9, 8, 1}, {31, 13, 34}, {0, 0}},
            {{0, 10, 1, 8}, {12, 34, 13}, {0, 0}},
            {{0, 12, 9, 3}, {21, 31, 36}, {0, 0}},
            {{0, 15, 5, 7}, {23, 38, 40}, {0, 0}},
            {{0, 9, 1, 2}, {31, 34, 35}, {0, 0}},
            {{0, 9, 2, 3}, {31, 35, 36}, {0, 0}},
            {{0, 4, 1, 10}, {37, 34, 12}, {0, 0}},
            {{0, 3, 6, 14}, {36, 39, 32}, {0, 0}},
            {{0, 3, 14, 12}, {36, 32, 21}, {0, 0}},
            {{0, 6, 5, 14}, {39, 38, 32}, {0, 0}},
            {{0, 5, 13, 14}, {38, 24, 32}, {0, 0}},
            {{0, 13, 5, 15}, {24, 38, 23}, {0, 0}},
        },
        .prims07 = {
            {{15, 7, 0, 11}, {0, 33, 40, 23}},
            {{10, 11, 0, 4}, {37, 33, 0, 12}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3132, 414}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 13, .normal_base = 41, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 16, [7] = 5},
            .bbox = {
                {-1222, -8014, -1573, 0}, {1761, 775, 1442, 0}, {-1294, -8014, -1495, 0},
                {1679, -8014, -1641, 0}, {-1147, -8014, 1486, 0}, {-1294, 775, -1495, 0},
            },
        },
        .vertices = {
            {749, -7682, 1105, 0}, {1202, -8015, -1, 0}, {1485, -7171, 21, 0},
            {-35, -7682, 1105, 0}, {-429, -3543, 1326, 0}, {-488, -8015, -1, 0},
            {1031, -3061, 1371, 0}, {-1160, -3283, -59, 0}, {-771, -7171, 21, 0},
            {301, -2298, -1574, 0}, {-207, -6986, -828, 0}, {921, -6986, -828, 0},
            {1761, -2317, 30, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 13}, {
            {4830, -1180, 5444, 0}, {6972, -2326, -581, 0}, {7213, -1392, -622, 0},
            {-4853, -1253, 5407, 0}, {-4238, -462, 6015, 0}, {-6972, -2326, -581, 0},
            {3656, 241, 6398, 0}, {-7229, -1176, -850, 0}, {-7179, -1528, -695, 0},
            {190, -891, -7316, 0}, {-4112, -1234, -5994, 0}, {4199, -1153, -5949, 0},
            {7370, 24, -183, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(0, 512), BAG2_COPY_OUT(1, 513),
            BAG2_COPY_OUT(11, 523), BAG2_COPY_OUT(10, 522), BAG2_COPY_OUT(5, 517),
        },
        .copy_in = {
            BAG2_COPY_IN(26, 13), BAG2_COPY_IN(11, 14), BAG2_COPY_IN(20, 15), BAG2_COPY_IN(18, 16),
            BAG2_COPY_IN(30, 17), BAG2_COPY_IN(28, 18),
        },
        .prims06 = {
            {{0, 1, 2, 11}, {42, 43, 52}, {0, 0}},
            {{0, 5, 8, 3}, {46, 49, 44}, {0, 0}},
            {{0, 16, 17, 4}, {18, 30, 45}, {0, 0}},
            {{0, 14, 15, 9}, {11, 20, 50}, {0, 0}},
            {{0, 17, 18, 6}, {30, 28, 47}, {0, 0}},
            {{0, 12, 6, 18}, {53, 47, 28}, {0, 0}},
            {{0, 18, 13, 12}, {28, 26, 53}, {0, 0}},
            {{0, 13, 14, 9}, {26, 11, 50}, {0, 0}},
            {{0, 6, 4, 17}, {47, 45, 30}, {0, 0}},
            {{0, 4, 7, 16}, {45, 48, 18}, {0, 0}},
            {{0, 7, 9, 15}, {48, 50, 20}, {0, 0}},
            {{0, 0, 2, 1}, {41, 43, 42}, {0, 0}},
            {{0, 15, 16, 7}, {20, 18, 48}, {0, 0}},
            {{0, 10, 8, 5}, {51, 49, 46}, {0, 0}},
            {{0, 9, 10, 11}, {50, 51, 52}, {0, 0}},
            {{0, 9, 12, 13}, {50, 53, 26}, {0, 0}},
        },
        .prims07 = {
            {{8, 10, 9, 7}, {48, 50, 51, 49}},
            {{11, 2, 12, 9}, {50, 53, 43, 52}},
            {{8, 7, 4, 3}, {44, 45, 48, 49}},
            {{3, 4, 6, 0}, {41, 47, 45, 44}},
            {{0, 6, 12, 2}, {43, 53, 47, 41}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1536, -196, -192}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 13, .normal_base = 54, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 16, [7] = 5},
            .bbox = {
                {-1222, -8014, -1442, 0}, {1761, 775, 1573, 0}, {-1294, -8014, 1495, 0},
                {-1147, -8014, -1486, 0}, {1679, -8014, 1641, 0}, {-1294, 775, 1495, 0},
            },
        },
        .vertices = {
            {749, -7682, -1105, 0}, {1202, -8015, 1, 0}, {1485, -7171, -21, 0},
            {-35, -7682, -1105, 0}, {-429, -3543, -1326, 0}, {-488, -8015, 1, 0},
            {1031, -3061, -1371, 0}, {-1160, -3283, 59, 0}, {-771, -7171, -21, 0},
            {301, -2298, 1574, 0}, {-207, -6986, 828, 0}, {921, -6986, 828, 0},
            {1761, -2317, -30, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 13}, {
            {4830, -1180, -5444, 0}, {6972, -2326, 581, 0}, {7213, -1392, 622, 0},
            {-4853, -1253, -5407, 0}, {-4238, -462, -6015, 0}, {-6972, -2326, 581, 0},
            {3656, 241, -6398, 0}, {-7229, -1176, 850, 0}, {-7179, -1528, 695, 0},
            {190, -891, 7316, 0}, {-4112, -1234, 5994, 0}, {4199, -1153, 5949, 0},
            {7370, 24, 183, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(0, 768), BAG2_COPY_OUT(1, 769),
            BAG2_COPY_OUT(11, 779), BAG2_COPY_OUT(10, 778), BAG2_COPY_OUT(5, 773),
        },
        .copy_in = {
            BAG2_COPY_IN(25, 13), BAG2_COPY_IN(9, 14), BAG2_COPY_IN(3, 15), BAG2_COPY_IN(1, 16),
            BAG2_COPY_IN(29, 17), BAG2_COPY_IN(27, 18),
        },
        .prims06 = {
            {{0, 11, 2, 1}, {65, 56, 55}, {0, 0}},
            {{0, 3, 8, 5}, {57, 62, 59}, {0, 0}},
            {{0, 4, 17, 16}, {58, 29, 1}, {0, 0}},
            {{0, 9, 15, 14}, {63, 3, 9}, {0, 0}},
            {{0, 6, 18, 17}, {60, 27, 29}, {0, 0}},
            {{0, 18, 6, 12}, {27, 60, 66}, {0, 0}},
            {{0, 12, 13, 18}, {66, 25, 27}, {0, 0}},
            {{0, 9, 14, 13}, {63, 9, 25}, {0, 0}},
            {{0, 17, 4, 6}, {29, 58, 60}, {0, 0}},
            {{0, 16, 7, 4}, {1, 61, 58}, {0, 0}},
            {{0, 15, 9, 7}, {3, 63, 61}, {0, 0}},
            {{0, 1, 2, 0}, {55, 56, 54}, {0, 0}},
            {{0, 7, 16, 15}, {61, 1, 3}, {0, 0}},
            {{0, 5, 8, 10}, {59, 62, 64}, {0, 0}},
            {{0, 11, 10, 9}, {65, 64, 63}, {0, 0}},
            {{0, 13, 12, 9}, {25, 66, 63}, {0, 0}},
        },
        .prims07 = {
            {{8, 7, 9, 10}, {64, 63, 61, 62}},
            {{11, 9, 12, 2}, {56, 66, 63, 65}},
            {{8, 3, 4, 7}, {61, 58, 57, 62}},
            {{3, 0, 6, 4}, {58, 60, 54, 57}},
            {{0, 2, 12, 6}, {60, 66, 56, 54}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1536, -196, -192}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 67, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 12, [7] = 10},
            .bbox = {
                {-1447, -10463, -1241, 0}, {1341, 693, 1948, 0}, {-1784, -10463, -716, 0},
                {643, -10463, -1653, 0}, {-575, -10463, 2419, 0}, {-1784, 693, -716, 0},
            },
        },
        .vertices = {
            {-511, -2225, -932, 0}, {830, -10463, 1, 0}, {389, -10463, 1520, 0},
            {645, -4495, -845, 0}, {-494, -10463, 1519, 0}, {-936, -10463, 1, 0},
            {-750, -4495, -845, 0}, {406, -2225, -932, 0}, {-494, -10463, -789, 0},
            {-425, -444, -1242, 0}, {389, -10463, -789, 0}, {319, -444, -1242, 0},
            {1342, -4037, 158, 0}, {645, -3579, 1949, 0}, {-750, -3579, 1949, 0},
            {-1447, -4037, 158, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 16}, {
            {-4385, -109, -5926, 0}, {7314, -479, -793, 0}, {4239, -591, 6003, 0},
            {3458, -70, -6511, 0}, {-4242, -591, 6001, 0}, {-7314, -479, -792, 0},
            {-3458, -70, -6511, 0}, {4385, -109, -5926, 0}, {-3580, -243, -6441, 0},
            {-4231, 400, -6025, 0}, {3580, -243, -6441, 0}, {4231, 400, -6025, 0},
            {7177, 325, -1656, 0}, {5194, 663, 5191, 0}, {-5194, 663, 5190, 0},
            {-7177, 325, -1656, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 1034), BAG2_COPY_OUT(1, 1025), BAG2_COPY_OUT(2, 1026),
            BAG2_COPY_OUT(4, 1028), BAG2_COPY_OUT(5, 1029), BAG2_COPY_OUT(8, 1032),
        },
        .copy_in = {
            BAG2_COPY_IN(768, 16), BAG2_COPY_IN(771, 17), BAG2_COPY_IN(773, 18),
            BAG2_COPY_IN(779, 19), BAG2_COPY_IN(778, 20), BAG2_COPY_IN(769, 21),
        },
        .prims06 = {
            {{0, 0, 18, 15}, {67, 59, 82}, {0, 0}},
            {{0, 12, 21, 7}, {79, 55, 74}, {0, 0}},
            {{0, 14, 15, 18}, {81, 82, 59}, {0, 0}},
            {{0, 13, 19, 21}, {80, 65, 55}, {0, 0}},
            {{0, 7, 3, 12}, {74, 70, 79}, {0, 0}},
            {{0, 21, 12, 13}, {55, 79, 80}, {0, 0}},
            {{0, 0, 9, 18}, {67, 76, 59}, {0, 0}},
            {{0, 21, 11, 7}, {55, 78, 74}, {0, 0}},
            {{0, 18, 20, 14}, {59, 64, 81}, {0, 0}},
            {{0, 15, 6, 0}, {82, 73, 67}, {0, 0}},
            {{0, 18, 9, 17}, {59, 76, 57}, {0, 0}},
            {{0, 16, 11, 21}, {54, 78, 55}, {0, 0}},
        },
        .prims07 = {
            {{9, 11, 16, 17}, {57, 54, 78, 76}},
            {{1, 2, 13, 12}, {79, 80, 69, 68}},
            {{8, 10, 3, 6}, {73, 70, 77, 75}},
            {{5, 15, 14, 4}, {71, 81, 82, 72}},
            {{8, 6, 15, 5}, {72, 82, 73, 75}},
            {{10, 1, 12, 3}, {70, 79, 68, 77}},
            {{2, 4, 14, 13}, {80, 81, 71, 69}},
            {{19, 13, 14, 20}, {64, 81, 80, 65}},
            {{7, 0, 6, 3}, {70, 73, 67, 74}},
            {{9, 0, 7, 11}, {78, 74, 67, 76}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {410, -7680, 0}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 83, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 40, [7] = 1},
            .bbox = {
                {-1766, -4790, -10438, 0}, {2763, 32, 2102, 0}, {-1766, -4790, -10438, 0},
                {2763, -4790, -10438, 0}, {-1766, -4790, 2102, 0}, {-1766, 32, -10438, 0},
            },
        },
        .vertices = {
            {297, -1655, -6949, 0}, {-1295, -2109, -9328, 0}, {-1767, -3630, -7962, 0},
            {-1385, -3504, -10125, 0}, {1958, -3526, -9836, 0}, {1967, -2126, -9121, 0},
            {1585, -2106, -3342, 0}, {542, -3508, -10439, 0}, {2608, -2724, -4923, 0},
            {2764, -3613, -7869, 0}, {-942, -4791, 1035, 0}, {1606, -4791, 1071, 0},
            {-1132, -4700, -8993, 0}, {1855, -4700, -8766, 0}, {-1725, -2759, -4938, 0},
            {183, -2735, 2103, 0}, {231, -2130, -5017, 0}, {-1057, -2234, 1412, 0},
            {1522, -2241, 1412, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 19}, {
            {-135, 7340, 676, 0}, {-3839, 5495, -3069, 0}, {-7283, -1032, -506, 0},
            {-5448, -1037, -4858, 0}, {5322, -1016, -5000, 0}, {3899, 5372, -3209, 0},
            {4709, 5453, -1563, 0}, {800, -930, -7270, 0}, {5420, 4980, 421, 0},
            {7213, -1024, -1130, 0}, {-5474, -3846, 3099, 0}, {5278, -3903, 3357, 0},
            {-3287, -6037, -2668, 0}, {3293, -5965, -2818, 0}, {-6176, 4009, -371, 0},
            {-130, 254, 7367, 0}, {606, 7158, -1660, 0}, {-6340, 871, 3660, 0},
            {6136, 2465, 3260, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1032, 19), BAG2_COPY_IN(1029, 20), BAG2_COPY_IN(1034, 21),
            BAG2_COPY_IN(1025, 22), BAG2_COPY_IN(1026, 23), BAG2_COPY_IN(1028, 24),
        },
        .prims06 = {
            {{0, 9, 4, 13}, {92, 87, 96}, {0, 0}},
            {{0, 9, 5, 4}, {92, 88, 87}, {0, 0}},
            {{0, 14, 2, 1}, {97, 85, 84}, {0, 0}},
            {{0, 5, 1, 7}, {88, 84, 90}, {0, 0}},
            {{0, 10, 12, 2}, {93, 95, 85}, {0, 0}},
            {{0, 2, 12, 3}, {85, 95, 86}, {0, 0}},
            {{0, 23, 18, 15}, {69, 101, 98}, {0, 0}},
            {{0, 2, 3, 1}, {85, 86, 84}, {0, 0}},
            {{0, 15, 17, 24}, {98, 100, 71}, {0, 0}},
            {{0, 24, 17, 20}, {71, 100, 72}, {0, 0}},
            {{0, 17, 15, 10}, {100, 98, 93}, {0, 0}},
            {{0, 20, 17, 14}, {72, 100, 97}, {0, 0}},
            {{0, 16, 8, 6}, {99, 91, 89}, {0, 0}},
            {{0, 13, 4, 7}, {96, 87, 90}, {0, 0}},
            {{0, 7, 4, 5}, {90, 87, 88}, {0, 0}},
            {{0, 15, 11, 10}, {98, 94, 93}, {0, 0}},
            {{0, 15, 18, 11}, {98, 101, 94}, {0, 0}},
            {{0, 24, 23, 15}, {71, 69, 98}, {0, 0}},
            {{0, 22, 21, 6}, {68, 77, 89}, {0, 0}},
            {{0, 11, 18, 8}, {94, 101, 91}, {0, 0}},
            {{0, 12, 13, 7}, {95, 96, 90}, {0, 0}},
            {{0, 14, 16, 19}, {97, 99, 75}, {0, 0}},
            {{0, 11, 9, 13}, {94, 92, 96}, {0, 0}},
            {{0, 8, 9, 11}, {91, 92, 94}, {0, 0}},
            {{0, 5, 0, 1}, {88, 83, 84}, {0, 0}},
            {{0, 8, 0, 5}, {91, 83, 88}, {0, 0}},
            {{0, 8, 16, 0}, {91, 99, 83}, {0, 0}},
            {{0, 16, 14, 0}, {99, 97, 83}, {0, 0}},
            {{0, 7, 3, 12}, {90, 86, 95}, {0, 0}},
            {{0, 5, 9, 8}, {88, 92, 91}, {0, 0}},
            {{0, 1, 3, 7}, {84, 86, 90}, {0, 0}},
            {{0, 6, 8, 18}, {89, 91, 101}, {0, 0}},
            {{0, 14, 17, 10}, {97, 100, 93}, {0, 0}},
            {{0, 21, 16, 6}, {77, 99, 89}, {0, 0}},
            {{0, 22, 18, 23}, {68, 101, 69}, {0, 0}},
            {{0, 19, 16, 21}, {75, 99, 77}, {0, 0}},
            {{0, 0, 14, 1}, {83, 97, 84}, {0, 0}},
            {{0, 2, 14, 10}, {85, 97, 93}, {0, 0}},
            {{0, 6, 18, 22}, {89, 101, 68}, {0, 0}},
            {{0, 14, 19, 20}, {97, 75, 72}, {0, 0}},
        },
        .prims07 = {
            {{11, 13, 12, 10}, {93, 95, 96, 94}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-64, -10496, 448}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 102, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 12, [7] = 10},
            .bbox = {
                {-1447, -10463, -1948, 0}, {1341, 693, 1241, 0}, {-1784, -10463, 716, 0},
                {-575, -10463, -2419, 0}, {643, -10463, 1653, 0}, {-1784, 693, 716, 0},
            },
        },
        .vertices = {
            {-511, -2225, 932, 0}, {830, -10463, -1, 0}, {389, -10463, -1520, 0},
            {645, -4495, 845, 0}, {-494, -10463, -1519, 0}, {-936, -10463, -1, 0},
            {-750, -4495, 845, 0}, {406, -2225, 932, 0}, {-494, -10463, 789, 0},
            {-425, -444, 1242, 0}, {389, -10463, 789, 0}, {319, -444, 1242, 0},
            {1342, -4037, -158, 0}, {645, -3579, -1949, 0}, {-750, -3579, -1949, 0},
            {-1447, -4037, -158, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 16}, {
            {-4450, -94, 5878, 0}, {7315, -479, 790, 0}, {4296, -591, -5963, 0},
            {3490, -70, 6494, 0}, {-4299, -591, -5961, 0}, {-7315, -479, 789, 0},
            {-3490, -70, 6494, 0}, {4450, -94, 5878, 0}, {-3615, -244, 6421, 0},
            {-4441, 354, 5874, 0}, {3615, -244, 6421, 0}, {4441, 354, 5874, 0},
            {7175, 318, 1667, 0}, {5296, 628, -5091, 0}, {-5297, 628, -5090, 0},
            {-7175, 318, 1667, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 1546), BAG2_COPY_OUT(1, 1537), BAG2_COPY_OUT(2, 1538),
            BAG2_COPY_OUT(4, 1540), BAG2_COPY_OUT(5, 1541), BAG2_COPY_OUT(8, 1544),
        },
        .copy_in = {
            BAG2_COPY_IN(512, 16), BAG2_COPY_IN(515, 17), BAG2_COPY_IN(517, 18),
            BAG2_COPY_IN(523, 19), BAG2_COPY_IN(522, 20), BAG2_COPY_IN(513, 21),
        },
        .prims06 = {
            {{0, 15, 18, 0}, {117, 46, 102}, {0, 0}},
            {{0, 7, 21, 12}, {109, 42, 114}, {0, 0}},
            {{0, 18, 15, 14}, {46, 117, 116}, {0, 0}},
            {{0, 21, 19, 13}, {42, 52, 115}, {0, 0}},
            {{0, 12, 3, 7}, {114, 105, 109}, {0, 0}},
            {{0, 13, 12, 21}, {115, 114, 42}, {0, 0}},
            {{0, 18, 9, 0}, {46, 111, 102}, {0, 0}},
            {{0, 7, 11, 21}, {109, 113, 42}, {0, 0}},
            {{0, 14, 20, 18}, {116, 51, 46}, {0, 0}},
            {{0, 0, 6, 15}, {102, 108, 117}, {0, 0}},
            {{0, 17, 9, 18}, {44, 111, 46}, {0, 0}},
            {{0, 21, 11, 16}, {42, 113, 41}, {0, 0}},
        },
        .prims07 = {
            {{9, 17, 16, 11}, {113, 41, 44, 111}},
            {{1, 12, 13, 2}, {104, 115, 114, 103}},
            {{8, 6, 3, 10}, {112, 105, 108, 110}},
            {{5, 4, 14, 15}, {117, 116, 106, 107}},
            {{8, 5, 15, 6}, {108, 117, 107, 110}},
            {{10, 3, 12, 1}, {103, 114, 105, 112}},
            {{2, 13, 14, 4}, {106, 116, 115, 104}},
            {{19, 20, 14, 13}, {115, 116, 51, 52}},
            {{7, 3, 6, 0}, {102, 108, 105, 109}},
            {{9, 11, 7, 0}, {102, 109, 113, 111}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {410, -7680, 0}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 118, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 40, [7] = 1},
            .bbox = {
                {-1766, -4790, -2102, 0}, {2763, 32, 10438, 0}, {-1766, -4790, -2102, 0},
                {2763, -4790, -2102, 0}, {-1766, -4790, 10438, 0}, {-1766, 32, -2102, 0},
            },
        },
        .vertices = {
            {297, -1655, 6949, 0}, {-1295, -2109, 9328, 0}, {-1767, -3630, 7962, 0},
            {-1385, -3504, 10125, 0}, {1958, -3526, 9836, 0}, {1967, -2126, 9121, 0},
            {1585, -2106, 3342, 0}, {542, -3508, 10439, 0}, {2608, -2724, 4923, 0},
            {2764, -3613, 7869, 0}, {-942, -4791, -1035, 0}, {1606, -4791, -1071, 0},
            {-1132, -4700, 8993, 0}, {1855, -4700, 8766, 0}, {-1725, -2759, 4938, 0},
            {183, -2735, -2103, 0}, {231, -2130, 5017, 0}, {-1057, -2234, -1412, 0},
            {1522, -2241, -1412, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 19}, {
            {-135, 7340, -676, 0}, {-3839, 5495, 3069, 0}, {-7283, -1032, 506, 0},
            {-5448, -1037, 4858, 0}, {5322, -1016, 5000, 0}, {3899, 5372, 3209, 0},
            {4709, 5453, 1563, 0}, {800, -930, 7270, 0}, {5420, 4980, -421, 0},
            {7213, -1024, 1130, 0}, {-5474, -3846, -3099, 0}, {5278, -3903, -3357, 0},
            {-3287, -6036, 2668, 0}, {3293, -5965, 2818, 0}, {-6176, 4009, 371, 0},
            {-130, 254, -7367, 0}, {606, 7158, 1660, 0}, {-6340, 871, -3660, 0},
            {6136, 2465, -3260, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1544, 19), BAG2_COPY_IN(1541, 20), BAG2_COPY_IN(1546, 21),
            BAG2_COPY_IN(1537, 22), BAG2_COPY_IN(1538, 23), BAG2_COPY_IN(1540, 24),
        },
        .prims06 = {
            {{0, 13, 4, 9}, {131, 122, 127}, {0, 0}},
            {{0, 4, 5, 9}, {122, 123, 127}, {0, 0}},
            {{0, 1, 2, 14}, {119, 120, 132}, {0, 0}},
            {{0, 7, 1, 5}, {125, 119, 123}, {0, 0}},
            {{0, 2, 12, 10}, {120, 130, 128}, {0, 0}},
            {{0, 3, 12, 2}, {121, 130, 120}, {0, 0}},
            {{0, 15, 18, 23}, {133, 136, 104}, {0, 0}},
            {{0, 1, 3, 2}, {119, 121, 120}, {0, 0}},
            {{0, 24, 17, 15}, {106, 135, 133}, {0, 0}},
            {{0, 20, 17, 24}, {107, 135, 106}, {0, 0}},
            {{0, 10, 15, 17}, {128, 133, 135}, {0, 0}},
            {{0, 14, 17, 20}, {132, 135, 107}, {0, 0}},
            {{0, 6, 8, 16}, {124, 126, 134}, {0, 0}},
            {{0, 7, 4, 13}, {125, 122, 131}, {0, 0}},
            {{0, 5, 4, 7}, {123, 122, 125}, {0, 0}},
            {{0, 10, 11, 15}, {128, 129, 133}, {0, 0}},
            {{0, 11, 18, 15}, {129, 136, 133}, {0, 0}},
            {{0, 15, 23, 24}, {133, 104, 106}, {0, 0}},
            {{0, 6, 21, 22}, {124, 112, 103}, {0, 0}},
            {{0, 8, 18, 11}, {126, 136, 129}, {0, 0}},
            {{0, 7, 13, 12}, {125, 131, 130}, {0, 0}},
            {{0, 19, 16, 14}, {110, 134, 132}, {0, 0}},
            {{0, 13, 9, 11}, {131, 127, 129}, {0, 0}},
            {{0, 11, 9, 8}, {129, 127, 126}, {0, 0}},
            {{0, 1, 0, 5}, {119, 118, 123}, {0, 0}},
            {{0, 5, 0, 8}, {123, 118, 126}, {0, 0}},
            {{0, 0, 16, 8}, {118, 134, 126}, {0, 0}},
            {{0, 0, 14, 16}, {118, 132, 134}, {0, 0}},
            {{0, 12, 3, 7}, {130, 121, 125}, {0, 0}},
            {{0, 8, 9, 5}, {126, 127, 123}, {0, 0}},
            {{0, 7, 3, 1}, {125, 121, 119}, {0, 0}},
            {{0, 18, 8, 6}, {136, 126, 124}, {0, 0}},
            {{0, 10, 17, 14}, {128, 135, 132}, {0, 0}},
            {{0, 6, 16, 21}, {124, 134, 112}, {0, 0}},
            {{0, 23, 18, 22}, {104, 136, 103}, {0, 0}},
            {{0, 21, 16, 19}, {112, 134, 110}, {0, 0}},
            {{0, 1, 14, 0}, {119, 132, 118}, {0, 0}},
            {{0, 10, 14, 2}, {128, 132, 120}, {0, 0}},
            {{0, 22, 18, 6}, {103, 136, 124}, {0, 0}},
            {{0, 20, 19, 14}, {107, 110, 132}, {0, 0}},
        },
        .prims07 = {
            {{11, 10, 12, 13}, {131, 130, 128, 129}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-64, -10496, -448}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 9, .normal_base = 137, .group_count_a = 0, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 0,
            .prim_count = {[6] = 4, [12] = 2},
            .bbox = {
                {-405, -1152, -1816, 0}, {405, 1339, 2117, 0}, {-405, -1152, -1816, 0},
                {405, -1152, -1816, 0}, {-405, -1152, 2117, 0}, {-405, 1339, -1816, 0},
            },
        },
        .vertices = {
            {0, 799, 1318, 0}, {256, 1068, -1816, 0}, {0, 1339, 969, 0}, {0, 1338, -1619, 0},
            {0, -198, 2118, 0}, {0, -1152, -1645, 0}, {-405, 933, 1443, 0}, {-256, 1068, -1816, 0},
            {405, 933, 1443, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 7}, {
            {0, 4313, 5980, 0}, {-4466, 62, -5866, 0}, {0, 4002, 6192, 0}, {0, 77, -7372, 0},
            {2983, 3944, 5468, 0}, {4466, 62, -5866, 0}, {-2983, 3944, 5468, 0},
        } },
        .group1 = { {{51, 51, 51, 3}, 4}, {
            {0, 4313, 5980, 0}, {0, 4613, 5751, 0}, {2983, 3944, 5468, 0}, {-2983, 3944, 5468, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 2050), BAG2_COPY_OUT(8, 2056), BAG2_COPY_OUT(4, 2052),
            BAG2_COPY_OUT(6, 2054), BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(7, 2055),
            BAG2_COPY_OUT(5, 2053), BAG2_COPY_OUT(1, 2049),
        },
        .prims06 = {
            {{0, 2, 8, 0}, {139, 143, 137}, {0, 0}},
            {{0, 0, 6, 2}, {137, 141, 139}, {0, 0}},
            {{0, 5, 3, 7}, {140, 140, 142}, {0, 0}},
            {{0, 1, 3, 5}, {138, 140, 140}, {0, 0}},
        },
        .prims12 = {
            {{0, 6, 0, 4}, {146, 144, 145}, {0, 0}, {{46, 31}, {53, 34}, {53, 57}}, 0x00, 0},
            {{0, 4, 0, 8}, {145, 144, 147}, {0, 0}, {{53, 57}, {53, 34}, {59, 31}}, 0x00, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4998, 138}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 25, .normal_base = 148, .group_count_a = 0, .group_count_b = 2, .copy_out_count = 11, .copy_in_count = 11,
            .prim_count = {[6] = 43, [7] = 1, [12] = 5},
            .bbox = {
                {0, -4233, -2371, 0}, {3534, 2170, 2371, 0}, {0, -4233, -2371, 0},
                {3534, -4233, -2371, 0}, {0, -4233, 2371, 0}, {0, 2170, -2371, 0},
            },
        },
        .vertices = {
            {0, -2072, -1802, 0}, {1322, 1778, 1447, 0}, {1844, 1778, -699, 0},
            {2860, -2126, 522, 0}, {1486, -1812, 1908, 0}, {1058, 2171, 867, 0},
            {3076, 1514, -169, 0}, {3535, -998, 553, 0}, {3382, 535, -533, 0}, {2923, 1672, 553, 0},
            {2018, -829, 2371, 0}, {2664, 1176, -996, 0}, {2971, -1697, -1081, 0},
            {1601, 1383, -1346, 0}, {1580, -151, -2371, 0}, {3254, -328, -1257, 0},
            {255, -2050, -1958, 0}, {1511, -2737, -978, 0}, {1911, -2221, -1422, 0},
            {3261, 1410, 1525, 0}, {920, 1847, -383, 0}, {3382, 535, 1824, 0},
            {1744, 1099, 2351, 0}, {0, -2444, -1656, 0}, {0, -1873, 1378, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 5}, {
            {-3648, -1667, -6187, 0}, {987, 5182, -5151, 0}, {1635, 1423, -7047, 0},
            {-753, -3089, -6652, 0}, {2807, -3610, -5783, 0},
        } },
        .group1 = { {{51, 51, 51, 3}, 25}, {
            {-3648, -1667, -6187, 0}, {993, 6472, 3388, 0}, {1510, 6850, -2271, 0},
            {5906, -3872, 2117, 0}, {1186, -2355, 6885, 0}, {1716, 7031, 1409, 0},
            {2147, 6091, -3557, 0}, {6779, -2830, 635, 0}, {6784, 1024, -2701, 0},
            {936, 7275, -746, 0}, {1460, -2132, 6905, 0}, {3370, 4820, -4446, 0},
            {5930, -3587, -2514, 0}, {987, 5182, -5151, 0}, {1635, 1423, -7047, 0},
            {5328, 83, -5096, 0}, {-753, -3089, -6652, 0}, {4256, -3099, -5162, 0},
            {2807, -3610, -5783, 0}, {1873, 5696, 4290, 0}, {-24, 6553, -3378, 0},
            {4159, -907, 6019, 0}, {47, 2696, 6862, 0}, {415, -2406, -6957, 0},
            {-2108, -1600, 6882, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(8, 2312), BAG2_COPY_OUT(6, 2310), BAG2_COPY_OUT(9, 2313),
            BAG2_COPY_OUT(19, 2323), BAG2_COPY_OUT(21, 2325), BAG2_COPY_OUT(7, 2311),
            BAG2_COPY_OUT(20, 2324), BAG2_COPY_OUT(5, 2309), BAG2_COPY_OUT(0, 2304),
            BAG2_COPY_OUT(23, 2327), BAG2_COPY_OUT(24, 2328),
        },
        .copy_in = {
            BAG2_COPY_IN(260, 25), BAG2_COPY_IN(257, 26), BAG2_COPY_IN(258, 27),
            BAG2_COPY_IN(2054, 28), BAG2_COPY_IN(2053, 29), BAG2_COPY_IN(2052, 30),
            BAG2_COPY_IN(2050, 31), BAG2_COPY_IN(2055, 32), BAG2_COPY_IN(2051, 33),
            BAG2_COPY_IN(259, 34), BAG2_COPY_IN(256, 35),
        },
        .prims06 = {
            {{0, 6, 9, 11}, {159, 162, 164}, {0, 0}},
            {{0, 3, 10, 21}, {156, 163, 174}, {0, 0}},
            {{0, 4, 10, 3}, {157, 163, 156}, {0, 0}},
            {{0, 16, 17, 18}, {169, 170, 171}, {0, 0}},
            {{0, 12, 17, 3}, {165, 170, 156}, {0, 0}},
            {{0, 12, 8, 15}, {165, 161, 168}, {0, 0}},
            {{0, 20, 31, 28}, {173, 139, 146}, {0, 0}},
            {{0, 13, 14, 11}, {166, 167, 164}, {0, 0}},
            {{0, 5, 20, 2}, {158, 173, 155}, {0, 0}},
            {{0, 1, 32, 33}, {154, 142, 140}, {0, 0}},
            {{0, 22, 29, 32}, {175, 140, 142}, {0, 0}},
            {{0, 8, 12, 7}, {161, 165, 160}, {0, 0}},
            {{0, 32, 1, 22}, {142, 154, 175}, {0, 0}},
            {{0, 18, 12, 15}, {171, 165, 168}, {0, 0}},
            {{0, 15, 11, 14}, {168, 164, 167}, {0, 0}},
            {{0, 28, 2, 20}, {146, 155, 173}, {0, 0}},
            {{0, 26, 3, 17}, {34, 156, 170}, {0, 0}},
            {{0, 17, 23, 34}, {170, 176, 36}, {0, 0}},
            {{0, 7, 12, 3}, {160, 165, 156}, {0, 0}},
            {{0, 16, 0, 23}, {169, 153, 176}, {0, 0}},
            {{0, 27, 17, 34}, {35, 170, 36}, {0, 0}},
            {{0, 22, 21, 10}, {175, 174, 163}, {0, 0}},
            {{0, 2, 28, 13}, {155, 146, 166}, {0, 0}},
            {{0, 4, 26, 25}, {157, 34, 37}, {0, 0}},
            {{0, 4, 24, 29}, {157, 177, 140}, {0, 0}},
            {{0, 9, 19, 1}, {162, 172, 154}, {0, 0}},
            {{0, 8, 11, 15}, {161, 164, 168}, {0, 0}},
            {{0, 18, 15, 14}, {171, 168, 167}, {0, 0}},
            {{0, 22, 1, 19}, {175, 154, 172}, {0, 0}},
            {{0, 33, 5, 1}, {140, 158, 154}, {0, 0}},
            {{0, 11, 8, 6}, {164, 161, 159}, {0, 0}},
            {{0, 5, 2, 1}, {158, 155, 154}, {0, 0}},
            {{0, 18, 17, 12}, {171, 170, 165}, {0, 0}},
            {{0, 22, 10, 29}, {175, 163, 140}, {0, 0}},
            {{0, 10, 4, 29}, {163, 157, 140}, {0, 0}},
            {{0, 16, 23, 17}, {169, 176, 170}, {0, 0}},
            {{0, 19, 21, 22}, {172, 174, 175}, {0, 0}},
            {{0, 11, 2, 13}, {164, 155, 166}, {0, 0}},
            {{0, 9, 2, 11}, {162, 155, 164}, {0, 0}},
            {{0, 1, 2, 9}, {154, 155, 162}, {0, 0}},
            {{0, 3, 21, 7}, {156, 174, 160}, {0, 0}},
            {{0, 4, 3, 26}, {157, 156, 34}, {0, 0}},
            {{0, 17, 27, 26}, {170, 35, 34}, {0, 0}},
        },
        .prims07 = {
            {{35, 24, 4, 25}, {37, 157, 177, 33}},
        },
        .prims12 = {
            {{0, 13, 28, 14}, {149, 146, 150}, {0, 0}, {{29, 25}, {47, 30}, {29, 60}}, 0x00, 0},
            {{0, 14, 30, 16}, {150, 145, 151}, {0, 0}, {{29, 60}, {53, 56}, {49, 103}}, 0x00, 0},
            {{0, 0, 16, 30}, {148, 151, 145}, {0, 0}, {{53, 104}, {49, 103}, {53, 56}}, 0x00, 0},
            {{0, 14, 28, 30}, {150, 146, 145}, {0, 0}, {{29, 60}, {47, 30}, {53, 56}}, 0x00, 0},
            {{0, 14, 16, 18}, {150, 151, 152}, {0, 0}, {{29, 60}, {49, 103}, {24, 107}}, 0x00, 0},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, -209, 0}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 22, .normal_base = 178, .group_count_a = 0, .group_count_b = 2, .copy_out_count = 8, .copy_in_count = 14,
            .prim_count = {[6] = 43, [7] = 1, [12] = 5},
            .bbox = {
                {0, -4233, -2371, 0}, {3534, 2170, 2371, 0}, {0, -4233, -2371, 0},
                {3534, -4233, -2371, 0}, {0, -4233, 2371, 0}, {0, 2170, -2371, 0},
            },
        },
        .vertices = {
            {1322, 1778, -1447, 0}, {1844, 1778, 699, 0}, {2860, -2126, -522, 0},
            {1486, -1812, -1908, 0}, {1058, 2171, -867, 0}, {3076, 1514, 169, 0},
            {3535, -998, -553, 0}, {3382, 535, 533, 0}, {2923, 1672, -553, 0},
            {2018, -829, -2371, 0}, {2664, 1176, 996, 0}, {2971, -1697, 1081, 0},
            {1601, 1383, 1346, 0}, {1580, -151, 2371, 0}, {3254, -328, 1257, 0},
            {255, -2050, 1958, 0}, {1511, -2737, 978, 0}, {1911, -2221, 1422, 0},
            {3261, 1410, -1525, 0}, {920, 1847, 383, 0}, {3382, 535, -1824, 0},
            {1744, 1099, -2351, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 22}, {
            {993, 6472, -3388, 0}, {1510, 6850, 2271, 0}, {5906, -3872, -2117, 0},
            {1186, -2355, -6885, 0}, {1716, 7031, -1409, 0}, {2147, 6091, 3557, 0},
            {6779, -2830, -635, 0}, {6784, 1024, 2701, 0}, {936, 7275, 746, 0},
            {1460, -2132, -6905, 0}, {3370, 4820, 4446, 0}, {5930, -3587, 2514, 0},
            {987, 5182, 5151, 0}, {1635, 1423, 7047, 0}, {5328, 83, 5096, 0},
            {-753, -3089, 6652, 0}, {4256, -3099, 5162, 0}, {2807, -3610, 5783, 0},
            {1873, 5696, -4290, 0}, {-24, 6553, 3378, 0}, {4159, -907, -6019, 0},
            {47, 2696, -6862, 0},
        } },
        .group1 = { {{51, 51, 51, 3}, 4}, {
            {987, 5182, 5151, 0}, {1635, 1423, 7047, 0}, {-753, -3089, 6652, 0},
            {2807, -3610, 5783, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 2567), BAG2_COPY_OUT(5, 2565), BAG2_COPY_OUT(8, 2568),
            BAG2_COPY_OUT(18, 2578), BAG2_COPY_OUT(20, 2580), BAG2_COPY_OUT(6, 2566),
            BAG2_COPY_OUT(19, 2579), BAG2_COPY_OUT(4, 2564),
        },
        .copy_in = {
            BAG2_COPY_IN(263, 22), BAG2_COPY_IN(261, 23), BAG2_COPY_IN(262, 24),
            BAG2_COPY_IN(2056, 25), BAG2_COPY_IN(2053, 26), BAG2_COPY_IN(2052, 27),
            BAG2_COPY_IN(2050, 28), BAG2_COPY_IN(2049, 29), BAG2_COPY_IN(2051, 30),
            BAG2_COPY_IN(259, 31), BAG2_COPY_IN(2327, 32), BAG2_COPY_IN(256, 33),
            BAG2_COPY_IN(2328, 34), BAG2_COPY_IN(2304, 35),
        },
        .prims06 = {
            {{0, 14, 7, 11}, {192, 185, 189}, {0, 0}},
            {{0, 25, 28, 19}, {147, 139, 197}, {0, 0}},
            {{0, 20, 9, 2}, {198, 187, 180}, {0, 0}},
            {{0, 2, 16, 11}, {180, 194, 189}, {0, 0}},
            {{0, 10, 13, 12}, {188, 191, 190}, {0, 0}},
            {{0, 2, 9, 3}, {180, 187, 181}, {0, 0}},
            {{0, 10, 8, 5}, {188, 186, 183}, {0, 0}},
            {{0, 17, 16, 15}, {195, 194, 193}, {0, 0}},
            {{0, 23, 24, 16}, {38, 39, 194}, {0, 0}},
            {{0, 23, 2, 3}, {38, 180, 181}, {0, 0}},
            {{0, 6, 20, 2}, {184, 198, 180}, {0, 0}},
            {{0, 8, 1, 0}, {186, 179, 178}, {0, 0}},
            {{0, 10, 1, 8}, {188, 179, 186}, {0, 0}},
            {{0, 12, 1, 10}, {190, 179, 188}, {0, 0}},
            {{0, 21, 20, 18}, {199, 198, 196}, {0, 0}},
            {{0, 16, 32, 15}, {194, 176, 193}, {0, 0}},
            {{0, 26, 3, 9}, {140, 181, 187}, {0, 0}},
            {{0, 26, 9, 21}, {140, 187, 199}, {0, 0}},
            {{0, 11, 16, 17}, {189, 194, 195}, {0, 0}},
            {{0, 0, 1, 4}, {178, 179, 182}, {0, 0}},
            {{0, 5, 7, 10}, {183, 185, 188}, {0, 0}},
            {{0, 0, 4, 30}, {178, 182, 140}, {0, 0}},
            {{0, 18, 0, 21}, {196, 178, 199}, {0, 0}},
            {{0, 13, 14, 17}, {191, 192, 195}, {0, 0}},
            {{0, 14, 10, 7}, {192, 188, 185}, {0, 0}},
            {{0, 0, 18, 8}, {178, 196, 186}, {0, 0}},
            {{0, 26, 34, 3}, {140, 177, 181}, {0, 0}},
            {{0, 22, 23, 3}, {40, 38, 181}, {0, 0}},
            {{0, 12, 25, 1}, {190, 147, 179}, {0, 0}},
            {{0, 9, 20, 21}, {187, 198, 199}, {0, 0}},
            {{0, 31, 16, 24}, {36, 194, 39}, {0, 0}},
            {{0, 32, 35, 15}, {176, 153, 193}, {0, 0}},
            {{0, 2, 11, 6}, {180, 189, 184}, {0, 0}},
            {{0, 31, 32, 16}, {36, 176, 194}, {0, 0}},
            {{0, 16, 2, 23}, {194, 180, 38}, {0, 0}},
            {{0, 19, 1, 25}, {197, 179, 147}, {0, 0}},
            {{0, 13, 10, 14}, {191, 188, 192}, {0, 0}},
            {{0, 14, 11, 17}, {192, 189, 195}, {0, 0}},
            {{0, 21, 0, 29}, {199, 178, 138}, {0, 0}},
            {{0, 6, 11, 7}, {184, 189, 185}, {0, 0}},
            {{0, 29, 26, 21}, {138, 140, 199}, {0, 0}},
            {{0, 30, 29, 0}, {140, 138, 178}, {0, 0}},
            {{0, 1, 19, 4}, {179, 197, 182}, {0, 0}},
        },
        .prims07 = {
            {{33, 22, 3, 34}, {177, 181, 40, 33}},
        },
        .prims12 = {
            {{0, 13, 25, 12}, {201, 147, 200}, {0, 0}, {{77, 60}, {59, 30}, {77, 25}}, 0x00, 0},
            {{0, 17, 15, 13}, {203, 202, 201}, {0, 0}, {{82, 107}, {57, 103}, {77, 60}}, 0x00, 0},
            {{0, 27, 25, 13}, {145, 147, 201}, {0, 0}, {{53, 56}, {59, 30}, {77, 60}}, 0x00, 0},
            {{0, 27, 15, 35}, {145, 202, 153}, {0, 0}, {{53, 56}, {57, 103}, {53, 104}}, 0x00, 0},
            {{0, 15, 27, 13}, {202, 145, 201}, {0, 0}, {{57, 103}, {53, 56}, {77, 60}}, 0x00, 0},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -209, 0}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 4, .normal_base = 204, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 4, .copy_in_count = 6,
            .prim_count = {[6] = 10},
            .bbox = {
                {-1270, -832, -1756, 0}, {1270, 2383, 1111, 0}, {-1613, -832, -167, 0},
                {0, -832, -1781, 0}, {0, -832, 1446, 0}, {-1613, 2383, -167, 0},
            },
        },
        .vertices = {
            {-1270, 923, -263, 0}, {0, -1, 857, 0}, {1270, 923, -263, 0}, {0, 2383, -1757, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 4}, {
            {-7287, 681, 892, 0}, {0, 2455, 6952, 0}, {7287, 681, 892, 0}, {0, 115, -7372, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 2817), BAG2_COPY_OUT(2, 2818), BAG2_COPY_OUT(3, 2819),
            BAG2_COPY_OUT(0, 2816),
        },
        .copy_in = {
            BAG2_COPY_IN(2309, 4), BAG2_COPY_IN(2324, 5), BAG2_COPY_IN(2050, 6),
            BAG2_COPY_IN(2051, 7), BAG2_COPY_IN(2564, 8), BAG2_COPY_IN(2579, 9),
        },
        .prims06 = {
            {{0, 2, 3, 8}, {206, 207, 182}, {0, 0}},
            {{0, 4, 7, 3}, {158, 140, 207}, {0, 0}},
            {{0, 4, 3, 0}, {158, 207, 204}, {0, 0}},
            {{0, 5, 0, 1}, {173, 204, 205}, {0, 0}},
            {{0, 1, 2, 9}, {205, 206, 197}, {0, 0}},
            {{0, 5, 4, 0}, {173, 158, 204}, {0, 0}},
            {{0, 1, 9, 6}, {205, 197, 139}, {0, 0}},
            {{0, 6, 5, 1}, {139, 173, 205}, {0, 0}},
            {{0, 2, 8, 9}, {206, 182, 197}, {0, 0}},
            {{0, 3, 7, 8}, {207, 140, 182}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2170, -143}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 71, .normal_base = 208, .group_count_a = 0, .group_count_b = 2, .copy_out_count = 0, .copy_in_count = 4,
            .prim_count = {[6] = 42, [7] = 44, [12] = 2, [13] = 6},
            .bbox = {
                {-4186, -1328, -3500, 0}, {4186, 16261, 6350, 0}, {-6408, -1328, 2377, 0},
                {0, -1328, -4030, 0}, {0, -1328, 8785, 0}, {-6408, 16261, 2377, 0},
            },
        },
        .vertices = {
            {-501, 13384, 1749, 0}, {0, 15924, -3304, 0}, {0, -1328, 2804, 0},
            {501, 13384, 1749, 0}, {-1267, 9318, 4863, 0}, {0, 3572, -2066, 0},
            {-1093, 146, 5503, 0}, {-1637, 6797, 5834, 0}, {-1134, 15540, -2868, 0},
            {1134, 15540, -2868, 0}, {4187, 3764, 156, 0}, {1388, -1076, 1942, 0},
            {2630, -241, 1374, 0}, {-4187, 3764, 156, 0}, {-1998, 11016, 183, 0},
            {-1388, -1076, 1942, 0}, {-2630, -241, 1374, 0}, {-4187, 4147, 4599, 0},
            {-1204, 13124, 848, 0}, {-1998, 11575, 2237, 0}, {-1388, -934, 3415, 0},
            {-2630, -1, 4165, 0}, {4187, 4147, 4599, 0}, {1204, 13124, 848, 0},
            {1998, 11575, 2237, 0}, {1388, -934, 3415, 0}, {2630, -1, 4165, 0},
            {491, 14626, -1392, 0}, {-1165, 14831, -2056, 0}, {1165, 14831, -2056, 0},
            {-577, -812, 4423, 0}, {3774, 1430, 594, 0}, {-3774, 1430, 594, 0},
            {-3774, 1816, 4596, 0}, {3774, 1816, 4596, 0}, {-491, 14626, -1392, 0},
            {0, 14241, -1729, 0}, {1998, 11016, 183, 0}, {-512, 14818, -3500, 0},
            {-512, 16262, -2237, 0}, {512, 14818, -3500, 0}, {512, 16262, -2237, 0},
            {-526, 15572, -1407, 0}, {-526, 14089, -2704, 0}, {526, 15572, -1407, 0},
            {526, 14089, -2704, 0}, {0, 12372, -582, 0}, {0, 10736, -844, 0}, {3937, 6620, 4149, 0},
            {-3937, 6260, -29, 0}, {-1569, 1999, 6237, 0}, {-3937, 6620, 4149, 0},
            {0, 6079, -2118, 0}, {3937, 6260, -29, 0}, {-3048, 9161, 3414, 0},
            {-3048, 8882, 179, 0}, {0, 8743, -1438, 0}, {-1741, 4329, 6350, 0},
            {3048, 8882, 179, 0}, {3048, 9161, 3414, 0}, {577, -812, 4423, 0}, {1093, 146, 5503, 0},
            {1569, 1999, 6237, 0}, {1741, 4329, 6350, 0}, {1637, 6797, 5834, 0},
            {1267, 9318, 4863, 0}, {831, 11802, 3391, 0}, {-831, 11802, 3391, 0},
            {0, 1999, 6237, 0}, {0, 2402, -1706, 0}, {0, 4329, 6350, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 69}, {
            {-2511, 5976, 3513, 0}, {0, 4858, -5546, 0}, {0, -7327, 821, 0}, {2511, 5976, 3513, 0},
            {-2316, 3452, 6089, 0}, {0, -1133, -7285, 0}, {-1417, -4308, 5813, 0},
            {-1813, 2099, 6831, 0}, {-6076, 2751, -3142, 0}, {6076, 2751, -3142, 0},
            {6305, -746, -3748, 0}, {2373, -6874, -1213, 0}, {4533, -5553, -1724, 0},
            {-6305, -746, -3748, 0}, {-5370, 2624, -4317, 0}, {-2373, -6874, -1213, 0},
            {-4533, -5553, -1724, 0}, {-6570, 60, 3345, 0}, {-6474, 3343, -1124, 0},
            {-6064, 3826, 1715, 0}, {-2554, -6712, 1669, 0}, {-4575, -5176, 2577, 0},
            {6570, 60, 3345, 0}, {6474, 3343, -1124, 0}, {6064, 3826, 1715, 0},
            {2554, -6712, 1669, 0}, {4575, -5176, 2577, 0}, {4844, -454, 5540, 0},
            {-6737, -1827, 2372, 0}, {6783, -1729, 2316, 0}, {-1022, -6566, 3194, 0},
            {5432, -3415, -3632, 0}, {-5432, -3415, -3632, 0}, {-6059, -2624, 3281, 0},
            {6059, -2624, 3281, 0}, {-5596, 1073, 4678, 0}, {-185, -7359, -415, 0},
            {5370, 2624, -4317, 0}, {-2944, -1404, -6612, 0}, {-2944, 6740, 513, 0},
            {2944, -1404, -6612, 0}, {2944, 6740, 513, 0}, {-2722, 2137, 6510, 0},
            {-3028, -6602, -1263, 0}, {3423, 2652, 5967, 0}, {3218, -6622, -384, 0},
            {0, 768, -7333, 0}, {0, 1554, -7207, 0}, {6400, 2066, 3021, 0}, {-6150, 1343, -3838, 0},
            {-2181, -1906, 6780, 0}, {-6400, 2066, 3021, 0}, {0, 848, -7324, 0},
            {6150, 1343, -3838, 0}, {-6124, 3272, 2481, 0}, {-5775, 2495, -3845, 0},
            {0, 1882, -7129, 0}, {5775, 2495, -3845, 0}, {6124, 3272, 2481, 0},
            {1022, -6566, 3194, 0}, {1417, -4308, 5813, 0}, {2181, -1906, 6780, 0},
            {1813, 2099, 6831, 0}, {2316, 3452, 6089, 0}, {2451, 4710, 5115, 0},
            {-2451, 4710, 5115, 0}, {0, -1795, 7151, 0}, {0, -2086, -7072, 0}, {0, 768, 7333, 0},
        } },
        .group1 = { {{51, 51, 51, 3}, 14}, {
            {-1813, 2099, 6831, 0}, {-6570, 60, 3345, 0}, {6570, 60, 3345, 0},
            {-6059, -2624, 3281, 0}, {6059, -2624, 3281, 0}, {6400, 2067, 3021, 0},
            {-2181, -1906, 6780, 0}, {-6400, 2067, 3021, 0}, {-2283, 506, 6992, 0},
            {2181, -1906, 6780, 0}, {2283, 506, 6992, 0}, {1813, 2099, 6831, 0},
            {0, -1795, 7151, 0}, {0, 768, 7333, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2817, 71), BAG2_COPY_IN(2816, 72), BAG2_COPY_IN(2818, 73),
            BAG2_COPY_IN(2819, 74),
        },
        .prims06 = {
            {{0, 32, 5, 13}, {240, 213, 221}, {0, 0}},
            {{0, 39, 8, 1}, {247, 216, 209}, {0, 0}},
            {{0, 27, 29, 45}, {235, 237, 253}, {0, 0}},
            {{0, 15, 20, 2}, {223, 228, 210}, {0, 0}},
            {{0, 2, 20, 30}, {210, 228, 238}, {0, 0}},
            {{0, 60, 25, 2}, {267, 233, 210}, {0, 0}},
            {{0, 2, 25, 11}, {210, 233, 219}, {0, 0}},
            {{0, 45, 43, 36}, {253, 251, 244}, {0, 0}},
            {{0, 1, 9, 41}, {209, 217, 249}, {0, 0}},
            {{0, 1, 41, 39}, {209, 249, 247}, {0, 0}},
            {{0, 11, 12, 73}, {219, 220, 206}, {0, 0}},
            {{0, 35, 28, 42}, {243, 236, 250}, {0, 0}},
            {{0, 2, 11, 71}, {210, 219, 205}, {0, 0}},
            {{0, 44, 29, 27}, {252, 237, 235}, {0, 0}},
            {{0, 8, 38, 1}, {216, 246, 209}, {0, 0}},
            {{0, 42, 44, 27}, {250, 252, 235}, {0, 0}},
            {{0, 0, 18, 35}, {208, 226, 243}, {0, 0}},
            {{0, 10, 74, 31}, {218, 207, 239}, {0, 0}},
            {{0, 1, 40, 9}, {209, 248, 217}, {0, 0}},
            {{0, 15, 71, 72}, {223, 205, 204}, {0, 0}},
            {{0, 23, 46, 37}, {231, 254, 245}, {0, 0}},
            {{0, 38, 40, 1}, {246, 248, 209}, {0, 0}},
            {{0, 14, 46, 18}, {222, 254, 226}, {0, 0}},
            {{0, 24, 23, 37}, {232, 231, 245}, {0, 0}},
            {{0, 71, 15, 2}, {205, 223, 210}, {0, 0}},
            {{0, 73, 71, 11}, {206, 205, 219}, {0, 0}},
            {{0, 31, 74, 73}, {239, 207, 206}, {0, 0}},
            {{0, 31, 73, 12}, {239, 206, 220}, {0, 0}},
            {{0, 16, 72, 32}, {224, 204, 240}, {0, 0}},
            {{0, 72, 74, 32}, {204, 207, 240}, {0, 0}},
            {{0, 72, 16, 15}, {204, 224, 223}, {0, 0}},
            {{0, 14, 18, 19}, {222, 226, 227}, {0, 0}},
            {{0, 47, 46, 14}, {255, 254, 222}, {0, 0}},
            {{0, 37, 46, 47}, {245, 254, 255}, {0, 0}},
            {{0, 45, 36, 27}, {253, 244, 235}, {0, 0}},
            {{0, 27, 35, 42}, {235, 243, 250}, {0, 0}},
            {{0, 2, 30, 60}, {210, 238, 267}, {0, 0}},
            {{0, 68, 62, 61}, {274, 269, 268}, {0, 0}},
            {{0, 27, 23, 3}, {235, 231, 211}, {0, 0}},
            {{0, 6, 50, 68}, {214, 258, 274}, {0, 0}},
            {{0, 61, 6, 68}, {268, 214, 274}, {0, 0}},
            {{0, 70, 7, 64}, {276, 215, 270}, {0, 0}},
        },
        .prims07 = {
            {{69, 5, 32, 74}, {207, 240, 213, 275}},
            {{52, 5, 10, 53}, {261, 218, 213, 260}},
            {{61, 62, 34, 26}, {234, 242, 269, 268}},
            {{9, 40, 45, 29}, {237, 253, 248, 217}},
            {{60, 61, 26, 25}, {233, 234, 268, 267}},
            {{20, 15, 16, 21}, {229, 224, 223, 228}},
            {{30, 20, 21, 6}, {214, 229, 228, 238}},
            {{25, 26, 12, 11}, {219, 220, 234, 233}},
            {{8, 28, 43, 38}, {246, 251, 236, 216}},
            {{8, 39, 42, 28}, {236, 250, 247, 216}},
            {{12, 26, 34, 31}, {239, 242, 234, 220}},
            {{3, 23, 24, 66}, {272, 232, 231, 211}},
            {{67, 66, 65, 4}, {212, 271, 272, 273}},
            {{40, 38, 43, 45}, {253, 251, 246, 248}},
            {{14, 19, 54, 55}, {263, 262, 227, 222}},
            {{41, 44, 42, 39}, {247, 250, 252, 249}},
            {{9, 29, 44, 41}, {249, 252, 237, 217}},
            {{69, 74, 10, 5}, {213, 218, 207, 275}},
            {{36, 35, 18, 46}, {254, 226, 243, 244}},
            {{36, 46, 23, 27}, {235, 231, 254, 244}},
            {{6, 21, 33, 50}, {258, 241, 229, 214}},
            {{16, 32, 33, 21}, {229, 241, 240, 224}},
            {{33, 32, 13, 17}, {225, 221, 240, 241}},
            {{35, 36, 43, 28}, {236, 251, 244, 243}},
            {{34, 22, 10, 31}, {239, 218, 230, 242}},
            {{53, 10, 22, 48}, {256, 230, 218, 261}},
            {{47, 14, 55, 56}, {264, 263, 222, 255}},
            {{19, 67, 4, 54}, {262, 212, 273, 227}},
            {{49, 51, 17, 13}, {221, 225, 259, 257}},
            {{52, 49, 13, 5}, {213, 221, 257, 260}},
            {{47, 56, 58, 37}, {245, 265, 264, 255}},
            {{37, 58, 59, 24}, {232, 266, 265, 245}},
            {{65, 59, 48, 64}, {270, 256, 266, 271}},
            {{55, 54, 51, 49}, {257, 259, 262, 263}},
            {{56, 55, 49, 52}, {260, 257, 263, 264}},
            {{56, 52, 53, 58}, {265, 261, 260, 264}},
            {{58, 53, 48, 59}, {266, 256, 261, 265}},
            {{24, 59, 65, 66}, {272, 271, 266, 232}},
            {{4, 7, 51, 54}, {262, 259, 215, 212}},
            {{60, 30, 6, 61}, {268, 214, 238, 267}},
            {{65, 64, 7, 4}, {212, 215, 270, 271}},
            {{0, 67, 19, 18}, {226, 227, 273, 208}},
            {{0, 3, 66, 67}, {273, 272, 211, 208}},
            {{27, 3, 0, 35}, {243, 208, 211, 235}},
        },
        .prims12 = {
            {{0, 70, 57, 7}, {290, 285, 277}, {0, 0}, {{242, 74}, {184, 73}, {187, 15}}, 0x00, 0},
            {{0, 64, 63, 70}, {288, 287, 290}, {0, 0}, {{187, 15}, {184, 73}, {242, 74}}, 0x00, 0},
        },
        .prims13 = {
            {{62, 68, 70, 63}, {287, 290, 289, 286}, {{184, 73}, {242, 74}, {242, 142}, {198, 143}}, 0x00, 0, {0, 0}},
            {{64, 48, 22, 63}, {287, 279, 282, 288}, {{184, 73}, {135, 82}, {139, 18}, {187, 15}}, 0x00, 0, {0, 0}},
            {{7, 57, 17, 51}, {284, 278, 285, 277}, {{139, 18}, {135, 82}, {184, 73}, {187, 15}}, 0x00, 0, {0, 0}},
            {{50, 33, 17, 57}, {285, 278, 280, 283}, {{184, 73}, {135, 82}, {145, 142}, {198, 143}}, 0x00, 0, {0, 0}},
            {{62, 63, 22, 34}, {281, 279, 287, 286}, {{145, 142}, {135, 82}, {184, 73}, {198, 143}}, 0x00, 0, {0, 0}},
            {{68, 50, 57, 70}, {290, 285, 283, 289}, {{242, 74}, {184, 73}, {198, 143}, {242, 142}}, 0x00, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1152, -410}, 0},
    },
    /* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 22, .normal_base = 291, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 26, [7] = 9},
            .bbox = {
                {-404, -5718, -1347, 0}, {2388, 1358, 1347, 0}, {-1223, -5718, 107, 0},
                {590, -5718, -1893, 0}, {720, -5718, 1869, 0}, {-1223, 1358, 107, 0},
            },
        },
        .vertices = {
            {1285, -4757, 951, 0}, {1563, -1884, 905, 0}, {2108, -4400, -20, 0}, {2389, 105, 0, 0},
            {1721, -5718, 0, 0}, {1550, -4043, -991, 0}, {1194, 20, -1347, 0},
            {102, -1260, -905, 0}, {433, -4043, -991, 0}, {-138, -743, -1089, 0},
            {-125, -4400, -20, 0}, {597, -4757, 951, 0}, {-49, -743, 1172, 0}, {102, -1260, 905, 0},
            {1194, 20, 1347, 0}, {1903, -2082, 0, 0}, {212, -5718, 0, 0}, {1368, -5475, -696, 0},
            {565, -5475, -696, 0}, {958, 1359, 0, 0}, {1563, -1884, -905, 0}, {-314, -1062, 0, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 22}, {
            {4224, -735, 5998, 0}, {4538, -194, 5807, 0}, {7352, -481, 275, 0}, {6932, 2511, 0, 0},
            {7093, -2000, 236, 0}, {3602, -811, -6382, 0}, {2588, 887, -6846, 0},
            {-3153, -1912, -6385, 0}, {-3638, -929, -6345, 0}, {-3435, -1464, -6357, 0},
            {-7276, -1188, 96, 0}, {-4669, -755, 5656, 0}, {-4274, -234, 6003, 0},
            {-2969, -2015, 6441, 0}, {2272, 1221, 6907, 0}, {7373, 65, 2, 0}, {-7162, -1751, 47, 0},
            {3405, -1798, -6287, 0}, {-3460, -1684, -6289, 0}, {1792, 7152, -65, 0},
            {4770, -6, -5622, 0}, {-7244, 1363, 159, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 3339), BAG2_COPY_OUT(0, 3328), BAG2_COPY_OUT(4, 3332),
            BAG2_COPY_OUT(17, 3345), BAG2_COPY_OUT(18, 3346), BAG2_COPY_OUT(16, 3344),
        },
        .copy_in = {
            BAG2_COPY_IN(2568, 22), BAG2_COPY_IN(2578, 23), BAG2_COPY_IN(2580, 24),
            BAG2_COPY_IN(2566, 25), BAG2_COPY_IN(2567, 26), BAG2_COPY_IN(2565, 27),
        },
        .prims06 = {
            {{0, 1, 15, 2}, {292, 306, 293}, {0, 0}},
            {{0, 2, 15, 20}, {293, 306, 311}, {0, 0}},
            {{0, 2, 0, 1}, {293, 291, 292}, {0, 0}},
            {{0, 20, 5, 2}, {311, 296, 293}, {0, 0}},
            {{0, 16, 10, 11}, {307, 301, 302}, {0, 0}},
            {{0, 6, 20, 15}, {297, 311, 306}, {0, 0}},
            {{0, 6, 3, 19}, {297, 294, 310}, {0, 0}},
            {{0, 15, 1, 14}, {306, 292, 305}, {0, 0}},
            {{0, 0, 2, 4}, {291, 293, 295}, {0, 0}},
            {{0, 14, 12, 26}, {305, 303, 185}, {0, 0}},
            {{0, 6, 23, 24}, {297, 196, 198}, {0, 0}},
            {{0, 13, 12, 14}, {304, 303, 305}, {0, 0}},
            {{0, 6, 9, 7}, {297, 300, 298}, {0, 0}},
            {{0, 24, 9, 6}, {198, 300, 297}, {0, 0}},
            {{0, 19, 3, 14}, {310, 294, 305}, {0, 0}},
            {{0, 14, 1, 13}, {305, 292, 304}, {0, 0}},
            {{0, 7, 20, 6}, {298, 311, 297}, {0, 0}},
            {{0, 15, 3, 6}, {306, 294, 297}, {0, 0}},
            {{0, 19, 22, 23}, {310, 186, 196}, {0, 0}},
            {{0, 9, 21, 7}, {300, 312, 298}, {0, 0}},
            {{0, 26, 27, 14}, {185, 183, 305}, {0, 0}},
            {{0, 14, 3, 15}, {305, 294, 306}, {0, 0}},
            {{0, 23, 6, 19}, {196, 297, 310}, {0, 0}},
            {{0, 19, 14, 27}, {310, 305, 183}, {0, 0}},
            {{0, 27, 22, 19}, {183, 186, 310}, {0, 0}},
            {{0, 21, 12, 13}, {312, 303, 304}, {0, 0}},
        },
        .prims07 = {
            {{21, 13, 11, 10}, {301, 302, 304, 312}},
            {{12, 21, 25, 26}, {185, 184, 312, 303}},
            {{0, 11, 13, 1}, {292, 304, 302, 291}},
            {{17, 5, 8, 18}, {309, 299, 296, 308}},
            {{5, 20, 7, 8}, {299, 298, 311, 296}},
            {{18, 8, 10, 16}, {307, 301, 299, 309}},
            {{7, 21, 10, 8}, {299, 301, 312, 298}},
            {{17, 4, 2, 5}, {296, 293, 295, 308}},
            {{9, 24, 25, 21}, {312, 184, 198, 300}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3328, 587, -553}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 313, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 16, [7] = 12},
            .bbox = {
                {-1009, -7161, -976, 0}, {1201, 1266, 951, 0}, {-1284, -7161, 438, 0},
                {-164, -7161, -1430, 0}, {356, -7161, 1422, 0}, {-1284, 1266, 438, 0},
            },
        },
        .vertices = {
            {480, -7162, -633, 0}, {448, -86, -976, 0}, {-339, -7162, -633, 0},
            {-307, -86, -976, 0}, {-749, -7162, 0, 0}, {480, -7161, 633, 0}, {481, -954, -711, 0},
            {-340, -954, -711, 0}, {1201, -2402, -4, 0}, {648, -2179, -943, 0},
            {-457, -2179, -943, 0}, {-307, -86, 653, 0}, {448, -86, 653, 0}, {325, -581, 682, 0},
            {-164, -581, 682, 0}, {-1010, -2402, -4, 0}, {-457, -2625, 935, 0},
            {648, -2625, 935, 0}, {890, -7162, 0, 0}, {-339, -7161, 633, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 20}, {
            {3572, -510, -6429, 0}, {4434, 1696, -5641, 0}, {-3578, -473, -6429, 0},
            {-4434, 1696, -5641, 0}, {-7360, -438, -45, 0}, {3618, -537, 6402, 0},
            {4558, 277, -5788, 0}, {-4579, 190, -5775, 0}, {7327, 794, 211, 0},
            {3672, 580, -6367, 0}, {-3671, 526, -6372, 0}, {-3543, -1199, 6354, 0},
            {3724, -1247, 6240, 0}, {4072, 529, 6124, 0}, {-4068, 428, 6134, 0},
            {-7336, 703, 229, 0}, {-3567, 400, 6440, 0}, {3562, 407, 6443, 0}, {7355, -515, -53, 0},
            {-3617, -498, 6406, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(19, 3603), BAG2_COPY_OUT(5, 3589), BAG2_COPY_OUT(18, 3602),
            BAG2_COPY_OUT(0, 3584), BAG2_COPY_OUT(2, 3586), BAG2_COPY_OUT(4, 3588),
        },
        .copy_in = {
            BAG2_COPY_IN(3328, 20), BAG2_COPY_IN(3345, 21), BAG2_COPY_IN(3346, 22),
            BAG2_COPY_IN(3332, 23), BAG2_COPY_IN(3339, 24), BAG2_COPY_IN(3344, 25),
        },
        .prims06 = {
            {{0, 7, 25, 15}, {320, 307, 328}, {0, 0}},
            {{0, 14, 16, 15}, {327, 329, 328}, {0, 0}},
            {{0, 23, 1, 6}, {295, 314, 319}, {0, 0}},
            {{0, 21, 1, 23}, {308, 314, 295}, {0, 0}},
            {{0, 15, 25, 14}, {328, 307, 327}, {0, 0}},
            {{0, 6, 9, 8}, {319, 322, 321}, {0, 0}},
            {{0, 23, 12, 20}, {295, 325, 291}, {0, 0}},
            {{0, 13, 23, 8}, {326, 295, 321}, {0, 0}},
            {{0, 25, 3, 22}, {307, 316, 309}, {0, 0}},
            {{0, 8, 17, 13}, {321, 330, 326}, {0, 0}},
            {{0, 24, 11, 25}, {302, 324, 307}, {0, 0}},
            {{0, 25, 11, 14}, {307, 324, 327}, {0, 0}},
            {{0, 15, 10, 7}, {328, 323, 320}, {0, 0}},
            {{0, 13, 12, 23}, {326, 325, 295}, {0, 0}},
            {{0, 7, 3, 25}, {320, 316, 307}, {0, 0}},
            {{0, 8, 23, 6}, {321, 295, 319}, {0, 0}},
        },
        .prims07 = {
            {{18, 8, 9, 0}, {313, 322, 321, 331}},
            {{3, 1, 21, 22}, {309, 308, 314, 316}},
            {{13, 14, 11, 12}, {325, 324, 327, 326}},
            {{19, 16, 17, 5}, {318, 330, 329, 332}},
            {{5, 17, 8, 18}, {331, 321, 330, 318}},
            {{0, 9, 10, 2}, {315, 323, 322, 313}},
            {{1, 3, 7, 6}, {319, 320, 316, 314}},
            {{4, 2, 10, 15}, {328, 323, 315, 317}},
            {{14, 13, 17, 16}, {329, 330, 326, 327}},
            {{19, 4, 15, 16}, {329, 328, 317, 332}},
            {{7, 10, 9, 6}, {319, 322, 323, 320}},
            {{11, 24, 20, 12}, {325, 291, 302, 324}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {896, -5632, 0}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 333, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 46},
            .bbox = {
                {-2894, -7904, -1655, 0}, {892, 7, 2072, 0}, {-2914, -7904, 938, 0},
                {-409, -7904, -1825, 0}, {-863, -7904, 2797, 0}, {-2914, 7, 938, 0},
            },
        },
        .vertices = {
            {-177, -2278, 1715, 0}, {-281, -7904, -54, 0}, {302, -7177, 1512, 0},
            {-208, -4402, 2072, 0}, {-696, -4680, 1727, 0}, {312, -7304, -1092, 0},
            {-696, -4680, -1256, 0}, {-222, -4424, -1655, 0}, {-2554, -4578, 613, 0},
            {-2364, -4335, 1438, 0}, {-2895, -4007, 917, 0}, {-1092, -1370, 1321, 0},
            {-972, -4785, 117, 0}, {-1936, -4547, 885, 0}, {-676, -2396, -1141, 0},
            {-1020, -2343, 1112, 0}, {-1571, -2217, -16, 0}, {-1009, -7306, 1555, 0},
            {-1035, -7452, -1129, 0}, {-1646, -790, 472, 0}, {726, -4157, 132, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 21}, {
            {-643, 1558, 7178, 0}, {860, -7322, 50, 0}, {5378, -3547, 3585, 0},
            {1184, 395, 7266, 0}, {-6292, 302, 3831, 0}, {5377, -3510, -3622, 0},
            {-6376, 426, -3678, 0}, {730, 294, -7331, 0}, {-3199, -5904, -3044, 0},
            {-553, -3810, 6287, 0}, {-7315, 564, 731, 0}, {-2498, 1802, 6699, 0},
            {-7364, -261, -238, 0}, {4942, -5398, -895, 0}, {-4518, 746, -5778, 0},
            {-2730, -1692, 6636, 0}, {-4464, -571, -5840, 0}, {-5200, -3120, 4194, 0},
            {-5356, -3019, -4069, 0}, {-6033, 4233, -198, 0}, {7372, -105, -65, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3588, 21), BAG2_COPY_IN(3603, 22), BAG2_COPY_IN(3589, 23),
            BAG2_COPY_IN(3602, 24), BAG2_COPY_IN(3586, 25), BAG2_COPY_IN(3584, 26),
        },
        .prims06 = {
            {{0, 10, 8, 16}, {343, 341, 349}, {0, 0}},
            {{0, 11, 9, 10}, {344, 342, 343}, {0, 0}},
            {{0, 9, 13, 8}, {342, 346, 341}, {0, 0}},
            {{0, 1, 18, 17}, {334, 351, 350}, {0, 0}},
            {{0, 17, 2, 1}, {350, 335, 334}, {0, 0}},
            {{0, 3, 2, 17}, {336, 335, 350}, {0, 0}},
            {{0, 17, 18, 12}, {350, 351, 345}, {0, 0}},
            {{0, 23, 20, 3}, {318, 353, 336}, {0, 0}},
            {{0, 11, 22, 0}, {344, 332, 333}, {0, 0}},
            {{0, 5, 1, 2}, {338, 334, 335}, {0, 0}},
            {{0, 20, 5, 2}, {353, 338, 335}, {0, 0}},
            {{0, 26, 25, 14}, {313, 315, 347}, {0, 0}},
            {{0, 19, 16, 25}, {352, 349, 315}, {0, 0}},
            {{0, 25, 21, 19}, {315, 317, 352}, {0, 0}},
            {{0, 15, 4, 12}, {348, 337, 345}, {0, 0}},
            {{0, 3, 0, 23}, {336, 333, 318}, {0, 0}},
            {{0, 15, 16, 13}, {348, 349, 346}, {0, 0}},
            {{0, 11, 19, 22}, {344, 352, 332}, {0, 0}},
            {{0, 19, 21, 22}, {352, 317, 332}, {0, 0}},
            {{0, 13, 9, 15}, {346, 342, 348}, {0, 0}},
            {{0, 12, 16, 15}, {345, 349, 348}, {0, 0}},
            {{0, 8, 10, 9}, {341, 343, 342}, {0, 0}},
            {{0, 1, 5, 18}, {334, 338, 351}, {0, 0}},
            {{0, 10, 19, 11}, {343, 352, 344}, {0, 0}},
            {{0, 15, 0, 3}, {348, 333, 336}, {0, 0}},
            {{0, 4, 15, 3}, {337, 348, 336}, {0, 0}},
            {{0, 0, 15, 11}, {333, 348, 344}, {0, 0}},
            {{0, 22, 23, 0}, {332, 318, 333}, {0, 0}},
            {{0, 14, 12, 6}, {347, 345, 339}, {0, 0}},
            {{0, 16, 8, 13}, {349, 341, 346}, {0, 0}},
            {{0, 16, 19, 10}, {349, 352, 343}, {0, 0}},
            {{0, 14, 25, 16}, {347, 315, 349}, {0, 0}},
            {{0, 12, 14, 16}, {345, 347, 349}, {0, 0}},
            {{0, 17, 4, 3}, {350, 337, 336}, {0, 0}},
            {{0, 12, 4, 17}, {345, 337, 350}, {0, 0}},
            {{0, 20, 2, 3}, {353, 335, 336}, {0, 0}},
            {{0, 20, 23, 24}, {353, 318, 331}, {0, 0}},
            {{0, 6, 12, 18}, {339, 345, 351}, {0, 0}},
            {{0, 7, 5, 20}, {340, 338, 353}, {0, 0}},
            {{0, 26, 14, 7}, {313, 347, 340}, {0, 0}},
            {{0, 7, 6, 18}, {340, 339, 351}, {0, 0}},
            {{0, 11, 15, 9}, {344, 348, 342}, {0, 0}},
            {{0, 7, 14, 6}, {340, 347, 339}, {0, 0}},
            {{0, 18, 5, 7}, {351, 338, 340}, {0, 0}},
            {{0, 20, 24, 26}, {353, 331, 313}, {0, 0}},
            {{0, 7, 20, 26}, {340, 353, 313}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -7168, 0}, 0},
    },
    /* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 22, .normal_base = 354, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 26, [7] = 9},
            .bbox = {
                {-404, -5718, -1347, 0}, {2388, 1358, 1347, 0}, {-1223, -5718, -107, 0},
                {720, -5718, -1869, 0}, {590, -5718, 1893, 0}, {-1223, 1358, -107, 0},
            },
        },
        .vertices = {
            {1285, -4757, -951, 0}, {1563, -1884, -905, 0}, {2108, -4400, 20, 0}, {2389, 105, 0, 0},
            {1721, -5718, 0, 0}, {1550, -4043, 991, 0}, {1194, 20, 1347, 0}, {102, -1260, 905, 0},
            {433, -4043, 991, 0}, {-138, -743, 1089, 0}, {-125, -4400, 20, 0},
            {597, -4757, -951, 0}, {-49, -743, -1172, 0}, {102, -1260, -905, 0},
            {1194, 20, -1347, 0}, {1903, -2082, 0, 0}, {212, -5718, 0, 0}, {1368, -5475, 696, 0},
            {565, -5475, 696, 0}, {958, 1359, 0, 0}, {1563, -1884, 905, 0}, {-314, -1062, 0, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 22}, {
            {4224, -735, -5998, 0}, {4538, -194, -5807, 0}, {7352, -481, -275, 0},
            {6932, 2511, 0, 0}, {7093, -2000, -236, 0}, {3602, -811, 6382, 0}, {2588, 887, 6846, 0},
            {-3153, -1912, 6385, 0}, {-3638, -929, 6345, 0}, {-3435, -1464, 6357, 0},
            {-7276, -1188, -96, 0}, {-4669, -755, -5656, 0}, {-4274, -234, -6003, 0},
            {-2969, -2015, -6441, 0}, {2272, 1221, -6907, 0}, {7372, 65, -2, 0},
            {-7162, -1751, -47, 0}, {3405, -1797, 6287, 0}, {-3460, -1684, 6289, 0},
            {1792, 7151, 65, 0}, {4770, -6, 5622, 0}, {-7244, 1363, -159, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 4107), BAG2_COPY_OUT(0, 4096), BAG2_COPY_OUT(4, 4100),
            BAG2_COPY_OUT(17, 4113), BAG2_COPY_OUT(18, 4114), BAG2_COPY_OUT(16, 4112),
        },
        .copy_in = {
            BAG2_COPY_IN(2313, 22), BAG2_COPY_IN(2323, 23), BAG2_COPY_IN(2325, 24),
            BAG2_COPY_IN(2311, 25), BAG2_COPY_IN(2312, 26), BAG2_COPY_IN(2310, 27),
        },
        .prims06 = {
            {{0, 2, 15, 1}, {356, 369, 355}, {0, 0}},
            {{0, 20, 15, 2}, {374, 369, 356}, {0, 0}},
            {{0, 1, 0, 2}, {355, 354, 356}, {0, 0}},
            {{0, 2, 5, 20}, {356, 359, 374}, {0, 0}},
            {{0, 11, 10, 16}, {365, 364, 370}, {0, 0}},
            {{0, 15, 20, 6}, {369, 374, 360}, {0, 0}},
            {{0, 19, 3, 6}, {373, 357, 360}, {0, 0}},
            {{0, 14, 1, 15}, {368, 355, 369}, {0, 0}},
            {{0, 4, 2, 0}, {358, 356, 354}, {0, 0}},
            {{0, 26, 12, 14}, {161, 366, 368}, {0, 0}},
            {{0, 24, 23, 6}, {174, 172, 360}, {0, 0}},
            {{0, 14, 12, 13}, {368, 366, 367}, {0, 0}},
            {{0, 7, 9, 6}, {361, 363, 360}, {0, 0}},
            {{0, 6, 9, 24}, {360, 363, 174}, {0, 0}},
            {{0, 14, 3, 19}, {368, 357, 373}, {0, 0}},
            {{0, 13, 1, 14}, {367, 355, 368}, {0, 0}},
            {{0, 6, 20, 7}, {360, 374, 361}, {0, 0}},
            {{0, 6, 3, 15}, {360, 357, 369}, {0, 0}},
            {{0, 23, 22, 19}, {172, 162, 373}, {0, 0}},
            {{0, 7, 21, 9}, {361, 375, 363}, {0, 0}},
            {{0, 14, 27, 26}, {368, 159, 161}, {0, 0}},
            {{0, 15, 3, 14}, {369, 357, 368}, {0, 0}},
            {{0, 19, 6, 23}, {373, 360, 172}, {0, 0}},
            {{0, 27, 14, 19}, {159, 368, 373}, {0, 0}},
            {{0, 19, 22, 27}, {373, 162, 159}, {0, 0}},
            {{0, 13, 12, 21}, {367, 366, 375}, {0, 0}},
        },
        .prims07 = {
            {{21, 10, 11, 13}, {367, 365, 364, 375}},
            {{12, 26, 25, 21}, {375, 160, 161, 366}},
            {{0, 1, 13, 11}, {365, 367, 355, 354}},
            {{17, 18, 8, 5}, {359, 362, 372, 371}},
            {{5, 8, 7, 20}, {374, 361, 362, 359}},
            {{18, 16, 10, 8}, {362, 364, 370, 372}},
            {{7, 8, 10, 21}, {375, 364, 362, 361}},
            {{17, 5, 2, 4}, {358, 356, 359, 371}},
            {{9, 21, 25, 24}, {174, 160, 375, 363}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {3328, 587, 553}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 376, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[6] = 16, [7] = 12},
            .bbox = {
                {-1009, -7161, -951, 0}, {1201, 875, 976, 0}, {-1284, -7161, 446, 0},
                {-164, -7161, -1422, 0}, {356, -7161, 1430, 0}, {-1284, 875, 446, 0},
            },
        },
        .vertices = {
            {480, -7162, 633, 0}, {448, -86, 976, 0}, {-339, -7162, 633, 0}, {-307, -86, 976, 0},
            {-749, -7162, 0, 0}, {480, -7161, -633, 0}, {481, -954, 711, 0}, {-340, -954, 711, 0},
            {1201, -2402, 4, 0}, {648, -2179, 943, 0}, {-457, -2179, 943, 0}, {-307, -86, -653, 0},
            {448, -86, -653, 0}, {325, -581, -682, 0}, {-164, -581, -682, 0}, {-1010, -2402, 4, 0},
            {-457, -2625, -935, 0}, {648, -2625, -935, 0}, {890, -7162, 0, 0},
            {-339, -7161, -633, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 20}, {
            {3572, -510, 6429, 0}, {4434, 1696, 5641, 0}, {-3578, -473, 6429, 0},
            {-4434, 1696, 5641, 0}, {-7360, -438, 45, 0}, {3618, -537, -6402, 0},
            {4558, 277, 5788, 0}, {-4579, 190, 5775, 0}, {7327, 794, -211, 0}, {3672, 580, 6367, 0},
            {-3671, 526, 6372, 0}, {-3642, -1281, -6281, 0}, {3666, -1117, -6298, 0},
            {4072, 529, -6124, 0}, {-4068, 428, -6134, 0}, {-7336, 703, -229, 0},
            {-3567, 400, -6440, 0}, {3562, 407, -6443, 0}, {7355, -515, 53, 0},
            {-3617, -498, -6405, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(19, 4371), BAG2_COPY_OUT(5, 4357), BAG2_COPY_OUT(18, 4370),
            BAG2_COPY_OUT(0, 4352), BAG2_COPY_OUT(2, 4354), BAG2_COPY_OUT(4, 4356),
        },
        .copy_in = {
            BAG2_COPY_IN(4096, 20), BAG2_COPY_IN(4113, 21), BAG2_COPY_IN(4114, 22),
            BAG2_COPY_IN(4100, 23), BAG2_COPY_IN(4107, 24), BAG2_COPY_IN(4112, 25),
        },
        .prims06 = {
            {{0, 15, 25, 7}, {391, 370, 383}, {0, 0}},
            {{0, 15, 16, 14}, {391, 392, 390}, {0, 0}},
            {{0, 6, 1, 23}, {382, 377, 358}, {0, 0}},
            {{0, 23, 1, 21}, {358, 377, 371}, {0, 0}},
            {{0, 14, 25, 15}, {390, 370, 391}, {0, 0}},
            {{0, 8, 9, 6}, {384, 385, 382}, {0, 0}},
            {{0, 20, 12, 23}, {354, 388, 358}, {0, 0}},
            {{0, 8, 23, 13}, {384, 358, 389}, {0, 0}},
            {{0, 22, 3, 25}, {372, 379, 370}, {0, 0}},
            {{0, 13, 17, 8}, {389, 393, 384}, {0, 0}},
            {{0, 25, 11, 24}, {370, 387, 365}, {0, 0}},
            {{0, 14, 11, 25}, {390, 387, 370}, {0, 0}},
            {{0, 7, 10, 15}, {383, 386, 391}, {0, 0}},
            {{0, 23, 12, 13}, {358, 388, 389}, {0, 0}},
            {{0, 25, 3, 7}, {370, 379, 383}, {0, 0}},
            {{0, 6, 23, 8}, {382, 358, 384}, {0, 0}},
        },
        .prims07 = {
            {{18, 0, 9, 8}, {384, 385, 376, 394}},
            {{3, 22, 21, 1}, {377, 371, 372, 379}},
            {{13, 12, 11, 14}, {390, 387, 388, 389}},
            {{19, 5, 17, 16}, {392, 393, 381, 395}},
            {{5, 18, 8, 17}, {393, 384, 394, 381}},
            {{0, 2, 10, 9}, {385, 386, 378, 376}},
            {{1, 6, 7, 3}, {379, 383, 382, 377}},
            {{4, 15, 10, 2}, {378, 386, 391, 380}},
            {{14, 16, 17, 13}, {389, 393, 392, 390}},
            {{19, 16, 15, 4}, {380, 391, 392, 395}},
            {{7, 6, 9, 10}, {386, 385, 382, 383}},
            {{24, 11, 12, 20}, {354, 388, 387, 365}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {896, -5632, 0}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 396, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 46},
            .bbox = {
                {-2894, -7904, -2072, 0}, {892, 7, 1655, 0}, {-2914, -7904, -938, 0},
                {-863, -7904, -2797, 0}, {-409, -7904, 1825, 0}, {-2914, 7, -938, 0},
            },
        },
        .vertices = {
            {-177, -2278, -1715, 0}, {-281, -7904, 54, 0}, {302, -7177, -1512, 0},
            {-208, -4402, -2072, 0}, {-696, -4680, -1727, 0}, {312, -7304, 1092, 0},
            {-696, -4680, 1256, 0}, {-222, -4424, 1655, 0}, {-2554, -4578, -613, 0},
            {-2364, -4335, -1438, 0}, {-2895, -4007, -917, 0}, {-1092, -1370, -1321, 0},
            {-972, -4785, -117, 0}, {-1936, -4547, -885, 0}, {-676, -2396, 1141, 0},
            {-1020, -2343, -1112, 0}, {-1571, -2217, 16, 0}, {-1009, -7306, -1555, 0},
            {-1035, -7452, 1129, 0}, {-1646, -790, -472, 0}, {726, -4157, -132, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 21}, {
            {-643, 1558, -7178, 0}, {860, -7322, -50, 0}, {5378, -3548, -3585, 0},
            {1184, 395, -7266, 0}, {-6292, 302, -3831, 0}, {5377, -3510, 3622, 0},
            {-6376, 426, 3678, 0}, {730, 294, 7331, 0}, {-3199, -5904, 3044, 0},
            {-553, -3810, -6287, 0}, {-7315, 564, -731, 0}, {-2498, 1802, -6699, 0},
            {-7364, -261, 238, 0}, {4942, -5398, 895, 0}, {-4518, 746, 5778, 0},
            {-2730, -1692, -6636, 0}, {-4464, -571, 5840, 0}, {-5200, -3120, -4194, 0},
            {-5356, -3019, 4069, 0}, {-6033, 4233, 198, 0}, {7372, -105, 65, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4356, 21), BAG2_COPY_IN(4371, 22), BAG2_COPY_IN(4357, 23),
            BAG2_COPY_IN(4370, 24), BAG2_COPY_IN(4354, 25), BAG2_COPY_IN(4352, 26),
        },
        .prims06 = {
            {{0, 16, 8, 10}, {412, 404, 406}, {0, 0}},
            {{0, 10, 9, 11}, {406, 405, 407}, {0, 0}},
            {{0, 8, 13, 9}, {404, 409, 405}, {0, 0}},
            {{0, 17, 18, 1}, {413, 414, 397}, {0, 0}},
            {{0, 1, 2, 17}, {397, 398, 413}, {0, 0}},
            {{0, 17, 2, 3}, {413, 398, 399}, {0, 0}},
            {{0, 12, 18, 17}, {408, 414, 413}, {0, 0}},
            {{0, 3, 20, 23}, {399, 416, 381}, {0, 0}},
            {{0, 0, 22, 11}, {396, 395, 407}, {0, 0}},
            {{0, 2, 1, 5}, {398, 397, 401}, {0, 0}},
            {{0, 2, 5, 20}, {398, 401, 416}, {0, 0}},
            {{0, 14, 25, 26}, {410, 378, 376}, {0, 0}},
            {{0, 25, 16, 19}, {378, 412, 415}, {0, 0}},
            {{0, 19, 21, 25}, {415, 380, 378}, {0, 0}},
            {{0, 12, 4, 15}, {408, 400, 411}, {0, 0}},
            {{0, 23, 0, 3}, {381, 396, 399}, {0, 0}},
            {{0, 13, 16, 15}, {409, 412, 411}, {0, 0}},
            {{0, 22, 19, 11}, {395, 415, 407}, {0, 0}},
            {{0, 22, 21, 19}, {395, 380, 415}, {0, 0}},
            {{0, 15, 9, 13}, {411, 405, 409}, {0, 0}},
            {{0, 15, 16, 12}, {411, 412, 408}, {0, 0}},
            {{0, 9, 10, 8}, {405, 406, 404}, {0, 0}},
            {{0, 18, 5, 1}, {414, 401, 397}, {0, 0}},
            {{0, 11, 19, 10}, {407, 415, 406}, {0, 0}},
            {{0, 3, 0, 15}, {399, 396, 411}, {0, 0}},
            {{0, 3, 15, 4}, {399, 411, 400}, {0, 0}},
            {{0, 11, 15, 0}, {407, 411, 396}, {0, 0}},
            {{0, 0, 23, 22}, {396, 381, 395}, {0, 0}},
            {{0, 6, 12, 14}, {402, 408, 410}, {0, 0}},
            {{0, 13, 8, 16}, {409, 404, 412}, {0, 0}},
            {{0, 10, 19, 16}, {406, 415, 412}, {0, 0}},
            {{0, 16, 25, 14}, {412, 378, 410}, {0, 0}},
            {{0, 16, 14, 12}, {412, 410, 408}, {0, 0}},
            {{0, 3, 4, 17}, {399, 400, 413}, {0, 0}},
            {{0, 17, 4, 12}, {413, 400, 408}, {0, 0}},
            {{0, 3, 2, 20}, {399, 398, 416}, {0, 0}},
            {{0, 24, 23, 20}, {394, 381, 416}, {0, 0}},
            {{0, 18, 12, 6}, {414, 408, 402}, {0, 0}},
            {{0, 20, 5, 7}, {416, 401, 403}, {0, 0}},
            {{0, 7, 14, 26}, {403, 410, 376}, {0, 0}},
            {{0, 18, 6, 7}, {414, 402, 403}, {0, 0}},
            {{0, 9, 15, 11}, {405, 411, 407}, {0, 0}},
            {{0, 6, 14, 7}, {402, 410, 403}, {0, 0}},
            {{0, 7, 5, 18}, {403, 401, 414}, {0, 0}},
            {{0, 26, 24, 20}, {376, 394, 416}, {0, 0}},
            {{0, 26, 20, 7}, {376, 416, 403}, {0, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {0, -7168, 0}, 0},
    },
    /* node 19: type 1, parent -1, next sibling -1, first child 20, next root 23 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 417, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 46, [7] = 8},
            .bbox = {
                {-2894, -5987, -1655, 0}, {892, 7, 2072, 0}, {-3053, -5987, 1433, 0},
                {-2257, -5987, -2112, 0}, {397, -5987, 2208, 0}, {-3053, 7, 1433, 0},
            },
        },
        .vertices = {
            {-177, -2278, 1715, 0}, {-2496, -5772, -54, 0}, {-1575, -5916, 1512, 0},
            {-208, -4402, 2072, 0}, {-696, -4680, 1727, 0}, {-1680, -5987, -1092, 0},
            {-696, -4680, -1256, 0}, {-222, -4424, -1655, 0}, {-2554, -4578, 613, 0},
            {-2364, -4335, 1438, 0}, {-2895, -4007, 917, 0}, {-1092, -1370, 1321, 0},
            {-972, -4785, 117, 0}, {-1936, -4547, 885, 0}, {-676, -2396, -1141, 0},
            {-1020, -2343, 1112, 0}, {-1571, -2217, -16, 0}, {-2339, -4843, 1555, 0},
            {-2478, -4892, -1129, 0}, {-1646, -790, 472, 0}, {726, -4157, 132, 0},
            {67, -5731, -480, 0}, {62, -5667, 822, 0}, {-1058, -4892, 1641, 0},
            {-851, -5037, 1814, 0}, {-1122, -4929, -1192, 0}, {-928, -5075, -1392, 0},
            {-324, -5450, 1792, 0}, {-382, -5496, -1374, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 29}, {
            {-643, 1558, 7178, 0}, {-5923, -4390, 50, 0}, {-1286, -6547, 3137, 0},
            {910, 525, 7298, 0}, {-5797, 2815, 3582, 0}, {-1254, -6549, -3147, 0},
            {-5813, 3118, -3292, 0}, {509, 621, -7329, 0}, {-3199, -5904, -3044, 0},
            {-553, -3810, 6287, 0}, {-7315, 564, 731, 0}, {-2498, 1802, 6699, 0},
            {-6933, 2495, -247, 0}, {4942, -5398, -895, 0}, {-4518, 746, -5778, 0},
            {-2730, -1692, 6636, 0}, {-4464, -571, -5840, 0}, {-4661, 2714, 5026, 0},
            {-4621, 2914, -4951, 0}, {-6033, 4233, -198, 0}, {7292, -1085, -65, 0},
            {4751, -5391, -1649, 0}, {4782, -5366, 1644, 0}, {-3064, 6299, 2302, 0},
            {-1965, 1590, 6926, 0}, {-2990, 6435, -2001, 0}, {-2019, 2065, -6783, 0},
            {1955, -3600, 6130, 0}, {1854, -3457, -6243, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3588, 29), BAG2_COPY_IN(3603, 30), BAG2_COPY_IN(3589, 31),
            BAG2_COPY_IN(3602, 32), BAG2_COPY_IN(3586, 33), BAG2_COPY_IN(3584, 34),
        },
        .prims06 = {
            {{0, 10, 8, 16}, {427, 425, 433}, {0, 0}},
            {{0, 11, 9, 10}, {428, 426, 427}, {0, 0}},
            {{0, 9, 13, 8}, {426, 430, 425}, {0, 0}},
            {{0, 1, 18, 17}, {418, 435, 434}, {0, 0}},
            {{0, 17, 2, 1}, {434, 419, 418}, {0, 0}},
            {{0, 24, 17, 23}, {441, 434, 440}, {0, 0}},
            {{0, 31, 20, 3}, {318, 437, 420}, {0, 0}},
            {{0, 11, 30, 0}, {428, 332, 417}, {0, 0}},
            {{0, 5, 1, 2}, {422, 418, 419}, {0, 0}},
            {{0, 22, 20, 21}, {439, 437, 438}, {0, 0}},
            {{0, 34, 33, 14}, {313, 315, 431}, {0, 0}},
            {{0, 19, 16, 33}, {436, 433, 315}, {0, 0}},
            {{0, 33, 29, 19}, {315, 317, 436}, {0, 0}},
            {{0, 15, 4, 12}, {432, 421, 429}, {0, 0}},
            {{0, 3, 0, 31}, {420, 417, 318}, {0, 0}},
            {{0, 15, 16, 13}, {432, 433, 430}, {0, 0}},
            {{0, 11, 19, 30}, {428, 436, 332}, {0, 0}},
            {{0, 19, 29, 30}, {436, 317, 332}, {0, 0}},
            {{0, 13, 9, 15}, {430, 426, 432}, {0, 0}},
            {{0, 12, 16, 15}, {429, 433, 432}, {0, 0}},
            {{0, 8, 10, 9}, {425, 427, 426}, {0, 0}},
            {{0, 1, 5, 18}, {418, 422, 435}, {0, 0}},
            {{0, 10, 19, 11}, {427, 436, 428}, {0, 0}},
            {{0, 15, 0, 3}, {432, 417, 420}, {0, 0}},
            {{0, 4, 15, 3}, {421, 432, 420}, {0, 0}},
            {{0, 0, 15, 11}, {417, 432, 428}, {0, 0}},
            {{0, 30, 31, 0}, {332, 318, 417}, {0, 0}},
            {{0, 14, 12, 6}, {431, 429, 423}, {0, 0}},
            {{0, 16, 8, 13}, {433, 425, 430}, {0, 0}},
            {{0, 16, 19, 10}, {433, 436, 427}, {0, 0}},
            {{0, 14, 33, 16}, {431, 315, 433}, {0, 0}},
            {{0, 12, 14, 16}, {429, 431, 433}, {0, 0}},
            {{0, 20, 31, 32}, {437, 318, 331}, {0, 0}},
            {{0, 28, 5, 21}, {445, 422, 438}, {0, 0}},
            {{0, 34, 14, 7}, {313, 431, 424}, {0, 0}},
            {{0, 11, 15, 9}, {428, 432, 426}, {0, 0}},
            {{0, 7, 14, 6}, {424, 431, 423}, {0, 0}},
            {{0, 20, 32, 34}, {437, 331, 313}, {0, 0}},
            {{0, 7, 20, 34}, {424, 437, 313}, {0, 0}},
            {{0, 24, 3, 27}, {441, 420, 444}, {0, 0}},
            {{0, 25, 6, 12}, {442, 423, 429}, {0, 0}},
            {{0, 25, 18, 26}, {442, 435, 443}, {0, 0}},
            {{0, 28, 7, 26}, {445, 424, 443}, {0, 0}},
            {{0, 22, 2, 27}, {439, 419, 444}, {0, 0}},
            {{0, 12, 4, 23}, {429, 421, 440}, {0, 0}},
            {{0, 23, 25, 12}, {440, 442, 429}, {0, 0}},
        },
        .prims07 = {
            {{17, 18, 25, 23}, {440, 442, 435, 434}},
            {{6, 25, 26, 7}, {424, 443, 442, 423}},
            {{26, 18, 5, 28}, {445, 422, 435, 443}},
            {{27, 3, 20, 22}, {439, 437, 420, 444}},
            {{28, 21, 20, 7}, {424, 437, 438, 445}},
            {{22, 21, 5, 2}, {419, 422, 438, 439}},
            {{24, 27, 2, 17}, {434, 419, 444, 441}},
            {{4, 3, 24, 23}, {440, 441, 420, 421}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4224, 18944, 0}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 446, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 46, [7] = 8},
            .bbox = {
                {-2894, -5987, -2072, 0}, {892, 7, 1655, 0}, {-3053, -5987, -1433, 0},
                {397, -5987, -2208, 0}, {-2257, -5987, 2112, 0}, {-3053, 7, -1433, 0},
            },
        },
        .vertices = {
            {-177, -2278, -1715, 0}, {-2496, -5772, 54, 0}, {-1575, -5916, -1512, 0},
            {-208, -4402, -2072, 0}, {-696, -4680, -1727, 0}, {-1680, -5987, 1092, 0},
            {-696, -4680, 1256, 0}, {-222, -4424, 1655, 0}, {-2554, -4578, -613, 0},
            {-2364, -4335, -1438, 0}, {-2895, -4007, -917, 0}, {-1092, -1370, -1321, 0},
            {-972, -4785, -117, 0}, {-1936, -4547, -885, 0}, {-676, -2396, 1141, 0},
            {-1020, -2343, -1112, 0}, {-1571, -2217, 16, 0}, {-2339, -4843, -1555, 0},
            {-2478, -4892, 1129, 0}, {-1646, -790, -472, 0}, {726, -4157, -132, 0},
            {67, -5731, 480, 0}, {62, -5667, -822, 0}, {-1058, -4892, -1641, 0},
            {-851, -5037, -1814, 0}, {-1122, -4929, 1192, 0}, {-928, -5075, 1392, 0},
            {-324, -5450, -1792, 0}, {-382, -5496, 1374, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 29}, {
            {-643, 1558, -7178, 0}, {-5923, -4390, -50, 0}, {-1286, -6547, -3137, 0},
            {910, 525, -7298, 0}, {-5797, 2815, -3582, 0}, {-1254, -6549, 3147, 0},
            {-5813, 3118, 3292, 0}, {509, 621, 7329, 0}, {-3199, -5904, 3044, 0},
            {-553, -3810, -6287, 0}, {-7315, 564, -731, 0}, {-2498, 1802, -6699, 0},
            {-6933, 2495, 247, 0}, {4942, -5398, 895, 0}, {-4518, 746, 5778, 0},
            {-2730, -1692, -6636, 0}, {-4464, -571, 5840, 0}, {-4661, 2714, -5026, 0},
            {-4621, 2914, 4951, 0}, {-6033, 4233, 198, 0}, {7292, -1085, 65, 0},
            {4751, -5391, 1649, 0}, {4782, -5366, -1644, 0}, {-3064, 6299, -2302, 0},
            {-1965, 1590, -6926, 0}, {-2990, 6435, 2001, 0}, {-2019, 2065, 6783, 0},
            {1955, -3600, -6130, 0}, {1854, -3457, 6243, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4356, 29), BAG2_COPY_IN(4371, 30), BAG2_COPY_IN(4357, 31),
            BAG2_COPY_IN(4370, 32), BAG2_COPY_IN(4354, 33), BAG2_COPY_IN(4352, 34),
        },
        .prims06 = {
            {{0, 16, 8, 10}, {462, 454, 456}, {0, 0}},
            {{0, 10, 9, 11}, {456, 455, 457}, {0, 0}},
            {{0, 8, 13, 9}, {454, 459, 455}, {0, 0}},
            {{0, 17, 18, 1}, {463, 464, 447}, {0, 0}},
            {{0, 1, 2, 17}, {447, 448, 463}, {0, 0}},
            {{0, 23, 17, 24}, {469, 463, 470}, {0, 0}},
            {{0, 3, 20, 31}, {449, 466, 381}, {0, 0}},
            {{0, 0, 30, 11}, {446, 395, 457}, {0, 0}},
            {{0, 2, 1, 5}, {448, 447, 451}, {0, 0}},
            {{0, 21, 20, 22}, {467, 466, 468}, {0, 0}},
            {{0, 14, 33, 34}, {460, 378, 376}, {0, 0}},
            {{0, 33, 16, 19}, {378, 462, 465}, {0, 0}},
            {{0, 19, 29, 33}, {465, 380, 378}, {0, 0}},
            {{0, 12, 4, 15}, {458, 450, 461}, {0, 0}},
            {{0, 31, 0, 3}, {381, 446, 449}, {0, 0}},
            {{0, 13, 16, 15}, {459, 462, 461}, {0, 0}},
            {{0, 30, 19, 11}, {395, 465, 457}, {0, 0}},
            {{0, 30, 29, 19}, {395, 380, 465}, {0, 0}},
            {{0, 15, 9, 13}, {461, 455, 459}, {0, 0}},
            {{0, 15, 16, 12}, {461, 462, 458}, {0, 0}},
            {{0, 9, 10, 8}, {455, 456, 454}, {0, 0}},
            {{0, 18, 5, 1}, {464, 451, 447}, {0, 0}},
            {{0, 11, 19, 10}, {457, 465, 456}, {0, 0}},
            {{0, 3, 0, 15}, {449, 446, 461}, {0, 0}},
            {{0, 3, 15, 4}, {449, 461, 450}, {0, 0}},
            {{0, 11, 15, 0}, {457, 461, 446}, {0, 0}},
            {{0, 0, 31, 30}, {446, 381, 395}, {0, 0}},
            {{0, 6, 12, 14}, {452, 458, 460}, {0, 0}},
            {{0, 13, 8, 16}, {459, 454, 462}, {0, 0}},
            {{0, 10, 19, 16}, {456, 465, 462}, {0, 0}},
            {{0, 16, 33, 14}, {462, 378, 460}, {0, 0}},
            {{0, 16, 14, 12}, {462, 460, 458}, {0, 0}},
            {{0, 32, 31, 20}, {394, 381, 466}, {0, 0}},
            {{0, 21, 5, 28}, {467, 451, 474}, {0, 0}},
            {{0, 7, 14, 34}, {453, 460, 376}, {0, 0}},
            {{0, 9, 15, 11}, {455, 461, 457}, {0, 0}},
            {{0, 6, 14, 7}, {452, 460, 453}, {0, 0}},
            {{0, 34, 32, 20}, {376, 394, 466}, {0, 0}},
            {{0, 34, 20, 7}, {376, 466, 453}, {0, 0}},
            {{0, 27, 3, 24}, {473, 449, 470}, {0, 0}},
            {{0, 12, 6, 25}, {458, 452, 471}, {0, 0}},
            {{0, 26, 18, 25}, {472, 464, 471}, {0, 0}},
            {{0, 26, 7, 28}, {472, 453, 474}, {0, 0}},
            {{0, 27, 2, 22}, {473, 448, 468}, {0, 0}},
            {{0, 23, 4, 12}, {469, 450, 458}, {0, 0}},
            {{0, 12, 25, 23}, {458, 471, 469}, {0, 0}},
        },
        .prims07 = {
            {{17, 23, 25, 18}, {464, 471, 469, 463}},
            {{6, 7, 26, 25}, {471, 472, 453, 452}},
            {{26, 28, 5, 18}, {464, 451, 474, 472}},
            {{27, 22, 20, 3}, {449, 466, 468, 473}},
            {{28, 7, 20, 21}, {467, 466, 453, 474}},
            {{22, 2, 5, 21}, {467, 451, 448, 468}},
            {{24, 17, 2, 27}, {473, 448, 463, 470}},
            {{4, 23, 24, 3}, {449, 470, 469, 450}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-8448, 0, 0}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 475, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 46},
            .bbox = {
                {-1539, -7855, -1655, 0}, {1410, 7, 2797, 0}, {-1579, -7855, 2754, 0},
                {-1247, -7855, -1752, 0}, {1272, -7855, 2965, 0}, {-1579, 7, 2754, 0},
            },
        },
        .vertices = {
            {-26, -2285, 1715, 0}, {933, -7855, -54, 0}, {1380, -7037, 1512, 0},
            {83, -4406, 2072, 0}, {-385, -4716, 1727, 0}, {1411, -7160, -1092, 0},
            {-385, -4716, -1256, 0}, {70, -4429, -1655, 0}, {-1158, -4676, 2056, 0},
            {-997, -4230, 2798, 0}, {-1540, -4073, 2214, 0}, {-1000, -1439, 2051, 0},
            {-655, -4838, 117, 0}, {-548, -4540, 2312, 0}, {-517, -2435, -1141, 0},
            {-288, -2367, 1842, 0}, {-1421, -2316, 714, 0}, {111, -7393, 1555, 0},
            {111, -7541, -1129, 0}, {-1400, -884, 1202, 0}, {999, -4100, 132, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 21}, {
            {3283, 1954, 6306, 0}, {2129, -7058, 50, 0}, {5981, -2249, 3678, 0},
            {2493, 497, 6921, 0}, {-6156, -650, 4004, 0}, {5962, -2215, -3728, 0},
            {-6276, -717, -3802, 0}, {754, 418, -7322, 0}, {-3198, -6582, -901, 0},
            {-273, -2116, 7057, 0}, {-7027, -894, 2045, 0}, {-446, 2944, 6745, 0},
            {-7246, -1343, 208, 0}, {5738, -4519, -1005, 0}, {-4992, 542, -5399, 0},
            {892, -28, 7319, 0}, {-5945, -1766, -3987, 0}, {-4254, -4367, 4146, 0},
            {-4429, -4308, -4023, 0}, {-6771, 2835, 691, 0}, {7297, 1052, -74, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3588, 21), BAG2_COPY_IN(3603, 22), BAG2_COPY_IN(3589, 23),
            BAG2_COPY_IN(3602, 24), BAG2_COPY_IN(3586, 25), BAG2_COPY_IN(3584, 26),
        },
        .prims06 = {
            {{0, 10, 8, 16}, {485, 483, 491}, {0, 0}},
            {{0, 11, 9, 10}, {486, 484, 485}, {0, 0}},
            {{0, 9, 13, 8}, {484, 488, 483}, {0, 0}},
            {{0, 1, 18, 17}, {476, 493, 492}, {0, 0}},
            {{0, 17, 2, 1}, {492, 477, 476}, {0, 0}},
            {{0, 3, 2, 17}, {478, 477, 492}, {0, 0}},
            {{0, 17, 18, 12}, {492, 493, 487}, {0, 0}},
            {{0, 23, 20, 3}, {318, 495, 478}, {0, 0}},
            {{0, 11, 22, 0}, {486, 332, 475}, {0, 0}},
            {{0, 5, 1, 2}, {480, 476, 477}, {0, 0}},
            {{0, 20, 5, 2}, {495, 480, 477}, {0, 0}},
            {{0, 26, 25, 14}, {313, 315, 489}, {0, 0}},
            {{0, 19, 16, 25}, {494, 491, 315}, {0, 0}},
            {{0, 25, 21, 19}, {315, 317, 494}, {0, 0}},
            {{0, 15, 4, 12}, {490, 479, 487}, {0, 0}},
            {{0, 3, 0, 23}, {478, 475, 318}, {0, 0}},
            {{0, 15, 16, 13}, {490, 491, 488}, {0, 0}},
            {{0, 11, 19, 22}, {486, 494, 332}, {0, 0}},
            {{0, 19, 21, 22}, {494, 317, 332}, {0, 0}},
            {{0, 13, 9, 15}, {488, 484, 490}, {0, 0}},
            {{0, 12, 16, 15}, {487, 491, 490}, {0, 0}},
            {{0, 8, 10, 9}, {483, 485, 484}, {0, 0}},
            {{0, 1, 5, 18}, {476, 480, 493}, {0, 0}},
            {{0, 10, 19, 11}, {485, 494, 486}, {0, 0}},
            {{0, 15, 0, 3}, {490, 475, 478}, {0, 0}},
            {{0, 4, 15, 3}, {479, 490, 478}, {0, 0}},
            {{0, 0, 15, 11}, {475, 490, 486}, {0, 0}},
            {{0, 22, 23, 0}, {332, 318, 475}, {0, 0}},
            {{0, 14, 12, 6}, {489, 487, 481}, {0, 0}},
            {{0, 16, 8, 13}, {491, 483, 488}, {0, 0}},
            {{0, 16, 19, 10}, {491, 494, 485}, {0, 0}},
            {{0, 14, 25, 16}, {489, 315, 491}, {0, 0}},
            {{0, 12, 14, 16}, {487, 489, 491}, {0, 0}},
            {{0, 17, 4, 3}, {492, 479, 478}, {0, 0}},
            {{0, 12, 4, 17}, {487, 479, 492}, {0, 0}},
            {{0, 20, 2, 3}, {495, 477, 478}, {0, 0}},
            {{0, 20, 23, 24}, {495, 318, 331}, {0, 0}},
            {{0, 6, 12, 18}, {481, 487, 493}, {0, 0}},
            {{0, 7, 5, 20}, {482, 480, 495}, {0, 0}},
            {{0, 26, 14, 7}, {313, 489, 482}, {0, 0}},
            {{0, 7, 6, 18}, {482, 481, 493}, {0, 0}},
            {{0, 11, 15, 9}, {486, 490, 484}, {0, 0}},
            {{0, 7, 14, 6}, {482, 489, 481}, {0, 0}},
            {{0, 18, 5, 7}, {493, 480, 482}, {0, 0}},
            {{0, 20, 24, 26}, {495, 331, 313}, {0, 0}},
            {{0, 7, 20, 26}, {482, 495, 313}, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-8448, 0, 0}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 496, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[6] = 46},
            .bbox = {
                {-1539, -7855, -2797, 0}, {1410, 7, 1655, 0}, {-1579, -7855, -2754, 0},
                {1272, -7855, -2965, 0}, {-1247, -7855, 1752, 0}, {-1579, 7, -2754, 0},
            },
        },
        .vertices = {
            {-26, -2285, -1715, 0}, {933, -7855, 54, 0}, {1380, -7037, -1512, 0},
            {83, -4406, -2072, 0}, {-385, -4716, -1727, 0}, {1411, -7160, 1092, 0},
            {-385, -4716, 1256, 0}, {70, -4429, 1655, 0}, {-1158, -4676, -2056, 0},
            {-997, -4230, -2798, 0}, {-1540, -4073, -2214, 0}, {-1000, -1439, -2051, 0},
            {-655, -4838, -117, 0}, {-548, -4540, -2312, 0}, {-517, -2435, 1141, 0},
            {-288, -2367, -1842, 0}, {-1421, -2316, -714, 0}, {111, -7393, -1555, 0},
            {111, -7541, 1129, 0}, {-1400, -884, -1202, 0}, {999, -4100, -132, 0},
        },
        .group0 = { {{51, 51, 51, 3}, 21}, {
            {3283, 1954, -6306, 0}, {2129, -7058, -50, 0}, {5981, -2249, -3678, 0},
            {2493, 497, -6921, 0}, {-6156, -650, -4004, 0}, {5962, -2215, 3728, 0},
            {-6276, -717, 3802, 0}, {754, 418, 7322, 0}, {-3198, -6582, 901, 0},
            {-273, -2116, -7057, 0}, {-7027, -894, -2045, 0}, {-446, 2944, -6745, 0},
            {-7246, -1343, -208, 0}, {5738, -4519, 1005, 0}, {-4992, 542, 5399, 0},
            {892, -28, -7319, 0}, {-5945, -1766, 3987, 0}, {-4254, -4367, -4146, 0},
            {-4429, -4308, 4023, 0}, {-6771, 2835, -691, 0}, {7297, 1052, 74, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4356, 21), BAG2_COPY_IN(4371, 22), BAG2_COPY_IN(4357, 23),
            BAG2_COPY_IN(4370, 24), BAG2_COPY_IN(4354, 25), BAG2_COPY_IN(4352, 26),
        },
        .prims06 = {
            {{0, 16, 8, 10}, {512, 504, 506}, {0, 0}},
            {{0, 10, 9, 11}, {506, 505, 507}, {0, 0}},
            {{0, 8, 13, 9}, {504, 509, 505}, {0, 0}},
            {{0, 17, 18, 1}, {513, 514, 497}, {0, 0}},
            {{0, 1, 2, 17}, {497, 498, 513}, {0, 0}},
            {{0, 17, 2, 3}, {513, 498, 499}, {0, 0}},
            {{0, 12, 18, 17}, {508, 514, 513}, {0, 0}},
            {{0, 3, 20, 23}, {499, 516, 381}, {0, 0}},
            {{0, 0, 22, 11}, {496, 395, 507}, {0, 0}},
            {{0, 2, 1, 5}, {498, 497, 501}, {0, 0}},
            {{0, 2, 5, 20}, {498, 501, 516}, {0, 0}},
            {{0, 14, 25, 26}, {510, 378, 376}, {0, 0}},
            {{0, 25, 16, 19}, {378, 512, 515}, {0, 0}},
            {{0, 19, 21, 25}, {515, 380, 378}, {0, 0}},
            {{0, 12, 4, 15}, {508, 500, 511}, {0, 0}},
            {{0, 23, 0, 3}, {381, 496, 499}, {0, 0}},
            {{0, 13, 16, 15}, {509, 512, 511}, {0, 0}},
            {{0, 22, 19, 11}, {395, 515, 507}, {0, 0}},
            {{0, 22, 21, 19}, {395, 380, 515}, {0, 0}},
            {{0, 15, 9, 13}, {511, 505, 509}, {0, 0}},
            {{0, 15, 16, 12}, {511, 512, 508}, {0, 0}},
            {{0, 9, 10, 8}, {505, 506, 504}, {0, 0}},
            {{0, 18, 5, 1}, {514, 501, 497}, {0, 0}},
            {{0, 11, 19, 10}, {507, 515, 506}, {0, 0}},
            {{0, 3, 0, 15}, {499, 496, 511}, {0, 0}},
            {{0, 3, 15, 4}, {499, 511, 500}, {0, 0}},
            {{0, 11, 15, 0}, {507, 511, 496}, {0, 0}},
            {{0, 0, 23, 22}, {496, 381, 395}, {0, 0}},
            {{0, 6, 12, 14}, {502, 508, 510}, {0, 0}},
            {{0, 13, 8, 16}, {509, 504, 512}, {0, 0}},
            {{0, 10, 19, 16}, {506, 515, 512}, {0, 0}},
            {{0, 16, 25, 14}, {512, 378, 510}, {0, 0}},
            {{0, 16, 14, 12}, {512, 510, 508}, {0, 0}},
            {{0, 3, 4, 17}, {499, 500, 513}, {0, 0}},
            {{0, 17, 4, 12}, {513, 500, 508}, {0, 0}},
            {{0, 3, 2, 20}, {499, 498, 516}, {0, 0}},
            {{0, 24, 23, 20}, {394, 381, 516}, {0, 0}},
            {{0, 18, 12, 6}, {514, 508, 502}, {0, 0}},
            {{0, 20, 5, 7}, {516, 501, 503}, {0, 0}},
            {{0, 7, 14, 26}, {503, 510, 376}, {0, 0}},
            {{0, 18, 6, 7}, {514, 502, 503}, {0, 0}},
            {{0, 9, 15, 11}, {505, 511, 507}, {0, 0}},
            {{0, 6, 14, 7}, {502, 510, 503}, {0, 0}},
            {{0, 7, 5, 18}, {503, 501, 514}, {0, 0}},
            {{0, 26, 24, 20}, {376, 394, 516}, {0, 0}},
            {{0, 26, 20, 7}, {376, 516, 503}, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-8448, 0, 0}, 0},
    },
    /* node 23: type 4, parent -1, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 18, .quad_count = 3,
            .bbox = {{-2866, -1405, -2013, 0}, {2866, 3465, 1788, 0}, {-2866, -1405, -2013, 0}, {2866, -1405, -2013, 0}, {-2866, -1405, 1788, 0}, {-2866, 3465, -2013, 0}} },
        .vertices = {
            {-1728, 1742, 1695, 0}, {-2293, 2729, -1071, 0}, {-2095, 358, 1788, 0},
            {-2867, 898, -1327, 0}, {1728, 1742, 1695, 0}, {2293, 2729, -1071, 0},
            {2095, 358, 1788, 0}, {2867, 898, -1327, 0}, {0, -1278, -490, 0}, {0, 3465, 632, 0},
            {0, -709, 1538, 0}, {-2438, -1405, -240, 0}, {2438, -1405, -240, 0}, {0, 212, -2014, 0},
        },
        .tris = {
            {{0, 13, 7, 5}, {127, 127, 127, 0}}, {{0, 9, 0, 1}, {127, 127, 127, 0}},
            {{0, 12, 8, 10}, {127, 127, 127, 0}}, {{0, 13, 3, 11}, {127, 127, 127, 0}},
            {{0, 10, 2, 6}, {127, 127, 127, 0}}, {{0, 9, 5, 4}, {127, 127, 127, 0}},
            {{0, 1, 5, 9}, {127, 127, 127, 0}}, {{0, 4, 0, 9}, {127, 127, 127, 0}},
            {{0, 12, 6, 7}, {127, 127, 127, 0}}, {{0, 11, 2, 10}, {127, 127, 127, 0}},
            {{0, 3, 2, 11}, {127, 127, 127, 0}}, {{0, 10, 8, 11}, {127, 127, 127, 0}},
            {{0, 10, 6, 12}, {127, 127, 127, 0}}, {{0, 12, 7, 13}, {127, 127, 127, 0}},
            {{0, 1, 3, 13}, {127, 127, 127, 0}}, {{0, 13, 5, 1}, {127, 127, 127, 0}},
            {{0, 13, 8, 12}, {127, 127, 127, 0}}, {{0, 11, 8, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 2, 3, 1}, {127, 127, 127, 0}}, {{4, 5, 7, 6}, {127, 127, 127, 0}},
            {{4, 6, 2, 0}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 23137, -71}, 0},
    },
    /* node 24: type 4, parent 23, next sibling 25, first child 29, next root -1 */
    .node24 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-2584, -2137, -1610, 0}, {2584, 3241, 1754, 0}, {-2584, -2137, -1610, 0}, {2584, -2137, -1610, 0}, {-2584, -2137, 1754, 0}, {-2584, 3241, -1610, 0}} },
        .vertices = {
            {-1906, -40, -1455, 0}, {-1354, -1184, 1311, 0}, {-2584, 2792, -1610, 0},
            {-2150, 2471, 1755, 0}, {1906, -40, -1455, 0}, {1354, -1184, 1311, 0},
            {2584, 2792, -1610, 0}, {2150, 2471, 1755, 0}, {0, 3241, -111, 0}, {0, -2138, -455, 0},
        },
        .tris = {
            {{0, 9, 0, 1}, {127, 127, 127, 0}}, {{0, 8, 6, 7}, {127, 127, 127, 0}},
            {{0, 8, 3, 2}, {127, 127, 127, 0}}, {{0, 7, 3, 8}, {127, 127, 127, 0}},
            {{0, 2, 6, 8}, {127, 127, 127, 0}}, {{0, 9, 5, 4}, {127, 127, 127, 0}},
            {{0, 1, 5, 9}, {127, 127, 127, 0}}, {{0, 4, 0, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 2, 3, 1}, {127, 127, 127, 0}}, {{1, 3, 7, 5}, {127, 127, 127, 0}},
            {{4, 5, 7, 6}, {127, 127, 127, 0}}, {{4, 6, 2, 0}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3278, 526}, 0},
    },
    /* node 25: type 4, parent 23, next sibling 26, first child 28, next root -1 */
    .node25 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-855, -8401, -1356, 0}, {1845, 1122, 1765, 0}, {-877, -8401, 456, 0}, {685, -8401, -1356, 0}, {693, -8401, 1811, 0}, {-877, 1122, 456, 0}} },
        .vertices = {
            {692, -8402, 331, 0}, {-284, 1123, 476, 0}, {1688, -7428, 331, 0}, {1845, 208, 476, 0},
            {692, -7428, -783, 0}, {686, -552, -1356, 0}, {-305, -7428, 331, 0},
            {-855, -1488, 476, 0}, {692, -7428, 1445, 0}, {686, -552, 1766, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 2, 3, 5}, {127, 127, 127, 0}}, {{6, 4, 5, 7}, {127, 127, 127, 0}},
            {{6, 7, 9, 8}, {127, 127, 127, 0}}, {{8, 9, 3, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1191, -855, -405}, 0},
    },
    /* node 26: type 4, parent 23, next sibling -1, first child 27, next root -1 */
    .node26 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-855, -8401, -1765, 0}, {1845, 1122, 1356, 0}, {-877, -8401, -456, 0}, {693, -8401, -1811, 0}, {685, -8401, 1356, 0}, {-877, 1122, -456, 0}} },
        .vertices = {
            {692, -8402, -331, 0}, {-284, 1123, -476, 0}, {1688, -7428, -331, 0},
            {1845, 208, -476, 0}, {692, -7428, 783, 0}, {686, -552, 1356, 0},
            {-305, -7428, -331, 0}, {-855, -1488, -476, 0}, {692, -7428, -1445, 0},
            {686, -552, -1766, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 5, 3, 2}, {127, 127, 127, 0}}, {{6, 7, 5, 4}, {127, 127, 127, 0}},
            {{6, 8, 9, 7}, {127, 127, 127, 0}}, {{8, 2, 3, 9}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1191, -855, -405}, 0},
    },
    /* node 27: type 4, parent 26, next sibling -1, first child -1, next root -1 */
    .node27 = {
        .header = { .type = 4, .vertex_count = 29, .tri_count = 24, .quad_count = 15,
            .bbox = {{-2465, -14738, -9803, 0}, {2465, 873, 2682, 0}, {-2465, -14738, -9803, 0}, {2465, -14738, -9803, 0}, {-2465, -14738, 2682, 0}, {-2465, 873, -9803, 0}} },
        .vertices = {
            {0, 874, 89, 0}, {2465, -14739, -3880, 0}, {1371, -3394, 536, 0}, {1019, -258, 46, 0},
            {0, -3101, 2156, 0}, {0, 15, 1117, 0}, {-1371, -3394, 536, 0}, {-1019, -258, 46, 0},
            {0, -3687, -1083, 0}, {0, -531, -1025, 0}, {-810, -10031, 488, 0}, {0, -9781, -697, 0},
            {810, -10031, 488, 0}, {0, -9884, 1559, 0}, {-2465, -14739, -3880, 0},
            {1591, -14739, -8701, 0}, {-1591, -14739, -8701, 0}, {1689, -12328, 574, 0},
            {1174, -14739, 1650, 0}, {-1174, -14739, 1650, 0}, {-1689, -12328, 574, 0},
            {874, -12709, 2683, 0}, {-874, -12709, 2683, 0}, {844, -12115, -4658, 0},
            {-844, -12115, -4658, 0}, {1368, -11327, -8068, 0}, {-1368, -11327, -8068, 0},
            {-1986, -12734, -9803, 0}, {1986, -12734, -9803, 0},
        },
        .tris = {
            {{0, 3, 5, 0}, {127, 127, 127, 0}}, {{0, 24, 20, 14}, {127, 127, 127, 0}},
            {{0, 5, 7, 0}, {127, 127, 127, 0}}, {{0, 19, 14, 20}, {127, 127, 127, 0}},
            {{0, 7, 9, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 0}, {127, 127, 127, 0}},
            {{0, 17, 1, 18}, {127, 127, 127, 0}}, {{0, 17, 12, 11}, {127, 127, 127, 0}},
            {{0, 20, 10, 13}, {127, 127, 127, 0}}, {{0, 20, 13, 22}, {127, 127, 127, 0}},
            {{0, 17, 18, 21}, {127, 127, 127, 0}}, {{0, 22, 13, 21}, {127, 127, 127, 0}},
            {{0, 22, 19, 20}, {127, 127, 127, 0}}, {{0, 11, 10, 20}, {127, 127, 127, 0}},
            {{0, 23, 17, 11}, {127, 127, 127, 0}}, {{0, 11, 20, 24}, {127, 127, 127, 0}},
            {{0, 11, 24, 23}, {127, 127, 127, 0}}, {{0, 1, 17, 23}, {127, 127, 127, 0}},
            {{0, 14, 16, 27}, {127, 127, 127, 0}}, {{0, 1, 23, 25}, {127, 127, 127, 0}},
            {{0, 28, 15, 1}, {127, 127, 127, 0}}, {{0, 26, 24, 14}, {127, 127, 127, 0}},
            {{0, 25, 28, 1}, {127, 127, 127, 0}}, {{0, 14, 27, 26}, {127, 127, 127, 0}},
        },
        .quads = {
            {{18, 1, 14, 19}, {127, 127, 127, 0}}, {{12, 13, 4, 2}, {127, 127, 127, 0}},
            {{3, 2, 4, 5}, {127, 127, 127, 0}}, {{10, 6, 4, 13}, {127, 127, 127, 0}},
            {{7, 5, 4, 6}, {127, 127, 127, 0}}, {{11, 8, 6, 10}, {127, 127, 127, 0}},
            {{9, 7, 6, 8}, {127, 127, 127, 0}}, {{16, 15, 28, 27}, {127, 127, 127, 0}},
            {{11, 12, 2, 8}, {127, 127, 127, 0}}, {{9, 8, 2, 3}, {127, 127, 127, 0}},
            {{16, 14, 1, 15}, {127, 127, 127, 0}}, {{21, 18, 19, 22}, {127, 127, 127, 0}},
            {{12, 17, 21, 13}, {127, 127, 127, 0}}, {{23, 24, 26, 25}, {127, 127, 127, 0}},
            {{25, 26, 27, 28}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {817, -7544, -312}, 0},
    },
    /* node 28: type 4, parent 25, next sibling -1, first child -1, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 29, .tri_count = 24, .quad_count = 15,
            .bbox = {{-2465, -14738, -2682, 0}, {2465, 873, 9803, 0}, {-2465, -14738, -2682, 0}, {2465, -14738, -2682, 0}, {-2465, -14738, 9803, 0}, {-2465, 873, -2682, 0}} },
        .vertices = {
            {0, 874, -89, 0}, {2465, -14739, 3880, 0}, {1371, -3394, -536, 0}, {1019, -258, -46, 0},
            {0, -3101, -2156, 0}, {0, 15, -1117, 0}, {-1371, -3394, -536, 0}, {-1019, -258, -46, 0},
            {0, -3687, 1083, 0}, {0, -531, 1025, 0}, {-810, -10031, -488, 0}, {0, -9781, 697, 0},
            {810, -10031, -488, 0}, {0, -9884, -1559, 0}, {-2465, -14739, 3880, 0},
            {1591, -14739, 8701, 0}, {-1591, -14739, 8701, 0}, {1689, -12328, -574, 0},
            {1174, -14739, -1650, 0}, {-1174, -14739, -1650, 0}, {-1689, -12328, -574, 0},
            {874, -12709, -2683, 0}, {-874, -12709, -2683, 0}, {844, -12115, 4658, 0},
            {-844, -12115, 4658, 0}, {1368, -11327, 8068, 0}, {-1368, -11327, 8068, 0},
            {-1986, -12734, 9803, 0}, {1986, -12734, 9803, 0},
        },
        .tris = {
            {{0, 0, 5, 3}, {127, 127, 127, 0}}, {{0, 14, 20, 24}, {127, 127, 127, 0}},
            {{0, 0, 7, 5}, {127, 127, 127, 0}}, {{0, 20, 14, 19}, {127, 127, 127, 0}},
            {{0, 0, 9, 7}, {127, 127, 127, 0}}, {{0, 0, 3, 9}, {127, 127, 127, 0}},
            {{0, 18, 1, 17}, {127, 127, 127, 0}}, {{0, 11, 12, 17}, {127, 127, 127, 0}},
            {{0, 13, 10, 20}, {127, 127, 127, 0}}, {{0, 22, 13, 20}, {127, 127, 127, 0}},
            {{0, 21, 18, 17}, {127, 127, 127, 0}}, {{0, 21, 13, 22}, {127, 127, 127, 0}},
            {{0, 20, 19, 22}, {127, 127, 127, 0}}, {{0, 20, 10, 11}, {127, 127, 127, 0}},
            {{0, 11, 17, 23}, {127, 127, 127, 0}}, {{0, 24, 20, 11}, {127, 127, 127, 0}},
            {{0, 23, 24, 11}, {127, 127, 127, 0}}, {{0, 23, 17, 1}, {127, 127, 127, 0}},
            {{0, 27, 16, 14}, {127, 127, 127, 0}}, {{0, 25, 23, 1}, {127, 127, 127, 0}},
            {{0, 1, 15, 28}, {127, 127, 127, 0}}, {{0, 14, 24, 26}, {127, 127, 127, 0}},
            {{0, 1, 28, 25}, {127, 127, 127, 0}}, {{0, 26, 27, 14}, {127, 127, 127, 0}},
        },
        .quads = {
            {{19, 14, 1, 18}, {127, 127, 127, 0}}, {{12, 2, 4, 13}, {127, 127, 127, 0}},
            {{3, 5, 4, 2}, {127, 127, 127, 0}}, {{10, 13, 4, 6}, {127, 127, 127, 0}},
            {{7, 6, 4, 5}, {127, 127, 127, 0}}, {{11, 10, 6, 8}, {127, 127, 127, 0}},
            {{9, 8, 6, 7}, {127, 127, 127, 0}}, {{15, 16, 27, 28}, {127, 127, 127, 0}},
            {{11, 8, 2, 12}, {127, 127, 127, 0}}, {{9, 3, 2, 8}, {127, 127, 127, 0}},
            {{15, 1, 14, 16}, {127, 127, 127, 0}}, {{22, 19, 18, 21}, {127, 127, 127, 0}},
            {{12, 13, 21, 17}, {127, 127, 127, 0}}, {{24, 23, 25, 26}, {127, 127, 127, 0}},
            {{26, 25, 28, 27}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {817, -7544, 312}, 0},
    },
    /* node 29: type 4, parent 24, next sibling -1, first child 30, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 12, .quad_count = 6,
            .bbox = {{-3312, -3717, -1932, 0}, {3312, 2166, 2708, 0}, {-3312, -3717, -1932, 0}, {3312, -3717, -1932, 0}, {-3312, -3717, 2708, 0}, {-3312, 2166, -1932, 0}} },
        .vertices = {
            {-3312, -943, -1932, 0}, {-2330, -3101, 2424, 0}, {-3238, 1323, -1767, 0},
            {-2753, 1064, 1785, 0}, {3312, -943, -1932, 0}, {2330, -3101, 2424, 0},
            {3238, 1323, -1767, 0}, {2753, 1064, 1785, 0}, {0, 2167, 200, 0}, {0, -3718, -102, 0},
            {2748, -2608, -1470, 0}, {-2748, -2608, -1470, 0}, {-2861, -753, 2709, 0},
            {2861, -753, 2709, 0},
        },
        .tris = {
            {{0, 12, 1, 0}, {127, 127, 127, 0}}, {{0, 11, 0, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 7}, {127, 127, 127, 0}}, {{0, 8, 3, 2}, {127, 127, 127, 0}},
            {{0, 7, 3, 8}, {127, 127, 127, 0}}, {{0, 2, 6, 8}, {127, 127, 127, 0}},
            {{0, 10, 9, 5}, {127, 127, 127, 0}}, {{0, 1, 5, 9}, {127, 127, 127, 0}},
            {{0, 11, 9, 10}, {127, 127, 127, 0}}, {{0, 5, 4, 10}, {127, 127, 127, 0}},
            {{0, 1, 9, 11}, {127, 127, 127, 0}}, {{0, 4, 5, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 7, 13, 12}, {127, 127, 127, 0}}, {{7, 6, 4, 13}, {127, 127, 127, 0}},
            {{2, 0, 4, 6}, {127, 127, 127, 0}}, {{10, 4, 0, 11}, {127, 127, 127, 0}},
            {{5, 1, 12, 13}, {127, 127, 127, 0}}, {{3, 12, 0, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 5023, -311}, 0},
    },
    /* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-532, -7135, -1176, 0}, {1820, 1022, 1176, 0}, {-532, -7135, 0, 0}, {644, -7135, -1176, 0}, {644, -7135, 1176, 0}, {-532, 1022, 0, 0}} },
        .vertices = {
            {644, -7135, 0, 0}, {644, 1022, 0, 0}, {1681, -5983, 0, 0}, {1820, 257, 0, 0},
            {644, -5983, 1004, 0}, {644, 257, 1176, 0}, {-393, -5983, 0, 0}, {-532, 257, 0, 0},
            {644, -5983, -1004, 0}, {644, 257, -1176, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 4, 5, 3}, {127, 127, 127, 0}}, {{6, 7, 5, 4}, {127, 127, 127, 0}},
            {{6, 8, 9, 7}, {127, 127, 127, 0}}, {{2, 3, 9, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-3594, 557, -143}, 0},
    },
    /* node 31: type 4, parent 29, next sibling 32, first child 33, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-532, -7135, -1176, 0}, {1820, 1022, 1176, 0}, {-532, -7135, 0, 0}, {644, -7135, -1176, 0}, {644, -7135, 1176, 0}, {-532, 1022, 0, 0}} },
        .vertices = {
            {644, -7135, 0, 0}, {644, 1022, 0, 0}, {1681, -5983, 0, 0}, {1820, 257, 0, 0},
            {644, -5983, -1004, 0}, {644, 257, -1176, 0}, {-393, -5983, 0, 0}, {-532, 257, 0, 0},
            {644, -5983, 1004, 0}, {644, 257, 1176, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 3, 5, 4}, {127, 127, 127, 0}}, {{6, 4, 5, 7}, {127, 127, 127, 0}},
            {{6, 7, 9, 8}, {127, 127, 127, 0}}, {{2, 8, 9, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3594, 557, -143}, 0},
    },
    /* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 22, .tri_count = 8, .quad_count = 16,
            .bbox = {{-4398, -502, -2370, 0}, {4398, 16746, 6080, 0}, {-4398, -502, 1855, 0}, {0, -502, -2543, 0}, {0, -502, 6253, 0}, {-4398, 16746, 1855, 0}} },
        .vertices = {
            {0, 16747, -980, 0}, {3234, 2029, 2267, 0}, {4398, 5848, 1855, 0},
            {3197, 10742, 1392, 0}, {0, 5424, -2370, 0}, {0, 10430, -1722, 0},
            {-3234, 2029, 2267, 0}, {-4398, 5848, 1855, 0}, {-3197, 10742, 1392, 0},
            {0, 2360, 5569, 0}, {0, 6272, 6080, 0}, {0, 11055, 4507, 0}, {-809, 1660, -330, 0},
            {-809, 787, 2391, 0}, {809, 787, 2391, 0}, {809, 1660, -330, 0}, {809, 1148, 1121, 0},
            {-809, 1148, 1121, 0}, {-809, -503, 631, 0}, {809, -503, 631, 0}, {-809, 9, -820, 0},
            {809, 9, -820, 0},
        },
        .tris = {
            {{0, 0, 5, 3}, {127, 127, 127, 0}}, {{0, 12, 15, 4}, {127, 127, 127, 0}},
            {{0, 0, 8, 5}, {127, 127, 127, 0}}, {{0, 13, 6, 9}, {127, 127, 127, 0}},
            {{0, 0, 11, 8}, {127, 127, 127, 0}}, {{0, 14, 9, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 11}, {127, 127, 127, 0}}, {{0, 9, 14, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{16, 14, 1, 15}, {127, 127, 127, 0}}, {{1, 2, 4, 15}, {127, 127, 127, 0}},
            {{5, 4, 2, 3}, {127, 127, 127, 0}}, {{13, 14, 16, 17}, {127, 127, 127, 0}},
            {{5, 8, 7, 4}, {127, 127, 127, 0}}, {{9, 6, 7, 10}, {127, 127, 127, 0}},
            {{11, 3, 2, 10}, {127, 127, 127, 0}}, {{9, 10, 2, 1}, {127, 127, 127, 0}},
            {{11, 10, 7, 8}, {127, 127, 127, 0}}, {{17, 12, 6, 13}, {127, 127, 127, 0}},
            {{6, 12, 4, 7}, {127, 127, 127, 0}}, {{21, 20, 18, 19}, {127, 127, 127, 0}},
            {{18, 17, 16, 19}, {127, 127, 127, 0}}, {{18, 20, 12, 17}, {127, 127, 127, 0}},
            {{21, 19, 16, 15}, {127, 127, 127, 0}}, {{15, 12, 20, 21}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1576, 146}, 0},
    },
    /* node 33: type 4, parent 31, next sibling -1, first child 34, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-1073, -7581, -905, 0}, {1073, 1162, 1064, 0}, {-1073, -7581, 79, 0}, {52, -7581, -992, 0}, {-52, -7581, 1151, 0}, {-1073, 1162, 79, 0}} },
        .vertices = {
            {0, 1163, 0, 0}, {0, -7581, 0, 0}, {1073, 128, 80, 0}, {856, -6816, 0, 0},
            {0, -63, 1065, 0}, {0, -6816, 739, 0}, {-1073, 128, 80, 0}, {-856, -6816, 0, 0},
            {0, 320, -906, 0}, {0, -6816, -739, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 4, 2, 3}, {127, 127, 127, 0}}, {{5, 7, 6, 4}, {127, 127, 127, 0}},
            {{7, 9, 8, 6}, {127, 127, 127, 0}}, {{3, 2, 8, 9}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {414, -6281, 0}, 0},
    },
    /* node 34: type 4, parent 33, next sibling -1, first child -1, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-885, -7326, -1970, 0}, {885, 983, 1970, 0}, {-1386, -7326, 1398, 0}, {-136, -7326, -2094, 0}, {210, -7326, 1970, 0}, {-1386, 983, 1398, 0}} },
        .vertices = {
            {-759, -7326, 0, 0}, {0, 983, 0, 0}, {209, -6796, 0, 0}, {886, 117, 0, 0},
            {-315, -6590, -1561, 0}, {0, 117, -1070, 0}, {-839, -6383, 0, 0}, {-886, 117, 0, 0},
            {-315, -6590, 1561, 0}, {0, 117, 1070, 0}, {-411, -4126, 0, 0}, {210, -3944, -1970, 0},
            {210, -3944, 1970, 0}, {831, -3761, 0, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 5, 11, 13}, {127, 127, 127, 0}}, {{5, 7, 10, 11}, {127, 127, 127, 0}},
            {{9, 12, 10, 7}, {127, 127, 127, 0}}, {{3, 13, 12, 9}, {127, 127, 127, 0}},
            {{6, 10, 12, 8}, {127, 127, 127, 0}}, {{8, 12, 13, 2}, {127, 127, 127, 0}},
            {{4, 2, 13, 11}, {127, 127, 127, 0}}, {{6, 4, 11, 10}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-17, -7003, 0}, 0},
    },
    /* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-1073, -7581, -1064, 0}, {1073, 1162, 905, 0}, {-1073, -7581, -79, 0}, {52, -7581, -1151, 0}, {-52, -7581, 992, 0}, {-1073, 1162, -79, 0}} },
        .vertices = {
            {0, 1163, 0, 0}, {0, -7581, 0, 0}, {1073, 128, -80, 0}, {856, -6816, 0, 0},
            {0, -63, -1065, 0}, {0, -6816, -739, 0}, {-1073, 128, -80, 0}, {-856, -6816, 0, 0},
            {0, 320, 906, 0}, {0, -6816, 739, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 3, 2, 4}, {127, 127, 127, 0}}, {{5, 4, 6, 7}, {127, 127, 127, 0}},
            {{7, 6, 8, 9}, {127, 127, 127, 0}}, {{3, 9, 8, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {414, -6281, 0}, 0},
    },
    /* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-885, -7326, -1970, 0}, {885, 983, 1970, 0}, {-1386, -7326, -1398, 0}, {210, -7326, -1970, 0}, {-136, -7326, 2094, 0}, {-1386, 983, -1398, 0}} },
        .vertices = {
            {-759, -7326, 0, 0}, {0, 983, 0, 0}, {209, -6796, 0, 0}, {886, 117, 0, 0},
            {-315, -6590, 1561, 0}, {0, 117, 1070, 0}, {-839, -6383, 0, 0}, {-886, 117, 0, 0},
            {-315, -6590, -1561, 0}, {0, 117, -1070, 0}, {-411, -4126, 0, 0}, {210, -3944, 1970, 0},
            {210, -3944, -1970, 0}, {831, -3761, 0, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 13, 11, 5}, {127, 127, 127, 0}}, {{5, 11, 10, 7}, {127, 127, 127, 0}},
            {{9, 7, 10, 12}, {127, 127, 127, 0}}, {{3, 9, 12, 13}, {127, 127, 127, 0}},
            {{6, 8, 12, 10}, {127, 127, 127, 0}}, {{8, 2, 13, 12}, {127, 127, 127, 0}},
            {{4, 11, 13, 2}, {127, 127, 127, 0}}, {{6, 10, 11, 4}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-17, -7003, 0}, 0},
    },
};
