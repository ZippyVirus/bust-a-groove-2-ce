/* BAG1 Heat costume-2 model: BAG1 PLAYER4/P_HEATA4.DFS child 0 in the BAG2 layout. */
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
} Heat1AltModelNode00;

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
} Heat1AltModelNode01;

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
} Heat1AltModelNode02;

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
} Heat1AltModelNode03;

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
} Heat1AltModelNode04;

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
} Heat1AltModelNode05;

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
} Heat1AltModelNode06;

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
} Heat1AltModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[6];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group4;
    u32 copy_out[6];
    Bag2Prim06 prims06[1];
    Bag2Prim08 prims08[1];
    Bag2NodeTransform transform;
} Heat1AltModelNode08;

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
} Heat1AltModelNode09;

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
} Heat1AltModelNode10;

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
} Heat1AltModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[91];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[48]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[43]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group7;
    u32 copy_in[9];
    Bag2Prim06 prims06[120];
    Bag2Prim07 prims07[27];
    Bag2Prim09 prims09[1];
    Bag2NodeTransform transform;
} Heat1AltModelNode12;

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
} Heat1AltModelNode13;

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
} Heat1AltModelNode14;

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
} Heat1AltModelNode15;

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
} Heat1AltModelNode16;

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
} Heat1AltModelNode17;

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
} Heat1AltModelNode18;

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
} Heat1AltModelNode19;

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
} Heat1AltModelNode20;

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
} Heat1AltModelNode21;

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
} Heat1AltModelNode22;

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
} Heat1AltModelNode23;

/* node 24: type 4, parent -1, next sibling -1, first child 25, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[11];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Heat1AltModelNode24;

/* node 25: type 4, parent 24, next sibling 26, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Heat1AltModelNode25;

/* node 26: type 4, parent 24, next sibling 27, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1AltModelNode26;

/* node 27: type 4, parent 24, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1AltModelNode27;

/* node 28: type 4, parent 27, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Heat1AltModelNode28;

/* node 29: type 4, parent 26, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Heat1AltModelNode29;

/* node 30: type 4, parent 25, next sibling -1, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Heat1AltModelNode30;

/* node 31: type 4, parent 30, next sibling 32, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1AltModelNode31;

/* node 32: type 4, parent 30, next sibling 33, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1AltModelNode32;

/* node 33: type 4, parent 30, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[26];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Heat1AltModelNode33;

/* node 34: type 4, parent 32, next sibling -1, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1AltModelNode34;

/* node 35: type 4, parent 34, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Heat1AltModelNode35;

/* node 36: type 4, parent 31, next sibling -1, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Heat1AltModelNode36;

/* node 37: type 4, parent 36, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Heat1AltModelNode37;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[38];
    Heat1AltModelNode00 node00;
    Heat1AltModelNode01 node01;
    Heat1AltModelNode02 node02;
    Heat1AltModelNode03 node03;
    Heat1AltModelNode04 node04;
    Heat1AltModelNode05 node05;
    Heat1AltModelNode06 node06;
    Heat1AltModelNode07 node07;
    Heat1AltModelNode08 node08;
    Heat1AltModelNode09 node09;
    Heat1AltModelNode10 node10;
    Heat1AltModelNode11 node11;
    Heat1AltModelNode12 node12;
    Heat1AltModelNode13 node13;
    Heat1AltModelNode14 node14;
    Heat1AltModelNode15 node15;
    Heat1AltModelNode16 node16;
    Heat1AltModelNode17 node17;
    Heat1AltModelNode18 node18;
    Heat1AltModelNode19 node19;
    Heat1AltModelNode20 node20;
    Heat1AltModelNode21 node21;
    Heat1AltModelNode22 node22;
    Heat1AltModelNode23 node23;
    Heat1AltModelNode24 node24;
    Heat1AltModelNode25 node25;
    Heat1AltModelNode26 node26;
    Heat1AltModelNode27 node27;
    Heat1AltModelNode28 node28;
    Heat1AltModelNode29 node29;
    Heat1AltModelNode30 node30;
    Heat1AltModelNode31 node31;
    Heat1AltModelNode32 node32;
    Heat1AltModelNode33 node33;
    Heat1AltModelNode34 node34;
    Heat1AltModelNode35 node35;
    Heat1AltModelNode36 node36;
    Heat1AltModelNode37 node37;
} Heat1AltModel;
_Static_assert(sizeof(Heat1AltModel) == 55084, "Heat1AltModel: model block size");

const Heat1AltModel heat1_alt_model = {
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
        .group0 = { {{211, 15, 0, 0}, 25}, {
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
        .group2 = { {{211, 15, 0, 0}, 22}, {
            {4475, -1248, -3000, 0}, {-1687, -4573, -2611, 0}, {5107, 1022, -1859, 0},
            {2976, 384, -4645, 0}, {-517, -4765, 2758, 0}, {731, -2915, -4642, 0},
            {-5107, 1022, -1859, 0}, {-731, -2915, -4642, 0}, {-1691, -1297, 5102, 0},
            {-699, -2068, 5081, 0}, {3344, -2942, -3277, 0}, {1687, -4573, -2611, 0},
            {0, -1100, -5419, 0}, {-2976, 384, -4645, 0}, {-4475, -1248, -3000, 0},
            {1662, -1097, -5159, 0}, {0, -1220, 5393, 0}, {-1662, -1097, -5159, 0},
            {1691, -1297, 5102, 0}, {699, -2068, 5081, 0}, {517, -4765, 2758, 0},
            {-3344, -2942, -3277, 0},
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
        .group0 = { {{211, 15, 0, 0}, 10}, {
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
        .group0 = { {{211, 15, 0, 0}, 15}, {
            {-5164, -547, -1900, 0}, {-2329, -595, 4980, 0}, {5065, 120, 2216, 0},
            {5092, 313, -2134, 0}, {-3520, -36, -4264, 0}, {5115, -348, 2072, 0},
            {-3112, -607, -4530, 0}, {-5524, -185, -164, 0}, {1505, -469, -5300, 0},
            {2959, -532, 4641, 0}, {-5276, -583, 1550, 0}, {1391, -48, 5352, 0},
            {-4034, -143, 3779, 0}, {4863, -202, -2625, 0}, {2086, 175, -5118, 0},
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
        .group0 = { {{211, 15, 0, 0}, 15}, {
            {-5164, -547, 1900, 0}, {-2329, -595, -4980, 0}, {5065, 120, -2216, 0},
            {5092, 313, 2134, 0}, {-3520, -36, 4264, 0}, {5115, -348, -2072, 0},
            {-3112, -607, 4530, 0}, {-5524, -185, 164, 0}, {1505, -469, 5300, 0},
            {2959, -532, -4641, 0}, {-5276, -583, -1550, 0}, {1391, -48, -5352, 0},
            {-4034, -143, -3779, 0}, {4863, -202, 2625, 0}, {2086, 175, 5118, 0},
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
        .group0 = { {{211, 15, 0, 0}, 17}, {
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
        .group2 = { {{211, 15, 0, 0}, 16}, {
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
        .group4 = { {{211, 15, 0, 0}, 8}, {
            {2596, -119, -4881, 0}, {-4813, 237, -2713, 0}, {-2956, -62, -4673, 0},
            {5430, 616, 841, 0}, {-5494, 271, 564, 0}, {-2894, -19, -4712, 0}, {3058, 576, 4571, 0},
            {-2984, 699, 4602, 0},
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
        .group0 = { {{211, 15, 0, 0}, 17}, {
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
        .group2 = { {{211, 15, 0, 0}, 16}, {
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
        .group4 = { {{211, 15, 0, 0}, 8}, {
            {2596, -119, 4881, 0}, {-4813, 237, 2713, 0}, {-2956, -62, 4673, 0},
            {5430, 616, -841, 0}, {-5494, 271, -564, 0}, {-2894, -19, 4711, 0},
            {3058, 576, -4571, 0}, {-2984, 699, -4602, 0},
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
            .vertex_count = 6, .normal_base = 364, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 0,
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
        .group2 = { {{108, 12, 0, 0}, 1}, {
            {0, 801, -5471, 0},
        } },
        .group3 = { {{211, 15, 0, 0}, 6}, {
            {0, 1769, 4586, 0}, {0, 801, -5471, 0}, {0, 1769, 4586, 0}, {0, 801, -5471, 0},
            {0, 801, -5471, 0}, {0, 1769, 4586, 0},
        } },
        .group4 = { {{242, 242, 242, 0}, 4}, {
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
            .vertex_count = 20, .normal_base = 377, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 10,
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
        .group0 = { {{211, 15, 0, 0}, 10}, {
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
        .group2 = { {{211, 15, 0, 0}, 12}, {
            {1701, 5261, 14, 0}, {830, 5071, -2043, 0}, {2619, 810, 4802, 0},
            {3978, -1642, 3473, 0}, {295, 1944, 5168, 0}, {4786, -1487, -2337, 0},
            {2022, 2847, 4288, 0}, {1284, 159, 5376, 0}, {5157, -1538, -1273, 0},
            {1035, 4810, -2524, 0}, {1401, 3825, 3739, 0}, {-424, 5369, -1251, 0},
        } },
        .group3 = { {{242, 242, 242, 0}, 4}, {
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
            {{0, 3, 6, 15}, {401, 402, 406}, {0, 0}},
            {{0, 24, 29, 22}, {73, 81, 370}, {0, 0}},
            {{0, 6, 21, 24}, {402, 74, 73}, {0, 0}},
            {{0, 2, 19, 17}, {400, 410, 408}, {0, 0}},
            {{0, 21, 6, 16}, {74, 402, 407}, {0, 0}},
            {{0, 10, 26, 16}, {404, 77, 407}, {0, 0}},
            {{0, 16, 26, 21}, {407, 77, 74}, {0, 0}},
            {{0, 14, 8, 18}, {405, 403, 409}, {0, 0}},
            {{0, 8, 23, 18}, {403, 368, 409}, {0, 0}},
            {{0, 23, 8, 22}, {368, 403, 370}, {0, 0}},
            {{0, 24, 15, 6}, {73, 406, 402}, {0, 0}},
            {{0, 15, 14, 3}, {406, 405, 401}, {0, 0}},
            {{0, 8, 15, 22}, {403, 406, 370}, {0, 0}},
            {{0, 15, 24, 22}, {406, 73, 370}, {0, 0}},
            {{0, 15, 8, 14}, {406, 403, 405}, {0, 0}},
        },
        .prims07 = {
            {{1, 0, 14, 18}, {409, 405, 399, 399}},
            {{0, 1, 2, 17}, {408, 400, 399, 399}},
        },
        .prims08 = {
            {{0, 11, 4, 5}, {382, 377, 378}, {393, 388, 389}, {{223, 144}, {243, 125}, {233, 115}}, 0x20, 3},
            {{0, 9, 13, 12}, {380, 384, 383}, {391, 395, 394}, {{201, 146}, {201, 151}, {222, 152}}, 0x20, 3},
            {{0, 11, 10, 4}, {382, 381, 377}, {393, 392, 388}, {{223, 144}, {245, 141}, {243, 125}}, 0x20, 3},
            {{0, 19, 20, 7}, {386, 367, 379}, {398, 365, 390}, {{179, 105}, {188, 109}, {182, 107}}, 0x20, 3},
            {{0, 27, 9, 7}, {372, 380, 379}, {365, 391, 390}, {{189, 142}, {177, 145}, {182, 107}}, 0x20, 3},
            {{0, 19, 7, 17}, {386, 379, 385}, {398, 390, 397}, {{179, 105}, {182, 107}, {151, 101}}, 0x20, 3},
            {{0, 5, 17, 7}, {378, 385, 379}, {389, 397, 390}, {{144, 115}, {151, 101}, {182, 107}}, 0x20, 3},
            {{0, 28, 13, 27}, {80, 384, 372}, {90, 395, 365}, {{190, 168}, {201, 151}, {189, 142}}, 0x20, 3},
            {{0, 25, 13, 28}, {76, 384, 80}, {86, 395, 90}, {{216, 163}, {201, 151}, {190, 168}}, 0x20, 3},
            {{0, 13, 25, 12}, {384, 76, 383}, {395, 86, 394}, {{201, 151}, {216, 163}, {222, 152}}, 0x20, 3},
            {{0, 12, 25, 26}, {383, 76, 77}, {394, 86, 87}, {{222, 152}, {216, 163}, {232, 176}}, 0x20, 3},
            {{0, 11, 5, 7}, {382, 378, 379}, {393, 389, 390}, {{155, 144}, {144, 115}, {182, 107}}, 0x20, 3},
            {{0, 7, 9, 11}, {379, 380, 382}, {390, 391, 393}, {{182, 107}, {177, 145}, {155, 144}}, 0x20, 3},
            {{0, 10, 11, 12}, {381, 382, 383}, {392, 393, 394}, {{245, 141}, {223, 144}, {222, 152}}, 0x20, 3},
            {{0, 7, 20, 27}, {379, 367, 372}, {390, 365, 365}, {{182, 107}, {188, 109}, {189, 142}}, 0x20, 3},
            {{0, 13, 9, 27}, {384, 380, 372}, {395, 391, 365}, {{201, 151}, {201, 146}, {189, 142}}, 0x20, 3},
            {{0, 12, 11, 9}, {383, 382, 380}, {394, 393, 391}, {{222, 152}, {223, 144}, {201, 146}}, 0x20, 3},
            {{0, 26, 10, 12}, {77, 381, 383}, {87, 392, 394}, {{232, 176}, {245, 141}, {222, 152}}, 0x20, 3},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 3088, 1382}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 14, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 20, .normal_base = 415, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 10,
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
        .group0 = { {{211, 15, 0, 0}, 10}, {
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
        .group2 = { {{211, 15, 0, 0}, 12}, {
            {1701, 5261, -14, 0}, {830, 5071, 2043, 0}, {2619, 810, -4802, 0},
            {3978, -1642, -3473, 0}, {295, 1944, -5168, 0}, {4786, -1487, 2337, 0},
            {2022, 2847, -4288, 0}, {1284, 159, -5376, 0}, {5157, -1538, 1273, 0},
            {1035, 4810, 2524, 0}, {1401, 3825, -3739, 0}, {-424, 5369, 1251, 0},
        } },
        .group3 = { {{242, 242, 242, 0}, 4}, {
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
            {{0, 15, 6, 3}, {444, 440, 439}, {0, 0}},
            {{0, 22, 29, 24}, {370, 81, 75}, {0, 0}},
            {{0, 24, 21, 6}, {75, 72, 440}, {0, 0}},
            {{0, 17, 19, 2}, {446, 448, 438}, {0, 0}},
            {{0, 16, 6, 21}, {445, 440, 72}, {0, 0}},
            {{0, 16, 26, 10}, {445, 79, 442}, {0, 0}},
            {{0, 21, 26, 16}, {72, 79, 445}, {0, 0}},
            {{0, 18, 8, 14}, {447, 441, 443}, {0, 0}},
            {{0, 18, 23, 8}, {447, 371, 441}, {0, 0}},
            {{0, 22, 8, 23}, {370, 441, 371}, {0, 0}},
            {{0, 6, 15, 24}, {440, 444, 75}, {0, 0}},
            {{0, 3, 14, 15}, {439, 443, 444}, {0, 0}},
            {{0, 22, 15, 8}, {370, 444, 441}, {0, 0}},
            {{0, 22, 24, 15}, {370, 75, 444}, {0, 0}},
            {{0, 14, 8, 15}, {443, 441, 444}, {0, 0}},
        },
        .prims07 = {
            {{1, 18, 14, 0}, {437, 443, 447, 437}},
            {{0, 17, 2, 1}, {437, 438, 446, 437}},
        },
        .prims08 = {
            {{0, 5, 4, 11}, {416, 415, 420}, {427, 426, 431}, {{233, 115}, {243, 125}, {223, 144}}, 0x20, 3},
            {{0, 12, 13, 9}, {421, 422, 418}, {432, 433, 429}, {{222, 152}, {201, 151}, {201, 146}}, 0x20, 3},
            {{0, 4, 10, 11}, {415, 419, 420}, {426, 430, 431}, {{243, 125}, {245, 141}, {223, 144}}, 0x20, 3},
            {{0, 7, 20, 19}, {417, 369, 424}, {428, 365, 436}, {{195, 107}, {190, 109}, {199, 106}}, 0x20, 3},
            {{0, 7, 9, 27}, {417, 418, 372}, {428, 429, 365}, {{195, 107}, {201, 146}, {189, 142}}, 0x20, 3},
            {{0, 17, 7, 19}, {423, 417, 424}, {435, 428, 436}, {{226, 102}, {195, 107}, {199, 106}}, 0x20, 3},
            {{0, 7, 17, 5}, {417, 423, 416}, {428, 435, 427}, {{195, 107}, {226, 102}, {233, 115}}, 0x20, 3},
            {{0, 27, 13, 28}, {372, 422, 80}, {365, 433, 90}, {{189, 142}, {201, 151}, {190, 168}}, 0x20, 3},
            {{0, 28, 13, 25}, {80, 422, 78}, {90, 433, 88}, {{190, 168}, {201, 151}, {216, 163}}, 0x20, 3},
            {{0, 12, 25, 13}, {421, 78, 422}, {432, 88, 433}, {{222, 152}, {216, 163}, {201, 151}}, 0x20, 3},
            {{0, 26, 25, 12}, {79, 78, 421}, {89, 88, 432}, {{232, 176}, {216, 163}, {222, 152}}, 0x20, 3},
            {{0, 7, 5, 11}, {417, 416, 420}, {428, 427, 431}, {{195, 107}, {233, 115}, {223, 144}}, 0x20, 3},
            {{0, 11, 9, 7}, {420, 418, 417}, {431, 429, 428}, {{223, 144}, {201, 146}, {195, 107}}, 0x20, 3},
            {{0, 12, 11, 10}, {421, 420, 419}, {432, 431, 430}, {{222, 152}, {223, 144}, {245, 141}}, 0x20, 3},
            {{0, 27, 20, 7}, {372, 369, 417}, {365, 365, 428}, {{189, 142}, {190, 109}, {195, 107}}, 0x20, 3},
            {{0, 27, 9, 13}, {372, 418, 422}, {365, 429, 433}, {{189, 142}, {201, 146}, {201, 151}}, 0x20, 3},
            {{0, 9, 11, 12}, {418, 420, 421}, {429, 431, 432}, {{201, 146}, {223, 144}, {222, 152}}, 0x20, 3},
            {{0, 12, 10, 26}, {421, 419, 79}, {432, 430, 89}, {{222, 152}, {245, 141}, {232, 176}}, 0x20, 3},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3088, 1382}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 40, .normal_base = 453, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 9, .copy_in_count = 12,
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
        .group1 = { {{242, 242, 242, 0}, 10}, {
            {-2464, 1855, 4590, 0}, {2464, 1855, 4590, 0}, {-4686, 2094, 2058, 0},
            {4686, 2094, 2058, 0}, {4861, 2372, -1150, 0}, {2617, 1953, -4463, 0},
            {-2617, 1953, -4463, 0}, {-4861, 2372, -1150, 0}, {0, 1492, -5324, 0},
            {0, 2309, 5024, 0},
        } },
        .group2 = { {{242, 242, 242, 0}, 10}, {
            {-4964, -1666, -1778, 0}, {-5069, -1461, 1658, 0}, {-2716, -1657, -4523, 0},
            {-3258, -1294, 4276, 0}, {4964, -1666, -1778, 0}, {5069, -1461, 1658, 0},
            {2716, -1657, -4523, 0}, {3258, -1294, 4276, 0}, {0, -1530, -5314, 0},
            {0, -1052, 5429, 0},
        } },
        .group3 = { {{242, 242, 242, 0}, 14}, {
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
            {{0, 15, 39, 20}, {464, 472, 467}, {0, 0}},
            {{0, 12, 15, 20}, {461, 464, 467}, {0, 0}},
            {{0, 12, 13, 14}, {461, 462, 463}, {0, 0}},
            {{0, 16, 25, 28}, {465, 469, 471}, {0, 0}},
            {{0, 39, 24, 20}, {472, 468, 467}, {0, 0}},
            {{0, 19, 14, 13}, {466, 463, 462}, {0, 0}},
            {{0, 25, 14, 19}, {469, 463, 466}, {0, 0}},
            {{0, 49, 44, 30}, {450, 452, 474}, {0, 0}},
            {{0, 28, 25, 19}, {471, 469, 466}, {0, 0}},
            {{0, 30, 44, 51}, {474, 452, 375}, {0, 0}},
            {{0, 19, 22, 28}, {500, 502, 506}, {0, 0}},
            {{0, 27, 11, 8}, {505, 497, 495}, {0, 0}},
            {{0, 29, 42, 48}, {473, 414, 412}, {0, 0}},
            {{0, 46, 42, 29}, {373, 414, 473}, {0, 0}},
            {{0, 40, 41, 35}, {411, 413, 479}, {0, 0}},
            {{0, 31, 48, 40}, {475, 412, 411}, {0, 0}},
            {{0, 37, 47, 45}, {481, 374, 376}, {0, 0}},
            {{0, 1, 2, 8}, {454, 455, 459}, {0, 0}},
            {{0, 9, 24, 39}, {460, 468, 472}, {0, 0}},
            {{0, 27, 4, 5}, {470, 457, 458}, {0, 0}},
            {{0, 2, 1, 0}, {455, 454, 453}, {0, 0}},
            {{0, 9, 3, 0}, {460, 456, 453}, {0, 0}},
            {{0, 26, 11, 27}, {504, 497, 505}, {0, 0}},
            {{0, 9, 39, 3}, {460, 472, 456}, {0, 0}},
            {{0, 8, 2, 4}, {459, 455, 457}, {0, 0}},
            {{0, 8, 4, 27}, {459, 457, 470}, {0, 0}},
            {{0, 38, 51, 46}, {482, 375, 373}, {0, 0}},
            {{0, 28, 22, 26}, {506, 502, 504}, {0, 0}},
            {{0, 26, 27, 28}, {504, 505, 506}, {0, 0}},
            {{0, 43, 49, 32}, {449, 450, 476}, {0, 0}},
            {{0, 35, 41, 47}, {479, 413, 374}, {0, 0}},
            {{0, 45, 50, 34}, {376, 451, 478}, {0, 0}},
            {{0, 34, 50, 43}, {478, 451, 449}, {0, 0}},
            {{0, 48, 31, 29}, {412, 475, 473}, {0, 0}},
            {{0, 30, 32, 49}, {474, 476, 450}, {0, 0}},
            {{0, 29, 38, 46}, {473, 482, 373}, {0, 0}},
            {{0, 51, 38, 30}, {375, 482, 474}, {0, 0}},
            {{0, 32, 33, 43}, {476, 477, 449}, {0, 0}},
            {{0, 43, 33, 34}, {449, 477, 478}, {0, 0}},
            {{0, 34, 37, 45}, {478, 481, 376}, {0, 0}},
            {{0, 47, 37, 35}, {374, 481, 479}, {0, 0}},
            {{0, 35, 36, 40}, {479, 480, 411}, {0, 0}},
            {{0, 40, 36, 31}, {411, 480, 475}, {0, 0}},
            {{0, 0, 3, 2}, {453, 456, 455}, {0, 0}},
            {{0, 14, 15, 12}, {463, 464, 461}, {0, 0}},
        },
        .prims07 = {
            {{34, 21, 23, 37}, {491, 491, 489, 489}},
            {{33, 32, 18, 17}, {487, 488, 488, 487}},
            {{33, 17, 21, 34}, {489, 489, 487, 487}},
            {{13, 18, 22, 19}, {500, 502, 499, 499}},
            {{20, 24, 23, 21}, {501, 503, 503, 501}},
            {{20, 21, 17, 12}, {498, 498, 501, 501}},
            {{13, 12, 17, 18}, {499, 498, 498, 499}},
            {{27, 5, 16, 28}, {471, 465, 458, 470}},
            {{1, 7, 6, 0}, {493, 493, 494, 494}},
            {{9, 0, 6, 10}, {496, 493, 493, 496}},
            {{9, 10, 23, 24}, {503, 503, 496, 496}},
            {{1, 8, 11, 7}, {494, 497, 495, 494}},
            {{35, 37, 23, 10}, {485, 491, 491, 485}},
            {{30, 38, 26, 22}, {490, 492, 492, 490}},
            {{18, 32, 30, 22}, {490, 490, 488, 488}},
            {{29, 11, 26, 38}, {492, 492, 486, 486}},
            {{7, 11, 29, 31}, {484, 486, 486, 484}},
            {{36, 6, 7, 31}, {484, 484, 483, 483}},
            {{36, 35, 10, 6}, {483, 485, 485, 483}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4915, 291}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 91, .normal_base = 512, .group_count_a = 8, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 9,
            .prim_count = {[6] = 120, [7] = 27, [9] = 1},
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
            {-1605, 5932, 618, 0}, {-2781, 4024, -869, 0}, {-2092, -120, -2507, 0},
            {-1448, 1883, -3265, 0}, {-1181, 7339, -2796, 0}, {-1584, 6846, -928, 0},
            {1181, 7339, -2796, 0}, {1584, 6846, -928, 0}, {0, 7302, -502, 0}, {0, 7659, -2332, 0},
            {-2205, 4905, -2991, 0}, {1605, 5932, 618, 0}, {2715, 2633, -2091, 0},
            {2063, 1372, -32, 0}, {-1119, 6396, -3727, 0}, {2886, -692, -1773, 0},
            {2464, 2857, -2231, 0}, {2781, 4024, -869, 0}, {2565, 2193, 721, 0},
            {2281, -1052, -2591, 0}, {901, 179, -2171, 0}, {2448, 5990, -1934, 0},
            {1448, 1883, -3265, 0}, {2205, 4905, -2991, 0}, {0, 6309, 1191, 0},
            {-241, -1018, 1837, 0}, {2098, 681, -1171, 0}, {-901, 179, -2171, 0},
            {1356, -238, 465, 0}, {2421, 1547, -45, 0}, {-2049, 1824, 560, 0}, {2049, 1824, 560, 0},
            {-1156, 2261, -3159, 0}, {1156, 2261, -3159, 0}, {-861, 5208, 2398, 0},
            {861, 5208, 2398, 0}, {1924, 4901, 1850, 0}, {-1924, 4901, 1850, 0},
            {-3016, 2466, -452, 0}, {3016, 2466, -452, 0}, {-2593, 1006, -1354, 0},
            {2593, 1006, -1354, 0}, {1119, 6396, -3727, 0},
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
        .group3 = { {{108, 12, 0, 0}, 48}, {
            {-3004, 3705, 1187, 0}, {2271, -176, -4355, 0}, {-2740, -1638, -3737, 0},
            {3004, 3705, 1187, 0}, {-4210, -75, -2535, 0}, {-4784, 624, 938, 0},
            {-3391, -2656, 2368, 0}, {-3963, -526, 2859, 0}, {1435, -1020, 4589, 0},
            {0, 4401, 2189, 0}, {-1435, -1020, 4589, 0}, {3963, -526, 2859, 0}, {4784, 624, 938, 0},
            {2740, -1638, -3737, 0}, {-2271, -176, -4355, 0}, {-4439, 2035, -561, 0},
            {-3485, 675, -3400, 0}, {-3276, 3575, 803, 0}, {-4352, 1983, -1133, 0},
            {-1212, -496, -4738, 0}, {-2144, 4079, -1711, 0}, {-2872, 3789, 1246, 0},
            {2144, 4079, -1711, 0}, {2872, 3789, 1246, 0}, {0, 4602, 1726, 0}, {0, 4904, -333, 0},
            {-4069, 502, -2711, 0}, {3276, 3575, 803, 0}, {4210, -75, -2535, 0},
            {-2503, 2220, -3601, 0}, {3485, 675, -3400, 0}, {4352, 1983, -1133, 0},
            {3391, -2656, 2368, 0}, {4439, 2035, -561, 0}, {1212, -496, -4738, 0},
            {4069, 502, -2711, 0}, {0, 4744, 1284, 0}, {-1976, -198, -4496, 0},
            {1976, -198, -4496, 0}, {-1454, 2650, 3876, 0}, {1454, 2650, 3876, 0},
            {3619, 1663, 2880, 0}, {-3619, 1663, 2880, 0}, {-4847, -578, 573, 0},
            {4847, -578, 573, 0}, {-4108, -2693, 167, 0}, {4108, -2693, 167, 0},
            {2503, 2220, -3601, 0},
        } },
        .group4 = { {{102, 79, 24, 0}, 14}, {
            {-1378, -4413, -1668, 0}, {-1207, 4084, -2455, 0}, {1378, -4413, -1668, 0},
            {2370, -1771, -3925, 0}, {3182, 2849, -2433, 0}, {-306, 4717, -1347, 0},
            {306, 4717, -1347, 0}, {-1003, 3276, -3525, 0}, {-3182, 2849, -2433, 0},
            {1003, 3276, -3525, 0}, {-2370, -1771, -3925, 0}, {-385, 1151, -4763, 0},
            {1207, 4084, -2455, 0}, {385, 1151, -4763, 0},
        } },
        .group5 = { {{108, 12, 0, 0}, 43}, {
            {1328, -6994, 10016, 0}, {-7509, 9263, 2968, 0}, {-3825, -11545, -1753, 0},
            {7509, 9263, 2968, 0}, {-10526, -188, -6338, 0}, {-8448, 6986, -5552, 0},
            {-8477, -6641, 5920, 0}, {4956, -7093, 8724, 0}, {-4956, -7093, 8724, 0},
            {-9908, -1314, 7148, 0}, {3587, -2549, 11473, 0}, {0, 11002, 5472, 0},
            {-3587, -2549, 11473, 0}, {-6012, -10366, 2719, 0}, {9908, -1314, 7148, 0},
            {-1328, -6994, 10016, 0}, {0, -6767, 10257, 0}, {8448, 6986, -5552, 0},
            {3825, -11545, -1753, 0}, {-4895, -9566, 5961, 0}, {-6632, -8767, 5491, 0},
            {-8711, 1687, -8501, 0}, {-8190, 8938, 2008, 0}, {-10881, 4957, -2833, 0},
            {-5627, 2418, -10653, 0}, {8190, 8938, 2008, 0}, {10526, -188, -6338, 0},
            {4895, -9566, 5961, 0}, {8711, 1687, -8501, 0}, {10881, 4957, -2833, 0},
            {8477, -6641, 5920, 0}, {2274, -11850, -2326, 0}, {5627, 2418, -10653, 0},
            {0, 11861, 3211, 0}, {6012, -10366, 2719, 0}, {-2274, -11850, -2326, 0},
            {6632, -8767, 5491, 0}, {-4395, -9165, 6906, 0}, {4395, -9165, 6906, 0},
            {-1528, 1946, -12036, 0}, {1528, 1946, -12036, 0}, {-10270, -6734, 417, 0},
            {10270, -6734, 417, 0},
        } },
        .group6 = { {{108, 12, 0, 0}, 4}, {
            {1435, -1020, 4589, 0}, {-1435, -1020, 4589, 0}, {-1454, 2650, 3876, 0},
            {1454, 2650, 3876, 0},
        } },
        .group7 = { {{127, 127, 127, 0}, 4}, {
            {1196, -850, 3824, 0}, {-1196, -850, 3824, 0}, {-1212, 2208, 3230, 0},
            {1212, 2208, 3230, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2831, 91), BAG2_COPY_IN(2819, 92), BAG2_COPY_IN(2818, 93),
            BAG2_COPY_IN(2832, 94), BAG2_COPY_IN(2820, 95), BAG2_COPY_IN(2855, 96),
            BAG2_COPY_IN(2830, 97), BAG2_COPY_IN(2821, 98), BAG2_COPY_IN(2841, 99),
        },
        .prims06 = {
            {{0, 34, 35, 36}, {534, 535, 536}, {0, 0}},
            {{0, 31, 32, 93}, {547, 548, 507}, {0, 0}},
            {{0, 86, 88, 13}, {597, 599, 558}, {0, 0}},
            {{0, 38, 58, 47}, {568, 580, 570}, {0, 0}},
            {{0, 96, 68, 75}, {511, 613, 615}, {0, 0}},
            {{0, 50, 35, 33}, {611, 606, 605}, {0, 0}},
            {{0, 50, 36, 35}, {611, 607, 606}, {0, 0}},
            {{0, 60, 89, 87}, {582, 600, 598}, {0, 0}},
            {{0, 35, 34, 33}, {550, 549, 549}, {0, 0}},
            {{0, 64, 71, 2}, {584, 589, 555}, {0, 0}},
            {{0, 18, 86, 14}, {561, 597, 559}, {0, 0}},
            {{0, 1, 20, 82}, {554, 563, 593}, {0, 0}},
            {{0, 29, 87, 23}, {566, 598, 565}, {0, 0}},
            {{0, 80, 47, 51}, {655, 637, 640}, {0, 0}},
            {{0, 62, 52, 42}, {583, 574, 569}, {0, 0}},
            {{0, 23, 84, 29}, {565, 595, 566}, {0, 0}},
            {{0, 99, 94, 11}, {469, 465, 518}, {0, 0}},
            {{0, 9, 76, 99}, {516, 528, 469}, {0, 0}},
            {{0, 8, 27, 28}, {515, 520, 521}, {0, 0}},
            {{0, 52, 53, 42}, {574, 575, 569}, {0, 0}},
            {{0, 41, 45, 63}, {539, 541, 544}, {0, 0}},
            {{0, 59, 55, 69}, {581, 577, 587}, {0, 0}},
            {{0, 69, 54, 90}, {587, 576, 601}, {0, 0}},
            {{0, 18, 15, 86}, {561, 560, 597}, {0, 0}},
            {{0, 13, 14, 86}, {558, 559, 597}, {0, 0}},
            {{0, 2, 81, 64}, {555, 592, 584}, {0, 0}},
            {{0, 42, 58, 62}, {569, 580, 583}, {0, 0}},
            {{0, 95, 93, 28}, {457, 455, 521}, {0, 0}},
            {{0, 22, 75, 5}, {629, 651, 618}, {0, 0}},
            {{0, 17, 78, 15}, {624, 653, 622}, {0, 0}},
            {{0, 66, 87, 89}, {586, 598, 600}, {0, 0}},
            {{0, 47, 13, 51}, {637, 620, 640}, {0, 0}},
            {{0, 40, 15, 78}, {636, 622, 653}, {0, 0}},
            {{0, 22, 88, 40}, {629, 657, 636}, {0, 0}},
            {{0, 48, 49, 42}, {571, 572, 569}, {0, 0}},
            {{0, 30, 89, 60}, {567, 600, 582}, {0, 0}},
            {{0, 13, 88, 5}, {558, 599, 556}, {0, 0}},
            {{0, 87, 29, 60}, {598, 566, 582}, {0, 0}},
            {{0, 46, 97, 44}, {542, 509, 540}, {0, 0}},
            {{0, 89, 77, 66}, {658, 652, 646}, {0, 0}},
            {{0, 15, 40, 88}, {622, 636, 657}, {0, 0}},
            {{0, 74, 61, 77}, {650, 643, 652}, {0, 0}},
            {{0, 40, 37, 22}, {636, 635, 629}, {0, 0}},
            {{0, 98, 3, 73}, {458, 512, 527}, {0, 0}},
            {{0, 21, 25, 17}, {628, 631, 624}, {0, 0}},
            {{0, 16, 23, 66}, {623, 630, 646}, {0, 0}},
            {{0, 15, 18, 17}, {622, 625, 624}, {0, 0}},
            {{0, 42, 53, 48}, {569, 575, 571}, {0, 0}},
            {{0, 71, 90, 2}, {589, 601, 555}, {0, 0}},
            {{0, 38, 62, 58}, {568, 583, 580}, {0, 0}},
            {{0, 69, 65, 59}, {587, 585, 581}, {0, 0}},
            {{0, 6, 91, 97}, {546, 510, 509}, {0, 0}},
            {{0, 97, 99, 76}, {463, 469, 528}, {0, 0}},
            {{0, 93, 92, 31}, {507, 508, 547}, {0, 0}},
            {{0, 5, 88, 22}, {618, 657, 629}, {0, 0}},
            {{0, 74, 89, 30}, {650, 658, 634}, {0, 0}},
            {{0, 12, 84, 83}, {557, 595, 594}, {0, 0}},
            {{0, 82, 85, 1}, {593, 596, 554}, {0, 0}},
            {{0, 41, 63, 44}, {539, 544, 540}, {0, 0}},
            {{0, 44, 74, 41}, {540, 545, 539}, {0, 0}},
            {{0, 63, 46, 44}, {544, 542, 540}, {0, 0}},
            {{0, 3, 98, 95}, {512, 458, 457}, {0, 0}},
            {{0, 92, 96, 31}, {508, 511, 547}, {0, 0}},
            {{0, 60, 70, 30}, {582, 588, 567}, {0, 0}},
            {{0, 5, 51, 13}, {556, 573, 558}, {0, 0}},
            {{0, 88, 86, 15}, {599, 597, 560}, {0, 0}},
            {{0, 14, 85, 18}, {559, 596, 561}, {0, 0}},
            {{0, 87, 66, 23}, {598, 586, 565}, {0, 0}},
            {{0, 84, 23, 19}, {595, 565, 562}, {0, 0}},
            {{0, 95, 28, 27}, {457, 521, 520}, {0, 0}},
            {{0, 27, 3, 95}, {520, 512, 457}, {0, 0}},
            {{0, 83, 20, 12}, {594, 563, 557}, {0, 0}},
            {{0, 82, 21, 85}, {593, 564, 596}, {0, 0}},
            {{0, 22, 36, 50}, {603, 607, 611}, {0, 0}},
            {{0, 43, 41, 74}, {609, 608, 614}, {0, 0}},
            {{0, 39, 7, 8}, {523, 514, 515}, {0, 0}},
            {{0, 47, 80, 38}, {570, 591, 568}, {0, 0}},
            {{0, 14, 1, 85}, {559, 554, 596}, {0, 0}},
            {{0, 66, 79, 16}, {646, 654, 623}, {0, 0}},
            {{0, 24, 44, 4}, {519, 525, 513}, {0, 0}},
            {{0, 84, 12, 29}, {595, 557, 566}, {0, 0}},
            {{0, 97, 46, 6}, {509, 552, 546}, {0, 0}},
            {{0, 44, 61, 74}, {540, 543, 545}, {0, 0}},
            {{0, 82, 20, 83}, {593, 563, 594}, {0, 0}},
            {{0, 77, 89, 74}, {652, 658, 650}, {0, 0}},
            {{0, 32, 34, 39}, {533, 534, 538}, {0, 0}},
            {{0, 45, 41, 43}, {610, 608, 609}, {0, 0}},
            {{0, 67, 63, 45}, {553, 553, 551}, {0, 0}},
            {{0, 70, 64, 81}, {648, 644, 656}, {0, 0}},
            {{0, 28, 39, 8}, {521, 523, 515}, {0, 0}},
            {{0, 6, 96, 91}, {546, 511, 510}, {0, 0}},
            {{0, 39, 34, 36}, {538, 534, 536}, {0, 0}},
            {{0, 19, 0, 26}, {626, 616, 632}, {0, 0}},
            {{0, 36, 22, 39}, {536, 532, 538}, {0, 0}},
            {{0, 39, 93, 32}, {538, 507, 533}, {0, 0}},
            {{0, 4, 44, 76}, {513, 525, 528}, {0, 0}},
            {{0, 85, 21, 18}, {596, 564, 561}, {0, 0}},
            {{0, 50, 75, 22}, {611, 615, 603}, {0, 0}},
            {{0, 76, 9, 4}, {528, 516, 513}, {0, 0}},
            {{0, 39, 22, 37}, {538, 532, 537}, {0, 0}},
            {{0, 90, 71, 69}, {601, 589, 587}, {0, 0}},
            {{0, 39, 28, 93}, {523, 521, 455}, {0, 0}},
            {{0, 30, 68, 74}, {634, 647, 650}, {0, 0}},
            {{0, 70, 60, 64}, {648, 642, 644}, {0, 0}},
            {{0, 79, 66, 77}, {654, 646, 652}, {0, 0}},
            {{0, 69, 55, 54}, {587, 577, 576}, {0, 0}},
            {{0, 97, 76, 44}, {463, 528, 525}, {0, 0}},
            {{0, 67, 45, 43}, {612, 610, 609}, {0, 0}},
            {{0, 10, 11, 94}, {517, 518, 465}, {0, 0}},
            {{0, 54, 57, 52}, {576, 579, 574}, {0, 0}},
            {{0, 16, 0, 19}, {623, 616, 626}, {0, 0}},
            {{0, 84, 19, 83}, {595, 562, 594}, {0, 0}},
            {{0, 33, 31, 96}, {605, 604, 511}, {0, 0}},
            {{0, 26, 21, 19}, {632, 628, 626}, {0, 0}},
            {{0, 26, 25, 21}, {632, 631, 628}, {0, 0}},
            {{0, 74, 68, 43}, {614, 613, 609}, {0, 0}},
            {{0, 96, 6, 67}, {511, 602, 612}, {0, 0}},
            {{0, 19, 23, 16}, {626, 630, 623}, {0, 0}},
            {{0, 17, 18, 21}, {624, 625, 628}, {0, 0}},
            {{0, 99, 11, 9}, {469, 518, 516}, {0, 0}},
        },
        .prims07 = {
            {{7, 40, 78, 8}, {515, 530, 524, 514}},
            {{10, 94, 98, 73}, {527, 458, 465, 517}},
            {{2, 90, 62, 38}, {568, 583, 601, 555}},
            {{31, 33, 34, 32}, {548, 549, 549, 547}},
            {{43, 68, 96, 67}, {612, 511, 613, 609}},
            {{2, 38, 80, 81}, {592, 591, 568, 555}},
            {{51, 5, 30, 70}, {588, 567, 556, 573}},
            {{58, 42, 49, 47}, {570, 572, 569, 580}},
            {{53, 56, 72, 48}, {571, 590, 578, 575}},
            {{49, 48, 1, 14}, {621, 617, 638, 639}},
            {{48, 72, 20, 1}, {617, 627, 649, 638}},
            {{37, 40, 7, 39}, {523, 514, 524, 522}},
            {{49, 14, 13, 47}, {637, 620, 621, 639}},
            {{62, 90, 54, 52}, {574, 576, 601, 583}},
            {{57, 56, 53, 52}, {574, 575, 578, 579}},
            {{71, 64, 65, 69}, {587, 585, 584, 589}},
            {{80, 51, 70, 81}, {656, 648, 640, 655}},
            {{6, 46, 63, 67}, {553, 553, 552, 546}},
            {{68, 30, 5, 75}, {651, 618, 634, 647}},
            {{24, 4, 79, 77}, {529, 531, 513, 519}},
            {{59, 12, 20, 72}, {649, 627, 619, 641}},
            {{50, 33, 96, 75}, {615, 511, 605, 611}},
            {{55, 59, 72, 56}, {578, 590, 581, 577}},
            {{65, 29, 12, 59}, {641, 619, 633, 645}},
            {{61, 44, 24, 77}, {529, 519, 525, 526}},
            {{57, 54, 55, 56}, {578, 577, 576, 579}},
            {{65, 64, 60, 29}, {633, 642, 644, 645}},
        },
        .prims09 = {
            {{83, 19, 21, 82}, {661, 660, 659, 662}, {665, 664, 663, 666}, {{104, 171}, {102, 205}, {139, 205}, {137, 171}}, 0x20, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3325, 487}, 0},
    },
    /* node 13: type 1, parent 12, next sibling -1, first child -1, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 65, .normal_base = 667, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 0,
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
            {{0, 8, 7, 26}, {795, 794, 798}, {0, 0}},
            {{0, 54, 19, 4}, {802, 797, 793}, {0, 0}},
            {{0, 39, 45, 24}, {808, 809, 807}, {0, 0}},
            {{0, 61, 40, 31}, {803, 801, 800}, {0, 0}},
            {{0, 24, 33, 22}, {812, 813, 811}, {0, 0}},
            {{0, 39, 24, 22}, {808, 807, 806}, {0, 0}},
            {{0, 0, 45, 39}, {805, 809, 808}, {0, 0}},
            {{0, 0, 43, 45}, {810, 814, 815}, {0, 0}},
            {{0, 9, 30, 62}, {796, 799, 804}, {0, 0}},
        },
        .prims07 = {
            {{7, 19, 54, 26}, {798, 802, 797, 794}},
        },
        .prims08 = {
            {{0, 49, 43, 21}, {714, 708, 686}, {777, 771, 749}, {{111, 34}, {79, 40}, {88, 56}}, 0x20, 0},
            {{0, 5, 56, 55}, {672, 721, 720}, {735, 784, 783}, {{42, 81}, {14, 75}, {7, 101}}, 0x20, 0},
            {{0, 54, 4, 55}, {719, 671, 720}, {782, 734, 783}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 55, 13, 5}, {720, 679, 672}, {783, 742, 735}, {{0, 254}, {0, 254}, {0, 254}}, 0x20, 0},
            {{0, 57, 34, 53}, {722, 699, 718}, {785, 762, 781}, {{8, 59}, {5, 68}, {2, 65}}, 0x20, 0},
            {{0, 18, 49, 58}, {684, 714, 723}, {747, 777, 786}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 53, 28, 57}, {718, 693, 722}, {781, 756, 785}, {{0, 48}, {0, 50}, {0, 64}}, 0x20, 0},
            {{0, 25, 28, 53}, {690, 693, 718}, {753, 756, 781}, {{0, 64}, {0, 50}, {9, 55}}, 0x20, 0},
            {{0, 18, 41, 46}, {684, 706, 711}, {747, 769, 774}, {{0, 64}, {0, 50}, {9, 55}}, 0x20, 0},
            {{0, 18, 43, 49}, {684, 708, 714}, {747, 771, 777}, {{0, 64}, {0, 79}, {0, 70}}, 0x20, 0},
            {{0, 59, 56, 5}, {724, 721, 672}, {787, 784, 735}, {{31, 46}, {14, 75}, {42, 81}}, 0x20, 0},
            {{0, 64, 42, 41}, {729, 707, 706}, {792, 770, 769}, {{164, 42}, {138, 59}, {145, 87}}, 0x20, 0},
            {{0, 63, 57, 28}, {728, 722, 693}, {791, 785, 756}, {{62, 5}, {78, 47}, {43, 51}}, 0x20, 0},
            {{0, 34, 35, 29}, {699, 700, 694}, {762, 763, 757}, {{0, 86}, {14, 75}, {7, 101}}, 0x20, 0},
            {{0, 52, 14, 15}, {717, 680, 681}, {780, 743, 744}, {{106, 66}, {123, 48}, {113, 72}}, 0x20, 0},
            {{0, 55, 56, 49}, {720, 721, 714}, {783, 784, 777}, {{7, 101}, {14, 75}, {0, 86}}, 0x20, 0},
            {{0, 49, 21, 55}, {714, 686, 720}, {777, 749, 783}, {{111, 34}, {88, 56}, {113, 56}}, 0x20, 0},
            {{0, 14, 52, 36}, {680, 717, 701}, {743, 780, 764}, {{123, 48}, {106, 66}, {109, 24}}, 0x20, 0},
            {{0, 64, 10, 36}, {729, 676, 701}, {792, 739, 764}, {{137, 32}, {128, 20}, {109, 24}}, 0x20, 0},
            {{0, 57, 63, 62}, {722, 728, 727}, {785, 791, 790}, {{78, 47}, {62, 5}, {82, 0}}, 0x20, 0},
            {{0, 29, 35, 27}, {694, 700, 692}, {757, 763, 755}, {{7, 101}, {14, 75}, {42, 81}}, 0x20, 0},
            {{0, 15, 48, 52}, {681, 713, 717}, {744, 776, 780}, {{21, 34}, {10, 34}, {16, 22}}, 0x20, 0},
            {{0, 48, 17, 52}, {713, 683, 717}, {776, 746, 780}, {{113, 72}, {123, 48}, {106, 66}}, 0x20, 0},
            {{0, 36, 2, 63}, {701, 669, 728}, {764, 732, 791}, {{109, 24}, {128, 20}, {137, 32}}, 0x20, 0},
            {{0, 12, 50, 51}, {678, 715, 716}, {741, 778, 779}, {{68, 48}, {88, 56}, {52, 66}}, 0x20, 0},
            {{0, 53, 33, 25}, {718, 698, 690}, {781, 761, 753}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 63, 32, 14}, {728, 697, 680}, {791, 760, 743}, {{137, 32}, {126, 51}, {123, 48}}, 0x20, 0},
            {{0, 25, 15, 28}, {690, 681, 693}, {753, 744, 756}, {{0, 50}, {10, 34}, {9, 55}}, 0x20, 0},
            {{0, 33, 3, 25}, {698, 670, 690}, {761, 733, 753}, {{9, 55}, {7, 69}, {0, 79}}, 0x20, 0},
            {{0, 33, 24, 3}, {698, 689, 670}, {761, 752, 733}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 57, 62, 30}, {722, 727, 695}, {785, 790, 758}, {{78, 47}, {82, 0}, {102, 33}}, 0x20, 0},
            {{0, 9, 60, 30}, {675, 725, 695}, {738, 788, 758}, {{0, 37}, {31, 46}, {18, 50}}, 0x20, 0},
            {{0, 27, 6, 29}, {692, 673, 694}, {755, 736, 757}, {{0, 254}, {0, 254}, {0, 254}}, 0x20, 0},
            {{0, 51, 50, 11}, {716, 715, 677}, {779, 778, 740}, {{52, 66}, {88, 56}, {56, 82}}, 0x20, 0},
            {{0, 50, 23, 11}, {715, 688, 677}, {778, 751, 740}, {{41, 0}, {26, 15}, {27, 0}}, 0x20, 0},
            {{0, 41, 58, 64}, {706, 723, 729}, {769, 786, 792}, {{145, 87}, {180, 83}, {164, 42}}, 0x20, 0},
            {{0, 35, 34, 57}, {700, 699, 722}, {763, 762, 785}, {{14, 75}, {0, 86}, {0, 70}}, 0x20, 0},
            {{0, 17, 42, 64}, {683, 707, 729}, {746, 770, 792}, {{123, 48}, {126, 51}, {137, 32}}, 0x20, 0},
            {{0, 26, 23, 50}, {691, 688, 715}, {754, 751, 778}, {{28, 34}, {26, 15}, {41, 0}}, 0x20, 0},
            {{0, 58, 49, 56}, {723, 714, 721}, {786, 777, 784}, {{0, 70}, {0, 86}, {14, 75}}, 0x20, 0},
            {{0, 12, 22, 33}, {678, 687, 698}, {741, 750, 761}, {{0, 79}, {8, 84}, {3, 95}}, 0x20, 0},
            {{0, 30, 60, 35}, {695, 725, 700}, {758, 788, 763}, {{18, 50}, {31, 46}, {14, 75}}, 0x20, 0},
            {{0, 29, 8, 26}, {694, 674, 691}, {757, 737, 754}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 32, 15, 14}, {697, 681, 680}, {760, 744, 743}, {{126, 51}, {113, 72}, {123, 48}}, 0x20, 0},
            {{0, 15, 1, 28}, {681, 668, 693}, {744, 731, 756}, {{0, 50}, {1, 40}, {10, 34}}, 0x20, 0},
            {{0, 37, 21, 43}, {702, 686, 708}, {765, 749, 771}, {{68, 48}, {88, 56}, {79, 40}}, 0x20, 0},
            {{0, 20, 42, 48}, {685, 707, 713}, {748, 770, 776}, {{1, 40}, {0, 20}, {10, 34}}, 0x20, 0},
            {{0, 56, 59, 40}, {721, 724, 705}, {784, 787, 768}, {{14, 75}, {31, 46}, {18, 50}}, 0x20, 0},
            {{0, 61, 64, 58}, {726, 729, 723}, {789, 792, 786}, {{184, 37}, {164, 42}, {180, 83}}, 0x20, 0},
            {{0, 42, 20, 41}, {707, 685, 706}, {770, 748, 769}, {{138, 59}, {134, 75}, {145, 87}}, 0x20, 0},
            {{0, 58, 41, 18}, {723, 706, 684}, {786, 769, 747}, {{0, 48}, {0, 50}, {0, 64}}, 0x20, 0},
            {{0, 34, 33, 53}, {699, 698, 718}, {762, 761, 781}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 41, 20, 48}, {706, 685, 713}, {769, 748, 776}, {{0, 50}, {1, 40}, {10, 34}}, 0x20, 0},
            {{0, 36, 17, 64}, {701, 683, 729}, {764, 746, 792}, {{109, 24}, {123, 48}, {137, 32}}, 0x20, 0},
            {{0, 28, 1, 32}, {693, 668, 697}, {756, 731, 760}, {{43, 51}, {32, 39}, {36, 22}}, 0x20, 0},
            {{0, 63, 14, 36}, {728, 680, 701}, {791, 743, 764}, {{137, 32}, {123, 48}, {109, 24}}, 0x20, 0},
            {{0, 17, 48, 42}, {683, 713, 707}, {746, 776, 770}, {{123, 48}, {113, 72}, {126, 51}}, 0x20, 0},
            {{0, 43, 0, 37}, {708, 667, 702}, {771, 730, 765}, {{0, 79}, {8, 84}, {3, 95}}, 0x20, 0},
            {{0, 55, 21, 54}, {720, 686, 719}, {783, 749, 782}, {{113, 56}, {88, 56}, {103, 84}}, 0x20, 0},
            {{0, 35, 57, 30}, {700, 722, 695}, {763, 785, 758}, {{14, 75}, {0, 70}, {18, 50}}, 0x20, 0},
            {{0, 21, 44, 54}, {686, 709, 719}, {749, 772, 782}, {{41, 0}, {26, 15}, {28, 34}}, 0x20, 0},
            {{0, 16, 44, 21}, {682, 709, 686}, {745, 772, 749}, {{27, 0}, {26, 15}, {41, 0}}, 0x20, 0},
            {{0, 16, 21, 51}, {682, 686, 716}, {745, 749, 779}, {{56, 82}, {88, 56}, {52, 66}}, 0x20, 0},
            {{0, 15, 32, 1}, {681, 697, 668}, {744, 760, 731}, {{118, 66}, {131, 46}, {125, 80}}, 0x20, 0},
            {{0, 6, 8, 29}, {673, 674, 694}, {736, 737, 757}, {{94, 127}, {64, 146}, {77, 111}}, 0x20, 0},
            {{0, 40, 59, 31}, {705, 724, 696}, {768, 787, 759}, {{18, 50}, {31, 46}, {0, 37}}, 0x20, 0},
            {{0, 37, 38, 51}, {702, 703, 716}, {765, 766, 779}, {{68, 48}, {52, 48}, {52, 66}}, 0x20, 0},
            {{0, 33, 50, 12}, {698, 715, 678}, {761, 778, 741}, {{79, 40}, {88, 56}, {68, 48}}, 0x20, 0},
            {{0, 40, 58, 56}, {705, 723, 721}, {768, 786, 784}, {{18, 50}, {0, 70}, {14, 75}}, 0x20, 0},
            {{0, 40, 61, 58}, {705, 726, 723}, {768, 789, 786}, {{204, 70}, {184, 37}, {180, 83}}, 0x20, 0},
            {{0, 28, 32, 63}, {693, 697, 728}, {756, 760, 791}, {{43, 51}, {36, 22}, {62, 5}}, 0x20, 0},
            {{0, 47, 45, 43}, {712, 710, 708}, {775, 773, 771}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 46, 47, 43}, {711, 712, 708}, {774, 775, 771}, {{9, 55}, {7, 69}, {0, 79}}, 0x20, 0},
            {{0, 41, 48, 46}, {706, 713, 711}, {769, 776, 774}, {{0, 50}, {10, 34}, {9, 55}}, 0x20, 0},
            {{0, 46, 43, 18}, {711, 708, 684}, {774, 771, 747}, {{9, 55}, {0, 79}, {0, 64}}, 0x20, 0},
            {{0, 35, 60, 27}, {700, 725, 692}, {763, 788, 755}, {{14, 75}, {31, 46}, {42, 81}}, 0x20, 0},
            {{0, 51, 21, 37}, {716, 686, 702}, {779, 749, 765}, {{52, 66}, {88, 56}, {68, 48}}, 0x20, 0},
            {{0, 26, 50, 29}, {691, 715, 694}, {754, 778, 757}, {{103, 84}, {88, 56}, {113, 56}}, 0x20, 0},
            {{0, 55, 4, 13}, {720, 671, 679}, {783, 734, 742}, {{0, 64}, {0, 70}, {0, 48}}, 0x20, 0},
            {{0, 36, 52, 17}, {701, 717, 683}, {764, 780, 746}, {{109, 24}, {106, 66}, {123, 48}}, 0x20, 0},
            {{0, 50, 33, 34}, {715, 698, 699}, {778, 761, 762}, {{88, 56}, {79, 40}, {111, 34}}, 0x20, 0},
            {{0, 29, 50, 34}, {694, 715, 699}, {757, 778, 762}, {{113, 56}, {88, 56}, {111, 34}}, 0x20, 0},
            {{0, 38, 12, 51}, {703, 678, 716}, {766, 741, 779}, {{52, 48}, {68, 48}, {52, 66}}, 0x20, 0},
            {{0, 16, 51, 11}, {682, 716, 677}, {745, 779, 740}, {{48, 82}, {52, 66}, {56, 82}}, 0x20, 0},
        },
        .prims09 = {
            {{44, 23, 26, 54}, {719, 691, 688, 709}, {782, 754, 751, 772}, {{8, 34}, {28, 34}, {26, 15}, {10, 15}}, 0x20, 0, {0, 0}},
            {{44, 16, 11, 23}, {688, 677, 682, 709}, {751, 740, 745, 772}, {{26, 15}, {27, 0}, {8, 0}, {10, 15}}, 0x20, 0, {0, 0}},
            {{48, 15, 25, 46}, {711, 690, 681, 713}, {774, 753, 744, 776}, {{7, 69}, {24, 69}, {22, 55}, {9, 55}}, 0x20, 0, {0, 0}},
            {{39, 22, 12, 38}, {703, 678, 687, 704}, {766, 741, 750, 767}, {{0, 111}, {0, 62}, {0, 87}, {0, 127}}, 0x20, 0, {0, 0}},
            {{62, 63, 2, 9}, {675, 669, 728, 727}, {738, 732, 791, 790}, {{145, 19}, {128, 20}, {137, 32}, {147, 27}}, 0x20, 0, {0, 0}},
            {{61, 31, 10, 64}, {729, 676, 696, 726}, {792, 739, 759, 789}, {{137, 32}, {128, 20}, {145, 19}, {147, 27}}, 0x20, 0, {0, 0}},
            {{39, 38, 37, 0}, {667, 702, 703, 704}, {730, 765, 766, 767}, {{0, 62}, {0, 87}, {0, 127}, {0, 111}}, 0x20, 0, {0, 0}},
            {{45, 47, 3, 24}, {689, 670, 712, 710}, {752, 733, 775, 773}, {{24, 69}, {22, 55}, {9, 55}, {7, 69}}, 0x20, 0, {0, 0}},
            {{46, 25, 3, 47}, {712, 670, 690, 711}, {775, 733, 753, 774}, {{7, 69}, {24, 69}, {22, 55}, {9, 55}}, 0x20, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 14: type 1, parent 10, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 816, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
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
        .group0 = { {{211, 15, 0, 0}, 26}, {
            {3525, 987, -4144, 0}, {5525, -212, -88, 0}, {3124, -148, -4560, 0},
            {-3423, -208, -4338, 0}, {4205, 451, 3562, 0}, {5412, -1021, -495, 0},
            {-352, 641, 5481, 0}, {-2788, -1186, -4626, 0}, {3114, -1286, -4385, 0},
            {-5478, -724, -211, 0}, {4007, 150, 3808, 0}, {5493, -252, 584, 0},
            {3943, -392, -3857, 0}, {3378, -796, 4305, 0}, {-1137, -883, 5339, 0},
            {2606, 3547, -3347, 0}, {3430, 3354, 2749, 0}, {421, 1266, -5366, 0},
            {1117, 2042, 5016, 0}, {3347, -1068, 4270, 0}, {481, -903, 5434, 0},
            {-4330, 247, 3430, 0}, {-5520, -296, -113, 0}, {-813, 49, -5469, 0},
            {-4845, 2037, 1717, 0}, {454, -222, -5506, 0},
        } },
        .group1 = { {{211, 15, 0, 0}, 8}, {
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
            {{0, 33, 20, 22}, {416, 834, 836}, {0, 0}},
            {{0, 11, 22, 20}, {826, 836, 834}, {0, 0}},
            {{0, 4, 6, 15}, {820, 822, 830}, {0, 0}},
            {{0, 15, 26, 21}, {830, 840, 835}, {0, 0}},
            {{0, 3, 25, 26}, {819, 839, 840}, {0, 0}},
            {{0, 0, 17, 19}, {816, 831, 833}, {0, 0}},
            {{0, 19, 32, 35}, {833, 443, 439}, {0, 0}},
            {{0, 17, 32, 19}, {831, 443, 833}, {0, 0}},
            {{0, 26, 25, 31}, {840, 839, 440}, {0, 0}},
            {{0, 20, 18, 11}, {834, 832, 826}, {0, 0}},
            {{0, 22, 11, 14}, {836, 826, 829}, {0, 0}},
            {{0, 29, 18, 20}, {446, 832, 834}, {0, 0}},
            {{0, 19, 25, 27}, {833, 839, 841}, {0, 0}},
            {{0, 12, 14, 11}, {827, 829, 826}, {0, 0}},
            {{0, 13, 0, 27}, {828, 816, 841}, {0, 0}},
            {{0, 2, 13, 25}, {818, 828, 839}, {0, 0}},
            {{0, 15, 6, 23}, {830, 822, 837}, {0, 0}},
            {{0, 26, 24, 3}, {840, 838, 819}, {0, 0}},
            {{0, 4, 1, 5}, {820, 817, 821}, {0, 0}},
            {{0, 26, 23, 24}, {840, 837, 838}, {0, 0}},
            {{0, 9, 24, 23}, {825, 838, 837}, {0, 0}},
            {{0, 25, 3, 2}, {839, 819, 818}, {0, 0}},
            {{0, 15, 14, 4}, {830, 829, 820}, {0, 0}},
            {{0, 21, 30, 36}, {835, 442, 415}, {0, 0}},
            {{0, 21, 26, 34}, {835, 840, 445}, {0, 0}},
            {{0, 35, 31, 25}, {439, 440, 839}, {0, 0}},
            {{0, 35, 25, 19}, {439, 839, 833}, {0, 0}},
            {{0, 33, 29, 20}, {416, 446, 834}, {0, 0}},
            {{0, 21, 22, 15}, {835, 836, 830}, {0, 0}},
            {{0, 21, 36, 33}, {835, 415, 416}, {0, 0}},
            {{0, 31, 34, 26}, {440, 445, 840}, {0, 0}},
            {{0, 34, 30, 21}, {445, 442, 835}, {0, 0}},
            {{0, 27, 25, 13}, {841, 839, 828}, {0, 0}},
            {{0, 27, 0, 19}, {841, 816, 833}, {0, 0}},
            {{0, 14, 15, 22}, {829, 830, 836}, {0, 0}},
            {{0, 23, 26, 15}, {837, 840, 830}, {0, 0}},
            {{0, 22, 21, 33}, {836, 835, 416}, {0, 0}},
        },
        .prims07 = {
            {{7, 8, 2, 3}, {819, 818, 824, 823}},
            {{12, 13, 2, 1}, {817, 818, 828, 827}},
            {{12, 1, 4, 14}, {829, 820, 817, 827}},
            {{8, 5, 1, 2}, {818, 817, 821, 824}},
            {{7, 3, 24, 9}, {825, 838, 819, 823}},
        },
        .prims08 = {
            {{0, 18, 16, 10}, {849, 847, 843}, {861, 859, 855}, {{242, 27}, {230, 30}, {227, 48}}, 0x20, 6},
            {{0, 13, 12, 10}, {846, 845, 843}, {858, 857, 855}, {{215, 68}, {228, 79}, {227, 48}}, 0x20, 6},
            {{0, 11, 10, 12}, {844, 843, 845}, {856, 855, 857}, {{246, 53}, {227, 48}, {228, 79}}, 0x20, 6},
            {{0, 10, 11, 18}, {843, 844, 849}, {855, 856, 861}, {{227, 48}, {246, 53}, {242, 27}}, 0x20, 6},
            {{0, 10, 0, 13}, {843, 842, 846}, {855, 850, 858}, {{227, 48}, {210, 43}, {215, 68}}, 0x20, 6},
        },
        .prims09 = {
            {{17, 0, 10, 16}, {847, 843, 842, 848}, {859, 855, 850, 860}, {{230, 30}, {227, 48}, {210, 43}, {213, 30}}, 0x20, 6, {0, 0}},
            {{17, 16, 28, 32}, {443, 437, 847, 848}, {434, 425, 859, 860}, {{210, 9}, {225, 4}, {230, 30}, {213, 30}}, 0x20, 6, {0, 0}},
            {{18, 29, 28, 16}, {847, 437, 446, 849}, {859, 425, 435, 861}, {{230, 30}, {225, 4}, {244, 9}, {242, 27}}, 0x20, 6, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4009, 1252, -1382}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 863, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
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
        .group1 = { {{211, 15, 0, 0}, 10}, {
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
        .group3 = { {{211, 15, 0, 0}, 11}, {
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
        .group5 = { {{211, 15, 0, 0}, 2}, {
            {3320, 538, -4390, 0}, {-2867, 556, -4695, 0},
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
            {{3, 4, 18, 17}, {871, 872, 866, 865}, {{12, 153}, {9, 153}, {9, 157}, {12, 157}}, 0x00, 2, {0, 0}},
            {{6, 3, 17, 20}, {874, 871, 865, 868}, {{12, 153}, {9, 153}, {9, 157}, {12, 157}}, 0x00, 2, {0, 0}},
            {{6, 20, 15, 1}, {863, 869, 874, 868}, {{12, 157}, {12, 153}, {9, 153}, {9, 157}}, 0x00, 2, {0, 0}},
            {{2, 1, 15, 16}, {870, 869, 863, 864}, {{12, 153}, {9, 153}, {9, 157}, {12, 157}}, 0x00, 2, {0, 0}},
            {{2, 16, 19, 5}, {867, 873, 870, 864}, {{12, 157}, {12, 153}, {9, 153}, {9, 157}}, 0x00, 2, {0, 0}},
            {{5, 19, 18, 4}, {866, 872, 873, 867}, {{12, 157}, {12, 153}, {9, 153}, {9, 157}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 29, 7, 26}, {825, 918, 823}, {0, 0}},
            {{0, 27, 0, 24}, {824, 917, 821}, {0, 0}},
        },
        .prims07 = {
            {{27, 26, 7, 0}, {917, 918, 823, 824}},
        },
        .prims08 = {
            {{0, 24, 0, 10}, {821, 875, 878}, {852, 885, 888}, {{3, 105}, {15, 103}, {15, 121}}, 0x20, 2},
            {{0, 29, 12, 13}, {825, 879, 880}, {854, 889, 890}, {{46, 105}, {45, 123}, {30, 121}}, 0x20, 2},
            {{0, 13, 19, 16}, {880, 884, 882}, {890, 894, 892}, {{30, 121}, {30, 152}, {16, 152}}, 0x20, 2},
            {{0, 9, 10, 16}, {877, 878, 882}, {887, 888, 892}, {{2, 123}, {15, 121}, {16, 152}}, 0x20, 2},
            {{0, 24, 9, 14}, {821, 896, 899}, {852, 907, 910}, {{46, 105}, {45, 123}, {31, 126}}, 0x20, 2},
            {{0, 14, 20, 17}, {899, 903, 901}, {910, 914, 912}, {{31, 126}, {30, 152}, {16, 152}}, 0x20, 2},
            {{0, 21, 8, 14}, {904, 895, 899}, {915, 906, 910}, {{21, 116}, {31, 110}, {31, 126}}, 0x20, 2},
            {{0, 14, 11, 21}, {899, 897, 904}, {910, 908, 915}, {{31, 126}, {14, 126}, {21, 116}}, 0x20, 2},
            {{0, 23, 8, 21}, {820, 895, 904}, {851, 906, 915}, {{30, 92}, {31, 110}, {21, 116}}, 0x20, 2},
            {{0, 21, 25, 23}, {904, 822, 820}, {915, 853, 851}, {{21, 116}, {22, 92}, {30, 92}}, 0x20, 2},
            {{0, 17, 11, 14}, {901, 897, 899}, {912, 908, 910}, {{16, 152}, {14, 126}, {31, 126}}, 0x20, 2},
            {{0, 16, 15, 9}, {882, 881, 877}, {892, 891, 887}, {{16, 152}, {3, 152}, {2, 123}}, 0x20, 2},
            {{0, 16, 10, 13}, {882, 878, 880}, {892, 888, 890}, {{16, 152}, {15, 121}, {30, 121}}, 0x20, 2},
            {{0, 13, 7, 29}, {880, 876, 825}, {890, 886, 854}, {{30, 121}, {28, 103}, {46, 105}}, 0x20, 2},
            {{0, 11, 12, 29}, {897, 898, 825}, {908, 909, 854}, {{14, 126}, {3, 123}, {3, 105}}, 0x20, 2},
            {{0, 11, 29, 22}, {897, 825, 905}, {908, 854, 916}, {{14, 126}, {3, 105}, {13, 110}}, 0x20, 2},
            {{0, 14, 8, 24}, {899, 895, 821}, {910, 906, 852}, {{31, 126}, {31, 110}, {46, 105}}, 0x20, 2},
            {{0, 10, 9, 24}, {878, 877, 821}, {888, 887, 852}, {{15, 121}, {2, 123}, {3, 105}}, 0x20, 2},
            {{0, 28, 25, 21}, {837, 822, 904}, {862, 853, 915}, {{15, 89}, {22, 92}, {21, 116}}, 0x20, 2},
            {{0, 22, 29, 28}, {905, 825, 837}, {916, 854, 862}, {{13, 110}, {3, 105}, {15, 89}}, 0x20, 2},
            {{0, 24, 8, 23}, {821, 895, 820}, {852, 906, 851}, {{46, 105}, {31, 110}, {30, 92}}, 0x20, 2},
            {{0, 28, 21, 22}, {837, 904, 905}, {862, 915, 916}, {{15, 89}, {21, 116}, {13, 110}}, 0x20, 2},
            {{0, 22, 21, 11}, {905, 904, 897}, {916, 915, 908}, {{13, 110}, {21, 116}, {14, 126}}, 0x20, 2},
        },
        .prims09 = {
            {{18, 19, 13, 12}, {879, 880, 884, 883}, {889, 890, 894, 893}, {{45, 123}, {30, 121}, {30, 152}, {42, 152}}, 0x20, 2, {0, 0}},
            {{11, 17, 18, 12}, {898, 902, 901, 897}, {909, 913, 912, 908}, {{3, 123}, {0, 152}, {16, 152}, {14, 126}}, 0x20, 2, {0, 0}},
            {{14, 9, 15, 20}, {903, 900, 896, 899}, {914, 911, 907, 910}, {{30, 152}, {46, 152}, {45, 123}, {31, 126}}, 0x20, 2, {0, 0}},
            {{7, 13, 10, 0}, {875, 878, 880, 876}, {885, 888, 890, 886}, {{15, 103}, {15, 121}, {30, 121}, {28, 103}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {531, -6906, -386}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child -1, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 919, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 6, 35, 21}, {920, 949, 935}, {0, 0}, {{137, 149}, {139, 149}, {141, 139}}, 0x00, 1},
            {{0, 37, 27, 24}, {951, 941, 938}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 34, 25, 32}, {948, 939, 946}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 27, 44, 26}, {941, 958, 940}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 37, 10, 21}, {951, 924, 935}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 26, 24, 27}, {940, 938, 941}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 23, 7, 5}, {937, 921, 919}, {0, 0}, {{105, 122}, {106, 148}, {118, 153}}, 0x00, 1},
            {{0, 23, 22, 32}, {937, 936, 946}, {0, 0}, {{104, 127}, {96, 124}, {100, 138}}, 0x00, 1},
            {{0, 22, 34, 32}, {936, 948, 946}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 7, 23}, {946, 921, 937}, {0, 0}, {{98, 138}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 28, 37, 24}, {942, 951, 938}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 37, 13, 10}, {951, 927, 924}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 44, 7}, {946, 958, 921}, {0, 0}, {{98, 138}, {101, 149}, {106, 148}}, 0x00, 1},
            {{0, 21, 35, 27}, {935, 949, 941}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 34, 22, 28}, {948, 936, 942}, {0, 0}, {{104, 127}, {107, 126}, {106, 126}}, 0x00, 1},
            {{0, 27, 37, 21}, {941, 951, 935}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 37, 22, 15}, {951, 936, 929}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 5, 8, 23}, {919, 922, 937}, {0, 0}, {{118, 153}, {119, 122}, {105, 122}}, 0x00, 1},
            {{0, 22, 37, 28}, {936, 951, 942}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 24, 26, 28}, {938, 940, 942}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 2, 3, 47}, {961, 962, 867}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 3, 1, 46}, {962, 960, 864}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 1, 0, 45}, {960, 959, 863}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 0, 4, 48}, {959, 963, 868}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 44, 2, 50}, {964, 961, 866}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 4, 44, 49}, {963, 964, 865}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 49, 48, 4}, {865, 868, 963}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 48, 45, 0}, {868, 863, 959}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 45, 46, 1}, {863, 864, 960}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 46, 47, 3}, {864, 867, 962}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 47, 50, 2}, {867, 866, 961}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 50, 49, 44}, {866, 865, 964}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
        },
        .prims05 = {
            {{31, 33, 34, 28}, {942, 948, 947, 945}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{33, 29, 25, 34}, {948, 939, 943, 947}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{29, 30, 26, 25}, {939, 940, 944, 943}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{30, 29, 33, 31}, {945, 947, 943, 944}, {{103, 116}, {101, 115}, {96, 112}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 9, 6, 21}, {935, 920, 923, 924}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{6, 9, 8, 5}, {919, 922, 923, 920}, {{118, 153}, {119, 122}, {135, 123}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 12, 9, 10}, {924, 923, 926, 927}, {{143, 128}, {141, 126}, {141, 113}, {143, 116}}, 0x00, 1, {0, 0}},
            {{9, 12, 11, 8}, {922, 925, 926, 923}, {{119, 122}, {119, 112}, {135, 114}, {135, 123}}, 0x00, 1, {0, 0}},
            {{8, 11, 14, 23}, {937, 928, 925, 922}, {{105, 122}, {104, 112}, {119, 112}, {119, 122}}, 0x00, 1, {0, 0}},
            {{40, 18, 36, 43}, {957, 950, 932, 954}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 38, 16, 17}, {931, 930, 952, 953}, {{135, 108}, {119, 103}, {119, 93}, {135, 101}}, 0x00, 1, {0, 0}},
            {{39, 17, 18, 40}, {954, 932, 931, 953}, {{140, 96}, {142, 104}, {140, 101}, {138, 94}}, 0x00, 1, {0, 0}},
            {{41, 42, 20, 19}, {933, 934, 956, 955}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{41, 19, 16, 38}, {952, 930, 933, 955}, {{119, 93}, {119, 103}, {104, 104}, {104, 99}}, 0x00, 1, {0, 0}},
            {{25, 26, 44, 32}, {946, 958, 940, 939}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{42, 43, 36, 20}, {934, 950, 957, 956}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{31, 28, 26, 30}, {944, 940, 942, 945}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{15, 22, 23, 14}, {928, 937, 936, 929}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{41, 38, 43, 42}, {956, 957, 952, 955}, {{101, 115}, {104, 127}, {96, 124}, {96, 112}}, 0x00, 1, {0, 0}},
            {{20, 36, 37, 15}, {929, 951, 950, 934}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{18, 13, 37, 36}, {950, 951, 927, 932}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 40, 43, 38}, {952, 957, 954, 953}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{19, 20, 15, 14}, {928, 929, 934, 933}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{19, 14, 11, 16}, {930, 925, 928, 933}, {{119, 103}, {119, 112}, {104, 112}, {104, 104}}, 0x00, 1, {0, 0}},
            {{17, 16, 11, 12}, {926, 925, 930, 931}, {{135, 114}, {119, 112}, {119, 103}, {135, 108}}, 0x00, 1, {0, 0}},
            {{12, 13, 18, 17}, {931, 932, 927, 926}, {{140, 101}, {142, 104}, {143, 116}, {141, 113}}, 0x00, 1, {0, 0}},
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
            .vertex_count = 28, .normal_base = 965, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 9,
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
        .group0 = { {{211, 15, 0, 0}, 26}, {
            {3525, 987, 4144, 0}, {5525, -212, 88, 0}, {3124, -148, 4560, 0},
            {-3423, -208, 4338, 0}, {4205, 451, -3562, 0}, {5412, -1021, 495, 0},
            {-352, 641, -5481, 0}, {-2788, -1186, 4626, 0}, {3114, -1286, 4385, 0},
            {-5478, -724, 211, 0}, {4007, 150, -3808, 0}, {5493, -252, -584, 0},
            {3943, -392, 3857, 0}, {3378, -796, -4305, 0}, {-1137, -883, -5339, 0},
            {2606, 3547, 3347, 0}, {3430, 3354, -2749, 0}, {421, 1266, 5366, 0},
            {1117, 2042, -5016, 0}, {3347, -1068, -4270, 0}, {481, -903, -5434, 0},
            {-4330, 247, -3430, 0}, {-5521, -296, 113, 0}, {-813, 49, 5469, 0},
            {-4845, 2037, -1717, 0}, {454, -222, 5506, 0},
        } },
        .group1 = { {{211, 15, 0, 0}, 8}, {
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
            {{0, 22, 20, 33}, {985, 983, 378}, {0, 0}},
            {{0, 20, 22, 11}, {983, 985, 975}, {0, 0}},
            {{0, 15, 6, 4}, {979, 971, 969}, {0, 0}},
            {{0, 21, 26, 15}, {984, 989, 979}, {0, 0}},
            {{0, 26, 25, 3}, {989, 988, 968}, {0, 0}},
            {{0, 19, 17, 0}, {982, 980, 965}, {0, 0}},
            {{0, 35, 32, 19}, {401, 405, 982}, {0, 0}},
            {{0, 19, 32, 17}, {982, 405, 980}, {0, 0}},
            {{0, 31, 25, 26}, {402, 988, 989}, {0, 0}},
            {{0, 11, 18, 20}, {975, 981, 983}, {0, 0}},
            {{0, 14, 11, 22}, {978, 975, 985}, {0, 0}},
            {{0, 20, 18, 29}, {983, 981, 408}, {0, 0}},
            {{0, 27, 25, 19}, {990, 988, 982}, {0, 0}},
            {{0, 11, 14, 12}, {975, 978, 976}, {0, 0}},
            {{0, 27, 0, 13}, {990, 965, 977}, {0, 0}},
            {{0, 25, 13, 2}, {988, 977, 967}, {0, 0}},
            {{0, 23, 6, 15}, {986, 971, 979}, {0, 0}},
            {{0, 3, 24, 26}, {968, 987, 989}, {0, 0}},
            {{0, 5, 1, 4}, {970, 966, 969}, {0, 0}},
            {{0, 24, 23, 26}, {987, 986, 989}, {0, 0}},
            {{0, 23, 24, 9}, {986, 987, 974}, {0, 0}},
            {{0, 2, 3, 25}, {967, 968, 988}, {0, 0}},
            {{0, 4, 14, 15}, {969, 978, 979}, {0, 0}},
            {{0, 36, 30, 21}, {377, 404, 984}, {0, 0}},
            {{0, 34, 26, 21}, {407, 989, 984}, {0, 0}},
            {{0, 25, 31, 35}, {988, 402, 401}, {0, 0}},
            {{0, 19, 25, 35}, {982, 988, 401}, {0, 0}},
            {{0, 20, 29, 33}, {983, 408, 378}, {0, 0}},
            {{0, 15, 22, 21}, {979, 985, 984}, {0, 0}},
            {{0, 33, 36, 21}, {378, 377, 984}, {0, 0}},
            {{0, 26, 34, 31}, {989, 407, 402}, {0, 0}},
            {{0, 21, 30, 34}, {984, 404, 407}, {0, 0}},
            {{0, 13, 25, 27}, {977, 988, 990}, {0, 0}},
            {{0, 19, 0, 27}, {982, 965, 990}, {0, 0}},
            {{0, 22, 15, 14}, {985, 979, 978}, {0, 0}},
            {{0, 15, 26, 23}, {979, 989, 986}, {0, 0}},
            {{0, 33, 21, 22}, {378, 984, 985}, {0, 0}},
        },
        .prims07 = {
            {{7, 3, 2, 8}, {973, 967, 968, 972}},
            {{12, 1, 2, 13}, {977, 967, 966, 976}},
            {{12, 14, 4, 1}, {966, 969, 978, 976}},
            {{8, 2, 1, 5}, {970, 966, 967, 973}},
            {{7, 9, 24, 3}, {968, 987, 974, 972}},
        },
        .prims08 = {
            {{0, 10, 16, 18}, {992, 996, 998}, {1004, 1008, 1010}, {{227, 48}, {230, 30}, {242, 27}}, 0x20, 6},
            {{0, 10, 12, 13}, {992, 994, 995}, {1004, 1006, 1007}, {{227, 48}, {228, 79}, {215, 68}}, 0x20, 6},
            {{0, 12, 10, 11}, {994, 992, 993}, {1006, 1004, 1005}, {{228, 79}, {227, 48}, {246, 53}}, 0x20, 6},
            {{0, 18, 11, 10}, {998, 993, 992}, {1010, 1005, 1004}, {{242, 27}, {246, 53}, {227, 48}}, 0x20, 6},
            {{0, 13, 0, 10}, {995, 991, 992}, {1007, 999, 1004}, {{215, 68}, {210, 43}, {227, 48}}, 0x20, 6},
        },
        .prims09 = {
            {{17, 16, 10, 0}, {991, 992, 996, 997}, {999, 1004, 1008, 1009}, {{210, 43}, {227, 48}, {230, 30}, {213, 30}}, 0x20, 6, {0, 0}},
            {{17, 32, 28, 16}, {996, 399, 405, 997}, {1008, 387, 396, 1009}, {{230, 30}, {225, 4}, {210, 9}, {213, 30}}, 0x20, 6, {0, 0}},
            {{18, 16, 28, 29}, {408, 399, 996, 998}, {397, 387, 1008, 1010}, {{244, 9}, {225, 4}, {230, 30}, {242, 27}}, 0x20, 6, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4009, 1252, 1382}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 1012, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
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
        .group1 = { {{211, 15, 0, 0}, 10}, {
            {2951, 478, 3902, 0}, {-2549, 495, 4174, 0}, {4869, 416, 532, 0}, {3275, 697, 3598, 0},
            {-4894, 458, 9, 0}, {-2719, 736, 4028, 0}, {4820, -960, 14, 0}, {2825, -617, 3975, 0},
            {-4810, -1007, 90, 0}, {-2795, -1175, 3869, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {2459, 398, 3252, 0}, {-2124, 412, 3478, 0}, {4057, 347, 443, 0}, {2730, 581, 2998, 0},
            {-4078, 382, 8, 0}, {-2266, 613, 3357, 0}, {4017, -800, 12, 0}, {2354, -514, 3312, 0},
            {-4008, -839, 75, 0}, {-2329, -979, 3224, 0},
        } },
        .group3 = { {{211, 15, 0, 0}, 11}, {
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
        .group5 = { {{211, 15, 0, 0}, 2}, {
            {3320, 538, 4390, 0}, {-2867, 556, 4695, 0},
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
            {{3, 17, 18, 4}, {1015, 1021, 1020, 1014}, {{13, 158}, {13, 154}, {17, 153}, {17, 157}}, 0x00, 2, {0, 0}},
            {{6, 20, 17, 3}, {1014, 1020, 1023, 1017}, {{13, 158}, {13, 154}, {17, 153}, {17, 157}}, 0x00, 2, {0, 0}},
            {{6, 1, 15, 20}, {1023, 1018, 1012, 1017}, {{13, 154}, {17, 153}, {17, 157}, {13, 158}}, 0x00, 2, {0, 0}},
            {{2, 16, 15, 1}, {1012, 1018, 1019, 1013}, {{13, 158}, {13, 154}, {17, 153}, {17, 157}}, 0x00, 2, {0, 0}},
            {{2, 5, 19, 16}, {1019, 1022, 1016, 1013}, {{13, 154}, {17, 153}, {17, 157}, {13, 158}}, 0x00, 2, {0, 0}},
            {{5, 4, 18, 19}, {1022, 1021, 1015, 1016}, {{13, 154}, {17, 153}, {17, 157}, {13, 158}}, 0x00, 2, {0, 0}},
        },
        .prims06 = {
            {{0, 26, 7, 29}, {972, 1067, 974}, {0, 0}},
            {{0, 24, 0, 27}, {970, 1066, 973}, {0, 0}},
        },
        .prims07 = {
            {{27, 0, 7, 26}, {972, 1067, 1066, 973}},
        },
        .prims08 = {
            {{0, 10, 0, 24}, {1027, 1024, 970}, {1037, 1034, 1001}, {{15, 121}, {15, 103}, {3, 105}}, 0x20, 2},
            {{0, 13, 12, 29}, {1029, 1028, 974}, {1039, 1038, 1003}, {{30, 121}, {45, 123}, {46, 105}}, 0x20, 2},
            {{0, 16, 19, 13}, {1031, 1033, 1029}, {1041, 1043, 1039}, {{16, 152}, {30, 152}, {30, 121}}, 0x20, 2},
            {{0, 16, 10, 9}, {1031, 1027, 1026}, {1041, 1037, 1036}, {{16, 152}, {15, 121}, {2, 123}}, 0x20, 2},
            {{0, 14, 9, 24}, {1048, 1045, 970}, {1059, 1056, 1001}, {{31, 126}, {45, 123}, {46, 105}}, 0x20, 2},
            {{0, 17, 20, 14}, {1050, 1052, 1048}, {1061, 1063, 1059}, {{16, 152}, {30, 152}, {31, 126}}, 0x20, 2},
            {{0, 14, 8, 21}, {1048, 1044, 1053}, {1059, 1055, 1064}, {{31, 126}, {31, 110}, {21, 116}}, 0x20, 2},
            {{0, 21, 11, 14}, {1053, 1046, 1048}, {1064, 1057, 1059}, {{21, 116}, {14, 126}, {31, 126}}, 0x20, 2},
            {{0, 21, 8, 23}, {1053, 1044, 969}, {1064, 1055, 1000}, {{21, 116}, {31, 110}, {30, 92}}, 0x20, 2},
            {{0, 23, 25, 21}, {969, 971, 1053}, {1000, 1002, 1064}, {{30, 92}, {22, 92}, {21, 116}}, 0x20, 2},
            {{0, 14, 11, 17}, {1048, 1046, 1050}, {1059, 1057, 1061}, {{31, 126}, {14, 126}, {16, 152}}, 0x20, 2},
            {{0, 9, 15, 16}, {1026, 1030, 1031}, {1036, 1040, 1041}, {{2, 123}, {3, 152}, {16, 152}}, 0x20, 2},
            {{0, 13, 10, 16}, {1029, 1027, 1031}, {1039, 1037, 1041}, {{30, 121}, {15, 121}, {16, 152}}, 0x20, 2},
            {{0, 29, 7, 13}, {974, 1025, 1029}, {1003, 1035, 1039}, {{46, 105}, {28, 103}, {30, 121}}, 0x20, 2},
            {{0, 29, 12, 11}, {974, 1047, 1046}, {1003, 1058, 1057}, {{3, 105}, {3, 123}, {14, 126}}, 0x20, 2},
            {{0, 22, 29, 11}, {1054, 974, 1046}, {1065, 1003, 1057}, {{13, 110}, {3, 105}, {14, 126}}, 0x20, 2},
            {{0, 24, 8, 14}, {970, 1044, 1048}, {1001, 1055, 1059}, {{46, 105}, {31, 110}, {31, 126}}, 0x20, 2},
            {{0, 24, 9, 10}, {970, 1026, 1027}, {1001, 1036, 1037}, {{3, 105}, {2, 123}, {15, 121}}, 0x20, 2},
            {{0, 21, 25, 28}, {1053, 971, 986}, {1064, 1002, 1011}, {{21, 116}, {22, 92}, {15, 89}}, 0x20, 2},
            {{0, 28, 29, 22}, {986, 974, 1054}, {1011, 1003, 1065}, {{15, 89}, {3, 105}, {13, 110}}, 0x20, 2},
            {{0, 23, 8, 24}, {969, 1044, 970}, {1000, 1055, 1001}, {{30, 92}, {31, 110}, {46, 105}}, 0x20, 2},
            {{0, 22, 21, 28}, {1054, 1053, 986}, {1065, 1064, 1011}, {{13, 110}, {21, 116}, {15, 89}}, 0x20, 2},
            {{0, 11, 21, 22}, {1046, 1053, 1054}, {1057, 1064, 1065}, {{14, 126}, {21, 116}, {13, 110}}, 0x20, 2},
        },
        .prims09 = {
            {{18, 12, 13, 19}, {1033, 1029, 1028, 1032}, {1043, 1039, 1038, 1042}, {{30, 152}, {30, 121}, {45, 123}, {42, 152}}, 0x20, 2, {0, 0}},
            {{11, 12, 18, 17}, {1050, 1051, 1047, 1046}, {1061, 1062, 1058, 1057}, {{16, 152}, {0, 152}, {3, 123}, {14, 126}}, 0x20, 2, {0, 0}},
            {{14, 20, 15, 9}, {1045, 1049, 1052, 1048}, {1056, 1060, 1063, 1059}, {{45, 123}, {46, 152}, {30, 152}, {31, 126}}, 0x20, 2, {0, 0}},
            {{7, 0, 10, 13}, {1029, 1027, 1024, 1025}, {1039, 1037, 1034, 1035}, {{30, 121}, {15, 121}, {15, 103}, {28, 103}}, 0x20, 2, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {531, -6906, 386}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child -1, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 1068, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 21, 35, 6}, {1084, 1098, 1069}, {0, 0}, {{141, 139}, {139, 149}, {137, 149}}, 0x00, 1},
            {{0, 24, 27, 37}, {1087, 1090, 1100}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 32, 25, 34}, {1095, 1088, 1097}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 26, 44, 27}, {1089, 1107, 1090}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 21, 10, 37}, {1084, 1073, 1100}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 27, 24, 26}, {1090, 1087, 1089}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 5, 7, 23}, {1068, 1070, 1086}, {0, 0}, {{118, 153}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 32, 22, 23}, {1095, 1085, 1086}, {0, 0}, {{100, 138}, {96, 124}, {104, 127}}, 0x00, 1},
            {{0, 32, 34, 22}, {1095, 1097, 1085}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 23, 7, 32}, {1086, 1070, 1095}, {0, 0}, {{105, 122}, {106, 148}, {98, 138}}, 0x00, 1},
            {{0, 24, 37, 28}, {1087, 1100, 1091}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 10, 13, 37}, {1073, 1076, 1100}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 7, 44, 32}, {1070, 1107, 1095}, {0, 0}, {{106, 148}, {101, 149}, {98, 138}}, 0x00, 1},
            {{0, 27, 35, 21}, {1090, 1098, 1084}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 28, 22, 34}, {1091, 1085, 1097}, {0, 0}, {{106, 126}, {107, 126}, {104, 127}}, 0x00, 1},
            {{0, 21, 37, 27}, {1084, 1100, 1090}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 15, 22, 37}, {1078, 1085, 1100}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 23, 8, 5}, {1086, 1071, 1068}, {0, 0}, {{105, 122}, {119, 122}, {118, 153}}, 0x00, 1},
            {{0, 28, 37, 22}, {1091, 1100, 1085}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 28, 26, 24}, {1091, 1089, 1087}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 47, 3, 2}, {1016, 1111, 1110}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 46, 1, 3}, {1013, 1109, 1111}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 45, 0, 1}, {1012, 1108, 1109}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 48, 4, 0}, {1017, 1112, 1108}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 50, 2, 44}, {1015, 1110, 1113}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 49, 44, 4}, {1014, 1113, 1112}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 4, 48, 49}, {1112, 1017, 1014}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 0, 45, 48}, {1108, 1012, 1017}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 1, 46, 45}, {1109, 1013, 1012}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 3, 47, 46}, {1111, 1016, 1013}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 2, 50, 47}, {1110, 1015, 1016}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 44, 49, 50}, {1113, 1014, 1015}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
        },
        .prims05 = {
            {{31, 28, 34, 33}, {1096, 1097, 1091, 1094}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{33, 34, 25, 29}, {1092, 1088, 1097, 1096}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{29, 25, 26, 30}, {1093, 1089, 1088, 1092}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{30, 31, 33, 29}, {1092, 1096, 1094, 1093}, {{96, 112}, {101, 115}, {103, 116}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 21, 6, 9}, {1072, 1069, 1084, 1073}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{6, 5, 8, 9}, {1072, 1071, 1068, 1069}, {{135, 123}, {119, 122}, {118, 153}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 10, 9, 12}, {1075, 1072, 1073, 1076}, {{141, 113}, {141, 126}, {143, 128}, {143, 116}}, 0x00, 1, {0, 0}},
            {{9, 8, 11, 12}, {1075, 1074, 1071, 1072}, {{135, 114}, {119, 112}, {119, 122}, {135, 123}}, 0x00, 1, {0, 0}},
            {{8, 23, 14, 11}, {1074, 1077, 1086, 1071}, {{119, 112}, {104, 112}, {105, 122}, {119, 122}}, 0x00, 1, {0, 0}},
            {{40, 43, 36, 18}, {1081, 1099, 1106, 1103}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 17, 16, 38}, {1101, 1079, 1080, 1102}, {{119, 93}, {119, 103}, {135, 108}, {135, 101}}, 0x00, 1, {0, 0}},
            {{39, 40, 18, 17}, {1080, 1081, 1103, 1102}, {{140, 101}, {142, 104}, {140, 96}, {138, 94}}, 0x00, 1, {0, 0}},
            {{41, 19, 20, 42}, {1105, 1083, 1082, 1104}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{41, 38, 16, 19}, {1082, 1079, 1101, 1104}, {{104, 104}, {119, 103}, {119, 93}, {104, 99}}, 0x00, 1, {0, 0}},
            {{25, 32, 44, 26}, {1089, 1107, 1095, 1088}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{42, 20, 36, 43}, {1106, 1099, 1083, 1105}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{31, 30, 26, 28}, {1091, 1089, 1093, 1094}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{15, 14, 23, 22}, {1085, 1086, 1077, 1078}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{41, 42, 43, 38}, {1101, 1106, 1105, 1104}, {{96, 124}, {104, 127}, {101, 115}, {96, 112}}, 0x00, 1, {0, 0}},
            {{20, 15, 37, 36}, {1099, 1100, 1078, 1083}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{18, 36, 37, 13}, {1076, 1100, 1099, 1081}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{39, 38, 43, 40}, {1103, 1106, 1101, 1102}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{19, 14, 15, 20}, {1083, 1078, 1077, 1082}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{19, 16, 11, 14}, {1077, 1074, 1079, 1082}, {{104, 112}, {119, 112}, {119, 103}, {104, 104}}, 0x00, 1, {0, 0}},
            {{17, 12, 11, 16}, {1079, 1074, 1075, 1080}, {{119, 103}, {119, 112}, {135, 114}, {135, 108}}, 0x00, 1, {0, 0}},
            {{12, 17, 18, 13}, {1076, 1081, 1080, 1075}, {{143, 116}, {142, 104}, {140, 101}, {141, 113}}, 0x00, 1, {0, 0}},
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
            .vertex_count = 45, .normal_base = 1114, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 6, 33, 19}, {1115, 1142, 1128}, {0, 0}, {{137, 149}, {139, 149}, {141, 139}}, 0x00, 1},
            {{0, 26, 44, 32}, {1135, 1153, 1141}, {0, 0}, {{140, 128}, {137, 149}, {137, 149}}, 0x00, 1},
            {{0, 34, 25, 22}, {1143, 1134, 1131}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 23, 30}, {1141, 1132, 1139}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 25, 41, 24}, {1134, 1150, 1133}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 34, 10, 19}, {1143, 1119, 1128}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 14, 21, 8}, {1123, 1130, 1117}, {0, 0}, {{104, 112}, {105, 122}, {119, 122}}, 0x00, 1},
            {{0, 24, 22, 25}, {1133, 1131, 1134}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 21, 7, 5}, {1130, 1116, 1114}, {0, 0}, {{105, 122}, {106, 148}, {118, 153}}, 0x00, 1},
            {{0, 21, 20, 32}, {1130, 1129, 1141}, {0, 0}, {{96, 124}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 39, 40, 37}, {1148, 1149, 1146}, {0, 0}, {{140, 128}, {137, 126}, {137, 149}}, 0x00, 1},
            {{0, 24, 41, 30}, {1133, 1150, 1139}, {0, 0}, {{140, 128}, {137, 126}, {137, 149}}, 0x00, 1},
            {{0, 30, 7, 21}, {1139, 1116, 1130}, {0, 0}, {{98, 138}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 22, 26, 32}, {1131, 1135, 1141}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 10, 34, 20}, {1119, 1143, 1129}, {0, 0}, {{100, 133}, {103, 127}, {98, 125}}, 0x00, 1},
            {{0, 30, 41, 7}, {1139, 1150, 1116}, {0, 0}, {{98, 138}, {101, 149}, {106, 148}}, 0x00, 1},
            {{0, 19, 33, 25}, {1128, 1142, 1134}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 32, 20, 34}, {1141, 1129, 1143}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 25, 34, 19}, {1134, 1143, 1128}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 5, 8, 21}, {1114, 1117, 1130}, {0, 0}, {{118, 153}, {119, 122}, {105, 122}}, 0x00, 1},
            {{0, 22, 24, 26}, {1131, 1133, 1135}, {0, 0}, {{103, 127}, {98, 125}, {100, 133}}, 0x00, 1},
            {{0, 2, 3, 47}, {1156, 1157, 867}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 3, 1, 46}, {1157, 1155, 864}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 1, 0, 45}, {1155, 1154, 863}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 0, 4, 48}, {1154, 1158, 868}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 41, 2, 50}, {1159, 1156, 866}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 4, 41, 49}, {1158, 1159, 865}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 30, 23, 24}, {1139, 1132, 1133}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 37, 17, 43}, {1146, 1126, 1152}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 43, 39, 37}, {1152, 1148, 1146}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 8, 11, 14}, {1117, 1120, 1123}, {0, 0}, {{119, 121}, {119, 112}, {104, 112}}, 0x00, 1},
            {{0, 32, 34, 22}, {1141, 1143, 1131}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 23, 32, 44}, {1132, 1141, 1153}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 32, 30, 21}, {1141, 1139, 1130}, {0, 0}, {{103, 127}, {98, 125}, {100, 138}}, 0x00, 1},
            {{0, 49, 48, 4}, {865, 868, 1158}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 48, 45, 0}, {868, 863, 1154}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 45, 46, 1}, {863, 864, 1155}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 46, 47, 3}, {864, 867, 1157}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 47, 50, 2}, {867, 866, 1156}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 50, 49, 41}, {866, 865, 1159}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
        },
        .prims05 = {
            {{31, 44, 26, 29}, {1138, 1135, 1153, 1140}, {{137, 126}, {140, 128}, {137, 149}, {137, 149}}, 0x00, 1, {0, 0}},
            {{44, 31, 27, 23}, {1132, 1136, 1140, 1153}, {{137, 149}, {137, 126}, {140, 128}, {140, 128}}, 0x00, 1, {0, 0}},
            {{27, 28, 24, 23}, {1132, 1133, 1137, 1136}, {{137, 149}, {137, 126}, {140, 128}, {141, 135}}, 0x00, 1, {0, 0}},
            {{28, 27, 31, 29}, {1138, 1140, 1136, 1137}, {{103, 116}, {101, 115}, {96, 112}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 9, 6, 19}, {1128, 1115, 1118, 1119}, {{98, 150}, {98, 143}, {102, 143}, {103, 150}}, 0x00, 1, {0, 0}},
            {{6, 9, 8, 5}, {1114, 1117, 1118, 1115}, {{118, 153}, {119, 122}, {135, 123}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 12, 9, 10}, {1119, 1118, 1121, 1122}, {{98, 143}, {102, 143}, {103, 150}, {98, 150}}, 0x00, 1, {0, 0}},
            {{9, 12, 11, 8}, {1117, 1120, 1121, 1118}, {{119, 122}, {119, 112}, {135, 114}, {135, 123}}, 0x00, 1, {0, 0}},
            {{16, 36, 35, 15}, {1124, 1144, 1145, 1125}, {{119, 103}, {118, 92}, {135, 101}, {135, 108}}, 0x00, 1, {0, 0}},
            {{37, 36, 16, 17}, {1126, 1125, 1145, 1146}, {{142, 104}, {140, 101}, {138, 94}, {140, 96}}, 0x00, 1, {0, 0}},
            {{39, 43, 18, 38}, {1147, 1127, 1152, 1148}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{38, 18, 15, 35}, {1144, 1124, 1127, 1147}, {{118, 92}, {119, 103}, {104, 104}, {104, 97}}, 0x00, 1, {0, 0}},
            {{26, 24, 28, 29}, {1138, 1137, 1133, 1135}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{42, 20, 21, 14}, {1123, 1130, 1129, 1151}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{38, 35, 40, 39}, {1148, 1149, 1144, 1147}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{17, 13, 42, 43}, {1152, 1151, 1122, 1126}, {{140, 128}, {141, 135}, {137, 149}, {137, 126}}, 0x00, 1, {0, 0}},
            {{36, 37, 40, 35}, {1144, 1149, 1146, 1145}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{43, 42, 14, 18}, {1127, 1123, 1151, 1152}, {{141, 135}, {137, 149}, {137, 126}, {140, 128}}, 0x00, 1, {0, 0}},
            {{18, 14, 11, 15}, {1124, 1120, 1123, 1127}, {{119, 103}, {119, 112}, {104, 112}, {104, 104}}, 0x00, 1, {0, 0}},
            {{16, 15, 11, 12}, {1121, 1120, 1124, 1125}, {{135, 114}, {119, 112}, {119, 103}, {135, 108}}, 0x00, 1, {0, 0}},
            {{17, 16, 12, 13}, {1122, 1121, 1125, 1126}, {{98, 143}, {102, 143}, {103, 150}, {98, 150}}, 0x00, 1, {0, 0}},
            {{13, 10, 20, 42}, {1151, 1129, 1119, 1122}, {{103, 150}, {98, 150}, {98, 143}, {102, 143}}, 0x00, 1, {0, 0}},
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
            .vertex_count = 45, .normal_base = 1160, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 6, 29, 18}, {1161, 1184, 1173}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 28, 30, 21}, {1183, 1185, 1176}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 21, 23, 28}, {1176, 1178, 1183}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 24, 38, 37}, {1179, 1193, 1192}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 24, 21, 22}, {1179, 1176, 1177}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 30, 22, 21}, {1185, 1177, 1176}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 8, 35, 5}, {1163, 1190, 1160}, {0, 0}, {{134, 125}, {111, 125}, {119, 153}}, 0x00, 1},
            {{0, 14, 33, 36}, {1169, 1188, 1191}, {0, 0}, {{132, 105}, {112, 98}, {111, 105}}, 0x00, 1},
            {{0, 15, 32, 31}, {1170, 1187, 1186}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 30, 9, 18}, {1185, 1164, 1173}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 10, 36, 25}, {1165, 1191, 1180}, {0, 0}, {{136, 113}, {111, 105}, {111, 112}}, 0x00, 1},
            {{0, 2, 3, 47}, {1202, 1203, 867}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 22, 38, 24}, {1177, 1193, 1179}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 20, 7, 5}, {1175, 1162, 1160}, {0, 0}, {{104, 125}, {106, 153}, {119, 153}}, 0x00, 1},
            {{0, 20, 19, 37}, {1175, 1174, 1192}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 31, 14, 15}, {1186, 1169, 1170}, {0, 0}, {{135, 98}, {132, 105}, {139, 108}}, 0x00, 1},
            {{0, 38, 2, 50}, {1205, 1202, 866}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 1, 0, 45}, {1201, 1200, 863}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 19, 28, 37}, {1174, 1183, 1192}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 37, 7, 20}, {1192, 1162, 1175}, {0, 0}, {{98, 138}, {106, 153}, {104, 125}}, 0x00, 1},
            {{0, 9, 30, 12}, {1164, 1185, 1167}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 37, 38, 7}, {1192, 1193, 1162}, {0, 0}, {{98, 138}, {102, 150}, {108, 150}}, 0x00, 1},
            {{0, 18, 29, 22}, {1173, 1184, 1177}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 24, 23, 21}, {1179, 1178, 1176}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 28, 19, 30}, {1183, 1174, 1185}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 3, 1, 46}, {1203, 1201, 864}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 12, 30, 19}, {1167, 1185, 1174}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 22, 30, 18}, {1177, 1185, 1173}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 5, 35, 20}, {1160, 1190, 1175}, {0, 0}, {{119, 153}, {111, 125}, {104, 125}}, 0x00, 1},
            {{0, 0, 4, 48}, {1200, 1204, 868}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 4, 38, 49}, {1204, 1205, 865}, {0, 0}, {{124, 153}, {105, 153}, {108, 161}}, 0x00, 1},
            {{0, 36, 10, 14}, {1191, 1165, 1169}, {0, 0}, {{111, 105}, {136, 113}, {132, 105}}, 0x00, 1},
            {{0, 27, 26, 19}, {1182, 1181, 1174}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 26, 39, 25}, {1181, 1194, 1180}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 19, 20, 27}, {1174, 1175, 1182}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 5, 6, 8}, {1160, 1161, 1163}, {0, 0}, {{119, 153}, {134, 152}, {134, 125}}, 0x00, 1},
            {{0, 44, 37, 28}, {1199, 1192, 1183}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 28, 43, 44}, {1183, 1198, 1199}, {0, 0}, {{98, 140}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 49, 48, 4}, {865, 868, 1204}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 48, 45, 0}, {868, 863, 1200}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 45, 46, 1}, {863, 864, 1201}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 46, 47, 3}, {864, 867, 1203}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 47, 50, 2}, {867, 866, 1202}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
            {{0, 50, 49, 38}, {866, 865, 1205}, {0, 0}, {{108, 161}, {124, 161}, {124, 153}}, 0x00, 1},
        },
        .prims05 = {
            {{9, 8, 6, 18}, {1173, 1161, 1163, 1164}, {{135, 137}, {134, 152}, {134, 125}, {137, 126}}, 0x00, 1, {0, 0}},
            {{9, 11, 10, 8}, {1163, 1165, 1166, 1164}, {{134, 125}, {136, 113}, {138, 115}, {137, 126}}, 0x00, 1, {0, 0}},
            {{32, 15, 34, 17}, {1172, 1189, 1170, 1187}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{31, 16, 33, 14}, {1169, 1188, 1171, 1186}, {{132, 105}, {112, 98}, {114, 91}, {135, 98}}, 0x00, 1, {0, 0}},
            {{34, 33, 16, 17}, {1172, 1171, 1188, 1189}, {{107, 91}, {107, 94}, {110, 95}, {111, 91}}, 0x00, 1, {0, 0}},
            {{11, 15, 14, 10}, {1165, 1169, 1170, 1166}, {{136, 113}, {132, 105}, {139, 108}, {138, 115}}, 0x00, 1, {0, 0}},
            {{11, 9, 12, 13}, {1168, 1167, 1164, 1166}, {{107, 91}, {107, 94}, {110, 95}, {111, 91}}, 0x00, 1, {0, 0}},
            {{15, 11, 13, 34}, {1189, 1168, 1166, 1170}, {{107, 91}, {107, 94}, {110, 95}, {111, 91}}, 0x00, 1, {0, 0}},
            {{31, 32, 17, 16}, {1171, 1172, 1187, 1186}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{26, 27, 40, 39}, {1194, 1195, 1182, 1181}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{34, 13, 36, 33}, {1188, 1191, 1168, 1189}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{40, 27, 20, 35}, {1190, 1175, 1182, 1195}, {{111, 125}, {104, 125}, {104, 96}, {111, 96}}, 0x00, 1, {0, 0}},
            {{39, 40, 35, 25}, {1180, 1190, 1195, 1194}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{36, 13, 12, 25}, {1180, 1167, 1168, 1191}, {{110, 95}, {111, 91}, {107, 91}, {107, 94}}, 0x00, 1, {0, 0}},
            {{12, 19, 26, 25}, {1180, 1181, 1174, 1167}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{35, 8, 10, 25}, {1180, 1165, 1163, 1190}, {{111, 112}, {136, 113}, {134, 125}, {111, 125}}, 0x00, 1, {0, 0}},
            {{42, 41, 44, 43}, {1198, 1199, 1196, 1197}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 23, 24, 41}, {1196, 1179, 1178, 1197}, {{111, 91}, {107, 91}, {107, 94}, {110, 95}}, 0x00, 1, {0, 0}},
            {{41, 24, 37, 44}, {1199, 1192, 1179, 1196}, {{107, 94}, {110, 95}, {111, 91}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 43, 28, 23}, {1178, 1183, 1198, 1197}, {{110, 95}, {111, 91}, {107, 91}, {107, 94}}, 0x00, 1, {0, 0}},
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
            .vertex_count = 45, .normal_base = 1206, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 19, 33, 6}, {1220, 1234, 1207}, {0, 0}, {{141, 139}, {139, 149}, {137, 149}}, 0x00, 1},
            {{0, 32, 29, 26}, {1233, 1230, 1227}, {0, 0}, {{137, 149}, {137, 126}, {140, 128}}, 0x00, 1},
            {{0, 22, 25, 34}, {1223, 1226, 1235}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 30, 23, 32}, {1231, 1224, 1233}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 24, 41, 25}, {1225, 1242, 1226}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 19, 10, 34}, {1220, 1211, 1235}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 8, 21, 14}, {1209, 1222, 1215}, {0, 0}, {{119, 122}, {105, 122}, {104, 112}}, 0x00, 1},
            {{0, 25, 22, 24}, {1226, 1223, 1225}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 5, 7, 21}, {1206, 1208, 1222}, {0, 0}, {{118, 153}, {106, 148}, {105, 122}}, 0x00, 1},
            {{0, 32, 20, 21}, {1233, 1221, 1222}, {0, 0}, {{100, 133}, {98, 125}, {96, 124}}, 0x00, 1},
            {{0, 37, 40, 39}, {1238, 1241, 1240}, {0, 0}, {{137, 149}, {137, 126}, {140, 128}}, 0x00, 1},
            {{0, 30, 41, 24}, {1231, 1242, 1225}, {0, 0}, {{137, 149}, {137, 126}, {140, 128}}, 0x00, 1},
            {{0, 21, 7, 30}, {1222, 1208, 1231}, {0, 0}, {{105, 122}, {106, 148}, {98, 138}}, 0x00, 1},
            {{0, 32, 26, 22}, {1233, 1227, 1223}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 20, 34, 10}, {1221, 1235, 1211}, {0, 0}, {{98, 125}, {103, 127}, {100, 133}}, 0x00, 1},
            {{0, 7, 41, 30}, {1208, 1242, 1231}, {0, 0}, {{106, 148}, {101, 149}, {98, 138}}, 0x00, 1},
            {{0, 25, 33, 19}, {1226, 1234, 1220}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 34, 20, 32}, {1235, 1221, 1233}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 19, 34, 25}, {1220, 1235, 1226}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 21, 8, 5}, {1222, 1209, 1206}, {0, 0}, {{105, 122}, {119, 122}, {118, 153}}, 0x00, 1},
            {{0, 26, 24, 22}, {1227, 1225, 1223}, {0, 0}, {{100, 133}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 47, 3, 2}, {1016, 1249, 1248}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 46, 1, 3}, {1013, 1247, 1249}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 45, 0, 1}, {1012, 1246, 1247}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 48, 4, 0}, {1017, 1250, 1246}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 50, 2, 41}, {1015, 1248, 1251}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 49, 41, 4}, {1014, 1251, 1250}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 24, 23, 30}, {1225, 1224, 1231}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 43, 17, 37}, {1244, 1218, 1238}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 37, 39, 43}, {1238, 1240, 1244}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 14, 11, 8}, {1215, 1212, 1209}, {0, 0}, {{104, 112}, {119, 112}, {119, 121}}, 0x00, 1},
            {{0, 22, 34, 32}, {1223, 1235, 1233}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 44, 32, 23}, {1245, 1233, 1224}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 21, 30, 32}, {1222, 1231, 1233}, {0, 0}, {{100, 138}, {98, 125}, {103, 127}}, 0x00, 1},
            {{0, 4, 48, 49}, {1250, 1017, 1014}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 0, 45, 48}, {1246, 1012, 1017}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 1, 46, 45}, {1247, 1013, 1012}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 3, 47, 46}, {1249, 1016, 1013}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 2, 50, 47}, {1248, 1015, 1016}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 41, 49, 50}, {1251, 1014, 1015}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
        },
        .prims05 = {
            {{44, 31, 29, 32}, {1233, 1230, 1232, 1245}, {{137, 149}, {137, 126}, {137, 149}, {137, 149}}, 0x00, 1, {0, 0}},
            {{44, 23, 27, 31}, {1232, 1228, 1224, 1245}, {{140, 128}, {137, 126}, {137, 149}, {140, 128}}, 0x00, 1, {0, 0}},
            {{27, 23, 24, 28}, {1229, 1225, 1224, 1228}, {{140, 128}, {137, 126}, {137, 149}, {141, 135}}, 0x00, 1, {0, 0}},
            {{28, 29, 31, 27}, {1228, 1232, 1230, 1229}, {{96, 112}, {101, 115}, {103, 116}, {98, 111}}, 0x00, 1, {0, 0}},
            {{10, 19, 6, 9}, {1210, 1207, 1220, 1211}, {{102, 143}, {98, 143}, {98, 150}, {103, 150}}, 0x00, 1, {0, 0}},
            {{6, 5, 8, 9}, {1210, 1209, 1206, 1207}, {{135, 123}, {119, 122}, {118, 153}, {134, 152}}, 0x00, 1, {0, 0}},
            {{13, 10, 9, 12}, {1213, 1210, 1211, 1214}, {{103, 150}, {102, 143}, {98, 143}, {98, 150}}, 0x00, 1, {0, 0}},
            {{9, 8, 11, 12}, {1213, 1212, 1209, 1210}, {{135, 114}, {119, 112}, {119, 122}, {135, 123}}, 0x00, 1, {0, 0}},
            {{16, 15, 35, 36}, {1237, 1236, 1216, 1217}, {{135, 101}, {118, 92}, {119, 103}, {135, 108}}, 0x00, 1, {0, 0}},
            {{37, 17, 16, 36}, {1237, 1217, 1218, 1238}, {{138, 94}, {140, 101}, {142, 104}, {140, 96}}, 0x00, 1, {0, 0}},
            {{39, 38, 18, 43}, {1244, 1219, 1239, 1240}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{38, 35, 15, 18}, {1219, 1216, 1236, 1239}, {{104, 104}, {119, 103}, {118, 92}, {104, 97}}, 0x00, 1, {0, 0}},
            {{26, 29, 28, 24}, {1225, 1229, 1230, 1227}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{42, 14, 21, 20}, {1221, 1222, 1215, 1243}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{38, 39, 40, 35}, {1236, 1241, 1240, 1239}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{17, 43, 42, 13}, {1214, 1243, 1244, 1218}, {{137, 149}, {141, 135}, {140, 128}, {137, 126}}, 0x00, 1, {0, 0}},
            {{36, 35, 40, 37}, {1238, 1241, 1236, 1237}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{43, 18, 14, 42}, {1243, 1215, 1219, 1244}, {{137, 126}, {137, 149}, {141, 135}, {140, 128}}, 0x00, 1, {0, 0}},
            {{18, 15, 11, 14}, {1215, 1212, 1216, 1219}, {{104, 112}, {119, 112}, {119, 103}, {104, 104}}, 0x00, 1, {0, 0}},
            {{16, 12, 11, 15}, {1216, 1212, 1213, 1217}, {{119, 103}, {119, 112}, {135, 114}, {135, 108}}, 0x00, 1, {0, 0}},
            {{17, 13, 12, 16}, {1217, 1213, 1214, 1218}, {{103, 150}, {102, 143}, {98, 143}, {98, 150}}, 0x00, 1, {0, 0}},
            {{13, 42, 20, 10}, {1211, 1221, 1243, 1214}, {{98, 143}, {98, 150}, {103, 150}, {102, 143}}, 0x00, 1, {0, 0}},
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
            .vertex_count = 45, .normal_base = 1252, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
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
            {{0, 18, 29, 6}, {1265, 1276, 1253}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 21, 30, 28}, {1268, 1277, 1275}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 28, 23, 21}, {1275, 1270, 1268}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 37, 38, 24}, {1284, 1285, 1271}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 22, 21, 24}, {1269, 1268, 1271}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 21, 22, 30}, {1268, 1269, 1277}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 5, 35, 8}, {1252, 1282, 1255}, {0, 0}, {{119, 153}, {111, 125}, {134, 125}}, 0x00, 1},
            {{0, 36, 33, 14}, {1283, 1280, 1261}, {0, 0}, {{111, 105}, {112, 98}, {132, 105}}, 0x00, 1},
            {{0, 31, 32, 15}, {1278, 1279, 1262}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 18, 9, 30}, {1265, 1256, 1277}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 25, 36, 10}, {1272, 1283, 1257}, {0, 0}, {{111, 112}, {111, 105}, {136, 113}}, 0x00, 1},
            {{0, 47, 3, 2}, {1016, 1295, 1294}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 24, 38, 22}, {1271, 1285, 1269}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 5, 7, 20}, {1252, 1254, 1267}, {0, 0}, {{119, 153}, {106, 153}, {104, 125}}, 0x00, 1},
            {{0, 37, 19, 20}, {1284, 1266, 1267}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 15, 14, 31}, {1262, 1261, 1278}, {0, 0}, {{139, 108}, {132, 105}, {135, 98}}, 0x00, 1},
            {{0, 50, 2, 38}, {1015, 1294, 1297}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 45, 0, 1}, {1012, 1292, 1293}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 37, 28, 19}, {1284, 1275, 1266}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 20, 7, 37}, {1267, 1254, 1284}, {0, 0}, {{104, 125}, {106, 153}, {98, 138}}, 0x00, 1},
            {{0, 12, 30, 9}, {1259, 1277, 1256}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 7, 38, 37}, {1254, 1285, 1284}, {0, 0}, {{108, 150}, {102, 150}, {98, 138}}, 0x00, 1},
            {{0, 22, 29, 18}, {1269, 1276, 1265}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 21, 23, 24}, {1268, 1270, 1271}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 30, 19, 28}, {1277, 1266, 1275}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 46, 1, 3}, {1013, 1293, 1295}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 19, 30, 12}, {1266, 1277, 1259}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 18, 30, 22}, {1265, 1277, 1269}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 20, 35, 5}, {1267, 1282, 1252}, {0, 0}, {{104, 125}, {111, 125}, {119, 153}}, 0x00, 1},
            {{0, 48, 4, 0}, {1017, 1296, 1292}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 49, 38, 4}, {1014, 1297, 1296}, {0, 0}, {{108, 161}, {105, 153}, {124, 153}}, 0x00, 1},
            {{0, 14, 10, 36}, {1261, 1257, 1283}, {0, 0}, {{132, 105}, {136, 113}, {111, 105}}, 0x00, 1},
            {{0, 19, 26, 27}, {1266, 1273, 1274}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 25, 39, 26}, {1272, 1286, 1273}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 27, 20, 19}, {1274, 1267, 1266}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 8, 6, 5}, {1255, 1253, 1252}, {0, 0}, {{134, 125}, {134, 152}, {119, 153}}, 0x00, 1},
            {{0, 28, 37, 44}, {1275, 1284, 1291}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 44, 43, 28}, {1291, 1290, 1275}, {0, 0}, {{98, 138}, {102, 150}, {98, 140}}, 0x00, 1},
            {{0, 4, 48, 49}, {1296, 1017, 1014}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 0, 45, 48}, {1292, 1012, 1017}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 1, 46, 45}, {1293, 1013, 1012}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 3, 47, 46}, {1295, 1016, 1013}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 2, 50, 47}, {1294, 1015, 1016}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
            {{0, 38, 49, 50}, {1297, 1014, 1015}, {0, 0}, {{124, 153}, {124, 161}, {108, 161}}, 0x00, 1},
        },
        .prims05 = {
            {{9, 18, 6, 8}, {1255, 1253, 1265, 1256}, {{134, 125}, {134, 152}, {135, 137}, {137, 126}}, 0x00, 1, {0, 0}},
            {{9, 8, 10, 11}, {1258, 1257, 1255, 1256}, {{138, 115}, {136, 113}, {134, 125}, {137, 126}}, 0x00, 1, {0, 0}},
            {{32, 17, 34, 15}, {1262, 1281, 1264, 1279}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{31, 14, 33, 16}, {1263, 1280, 1261, 1278}, {{114, 91}, {112, 98}, {132, 105}, {135, 98}}, 0x00, 1, {0, 0}},
            {{34, 17, 16, 33}, {1280, 1263, 1264, 1281}, {{110, 95}, {107, 94}, {107, 91}, {111, 91}}, 0x00, 1, {0, 0}},
            {{11, 10, 14, 15}, {1262, 1261, 1257, 1258}, {{139, 108}, {132, 105}, {136, 113}, {138, 115}}, 0x00, 1, {0, 0}},
            {{11, 13, 12, 9}, {1256, 1259, 1260, 1258}, {{110, 95}, {107, 94}, {107, 91}, {111, 91}}, 0x00, 1, {0, 0}},
            {{15, 34, 13, 11}, {1258, 1260, 1281, 1262}, {{110, 95}, {107, 94}, {107, 91}, {111, 91}}, 0x00, 1, {0, 0}},
            {{31, 16, 17, 32}, {1279, 1264, 1263, 1278}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{26, 39, 40, 27}, {1274, 1287, 1286, 1273}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{34, 33, 36, 13}, {1260, 1283, 1280, 1281}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{40, 35, 20, 27}, {1274, 1267, 1282, 1287}, {{104, 96}, {104, 125}, {111, 125}, {111, 96}}, 0x00, 1, {0, 0}},
            {{39, 25, 35, 40}, {1287, 1282, 1272, 1286}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{36, 25, 12, 13}, {1260, 1259, 1272, 1283}, {{107, 91}, {111, 91}, {110, 95}, {107, 94}}, 0x00, 1, {0, 0}},
            {{12, 25, 26, 19}, {1266, 1273, 1272, 1259}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{35, 25, 10, 8}, {1255, 1257, 1272, 1282}, {{134, 125}, {136, 113}, {111, 112}, {111, 125}}, 0x00, 1, {0, 0}},
            {{42, 43, 44, 41}, {1288, 1291, 1290, 1289}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 41, 24, 23}, {1270, 1271, 1288, 1289}, {{107, 94}, {107, 91}, {111, 91}, {110, 95}}, 0x00, 1, {0, 0}},
            {{41, 44, 37, 24}, {1271, 1284, 1291, 1288}, {{111, 91}, {110, 95}, {107, 94}, {107, 91}}, 0x00, 1, {0, 0}},
            {{42, 23, 28, 43}, {1290, 1275, 1270, 1289}, {{107, 91}, {111, 91}, {110, 95}, {107, 94}}, 0x00, 1, {0, 0}},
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
