/* BAG1 Hiro costume-2 model (JPN): BAG1 PLAYER4/P_HIROA4.DFS child 0 in the BAG2 layout. */
/* Generated once by tools/hiro1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 19 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[32];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group2;
    u32 copy_out[25];
    Bag2Prim04 prims04[35];
    Bag2Prim05 prims05[3];
    Bag2NodeTransform transform;
} Hiro1AltModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[10];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_out[10];
    u32 copy_in[9];
    Bag2Prim04 prims04[15];
    Bag2Prim05 prims05[2];
    Bag2NodeTransform transform;
} Hiro1AltModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[13];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;
    u32 copy_out[6];
    u32 copy_in[8];
    Bag2Prim04 prims04[26];
    Bag2Prim05 prims05[1];
    Bag2NodeTransform transform;
} Hiro1AltModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[13];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;
    u32 copy_out[6];
    u32 copy_in[8];
    Bag2Prim04 prims04[26];
    Bag2Prim05 prims05[1];
    Bag2NodeTransform transform;
} Hiro1AltModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[18];
    Bag2Prim05 prims05[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[33];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[26]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    u32 copy_in[6];
    Bag2Prim02 prims02[1];
    Bag2Prim03 prims03[5];
    Bag2Prim04 prims04[24];
    Bag2Prim05 prims05[11];
    Bag2Prim16 prims16[9];
    Bag2Prim17 prims17[2];
    Bag2NodeTransform transform;
} Hiro1AltModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group0;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[18];
    Bag2Prim05 prims05[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[33];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[26]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    u32 copy_in[6];
    Bag2Prim02 prims02[1];
    Bag2Prim03 prims03[5];
    Bag2Prim04 prims04[24];
    Bag2Prim05 prims05[11];
    Bag2Prim16 prims16[9];
    Bag2Prim17 prims17[2];
    Bag2NodeTransform transform;
} Hiro1AltModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[6];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[6];
    Bag2Prim04 prims04[2];
    Bag2NodeTransform transform;
} Hiro1AltModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group4;
    u32 copy_out[12];
    u32 copy_in[10];
    Bag2Prim04 prims04[34];
    Bag2Prim05 prims05[6];
    Bag2NodeTransform transform;
} Hiro1AltModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group4;
    u32 copy_out[12];
    u32 copy_in[10];
    Bag2Prim04 prims04[34];
    Bag2Prim05 prims05[6];
    Bag2NodeTransform transform;
} Hiro1AltModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[8];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group1;
    u32 copy_out[8];
    u32 copy_in[12];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Hiro1AltModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[174];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[69]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[99]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group10;
    u32 copy_in[8];
    Bag2Prim04 prims04[22];
    Bag2Prim05 prims05[11];
    Bag2Prim06 prims06[187];
    Bag2Prim07 prims07[25];
    Bag2Prim08 prims08[29];
    Bag2Prim09 prims09[1];
    Bag2Prim16 prims16[8];
    Bag2Prim17 prims17[17];
    Bag2NodeTransform transform;
} Hiro1AltModelNode12;

/* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Hiro1AltModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[17];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[3];
    Bag2NodeTransform transform;
} Hiro1AltModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[54];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[36]; } group1;
    u32 copy_in[6];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Hiro1AltModelNode15;

/* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[43];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Hiro1AltModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[17];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[29];
    Bag2Prim07 prims07[3];
    Bag2NodeTransform transform;
} Hiro1AltModelNode17;

/* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[54];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[36]; } group1;
    u32 copy_in[6];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Hiro1AltModelNode18;

/* node 19: type 1, parent -1, next sibling -1, first child 20, next root 25 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[58];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group1;
    u32 copy_in[6];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[38];
    Bag2Prim07 prims07[23];
    Bag2NodeTransform transform;
} Hiro1AltModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[58];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group1;
    u32 copy_in[6];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[38];
    Bag2Prim07 prims07[23];
    Bag2NodeTransform transform;
} Hiro1AltModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[58];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group1;
    u32 copy_in[6];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[42];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Hiro1AltModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[58];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group1;
    u32 copy_in[6];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[42];
    Bag2Prim07 prims07[21];
    Bag2NodeTransform transform;
} Hiro1AltModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[95];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[39]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[35]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group3;
    u32 copy_in[6];
    Bag2Prim04 prims04[1];
    Bag2Prim05 prims05[19];
    Bag2Prim06 prims06[61];
    Bag2Prim07 prims07[37];
    Bag2Prim10 prims10[1];
    Bag2Prim11 prims11[7];
    Bag2NodeTransform transform;
} Hiro1AltModelNode23;

/* node 24: type 1, parent 23, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[61];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[38]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group2;
    u32 copy_in[6];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[70];
    Bag2Prim07 prims07[10];
    Bag2NodeTransform transform;
} Hiro1AltModelNode24;

/* node 25: type 4, parent -1, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[11];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Hiro1AltModelNode25;

/* node 26: type 4, parent 25, next sibling 27, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Hiro1AltModelNode26;

/* node 27: type 4, parent 25, next sibling 28, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode27;

/* node 28: type 4, parent 25, next sibling -1, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode28;

/* node 29: type 4, parent 28, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Hiro1AltModelNode29;

/* node 30: type 4, parent 27, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Hiro1AltModelNode30;

/* node 31: type 4, parent 26, next sibling -1, first child 32, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Hiro1AltModelNode31;

/* node 32: type 4, parent 31, next sibling 33, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode32;

/* node 33: type 4, parent 31, next sibling 34, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode33;

/* node 34: type 4, parent 31, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[28];
    Bag2FlatPrim tris[30];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Hiro1AltModelNode34;

/* node 35: type 4, parent 33, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Hiro1AltModelNode36;

/* node 37: type 4, parent 32, next sibling -1, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1AltModelNode37;

/* node 38: type 4, parent 37, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Hiro1AltModelNode38;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[39];
    Hiro1AltModelNode00 node00;
    Hiro1AltModelNode01 node01;
    Hiro1AltModelNode02 node02;
    Hiro1AltModelNode03 node03;
    Hiro1AltModelNode04 node04;
    Hiro1AltModelNode05 node05;
    Hiro1AltModelNode06 node06;
    Hiro1AltModelNode07 node07;
    Hiro1AltModelNode08 node08;
    Hiro1AltModelNode09 node09;
    Hiro1AltModelNode10 node10;
    Hiro1AltModelNode11 node11;
    Hiro1AltModelNode12 node12;
    Hiro1AltModelNode13 node13;
    Hiro1AltModelNode14 node14;
    Hiro1AltModelNode15 node15;
    Hiro1AltModelNode16 node16;
    Hiro1AltModelNode17 node17;
    Hiro1AltModelNode18 node18;
    Hiro1AltModelNode19 node19;
    Hiro1AltModelNode20 node20;
    Hiro1AltModelNode21 node21;
    Hiro1AltModelNode22 node22;
    Hiro1AltModelNode23 node23;
    Hiro1AltModelNode24 node24;
    Hiro1AltModelNode25 node25;
    Hiro1AltModelNode26 node26;
    Hiro1AltModelNode27 node27;
    Hiro1AltModelNode28 node28;
    Hiro1AltModelNode29 node29;
    Hiro1AltModelNode30 node30;
    Hiro1AltModelNode31 node31;
    Hiro1AltModelNode32 node32;
    Hiro1AltModelNode33 node33;
    Hiro1AltModelNode34 node34;
    Hiro1AltModelNode35 node35;
    Hiro1AltModelNode36 node36;
    Hiro1AltModelNode37 node37;
    Hiro1AltModelNode38 node38;
} Hiro1AltModel;
_Static_assert(sizeof(Hiro1AltModel) == 54220, "Hiro1AltModel: model block size");

const Hiro1AltModel hiro1_alt_model = {
    .node_count = 39,
    .links = {
        {-1, -1, 1, 19}, {0, 2, 8, -1}, {0, 3, 6, -1}, {0, -1, 4, -1}, {3, -1, 5, -1},
        {4, -1, -1, -1}, {2, -1, 7, -1}, {6, -1, -1, -1}, {1, -1, 9, -1}, {8, 10, 16, -1},
        {8, 11, 13, -1}, {8, -1, 12, -1}, {11, -1, -1, -1}, {10, -1, 14, -1}, {13, -1, 15, -1},
        {14, -1, -1, -1}, {9, -1, 17, -1}, {16, -1, 18, -1}, {17, -1, -1, -1}, {-1, -1, 20, 25},
        {19, -1, 21, -1}, {20, -1, 22, -1}, {21, -1, 23, -1}, {22, -1, 24, -1}, {23, -1, -1, -1},
        {-1, -1, 26, -1}, {25, 27, 31, -1}, {25, 28, 30, -1}, {25, -1, 29, -1}, {28, -1, -1, -1},
        {27, -1, -1, -1}, {26, -1, 32, -1}, {31, 33, 37, -1}, {31, 34, 35, -1}, {31, -1, -1, -1},
        {33, -1, 36, -1}, {35, -1, -1, -1}, {32, -1, 38, -1}, {37, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 19 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 32, .normal_base = 0, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 25, .copy_in_count = 0,
            .prim_count = {[4] = 35, [5] = 3},
            .bbox = {
                {-3621, -1350, -2301, 0}, {3621, 2938, 3095, 0}, {-3621, -1350, 3095, 0},
                {-3621, -1350, -2301, 0}, {3621, -1350, 3095, 0}, {-3621, 2938, 3095, 0},
            },
        },
        .vertices = {
            {2917, 2938, 49, 0}, {3061, 28, -1305, 0}, {184, -1350, 121, 0}, {3622, 898, -380, 0},
            {2497, 348, -2301, 0}, {-568, -1339, 1727, 0}, {2032, -871, -1764, 0},
            {-3622, 898, -380, 0}, {-2032, -871, -1764, 0}, {0, 2732, -918, 0},
            {1002, 2049, 3096, 0}, {3265, 693, 1576, 0}, {-817, 2737, -1240, 0},
            {-3265, 693, 1576, 0}, {-2314, -25, 2184, 0}, {-390, -819, 2310, 0},
            {-461, -841, -975, 0}, {-2917, 2938, 49, 0}, {-184, -1350, 121, 0}, {0, 554, -1902, 0},
            {-2497, 348, -2301, 0}, {-3061, 28, -1305, 0}, {-672, 182, -2228, 0},
            {672, 182, -2228, 0}, {817, 2737, -1240, 0}, {2314, -25, 2184, 0}, {390, -819, 2310, 0},
            {568, -1339, 1727, 0}, {461, -841, -975, 0}, {-2276, 2393, 2400, 0},
            {-1002, 2049, 3096, 0}, {2276, 2393, 2400, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 24}, {
            {3518, 1905, -880, 0}, {3266, -1111, -2207, 0}, {-1146, -3529, -1734, 0},
            {3787, 932, -1252, 0}, {2172, 329, -3457, 0}, {-467, -3545, 1997, 0},
            {535, -2474, -3220, 0}, {-3787, 932, -1252, 0}, {-535, -2474, -3220, 0},
            {0, 1686, -3733, 0}, {3496, 838, 1963, 0}, {286, 1825, -3656, 0}, {-3496, 838, 1963, 0},
            {2307, -2513, -2267, 0}, {-3518, 1905, -880, 0}, {1146, -3529, -1734, 0},
            {0, -921, -3991, 0}, {-2172, 329, -3457, 0}, {-3266, -1111, -2207, 0},
            {1189, -922, -3810, 0}, {-1189, -922, -3810, 0}, {-286, 1825, -3656, 0},
            {467, -3545, 1997, 0}, {-2307, -2513, -2267, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 14}, {
            {3518, 1905, -880, 0}, {-467, -3545, 1997, 0}, {1106, -1259, 3737, 0},
            {3496, 838, 1963, 0}, {-3496, 838, 1963, 0}, {-1447, -1184, 3644, 0},
            {-819, -1820, 3577, 0}, {-3518, 1905, -880, 0}, {1447, -1184, 3644, 0},
            {819, -1820, 3577, 0}, {467, -3545, 1997, 0}, {-2367, -141, 3340, 0},
            {-1106, -1259, 3737, 0}, {2367, -141, 3340, 0},
        } },
        .group2 = { {{114, 114, 114, 0}, 9}, {
            {3518, 1905, -880, 0}, {0, 1686, -3733, 0}, {1106, -1259, 3737, 0},
            {286, 1825, -3656, 0}, {-3518, 1905, -880, 0}, {-286, 1825, -3656, 0},
            {-2367, -141, 3340, 0}, {-1106, -1259, 3737, 0}, {2367, -141, 3340, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(30, 30), BAG2_COPY_OUT(29, 29), BAG2_COPY_OUT(17, 17),
            BAG2_COPY_OUT(12, 12), BAG2_COPY_OUT(9, 9), BAG2_COPY_OUT(24, 24), BAG2_COPY_OUT(0, 0),
            BAG2_COPY_OUT(31, 31), BAG2_COPY_OUT(10, 10), BAG2_COPY_OUT(25, 25),
            BAG2_COPY_OUT(27, 27), BAG2_COPY_OUT(2, 2), BAG2_COPY_OUT(28, 28), BAG2_COPY_OUT(6, 6),
            BAG2_COPY_OUT(1, 1), BAG2_COPY_OUT(3, 3), BAG2_COPY_OUT(11, 11), BAG2_COPY_OUT(14, 14),
            BAG2_COPY_OUT(5, 5), BAG2_COPY_OUT(18, 18), BAG2_COPY_OUT(16, 16), BAG2_COPY_OUT(8, 8),
            BAG2_COPY_OUT(21, 21), BAG2_COPY_OUT(7, 7), BAG2_COPY_OUT(13, 13),
        },
        .prims04 = {
            {{0, 19, 23, 24}, {16, 20, 21}, {0, 0}, {{179, 45}, {187, 53}, {188, 0}}, 0x02, 1},
            {{0, 17, 7, 20}, {14, 7, 17}, {0, 0}, {{208, 0}, {215, 45}, {205, 53}}, 0x02, 1},
            {{0, 12, 22, 19}, {11, 19, 16}, {0, 0}, {{188, 0}, {187, 53}, {179, 45}}, 0x02, 1},
            {{0, 0, 24, 4}, {0, 21, 4}, {0, 0}, {{208, 0}, {188, 0}, {205, 53}}, 0x02, 1},
            {{0, 11, 25, 31}, {27, 32, 37}, {0, 0}, {{143, 41}, {132, 47}, {132, 0}}, 0x02, 1},
            {{0, 0, 3, 11}, {0, 3, 10}, {0, 0}, {{208, 0}, {215, 45}, {212, 41}}, 0x02, 1},
            {{0, 31, 25, 26}, {37, 32, 33}, {0, 0}, {{132, 0}, {132, 47}, {112, 50}}, 0x02, 1},
            {{0, 26, 10, 31}, {33, 26, 37}, {0, 0}, {{112, 50}, {118, 0}, {132, 0}}, 0x02, 1},
            {{0, 6, 4, 23}, {6, 4, 20}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 1, 3, 4}, {1, 3, 4}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 23, 4, 24}, {20, 4, 21}, {0, 0}, {{187, 53}, {205, 53}, {188, 0}}, 0x02, 1},
            {{0, 27, 26, 25}, {34, 33, 32}, {0, 0}, {{114, 59}, {112, 50}, {132, 47}}, 0x02, 1},
            {{0, 4, 3, 0}, {4, 3, 0}, {0, 0}, {{205, 53}, {215, 45}, {208, 0}}, 0x02, 1},
            {{0, 17, 29, 13}, {31, 35, 28}, {0, 0}, {{72, 0}, {83, 0}, {72, 41}}, 0x02, 1},
            {{0, 22, 8, 16}, {19, 8, 13}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 20, 7, 21}, {17, 7, 18}, {0, 0}, {{155, 45}, {144, 39}, {149, 49}}, 0x02, 1},
            {{0, 12, 20, 22}, {11, 17, 19}, {0, 0}, {{188, 0}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 4, 6, 1}, {4, 6, 1}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 19, 9, 12}, {16, 9, 11}, {0, 0}, {{179, 45}, {179, 0}, {188, 0}}, 0x02, 1},
            {{0, 16, 18, 19}, {13, 15, 16}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 22, 20, 8}, {19, 17, 8}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 14, 15, 5}, {29, 30, 25}, {0, 0}, {{82, 47}, {103, 50}, {101, 59}}, 0x02, 1},
            {{0, 21, 8, 20}, {18, 8, 17}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 24, 9, 19}, {21, 9, 16}, {0, 0}, {{188, 0}, {179, 0}, {179, 45}}, 0x02, 1},
            {{0, 20, 12, 17}, {17, 11, 14}, {0, 0}, {{205, 53}, {188, 0}, {208, 0}}, 0x02, 1},
            {{0, 28, 6, 23}, {23, 6, 20}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 2, 19, 18}, {2, 16, 15}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 19, 2, 28}, {16, 2, 23}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 29, 14, 13}, {35, 29, 28}, {0, 0}, {{83, 0}, {82, 47}, {72, 41}}, 0x02, 1},
            {{0, 11, 31, 0}, {27, 37, 24}, {0, 0}, {{143, 41}, {132, 0}, {142, 0}}, 0x02, 1},
            {{0, 28, 23, 19}, {23, 20, 16}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 13, 7, 17}, {12, 7, 14}, {0, 0}, {{212, 41}, {215, 45}, {208, 0}}, 0x02, 1},
            {{0, 19, 22, 16}, {16, 19, 13}, {0, 0}, {{199, 63}, {205, 53}, {187, 53}}, 0x02, 1},
            {{0, 15, 14, 29}, {30, 29, 35}, {0, 0}, {{103, 50}, {82, 47}, {83, 0}}, 0x02, 1},
            {{0, 29, 30, 15}, {35, 36, 30}, {0, 0}, {{83, 0}, {96, 0}, {103, 50}}, 0x02, 1},
        },
        .prims05 = {
            {{15, 30, 10, 26}, {33, 26, 36, 30}, {{112, 50}, {118, 0}, {96, 0}, {103, 50}}, 0x02, 1, {0, 0}},
            {{26, 27, 5, 15}, {30, 25, 34, 33}, {{103, 50}, {101, 59}, {114, 59}, {112, 50}}, 0x02, 1, {0, 0}},
            {{18, 5, 27, 2}, {2, 22, 5, 15}, {{187, 53}, {205, 53}, {199, 63}, {197, 56}}, 0x02, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {3664, 4096, 4096}, 0, {0, 27034, -289}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 47, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 9,
            .prim_count = {[4] = 15, [5] = 2},
            .bbox = {
                {-2868, -1791, -2145, 0}, {2868, 2309, 3165, 0}, {-2868, -1791, -2145, 0},
                {2868, -1791, -2145, 0}, {-2868, -1791, 3165, 0}, {-2868, 2309, -2145, 0},
            },
        },
        .vertices = {
            {-1768, 2189, 2689, 0}, {1768, 2189, 2689, 0}, {0, 1460, -1746, 0},
            {-2603, 1105, 1294, 0}, {1054, 1338, -2145, 0}, {2868, 1053, -809, 0},
            {-1054, 1338, -2145, 0}, {-2868, 1053, -809, 0}, {2603, 1105, 1294, 0},
            {0, 2310, 3165, 0},
        },
        .group0 = { {{114, 114, 114, 0}, 9}, {
            {-2325, -493, 3336, 0}, {2325, -493, 3336, 0}, {-3793, -566, 1438, 0},
            {441, -559, -4034, 0}, {3720, -773, -1531, 0}, {-441, -559, -4034, 0},
            {-3720, -773, -1531, 0}, {3793, -566, 1438, 0}, {0, -523, 4062, 0},
        } },
        .group1 = { {{114, 113, 114, 0}, 6}, {
            {2325, -493, 3336, 0}, {0, -304, -4085, 0}, {441, -559, -4034, 0},
            {3720, -773, -1531, 0}, {3793, -566, 1438, 0}, {0, -523, 4062, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(9, 265), BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(3, 259),
            BAG2_COPY_OUT(7, 263), BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(2, 258),
            BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(5, 261), BAG2_COPY_OUT(8, 264),
            BAG2_COPY_OUT(1, 257),
        },
        .copy_in = {
            BAG2_COPY_IN(17, 10), BAG2_COPY_IN(12, 11), BAG2_COPY_IN(0, 12), BAG2_COPY_IN(24, 13),
            BAG2_COPY_IN(9, 14), BAG2_COPY_IN(10, 15), BAG2_COPY_IN(30, 16), BAG2_COPY_IN(29, 17),
            BAG2_COPY_IN(31, 18),
        },
        .prims04 = {
            {{0, 15, 16, 9}, {40, 45, 55}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 16, 0, 9}, {45, 47, 55}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 7, 3, 17}, {53, 49, 44}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 0, 17, 3}, {47, 44, 49}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 7, 10, 11}, {53, 42, 41}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 11, 6, 7}, {41, 52, 53}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 0, 16, 17}, {47, 45, 44}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 17, 10, 7}, {44, 42, 53}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 5, 12, 18}, {51, 38, 46}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 1, 18, 15}, {48, 46, 40}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 5, 4, 13}, {51, 50, 43}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 13, 12, 5}, {43, 38, 51}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 1, 8, 18}, {48, 54, 46}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 18, 8, 5}, {46, 54, 51}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
            {{0, 9, 1, 15}, {55, 48, 40}, {0, 0}, {{90, 207}, {90, 201}, {86, 201}}, 0x00, 4},
        },
        .prims05 = {
            {{11, 14, 2, 6}, {52, 39, 39, 41}, {{86, 201}, {90, 201}, {90, 207}, {86, 207}}, 0x00, 4, {0, 0}},
            {{13, 4, 2, 14}, {39, 39, 50, 43}, {{90, 201}, {90, 207}, {86, 207}, {86, 201}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4579, 4096, 4096}, 0, {0, 3840, 614}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 13, .normal_base = 62, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 8,
            .prim_count = {[4] = 26, [5] = 1},
            .bbox = {
                {-2463, -8981, -2136, 0}, {1676, 2126, 2874, 0}, {-2718, -8981, -1569, 0},
                {1307, -8981, -2370, 0}, {-1756, -8981, 3266, 0}, {-2718, 2126, -1569, 0},
            },
        },
        .vertices = {
            {-696, -7778, 2429, 0}, {1504, -1199, 1610, 0}, {1676, -1199, -519, 0},
            {-1690, -2630, -1774, 0}, {1645, -8981, 232, 0}, {-2464, -1987, -288, 0},
            {651, -7778, 2449, 0}, {-1865, -8827, -146, 0}, {216, -1720, 2874, 0},
            {-1690, -2621, 2101, 0}, {226, -2588, -2137, 0}, {-1207, -7753, -1483, 0},
            {767, -7755, -1793, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 13}, {
            {-1914, -339, 3606, 0}, {3751, 381, 1600, 0}, {3750, 324, -1615, 0},
            {-2612, -99, -3153, 0}, {4091, -148, 141, 0}, {-4091, -42, -198, 0},
            {2428, -202, 3292, 0}, {-4063, -470, -219, 0}, {830, 247, 4003, 0},
            {-2912, -157, 2876, 0}, {1311, 154, -3877, 0}, {-2306, -421, -3359, 0},
            {2358, -145, -3346, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 512), BAG2_COPY_OUT(7, 519), BAG2_COPY_OUT(11, 523),
            BAG2_COPY_OUT(12, 524), BAG2_COPY_OUT(4, 516), BAG2_COPY_OUT(6, 518),
        },
        .copy_in = {
            BAG2_COPY_IN(11, 13), BAG2_COPY_IN(27, 14), BAG2_COPY_IN(28, 15), BAG2_COPY_IN(2, 16),
            BAG2_COPY_IN(6, 17), BAG2_COPY_IN(1, 18), BAG2_COPY_IN(25, 19), BAG2_COPY_IN(3, 20),
        },
        .prims04 = {
            {{0, 20, 2, 1}, {3, 64, 63}, {0, 0}, {{30, 0}, {30, 19}, {44, 18}}, 0x02, 1},
            {{0, 0, 7, 9}, {62, 69, 71}, {0, 0}, {{50, 54}, {34, 60}, {47, 26}}, 0x02, 1},
            {{0, 0, 8, 6}, {62, 70, 68}, {0, 0}, {{50, 54}, {52, 21}, {50, 54}}, 0x02, 1},
            {{0, 15, 16, 5}, {23, 2, 67}, {0, 0}, {{26, 10}, {34, 13}, {32, 23}}, 0x02, 1},
            {{0, 4, 1, 2}, {66, 63, 64}, {0, 0}, {{36, 61}, {44, 18}, {30, 19}}, 0x02, 1},
            {{0, 6, 8, 1}, {68, 70, 63}, {0, 0}, {{50, 54}, {52, 21}, {44, 18}}, 0x02, 1},
            {{0, 1, 13, 20}, {63, 27, 3}, {0, 0}, {{44, 18}, {44, 1}, {30, 0}}, 0x02, 1},
            {{0, 12, 2, 10}, {74, 64, 72}, {0, 0}, {{23, 55}, {30, 19}, {20, 27}}, 0x02, 1},
            {{0, 2, 20, 18}, {64, 3, 1}, {0, 0}, {{30, 19}, {30, 0}, {24, 5}}, 0x02, 1},
            {{0, 9, 8, 0}, {71, 70, 62}, {0, 0}, {{47, 26}, {52, 21}, {50, 54}}, 0x02, 1},
            {{0, 5, 3, 15}, {67, 65, 23}, {0, 0}, {{32, 23}, {23, 27}, {26, 10}}, 0x02, 1},
            {{0, 8, 19, 13}, {70, 32, 27}, {0, 0}, {{52, 21}, {49, 5}, {44, 1}}, 0x02, 1},
            {{0, 13, 1, 8}, {27, 63, 70}, {0, 0}, {{44, 1}, {44, 18}, {52, 21}}, 0x02, 1},
            {{0, 7, 5, 9}, {69, 67, 71}, {0, 0}, {{34, 60}, {32, 23}, {47, 26}}, 0x02, 1},
            {{0, 1, 4, 6}, {63, 66, 68}, {0, 0}, {{44, 18}, {36, 61}, {50, 54}}, 0x02, 1},
            {{0, 17, 15, 3}, {6, 23, 65}, {0, 0}, {{21, 10}, {26, 10}, {23, 27}}, 0x02, 1},
            {{0, 18, 17, 10}, {1, 6, 72}, {0, 0}, {{24, 5}, {21, 10}, {20, 27}}, 0x02, 1},
            {{0, 10, 2, 18}, {72, 64, 1}, {0, 0}, {{20, 27}, {30, 19}, {24, 5}}, 0x02, 1},
            {{0, 9, 14, 19}, {71, 34, 32}, {0, 0}, {{47, 26}, {46, 12}, {49, 5}}, 0x02, 1},
            {{0, 14, 9, 5}, {34, 71, 67}, {0, 0}, {{46, 12}, {47, 26}, {32, 23}}, 0x02, 1},
            {{0, 3, 10, 17}, {65, 72, 6}, {0, 0}, {{23, 27}, {20, 27}, {21, 10}}, 0x02, 1},
            {{0, 5, 16, 14}, {67, 2, 34}, {0, 0}, {{32, 23}, {34, 13}, {46, 12}}, 0x02, 1},
            {{0, 3, 5, 7}, {65, 67, 69}, {0, 0}, {{23, 27}, {32, 23}, {34, 60}}, 0x02, 1},
            {{0, 19, 8, 9}, {32, 70, 71}, {0, 0}, {{49, 5}, {52, 21}, {47, 26}}, 0x02, 1},
            {{0, 7, 11, 3}, {69, 73, 65}, {0, 0}, {{34, 60}, {25, 55}, {23, 27}}, 0x02, 1},
            {{0, 2, 12, 4}, {64, 74, 66}, {0, 0}, {{30, 19}, {23, 55}, {36, 61}}, 0x02, 1},
        },
        .prims05 = {
            {{3, 11, 12, 10}, {72, 74, 73, 65}, {{20, 27}, {23, 55}, {25, 55}, {23, 27}}, 0x02, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4277, 4096, 3629}, 0, {2576, -1229, 0}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 13, .normal_base = 75, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 8,
            .prim_count = {[4] = 26, [5] = 1},
            .bbox = {
                {-2463, -8981, -2874, 0}, {1676, 2126, 2136, 0}, {-2718, -8981, 1569, 0},
                {-1756, -8981, -3266, 0}, {1307, -8981, 2370, 0}, {-2718, 2126, 1569, 0},
            },
        },
        .vertices = {
            {-696, -7778, -2429, 0}, {1504, -1199, -1610, 0}, {1676, -1199, 519, 0},
            {-1690, -2630, 1774, 0}, {1645, -8981, -232, 0}, {-2464, -1987, 288, 0},
            {651, -7778, -2449, 0}, {-1865, -8827, 146, 0}, {216, -1720, -2874, 0},
            {-1690, -2621, -2101, 0}, {226, -2588, 2137, 0}, {-1207, -7753, 1483, 0},
            {767, -7755, 1793, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 13}, {
            {-1914, -339, -3606, 0}, {3751, 381, -1600, 0}, {3750, 324, 1615, 0},
            {-2612, -99, 3153, 0}, {4091, -148, -141, 0}, {-4091, -42, 198, 0},
            {2428, -202, -3292, 0}, {-4063, -470, 219, 0}, {830, 247, -4003, 0},
            {-2912, -157, -2876, 0}, {1311, 154, 3877, 0}, {-2306, -421, 3359, 0},
            {2358, -145, 3346, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 768), BAG2_COPY_OUT(7, 775), BAG2_COPY_OUT(11, 779),
            BAG2_COPY_OUT(12, 780), BAG2_COPY_OUT(4, 772), BAG2_COPY_OUT(6, 774),
        },
        .copy_in = {
            BAG2_COPY_IN(13, 13), BAG2_COPY_IN(5, 14), BAG2_COPY_IN(16, 15), BAG2_COPY_IN(18, 16),
            BAG2_COPY_IN(8, 17), BAG2_COPY_IN(21, 18), BAG2_COPY_IN(14, 19), BAG2_COPY_IN(7, 20),
        },
        .prims04 = {
            {{0, 1, 2, 20}, {76, 77, 7}, {0, 0}, {{44, 18}, {30, 19}, {30, 0}}, 0x02, 1},
            {{0, 9, 7, 0}, {84, 82, 75}, {0, 0}, {{47, 26}, {34, 60}, {50, 54}}, 0x02, 1},
            {{0, 6, 8, 0}, {81, 83, 75}, {0, 0}, {{50, 54}, {52, 21}, {50, 54}}, 0x02, 1},
            {{0, 5, 16, 15}, {80, 15, 13}, {0, 0}, {{32, 23}, {34, 13}, {26, 10}}, 0x02, 1},
            {{0, 2, 1, 4}, {77, 76, 79}, {0, 0}, {{30, 19}, {44, 18}, {36, 61}}, 0x02, 1},
            {{0, 1, 8, 6}, {76, 83, 81}, {0, 0}, {{44, 18}, {52, 21}, {50, 54}}, 0x02, 1},
            {{0, 20, 13, 1}, {7, 28, 76}, {0, 0}, {{30, 0}, {44, 1}, {44, 18}}, 0x02, 1},
            {{0, 10, 2, 12}, {85, 77, 87}, {0, 0}, {{20, 27}, {30, 19}, {23, 55}}, 0x02, 1},
            {{0, 18, 20, 2}, {18, 7, 77}, {0, 0}, {{24, 5}, {30, 0}, {30, 19}}, 0x02, 1},
            {{0, 0, 8, 9}, {75, 83, 84}, {0, 0}, {{50, 54}, {52, 21}, {47, 26}}, 0x02, 1},
            {{0, 15, 3, 5}, {13, 78, 80}, {0, 0}, {{26, 10}, {23, 27}, {32, 23}}, 0x02, 1},
            {{0, 13, 19, 8}, {28, 29, 83}, {0, 0}, {{44, 1}, {49, 5}, {52, 21}}, 0x02, 1},
            {{0, 8, 1, 13}, {83, 76, 28}, {0, 0}, {{52, 21}, {44, 18}, {44, 1}}, 0x02, 1},
            {{0, 9, 5, 7}, {84, 80, 82}, {0, 0}, {{47, 26}, {32, 23}, {34, 60}}, 0x02, 1},
            {{0, 6, 4, 1}, {81, 79, 76}, {0, 0}, {{50, 54}, {36, 61}, {44, 18}}, 0x02, 1},
            {{0, 3, 15, 17}, {78, 13, 8}, {0, 0}, {{23, 27}, {26, 10}, {21, 10}}, 0x02, 1},
            {{0, 10, 17, 18}, {85, 8, 18}, {0, 0}, {{20, 27}, {21, 10}, {24, 5}}, 0x02, 1},
            {{0, 18, 2, 10}, {18, 77, 85}, {0, 0}, {{24, 5}, {30, 19}, {20, 27}}, 0x02, 1},
            {{0, 19, 14, 9}, {29, 25, 84}, {0, 0}, {{49, 5}, {46, 12}, {47, 26}}, 0x02, 1},
            {{0, 5, 9, 14}, {80, 84, 25}, {0, 0}, {{32, 23}, {47, 26}, {46, 12}}, 0x02, 1},
            {{0, 17, 10, 3}, {8, 85, 78}, {0, 0}, {{21, 10}, {20, 27}, {23, 27}}, 0x02, 1},
            {{0, 14, 16, 5}, {25, 15, 80}, {0, 0}, {{46, 12}, {34, 13}, {32, 23}}, 0x02, 1},
            {{0, 7, 5, 3}, {82, 80, 78}, {0, 0}, {{34, 60}, {32, 23}, {23, 27}}, 0x02, 1},
            {{0, 9, 8, 19}, {84, 83, 29}, {0, 0}, {{47, 26}, {52, 21}, {49, 5}}, 0x02, 1},
            {{0, 3, 11, 7}, {78, 86, 82}, {0, 0}, {{23, 27}, {25, 55}, {34, 60}}, 0x02, 1},
            {{0, 4, 12, 2}, {79, 87, 77}, {0, 0}, {{36, 61}, {23, 55}, {30, 19}}, 0x02, 1},
        },
        .prims05 = {
            {{3, 10, 12, 11}, {86, 87, 85, 78}, {{25, 55}, {23, 55}, {20, 27}, {23, 27}}, 0x02, 1, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4277, 4096, 3629}, 0, {-2576, -1229, 0}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 88, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 18, [5] = 5},
            .bbox = {
                {-2490, -10591, -1887, 0}, {3315, 1963, 3932, 0}, {-2693, -10591, 3614, 0},
                {-2272, -10591, -2093, 0}, {3074, -10591, 4039, 0}, {-2693, 1963, 3614, 0},
            },
        },
        .vertices = {
            {1494, -4689, 3157, 0}, {-1521, -4748, 2987, 0}, {481, 1147, -1887, 0},
            {-732, -827, -1481, 0}, {394, -827, -1493, 0}, {-855, 1151, -1860, 0},
            {-2149, -7335, 480, 0}, {-1045, -8852, -1740, 0}, {1384, -8852, -1824, 0},
            {2653, -7510, 655, 0}, {3316, -10389, 760, 0}, {-2491, -10591, 869, 0},
            {-1686, -10392, 3689, 0}, {2196, -10427, 3932, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 14}, {
            {2780, 836, 2889, 0}, {-3004, 481, 2742, 0}, {2234, -117, -3431, 0},
            {-2526, -206, -3218, 0}, {2002, -186, -3569, 0}, {-2252, -173, -3417, 0},
            {-4048, 236, -582, 0}, {-2779, 190, -3003, 0}, {2803, 496, -2945, 0},
            {4027, 731, -150, 0}, {3972, 898, -441, 0}, {-4055, 373, -445, 0},
            {-3292, 512, 2383, 0}, {3016, 836, 2642, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 1031), BAG2_COPY_OUT(11, 1035), BAG2_COPY_OUT(12, 1036),
            BAG2_COPY_OUT(13, 1037), BAG2_COPY_OUT(10, 1034), BAG2_COPY_OUT(8, 1032),
        },
        .copy_in = {
            BAG2_COPY_IN(768, 14), BAG2_COPY_IN(779, 15), BAG2_COPY_IN(780, 16),
            BAG2_COPY_IN(774, 17), BAG2_COPY_IN(775, 18), BAG2_COPY_IN(772, 19),
        },
        .prims04 = {
            {{0, 9, 19, 8}, {97, 79, 96}, {0, 0}, {{37, 34}, {37, 6}, {59, 42}}, 0x02, 1},
            {{0, 18, 15, 1}, {82, 86, 89}, {0, 0}, {{34, 5}, {25, 2}, {19, 25}}, 0x02, 1},
            {{0, 0, 16, 19}, {88, 87, 79}, {0, 0}, {{17, 25}, {23, 2}, {37, 6}}, 0x02, 1},
            {{0, 3, 5, 18}, {91, 93, 82}, {0, 0}, {{49, 11}, {51, 4}, {34, 5}}, 0x02, 1},
            {{0, 7, 6, 11}, {95, 94, 99}, {0, 0}, {{58, 42}, {38, 33}, {37, 45}}, 0x02, 1},
            {{0, 8, 10, 9}, {96, 98, 97}, {0, 0}, {{59, 42}, {38, 44}, {37, 34}}, 0x02, 1},
            {{0, 19, 4, 8}, {79, 92, 96}, {0, 0}, {{37, 6}, {49, 11}, {59, 42}}, 0x02, 1},
            {{0, 13, 0, 9}, {101, 88, 97}, {0, 0}, {{14, 45}, {17, 25}, {37, 34}}, 0x02, 1},
            {{0, 6, 7, 3}, {94, 95, 91}, {0, 0}, {{38, 33}, {58, 42}, {49, 11}}, 0x02, 1},
            {{0, 19, 9, 0}, {79, 97, 88}, {0, 0}, {{37, 6}, {37, 34}, {17, 25}}, 0x02, 1},
            {{0, 12, 6, 1}, {100, 94, 89}, {0, 0}, {{16, 45}, {38, 33}, {19, 25}}, 0x02, 1},
            {{0, 1, 6, 18}, {89, 94, 82}, {0, 0}, {{19, 25}, {38, 33}, {34, 5}}, 0x02, 1},
            {{0, 18, 5, 14}, {82, 93, 75}, {0, 0}, {{34, 5}, {51, 4}, {50, 1}}, 0x02, 1},
            {{0, 19, 2, 4}, {79, 90, 92}, {0, 0}, {{37, 6}, {51, 4}, {49, 11}}, 0x02, 1},
            {{0, 9, 10, 13}, {97, 98, 101}, {0, 0}, {{37, 34}, {38, 44}, {14, 45}}, 0x02, 1},
            {{0, 3, 18, 6}, {91, 82, 94}, {0, 0}, {{49, 11}, {34, 5}, {38, 33}}, 0x02, 1},
            {{0, 17, 2, 19}, {81, 90, 79}, {0, 0}, {{50, 1}, {51, 4}, {37, 6}}, 0x02, 1},
            {{0, 11, 6, 12}, {99, 94, 100}, {0, 0}, {{37, 45}, {38, 33}, {16, 45}}, 0x02, 1},
        },
        .prims05 = {
            {{16, 0, 1, 15}, {86, 89, 88, 87}, {{25, 2}, {19, 25}, {17, 25}, {23, 2}}, 0x02, 1, {0, 0}},
            {{1, 0, 13, 12}, {100, 101, 88, 89}, {{16, 45}, {14, 45}, {17, 25}, {19, 25}}, 0x02, 1, {0, 0}},
            {{4, 2, 5, 3}, {91, 93, 90, 92}, {{49, 11}, {51, 4}, {51, 4}, {49, 11}}, 0x02, 1, {0, 0}},
            {{3, 7, 8, 4}, {92, 96, 95, 91}, {{49, 11}, {59, 42}, {58, 42}, {49, 11}}, 0x02, 1, {0, 0}},
            {{14, 5, 2, 17}, {81, 90, 93, 75}, {{50, 1}, {51, 4}, {51, 4}, {50, 1}}, 0x02, 1, {0, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4385, 4096, 4623}, 0, {192, -9716, -427}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 33, .normal_base = 102, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[2] = 1, [3] = 5, [4] = 24, [5] = 11, [16] = 9, [17] = 2},
            .bbox = {
                {-3610, -3788, -8328, 0}, {4285, 3447, 6026, 0}, {-5271, -3788, -7210, 0},
                {2323, -3788, -8721, 0}, {-2543, -3788, 6506, 0}, {-5271, 3447, -7210, 0},
            },
        },
        .vertices = {
            {1929, -1234, -6416, 0}, {-2436, -3789, -5482, 0}, {-2244, -1408, 3661, 0},
            {1989, -2577, -7404, 0}, {-1281, -2534, -7620, 0}, {3121, -3789, -4357, 0},
            {2032, -3789, -7400, 0}, {-1355, -3789, -7626, 0}, {3134, -2405, -4173, 0},
            {-2392, -3789, -3358, 0}, {3030, -3789, -2038, 0}, {2549, -3789, 978, 0},
            {-2288, -2299, -5278, 0}, {-1393, -1138, -6458, 0}, {-1517, 150, -2110, 0},
            {1510, 150, -2207, 0}, {-2475, -2157, -2992, 0}, {2789, -1534, 739, 0},
            {-2139, -3789, 708, 0}, {-2256, -1390, 633, 0}, {2199, -3789, 3837, 0},
            {2318, -1479, 3718, 0}, {-2185, -3789, 3699, 0}, {-3611, -2333, 1141, 0},
            {4285, -2402, 1139, 0}, {-1873, 661, -3786, 0}, {1787, 661, -3876, 0},
            {2463, -2152, 5222, 0}, {-2730, -2099, 5235, 0}, {-133, -2412, 6027, 0},
            {325, -788, -7089, 0}, {364, -2556, -8328, 0}, {349, -3789, -8329, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 7}, {
            {-3985, 907, 274, 0}, {3887, 1178, 531, 0}, {-3037, 1614, -2225, 0},
            {2725, 1831, -2449, 0}, {2516, 1537, 2843, 0}, {-2749, 1710, 2509, 0},
            {-33, 1907, 3625, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 26}, {
            {2765, 2567, -1594, 0}, {-3973, 277, -957, 0}, {-2935, -9, 2857, 0},
            {3080, 955, -2526, 0}, {-2808, 1050, -2791, 0}, {3623, -1830, -554, 0},
            {3128, 86, -2643, 0}, {-2826, 266, -2953, 0}, {3921, 1066, -518, 0},
            {-2984, -2668, 866, 0}, {2881, -2732, 1009, 0}, {2395, -2651, -2003, 0},
            {-3829, 1097, -953, 0}, {-2682, 2511, -1811, 0}, {-2751, 2951, -706, 0},
            {2206, 3385, -674, 0}, {-4015, 805, -91, 0}, {4019, 754, 230, 0},
            {-2219, -2550, -2313, 0}, {-3962, -690, 778, 0}, {2180, -2330, 2568, 0},
            {2650, -90, 3122, 0}, {-2400, -2358, 2336, 0}, {133, 3560, -2021, 0},
            {216, 1313, -3874, 0}, {230, 48, -4089, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {0, -4096, 0, 0}, {-361, -3365, 2308, 0}, {154, -280, -4084, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1031, 33), BAG2_COPY_IN(1032, 34), BAG2_COPY_IN(1034, 35),
            BAG2_COPY_IN(1035, 36), BAG2_COPY_IN(1036, 37), BAG2_COPY_IN(1037, 38),
        },
        .prims02 = {
            {{0, 10, 1, 9}, 135, {0, 0}, {{248, 151}, {219, 149}, {219, 150}}, 0x00, 3},
        },
        .prims03 = {
            {{20, 11, 18, 22}, 135, {{221, 155}, {221, 153}, {246, 153}, {244, 155}}, 0x00, 3},
            {{17, 10, 9, 19}, 136, {{220, 153}, {219, 150}, {248, 151}, {247, 153}}, 0x00, 3},
            {{11, 17, 19, 18}, 137, {{221, 153}, {220, 153}, {247, 153}, {246, 153}}, 0x00, 3},
            {{32, 7, 1, 6}, 135, {{243, 148}, {219, 149}, {225, 147}, {234, 147}}, 0x00, 3},
            {{5, 6, 1, 10}, 135, {{248, 151}, {219, 149}, {243, 148}, {249, 150}}, 0x00, 3},
        },
        .prims04 = {
            {{0, 29, 37, 38}, {108, 100, 101}, {0, 0}, {{32, 121}, {56, 87}, {5, 87}}, 0x02, 0},
            {{0, 29, 28, 37}, {108, 107, 100}, {0, 0}, {{32, 121}, {61, 121}, {56, 87}}, 0x02, 0},
            {{0, 28, 23, 37}, {107, 102, 100}, {0, 0}, {{5, 121}, {38, 121}, {5, 87}}, 0x02, 0},
            {{0, 38, 24, 27}, {101, 103, 106}, {0, 0}, {{5, 87}, {38, 121}, {5, 121}}, 0x02, 0},
            {{0, 38, 27, 29}, {101, 106, 108}, {0, 0}, {{5, 87}, {5, 121}, {32, 121}}, 0x02, 0},
            {{0, 25, 36, 23}, {104, 99, 102}, {0, 0}, {{75, 121}, {37, 90}, {38, 121}}, 0x02, 0},
            {{0, 26, 24, 35}, {105, 103, 98}, {0, 0}, {{74, 120}, {38, 121}, {44, 91}}, 0x02, 0},
            {{0, 15, 14, 30}, {124, 123, 132}, {0, 0}, {{207, 113}, {208, 113}, {170, 123}}, 0x00, 3},
            {{0, 14, 13, 30}, {123, 122, 132}, {0, 0}, {{208, 113}, {175, 127}, {170, 123}}, 0x00, 3},
            {{0, 13, 14, 12}, {122, 123, 121}, {0, 0}, {{175, 127}, {208, 113}, {182, 139}}, 0x00, 3},
            {{0, 35, 34, 26}, {98, 96, 105}, {0, 0}, {{44, 91}, {74, 89}, {74, 120}}, 0x02, 0},
            {{0, 38, 35, 24}, {101, 98, 103}, {0, 0}, {{5, 87}, {44, 91}, {38, 121}}, 0x02, 0},
            {{0, 23, 36, 37}, {102, 99, 100}, {0, 0}, {{38, 121}, {37, 90}, {5, 87}}, 0x02, 0},
            {{0, 19, 16, 14}, {128, 125, 123}, {0, 0}, {{229, 129}, {199, 137}, {208, 113}}, 0x00, 3},
            {{0, 16, 12, 14}, {125, 121, 123}, {0, 0}, {{199, 137}, {182, 139}, {208, 113}}, 0x00, 3},
            {{0, 9, 16, 19}, {118, 125, 128}, {0, 0}, {{199, 155}, {199, 137}, {229, 129}}, 0x00, 3},
            {{0, 25, 33, 36}, {104, 95, 99}, {0, 0}, {{75, 121}, {75, 89}, {37, 90}}, 0x02, 0},
            {{0, 17, 8, 10}, {126, 117, 119}, {0, 0}, {{230, 131}, {186, 141}, {209, 155}}, 0x00, 3},
            {{0, 12, 4, 13}, {121, 113, 122}, {0, 0}, {{182, 139}, {166, 141}, {175, 127}}, 0x00, 3},
            {{0, 0, 3, 8}, {109, 112, 117}, {0, 0}, {{175, 128}, {168, 142}, {186, 141}}, 0x00, 3},
            {{0, 8, 5, 10}, {117, 114, 119}, {0, 0}, {{186, 141}, {191, 155}, {209, 155}}, 0x00, 3},
            {{0, 15, 8, 17}, {124, 117, 126}, {0, 0}, {{207, 113}, {186, 141}, {230, 131}}, 0x00, 3},
            {{0, 0, 8, 15}, {109, 117, 124}, {0, 0}, {{175, 128}, {186, 141}, {207, 113}}, 0x00, 3},
            {{0, 30, 0, 15}, {132, 109, 124}, {0, 0}, {{170, 123}, {175, 128}, {207, 113}}, 0x00, 3},
        },
        .prims05 = {
            {{3, 31, 32, 6}, {115, 134, 133, 112}, {{168, 155}, {161, 155}, {161, 142}, {168, 142}}, 0x00, 3, {0, 0}},
            {{22, 18, 19, 2}, {111, 128, 127, 131}, {{252, 129}, {229, 129}, {230, 155}, {252, 155}}, 0x00, 3, {0, 0}},
            {{11, 20, 21, 17}, {126, 130, 129, 120}, {{230, 131}, {252, 130}, {253, 155}, {232, 155}}, 0x00, 3, {0, 0}},
            {{4, 31, 30, 13}, {122, 132, 133, 113}, {{175, 127}, {170, 123}, {161, 142}, {166, 141}}, 0x00, 3, {0, 0}},
            {{20, 22, 2, 21}, {130, 111, 131, 129}, {{252, 130}, {252, 129}, {252, 155}, {253, 155}}, 0x00, 3, {0, 0}},
            {{1, 12, 16, 9}, {118, 125, 121, 110}, {{199, 155}, {199, 137}, {182, 139}, {182, 155}}, 0x00, 3, {0, 0}},
            {{31, 4, 7, 32}, {134, 116, 113, 133}, {{161, 155}, {166, 155}, {166, 141}, {161, 142}}, 0x00, 3, {0, 0}},
            {{7, 4, 12, 1}, {110, 121, 113, 116}, {{182, 155}, {182, 139}, {166, 141}, {166, 155}}, 0x00, 3, {0, 0}},
            {{0, 30, 31, 3}, {112, 133, 132, 109}, {{168, 142}, {161, 142}, {170, 123}, {175, 128}}, 0x00, 3, {0, 0}},
            {{6, 5, 8, 3}, {112, 117, 114, 115}, {{168, 142}, {186, 141}, {191, 155}, {168, 155}}, 0x00, 3, {0, 0}},
            {{34, 33, 25, 26}, {105, 104, 95, 96}, {{73, 121}, {103, 121}, {102, 89}, {73, 90}}, 0x02, 0, {0, 0}},
        },
        .prims16 = {
            {{0, 29, 27, 21}, {0, 0, 0, 0}},
            {{0, 24, 21, 27}, {0, 0, 0, 0}},
            {{0, 28, 2, 23}, {0, 0, 0, 0}},
            {{0, 23, 14, 25}, {0, 0, 0, 0}},
            {{0, 26, 15, 24}, {0, 0, 0, 0}},
            {{0, 2, 19, 23}, {0, 0, 0, 0}},
            {{0, 24, 17, 21}, {0, 0, 0, 0}},
            {{0, 23, 19, 14}, {0, 0, 0, 0}},
            {{0, 15, 17, 24}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{15, 26, 25, 14}, {0, 0, 0, 0}},
            {{28, 29, 21, 2}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {307, -12300, 378}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 138, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 18, [5] = 5},
            .bbox = {
                {-2490, -10591, -3932, 0}, {3315, 1963, 1887, 0}, {-2693, -10591, -3614, 0},
                {3074, -10591, -4039, 0}, {-2272, -10591, 2093, 0}, {-2693, 1963, -3614, 0},
            },
        },
        .vertices = {
            {1494, -4689, -3157, 0}, {-1521, -4748, -2987, 0}, {481, 1147, 1887, 0},
            {-732, -827, 1481, 0}, {394, -827, 1493, 0}, {-855, 1151, 1860, 0},
            {-2149, -7335, -480, 0}, {-1045, -8852, 1740, 0}, {1384, -8852, 1824, 0},
            {2653, -7510, -655, 0}, {3316, -10389, -760, 0}, {-2491, -10591, -869, 0},
            {-1686, -10392, -3689, 0}, {2196, -10427, -3932, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 14}, {
            {2780, 836, -2889, 0}, {-3004, 481, -2742, 0}, {2234, -117, 3431, 0},
            {-2526, -206, 3218, 0}, {2002, -186, 3569, 0}, {-2252, -173, 3417, 0},
            {-4048, 236, 582, 0}, {-2779, 190, 3003, 0}, {2803, 496, 2945, 0}, {4027, 731, 150, 0},
            {3972, 898, 441, 0}, {-4055, 373, 445, 0}, {-3292, 512, -2383, 0},
            {3016, 836, -2642, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 1543), BAG2_COPY_OUT(11, 1547), BAG2_COPY_OUT(12, 1548),
            BAG2_COPY_OUT(13, 1549), BAG2_COPY_OUT(10, 1546), BAG2_COPY_OUT(8, 1544),
        },
        .copy_in = {
            BAG2_COPY_IN(512, 14), BAG2_COPY_IN(523, 15), BAG2_COPY_IN(524, 16),
            BAG2_COPY_IN(518, 17), BAG2_COPY_IN(519, 18), BAG2_COPY_IN(516, 19),
        },
        .prims04 = {
            {{0, 8, 19, 9}, {146, 66, 147}, {0, 0}, {{59, 42}, {37, 6}, {37, 34}}, 0x02, 1},
            {{0, 1, 15, 18}, {139, 73, 69}, {0, 0}, {{19, 25}, {25, 2}, {34, 5}}, 0x02, 1},
            {{0, 19, 16, 0}, {66, 74, 138}, {0, 0}, {{37, 6}, {23, 2}, {17, 25}}, 0x02, 1},
            {{0, 18, 5, 3}, {69, 143, 141}, {0, 0}, {{34, 5}, {51, 4}, {49, 11}}, 0x02, 1},
            {{0, 11, 6, 7}, {149, 144, 145}, {0, 0}, {{37, 45}, {38, 33}, {58, 42}}, 0x02, 1},
            {{0, 9, 10, 8}, {147, 148, 146}, {0, 0}, {{37, 34}, {38, 44}, {59, 42}}, 0x02, 1},
            {{0, 8, 4, 19}, {146, 142, 66}, {0, 0}, {{59, 42}, {49, 11}, {37, 6}}, 0x02, 1},
            {{0, 9, 0, 13}, {147, 138, 151}, {0, 0}, {{37, 34}, {17, 25}, {14, 45}}, 0x02, 1},
            {{0, 3, 7, 6}, {141, 145, 144}, {0, 0}, {{49, 11}, {58, 42}, {38, 33}}, 0x02, 1},
            {{0, 0, 9, 19}, {138, 147, 66}, {0, 0}, {{17, 25}, {37, 34}, {37, 6}}, 0x02, 1},
            {{0, 1, 6, 12}, {139, 144, 150}, {0, 0}, {{19, 25}, {38, 33}, {16, 45}}, 0x02, 1},
            {{0, 18, 6, 1}, {69, 144, 139}, {0, 0}, {{34, 5}, {38, 33}, {19, 25}}, 0x02, 1},
            {{0, 14, 5, 18}, {62, 143, 69}, {0, 0}, {{50, 1}, {51, 4}, {34, 5}}, 0x02, 1},
            {{0, 4, 2, 19}, {142, 140, 66}, {0, 0}, {{49, 11}, {51, 4}, {37, 6}}, 0x02, 1},
            {{0, 13, 10, 9}, {151, 148, 147}, {0, 0}, {{14, 45}, {38, 44}, {37, 34}}, 0x02, 1},
            {{0, 6, 18, 3}, {144, 69, 141}, {0, 0}, {{38, 33}, {34, 5}, {49, 11}}, 0x02, 1},
            {{0, 19, 2, 17}, {66, 140, 68}, {0, 0}, {{37, 6}, {51, 4}, {50, 1}}, 0x02, 1},
            {{0, 12, 6, 11}, {150, 144, 149}, {0, 0}, {{16, 45}, {38, 33}, {37, 45}}, 0x02, 1},
        },
        .prims05 = {
            {{16, 15, 1, 0}, {138, 139, 73, 74}, {{17, 25}, {19, 25}, {25, 2}, {23, 2}}, 0x02, 1, {0, 0}},
            {{1, 12, 13, 0}, {138, 151, 150, 139}, {{17, 25}, {14, 45}, {16, 45}, {19, 25}}, 0x02, 1, {0, 0}},
            {{4, 3, 5, 2}, {140, 143, 141, 142}, {{51, 4}, {51, 4}, {49, 11}, {49, 11}}, 0x02, 1, {0, 0}},
            {{3, 4, 8, 7}, {145, 146, 142, 141}, {{58, 42}, {59, 42}, {49, 11}, {49, 11}}, 0x02, 1, {0, 0}},
            {{14, 17, 2, 5}, {143, 140, 68, 62}, {{51, 4}, {51, 4}, {50, 1}, {50, 1}}, 0x02, 1, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4385, 4096, 4623}, 0, {192, -9716, 427}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 33, .normal_base = 152, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[2] = 1, [3] = 5, [4] = 24, [5] = 11, [16] = 9, [17] = 2},
            .bbox = {
                {-3610, -3788, -6026, 0}, {4285, 3447, 8328, 0}, {-5271, -3788, 7210, 0},
                {-2543, -3788, -6506, 0}, {2323, -3788, 8721, 0}, {-5271, 3447, 7210, 0},
            },
        },
        .vertices = {
            {1929, -1234, 6416, 0}, {-2436, -3789, 5482, 0}, {-2244, -1408, -3661, 0},
            {1989, -2577, 7404, 0}, {-1281, -2534, 7620, 0}, {3121, -3789, 4357, 0},
            {2032, -3789, 7400, 0}, {-1355, -3789, 7626, 0}, {3134, -2405, 4173, 0},
            {-2392, -3789, 3358, 0}, {3030, -3789, 2038, 0}, {2549, -3789, -978, 0},
            {-2288, -2299, 5278, 0}, {-1393, -1138, 6458, 0}, {-1517, 150, 2110, 0},
            {1510, 150, 2207, 0}, {-2475, -2157, 2992, 0}, {2789, -1534, -739, 0},
            {-2139, -3789, -708, 0}, {-2256, -1390, -633, 0}, {2199, -3789, -3837, 0},
            {2318, -1479, -3718, 0}, {-2185, -3789, -3699, 0}, {-3611, -2333, -1141, 0},
            {4285, -2402, -1139, 0}, {-1873, 661, 3786, 0}, {1787, 661, 3876, 0},
            {2463, -2152, -5222, 0}, {-2730, -2099, -5235, 0}, {-133, -2412, -6027, 0},
            {325, -788, 7089, 0}, {364, -2556, 8328, 0}, {349, -3789, 8329, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 7}, {
            {-3985, 907, -274, 0}, {3887, 1178, -531, 0}, {-3037, 1614, 2225, 0},
            {2725, 1831, 2449, 0}, {2516, 1537, -2843, 0}, {-2749, 1710, -2509, 0},
            {-33, 1907, -3625, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 26}, {
            {2765, 2567, 1594, 0}, {-3973, 277, 957, 0}, {-2935, -9, -2857, 0},
            {3080, 955, 2526, 0}, {-2808, 1050, 2791, 0}, {3623, -1830, 554, 0},
            {3128, 86, 2643, 0}, {-2826, 266, 2953, 0}, {3921, 1066, 518, 0},
            {-2984, -2668, -866, 0}, {2881, -2732, -1009, 0}, {2395, -2651, 2003, 0},
            {-3829, 1097, 953, 0}, {-2682, 2511, 1811, 0}, {-2751, 2951, 706, 0},
            {2206, 3385, 674, 0}, {-4015, 805, 91, 0}, {4019, 754, -230, 0},
            {-2219, -2550, 2313, 0}, {-3962, -690, -778, 0}, {2180, -2330, -2568, 0},
            {2650, -90, -3122, 0}, {-2400, -2358, -2336, 0}, {133, 3560, 2021, 0},
            {216, 1313, 3874, 0}, {230, 48, 4089, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {0, -4096, 0, 0}, {-361, -3365, -2308, 0}, {154, -280, 4084, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1543, 33), BAG2_COPY_IN(1544, 34), BAG2_COPY_IN(1546, 35),
            BAG2_COPY_IN(1547, 36), BAG2_COPY_IN(1548, 37), BAG2_COPY_IN(1549, 38),
        },
        .prims02 = {
            {{0, 9, 5, 10}, 185, {0, 0}, {{219, 150}, {249, 150}, {248, 151}}, 0x00, 3},
        },
        .prims03 = {
            {{20, 22, 18, 11}, 185, {{246, 153}, {221, 153}, {221, 155}, {244, 155}}, 0x00, 3},
            {{17, 19, 9, 10}, 186, {{248, 151}, {219, 150}, {220, 153}, {247, 153}}, 0x00, 3},
            {{11, 18, 19, 17}, 187, {{247, 153}, {220, 153}, {221, 153}, {246, 153}}, 0x00, 3},
            {{32, 6, 5, 7}, 185, {{225, 147}, {249, 150}, {243, 148}, {234, 147}}, 0x00, 3},
            {{1, 7, 5, 9}, 185, {{219, 150}, {249, 150}, {225, 147}, {219, 149}}, 0x00, 3},
        },
        .prims04 = {
            {{0, 38, 37, 29}, {151, 150, 158}, {0, 0}, {{5, 87}, {56, 87}, {32, 121}}, 0x02, 0},
            {{0, 37, 28, 29}, {150, 157, 158}, {0, 0}, {{56, 87}, {61, 121}, {32, 121}}, 0x02, 0},
            {{0, 37, 23, 28}, {150, 152, 157}, {0, 0}, {{5, 87}, {38, 121}, {5, 121}}, 0x02, 0},
            {{0, 27, 24, 38}, {156, 153, 151}, {0, 0}, {{5, 121}, {38, 121}, {5, 87}}, 0x02, 0},
            {{0, 29, 27, 38}, {158, 156, 151}, {0, 0}, {{32, 121}, {5, 121}, {5, 87}}, 0x02, 0},
            {{0, 23, 36, 25}, {152, 149, 154}, {0, 0}, {{38, 121}, {37, 90}, {75, 121}}, 0x02, 0},
            {{0, 35, 24, 26}, {148, 153, 155}, {0, 0}, {{44, 91}, {38, 121}, {74, 120}}, 0x02, 0},
            {{0, 30, 14, 15}, {182, 173, 174}, {0, 0}, {{170, 123}, {208, 113}, {207, 113}}, 0x00, 3},
            {{0, 30, 13, 14}, {182, 172, 173}, {0, 0}, {{170, 123}, {175, 127}, {208, 113}}, 0x00, 3},
            {{0, 12, 14, 13}, {171, 173, 172}, {0, 0}, {{182, 139}, {208, 113}, {175, 127}}, 0x00, 3},
            {{0, 26, 34, 35}, {155, 146, 148}, {0, 0}, {{74, 120}, {74, 89}, {44, 91}}, 0x02, 0},
            {{0, 24, 35, 38}, {153, 148, 151}, {0, 0}, {{38, 121}, {44, 91}, {5, 87}}, 0x02, 0},
            {{0, 37, 36, 23}, {150, 149, 152}, {0, 0}, {{5, 87}, {37, 90}, {38, 121}}, 0x02, 0},
            {{0, 14, 16, 19}, {173, 175, 178}, {0, 0}, {{208, 113}, {199, 137}, {229, 129}}, 0x00, 3},
            {{0, 14, 12, 16}, {173, 171, 175}, {0, 0}, {{208, 113}, {182, 139}, {199, 137}}, 0x00, 3},
            {{0, 19, 16, 9}, {178, 175, 168}, {0, 0}, {{229, 129}, {199, 137}, {199, 155}}, 0x00, 3},
            {{0, 36, 33, 25}, {149, 145, 154}, {0, 0}, {{37, 90}, {75, 89}, {75, 121}}, 0x02, 0},
            {{0, 10, 8, 17}, {169, 167, 176}, {0, 0}, {{209, 155}, {186, 141}, {230, 131}}, 0x00, 3},
            {{0, 13, 4, 12}, {172, 163, 171}, {0, 0}, {{175, 127}, {166, 141}, {182, 139}}, 0x00, 3},
            {{0, 8, 3, 0}, {167, 162, 159}, {0, 0}, {{186, 141}, {168, 142}, {175, 128}}, 0x00, 3},
            {{0, 10, 5, 8}, {169, 164, 167}, {0, 0}, {{209, 155}, {191, 155}, {186, 141}}, 0x00, 3},
            {{0, 17, 8, 15}, {176, 167, 174}, {0, 0}, {{230, 131}, {186, 141}, {207, 113}}, 0x00, 3},
            {{0, 15, 8, 0}, {174, 167, 159}, {0, 0}, {{207, 113}, {186, 141}, {175, 128}}, 0x00, 3},
            {{0, 15, 0, 30}, {174, 159, 182}, {0, 0}, {{207, 113}, {175, 128}, {170, 123}}, 0x00, 3},
        },
        .prims05 = {
            {{3, 6, 32, 31}, {183, 184, 165, 162}, {{161, 142}, {161, 155}, {168, 155}, {168, 142}}, 0x00, 3, {0, 0}},
            {{22, 2, 19, 18}, {177, 178, 161, 181}, {{230, 155}, {229, 129}, {252, 129}, {252, 155}}, 0x00, 3, {0, 0}},
            {{11, 17, 21, 20}, {179, 180, 176, 170}, {{253, 155}, {252, 130}, {230, 131}, {232, 155}}, 0x00, 3, {0, 0}},
            {{4, 13, 30, 31}, {183, 182, 172, 163}, {{161, 142}, {170, 123}, {175, 127}, {166, 141}}, 0x00, 3, {0, 0}},
            {{20, 21, 2, 22}, {181, 161, 180, 179}, {{252, 155}, {252, 129}, {252, 130}, {253, 155}}, 0x00, 3, {0, 0}},
            {{1, 9, 16, 12}, {171, 175, 168, 160}, {{182, 139}, {199, 137}, {199, 155}, {182, 155}}, 0x00, 3, {0, 0}},
            {{31, 32, 7, 4}, {163, 166, 184, 183}, {{166, 141}, {166, 155}, {161, 155}, {161, 142}}, 0x00, 3, {0, 0}},
            {{7, 1, 12, 4}, {163, 171, 160, 166}, {{166, 141}, {182, 139}, {182, 155}, {166, 155}}, 0x00, 3, {0, 0}},
            {{0, 3, 31, 30}, {182, 183, 162, 159}, {{170, 123}, {161, 142}, {168, 142}, {175, 128}}, 0x00, 3, {0, 0}},
            {{6, 3, 8, 5}, {164, 167, 162, 165}, {{191, 155}, {186, 141}, {168, 142}, {168, 155}}, 0x00, 3, {0, 0}},
            {{34, 26, 25, 33}, {145, 154, 155, 146}, {{102, 89}, {103, 121}, {73, 121}, {73, 90}}, 0x02, 0, {0, 0}},
        },
        .prims16 = {
            {{0, 21, 27, 29}, {0, 0, 0, 0}},
            {{0, 27, 21, 24}, {0, 0, 0, 0}},
            {{0, 23, 2, 28}, {0, 0, 0, 0}},
            {{0, 25, 14, 23}, {0, 0, 0, 0}},
            {{0, 24, 15, 26}, {0, 0, 0, 0}},
            {{0, 23, 19, 2}, {0, 0, 0, 0}},
            {{0, 21, 17, 24}, {0, 0, 0, 0}},
            {{0, 14, 19, 23}, {0, 0, 0, 0}},
            {{0, 24, 17, 15}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{15, 14, 25, 26}, {0, 0, 0, 0}},
            {{28, 2, 21, 29}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {307, -12300, -378}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 6, .normal_base = 188, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 0,
            .prim_count = {[4] = 2},
            .bbox = {
                {-110, -632, -2498, 0}, {110, 3619, 2955, 0}, {-110, -632, -2498, 0},
                {110, -632, -2498, 0}, {-110, -632, 2955, 0}, {-110, 3619, -2498, 0},
            },
        },
        .vertices = {
            {-98, 2196, 1210, 0}, {110, 3619, -1521, 0}, {98, 2196, 1210, 0}, {0, -633, 2956, 0},
            {-110, 3619, -1521, 0}, {0, 183, -2498, 0},
        },
        .group0 = { {{114, 113, 114, 0}, 1}, {
            {0, 1121, -3940, 0},
        } },
        .group1 = { {{114, 113, 114, 0}, 1}, {
            {0, 2151, 3486, 0},
        } },
        .group2 = { {{114, 114, 114, 0}, 4}, {
            {0, 2151, 3486, 0}, {0, 2151, 3486, 0}, {0, 1121, -3940, 0}, {0, 1121, -3940, 0},
        } },
        .group3 = { {{168, 133, 99, 0}, 4}, {
            {0, 2151, 3486, 0}, {0, 1121, -3940, 0}, {0, 2151, 3486, 0}, {0, 1121, -3940, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(0, 2048), BAG2_COPY_OUT(2, 2050),
            BAG2_COPY_OUT(5, 2053), BAG2_COPY_OUT(4, 2052), BAG2_COPY_OUT(1, 2049),
        },
        .prims04 = {
            {{0, 5, 1, 4}, {188, 188, 188}, {0, 0}, {{46, 162}, {44, 244}, {47, 244}}, 0x00, 4},
            {{0, 3, 0, 2}, {189, 189, 189}, {0, 0}, {{118, 222}, {116, 190}, {119, 190}}, 0x00, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4570, 24}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 198, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 12, .copy_in_count = 10,
            .prim_count = {[4] = 34, [5] = 6},
            .bbox = {
                {0, -3517, -3274, 0}, {4255, 3619, 2866, 0}, {0, -3517, 2866, 0},
                {0, -3517, -3274, 0}, {4255, -3517, 2866, 0}, {0, 3619, 2866, 0},
            },
        },
        .vertices = {
            {4060, 2788, 1997, 0}, {1648, -195, 2867, 0}, {757, 2428, -861, 0},
            {1427, 2426, 2307, 0}, {933, -848, -3274, 0}, {2644, -1388, -2514, 0},
            {693, -1434, -3086, 0}, {3353, 2998, 738, 0}, {3346, 2585, 1623, 0},
            {1331, 3356, 231, 0}, {943, 3619, 939, 0}, {391, 2323, -1326, 0}, {4220, 2172, -344, 0},
            {4220, 2262, 1623, 0}, {4256, 2675, 738, 0}, {4240, -615, 96, 0}, {4060, 3435, 738, 0},
            {4060, 2856, -546, 0}, {2983, -721, -2702, 0}, {3360, 2496, -344, 0},
            {3962, -278, -1073, 0}, {4120, -73, 1596, 0}, {3689, 1390, 1875, 0},
            {3712, 1382, -1487, 0},
        },
        .group0 = { {{114, 114, 114, 0}, 4}, {
            {263, 1421, 3833, 0}, {-203, 4086, -197, 0}, {-167, 2587, 3171, 0},
            {1057, 3940, 367, 0},
        } },
        .group1 = { {{114, 114, 114, 0}, 11}, {
            {291, 3598, -1935, 0}, {63, 838, -4009, 0}, {2411, -1515, -2944, 0},
            {337, -581, -4041, 0}, {-203, 4086, -197, 0}, {836, 3565, -1836, 0},
            {1057, 3940, 367, 0}, {-321, 2835, -2939, 0}, {2570, -550, -3141, 0},
            {-301, 3424, -2228, 0}, {837, 2135, -3394, 0},
        } },
        .group2 = { {{114, 114, 114, 0}, 14}, {
            {1306, 1450, 3601, 0}, {673, -63, 4040, 0}, {263, 1421, 3833, 0},
            {2411, -1515, -2944, 0}, {-167, 2587, 3171, 0}, {3874, 621, -1177, 0},
            {3712, -39, 1731, 0}, {3989, 931, 27, 0}, {3735, -1651, -318, 0},
            {2570, -550, -3141, 0}, {3498, -1224, -1744, 0}, {2555, -1154, 2986, 0},
            {1177, 247, 3916, 0}, {2513, 1370, -2930, 0},
        } },
        .group3 = { {{114, 113, 114, 0}, 8}, {
            {1306, 1450, 3601, 0}, {-203, 4086, -197, 0}, {-167, 2587, 3171, 0},
            {-2121, 3503, 66, 0}, {-2044, 2797, -2185, 0}, {-301, 3424, -2228, 0},
            {1177, 247, 3916, 0}, {837, 2135, -3394, 0},
        } },
        .group4 = { {{168, 133, 99, 0}, 12}, {
            {291, 3598, -1935, 0}, {836, 3565, -1836, 0}, {1057, 3940, 367, 0},
            {-321, 2835, -2939, 0}, {3874, 621, -1177, 0}, {3712, -39, 1731, 0}, {3989, 931, 27, 0},
            {3735, -1651, -318, 0}, {3498, -1224, -1744, 0}, {2555, -1154, 2986, 0},
            {1177, 247, 3916, 0}, {1387, 1944, -3328, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 2315), BAG2_COPY_OUT(2, 2306), BAG2_COPY_OUT(9, 2313),
            BAG2_COPY_OUT(10, 2314), BAG2_COPY_OUT(14, 2318), BAG2_COPY_OUT(13, 2317),
            BAG2_COPY_OUT(22, 2326), BAG2_COPY_OUT(21, 2325), BAG2_COPY_OUT(15, 2319),
            BAG2_COPY_OUT(20, 2324), BAG2_COPY_OUT(23, 2327), BAG2_COPY_OUT(12, 2316),
        },
        .copy_in = {
            BAG2_COPY_IN(256, 24), BAG2_COPY_IN(2048, 25), BAG2_COPY_IN(258, 26),
            BAG2_COPY_IN(2051, 27), BAG2_COPY_IN(259, 28), BAG2_COPY_IN(2052, 29),
            BAG2_COPY_IN(2053, 30), BAG2_COPY_IN(262, 31), BAG2_COPY_IN(263, 32),
            BAG2_COPY_IN(265, 33),
        },
        .prims04 = {
            {{0, 8, 3, 29}, {200, 198, 192}, {0, 0}, {{9, 223}, {34, 215}, {45, 243}}, 0x00, 4},
            {{0, 6, 27, 33}, {205, 191, 55}, {0, 0}, {{108, 231}, {118, 222}, {118, 240}}, 0x00, 4},
            {{0, 19, 2, 11}, {211, 202, 209}, {0, 0}, {{73, 186}, {110, 187}, {112, 188}}, 0x00, 4},
            {{0, 9, 19, 7}, {207, 211, 206}, {0, 0}, {{100, 175}, {73, 186}, {73, 177}}, 0x00, 4},
            {{0, 7, 10, 9}, {206, 208, 207}, {0, 0}, {{73, 177}, {107, 172}, {100, 175}}, 0x00, 4},
            {{0, 15, 28, 32}, {221, 49, 53}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 11, 25, 27}, {209, 190, 191}, {0, 0}, {{112, 188}, {116, 190}, {118, 222}}, 0x00, 4},
            {{0, 28, 20, 5}, {49, 223, 216}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 6, 4, 27}, {205, 203, 191}, {0, 0}, {{108, 231}, {105, 224}, {118, 222}}, 0x00, 4},
            {{0, 20, 18, 5}, {223, 222, 216}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 1, 31, 30}, {214, 52, 193}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 20, 28, 15}, {223, 49, 221}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 3, 8, 22}, {215, 217, 225}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 3, 1, 30}, {215, 214, 193}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 5, 24, 28}, {216, 47, 49}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 6, 24, 5}, {205, 47, 204}, {0, 0}, {{108, 231}, {94, 242}, {79, 231}}, 0x00, 4},
            {{0, 31, 1, 21}, {52, 214, 224}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 29, 3, 30}, {192, 198, 193}, {0, 0}, {{45, 243}, {34, 215}, {46, 165}}, 0x00, 4},
            {{0, 24, 6, 33}, {47, 205, 55}, {0, 0}, {{94, 242}, {108, 231}, {118, 240}}, 0x00, 4},
            {{0, 4, 18, 23}, {203, 210, 212}, {0, 0}, {{105, 224}, {77, 223}, {69, 199}}, 0x00, 4},
            {{0, 18, 20, 23}, {222, 223, 226}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 22, 21, 1}, {225, 224, 214}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 31, 26, 30}, {52, 39, 193}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 21, 32, 31}, {224, 53, 52}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 9, 2, 19}, {207, 202, 211}, {0, 0}, {{100, 175}, {110, 187}, {73, 186}}, 0x00, 4},
            {{0, 32, 21, 15}, {53, 224, 221}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 4, 23, 11}, {203, 212, 209}, {0, 0}, {{105, 224}, {69, 199}, {112, 188}}, 0x00, 4},
            {{0, 23, 19, 11}, {212, 211, 209}, {0, 0}, {{69, 199}, {73, 186}, {112, 188}}, 0x00, 4},
            {{0, 11, 27, 4}, {209, 191, 203}, {0, 0}, {{112, 188}, {118, 222}, {105, 224}}, 0x00, 4},
            {{0, 22, 1, 3}, {225, 214, 215}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 8, 0, 22}, {229, 227, 233}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
            {{0, 0, 13, 22}, {213, 219, 225}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
            {{0, 23, 12, 17}, {226, 218, 218}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
            {{0, 19, 23, 17}, {232, 234, 231}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
        },
        .prims05 = {
            {{10, 7, 8, 29}, {192, 200, 199, 201}, {{45, 243}, {9, 223}, {2, 243}, {33, 250}}, 0x00, 4, {0, 0}},
            {{6, 5, 18, 4}, {203, 210, 204, 205}, {{105, 224}, {77, 223}, {79, 231}, {108, 231}}, 0x00, 4, {0, 0}},
            {{8, 7, 16, 0}, {227, 230, 228, 229}, {{13, 190}, {13, 205}, {34, 214}, {34, 201}}, 0x00, 4, {0, 0}},
            {{7, 19, 17, 16}, {230, 231, 232, 228}, {{13, 190}, {13, 205}, {34, 214}, {34, 201}}, 0x00, 4, {0, 0}},
            {{13, 0, 16, 14}, {220, 220, 213, 219}, {{13, 205}, {34, 214}, {34, 201}, {13, 190}}, 0x00, 4, {0, 0}},
            {{14, 16, 17, 12}, {218, 218, 220, 220}, {{13, 205}, {34, 214}, {34, 201}, {13, 190}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 247, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 12, .copy_in_count = 10,
            .prim_count = {[4] = 34, [5] = 6},
            .bbox = {
                {0, -3517, -2866, 0}, {4255, 3619, 3274, 0}, {0, -3517, 3274, 0},
                {0, -3517, -2866, 0}, {4255, -3517, 3274, 0}, {0, 3619, 3274, 0},
            },
        },
        .vertices = {
            {4060, 3435, -738, 0}, {4060, 2856, 546, 0}, {1648, -195, -2867, 0},
            {757, 2428, 861, 0}, {1427, 2426, -2307, 0}, {933, -848, 3274, 0},
            {2983, -721, 2702, 0}, {2644, -1388, 2514, 0}, {693, -1434, 3086, 0},
            {943, 3619, -939, 0}, {391, 2323, 1326, 0}, {4220, 2172, 344, 0},
            {4220, 2262, -1623, 0}, {4256, 2675, -738, 0}, {3962, -278, 1073, 0},
            {4120, -73, -1596, 0}, {3712, 1382, 1487, 0}, {4060, 2788, -1997, 0},
            {3353, 2998, -738, 0}, {3346, 2585, -1623, 0}, {3360, 2496, 344, 0},
            {1331, 3356, -231, 0}, {4240, -615, -96, 0}, {3689, 1390, -1875, 0},
        },
        .group0 = { {{114, 113, 114, 0}, 11}, {
            {291, 3598, 1935, 0}, {63, 838, 4009, 0}, {2570, -550, 3141, 0}, {2411, -1515, 2944, 0},
            {337, -581, 4041, 0}, {1057, 3940, -367, 0}, {-321, 2835, 2939, 0},
            {837, 2135, 3394, 0}, {-203, 4086, 197, 0}, {-301, 3424, 2228, 0}, {836, 3565, 1836, 0},
        } },
        .group1 = { {{114, 113, 114, 0}, 4}, {
            {263, 1421, -3833, 0}, {1057, 3940, -367, 0}, {-203, 4086, 197, 0},
            {-167, 2587, -3171, 0},
        } },
        .group2 = { {{114, 113, 114, 0}, 14}, {
            {3989, 931, -27, 0}, {3874, 621, 1177, 0}, {673, -63, -4040, 0}, {263, 1421, -3833, 0},
            {2570, -550, 3141, 0}, {2411, -1515, 2944, 0}, {3712, -39, -1731, 0},
            {3498, -1224, 1744, 0}, {2555, -1154, -2986, 0}, {2513, 1370, 2930, 0},
            {1306, 1450, -3601, 0}, {-167, 2587, -3171, 0}, {3735, -1651, 318, 0},
            {1177, 247, -3916, 0},
        } },
        .group3 = { {{114, 113, 114, 0}, 8}, {
            {-2121, 3503, -66, 0}, {-2044, 2797, 2185, 0}, {837, 2135, 3394, 0},
            {1306, 1450, -3601, 0}, {-203, 4086, 197, 0}, {-167, 2587, -3171, 0},
            {-301, 3424, 2228, 0}, {1177, 247, -3916, 0},
        } },
        .group4 = { {{168, 133, 99, 0}, 12}, {
            {291, 3598, 1935, 0}, {1057, 3940, -367, 0}, {-321, 2835, 2939, 0},
            {3874, 621, 1177, 0}, {3712, -39, -1731, 0}, {3989, 931, -27, 0},
            {3498, -1224, 1744, 0}, {2555, -1154, -2986, 0}, {1387, 1944, 3328, 0},
            {836, 3565, 1836, 0}, {3735, -1651, 318, 0}, {1177, 247, -3916, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(10, 2570), BAG2_COPY_OUT(3, 2563), BAG2_COPY_OUT(21, 2581),
            BAG2_COPY_OUT(9, 2569), BAG2_COPY_OUT(13, 2573), BAG2_COPY_OUT(12, 2572),
            BAG2_COPY_OUT(23, 2583), BAG2_COPY_OUT(15, 2575), BAG2_COPY_OUT(22, 2582),
            BAG2_COPY_OUT(14, 2574), BAG2_COPY_OUT(16, 2576), BAG2_COPY_OUT(11, 2571),
        },
        .copy_in = {
            BAG2_COPY_IN(257, 24), BAG2_COPY_IN(2049, 25), BAG2_COPY_IN(2050, 26),
            BAG2_COPY_IN(258, 27), BAG2_COPY_IN(2051, 28), BAG2_COPY_IN(260, 29),
            BAG2_COPY_IN(261, 30), BAG2_COPY_IN(2053, 31), BAG2_COPY_IN(264, 32),
            BAG2_COPY_IN(265, 33),
        },
        .prims04 = {
            {{0, 33, 8, 24}, {61, 251, 56}, {0, 0}, {{117, 240}, {127, 231}, {141, 241}}, 0x00, 4},
            {{0, 31, 4, 25}, {188, 258, 188}, {0, 0}, {{46, 165}, {34, 215}, {45, 243}}, 0x00, 4},
            {{0, 15, 2, 29}, {270, 264, 58}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 7, 24, 8}, {250, 56, 251}, {0, 0}, {{156, 230}, {141, 241}, {127, 231}}, 0x00, 4},
            {{0, 32, 24, 7}, {60, 56, 250}, {0, 0}, {{152, 254}, {141, 241}, {156, 230}}, 0x00, 4},
            {{0, 31, 2, 4}, {188, 264, 265}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 23, 19, 4}, {275, 273, 265}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 22, 32, 14}, {274, 60, 269}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 31, 29, 2}, {188, 58, 264}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 7, 6, 14}, {267, 266, 269}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 28, 5, 8}, {189, 248, 251}, {0, 0}, {{117, 221}, {130, 224}, {127, 231}}, 0x00, 4},
            {{0, 7, 14, 32}, {267, 269, 60}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 28, 26, 10}, {189, 189, 253}, {0, 0}, {{117, 221}, {119, 189}, {123, 188}}, 0x00, 4},
            {{0, 30, 32, 22}, {59, 60, 274}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 21, 9, 18}, {257, 252, 255}, {0, 0}, {{135, 175}, {128, 172}, {162, 176}}, 0x00, 4},
            {{0, 18, 20, 21}, {255, 256, 257}, {0, 0}, {{162, 176}, {162, 186}, {135, 175}}, 0x00, 4},
            {{0, 10, 3, 20}, {253, 247, 256}, {0, 0}, {{123, 188}, {125, 187}, {162, 186}}, 0x00, 4},
            {{0, 33, 28, 8}, {61, 189, 251}, {0, 0}, {{117, 240}, {117, 221}, {127, 231}}, 0x00, 4},
            {{0, 25, 4, 19}, {188, 258, 261}, {0, 0}, {{45, 243}, {34, 215}, {9, 223}}, 0x00, 4},
            {{0, 16, 6, 5}, {254, 249, 248}, {0, 0}, {{167, 199}, {158, 222}, {130, 224}}, 0x00, 4},
            {{0, 16, 14, 6}, {271, 269, 266}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 23, 12, 17}, {275, 268, 272}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
            {{0, 2, 15, 23}, {264, 270, 275}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 1, 11, 16}, {263, 263, 271}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
            {{0, 31, 27, 29}, {188, 57, 58}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 29, 30, 15}, {58, 59, 270}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 20, 3, 21}, {256, 247, 257}, {0, 0}, {{162, 186}, {125, 187}, {135, 175}}, 0x00, 4},
            {{0, 22, 15, 30}, {274, 270, 59}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 10, 16, 5}, {253, 254, 248}, {0, 0}, {{123, 188}, {167, 199}, {130, 224}}, 0x00, 4},
            {{0, 10, 20, 16}, {253, 256, 254}, {0, 0}, {{123, 188}, {162, 186}, {167, 199}}, 0x00, 4},
            {{0, 5, 28, 10}, {248, 189, 253}, {0, 0}, {{130, 224}, {117, 221}, {123, 188}}, 0x00, 4},
            {{0, 4, 2, 23}, {265, 264, 275}, {0, 0}, {{26, 223}, {3, 223}, {15, 190}}, 0x00, 4},
            {{0, 1, 16, 20}, {277, 278, 282}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
            {{0, 23, 17, 19}, {283, 279, 281}, {0, 0}, {{34, 214}, {13, 205}, {13, 190}}, 0x00, 4},
        },
        .prims05 = {
            {{8, 5, 6, 7}, {250, 249, 248, 251}, {{156, 230}, {158, 222}, {130, 224}, {127, 231}}, 0x00, 4, {0, 0}},
            {{9, 25, 19, 18}, {260, 261, 188, 259}, {{2, 243}, {9, 223}, {45, 243}, {33, 250}}, 0x00, 4, {0, 0}},
            {{13, 11, 1, 0}, {262, 263, 263, 262}, {{13, 190}, {13, 205}, {34, 214}, {34, 201}}, 0x00, 4, {0, 0}},
            {{19, 17, 0, 18}, {280, 276, 279, 281}, {{13, 205}, {34, 214}, {34, 201}, {13, 190}}, 0x00, 4, {0, 0}},
            {{18, 0, 1, 20}, {282, 277, 276, 280}, {{13, 205}, {34, 214}, {34, 201}, {13, 190}}, 0x00, 4, {0, 0}},
            {{12, 13, 0, 17}, {272, 262, 262, 268}, {{13, 190}, {13, 205}, {34, 214}, {34, 201}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 8, .normal_base = 296, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 12,
            .prim_count = {[6] = 16, [7] = 2},
            .bbox = {
                {-1740, -1931, -1770, 0}, {1740, 1918, 1951, 0}, {-2382, -1931, 256, 0},
                {-120, -1931, -2238, 0}, {52, -1931, 2463, 0}, {-2382, 1918, 256, 0},
            },
        },
        .vertices = {
            {500, 288, 1804, 0}, {-500, 288, 1804, 0}, {-758, 1918, -1303, 0},
            {-1322, 885, 1063, 0}, {1322, 885, 1063, 0}, {1576, 1506, 206, 0},
            {-1576, 1506, 206, 0}, {758, 1918, -1303, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 8}, {
            {1584, -272, 3767, 0}, {-1584, -272, 3767, 0}, {-2215, 596, -3394, 0},
            {-2930, 217, 2854, 0}, {2930, 217, 2854, 0}, {3983, 473, -828, 0},
            {-3983, 473, -828, 0}, {2215, 596, -3394, 0},
        } },
        .group1 = { {{68, 28, 18, 0}, 2}, {
            {-2215, 596, -3394, 0}, {2215, 596, -3394, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 2817), BAG2_COPY_OUT(3, 2819), BAG2_COPY_OUT(6, 2822),
            BAG2_COPY_OUT(2, 2818), BAG2_COPY_OUT(7, 2823), BAG2_COPY_OUT(5, 2821),
            BAG2_COPY_OUT(4, 2820), BAG2_COPY_OUT(0, 2816),
        },
        .copy_in = {
            BAG2_COPY_IN(2570, 8), BAG2_COPY_IN(2313, 9), BAG2_COPY_IN(2581, 10),
            BAG2_COPY_IN(2306, 11), BAG2_COPY_IN(2563, 12), BAG2_COPY_IN(2315, 13),
            BAG2_COPY_IN(2314, 14), BAG2_COPY_IN(2569, 15), BAG2_COPY_IN(2052, 16),
            BAG2_COPY_IN(2049, 17), BAG2_COPY_IN(2050, 18), BAG2_COPY_IN(2048, 19),
        },
        .prims06 = {
            {{0, 5, 7, 15}, {301, 303, 285}, {0, 0}},
            {{0, 10, 5, 15}, {293, 301, 285}, {0, 0}},
            {{0, 4, 5, 10}, {300, 301, 293}, {0, 0}},
            {{0, 9, 6, 3}, {236, 302, 299}, {0, 0}},
            {{0, 10, 12, 4}, {293, 284, 300}, {0, 0}},
            {{0, 3, 19, 13}, {299, 194, 238}, {0, 0}},
            {{0, 4, 8, 18}, {300, 286, 196}, {0, 0}},
            {{0, 12, 8, 4}, {284, 286, 300}, {0, 0}},
            {{0, 14, 6, 9}, {237, 302, 236}, {0, 0}},
            {{0, 3, 13, 11}, {299, 238, 235}, {0, 0}},
            {{0, 1, 19, 3}, {297, 194, 299}, {0, 0}},
            {{0, 14, 2, 6}, {237, 298, 302}, {0, 0}},
            {{0, 2, 14, 16}, {298, 237, 197}, {0, 0}},
            {{0, 7, 17, 15}, {303, 195, 285}, {0, 0}},
            {{0, 3, 11, 9}, {299, 235, 236}, {0, 0}},
            {{0, 18, 0, 4}, {196, 296, 300}, {0, 0}},
        },
        .prims07 = {
            {{16, 17, 7, 2}, {298, 303, 195, 197}},
            {{18, 19, 1, 0}, {296, 297, 194, 196}},
        },
        .transform = {{0, 0, 0}, 0, {3133, 3133, 3133}, 0, {0, 3673, -166}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 174, .normal_base = 306, .group_count_a = 11, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
            .prim_count = {[4] = 22, [5] = 11, [6] = 187, [7] = 25, [8] = 29, [9] = 1, [16] = 8, [17] = 17},
            .bbox = {
                {-3059, -970, -2655, 0}, {3059, 7072, 4348, 0}, {-3717, -970, -1700, 0},
                {1822, -970, -3530, 0}, {-1452, -970, 5155, 0}, {-3717, 7072, -1700, 0},
            },
        },
        .vertices = {
            {-1695, 1616, 2668, 0}, {-2172, 2056, 2437, 0}, {-1435, 2475, 3159, 0},
            {-601, 1840, 3149, 0}, {-1863, 4964, 1973, 0}, {-2142, 2954, 1990, 0},
            {-554, 1923, 2880, 0}, {-2084, 2153, 1687, 0}, {-2293, 2176, 1668, 0},
            {-1811, 2017, 2353, 0}, {-1814, 761, 1810, 0}, {-1275, 748, 2466, 0},
            {-1167, -378, 2081, 0}, {-1777, 430, 1384, 0}, {-1577, 161, 740, 0},
            {-2219, 1422, 706, 0}, {-388, 1908, 2955, 0}, {-2815, 2344, -51, 0},
            {-2268, 1947, 203, 0}, {-2285, 1253, 501, 0}, {-2556, 1391, 291, 0},
            {-2411, 3010, -1374, 0}, {-2713, 5938, -398, 0}, {-824, 5216, -2656, 0},
            {-1166, 6839, -913, 0}, {-1320, 250, 535, 0}, {-1037, 1549, 2908, 0},
            {-2211, 2940, 2519, 0}, {-1608, 3316, 2679, 0}, {-1326, 1709, 2557, 0},
            {-1075, 3301, 3364, 0}, {-1970, 3281, 2695, 0}, {-646, -970, 2523, 0},
            {-884, -777, 1665, 0}, {-2388, 2662, 1869, 0}, {-2279, 2619, 2413, 0},
            {-2092, 2634, 1888, 0}, {-2382, 2789, 942, 0}, {-2393, 2577, 866, 0},
            {-1772, 2553, 2324, 0}, {-1592, 2901, 2456, 0}, {-2349, 2953, 1927, 0},
            {402, 3978, 3702, 0}, {804, 4900, 4327, 0}, {1695, 1616, 2668, 0},
            {2172, 2056, 2437, 0}, {1435, 2475, 3159, 0}, {601, 1840, 3149, 0},
            {149, 2807, 3465, 0}, {1757, 4123, 2395, 0}, {2325, 3850, 1320, 0},
            {2142, 2954, 1990, 0}, {742, 3329, 3276, 0}, {2084, 2153, 1687, 0},
            {2293, 2176, 1668, 0}, {1811, 2017, 2353, 0}, {1814, 761, 1810, 0},
            {1777, 430, 1384, 0}, {3060, 4576, 290, 0}, {367, 1480, 3761, 0}, {388, 1908, 2955, 0},
            {231, 1896, 3472, 0}, {2268, 1947, 203, 0}, {2556, 1391, 291, 0}, {2713, 5938, -398, 0},
            {2314, 3904, -2041, 0}, {824, 5216, -2656, 0}, {1166, 6839, -913, 0},
            {130, 2774, 3223, 0}, {2211, 2940, 2519, 0}, {1608, 3316, 2679, 0},
            {1326, 1709, 2557, 0}, {1075, 3301, 3364, 0}, {1970, 3281, 2695, 0},
            {2388, 2662, 1869, 0}, {2279, 2619, 2413, 0}, {2092, 2634, 1888, 0},
            {2382, 2789, 942, 0}, {2393, 2577, 866, 0}, {1772, 2553, 2324, 0},
            {1592, 2901, 2456, 0}, {2349, 2953, 1927, 0}, {0, -621, 2923, 0}, {0, 878, 3072, 0},
            {-2416, 2153, 714, 0}, {-2866, 2785, 163, 0}, {-2009, 1439, 595, 0},
            {-1545, 840, -382, 0}, {608, 6893, 3553, 0}, {402, 7073, 2631, 0}, {990, 6039, 4349, 0},
            {1883, 5934, 2091, 0}, {1105, 4405, 2995, 0}, {1863, 4964, 1973, 0},
            {-149, 2807, 3465, 0}, {-367, 1480, 3761, 0}, {-231, 1896, 3472, 0},
            {-130, 2774, 3223, 0}, {-402, 7073, 2631, 0}, {-402, 3978, 3702, 0},
            {-804, 4900, 4327, 0}, {-459, 6124, -1193, 0}, {-990, 6039, 4349, 0},
            {-608, 6893, 3553, 0}, {-958, -196, 3893, 0}, {-1099, -93, 3881, 0},
            {-1164, -196, 3755, 0}, {-1023, -299, 3767, 0}, {-297, 663, 2804, 0},
            {-493, 691, 2865, 0}, {-574, 569, 2785, 0}, {0, 631, 2765, 0}, {-469, 418, 2857, 0},
            {-523, 675, 2753, 0}, {523, 675, 2753, 0}, {-295, 663, 2803, 0}, {-889, 770, 2587, 0},
            {-702, 727, 2978, 0}, {702, 727, 2978, 0}, {583, 268, 2919, 0}, {-583, 268, 2919, 0},
            {-475, 1181, 2898, 0}, {-152, 1040, 3048, 0}, {-921, 6699, 1159, 0},
            {921, 6699, 1159, 0}, {554, 1923, 2880, 0}, {475, 1181, 2898, 0}, {1275, 748, 2466, 0},
            {1167, -378, 2081, 0}, {1577, 161, 740, 0}, {2219, 1422, 706, 0}, {2416, 2153, 714, 0},
            {458, 123, 2776, 0}, {93, 1207, 3589, 0}, {2815, 2344, -51, 0}, {2866, 2785, 163, 0},
            {2009, 1439, 595, 0}, {2285, 1253, 501, 0}, {2411, 3010, -1374, 0},
            {1545, 840, -382, 0}, {459, 6124, -1193, 0}, {1570, 6877, 694, 0}, {1320, 250, 535, 0},
            {152, 1040, 3048, 0}, {820, 2970, -2597, 0}, {1037, 1549, 2908, 0},
            {-1883, 5934, 2091, 0}, {-1757, 4123, 2395, 0}, {-2325, 3850, 1320, 0},
            {-714, -713, 2982, 0}, {-3060, 4576, 290, 0}, {-2314, 3904, -2041, 0},
            {-820, 2970, -2597, 0}, {-1570, 6877, 694, 0}, {714, -713, 2982, 0},
            {646, -970, 2523, 0}, {884, -777, 1665, 0}, {0, -420, 2929, 0}, {0, -877, 2523, 0},
            {0, 4517, -2533, 0}, {-93, 1207, 3589, 0}, {-458, 123, 2776, 0}, {-1105, 4405, 2995, 0},
            {889, 770, 2587, 0}, {0, 727, 3171, 0}, {252, 3131, 3438, 0}, {-252, 3131, 3438, 0},
            {-742, 3329, 3276, 0}, {278, 3240, 3269, 0}, {-278, 3240, 3269, 0},
            {-845, 399, 2686, 0}, {845, 399, 2686, 0}, {673, 447, 2681, 0}, {-673, 447, 2681, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 12}, {
            {-3523, -232, 2076, 0}, {-3132, 1422, 2223, 0}, {3310, 558, 2347, 0},
            {3665, 74, 1828, 0}, {3523, -232, 2076, 0}, {523, 2031, 3518, 0}, {3132, 1422, 2223, 0},
            {2867, -1018, 2743, 0}, {-3310, 558, 2347, 0}, {-3665, 74, 1828, 0},
            {-2867, -1018, 2743, 0}, {-523, 2031, 3518, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {-3523, -232, 2076, 0}, {-3132, 1422, 2223, 0}, {3310, 558, 2347, 0},
            {3665, 74, 1828, 0}, {3523, -232, 2076, 0}, {523, 2031, 3518, 0}, {3132, 1422, 2223, 0},
            {2867, -1018, 2743, 0}, {-3310, 558, 2347, 0}, {-3665, 74, 1828, 0},
            {-2867, -1018, 2743, 0}, {-523, 2031, 3518, 0},
        } },
        .group2 = { {{68, 28, 18, 0}, 69}, {
            {-3537, -253, 2051, 0}, {-3523, -232, 2076, 0}, {-2486, -765, 3164, 0},
            {-3193, -1022, 2352, 0}, {-3392, -1073, 2029, 0}, {-3629, -1867, 349, 0},
            {-3569, -1973, 380, 0}, {-2102, -2374, -2592, 0}, {-3246, -1470, -2021, 0},
            {-3309, 2221, -946, 0}, {-799, 1562, -3701, 0}, {751, 3692, -1606, 0},
            {-3610, -1446, 1284, 0}, {-2649, -1971, 2424, 0}, {-3834, 830, 1178, 0},
            {-3905, -310, 1197, 0}, {1338, -3658, 1266, 0}, {2370, -1711, 2869, 0},
            {3665, 74, 1828, 0}, {3523, -232, 2076, 0}, {2486, -765, 3164, 0},
            {3193, -1022, 2352, 0}, {3392, -1073, 2029, 0}, {3629, -1867, 349, 0},
            {4034, 26, 709, 0}, {2102, -2374, -2592, 0}, {3309, 2221, -946, 0},
            {3137, -96, -2633, 0}, {799, 1562, -3701, 0}, {-751, 3692, -1606, 0},
            {3610, -1446, 1284, 0}, {2649, -1971, 2424, 0}, {3834, 830, 1178, 0},
            {3905, -310, 1197, 0}, {-3663, -828, 1635, 0}, {-3819, -1169, 909, 0},
            {-1401, -2015, -3279, 0}, {-3347, -2161, -950, 0}, {1811, 3499, 1120, 0},
            {897, 3996, -56, 0}, {2695, 1079, 2890, 0}, {3218, 2017, 1533, 0},
            {2867, -1018, 2743, 0}, {3537, -253, 2051, 0}, {-897, 3996, -56, 0},
            {-1338, -3658, 1266, 0}, {-2370, -1711, 2869, 0}, {1264, 3390, -1919, 0},
            {-2695, 1079, 2890, 0}, {-1811, 3499, 1120, 0}, {-293, 4085, 55, 0}, {293, 4085, 55, 0},
            {3569, -1973, 380, 0}, {3663, -828, 1635, 0}, {3819, -1169, 909, 0},
            {1401, -2015, -3279, 0}, {3246, -1470, -2021, 0}, {3347, -2161, -950, 0},
            {-1264, 3390, -1919, 0}, {1382, 3778, 770, 0}, {991, -991, -3849, 0},
            {-3218, 2017, 1533, 0}, {-3665, 74, 1828, 0}, {-4034, 26, 709, 0},
            {-3137, -96, -2633, 0}, {-991, -991, -3849, 0}, {-1382, 3778, 770, 0},
            {0, 1934, -3611, 0}, {-2867, -1018, 2743, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 18}, {
            {-3238, 2165, 1269, 0}, {-3610, -1446, 1284, 0}, {-3302, -123, 2420, 0},
            {-3834, 830, 1178, 0}, {-3905, -310, 1197, 0}, {-2659, 3112, 129, 0},
            {-417, -1551, 3768, 0}, {3238, 2165, 1269, 0}, {3610, -1446, 1284, 0},
            {3302, -123, 2420, 0}, {3834, 830, 1178, 0}, {3905, -310, 1197, 0},
            {2659, 3112, 129, 0}, {417, -1551, 3768, 0}, {-63, 2035, 3554, 0}, {63, 2035, 3554, 0},
            {-205, 2429, 3292, 0}, {205, 2429, 3292, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 22}, {
            {-1970, -1316, 3341, 0}, {-2608, -716, 3076, 0}, {-1946, -698, 3536, 0},
            {1574, -2705, 2643, 0}, {680, -3985, 658, 0}, {-3238, 2165, 1269, 0},
            {-844, 1829, 3567, 0}, {-2511, 2893, 1450, 0}, {-3302, -123, 2420, 0},
            {1970, -1316, 3341, 0}, {2608, -716, 3076, 0}, {1946, -698, 3536, 0},
            {-1574, -2705, 2643, 0}, {-417, -1551, 3768, 0}, {3238, 2165, 1269, 0},
            {844, 1829, 3567, 0}, {2511, 2893, 1450, 0}, {3302, -123, 2420, 0},
            {417, -1551, 3768, 0}, {-680, -3985, 658, 0}, {-63, 2035, 3554, 0}, {63, 2035, 3554, 0},
        } },
        .group5 = { {{168, 133, 99, 0}, 99}, {
            {-3537, -253, 2051, 0}, {-3523, -232, 2076, 0}, {-1693, -335, 3715, 0},
            {-2486, -765, 3164, 0}, {-3286, -504, 2393, 0}, {-3392, -1073, 2029, 0},
            {-2262, -508, 3377, 0}, {-3454, -1999, 922, 0}, {-3629, -1867, 349, 0},
            {-3061, -2023, -1820, 0}, {-3569, -1973, 380, 0}, {-3356, 550, 2283, 0},
            {-1160, -1639, -3570, 0}, {-2102, -2374, -2592, 0}, {-1627, -3114, 2105, 0},
            {-2184, -2934, -1844, 0}, {-3263, -1777, -1724, 0}, {-3132, 1422, 2223, 0},
            {-1743, -363, 3689, 0}, {-1360, -3842, 407, 0}, {-2321, -3318, -619, 0},
            {-2649, -1971, 2424, 0}, {-3258, 367, 2455, 0}, {-2527, -1601, 2798, 0},
            {3310, 558, 2347, 0}, {3665, 74, 1828, 0}, {3523, -232, 2076, 0}, {523, 2031, 3518, 0},
            {2486, -765, 3164, 0}, {3286, -504, 2393, 0}, {3392, -1073, 2029, 0},
            {3629, -1867, 349, 0}, {2912, -184, 2874, 0}, {3356, 550, 2283, 0},
            {2211, 1859, 2904, 0}, {2102, -2374, -2592, 0}, {2184, -2934, -1844, 0},
            {2169, 495, 3439, 0}, {3132, 1422, 2223, 0}, {1743, -363, 3689, 0},
            {2649, -1971, 2424, 0}, {3258, 367, 2455, 0}, {2527, -1601, 2798, 0},
            {0, -1877, 3641, 0}, {-3663, -828, 1635, 0}, {-2299, 830, -3287, 0},
            {-1183, -2578, -2955, 0}, {-3347, -2161, -950, 0}, {2867, -1018, 2743, 0},
            {3537, -253, 2051, 0}, {-2912, -184, 2874, 0}, {-2211, 1859, 2904, 0},
            {-2169, 495, 3439, 0}, {-356, -4031, 634, 0}, {-85, -4008, 839, 0},
            {-710, -4019, 350, 0}, {544, -4017, 588, 0}, {-1903, -2406, 2714, 0},
            {-1722, -2571, 2683, 0}, {2166, -1115, 3293, 0}, {2065, -747, 3457, 0},
            {-1672, -390, 3719, 0}, {-2655, -765, 3024, 0}, {-1590, -469, 3745, 0},
            {1693, -335, 3715, 0}, {2655, -765, 3024, 0}, {2262, -508, 3377, 0},
            {3454, -1999, 922, 0}, {3061, -2023, -1820, 0}, {3569, -1973, 380, 0},
            {3663, -828, 1635, 0}, {996, -571, 3932, 0}, {1569, -3186, 2040, 0},
            {1160, -1639, -3570, 0}, {2299, 830, -3287, 0}, {1183, -2578, -2955, 0},
            {1627, -3114, 2105, 0}, {3347, -2161, -950, 0}, {3263, -1777, -1724, 0},
            {1590, -469, 3745, 0}, {-3310, 558, 2347, 0}, {-3665, 74, 1828, 0},
            {-1175, -1217, 3730, 0}, {1175, -1217, 3730, 0}, {1360, -3842, 407, 0},
            {2321, -3318, -619, 0}, {0, -3965, 1029, 0}, {-1569, -3186, 2040, 0},
            {-996, -571, 3932, 0}, {-2867, -1018, 2743, 0}, {1903, -2406, 2714, 0},
            {68, -1203, 3915, 0}, {-523, 2031, 3518, 0}, {-205, 2429, 3292, 0},
            {205, 2429, 3292, 0}, {-713, 960, 3917, 0}, {713, 960, 3917, 0}, {2813, -1062, 2781, 0},
            {-2813, -1062, 2781, 0},
        } },
        .group6 = { {{168, 133, 99, 0}, 18}, {
            {-2262, -508, 3377, 0}, {-1703, 2094, 3081, 0}, {109, 1356, 3864, 0},
            {103, 1299, 3883, 0}, {-2693, 2344, 2008, 0}, {581, 1606, 3723, 0}, {370, 904, 3978, 0},
            {-2064, 533, 3498, 0}, {2065, -747, 3457, 0}, {-1672, -390, 3719, 0},
            {-2655, -765, 3024, 0}, {2655, -765, 3024, 0}, {2262, -508, 3377, 0},
            {2238, 260, 3421, 0}, {-713, 960, 3917, 0}, {713, 960, 3917, 0}, {2813, -1062, 2781, 0},
            {-2813, -1062, 2781, 0},
        } },
        .group7 = { {{127, 127, 127, 0}, 18}, {
            {-2262, -508, 3377, 0}, {-1703, 2094, 3081, 0}, {109, 1356, 3864, 0},
            {103, 1299, 3883, 0}, {-2693, 2344, 2008, 0}, {581, 1606, 3723, 0}, {370, 904, 3978, 0},
            {-2064, 533, 3498, 0}, {2065, -747, 3457, 0}, {-1672, -390, 3719, 0},
            {-2655, -765, 3024, 0}, {2655, -765, 3024, 0}, {2262, -508, 3377, 0},
            {2238, 260, 3421, 0}, {-713, 960, 3917, 0}, {713, 960, 3917, 0}, {2813, -1062, 2781, 0},
            {-2813, -1062, 2781, 0},
        } },
        .group8 = { {{168, 133, 99, 0}, 7}, {
            {0, -2008, 3570, 0}, {996, -571, 3932, 0}, {-1175, -1217, 3730, 0},
            {1175, -1217, 3730, 0}, {0, 592, 4053, 0}, {0, -3965, 1029, 0}, {-996, -571, 3932, 0},
        } },
        .group9 = { {{127, 127, 127, 0}, 7}, {
            {0, -2008, 3570, 0}, {996, -571, 3932, 0}, {-1175, -1217, 3730, 0},
            {1175, -1217, 3730, 0}, {0, 592, 4053, 0}, {0, -3965, 1029, 0}, {-996, -571, 3932, 0},
        } },
        .group10 = { {{127, 127, 127, 0}, 10}, {
            {1713, -1218, 3516, 0}, {-2181, 1494, 3129, 0}, {-3863, -1357, -123, 0},
            {-666, -4041, 56, 0}, {1412, 2573, 2857, 0}, {-1349, 3391, 1859, 0},
            {-4063, -455, 246, 0}, {1273, -3397, -1902, 0}, {-2693, 2344, 2008, 0},
            {3446, 166, 2207, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2822, 174), BAG2_COPY_IN(2819, 175), BAG2_COPY_IN(2816, 176),
            BAG2_COPY_IN(2821, 177), BAG2_COPY_IN(2818, 178), BAG2_COPY_IN(2817, 179),
            BAG2_COPY_IN(2823, 180), BAG2_COPY_IN(2820, 181),
        },
        .prims04 = {
            {{0, 46, 44, 145}, {428, 426, 436}, {0, 0}, {{18, 118}, {13, 139}, {26, 141}}, 0x00, 8},
            {{0, 0, 1, 2}, {417, 418, 419}, {0, 0}, {{13, 139}, {4, 128}, {18, 118}}, 0x00, 8},
            {{0, 31, 30, 2}, {424, 423, 419}, {0, 0}, {{8, 98}, {25, 97}, {18, 118}}, 0x00, 8},
            {{0, 2, 1, 35}, {419, 418, 425}, {0, 0}, {{18, 118}, {4, 128}, {2, 114}}, 0x00, 8},
            {{0, 94, 3, 2}, {435, 420, 419}, {0, 0}, {{45, 110}, {34, 134}, {18, 118}}, 0x00, 8},
            {{0, 94, 2, 30}, {435, 419, 423}, {0, 0}, {{45, 110}, {18, 118}, {25, 97}}, 0x00, 8},
            {{0, 2, 3, 26}, {419, 420, 421}, {0, 0}, {{18, 118}, {34, 134}, {26, 141}}, 0x00, 8},
            {{0, 27, 31, 2}, {422, 424, 419}, {0, 0}, {{3, 106}, {8, 98}, {18, 118}}, 0x00, 8},
            {{0, 30, 166, 94}, {423, 438, 435}, {0, 0}, {{25, 98}, {46, 103}, {45, 110}}, 0x00, 8},
            {{0, 165, 72, 48}, {437, 432, 430}, {0, 0}, {{46, 103}, {25, 98}, {45, 110}}, 0x00, 8},
            {{0, 46, 69, 75}, {428, 431, 434}, {0, 0}, {{18, 118}, {3, 106}, {2, 114}}, 0x00, 8},
            {{0, 26, 0, 2}, {421, 417, 419}, {0, 0}, {{26, 141}, {13, 139}, {18, 118}}, 0x00, 8},
            {{0, 35, 27, 2}, {425, 422, 419}, {0, 0}, {{2, 114}, {3, 106}, {18, 118}}, 0x00, 8},
            {{0, 46, 45, 44}, {428, 427, 426}, {0, 0}, {{18, 118}, {4, 128}, {13, 139}}, 0x00, 8},
            {{0, 46, 72, 73}, {428, 432, 433}, {0, 0}, {{18, 118}, {25, 97}, {8, 98}}, 0x00, 8},
            {{0, 75, 45, 46}, {434, 427, 428}, {0, 0}, {{2, 114}, {4, 128}, {18, 118}}, 0x00, 8},
            {{0, 46, 47, 48}, {428, 429, 430}, {0, 0}, {{18, 118}, {34, 134}, {45, 110}}, 0x00, 8},
            {{0, 72, 46, 48}, {432, 428, 430}, {0, 0}, {{25, 97}, {18, 118}, {45, 110}}, 0x00, 8},
            {{0, 145, 47, 46}, {436, 429, 428}, {0, 0}, {{26, 141}, {34, 134}, {18, 118}}, 0x00, 8},
            {{0, 46, 73, 69}, {428, 433, 431}, {0, 0}, {{18, 118}, {8, 98}, {3, 106}}, 0x00, 8},
            {{0, 109, 104, 105}, {593, 588, 589}, {0, 0}, {{90, 97}, {54, 98}, {55, 97}}, 0x00, 1},
            {{0, 110, 105, 106}, {594, 589, 590}, {0, 0}, {{89, 100}, {55, 97}, {55, 100}}, 0x00, 1},
        },
        .prims05 = {
            {{74, 75, 69, 81}, {411, 406, 408, 407}, {{234, 163}, {227, 163}, {227, 172}, {234, 172}}, 0x00, 5, {0, 0}},
            {{77, 78, 74, 81}, {411, 407, 410, 409}, {{234, 163}, {234, 172}, {254, 172}, {252, 163}}, 0x00, 5, {0, 0}},
            {{166, 169, 168, 165}, {413, 415, 416, 414}, {{252, 165}, {253, 161}, {229, 161}, {231, 165}}, 0x00, 5, {0, 0}},
            {{34, 41, 27, 35}, {401, 399, 404, 400}, {{227, 172}, {227, 163}, {234, 163}, {234, 172}}, 0x00, 5, {0, 0}},
            {{37, 41, 34, 38}, {403, 400, 404, 402}, {{254, 172}, {234, 172}, {234, 163}, {252, 163}}, 0x00, 5, {0, 0}},
            {{48, 94, 166, 165}, {413, 414, 412, 405}, {{252, 165}, {231, 165}, {235, 175}, {247, 175}}, 0x00, 5, {0, 0}},
            {{104, 107, 106, 105}, {589, 590, 591, 588}, {{51, 98}, {51, 102}, {47, 101}, {47, 97}}, 0x00, 1, {0, 0}},
            {{108, 115, 104, 109}, {593, 588, 597, 592}, {{90, 97}, {54, 98}, {94, 98}, {94, 98}}, 0x00, 1, {0, 0}},
            {{107, 112, 110, 106}, {590, 594, 595, 591}, {{55, 100}, {89, 100}, {86, 102}, {55, 102}}, 0x00, 1, {0, 0}},
            {{107, 104, 115, 112}, {595, 597, 588, 591}, {{86, 102}, {94, 98}, {54, 98}, {55, 102}}, 0x00, 1, {0, 0}},
            {{113, 109, 105, 110}, {594, 589, 593, 596}, {{89, 100}, {55, 97}, {90, 97}, {92, 99}}, 0x00, 1, {0, 0}},
        },
        .prims06 = {
            {{0, 98, 103, 123}, {374, 379, 380}, {0, 0}},
            {{0, 103, 102, 146}, {379, 378, 391}, {0, 0}},
            {{0, 123, 103, 146}, {380, 379, 391}, {0, 0}},
            {{0, 100, 99, 162}, {376, 375, 398}, {0, 0}},
            {{0, 100, 162, 4}, {376, 398, 330}, {0, 0}},
            {{0, 146, 102, 4}, {391, 378, 330}, {0, 0}},
            {{0, 4, 102, 100}, {330, 378, 376}, {0, 0}},
            {{0, 4, 162, 147}, {439, 528, 519}, {0, 0}},
            {{0, 4, 147, 148}, {439, 519, 520}, {0, 0}},
            {{0, 28, 40, 5}, {456, 462, 440}, {0, 0}},
            {{0, 7, 9, 10}, {442, 443, 444}, {0, 0}},
            {{0, 29, 11, 9}, {457, 445, 443}, {0, 0}},
            {{0, 9, 11, 10}, {443, 445, 444}, {0, 0}},
            {{0, 12, 13, 10}, {446, 447, 444}, {0, 0}},
            {{0, 12, 10, 11}, {446, 444, 445}, {0, 0}},
            {{0, 14, 15, 13}, {448, 449, 447}, {0, 0}},
            {{0, 15, 84, 8}, {336, 364, 333}, {0, 0}},
            {{0, 14, 13, 12}, {448, 447, 446}, {0, 0}},
            {{0, 13, 15, 10}, {335, 336, 334}, {0, 0}},
            {{0, 10, 15, 8}, {334, 336, 333}, {0, 0}},
            {{0, 7, 10, 8}, {332, 334, 333}, {0, 0}},
            {{0, 149, 158, 32}, {521, 525, 458}, {0, 0}},
            {{0, 149, 32, 12}, {521, 458, 446}, {0, 0}},
            {{0, 149, 12, 11}, {521, 446, 445}, {0, 0}},
            {{0, 170, 149, 11}, {534, 521, 445}, {0, 0}},
            {{0, 4, 148, 150}, {330, 392, 393}, {0, 0}},
            {{0, 95, 160, 121}, {489, 526, 501}, {0, 0}},
            {{0, 16, 96, 95}, {450, 490, 489}, {0, 0}},
            {{0, 16, 95, 121}, {450, 489, 501}, {0, 0}},
            {{0, 12, 32, 33}, {446, 458, 459}, {0, 0}},
            {{0, 12, 33, 14}, {446, 459, 448}, {0, 0}},
            {{0, 38, 84, 85}, {345, 364, 365}, {0, 0}},
            {{0, 17, 18, 85}, {451, 452, 484}, {0, 0}},
            {{0, 17, 85, 84}, {451, 484, 483}, {0, 0}},
            {{0, 18, 17, 86}, {452, 451, 485}, {0, 0}},
            {{0, 19, 86, 20}, {453, 485, 454}, {0, 0}},
            {{0, 19, 20, 84}, {453, 454, 483}, {0, 0}},
            {{0, 20, 86, 17}, {454, 485, 451}, {0, 0}},
            {{0, 84, 20, 17}, {483, 454, 451}, {0, 0}},
            {{0, 150, 85, 21}, {393, 365, 338}, {0, 0}},
            {{0, 22, 150, 151}, {339, 393, 394}, {0, 0}},
            {{0, 22, 151, 23}, {339, 394, 340}, {0, 0}},
            {{0, 151, 150, 21}, {394, 393, 338}, {0, 0}},
            {{0, 23, 151, 152}, {340, 394, 395}, {0, 0}},
            {{0, 21, 152, 151}, {338, 395, 394}, {0, 0}},
            {{0, 21, 85, 87}, {338, 365, 367}, {0, 0}},
            {{0, 178, 152, 21}, {304, 395, 338}, {0, 0}},
            {{0, 101, 24, 159}, {377, 341, 397}, {0, 0}},
            {{0, 24, 23, 159}, {341, 340, 397}, {0, 0}},
            {{0, 153, 123, 146}, {396, 380, 391}, {0, 0}},
            {{0, 23, 24, 22}, {340, 341, 339}, {0, 0}},
            {{0, 153, 22, 24}, {396, 339, 341}, {0, 0}},
            {{0, 24, 101, 123}, {341, 377, 380}, {0, 0}},
            {{0, 123, 153, 24}, {380, 396, 341}, {0, 0}},
            {{0, 4, 150, 146}, {330, 393, 391}, {0, 0}},
            {{0, 159, 152, 144}, {397, 395, 390}, {0, 0}},
            {{0, 23, 152, 159}, {340, 395, 397}, {0, 0}},
            {{0, 51, 50, 77}, {349, 348, 362}, {0, 0}},
            {{0, 86, 19, 15}, {485, 453, 449}, {0, 0}},
            {{0, 15, 19, 84}, {449, 453, 483}, {0, 0}},
            {{0, 76, 53, 55}, {479, 467, 468}, {0, 0}},
            {{0, 175, 25, 14}, {299, 455, 448}, {0, 0}},
            {{0, 175, 14, 33}, {299, 448, 459}, {0, 0}},
            {{0, 18, 86, 87}, {337, 366, 367}, {0, 0}},
            {{0, 175, 33, 179}, {299, 459, 297}, {0, 0}},
            {{0, 25, 174, 87}, {455, 302, 486}, {0, 0}},
            {{0, 25, 175, 174}, {455, 299, 302}, {0, 0}},
            {{0, 178, 87, 174}, {298, 486, 302}, {0, 0}},
            {{0, 25, 87, 86}, {455, 486, 485}, {0, 0}},
            {{0, 25, 86, 14}, {455, 485, 448}, {0, 0}},
            {{0, 86, 15, 14}, {485, 449, 448}, {0, 0}},
            {{0, 179, 32, 158}, {297, 458, 525}, {0, 0}},
            {{0, 32, 179, 33}, {458, 297, 459}, {0, 0}},
            {{0, 122, 164, 117}, {502, 530, 497}, {0, 0}},
            {{0, 62, 135, 139}, {355, 384, 387}, {0, 0}},
            {{0, 122, 117, 121}, {502, 497, 501}, {0, 0}},
            {{0, 60, 125, 126}, {472, 503, 504}, {0, 0}},
            {{0, 117, 116, 121}, {497, 496, 501}, {0, 0}},
            {{0, 91, 141, 64}, {371, 389, 356}, {0, 0}},
            {{0, 122, 160, 83}, {502, 526, 482}, {0, 0}},
            {{0, 164, 122, 83}, {530, 502, 482}, {0, 0}},
            {{0, 160, 122, 121}, {526, 502, 501}, {0, 0}},
            {{0, 96, 16, 97}, {490, 450, 491}, {0, 0}},
            {{0, 55, 79, 76}, {468, 480, 479}, {0, 0}},
            {{0, 125, 60, 68}, {503, 472, 476}, {0, 0}},
            {{0, 21, 87, 178}, {338, 367, 304}, {0, 0}},
            {{0, 121, 6, 16}, {501, 441, 450}, {0, 0}},
            {{0, 97, 16, 6}, {491, 450, 441}, {0, 0}},
            {{0, 87, 85, 18}, {367, 365, 337}, {0, 0}},
            {{0, 64, 58, 91}, {356, 354, 371}, {0, 0}},
            {{0, 135, 131, 78}, {384, 383, 363}, {0, 0}},
            {{0, 146, 150, 22}, {391, 393, 339}, {0, 0}},
            {{0, 22, 153, 146}, {339, 396, 391}, {0, 0}},
            {{0, 36, 39, 9}, {460, 461, 443}, {0, 0}},
            {{0, 9, 7, 36}, {443, 442, 460}, {0, 0}},
            {{0, 37, 148, 5}, {344, 392, 331}, {0, 0}},
            {{0, 124, 88, 89}, {381, 368, 369}, {0, 0}},
            {{0, 91, 90, 88}, {371, 370, 368}, {0, 0}},
            {{0, 91, 88, 124}, {371, 368, 381}, {0, 0}},
            {{0, 92, 42, 43}, {372, 346, 347}, {0, 0}},
            {{0, 93, 92, 43}, {373, 372, 347}, {0, 0}},
            {{0, 93, 90, 91}, {373, 370, 371}, {0, 0}},
            {{0, 43, 90, 93}, {347, 370, 373}, {0, 0}},
            {{0, 49, 92, 93}, {463, 487, 488}, {0, 0}},
            {{0, 50, 49, 93}, {464, 463, 488}, {0, 0}},
            {{0, 51, 80, 70}, {465, 481, 477}, {0, 0}},
            {{0, 56, 55, 53}, {469, 468, 467}, {0, 0}},
            {{0, 55, 127, 71}, {468, 505, 478}, {0, 0}},
            {{0, 56, 127, 55}, {469, 505, 468}, {0, 0}},
            {{0, 56, 57, 128}, {469, 470, 506}, {0, 0}},
            {{0, 127, 56, 128}, {505, 469, 506}, {0, 0}},
            {{0, 57, 130, 129}, {470, 508, 507}, {0, 0}},
            {{0, 54, 131, 130}, {351, 383, 382}, {0, 0}},
            {{0, 128, 57, 129}, {506, 470, 507}, {0, 0}},
            {{0, 56, 130, 57}, {352, 382, 353}, {0, 0}},
            {{0, 54, 130, 56}, {351, 382, 352}, {0, 0}},
            {{0, 54, 56, 53}, {351, 352, 350}, {0, 0}},
            {{0, 155, 158, 154}, {523, 525, 522}, {0, 0}},
            {{0, 128, 155, 154}, {506, 523, 522}, {0, 0}},
            {{0, 127, 128, 154}, {505, 506, 522}, {0, 0}},
            {{0, 127, 154, 171}, {505, 522, 535}, {0, 0}},
            {{0, 58, 50, 93}, {354, 348, 373}, {0, 0}},
            {{0, 126, 133, 59}, {504, 511, 471}, {0, 0}},
            {{0, 59, 61, 60}, {471, 473, 472}, {0, 0}},
            {{0, 126, 59, 60}, {504, 471, 472}, {0, 0}},
            {{0, 156, 155, 128}, {524, 523, 506}, {0, 0}},
            {{0, 129, 156, 128}, {507, 524, 506}, {0, 0}},
            {{0, 135, 62, 134}, {513, 474, 512}, {0, 0}},
            {{0, 131, 135, 134}, {509, 513, 512}, {0, 0}},
            {{0, 136, 134, 62}, {514, 512, 474}, {0, 0}},
            {{0, 63, 136, 137}, {475, 514, 515}, {0, 0}},
            {{0, 131, 63, 137}, {509, 475, 515}, {0, 0}},
            {{0, 134, 136, 63}, {512, 514, 475}, {0, 0}},
            {{0, 134, 63, 131}, {512, 475, 509}, {0, 0}},
            {{0, 138, 135, 58}, {386, 384, 354}, {0, 0}},
            {{0, 65, 58, 64}, {357, 354, 356}, {0, 0}},
            {{0, 66, 65, 64}, {358, 357, 356}, {0, 0}},
            {{0, 138, 58, 65}, {386, 354, 357}, {0, 0}},
            {{0, 144, 65, 66}, {390, 357, 358}, {0, 0}},
            {{0, 65, 144, 138}, {357, 390, 386}, {0, 0}},
            {{0, 139, 135, 138}, {387, 384, 386}, {0, 0}},
            {{0, 138, 144, 180}, {386, 390, 305}, {0, 0}},
            {{0, 159, 67, 140}, {397, 359, 388}, {0, 0}},
            {{0, 159, 66, 67}, {397, 358, 359}, {0, 0}},
            {{0, 91, 124, 141}, {371, 381, 389}, {0, 0}},
            {{0, 64, 67, 66}, {356, 359, 358}, {0, 0}},
            {{0, 67, 64, 141}, {359, 356, 389}, {0, 0}},
            {{0, 124, 140, 67}, {381, 388, 359}, {0, 0}},
            {{0, 67, 141, 124}, {359, 389, 381}, {0, 0}},
            {{0, 91, 58, 93}, {371, 354, 373}, {0, 0}},
            {{0, 159, 144, 66}, {397, 390, 358}, {0, 0}},
            {{0, 130, 137, 136}, {508, 515, 514}, {0, 0}},
            {{0, 131, 137, 130}, {509, 515, 508}, {0, 0}},
            {{0, 158, 176, 179}, {525, 296, 297}, {0, 0}},
            {{0, 129, 142, 181}, {507, 517, 300}, {0, 0}},
            {{0, 156, 129, 181}, {524, 507, 300}, {0, 0}},
            {{0, 139, 136, 62}, {387, 385, 355}, {0, 0}},
            {{0, 176, 156, 181}, {296, 524, 300}, {0, 0}},
            {{0, 139, 177, 142}, {516, 301, 517}, {0, 0}},
            {{0, 177, 181, 142}, {301, 300, 517}, {0, 0}},
            {{0, 177, 139, 180}, {301, 516, 303}, {0, 0}},
            {{0, 136, 139, 142}, {514, 516, 517}, {0, 0}},
            {{0, 129, 136, 142}, {507, 514, 517}, {0, 0}},
            {{0, 129, 130, 136}, {507, 508, 514}, {0, 0}},
            {{0, 158, 155, 176}, {525, 523, 296}, {0, 0}},
            {{0, 156, 176, 155}, {524, 296, 523}, {0, 0}},
            {{0, 118, 164, 143}, {498, 530, 518}, {0, 0}},
            {{0, 126, 118, 143}, {504, 498, 518}, {0, 0}},
            {{0, 180, 139, 138}, {305, 387, 386}, {0, 0}},
            {{0, 126, 163, 118}, {504, 529, 498}, {0, 0}},
            {{0, 101, 159, 140}, {377, 397, 388}, {0, 0}},
            {{0, 83, 133, 143}, {482, 511, 518}, {0, 0}},
            {{0, 160, 133, 83}, {526, 511, 482}, {0, 0}},
            {{0, 83, 143, 164}, {482, 518, 530}, {0, 0}},
            {{0, 126, 143, 133}, {504, 518, 511}, {0, 0}},
            {{0, 68, 60, 61}, {476, 472, 473}, {0, 0}},
            {{0, 172, 132, 119}, {536, 510, 499}, {0, 0}},
            {{0, 109, 113, 117}, {492, 494, 497}, {0, 0}},
            {{0, 164, 111, 117}, {530, 493, 497}, {0, 0}},
            {{0, 117, 108, 109}, {497, 492, 492}, {0, 0}},
            {{0, 116, 117, 113}, {496, 497, 494}, {0, 0}},
            {{0, 114, 164, 118}, {495, 530, 498}, {0, 0}},
            {{0, 163, 114, 118}, {529, 495, 498}, {0, 0}},
            {{0, 111, 164, 114}, {493, 530, 495}, {0, 0}},
            {{0, 120, 161, 173}, {500, 527, 537}, {0, 0}},
            {{0, 85, 37, 38}, {365, 344, 345}, {0, 0}},
            {{0, 78, 77, 135}, {363, 362, 384}, {0, 0}},
        },
        .prims07 = {
            {{84, 38, 34, 8}, {333, 342, 345, 364}},
            {{6, 121, 11, 29}, {457, 445, 501, 441}},
            {{173, 161, 149, 170}, {534, 521, 527, 537}},
            {{140, 124, 123, 101}, {377, 380, 381, 388}},
            {{53, 76, 74, 54}, {351, 360, 361, 350}},
            {{180, 144, 152, 178}, {304, 395, 390, 305}},
            {{7, 8, 34, 36}, {343, 342, 333, 332}},
            {{89, 88, 103, 98}, {374, 379, 368, 369}},
            {{88, 90, 102, 103}, {379, 378, 370, 368}},
            {{99, 100, 43, 42}, {346, 347, 376, 375}},
            {{100, 102, 90, 43}, {347, 370, 378, 376}},
            {{131, 54, 74, 78}, {363, 360, 351, 383}},
            {{125, 71, 127, 126}, {504, 505, 478, 503}},
            {{160, 95, 59, 133}, {511, 471, 489, 526}},
            {{96, 61, 59, 95}, {489, 471, 473, 490}},
            {{89, 98, 123, 124}, {381, 380, 374, 369}},
            {{42, 92, 162, 99}, {375, 398, 372, 346}},
            {{161, 120, 119, 132}, {510, 499, 500, 527}},
            {{169, 167, 52, 168}, {532, 466, 531, 533}},
            {{52, 167, 162, 92}, {487, 528, 531, 466}},
            {{97, 68, 61, 96}, {490, 473, 476, 491}},
            {{108, 117, 111, 115}, {492, 493, 497, 492}},
            {{172, 171, 154, 132}, {510, 522, 535, 536}},
            {{37, 85, 150, 148}, {392, 393, 365, 344}},
            {{77, 50, 58, 135}, {384, 354, 348, 362}},
        },
        .prims08 = {
            {{0, 51, 70, 49}, {310, 312, 308}, {322, 324, 320}, {{12, 52}, {37, 37}, {31, 10}}, 0x00, 0},
            {{0, 28, 147, 162}, {307, 314, 316}, {319, 326, 328}, {{37, 37}, {31, 10}, {57, 0}}, 0x00, 0},
            {{0, 121, 116, 11}, {548, 545, 538}, {566, 563, 556}, {{122, 1}, {106, 32}, {89, 29}}, 0x00, 0},
            {{0, 147, 5, 148}, {314, 306, 315}, {326, 318, 327}, {{31, 10}, {12, 52}, {1, 21}}, 0x00, 0},
            {{0, 158, 149, 82}, {579, 576, 574}, {586, 583, 581}, {{219, 93}, {189, 69}, {219, 68}}, 0x00, 0},
            {{0, 82, 149, 157}, {574, 576, 578}, {581, 583, 585}, {{219, 68}, {189, 69}, {219, 51}}, 0x00, 0},
            {{0, 149, 161, 157}, {576, 580, 578}, {583, 587, 585}, {{189, 69}, {200, 24}, {219, 51}}, 0x00, 0},
            {{0, 173, 116, 120}, {555, 545, 547}, {573, 563, 565}, {{108, 68}, {106, 32}, {117, 67}}, 0x00, 0},
            {{0, 147, 28, 5}, {314, 307, 306}, {326, 319, 318}, {{31, 10}, {37, 37}, {12, 52}}, 0x00, 0},
            {{0, 92, 49, 70}, {313, 308, 312}, {325, 320, 324}, {{57, 0}, {31, 10}, {37, 37}}, 0x00, 0},
            {{0, 127, 163, 126}, {550, 551, 549}, {568, 569, 567}, {{89, 29}, {106, 32}, {122, 1}}, 0x00, 0},
            {{0, 50, 51, 49}, {309, 310, 308}, {321, 322, 320}, {{1, 21}, {12, 52}, {31, 10}}, 0x00, 0},
            {{0, 82, 154, 158}, {574, 577, 579}, {581, 584, 586}, {{219, 68}, {249, 69}, {219, 93}}, 0x00, 0},
            {{0, 157, 154, 82}, {578, 577, 574}, {585, 584, 581}, {{219, 51}, {249, 69}, {219, 68}}, 0x00, 0},
            {{0, 157, 132, 154}, {578, 575, 577}, {585, 582, 584}, {{219, 51}, {239, 24}, {249, 69}}, 0x00, 0},
            {{0, 172, 163, 171}, {554, 551, 553}, {572, 569, 571}, {{108, 68}, {106, 32}, {93, 60}}, 0x00, 0},
            {{0, 157, 161, 132}, {578, 580, 575}, {585, 587, 582}, {{219, 51}, {200, 24}, {239, 24}}, 0x00, 0},
            {{0, 116, 113, 110}, {545, 542, 539}, {563, 560, 557}, {{106, 32}, {117, 42}, {117, 46}}, 0x00, 0},
            {{0, 120, 110, 112}, {547, 539, 541}, {565, 557, 559}, {{184, 84}, {184, 84}, {189, 84}}, 0x00, 0},
            {{0, 120, 111, 119}, {547, 540, 546}, {565, 558, 564}, {{117, 67}, {141, 38}, {165, 67}}, 0x00, 0},
            {{0, 110, 120, 116}, {539, 547, 545}, {557, 565, 563}, {{117, 46}, {117, 67}, {106, 32}}, 0x00, 0},
            {{0, 111, 114, 119}, {540, 543, 546}, {558, 561, 564}, {{141, 38}, {165, 41}, {165, 67}}, 0x00, 0},
            {{0, 119, 114, 163}, {546, 543, 551}, {564, 561, 569}, {{165, 67}, {165, 41}, {175, 32}}, 0x00, 0},
            {{0, 162, 167, 28}, {316, 317, 307}, {328, 329, 319}, {{57, 0}, {72, 38}, {37, 37}}, 0x00, 0},
            {{0, 70, 52, 92}, {312, 311, 313}, {324, 323, 325}, {{37, 37}, {72, 38}, {57, 0}}, 0x00, 0},
            {{0, 11, 116, 170}, {538, 545, 552}, {556, 563, 570}, {{89, 29}, {106, 31}, {93, 60}}, 0x00, 0},
            {{0, 170, 116, 173}, {552, 545, 555}, {570, 563, 573}, {{93, 60}, {106, 32}, {108, 68}}, 0x00, 0},
            {{0, 171, 163, 127}, {553, 551, 550}, {571, 569, 568}, {{93, 60}, {106, 31}, {89, 29}}, 0x00, 0},
            {{0, 119, 163, 172}, {546, 551, 554}, {564, 569, 572}, {{117, 67}, {106, 32}, {108, 68}}, 0x00, 0},
        },
        .prims09 = {
            {{112, 115, 111, 120}, {547, 540, 544, 541}, {565, 558, 562, 559}, {{117, 67}, {141, 38}, {126, 40}, {121, 54}}, 0x00, 0, {0, 0}},
        },
        .prims16 = {
            {{0, 26, 3, 6}, {0, 0, 0, 0}},
            {{0, 51, 77, 81}, {0, 0, 0, 0}},
            {{0, 71, 125, 145}, {0, 0, 0, 0}},
            {{0, 145, 44, 71}, {0, 0, 0, 0}},
            {{0, 29, 0, 26}, {0, 0, 0, 0}},
            {{0, 26, 6, 29}, {0, 0, 0, 0}},
            {{0, 41, 37, 5}, {0, 0, 0, 0}},
            {{0, 125, 47, 145}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{73, 70, 80, 69}, {0, 0, 0, 0}},
            {{9, 1, 0, 29}, {0, 0, 0, 0}},
            {{28, 167, 30, 31}, {0, 0, 0, 0}},
            {{167, 169, 166, 30}, {0, 0, 0, 0}},
            {{97, 6, 3, 94}, {0, 0, 0, 0}},
            {{51, 81, 69, 80}, {0, 0, 0, 0}},
            {{55, 45, 75, 79}, {0, 0, 0, 0}},
            {{76, 79, 75, 74}, {0, 0, 0, 0}},
            {{31, 27, 40, 28}, {0, 0, 0, 0}},
            {{36, 34, 35, 39}, {0, 0, 0, 0}},
            {{9, 39, 35, 1}, {0, 0, 0, 0}},
            {{5, 40, 27, 41}, {0, 0, 0, 0}},
            {{55, 71, 44, 45}, {0, 0, 0, 0}},
            {{70, 73, 72, 52}, {0, 0, 0, 0}},
            {{52, 72, 165, 168}, {0, 0, 0, 0}},
            {{68, 48, 47, 125}, {0, 0, 0, 0}},
            {{97, 94, 48, 68}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {5355, 5355, 5355}, 0, {0, 1204, 478}, 0},
    },
    /* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 598, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 43, [7] = 2},
            .bbox = {
                {-76, -7590, -1331, 0}, {2718, 1377, 2124, 0}, {-220, -7590, -1204, 0},
                {2576, -7590, -1479, 0}, {107, -7590, 2127, 0}, {-220, 1377, -1204, 0},
            },
        },
        .vertices = {
            {1696, 772, 1014, 0}, {1118, 387, 1633, 0}, {728, -1367, -1216, 0},
            {2314, -7587, -50, 0}, {931, -6979, -1064, 0}, {1817, -6977, -897, 0},
            {2718, -633, -42, 0}, {2186, -916, 1514, 0}, {2420, -3683, -42, 0},
            {1793, -2726, -959, 0}, {1934, -3199, 1018, 0}, {1051, -2182, 1353, 0},
            {1884, 1047, -28, 0}, {1653, 784, -906, 0}, {545, -1251, 1509, 0},
            {1203, -1208, 1793, 0}, {-76, -1340, 264, 0}, {429, -7591, 178, 0},
            {1028, -5972, 1179, 0}, {1854, -6148, 940, 0}, {455, -6215, 751, 0},
            {1809, -288, -1331, 0}, {1266, 350, -1290, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 23}, {
            {2026, 2922, 2033, 0}, {786, 1571, 3700, 0}, {-1253, -993, -3771, 0},
            {4092, -111, -156, 0}, {-1924, -168, -3612, 0}, {2314, -65, -3379, 0},
            {3945, 1031, -389, 0}, {2893, 245, 2889, 0}, {4084, -313, -12, 0},
            {2103, -284, -3503, 0}, {2099, -838, 3416, 0}, {-1704, -996, 3589, 0},
            {2603, 3159, -156, 0}, {2005, 2613, -2435, 0}, {1422, -664, 3784, 0},
            {-256, -694, 4029, 0}, {-3769, -252, 1583, 0}, {-3985, -274, -907, 0},
            {-677, -169, 4036, 0}, {3073, -149, 2704, 0}, {-3221, -171, 2524, 0},
            {1820, 419, -3645, 0}, {266, 1081, -3942, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(18, 3346), BAG2_COPY_OUT(20, 3348), BAG2_COPY_OUT(17, 3345),
            BAG2_COPY_OUT(4, 3332), BAG2_COPY_OUT(5, 3333), BAG2_COPY_OUT(3, 3331),
            BAG2_COPY_OUT(19, 3347),
        },
        .copy_in = {
            BAG2_COPY_IN(2574, 23), BAG2_COPY_IN(2582, 24), BAG2_COPY_IN(2573, 25),
            BAG2_COPY_IN(2575, 26), BAG2_COPY_IN(2572, 27), BAG2_COPY_IN(2571, 28),
            BAG2_COPY_IN(2583, 29), BAG2_COPY_IN(2576, 30),
        },
        .prims06 = {
            {{0, 14, 30, 1}, {612, 292, 599}, {0, 0}},
            {{0, 16, 2, 26}, {614, 600, 291}, {0, 0}},
            {{0, 7, 6, 8}, {605, 604, 606}, {0, 0}},
            {{0, 1, 0, 7}, {599, 598, 605}, {0, 0}},
            {{0, 6, 7, 0}, {604, 605, 598}, {0, 0}},
            {{0, 15, 7, 10}, {613, 605, 608}, {0, 0}},
            {{0, 0, 28, 25}, {598, 287, 289}, {0, 0}},
            {{0, 11, 18, 20}, {609, 616, 618}, {0, 0}},
            {{0, 10, 11, 15}, {608, 609, 613}, {0, 0}},
            {{0, 6, 12, 13}, {604, 610, 611}, {0, 0}},
            {{0, 21, 2, 9}, {619, 600, 607}, {0, 0}},
            {{0, 24, 23, 14}, {294, 290, 612}, {0, 0}},
            {{0, 26, 24, 16}, {291, 294, 614}, {0, 0}},
            {{0, 17, 16, 20}, {615, 614, 618}, {0, 0}},
            {{0, 8, 3, 19}, {606, 601, 617}, {0, 0}},
            {{0, 0, 12, 6}, {598, 610, 604}, {0, 0}},
            {{0, 7, 15, 1}, {605, 613, 599}, {0, 0}},
            {{0, 13, 21, 6}, {611, 619, 604}, {0, 0}},
            {{0, 1, 15, 14}, {599, 613, 612}, {0, 0}},
            {{0, 11, 16, 14}, {609, 614, 612}, {0, 0}},
            {{0, 28, 0, 1}, {287, 598, 599}, {0, 0}},
            {{0, 22, 2, 21}, {620, 600, 619}, {0, 0}},
            {{0, 8, 10, 7}, {606, 608, 605}, {0, 0}},
            {{0, 14, 23, 30}, {612, 290, 292}, {0, 0}},
            {{0, 5, 3, 8}, {603, 601, 606}, {0, 0}},
            {{0, 5, 9, 2}, {603, 607, 600}, {0, 0}},
            {{0, 17, 4, 2}, {615, 602, 600}, {0, 0}},
            {{0, 19, 10, 8}, {617, 608, 606}, {0, 0}},
            {{0, 2, 16, 17}, {600, 614, 615}, {0, 0}},
            {{0, 21, 13, 22}, {619, 611, 620}, {0, 0}},
            {{0, 14, 15, 11}, {612, 613, 609}, {0, 0}},
            {{0, 22, 27, 29}, {620, 288, 295}, {0, 0}},
            {{0, 13, 27, 22}, {611, 288, 620}, {0, 0}},
            {{0, 14, 16, 24}, {612, 614, 294}, {0, 0}},
            {{0, 8, 9, 5}, {606, 607, 603}, {0, 0}},
            {{0, 25, 27, 13}, {289, 288, 611}, {0, 0}},
            {{0, 30, 28, 1}, {292, 287, 599}, {0, 0}},
            {{0, 29, 2, 22}, {295, 600, 620}, {0, 0}},
            {{0, 2, 4, 5}, {600, 602, 603}, {0, 0}},
            {{0, 29, 26, 2}, {295, 291, 600}, {0, 0}},
            {{0, 13, 12, 25}, {611, 610, 289}, {0, 0}},
            {{0, 20, 16, 11}, {618, 614, 609}, {0, 0}},
            {{0, 25, 12, 0}, {289, 610, 598}, {0, 0}},
        },
        .prims07 = {
            {{9, 8, 6, 21}, {619, 604, 606, 607}},
            {{19, 18, 11, 10}, {608, 609, 616, 617}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3581, 1298, -638}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 17, .normal_base = 621, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 29, [7] = 3},
            .bbox = {
                {-1123, -6828, -1202, 0}, {1132, 1648, 1178, 0}, {-1445, -6828, 703, 0},
                {-464, -6828, -1509, 0}, {399, -6828, 1521, 0}, {-1445, 1648, 703, 0},
            },
        },
        .vertices = {
            {470, -18, -875, 0}, {-479, -19, -1042, 0}, {374, -470, 661, 0}, {1133, -2005, -134, 0},
            {507, -1710, -1079, 0}, {-1123, -2009, 29, 0}, {-600, -1711, -1203, 0},
            {582, -2254, 1023, 0}, {-782, -2256, 970, 0}, {-396, -1051, 815, 0},
            {-810, -528, 610, 0}, {609, -6829, -124, 0}, {378, -6829, -826, 0},
            {-446, -6829, 676, 0}, {-677, -6829, -124, 0}, {-446, -6829, -826, 0},
            {378, -6829, 676, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 17}, {
            {2375, 240, -3329, 0}, {-2005, 236, -3564, 0}, {1854, 30, 3652, 0},
            {4065, -54, -501, 0}, {2540, 174, -3208, 0}, {-4091, -98, 179, 0},
            {-2149, 94, -3486, 0}, {2082, 205, 3522, 0}, {-2479, 239, 3252, 0},
            {-414, 261, 4067, 0}, {-2860, -19, 2932, 0}, {4042, -380, 541, 0},
            {2242, -330, -3412, 0}, {-2442, -416, 3262, 0}, {-4076, -350, -205, 0},
            {-2288, -341, -3380, 0}, {2453, -357, 3260, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 3597), BAG2_COPY_OUT(14, 3598), BAG2_COPY_OUT(15, 3599),
            BAG2_COPY_OUT(12, 3596), BAG2_COPY_OUT(11, 3595), BAG2_COPY_OUT(16, 3600),
        },
        .copy_in = {
            BAG2_COPY_IN(3331, 17), BAG2_COPY_IN(3332, 18), BAG2_COPY_IN(3333, 19),
            BAG2_COPY_IN(3345, 20), BAG2_COPY_IN(3346, 21), BAG2_COPY_IN(3347, 22),
            BAG2_COPY_IN(3348, 23),
        },
        .prims06 = {
            {{0, 21, 22, 2}, {616, 617, 623}, {0, 0}},
            {{0, 21, 9, 10}, {616, 630, 631}, {0, 0}},
            {{0, 17, 2, 22}, {601, 623, 617}, {0, 0}},
            {{0, 10, 23, 21}, {631, 618, 616}, {0, 0}},
            {{0, 2, 9, 21}, {623, 630, 616}, {0, 0}},
            {{0, 7, 8, 9}, {628, 629, 630}, {0, 0}},
            {{0, 20, 5, 6}, {615, 626, 627}, {0, 0}},
            {{0, 13, 14, 5}, {634, 635, 626}, {0, 0}},
            {{0, 17, 0, 4}, {601, 621, 625}, {0, 0}},
            {{0, 13, 8, 7}, {634, 629, 628}, {0, 0}},
            {{0, 11, 16, 7}, {632, 637, 628}, {0, 0}},
            {{0, 12, 11, 3}, {633, 632, 624}, {0, 0}},
            {{0, 12, 4, 6}, {633, 625, 627}, {0, 0}},
            {{0, 6, 1, 20}, {627, 622, 615}, {0, 0}},
            {{0, 4, 3, 17}, {625, 624, 601}, {0, 0}},
            {{0, 20, 1, 18}, {615, 622, 602}, {0, 0}},
            {{0, 5, 8, 13}, {626, 629, 634}, {0, 0}},
            {{0, 7, 3, 11}, {628, 624, 632}, {0, 0}},
            {{0, 19, 0, 17}, {603, 621, 601}, {0, 0}},
            {{0, 3, 4, 12}, {624, 625, 633}, {0, 0}},
            {{0, 17, 3, 7}, {601, 624, 628}, {0, 0}},
            {{0, 7, 16, 13}, {628, 637, 634}, {0, 0}},
            {{0, 9, 2, 7}, {630, 623, 628}, {0, 0}},
            {{0, 6, 15, 12}, {627, 636, 633}, {0, 0}},
            {{0, 8, 5, 20}, {629, 626, 615}, {0, 0}},
            {{0, 8, 20, 10}, {629, 615, 631}, {0, 0}},
            {{0, 7, 2, 17}, {628, 623, 601}, {0, 0}},
            {{0, 10, 9, 8}, {631, 630, 629}, {0, 0}},
            {{0, 23, 10, 20}, {618, 631, 615}, {0, 0}},
        },
        .prims07 = {
            {{14, 15, 6, 5}, {626, 627, 636, 635}},
            {{1, 6, 4, 0}, {621, 625, 627, 622}},
            {{19, 18, 1, 0}, {621, 622, 602, 603}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1401, -7620, 0}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 54, .normal_base = 638, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[5] = 12, [6] = 34, [7] = 21},
            .bbox = {
                {-1587, -6215, -1601, 0}, {1530, -53, 2075, 0}, {-2363, -6215, 1349, 0},
                {-421, -6215, -2077, 0}, {-2, -6215, 2687, 0}, {-2363, -53, 1349, 0},
            },
        },
        .vertices = {
            {-1462, -595, 2, 0}, {688, -185, -1239, 0}, {-745, -185, 1243, 0},
            {-745, -595, 1243, 0}, {-745, -185, -1239, 0}, {688, -185, 1243, 0},
            {688, -595, 1243, 0}, {1405, -185, 2, 0}, {1405, -595, 2, 0}, {688, -595, -1239, 0},
            {-489, -6016, -178, 0}, {-584, -5787, 897, 0}, {38, -6216, -182, 0},
            {541, -4283, -1467, 0}, {76, -4017, -1601, 0}, {-1162, -2467, 623, 0},
            {-746, -3360, 2076, 0}, {-1315, -2729, 1792, 0}, {-1023, -3205, 1282, 0},
            {-1041, -4540, 2071, 0}, {-1359, -4410, 1919, 0}, {-1124, -4261, 1524, 0},
            {-323, -2289, 1740, 0}, {-817, -4357, 1637, 0}, {-393, -3161, 1427, 0},
            {-932, -1350, 1380, 0}, {-369, -708, 773, 0}, {-603, -708, -162, 0},
            {236, -4362, -169, 0}, {-142, -5819, -1212, 0}, {-572, -5620, -1349, 0},
            {-62, -6008, 813, 0}, {-1462, -185, 2, 0}, {-745, -595, -1239, 0},
            {1051, -3379, -177, 0}, {716, -3304, -1433, 0}, {833, -4625, -177, 0},
            {157, -3246, 1171, 0}, {697, -708, -162, 0}, {-369, -708, -940, 0},
            {157, -3095, -1601, 0}, {598, -4526, 1104, 0}, {76, -4259, 1204, 0},
            {-445, -1719, -1433, 0}, {831, -3250, 1030, 0}, {366, -2708, -161, 0},
            {464, -708, 773, 0}, {464, -708, -940, 0}, {-1588, -402, -19, 0},
            {-808, -402, -1369, 0}, {751, -402, 1331, 0}, {1531, -402, -19, 0},
            {-808, -402, 1331, 0}, {751, -402, -1369, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, 45, 0}, {1723, 2267, -2944, 0}, {-1816, 1829, 3183, 0},
            {-1769, -2000, 3107, 0}, {-1723, 2267, -2944, 0}, {1816, 1829, 3183, 0},
            {1769, -2000, 3107, 0}, {3541, 2058, 39, 0}, {3432, -2235, 45, 0},
            {1662, -2447, -2833, 0}, {-3541, 2058, 39, 0}, {-1662, -2447, -2833, 0},
            {-4094, -111, 50, 0}, {-2070, -110, -3533, 0}, {2028, -102, 3557, 0},
            {4094, -111, 50, 0}, {-2028, -102, 3557, 0}, {2070, -110, -3533, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 36}, {
            {-3781, -1571, -116, 0}, {-2847, -1764, 2358, 0}, {1487, -3801, -345, 0},
            {2663, -993, -2950, 0}, {-2743, 433, -3011, 0}, {-3619, -692, -1789, 0},
            {1768, -62, 3694, 0}, {-3884, 322, 1259, 0}, {-2092, -2416, -2563, 0},
            {1076, -3022, 2547, 0}, {-3517, -2100, -27, 0}, {-1214, -2098, -3302, 0},
            {1663, -47, 3743, 0}, {1924, -2878, -2189, 0}, {2500, -3237, 224, 0},
            {-2292, 2469, 2330, 0}, {-2133, 2123, 2779, 0}, {-4054, 384, -444, 0},
            {-3970, 1007, 53, 0}, {1345, -2667, -2803, 0}, {-2619, -1807, -2579, 0},
            {1133, -3018, 2527, 0}, {4092, -79, -163, 0}, {3245, 278, -2484, 0},
            {3888, -1271, -202, 0}, {-808, -2266, 3315, 0}, {4080, 340, -109, 0},
            {-1911, 1048, -3468, 0}, {-1601, 112, -3769, 0}, {2666, -1017, 2938, 0},
            {-2834, 490, 2916, 0}, {-3471, -11, -2175, 0}, {3153, -102, 2612, 0},
            {-3185, -2307, -1145, 0}, {2230, 1351, 3159, 0}, {2004, 970, -3438, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3595, 54), BAG2_COPY_IN(3596, 55), BAG2_COPY_IN(3597, 56),
            BAG2_COPY_IN(3598, 57), BAG2_COPY_IN(3599, 58), BAG2_COPY_IN(3600, 59),
        },
        .prims05 = {
            {{8, 51, 53, 9}, {647, 655, 653, 646}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 33, 49, 48}, {650, 651, 649, 638}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{6, 3, 52, 50}, {652, 654, 641, 644}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{0, 48, 52, 3}, {641, 654, 650, 638}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{33, 9, 53, 49}, {651, 655, 647, 649}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{8, 6, 50, 51}, {653, 652, 644, 646}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{7, 51, 50, 5}, {643, 652, 653, 645}, {{228, 160}, {227, 168}, {254, 168}, {253, 160}}, 0x00, 5, {0, 0}},
            {{7, 1, 53, 51}, {653, 655, 639, 645}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{1, 4, 49, 53}, {655, 651, 642, 639}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{32, 48, 49, 4}, {642, 651, 650, 648}, {{228, 160}, {227, 168}, {254, 168}, {253, 160}}, 0x00, 5, {0, 0}},
            {{32, 2, 52, 48}, {650, 654, 640, 648}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{2, 5, 50, 52}, {654, 652, 643, 640}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 18, 45, 15}, {664, 689, 661}, {0, 0}},
            {{0, 24, 22, 37}, {670, 668, 681}, {0, 0}},
            {{0, 38, 54, 55}, {682, 632, 633}, {0, 0}},
            {{0, 39, 47, 55}, {683, 691, 633}, {0, 0}},
            {{0, 27, 39, 58}, {673, 683, 636}, {0, 0}},
            {{0, 27, 57, 56}, {673, 635, 634}, {0, 0}},
            {{0, 35, 34, 38}, {679, 678, 682}, {0, 0}},
            {{0, 22, 25, 46}, {668, 671, 690}, {0, 0}},
            {{0, 44, 37, 22}, {688, 681, 668}, {0, 0}},
            {{0, 44, 46, 38}, {688, 690, 682}, {0, 0}},
            {{0, 45, 40, 43}, {689, 684, 687}, {0, 0}},
            {{0, 25, 17, 15}, {671, 663, 661}, {0, 0}},
            {{0, 24, 16, 22}, {670, 662, 668}, {0, 0}},
            {{0, 40, 35, 47}, {684, 679, 691}, {0, 0}},
            {{0, 45, 27, 15}, {689, 673, 661}, {0, 0}},
            {{0, 47, 39, 43}, {691, 683, 687}, {0, 0}},
            {{0, 43, 39, 27}, {687, 683, 673}, {0, 0}},
            {{0, 27, 26, 25}, {673, 672, 671}, {0, 0}},
            {{0, 38, 47, 35}, {682, 691, 679}, {0, 0}},
            {{0, 24, 37, 45}, {670, 681, 689}, {0, 0}},
            {{0, 38, 46, 59}, {682, 690, 637}, {0, 0}},
            {{0, 45, 18, 24}, {689, 664, 670}, {0, 0}},
            {{0, 15, 27, 25}, {661, 673, 671}, {0, 0}},
            {{0, 22, 46, 44}, {668, 690, 688}, {0, 0}},
            {{0, 59, 54, 38}, {637, 632, 682}, {0, 0}},
            {{0, 56, 26, 27}, {634, 672, 673}, {0, 0}},
            {{0, 58, 57, 27}, {636, 635, 673}, {0, 0}},
            {{0, 55, 47, 38}, {633, 691, 682}, {0, 0}},
            {{0, 55, 58, 39}, {633, 636, 683}, {0, 0}},
            {{0, 47, 43, 40}, {691, 687, 684}, {0, 0}},
            {{0, 46, 25, 26}, {690, 671, 672}, {0, 0}},
            {{0, 15, 17, 18}, {661, 663, 664}, {0, 0}},
            {{0, 38, 34, 44}, {682, 678, 688}, {0, 0}},
            {{0, 27, 45, 43}, {673, 689, 687}, {0, 0}},
        },
        .prims07 = {
            {{42, 37, 44, 41}, {685, 688, 681, 686}},
            {{14, 40, 45, 28}, {674, 689, 684, 660}},
            {{37, 42, 28, 45}, {689, 674, 686, 681}},
            {{31, 12, 10, 11}, {657, 656, 658, 677}},
            {{21, 18, 17, 20}, {666, 663, 664, 667}},
            {{16, 17, 25, 22}, {668, 671, 663, 662}},
            {{11, 10, 28, 42}, {686, 674, 656, 657}},
            {{34, 36, 41, 44}, {688, 685, 680, 678}},
            {{35, 13, 36, 34}, {678, 680, 659, 679}},
            {{14, 13, 35, 40}, {684, 679, 659, 660}},
            {{21, 20, 19, 23}, {669, 665, 666, 667}},
            {{19, 20, 17, 16}, {662, 663, 666, 665}},
            {{23, 19, 16, 24}, {670, 662, 665, 669}},
            {{21, 23, 24, 18}, {664, 670, 669, 667}},
            {{56, 59, 46, 26}, {672, 690, 637, 634}},
            {{29, 13, 14, 30}, {676, 660, 659, 675}},
            {{29, 12, 36, 13}, {659, 680, 658, 675}},
            {{31, 41, 36, 12}, {658, 680, 685, 677}},
            {{31, 11, 42, 41}, {685, 686, 657, 677}},
            {{29, 30, 10, 12}, {658, 656, 676, 675}},
            {{30, 14, 28, 10}, {656, 674, 660, 676}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-88, -6775, 0}, 0},
    },
    /* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 692, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 43, [7] = 2},
            .bbox = {
                {-76, -7590, -2124, 0}, {2718, 1377, 1331, 0}, {-220, -7590, 1204, 0},
                {107, -7590, -2127, 0}, {2576, -7590, 1479, 0}, {-220, 1377, 1204, 0},
            },
        },
        .vertices = {
            {1696, 772, -1014, 0}, {1118, 387, -1633, 0}, {728, -1367, 1216, 0},
            {2314, -7587, 50, 0}, {931, -6979, 1064, 0}, {1817, -6977, 897, 0}, {2718, -633, 42, 0},
            {2186, -916, -1514, 0}, {2420, -3683, 42, 0}, {1793, -2726, 959, 0},
            {1934, -3199, -1018, 0}, {1051, -2182, -1353, 0}, {1884, 1047, 28, 0},
            {1653, 784, 906, 0}, {545, -1251, -1509, 0}, {1203, -1208, -1793, 0},
            {-76, -1340, -264, 0}, {429, -7591, -178, 0}, {1028, -5972, -1179, 0},
            {1854, -6148, -940, 0}, {455, -6215, -751, 0}, {1809, -288, 1331, 0},
            {1266, 350, 1290, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 23}, {
            {2026, 2922, -2033, 0}, {786, 1571, -3700, 0}, {-1253, -993, 3771, 0},
            {4092, -111, 156, 0}, {-1924, -168, 3612, 0}, {2314, -65, 3379, 0},
            {3945, 1031, 389, 0}, {2893, 245, -2889, 0}, {4084, -313, 12, 0}, {2103, -284, 3503, 0},
            {2099, -838, -3416, 0}, {-1704, -996, -3589, 0}, {2603, 3159, 156, 0},
            {2005, 2613, 2435, 0}, {1422, -664, -3784, 0}, {-256, -694, -4029, 0},
            {-3769, -252, -1583, 0}, {-3985, -274, 907, 0}, {-677, -169, -4036, 0},
            {3073, -149, -2704, 0}, {-3221, -171, -2524, 0}, {1820, 419, 3645, 0},
            {266, 1081, 3942, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(18, 4114), BAG2_COPY_OUT(20, 4116), BAG2_COPY_OUT(17, 4113),
            BAG2_COPY_OUT(4, 4100), BAG2_COPY_OUT(5, 4101), BAG2_COPY_OUT(3, 4099),
            BAG2_COPY_OUT(19, 4115),
        },
        .copy_in = {
            BAG2_COPY_IN(2324, 23), BAG2_COPY_IN(2319, 24), BAG2_COPY_IN(2318, 25),
            BAG2_COPY_IN(2325, 26), BAG2_COPY_IN(2317, 27), BAG2_COPY_IN(2316, 28),
            BAG2_COPY_IN(2326, 29), BAG2_COPY_IN(2327, 30),
        },
        .prims06 = {
            {{0, 1, 30, 14}, {693, 246, 706}, {0, 0}},
            {{0, 26, 2, 16}, {244, 694, 708}, {0, 0}},
            {{0, 8, 6, 7}, {700, 698, 699}, {0, 0}},
            {{0, 7, 0, 1}, {699, 692, 693}, {0, 0}},
            {{0, 0, 7, 6}, {692, 699, 698}, {0, 0}},
            {{0, 10, 7, 15}, {702, 699, 707}, {0, 0}},
            {{0, 25, 28, 0}, {241, 239, 692}, {0, 0}},
            {{0, 20, 18, 11}, {712, 710, 703}, {0, 0}},
            {{0, 15, 11, 10}, {707, 703, 702}, {0, 0}},
            {{0, 13, 12, 6}, {705, 704, 698}, {0, 0}},
            {{0, 9, 2, 21}, {701, 694, 713}, {0, 0}},
            {{0, 14, 23, 24}, {706, 243, 242}, {0, 0}},
            {{0, 16, 24, 26}, {708, 242, 244}, {0, 0}},
            {{0, 20, 16, 17}, {712, 708, 709}, {0, 0}},
            {{0, 19, 3, 8}, {711, 695, 700}, {0, 0}},
            {{0, 6, 12, 0}, {698, 704, 692}, {0, 0}},
            {{0, 1, 15, 7}, {693, 707, 699}, {0, 0}},
            {{0, 6, 21, 13}, {698, 713, 705}, {0, 0}},
            {{0, 14, 15, 1}, {706, 707, 693}, {0, 0}},
            {{0, 14, 16, 11}, {706, 708, 703}, {0, 0}},
            {{0, 1, 0, 28}, {693, 692, 239}, {0, 0}},
            {{0, 21, 2, 22}, {713, 694, 714}, {0, 0}},
            {{0, 7, 10, 8}, {699, 702, 700}, {0, 0}},
            {{0, 30, 23, 14}, {246, 243, 706}, {0, 0}},
            {{0, 8, 3, 5}, {700, 695, 697}, {0, 0}},
            {{0, 2, 9, 5}, {694, 701, 697}, {0, 0}},
            {{0, 2, 4, 17}, {694, 696, 709}, {0, 0}},
            {{0, 8, 10, 19}, {700, 702, 711}, {0, 0}},
            {{0, 17, 16, 2}, {709, 708, 694}, {0, 0}},
            {{0, 22, 13, 21}, {714, 705, 713}, {0, 0}},
            {{0, 11, 15, 14}, {703, 707, 706}, {0, 0}},
            {{0, 29, 27, 22}, {245, 240, 714}, {0, 0}},
            {{0, 22, 27, 13}, {714, 240, 705}, {0, 0}},
            {{0, 24, 16, 14}, {242, 708, 706}, {0, 0}},
            {{0, 5, 9, 8}, {697, 701, 700}, {0, 0}},
            {{0, 13, 27, 25}, {705, 240, 241}, {0, 0}},
            {{0, 1, 28, 30}, {693, 239, 246}, {0, 0}},
            {{0, 22, 2, 29}, {714, 694, 245}, {0, 0}},
            {{0, 5, 4, 2}, {697, 696, 694}, {0, 0}},
            {{0, 2, 26, 29}, {694, 244, 245}, {0, 0}},
            {{0, 25, 12, 13}, {241, 704, 705}, {0, 0}},
            {{0, 11, 16, 20}, {703, 708, 712}, {0, 0}},
            {{0, 0, 12, 25}, {692, 704, 241}, {0, 0}},
        },
        .prims07 = {
            {{9, 21, 6, 8}, {700, 698, 713, 701}},
            {{19, 10, 11, 18}, {710, 703, 702, 711}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {3581, 1298, 638}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 17, .normal_base = 715, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 29, [7] = 3},
            .bbox = {
                {-1123, -6828, -1178, 0}, {1132, 1648, 1202, 0}, {-1445, -6828, -703, 0},
                {399, -6828, -1521, 0}, {-464, -6828, 1509, 0}, {-1445, 1648, -703, 0},
            },
        },
        .vertices = {
            {470, -18, 875, 0}, {-479, -19, 1042, 0}, {374, -470, -661, 0}, {1133, -2005, 134, 0},
            {507, -1710, 1079, 0}, {-1123, -2009, -29, 0}, {-600, -1711, 1203, 0},
            {582, -2254, -1023, 0}, {-782, -2256, -970, 0}, {-396, -1051, -815, 0},
            {-810, -528, -610, 0}, {609, -6829, 124, 0}, {378, -6829, 826, 0},
            {-446, -6829, -676, 0}, {-677, -6829, 124, 0}, {-446, -6829, 826, 0},
            {378, -6829, -676, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 17}, {
            {2375, 240, 3329, 0}, {-2005, 236, 3564, 0}, {1854, 30, -3652, 0}, {4065, -54, 501, 0},
            {2540, 174, 3208, 0}, {-4091, -98, -179, 0}, {-2149, 94, 3486, 0},
            {2082, 205, -3522, 0}, {-2479, 239, -3252, 0}, {-414, 261, -4067, 0},
            {-2860, -19, -2932, 0}, {4042, -380, -541, 0}, {2242, -330, 3412, 0},
            {-2442, -416, -3262, 0}, {-4076, -350, 205, 0}, {-2288, -341, 3380, 0},
            {2453, -357, -3260, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 4365), BAG2_COPY_OUT(14, 4366), BAG2_COPY_OUT(15, 4367),
            BAG2_COPY_OUT(12, 4364), BAG2_COPY_OUT(11, 4363), BAG2_COPY_OUT(16, 4368),
        },
        .copy_in = {
            BAG2_COPY_IN(4099, 17), BAG2_COPY_IN(4100, 18), BAG2_COPY_IN(4101, 19),
            BAG2_COPY_IN(4113, 20), BAG2_COPY_IN(4114, 21), BAG2_COPY_IN(4115, 22),
            BAG2_COPY_IN(4116, 23),
        },
        .prims06 = {
            {{0, 2, 22, 21}, {717, 711, 710}, {0, 0}},
            {{0, 10, 9, 21}, {725, 724, 710}, {0, 0}},
            {{0, 22, 2, 17}, {711, 717, 695}, {0, 0}},
            {{0, 21, 23, 10}, {710, 712, 725}, {0, 0}},
            {{0, 21, 9, 2}, {710, 724, 717}, {0, 0}},
            {{0, 9, 8, 7}, {724, 723, 722}, {0, 0}},
            {{0, 6, 5, 20}, {721, 720, 709}, {0, 0}},
            {{0, 5, 14, 13}, {720, 729, 728}, {0, 0}},
            {{0, 4, 0, 17}, {719, 715, 695}, {0, 0}},
            {{0, 7, 8, 13}, {722, 723, 728}, {0, 0}},
            {{0, 7, 16, 11}, {722, 731, 726}, {0, 0}},
            {{0, 3, 11, 12}, {718, 726, 727}, {0, 0}},
            {{0, 6, 4, 12}, {721, 719, 727}, {0, 0}},
            {{0, 20, 1, 6}, {709, 716, 721}, {0, 0}},
            {{0, 17, 3, 4}, {695, 718, 719}, {0, 0}},
            {{0, 18, 1, 20}, {696, 716, 709}, {0, 0}},
            {{0, 13, 8, 5}, {728, 723, 720}, {0, 0}},
            {{0, 11, 3, 7}, {726, 718, 722}, {0, 0}},
            {{0, 17, 0, 19}, {695, 715, 697}, {0, 0}},
            {{0, 12, 4, 3}, {727, 719, 718}, {0, 0}},
            {{0, 7, 3, 17}, {722, 718, 695}, {0, 0}},
            {{0, 13, 16, 7}, {728, 731, 722}, {0, 0}},
            {{0, 7, 2, 9}, {722, 717, 724}, {0, 0}},
            {{0, 12, 15, 6}, {727, 730, 721}, {0, 0}},
            {{0, 20, 5, 8}, {709, 720, 723}, {0, 0}},
            {{0, 10, 20, 8}, {725, 709, 723}, {0, 0}},
            {{0, 17, 2, 7}, {695, 717, 722}, {0, 0}},
            {{0, 8, 9, 10}, {723, 724, 725}, {0, 0}},
            {{0, 20, 10, 23}, {709, 725, 712}, {0, 0}},
        },
        .prims07 = {
            {{14, 5, 6, 15}, {730, 721, 720, 729}},
            {{1, 0, 4, 6}, {721, 719, 715, 716}},
            {{19, 0, 1, 18}, {696, 716, 715, 697}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1401, -7620, 0}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 54, .normal_base = 732, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[5] = 12, [6] = 34, [7] = 21},
            .bbox = {
                {-1587, -6215, -2075, 0}, {1530, -53, 1601, 0}, {-2363, -6215, -1349, 0},
                {-2, -6215, -2687, 0}, {-421, -6215, 2077, 0}, {-2363, -53, -1349, 0},
            },
        },
        .vertices = {
            {-1462, -595, -2, 0}, {688, -185, 1239, 0}, {-745, -185, -1243, 0},
            {-745, -595, -1243, 0}, {-745, -185, 1239, 0}, {688, -185, -1243, 0},
            {688, -595, -1243, 0}, {1405, -185, -2, 0}, {1405, -595, -2, 0}, {688, -595, 1239, 0},
            {-489, -6016, 178, 0}, {-584, -5787, -897, 0}, {38, -6216, 182, 0},
            {541, -4283, 1467, 0}, {76, -4017, 1601, 0}, {-1162, -2467, -623, 0},
            {-746, -3360, -2076, 0}, {-1315, -2729, -1792, 0}, {-1023, -3205, -1282, 0},
            {-1041, -4540, -2071, 0}, {-1359, -4410, -1919, 0}, {-1124, -4261, -1524, 0},
            {-323, -2289, -1740, 0}, {-817, -4357, -1637, 0}, {-393, -3161, -1427, 0},
            {-932, -1350, -1380, 0}, {-369, -708, -773, 0}, {-603, -708, 162, 0},
            {236, -4362, 169, 0}, {-142, -5819, 1212, 0}, {-572, -5620, 1349, 0},
            {-62, -6008, -813, 0}, {-1462, -185, -2, 0}, {-745, -595, 1239, 0},
            {1051, -3379, 177, 0}, {716, -3304, 1433, 0}, {833, -4625, 177, 0},
            {157, -3246, -1171, 0}, {697, -708, 162, 0}, {-369, -708, 940, 0},
            {157, -3095, 1601, 0}, {598, -4526, -1104, 0}, {76, -4259, -1204, 0},
            {-445, -1719, 1433, 0}, {831, -3250, -1030, 0}, {366, -2708, 161, 0},
            {464, -708, -773, 0}, {464, -708, 940, 0}, {-1588, -402, 19, 0}, {-808, -402, 1369, 0},
            {751, -402, -1331, 0}, {1531, -402, 19, 0}, {-808, -402, -1331, 0},
            {751, -402, 1369, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, -45, 0}, {1723, 2267, 2944, 0}, {-1816, 1829, -3183, 0},
            {-1769, -2000, -3107, 0}, {-1723, 2267, 2944, 0}, {1816, 1829, -3183, 0},
            {1769, -2000, -3107, 0}, {3541, 2058, -39, 0}, {3432, -2235, -45, 0},
            {1662, -2447, 2833, 0}, {-3541, 2058, -39, 0}, {-1662, -2447, 2833, 0},
            {-4094, -111, -50, 0}, {-2070, -110, 3533, 0}, {2028, -102, -3557, 0},
            {4094, -111, -50, 0}, {-2028, -102, -3557, 0}, {2070, -110, 3533, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 36}, {
            {-3781, -1571, 116, 0}, {-2847, -1764, -2358, 0}, {1487, -3801, 345, 0},
            {2663, -993, 2950, 0}, {-2743, 433, 3011, 0}, {-3619, -692, 1789, 0},
            {1768, -62, -3694, 0}, {-3884, 322, -1259, 0}, {-2092, -2416, 2563, 0},
            {1076, -3022, -2547, 0}, {-3517, -2100, 27, 0}, {-1214, -2098, 3302, 0},
            {1663, -47, -3743, 0}, {1924, -2878, 2189, 0}, {2500, -3237, -224, 0},
            {-2292, 2469, -2330, 0}, {-2133, 2123, -2779, 0}, {-4054, 384, 444, 0},
            {-3970, 1007, -53, 0}, {1345, -2667, 2803, 0}, {-2619, -1807, 2579, 0},
            {1133, -3018, -2527, 0}, {4092, -79, 163, 0}, {3245, 278, 2484, 0},
            {3888, -1271, 202, 0}, {-808, -2266, -3315, 0}, {4080, 340, 109, 0},
            {-1911, 1048, 3468, 0}, {-1601, 112, 3769, 0}, {2666, -1017, -2938, 0},
            {-2834, 490, -2916, 0}, {-3471, -11, 2175, 0}, {3153, -102, -2612, 0},
            {-3185, -2307, 1145, 0}, {2230, 1351, -3159, 0}, {2004, 970, 3438, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4363, 54), BAG2_COPY_IN(4364, 55), BAG2_COPY_IN(4365, 56),
            BAG2_COPY_IN(4366, 57), BAG2_COPY_IN(4367, 58), BAG2_COPY_IN(4368, 59),
        },
        .prims05 = {
            {{8, 9, 53, 51}, {747, 749, 741, 740}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 48, 49, 33}, {743, 745, 744, 732}, {{228, 175}, {227, 168}, {254, 168}, {253, 175}}, 0x00, 5, {0, 0}},
            {{3, 6, 50, 52}, {748, 746, 738, 735}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 3, 52, 48}, {744, 748, 735, 732}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{9, 33, 49, 53}, {749, 745, 743, 741}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{8, 51, 50, 6}, {738, 746, 747, 740}, {{228, 175}, {227, 168}, {254, 168}, {253, 175}}, 0x00, 5, {0, 0}},
            {{7, 5, 50, 51}, {747, 746, 737, 739}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{7, 51, 53, 1}, {733, 749, 747, 739}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{4, 1, 53, 49}, {745, 749, 733, 736}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{32, 4, 49, 48}, {744, 745, 736, 742}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{32, 48, 52, 2}, {734, 748, 744, 742}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{5, 2, 52, 50}, {746, 748, 734, 737}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 15, 45, 18}, {755, 783, 758}, {0, 0}},
            {{0, 37, 22, 24}, {775, 762, 764}, {0, 0}},
            {{0, 55, 54, 38}, {727, 726, 776}, {0, 0}},
            {{0, 55, 47, 39}, {727, 785, 777}, {0, 0}},
            {{0, 58, 39, 27}, {730, 777, 767}, {0, 0}},
            {{0, 56, 57, 27}, {728, 729, 767}, {0, 0}},
            {{0, 38, 34, 35}, {776, 772, 773}, {0, 0}},
            {{0, 46, 25, 22}, {784, 765, 762}, {0, 0}},
            {{0, 22, 37, 44}, {762, 775, 782}, {0, 0}},
            {{0, 38, 46, 44}, {776, 784, 782}, {0, 0}},
            {{0, 43, 40, 45}, {781, 778, 783}, {0, 0}},
            {{0, 15, 17, 25}, {755, 757, 765}, {0, 0}},
            {{0, 22, 16, 24}, {762, 756, 764}, {0, 0}},
            {{0, 47, 35, 40}, {785, 773, 778}, {0, 0}},
            {{0, 15, 27, 45}, {755, 767, 783}, {0, 0}},
            {{0, 43, 39, 47}, {781, 777, 785}, {0, 0}},
            {{0, 27, 39, 43}, {767, 777, 781}, {0, 0}},
            {{0, 25, 26, 27}, {765, 766, 767}, {0, 0}},
            {{0, 35, 47, 38}, {773, 785, 776}, {0, 0}},
            {{0, 45, 37, 24}, {783, 775, 764}, {0, 0}},
            {{0, 59, 46, 38}, {731, 784, 776}, {0, 0}},
            {{0, 24, 18, 45}, {764, 758, 783}, {0, 0}},
            {{0, 25, 27, 15}, {765, 767, 755}, {0, 0}},
            {{0, 44, 46, 22}, {782, 784, 762}, {0, 0}},
            {{0, 38, 54, 59}, {776, 726, 731}, {0, 0}},
            {{0, 27, 26, 56}, {767, 766, 728}, {0, 0}},
            {{0, 27, 57, 58}, {767, 729, 730}, {0, 0}},
            {{0, 38, 47, 55}, {776, 785, 727}, {0, 0}},
            {{0, 39, 58, 55}, {777, 730, 727}, {0, 0}},
            {{0, 40, 43, 47}, {778, 781, 785}, {0, 0}},
            {{0, 26, 25, 46}, {766, 765, 784}, {0, 0}},
            {{0, 18, 17, 15}, {758, 757, 755}, {0, 0}},
            {{0, 44, 34, 38}, {782, 772, 776}, {0, 0}},
            {{0, 43, 45, 27}, {781, 783, 767}, {0, 0}},
        },
        .prims07 = {
            {{42, 41, 44, 37}, {775, 782, 779, 780}},
            {{14, 28, 45, 40}, {778, 783, 768, 754}},
            {{37, 45, 28, 42}, {780, 768, 783, 775}},
            {{31, 11, 10, 12}, {752, 750, 751, 771}},
            {{21, 20, 17, 18}, {758, 757, 760, 761}},
            {{16, 22, 25, 17}, {757, 765, 762, 756}},
            {{11, 42, 28, 10}, {750, 768, 780, 751}},
            {{34, 44, 41, 36}, {774, 779, 782, 772}},
            {{35, 34, 36, 13}, {753, 774, 772, 773}},
            {{14, 40, 35, 13}, {753, 773, 778, 754}},
            {{21, 23, 19, 20}, {760, 759, 763, 761}},
            {{19, 16, 17, 20}, {760, 757, 756, 759}},
            {{23, 24, 16, 19}, {759, 756, 764, 763}},
            {{21, 18, 24, 23}, {763, 764, 758, 761}},
            {{56, 26, 46, 59}, {731, 784, 766, 728}},
            {{29, 30, 14, 13}, {753, 754, 770, 769}},
            {{29, 13, 36, 12}, {752, 774, 753, 769}},
            {{31, 12, 36, 41}, {779, 774, 752, 771}},
            {{31, 41, 42, 11}, {751, 780, 779, 771}},
            {{29, 12, 10, 30}, {770, 750, 752, 769}},
            {{30, 10, 28, 14}, {754, 768, 750, 770}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-88, -6775, 0}, 0},
    },
    /* node 19: type 1, parent -1, next sibling -1, first child 20, next root 25 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 58, .normal_base = 786, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[5] = 12, [6] = 38, [7] = 23},
            .bbox = {
                {-2084, -5026, -1610, 0}, {1530, -53, 2337, 0}, {-2928, -5026, -334, 0},
                {315, -5026, -2171, 0}, {-1273, -5026, 2587, 0}, {-2928, -53, -334, 0},
            },
        },
        .vertices = {
            {-1462, -595, 2, 0}, {688, -185, -1239, 0}, {-745, -185, 1243, 0},
            {-745, -595, 1243, 0}, {-745, -185, -1239, 0}, {688, -185, 1243, 0},
            {688, -595, 1243, 0}, {1405, -185, 2, 0}, {1405, -595, 2, 0}, {688, -595, -1239, 0},
            {-1462, -185, 2, 0}, {-745, -595, -1239, 0}, {-1588, -402, -19, 0},
            {-808, -402, -1369, 0}, {751, -402, 1331, 0}, {1531, -402, -19, 0},
            {-808, -402, 1331, 0}, {751, -402, -1369, 0}, {1009, -3549, -108, 0},
            {734, -3398, -1433, 0}, {170, -3215, -1611, 0}, {132, -4752, -108, 0},
            {79, -4268, -1469, 0}, {-158, -3786, -1611, 0}, {-8, -5027, 1245, 0},
            {-1411, -4779, -89, 0}, {-954, -4326, -1311, 0}, {-692, -3869, -1471, 0},
            {-1202, -5007, 1129, 0}, {-395, -2345, -1591, 0}, {170, -3393, 1436, 0},
            {803, -3398, 1289, 0}, {-1247, -2503, 738, 0}, {-1073, -3386, 2337, 0},
            {-1561, -2642, 2080, 0}, {-1616, -3202, 1542, 0}, {-1492, -4418, 1912, 0},
            {-1713, -4329, 1807, 0}, {-1672, -3899, 1391, 0}, {-281, -2163, 2025, 0},
            {-1204, -3977, 1509, 0}, {-429, -3021, 1859, 0}, {-152, -2759, 70, 0},
            {-2085, -3966, 84, 0}, {-1401, -3753, -1200, 0}, {-1036, -3418, -1344, 0},
            {-1726, -4369, 1001, 0}, {-1361, -4148, 1097, 0}, {-1683, -3642, 54, 0},
            {-293, -4421, 1351, 0}, {-1014, -4490, 1235, 0}, {-942, -3358, 1772, 0},
            {-369, -708, 773, 0}, {-603, -708, -162, 0}, {697, -708, -162, 0},
            {-369, -708, -940, 0}, {464, -708, 773, 0}, {464, -708, -940, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, 45, 0}, {1723, 2267, -2944, 0}, {-1816, 1829, 3183, 0},
            {-1769, -2000, 3107, 0}, {-1723, 2267, -2944, 0}, {1816, 1829, 3183, 0},
            {1769, -2000, 3107, 0}, {3541, 2058, 39, 0}, {3432, -2235, 45, 0},
            {1662, -2447, -2833, 0}, {-3541, 2058, 39, 0}, {-1662, -2447, -2833, 0},
            {-4094, -111, 50, 0}, {-2070, -110, -3533, 0}, {2028, -102, 3557, 0},
            {4094, -111, 50, 0}, {-2028, -102, 3557, 0}, {2070, -110, -3533, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 40}, {
            {3908, -1216, -160, 0}, {2873, -490, -2878, 0}, {-3102, -826, -2544, 0},
            {1846, -3539, -917, 0}, {1118, -2454, -3083, 0}, {-1882, 2069, -2992, 0},
            {2149, -2817, 2055, 0}, {-1721, -3539, -1137, 0}, {-1472, -2136, -3170, 0},
            {363, 2520, -3208, 0}, {-1770, -2794, 2416, 0}, {-3181, -82, -2579, 0},
            {-2963, -2091, 1904, 0}, {2981, -646, 2734, 0}, {-2954, -1659, -2302, 0},
            {1779, -1616, 3317, 0}, {-3367, 1527, 1764, 0}, {-2255, -719, -3343, 0},
            {1243, -3799, 894, 0}, {-3744, -1573, 530, 0}, {-1170, -1164, -3749, 0},
            {1156, 1040, 3789, 0}, {2243, -1877, -2868, 0}, {1093, -3942, 210, 0},
            {-3192, -2409, -885, 0}, {-4062, 476, -222, 0}, {-3001, 180, -2782, 0},
            {1087, 3930, -390, 0}, {-2965, 168, 2821, 0}, {171, 3032, 2749, 0},
            {-1356, 3738, 984, 0}, {-1582, 1868, 3284, 0}, {1031, 2415, 3143, 0},
            {3232, -2200, -1223, 0}, {-1948, 2093, 2933, 0}, {-4043, 364, -549, 0},
            {4086, 285, 43, 0}, {-1927, 899, -3501, 0}, {2629, 1214, 2897, 0},
            {2227, 887, -3321, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3595, 58), BAG2_COPY_IN(3596, 59), BAG2_COPY_IN(3597, 60),
            BAG2_COPY_IN(3598, 61), BAG2_COPY_IN(3600, 62), BAG2_COPY_IN(3599, 63),
        },
        .prims05 = {
            {{8, 15, 17, 9}, {795, 803, 801, 794}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 11, 13, 12}, {798, 799, 797, 786}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{6, 3, 16, 14}, {800, 802, 789, 792}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{2, 5, 14, 16}, {802, 800, 791, 788}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{0, 12, 16, 3}, {789, 802, 798, 786}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{11, 9, 17, 13}, {799, 803, 795, 797}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{10, 2, 16, 12}, {798, 802, 788, 796}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{10, 12, 13, 4}, {790, 799, 798, 796}, {{228, 160}, {227, 168}, {254, 168}, {253, 160}}, 0x00, 5, {0, 0}},
            {{1, 4, 13, 17}, {803, 799, 790, 787}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{7, 1, 17, 15}, {801, 803, 787, 793}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{5, 7, 15, 14}, {800, 801, 793, 791}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{6, 14, 15, 8}, {794, 801, 800, 792}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 59, 63, 55}, {633, 636, 841}, {0, 0}},
            {{0, 54, 58, 59}, {840, 632, 633}, {0, 0}},
            {{0, 59, 57, 54}, {633, 843, 840}, {0, 0}},
            {{0, 55, 57, 59}, {841, 843, 633}, {0, 0}},
            {{0, 53, 55, 63}, {839, 841, 636}, {0, 0}},
            {{0, 53, 61, 60}, {839, 635, 634}, {0, 0}},
            {{0, 63, 61, 53}, {636, 635, 839}, {0, 0}},
            {{0, 60, 52, 53}, {634, 838, 839}, {0, 0}},
            {{0, 62, 58, 54}, {637, 632, 840}, {0, 0}},
            {{0, 54, 56, 62}, {840, 842, 637}, {0, 0}},
            {{0, 39, 33, 34}, {825, 819, 820}, {0, 0}},
            {{0, 45, 27, 50}, {831, 813, 836}, {0, 0}},
            {{0, 32, 34, 35}, {818, 820, 821}, {0, 0}},
            {{0, 54, 18, 31}, {840, 804, 817}, {0, 0}},
            {{0, 53, 42, 29}, {839, 828, 815}, {0, 0}},
            {{0, 41, 30, 42}, {827, 816, 828}, {0, 0}},
            {{0, 29, 55, 53}, {815, 841, 839}, {0, 0}},
            {{0, 39, 52, 56}, {825, 838, 842}, {0, 0}},
            {{0, 20, 42, 30}, {806, 828, 816}, {0, 0}},
            {{0, 32, 35, 41}, {818, 821, 827}, {0, 0}},
            {{0, 39, 56, 31}, {825, 842, 817}, {0, 0}},
            {{0, 34, 52, 39}, {820, 838, 825}, {0, 0}},
            {{0, 47, 48, 45}, {833, 834, 831}, {0, 0}},
            {{0, 50, 47, 45}, {836, 833, 831}, {0, 0}},
            {{0, 31, 30, 41}, {817, 816, 827}, {0, 0}},
            {{0, 31, 56, 54}, {817, 842, 840}, {0, 0}},
            {{0, 34, 32, 53}, {820, 818, 839}, {0, 0}},
            {{0, 24, 31, 18}, {810, 817, 804}, {0, 0}},
            {{0, 42, 20, 29}, {828, 806, 815}, {0, 0}},
            {{0, 53, 52, 34}, {839, 838, 820}, {0, 0}},
            {{0, 41, 33, 39}, {827, 819, 825}, {0, 0}},
            {{0, 41, 39, 31}, {827, 825, 817}, {0, 0}},
            {{0, 33, 41, 51}, {819, 827, 837}, {0, 0}},
            {{0, 41, 42, 32}, {827, 828, 818}, {0, 0}},
            {{0, 18, 21, 24}, {804, 807, 810}, {0, 0}},
            {{0, 57, 55, 29}, {843, 841, 815}, {0, 0}},
            {{0, 35, 51, 41}, {821, 837, 827}, {0, 0}},
            {{0, 42, 53, 32}, {828, 839, 818}, {0, 0}},
        },
        .prims07 = {
            {{60, 62, 56, 52}, {838, 842, 637, 634}},
            {{27, 26, 22, 23}, {809, 808, 812, 813}},
            {{26, 25, 21, 22}, {808, 807, 811, 812}},
            {{28, 24, 21, 25}, {811, 807, 810, 814}},
            {{50, 49, 24, 28}, {814, 810, 835, 836}},
            {{44, 45, 48, 43}, {829, 834, 831, 830}},
            {{27, 23, 49, 50}, {836, 835, 809, 813}},
            {{46, 43, 48, 47}, {833, 834, 829, 832}},
            {{49, 30, 31, 24}, {810, 817, 816, 835}},
            {{35, 34, 37, 38}, {824, 823, 820, 821}},
            {{46, 28, 25, 43}, {829, 811, 814, 832}},
            {{47, 50, 28, 46}, {832, 814, 836, 833}},
            {{45, 44, 26, 27}, {813, 812, 830, 831}},
            {{26, 44, 43, 25}, {811, 829, 830, 812}},
            {{19, 22, 21, 18}, {804, 807, 808, 805}},
            {{23, 22, 19, 20}, {806, 805, 808, 809}},
            {{23, 20, 30, 49}, {835, 816, 806, 809}},
            {{40, 51, 35, 38}, {824, 821, 837, 826}},
            {{51, 40, 36, 33}, {819, 822, 826, 837}},
            {{36, 37, 34, 33}, {819, 820, 823, 822}},
            {{37, 36, 40, 38}, {824, 826, 822, 823}},
            {{20, 19, 57, 29}, {815, 843, 805, 806}},
            {{57, 19, 18, 54}, {840, 804, 805, 843}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4894, 22346, -289}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 58, .normal_base = 844, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[5] = 12, [6] = 38, [7] = 23},
            .bbox = {
                {-2084, -5026, -2337, 0}, {1530, -53, 1610, 0}, {-2928, -5026, 334, 0},
                {-1273, -5026, -2587, 0}, {315, -5026, 2171, 0}, {-2928, -53, 334, 0},
            },
        },
        .vertices = {
            {-1462, -595, -2, 0}, {688, -185, 1239, 0}, {-745, -185, -1243, 0},
            {-745, -595, -1243, 0}, {-745, -185, 1239, 0}, {688, -185, -1243, 0},
            {688, -595, -1243, 0}, {1405, -185, -2, 0}, {1405, -595, -2, 0}, {688, -595, 1239, 0},
            {-1462, -185, -2, 0}, {-745, -595, 1239, 0}, {-1588, -402, 19, 0},
            {-808, -402, 1369, 0}, {751, -402, -1331, 0}, {1531, -402, 19, 0},
            {-808, -402, -1331, 0}, {751, -402, 1369, 0}, {1009, -3549, 108, 0},
            {734, -3398, 1433, 0}, {170, -3215, 1611, 0}, {132, -4752, 108, 0},
            {79, -4268, 1469, 0}, {-158, -3786, 1611, 0}, {-8, -5027, -1245, 0},
            {-1411, -4779, 89, 0}, {-954, -4326, 1311, 0}, {-692, -3869, 1471, 0},
            {-1202, -5007, -1129, 0}, {-395, -2345, 1591, 0}, {170, -3393, -1436, 0},
            {803, -3398, -1289, 0}, {-1247, -2503, -738, 0}, {-1073, -3386, -2337, 0},
            {-1561, -2642, -2080, 0}, {-1616, -3202, -1542, 0}, {-1492, -4418, -1912, 0},
            {-1713, -4329, -1807, 0}, {-1672, -3899, -1391, 0}, {-281, -2163, -2025, 0},
            {-1204, -3977, -1509, 0}, {-429, -3021, -1859, 0}, {-152, -2759, -70, 0},
            {-2085, -3966, -84, 0}, {-1401, -3753, 1200, 0}, {-1036, -3418, 1344, 0},
            {-1726, -4369, -1001, 0}, {-1361, -4148, -1097, 0}, {-1683, -3642, -54, 0},
            {-293, -4421, -1351, 0}, {-1014, -4490, -1235, 0}, {-942, -3358, -1772, 0},
            {-369, -708, -773, 0}, {-603, -708, 162, 0}, {697, -708, 162, 0}, {-369, -708, 940, 0},
            {464, -708, -773, 0}, {464, -708, 940, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, -45, 0}, {1723, 2267, 2944, 0}, {-1816, 1829, -3183, 0},
            {-1769, -2000, -3107, 0}, {-1723, 2267, 2944, 0}, {1816, 1829, -3183, 0},
            {1769, -2000, -3107, 0}, {3541, 2058, -39, 0}, {3432, -2235, -45, 0},
            {1662, -2447, 2833, 0}, {-3541, 2058, -39, 0}, {-1662, -2447, 2833, 0},
            {-4094, -111, -50, 0}, {-2070, -110, 3533, 0}, {2028, -102, -3557, 0},
            {4094, -111, -50, 0}, {-2028, -102, -3557, 0}, {2070, -110, 3533, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 40}, {
            {3908, -1216, 160, 0}, {2873, -490, 2878, 0}, {-3102, -826, 2544, 0},
            {1846, -3539, 917, 0}, {1118, -2454, 3083, 0}, {-1882, 2069, 2992, 0},
            {2149, -2817, -2055, 0}, {-1721, -3539, 1137, 0}, {-1472, -2136, 3170, 0},
            {363, 2520, 3208, 0}, {-1770, -2794, -2416, 0}, {-3181, -82, 2579, 0},
            {-2963, -2091, -1904, 0}, {2981, -646, -2734, 0}, {-2954, -1659, 2302, 0},
            {1779, -1616, -3317, 0}, {-3367, 1527, -1764, 0}, {-2255, -719, 3343, 0},
            {1243, -3799, -894, 0}, {-3744, -1573, -530, 0}, {-1170, -1164, 3749, 0},
            {1156, 1040, -3789, 0}, {2243, -1877, 2868, 0}, {1093, -3942, -210, 0},
            {-3192, -2409, 885, 0}, {-4062, 476, 222, 0}, {-3001, 180, 2782, 0},
            {1087, 3930, 390, 0}, {-2965, 168, -2821, 0}, {171, 3032, -2749, 0},
            {-1356, 3738, -984, 0}, {-1582, 1868, -3284, 0}, {1031, 2415, -3143, 0},
            {3232, -2200, 1223, 0}, {-1948, 2093, -2933, 0}, {-4043, 364, 549, 0},
            {4086, 285, -43, 0}, {-1927, 899, 3501, 0}, {2629, 1214, -2897, 0},
            {2227, 887, 3321, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4363, 58), BAG2_COPY_IN(4364, 59), BAG2_COPY_IN(4365, 60),
            BAG2_COPY_IN(4366, 61), BAG2_COPY_IN(4368, 62), BAG2_COPY_IN(4367, 63),
        },
        .prims05 = {
            {{8, 9, 17, 15}, {859, 861, 853, 852}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 12, 13, 11}, {855, 857, 856, 844}, {{228, 175}, {227, 168}, {254, 168}, {253, 175}}, 0x00, 5, {0, 0}},
            {{3, 6, 14, 16}, {860, 858, 850, 847}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{5, 2, 16, 14}, {858, 860, 846, 849}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{0, 3, 16, 12}, {856, 860, 847, 844}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{9, 11, 13, 17}, {861, 857, 855, 853}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{10, 12, 16, 2}, {846, 860, 856, 854}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{10, 4, 13, 12}, {856, 857, 848, 854}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{4, 1, 17, 13}, {857, 861, 845, 848}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{7, 15, 17, 1}, {845, 861, 859, 851}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{5, 14, 15, 7}, {851, 859, 858, 849}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{6, 8, 15, 14}, {858, 859, 852, 850}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 55, 63, 59}, {899, 730, 727}, {0, 0}},
            {{0, 59, 58, 54}, {727, 726, 898}, {0, 0}},
            {{0, 54, 57, 59}, {898, 901, 727}, {0, 0}},
            {{0, 59, 57, 55}, {727, 901, 899}, {0, 0}},
            {{0, 63, 55, 53}, {730, 899, 897}, {0, 0}},
            {{0, 60, 61, 53}, {728, 729, 897}, {0, 0}},
            {{0, 53, 61, 63}, {897, 729, 730}, {0, 0}},
            {{0, 53, 52, 60}, {897, 896, 728}, {0, 0}},
            {{0, 54, 58, 62}, {898, 726, 731}, {0, 0}},
            {{0, 62, 56, 54}, {731, 900, 898}, {0, 0}},
            {{0, 34, 33, 39}, {878, 877, 883}, {0, 0}},
            {{0, 50, 27, 45}, {894, 871, 889}, {0, 0}},
            {{0, 35, 34, 32}, {879, 878, 876}, {0, 0}},
            {{0, 31, 18, 54}, {875, 862, 898}, {0, 0}},
            {{0, 29, 42, 53}, {873, 886, 897}, {0, 0}},
            {{0, 42, 30, 41}, {886, 874, 885}, {0, 0}},
            {{0, 53, 55, 29}, {897, 899, 873}, {0, 0}},
            {{0, 56, 52, 39}, {900, 896, 883}, {0, 0}},
            {{0, 30, 42, 20}, {874, 886, 864}, {0, 0}},
            {{0, 41, 35, 32}, {885, 879, 876}, {0, 0}},
            {{0, 31, 56, 39}, {875, 900, 883}, {0, 0}},
            {{0, 39, 52, 34}, {883, 896, 878}, {0, 0}},
            {{0, 45, 48, 47}, {889, 892, 891}, {0, 0}},
            {{0, 45, 47, 50}, {889, 891, 894}, {0, 0}},
            {{0, 41, 30, 31}, {885, 874, 875}, {0, 0}},
            {{0, 54, 56, 31}, {898, 900, 875}, {0, 0}},
            {{0, 53, 32, 34}, {897, 876, 878}, {0, 0}},
            {{0, 18, 31, 24}, {862, 875, 868}, {0, 0}},
            {{0, 29, 20, 42}, {873, 864, 886}, {0, 0}},
            {{0, 34, 52, 53}, {878, 896, 897}, {0, 0}},
            {{0, 39, 33, 41}, {883, 877, 885}, {0, 0}},
            {{0, 31, 39, 41}, {875, 883, 885}, {0, 0}},
            {{0, 51, 41, 33}, {895, 885, 877}, {0, 0}},
            {{0, 32, 42, 41}, {876, 886, 885}, {0, 0}},
            {{0, 24, 21, 18}, {868, 865, 862}, {0, 0}},
            {{0, 29, 55, 57}, {873, 899, 901}, {0, 0}},
            {{0, 41, 38, 35}, {885, 882, 879}, {0, 0}},
            {{0, 32, 53, 42}, {876, 897, 886}, {0, 0}},
        },
        .prims07 = {
            {{60, 52, 56, 62}, {731, 900, 896, 728}},
            {{27, 23, 22, 26}, {870, 866, 867, 871}},
            {{26, 22, 21, 25}, {869, 865, 866, 870}},
            {{28, 25, 21, 24}, {868, 865, 869, 872}},
            {{50, 28, 24, 49}, {893, 868, 872, 894}},
            {{44, 43, 48, 45}, {889, 892, 887, 888}},
            {{27, 50, 49, 23}, {867, 893, 894, 871}},
            {{46, 47, 48, 43}, {887, 892, 891, 890}},
            {{49, 24, 31, 30}, {874, 875, 868, 893}},
            {{35, 38, 37, 34}, {878, 881, 882, 879}},
            {{46, 43, 25, 28}, {872, 869, 887, 890}},
            {{47, 46, 28, 50}, {894, 872, 890, 891}},
            {{45, 27, 26, 44}, {888, 870, 871, 889}},
            {{26, 25, 43, 44}, {888, 887, 869, 870}},
            {{19, 18, 21, 22}, {866, 865, 862, 863}},
            {{23, 20, 19, 22}, {866, 863, 864, 867}},
            {{23, 49, 30, 20}, {864, 874, 893, 867}},
            {{51, 40, 38, 41}, {885, 882, 884, 895}},
            {{51, 33, 36, 40}, {884, 880, 877, 895}},
            {{36, 33, 34, 37}, {881, 878, 877, 880}},
            {{37, 38, 40, 36}, {880, 884, 882, 881}},
            {{20, 29, 57, 19}, {863, 901, 873, 864}},
            {{57, 54, 18, 19}, {863, 862, 898, 901}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-9788, 0, 0}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 58, .normal_base = 902, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[5] = 12, [6] = 42, [7] = 21},
            .bbox = {
                {-1587, -6422, -1676, 0}, {1530, -53, 2848, 0}, {-1645, -6422, -1627, 0},
                {1489, -6422, -1704, 0}, {-1535, -6422, 2852, 0}, {-1645, -53, -1627, 0},
            },
        },
        .vertices = {
            {-1462, -595, 2, 0}, {688, -185, -1239, 0}, {-745, -185, 1243, 0},
            {-745, -595, 1243, 0}, {-745, -185, -1239, 0}, {688, -185, 1243, 0},
            {688, -595, 1243, 0}, {1405, -185, 2, 0}, {1405, -595, 2, 0}, {688, -595, -1239, 0},
            {-1462, -185, 2, 0}, {-745, -595, -1239, 0}, {-1588, -402, -19, 0},
            {-808, -402, -1369, 0}, {751, -402, 1331, 0}, {1531, -402, -19, 0},
            {-808, -402, 1331, 0}, {751, -402, -1369, 0}, {857, -3201, -1500, 0},
            {353, -3018, -1677, 0}, {288, -4040, -1580, 0}, {-124, -3622, -1597, 0},
            {424, -3219, 607, 0}, {-104, -3956, 592, 0}, {-735, -4104, -1198, 0},
            {-398, -3530, -1537, 0}, {-1252, -3405, 208, 0}, {-775, -3186, 423, 0},
            {-401, -2148, -1657, 0}, {353, -3196, 1250, 0}, {986, -3201, 1102, 0},
            {-904, -2306, 672, 0}, {-1086, -2822, 1612, 0}, {-1150, -1862, 1865, 0},
            {579, -4056, 541, 0}, {703, -6129, 1046, 0}, {1093, -6376, 1156, 0},
            {-332, -2988, 1598, 0}, {361, -2562, 4, 0}, {-944, -3398, -1266, 0},
            {-486, -3209, -1410, 0}, {-1039, -4115, 392, 0}, {-615, -3777, 582, 0},
            {1089, -3276, 464, 0}, {97, -4536, 454, 0}, {-286, -2068, 1851, 0},
            {774, -6151, 571, 0}, {1196, -6423, 518, 0}, {-1536, -3913, 2848, 0},
            {-1358, -3914, 2289, 0}, {-836, -4032, 2279, 0}, {-924, -4059, 2838, 0},
            {-369, -708, 773, 0}, {-603, -708, -162, 0}, {697, -708, -162, 0},
            {-369, -708, -940, 0}, {464, -708, 773, 0}, {464, -708, -940, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, 45, 0}, {1723, 2267, -2944, 0}, {-1816, 1829, 3183, 0},
            {-1769, -2000, 3107, 0}, {-1723, 2267, -2944, 0}, {1816, 1829, 3183, 0},
            {1769, -2000, 3107, 0}, {3541, 2058, 39, 0}, {3432, -2235, 45, 0},
            {1662, -2447, -2833, 0}, {-3541, 2058, 39, 0}, {-1662, -2447, -2833, 0},
            {-4094, -111, 50, 0}, {-2070, -110, -3533, 0}, {2028, -102, 3557, 0},
            {4094, -111, 50, 0}, {-2028, -102, 3557, 0}, {2070, -110, -3533, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 40}, {
            {3289, -49, -2440, 0}, {-3451, 43, -2206, 0}, {1450, -2880, -2526, 0},
            {-1236, 2077, -3307, 0}, {-4008, 105, 838, 0}, {-916, 1798, 3565, 0},
            {-2069, -2755, -2215, 0}, {366, 1585, -3759, 0}, {-3624, 1434, 1258, 0},
            {263, 3290, 2425, 0}, {-3409, -376, -2240, 0}, {-2045, -1870, 3016, 0},
            {3208, 271, 2533, 0}, {-2959, -1924, -2078, 0}, {-2838, -1715, -2405, 0},
            {-3031, 2169, 1699, 0}, {-1134, -3736, -1238, 0}, {-3735, -1536, 684, 0},
            {607, -1569, 3735, 0}, {1240, -3835, -730, 0}, {-3328, -2242, -824, 0},
            {-2947, 720, -2753, 0}, {443, 3523, -2042, 0}, {-2751, -2142, 2150, 0},
            {1280, 1789, 3455, 0}, {3976, -252, -952, 0}, {317, -3739, 1642, 0},
            {1905, 346, 3609, 0}, {-3079, -1806, -2008, 0}, {1073, -2735, -2854, 0},
            {-3368, -1678, 1619, 0}, {-2193, -2645, -2230, 0}, {942, -3624, -1660, 0},
            {2975, -1794, 2170, 0}, {-2213, 2024, 2790, 0}, {-4065, 157, -480, 0},
            {4073, 434, -51, 0}, {-1920, 1012, -3474, 0}, {2219, 1551, 3074, 0},
            {2188, 1101, -3283, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3595, 58), BAG2_COPY_IN(3596, 59), BAG2_COPY_IN(3597, 60),
            BAG2_COPY_IN(3598, 61), BAG2_COPY_IN(3599, 62), BAG2_COPY_IN(3600, 63),
        },
        .prims05 = {
            {{8, 15, 17, 9}, {911, 919, 917, 910}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 11, 13, 12}, {914, 915, 913, 902}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{6, 3, 16, 14}, {916, 918, 905, 908}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{2, 5, 14, 16}, {918, 916, 907, 904}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{0, 12, 16, 3}, {905, 918, 914, 902}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{11, 9, 17, 13}, {915, 919, 911, 913}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{10, 2, 16, 12}, {914, 918, 904, 912}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{10, 12, 13, 4}, {906, 915, 914, 912}, {{228, 160}, {227, 168}, {254, 168}, {253, 160}}, 0x00, 5, {0, 0}},
            {{1, 4, 13, 17}, {919, 915, 906, 903}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{7, 1, 17, 15}, {917, 919, 903, 909}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{5, 7, 15, 14}, {916, 917, 909, 907}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{6, 14, 15, 8}, {910, 917, 916, 908}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 59, 62, 55}, {633, 636, 957}, {0, 0}},
            {{0, 54, 58, 59}, {956, 632, 633}, {0, 0}},
            {{0, 59, 57, 54}, {633, 959, 956}, {0, 0}},
            {{0, 55, 57, 59}, {957, 959, 633}, {0, 0}},
            {{0, 53, 55, 62}, {955, 957, 636}, {0, 0}},
            {{0, 53, 61, 60}, {955, 635, 634}, {0, 0}},
            {{0, 62, 61, 53}, {636, 635, 955}, {0, 0}},
            {{0, 60, 52, 53}, {634, 954, 955}, {0, 0}},
            {{0, 63, 58, 54}, {637, 632, 956}, {0, 0}},
            {{0, 54, 56, 63}, {956, 958, 637}, {0, 0}},
            {{0, 35, 46, 34}, {937, 948, 936}, {0, 0}},
            {{0, 36, 35, 29}, {938, 937, 931}, {0, 0}},
            {{0, 44, 20, 24}, {946, 922, 926}, {0, 0}},
            {{0, 54, 43, 30}, {956, 945, 932}, {0, 0}},
            {{0, 53, 38, 28}, {955, 940, 930}, {0, 0}},
            {{0, 22, 38, 29}, {924, 940, 931}, {0, 0}},
            {{0, 29, 30, 36}, {931, 932, 938}, {0, 0}},
            {{0, 37, 29, 38}, {939, 931, 940}, {0, 0}},
            {{0, 33, 32, 31}, {935, 934, 933}, {0, 0}},
            {{0, 28, 55, 53}, {930, 957, 955}, {0, 0}},
            {{0, 33, 52, 56}, {935, 954, 958}, {0, 0}},
            {{0, 19, 38, 22}, {921, 940, 924}, {0, 0}},
            {{0, 45, 56, 30}, {947, 958, 932}, {0, 0}},
            {{0, 29, 37, 45}, {931, 939, 947}, {0, 0}},
            {{0, 39, 24, 25}, {941, 926, 927}, {0, 0}},
            {{0, 54, 57, 18}, {956, 959, 920}, {0, 0}},
            {{0, 30, 29, 45}, {932, 931, 947}, {0, 0}},
            {{0, 30, 56, 54}, {932, 958, 956}, {0, 0}},
            {{0, 53, 52, 33}, {955, 954, 935}, {0, 0}},
            {{0, 20, 44, 34}, {922, 946, 936}, {0, 0}},
            {{0, 37, 50, 51}, {939, 952, 953}, {0, 0}},
            {{0, 51, 45, 37}, {953, 947, 939}, {0, 0}},
            {{0, 57, 55, 28}, {959, 957, 930}, {0, 0}},
            {{0, 37, 38, 31}, {939, 940, 933}, {0, 0}},
            {{0, 31, 32, 37}, {933, 934, 939}, {0, 0}},
            {{0, 33, 31, 53}, {935, 933, 955}, {0, 0}},
            {{0, 38, 53, 31}, {940, 955, 933}, {0, 0}},
            {{0, 18, 43, 54}, {920, 945, 956}, {0, 0}},
            {{0, 24, 41, 44}, {926, 943, 946}, {0, 0}},
            {{0, 25, 40, 39}, {927, 942, 941}, {0, 0}},
            {{0, 38, 19, 28}, {940, 921, 930}, {0, 0}},
            {{0, 56, 45, 33}, {958, 947, 935}, {0, 0}},
        },
        .prims07 = {
            {{60, 63, 56, 52}, {954, 958, 637, 634}},
            {{47, 36, 30, 43}, {945, 932, 938, 949}},
            {{42, 23, 44, 41}, {943, 946, 925, 944}},
            {{35, 36, 47, 46}, {948, 949, 938, 937}},
            {{46, 47, 43, 34}, {936, 945, 949, 948}},
            {{44, 23, 22, 34}, {936, 924, 925, 946}},
            {{39, 40, 27, 26}, {928, 929, 942, 941}},
            {{25, 21, 23, 42}, {944, 925, 923, 927}},
            {{21, 19, 22, 23}, {925, 924, 921, 923}},
            {{21, 25, 24, 20}, {922, 926, 927, 923}},
            {{42, 41, 26, 27}, {929, 928, 943, 944}},
            {{22, 29, 35, 34}, {936, 937, 931, 924}},
            {{43, 18, 20, 34}, {936, 922, 920, 945}},
            {{39, 26, 41, 24}, {926, 943, 928, 941}},
            {{40, 25, 42, 27}, {929, 944, 927, 942}},
            {{49, 48, 51, 50}, {952, 953, 950, 951}},
            {{19, 21, 20, 18}, {920, 922, 923, 921}},
            {{49, 50, 37, 32}, {934, 939, 952, 951}},
            {{48, 33, 45, 51}, {953, 947, 935, 950}},
            {{49, 32, 33, 48}, {950, 935, 934, 951}},
            {{19, 18, 57, 28}, {930, 959, 920, 921}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-9788, 0, 0}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 58, .normal_base = 960, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[5] = 12, [6] = 42, [7] = 21},
            .bbox = {
                {-1587, -6422, -2848, 0}, {1530, -53, 1676, 0}, {-1645, -6422, 1627, 0},
                {-1535, -6422, -2852, 0}, {1489, -6422, 1704, 0}, {-1645, -53, 1627, 0},
            },
        },
        .vertices = {
            {-1462, -595, -2, 0}, {688, -185, 1239, 0}, {-745, -185, -1243, 0},
            {-745, -595, -1243, 0}, {-745, -185, 1239, 0}, {688, -185, -1243, 0},
            {688, -595, -1243, 0}, {1405, -185, -2, 0}, {1405, -595, -2, 0}, {688, -595, 1239, 0},
            {-1462, -185, -2, 0}, {-745, -595, 1239, 0}, {-1588, -402, 19, 0},
            {-808, -402, 1369, 0}, {751, -402, -1331, 0}, {1531, -402, 19, 0},
            {-808, -402, -1331, 0}, {751, -402, 1369, 0}, {857, -3201, 1500, 0},
            {353, -3018, 1677, 0}, {288, -4040, 1580, 0}, {-124, -3622, 1597, 0},
            {424, -3219, -607, 0}, {-104, -3956, -592, 0}, {-735, -4104, 1198, 0},
            {-398, -3530, 1537, 0}, {-1252, -3405, -208, 0}, {-775, -3186, -423, 0},
            {-401, -2148, 1657, 0}, {353, -3196, -1250, 0}, {986, -3201, -1102, 0},
            {-904, -2306, -672, 0}, {-1086, -2822, -1612, 0}, {-1150, -1862, -1865, 0},
            {579, -4056, -541, 0}, {703, -6129, -1046, 0}, {1093, -6376, -1156, 0},
            {-332, -2988, -1598, 0}, {361, -2562, -4, 0}, {-944, -3398, 1266, 0},
            {-486, -3209, 1410, 0}, {-1039, -4115, -392, 0}, {-615, -3777, -582, 0},
            {1089, -3276, -464, 0}, {97, -4536, -454, 0}, {-286, -2068, -1851, 0},
            {774, -6151, -571, 0}, {1196, -6423, -518, 0}, {-1536, -3913, -2848, 0},
            {-1358, -3914, -2289, 0}, {-836, -4032, -2279, 0}, {-924, -4059, -2838, 0},
            {-369, -708, -773, 0}, {-603, -708, 162, 0}, {697, -708, 162, 0}, {-369, -708, 940, 0},
            {464, -708, -773, 0}, {464, -708, 940, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, -45, 0}, {1723, 2267, 2944, 0}, {-1816, 1829, -3183, 0},
            {-1769, -2000, -3107, 0}, {-1723, 2267, 2944, 0}, {1816, 1829, -3183, 0},
            {1769, -2000, -3107, 0}, {3541, 2058, -39, 0}, {3432, -2235, -45, 0},
            {1662, -2447, 2833, 0}, {-3541, 2058, -39, 0}, {-1662, -2447, 2833, 0},
            {-4094, -111, -50, 0}, {-2070, -110, 3533, 0}, {2028, -102, -3557, 0},
            {4094, -111, -50, 0}, {-2028, -102, -3557, 0}, {2070, -110, 3533, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 40}, {
            {3289, -49, 2440, 0}, {-3451, 43, 2206, 0}, {1450, -2880, 2526, 0},
            {-1236, 2077, 3307, 0}, {-4008, 105, -838, 0}, {-916, 1798, -3565, 0},
            {-2069, -2755, 2215, 0}, {366, 1585, 3759, 0}, {-3624, 1434, -1258, 0},
            {263, 3290, -2425, 0}, {-3409, -376, 2240, 0}, {-2045, -1870, -3016, 0},
            {3208, 271, -2533, 0}, {-2959, -1924, 2078, 0}, {-2838, -1715, 2405, 0},
            {-3031, 2169, -1699, 0}, {-1134, -3736, 1238, 0}, {-3735, -1536, -684, 0},
            {607, -1569, -3735, 0}, {1240, -3835, 730, 0}, {-3328, -2242, 824, 0},
            {-2947, 720, 2753, 0}, {443, 3523, 2042, 0}, {-2751, -2142, -2150, 0},
            {1280, 1789, -3455, 0}, {3976, -252, 952, 0}, {317, -3739, -1642, 0},
            {1905, 346, -3609, 0}, {-3079, -1806, 2008, 0}, {1073, -2735, 2854, 0},
            {-3368, -1678, -1619, 0}, {-2193, -2645, 2230, 0}, {942, -3624, 1660, 0},
            {2975, -1794, -2170, 0}, {-2213, 2024, -2790, 0}, {-4065, 157, 480, 0},
            {4073, 434, 51, 0}, {-1920, 1012, 3474, 0}, {2219, 1551, -3074, 0},
            {2188, 1101, 3283, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4363, 58), BAG2_COPY_IN(4364, 59), BAG2_COPY_IN(4365, 60),
            BAG2_COPY_IN(4366, 61), BAG2_COPY_IN(4367, 62), BAG2_COPY_IN(4368, 63),
        },
        .prims05 = {
            {{8, 9, 17, 15}, {975, 977, 969, 968}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 12, 13, 11}, {971, 973, 972, 960}, {{228, 175}, {227, 168}, {254, 168}, {253, 175}}, 0x00, 5, {0, 0}},
            {{3, 6, 14, 16}, {976, 974, 966, 963}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{5, 2, 16, 14}, {974, 976, 962, 965}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{0, 3, 16, 12}, {972, 976, 963, 960}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{9, 11, 13, 17}, {977, 973, 971, 969}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{10, 12, 16, 2}, {962, 976, 972, 970}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{10, 4, 13, 12}, {972, 973, 964, 970}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{4, 1, 17, 13}, {973, 977, 961, 964}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{7, 15, 17, 1}, {961, 977, 975, 967}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{5, 14, 15, 7}, {967, 975, 974, 965}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{6, 8, 15, 14}, {974, 975, 968, 966}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 55, 62, 59}, {1015, 730, 727}, {0, 0}},
            {{0, 59, 58, 54}, {727, 726, 1014}, {0, 0}},
            {{0, 54, 57, 59}, {1014, 1017, 727}, {0, 0}},
            {{0, 59, 57, 55}, {727, 1017, 1015}, {0, 0}},
            {{0, 62, 55, 53}, {730, 1015, 1013}, {0, 0}},
            {{0, 60, 61, 53}, {728, 729, 1013}, {0, 0}},
            {{0, 53, 61, 62}, {1013, 729, 730}, {0, 0}},
            {{0, 53, 52, 60}, {1013, 1012, 728}, {0, 0}},
            {{0, 54, 58, 63}, {1014, 726, 731}, {0, 0}},
            {{0, 63, 56, 54}, {731, 1016, 1014}, {0, 0}},
            {{0, 34, 46, 35}, {994, 1006, 995}, {0, 0}},
            {{0, 29, 35, 36}, {989, 995, 996}, {0, 0}},
            {{0, 24, 20, 44}, {984, 980, 1004}, {0, 0}},
            {{0, 30, 43, 54}, {990, 1003, 1014}, {0, 0}},
            {{0, 28, 38, 53}, {988, 998, 1013}, {0, 0}},
            {{0, 29, 38, 22}, {989, 998, 982}, {0, 0}},
            {{0, 36, 30, 29}, {996, 990, 989}, {0, 0}},
            {{0, 38, 29, 37}, {998, 989, 997}, {0, 0}},
            {{0, 31, 32, 33}, {991, 992, 993}, {0, 0}},
            {{0, 53, 55, 28}, {1013, 1015, 988}, {0, 0}},
            {{0, 56, 52, 33}, {1016, 1012, 993}, {0, 0}},
            {{0, 22, 38, 19}, {982, 998, 979}, {0, 0}},
            {{0, 30, 56, 45}, {990, 1016, 1005}, {0, 0}},
            {{0, 45, 37, 29}, {1005, 997, 989}, {0, 0}},
            {{0, 25, 24, 39}, {985, 984, 999}, {0, 0}},
            {{0, 18, 57, 54}, {978, 1017, 1014}, {0, 0}},
            {{0, 45, 29, 30}, {1005, 989, 990}, {0, 0}},
            {{0, 54, 56, 30}, {1014, 1016, 990}, {0, 0}},
            {{0, 33, 52, 53}, {993, 1012, 1013}, {0, 0}},
            {{0, 34, 44, 20}, {994, 1004, 980}, {0, 0}},
            {{0, 51, 50, 37}, {1011, 1010, 997}, {0, 0}},
            {{0, 37, 45, 51}, {997, 1005, 1011}, {0, 0}},
            {{0, 28, 55, 57}, {988, 1015, 1017}, {0, 0}},
            {{0, 31, 38, 37}, {991, 998, 997}, {0, 0}},
            {{0, 37, 32, 31}, {997, 992, 991}, {0, 0}},
            {{0, 53, 31, 33}, {1013, 991, 993}, {0, 0}},
            {{0, 31, 53, 38}, {991, 1013, 998}, {0, 0}},
            {{0, 54, 43, 18}, {1014, 1003, 978}, {0, 0}},
            {{0, 44, 41, 24}, {1004, 1001, 984}, {0, 0}},
            {{0, 39, 40, 25}, {999, 1000, 985}, {0, 0}},
            {{0, 28, 19, 38}, {988, 979, 998}, {0, 0}},
            {{0, 33, 45, 56}, {993, 1005, 1016}, {0, 0}},
        },
        .prims07 = {
            {{60, 52, 56, 63}, {731, 1016, 1012, 728}},
            {{47, 43, 30, 36}, {996, 990, 1003, 1007}},
            {{42, 41, 44, 23}, {983, 1004, 1001, 1002}},
            {{35, 46, 47, 36}, {996, 1007, 1006, 995}},
            {{46, 34, 43, 47}, {1007, 1003, 994, 1006}},
            {{44, 34, 22, 23}, {983, 982, 994, 1004}},
            {{39, 26, 27, 40}, {1000, 987, 986, 999}},
            {{25, 42, 23, 21}, {981, 983, 1002, 985}},
            {{21, 23, 22, 19}, {979, 982, 983, 981}},
            {{21, 20, 24, 25}, {985, 984, 980, 981}},
            {{42, 27, 26, 41}, {1001, 986, 987, 1002}},
            {{22, 34, 35, 29}, {989, 995, 994, 982}},
            {{43, 34, 20, 18}, {978, 980, 994, 1003}},
            {{39, 24, 41, 26}, {986, 1001, 984, 999}},
            {{40, 27, 42, 25}, {985, 1002, 987, 1000}},
            {{49, 50, 51, 48}, {1008, 1011, 1010, 1009}},
            {{19, 18, 20, 21}, {981, 980, 978, 979}},
            {{49, 32, 37, 50}, {1010, 997, 992, 1009}},
            {{48, 51, 45, 33}, {993, 1005, 1011, 1008}},
            {{49, 48, 33, 32}, {992, 993, 1008, 1009}},
            {{19, 28, 57, 18}, {978, 1017, 988, 979}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-9788, 0, 0}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 95, .normal_base = 1018, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 1, [5] = 19, [6] = 61, [7] = 37, [10] = 1, [11] = 7},
            .bbox = {
                {-3195, -4752, -3160, 0}, {2610, -53, 8528, 0}, {-3606, -4752, 7955, 0},
                {-1624, -4752, -3472, 0}, {2039, -4752, 8934, 0}, {-3606, -53, 7955, 0},
            },
        },
        .vertices = {
            {-1462, -595, 2, 0}, {688, -185, -1239, 0}, {-745, -185, 1243, 0},
            {-745, -595, 1243, 0}, {-745, -185, -1239, 0}, {688, -185, 1243, 0},
            {688, -595, 1243, 0}, {1405, -185, 2, 0}, {1405, -595, 2, 0}, {688, -595, -1239, 0},
            {-1462, -185, 2, 0}, {-745, -595, -1239, 0}, {-1588, -402, -19, 0},
            {-808, -402, -1369, 0}, {751, -402, 1331, 0}, {1531, -402, -19, 0},
            {-808, -402, 1331, 0}, {751, -402, -1369, 0}, {-3196, -4085, 5584, 0},
            {-3196, -3640, 5639, 0}, {-2410, -3887, 7652, 0}, {2611, -4085, 5584, 0},
            {1740, -3838, 3571, 0}, {1740, -3394, 3625, 0}, {99, -3747, 2822, 0},
            {-2317, -3394, 3625, 0}, {171, -2586, -3066, 0}, {171, -3015, -3160, 0},
            {-710, -3015, -3160, 0}, {-710, -2586, -3066, 0}, {1009, -3549, -108, 0},
            {866, -3398, -1433, 0}, {132, -4752, -108, 0}, {80, -4268, -1469, 0},
            {-8, -4518, 1245, 0}, {-1769, -4177, -418, 0}, {-1462, -4039, -1311, 0},
            {-1694, -4046, 800, 0}, {803, -3398, 1289, 0}, {-1118, -2996, 1838, 0},
            {-1057, -3693, 1659, 0}, {-1842, -2938, -245, 0}, {-1608, -2859, -1188, 0},
            {-1860, -3076, 720, 0}, {-1176, -2830, 174, 0}, {-692, -3548, 1283, 0},
            {-692, -3089, 1278, 0}, {107, -3602, 1699, 0}, {-710, -2753, -1751, 0},
            {171, -2753, -1944, 0}, {171, -3190, -2039, 0}, {-710, -3190, -1846, 0},
            {-281, -2163, 2025, 0}, {-300, -3990, 8529, 0}, {1809, -3887, 7652, 0},
            {2611, -3640, 5639, 0}, {-677, -3302, 2877, 0}, {-2410, -4332, 7598, 0},
            {-300, -4434, 8474, 0}, {1809, -4332, 7598, 0}, {99, -3302, 2877, 0},
            {-2317, -3838, 3571, 0}, {-677, -3747, 2822, 0}, {-1247, -2079, 738, 0},
            {-1154, -2642, 2155, 0}, {-1188, -3851, 2081, 0}, {442, -2676, 1794, 0},
            {171, -2830, 174, 0}, {-692, -3602, 1699, 0}, {-692, -3151, 1794, 0},
            {107, -3151, 1794, 0}, {-692, -3270, 2604, 0}, {-692, -3705, 2560, 0},
            {-3047, -3782, 6793, 0}, {-3047, -4227, 6734, 0}, {-3018, -3519, 4642, 0},
            {-3018, -3963, 4584, 0}, {-1448, -3969, 8314, 0}, {-1448, -4413, 8255, 0},
            {806, -3969, 8314, 0}, {806, -4413, 8255, 0}, {2404, -3782, 6793, 0},
            {2404, -4227, 6734, 0}, {2381, -3519, 4642, 0}, {2381, -3963, 4584, 0},
            {982, -3338, 3167, 0}, {1011, -3781, 3111, 0}, {-1599, -3338, 3167, 0},
            {-1599, -3782, 3108, 0}, {-369, -708, 773, 0}, {-603, -708, -162, 0},
            {697, -708, -162, 0}, {-369, -708, -940, 0}, {464, -708, 773, 0}, {464, -708, -940, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, 45, 0}, {1723, 2267, -2944, 0}, {-1816, 1829, 3183, 0},
            {-1769, -2000, 3107, 0}, {-1723, 2267, -2944, 0}, {1816, 1829, 3183, 0},
            {1769, -2000, 3107, 0}, {3541, 2058, 39, 0}, {3432, -2235, 45, 0},
            {1662, -2447, -2833, 0}, {-3541, 2058, 39, 0}, {-1662, -2447, -2833, 0},
            {-4094, -111, 50, 0}, {-2070, -110, -3533, 0}, {2028, -102, 3557, 0},
            {4094, -111, 50, 0}, {-2028, -102, 3557, 0}, {2070, -110, -3533, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 39}, {
            {3773, -1594, -43, 0}, {3359, -531, -2283, 0}, {863, -3975, -481, 0},
            {1252, -2859, -2653, 0}, {1048, -2893, 2704, 0}, {-3146, -2582, -461, 0},
            {-2144, -2333, -2596, 0}, {-2674, -1711, 2588, 0}, {3412, -688, 2159, 0},
            {-3458, -631, -2102, 0}, {-1526, -1579, -3458, 0}, {-3215, 2538, -29, 0},
            {-3098, 1758, -2023, 0}, {-2758, 1173, 2792, 0}, {-332, 4051, 509, 0},
            {-1629, -1573, 3413, 0}, {-948, 3348, 2161, 0}, {1620, -2613, 2707, 0},
            {-1743, 3659, -594, 0}, {294, 2007, -3558, 0}, {2251, -1948, -2814, 0},
            {-2089, -1945, -2938, 0}, {524, 2129, 3460, 0}, {-3416, -1851, -1298, 0},
            {-3335, 1456, 1880, 0}, {-3207, -2546, -124, 0}, {2952, -1072, 2629, 0},
            {-3178, -841, -2443, 0}, {696, -3563, -1897, 0}, {1128, -1822, -3491, 0},
            {2019, 91, 3563, 0}, {-965, 980, 3858, 0}, {-1233, -3761, 1054, 0},
            {-2049, 1974, 2947, 0}, {-4073, 228, -371, 0}, {4084, 296, 80, 0},
            {-1956, 742, -3521, 0}, {2743, 1288, 2756, 0}, {2620, 998, -2986, 0},
        } },
        .group2 = { {{92, 75, 130, 0}, 35}, {
            {-4095, 12, -97, 0}, {-2854, -370, 2915, 0}, {4095, 12, -98, 0}, {2892, 396, -2874, 0},
            {2828, -1875, -2294, 0}, {-2640, 394, -3107, 0}, {2327, 2765, -1928, 0},
            {2401, -1889, -2729, 0}, {-2450, -1868, -2699, 0}, {-2280, 2791, -1946, 0},
            {-4096, 0, 0, 0}, {-2988, 2754, 519, 0}, {2109, -3290, 1226, 0},
            {-2635, 2929, -1121, 0}, {1881, 3290, -1555, 0}, {2251, -1948, -2814, 0},
            {-2089, -1945, -2938, 0}, {14, -515, 4063, 0}, {2873, -367, 2896, 0},
            {-2997, 2330, -1539, 0}, {2074, 3359, -1090, 0}, {-3006, -1874, -2057, 0},
            {-2654, -3078, -509, 0}, {-2896, 2871, 384, 0}, {983, 3704, 1447, 0},
            {-569, 3785, 1459, 0}, {-2342, -3229, 932, 0}, {-3804, -191, 1508, 0},
            {-3792, 195, -1536, 0}, {-1580, -476, 3749, 0}, {1556, -477, 3759, 0},
            {3791, -195, 1540, 0}, {3785, 197, -1554, 0}, {1727, 513, -3678, 0},
            {-1711, 468, -3692, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 8}, {
            {0, 4066, 498, 0}, {0, 4066, 499, 0}, {0, 4066, 497, 0}, {0, 4077, 391, 0},
            {0, 4067, 488, 0}, {-11, 4064, 514, 0}, {0, 4072, 446, 0}, {0, 4065, 500, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3595, 95), BAG2_COPY_IN(3596, 96), BAG2_COPY_IN(3597, 97),
            BAG2_COPY_IN(3598, 98), BAG2_COPY_IN(3599, 99), BAG2_COPY_IN(3600, 100),
        },
        .prims04 = {
            {{0, 79, 53, 77}, {1116, 1113, 1116}, {0, 0}, {{236, 194}, {224, 191}, {211, 194}}, 0x00, 6},
        },
        .prims05 = {
            {{8, 15, 17, 9}, {1027, 1035, 1033, 1026}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 11, 13, 12}, {1030, 1031, 1029, 1018}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{6, 3, 16, 14}, {1032, 1034, 1021, 1024}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{2, 5, 14, 16}, {1034, 1032, 1023, 1020}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{0, 12, 16, 3}, {1021, 1034, 1030, 1018}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{11, 9, 17, 13}, {1031, 1035, 1027, 1029}, {{254, 168}, {227, 168}, {228, 175}, {253, 175}}, 0x00, 5, {0, 0}},
            {{10, 2, 16, 12}, {1030, 1034, 1020, 1028}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{10, 12, 13, 4}, {1022, 1031, 1030, 1028}, {{228, 160}, {227, 168}, {254, 168}, {253, 160}}, 0x00, 5, {0, 0}},
            {{1, 4, 13, 17}, {1035, 1031, 1022, 1019}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{7, 1, 17, 15}, {1033, 1035, 1019, 1025}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{5, 7, 15, 14}, {1032, 1033, 1025, 1023}, {{227, 168}, {254, 168}, {253, 160}, {228, 160}}, 0x00, 5, {0, 0}},
            {{6, 14, 15, 8}, {1026, 1033, 1032, 1024}, {{253, 175}, {254, 168}, {227, 168}, {228, 175}}, 0x00, 5, {0, 0}},
            {{77, 20, 54, 79}, {1116, 1111, 1111, 1116}, {{236, 194}, {246, 201}, {201, 201}, {211, 194}}, 0x00, 6, {0, 0}},
            {{54, 20, 73, 81}, {1110, 1110, 1111, 1111}, {{253, 211}, {194, 211}, {201, 201}, {246, 201}}, 0x00, 6, {0, 0}},
            {{73, 19, 55, 81}, {1110, 1110, 1110, 1110}, {{253, 211}, {255, 224}, {192, 224}, {194, 211}}, 0x00, 6, {0, 0}},
            {{87, 85, 23, 25}, {1112, 1112, 1117, 1117}, {{202, 246}, {246, 246}, {237, 251}, {210, 251}}, 0x00, 6, {0, 0}},
            {{23, 83, 75, 25}, {1112, 1110, 1110, 1112}, {{202, 246}, {194, 235}, {253, 235}, {246, 246}}, 0x00, 6, {0, 0}},
            {{83, 55, 19, 75}, {1110, 1110, 1110, 1110}, {{194, 235}, {192, 224}, {255, 224}, {253, 235}}, 0x00, 6, {0, 0}},
            {{56, 60, 85, 87}, {1117, 1117, 1115, 1114}, {{210, 251}, {237, 251}, {228, 255}, {220, 255}}, 0x00, 6, {0, 0}},
        },
        .prims06 = {
            {{0, 96, 99, 92}, {633, 636, 1072}, {0, 0}},
            {{0, 91, 95, 96}, {1071, 632, 633}, {0, 0}},
            {{0, 96, 94, 91}, {633, 1074, 1071}, {0, 0}},
            {{0, 92, 94, 96}, {1072, 1074, 633}, {0, 0}},
            {{0, 90, 92, 99}, {1070, 1072, 636}, {0, 0}},
            {{0, 90, 98, 97}, {1070, 635, 634}, {0, 0}},
            {{0, 99, 98, 90}, {636, 635, 1070}, {0, 0}},
            {{0, 97, 89, 90}, {634, 1069, 1070}, {0, 0}},
            {{0, 100, 95, 91}, {637, 632, 1071}, {0, 0}},
            {{0, 91, 93, 100}, {1071, 1073, 637}, {0, 0}},
            {{0, 68, 24, 47}, {1097, 1079, 1087}, {0, 0}},
            {{0, 60, 56, 71}, {1095, 1094, 1100}, {0, 0}},
            {{0, 69, 68, 45}, {1098, 1097, 1085}, {0, 0}},
            {{0, 45, 68, 47}, {1051, 1064, 1053}, {0, 0}},
            {{0, 46, 69, 45}, {1086, 1098, 1085}, {0, 0}},
            {{0, 70, 69, 46}, {1099, 1098, 1086}, {0, 0}},
            {{0, 71, 70, 60}, {1100, 1099, 1095}, {0, 0}},
            {{0, 31, 94, 49}, {1037, 1074, 1055}, {0, 0}},
            {{0, 30, 31, 33}, {1036, 1037, 1039}, {0, 0}},
            {{0, 50, 51, 33}, {1056, 1057, 1039}, {0, 0}},
            {{0, 65, 40, 39}, {1061, 1046, 1045}, {0, 0}},
            {{0, 45, 37, 43}, {1051, 1043, 1049}, {0, 0}},
            {{0, 65, 72, 68}, {1061, 1068, 1064}, {0, 0}},
            {{0, 32, 33, 36}, {1038, 1039, 1042}, {0, 0}},
            {{0, 33, 31, 50}, {1039, 1037, 1056}, {0, 0}},
            {{0, 71, 69, 70}, {1100, 1098, 1099}, {0, 0}},
            {{0, 38, 34, 47}, {1044, 1040, 1053}, {0, 0}},
            {{0, 67, 63, 70}, {1063, 1059, 1066}, {0, 0}},
            {{0, 66, 70, 63}, {1062, 1066, 1059}, {0, 0}},
            {{0, 45, 34, 37}, {1051, 1040, 1043}, {0, 0}},
            {{0, 71, 66, 69}, {1067, 1062, 1065}, {0, 0}},
            {{0, 70, 66, 67}, {1066, 1062, 1063}, {0, 0}},
            {{0, 66, 52, 93}, {1062, 1058, 1073}, {0, 0}},
            {{0, 69, 63, 39}, {1065, 1059, 1045}, {0, 0}},
            {{0, 30, 32, 34}, {1036, 1038, 1040}, {0, 0}},
            {{0, 94, 92, 49}, {1074, 1072, 1055}, {0, 0}},
            {{0, 52, 71, 64}, {1058, 1067, 1060}, {0, 0}},
            {{0, 68, 40, 65}, {1064, 1046, 1061}, {0, 0}},
            {{0, 67, 90, 63}, {1063, 1070, 1059}, {0, 0}},
            {{0, 49, 50, 31}, {1055, 1056, 1037}, {0, 0}},
            {{0, 66, 71, 52}, {1062, 1067, 1058}, {0, 0}},
            {{0, 90, 89, 64}, {1070, 1069, 1060}, {0, 0}},
            {{0, 47, 70, 38}, {1053, 1066, 1044}, {0, 0}},
            {{0, 51, 36, 33}, {1057, 1042, 1039}, {0, 0}},
            {{0, 33, 32, 30}, {1039, 1038, 1036}, {0, 0}},
            {{0, 34, 38, 30}, {1040, 1044, 1036}, {0, 0}},
            {{0, 64, 63, 90}, {1060, 1059, 1070}, {0, 0}},
            {{0, 38, 93, 91}, {1044, 1073, 1071}, {0, 0}},
            {{0, 38, 70, 66}, {1044, 1066, 1062}, {0, 0}},
            {{0, 43, 46, 45}, {1049, 1052, 1051}, {0, 0}},
            {{0, 64, 89, 52}, {1060, 1069, 1058}, {0, 0}},
            {{0, 52, 89, 93}, {1058, 1069, 1073}, {0, 0}},
            {{0, 49, 92, 90}, {1055, 1072, 1070}, {0, 0}},
            {{0, 39, 64, 65}, {1045, 1060, 1061}, {0, 0}},
            {{0, 47, 34, 45}, {1053, 1040, 1051}, {0, 0}},
            {{0, 90, 67, 49}, {1070, 1063, 1055}, {0, 0}},
            {{0, 91, 30, 38}, {1071, 1036, 1044}, {0, 0}},
            {{0, 63, 64, 39}, {1059, 1060, 1045}, {0, 0}},
            {{0, 36, 35, 32}, {1042, 1041, 1038}, {0, 0}},
            {{0, 93, 38, 66}, {1073, 1044, 1062}, {0, 0}},
            {{0, 63, 69, 66}, {1059, 1065, 1062}, {0, 0}},
        },
        .prims07 = {
            {{97, 100, 93, 89}, {1069, 1073, 637, 634}},
            {{21, 82, 81, 55}, {1077, 1106, 1106, 1077}},
            {{22, 84, 83, 23}, {1078, 1107, 1107, 1078}},
            {{19, 18, 76, 75}, {1103, 1103, 1075, 1075}},
            {{20, 57, 74, 73}, {1102, 1102, 1076, 1076}},
            {{59, 80, 79, 54}, {1093, 1105, 1105, 1093}},
            {{27, 26, 29, 28}, {1083, 1084, 1081, 1082}},
            {{53, 58, 78, 77}, {1104, 1104, 1092, 1092}},
            {{62, 56, 87, 88}, {1109, 1109, 1094, 1096}},
            {{25, 61, 88, 87}, {1109, 1109, 1080, 1080}},
            {{86, 22, 23, 85}, {1108, 1078, 1078, 1108}},
            {{26, 27, 50, 49}, {1089, 1090, 1082, 1081}},
            {{27, 28, 51, 50}, {1090, 1091, 1083, 1082}},
            {{29, 48, 51, 28}, {1083, 1091, 1088, 1084}},
            {{26, 49, 48, 29}, {1084, 1088, 1089, 1081}},
            {{72, 71, 56, 62}, {1096, 1094, 1100, 1101}},
            {{72, 62, 24, 68}, {1097, 1079, 1096, 1101}},
            {{60, 70, 47, 24}, {1079, 1087, 1099, 1095}},
            {{46, 44, 67, 70}, {1066, 1063, 1050, 1052}},
            {{48, 49, 67, 44}, {1050, 1063, 1055, 1054}},
            {{85, 60, 24, 86}, {1108, 1079, 1095, 1108}},
            {{55, 83, 84, 21}, {1077, 1107, 1107, 1077}},
            {{54, 81, 82, 59}, {1093, 1106, 1106, 1093}},
            {{53, 79, 80, 58}, {1092, 1105, 1105, 1092}},
            {{57, 20, 77, 78}, {1104, 1104, 1076, 1076}},
            {{18, 19, 73, 74}, {1102, 1102, 1075, 1075}},
            {{61, 25, 75, 76}, {1103, 1103, 1080, 1080}},
            {{71, 69, 68, 72}, {1068, 1064, 1065, 1067}},
            {{68, 69, 39, 40}, {1046, 1045, 1065, 1064}},
            {{72, 65, 64, 71}, {1067, 1060, 1061, 1068}},
            {{94, 31, 30, 91}, {1071, 1036, 1037, 1074}},
            {{36, 42, 41, 35}, {1041, 1047, 1048, 1042}},
            {{51, 48, 42, 36}, {1042, 1048, 1054, 1057}},
            {{43, 37, 35, 41}, {1047, 1041, 1043, 1049}},
            {{44, 46, 43, 41}, {1047, 1049, 1052, 1050}},
            {{42, 48, 44, 41}, {1047, 1050, 1054, 1048}},
            {{37, 34, 32, 35}, {1041, 1038, 1040, 1043}},
        },
        .prims10 = {
            {{0, 78, 58, 80}, {127, 127, 127, 0}, {{62, 106}, {70, 104}, {77, 106}}, 0x00, 7},
        },
        .prims11 = {
            {{86, 88, 61, 22}, {127, 127, 127, 0}, {{83, 136}, {57, 136}, {61, 139}, {78, 139}}, 0x00, 7, {0, 0}},
            {{61, 76, 84, 22}, {127, 127, 127, 0}, {{83, 136}, {87, 129}, {52, 129}, {57, 136}}, 0x00, 7, {0, 0}},
            {{76, 18, 21, 84}, {127, 127, 127, 0}, {{87, 129}, {88, 123}, {51, 123}, {52, 129}}, 0x00, 7, {0, 0}},
            {{82, 21, 18, 74}, {127, 127, 127, 0}, {{52, 115}, {51, 123}, {88, 123}, {87, 115}}, 0x00, 7, {0, 0}},
            {{59, 82, 74, 57}, {127, 127, 127, 0}, {{56, 110}, {52, 115}, {87, 115}, {83, 110}}, 0x00, 7, {0, 0}},
            {{78, 80, 59, 57}, {127, 127, 127, 0}, {{56, 110}, {83, 110}, {77, 106}, {62, 106}}, 0x00, 7, {0, 0}},
            {{62, 88, 86, 24}, {127, 127, 127, 0}, {{72, 141}, {78, 139}, {61, 139}, {67, 141}}, 0x00, 7, {0, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-9788, 0, 0}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child -1, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 61, .normal_base = 1118, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[5] = 12, [6] = 70, [7] = 10},
            .bbox = {
                {-1587, -7448, -2625, 0}, {1530, -53, 2357, 0}, {-2116, -7448, 1743, 0},
                {-769, -7448, -2696, 0}, {744, -7448, 2611, 0}, {-2116, -53, 1743, 0},
            },
        },
        .vertices = {
            {-1462, -595, -2, 0}, {688, -185, 1239, 0}, {-745, -185, -1243, 0},
            {-745, -595, -1243, 0}, {-745, -185, 1239, 0}, {688, -185, -1243, 0},
            {688, -595, -1243, 0}, {1405, -185, -2, 0}, {1405, -595, -2, 0}, {688, -595, 1239, 0},
            {-1462, -185, -2, 0}, {-745, -595, 1239, 0}, {-1588, -402, 19, 0},
            {-808, -402, 1369, 0}, {751, -402, -1331, 0}, {1531, -402, 19, 0},
            {-808, -402, -1331, 0}, {751, -402, 1369, 0}, {-523, -7449, -1681, 0},
            {1001, -3164, 1520, 0}, {858, -2588, 2004, 0}, {124, -3837, 2053, 0},
            {71, -2978, 2358, 0}, {-16, -4749, 1540, 0}, {-1275, -3193, 1939, 0},
            {-968, -2896, 2092, 0}, {-1200, -4456, 1003, 0}, {795, -3652, 743, 0},
            {-710, -3654, -304, 0}, {-718, -4495, 473, 0}, {-700, -1593, 1127, 0},
            {-522, -1592, 1139, 0}, {-509, -2077, 1865, 0}, {-701, -2090, 1862, 0},
            {-464, -5379, -2290, 0}, {-535, -6778, -2625, 0}, {-745, -7449, -1681, 0},
            {-748, -5291, -2329, 0}, {-505, -3670, -285, 0}, {-739, -5380, -1620, 0},
            {-748, -6782, -2610, 0}, {-690, -2239, 1502, 0}, {-1347, -2625, 1119, 0},
            {-925, -2559, 1725, 0}, {-1366, -4091, 251, 0}, {-727, -4281, -817, 0},
            {-506, -4500, 449, 0}, {-503, -3799, -438, 0}, {-526, -5380, -1620, 0},
            {-704, -2565, 804, 0}, {-719, -4101, -97, 0}, {-262, -3567, -1650, 0},
            {12, -3080, -792, 0}, {-1036, -3521, -1107, 0}, {-958, -5428, -2075, 0},
            {-369, -708, -773, 0}, {-603, -708, 162, 0}, {697, -708, 162, 0}, {-369, -708, 940, 0},
            {464, -708, -773, 0}, {464, -708, 940, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-3432, -2235, -45, 0}, {1723, 2267, 2944, 0}, {-1816, 1829, -3183, 0},
            {-1769, -2000, -3107, 0}, {-1723, 2267, 2944, 0}, {1816, 1829, -3183, 0},
            {1769, -2000, -3107, 0}, {3541, 2058, -39, 0}, {3432, -2235, -45, 0},
            {1662, -2447, 2833, 0}, {-3541, 2058, -39, 0}, {-1662, -2447, 2833, 0},
            {-4094, -111, -50, 0}, {-2070, -120, 3532, 0}, {2028, -102, -3557, 0},
            {4094, -111, -50, 0}, {-2028, -102, -3557, 0}, {2070, -120, 3532, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 38}, {
            {3610, -1164, 1545, 0}, {2724, 1127, 2844, 0}, {446, -1669, 3714, 0},
            {625, 244, 4041, 0}, {1346, -3807, 690, 0}, {-3364, 98, 2334, 0}, {-2350, 696, 3282, 0},
            {-2510, -3176, 625, 0}, {3385, -1762, -1489, 0}, {-3867, -299, 1316, 0},
            {-2808, -2972, -239, 0}, {-2644, 2675, 1621, 0}, {-358, 2617, 3130, 0},
            {-2369, 2153, 2556, 0}, {3172, -2154, -1442, 0}, {-1679, 235, -3729, 0},
            {-2972, -516, 2770, 0}, {-3960, -988, -350, 0}, {-3987, 923, -174, 0},
            {-3058, 2693, -416, 0}, {-3014, 2709, 596, 0}, {-3460, -1509, -1591, 0},
            {-3979, -524, 817, 0}, {2957, -2816, -328, 0}, {3683, -1706, -550, 0},
            {3395, -2282, 206, 0}, {-3661, 1633, -842, 0}, {-3852, -282, -1365, 0},
            {1053, 1042, -3819, 0}, {3752, -1270, -1044, 0}, {-3968, 471, -898, 0},
            {-2644, -3122, -188, 0}, {-2415, 953, -3168, 0}, {-4013, 217, 792, 0},
            {4085, 295, -30, 0}, {-1908, 841, 3525, 0}, {3147, 98, -2620, 0}, {1284, 1766, 3466, 0},
        } },
        .group2 = { {{222, 220, 222, 0}, 19}, {
            {2401, -3279, 508, 0}, {-4057, 519, 222, 0}, {-2808, -2972, -239, 0},
            {-3250, 2177, -1215, 0}, {-2644, 2675, 1621, 0}, {-358, 2617, 3130, 0},
            {-2369, 2153, 2556, 0}, {1724, -607, -3666, 0}, {-2322, -3328, 560, 0},
            {349, 2317, -3360, 0}, {-3960, -988, -350, 0}, {-2447, -539, -3240, 0},
            {-3987, 923, -174, 0}, {-3979, -524, 817, 0}, {2957, -2816, -328, 0},
            {3683, -1706, -550, 0}, {3590, -1183, -1579, 0}, {-3661, 1633, -842, 0},
            {-3852, -282, -1365, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4363, 61), BAG2_COPY_IN(4364, 62), BAG2_COPY_IN(4365, 63),
            BAG2_COPY_IN(4366, 64), BAG2_COPY_IN(4367, 65), BAG2_COPY_IN(4368, 66),
        },
        .prims05 = {
            {{8, 9, 17, 15}, {1133, 1135, 1127, 1126}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{0, 12, 13, 11}, {1129, 1131, 1130, 1118}, {{228, 175}, {227, 168}, {254, 168}, {253, 175}}, 0x00, 5, {0, 0}},
            {{3, 6, 14, 16}, {1134, 1132, 1124, 1121}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{2, 16, 14, 5}, {1123, 1132, 1134, 1120}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{3, 16, 12, 0}, {1118, 1130, 1134, 1121}, {{228, 175}, {227, 168}, {254, 168}, {253, 175}}, 0x00, 5, {0, 0}},
            {{9, 11, 13, 17}, {1135, 1131, 1129, 1127}, {{227, 168}, {254, 168}, {253, 175}, {228, 175}}, 0x00, 5, {0, 0}},
            {{2, 10, 12, 16}, {1134, 1130, 1128, 1120}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{10, 4, 13, 12}, {1130, 1131, 1122, 1128}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{1, 17, 13, 4}, {1122, 1131, 1135, 1119}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{7, 15, 17, 1}, {1119, 1135, 1133, 1125}, {{253, 160}, {254, 168}, {227, 168}, {228, 160}}, 0x00, 5, {0, 0}},
            {{7, 5, 14, 15}, {1133, 1132, 1123, 1125}, {{254, 168}, {227, 168}, {228, 160}, {253, 160}}, 0x00, 5, {0, 0}},
            {{8, 15, 14, 6}, {1124, 1132, 1133, 1126}, {{228, 175}, {227, 168}, {254, 168}, {253, 175}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 58, 65, 62}, {1171, 730, 727}, {0, 0}},
            {{0, 62, 61, 57}, {727, 726, 1170}, {0, 0}},
            {{0, 57, 60, 62}, {1170, 1173, 727}, {0, 0}},
            {{0, 62, 60, 58}, {727, 1173, 1171}, {0, 0}},
            {{0, 65, 58, 56}, {730, 1171, 1169}, {0, 0}},
            {{0, 63, 64, 56}, {728, 729, 1169}, {0, 0}},
            {{0, 56, 64, 65}, {1169, 729, 730}, {0, 0}},
            {{0, 56, 55, 63}, {1169, 1168, 728}, {0, 0}},
            {{0, 57, 61, 66}, {1170, 726, 731}, {0, 0}},
            {{0, 66, 59, 57}, {731, 1172, 1170}, {0, 0}},
            {{0, 32, 31, 60}, {1148, 1147, 1173}, {0, 0}},
            {{0, 19, 22, 20}, {1136, 1139, 1137}, {0, 0}},
            {{0, 22, 33, 32}, {1139, 1149, 1148}, {0, 0}},
            {{0, 44, 26, 29}, {1157, 1143, 1146}, {0, 0}},
            {{0, 37, 51, 53}, {1151, 1164, 1166}, {0, 0}},
            {{0, 25, 22, 21}, {1142, 1139, 1138}, {0, 0}},
            {{0, 32, 20, 22}, {1148, 1137, 1139}, {0, 0}},
            {{0, 27, 19, 57}, {1144, 1136, 1170}, {0, 0}},
            {{0, 46, 23, 27}, {1159, 1140, 1144}, {0, 0}},
            {{0, 43, 42, 49}, {1156, 1155, 1162}, {0, 0}},
            {{0, 26, 23, 29}, {1143, 1140, 1146}, {0, 0}},
            {{0, 27, 59, 52}, {1144, 1172, 1165}, {0, 0}},
            {{0, 21, 24, 25}, {1138, 1141, 1142}, {0, 0}},
            {{0, 30, 28, 38}, {1177, 1175, 1183}, {0, 0}},
            {{0, 29, 39, 45}, {1176, 1184, 1187}, {0, 0}},
            {{0, 56, 38, 28}, {1169, 1152, 1145}, {0, 0}},
            {{0, 50, 45, 28}, {1192, 1187, 1175}, {0, 0}},
            {{0, 57, 19, 20}, {1170, 1136, 1137}, {0, 0}},
            {{0, 60, 20, 32}, {1173, 1137, 1148}, {0, 0}},
            {{0, 20, 60, 57}, {1137, 1173, 1170}, {0, 0}},
            {{0, 38, 31, 30}, {1183, 1178, 1177}, {0, 0}},
            {{0, 44, 42, 24}, {1157, 1155, 1141}, {0, 0}},
            {{0, 49, 41, 43}, {1162, 1154, 1156}, {0, 0}},
            {{0, 43, 25, 24}, {1156, 1142, 1141}, {0, 0}},
            {{0, 48, 34, 54}, {1161, 1150, 1167}, {0, 0}},
            {{0, 54, 53, 45}, {1167, 1166, 1158}, {0, 0}},
            {{0, 53, 54, 37}, {1166, 1167, 1151}, {0, 0}},
            {{0, 34, 52, 51}, {1150, 1165, 1164}, {0, 0}},
            {{0, 47, 52, 34}, {1160, 1165, 1150}, {0, 0}},
            {{0, 49, 28, 30}, {1191, 1175, 1177}, {0, 0}},
            {{0, 28, 49, 50}, {1175, 1191, 1192}, {0, 0}},
            {{0, 54, 39, 48}, {1167, 1153, 1161}, {0, 0}},
            {{0, 59, 55, 51}, {1172, 1168, 1164}, {0, 0}},
            {{0, 55, 56, 53}, {1168, 1169, 1166}, {0, 0}},
            {{0, 45, 39, 54}, {1158, 1153, 1167}, {0, 0}},
            {{0, 53, 28, 45}, {1166, 1145, 1158}, {0, 0}},
            {{0, 56, 28, 53}, {1169, 1145, 1166}, {0, 0}},
            {{0, 53, 51, 55}, {1166, 1164, 1168}, {0, 0}},
            {{0, 52, 47, 27}, {1165, 1160, 1144}, {0, 0}},
            {{0, 47, 46, 27}, {1160, 1159, 1144}, {0, 0}},
            {{0, 34, 48, 47}, {1150, 1161, 1160}, {0, 0}},
            {{0, 51, 52, 59}, {1164, 1165, 1172}, {0, 0}},
            {{0, 48, 46, 47}, {1190, 1188, 1189}, {0, 0}},
            {{0, 30, 41, 49}, {1177, 1186, 1191}, {0, 0}},
            {{0, 41, 30, 33}, {1186, 1177, 1180}, {0, 0}},
            {{0, 34, 37, 54}, {1150, 1151, 1167}, {0, 0}},
            {{0, 51, 37, 34}, {1164, 1151, 1150}, {0, 0}},
            {{0, 24, 26, 44}, {1141, 1143, 1157}, {0, 0}},
            {{0, 29, 45, 50}, {1176, 1187, 1192}, {0, 0}},
            {{0, 24, 42, 43}, {1141, 1155, 1156}, {0, 0}},
            {{0, 56, 58, 31}, {1169, 1171, 1147}, {0, 0}},
            {{0, 50, 44, 29}, {1163, 1157, 1146}, {0, 0}},
            {{0, 29, 23, 46}, {1146, 1140, 1159}, {0, 0}},
            {{0, 23, 21, 19}, {1140, 1138, 1136}, {0, 0}},
            {{0, 31, 58, 60}, {1147, 1171, 1173}, {0, 0}},
            {{0, 31, 38, 56}, {1147, 1152, 1169}, {0, 0}},
            {{0, 22, 25, 33}, {1139, 1142, 1149}, {0, 0}},
            {{0, 19, 21, 22}, {1136, 1138, 1139}, {0, 0}},
            {{0, 19, 27, 23}, {1136, 1144, 1140}, {0, 0}},
            {{0, 57, 59, 27}, {1170, 1172, 1144}, {0, 0}},
        },
        .prims07 = {
            {{63, 55, 59, 66}, {731, 1172, 1168, 728}},
            {{40, 36, 18, 35}, {1181, 1174, 1182, 1185}},
            {{23, 26, 24, 21}, {1138, 1141, 1143, 1140}},
            {{40, 39, 29, 36}, {1182, 1176, 1184, 1185}},
            {{46, 18, 36, 29}, {1176, 1182, 1174, 1188}},
            {{35, 18, 46, 48}, {1190, 1188, 1174, 1181}},
            {{39, 40, 35, 48}, {1190, 1181, 1185, 1184}},
            {{42, 44, 50, 49}, {1162, 1163, 1157, 1155}},
            {{31, 32, 33, 30}, {1177, 1180, 1179, 1178}},
            {{43, 41, 33, 25}, {1142, 1149, 1154, 1156}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-9788, 0, 0}, 0},
    },
    /* node 25: type 4, parent -1, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = { .type = 4, .vertex_count = 11, .tri_count = 6, .quad_count = 6,
            .bbox = {{-3433, -2527, -2733, 0}, {3433, 3092, 2308, 0}, {-3433, -2527, -2733, 0}, {3433, -2527, -2733, 0}, {-3433, -2527, 2308, 0}, {-3433, 3092, -2733, 0}} },
        .vertices = {
            {-2773, 1955, -1879, 0}, {-2773, 1955, 2308, 0}, {2773, 1955, -1879, 0},
            {2773, 1955, 2308, 0}, {3434, -1368, -2734, 0}, {3434, -1368, 2195, 0},
            {0, 3092, 215, 0}, {-3434, -1368, -2734, 0}, {-3434, -1368, 2195, 0},
            {0, -2527, -2291, 0}, {0, -2527, 1839, 0},
        },
        .tris = {
            {{0, 9, 0, 7}, {127, 127, 127, 0}}, {{0, 10, 3, 5}, {127, 127, 127, 0}},
            {{0, 1, 0, 6}, {127, 127, 127, 0}}, {{0, 2, 3, 6}, {127, 127, 127, 0}},
            {{0, 6, 0, 2}, {127, 127, 127, 0}}, {{0, 6, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{4, 2, 0, 9}, {127, 127, 127, 0}}, {{8, 1, 3, 10}, {127, 127, 127, 0}},
            {{10, 5, 4, 9}, {127, 127, 127, 0}}, {{2, 4, 5, 3}, {127, 127, 127, 0}},
            {{1, 8, 7, 0}, {127, 127, 127, 0}}, {{9, 7, 8, 10}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4186, 4186, 4186}, 0, {0, 27831, 395}, 0},
    },
    /* node 26: type 4, parent 25, next sibling 27, first child 31, next root -1 */
    .node26 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-3198, -2701, -2437, 0}, {3198, 2944, 2373, 0}, {-3198, -2701, -2437, 0}, {3198, -2701, -2437, 0}, {-3198, -2701, 2373, 0}, {-3198, 2944, -2437, 0}} },
        .vertices = {
            {-2773, -1534, -2072, 0}, {-2773, -1534, 2115, 0}, {2773, -1534, -2072, 0},
            {2773, -1534, 2115, 0}, {-3198, 1872, -2438, 0}, {-3198, 1872, 2374, 0},
            {3198, 1872, 2374, 0}, {3198, 1872, -2438, 0}, {0, 2944, -32, 0}, {0, -2702, 22, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3252, 193}, 0},
    },
    /* node 27: type 4, parent 25, next sibling 28, first child 30, next root -1 */
    .node27 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1138, -9753, -2299, 0}, {2389, 697, 2700, 0}, {-1138, -9753, -2299, 0}, {2389, -9753, -2299, 0}, {-1138, -9753, 2700, 0}, {-1138, 697, -2299, 0}} },
        .vertices = {
            {2375, 385, 2701, 0}, {-491, 698, 0, 0}, {2390, -9753, -1779, 0}, {2375, 385, -2299, 0},
            {-595, -9753, -1779, 0}, {-1139, -1414, -1531, 0}, {-595, -9753, 1779, 0},
            {-1139, -1414, 2189, 0}, {2390, -9753, 1779, 0},
        },
        .tris = {
            {{0, 1, 5, 3}, {127, 127, 127, 0}}, {{0, 1, 3, 0}, {127, 127, 127, 0}},
            {{0, 1, 7, 5}, {127, 127, 127, 0}}, {{0, 1, 0, 7}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 8, 0, 3}, {127, 127, 127, 0}}, {{4, 2, 3, 5}, {127, 127, 127, 0}},
            {{4, 5, 7, 6}, {127, 127, 127, 0}}, {{6, 7, 0, 8}, {127, 127, 127, 0}},
            {{4, 6, 8, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1139, -1642, -474}, 0},
    },
    /* node 28: type 4, parent 25, next sibling -1, first child 29, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1629, -9753, -2700, 0}, {1899, 697, 2299, 0}, {-1629, -9753, -2700, 0}, {1899, -9753, -2700, 0}, {-1629, -9753, 2299, 0}, {-1629, 697, -2700, 0}} },
        .vertices = {
            {1853, 385, -2701, 0}, {-982, 698, 0, 0}, {1899, -9753, 1779, 0}, {1853, 385, 2299, 0},
            {-1086, -9753, 1779, 0}, {-1629, -1414, 1531, 0}, {-1086, -9753, -1779, 0},
            {-1629, -1414, -2189, 0}, {1899, -9753, -1779, 0},
        },
        .tris = {
            {{0, 3, 5, 1}, {127, 127, 127, 0}}, {{0, 0, 3, 1}, {127, 127, 127, 0}},
            {{0, 5, 7, 1}, {127, 127, 127, 0}}, {{0, 7, 0, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 3, 0, 8}, {127, 127, 127, 0}}, {{4, 5, 3, 2}, {127, 127, 127, 0}},
            {{4, 6, 7, 5}, {127, 127, 127, 0}}, {{6, 8, 0, 7}, {127, 127, 127, 0}},
            {{4, 2, 8, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1629, -1642, -474}, 0},
    },
    /* node 29: type 4, parent 28, next sibling -1, first child -1, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 2, .quad_count = 11,
            .bbox = {{-3146, -15802, -6577, 0}, {4264, 35, 5433, 0}, {-3146, -15802, -6577, 0}, {4264, -15802, -6577, 0}, {-3146, -15802, 5433, 0}, {-3146, 35, -6577, 0}} },
        .vertices = {
            {-3146, -15803, 5433, 0}, {1554, 36, -1779, 0}, {3689, -11963, -2656, 0},
            {-1431, 36, -1779, 0}, {-2922, -11963, -2656, 0}, {-1431, 36, 1779, 0},
            {1554, 36, 1779, 0}, {-3146, -15803, -2656, 0}, {4264, -15803, -2656, 0},
            {2565, -12711, -6072, 0}, {3056, -15803, -6577, 0}, {-1938, -15803, -6577, 0},
            {-1447, -12711, -6072, 0}, {4264, -15803, 5433, 0},
        },
        .tris = {
            {{0, 4, 0, 7}, {127, 127, 127, 0}}, {{0, 2, 8, 13}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 10, 8, 2}, {127, 127, 127, 0}}, {{3, 4, 2, 1}, {127, 127, 127, 0}},
            {{1, 2, 13, 6}, {127, 127, 127, 0}}, {{12, 11, 10, 9}, {127, 127, 127, 0}},
            {{3, 5, 0, 4}, {127, 127, 127, 0}}, {{12, 4, 7, 11}, {127, 127, 127, 0}},
            {{10, 11, 7, 8}, {127, 127, 127, 0}}, {{6, 13, 0, 5}, {127, 127, 127, 0}},
            {{8, 7, 0, 13}, {127, 127, 127, 0}}, {{9, 2, 4, 12}, {127, 127, 127, 0}},
            {{5, 3, 1, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {345, -9789, 0}, 0},
    },
    /* node 30: type 4, parent 27, next sibling -1, first child -1, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 2, .quad_count = 11,
            .bbox = {{-3146, -15802, -5433, 0}, {4264, 35, 6577, 0}, {-3146, -15802, -5433, 0}, {4264, -15802, -5433, 0}, {-3146, -15802, 6577, 0}, {-3146, 35, -5433, 0}} },
        .vertices = {
            {-3146, -15803, -5433, 0}, {1554, 36, 1779, 0}, {3689, -11963, 2656, 0},
            {-1431, 36, 1779, 0}, {-2922, -11963, 2656, 0}, {-1431, 36, -1779, 0},
            {1554, 36, -1779, 0}, {-3146, -15803, 2656, 0}, {4264, -15803, 2656, 0},
            {2565, -12711, 6072, 0}, {3056, -15803, 6577, 0}, {-1938, -15803, 6577, 0},
            {-1447, -12711, 6072, 0}, {4264, -15803, -5433, 0},
        },
        .tris = {
            {{0, 7, 0, 4}, {127, 127, 127, 0}}, {{0, 13, 8, 2}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 2, 8, 10}, {127, 127, 127, 0}}, {{3, 1, 2, 4}, {127, 127, 127, 0}},
            {{1, 6, 13, 2}, {127, 127, 127, 0}}, {{9, 10, 11, 12}, {127, 127, 127, 0}},
            {{3, 4, 0, 5}, {127, 127, 127, 0}}, {{12, 11, 7, 4}, {127, 127, 127, 0}},
            {{10, 8, 7, 11}, {127, 127, 127, 0}}, {{6, 5, 0, 13}, {127, 127, 127, 0}},
            {{13, 0, 7, 8}, {127, 127, 127, 0}}, {{9, 12, 4, 2}, {127, 127, 127, 0}},
            {{5, 6, 1, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {836, -9789, 0}, 0},
    },
    /* node 31: type 4, parent 26, next sibling -1, first child 32, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-3838, -3712, -3438, 0}, {3838, 4086, 2774, 0}, {-3838, -3712, -3438, 0}, {3838, -3712, -3438, 0}, {-3838, -3712, 2774, 0}, {-3838, 4086, -3438, 0}} },
        .vertices = {
            {-3688, 2909, -2415, 0}, {-3688, 2668, 1616, 0}, {3688, 2909, -2415, 0},
            {3688, 2668, 1616, 0}, {-3838, -277, 2775, 0}, {-3838, 204, -3438, 0},
            {3838, 204, -3438, 0}, {3838, -277, 2775, 0}, {0, 4087, -975, 0},
            {-3331, -2573, -2508, 0}, {-3331, -2573, 2304, 0}, {3331, -2573, 2304, 0},
            {3331, -2573, -2508, 0}, {0, -3712, -102, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4192, 110}, 0},
    },
    /* node 32: type 4, parent 31, next sibling 33, first child 37, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-800, -6910, -1635, 0}, {2053, 1397, 1635, 0}, {-1000, -6910, -160, 0}, {626, -6910, -1635, 0}, {626, -6910, 1635, 0}, {-1000, 1397, -160, 0}} },
        .vertices = {
            {626, 331, -1635, 0}, {626, 1398, 0, 0}, {-492, -6911, 0, 0}, {-800, 331, 0, 0},
            {626, -6911, 1364, 0}, {626, 331, 1635, 0}, {1745, -6911, 0, 0}, {2053, 331, 0, 0},
            {626, -6911, -1364, 0},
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
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-4185, 1587, -698}, 0},
    },
    /* node 33: type 4, parent 31, next sibling 34, first child 35, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-800, -6910, -1635, 0}, {2053, 1397, 1635, 0}, {-1000, -6910, 160, 0}, {626, -6910, -1635, 0}, {626, -6910, 1635, 0}, {-1000, 1397, 160, 0}} },
        .vertices = {
            {626, 331, 1635, 0}, {626, 1398, 0, 0}, {-492, -6911, 0, 0}, {-800, 331, 0, 0},
            {626, -6911, -1364, 0}, {626, 331, -1635, 0}, {1745, -6911, 0, 0}, {2053, 331, 0, 0},
            {626, -6911, 1364, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4185, 1587, -698}, 0},
    },
    /* node 34: type 4, parent 31, next sibling -1, first child -1, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 28, .tri_count = 30, .quad_count = 11,
            .bbox = {{-2842, -817, -2137, 0}, {2842, 8648, 4842, 0}, {-3708, -817, -1166, 0}, {1190, -817, -3195, 0}, {-863, -817, 5703, 0}, {-3708, 8648, -1166, 0}} },
        .vertices = {
            {-1578, 2147, 856, 0}, {1578, 2147, 856, 0}, {0, 8649, -173, 0}, {0, 1134, 1718, 0},
            {0, 7272, -2138, 0}, {0, 1328, 3128, 0}, {1421, 4025, 3853, 0}, {-1421, 4025, 3853, 0},
            {-890, 2726, -760, 0}, {-1400, 5455, -2122, 0}, {1400, 5455, -2122, 0},
            {890, 2726, -760, 0}, {-814, 337, -1012, 0}, {814, 337, -1012, 0}, {0, -271, 1476, 0},
            {1628, 74, 492, 0}, {-1628, 74, 492, 0}, {0, -818, -17, 0}, {-1216, 5659, 3587, 0},
            {1216, 5659, 3587, 0}, {1216, 6273, 4842, 0}, {1010, 8604, 4466, 0},
            {-1216, 6273, 4842, 0}, {-1010, 8604, 4466, 0}, {2566, 7851, 127, 0},
            {-2566, 7851, 127, 0}, {-2842, 5251, 925, 0}, {2842, 5251, 925, 0},
        },
        .tris = {
            {{0, 18, 7, 26}, {127, 127, 127, 0}}, {{0, 10, 24, 4}, {127, 127, 127, 0}},
            {{0, 10, 27, 24}, {127, 127, 127, 0}}, {{0, 23, 25, 2}, {127, 127, 127, 0}},
            {{0, 11, 1, 27}, {127, 127, 127, 0}}, {{0, 2, 25, 4}, {127, 127, 127, 0}},
            {{0, 26, 22, 18}, {127, 127, 127, 0}}, {{0, 25, 26, 9}, {127, 127, 127, 0}},
            {{0, 0, 5, 3}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 4, 24, 2}, {127, 127, 127, 0}}, {{0, 6, 27, 1}, {127, 127, 127, 0}},
            {{0, 26, 0, 8}, {127, 127, 127, 0}}, {{0, 0, 26, 7}, {127, 127, 127, 0}},
            {{0, 5, 7, 6}, {127, 127, 127, 0}}, {{0, 2, 21, 23}, {127, 127, 127, 0}},
            {{0, 7, 5, 0}, {127, 127, 127, 0}}, {{0, 1, 5, 6}, {127, 127, 127, 0}},
            {{0, 4, 9, 10}, {127, 127, 127, 0}}, {{0, 4, 25, 9}, {127, 127, 127, 0}},
            {{0, 9, 26, 8}, {127, 127, 127, 0}}, {{0, 11, 27, 10}, {127, 127, 127, 0}},
            {{0, 17, 16, 14}, {127, 127, 127, 0}}, {{0, 17, 15, 13}, {127, 127, 127, 0}},
            {{0, 14, 15, 17}, {127, 127, 127, 0}}, {{0, 12, 16, 17}, {127, 127, 127, 0}},
            {{0, 13, 12, 17}, {127, 127, 127, 0}}, {{0, 27, 6, 19}, {127, 127, 127, 0}},
            {{0, 20, 27, 19}, {127, 127, 127, 0}}, {{0, 2, 24, 21}, {127, 127, 127, 0}},
        },
        .quads = {
            {{18, 19, 6, 7}, {127, 127, 127, 0}}, {{8, 11, 10, 9}, {127, 127, 127, 0}},
            {{20, 21, 24, 27}, {127, 127, 127, 0}}, {{12, 13, 11, 8}, {127, 127, 127, 0}},
            {{3, 1, 15, 14}, {127, 127, 127, 0}}, {{3, 14, 16, 0}, {127, 127, 127, 0}},
            {{15, 1, 11, 13}, {127, 127, 127, 0}}, {{16, 12, 8, 0}, {127, 127, 127, 0}},
            {{23, 21, 20, 22}, {127, 127, 127, 0}}, {{22, 26, 25, 23}, {127, 127, 127, 0}},
            {{20, 19, 18, 22}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2235, -658}, 0},
    },
    /* node 35: type 4, parent 33, next sibling -1, first child 36, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1118, -7748, -1363, 0}, {1118, 214, 1363, 0}, {-1337, -7748, 266, 0}, {0, -7748, -1363, 0}, {0, -7748, 1363, 0}, {-1337, 214, 266, 0}} },
        .vertices = {
            {0, -7047, -981, 0}, {0, -7748, -20, 0}, {-1119, 215, 0, 0}, {-782, -7047, 0, 0},
            {0, 215, 1364, 0}, {0, -7047, 981, 0}, {1119, 215, 0, 0}, {782, -7047, 0, 0},
            {0, 215, -1364, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {626, -7126, 0}, 0},
    },
    /* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-464, -5935, -1873, 0}, {765, 369, 1873, 0}, {-464, -5935, -1873, 0}, {765, -5935, -1873, 0}, {-464, -5935, 1873, 0}, {-464, 369, -1873, 0}} },
        .vertices = {
            {116, -5936, 0, 0}, {144, 370, 0, 0}, {-465, -4821, 1874, 0}, {-465, -385, 1421, 0},
            {-465, -4821, -1874, 0}, {-465, -385, -1421, 0}, {744, -4821, 0, 0}, {765, -385, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-180, -7591, 0}, 0},
    },
    /* node 37: type 4, parent 32, next sibling -1, first child 38, next root -1 */
    .node37 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1118, -7748, -1363, 0}, {1118, 214, 1363, 0}, {-1337, -7748, -266, 0}, {0, -7748, -1363, 0}, {0, -7748, 1363, 0}, {-1337, 214, -266, 0}} },
        .vertices = {
            {0, -7047, 981, 0}, {0, -7748, 20, 0}, {-1119, 215, 0, 0}, {-782, -7047, 0, 0},
            {0, 215, -1364, 0}, {0, -7047, -981, 0}, {1119, 215, 0, 0}, {782, -7047, 0, 0},
            {0, 215, 1364, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {626, -7126, 0}, 0},
    },
    /* node 38: type 4, parent 37, next sibling -1, first child -1, next root -1 */
    .node38 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 6, .quad_count = 3,
            .bbox = {{-464, -5935, -1873, 0}, {765, 369, 1873, 0}, {-464, -5935, -1873, 0}, {765, -5935, -1873, 0}, {-464, -5935, 1873, 0}, {-464, 369, -1873, 0}} },
        .vertices = {
            {116, -5936, 0, 0}, {144, 370, 0, 0}, {-465, -4821, -1874, 0}, {-465, -385, -1421, 0},
            {-465, -4821, 1874, 0}, {-465, -385, 1421, 0}, {744, -4821, 0, 0}, {765, -385, 0, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-180, -7591, 0}, 0},
    },
};
