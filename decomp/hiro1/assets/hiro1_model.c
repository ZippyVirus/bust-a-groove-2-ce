/* BAG1 Hiro model (JPN, with the cigarette): BAG1 PLAYER2/P_HIROA2.DFS child 0 in the BAG2 layout (bag1conv). */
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
    Bag2SVec vertices[37];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[35]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    u32 copy_out[30];
    Bag2Prim06 prims06[34];
    Bag2Prim07 prims07[6];
    Bag2NodeTransform transform;
} Hiro1ModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[12];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    u32 copy_out[12];
    u32 copy_in[12];
    Bag2Prim06 prims06[13];
    Bag2Prim07 prims07[2];
    Bag2Prim08 prims08[7];
    Bag2NodeTransform transform;
} Hiro1ModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    u32 copy_out[6];
    u32 copy_in[9];
    Bag2Prim06 prims06[45];
    Bag2NodeTransform transform;
} Hiro1ModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group1;
    u32 copy_out[6];
    u32 copy_in[9];
    Bag2Prim06 prims06[45];
    Bag2NodeTransform transform;
} Hiro1ModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group1;
    u32 copy_out[8];
    u32 copy_in[6];
    Bag2Prim06 prims06[20];
    Bag2Prim07 prims07[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group1;
    u32 copy_in[8];
    Bag2Prim04 prims04[16];
    Bag2Prim05 prims05[13];
    Bag2Prim06 prims06[10];
    Bag2Prim07 prims07[3];
    Bag2NodeTransform transform;
} Hiro1ModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group1;
    u32 copy_out[8];
    u32 copy_in[6];
    Bag2Prim06 prims06[20];
    Bag2Prim07 prims07[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[26];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group1;
    u32 copy_in[8];
    Bag2Prim04 prims04[16];
    Bag2Prim05 prims05[13];
    Bag2Prim06 prims06[10];
    Bag2Prim07 prims07[3];
    Bag2NodeTransform transform;
} Hiro1ModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[8];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group5;
    u32 copy_out[8];
    u32 copy_in[4];
    Bag2Prim06 prims06[2];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} Hiro1ModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group6;
    u32 copy_out[12];
    u32 copy_in[11];
    Bag2Prim06 prims06[23];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[12];
    Bag2NodeTransform transform;
} Hiro1ModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[19];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group6;
    u32 copy_out[12];
    u32 copy_in[11];
    Bag2Prim06 prims06[23];
    Bag2Prim07 prims07[1];
    Bag2Prim08 prims08[12];
    Bag2NodeTransform transform;
} Hiro1ModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[27];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group4;
    u32 copy_out[8];
    u32 copy_in[12];
    Bag2Prim04 prims04[36];
    Bag2Prim05 prims05[1];
    Bag2Prim06 prims06[14];
    Bag2Prim07 prims07[3];
    Bag2NodeTransform transform;
} Hiro1ModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[157];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[62]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[90]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[26]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[26]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group10;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group11;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group12;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group13;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group14;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group15;
    u32 copy_in[8];
    Bag2Prim06 prims06[196];
    Bag2Prim07 prims07[20];
    Bag2Prim08 prims08[78];
    Bag2Prim09 prims09[2];
    Bag2Prim10 prims10[2];
    Bag2NodeTransform transform;
} Hiro1ModelNode12;

/* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[47];
    Bag2Prim07 prims07[1];
    Bag2NodeTransform transform;
} Hiro1ModelNode13;

/* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group3;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[27];
    Bag2Prim07 prims07[9];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} Hiro1ModelNode14;

/* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[70];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[52]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    u32 copy_in[6];
    Bag2Prim01 prims01[18];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[22];
    Bag2Prim07 prims07[31];
    Bag2NodeTransform transform;
} Hiro1ModelNode15;

/* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[7];
    u32 copy_in[8];
    Bag2Prim06 prims06[47];
    Bag2Prim07 prims07[1];
    Bag2NodeTransform transform;
} Hiro1ModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[23];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group3;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim06 prims06[27];
    Bag2Prim07 prims07[9];
    Bag2Prim08 prims08[2];
    Bag2NodeTransform transform;
} Hiro1ModelNode17;

/* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[45];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[2];
    Bag2Prim05 prims05[10];
    Bag2Prim06 prims06[22];
    Bag2Prim07 prims07[25];
    Bag2NodeTransform transform;
} Hiro1ModelNode18;

/* node 19: type 1, parent -1, next sibling -1, first child 20, next root 25 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[70];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[52]; } group2;
    u32 copy_in[6];
    Bag2Prim01 prims01[18];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[28];
    Bag2Prim07 prims07[28];
    Bag2NodeTransform transform;
} Hiro1ModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[52];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group3;
    u32 copy_in[6];
    Bag2Prim01 prims01[6];
    Bag2Prim06 prims06[28];
    Bag2Prim07 prims07[22];
    Bag2Prim09 prims09[12];
    Bag2NodeTransform transform;
} Hiro1ModelNode20;

/* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[70];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[46]; } group3;
    u32 copy_in[6];
    Bag2Prim00 prims00[2];
    Bag2Prim01 prims01[17];
    Bag2Prim06 prims06[32];
    Bag2Prim07 prims07[26];
    Bag2Prim09 prims09[12];
    Bag2NodeTransform transform;
} Hiro1ModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[52];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[40]; } group3;
    u32 copy_in[6];
    Bag2Prim01 prims01[6];
    Bag2Prim06 prims06[32];
    Bag2Prim07 prims07[20];
    Bag2Prim09 prims09[12];
    Bag2NodeTransform transform;
} Hiro1ModelNode22;

/* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[107];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[35]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[45]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group3;
    u32 copy_in[6];
    Bag2Prim01 prims01[18];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[51];
    Bag2Prim07 prims07[42];
    Bag2Prim10 prims10[2];
    Bag2Prim11 prims11[14];
    Bag2NodeTransform transform;
} Hiro1ModelNode23;

/* node 24: type 1, parent 23, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[73];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[44]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[19]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group4;
    u32 copy_in[6];
    Bag2Prim01 prims01[19];
    Bag2Prim05 prims05[12];
    Bag2Prim06 prims06[60];
    Bag2Prim07 prims07[14];
    Bag2NodeTransform transform;
} Hiro1ModelNode24;

/* node 25: type 4, parent -1, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode25;

/* node 26: type 4, parent 25, next sibling 27, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Hiro1ModelNode26;

/* node 27: type 4, parent 25, next sibling 28, first child 30, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode27;

/* node 28: type 4, parent 25, next sibling -1, first child 29, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode28;

/* node 29: type 4, parent 28, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Hiro1ModelNode29;

/* node 30: type 4, parent 27, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[2];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Hiro1ModelNode30;

/* node 31: type 4, parent 26, next sibling -1, first child 32, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Hiro1ModelNode31;

/* node 32: type 4, parent 31, next sibling 33, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode32;

/* node 33: type 4, parent 31, next sibling 34, first child 35, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode33;

/* node 34: type 4, parent 31, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[28];
    Bag2FlatPrim tris[30];
    Bag2FlatPrim quads[11];
    Bag2NodeTransform transform;
} Hiro1ModelNode34;

/* node 35: type 4, parent 33, next sibling -1, first child 36, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode35;

/* node 36: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Hiro1ModelNode36;

/* node 37: type 4, parent 32, next sibling -1, first child 38, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Hiro1ModelNode37;

/* node 38: type 4, parent 37, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim tris[6];
    Bag2FlatPrim quads[3];
    Bag2NodeTransform transform;
} Hiro1ModelNode38;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[39];
    Hiro1ModelNode00 node00;
    Hiro1ModelNode01 node01;
    Hiro1ModelNode02 node02;
    Hiro1ModelNode03 node03;
    Hiro1ModelNode04 node04;
    Hiro1ModelNode05 node05;
    Hiro1ModelNode06 node06;
    Hiro1ModelNode07 node07;
    Hiro1ModelNode08 node08;
    Hiro1ModelNode09 node09;
    Hiro1ModelNode10 node10;
    Hiro1ModelNode11 node11;
    Hiro1ModelNode12 node12;
    Hiro1ModelNode13 node13;
    Hiro1ModelNode14 node14;
    Hiro1ModelNode15 node15;
    Hiro1ModelNode16 node16;
    Hiro1ModelNode17 node17;
    Hiro1ModelNode18 node18;
    Hiro1ModelNode19 node19;
    Hiro1ModelNode20 node20;
    Hiro1ModelNode21 node21;
    Hiro1ModelNode22 node22;
    Hiro1ModelNode23 node23;
    Hiro1ModelNode24 node24;
    Hiro1ModelNode25 node25;
    Hiro1ModelNode26 node26;
    Hiro1ModelNode27 node27;
    Hiro1ModelNode28 node28;
    Hiro1ModelNode29 node29;
    Hiro1ModelNode30 node30;
    Hiro1ModelNode31 node31;
    Hiro1ModelNode32 node32;
    Hiro1ModelNode33 node33;
    Hiro1ModelNode34 node34;
    Hiro1ModelNode35 node35;
    Hiro1ModelNode36 node36;
    Hiro1ModelNode37 node37;
    Hiro1ModelNode38 node38;
} Hiro1Model;
_Static_assert(sizeof(Hiro1Model) == 57636, "Hiro1Model: model block size");

const Hiro1Model hiro1_model = {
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
            .vertex_count = 37, .normal_base = 0, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 30, .copy_in_count = 0,
            .prim_count = {[6] = 34, [7] = 6},
            .bbox = {
                {-3946, -3136, -2872, 0}, {3946, 3245, 3688, 0}, {-3946, -3136, -2872, 0},
                {3946, -3136, -2872, 0}, {-3946, -3136, 3688, 0}, {-3946, 3245, -2872, 0},
            },
        },
        .vertices = {
            {-3278, 43, 2777, 0}, {-3947, 777, 1543, 0}, {-1239, -3103, -2555, 0},
            {-622, -1674, 1659, 0}, {-3159, 2938, 49, 0}, {-1060, 1664, 3417, 0},
            {-885, 2737, -1466, 0}, {-1089, -3116, 3689, 0}, {-1358, -113, -2872, 0},
            {-3910, 992, -1273, 0}, {-789, -364, 3073, 0}, {-688, -1351, 2526, 0},
            {-3238, 2393, 1960, 0}, {-2519, 2164, 2743, 0}, {-291, -3137, -951, 0},
            {3278, 43, 2777, 0}, {3947, 777, 1543, 0}, {1239, -3103, -2555, 0},
            {622, -1674, 1659, 0}, {3159, 2938, 49, 0}, {1060, 1664, 3417, 0},
            {885, 2737, -1466, 0}, {1089, -3116, 3689, 0}, {1358, -113, -2872, 0},
            {3910, 992, -1273, 0}, {789, -364, 3073, 0}, {688, -1351, 2526, 0},
            {3238, 2393, 1960, 0}, {2519, 2164, 2743, 0}, {291, -3137, -951, 0}, {0, 3245, -918, 0},
            {0, 1317, 3172, 0}, {0, 855, -2677, 0}, {0, -232, -2269, 0}, {-307, -1691, 531, 0},
            {307, -1691, 531, 0}, {442, 1796, -2071, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 35}, {
            {-2302, 706, 3314, 0}, {-3763, 1337, 913, 0}, {895, -386, -3978, 0}, {0, -4026, 756, 0},
            {-3426, 2055, -902, 0}, {-634, 366, 4030, 0}, {-806, 2236, -3336, 0},
            {3225, -405, 2493, 0}, {408, 42, -4075, 0}, {-2619, 1560, -2736, 0},
            {2862, -1513, 2509, 0}, {1716, -2614, 2645, 0}, {-3426, 1208, 1892, 0},
            {-2187, 836, 3361, 0}, {1950, -2428, -2660, 0}, {2302, 706, 3314, 0},
            {3762, 1337, 913, 0}, {-895, -386, -3978, 0}, {3426, 2055, -902, 0},
            {634, 366, 4030, 0}, {806, 2236, -3336, 0}, {-3225, -405, 2493, 0},
            {-408, 42, -4075, 0}, {2619, 1560, -2736, 0}, {-2862, -1513, 2509, 0},
            {-1716, -2614, 2645, 0}, {3426, 1208, 1892, 0}, {2187, 836, 3361, 0},
            {-1950, -2428, -2660, 0}, {0, 2427, -3299, 0}, {0, -1184, 3921, 0}, {0, 1116, -3941, 0},
            {0, -1642, -3752, 0}, {0, -3782, 1573, 0}, {99, 2182, -3465, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 5}, {
            {-634, 366, 4030, 0}, {-2187, 836, 3361, 0}, {634, 366, 4030, 0}, {2187, 836, 3361, 0},
            {0, -1184, 3921, 0},
        } },
        .group2 = { {{0, 0, 0, 0}, 8}, {
            {895, -386, -3978, 0}, {0, -4026, 756, 0}, {3225, -405, 2493, 0},
            {1950, -2428, -2660, 0}, {-895, -386, -3978, 0}, {0, -4026, 756, 0},
            {-3225, -405, 2493, 0}, {-1950, -2428, -2660, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 3), BAG2_COPY_OUT(11, 11), BAG2_COPY_OUT(7, 7), BAG2_COPY_OUT(0, 0),
            BAG2_COPY_OUT(1, 1), BAG2_COPY_OUT(9, 9), BAG2_COPY_OUT(2, 2), BAG2_COPY_OUT(14, 14),
            BAG2_COPY_OUT(18, 18), BAG2_COPY_OUT(29, 29), BAG2_COPY_OUT(17, 17),
            BAG2_COPY_OUT(24, 24), BAG2_COPY_OUT(16, 16), BAG2_COPY_OUT(15, 15),
            BAG2_COPY_OUT(22, 22), BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(31, 31),
            BAG2_COPY_OUT(5, 5), BAG2_COPY_OUT(13, 13), BAG2_COPY_OUT(12, 12), BAG2_COPY_OUT(4, 4),
            BAG2_COPY_OUT(6, 6), BAG2_COPY_OUT(30, 30), BAG2_COPY_OUT(21, 21),
            BAG2_COPY_OUT(19, 19), BAG2_COPY_OUT(27, 27), BAG2_COPY_OUT(28, 28),
            BAG2_COPY_OUT(20, 20), BAG2_COPY_OUT(34, 34), BAG2_COPY_OUT(35, 35),
        },
        .prims06 = {
            {{0, 24, 23, 17}, {23, 22, 17}, {0, 0}},
            {{0, 2, 8, 9}, {2, 8, 9}, {0, 0}},
            {{0, 7, 5, 31}, {7, 5, 30}, {0, 0}},
            {{0, 33, 23, 32}, {32, 22, 31}, {0, 0}},
            {{0, 8, 2, 14}, {8, 2, 14}, {0, 0}},
            {{0, 6, 4, 9}, {6, 4, 9}, {0, 0}},
            {{0, 12, 13, 0}, {12, 13, 0}, {0, 0}},
            {{0, 20, 28, 15}, {19, 27, 15}, {0, 0}},
            {{0, 15, 28, 27}, {15, 27, 26}, {0, 0}},
            {{0, 24, 19, 21}, {23, 18, 20}, {0, 0}},
            {{0, 23, 33, 29}, {22, 32, 28}, {0, 0}},
            {{0, 22, 25, 31}, {21, 24, 30}, {0, 0}},
            {{0, 27, 16, 15}, {26, 16, 15}, {0, 0}},
            {{0, 1, 9, 4}, {1, 9, 4}, {0, 0}},
            {{0, 14, 29, 33}, {14, 28, 32}, {0, 0}},
            {{0, 10, 31, 25}, {10, 30, 24}, {0, 0}},
            {{0, 25, 22, 26}, {24, 21, 25}, {0, 0}},
            {{0, 21, 23, 24}, {20, 22, 23}, {0, 0}},
            {{0, 0, 1, 12}, {0, 1, 12}, {0, 0}},
            {{0, 30, 6, 32}, {29, 6, 31}, {0, 0}},
            {{0, 9, 8, 6}, {9, 8, 6}, {0, 0}},
            {{0, 32, 8, 33}, {31, 8, 32}, {0, 0}},
            {{0, 11, 7, 10}, {11, 7, 10}, {0, 0}},
            {{0, 16, 27, 19}, {16, 26, 18}, {0, 0}},
            {{0, 4, 12, 1}, {4, 12, 1}, {0, 0}},
            {{0, 19, 24, 16}, {18, 23, 16}, {0, 0}},
            {{0, 0, 13, 5}, {0, 13, 5}, {0, 0}},
            {{0, 6, 8, 32}, {6, 8, 31}, {0, 0}},
            {{0, 29, 17, 23}, {28, 17, 22}, {0, 0}},
            {{0, 14, 33, 8}, {14, 32, 8}, {0, 0}},
            {{0, 7, 0, 5}, {7, 0, 5}, {0, 0}},
            {{0, 20, 15, 22}, {19, 15, 21}, {0, 0}},
            {{0, 31, 10, 7}, {30, 10, 7}, {0, 0}},
            {{0, 31, 20, 22}, {30, 19, 21}, {0, 0}},
        },
        .prims07 = {
            {{36, 21, 30, 32}, {31, 29, 20, 34}},
            {{36, 32, 23, 21}, {20, 22, 31, 34}},
            {{26, 11, 10, 25}, {24, 10, 11, 25}},
            {{3, 11, 26, 18}, {3, 25, 11, 3}},
            {{34, 3, 18, 35}, {33, 3, 3, 33}},
            {{29, 14, 34, 35}, {33, 33, 14, 28}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 27034, -289}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 48, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 12, .copy_in_count = 12,
            .prim_count = {[6] = 13, [7] = 2, [8] = 7},
            .bbox = {
                {-3238, -2522, -2349, 0}, {3238, 2189, 3268, 0}, {-3238, -2522, -2349, 0},
                {3238, -2522, -2349, 0}, {-3238, -2522, 3268, 0}, {-3238, 2189, -2349, 0},
            },
        },
        .vertices = {
            {-1154, 1338, -2350, 0}, {-59, 1460, -1804, 0}, {-1936, 2189, 2777, 0},
            {-2850, 1105, 1336, 0}, {-3140, 1053, -836, 0}, {-59, 1859, 3269, 0},
            {1154, 1338, -2350, 0}, {59, 1460, -1804, 0}, {1936, 2189, 2777, 0},
            {2850, 1105, 1336, 0}, {3140, 1053, -836, 0}, {59, 1859, 3269, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 4}, {
            {-1525, -163, 3798, 0}, {-571, -657, 4002, 0}, {1525, -163, 3798, 0},
            {571, -657, 4002, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 4}, {
            {-1525, -163, 3798, 0}, {-571, -657, 4002, 0}, {1525, -163, 3798, 0},
            {571, -657, 4002, 0},
        } },
        .group2 = { {{229, 229, 229, 0}, 10}, {
            {-210, -538, -4055, 0}, {1058, -422, -3934, 0}, {-1525, -163, 3798, 0},
            {-3614, 431, 1879, 0}, {-3675, -127, -1804, 0}, {210, -538, -4055, 0},
            {-1058, -422, -3934, 0}, {1525, -163, 3798, 0}, {3614, 431, 1879, 0},
            {3675, -127, -1804, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(5, 261), BAG2_COPY_OUT(2, 258), BAG2_COPY_OUT(3, 259),
            BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(1, 257),
            BAG2_COPY_OUT(7, 263), BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(10, 266),
            BAG2_COPY_OUT(9, 265), BAG2_COPY_OUT(8, 264), BAG2_COPY_OUT(11, 267),
        },
        .copy_in = {
            BAG2_COPY_IN(4, 12), BAG2_COPY_IN(5, 13), BAG2_COPY_IN(6, 14), BAG2_COPY_IN(12, 15),
            BAG2_COPY_IN(13, 16), BAG2_COPY_IN(19, 17), BAG2_COPY_IN(20, 18), BAG2_COPY_IN(21, 19),
            BAG2_COPY_IN(27, 20), BAG2_COPY_IN(28, 21), BAG2_COPY_IN(30, 22), BAG2_COPY_IN(31, 23),
        },
        .prims06 = {
            {{0, 20, 9, 10}, {26, 64, 65}, {0, 0}},
            {{0, 8, 9, 21}, {63, 64, 27}, {0, 0}},
            {{0, 19, 17, 10}, {20, 18, 65}, {0, 0}},
            {{0, 10, 6, 19}, {65, 61, 20}, {0, 0}},
            {{0, 9, 20, 21}, {64, 26, 27}, {0, 0}},
            {{0, 10, 17, 20}, {65, 18, 26}, {0, 0}},
            {{0, 15, 12, 4}, {12, 4, 60}, {0, 0}},
            {{0, 16, 15, 3}, {13, 12, 59}, {0, 0}},
            {{0, 14, 0, 4}, {6, 56, 60}, {0, 0}},
            {{0, 4, 12, 14}, {60, 4, 6}, {0, 0}},
            {{0, 1, 22, 7}, {57, 29, 62}, {0, 0}},
            {{0, 2, 16, 3}, {58, 13, 59}, {0, 0}},
            {{0, 4, 3, 15}, {60, 59, 12}, {0, 0}},
        },
        .prims07 = {
            {{22, 19, 6, 7}, {62, 61, 20, 29}},
            {{22, 1, 0, 14}, {6, 56, 57, 29}},
        },
        .prims08 = {
            {{0, 23, 11, 8}, {30, 51, 50}, {39, 55, 54}, {{43, 199}, {44, 102}, {11, 95}}, 0x20, 4},
            {{0, 8, 21, 18}, {50, 27, 19}, {54, 38, 37}, {{11, 95}, {2, 180}, {26, 191}}, 0x20, 4},
            {{0, 2, 13, 16}, {48, 5, 13}, {52, 35, 36}, {{11, 95}, {26, 191}, {2, 180}}, 0x20, 4},
            {{0, 2, 5, 23}, {48, 49, 30}, {52, 53, 39}, {{11, 95}, {44, 102}, {43, 199}}, 0x20, 4},
            {{0, 23, 5, 11}, {30, 49, 51}, {39, 53, 55}, {{43, 199}, {44, 102}, {46, 102}}, 0x20, 4},
            {{0, 23, 13, 2}, {30, 5, 48}, {39, 35, 52}, {{43, 199}, {26, 191}, {11, 95}}, 0x20, 4},
            {{0, 8, 18, 23}, {50, 19, 30}, {54, 37, 39}, {{11, 95}, {26, 191}, {43, 199}}, 0x20, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3840, 614}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 66, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 9,
            .prim_count = {[6] = 45},
            .bbox = {
                {-2082, -9870, -2555, 0}, {2710, 2220, 3688, 0}, {-2495, -9870, -2343, 0},
                {2192, -9870, -3038, 0}, {-1592, -9870, 3744, 0}, {-2495, 2220, -2343, 0},
            },
        },
        .vertices = {
            {11, -1874, -1658, 0}, {1559, -1895, 1320, 0}, {37, -1860, 2702, 0},
            {-481, -8668, 2152, 0}, {-959, -8643, -868, 0}, {886, -8645, -1142, 0},
            {777, -8668, 2170, 0}, {1962, -1887, 2921, 0}, {2710, -1840, 455, 0},
            {1625, -1880, -642, 0}, {2338, -1879, -1970, 0}, {-1560, -9716, 317, 0},
            {1706, -9871, 652, 0}, {-2082, -3746, 370, 0}, {-1897, -3638, 1695, 0},
            {-1590, -3772, -915, 0}, {863, -2849, 2340, 0}, {14, -3454, -1735, 0},
            {1737, -2436, 566, 0}, {1462, -2861, -782, 0}, {-534, -3162, 2573, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 21}, {
            {1107, 179, -3940, 0}, {3712, 463, 1668, 0}, {632, 329, 4034, 0},
            {-1316, -393, 3859, 0}, {-2082, -461, -3497, 0}, {2029, -314, -3544, 0},
            {2720, -83, 3061, 0}, {2917, 846, 2748, 0}, {3992, 894, 201, 0}, {3808, 249, -1489, 0},
            {2832, 980, -2792, 0}, {-4059, -517, -193, 0}, {4090, -97, -190, 0},
            {-4090, -193, -120, 0}, {-3420, -192, 2246, 0}, {-3101, -512, -2626, 0},
            {2175, -209, 3465, 0}, {-202, -178, -4087, 0}, {4027, -102, 739, 0},
            {3285, -100, -2445, 0}, {-1006, -151, 3968, 0},
        } },
        .group1 = { {{0, 0, 0, 0}, 7}, {
            {10, -4096, -16, 0}, {98, -4095, -5, 0}, {-554, -3992, -732, 0}, {27, -4096, -49, 0},
            {152, -4093, 1, 0}, {88, -4095, 6, 0}, {27, -4096, 20, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(11, 523), BAG2_COPY_OUT(4, 516),
            BAG2_COPY_OUT(5, 517), BAG2_COPY_OUT(12, 524), BAG2_COPY_OUT(6, 518),
        },
        .copy_in = {
            BAG2_COPY_IN(15, 21), BAG2_COPY_IN(16, 22), BAG2_COPY_IN(17, 23), BAG2_COPY_IN(35, 24),
            BAG2_COPY_IN(22, 25), BAG2_COPY_IN(24, 26), BAG2_COPY_IN(26, 27), BAG2_COPY_IN(29, 28),
            BAG2_COPY_IN(18, 29),
        },
        .prims06 = {
            {{0, 13, 24, 29}, {79, 33, 3}, {0, 0}},
            {{0, 2, 16, 20}, {68, 82, 86}, {0, 0}},
            {{0, 11, 4, 15}, {77, 70, 81}, {0, 0}},
            {{0, 19, 17, 5}, {85, 83, 71}, {0, 0}},
            {{0, 6, 16, 18}, {72, 82, 84}, {0, 0}},
            {{0, 22, 8, 7}, {16, 74, 73}, {0, 0}},
            {{0, 8, 10, 9}, {91, 93, 92}, {0, 0}},
            {{0, 15, 28, 13}, {81, 28, 79}, {0, 0}},
            {{0, 25, 7, 2}, {46, 90, 89}, {0, 0}},
            {{0, 10, 23, 0}, {93, 44, 87}, {0, 0}},
            {{0, 7, 8, 1}, {90, 91, 88}, {0, 0}},
            {{0, 23, 10, 26}, {17, 76, 23}, {0, 0}},
            {{0, 28, 15, 17}, {28, 81, 83}, {0, 0}},
            {{0, 1, 2, 7}, {88, 89, 90}, {0, 0}},
            {{0, 14, 3, 11}, {80, 69, 77}, {0, 0}},
            {{0, 18, 1, 9}, {84, 67, 75}, {0, 0}},
            {{0, 16, 2, 1}, {82, 68, 67}, {0, 0}},
            {{0, 16, 6, 3}, {82, 72, 69}, {0, 0}},
            {{0, 21, 7, 25}, {15, 73, 21}, {0, 0}},
            {{0, 9, 19, 18}, {75, 85, 84}, {0, 0}},
            {{0, 0, 17, 19}, {66, 83, 85}, {0, 0}},
            {{0, 4, 5, 17}, {70, 71, 83}, {0, 0}},
            {{0, 11, 13, 14}, {77, 79, 80}, {0, 0}},
            {{0, 12, 18, 19}, {78, 84, 85}, {0, 0}},
            {{0, 15, 13, 11}, {81, 79, 77}, {0, 0}},
            {{0, 26, 10, 8}, {23, 76, 74}, {0, 0}},
            {{0, 10, 0, 9}, {93, 87, 92}, {0, 0}},
            {{0, 7, 21, 22}, {73, 15, 16}, {0, 0}},
            {{0, 8, 22, 26}, {74, 16, 23}, {0, 0}},
            {{0, 18, 12, 6}, {84, 78, 72}, {0, 0}},
            {{0, 3, 14, 20}, {69, 80, 86}, {0, 0}},
            {{0, 17, 15, 4}, {83, 81, 70}, {0, 0}},
            {{0, 17, 0, 28}, {83, 66, 28}, {0, 0}},
            {{0, 5, 12, 19}, {71, 78, 85}, {0, 0}},
            {{0, 13, 28, 24}, {79, 28, 33}, {0, 0}},
            {{0, 28, 0, 23}, {47, 87, 44}, {0, 0}},
            {{0, 20, 16, 3}, {86, 82, 69}, {0, 0}},
            {{0, 29, 20, 14}, {3, 86, 80}, {0, 0}},
            {{0, 25, 2, 29}, {46, 89, 45}, {0, 0}},
            {{0, 29, 27, 25}, {3, 25, 21}, {0, 0}},
            {{0, 20, 29, 2}, {86, 3, 68}, {0, 0}},
            {{0, 1, 18, 16}, {67, 84, 82}, {0, 0}},
            {{0, 19, 9, 0}, {85, 75, 66}, {0, 0}},
            {{0, 9, 1, 8}, {92, 88, 91}, {0, 0}},
            {{0, 29, 14, 13}, {3, 80, 79}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {2304, -1229, 0}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 94, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 9,
            .prim_count = {[6] = 45},
            .bbox = {
                {-2082, -9870, -3688, 0}, {2710, 2220, 2555, 0}, {-2495, -9870, 2343, 0},
                {-1592, -9870, -3744, 0}, {2192, -9870, 3038, 0}, {-2495, 2220, 2343, 0},
            },
        },
        .vertices = {
            {11, -1874, 1658, 0}, {1559, -1895, -1320, 0}, {37, -1860, -2437, 0},
            {-481, -8668, -2152, 0}, {-959, -8643, 868, 0}, {886, -8645, 1142, 0},
            {777, -8668, -2170, 0}, {1962, -1887, -2921, 0}, {2710, -1840, -455, 0},
            {1625, -1880, 642, 0}, {2338, -1879, 1970, 0}, {-1560, -9716, -317, 0},
            {1706, -9871, -652, 0}, {-2082, -3746, -370, 0}, {-1897, -3638, -1695, 0},
            {-1590, -3772, 915, 0}, {863, -2849, -2340, 0}, {14, -3454, 1735, 0},
            {1737, -2436, -566, 0}, {1462, -2861, 782, 0}, {-534, -3162, -2573, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 21}, {
            {1107, 179, 3940, 0}, {3647, 632, -1754, 0}, {667, 933, -3932, 0},
            {-1316, -393, -3859, 0}, {-2082, -461, 3497, 0}, {2029, -314, 3544, 0},
            {2720, -83, -3061, 0}, {2916, 845, -2750, 0}, {3993, 892, -199, 0},
            {3808, 249, 1489, 0}, {2832, 980, 2792, 0}, {-4059, -517, 193, 0}, {4090, -97, 190, 0},
            {-4090, -193, 120, 0}, {-3420, -192, -2246, 0}, {-3101, -512, 2626, 0},
            {2077, 42, -3530, 0}, {-202, -178, 4087, 0}, {4027, -102, -739, 0},
            {3285, -100, 2445, 0}, {-865, 129, -4001, 0},
        } },
        .group1 = { {{0, 0, 0, 0}, 7}, {
            {10, -4096, 16, 0}, {97, -4095, 4, 0}, {-659, -3986, 676, 0}, {28, -4096, 34, 0},
            {152, -4093, -1, 0}, {88, -4095, -6, 0}, {27, -4096, -20, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(6, 774), BAG2_COPY_OUT(12, 780), BAG2_COPY_OUT(5, 773),
            BAG2_COPY_OUT(4, 772), BAG2_COPY_OUT(11, 779), BAG2_COPY_OUT(3, 771),
        },
        .copy_in = {
            BAG2_COPY_IN(0, 21), BAG2_COPY_IN(1, 22), BAG2_COPY_IN(2, 23), BAG2_COPY_IN(34, 24),
            BAG2_COPY_IN(7, 25), BAG2_COPY_IN(9, 26), BAG2_COPY_IN(11, 27), BAG2_COPY_IN(14, 28),
            BAG2_COPY_IN(3, 29),
        },
        .prims06 = {
            {{0, 29, 24, 13}, {3, 33, 107}, {0, 0}},
            {{0, 29, 14, 20}, {3, 108, 114}, {0, 0}},
            {{0, 15, 4, 11}, {109, 98, 105}, {0, 0}},
            {{0, 5, 17, 19}, {99, 111, 113}, {0, 0}},
            {{0, 18, 16, 6}, {112, 110, 100}, {0, 0}},
            {{0, 7, 8, 22}, {101, 102, 1}, {0, 0}},
            {{0, 9, 10, 8}, {120, 121, 119}, {0, 0}},
            {{0, 13, 28, 15}, {107, 14, 109}, {0, 0}},
            {{0, 2, 7, 25}, {117, 118, 42}, {0, 0}},
            {{0, 0, 23, 10}, {115, 40, 121}, {0, 0}},
            {{0, 1, 8, 7}, {116, 119, 118}, {0, 0}},
            {{0, 26, 10, 23}, {9, 104, 2}, {0, 0}},
            {{0, 29, 2, 25}, {41, 117, 42}, {0, 0}},
            {{0, 7, 2, 1}, {118, 117, 116}, {0, 0}},
            {{0, 11, 3, 14}, {105, 97, 108}, {0, 0}},
            {{0, 9, 1, 18}, {103, 95, 112}, {0, 0}},
            {{0, 16, 18, 1}, {110, 112, 95}, {0, 0}},
            {{0, 3, 6, 16}, {97, 100, 110}, {0, 0}},
            {{0, 25, 7, 21}, {7, 101, 0}, {0, 0}},
            {{0, 0, 9, 19}, {94, 103, 113}, {0, 0}},
            {{0, 17, 5, 4}, {111, 99, 98}, {0, 0}},
            {{0, 14, 13, 11}, {108, 107, 105}, {0, 0}},
            {{0, 19, 18, 12}, {113, 112, 106}, {0, 0}},
            {{0, 11, 13, 15}, {105, 107, 109}, {0, 0}},
            {{0, 8, 10, 26}, {102, 104, 9}, {0, 0}},
            {{0, 9, 0, 10}, {120, 115, 121}, {0, 0}},
            {{0, 22, 21, 7}, {1, 0, 101}, {0, 0}},
            {{0, 26, 22, 8}, {9, 1, 102}, {0, 0}},
            {{0, 6, 12, 18}, {100, 106, 112}, {0, 0}},
            {{0, 20, 14, 3}, {114, 108, 97}, {0, 0}},
            {{0, 4, 15, 17}, {98, 109, 111}, {0, 0}},
            {{0, 17, 15, 28}, {111, 109, 14}, {0, 0}},
            {{0, 19, 12, 5}, {113, 106, 99}, {0, 0}},
            {{0, 24, 28, 13}, {33, 14, 107}, {0, 0}},
            {{0, 23, 0, 28}, {40, 115, 43}, {0, 0}},
            {{0, 3, 16, 20}, {97, 110, 114}, {0, 0}},
            {{0, 19, 17, 0}, {113, 111, 94}, {0, 0}},
            {{0, 29, 25, 27}, {3, 7, 11}, {0, 0}},
            {{0, 20, 16, 2}, {114, 110, 96}, {0, 0}},
            {{0, 18, 19, 9}, {112, 113, 103}, {0, 0}},
            {{0, 28, 0, 17}, {14, 94, 111}, {0, 0}},
            {{0, 20, 2, 29}, {114, 96, 3}, {0, 0}},
            {{0, 1, 2, 16}, {95, 96, 110}, {0, 0}},
            {{0, 8, 1, 9}, {119, 116, 120}, {0, 0}},
            {{0, 13, 14, 29}, {107, 108, 3}, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-2304, -1229, 0}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 122, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 6,
            .prim_count = {[6] = 20, [7] = 5},
            .bbox = {
                {-2418, -13847, -2184, 0}, {4426, 1073, 4273, 0}, {-2586, -13847, -1947, 0},
                {4271, -13847, -2452, 0}, {-2119, -13847, 4384, 0}, {-2586, 1073, -1947, 0},
            },
        },
        .vertices = {
            {1557, -6732, 3022, 0}, {-791, -6791, 3141, 0}, {650, 257, -1887, 0},
            {2616, -7052, 107, 0}, {-563, -1717, -1481, 0}, {563, -1717, -1493, 0},
            {-686, 262, -1860, 0}, {-622, -10698, 4274, 0}, {1529, -10889, 4073, 0},
            {-2169, -11530, 3584, 0}, {4427, -13725, -342, 0}, {-502, -10005, -2101, 0},
            {3468, -12385, 3465, 0}, {-2419, -13847, 321, 0}, {-2151, -7335, -337, 0},
            {1718, -10005, -2184, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 16}, {
            {2204, 1124, 3264, 0}, {-2203, 989, 3308, 0}, {2063, -124, -3536, 0},
            {3987, 940, -11, 0}, {-2130, -123, -3496, 0}, {1717, -115, -3717, 0},
            {-2113, -174, -3505, 0}, {-896, 1037, 3860, 0}, {1078, 999, 3823, 0},
            {-3590, 838, 1786, 0}, {3810, 1103, -1021, 0}, {-2163, 133, -3476, 0},
            {3405, 1176, 1950, 0}, {-3869, 23, -1345, 0}, {-4037, 341, -605, 0},
            {2531, 656, -3153, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 2}, {
            {3810, 1103, -1021, 0}, {-3869, 23, -1345, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(15, 1039), BAG2_COPY_OUT(10, 1034), BAG2_COPY_OUT(12, 1036),
            BAG2_COPY_OUT(8, 1032), BAG2_COPY_OUT(7, 1031), BAG2_COPY_OUT(9, 1033),
            BAG2_COPY_OUT(13, 1037), BAG2_COPY_OUT(11, 1035),
        },
        .copy_in = {
            BAG2_COPY_IN(771, 16), BAG2_COPY_IN(772, 17), BAG2_COPY_IN(773, 18),
            BAG2_COPY_IN(774, 19), BAG2_COPY_IN(779, 20), BAG2_COPY_IN(780, 21),
        },
        .prims06 = {
            {{0, 3, 21, 15}, {125, 106, 137}, {0, 0}},
            {{0, 17, 1, 14}, {98, 123, 136}, {0, 0}},
            {{0, 18, 21, 3}, {99, 106, 125}, {0, 0}},
            {{0, 4, 6, 20}, {126, 128, 105}, {0, 0}},
            {{0, 11, 14, 13}, {133, 136, 135}, {0, 0}},
            {{0, 3, 15, 10}, {125, 137, 132}, {0, 0}},
            {{0, 21, 5, 15}, {106, 127, 137}, {0, 0}},
            {{0, 9, 13, 14}, {131, 135, 136}, {0, 0}},
            {{0, 14, 20, 17}, {136, 105, 98}, {0, 0}},
            {{0, 14, 11, 4}, {136, 133, 126}, {0, 0}},
            {{0, 12, 8, 0}, {134, 130, 122}, {0, 0}},
            {{0, 9, 14, 1}, {131, 136, 123}, {0, 0}},
            {{0, 1, 7, 9}, {123, 129, 131}, {0, 0}},
            {{0, 3, 0, 18}, {125, 122, 99}, {0, 0}},
            {{0, 20, 6, 16}, {105, 128, 97}, {0, 0}},
            {{0, 21, 2, 5}, {106, 124, 127}, {0, 0}},
            {{0, 12, 3, 10}, {134, 125, 132}, {0, 0}},
            {{0, 0, 3, 12}, {122, 125, 134}, {0, 0}},
            {{0, 4, 20, 14}, {126, 105, 136}, {0, 0}},
            {{0, 19, 2, 21}, {100, 124, 106}, {0, 0}},
        },
        .prims07 = {
            {{18, 0, 1, 17}, {98, 123, 122, 99}},
            {{7, 1, 0, 8}, {130, 122, 123, 129}},
            {{5, 2, 6, 4}, {126, 128, 124, 127}},
            {{4, 11, 15, 5}, {127, 137, 133, 126}},
            {{16, 6, 2, 19}, {100, 124, 128, 97}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {179, -9716, -378}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 140, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
            .prim_count = {[4] = 16, [5] = 13, [6] = 10, [7] = 3},
            .bbox = {
                {-2726, -3788, -7412, 0}, {4119, 2294, 7412, 0}, {-3467, -3788, 7076, 0},
                {-2029, -3788, -7523, 0}, {3286, -3788, 7741, 0}, {-3467, 2294, 7076, 0},
            },
        },
        .vertices = {
            {1970, -1016, -5949, 0}, {-2231, -3789, -5482, 0}, {-2038, -2590, 3661, 0},
            {2140, -2577, -6763, 0}, {-857, -2534, -7408, 0}, {3327, -3789, -4357, 0},
            {2054, -3720, 6697, 0}, {2181, -3789, -6760, 0}, {-927, -3789, -7413, 0},
            {-53, -3720, 7413, 0}, {-2026, -3720, 6689, 0}, {3340, -2405, -4173, 0},
            {-2186, -3789, -3358, 0}, {3235, -3789, -2038, 0}, {2755, -3789, 978, 0},
            {-2082, -2299, -5278, 0}, {-909, -740, -6458, 0}, {-1283, 185, -3148, 0},
            {1762, 185, -3244, 0}, {-2269, -2157, -2992, 0}, {2994, -1534, 739, 0},
            {-1934, -3789, 708, 0}, {-2051, -1390, 633, 0}, {2404, -3789, 3837, 0},
            {2524, -2661, 3718, 0}, {-1980, -3789, 3699, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 7}, {
            {1321, -3642, -1329, 0}, {3092, -1420, 2280, 0}, {-47, 1234, 3905, 0},
            {-2729, -2948, 800, 0}, {-3020, 2311, -1522, 0}, {2099, 2929, -1947, 0},
            {-1040, -3682, -1462, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 23}, {
            {2330, 2595, -2148, 0}, {-3596, -1622, -1101, 0}, {-2591, -2000, 2463, 0},
            {2500, 943, -3104, 0}, {-1600, 1029, -3628, 0}, {3587, -1838, -729, 0},
            {2240, -1938, -2829, 0}, {-1392, -1965, -3314, 0}, {3900, 1044, -690, 0},
            {-2984, -2668, 866, 0}, {2881, -2732, 1009, 0}, {2362, -2671, -2016, 0},
            {-3779, 1045, -1186, 0}, {-1364, 3105, -2297, 0}, {-3042, 1723, -2135, 0},
            {2093, 2338, -2632, 0}, {-4023, 763, -89, 0}, {2757, -2766, -1236, 0},
            {-2202, -2560, -2319, 0}, {-3005, -2666, -800, 0}, {2202, -2332, 2547, 0},
            {2371, -2096, 2600, 0}, {-2425, -2333, 2335, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1031, 26), BAG2_COPY_IN(1032, 27), BAG2_COPY_IN(1033, 28),
            BAG2_COPY_IN(1034, 29), BAG2_COPY_IN(1035, 30), BAG2_COPY_IN(1036, 31),
            BAG2_COPY_IN(1037, 32), BAG2_COPY_IN(1039, 33),
        },
        .prims04 = {
            {{0, 29, 20, 24}, {138, 164, 168}, {0, 0}, {{153, 161}, {164, 162}, {188, 172}}, 0x00, 5},
            {{0, 22, 19, 17}, {166, 163, 161}, {0, 0}, {{164, 161}, {136, 171}, {133, 155}}, 0x00, 5},
            {{0, 19, 15, 17}, {163, 159, 161}, {0, 0}, {{136, 171}, {123, 173}, {133, 155}}, 0x00, 5},
            {{0, 12, 19, 22}, {156, 163, 166}, {0, 0}, {{133, 183}, {136, 171}, {164, 161}}, 0x00, 5},
            {{0, 17, 32, 22}, {161, 139, 166}, {0, 0}, {{134, 146}, {159, 162}, {164, 161}}, 0x00, 5},
            {{0, 20, 11, 13}, {164, 155, 157}, {0, 0}, {{160, 164}, {123, 173}, {142, 183}}, 0x00, 5},
            {{0, 15, 4, 16}, {159, 151, 160}, {0, 0}, {{118, 174}, {100, 174}, {115, 158}}, 0x00, 5},
            {{0, 0, 3, 11}, {147, 150, 155}, {0, 0}, {{114, 158}, {105, 175}, {123, 173}}, 0x00, 5},
            {{0, 11, 5, 13}, {155, 152, 157}, {0, 0}, {{123, 173}, {124, 183}, {142, 183}}, 0x00, 5},
            {{0, 18, 11, 20}, {162, 155, 164}, {0, 0}, {{133, 155}, {123, 173}, {160, 164}}, 0x00, 5},
            {{0, 0, 11, 18}, {147, 155, 162}, {0, 0}, {{114, 158}, {123, 173}, {133, 155}}, 0x00, 5},
            {{0, 18, 17, 16}, {162, 161, 160}, {0, 0}, {{132, 155}, {132, 121}, {114, 122}}, 0x00, 5},
            {{0, 18, 20, 29}, {162, 164, 138}, {0, 0}, {{133, 146}, {164, 162}, {153, 161}}, 0x00, 5},
            {{0, 2, 22, 32}, {149, 166, 139}, {0, 0}, {{188, 172}, {164, 161}, {159, 162}}, 0x00, 5},
            {{0, 16, 0, 18}, {160, 147, 162}, {0, 0}, {{114, 122}, {114, 158}, {132, 155}}, 0x00, 5},
            {{0, 16, 17, 15}, {160, 161, 159}, {0, 0}, {{113, 157}, {133, 155}, {123, 173}}, 0x00, 5},
        },
        .prims05 = {
            {{2, 25, 21, 22}, {166, 165, 169, 149}, {{164, 161}, {165, 183}, {189, 183}, {188, 172}}, 0x00, 5, {0, 0}},
            {{23, 24, 20, 14}, {158, 164, 168, 167}, {{166, 183}, {160, 164}, {188, 172}, {189, 183}}, 0x00, 5, {0, 0}},
            {{23, 14, 21, 25}, {169, 165, 158, 167}, {{189, 183}, {165, 183}, {166, 183}, {189, 183}}, 0x00, 5, {0, 0}},
            {{23, 25, 2, 24}, {168, 149, 169, 167}, {{188, 172}, {188, 172}, {189, 183}, {189, 183}}, 0x00, 5, {0, 0}},
            {{1, 15, 19, 12}, {156, 163, 159, 148}, {{133, 183}, {136, 171}, {123, 173}, {116, 183}}, 0x00, 5, {0, 0}},
            {{20, 13, 12, 22}, {166, 156, 157, 164}, {{164, 161}, {133, 183}, {142, 183}, {164, 162}}, 0x00, 5, {0, 0}},
            {{3, 4, 8, 7}, {153, 154, 151, 150}, {{105, 183}, {100, 183}, {100, 174}, {105, 175}}, 0x00, 5, {0, 0}},
            {{8, 4, 15, 1}, {148, 159, 151, 154}, {{116, 183}, {123, 173}, {100, 174}, {100, 183}}, 0x00, 5, {0, 0}},
            {{14, 20, 22, 21}, {165, 166, 164, 158}, {{165, 183}, {160, 164}, {160, 164}, {166, 183}}, 0x00, 5, {0, 0}},
            {{12, 13, 5, 1}, {148, 152, 157, 156}, {{116, 183}, {124, 183}, {142, 183}, {133, 183}}, 0x00, 5, {0, 0}},
            {{7, 8, 1, 5}, {152, 148, 154, 153}, {{124, 183}, {116, 183}, {100, 183}, {105, 183}}, 0x00, 5, {0, 0}},
            {{0, 16, 4, 3}, {150, 151, 160, 147}, {{105, 175}, {100, 174}, {108, 155}, {114, 158}}, 0x00, 5, {0, 0}},
            {{7, 5, 11, 3}, {150, 155, 152, 153}, {{105, 175}, {123, 173}, {124, 183}, {105, 183}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 32, 28, 10}, {135, 131, 143}, {0, 0}},
            {{0, 2, 6, 24}, {140, 141, 146}, {0, 0}},
            {{0, 32, 10, 2}, {135, 143, 140}, {0, 0}},
            {{0, 24, 6, 29}, {146, 141, 132}, {0, 0}},
            {{0, 27, 6, 9}, {130, 141, 142}, {0, 0}},
            {{0, 6, 27, 31}, {141, 130, 134}, {0, 0}},
            {{0, 26, 27, 9}, {129, 130, 142}, {0, 0}},
            {{0, 17, 30, 32}, {144, 133, 135}, {0, 0}},
            {{0, 31, 29, 6}, {134, 132, 141}, {0, 0}},
            {{0, 29, 33, 18}, {132, 137, 145}, {0, 0}},
        },
        .prims07 = {
            {{9, 6, 2, 10}, {143, 140, 141, 142}},
            {{33, 30, 17, 18}, {145, 144, 133, 137}},
            {{28, 26, 9, 10}, {143, 142, 129, 131}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {307, -12300, 378}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 170, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 6,
            .prim_count = {[6] = 20, [7] = 5},
            .bbox = {
                {-2418, -13847, -4273, 0}, {4426, 1073, 2184, 0}, {-2586, -13847, 1947, 0},
                {-2119, -13847, -4384, 0}, {4271, -13847, 2452, 0}, {-2586, 1073, 1947, 0},
            },
        },
        .vertices = {
            {1557, -6732, -3022, 0}, {-791, -6791, -3141, 0}, {650, 257, 1887, 0},
            {2616, -7052, -107, 0}, {-563, -1717, 1481, 0}, {563, -1717, 1493, 0},
            {-686, 262, 1860, 0}, {-622, -10698, -4274, 0}, {1529, -10889, -4073, 0},
            {-2169, -11530, -3584, 0}, {4427, -13725, 342, 0}, {-502, -10005, 2101, 0},
            {3468, -12385, -3465, 0}, {-2419, -13847, -321, 0}, {-2151, -7335, 337, 0},
            {2099, -10005, 2184, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 16}, {
            {2204, 1124, -3264, 0}, {-2203, 989, -3308, 0}, {2063, -124, 3536, 0},
            {3985, 938, -142, 0}, {-2122, -126, 3502, 0}, {1690, -83, 3730, 0},
            {-2103, -174, 3510, 0}, {-896, 1037, -3860, 0}, {1078, 999, -3823, 0},
            {-3590, 838, -1786, 0}, {3865, 1102, 789, 0}, {-2160, 132, 3478, 0},
            {3405, 1176, -1950, 0}, {-3869, 23, 1345, 0}, {-4037, 339, 601, 0},
            {2694, 731, 2997, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 2}, {
            {3865, 1102, 789, 0}, {-3869, 23, 1345, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 1547), BAG2_COPY_OUT(13, 1549), BAG2_COPY_OUT(9, 1545),
            BAG2_COPY_OUT(7, 1543), BAG2_COPY_OUT(8, 1544), BAG2_COPY_OUT(12, 1548),
            BAG2_COPY_OUT(10, 1546), BAG2_COPY_OUT(15, 1551),
        },
        .copy_in = {
            BAG2_COPY_IN(515, 16), BAG2_COPY_IN(516, 17), BAG2_COPY_IN(517, 18),
            BAG2_COPY_IN(518, 19), BAG2_COPY_IN(523, 20), BAG2_COPY_IN(524, 21),
        },
        .prims06 = {
            {{0, 15, 21, 3}, {185, 78, 173}, {0, 0}},
            {{0, 14, 1, 17}, {184, 171, 70}, {0, 0}},
            {{0, 3, 21, 18}, {173, 78, 71}, {0, 0}},
            {{0, 20, 6, 4}, {77, 176, 174}, {0, 0}},
            {{0, 13, 14, 11}, {183, 184, 181}, {0, 0}},
            {{0, 10, 15, 3}, {180, 185, 173}, {0, 0}},
            {{0, 15, 5, 21}, {185, 175, 78}, {0, 0}},
            {{0, 14, 13, 9}, {184, 183, 179}, {0, 0}},
            {{0, 17, 20, 14}, {70, 77, 184}, {0, 0}},
            {{0, 4, 11, 14}, {174, 181, 184}, {0, 0}},
            {{0, 0, 8, 12}, {170, 178, 182}, {0, 0}},
            {{0, 1, 14, 9}, {171, 184, 179}, {0, 0}},
            {{0, 9, 7, 1}, {179, 177, 171}, {0, 0}},
            {{0, 18, 0, 3}, {71, 170, 173}, {0, 0}},
            {{0, 16, 6, 20}, {69, 176, 77}, {0, 0}},
            {{0, 5, 2, 21}, {175, 172, 78}, {0, 0}},
            {{0, 10, 3, 12}, {180, 173, 182}, {0, 0}},
            {{0, 12, 3, 0}, {182, 173, 170}, {0, 0}},
            {{0, 14, 20, 4}, {184, 77, 174}, {0, 0}},
            {{0, 21, 2, 19}, {78, 172, 72}, {0, 0}},
        },
        .prims07 = {
            {{18, 17, 1, 0}, {170, 171, 70, 71}},
            {{7, 8, 0, 1}, {171, 170, 178, 177}},
            {{5, 4, 6, 2}, {172, 176, 174, 175}},
            {{4, 5, 15, 11}, {181, 185, 175, 174}},
            {{16, 19, 2, 6}, {176, 172, 72, 69}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {179, -9716, 378}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 26, .normal_base = 188, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
            .prim_count = {[4] = 16, [5] = 13, [6] = 10, [7] = 3},
            .bbox = {
                {-2726, -3788, -7412, 0}, {4119, 2294, 7412, 0}, {-3467, -3788, -7076, 0},
                {3286, -3788, -7741, 0}, {-2029, -3788, 7523, 0}, {-3467, 2294, -7076, 0},
            },
        },
        .vertices = {
            {1970, -1016, 5949, 0}, {-2231, -3789, 5482, 0}, {-2038, -2590, -3661, 0},
            {2140, -2577, 6763, 0}, {-857, -2534, 7408, 0}, {3327, -3789, 4357, 0},
            {2054, -3720, -6697, 0}, {2181, -3789, 6760, 0}, {-927, -3789, 7413, 0},
            {-53, -3720, -7413, 0}, {-2026, -3720, -6689, 0}, {3340, -2405, 4173, 0},
            {-2186, -3789, 3358, 0}, {3235, -3789, 2038, 0}, {2755, -3789, -978, 0},
            {-2082, -2299, 5278, 0}, {-909, -740, 6458, 0}, {-1283, 185, 3148, 0},
            {1762, 185, 3244, 0}, {-2269, -2157, 2992, 0}, {2994, -1534, -739, 0},
            {-1934, -3789, -708, 0}, {-2051, -1390, -633, 0}, {2404, -3789, -3837, 0},
            {2524, -2661, -3718, 0}, {-1980, -3789, -3699, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 7}, {
            {1321, -3642, 1329, 0}, {3092, -1420, -2280, 0}, {-47, 1234, -3905, 0},
            {-2729, -2948, -800, 0}, {-3019, 2313, 1521, 0}, {2115, 2865, 2024, 0},
            {-1040, -3682, 1462, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 23}, {
            {2330, 2595, 2148, 0}, {-3596, -1622, 1101, 0}, {-2591, -2000, -2463, 0},
            {2500, 943, 3104, 0}, {-1600, 1029, 3628, 0}, {3587, -1838, 729, 0},
            {2240, -1938, 2829, 0}, {-1392, -1965, 3314, 0}, {3900, 1044, 690, 0},
            {-2984, -2668, -866, 0}, {2881, -2732, -1009, 0}, {2362, -2671, 2016, 0},
            {-3779, 1045, 1186, 0}, {-1364, 3105, 2297, 0}, {-3040, 1726, 2134, 0},
            {2099, 2249, 2704, 0}, {-4023, 763, 89, 0}, {2757, -2766, 1236, 0},
            {-2202, -2560, 2319, 0}, {-3005, -2666, 800, 0}, {2202, -2332, -2547, 0},
            {2371, -2096, -2600, 0}, {-2425, -2333, -2335, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1543, 26), BAG2_COPY_IN(1544, 27), BAG2_COPY_IN(1545, 28),
            BAG2_COPY_IN(1546, 29), BAG2_COPY_IN(1547, 30), BAG2_COPY_IN(1548, 31),
            BAG2_COPY_IN(1549, 32), BAG2_COPY_IN(1551, 33),
        },
        .prims04 = {
            {{0, 24, 20, 29}, {216, 212, 186}, {0, 0}, {{188, 172}, {164, 162}, {153, 161}}, 0x00, 5},
            {{0, 17, 19, 22}, {209, 211, 214}, {0, 0}, {{133, 155}, {136, 171}, {164, 161}}, 0x00, 5},
            {{0, 17, 15, 19}, {209, 207, 211}, {0, 0}, {{133, 155}, {123, 173}, {136, 171}}, 0x00, 5},
            {{0, 22, 19, 12}, {214, 211, 204}, {0, 0}, {{164, 161}, {136, 171}, {133, 183}}, 0x00, 5},
            {{0, 22, 32, 17}, {214, 187, 209}, {0, 0}, {{164, 161}, {159, 162}, {134, 146}}, 0x00, 5},
            {{0, 13, 11, 20}, {205, 203, 212}, {0, 0}, {{142, 183}, {123, 173}, {160, 164}}, 0x00, 5},
            {{0, 16, 4, 15}, {208, 199, 207}, {0, 0}, {{115, 158}, {100, 174}, {118, 174}}, 0x00, 5},
            {{0, 11, 3, 0}, {203, 198, 195}, {0, 0}, {{123, 173}, {105, 175}, {114, 158}}, 0x00, 5},
            {{0, 13, 5, 11}, {205, 200, 203}, {0, 0}, {{142, 183}, {124, 183}, {123, 173}}, 0x00, 5},
            {{0, 20, 11, 18}, {212, 203, 210}, {0, 0}, {{160, 164}, {123, 173}, {133, 155}}, 0x00, 5},
            {{0, 18, 11, 0}, {210, 203, 195}, {0, 0}, {{133, 155}, {123, 173}, {114, 158}}, 0x00, 5},
            {{0, 16, 17, 18}, {208, 209, 210}, {0, 0}, {{114, 122}, {132, 121}, {132, 155}}, 0x00, 5},
            {{0, 29, 20, 18}, {186, 212, 210}, {0, 0}, {{153, 161}, {164, 162}, {133, 146}}, 0x00, 5},
            {{0, 32, 22, 2}, {187, 214, 197}, {0, 0}, {{159, 162}, {164, 161}, {188, 172}}, 0x00, 5},
            {{0, 18, 0, 16}, {210, 195, 208}, {0, 0}, {{132, 155}, {114, 158}, {114, 122}}, 0x00, 5},
            {{0, 15, 17, 16}, {207, 209, 208}, {0, 0}, {{123, 173}, {133, 155}, {113, 157}}, 0x00, 5},
        },
        .prims05 = {
            {{2, 22, 21, 25}, {217, 213, 214, 197}, {{189, 183}, {165, 183}, {164, 161}, {188, 172}}, 0x00, 5, {0, 0}},
            {{23, 14, 20, 24}, {216, 212, 206, 215}, {{188, 172}, {160, 164}, {166, 183}, {189, 183}}, 0x00, 5, {0, 0}},
            {{23, 25, 21, 14}, {206, 213, 217, 215}, {{166, 183}, {165, 183}, {189, 183}, {189, 183}}, 0x00, 5, {0, 0}},
            {{23, 24, 2, 25}, {217, 197, 216, 215}, {{189, 183}, {188, 172}, {188, 172}, {189, 183}}, 0x00, 5, {0, 0}},
            {{1, 12, 19, 15}, {207, 211, 204, 196}, {{123, 173}, {136, 171}, {133, 183}, {116, 183}}, 0x00, 5, {0, 0}},
            {{20, 22, 12, 13}, {205, 204, 214, 212}, {{142, 183}, {133, 183}, {164, 161}, {164, 162}}, 0x00, 5, {0, 0}},
            {{3, 7, 8, 4}, {199, 202, 201, 198}, {{100, 174}, {100, 183}, {105, 183}, {105, 175}}, 0x00, 5, {0, 0}},
            {{8, 1, 15, 4}, {199, 207, 196, 202}, {{100, 174}, {123, 173}, {116, 183}, {100, 183}}, 0x00, 5, {0, 0}},
            {{14, 21, 22, 20}, {212, 214, 213, 206}, {{160, 164}, {160, 164}, {165, 183}, {166, 183}}, 0x00, 5, {0, 0}},
            {{12, 1, 5, 13}, {205, 200, 196, 204}, {{142, 183}, {124, 183}, {116, 183}, {133, 183}}, 0x00, 5, {0, 0}},
            {{7, 5, 1, 8}, {202, 196, 200, 201}, {{100, 183}, {116, 183}, {124, 183}, {105, 183}}, 0x00, 5, {0, 0}},
            {{0, 3, 4, 16}, {208, 199, 198, 195}, {{108, 155}, {100, 174}, {105, 175}, {114, 158}}, 0x00, 5, {0, 0}},
            {{7, 3, 11, 5}, {200, 203, 198, 201}, {{124, 183}, {123, 173}, {105, 175}, {105, 183}}, 0x00, 5, {0, 0}},
        },
        .prims06 = {
            {{0, 10, 28, 32}, {191, 179, 183}, {0, 0}},
            {{0, 24, 10, 2}, {194, 191, 188}, {0, 0}},
            {{0, 2, 10, 32}, {188, 191, 183}, {0, 0}},
            {{0, 29, 6, 24}, {180, 189, 194}, {0, 0}},
            {{0, 9, 6, 27}, {190, 189, 178}, {0, 0}},
            {{0, 31, 27, 6}, {182, 178, 189}, {0, 0}},
            {{0, 9, 27, 26}, {190, 178, 177}, {0, 0}},
            {{0, 32, 30, 17}, {183, 181, 192}, {0, 0}},
            {{0, 6, 29, 31}, {189, 180, 182}, {0, 0}},
            {{0, 18, 33, 29}, {193, 185, 180}, {0, 0}},
        },
        .prims07 = {
            {{9, 10, 24, 6}, {189, 194, 191, 190}},
            {{33, 18, 17, 30}, {181, 192, 193, 185}},
            {{28, 10, 9, 26}, {177, 190, 191, 179}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {307, -12300, -378}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 8, .normal_base = 218, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 4,
            .prim_count = {[6] = 2, [7] = 1, [8] = 2},
            .bbox = {
                {-59, -3110, -2755, 0}, {59, 3318, 3245, 0}, {-59, -3110, -2755, 0},
                {59, -3110, -2755, 0}, {-59, -3110, 3245, 0}, {-59, 3318, -2755, 0},
            },
        },
        .vertices = {
            {59, 3319, -2272, 0}, {-59, 2347, 2111, 0}, {-59, 3319, -2272, 0}, {59, 2347, 2111, 0},
            {0, 509, 3172, 0}, {0, 183, -2756, 0}, {-29, -1101, 3208, 0}, {29, -1101, 3208, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 1}, {
            {0, 2048, 3547, 0},
        } },
        .group1 = { {{197, 166, 137, 0}, 1}, {
            {0, 2048, 3547, 0},
        } },
        .group2 = { {{229, 229, 229, 0}, 1}, {
            {0, 93, 4095, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 1}, {
            {0, 93, 4095, 0},
        } },
        .group4 = { {{229, 229, 229, 0}, 2}, {
            {0, 624, -4048, 0}, {0, -249, -4088, 0},
        } },
        .group5 = { {{195, 191, 197, 0}, 2}, {
            {0, 624, -4048, 0}, {0, 624, -4048, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(0, 2048), BAG2_COPY_OUT(4, 2052),
            BAG2_COPY_OUT(5, 2053), BAG2_COPY_OUT(1, 2049), BAG2_COPY_OUT(2, 2050),
            BAG2_COPY_OUT(7, 2055), BAG2_COPY_OUT(6, 2054),
        },
        .copy_in = {
            BAG2_COPY_IN(257, 8), BAG2_COPY_IN(263, 9), BAG2_COPY_IN(267, 10),
            BAG2_COPY_IN(261, 11),
        },
        .prims06 = {
            {{0, 8, 9, 5}, {57, 62, 223}, {0, 0}},
            {{0, 2, 5, 0}, {222, 223, 222}, {0, 0}},
        },
        .prims07 = {
            {{7, 10, 11, 6}, {51, 49, 51, 51}},
        },
        .prims08 = {
            {{0, 4, 1, 3}, {218, 218, 218}, {219, 219, 219}, {{222, 116}, {221, 72}, {224, 72}}, 0x20, 7},
            {{0, 6, 4, 7}, {220, 220, 220}, {221, 221, 221}, {{44, 244}, {44, 227}, {45, 244}}, 0x20, 6},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 4570, 24}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 16, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 226, .group_count_a = 7, .group_count_b = 0, .copy_out_count = 12, .copy_in_count = 11,
            .prim_count = {[6] = 23, [7] = 1, [8] = 12},
            .bbox = {
                {0, -3517, -3274, 0}, {4239, 3517, 3274, 0}, {0, -3517, -3274, 0},
                {4239, -3517, -3274, 0}, {0, -3517, 3274, 0}, {0, 3517, -3274, 0},
            },
        },
        .vertices = {
            {3962, -278, -1073, 0}, {4240, -615, 96, 0}, {933, -848, -3274, 0},
            {2983, -721, -2702, 0}, {2644, -1620, -2700, 0}, {2796, 3266, 835, 0},
            {2060, 3517, 1104, 0}, {3689, 1390, 2100, 0}, {1427, 2426, 2742, 0},
            {693, -1434, -3135, 0}, {2118, -195, 3274, 0}, {4120, -73, 1596, 0},
            {2789, 2853, 2046, 0}, {2802, 2763, -642, 0}, {1324, 3501, 1970, 0},
            {3345, 1382, -1846, 0}, {1233, 2624, -1792, 0}, {951, 1566, -2482, 0},
            {1858, 3360, 31, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 9}, {
            {613, 74, -4049, 0}, {2521, -29, -3228, 0}, {2144, -1158, -3292, 0},
            {431, -371, -4056, 0}, {1353, 3386, -1866, 0}, {1652, 1577, -3400, 0},
            {1053, 2706, -2889, 0}, {728, 1902, -3554, 0}, {1160, 3719, -1266, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 9}, {
            {613, 74, -4049, 0}, {2521, -29, -3228, 0}, {2144, -1158, -3292, 0},
            {431, -371, -4056, 0}, {1353, 3386, -1866, 0}, {1652, 1577, -3400, 0},
            {1053, 2706, -2889, 0}, {728, 1902, -3554, 0}, {1160, 3719, -1266, 0},
        } },
        .group2 = { {{229, 229, 229, 0}, 16}, {
            {3588, -837, -1790, 0}, {3846, -1368, -344, 0}, {2521, -29, -3228, 0},
            {2144, -1158, -3292, 0}, {1401, 3841, -244, 0}, {1356, 3855, 274, 0},
            {2163, 415, 3453, 0}, {216, 1503, 3804, 0}, {431, -371, -4056, 0}, {1165, 17, 3927, 0},
            {2937, -1180, 2600, 0}, {1480, 2183, 3134, 0}, {1353, 3386, -1866, 0},
            {1008, 2902, 2709, 0}, {1652, 1577, -3400, 0}, {1160, 3719, -1266, 0},
        } },
        .group3 = { {{168, 133, 99, 0}, 2}, {
            {1053, 2706, -2889, 0}, {728, 1902, -3554, 0},
        } },
        .group4 = { {{197, 166, 137, 0}, 2}, {
            {1053, 2706, -2889, 0}, {728, 1902, -3554, 0},
        } },
        .group5 = { {{222, 222, 222, 0}, 2}, {
            {1053, 2706, -2889, 0}, {1160, 3719, -1266, 0},
        } },
        .group6 = { {{195, 191, 197, 0}, 3}, {
            {1356, 3855, 274, 0}, {1008, 2902, 2709, 0}, {1160, 3719, -1266, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(16, 2320), BAG2_COPY_OUT(18, 2322), BAG2_COPY_OUT(6, 2310),
            BAG2_COPY_OUT(14, 2318), BAG2_COPY_OUT(5, 2309), BAG2_COPY_OUT(12, 2316),
            BAG2_COPY_OUT(7, 2311), BAG2_COPY_OUT(11, 2315), BAG2_COPY_OUT(1, 2305),
            BAG2_COPY_OUT(0, 2304), BAG2_COPY_OUT(15, 2319), BAG2_COPY_OUT(13, 2317),
        },
        .copy_in = {
            BAG2_COPY_IN(259, 19), BAG2_COPY_IN(2054, 20), BAG2_COPY_IN(257, 21),
            BAG2_COPY_IN(256, 22), BAG2_COPY_IN(258, 23), BAG2_COPY_IN(260, 24),
            BAG2_COPY_IN(261, 25), BAG2_COPY_IN(2049, 26), BAG2_COPY_IN(2050, 27),
            BAG2_COPY_IN(2052, 28), BAG2_COPY_IN(2053, 29),
        },
        .prims06 = {
            {{0, 13, 5, 18}, {256, 248, 259}, {0, 0}},
            {{0, 20, 25, 9}, {51, 49, 252}, {0, 0}},
            {{0, 8, 27, 14}, {251, 222, 257}, {0, 0}},
            {{0, 12, 8, 14}, {255, 251, 257}, {0, 0}},
            {{0, 5, 6, 18}, {248, 249, 259}, {0, 0}},
            {{0, 1, 19, 24}, {245, 59, 60}, {0, 0}},
            {{0, 24, 11, 1}, {60, 254, 245}, {0, 0}},
            {{0, 11, 24, 22}, {254, 60, 56}, {0, 0}},
            {{0, 22, 21, 29}, {56, 57, 223}, {0, 0}},
            {{0, 7, 11, 10}, {250, 254, 253}, {0, 0}},
            {{0, 3, 0, 15}, {246, 244, 258}, {0, 0}},
            {{0, 23, 9, 25}, {58, 252, 49}, {0, 0}},
            {{0, 27, 8, 29}, {222, 251, 223}, {0, 0}},
            {{0, 22, 10, 11}, {56, 253, 254}, {0, 0}},
            {{0, 9, 23, 4}, {252, 58, 247}, {0, 0}},
            {{0, 4, 23, 19}, {247, 58, 59}, {0, 0}},
            {{0, 8, 10, 29}, {251, 253, 223}, {0, 0}},
            {{0, 10, 12, 7}, {253, 255, 250}, {0, 0}},
            {{0, 10, 8, 12}, {253, 251, 255}, {0, 0}},
            {{0, 0, 19, 1}, {244, 59, 245}, {0, 0}},
            {{0, 10, 22, 29}, {253, 56, 223}, {0, 0}},
            {{0, 0, 3, 4}, {244, 246, 247}, {0, 0}},
            {{0, 19, 0, 4}, {59, 244, 247}, {0, 0}},
        },
        .prims07 = {
            {{6, 5, 12, 14}, {257, 255, 248, 249}},
        },
        .prims08 = {
            {{0, 9, 28, 20}, {229, 220, 51}, {238, 221, 221}, {{36, 248}, {43, 227}, {44, 244}}, 0x20, 6},
            {{0, 18, 16, 13}, {234, 232, 230}, {243, 241, 239}, {{16, 200}, {26, 205}, {8, 203}}, 0x20, 6},
            {{0, 15, 16, 17}, {231, 232, 233}, {240, 241, 242}, {{0, 218}, {26, 205}, {29, 216}}, 0x20, 6},
            {{0, 17, 16, 26}, {261, 260, 218}, {263, 262, 219}, {{201, 90}, {194, 64}, {221, 72}}, 0x20, 7},
            {{0, 28, 2, 15}, {220, 226, 231}, {221, 235, 240}, {{43, 227}, {32, 241}, {0, 218}}, 0x20, 6},
            {{0, 15, 13, 16}, {231, 230, 232}, {240, 239, 241}, {{0, 218}, {8, 203}, {26, 205}}, 0x20, 6},
            {{0, 2, 9, 4}, {226, 229, 228}, {235, 238, 237}, {{32, 241}, {36, 248}, {10, 250}}, 0x20, 6},
            {{0, 2, 3, 15}, {226, 227, 231}, {235, 236, 240}, {{32, 241}, {5, 240}, {0, 218}}, 0x20, 6},
            {{0, 9, 2, 28}, {229, 226, 220}, {238, 235, 221}, {{36, 248}, {32, 241}, {44, 227}}, 0x20, 6},
            {{0, 4, 3, 2}, {228, 227, 226}, {237, 236, 235}, {{10, 250}, {5, 240}, {32, 241}}, 0x20, 6},
            {{0, 17, 28, 15}, {233, 220, 231}, {242, 221, 240}, {{29, 216}, {43, 227}, {0, 218}}, 0x20, 6},
            {{0, 26, 28, 17}, {218, 218, 261}, {219, 219, 263}, {{221, 72}, {222, 116}, {201, 90}}, 0x20, 7},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 13, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 19, .normal_base = 269, .group_count_a = 7, .group_count_b = 0, .copy_out_count = 12, .copy_in_count = 11,
            .prim_count = {[6] = 23, [7] = 1, [8] = 12},
            .bbox = {
                {0, -3517, -3274, 0}, {4239, 3517, 3274, 0}, {0, -3517, 3274, 0},
                {0, -3517, -3274, 0}, {4239, -3517, 3274, 0}, {0, 3517, 3274, 0},
            },
        },
        .vertices = {
            {2118, -195, -3274, 0}, {2060, 3517, -1104, 0}, {1324, 3501, -1970, 0},
            {1233, 2624, 1792, 0}, {3962, -278, 1073, 0}, {4240, -615, -96, 0},
            {1427, 2426, -2742, 0}, {933, -848, 3274, 0}, {2983, -721, 2702, 0},
            {2644, -1620, 2700, 0}, {693, -1434, 3135, 0}, {2796, 3266, -835, 0},
            {4120, -73, -1596, 0}, {2789, 2853, -2046, 0}, {2802, 2763, 642, 0},
            {3689, 1390, -2100, 0}, {3345, 1382, 1846, 0}, {951, 1566, 2482, 0},
            {1858, 3360, -31, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 16}, {
            {1165, 17, -3927, 0}, {1356, 3855, -274, 0}, {1008, 2902, -2709, 0},
            {3588, -837, 1790, 0}, {3846, -1368, 344, 0}, {216, 1503, -3804, 0},
            {2521, -29, 3228, 0}, {2144, -1158, 3292, 0}, {431, -371, 4056, 0},
            {1401, 3841, 244, 0}, {2937, -1180, -2600, 0}, {1480, 2183, -3134, 0},
            {1295, 3421, 1844, 0}, {2163, 415, -3453, 0}, {1652, 1577, 3400, 0},
            {1182, 3721, 1238, 0},
        } },
        .group1 = { {{229, 229, 229, 0}, 9}, {
            {1067, 2684, 2904, 0}, {613, 74, 4049, 0}, {2521, -29, 3228, 0}, {2144, -1158, 3292, 0},
            {431, -371, 4056, 0}, {1295, 3421, 1844, 0}, {1652, 1577, 3400, 0},
            {728, 1902, 3554, 0}, {1182, 3721, 1238, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 9}, {
            {1067, 2684, 2904, 0}, {613, 74, 4049, 0}, {2521, -29, 3228, 0}, {2144, -1158, 3292, 0},
            {431, -371, 4056, 0}, {1295, 3421, 1844, 0}, {1652, 1577, 3400, 0},
            {728, 1902, 3554, 0}, {1182, 3721, 1238, 0},
        } },
        .group3 = { {{168, 133, 99, 0}, 2}, {
            {1067, 2684, 2904, 0}, {728, 1902, 3554, 0},
        } },
        .group4 = { {{197, 166, 137, 0}, 2}, {
            {1067, 2684, 2904, 0}, {728, 1902, 3554, 0},
        } },
        .group5 = { {{195, 191, 197, 0}, 3}, {
            {1356, 3855, -274, 0}, {1008, 2902, -2709, 0}, {1182, 3721, 1238, 0},
        } },
        .group6 = { {{222, 222, 222, 0}, 2}, {
            {1067, 2684, 2904, 0}, {1182, 3721, 1238, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 2562), BAG2_COPY_OUT(1, 2561), BAG2_COPY_OUT(18, 2578),
            BAG2_COPY_OUT(3, 2563), BAG2_COPY_OUT(11, 2571), BAG2_COPY_OUT(14, 2574),
            BAG2_COPY_OUT(16, 2576), BAG2_COPY_OUT(4, 2564), BAG2_COPY_OUT(5, 2565),
            BAG2_COPY_OUT(12, 2572), BAG2_COPY_OUT(15, 2575), BAG2_COPY_OUT(13, 2573),
        },
        .copy_in = {
            BAG2_COPY_IN(262, 19), BAG2_COPY_IN(264, 20), BAG2_COPY_IN(2055, 21),
            BAG2_COPY_IN(263, 22), BAG2_COPY_IN(267, 23), BAG2_COPY_IN(2048, 24),
            BAG2_COPY_IN(265, 25), BAG2_COPY_IN(266, 26), BAG2_COPY_IN(2051, 27),
            BAG2_COPY_IN(2052, 28), BAG2_COPY_IN(2053, 29),
        },
        .prims06 = {
            {{0, 2, 24, 6}, {271, 222, 274}, {0, 0}},
            {{0, 2, 6, 13}, {271, 274, 280}, {0, 0}},
            {{0, 10, 23, 21}, {277, 51, 51}, {0, 0}},
            {{0, 11, 14, 18}, {278, 281, 284}, {0, 0}},
            {{0, 18, 1, 11}, {284, 270, 278}, {0, 0}},
            {{0, 9, 4, 25}, {276, 272, 64}, {0, 0}},
            {{0, 9, 8, 4}, {276, 275, 272}, {0, 0}},
            {{0, 29, 19, 0}, {223, 61, 269}, {0, 0}},
            {{0, 5, 25, 4}, {273, 64, 272}, {0, 0}},
            {{0, 13, 6, 0}, {280, 274, 269}, {0, 0}},
            {{0, 15, 13, 0}, {282, 280, 269}, {0, 0}},
            {{0, 29, 0, 6}, {223, 269, 274}, {0, 0}},
            {{0, 25, 20, 9}, {64, 63, 276}, {0, 0}},
            {{0, 9, 20, 10}, {276, 63, 277}, {0, 0}},
            {{0, 12, 0, 19}, {279, 269, 61}, {0, 0}},
            {{0, 29, 6, 24}, {223, 274, 222}, {0, 0}},
            {{0, 23, 10, 20}, {51, 277, 63}, {0, 0}},
            {{0, 16, 4, 8}, {283, 272, 275}, {0, 0}},
            {{0, 0, 12, 15}, {269, 279, 282}, {0, 0}},
            {{0, 29, 22, 19}, {223, 62, 61}, {0, 0}},
            {{0, 19, 26, 12}, {61, 65, 279}, {0, 0}},
            {{0, 5, 12, 26}, {273, 279, 65}, {0, 0}},
            {{0, 26, 25, 5}, {65, 64, 273}, {0, 0}},
        },
        .prims07 = {
            {{1, 2, 13, 11}, {278, 280, 271, 270}},
        },
        .prims08 = {
            {{0, 21, 28, 10}, {51, 220, 289}, {221, 221, 298}, {{45, 244}, {43, 227}, {54, 248}}, 0x20, 6},
            {{0, 17, 28, 27}, {304, 218, 218}, {306, 219, 219}, {{244, 90}, {222, 116}, {224, 72}}, 0x20, 7},
            {{0, 16, 7, 28}, {291, 286, 220}, {300, 295, 221}, {{89, 218}, {57, 241}, {43, 227}}, 0x20, 6},
            {{0, 27, 3, 17}, {218, 303, 304}, {219, 305, 306}, {{224, 72}, {251, 64}, {244, 90}}, 0x20, 7},
            {{0, 16, 28, 17}, {291, 220, 292}, {300, 221, 301}, {{89, 218}, {43, 227}, {57, 216}}, 0x20, 6},
            {{0, 17, 3, 16}, {292, 285, 291}, {301, 294, 300}, {{57, 216}, {64, 205}, {89, 218}}, 0x20, 6},
            {{0, 7, 8, 9}, {286, 287, 288}, {295, 296, 297}, {{57, 241}, {84, 240}, {80, 250}}, 0x20, 6},
            {{0, 28, 7, 10}, {220, 286, 289}, {221, 295, 298}, {{43, 227}, {57, 241}, {54, 248}}, 0x20, 6},
            {{0, 16, 8, 7}, {291, 287, 286}, {300, 296, 295}, {{89, 218}, {84, 240}, {57, 241}}, 0x20, 6},
            {{0, 9, 10, 7}, {288, 289, 286}, {297, 298, 295}, {{80, 250}, {54, 248}, {57, 241}}, 0x20, 6},
            {{0, 14, 3, 18}, {290, 285, 293}, {299, 294, 302}, {{82, 204}, {64, 205}, {73, 198}}, 0x20, 6},
            {{0, 3, 14, 16}, {285, 290, 291}, {294, 299, 300}, {{64, 205}, {82, 203}, {89, 218}}, 0x20, 6},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 27, .normal_base = 312, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 12,
            .prim_count = {[4] = 36, [5] = 1, [6] = 14, [7] = 3},
            .bbox = {
                {-3662, -1326, -2105, 0}, {3662, 1467, 2277, 0}, {-3686, -1326, 558, 0},
                {0, -1326, -3128, 0}, {0, -1326, 4245, 0}, {-3686, 1467, 558, 0},
            },
        },
        .vertices = {
            {-1582, 792, -538, 0}, {-3663, -187, 583, 0}, {-536, 844, -1054, 0},
            {-1824, 177, -746, 0}, {-579, 1467, -996, 0}, {-900, 892, -1350, 0},
            {-1172, 219, -1501, 0}, {-383, 220, 1380, 0}, {-1011, 677, 813, 0},
            {1582, 792, -538, 0}, {3663, -187, 583, 0}, {536, 844, -1054, 0}, {1824, 177, -746, 0},
            {579, 1467, -996, 0}, {900, 892, -1350, 0}, {1172, 219, -1501, 0}, {383, 220, 1380, 0},
            {1011, 677, 813, 0}, {-1724, -387, 910, 0}, {0, 129, -1791, 0}, {1724, -387, 910, 0},
            {1206, 1152, 157, 0}, {-583, -254, 1315, 0}, {583, -254, 1315, 0}, {-1210, 359, 234, 0},
            {-1206, 1152, 159, 0}, {1210, 359, 234, 0},
        },
        .group0 = { {{222, 222, 222, 0}, 6}, {
            {-3783, -749, 1380, 0}, {3783, -749, 1380, 0}, {-2943, -468, 2811, 0},
            {2943, -468, 2811, 0}, {-2780, 2448, 1749, 0}, {2780, 2448, 1749, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 14}, {
            {-2114, 179, -3504, 0}, {-2742, 53, -3042, 0}, {-1315, 22, 3879, 0},
            {-3488, -10, 2147, 0}, {2114, 179, -3504, 0}, {2742, 52, -3043, 0}, {1315, 22, 3879, 0},
            {3488, -10, 2147, 0}, {4077, -13, -396, 0}, {-1509, 1531, 3487, 0},
            {1509, 1531, 3487, 0}, {-2780, 2448, 1749, 0}, {-4077, -12, -394, 0},
            {2780, 2448, 1749, 0},
        } },
        .group2 = { {{195, 191, 197, 0}, 9}, {
            {-1652, 3677, 724, 0}, {-3359, 2083, -1076, 0}, {-1373, 3134, -2252, 0},
            {-1679, 2304, -2941, 0}, {1652, 3677, 724, 0}, {3359, 2083, -1076, 0},
            {1373, 3134, -2252, 0}, {1679, 2304, -2941, 0}, {0, 1908, -3625, 0},
        } },
        .group3 = { {{229, 229, 229, 0}, 10}, {
            {-2218, 3408, -494, 0}, {-3783, -749, 1380, 0}, {251, 3966, 994, 0},
            {-1373, 3134, -2252, 0}, {2218, 3408, -494, 0}, {3783, -749, 1380, 0},
            {-251, 3966, 994, 0}, {1373, 3134, -2252, 0}, {-2780, 2448, 1749, 0},
            {2780, 2448, 1749, 0},
        } },
        .group4 = { {{68, 28, 18, 0}, 2}, {
            {-2742, 53, -3042, 0}, {2742, 52, -3043, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 2823), BAG2_COPY_OUT(8, 2824), BAG2_COPY_OUT(25, 2841),
            BAG2_COPY_OUT(4, 2820), BAG2_COPY_OUT(13, 2829), BAG2_COPY_OUT(21, 2837),
            BAG2_COPY_OUT(17, 2833), BAG2_COPY_OUT(16, 2832),
        },
        .copy_in = {
            BAG2_COPY_IN(2310, 27), BAG2_COPY_IN(2318, 28), BAG2_COPY_IN(2050, 29),
            BAG2_COPY_IN(2320, 30), BAG2_COPY_IN(2322, 31), BAG2_COPY_IN(2561, 32),
            BAG2_COPY_IN(2562, 33), BAG2_COPY_IN(2048, 34), BAG2_COPY_IN(2563, 35),
            BAG2_COPY_IN(2578, 36), BAG2_COPY_IN(2049, 37), BAG2_COPY_IN(2051, 38),
        },
        .prims04 = {
            {{0, 26, 10, 20}, {317, 313, 315}, {0, 0}, {{181, 118}, {99, 119}, {153, 94}}, 0x00, 3},
            {{0, 5, 6, 19}, {334, 335, 340}, {0, 0}, {{155, 97}, {159, 108}, {142, 110}}, 0x00, 3},
            {{0, 36, 10, 9}, {293, 346, 345}, {0, 0}, {{137, 95}, {189, 95}, {137, 119}}, 0x00, 3},
            {{0, 9, 12, 36}, {336, 337, 309}, {0, 0}, {{112, 95}, {110, 105}, {95, 108}}, 0x00, 3},
            {{0, 9, 26, 11}, {345, 350, 347}, {0, 0}, {{144, 119}, {141, 96}, {120, 105}}, 0x00, 3},
            {{0, 2, 24, 0}, {343, 349, 341}, {0, 0}, {{120, 105}, {141, 96}, {144, 119}}, 0x00, 3},
            {{0, 12, 9, 14}, {337, 336, 338}, {0, 0}, {{110, 105}, {112, 95}, {128, 97}}, 0x00, 3},
            {{0, 11, 14, 9}, {347, 348, 345}, {0, 0}, {{120, 105}, {128, 120}, {144, 119}}, 0x00, 3},
            {{0, 26, 9, 10}, {350, 345, 346}, {0, 0}, {{141, 96}, {144, 119}, {189, 95}}, 0x00, 3},
            {{0, 20, 10, 36}, {315, 313, 311}, {0, 0}, {{157, 119}, {97, 119}, {159, 95}}, 0x00, 3},
            {{0, 34, 33, 15}, {224, 308, 339}, {0, 0}, {{141, 119}, {123, 115}, {124, 108}}, 0x00, 3},
            {{0, 15, 33, 32}, {339, 308, 307}, {0, 0}, {{124, 108}, {123, 115}, {109, 110}}, 0x00, 3},
            {{0, 36, 12, 32}, {309, 337, 307}, {0, 0}, {{95, 108}, {110, 105}, {109, 110}}, 0x00, 3},
            {{0, 32, 12, 15}, {307, 337, 339}, {0, 0}, {{109, 110}, {110, 105}, {124, 108}}, 0x00, 3},
            {{0, 29, 19, 6}, {225, 340, 335}, {0, 0}, {{142, 119}, {142, 110}, {159, 108}}, 0x00, 3},
            {{0, 6, 3, 27}, {335, 333, 266}, {0, 0}, {{159, 108}, {173, 105}, {174, 110}}, 0x00, 3},
            {{0, 27, 3, 31}, {266, 333, 268}, {0, 0}, {{174, 110}, {173, 105}, {188, 108}}, 0x00, 3},
            {{0, 27, 28, 6}, {266, 267, 335}, {0, 0}, {{174, 110}, {160, 115}, {159, 108}}, 0x00, 3},
            {{0, 6, 28, 29}, {335, 267, 225}, {0, 0}, {{159, 108}, {160, 115}, {142, 119}}, 0x00, 3},
            {{0, 31, 1, 18}, {265, 312, 314}, {0, 0}, {{161, 115}, {99, 119}, {157, 107}}, 0x00, 3},
            {{0, 19, 29, 34}, {340, 225, 224}, {0, 0}, {{142, 110}, {142, 119}, {141, 119}}, 0x00, 3},
            {{0, 1, 0, 24}, {342, 341, 349}, {0, 0}, {{189, 95}, {144, 119}, {141, 96}}, 0x00, 3},
            {{0, 0, 5, 2}, {341, 344, 343}, {0, 0}, {{125, 101}, {144, 119}, {125, 119}}, 0x00, 3},
            {{0, 31, 3, 0}, {268, 333, 332}, {0, 0}, {{188, 108}, {173, 105}, {171, 95}}, 0x00, 3},
            {{0, 5, 0, 3}, {334, 332, 333}, {0, 0}, {{155, 97}, {171, 95}, {173, 105}}, 0x00, 3},
            {{0, 0, 1, 31}, {341, 342, 259}, {0, 0}, {{137, 119}, {189, 95}, {137, 95}}, 0x00, 3},
            {{0, 15, 19, 34}, {339, 340, 224}, {0, 0}, {{124, 108}, {142, 110}, {141, 119}}, 0x00, 3},
            {{0, 18, 1, 24}, {314, 312, 316}, {0, 0}, {{153, 94}, {99, 119}, {181, 118}}, 0x00, 3},
            {{0, 24, 30, 18}, {316, 264, 314}, {0, 0}, {{190, 119}, {120, 96}, {134, 119}}, 0x00, 3},
            {{0, 20, 35, 26}, {315, 310, 317}, {0, 0}, {{134, 119}, {120, 96}, {190, 119}}, 0x00, 3},
            {{0, 18, 30, 31}, {314, 264, 265}, {0, 0}, {{157, 107}, {170, 94}, {161, 115}}, 0x00, 3},
            {{0, 36, 35, 20}, {311, 310, 315}, {0, 0}, {{191, 101}, {191, 93}, {191, 94}}, 0x00, 3},
            {{0, 14, 15, 12}, {338, 339, 337}, {0, 0}, {{128, 97}, {124, 108}, {110, 105}}, 0x00, 3},
            {{0, 3, 6, 5}, {333, 335, 334}, {0, 0}, {{173, 105}, {159, 108}, {155, 97}}, 0x00, 3},
            {{0, 19, 15, 14}, {340, 339, 338}, {0, 0}, {{142, 110}, {124, 108}, {128, 97}}, 0x00, 3},
            {{0, 19, 14, 5}, {340, 338, 334}, {0, 0}, {{142, 110}, {128, 97}, {155, 97}}, 0x00, 3},
        },
        .prims05 = {
            {{11, 2, 5, 14}, {348, 344, 343, 347}, {{109, 96}, {108, 119}, {96, 119}, {97, 95}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 26, 21, 13}, {331, 326, 323}, {0, 0}},
            {{0, 16, 17, 23}, {324, 325, 328}, {0, 0}},
            {{0, 17, 21, 26}, {325, 326, 331}, {0, 0}},
            {{0, 24, 25, 8}, {329, 330, 321}, {0, 0}},
            {{0, 26, 23, 17}, {331, 328, 325}, {0, 0}},
            {{0, 4, 25, 24}, {319, 330, 329}, {0, 0}},
            {{0, 35, 23, 26}, {303, 328, 331}, {0, 0}},
            {{0, 37, 30, 22}, {218, 260, 327}, {0, 0}},
            {{0, 24, 22, 30}, {329, 327, 260}, {0, 0}},
            {{0, 22, 8, 7}, {327, 321, 320}, {0, 0}},
            {{0, 23, 35, 38}, {328, 303, 218}, {0, 0}},
            {{0, 8, 22, 24}, {321, 327, 329}, {0, 0}},
            {{0, 24, 2, 4}, {329, 318, 319}, {0, 0}},
            {{0, 13, 11, 26}, {323, 322, 331}, {0, 0}},
        },
        .prims07 = {
            {{11, 13, 4, 2}, {318, 319, 323, 322}},
            {{16, 23, 22, 7}, {320, 327, 328, 324}},
            {{37, 22, 23, 38}, {218, 328, 327, 218}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3673, -166}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child -1, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 157, .normal_base = 353, .group_count_a = 16, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 8,
            .prim_count = {[6] = 196, [7] = 20, [8] = 78, [9] = 2, [10] = 2},
            .bbox = {
                {-3059, -970, -2655, 0}, {3059, 7072, 4348, 0}, {-4379, -970, 2944, 0},
                {-1636, -970, -3677, 0}, {1031, -970, 5186, 0}, {-4379, 7072, 2944, 0},
            },
        },
        .vertices = {
            {-402, 7020, 2631, 0}, {-990, 6039, 4349, 0}, {-804, 4900, 4327, 0},
            {-2293, 2176, 1668, 0}, {-3060, 4576, 293, 0}, {-1166, 6839, -913, 0},
            {-523, 2779, 2780, 0}, {-742, 3329, 3276, 0}, {-345, 2869, 3234, 0},
            {-932, 3204, 2875, 0}, {-1608, 3351, 2679, 0}, {-345, 2468, 2722, 0},
            {-1484, 3267, 2550, 0}, {-2314, 3904, -2041, 0}, {-402, 3978, 3702, 0},
            {0, -877, 2523, 0}, {-608, 6893, 3553, 0}, {459, 6124, -1193, 0},
            {-2142, 2954, 1990, 0}, {-2084, 2153, 1687, 0}, {388, 1908, 2955, 0},
            {-2219, 1422, 706, 0}, {-2285, 1253, 501, 0}, {-2416, 2153, 714, 0},
            {-2268, 1947, 203, 0}, {-1545, 840, -382, 0}, {-2815, 2344, -51, 0},
            {-2009, 1439, 595, 0}, {-2556, 1391, 291, 0}, {-1773, 2362, 2033, 0},
            {-1469, 2251, 2305, 0}, {-586, -367, 2858, 0}, {-1570, 6877, 694, 0},
            {-1167, -378, 2081, 0}, {-884, -777, 1665, 0}, {-1577, 161, 740, 0},
            {-1320, 250, 535, 0}, {-824, 5216, -2656, 0}, {-2713, 5938, -398, 0},
            {-820, 2970, -2597, 0}, {-2411, 3010, -1374, 0}, {-152, 1040, 3048, 0},
            {-93, 1207, 3589, 0}, {-475, 1180, 2898, 0}, {-367, 1480, 3761, 0},
            {-231, 1896, 3472, 0}, {-552, 2311, 2674, 0}, {-194, 2546, 3198, 0},
            {-714, -713, 2982, 0}, {-646, -970, 2523, 0}, {-458, 123, 2709, 0},
            {-1014, 2249, 2669, 0}, {-1122, 1910, 2744, 0}, {-1692, 1974, 2307, 0},
            {-515, 268, 2853, 0}, {0, 268, 2942, 0}, {-702, 727, 2978, 0}, {-1105, 4405, 2995, 0},
            {-1883, 5934, 2091, 0}, {-921, 6699, 1159, 0}, {-1275, 748, 2466, 0},
            {-1777, 430, 1384, 0}, {-1814, 761, 1810, 0}, {402, 7073, 2631, 0},
            {990, 6039, 4349, 0}, {804, 4900, 4327, 0}, {2293, 2176, 1668, 0},
            {1166, 6839, -913, 0}, {523, 2779, 2780, 0}, {742, 3329, 3276, 0}, {364, 2869, 3234, 0},
            {932, 3204, 2875, 0}, {1608, 3316, 2679, 0}, {345, 2468, 2722, 0},
            {1484, 3233, 2550, 0}, {2314, 3904, -2041, 0}, {402, 3978, 3702, 0}, {0, -274, 2722, 0},
            {608, 6893, 3553, 0}, {-459, 6124, -1193, 0}, {2142, 2954, 1990, 0},
            {2084, 2153, 1687, 0}, {-388, 1908, 2955, 0}, {2219, 1422, 706, 0},
            {2285, 1253, 501, 0}, {2416, 2153, 714, 0}, {2268, 1947, 203, 0}, {1545, 840, -382, 0},
            {2815, 2344, -51, 0}, {2009, 1439, 595, 0}, {2556, 1391, 291, 0}, {1773, 2362, 2033, 0},
            {1469, 2251, 2305, 0}, {586, -367, 2858, 0}, {1570, 6877, 694, 0},
            {1167, -378, 2081, 0}, {884, -777, 1665, 0}, {1577, 161, 740, 0}, {1320, 250, 535, 0},
            {824, 5216, -2656, 0}, {2713, 5938, -398, 0}, {820, 2970, -2597, 0},
            {2411, 3010, -1374, 0}, {152, 1040, 3048, 0}, {93, 1207, 3589, 0}, {475, 1180, 2898, 0},
            {367, 1480, 3761, 0}, {231, 1896, 3472, 0}, {552, 2311, 2674, 0}, {194, 2546, 3198, 0},
            {714, -713, 2982, 0}, {646, -970, 2523, 0}, {458, 123, 2709, 0}, {1014, 2249, 2669, 0},
            {1049, 1910, 2744, 0}, {1811, 1974, 2307, 0}, {583, 268, 2853, 0}, {0, 631, 2765, 0},
            {702, 727, 2978, 0}, {1105, 4405, 2995, 0}, {1883, 5934, 2091, 0}, {921, 6699, 1159, 0},
            {1863, 4964, 1973, 0}, {1275, 748, 2466, 0}, {1777, 430, 1384, 0}, {1814, 761, 1810, 0},
            {0, 727, 3171, 0}, {0, 878, 3072, 0}, {-2866, 2785, 163, 0}, {2866, 2785, 163, 0},
            {2325, 3850, 1320, 0}, {-2325, 3850, 1331, 0}, {-1863, 4964, 1973, 0},
            {3060, 4576, 290, 0}, {-889, 770, 2587, 0}, {889, 770, 2587, 0}, {0, 4517, -2533, 0},
            {0, 123, 2709, 0}, {0, 3333, 3295, 0}, {-265, 640, 2744, 0}, {-530, 640, 2726, 0},
            {-440, 677, 2784, 0}, {-1199, 1329, 2605, 0}, {-443, 332, 3104, 0},
            {-687, 395, 3101, 0}, {-529, 497, 3114, 0}, {-704, 209, 3090, 0}, {-919, -315, 3925, 0},
            {-1183, -254, 3911, 0}, {-1027, -152, 3942, 0}, {-1081, -437, 3891, 0},
            {-1757, 4123, 2395, 0}, {-730, 675, 2753, 0}, {0, -621, 2815, 0}, {1162, 1329, 2605, 0},
            {1757, 4123, 2395, 0}, {730, 675, 2753, 0},
        },
        .group0 = { {{68, 28, 18, 0}, 62}, {
            {-816, 4013, -94, 0}, {-2695, 1079, 2890, 0}, {-2370, -1711, 2869, 0},
            {-3159, -849, 2465, 0}, {-3992, -50, 915, 0}, {751, 3692, -1606, 0},
            {-3137, -96, -2632, 0}, {-1338, -3658, 1266, 0}, {-1747, 3545, 1076, 0},
            {-1264, 3390, -1919, 0}, {-3034, -601, 2685, 0}, {-2242, -451, 3398, 0},
            {-3487, -2126, 315, 0}, {-3627, -720, 1761, 0}, {-2425, -2141, -2512, 0},
            {-3254, -2051, -1408, 0}, {-1401, -2015, -3279, 0}, {-1382, 3778, 770, 0},
            {-799, 1562, -3701, 0}, {-3309, 2221, -946, 0}, {-1302, -1165, -3705, 0},
            {-3335, -1570, -1786, 0}, {-2513, -923, 3100, 0}, {-3218, 2017, 1534, 0},
            {-244, 4088, 54, 0}, {-3632, -1861, 353, 0}, {-3205, -936, 2373, 0},
            {832, 4010, -72, 0}, {2695, 1079, 2890, 0}, {2370, -1711, 2869, 0},
            {3160, -848, 2465, 0}, {-751, 3692, -1606, 0}, {3137, -96, -2633, 0},
            {1338, -3658, 1266, 0}, {1794, 3515, 1099, 0}, {1264, 3390, -1919, 0},
            {3040, -604, 2678, 0}, {2395, -334, 3306, 0}, {3487, -2126, 315, 0},
            {1999, -2151, 2855, 0}, {3627, -718, 1763, 0}, {2102, -2374, -2592, 0},
            {3275, -2124, -1241, 0}, {4, -4005, -857, 0}, {1382, 3778, 770, 0},
            {799, 1562, -3701, 0}, {3309, 2221, -946, 0}, {1302, -1165, -3705, 0},
            {3307, -1421, -1956, 0}, {2513, -924, 3099, 0}, {3218, 2017, 1533, 0},
            {280, 4086, 66, 0}, {3537, -253, 2051, 0}, {3632, -1861, 353, 0},
            {3258, -1012, 2266, 0}, {-3898, -1205, 359, 0}, {3840, -1381, 354, 0},
            {3678, 113, 1798, 0}, {-3677, 115, 1801, 0}, {-3536, -248, 2053, 0},
            {3992, -52, 917, 0}, {0, 1934, -3611, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 90}, {
            {-1833, -1592, 3298, 0}, {-1444, -1334, 3593, 0}, {-3144, 1, 2626, 0},
            {0, -4016, 808, 0}, {-2242, -451, 3398, 0}, {2669, 1283, 2829, 0},
            {-3487, -2126, 315, 0}, {-1627, -3114, 2105, 0}, {-3627, -720, 1761, 0},
            {-2425, -2141, -2512, 0}, {-3254, -2051, -1408, 0}, {-1160, -1639, -3570, 0},
            {-1183, -2578, -2955, 0}, {-2184, -2934, -1844, 0}, {293, 1026, 3954, 0},
            {-3454, -1999, 922, 0}, {-2321, -3318, -619, 0}, {-3061, -2023, -1820, 0},
            {-3262, -1777, -1725, 0}, {-1590, -469, 3746, 0}, {-1569, -3186, 2041, 0},
            {-2461, -823, 3169, 0}, {-2912, -184, 2874, 0}, {-2690, 1762, 2537, 0},
            {-661, 538, 4006, 0}, {-2667, -517, 3065, 0}, {-1099, -740, 3876, 0},
            {-989, -3875, 887, 0}, {-821, -1689, 3640, 0}, {-1431, 489, 3807, 0},
            {-1782, 271, 3678, 0}, {-2815, 505, 2932, 0}, {-1518, -582, 3760, 0},
            {-72, -1443, 3833, 0}, {-1812, -2232, 2918, 0}, {-2513, -923, 3100, 0},
            {-2161, -519, 3441, 0}, {-3632, -1861, 353, 0}, {-3205, -936, 2373, 0},
            {1829, -1612, 3291, 0}, {1467, -1368, 3571, 0}, {3144, 1, 2626, 0},
            {2395, -334, 3306, 0}, {-2638, 1321, 2841, 0}, {3487, -2126, 315, 0},
            {1303, -3576, 1513, 0}, {3627, -718, 1763, 0}, {2102, -2374, -2592, 0},
            {3275, -2124, -1241, 0}, {1160, -1639, -3570, 0}, {1401, -2015, -3279, 0},
            {2184, -2934, -1844, 0}, {-293, 1026, 3954, 0}, {3454, -1999, 922, 0},
            {2321, -3318, -619, 0}, {3061, -2023, -1820, 0}, {3263, -1777, -1724, 0},
            {1590, -469, 3746, 0}, {1569, -3186, 2041, 0}, {2488, -788, 3157, 0},
            {2912, -184, 2874, 0}, {2690, 1762, 2537, 0}, {661, 538, 4006, 0},
            {2673, -560, 3053, 0}, {1099, -740, 3876, 0}, {989, -3875, 887, 0},
            {842, -1875, 3543, 0}, {1370, 486, 3830, 0}, {1653, 159, 3744, 0}, {2721, 666, 2988, 0},
            {1660, -548, 3704, 0}, {2176, -1670, 3042, 0}, {2513, -924, 3099, 0},
            {3537, -253, 2051, 0}, {2155, -575, 3435, 0}, {3632, -1861, 353, 0},
            {3258, -1012, 2266, 0}, {0, 1645, 3751, 0}, {0, -1877, 3641, 0}, {-2015, 635, -3509, 0},
            {1963, 389, -3574, 0}, {3678, 113, 1798, 0}, {-3677, 115, 1801, 0},
            {-3536, -248, 2053, 0}, {0, -857, 4005, 0}, {0, 281, 4086, 0}, {-2087, -557, 3480, 0},
            {-3262, 516, 2423, 0}, {1875, -497, 3607, 0}, {3265, 514, 2420, 0},
        } },
        .group2 = { {{168, 133, 99, 0}, 9}, {
            {0, -4016, 808, 0}, {293, 1026, 3954, 0}, {-1099, -740, 3876, 0}, {-989, -3875, 887, 0},
            {0, 790, 4019, 0}, {-293, 1026, 3954, 0}, {1099, -740, 3876, 0}, {989, -3875, 887, 0},
            {0, -2186, 3464, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 9}, {
            {0, -4016, 808, 0}, {293, 1026, 3954, 0}, {-1099, -740, 3876, 0}, {-989, -3875, 887, 0},
            {0, 790, 4019, 0}, {-293, 1026, 3954, 0}, {1099, -740, 3876, 0}, {989, -3875, 887, 0},
            {0, -2186, 3464, 0},
        } },
        .group4 = { {{168, 133, 99, 0}, 12}, {
            {-2461, -823, 3169, 0}, {-1518, -582, 3760, 0}, {-72, -1443, 3833, 0},
            {-1812, -2232, 2918, 0}, {-2161, -519, 3441, 0}, {164, -1885, 3633, 0},
            {-181, -3982, 944, 0}, {-2723, -638, 2992, 0}, {-636, -1748, 3649, 0},
            {303, -2894, 2882, 0}, {-93, -3921, 1179, 0}, {-1966, -2250, 2802, 0},
        } },
        .group5 = { {{127, 127, 127, 0}, 12}, {
            {-2461, -823, 3169, 0}, {-1518, -582, 3760, 0}, {-72, -1443, 3833, 0},
            {-1812, -2232, 2918, 0}, {-2161, -519, 3441, 0}, {164, -1885, 3633, 0},
            {-181, -3982, 944, 0}, {-2723, -638, 2992, 0}, {-636, -1748, 3649, 0},
            {303, -2894, 2882, 0}, {-93, -3921, 1179, 0}, {-1966, -2250, 2802, 0},
        } },
        .group6 = { {{168, 133, 99, 0}, 26}, {
            {-1941, -1930, 3048, 0}, {-1833, -1592, 3298, 0}, {-1444, -1334, 3593, 0},
            {-1547, -2563, 2796, 0}, {-1893, -2122, 2948, 0}, {-3144, 1, 2626, 0},
            {-1644, -1896, 3237, 0}, {-3034, -601, 2685, 0}, {-2242, -451, 3398, 0},
            {-2274, -592, 3355, 0}, {-2566, 544, 3146, 0}, {-661, 538, 4006, 0},
            {-2667, -517, 3065, 0}, {-1431, 489, 3807, 0}, {-1782, 271, 3678, 0},
            {-2815, 505, 2932, 0}, {-2513, -923, 3100, 0}, {1829, -1612, 3291, 0},
            {1842, -2157, 2955, 0}, {3040, -604, 2678, 0}, {2513, -924, 3099, 0},
            {3678, 113, 1798, 0}, {-3677, 115, 1801, 0}, {0, 281, 4086, 0}, {-3262, 516, 2423, 0},
            {3265, 514, 2420, 0},
        } },
        .group7 = { {{127, 127, 127, 0}, 26}, {
            {-1941, -1930, 3048, 0}, {-1833, -1592, 3298, 0}, {-1444, -1334, 3593, 0},
            {-1547, -2563, 2796, 0}, {-1893, -2122, 2948, 0}, {-3144, 1, 2626, 0},
            {-1644, -1896, 3237, 0}, {-3034, -601, 2685, 0}, {-2242, -451, 3398, 0},
            {-2274, -592, 3355, 0}, {-2566, 544, 3146, 0}, {-661, 538, 4006, 0},
            {-2667, -517, 3065, 0}, {-1431, 489, 3807, 0}, {-1782, 271, 3678, 0},
            {-2815, 505, 2932, 0}, {-2513, -923, 3100, 0}, {1829, -1612, 3291, 0},
            {1842, -2157, 2955, 0}, {3040, -604, 2678, 0}, {2513, -924, 3099, 0},
            {3678, 113, 1798, 0}, {-3677, 115, 1801, 0}, {0, 281, 4086, 0}, {-3262, 516, 2423, 0},
            {3265, 514, 2420, 0},
        } },
        .group8 = { {{168, 133, 99, 0}, 17}, {
            {1955, -1954, 3023, 0}, {1829, -1612, 3291, 0}, {1467, -1368, 3571, 0},
            {1468, -2584, 2819, 0}, {1842, -2157, 2955, 0}, {3144, 1, 2626, 0},
            {1606, -1910, 3248, 0}, {3040, -604, 2678, 0}, {2395, -334, 3306, 0},
            {2314, -391, 3357, 0}, {2499, 868, 3127, 0}, {661, 538, 4006, 0}, {2673, -560, 3053, 0},
            {1370, 486, 3830, 0}, {1653, 159, 3744, 0}, {2721, 666, 2988, 0}, {0, 281, 4086, 0},
        } },
        .group9 = { {{127, 127, 127, 0}, 17}, {
            {1955, -1954, 3023, 0}, {1829, -1612, 3291, 0}, {1467, -1368, 3571, 0},
            {1468, -2584, 2819, 0}, {1842, -2157, 2955, 0}, {3144, 1, 2626, 0},
            {1606, -1910, 3248, 0}, {3040, -604, 2678, 0}, {2395, -334, 3306, 0},
            {2314, -391, 3357, 0}, {2499, 868, 3127, 0}, {661, 538, 4006, 0}, {2673, -560, 3053, 0},
            {1370, 486, 3830, 0}, {1653, 159, 3744, 0}, {2721, 666, 2988, 0}, {0, 281, 4086, 0},
        } },
        .group10 = { {{115, 47, 3, 0}, 8}, {
            {1025, -3793, -1158, 0}, {3414, 1062, 1998, 0}, {-3228, 2519, 103, 0},
            {-522, 3625, 1835, 0}, {3487, -1874, 1051, 0}, {-3640, 1755, -671, 0},
            {45, 3360, 2342, 0}, {-1081, -3124, -2419, 0},
        } },
        .group11 = { {{206, 206, 204, 0}, 8}, {
            {3487, -1874, 1051, 0}, {-3640, 1755, -671, 0}, {45, 3360, 2342, 0},
            {319, -3612, -1906, 0}, {2495, -3202, 549, 0}, {-2733, 572, 2997, 0},
            {52, 1827, 3666, 0}, {-682, -2877, -2835, 0},
        } },
        .group12 = { {{168, 133, 99, 0}, 9}, {
            {-72, -1443, 3833, 0}, {2488, -788, 3157, 0}, {1660, -548, 3704, 0},
            {164, -1885, 3633, 0}, {2176, -1670, 3042, 0}, {2155, -575, 3435, 0},
            {-181, -3982, 944, 0}, {2700, -453, 3046, 0}, {2032, -2109, 2864, 0},
        } },
        .group13 = { {{127, 127, 127, 0}, 9}, {
            {-72, -1443, 3833, 0}, {2488, -788, 3157, 0}, {1660, -548, 3704, 0},
            {164, -1885, 3633, 0}, {2176, -1670, 3042, 0}, {2155, -575, 3435, 0},
            {-181, -3982, 944, 0}, {2700, -453, 3046, 0}, {2032, -2109, 2864, 0},
        } },
        .group14 = { {{168, 133, 99, 0}, 6}, {
            {293, 1026, 3954, 0}, {-821, -1689, 3640, 0}, {0, 790, 4019, 0}, {-293, 1026, 3954, 0},
            {842, -1875, 3543, 0}, {0, -857, 4005, 0},
        } },
        .group15 = { {{127, 127, 127, 0}, 6}, {
            {293, 1026, 3954, 0}, {-821, -1689, 3640, 0}, {0, 790, 4019, 0}, {-293, 1026, 3954, 0},
            {842, -1875, 3543, 0}, {0, -857, 4005, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(2820, 157), BAG2_COPY_IN(2837, 158), BAG2_COPY_IN(2823, 159),
            BAG2_COPY_IN(2824, 160), BAG2_COPY_IN(2829, 161), BAG2_COPY_IN(2841, 162),
            BAG2_COPY_IN(2832, 163), BAG2_COPY_IN(2833, 164),
        },
        .prims06 = {
            {{0, 79, 59, 5}, {388, 377, 358}, {0, 0}},
            {{0, 136, 37, 39}, {414, 371, 373}, {0, 0}},
            {{0, 42, 104, 127}, {435, 473, 493}, {0, 0}},
            {{0, 159, 49, 15}, {320, 442, 418}, {0, 0}},
            {{0, 120, 94, 100}, {403, 397, 399}, {0, 0}},
            {{0, 58, 4, 38}, {376, 357, 372}, {0, 0}},
            {{0, 39, 40, 25}, {373, 374, 368}, {0, 0}},
            {{0, 87, 102, 101}, {395, 401, 400}, {0, 0}},
            {{0, 136, 79, 5}, {414, 388, 358}, {0, 0}},
            {{0, 50, 54, 55}, {443, 447, 448}, {0, 0}},
            {{0, 125, 95, 123}, {491, 468, 489}, {0, 0}},
            {{0, 67, 17, 136}, {384, 362, 414}, {0, 0}},
            {{0, 151, 132, 57}, {502, 498, 450}, {0, 0}},
            {{0, 5, 37, 136}, {358, 371, 414}, {0, 0}},
            {{0, 67, 121, 17}, {384, 404, 362}, {0, 0}},
            {{0, 79, 136, 17}, {388, 414, 362}, {0, 0}},
            {{0, 136, 99, 67}, {414, 398, 384}, {0, 0}},
            {{0, 130, 122, 133}, {410, 405, 413}, {0, 0}},
            {{0, 58, 132, 4}, {376, 412, 357}, {0, 0}},
            {{0, 122, 65, 64}, {405, 382, 381}, {0, 0}},
            {{0, 1, 2, 132}, {354, 355, 412}, {0, 0}},
            {{0, 36, 162, 25}, {433, 330, 425}, {0, 0}},
            {{0, 87, 158, 98}, {463, 326, 471}, {0, 0}},
            {{0, 58, 59, 16}, {376, 377, 361}, {0, 0}},
            {{0, 59, 58, 32}, {377, 376, 370}, {0, 0}},
            {{0, 132, 58, 1}, {412, 376, 354}, {0, 0}},
            {{0, 59, 0, 16}, {377, 353, 361}, {0, 0}},
            {{0, 13, 38, 4}, {359, 372, 357}, {0, 0}},
            {{0, 2, 14, 57}, {355, 360, 375}, {0, 0}},
            {{0, 19, 3, 18}, {364, 356, 363}, {0, 0}},
            {{0, 21, 22, 23}, {421, 422, 423}, {0, 0}},
            {{0, 21, 23, 3}, {365, 366, 356}, {0, 0}},
            {{0, 40, 4, 128}, {374, 357, 408}, {0, 0}},
            {{0, 24, 25, 40}, {367, 368, 374}, {0, 0}},
            {{0, 23, 128, 4}, {366, 408, 357}, {0, 0}},
            {{0, 24, 128, 26}, {424, 494, 426}, {0, 0}},
            {{0, 23, 26, 128}, {423, 426, 494}, {0, 0}},
            {{0, 24, 26, 27}, {424, 426, 427}, {0, 0}},
            {{0, 22, 27, 28}, {422, 427, 428}, {0, 0}},
            {{0, 28, 27, 26}, {428, 427, 426}, {0, 0}},
            {{0, 28, 26, 23}, {428, 426, 423}, {0, 0}},
            {{0, 22, 28, 23}, {422, 428, 423}, {0, 0}},
            {{0, 25, 162, 157}, {425, 330, 319}, {0, 0}},
            {{0, 27, 22, 21}, {427, 422, 421}, {0, 0}},
            {{0, 33, 34, 35}, {430, 431, 432}, {0, 0}},
            {{0, 33, 35, 61}, {430, 432, 452}, {0, 0}},
            {{0, 36, 160, 162}, {433, 321, 330}, {0, 0}},
            {{0, 25, 27, 36}, {425, 427, 433}, {0, 0}},
            {{0, 160, 36, 35}, {321, 433, 432}, {0, 0}},
            {{0, 160, 35, 34}, {321, 432, 431}, {0, 0}},
            {{0, 36, 27, 35}, {433, 427, 432}, {0, 0}},
            {{0, 35, 27, 21}, {432, 427, 421}, {0, 0}},
            {{0, 24, 27, 25}, {367, 369, 368}, {0, 0}},
            {{0, 38, 32, 58}, {372, 370, 376}, {0, 0}},
            {{0, 59, 32, 5}, {377, 370, 358}, {0, 0}},
            {{0, 32, 38, 5}, {370, 372, 358}, {0, 0}},
            {{0, 41, 42, 127}, {434, 435, 493}, {0, 0}},
            {{0, 42, 41, 43}, {435, 434, 436}, {0, 0}},
            {{0, 42, 43, 44}, {435, 436, 437}, {0, 0}},
            {{0, 82, 45, 44}, {458, 438, 437}, {0, 0}},
            {{0, 33, 60, 48}, {430, 451, 441}, {0, 0}},
            {{0, 31, 48, 60}, {429, 441, 451}, {0, 0}},
            {{0, 48, 49, 33}, {441, 442, 430}, {0, 0}},
            {{0, 60, 62, 53}, {451, 453, 446}, {0, 0}},
            {{0, 126, 41, 127}, {492, 434, 493}, {0, 0}},
            {{0, 43, 41, 56}, {436, 434, 449}, {0, 0}},
            {{0, 56, 41, 126}, {449, 434, 492}, {0, 0}},
            {{0, 101, 99, 136}, {400, 398, 414}, {0, 0}},
            {{0, 159, 34, 49}, {320, 431, 442}, {0, 0}},
            {{0, 49, 34, 33}, {442, 431, 430}, {0, 0}},
            {{0, 34, 159, 160}, {431, 320, 321}, {0, 0}},
            {{0, 40, 39, 13}, {374, 373, 359}, {0, 0}},
            {{0, 39, 37, 13}, {373, 371, 359}, {0, 0}},
            {{0, 5, 38, 37}, {358, 372, 371}, {0, 0}},
            {{0, 37, 38, 13}, {371, 372, 359}, {0, 0}},
            {{0, 39, 101, 136}, {373, 400, 414}, {0, 0}},
            {{0, 81, 125, 115}, {457, 491, 484}, {0, 0}},
            {{0, 65, 122, 119}, {382, 405, 402}, {0, 0}},
            {{0, 75, 102, 133}, {385, 401, 413}, {0, 0}},
            {{0, 78, 120, 64}, {387, 403, 381}, {0, 0}},
            {{0, 83, 97, 124}, {459, 470, 490}, {0, 0}},
            {{0, 131, 4, 132}, {411, 357, 412}, {0, 0}},
            {{0, 75, 100, 99}, {385, 399, 398}, {0, 0}},
            {{0, 99, 100, 67}, {398, 399, 384}, {0, 0}},
            {{0, 129, 102, 87}, {409, 401, 395}, {0, 0}},
            {{0, 75, 99, 101}, {385, 398, 400}, {0, 0}},
            {{0, 75, 101, 102}, {385, 400, 401}, {0, 0}},
            {{0, 129, 133, 102}, {409, 413, 401}, {0, 0}},
            {{0, 164, 163, 96}, {325, 324, 469}, {0, 0}},
            {{0, 20, 108, 113}, {420, 477, 482}, {0, 0}},
            {{0, 73, 108, 20}, {456, 477, 420}, {0, 0}},
            {{0, 95, 96, 111}, {468, 469, 480}, {0, 0}},
            {{0, 111, 96, 163}, {480, 469, 324}, {0, 0}},
            {{0, 126, 103, 118}, {492, 472, 486}, {0, 0}},
            {{0, 118, 103, 105}, {486, 472, 474}, {0, 0}},
            {{0, 127, 103, 126}, {493, 472, 492}, {0, 0}},
            {{0, 154, 114, 115}, {503, 483, 484}, {0, 0}},
            {{0, 105, 20, 114}, {474, 420, 483}, {0, 0}},
            {{0, 95, 111, 110}, {468, 480, 479}, {0, 0}},
            {{0, 93, 112, 123}, {467, 481, 489}, {0, 0}},
            {{0, 110, 123, 95}, {479, 489, 468}, {0, 0}},
            {{0, 106, 107, 20}, {475, 476, 420}, {0, 0}},
            {{0, 106, 105, 104}, {475, 474, 473}, {0, 0}},
            {{0, 105, 103, 104}, {474, 472, 473}, {0, 0}},
            {{0, 127, 104, 103}, {493, 473, 472}, {0, 0}},
            {{0, 67, 100, 94}, {384, 399, 397}, {0, 0}},
            {{0, 67, 94, 121}, {384, 397, 404}, {0, 0}},
            {{0, 120, 121, 94}, {403, 404, 397}, {0, 0}},
            {{0, 87, 89, 86}, {395, 396, 394}, {0, 0}},
            {{0, 83, 89, 97}, {459, 465, 470}, {0, 0}},
            {{0, 97, 89, 98}, {470, 465, 471}, {0, 0}},
            {{0, 96, 97, 164}, {469, 470, 325}, {0, 0}},
            {{0, 97, 98, 164}, {470, 471, 325}, {0, 0}},
            {{0, 98, 89, 87}, {471, 465, 463}, {0, 0}},
            {{0, 158, 164, 98}, {326, 325, 471}, {0, 0}},
            {{0, 124, 97, 95}, {490, 470, 468}, {0, 0}},
            {{0, 97, 96, 95}, {470, 469, 468}, {0, 0}},
            {{0, 83, 84, 89}, {391, 392, 396}, {0, 0}},
            {{0, 161, 158, 87}, {323, 326, 463}, {0, 0}},
            {{0, 85, 90, 84}, {461, 466, 460}, {0, 0}},
            {{0, 85, 88, 90}, {461, 464, 466}, {0, 0}},
            {{0, 88, 89, 90}, {464, 465, 466}, {0, 0}},
            {{0, 90, 89, 84}, {466, 465, 460}, {0, 0}},
            {{0, 89, 88, 86}, {465, 464, 462}, {0, 0}},
            {{0, 129, 88, 85}, {495, 464, 461}, {0, 0}},
            {{0, 88, 129, 86}, {464, 495, 462}, {0, 0}},
            {{0, 133, 129, 85}, {413, 409, 393}, {0, 0}},
            {{0, 125, 123, 115}, {491, 489, 484}, {0, 0}},
            {{0, 129, 87, 86}, {409, 395, 394}, {0, 0}},
            {{0, 66, 85, 83}, {383, 393, 391}, {0, 0}},
            {{0, 85, 84, 83}, {461, 460, 459}, {0, 0}},
            {{0, 128, 24, 40}, {408, 367, 374}, {0, 0}},
            {{0, 80, 66, 81}, {389, 383, 390}, {0, 0}},
            {{0, 119, 76, 65}, {402, 386, 382}, {0, 0}},
            {{0, 133, 100, 75}, {413, 399, 385}, {0, 0}},
            {{0, 78, 63, 121}, {387, 380, 404}, {0, 0}},
            {{0, 64, 120, 122}, {381, 403, 405}, {0, 0}},
            {{0, 78, 121, 120}, {387, 404, 403}, {0, 0}},
            {{0, 125, 81, 66}, {407, 390, 383}, {0, 0}},
            {{0, 60, 33, 62}, {451, 430, 453}, {0, 0}},
            {{0, 33, 61, 62}, {430, 452, 453}, {0, 0}},
            {{0, 3, 19, 62}, {356, 364, 379}, {0, 0}},
            {{0, 57, 132, 2}, {375, 412, 355}, {0, 0}},
            {{0, 4, 40, 13}, {357, 374, 359}, {0, 0}},
            {{0, 16, 1, 58}, {361, 354, 376}, {0, 0}},
            {{0, 61, 35, 21}, {452, 432, 421}, {0, 0}},
            {{0, 125, 124, 95}, {491, 490, 468}, {0, 0}},
            {{0, 100, 133, 120}, {399, 413, 403}, {0, 0}},
            {{0, 155, 122, 130}, {504, 488, 496}, {0, 0}},
            {{0, 82, 52, 51}, {458, 445, 444}, {0, 0}},
            {{0, 82, 46, 11}, {458, 439, 417}, {0, 0}},
            {{0, 20, 113, 114}, {420, 482, 483}, {0, 0}},
            {{0, 45, 82, 11}, {438, 458, 417}, {0, 0}},
            {{0, 107, 109, 73}, {476, 478, 456}, {0, 0}},
            {{0, 53, 62, 19}, {446, 453, 419}, {0, 0}},
            {{0, 122, 120, 133}, {405, 403, 413}, {0, 0}},
            {{0, 119, 69, 138}, {487, 454, 500}, {0, 0}},
            {{0, 8, 138, 70}, {416, 500, 455}, {0, 0}},
            {{0, 52, 82, 43}, {445, 458, 436}, {0, 0}},
            {{0, 51, 46, 82}, {444, 439, 458}, {0, 0}},
            {{0, 53, 52, 142}, {446, 445, 501}, {0, 0}},
            {{0, 145, 144, 140}, {639, 638, 635}, {0, 0}},
            {{0, 147, 143, 146}, {645, 641, 644}, {0, 0}},
            {{0, 139, 143, 145}, {634, 637, 639}, {0, 0}},
            {{0, 141, 139, 145}, {636, 634, 639}, {0, 0}},
            {{0, 145, 140, 141}, {639, 635, 636}, {0, 0}},
            {{0, 131, 132, 151}, {497, 498, 502}, {0, 0}},
            {{0, 119, 122, 155}, {487, 488, 504}, {0, 0}},
            {{0, 55, 116, 112}, {448, 485, 481}, {0, 0}},
            {{0, 137, 50, 55}, {499, 443, 448}, {0, 0}},
            {{0, 142, 60, 53}, {501, 451, 446}, {0, 0}},
            {{0, 142, 52, 43}, {501, 445, 436}, {0, 0}},
            {{0, 115, 123, 154}, {484, 489, 503}, {0, 0}},
            {{0, 105, 114, 154}, {474, 483, 503}, {0, 0}},
            {{0, 143, 139, 54}, {637, 634, 633}, {0, 0}},
            {{0, 54, 146, 143}, {633, 640, 637}, {0, 0}},
            {{0, 105, 154, 123}, {474, 503, 489}, {0, 0}},
            {{0, 60, 142, 43}, {451, 501, 436}, {0, 0}},
            {{0, 123, 112, 116}, {489, 481, 485}, {0, 0}},
            {{0, 54, 50, 60}, {447, 443, 451}, {0, 0}},
            {{0, 60, 50, 31}, {451, 443, 429}, {0, 0}},
            {{0, 123, 110, 93}, {489, 479, 467}, {0, 0}},
            {{0, 55, 112, 137}, {448, 481, 499}, {0, 0}},
            {{0, 15, 111, 163}, {418, 480, 324}, {0, 0}},
            {{0, 163, 159, 15}, {324, 320, 418}, {0, 0}},
            {{0, 146, 150, 147}, {644, 648, 645}, {0, 0}},
            {{0, 101, 161, 87}, {400, 352, 395}, {0, 0}},
            {{0, 25, 157, 39}, {368, 351, 373}, {0, 0}},
            {{0, 130, 133, 85}, {410, 413, 393}, {0, 0}},
            {{0, 23, 4, 131}, {366, 357, 411}, {0, 0}},
            {{0, 138, 7, 57}, {500, 415, 450}, {0, 0}},
            {{0, 138, 57, 119}, {500, 450, 487}, {0, 0}},
            {{0, 20, 105, 106}, {420, 474, 475}, {0, 0}},
            {{0, 44, 43, 82}, {437, 436, 458}, {0, 0}},
            {{0, 11, 47, 45}, {417, 440, 438}, {0, 0}},
            {{0, 73, 20, 107}, {456, 420, 476}, {0, 0}},
        },
        .prims07 = {
            {{16, 78, 64, 1}, {354, 381, 387, 361}},
            {{0, 63, 78, 16}, {361, 387, 380, 353}},
            {{0, 59, 121, 63}, {380, 404, 377, 353}},
            {{2, 1, 64, 65}, {382, 381, 354, 355}},
            {{14, 2, 65, 76}, {386, 382, 355, 360}},
            {{157, 161, 101, 39}, {373, 400, 352, 351}},
            {{42, 44, 106, 104}, {473, 475, 437, 435}},
            {{45, 107, 106, 44}, {437, 475, 476, 438}},
            {{47, 109, 107, 45}, {438, 476, 478, 440}},
            {{17, 121, 59, 79}, {388, 377, 404, 362}},
            {{3, 23, 131, 18}, {363, 411, 366, 356}},
            {{66, 80, 130, 85}, {393, 410, 389, 383}},
            {{124, 125, 66, 83}, {391, 383, 407, 406}},
            {{61, 21, 3, 62}, {379, 356, 365, 378}},
            {{76, 119, 57, 14}, {360, 375, 402, 386}},
            {{109, 47, 8, 70}, {455, 416, 440, 478}},
            {{146, 54, 140, 144}, {638, 635, 633, 640}},
            {{143, 147, 149, 145}, {643, 647, 645, 641}},
            {{144, 145, 149, 148}, {646, 647, 643, 642}},
            {{146, 144, 148, 150}, {648, 646, 642, 644}},
        },
        .prims08 = {
            {{0, 77, 93, 110}, {509, 510, 511}, {518, 519, 520}, {{220, 8}, {244, 15}, {249, 44}}, 0x20, 9},
            {{0, 55, 54, 139}, {525, 524, 531}, {537, 536, 543}, {{191, 88}, {137, 88}, {172, 51}}, 0x20, 1},
            {{0, 10, 29, 18}, {551, 556, 554}, {577, 582, 580}, {{34, 37}, {21, 71}, {8, 53}}, 0x20, 0},
            {{0, 51, 52, 53}, {560, 561, 562}, {586, 587, 588}, {{54, 73}, {52, 89}, {27, 87}}, 0x20, 0},
            {{0, 19, 18, 29}, {555, 554, 556}, {581, 580, 582}, {{1, 86}, {8, 53}, {21, 71}}, 0x20, 0},
            {{0, 6, 7, 8}, {547, 548, 549}, {573, 574, 575}, {{72, 52}, {63, 27}, {82, 47}}, 0x20, 0},
            {{0, 47, 11, 6}, {559, 552, 547}, {585, 578, 573}, {{78, 68}, {86, 61}, {73, 52}}, 0x20, 0},
            {{0, 7, 6, 9}, {548, 547, 550}, {574, 573, 576}, {{63, 27}, {72, 52}, {60, 39}}, 0x20, 0},
            {{0, 7, 9, 10}, {548, 550, 551}, {574, 576, 577}, {{63, 27}, {56, 37}, {27, 33}}, 0x20, 0},
            {{0, 11, 46, 6}, {552, 558, 547}, {578, 584, 573}, {{78, 67}, {69, 73}, {72, 52}}, 0x20, 0},
            {{0, 6, 46, 51}, {547, 558, 560}, {573, 584, 586}, {{72, 52}, {69, 73}, {54, 73}}, 0x20, 0},
            {{0, 10, 9, 12}, {551, 550, 553}, {577, 576, 579}, {{27, 33}, {56, 37}, {39, 37}}, 0x20, 0},
            {{0, 12, 29, 10}, {553, 556, 551}, {579, 582, 577}, {{39, 37}, {21, 71}, {34, 37}}, 0x20, 0},
            {{0, 29, 12, 30}, {556, 553, 557}, {582, 579, 583}, {{21, 71}, {39, 37}, {34, 77}}, 0x20, 0},
            {{0, 12, 9, 51}, {553, 550, 560}, {579, 576, 586}, {{39, 37}, {56, 37}, {54, 73}}, 0x20, 0},
            {{0, 30, 12, 51}, {557, 553, 560}, {583, 579, 586}, {{34, 77}, {39, 37}, {54, 73}}, 0x20, 0},
            {{0, 51, 9, 6}, {560, 550, 547}, {586, 576, 573}, {{54, 73}, {56, 37}, {72, 52}}, 0x20, 0},
            {{0, 68, 71, 113}, {599, 602, 612}, {616, 619, 629}, {{164, 217}, {150, 198}, {147, 236}}, 0x20, 0},
            {{0, 113, 74, 92}, {612, 605, 609}, {629, 622, 626}, {{147, 236}, {126, 197}, {125, 239}}, 0x20, 0},
            {{0, 113, 71, 74}, {612, 602, 605}, {629, 619, 622}, {{147, 236}, {150, 198}, {126, 197}}, 0x20, 0},
            {{0, 92, 74, 91}, {609, 605, 608}, {626, 622, 625}, {{125, 239}, {126, 197}, {109, 237}}, 0x20, 0},
            {{0, 115, 92, 91}, {614, 609, 608}, {631, 626, 625}, {{116, 251}, {125, 238}, {110, 235}}, 0x20, 0},
            {{0, 72, 91, 74}, {603, 608, 605}, {620, 625, 622}, {{116, 196}, {109, 237}, {127, 197}}, 0x20, 0},
            {{0, 74, 71, 72}, {605, 602, 603}, {622, 619, 620}, {{127, 197}, {151, 199}, {117, 192}}, 0x20, 0},
            {{0, 113, 108, 68}, {612, 610, 599}, {629, 627, 616}, {{147, 236}, {160, 233}, {164, 217}}, 0x20, 0},
            {{0, 68, 108, 73}, {599, 610, 604}, {616, 627, 621}, {{164, 217}, {160, 233}, {167, 226}}, 0x20, 0},
            {{0, 68, 73, 109}, {599, 604, 611}, {616, 621, 628}, {{164, 216}, {167, 226}, {181, 221}}, 0x20, 0},
            {{0, 72, 71, 69}, {603, 602, 600}, {620, 619, 617}, {{117, 192}, {151, 199}, {159, 192}}, 0x20, 0},
            {{0, 71, 68, 69}, {602, 599, 600}, {619, 616, 617}, {{151, 199}, {164, 216}, {159, 192}}, 0x20, 0},
            {{0, 70, 69, 68}, {601, 600, 599}, {618, 617, 616}, {{176, 207}, {159, 192}, {164, 216}}, 0x20, 0},
            {{0, 80, 91, 72}, {606, 608, 603}, {623, 625, 620}, {{92, 209}, {107, 235}, {124, 197}}, 0x20, 0},
            {{0, 138, 69, 70}, {615, 600, 601}, {632, 617, 618}, {{187, 186}, {164, 187}, {176, 207}}, 0x20, 0},
            {{0, 151, 10, 18}, {571, 551, 554}, {597, 577, 580}, {{29, 2}, {33, 37}, {7, 53}}, 0x20, 0},
            {{0, 115, 114, 113}, {614, 613, 612}, {631, 630, 629}, {{116, 251}, {148, 251}, {146, 236}}, 0x20, 0},
            {{0, 29, 30, 53}, {556, 557, 562}, {582, 583, 588}, {{21, 71}, {34, 77}, {27, 87}}, 0x20, 0},
            {{0, 29, 53, 19}, {556, 562, 555}, {582, 588, 581}, {{21, 71}, {27, 87}, {6, 80}}, 0x20, 0},
            {{0, 91, 80, 81}, {608, 606, 607}, {625, 623, 624}, {{110, 235}, {96, 210}, {94, 246}}, 0x20, 0},
            {{0, 81, 115, 91}, {607, 614, 608}, {624, 631, 625}, {{94, 246}, {116, 251}, {110, 235}}, 0x20, 0},
            {{0, 113, 92, 115}, {612, 609, 614}, {629, 626, 631}, {{146, 236}, {125, 238}, {116, 251}}, 0x20, 0},
            {{0, 138, 8, 7}, {570, 549, 548}, {596, 575, 574}, {{96, 33}, {87, 43}, {63, 27}}, 0x20, 0},
            {{0, 53, 30, 51}, {562, 557, 560}, {588, 583, 586}, {{27, 87}, {34, 77}, {54, 73}}, 0x20, 0},
            {{0, 126, 117, 139}, {529, 528, 531}, {541, 540, 543}, {{187, 32}, {188, 51}, {172, 51}}, 0x20, 1},
            {{0, 80, 72, 155}, {566, 565, 572}, {592, 591, 598}, {{7, 53}, {33, 37}, {29, 2}}, 0x20, 0},
            {{0, 18, 131, 151}, {554, 569, 571}, {580, 595, 597}, {{7, 53}, {0, 12}, {29, 2}}, 0x20, 0},
            {{0, 155, 130, 80}, {572, 568, 566}, {598, 594, 592}, {{29, 2}, {0, 12}, {7, 53}}, 0x20, 0},
            {{0, 126, 118, 117}, {655, 653, 652}, {664, 662, 661}, {{188, 33}, {143, 40}, {188, 53}}, 0x20, 1},
            {{0, 117, 156, 116}, {652, 657, 651}, {661, 666, 660}, {{188, 53}, {142, 65}, {143, 93}}, 0x20, 1},
            {{0, 117, 118, 156}, {652, 653, 657}, {661, 662, 666}, {{188, 53}, {143, 40}, {142, 65}}, 0x20, 1},
            {{0, 105, 123, 135}, {650, 654, 656}, {659, 663, 665}, {{148, 2}, {86, 39}, {121, 35}}, 0x20, 1},
            {{0, 60, 43, 134}, {527, 523, 530}, {539, 535, 542}, {{99, 40}, {150, 0}, {130, 37}}, 0x20, 1},
            {{0, 56, 141, 140}, {526, 533, 532}, {538, 545, 544}, {{149, 25}, {158, 46}, {152, 56}}, 0x20, 1},
            {{0, 152, 56, 140}, {534, 526, 532}, {546, 538, 544}, {{144, 50}, {149, 25}, {152, 56}}, 0x20, 1},
            {{0, 152, 140, 54}, {534, 532, 524}, {546, 544, 536}, {{144, 50}, {152, 56}, {137, 88}}, 0x20, 1},
            {{0, 134, 152, 54}, {530, 534, 524}, {542, 546, 536}, {{130, 37}, {144, 50}, {137, 88}}, 0x20, 1},
            {{0, 56, 152, 134}, {526, 534, 530}, {538, 546, 542}, {{149, 25}, {144, 50}, {130, 37}}, 0x20, 1},
            {{0, 135, 156, 118}, {656, 657, 653}, {665, 666, 662}, {{121, 35}, {142, 65}, {143, 40}}, 0x20, 1},
            {{0, 135, 118, 105}, {656, 653, 650}, {665, 662, 659}, {{121, 35}, {143, 40}, {148, 2}}, 0x20, 1},
            {{0, 116, 156, 135}, {651, 657, 656}, {660, 666, 665}, {{143, 93}, {142, 65}, {121, 35}}, 0x20, 1},
            {{0, 134, 54, 60}, {530, 524, 527}, {542, 536, 539}, {{130, 37}, {137, 88}, {99, 40}}, 0x20, 1},
            {{0, 43, 56, 134}, {523, 526, 530}, {535, 538, 542}, {{150, 0}, {149, 25}, {130, 37}}, 0x20, 1},
            {{0, 123, 116, 135}, {654, 651, 656}, {663, 660, 665}, {{86, 39}, {143, 93}, {121, 35}}, 0x20, 1},
            {{0, 139, 117, 55}, {531, 528, 525}, {543, 540, 537}, {{172, 51}, {188, 51}, {191, 88}}, 0x20, 1},
            {{0, 141, 56, 126}, {533, 526, 529}, {545, 538, 541}, {{158, 46}, {149, 25}, {187, 32}}, 0x20, 1},
            {{0, 49, 48, 153}, {508, 507, 513}, {517, 516, 522}, {{192, 58}, {191, 42}, {220, 40}}, 0x20, 9},
            {{0, 31, 50, 137}, {667, 668, 672}, {673, 674, 678}, {{46, 142}, {52, 115}, {70, 108}}, 0x20, 1},
            {{0, 153, 110, 111}, {513, 511, 512}, {522, 520, 521}, {{220, 40}, {249, 44}, {247, 58}}, 0x20, 9},
            {{0, 137, 112, 93}, {672, 671, 670}, {678, 677, 676}, {{70, 108}, {90, 107}, {95, 142}}, 0x20, 1},
            {{0, 48, 31, 77}, {507, 506, 509}, {516, 515, 518}, {{191, 42}, {196, 15}, {220, 8}}, 0x20, 9},
            {{0, 153, 15, 49}, {513, 505, 508}, {522, 514, 517}, {{220, 40}, {220, 58}, {192, 58}}, 0x20, 9},
            {{0, 111, 15, 153}, {512, 505, 513}, {521, 514, 522}, {{247, 58}, {220, 58}, {220, 40}}, 0x20, 9},
            {{0, 77, 153, 48}, {509, 513, 507}, {518, 522, 516}, {{220, 8}, {220, 40}, {191, 42}}, 0x20, 9},
            {{0, 110, 153, 77}, {511, 513, 509}, {520, 522, 518}, {{249, 44}, {220, 40}, {220, 8}}, 0x20, 9},
            {{0, 137, 77, 31}, {672, 669, 667}, {678, 675, 673}, {{70, 108}, {70, 142}, {46, 142}}, 0x20, 1},
            {{0, 93, 77, 137}, {670, 669, 672}, {676, 675, 678}, {{95, 142}, {70, 142}, {70, 108}}, 0x20, 1},
            {{0, 139, 141, 126}, {531, 533, 529}, {543, 545, 541}, {{172, 51}, {158, 46}, {187, 32}}, 0x20, 1},
            {{0, 116, 55, 117}, {651, 649, 652}, {660, 658, 661}, {{143, 93}, {189, 91}, {188, 53}}, 0x20, 1},
            {{0, 6, 8, 47}, {547, 549, 559}, {573, 575, 585}, {{73, 52}, {83, 47}, {86, 61}}, 0x20, 0},
            {{0, 109, 70, 68}, {611, 601, 599}, {628, 618, 616}, {{181, 221}, {176, 207}, {164, 216}}, 0x20, 0},
        },
        .prims09 = {
            {{155, 72, 69, 119}, {567, 564, 565, 572}, {593, 590, 591, 598}, {{80, 4}, {63, 27}, {33, 36}, {29, 2}}, 0x20, 0, {0, 0}},
            {{151, 57, 7, 10}, {551, 548, 563, 571}, {577, 574, 589, 597}, {{33, 36}, {63, 27}, {80, 4}, {29, 2}}, 0x20, 0, {0, 0}},
        },
        .prims10 = {
            {{0, 147, 148, 149}, {127, 127, 127, 0}, {{54, 149}, {47, 141}, {54, 141}}, 0x00, 2},
            {{0, 148, 147, 150}, {127, 127, 127, 0}, {{47, 141}, {54, 149}, {46, 150}}, 0x00, 2},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 921, 366}, 0},
    },
    /* node 13: type 1, parent 10, next sibling -1, first child 14, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 679, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 47, [7] = 1},
            .bbox = {
                {-794, -7590, -1661, 0}, {2718, 1965, 2483, 0}, {-1043, -7590, -1383, 0},
                {2552, -7590, -1737, 0}, {-658, -7590, 2525, 0}, {-1043, 1965, -1383, 0},
            },
        },
        .vertices = {
            {1696, 916, 1199, 0}, {1445, 618, -1382, 0}, {1118, 387, 1930, 0},
            {728, -1367, -1438, 0}, {1809, -1025, -1661, 0}, {2314, -7587, -50, 0},
            {931, -6979, -1260, 0}, {1817, -6977, -1062, 0}, {2205, -207, -1493, 0},
            {2718, -633, -50, 0}, {2186, -916, 1790, 0}, {2420, -3683, -50, 0},
            {2158, -2726, -1133, 0}, {1934, -3199, 1203, 0}, {1051, -2182, 1600, 0},
            {1884, 976, -161, 0}, {1653, 927, -1070, 0}, {545, -1251, 1784, 0},
            {1203, -1208, 2120, 0}, {-76, -1340, 312, 0}, {429, -7591, 211, 0},
            {1028, -5972, 1397, 0}, {1854, -6148, 1113, 0}, {455, -6215, 890, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 24}, {
            {2348, 2883, 1718, 0}, {419, 1037, -3940, 0}, {874, 1382, 3756, 0},
            {-1514, 26, -3806, 0}, {345, -163, -4078, 0}, {4092, -111, -131, 0},
            {-1968, -185, -3587, 0}, {2605, -185, -3155, 0}, {2725, 912, -2919, 0},
            {3985, 920, -224, 0}, {3041, 217, 2735, 0}, {4073, -352, 245, 0},
            {2797, -566, -2939, 0}, {2255, -947, 3286, 0}, {-1863, -1114, 3473, 0},
            {2706, 3070, -167, 0}, {2280, 2890, -1797, 0}, {475, -1133, 3907, 0},
            {-291, -807, 4005, 0}, {-3023, 2444, 1292, 0}, {-4011, -275, -783, 0},
            {-741, -196, 4024, 0}, {3227, -158, 2518, 0}, {-3386, -175, 2298, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(21, 3349), BAG2_COPY_OUT(23, 3351), BAG2_COPY_OUT(20, 3348),
            BAG2_COPY_OUT(6, 3334), BAG2_COPY_OUT(7, 3335), BAG2_COPY_OUT(5, 3333),
            BAG2_COPY_OUT(22, 3350),
        },
        .copy_in = {
            BAG2_COPY_IN(2564, 24), BAG2_COPY_IN(2565, 25), BAG2_COPY_IN(2571, 26),
            BAG2_COPY_IN(2572, 27), BAG2_COPY_IN(2573, 28), BAG2_COPY_IN(2574, 29),
            BAG2_COPY_IN(2575, 30), BAG2_COPY_IN(2576, 31),
        },
        .prims06 = {
            {{0, 17, 31, 2}, {696, 291, 681}, {0, 0}},
            {{0, 19, 3, 27}, {698, 682, 279}, {0, 0}},
            {{0, 12, 11, 9}, {691, 690, 688}, {0, 0}},
            {{0, 10, 9, 11}, {689, 688, 690}, {0, 0}},
            {{0, 2, 0, 10}, {681, 679, 689}, {0, 0}},
            {{0, 9, 10, 0}, {688, 689, 679}, {0, 0}},
            {{0, 18, 10, 13}, {697, 689, 692}, {0, 0}},
            {{0, 0, 29, 26}, {679, 290, 278}, {0, 0}},
            {{0, 14, 21, 23}, {693, 700, 702}, {0, 0}},
            {{0, 13, 14, 18}, {692, 693, 697}, {0, 0}},
            {{0, 4, 8, 1}, {683, 687, 680}, {0, 0}},
            {{0, 4, 3, 12}, {683, 682, 691}, {0, 0}},
            {{0, 25, 24, 17}, {273, 272, 696}, {0, 0}},
            {{0, 27, 25, 19}, {279, 273, 698}, {0, 0}},
            {{0, 20, 19, 23}, {699, 698, 702}, {0, 0}},
            {{0, 11, 5, 22}, {690, 684, 701}, {0, 0}},
            {{0, 0, 15, 9}, {679, 694, 688}, {0, 0}},
            {{0, 10, 18, 2}, {689, 697, 681}, {0, 0}},
            {{0, 16, 8, 9}, {695, 687, 688}, {0, 0}},
            {{0, 2, 18, 17}, {681, 697, 696}, {0, 0}},
            {{0, 14, 19, 17}, {693, 698, 696}, {0, 0}},
            {{0, 29, 0, 2}, {290, 679, 681}, {0, 0}},
            {{0, 1, 3, 4}, {680, 682, 683}, {0, 0}},
            {{0, 11, 13, 10}, {690, 692, 689}, {0, 0}},
            {{0, 17, 24, 31}, {696, 272, 291}, {0, 0}},
            {{0, 7, 5, 11}, {686, 684, 690}, {0, 0}},
            {{0, 7, 12, 3}, {686, 691, 682}, {0, 0}},
            {{0, 20, 6, 3}, {699, 685, 682}, {0, 0}},
            {{0, 22, 13, 11}, {701, 692, 690}, {0, 0}},
            {{0, 3, 19, 20}, {682, 698, 699}, {0, 0}},
            {{0, 8, 16, 1}, {687, 695, 680}, {0, 0}},
            {{0, 17, 18, 14}, {696, 697, 693}, {0, 0}},
            {{0, 1, 28, 30}, {680, 280, 282}, {0, 0}},
            {{0, 16, 28, 1}, {695, 280, 680}, {0, 0}},
            {{0, 9, 8, 12}, {688, 687, 691}, {0, 0}},
            {{0, 17, 19, 25}, {696, 698, 273}, {0, 0}},
            {{0, 11, 12, 7}, {690, 691, 686}, {0, 0}},
            {{0, 26, 28, 16}, {278, 280, 695}, {0, 0}},
            {{0, 31, 29, 2}, {291, 290, 681}, {0, 0}},
            {{0, 30, 3, 1}, {282, 682, 680}, {0, 0}},
            {{0, 3, 6, 7}, {682, 685, 686}, {0, 0}},
            {{0, 30, 27, 3}, {282, 279, 682}, {0, 0}},
            {{0, 12, 8, 4}, {691, 687, 683}, {0, 0}},
            {{0, 23, 19, 14}, {702, 698, 693}, {0, 0}},
            {{0, 26, 15, 0}, {278, 694, 679}, {0, 0}},
            {{0, 16, 15, 26}, {695, 694, 278}, {0, 0}},
            {{0, 9, 15, 16}, {688, 694, 695}, {0, 0}},
        },
        .prims07 = {
            {{22, 21, 14, 13}, {692, 693, 700, 701}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3581, 1298, -638}, 0},
    },
    /* node 14: type 1, parent 13, next sibling -1, first child 15, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 703, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 27, [7] = 9, [8] = 2},
            .bbox = {
                {-1370, -6717, -1713, 0}, {1294, 1648, 1709, 0}, {-1370, -6717, -1713, 0},
                {1294, -6717, -1713, 0}, {-1370, -6717, 1709, 0}, {-1370, 1648, -1713, 0},
            },
        },
        .vertices = {
            {470, -18, -1037, 0}, {-479, -19, -1235, 0}, {374, -470, 1023, 0},
            {1133, -2005, -159, 0}, {507, -1710, -1278, 0}, {-1123, -2009, 34, 0},
            {-600, -1711, -1425, 0}, {582, -2254, 1213, 0}, {1295, -6699, -143, 0},
            {768, -6700, -1713, 0}, {-844, -6703, 1709, 0}, {-1371, -6704, -143, 0},
            {-844, -6703, -1713, 0}, {683, -6700, 1709, 0}, {-782, -2256, 1150, 0},
            {-396, -1134, 966, 0}, {-810, -528, 964, 0}, {-909, -6717, -36, 0},
            {-545, -6716, 1288, 0}, {485, -6714, 1288, 0}, {849, -6714, -36, 0},
            {485, -6714, -1199, 0}, {-545, -6716, -1199, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 23}, {
            {2532, 263, -3209, 0}, {-2053, 266, -3534, 0}, {1874, -25, 3642, 0},
            {4061, 312, -433, 0}, {2716, 457, -3032, 0}, {-4083, 255, 205, 0},
            {-2206, 467, -3419, 0}, {2132, 514, 3460, 0}, {3416, -2216, 442, 0},
            {2117, -1839, -2986, 0}, {-2312, -1506, 3027, 0}, {-3014, -2772, -73, 0},
            {-1765, -2752, -2467, 0}, {1820, -2695, 2490, 0}, {-2437, 444, 3262, 0},
            {-170, 60, 4092, 0}, {-2693, -112, 3084, 0}, {-121, -4094, 0, 0}, {-60, -4095, 89, 0},
            {87, -4094, 93, 0}, {149, -4093, 4, 0}, {71, -4095, -77, 0}, {-52, -4095, -76, 0},
        } },
        .group1 = { {{229, 229, 229, 0}, 4}, {
            {4061, 312, -433, 0}, {2716, 457, -3032, 0}, {3416, -2216, 442, 0},
            {2117, -1839, -2986, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {4061, 312, -433, 0}, {2716, 457, -3032, 0}, {3416, -2216, 442, 0},
            {2117, -1839, -2986, 0}, {-121, -4094, 0, 0}, {-60, -4095, 89, 0}, {87, -4094, 93, 0},
            {149, -4093, 4, 0}, {71, -4095, -77, 0}, {-52, -4095, -76, 0},
        } },
        .group3 = { {{178, 178, 178, 0}, 6}, {
            {-121, -4094, 0, 0}, {-60, -4095, 89, 0}, {87, -4094, 93, 0}, {149, -4093, 4, 0},
            {71, -4095, -77, 0}, {-52, -4095, -76, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(18, 3602), BAG2_COPY_OUT(17, 3601), BAG2_COPY_OUT(22, 3606),
            BAG2_COPY_OUT(21, 3605), BAG2_COPY_OUT(20, 3604), BAG2_COPY_OUT(19, 3603),
        },
        .copy_in = {
            BAG2_COPY_IN(3333, 23), BAG2_COPY_IN(3334, 24), BAG2_COPY_IN(3335, 25),
            BAG2_COPY_IN(3348, 26), BAG2_COPY_IN(3349, 27), BAG2_COPY_IN(3350, 28),
            BAG2_COPY_IN(3351, 29),
        },
        .prims06 = {
            {{0, 27, 28, 2}, {700, 701, 705}, {0, 0}},
            {{0, 27, 15, 16}, {700, 718, 719}, {0, 0}},
            {{0, 23, 2, 28}, {684, 705, 701}, {0, 0}},
            {{0, 16, 29, 27}, {719, 702, 700}, {0, 0}},
            {{0, 2, 15, 27}, {705, 718, 700}, {0, 0}},
            {{0, 7, 14, 15}, {710, 717, 718}, {0, 0}},
            {{0, 26, 5, 6}, {699, 708, 709}, {0, 0}},
            {{0, 10, 11, 5}, {713, 714, 708}, {0, 0}},
            {{0, 23, 0, 4}, {684, 703, 707}, {0, 0}},
            {{0, 10, 14, 7}, {713, 717, 710}, {0, 0}},
            {{0, 8, 13, 7}, {711, 716, 710}, {0, 0}},
            {{0, 9, 4, 6}, {712, 707, 709}, {0, 0}},
            {{0, 6, 1, 26}, {709, 704, 699}, {0, 0}},
            {{0, 4, 3, 23}, {707, 706, 684}, {0, 0}},
            {{0, 26, 1, 24}, {699, 704, 685}, {0, 0}},
            {{0, 5, 14, 10}, {708, 717, 713}, {0, 0}},
            {{0, 7, 3, 8}, {710, 706, 711}, {0, 0}},
            {{0, 25, 0, 23}, {686, 703, 684}, {0, 0}},
            {{0, 23, 3, 7}, {684, 706, 710}, {0, 0}},
            {{0, 7, 13, 10}, {710, 716, 713}, {0, 0}},
            {{0, 15, 2, 7}, {718, 705, 710}, {0, 0}},
            {{0, 6, 12, 9}, {709, 715, 712}, {0, 0}},
            {{0, 14, 5, 26}, {717, 708, 699}, {0, 0}},
            {{0, 14, 26, 16}, {717, 699, 719}, {0, 0}},
            {{0, 7, 2, 23}, {710, 705, 684}, {0, 0}},
            {{0, 16, 15, 14}, {719, 718, 717}, {0, 0}},
            {{0, 29, 16, 26}, {702, 719, 699}, {0, 0}},
        },
        .prims07 = {
            {{5, 11, 12, 6}, {709, 715, 714, 708}},
            {{1, 6, 4, 0}, {703, 707, 709, 704}},
            {{25, 24, 1, 0}, {703, 704, 685, 686}},
            {{19, 18, 10, 13}, {716, 713, 721, 722}},
            {{22, 21, 9, 12}, {715, 712, 724, 725}},
            {{18, 17, 11, 10}, {713, 714, 720, 721}},
            {{21, 20, 8, 9}, {712, 711, 723, 724}},
            {{22, 12, 11, 17}, {720, 714, 715, 725}},
            {{19, 13, 8, 20}, {723, 711, 716, 722}},
        },
        .prims08 = {
            {{0, 9, 8, 3}, {729, 728, 726}, {733, 732, 730}, {{195, 190}, {215, 190}, {215, 132}}, 0x20, 8},
            {{0, 3, 4, 9}, {726, 727, 729}, {730, 731, 733}, {{215, 132}, {195, 132}, {195, 190}}, 0x20, 8},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1401, -7620, 0}, 0},
    },
    /* node 15: type 1, parent 14, next sibling -1, first child -1, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 70, .normal_base = 746, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 18, [5] = 12, [6] = 22, [7] = 31},
            .bbox = {
                {-1312, -6280, -1654, 0}, {1547, 61, 2250, 0}, {-1354, -6280, -1631, 0},
                {1504, -6280, -1701, 0}, {-1258, -6280, 2264, 0}, {-1354, 61, -1631, 0},
            },
        },
        .vertices = {
            {974, -566, -1210, 0}, {1546, -565, 30, 0}, {-781, -569, -1274, 0}, {793, -775, 9, 0},
            {523, -775, -1211, 0}, {523, -775, 986, 0}, {976, -3179, -88, 0},
            {705, -3039, -1415, 0}, {151, -2870, -1593, 0}, {778, -4541, -88, 0},
            {507, -4168, -1451, 0}, {78, -3878, -1593, 0}, {560, -4433, 1266, 0},
            {78, -4143, 1372, 0}, {402, -5654, -69, 0}, {316, -5187, -1293, 0},
            {-132, -5004, -1453, 0}, {316, -5427, 1150, 0}, {-131, -5245, 1255, 0},
            {-407, -2065, -1655, 0}, {151, -3036, 1336, 0}, {773, -3039, 1188, 0},
            {-901, -2212, 758, 0}, {-663, -3162, 2250, 0}, {-1209, -2473, 1993, 0},
            {-564, -768, 127, 0}, {-938, -2993, 1454, 0}, {-952, -4297, 2232, 0},
            {-1246, -4310, 2127, 0}, {-1010, -3879, 1710, 0}, {-294, -1991, 1938, 0},
            {-747, -3983, 1829, 0}, {-337, -2944, 1565, 0}, {-468, -775, -1332, 0},
            {-50, -5437, -99, 0}, {342, -2447, 90, 0}, {16, -6281, -69, 0}, {-70, -5813, -1181, 0},
            {-517, -5630, -1326, 0}, {-69, -6053, 1022, 0}, {-517, -5871, 1117, 0},
            {-435, -6063, -99, 0}, {-859, -778, 1432, 0}, {-910, -569, 1395, 0},
            {-1305, -570, 66, 0}, {770, -356, -36, 0}, {-451, -360, -1239, 0}, {508, -357, 974, 0},
            {-512, -360, -36, 0}, {-729, -360, 1284, 0}, {508, -357, -1173, 0}, {546, -566, 969, 0},
            {-799, -569, 1376, 0}, {-553, -570, -36, 0}, {809, -565, -36, 0}, {546, -566, -1158, 0},
            {-521, -569, -1289, 0}, {1547, -730, 30, 0}, {988, -731, -1229, 0},
            {-1313, -735, 66, 0}, {-794, -734, -1293, 0}, {934, -731, 1445, 0},
            {-913, -734, 1394, 0}, {932, -566, 1447, 0}, {1324, -362, -46, 0},
            {-769, -366, -1568, 0}, {790, -363, -1568, 0}, {-1230, -367, -46, 0},
            {790, -363, 1626, 0}, {-769, -366, 1626, 0},
        },
        .group0 = { {{189, 127, 0, 0}, 18}, {
            {182, 592, -5051, 0}, {-4732, 405, -1828, 0}, {4626, 333, -2094, 0},
            {338, -5076, 122, 0}, {-491, -5065, 3, 0}, {-143, -55, 5087, 0}, {-4874, 146, 1458, 0},
            {4670, 23, 2023, 0}, {336, 675, -5033, 0}, {-352, -5076, -66, 0}, {371, -5074, -121, 0},
            {125, -4999, 944, 0}, {0, 5089, 3, 0}, {1, 5089, -3, 0}, {-6, 5089, -59, 0},
            {-1, 5089, 3, 0}, {-2, 5089, -3, 0}, {-8, 5089, 7, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 52}, {
            {4066, 402, 295, 0}, {1727, 691, -3649, 0}, {2817, 1112, 2758, 0},
            {4092, -139, -111, 0}, {3025, 42, -2762, 0}, {-2571, -795, -3088, 0},
            {3998, -882, -127, 0}, {2901, -735, -2797, 0}, {-2604, 29, -3161, 0},
            {2875, -686, 2835, 0}, {-2728, 147, 3052, 0}, {3725, -1694, -180, 0},
            {2577, -1497, -2810, 0}, {-2716, 404, -3040, 0}, {2548, -1533, 2817, 0},
            {-2746, 483, 3000, 0}, {-3353, -1024, -2118, 0}, {-333, -2868, 2906, 0},
            {3207, -164, 2543, 0}, {-3259, -1015, -2263, 0}, {1925, -78, 3615, 0},
            {-4021, 396, 671, 0}, {-3499, -1951, -851, 0}, {-2019, -2763, -2251, 0},
            {2461, -2903, 1514, 0}, {-1842, -3086, -1965, 0}, {-1045, -1763, -3546, 0},
            {1801, -27, 3679, 0}, {1842, -2746, -2417, 0}, {2933, -2467, 1444, 0},
            {-1964, -1578, -3230, 0}, {-3838, 1426, 123, 0}, {-3792, -1309, -829, 0},
            {1246, -3883, -387, 0}, {1155, -2935, -2613, 0}, {-2254, -1948, -2811, 0},
            {1017, -3192, 2357, 0}, {-2533, -1940, 2568, 0}, {-3902, -1237, -142, 0},
            {-1625, 1894, 3248, 0}, {4032, 722, 53, 0}, {-2564, 997, -3035, 0},
            {2861, 821, 2814, 0}, {-3955, 982, -409, 0}, {-2548, 1441, 2865, 0},
            {2655, 623, -3056, 0}, {1714, 3314, 1691, 0}, {-1097, 3750, 1231, 0},
            {-2509, 3227, -259, 0}, {2591, 3172, 34, 0}, {1560, 3324, -1815, 0},
            {-1319, 3543, -1576, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 12}, {
            {-44, -4096, 1, 0}, {28, -4096, 36, 0}, {-19, -4096, -32, 0}, {57, -4096, 2, 0},
            {35, -4096, -26, 0}, {-19, -4096, 41, 0}, {3705, -1745, -51, 0},
            {-2218, -1491, -3104, 0}, {2237, -1565, -3053, 0}, {-3760, -1624, -47, 0},
            {2255, -1591, 3026, 0}, {-2223, -1516, 3088, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3605, 70), BAG2_COPY_IN(3606, 71), BAG2_COPY_IN(3604, 72),
            BAG2_COPY_IN(3602, 73), BAG2_COPY_IN(3601, 74), BAG2_COPY_IN(3603, 75),
        },
        .prims01 = {
            {{0, 2, 60, 58}, 746, {0, 0}},
            {{44, 59, 60, 2}, 747, {0, 0}},
            {{1, 0, 58, 57}, 748, {0, 0}},
            {{5, 61, 57, 3}, 749, {0, 0}},
            {{62, 42, 25, 59}, 750, {0, 0}},
            {{63, 61, 62, 43}, 751, {0, 0}},
            {{62, 59, 44, 43}, 752, {0, 0}},
            {{57, 61, 63, 1}, 753, {0, 0}},
            {{4, 58, 60, 33}, 754, {0, 0}},
            {{60, 59, 25, 33}, 755, {0, 0}},
            {{4, 3, 57, 58}, 756, {0, 0}},
            {{42, 62, 61, 5}, 757, {0, 0}},
            {{51, 54, 1, 63}, 758, {0, 0}},
            {{55, 0, 1, 54}, 759, {0, 0}},
            {{56, 2, 0, 55}, 760, {0, 0}},
            {{56, 53, 44, 2}, 761, {0, 0}},
            {{52, 43, 44, 53}, 762, {0, 0}},
            {{52, 51, 63, 43}, 763, {0, 0}},
        },
        .prims05 = {
            {{75, 68, 69, 73}, {735, 827, 826, 736}, {{125, 98}, {114, 119}, {171, 119}, {163, 98}}, 0x00, 3, {0, 0}},
            {{75, 72, 64, 68}, {826, 822, 737, 736}, {{107, 119}, {191, 119}, {178, 96}, {108, 95}}, 0x00, 3, {0, 0}},
            {{70, 71, 65, 66}, {824, 823, 739, 738}, {{171, 119}, {114, 119}, {125, 98}, {163, 98}}, 0x00, 3, {0, 0}},
            {{73, 69, 67, 74}, {734, 825, 827, 735}, {{97, 98}, {97, 119}, {158, 118}, {159, 98}}, 0x00, 3, {0, 0}},
            {{70, 66, 64, 72}, {737, 822, 824, 738}, {{178, 96}, {191, 119}, {107, 119}, {108, 95}}, 0x00, 3, {0, 0}},
            {{74, 67, 65, 71}, {739, 823, 825, 734}, {{159, 98}, {158, 118}, {97, 119}, {97, 98}}, 0x00, 3, {0, 0}},
            {{49, 69, 68, 47}, {818, 826, 827, 820}, {{140, 114}, {141, 118}, {131, 118}, {136, 114}}, 0x00, 3, {0, 0}},
            {{47, 68, 64, 45}, {816, 822, 826, 818}, {{174, 114}, {180, 117}, {174, 119}, {169, 118}}, 0x00, 3, {0, 0}},
            {{46, 50, 66, 65}, {823, 824, 821, 817}, {{131, 119}, {139, 118}, {139, 113}, {134, 112}}, 0x00, 3, {0, 0}},
            {{49, 48, 67, 69}, {827, 825, 819, 820}, {{108, 102}, {114, 108}, {108, 111}, {104, 107}}, 0x00, 3, {0, 0}},
            {{46, 65, 67, 48}, {819, 825, 823, 817}, {{107, 113}, {103, 109}, {107, 103}, {112, 107}}, 0x00, 3, {0, 0}},
            {{50, 45, 64, 66}, {824, 822, 816, 821}, {{174, 119}, {180, 117}, {174, 114}, {169, 118}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 22, 24, 26}, {783, 785, 787}, {0, 0}},
            {{0, 20, 35, 26}, {781, 796, 787}, {0, 0}},
            {{0, 3, 6, 21}, {764, 767, 782}, {0, 0}},
            {{0, 35, 20, 13}, {796, 781, 774}, {0, 0}},
            {{0, 25, 35, 19}, {786, 796, 780}, {0, 0}},
            {{0, 32, 20, 26}, {793, 781, 787}, {0, 0}},
            {{0, 19, 33, 25}, {780, 794, 786}, {0, 0}},
            {{0, 30, 42, 5}, {791, 803, 766}, {0, 0}},
            {{0, 35, 11, 8}, {796, 772, 769}, {0, 0}},
            {{0, 26, 35, 22}, {787, 796, 783}, {0, 0}},
            {{0, 30, 5, 21}, {791, 766, 782}, {0, 0}},
            {{0, 20, 32, 30}, {781, 793, 791}, {0, 0}},
            {{0, 4, 33, 19}, {765, 794, 780}, {0, 0}},
            {{0, 28, 27, 31}, {789, 788, 792}, {0, 0}},
            {{0, 35, 25, 22}, {796, 786, 783}, {0, 0}},
            {{0, 32, 23, 30}, {793, 784, 791}, {0, 0}},
            {{0, 25, 42, 24}, {786, 803, 785}, {0, 0}},
            {{0, 35, 8, 19}, {796, 769, 780}, {0, 0}},
            {{0, 24, 22, 25}, {785, 783, 786}, {0, 0}},
            {{0, 21, 5, 3}, {782, 766, 764}, {0, 0}},
            {{0, 31, 29, 28}, {792, 790, 789}, {0, 0}},
            {{0, 21, 20, 30}, {782, 781, 791}, {0, 0}},
        },
        .prims07 = {
            {{10, 11, 16, 15}, {776, 777, 772, 771}},
            {{15, 14, 9, 10}, {771, 770, 775, 776}},
            {{17, 12, 9, 14}, {775, 770, 773, 778}},
            {{17, 18, 13, 12}, {773, 774, 779, 778}},
            {{37, 38, 41, 36}, {797, 802, 799, 798}},
            {{16, 11, 35, 34}, {795, 796, 772, 777}},
            {{18, 34, 35, 13}, {774, 796, 795, 779}},
            {{39, 36, 41, 40}, {801, 802, 797, 800}},
            {{13, 20, 21, 12}, {773, 782, 781, 774}},
            {{29, 26, 24, 28}, {789, 785, 787, 790}},
            {{40, 41, 34, 18}, {779, 795, 802, 801}},
            {{23, 24, 42, 30}, {791, 803, 785, 784}},
            {{39, 17, 14, 36}, {797, 775, 778, 800}},
            {{39, 40, 18, 17}, {778, 779, 801, 800}},
            {{37, 15, 16, 38}, {799, 777, 776, 798}},
            {{37, 36, 14, 15}, {776, 775, 797, 798}},
            {{38, 16, 34, 41}, {802, 795, 777, 799}},
            {{29, 31, 32, 26}, {787, 793, 792, 790}},
            {{31, 27, 23, 32}, {793, 784, 788, 792}},
            {{27, 28, 24, 23}, {784, 785, 789, 788}},
            {{8, 7, 4, 19}, {780, 765, 768, 769}},
            {{4, 7, 6, 3}, {764, 767, 768, 765}},
            {{11, 10, 7, 8}, {769, 768, 771, 772}},
            {{7, 10, 9, 6}, {767, 770, 771, 768}},
            {{6, 9, 12, 21}, {782, 773, 770, 767}},
            {{51, 47, 45, 54}, {813, 804, 806, 810}},
            {{55, 54, 45, 50}, {809, 804, 813, 814}},
            {{50, 46, 56, 55}, {814, 815, 805, 809}},
            {{48, 53, 56, 46}, {805, 815, 812, 807}},
            {{48, 49, 52, 53}, {812, 811, 808, 807}},
            {{47, 51, 52, 49}, {808, 811, 810, 806}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-88, -6775, 0}, 0},
    },
    /* node 16: type 1, parent 9, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 828, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 7, .copy_in_count = 8,
            .prim_count = {[6] = 47, [7] = 1},
            .bbox = {
                {-792, -7590, -2483, 0}, {2718, 1968, 1661, 0}, {-1041, -7590, 1383, 0},
                {-656, -7590, -2524, 0}, {2552, -7590, 1737, 0}, {-1041, 1968, 1383, 0},
            },
        },
        .vertices = {
            {1696, 916, -1199, 0}, {1445, 618, 1382, 0}, {1118, 387, -1930, 0},
            {728, -1367, 1438, 0}, {1809, -1025, 1661, 0}, {2314, -7587, 50, 0},
            {931, -6979, 1260, 0}, {1817, -6977, 1062, 0}, {2205, -207, 1493, 0},
            {2718, -633, 50, 0}, {2186, -916, -1790, 0}, {2420, -3683, 50, 0},
            {2158, -2726, 1133, 0}, {1934, -3199, -1203, 0}, {1051, -2182, -1600, 0},
            {1884, 976, 161, 0}, {1653, 927, 1070, 0}, {545, -1251, -1784, 0},
            {1203, -1208, -2120, 0}, {40, -1340, -312, 0}, {429, -7591, -211, 0},
            {1028, -5972, -1397, 0}, {1854, -6148, -1113, 0}, {455, -6215, -890, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 24}, {
            {2350, 2881, -1718, 0}, {420, 1037, 3940, 0}, {875, 1381, -3756, 0},
            {-1273, -511, 3859, 0}, {345, -163, 4078, 0}, {4092, -111, 131, 0},
            {-1968, -185, 3587, 0}, {2605, -185, 3155, 0}, {2725, 912, 2919, 0},
            {3985, 920, 224, 0}, {3041, 217, -2735, 0}, {4073, -352, -245, 0},
            {2797, -566, 2939, 0}, {2255, -947, -3286, 0}, {-1925, -1118, -3438, 0},
            {2708, 3068, 167, 0}, {2282, 2888, 1797, 0}, {510, -1195, -3884, 0},
            {-291, -807, -4005, 0}, {-2752, 1837, -2414, 0}, {-4019, -226, 756, 0},
            {-741, -196, -4024, 0}, {3227, -158, -2518, 0}, {-3452, -134, -2201, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(21, 4117), BAG2_COPY_OUT(22, 4118), BAG2_COPY_OUT(5, 4101),
            BAG2_COPY_OUT(7, 4103), BAG2_COPY_OUT(6, 4102), BAG2_COPY_OUT(20, 4116),
            BAG2_COPY_OUT(23, 4119),
        },
        .copy_in = {
            BAG2_COPY_IN(2304, 24), BAG2_COPY_IN(2305, 25), BAG2_COPY_IN(2309, 26),
            BAG2_COPY_IN(2315, 27), BAG2_COPY_IN(2316, 28), BAG2_COPY_IN(2317, 29),
            BAG2_COPY_IN(2311, 30), BAG2_COPY_IN(2319, 31),
        },
        .prims06 = {
            {{0, 2, 31, 17}, {830, 258, 845}, {0, 0}},
            {{0, 27, 3, 19}, {254, 831, 847}, {0, 0}},
            {{0, 9, 11, 12}, {837, 839, 840}, {0, 0}},
            {{0, 11, 9, 10}, {839, 837, 838}, {0, 0}},
            {{0, 10, 0, 2}, {838, 828, 830}, {0, 0}},
            {{0, 0, 10, 9}, {828, 838, 837}, {0, 0}},
            {{0, 13, 10, 18}, {841, 838, 846}, {0, 0}},
            {{0, 26, 29, 0}, {248, 256, 828}, {0, 0}},
            {{0, 23, 21, 14}, {851, 849, 842}, {0, 0}},
            {{0, 18, 14, 13}, {846, 842, 841}, {0, 0}},
            {{0, 1, 8, 4}, {829, 836, 832}, {0, 0}},
            {{0, 12, 3, 4}, {840, 831, 832}, {0, 0}},
            {{0, 17, 24, 25}, {845, 244, 245}, {0, 0}},
            {{0, 19, 25, 27}, {847, 245, 254}, {0, 0}},
            {{0, 23, 19, 20}, {851, 847, 848}, {0, 0}},
            {{0, 22, 5, 11}, {850, 833, 839}, {0, 0}},
            {{0, 9, 15, 0}, {837, 843, 828}, {0, 0}},
            {{0, 2, 18, 10}, {830, 846, 838}, {0, 0}},
            {{0, 9, 8, 16}, {837, 836, 844}, {0, 0}},
            {{0, 17, 18, 2}, {845, 846, 830}, {0, 0}},
            {{0, 17, 19, 14}, {845, 847, 842}, {0, 0}},
            {{0, 2, 0, 29}, {830, 828, 256}, {0, 0}},
            {{0, 4, 3, 1}, {832, 831, 829}, {0, 0}},
            {{0, 10, 13, 11}, {838, 841, 839}, {0, 0}},
            {{0, 31, 24, 17}, {258, 244, 845}, {0, 0}},
            {{0, 11, 5, 7}, {839, 833, 835}, {0, 0}},
            {{0, 3, 12, 7}, {831, 840, 835}, {0, 0}},
            {{0, 3, 6, 20}, {831, 834, 848}, {0, 0}},
            {{0, 11, 13, 22}, {839, 841, 850}, {0, 0}},
            {{0, 20, 19, 3}, {848, 847, 831}, {0, 0}},
            {{0, 1, 16, 8}, {829, 844, 836}, {0, 0}},
            {{0, 14, 18, 17}, {842, 846, 845}, {0, 0}},
            {{0, 30, 28, 1}, {250, 255, 829}, {0, 0}},
            {{0, 1, 28, 16}, {829, 255, 844}, {0, 0}},
            {{0, 12, 8, 9}, {840, 836, 837}, {0, 0}},
            {{0, 25, 19, 17}, {245, 847, 845}, {0, 0}},
            {{0, 7, 12, 11}, {835, 840, 839}, {0, 0}},
            {{0, 16, 28, 26}, {844, 255, 248}, {0, 0}},
            {{0, 2, 29, 31}, {830, 256, 258}, {0, 0}},
            {{0, 1, 3, 30}, {829, 831, 250}, {0, 0}},
            {{0, 7, 6, 3}, {835, 834, 831}, {0, 0}},
            {{0, 3, 27, 30}, {831, 254, 250}, {0, 0}},
            {{0, 4, 8, 12}, {832, 836, 840}, {0, 0}},
            {{0, 14, 19, 23}, {842, 847, 851}, {0, 0}},
            {{0, 16, 15, 9}, {844, 843, 837}, {0, 0}},
            {{0, 26, 15, 16}, {248, 843, 844}, {0, 0}},
            {{0, 0, 15, 26}, {828, 843, 248}, {0, 0}},
        },
        .prims07 = {
            {{22, 13, 14, 21}, {849, 842, 841, 850}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3581, 1298, 638}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child 18, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 23, .normal_base = 852, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[6] = 27, [7] = 9, [8] = 2},
            .bbox = {
                {-1370, -6717, -1709, 0}, {1294, 1648, 1713, 0}, {-1370, -6717, -1709, 0},
                {1294, -6717, -1709, 0}, {-1370, -6717, 1713, 0}, {-1370, 1648, -1709, 0},
            },
        },
        .vertices = {
            {470, -18, 1037, 0}, {-479, -19, 1235, 0}, {374, -470, -1023, 0}, {1133, -2005, 159, 0},
            {507, -1710, 1278, 0}, {-1123, -2009, -34, 0}, {-600, -1711, 1425, 0},
            {582, -2254, -1213, 0}, {1295, -6699, 143, 0}, {768, -6700, 1713, 0},
            {-844, -6703, -1709, 0}, {-1371, -6704, 143, 0}, {-844, -6703, 1713, 0},
            {683, -6700, -1709, 0}, {-782, -2256, -1150, 0}, {-396, -1134, -966, 0},
            {-810, -528, -964, 0}, {-909, -6717, 36, 0}, {-545, -6716, -1288, 0},
            {485, -6714, -1288, 0}, {849, -6714, 36, 0}, {485, -6714, 1199, 0},
            {-545, -6716, 1199, 0},
        },
        .group0 = { {{229, 229, 229, 0}, 23}, {
            {2532, 263, 3209, 0}, {-2053, 266, 3534, 0}, {1874, -25, -3642, 0}, {4061, 312, 433, 0},
            {2716, 457, 3032, 0}, {-4083, 255, -205, 0}, {-2206, 467, 3419, 0},
            {2132, 514, -3460, 0}, {3416, -2216, -442, 0}, {2117, -1839, 2986, 0},
            {-2312, -1506, -3027, 0}, {-3014, -2772, 73, 0}, {-1765, -2752, 2467, 0},
            {1820, -2695, -2490, 0}, {-2437, 444, -3262, 0}, {-170, 60, -4092, 0},
            {-2693, -112, -3084, 0}, {-121, -4094, 0, 0}, {-60, -4095, -89, 0}, {87, -4094, -93, 0},
            {149, -4093, -4, 0}, {71, -4095, 77, 0}, {-52, -4095, 76, 0},
        } },
        .group1 = { {{229, 229, 229, 0}, 4}, {
            {4061, 312, 433, 0}, {2716, 457, 3032, 0}, {3416, -2216, -442, 0},
            {2117, -1839, 2986, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {4061, 312, 433, 0}, {2716, 457, 3032, 0}, {3416, -2216, -442, 0},
            {2117, -1839, 2986, 0}, {-121, -4094, 0, 0}, {-60, -4095, -89, 0}, {87, -4094, -93, 0},
            {149, -4093, -4, 0}, {71, -4095, 77, 0}, {-52, -4095, 76, 0},
        } },
        .group3 = { {{178, 178, 178, 0}, 6}, {
            {-121, -4094, 0, 0}, {-60, -4095, -89, 0}, {87, -4094, -93, 0}, {149, -4093, -4, 0},
            {71, -4095, 77, 0}, {-52, -4095, 76, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(18, 4370), BAG2_COPY_OUT(17, 4369), BAG2_COPY_OUT(22, 4374),
            BAG2_COPY_OUT(21, 4373), BAG2_COPY_OUT(20, 4372), BAG2_COPY_OUT(19, 4371),
        },
        .copy_in = {
            BAG2_COPY_IN(4101, 23), BAG2_COPY_IN(4102, 24), BAG2_COPY_IN(4103, 25),
            BAG2_COPY_IN(4116, 26), BAG2_COPY_IN(4117, 27), BAG2_COPY_IN(4118, 28),
            BAG2_COPY_IN(4119, 29),
        },
        .prims06 = {
            {{0, 2, 28, 27}, {854, 850, 849}, {0, 0}},
            {{0, 16, 15, 27}, {868, 867, 849}, {0, 0}},
            {{0, 28, 2, 23}, {850, 854, 833}, {0, 0}},
            {{0, 27, 29, 16}, {849, 851, 868}, {0, 0}},
            {{0, 27, 15, 2}, {849, 867, 854}, {0, 0}},
            {{0, 15, 14, 7}, {867, 866, 859}, {0, 0}},
            {{0, 6, 5, 26}, {858, 857, 848}, {0, 0}},
            {{0, 5, 11, 10}, {857, 863, 862}, {0, 0}},
            {{0, 4, 0, 23}, {856, 852, 833}, {0, 0}},
            {{0, 7, 14, 10}, {859, 866, 862}, {0, 0}},
            {{0, 7, 13, 8}, {859, 865, 860}, {0, 0}},
            {{0, 6, 4, 9}, {858, 856, 861}, {0, 0}},
            {{0, 26, 1, 6}, {848, 853, 858}, {0, 0}},
            {{0, 23, 3, 4}, {833, 855, 856}, {0, 0}},
            {{0, 24, 1, 26}, {834, 853, 848}, {0, 0}},
            {{0, 10, 14, 5}, {862, 866, 857}, {0, 0}},
            {{0, 8, 3, 7}, {860, 855, 859}, {0, 0}},
            {{0, 23, 0, 25}, {833, 852, 835}, {0, 0}},
            {{0, 7, 3, 23}, {859, 855, 833}, {0, 0}},
            {{0, 10, 13, 7}, {862, 865, 859}, {0, 0}},
            {{0, 7, 2, 15}, {859, 854, 867}, {0, 0}},
            {{0, 9, 12, 6}, {861, 864, 858}, {0, 0}},
            {{0, 26, 5, 14}, {848, 857, 866}, {0, 0}},
            {{0, 16, 26, 14}, {868, 848, 866}, {0, 0}},
            {{0, 23, 2, 7}, {833, 854, 859}, {0, 0}},
            {{0, 14, 15, 16}, {866, 867, 868}, {0, 0}},
            {{0, 26, 16, 29}, {848, 868, 851}, {0, 0}},
        },
        .prims07 = {
            {{5, 6, 12, 11}, {863, 864, 858, 857}},
            {{1, 0, 4, 6}, {858, 856, 852, 853}},
            {{25, 0, 1, 24}, {834, 853, 852, 835}},
            {{19, 13, 10, 18}, {870, 862, 865, 871}},
            {{22, 12, 9, 21}, {873, 861, 864, 874}},
            {{18, 10, 11, 17}, {869, 863, 862, 870}},
            {{21, 9, 8, 20}, {872, 860, 861, 873}},
            {{22, 17, 11, 12}, {864, 863, 869, 874}},
            {{19, 20, 8, 13}, {865, 860, 872, 871}},
        },
        .prims08 = {
            {{0, 3, 8, 9}, {875, 877, 878}, {879, 881, 882}, {{215, 128}, {215, 190}, {196, 191}}, 0x20, 8},
            {{0, 9, 4, 3}, {878, 876, 875}, {882, 880, 879}, {{196, 191}, {196, 129}, {215, 128}}, 0x20, 8},
        },
        .transform = {{0, 4096, 0}, 0, {4096, 4096, 4096}, 0, {1401, -7620, 0}, 0},
    },
    /* node 18: type 1, parent 17, next sibling -1, first child -1, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 45, .normal_base = 895, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 2, [5] = 10, [6] = 22, [7] = 25},
            .bbox = {
                {-1245, -6280, -2250, 0}, {1091, 61, 1654, 0}, {-1494, -6280, -2165, 0},
                {785, -6280, -2446, 0}, {-1013, -6280, 1737, 0}, {-1494, 61, -2165, 0},
            },
        },
        .vertices = {
            {1091, -337, 36, 0}, {727, -338, 1522, 0}, {-1223, -342, 36, 0}, {-859, -341, 1522, 0},
            {727, -338, -1281, 0}, {793, -338, -9, 0}, {523, -339, 1068, 0}, {523, -339, -986, 0},
            {976, -3179, 88, 0}, {705, -3039, 1415, 0}, {151, -2870, 1593, 0}, {778, -4541, 88, 0},
            {507, -4168, 1451, 0}, {78, -3878, 1593, 0}, {560, -4433, -1266, 0},
            {78, -4143, -1372, 0}, {402, -5654, 69, 0}, {316, -5187, 1293, 0},
            {-132, -5004, 1453, 0}, {316, -5427, -1150, 0}, {-131, -5245, -1255, 0},
            {-407, -2065, 1655, 0}, {151, -3036, -1336, 0}, {773, -3039, -1188, 0},
            {-901, -2212, -758, 0}, {-663, -3162, -2250, 0}, {-1209, -2473, -1993, 0},
            {-564, -332, -127, 0}, {-938, -2992, -1454, 0}, {-952, -4297, -2232, 0},
            {-1246, -4310, -2127, 0}, {-1010, -3879, -1710, 0}, {-294, -1991, -1938, 0},
            {-747, -3983, -1829, 0}, {-337, -2944, -1565, 0}, {-468, -338, 1230, 0},
            {-50, -5437, 99, 0}, {342, -2447, -90, 0}, {16, -6281, 69, 0}, {-70, -5813, 1181, 0},
            {-517, -5630, 1326, 0}, {-69, -6053, -1022, 0}, {-517, -5871, -1117, 0},
            {-435, -6063, 99, 0}, {-859, -341, -1281, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 10}, {
            {3433, -2234, -20, 0}, {2404, -1779, 2799, 0}, {-3795, -1540, -30, 0},
            {-2160, -1427, 3174, 0}, {1634, -3008, -2249, 0}, {8, -4096, 0, 0}, {6, -4096, -7, 0},
            {-3480, -1969, 889, 0}, {-1796, -3679, 115, 0}, {-1766, -2055, -3072, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 40}, {
            {4072, 347, -281, 0}, {2294, 736, 3313, 0}, {2722, 978, -2900, 0}, {4091, -158, 123, 0},
            {3035, 64, 2750, 0}, {-2559, -750, 3109, 0}, {3998, -882, 127, 0},
            {2901, -735, 2797, 0}, {-2604, 29, 3161, 0}, {2875, -686, -2835, 0},
            {-2728, 147, -3052, 0}, {3725, -1694, 180, 0}, {2577, -1497, 2810, 0},
            {-2716, 404, 3040, 0}, {2548, -1533, -2817, 0}, {-2746, 483, -3000, 0},
            {-3402, -874, 2108, 0}, {-333, -2868, -2906, 0}, {3196, -207, -2553, 0},
            {-3253, -991, 2284, 0}, {1924, -75, -3615, 0}, {-4033, 319, -643, 0},
            {-3480, -1969, 889, 0}, {-2019, -2763, 2251, 0}, {2461, -2903, -1514, 0},
            {-1842, -3086, 1965, 0}, {-1045, -1763, 3546, 0}, {1720, -88, -3716, 0},
            {1842, -2746, 2417, 0}, {2933, -2467, -1444, 0}, {-948, -2210, 3316, 0},
            {-3838, 1426, -123, 0}, {-3818, -1236, 822, 0}, {1246, -3883, 387, 0},
            {1155, -2935, 2613, 0}, {-2254, -1948, 2811, 0}, {1017, -3192, -2357, 0},
            {-2533, -1940, -2568, 0}, {-3902, -1237, 142, 0}, {-1805, 1672, -3275, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4372, 45), BAG2_COPY_IN(4373, 46), BAG2_COPY_IN(4370, 47),
            BAG2_COPY_IN(4369, 48), BAG2_COPY_IN(4374, 49), BAG2_COPY_IN(4371, 50),
        },
        .prims04 = {
            {{0, 27, 44, 2}, {902, 904, 897}, {0, 0}, {{113, 108}, {106, 105}, {105, 110}}, 0x00, 3},
            {{0, 4, 44, 7}, {899, 904, 900}, {0, 0}, {{134, 111}, {122, 112}, {128, 108}}, 0x00, 3},
        },
        .prims05 = {
            {{49, 46, 1, 3}, {898, 896, 887, 888}, {{113, 113}, {172, 113}, {167, 98}, {128, 98}}, 0x00, 3, {0, 0}},
            {{48, 49, 3, 2}, {897, 898, 888, 883}, {{108, 120}, {176, 120}, {176, 96}, {108, 95}}, 0x00, 3, {0, 0}},
            {{45, 0, 1, 46}, {887, 896, 895, 886}, {{116, 95}, {116, 120}, {176, 119}, {174, 95}}, 0x00, 3, {0, 0}},
            {{35, 3, 1, 6}, {901, 896, 898, 903}, {{133, 109}, {133, 112}, {124, 112}, {125, 109}}, 0x00, 3, {0, 0}},
            {{5, 6, 1, 0}, {895, 896, 901, 900}, {{184, 94}, {182, 98}, {171, 99}, {171, 95}}, 0x00, 3, {0, 0}},
            {{5, 0, 4, 7}, {900, 899, 895, 900}, {{171, 99}, {182, 98}, {184, 94}, {171, 95}}, 0x00, 3, {0, 0}},
            {{35, 27, 2, 3}, {898, 897, 902, 903}, {{103, 104}, {103, 108}, {113, 109}, {113, 106}}, 0x00, 3, {0, 0}},
            {{47, 44, 4, 50}, {885, 899, 904, 884}, {{167, 98}, {172, 113}, {113, 113}, {128, 98}}, 0x00, 3, {0, 0}},
            {{44, 47, 48, 2}, {897, 883, 884, 904}, {{108, 120}, {108, 95}, {176, 96}, {176, 120}}, 0x00, 3, {0, 0}},
            {{4, 0, 45, 50}, {885, 886, 895, 899}, {{116, 95}, {174, 95}, {176, 119}, {116, 120}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 28, 26, 24}, {928, 926, 924}, {0, 0}},
            {{0, 28, 37, 22}, {928, 937, 922}, {0, 0}},
            {{0, 23, 8, 5}, {923, 908, 905}, {0, 0}},
            {{0, 15, 22, 37}, {915, 922, 937}, {0, 0}},
            {{0, 21, 37, 27}, {921, 937, 927}, {0, 0}},
            {{0, 28, 22, 34}, {928, 922, 934}, {0, 0}},
            {{0, 27, 35, 21}, {927, 935, 921}, {0, 0}},
            {{0, 7, 44, 32}, {907, 944, 932}, {0, 0}},
            {{0, 10, 13, 37}, {910, 913, 937}, {0, 0}},
            {{0, 24, 37, 28}, {924, 937, 928}, {0, 0}},
            {{0, 23, 7, 32}, {923, 907, 932}, {0, 0}},
            {{0, 32, 34, 22}, {932, 934, 922}, {0, 0}},
            {{0, 21, 35, 6}, {921, 935, 906}, {0, 0}},
            {{0, 33, 29, 30}, {933, 929, 930}, {0, 0}},
            {{0, 24, 27, 37}, {924, 927, 937}, {0, 0}},
            {{0, 32, 25, 34}, {932, 925, 934}, {0, 0}},
            {{0, 26, 44, 27}, {926, 944, 927}, {0, 0}},
            {{0, 21, 10, 37}, {921, 910, 937}, {0, 0}},
            {{0, 27, 24, 26}, {927, 924, 926}, {0, 0}},
            {{0, 5, 7, 23}, {905, 907, 923}, {0, 0}},
            {{0, 30, 31, 33}, {930, 931, 933}, {0, 0}},
            {{0, 32, 22, 23}, {932, 922, 923}, {0, 0}},
        },
        .prims07 = {
            {{12, 17, 18, 13}, {913, 918, 917, 912}},
            {{17, 12, 11, 16}, {916, 911, 912, 917}},
            {{19, 16, 11, 14}, {914, 911, 916, 919}},
            {{19, 14, 15, 20}, {920, 915, 914, 919}},
            {{39, 38, 43, 40}, {940, 943, 938, 939}},
            {{18, 36, 37, 13}, {913, 937, 936, 918}},
            {{20, 15, 37, 36}, {936, 937, 915, 920}},
            {{41, 42, 43, 38}, {938, 943, 942, 941}},
            {{15, 14, 23, 22}, {922, 923, 914, 915}},
            {{31, 30, 26, 28}, {928, 926, 930, 931}},
            {{42, 20, 36, 43}, {943, 936, 920, 942}},
            {{25, 32, 44, 26}, {926, 944, 932, 925}},
            {{41, 38, 16, 19}, {919, 916, 938, 941}},
            {{41, 19, 20, 42}, {942, 920, 919, 941}},
            {{39, 40, 18, 17}, {917, 918, 940, 939}},
            {{39, 17, 16, 38}, {938, 916, 917, 939}},
            {{40, 43, 36, 18}, {918, 936, 943, 940}},
            {{31, 28, 34, 33}, {933, 934, 928, 931}},
            {{33, 34, 25, 29}, {929, 925, 934, 933}},
            {{29, 25, 26, 30}, {930, 926, 925, 929}},
            {{10, 21, 6, 9}, {909, 906, 921, 910}},
            {{6, 5, 8, 9}, {909, 908, 905, 906}},
            {{13, 10, 9, 12}, {912, 909, 910, 913}},
            {{9, 8, 11, 12}, {912, 911, 908, 909}},
            {{8, 23, 14, 11}, {911, 914, 923, 908}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {-88, -6775, 0}, 0},
    },
    /* node 19: type 1, parent -1, next sibling -1, first child 20, next root 25 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 70, .normal_base = 945, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 18, [5] = 12, [6] = 28, [7] = 28},
            .bbox = {
                {-2085, -4853, -2632, 0}, {1545, 235, 1315, 0}, {-2725, -4853, -1835, 0},
                {709, -4853, -3160, 0}, {-1450, -4853, 1468, 0}, {-2725, 235, -1835, 0},
            },
        },
        .vertices = {
            {973, -392, -2232, 0}, {1545, -392, -991, 0}, {-782, -395, -2296, 0},
            {-911, -395, 374, 0}, {-1306, -396, -956, 0}, {769, -183, -1058, 0},
            {-452, -186, -2260, 0}, {506, -183, -48, 0}, {-514, -187, -1058, 0},
            {-730, -186, 263, 0}, {506, -183, -2195, 0}, {545, -392, -53, 0}, {-718, -395, 287, 0},
            {-554, -396, -1058, 0}, {807, -392, -1058, 0}, {545, -392, -2180, 0},
            {-523, -395, -2311, 0}, {1546, -556, -991, 0}, {987, -557, -2251, 0},
            {-1314, -561, -956, 0}, {-795, -560, -2315, 0}, {933, -557, 424, 0},
            {-914, -560, 372, 0}, {931, -392, 426, 0}, {1323, -188, -1068, 0},
            {-770, -192, -2590, 0}, {789, -189, -2590, 0}, {-1231, -193, -1068, 0},
            {789, -189, 604, 0}, {-770, -192, 604, 0}, {1008, -3375, -1129, 0},
            {733, -3224, -2455, 0}, {169, -3041, -2633, 0}, {131, -4578, -1129, 0},
            {78, -4094, -2491, 0}, {-159, -3612, -2633, 0}, {-9, -4853, 224, 0},
            {-1412, -4606, -1110, 0}, {-955, -4152, -2333, 0}, {-693, -3695, -2493, 0},
            {-1203, -4833, 107, 0}, {-396, -2171, -2613, 0}, {169, -3219, 415, 0},
            {802, -3224, 267, 0}, {-1248, -2329, -284, 0}, {-1075, -3212, 1316, 0},
            {-1562, -2468, 1059, 0}, {-1617, -3029, 520, 0}, {-1493, -4244, 891, 0},
            {-1714, -4155, 785, 0}, {-1674, -3725, 369, 0}, {-282, -1989, 1003, 0},
            {-1206, -3804, 488, 0}, {-430, -2848, 838, 0}, {-153, -2585, -951, 0},
            {-2086, -3792, -938, 0}, {-1402, -3579, -2221, 0}, {-1037, -3244, -2366, 0},
            {-1728, -4196, -20, 0}, {-1363, -3975, 75, 0}, {-1685, -3468, -968, 0},
            {-294, -4247, 329, 0}, {-1015, -4316, 213, 0}, {-943, -3184, 750, 0},
            {792, -601, -1012, 0}, {521, -602, -2115, 0}, {521, -602, -36, 0},
            {-566, -595, -895, 0}, {-470, -601, -2131, 0}, {-559, -604, 271, 0},
        },
        .group0 = { {{189, 127, 0, 0}, 18}, {
            {182, 592, -5051, 0}, {-4732, 405, -1828, 0}, {-9, 5089, 5, 0}, {4626, 333, -2094, 0},
            {-2, 5089, -3, 0}, {-1, 5089, 3, 0}, {-6, 5089, -59, 0}, {1, 5089, -3, 0},
            {0, 5089, 3, 0}, {79, -5027, 785, 0}, {359, -5075, -123, 0}, {-338, -5077, -69, 0},
            {43, -4921, -1295, 0}, {4670, 23, 2023, 0}, {338, -5076, 122, 0}, {-356, -5076, 40, 0},
            {-4874, 146, 1458, 0}, {-143, -55, 5087, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {-44, -4096, 1, 0}, {28, -4096, 36, 0}, {-19, -4096, -32, 0}, {57, -4096, 2, 0},
            {35, -4096, -26, 0}, {-19, -4096, 41, 0}, {3705, -1745, -51, 0},
            {-2218, -1491, -3104, 0}, {2237, -1565, -3053, 0}, {-3760, -1624, -47, 0},
            {2255, -1591, 3026, 0}, {-2223, -1516, 3088, 0},
        } },
        .group2 = { {{168, 133, 99, 0}, 52}, {
            {4032, 722, 53, 0}, {-2564, 997, -3035, 0}, {2855, 583, 2878, 0}, {-4027, 656, -366, 0},
            {-2712, 484, 3031, 0}, {2655, 623, -3056, 0}, {1745, 3259, 1763, 0},
            {-1261, 3635, 1406, 0}, {-2635, 3127, -239, 0}, {2591, 3172, 34, 0},
            {1560, 3324, -1815, 0}, {-1319, 3543, -1576, 0}, {3893, -1265, -144, 0},
            {2835, -582, -2898, 0}, {-2944, -851, -2718, 0}, {1846, -3539, -917, 0},
            {1118, -2454, -3083, 0}, {-1756, 1864, -3196, 0}, {2069, -2744, 2228, 0},
            {-1721, -3539, -1137, 0}, {-1472, -2136, -3170, 0}, {380, 2551, -3182, 0},
            {-1740, -2684, 2558, 0}, {-3250, -411, -2458, 0}, {-2770, -2132, 2135, 0},
            {2929, -734, 2767, 0}, {-2990, -1474, -2380, 0}, {1779, -1616, 3317, 0},
            {-3437, 1357, 1768, 0}, {-2531, -593, -3165, 0}, {1243, -3799, 894, 0},
            {-3681, -1770, 304, 0}, {-1374, -1127, -3690, 0}, {1314, 679, 3820, 0},
            {2348, -1908, -2761, 0}, {1232, -3871, 522, 0}, {-3229, -2346, -921, 0},
            {-4069, 402, -243, 0}, {-3021, 261, -2753, 0}, {1045, 3937, -429, 0},
            {-3032, 47, 2753, 0}, {171, 3032, 2749, 0}, {-1356, 3738, 984, 0},
            {-1473, 1695, 3425, 0}, {1026, 2420, 3141, 0}, {3227, -2174, -1278, 0},
            {3097, -2672, 212, 0}, {1279, -2570, -2921, 0}, {2016, -2401, 2636, 0},
            {-3185, -2538, -441, 0}, {-1559, -2881, -2459, 0}, {-994, -2347, 3207, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3605, 70), BAG2_COPY_IN(3606, 71), BAG2_COPY_IN(3604, 72),
            BAG2_COPY_IN(3602, 73), BAG2_COPY_IN(3601, 74), BAG2_COPY_IN(3603, 75),
        },
        .prims01 = {
            {{0, 2, 20, 18}, 945, {0, 0}},
            {{4, 19, 20, 2}, 946, {0, 0}},
            {{12, 11, 23, 3}, 947, {0, 0}},
            {{1, 0, 18, 17}, 948, {0, 0}},
            {{12, 3, 4, 13}, 949, {0, 0}},
            {{16, 13, 4, 2}, 950, {0, 0}},
            {{16, 2, 0, 15}, 951, {0, 0}},
            {{15, 0, 1, 14}, 952, {0, 0}},
            {{11, 14, 1, 23}, 953, {0, 0}},
            {{69, 22, 21, 66}, 954, {0, 0}},
            {{65, 64, 17, 18}, 955, {0, 0}},
            {{68, 20, 19, 67}, 956, {0, 0}},
            {{65, 18, 20, 68}, 957, {0, 0}},
            {{17, 21, 23, 1}, 958, {0, 0}},
            {{66, 21, 17, 64}, 959, {0, 0}},
            {{69, 67, 19, 22}, 960, {0, 0}},
            {{22, 19, 4, 3}, 961, {0, 0}},
            {{23, 21, 22, 3}, 962, {0, 0}},
        },
        .prims05 = {
            {{10, 5, 24, 26}, {971, 969, 963, 968}, {{109, 120}, {154, 119}, {154, 95}, {109, 95}}, 0x00, 3, {0, 0}},
            {{6, 25, 27, 8}, {966, 972, 970, 964}, {{109, 95}, {109, 120}, {154, 119}, {154, 95}}, 0x00, 3, {0, 0}},
            {{9, 8, 27, 29}, {974, 972, 966, 967}, {{109, 120}, {154, 119}, {154, 95}, {109, 95}}, 0x00, 3, {0, 0}},
            {{6, 10, 26, 25}, {970, 971, 968, 964}, {{109, 120}, {154, 119}, {154, 95}, {109, 95}}, 0x00, 3, {0, 0}},
            {{7, 28, 24, 5}, {963, 969, 973, 965}, {{109, 95}, {109, 120}, {154, 119}, {154, 95}}, 0x00, 3, {0, 0}},
            {{9, 29, 28, 7}, {965, 973, 974, 967}, {{109, 95}, {109, 120}, {154, 119}, {154, 95}}, 0x00, 3, {0, 0}},
            {{74, 27, 25, 71}, {739, 970, 972, 734}, {{109, 95}, {109, 120}, {154, 119}, {154, 95}}, 0x00, 3, {0, 0}},
            {{70, 26, 24, 72}, {737, 969, 971, 738}, {{109, 95}, {109, 120}, {154, 119}, {154, 95}}, 0x00, 3, {0, 0}},
            {{73, 29, 27, 74}, {734, 972, 974, 735}, {{109, 95}, {109, 120}, {154, 119}, {154, 95}}, 0x00, 3, {0, 0}},
            {{70, 71, 25, 26}, {971, 970, 739, 738}, {{109, 120}, {154, 119}, {154, 95}, {109, 95}}, 0x00, 3, {0, 0}},
            {{75, 72, 24, 28}, {973, 969, 737, 736}, {{109, 120}, {154, 119}, {154, 95}, {109, 95}}, 0x00, 3, {0, 0}},
            {{75, 28, 29, 73}, {735, 974, 973, 736}, {{109, 95}, {109, 120}, {154, 119}, {154, 95}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 53, 51, 43}, {1010, 1008, 1000}, {0, 0}},
            {{0, 45, 53, 63}, {1002, 1010, 1020}, {0, 0}},
            {{0, 53, 54, 44}, {1010, 1011, 1001}, {0, 0}},
            {{0, 30, 33, 36}, {987, 990, 993}, {0, 0}},
            {{0, 65, 68, 41}, {1022, 1025, 998}, {0, 0}},
            {{0, 47, 63, 53}, {1004, 1020, 1010}, {0, 0}},
            {{0, 54, 67, 44}, {1011, 1024, 1001}, {0, 0}},
            {{0, 53, 45, 51}, {1010, 1002, 1008}, {0, 0}},
            {{0, 67, 69, 46}, {1024, 1026, 1003}, {0, 0}},
            {{0, 54, 32, 41}, {1011, 989, 998}, {0, 0}},
            {{0, 36, 43, 30}, {993, 1000, 987}, {0, 0}},
            {{0, 46, 44, 67}, {1003, 1001, 1024}, {0, 0}},
            {{0, 43, 66, 64}, {1000, 1023, 1021}, {0, 0}},
            {{0, 43, 42, 53}, {1000, 999, 1010}, {0, 0}},
            {{0, 62, 59, 57}, {1019, 1016, 1014}, {0, 0}},
            {{0, 59, 60, 57}, {1016, 1017, 1014}, {0, 0}},
            {{0, 46, 69, 51}, {1003, 1026, 1008}, {0, 0}},
            {{0, 51, 66, 43}, {1008, 1023, 1000}, {0, 0}},
            {{0, 44, 47, 53}, {1001, 1004, 1010}, {0, 0}},
            {{0, 32, 54, 42}, {989, 1011, 999}, {0, 0}},
            {{0, 51, 69, 66}, {1008, 1026, 1023}, {0, 0}},
            {{0, 41, 68, 67}, {998, 1025, 1024}, {0, 0}},
            {{0, 53, 42, 54}, {1010, 999, 1011}, {0, 0}},
            {{0, 67, 54, 41}, {1024, 1011, 998}, {0, 0}},
            {{0, 64, 30, 43}, {1021, 987, 1000}, {0, 0}},
            {{0, 44, 46, 47}, {1001, 1003, 1004}, {0, 0}},
            {{0, 57, 39, 62}, {1014, 996, 1019}, {0, 0}},
            {{0, 51, 45, 46}, {1008, 1002, 1003}, {0, 0}},
        },
        .prims07 = {
            {{7, 11, 12, 9}, {979, 982, 981, 977}},
            {{9, 12, 13, 8}, {978, 983, 982, 979}},
            {{8, 13, 16, 6}, {976, 986, 983, 978}},
            {{10, 6, 16, 15}, {985, 986, 976, 980}},
            {{15, 14, 5, 10}, {980, 975, 984, 985}},
            {{11, 7, 5, 14}, {984, 975, 977, 981}},
            {{35, 32, 42, 61}, {1018, 999, 989, 992}},
            {{52, 63, 47, 50}, {1007, 1004, 1020, 1009}},
            {{63, 52, 48, 45}, {1002, 1005, 1009, 1020}},
            {{48, 49, 46, 45}, {1002, 1003, 1006, 1005}},
            {{49, 48, 52, 50}, {1007, 1009, 1005, 1006}},
            {{32, 31, 65, 41}, {998, 1022, 988, 989}},
            {{65, 31, 30, 64}, {1021, 987, 988, 1022}},
            {{35, 34, 31, 32}, {989, 988, 991, 992}},
            {{31, 34, 33, 30}, {987, 990, 991, 988}},
            {{38, 56, 55, 37}, {994, 1012, 1013, 995}},
            {{57, 56, 38, 39}, {996, 995, 1013, 1014}},
            {{59, 62, 40, 58}, {1015, 997, 1019, 1016}},
            {{58, 40, 37, 55}, {1012, 994, 997, 1015}},
            {{47, 46, 49, 50}, {1007, 1006, 1003, 1004}},
            {{61, 42, 43, 36}, {993, 1000, 999, 1018}},
            {{58, 55, 60, 59}, {1016, 1017, 1012, 1015}},
            {{39, 35, 61, 62}, {1019, 1018, 992, 996}},
            {{56, 57, 60, 55}, {1012, 1017, 1014, 1013}},
            {{62, 61, 36, 40}, {997, 993, 1018, 1019}},
            {{40, 36, 33, 37}, {994, 990, 993, 997}},
            {{38, 37, 33, 34}, {991, 990, 994, 995}},
            {{39, 38, 34, 35}, {992, 991, 995, 996}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {4895, 22172, 733}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child 21, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 52, .normal_base = 1027, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 6, [6] = 28, [7] = 22, [9] = 12},
            .bbox = {
                {-2085, -4853, -1315, 0}, {1322, 235, 2632, 0}, {-2677, -4853, 1907, 0},
                {-1473, -4853, -1458, 0}, {611, -4853, 3084, 0}, {-2677, 235, 1907, 0},
            },
        },
        .vertices = {
            {-1015, -4316, -213, 0}, {792, -601, 1012, 0}, {-1402, -3579, 2221, 0},
            {-1685, -3468, 968, 0}, {-430, -2848, -838, 0}, {769, -183, 1058, 0},
            {-452, -186, 2260, 0}, {506, -183, 48, 0}, {-514, -187, 1058, 0}, {-730, -186, -263, 0},
            {506, -183, 2195, 0}, {521, -602, 36, 0}, {-1728, -4196, 20, 0},
            {-1037, -3244, 2366, 0}, {521, -602, 2115, 0}, {-294, -4247, -329, 0},
            {-1206, -3804, -488, 0}, {-943, -3184, -750, 0}, {-566, -595, 895, 0},
            {-2086, -3792, 938, 0}, {-153, -2585, 951, 0}, {-470, -601, 2131, 0},
            {-1363, -3975, -75, 0}, {-559, -604, -271, 0}, {1323, -188, 1068, 0},
            {-770, -192, 2590, 0}, {789, -189, 2590, 0}, {-1231, -193, 1068, 0},
            {789, -189, -604, 0}, {-770, -192, -604, 0}, {1008, -3375, 1129, 0},
            {733, -3224, 2455, 0}, {169, -3041, 2633, 0}, {131, -4578, 1129, 0},
            {78, -4094, 2491, 0}, {-159, -3612, 2633, 0}, {-9, -4853, -224, 0},
            {-1412, -4606, 1110, 0}, {-955, -4152, 2333, 0}, {-693, -3695, 2493, 0},
            {-1203, -4833, -107, 0}, {-396, -2171, 2613, 0}, {169, -3219, -415, 0},
            {802, -3224, -267, 0}, {-1248, -2329, 284, 0}, {-1075, -3212, -1316, 0},
            {-1562, -2468, -1059, 0}, {-1617, -3029, -520, 0}, {-1493, -4244, -891, 0},
            {-1714, -4155, -785, 0}, {-1674, -3725, -369, 0}, {-282, -1989, -1003, 0},
        },
        .group0 = { {{189, 127, 0, 0}, 6}, {
            {209, -1239, 4931, 0}, {-5069, 309, 327, 0}, {4951, 45, 1178, 0}, {4906, 310, -1316, 0},
            {1305, 405, -4902, 0}, {-5006, -813, 425, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {-44, -4096, -1, 0}, {28, -4096, -36, 0}, {-19, -4096, 32, 0}, {57, -4096, -2, 0},
            {35, -4096, 26, 0}, {-19, -4096, -41, 0}, {3705, -1745, 51, 0}, {-2218, -1491, 3104, 0},
            {2237, -1565, 3053, 0}, {-3760, -1624, 47, 0}, {2255, -1591, -3026, 0},
            {-2223, -1516, -3088, 0},
        } },
        .group2 = { {{178, 178, 178, 0}, 12}, {
            {-44, -4096, -1, 0}, {28, -4096, -36, 0}, {-19, -4096, 32, 0}, {57, -4096, -2, 0},
            {35, -4096, 26, 0}, {-19, -4096, -41, 0}, {3705, -1745, 51, 0}, {-2218, -1491, 3104, 0},
            {2237, -1565, 3053, 0}, {-3760, -1624, 47, 0}, {2255, -1591, -3026, 0},
            {-2223, -1516, -3088, 0},
        } },
        .group3 = { {{168, 133, 99, 0}, 40}, {
            {1026, 2420, -3141, 0}, {3097, -2672, -212, 0}, {-3021, 261, 2753, 0},
            {-1356, 3738, -984, 0}, {1232, -3871, -522, 0}, {2016, -2401, -2636, 0},
            {-3032, 47, -2753, 0}, {1045, 3937, 429, 0}, {1279, -2570, 2921, 0},
            {-1473, 1695, -3425, 0}, {2348, -1908, 2761, 0}, {3227, -2174, 1278, 0},
            {-3185, -2538, 441, 0}, {-4069, 402, 243, 0}, {-3229, -2346, 921, 0},
            {-1559, -2881, 2459, 0}, {171, 3032, -2749, 0}, {-994, -2347, -3207, 0},
            {3893, -1265, 144, 0}, {2835, -582, 2898, 0}, {-2944, -851, 2718, 0},
            {1846, -3539, 917, 0}, {1118, -2454, 3083, 0}, {-1756, 1864, 3196, 0},
            {2069, -2744, -2228, 0}, {-1721, -3539, 1137, 0}, {-1472, -2136, 3170, 0},
            {380, 2551, 3182, 0}, {-1740, -2684, -2558, 0}, {-3250, -411, 2458, 0},
            {-2770, -2132, -2135, 0}, {2929, -734, -2767, 0}, {-2990, -1474, 2380, 0},
            {1779, -1616, -3317, 0}, {-3437, 1357, -1768, 0}, {-2531, -593, 3165, 0},
            {1243, -3799, -894, 0}, {-3681, -1770, -304, 0}, {-1374, -1127, 3690, 0},
            {1314, 679, -3820, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4373, 52), BAG2_COPY_IN(4374, 53), BAG2_COPY_IN(4372, 54),
            BAG2_COPY_IN(4370, 55), BAG2_COPY_IN(4369, 56), BAG2_COPY_IN(4371, 57),
        },
        .prims01 = {
            {{10, 14, 21, 6}, 1027, {0, 0}},
            {{8, 6, 21, 18}, 1028, {0, 0}},
            {{14, 10, 5, 1}, 1029, {0, 0}},
            {{11, 1, 5, 7}, 1030, {0, 0}},
            {{11, 7, 9, 23}, 1031, {0, 0}},
            {{18, 23, 9, 8}, 1032, {0, 0}},
        },
        .prims06 = {
            {{0, 43, 51, 4}, {1088, 1096, 1061}, {0, 0}},
            {{0, 17, 4, 45}, {1068, 1061, 1090}, {0, 0}},
            {{0, 44, 20, 4}, {1089, 1071, 1061}, {0, 0}},
            {{0, 36, 33, 30}, {1081, 1078, 1075}, {0, 0}},
            {{0, 41, 21, 14}, {1086, 1072, 1065}, {0, 0}},
            {{0, 4, 50, 47}, {1061, 1095, 1092}, {0, 0}},
            {{0, 44, 18, 20}, {1089, 1069, 1071}, {0, 0}},
            {{0, 51, 45, 4}, {1096, 1090, 1061}, {0, 0}},
            {{0, 46, 23, 18}, {1091, 1074, 1069}, {0, 0}},
            {{0, 41, 32, 20}, {1086, 1077, 1071}, {0, 0}},
            {{0, 30, 43, 36}, {1075, 1088, 1081}, {0, 0}},
            {{0, 18, 44, 46}, {1069, 1089, 1091}, {0, 0}},
            {{0, 1, 11, 43}, {1058, 1062, 1088}, {0, 0}},
            {{0, 4, 42, 43}, {1061, 1087, 1088}, {0, 0}},
            {{0, 13, 22, 0}, {1064, 1073, 1057}, {0, 0}},
            {{0, 13, 3, 22}, {1064, 1060, 1073}, {0, 0}},
            {{0, 51, 23, 46}, {1096, 1074, 1091}, {0, 0}},
            {{0, 43, 11, 51}, {1088, 1062, 1096}, {0, 0}},
            {{0, 4, 47, 44}, {1061, 1092, 1089}, {0, 0}},
            {{0, 42, 20, 32}, {1087, 1071, 1077}, {0, 0}},
            {{0, 11, 23, 51}, {1062, 1074, 1096}, {0, 0}},
            {{0, 18, 21, 41}, {1069, 1072, 1086}, {0, 0}},
            {{0, 20, 42, 4}, {1071, 1087, 1061}, {0, 0}},
            {{0, 41, 20, 18}, {1086, 1071, 1069}, {0, 0}},
            {{0, 43, 30, 1}, {1088, 1075, 1058}, {0, 0}},
            {{0, 47, 46, 44}, {1092, 1091, 1089}, {0, 0}},
            {{0, 0, 39, 13}, {1057, 1084, 1064}, {0, 0}},
            {{0, 46, 45, 51}, {1091, 1090, 1096}, {0, 0}},
        },
        .prims07 = {
            {{35, 15, 42, 32}, {1077, 1087, 1066, 1080}},
            {{17, 16, 50, 4}, {1061, 1095, 1067, 1068}},
            {{17, 45, 48, 16}, {1067, 1093, 1090, 1068}},
            {{48, 45, 46, 49}, {1094, 1091, 1090, 1093}},
            {{49, 50, 16, 48}, {1093, 1067, 1095, 1094}},
            {{32, 41, 14, 31}, {1076, 1065, 1086, 1077}},
            {{14, 1, 30, 31}, {1076, 1075, 1058, 1065}},
            {{35, 32, 31, 34}, {1079, 1076, 1077, 1080}},
            {{31, 30, 33, 34}, {1079, 1078, 1075, 1076}},
            {{38, 37, 19, 2}, {1059, 1070, 1082, 1083}},
            {{13, 39, 38, 2}, {1059, 1083, 1084, 1064}},
            {{22, 12, 40, 0}, {1057, 1085, 1063, 1073}},
            {{12, 19, 37, 40}, {1085, 1082, 1070, 1063}},
            {{47, 50, 49, 46}, {1091, 1094, 1095, 1092}},
            {{15, 36, 43, 42}, {1087, 1088, 1081, 1066}},
            {{12, 22, 3, 19}, {1070, 1060, 1073, 1063}},
            {{39, 0, 15, 35}, {1080, 1066, 1057, 1084}},
            {{2, 19, 3, 13}, {1064, 1060, 1070, 1059}},
            {{0, 40, 36, 15}, {1066, 1081, 1085, 1057}},
            {{40, 37, 33, 36}, {1081, 1078, 1082, 1085}},
            {{38, 34, 33, 37}, {1082, 1078, 1079, 1083}},
            {{39, 35, 34, 38}, {1083, 1079, 1080, 1084}},
        },
        .prims09 = {
            {{10, 26, 24, 5}, {1033, 1039, 1041, 1038}, {1045, 1051, 1053, 1050}, {{154, 95}, {154, 119}, {109, 120}, {109, 95}}, 0x00, 3, {0, 0}},
            {{6, 8, 27, 25}, {1040, 1042, 1036, 1034}, {1052, 1054, 1048, 1046}, {{154, 119}, {109, 120}, {109, 95}, {154, 95}}, 0x00, 3, {0, 0}},
            {{9, 29, 27, 8}, {1036, 1042, 1044, 1037}, {1048, 1054, 1056, 1049}, {{154, 95}, {154, 119}, {109, 120}, {109, 95}}, 0x00, 3, {0, 0}},
            {{6, 25, 26, 10}, {1038, 1041, 1040, 1034}, {1050, 1053, 1052, 1046}, {{154, 95}, {154, 119}, {109, 120}, {109, 95}}, 0x00, 3, {0, 0}},
            {{7, 5, 24, 28}, {1043, 1039, 1033, 1035}, {1055, 1051, 1045, 1047}, {{154, 119}, {109, 120}, {109, 95}, {154, 95}}, 0x00, 3, {0, 0}},
            {{9, 7, 28, 29}, {1044, 1043, 1035, 1037}, {1056, 1055, 1047, 1049}, {{154, 119}, {109, 120}, {109, 95}, {154, 95}}, 0x00, 3, {0, 0}},
            {{56, 53, 25, 27}, {1042, 1040, 888, 883}, {1054, 1052, 894, 889}, {{154, 119}, {109, 120}, {109, 95}, {154, 95}}, 0x00, 3, {0, 0}},
            {{52, 54, 24, 26}, {1041, 1039, 886, 887}, {1053, 1051, 892, 893}, {{154, 119}, {109, 120}, {109, 95}, {154, 95}}, 0x00, 3, {0, 0}},
            {{55, 56, 27, 29}, {1044, 1042, 883, 884}, {1056, 1054, 889, 890}, {{154, 119}, {109, 120}, {109, 95}, {154, 95}}, 0x00, 3, {0, 0}},
            {{52, 26, 25, 53}, {888, 1040, 1041, 887}, {894, 1052, 1053, 893}, {{154, 95}, {154, 119}, {109, 120}, {109, 95}}, 0x00, 3, {0, 0}},
            {{57, 28, 24, 54}, {886, 1039, 1043, 885}, {892, 1051, 1055, 891}, {{154, 95}, {154, 119}, {109, 120}, {109, 95}}, 0x00, 3, {0, 0}},
            {{57, 55, 29, 28}, {1043, 1044, 884, 885}, {1055, 1056, 890, 891}, {{154, 119}, {109, 120}, {109, 95}, {154, 95}}, 0x00, 3, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-9790, 0, 0}, 0},
    },
    /* node 21: type 1, parent 20, next sibling -1, first child 22, next root -1 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 70, .normal_base = 1097, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[0] = 2, [1] = 17, [6] = 32, [7] = 26, [9] = 12},
            .bbox = {
                {-1536, -6423, -1678, 0}, {1545, 60, 2846, 0}, {-1587, -6423, 2841, 0},
                {-1127, -6423, -1824, 0}, {1241, -6423, 3120, 0}, {-1587, 60, 2841, 0},
            },
        },
        .vertices = {
            {973, -566, -1211, 0}, {1545, -566, 29, 0}, {-782, -569, -1275, 0},
            {-911, -569, 1394, 0}, {-1306, -570, 65, 0}, {769, -357, -38, 0},
            {-452, -360, -1240, 0}, {506, -358, 973, 0}, {-514, -361, -38, 0},
            {-730, -360, 1283, 0}, {506, -358, -1174, 0}, {545, -566, 967, 0},
            {-800, -569, 1253, 0}, {-554, -570, -38, 0}, {807, -566, -38, 0}, {545, -566, -1160, 0},
            {-523, -569, -1193, 0}, {1546, -731, 29, 0}, {987, -731, -1230, 0},
            {-1314, -735, 65, 0}, {-795, -734, -1294, 0}, {933, -731, 1444, 0},
            {-914, -734, 1392, 0}, {931, -566, 1446, 0}, {1323, -362, -47, 0},
            {-770, -366, -1569, 0}, {789, -363, -1569, 0}, {-1231, -367, -47, 0},
            {789, -363, 1625, 0}, {-770, -366, 1625, 0}, {856, -3201, -1501, 0},
            {352, -3018, -1678, 0}, {286, -4040, -1582, 0}, {-125, -3623, -1598, 0},
            {423, -3219, 606, 0}, {-105, -3957, 590, 0}, {-736, -4104, -1199, 0},
            {-399, -3530, -1539, 0}, {-1253, -3405, 207, 0}, {-776, -3187, 422, 0},
            {-402, -2149, -1659, 0}, {352, -3197, 1248, 0}, {985, -3201, 1100, 0},
            {-905, -2306, 671, 0}, {-1087, -2822, 1611, 0}, {-1151, -1862, 1864, 0},
            {578, -4057, 540, 0}, {702, -6129, 1045, 0}, {1092, -6376, 1155, 0},
            {-333, -2988, 1596, 0}, {359, -2562, 3, 0}, {-946, -3398, -1267, 0},
            {-487, -3210, -1412, 0}, {-1040, -4115, 390, 0}, {-617, -3778, 581, 0},
            {1088, -3277, 463, 0}, {96, -4536, 452, 0}, {-287, -2069, 1849, 0},
            {773, -6152, 570, 0}, {1195, -6423, 517, 0}, {-1537, -3913, 2847, 0},
            {-1359, -3915, 2287, 0}, {-838, -4032, 2277, 0}, {-925, -4059, 2836, 0},
            {792, -775, 8, 0}, {521, -776, -1212, 0}, {521, -776, 984, 0}, {-566, -769, 126, 0},
            {-470, -775, -1166, 0}, {-860, -778, 1236, 0},
        },
        .group0 = { {{189, 127, 0, 0}, 19}, {
            {182, 592, -5051, 0}, {-4732, 405, -1828, 0}, {-9, 5089, 6, 0}, {4626, 333, -2094, 0},
            {-2, 5089, -3, 0}, {-1, 5089, 3, 0}, {-10, 5089, -20, 0}, {1, 5089, -3, 0},
            {0, 5089, 3, 0}, {52, -5041, 694, 0}, {371, -5074, -121, 0}, {-341, -5077, -68, 0},
            {148, -3183, -3968, 0}, {4670, 23, 2023, 0}, {338, -5076, 122, 0}, {-491, -5065, 3, 0},
            {-4874, 146, 1458, 0}, {-143, -55, 5087, 0}, {-66, -4894, -1395, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {-44, -4096, 1, 0}, {28, -4096, 36, 0}, {-19, -4096, -32, 0}, {57, -4096, 2, 0},
            {35, -4096, -26, 0}, {-19, -4096, 41, 0}, {3705, -1745, -51, 0},
            {-2218, -1491, -3104, 0}, {2237, -1565, -3053, 0}, {-3760, -1624, -47, 0},
            {2255, -1591, 3026, 0}, {-2223, -1516, 3088, 0},
        } },
        .group2 = { {{178, 178, 178, 0}, 12}, {
            {-44, -4096, 1, 0}, {28, -4096, 36, 0}, {-19, -4096, -32, 0}, {57, -4096, 2, 0},
            {35, -4096, -26, 0}, {-19, -4096, 41, 0}, {3705, -1745, -51, 0},
            {-2218, -1491, -3104, 0}, {2237, -1565, -3053, 0}, {-3760, -1624, -47, 0},
            {2255, -1591, 3026, 0}, {-2223, -1516, 3088, 0},
        } },
        .group3 = { {{168, 133, 99, 0}, 46}, {
            {4032, 722, 53, 0}, {-2725, 304, -3043, 0}, {2844, 178, 2942, 0},
            {-3934, 1057, -424, 0}, {-2719, 615, 3001, 0}, {2622, 52, -3147, 0},
            {3315, -235, -2395, 0}, {-3466, -90, -2180, 0}, {1450, -2880, -2526, 0},
            {-1236, 2077, -3307, 0}, {-4008, 105, 838, 0}, {-916, 1798, 3565, 0},
            {-2069, -2755, -2215, 0}, {366, 1585, -3759, 0}, {-3624, 1434, 1258, 0},
            {263, 3290, 2425, 0}, {-3414, -909, -2073, 0}, {-2045, -1870, 3016, 0},
            {3169, 147, 2590, 0}, {-2991, -1761, -2175, 0}, {-2838, -1715, -2405, 0},
            {-3831, 1205, 806, 0}, {-1134, -3736, -1238, 0}, {-3735, -1536, 684, 0},
            {607, -1569, 3735, 0}, {1240, -3835, -730, 0}, {-3347, -2194, -872, 0},
            {-2947, 720, -2753, 0}, {443, 3523, -2042, 0}, {-2751, -2142, 2150, 0},
            {1280, 1789, 3455, 0}, {3972, -323, -948, 0}, {317, -3739, 1642, 0},
            {1676, 500, 3704, 0}, {-3079, -1806, -2008, 0}, {1073, -2735, -2854, 0},
            {-3368, -1678, 1619, 0}, {-2193, -2645, -2230, 0}, {942, -3624, -1660, 0},
            {2975, -1794, 2170, 0}, {4049, 615, 80, 0}, {1925, 1097, -3445, 0},
            {2591, 1256, 2913, 0}, {-3930, -392, -1086, 0}, {-2867, 861, -2796, 0},
            {-1424, 2236, 3122, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3605, 70), BAG2_COPY_IN(3606, 71), BAG2_COPY_IN(3604, 72),
            BAG2_COPY_IN(3602, 73), BAG2_COPY_IN(3601, 74), BAG2_COPY_IN(3603, 75),
        },
        .prims00 = {
            {{0, 65, 18, 20}, 1109, {0, 0}},
            {{0, 20, 68, 65}, 1115, {0, 0}},
        },
        .prims01 = {
            {{0, 2, 20, 18}, 1097, {0, 0}},
            {{4, 19, 20, 2}, 1098, {0, 0}},
            {{12, 11, 23, 3}, 1099, {0, 0}},
            {{1, 0, 18, 17}, 1100, {0, 0}},
            {{12, 3, 4, 13}, 1101, {0, 0}},
            {{16, 13, 4, 2}, 1102, {0, 0}},
            {{15, 16, 2, 0}, 1103, {0, 0}},
            {{15, 0, 1, 14}, 1104, {0, 0}},
            {{11, 14, 1, 23}, 1105, {0, 0}},
            {{69, 22, 21, 66}, 1106, {0, 0}},
            {{65, 64, 17, 18}, 1107, {0, 0}},
            {{68, 20, 19, 67}, 1108, {0, 0}},
            {{17, 21, 23, 1}, 1110, {0, 0}},
            {{66, 21, 17, 64}, 1111, {0, 0}},
            {{69, 67, 19, 22}, 1112, {0, 0}},
            {{22, 19, 4, 3}, 1113, {0, 0}},
            {{23, 21, 22, 3}, 1114, {0, 0}},
        },
        .prims06 = {
            {{0, 49, 62, 63}, {1165, 1178, 1179}, {0, 0}},
            {{0, 63, 57, 49}, {1179, 1173, 1165}, {0, 0}},
            {{0, 65, 68, 40}, {1181, 1184, 1156}, {0, 0}},
            {{0, 49, 50, 43}, {1165, 1166, 1159}, {0, 0}},
            {{0, 43, 44, 49}, {1159, 1160, 1165}, {0, 0}},
            {{0, 45, 69, 57}, {1161, 1185, 1173}, {0, 0}},
            {{0, 45, 43, 67}, {1161, 1159, 1183}, {0, 0}},
            {{0, 50, 67, 43}, {1166, 1183, 1159}, {0, 0}},
            {{0, 30, 55, 64}, {1146, 1171, 1180}, {0, 0}},
            {{0, 36, 53, 56}, {1152, 1169, 1172}, {0, 0}},
            {{0, 37, 52, 51}, {1153, 1168, 1167}, {0, 0}},
            {{0, 50, 31, 40}, {1166, 1147, 1156}, {0, 0}},
            {{0, 32, 56, 46}, {1148, 1172, 1162}, {0, 0}},
            {{0, 67, 69, 45}, {1183, 1185, 1161}, {0, 0}},
            {{0, 42, 66, 64}, {1158, 1182, 1180}, {0, 0}},
            {{0, 42, 41, 57}, {1158, 1157, 1173}, {0, 0}},
            {{0, 64, 65, 30}, {1180, 1181, 1146}, {0, 0}},
            {{0, 51, 36, 37}, {1167, 1152, 1153}, {0, 0}},
            {{0, 41, 49, 57}, {1157, 1165, 1173}, {0, 0}},
            {{0, 57, 66, 42}, {1173, 1182, 1158}, {0, 0}},
            {{0, 31, 50, 34}, {1147, 1166, 1150}, {0, 0}},
            {{0, 57, 69, 66}, {1173, 1185, 1182}, {0, 0}},
            {{0, 40, 68, 67}, {1156, 1184, 1183}, {0, 0}},
            {{0, 45, 44, 43}, {1161, 1160, 1159}, {0, 0}},
            {{0, 49, 41, 50}, {1165, 1157, 1166}, {0, 0}},
            {{0, 41, 42, 48}, {1157, 1158, 1164}, {0, 0}},
            {{0, 34, 50, 41}, {1150, 1166, 1157}, {0, 0}},
            {{0, 67, 50, 40}, {1183, 1166, 1156}, {0, 0}},
            {{0, 64, 55, 42}, {1180, 1171, 1158}, {0, 0}},
            {{0, 56, 32, 36}, {1172, 1148, 1152}, {0, 0}},
            {{0, 48, 47, 41}, {1164, 1163, 1157}, {0, 0}},
            {{0, 47, 58, 46}, {1163, 1174, 1162}, {0, 0}},
        },
        .prims07 = {
            {{7, 11, 12, 9}, {1144, 1144, 1142, 1142}},
            {{13, 8, 9, 12}, {1144, 1144, 1143, 1143}},
            {{13, 16, 6, 8}, {1143, 1141, 1141, 1143}},
            {{10, 6, 16, 15}, {1145, 1141, 1141, 1145}},
            {{15, 14, 5, 10}, {1145, 1140, 1140, 1145}},
            {{11, 7, 5, 14}, {1140, 1140, 1142, 1142}},
            {{61, 62, 49, 44}, {1160, 1165, 1178, 1177}},
            {{60, 45, 57, 63}, {1179, 1173, 1161, 1176}},
            {{61, 44, 45, 60}, {1176, 1161, 1160, 1177}},
            {{31, 30, 65, 40}, {1156, 1181, 1146, 1147}},
            {{31, 33, 32, 30}, {1146, 1148, 1149, 1147}},
            {{61, 60, 63, 62}, {1178, 1179, 1176, 1177}},
            {{52, 37, 54, 39}, {1155, 1170, 1153, 1168}},
            {{51, 38, 53, 36}, {1152, 1169, 1154, 1167}},
            {{55, 30, 32, 46}, {1162, 1148, 1146, 1171}},
            {{34, 41, 47, 46}, {1162, 1163, 1157, 1150}},
            {{54, 53, 38, 39}, {1155, 1154, 1169, 1170}},
            {{33, 37, 36, 32}, {1148, 1152, 1153, 1149}},
            {{33, 31, 34, 35}, {1151, 1150, 1147, 1149}},
            {{37, 33, 35, 54}, {1170, 1151, 1149, 1153}},
            {{51, 52, 39, 38}, {1154, 1155, 1168, 1167}},
            {{56, 35, 34, 46}, {1162, 1150, 1151, 1172}},
            {{58, 59, 55, 46}, {1162, 1171, 1175, 1174}},
            {{47, 48, 59, 58}, {1174, 1175, 1164, 1163}},
            {{54, 35, 56, 53}, {1169, 1172, 1151, 1170}},
            {{59, 48, 42, 55}, {1171, 1158, 1164, 1175}},
        },
        .prims09 = {
            {{10, 5, 24, 26}, {1124, 1122, 1116, 1121}, {1136, 1134, 1128, 1133}, {{107, 119}, {167, 119}, {159, 95}, {121, 94}}, 0x00, 3, {0, 0}},
            {{6, 25, 27, 8}, {1119, 1125, 1123, 1117}, {1131, 1137, 1135, 1129}, {{121, 94}, {107, 119}, {167, 119}, {159, 95}}, 0x00, 3, {0, 0}},
            {{9, 8, 27, 29}, {1127, 1125, 1119, 1120}, {1139, 1137, 1131, 1132}, {{107, 119}, {167, 119}, {159, 95}, {121, 94}}, 0x00, 3, {0, 0}},
            {{6, 10, 26, 25}, {1123, 1124, 1121, 1117}, {1135, 1136, 1133, 1129}, {{107, 119}, {167, 119}, {159, 95}, {121, 94}}, 0x00, 3, {0, 0}},
            {{7, 28, 24, 5}, {1116, 1122, 1126, 1118}, {1128, 1134, 1138, 1130}, {{121, 94}, {107, 119}, {167, 119}, {159, 95}}, 0x00, 3, {0, 0}},
            {{9, 29, 28, 7}, {1118, 1126, 1127, 1120}, {1130, 1138, 1139, 1132}, {{121, 94}, {107, 119}, {167, 119}, {159, 95}}, 0x00, 3, {0, 0}},
            {{74, 27, 25, 71}, {739, 1123, 1125, 734}, {745, 1135, 1137, 740}, {{121, 94}, {107, 119}, {167, 119}, {159, 95}}, 0x00, 3, {0, 0}},
            {{70, 26, 24, 72}, {737, 1122, 1124, 738}, {743, 1134, 1136, 744}, {{121, 94}, {107, 119}, {167, 119}, {159, 95}}, 0x00, 3, {0, 0}},
            {{73, 29, 27, 74}, {734, 1125, 1127, 735}, {740, 1137, 1139, 741}, {{121, 94}, {107, 119}, {167, 119}, {159, 95}}, 0x00, 3, {0, 0}},
            {{70, 71, 25, 26}, {1124, 1123, 739, 738}, {1136, 1135, 745, 744}, {{107, 119}, {167, 119}, {159, 95}, {121, 94}}, 0x00, 3, {0, 0}},
            {{75, 72, 24, 28}, {1126, 1122, 737, 736}, {1138, 1134, 743, 742}, {{107, 119}, {167, 119}, {159, 95}, {121, 94}}, 0x00, 3, {0, 0}},
            {{75, 28, 29, 73}, {735, 1127, 1126, 736}, {741, 1139, 1138, 742}, {{121, 94}, {107, 119}, {167, 119}, {159, 95}}, 0x00, 3, {0, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-9790, 174, 1020}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 52, .normal_base = 1186, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 6, [6] = 32, [7] = 20, [9] = 12},
            .bbox = {
                {-1536, -6423, -2846, 0}, {1322, 60, 1678, 0}, {-1587, -6423, -2840, 0},
                {928, -6423, -3150, 0}, {-1009, -6423, 1846, 0}, {-1587, 60, -2840, 0},
            },
        },
        .vertices = {
            {1195, -6423, -517, 0}, {-1359, -3915, -2287, 0}, {-860, -778, -1236, 0},
            {521, -776, 1212, 0}, {-566, -769, -126, 0}, {769, -357, 38, 0}, {-452, -360, 1240, 0},
            {506, -358, -973, 0}, {-514, -361, 38, 0}, {-730, -360, -1283, 0}, {506, -358, 1174, 0},
            {96, -4536, -452, 0}, {-287, -2069, -1849, 0}, {1088, -3277, -463, 0},
            {-617, -3778, -581, 0}, {-487, -3210, 1412, 0}, {-1040, -4115, -390, 0},
            {-1537, -3913, -2847, 0}, {773, -6152, -570, 0}, {521, -776, -984, 0},
            {-470, -775, 1166, 0}, {-838, -4032, -2277, 0}, {792, -775, -8, 0},
            {-925, -4059, -2836, 0}, {1323, -362, 47, 0}, {-770, -366, 1569, 0},
            {789, -363, 1569, 0}, {-1231, -367, 47, 0}, {789, -363, -1625, 0},
            {-770, -366, -1625, 0}, {856, -3201, 1501, 0}, {352, -3018, 1678, 0},
            {286, -4040, 1582, 0}, {-125, -3623, 1598, 0}, {423, -3219, -606, 0},
            {-105, -3957, -590, 0}, {-736, -4104, 1199, 0}, {-399, -3530, 1539, 0},
            {-1253, -3405, -207, 0}, {-776, -3187, -422, 0}, {-402, -2149, 1659, 0},
            {352, -3197, -1248, 0}, {985, -3201, -1100, 0}, {-905, -2306, -671, 0},
            {-1087, -2822, -1611, 0}, {-1151, -1862, -1864, 0}, {578, -4057, -540, 0},
            {702, -6129, -1045, 0}, {1092, -6376, -1155, 0}, {-333, -2988, -1596, 0},
            {359, -2562, -3, 0}, {-946, -3398, 1267, 0},
        },
        .group0 = { {{189, 127, 0, 0}, 6}, {
            {51, -220, 5084, 0}, {-5068, 333, 320, 0}, {4959, 212, 1121, 0}, {4906, 310, -1316, 0},
            {1067, -354, -4963, 0}, {-4896, 933, 1026, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {-44, -4096, -1, 0}, {28, -4096, -36, 0}, {1, -4093, -165, 0}, {-94, -4095, -2, 0},
            {-71, -4093, -127, 0}, {-19, -4096, -41, 0}, {3705, -1745, 51, 0},
            {-2218, -1491, 3104, 0}, {2237, -1565, 3053, 0}, {-3760, -1624, 47, 0},
            {2255, -1591, -3026, 0}, {-2223, -1516, -3088, 0},
        } },
        .group2 = { {{178, 178, 178, 0}, 12}, {
            {-44, -4096, -1, 0}, {28, -4096, -36, 0}, {1, -4093, -165, 0}, {-94, -4095, -2, 0},
            {-71, -4093, -127, 0}, {-19, -4096, -41, 0}, {3705, -1745, 51, 0},
            {-2218, -1491, 3104, 0}, {2237, -1565, 3053, 0}, {-3760, -1624, 47, 0},
            {2255, -1591, -3026, 0}, {-2223, -1516, -3088, 0},
        } },
        .group3 = { {{168, 133, 99, 0}, 40}, {
            {1073, -2735, 2854, 0}, {-2193, -2645, 2230, 0}, {-1424, 2236, -3122, 0},
            {1775, 853, 3591, 0}, {-3869, -200, 1329, 0}, {317, -3739, -1642, 0},
            {1676, 500, -3704, 0}, {3972, -323, 948, 0}, {1280, 1789, -3455, 0},
            {443, 3523, 2042, 0}, {-2751, -2142, -2150, 0}, {-3368, -1678, -1619, 0},
            {-3079, -1806, 2008, 0}, {2591, 1256, -2913, 0}, {-2564, 671, 3123, 0},
            {942, -3624, 1660, 0}, {4049, 554, 283, 0}, {2975, -1794, -2170, 0},
            {3315, -235, 2395, 0}, {-3466, -90, 2180, 0}, {1450, -2880, 2526, 0},
            {-1236, 2077, 3307, 0}, {-4008, 105, -838, 0}, {-916, 1798, -3565, 0},
            {-2069, -2755, 2215, 0}, {366, 1585, 3759, 0}, {-3624, 1434, -1258, 0},
            {263, 3290, -2425, 0}, {-3414, -909, 2073, 0}, {-2045, -1870, -3016, 0},
            {3169, 147, -2590, 0}, {-2991, -1761, 2175, 0}, {-2838, -1715, 2405, 0},
            {-3831, 1205, -806, 0}, {-1134, -3736, 1238, 0}, {-3735, -1536, -684, 0},
            {607, -1569, -3735, 0}, {1240, -3835, 730, 0}, {-3347, -2194, 872, 0},
            {-2947, 720, 2753, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4373, 52), BAG2_COPY_IN(4374, 53), BAG2_COPY_IN(4372, 54),
            BAG2_COPY_IN(4370, 55), BAG2_COPY_IN(4369, 56), BAG2_COPY_IN(4371, 57),
        },
        .prims01 = {
            {{10, 3, 20, 6}, 1186, {0, 0}},
            {{8, 6, 20, 4}, 1187, {0, 0}},
            {{5, 22, 3, 10}, 1188, {0, 0}},
            {{19, 22, 5, 7}, 1189, {0, 0}},
            {{7, 9, 2, 19}, 1190, {0, 0}},
            {{4, 2, 9, 8}, 1191, {0, 0}},
        },
        .prims06 = {
            {{0, 23, 21, 49}, {1233, 1231, 1253}, {0, 0}},
            {{0, 49, 12, 23}, {1253, 1222, 1233}, {0, 0}},
            {{0, 40, 20, 3}, {1244, 1230, 1219}, {0, 0}},
            {{0, 43, 50, 49}, {1247, 1254, 1253}, {0, 0}},
            {{0, 49, 44, 43}, {1253, 1248, 1247}, {0, 0}},
            {{0, 12, 2, 45}, {1222, 1218, 1249}, {0, 0}},
            {{0, 4, 43, 45}, {1220, 1247, 1249}, {0, 0}},
            {{0, 43, 4, 50}, {1247, 1220, 1254}, {0, 0}},
            {{0, 22, 13, 30}, {1232, 1223, 1234}, {0, 0}},
            {{0, 11, 16, 36}, {1221, 1226, 1240}, {0, 0}},
            {{0, 51, 15, 37}, {1255, 1225, 1241}, {0, 0}},
            {{0, 40, 31, 50}, {1244, 1235, 1254}, {0, 0}},
            {{0, 46, 11, 32}, {1250, 1221, 1236}, {0, 0}},
            {{0, 45, 2, 4}, {1249, 1218, 1220}, {0, 0}},
            {{0, 22, 19, 42}, {1232, 1229, 1246}, {0, 0}},
            {{0, 12, 41, 42}, {1222, 1245, 1246}, {0, 0}},
            {{0, 30, 3, 22}, {1234, 1219, 1232}, {0, 0}},
            {{0, 37, 36, 51}, {1241, 1240, 1255}, {0, 0}},
            {{0, 12, 49, 41}, {1222, 1253, 1245}, {0, 0}},
            {{0, 42, 19, 12}, {1246, 1229, 1222}, {0, 0}},
            {{0, 34, 50, 31}, {1238, 1254, 1235}, {0, 0}},
            {{0, 19, 2, 12}, {1229, 1218, 1222}, {0, 0}},
            {{0, 4, 20, 40}, {1220, 1230, 1244}, {0, 0}},
            {{0, 43, 44, 45}, {1247, 1248, 1249}, {0, 0}},
            {{0, 50, 41, 49}, {1254, 1245, 1253}, {0, 0}},
            {{0, 48, 42, 41}, {1252, 1246, 1245}, {0, 0}},
            {{0, 41, 50, 34}, {1245, 1254, 1238}, {0, 0}},
            {{0, 40, 50, 4}, {1244, 1254, 1220}, {0, 0}},
            {{0, 42, 13, 22}, {1246, 1223, 1232}, {0, 0}},
            {{0, 36, 32, 11}, {1240, 1236, 1221}, {0, 0}},
            {{0, 41, 47, 48}, {1245, 1251, 1252}, {0, 0}},
            {{0, 46, 18, 47}, {1250, 1228, 1251}, {0, 0}},
        },
        .prims07 = {
            {{1, 44, 49, 21}, {1231, 1253, 1248, 1217}},
            {{17, 23, 12, 45}, {1249, 1222, 1233, 1227}},
            {{1, 17, 45, 44}, {1248, 1249, 1227, 1217}},
            {{31, 40, 3, 30}, {1234, 1219, 1244, 1235}},
            {{31, 30, 32, 33}, {1237, 1236, 1234, 1235}},
            {{1, 21, 23, 17}, {1227, 1233, 1231, 1217}},
            {{15, 39, 14, 37}, {1241, 1224, 1243, 1225}},
            {{51, 36, 16, 38}, {1242, 1226, 1240, 1255}},
            {{13, 46, 32, 30}, {1234, 1236, 1250, 1223}},
            {{34, 46, 47, 41}, {1245, 1251, 1250, 1238}},
            {{14, 39, 38, 16}, {1226, 1242, 1243, 1224}},
            {{33, 32, 36, 37}, {1241, 1240, 1236, 1237}},
            {{33, 35, 34, 31}, {1235, 1238, 1239, 1237}},
            {{37, 14, 35, 33}, {1237, 1239, 1224, 1241}},
            {{51, 38, 39, 15}, {1225, 1243, 1242, 1255}},
            {{11, 46, 34, 35}, {1239, 1238, 1250, 1221}},
            {{18, 46, 13, 0}, {1216, 1223, 1250, 1228}},
            {{47, 18, 0, 48}, {1252, 1216, 1228, 1251}},
            {{14, 16, 11, 35}, {1239, 1221, 1226, 1224}},
            {{0, 13, 42, 48}, {1252, 1246, 1223, 1216}},
        },
        .prims09 = {
            {{10, 26, 24, 5}, {1192, 1198, 1200, 1197}, {1204, 1210, 1212, 1209}, {{159, 95}, {167, 119}, {107, 119}, {121, 94}}, 0x00, 3, {0, 0}},
            {{6, 8, 27, 25}, {1199, 1201, 1195, 1193}, {1211, 1213, 1207, 1205}, {{167, 119}, {107, 119}, {121, 94}, {159, 95}}, 0x00, 3, {0, 0}},
            {{9, 29, 27, 8}, {1195, 1201, 1203, 1196}, {1207, 1213, 1215, 1208}, {{159, 95}, {167, 119}, {107, 119}, {121, 94}}, 0x00, 3, {0, 0}},
            {{6, 25, 26, 10}, {1197, 1200, 1199, 1193}, {1209, 1212, 1211, 1205}, {{159, 95}, {167, 119}, {107, 119}, {121, 94}}, 0x00, 3, {0, 0}},
            {{7, 5, 24, 28}, {1202, 1198, 1192, 1194}, {1214, 1210, 1204, 1206}, {{167, 119}, {107, 119}, {121, 94}, {159, 95}}, 0x00, 3, {0, 0}},
            {{9, 7, 28, 29}, {1203, 1202, 1194, 1196}, {1215, 1214, 1206, 1208}, {{167, 119}, {107, 119}, {121, 94}, {159, 95}}, 0x00, 3, {0, 0}},
            {{56, 53, 25, 27}, {1201, 1199, 888, 883}, {1213, 1211, 894, 889}, {{167, 119}, {107, 119}, {121, 94}, {159, 95}}, 0x00, 3, {0, 0}},
            {{52, 54, 24, 26}, {1200, 1198, 886, 887}, {1212, 1210, 892, 893}, {{167, 119}, {107, 119}, {121, 94}, {159, 95}}, 0x00, 3, {0, 0}},
            {{55, 56, 27, 29}, {1203, 1201, 883, 884}, {1215, 1213, 889, 890}, {{167, 119}, {107, 119}, {121, 94}, {159, 95}}, 0x00, 3, {0, 0}},
            {{52, 26, 25, 53}, {888, 1199, 1200, 887}, {894, 1211, 1212, 893}, {{159, 95}, {167, 119}, {107, 119}, {121, 94}}, 0x00, 3, {0, 0}},
            {{57, 28, 24, 54}, {886, 1198, 1202, 885}, {892, 1210, 1214, 891}, {{159, 95}, {167, 119}, {107, 119}, {121, 94}}, 0x00, 3, {0, 0}},
            {{57, 55, 29, 28}, {1202, 1203, 884, 885}, {1214, 1215, 890, 891}, {{167, 119}, {107, 119}, {121, 94}, {159, 95}}, 0x00, 3, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-9790, 0, 0}, 0},
    },
    /* node 23: type 1, parent 22, next sibling -1, first child 24, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 107, .normal_base = 1256, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 18, [5] = 12, [6] = 51, [7] = 42, [10] = 2, [11] = 14},
            .bbox = {
                {-3196, -4578, -4182, 0}, {2609, 235, 7507, 0}, {-3608, -4578, 6933, 0},
                {-1625, -4578, -4493, 0}, {2037, -4578, 7913, 0}, {-3608, 235, 6933, 0},
            },
        },
        .vertices = {
            {-3197, -3912, 4563, 0}, {-3197, -3467, 4617, 0}, {-2411, -3714, 6631, 0},
            {2610, -3912, 4563, 0}, {1739, -3665, 2549, 0}, {1739, -3220, 2604, 0},
            {98, -3573, 1801, 0}, {-2319, -3220, 2604, 0}, {170, -2412, -4088, 0},
            {170, -2841, -4182, 0}, {-712, -2841, -4182, 0}, {-712, -2412, -4088, 0},
            {973, -392, -2232, 0}, {1545, -392, -991, 0}, {-782, -395, -2296, 0},
            {-911, -395, 374, 0}, {-1306, -396, -956, 0}, {769, -183, -1058, 0},
            {-452, -186, -2260, 0}, {506, -183, -48, 0}, {-513, -187, -1058, 0},
            {-730, -186, 263, 0}, {506, -183, -2195, 0}, {545, -392, -53, 0}, {-718, -395, 287, 0},
            {-554, -396, -1058, 0}, {808, -392, -1058, 0}, {545, -392, -2180, 0},
            {-522, -395, -2311, 0}, {1546, -556, -991, 0}, {987, -557, -2251, 0},
            {-1314, -561, -956, 0}, {-795, -560, -2315, 0}, {933, -557, 424, 0},
            {931, -392, 426, 0}, {1323, -188, -1068, 0}, {-770, -192, -2590, 0},
            {789, -189, -2590, 0}, {-1231, -193, -1068, 0}, {789, -189, 604, 0},
            {-770, -192, 604, 0}, {1008, -3375, -1129, 0}, {865, -3224, -2455, 0},
            {131, -4578, -1129, 0}, {78, -4094, -2491, 0}, {-9, -4345, 224, 0},
            {-1770, -4003, -1439, 0}, {-1463, -3865, -2333, 0}, {-1695, -3872, -222, 0},
            {802, -3224, 267, 0}, {-1119, -2822, 816, 0}, {-1058, -3519, 637, 0},
            {-1843, -2764, -1267, 0}, {-1610, -2685, -2210, 0}, {-1862, -2902, -302, 0},
            {792, -601, -1012, 0}, {521, -602, -2115, 0}, {521, -602, -36, 0},
            {-470, -601, -2131, 0}, {-1177, -2656, -848, 0}, {-693, -3374, 261, 0},
            {-693, -2915, 256, 0}, {106, -3428, 677, 0}, {-712, -2579, -2773, 0},
            {170, -2579, -2966, 0}, {170, -3016, -3061, 0}, {-712, -3016, -2867, 0},
            {-282, -1989, 1003, 0}, {-302, -3816, 7507, 0}, {1808, -3714, 6631, 0},
            {2610, -3467, 4617, 0}, {-678, -3128, 1855, 0}, {-2411, -4158, 6576, 0},
            {-302, -4261, 7453, 0}, {1808, -4158, 6576, 0}, {98, -3128, 1855, 0},
            {-2319, -3665, 2549, 0}, {-678, -3573, 1801, 0}, {-914, -560, 372, 0},
            {-1248, -1905, -284, 0}, {-1155, -2468, 1133, 0}, {-1189, -3677, 1059, 0},
            {441, -2502, 772, 0}, {-565, -595, -895, 0}, {-559, -604, 271, 0},
            {170, -2656, -848, 0}, {-693, -3428, 677, 0}, {-693, -2977, 772, 0},
            {106, -2977, 772, 0}, {-693, -3097, 1582, 0}, {-693, -3532, 1538, 0},
            {-3049, -3609, 5771, 0}, {-3049, -4053, 5713, 0}, {-3019, -3345, 3620, 0},
            {-3019, -3789, 3562, 0}, {-1449, -3795, 7292, 0}, {-1449, -4240, 7234, 0},
            {805, -3795, 7292, 0}, {805, -4240, 7234, 0}, {2403, -3609, 5771, 0},
            {2403, -4053, 5713, 0}, {2380, -3345, 3620, 0}, {2380, -3789, 3562, 0},
            {981, -3164, 2145, 0}, {1010, -3607, 2089, 0}, {-1601, -3164, 2145, 0},
            {-1601, -3609, 2087, 0},
        },
        .group0 = { {{92, 75, 130, 0}, 35}, {
            {-4095, 12, -97, 0}, {-2854, -370, 2915, 0}, {4095, 12, -98, 0}, {2892, 396, -2874, 0},
            {2828, -1875, -2294, 0}, {-2640, 394, -3107, 0}, {2327, 2765, -1928, 0},
            {2401, -1889, -2729, 0}, {-2450, -1868, -2699, 0}, {-2280, 2791, -1946, 0},
            {-4096, 0, 0, 0}, {-2988, 2754, 519, 0}, {2109, -3290, 1226, 0},
            {-2635, 2929, -1121, 0}, {1894, 3254, -1612, 0}, {2251, -1948, -2814, 0},
            {-2089, -1945, -2938, 0}, {14, -515, 4063, 0}, {2873, -367, 2896, 0},
            {-2997, 2330, -1539, 0}, {2074, 3359, -1090, 0}, {-3006, -1874, -2057, 0},
            {-2654, -3078, -509, 0}, {-3664, 1816, 243, 0}, {1420, 3407, 1775, 0},
            {-777, 3601, 1790, 0}, {-2342, -3229, 932, 0}, {-3804, -191, 1508, 0},
            {-3792, 195, -1536, 0}, {-1580, -476, 3749, 0}, {1556, -477, 3759, 0},
            {3791, -195, 1540, 0}, {3785, 197, -1554, 0}, {1727, 513, -3678, 0},
            {-1711, 468, -3692, 0},
        } },
        .group1 = { {{168, 133, 99, 0}, 45}, {
            {4032, 722, 53, 0}, {-2564, 997, -3035, 0}, {2855, 583, 2878, 0}, {-4027, 656, -366, 0},
            {-2712, 484, 3031, 0}, {2655, 623, -3056, 0}, {3757, -1631, -35, 0},
            {3335, -596, -2302, 0}, {863, -3975, -481, 0}, {1252, -2859, -2653, 0},
            {1048, -2893, 2704, 0}, {-3146, -2582, -461, 0}, {-2144, -2333, -2596, 0},
            {-2674, -1711, 2588, 0}, {3375, -757, 2194, 0}, {-3458, -631, -2102, 0},
            {-1526, -1579, -3458, 0}, {-3215, 2538, -29, 0}, {-3098, 1758, -2023, 0},
            {-2758, 1173, 2792, 0}, {4058, 443, 337, 0}, {2705, 1110, -2869, 0},
            {2890, 1227, 2631, 0}, {-2811, 341, -2960, 0}, {-332, 4051, 509, 0},
            {-1629, -1573, 3413, 0}, {-948, 3348, 2161, 0}, {1620, -2613, 2707, 0},
            {-1743, 3659, -594, 0}, {345, 1816, -3655, 0}, {2251, -1948, -2814, 0},
            {-2089, -1945, -2938, 0}, {793, 1739, 3623, 0}, {-3415, -1767, -1411, 0},
            {-3423, 1224, 1887, 0}, {-3207, -2546, -124, 0}, {2875, -1163, 2676, 0},
            {-4041, 69, -668, 0}, {-1459, 2228, 3112, 0}, {-3019, -499, -2723, 0},
            {696, -3563, -1897, 0}, {1299, -666, -3827, 0}, {1818, 1334, 3420, 0},
            {-829, 2029, 3460, 0}, {-1233, -3761, 1054, 0},
        } },
        .group2 = { {{189, 127, 0, 0}, 18}, {
            {182, 592, -5051, 0}, {-4732, 405, -1828, 0}, {-9, 5089, 5, 0}, {4626, 333, -2094, 0},
            {-2, 5089, -3, 0}, {-1, 5089, 3, 0}, {-6, 5089, -59, 0}, {1, 5089, -3, 0},
            {0, 5089, 3, 0}, {79, -5027, 785, 0}, {359, -5075, -123, 0}, {-338, -5077, -69, 0},
            {43, -4921, -1295, 0}, {4670, 23, 2023, 0}, {338, -5076, 122, 0}, {-356, -5076, 40, 0},
            {-4874, 146, 1458, 0}, {-143, -55, 5087, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 12}, {
            {-44, -4096, 1, 0}, {28, -4096, 36, 0}, {-19, -4096, -32, 0}, {57, -4096, 2, 0},
            {35, -4096, -26, 0}, {-19, -4096, 41, 0}, {3705, -1745, -51, 0},
            {-2218, -1491, -3104, 0}, {2237, -1565, -3053, 0}, {-3760, -1624, -47, 0},
            {2255, -1591, 3026, 0}, {-2223, -1516, 3088, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3605, 107), BAG2_COPY_IN(3606, 108), BAG2_COPY_IN(3604, 109),
            BAG2_COPY_IN(3602, 110), BAG2_COPY_IN(3601, 111), BAG2_COPY_IN(3603, 112),
        },
        .prims01 = {
            {{12, 14, 32, 30}, 1336, {0, 0}},
            {{16, 31, 32, 14}, 1337, {0, 0}},
            {{24, 23, 34, 15}, 1338, {0, 0}},
            {{13, 12, 30, 29}, 1339, {0, 0}},
            {{24, 15, 16, 25}, 1340, {0, 0}},
            {{28, 25, 16, 14}, 1341, {0, 0}},
            {{28, 14, 12, 27}, 1342, {0, 0}},
            {{27, 12, 13, 26}, 1343, {0, 0}},
            {{23, 26, 13, 34}, 1344, {0, 0}},
            {{84, 78, 33, 57}, 1345, {0, 0}},
            {{56, 55, 29, 30}, 1346, {0, 0}},
            {{58, 32, 31, 83}, 1347, {0, 0}},
            {{56, 30, 32, 58}, 1348, {0, 0}},
            {{29, 33, 34, 13}, 1349, {0, 0}},
            {{57, 33, 29, 55}, 1350, {0, 0}},
            {{84, 83, 31, 78}, 1351, {0, 0}},
            {{78, 31, 16, 15}, 1352, {0, 0}},
            {{34, 33, 78, 15}, 1353, {0, 0}},
        },
        .prims05 = {
            {{22, 17, 35, 37}, {1362, 1360, 1354, 1359}, {{177, 95}, {177, 119}, {110, 119}, {110, 95}}, 0x00, 3, {0, 0}},
            {{18, 36, 38, 20}, {1357, 1363, 1361, 1355}, {{110, 95}, {177, 95}, {177, 119}, {110, 119}}, 0x00, 3, {0, 0}},
            {{21, 20, 38, 40}, {1365, 1363, 1357, 1358}, {{177, 95}, {177, 119}, {110, 119}, {110, 95}}, 0x00, 3, {0, 0}},
            {{18, 22, 37, 36}, {1361, 1362, 1359, 1355}, {{177, 95}, {177, 119}, {110, 119}, {110, 95}}, 0x00, 3, {0, 0}},
            {{19, 39, 35, 17}, {1354, 1360, 1364, 1356}, {{110, 95}, {177, 95}, {177, 119}, {110, 119}}, 0x00, 3, {0, 0}},
            {{21, 40, 39, 19}, {1356, 1364, 1365, 1358}, {{110, 95}, {177, 95}, {177, 119}, {110, 119}}, 0x00, 3, {0, 0}},
            {{111, 38, 36, 108}, {739, 1361, 1363, 734}, {{110, 95}, {177, 95}, {177, 119}, {110, 119}}, 0x00, 3, {0, 0}},
            {{107, 37, 35, 109}, {737, 1360, 1362, 738}, {{110, 95}, {177, 95}, {177, 119}, {110, 119}}, 0x00, 3, {0, 0}},
            {{110, 40, 38, 111}, {734, 1363, 1365, 735}, {{110, 95}, {177, 95}, {177, 119}, {110, 119}}, 0x00, 3, {0, 0}},
            {{107, 108, 36, 37}, {1362, 1361, 739, 738}, {{177, 95}, {177, 119}, {110, 119}, {110, 95}}, 0x00, 3, {0, 0}},
            {{112, 109, 35, 39}, {1364, 1360, 737, 736}, {{177, 95}, {177, 119}, {110, 119}, {110, 95}}, 0x00, 3, {0, 0}},
            {{112, 39, 40, 110}, {735, 1365, 1364, 736}, {{110, 95}, {177, 95}, {177, 119}, {110, 119}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 86, 6, 62}, {1278, 1260, 1268}, {0, 0}},
            {{0, 75, 71, 89}, {1276, 1275, 1281}, {0, 0}},
            {{0, 87, 86, 60}, {1279, 1278, 1266}, {0, 0}},
            {{0, 60, 86, 62}, {1316, 1331, 1318}, {0, 0}},
            {{0, 61, 87, 60}, {1267, 1279, 1266}, {0, 0}},
            {{0, 88, 87, 61}, {1280, 1279, 1267}, {0, 0}},
            {{0, 89, 88, 75}, {1281, 1280, 1276}, {0, 0}},
            {{0, 82, 67, 57}, {1327, 1323, 1313}, {0, 0}},
            {{0, 87, 79, 50}, {1332, 1324, 1306}, {0, 0}},
            {{0, 41, 43, 45}, {1297, 1299, 1301}, {0, 0}},
            {{0, 56, 58, 64}, {1312, 1314, 1320}, {0, 0}},
            {{0, 67, 89, 80}, {1323, 1334, 1325}, {0, 0}},
            {{0, 86, 51, 81}, {1331, 1307, 1326}, {0, 0}},
            {{0, 85, 83, 79}, {1330, 1328, 1324}, {0, 0}},
            {{0, 64, 65, 42}, {1320, 1321, 1298}, {0, 0}},
            {{0, 82, 89, 67}, {1327, 1334, 1323}, {0, 0}},
            {{0, 83, 84, 80}, {1328, 1329, 1325}, {0, 0}},
            {{0, 62, 88, 49}, {1318, 1333, 1305}, {0, 0}},
            {{0, 66, 47, 44}, {1322, 1303, 1300}, {0, 0}},
            {{0, 44, 43, 41}, {1300, 1299, 1297}, {0, 0}},
            {{0, 45, 49, 41}, {1301, 1305, 1297}, {0, 0}},
            {{0, 80, 79, 83}, {1325, 1324, 1328}, {0, 0}},
            {{0, 49, 57, 55}, {1305, 1313, 1311}, {0, 0}},
            {{0, 49, 88, 82}, {1305, 1333, 1327}, {0, 0}},
            {{0, 54, 61, 60}, {1310, 1317, 1316}, {0, 0}},
            {{0, 80, 84, 67}, {1325, 1329, 1323}, {0, 0}},
            {{0, 67, 84, 57}, {1323, 1329, 1313}, {0, 0}},
            {{0, 64, 58, 83}, {1320, 1314, 1328}, {0, 0}},
            {{0, 50, 80, 81}, {1306, 1325, 1326}, {0, 0}},
            {{0, 62, 45, 60}, {1318, 1301, 1316}, {0, 0}},
            {{0, 83, 85, 64}, {1328, 1330, 1320}, {0, 0}},
            {{0, 55, 41, 49}, {1311, 1297, 1305}, {0, 0}},
            {{0, 79, 80, 50}, {1324, 1325, 1306}, {0, 0}},
            {{0, 47, 46, 43}, {1303, 1302, 1299}, {0, 0}},
            {{0, 57, 49, 82}, {1313, 1305, 1327}, {0, 0}},
            {{0, 79, 87, 82}, {1324, 1332, 1327}, {0, 0}},
            {{0, 88, 82, 85}, {1333, 1327, 1330}, {0, 0}},
            {{0, 89, 82, 87}, {1334, 1327, 1332}, {0, 0}},
            {{0, 60, 45, 48}, {1316, 1301, 1304}, {0, 0}},
            {{0, 82, 88, 79}, {1327, 1333, 1324}, {0, 0}},
            {{0, 85, 79, 88}, {1330, 1324, 1333}, {0, 0}},
            {{0, 49, 45, 62}, {1305, 1301, 1318}, {0, 0}},
            {{0, 89, 87, 88}, {1334, 1332, 1333}, {0, 0}},
            {{0, 44, 42, 65}, {1300, 1298, 1321}, {0, 0}},
            {{0, 43, 44, 47}, {1299, 1300, 1303}, {0, 0}},
            {{0, 81, 90, 86}, {1326, 1335, 1331}, {0, 0}},
            {{0, 60, 48, 54}, {1316, 1304, 1310}, {0, 0}},
            {{0, 81, 51, 50}, {1326, 1307, 1306}, {0, 0}},
            {{0, 65, 66, 44}, {1321, 1322, 1300}, {0, 0}},
            {{0, 41, 42, 44}, {1297, 1298, 1300}, {0, 0}},
            {{0, 42, 56, 64}, {1298, 1312, 1320}, {0, 0}},
        },
        .prims07 = {
            {{3, 100, 99, 70}, {1258, 1287, 1287, 1258}},
            {{4, 102, 101, 5}, {1259, 1288, 1288, 1259}},
            {{1, 0, 94, 93}, {1284, 1284, 1256, 1256}},
            {{2, 72, 92, 91}, {1283, 1283, 1257, 1257}},
            {{74, 98, 97, 69}, {1274, 1286, 1286, 1274}},
            {{9, 8, 11, 10}, {1264, 1265, 1262, 1263}},
            {{68, 73, 96, 95}, {1285, 1285, 1273, 1273}},
            {{77, 71, 105, 106}, {1290, 1290, 1275, 1277}},
            {{7, 76, 106, 105}, {1290, 1290, 1261, 1261}},
            {{104, 4, 5, 103}, {1289, 1259, 1259, 1289}},
            {{8, 9, 65, 64}, {1270, 1271, 1263, 1262}},
            {{9, 10, 66, 65}, {1271, 1272, 1264, 1263}},
            {{11, 63, 66, 10}, {1264, 1272, 1269, 1265}},
            {{8, 64, 63, 11}, {1265, 1269, 1270, 1262}},
            {{90, 89, 71, 77}, {1277, 1275, 1281, 1282}},
            {{90, 77, 6, 86}, {1278, 1260, 1277, 1282}},
            {{75, 88, 62, 6}, {1260, 1268, 1280, 1276}},
            {{61, 59, 85, 88}, {1333, 1330, 1315, 1317}},
            {{63, 64, 85, 59}, {1315, 1330, 1320, 1319}},
            {{19, 23, 24, 21}, {1295, 1295, 1293, 1293}},
            {{21, 24, 25, 20}, {1294, 1294, 1295, 1295}},
            {{20, 25, 28, 18}, {1292, 1292, 1294, 1294}},
            {{22, 18, 28, 27}, {1296, 1292, 1292, 1296}},
            {{27, 26, 17, 22}, {1296, 1291, 1291, 1296}},
            {{23, 19, 17, 26}, {1291, 1291, 1293, 1293}},
            {{89, 87, 86, 90}, {1335, 1331, 1332, 1334}},
            {{86, 87, 50, 51}, {1307, 1306, 1332, 1331}},
            {{90, 81, 80, 89}, {1334, 1325, 1326, 1335}},
            {{56, 42, 41, 55}, {1311, 1297, 1298, 1312}},
            {{47, 53, 52, 46}, {1302, 1308, 1309, 1303}},
            {{66, 63, 53, 47}, {1303, 1309, 1319, 1322}},
            {{54, 48, 46, 52}, {1308, 1302, 1304, 1310}},
            {{59, 61, 54, 52}, {1308, 1310, 1317, 1315}},
            {{53, 63, 59, 52}, {1308, 1315, 1319, 1309}},
            {{48, 45, 43, 46}, {1302, 1299, 1301, 1304}},
            {{76, 7, 93, 94}, {1284, 1284, 1261, 1261}},
            {{0, 1, 91, 92}, {1283, 1283, 1256, 1256}},
            {{72, 2, 95, 96}, {1285, 1285, 1257, 1257}},
            {{68, 97, 98, 73}, {1273, 1286, 1286, 1273}},
            {{69, 99, 100, 74}, {1274, 1287, 1287, 1274}},
            {{70, 101, 102, 3}, {1258, 1288, 1288, 1258}},
            {{103, 75, 6, 104}, {1289, 1260, 1276, 1289}},
        },
        .prims10 = {
            {{0, 97, 68, 95}, {178, 178, 178, 0}, {{235, 196}, {223, 193}, {211, 196}}, 0x00, 13},
            {{0, 96, 73, 98}, {127, 127, 127, 0}, {{63, 152}, {71, 151}, {79, 152}}, 0x00, 12},
        },
        .prims11 = {
            {{71, 75, 103, 105}, {178, 178, 178, 0}, {{209, 250}, {237, 250}, {228, 254}, {219, 254}}, 0x00, 13, {0, 0}},
            {{101, 70, 1, 93}, {178, 178, 178, 0}, {{194, 235}, {192, 224}, {255, 224}, {253, 235}}, 0x00, 13, {0, 0}},
            {{5, 101, 93, 7}, {178, 178, 178, 0}, {{202, 246}, {194, 235}, {253, 235}, {246, 246}}, 0x00, 13, {0, 0}},
            {{105, 103, 5, 7}, {178, 178, 178, 0}, {{202, 246}, {246, 246}, {237, 250}, {209, 250}}, 0x00, 13, {0, 0}},
            {{91, 1, 70, 99}, {178, 178, 178, 0}, {{253, 212}, {255, 224}, {192, 224}, {194, 212}}, 0x00, 13, {0, 0}},
            {{69, 2, 91, 99}, {178, 178, 178, 0}, {{253, 212}, {194, 212}, {201, 203}, {246, 203}}, 0x00, 13, {0, 0}},
            {{95, 2, 69, 97}, {178, 178, 178, 0}, {{235, 196}, {246, 203}, {201, 203}, {211, 196}}, 0x00, 13, {0, 0}},
            {{77, 106, 104, 6}, {127, 127, 127, 0}, {{74, 181}, {80, 179}, {62, 179}, {68, 181}}, 0x00, 12, {0, 0}},
            {{96, 98, 74, 72}, {127, 127, 127, 0}, {{56, 155}, {86, 155}, {79, 152}, {63, 152}}, 0x00, 12, {0, 0}},
            {{74, 100, 92, 72}, {127, 127, 127, 0}, {{56, 155}, {52, 159}, {90, 159}, {86, 155}}, 0x00, 12, {0, 0}},
            {{100, 3, 0, 92}, {127, 127, 127, 0}, {{52, 159}, {51, 166}, {91, 166}, {90, 159}}, 0x00, 12, {0, 0}},
            {{94, 0, 3, 102}, {127, 127, 127, 0}, {{89, 173}, {91, 166}, {51, 166}, {52, 173}}, 0x00, 12, {0, 0}},
            {{76, 94, 102, 4}, {127, 127, 127, 0}, {{85, 177}, {89, 173}, {52, 173}, {57, 177}}, 0x00, 12, {0, 0}},
            {{104, 106, 76, 4}, {127, 127, 127, 0}, {{85, 177}, {57, 177}, {62, 179}, {80, 179}}, 0x00, 12, {0, 0}},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-9790, -174, -1020}, 0},
    },
    /* node 24: type 1, parent 23, next sibling -1, first child -1, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 73, .normal_base = 1366, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 19, [5] = 12, [6] = 60, [7] = 14},
            .bbox = {
                {-1367, -7274, -1603, 0}, {1545, 235, 3379, 0}, {-1681, -7274, 3075, 0},
                {-860, -7274, -1659, 0}, {1100, -7274, 3558, 0}, {-1681, 235, 3075, 0},
            },
        },
        .vertices = {
            {-524, -7275, -659, 0}, {973, -392, 2232, 0}, {1545, -392, 991, 0},
            {-782, -395, 2296, 0}, {-911, -395, -374, 0}, {-1306, -396, 956, 0},
            {769, -183, 1058, 0}, {-452, -186, 2260, 0}, {506, -183, 48, 0}, {-513, -187, 1058, 0},
            {-730, -186, -263, 0}, {506, -183, 2195, 0}, {545, -392, 53, 0}, {-718, -395, -287, 0},
            {-554, -396, 1058, 0}, {808, -392, 1058, 0}, {545, -392, 2180, 0},
            {-522, -395, 2311, 0}, {1546, -556, 991, 0}, {987, -557, 2251, 0},
            {-1314, -561, 956, 0}, {-795, -560, 2315, 0}, {933, -557, -424, 0},
            {931, -392, -426, 0}, {1323, -188, 1068, 0}, {-770, -192, 2590, 0},
            {789, -189, 2590, 0}, {-1231, -193, 1068, 0}, {789, -189, -604, 0},
            {-770, -192, -604, 0}, {1000, -2990, 2542, 0}, {857, -2414, 3025, 0},
            {123, -3663, 3075, 0}, {70, -2804, 3379, 0}, {-17, -4575, 2562, 0},
            {-1276, -3019, 2961, 0}, {-969, -2723, 3114, 0}, {-1201, -4282, 2025, 0},
            {794, -3479, 1765, 0}, {792, -601, 1012, 0}, {521, -602, 2115, 0}, {521, -602, 36, 0},
            {-470, -601, 2131, 0}, {-711, -3481, 717, 0}, {-720, -4321, 1494, 0},
            {-702, -1420, 2148, 0}, {-523, -1418, 2160, 0}, {-511, -1903, 2887, 0},
            {-703, -1916, 2884, 0}, {-466, -5205, -1269, 0}, {-536, -6604, -1604, 0},
            {-746, -7275, -659, 0}, {-914, -560, -372, 0}, {-749, -5118, -1308, 0},
            {-308, -604, -271, 0}, {-507, -3496, 737, 0}, {-740, -5206, -598, 0},
            {-749, -6609, -1588, 0}, {-692, -2065, 2524, 0}, {-1349, -2451, 2141, 0},
            {-926, -2385, 2747, 0}, {-1367, -3918, 1272, 0}, {-728, -4108, 205, 0},
            {-507, -4326, 1471, 0}, {-565, -595, 895, 0}, {-505, -3626, 584, 0},
            {-527, -5206, -598, 0}, {-705, -2391, 1826, 0}, {-720, -3927, 924, 0},
            {-263, -3393, -628, 0}, {10, -2907, 230, 0}, {-1037, -3347, -85, 0},
            {-960, -5254, -1053, 0},
        },
        .group0 = { {{168, 133, 99, 0}, 44}, {
            {4032, 722, -53, 0}, {-2564, 997, 3035, 0}, {2855, 583, -2878, 0}, {-4027, 656, 366, 0},
            {-2712, 484, -3031, 0}, {2655, 623, 3056, 0}, {3589, -1200, 1568, 0},
            {2850, 939, 2788, 0}, {446, -1669, 3714, 0}, {625, 244, 4041, 0}, {1437, -3793, 570, 0},
            {-3364, 98, 2334, 0}, {-2330, 678, 3300, 0}, {-2510, -3176, 625, 0},
            {3339, -1850, -1485, 0}, {4079, 333, -163, 0}, {600, 2045, 3498, 0},
            {3484, -451, -2107, 0}, {-2747, 290, 3024, 0}, {-3480, -218, 2149, 0},
            {-1014, -3774, -1227, 0}, {-3182, 1216, 2275, 0}, {-372, 2581, 3159, 0},
            {-2009, 2232, 2785, 0}, {3175, -2183, -1390, 0}, {-1686, 367, -3715, 0},
            {-2061, 806, -3447, 0}, {-3009, -212, 2771, 0}, {-2686, -3008, 717, 0},
            {-3987, 923, -174, 0}, {-3058, 2693, -416, 0}, {-3014, 2709, 596, 0},
            {-3455, -1632, -1475, 0}, {-3979, -524, 817, 0}, {3107, -2398, -1170, 0},
            {-3903, 255, 1216, 0}, {3683, -1706, -550, 0}, {1954, -3591, 244, 0},
            {-3661, 1633, -842, 0}, {-1919, -851, -3517, 0}, {1222, 750, -3837, 0},
            {3720, -1370, -1030, 0}, {-3979, 403, -885, 0}, {-2566, -3186, -207, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 1}, {
            {-49, -3334, -2380, 0},
        } },
        .group2 = { {{222, 220, 222, 0}, 19}, {
            {2963, -1673, 2280, 0}, {-4010, 641, -538, 0}, {-3878, -744, 1088, 0},
            {-3250, 2177, -1216, 0}, {-730, 3942, -842, 0}, {-372, 2581, 3159, 0},
            {-2839, 1996, 2176, 0}, {2829, 1708, -2420, 0}, {-2836, -1720, 2403, 0},
            {349, 2317, -3360, 0}, {-3911, 724, -977, 0}, {-2954, 1662, -2299, 0},
            {-3987, 923, -174, 0}, {-3979, -524, 817, 0}, {2699, -3054, 412, 0},
            {3683, -1706, -550, 0}, {3706, 980, -1442, 0}, {-3661, 1633, -842, 0},
            {-4095, 65, 4, 0},
        } },
        .group3 = { {{189, 127, 0, 0}, 18}, {
            {182, 592, 5051, 0}, {-4732, 405, 1828, 0}, {-9, 5089, -5, 0}, {4626, 333, 2094, 0},
            {-2, 5089, 3, 0}, {-1, 5089, -3, 0}, {-6, 5089, 59, 0}, {1, 5089, 3, 0},
            {0, 5089, -3, 0}, {89, -5021, -823, 0}, {359, -5075, 123, 0}, {-338, -5077, 69, 0},
            {43, -4921, 1295, 0}, {4670, 23, -2023, 0}, {338, -5076, -122, 0},
            {-290, -5080, -58, 0}, {-4874, 146, -1458, 0}, {-143, -55, -5087, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 12}, {
            {-44, -4096, -1, 0}, {28, -4096, -36, 0}, {-19, -4096, 32, 0}, {57, -4096, -2, 0},
            {35, -4096, 26, 0}, {-19, -4096, -41, 0}, {3705, -1745, 51, 0}, {-2218, -1491, 3104, 0},
            {2237, -1565, 3053, 0}, {-3760, -1624, 47, 0}, {2255, -1591, -3026, 0},
            {-2223, -1516, -3088, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4373, 73), BAG2_COPY_IN(4374, 74), BAG2_COPY_IN(4372, 75),
            BAG2_COPY_IN(4370, 76), BAG2_COPY_IN(4369, 77), BAG2_COPY_IN(4371, 78),
        },
        .prims01 = {
            {{57, 51, 0, 50}, 1410, {0, 0}},
            {{1, 19, 21, 3}, 1430, {0, 0}},
            {{5, 3, 21, 20}, 1431, {0, 0}},
            {{13, 4, 23, 12}, 1432, {0, 0}},
            {{2, 18, 19, 1}, 1433, {0, 0}},
            {{13, 14, 5, 4}, 1434, {0, 0}},
            {{17, 3, 5, 14}, 1435, {0, 0}},
            {{17, 16, 1, 3}, 1436, {0, 0}},
            {{16, 15, 2, 1}, 1437, {0, 0}},
            {{12, 23, 2, 15}, 1438, {0, 0}},
            {{54, 41, 22, 52}, 1439, {0, 0}},
            {{40, 19, 18, 39}, 1440, {0, 0}},
            {{42, 64, 20, 21}, 1441, {0, 0}},
            {{40, 42, 21, 19}, 1442, {0, 0}},
            {{18, 2, 23, 22}, 1443, {0, 0}},
            {{41, 39, 18, 22}, 1444, {0, 0}},
            {{54, 52, 20, 64}, 1445, {0, 0}},
            {{52, 4, 5, 20}, 1446, {0, 0}},
            {{23, 4, 52, 22}, 1447, {0, 0}},
        },
        .prims05 = {
            {{11, 26, 24, 6}, {1448, 1454, 1456, 1453}, {{107, 97}, {107, 116}, {160, 116}, {160, 97}}, 0x00, 3, {0, 0}},
            {{7, 9, 27, 25}, {1455, 1457, 1451, 1449}, {{107, 116}, {160, 116}, {160, 97}, {107, 97}}, 0x00, 3, {0, 0}},
            {{10, 29, 27, 9}, {1451, 1457, 1459, 1452}, {{107, 97}, {107, 116}, {160, 116}, {160, 97}}, 0x00, 3, {0, 0}},
            {{7, 25, 26, 11}, {1453, 1456, 1455, 1449}, {{107, 97}, {107, 116}, {160, 116}, {160, 97}}, 0x00, 3, {0, 0}},
            {{8, 6, 24, 28}, {1458, 1454, 1448, 1450}, {{107, 116}, {160, 116}, {160, 97}, {107, 97}}, 0x00, 3, {0, 0}},
            {{10, 8, 28, 29}, {1459, 1458, 1450, 1452}, {{107, 116}, {160, 116}, {160, 97}, {107, 97}}, 0x00, 3, {0, 0}},
            {{77, 74, 25, 27}, {1457, 1455, 888, 883}, {{109, 117}, {142, 116}, {142, 96}, {109, 96}}, 0x00, 3, {0, 0}},
            {{73, 75, 24, 26}, {1456, 1454, 886, 887}, {{109, 117}, {142, 116}, {142, 96}, {109, 96}}, 0x00, 3, {0, 0}},
            {{76, 77, 27, 29}, {1459, 1457, 883, 884}, {{109, 117}, {142, 116}, {142, 96}, {109, 96}}, 0x00, 3, {0, 0}},
            {{73, 26, 25, 74}, {888, 1455, 1456, 887}, {{109, 96}, {109, 117}, {142, 116}, {142, 96}}, 0x00, 3, {0, 0}},
            {{78, 28, 24, 75}, {886, 1454, 1458, 885}, {{109, 96}, {109, 117}, {142, 116}, {142, 96}}, 0x00, 3, {0, 0}},
            {{78, 76, 29, 28}, {1458, 1459, 884, 885}, {{109, 117}, {142, 116}, {142, 96}, {109, 96}}, 0x00, 3, {0, 0}},
        },
        .prims06 = {
            {{0, 47, 46, 40}, {1388, 1387, 1382}, {0, 0}},
            {{0, 30, 33, 31}, {1372, 1375, 1373}, {0, 0}},
            {{0, 33, 48, 47}, {1375, 1389, 1388}, {0, 0}},
            {{0, 61, 37, 44}, {1398, 1379, 1386}, {0, 0}},
            {{0, 53, 69, 71}, {1391, 1406, 1408}, {0, 0}},
            {{0, 36, 33, 32}, {1378, 1375, 1374}, {0, 0}},
            {{0, 47, 31, 33}, {1388, 1373, 1375}, {0, 0}},
            {{0, 38, 30, 39}, {1380, 1372, 1381}, {0, 0}},
            {{0, 63, 34, 38}, {1400, 1376, 1380}, {0, 0}},
            {{0, 60, 59, 67}, {1397, 1396, 1404}, {0, 0}},
            {{0, 37, 34, 44}, {1379, 1376, 1386}, {0, 0}},
            {{0, 38, 41, 70}, {1380, 1383, 1407}, {0, 0}},
            {{0, 32, 35, 36}, {1374, 1377, 1378}, {0, 0}},
            {{0, 45, 43, 55}, {1414, 1412, 1420}, {0, 0}},
            {{0, 44, 56, 62}, {1413, 1421, 1424}, {0, 0}},
            {{0, 64, 55, 43}, {1401, 1393, 1385}, {0, 0}},
            {{0, 68, 62, 43}, {1429, 1424, 1412}, {0, 0}},
            {{0, 64, 42, 46}, {1401, 1384, 1387}, {0, 0}},
            {{0, 68, 61, 44}, {1405, 1398, 1386}, {0, 0}},
            {{0, 44, 34, 63}, {1386, 1376, 1400}, {0, 0}},
            {{0, 34, 32, 30}, {1376, 1374, 1372}, {0, 0}},
            {{0, 46, 42, 40}, {1387, 1384, 1382}, {0, 0}},
            {{0, 46, 55, 64}, {1387, 1393, 1401}, {0, 0}},
            {{0, 33, 36, 48}, {1375, 1378, 1389}, {0, 0}},
            {{0, 30, 32, 33}, {1372, 1374, 1375}, {0, 0}},
            {{0, 30, 38, 34}, {1372, 1380, 1376}, {0, 0}},
            {{0, 39, 41, 38}, {1381, 1383, 1380}, {0, 0}},
            {{0, 35, 59, 60}, {1377, 1396, 1397}, {0, 0}},
            {{0, 44, 62, 68}, {1413, 1424, 1429}, {0, 0}},
            {{0, 35, 37, 61}, {1377, 1379, 1398}, {0, 0}},
            {{0, 69, 53, 49}, {1406, 1391, 1390}, {0, 0}},
            {{0, 49, 53, 72}, {1390, 1391, 1409}, {0, 0}},
            {{0, 58, 45, 48}, {1423, 1414, 1417}, {0, 0}},
            {{0, 45, 58, 67}, {1414, 1423, 1428}, {0, 0}},
            {{0, 66, 63, 65}, {1427, 1425, 1426}, {0, 0}},
            {{0, 69, 70, 41}, {1406, 1407, 1383}, {0, 0}},
            {{0, 49, 66, 65}, {1390, 1403, 1402}, {0, 0}},
            {{0, 65, 63, 38}, {1402, 1400, 1380}, {0, 0}},
            {{0, 70, 65, 38}, {1407, 1402, 1380}, {0, 0}},
            {{0, 71, 69, 54}, {1408, 1406, 1392}, {0, 0}},
            {{0, 64, 43, 71}, {1401, 1385, 1408}, {0, 0}},
            {{0, 71, 43, 62}, {1408, 1385, 1399}, {0, 0}},
            {{0, 62, 56, 72}, {1399, 1394, 1409}, {0, 0}},
            {{0, 54, 64, 71}, {1392, 1401, 1408}, {0, 0}},
            {{0, 41, 54, 69}, {1383, 1392, 1406}, {0, 0}},
            {{0, 72, 56, 66}, {1409, 1394, 1403}, {0, 0}},
            {{0, 43, 67, 68}, {1412, 1428, 1429}, {0, 0}},
            {{0, 67, 43, 45}, {1428, 1412, 1414}, {0, 0}},
            {{0, 65, 70, 49}, {1402, 1407, 1390}, {0, 0}},
            {{0, 49, 70, 69}, {1390, 1407, 1406}, {0, 0}},
            {{0, 71, 72, 53}, {1408, 1409, 1391}, {0, 0}},
            {{0, 72, 71, 62}, {1409, 1408, 1399}, {0, 0}},
            {{0, 66, 49, 72}, {1403, 1390, 1409}, {0, 0}},
            {{0, 60, 36, 35}, {1397, 1378, 1377}, {0, 0}},
            {{0, 67, 58, 60}, {1404, 1395, 1397}, {0, 0}},
            {{0, 61, 59, 35}, {1398, 1396, 1377}, {0, 0}},
            {{0, 55, 46, 45}, {1420, 1415, 1414}, {0, 0}},
            {{0, 31, 40, 39}, {1373, 1382, 1381}, {0, 0}},
            {{0, 40, 31, 47}, {1382, 1373, 1388}, {0, 0}},
            {{0, 39, 30, 31}, {1381, 1372, 1373}, {0, 0}},
        },
        .prims07 = {
            {{34, 37, 35, 32}, {1374, 1377, 1379, 1376}},
            {{57, 56, 44, 51}, {1419, 1413, 1421, 1422}},
            {{63, 0, 51, 44}, {1413, 1419, 1411, 1425}},
            {{50, 0, 63, 66}, {1427, 1425, 1411, 1418}},
            {{56, 57, 50, 66}, {1427, 1418, 1422, 1421}},
            {{8, 10, 13, 12}, {1368, 1370, 1370, 1368}},
            {{10, 9, 14, 13}, {1370, 1369, 1369, 1370}},
            {{9, 7, 17, 14}, {1369, 1367, 1367, 1369}},
            {{11, 16, 17, 7}, {1367, 1367, 1371, 1371}},
            {{16, 11, 6, 15}, {1366, 1366, 1371, 1371}},
            {{12, 15, 6, 8}, {1368, 1366, 1366, 1368}},
            {{60, 58, 48, 36}, {1378, 1389, 1395, 1397}},
            {{46, 47, 48, 45}, {1414, 1417, 1416, 1415}},
            {{59, 61, 68, 67}, {1404, 1405, 1398, 1396}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-9790, 0, 0}, 0},
    },
    /* node 25: type 4, parent -1, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-4706, -3820, -3349, 0}, {4706, 3092, 2689, 0}, {-4706, -3820, -3349, 0}, {4706, -3820, -3349, 0}, {-4706, -3820, 2689, 0}, {-4706, 3092, -3349, 0}} },
        .vertices = {
            {-2773, 1955, -1879, 0}, {-2773, 1955, 2308, 0}, {2773, 1955, -1879, 0},
            {2773, 1955, 2308, 0}, {4707, -3820, -3350, 0}, {4707, -3820, 2690, 0},
            {0, 3092, 215, 0}, {-4707, -3820, -3350, 0}, {-4707, -3820, 2690, 0},
        },
        .tris = {
            {{0, 1, 0, 6}, {127, 127, 127, 0}}, {{0, 2, 3, 6}, {127, 127, 127, 0}},
            {{0, 6, 0, 2}, {127, 127, 127, 0}}, {{0, 6, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{0, 7, 4, 2}, {127, 127, 127, 0}}, {{1, 3, 5, 8}, {127, 127, 127, 0}},
            {{5, 4, 7, 8}, {127, 127, 127, 0}}, {{2, 4, 5, 3}, {127, 127, 127, 0}},
            {{1, 8, 7, 0}, {127, 127, 127, 0}},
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
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-4185, 1587, -698}, 0},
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
            .bbox = {{-1563, -7748, -1804, 0}, {1563, 214, 1804, 0}, {-1789, -7748, 261, 0}, {-4, -7748, -1807, 0}, {4, -7748, 1807, 0}, {-1789, 214, 261, 0}} },
        .vertices = {
            {0, -7047, -1804, 0}, {0, -7748, -37, 0}, {-1119, 215, 0, 0}, {-1564, -7047, 0, 0},
            {0, 215, 1364, 0}, {0, -7047, 1804, 0}, {1119, 215, 0, 0}, {1564, -7047, 0, 0},
            {0, 215, -1364, 0},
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
            .bbox = {{-1563, -7748, -1804, 0}, {1563, 214, 1804, 0}, {-1789, -7748, -261, 0}, {4, -7748, -1807, 0}, {-4, -7748, 1807, 0}, {-1789, 214, -261, 0}} },
        .vertices = {
            {0, -7047, 1804, 0}, {0, -7748, 37, 0}, {-1119, 215, 0, 0}, {-1564, -7047, 0, 0},
            {0, 215, -1364, 0}, {0, -7047, -1804, 0}, {1119, 215, 0, 0}, {1564, -7047, 0, 0},
            {0, 215, 1364, 0},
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
