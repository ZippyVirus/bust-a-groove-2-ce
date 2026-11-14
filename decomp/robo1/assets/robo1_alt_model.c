/* BAG1 Robo-Z costume-2 model (USA): BAG1 PLAYER4/P_ROBOA4.DFS child 0 in the BAG2 layout. */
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
} Robo1AltModelNode00;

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
} Robo1AltModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group2;  /* B group */
    u32 copy_out[6];
    Bag2Prim06 prims06[6];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Robo1AltModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group2;  /* B group */
    u32 copy_out[6];
    Bag2Prim06 prims06[6];
    Bag2Prim07 prims07[12];
    Bag2NodeTransform transform;
} Robo1AltModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group4;
    u32 copy_out[11];
    u32 copy_in[6];
    Bag2Prim06 prims06[17];
    Bag2Prim07 prims07[6];
    Bag2Prim12 prims12[14];
    Bag2Prim13 prims13[2];
    Bag2NodeTransform transform;
} Robo1AltModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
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
} Robo1AltModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group4;
    u32 copy_out[11];
    u32 copy_in[6];
    Bag2Prim06 prims06[17];
    Bag2Prim07 prims07[6];
    Bag2Prim12 prims12[14];
    Bag2Prim13 prims13[2];
    Bag2NodeTransform transform;
} Robo1AltModelNode06;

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
} Robo1AltModelNode07;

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
} Robo1AltModelNode08;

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
} Robo1AltModelNode09;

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
} Robo1AltModelNode10;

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
} Robo1AltModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[158];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[57]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[46]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[34]; } group5;  /* B group */
    Bag2Prim04 prims04[8];
    Bag2Prim06 prims06[73];
    Bag2Prim07 prims07[58];
    Bag2Prim10 prims10[42];
    Bag2Prim11 prims11[9];
    Bag2Prim12 prims12[40];
    Bag2Prim13 prims13[4];
    Bag2Prim16 prims16[7];
    Bag2NodeTransform transform;
} Robo1AltModelNode12;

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
} Robo1AltModelNode13;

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
} Robo1AltModelNode14;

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
} Robo1AltModelNode15;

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
} Robo1AltModelNode16;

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
} Robo1AltModelNode17;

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
} Robo1AltModelNode18;

/* node 19: type 1, parent -1, next sibling -1, first child 20, next root 23 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[41];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;  /* B group */
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[23];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1AltModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[41];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;  /* B group */
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[23];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1AltModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[55];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[54]; } group0;  /* B group */
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[33];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1AltModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[55];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[54]; } group0;  /* B group */
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[33];
    Bag2Prim16 prims16[6];
    Bag2NodeTransform transform;
} Robo1AltModelNode22;

/* node 23: type 4, parent -1, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[18];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Robo1AltModelNode23;

/* node 24: type 4, parent 23, next sibling 25, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1AltModelNode24;

/* node 25: type 4, parent 23, next sibling 26, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1AltModelNode25;

/* node 26: type 4, parent 23, next sibling -1, first child 27, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1AltModelNode26;

/* node 27: type 4, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[27];
    Bag2FlatPrim tris[22];
    Bag2FlatPrim quads[14];
    Bag2NodeTransform transform;
} Robo1AltModelNode27;

/* node 28: type 4, parent 25, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[27];
    Bag2FlatPrim tris[22];
    Bag2FlatPrim quads[14];
    Bag2NodeTransform transform;
} Robo1AltModelNode28;

/* node 29: type 4, parent 24, next sibling -1, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[12];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Robo1AltModelNode29;

/* node 30: type 4, parent 29, next sibling 31, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[18];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Robo1AltModelNode30;

/* node 31: type 4, parent 29, next sibling 32, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[18];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[12];
    Bag2NodeTransform transform;
} Robo1AltModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[22];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[16];
    Bag2NodeTransform transform;
} Robo1AltModelNode32;

/* node 33: type 4, parent 31, next sibling -1, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1AltModelNode33;

/* node 34: type 4, parent 33, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Robo1AltModelNode34;

/* node 35: type 4, parent 30, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Robo1AltModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Robo1AltModelNode36;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[37];
    Robo1AltModelNode00 node00;
    Robo1AltModelNode01 node01;
    Robo1AltModelNode02 node02;
    Robo1AltModelNode03 node03;
    Robo1AltModelNode04 node04;
    Robo1AltModelNode05 node05;
    Robo1AltModelNode06 node06;
    Robo1AltModelNode07 node07;
    Robo1AltModelNode08 node08;
    Robo1AltModelNode09 node09;
    Robo1AltModelNode10 node10;
    Robo1AltModelNode11 node11;
    Robo1AltModelNode12 node12;
    Robo1AltModelNode13 node13;
    Robo1AltModelNode14 node14;
    Robo1AltModelNode15 node15;
    Robo1AltModelNode16 node16;
    Robo1AltModelNode17 node17;
    Robo1AltModelNode18 node18;
    Robo1AltModelNode19 node19;
    Robo1AltModelNode20 node20;
    Robo1AltModelNode21 node21;
    Robo1AltModelNode22 node22;
    Robo1AltModelNode23 node23;
    Robo1AltModelNode24 node24;
    Robo1AltModelNode25 node25;
    Robo1AltModelNode26 node26;
    Robo1AltModelNode27 node27;
    Robo1AltModelNode28 node28;
    Robo1AltModelNode29 node29;
    Robo1AltModelNode30 node30;
    Robo1AltModelNode31 node31;
    Robo1AltModelNode32 node32;
    Robo1AltModelNode33 node33;
    Robo1AltModelNode34 node34;
    Robo1AltModelNode35 node35;
    Robo1AltModelNode36 node36;
} Robo1AltModel;
_Static_assert(sizeof(Robo1AltModel) == 46996, "Robo1AltModel: model block size");

const Robo1AltModel robo1_alt_model = {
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
        .group0 = { {{229, 81, 0, 0}, 19}, {
            {2001, 1767, 5534, 0}, {748, 1018, 6013, 0}, {-1853, 5676, -1448, 0},
            {32, 1822, -5867, 0}, {671, -1043, -6017, 0}, {652, 1039, -6020, 0},
            {674, 5855, -1734, 0}, {-922, 3811, 4730, 0}, {-2001, 1767, 5534, 0},
            {-748, 1018, 6013, 0}, {1853, 5676, -1448, 0}, {-32, 1822, -5867, 0},
            {-674, 5855, -1734, 0}, {922, 3811, 4730, 0}, {1374, 4549, 3894, 0},
            {-1374, 4549, 3894, 0}, {0, 512, 6123, 0}, {-671, -1043, -6017, 0},
            {-652, 1039, -6020, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 48}, {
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
        .group0 = { {{229, 81, 25, 0}, 11}, {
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
            .vertex_count = 19, .normal_base = 97, .group_count_a = 2, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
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
        .group0 = { {{229, 81, 0, 0}, 3}, {
            {0, 125, 6143, 0}, {-5349, 168, 3018, 0}, {5349, 168, 3018, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 5}, {
            {5348, 193, -3018, 0}, {0, 176, -6141, 0}, {-5348, 193, -3018, 0},
            {-5349, 168, 3018, 0}, {5349, 168, 3018, 0},
        } },
        .group2 = { {{63, 63, 63, 3}, 19}, {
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
            {{0, 0, 16, 14}, {105, 121, 119}, {0, 0}},
            {{0, 0, 15, 16}, {105, 120, 121}, {0, 0}},
            {{0, 0, 13, 15}, {105, 118, 120}, {0, 0}},
            {{0, 0, 14, 11}, {105, 119, 116}, {0, 0}},
            {{0, 0, 12, 13}, {105, 117, 118}, {0, 0}},
            {{0, 0, 11, 12}, {105, 116, 117}, {0, 0}},
        },
        .prims07 = {
            {{14, 16, 4, 2}, {107, 109, 121, 119}},
            {{4, 3, 1, 2}, {107, 106, 108, 109}},
            {{4, 6, 5, 3}, {108, 110, 111, 109}},
            {{6, 7, 17, 5}, {110, 122, 112, 111}},
            {{8, 10, 17, 7}, {112, 122, 115, 113}},
            {{9, 2, 1, 18}, {123, 106, 107, 114}},
            {{8, 9, 18, 10}, {115, 123, 114, 113}},
            {{11, 9, 8, 12}, {117, 113, 114, 116}},
            {{13, 12, 8, 7}, {112, 113, 117, 118}},
            {{11, 14, 2, 9}, {114, 107, 119, 116}},
            {{15, 13, 7, 6}, {111, 112, 118, 120}},
            {{15, 6, 4, 16}, {121, 109, 111, 120}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1466, -675, -301}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 124, .group_count_a = 2, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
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
        .group0 = { {{229, 81, 0, 0}, 3}, {
            {0, 125, -6143, 0}, {-5349, 168, -3018, 0}, {5349, 168, -3018, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 5}, {
            {5348, 193, 3018, 0}, {0, 176, 6141, 0}, {-5348, 193, 3018, 0}, {-5349, 168, -3018, 0},
            {5349, 168, -3018, 0},
        } },
        .group2 = { {{63, 63, 63, 3}, 19}, {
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
            {{0, 14, 16, 0}, {146, 148, 132}, {0, 0}},
            {{0, 16, 15, 0}, {148, 147, 132}, {0, 0}},
            {{0, 15, 13, 0}, {147, 145, 132}, {0, 0}},
            {{0, 11, 14, 0}, {143, 146, 132}, {0, 0}},
            {{0, 13, 12, 0}, {145, 144, 132}, {0, 0}},
            {{0, 12, 11, 0}, {144, 143, 132}, {0, 0}},
        },
        .prims07 = {
            {{14, 2, 4, 16}, {148, 136, 134, 146}},
            {{4, 2, 1, 3}, {135, 133, 134, 136}},
            {{4, 3, 5, 6}, {138, 137, 135, 136}},
            {{6, 5, 17, 7}, {139, 149, 137, 138}},
            {{8, 7, 17, 10}, {142, 149, 139, 140}},
            {{9, 18, 1, 2}, {134, 133, 150, 141}},
            {{8, 10, 18, 9}, {141, 150, 142, 140}},
            {{11, 12, 8, 9}, {141, 140, 144, 143}},
            {{13, 7, 8, 12}, {144, 140, 139, 145}},
            {{11, 9, 2, 14}, {146, 134, 141, 143}},
            {{15, 6, 7, 13}, {145, 139, 138, 147}},
            {{15, 16, 4, 6}, {138, 136, 148, 147}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1467, -675, -301}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 151, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 6,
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
        .group0 = { {{229, 81, 25, 0}, 11}, {
            {5611, 2502, 59, 0}, {-5611, 2502, 59, 0}, {3955, 1093, -4573, 0}, {0, 728, 6101, 0},
            {-5911, 293, 1652, 0}, {5911, 293, 1652, 0}, {5158, -469, -3305, 0},
            {-5158, -469, -3305, 0}, {-3955, 1093, -4573, 0}, {3138, 747, 5229, 0},
            {-3138, 747, 5229, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 13}, {
            {0, -335, -4082, 0}, {2636, 729, -3049, 0}, {3138, 639, -2554, 0}, {0, 770, -4023, 0},
            {3115, -291, -2643, 0}, {0, -718, -4033, 0}, {0, -1103, -3945, 0},
            {3439, -313, -2203, 0}, {0, 1560, -3787, 0}, {-3138, 639, -2554, 0},
            {-3115, -291, -2643, 0}, {-3439, -313, -2203, 0}, {-2636, 729, -3049, 0},
        } },
        .group2 = { {{229, 81, 25, 0}, 12}, {
            {-1498, 3628, -4727, 0}, {5611, 2502, 59, 0}, {-5611, 2502, 59, 0},
            {1498, 3628, -4727, 0}, {3955, 1093, -4573, 0}, {-1534, 3631, 4713, 0},
            {-2368, 5669, -11, 0}, {1534, 3631, 4713, 0}, {2368, 5669, -11, 0},
            {-3955, 1093, -4573, 0}, {3138, 747, 5229, 0}, {-3138, 747, 5229, 0},
        } },
        .group3 = { {{229, 81, 0, 0}, 3}, {
            {-2032, 2622, 5172, 0}, {-936, 2365, 5593, 0}, {2606, 2172, 5122, 0},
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
            {{0, 31, 18, 12}, {131, 157, 156}, {0, 0}},
            {{0, 10, 30, 27}, {154, 128, 127}, {0, 0}},
            {{0, 27, 12, 10}, {127, 156, 154}, {0, 0}},
            {{0, 12, 27, 31}, {156, 127, 131}, {0, 0}},
            {{0, 10, 11, 29}, {154, 155, 129}, {0, 0}},
            {{0, 29, 11, 28}, {129, 155, 130}, {0, 0}},
            {{0, 11, 25, 3}, {155, 161, 152}, {0, 0}},
            {{0, 22, 28, 11}, {158, 130, 155}, {0, 0}},
            {{0, 24, 12, 1}, {160, 156, 151}, {0, 0}},
            {{0, 24, 10, 12}, {160, 154, 156}, {0, 0}},
            {{0, 19, 26, 20}, {188, 124, 189}, {0, 0}},
            {{0, 26, 19, 31}, {124, 188, 126}, {0, 0}},
            {{0, 31, 19, 13}, {126, 188, 187}, {0, 0}},
            {{0, 28, 20, 26}, {125, 189, 124}, {0, 0}},
            {{0, 24, 25, 10}, {160, 161, 154}, {0, 0}},
            {{0, 10, 25, 11}, {154, 161, 155}, {0, 0}},
            {{0, 29, 30, 10}, {129, 128, 154}, {0, 0}},
        },
        .prims07 = {
            {{7, 3, 25, 6}, {180, 186, 177, 181}},
            {{7, 0, 23, 3}, {177, 184, 175, 181}},
            {{9, 8, 24, 1}, {176, 185, 182, 183}},
            {{9, 1, 5, 4}, {178, 179, 176, 183}},
            {{1, 12, 18, 5}, {153, 157, 156, 151}},
            {{3, 23, 22, 11}, {155, 158, 159, 152}},
        },
        .prims12 = {
            {{0, 13, 14, 15}, {164, 165, 166}, {0, 0}, {{127, 7}, {106, 16}, {120, 48}}, 0x00, 1},
            {{0, 16, 17, 15}, {167, 168, 166}, {0, 0}, {{106, 57}, {106, 115}, {120, 48}}, 0x00, 1},
            {{0, 13, 15, 31}, {164, 166, 131}, {0, 0}, {{127, 7}, {120, 48}, {146, 37}}, 0x00, 1},
            {{0, 16, 15, 14}, {167, 166, 165}, {0, 0}, {{106, 57}, {120, 48}, {106, 16}}, 0x00, 1},
            {{0, 15, 17, 18}, {166, 168, 169}, {0, 0}, {{120, 48}, {106, 115}, {139, 99}}, 0x00, 1},
            {{0, 31, 15, 18}, {131, 166, 169}, {0, 0}, {{146, 37}, {120, 48}, {139, 99}}, 0x00, 1},
            {{0, 19, 20, 14}, {170, 171, 165}, {0, 0}, {{106, 1}, {83, 7}, {106, 16}}, 0x00, 1},
            {{0, 14, 20, 21}, {165, 171, 172}, {0, 0}, {{106, 16}, {83, 7}, {92, 48}}, 0x00, 1},
            {{0, 13, 19, 14}, {164, 170, 165}, {0, 0}, {{127, 7}, {106, 1}, {106, 16}}, 0x00, 1},
            {{0, 14, 21, 16}, {165, 172, 167}, {0, 0}, {{106, 16}, {92, 48}, {106, 57}}, 0x00, 1},
            {{0, 16, 21, 17}, {167, 172, 168}, {0, 0}, {{105, 57}, {91, 48}, {105, 113}}, 0x00, 1},
            {{0, 17, 21, 22}, {168, 172, 173}, {0, 0}, {{106, 115}, {92, 48}, {77, 101}}, 0x00, 1},
            {{0, 28, 22, 21}, {130, 173, 172}, {0, 0}, {{66, 38}, {77, 101}, {92, 48}}, 0x00, 1},
            {{0, 28, 21, 20}, {130, 172, 171}, {0, 0}, {{66, 38}, {92, 48}, {83, 7}}, 0x00, 1},
        },
        .prims13 = {
            {{2, 17, 22, 23}, {174, 173, 168, 162}, {{124, 251}, {140, 100}, {106, 115}, {106, 251}}, 0x00, 1, {0, 0}},
            {{2, 5, 18, 17}, {168, 169, 163, 162}, {{106, 115}, {77, 101}, {89, 251}, {106, 251}}, 0x00, 1, {0, 0}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, -8677, -176}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 32, .normal_base = 196, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 11,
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
        .group0 = { {{229, 81, 25, 0}, 12}, {
            {3630, -695, -4908, 0}, {5319, -3020, 578, 0}, {2349, -2296, 5193, 0},
            {-3630, -695, -4908, 0}, {-2349, -2296, 5193, 0}, {-5319, -3020, 578, 0},
            {3113, -1440, -5098, 0}, {-3113, -1440, -5098, 0}, {-1318, -1784, 5730, 0},
            {4213, -3915, 2160, 0}, {-4213, -3915, 2160, 0}, {1318, -1784, 5730, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 24}, {
            {3023, -957, -5263, 0}, {5940, 1003, -1208, 0}, {-5940, 1003, -1208, 0},
            {-3023, -957, -5263, 0}, {5728, 2222, -56, 0}, {-5728, 2222, -56, 0},
            {-3551, 111, 5013, 0}, {3551, 111, 5013, 0}, {4248, 859, 4355, 0},
            {-4246, 861, 4356, 0}, {5955, 1319, 736, 0}, {-5955, 1319, 736, 0},
            {-5823, 685, 1835, 0}, {5934, 653, 1452, 0}, {-5900, 662, 1581, 0},
            {2739, 4981, -2331, 0}, {-2739, 4981, -2331, 0}, {-5935, 560, 1489, 0},
            {5935, 562, 1488, 0}, {3396, 1162, -4987, 0}, {-3396, 1162, -4987, 0},
            {-3902, 4299, -2010, 0}, {3902, 4299, -2010, 0}, {5823, 684, 1838, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 8}, {
            {3500, -991, -1882, 0}, {3868, -1318, -284, 0}, {3699, -502, 1686, 0},
            {-3500, -991, -1882, 0}, {-3699, -502, 1686, 0}, {-3868, -1318, -284, 0},
            {4096, 0, 0, 0}, {-4096, 0, 0, 0},
        } },
        .group3 = { {{229, 81, 25, 0}, 1}, {
            {0, -6144, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1028, 32), BAG2_COPY_IN(1032, 33), BAG2_COPY_IN(1033, 34),
            BAG2_COPY_IN(1024, 35), BAG2_COPY_IN(1031, 36), BAG2_COPY_IN(1030, 37),
            BAG2_COPY_IN(1048, 38), BAG2_COPY_IN(1049, 39), BAG2_COPY_IN(1026, 40),
            BAG2_COPY_IN(1029, 41), BAG2_COPY_IN(1047, 42),
        },
        .prims01 = {
            {{3, 2, 1, 0}, 240, {0, 0}},
            {{7, 24, 23, 6}, 240, {0, 0}},
            {{23, 24, 1, 2}, 240, {0, 0}},
        },
        .prims04 = {
            {{0, 14, 15, 26}, {236, 237, 239}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 33, 34, 25}, {194, 195, 238}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 25, 12, 33}, {238, 234, 194}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 25, 11, 12}, {238, 233, 234}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 25, 32, 10}, {238, 191, 232}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 25, 34, 32}, {238, 195, 191}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 13, 35, 26}, {235, 190, 239}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 26, 37, 14}, {239, 192, 236}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 26, 36, 37}, {239, 193, 192}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 26, 15, 13}, {239, 237, 235}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 10, 11, 25}, {232, 233, 238}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 35, 36, 26}, {190, 193, 239}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
        },
        .prims06 = {
            {{0, 12, 11, 19}, {198, 197, 205}, {0, 0}},
            {{0, 14, 18, 20}, {200, 204, 206}, {0, 0}},
            {{0, 4, 21, 30}, {212, 223, 230}, {0, 0}},
            {{0, 29, 5, 2}, {229, 213, 210}, {0, 0}},
            {{0, 29, 22, 5}, {229, 224, 213}, {0, 0}},
            {{0, 5, 23, 2}, {213, 225, 210}, {0, 0}},
            {{0, 24, 4, 1}, {226, 212, 209}, {0, 0}},
            {{0, 9, 23, 20}, {217, 225, 222}, {0, 0}},
            {{0, 9, 6, 23}, {217, 214, 225}, {0, 0}},
            {{0, 41, 21, 4}, {179, 223, 212}, {0, 0}},
            {{0, 5, 22, 42}, {213, 224, 184}, {0, 0}},
            {{0, 40, 22, 21}, {162, 224, 223}, {0, 0}},
            {{0, 21, 41, 40}, {223, 179, 162}, {0, 0}},
            {{0, 42, 17, 5}, {184, 219, 213}, {0, 0}},
            {{0, 40, 42, 22}, {162, 184, 224}, {0, 0}},
            {{0, 20, 15, 14}, {206, 201, 200}, {0, 0}},
            {{0, 19, 31, 12}, {205, 207, 198}, {0, 0}},
            {{0, 27, 0, 1}, {227, 208, 209}, {0, 0}},
            {{0, 2, 3, 28}, {210, 211, 228}, {0, 0}},
            {{0, 30, 27, 1}, {230, 227, 209}, {0, 0}},
            {{0, 2, 28, 29}, {210, 228, 229}, {0, 0}},
            {{0, 4, 16, 41}, {212, 218, 179}, {0, 0}},
            {{0, 31, 8, 38}, {231, 216, 185}, {0, 0}},
            {{0, 30, 1, 4}, {230, 209, 212}, {0, 0}},
            {{0, 8, 24, 7}, {216, 226, 215}, {0, 0}},
        },
        .prims07 = {
            {{18, 39, 9, 20}, {222, 217, 186, 220}},
            {{22, 29, 30, 21}, {223, 230, 229, 224}},
            {{20, 23, 5, 17}, {219, 213, 225, 222}},
            {{13, 17, 42, 35}, {175, 184, 203, 199}},
            {{10, 16, 19, 11}, {197, 205, 202, 196}},
            {{12, 31, 38, 33}, {182, 185, 207, 198}},
            {{13, 15, 20, 17}, {203, 206, 201, 199}},
            {{19, 16, 4, 24}, {226, 212, 218, 221}},
            {{14, 37, 39, 18}, {204, 186, 180, 200}},
            {{10, 32, 41, 16}, {202, 179, 178, 196}},
            {{8, 7, 6, 9}, {217, 214, 215, 216}},
            {{0, 27, 28, 3}, {211, 228, 227, 208}},
            {{38, 8, 9, 39}, {186, 217, 216, 185}},
            {{29, 28, 27, 30}, {230, 227, 228, 229}},
            {{19, 24, 8, 31}, {231, 216, 226, 221}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, -12894, 894}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 241, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 11, .copy_in_count = 6,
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
        .group0 = { {{229, 81, 25, 0}, 11}, {
            {5611, 2502, -59, 0}, {-5611, 2502, -59, 0}, {3955, 1093, 4573, 0}, {0, 728, -6101, 0},
            {-5911, 293, -1652, 0}, {5911, 293, -1652, 0}, {5158, -469, 3305, 0},
            {-5158, -469, 3305, 0}, {-3955, 1093, 4573, 0}, {3138, 747, -5229, 0},
            {-3138, 747, -5229, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 13}, {
            {0, -335, 4082, 0}, {2636, 729, 3049, 0}, {3138, 639, 2554, 0}, {0, 770, 4023, 0},
            {3115, -291, 2643, 0}, {0, -718, 4033, 0}, {0, -1103, 3945, 0}, {3439, -313, 2203, 0},
            {0, 1560, 3787, 0}, {-3138, 639, 2554, 0}, {-3115, -291, 2643, 0},
            {-3439, -313, 2203, 0}, {-2636, 729, 3049, 0},
        } },
        .group2 = { {{229, 81, 25, 0}, 12}, {
            {-1498, 3628, 4727, 0}, {5611, 2502, -59, 0}, {-5611, 2502, -59, 0},
            {1498, 3628, 4727, 0}, {3955, 1093, 4573, 0}, {-1534, 3631, -4713, 0},
            {-2368, 5669, 11, 0}, {1534, 3631, -4713, 0}, {2368, 5669, 11, 0},
            {-3955, 1093, 4573, 0}, {3138, 747, -5229, 0}, {-3138, 747, -5229, 0},
        } },
        .group3 = { {{229, 81, 0, 0}, 3}, {
            {-2032, 2622, -5172, 0}, {-936, 2365, -5593, 0}, {2606, 2172, -5122, 0},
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
            {{0, 12, 18, 31}, {246, 247, 104}, {0, 0}},
            {{0, 27, 30, 10}, {100, 101, 244}, {0, 0}},
            {{0, 10, 12, 27}, {244, 246, 100}, {0, 0}},
            {{0, 31, 27, 12}, {104, 100, 246}, {0, 0}},
            {{0, 29, 11, 10}, {102, 245, 244}, {0, 0}},
            {{0, 28, 11, 29}, {103, 245, 102}, {0, 0}},
            {{0, 3, 25, 11}, {242, 251, 245}, {0, 0}},
            {{0, 11, 28, 22}, {245, 103, 248}, {0, 0}},
            {{0, 1, 12, 24}, {241, 246, 250}, {0, 0}},
            {{0, 12, 10, 24}, {246, 244, 250}, {0, 0}},
            {{0, 20, 26, 19}, {279, 97, 278}, {0, 0}},
            {{0, 31, 19, 26}, {99, 278, 97}, {0, 0}},
            {{0, 13, 19, 31}, {277, 278, 99}, {0, 0}},
            {{0, 26, 20, 28}, {97, 279, 98}, {0, 0}},
            {{0, 10, 25, 24}, {244, 251, 250}, {0, 0}},
            {{0, 11, 25, 10}, {245, 251, 244}, {0, 0}},
            {{0, 10, 30, 29}, {244, 101, 102}, {0, 0}},
        },
        .prims07 = {
            {{7, 6, 25, 3}, {267, 276, 270, 271}},
            {{7, 3, 23, 0}, {265, 274, 267, 271}},
            {{9, 1, 24, 8}, {272, 275, 266, 273}},
            {{9, 4, 5, 1}, {266, 269, 268, 273}},
            {{1, 5, 18, 12}, {246, 247, 243, 241}},
            {{3, 11, 22, 23}, {249, 248, 245, 242}},
        },
        .prims12 = {
            {{0, 15, 14, 13}, {256, 255, 254}, {0, 0}, {{120, 48}, {106, 16}, {128, 7}}, 0x00, 1},
            {{0, 15, 17, 16}, {256, 258, 257}, {0, 0}, {{120, 48}, {106, 113}, {106, 57}}, 0x00, 1},
            {{0, 31, 15, 13}, {104, 256, 254}, {0, 0}, {{146, 35}, {120, 48}, {128, 7}}, 0x00, 1},
            {{0, 14, 15, 16}, {255, 256, 257}, {0, 0}, {{106, 16}, {120, 48}, {106, 57}}, 0x00, 1},
            {{0, 18, 17, 15}, {259, 258, 256}, {0, 0}, {{138, 99}, {106, 113}, {120, 48}}, 0x00, 1},
            {{0, 18, 15, 31}, {259, 256, 104}, {0, 0}, {{138, 99}, {120, 48}, {146, 35}}, 0x00, 1},
            {{0, 14, 20, 19}, {255, 261, 260}, {0, 0}, {{106, 16}, {84, 7}, {106, 0}}, 0x00, 1},
            {{0, 21, 20, 14}, {262, 261, 255}, {0, 0}, {{92, 48}, {84, 7}, {106, 16}}, 0x00, 1},
            {{0, 14, 19, 13}, {255, 260, 254}, {0, 0}, {{106, 16}, {106, 0}, {128, 7}}, 0x00, 1},
            {{0, 16, 21, 14}, {257, 262, 255}, {0, 0}, {{106, 57}, {92, 48}, {106, 16}}, 0x00, 1},
            {{0, 17, 21, 16}, {258, 262, 257}, {0, 0}, {{106, 113}, {92, 48}, {106, 57}}, 0x00, 1},
            {{0, 22, 21, 17}, {263, 262, 258}, {0, 0}, {{76, 98}, {92, 48}, {106, 113}}, 0x00, 1},
            {{0, 21, 22, 28}, {262, 263, 103}, {0, 0}, {{92, 48}, {76, 98}, {66, 35}}, 0x00, 1},
            {{0, 20, 21, 28}, {261, 262, 103}, {0, 0}, {{84, 7}, {92, 48}, {66, 35}}, 0x00, 1},
        },
        .prims13 = {
            {{2, 23, 22, 17}, {258, 263, 264, 252}, {{106, 113}, {76, 98}, {88, 252}, {106, 251}}, 0x00, 1, {0, 0}},
            {{2, 17, 18, 5}, {253, 259, 258, 252}, {{124, 252}, {138, 99}, {106, 113}, {106, 251}}, 0x00, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -8677, 176}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 32, .normal_base = 286, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 11,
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
        .group0 = { {{229, 81, 25, 0}, 12}, {
            {3630, -695, 4908, 0}, {5319, -3020, -578, 0}, {2349, -2296, -5193, 0},
            {-3630, -695, 4908, 0}, {-2349, -2296, -5193, 0}, {-5319, -3020, -578, 0},
            {3113, -1440, 5098, 0}, {-3113, -1440, 5098, 0}, {-1318, -1784, -5730, 0},
            {4213, -3915, -2160, 0}, {-4213, -3915, -2160, 0}, {1318, -1784, -5730, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 24}, {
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
        .group3 = { {{229, 81, 25, 0}, 1}, {
            {0, -6144, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1540, 32), BAG2_COPY_IN(1544, 33), BAG2_COPY_IN(1545, 34),
            BAG2_COPY_IN(1536, 35), BAG2_COPY_IN(1543, 36), BAG2_COPY_IN(1542, 37),
            BAG2_COPY_IN(1560, 38), BAG2_COPY_IN(1561, 39), BAG2_COPY_IN(1538, 40),
            BAG2_COPY_IN(1541, 41), BAG2_COPY_IN(1559, 42),
        },
        .prims01 = {
            {{3, 0, 1, 2}, 330, {0, 0}},
            {{7, 6, 23, 24}, 330, {0, 0}},
            {{23, 2, 1, 24}, 330, {0, 0}},
        },
        .prims04 = {
            {{0, 26, 15, 14}, {329, 327, 326}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 25, 34, 33}, {328, 285, 284}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 33, 12, 25}, {284, 324, 328}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 12, 11, 25}, {324, 323, 328}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 10, 32, 25}, {322, 281, 328}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 32, 34, 25}, {281, 285, 328}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 26, 35, 13}, {329, 280, 325}, {0, 0}, {{205, 245}, {231, 235}, {231, 253}}, 0x00, 1},
            {{0, 14, 37, 26}, {326, 282, 329}, {0, 0}, {{231, 235}, {231, 253}, {205, 245}}, 0x00, 1},
            {{0, 37, 36, 26}, {282, 283, 329}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 13, 15, 26}, {325, 327, 329}, {0, 0}, {{231, 253}, {231, 235}, {205, 245}}, 0x00, 1},
            {{0, 25, 11, 10}, {328, 323, 322}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
            {{0, 26, 36, 35}, {329, 283, 280}, {0, 0}, {{205, 245}, {231, 253}, {231, 235}}, 0x00, 1},
        },
        .prims06 = {
            {{0, 19, 11, 12}, {295, 287, 288}, {0, 0}},
            {{0, 20, 18, 14}, {296, 294, 290}, {0, 0}},
            {{0, 30, 21, 4}, {320, 313, 302}, {0, 0}},
            {{0, 2, 5, 29}, {300, 303, 319}, {0, 0}},
            {{0, 5, 22, 29}, {303, 314, 319}, {0, 0}},
            {{0, 2, 23, 5}, {300, 315, 303}, {0, 0}},
            {{0, 1, 4, 24}, {299, 302, 316}, {0, 0}},
            {{0, 20, 23, 9}, {312, 315, 307}, {0, 0}},
            {{0, 23, 6, 9}, {315, 304, 307}, {0, 0}},
            {{0, 4, 21, 41}, {302, 313, 269}, {0, 0}},
            {{0, 42, 22, 5}, {274, 314, 303}, {0, 0}},
            {{0, 21, 22, 40}, {313, 314, 252}, {0, 0}},
            {{0, 40, 41, 21}, {252, 269, 313}, {0, 0}},
            {{0, 5, 17, 42}, {303, 309, 274}, {0, 0}},
            {{0, 22, 42, 40}, {314, 274, 252}, {0, 0}},
            {{0, 14, 15, 20}, {290, 291, 296}, {0, 0}},
            {{0, 12, 31, 19}, {288, 297, 295}, {0, 0}},
            {{0, 1, 0, 27}, {299, 298, 317}, {0, 0}},
            {{0, 28, 3, 2}, {318, 301, 300}, {0, 0}},
            {{0, 1, 27, 30}, {299, 317, 320}, {0, 0}},
            {{0, 29, 28, 2}, {319, 318, 300}, {0, 0}},
            {{0, 41, 16, 4}, {269, 308, 302}, {0, 0}},
            {{0, 38, 8, 31}, {275, 306, 321}, {0, 0}},
            {{0, 4, 1, 30}, {302, 299, 320}, {0, 0}},
            {{0, 7, 24, 8}, {305, 316, 306}, {0, 0}},
        },
        .prims07 = {
            {{18, 20, 9, 39}, {276, 307, 312, 310}},
            {{22, 21, 30, 29}, {319, 320, 313, 314}},
            {{20, 17, 5, 23}, {315, 303, 309, 312}},
            {{13, 35, 42, 17}, {293, 274, 265, 289}},
            {{10, 11, 19, 16}, {292, 295, 287, 286}},
            {{12, 33, 38, 31}, {297, 275, 272, 288}},
            {{13, 17, 20, 15}, {291, 296, 293, 289}},
            {{19, 24, 4, 16}, {308, 302, 316, 311}},
            {{14, 18, 39, 37}, {270, 276, 294, 290}},
            {{10, 16, 41, 32}, {268, 269, 292, 286}},
            {{8, 9, 6, 7}, {305, 304, 307, 306}},
            {{0, 3, 28, 27}, {317, 318, 301, 298}},
            {{38, 39, 9, 8}, {306, 307, 276, 275}},
            {{29, 30, 27, 28}, {318, 317, 320, 319}},
            {{19, 31, 8, 24}, {316, 306, 321, 311}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -12894, -894}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 9, .normal_base = 331, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 2,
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
        .group0 = { {{229, 81, 25, 0}, 7}, {
            {-1, 5084, -3450, 0}, {488, 2049, 5772, 0}, {-487, 2051, 5771, 0}, {0, -767, 6096, 0},
            {0, -1661, -5915, 0}, {0, 566, -6118, 0}, {0, 3161, -5268, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 7}, {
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
            {{0, 9, 10, 3}, {86, 87, 334}, {86, 87, 341}, {{145, 248}, {127, 247}, {128, 193}}, 0x00, 2},
            {{0, 6, 7, 0}, {337, 337, 331}, {344, 344, 338}, {{122, 23}, {133, 23}, {128, 0}}, 0x00, 2},
            {{0, 3, 2, 1}, {334, 333, 332}, {341, 340, 339}, {{177, 239}, {174, 162}, {188, 162}}, 0x00, 2},
            {{0, 4, 8, 5}, {335, 336, 336}, {342, 343, 343}, {{128, 199}, {148, 95}, {143, 94}}, 0x00, 2},
        },
        .prims09 = {
            {{5, 8, 7, 6}, {337, 337, 336, 336}, {344, 344, 343, 343}, {{149, 26}, {157, 25}, {148, 95}, {143, 94}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3690, -646}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 18, .normal_base = 345, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 12,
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
        .group0 = { {{229, 81, 25, 0}, 12}, {
            {4374, 4068, 1439, 0}, {5729, -496, 2163, 0}, {1535, 4477, 3918, 0},
            {5141, -3043, 1434, 0}, {3517, -3392, -3725, 0}, {2781, 736, 5429, 0},
            {2758, 3608, -4138, 0}, {4034, -2334, -4004, 0}, {5771, -939, -1889, 0},
            {3034, 1534, -5118, 0}, {2816, -2180, 5007, 0}, {4907, -3376, -1509, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 12}, {
            {4374, 4068, 1439, 0}, {1232, 4278, -4234, 0}, {1520, 5950, 185, 0},
            {-292, -2686, -5518, 0}, {1535, 4477, 3918, 0}, {3517, -3392, -3725, 0},
            {1135, 5323, -2850, 0}, {2758, 3608, -4138, 0}, {1464, 3027, -5142, 0},
            {4034, -2334, -4004, 0}, {-459, -797, -6075, 0}, {3034, 1534, -5118, 0},
        } },
        .group2 = { {{229, 81, 25, 0}, 2}, {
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
            {{0, 14, 10, 15}, {353, 351, 354}, {0, 0}},
            {{0, 6, 27, 24}, {348, 84, 82}, {0, 0}},
            {{0, 17, 6, 14}, {356, 348, 353}, {0, 0}},
            {{0, 6, 4, 14}, {348, 346, 353}, {0, 0}},
            {{0, 8, 5, 0}, {350, 347, 345}, {0, 0}},
            {{0, 17, 7, 25}, {356, 349, 88}, {0, 0}},
            {{0, 14, 12, 7}, {353, 352, 349}, {0, 0}},
            {{0, 15, 12, 14}, {354, 352, 353}, {0, 0}},
            {{0, 16, 8, 4}, {355, 350, 346}, {0, 0}},
            {{0, 0, 4, 8}, {345, 346, 350}, {0, 0}},
            {{0, 14, 7, 17}, {353, 349, 356}, {0, 0}},
            {{0, 16, 4, 6}, {355, 346, 348}, {0, 0}},
            {{0, 24, 16, 6}, {82, 355, 348}, {0, 0}},
            {{0, 25, 27, 17}, {88, 84, 356}, {0, 0}},
            {{0, 27, 6, 17}, {84, 348, 356}, {0, 0}},
        },
        .prims07 = {
            {{16, 28, 22, 8}, {350, 343, 342, 355}},
            {{5, 8, 22, 26}, {344, 343, 350, 347}},
            {{24, 29, 28, 16}, {355, 342, 91, 82}},
            {{10, 14, 4, 0}, {345, 346, 353, 351}},
        },
        .prims12 = {
            {{0, 10, 9, 1}, {364, 363, 358}, {0, 0}, {{70, 154}, {20, 134}, {14, 142}}, 0x00, 2},
            {{0, 18, 3, 23}, {87, 369, 341}, {0, 0}, {{36, 123}, {52, 121}, {33, 92}}, 0x00, 2},
            {{0, 10, 1, 11}, {364, 358, 365}, {0, 0}, {{70, 154}, {14, 142}, {6, 152}}, 0x00, 2},
            {{0, 21, 23, 13}, {340, 341, 370}, {0, 0}, {{179, 163}, {174, 239}, {145, 252}}, 0x00, 2},
            {{0, 7, 3, 18}, {362, 360, 87}, {0, 0}, {{48, 238}, {6, 238}, {1, 254}}, 0x00, 2},
            {{0, 18, 19, 25}, {87, 90, 88}, {0, 0}, {{13, 251}, {16, 255}, {37, 255}}, 0x00, 2},
            {{0, 15, 21, 13}, {368, 340, 367}, {0, 0}, {{64, 192}, {1, 169}, {11, 228}}, 0x00, 2},
            {{0, 15, 10, 21}, {368, 364, 340}, {0, 0}, {{64, 192}, {70, 154}, {1, 169}}, 0x00, 2},
            {{0, 20, 5, 26}, {338, 361, 344}, {0, 0}, {{8, 140}, {59, 157}, {47, 162}}, 0x00, 2},
            {{0, 11, 21, 10}, {365, 340, 364}, {0, 0}, {{6, 151}, {1, 169}, {70, 154}}, 0x00, 2},
            {{0, 25, 7, 18}, {88, 362, 87}, {0, 0}, {{37, 255}, {48, 238}, {13, 251}}, 0x00, 2},
            {{0, 13, 12, 15}, {367, 366, 368}, {0, 0}, {{11, 228}, {54, 228}, {64, 192}}, 0x00, 2},
            {{0, 20, 2, 5}, {338, 359, 361}, {0, 0}, {{8, 140}, {17, 130}, {59, 157}}, 0x00, 2},
            {{0, 13, 23, 3}, {370, 341, 369}, {0, 0}, {{59, 108}, {33, 92}, {52, 121}}, 0x00, 2},
            {{0, 2, 0, 5}, {359, 357, 361}, {0, 0}, {{17, 130}, {75, 131}, {59, 157}}, 0x00, 2},
        },
        .prims13 = {
            {{2, 9, 10, 0}, {357, 364, 363, 359}, {{75, 141}, {70, 154}, {20, 134}, {27, 128}}, 0x00, 2, {0, 0}},
            {{3, 7, 12, 13}, {367, 366, 362, 360}, {{11, 228}, {54, 228}, {48, 238}, {6, 238}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, -532, 192}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 18, .normal_base = 371, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 4, .copy_in_count = 12,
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
        .group0 = { {{229, 81, 25, 0}, 12}, {
            {4374, 4068, -1439, 0}, {5729, -496, -2163, 0}, {1535, 4477, -3918, 0},
            {5141, -3043, -1434, 0}, {3517, -3392, 3725, 0}, {2781, 736, -5429, 0},
            {2758, 3608, 4138, 0}, {4034, -2334, 4004, 0}, {5771, -939, 1889, 0},
            {3034, 1534, 5118, 0}, {2816, -2180, -5007, 0}, {4907, -3376, 1509, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 12}, {
            {4374, 4068, -1439, 0}, {1232, 4278, 4234, 0}, {1520, 5950, -185, 0},
            {-292, -2686, 5518, 0}, {1535, 4477, -3918, 0}, {3517, -3392, 3725, 0},
            {1135, 5323, 2850, 0}, {2758, 3608, 4138, 0}, {1464, 3027, 5142, 0},
            {4034, -2334, 4004, 0}, {-459, -797, 6075, 0}, {3034, 1534, 5118, 0},
        } },
        .group2 = { {{229, 81, 25, 0}, 2}, {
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
            {{0, 15, 10, 14}, {380, 377, 379}, {0, 0}},
            {{0, 24, 27, 6}, {81, 83, 374}, {0, 0}},
            {{0, 14, 6, 17}, {379, 374, 382}, {0, 0}},
            {{0, 14, 4, 6}, {379, 372, 374}, {0, 0}},
            {{0, 0, 5, 8}, {371, 373, 376}, {0, 0}},
            {{0, 25, 7, 17}, {85, 375, 382}, {0, 0}},
            {{0, 7, 12, 14}, {375, 378, 379}, {0, 0}},
            {{0, 14, 12, 15}, {379, 378, 380}, {0, 0}},
            {{0, 4, 8, 16}, {372, 376, 381}, {0, 0}},
            {{0, 8, 4, 0}, {376, 372, 371}, {0, 0}},
            {{0, 17, 7, 14}, {382, 375, 379}, {0, 0}},
            {{0, 6, 4, 16}, {374, 372, 381}, {0, 0}},
            {{0, 6, 16, 24}, {374, 381, 81}, {0, 0}},
            {{0, 17, 27, 25}, {382, 83, 85}, {0, 0}},
            {{0, 17, 6, 27}, {382, 374, 83}, {0, 0}},
        },
        .prims07 = {
            {{16, 8, 22, 28}, {342, 343, 376, 381}},
            {{5, 26, 22, 8}, {376, 343, 344, 373}},
            {{24, 16, 28, 29}, {91, 342, 381, 81}},
            {{10, 0, 4, 14}, {379, 372, 371, 377}},
        },
        .prims12 = {
            {{0, 1, 9, 10}, {384, 389, 390}, {0, 0}, {{14, 142}, {20, 134}, {70, 154}}, 0x00, 2},
            {{0, 23, 3, 18}, {341, 395, 86}, {0, 0}, {{33, 92}, {52, 121}, {36, 123}}, 0x00, 2},
            {{0, 11, 1, 10}, {391, 384, 390}, {0, 0}, {{6, 152}, {14, 142}, {70, 154}}, 0x00, 2},
            {{0, 13, 23, 21}, {396, 341, 339}, {0, 0}, {{198, 251}, {174, 239}, {198, 163}}, 0x00, 2},
            {{0, 18, 3, 7}, {86, 386, 388}, {0, 0}, {{1, 254}, {6, 238}, {48, 238}}, 0x00, 2},
            {{0, 25, 19, 18}, {85, 89, 86}, {0, 0}, {{37, 255}, {16, 255}, {13, 251}}, 0x00, 2},
            {{0, 13, 21, 15}, {393, 339, 394}, {0, 0}, {{11, 228}, {1, 169}, {64, 192}}, 0x00, 2},
            {{0, 21, 10, 15}, {339, 390, 394}, {0, 0}, {{1, 169}, {70, 154}, {64, 192}}, 0x00, 2},
            {{0, 26, 5, 20}, {344, 387, 338}, {0, 0}, {{47, 162}, {59, 157}, {8, 140}}, 0x00, 2},
            {{0, 10, 21, 11}, {390, 339, 391}, {0, 0}, {{70, 154}, {1, 169}, {6, 151}}, 0x00, 2},
            {{0, 18, 7, 25}, {86, 388, 85}, {0, 0}, {{13, 251}, {48, 238}, {37, 255}}, 0x00, 2},
            {{0, 15, 12, 13}, {394, 392, 393}, {0, 0}, {{64, 192}, {54, 228}, {11, 228}}, 0x00, 2},
            {{0, 5, 2, 20}, {387, 385, 338}, {0, 0}, {{59, 157}, {17, 130}, {8, 140}}, 0x00, 2},
            {{0, 3, 23, 13}, {395, 341, 396}, {0, 0}, {{52, 121}, {33, 92}, {59, 108}}, 0x00, 2},
            {{0, 5, 0, 2}, {387, 383, 385}, {0, 0}, {{59, 157}, {75, 131}, {17, 130}}, 0x00, 2},
        },
        .prims13 = {
            {{2, 0, 10, 9}, {389, 390, 383, 385}, {{20, 134}, {70, 154}, {75, 141}, {27, 128}}, 0x00, 2, {0, 0}},
            {{3, 13, 12, 7}, {388, 392, 393, 386}, {{48, 238}, {54, 228}, {11, 228}, {6, 238}}, 0x00, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -532, 192}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 397, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 11,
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
        .group0 = { {{229, 81, 25, 0}, 20}, {
            {0, 3778, -4845, 0}, {5176, 2516, -2151, 0}, {-5155, 2511, -2206, 0},
            {-4059, -1339, 4414, 0}, {-5781, -293, 2061, 0}, {-3114, -1522, 5073, 0},
            {3114, -1522, 5073, 0}, {4946, 3074, -1958, 0}, {-4947, 3069, -1963, 0},
            {-5742, 432, 2142, 0}, {-3640, 392, 4934, 0}, {-5660, -469, 2344, 0},
            {5772, -234, 2092, 0}, {4080, -1290, 4409, 0}, {1, 3756, -4862, 0},
            {5742, 435, 2143, 0}, {4525, -932, 4050, 0}, {-4525, -939, 4049, 0},
            {3645, 396, 4930, 0}, {5655, -429, 2364, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 10}, {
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
            {{0, 25, 12, 21}, {363, 406, 414}, {0, 0}},
            {{0, 19, 10, 26}, {412, 404, 385}, {0, 0}},
            {{0, 29, 11, 12}, {359, 405, 406}, {0, 0}},
            {{0, 23, 7, 17}, {416, 403, 410}, {0, 0}},
            {{0, 3, 5, 15}, {400, 402, 408}, {0, 0}},
            {{0, 28, 24, 20}, {389, 384, 413}, {0, 0}},
            {{0, 26, 28, 19}, {385, 389, 412}, {0, 0}},
            {{0, 17, 16, 23}, {410, 409, 416}, {0, 0}},
            {{0, 15, 4, 3}, {408, 401, 400}, {0, 0}},
            {{0, 13, 32, 34}, {407, 340, 365}, {0, 0}},
            {{0, 12, 25, 29}, {406, 363, 359}, {0, 0}},
            {{0, 33, 31, 22}, {391, 339, 415}, {0, 0}},
            {{0, 34, 27, 21}, {365, 358, 414}, {0, 0}},
            {{0, 20, 24, 33}, {413, 384, 391}, {0, 0}},
            {{0, 20, 19, 28}, {413, 412, 389}, {0, 0}},
            {{0, 33, 22, 20}, {391, 415, 413}, {0, 0}},
            {{0, 21, 13, 34}, {414, 407, 365}, {0, 0}},
            {{0, 21, 27, 25}, {414, 358, 363}, {0, 0}},
        },
        .prims07 = {
            {{0, 8, 9, 1}, {398, 398, 397, 397}},
            {{8, 6, 11, 18}, {420, 418, 418, 420}},
            {{11, 29, 30, 18}, {411, 338, 359, 405}},
            {{10, 18, 30, 26}, {385, 338, 411, 404}},
            {{23, 9, 10, 19}, {424, 421, 421, 424}},
            {{9, 8, 18, 10}, {421, 420, 420, 421}},
            {{0, 2, 6, 8}, {397, 399, 399, 397}},
            {{9, 23, 16, 1}, {398, 409, 416, 398}},
            {{6, 2, 4, 15}, {408, 401, 399, 399}},
            {{20, 7, 23, 19}, {424, 424, 419, 425}},
            {{17, 7, 5, 3}, {400, 402, 403, 410}},
            {{21, 12, 15, 5}, {417, 422, 422, 426}},
            {{13, 22, 31, 32}, {340, 339, 415, 407}},
            {{6, 15, 12, 11}, {418, 422, 422, 418}},
            {{5, 7, 20, 21}, {426, 425, 419, 417}},
            {{13, 21, 20, 22}, {423, 425, 426, 423}},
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
            .vertex_count = 158, .normal_base = 427, .group_count_a = 5, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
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
        .group0 = { {{229, 81, 25, 0}, 7}, {
            {-4457, 2205, 3608, 0}, {-2191, 1127, 5629, 0}, {4457, 2205, 3609, 0},
            {2191, 1127, 5629, 0}, {0, 2591, 5571, 0}, {0, 1540, 5948, 0}, {0, 454, 6127, 0},
        } },
        .group1 = { {{229, 81, 25, 0}, 57}, {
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
        .group2 = { {{229, 81, 25, 0}, 46}, {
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
        .group3 = { {{229, 81, 25, 0}, 40}, {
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
        .group4 = { {{178, 178, 178, 0}, 9}, {
            {1619, -1697, 3358, 0}, {1144, -2717, 2844, 0}, {1146, -676, 3874, 0},
            {-1619, -1697, 3358, 0}, {-1144, -2717, 2844, 0}, {-1146, -676, 3874, 0},
            {0, -252, 4088, 0}, {0, -1846, 3656, 0}, {0, -3139, 2632, 0},
        } },
        .group5 = { {{63, 63, 63, 3}, 34}, {
            {-5497, -1402, -834, 0}, {-2230, -5280, 169, 0}, {-3934, 4104, -752, 0},
            {-2343, -3129, 4196, 0}, {-3350, 2686, 3801, 0}, {-1676, -3708, -4041, 0},
            {-2530, -90, 5145, 0}, {-1681, -922, -5404, 0}, {-2624, 1913, -4726, 0},
            {5497, -1402, -834, 0}, {2230, -5280, 169, 0}, {3934, 4104, -752, 0},
            {2343, -3129, 4196, 0}, {3350, 2686, 3801, 0}, {1676, -3708, -4041, 0},
            {2530, -90, 5145, 0}, {1681, -922, -5404, 0}, {2624, 1913, -4726, 0},
            {4608, 1716, 2950, 0}, {3892, -566, 4173, 0}, {3680, -3026, 3191, 0},
            {3479, -4556, -161, 0}, {2851, -3430, -3604, 0}, {2741, -1162, -4901, 0},
            {3643, 1167, -4272, 0}, {-4952, 2741, -920, 0}, {-4608, 1716, 2950, 0},
            {-3892, -566, 4173, 0}, {-3479, -4556, -161, 0}, {-3680, -3026, 3191, 0},
            {-2851, -3430, -3604, 0}, {-2741, -1162, -4901, 0}, {-3643, 1167, -4272, 0},
            {4952, 2741, -920, 0},
        } },
        .prims04 = {
            {{0, 102, 45, 111}, {583, 579, 584}, {0, 0}, {{237, 255}, {248, 255}, {241, 189}}, 0x00, 3},
            {{0, 45, 15, 111}, {579, 577, 584}, {0, 0}, {{248, 255}, {237, 255}, {242, 189}}, 0x00, 3},
            {{0, 15, 16, 111}, {577, 578, 584}, {0, 0}, {{236, 255}, {248, 255}, {241, 190}}, 0x00, 3},
            {{0, 16, 113, 111}, {578, 585, 584}, {0, 0}, {{237, 255}, {248, 255}, {241, 190}}, 0x00, 3},
            {{0, 111, 98, 102}, {584, 582, 583}, {0, 0}, {{242, 189}, {248, 255}, {237, 255}}, 0x00, 3},
            {{0, 111, 65, 98}, {584, 580, 582}, {0, 0}, {{242, 190}, {237, 255}, {247, 255}}, 0x00, 3},
            {{0, 111, 66, 65}, {584, 581, 580}, {0, 0}, {{241, 189}, {248, 254}, {237, 255}}, 0x00, 3},
            {{0, 111, 113, 66}, {584, 585, 581}, {0, 0}, {{241, 190}, {237, 255}, {248, 254}}, 0x00, 3},
        },
        .prims06 = {
            {{0, 121, 109, 104}, {476, 468, 463}, {0, 0}},
            {{0, 30, 128, 105}, {438, 478, 464}, {0, 0}},
            {{0, 109, 121, 30}, {468, 476, 438}, {0, 0}},
            {{0, 105, 128, 120}, {464, 478, 475}, {0, 0}},
            {{0, 31, 8, 108}, {439, 436, 467}, {0, 0}},
            {{0, 108, 114, 31}, {467, 471, 439}, {0, 0}},
            {{0, 120, 128, 130}, {475, 478, 480}, {0, 0}},
            {{0, 147, 69, 148}, {609, 595, 610}, {0, 0}},
            {{0, 146, 69, 147}, {608, 595, 609}, {0, 0}},
            {{0, 145, 69, 146}, {607, 595, 608}, {0, 0}},
            {{0, 104, 106, 14}, {463, 465, 437}, {0, 0}},
            {{0, 121, 104, 14}, {476, 463, 437}, {0, 0}},
            {{0, 137, 134, 43}, {487, 484, 443}, {0, 0}},
            {{0, 106, 108, 8}, {465, 467, 436}, {0, 0}},
            {{0, 8, 14, 106}, {436, 437, 465}, {0, 0}},
            {{0, 134, 46, 107}, {484, 445, 466}, {0, 0}},
            {{0, 107, 46, 115}, {466, 445, 472}, {0, 0}},
            {{0, 48, 41, 130}, {446, 441, 480}, {0, 0}},
            {{0, 42, 44, 132}, {442, 444, 482}, {0, 0}},
            {{0, 46, 134, 137}, {445, 484, 487}, {0, 0}},
            {{0, 112, 44, 116}, {470, 444, 473}, {0, 0}},
            {{0, 143, 69, 144}, {605, 595, 606}, {0, 0}},
            {{0, 43, 134, 139}, {443, 484, 489}, {0, 0}},
            {{0, 152, 19, 153}, {614, 586, 615}, {0, 0}},
            {{0, 149, 19, 156}, {611, 586, 618}, {0, 0}},
            {{0, 150, 19, 149}, {612, 586, 611}, {0, 0}},
            {{0, 151, 19, 150}, {613, 586, 612}, {0, 0}},
            {{0, 153, 19, 151}, {615, 586, 613}, {0, 0}},
            {{0, 154, 19, 152}, {616, 586, 614}, {0, 0}},
            {{0, 155, 19, 154}, {617, 586, 616}, {0, 0}},
            {{0, 156, 19, 155}, {618, 586, 617}, {0, 0}},
            {{0, 122, 104, 109}, {477, 463, 468}, {0, 0}},
            {{0, 105, 129, 80}, {464, 479, 452}, {0, 0}},
            {{0, 80, 122, 109}, {452, 477, 468}, {0, 0}},
            {{0, 120, 129, 105}, {475, 479, 464}, {0, 0}},
            {{0, 108, 57, 81}, {467, 449, 453}, {0, 0}},
            {{0, 81, 114, 108}, {453, 471, 467}, {0, 0}},
            {{0, 131, 129, 120}, {481, 479, 475}, {0, 0}},
            {{0, 64, 106, 104}, {451, 465, 463}, {0, 0}},
            {{0, 122, 64, 104}, {477, 451, 463}, {0, 0}},
            {{0, 141, 90, 117}, {490, 455, 474}, {0, 0}},
            {{0, 57, 108, 106}, {449, 467, 465}, {0, 0}},
            {{0, 106, 64, 57}, {465, 451, 449}, {0, 0}},
            {{0, 107, 99, 135}, {466, 460, 485}, {0, 0}},
            {{0, 115, 99, 107}, {472, 460, 466}, {0, 0}},
            {{0, 131, 94, 101}, {481, 456, 461}, {0, 0}},
            {{0, 133, 97, 95}, {483, 459, 457}, {0, 0}},
            {{0, 63, 97, 112}, {450, 459, 470}, {0, 0}},
            {{0, 112, 116, 63}, {470, 473, 450}, {0, 0}},
            {{0, 107, 135, 138}, {466, 485, 488}, {0, 0}},
            {{0, 138, 135, 96}, {488, 485, 458}, {0, 0}},
            {{0, 96, 56, 94}, {458, 448, 456}, {0, 0}},
            {{0, 144, 69, 145}, {606, 595, 607}, {0, 0}},
            {{0, 148, 69, 157}, {610, 595, 619}, {0, 0}},
            {{0, 157, 69, 142}, {619, 595, 604}, {0, 0}},
            {{0, 142, 69, 143}, {604, 595, 605}, {0, 0}},
            {{0, 56, 101, 94}, {448, 461, 456}, {0, 0}},
            {{0, 41, 48, 7}, {441, 446, 435}, {0, 0}},
            {{0, 105, 109, 30}, {464, 468, 438}, {0, 0}},
            {{0, 80, 109, 105}, {452, 468, 464}, {0, 0}},
            {{0, 130, 110, 120}, {480, 469, 475}, {0, 0}},
            {{0, 120, 110, 131}, {475, 469, 481}, {0, 0}},
            {{0, 136, 135, 99}, {486, 485, 460}, {0, 0}},
            {{0, 96, 135, 136}, {458, 485, 486}, {0, 0}},
            {{0, 41, 7, 43}, {441, 435, 443}, {0, 0}},
            {{0, 139, 134, 107}, {489, 484, 466}, {0, 0}},
            {{0, 138, 139, 107}, {488, 489, 466}, {0, 0}},
            {{0, 99, 133, 136}, {460, 483, 486}, {0, 0}},
            {{0, 137, 132, 46}, {487, 482, 445}, {0, 0}},
            {{0, 133, 95, 136}, {483, 457, 486}, {0, 0}},
            {{0, 137, 42, 132}, {487, 442, 482}, {0, 0}},
            {{0, 141, 117, 39}, {490, 474, 440}, {0, 0}},
            {{0, 89, 90, 141}, {454, 455, 490}, {0, 0}},
        },
        .prims07 = {
            {{1, 47, 17, 0}, {537, 547, 551, 538}},
            {{2, 29, 48, 130}, {573, 552, 548, 539}},
            {{2, 130, 47, 1}, {538, 551, 573, 539}},
            {{3, 28, 18, 4}, {541, 541, 540, 540}},
            {{4, 18, 7, 5}, {542, 544, 541, 541}},
            {{29, 5, 7, 48}, {552, 544, 542, 548}},
            {{0, 17, 126, 6}, {543, 571, 547, 537}},
            {{3, 6, 126, 28}, {540, 571, 543, 540}},
            {{70, 54, 53, 72}, {447, 447, 447, 447}},
            {{103, 110, 130, 41}, {441, 480, 469, 462}},
            {{102, 115, 46, 45}, {549, 550, 569, 569}},
            {{15, 45, 46, 132}, {575, 550, 549, 545}},
            {{15, 132, 44, 16}, {546, 546, 575, 545}},
            {{113, 16, 44, 112}, {570, 546, 546, 570}},
            {{27, 1, 0, 21}, {434, 434, 434, 434}},
            {{23, 21, 0, 6}, {434, 434, 434, 434}},
            {{25, 23, 6, 3}, {434, 434, 434, 434}},
            {{25, 3, 4, 22}, {434, 434, 434, 434}},
            {{20, 5, 29, 24}, {434, 434, 434, 434}},
            {{24, 29, 2, 26}, {434, 434, 434, 434}},
            {{27, 26, 2, 1}, {434, 434, 434, 434}},
            {{20, 22, 4, 5}, {434, 434, 434, 434}},
            {{50, 49, 67, 100}, {567, 563, 553, 554}},
            {{51, 131, 101, 79}, {564, 568, 574, 555}},
            {{51, 50, 100, 131}, {574, 567, 554, 555}},
            {{52, 53, 68, 78}, {556, 557, 557, 556}},
            {{53, 54, 56, 68}, {557, 560, 558, 557}},
            {{79, 101, 56, 54}, {558, 560, 568, 564}},
            {{49, 55, 127, 67}, {563, 572, 559, 553}},
            {{52, 78, 127, 55}, {559, 572, 556, 556}},
            {{103, 94, 131, 110}, {469, 481, 456, 462}},
            {{102, 98, 99, 115}, {569, 566, 565, 569}},
            {{65, 133, 99, 98}, {565, 566, 576, 561}},
            {{65, 66, 97, 133}, {576, 562, 562, 561}},
            {{113, 112, 97, 66}, {562, 562, 570, 570}},
            {{77, 71, 49, 50}, {447, 447, 447, 447}},
            {{73, 55, 49, 71}, {447, 447, 447, 447}},
            {{75, 52, 55, 73}, {447, 447, 447, 447}},
            {{75, 72, 53, 52}, {447, 447, 447, 447}},
            {{74, 79, 54, 70}, {447, 447, 447, 447}},
            {{76, 51, 79, 74}, {447, 447, 447, 447}},
            {{76, 77, 50, 51}, {447, 447, 447, 447}},
            {{150, 149, 21, 23}, {590, 588, 611, 612}},
            {{151, 150, 23, 25}, {592, 590, 612, 613}},
            {{153, 151, 25, 22}, {589, 592, 613, 615}},
            {{152, 153, 22, 20}, {587, 589, 615, 614}},
            {{154, 152, 20, 24}, {591, 587, 614, 616}},
            {{154, 24, 26, 155}, {617, 593, 591, 616}},
            {{155, 26, 27, 156}, {618, 594, 593, 617}},
            {{156, 27, 21, 149}, {611, 588, 594, 618}},
            {{144, 72, 75, 143}, {605, 601, 598, 606}},
            {{143, 75, 73, 142}, {604, 599, 601, 605}},
            {{145, 70, 72, 144}, {606, 598, 596, 607}},
            {{146, 74, 70, 145}, {607, 596, 600, 608}},
            {{146, 147, 76, 74}, {600, 602, 609, 608}},
            {{147, 148, 77, 76}, {602, 603, 610, 609}},
            {{142, 73, 71, 157}, {619, 597, 599, 604}},
            {{148, 157, 71, 77}, {603, 597, 619, 610}},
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
            {{0, 39, 124, 31}, {504, 527, 502}, {0, 0}, {{145, 128}, {156, 113}, {153, 64}}, 0x00, 0},
            {{0, 128, 30, 32}, {531, 501, 503}, {0, 0}, {{246, 87}, {235, 32}, {211, 23}}, 0x00, 0},
            {{0, 8, 31, 32}, {492, 502, 503}, {0, 0}, {{169, 24}, {153, 64}, {201, 19}}, 0x00, 0},
            {{0, 32, 121, 14}, {503, 525, 497}, {0, 0}, {{202, 19}, {254, 0}, {149, 1}}, 0x00, 0},
            {{0, 9, 32, 31}, {493, 503, 502}, {0, 0}, {{203, 76}, {202, 19}, {153, 64}}, 0x00, 0},
            {{0, 121, 32, 30}, {525, 503, 501}, {0, 0}, {{254, 1}, {202, 19}, {241, 30}}, 0x00, 0},
            {{0, 128, 47, 130}, {531, 507, 533}, {0, 0}, {{246, 87}, {237, 127}, {248, 153}}, 0x00, 0},
            {{0, 31, 124, 13}, {502, 527, 496}, {0, 0}, {{153, 64}, {156, 113}, {173, 107}}, 0x00, 0},
            {{0, 39, 123, 141}, {428, 432, 433}, {0, 0}, {{5, 128}, {39, 100}, {39, 139}}, 0x00, 0},
            {{0, 18, 28, 10}, {499, 500, 494}, {0, 0}, {{203, 191}, {191, 162}, {185, 186}}, 0x00, 0},
            {{0, 10, 42, 137}, {494, 505, 536}, {0, 0}, {{231, 59}, {230, 31}, {240, 51}}, 0x00, 0},
            {{0, 7, 18, 43}, {491, 499, 506}, {0, 0}, {{208, 13}, {211, 38}, {212, 7}}, 0x00, 0},
            {{0, 12, 17, 9}, {495, 498, 493}, {0, 0}, {{189, 115}, {215, 116}, {203, 76}}, 0x00, 0},
            {{0, 129, 58, 82}, {532, 510, 520}, {0, 0}, {{246, 88}, {203, 76}, {212, 23}}, 0x00, 0},
            {{0, 13, 12, 9}, {496, 495, 493}, {0, 0}, {{173, 107}, {189, 115}, {203, 76}}, 0x00, 0},
            {{0, 12, 126, 17}, {495, 529, 498}, {0, 0}, {{189, 115}, {195, 131}, {215, 116}}, 0x00, 0},
            {{0, 32, 9, 128}, {503, 493, 531}, {0, 0}, {{211, 23}, {203, 76}, {246, 87}}, 0x00, 0},
            {{0, 81, 125, 89}, {519, 528, 521}, {0, 0}, {{153, 64}, {156, 113}, {145, 128}}, 0x00, 0},
            {{0, 82, 80, 129}, {520, 518, 532}, {0, 0}, {{211, 23}, {235, 31}, {246, 88}}, 0x00, 0},
            {{0, 82, 81, 57}, {520, 519, 509}, {0, 0}, {{202, 19}, {153, 64}, {170, 24}}, 0x00, 0},
            {{0, 82, 57, 64}, {520, 509, 514}, {0, 0}, {{202, 19}, {170, 24}, {148, 0}}, 0x00, 0},
            {{0, 81, 82, 58}, {519, 520, 510}, {0, 0}, {{153, 64}, {202, 19}, {203, 76}}, 0x00, 0},
            {{0, 80, 82, 122}, {518, 520, 526}, {0, 0}, {{241, 30}, {202, 19}, {254, 0}}, 0x00, 0},
            {{0, 131, 100, 129}, {534, 524, 532}, {0, 0}, {{248, 154}, {236, 127}, {246, 87}}, 0x00, 0},
            {{0, 62, 125, 81}, {513, 528, 519}, {0, 0}, {{173, 107}, {156, 113}, {153, 64}}, 0x00, 0},
            {{0, 141, 123, 89}, {433, 432, 430}, {0, 0}, {{37, 117}, {39, 100}, {74, 128}}, 0x00, 0},
            {{0, 59, 78, 68}, {511, 517, 516}, {0, 0}, {{231, 59}, {217, 65}, {211, 38}}, 0x00, 0},
            {{0, 136, 95, 59}, {535, 522, 511}, {0, 0}, {{230, 31}, {240, 51}, {231, 59}}, 0x00, 0},
            {{0, 96, 68, 56}, {523, 516, 508}, {0, 0}, {{212, 7}, {211, 38}, {208, 13}}, 0x00, 0},
            {{0, 58, 67, 61}, {510, 515, 512}, {0, 0}, {{203, 76}, {215, 116}, {189, 115}}, 0x00, 0},
            {{0, 58, 61, 62}, {510, 512, 513}, {0, 0}, {{203, 76}, {189, 115}, {173, 107}}, 0x00, 0},
            {{0, 67, 127, 61}, {515, 530, 512}, {0, 0}, {{215, 116}, {195, 131}, {189, 115}}, 0x00, 0},
            {{0, 9, 31, 13}, {493, 502, 496}, {0, 0}, {{203, 76}, {153, 64}, {173, 107}}, 0x00, 0},
            {{0, 64, 122, 82}, {514, 526, 520}, {0, 0}, {{148, 0}, {254, 0}, {202, 19}}, 0x00, 0},
            {{0, 14, 8, 32}, {497, 492, 503}, {0, 0}, {{148, 0}, {170, 24}, {202, 19}}, 0x00, 0},
            {{0, 62, 81, 58}, {513, 519, 510}, {0, 0}, {{173, 107}, {153, 64}, {203, 76}}, 0x00, 0},
            {{0, 137, 43, 18}, {536, 506, 499}, {0, 0}, {{230, 31}, {212, 7}, {211, 38}}, 0x00, 0},
            {{0, 68, 96, 136}, {516, 523, 535}, {0, 0}, {{211, 38}, {212, 7}, {230, 31}}, 0x00, 0},
            {{0, 59, 68, 136}, {511, 516, 535}, {0, 0}, {{231, 59}, {211, 38}, {230, 31}}, 0x00, 0},
            {{0, 137, 18, 10}, {536, 499, 494}, {0, 0}, {{230, 31}, {231, 59}, {211, 38}}, 0x00, 0},
        },
        .prims13 = {
            {{123, 39, 31, 114}, {431, 427, 428, 432}, {{34, 33}, {0, 41}, {3, 115}, {33, 87}}, 0x00, 0, {0, 0}},
            {{17, 47, 128, 9}, {493, 531, 507, 498}, {{203, 76}, {246, 87}, {237, 127}, {215, 116}}, 0x00, 0, {0, 0}},
            {{67, 58, 129, 100}, {524, 532, 510, 515}, {{237, 127}, {246, 88}, {203, 76}, {215, 116}}, 0x00, 0, {0, 0}},
            {{123, 114, 81, 89}, {430, 429, 431, 432}, {{64, 115}, {67, 41}, {34, 33}, {33, 87}}, 0x00, 0, {0, 0}},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2363, 1285}, 0},
    },
    /* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 49, .normal_base = 620, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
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
        .group0 = { {{229, 81, 0, 0}, 34}, {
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
            {{0, 0, 33, 29}, {654, 668, 664}, {0, 0}},
            {{0, 1, 33, 0}, {655, 668, 654}, {0, 0}},
            {{0, 29, 30, 0}, {664, 665, 654}, {0, 0}},
            {{0, 0, 38, 35}, {654, 673, 670}, {0, 0}},
            {{0, 30, 38, 0}, {665, 673, 654}, {0, 0}},
            {{0, 1, 0, 35}, {655, 654, 670}, {0, 0}},
            {{0, 47, 37, 2}, {652, 643, 621}, {0, 0}},
            {{0, 6, 38, 47}, {624, 644, 652}, {0, 0}},
            {{0, 39, 36, 9}, {645, 642, 626}, {0, 0}},
            {{0, 6, 35, 38}, {624, 641, 644}, {0, 0}},
            {{0, 40, 35, 6}, {646, 641, 624}, {0, 0}},
            {{0, 10, 34, 9}, {659, 669, 658}, {0, 0}},
            {{0, 32, 34, 10}, {667, 669, 659}, {0, 0}},
            {{0, 10, 36, 37}, {659, 671, 672}, {0, 0}},
            {{0, 31, 32, 10}, {666, 667, 659}, {0, 0}},
            {{0, 9, 36, 10}, {658, 671, 659}, {0, 0}},
            {{0, 37, 31, 10}, {672, 666, 659}, {0, 0}},
            {{0, 36, 2, 37}, {642, 621, 643}, {0, 0}},
            {{0, 39, 11, 2}, {645, 627, 621}, {0, 0}},
            {{0, 9, 34, 13}, {626, 640, 629}, {0, 0}},
            {{0, 32, 48, 42}, {638, 653, 648}, {0, 0}},
            {{0, 42, 34, 32}, {648, 640, 638}, {0, 0}},
            {{0, 13, 34, 42}, {629, 640, 648}, {0, 0}},
            {{0, 16, 15, 11}, {631, 630, 627}, {0, 0}},
            {{0, 43, 16, 11}, {649, 631, 627}, {0, 0}},
            {{0, 12, 41, 4}, {628, 647, 623}, {0, 0}},
            {{0, 29, 33, 4}, {635, 639, 623}, {0, 0}},
            {{0, 17, 7, 18}, {632, 625, 633}, {0, 0}},
            {{0, 44, 7, 17}, {650, 625, 632}, {0, 0}},
            {{0, 46, 48, 32}, {651, 653, 638}, {0, 0}},
            {{0, 12, 33, 1}, {628, 639, 620}, {0, 0}},
            {{0, 42, 48, 20}, {648, 653, 634}, {0, 0}},
            {{0, 41, 42, 20}, {647, 648, 634}, {0, 0}},
            {{0, 4, 41, 20}, {623, 647, 634}, {0, 0}},
            {{0, 4, 20, 48}, {623, 634, 653}, {0, 0}},
            {{0, 42, 41, 13}, {648, 647, 629}, {0, 0}},
            {{0, 12, 13, 41}, {628, 629, 647}, {0, 0}},
            {{0, 46, 30, 29}, {651, 636, 635}, {0, 0}},
            {{0, 40, 1, 35}, {646, 620, 641}, {0, 0}},
            {{0, 40, 7, 44}, {646, 625, 650}, {0, 0}},
            {{0, 47, 3, 6}, {652, 622, 624}, {0, 0}},
            {{0, 2, 3, 47}, {621, 622, 652}, {0, 0}},
            {{0, 29, 48, 46}, {635, 653, 651}, {0, 0}},
            {{0, 32, 31, 46}, {638, 637, 651}, {0, 0}},
            {{0, 6, 7, 40}, {624, 625, 646}, {0, 0}},
            {{0, 2, 36, 39}, {621, 642, 645}, {0, 0}},
            {{0, 43, 11, 39}, {649, 627, 645}, {0, 0}},
            {{0, 4, 33, 12}, {623, 639, 628}, {0, 0}},
            {{0, 4, 48, 29}, {623, 653, 635}, {0, 0}},
        },
        .prims07 = {
            {{31, 37, 47, 46}, {651, 652, 643, 637}},
            {{23, 8, 22, 28}, {663, 663, 657, 657}},
            {{30, 46, 47, 38}, {644, 652, 651, 636}},
            {{12, 44, 43, 13}, {629, 649, 650, 628}},
            {{26, 27, 5, 14}, {660, 656, 656, 660}},
            {{24, 19, 8, 23}, {657, 657, 661, 661}},
            {{17, 16, 43, 44}, {650, 649, 631, 632}},
            {{27, 28, 22, 5}, {656, 663, 663, 656}},
            {{25, 21, 19, 24}, {661, 661, 662, 662}},
            {{25, 26, 14, 21}, {662, 660, 660, 662}},
            {{15, 16, 17, 18}, {633, 632, 631, 630}},
            {{13, 43, 39, 9}, {626, 645, 649, 629}},
            {{12, 1, 40, 44}, {650, 646, 620, 628}},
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
            .vertex_count = 31, .normal_base = 674, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
        .group0 = { {{229, 81, 25, 0}, 9}, {
            {3600, 2332, -4398, 0}, {2452, 2468, 5064, 0}, {5762, 2061, 544, 0},
            {3270, 310, -5192, 0}, {3248, 313, 5206, 0}, {6139, 241, 14, 0}, {2901, 3074, -4459, 0},
            {2845, 3031, 4524, 0}, {5490, 2759, 35, 0},
        } },
        .group1 = { {{229, 81, 0, 0}, 28}, {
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
            {{15, 9, 10, 16}, {697, 692, 691, 696}},
            {{14, 8, 9, 15}, {696, 691, 690, 695}},
            {{14, 12, 6, 8}, {690, 688, 693, 695}},
            {{13, 7, 6, 12}, {693, 688, 689, 694}},
            {{3, 4, 10, 9}, {691, 692, 687, 686}},
            {{3, 9, 8, 2}, {685, 690, 691, 686}},
            {{0, 2, 8, 6}, {688, 690, 685, 683}},
            {{0, 6, 7, 1}, {684, 689, 688, 683}},
            {{17, 13, 21, 24}, {704, 701, 694, 698}},
            {{13, 12, 22, 21}, {701, 702, 693, 694}},
            {{17, 24, 23, 16}, {697, 703, 704, 698}},
            {{16, 23, 19, 15}, {696, 699, 703, 697}},
            {{14, 15, 19, 20}, {700, 699, 696, 695}},
            {{14, 20, 22, 12}, {693, 702, 700, 695}},
            {{28, 20, 19, 29}, {709, 699, 700, 708}},
            {{29, 19, 23, 30}, {710, 703, 699, 709}},
            {{25, 30, 23, 24}, {704, 703, 710, 705}},
            {{25, 24, 21, 26}, {706, 701, 704, 705}},
            {{26, 21, 22, 27}, {707, 702, 701, 706}},
            {{28, 27, 22, 20}, {700, 702, 707, 708}},
        },
        .prims13 = {
            {{11, 7, 13, 17}, {682, 680, 677, 679}, {{107, 232}, {147, 236}, {153, 128}, {107, 128}}, 0x00, 1, {0, 0}},
            {{17, 16, 10, 11}, {679, 678, 681, 682}, {{107, 128}, {64, 128}, {64, 235}, {107, 232}}, 0x00, 1, {0, 0}},
            {{1, 7, 11, 5}, {676, 679, 677, 674}, {{107, 11}, {107, 128}, {153, 128}, {141, 8}}, 0x00, 1, {0, 0}},
            {{4, 5, 11, 10}, {678, 679, 676, 675}, {{62, 128}, {107, 128}, {107, 11}, {72, 9}}, 0x00, 1, {0, 0}},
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
            .vertex_count = 44, .normal_base = 711, .group_count_a = 0, .group_count_b = 5, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 43, 5, 19}, {733, 716, 725}, {0, 0}},
            {{0, 31, 13, 6}, {729, 721, 717}, {0, 0}},
            {{0, 17, 15, 34}, {723, 722, 732}, {0, 0}},
            {{0, 15, 4, 30}, {722, 715, 728}, {0, 0}},
            {{0, 5, 31, 32}, {716, 729, 730}, {0, 0}},
            {{0, 20, 7, 15}, {726, 718, 722}, {0, 0}},
            {{0, 13, 5, 1}, {721, 716, 712}, {0, 0}},
            {{0, 12, 3, 11}, {720, 714, 719}, {0, 0}},
            {{0, 11, 0, 7}, {719, 711, 718}, {0, 0}},
            {{0, 43, 1, 5}, {733, 712, 716}, {0, 0}},
            {{0, 15, 0, 4}, {722, 711, 715}, {0, 0}},
            {{0, 0, 15, 7}, {711, 722, 718}, {0, 0}},
            {{0, 2, 33, 4}, {713, 731, 715}, {0, 0}},
            {{0, 20, 12, 7}, {726, 720, 718}, {0, 0}},
            {{0, 33, 30, 4}, {731, 728, 715}, {0, 0}},
            {{0, 19, 2, 43}, {725, 713, 733}, {0, 0}},
            {{0, 32, 19, 5}, {730, 725, 716}, {0, 0}},
            {{0, 13, 11, 3}, {721, 719, 714}, {0, 0}},
            {{0, 4, 43, 2}, {715, 733, 713}, {0, 0}},
            {{0, 31, 5, 13}, {729, 716, 721}, {0, 0}},
            {{0, 20, 15, 17}, {726, 722, 723}, {0, 0}},
            {{0, 29, 31, 6}, {727, 729, 717}, {0, 0}},
            {{0, 15, 30, 34}, {722, 728, 732}, {0, 0}},
            {{0, 3, 6, 13}, {714, 717, 721}, {0, 0}},
            {{0, 11, 7, 12}, {719, 718, 720}, {0, 0}},
            {{0, 17, 18, 20}, {723, 724, 726}, {0, 0}},
        },
        .prims07 = {
            {{8, 10, 12, 20}, {736, 736, 736, 736}},
            {{10, 8, 9, 16}, {751, 751, 751, 751}},
            {{8, 20, 6, 9}, {758, 758, 758, 758}},
            {{18, 29, 6, 20}, {726, 717, 727, 724}},
            {{9, 6, 3, 16}, {735, 735, 735, 735}},
            {{10, 16, 3, 12}, {757, 757, 759, 759}},
            {{22, 21, 23, 24}, {752, 752, 752, 752}},
            {{28, 27, 25, 26}, {753, 753, 753, 753}},
            {{28, 29, 34, 27}, {761, 761, 761, 761}},
            {{25, 27, 34, 30}, {743, 747, 740, 740}},
            {{26, 25, 30, 31}, {765, 765, 765, 765}},
            {{22, 24, 29, 18}, {738, 742, 738, 738}},
            {{24, 23, 34, 29}, {764, 764, 764, 764}},
            {{23, 21, 17, 34}, {747, 737, 737, 737}},
            {{22, 18, 17, 21}, {760, 760, 760, 760}},
            {{28, 26, 31, 29}, {742, 744, 741, 741}},
            {{35, 37, 38, 36}, {754, 754, 754, 754}},
            {{42, 41, 39, 40}, {755, 755, 755, 755}},
            {{35, 36, 33, 32}, {766, 766, 766, 766}},
            {{37, 31, 30, 38}, {762, 762, 762, 762}},
            {{35, 32, 31, 37}, {748, 744, 745, 748}},
            {{38, 30, 33, 36}, {749, 746, 743, 749}},
            {{39, 32, 33, 40}, {763, 763, 763, 763}},
            {{39, 41, 19, 32}, {745, 739, 739, 739}},
            {{40, 33, 2, 42}, {750, 734, 746, 750}},
            {{41, 42, 2, 19}, {756, 756, 756, 756}},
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
            .vertex_count = 49, .normal_base = 767, .group_count_a = 1, .group_count_b = 1, .copy_out_count = 6, .copy_in_count = 0,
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
        .group0 = { {{229, 81, 0, 0}, 34}, {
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
            {{0, 29, 33, 0}, {811, 815, 801}, {0, 0}},
            {{0, 0, 33, 1}, {801, 815, 802}, {0, 0}},
            {{0, 0, 30, 29}, {801, 812, 811}, {0, 0}},
            {{0, 35, 38, 0}, {817, 820, 801}, {0, 0}},
            {{0, 0, 38, 30}, {801, 820, 812}, {0, 0}},
            {{0, 35, 0, 1}, {817, 801, 802}, {0, 0}},
            {{0, 2, 37, 47}, {768, 790, 799}, {0, 0}},
            {{0, 47, 38, 6}, {799, 791, 771}, {0, 0}},
            {{0, 9, 36, 39}, {773, 789, 792}, {0, 0}},
            {{0, 38, 35, 6}, {791, 788, 771}, {0, 0}},
            {{0, 6, 35, 40}, {771, 788, 793}, {0, 0}},
            {{0, 9, 34, 10}, {805, 816, 806}, {0, 0}},
            {{0, 10, 34, 32}, {806, 816, 814}, {0, 0}},
            {{0, 37, 36, 10}, {819, 818, 806}, {0, 0}},
            {{0, 10, 32, 31}, {806, 814, 813}, {0, 0}},
            {{0, 10, 36, 9}, {806, 818, 805}, {0, 0}},
            {{0, 10, 31, 37}, {806, 813, 819}, {0, 0}},
            {{0, 37, 2, 36}, {790, 768, 789}, {0, 0}},
            {{0, 2, 11, 39}, {768, 774, 792}, {0, 0}},
            {{0, 13, 34, 9}, {776, 787, 773}, {0, 0}},
            {{0, 42, 48, 32}, {795, 800, 785}, {0, 0}},
            {{0, 32, 34, 42}, {785, 787, 795}, {0, 0}},
            {{0, 42, 34, 13}, {795, 787, 776}, {0, 0}},
            {{0, 11, 15, 16}, {774, 777, 778}, {0, 0}},
            {{0, 11, 16, 43}, {774, 778, 796}, {0, 0}},
            {{0, 4, 41, 12}, {770, 794, 775}, {0, 0}},
            {{0, 4, 33, 29}, {770, 786, 782}, {0, 0}},
            {{0, 18, 7, 17}, {780, 772, 779}, {0, 0}},
            {{0, 17, 7, 44}, {779, 772, 797}, {0, 0}},
            {{0, 32, 48, 46}, {785, 800, 798}, {0, 0}},
            {{0, 1, 33, 12}, {767, 786, 775}, {0, 0}},
            {{0, 20, 48, 42}, {781, 800, 795}, {0, 0}},
            {{0, 20, 42, 41}, {781, 795, 794}, {0, 0}},
            {{0, 20, 41, 4}, {781, 794, 770}, {0, 0}},
            {{0, 48, 20, 4}, {800, 781, 770}, {0, 0}},
            {{0, 13, 41, 42}, {776, 794, 795}, {0, 0}},
            {{0, 41, 13, 12}, {794, 776, 775}, {0, 0}},
            {{0, 29, 30, 46}, {782, 783, 798}, {0, 0}},
            {{0, 35, 1, 40}, {788, 767, 793}, {0, 0}},
            {{0, 44, 7, 40}, {797, 772, 793}, {0, 0}},
            {{0, 6, 3, 47}, {771, 769, 799}, {0, 0}},
            {{0, 47, 3, 2}, {799, 769, 768}, {0, 0}},
            {{0, 46, 48, 29}, {798, 800, 782}, {0, 0}},
            {{0, 46, 31, 32}, {798, 784, 785}, {0, 0}},
            {{0, 40, 7, 6}, {793, 772, 771}, {0, 0}},
            {{0, 39, 36, 2}, {792, 789, 768}, {0, 0}},
            {{0, 39, 11, 43}, {792, 774, 796}, {0, 0}},
            {{0, 12, 33, 4}, {775, 786, 770}, {0, 0}},
            {{0, 29, 48, 4}, {782, 800, 770}, {0, 0}},
        },
        .prims07 = {
            {{31, 46, 47, 37}, {790, 799, 798, 784}},
            {{23, 28, 22, 8}, {804, 810, 810, 804}},
            {{30, 38, 47, 46}, {798, 799, 791, 783}},
            {{12, 13, 43, 44}, {797, 796, 776, 775}},
            {{26, 14, 5, 27}, {803, 803, 807, 807}},
            {{24, 23, 8, 19}, {808, 804, 804, 808}},
            {{17, 44, 43, 16}, {778, 796, 797, 779}},
            {{27, 5, 22, 28}, {810, 810, 803, 803}},
            {{25, 24, 19, 21}, {809, 808, 808, 809}},
            {{25, 21, 14, 26}, {807, 807, 809, 809}},
            {{18, 17, 16, 15}, {777, 778, 779, 780}},
            {{13, 9, 39, 43}, {796, 792, 773, 776}},
            {{12, 44, 40, 1}, {767, 793, 797, 775}},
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
            .vertex_count = 31, .normal_base = 821, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
        .group0 = { {{229, 81, 25, 0}, 9}, {
            {3600, 2332, 4399, 0}, {2452, 2468, -5064, 0}, {5762, 2061, -544, 0},
            {3270, 310, 5192, 0}, {3248, 313, -5206, 0}, {6139, 241, -14, 0}, {2901, 3074, 4459, 0},
            {2845, 3031, -4524, 0}, {5490, 2759, -35, 0},
        } },
        .group1 = { {{229, 81, 0, 0}, 28}, {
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
            {{15, 16, 10, 9}, {838, 839, 844, 843}},
            {{14, 15, 9, 8}, {837, 838, 843, 842}},
            {{14, 8, 6, 12}, {840, 835, 837, 842}},
            {{13, 12, 6, 7}, {836, 835, 840, 841}},
            {{3, 9, 10, 4}, {834, 839, 838, 833}},
            {{3, 2, 8, 9}, {838, 837, 832, 833}},
            {{0, 6, 8, 2}, {832, 837, 835, 830}},
            {{0, 1, 7, 6}, {835, 836, 831, 830}},
            {{17, 24, 21, 13}, {841, 848, 851, 845}},
            {{13, 21, 22, 12}, {840, 849, 848, 841}},
            {{17, 16, 23, 24}, {851, 850, 844, 845}},
            {{16, 15, 19, 23}, {850, 846, 843, 844}},
            {{14, 20, 19, 15}, {843, 846, 847, 842}},
            {{14, 12, 22, 20}, {847, 849, 840, 842}},
            {{28, 29, 19, 20}, {847, 846, 856, 855}},
            {{29, 30, 23, 19}, {846, 850, 857, 856}},
            {{25, 24, 23, 30}, {857, 850, 851, 852}},
            {{25, 26, 21, 24}, {851, 848, 853, 852}},
            {{26, 27, 22, 21}, {848, 849, 854, 853}},
            {{28, 20, 22, 27}, {854, 849, 847, 855}},
        },
        .prims13 = {
            {{11, 17, 13, 7}, {824, 827, 829, 826}, {{62, 128}, {64, 235}, {107, 232}, {107, 128}}, 0x00, 1, {0, 0}},
            {{17, 11, 10, 16}, {828, 825, 826, 829}, {{151, 232}, {152, 128}, {107, 128}, {107, 232}}, 0x00, 1, {0, 0}},
            {{1, 5, 11, 7}, {824, 826, 823, 821}, {{62, 128}, {107, 128}, {107, 11}, {72, 9}}, 0x00, 1, {0, 0}},
            {{4, 10, 11, 5}, {823, 826, 825, 822}, {{107, 11}, {107, 128}, {153, 128}, {141, 10}}, 0x00, 1, {0, 0}},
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
            .vertex_count = 44, .normal_base = 858, .group_count_a = 0, .group_count_b = 5, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 19, 5, 43}, {872, 863, 880}, {0, 0}},
            {{0, 6, 13, 31}, {864, 868, 876}, {0, 0}},
            {{0, 34, 15, 17}, {879, 869, 870}, {0, 0}},
            {{0, 30, 4, 15}, {875, 862, 869}, {0, 0}},
            {{0, 32, 31, 5}, {877, 876, 863}, {0, 0}},
            {{0, 15, 7, 20}, {869, 865, 873}, {0, 0}},
            {{0, 1, 5, 13}, {859, 863, 868}, {0, 0}},
            {{0, 11, 3, 12}, {866, 861, 867}, {0, 0}},
            {{0, 7, 0, 11}, {865, 858, 866}, {0, 0}},
            {{0, 5, 1, 43}, {863, 859, 880}, {0, 0}},
            {{0, 4, 0, 15}, {862, 858, 869}, {0, 0}},
            {{0, 7, 15, 0}, {865, 869, 858}, {0, 0}},
            {{0, 4, 33, 2}, {862, 878, 860}, {0, 0}},
            {{0, 7, 12, 20}, {865, 867, 873}, {0, 0}},
            {{0, 4, 30, 33}, {862, 875, 878}, {0, 0}},
            {{0, 43, 2, 19}, {880, 860, 872}, {0, 0}},
            {{0, 5, 19, 32}, {863, 872, 877}, {0, 0}},
            {{0, 3, 11, 13}, {861, 866, 868}, {0, 0}},
            {{0, 2, 43, 4}, {860, 880, 862}, {0, 0}},
            {{0, 13, 5, 31}, {868, 863, 876}, {0, 0}},
            {{0, 17, 15, 20}, {870, 869, 873}, {0, 0}},
            {{0, 6, 31, 29}, {864, 876, 874}, {0, 0}},
            {{0, 34, 30, 15}, {879, 875, 869}, {0, 0}},
            {{0, 13, 6, 3}, {868, 864, 861}, {0, 0}},
            {{0, 12, 7, 11}, {867, 865, 866}, {0, 0}},
            {{0, 20, 18, 17}, {873, 871, 870}, {0, 0}},
        },
        .prims07 = {
            {{8, 20, 12, 10}, {883, 883, 883, 883}},
            {{10, 16, 9, 8}, {898, 898, 898, 898}},
            {{8, 9, 6, 20}, {905, 905, 905, 905}},
            {{18, 20, 6, 29}, {874, 864, 873, 871}},
            {{9, 16, 3, 6}, {882, 882, 882, 882}},
            {{10, 12, 3, 16}, {906, 904, 904, 906}},
            {{22, 24, 23, 21}, {899, 899, 899, 899}},
            {{28, 26, 25, 27}, {900, 900, 900, 900}},
            {{28, 27, 34, 29}, {908, 908, 908, 908}},
            {{25, 30, 34, 27}, {887, 894, 890, 887}},
            {{26, 31, 30, 25}, {912, 912, 912, 912}},
            {{22, 18, 29, 24}, {885, 889, 885, 885}},
            {{24, 29, 34, 23}, {911, 911, 911, 911}},
            {{23, 34, 17, 21}, {884, 884, 894, 884}},
            {{22, 21, 17, 18}, {907, 907, 907, 907}},
            {{28, 29, 31, 26}, {888, 891, 889, 888}},
            {{35, 36, 38, 37}, {901, 901, 901, 901}},
            {{42, 40, 39, 41}, {902, 902, 902, 902}},
            {{35, 32, 33, 36}, {913, 913, 913, 913}},
            {{37, 38, 30, 31}, {909, 909, 909, 909}},
            {{35, 37, 31, 32}, {892, 891, 895, 895}},
            {{38, 36, 33, 30}, {890, 893, 896, 896}},
            {{39, 40, 33, 32}, {910, 910, 910, 910}},
            {{39, 32, 19, 41}, {886, 886, 892, 886}},
            {{40, 42, 2, 33}, {893, 881, 897, 897}},
            {{41, 19, 2, 42}, {903, 903, 903, 903}},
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
            .vertex_count = 41, .normal_base = 914, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 25, 9, 8}, {939, 923, 922}, {0, 0}},
            {{0, 22, 21, 23}, {936, 935, 937}, {0, 0}},
            {{0, 23, 29, 22}, {937, 943, 936}, {0, 0}},
            {{0, 23, 24, 29}, {937, 938, 943}, {0, 0}},
            {{0, 39, 38, 37}, {953, 952, 951}, {0, 0}},
            {{0, 10, 39, 11}, {924, 953, 925}, {0, 0}},
            {{0, 35, 9, 1}, {949, 923, 915}, {0, 0}},
            {{0, 28, 8, 11}, {942, 922, 925}, {0, 0}},
            {{0, 38, 4, 12}, {952, 918, 926}, {0, 0}},
            {{0, 34, 0, 12}, {948, 914, 926}, {0, 0}},
            {{0, 36, 1, 9}, {950, 915, 923}, {0, 0}},
            {{0, 26, 0, 7}, {940, 914, 921}, {0, 0}},
            {{0, 0, 26, 12}, {914, 940, 926}, {0, 0}},
            {{0, 9, 25, 36}, {923, 939, 950}, {0, 0}},
            {{0, 3, 7, 25}, {917, 921, 939}, {0, 0}},
            {{0, 8, 2, 25}, {922, 916, 939}, {0, 0}},
            {{0, 11, 8, 9}, {925, 922, 923}, {0, 0}},
            {{0, 4, 34, 12}, {918, 948, 926}, {0, 0}},
            {{0, 7, 36, 25}, {921, 950, 939}, {0, 0}},
            {{0, 3, 5, 26}, {917, 919, 940}, {0, 0}},
            {{0, 11, 9, 35}, {925, 923, 949}, {0, 0}},
            {{0, 26, 7, 3}, {940, 921, 917}, {0, 0}},
            {{0, 25, 2, 3}, {939, 916, 917}, {0, 0}},
            {{0, 37, 6, 11}, {951, 920, 925}, {0, 0}},
            {{0, 11, 39, 37}, {925, 953, 951}, {0, 0}},
            {{0, 11, 35, 10}, {925, 949, 924}, {0, 0}},
        },
        .prims07 = {
            {{30, 38, 39, 31}, {945, 953, 952, 944}},
            {{14, 6, 5, 13}, {927, 919, 920, 928}},
            {{13, 5, 3, 15}, {929, 917, 919, 927}},
            {{16, 15, 3, 2}, {916, 917, 929, 930}},
            {{33, 30, 31, 32}, {946, 945, 944, 947}},
            {{31, 39, 10, 32}, {946, 924, 953, 945}},
            {{26, 5, 6, 12}, {926, 920, 919, 940}},
            {{28, 16, 2, 8}, {922, 916, 930, 942}},
            {{37, 38, 12, 6}, {920, 926, 952, 951}},
            {{29, 27, 18, 22}, {936, 932, 941, 943}},
            {{30, 33, 4, 38}, {952, 918, 947, 944}},
            {{10, 35, 34, 4}, {918, 948, 949, 924}},
            {{29, 24, 20, 27}, {941, 934, 938, 943}},
            {{24, 23, 19, 20}, {934, 933, 937, 938}},
            {{21, 17, 19, 23}, {937, 933, 931, 935}},
            {{11, 6, 14, 28}, {942, 928, 920, 925}},
            {{22, 18, 17, 21}, {935, 931, 932, 936}},
            {{18, 27, 28, 14}, {928, 942, 941, 932}},
            {{32, 10, 4, 33}, {947, 918, 924, 946}},
            {{27, 20, 16, 28}, {942, 930, 934, 941}},
            {{20, 19, 15, 16}, {930, 929, 933, 934}},
            {{17, 13, 15, 19}, {933, 929, 927, 931}},
            {{18, 14, 13, 17}, {931, 927, 928, 932}},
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
            .vertex_count = 41, .normal_base = 954, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 8, 9, 25}, {962, 963, 979}, {0, 0}},
            {{0, 23, 21, 22}, {977, 975, 976}, {0, 0}},
            {{0, 22, 29, 23}, {976, 983, 977}, {0, 0}},
            {{0, 29, 24, 23}, {983, 978, 977}, {0, 0}},
            {{0, 37, 38, 39}, {991, 992, 993}, {0, 0}},
            {{0, 11, 39, 10}, {965, 993, 964}, {0, 0}},
            {{0, 1, 9, 35}, {955, 963, 989}, {0, 0}},
            {{0, 11, 8, 28}, {965, 962, 982}, {0, 0}},
            {{0, 12, 4, 38}, {966, 958, 992}, {0, 0}},
            {{0, 12, 0, 34}, {966, 954, 988}, {0, 0}},
            {{0, 9, 1, 36}, {963, 955, 990}, {0, 0}},
            {{0, 7, 0, 26}, {961, 954, 980}, {0, 0}},
            {{0, 12, 26, 0}, {966, 980, 954}, {0, 0}},
            {{0, 36, 25, 9}, {990, 979, 963}, {0, 0}},
            {{0, 25, 7, 3}, {979, 961, 957}, {0, 0}},
            {{0, 25, 2, 8}, {979, 956, 962}, {0, 0}},
            {{0, 9, 8, 11}, {963, 962, 965}, {0, 0}},
            {{0, 12, 34, 4}, {966, 988, 958}, {0, 0}},
            {{0, 25, 36, 7}, {979, 990, 961}, {0, 0}},
            {{0, 26, 5, 3}, {980, 959, 957}, {0, 0}},
            {{0, 35, 9, 11}, {989, 963, 965}, {0, 0}},
            {{0, 3, 7, 26}, {957, 961, 980}, {0, 0}},
            {{0, 3, 2, 25}, {957, 956, 979}, {0, 0}},
            {{0, 11, 6, 37}, {965, 960, 991}, {0, 0}},
            {{0, 37, 39, 11}, {991, 993, 965}, {0, 0}},
            {{0, 10, 35, 11}, {964, 989, 965}, {0, 0}},
        },
        .prims07 = {
            {{30, 31, 39, 38}, {992, 993, 985, 984}},
            {{14, 13, 5, 6}, {960, 959, 967, 968}},
            {{13, 15, 3, 5}, {959, 957, 969, 967}},
            {{16, 2, 3, 15}, {969, 957, 956, 970}},
            {{33, 32, 31, 30}, {984, 985, 986, 987}},
            {{31, 32, 10, 39}, {993, 964, 986, 985}},
            {{26, 12, 6, 5}, {959, 960, 966, 980}},
            {{28, 8, 2, 16}, {970, 956, 962, 982}},
            {{37, 6, 12, 38}, {992, 966, 960, 991}},
            {{29, 22, 18, 27}, {981, 972, 976, 983}},
            {{30, 38, 4, 33}, {987, 958, 992, 984}},
            {{10, 4, 34, 35}, {989, 988, 958, 964}},
            {{29, 27, 20, 24}, {978, 974, 981, 983}},
            {{24, 20, 19, 23}, {977, 973, 974, 978}},
            {{21, 23, 19, 17}, {971, 973, 977, 975}},
            {{6, 11, 28, 14}, {968, 982, 965, 960}},
            {{22, 21, 17, 18}, {972, 971, 975, 976}},
            {{18, 14, 28, 27}, {981, 982, 968, 972}},
            {{32, 33, 4, 10}, {964, 958, 987, 986}},
            {{27, 28, 16, 20}, {974, 970, 982, 981}},
            {{20, 16, 15, 19}, {973, 969, 970, 974}},
            {{17, 19, 15, 13}, {967, 969, 973, 971}},
            {{18, 17, 13, 14}, {968, 967, 971, 972}},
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
            .vertex_count = 55, .normal_base = 994, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 16, 5, 35}, {1009, 999, 1028}, {0, 0}},
            {{0, 51, 13, 6}, {1044, 1007, 1000}, {0, 0}},
            {{0, 33, 17, 54}, {1026, 1010, 1047}, {0, 0}},
            {{0, 17, 4, 50}, {1010, 998, 1043}, {0, 0}},
            {{0, 36, 7, 17}, {1029, 1001, 1010}, {0, 0}},
            {{0, 13, 5, 1}, {1007, 999, 995}, {0, 0}},
            {{0, 16, 2, 53}, {1009, 996, 1046}, {0, 0}},
            {{0, 12, 3, 11}, {1006, 997, 1005}, {0, 0}},
            {{0, 11, 0, 7}, {1005, 994, 1001}, {0, 0}},
            {{0, 14, 1, 5}, {1008, 995, 999}, {0, 0}},
            {{0, 17, 0, 4}, {1010, 994, 998}, {0, 0}},
            {{0, 0, 17, 7}, {994, 1010, 1001}, {0, 0}},
            {{0, 5, 16, 14}, {999, 1009, 1008}, {0, 0}},
            {{0, 36, 12, 7}, {1029, 1006, 1001}, {0, 0}},
            {{0, 50, 4, 16}, {1043, 998, 1009}, {0, 0}},
            {{0, 35, 2, 16}, {1028, 996, 1009}, {0, 0}},
            {{0, 52, 35, 5}, {1045, 1028, 999}, {0, 0}},
            {{0, 13, 11, 3}, {1007, 1005, 997}, {0, 0}},
            {{0, 4, 14, 16}, {998, 1008, 1009}, {0, 0}},
            {{0, 51, 5, 13}, {1044, 999, 1007}, {0, 0}},
            {{0, 26, 25, 22}, {1019, 1018, 1015}, {0, 0}},
            {{0, 21, 23, 24}, {1014, 1016, 1017}, {0, 0}},
            {{0, 22, 49, 26}, {1015, 1042, 1019}, {0, 0}},
            {{0, 17, 50, 54}, {1010, 1043, 1047}, {0, 0}},
            {{0, 3, 6, 13}, {997, 1000, 1007}, {0, 0}},
            {{0, 11, 7, 12}, {1005, 1001, 1006}, {0, 0}},
            {{0, 21, 48, 19}, {1014, 1041, 1012}, {0, 0}},
            {{0, 49, 22, 20}, {1042, 1015, 1013}, {0, 0}},
            {{0, 24, 48, 21}, {1017, 1041, 1014}, {0, 0}},
            {{0, 47, 51, 6}, {1040, 1044, 1000}, {0, 0}},
            {{0, 17, 33, 34}, {1010, 1026, 1027}, {0, 0}},
            {{0, 34, 36, 17}, {1027, 1029, 1010}, {0, 0}},
            {{0, 53, 50, 16}, {1046, 1043, 1009}, {0, 0}},
            {{0, 5, 51, 52}, {999, 1044, 1045}, {0, 0}},
        },
        .prims07 = {
            {{10, 12, 36, 8}, {1002, 1029, 1006, 1004}},
            {{10, 8, 9, 18}, {1011, 1003, 1002, 1004}},
            {{8, 36, 6, 9}, {1003, 1000, 1029, 1002}},
            {{29, 27, 2, 35}, {1028, 996, 1020, 1022}},
            {{34, 47, 6, 36}, {1029, 1000, 1040, 1027}},
            {{18, 9, 6, 3}, {997, 1000, 1003, 1011}},
            {{10, 18, 3, 12}, {1006, 997, 1011, 1004}},
            {{32, 30, 28, 38}, {1031, 1021, 1023, 1025}},
            {{37, 31, 32, 38}, {1031, 1025, 1024, 1030}},
            {{39, 41, 42, 40}, {1033, 1035, 1034, 1032}},
            {{46, 45, 43, 44}, {1037, 1036, 1038, 1039}},
            {{24, 23, 25, 26}, {1019, 1018, 1016, 1017}},
            {{24, 26, 49, 48}, {1041, 1042, 1019, 1017}},
            {{40, 42, 47, 34}, {1027, 1040, 1035, 1033}},
            {{41, 54, 47, 42}, {1035, 1040, 1047, 1034}},
            {{39, 33, 54, 41}, {1034, 1047, 1026, 1032}},
            {{40, 34, 33, 39}, {1032, 1026, 1027, 1033}},
            {{31, 37, 27, 29}, {1022, 1020, 1030, 1024}},
            {{31, 29, 30, 32}, {1025, 1023, 1022, 1024}},
            {{30, 52, 53, 28}, {1021, 1046, 1045, 1023}},
            {{37, 38, 28, 27}, {1020, 1021, 1031, 1030}},
            {{46, 44, 51, 47}, {1040, 1044, 1037, 1039}},
            {{43, 50, 51, 44}, {1037, 1044, 1043, 1036}},
            {{45, 54, 50, 43}, {1036, 1043, 1047, 1038}},
            {{45, 46, 47, 54}, {1047, 1040, 1039, 1038}},
            {{29, 35, 52, 30}, {1023, 1045, 1028, 1022}},
            {{48, 49, 50, 53}, {1046, 1043, 1042, 1041}},
            {{19, 52, 51, 20}, {1013, 1044, 1045, 1012}},
            {{20, 51, 50, 49}, {1042, 1043, 1044, 1013}},
            {{19, 48, 53, 52}, {1045, 1046, 1041, 1012}},
            {{21, 19, 20, 22}, {1015, 1013, 1012, 1014}},
            {{27, 28, 53, 2}, {996, 1046, 1021, 1020}},
            {{23, 21, 22, 25}, {1018, 1015, 1014, 1016}},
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
            .vertex_count = 55, .normal_base = 1048, .group_count_a = 0, .group_count_b = 1, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 35, 5, 16}, {1082, 1053, 1063}, {0, 0}},
            {{0, 6, 13, 51}, {1054, 1061, 1098}, {0, 0}},
            {{0, 54, 17, 33}, {1101, 1064, 1080}, {0, 0}},
            {{0, 50, 4, 17}, {1097, 1052, 1064}, {0, 0}},
            {{0, 17, 7, 36}, {1064, 1055, 1083}, {0, 0}},
            {{0, 1, 5, 13}, {1049, 1053, 1061}, {0, 0}},
            {{0, 53, 2, 16}, {1100, 1050, 1063}, {0, 0}},
            {{0, 11, 3, 12}, {1059, 1051, 1060}, {0, 0}},
            {{0, 7, 0, 11}, {1055, 1048, 1059}, {0, 0}},
            {{0, 5, 1, 14}, {1053, 1049, 1062}, {0, 0}},
            {{0, 4, 0, 17}, {1052, 1048, 1064}, {0, 0}},
            {{0, 7, 17, 0}, {1055, 1064, 1048}, {0, 0}},
            {{0, 14, 16, 5}, {1062, 1063, 1053}, {0, 0}},
            {{0, 7, 12, 36}, {1055, 1060, 1083}, {0, 0}},
            {{0, 16, 4, 50}, {1063, 1052, 1097}, {0, 0}},
            {{0, 16, 2, 35}, {1063, 1050, 1082}, {0, 0}},
            {{0, 5, 35, 52}, {1053, 1082, 1099}, {0, 0}},
            {{0, 3, 11, 13}, {1051, 1059, 1061}, {0, 0}},
            {{0, 16, 14, 4}, {1063, 1062, 1052}, {0, 0}},
            {{0, 13, 5, 51}, {1061, 1053, 1098}, {0, 0}},
            {{0, 22, 25, 26}, {1069, 1072, 1073}, {0, 0}},
            {{0, 24, 23, 21}, {1071, 1070, 1068}, {0, 0}},
            {{0, 26, 49, 22}, {1073, 1096, 1069}, {0, 0}},
            {{0, 54, 50, 17}, {1101, 1097, 1064}, {0, 0}},
            {{0, 13, 6, 3}, {1061, 1054, 1051}, {0, 0}},
            {{0, 12, 7, 11}, {1060, 1055, 1059}, {0, 0}},
            {{0, 19, 48, 21}, {1066, 1095, 1068}, {0, 0}},
            {{0, 20, 22, 49}, {1067, 1069, 1096}, {0, 0}},
            {{0, 21, 48, 24}, {1068, 1095, 1071}, {0, 0}},
            {{0, 6, 51, 47}, {1054, 1098, 1094}, {0, 0}},
            {{0, 34, 33, 17}, {1081, 1080, 1064}, {0, 0}},
            {{0, 17, 36, 34}, {1064, 1083, 1081}, {0, 0}},
            {{0, 16, 50, 53}, {1063, 1097, 1100}, {0, 0}},
            {{0, 52, 51, 5}, {1099, 1098, 1053}, {0, 0}},
        },
        .prims07 = {
            {{10, 8, 36, 12}, {1060, 1083, 1056, 1058}},
            {{10, 18, 9, 8}, {1056, 1057, 1065, 1058}},
            {{8, 9, 6, 36}, {1083, 1054, 1057, 1056}},
            {{29, 35, 2, 27}, {1074, 1050, 1082, 1076}},
            {{34, 36, 6, 47}, {1094, 1054, 1083, 1081}},
            {{18, 3, 6, 9}, {1057, 1054, 1051, 1065}},
            {{10, 12, 3, 18}, {1065, 1051, 1060, 1058}},
            {{32, 38, 28, 30}, {1077, 1075, 1085, 1079}},
            {{37, 38, 32, 31}, {1078, 1079, 1085, 1084}},
            {{39, 40, 42, 41}, {1088, 1089, 1087, 1086}},
            {{46, 44, 43, 45}, {1092, 1090, 1091, 1093}},
            {{24, 26, 25, 23}, {1070, 1072, 1073, 1071}},
            {{24, 48, 49, 26}, {1073, 1096, 1095, 1071}},
            {{40, 34, 47, 42}, {1089, 1094, 1081, 1087}},
            {{41, 42, 47, 54}, {1101, 1094, 1089, 1088}},
            {{39, 41, 54, 33}, {1080, 1101, 1088, 1086}},
            {{40, 39, 33, 34}, {1081, 1080, 1086, 1087}},
            {{31, 29, 27, 37}, {1084, 1074, 1076, 1078}},
            {{31, 32, 30, 29}, {1076, 1077, 1079, 1078}},
            {{30, 28, 53, 52}, {1099, 1100, 1075, 1077}},
            {{37, 27, 28, 38}, {1085, 1075, 1074, 1084}},
            {{46, 47, 51, 44}, {1091, 1098, 1094, 1093}},
            {{43, 44, 51, 50}, {1097, 1098, 1091, 1090}},
            {{45, 43, 50, 54}, {1101, 1097, 1090, 1092}},
            {{45, 54, 47, 46}, {1093, 1094, 1101, 1092}},
            {{29, 30, 52, 35}, {1082, 1099, 1077, 1076}},
            {{48, 53, 50, 49}, {1096, 1097, 1100, 1095}},
            {{19, 20, 51, 52}, {1099, 1098, 1067, 1066}},
            {{20, 49, 50, 51}, {1098, 1097, 1096, 1067}},
            {{19, 52, 53, 48}, {1095, 1100, 1099, 1066}},
            {{21, 22, 20, 19}, {1066, 1067, 1069, 1068}},
            {{27, 2, 53, 28}, {1075, 1100, 1050, 1074}},
            {{23, 25, 22, 21}, {1068, 1069, 1072, 1070}},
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
