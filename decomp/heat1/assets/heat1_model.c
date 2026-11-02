/* BAG1 Heat model: BAG1 PLAYER2/P_HEATA2.DFS child 0 in the BAG2 layout (bag1conv). */
/* Generated once by tools/heat1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 20 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[35];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[25]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[22]; } group2;
    u32 copy_out[28];
    Bag2Prim06 prims06[16];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[24];
    Bag2NodeTransform transform;
} Heat1ModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[10];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    u32 copy_out[10];
    u32 copy_in[12];
    Bag2Prim08 prims08[22];
    Bag2NodeTransform transform;
} Heat1ModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_out[8];
    u32 copy_in[8];
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Heat1ModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[15];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_out[8];
    u32 copy_in[8];
    Bag2Prim06 prims06[26];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Heat1ModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[27];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group4;
    u32 copy_out[9];
    u32 copy_in[8];
    Bag2Prim06 prims06[10];
    Bag2Prim08 prims08[27];
    Bag2Prim09 prims09[8];
    Bag2NodeTransform transform;
} Heat1ModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    u32 copy_in[9];
    Bag2Prim00 prims00[4];
    Bag2Prim01 prims01[4];
    Bag2Prim04 prims04[33];
    Bag2Prim05 prims05[10];
    Bag2NodeTransform transform;
} Heat1ModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[27];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group4;
    u32 copy_out[9];
    u32 copy_in[8];
    Bag2Prim06 prims06[10];
    Bag2Prim08 prims08[27];
    Bag2Prim09 prims09[8];
    Bag2NodeTransform transform;
} Heat1ModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[29];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[29]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    u32 copy_in[9];
    Bag2Prim00 prims00[4];
    Bag2Prim01 prims01[4];
    Bag2Prim04 prims04[33];
    Bag2Prim05 prims05[10];
    Bag2NodeTransform transform;
} Heat1ModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[6];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[6];
    Bag2Prim06 prims06[1];
    Bag2Prim08 prims08[1];
    Bag2NodeTransform transform;
} Heat1ModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[13];
    u32 copy_in[10];
    Bag2Prim06 prims06[15];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[18];
    Bag2NodeTransform transform;
} Heat1ModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[20];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[13];
    u32 copy_in[10];
    Bag2Prim06 prims06[15];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[18];
    Bag2NodeTransform transform;
} Heat1ModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[40];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group4;
    u32 copy_out[9];
    u32 copy_in[12];
    Bag2Prim06 prims06[45];
    Bag2Prim07 prims07[19];
    Bag2NodeTransform transform;
} Heat1ModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[95];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[52]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[47]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group7;
    u32 copy_in[9];
    Bag2Prim06 prims06[124];
    Bag2Prim07 prims07[29];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Heat1ModelNode12;

/* node 13: type 1, parent 12, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[65];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[63]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[63]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group4;
    Bag2Prim06 prims06[9];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[84];
    Bag2Prim09 prims09[9];
    Bag2NodeTransform transform;
} Heat1ModelNode13;

/* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[28];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[26]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group2;
    u32 copy_out[7];
    u32 copy_in[9];
    Bag2Prim06 prims06[37];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[5];
    Bag2Prim09 prims09[3];
    Bag2NodeTransform transform;
} Heat1ModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group5;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim05 prims05[6];
    Bag2Prim06 prims06[2];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[23];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Heat1ModelNode15;

/* node 16: type 1, parent 15, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[32];
    Bag2Prim05 prims05[26];
    Bag2Prim16 prims16[2];
    Bag2Prim17 prims17[4];
    Bag2NodeTransform transform;
} Heat1ModelNode16;

/* node 17: type 1, parent 9, next sibling -1, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[28];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[26]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group2;
    u32 copy_out[7];
    u32 copy_in[9];
    Bag2Prim06 prims06[37];
    Bag2Prim07 prims07[5];
    Bag2Prim08 prims08[5];
    Bag2Prim09 prims09[3];
    Bag2NodeTransform transform;
} Heat1ModelNode17;

/* node 18: type 1, parent 17, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[11]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group5;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim05 prims05[6];
    Bag2Prim06 prims06[2];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[23];
    Bag2Prim09 prims09[4];
    Bag2NodeTransform transform;
} Heat1ModelNode18;

/* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[32];
    Bag2Prim05 prims05[26];
    Bag2Prim16 prims16[2];
    Bag2Prim17 prims17[4];
    Bag2NodeTransform transform;
} Heat1ModelNode19;

/* node 20: type 1, parent -1, next sibling -1, first child 21, next root 24 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[40];
    Bag2Prim05 prims05[22];
    Bag2Prim16 prims16[2];
    Bag2Prim17 prims17[4];
    Bag2NodeTransform transform;
} Heat1ModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[44];
    Bag2Prim05 prims05[20];
    Bag2Prim16 prims16[2];
    Bag2Prim17 prims17[4];
    Bag2NodeTransform transform;
} Heat1ModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[40];
    Bag2Prim05 prims05[22];
    Bag2Prim16 prims16[2];
    Bag2Prim17 prims17[4];
    Bag2NodeTransform transform;
} Heat1ModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[44];
    Bag2Prim05 prims05[20];
    Bag2Prim16 prims16[2];
    Bag2Prim17 prims17[4];
    Bag2NodeTransform transform;
} Heat1ModelNode23;

/* node 24: type 4, parent -1, next sibling -1, first child 25, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[11];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Heat1ModelNode24;

/* node 25: type 4, parent 24, next sibling 26, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Heat1ModelNode25;

/* node 26: type 4, parent 24, next sibling 27, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1ModelNode26;

/* node 27: type 4, parent 24, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1ModelNode27;

/* node 28: type 4, parent 27, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Heat1ModelNode28;

/* node 29: type 4, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Heat1ModelNode29;

/* node 30: type 4, parent 25, next sibling -1, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Heat1ModelNode30;

/* node 31: type 4, parent 30, next sibling 32, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1ModelNode31;

/* node 32: type 4, parent 30, next sibling 33, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1ModelNode32;

/* node 33: type 4, parent 30, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[26];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Heat1ModelNode33;

/* node 34: type 4, parent 32, next sibling -1, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1ModelNode34;

/* node 35: type 4, parent 34, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Heat1ModelNode35;

/* node 36: type 4, parent 31, next sibling -1, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1ModelNode36;

/* node 37: type 4, parent 36, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Heat1ModelNode37;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[38];
    Heat1ModelNode00 node00;
    Heat1ModelNode01 node01;
    Heat1ModelNode02 node02;
    Heat1ModelNode03 node03;
    Heat1ModelNode04 node04;
    Heat1ModelNode05 node05;
    Heat1ModelNode06 node06;
    Heat1ModelNode07 node07;
    Heat1ModelNode08 node08;
    Heat1ModelNode09 node09;
    Heat1ModelNode10 node10;
    Heat1ModelNode11 node11;
    Heat1ModelNode12 node12;
    Heat1ModelNode13 node13;
    Heat1ModelNode14 node14;
    Heat1ModelNode15 node15;
    Heat1ModelNode16 node16;
    Heat1ModelNode17 node17;
    Heat1ModelNode18 node18;
    Heat1ModelNode19 node19;
    Heat1ModelNode20 node20;
    Heat1ModelNode21 node21;
    Heat1ModelNode22 node22;
    Heat1ModelNode23 node23;
    Heat1ModelNode24 node24;
    Heat1ModelNode25 node25;
    Heat1ModelNode26 node26;
    Heat1ModelNode27 node27;
    Heat1ModelNode28 node28;
    Heat1ModelNode29 node29;
    Heat1ModelNode30 node30;
    Heat1ModelNode31 node31;
    Heat1ModelNode32 node32;
    Heat1ModelNode33 node33;
    Heat1ModelNode34 node34;
    Heat1ModelNode35 node35;
    Heat1ModelNode36 node36;
    Heat1ModelNode37 node37;
} Heat1Model;
_Static_assert(sizeof(Heat1Model) == 55196, "Heat1Model: model block size");

const Heat1Model heat1_model = {
    .node_count = 38,
    .links = {
        {-1, -1, 1, 20}, {0, 2, 8, -1}, {0, 3, 6, -1}, {0, -1, 4, -1}, {3, -1, 5, -1},
        {4, -1, -1, -1}, {2, -1, 7, -1}, {6, -1, -1, -1}, {1, -1, 9, -1}, {8, 10, 17, -1},
        {8, 11, 14, -1}, {8, -1, 12, -1}, {11, -1, 13, -1}, {12, -1, -1, -1}, {10, -1, 15, -1},
        {14, -1, 16, -1}, {15, -1, -1, -1}, {9, -1, 18, -1}, {17, -1, 19, -1}, {18, -1, -1, -1},
        {-1, -1, 21, 24}, {20, -1, 22, -1}, {21, -1, 23, -1}, {22, -1, -1, -1}, {-1, -1, 25, -1},
        {24, 26, 30, -1}, {24, 27, 29, -1}, {24, -1, 28, -1}, {27, -1, -1, -1}, {26, -1, -1, -1},
        {25, -1, 31, -1}, {30, 32, 36, -1}, {30, 33, 34, -1}, {30, -1, -1, -1}, {32, -1, 35, -1},
        {34, -1, -1, -1}, {31, -1, 37, -1}, {36, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 20 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 35, .normal_base = 0, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 28, .copy_in_count = 0,
            .prim_count = {[6] = 16, [7] = 2, [8] = 24},
            .bbox = {
                {-3578, -1537, -2589, 0}, {3578, 3682, 2795, 0}, {-3578, -1537, -2589, 0},
                {3578, -1537, -2589, 0}, {-3578, -1537, 2795, 0}, {-3578, 3682, -2589, 0},
            },
        },
        .vertices = {
            {3029, 3370, -222, 0}, {3025, 164, -1594, 0}, {181, -1537, -167, 0},
            {3579, 1239, -669, 0}, {2468, 559, -2590, 0}, {-2778, 2816, 1624, 0},
            {-813, -1523, 1438, 0}, {2008, -946, -2053, 0}, {-3579, 1239, -669, 0},
            {-2008, -946, -2053, 0}, {-1288, 2074, 2646, 0}, {0, 3683, -1156, 0},
            {1288, 2074, 2646, 0}, {2778, 2816, 1624, 0}, {2161, 2583, 2381, 0},
            {3432, 985, 1287, 0}, {-848, 3166, -1685, 0}, {-2161, 2583, 2381, 0},
            {-3432, 985, 1287, 0}, {-2286, 99, 2393, 0}, {-482, -881, 2151, 0},
            {-455, -908, -1264, 0}, {-3029, 3370, -222, 0}, {-181, -1537, -167, 0},
            {0, 814, -2190, 0}, {-2468, 559, -2590, 0}, {-3025, 164, -1594, 0},
            {-664, 354, -2517, 0}, {0, 1722, 2795, 0}, {664, 354, -2517, 0}, {848, 3166, -1685, 0},
            {2286, 99, 2393, 0}, {482, -881, 2151, 0}, {813, -1523, 1438, 0}, {455, -908, -1264, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 25}, {
            {4330, 1897, -1348, 0}, {4539, 908, -1652, 0}, {2645, 342, -4128, 0},
            {-4253, 1113, 2198, 0}, {-4539, 908, -1652, 0}, {-1449, -1158, 4552, 0},
            {0, 1667, -4624, 0}, {1449, -1158, 4552, 0}, {4253, 1113, 2198, 0},
            {2286, -104, 4350, 0}, {4299, 912, 2202, 0}, {314, 1850, -4543, 0},
            {-2286, -104, 4350, 0}, {-4299, 912, 2202, 0}, {-1503, -1153, 4535, 0},
            {-621, -1838, 4516, 0}, {-4330, 1897, -1348, 0}, {0, -978, -4817, 0},
            {-2645, 342, -4128, 0}, {1477, -975, -4585, 0}, {0, -1084, 4794, 0},
            {-1477, -975, -4585, 0}, {-314, 1850, -4543, 0}, {1503, -1153, 4535, 0},
            {621, -1838, 4516, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 25}, {
            {3608, 1581, -1123, 0}, {3783, 757, -1377, 0}, {2205, 285, -3440, 0},
            {-3544, 928, 1832, 0}, {-3783, 757, -1377, 0}, {-1207, -965, 3793, 0},
            {0, 1389, -3853, 0}, {1207, -965, 3793, 0}, {3544, 928, 1832, 0}, {1905, -87, 3625, 0},
            {3582, 760, 1835, 0}, {261, 1541, -3786, 0}, {-1905, -87, 3625, 0},
            {-3582, 760, 1835, 0}, {-1253, -960, 3780, 0}, {-518, -1532, 3763, 0},
            {-3608, 1581, -1123, 0}, {0, -815, -4014, 0}, {-2205, 285, -3440, 0},
            {1231, -812, -3821, 0}, {0, -904, 3995, 0}, {-1231, -812, -3821, 0},
            {-261, 1541, -3786, 0}, {1253, -960, 3780, 0}, {518, -1532, 3763, 0},
        } },
        .group2 = { {{191, 191, 183, 0}, 22}, {
            {3977, -1109, -2666, 0}, {-1500, -4065, -2321, 0}, {4539, 908, -1652, 0},
            {2645, 342, -4128, 0}, {-460, -4235, 2452, 0}, {649, -2591, -4126, 0},
            {-4539, 908, -1652, 0}, {-649, -2591, -4126, 0}, {-1503, -1153, 4536, 0},
            {-621, -1838, 4516, 0}, {2972, -2615, -2913, 0}, {1500, -4065, -2321, 0},
            {0, -978, -4817, 0}, {-2645, 342, -4128, 0}, {-3977, -1109, -2666, 0},
            {1477, -975, -4585, 0}, {0, -1084, 4794, 0}, {-1477, -975, -4585, 0},
            {1503, -1153, 4536, 0}, {621, -1838, 4516, 0}, {460, -4235, 2452, 0},
            {-2972, -2615, -2913, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(28, 28), BAG2_COPY_OUT(10, 10), BAG2_COPY_OUT(17, 17),
            BAG2_COPY_OUT(5, 5), BAG2_COPY_OUT(22, 22), BAG2_COPY_OUT(16, 16),
            BAG2_COPY_OUT(11, 11), BAG2_COPY_OUT(30, 30), BAG2_COPY_OUT(0, 0),
            BAG2_COPY_OUT(13, 13), BAG2_COPY_OUT(14, 14), BAG2_COPY_OUT(12, 12),
            BAG2_COPY_OUT(31, 31), BAG2_COPY_OUT(33, 33), BAG2_COPY_OUT(2, 2),
            BAG2_COPY_OUT(34, 34), BAG2_COPY_OUT(7, 7), BAG2_COPY_OUT(1, 1), BAG2_COPY_OUT(3, 3),
            BAG2_COPY_OUT(15, 15), BAG2_COPY_OUT(19, 19), BAG2_COPY_OUT(18, 18),
            BAG2_COPY_OUT(8, 8), BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(9, 9), BAG2_COPY_OUT(21, 21),
            BAG2_COPY_OUT(23, 23), BAG2_COPY_OUT(6, 6),
        },
        .prims06 = {
            {{0, 7, 4, 29}, {55, 53, 67}, {0, 0}},
            {{0, 1, 3, 4}, {50, 52, 53}, {0, 0}},
            {{0, 33, 32, 31}, {70, 69, 68}, {0, 0}},
            {{0, 27, 9, 21}, {65, 57, 60}, {0, 0}},
            {{0, 25, 8, 26}, {63, 56, 64}, {0, 0}},
            {{0, 4, 7, 1}, {53, 55, 50}, {0, 0}},
            {{0, 21, 23, 24}, {60, 61, 62}, {0, 0}},
            {{0, 28, 32, 20}, {66, 69, 59}, {0, 0}},
            {{0, 27, 25, 9}, {65, 63, 57}, {0, 0}},
            {{0, 19, 20, 6}, {58, 59, 54}, {0, 0}},
            {{0, 26, 9, 25}, {64, 57, 63}, {0, 0}},
            {{0, 34, 7, 29}, {71, 55, 67}, {0, 0}},
            {{0, 2, 24, 23}, {51, 62, 61}, {0, 0}},
            {{0, 24, 2, 34}, {62, 51, 71}, {0, 0}},
            {{0, 34, 29, 24}, {71, 67, 62}, {0, 0}},
            {{0, 24, 27, 21}, {62, 65, 60}, {0, 0}},
        },
        .prims07 = {
            {{32, 33, 6, 20}, {59, 54, 70, 69}},
            {{23, 6, 33, 2}, {51, 70, 54, 61}},
        },
        .prims08 = {
            {{0, 24, 29, 30}, {17, 21, 22}, {42, 46, 47}, {{53, 138}, {59, 149}, {78, 106}}, 0x20, 3},
            {{0, 22, 8, 25}, {16, 4, 18}, {41, 29, 43}, {{88, 104}, {85, 142}, {69, 152}}, 0x20, 3},
            {{0, 16, 27, 24}, {11, 19, 17}, {36, 44, 42}, {{78, 106}, {59, 149}, {53, 138}}, 0x20, 3},
            {{0, 0, 30, 4}, {0, 22, 2}, {25, 47, 27}, {{88, 104}, {78, 106}, {69, 152}}, 0x20, 3},
            {{0, 14, 13, 15}, {9, 8, 10}, {34, 33, 35}, {{78, 102}, {85, 104}, {84, 138}}, 0x20, 3},
            {{0, 0, 3, 15}, {0, 1, 10}, {25, 26, 35}, {{88, 104}, {85, 142}, {84, 138}}, 0x20, 3},
            {{0, 14, 31, 32}, {9, 23, 24}, {34, 48, 49}, {{78, 102}, {69, 141}, {49, 145}}, 0x20, 3},
            {{0, 28, 12, 32}, {20, 7, 24}, {45, 32, 49}, {{52, 100}, {67, 103}, {49, 145}}, 0x20, 3},
            {{0, 32, 12, 14}, {24, 7, 9}, {49, 32, 34}, {{49, 145}, {67, 103}, {78, 102}}, 0x20, 3},
            {{0, 29, 4, 30}, {21, 2, 22}, {46, 27, 47}, {{59, 149}, {69, 152}, {78, 106}}, 0x20, 3},
            {{0, 4, 3, 0}, {2, 1, 0}, {27, 26, 25}, {{69, 152}, {85, 142}, {88, 104}}, 0x20, 3},
            {{0, 22, 5, 18}, {16, 3, 13}, {41, 28, 38}, {{88, 104}, {85, 104}, {84, 138}}, 0x20, 3},
            {{0, 16, 25, 27}, {11, 18, 19}, {36, 43, 44}, {{78, 106}, {69, 152}, {59, 149}}, 0x20, 3},
            {{0, 24, 11, 16}, {17, 6, 11}, {42, 31, 36}, {{53, 138}, {76, 98}, {78, 106}}, 0x20, 3},
            {{0, 30, 11, 24}, {22, 6, 17}, {47, 31, 42}, {{78, 106}, {76, 98}, {53, 138}}, 0x20, 3},
            {{0, 25, 16, 22}, {18, 11, 16}, {43, 36, 41}, {{69, 152}, {78, 106}, {88, 104}}, 0x20, 3},
            {{0, 18, 5, 17}, {13, 3, 12}, {38, 28, 37}, {{84, 138}, {85, 104}, {78, 102}}, 0x20, 3},
            {{0, 15, 13, 0}, {10, 8, 0}, {35, 33, 25}, {{84, 138}, {85, 104}, {88, 104}}, 0x20, 3},
            {{0, 18, 8, 22}, {13, 4, 16}, {38, 29, 41}, {{84, 138}, {85, 142}, {88, 104}}, 0x20, 3},
            {{0, 20, 19, 17}, {15, 14, 12}, {40, 39, 37}, {{49, 145}, {69, 141}, {78, 102}}, 0x20, 3},
            {{0, 28, 20, 10}, {20, 15, 5}, {45, 40, 30}, {{52, 100}, {49, 145}, {67, 103}}, 0x20, 3},
            {{0, 17, 10, 20}, {12, 5, 15}, {37, 30, 40}, {{78, 102}, {67, 103}, {49, 145}}, 0x20, 3},
            {{0, 17, 19, 18}, {12, 14, 13}, {37, 39, 38}, {{78, 102}, {69, 141}, {84, 138}}, 0x20, 3},
            {{0, 15, 31, 14}, {10, 23, 9}, {35, 48, 34}, {{84, 138}, {69, 141}, {78, 102}}, 0x20, 3},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 25053, 0}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 72, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 12,
            .prim_count = {[8] = 22},
            .bbox = {
                {-3119, -2347, -1803, 0}, {3119, 2062, 3416, 0}, {-3119, -2347, -1803, 0},
                {3119, -2347, -1803, 0}, {-3119, -2347, 3416, 0}, {-3119, 2062, -1803, 0},
            },
        },
        .vertices = {
            {3119, 958, -375, 0}, {-1146, 1235, -1773, 0}, {-3119, 958, -375, 0},
            {1146, 1235, -1773, 0}, {-1885, 2062, 2963, 0}, {-2831, 1008, 1632, 0},
            {1885, 2062, 2963, 0}, {2831, 1008, 1632, 0}, {0, 1742, 3417, 0}, {0, 1353, -1269, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 10}, {
            {4483, -288, -1994, 0}, {-492, 1, -4890, 0}, {-4483, -288, -1994, 0},
            {492, 1, -4890, 0}, {-2412, -599, 4240, 0}, {-4327, -242, 2318, 0},
            {2412, -599, 4240, 0}, {4327, -242, 2318, 0}, {0, -794, 4851, 0}, {0, 197, -4911, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 10}, {
            {3736, -240, -1662, 0}, {-410, 1, -4075, 0}, {-3736, -240, -1662, 0},
            {410, 1, -4075, 0}, {-2010, -499, 3534, 0}, {-3606, -202, 1932, 0},
            {2010, -499, 3534, 0}, {3606, -202, 1932, 0}, {0, -662, 4042, 0}, {0, 165, -4093, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(8, 264), BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(5, 261),
            BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(1, 257), BAG2_COPY_OUT(9, 265),
            BAG2_COPY_OUT(3, 259), BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(7, 263),
            BAG2_COPY_OUT(6, 262),
        },
        .copy_in = {
            BAG2_COPY_IN(22, 10), BAG2_COPY_IN(0, 11), BAG2_COPY_IN(5, 12), BAG2_COPY_IN(14, 13),
            BAG2_COPY_IN(11, 14), BAG2_COPY_IN(30, 15), BAG2_COPY_IN(10, 16), BAG2_COPY_IN(16, 17),
            BAG2_COPY_IN(28, 18), BAG2_COPY_IN(17, 19), BAG2_COPY_IN(13, 20), BAG2_COPY_IN(12, 21),
        },
        .prims08 = {
            {{0, 12, 10, 2}, {3, 16, 74}, {28, 41, 84}, {{224, 196}, {232, 198}, {232, 181}}, 0x20, 3},
            {{0, 13, 21, 6}, {9, 7, 78}, {34, 32, 88}, {{217, 195}, {204, 196}, {216, 163}}, 0x20, 3},
            {{0, 7, 20, 13}, {79, 8, 9}, {89, 33, 34}, {{232, 176}, {224, 196}, {217, 195}}, 0x20, 3},
            {{0, 15, 11, 0}, {22, 0, 72}, {47, 25, 82}, {{215, 199}, {232, 198}, {232, 181}}, 0x20, 3},
            {{0, 9, 14, 15}, {81, 6, 22}, {91, 31, 47}, {{212, 178}, {209, 193}, {215, 199}}, 0x20, 3},
            {{0, 4, 16, 19}, {76, 5, 12}, {86, 30, 37}, {{216, 163}, {204, 196}, {217, 195}}, 0x20, 3},
            {{0, 19, 12, 5}, {12, 3, 77}, {37, 28, 87}, {{217, 195}, {224, 196}, {232, 176}}, 0x20, 3},
            {{0, 2, 10, 17}, {74, 16, 11}, {84, 41, 36}, {{232, 181}, {232, 198}, {215, 199}}, 0x20, 3},
            {{0, 17, 14, 9}, {11, 6, 81}, {36, 31, 91}, {{215, 199}, {209, 193}, {212, 178}}, 0x20, 3},
            {{0, 21, 18, 8}, {7, 66, 80}, {32, 45, 90}, {{204, 196}, {189, 208}, {190, 168}}, 0x20, 3},
            {{0, 16, 4, 8}, {5, 76, 80}, {30, 86, 90}, {{204, 196}, {216, 163}, {190, 168}}, 0x20, 3},
            {{0, 0, 11, 20}, {72, 0, 8}, {82, 25, 33}, {{232, 181}, {232, 198}, {224, 196}}, 0x20, 3},
            {{0, 15, 3, 9}, {22, 75, 81}, {47, 85, 91}, {{215, 199}, {218, 180}, {212, 178}}, 0x20, 3},
            {{0, 9, 1, 17}, {81, 73, 11}, {91, 83, 36}, {{212, 178}, {218, 180}, {215, 199}}, 0x20, 3},
            {{0, 8, 18, 16}, {80, 66, 5}, {90, 45, 30}, {{190, 168}, {189, 208}, {204, 196}}, 0x20, 3},
            {{0, 8, 6, 21}, {80, 78, 7}, {90, 88, 32}, {{190, 168}, {216, 163}, {204, 196}}, 0x20, 3},
            {{0, 6, 7, 13}, {78, 79, 9}, {88, 89, 34}, {{216, 163}, {232, 176}, {217, 195}}, 0x20, 3},
            {{0, 19, 5, 4}, {12, 77, 76}, {37, 87, 86}, {{217, 195}, {232, 176}, {216, 163}}, 0x20, 3},
            {{0, 2, 5, 12}, {74, 77, 3}, {84, 87, 28}, {{232, 181}, {232, 176}, {224, 196}}, 0x20, 3},
            {{0, 20, 7, 0}, {8, 79, 72}, {33, 89, 82}, {{224, 196}, {232, 176}, {232, 181}}, 0x20, 3},
            {{0, 0, 3, 15}, {72, 75, 22}, {82, 85, 47}, {{232, 181}, {218, 180}, {215, 199}}, 0x20, 3},
            {{0, 17, 1, 2}, {11, 73, 74}, {36, 83, 84}, {{215, 199}, {218, 180}, {232, 181}}, 0x20, 3},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4069, 118}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 92, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 8,
            .prim_count = {[6] = 26, [7] = 2},
            .bbox = {
                {-1799, -9676, -2464, 0}, {2113, 1643, 2546, 0}, {-2102, -9676, -1898, 0},
                {1751, -9676, -2664, 0}, {-1143, -9676, 2920, 0}, {-2102, 1643, -1898, 0},
            },
        },
        .vertices = {
            {-1154, -8915, -953, 0}, {-147, -8392, 1914, 0}, {1951, -2443, 1283, 0},
            {2114, -2443, -846, 0}, {-1068, -3874, -2102, 0}, {1730, -9677, 634, 0},
            {-738, -8365, -1739, 0}, {-1799, -3231, -615, 0}, {861, -8367, -2018, 0},
            {770, -8392, 1932, 0}, {-1186, -9512, 294, 0}, {734, -2964, 2547, 0},
            {-1068, -3865, 1774, 0}, {1866, -8842, -1072, 0}, {743, -3832, -2464, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 15}, {
            {-4590, -486, -1689, 0}, {-2071, -529, 4426, 0}, {4502, 106, 1970, 0},
            {4526, 278, -1897, 0}, {-3129, -32, -3790, 0}, {4547, -309, 1842, 0},
            {-2766, -540, -4027, 0}, {-4910, -165, -146, 0}, {1337, -417, -4711, 0},
            {2630, -473, 4125, 0}, {-4690, -518, 1378, 0}, {1236, -43, 4757, 0},
            {-3586, -127, 3359, 0}, {4322, -179, -2333, 0}, {1854, 155, -4549, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {-3825, -405, -1407, 0}, {-1726, -441, 3689, 0}, {3789, -258, 1535, 0},
            {1114, -347, -3926, 0}, {2192, -394, 3438, 0}, {-3908, -432, 1148, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(1, 513), BAG2_COPY_OUT(10, 522), BAG2_COPY_OUT(0, 512),
            BAG2_COPY_OUT(6, 518), BAG2_COPY_OUT(8, 520), BAG2_COPY_OUT(13, 525),
            BAG2_COPY_OUT(5, 517), BAG2_COPY_OUT(9, 521),
        },
        .copy_in = {
            BAG2_COPY_IN(15, 15), BAG2_COPY_IN(33, 16), BAG2_COPY_IN(34, 17), BAG2_COPY_IN(2, 18),
            BAG2_COPY_IN(7, 19), BAG2_COPY_IN(1, 20), BAG2_COPY_IN(31, 21), BAG2_COPY_IN(3, 22),
        },
        .prims06 = {
            {{0, 14, 8, 13}, {106, 100, 105}, {0, 0}},
            {{0, 1, 10, 12}, {93, 102, 104}, {0, 0}},
            {{0, 1, 11, 9}, {93, 103, 101}, {0, 0}},
            {{0, 17, 18, 7}, {71, 51, 99}, {0, 0}},
            {{0, 9, 11, 2}, {101, 103, 94}, {0, 0}},
            {{0, 2, 15, 22}, {94, 10, 52}, {0, 0}},
            {{0, 13, 3, 14}, {105, 95, 106}, {0, 0}},
            {{0, 3, 22, 20}, {95, 52, 50}, {0, 0}},
            {{0, 12, 11, 1}, {104, 103, 93}, {0, 0}},
            {{0, 7, 4, 17}, {99, 96, 71}, {0, 0}},
            {{0, 11, 21, 15}, {103, 68, 10}, {0, 0}},
            {{0, 0, 6, 4}, {92, 98, 96}, {0, 0}},
            {{0, 10, 7, 12}, {102, 99, 104}, {0, 0}},
            {{0, 2, 5, 9}, {94, 97, 101}, {0, 0}},
            {{0, 19, 17, 4}, {55, 71, 96}, {0, 0}},
            {{0, 20, 19, 14}, {50, 55, 106}, {0, 0}},
            {{0, 14, 3, 20}, {106, 95, 50}, {0, 0}},
            {{0, 12, 16, 21}, {104, 70, 68}, {0, 0}},
            {{0, 16, 12, 7}, {70, 104, 99}, {0, 0}},
            {{0, 4, 14, 19}, {96, 106, 55}, {0, 0}},
            {{0, 7, 18, 16}, {99, 51, 70}, {0, 0}},
            {{0, 4, 7, 0}, {96, 99, 92}, {0, 0}},
            {{0, 21, 11, 12}, {68, 103, 104}, {0, 0}},
            {{0, 7, 10, 0}, {99, 102, 92}, {0, 0}},
            {{0, 15, 2, 11}, {10, 94, 103}, {0, 0}},
            {{0, 22, 3, 2}, {52, 95, 94}, {0, 0}},
        },
        .prims07 = {
            {{13, 5, 2, 3}, {95, 94, 97, 105}},
            {{6, 8, 14, 4}, {96, 106, 100, 98}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1940, -405, 1}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 15, .normal_base = 113, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 8,
            .prim_count = {[6] = 26, [7] = 2},
            .bbox = {
                {-1799, -9676, -2546, 0}, {2113, 1643, 2464, 0}, {-2102, -9676, 1898, 0},
                {-1143, -9676, -2920, 0}, {1751, -9676, 2664, 0}, {-2102, 1643, 1898, 0},
            },
        },
        .vertices = {
            {-1154, -8915, 953, 0}, {-147, -8392, -1914, 0}, {1951, -2443, -1283, 0},
            {2114, -2443, 846, 0}, {-1068, -3874, 2102, 0}, {1730, -9677, -634, 0},
            {-738, -8365, 1739, 0}, {-1799, -3231, 615, 0}, {861, -8367, 2018, 0},
            {770, -8392, -1932, 0}, {-1186, -9512, -294, 0}, {734, -2964, -2547, 0},
            {-1068, -3865, -1774, 0}, {1866, -8842, 1072, 0}, {743, -3832, 2464, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 15}, {
            {-4590, -486, 1689, 0}, {-2071, -529, -4426, 0}, {4502, 106, -1970, 0},
            {4526, 278, 1897, 0}, {-3129, -32, 3790, 0}, {4547, -309, -1842, 0},
            {-2766, -540, 4027, 0}, {-4910, -165, 146, 0}, {1337, -417, 4711, 0},
            {2630, -473, -4125, 0}, {-4690, -518, -1378, 0}, {1236, -43, -4757, 0},
            {-3586, -127, -3359, 0}, {4322, -179, 2333, 0}, {1854, 155, 4549, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {-3825, -405, 1407, 0}, {-1726, -441, -3689, 0}, {3789, -258, -1535, 0},
            {1114, -347, 3926, 0}, {2192, -394, -3438, 0}, {-3908, -432, -1148, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(9, 777), BAG2_COPY_OUT(5, 773), BAG2_COPY_OUT(13, 781),
            BAG2_COPY_OUT(8, 776), BAG2_COPY_OUT(6, 774), BAG2_COPY_OUT(0, 768),
            BAG2_COPY_OUT(10, 778), BAG2_COPY_OUT(1, 769),
        },
        .copy_in = {
            BAG2_COPY_IN(18, 15), BAG2_COPY_IN(6, 16), BAG2_COPY_IN(21, 17), BAG2_COPY_IN(23, 18),
            BAG2_COPY_IN(9, 19), BAG2_COPY_IN(26, 20), BAG2_COPY_IN(19, 21), BAG2_COPY_IN(8, 22),
        },
        .prims06 = {
            {{0, 13, 8, 14}, {126, 121, 127}, {0, 0}},
            {{0, 12, 10, 1}, {125, 123, 114}, {0, 0}},
            {{0, 9, 11, 1}, {122, 124, 114}, {0, 0}},
            {{0, 7, 18, 17}, {120, 61, 60}, {0, 0}},
            {{0, 2, 11, 9}, {115, 124, 122}, {0, 0}},
            {{0, 22, 15, 2}, {56, 13, 115}, {0, 0}},
            {{0, 14, 3, 13}, {127, 116, 126}, {0, 0}},
            {{0, 20, 22, 3}, {64, 56, 116}, {0, 0}},
            {{0, 1, 11, 12}, {114, 124, 125}, {0, 0}},
            {{0, 17, 4, 7}, {60, 117, 120}, {0, 0}},
            {{0, 15, 21, 11}, {13, 58, 124}, {0, 0}},
            {{0, 4, 6, 0}, {117, 119, 113}, {0, 0}},
            {{0, 12, 7, 10}, {125, 120, 123}, {0, 0}},
            {{0, 9, 5, 2}, {122, 118, 115}, {0, 0}},
            {{0, 4, 17, 19}, {117, 60, 57}, {0, 0}},
            {{0, 14, 19, 20}, {127, 57, 64}, {0, 0}},
            {{0, 20, 3, 14}, {64, 116, 127}, {0, 0}},
            {{0, 21, 16, 12}, {58, 54, 125}, {0, 0}},
            {{0, 7, 12, 16}, {120, 125, 54}, {0, 0}},
            {{0, 19, 14, 4}, {57, 127, 117}, {0, 0}},
            {{0, 16, 18, 7}, {54, 61, 120}, {0, 0}},
            {{0, 0, 7, 4}, {113, 120, 117}, {0, 0}},
            {{0, 12, 11, 21}, {125, 124, 58}, {0, 0}},
            {{0, 0, 10, 7}, {113, 123, 120}, {0, 0}},
            {{0, 11, 2, 15}, {124, 115, 13}, {0, 0}},
            {{0, 2, 3, 22}, {115, 116, 56}, {0, 0}},
        },
        .prims07 = {
            {{13, 3, 2, 5}, {118, 115, 116, 126}},
            {{6, 4, 14, 8}, {121, 127, 117, 119}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1940, -405, 1}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 27, .normal_base = 134, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 8,
            .prim_count = {[6] = 10, [8] = 27, [9] = 8},
            .bbox = {
                {-2349, -12033, -2149, 0}, {3047, 1271, 3063, 0}, {-2638, -12033, -1910, 0},
                {2762, -12033, -2442, 0}, {-2134, -12033, 3209, 0}, {-2638, 1271, -1910, 0},
            },
        },
        .vertices = {
            {1157, -6733, 2267, 0}, {-828, -6494, 2372, 0}, {-1811, -6578, 1375, 0},
            {-787, -10073, 3064, 0}, {1314, -9438, -2080, 0}, {1124, -10249, 2889, 0},
            {588, 399, -2149, 0}, {-2349, -11609, 1029, 0}, {-2049, -11831, -446, 0},
            {-392, -4069, -1988, 0}, {-1604, -4183, -692, 0}, {2267, -6733, 1256, 0},
            {-461, -1710, -1737, 0}, {567, -1710, -1750, 0}, {-1760, -6992, -469, 0},
            {-1967, -10483, 2463, 0}, {3047, -12033, 451, 0}, {2079, -7507, -304, 0},
            {765, -4060, -2031, 0}, {1895, -3324, -905, 0}, {2142, -2280, 1238, 0},
            {-1889, -3488, 1126, 0}, {-497, 404, -2122, 0}, {-922, -9438, -2008, 0},
            {2236, -11055, 2359, 0}, {1097, -1891, 2614, 0}, {-1070, -2420, 2670, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 17}, {
            {2050, 407, 4449, 0}, {-2030, 486, 4450, 0}, {-4684, 367, 1444, 0},
            {-1034, 878, 4724, 0}, {1509, 823, 4605, 0}, {-4895, 429, -118, 0},
            {-4544, 262, -1855, 0}, {-4278, 211, -2411, 0}, {4523, 399, 1881, 0},
            {-4629, 218, -1639, 0}, {-3799, 818, 3009, 0}, {4839, 631, -587, 0},
            {4827, 548, 748, 0}, {-4884, 241, 501, 0}, {3586, 698, 3288, 0}, {2718, 512, 4063, 0},
            {-2653, 621, 4091, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 17}, {
            {1709, 339, 3707, 0}, {-1691, 405, 3709, 0}, {-3903, 306, 1203, 0},
            {-862, 732, 3937, 0}, {1257, 686, 3838, 0}, {-4079, 358, -98, 0},
            {-3787, 219, -1546, 0}, {-3565, 176, -2009, 0}, {3769, 333, 1568, 0},
            {-3857, 181, -1366, 0}, {-3166, 682, 2508, 0}, {4033, 526, -489, 0},
            {4023, 457, 623, 0}, {-4070, 201, 418, 0}, {2988, 582, 2740, 0}, {2265, 426, 3386, 0},
            {-2211, 518, 3409, 0},
        } },
        .group2 = { {{191, 191, 183, 0}, 16}, {
            {3214, 384, -3699, 0}, {2308, -106, -4339, 0}, {-4544, 262, -1855, 0},
            {-2507, 254, -4220, 0}, {-4278, 211, -2411, 0}, {4523, 399, 1881, 0},
            {-2628, -55, -4153, 0}, {1861, -58, -4549, 0}, {-4629, 218, -1639, 0},
            {4839, 631, -587, 0}, {4476, 334, -2004, 0}, {2509, 363, -4211, 0},
            {4363, 264, -2248, 0}, {4827, 548, 748, 0}, {-2573, -17, -4188, 0},
            {-3071, 248, -3830, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 16}, {
            {2678, 320, -3082, 0}, {1923, -88, -3615, 0}, {-3787, 219, -1546, 0},
            {-2089, 212, -3517, 0}, {-3565, 176, -2009, 0}, {3769, 333, 1568, 0},
            {-2190, -46, -3461, 0}, {1551, -48, -3791, 0}, {-3857, 181, -1366, 0},
            {4033, 526, -489, 0}, {3730, 278, -1670, 0}, {2091, 303, -3509, 0},
            {3636, 220, -1873, 0}, {4023, 457, 623, 0}, {-2144, -14, -3490, 0},
            {-2559, 207, -3191, 0},
        } },
        .group4 = { {{191, 191, 183, 0}, 8}, {
            {2308, -106, -4339, 0}, {-4278, 211, -2411, 0}, {-2628, -55, -4153, 0},
            {4827, 548, 748, 0}, {-4884, 241, 501, 0}, {-2573, -17, -4188, 0}, {2718, 512, 4063, 0},
            {-2653, 621, 4091, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 1028), BAG2_COPY_OUT(16, 1040), BAG2_COPY_OUT(24, 1048),
            BAG2_COPY_OUT(5, 1029), BAG2_COPY_OUT(3, 1027), BAG2_COPY_OUT(15, 1039),
            BAG2_COPY_OUT(7, 1031), BAG2_COPY_OUT(8, 1032), BAG2_COPY_OUT(23, 1047),
        },
        .copy_in = {
            BAG2_COPY_IN(768, 27), BAG2_COPY_IN(777, 28), BAG2_COPY_IN(769, 29),
            BAG2_COPY_IN(776, 30), BAG2_COPY_IN(778, 31), BAG2_COPY_IN(773, 32),
            BAG2_COPY_IN(774, 33), BAG2_COPY_IN(781, 34),
        },
        .prims06 = {
            {{0, 28, 6, 32}, {122, 200, 118}, {0, 0}},
            {{0, 34, 20, 25}, {126, 203, 206}, {0, 0}},
            {{0, 31, 22, 29}, {123, 205, 114}, {0, 0}},
            {{0, 25, 30, 34}, {206, 121, 126}, {0, 0}},
            {{0, 31, 27, 21}, {123, 113, 204}, {0, 0}},
            {{0, 27, 33, 26}, {113, 119, 207}, {0, 0}},
            {{0, 12, 22, 31}, {202, 205, 123}, {0, 0}},
            {{0, 20, 34, 32}, {203, 126, 118}, {0, 0}},
            {{0, 21, 10, 31}, {204, 201, 123}, {0, 0}},
            {{0, 26, 33, 30}, {207, 119, 121}, {0, 0}},
        },
        .prims08 = {
            {{0, 24, 5, 0}, {148, 138, 134}, {165, 155, 151}, {{9, 155}, {15, 151}, {13, 132}}, 0x20, 2},
            {{0, 15, 2, 1}, {144, 136, 135}, {161, 153, 152}, {{28, 152}, {33, 131}, {25, 131}}, 0x20, 2},
            {{0, 1, 3, 15}, {135, 137, 144}, {152, 154, 161}, {{25, 131}, {23, 150}, {28, 152}}, 0x20, 2},
            {{0, 32, 13, 18}, {118, 175, 179}, {130, 191, 195}, {{29, 99}, {20, 108}, {21, 120}}, 0x20, 2},
            {{0, 18, 19, 32}, {179, 180, 118}, {195, 196, 130}, {{21, 120}, {31, 116}, {29, 99}}, 0x20, 2},
            {{0, 32, 6, 13}, {118, 169, 175}, {130, 185, 191}, {{29, 99}, {20, 97}, {20, 108}}, 0x20, 2},
            {{0, 24, 11, 16}, {148, 142, 145}, {165, 159, 162}, {{9, 155}, {4, 132}, {0, 161}}, 0x20, 2},
            {{0, 0, 11, 24}, {134, 142, 148}, {151, 159, 165}, {{13, 132}, {4, 132}, {9, 155}}, 0x20, 2},
            {{0, 26, 21, 27}, {150, 147, 113}, {167, 164, 128}, {{26, 109}, {35, 115}, {38, 92}}, 0x20, 2},
            {{0, 9, 10, 14}, {171, 172, 176}, {187, 188, 192}, {{15, 120}, {5, 120}, {3, 135}}, 0x20, 2},
            {{0, 25, 20, 11}, {149, 146, 142}, {166, 163, 159}, {{13, 106}, {2, 108}, {4, 132}}, 0x20, 2},
            {{0, 17, 19, 18}, {178, 180, 179}, {194, 196, 195}, {{35, 138}, {31, 116}, {21, 120}}, 0x20, 2},
            {{0, 11, 0, 25}, {142, 134, 149}, {159, 151, 166}, {{4, 132}, {13, 132}, {13, 106}}, 0x20, 2},
            {{0, 18, 4, 17}, {179, 168, 178}, {195, 184, 194}, {{21, 120}, {24, 148}, {35, 138}}, 0x20, 2},
            {{0, 23, 14, 8}, {183, 176, 170}, {199, 192, 186}, {{12, 148}, {3, 135}, {2, 160}}, 0x20, 2},
            {{0, 10, 12, 31}, {172, 174, 123}, {188, 190, 133}, {{5, 120}, {14, 108}, {4, 98}}, 0x20, 2},
            {{0, 10, 21, 14}, {141, 147, 143}, {158, 164, 160}, {{46, 119}, {35, 115}, {43, 134}}, 0x20, 2},
            {{0, 10, 9, 12}, {172, 171, 174}, {188, 187, 190}, {{5, 120}, {15, 120}, {14, 108}}, 0x20, 2},
            {{0, 2, 14, 21}, {136, 143, 147}, {153, 160, 164}, {{33, 131}, {43, 134}, {35, 115}}, 0x20, 2},
            {{0, 14, 2, 7}, {143, 136, 139}, {160, 153, 156}, {{43, 134}, {33, 131}, {34, 159}}, 0x20, 2},
            {{0, 15, 7, 2}, {144, 139, 136}, {161, 156, 153}, {{28, 152}, {34, 159}, {33, 131}}, 0x20, 2},
            {{0, 17, 4, 16}, {178, 168, 177}, {194, 184, 193}, {{35, 138}, {24, 148}, {40, 161}}, 0x20, 2},
            {{0, 8, 14, 7}, {140, 143, 139}, {157, 160, 156}, {{41, 160}, {43, 134}, {34, 159}}, 0x20, 2},
            {{0, 11, 17, 16}, {173, 178, 177}, {189, 194, 193}, {{46, 134}, {35, 138}, {40, 161}}, 0x20, 2},
            {{0, 30, 25, 26}, {121, 149, 150}, {131, 166, 167}, {{15, 89}, {13, 106}, {26, 109}}, 0x20, 2},
            {{0, 32, 19, 20}, {118, 180, 181}, {130, 196, 197}, {{29, 99}, {31, 116}, {46, 111}}, 0x20, 2},
            {{0, 14, 23, 9}, {176, 183, 171}, {192, 199, 187}, {{3, 135}, {12, 148}, {15, 120}}, 0x20, 2},
        },
        .prims09 = {
            {{1, 26, 25, 0}, {134, 149, 150, 135}, {151, 166, 167, 152}, {{13, 132}, {13, 106}, {26, 109}, {25, 131}}, 0x20, 2, {0, 0}},
            {{13, 12, 9, 18}, {179, 171, 174, 175}, {195, 187, 190, 191}, {{21, 120}, {15, 120}, {14, 108}, {20, 108}}, 0x20, 2, {0, 0}},
            {{11, 20, 19, 17}, {178, 180, 181, 173}, {194, 196, 197, 189}, {{35, 138}, {31, 116}, {46, 111}, {46, 134}}, 0x20, 2, {0, 0}},
            {{29, 22, 6, 28}, {122, 169, 182, 114}, {132, 185, 198, 129}, {{20, 92}, {20, 97}, {15, 97}, {15, 92}}, 0x20, 2, {0, 0}},
            {{9, 23, 4, 18}, {179, 168, 183, 171}, {195, 184, 199, 187}, {{21, 120}, {24, 148}, {12, 148}, {15, 120}}, 0x20, 2, {0, 0}},
            {{13, 6, 22, 12}, {174, 182, 169, 175}, {190, 198, 185, 191}, {{14, 108}, {15, 97}, {20, 97}, {20, 108}}, 0x20, 2, {0, 0}},
            {{2, 21, 26, 1}, {135, 150, 147, 136}, {152, 167, 164, 153}, {{25, 131}, {26, 109}, {35, 115}, {33, 131}}, 0x20, 2, {0, 0}},
            {{5, 3, 1, 0}, {134, 135, 137, 138}, {151, 152, 154, 155}, {{13, 132}, {25, 131}, {23, 150}, {15, 151}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {237, -9636, 121}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 208, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 9,
            .prim_count = {[0] = 4, [1] = 4, [4] = 33, [5] = 10},
            .bbox = {
                {-2652, -3267, -7042, 0}, {2954, 2305, 2719, 0}, {-2923, -3267, 2580, 0},
                {-2447, -3267, -7109, 0}, {2606, -3267, 2852, 0}, {-2923, 2305, 2580, 0},
            },
        },
        .vertices = {
            {-2555, -3268, 825, 0}, {1575, -215, -5768, 0}, {-1651, -2691, -1286, 0},
            {-2328, -3268, -5362, 0}, {-2007, -1434, 2070, 0}, {1746, -1555, -6477, 0},
            {2334, -2749, -723, 0}, {-2557, -1538, 821, 0}, {-1007, -1515, -7038, 0},
            {2941, -3268, -4383, 0}, {1659, -3268, 2078, 0}, {1788, -3268, -6474, 0},
            {-1088, -3268, -7043, 0}, {-87, -3268, 2701, 0}, {-90, -1510, 2720, 0},
            {-2001, -3268, 2071, 0}, {2954, -1698, -4222, 0}, {2606, -1773, -666, 0},
            {1660, -1637, 2072, 0}, {-2624, -3268, -3513, 0}, {2849, -3268, -2364, 0},
            {-1855, -3268, -693, 0}, {2366, -3268, 261, 0}, {-2091, -1601, -5184, 0},
            {-1904, -1642, -1206, 0}, {-1066, 38, -6211, 0}, {-1495, 373, -3330, 0},
            {1365, 373, -3414, 0}, {-2389, -1773, -3195, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 29}, {
            {-4503, -1903, -515, 0}, {2731, 3394, -2275, 0}, {-3052, -3777, -762, 0},
            {-4548, 690, -1731, 0}, {-3136, 42, 3784, 0}, {2902, 1153, -3795, 0},
            {2105, -4422, -414, 0}, {-4897, -341, 240, 0}, {-1959, 1213, -4342, 0},
            {4268, -2233, -979, 0}, {3071, -2368, 3020, 0}, {2572, -2323, -3485, 0},
            {-1662, -2342, -3989, 0}, {57, -2385, 4297, 0}, {165, 242, 4906, 0},
            {-2904, -2411, 3148, 0}, {4658, 1420, -667, 0}, {4890, -14, 500, 0}, {3567, 3, 3382, 0},
            {-3378, -3344, 1252, 0}, {3792, -2941, 1065, 0}, {-1986, -3706, -2546, 0},
            {3367, -3547, -489, 0}, {-4503, 1338, -1447, 0}, {-4838, -760, -419, 0},
            {-1789, 3916, -2372, 0}, {-3260, 2946, -2202, 0}, {3116, 3339, -1818, 0},
            {-4903, 226, 254, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 7}, {
            {-3136, 42, 3784, 0}, {-4897, -341, 240, 0}, {165, 242, 4906, 0}, {4890, -14, 500, 0},
            {3567, 3, 3382, 0}, {-3260, 2946, -2202, 0}, {3116, 3339, -1818, 0},
        } },
        .group2 = { {{185, 112, 60, 0}, 5}, {
            {0, -4915, 0, 0}, {518, -4317, -2293, 0}, {-293, -4704, 1395, 0},
            {420, -3582, -3339, 0}, {-258, -4723, 1336, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1028, 29), BAG2_COPY_IN(1047, 30), BAG2_COPY_IN(1048, 31),
            BAG2_COPY_IN(1039, 32), BAG2_COPY_IN(1027, 33), BAG2_COPY_IN(1031, 34),
            BAG2_COPY_IN(1032, 35), BAG2_COPY_IN(1040, 36), BAG2_COPY_IN(1029, 37),
        },
        .prims00 = {
            {{0, 21, 22, 6}, 245, {0, 0}},
            {{0, 6, 20, 19}, 246, {0, 0}},
            {{0, 6, 2, 21}, 247, {0, 0}},
            {{0, 19, 2, 6}, 248, {0, 0}},
        },
        .prims01 = {
            {{21, 0, 10, 22}, 244, {0, 0}},
            {{15, 13, 10, 0}, 244, {0, 0}},
            {{3, 19, 20, 9}, 244, {0, 0}},
            {{11, 12, 3, 9}, 244, {0, 0}},
        },
        .prims04 = {
            {{0, 7, 34, 32}, {238, 156, 161}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 36, 17, 18}, {193, 240, 241}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 24, 2, 19}, {232, 210, 227}, {0, 0}, {{55, 197}, {54, 208}, {34, 215}}, 0x00, 5},
            {{0, 25, 26, 23}, {233, 234, 231}, {0, 0}, {{16, 183}, {39, 175}, {18, 196}}, 0x00, 5},
            {{0, 21, 2, 24}, {229, 210, 232}, {0, 0}, {{60, 215}, {54, 208}, {55, 197}}, 0x00, 5},
            {{0, 35, 34, 7}, {186, 156, 238}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 18, 31, 36}, {241, 165, 193}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 36, 29, 27}, {193, 184, 243}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 31, 18, 37}, {165, 241, 155}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 35, 24, 28}, {186, 232, 236}, {0, 0}, {{52, 179}, {55, 197}, {37, 198}}, 0x00, 5},
            {{0, 18, 14, 37}, {241, 239, 155}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 33, 4, 32}, {154, 237, 161}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 25, 1, 27}, {233, 209, 235}, {0, 0}, {{14, 183}, {16, 183}, {32, 174}}, 0x00, 5},
            {{0, 26, 30, 35}, {242, 199, 186}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 14, 4, 33}, {239, 237, 154}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 32, 4, 7}, {161, 237, 238}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 27, 17, 36}, {243, 240, 193}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 7, 24, 35}, {215, 232, 186}, {0, 0}, {{75, 196}, {55, 197}, {52, 179}}, 0x00, 5},
            {{0, 37, 14, 33}, {155, 239, 154}, {0, 0}, {{32, 159}, {25, 160}, {28, 157}}, 0x00, 2},
            {{0, 27, 26, 25}, {235, 234, 233}, {0, 0}, {{32, 174}, {39, 175}, {16, 183}}, 0x00, 5},
            {{0, 1, 16, 27}, {209, 224, 235}, {0, 0}, {{16, 183}, {22, 197}, {31, 174}}, 0x00, 5},
            {{0, 27, 16, 17}, {235, 224, 225}, {0, 0}, {{31, 174}, {22, 197}, {55, 198}}, 0x00, 5},
            {{0, 16, 9, 20}, {224, 217, 228}, {0, 0}, {{22, 197}, {20, 215}, {39, 215}}, 0x00, 5},
            {{0, 24, 7, 0}, {232, 215, 208}, {0, 0}, {{55, 197}, {75, 196}, {75, 215}}, 0x00, 5},
            {{0, 1, 5, 16}, {209, 213, 224}, {0, 0}, {{16, 183}, {4, 195}, {22, 197}}, 0x00, 5},
            {{0, 23, 8, 25}, {231, 216, 233}, {0, 0}, {{18, 196}, {4, 195}, {16, 183}}, 0x00, 5},
            {{0, 20, 6, 17}, {228, 214, 225}, {0, 0}, {{39, 215}, {55, 209}, {55, 198}}, 0x00, 5},
            {{0, 17, 16, 20}, {225, 224, 228}, {0, 0}, {{55, 198}, {22, 197}, {39, 215}}, 0x00, 5},
            {{0, 17, 6, 22}, {225, 214, 230}, {0, 0}, {{55, 198}, {55, 209}, {64, 215}}, 0x00, 5},
            {{0, 19, 28, 24}, {227, 236, 232}, {0, 0}, {{34, 215}, {37, 198}, {55, 197}}, 0x00, 5},
            {{0, 23, 26, 35}, {231, 234, 186}, {0, 0}, {{18, 196}, {39, 175}, {52, 179}}, 0x00, 5},
            {{0, 35, 28, 23}, {186, 236, 231}, {0, 0}, {{52, 179}, {37, 198}, {18, 196}}, 0x00, 5},
            {{0, 0, 21, 24}, {208, 229, 232}, {0, 0}, {{75, 215}, {60, 215}, {55, 197}}, 0x00, 5},
        },
        .prims05 = {
            {{5, 8, 12, 11}, {219, 220, 216, 213}, {{4, 215}, {1, 215}, {1, 195}, {4, 195}}, 0x00, 5, {0, 0}},
            {{3, 12, 8, 23}, {231, 216, 220, 211}, {{18, 196}, {4, 195}, {4, 215}, {17, 215}}, 0x00, 5, {0, 0}},
            {{13, 15, 4, 14}, {222, 212, 223, 221}, {{90, 195}, {86, 194}, {86, 215}, {90, 215}}, 0x00, 5, {0, 0}},
            {{10, 13, 14, 18}, {226, 222, 221, 218}, {{82, 197}, {90, 195}, {90, 215}, {82, 215}}, 0x00, 5, {0, 0}},
            {{0, 7, 4, 15}, {223, 212, 215, 208}, {{86, 215}, {86, 194}, {75, 196}, {75, 215}}, 0x00, 5, {0, 0}},
            {{1, 25, 8, 5}, {213, 216, 233, 209}, {{1, 195}, {4, 195}, {16, 183}, {14, 183}}, 0x00, 5, {0, 0}},
            {{29, 30, 26, 27}, {243, 242, 199, 184}, {{31, 159}, {23, 158}, {24, 153}, {30, 153}}, 0x00, 2, {0, 0}},
            {{22, 10, 18, 17}, {225, 226, 218, 230}, {{55, 198}, {82, 197}, {82, 215}, {64, 215}}, 0x00, 5, {0, 0}},
            {{9, 16, 5, 11}, {219, 213, 224, 217}, {{2, 215}, {2, 196}, {22, 197}, {20, 215}}, 0x00, 5, {0, 0}},
            {{19, 3, 23, 28}, {236, 231, 211, 227}, {{37, 198}, {18, 196}, {17, 215}, {34, 215}}, 0x00, 5, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {303, -11744, 740}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 27, .normal_base = 249, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 8,
            .prim_count = {[6] = 10, [8] = 27, [9] = 8},
            .bbox = {
                {-2349, -12033, -3063, 0}, {3047, 1271, 2149, 0}, {-2638, -12033, 1910, 0},
                {-2134, -12033, -3209, 0}, {2762, -12033, 2442, 0}, {-2638, 1271, 1910, 0},
            },
        },
        .vertices = {
            {1157, -6733, -2267, 0}, {-828, -6494, -2372, 0}, {-1811, -6578, -1375, 0},
            {-787, -10073, -3064, 0}, {1314, -9438, 2080, 0}, {1124, -10249, -2889, 0},
            {588, 399, 2149, 0}, {-2349, -11609, -1029, 0}, {-2049, -11831, 446, 0},
            {-392, -4069, 1988, 0}, {-1604, -4183, 692, 0}, {2267, -6733, -1256, 0},
            {-461, -1710, 1737, 0}, {567, -1710, 1750, 0}, {-1760, -6992, 469, 0},
            {-1967, -10483, -2463, 0}, {3047, -12033, -451, 0}, {2079, -7507, 304, 0},
            {765, -4060, 2031, 0}, {1895, -3324, 905, 0}, {2142, -2280, -1238, 0},
            {-1889, -3488, -1126, 0}, {-497, 404, 2122, 0}, {-922, -9438, 2008, 0},
            {2236, -11055, -2359, 0}, {1097, -1891, -2614, 0}, {-1070, -2420, -2670, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 17}, {
            {2050, 407, -4449, 0}, {-2030, 486, -4450, 0}, {-4684, 367, -1444, 0},
            {-1034, 878, -4724, 0}, {1509, 823, -4605, 0}, {-4895, 429, 118, 0},
            {-4544, 262, 1855, 0}, {-4278, 211, 2411, 0}, {4523, 399, -1881, 0},
            {-4629, 218, 1639, 0}, {-3799, 818, -3009, 0}, {4839, 631, 587, 0},
            {4827, 548, -748, 0}, {-4884, 241, -501, 0}, {3586, 698, -3288, 0},
            {2718, 512, -4063, 0}, {-2653, 621, -4091, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 17}, {
            {1709, 339, -3707, 0}, {-1691, 405, -3709, 0}, {-3903, 306, -1203, 0},
            {-862, 732, -3937, 0}, {1257, 686, -3838, 0}, {-4079, 358, 98, 0},
            {-3787, 219, 1546, 0}, {-3565, 176, 2009, 0}, {3769, 333, -1568, 0},
            {-3857, 181, 1366, 0}, {-3166, 682, -2508, 0}, {4033, 526, 489, 0},
            {4023, 457, -623, 0}, {-4070, 201, -418, 0}, {2988, 582, -2740, 0},
            {2265, 426, -3386, 0}, {-2211, 518, -3409, 0},
        } },
        .group2 = { {{191, 191, 183, 0}, 16}, {
            {3214, 384, 3699, 0}, {2308, -106, 4339, 0}, {-4544, 262, 1855, 0},
            {-2507, 254, 4220, 0}, {-4278, 211, 2411, 0}, {4523, 399, -1881, 0},
            {-2628, -55, 4153, 0}, {1861, -58, 4549, 0}, {-4629, 218, 1639, 0}, {4839, 631, 587, 0},
            {4476, 334, 2004, 0}, {2509, 363, 4211, 0}, {4363, 264, 2248, 0}, {4827, 548, -748, 0},
            {-2573, -17, 4188, 0}, {-3071, 248, 3830, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 16}, {
            {2678, 320, 3082, 0}, {1923, -88, 3615, 0}, {-3787, 219, 1546, 0},
            {-2089, 212, 3517, 0}, {-3565, 176, 2009, 0}, {3769, 333, -1568, 0},
            {-2190, -46, 3461, 0}, {1551, -48, 3791, 0}, {-3857, 181, 1366, 0}, {4033, 526, 489, 0},
            {3730, 278, 1670, 0}, {2091, 303, 3509, 0}, {3636, 220, 1873, 0}, {4023, 457, -623, 0},
            {-2144, -14, 3490, 0}, {-2559, 207, 3191, 0},
        } },
        .group4 = { {{191, 191, 183, 0}, 8}, {
            {2308, -106, 4339, 0}, {-4278, 211, 2411, 0}, {-2628, -55, 4153, 0},
            {4827, 548, -748, 0}, {-4884, 241, -501, 0}, {-2573, -17, 4188, 0},
            {2718, 512, -4063, 0}, {-2653, 621, -4091, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(23, 1559), BAG2_COPY_OUT(8, 1544), BAG2_COPY_OUT(7, 1543),
            BAG2_COPY_OUT(15, 1551), BAG2_COPY_OUT(3, 1539), BAG2_COPY_OUT(5, 1541),
            BAG2_COPY_OUT(24, 1560), BAG2_COPY_OUT(16, 1552), BAG2_COPY_OUT(4, 1540),
        },
        .copy_in = {
            BAG2_COPY_IN(512, 27), BAG2_COPY_IN(521, 28), BAG2_COPY_IN(513, 29),
            BAG2_COPY_IN(520, 30), BAG2_COPY_IN(522, 31), BAG2_COPY_IN(517, 32),
            BAG2_COPY_IN(518, 33), BAG2_COPY_IN(525, 34),
        },
        .prims06 = {
            {{0, 32, 6, 28}, {97, 315, 101}, {0, 0}},
            {{0, 25, 20, 34}, {321, 318, 105}, {0, 0}},
            {{0, 29, 22, 31}, {93, 320, 102}, {0, 0}},
            {{0, 34, 30, 25}, {105, 100, 321}, {0, 0}},
            {{0, 21, 27, 31}, {319, 92, 102}, {0, 0}},
            {{0, 26, 33, 27}, {322, 98, 92}, {0, 0}},
            {{0, 31, 22, 12}, {102, 320, 317}, {0, 0}},
            {{0, 30, 33, 26}, {100, 98, 322}, {0, 0}},
            {{0, 32, 34, 20}, {97, 105, 318}, {0, 0}},
            {{0, 31, 10, 21}, {102, 316, 319}, {0, 0}},
        },
        .prims08 = {
            {{0, 0, 5, 24}, {249, 253, 263}, {266, 270, 280}, {{13, 132}, {15, 151}, {9, 155}}, 0x20, 2},
            {{0, 1, 2, 15}, {250, 251, 259}, {267, 268, 276}, {{25, 131}, {33, 131}, {28, 152}}, 0x20, 2},
            {{0, 15, 3, 1}, {259, 252, 250}, {276, 269, 267}, {{28, 152}, {23, 150}, {25, 131}}, 0x20, 2},
            {{0, 18, 13, 32}, {294, 290, 97}, {310, 306, 109}, {{20, 120}, {19, 108}, {28, 99}}, 0x20, 2},
            {{0, 32, 19, 18}, {97, 295, 294}, {109, 311, 310}, {{28, 99}, {30, 116}, {20, 120}}, 0x20, 2},
            {{0, 13, 6, 32}, {290, 284, 97}, {306, 300, 109}, {{19, 108}, {19, 97}, {28, 99}}, 0x20, 2},
            {{0, 16, 11, 24}, {260, 257, 263}, {277, 274, 280}, {{0, 161}, {4, 132}, {9, 155}}, 0x20, 2},
            {{0, 24, 11, 0}, {263, 257, 249}, {280, 274, 266}, {{9, 155}, {4, 132}, {13, 132}}, 0x20, 2},
            {{0, 27, 21, 26}, {92, 262, 265}, {107, 279, 282}, {{38, 92}, {35, 115}, {26, 109}}, 0x20, 2},
            {{0, 14, 10, 9}, {291, 287, 286}, {307, 303, 302}, {{2, 135}, {4, 121}, {14, 120}}, 0x20, 2},
            {{0, 11, 20, 25}, {257, 261, 264}, {274, 278, 281}, {{4, 132}, {2, 108}, {13, 106}}, 0x20, 2},
            {{0, 18, 19, 17}, {294, 295, 293}, {310, 311, 309}, {{20, 120}, {30, 116}, {34, 138}}, 0x20, 2},
            {{0, 25, 0, 11}, {264, 249, 257}, {281, 266, 274}, {{13, 106}, {13, 132}, {4, 132}}, 0x20, 2},
            {{0, 17, 4, 18}, {293, 283, 294}, {309, 299, 310}, {{34, 138}, {23, 148}, {20, 120}}, 0x20, 2},
            {{0, 8, 14, 23}, {285, 291, 298}, {301, 307, 314}, {{1, 160}, {2, 135}, {12, 148}}, 0x20, 2},
            {{0, 31, 12, 10}, {102, 289, 287}, {112, 305, 303}, {{2, 98}, {13, 108}, {4, 121}}, 0x20, 2},
            {{0, 14, 21, 10}, {258, 262, 256}, {275, 279, 273}, {{43, 134}, {35, 115}, {46, 119}}, 0x20, 2},
            {{0, 12, 9, 10}, {289, 286, 287}, {305, 302, 303}, {{13, 108}, {14, 120}, {4, 121}}, 0x20, 2},
            {{0, 21, 14, 2}, {262, 258, 251}, {279, 275, 268}, {{35, 115}, {43, 134}, {33, 131}}, 0x20, 2},
            {{0, 7, 2, 14}, {254, 251, 258}, {271, 268, 275}, {{34, 159}, {33, 131}, {43, 134}}, 0x20, 2},
            {{0, 2, 7, 15}, {251, 254, 259}, {268, 271, 276}, {{33, 131}, {34, 159}, {28, 152}}, 0x20, 2},
            {{0, 16, 4, 17}, {292, 283, 293}, {308, 299, 309}, {{40, 161}, {23, 148}, {34, 138}}, 0x20, 2},
            {{0, 7, 14, 8}, {254, 258, 255}, {271, 275, 272}, {{34, 159}, {43, 134}, {41, 160}}, 0x20, 2},
            {{0, 16, 17, 11}, {292, 293, 288}, {308, 309, 304}, {{40, 161}, {34, 138}, {46, 134}}, 0x20, 2},
            {{0, 20, 19, 32}, {296, 295, 97}, {312, 311, 109}, {{46, 111}, {30, 116}, {28, 99}}, 0x20, 2},
            {{0, 9, 23, 14}, {286, 298, 291}, {302, 314, 307}, {{14, 120}, {12, 148}, {2, 135}}, 0x20, 2},
            {{0, 26, 25, 30}, {265, 264, 100}, {282, 281, 110}, {{26, 109}, {13, 106}, {15, 89}}, 0x20, 2},
        },
        .prims09 = {
            {{1, 0, 25, 26}, {265, 264, 249, 250}, {282, 281, 266, 267}, {{26, 109}, {13, 106}, {13, 132}, {25, 131}}, 0x20, 2, {0, 0}},
            {{13, 18, 9, 12}, {289, 286, 294, 290}, {305, 302, 310, 306}, {{13, 108}, {14, 120}, {20, 120}, {19, 108}}, 0x20, 2, {0, 0}},
            {{11, 17, 19, 20}, {296, 295, 293, 288}, {312, 311, 309, 304}, {{46, 111}, {30, 116}, {34, 138}, {46, 134}}, 0x20, 2, {0, 0}},
            {{29, 28, 6, 22}, {297, 284, 101, 93}, {313, 300, 111, 108}, {{13, 97}, {19, 97}, {19, 92}, {14, 93}}, 0x20, 2, {0, 0}},
            {{9, 18, 4, 23}, {298, 283, 294, 286}, {314, 299, 310, 302}, {{12, 148}, {23, 148}, {20, 120}, {14, 120}}, 0x20, 2, {0, 0}},
            {{13, 12, 22, 6}, {284, 297, 289, 290}, {300, 313, 305, 306}, {{19, 97}, {13, 97}, {13, 108}, {19, 108}}, 0x20, 2, {0, 0}},
            {{2, 1, 26, 21}, {262, 265, 250, 251}, {279, 282, 267, 268}, {{35, 115}, {26, 109}, {25, 131}, {33, 131}}, 0x20, 2, {0, 0}},
            {{5, 0, 1, 3}, {252, 250, 249, 253}, {269, 267, 266, 270}, {{23, 150}, {25, 131}, {13, 132}, {15, 151}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {237, -9636, -121}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 29, .normal_base = 323, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 9,
            .prim_count = {[0] = 4, [1] = 4, [4] = 33, [5] = 10},
            .bbox = {
                {-2652, -3267, -2719, 0}, {2954, 2305, 7042, 0}, {-2923, -3267, -2580, 0},
                {2606, -3267, -2852, 0}, {-2447, -3267, 7109, 0}, {-2923, 2305, -2580, 0},
            },
        },
        .vertices = {
            {-2555, -3268, -825, 0}, {1575, -215, 5768, 0}, {-1651, -2691, 1286, 0},
            {-2328, -3268, 5362, 0}, {-2007, -1434, -2070, 0}, {1746, -1555, 6477, 0},
            {2334, -2749, 723, 0}, {-2557, -1538, -821, 0}, {-1007, -1515, 7038, 0},
            {2941, -3268, 4383, 0}, {1659, -3268, -2078, 0}, {1788, -3268, 6474, 0},
            {-1088, -3268, 7043, 0}, {-87, -3268, -2701, 0}, {-90, -1510, -2720, 0},
            {-2001, -3268, -2071, 0}, {2954, -1698, 4222, 0}, {2606, -1773, 666, 0},
            {1660, -1637, -2072, 0}, {-2624, -3268, 3513, 0}, {2849, -3268, 2364, 0},
            {-1855, -3268, 693, 0}, {2366, -3268, -261, 0}, {-2091, -1601, 5184, 0},
            {-1904, -1642, 1206, 0}, {-1066, 38, 6211, 0}, {-1495, 373, 3330, 0},
            {1365, 373, 3414, 0}, {-2389, -1773, 3195, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 29}, {
            {-4506, -1894, 515, 0}, {2731, 3394, 2275, 0}, {-3047, -3778, 778, 0},
            {-4548, 690, 1731, 0}, {-3114, 43, -3803, 0}, {2902, 1153, 3795, 0},
            {2099, -4424, 427, 0}, {-4897, -341, -242, 0}, {-1959, 1213, 4342, 0},
            {4268, -2233, 979, 0}, {3062, -2329, -3059, 0}, {2572, -2323, 3485, 0},
            {-1662, -2342, 3989, 0}, {57, -2316, -4335, 0}, {164, 242, -4906, 0},
            {-2898, -2370, -3185, 0}, {4658, 1420, 667, 0}, {4890, -14, -500, 0},
            {3545, 7, -3405, 0}, {-3378, -3344, -1252, 0}, {3792, -2941, -1065, 0},
            {-1982, -3703, 2553, 0}, {3366, -3548, 492, 0}, {-4503, 1338, 1447, 0},
            {-4838, -760, 420, 0}, {-1789, 3916, 2372, 0}, {-3260, 2946, 2202, 0},
            {3116, 3339, 1818, 0}, {-4903, 226, -254, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 7}, {
            {-3114, 43, -3803, 0}, {-4897, -341, -242, 0}, {164, 242, -4906, 0},
            {4890, -14, -500, 0}, {3545, 7, -3405, 0}, {-3260, 2946, 2202, 0},
            {3116, 3339, 1818, 0},
        } },
        .group2 = { {{185, 112, 60, 0}, 5}, {
            {0, -4915, 0, 0}, {518, -4317, 2293, 0}, {-293, -4704, -1395, 0}, {420, -3582, 3339, 0},
            {-258, -4723, -1336, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1540, 29), BAG2_COPY_IN(1559, 30), BAG2_COPY_IN(1560, 31),
            BAG2_COPY_IN(1551, 32), BAG2_COPY_IN(1539, 33), BAG2_COPY_IN(1543, 34),
            BAG2_COPY_IN(1544, 35), BAG2_COPY_IN(1552, 36), BAG2_COPY_IN(1541, 37),
        },
        .prims00 = {
            {{0, 6, 22, 21}, 360, {0, 0}},
            {{0, 19, 20, 6}, 361, {0, 0}},
            {{0, 21, 2, 6}, 362, {0, 0}},
            {{0, 6, 2, 19}, 363, {0, 0}},
        },
        .prims01 = {
            {{21, 22, 10, 0}, 359, {0, 0}},
            {{15, 0, 10, 13}, 359, {0, 0}},
            {{3, 9, 20, 19}, 359, {0, 0}},
            {{11, 9, 3, 12}, 359, {0, 0}},
        },
        .prims04 = {
            {{0, 32, 34, 7}, {276, 271, 353}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 18, 17, 36}, {356, 355, 308}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 19, 2, 24}, {342, 325, 347}, {0, 0}, {{34, 215}, {54, 208}, {55, 197}}, 0x00, 5},
            {{0, 23, 26, 25}, {346, 349, 348}, {0, 0}, {{18, 196}, {39, 175}, {16, 183}}, 0x00, 5},
            {{0, 24, 2, 21}, {347, 325, 344}, {0, 0}, {{55, 197}, {54, 208}, {60, 215}}, 0x00, 5},
            {{0, 7, 34, 35}, {353, 271, 301}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 36, 31, 18}, {308, 280, 356}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 27, 29, 36}, {358, 299, 308}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 37, 18, 31}, {270, 356, 280}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 28, 24, 35}, {351, 347, 301}, {0, 0}, {{37, 198}, {55, 197}, {52, 179}}, 0x00, 5},
            {{0, 37, 14, 18}, {270, 354, 356}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 32, 4, 33}, {276, 352, 269}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 27, 1, 25}, {350, 324, 348}, {0, 0}, {{32, 174}, {16, 183}, {14, 183}}, 0x00, 5},
            {{0, 35, 30, 26}, {301, 314, 357}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 33, 4, 14}, {269, 352, 354}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 7, 4, 32}, {353, 352, 276}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 36, 17, 27}, {308, 355, 358}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 35, 24, 7}, {301, 347, 330}, {0, 0}, {{52, 179}, {55, 197}, {75, 196}}, 0x00, 5},
            {{0, 33, 14, 37}, {269, 354, 270}, {0, 0}, {{18, 161}, {22, 159}, {26, 161}}, 0x00, 2},
            {{0, 25, 26, 27}, {348, 349, 350}, {0, 0}, {{16, 183}, {39, 175}, {32, 174}}, 0x00, 5},
            {{0, 27, 16, 1}, {350, 339, 324}, {0, 0}, {{31, 174}, {22, 197}, {16, 183}}, 0x00, 5},
            {{0, 17, 16, 27}, {340, 339, 350}, {0, 0}, {{55, 198}, {22, 197}, {31, 174}}, 0x00, 5},
            {{0, 20, 9, 16}, {343, 332, 339}, {0, 0}, {{39, 215}, {20, 215}, {22, 197}}, 0x00, 5},
            {{0, 0, 7, 24}, {323, 330, 347}, {0, 0}, {{75, 215}, {75, 196}, {55, 197}}, 0x00, 5},
            {{0, 16, 5, 1}, {339, 328, 324}, {0, 0}, {{22, 197}, {4, 195}, {16, 183}}, 0x00, 5},
            {{0, 25, 8, 23}, {348, 331, 346}, {0, 0}, {{16, 183}, {4, 195}, {18, 196}}, 0x00, 5},
            {{0, 17, 6, 20}, {340, 329, 343}, {0, 0}, {{55, 198}, {55, 209}, {39, 215}}, 0x00, 5},
            {{0, 20, 16, 17}, {343, 339, 340}, {0, 0}, {{39, 215}, {22, 197}, {55, 198}}, 0x00, 5},
            {{0, 22, 6, 17}, {345, 329, 340}, {0, 0}, {{64, 215}, {55, 209}, {55, 198}}, 0x00, 5},
            {{0, 24, 28, 19}, {347, 351, 342}, {0, 0}, {{55, 197}, {37, 198}, {34, 215}}, 0x00, 5},
            {{0, 35, 26, 23}, {301, 349, 346}, {0, 0}, {{52, 179}, {39, 175}, {18, 196}}, 0x00, 5},
            {{0, 23, 28, 35}, {346, 351, 301}, {0, 0}, {{18, 196}, {37, 198}, {52, 179}}, 0x00, 5},
            {{0, 24, 21, 0}, {347, 344, 323}, {0, 0}, {{55, 197}, {60, 215}, {75, 215}}, 0x00, 5},
        },
        .prims05 = {
            {{5, 11, 12, 8}, {331, 335, 334, 328}, {{1, 195}, {1, 215}, {4, 215}, {4, 195}}, 0x00, 5, {0, 0}},
            {{3, 23, 8, 12}, {335, 331, 346, 326}, {{4, 215}, {4, 195}, {18, 196}, {17, 215}}, 0x00, 5, {0, 0}},
            {{13, 14, 4, 15}, {338, 327, 337, 336}, {{86, 215}, {86, 194}, {90, 195}, {90, 215}}, 0x00, 5, {0, 0}},
            {{10, 18, 14, 13}, {336, 337, 341, 333}, {{90, 215}, {90, 195}, {82, 197}, {82, 215}}, 0x00, 5, {0, 0}},
            {{0, 15, 4, 7}, {330, 327, 338, 323}, {{75, 196}, {86, 194}, {86, 215}, {75, 215}}, 0x00, 5, {0, 0}},
            {{1, 5, 8, 25}, {348, 331, 328, 324}, {{16, 183}, {4, 195}, {1, 195}, {14, 183}}, 0x00, 5, {0, 0}},
            {{29, 27, 26, 30}, {314, 357, 358, 299}, {{19, 157}, {19, 160}, {21, 159}, {21, 157}}, 0x00, 2, {0, 0}},
            {{22, 17, 18, 10}, {333, 341, 340, 345}, {{82, 215}, {82, 197}, {55, 198}, {64, 215}}, 0x00, 5, {0, 0}},
            {{9, 11, 5, 16}, {339, 328, 334, 332}, {{22, 197}, {2, 196}, {2, 215}, {20, 215}}, 0x00, 5, {0, 0}},
            {{19, 28, 23, 3}, {326, 346, 351, 342}, {{17, 215}, {18, 196}, {37, 198}, {34, 215}}, 0x00, 5, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {303, -11744, -740}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 6, .normal_base = 364, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 0,
            .prim_count = {[6] = 1, [8] = 1},
            .bbox = {
                {-54, 2070, -2171, 0}, {54, 6017, 3555, 0}, {-54, 2070, -2171, 0},
                {54, 2070, -2171, 0}, {-54, 2070, 3555, 0}, {-54, 6017, -2171, 0},
            },
        },
        .vertices = {
            {-55, 5030, 2414, 0}, {-55, 6018, -1705, 0}, {55, 5030, 2414, 0}, {0, 2829, -2172, 0},
            {55, 6018, -1705, 0}, {0, 2070, 3555, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 1}, {
            {0, 1769, 4586, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 1}, {
            {0, 1474, 3821, 0},
        } },
        .group2 = { {{191, 191, 183, 0}, 1}, {
            {0, 712, -4863, 0},
        } },
        .group3 = { {{108, 12, 0, 0}, 4}, {
            {0, 1990, 5159, 0}, {0, 801, -5471, 0}, {0, 1990, 5159, 0}, {0, 801, -5471, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(5, 2053), BAG2_COPY_OUT(0, 2048), BAG2_COPY_OUT(2, 2050),
            BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(1, 2049), BAG2_COPY_OUT(4, 2052),
        },
        .prims06 = {
            {{0, 3, 4, 1}, {366, 366, 366}, {0, 0}},
        },
        .prims08 = {
            {{0, 5, 0, 2}, {364, 364, 364}, {365, 365, 365}, {{189, 142}, {188, 109}, {190, 109}}, 0x20, 3},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2224, -34}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 17, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 371, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 10,
            .prim_count = {[6] = 15, [7] = 2, [8] = 18},
            .bbox = {
                {0, -4354, -2588, 0}, {4436, 3131, 4055, 0}, {0, -4354, -2588, 0},
                {4436, -4354, -2588, 0}, {0, -4354, 4055, 0}, {0, 3131, -2588, 0},
            },
        },
        .vertices = {
            {2703, 2876, 1699, 0}, {1992, 3132, 1958, 0}, {1796, 2598, 399, 0},
            {3567, 968, 2921, 0}, {3760, 45, -741, 0}, {3234, 1205, -454, 0},
            {4437, -1256, 2433, 0}, {464, 2121, -1133, 0}, {1379, 2022, 3541, 0},
            {874, -1308, -2588, 0}, {3711, -728, -524, 0}, {2794, -1179, -1953, 0},
            {2477, -2093, -1717, 0}, {857, -1904, -2138, 0}, {2696, 2456, 2868, 0},
            {1984, -644, 4055, 0}, {3972, -1071, 985, 0}, {2709, 2365, 155, 0},
            {1280, 3116, 2795, 0}, {744, 2223, -724, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 10}, {
            {3518, 575, -3385, 0}, {1951, 2327, -3865, 0}, {-28, 3281, -3660, 0},
            {-114, -829, -4843, 0}, {4254, -1321, -2078, 0}, {2871, 319, -3977, 0},
            {2535, -1867, -3774, 0}, {121, -1613, -4641, 0}, {920, 4275, -2244, 0},
            {-377, 4773, -1112, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {1260, 3897, 10, 0}, {2931, 479, -2820, 0}, {1626, 1939, -3221, 0},
            {-23, 2734, -3050, 0}, {-95, -691, -4036, 0}, {3545, -1101, -1731, 0},
            {2392, 265, -3314, 0}, {2113, -1556, -3145, 0}, {101, -1344, -3868, 0},
            {1497, 2109, 3176, 0}, {766, 3563, -1870, 0}, {-314, 3977, -927, 0},
        } },
        .group2 = { {{191, 191, 183, 0}, 12}, {
            {1512, 4677, 12, 0}, {738, 4507, -1816, 0}, {2328, 720, 4269, 0},
            {3536, -1459, 3087, 0}, {262, 1728, 4594, 0}, {4254, -1321, -2078, 0},
            {1797, 2530, 3812, 0}, {1142, 141, 4779, 0}, {4584, -1367, -1132, 0},
            {920, 4275, -2244, 0}, {1245, 3400, 3323, 0}, {-377, 4773, -1112, 0},
        } },
        .group3 = { {{108, 12, 0, 0}, 4}, {
            {1701, 5261, 14, 0}, {830, 5071, -2043, 0}, {1401, 3825, 3739, 0},
            {-424, 5369, -1251, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(19, 2323), BAG2_COPY_OUT(2, 2306), BAG2_COPY_OUT(1, 2305),
            BAG2_COPY_OUT(18, 2322), BAG2_COPY_OUT(0, 2304), BAG2_COPY_OUT(14, 2318),
            BAG2_COPY_OUT(3, 2307), BAG2_COPY_OUT(6, 2310), BAG2_COPY_OUT(16, 2320),
            BAG2_COPY_OUT(10, 2314), BAG2_COPY_OUT(4, 2308), BAG2_COPY_OUT(5, 2309),
            BAG2_COPY_OUT(17, 2321),
        },
        .copy_in = {
            BAG2_COPY_IN(2048, 20), BAG2_COPY_IN(258, 21), BAG2_COPY_IN(2051, 22),
            BAG2_COPY_IN(2049, 23), BAG2_COPY_IN(257, 24), BAG2_COPY_IN(260, 25),
            BAG2_COPY_IN(261, 26), BAG2_COPY_IN(2053, 27), BAG2_COPY_IN(264, 28),
            BAG2_COPY_IN(265, 29),
        },
        .prims06 = {
            {{0, 3, 6, 15}, {395, 396, 400}, {0, 0}},
            {{0, 24, 29, 22}, {73, 81, 366}, {0, 0}},
            {{0, 6, 21, 24}, {396, 74, 73}, {0, 0}},
            {{0, 2, 19, 17}, {394, 404, 402}, {0, 0}},
            {{0, 21, 6, 16}, {74, 396, 401}, {0, 0}},
            {{0, 10, 26, 16}, {398, 77, 401}, {0, 0}},
            {{0, 16, 26, 21}, {401, 77, 74}, {0, 0}},
            {{0, 14, 8, 18}, {399, 397, 403}, {0, 0}},
            {{0, 8, 23, 18}, {397, 366, 403}, {0, 0}},
            {{0, 23, 8, 22}, {366, 397, 366}, {0, 0}},
            {{0, 24, 15, 6}, {73, 400, 396}, {0, 0}},
            {{0, 15, 14, 3}, {400, 399, 395}, {0, 0}},
            {{0, 8, 15, 22}, {397, 400, 366}, {0, 0}},
            {{0, 15, 24, 22}, {400, 73, 366}, {0, 0}},
            {{0, 15, 8, 14}, {400, 397, 399}, {0, 0}},
        },
        .prims07 = {
            {{1, 0, 14, 18}, {403, 399, 393, 393}},
            {{0, 1, 2, 17}, {402, 394, 393, 393}},
        },
        .prims08 = {
            {{0, 11, 4, 5}, {376, 371, 372}, {387, 382, 383}, {{223, 144}, {243, 125}, {233, 115}}, 0x20, 3},
            {{0, 9, 13, 12}, {374, 378, 377}, {385, 389, 388}, {{201, 146}, {201, 151}, {222, 152}}, 0x20, 3},
            {{0, 11, 10, 4}, {376, 375, 371}, {387, 386, 382}, {{223, 144}, {245, 141}, {243, 125}}, 0x20, 3},
            {{0, 19, 20, 7}, {380, 364, 373}, {392, 365, 384}, {{179, 105}, {188, 109}, {182, 107}}, 0x20, 3},
            {{0, 27, 9, 7}, {364, 374, 373}, {365, 385, 384}, {{189, 142}, {177, 145}, {182, 107}}, 0x20, 3},
            {{0, 19, 7, 17}, {380, 373, 379}, {392, 384, 391}, {{179, 105}, {182, 107}, {151, 101}}, 0x20, 3},
            {{0, 5, 17, 7}, {372, 379, 373}, {383, 391, 384}, {{144, 115}, {151, 101}, {182, 107}}, 0x20, 3},
            {{0, 28, 13, 27}, {80, 378, 364}, {90, 389, 365}, {{190, 168}, {201, 151}, {189, 142}}, 0x20, 3},
            {{0, 25, 13, 28}, {76, 378, 80}, {86, 389, 90}, {{216, 163}, {201, 151}, {190, 168}}, 0x20, 3},
            {{0, 13, 25, 12}, {378, 76, 377}, {389, 86, 388}, {{201, 151}, {216, 163}, {222, 152}}, 0x20, 3},
            {{0, 12, 25, 26}, {377, 76, 77}, {388, 86, 87}, {{222, 152}, {216, 163}, {232, 176}}, 0x20, 3},
            {{0, 11, 5, 7}, {376, 372, 373}, {387, 383, 384}, {{155, 144}, {144, 115}, {182, 107}}, 0x20, 3},
            {{0, 7, 9, 11}, {373, 374, 376}, {384, 385, 387}, {{182, 107}, {177, 145}, {155, 144}}, 0x20, 3},
            {{0, 10, 11, 12}, {375, 376, 377}, {386, 387, 388}, {{245, 141}, {223, 144}, {222, 152}}, 0x20, 3},
            {{0, 7, 20, 27}, {373, 364, 364}, {384, 365, 365}, {{182, 107}, {188, 109}, {189, 142}}, 0x20, 3},
            {{0, 13, 9, 27}, {378, 374, 364}, {389, 385, 365}, {{201, 151}, {201, 146}, {189, 142}}, 0x20, 3},
            {{0, 12, 11, 9}, {377, 376, 374}, {388, 387, 385}, {{222, 152}, {223, 144}, {201, 146}}, 0x20, 3},
            {{0, 26, 10, 12}, {77, 375, 377}, {87, 386, 388}, {{232, 176}, {245, 141}, {222, 152}}, 0x20, 3},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 3088, 1382}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 409, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 10,
            .prim_count = {[6] = 15, [7] = 2, [8] = 18},
            .bbox = {
                {0, -4354, -4055, 0}, {4436, 3131, 2588, 0}, {0, -4354, 2588, 0},
                {0, -4354, -4055, 0}, {4436, -4354, 2588, 0}, {0, 3131, 2588, 0},
            },
        },
        .vertices = {
            {2703, 2876, -1699, 0}, {1992, 3132, -1958, 0}, {1796, 2598, -399, 0},
            {3567, 968, -2921, 0}, {3760, 45, 741, 0}, {3234, 1205, 454, 0},
            {4437, -1256, -2433, 0}, {464, 2121, 1133, 0}, {1379, 2022, -3541, 0},
            {874, -1308, 2588, 0}, {3711, -728, 524, 0}, {2794, -1179, 1953, 0},
            {2477, -2093, 1717, 0}, {857, -1904, 2138, 0}, {2696, 2456, -2868, 0},
            {1984, -644, -4055, 0}, {3972, -1071, -985, 0}, {2709, 2365, -155, 0},
            {1280, 3116, -2795, 0}, {744, 2223, 724, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 10}, {
            {3518, 575, 3385, 0}, {1951, 2327, 3865, 0}, {-28, 3281, 3660, 0},
            {-114, -829, 4843, 0}, {4254, -1321, 2078, 0}, {2871, 319, 3977, 0},
            {2535, -1867, 3774, 0}, {121, -1613, 4641, 0}, {920, 4275, 2244, 0},
            {-377, 4773, 1112, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {1260, 3897, -10, 0}, {2931, 479, 2820, 0}, {1626, 1939, 3221, 0}, {-23, 2734, 3050, 0},
            {-95, -691, 4036, 0}, {3545, -1101, 1731, 0}, {2392, 265, 3314, 0},
            {2113, -1556, 3145, 0}, {101, -1344, 3868, 0}, {1497, 2109, -3176, 0},
            {766, 3563, 1870, 0}, {-314, 3977, 927, 0},
        } },
        .group2 = { {{191, 191, 183, 0}, 12}, {
            {1512, 4677, -12, 0}, {738, 4507, 1816, 0}, {2328, 720, -4269, 0},
            {3536, -1459, -3087, 0}, {262, 1728, -4594, 0}, {4254, -1321, 2078, 0},
            {1797, 2530, -3812, 0}, {1142, 141, -4779, 0}, {4584, -1367, 1132, 0},
            {920, 4275, 2244, 0}, {1245, 3400, -3323, 0}, {-377, 4773, 1112, 0},
        } },
        .group3 = { {{108, 12, 0, 0}, 4}, {
            {1701, 5261, -14, 0}, {830, 5071, 2043, 0}, {1401, 3825, -3739, 0},
            {-424, 5369, 1251, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(19, 2579), BAG2_COPY_OUT(2, 2562), BAG2_COPY_OUT(1, 2561),
            BAG2_COPY_OUT(18, 2578), BAG2_COPY_OUT(0, 2560), BAG2_COPY_OUT(14, 2574),
            BAG2_COPY_OUT(3, 2563), BAG2_COPY_OUT(6, 2566), BAG2_COPY_OUT(16, 2576),
            BAG2_COPY_OUT(10, 2570), BAG2_COPY_OUT(4, 2564), BAG2_COPY_OUT(5, 2565),
            BAG2_COPY_OUT(17, 2577),
        },
        .copy_in = {
            BAG2_COPY_IN(2050, 20), BAG2_COPY_IN(256, 21), BAG2_COPY_IN(2051, 22),
            BAG2_COPY_IN(2052, 23), BAG2_COPY_IN(259, 24), BAG2_COPY_IN(262, 25),
            BAG2_COPY_IN(263, 26), BAG2_COPY_IN(2053, 27), BAG2_COPY_IN(264, 28),
            BAG2_COPY_IN(265, 29),
        },
        .prims06 = {
            {{0, 15, 6, 3}, {438, 434, 433}, {0, 0}},
            {{0, 22, 29, 24}, {366, 81, 75}, {0, 0}},
            {{0, 24, 21, 6}, {75, 72, 434}, {0, 0}},
            {{0, 17, 19, 2}, {440, 442, 432}, {0, 0}},
            {{0, 16, 6, 21}, {439, 434, 72}, {0, 0}},
            {{0, 16, 26, 10}, {439, 79, 436}, {0, 0}},
            {{0, 21, 26, 16}, {72, 79, 439}, {0, 0}},
            {{0, 18, 8, 14}, {441, 435, 437}, {0, 0}},
            {{0, 18, 23, 8}, {441, 366, 435}, {0, 0}},
            {{0, 22, 8, 23}, {366, 435, 366}, {0, 0}},
            {{0, 6, 15, 24}, {434, 438, 75}, {0, 0}},
            {{0, 3, 14, 15}, {433, 437, 438}, {0, 0}},
            {{0, 22, 15, 8}, {366, 438, 435}, {0, 0}},
            {{0, 22, 24, 15}, {366, 75, 438}, {0, 0}},
            {{0, 14, 8, 15}, {437, 435, 438}, {0, 0}},
        },
        .prims07 = {
            {{1, 18, 14, 0}, {431, 437, 441, 431}},
            {{0, 17, 2, 1}, {431, 432, 440, 431}},
        },
        .prims08 = {
            {{0, 5, 4, 11}, {410, 409, 414}, {421, 420, 425}, {{233, 115}, {243, 125}, {223, 144}}, 0x20, 3},
            {{0, 12, 13, 9}, {415, 416, 412}, {426, 427, 423}, {{222, 152}, {201, 151}, {201, 146}}, 0x20, 3},
            {{0, 4, 10, 11}, {409, 413, 414}, {420, 424, 425}, {{243, 125}, {245, 141}, {223, 144}}, 0x20, 3},
            {{0, 7, 20, 19}, {411, 364, 418}, {422, 365, 430}, {{195, 107}, {190, 109}, {199, 106}}, 0x20, 3},
            {{0, 7, 9, 27}, {411, 412, 364}, {422, 423, 365}, {{195, 107}, {201, 146}, {189, 142}}, 0x20, 3},
            {{0, 17, 7, 19}, {417, 411, 418}, {429, 422, 430}, {{226, 102}, {195, 107}, {199, 106}}, 0x20, 3},
            {{0, 7, 17, 5}, {411, 417, 410}, {422, 429, 421}, {{195, 107}, {226, 102}, {233, 115}}, 0x20, 3},
            {{0, 27, 13, 28}, {364, 416, 80}, {365, 427, 90}, {{189, 142}, {201, 151}, {190, 168}}, 0x20, 3},
            {{0, 28, 13, 25}, {80, 416, 78}, {90, 427, 88}, {{190, 168}, {201, 151}, {216, 163}}, 0x20, 3},
            {{0, 12, 25, 13}, {415, 78, 416}, {426, 88, 427}, {{222, 152}, {216, 163}, {201, 151}}, 0x20, 3},
            {{0, 26, 25, 12}, {79, 78, 415}, {89, 88, 426}, {{232, 176}, {216, 163}, {222, 152}}, 0x20, 3},
            {{0, 7, 5, 11}, {411, 410, 414}, {422, 421, 425}, {{195, 107}, {233, 115}, {223, 144}}, 0x20, 3},
            {{0, 11, 9, 7}, {414, 412, 411}, {425, 423, 422}, {{223, 144}, {201, 146}, {195, 107}}, 0x20, 3},
            {{0, 12, 11, 10}, {415, 414, 413}, {426, 425, 424}, {{222, 152}, {223, 144}, {245, 141}}, 0x20, 3},
            {{0, 27, 20, 7}, {364, 364, 411}, {365, 365, 422}, {{189, 142}, {190, 109}, {195, 107}}, 0x20, 3},
            {{0, 27, 9, 13}, {364, 412, 416}, {365, 423, 427}, {{189, 142}, {201, 146}, {201, 151}}, 0x20, 3},
            {{0, 9, 11, 12}, {412, 414, 415}, {423, 425, 426}, {{201, 146}, {223, 144}, {222, 152}}, 0x20, 3},
            {{0, 12, 10, 26}, {415, 413, 79}, {426, 424, 89}, {{222, 152}, {245, 141}, {232, 176}}, 0x20, 3},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3088, 1382}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 40, .normal_base = 447, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 12,
            .prim_count = {[6] = 45, [7] = 19},
            .bbox = {
                {-1991, 115, -2024, 0}, {1991, 3093, 2122, 0}, {-2767, 115, -288, 0},
                {62, 115, -2983, 0}, {-39, 115, 2577, 0}, {-2767, 3093, -288, 0},
            },
        },
        .vertices = {
            {-1339, 2536, -703, 0}, {-1352, 2244, 496, 0}, {-1356, 2923, 523, 0},
            {-1168, 3093, -624, 0}, {-830, 2546, 966, 0}, {-565, 2307, 1507, 0},
            {-1930, 2361, -931, 0}, {-1740, 1991, 602, 0}, {-780, 2056, 1056, 0},
            {-839, 2633, -1348, 0}, {-1241, 2463, -1697, 0}, {-807, 1587, 1772, 0},
            {1339, 2536, -703, 0}, {1352, 2244, 496, 0}, {1356, 2923, 523, 0},
            {1168, 3093, -624, 0}, {565, 2307, 1507, 0}, {1930, 2361, -931, 0},
            {1740, 1991, 602, 0}, {780, 2056, 1056, 0}, {839, 2633, -1348, 0},
            {1241, 2463, -1697, 0}, {807, 1587, 1772, 0}, {0, 2464, -2025, 0}, {0, 2639, -1524, 0},
            {830, 2546, 966, 0}, {0, 1319, 1981, 0}, {-240, 1704, 1236, 0}, {240, 1704, 1236, 0},
            {-694, 958, 1681, 0}, {694, 958, 1681, 0}, {-1622, 1442, 461, 0}, {1622, 1442, 461, 0},
            {1763, 1799, -814, 0}, {1133, 1842, -1543, 0}, {-1133, 1842, -1543, 0},
            {-1763, 1799, -814, 0}, {0, 1750, -1823, 0}, {0, 684, 1864, 0}, {0, 2741, -1459, 0},
        },
        .group0 = { {{204, 127, 81, 0}, 20}, {
            {-3883, 879, -963, 0}, {-3791, -83, 1550, 0}, {-3757, 408, 1580, 0},
            {-2925, 2146, -1901, 0}, {-2637, -443, 3102, 0}, {-2055, -2314, 2683, 0},
            {-2153, 293, 3472, 0}, {-1646, 2398, -2884, 0}, {3883, 879, -963, 0},
            {3791, -83, 1550, 0}, {3757, 408, 1580, 0}, {2925, 2146, -1901, 0},
            {2055, -2314, 2683, 0}, {2153, 293, 3472, 0}, {1646, 2398, -2884, 0},
            {0, 2195, -3458, 0}, {2637, -443, 3102, 0}, {-1769, -1316, 3452, 0},
            {1769, -1316, 3452, 0}, {0, 2791, -2998, 0},
        } },
        .group1 = { {{108, 12, 0, 0}, 10}, {
            {-2464, 1855, 4590, 0}, {2464, 1855, 4590, 0}, {-4686, 2094, 2058, 0},
            {4686, 2094, 2058, 0}, {4861, 2372, -1150, 0}, {2617, 1953, -4463, 0},
            {-2617, 1953, -4463, 0}, {-4861, 2372, -1150, 0}, {0, 1492, -5324, 0},
            {0, 2309, 5024, 0},
        } },
        .group2 = { {{108, 12, 0, 0}, 10}, {
            {-4964, -1666, -1778, 0}, {-5069, -1461, 1658, 0}, {-2716, -1657, -4523, 0},
            {-3258, -1294, 4276, 0}, {4964, -1666, -1778, 0}, {5069, -1461, 1658, 0},
            {2716, -1657, -4523, 0}, {3258, -1294, 4276, 0}, {0, -1530, -5314, 0},
            {0, -1052, 5429, 0},
        } },
        .group3 = { {{108, 12, 0, 0}, 14}, {
            {-1943, 5162, 397, 0}, {-2023, 4664, 2174, 0}, {84, 4578, 3100, 0},
            {-1012, 5296, -1227, 0}, {433, 4742, 2812, 0}, {1943, 5162, 397, 0},
            {2023, 4664, 2174, 0}, {-84, 4578, 3100, 0}, {1012, 5296, -1227, 0},
            {-433, 4742, 2812, 0}, {0, 5197, -1888, 0}, {0, 5005, 2350, 0}, {989, 4789, 2582, 0},
            {-989, 4789, 2582, 0},
        } },
        .group4 = { {{102, 79, 24, 0}, 5}, {
            {-4508, 489, 1896, 0}, {-3510, 2576, -2281, 0}, {4508, 489, 1896, 0},
            {3510, 2576, -2281, 0}, {0, 3350, -3597, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(5, 2821), BAG2_COPY_OUT(4, 2820), BAG2_COPY_OUT(2, 2818),
            BAG2_COPY_OUT(3, 2819), BAG2_COPY_OUT(39, 2855), BAG2_COPY_OUT(15, 2831),
            BAG2_COPY_OUT(14, 2830), BAG2_COPY_OUT(25, 2841), BAG2_COPY_OUT(16, 2832),
        },
        .copy_in = {
            BAG2_COPY_IN(2305, 40), BAG2_COPY_IN(2322, 41), BAG2_COPY_IN(2323, 42),
            BAG2_COPY_IN(2561, 43), BAG2_COPY_IN(2579, 44), BAG2_COPY_IN(2052, 45),
            BAG2_COPY_IN(2048, 46), BAG2_COPY_IN(2049, 47), BAG2_COPY_IN(2306, 48),
            BAG2_COPY_IN(2562, 49), BAG2_COPY_IN(2578, 50), BAG2_COPY_IN(2050, 51),
        },
        .prims06 = {
            {{0, 15, 39, 20}, {458, 466, 461}, {0, 0}},
            {{0, 12, 15, 20}, {455, 458, 461}, {0, 0}},
            {{0, 12, 13, 14}, {455, 456, 457}, {0, 0}},
            {{0, 16, 25, 28}, {459, 463, 465}, {0, 0}},
            {{0, 39, 24, 20}, {466, 462, 461}, {0, 0}},
            {{0, 19, 14, 13}, {460, 457, 456}, {0, 0}},
            {{0, 25, 14, 19}, {463, 457, 460}, {0, 0}},
            {{0, 49, 44, 30}, {444, 446, 468}, {0, 0}},
            {{0, 28, 25, 19}, {465, 463, 460}, {0, 0}},
            {{0, 30, 44, 51}, {468, 446, 369}, {0, 0}},
            {{0, 19, 22, 28}, {494, 496, 500}, {0, 0}},
            {{0, 27, 11, 8}, {499, 491, 489}, {0, 0}},
            {{0, 29, 42, 48}, {467, 408, 406}, {0, 0}},
            {{0, 46, 42, 29}, {367, 408, 467}, {0, 0}},
            {{0, 40, 41, 35}, {405, 407, 473}, {0, 0}},
            {{0, 31, 48, 40}, {469, 406, 405}, {0, 0}},
            {{0, 37, 47, 45}, {475, 368, 370}, {0, 0}},
            {{0, 1, 2, 8}, {448, 449, 453}, {0, 0}},
            {{0, 9, 24, 39}, {454, 462, 466}, {0, 0}},
            {{0, 27, 4, 5}, {464, 451, 452}, {0, 0}},
            {{0, 2, 1, 0}, {449, 448, 447}, {0, 0}},
            {{0, 9, 3, 0}, {454, 450, 447}, {0, 0}},
            {{0, 26, 11, 27}, {498, 491, 499}, {0, 0}},
            {{0, 9, 39, 3}, {454, 466, 450}, {0, 0}},
            {{0, 8, 2, 4}, {453, 449, 451}, {0, 0}},
            {{0, 8, 4, 27}, {453, 451, 464}, {0, 0}},
            {{0, 38, 51, 46}, {476, 369, 367}, {0, 0}},
            {{0, 28, 22, 26}, {500, 496, 498}, {0, 0}},
            {{0, 26, 27, 28}, {498, 499, 500}, {0, 0}},
            {{0, 43, 49, 32}, {443, 444, 470}, {0, 0}},
            {{0, 35, 41, 47}, {473, 407, 368}, {0, 0}},
            {{0, 45, 50, 34}, {370, 445, 472}, {0, 0}},
            {{0, 34, 50, 43}, {472, 445, 443}, {0, 0}},
            {{0, 48, 31, 29}, {406, 469, 467}, {0, 0}},
            {{0, 30, 32, 49}, {468, 470, 444}, {0, 0}},
            {{0, 29, 38, 46}, {467, 476, 367}, {0, 0}},
            {{0, 51, 38, 30}, {369, 476, 468}, {0, 0}},
            {{0, 32, 33, 43}, {470, 471, 443}, {0, 0}},
            {{0, 43, 33, 34}, {443, 471, 472}, {0, 0}},
            {{0, 34, 37, 45}, {472, 475, 370}, {0, 0}},
            {{0, 47, 37, 35}, {368, 475, 473}, {0, 0}},
            {{0, 35, 36, 40}, {473, 474, 405}, {0, 0}},
            {{0, 40, 36, 31}, {405, 474, 469}, {0, 0}},
            {{0, 0, 3, 2}, {447, 450, 449}, {0, 0}},
            {{0, 14, 15, 12}, {457, 458, 455}, {0, 0}},
        },
        .prims07 = {
            {{34, 21, 23, 37}, {485, 485, 483, 483}},
            {{33, 32, 18, 17}, {481, 482, 482, 481}},
            {{33, 17, 21, 34}, {483, 483, 481, 481}},
            {{13, 18, 22, 19}, {494, 496, 493, 493}},
            {{20, 24, 23, 21}, {495, 497, 497, 495}},
            {{20, 21, 17, 12}, {492, 492, 495, 495}},
            {{13, 12, 17, 18}, {493, 492, 492, 493}},
            {{27, 5, 16, 28}, {465, 459, 452, 464}},
            {{1, 7, 6, 0}, {487, 487, 488, 488}},
            {{9, 0, 6, 10}, {490, 487, 487, 490}},
            {{9, 10, 23, 24}, {497, 497, 490, 490}},
            {{1, 8, 11, 7}, {488, 491, 489, 488}},
            {{35, 37, 23, 10}, {479, 485, 485, 479}},
            {{30, 38, 26, 22}, {484, 486, 486, 484}},
            {{18, 32, 30, 22}, {484, 484, 482, 482}},
            {{29, 11, 26, 38}, {486, 486, 480, 480}},
            {{7, 11, 29, 31}, {478, 480, 480, 478}},
            {{36, 6, 7, 31}, {478, 478, 477, 477}},
            {{36, 35, 10, 6}, {477, 479, 479, 477}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4915, 291}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 95, .normal_base = 506, .group_count_a = 8, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 9,
            .prim_count = {[6] = 124, [7] = 29, [9] = 1},
            .bbox = {
                {-3173, -1326, -4176, 0}, {3173, 7659, 2915, 0}, {-3173, -1326, -4176, 0},
                {3173, -1326, -4176, 0}, {-3173, -1326, 2915, 0}, {-3173, 7659, -4176, 0},
            },
        },
        .vertices = {
            {863, 3049, 2534, 0}, {-1824, 5860, 879, 0}, {1065, 5232, -4177, 0},
            {-968, -761, 1232, 0}, {1968, 705, 490, 0}, {-1515, 389, -2643, 0},
            {1812, -1327, -1477, 0}, {-2188, 673, 118, 0}, {-1968, 705, 490, 0},
            {1544, -332, 483, 0}, {241, -1018, 1837, 0}, {968, -761, 1232, 0}, {1824, 5860, 879, 0},
            {-2715, 2633, -2091, 0}, {-3024, 3833, -734, 0}, {-2565, 2193, 721, 0},
            {1481, 2785, 2194, 0}, {-1481, 2785, 2194, 0}, {-2052, 3281, 2109, 0},
            {974, 3617, 2916, 0}, {0, 6321, 1609, 0}, {-974, 3617, 2916, 0}, {-2098, 681, -1171, 0},
            {2052, 3281, 2109, 0}, {2188, 673, 118, 0}, {-863, 3049, 2534, 0}, {0, 3134, 2614, 0},
            {-1544, -332, 483, 0}, {-1356, -238, 465, 0}, {3024, 3833, -734, 0},
            {1515, 389, -2643, 0}, {-1812, -1327, -1477, 0}, {-2267, -1068, -678, 0},
            {-2281, -1052, -2591, 0}, {-2886, -692, -1773, 0}, {-3174, 193, -3554, 0},
            {-2590, 56, -1776, 0}, {-2063, 1372, -32, 0}, {-1065, 5232, -4177, 0},
            {-1767, 723, 87, 0}, {-2421, 1547, -45, 0}, {2590, 56, -1776, 0},
            {-2448, 5990, -1934, 0}, {2092, -120, -2507, 0}, {1767, 723, 87, 0},
            {3174, 193, -3554, 0}, {2267, -1068, -678, 0}, {-2464, 2857, -2231, 0},
            {-1605, 5932, 432, 0}, {-2781, 4024, -869, 0}, {-2092, -120, -2507, 0},
            {-1448, 1883, -3265, 0}, {-1181, 7339, -2796, 0}, {-1584, 6846, -928, 0},
            {1181, 7339, -2796, 0}, {1584, 6846, -928, 0}, {0, 7302, -502, 0}, {0, 7659, -2332, 0},
            {-2205, 4905, -2991, 0}, {1605, 5932, 432, 0}, {2715, 2633, -2091, 0},
            {2063, 1372, -32, 0}, {-1119, 6396, -3727, 0}, {2886, -692, -1773, 0},
            {2464, 2857, -2231, 0}, {2781, 4024, -869, 0}, {2565, 2193, 721, 0},
            {2281, -1052, -2591, 0}, {901, 179, -2171, 0}, {2448, 5990, -1934, 0},
            {1448, 1883, -3265, 0}, {2205, 4905, -2991, 0}, {0, 6309, 1005, 0},
            {-241, -1018, 1837, 0}, {2098, 681, -1171, 0}, {-901, 179, -2171, 0},
            {1356, -238, 465, 0}, {2421, 1547, -45, 0}, {-2049, 1824, 560, 0}, {2049, 1824, 560, 0},
            {-1156, 2261, -3159, 0}, {1156, 2261, -3159, 0}, {-861, 5208, 2398, 0},
            {861, 5208, 2398, 0}, {1924, 4901, 1850, 0}, {-1924, 4901, 1850, 0},
            {-3016, 2466, -452, 0}, {3016, 2466, -452, 0}, {-2593, 1006, -1354, 0},
            {2593, 1006, -1354, 0}, {1119, 6396, -3727, 0}, {-912, 6223, 1350, 0},
            {-802, 6253, 825, 0}, {802, 6253, 825, 0}, {912, 6223, 1350, 0},
        },
        .group0 = { {{204, 127, 81, 0}, 20}, {
            {-2141, -3492, 26, 0}, {2673, -2748, -1444, 0}, {-2012, -3392, -1108, 0},
            {-2673, -2748, -1444, 0}, {1165, -1633, -3571, 0}, {968, -3962, 382, 0},
            {2141, -3492, 26, 0}, {2012, -3392, -1108, 0}, {-1165, -1633, -3571, 0},
            {-2922, -1850, -2195, 0}, {-223, -821, -4007, 0}, {-2367, -2858, -1733, 0},
            {-3510, -1209, -1731, 0}, {2367, -2858, -1733, 0}, {223, -821, -4007, 0},
            {-968, -3962, 382, 0}, {2922, -1850, -2195, 0}, {3510, -1209, -1731, 0},
            {-3422, -435, 2209, 0}, {3422, -435, 2209, 0},
        } },
        .group1 = { {{102, 79, 24, 0}, 14}, {
            {-4747, 289, 1242, 0}, {-3478, -498, 3437, 0}, {-4405, 1221, 1807, 0},
            {-4335, 1718, 1555, 0}, {-4328, 1930, 1306, 0}, {-4412, -1788, 1223, 0},
            {-4349, 330, 2266, 0}, {4328, 1930, 1306, 0}, {4349, 330, 2266, 0},
            {4335, 1718, 1555, 0}, {3478, -498, 3437, 0}, {4412, -1788, 1223, 0},
            {4405, 1221, 1807, 0}, {4747, 289, 1242, 0},
        } },
        .group2 = { {{102, 79, 24, 0}, 8}, {
            {-1591, -4215, 1965, 0}, {1591, -4215, 1965, 0}, {-618, -4727, 1198, 0},
            {-3022, -3835, -563, 0}, {-3454, -3322, -1092, 0}, {3454, -3322, -1092, 0},
            {618, -4727, 1198, 0}, {3022, -3835, -563, 0},
        } },
        .group3 = { {{108, 12, 0, 0}, 52}, {
            {-3858, 3886, 769, 0}, {2555, -198, -4900, 0}, {-3083, -1843, -4205, 0},
            {3858, 3886, 769, 0}, {-4737, -85, -2852, 0}, {-5285, 1623, -102, 0},
            {-3814, -2988, 2664, 0}, {-4459, -591, 3217, 0}, {1614, -1147, 5163, 0},
            {0, 3695, 4114, 0}, {-1614, -1147, 5163, 0}, {4459, -591, 3217, 0},
            {5285, 1623, -102, 0}, {3083, -1843, -4205, 0}, {-2555, -198, -4900, 0},
            {-5002, 2282, -589, 0}, {-3920, 759, -3825, 0}, {-3981, 3716, 961, 0},
            {-5098, 2135, -172, 0}, {-1363, -558, -5330, 0}, {-2411, 4589, -1925, 0},
            {-3119, 4238, 1699, 0}, {2411, 4589, -1925, 0}, {3119, 4238, 1699, 0},
            {0, 5183, 1926, 0}, {0, 5517, -375, 0}, {-4578, 565, -3050, 0}, {3981, 3716, 961, 0},
            {4737, -85, -2852, 0}, {-2816, 2497, -4051, 0}, {3920, 759, -3825, 0},
            {5098, 2135, -172, 0}, {3814, -2988, 2664, 0}, {5002, 2282, -589, 0},
            {1363, -558, -5330, 0}, {4578, 565, -3050, 0}, {0, 5346, 1413, 0},
            {-2223, -222, -5058, 0}, {2223, -222, -5058, 0}, {-1465, 2881, 4487, 0},
            {1465, 2881, 4487, 0}, {3915, 2134, 3270, 0}, {-3915, 2134, 3270, 0},
            {-5453, -650, 645, 0}, {5453, -650, 645, 0}, {-4622, -3030, 187, 0},
            {4622, -3030, 187, 0}, {2816, 2497, -4051, 0}, {-2418, 3578, 3454, 0},
            {-1838, 5037, 1350, 0}, {1838, 5037, 1350, 0}, {2418, 3578, 3454, 0},
        } },
        .group4 = { {{102, 79, 24, 0}, 14}, {
            {-1378, -4413, -1668, 0}, {-1207, 4084, -2455, 0}, {1378, -4413, -1668, 0},
            {2370, -1771, -3925, 0}, {3182, 2849, -2433, 0}, {-306, 4717, -1347, 0},
            {306, 4717, -1347, 0}, {-1003, 3276, -3525, 0}, {-3182, 2849, -2433, 0},
            {1003, 3276, -3525, 0}, {-2370, -1771, -3925, 0}, {-385, 1151, -4763, 0},
            {1207, 4084, -2455, 0}, {385, 1151, -4763, 0},
        } },
        .group5 = { {{108, 12, 0, 0}, 47}, {
            {597, -3147, 4507, 0}, {-3858, 3886, 769, 0}, {-1721, -5195, -789, 0},
            {3858, 3886, 769, 0}, {-4737, -85, -2852, 0}, {-5285, 1623, -102, 0},
            {-3814, -2988, 2664, 0}, {2230, -3192, 3926, 0}, {-2230, -3192, 3926, 0},
            {-4459, -591, 3217, 0}, {1614, -1147, 5163, 0}, {0, 5529, 43, 0},
            {-1614, -1147, 5163, 0}, {-2705, -4665, 1223, 0}, {4459, -591, 3217, 0},
            {-597, -3147, 4507, 0}, {0, -3045, 4615, 0}, {5285, 1623, -102, 0},
            {1721, -5195, -789, 0}, {-2203, -4305, 2682, 0}, {-2984, -3945, 2471, 0},
            {-3920, 759, -3825, 0}, {-3981, 3716, 961, 0}, {-4618, 2187, -2114, 0},
            {-2532, 1088, -4794, 0}, {3981, 3716, 961, 0}, {4737, -85, -2852, 0},
            {2203, -4305, 2682, 0}, {3920, 759, -3825, 0}, {4618, 2187, -2114, 0},
            {3814, -2988, 2664, 0}, {1023, -5332, -1047, 0}, {2532, 1088, -4794, 0},
            {0, 5346, 1413, 0}, {2705, -4665, 1223, 0}, {-1023, -5332, -1047, 0},
            {2984, -3945, 2471, 0}, {-1978, -4124, 3107, 0}, {1978, -4124, 3107, 0},
            {-688, 876, -5416, 0}, {688, 876, -5416, 0}, {-4622, -3030, 187, 0},
            {4622, -3030, 187, 0}, {-1260, 5384, -45, 0}, {-1838, 5037, 1350, 0},
            {1838, 5037, 1350, 0}, {1260, 5384, -45, 0},
        } },
        .group6 = { {{108, 12, 0, 0}, 4}, {
            {1435, -1020, 4589, 0}, {-1435, -1020, 4589, 0}, {-1302, 2560, 3989, 0},
            {1302, 2560, 3989, 0},
        } },
        .group7 = { {{127, 127, 127, 0}, 4}, {
            {1196, -850, 3824, 0}, {-1196, -850, 3824, 0}, {-1085, 2134, 3324, 0},
            {1085, 2134, 3324, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2831, 95), BAG2_COPY_IN(2819, 96), BAG2_COPY_IN(2818, 97),
            BAG2_COPY_IN(2832, 98), BAG2_COPY_IN(2820, 99), BAG2_COPY_IN(2855, 100),
            BAG2_COPY_IN(2830, 101), BAG2_COPY_IN(2821, 102), BAG2_COPY_IN(2841, 103),
        },
        .prims06 = {
            {{0, 34, 35, 36}, {528, 529, 530}, {0, 0}},
            {{0, 31, 32, 97}, {541, 542, 501}, {0, 0}},
            {{0, 86, 88, 13}, {591, 593, 552}, {0, 0}},
            {{0, 38, 58, 47}, {562, 574, 564}, {0, 0}},
            {{0, 100, 68, 75}, {505, 611, 613}, {0, 0}},
            {{0, 50, 35, 33}, {609, 604, 603}, {0, 0}},
            {{0, 50, 36, 35}, {609, 605, 604}, {0, 0}},
            {{0, 60, 89, 87}, {576, 594, 592}, {0, 0}},
            {{0, 35, 34, 33}, {544, 543, 543}, {0, 0}},
            {{0, 64, 71, 2}, {578, 583, 549}, {0, 0}},
            {{0, 18, 86, 14}, {555, 591, 553}, {0, 0}},
            {{0, 91, 20, 82}, {596, 557, 587}, {0, 0}},
            {{0, 29, 87, 23}, {560, 592, 559}, {0, 0}},
            {{0, 80, 47, 51}, {653, 635, 638}, {0, 0}},
            {{0, 62, 52, 42}, {577, 568, 563}, {0, 0}},
            {{0, 23, 84, 29}, {559, 589, 560}, {0, 0}},
            {{0, 103, 98, 11}, {463, 459, 512}, {0, 0}},
            {{0, 9, 76, 103}, {510, 522, 463}, {0, 0}},
            {{0, 8, 27, 28}, {509, 514, 515}, {0, 0}},
            {{0, 52, 53, 42}, {568, 569, 563}, {0, 0}},
            {{0, 41, 45, 63}, {533, 535, 538}, {0, 0}},
            {{0, 69, 65, 59}, {581, 579, 575}, {0, 0}},
            {{0, 69, 54, 90}, {581, 570, 595}, {0, 0}},
            {{0, 18, 15, 86}, {555, 554, 591}, {0, 0}},
            {{0, 13, 14, 86}, {552, 553, 591}, {0, 0}},
            {{0, 2, 81, 64}, {549, 586, 578}, {0, 0}},
            {{0, 42, 58, 62}, {563, 574, 577}, {0, 0}},
            {{0, 99, 97, 28}, {451, 449, 515}, {0, 0}},
            {{0, 22, 75, 5}, {627, 649, 616}, {0, 0}},
            {{0, 17, 78, 15}, {622, 651, 620}, {0, 0}},
            {{0, 66, 87, 89}, {580, 592, 594}, {0, 0}},
            {{0, 47, 13, 51}, {635, 618, 638}, {0, 0}},
            {{0, 40, 15, 78}, {634, 620, 651}, {0, 0}},
            {{0, 22, 88, 40}, {627, 655, 634}, {0, 0}},
            {{0, 42, 53, 48}, {563, 569, 565}, {0, 0}},
            {{0, 30, 89, 60}, {561, 594, 576}, {0, 0}},
            {{0, 13, 88, 5}, {552, 593, 550}, {0, 0}},
            {{0, 87, 29, 60}, {592, 560, 576}, {0, 0}},
            {{0, 46, 101, 44}, {536, 503, 534}, {0, 0}},
            {{0, 89, 77, 66}, {656, 650, 644}, {0, 0}},
            {{0, 92, 48, 53}, {597, 565, 569}, {0, 0}},
            {{0, 15, 40, 88}, {620, 634, 655}, {0, 0}},
            {{0, 74, 61, 77}, {648, 641, 650}, {0, 0}},
            {{0, 40, 37, 22}, {634, 633, 627}, {0, 0}},
            {{0, 102, 3, 73}, {452, 506, 521}, {0, 0}},
            {{0, 21, 25, 17}, {626, 629, 622}, {0, 0}},
            {{0, 16, 23, 66}, {621, 628, 644}, {0, 0}},
            {{0, 15, 18, 17}, {620, 623, 622}, {0, 0}},
            {{0, 71, 90, 2}, {583, 595, 549}, {0, 0}},
            {{0, 38, 62, 58}, {562, 577, 574}, {0, 0}},
            {{0, 6, 95, 101}, {540, 504, 503}, {0, 0}},
            {{0, 101, 103, 76}, {457, 463, 522}, {0, 0}},
            {{0, 97, 96, 31}, {501, 502, 541}, {0, 0}},
            {{0, 5, 88, 22}, {616, 655, 627}, {0, 0}},
            {{0, 74, 89, 30}, {648, 656, 632}, {0, 0}},
            {{0, 94, 12, 84}, {599, 551, 589}, {0, 0}},
            {{0, 41, 63, 44}, {533, 538, 534}, {0, 0}},
            {{0, 44, 74, 41}, {534, 539, 533}, {0, 0}},
            {{0, 63, 46, 44}, {538, 536, 534}, {0, 0}},
            {{0, 3, 102, 99}, {506, 452, 451}, {0, 0}},
            {{0, 96, 100, 31}, {502, 505, 541}, {0, 0}},
            {{0, 60, 70, 30}, {576, 582, 561}, {0, 0}},
            {{0, 5, 51, 13}, {550, 567, 552}, {0, 0}},
            {{0, 88, 86, 15}, {593, 591, 554}, {0, 0}},
            {{0, 14, 85, 18}, {553, 590, 555}, {0, 0}},
            {{0, 87, 66, 23}, {592, 580, 559}, {0, 0}},
            {{0, 84, 23, 19}, {589, 559, 556}, {0, 0}},
            {{0, 99, 28, 27}, {451, 515, 514}, {0, 0}},
            {{0, 27, 3, 99}, {514, 506, 451}, {0, 0}},
            {{0, 83, 20, 94}, {588, 557, 599}, {0, 0}},
            {{0, 82, 21, 85}, {587, 558, 590}, {0, 0}},
            {{0, 22, 36, 50}, {601, 605, 609}, {0, 0}},
            {{0, 43, 41, 74}, {607, 606, 612}, {0, 0}},
            {{0, 39, 7, 8}, {517, 508, 509}, {0, 0}},
            {{0, 47, 80, 38}, {564, 585, 562}, {0, 0}},
            {{0, 14, 1, 85}, {553, 548, 590}, {0, 0}},
            {{0, 66, 79, 16}, {644, 652, 621}, {0, 0}},
            {{0, 24, 44, 4}, {513, 519, 507}, {0, 0}},
            {{0, 84, 12, 29}, {589, 551, 560}, {0, 0}},
            {{0, 101, 46, 6}, {503, 546, 540}, {0, 0}},
            {{0, 44, 61, 74}, {534, 537, 539}, {0, 0}},
            {{0, 82, 20, 83}, {587, 557, 588}, {0, 0}},
            {{0, 77, 89, 74}, {650, 656, 648}, {0, 0}},
            {{0, 32, 34, 39}, {527, 528, 532}, {0, 0}},
            {{0, 45, 41, 43}, {608, 606, 607}, {0, 0}},
            {{0, 67, 63, 45}, {547, 547, 545}, {0, 0}},
            {{0, 70, 64, 81}, {646, 642, 654}, {0, 0}},
            {{0, 28, 39, 8}, {515, 517, 509}, {0, 0}},
            {{0, 6, 100, 95}, {540, 505, 504}, {0, 0}},
            {{0, 39, 34, 36}, {532, 528, 530}, {0, 0}},
            {{0, 19, 0, 26}, {624, 614, 630}, {0, 0}},
            {{0, 36, 22, 39}, {530, 526, 532}, {0, 0}},
            {{0, 39, 97, 32}, {532, 501, 527}, {0, 0}},
            {{0, 4, 44, 76}, {507, 519, 522}, {0, 0}},
            {{0, 85, 21, 18}, {590, 558, 555}, {0, 0}},
            {{0, 50, 75, 22}, {609, 613, 601}, {0, 0}},
            {{0, 76, 9, 4}, {522, 510, 507}, {0, 0}},
            {{0, 39, 22, 37}, {532, 526, 531}, {0, 0}},
            {{0, 90, 71, 69}, {595, 583, 581}, {0, 0}},
            {{0, 39, 28, 97}, {517, 515, 449}, {0, 0}},
            {{0, 30, 68, 74}, {632, 645, 648}, {0, 0}},
            {{0, 70, 60, 64}, {646, 640, 642}, {0, 0}},
            {{0, 79, 66, 77}, {652, 644, 650}, {0, 0}},
            {{0, 69, 55, 54}, {581, 571, 570}, {0, 0}},
            {{0, 101, 76, 44}, {457, 522, 519}, {0, 0}},
            {{0, 55, 59, 93}, {571, 575, 598}, {0, 0}},
            {{0, 67, 45, 43}, {610, 608, 607}, {0, 0}},
            {{0, 10, 11, 98}, {511, 512, 459}, {0, 0}},
            {{0, 54, 57, 52}, {570, 573, 568}, {0, 0}},
            {{0, 16, 0, 19}, {621, 614, 624}, {0, 0}},
            {{0, 84, 19, 83}, {589, 556, 588}, {0, 0}},
            {{0, 33, 31, 100}, {603, 602, 505}, {0, 0}},
            {{0, 26, 21, 19}, {630, 626, 624}, {0, 0}},
            {{0, 26, 25, 21}, {630, 629, 626}, {0, 0}},
            {{0, 74, 68, 43}, {612, 611, 607}, {0, 0}},
            {{0, 100, 6, 67}, {505, 600, 610}, {0, 0}},
            {{0, 19, 23, 16}, {624, 628, 621}, {0, 0}},
            {{0, 17, 18, 21}, {622, 623, 626}, {0, 0}},
            {{0, 103, 11, 9}, {463, 512, 510}, {0, 0}},
            {{0, 59, 55, 69}, {575, 571, 581}, {0, 0}},
            {{0, 48, 49, 42}, {565, 566, 563}, {0, 0}},
            {{0, 91, 82, 85}, {596, 587, 590}, {0, 0}},
            {{0, 84, 83, 94}, {589, 588, 599}, {0, 0}},
            {{0, 85, 1, 91}, {590, 548, 596}, {0, 0}},
        },
        .prims07 = {
            {{7, 40, 78, 8}, {509, 524, 518, 508}},
            {{10, 98, 102, 73}, {521, 452, 459, 511}},
            {{2, 90, 62, 38}, {562, 577, 595, 549}},
            {{31, 33, 34, 32}, {542, 543, 543, 541}},
            {{43, 68, 100, 67}, {610, 505, 611, 607}},
            {{2, 38, 80, 81}, {586, 585, 562, 549}},
            {{51, 5, 30, 70}, {582, 561, 550, 567}},
            {{58, 42, 49, 47}, {564, 566, 563, 574}},
            {{49, 48, 1, 14}, {619, 615, 636, 637}},
            {{92, 72, 20, 91}, {657, 625, 647, 658}},
            {{37, 40, 7, 39}, {517, 508, 518, 516}},
            {{49, 14, 13, 47}, {635, 618, 619, 637}},
            {{62, 90, 54, 52}, {568, 570, 595, 577}},
            {{57, 56, 53, 52}, {568, 569, 572, 573}},
            {{71, 64, 65, 69}, {581, 579, 578, 583}},
            {{80, 51, 70, 81}, {654, 646, 638, 653}},
            {{6, 46, 63, 67}, {547, 547, 546, 540}},
            {{68, 30, 5, 75}, {649, 616, 632, 645}},
            {{24, 4, 79, 77}, {523, 525, 507, 513}},
            {{93, 94, 20, 72}, {647, 625, 660, 659}},
            {{50, 33, 100, 75}, {613, 505, 603, 609}},
            {{65, 29, 12, 59}, {639, 617, 631, 643}},
            {{61, 44, 24, 77}, {523, 513, 519, 520}},
            {{57, 54, 55, 56}, {572, 571, 570, 573}},
            {{65, 64, 60, 29}, {631, 640, 642, 643}},
            {{48, 92, 91, 1}, {615, 657, 658, 636}},
            {{59, 12, 94, 93}, {659, 660, 617, 639}},
            {{93, 72, 56, 55}, {571, 572, 584, 598}},
            {{92, 53, 56, 72}, {584, 572, 569, 597}},
        },
        .prims09 = {
            {{83, 19, 21, 82}, {663, 662, 661, 664}, {667, 666, 665, 668}, {{104, 171}, {102, 205}, {139, 205}, {137, 171}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3325, 487}, 0},
    },
    /* node 13: type 1, parent 12, next sibling -1, first child -1, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 65, .normal_base = 669, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
            .prim_count = {[6] = 9, [7] = 1, [8] = 84, [9] = 9},
            .bbox = {
                {-2049, -1017, 483, 0}, {2049, 3134, 3179, 0}, {-2049, -1017, 3179, 0},
                {-2049, -1017, 483, 0}, {2049, -1017, 3179, 0}, {-2049, 3134, 3179, 0},
            },
        },
        .vertices = {
            {-163, 671, 2473, 0}, {317, 1773, 2190, 0}, {863, 3049, 2534, 0}, {174, 954, 3179, 0},
            {-968, -761, 1232, 0}, {-1968, 705, 490, 0}, {1544, -332, 483, 0},
            {241, -1018, 1837, 0}, {968, -761, 1232, 0}, {1481, 2785, 2194, 0},
            {-863, 3049, 2534, 0}, {238, -55, 2378, 0}, {267, 377, 2552, 0}, {-1544, -332, 483, 0},
            {357, 2326, 2626, 0}, {113, 1859, 2580, 0}, {-238, -55, 2378, 0}, {-357, 2326, 2626, 0},
            {-406, 1184, 2422, 0}, {-241, -1018, 1837, 0}, {-317, 1773, 2190, 0},
            {-782, 328, 2073, 0}, {163, 671, 2473, 0}, {225, -205, 2174, 0}, {99, 737, 3070, 0},
            {137, 1376, 2774, 0}, {404, -876, 2049, 0}, {1968, 705, 490, 0}, {561, 1520, 2173, 0},
            {1332, 202, 1688, 0}, {1721, 2179, 1409, 0}, {-1481, 2785, 2194, 0},
            {470, 2136, 2453, 0}, {509, 794, 2339, 0}, {1149, 1044, 2253, 0}, {1659, 1335, 1845, 0},
            {0, 3134, 2614, 0}, {-267, 377, 2552, 0}, {0, 293, 2511, 0}, {0, 512, 2495, 0},
            {-1721, 2179, 1409, 0}, {-561, 1520, 2173, 0}, {-470, 2136, 2453, 0},
            {-509, 794, 2339, 0}, {-225, -205, 2174, 0}, {-99, 737, 3070, 0}, {-137, 1376, 2774, 0},
            {-174, 954, 3179, 0}, {-113, 1859, 2580, 0}, {-1149, 1044, 2253, 0},
            {782, 328, 2073, 0}, {0, 196, 2375, 0}, {0, 2196, 2666, 0}, {406, 1184, 2422, 0},
            {-404, -876, 2049, 0}, {-1332, 202, 1688, 0}, {-1656, 1335, 1845, 0},
            {1257, 1582, 2005, 0}, {-1257, 1582, 2005, 0}, {-2049, 1824, 560, 0},
            {2049, 1824, 560, 0}, {-1486, 2552, 2267, 0}, {1486, 2552, 2267, 0},
            {1071, 2553, 2550, 0}, {-1071, 2553, 2550, 0},
        },
        .group0 = { {{204, 127, 81, 0}, 63}, {
            {-226, 1012, 3963, 0}, {2159, -827, 3381, 0}, {1373, 708, 3794, 0},
            {2513, -39, 3234, 0}, {-2861, -2567, 1416, 0}, {-3756, -1032, 1267, 0},
            {3462, -1710, 1367, 0}, {2861, -2567, 1416, 0}, {3503, 222, 2111, 0},
            {-1373, 708, 3794, 0}, {1214, -1396, 3654, 0}, {1285, -1221, 3693, 0},
            {-3462, -1710, 1367, 0}, {1003, -861, 3877, 0}, {2044, -60, 3549, 0},
            {-1214, -1396, 3654, 0}, {-1003, -861, 3877, 0}, {-2019, 809, 3471, 0},
            {-2159, -827, 3381, 0}, {-1969, -1310, 3344, 0}, {226, 1012, 3963, 0},
            {1091, -1985, 3412, 0}, {1738, -3232, 1821, 0}, {2541, 1440, 2871, 0},
            {1602, -2092, 3136, 0}, {3757, -1035, 1263, 0}, {1827, 218, 3659, 0},
            {3043, -1543, 2267, 0}, {3657, 38, 1845, 0}, {-3503, 222, 2111, 0},
            {1065, -2108, 3346, 0}, {2634, -713, 3054, 0}, {1733, -439, 3685, 0},
            {3347, 40, 2360, 0}, {0, 250, 4088, 0}, {-1285, -1221, 3693, 0}, {0, -1583, 3778, 0},
            {0, 639, 4046, 0}, {-3657, 33, 1845, 0}, {-1827, 218, 3659, 0}, {-1065, -2108, 3346, 0},
            {-2634, -713, 3054, 0}, {-1091, -1985, 3412, 0}, {-1738, -3232, 1821, 0},
            {-2541, 1440, 2871, 0}, {-2513, -39, 3234, 0}, {-2044, -60, 3549, 0},
            {-1737, -439, 3684, 0}, {1969, -1310, 3344, 0}, {0, -2007, 3571, 0}, {0, -428, 4074, 0},
            {2019, 809, 3471, 0}, {-1602, -2092, 3136, 0}, {-3045, -1540, 2266, 0},
            {-3349, 38, 2358, 0}, {2053, 302, 3532, 0}, {-2056, 299, 3530, 0},
            {-3843, -263, 1393, 0}, {3845, -259, 1388, 0}, {-3276, -327, 2437, 0},
            {3276, -327, 2437, 0}, {1189, -839, 3829, 0}, {-1189, -839, 3829, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 63}, {
            {-226, 1012, 3963, 0}, {2159, -827, 3381, 0}, {1373, 708, 3794, 0},
            {2513, -39, 3234, 0}, {-2861, -2567, 1416, 0}, {-3756, -1032, 1267, 0},
            {3462, -1710, 1367, 0}, {2861, -2567, 1416, 0}, {3503, 222, 2111, 0},
            {-1373, 708, 3794, 0}, {1214, -1396, 3654, 0}, {1285, -1221, 3693, 0},
            {-3462, -1710, 1367, 0}, {1003, -861, 3877, 0}, {2044, -60, 3549, 0},
            {-1214, -1396, 3654, 0}, {-1003, -861, 3877, 0}, {-2019, 809, 3471, 0},
            {-2159, -827, 3381, 0}, {-1969, -1310, 3344, 0}, {226, 1012, 3963, 0},
            {1091, -1985, 3412, 0}, {1738, -3232, 1821, 0}, {2541, 1440, 2871, 0},
            {1602, -2092, 3136, 0}, {3757, -1035, 1263, 0}, {1827, 218, 3659, 0},
            {3043, -1543, 2267, 0}, {3657, 38, 1845, 0}, {-3503, 222, 2111, 0},
            {1065, -2108, 3346, 0}, {2634, -713, 3054, 0}, {1733, -439, 3685, 0},
            {3347, 40, 2360, 0}, {0, 250, 4088, 0}, {-1285, -1221, 3693, 0}, {0, -1583, 3778, 0},
            {0, 639, 4046, 0}, {-3657, 33, 1845, 0}, {-1827, 218, 3659, 0}, {-1065, -2108, 3346, 0},
            {-2634, -713, 3054, 0}, {-1091, -1985, 3412, 0}, {-1738, -3232, 1821, 0},
            {-2541, 1440, 2871, 0}, {-2513, -39, 3234, 0}, {-2044, -60, 3549, 0},
            {-1737, -439, 3684, 0}, {1969, -1310, 3344, 0}, {0, -2007, 3571, 0}, {0, -428, 4074, 0},
            {2019, 809, 3471, 0}, {-1602, -2092, 3136, 0}, {-3045, -1540, 2266, 0},
            {-3349, 38, 2358, 0}, {2053, 302, 3532, 0}, {-2056, 299, 3530, 0},
            {-3843, -263, 1393, 0}, {3845, -259, 1388, 0}, {-3276, -327, 2437, 0},
            {3276, -327, 2437, 0}, {1189, -839, 3829, 0}, {-1189, -839, 3829, 0},
        } },
        .group2 = { {{204, 127, 81, 0}, 12}, {
            {-2861, -2567, 1416, 0}, {1017, -3614, 1638, 0}, {2861, -2567, 1416, 0},
            {3503, 222, 2111, 0}, {-1017, -3614, 1638, 0}, {1602, -2092, 3136, 0},
            {3657, 38, 1845, 0}, {-3503, 222, 2111, 0}, {-3657, 33, 1845, 0},
            {-1602, -2092, 3136, 0}, {-3276, -327, 2437, 0}, {3276, -327, 2437, 0},
        } },
        .group3 = { {{103, 48, 10, 0}, 5}, {
            {-1130, -1680, 307, 0}, {1130, -1680, 307, 0}, {869, -1616, 910, 0}, {0, -1968, 568, 0},
            {-869, -1616, 910, 0},
        } },
        .group4 = { {{103, 48, 10, 0}, 6}, {
            {-1130, -1680, 307, 0}, {1130, -1680, 307, 0}, {869, -1616, 910, 0},
            {1317, -356, 1527, 0}, {-1317, -356, 1527, 0}, {-869, -1616, 910, 0},
        } },
        .prims06 = {
            {{0, 8, 7, 26}, {797, 796, 800}, {0, 0}},
            {{0, 54, 19, 4}, {804, 799, 795}, {0, 0}},
            {{0, 39, 45, 24}, {810, 811, 809}, {0, 0}},
            {{0, 61, 40, 31}, {805, 803, 802}, {0, 0}},
            {{0, 24, 33, 22}, {814, 815, 813}, {0, 0}},
            {{0, 39, 24, 22}, {810, 809, 808}, {0, 0}},
            {{0, 0, 45, 39}, {807, 811, 810}, {0, 0}},
            {{0, 0, 43, 45}, {812, 816, 817}, {0, 0}},
            {{0, 9, 30, 62}, {798, 801, 806}, {0, 0}},
        },
        .prims07 = {
            {{7, 19, 54, 26}, {800, 804, 799, 796}},
        },
        .prims08 = {
            {{0, 49, 43, 21}, {716, 710, 688}, {779, 773, 751}, {{111, 34}, {79, 40}, {88, 56}}, 0x20, 0},
            {{0, 5, 56, 55}, {674, 723, 722}, {737, 786, 785}, {{42, 81}, {14, 75}, {7, 101}}, 0x20, 0},
            {{0, 54, 4, 55}, {721, 673, 722}, {784, 736, 785}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 55, 13, 5}, {722, 681, 674}, {785, 744, 737}, {{0, 254}, {0, 254}, {0, 254}}, 0x20, 0},
            {{0, 57, 34, 53}, {724, 701, 720}, {787, 764, 783}, {{8, 59}, {5, 68}, {2, 65}}, 0x20, 0},
            {{0, 18, 49, 58}, {686, 716, 725}, {749, 779, 788}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 53, 28, 57}, {720, 695, 724}, {783, 758, 787}, {{0, 48}, {0, 50}, {0, 64}}, 0x20, 0},
            {{0, 25, 28, 53}, {692, 695, 720}, {755, 758, 783}, {{0, 64}, {0, 50}, {9, 55}}, 0x20, 0},
            {{0, 18, 41, 46}, {686, 708, 713}, {749, 771, 776}, {{0, 64}, {0, 50}, {9, 55}}, 0x20, 0},
            {{0, 18, 43, 49}, {686, 710, 716}, {749, 773, 779}, {{0, 64}, {0, 79}, {0, 70}}, 0x20, 0},
            {{0, 59, 56, 5}, {726, 723, 674}, {789, 786, 737}, {{31, 46}, {14, 75}, {42, 81}}, 0x20, 0},
            {{0, 64, 42, 41}, {731, 709, 708}, {794, 772, 771}, {{164, 42}, {138, 59}, {145, 87}}, 0x20, 0},
            {{0, 63, 57, 28}, {730, 724, 695}, {793, 787, 758}, {{62, 5}, {78, 47}, {43, 51}}, 0x20, 0},
            {{0, 34, 35, 29}, {701, 702, 696}, {764, 765, 759}, {{0, 86}, {14, 75}, {7, 101}}, 0x20, 0},
            {{0, 52, 14, 15}, {719, 682, 683}, {782, 745, 746}, {{106, 66}, {123, 48}, {113, 72}}, 0x20, 0},
            {{0, 55, 56, 49}, {722, 723, 716}, {785, 786, 779}, {{7, 101}, {14, 75}, {0, 86}}, 0x20, 0},
            {{0, 49, 21, 55}, {716, 688, 722}, {779, 751, 785}, {{111, 34}, {88, 56}, {113, 56}}, 0x20, 0},
            {{0, 14, 52, 36}, {682, 719, 703}, {745, 782, 766}, {{123, 48}, {106, 66}, {109, 24}}, 0x20, 0},
            {{0, 64, 10, 36}, {731, 678, 703}, {794, 741, 766}, {{137, 32}, {128, 20}, {109, 24}}, 0x20, 0},
            {{0, 57, 63, 62}, {724, 730, 729}, {787, 793, 792}, {{78, 47}, {62, 5}, {82, 0}}, 0x20, 0},
            {{0, 29, 35, 27}, {696, 702, 694}, {759, 765, 757}, {{7, 101}, {14, 75}, {42, 81}}, 0x20, 0},
            {{0, 15, 48, 52}, {683, 715, 719}, {746, 778, 782}, {{21, 34}, {10, 34}, {16, 22}}, 0x20, 0},
            {{0, 48, 17, 52}, {715, 685, 719}, {778, 748, 782}, {{113, 72}, {123, 48}, {106, 66}}, 0x20, 0},
            {{0, 36, 2, 63}, {703, 671, 730}, {766, 734, 793}, {{109, 24}, {128, 20}, {137, 32}}, 0x20, 0},
            {{0, 12, 50, 51}, {680, 717, 718}, {743, 780, 781}, {{68, 48}, {88, 56}, {52, 66}}, 0x20, 0},
            {{0, 53, 33, 25}, {720, 700, 692}, {783, 763, 755}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 63, 32, 14}, {730, 699, 682}, {793, 762, 745}, {{137, 32}, {126, 51}, {123, 48}}, 0x20, 0},
            {{0, 25, 15, 28}, {692, 683, 695}, {755, 746, 758}, {{0, 50}, {10, 34}, {9, 55}}, 0x20, 0},
            {{0, 33, 3, 25}, {700, 672, 692}, {763, 735, 755}, {{9, 55}, {7, 69}, {0, 79}}, 0x20, 0},
            {{0, 33, 24, 3}, {700, 691, 672}, {763, 754, 735}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 57, 62, 30}, {724, 729, 697}, {787, 792, 760}, {{78, 47}, {82, 0}, {102, 33}}, 0x20, 0},
            {{0, 9, 60, 30}, {677, 727, 697}, {740, 790, 760}, {{0, 37}, {31, 46}, {18, 50}}, 0x20, 0},
            {{0, 27, 6, 29}, {694, 675, 696}, {757, 738, 759}, {{0, 254}, {0, 254}, {0, 254}}, 0x20, 0},
            {{0, 51, 50, 11}, {718, 717, 679}, {781, 780, 742}, {{52, 66}, {88, 56}, {56, 82}}, 0x20, 0},
            {{0, 50, 23, 11}, {717, 690, 679}, {780, 753, 742}, {{41, 0}, {26, 15}, {27, 0}}, 0x20, 0},
            {{0, 41, 58, 64}, {708, 725, 731}, {771, 788, 794}, {{145, 87}, {180, 83}, {164, 42}}, 0x20, 0},
            {{0, 35, 34, 57}, {702, 701, 724}, {765, 764, 787}, {{14, 75}, {0, 86}, {0, 70}}, 0x20, 0},
            {{0, 17, 42, 64}, {685, 709, 731}, {748, 772, 794}, {{123, 48}, {126, 51}, {137, 32}}, 0x20, 0},
            {{0, 26, 23, 50}, {693, 690, 717}, {756, 753, 780}, {{28, 34}, {26, 15}, {41, 0}}, 0x20, 0},
            {{0, 58, 49, 56}, {725, 716, 723}, {788, 779, 786}, {{0, 70}, {0, 86}, {14, 75}}, 0x20, 0},
            {{0, 12, 22, 33}, {680, 689, 700}, {743, 752, 763}, {{0, 79}, {8, 84}, {3, 95}}, 0x20, 0},
            {{0, 30, 60, 35}, {697, 727, 702}, {760, 790, 765}, {{18, 50}, {31, 46}, {14, 75}}, 0x20, 0},
            {{0, 29, 8, 26}, {696, 676, 693}, {759, 739, 756}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 32, 15, 14}, {699, 683, 682}, {762, 746, 745}, {{126, 51}, {113, 72}, {123, 48}}, 0x20, 0},
            {{0, 15, 1, 28}, {683, 670, 695}, {746, 733, 758}, {{0, 50}, {1, 40}, {10, 34}}, 0x20, 0},
            {{0, 37, 21, 43}, {704, 688, 710}, {767, 751, 773}, {{68, 48}, {88, 56}, {79, 40}}, 0x20, 0},
            {{0, 20, 42, 48}, {687, 709, 715}, {750, 772, 778}, {{1, 40}, {0, 20}, {10, 34}}, 0x20, 0},
            {{0, 56, 59, 40}, {723, 726, 707}, {786, 789, 770}, {{14, 75}, {31, 46}, {18, 50}}, 0x20, 0},
            {{0, 61, 64, 58}, {728, 731, 725}, {791, 794, 788}, {{184, 37}, {164, 42}, {180, 83}}, 0x20, 0},
            {{0, 42, 20, 41}, {709, 687, 708}, {772, 750, 771}, {{138, 59}, {134, 75}, {145, 87}}, 0x20, 0},
            {{0, 58, 41, 18}, {725, 708, 686}, {788, 771, 749}, {{0, 48}, {0, 50}, {0, 64}}, 0x20, 0},
            {{0, 34, 33, 53}, {701, 700, 720}, {764, 763, 783}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 41, 20, 48}, {708, 687, 715}, {771, 750, 778}, {{0, 50}, {1, 40}, {10, 34}}, 0x20, 0},
            {{0, 36, 17, 64}, {703, 685, 731}, {766, 748, 794}, {{109, 24}, {123, 48}, {137, 32}}, 0x20, 0},
            {{0, 28, 1, 32}, {695, 670, 699}, {758, 733, 762}, {{43, 51}, {32, 39}, {36, 22}}, 0x20, 0},
            {{0, 63, 14, 36}, {730, 682, 703}, {793, 745, 766}, {{137, 32}, {123, 48}, {109, 24}}, 0x20, 0},
            {{0, 17, 48, 42}, {685, 715, 709}, {748, 778, 772}, {{123, 48}, {113, 72}, {126, 51}}, 0x20, 0},
            {{0, 43, 0, 37}, {710, 669, 704}, {773, 732, 767}, {{0, 79}, {8, 84}, {3, 95}}, 0x20, 0},
            {{0, 55, 21, 54}, {722, 688, 721}, {785, 751, 784}, {{113, 56}, {88, 56}, {103, 84}}, 0x20, 0},
            {{0, 35, 57, 30}, {702, 724, 697}, {765, 787, 760}, {{14, 75}, {0, 70}, {18, 50}}, 0x20, 0},
            {{0, 21, 44, 54}, {688, 711, 721}, {751, 774, 784}, {{41, 0}, {26, 15}, {28, 34}}, 0x20, 0},
            {{0, 16, 44, 21}, {684, 711, 688}, {747, 774, 751}, {{27, 0}, {26, 15}, {41, 0}}, 0x20, 0},
            {{0, 16, 21, 51}, {684, 688, 718}, {747, 751, 781}, {{56, 82}, {88, 56}, {52, 66}}, 0x20, 0},
            {{0, 15, 32, 1}, {683, 699, 670}, {746, 762, 733}, {{118, 66}, {131, 46}, {125, 80}}, 0x20, 0},
            {{0, 6, 8, 29}, {675, 676, 696}, {738, 739, 759}, {{94, 127}, {64, 146}, {77, 111}}, 0x20, 0},
            {{0, 40, 59, 31}, {707, 726, 698}, {770, 789, 761}, {{18, 50}, {31, 46}, {0, 37}}, 0x20, 0},
            {{0, 37, 38, 51}, {704, 705, 718}, {767, 768, 781}, {{68, 48}, {52, 48}, {52, 66}}, 0x20, 0},
            {{0, 33, 50, 12}, {700, 717, 680}, {763, 780, 743}, {{79, 40}, {88, 56}, {68, 48}}, 0x20, 0},
            {{0, 40, 58, 56}, {707, 725, 723}, {770, 788, 786}, {{18, 50}, {0, 70}, {14, 75}}, 0x20, 0},
            {{0, 40, 61, 58}, {707, 728, 725}, {770, 791, 788}, {{204, 70}, {184, 37}, {180, 83}}, 0x20, 0},
            {{0, 28, 32, 63}, {695, 699, 730}, {758, 762, 793}, {{43, 51}, {36, 22}, {62, 5}}, 0x20, 0},
            {{0, 47, 45, 43}, {714, 712, 710}, {777, 775, 773}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 46, 47, 43}, {713, 714, 710}, {776, 777, 773}, {{9, 55}, {7, 69}, {0, 79}}, 0x20, 0},
            {{0, 41, 48, 46}, {708, 715, 713}, {771, 778, 776}, {{0, 50}, {10, 34}, {9, 55}}, 0x20, 0},
            {{0, 46, 43, 18}, {713, 710, 686}, {776, 773, 749}, {{9, 55}, {0, 79}, {0, 64}}, 0x20, 0},
            {{0, 35, 60, 27}, {702, 727, 694}, {765, 790, 757}, {{14, 75}, {31, 46}, {42, 81}}, 0x20, 0},
            {{0, 51, 21, 37}, {718, 688, 704}, {781, 751, 767}, {{52, 66}, {88, 56}, {68, 48}}, 0x20, 0},
            {{0, 26, 50, 29}, {693, 717, 696}, {756, 780, 759}, {{103, 84}, {88, 56}, {113, 56}}, 0x20, 0},
            {{0, 55, 4, 13}, {722, 673, 681}, {785, 736, 744}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 36, 52, 17}, {703, 719, 685}, {766, 782, 748}, {{109, 24}, {106, 66}, {123, 48}}, 0x20, 0},
            {{0, 50, 33, 34}, {717, 700, 701}, {780, 763, 764}, {{88, 56}, {79, 40}, {111, 34}}, 0x20, 0},
            {{0, 29, 50, 34}, {696, 717, 701}, {759, 780, 764}, {{113, 56}, {88, 56}, {111, 34}}, 0x20, 0},
            {{0, 38, 12, 51}, {705, 680, 718}, {768, 743, 781}, {{52, 48}, {68, 48}, {52, 66}}, 0x20, 0},
            {{0, 16, 51, 11}, {684, 718, 679}, {747, 781, 742}, {{48, 82}, {52, 66}, {56, 82}}, 0x20, 0},
        },
        .prims09 = {
            {{44, 23, 26, 54}, {721, 693, 690, 711}, {784, 756, 753, 774}, {{8, 34}, {28, 34}, {26, 15}, {10, 15}}, 0x20, 0, {0, 0}},
            {{44, 16, 11, 23}, {690, 679, 684, 711}, {753, 742, 747, 774}, {{26, 15}, {27, 0}, {8, 0}, {10, 15}}, 0x20, 0, {0, 0}},
            {{48, 15, 25, 46}, {713, 692, 683, 715}, {776, 755, 746, 778}, {{7, 69}, {24, 69}, {22, 55}, {9, 55}}, 0x20, 0, {0, 0}},
            {{39, 22, 12, 38}, {705, 680, 689, 706}, {768, 743, 752, 769}, {{0, 111}, {0, 62}, {0, 87}, {0, 127}}, 0x20, 0, {0, 0}},
            {{62, 63, 2, 9}, {677, 671, 730, 729}, {740, 734, 793, 792}, {{145, 19}, {128, 20}, {137, 32}, {147, 27}}, 0x20, 0, {0, 0}},
            {{61, 31, 10, 64}, {731, 678, 698, 728}, {794, 741, 761, 791}, {{137, 32}, {128, 20}, {145, 19}, {147, 27}}, 0x20, 0, {0, 0}},
            {{39, 38, 37, 0}, {669, 704, 705, 706}, {732, 767, 768, 769}, {{0, 62}, {0, 87}, {0, 127}, {0, 111}}, 0x20, 0, {0, 0}},
            {{45, 47, 3, 24}, {691, 672, 714, 712}, {754, 735, 777, 775}, {{24, 69}, {22, 55}, {9, 55}, {7, 69}}, 0x20, 0, {0, 0}},
            {{46, 25, 3, 47}, {714, 672, 692, 713}, {777, 735, 755, 776}, {{7, 69}, {24, 69}, {22, 55}, {9, 55}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 818, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
            .prim_count = {[6] = 37, [7] = 5, [8] = 5, [9] = 3},
            .bbox = {
                {-1312, -6718, -1730, 0}, {2150, 1624, 2123, 0}, {-1370, -6718, -1666, 0},
                {2111, -6718, -1752, 0}, {-1277, -6718, 2148, 0}, {-1370, 1624, -1666, 0},
            },
        },
        .vertices = {
            {1629, -378, -1568, 0}, {1980, -4976, -174, 0}, {1606, -4402, -1499, 0},
            {-120, -4402, -1690, 0}, {1487, -5206, 1427, 0}, {1727, -6718, -174, 0},
            {451, -5178, 1758, 0}, {47, -6093, -1343, 0}, {1223, -6093, -1152, 0},
            {-465, -6718, 78, 0}, {2150, -790, -174, 0}, {1609, -1064, 1604, 0},
            {1841, -3739, -174, 0}, {1577, -2814, -1221, 0}, {1347, -3270, 1037, 0},
            {451, -2285, 1420, 0}, {1512, 766, -281, 0}, {1251, 719, -1160, 0},
            {1299, 708, 1033, 0}, {858, 421, -1461, 0}, {525, 198, 1739, 0}, {-61, -1384, 1890, 0},
            {608, -1343, 1923, 0}, {-314, -4848, 1359, 0}, {-797, -3993, 78, 0},
            {125, -1497, -1515, 0}, {-716, -788, 176, 0}, {1225, -1168, -1731, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 26}, {
            {3133, 877, -3684, 0}, {4911, -189, -78, 0}, {2777, -132, -4053, 0},
            {-3042, -185, -3856, 0}, {3738, 401, 3166, 0}, {4811, -908, -440, 0},
            {-313, 570, 4872, 0}, {-2478, -1054, -4112, 0}, {2768, -1143, -3898, 0},
            {-4869, -644, -187, 0}, {3562, 133, 3385, 0}, {4883, -224, 519, 0},
            {3505, -348, -3428, 0}, {3003, -707, 3826, 0}, {-1011, -785, 4746, 0},
            {2317, 3153, -2975, 0}, {3049, 2981, 2444, 0}, {374, 1126, -4770, 0},
            {993, 1815, 4459, 0}, {2975, -949, 3796, 0}, {428, -803, 4830, 0},
            {-3849, 219, 3049, 0}, {-4907, -264, -100, 0}, {-723, 43, -4862, 0},
            {-4307, 1811, 1526, 0}, {403, -198, -4895, 0},
        } },
        .group1 = { {{191, 191, 183, 0}, 8}, {
            {3133, 877, -3684, 0}, {4869, 655, -161, 0}, {3562, 133, 3385, 0}, {4883, -224, 519, 0},
            {3505, -348, -3428, 0}, {3210, 3718, -175, 0}, {2317, 3153, -2975, 0},
            {3049, 2981, 2444, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 13}, {
            {2611, 731, -3070, 0}, {3115, 334, 2639, 0}, {4009, -757, -367, 0},
            {-261, 475, 4060, 0}, {-4058, -536, -156, 0}, {4057, 546, -134, 0},
            {2968, 111, 2820, 0}, {4069, -186, 433, 0}, {2921, -290, -2857, 0},
            {2675, 3099, -145, 0}, {1931, 2628, -2479, 0}, {2541, 2485, 2036, 0},
            {-3208, 183, 2541, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 3590), BAG2_COPY_OUT(23, 3607), BAG2_COPY_OUT(9, 3593),
            BAG2_COPY_OUT(7, 3591), BAG2_COPY_OUT(8, 3592), BAG2_COPY_OUT(5, 3589),
            BAG2_COPY_OUT(4, 3588),
        },
        .copy_in = {
            BAG2_COPY_IN(2560, 28), BAG2_COPY_IN(2577, 29), BAG2_COPY_IN(2570, 30),
            BAG2_COPY_IN(2566, 31), BAG2_COPY_IN(2574, 32), BAG2_COPY_IN(2565, 33),
            BAG2_COPY_IN(2576, 34), BAG2_COPY_IN(2563, 35), BAG2_COPY_IN(2564, 36),
        },
        .prims06 = {
            {{0, 33, 20, 22}, {410, 836, 838}, {0, 0}},
            {{0, 11, 22, 20}, {828, 838, 836}, {0, 0}},
            {{0, 4, 6, 15}, {822, 824, 832}, {0, 0}},
            {{0, 15, 26, 21}, {832, 842, 837}, {0, 0}},
            {{0, 3, 25, 26}, {821, 841, 842}, {0, 0}},
            {{0, 0, 17, 19}, {818, 833, 835}, {0, 0}},
            {{0, 19, 32, 35}, {835, 437, 433}, {0, 0}},
            {{0, 17, 32, 19}, {833, 437, 835}, {0, 0}},
            {{0, 26, 25, 31}, {842, 841, 434}, {0, 0}},
            {{0, 20, 18, 11}, {836, 834, 828}, {0, 0}},
            {{0, 22, 11, 14}, {838, 828, 831}, {0, 0}},
            {{0, 29, 18, 20}, {440, 834, 836}, {0, 0}},
            {{0, 19, 25, 27}, {835, 841, 843}, {0, 0}},
            {{0, 12, 14, 11}, {829, 831, 828}, {0, 0}},
            {{0, 13, 0, 27}, {830, 818, 843}, {0, 0}},
            {{0, 2, 13, 25}, {820, 830, 841}, {0, 0}},
            {{0, 15, 6, 23}, {832, 824, 839}, {0, 0}},
            {{0, 26, 24, 3}, {842, 840, 821}, {0, 0}},
            {{0, 4, 1, 5}, {822, 819, 823}, {0, 0}},
            {{0, 26, 23, 24}, {842, 839, 840}, {0, 0}},
            {{0, 9, 24, 23}, {827, 840, 839}, {0, 0}},
            {{0, 25, 3, 2}, {841, 821, 820}, {0, 0}},
            {{0, 15, 14, 4}, {832, 831, 822}, {0, 0}},
            {{0, 21, 30, 36}, {837, 436, 409}, {0, 0}},
            {{0, 21, 26, 34}, {837, 842, 439}, {0, 0}},
            {{0, 35, 31, 25}, {433, 434, 841}, {0, 0}},
            {{0, 35, 25, 19}, {433, 841, 835}, {0, 0}},
            {{0, 33, 29, 20}, {410, 440, 836}, {0, 0}},
            {{0, 21, 22, 15}, {837, 838, 832}, {0, 0}},
            {{0, 21, 36, 33}, {837, 409, 410}, {0, 0}},
            {{0, 31, 34, 26}, {434, 439, 842}, {0, 0}},
            {{0, 34, 30, 21}, {439, 436, 837}, {0, 0}},
            {{0, 27, 25, 13}, {843, 841, 830}, {0, 0}},
            {{0, 27, 0, 19}, {843, 818, 835}, {0, 0}},
            {{0, 14, 15, 22}, {831, 832, 838}, {0, 0}},
            {{0, 23, 26, 15}, {839, 842, 832}, {0, 0}},
            {{0, 22, 21, 33}, {838, 837, 410}, {0, 0}},
        },
        .prims07 = {
            {{7, 8, 2, 3}, {821, 820, 826, 825}},
            {{12, 13, 2, 1}, {819, 820, 830, 829}},
            {{12, 1, 4, 14}, {831, 822, 819, 829}},
            {{8, 5, 1, 2}, {820, 819, 823, 826}},
            {{7, 3, 24, 9}, {827, 840, 821, 825}},
        },
        .prims08 = {
            {{0, 18, 16, 10}, {851, 849, 845}, {863, 861, 857}, {{242, 27}, {230, 30}, {227, 48}}, 0x20, 6},
            {{0, 13, 12, 10}, {848, 847, 845}, {860, 859, 857}, {{215, 68}, {228, 79}, {227, 48}}, 0x20, 6},
            {{0, 11, 10, 12}, {846, 845, 847}, {858, 857, 859}, {{246, 53}, {227, 48}, {228, 79}}, 0x20, 6},
            {{0, 10, 11, 18}, {845, 846, 851}, {857, 858, 863}, {{227, 48}, {246, 53}, {242, 27}}, 0x20, 6},
            {{0, 10, 0, 13}, {845, 844, 848}, {857, 852, 860}, {{227, 48}, {210, 43}, {215, 68}}, 0x20, 6},
        },
        .prims09 = {
            {{17, 0, 10, 16}, {849, 845, 844, 850}, {861, 857, 852, 862}, {{230, 30}, {227, 48}, {210, 43}, {213, 30}}, 0x20, 6, {0, 0}},
            {{17, 16, 28, 32}, {437, 431, 849, 850}, {428, 419, 861, 862}, {{210, 9}, {225, 4}, {230, 30}, {213, 30}}, 0x20, 6, {0, 0}},
            {{18, 29, 28, 16}, {849, 431, 440, 851}, {861, 419, 429, 863}, {{230, 30}, {225, 4}, {244, 9}, {242, 27}}, 0x20, 6, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4009, 1252, -1382}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 865, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[5] = 6, [6] = 2, [7] = 1, [8] = 23, [9] = 4},
            .bbox = {
                {-1417, -6232, -1394, 0}, {1580, 2057, 2144, 0}, {-1417, -6232, -1394, 0},
                {1580, -6232, -1394, 0}, {-1417, -6232, 2144, 0}, {-1417, 2057, -1394, 0},
            },
        },
        .vertices = {
            {746, 401, -742, 0}, {1115, -6233, 226, 0}, {745, -6233, -898, 0},
            {-578, -6233, 1505, 0}, {-948, -6233, 226, 0}, {-578, -6233, -898, 0},
            {745, -6233, 1505, 0}, {-495, 401, -933, 0}, {647, -327, 1249, 0},
            {1581, -1900, 212, 0}, {945, -1596, -1045, 0}, {-1031, -2153, 1719, 0},
            {-1378, -1900, 464, 0}, {-845, -1596, -1237, 0}, {1020, -2153, 1801, 0},
            {1569, -5194, 123, 0}, {1032, -5194, -1395, 0}, {-882, -5194, 1912, 0},
            {-1418, -5194, 123, 0}, {-882, -5194, -1395, 0}, {946, -5194, 1912, 0},
            {-137, -1005, 1520, 0}, {-683, -383, 1192, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 12}, {
            {4550, -1858, -18, 0}, {2516, -2397, -3476, 0}, {-2636, -2174, 3534, 0},
            {-4493, -1991, -85, 0}, {-2499, -2427, -3467, 0}, {2652, -2036, 3603, 0},
            {4820, -960, -14, 0}, {2825, -617, -3975, 0}, {-2321, -810, 4256, 0},
            {-4810, -1007, -90, 0}, {-2795, -1175, -3869, 0}, {2816, -1017, 3898, 0},
        } },
        .group1 = { {{191, 191, 183, 0}, 10}, {
            {2951, 478, -3902, 0}, {-2549, 495, -4174, 0}, {4869, 416, -532, 0},
            {3275, 697, -3598, 0}, {-4894, 458, -9, 0}, {-2719, 736, -4028, 0},
            {4820, -960, -14, 0}, {2825, -617, -3975, 0}, {-4810, -1007, -90, 0},
            {-2795, -1175, -3869, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {2459, 398, -3252, 0}, {-2124, 412, -3478, 0}, {4057, 347, -443, 0},
            {2730, 581, -2998, 0}, {-4078, 382, -8, 0}, {-2266, 613, -3357, 0},
            {4017, -800, -12, 0}, {2354, -514, -3312, 0}, {-4008, -839, -75, 0},
            {-2329, -979, -3224, 0},
        } },
        .group3 = { {{191, 191, 183, 0}, 11}, {
            {3180, 123, 3746, 0}, {4869, 416, -532, 0}, {-2821, 1006, 3897, 0}, {-4894, 458, -9, 0},
            {2179, 902, 4313, 0}, {4820, -960, -14, 0}, {-2321, -810, 4256, 0},
            {-4810, -1007, -90, 0}, {2816, -1017, 3898, 0}, {-420, -72, 4897, 0},
            {-3491, 405, 3437, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 11}, {
            {2650, 103, 3121, 0}, {4057, 347, -443, 0}, {-2351, 838, 3248, 0}, {-4078, 382, -8, 0},
            {1816, 752, 3594, 0}, {4017, -800, -12, 0}, {-1934, -675, 3547, 0},
            {-4008, -839, -75, 0}, {2347, -848, 3248, 0}, {-350, -60, 4081, 0},
            {-2909, 338, 2864, 0},
        } },
        .group5 = { {{191, 191, 183, 0}, 2}, {
            {2951, 478, -3902, 0}, {-2549, 495, -4174, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 3843), BAG2_COPY_OUT(4, 3844), BAG2_COPY_OUT(5, 3845),
            BAG2_COPY_OUT(2, 3842), BAG2_COPY_OUT(1, 3841), BAG2_COPY_OUT(6, 3846),
        },
        .copy_in = {
            BAG2_COPY_IN(3588, 23), BAG2_COPY_IN(3589, 24), BAG2_COPY_IN(3590, 25),
            BAG2_COPY_IN(3591, 26), BAG2_COPY_IN(3592, 27), BAG2_COPY_IN(3607, 28),
            BAG2_COPY_IN(3593, 29),
        },
        .prims05 = {
            {{3, 4, 18, 17}, {873, 874, 868, 867}, {{12, 153}, {9, 153}, {9, 157}, {12, 157}}, 0x00, 2, {0, 0}},
            {{6, 3, 17, 20}, {876, 873, 867, 870}, {{12, 153}, {9, 153}, {9, 157}, {12, 157}}, 0x00, 2, {0, 0}},
            {{6, 20, 15, 1}, {865, 871, 876, 870}, {{12, 157}, {12, 153}, {9, 153}, {9, 157}}, 0x00, 2, {0, 0}},
            {{2, 1, 15, 16}, {872, 871, 865, 866}, {{12, 153}, {9, 153}, {9, 157}, {12, 157}}, 0x00, 2, {0, 0}},
            {{2, 16, 19, 5}, {869, 875, 872, 866}, {{12, 157}, {12, 153}, {9, 153}, {9, 157}}, 0x00, 2, {0, 0}},
            {{5, 19, 18, 4}, {868, 874, 875, 869}, {{12, 157}, {12, 153}, {9, 153}, {9, 157}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 29, 7, 26}, {827, 920, 825}, {0, 0}},
            {{0, 27, 0, 24}, {826, 919, 823}, {0, 0}},
        },
        .prims07 = {
            {{27, 26, 7, 0}, {919, 920, 825, 826}},
        },
        .prims08 = {
            {{0, 24, 0, 10}, {823, 877, 880}, {854, 887, 890}, {{3, 105}, {15, 103}, {15, 121}}, 0x20, 2},
            {{0, 29, 12, 13}, {827, 881, 882}, {856, 891, 892}, {{46, 105}, {45, 123}, {30, 121}}, 0x20, 2},
            {{0, 13, 19, 16}, {882, 886, 884}, {892, 896, 894}, {{30, 121}, {30, 152}, {16, 152}}, 0x20, 2},
            {{0, 9, 10, 16}, {879, 880, 884}, {889, 890, 894}, {{2, 123}, {15, 121}, {16, 152}}, 0x20, 2},
            {{0, 24, 9, 14}, {823, 898, 901}, {854, 909, 912}, {{46, 105}, {45, 123}, {31, 126}}, 0x20, 2},
            {{0, 14, 20, 17}, {901, 905, 903}, {912, 916, 914}, {{31, 126}, {30, 152}, {16, 152}}, 0x20, 2},
            {{0, 21, 8, 14}, {906, 897, 901}, {917, 908, 912}, {{21, 116}, {31, 110}, {31, 126}}, 0x20, 2},
            {{0, 14, 11, 21}, {901, 899, 906}, {912, 910, 917}, {{31, 126}, {14, 126}, {21, 116}}, 0x20, 2},
            {{0, 23, 8, 21}, {822, 897, 906}, {853, 908, 917}, {{30, 92}, {31, 110}, {21, 116}}, 0x20, 2},
            {{0, 21, 25, 23}, {906, 824, 822}, {917, 855, 853}, {{21, 116}, {22, 92}, {30, 92}}, 0x20, 2},
            {{0, 17, 11, 14}, {903, 899, 901}, {914, 910, 912}, {{16, 152}, {14, 126}, {31, 126}}, 0x20, 2},
            {{0, 16, 15, 9}, {884, 883, 879}, {894, 893, 889}, {{16, 152}, {3, 152}, {2, 123}}, 0x20, 2},
            {{0, 16, 10, 13}, {884, 880, 882}, {894, 890, 892}, {{16, 152}, {15, 121}, {30, 121}}, 0x20, 2},
            {{0, 13, 7, 29}, {882, 878, 827}, {892, 888, 856}, {{30, 121}, {28, 103}, {46, 105}}, 0x20, 2},
            {{0, 11, 12, 29}, {899, 900, 827}, {910, 911, 856}, {{14, 126}, {3, 123}, {3, 105}}, 0x20, 2},
            {{0, 11, 29, 22}, {899, 827, 907}, {910, 856, 918}, {{14, 126}, {3, 105}, {13, 110}}, 0x20, 2},
            {{0, 14, 8, 24}, {901, 897, 823}, {912, 908, 854}, {{31, 126}, {31, 110}, {46, 105}}, 0x20, 2},
            {{0, 10, 9, 24}, {880, 879, 823}, {890, 889, 854}, {{15, 121}, {2, 123}, {3, 105}}, 0x20, 2},
            {{0, 28, 25, 21}, {839, 824, 906}, {864, 855, 917}, {{15, 89}, {22, 92}, {21, 116}}, 0x20, 2},
            {{0, 22, 29, 28}, {907, 827, 839}, {918, 856, 864}, {{13, 110}, {3, 105}, {15, 89}}, 0x20, 2},
            {{0, 24, 8, 23}, {823, 897, 822}, {854, 908, 853}, {{46, 105}, {31, 110}, {30, 92}}, 0x20, 2},
            {{0, 28, 21, 22}, {839, 906, 907}, {864, 917, 918}, {{15, 89}, {21, 116}, {13, 110}}, 0x20, 2},
            {{0, 22, 21, 11}, {907, 906, 899}, {918, 917, 910}, {{13, 110}, {21, 116}, {14, 126}}, 0x20, 2},
        },
        .prims09 = {
            {{18, 19, 13, 12}, {881, 882, 886, 885}, {891, 892, 896, 895}, {{45, 123}, {30, 121}, {30, 152}, {42, 152}}, 0x20, 2, {0, 0}},
            {{11, 17, 18, 12}, {900, 904, 903, 899}, {911, 915, 914, 910}, {{3, 123}, {0, 152}, {16, 152}, {14, 126}}, 0x20, 2, {0, 0}},
            {{14, 9, 15, 20}, {905, 902, 898, 901}, {916, 913, 909, 912}, {{30, 152}, {46, 152}, {45, 123}, {31, 126}}, 0x20, 2, {0, 0}},
            {{7, 13, 10, 0}, {877, 880, 882, 878}, {887, 890, 892, 888}, {{15, 103}, {15, 121}, {30, 121}, {28, 103}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {531, -6906, -386}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child -1, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 921, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 32, [5] = 26, [16] = 2, [17] = 4},
            .bbox = {
                {-1113, -6418, -1652, 0}, {1270, 375, 2187, 0}, {-1139, -6418, 2171, 0},
                {-1044, -6418, -1685, 0}, {1213, -6418, 2229, 0}, {-1139, 375, 2171, 0},
            },
        },
        .vertices = {
            {1270, -614, -94, 0}, {900, -614, -1530, 0}, {-1084, -614, -94, 0},
            {-713, -614, -1530, 0}, {900, -614, 1446, 0}, {966, -614, -50, 0},
            {692, -614, -1091, 0}, {692, -614, 893, 0}, {1148, -3075, -149, 0},
            {873, -2924, -1475, 0}, {309, -2741, -1652, 0}, {944, -4544, -149, 0},
            {669, -4141, -1511, 0}, {233, -3828, -1652, 0}, {723, -4427, 1204, 0},
            {233, -4113, 1309, 0}, {559, -5744, -130, 0}, {472, -5239, -1353, 0},
            {18, -5041, -1513, 0}, {472, -5499, 1088, 0}, {18, -5301, 1193, 0},
            {-256, -1871, -1633, 0}, {309, -2920, 1274, 0}, {942, -2924, 1126, 0},
            {-759, -2029, 697, 0}, {-518, -3054, 2187, 0}, {-1073, -2310, 1930, 0},
            {-414, -605, 64, 0}, {-798, -2870, 1392, 0}, {-893, -4380, 2169, 0},
            {-1114, -4290, 2064, 0}, {-873, -3826, 1647, 0}, {-141, -1792, 1875, 0},
            {-606, -3939, 1766, 0}, {-187, -2819, 1502, 0}, {-316, -611, -1248, 0},
            {101, -5508, -160, 0}, {505, -2285, 29, 0}, {166, -6418, -130, 0},
            {79, -5914, -1241, 0}, {-375, -5716, -1386, 0}, {79, -6173, 960, 0},
            {-375, -5975, 1055, 0}, {-293, -6183, -160, 0}, {-713, -614, 1446, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4878, 493, 351, 0}, {2695, 1100, -3960, 0}, {3437, 1305, 3263, 0},
            {4911, -145, -154, 0}, {3615, 174, -3325, 0}, {-3128, -767, -3713, 0},
            {4808, -1011, -155, 0}, {3473, -835, -3376, 0}, {-3136, 45, -3784, 0},
            {3445, -782, 3417, 0}, {-3283, 177, 3654, 0}, {4507, -1948, -222, 0},
            {3105, -1705, -3408, 0}, {-3277, 489, -3630, 0}, {3086, -1750, 3402, 0},
            {-3311, 576, 3587, 0}, {-4085, -1028, -2532, 0}, {-80, -3380, 3568, 0},
            {3835, -162, 3070, 0}, {-3909, -1155, -2747, 0}, {2236, -118, 4376, 0},
            {-4824, 487, 807, 0}, {-4737, -493, -1215, 0}, {-2600, -3265, -2596, 0},
            {2462, -3575, 2306, 0}, {-4248, -2281, -955, 0}, {-1189, -2035, -4313, 0},
            {2200, -19, 4395, 0}, {2643, -2818, -3039, 0}, {3517, -2895, 1847, 0},
            {-3086, 981, -3697, 0}, {-4631, 1640, 152, 0}, {-4548, -1557, -1024, 0},
            {1493, -4656, -499, 0}, {1517, -3343, -3268, 0}, {-3080, -2020, -3254, 0},
            {1211, -3769, 2913, 0}, {-3473, -1911, 2906, 0}, {-4682, -1486, -181, 0},
            {-1805, 2230, 3991, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4820, 857, 433, 0}, {3689, 1358, -2950, 0}, {-4820, 792, -546, 0},
            {-1873, 1602, -4253, 0}, {1892, 1431, 4305, 0}, {-3780, 1166, 2918, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3841, 45), BAG2_COPY_IN(3842, 46), BAG2_COPY_IN(3845, 47),
            BAG2_COPY_IN(3846, 48), BAG2_COPY_IN(3843, 49), BAG2_COPY_IN(3844, 50),
        },
        .prims04 = {
            {{0, 6, 35, 21}, {922, 951, 937}, {0, 0}, {{137, 149}, {139, 149}, {141, 139}}, 0x00, 1},
            {{0, 37, 27, 24}, {953, 943, 940}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 34, 25, 32}, {950, 941, 948}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 27, 44, 26}, {943, 960, 942}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 37, 10, 21}, {953, 926, 937}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 26, 24, 27}, {942, 940, 943}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 23, 7, 5}, {939, 923, 921}, {0, 0}, {{105, 122}, {106, 148}, {118, 153}}, 0x00, 1},
            {{0, 23, 22, 32}, {939, 938, 948}, {0, 0}, {{104, 127}, {96, 124}, {100, 138}}, 0x00, 1},
            {{0, 22, 34, 32}, {938, 950, 948}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 7, 23}, {948, 923, 939}, {0, 0}, {{98, 138}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 28, 37, 24}, {944, 953, 940}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 37, 13, 10}, {953, 929, 926}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 44, 7}, {948, 960, 923}, {0, 0}, {{98, 138}, {101, 149}, {106, 148}}, 0x00, 1},
            {{0, 21, 35, 27}, {937, 951, 943}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 34, 22, 28}, {950, 938, 944}, {0, 0}, {{104, 127}, {107, 126}, {106, 126}}, 0x00, 1},
            {{0, 27, 37, 21}, {943, 953, 937}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 37, 22, 15}, {953, 938, 931}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 5, 8, 23}, {921, 924, 939}, {0, 0}, {{118, 153}, {119, 122}, {105, 122}}, 0x00, 1},
            {{0, 22, 37, 28}, {938, 953, 944}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 24, 26, 28}, {940, 942, 944}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 2, 3, 47}, {963, 964, 869}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 3, 1, 46}, {964, 962, 866}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 1, 0, 45}, {962, 961, 865}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 0, 4, 48}, {961, 965, 870}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 44, 2, 50}, {966, 963, 868}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 4, 44, 49}, {965, 966, 867}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 49, 48, 4}, {867, 870, 965}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 48, 45, 0}, {870, 865, 961}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 45, 46, 1}, {865, 866, 962}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 46, 47, 3}, {866, 869, 964}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 47, 50, 2}, {869, 868, 963}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 50, 49, 44}, {868, 867, 966}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
        },
        .prims05 = {
            {{31, 33, 34, 28}, {944, 950, 949, 947}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{33, 29, 25, 34}, {950, 941, 945, 949}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{29, 30, 26, 25}, {941, 942, 946, 945}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{30, 29, 33, 31}, {947, 949, 945, 946}, {{103, 116}, {101, 115}, {96, 112}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 9, 6, 21}, {937, 922, 925, 926}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{6, 9, 8, 5}, {921, 924, 925, 922}, {{118, 153}, {119, 122}, {135, 123}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 12, 9, 10}, {926, 925, 928, 929}, {{143, 128}, {141, 126}, {141, 113}, {143, 116}}, 0x00, 1, {0, 0}},
            {{9, 12, 11, 8}, {924, 927, 928, 925}, {{119, 122}, {119, 112}, {135, 114}, {135, 123}}, 0x00, 1, {0, 0}},
            {{8, 11, 14, 23}, {939, 930, 927, 924}, {{105, 122}, {104, 112}, {119, 112}, {119, 122}}, 0x00, 1, {0, 0}},
            {{40, 18, 36, 43}, {959, 952, 934, 956}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 38, 16, 17}, {933, 932, 954, 955}, {{135, 108}, {119, 103}, {119, 93}, {135, 101}}, 0x00, 1, {0, 0}},
            {{39, 17, 18, 40}, {956, 934, 933, 955}, {{140, 96}, {142, 104}, {140, 101}, {138, 94}}, 0x00, 1, {0, 0}},
            {{41, 42, 20, 19}, {935, 936, 958, 957}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{41, 19, 16, 38}, {954, 932, 935, 957}, {{119, 93}, {119, 103}, {104, 104}, {104, 99}}, 0x00, 1, {0, 0}},
            {{25, 26, 44, 32}, {948, 960, 942, 941}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{42, 43, 36, 20}, {936, 952, 959, 958}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{31, 28, 26, 30}, {946, 942, 944, 947}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{15, 22, 23, 14}, {930, 939, 938, 931}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{41, 38, 43, 42}, {958, 959, 954, 957}, {{101, 115}, {104, 127}, {96, 124}, {96, 112}}, 0x00, 1, {0, 0}},
            {{20, 36, 37, 15}, {931, 953, 952, 936}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{18, 13, 37, 36}, {952, 953, 929, 934}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 40, 43, 38}, {954, 959, 956, 955}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{19, 20, 15, 14}, {930, 931, 936, 935}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{19, 14, 11, 16}, {932, 927, 930, 935}, {{119, 103}, {119, 112}, {104, 112}, {104, 104}}, 0x00, 1, {0, 0}},
            {{17, 16, 11, 12}, {928, 927, 932, 933}, {{135, 114}, {119, 112}, {119, 103}, {135, 108}}, 0x00, 1, {0, 0}},
            {{12, 13, 18, 17}, {933, 934, 929, 928}, {{140, 101}, {142, 104}, {143, 116}, {141, 113}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 2, 44, 27}, {0, 0, 0, 0}},
            {{0, 7, 44, 4}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{35, 6, 1, 3}, {0, 0, 0, 0}},
            {{5, 0, 1, 6}, {0, 0, 0, 0}},
            {{5, 7, 4, 0}, {0, 0, 0, 0}},
            {{35, 3, 2, 27}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -6608, 320}, 0},
    },
    /* node 17: type 1, parent 9, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 967, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
            .prim_count = {[6] = 37, [7] = 5, [8] = 5, [9] = 3},
            .bbox = {
                {-1312, -6718, -2123, 0}, {2150, 1624, 1730, 0}, {-1370, -6718, 1666, 0},
                {-1277, -6718, -2148, 0}, {2111, -6718, 1752, 0}, {-1370, 1624, 1666, 0},
            },
        },
        .vertices = {
            {1629, -378, 1568, 0}, {1980, -4976, 174, 0}, {1606, -4402, 1499, 0},
            {-120, -4402, 1690, 0}, {1487, -5206, -1427, 0}, {1727, -6718, 174, 0},
            {451, -5178, -1758, 0}, {47, -6093, 1343, 0}, {1223, -6093, 1152, 0},
            {-465, -6718, -78, 0}, {2150, -790, 174, 0}, {1609, -1064, -1604, 0},
            {1841, -3739, 174, 0}, {1577, -2814, 1221, 0}, {1347, -3270, -1037, 0},
            {451, -2285, -1420, 0}, {1512, 766, 281, 0}, {1251, 719, 1160, 0},
            {1299, 708, -1033, 0}, {858, 421, 1461, 0}, {525, 198, -1739, 0},
            {-61, -1384, -1890, 0}, {608, -1343, -1923, 0}, {-314, -4848, -1359, 0},
            {-797, -3993, -78, 0}, {125, -1497, 1515, 0}, {-716, -788, -176, 0},
            {1225, -1168, 1731, 0},
        },
        .group0 = { {{191, 191, 183, 0}, 26}, {
            {3133, 877, 3684, 0}, {4911, -189, 78, 0}, {2777, -132, 4053, 0},
            {-3042, -185, 3856, 0}, {3738, 401, -3166, 0}, {4811, -908, 440, 0},
            {-313, 570, -4872, 0}, {-2478, -1054, 4112, 0}, {2768, -1143, 3898, 0},
            {-4869, -644, 187, 0}, {3562, 133, -3385, 0}, {4883, -224, -519, 0},
            {3505, -348, 3428, 0}, {3003, -707, -3826, 0}, {-1011, -785, -4746, 0},
            {2317, 3153, 2975, 0}, {3049, 2981, -2444, 0}, {374, 1126, 4770, 0},
            {993, 1815, -4459, 0}, {2975, -949, -3796, 0}, {428, -803, -4830, 0},
            {-3849, 219, -3049, 0}, {-4907, -264, 100, 0}, {-723, 43, 4862, 0},
            {-4307, 1811, -1526, 0}, {403, -198, 4895, 0},
        } },
        .group1 = { {{191, 191, 183, 0}, 8}, {
            {3133, 877, 3684, 0}, {4869, 655, 161, 0}, {3562, 133, -3385, 0}, {4883, -224, -519, 0},
            {3505, -348, 3428, 0}, {3210, 3718, 175, 0}, {2317, 3153, 2975, 0},
            {3049, 2981, -2444, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 13}, {
            {2611, 731, 3070, 0}, {3115, 334, -2639, 0}, {4009, -757, 367, 0},
            {-261, 475, -4060, 0}, {-4058, -536, 156, 0}, {4057, 546, 134, 0},
            {2968, 111, -2820, 0}, {4069, -186, -433, 0}, {2921, -290, 2857, 0},
            {2675, 3099, 145, 0}, {1931, 2628, 2479, 0}, {2541, 2485, -2036, 0},
            {-3208, 183, -2541, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 4358), BAG2_COPY_OUT(23, 4375), BAG2_COPY_OUT(9, 4361),
            BAG2_COPY_OUT(7, 4359), BAG2_COPY_OUT(8, 4360), BAG2_COPY_OUT(5, 4357),
            BAG2_COPY_OUT(4, 4356),
        },
        .copy_in = {
            BAG2_COPY_IN(2304, 28), BAG2_COPY_IN(2321, 29), BAG2_COPY_IN(2314, 30),
            BAG2_COPY_IN(2310, 31), BAG2_COPY_IN(2318, 32), BAG2_COPY_IN(2309, 33),
            BAG2_COPY_IN(2320, 34), BAG2_COPY_IN(2307, 35), BAG2_COPY_IN(2308, 36),
        },
        .prims06 = {
            {{0, 22, 20, 33}, {987, 985, 372}, {0, 0}},
            {{0, 20, 22, 11}, {985, 987, 977}, {0, 0}},
            {{0, 15, 6, 4}, {981, 973, 971}, {0, 0}},
            {{0, 21, 26, 15}, {986, 991, 981}, {0, 0}},
            {{0, 26, 25, 3}, {991, 990, 970}, {0, 0}},
            {{0, 19, 17, 0}, {984, 982, 967}, {0, 0}},
            {{0, 35, 32, 19}, {395, 399, 984}, {0, 0}},
            {{0, 19, 32, 17}, {984, 399, 982}, {0, 0}},
            {{0, 31, 25, 26}, {396, 990, 991}, {0, 0}},
            {{0, 11, 18, 20}, {977, 983, 985}, {0, 0}},
            {{0, 14, 11, 22}, {980, 977, 987}, {0, 0}},
            {{0, 20, 18, 29}, {985, 983, 402}, {0, 0}},
            {{0, 27, 25, 19}, {992, 990, 984}, {0, 0}},
            {{0, 11, 14, 12}, {977, 980, 978}, {0, 0}},
            {{0, 27, 0, 13}, {992, 967, 979}, {0, 0}},
            {{0, 25, 13, 2}, {990, 979, 969}, {0, 0}},
            {{0, 23, 6, 15}, {988, 973, 981}, {0, 0}},
            {{0, 3, 24, 26}, {970, 989, 991}, {0, 0}},
            {{0, 5, 1, 4}, {972, 968, 971}, {0, 0}},
            {{0, 24, 23, 26}, {989, 988, 991}, {0, 0}},
            {{0, 23, 24, 9}, {988, 989, 976}, {0, 0}},
            {{0, 2, 3, 25}, {969, 970, 990}, {0, 0}},
            {{0, 4, 14, 15}, {971, 980, 981}, {0, 0}},
            {{0, 36, 30, 21}, {371, 398, 986}, {0, 0}},
            {{0, 34, 26, 21}, {401, 991, 986}, {0, 0}},
            {{0, 25, 31, 35}, {990, 396, 395}, {0, 0}},
            {{0, 19, 25, 35}, {984, 990, 395}, {0, 0}},
            {{0, 20, 29, 33}, {985, 402, 372}, {0, 0}},
            {{0, 15, 22, 21}, {981, 987, 986}, {0, 0}},
            {{0, 33, 36, 21}, {372, 371, 986}, {0, 0}},
            {{0, 26, 34, 31}, {991, 401, 396}, {0, 0}},
            {{0, 21, 30, 34}, {986, 398, 401}, {0, 0}},
            {{0, 13, 25, 27}, {979, 990, 992}, {0, 0}},
            {{0, 19, 0, 27}, {984, 967, 992}, {0, 0}},
            {{0, 22, 15, 14}, {987, 981, 980}, {0, 0}},
            {{0, 15, 26, 23}, {981, 991, 988}, {0, 0}},
            {{0, 33, 21, 22}, {372, 986, 987}, {0, 0}},
        },
        .prims07 = {
            {{7, 3, 2, 8}, {975, 969, 970, 974}},
            {{12, 1, 2, 13}, {979, 969, 968, 978}},
            {{12, 14, 4, 1}, {968, 971, 980, 978}},
            {{8, 2, 1, 5}, {972, 968, 969, 975}},
            {{7, 9, 24, 3}, {970, 989, 976, 974}},
        },
        .prims08 = {
            {{0, 10, 16, 18}, {994, 998, 1000}, {1006, 1010, 1012}, {{227, 48}, {230, 30}, {242, 27}}, 0x20, 6},
            {{0, 10, 12, 13}, {994, 996, 997}, {1006, 1008, 1009}, {{227, 48}, {228, 79}, {215, 68}}, 0x20, 6},
            {{0, 12, 10, 11}, {996, 994, 995}, {1008, 1006, 1007}, {{228, 79}, {227, 48}, {246, 53}}, 0x20, 6},
            {{0, 18, 11, 10}, {1000, 995, 994}, {1012, 1007, 1006}, {{242, 27}, {246, 53}, {227, 48}}, 0x20, 6},
            {{0, 13, 0, 10}, {997, 993, 994}, {1009, 1001, 1006}, {{215, 68}, {210, 43}, {227, 48}}, 0x20, 6},
        },
        .prims09 = {
            {{17, 16, 10, 0}, {993, 994, 998, 999}, {1001, 1006, 1010, 1011}, {{210, 43}, {227, 48}, {230, 30}, {213, 30}}, 0x20, 6, {0, 0}},
            {{17, 32, 28, 16}, {998, 393, 399, 999}, {1010, 381, 390, 1011}, {{230, 30}, {225, 4}, {210, 9}, {213, 30}}, 0x20, 6, {0, 0}},
            {{18, 16, 28, 29}, {402, 393, 998, 1000}, {391, 381, 1010, 1012}, {{244, 9}, {225, 4}, {230, 30}, {242, 27}}, 0x20, 6, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4009, 1252, 1382}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 1014, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[5] = 6, [6] = 2, [7] = 1, [8] = 23, [9] = 4},
            .bbox = {
                {-1417, -6232, -2144, 0}, {1580, 2057, 1394, 0}, {-1417, -6232, -2144, 0},
                {1580, -6232, -2144, 0}, {-1417, -6232, 1394, 0}, {-1417, 2057, -2144, 0},
            },
        },
        .vertices = {
            {746, 401, 742, 0}, {1115, -6233, -226, 0}, {745, -6233, 898, 0},
            {-578, -6233, -1505, 0}, {-948, -6233, -226, 0}, {-578, -6233, 898, 0},
            {745, -6233, -1505, 0}, {-495, 401, 933, 0}, {647, -327, -1249, 0},
            {1581, -1900, -212, 0}, {945, -1596, 1045, 0}, {-1031, -2153, -1719, 0},
            {-1378, -1900, -464, 0}, {-845, -1596, 1237, 0}, {1020, -2153, -1801, 0},
            {1569, -5194, -123, 0}, {1032, -5194, 1395, 0}, {-882, -5194, -1912, 0},
            {-1418, -5194, -123, 0}, {-882, -5194, 1395, 0}, {946, -5194, -1912, 0},
            {-137, -1005, -1520, 0}, {-683, -383, -1192, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 12}, {
            {4550, -1858, 18, 0}, {2516, -2397, 3476, 0}, {-2636, -2174, -3534, 0},
            {-4493, -1991, 85, 0}, {-2499, -2427, 3467, 0}, {2652, -2036, -3603, 0},
            {4820, -960, 14, 0}, {2825, -617, 3975, 0}, {-2321, -810, -4256, 0},
            {-4810, -1007, 90, 0}, {-2795, -1175, 3869, 0}, {2816, -1017, -3898, 0},
        } },
        .group1 = { {{191, 191, 183, 0}, 10}, {
            {2951, 478, 3902, 0}, {-2549, 495, 4174, 0}, {4869, 416, 532, 0}, {3275, 697, 3598, 0},
            {-4894, 458, 9, 0}, {-2719, 736, 4028, 0}, {4820, -960, 14, 0}, {2825, -617, 3975, 0},
            {-4810, -1007, 90, 0}, {-2795, -1175, 3869, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {2459, 398, 3252, 0}, {-2124, 412, 3478, 0}, {4057, 347, 443, 0}, {2730, 581, 2998, 0},
            {-4078, 382, 8, 0}, {-2266, 613, 3357, 0}, {4017, -800, 12, 0}, {2354, -514, 3312, 0},
            {-4008, -839, 75, 0}, {-2329, -979, 3224, 0},
        } },
        .group3 = { {{191, 191, 183, 0}, 11}, {
            {3180, 123, -3746, 0}, {4869, 416, 532, 0}, {-2821, 1006, -3897, 0}, {-4894, 458, 9, 0},
            {2179, 902, -4313, 0}, {4820, -960, 14, 0}, {-2321, -810, -4256, 0},
            {-4810, -1007, 90, 0}, {2816, -1017, -3898, 0}, {-420, -72, -4897, 0},
            {-3491, 405, -3437, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 11}, {
            {2650, 103, -3121, 0}, {4057, 347, 443, 0}, {-2351, 838, -3248, 0}, {-4078, 382, 8, 0},
            {1816, 752, -3594, 0}, {4017, -800, 12, 0}, {-1934, -675, -3547, 0},
            {-4008, -839, 75, 0}, {2347, -848, -3248, 0}, {-350, -60, -4081, 0},
            {-2909, 338, -2864, 0},
        } },
        .group5 = { {{191, 191, 183, 0}, 2}, {
            {2951, 478, 3902, 0}, {-2549, 495, 4174, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 4611), BAG2_COPY_OUT(4, 4612), BAG2_COPY_OUT(5, 4613),
            BAG2_COPY_OUT(2, 4610), BAG2_COPY_OUT(1, 4609), BAG2_COPY_OUT(6, 4614),
        },
        .copy_in = {
            BAG2_COPY_IN(4356, 23), BAG2_COPY_IN(4357, 24), BAG2_COPY_IN(4358, 25),
            BAG2_COPY_IN(4359, 26), BAG2_COPY_IN(4360, 27), BAG2_COPY_IN(4375, 28),
            BAG2_COPY_IN(4361, 29),
        },
        .prims05 = {
            {{3, 17, 18, 4}, {1017, 1023, 1022, 1016}, {{13, 158}, {13, 154}, {17, 153}, {17, 157}}, 0x00, 2, {0, 0}},
            {{6, 20, 17, 3}, {1016, 1022, 1025, 1019}, {{13, 158}, {13, 154}, {17, 153}, {17, 157}}, 0x00, 2, {0, 0}},
            {{6, 1, 15, 20}, {1025, 1020, 1014, 1019}, {{13, 154}, {17, 153}, {17, 157}, {13, 158}}, 0x00, 2, {0, 0}},
            {{2, 16, 15, 1}, {1014, 1020, 1021, 1015}, {{13, 158}, {13, 154}, {17, 153}, {17, 157}}, 0x00, 2, {0, 0}},
            {{2, 5, 19, 16}, {1021, 1024, 1018, 1015}, {{13, 154}, {17, 153}, {17, 157}, {13, 158}}, 0x00, 2, {0, 0}},
            {{5, 4, 18, 19}, {1024, 1023, 1017, 1018}, {{13, 154}, {17, 153}, {17, 157}, {13, 158}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 26, 7, 29}, {974, 1069, 976}, {0, 0}},
            {{0, 24, 0, 27}, {972, 1068, 975}, {0, 0}},
        },
        .prims07 = {
            {{27, 0, 7, 26}, {974, 1069, 1068, 975}},
        },
        .prims08 = {
            {{0, 10, 0, 24}, {1029, 1026, 972}, {1039, 1036, 1003}, {{15, 121}, {15, 103}, {3, 105}}, 0x20, 2},
            {{0, 13, 12, 29}, {1031, 1030, 976}, {1041, 1040, 1005}, {{30, 121}, {45, 123}, {46, 105}}, 0x20, 2},
            {{0, 16, 19, 13}, {1033, 1035, 1031}, {1043, 1045, 1041}, {{16, 152}, {30, 152}, {30, 121}}, 0x20, 2},
            {{0, 16, 10, 9}, {1033, 1029, 1028}, {1043, 1039, 1038}, {{16, 152}, {15, 121}, {2, 123}}, 0x20, 2},
            {{0, 14, 9, 24}, {1050, 1047, 972}, {1061, 1058, 1003}, {{31, 126}, {45, 123}, {46, 105}}, 0x20, 2},
            {{0, 17, 20, 14}, {1052, 1054, 1050}, {1063, 1065, 1061}, {{16, 152}, {30, 152}, {31, 126}}, 0x20, 2},
            {{0, 14, 8, 21}, {1050, 1046, 1055}, {1061, 1057, 1066}, {{31, 126}, {31, 110}, {21, 116}}, 0x20, 2},
            {{0, 21, 11, 14}, {1055, 1048, 1050}, {1066, 1059, 1061}, {{21, 116}, {14, 126}, {31, 126}}, 0x20, 2},
            {{0, 21, 8, 23}, {1055, 1046, 971}, {1066, 1057, 1002}, {{21, 116}, {31, 110}, {30, 92}}, 0x20, 2},
            {{0, 23, 25, 21}, {971, 973, 1055}, {1002, 1004, 1066}, {{30, 92}, {22, 92}, {21, 116}}, 0x20, 2},
            {{0, 14, 11, 17}, {1050, 1048, 1052}, {1061, 1059, 1063}, {{31, 126}, {14, 126}, {16, 152}}, 0x20, 2},
            {{0, 9, 15, 16}, {1028, 1032, 1033}, {1038, 1042, 1043}, {{2, 123}, {3, 152}, {16, 152}}, 0x20, 2},
            {{0, 13, 10, 16}, {1031, 1029, 1033}, {1041, 1039, 1043}, {{30, 121}, {15, 121}, {16, 152}}, 0x20, 2},
            {{0, 29, 7, 13}, {976, 1027, 1031}, {1005, 1037, 1041}, {{46, 105}, {28, 103}, {30, 121}}, 0x20, 2},
            {{0, 29, 12, 11}, {976, 1049, 1048}, {1005, 1060, 1059}, {{3, 105}, {3, 123}, {14, 126}}, 0x20, 2},
            {{0, 22, 29, 11}, {1056, 976, 1048}, {1067, 1005, 1059}, {{13, 110}, {3, 105}, {14, 126}}, 0x20, 2},
            {{0, 24, 8, 14}, {972, 1046, 1050}, {1003, 1057, 1061}, {{46, 105}, {31, 110}, {31, 126}}, 0x20, 2},
            {{0, 24, 9, 10}, {972, 1028, 1029}, {1003, 1038, 1039}, {{3, 105}, {2, 123}, {15, 121}}, 0x20, 2},
            {{0, 21, 25, 28}, {1055, 973, 988}, {1066, 1004, 1013}, {{21, 116}, {22, 92}, {15, 89}}, 0x20, 2},
            {{0, 28, 29, 22}, {988, 976, 1056}, {1013, 1005, 1067}, {{15, 89}, {3, 105}, {13, 110}}, 0x20, 2},
            {{0, 23, 8, 24}, {971, 1046, 972}, {1002, 1057, 1003}, {{30, 92}, {31, 110}, {46, 105}}, 0x20, 2},
            {{0, 22, 21, 28}, {1056, 1055, 988}, {1067, 1066, 1013}, {{13, 110}, {21, 116}, {15, 89}}, 0x20, 2},
            {{0, 11, 21, 22}, {1048, 1055, 1056}, {1059, 1066, 1067}, {{14, 126}, {21, 116}, {13, 110}}, 0x20, 2},
        },
        .prims09 = {
            {{18, 12, 13, 19}, {1035, 1031, 1030, 1034}, {1045, 1041, 1040, 1044}, {{30, 152}, {30, 121}, {45, 123}, {42, 152}}, 0x20, 2, {0, 0}},
            {{11, 12, 18, 17}, {1052, 1053, 1049, 1048}, {1063, 1064, 1060, 1059}, {{16, 152}, {0, 152}, {3, 123}, {14, 126}}, 0x20, 2, {0, 0}},
            {{14, 20, 15, 9}, {1047, 1051, 1054, 1050}, {1058, 1062, 1065, 1061}, {{45, 123}, {46, 152}, {30, 152}, {31, 126}}, 0x20, 2, {0, 0}},
            {{7, 0, 10, 13}, {1031, 1029, 1026, 1027}, {1041, 1039, 1036, 1037}, {{30, 121}, {15, 121}, {15, 103}, {28, 103}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {531, -6906, 386}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1070, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 32, [5] = 26, [16] = 2, [17] = 4},
            .bbox = {
                {-1113, -6418, -2187, 0}, {1270, 375, 1652, 0}, {-1139, -6418, -2171, 0},
                {1213, -6418, -2229, 0}, {-1044, -6418, 1685, 0}, {-1139, 375, -2171, 0},
            },
        },
        .vertices = {
            {1270, -614, 94, 0}, {900, -614, 1530, 0}, {-1084, -614, 94, 0}, {-713, -614, 1530, 0},
            {900, -614, -1446, 0}, {966, -614, 50, 0}, {692, -614, 1091, 0}, {692, -614, -893, 0},
            {1148, -3075, 149, 0}, {873, -2924, 1475, 0}, {309, -2741, 1652, 0},
            {944, -4544, 149, 0}, {669, -4141, 1511, 0}, {233, -3828, 1652, 0},
            {723, -4427, -1204, 0}, {233, -4113, -1309, 0}, {559, -5744, 130, 0},
            {472, -5239, 1353, 0}, {18, -5041, 1513, 0}, {472, -5499, -1088, 0},
            {18, -5301, -1193, 0}, {-256, -1871, 1633, 0}, {309, -2920, -1274, 0},
            {942, -2924, -1126, 0}, {-759, -2029, -697, 0}, {-518, -3054, -2187, 0},
            {-1073, -2310, -1930, 0}, {-414, -605, -64, 0}, {-798, -2870, -1392, 0},
            {-893, -4380, -2169, 0}, {-1114, -4290, -2064, 0}, {-873, -3826, -1647, 0},
            {-141, -1792, -1875, 0}, {-606, -3939, -1766, 0}, {-187, -2819, -1502, 0},
            {-316, -611, 1248, 0}, {101, -5508, 160, 0}, {505, -2285, -29, 0}, {166, -6418, 130, 0},
            {79, -5914, 1241, 0}, {-375, -5716, 1386, 0}, {79, -6173, -960, 0},
            {-375, -5975, -1055, 0}, {-293, -6183, 160, 0}, {-713, -614, -1446, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4878, 493, -351, 0}, {2695, 1100, 3960, 0}, {3437, 1305, -3263, 0},
            {4911, -145, 154, 0}, {3615, 174, 3326, 0}, {-3128, -767, 3713, 0},
            {4808, -1011, 155, 0}, {3473, -835, 3376, 0}, {-3136, 45, 3784, 0},
            {3445, -782, -3418, 0}, {-3283, 177, -3654, 0}, {4507, -1948, 222, 0},
            {3105, -1705, 3408, 0}, {-3277, 489, 3630, 0}, {3086, -1750, -3402, 0},
            {-3311, 576, -3587, 0}, {-4085, -1028, 2532, 0}, {-80, -3380, -3568, 0},
            {3835, -162, -3070, 0}, {-3909, -1155, 2747, 0}, {2236, -118, -4376, 0},
            {-4824, 487, -807, 0}, {-4737, -493, 1215, 0}, {-2600, -3265, 2596, 0},
            {2462, -3575, -2306, 0}, {-4248, -2281, 955, 0}, {-1189, -2035, 4313, 0},
            {2200, -19, -4395, 0}, {2643, -2818, 3039, 0}, {3517, -2895, -1847, 0},
            {-3086, 981, 3697, 0}, {-4631, 1640, -152, 0}, {-4548, -1557, 1024, 0},
            {1493, -4656, 499, 0}, {1517, -3343, 3268, 0}, {-3080, -2020, 3254, 0},
            {1211, -3769, -2913, 0}, {-3473, -1911, -2906, 0}, {-4682, -1486, 181, 0},
            {-1805, 2230, -3991, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4820, 857, -433, 0}, {3689, 1358, 2950, 0}, {-4820, 792, 546, 0},
            {-1873, 1602, 4253, 0}, {1892, 1431, -4305, 0}, {-3780, 1166, -2918, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4609, 45), BAG2_COPY_IN(4610, 46), BAG2_COPY_IN(4613, 47),
            BAG2_COPY_IN(4614, 48), BAG2_COPY_IN(4611, 49), BAG2_COPY_IN(4612, 50),
        },
        .prims04 = {
            {{0, 21, 35, 6}, {1086, 1100, 1071}, {0, 0}, {{141, 139}, {139, 149}, {137, 149}}, 0x00, 1},
            {{0, 24, 27, 37}, {1089, 1092, 1102}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 32, 25, 34}, {1097, 1090, 1099}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 26, 44, 27}, {1091, 1109, 1092}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 21, 10, 37}, {1086, 1075, 1102}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 27, 24, 26}, {1092, 1089, 1091}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 5, 7, 23}, {1070, 1072, 1088}, {0, 0}, {{118, 153}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 32, 22, 23}, {1097, 1087, 1088}, {0, 0}, {{100, 138}, {96, 124}, {104, 127}}, 0x00, 1},
            {{0, 32, 34, 22}, {1097, 1099, 1087}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 23, 7, 32}, {1088, 1072, 1097}, {0, 0}, {{105, 122}, {106, 148}, {98, 138}}, 0x00, 1},
            {{0, 24, 37, 28}, {1089, 1102, 1093}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 10, 13, 37}, {1075, 1078, 1102}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 7, 44, 32}, {1072, 1109, 1097}, {0, 0}, {{106, 148}, {101, 149}, {98, 138}}, 0x00, 1},
            {{0, 27, 35, 21}, {1092, 1100, 1086}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 28, 22, 34}, {1093, 1087, 1099}, {0, 0}, {{106, 126}, {107, 126}, {104, 127}}, 0x00, 1},
            {{0, 21, 37, 27}, {1086, 1102, 1092}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 15, 22, 37}, {1080, 1087, 1102}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 23, 8, 5}, {1088, 1073, 1070}, {0, 0}, {{105, 122}, {119, 122}, {118, 153}}, 0x00, 1},
            {{0, 28, 37, 22}, {1093, 1102, 1087}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 28, 26, 24}, {1093, 1091, 1089}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 47, 3, 2}, {1018, 1113, 1112}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 46, 1, 3}, {1015, 1111, 1113}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 45, 0, 1}, {1014, 1110, 1111}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 48, 4, 0}, {1019, 1114, 1110}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 50, 2, 44}, {1017, 1112, 1115}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 49, 44, 4}, {1016, 1115, 1114}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 4, 48, 49}, {1114, 1019, 1016}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 0, 45, 48}, {1110, 1014, 1019}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 1, 46, 45}, {1111, 1015, 1014}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 3, 47, 46}, {1113, 1018, 1015}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 2, 50, 47}, {1112, 1017, 1018}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 44, 49, 50}, {1115, 1016, 1017}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
        },
        .prims05 = {
            {{31, 28, 34, 33}, {1098, 1099, 1093, 1096}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{33, 34, 25, 29}, {1094, 1090, 1099, 1098}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{29, 25, 26, 30}, {1095, 1091, 1090, 1094}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{30, 31, 33, 29}, {1094, 1098, 1096, 1095}, {{96, 112}, {101, 115}, {103, 116}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 21, 6, 9}, {1074, 1071, 1086, 1075}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{6, 5, 8, 9}, {1074, 1073, 1070, 1071}, {{135, 123}, {119, 122}, {118, 153}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 10, 9, 12}, {1077, 1074, 1075, 1078}, {{141, 113}, {141, 126}, {143, 128}, {143, 116}}, 0x00, 1, {0, 0}},
            {{9, 8, 11, 12}, {1077, 1076, 1073, 1074}, {{135, 114}, {119, 112}, {119, 122}, {135, 123}}, 0x00, 1, {0, 0}},
            {{8, 23, 14, 11}, {1076, 1079, 1088, 1073}, {{119, 112}, {104, 112}, {105, 122}, {119, 122}}, 0x00, 1, {0, 0}},
            {{40, 43, 36, 18}, {1083, 1101, 1108, 1105}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 17, 16, 38}, {1103, 1081, 1082, 1104}, {{119, 93}, {119, 103}, {135, 108}, {135, 101}}, 0x00, 1, {0, 0}},
            {{39, 40, 18, 17}, {1082, 1083, 1105, 1104}, {{140, 101}, {142, 104}, {140, 96}, {138, 94}}, 0x00, 1, {0, 0}},
            {{41, 19, 20, 42}, {1107, 1085, 1084, 1106}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{41, 38, 16, 19}, {1084, 1081, 1103, 1106}, {{104, 104}, {119, 103}, {119, 93}, {104, 99}}, 0x00, 1, {0, 0}},
            {{25, 32, 44, 26}, {1091, 1109, 1097, 1090}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{42, 20, 36, 43}, {1108, 1101, 1085, 1107}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{31, 30, 26, 28}, {1093, 1091, 1095, 1096}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{15, 14, 23, 22}, {1087, 1088, 1079, 1080}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{41, 42, 43, 38}, {1103, 1108, 1107, 1106}, {{96, 124}, {104, 127}, {101, 115}, {96, 112}}, 0x00, 1, {0, 0}},
            {{20, 15, 37, 36}, {1101, 1102, 1080, 1085}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{18, 36, 37, 13}, {1078, 1102, 1101, 1083}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 38, 43, 40}, {1105, 1108, 1103, 1104}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{19, 14, 15, 20}, {1085, 1080, 1079, 1084}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{19, 16, 11, 14}, {1079, 1076, 1081, 1084}, {{104, 112}, {119, 112}, {119, 103}, {104, 104}}, 0x00, 1, {0, 0}},
            {{17, 12, 11, 16}, {1081, 1076, 1077, 1082}, {{119, 103}, {119, 112}, {135, 114}, {135, 108}}, 0x00, 1, {0, 0}},
            {{12, 17, 18, 13}, {1078, 1083, 1082, 1077}, {{143, 116}, {142, 104}, {140, 101}, {141, 113}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 27, 44, 2}, {0, 0, 0, 0}},
            {{0, 4, 44, 7}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{35, 3, 1, 6}, {0, 0, 0, 0}},
            {{5, 6, 1, 0}, {0, 0, 0, 0}},
            {{5, 0, 4, 7}, {0, 0, 0, 0}},
            {{35, 27, 2, 3}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, -6608, -320}, 0},
    },
    /* node 20: type 1, parent -1, next sibling -1, first child 21, next root 24 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1116, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 40, [5] = 22, [16] = 2, [17] = 4},
            .bbox = {
                {-1945, -4553, -1652, 0}, {1270, 375, 2295, 0}, {-2236, -4553, -1187, 0},
                {867, -4553, -1885, 0}, {-1429, -4553, 2406, 0}, {-2236, 375, -1187, 0},
            },
        },
        .vertices = {
            {1270, -614, -94, 0}, {900, -614, -1530, 0}, {-1084, -614, -94, 0},
            {-713, -614, -1530, 0}, {900, -614, 1446, 0}, {966, -614, -50, 0},
            {692, -614, -1091, 0}, {692, -614, 893, 0}, {1148, -3075, -149, 0},
            {873, -2924, -1475, 0}, {309, -2741, -1652, 0}, {272, -4279, -149, 0},
            {219, -3794, -1511, 0}, {-19, -3312, -1652, 0}, {132, -4553, 1204, 0},
            {-1271, -4306, -130, 0}, {-815, -3852, -1353, 0}, {-553, -3396, -1513, 0},
            {-1063, -4534, 1088, 0}, {-256, -1871, -1633, 0}, {309, -2920, 1395, 0},
            {942, -2924, 1247, 0}, {-1108, -2029, 697, 0}, {-934, -2912, 2296, 0},
            {-1422, -2168, 2039, 0}, {-414, -605, 64, 0}, {-1476, -2729, 1501, 0},
            {-1352, -3945, 1871, 0}, {-1574, -3855, 1765, 0}, {-1533, -3426, 1349, 0},
            {-141, -1520, 1984, 0}, {-1065, -3504, 1468, 0}, {-289, -2548, 1818, 0},
            {-316, -611, -1248, 0}, {-12, -2285, 29, 0}, {-1945, -3493, 42, 0},
            {-1261, -3280, -1241, 0}, {-896, -2944, -1386, 0}, {-1587, -3896, 960, 0},
            {-1222, -3675, 1055, 0}, {-1544, -3169, 13, 0}, {-713, -614, 1446, 0},
            {-153, -3947, 1309, 0}, {-874, -4016, 1193, 0}, {-802, -2884, 1730, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4877, 518, 329, 0}, {2695, 1100, -3960, 0}, {3475, 1688, 3039, 0},
            {4671, -1521, -180, 0}, {3431, -650, -3459, 0}, {-3725, -1014, -3042, 0},
            {2215, -4247, -1101, 0}, {1342, -2945, -3699, 0}, {-2259, 2482, -3591, 0},
            {2579, -3380, 2466, 0}, {-2065, -4247, -1364, 0}, {-1767, -2563, -3804, 0},
            {435, 3024, -3850, 0}, {-2124, -3353, 2899, 0}, {-3856, -536, -3000, 0},
            {-3556, -2509, 2285, 0}, {3548, -821, 3301, 0}, {-3628, -1679, -2859, 0},
            {2086, -1912, 4019, 0}, {-4237, 1536, 1962, 0}, {-4707, 410, -1355, 0},
            {-2706, -863, -4011, 0}, {1491, -4559, 1073, 0}, {-4493, -1888, 636, 0},
            {-1405, -1397, -4498, 0}, {1610, 994, 4536, 0}, {2692, -2252, -3441, 0},
            {1342, -4719, 294, 0}, {-3086, 981, -3697, 0}, {-3850, -2865, -1063, 0},
            {-4875, 571, -266, 0}, {-3601, 216, -3338, 0}, {1305, 4716, -467, 0},
            {-3558, 202, 3385, 0}, {206, 3638, 3299, 0}, {-1627, 4485, 1181, 0},
            {-1783, 3159, 3317, 0}, {-1898, 2241, 3941, 0}, {1237, 2898, 3772, 0},
            {3878, -2639, -1468, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4820, 857, 433, 0}, {3689, 1358, -2950, 0}, {-4820, 792, -546, 0},
            {-1873, 1602, -4253, 0}, {1892, 1431, 4305, 0}, {-3780, 1166, 2918, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3841, 45), BAG2_COPY_IN(3842, 46), BAG2_COPY_IN(3845, 47),
            BAG2_COPY_IN(3846, 48), BAG2_COPY_IN(3843, 49), BAG2_COPY_IN(3844, 50),
        },
        .prims04 = {
            {{0, 6, 33, 19}, {1117, 1144, 1130}, {0, 0}, {{137, 149}, {139, 149}, {141, 139}}, 0x00, 1},
            {{0, 26, 44, 32}, {1137, 1155, 1143}, {0, 0}, {{140, 128}, {137, 149}, {137, 149}}, 0x00, 1},
            {{0, 34, 25, 22}, {1145, 1136, 1133}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 23, 30}, {1143, 1134, 1141}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 25, 41, 24}, {1136, 1152, 1135}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 34, 10, 19}, {1145, 1121, 1130}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 14, 21, 8}, {1125, 1132, 1119}, {0, 0}, {{104, 112}, {105, 122}, {119, 122}}, 0x00, 1},
            {{0, 24, 22, 25}, {1135, 1133, 1136}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 21, 7, 5}, {1132, 1118, 1116}, {0, 0}, {{105, 122}, {106, 148}, {118, 153}}, 0x00, 1},
            {{0, 21, 20, 32}, {1132, 1131, 1143}, {0, 0}, {{96, 124}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 39, 40, 37}, {1150, 1151, 1148}, {0, 0}, {{140, 128}, {137, 126}, {137, 149}}, 0x00, 1},
            {{0, 24, 41, 30}, {1135, 1152, 1141}, {0, 0}, {{140, 128}, {137, 126}, {137, 149}}, 0x00, 1},
            {{0, 30, 7, 21}, {1141, 1118, 1132}, {0, 0}, {{98, 138}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 22, 26, 32}, {1133, 1137, 1143}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 10, 34, 20}, {1121, 1145, 1131}, {0, 0}, {{100, 133}, {103, 127}, {98, 125}}, 0x00, 1},
            {{0, 30, 41, 7}, {1141, 1152, 1118}, {0, 0}, {{98, 138}, {101, 149}, {106, 148}}, 0x00, 1},
            {{0, 19, 33, 25}, {1130, 1144, 1136}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 20, 34}, {1143, 1131, 1145}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 25, 34, 19}, {1136, 1145, 1130}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 5, 8, 21}, {1116, 1119, 1132}, {0, 0}, {{118, 153}, {119, 122}, {105, 122}}, 0x00, 1},
            {{0, 22, 24, 26}, {1133, 1135, 1137}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 2, 3, 47}, {1158, 1159, 869}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 3, 1, 46}, {1159, 1157, 866}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 1, 0, 45}, {1157, 1156, 865}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 0, 4, 48}, {1156, 1160, 870}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 41, 2, 50}, {1161, 1158, 868}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 4, 41, 49}, {1160, 1161, 867}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 30, 23, 24}, {1141, 1134, 1135}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 37, 17, 43}, {1148, 1128, 1154}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 43, 39, 37}, {1154, 1150, 1148}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 8, 11, 14}, {1119, 1122, 1125}, {0, 0}, {{119, 121}, {119, 112}, {104, 112}}, 0x00, 1},
            {{0, 32, 34, 22}, {1143, 1145, 1133}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 23, 32, 44}, {1134, 1143, 1155}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 32, 30, 21}, {1143, 1141, 1132}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 49, 48, 4}, {867, 870, 1160}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 48, 45, 0}, {870, 865, 1156}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 45, 46, 1}, {865, 866, 1157}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 46, 47, 3}, {866, 869, 1159}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 47, 50, 2}, {869, 868, 1158}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 50, 49, 41}, {868, 867, 1161}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
        },
        .prims05 = {
            {{31, 44, 26, 29}, {1140, 1137, 1155, 1142}, {{137, 126}, {140, 128}, {137, 149}, {137, 149}}, 0x00, 1, {0, 0}},
            {{44, 31, 27, 23}, {1134, 1138, 1142, 1155}, {{137, 149}, {137, 126}, {140, 128}, {140, 128}}, 0x00, 1, {0, 0}},
            {{27, 28, 24, 23}, {1134, 1135, 1139, 1138}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{28, 27, 31, 29}, {1140, 1142, 1138, 1139}, {{103, 116}, {101, 115}, {96, 112}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 9, 6, 19}, {1130, 1117, 1120, 1121}, {{98, 150}, {98, 143}, {102, 143}, {103, 150}}, 0x00, 1, {0, 0}},
            {{6, 9, 8, 5}, {1116, 1119, 1120, 1117}, {{118, 153}, {119, 122}, {135, 123}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 12, 9, 10}, {1121, 1120, 1123, 1124}, {{98, 143}, {102, 143}, {103, 150}, {98, 150}}, 0x00, 1, {0, 0}},
            {{9, 12, 11, 8}, {1119, 1122, 1123, 1120}, {{119, 122}, {119, 112}, {135, 114}, {135, 123}}, 0x00, 1, {0, 0}},
            {{16, 36, 35, 15}, {1126, 1146, 1147, 1127}, {{119, 103}, {118, 92}, {135, 101}, {135, 108}}, 0x00, 1, {0, 0}},
            {{37, 36, 16, 17}, {1128, 1127, 1147, 1148}, {{142, 104}, {140, 101}, {138, 94}, {140, 96}}, 0x00, 1, {0, 0}},
            {{39, 43, 18, 38}, {1149, 1129, 1154, 1150}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{38, 18, 15, 35}, {1146, 1126, 1129, 1149}, {{118, 92}, {119, 103}, {104, 104}, {104, 97}}, 0x00, 1, {0, 0}},
            {{26, 24, 28, 29}, {1140, 1139, 1135, 1137}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{42, 20, 21, 14}, {1125, 1132, 1131, 1153}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{38, 35, 40, 39}, {1150, 1151, 1146, 1149}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{17, 13, 42, 43}, {1154, 1153, 1124, 1128}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{36, 37, 40, 35}, {1146, 1151, 1148, 1147}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{43, 42, 14, 18}, {1129, 1125, 1153, 1154}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{18, 14, 11, 15}, {1126, 1122, 1125, 1129}, {{119, 103}, {119, 112}, {104, 112}, {104, 104}}, 0x00, 1, {0, 0}},
            {{16, 15, 11, 12}, {1123, 1122, 1126, 1127}, {{135, 114}, {119, 112}, {119, 103}, {135, 108}}, 0x00, 1, {0, 0}},
            {{17, 16, 12, 13}, {1124, 1123, 1127, 1128}, {{98, 143}, {102, 143}, {103, 150}, {98, 150}}, 0x00, 1, {0, 0}},
            {{13, 10, 20, 42}, {1153, 1131, 1121, 1124}, {{103, 150}, {98, 150}, {98, 143}, {102, 143}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 2, 41, 25}, {0, 0, 0, 0}},
            {{0, 7, 41, 4}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{33, 6, 1, 3}, {0, 0, 0, 0}},
            {{5, 0, 1, 6}, {0, 0, 0, 0}},
            {{5, 7, 4, 0}, {0, 0, 0, 0}},
            {{33, 3, 2, 25}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4540, 22173, 17}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1162, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 44, [5] = 20, [16] = 2, [17] = 4},
            .bbox = {
                {-1390, -6146, -1652, 0}, {1341, 375, 2872, 0}, {-1390, -6146, 2872, 0},
                {-931, -6146, -1793, 0}, {1087, -6146, 3116, 0}, {-1390, 375, 2872, 0},
            },
        },
        .vertices = {
            {1270, -614, -94, 0}, {900, -614, -1530, 0}, {-1084, -614, -94, 0},
            {-713, -614, -1530, 0}, {900, -614, 1446, 0}, {966, -614, -50, 0},
            {692, -614, -1091, 0}, {692, -614, 893, 0}, {1002, -2924, -1475, 0},
            {498, -2741, -1652, 0}, {432, -3763, -1556, 0}, {21, -3346, -1572, 0},
            {569, -2942, 632, 0}, {41, -3679, 616, 0}, {-590, -3827, -1173, 0},
            {-253, -3253, -1513, 0}, {-1107, -3128, 233, 0}, {-630, -2910, 448, 0},
            {-256, -1871, -1633, 0}, {498, -2920, 1274, 0}, {1131, -2924, 1126, 0},
            {-759, -2029, 697, 0}, {-414, -605, 64, 0}, {-941, -2545, 1637, 0},
            {-1005, -1585, 1890, 0}, {724, -3780, 565, 0}, {848, -5852, 1071, 0},
            {1238, -6099, 1180, 0}, {-187, -2711, 1622, 0}, {-316, -611, -1248, 0},
            {505, -2285, 29, 0}, {-800, -3121, -1241, 0}, {-341, -2933, -1386, 0},
            {-894, -3838, 416, 0}, {-471, -3501, 607, 0}, {1234, -3000, 489, 0},
            {242, -4259, 478, 0}, {-141, -1792, 1875, 0}, {-713, -614, 1446, 0},
            {919, -5875, 595, 0}, {1341, -6146, 543, 0}, {-1391, -3636, 2873, 0},
            {-1213, -3638, 2313, 0}, {-692, -3755, 2303, 0}, {-779, -3782, 2862, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4856, 758, 63, 0}, {2611, 1274, -3965, 0}, {3328, 1517, 3284, 0},
            {3934, -221, -2939, 0}, {-4151, -40, -2631, 0}, {1740, -3456, -3031, 0},
            {-1483, 2493, -3968, 0}, {-4810, 126, 1006, 0}, {-1099, 2157, 4278, 0},
            {-2483, -3306, -2658, 0}, {439, 1903, -4511, 0}, {-4349, 1721, 1510, 0},
            {316, 3948, 2910, 0}, {-3990, -1202, -2607, 0}, {-2454, -2244, 3620, 0},
            {3815, 229, 3091, 0}, {-3577, -2173, -2577, 0}, {-4732, -457, -1249, 0},
            {-3405, -2058, -2886, 0}, {-4581, 1426, 1069, 0}, {-1361, -4483, -1485, 0},
            {-4482, -1843, 821, 0}, {728, -1883, 4482, 0}, {1488, -4602, -876, 0},
            {-3086, 981, -3697, 0}, {-3993, -2674, -1031, 0}, {-3536, 864, -3303, 0},
            {532, 4228, -2450, 0}, {-3301, -2570, 2580, 0}, {1537, 2146, 4146, 0},
            {4765, -402, -1138, 0}, {380, -4487, 1971, 0}, {2132, 545, 4395, 0},
            {-1323, 2646, 3925, 0}, {-3695, -2168, -2409, 0}, {1287, -3282, -3425, 0},
            {-4041, -2014, 1942, 0}, {-2632, -3174, -2676, 0}, {1130, -4349, -1992, 0},
            {3570, -2152, 2604, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4820, 857, 433, 0}, {3689, 1358, -2950, 0}, {-4820, 792, -546, 0},
            {-1873, 1602, -4253, 0}, {1892, 1431, 4305, 0}, {-3780, 1166, 2918, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3841, 45), BAG2_COPY_IN(3842, 46), BAG2_COPY_IN(3845, 47),
            BAG2_COPY_IN(3846, 48), BAG2_COPY_IN(3843, 49), BAG2_COPY_IN(3844, 50),
        },
        .prims04 = {
            {{0, 6, 29, 18}, {1163, 1186, 1175}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 28, 30, 21}, {1185, 1187, 1178}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 21, 23, 28}, {1178, 1180, 1185}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 24, 38, 37}, {1181, 1195, 1194}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 24, 21, 22}, {1181, 1178, 1179}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 30, 22, 21}, {1187, 1179, 1178}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 8, 35, 5}, {1165, 1192, 1162}, {0, 0}, {{134, 125}, {111, 125}, {119, 153}}, 0x00, 1},
            {{0, 14, 33, 36}, {1171, 1190, 1193}, {0, 0}, {{132, 105}, {112, 98}, {111, 105}}, 0x00, 1},
            {{0, 15, 32, 31}, {1172, 1189, 1188}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 30, 9, 18}, {1187, 1166, 1175}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 10, 36, 25}, {1167, 1193, 1182}, {0, 0}, {{136, 113}, {111, 105}, {111, 112}}, 0x00, 1},
            {{0, 2, 3, 47}, {1204, 1205, 869}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 22, 38, 24}, {1179, 1195, 1181}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 20, 7, 5}, {1177, 1164, 1162}, {0, 0}, {{104, 125}, {106, 153}, {119, 153}}, 0x00, 1},
            {{0, 20, 19, 37}, {1177, 1176, 1194}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 31, 14, 15}, {1188, 1171, 1172}, {0, 0}, {{135, 98}, {132, 105}, {139, 108}}, 0x00, 1},
            {{0, 38, 2, 50}, {1207, 1204, 868}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 1, 0, 45}, {1203, 1202, 865}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 19, 28, 37}, {1176, 1185, 1194}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 37, 7, 20}, {1194, 1164, 1177}, {0, 0}, {{98, 138}, {106, 153}, {104, 125}}, 0x00, 1},
            {{0, 9, 30, 12}, {1166, 1187, 1169}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 37, 38, 7}, {1194, 1195, 1164}, {0, 0}, {{98, 138}, {102, 150}, {108, 150}}, 0x00, 1},
            {{0, 18, 29, 22}, {1175, 1186, 1179}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 24, 23, 21}, {1181, 1180, 1178}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 28, 19, 30}, {1185, 1176, 1187}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 3, 1, 46}, {1205, 1203, 866}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 12, 30, 19}, {1169, 1187, 1176}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 22, 30, 18}, {1179, 1187, 1175}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 5, 35, 20}, {1162, 1192, 1177}, {0, 0}, {{119, 153}, {111, 125}, {104, 125}}, 0x00, 1},
            {{0, 0, 4, 48}, {1202, 1206, 870}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 4, 38, 49}, {1206, 1207, 867}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 36, 10, 14}, {1193, 1167, 1171}, {0, 0}, {{111, 105}, {136, 113}, {132, 105}}, 0x00, 1},
            {{0, 27, 26, 19}, {1184, 1183, 1176}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 26, 39, 25}, {1183, 1196, 1182}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 19, 20, 27}, {1176, 1177, 1184}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 5, 6, 8}, {1162, 1163, 1165}, {0, 0}, {{119, 153}, {134, 152}, {134, 125}}, 0x00, 1},
            {{0, 44, 37, 28}, {1201, 1194, 1185}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 28, 43, 44}, {1185, 1200, 1201}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 49, 48, 4}, {867, 870, 1206}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 48, 45, 0}, {870, 865, 1202}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 45, 46, 1}, {865, 866, 1203}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 46, 47, 3}, {866, 869, 1205}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 47, 50, 2}, {869, 868, 1204}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 50, 49, 38}, {868, 867, 1207}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
        },
        .prims05 = {
            {{9, 8, 6, 18}, {1175, 1163, 1165, 1166}, {{135, 137}, {134, 152}, {134, 125}, {137, 126}}, 0x00, 1, {0, 0}},
            {{9, 11, 10, 8}, {1165, 1167, 1168, 1166}, {{134, 125}, {136, 113}, {138, 115}, {137, 126}}, 0x00, 1, {0, 0}},
            {{32, 15, 34, 17}, {1174, 1191, 1172, 1189}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{31, 16, 33, 14}, {1171, 1190, 1173, 1188}, {{132, 105}, {112, 98}, {114, 91}, {135, 98}}, 0x00, 1, {0, 0}},
            {{34, 33, 16, 17}, {1174, 1173, 1190, 1191}, {{107, 91}, {107, 94}, {110, 95}, {111, 91}}, 0x00, 1, {0, 0}},
            {{11, 15, 14, 10}, {1167, 1171, 1172, 1168}, {{136, 113}, {132, 105}, {139, 108}, {138, 115}}, 0x00, 1, {0, 0}},
            {{11, 9, 12, 13}, {1170, 1169, 1166, 1168}, {{107, 91}, {107, 94}, {110, 95}, {111, 91}}, 0x00, 1, {0, 0}},
            {{15, 11, 13, 34}, {1191, 1170, 1168, 1172}, {{107, 91}, {107, 94}, {110, 95}, {111, 91}}, 0x00, 1, {0, 0}},
            {{31, 32, 17, 16}, {1173, 1174, 1189, 1188}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{26, 27, 40, 39}, {1196, 1197, 1184, 1183}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{34, 13, 36, 33}, {1190, 1193, 1170, 1191}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{40, 27, 20, 35}, {1192, 1177, 1184, 1197}, {{111, 125}, {104, 125}, {104, 96}, {111, 96}}, 0x00, 1, {0, 0}},
            {{39, 40, 35, 25}, {1182, 1192, 1197, 1196}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{36, 13, 12, 25}, {1182, 1169, 1170, 1193}, {{110, 95}, {111, 91}, {107, 91}, {107, 94}}, 0x00, 1, {0, 0}},
            {{12, 19, 26, 25}, {1182, 1183, 1176, 1169}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{35, 8, 10, 25}, {1182, 1167, 1165, 1192}, {{111, 112}, {136, 113}, {134, 125}, {111, 125}}, 0x00, 1, {0, 0}},
            {{42, 41, 44, 43}, {1200, 1201, 1198, 1199}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 23, 24, 41}, {1198, 1181, 1180, 1199}, {{111, 91}, {107, 91}, {107, 94}, {110, 95}}, 0x00, 1, {0, 0}},
            {{41, 24, 37, 44}, {1201, 1194, 1181, 1198}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 43, 28, 23}, {1180, 1185, 1200, 1199}, {{110, 95}, {111, 91}, {107, 91}, {107, 94}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 2, 38, 22}, {0, 0, 0, 0}},
            {{0, 7, 38, 4}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{29, 6, 1, 3}, {0, 0, 0, 0}},
            {{5, 0, 1, 6}, {0, 0, 0, 0}},
            {{5, 7, 4, 0}, {0, 0, 0, 0}},
            {{29, 3, 2, 22}, {0, 0, 0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1208, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 40, [5] = 22, [16] = 2, [17] = 4},
            .bbox = {
                {-1945, -4553, -2295, 0}, {1270, 375, 1652, 0}, {-2236, -4553, 1187, 0},
                {-1429, -4553, -2406, 0}, {867, -4553, 1885, 0}, {-2236, 375, 1187, 0},
            },
        },
        .vertices = {
            {1270, -614, 94, 0}, {900, -614, 1530, 0}, {-1084, -614, 94, 0}, {-713, -614, 1530, 0},
            {900, -614, -1446, 0}, {966, -614, 50, 0}, {692, -614, 1091, 0}, {692, -614, -893, 0},
            {1148, -3075, 149, 0}, {873, -2924, 1475, 0}, {309, -2741, 1652, 0},
            {272, -4279, 149, 0}, {219, -3794, 1511, 0}, {-19, -3312, 1652, 0},
            {132, -4553, -1204, 0}, {-1271, -4306, 130, 0}, {-815, -3852, 1353, 0},
            {-553, -3396, 1513, 0}, {-1063, -4534, -1088, 0}, {-256, -1871, 1633, 0},
            {309, -2920, -1395, 0}, {942, -2924, -1247, 0}, {-1108, -2029, -697, 0},
            {-934, -2912, -2296, 0}, {-1422, -2168, -2039, 0}, {-414, -605, -64, 0},
            {-1476, -2729, -1501, 0}, {-1352, -3945, -1871, 0}, {-1574, -3855, -1765, 0},
            {-1533, -3426, -1349, 0}, {-141, -1520, -1984, 0}, {-1065, -3504, -1468, 0},
            {-289, -2548, -1818, 0}, {-316, -611, 1248, 0}, {-12, -2285, -29, 0},
            {-1945, -3493, -42, 0}, {-1261, -3280, 1241, 0}, {-896, -2944, 1386, 0},
            {-1587, -3896, -960, 0}, {-1222, -3675, -1055, 0}, {-1544, -3169, -13, 0},
            {-713, -614, -1446, 0}, {-153, -3947, -1309, 0}, {-874, -4016, -1193, 0},
            {-802, -2884, -1730, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4877, 518, -329, 0}, {2695, 1100, 3960, 0}, {3475, 1688, -3039, 0},
            {4671, -1521, 180, 0}, {3431, -650, 3459, 0}, {-3725, -1014, 3042, 0},
            {2215, -4247, 1101, 0}, {1342, -2945, 3699, 0}, {-2259, 2482, 3591, 0},
            {2579, -3380, -2466, 0}, {-2065, -4247, 1364, 0}, {-1767, -2563, 3804, 0},
            {435, 3025, 3850, 0}, {-2124, -3353, -2899, 0}, {-3856, -536, 3000, 0},
            {-3556, -2509, -2285, 0}, {3548, -821, -3301, 0}, {-3628, -1679, 2859, 0},
            {2086, -1912, -4019, 0}, {-4237, 1536, -1962, 0}, {-4707, 410, 1355, 0},
            {-2706, -863, 4011, 0}, {1491, -4559, -1073, 0}, {-4493, -1888, -636, 0},
            {-1405, -1397, 4498, 0}, {1610, 994, -4537, 0}, {2692, -2252, 3441, 0},
            {1342, -4719, -294, 0}, {-3086, 981, 3697, 0}, {-3850, -2865, 1063, 0},
            {-4875, 571, 266, 0}, {-3601, 216, 3338, 0}, {1305, 4716, 467, 0},
            {-3558, 202, -3385, 0}, {206, 3638, -3299, 0}, {-1627, 4485, -1181, 0},
            {-1783, 3159, -3317, 0}, {-1898, 2241, -3941, 0}, {1237, 2898, -3772, 0},
            {3878, -2639, 1468, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4820, 857, -433, 0}, {3689, 1358, 2950, 0}, {-4820, 792, 546, 0},
            {-1873, 1602, 4253, 0}, {1892, 1431, -4305, 0}, {-3780, 1166, -2918, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4609, 45), BAG2_COPY_IN(4610, 46), BAG2_COPY_IN(4613, 47),
            BAG2_COPY_IN(4614, 48), BAG2_COPY_IN(4611, 49), BAG2_COPY_IN(4612, 50),
        },
        .prims04 = {
            {{0, 19, 33, 6}, {1222, 1236, 1209}, {0, 0}, {{141, 139}, {139, 149}, {137, 149}}, 0x00, 1},
            {{0, 32, 29, 26}, {1235, 1232, 1229}, {0, 0}, {{137, 149}, {137, 126}, {140, 128}}, 0x00, 1},
            {{0, 22, 25, 34}, {1225, 1228, 1237}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 30, 23, 32}, {1233, 1226, 1235}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 24, 41, 25}, {1227, 1244, 1228}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 19, 10, 34}, {1222, 1213, 1237}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 8, 21, 14}, {1211, 1224, 1217}, {0, 0}, {{119, 122}, {105, 122}, {104, 112}}, 0x00, 1},
            {{0, 25, 22, 24}, {1228, 1225, 1227}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 5, 7, 21}, {1208, 1210, 1224}, {0, 0}, {{118, 153}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 32, 20, 21}, {1235, 1223, 1224}, {0, 0}, {{100, 133}, {98, 125}, {96, 124}}, 0x00, 1},
            {{0, 37, 40, 39}, {1240, 1243, 1242}, {0, 0}, {{137, 149}, {137, 126}, {140, 128}}, 0x00, 1},
            {{0, 30, 41, 24}, {1233, 1244, 1227}, {0, 0}, {{137, 149}, {137, 126}, {140, 128}}, 0x00, 1},
            {{0, 21, 7, 30}, {1224, 1210, 1233}, {0, 0}, {{105, 122}, {106, 148}, {98, 138}}, 0x00, 1},
            {{0, 32, 26, 22}, {1235, 1229, 1225}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 20, 34, 10}, {1223, 1237, 1213}, {0, 0}, {{98, 125}, {103, 127}, {100, 133}}, 0x00, 1},
            {{0, 7, 41, 30}, {1210, 1244, 1233}, {0, 0}, {{106, 148}, {101, 149}, {98, 138}}, 0x00, 1},
            {{0, 25, 33, 19}, {1228, 1236, 1222}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 34, 20, 32}, {1237, 1223, 1235}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 19, 34, 25}, {1222, 1237, 1228}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 21, 8, 5}, {1224, 1211, 1208}, {0, 0}, {{105, 122}, {119, 122}, {118, 153}}, 0x00, 1},
            {{0, 26, 24, 22}, {1229, 1227, 1225}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 47, 3, 2}, {1018, 1251, 1250}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 46, 1, 3}, {1015, 1249, 1251}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 45, 0, 1}, {1014, 1248, 1249}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 48, 4, 0}, {1019, 1252, 1248}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 50, 2, 41}, {1017, 1250, 1253}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 49, 41, 4}, {1016, 1253, 1252}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 24, 23, 30}, {1227, 1226, 1233}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 43, 17, 37}, {1246, 1220, 1240}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 37, 39, 43}, {1240, 1242, 1246}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 14, 11, 8}, {1217, 1214, 1211}, {0, 0}, {{104, 112}, {119, 112}, {119, 121}}, 0x00, 1},
            {{0, 22, 34, 32}, {1225, 1237, 1235}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 44, 32, 23}, {1247, 1235, 1226}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 21, 30, 32}, {1224, 1233, 1235}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 4, 48, 49}, {1252, 1019, 1016}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 0, 45, 48}, {1248, 1014, 1019}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 1, 46, 45}, {1249, 1015, 1014}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 3, 47, 46}, {1251, 1018, 1015}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 2, 50, 47}, {1250, 1017, 1018}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 41, 49, 50}, {1253, 1016, 1017}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
        },
        .prims05 = {
            {{44, 31, 29, 32}, {1235, 1232, 1234, 1247}, {{137, 149}, {137, 126}, {137, 149}, {137, 149}}, 0x00, 1, {0, 0}},
            {{44, 23, 27, 31}, {1234, 1230, 1226, 1247}, {{140, 128}, {137, 126}, {137, 149}, {140, 128}}, 0x00, 1, {0, 0}},
            {{27, 23, 24, 28}, {1231, 1227, 1226, 1230}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{28, 29, 31, 27}, {1230, 1234, 1232, 1231}, {{96, 112}, {101, 115}, {103, 116}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 19, 6, 9}, {1212, 1209, 1222, 1213}, {{102, 143}, {98, 143}, {98, 150}, {103, 150}}, 0x00, 1, {0, 0}},
            {{6, 5, 8, 9}, {1212, 1211, 1208, 1209}, {{135, 123}, {119, 122}, {118, 153}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 10, 9, 12}, {1215, 1212, 1213, 1216}, {{103, 150}, {102, 143}, {98, 143}, {98, 150}}, 0x00, 1, {0, 0}},
            {{9, 8, 11, 12}, {1215, 1214, 1211, 1212}, {{135, 114}, {119, 112}, {119, 122}, {135, 123}}, 0x00, 1, {0, 0}},
            {{16, 15, 35, 36}, {1239, 1238, 1218, 1219}, {{135, 101}, {118, 92}, {119, 103}, {135, 108}}, 0x00, 1, {0, 0}},
            {{37, 17, 16, 36}, {1239, 1219, 1220, 1240}, {{138, 94}, {140, 101}, {142, 104}, {140, 96}}, 0x00, 1, {0, 0}},
            {{39, 38, 18, 43}, {1246, 1221, 1241, 1242}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{38, 35, 15, 18}, {1221, 1218, 1238, 1241}, {{104, 104}, {119, 103}, {118, 92}, {104, 97}}, 0x00, 1, {0, 0}},
            {{26, 29, 28, 24}, {1227, 1231, 1232, 1229}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{42, 14, 21, 20}, {1223, 1224, 1217, 1245}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{38, 39, 40, 35}, {1238, 1243, 1242, 1241}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{17, 43, 42, 13}, {1216, 1245, 1246, 1220}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{36, 35, 40, 37}, {1240, 1243, 1238, 1239}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{43, 18, 14, 42}, {1245, 1217, 1221, 1246}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{18, 15, 11, 14}, {1217, 1214, 1218, 1221}, {{104, 112}, {119, 112}, {119, 103}, {104, 104}}, 0x00, 1, {0, 0}},
            {{16, 12, 11, 15}, {1218, 1214, 1215, 1219}, {{119, 103}, {119, 112}, {135, 114}, {135, 108}}, 0x00, 1, {0, 0}},
            {{17, 13, 12, 16}, {1219, 1215, 1216, 1220}, {{103, 150}, {102, 143}, {98, 143}, {98, 150}}, 0x00, 1, {0, 0}},
            {{13, 42, 20, 10}, {1213, 1223, 1245, 1216}, {{98, 143}, {98, 150}, {103, 150}, {102, 143}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 25, 41, 2}, {0, 0, 0, 0}},
            {{0, 4, 41, 7}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{33, 3, 1, 6}, {0, 0, 0, 0}},
            {{5, 6, 1, 0}, {0, 0, 0, 0}},
            {{5, 0, 4, 7}, {0, 0, 0, 0}},
            {{33, 25, 2, 3}, {0, 0, 0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-9079, 0, 0}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child -1, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1254, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 44, [5] = 20, [16] = 2, [17] = 4},
            .bbox = {
                {-1390, -6146, -2872, 0}, {1341, 375, 1652, 0}, {-1390, -6146, -2872, 0},
                {1087, -6146, -3116, 0}, {-931, -6146, 1793, 0}, {-1390, 375, -2872, 0},
            },
        },
        .vertices = {
            {1270, -614, 94, 0}, {900, -614, 1530, 0}, {-1084, -614, 94, 0}, {-713, -614, 1530, 0},
            {900, -614, -1446, 0}, {966, -614, 50, 0}, {692, -614, 1091, 0}, {692, -614, -893, 0},
            {1002, -2924, 1475, 0}, {498, -2741, 1652, 0}, {432, -3763, 1556, 0},
            {21, -3346, 1572, 0}, {569, -2942, -632, 0}, {41, -3679, -616, 0},
            {-590, -3827, 1173, 0}, {-253, -3253, 1513, 0}, {-1107, -3128, -233, 0},
            {-630, -2910, -448, 0}, {-256, -1871, 1633, 0}, {498, -2920, -1274, 0},
            {1131, -2924, -1126, 0}, {-759, -2029, -697, 0}, {-414, -605, -64, 0},
            {-941, -2545, -1637, 0}, {-1005, -1585, -1890, 0}, {724, -3780, -565, 0},
            {848, -5852, -1071, 0}, {1238, -6099, -1180, 0}, {-187, -2711, -1622, 0},
            {-316, -611, 1248, 0}, {505, -2285, -29, 0}, {-800, -3121, 1241, 0},
            {-341, -2933, 1386, 0}, {-894, -3838, -416, 0}, {-471, -3501, -607, 0},
            {1234, -3000, -489, 0}, {242, -4259, -478, 0}, {-141, -1792, -1875, 0},
            {-713, -614, -1446, 0}, {919, -5875, -595, 0}, {1341, -6146, -543, 0},
            {-1391, -3636, -2873, 0}, {-1213, -3638, -2313, 0}, {-692, -3755, -2303, 0},
            {-779, -3782, -2862, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 40}, {
            {4856, 758, -63, 0}, {2611, 1274, 3965, 0}, {3328, 1517, -3284, 0},
            {3934, -221, 2939, 0}, {-4151, -40, 2631, 0}, {1740, -3456, 3031, 0},
            {-1483, 2493, 3968, 0}, {-4810, 126, -1006, 0}, {-1099, 2157, -4278, 0},
            {-2483, -3306, 2658, 0}, {439, 1903, 4511, 0}, {-4349, 1721, -1510, 0},
            {316, 3948, -2910, 0}, {-3990, -1202, 2607, 0}, {-2454, -2244, -3620, 0},
            {3815, 229, -3091, 0}, {-3577, -2173, 2577, 0}, {-4732, -457, 1249, 0},
            {-3405, -2058, 2886, 0}, {-4581, 1426, -1069, 0}, {-1361, -4483, 1485, 0},
            {-4482, -1843, -821, 0}, {728, -1883, -4482, 0}, {1488, -4602, 876, 0},
            {-3086, 981, 3697, 0}, {-3993, -2674, 1031, 0}, {-3536, 864, 3303, 0},
            {532, 4228, 2450, 0}, {-3301, -2570, -2580, 0}, {1537, 2146, -4146, 0},
            {4765, -402, 1138, 0}, {380, -4487, -1971, 0}, {2132, 545, -4395, 0},
            {-1323, 2646, -3925, 0}, {-3695, -2168, 2409, 0}, {1287, -3282, 3425, 0},
            {-4041, -2014, -1942, 0}, {-2632, -3174, 2676, 0}, {1130, -4349, 1992, 0},
            {3570, -2152, -2604, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {4820, 857, -433, 0}, {3689, 1358, 2950, 0}, {-4820, 792, 546, 0},
            {-1873, 1602, 4253, 0}, {1892, 1431, -4305, 0}, {-3780, 1166, -2918, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4609, 45), BAG2_COPY_IN(4610, 46), BAG2_COPY_IN(4613, 47),
            BAG2_COPY_IN(4614, 48), BAG2_COPY_IN(4611, 49), BAG2_COPY_IN(4612, 50),
        },
        .prims04 = {
            {{0, 18, 29, 6}, {1267, 1278, 1255}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 21, 30, 28}, {1270, 1279, 1277}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 28, 23, 21}, {1277, 1272, 1270}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 37, 38, 24}, {1286, 1287, 1273}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 22, 21, 24}, {1271, 1270, 1273}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 21, 22, 30}, {1270, 1271, 1279}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 5, 35, 8}, {1254, 1284, 1257}, {0, 0}, {{119, 153}, {111, 125}, {134, 125}}, 0x00, 1},
            {{0, 36, 33, 14}, {1285, 1282, 1263}, {0, 0}, {{111, 105}, {112, 98}, {132, 105}}, 0x00, 1},
            {{0, 31, 32, 15}, {1280, 1281, 1264}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 18, 9, 30}, {1267, 1258, 1279}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 25, 36, 10}, {1274, 1285, 1259}, {0, 0}, {{111, 112}, {111, 105}, {136, 113}}, 0x00, 1},
            {{0, 47, 3, 2}, {1018, 1297, 1296}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 24, 38, 22}, {1273, 1287, 1271}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 5, 7, 20}, {1254, 1256, 1269}, {0, 0}, {{119, 153}, {106, 153}, {104, 125}}, 0x00, 1},
            {{0, 37, 19, 20}, {1286, 1268, 1269}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 15, 14, 31}, {1264, 1263, 1280}, {0, 0}, {{139, 108}, {132, 105}, {135, 98}}, 0x00, 1},
            {{0, 50, 2, 38}, {1017, 1296, 1299}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 45, 0, 1}, {1014, 1294, 1295}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 37, 28, 19}, {1286, 1277, 1268}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 20, 7, 37}, {1269, 1256, 1286}, {0, 0}, {{104, 125}, {106, 153}, {98, 138}}, 0x00, 1},
            {{0, 12, 30, 9}, {1261, 1279, 1258}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 7, 38, 37}, {1256, 1287, 1286}, {0, 0}, {{108, 150}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 22, 29, 18}, {1271, 1278, 1267}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 21, 23, 24}, {1270, 1272, 1273}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 30, 19, 28}, {1279, 1268, 1277}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 46, 1, 3}, {1015, 1295, 1297}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 19, 30, 12}, {1268, 1279, 1261}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 18, 30, 22}, {1267, 1279, 1271}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 20, 35, 5}, {1269, 1284, 1254}, {0, 0}, {{104, 125}, {111, 125}, {119, 153}}, 0x00, 1},
            {{0, 48, 4, 0}, {1019, 1298, 1294}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 49, 38, 4}, {1016, 1299, 1298}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 14, 10, 36}, {1263, 1259, 1285}, {0, 0}, {{132, 105}, {136, 113}, {111, 105}}, 0x00, 1},
            {{0, 19, 26, 27}, {1268, 1275, 1276}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 25, 39, 26}, {1274, 1288, 1275}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 27, 20, 19}, {1276, 1269, 1268}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 8, 6, 5}, {1257, 1255, 1254}, {0, 0}, {{134, 125}, {134, 152}, {119, 153}}, 0x00, 1},
            {{0, 28, 37, 44}, {1277, 1286, 1293}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 44, 43, 28}, {1293, 1292, 1277}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 4, 48, 49}, {1298, 1019, 1016}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 0, 45, 48}, {1294, 1014, 1019}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 1, 46, 45}, {1295, 1015, 1014}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 3, 47, 46}, {1297, 1018, 1015}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 2, 50, 47}, {1296, 1017, 1018}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 38, 49, 50}, {1299, 1016, 1017}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
        },
        .prims05 = {
            {{9, 18, 6, 8}, {1257, 1255, 1267, 1258}, {{134, 125}, {134, 152}, {135, 137}, {137, 126}}, 0x00, 1, {0, 0}},
            {{9, 8, 10, 11}, {1260, 1259, 1257, 1258}, {{138, 115}, {136, 113}, {134, 125}, {137, 126}}, 0x00, 1, {0, 0}},
            {{32, 17, 34, 15}, {1264, 1283, 1266, 1281}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{31, 14, 33, 16}, {1265, 1282, 1263, 1280}, {{114, 91}, {112, 98}, {132, 105}, {135, 98}}, 0x00, 1, {0, 0}},
            {{34, 17, 16, 33}, {1282, 1265, 1266, 1283}, {{110, 95}, {107, 94}, {107, 91}, {111, 91}}, 0x00, 1, {0, 0}},
            {{11, 10, 14, 15}, {1264, 1263, 1259, 1260}, {{139, 108}, {132, 105}, {136, 113}, {138, 115}}, 0x00, 1, {0, 0}},
            {{11, 13, 12, 9}, {1258, 1261, 1262, 1260}, {{110, 95}, {107, 94}, {107, 91}, {111, 91}}, 0x00, 1, {0, 0}},
            {{15, 34, 13, 11}, {1260, 1262, 1283, 1264}, {{110, 95}, {107, 94}, {107, 91}, {111, 91}}, 0x00, 1, {0, 0}},
            {{31, 16, 17, 32}, {1281, 1266, 1265, 1280}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{26, 39, 40, 27}, {1276, 1289, 1288, 1275}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{34, 33, 36, 13}, {1262, 1285, 1282, 1283}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{40, 35, 20, 27}, {1276, 1269, 1284, 1289}, {{104, 96}, {104, 125}, {111, 125}, {111, 96}}, 0x00, 1, {0, 0}},
            {{39, 25, 35, 40}, {1289, 1284, 1274, 1288}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{36, 25, 12, 13}, {1262, 1261, 1274, 1285}, {{107, 91}, {111, 91}, {110, 95}, {107, 94}}, 0x00, 1, {0, 0}},
            {{12, 25, 26, 19}, {1268, 1275, 1274, 1261}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{35, 25, 10, 8}, {1257, 1259, 1274, 1284}, {{134, 125}, {136, 113}, {111, 112}, {111, 125}}, 0x00, 1, {0, 0}},
            {{42, 43, 44, 41}, {1290, 1293, 1292, 1291}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 41, 24, 23}, {1272, 1273, 1290, 1291}, {{107, 94}, {107, 91}, {111, 91}, {110, 95}}, 0x00, 1, {0, 0}},
            {{41, 44, 37, 24}, {1273, 1286, 1293, 1290}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 23, 28, 43}, {1292, 1277, 1272, 1291}, {{107, 91}, {111, 91}, {110, 95}, {107, 94}}, 0x00, 1, {0, 0}},
        },
        .prims16 = {
            {{0, 22, 38, 2}, {0, 0, 0, 0}},
            {{0, 4, 38, 7}, {0, 0, 0, 0}},
        },
        .prims17 = {
            {{29, 3, 1, 6}, {0, 0, 0, 0}},
            {{5, 6, 1, 0}, {0, 0, 0, 0}},
            {{5, 0, 4, 7}, {0, 0, 0, 0}},
            {{29, 22, 2, 3}, {0, 0, 0, 0}},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 24: type 4, parent -1, next sibling -1, first child 25, next root -1 */
    .node24 = {
        .header = { .type = 4, .vertex_count = 11, .tri_count = 6, .quad_count = 6,
            .bbox = {{-3583, -1080, -2472, 0}, {3583, 4661, 2609, 0}, {-3583, -1080, -2472, 0}, {3583, -1080, -2472, 0}, {-3583, -1080, 2609, 0}, {-3583, 4661, -2472, 0}} },
        .vertices = {
            {-2773, 3524, -1578, 0}, {-2773, 3524, 2609, 0}, {2773, 3524, -1578, 0},
            {2773, 3524, 2609, 0}, {-3584, 718, -2473, 0}, {-3584, 718, 2527, 0},
            {3584, 718, -2473, 0}, {3584, 718, 2527, 0}, {0, -1081, 2016, 0}, {0, -1081, -1705, 0},
            {0, 4661, 515, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 25230, 94}, 0},
    },
    /* node 25: type 4, parent 24, next sibling 26, first child 30, next root -1 */
    .node25 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-3172, -1440, -2437, 0}, {3172, 3322, 2373, 0}, {-3172, -1440, -2437, 0}, {3172, -1440, -2437, 0}, {-3172, -1440, 2373, 0}, {-3172, 3322, -2437, 0}} },
        .vertices = {
            {-2773, -273, -2072, 0}, {-2773, -273, 2115, 0}, {2773, -273, -2072, 0},
            {2773, -273, 2115, 0}, {-3173, 2250, -2438, 0}, {-3173, 2250, 2374, 0},
            {3173, 2250, 2374, 0}, {3173, 2250, -2438, 0}, {0, 3323, -32, 0}, {0, -1441, 22, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3796, 494}, 0},
    },
    /* node 26: type 4, parent 24, next sibling 27, first child 29, next root -1 */
    .node26 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1138, -10598, -2299, 0}, {2389, 697, 2700, 0}, {-1138, -10598, -2299, 0}, {2389, -10598, -2299, 0}, {-1138, -10598, 2700, 0}, {-1138, 697, -2299, 0}} },
        .vertices = {
            {2375, 385, 2701, 0}, {-491, 698, 0, 0}, {2390, -10598, -1779, 0},
            {2375, 385, -2299, 0}, {-595, -10598, -1779, 0}, {-1139, -1414, -1531, 0},
            {-595, -10598, 1779, 0}, {-1139, -1414, 2189, 0}, {2390, -10598, 1779, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1139, 334, -174}, 0},
    },
    /* node 27: type 4, parent 24, next sibling -1, first child 28, next root -1 */
    .node27 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1629, -10598, -2700, 0}, {1899, 697, 2299, 0}, {-1629, -10598, -2700, 0}, {1899, -10598, -2700, 0}, {-1629, -10598, 2299, 0}, {-1629, 697, -2700, 0}} },
        .vertices = {
            {1853, 385, -2701, 0}, {-982, 698, 0, 0}, {1899, -10598, 1779, 0}, {1853, 385, 2299, 0},
            {-1086, -10598, 1779, 0}, {-1629, -1414, 1531, 0}, {-1086, -10598, -1779, 0},
            {-1629, -1414, -2189, 0}, {1899, -10598, -1779, 0},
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
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1629, 334, -174}, 0},
    },
    /* node 28: type 4, parent 27, next sibling -1, first child -1, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 2, .quad_count = 11,
            .bbox = {{-2358, -15802, -6577, 0}, {3196, 584, 3494, 0}, {-2358, -15802, -6577, 0}, {3196, -15802, -6577, 0}, {-2358, -15802, 3494, 0}, {-2358, 584, -6577, 0}} },
        .vertices = {
            {-2358, -15803, 3494, 0}, {1554, 585, -1779, 0}, {2765, -11963, -2656, 0},
            {-1431, 585, -1779, 0}, {-2190, -11963, -2656, 0}, {-1431, 585, 1779, 0},
            {1554, 585, 1779, 0}, {-2358, -15803, -2656, 0}, {3197, -15803, -2656, 0},
            {1923, -12711, -6072, 0}, {2291, -15803, -6577, 0}, {-1453, -15803, -6577, 0},
            {-1085, -12711, -6072, 0}, {3197, -15803, 3494, 0},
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
    /* node 29: type 4, parent 26, next sibling -1, first child -1, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 2, .quad_count = 11,
            .bbox = {{-2358, -15802, -3494, 0}, {3196, 584, 6577, 0}, {-2358, -15802, -3494, 0}, {3196, -15802, -3494, 0}, {-2358, -15802, 6577, 0}, {-2358, 584, -3494, 0}} },
        .vertices = {
            {-2358, -15803, -3494, 0}, {1554, 585, 1779, 0}, {2765, -11963, 2656, 0},
            {-1431, 585, 1779, 0}, {-2190, -11963, 2656, 0}, {-1431, 585, -1779, 0},
            {1554, 585, -1779, 0}, {-2358, -15803, 2656, 0}, {3197, -15803, 2656, 0},
            {1923, -12711, 6072, 0}, {2291, -15803, 6577, 0}, {-1453, -15803, 6577, 0},
            {-1085, -12711, 6072, 0}, {3197, -15803, -3494, 0},
        },
        .tris = {
            {{0, 7, 0, 4}, {127, 127, 127, 0}}, {{0, 13, 8, 2}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 2, 8, 10}, {127, 127, 127, 0}}, {{3, 1, 2, 4}, {127, 127, 127, 0}},
            {{1, 6, 13, 2}, {127, 127, 127, 0}}, {{9, 10, 11, 12}, {127, 127, 127, 0}},
            {{3, 4, 0, 5}, {127, 127, 127, 0}}, {{12, 11, 7, 4}, {127, 127, 127, 0}},
            {{10, 8, 7, 11}, {127, 127, 127, 0}}, {{6, 5, 0, 13}, {127, 127, 127, 0}},
            {{8, 13, 0, 7}, {127, 127, 127, 0}}, {{9, 12, 4, 2}, {127, 127, 127, 0}},
            {{5, 6, 1, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {836, -9789, 0}, 0},
    },
    /* node 30: type 4, parent 25, next sibling -1, first child 31, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-3838, -1108, -3047, 0}, {3838, 7229, 2804, 0}, {-3838, -1108, -3047, 0}, {3838, -1108, -3047, 0}, {-3838, -1108, 2804, 0}, {-3838, 7229, -3047, 0}} },
        .vertices = {
            {-3688, 5496, -2305, 0}, {-3688, 5496, 1967, 0}, {3688, 5496, -2305, 0},
            {3688, 5496, 1967, 0}, {-3838, 2287, 2805, 0}, {-3838, 2287, -3048, 0},
            {3838, 2287, -3048, 0}, {3838, 2287, 2805, 0}, {0, 7230, -865, 0},
            {-3173, 31, -2438, 0}, {-3173, 31, 2374, 0}, {3173, 31, 2374, 0}, {3173, 31, -2438, 0},
            {0, -1108, -32, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2219, 0}, 0},
    },
    /* node 31: type 4, parent 30, next sibling 32, first child 36, next root -1 */
    .node31 = {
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
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-4185, 4992, -588}, 0},
    },
    /* node 32: type 4, parent 30, next sibling 33, first child 34, next root -1 */
    .node32 = {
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4185, 4992, -588}, 0},
    },
    /* node 33: type 4, parent 30, next sibling -1, first child -1, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 24, .tri_count = 26, .quad_count = 9,
            .bbox = {{-2842, -668, -2122, 0}, {2842, 9545, 3853, 0}, {-3749, -668, -772, 0}, {827, -668, -3077, 0}, {-846, -668, 4994, 0}, {-3749, 9545, -772, 0}} },
        .vertices = {
            {-1578, 2147, 1297, 0}, {-2021, 8355, 445, 0}, {1578, 2147, 1297, 0},
            {2021, 8355, 445, 0}, {0, 9546, 623, 0}, {0, 1428, 2048, 0}, {-2842, 5251, 925, 0},
            {2842, 5251, 925, 0}, {0, 8355, -1461, 0}, {0, 1622, 3458, 0}, {1010, 8355, 2768, 0},
            {1421, 5053, 3853, 0}, {-1010, 8355, 2768, 0}, {-1421, 5053, 3853, 0},
            {-890, 2726, -760, 0}, {-1069, 5455, -2122, 0}, {1069, 5455, -2122, 0},
            {890, 2726, -760, 0}, {-814, 486, -1012, 0}, {814, 486, -1012, 0}, {0, -122, 1733, 0},
            {1628, 223, 492, 0}, {-1628, 223, 492, 0}, {0, -668, -17, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 6050, -548}, 0},
    },
    /* node 34: type 4, parent 32, next sibling -1, first child 35, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1118, -7381, -1363, 0}, {1118, 214, 1363, 0}, {-1337, -7381, 266, 0}, {0, -7381, -1363, 0}, {0, -7381, 1363, 0}, {-1337, 214, 266, 0}} },
        .vertices = {
            {0, -6627, -1169, 0}, {0, -7381, 0, 0}, {-1119, 215, 0, 0}, {-930, -6627, 0, 0},
            {0, 215, 1364, 0}, {0, -6627, 1169, 0}, {1119, 215, 0, 0}, {930, -6627, 0, 0},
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
    /* node 35: type 4, parent 34, next sibling -1, first child -1, next root -1 */
    .node35 = {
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-180, -7045, 0}, 0},
    },
    /* node 36: type 4, parent 31, next sibling -1, first child 37, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1118, -7381, -1363, 0}, {1118, 214, 1363, 0}, {-1337, -7381, -266, 0}, {0, -7381, -1363, 0}, {0, -7381, 1363, 0}, {-1337, 214, -266, 0}} },
        .vertices = {
            {0, -6627, 1169, 0}, {0, -7381, 0, 0}, {-1119, 215, 0, 0}, {-930, -6627, 0, 0},
            {0, 215, -1364, 0}, {0, -6627, -1169, 0}, {1119, 215, 0, 0}, {930, -6627, 0, 0},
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
    /* node 37: type 4, parent 36, next sibling -1, first child -1, next root -1 */
    .node37 = {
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-180, -7045, 0}, 0},
    },
};
