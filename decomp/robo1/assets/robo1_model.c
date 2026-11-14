/* BAG1 Robo-Z model (USA): BAG1 PLAYER2/P_ROBOA2.DFS child 0 in the BAG2 layout (bag1conv). */
/* Generated once by tools/robo1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 19 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[47];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[48]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group3;  /* B group */
    u32 copy_out[10];
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[29];
    Bag2NodeTransform transform;
} Robo1ModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[11];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;  /* B group */
    u32 copy_out[11];
    u32 copy_in[10];
    Bag2Prim06 prims06[7];
    Bag2Prim07 prims07[7];
    Bag2NodeTransform transform;
} Robo1ModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group1;  /* B group */
    u32 copy_out[6];
    Bag2Prim06 prims06[6];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Robo1ModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group1;  /* B group */
    u32 copy_out[6];
    Bag2Prim06 prims06[6];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Robo1ModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group4;
    u32 copy_out[11];
    u32 copy_in[6];
    Bag2Prim06 prims06[17];
    Bag2Prim07 prims07[6];
    Bag2Prim12 prims12[14];
    Bag2Prim13 prims13[2];
    Bag2NodeTransform transform;
} Robo1ModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[32];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[30]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    u32 copy_in[11];
    Bag2Prim01 prims01[3];
    Bag2Prim04 prims04[12];
    Bag2Prim06 prims06[25];
    Bag2Prim07 prims07[15];
    Bag2NodeTransform transform;
} Robo1ModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group4;
    u32 copy_out[11];
    u32 copy_in[6];
    Bag2Prim06 prims06[17];
    Bag2Prim07 prims07[6];
    Bag2Prim12 prims12[14];
    Bag2Prim13 prims13[2];
    Bag2NodeTransform transform;
} Robo1ModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[32];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group3;
    u32 copy_in[11];
    Bag2Prim01 prims01[3];
    Bag2Prim04 prims04[12];
    Bag2Prim06 prims06[25];
    Bag2Prim07 prims07[15];
    Bag2NodeTransform transform;
} Robo1ModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[9];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    u32 copy_out[9];
    u32 copy_in[2];
    Bag2Prim08 prims08[4];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Robo1ModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[18];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    u32 copy_out[4];
    u32 copy_in[12];
    Bag2Prim06 prims06[15];
    Bag2Prim07 prims07[4];
    Bag2Prim12 prims12[15];
    Bag2Prim13 prims13[2];
    Bag2NodeTransform transform;
} Robo1ModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[18];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    u32 copy_out[4];
    u32 copy_in[12];
    Bag2Prim06 prims06[15];
    Bag2Prim07 prims07[4];
    Bag2Prim12 prims12[15];
    Bag2Prim13 prims13[2];
    Bag2NodeTransform transform;
} Robo1ModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    u32 copy_in[11];
    Bag2Prim06 prims06[18];
    Bag2Prim07 prims07[16];
    Bag2Prim16 prims16[7];
    Bag2NodeTransform transform;
} Robo1ModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[158];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[57]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[46]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group5;
    Bag2Prim04 prims04[8];
    Bag2Prim06 prims06[73];
    Bag2Prim07 prims07[58];
    Bag2Prim10 prims10[42];
    Bag2Prim11 prims11[9];
    Bag2Prim12 prims12[40];
    Bag2Prim13 prims13[4];
    Bag2Prim16 prims16[7];
    Bag2NodeTransform transform;
} Robo1ModelNode12;

/* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[49];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group1;  /* B group */
    u32 copy_out[6];
    Bag2Prim06 prims06[49];
    Bag2Prim07 prims07[13];
    Bag2Prim16 prims16[15];
    Bag2NodeTransform transform;
} Robo1ModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[31];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group1;
    u32 copy_in[6];
    Bag2Prim07 prims07[20];
    Bag2Prim13 prims13[4];
    Bag2Prim16 prims16[18];
    Bag2NodeTransform transform;
} Robo1ModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[44];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;  /* B group */
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[26];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1ModelNode15;

/* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[49];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group1;  /* B group */
    u32 copy_out[6];
    Bag2Prim06 prims06[49];
    Bag2Prim07 prims07[13];
    Bag2Prim16 prims16[15];
    Bag2NodeTransform transform;
} Robo1ModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[31];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group1;
    u32 copy_in[6];
    Bag2Prim07 prims07[20];
    Bag2Prim13 prims13[4];
    Bag2Prim16 prims16[18];
    Bag2NodeTransform transform;
} Robo1ModelNode17;

/* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[44];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;  /* B group */
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;  /* B group */
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[26];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1ModelNode18;

/* node 19: type 1, parent -1, next sibling -1, first child 20, next root 23 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[41];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;  /* B group */
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[23];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1ModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[41];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;  /* B group */
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[23];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1ModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[55];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[54]; } group0;  /* B group */
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[33];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1ModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[55];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[54]; } group0;  /* B group */
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[33];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1ModelNode22;

/* node 23: type 4, parent -1, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[18];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Robo1ModelNode23;

/* node 24: type 4, parent 23, next sibling 25, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1ModelNode24;

/* node 25: type 4, parent 23, next sibling 26, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1ModelNode25;

/* node 26: type 4, parent 23, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1ModelNode26;

/* node 27: type 4, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[27];
    Bag2FlatPrim tris[22];
    Bag2FlatPrim quads[14];
    Bag2NodeTransform transform;
} Robo1ModelNode27;

/* node 28: type 4, parent 25, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[27];
    Bag2FlatPrim tris[22];
    Bag2FlatPrim quads[14];
    Bag2NodeTransform transform;
} Robo1ModelNode28;

/* node 29: type 4, parent 24, next sibling -1, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[12];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Robo1ModelNode29;

/* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[18];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Robo1ModelNode30;

/* node 31: type 4, parent 29, next sibling 32, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[18];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Robo1ModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[22];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[16];
    Bag2NodeTransform transform;
} Robo1ModelNode32;

/* node 33: type 4, parent 31, next sibling -1, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1ModelNode33;

/* node 34: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Robo1ModelNode34;

/* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1ModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Robo1ModelNode36;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[37];
    Robo1ModelNode00 node00;
    Robo1ModelNode01 node01;
    Robo1ModelNode02 node02;
    Robo1ModelNode03 node03;
    Robo1ModelNode04 node04;
    Robo1ModelNode05 node05;
    Robo1ModelNode06 node06;
    Robo1ModelNode07 node07;
    Robo1ModelNode08 node08;
    Robo1ModelNode09 node09;
    Robo1ModelNode10 node10;
    Robo1ModelNode11 node11;
    Robo1ModelNode12 node12;
    Robo1ModelNode13 node13;
    Robo1ModelNode14 node14;
    Robo1ModelNode15 node15;
    Robo1ModelNode16 node16;
    Robo1ModelNode17 node17;
    Robo1ModelNode18 node18;
    Robo1ModelNode19 node19;
    Robo1ModelNode20 node20;
    Robo1ModelNode21 node21;
    Robo1ModelNode22 node22;
    Robo1ModelNode23 node23;
    Robo1ModelNode24 node24;
    Robo1ModelNode25 node25;
    Robo1ModelNode26 node26;
    Robo1ModelNode27 node27;
    Robo1ModelNode28 node28;
    Robo1ModelNode29 node29;
    Robo1ModelNode30 node30;
    Robo1ModelNode31 node31;
    Robo1ModelNode32 node32;
    Robo1ModelNode33 node33;
    Robo1ModelNode34 node34;
    Robo1ModelNode35 node35;
    Robo1ModelNode36 node36;
} Robo1Model;
_Static_assert(sizeof(Robo1Model) == 46796, "Robo1Model: model block size");

const Robo1Model robo1_model = {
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
            .vertex_count = 47, .normal_base = 0, .group_count_a = 2, .group_count_b = 2, .copy_out_count = 10, .copy_in_count = 0,
            .prim_count = {[6] = 26, [7] = 29},
            .bbox = {
                {-2331, -1518, -1570, 0}, {2331, 1518, 1618, 0}, {-2331, -1518, -1570, 0},
                {2331, -1518, -1570, 0}, {-2331, -1518, 1618, 0}, {-2331, 1518, -1570, 0},
            },
        },
        .vertices = {
            {-1518, 1518, -165, 0}, {-480, 1182, 1366, 0}, {-183, 665, 1619, 0},
            {-1004, 1508, -978, 0}, {-1438, 1122, -1379, 0}, {-747, -80, 1001, 0},
            {-351, -1518, 1010, 0}, {-2332, 1053, -453, 0}, {-2033, -134, -1526, 0},
            {-1237, -252, 1089, 0}, {-431, -1363, -1114, 0}, {-1929, 658, 821, 0},
            {-962, -82, 1086, 0}, {-2041, 1332, -355, 0}, {-1831, -22, -1570, 0},
            {-75, -1295, -1127, 0}, {-1688, 37, -1516, 0}, {-1635, 1290, -332, 0},
            {-1648, 988, 863, 0}, {-1138, 795, 1381, 0}, {1518, 1518, -165, 0},
            {480, 1182, 1366, 0}, {1158, 1202, 1212, 0}, {747, -80, 1001, 0}, {351, -1518, 1010, 0},
            {2332, 1053, -453, 0}, {2033, -134, -1526, 0}, {1237, -252, 1089, 0},
            {431, -1363, -1114, 0}, {1929, 658, 821, 0}, {962, -82, 1086, 0}, {2041, 1332, -355, 0},
            {1831, -22, -1570, 0}, {1635, 1290, -332, 0}, {1648, 988, 863, 0}, {1138, 795, 1381, 0},
            {0, -1451, 1024, 0}, {0, -1451, 1029, 0}, {-1302, 961, 775, 0}, {1302, 961, 775, 0},
            {-1158, 1202, 1212, 0}, {0, -1449, 1029, 0}, {183, 665, 1619, 0}, {1004, 1508, -978, 0},
            {1438, 1122, -1379, 0}, {75, -1295, -1127, 0}, {1688, 37, -1516, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 19}, {
            {2001, 1767, 5534, 0}, {748, 1018, 6013, 0}, {-1853, 5676, -1448, 0},
            {32, 1822, -5867, 0}, {671, -1043, -6017, 0}, {652, 1039, -6020, 0},
            {674, 5855, -1734, 0}, {-922, 3811, 4730, 0}, {-2001, 1767, 5534, 0},
            {-748, 1018, 6013, 0}, {1853, 5676, -1448, 0}, {-32, 1822, -5867, 0},
            {-674, 5855, -1734, 0}, {922, 3811, 4730, 0}, {1374, 4549, 3894, 0},
            {-1374, 4549, 3894, 0}, {0, 512, 6123, 0}, {-671, -1043, -6017, 0},
            {-652, 1039, -6020, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 48}, {
            {-5255, 3183, 34, 0}, {-1153, 2172, 5631, 0}, {-1634, -1106, 5819, 0},
            {-1847, 4894, -3222, 0}, {-2853, 3525, -4146, 0}, {-3817, -2718, 3973, 0},
            {-2007, -5054, 2859, 0}, {-5717, 2206, -446, 0}, {-5027, -2547, -2448, 0},
            {-3903, -2922, 3739, 0}, {-2549, -5306, -1760, 0}, {-5000, -277, 3559, 0},
            {748, 1018, 6013, 0}, {-1853, 5676, -1448, 0}, {32, 1822, -5867, 0},
            {786, -4513, -4094, 0}, {-1900, 1512, -5644, 0}, {-5540, 2615, -468, 0},
            {-922, 3811, 4730, 0}, {-4441, -979, 4131, 0}, {5255, 3183, 34, 0},
            {1153, 2172, 5631, 0}, {4882, 1312, 3491, 0}, {3817, -2718, 3973, 0},
            {2007, -5054, 2859, 0}, {5717, 2206, -446, 0}, {5027, -2547, -2448, 0},
            {3903, -2922, 3739, 0}, {2549, -5306, -1760, 0}, {5000, -277, 3559, 0},
            {-748, 1018, 6013, 0}, {1853, 5676, -1448, 0}, {-32, 1822, -5867, 0},
            {5540, 2615, -468, 0}, {922, 3811, 4730, 0}, {4441, -979, 4131, 0}, {0, -6126, -473, 0},
            {0, -4626, 4043, 0}, {-5940, -509, 1483, 0}, {5940, -509, 1483, 0},
            {-4882, 1312, 3491, 0}, {0, -1841, 5862, 0}, {0, -634, 6111, 0}, {1634, -1106, 5819, 0},
            {1847, 4894, -3222, 0}, {2853, 3525, -4146, 0}, {-786, -4513, -4094, 0},
            {1900, 1512, -5644, 0},
        } },
        .group2 = { {{63, 63, 63, 3}, 4}, {
            {-1076, 2027, 5255, 0}, {-1525, -1032, 5431, 0}, {1076, 2027, 5255, 0},
            {1525, -1032, 5431, 0},
        } },
        .group3 = { {{102, 102, 102, 3}, 10}, {
            {-6306, 3819, 40, 0}, {-1384, 2606, 6757, 0}, {-1961, -1327, 6982, 0},
            {-2216, 5873, -3867, 0}, {6306, 3819, 40, 0}, {1384, 2606, 6757, 0},
            {5859, 1575, 4190, 0}, {-5859, 1575, 4190, 0}, {1961, -1327, 6982, 0},
            {2216, 5873, -3867, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 2), BAG2_COPY_OUT(1, 1), BAG2_COPY_OUT(40, 40), BAG2_COPY_OUT(0, 0),
            BAG2_COPY_OUT(3, 3), BAG2_COPY_OUT(43, 43), BAG2_COPY_OUT(20, 20),
            BAG2_COPY_OUT(22, 22), BAG2_COPY_OUT(21, 21), BAG2_COPY_OUT(42, 42),
        },
        .prims06 = {
            {{0, 2, 42, 41}, {21, 62, 60}, {0, 0}},
            {{0, 10, 8, 9}, {29, 27, 28}, {0, 0}},
            {{0, 8, 7, 11}, {27, 26, 30}, {0, 0}},
            {{0, 5, 38, 19}, {24, 57, 38}, {0, 0}},
            {{0, 45, 15, 36}, {65, 34, 55}, {0, 0}},
            {{0, 11, 9, 8}, {30, 28, 27}, {0, 0}},
            {{0, 9, 6, 10}, {28, 25, 29}, {0, 0}},
            {{0, 19, 38, 40}, {38, 57, 59}, {0, 0}},
            {{0, 15, 16, 14}, {4, 5, 3}, {0, 0}},
            {{0, 37, 12, 37}, {56, 31, 61}, {0, 0}},
            {{0, 15, 37, 36}, {34, 56, 55}, {0, 0}},
            {{0, 4, 17, 16}, {23, 36, 35}, {0, 0}},
            {{0, 12, 5, 37}, {1, 0, 16}, {0, 0}},
            {{0, 19, 2, 5}, {38, 21, 24}, {0, 0}},
            {{0, 27, 26, 28}, {46, 45, 47}, {0, 0}},
            {{0, 29, 25, 26}, {48, 44, 45}, {0, 0}},
            {{0, 35, 39, 23}, {54, 58, 42}, {0, 0}},
            {{0, 23, 42, 35}, {42, 62, 54}, {0, 0}},
            {{0, 26, 27, 29}, {45, 46, 48}, {0, 0}},
            {{0, 28, 24, 27}, {47, 43, 46}, {0, 0}},
            {{0, 22, 39, 35}, {41, 58, 54}, {0, 0}},
            {{0, 32, 46, 45}, {11, 18, 17}, {0, 0}},
            {{0, 37, 24, 37}, {61, 43, 56}, {0, 0}},
            {{0, 36, 28, 45}, {55, 47, 65}, {0, 0}},
            {{0, 37, 23, 30}, {16, 8, 9}, {0, 0}},
            {{0, 46, 33, 44}, {66, 52, 64}, {0, 0}},
        },
        .prims07 = {
            {{16, 17, 13, 14}, {3, 2, 6, 5}},
            {{9, 12, 37, 6}, {25, 56, 31, 28}},
            {{6, 37, 15, 10}, {29, 34, 56, 25}},
            {{4, 16, 46, 44}, {64, 66, 35, 23}},
            {{38, 18, 13, 17}, {6, 2, 7, 14}},
            {{45, 46, 16, 15}, {34, 35, 66, 65}},
            {{43, 3, 4, 44}, {64, 23, 22, 63}},
            {{17, 4, 3, 0}, {19, 22, 23, 36}},
            {{17, 0, 40, 38}, {57, 59, 19, 36}},
            {{41, 37, 5, 2}, {21, 24, 61, 60}},
            {{13, 18, 11, 7}, {26, 30, 37, 32}},
            {{8, 10, 15, 14}, {33, 34, 29, 27}},
            {{9, 11, 18, 12}, {31, 37, 30, 28}},
            {{8, 14, 13, 7}, {26, 32, 33, 27}},
            {{22, 35, 42, 21}, {40, 62, 54, 41}},
            {{5, 12, 18, 38}, {14, 7, 1, 0}},
            {{40, 1, 2, 19}, {38, 21, 20, 59}},
            {{46, 32, 31, 33}, {12, 10, 11, 18}},
            {{23, 39, 34, 30}, {9, 13, 15, 8}},
            {{27, 24, 37, 30}, {49, 61, 43, 46}},
            {{37, 24, 28, 36}, {55, 47, 43, 56}},
            {{39, 33, 31, 34}, {13, 10, 12, 15}},
            {{26, 25, 31, 32}, {51, 50, 44, 45}},
            {{27, 30, 34, 29}, {48, 53, 49, 46}},
            {{33, 20, 43, 44}, {64, 63, 39, 52}},
            {{33, 39, 22, 20}, {39, 41, 58, 52}},
            {{41, 42, 23, 37}, {61, 42, 62, 60}},
            {{31, 25, 29, 34}, {53, 48, 44, 50}},
            {{26, 32, 45, 28}, {47, 65, 51, 45}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 24522, -124}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 11, .normal_base = 81, .group_count_a = 1, .group_count_b = 2, .copy_out_count = 11, .copy_in_count = 10,
            .prim_count = {[6] = 7, [7] = 7},
            .bbox = {
                {-1856, -1372, -1831, 0}, {1856, 908, 1525, 0}, {-1856, -1372, -1831, 0},
                {1856, -1372, -1831, 0}, {-1856, -1372, 1525, 0}, {-1856, 908, -1831, 0},
            },
        },
        .vertices = {
            {1260, 864, -1832, 0}, {-1260, 864, -1832, 0}, {1857, 705, -840, 0},
            {-1857, 705, -840, 0}, {1520, 605, 852, 0}, {438, 908, 1526, 0}, {-438, 908, 1526, 0},
            {-1520, 605, 852, 0}, {580, 594, 1034, 0}, {-580, 594, 1034, 0}, {0, 864, -1832, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 11}, {
            {2824, -1584, -5221, 0}, {-2824, -1584, -5221, 0}, {5796, -1701, -1122, 0},
            {-5796, -1701, -1122, 0}, {4210, -1617, 4173, 0}, {3806, -1288, 4648, 0},
            {-3806, -1288, 4648, 0}, {-4210, -1617, 4173, 0}, {3637, -1098, 4828, 0},
            {-3637, -1098, 4828, 0}, {0, -1205, -6025, 0},
        } },
        .group1 = { {{63, 63, 63, 3}, 2}, {
            {5335, -698, 1982, 0}, {-5336, -698, 1982, 0},
        } },
        .group2 = { {{102, 102, 102, 3}, 3}, {
            {3389, -1901, -6265, 0}, {-3389, -1901, -6265, 0}, {0, -1446, -7230, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(9, 265), BAG2_COPY_OUT(7, 263),
            BAG2_COPY_OUT(3, 259), BAG2_COPY_OUT(1, 257), BAG2_COPY_OUT(10, 266),
            BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(4, 260),
            BAG2_COPY_OUT(8, 264), BAG2_COPY_OUT(5, 261),
        },
        .copy_in = {
            BAG2_COPY_IN(20, 11), BAG2_COPY_IN(21, 12), BAG2_COPY_IN(42, 13), BAG2_COPY_IN(2, 14),
            BAG2_COPY_IN(40, 15), BAG2_COPY_IN(22, 16), BAG2_COPY_IN(3, 17), BAG2_COPY_IN(43, 18),
            BAG2_COPY_IN(0, 19), BAG2_COPY_IN(1, 20),
        },
        .prims06 = {
            {{0, 6, 14, 20}, {67, 68, 67}, {0, 0}},
            {{0, 5, 8, 12}, {69, 92, 69}, {0, 0}},
            {{0, 18, 0, 10}, {80, 94, 96}, {0, 0}},
            {{0, 20, 9, 6}, {67, 93, 67}, {0, 0}},
            {{0, 12, 13, 5}, {69, 70, 69}, {0, 0}},
            {{0, 10, 1, 17}, {96, 95, 74}, {0, 0}},
            {{0, 10, 17, 18}, {96, 74, 80}, {0, 0}},
        },
        .prims07 = {
            {{16, 12, 8, 4}, {77, 76, 76, 77}},
            {{13, 14, 6, 5}, {79, 79, 73, 79}},
            {{11, 2, 0, 18}, {80, 94, 75, 75}},
            {{19, 17, 1, 3}, {71, 95, 74, 71}},
            {{11, 16, 4, 2}, {75, 77, 77, 75}},
            {{15, 7, 9, 20}, {72, 72, 78, 78}},
            {{19, 3, 7, 15}, {78, 78, 71, 71}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2037, 575}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 97, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
            .prim_count = {[6] = 6, [7] = 12},
            .bbox = {
                {-1267, -8579, -1500, 0}, {1267, 557, 1433, 0}, {-1267, -8579, -1500, 0},
                {1267, -8579, -1500, 0}, {-1267, -8579, 1433, 0}, {-1267, 557, -1500, 0},
            },
        },
        .vertices = {
            {0, 558, 0, 0}, {1268, -8579, -767, 0}, {1023, -481, -650, 0}, {0, -8579, -1500, 0},
            {0, -481, -1301, 0}, {-1268, -8579, -767, 0}, {-1023, -481, -650, 0},
            {-1023, -481, 650, 0}, {0, -481, 1301, 0}, {1023, -481, 650, 0}, {0, -8579, 1433, 0},
            {764, 136, 457, 0}, {0, 136, 915, 0}, {-764, 136, 457, 0}, {764, 136, -457, 0},
            {-764, 136, -457, 0}, {0, 136, -915, 0}, {-1268, -8579, 700, 0}, {1268, -8579, 700, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 6}, {
            {5348, 193, -3018, 0}, {0, 176, -6141, 0}, {-5348, 193, -3018, 0}, {0, 125, 6143, 0},
            {-5349, 168, 3018, 0}, {5349, 168, 3018, 0},
        } },
        .group1 = { {{63, 63, 63, 3}, 19}, {
            {0, 5734, 0, 0}, {4992, 180, -2817, 0}, {4842, 1490, -2686, 0}, {0, 164, -5732, 0},
            {0, 1629, -5498, 0}, {-4992, 180, -2817, 0}, {-4842, 1491, -2686, 0},
            {-4845, 1479, 2687, 0}, {0, 1607, 5505, 0}, {4845, 1479, 2687, 0}, {0, 117, 5733, 0},
            {3424, 4198, 1880, 0}, {0, 4323, 3768, 0}, {-3424, 4198, 1880, 0},
            {3424, 4198, -1880, 0}, {-3424, 4198, -1880, 0}, {0, 4323, -3768, 0},
            {-4992, 157, 2817, 0}, {4992, 157, 2817, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 522), BAG2_COPY_OUT(17, 529), BAG2_COPY_OUT(5, 517),
            BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(1, 513), BAG2_COPY_OUT(18, 530),
        },
        .prims06 = {
            {{0, 0, 16, 14}, {103, 119, 117}, {0, 0}},
            {{0, 0, 15, 16}, {103, 118, 119}, {0, 0}},
            {{0, 0, 13, 15}, {103, 116, 118}, {0, 0}},
            {{0, 0, 14, 11}, {103, 117, 114}, {0, 0}},
            {{0, 0, 12, 13}, {103, 115, 116}, {0, 0}},
            {{0, 0, 11, 12}, {103, 114, 115}, {0, 0}},
        },
        .prims07 = {
            {{14, 16, 4, 2}, {105, 107, 119, 117}},
            {{4, 3, 1, 2}, {105, 104, 106, 107}},
            {{4, 6, 5, 3}, {106, 108, 109, 107}},
            {{6, 7, 17, 5}, {108, 120, 110, 109}},
            {{8, 10, 17, 7}, {110, 120, 113, 111}},
            {{9, 2, 1, 18}, {121, 104, 105, 112}},
            {{8, 9, 18, 10}, {113, 121, 112, 111}},
            {{11, 9, 8, 12}, {115, 111, 112, 114}},
            {{13, 12, 8, 7}, {110, 111, 115, 116}},
            {{11, 14, 2, 9}, {112, 105, 117, 114}},
            {{15, 13, 7, 6}, {109, 110, 116, 118}},
            {{15, 6, 4, 16}, {119, 107, 109, 118}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1466, -675, -301}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 122, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
            .prim_count = {[6] = 6, [7] = 12},
            .bbox = {
                {-1267, -8579, -1433, 0}, {1267, 557, 1500, 0}, {-1267, -8579, -1433, 0},
                {1267, -8579, -1433, 0}, {-1267, -8579, 1500, 0}, {-1267, 557, -1433, 0},
            },
        },
        .vertices = {
            {0, 558, 0, 0}, {1268, -8579, 767, 0}, {1023, -481, 650, 0}, {0, -8579, 1500, 0},
            {0, -481, 1301, 0}, {-1268, -8579, 767, 0}, {-1023, -481, 650, 0},
            {-1023, -481, -650, 0}, {0, -481, -1301, 0}, {1023, -481, -650, 0},
            {0, -8579, -1433, 0}, {764, 136, -457, 0}, {0, 136, -915, 0}, {-764, 136, -457, 0},
            {764, 136, 457, 0}, {-764, 136, 457, 0}, {0, 136, 915, 0}, {-1268, -8579, -700, 0},
            {1268, -8579, -700, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 6}, {
            {5348, 193, 3018, 0}, {0, 176, 6141, 0}, {-5348, 193, 3018, 0}, {0, 125, -6143, 0},
            {-5349, 168, -3018, 0}, {5349, 168, -3018, 0},
        } },
        .group1 = { {{63, 63, 63, 3}, 19}, {
            {0, 5734, 0, 0}, {4992, 180, 2817, 0}, {4842, 1490, 2686, 0}, {0, 164, 5732, 0},
            {0, 1629, 5498, 0}, {-4992, 180, 2817, 0}, {-4842, 1490, 2686, 0},
            {-4845, 1479, -2687, 0}, {0, 1607, -5505, 0}, {4845, 1479, -2687, 0},
            {0, 117, -5733, 0}, {3424, 4198, -1880, 0}, {0, 4323, -3768, 0},
            {-3424, 4198, -1880, 0}, {3424, 4198, 1880, 0}, {-3424, 4198, 1880, 0},
            {0, 4323, 3768, 0}, {-4992, 157, -2817, 0}, {4992, 157, -2817, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 778), BAG2_COPY_OUT(17, 785), BAG2_COPY_OUT(5, 773),
            BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(1, 769), BAG2_COPY_OUT(18, 786),
        },
        .prims06 = {
            {{0, 14, 16, 0}, {142, 144, 128}, {0, 0}},
            {{0, 16, 15, 0}, {144, 143, 128}, {0, 0}},
            {{0, 15, 13, 0}, {143, 141, 128}, {0, 0}},
            {{0, 11, 14, 0}, {139, 142, 128}, {0, 0}},
            {{0, 13, 12, 0}, {141, 140, 128}, {0, 0}},
            {{0, 12, 11, 0}, {140, 139, 128}, {0, 0}},
        },
        .prims07 = {
            {{14, 2, 4, 16}, {144, 132, 130, 142}},
            {{4, 2, 1, 3}, {131, 129, 130, 132}},
            {{4, 3, 5, 6}, {134, 133, 131, 132}},
            {{6, 5, 17, 7}, {135, 145, 133, 134}},
            {{8, 7, 17, 10}, {138, 145, 135, 136}},
            {{9, 18, 1, 2}, {130, 129, 146, 137}},
            {{8, 10, 18, 9}, {137, 146, 138, 136}},
            {{11, 12, 8, 9}, {137, 136, 140, 139}},
            {{13, 7, 8, 12}, {140, 136, 135, 141}},
            {{11, 9, 2, 14}, {142, 130, 137, 139}},
            {{15, 6, 7, 13}, {141, 135, 134, 143}},
            {{15, 16, 4, 6}, {134, 132, 144, 143}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1467, -675, -301}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 147, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 6,
            .prim_count = {[6] = 17, [7] = 6, [12] = 14, [13] = 2},
            .bbox = {
                {-1962, -11753, -2379, 0}, {1962, 1961, 2702, 0}, {-1962, -11753, -2379, 0},
                {1962, -11753, -2379, 0}, {-1962, -11753, 2702, 0}, {-1962, 1961, -2379, 0},
            },
        },
        .vertices = {
            {-1962, -11754, -99, 0}, {1460, -10252, 894, 0}, {0, -11514, -818, 0},
            {-1460, -10252, 894, 0}, {1962, -11754, -99, 0}, {854, -11592, -236, 0},
            {-1962, -11754, 1888, 0}, {-1962, -10577, 894, 0}, {1962, -11754, 1888, 0},
            {1962, -10577, 894, 0}, {0, -3929, 2703, 0}, {-1873, -3408, 1336, 0},
            {1873, -3408, 1336, 0}, {981, 1564, -1379, 0}, {0, 1080, -2330, 0},
            {892, -614, -1807, 0}, {0, -1130, -2380, 0}, {0, -3430, -1425, 0},
            {1260, -2632, -782, 0}, {0, 1962, -1967, 0}, {-981, 1564, -1379, 0},
            {-892, -614, -1807, 0}, {-1260, -2632, -782, 0}, {-854, -11592, -236, 0},
            {892, -11592, 2025, 0}, {-892, -11592, 2025, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 11}, {
            {6128, -430, 90, 0}, {-6128, -430, 90, 0}, {5762, -312, -2109, 0}, {0, 729, 6101, 0},
            {-5915, 294, 1634, 0}, {5915, 294, 1634, 0}, {5856, -6, -1861, 0},
            {-5856, -6, -1861, 0}, {-5762, -312, -2109, 0}, {3506, -395, 5030, 0},
            {-3506, -395, 5030, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 13}, {
            {0, -335, -4082, 0}, {2121, -287, -3492, 0}, {3136, 640, -2556, 0}, {0, 770, -4023, 0},
            {3108, -293, -2652, 0}, {0, -718, -4033, 0}, {0, -1103, -3945, 0},
            {2956, -518, -2788, 0}, {0, 1560, -3787, 0}, {-3136, 640, -2556, 0},
            {-3108, -293, -2652, 0}, {-2956, -518, -2788, 0}, {-2121, -287, -3492, 0},
        } },
        .group2 = { {{33, 25, 114, 0}, 6}, {
            {-1797, 4354, -5672, 0}, {2842, 6803, -13, 0}, {-2842, 6803, -13, 0},
            {1797, 4354, -5672, 0}, {-1841, 4357, 5655, 0}, {1841, 4357, 5655, 0},
        } },
        .group3 = { {{33, 25, 114, 0}, 3}, {
            {-2032, 2622, 5172, 0}, {-941, 2365, 5592, 0}, {2606, 2172, 5122, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 6}, {
            {-999, 2419, -3151, 0}, {999, 2419, -3151, 0}, {-1023, 2421, 3142, 0},
            {-1579, 3780, -7, 0}, {1023, 2421, 3142, 0}, {1579, 3780, -7, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 1026), BAG2_COPY_OUT(23, 1047), BAG2_COPY_OUT(0, 1024),
            BAG2_COPY_OUT(7, 1031), BAG2_COPY_OUT(6, 1030), BAG2_COPY_OUT(25, 1049),
            BAG2_COPY_OUT(24, 1048), BAG2_COPY_OUT(8, 1032), BAG2_COPY_OUT(9, 1033),
            BAG2_COPY_OUT(4, 1028), BAG2_COPY_OUT(5, 1029),
        },
        .copy_in = {
            BAG2_COPY_IN(778, 26), BAG2_COPY_IN(769, 27), BAG2_COPY_IN(785, 28),
            BAG2_COPY_IN(773, 29), BAG2_COPY_IN(771, 30), BAG2_COPY_IN(786, 31),
        },
        .prims06 = {
            {{0, 31, 18, 12}, {127, 153, 152}, {0, 0}},
            {{0, 10, 30, 27}, {150, 123, 122}, {0, 0}},
            {{0, 27, 12, 10}, {122, 152, 150}, {0, 0}},
            {{0, 12, 27, 31}, {152, 122, 127}, {0, 0}},
            {{0, 10, 11, 29}, {150, 151, 124}, {0, 0}},
            {{0, 29, 11, 28}, {124, 151, 126}, {0, 0}},
            {{0, 11, 25, 3}, {151, 157, 148}, {0, 0}},
            {{0, 22, 28, 11}, {154, 126, 151}, {0, 0}},
            {{0, 24, 12, 1}, {156, 152, 147}, {0, 0}},
            {{0, 24, 10, 12}, {156, 150, 152}, {0, 0}},
            {{0, 19, 26, 20}, {178, 125, 179}, {0, 0}},
            {{0, 26, 19, 31}, {125, 178, 127}, {0, 0}},
            {{0, 31, 19, 13}, {127, 178, 177}, {0, 0}},
            {{0, 28, 20, 26}, {126, 179, 125}, {0, 0}},
            {{0, 24, 25, 10}, {156, 157, 150}, {0, 0}},
            {{0, 10, 25, 11}, {150, 157, 151}, {0, 0}},
            {{0, 29, 30, 10}, {124, 123, 150}, {0, 0}},
        },
        .prims07 = {
            {{7, 3, 25, 6}, {175, 175, 173, 173}},
            {{7, 0, 23, 3}, {173, 171, 171, 173}},
            {{9, 8, 24, 1}, {172, 176, 176, 172}},
            {{9, 1, 5, 4}, {174, 174, 172, 172}},
            {{1, 12, 18, 5}, {149, 153, 152, 147}},
            {{3, 23, 22, 11}, {151, 154, 155, 148}},
        },
        .prims12 = {
            {{0, 13, 14, 15}, {160, 161, 162}, {0, 0}, {{127, 7}, {106, 16}, {120, 48}}, 0x00, 1},
            {{0, 16, 17, 15}, {163, 164, 162}, {0, 0}, {{106, 57}, {106, 115}, {120, 48}}, 0x00, 1},
            {{0, 13, 15, 31}, {160, 162, 127}, {0, 0}, {{127, 7}, {120, 48}, {146, 37}}, 0x00, 1},
            {{0, 16, 15, 14}, {163, 162, 161}, {0, 0}, {{106, 57}, {120, 48}, {106, 16}}, 0x00, 1},
            {{0, 15, 17, 18}, {162, 164, 165}, {0, 0}, {{120, 48}, {106, 115}, {139, 99}}, 0x00, 1},
            {{0, 31, 15, 18}, {127, 162, 165}, {0, 0}, {{146, 37}, {120, 48}, {139, 99}}, 0x00, 1},
            {{0, 19, 20, 14}, {166, 167, 161}, {0, 0}, {{106, 1}, {83, 7}, {106, 16}}, 0x00, 1},
            {{0, 14, 20, 21}, {161, 167, 168}, {0, 0}, {{106, 16}, {83, 7}, {92, 48}}, 0x00, 1},
            {{0, 13, 19, 14}, {160, 166, 161}, {0, 0}, {{127, 7}, {106, 1}, {106, 16}}, 0x00, 1},
            {{0, 14, 21, 16}, {161, 168, 163}, {0, 0}, {{106, 16}, {92, 48}, {106, 57}}, 0x00, 1},
            {{0, 16, 21, 17}, {163, 168, 164}, {0, 0}, {{105, 57}, {91, 48}, {105, 113}}, 0x00, 1},
            {{0, 17, 21, 22}, {164, 168, 169}, {0, 0}, {{106, 115}, {92, 48}, {77, 101}}, 0x00, 1},
            {{0, 28, 22, 21}, {126, 169, 168}, {0, 0}, {{66, 38}, {77, 101}, {92, 48}}, 0x00, 1},
            {{0, 28, 21, 20}, {126, 168, 167}, {0, 0}, {{66, 38}, {92, 48}, {83, 7}}, 0x00, 1},
        },
        .prims13 = {
            {{2, 17, 22, 23}, {170, 169, 164, 158}, {{124, 251}, {140, 100}, {106, 115}, {106, 251}}, 0x00, 1, {0, 0}},
            {{2, 5, 18, 17}, {164, 165, 159, 158}, {{106, 115}, {77, 101}, {89, 251}, {106, 251}}, 0x00, 1, {0, 0}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, -8677, -176}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 32, .normal_base = 186, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 11,
            .prim_count = {[1] = 3, [4] = 12, [6] = 25, [7] = 15},
            .bbox = {
                {-2682, -3704, -7627, 0}, {2682, 2317, 2258, 0}, {-2682, -3704, -7627, 0},
                {2682, -3704, -7627, 0}, {-2682, -3704, 2258, 0}, {-2682, 2317, -7627, 0},
            },
        },
        .vertices = {
            {1341, -3704, -7455, 0}, {2683, -3704, -5151, 0}, {-2683, -3704, -5151, 0},
            {-1341, -3704, -7455, 0}, {2313, -2393, -3583, 0}, {-2313, -2393, -3583, 0},
            {-1076, -3704, 2189, 0}, {1076, -3704, 2189, 0}, {926, -2072, 2259, 0},
            {-926, -2072, 2259, 0}, {1962, -1214, -994, 0}, {1962, -2391, 0, 0},
            {1962, -1214, 994, 0}, {-1962, -1214, -994, 0}, {-1962, -1214, 994, 0},
            {-1962, -2391, 0, 0}, {1785, -1376, -1131, 0}, {-1785, -1376, -1130, 0},
            {-1200, -1376, 1131, 0}, {1721, -2716, 0, 0}, {-1721, -2716, 0, 0},
            {974, -756, -3975, 0}, {-974, -756, -3975, 0}, {-1801, -3704, 118, 0},
            {1801, -3704, 118, 0}, {2575, -37, 0, 0}, {-2575, -37, 0, 0}, {1457, -2393, -7628, 0},
            {-1457, -2393, -7628, 0}, {-1395, -1189, -6725, 0}, {1395, -1189, -6725, 0},
            {1200, -1376, 1131, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 30}, {
            {3023, -957, -5263, 0}, {5940, 1003, -1208, 0}, {-5940, 1003, -1208, 0},
            {-3023, -957, -5263, 0}, {5728, 2222, -56, 0}, {-5728, 2222, -56, 0},
            {-3551, 111, 5013, 0}, {3551, 111, 5013, 0}, {4248, 859, 4355, 0},
            {-4246, 861, 4356, 0}, {3630, -695, -4908, 0}, {5319, -3020, 578, 0},
            {2349, -2296, 5193, 0}, {-3630, -695, -4908, 0}, {-2349, -2296, 5193, 0},
            {-5319, -3020, 578, 0}, {5618, 8, -2488, 0}, {-5618, 8, -2488, 0},
            {-3311, -1077, 5062, 0}, {5456, -1992, 2004, 0}, {-5617, -1482, 2002, 0},
            {2739, 4981, -2331, 0}, {-2739, 4981, -2331, 0}, {-5935, 560, 1489, 0},
            {5935, 562, 1488, 0}, {3396, 1162, -4987, 0}, {-3396, 1162, -4987, 0},
            {-3902, 4299, -2010, 0}, {3902, 4299, -2010, 0}, {4259, -610, 4386, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 8}, {
            {3500, -991, -1882, 0}, {3868, -1318, -284, 0}, {3699, -502, 1686, 0},
            {-3500, -991, -1882, 0}, {-3699, -502, 1686, 0}, {-3868, -1318, -284, 0},
            {4096, 0, 0, 0}, {-4096, 0, 0, 0},
        } },
        .group2 = { {{33, 25, 114, 0}, 1}, {
            {0, -6144, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1028, 32), BAG2_COPY_IN(1032, 33), BAG2_COPY_IN(1033, 34),
            BAG2_COPY_IN(1024, 35), BAG2_COPY_IN(1031, 36), BAG2_COPY_IN(1030, 37),
            BAG2_COPY_IN(1048, 38), BAG2_COPY_IN(1049, 39), BAG2_COPY_IN(1026, 40),
            BAG2_COPY_IN(1029, 41), BAG2_COPY_IN(1047, 42),
        },
        .prims01 = {
            {{3, 2, 1, 0}, 224, {0, 0}},
            {{7, 24, 23, 6}, 224, {0, 0}},
            {{23, 24, 1, 2}, 224, {0, 0}},
        },
        .prims04 = {
            {{0, 14, 15, 26}, {220, 221, 223}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 33, 34, 25}, {184, 185, 222}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 25, 12, 33}, {222, 218, 184}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 25, 11, 12}, {222, 217, 218}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 25, 32, 10}, {222, 181, 216}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 25, 34, 32}, {222, 185, 181}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 13, 35, 26}, {219, 180, 223}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 26, 37, 14}, {223, 182, 220}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 26, 36, 37}, {223, 183, 182}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 26, 15, 13}, {223, 221, 219}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 10, 11, 25}, {216, 217, 222}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 35, 36, 26}, {180, 183, 223}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
        },
        .prims06 = {
            {{0, 12, 11, 19}, {198, 197, 205}, {0, 0}},
            {{0, 14, 18, 20}, {200, 204, 206}, {0, 0}},
            {{0, 4, 21, 30}, {190, 207, 214}, {0, 0}},
            {{0, 29, 5, 2}, {213, 191, 188}, {0, 0}},
            {{0, 29, 22, 5}, {213, 208, 191}, {0, 0}},
            {{0, 5, 23, 2}, {191, 209, 188}, {0, 0}},
            {{0, 24, 4, 1}, {210, 190, 187}, {0, 0}},
            {{0, 9, 23, 20}, {195, 209, 206}, {0, 0}},
            {{0, 9, 6, 23}, {195, 192, 209}, {0, 0}},
            {{0, 41, 21, 4}, {174, 207, 190}, {0, 0}},
            {{0, 5, 22, 42}, {191, 208, 171}, {0, 0}},
            {{0, 40, 22, 21}, {158, 208, 207}, {0, 0}},
            {{0, 21, 41, 40}, {207, 174, 158}, {0, 0}},
            {{0, 42, 17, 5}, {171, 203, 191}, {0, 0}},
            {{0, 40, 42, 22}, {158, 171, 208}, {0, 0}},
            {{0, 20, 15, 14}, {206, 201, 200}, {0, 0}},
            {{0, 19, 31, 12}, {205, 215, 198}, {0, 0}},
            {{0, 27, 0, 1}, {211, 186, 187}, {0, 0}},
            {{0, 2, 3, 28}, {188, 189, 212}, {0, 0}},
            {{0, 30, 27, 1}, {214, 211, 187}, {0, 0}},
            {{0, 2, 28, 29}, {188, 212, 213}, {0, 0}},
            {{0, 4, 16, 41}, {190, 202, 174}, {0, 0}},
            {{0, 31, 8, 38}, {215, 194, 176}, {0, 0}},
            {{0, 30, 1, 4}, {214, 187, 190}, {0, 0}},
            {{0, 8, 24, 7}, {194, 210, 193}, {0, 0}},
        },
        .prims07 = {
            {{18, 39, 9, 20}, {206, 195, 175, 204}},
            {{22, 29, 30, 21}, {207, 214, 213, 208}},
            {{20, 23, 5, 17}, {203, 191, 209, 206}},
            {{13, 17, 42, 35}, {171, 171, 203, 199}},
            {{10, 16, 19, 11}, {197, 205, 202, 196}},
            {{12, 31, 38, 33}, {176, 176, 215, 198}},
            {{13, 15, 20, 17}, {203, 206, 201, 199}},
            {{19, 16, 4, 24}, {210, 190, 202, 205}},
            {{14, 37, 39, 18}, {204, 175, 175, 200}},
            {{10, 32, 41, 16}, {202, 174, 174, 196}},
            {{8, 7, 6, 9}, {195, 192, 193, 194}},
            {{0, 27, 28, 3}, {189, 212, 211, 186}},
            {{38, 8, 9, 39}, {175, 195, 194, 176}},
            {{29, 28, 27, 30}, {214, 211, 212, 213}},
            {{19, 24, 8, 31}, {215, 194, 210, 205}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, -12894, 894}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 225, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 6,
            .prim_count = {[6] = 17, [7] = 6, [12] = 14, [13] = 2},
            .bbox = {
                {-1962, -11753, -2702, 0}, {1962, 1961, 2379, 0}, {-1962, -11753, -2702, 0},
                {1962, -11753, -2702, 0}, {-1962, -11753, 2379, 0}, {-1962, 1961, -2702, 0},
            },
        },
        .vertices = {
            {-1962, -11754, 99, 0}, {1460, -10252, -894, 0}, {0, -11514, 818, 0},
            {-1460, -10252, -894, 0}, {1962, -11754, 99, 0}, {854, -11592, 236, 0},
            {-1962, -11754, -1888, 0}, {-1962, -10577, -894, 0}, {1962, -11754, -1888, 0},
            {1962, -10577, -894, 0}, {0, -3929, -2703, 0}, {-1873, -3408, -1336, 0},
            {1873, -3408, -1336, 0}, {981, 1564, 1379, 0}, {0, 1080, 2330, 0}, {892, -614, 1807, 0},
            {0, -1130, 2380, 0}, {0, -3430, 1425, 0}, {1260, -2632, 782, 0}, {0, 1962, 1967, 0},
            {-981, 1564, 1379, 0}, {-892, -614, 1807, 0}, {-1260, -2632, 782, 0},
            {-854, -11592, 236, 0}, {892, -11592, -2025, 0}, {-892, -11592, -2025, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 11}, {
            {6128, -430, -90, 0}, {-6128, -430, -90, 0}, {5762, -312, 2109, 0}, {0, 729, -6101, 0},
            {-5915, 294, -1634, 0}, {5915, 294, -1634, 0}, {5856, -6, 1861, 0},
            {-5856, -6, 1861, 0}, {-5762, -312, 2109, 0}, {3506, -395, -5030, 0},
            {-3506, -395, -5030, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 13}, {
            {0, -335, 4082, 0}, {2121, -287, 3492, 0}, {3136, 640, 2556, 0}, {0, 770, 4023, 0},
            {3108, -293, 2652, 0}, {0, -718, 4033, 0}, {0, -1103, 3945, 0}, {2956, -518, 2788, 0},
            {0, 1560, 3787, 0}, {-3136, 640, 2556, 0}, {-3108, -293, 2652, 0},
            {-2956, -518, 2788, 0}, {-2121, -287, 3492, 0},
        } },
        .group2 = { {{33, 25, 114, 0}, 6}, {
            {-1797, 4354, 5672, 0}, {2842, 6803, 13, 0}, {-2842, 6803, 13, 0},
            {1797, 4354, 5672, 0}, {-1841, 4357, -5655, 0}, {1841, 4357, -5655, 0},
        } },
        .group3 = { {{33, 25, 114, 0}, 3}, {
            {-2032, 2622, -5172, 0}, {-941, 2365, -5592, 0}, {2606, 2172, -5122, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 6}, {
            {-999, 2419, 3151, 0}, {999, 2419, 3151, 0}, {-1023, 2421, -3142, 0},
            {-1579, 3780, 7, 0}, {1023, 2421, -3142, 0}, {1579, 3780, 7, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 1538), BAG2_COPY_OUT(23, 1559), BAG2_COPY_OUT(0, 1536),
            BAG2_COPY_OUT(7, 1543), BAG2_COPY_OUT(6, 1542), BAG2_COPY_OUT(25, 1561),
            BAG2_COPY_OUT(24, 1560), BAG2_COPY_OUT(8, 1544), BAG2_COPY_OUT(9, 1545),
            BAG2_COPY_OUT(4, 1540), BAG2_COPY_OUT(5, 1541),
        },
        .copy_in = {
            BAG2_COPY_IN(522, 26), BAG2_COPY_IN(513, 27), BAG2_COPY_IN(529, 28),
            BAG2_COPY_IN(517, 29), BAG2_COPY_IN(515, 30), BAG2_COPY_IN(530, 31),
        },
        .prims06 = {
            {{0, 12, 18, 31}, {230, 231, 102}, {0, 0}},
            {{0, 27, 30, 10}, {97, 98, 228}, {0, 0}},
            {{0, 10, 12, 27}, {228, 230, 97}, {0, 0}},
            {{0, 31, 27, 12}, {102, 97, 230}, {0, 0}},
            {{0, 29, 11, 10}, {99, 229, 228}, {0, 0}},
            {{0, 28, 11, 29}, {101, 229, 99}, {0, 0}},
            {{0, 3, 25, 11}, {226, 235, 229}, {0, 0}},
            {{0, 11, 28, 22}, {229, 101, 232}, {0, 0}},
            {{0, 1, 12, 24}, {225, 230, 234}, {0, 0}},
            {{0, 12, 10, 24}, {230, 228, 234}, {0, 0}},
            {{0, 20, 26, 19}, {257, 100, 256}, {0, 0}},
            {{0, 31, 19, 26}, {102, 256, 100}, {0, 0}},
            {{0, 13, 19, 31}, {255, 256, 102}, {0, 0}},
            {{0, 26, 20, 28}, {100, 257, 101}, {0, 0}},
            {{0, 10, 25, 24}, {228, 235, 234}, {0, 0}},
            {{0, 11, 25, 10}, {229, 235, 228}, {0, 0}},
            {{0, 10, 30, 29}, {228, 98, 99}, {0, 0}},
        },
        .prims07 = {
            {{7, 6, 25, 3}, {251, 253, 253, 251}},
            {{7, 3, 23, 0}, {249, 249, 251, 251}},
            {{9, 1, 24, 8}, {254, 254, 250, 250}},
            {{9, 4, 5, 1}, {250, 252, 252, 250}},
            {{1, 5, 18, 12}, {230, 231, 227, 225}},
            {{3, 11, 22, 23}, {233, 232, 229, 226}},
        },
        .prims12 = {
            {{0, 15, 14, 13}, {240, 239, 238}, {0, 0}, {{120, 48}, {106, 16}, {128, 7}}, 0x00, 1},
            {{0, 15, 17, 16}, {240, 242, 241}, {0, 0}, {{120, 48}, {106, 113}, {106, 57}}, 0x00, 1},
            {{0, 31, 15, 13}, {102, 240, 238}, {0, 0}, {{146, 35}, {120, 48}, {128, 7}}, 0x00, 1},
            {{0, 14, 15, 16}, {239, 240, 241}, {0, 0}, {{106, 16}, {120, 48}, {106, 57}}, 0x00, 1},
            {{0, 18, 17, 15}, {243, 242, 240}, {0, 0}, {{138, 99}, {106, 113}, {120, 48}}, 0x00, 1},
            {{0, 18, 15, 31}, {243, 240, 102}, {0, 0}, {{138, 99}, {120, 48}, {146, 35}}, 0x00, 1},
            {{0, 14, 20, 19}, {239, 245, 244}, {0, 0}, {{106, 16}, {84, 7}, {106, 0}}, 0x00, 1},
            {{0, 21, 20, 14}, {246, 245, 239}, {0, 0}, {{92, 48}, {84, 7}, {106, 16}}, 0x00, 1},
            {{0, 14, 19, 13}, {239, 244, 238}, {0, 0}, {{106, 16}, {106, 0}, {128, 7}}, 0x00, 1},
            {{0, 16, 21, 14}, {241, 246, 239}, {0, 0}, {{106, 57}, {92, 48}, {106, 16}}, 0x00, 1},
            {{0, 17, 21, 16}, {242, 246, 241}, {0, 0}, {{106, 113}, {92, 48}, {106, 57}}, 0x00, 1},
            {{0, 22, 21, 17}, {247, 246, 242}, {0, 0}, {{76, 98}, {92, 48}, {106, 113}}, 0x00, 1},
            {{0, 21, 22, 28}, {246, 247, 101}, {0, 0}, {{92, 48}, {76, 98}, {66, 35}}, 0x00, 1},
            {{0, 20, 21, 28}, {245, 246, 101}, {0, 0}, {{84, 7}, {92, 48}, {66, 35}}, 0x00, 1},
        },
        .prims13 = {
            {{2, 23, 22, 17}, {242, 247, 248, 236}, {{106, 113}, {76, 98}, {88, 252}, {106, 251}}, 0x00, 1, {0, 0}},
            {{2, 17, 18, 5}, {237, 243, 242, 236}, {{124, 252}, {138, 99}, {106, 113}, {106, 251}}, 0x00, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -8677, 176}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 32, .normal_base = 264, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 11,
            .prim_count = {[1] = 3, [4] = 12, [6] = 25, [7] = 15},
            .bbox = {
                {-2682, -3704, -2258, 0}, {2682, 2317, 7627, 0}, {-2682, -3704, -2258, 0},
                {2682, -3704, -2258, 0}, {-2682, -3704, 7627, 0}, {-2682, 2317, -2258, 0},
            },
        },
        .vertices = {
            {1341, -3704, 7455, 0}, {2683, -3704, 5151, 0}, {-2683, -3704, 5151, 0},
            {-1341, -3704, 7455, 0}, {2313, -2393, 3583, 0}, {-2313, -2393, 3583, 0},
            {-1076, -3704, -2189, 0}, {1076, -3704, -2189, 0}, {926, -2072, -2259, 0},
            {-926, -2072, -2259, 0}, {1962, -1214, 994, 0}, {1962, -2391, 0, 0},
            {1962, -1214, -994, 0}, {-1962, -1214, 994, 0}, {-1962, -1214, -994, 0},
            {-1962, -2391, 0, 0}, {1785, -1376, 1131, 0}, {-1785, -1376, 1130, 0},
            {-1200, -1376, -1131, 0}, {1721, -2716, 0, 0}, {-1721, -2716, 0, 0},
            {974, -756, 3975, 0}, {-974, -756, 3975, 0}, {-1801, -3704, -118, 0},
            {1801, -3704, -118, 0}, {2575, -37, 0, 0}, {-2575, -37, 0, 0}, {1457, -2393, 7628, 0},
            {-1457, -2393, 7628, 0}, {-1395, -1189, 6725, 0}, {1395, -1189, 6725, 0},
            {1200, -1376, -1131, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 12}, {
            {3630, -695, 4908, 0}, {5319, -3020, -578, 0}, {2349, -2296, -5193, 0},
            {-3630, -695, 4908, 0}, {-2349, -2296, -5193, 0}, {-5319, -3020, -578, 0},
            {3113, -1440, 5098, 0}, {-3113, -1440, 5098, 0}, {-1318, -1784, -5730, 0},
            {4213, -3915, -2160, 0}, {-4213, -3915, -2160, 0}, {1318, -1784, -5730, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 24}, {
            {3023, -957, 5263, 0}, {5940, 1003, 1208, 0}, {-5940, 1003, 1208, 0},
            {-3023, -957, 5263, 0}, {5728, 2222, 56, 0}, {-5728, 2222, 56, 0},
            {-3551, 111, -5013, 0}, {3551, 111, -5013, 0}, {4248, 859, -4355, 0},
            {-4246, 861, -4356, 0}, {5955, 1319, -736, 0}, {-5955, 1319, -736, 0},
            {-5823, 685, -1835, 0}, {5934, 653, -1452, 0}, {-5900, 662, -1581, 0},
            {2739, 4981, 2331, 0}, {-2739, 4981, 2331, 0}, {-5935, 560, -1489, 0},
            {5934, 562, -1488, 0}, {3396, 1162, 4987, 0}, {-3396, 1162, 4987, 0},
            {-3902, 4299, 2010, 0}, {3902, 4299, 2010, 0}, {5823, 684, -1838, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 8}, {
            {3500, -991, 1882, 0}, {3868, -1318, 284, 0}, {3699, -502, -1686, 0},
            {-3500, -991, 1882, 0}, {-3699, -502, -1686, 0}, {-3868, -1318, 284, 0},
            {4096, 0, 0, 0}, {-4096, 0, 0, 0},
        } },
        .group3 = { {{33, 25, 114, 0}, 1}, {
            {0, -6144, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1540, 32), BAG2_COPY_IN(1544, 33), BAG2_COPY_IN(1545, 34),
            BAG2_COPY_IN(1536, 35), BAG2_COPY_IN(1543, 36), BAG2_COPY_IN(1542, 37),
            BAG2_COPY_IN(1560, 38), BAG2_COPY_IN(1561, 39), BAG2_COPY_IN(1538, 40),
            BAG2_COPY_IN(1541, 41), BAG2_COPY_IN(1559, 42),
        },
        .prims01 = {
            {{3, 0, 1, 2}, 308, {0, 0}},
            {{7, 6, 23, 24}, 308, {0, 0}},
            {{23, 2, 1, 24}, 308, {0, 0}},
        },
        .prims04 = {
            {{0, 26, 15, 14}, {307, 305, 304}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 25, 34, 33}, {306, 263, 262}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 33, 12, 25}, {262, 302, 306}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 12, 11, 25}, {302, 301, 306}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 10, 32, 25}, {300, 259, 306}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 32, 34, 25}, {259, 263, 306}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 26, 35, 13}, {307, 258, 303}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 14, 37, 26}, {304, 260, 307}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 37, 36, 26}, {260, 261, 307}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 13, 15, 26}, {303, 305, 307}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 25, 11, 10}, {306, 301, 300}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 26, 36, 35}, {307, 261, 258}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
        },
        .prims06 = {
            {{0, 19, 11, 12}, {273, 265, 266}, {0, 0}},
            {{0, 20, 18, 14}, {274, 272, 268}, {0, 0}},
            {{0, 30, 21, 4}, {298, 291, 280}, {0, 0}},
            {{0, 2, 5, 29}, {278, 281, 297}, {0, 0}},
            {{0, 5, 22, 29}, {281, 292, 297}, {0, 0}},
            {{0, 2, 23, 5}, {278, 293, 281}, {0, 0}},
            {{0, 1, 4, 24}, {277, 280, 294}, {0, 0}},
            {{0, 20, 23, 9}, {290, 293, 285}, {0, 0}},
            {{0, 23, 6, 9}, {293, 282, 285}, {0, 0}},
            {{0, 4, 21, 41}, {280, 291, 252}, {0, 0}},
            {{0, 42, 22, 5}, {249, 292, 281}, {0, 0}},
            {{0, 21, 22, 40}, {291, 292, 236}, {0, 0}},
            {{0, 40, 41, 21}, {236, 252, 291}, {0, 0}},
            {{0, 5, 17, 42}, {281, 287, 249}, {0, 0}},
            {{0, 22, 42, 40}, {292, 249, 236}, {0, 0}},
            {{0, 14, 15, 20}, {268, 269, 274}, {0, 0}},
            {{0, 12, 31, 19}, {266, 275, 273}, {0, 0}},
            {{0, 1, 0, 27}, {277, 276, 295}, {0, 0}},
            {{0, 28, 3, 2}, {296, 279, 278}, {0, 0}},
            {{0, 1, 27, 30}, {277, 295, 298}, {0, 0}},
            {{0, 29, 28, 2}, {297, 296, 278}, {0, 0}},
            {{0, 41, 16, 4}, {252, 286, 280}, {0, 0}},
            {{0, 38, 8, 31}, {254, 284, 299}, {0, 0}},
            {{0, 4, 1, 30}, {280, 277, 298}, {0, 0}},
            {{0, 7, 24, 8}, {283, 294, 284}, {0, 0}},
        },
        .prims07 = {
            {{18, 20, 9, 39}, {253, 285, 290, 288}},
            {{22, 21, 30, 29}, {297, 298, 291, 292}},
            {{20, 17, 5, 23}, {293, 281, 287, 290}},
            {{13, 35, 42, 17}, {271, 249, 249, 267}},
            {{10, 11, 19, 16}, {270, 273, 265, 264}},
            {{12, 33, 38, 31}, {275, 254, 254, 266}},
            {{13, 17, 20, 15}, {269, 274, 271, 267}},
            {{19, 24, 4, 16}, {286, 280, 294, 289}},
            {{14, 18, 39, 37}, {253, 253, 272, 268}},
            {{10, 16, 41, 32}, {252, 252, 270, 264}},
            {{8, 9, 6, 7}, {283, 282, 285, 284}},
            {{0, 3, 28, 27}, {295, 296, 279, 276}},
            {{38, 39, 9, 8}, {284, 285, 253, 254}},
            {{29, 30, 27, 28}, {296, 295, 298, 297}},
            {{19, 31, 8, 24}, {294, 284, 299, 289}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -12894, -894}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 9, .normal_base = 309, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 2,
            .prim_count = {[8] = 4, [9] = 1},
            .bbox = {
                {-438, -2781, -2115, 0}, {437, 2364, 2384, 0}, {-750, -2781, -2064, 0},
                {120, -2781, -2128, 0}, {-420, -2781, 2415, 0}, {-750, 2364, -2064, 0},
            },
        },
        .vertices = {
            {2, 2365, -1255, 0}, {177, 640, 1971, 0}, {-177, 640, 1971, 0}, {0, -1530, 2384, 0},
            {0, -1649, -1788, 0}, {-62, 655, -2115, 0}, {-107, 1894, -1698, 0},
            {106, 1894, -1698, 0}, {62, 655, -2115, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 7}, {
            {-1, 5084, -3450, 0}, {488, 2049, 5772, 0}, {-487, 2051, 5771, 0}, {0, -767, 6096, 0},
            {0, -1661, -5915, 0}, {0, 566, -6118, 0}, {0, 3161, -5269, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 7}, {
            {-1, 3389, -2300, 0}, {325, 1366, 3848, 0}, {-325, 1367, 3847, 0}, {0, -512, 4064, 0},
            {0, -1107, -3944, 0}, {0, 377, -4079, 0}, {0, 2107, -3512, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(2, 2050), BAG2_COPY_OUT(1, 2049),
            BAG2_COPY_OUT(4, 2052), BAG2_COPY_OUT(5, 2053), BAG2_COPY_OUT(6, 2054),
            BAG2_COPY_OUT(0, 2048), BAG2_COPY_OUT(7, 2055), BAG2_COPY_OUT(8, 2056),
        },
        .copy_in = {
            BAG2_COPY_IN(261, 9), BAG2_COPY_IN(262, 10),
        },
        .prims08 = {
            {{0, 9, 10, 3}, {86, 87, 312}, {86, 87, 319}, {{145, 248}, {127, 247}, {128, 193}}, 0x00, 2},
            {{0, 6, 7, 0}, {315, 315, 309}, {322, 322, 316}, {{122, 23}, {133, 23}, {128, 0}}, 0x00, 2},
            {{0, 3, 2, 1}, {312, 311, 310}, {319, 318, 317}, {{177, 239}, {174, 162}, {188, 162}}, 0x00, 2},
            {{0, 4, 8, 5}, {313, 314, 314}, {320, 321, 321}, {{128, 199}, {148, 95}, {143, 94}}, 0x00, 2},
        },
        .prims09 = {
            {{5, 8, 7, 6}, {315, 315, 314, 314}, {322, 322, 321, 321}, {{149, 26}, {157, 25}, {148, 95}, {143, 94}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3690, -646}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 18, .normal_base = 323, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 12,
            .prim_count = {[6] = 15, [7] = 4, [12] = 15, [13] = 2},
            .bbox = {
                {0, -2564, -2436, 0}, {3564, 2896, 2306, 0}, {0, -2564, 2306, 0},
                {0, -2564, -2436, 0}, {3564, -2564, 2306, 0}, {0, 2896, 2306, 0},
            },
        },
        .vertices = {
            {3219, 2228, 669, 0}, {632, 1758, -1314, 0}, {1539, 2725, 895, 0},
            {497, -1693, -2068, 0}, {3564, 811, 641, 0}, {1707, 2425, 1889, 0},
            {2879, -1458, 324, 0}, {1987, -1725, -1752, 0}, {1979, 1187, 2307, 0},
            {1251, 2186, -455, 0}, {2957, 1697, -699, 0}, {253, 1543, -1560, 0},
            {2267, -1317, -2139, 0}, {673, -1377, -2437, 0}, {3244, 406, -834, 0},
            {2748, 190, -1673, 0}, {1730, -1117, 1980, 0}, {2651, -1635, -720, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 12}, {
            {4374, 4068, 1439, 0}, {5729, -496, 2163, 0}, {1535, 4477, 3918, 0},
            {5141, -3043, 1434, 0}, {3517, -3392, -3725, 0}, {2781, 736, 5429, 0},
            {2758, 3608, -4138, 0}, {4034, -2334, -4004, 0}, {5771, -939, -1889, 0},
            {3034, 1534, -5118, 0}, {2816, -2180, 5007, 0}, {4907, -3376, -1509, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 12}, {
            {4374, 4068, 1439, 0}, {1232, 4278, -4234, 0}, {1520, 5950, 185, 0},
            {-292, -2686, -5518, 0}, {1535, 4477, 3918, 0}, {3517, -3392, -3725, 0},
            {1135, 5323, -2850, 0}, {2758, 3608, -4138, 0}, {1464, 3027, -5142, 0},
            {4034, -2334, -4004, 0}, {-459, -797, -6075, 0}, {3034, 1534, -5118, 0},
        } },
        .group2 = { {{33, 25, 114, 0}, 2}, {
            {-292, -2686, -5518, 0}, {-459, -797, -6075, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 2315), BAG2_COPY_OUT(1, 2305), BAG2_COPY_OUT(9, 2313),
            BAG2_COPY_OUT(2, 2306),
        },
        .copy_in = {
            BAG2_COPY_IN(262, 18), BAG2_COPY_IN(265, 19), BAG2_COPY_IN(2048, 20),
            BAG2_COPY_IN(2050, 21), BAG2_COPY_IN(2053, 22), BAG2_COPY_IN(2051, 23),
            BAG2_COPY_IN(257, 24), BAG2_COPY_IN(263, 25), BAG2_COPY_IN(2054, 26),
            BAG2_COPY_IN(259, 27), BAG2_COPY_IN(2052, 28), BAG2_COPY_IN(266, 29),
        },
        .prims06 = {
            {{0, 14, 10, 15}, {331, 329, 332}, {0, 0}},
            {{0, 6, 27, 24}, {326, 84, 82}, {0, 0}},
            {{0, 17, 6, 14}, {334, 326, 331}, {0, 0}},
            {{0, 6, 4, 14}, {326, 324, 331}, {0, 0}},
            {{0, 8, 5, 0}, {328, 325, 323}, {0, 0}},
            {{0, 17, 7, 25}, {334, 327, 88}, {0, 0}},
            {{0, 14, 12, 7}, {331, 330, 327}, {0, 0}},
            {{0, 15, 12, 14}, {332, 330, 331}, {0, 0}},
            {{0, 16, 8, 4}, {333, 328, 324}, {0, 0}},
            {{0, 0, 4, 8}, {323, 324, 328}, {0, 0}},
            {{0, 14, 7, 17}, {331, 327, 334}, {0, 0}},
            {{0, 16, 4, 6}, {333, 324, 326}, {0, 0}},
            {{0, 24, 16, 6}, {82, 333, 326}, {0, 0}},
            {{0, 25, 27, 17}, {88, 84, 334}, {0, 0}},
            {{0, 27, 6, 17}, {84, 326, 334}, {0, 0}},
        },
        .prims07 = {
            {{16, 28, 22, 8}, {328, 321, 320, 333}},
            {{5, 8, 22, 26}, {322, 321, 328, 325}},
            {{24, 29, 28, 16}, {333, 320, 91, 82}},
            {{10, 14, 4, 0}, {323, 324, 331, 329}},
        },
        .prims12 = {
            {{0, 10, 9, 1}, {342, 341, 336}, {0, 0}, {{70, 154}, {20, 134}, {14, 142}}, 0x00, 2},
            {{0, 18, 3, 23}, {87, 347, 319}, {0, 0}, {{36, 123}, {52, 121}, {33, 92}}, 0x00, 2},
            {{0, 10, 1, 11}, {342, 336, 343}, {0, 0}, {{70, 154}, {14, 142}, {6, 152}}, 0x00, 2},
            {{0, 21, 23, 13}, {318, 319, 348}, {0, 0}, {{179, 163}, {174, 239}, {145, 252}}, 0x00, 2},
            {{0, 7, 3, 18}, {340, 338, 87}, {0, 0}, {{48, 238}, {6, 238}, {1, 254}}, 0x00, 2},
            {{0, 18, 19, 25}, {87, 90, 88}, {0, 0}, {{13, 251}, {16, 255}, {37, 255}}, 0x00, 2},
            {{0, 15, 21, 13}, {346, 318, 345}, {0, 0}, {{64, 192}, {1, 169}, {11, 228}}, 0x00, 2},
            {{0, 15, 10, 21}, {346, 342, 318}, {0, 0}, {{64, 192}, {70, 154}, {1, 169}}, 0x00, 2},
            {{0, 20, 5, 26}, {316, 339, 322}, {0, 0}, {{8, 140}, {59, 157}, {47, 162}}, 0x00, 2},
            {{0, 11, 21, 10}, {343, 318, 342}, {0, 0}, {{6, 151}, {1, 169}, {70, 154}}, 0x00, 2},
            {{0, 25, 7, 18}, {88, 340, 87}, {0, 0}, {{37, 255}, {48, 238}, {13, 251}}, 0x00, 2},
            {{0, 13, 12, 15}, {345, 344, 346}, {0, 0}, {{11, 228}, {54, 228}, {64, 192}}, 0x00, 2},
            {{0, 20, 2, 5}, {316, 337, 339}, {0, 0}, {{8, 140}, {17, 130}, {59, 157}}, 0x00, 2},
            {{0, 13, 23, 3}, {348, 319, 347}, {0, 0}, {{59, 108}, {33, 92}, {52, 121}}, 0x00, 2},
            {{0, 2, 0, 5}, {337, 335, 339}, {0, 0}, {{17, 130}, {75, 131}, {59, 157}}, 0x00, 2},
        },
        .prims13 = {
            {{2, 9, 10, 0}, {335, 342, 341, 337}, {{75, 141}, {70, 154}, {20, 134}, {27, 128}}, 0x00, 2, {0, 0}},
            {{3, 7, 12, 13}, {345, 344, 340, 338}, {{11, 228}, {54, 228}, {48, 238}, {6, 238}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, -532, 192}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 18, .normal_base = 349, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 12,
            .prim_count = {[6] = 15, [7] = 4, [12] = 15, [13] = 2},
            .bbox = {
                {0, -2564, -2306, 0}, {3564, 2896, 2436, 0}, {0, -2564, -2306, 0},
                {3564, -2564, -2306, 0}, {0, -2564, 2436, 0}, {0, 2896, -2306, 0},
            },
        },
        .vertices = {
            {3219, 2228, -669, 0}, {632, 1758, 1314, 0}, {1539, 2725, -895, 0},
            {497, -1693, 2068, 0}, {3564, 811, -641, 0}, {1707, 2425, -1889, 0},
            {2879, -1458, -324, 0}, {1987, -1725, 1752, 0}, {1979, 1187, -2307, 0},
            {1251, 2186, 455, 0}, {2957, 1697, 699, 0}, {253, 1543, 1560, 0},
            {2267, -1317, 2139, 0}, {673, -1377, 2437, 0}, {3244, 406, 834, 0},
            {2748, 190, 1673, 0}, {1730, -1117, -1980, 0}, {2651, -1635, 720, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 12}, {
            {4374, 4068, -1439, 0}, {5729, -496, -2163, 0}, {1535, 4477, -3918, 0},
            {5141, -3043, -1434, 0}, {3517, -3392, 3725, 0}, {2781, 736, -5429, 0},
            {2758, 3608, 4138, 0}, {4034, -2334, 4004, 0}, {5771, -939, 1889, 0},
            {3034, 1534, 5118, 0}, {2816, -2180, -5007, 0}, {4907, -3376, 1509, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 12}, {
            {4374, 4068, -1439, 0}, {1232, 4278, 4234, 0}, {1520, 5950, -185, 0},
            {-292, -2686, 5518, 0}, {1535, 4477, -3918, 0}, {3517, -3392, 3725, 0},
            {1135, 5323, 2850, 0}, {2758, 3608, 4138, 0}, {1464, 3027, 5142, 0},
            {4034, -2334, 4004, 0}, {-459, -797, 6075, 0}, {3034, 1534, 5118, 0},
        } },
        .group2 = { {{33, 25, 114, 0}, 2}, {
            {-292, -2686, 5518, 0}, {-459, -797, 6075, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 2571), BAG2_COPY_OUT(1, 2561), BAG2_COPY_OUT(9, 2569),
            BAG2_COPY_OUT(2, 2562),
        },
        .copy_in = {
            BAG2_COPY_IN(261, 18), BAG2_COPY_IN(264, 19), BAG2_COPY_IN(2048, 20),
            BAG2_COPY_IN(2049, 21), BAG2_COPY_IN(2056, 22), BAG2_COPY_IN(2051, 23),
            BAG2_COPY_IN(256, 24), BAG2_COPY_IN(260, 25), BAG2_COPY_IN(2055, 26),
            BAG2_COPY_IN(258, 27), BAG2_COPY_IN(2052, 28), BAG2_COPY_IN(266, 29),
        },
        .prims06 = {
            {{0, 15, 10, 14}, {358, 355, 357}, {0, 0}},
            {{0, 24, 27, 6}, {81, 83, 352}, {0, 0}},
            {{0, 14, 6, 17}, {357, 352, 360}, {0, 0}},
            {{0, 14, 4, 6}, {357, 350, 352}, {0, 0}},
            {{0, 0, 5, 8}, {349, 351, 354}, {0, 0}},
            {{0, 25, 7, 17}, {85, 353, 360}, {0, 0}},
            {{0, 7, 12, 14}, {353, 356, 357}, {0, 0}},
            {{0, 14, 12, 15}, {357, 356, 358}, {0, 0}},
            {{0, 4, 8, 16}, {350, 354, 359}, {0, 0}},
            {{0, 8, 4, 0}, {354, 350, 349}, {0, 0}},
            {{0, 17, 7, 14}, {360, 353, 357}, {0, 0}},
            {{0, 6, 4, 16}, {352, 350, 359}, {0, 0}},
            {{0, 6, 16, 24}, {352, 359, 81}, {0, 0}},
            {{0, 17, 27, 25}, {360, 83, 85}, {0, 0}},
            {{0, 17, 6, 27}, {360, 352, 83}, {0, 0}},
        },
        .prims07 = {
            {{16, 8, 22, 28}, {320, 321, 354, 359}},
            {{5, 26, 22, 8}, {354, 321, 322, 351}},
            {{24, 16, 28, 29}, {91, 320, 359, 81}},
            {{10, 0, 4, 14}, {357, 350, 349, 355}},
        },
        .prims12 = {
            {{0, 1, 9, 10}, {362, 367, 368}, {0, 0}, {{14, 142}, {20, 134}, {70, 154}}, 0x00, 2},
            {{0, 23, 3, 18}, {319, 373, 86}, {0, 0}, {{33, 92}, {52, 121}, {36, 123}}, 0x00, 2},
            {{0, 11, 1, 10}, {369, 362, 368}, {0, 0}, {{6, 152}, {14, 142}, {70, 154}}, 0x00, 2},
            {{0, 13, 23, 21}, {374, 319, 317}, {0, 0}, {{198, 251}, {174, 239}, {198, 163}}, 0x00, 2},
            {{0, 18, 3, 7}, {86, 364, 366}, {0, 0}, {{1, 254}, {6, 238}, {48, 238}}, 0x00, 2},
            {{0, 25, 19, 18}, {85, 89, 86}, {0, 0}, {{37, 255}, {16, 255}, {13, 251}}, 0x00, 2},
            {{0, 13, 21, 15}, {371, 317, 372}, {0, 0}, {{11, 228}, {1, 169}, {64, 192}}, 0x00, 2},
            {{0, 21, 10, 15}, {317, 368, 372}, {0, 0}, {{1, 169}, {70, 154}, {64, 192}}, 0x00, 2},
            {{0, 26, 5, 20}, {322, 365, 316}, {0, 0}, {{47, 162}, {59, 157}, {8, 140}}, 0x00, 2},
            {{0, 10, 21, 11}, {368, 317, 369}, {0, 0}, {{70, 154}, {1, 169}, {6, 151}}, 0x00, 2},
            {{0, 18, 7, 25}, {86, 366, 85}, {0, 0}, {{13, 251}, {48, 238}, {37, 255}}, 0x00, 2},
            {{0, 15, 12, 13}, {372, 370, 371}, {0, 0}, {{64, 192}, {54, 228}, {11, 228}}, 0x00, 2},
            {{0, 5, 2, 20}, {365, 363, 316}, {0, 0}, {{59, 157}, {17, 130}, {8, 140}}, 0x00, 2},
            {{0, 3, 23, 13}, {373, 319, 374}, {0, 0}, {{52, 121}, {33, 92}, {59, 108}}, 0x00, 2},
            {{0, 5, 0, 2}, {365, 361, 363}, {0, 0}, {{59, 157}, {75, 131}, {17, 130}}, 0x00, 2},
        },
        .prims13 = {
            {{2, 0, 10, 9}, {367, 368, 361, 363}, {{20, 134}, {70, 154}, {75, 141}, {27, 128}}, 0x00, 2, {0, 0}},
            {{3, 13, 12, 7}, {366, 370, 371, 364}, {{48, 238}, {54, 228}, {11, 228}, {6, 238}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -532, 192}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 375, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 11,
            .prim_count = {[6] = 18, [7] = 16, [16] = 7},
            .bbox = {
                {-1538, -523, -1262, 0}, {1538, 2569, 1963, 0}, {-1712, -523, -648, 0},
                {1189, -523, -1686, 0}, {-669, -523, 2266, 0}, {-1712, 2569, -648, 0},
            },
        },
        .vertices = {
            {0, 2569, 251, 0}, {808, 2443, 492, 0}, {-809, 2443, 492, 0}, {-253, 1826, 1671, 0},
            {-723, 2215, 928, 0}, {-269, 745, 1337, 0}, {-960, 1554, -123, 0}, {269, 745, 1337, 0},
            {0, 1721, -423, 0}, {960, 1554, -123, 0}, {1325, 1586, -374, 0}, {-1326, 1586, -374, 0},
            {-1176, 925, 818, 0}, {-175, 61, 1875, 0}, {-9, 2497, 1145, 0}, {-906, 1315, 309, 0},
            {705, 2215, 928, 0}, {253, 1826, 1671, 0}, {0, 1816, -789, 0}, {1175, 925, 818, 0},
            {585, 469, 1642, 0}, {-585, 469, 1642, 0}, {175, 61, 1875, 0}, {905, 1315, 309, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 20}, {
            {0, 3778, -4845, 0}, {5176, 2516, -2151, 0}, {-5155, 2511, -2206, 0},
            {-4059, -1339, 4414, 0}, {-5781, -293, 2061, 0}, {-3114, -1522, 5073, 0},
            {3114, -1522, 5073, 0}, {4946, 3074, -1958, 0}, {-4947, 3069, -1963, 0},
            {-5742, 432, 2142, 0}, {-3640, 392, 4934, 0}, {-5660, -469, 2344, 0},
            {5772, -234, 2092, 0}, {4080, -1290, 4409, 0}, {1, 3756, -4862, 0},
            {5742, 435, 2143, 0}, {4525, -932, 4050, 0}, {-4525, -939, 4049, 0},
            {3645, 396, 4930, 0}, {5655, -429, 2364, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 10}, {
            {-481, 4811, 3791, 0}, {-1105, 5582, 2316, 0}, {481, 4811, 3791, 0}, {0, 5946, 1549, 0},
            {1105, 5582, 2316, 0}, {-1299, 5064, 3227, 0}, {0, 2020, 5803, 0},
            {1299, 5064, 3227, 0}, {326, 4295, 4381, 0}, {-326, 4295, 4381, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2561, 24), BAG2_COPY_IN(2313, 25), BAG2_COPY_IN(2562, 26),
            BAG2_COPY_IN(2305, 27), BAG2_COPY_IN(2569, 28), BAG2_COPY_IN(2306, 29),
            BAG2_COPY_IN(2048, 30), BAG2_COPY_IN(2049, 31), BAG2_COPY_IN(2050, 32),
            BAG2_COPY_IN(2571, 33), BAG2_COPY_IN(2315, 34),
        },
        .prims06 = {
            {{0, 25, 12, 21}, {341, 384, 392}, {0, 0}},
            {{0, 19, 10, 26}, {390, 382, 363}, {0, 0}},
            {{0, 29, 11, 12}, {337, 383, 384}, {0, 0}},
            {{0, 23, 7, 17}, {394, 381, 388}, {0, 0}},
            {{0, 3, 5, 15}, {378, 380, 386}, {0, 0}},
            {{0, 28, 24, 20}, {367, 362, 391}, {0, 0}},
            {{0, 26, 28, 19}, {363, 367, 390}, {0, 0}},
            {{0, 17, 16, 23}, {388, 387, 394}, {0, 0}},
            {{0, 15, 4, 3}, {386, 379, 378}, {0, 0}},
            {{0, 13, 32, 34}, {385, 318, 343}, {0, 0}},
            {{0, 12, 25, 29}, {384, 341, 337}, {0, 0}},
            {{0, 33, 31, 22}, {369, 317, 393}, {0, 0}},
            {{0, 34, 27, 21}, {343, 336, 392}, {0, 0}},
            {{0, 20, 24, 33}, {391, 362, 369}, {0, 0}},
            {{0, 20, 19, 28}, {391, 390, 367}, {0, 0}},
            {{0, 33, 22, 20}, {369, 393, 391}, {0, 0}},
            {{0, 21, 13, 34}, {392, 385, 343}, {0, 0}},
            {{0, 21, 27, 25}, {392, 336, 341}, {0, 0}},
        },
        .prims07 = {
            {{0, 8, 9, 1}, {376, 376, 375, 375}},
            {{8, 6, 11, 18}, {398, 396, 396, 398}},
            {{11, 29, 30, 18}, {389, 316, 337, 383}},
            {{10, 18, 30, 26}, {363, 316, 389, 382}},
            {{23, 9, 10, 19}, {402, 399, 399, 402}},
            {{9, 8, 18, 10}, {399, 398, 398, 399}},
            {{0, 2, 6, 8}, {375, 377, 377, 375}},
            {{9, 23, 16, 1}, {376, 387, 394, 376}},
            {{6, 2, 4, 15}, {386, 379, 377, 377}},
            {{20, 7, 23, 19}, {402, 402, 397, 403}},
            {{17, 7, 5, 3}, {378, 380, 381, 388}},
            {{21, 12, 15, 5}, {395, 400, 400, 404}},
            {{13, 22, 31, 32}, {318, 317, 393, 385}},
            {{6, 15, 12, 11}, {396, 400, 400, 396}},
            {{5, 7, 20, 21}, {404, 403, 397, 395}},
            {{13, 21, 20, 22}, {401, 403, 404, 401}},
        },
        .prims16 = {
            {{0, 17, 3, 14}, {0, 0, 0, 0}},
            {{0, 3, 4, 14}, {0, 0, 0, 0}},
            {{0, 14, 0, 1}, {0, 0, 0, 0}},
            {{0, 2, 0, 14}, {0, 0, 0, 0}},
            {{0, 1, 16, 14}, {0, 0, 0, 0}},
            {{0, 14, 4, 2}, {0, 0, 0, 0}},
            {{0, 14, 16, 17}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1164, 7}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 158, .normal_base = 405, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[4] = 8, [6] = 73, [7] = 58, [10] = 42, [11] = 9, [12] = 40, [13] = 4, [16] = 7},
            .bbox = {
                {-2764, -500, -1960, 0}, {2764, 8500, 2302, 0}, {-3091, -500, -57, 0},
                {638, -500, -2967, 0}, {-400, -500, 3389, 0}, {-3091, 8500, -57, 0},
            },
        },
        .vertices = {
            {-2071, 3118, -269, 0}, {-1918, 2699, -798, 0}, {-1702, 1778, -943, 0},
            {-1916, 1906, 631, 0}, {-1705, 1010, 480, 0}, {-1557, 607, -34, 0},
            {-2066, 2774, 320, 0}, {-1185, 503, 56, 0}, {-819, 7023, 267, 0},
            {-1764, 4859, -212, 0}, {-1545, 1267, 1140, 0}, {-1749, 3777, 1078, 0},
            {-1772, 3624, 492, 0}, {-1539, 4014, 902, 0}, {-367, 8117, -888, 0},
            {-671, 289, 1783, 0}, {-475, 714, 1997, 0}, {-1892, 3414, -259, 0},
            {-1482, 999, 649, 0}, {-2765, 1700, -243, 0}, {-1621, 921, -63, 0},
            {-2006, 2804, -240, 0}, {-1732, 1223, 322, 0}, {-2003, 2546, 202, 0},
            {-1619, 1150, -502, 0}, {-1890, 1895, 435, 0}, {-1730, 1799, -745, 0},
            {-1892, 2490, -636, 0}, {-1769, 2057, 802, 0}, {-1554, 913, -619, 0},
            {-983, 6127, -1516, 0}, {-1097, 5583, 1193, 0}, {-1279, 6575, -857, 0},
            {-1917, 2622, 1069, 0}, {-1404, 1398, 1754, 0}, {-1650, 2568, 1789, 0},
            {-1119, 3386, 2014, 0}, {-1038, 2297, 2198, 0}, {-1521, 3690, 1699, 0},
            {-1001, 3509, 1912, 0}, {-537, 1300, 2156, 0}, {-773, 447, -653, 0},
            {-1240, 1025, 1442, 0}, {-937, 126, 72, 0}, {-528, 878, 1792, 0}, {-475, -135, 1568, 0},
            {-515, -32, 1274, 0}, {-1708, 2919, -852, 0}, {-1231, 860, -629, 0},
            {2071, 3118, -269, 0}, {1918, 2699, -798, 0}, {1702, 1778, -943, 0},
            {1916, 1906, 631, 0}, {1705, 1010, 480, 0}, {1557, 607, -34, 0}, {2066, 2774, 320, 0},
            {1185, 503, 56, 0}, {819, 7023, 267, 0}, {1764, 4859, -212, 0}, {1545, 1267, 1140, 0},
            {1749, 3777, 1078, 0}, {1772, 3624, 492, 0}, {1540, 4014, 902, 0}, {126, 1371, 2085, 0},
            {367, 8117, -888, 0}, {671, 289, 1783, 0}, {475, 714, 1997, 0}, {1892, 3414, -259, 0},
            {1482, 999, 649, 0}, {2765, 1700, -243, 0}, {1621, 921, -63, 0}, {2006, 2804, -240, 0},
            {1732, 1223, 322, 0}, {2003, 2546, 202, 0}, {1619, 1150, -502, 0}, {1890, 1895, 435, 0},
            {1730, 1799, -745, 0}, {1892, 2490, -636, 0}, {1769, 2057, 802, 0},
            {1554, 913, -619, 0}, {983, 6127, -1516, 0}, {1097, 5583, 1193, 0},
            {1279, 6575, -857, 0}, {1917, 2622, 1069, 0}, {1404, 1398, 1754, 0},
            {1650, 2568, 1789, 0}, {1119, 3386, 2014, 0}, {1038, 2297, 2198, 0},
            {1521, 3690, 1699, 0}, {1001, 3509, 1912, 0}, {126, 2039, 2150, 0},
            {298, 1900, 2302, 0}, {298, 1549, 2227, 0}, {537, 1300, 2156, 0}, {773, 447, -653, 0},
            {1240, 1025, 1442, 0}, {937, 126, 72, 0}, {528, 878, 1792, 0}, {475, -135, 1568, 0},
            {515, -32, 1274, 0}, {1708, 2919, -852, 0}, {1231, 860, -629, 0}, {0, -311, 1479, 0},
            {0, 501, -949, 0}, {0, 8501, -1663, 0}, {0, 5892, -1960, 0}, {0, 8264, -720, 0},
            {0, -500, 1030, 0}, {0, 7208, 614, 0}, {0, 7406, -1916, 0}, {0, 1570, -1436, 0},
            {0, 419, 1524, 0}, {0, 1032, 1974, 0}, {0, 890, 2086, 0}, {0, 5834, 1456, 0},
            {0, -273, 1235, 0}, {-126, 1371, 2085, 0}, {-126, 2039, 2150, 0}, {-298, 1900, 2302, 0},
            {-298, 1549, 2227, 0}, {0, 3364, -1825, 0}, {-533, 7776, -1477, 0},
            {533, 7776, -1477, 0}, {0, 4345, 1955, 0}, {-1352, 3937, 1464, 0},
            {1352, 3937, 1464, 0}, {-1875, 3057, 426, 0}, {1875, 3057, 426, 0},
            {-1360, 4190, -1409, 0}, {1360, 4190, -1409, 0}, {-1475, 1861, -1005, 0},
            {1475, 1861, -1005, 0}, {-719, 406, 1553, 0}, {719, 406, 1553, 0}, {-464, -296, 752, 0},
            {464, -296, 752, 0}, {929, 364, 955, 0}, {-929, 364, 955, 0}, {348, -330, 477, 0},
            {-348, -330, 477, 0}, {0, -168, -422, 0}, {0, 3192, 2173, 0}, {2646, 2064, -20, 0},
            {2575, 1739, 96, 0}, {2475, 1403, 40, 0}, {2405, 1251, -153, 0}, {2404, 1366, -373, 0},
            {2474, 1690, -494, 0}, {2576, 2036, -440, 0}, {-2648, 2193, -241, 0},
            {-2646, 2064, -20, 0}, {-2575, 1739, 96, 0}, {-2405, 1251, -153, 0},
            {-2475, 1403, 40, 0}, {-2404, 1366, -373, 0}, {-2474, 1690, -494, 0},
            {-2576, 2036, -440, 0}, {2648, 2193, -241, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 7}, {
            {-4457, 2205, 3608, 0}, {-2191, 1127, 5629, 0}, {4457, 2205, 3609, 0},
            {2191, 1127, 5629, 0}, {0, 2591, 5571, 0}, {0, 1540, 5948, 0}, {0, 454, 6127, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 57}, {
            {-5966, -1286, -704, 0}, {-3925, -4344, -1864, 0}, {-4045, 3673, 2811, 0},
            {-4494, 4094, 891, 0}, {-3903, 771, -4682, 0}, {-4457, 2205, 3608, 0},
            {-2191, 1127, 5629, 0}, {-3079, -3626, -3888, 0}, {-4093, -3440, 3028, 0},
            {-4264, -4342, -845, 0}, {-1636, -3295, 4921, 0}, {-4244, -3928, 2075, 0},
            {-2174, -3924, -4198, 0}, {5966, -1286, -704, 0}, {3925, -4344, -1864, 0},
            {4045, 3673, 2811, 0}, {-331, -3031, 5334, 0}, {4494, 4094, 891, 0},
            {3903, 771, -4682, 0}, {4457, 2205, 3609, 0}, {2191, 1127, 5629, 0},
            {772, -35, 6095, 0}, {3079, -3626, -3888, 0}, {4093, -3440, 3028, 0},
            {4264, -4342, -845, 0}, {1636, -3295, 4921, 0}, {4244, -3928, 2075, 0},
            {2174, -3924, -4198, 0}, {0, -3178, -5259, 0}, {0, 5680, -2343, 0}, {0, 10, -6144, 0},
            {0, 5384, 2961, 0}, {0, -5874, 1800, 0}, {0, 3948, 4708, 0}, {0, 921, -6075, 0},
            {0, -1903, -5842, 0}, {0, -2188, 5741, 0}, {0, 2591, 5571, 0}, {0, -4109, 4568, 0},
            {331, -3031, 5334, 0}, {-772, -35, 6095, 0}, {0, -856, -6084, 0},
            {-4806, 2244, -3101, 0}, {4806, 2244, -3101, 0}, {-4302, 110, -4385, 0},
            {4302, 110, -4385, 0}, {-2345, -1367, -5512, 0}, {2345, -1367, -5512, 0},
            {-4683, -2857, 2766, 0}, {4683, -2857, 2766, 0}, {-3833, -4748, 719, 0},
            {3833, -4748, 719, 0}, {4741, -3609, 1498, 0}, {-4741, -3609, 1498, 0},
            {1730, -5765, -1232, 0}, {-1730, -5765, -1232, 0}, {0, 454, 6127, 0},
        } },
        .group2 = { {{33, 25, 114, 0}, 46}, {
            {-3925, -4344, -1864, 0}, {-4045, 3673, 2811, 0}, {-6031, 1124, 339, 0},
            {-5423, -2635, 1182, 0}, {-5916, 1559, 568, 0}, {-5390, 2511, 1549, 0},
            {-4494, 4094, 891, 0}, {-5876, 1704, -561, 0}, {-5253, -3109, 696, 0},
            {-5968, -1436, -275, 0}, {-3903, 771, -4682, 0}, {-4457, 2205, 3608, 0},
            {-5742, 2052, -753, 0}, {-2191, 1127, 5629, 0}, {-4093, -3440, 3028, 0},
            {-4264, -4342, -845, 0}, {-4401, 912, -4189, 0}, {3925, -4344, -1864, 0},
            {4045, 3673, 2811, 0}, {6031, 1124, 338, 0}, {5423, -2635, 1182, 0},
            {5916, 1557, 568, 0}, {5390, 2509, 1549, 0}, {4494, 4094, 891, 0},
            {5876, 1704, -561, 0}, {5253, -3109, 696, 0}, {5968, -1436, -275, 0},
            {3903, 771, -4682, 0}, {4457, 2205, 3609, 0}, {5742, 2052, -753, 0},
            {2191, 1127, 5629, 0}, {4093, -3440, 3028, 0}, {4264, -4342, -845, 0},
            {4401, 912, -4189, 0}, {-4806, 2244, -3101, 0}, {4806, 2244, -3101, 0},
            {-3835, 3184, 3593, 0}, {3834, 3183, 3594, 0}, {-5978, 1022, 982, 0},
            {5978, 1022, 982, 0}, {-4302, 110, -4385, 0}, {4302, 110, -4385, 0},
            {-2345, -1367, -5512, 0}, {2345, -1367, -5512, 0}, {4741, -3609, 1498, 0},
            {-4741, -3609, 1498, 0},
        } },
        .group3 = { {{33, 25, 114, 0}, 40}, {
            {-5150, 3191, -1023, 0}, {-3185, 1732, -4960, 0}, {-1282, -931, -5936, 0},
            {-4181, -393, 4485, 0}, {-3116, -3421, 4042, 0}, {-1808, -5870, 138, 0},
            {-4982, 1978, 3002, 0}, {-3412, -5069, 643, 0}, {-6012, -645, 1088, 0},
            {-4299, 2798, 3382, 0}, {-5876, 1704, -561, 0}, {-808, -4087, -4516, 0},
            {-4329, -4296, -745, 0}, {-3561, -4988, 431, 0}, {-4401, 912, -4189, 0},
            {-2174, -3924, -4198, 0}, {5150, 3191, -1023, 0}, {3185, 1732, -4960, 0},
            {1282, -931, -5936, 0}, {4181, -393, 4485, 0}, {3116, -3421, 4042, 0},
            {1808, -5870, 138, 0}, {4982, 1978, 3002, 0}, {3412, -5069, 643, 0},
            {6012, -645, 1088, 0}, {4299, 2798, 3382, 0}, {5876, 1704, -561, 0},
            {808, -4087, -4516, 0}, {4329, -4296, -745, 0}, {3561, -4988, 431, 0},
            {4401, 912, -4189, 0}, {2174, -3924, -4198, 0}, {0, -5987, -1378, 0},
            {0, 4202, 4483, 0}, {-5978, 1022, 982, 0}, {5978, 1022, 982, 0},
            {-2345, -1367, -5512, 0}, {2345, -1367, -5512, 0}, {-5773, -1028, 1833, 0},
            {5773, -1028, 1833, 0},
        } },
        .group4 = { {{219, 0, 0, 0}, 34}, {
            {-7068, -1803, -1073, 0}, {-2867, -6789, 217, 0}, {-5058, 5276, -966, 0},
            {-3012, -4023, 5395, 0}, {-4307, 3453, 4887, 0}, {-2155, -4767, -5195, 0},
            {-3253, -116, 6615, 0}, {-2162, -1185, -6948, 0}, {-3373, 2460, -6077, 0},
            {7068, -1803, -1073, 0}, {2867, -6789, 217, 0}, {5058, 5276, -966, 0},
            {3012, -4023, 5395, 0}, {4307, 3453, 4887, 0}, {2155, -4767, -5195, 0},
            {3253, -116, 6615, 0}, {2162, -1185, -6948, 0}, {3373, 2460, -6077, 0},
            {5925, 2206, 3793, 0}, {5004, -728, 5365, 0}, {4732, -3890, 4103, 0},
            {4473, -5858, -208, 0}, {3666, -4410, -4634, 0}, {3524, -1495, -6301, 0},
            {4683, 1500, -5493, 0}, {-6367, 3524, -1182, 0}, {-5925, 2206, 3793, 0},
            {-5004, -728, 5365, 0}, {-4473, -5858, -208, 0}, {-4732, -3890, 4103, 0},
            {-3666, -4410, -4634, 0}, {-3524, -1495, -6301, 0}, {-4683, 1500, -5493, 0},
            {6367, 3524, -1182, 0},
        } },
        .group5 = { {{178, 178, 178, 0}, 9}, {
            {1619, -1697, 3358, 0}, {1144, -2717, 2844, 0}, {1146, -676, 3874, 0},
            {-1619, -1697, 3358, 0}, {-1144, -2717, 2844, 0}, {-1146, -676, 3874, 0},
            {0, -252, 4088, 0}, {0, -1846, 3656, 0}, {0, -3139, 2632, 0},
        } },
        .prims04 = {
            {{0, 102, 45, 111}, {595, 591, 596}, {0, 0}, {{237, 255}, {248, 255}, {241, 189}}, 0x00, 3},
            {{0, 45, 15, 111}, {591, 589, 596}, {0, 0}, {{248, 255}, {237, 255}, {242, 189}}, 0x00, 3},
            {{0, 15, 16, 111}, {589, 590, 596}, {0, 0}, {{236, 255}, {248, 255}, {241, 190}}, 0x00, 3},
            {{0, 16, 113, 111}, {590, 597, 596}, {0, 0}, {{237, 255}, {248, 255}, {241, 190}}, 0x00, 3},
            {{0, 111, 98, 102}, {596, 594, 595}, {0, 0}, {{242, 189}, {248, 255}, {237, 255}}, 0x00, 3},
            {{0, 111, 65, 98}, {596, 592, 594}, {0, 0}, {{242, 190}, {237, 255}, {247, 255}}, 0x00, 3},
            {{0, 111, 66, 65}, {596, 593, 592}, {0, 0}, {{241, 189}, {248, 254}, {237, 255}}, 0x00, 3},
            {{0, 111, 113, 66}, {596, 597, 593}, {0, 0}, {{241, 190}, {237, 255}, {248, 254}}, 0x00, 3},
        },
        .prims06 = {
            {{0, 121, 109, 104}, {454, 446, 441}, {0, 0}},
            {{0, 30, 128, 105}, {416, 456, 442}, {0, 0}},
            {{0, 109, 121, 30}, {446, 454, 416}, {0, 0}},
            {{0, 105, 128, 120}, {442, 456, 453}, {0, 0}},
            {{0, 31, 8, 108}, {417, 414, 445}, {0, 0}},
            {{0, 108, 114, 31}, {445, 449, 417}, {0, 0}},
            {{0, 120, 128, 130}, {453, 456, 458}, {0, 0}},
            {{0, 147, 69, 148}, {578, 564, 579}, {0, 0}},
            {{0, 146, 69, 147}, {577, 564, 578}, {0, 0}},
            {{0, 145, 69, 146}, {576, 564, 577}, {0, 0}},
            {{0, 104, 106, 14}, {441, 443, 415}, {0, 0}},
            {{0, 121, 104, 14}, {454, 441, 415}, {0, 0}},
            {{0, 137, 134, 43}, {465, 462, 421}, {0, 0}},
            {{0, 106, 108, 8}, {443, 445, 414}, {0, 0}},
            {{0, 8, 14, 106}, {414, 415, 443}, {0, 0}},
            {{0, 134, 46, 107}, {462, 423, 444}, {0, 0}},
            {{0, 107, 46, 115}, {444, 423, 450}, {0, 0}},
            {{0, 48, 41, 130}, {424, 419, 458}, {0, 0}},
            {{0, 42, 44, 132}, {420, 422, 460}, {0, 0}},
            {{0, 46, 134, 137}, {423, 462, 465}, {0, 0}},
            {{0, 112, 44, 116}, {448, 422, 451}, {0, 0}},
            {{0, 143, 69, 144}, {574, 564, 575}, {0, 0}},
            {{0, 43, 134, 139}, {421, 462, 467}, {0, 0}},
            {{0, 152, 19, 153}, {583, 555, 584}, {0, 0}},
            {{0, 149, 19, 156}, {580, 555, 587}, {0, 0}},
            {{0, 150, 19, 149}, {581, 555, 580}, {0, 0}},
            {{0, 151, 19, 150}, {582, 555, 581}, {0, 0}},
            {{0, 153, 19, 151}, {584, 555, 582}, {0, 0}},
            {{0, 154, 19, 152}, {585, 555, 583}, {0, 0}},
            {{0, 155, 19, 154}, {586, 555, 585}, {0, 0}},
            {{0, 156, 19, 155}, {587, 555, 586}, {0, 0}},
            {{0, 122, 104, 109}, {455, 441, 446}, {0, 0}},
            {{0, 105, 129, 80}, {442, 457, 430}, {0, 0}},
            {{0, 80, 122, 109}, {430, 455, 446}, {0, 0}},
            {{0, 120, 129, 105}, {453, 457, 442}, {0, 0}},
            {{0, 108, 57, 81}, {445, 427, 431}, {0, 0}},
            {{0, 81, 114, 108}, {431, 449, 445}, {0, 0}},
            {{0, 131, 129, 120}, {459, 457, 453}, {0, 0}},
            {{0, 64, 106, 104}, {429, 443, 441}, {0, 0}},
            {{0, 122, 64, 104}, {455, 429, 441}, {0, 0}},
            {{0, 141, 90, 117}, {468, 433, 452}, {0, 0}},
            {{0, 57, 108, 106}, {427, 445, 443}, {0, 0}},
            {{0, 106, 64, 57}, {443, 429, 427}, {0, 0}},
            {{0, 107, 99, 135}, {444, 438, 463}, {0, 0}},
            {{0, 115, 99, 107}, {450, 438, 444}, {0, 0}},
            {{0, 131, 94, 101}, {459, 434, 439}, {0, 0}},
            {{0, 133, 97, 95}, {461, 437, 435}, {0, 0}},
            {{0, 63, 97, 112}, {428, 437, 448}, {0, 0}},
            {{0, 112, 116, 63}, {448, 451, 428}, {0, 0}},
            {{0, 107, 135, 138}, {444, 463, 466}, {0, 0}},
            {{0, 138, 135, 96}, {466, 463, 436}, {0, 0}},
            {{0, 96, 56, 94}, {436, 426, 434}, {0, 0}},
            {{0, 144, 69, 145}, {575, 564, 576}, {0, 0}},
            {{0, 148, 69, 157}, {579, 564, 588}, {0, 0}},
            {{0, 157, 69, 142}, {588, 564, 573}, {0, 0}},
            {{0, 142, 69, 143}, {573, 564, 574}, {0, 0}},
            {{0, 56, 101, 94}, {426, 439, 434}, {0, 0}},
            {{0, 41, 48, 7}, {419, 424, 413}, {0, 0}},
            {{0, 105, 109, 30}, {442, 446, 416}, {0, 0}},
            {{0, 80, 109, 105}, {430, 446, 442}, {0, 0}},
            {{0, 130, 110, 120}, {458, 447, 453}, {0, 0}},
            {{0, 120, 110, 131}, {453, 447, 459}, {0, 0}},
            {{0, 136, 135, 99}, {464, 463, 438}, {0, 0}},
            {{0, 96, 135, 136}, {436, 463, 464}, {0, 0}},
            {{0, 41, 7, 43}, {419, 413, 421}, {0, 0}},
            {{0, 139, 134, 107}, {467, 462, 444}, {0, 0}},
            {{0, 138, 139, 107}, {466, 467, 444}, {0, 0}},
            {{0, 99, 133, 136}, {438, 461, 464}, {0, 0}},
            {{0, 137, 132, 46}, {465, 460, 423}, {0, 0}},
            {{0, 133, 95, 136}, {461, 435, 464}, {0, 0}},
            {{0, 137, 42, 132}, {465, 420, 460}, {0, 0}},
            {{0, 141, 117, 39}, {468, 452, 418}, {0, 0}},
            {{0, 89, 90, 141}, {432, 433, 468}, {0, 0}},
        },
        .prims07 = {
            {{1, 47, 17, 0}, {515, 525, 529, 516}},
            {{2, 29, 48, 130}, {551, 530, 526, 517}},
            {{2, 130, 47, 1}, {516, 529, 551, 517}},
            {{3, 28, 18, 4}, {519, 519, 518, 518}},
            {{4, 18, 7, 5}, {520, 522, 519, 519}},
            {{29, 5, 7, 48}, {530, 522, 520, 526}},
            {{0, 17, 126, 6}, {521, 549, 525, 515}},
            {{3, 6, 126, 28}, {518, 549, 521, 518}},
            {{70, 54, 53, 72}, {425, 425, 425, 425}},
            {{103, 110, 130, 41}, {419, 458, 447, 440}},
            {{102, 115, 46, 45}, {527, 528, 547, 547}},
            {{15, 45, 46, 132}, {553, 528, 527, 523}},
            {{15, 132, 44, 16}, {524, 524, 553, 523}},
            {{113, 16, 44, 112}, {548, 524, 524, 548}},
            {{27, 1, 0, 21}, {412, 412, 412, 412}},
            {{23, 21, 0, 6}, {412, 412, 412, 412}},
            {{25, 23, 6, 3}, {412, 412, 412, 412}},
            {{25, 3, 4, 22}, {412, 412, 412, 412}},
            {{20, 5, 29, 24}, {412, 412, 412, 412}},
            {{24, 29, 2, 26}, {412, 412, 412, 412}},
            {{27, 26, 2, 1}, {412, 412, 412, 412}},
            {{20, 22, 4, 5}, {412, 412, 412, 412}},
            {{50, 49, 67, 100}, {545, 541, 531, 532}},
            {{51, 131, 101, 79}, {542, 546, 552, 533}},
            {{51, 50, 100, 131}, {552, 545, 532, 533}},
            {{52, 53, 68, 78}, {534, 535, 535, 534}},
            {{53, 54, 56, 68}, {535, 538, 536, 535}},
            {{79, 101, 56, 54}, {536, 538, 546, 542}},
            {{49, 55, 127, 67}, {541, 550, 537, 531}},
            {{52, 78, 127, 55}, {537, 550, 534, 534}},
            {{103, 94, 131, 110}, {447, 459, 434, 440}},
            {{102, 98, 99, 115}, {547, 544, 543, 547}},
            {{65, 133, 99, 98}, {543, 544, 554, 539}},
            {{65, 66, 97, 133}, {554, 540, 540, 539}},
            {{113, 112, 97, 66}, {540, 540, 548, 548}},
            {{77, 71, 49, 50}, {425, 425, 425, 425}},
            {{73, 55, 49, 71}, {425, 425, 425, 425}},
            {{75, 52, 55, 73}, {425, 425, 425, 425}},
            {{75, 72, 53, 52}, {425, 425, 425, 425}},
            {{74, 79, 54, 70}, {425, 425, 425, 425}},
            {{76, 51, 79, 74}, {425, 425, 425, 425}},
            {{76, 77, 50, 51}, {425, 425, 425, 425}},
            {{150, 149, 21, 23}, {559, 557, 580, 581}},
            {{151, 150, 23, 25}, {561, 559, 581, 582}},
            {{153, 151, 25, 22}, {558, 561, 582, 584}},
            {{152, 153, 22, 20}, {556, 558, 584, 583}},
            {{154, 152, 20, 24}, {560, 556, 583, 585}},
            {{154, 24, 26, 155}, {586, 562, 560, 585}},
            {{155, 26, 27, 156}, {587, 563, 562, 586}},
            {{156, 27, 21, 149}, {580, 557, 563, 587}},
            {{144, 72, 75, 143}, {574, 570, 567, 575}},
            {{143, 75, 73, 142}, {573, 568, 570, 574}},
            {{145, 70, 72, 144}, {575, 567, 565, 576}},
            {{146, 74, 70, 145}, {576, 565, 569, 577}},
            {{146, 147, 76, 74}, {569, 571, 578, 577}},
            {{147, 148, 77, 76}, {571, 572, 579, 578}},
            {{142, 73, 71, 157}, {588, 566, 568, 573}},
            {{148, 157, 71, 77}, {572, 566, 588, 579}},
        },
        .prims10 = {
            {{0, 28, 126, 33}, {255, 229, 102, 0}, {{232, 241}, {231, 251}, {212, 245}}, 0x00, 1},
            {{0, 34, 10, 33}, {255, 229, 102, 0}, {{208, 242}, {232, 247}, {211, 251}}, 0x00, 1},
            {{0, 33, 10, 28}, {255, 229, 102, 0}, {{213, 248}, {231, 240}, {231, 249}}, 0x00, 1},
            {{0, 34, 33, 35}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 11, 35, 33}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 33, 126, 11}, {255, 229, 102, 0}, {{210, 244}, {231, 248}, {212, 253}}, 0x00, 1},
            {{0, 11, 126, 12}, {255, 229, 102, 0}, {{214, 246}, {230, 241}, {231, 249}}, 0x00, 1},
            {{0, 11, 12, 13}, {255, 229, 102, 0}, {{215, 246}, {231, 241}, {231, 249}}, 0x00, 1},
            {{0, 36, 37, 35}, {255, 229, 102, 0}, {{221, 246}, {214, 241}, {209, 254}}, 0x00, 1},
            {{0, 35, 37, 34}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 38, 36, 35}, {255, 229, 102, 0}, {{215, 239}, {221, 245}, {207, 253}}, 0x00, 1},
            {{0, 11, 38, 35}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 118, 119, 40}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 118, 40, 37}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 118, 37, 36}, {255, 229, 102, 0}, {{222, 252}, {204, 249}, {222, 240}}, 0x00, 1},
            {{0, 40, 119, 116}, {255, 229, 102, 0}, {{212, 249}, {215, 240}, {231, 246}}, 0x00, 1},
            {{0, 37, 40, 34}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 34, 40, 44}, {255, 229, 102, 0}, {{212, 252}, {212, 243}, {231, 247}}, 0x00, 1},
            {{0, 34, 44, 42}, {255, 229, 102, 0}, {{212, 247}, {231, 237}, {231, 248}}, 0x00, 1},
            {{0, 34, 42, 10}, {255, 229, 102, 0}, {{211, 249}, {231, 239}, {231, 249}}, 0x00, 1},
            {{0, 116, 44, 40}, {255, 229, 102, 0}, {{232, 237}, {231, 244}, {211, 241}}, 0x00, 1},
            {{0, 83, 127, 78}, {255, 229, 102, 0}, {{212, 245}, {231, 251}, {232, 241}}, 0x00, 1},
            {{0, 83, 59, 84}, {255, 229, 102, 0}, {{211, 251}, {232, 247}, {208, 242}}, 0x00, 1},
            {{0, 78, 59, 83}, {255, 229, 102, 0}, {{231, 249}, {231, 240}, {213, 248}}, 0x00, 1},
            {{0, 85, 83, 84}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 83, 85, 60}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 60, 127, 83}, {255, 229, 102, 0}, {{212, 253}, {231, 248}, {210, 244}}, 0x00, 1},
            {{0, 61, 127, 60}, {255, 229, 102, 0}, {{231, 249}, {230, 241}, {214, 246}}, 0x00, 1},
            {{0, 62, 61, 60}, {255, 229, 102, 0}, {{231, 249}, {231, 241}, {215, 246}}, 0x00, 1},
            {{0, 85, 87, 86}, {255, 229, 102, 0}, {{209, 254}, {214, 241}, {221, 246}}, 0x00, 1},
            {{0, 84, 87, 85}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 85, 88, 60}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 93, 92, 91}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 87, 93, 91}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 86, 87, 91}, {255, 229, 102, 0}, {{222, 240}, {204, 249}, {222, 252}}, 0x00, 1},
            {{0, 63, 92, 93}, {255, 229, 102, 0}, {{231, 246}, {215, 240}, {212, 249}}, 0x00, 1},
            {{0, 84, 93, 87}, {255, 229, 102, 0}, {{209, 247}, {209, 250}, {211, 249}}, 0x00, 1},
            {{0, 97, 93, 84}, {255, 229, 102, 0}, {{231, 247}, {212, 243}, {212, 252}}, 0x00, 1},
            {{0, 95, 97, 84}, {255, 229, 102, 0}, {{231, 248}, {231, 237}, {212, 247}}, 0x00, 1},
            {{0, 59, 95, 84}, {255, 229, 102, 0}, {{231, 249}, {231, 239}, {211, 249}}, 0x00, 1},
            {{0, 93, 97, 63}, {255, 229, 102, 0}, {{211, 241}, {231, 244}, {232, 237}}, 0x00, 1},
            {{0, 88, 85, 86}, {255, 229, 102, 0}, {{215, 239}, {207, 253}, {221, 245}}, 0x00, 1},
        },
        .prims11 = {
            {{36, 38, 124, 39}, {255, 229, 102, 0}, {{231, 241}, {231, 247}, {215, 247}, {222, 241}}, 0x00, 1, {0, 0}},
            {{124, 38, 11, 13}, {255, 229, 102, 0}, {{231, 240}, {215, 240}, {215, 248}, {230, 248}}, 0x00, 1, {0, 0}},
            {{36, 39, 117, 118}, {255, 229, 102, 0}, {{222, 246}, {230, 246}, {230, 251}, {222, 251}}, 0x00, 1, {0, 0}},
            {{86, 89, 125, 88}, {255, 229, 102, 0}, {{215, 247}, {231, 247}, {231, 241}, {222, 241}}, 0x00, 1, {0, 0}},
            {{125, 62, 60, 88}, {255, 229, 102, 0}, {{215, 248}, {215, 240}, {231, 240}, {230, 248}}, 0x00, 1, {0, 0}},
            {{86, 91, 90, 89}, {255, 229, 102, 0}, {{230, 251}, {230, 246}, {222, 246}, {222, 251}}, 0x00, 1, {0, 0}},
            {{90, 91, 118, 117}, {255, 229, 102, 0}, {{230, 243}, {222, 243}, {222, 253}, {230, 252}}, 0x00, 1, {0, 0}},
            {{91, 92, 119, 118}, {255, 229, 102, 0}, {{222, 251}, {211, 251}, {211, 239}, {222, 239}}, 0x00, 1, {0, 0}},
            {{116, 119, 92, 63}, {255, 229, 102, 0}, {{231, 251}, {219, 251}, {219, 242}, {231, 242}}, 0x00, 1, {0, 0}},
        },
        .prims12 = {
            {{0, 39, 124, 31}, {482, 505, 480}, {0, 0}, {{145, 128}, {156, 113}, {153, 64}}, 0x00, 0},
            {{0, 128, 30, 32}, {509, 479, 481}, {0, 0}, {{246, 87}, {235, 32}, {211, 23}}, 0x00, 0},
            {{0, 8, 31, 32}, {470, 480, 481}, {0, 0}, {{169, 24}, {153, 64}, {201, 19}}, 0x00, 0},
            {{0, 32, 121, 14}, {481, 503, 475}, {0, 0}, {{202, 19}, {254, 0}, {149, 1}}, 0x00, 0},
            {{0, 9, 32, 31}, {471, 481, 480}, {0, 0}, {{203, 76}, {202, 19}, {153, 64}}, 0x00, 0},
            {{0, 121, 32, 30}, {503, 481, 479}, {0, 0}, {{254, 1}, {202, 19}, {241, 30}}, 0x00, 0},
            {{0, 128, 47, 130}, {509, 485, 511}, {0, 0}, {{246, 87}, {237, 127}, {248, 153}}, 0x00, 0},
            {{0, 31, 124, 13}, {480, 505, 474}, {0, 0}, {{153, 64}, {156, 113}, {173, 107}}, 0x00, 0},
            {{0, 39, 123, 141}, {406, 410, 411}, {0, 0}, {{5, 128}, {39, 100}, {39, 139}}, 0x00, 0},
            {{0, 18, 28, 10}, {477, 478, 472}, {0, 0}, {{203, 191}, {191, 162}, {185, 186}}, 0x00, 0},
            {{0, 10, 42, 137}, {472, 483, 514}, {0, 0}, {{231, 59}, {230, 31}, {240, 51}}, 0x00, 0},
            {{0, 7, 18, 43}, {469, 477, 484}, {0, 0}, {{208, 13}, {211, 38}, {212, 7}}, 0x00, 0},
            {{0, 12, 17, 9}, {473, 476, 471}, {0, 0}, {{189, 115}, {215, 116}, {203, 76}}, 0x00, 0},
            {{0, 129, 58, 82}, {510, 488, 498}, {0, 0}, {{246, 88}, {203, 76}, {212, 23}}, 0x00, 0},
            {{0, 13, 12, 9}, {474, 473, 471}, {0, 0}, {{173, 107}, {189, 115}, {203, 76}}, 0x00, 0},
            {{0, 12, 126, 17}, {473, 507, 476}, {0, 0}, {{189, 115}, {195, 131}, {215, 116}}, 0x00, 0},
            {{0, 32, 9, 128}, {481, 471, 509}, {0, 0}, {{211, 23}, {203, 76}, {246, 87}}, 0x00, 0},
            {{0, 81, 125, 89}, {497, 506, 499}, {0, 0}, {{153, 64}, {156, 113}, {145, 128}}, 0x00, 0},
            {{0, 82, 80, 129}, {498, 496, 510}, {0, 0}, {{211, 23}, {235, 31}, {246, 88}}, 0x00, 0},
            {{0, 82, 81, 57}, {498, 497, 487}, {0, 0}, {{202, 19}, {153, 64}, {170, 24}}, 0x00, 0},
            {{0, 82, 57, 64}, {498, 487, 492}, {0, 0}, {{202, 19}, {170, 24}, {148, 0}}, 0x00, 0},
            {{0, 81, 82, 58}, {497, 498, 488}, {0, 0}, {{153, 64}, {202, 19}, {203, 76}}, 0x00, 0},
            {{0, 80, 82, 122}, {496, 498, 504}, {0, 0}, {{241, 30}, {202, 19}, {254, 0}}, 0x00, 0},
            {{0, 131, 100, 129}, {512, 502, 510}, {0, 0}, {{248, 154}, {236, 127}, {246, 87}}, 0x00, 0},
            {{0, 62, 125, 81}, {491, 506, 497}, {0, 0}, {{173, 107}, {156, 113}, {153, 64}}, 0x00, 0},
            {{0, 141, 123, 89}, {411, 410, 408}, {0, 0}, {{37, 117}, {39, 100}, {74, 128}}, 0x00, 0},
            {{0, 59, 78, 68}, {489, 495, 494}, {0, 0}, {{231, 59}, {217, 65}, {211, 38}}, 0x00, 0},
            {{0, 136, 95, 59}, {513, 500, 489}, {0, 0}, {{230, 31}, {240, 51}, {231, 59}}, 0x00, 0},
            {{0, 96, 68, 56}, {501, 494, 486}, {0, 0}, {{212, 7}, {211, 38}, {208, 13}}, 0x00, 0},
            {{0, 58, 67, 61}, {488, 493, 490}, {0, 0}, {{203, 76}, {215, 116}, {189, 115}}, 0x00, 0},
            {{0, 58, 61, 62}, {488, 490, 491}, {0, 0}, {{203, 76}, {189, 115}, {173, 107}}, 0x00, 0},
            {{0, 67, 127, 61}, {493, 508, 490}, {0, 0}, {{215, 116}, {195, 131}, {189, 115}}, 0x00, 0},
            {{0, 9, 31, 13}, {471, 480, 474}, {0, 0}, {{203, 76}, {153, 64}, {173, 107}}, 0x00, 0},
            {{0, 64, 122, 82}, {492, 504, 498}, {0, 0}, {{148, 0}, {254, 0}, {202, 19}}, 0x00, 0},
            {{0, 14, 8, 32}, {475, 470, 481}, {0, 0}, {{148, 0}, {170, 24}, {202, 19}}, 0x00, 0},
            {{0, 62, 81, 58}, {491, 497, 488}, {0, 0}, {{173, 107}, {153, 64}, {203, 76}}, 0x00, 0},
            {{0, 137, 43, 18}, {514, 484, 477}, {0, 0}, {{230, 31}, {212, 7}, {211, 38}}, 0x00, 0},
            {{0, 68, 96, 136}, {494, 501, 513}, {0, 0}, {{211, 38}, {212, 7}, {230, 31}}, 0x00, 0},
            {{0, 59, 68, 136}, {489, 494, 513}, {0, 0}, {{231, 59}, {211, 38}, {230, 31}}, 0x00, 0},
            {{0, 137, 18, 10}, {514, 477, 472}, {0, 0}, {{230, 31}, {231, 59}, {211, 38}}, 0x00, 0},
        },
        .prims13 = {
            {{123, 39, 31, 114}, {409, 405, 406, 410}, {{34, 33}, {0, 41}, {3, 115}, {33, 87}}, 0x00, 0, {0, 0}},
            {{17, 47, 128, 9}, {471, 509, 485, 476}, {{203, 76}, {246, 87}, {237, 127}, {215, 116}}, 0x00, 0, {0, 0}},
            {{67, 58, 129, 100}, {502, 510, 488, 493}, {{237, 127}, {246, 88}, {203, 76}, {215, 116}}, 0x00, 0, {0, 0}},
            {{123, 114, 81, 89}, {408, 407, 409, 410}, {{64, 115}, {67, 41}, {34, 33}, {33, 87}}, 0x00, 0, {0, 0}},
        },
        .prims16 = {
            {{0, 140, 43, 139}, {0, 0, 0, 0}},
            {{0, 140, 96, 94}, {0, 0, 0, 0}},
            {{0, 41, 43, 140}, {0, 0, 0, 0}},
            {{0, 140, 94, 103}, {0, 0, 0, 0}},
            {{0, 140, 103, 41}, {0, 0, 0, 0}},
            {{0, 138, 96, 140}, {0, 0, 0, 0}},
            {{0, 139, 138, 140}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2712, 1285}, 0},
    },
    /* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 49, .normal_base = 598, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
            .prim_count = {[6] = 49, [7] = 13, [16] = 15},
            .bbox = {
                {-950, -5647, -2700, 0}, {2753, 3994, 2700, 0}, {-1823, -5647, 1491, 0},
                {-214, -5647, -3378, 0}, {1859, -5647, 2707, 0}, {-1823, 3994, 1491, 0},
            },
        },
        .vertices = {
            {1837, 3995, 2701, 0}, {703, 667, 1406, 0}, {2266, 59, -1121, 0}, {2753, 408, 1, 0},
            {-427, 1251, 675, 0}, {1503, -1207, -1084, 0}, {2266, 59, 1123, 0},
            {502, -1250, 1531, 0}, {1503, -1242, 1083, 0}, {701, 661, -1404, 0},
            {1837, 3995, -2701, 0}, {502, -1250, -1552, 0}, {-950, 210, 949, 0},
            {-950, 210, -946, 0}, {495, -1964, -1084, 0}, {-418, -2534, -625, 0},
            {-779, -2098, -943, 0}, {-779, -2098, 946, 0}, {-418, -2534, 627, 0},
            {495, -1959, 1083, 0}, {-278, 1596, 1, 0}, {-9, -2432, 0, 0}, {2007, -825, 0, 0},
            {1443, -5647, 864, 0}, {581, -5647, 864, 0}, {150, -5647, 0, 0}, {581, -5647, -864, 0},
            {1443, -5647, -864, 0}, {1874, -5647, 0, 0}, {871, 1627, 785, 0}, {1407, 1572, 764, 0},
            {1407, 1571, -764, 0}, {870, 1625, -784, 0}, {501, 1224, 1093, 0},
            {500, 1222, -1092, 0}, {1337, 642, 1373, 0}, {1336, 636, -1371, 0},
            {1660, 1206, -1084, 0}, {1660, 1209, 1085, 0}, {760, -301, -1673, 0},
            {761, -298, 1662, 0}, {-762, 1045, 1, 0}, {-427, 1251, -671, 0}, {-946, -705, -1167, 0},
            {-946, -705, 1170, 0}, {2545, -299, 1, 0}, {1187, 1887, 1, 0}, {2346, 1319, 1, 0},
            {427, 1778, 1, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 34}, {
            {-1250, 1766, 5751, 0}, {3570, 861, -4926, 0}, {5608, 2510, 0, 0},
            {-2982, 4494, 2943, 0}, {3542, 862, 4945, 0}, {-210, -1796, 5872, 0},
            {-1256, 1800, -5739, 0}, {-216, -1814, -5866, 0}, {-4656, 2038, 3452, 0},
            {-4659, 2043, -3445, 0}, {-2973, -4442, -3030, 0}, {-4101, -3024, -3434, 0},
            {-4072, -3026, 3466, 0}, {-2977, -4417, 3063, 0}, {-3289, 5189, -2, 0},
            {-915, 5538, 2498, 0}, {1821, 5491, 2070, 0}, {1817, 5489, -2077, 0},
            {-919, 5536, -2502, 0}, {-2027, 3122, 4888, 0}, {-2031, 3123, -4886, 0},
            {1580, 1221, 5811, 0}, {1587, 1267, -5799, 0}, {3562, 3250, -3808, 0},
            {3566, 3252, 3802, 0}, {217, 448, -6124, 0}, {221, 384, 6128, 0}, {-5255, 3183, -1, 0},
            {-2983, 4494, -2942, 0}, {-4395, -195, -4288, 0}, {-4365, -223, 4318, 0},
            {995, 6063, -4, 0}, {4830, 3797, -2, 0}, {-1425, 5976, -4, 0},
        } },
        .group1 = { {{63, 63, 63, 3}, 20}, {
            {1277, 4839, 2800, 0}, {-2541, -1089, 5024, 0}, {3117, -279, -4805, 0},
            {3115, -280, 4806, 0}, {-2541, -1089, -5024, 0}, {1277, 4839, -2800, 0},
            {-2972, -339, -4893, 0}, {-2974, -339, 4891, 0}, {-5727, -292, 0, 0},
            {5731, -184, -1, 0}, {-2535, 3821, -3443, 0}, {2972, 2729, -4075, 0},
            {2972, 2729, 4075, 0}, {-2535, 3821, 3443, 0}, {-5292, 1913, 1105, 0},
            {-5292, 1913, -1105, 0}, {2969, -2182, 4394, 0}, {2969, -2182, -4394, 0},
            {5726, -273, 157, 0}, {5726, -273, -157, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(24, 3352), BAG2_COPY_OUT(25, 3353), BAG2_COPY_OUT(26, 3354),
            BAG2_COPY_OUT(27, 3355), BAG2_COPY_OUT(28, 3356), BAG2_COPY_OUT(23, 3351),
        },
        .prims06 = {
            {{0, 0, 33, 29}, {632, 646, 642}, {0, 0}},
            {{0, 1, 33, 0}, {633, 646, 632}, {0, 0}},
            {{0, 29, 30, 0}, {642, 643, 632}, {0, 0}},
            {{0, 0, 38, 35}, {632, 651, 648}, {0, 0}},
            {{0, 30, 38, 0}, {643, 651, 632}, {0, 0}},
            {{0, 1, 0, 35}, {633, 632, 648}, {0, 0}},
            {{0, 47, 37, 2}, {630, 621, 599}, {0, 0}},
            {{0, 6, 38, 47}, {602, 622, 630}, {0, 0}},
            {{0, 39, 36, 9}, {623, 620, 604}, {0, 0}},
            {{0, 6, 35, 38}, {602, 619, 622}, {0, 0}},
            {{0, 40, 35, 6}, {624, 619, 602}, {0, 0}},
            {{0, 10, 34, 9}, {637, 647, 636}, {0, 0}},
            {{0, 32, 34, 10}, {645, 647, 637}, {0, 0}},
            {{0, 10, 36, 37}, {637, 649, 650}, {0, 0}},
            {{0, 31, 32, 10}, {644, 645, 637}, {0, 0}},
            {{0, 9, 36, 10}, {636, 649, 637}, {0, 0}},
            {{0, 37, 31, 10}, {650, 644, 637}, {0, 0}},
            {{0, 36, 2, 37}, {620, 599, 621}, {0, 0}},
            {{0, 39, 11, 2}, {623, 605, 599}, {0, 0}},
            {{0, 9, 34, 13}, {604, 618, 607}, {0, 0}},
            {{0, 32, 48, 42}, {616, 631, 626}, {0, 0}},
            {{0, 42, 34, 32}, {626, 618, 616}, {0, 0}},
            {{0, 13, 34, 42}, {607, 618, 626}, {0, 0}},
            {{0, 16, 15, 11}, {609, 608, 605}, {0, 0}},
            {{0, 43, 16, 11}, {627, 609, 605}, {0, 0}},
            {{0, 12, 41, 4}, {606, 625, 601}, {0, 0}},
            {{0, 29, 33, 4}, {613, 617, 601}, {0, 0}},
            {{0, 17, 7, 18}, {610, 603, 611}, {0, 0}},
            {{0, 44, 7, 17}, {628, 603, 610}, {0, 0}},
            {{0, 46, 48, 32}, {629, 631, 616}, {0, 0}},
            {{0, 12, 33, 1}, {606, 617, 598}, {0, 0}},
            {{0, 42, 48, 20}, {626, 631, 612}, {0, 0}},
            {{0, 41, 42, 20}, {625, 626, 612}, {0, 0}},
            {{0, 4, 41, 20}, {601, 625, 612}, {0, 0}},
            {{0, 4, 20, 48}, {601, 612, 631}, {0, 0}},
            {{0, 42, 41, 13}, {626, 625, 607}, {0, 0}},
            {{0, 12, 13, 41}, {606, 607, 625}, {0, 0}},
            {{0, 46, 30, 29}, {629, 614, 613}, {0, 0}},
            {{0, 40, 1, 35}, {624, 598, 619}, {0, 0}},
            {{0, 40, 7, 44}, {624, 603, 628}, {0, 0}},
            {{0, 47, 3, 6}, {630, 600, 602}, {0, 0}},
            {{0, 2, 3, 47}, {599, 600, 630}, {0, 0}},
            {{0, 29, 48, 46}, {613, 631, 629}, {0, 0}},
            {{0, 32, 31, 46}, {616, 615, 629}, {0, 0}},
            {{0, 6, 7, 40}, {602, 603, 624}, {0, 0}},
            {{0, 2, 36, 39}, {599, 620, 623}, {0, 0}},
            {{0, 43, 11, 39}, {627, 605, 623}, {0, 0}},
            {{0, 4, 33, 12}, {601, 617, 606}, {0, 0}},
            {{0, 4, 48, 29}, {601, 631, 613}, {0, 0}},
        },
        .prims07 = {
            {{31, 37, 47, 46}, {629, 630, 621, 615}},
            {{23, 8, 22, 28}, {641, 641, 635, 635}},
            {{30, 46, 47, 38}, {622, 630, 629, 614}},
            {{12, 44, 43, 13}, {607, 627, 628, 606}},
            {{26, 27, 5, 14}, {638, 634, 634, 638}},
            {{24, 19, 8, 23}, {635, 635, 639, 639}},
            {{17, 16, 43, 44}, {628, 627, 609, 610}},
            {{27, 28, 22, 5}, {634, 641, 641, 634}},
            {{25, 21, 19, 24}, {639, 639, 640, 640}},
            {{25, 26, 14, 21}, {640, 638, 638, 640}},
            {{15, 16, 17, 18}, {611, 610, 609, 608}},
            {{13, 43, 39, 9}, {604, 623, 627, 607}},
            {{12, 1, 40, 44}, {628, 624, 598, 606}},
        },
        .prims16 = {
            {{0, 45, 2, 5}, {0, 0, 0, 0}},
            {{0, 45, 3, 2}, {0, 0, 0, 0}},
            {{0, 8, 7, 6}, {0, 0, 0, 0}},
            {{0, 45, 22, 8}, {0, 0, 0, 0}},
            {{0, 6, 3, 45}, {0, 0, 0, 0}},
            {{0, 5, 2, 11}, {0, 0, 0, 0}},
            {{0, 11, 15, 14}, {0, 0, 0, 0}},
            {{0, 11, 14, 5}, {0, 0, 0, 0}},
            {{0, 7, 19, 18}, {0, 0, 0, 0}},
            {{0, 7, 8, 19}, {0, 0, 0, 0}},
            {{0, 5, 22, 45}, {0, 0, 0, 0}},
            {{0, 19, 21, 18}, {0, 0, 0, 0}},
            {{0, 18, 21, 15}, {0, 0, 0, 0}},
            {{0, 15, 21, 14}, {0, 0, 0, 0}},
            {{0, 8, 6, 45}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4092, 963, -479}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 31, .normal_base = 652, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[7] = 20, [13] = 4, [16] = 18},
            .bbox = {
                {-1512, -7252, -1772, 0}, {1586, 0, 1772, 0}, {-2039, -7252, -1196, 0},
                {537, -7252, -2338, 0}, {-478, -7252, 2326, 0}, {-2039, 0, -1196, 0},
            },
        },
        .vertices = {
            {-548, -502, -1173, 0}, {568, -502, -1173, 0}, {-1106, -502, 0, 0},
            {-548, -502, 1173, 0}, {568, -502, 1173, 0}, {1127, -502, 0, 0},
            {-727, -3547, -1512, 0}, {740, -3547, -1512, 0}, {-1460, -3547, 0, 0},
            {-727, -3547, 1512, 0}, {740, -3547, 1512, 0}, {1474, -3547, 0, 0},
            {-635, -6275, -1490, 0}, {664, -6275, -1490, 0}, {-1317, -6265, -18, 0},
            {-559, -6265, 1469, 0}, {664, -6275, 1490, 0}, {1380, -6256, 35, 0}, {-3, -7253, 0, 0},
            {-690, -6472, 1746, 0}, {-1513, -6453, -8, 0}, {771, -6463, -1772, 0},
            {-740, -6463, -1772, 0}, {771, -6463, 1772, 0}, {1587, -6406, 29, 0},
            {1586, -6923, 33, 0}, {765, -7017, -1761, 0}, {-740, -7017, -1761, 0},
            {-1510, -6961, -7, 0}, {-691, -6999, 1733, 0}, {765, -7017, 1761, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 9}, {
            {3600, 2332, -4398, 0}, {2452, 2468, 5064, 0}, {5762, 2061, 544, 0},
            {3270, 310, -5192, 0}, {3248, 313, 5206, 0}, {6139, 241, 14, 0}, {2901, 3074, -4459, 0},
            {2845, 3031, 4524, 0}, {5490, 2759, 35, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 28}, {
            {-2469, 2433, -5073, 0}, {3600, 2332, -4399, 0}, {-5800, 1951, -551, 0},
            {-3632, 2256, 4412, 0}, {2452, 2468, 5064, 0}, {-3273, 302, -5191, 0},
            {3270, 310, -5192, 0}, {-6141, 187, 28, 0}, {-3259, 263, 5202, 0}, {3248, 313, 5206, 0},
            {-3019, 2951, -4464, 0}, {2901, 3074, -4459, 0}, {-5617, 2490, 57, 0},
            {-2977, 2881, 4537, 0}, {2845, 3031, 4524, 0}, {5490, 2759, 35, 0},
            {-3006, 2945, 4477, 0}, {-5567, 2598, 70, 0}, {2920, 3096, -4431, 0},
            {-3048, 2994, -4415, 0}, {2844, 3054, 4509, 0}, {5466, 2806, 42, 0}, {6143, -69, 41, 0},
            {3326, -115, -5165, 0}, {-3361, -98, -5142, 0}, {-6143, -44, 81, 0},
            {-3341, -102, 5155, 0}, {3243, -113, 5217, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3351, 31), BAG2_COPY_IN(3352, 32), BAG2_COPY_IN(3353, 33),
            BAG2_COPY_IN(3354, 34), BAG2_COPY_IN(3355, 35), BAG2_COPY_IN(3356, 36),
        },
        .prims07 = {
            {{15, 9, 10, 16}, {675, 670, 669, 674}},
            {{14, 8, 9, 15}, {674, 669, 668, 673}},
            {{14, 12, 6, 8}, {668, 666, 671, 673}},
            {{13, 7, 6, 12}, {671, 666, 667, 672}},
            {{3, 4, 10, 9}, {669, 670, 665, 664}},
            {{3, 9, 8, 2}, {663, 668, 669, 664}},
            {{0, 2, 8, 6}, {666, 668, 663, 661}},
            {{0, 6, 7, 1}, {662, 667, 666, 661}},
            {{17, 13, 21, 24}, {682, 679, 672, 676}},
            {{13, 12, 22, 21}, {679, 680, 671, 672}},
            {{17, 24, 23, 16}, {675, 681, 682, 676}},
            {{16, 23, 19, 15}, {674, 677, 681, 675}},
            {{14, 15, 19, 20}, {678, 677, 674, 673}},
            {{14, 20, 22, 12}, {671, 680, 678, 673}},
            {{28, 20, 19, 29}, {687, 677, 678, 686}},
            {{29, 19, 23, 30}, {688, 681, 677, 687}},
            {{25, 30, 23, 24}, {682, 681, 688, 683}},
            {{25, 24, 21, 26}, {684, 679, 682, 683}},
            {{26, 21, 22, 27}, {685, 680, 679, 684}},
            {{28, 27, 22, 20}, {678, 680, 685, 686}},
        },
        .prims13 = {
            {{11, 7, 13, 17}, {660, 658, 655, 657}, {{107, 232}, {147, 236}, {153, 128}, {107, 128}}, 0x00, 1, {0, 0}},
            {{17, 16, 10, 11}, {657, 656, 659, 660}, {{107, 128}, {64, 128}, {64, 235}, {107, 232}}, 0x00, 1, {0, 0}},
            {{1, 7, 11, 5}, {654, 657, 655, 652}, {{107, 11}, {107, 128}, {153, 128}, {141, 8}}, 0x00, 1, {0, 0}},
            {{4, 5, 11, 10}, {656, 657, 654, 653}, {{62, 128}, {107, 128}, {107, 11}, {72, 9}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 25, 18, 30}, {0, 0, 0, 0}},
            {{0, 30, 18, 29}, {0, 0, 0, 0}},
            {{0, 29, 18, 28}, {0, 0, 0, 0}},
            {{0, 28, 18, 27}, {0, 0, 0, 0}},
            {{0, 27, 18, 26}, {0, 0, 0, 0}},
            {{0, 5, 4, 31}, {0, 0, 0, 0}},
            {{0, 1, 5, 36}, {0, 0, 0, 0}},
            {{0, 4, 3, 32}, {0, 0, 0, 0}},
            {{0, 3, 2, 33}, {0, 0, 0, 0}},
            {{0, 2, 0, 34}, {0, 0, 0, 0}},
            {{0, 0, 1, 35}, {0, 0, 0, 0}},
            {{0, 26, 18, 25}, {0, 0, 0, 0}},
            {{0, 31, 36, 5}, {0, 0, 0, 0}},
            {{0, 36, 35, 1}, {0, 0, 0, 0}},
            {{0, 35, 34, 0}, {0, 0, 0, 0}},
            {{0, 34, 33, 2}, {0, 0, 0, 0}},
            {{0, 33, 32, 3}, {0, 0, 0, 0}},
            {{0, 32, 31, 4}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1012, -5647, 0}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 44, .normal_base = 689, .group_count_a = 0, .group_count_b = 5, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 26, [7] = 26, [16] = 6},
            .bbox = {
                {-2135, -6877, -1627, 0}, {2623, 378, 2703, 0}, {-3041, -6877, -892, 0},
                {1937, -6877, -2270, 0}, {-2028, -6877, 2769, 0}, {-3041, 378, -892, 0},
            },
        },
        .vertices = {
            {486, -200, 1234, 0}, {-759, -200, -1074, 0}, {1182, -2911, -1510, 0},
            {-1444, -1627, 1537, 0}, {920, -200, 44, 0}, {-664, -918, -1551, 0},
            {-813, -2484, 1054, 0}, {-6, -792, 1725, 0}, {-1378, -4318, 2379, 0},
            {-1715, -4305, 1993, 0}, {-1790, -4334, 2704, 0}, {-990, -200, 1234, 0},
            {-739, -1829, 2292, 0}, {-990, -200, 44, 0}, {16, 379, 44, 0}, {1012, -1506, 1407, 0},
            {-2135, -4331, 2383, 0}, {1116, -2838, 1542, 0}, {256, -2967, 1523, 0},
            {403, -2585, -1628, 0}, {-197, -2613, 1945, 0}, {1851, -6507, 1673, 0},
            {1337, -6291, 1638, 0}, {1970, -6541, 1165, 0}, {1404, -6345, 1153, 0},
            {2624, -6877, 209, 0}, {1967, -6679, 204, 0}, {2498, -6868, 728, 0},
            {1969, -6668, 720, 0}, {399, -2941, 738, 0}, {1460, -3180, -17, 0},
            {465, -2919, -86, 0}, {465, -2919, -836, 0}, {1322, -3117, -828, 0},
            {1318, -3113, 723, 0}, {1739, -6559, -776, 0}, {2185, -6778, -797, 0},
            {1759, -6557, -308, 0}, {2309, -6788, -283, 0}, {1283, -5975, -1179, 0},
            {1928, -6258, -1149, 0}, {1273, -5906, -1616, 0}, {1809, -6186, -1544, 0},
            {486, -200, -1074, 0},
        },
        .group0 = { {{63, 63, 63, 3}, 23}, {
            {2848, 2832, 4093, 0}, {-3668, 2093, -3880, 0}, {4545, 1484, -3166, 0},
            {-5653, 880, 385, 0}, {5547, 1429, -269, 0}, {-4758, -1040, -3027, 0},
            {-3669, -3973, -1907, 0}, {1589, 1945, 5155, 0}, {-2862, 3084, 3896, 0},
            {-349, 2114, 5319, 0}, {-5393, -997, -1675, 0}, {4568, 1179, 3260, 0},
            {3347, -1204, 4498, 0}, {-1057, -5134, 2326, 0}, {-944, -289, -5649, 0},
            {1358, -2083, 5167, 0}, {-2265, -5268, -50, 0}, {5651, 951, 220, 0},
            {-4412, -3511, -1043, 0}, {-4908, -2931, -454, 0}, {5544, 1123, -939, 0},
            {5596, 598, 1101, 0}, {2208, 2009, -4896, 0},
        } },
        .group1 = { {{63, 63, 63, 3}, 17}, {
            {5556, 1069, -937, 0}, {-3814, -340, -4269, 0}, {2960, -589, 4876, 0},
            {5513, 1163, 1066, 0}, {-5397, -1740, -855, 0}, {-5543, -1460, -154, 0},
            {5372, 1721, 1034, 0}, {-5296, -2182, -266, 0}, {-5358, -1965, -562, 0},
            {5542, 1473, 47, 0}, {-5356, -2048, -85, 0}, {-5481, -1687, -29, 0},
            {5544, 1123, -939, 0}, {5449, 1444, 1051, 0}, {-5406, -1910, 96, 0},
            {5486, 1326, -1013, 0}, {5527, 1120, -1039, 0},
        } },
        .group2 = { {{63, 63, 63, 3}, 5}, {
            {98, -5729, -220, 0}, {-2052, -5354, 87, 0}, {-1823, -5436, -110, 0},
            {-2356, -5219, 309, 0}, {-2425, -5173, -497, 0},
        } },
        .group3 = { {{63, 63, 63, 3}, 8}, {
            {921, 228, -5655, 0}, {-3623, 2073, 3932, 0}, {3575, -3297, -3038, 0},
            {-3594, 2148, 3918, 0}, {-218, 145, 5728, 0}, {26, 0, 5734, 0}, {-518, -536, 5686, 0},
            {-365, -693, 5681, 0},
        } },
        .group4 = { {{63, 63, 63, 3}, 3}, {
            {-199, -760, -5680, 0}, {162, -338, -5722, 0}, {-83, -97, -5733, 0},
        } },
        .prims06 = {
            {{0, 43, 5, 19}, {711, 694, 703}, {0, 0}},
            {{0, 31, 13, 6}, {707, 699, 695}, {0, 0}},
            {{0, 17, 15, 34}, {701, 700, 710}, {0, 0}},
            {{0, 15, 4, 30}, {700, 693, 706}, {0, 0}},
            {{0, 5, 31, 32}, {694, 707, 708}, {0, 0}},
            {{0, 20, 7, 15}, {704, 696, 700}, {0, 0}},
            {{0, 13, 5, 1}, {699, 694, 690}, {0, 0}},
            {{0, 12, 3, 11}, {698, 692, 697}, {0, 0}},
            {{0, 11, 0, 7}, {697, 689, 696}, {0, 0}},
            {{0, 43, 1, 5}, {711, 690, 694}, {0, 0}},
            {{0, 15, 0, 4}, {700, 689, 693}, {0, 0}},
            {{0, 0, 15, 7}, {689, 700, 696}, {0, 0}},
            {{0, 2, 33, 4}, {691, 709, 693}, {0, 0}},
            {{0, 20, 12, 7}, {704, 698, 696}, {0, 0}},
            {{0, 33, 30, 4}, {709, 706, 693}, {0, 0}},
            {{0, 19, 2, 43}, {703, 691, 711}, {0, 0}},
            {{0, 32, 19, 5}, {708, 703, 694}, {0, 0}},
            {{0, 13, 11, 3}, {699, 697, 692}, {0, 0}},
            {{0, 4, 43, 2}, {693, 711, 691}, {0, 0}},
            {{0, 31, 5, 13}, {707, 694, 699}, {0, 0}},
            {{0, 20, 15, 17}, {704, 700, 701}, {0, 0}},
            {{0, 29, 31, 6}, {705, 707, 695}, {0, 0}},
            {{0, 15, 30, 34}, {700, 706, 710}, {0, 0}},
            {{0, 3, 6, 13}, {692, 695, 699}, {0, 0}},
            {{0, 11, 7, 12}, {697, 696, 698}, {0, 0}},
            {{0, 17, 18, 20}, {701, 702, 704}, {0, 0}},
        },
        .prims07 = {
            {{8, 10, 12, 20}, {714, 714, 714, 714}},
            {{10, 8, 9, 16}, {729, 729, 729, 729}},
            {{8, 20, 6, 9}, {736, 736, 736, 736}},
            {{18, 29, 6, 20}, {704, 695, 705, 702}},
            {{9, 6, 3, 16}, {713, 713, 713, 713}},
            {{10, 16, 3, 12}, {735, 735, 737, 737}},
            {{22, 21, 23, 24}, {730, 730, 730, 730}},
            {{28, 27, 25, 26}, {731, 731, 731, 731}},
            {{28, 29, 34, 27}, {739, 739, 739, 739}},
            {{25, 27, 34, 30}, {721, 725, 718, 718}},
            {{26, 25, 30, 31}, {743, 743, 743, 743}},
            {{22, 24, 29, 18}, {716, 720, 716, 716}},
            {{24, 23, 34, 29}, {742, 742, 742, 742}},
            {{23, 21, 17, 34}, {725, 715, 715, 715}},
            {{22, 18, 17, 21}, {738, 738, 738, 738}},
            {{28, 26, 31, 29}, {720, 722, 719, 719}},
            {{35, 37, 38, 36}, {732, 732, 732, 732}},
            {{42, 41, 39, 40}, {733, 733, 733, 733}},
            {{35, 36, 33, 32}, {744, 744, 744, 744}},
            {{37, 31, 30, 38}, {740, 740, 740, 740}},
            {{35, 32, 31, 37}, {726, 722, 723, 726}},
            {{38, 30, 33, 36}, {727, 724, 721, 727}},
            {{39, 32, 33, 40}, {741, 741, 741, 741}},
            {{39, 41, 19, 32}, {723, 717, 717, 717}},
            {{40, 33, 2, 42}, {728, 712, 724, 728}},
            {{41, 42, 2, 19}, {734, 734, 734, 734}},
        },
        .prims16 = {
            {{0, 1, 43, 14}, {0, 0, 0, 0}},
            {{0, 14, 0, 11}, {0, 0, 0, 0}},
            {{0, 14, 13, 1}, {0, 0, 0, 0}},
            {{0, 14, 4, 0}, {0, 0, 0, 0}},
            {{0, 43, 4, 14}, {0, 0, 0, 0}},
            {{0, 11, 13, 14}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {86, -7031, -44}, 0},
    },
    /* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 49, .normal_base = 745, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
            .prim_count = {[6] = 49, [7] = 13, [16] = 15},
            .bbox = {
                {-950, -5647, -2700, 0}, {2753, 3994, 2700, 0}, {-1823, -5647, -1491, 0},
                {1859, -5647, -2707, 0}, {-214, -5647, 3378, 0}, {-1823, 3994, -1491, 0},
            },
        },
        .vertices = {
            {1837, 3995, -2701, 0}, {703, 667, -1406, 0}, {2266, 59, 1121, 0}, {2753, 408, -1, 0},
            {-427, 1251, -675, 0}, {1503, -1207, 1084, 0}, {2266, 59, -1123, 0},
            {502, -1250, -1531, 0}, {1503, -1242, -1083, 0}, {701, 661, 1404, 0},
            {1837, 3995, 2701, 0}, {502, -1250, 1552, 0}, {-951, 210, -949, 0}, {-951, 210, 946, 0},
            {495, -1964, 1084, 0}, {-418, -2534, 625, 0}, {-779, -2098, 943, 0},
            {-779, -2098, -946, 0}, {-418, -2534, -627, 0}, {495, -1959, -1083, 0},
            {-278, 1596, -1, 0}, {-9, -2432, 0, 0}, {2007, -825, 0, 0}, {1443, -5647, -864, 0},
            {581, -5647, -864, 0}, {150, -5647, 0, 0}, {581, -5647, 864, 0}, {1443, -5647, 864, 0},
            {1874, -5647, 0, 0}, {871, 1627, -785, 0}, {1407, 1572, -764, 0}, {1407, 1571, 764, 0},
            {870, 1625, 784, 0}, {501, 1224, -1093, 0}, {500, 1222, 1092, 0}, {1337, 642, -1373, 0},
            {1336, 636, 1371, 0}, {1660, 1206, 1084, 0}, {1660, 1209, -1085, 0},
            {760, -301, 1673, 0}, {761, -298, -1662, 0}, {-762, 1045, -1, 0}, {-427, 1251, 671, 0},
            {-946, -705, 1167, 0}, {-946, -705, -1170, 0}, {2545, -299, -1, 0}, {1187, 1887, -1, 0},
            {2346, 1319, -1, 0}, {427, 1778, -1, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 34}, {
            {-1250, 1766, -5751, 0}, {3570, 861, 4926, 0}, {5608, 2510, 0, 0},
            {-2982, 4494, -2943, 0}, {3542, 862, -4945, 0}, {-210, -1796, -5872, 0},
            {-1256, 1800, 5739, 0}, {-216, -1814, 5866, 0}, {-4656, 2038, -3452, 0},
            {-4659, 2043, 3445, 0}, {-2973, -4442, 3030, 0}, {-4101, -3024, 3434, 0},
            {-4072, -3026, -3466, 0}, {-2977, -4417, -3063, 0}, {-3289, 5189, 2, 0},
            {-915, 5538, -2498, 0}, {1821, 5491, -2070, 0}, {1817, 5489, 2077, 0},
            {-919, 5536, 2502, 0}, {-2027, 3122, -4888, 0}, {-2031, 3123, 4886, 0},
            {1580, 1221, -5811, 0}, {1587, 1267, 5799, 0}, {3562, 3250, 3808, 0},
            {3566, 3252, -3802, 0}, {217, 448, 6124, 0}, {221, 384, -6128, 0}, {-5255, 3183, 1, 0},
            {-2983, 4494, 2942, 0}, {-4395, -195, 4288, 0}, {-4365, -223, -4318, 0},
            {995, 6063, 4, 0}, {4830, 3797, 2, 0}, {-1425, 5976, 4, 0},
        } },
        .group1 = { {{63, 63, 63, 3}, 20}, {
            {1277, 4839, -2800, 0}, {-2541, -1089, -5024, 0}, {3117, -279, 4805, 0},
            {3115, -280, -4806, 0}, {-2541, -1089, 5024, 0}, {1277, 4839, 2800, 0},
            {-2972, -339, 4893, 0}, {-2974, -339, -4891, 0}, {-5727, -292, 0, 0},
            {5731, -184, 1, 0}, {-2535, 3821, 3443, 0}, {2972, 2729, 4075, 0},
            {2972, 2729, -4075, 0}, {-2535, 3821, -3443, 0}, {-5292, 1913, -1105, 0},
            {-5292, 1913, 1105, 0}, {2969, -2182, -4394, 0}, {2969, -2182, 4394, 0},
            {5726, -273, -157, 0}, {5726, -273, 157, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(24, 4120), BAG2_COPY_OUT(25, 4121), BAG2_COPY_OUT(26, 4122),
            BAG2_COPY_OUT(27, 4123), BAG2_COPY_OUT(28, 4124), BAG2_COPY_OUT(23, 4119),
        },
        .prims06 = {
            {{0, 29, 33, 0}, {789, 793, 779}, {0, 0}},
            {{0, 0, 33, 1}, {779, 793, 780}, {0, 0}},
            {{0, 0, 30, 29}, {779, 790, 789}, {0, 0}},
            {{0, 35, 38, 0}, {795, 798, 779}, {0, 0}},
            {{0, 0, 38, 30}, {779, 798, 790}, {0, 0}},
            {{0, 35, 0, 1}, {795, 779, 780}, {0, 0}},
            {{0, 2, 37, 47}, {746, 768, 777}, {0, 0}},
            {{0, 47, 38, 6}, {777, 769, 749}, {0, 0}},
            {{0, 9, 36, 39}, {751, 767, 770}, {0, 0}},
            {{0, 38, 35, 6}, {769, 766, 749}, {0, 0}},
            {{0, 6, 35, 40}, {749, 766, 771}, {0, 0}},
            {{0, 9, 34, 10}, {783, 794, 784}, {0, 0}},
            {{0, 10, 34, 32}, {784, 794, 792}, {0, 0}},
            {{0, 37, 36, 10}, {797, 796, 784}, {0, 0}},
            {{0, 10, 32, 31}, {784, 792, 791}, {0, 0}},
            {{0, 10, 36, 9}, {784, 796, 783}, {0, 0}},
            {{0, 10, 31, 37}, {784, 791, 797}, {0, 0}},
            {{0, 37, 2, 36}, {768, 746, 767}, {0, 0}},
            {{0, 2, 11, 39}, {746, 752, 770}, {0, 0}},
            {{0, 13, 34, 9}, {754, 765, 751}, {0, 0}},
            {{0, 42, 48, 32}, {773, 778, 763}, {0, 0}},
            {{0, 32, 34, 42}, {763, 765, 773}, {0, 0}},
            {{0, 42, 34, 13}, {773, 765, 754}, {0, 0}},
            {{0, 11, 15, 16}, {752, 755, 756}, {0, 0}},
            {{0, 11, 16, 43}, {752, 756, 774}, {0, 0}},
            {{0, 4, 41, 12}, {748, 772, 753}, {0, 0}},
            {{0, 4, 33, 29}, {748, 764, 760}, {0, 0}},
            {{0, 18, 7, 17}, {758, 750, 757}, {0, 0}},
            {{0, 17, 7, 44}, {757, 750, 775}, {0, 0}},
            {{0, 32, 48, 46}, {763, 778, 776}, {0, 0}},
            {{0, 1, 33, 12}, {745, 764, 753}, {0, 0}},
            {{0, 20, 48, 42}, {759, 778, 773}, {0, 0}},
            {{0, 20, 42, 41}, {759, 773, 772}, {0, 0}},
            {{0, 20, 41, 4}, {759, 772, 748}, {0, 0}},
            {{0, 48, 20, 4}, {778, 759, 748}, {0, 0}},
            {{0, 13, 41, 42}, {754, 772, 773}, {0, 0}},
            {{0, 41, 13, 12}, {772, 754, 753}, {0, 0}},
            {{0, 29, 30, 46}, {760, 761, 776}, {0, 0}},
            {{0, 35, 1, 40}, {766, 745, 771}, {0, 0}},
            {{0, 44, 7, 40}, {775, 750, 771}, {0, 0}},
            {{0, 6, 3, 47}, {749, 747, 777}, {0, 0}},
            {{0, 47, 3, 2}, {777, 747, 746}, {0, 0}},
            {{0, 46, 48, 29}, {776, 778, 760}, {0, 0}},
            {{0, 46, 31, 32}, {776, 762, 763}, {0, 0}},
            {{0, 40, 7, 6}, {771, 750, 749}, {0, 0}},
            {{0, 39, 36, 2}, {770, 767, 746}, {0, 0}},
            {{0, 39, 11, 43}, {770, 752, 774}, {0, 0}},
            {{0, 12, 33, 4}, {753, 764, 748}, {0, 0}},
            {{0, 29, 48, 4}, {760, 778, 748}, {0, 0}},
        },
        .prims07 = {
            {{31, 46, 47, 37}, {768, 777, 776, 762}},
            {{23, 28, 22, 8}, {782, 788, 788, 782}},
            {{30, 38, 47, 46}, {776, 777, 769, 761}},
            {{12, 13, 43, 44}, {775, 774, 754, 753}},
            {{26, 14, 5, 27}, {781, 781, 785, 785}},
            {{24, 23, 8, 19}, {786, 782, 782, 786}},
            {{17, 44, 43, 16}, {756, 774, 775, 757}},
            {{27, 5, 22, 28}, {788, 788, 781, 781}},
            {{25, 24, 19, 21}, {787, 786, 786, 787}},
            {{25, 21, 14, 26}, {785, 785, 787, 787}},
            {{18, 17, 16, 15}, {755, 756, 757, 758}},
            {{13, 9, 39, 43}, {774, 770, 751, 754}},
            {{12, 44, 40, 1}, {745, 771, 775, 753}},
        },
        .prims16 = {
            {{0, 5, 2, 45}, {0, 0, 0, 0}},
            {{0, 2, 3, 45}, {0, 0, 0, 0}},
            {{0, 6, 7, 8}, {0, 0, 0, 0}},
            {{0, 8, 22, 45}, {0, 0, 0, 0}},
            {{0, 45, 3, 6}, {0, 0, 0, 0}},
            {{0, 11, 2, 5}, {0, 0, 0, 0}},
            {{0, 14, 15, 11}, {0, 0, 0, 0}},
            {{0, 5, 14, 11}, {0, 0, 0, 0}},
            {{0, 18, 19, 7}, {0, 0, 0, 0}},
            {{0, 19, 8, 7}, {0, 0, 0, 0}},
            {{0, 45, 22, 5}, {0, 0, 0, 0}},
            {{0, 18, 21, 19}, {0, 0, 0, 0}},
            {{0, 15, 21, 18}, {0, 0, 0, 0}},
            {{0, 14, 21, 15}, {0, 0, 0, 0}},
            {{0, 45, 6, 8}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4092, 963, 479}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 31, .normal_base = 799, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[7] = 20, [13] = 4, [16] = 18},
            .bbox = {
                {-1512, -7252, -1772, 0}, {1586, 0, 1772, 0}, {-2039, -7252, 1196, 0},
                {-478, -7252, -2326, 0}, {537, -7252, 2338, 0}, {-2039, 0, 1196, 0},
            },
        },
        .vertices = {
            {-548, -502, 1173, 0}, {568, -502, 1173, 0}, {-1106, -502, 0, 0},
            {-548, -502, -1173, 0}, {568, -502, -1173, 0}, {1127, -502, 0, 0},
            {-727, -3547, 1512, 0}, {740, -3547, 1512, 0}, {-1460, -3547, 0, 0},
            {-727, -3547, -1512, 0}, {740, -3547, -1512, 0}, {1474, -3547, 0, 0},
            {-635, -6275, 1490, 0}, {664, -6275, 1490, 0}, {-1317, -6265, 18, 0},
            {-559, -6265, -1469, 0}, {664, -6275, -1490, 0}, {1380, -6256, -35, 0},
            {-3, -7253, 0, 0}, {-690, -6472, -1746, 0}, {-1513, -6453, 8, 0}, {771, -6463, 1772, 0},
            {-740, -6463, 1772, 0}, {771, -6463, -1772, 0}, {1587, -6406, -29, 0},
            {1586, -6923, -33, 0}, {765, -7017, 1761, 0}, {-740, -7017, 1761, 0},
            {-1510, -6961, 7, 0}, {-691, -6999, -1733, 0}, {765, -7017, -1761, 0},
        },
        .group0 = { {{33, 25, 114, 0}, 9}, {
            {3600, 2332, 4399, 0}, {2452, 2468, -5064, 0}, {5762, 2061, -544, 0},
            {3270, 310, 5192, 0}, {3248, 313, -5206, 0}, {6139, 241, -14, 0}, {2901, 3074, 4459, 0},
            {2845, 3031, -4524, 0}, {5490, 2759, -35, 0},
        } },
        .group1 = { {{33, 25, 114, 0}, 28}, {
            {-2469, 2433, 5073, 0}, {3600, 2332, 4398, 0}, {-5800, 1951, 551, 0},
            {-3632, 2256, -4412, 0}, {2452, 2468, -5064, 0}, {-3273, 302, 5191, 0},
            {3270, 310, 5192, 0}, {-6141, 187, -28, 0}, {-3259, 263, -5202, 0},
            {3248, 313, -5206, 0}, {-3019, 2951, 4464, 0}, {2901, 3074, 4459, 0},
            {-5617, 2490, -57, 0}, {-2977, 2881, -4537, 0}, {2845, 3031, -4524, 0},
            {5490, 2759, -35, 0}, {-3005, 2945, -4477, 0}, {-5567, 2598, -70, 0},
            {2920, 3096, 4431, 0}, {-3048, 2994, 4415, 0}, {2844, 3054, -4509, 0},
            {5466, 2806, -42, 0}, {6143, -69, -41, 0}, {3326, -115, 5165, 0}, {-3361, -98, 5142, 0},
            {-6143, -44, -81, 0}, {-3341, -102, -5155, 0}, {3243, -113, -5217, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4119, 31), BAG2_COPY_IN(4120, 32), BAG2_COPY_IN(4121, 33),
            BAG2_COPY_IN(4122, 34), BAG2_COPY_IN(4123, 35), BAG2_COPY_IN(4124, 36),
        },
        .prims07 = {
            {{15, 16, 10, 9}, {816, 817, 822, 821}},
            {{14, 15, 9, 8}, {815, 816, 821, 820}},
            {{14, 8, 6, 12}, {818, 813, 815, 820}},
            {{13, 12, 6, 7}, {814, 813, 818, 819}},
            {{3, 9, 10, 4}, {812, 817, 816, 811}},
            {{3, 2, 8, 9}, {816, 815, 810, 811}},
            {{0, 6, 8, 2}, {810, 815, 813, 808}},
            {{0, 1, 7, 6}, {813, 814, 809, 808}},
            {{17, 24, 21, 13}, {819, 826, 829, 823}},
            {{13, 21, 22, 12}, {818, 827, 826, 819}},
            {{17, 16, 23, 24}, {829, 828, 822, 823}},
            {{16, 15, 19, 23}, {828, 824, 821, 822}},
            {{14, 20, 19, 15}, {821, 824, 825, 820}},
            {{14, 12, 22, 20}, {825, 827, 818, 820}},
            {{28, 29, 19, 20}, {825, 824, 834, 833}},
            {{29, 30, 23, 19}, {824, 828, 835, 834}},
            {{25, 24, 23, 30}, {835, 828, 829, 830}},
            {{25, 26, 21, 24}, {829, 826, 831, 830}},
            {{26, 27, 22, 21}, {826, 827, 832, 831}},
            {{28, 20, 22, 27}, {832, 827, 825, 833}},
        },
        .prims13 = {
            {{11, 17, 13, 7}, {802, 805, 807, 804}, {{62, 128}, {64, 235}, {107, 232}, {107, 128}}, 0x00, 1, {0, 0}},
            {{17, 11, 10, 16}, {806, 803, 804, 807}, {{151, 232}, {152, 128}, {107, 128}, {107, 232}}, 0x00, 1, {0, 0}},
            {{1, 5, 11, 7}, {802, 804, 801, 799}, {{62, 128}, {107, 128}, {107, 11}, {72, 9}}, 0x00, 1, {0, 0}},
            {{4, 10, 11, 5}, {801, 804, 803, 800}, {{107, 11}, {107, 128}, {153, 128}, {141, 10}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 30, 18, 25}, {0, 0, 0, 0}},
            {{0, 29, 18, 30}, {0, 0, 0, 0}},
            {{0, 28, 18, 29}, {0, 0, 0, 0}},
            {{0, 27, 18, 28}, {0, 0, 0, 0}},
            {{0, 26, 18, 27}, {0, 0, 0, 0}},
            {{0, 31, 4, 5}, {0, 0, 0, 0}},
            {{0, 36, 5, 1}, {0, 0, 0, 0}},
            {{0, 32, 3, 4}, {0, 0, 0, 0}},
            {{0, 33, 2, 3}, {0, 0, 0, 0}},
            {{0, 34, 0, 2}, {0, 0, 0, 0}},
            {{0, 35, 1, 0}, {0, 0, 0, 0}},
            {{0, 25, 18, 26}, {0, 0, 0, 0}},
            {{0, 0, 34, 35}, {0, 0, 0, 0}},
            {{0, 2, 33, 34}, {0, 0, 0, 0}},
            {{0, 3, 32, 33}, {0, 0, 0, 0}},
            {{0, 4, 31, 32}, {0, 0, 0, 0}},
            {{0, 5, 36, 31}, {0, 0, 0, 0}},
            {{0, 1, 35, 36}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1012, -5647, 0}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 44, .normal_base = 836, .group_count_a = 0, .group_count_b = 5, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 26, [7] = 26, [16] = 6},
            .bbox = {
                {-2135, -6877, -2703, 0}, {2623, 378, 1627, 0}, {-3041, -6877, 892, 0},
                {-2028, -6877, -2769, 0}, {1937, -6877, 2270, 0}, {-3041, 378, 892, 0},
            },
        },
        .vertices = {
            {486, -200, -1234, 0}, {-759, -200, 1074, 0}, {1182, -2911, 1510, 0},
            {-1444, -1627, -1537, 0}, {920, -200, -44, 0}, {-664, -918, 1551, 0},
            {-813, -2484, -1054, 0}, {-6, -792, -1725, 0}, {-1378, -4318, -2379, 0},
            {-1715, -4305, -1993, 0}, {-1790, -4334, -2704, 0}, {-990, -200, -1234, 0},
            {-739, -1829, -2292, 0}, {-990, -200, -44, 0}, {16, 379, -44, 0},
            {1012, -1506, -1407, 0}, {-2135, -4331, -2383, 0}, {1116, -2838, -1542, 0},
            {256, -2967, -1523, 0}, {403, -2585, 1628, 0}, {-197, -2613, -1945, 0},
            {1851, -6507, -1673, 0}, {1337, -6291, -1638, 0}, {1970, -6541, -1165, 0},
            {1404, -6345, -1153, 0}, {2624, -6877, -209, 0}, {1967, -6679, -204, 0},
            {2498, -6868, -728, 0}, {1969, -6668, -720, 0}, {399, -2941, -738, 0},
            {1460, -3180, 17, 0}, {465, -2919, 86, 0}, {465, -2919, 836, 0}, {1322, -3117, 828, 0},
            {1318, -3113, -723, 0}, {1739, -6559, 776, 0}, {2185, -6778, 797, 0},
            {1759, -6557, 308, 0}, {2309, -6788, 283, 0}, {1283, -5975, 1179, 0},
            {1928, -6258, 1149, 0}, {1273, -5906, 1616, 0}, {1809, -6186, 1544, 0},
            {486, -200, 1074, 0},
        },
        .group0 = { {{63, 63, 63, 3}, 23}, {
            {2848, 2832, -4093, 0}, {-3668, 2093, 3880, 0}, {4545, 1484, 3166, 0},
            {-5653, 880, -385, 0}, {5547, 1429, 269, 0}, {-4758, -1040, 3027, 0},
            {-3669, -3973, 1907, 0}, {1589, 1945, -5155, 0}, {-2862, 3084, -3896, 0},
            {-349, 2114, -5319, 0}, {-5393, -997, 1675, 0}, {4568, 1179, -3260, 0},
            {3347, -1204, -4498, 0}, {-1057, -5134, -2326, 0}, {-944, -289, 5649, 0},
            {1358, -2083, -5167, 0}, {-2265, -5268, 50, 0}, {5651, 951, -220, 0},
            {-4412, -3511, 1043, 0}, {-4908, -2931, 454, 0}, {5544, 1123, 939, 0},
            {5596, 598, -1101, 0}, {2208, 2009, 4896, 0},
        } },
        .group1 = { {{63, 63, 63, 3}, 17}, {
            {5556, 1069, 937, 0}, {-3814, -340, 4269, 0}, {2960, -589, -4876, 0},
            {5513, 1163, -1066, 0}, {-5397, -1740, 855, 0}, {-5543, -1460, 154, 0},
            {5372, 1721, -1034, 0}, {-5296, -2182, 266, 0}, {-5358, -1965, 562, 0},
            {5542, 1473, -47, 0}, {-5356, -2048, 85, 0}, {-5481, -1687, 29, 0},
            {5544, 1123, 939, 0}, {5449, 1444, -1051, 0}, {-5406, -1910, -96, 0},
            {5486, 1326, 1013, 0}, {5527, 1120, 1039, 0},
        } },
        .group2 = { {{63, 63, 63, 3}, 5}, {
            {98, -5729, 220, 0}, {-2052, -5354, -87, 0}, {-1823, -5436, 110, 0},
            {-2356, -5219, -309, 0}, {-2425, -5173, 497, 0},
        } },
        .group3 = { {{63, 63, 63, 3}, 8}, {
            {921, 228, 5655, 0}, {-3623, 2073, -3932, 0}, {3575, -3297, 3038, 0},
            {-3594, 2148, -3918, 0}, {-218, 145, -5728, 0}, {26, 0, -5734, 0},
            {-518, -536, -5686, 0}, {-365, -693, -5681, 0},
        } },
        .group4 = { {{63, 63, 63, 3}, 3}, {
            {-199, -760, 5680, 0}, {162, -338, 5722, 0}, {-83, -97, 5733, 0},
        } },
        .prims06 = {
            {{0, 19, 5, 43}, {850, 841, 858}, {0, 0}},
            {{0, 6, 13, 31}, {842, 846, 854}, {0, 0}},
            {{0, 34, 15, 17}, {857, 847, 848}, {0, 0}},
            {{0, 30, 4, 15}, {853, 840, 847}, {0, 0}},
            {{0, 32, 31, 5}, {855, 854, 841}, {0, 0}},
            {{0, 15, 7, 20}, {847, 843, 851}, {0, 0}},
            {{0, 1, 5, 13}, {837, 841, 846}, {0, 0}},
            {{0, 11, 3, 12}, {844, 839, 845}, {0, 0}},
            {{0, 7, 0, 11}, {843, 836, 844}, {0, 0}},
            {{0, 5, 1, 43}, {841, 837, 858}, {0, 0}},
            {{0, 4, 0, 15}, {840, 836, 847}, {0, 0}},
            {{0, 7, 15, 0}, {843, 847, 836}, {0, 0}},
            {{0, 4, 33, 2}, {840, 856, 838}, {0, 0}},
            {{0, 7, 12, 20}, {843, 845, 851}, {0, 0}},
            {{0, 4, 30, 33}, {840, 853, 856}, {0, 0}},
            {{0, 43, 2, 19}, {858, 838, 850}, {0, 0}},
            {{0, 5, 19, 32}, {841, 850, 855}, {0, 0}},
            {{0, 3, 11, 13}, {839, 844, 846}, {0, 0}},
            {{0, 2, 43, 4}, {838, 858, 840}, {0, 0}},
            {{0, 13, 5, 31}, {846, 841, 854}, {0, 0}},
            {{0, 17, 15, 20}, {848, 847, 851}, {0, 0}},
            {{0, 6, 31, 29}, {842, 854, 852}, {0, 0}},
            {{0, 34, 30, 15}, {857, 853, 847}, {0, 0}},
            {{0, 13, 6, 3}, {846, 842, 839}, {0, 0}},
            {{0, 12, 7, 11}, {845, 843, 844}, {0, 0}},
            {{0, 20, 18, 17}, {851, 849, 848}, {0, 0}},
        },
        .prims07 = {
            {{8, 20, 12, 10}, {861, 861, 861, 861}},
            {{10, 16, 9, 8}, {876, 876, 876, 876}},
            {{8, 9, 6, 20}, {883, 883, 883, 883}},
            {{18, 20, 6, 29}, {852, 842, 851, 849}},
            {{9, 16, 3, 6}, {860, 860, 860, 860}},
            {{10, 12, 3, 16}, {884, 882, 882, 884}},
            {{22, 24, 23, 21}, {877, 877, 877, 877}},
            {{28, 26, 25, 27}, {878, 878, 878, 878}},
            {{28, 27, 34, 29}, {886, 886, 886, 886}},
            {{25, 30, 34, 27}, {865, 872, 868, 865}},
            {{26, 31, 30, 25}, {890, 890, 890, 890}},
            {{22, 18, 29, 24}, {863, 867, 863, 863}},
            {{24, 29, 34, 23}, {889, 889, 889, 889}},
            {{23, 34, 17, 21}, {862, 862, 872, 862}},
            {{22, 21, 17, 18}, {885, 885, 885, 885}},
            {{28, 29, 31, 26}, {866, 869, 867, 866}},
            {{35, 36, 38, 37}, {879, 879, 879, 879}},
            {{42, 40, 39, 41}, {880, 880, 880, 880}},
            {{35, 32, 33, 36}, {891, 891, 891, 891}},
            {{37, 38, 30, 31}, {887, 887, 887, 887}},
            {{35, 37, 31, 32}, {870, 869, 873, 873}},
            {{38, 36, 33, 30}, {868, 871, 874, 874}},
            {{39, 40, 33, 32}, {888, 888, 888, 888}},
            {{39, 32, 19, 41}, {864, 864, 870, 864}},
            {{40, 42, 2, 33}, {871, 859, 875, 875}},
            {{41, 19, 2, 42}, {881, 881, 881, 881}},
        },
        .prims16 = {
            {{0, 14, 43, 1}, {0, 0, 0, 0}},
            {{0, 11, 0, 14}, {0, 0, 0, 0}},
            {{0, 1, 13, 14}, {0, 0, 0, 0}},
            {{0, 0, 4, 14}, {0, 0, 0, 0}},
            {{0, 14, 4, 43}, {0, 0, 0, 0}},
            {{0, 14, 13, 11}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {86, -7031, 44}, 0},
    },
    /* node 19: type 1, parent -1, next sibling -1, first child 20, next root 23 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 41, .normal_base = 892, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 26, [7] = 23, [16] = 6},
            .bbox = {
                {-2717, -5510, -1818, 0}, {1200, 334, 2551, 0}, {-3199, -5510, -1128, 0},
                {753, -5510, -2016, 0}, {-2361, -5510, 2604, 0}, {-3199, 334, -1128, 0},
            },
        },
        .vertices = {
            {453, -283, 1246, 0}, {-787, -176, -1135, 0}, {888, -3402, -1418, 0},
            {1201, -3429, 55, 0}, {-1891, -2165, 2298, 0}, {888, -3402, 1528, 0},
            {-128, -2962, 1900, 0}, {885, -320, 55, 0}, {-128, -2962, -1819, 0},
            {-755, -900, -1549, 0}, {-1899, -2156, 1321, 0}, {-128, -2962, 41, 0},
            {-99, -965, 1675, 0}, {-225, -5287, 1404, 0}, {-465, -4258, 1745, 0},
            {-69, -5510, 55, 0}, {-212, -5265, -1294, 0}, {-1730, -5140, 1307, 0},
            {-1352, -4370, 1624, 0}, {-1729, -5347, 55, 0}, {-1717, -5119, -1197, 0},
            {-2534, -4093, 1154, 0}, {-2000, -3793, 1432, 0}, {-2718, -4163, 55, 0},
            {-2534, -4093, -1044, 0}, {778, -1622, -1259, 0}, {778, -1622, 1313, 0},
            {-1352, -4370, -1538, 0}, {-465, -4258, -1661, 0}, {-2000, -3793, -1343, 0},
            {-1808, -4485, 2480, 0}, {-1789, -4439, 1955, 0}, {-2360, -4202, 2067, 0},
            {-2373, -4248, 2551, 0}, {-1018, -156, 1246, 0}, {-1018, -156, 55, 0},
            {453, -283, -1135, 0}, {-464, -2757, 2000, 0}, {-939, -2786, 2131, 0},
            {-922, -2682, 1204, 0}, {34, 334, 55, 0},
        },
        .group0 = { {{63, 63, 63, 3}, 40}, {
            {2830, 3458, 3594, 0}, {-3935, 3297, -2556, 0}, {4248, -921, -3740, 0},
            {5639, -1025, 169, 0}, {-2367, 2166, 4753, 0}, {4240, -878, 3760, 0},
            {-942, -1150, 5538, 0}, {5228, 2356, 10, 0}, {-1903, 98, -5408, 0},
            {-3519, 492, -4501, 0}, {-4905, -1207, -2715, 0}, {-5050, -2617, -730, 0},
            {1457, 1463, 5350, 0}, {2527, -3807, 3465, 0}, {-2315, 1772, 4938, 0},
            {2549, -5137, -33, 0}, {1722, -3749, -3983, 0}, {-2383, -3659, 3717, 0},
            {237, 3439, 4583, 0}, {-2754, -5030, -41, 0}, {-2375, -3710, -3671, 0},
            {-4790, -67, 3153, 0}, {-1521, 5136, 2047, 0}, {-5222, 2369, -18, 0},
            {-4809, -126, -3121, 0}, {4149, 974, -3837, 0}, {4729, 876, 3123, 0},
            {192, 3374, -4633, 0}, {-3784, 1837, -3897, 0}, {-1576, 5124, -2035, 0},
            {2354, -4352, 2899, 0}, {656, -4803, -3064, 0}, {-4368, -2552, -2700, 0},
            {-4227, -2187, 3199, 0}, {-1730, 4503, 3101, 0}, {-5449, 502, -1713, 0},
            {2553, 3489, -3767, 0}, {-923, -5389, 1730, 0}, {2801, -1896, 4631, 0},
            {-164, -5474, -1700, 0},
        } },
        .prims06 = {
            {{0, 25, 9, 8}, {917, 901, 900}, {0, 0}},
            {{0, 22, 21, 23}, {914, 913, 915}, {0, 0}},
            {{0, 23, 29, 22}, {915, 921, 914}, {0, 0}},
            {{0, 23, 24, 29}, {915, 916, 921}, {0, 0}},
            {{0, 39, 38, 37}, {931, 930, 929}, {0, 0}},
            {{0, 10, 39, 11}, {902, 931, 903}, {0, 0}},
            {{0, 35, 9, 1}, {927, 901, 893}, {0, 0}},
            {{0, 28, 8, 11}, {920, 900, 903}, {0, 0}},
            {{0, 38, 4, 12}, {930, 896, 904}, {0, 0}},
            {{0, 34, 0, 12}, {926, 892, 904}, {0, 0}},
            {{0, 36, 1, 9}, {928, 893, 901}, {0, 0}},
            {{0, 26, 0, 7}, {918, 892, 899}, {0, 0}},
            {{0, 0, 26, 12}, {892, 918, 904}, {0, 0}},
            {{0, 9, 25, 36}, {901, 917, 928}, {0, 0}},
            {{0, 3, 7, 25}, {895, 899, 917}, {0, 0}},
            {{0, 8, 2, 25}, {900, 894, 917}, {0, 0}},
            {{0, 11, 8, 9}, {903, 900, 901}, {0, 0}},
            {{0, 4, 34, 12}, {896, 926, 904}, {0, 0}},
            {{0, 7, 36, 25}, {899, 928, 917}, {0, 0}},
            {{0, 3, 5, 26}, {895, 897, 918}, {0, 0}},
            {{0, 11, 9, 35}, {903, 901, 927}, {0, 0}},
            {{0, 26, 7, 3}, {918, 899, 895}, {0, 0}},
            {{0, 25, 2, 3}, {917, 894, 895}, {0, 0}},
            {{0, 37, 6, 11}, {929, 898, 903}, {0, 0}},
            {{0, 11, 39, 37}, {903, 931, 929}, {0, 0}},
            {{0, 11, 35, 10}, {903, 927, 902}, {0, 0}},
        },
        .prims07 = {
            {{30, 38, 39, 31}, {923, 931, 930, 922}},
            {{14, 6, 5, 13}, {905, 897, 898, 906}},
            {{13, 5, 3, 15}, {907, 895, 897, 905}},
            {{16, 15, 3, 2}, {894, 895, 907, 908}},
            {{33, 30, 31, 32}, {924, 923, 922, 925}},
            {{31, 39, 10, 32}, {924, 902, 931, 923}},
            {{26, 5, 6, 12}, {904, 898, 897, 918}},
            {{28, 16, 2, 8}, {900, 894, 908, 920}},
            {{37, 38, 12, 6}, {898, 904, 930, 929}},
            {{29, 27, 18, 22}, {914, 910, 919, 921}},
            {{30, 33, 4, 38}, {930, 896, 925, 922}},
            {{10, 35, 34, 4}, {896, 926, 927, 902}},
            {{29, 24, 20, 27}, {919, 912, 916, 921}},
            {{24, 23, 19, 20}, {912, 911, 915, 916}},
            {{21, 17, 19, 23}, {915, 911, 909, 913}},
            {{11, 6, 14, 28}, {920, 906, 898, 903}},
            {{22, 18, 17, 21}, {913, 909, 910, 914}},
            {{18, 27, 28, 14}, {906, 920, 919, 910}},
            {{32, 10, 4, 33}, {925, 896, 902, 924}},
            {{27, 20, 16, 28}, {920, 908, 912, 919}},
            {{20, 19, 15, 16}, {908, 907, 911, 912}},
            {{17, 13, 15, 19}, {911, 907, 905, 909}},
            {{18, 14, 13, 17}, {909, 905, 906, 910}},
        },
        .prims16 = {
            {{0, 40, 7, 0}, {0, 0, 0, 0}},
            {{0, 40, 35, 1}, {0, 0, 0, 0}},
            {{0, 36, 7, 40}, {0, 0, 0, 0}},
            {{0, 34, 35, 40}, {0, 0, 0, 0}},
            {{0, 40, 0, 34}, {0, 0, 0, 0}},
            {{0, 1, 36, 40}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 56}, 0, {4096, 4096, 4096}, 0, {5190, 18002, -526}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 41, .normal_base = 932, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 26, [7] = 23, [16] = 6},
            .bbox = {
                {-2717, -5510, -2551, 0}, {1200, 334, 1818, 0}, {-3199, -5510, 1128, 0},
                {-2361, -5510, -2604, 0}, {753, -5510, 2016, 0}, {-3199, 334, 1128, 0},
            },
        },
        .vertices = {
            {453, -283, -1246, 0}, {-787, -176, 1135, 0}, {888, -3402, 1418, 0},
            {1201, -3429, -55, 0}, {-1891, -2165, -2298, 0}, {888, -3402, -1528, 0},
            {-128, -2962, -1900, 0}, {885, -320, -55, 0}, {-128, -2962, 1819, 0},
            {-755, -900, 1549, 0}, {-1899, -2156, -1321, 0}, {-128, -2962, -41, 0},
            {-99, -965, -1675, 0}, {-225, -5287, -1404, 0}, {-465, -4258, -1745, 0},
            {-69, -5510, -55, 0}, {-212, -5265, 1294, 0}, {-1730, -5140, -1307, 0},
            {-1352, -4370, -1624, 0}, {-1729, -5347, -55, 0}, {-1717, -5119, 1197, 0},
            {-2534, -4093, -1154, 0}, {-2000, -3793, -1432, 0}, {-2718, -4163, -55, 0},
            {-2534, -4093, 1044, 0}, {778, -1622, 1259, 0}, {778, -1622, -1313, 0},
            {-1352, -4370, 1538, 0}, {-465, -4258, 1661, 0}, {-2000, -3793, 1343, 0},
            {-1808, -4485, -2480, 0}, {-1789, -4439, -1955, 0}, {-2360, -4202, -2067, 0},
            {-2373, -4248, -2551, 0}, {-1018, -156, -1246, 0}, {-1018, -156, -55, 0},
            {453, -283, 1135, 0}, {-464, -2757, -2000, 0}, {-939, -2786, -2131, 0},
            {-922, -2682, -1204, 0}, {34, 334, -55, 0},
        },
        .group0 = { {{63, 63, 63, 3}, 40}, {
            {2830, 3458, -3594, 0}, {-3935, 3297, 2556, 0}, {4248, -921, 3740, 0},
            {5639, -1025, -169, 0}, {-2367, 2166, -4753, 0}, {4240, -878, -3760, 0},
            {-942, -1150, -5538, 0}, {5228, 2356, -10, 0}, {-1903, 98, 5408, 0},
            {-3519, 492, 4501, 0}, {-4905, -1207, 2715, 0}, {-5050, -2617, 730, 0},
            {1457, 1463, -5350, 0}, {2527, -3807, -3465, 0}, {-2315, 1772, -4938, 0},
            {2549, -5136, 33, 0}, {1722, -3749, 3983, 0}, {-2383, -3659, -3717, 0},
            {237, 3439, -4583, 0}, {-2754, -5030, 41, 0}, {-2375, -3710, 3671, 0},
            {-4790, -67, -3153, 0}, {-1521, 5136, -2047, 0}, {-5222, 2369, 18, 0},
            {-4809, -126, 3121, 0}, {4149, 974, 3837, 0}, {4729, 876, -3123, 0},
            {192, 3374, 4633, 0}, {-3784, 1837, 3897, 0}, {-1576, 5124, 2035, 0},
            {2354, -4352, -2899, 0}, {656, -4803, 3064, 0}, {-4368, -2552, 2700, 0},
            {-4227, -2187, -3199, 0}, {-1730, 4503, -3101, 0}, {-5449, 502, 1713, 0},
            {2553, 3489, 3767, 0}, {-923, -5389, -1730, 0}, {2801, -1896, -4631, 0},
            {-164, -5474, 1700, 0},
        } },
        .prims06 = {
            {{0, 8, 9, 25}, {940, 941, 957}, {0, 0}},
            {{0, 23, 21, 22}, {955, 953, 954}, {0, 0}},
            {{0, 22, 29, 23}, {954, 961, 955}, {0, 0}},
            {{0, 29, 24, 23}, {961, 956, 955}, {0, 0}},
            {{0, 37, 38, 39}, {969, 970, 971}, {0, 0}},
            {{0, 11, 39, 10}, {943, 971, 942}, {0, 0}},
            {{0, 1, 9, 35}, {933, 941, 967}, {0, 0}},
            {{0, 11, 8, 28}, {943, 940, 960}, {0, 0}},
            {{0, 12, 4, 38}, {944, 936, 970}, {0, 0}},
            {{0, 12, 0, 34}, {944, 932, 966}, {0, 0}},
            {{0, 9, 1, 36}, {941, 933, 968}, {0, 0}},
            {{0, 7, 0, 26}, {939, 932, 958}, {0, 0}},
            {{0, 12, 26, 0}, {944, 958, 932}, {0, 0}},
            {{0, 36, 25, 9}, {968, 957, 941}, {0, 0}},
            {{0, 25, 7, 3}, {957, 939, 935}, {0, 0}},
            {{0, 25, 2, 8}, {957, 934, 940}, {0, 0}},
            {{0, 9, 8, 11}, {941, 940, 943}, {0, 0}},
            {{0, 12, 34, 4}, {944, 966, 936}, {0, 0}},
            {{0, 25, 36, 7}, {957, 968, 939}, {0, 0}},
            {{0, 26, 5, 3}, {958, 937, 935}, {0, 0}},
            {{0, 35, 9, 11}, {967, 941, 943}, {0, 0}},
            {{0, 3, 7, 26}, {935, 939, 958}, {0, 0}},
            {{0, 3, 2, 25}, {935, 934, 957}, {0, 0}},
            {{0, 11, 6, 37}, {943, 938, 969}, {0, 0}},
            {{0, 37, 39, 11}, {969, 971, 943}, {0, 0}},
            {{0, 10, 35, 11}, {942, 967, 943}, {0, 0}},
        },
        .prims07 = {
            {{30, 31, 39, 38}, {970, 971, 963, 962}},
            {{14, 13, 5, 6}, {938, 937, 945, 946}},
            {{13, 15, 3, 5}, {937, 935, 947, 945}},
            {{16, 2, 3, 15}, {947, 935, 934, 948}},
            {{33, 32, 31, 30}, {962, 963, 964, 965}},
            {{31, 32, 10, 39}, {971, 942, 964, 963}},
            {{26, 12, 6, 5}, {937, 938, 944, 958}},
            {{28, 8, 2, 16}, {948, 934, 940, 960}},
            {{37, 6, 12, 38}, {970, 944, 938, 969}},
            {{29, 22, 18, 27}, {959, 950, 954, 961}},
            {{30, 38, 4, 33}, {965, 936, 970, 962}},
            {{10, 4, 34, 35}, {967, 966, 936, 942}},
            {{29, 27, 20, 24}, {956, 952, 959, 961}},
            {{24, 20, 19, 23}, {955, 951, 952, 956}},
            {{21, 23, 19, 17}, {949, 951, 955, 953}},
            {{6, 11, 28, 14}, {946, 960, 943, 938}},
            {{22, 21, 17, 18}, {950, 949, 953, 954}},
            {{18, 14, 28, 27}, {959, 960, 946, 950}},
            {{32, 33, 4, 10}, {942, 936, 965, 964}},
            {{27, 28, 16, 20}, {952, 948, 960, 959}},
            {{20, 16, 15, 19}, {951, 947, 948, 952}},
            {{17, 19, 15, 13}, {945, 947, 951, 949}},
            {{18, 17, 13, 14}, {946, 945, 949, 950}},
        },
        .prims16 = {
            {{0, 0, 7, 40}, {0, 0, 0, 0}},
            {{0, 1, 35, 40}, {0, 0, 0, 0}},
            {{0, 40, 7, 36}, {0, 0, 0, 0}},
            {{0, 40, 35, 34}, {0, 0, 0, 0}},
            {{0, 34, 0, 40}, {0, 0, 0, 0}},
            {{0, 40, 36, 1}, {0, 0, 0, 0}},
        },
        .transform = {{0, 2048, -112}, 0, {4096, 4096, 4096}, 0, {-10341, 892, 0}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 55, .normal_base = 972, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 34, [7] = 33, [16] = 6},
            .bbox = {
                {-3873, -7342, -2205, 0}, {770, 341, 3463, 0}, {-4265, -7342, -1811, 0},
                {-48, -7342, -2978, 0}, {-2764, -7342, 3609, 0}, {-4265, 341, -1811, 0},
            },
        },
        .vertices = {
            {446, -406, 1198, 0}, {-847, 141, -1092, 0}, {-138, -3103, -1524, 0},
            {-2280, -913, 1687, 0}, {770, -543, -19, 0}, {-1066, -546, -1512, 0},
            {-1949, -1973, 1049, 0}, {-262, -896, 1661, 0}, {-2391, -2844, 3341, 0},
            {-2818, -2707, 2979, 0}, {-2523, -2278, 3463, 0}, {-911, 168, 1299, 0},
            {-1481, -1341, 2393, 0}, {-985, 199, 111, 0}, {297, -343, -1177, 0}, {165, 342, 43, 0},
            {184, -1713, -1330, 0}, {345, -1781, 1236, 0}, {-2872, -2120, 3221, 0},
            {-1698, -3768, -986, 0}, {-1614, -3862, -168, 0}, {-2591, -4276, -1075, 0},
            {-2560, -4418, -304, 0}, {-3873, -4616, -1132, 0}, {-3670, -5315, -1157, 0},
            {-3874, -4763, -465, 0}, {-3653, -5481, -581, 0}, {-1223, -3679, -1806, 0},
            {-1282, -4007, -1260, 0}, {-1618, -2994, -1830, 0}, {-1736, -3255, -1201, 0},
            {-2816, -3041, -2131, 0}, {-3026, -3279, -1645, 0}, {21, -3090, 1526, 0},
            {-918, -2810, 1798, 0}, {-980, -2392, -1663, 0}, {-1095, -2361, 2019, 0},
            {-2842, -3472, -2205, 0}, {-3021, -3733, -1766, 0}, {-713, -6299, 3042, 0},
            {-1307, -5930, 3164, 0}, {-729, -6568, 2610, 0}, {-1379, -6189, 2709, 0},
            {-596, -7343, 98, 0}, {-1362, -7007, 136, 0}, {-670, -7290, 736, 0},
            {-1313, -6998, 760, 0}, {-959, -2764, 812, 0}, {-1514, -4670, -984, 0},
            {-1396, -4810, -317, 0}, {89, -3588, -79, 0}, {-1008, -2743, 20, 0},
            {-1066, -2719, -907, 0}, {-87, -3513, -854, 0}, {15, -3552, 794, 0},
        },
        .group0 = { {{63, 63, 63, 3}, 54}, {
            {3979, 2322, 3415, 0}, {-2875, 4415, -2264, 0}, {3352, -1455, -4419, 0},
            {-4335, 3699, 635, 0}, {5691, 618, -334, 0}, {-4176, 1285, -3714, 0},
            {-4479, -2863, -2151, 0}, {2592, 870, 5041, 0}, {161, -4416, 3654, 0},
            {-4486, -3567, -183, 0}, {-88, 1362, 5570, 0}, {-84, 4687, 3303, 0},
            {1596, 2434, 4941, 0}, {-4433, 3375, -1357, 0}, {3265, 2632, -3911, 0},
            {4279, -364, -3800, 0}, {4657, -690, 3273, 0}, {-4905, 1380, 2631, 0},
            {-2822, 3170, -3856, 0}, {-2962, 2084, 4446, 0}, {-1009, 3257, -4610, 0},
            {-1493, 1975, 5172, 0}, {-4186, 2489, -3027, 0}, {-1180, -2518, -5015, 0},
            {-4180, 1557, 3603, 0}, {-1871, -3754, 3911, 0}, {1629, -2457, -4918, 0},
            {-63, -5306, 2174, 0}, {-990, 4613, -3259, 0}, {-2605, 2280, 4571, 0},
            {-2805, 3873, -3165, 0}, {-4306, 2373, 2951, 0}, {4526, 124, 3519, 0},
            {-1209, -665, 5566, 0}, {-2120, 1742, -5035, 0}, {2154, -3112, 4308, 0},
            {-1899, -1798, -5103, 0}, {-4412, -3655, 235, 0}, {2965, -1930, 4513, 0},
            {-3250, -963, 4625, 0}, {972, -5569, -964, 0}, {-4859, -2942, -786, 0},
            {1871, -4307, -3291, 0}, {-4415, -2537, -2637, 0}, {1991, -3741, 3863, 0},
            {-4041, -2471, 3232, 0}, {-5184, -2364, 644, 0}, {1699, -2345, -4949, 0},
            {1389, -3726, 4132, 0}, {5381, -1937, -414, 0}, {-5707, -380, -412, 0},
            {-5534, 1476, 284, 0}, {4426, -3179, -1787, 0}, {5366, -1821, 881, 0},
        } },
        .prims06 = {
            {{0, 16, 5, 35}, {987, 977, 1006}, {0, 0}},
            {{0, 51, 13, 6}, {1022, 985, 978}, {0, 0}},
            {{0, 33, 17, 54}, {1004, 988, 1025}, {0, 0}},
            {{0, 17, 4, 50}, {988, 976, 1021}, {0, 0}},
            {{0, 36, 7, 17}, {1007, 979, 988}, {0, 0}},
            {{0, 13, 5, 1}, {985, 977, 973}, {0, 0}},
            {{0, 16, 2, 53}, {987, 974, 1024}, {0, 0}},
            {{0, 12, 3, 11}, {984, 975, 983}, {0, 0}},
            {{0, 11, 0, 7}, {983, 972, 979}, {0, 0}},
            {{0, 14, 1, 5}, {986, 973, 977}, {0, 0}},
            {{0, 17, 0, 4}, {988, 972, 976}, {0, 0}},
            {{0, 0, 17, 7}, {972, 988, 979}, {0, 0}},
            {{0, 5, 16, 14}, {977, 987, 986}, {0, 0}},
            {{0, 36, 12, 7}, {1007, 984, 979}, {0, 0}},
            {{0, 50, 4, 16}, {1021, 976, 987}, {0, 0}},
            {{0, 35, 2, 16}, {1006, 974, 987}, {0, 0}},
            {{0, 52, 35, 5}, {1023, 1006, 977}, {0, 0}},
            {{0, 13, 11, 3}, {985, 983, 975}, {0, 0}},
            {{0, 4, 14, 16}, {976, 986, 987}, {0, 0}},
            {{0, 51, 5, 13}, {1022, 977, 985}, {0, 0}},
            {{0, 26, 25, 22}, {997, 996, 993}, {0, 0}},
            {{0, 21, 23, 24}, {992, 994, 995}, {0, 0}},
            {{0, 22, 49, 26}, {993, 1020, 997}, {0, 0}},
            {{0, 17, 50, 54}, {988, 1021, 1025}, {0, 0}},
            {{0, 3, 6, 13}, {975, 978, 985}, {0, 0}},
            {{0, 11, 7, 12}, {983, 979, 984}, {0, 0}},
            {{0, 21, 48, 19}, {992, 1019, 990}, {0, 0}},
            {{0, 49, 22, 20}, {1020, 993, 991}, {0, 0}},
            {{0, 24, 48, 21}, {995, 1019, 992}, {0, 0}},
            {{0, 47, 51, 6}, {1018, 1022, 978}, {0, 0}},
            {{0, 17, 33, 34}, {988, 1004, 1005}, {0, 0}},
            {{0, 34, 36, 17}, {1005, 1007, 988}, {0, 0}},
            {{0, 53, 50, 16}, {1024, 1021, 987}, {0, 0}},
            {{0, 5, 51, 52}, {977, 1022, 1023}, {0, 0}},
        },
        .prims07 = {
            {{10, 12, 36, 8}, {980, 1007, 984, 982}},
            {{10, 8, 9, 18}, {989, 981, 980, 982}},
            {{8, 36, 6, 9}, {981, 978, 1007, 980}},
            {{29, 27, 2, 35}, {1006, 974, 998, 1000}},
            {{34, 47, 6, 36}, {1007, 978, 1018, 1005}},
            {{18, 9, 6, 3}, {975, 978, 981, 989}},
            {{10, 18, 3, 12}, {984, 975, 989, 982}},
            {{32, 30, 28, 38}, {1009, 999, 1001, 1003}},
            {{37, 31, 32, 38}, {1009, 1003, 1002, 1008}},
            {{39, 41, 42, 40}, {1011, 1013, 1012, 1010}},
            {{46, 45, 43, 44}, {1015, 1014, 1016, 1017}},
            {{24, 23, 25, 26}, {997, 996, 994, 995}},
            {{24, 26, 49, 48}, {1019, 1020, 997, 995}},
            {{40, 42, 47, 34}, {1005, 1018, 1013, 1011}},
            {{41, 54, 47, 42}, {1013, 1018, 1025, 1012}},
            {{39, 33, 54, 41}, {1012, 1025, 1004, 1010}},
            {{40, 34, 33, 39}, {1010, 1004, 1005, 1011}},
            {{31, 37, 27, 29}, {1000, 998, 1008, 1002}},
            {{31, 29, 30, 32}, {1003, 1001, 1000, 1002}},
            {{30, 52, 53, 28}, {999, 1024, 1023, 1001}},
            {{37, 38, 28, 27}, {998, 999, 1009, 1008}},
            {{46, 44, 51, 47}, {1018, 1022, 1015, 1017}},
            {{43, 50, 51, 44}, {1015, 1022, 1021, 1014}},
            {{45, 54, 50, 43}, {1014, 1021, 1025, 1016}},
            {{45, 46, 47, 54}, {1025, 1018, 1017, 1016}},
            {{29, 35, 52, 30}, {1001, 1023, 1006, 1000}},
            {{48, 49, 50, 53}, {1024, 1021, 1020, 1019}},
            {{19, 52, 51, 20}, {991, 1022, 1023, 990}},
            {{20, 51, 50, 49}, {1020, 1021, 1022, 991}},
            {{19, 48, 53, 52}, {1023, 1024, 1019, 990}},
            {{21, 19, 20, 22}, {993, 991, 990, 992}},
            {{27, 28, 53, 2}, {974, 1024, 999, 998}},
            {{23, 21, 22, 25}, {996, 993, 992, 994}},
        },
        .prims16 = {
            {{0, 1, 14, 15}, {0, 0, 0, 0}},
            {{0, 15, 0, 11}, {0, 0, 0, 0}},
            {{0, 15, 13, 1}, {0, 0, 0, 0}},
            {{0, 15, 4, 0}, {0, 0, 0, 0}},
            {{0, 14, 4, 15}, {0, 0, 0, 0}},
            {{0, 11, 13, 15}, {0, 0, 0, 0}},
        },
        .transform = {{-17, 2007, -317}, 0, {4096, 4096, 4096}, 0, {-10341, 892, 0}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 55, .normal_base = 1026, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 34, [7] = 33, [16] = 6},
            .bbox = {
                {-3873, -7342, -3463, 0}, {770, 341, 2205, 0}, {-4265, -7342, 1811, 0},
                {-2764, -7342, -3609, 0}, {-48, -7342, 2978, 0}, {-4265, 341, 1811, 0},
            },
        },
        .vertices = {
            {446, -406, -1198, 0}, {-847, 141, 1092, 0}, {-138, -3103, 1524, 0},
            {-2280, -913, -1687, 0}, {770, -543, 19, 0}, {-1066, -546, 1512, 0},
            {-1949, -1973, -1049, 0}, {-262, -896, -1661, 0}, {-2391, -2844, -3341, 0},
            {-2818, -2707, -2979, 0}, {-2523, -2278, -3463, 0}, {-911, 168, -1299, 0},
            {-1481, -1341, -2393, 0}, {-985, 199, -111, 0}, {297, -343, 1177, 0},
            {165, 342, -43, 0}, {184, -1713, 1330, 0}, {345, -1781, -1236, 0},
            {-2872, -2120, -3221, 0}, {-1698, -3768, 986, 0}, {-1614, -3862, 168, 0},
            {-2591, -4276, 1075, 0}, {-2560, -4418, 304, 0}, {-3873, -4616, 1132, 0},
            {-3670, -5315, 1157, 0}, {-3874, -4763, 465, 0}, {-3653, -5481, 581, 0},
            {-1223, -3679, 1806, 0}, {-1282, -4007, 1260, 0}, {-1618, -2994, 1830, 0},
            {-1736, -3255, 1201, 0}, {-2816, -3041, 2131, 0}, {-3026, -3279, 1645, 0},
            {21, -3090, -1526, 0}, {-918, -2810, -1798, 0}, {-980, -2392, 1663, 0},
            {-1095, -2361, -2019, 0}, {-2842, -3472, 2205, 0}, {-3021, -3733, 1766, 0},
            {-713, -6299, -3042, 0}, {-1307, -5930, -3164, 0}, {-729, -6568, -2610, 0},
            {-1379, -6189, -2709, 0}, {-596, -7343, -98, 0}, {-1362, -7007, -136, 0},
            {-670, -7290, -736, 0}, {-1313, -6998, -760, 0}, {-959, -2764, -812, 0},
            {-1514, -4670, 984, 0}, {-1396, -4810, 317, 0}, {89, -3588, 79, 0},
            {-1008, -2743, -20, 0}, {-1066, -2719, 907, 0}, {-87, -3513, 854, 0},
            {15, -3552, -794, 0},
        },
        .group0 = { {{63, 63, 63, 3}, 54}, {
            {3979, 2322, -3415, 0}, {-2875, 4415, 2264, 0}, {3352, -1455, 4419, 0},
            {-4335, 3699, -635, 0}, {5691, 618, 334, 0}, {-4176, 1285, 3714, 0},
            {-4479, -2863, 2151, 0}, {2592, 870, -5041, 0}, {161, -4416, -3654, 0},
            {-4486, -3567, 183, 0}, {-88, 1362, -5570, 0}, {-84, 4687, -3303, 0},
            {1596, 2434, -4941, 0}, {-4433, 3375, 1357, 0}, {3265, 2632, 3911, 0},
            {4279, -364, 3800, 0}, {4657, -690, -3273, 0}, {-4905, 1380, -2631, 0},
            {-2822, 3170, 3856, 0}, {-2962, 2084, -4446, 0}, {-1009, 3257, 4610, 0},
            {-1493, 1975, -5172, 0}, {-4186, 2489, 3027, 0}, {-1180, -2518, 5015, 0},
            {-4180, 1557, -3603, 0}, {-1871, -3754, -3911, 0}, {1629, -2457, 4918, 0},
            {-63, -5306, -2174, 0}, {-990, 4613, 3259, 0}, {-2605, 2280, -4571, 0},
            {-2805, 3873, 3165, 0}, {-4306, 2373, -2951, 0}, {4526, 124, -3519, 0},
            {-1209, -665, -5566, 0}, {-2120, 1742, 5035, 0}, {2154, -3112, -4308, 0},
            {-1899, -1798, 5103, 0}, {-4412, -3655, -235, 0}, {2965, -1930, -4513, 0},
            {-3250, -963, -4625, 0}, {972, -5569, 964, 0}, {-4859, -2942, 786, 0},
            {1871, -4307, 3291, 0}, {-4415, -2537, 2637, 0}, {1991, -3741, -3863, 0},
            {-4041, -2471, -3232, 0}, {-5184, -2364, -644, 0}, {1699, -2345, 4949, 0},
            {1389, -3726, -4132, 0}, {5381, -1937, 414, 0}, {-5707, -380, 412, 0},
            {-5534, 1476, -284, 0}, {4426, -3179, 1787, 0}, {5366, -1820, -881, 0},
        } },
        .prims06 = {
            {{0, 35, 5, 16}, {1060, 1031, 1041}, {0, 0}},
            {{0, 6, 13, 51}, {1032, 1039, 1076}, {0, 0}},
            {{0, 54, 17, 33}, {1079, 1042, 1058}, {0, 0}},
            {{0, 50, 4, 17}, {1075, 1030, 1042}, {0, 0}},
            {{0, 17, 7, 36}, {1042, 1033, 1061}, {0, 0}},
            {{0, 1, 5, 13}, {1027, 1031, 1039}, {0, 0}},
            {{0, 53, 2, 16}, {1078, 1028, 1041}, {0, 0}},
            {{0, 11, 3, 12}, {1037, 1029, 1038}, {0, 0}},
            {{0, 7, 0, 11}, {1033, 1026, 1037}, {0, 0}},
            {{0, 5, 1, 14}, {1031, 1027, 1040}, {0, 0}},
            {{0, 4, 0, 17}, {1030, 1026, 1042}, {0, 0}},
            {{0, 7, 17, 0}, {1033, 1042, 1026}, {0, 0}},
            {{0, 14, 16, 5}, {1040, 1041, 1031}, {0, 0}},
            {{0, 7, 12, 36}, {1033, 1038, 1061}, {0, 0}},
            {{0, 16, 4, 50}, {1041, 1030, 1075}, {0, 0}},
            {{0, 16, 2, 35}, {1041, 1028, 1060}, {0, 0}},
            {{0, 5, 35, 52}, {1031, 1060, 1077}, {0, 0}},
            {{0, 3, 11, 13}, {1029, 1037, 1039}, {0, 0}},
            {{0, 16, 14, 4}, {1041, 1040, 1030}, {0, 0}},
            {{0, 13, 5, 51}, {1039, 1031, 1076}, {0, 0}},
            {{0, 22, 25, 26}, {1047, 1050, 1051}, {0, 0}},
            {{0, 24, 23, 21}, {1049, 1048, 1046}, {0, 0}},
            {{0, 26, 49, 22}, {1051, 1074, 1047}, {0, 0}},
            {{0, 54, 50, 17}, {1079, 1075, 1042}, {0, 0}},
            {{0, 13, 6, 3}, {1039, 1032, 1029}, {0, 0}},
            {{0, 12, 7, 11}, {1038, 1033, 1037}, {0, 0}},
            {{0, 19, 48, 21}, {1044, 1073, 1046}, {0, 0}},
            {{0, 20, 22, 49}, {1045, 1047, 1074}, {0, 0}},
            {{0, 21, 48, 24}, {1046, 1073, 1049}, {0, 0}},
            {{0, 6, 51, 47}, {1032, 1076, 1072}, {0, 0}},
            {{0, 34, 33, 17}, {1059, 1058, 1042}, {0, 0}},
            {{0, 17, 36, 34}, {1042, 1061, 1059}, {0, 0}},
            {{0, 16, 50, 53}, {1041, 1075, 1078}, {0, 0}},
            {{0, 52, 51, 5}, {1077, 1076, 1031}, {0, 0}},
        },
        .prims07 = {
            {{10, 8, 36, 12}, {1038, 1061, 1034, 1036}},
            {{10, 18, 9, 8}, {1034, 1035, 1043, 1036}},
            {{8, 9, 6, 36}, {1061, 1032, 1035, 1034}},
            {{29, 35, 2, 27}, {1052, 1028, 1060, 1054}},
            {{34, 36, 6, 47}, {1072, 1032, 1061, 1059}},
            {{18, 3, 6, 9}, {1035, 1032, 1029, 1043}},
            {{10, 12, 3, 18}, {1043, 1029, 1038, 1036}},
            {{32, 38, 28, 30}, {1055, 1053, 1063, 1057}},
            {{37, 38, 32, 31}, {1056, 1057, 1063, 1062}},
            {{39, 40, 42, 41}, {1066, 1067, 1065, 1064}},
            {{46, 44, 43, 45}, {1070, 1068, 1069, 1071}},
            {{24, 26, 25, 23}, {1048, 1050, 1051, 1049}},
            {{24, 48, 49, 26}, {1051, 1074, 1073, 1049}},
            {{40, 34, 47, 42}, {1067, 1072, 1059, 1065}},
            {{41, 42, 47, 54}, {1079, 1072, 1067, 1066}},
            {{39, 41, 54, 33}, {1058, 1079, 1066, 1064}},
            {{40, 39, 33, 34}, {1059, 1058, 1064, 1065}},
            {{31, 29, 27, 37}, {1062, 1052, 1054, 1056}},
            {{31, 32, 30, 29}, {1054, 1055, 1057, 1056}},
            {{30, 28, 53, 52}, {1077, 1078, 1053, 1055}},
            {{37, 27, 28, 38}, {1063, 1053, 1052, 1062}},
            {{46, 47, 51, 44}, {1069, 1076, 1072, 1071}},
            {{43, 44, 51, 50}, {1075, 1076, 1069, 1068}},
            {{45, 43, 50, 54}, {1079, 1075, 1068, 1070}},
            {{45, 54, 47, 46}, {1071, 1072, 1079, 1070}},
            {{29, 30, 52, 35}, {1060, 1077, 1055, 1054}},
            {{48, 53, 50, 49}, {1074, 1075, 1078, 1073}},
            {{19, 20, 51, 52}, {1077, 1076, 1045, 1044}},
            {{20, 49, 50, 51}, {1076, 1075, 1074, 1045}},
            {{19, 52, 53, 48}, {1073, 1078, 1077, 1044}},
            {{21, 22, 20, 19}, {1044, 1045, 1047, 1046}},
            {{27, 2, 53, 28}, {1053, 1078, 1028, 1052}},
            {{23, 25, 22, 21}, {1046, 1047, 1050, 1048}},
        },
        .prims16 = {
            {{0, 15, 14, 1}, {0, 0, 0, 0}},
            {{0, 11, 0, 15}, {0, 0, 0, 0}},
            {{0, 1, 13, 15}, {0, 0, 0, 0}},
            {{0, 0, 4, 15}, {0, 0, 0, 0}},
            {{0, 15, 4, 14}, {0, 0, 0, 0}},
            {{0, 15, 13, 11}, {0, 0, 0, 0}},
        },
        .transform = {{35, -10158, -524}, 0, {4096, 4096, 4096}, 0, {-9538, 4033, 705}, 0},
    },
    /* node 23: type 4, parent -1, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 18, .quad_count = 3,
            .bbox = {{-2388, -1085, -1645, 0}, {2388, 2208, 1579, 0}, {-2388, -1085, -1645, 0}, {2388, -1085, -1645, 0}, {-2388, -1085, 1579, 0}, {-2388, 2208, -1645, 0}} },
        .vertices = {
            {-1564, 935, 1493, 0}, {-2216, 1639, -1314, 0}, {-1634, 34, 1580, 0},
            {-2389, 807, -1190, 0}, {1564, 935, 1493, 0}, {2216, 1639, -1314, 0},
            {1634, 34, 1580, 0}, {2389, 807, -1190, 0}, {0, -1002, -625, 0}, {0, 2209, 327, 0},
            {0, -843, 1016, 0}, {-2032, -1085, -392, 0}, {2032, -1085, -392, 0}, {0, 360, -1646, 0},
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
            {{3, 1, 0, 2}, {127, 127, 127, 0}}, {{7, 6, 4, 5}, {127, 127, 127, 0}},
            {{4, 6, 2, 0}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 24522, -124}, 0},
    },
    /* node 24: type 4, parent 23, next sibling 25, first child 29, next root -1 */
    .node24 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-2016, -1843, -1886, 0}, {2016, 2607, 1402, 0}, {-2016, -1843, -1886, 0}, {2016, -1843, -1886, 0}, {-2016, -1843, 1402, 0}, {-2016, 2607, -1886, 0}} },
        .vertices = {
            {-1577, 52, -1886, 0}, {-1120, -871, 841, 0}, {-2017, 1628, -1846, 0},
            {-1678, 1331, 1402, 0}, {1577, 52, -1886, 0}, {1120, -871, 841, 0},
            {2017, 1628, -1846, 0}, {1678, 1331, 1402, 0}, {0, 2608, -891, 0}, {0, -1844, -958, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2027, 577}, 0},
    },
    /* node 25: type 4, parent 23, next sibling 26, first child 28, next root -1 */
    .node25 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-1228, -8662, -1406, 0}, {1140, 1149, 1479, 0}, {-1459, -8662, -244, 0}, {-44, -8662, -1406, 0}, {-44, -8662, 1479, 0}, {-1459, 1149, -244, 0}} },
        .vertices = {
            {-44, -8662, 37, 0}, {-44, 1149, 37, 0}, {1140, -7576, 37, 0}, {1028, -5, 37, 0},
            {-44, -7576, -1406, 0}, {-44, -5, -1284, 0}, {-1228, -7576, 37, 0}, {-1117, -5, 37, 0},
            {-44, -7576, 1480, 0}, {-44, -5, 1358, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 4, 2, 3}, {127, 127, 127, 0}}, {{5, 7, 6, 4}, {127, 127, 127, 0}},
            {{9, 8, 6, 7}, {127, 127, 127, 0}}, {{9, 3, 2, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1465, -675, -298}, 0},
    },
    /* node 26: type 4, parent 23, next sibling -1, first child 27, next root -1 */
    .node26 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-1231, -8659, -1483, 0}, {1136, 1152, 1402, 0}, {-1462, -8659, 240, 0}, {-47, -8659, -1483, 0}, {-47, -8659, 1402, 0}, {-1462, 1152, 240, 0}} },
        .vertices = {
            {-47, -8659, -41, 0}, {-47, 1152, -41, 0}, {1137, -7573, -41, 0}, {1025, -2, -41, 0},
            {-47, -7573, 1402, 0}, {-47, -2, 1280, 0}, {-1231, -7573, -41, 0}, {-1120, -2, -41, 0},
            {-47, -7573, -1484, 0}, {-47, -2, -1362, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{5, 3, 2, 4}, {127, 127, 127, 0}}, {{5, 4, 6, 7}, {127, 127, 127, 0}},
            {{9, 7, 6, 8}, {127, 127, 127, 0}}, {{9, 8, 2, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1468, -678, -303}, 0},
    },
    /* node 27: type 4, parent 26, next sibling -1, first child -1, next root -1 */
    .node27 = {
        .header = { .type = 4, .vertex_count = 27, .tri_count = 22, .quad_count = 14,
            .bbox = {{-2621, -16102, -6654, 0}, {2814, 2125, 3007, 0}, {-2621, -16102, -6654, 0}, {2814, -16102, -6654, 0}, {-2621, -16102, 3007, 0}, {-2621, 2125, -6654, 0}} },
        .vertices = {
            {96, 2125, 6, 0}, {2814, -16103, -3318, 0}, {1883, -2682, 702, 0}, {1210, 1112, 171, 0},
            {96, -2590, 2742, 0}, {96, 1425, 1650, 0}, {-1691, -2682, 702, 0},
            {-1232, 1112, 171, 0}, {96, -3019, -1338, 0}, {96, 1148, -1308, 0},
            {-1067, -11534, 632, 0}, {96, -10986, -518, 0}, {1259, -11534, 632, 0},
            {96, -11392, 1841, 0}, {-2622, -16103, -3318, 0}, {1958, -13763, 1029, 0},
            {1390, -16103, 3008, 0}, {-1198, -16103, 3008, 0}, {-1765, -13763, 1029, 0},
            {1060, -14133, 2942, 0}, {-868, -14133, 2942, 0}, {1329, -13191, -3083, 0},
            {-1136, -13191, -3083, 0}, {1605, -13523, -5563, 0}, {-1412, -13523, -5563, 0},
            {1365, -16103, -6655, 0}, {-1399, -16103, -6655, 0},
        },
        .tris = {
            {{0, 3, 5, 0}, {127, 127, 127, 0}}, {{0, 10, 18, 14}, {127, 127, 127, 0}},
            {{0, 5, 7, 0}, {127, 127, 127, 0}}, {{0, 17, 14, 18}, {127, 127, 127, 0}},
            {{0, 7, 9, 0}, {127, 127, 127, 0}}, {{0, 14, 26, 24}, {127, 127, 127, 0}},
            {{0, 9, 3, 0}, {127, 127, 127, 0}}, {{0, 15, 1, 16}, {127, 127, 127, 0}},
            {{0, 1, 15, 12}, {127, 127, 127, 0}}, {{0, 18, 10, 13}, {127, 127, 127, 0}},
            {{0, 18, 13, 20}, {127, 127, 127, 0}}, {{0, 15, 16, 19}, {127, 127, 127, 0}},
            {{0, 20, 13, 19}, {127, 127, 127, 0}}, {{0, 20, 17, 18}, {127, 127, 127, 0}},
            {{0, 11, 22, 21}, {127, 127, 127, 0}}, {{0, 23, 25, 1}, {127, 127, 127, 0}},
            {{0, 1, 21, 23}, {127, 127, 127, 0}}, {{0, 24, 22, 14}, {127, 127, 127, 0}},
            {{0, 12, 11, 21}, {127, 127, 127, 0}}, {{0, 22, 11, 10}, {127, 127, 127, 0}},
            {{0, 12, 21, 1}, {127, 127, 127, 0}}, {{0, 14, 22, 10}, {127, 127, 127, 0}},
        },
        .quads = {
            {{16, 1, 14, 17}, {127, 127, 127, 0}}, {{13, 4, 2, 12}, {127, 127, 127, 0}},
            {{3, 2, 4, 5}, {127, 127, 127, 0}}, {{13, 10, 6, 4}, {127, 127, 127, 0}},
            {{7, 5, 4, 6}, {127, 127, 127, 0}}, {{11, 8, 6, 10}, {127, 127, 127, 0}},
            {{7, 6, 8, 9}, {127, 127, 127, 0}}, {{11, 12, 2, 8}, {127, 127, 127, 0}},
            {{3, 9, 8, 2}, {127, 127, 127, 0}}, {{26, 14, 1, 25}, {127, 127, 127, 0}},
            {{19, 16, 17, 20}, {127, 127, 127, 0}}, {{12, 15, 19, 13}, {127, 127, 127, 0}},
            {{21, 22, 24, 23}, {127, 127, 127, 0}}, {{25, 23, 24, 26}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-1, -8673, -179}, 0},
    },
    /* node 28: type 4, parent 25, next sibling -1, first child -1, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 27, .tri_count = 22, .quad_count = 14,
            .bbox = {{-2619, -16100, -3006, 0}, {2816, 2127, 6655, 0}, {-2619, -16100, -3006, 0}, {2816, -16100, -3006, 0}, {-2619, -16100, 6655, 0}, {-2619, 2127, -3006, 0}} },
        .vertices = {
            {98, 2127, -5, 0}, {2816, -16101, 3319, 0}, {1885, -2680, -701, 0},
            {1212, 1114, -170, 0}, {98, -2588, -2741, 0}, {98, 1427, -1649, 0},
            {-1689, -2680, -701, 0}, {-1230, 1114, -170, 0}, {98, -3017, 1339, 0},
            {98, 1150, 1309, 0}, {-1065, -11532, -631, 0}, {98, -10984, 519, 0},
            {1261, -11532, -631, 0}, {98, -11390, -1840, 0}, {-2620, -16101, 3319, 0},
            {1960, -13761, -1028, 0}, {1392, -16101, -3007, 0}, {-1196, -16101, -3007, 0},
            {-1763, -13761, -1028, 0}, {1062, -14131, -2941, 0}, {-866, -14131, -2941, 0},
            {1331, -13189, 3084, 0}, {-1134, -13189, 3084, 0}, {1607, -13521, 5564, 0},
            {-1410, -13521, 5564, 0}, {1367, -16101, 6656, 0}, {-1397, -16101, 6656, 0},
        },
        .tris = {
            {{0, 0, 5, 3}, {127, 127, 127, 0}}, {{0, 14, 18, 10}, {127, 127, 127, 0}},
            {{0, 0, 7, 5}, {127, 127, 127, 0}}, {{0, 18, 14, 17}, {127, 127, 127, 0}},
            {{0, 0, 9, 7}, {127, 127, 127, 0}}, {{0, 24, 26, 14}, {127, 127, 127, 0}},
            {{0, 0, 3, 9}, {127, 127, 127, 0}}, {{0, 16, 1, 15}, {127, 127, 127, 0}},
            {{0, 12, 15, 1}, {127, 127, 127, 0}}, {{0, 13, 10, 18}, {127, 127, 127, 0}},
            {{0, 20, 13, 18}, {127, 127, 127, 0}}, {{0, 19, 16, 15}, {127, 127, 127, 0}},
            {{0, 19, 13, 20}, {127, 127, 127, 0}}, {{0, 18, 17, 20}, {127, 127, 127, 0}},
            {{0, 21, 22, 11}, {127, 127, 127, 0}}, {{0, 1, 25, 23}, {127, 127, 127, 0}},
            {{0, 23, 21, 1}, {127, 127, 127, 0}}, {{0, 14, 22, 24}, {127, 127, 127, 0}},
            {{0, 21, 11, 12}, {127, 127, 127, 0}}, {{0, 10, 11, 22}, {127, 127, 127, 0}},
            {{0, 1, 21, 12}, {127, 127, 127, 0}}, {{0, 10, 22, 14}, {127, 127, 127, 0}},
        },
        .quads = {
            {{17, 14, 1, 16}, {127, 127, 127, 0}}, {{13, 12, 2, 4}, {127, 127, 127, 0}},
            {{3, 5, 4, 2}, {127, 127, 127, 0}}, {{13, 4, 6, 10}, {127, 127, 127, 0}},
            {{7, 6, 4, 5}, {127, 127, 127, 0}}, {{11, 10, 6, 8}, {127, 127, 127, 0}},
            {{7, 9, 8, 6}, {127, 127, 127, 0}}, {{11, 8, 2, 12}, {127, 127, 127, 0}},
            {{3, 2, 8, 9}, {127, 127, 127, 0}}, {{25, 1, 14, 26}, {127, 127, 127, 0}},
            {{20, 17, 16, 19}, {127, 127, 127, 0}}, {{12, 13, 19, 15}, {127, 127, 127, 0}},
            {{22, 21, 23, 24}, {127, 127, 127, 0}}, {{26, 24, 23, 25}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -8678, 174}, 0},
    },
    /* node 29: type 4, parent 24, next sibling -1, first child 30, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 12, .quad_count = 6,
            .bbox = {{-3709, -3044, -2054, 0}, {3709, 3073, 2673, 0}, {-3709, -3044, -2054, 0}, {3709, -3044, -2054, 0}, {-3709, -3044, 2673, 0}, {-3709, 3073, -2054, 0}} },
        .vertices = {
            {-3710, -94, -2055, 0}, {-3001, -2085, 2384, 0}, {-3627, 2215, -1886, 0},
            {-3083, 1951, 1733, 0}, {3710, -94, -2055, 0}, {3001, -2085, 2384, 0},
            {3627, 2215, -1886, 0}, {3083, 1951, 1733, 0}, {0, 3074, 118, 0}, {0, -3044, -190, 0},
            {3078, -1582, -1584, 0}, {-3078, -1582, -1584, 0}, {-3205, 100, 2674, 0},
            {3205, 100, 2674, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3696, -645}, 0},
    },
    /* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 18, .tri_count = 8, .quad_count = 12,
            .bbox = {{-1429, -6690, -2141, 0}, {3318, 2718, 2094, 0}, {-1429, -6690, -23, 0}, {656, -6690, -2984, 0}, {1762, -6690, 2224, 0}, {-1429, 2718, -23, 0}} },
        .vertices = {
            {1043, -6691, -24, 0}, {-6, 2719, -24, 0}, {2100, -5564, -24, 0}, {2671, 2291, -24, 0},
            {1043, -5564, 999, 0}, {1430, 1860, 1697, 0}, {-14, -5564, -24, 0},
            {-1429, 813, -24, 0}, {1043, -5564, -1046, 0}, {1430, 1860, -1744, 0},
            {-116, -1362, -24, 0}, {944, -977, -1134, 0}, {944, -977, 1087, 0},
            {2003, -593, -24, 0}, {-1210, -500, -24, 0}, {1854, 628, -2142, 0},
            {1854, 628, 2095, 0}, {3319, 1141, -24, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 17, 16, 5}, {127, 127, 127, 0}}, {{7, 5, 16, 14}, {127, 127, 127, 0}},
            {{7, 14, 15, 9}, {127, 127, 127, 0}}, {{3, 9, 15, 17}, {127, 127, 127, 0}},
            {{6, 10, 12, 4}, {127, 127, 127, 0}}, {{6, 8, 11, 10}, {127, 127, 127, 0}},
            {{8, 2, 13, 11}, {127, 127, 127, 0}}, {{4, 12, 13, 2}, {127, 127, 127, 0}},
            {{11, 15, 14, 10}, {127, 127, 127, 0}}, {{13, 17, 15, 11}, {127, 127, 127, 0}},
            {{13, 12, 16, 17}, {127, 127, 127, 0}}, {{12, 10, 14, 16}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-4096, 434, -289}, 0},
    },
    /* node 31: type 4, parent 29, next sibling 32, first child 33, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 18, .tri_count = 8, .quad_count = 12,
            .bbox = {{-1423, -6690, -2094, 0}, {3324, 2718, 2141, 0}, {-1423, -6690, 23, 0}, {661, -6690, -2937, 0}, {1767, -6690, 2270, 0}, {-1423, 2718, 23, 0}} },
        .vertices = {
            {1048, -6691, 24, 0}, {-1, 2719, 24, 0}, {2105, -5564, 24, 0}, {2676, 2291, 24, 0},
            {1048, -5564, -999, 0}, {1435, 1860, -1697, 0}, {-9, -5564, 24, 0}, {-1423, 813, 24, 0},
            {1048, -5564, 1046, 0}, {1435, 1860, 1744, 0}, {-111, -1362, 24, 0},
            {949, -977, 1134, 0}, {949, -977, -1087, 0}, {2009, -593, 24, 0}, {-1204, -500, 24, 0},
            {1859, 628, 2142, 0}, {1859, 628, -2095, 0}, {3324, 1141, 24, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 5, 16, 17}, {127, 127, 127, 0}}, {{7, 14, 16, 5}, {127, 127, 127, 0}},
            {{7, 9, 15, 14}, {127, 127, 127, 0}}, {{3, 17, 15, 9}, {127, 127, 127, 0}},
            {{6, 4, 12, 10}, {127, 127, 127, 0}}, {{6, 10, 11, 8}, {127, 127, 127, 0}},
            {{8, 11, 13, 2}, {127, 127, 127, 0}}, {{4, 2, 13, 12}, {127, 127, 127, 0}},
            {{11, 10, 14, 15}, {127, 127, 127, 0}}, {{13, 11, 15, 17}, {127, 127, 127, 0}},
            {{13, 17, 16, 12}, {127, 127, 127, 0}}, {{12, 16, 14, 10}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4091, 434, -289}, 0},
    },
    /* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 22, .tri_count = 8, .quad_count = 16,
            .bbox = {{-2323, 796, -877, 0}, {2323, 11501, 4006, 0}, {-2846, 796, 1550, 0}, {-120, 796, -1608, 0}, {6, 796, 4011, 0}, {-2846, 11501, 1550, 0}} },
        .vertices = {
            {0, 11501, 175, 0}, {1452, 3255, 1972, 0}, {2324, 5182, 1325, 0}, {1667, 8759, 572, 0},
            {0, 5198, -549, 0}, {0, 8521, -877, 0}, {-1452, 3255, 1972, 0}, {-2324, 5182, 1325, 0},
            {-1667, 8759, 572, 0}, {0, 3262, 3351, 0}, {0, 5006, 4006, 0}, {0, 8471, 3234, 0},
            {-511, 3022, 458, 0}, {-553, 2349, 2477, 0}, {553, 2349, 2477, 0}, {511, 3022, 458, 0},
            {511, 2497, 1575, 0}, {-511, 2497, 1575, 0}, {-824, 797, 980, 0}, {824, 797, 980, 0},
            {-824, 1318, -794, 0}, {824, 1318, -794, 0},
        },
        .tris = {
            {{0, 0, 5, 3}, {127, 127, 127, 0}}, {{0, 12, 15, 4}, {127, 127, 127, 0}},
            {{0, 0, 8, 5}, {127, 127, 127, 0}}, {{0, 13, 6, 9}, {127, 127, 127, 0}},
            {{0, 0, 11, 8}, {127, 127, 127, 0}}, {{0, 14, 9, 1}, {127, 127, 127, 0}},
            {{0, 0, 3, 11}, {127, 127, 127, 0}}, {{0, 9, 14, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{16, 14, 1, 15}, {127, 127, 127, 0}}, {{1, 2, 4, 15}, {127, 127, 127, 0}},
            {{5, 4, 2, 3}, {127, 127, 127, 0}}, {{17, 13, 14, 16}, {127, 127, 127, 0}},
            {{5, 8, 7, 4}, {127, 127, 127, 0}}, {{9, 6, 7, 10}, {127, 127, 127, 0}},
            {{11, 3, 2, 10}, {127, 127, 127, 0}}, {{9, 10, 2, 1}, {127, 127, 127, 0}},
            {{11, 10, 7, 8}, {127, 127, 127, 0}}, {{17, 12, 6, 13}, {127, 127, 127, 0}},
            {{6, 12, 4, 7}, {127, 127, 127, 0}}, {{19, 21, 20, 18}, {127, 127, 127, 0}},
            {{16, 19, 18, 17}, {127, 127, 127, 0}}, {{17, 18, 20, 12}, {127, 127, 127, 0}},
            {{16, 15, 21, 19}, {127, 127, 127, 0}}, {{15, 12, 20, 21}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1163, 11}, 0},
    },
    /* node 33: type 4, parent 31, next sibling -1, first child 34, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-1483, -7721, -1769, 0}, {1489, 1056, 1810, 0}, {-1767, -7721, 283, 0}, {3, -7721, -1769, 0}, {3, -7721, 1810, 0}, {-1767, 1056, 283, 0}} },
        .vertices = {
            {3, 1057, 20, 0}, {3, -7722, 20, 0}, {1315, 145, 50, 0}, {1490, -6942, 20, 0},
            {3, -51, 1392, 0}, {3, -6942, 1811, 0}, {-1309, 145, 50, 0}, {-1483, -6942, 20, 0},
            {3, 340, -1146, 0}, {3, -6942, -1770, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 2, 3, 5}, {127, 127, 127, 0}}, {{4, 5, 7, 6}, {127, 127, 127, 0}},
            {{6, 7, 9, 8}, {127, 127, 127, 0}}, {{2, 8, 9, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1016, -5647, 3}, 0},
    },
    /* node 34: type 4, parent 33, next sibling -1, first child -1, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-999, -7321, -1936, 0}, {805, 610, 2077, 0}, {-1509, -7321, -1354, 0}, {116, -7321, -1936, 0}, {-236, -7321, 2204, 0}, {-1509, 610, -1354, 0}} },
        .vertices = {
            {-871, -7322, 71, 0}, {-97, 610, 71, 0}, {116, -6781, 71, 0}, {805, -463, 71, 0},
            {-418, -6571, -1519, 0}, {-97, -463, -1019, 0}, {-952, -6361, 71, 0},
            {-1000, -463, 71, 0}, {-418, -6571, 1661, 0}, {-97, -463, 1161, 0},
            {-516, -4062, 71, 0}, {117, -3876, -1937, 0}, {117, -3876, 2078, 0},
            {750, -3690, 71, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {83, -7029, -50}, 0},
    },
    /* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-1486, -7723, -1815, 0}, {1486, 1054, 1765, 0}, {-1771, -7723, -287, 0}, {0, -7723, -1815, 0}, {0, -7723, 1765, 0}, {-1771, 1054, -287, 0}} },
        .vertices = {
            {0, 1055, -25, 0}, {0, -7724, -25, 0}, {1312, 143, -54, 0}, {1486, -6944, -25, 0},
            {0, -53, -1396, 0}, {0, -6944, -1815, 0}, {-1312, 143, -54, 0}, {-1486, -6944, -25, 0},
            {0, 338, 1142, 0}, {0, -6944, 1766, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 5, 3, 2}, {127, 127, 127, 0}}, {{4, 6, 7, 5}, {127, 127, 127, 0}},
            {{6, 8, 9, 7}, {127, 127, 127, 0}}, {{2, 3, 9, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1014, -5645, 1}, 0},
    },
    /* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-1000, -7321, -2076, 0}, {804, 610, 1937, 0}, {-1510, -7321, -1494, 0}, {115, -7321, -2076, 0}, {-237, -7321, 2064, 0}, {-1510, 610, -1494, 0}} },
        .vertices = {
            {-872, -7322, -70, 0}, {-98, 610, -70, 0}, {115, -6781, -70, 0}, {804, -463, -70, 0},
            {-419, -6571, 1520, 0}, {-98, -463, 1020, 0}, {-953, -6361, -70, 0},
            {-1001, -463, -70, 0}, {-419, -6571, -1660, 0}, {-98, -463, -1160, 0},
            {-517, -4062, -70, 0}, {116, -3876, 1938, 0}, {116, -3876, -2077, 0},
            {749, -3690, -70, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {81, -7031, 45}, 0},
    },
};
