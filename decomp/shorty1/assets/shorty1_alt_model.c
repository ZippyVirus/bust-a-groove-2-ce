/* BAG1 Shorty costume-2 model: BAG1 PLAYER4/P_SYOWA4.DFS child 0 in the BAG2 layout. */
/* Generated once by tools/shorty1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Node records follow the node table in load order (node, its next-sibling subtree, then its
 * first-child subtree; roots chained through next_root). Each type-1 header count must match the
 * array it describes; c_assets.py re-parses the compiled block to check. */

/* node 0: type 1, parent -1, next sibling -1, first child 1, next root 21 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[35];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group2;
    u32 copy_out[24];
    Bag2Prim04 prims04[28];
    Bag2Prim05 prims05[10];
    Bag2NodeTransform transform;
} Shorty1AltModelNode00;

/* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[12];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[12];
    u32 copy_in[10];
    Bag2Prim04 prims04[22];
    Bag2NodeTransform transform;
} Shorty1AltModelNode01;

/* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim04 prims04[29];
    Bag2Prim05 prims05[2];
    Bag2NodeTransform transform;
} Shorty1AltModelNode02;

/* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[6];
    u32 copy_in[7];
    Bag2Prim04 prims04[29];
    Bag2Prim05 prims05[2];
    Bag2NodeTransform transform;
} Shorty1AltModelNode03;

/* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group5;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[20];
    Bag2Prim05 prims05[4];
    Bag2NodeTransform transform;
} Shorty1AltModelNode04;

/* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group4;
    u32 copy_in[6];
    Bag2Prim01 prims01[3];
    Bag2Prim04 prims04[18];
    Bag2Prim05 prims05[6];
    Bag2Prim06 prims06[2];
    Bag2Prim07 prims07[7];
    Bag2NodeTransform transform;
} Shorty1AltModelNode05;

/* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[14];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group5;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[20];
    Bag2Prim05 prims05[4];
    Bag2NodeTransform transform;
} Shorty1AltModelNode06;

/* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[16]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group4;
    u32 copy_in[6];
    Bag2Prim01 prims01[3];
    Bag2Prim04 prims04[18];
    Bag2Prim05 prims05[6];
    Bag2Prim06 prims06[2];
    Bag2Prim07 prims07[7];
    Bag2NodeTransform transform;
} Shorty1AltModelNode07;

/* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[6];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[2]; } group2;
    u32 copy_out[6];
    u32 copy_in[4];
    Bag2Prim04 prims04[4];
    Bag2NodeTransform transform;
} Shorty1AltModelNode08;

/* node 9: type 1, parent 8, next sibling 10, first child 18, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[11];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    u32 copy_out[10];
    u32 copy_in[10];
    Bag2Prim04 prims04[22];
    Bag2NodeTransform transform;
} Shorty1AltModelNode09;

/* node 10: type 1, parent 8, next sibling 11, first child 15, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[11];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group2;
    u32 copy_out[10];
    u32 copy_in[10];
    Bag2Prim04 prims04[22];
    Bag2NodeTransform transform;
} Shorty1AltModelNode10;

/* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[21];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group3;
    u32 copy_out[8];
    u32 copy_in[8];
    Bag2Prim04 prims04[12];
    Bag2Prim05 prims05[8];
    Bag2Prim06 prims06[14];
    Bag2NodeTransform transform;
} Shorty1AltModelNode11;

/* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[186];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[43]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[66]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[82]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[17]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[23]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group10;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group11;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[21]; } group12;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[7]; } group13;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group14;
    u32 copy_out[13];
    u32 copy_in[8];
    Bag2Prim06 prims06[153];
    Bag2Prim07 prims07[76];
    Bag2Prim08 prims08[47];
    Bag2Prim09 prims09[10];
    Bag2NodeTransform transform;
} Shorty1AltModelNode12;

/* node 13: type 1, parent 12, next sibling 14, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[28];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group1;
    u32 copy_in[5];
    Bag2Prim04 prims04[10];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[15];
    Bag2NodeTransform transform;
} Shorty1AltModelNode13;

/* node 14: type 1, parent 12, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[28];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[28]; } group1;
    u32 copy_in[5];
    Bag2Prim04 prims04[10];
    Bag2Prim06 prims06[19];
    Bag2Prim07 prims07[15];
    Bag2NodeTransform transform;
} Shorty1AltModelNode14;

/* node 15: type 1, parent 10, next sibling -1, first child 16, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[6];
    u32 copy_in[8];
    Bag2Prim04 prims04[34];
    Bag2Prim05 prims05[8];
    Bag2NodeTransform transform;
} Shorty1AltModelNode15;

/* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[12];
    Bag2Prim05 prims05[10];
    Bag2NodeTransform transform;
} Shorty1AltModelNode16;

/* node 17: type 1, parent 16, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[12];
    Bag2Prim05 prims05[20];
    Bag2NodeTransform transform;
} Shorty1AltModelNode17;

/* node 18: type 1, parent 9, next sibling -1, first child 19, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[24]; } group0;
    u32 copy_out[6];
    u32 copy_in[8];
    Bag2Prim04 prims04[34];
    Bag2Prim05 prims05[8];
    Bag2NodeTransform transform;
} Shorty1AltModelNode18;

/* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[16];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[10]; } group1;
    u32 copy_out[6];
    u32 copy_in[6];
    Bag2Prim04 prims04[12];
    Bag2Prim05 prims05[10];
    Bag2NodeTransform transform;
} Shorty1AltModelNode19;

/* node 20: type 1, parent 19, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[24];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[18]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group1;
    u32 copy_in[6];
    Bag2Prim04 prims04[12];
    Bag2Prim05 prims05[20];
    Bag2NodeTransform transform;
} Shorty1AltModelNode20;

/* node 21: type 1, parent -1, next sibling -1, first child 22, next root 27 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[12];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group2;
    u32 copy_out[12];
    u32 copy_in[10];
    Bag2Prim04 prims04[22];
    Bag2NodeTransform transform;
} Shorty1AltModelNode21;

/* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[85];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[42]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[20]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[8]; } group2;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[15]; } group3;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[14]; } group4;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[9]; } group5;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[12]; } group6;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[13]; } group7;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[4]; } group8;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group9;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group10;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group11;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[1]; } group12;
    u32 copy_out[18];
    u32 copy_in[6];
    Bag2Prim04 prims04[109];
    Bag2Prim05 prims05[14];
    Bag2Prim06 prims06[15];
    Bag2Prim07 prims07[2];
    Bag2NodeTransform transform;
} Shorty1AltModelNode22;

/* node 23: type 1, parent 22, next sibling 24, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[5];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group1;
    u32 copy_in[4];
    Bag2Prim04 prims04[10];
    Bag2Prim05 prims05[1];
    Bag2NodeTransform transform;
} Shorty1AltModelNode23;

/* node 24: type 1, parent 22, next sibling 25, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[5];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group1;
    u32 copy_in[4];
    Bag2Prim04 prims04[10];
    Bag2Prim05 prims05[1];
    Bag2NodeTransform transform;
} Shorty1AltModelNode24;

/* node 25: type 1, parent 22, next sibling -1, first child 26, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[10];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    u32 copy_out[10];
    u32 copy_in[11];
    Bag2Prim04 prims04[21];
    Bag2NodeTransform transform;
} Shorty1AltModelNode25;

/* node 26: type 1, parent 25, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Mesh1Header header;
    Bag2SVec vertices[10];
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[6]; } group0;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[3]; } group1;
    struct { Bag2NormalGroupHeader head; Bag2SVec normals[5]; } group2;
    u32 copy_out[10];
    u32 copy_in[11];
    Bag2Prim04 prims04[21];
    Bag2NodeTransform transform;
} Shorty1AltModelNode26;

/* node 27: type 4, parent -1, next sibling -1, first child 28, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[15];
    Bag2FlatPrim tris[16];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Shorty1AltModelNode27;

/* node 28: type 4, parent 27, next sibling 29, first child 33, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Shorty1AltModelNode28;

/* node 29: type 4, parent 27, next sibling 30, first child 32, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Shorty1AltModelNode29;

/* node 30: type 4, parent 27, next sibling -1, first child 31, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Shorty1AltModelNode30;

/* node 31: type 4, parent 30, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[16];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Shorty1AltModelNode31;

/* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[16];
    Bag2FlatPrim tris[10];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Shorty1AltModelNode32;

/* node 33: type 4, parent 28, next sibling -1, first child 34, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[14];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[8];
    Bag2NodeTransform transform;
} Shorty1AltModelNode33;

/* node 34: type 4, parent 33, next sibling 35, first child 40, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Shorty1AltModelNode34;

/* node 35: type 4, parent 33, next sibling 36, first child 39, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[9];
    Bag2FlatPrim tris[4];
    Bag2FlatPrim quads[5];
    Bag2NodeTransform transform;
} Shorty1AltModelNode35;

/* node 36: type 4, parent 33, next sibling -1, first child 37, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[24];
    Bag2FlatPrim tris[26];
    Bag2FlatPrim quads[9];
    Bag2NodeTransform transform;
} Shorty1AltModelNode36;

/* node 37: type 4, parent 36, next sibling 38, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Shorty1AltModelNode37;

/* node 38: type 4, parent 36, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[10];
    Bag2FlatPrim tris[8];
    Bag2FlatPrim quads[4];
    Bag2NodeTransform transform;
} Shorty1AltModelNode38;

/* node 39: type 4, parent 35, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Shorty1AltModelNode39;

/* node 40: type 4, parent 34, next sibling -1, first child -1, next root -1 */
typedef struct {
    Bag2Type4Header header;
    Bag2SVec vertices[8];
    Bag2FlatPrim quads[6];
    Bag2NodeTransform transform;
} Shorty1AltModelNode40;

typedef struct {
    s32 node_count;
    Bag2NodeLink links[41];
    Shorty1AltModelNode00 node00;
    Shorty1AltModelNode01 node01;
    Shorty1AltModelNode02 node02;
    Shorty1AltModelNode03 node03;
    Shorty1AltModelNode04 node04;
    Shorty1AltModelNode05 node05;
    Shorty1AltModelNode06 node06;
    Shorty1AltModelNode07 node07;
    Shorty1AltModelNode08 node08;
    Shorty1AltModelNode09 node09;
    Shorty1AltModelNode10 node10;
    Shorty1AltModelNode11 node11;
    Shorty1AltModelNode12 node12;
    Shorty1AltModelNode13 node13;
    Shorty1AltModelNode14 node14;
    Shorty1AltModelNode15 node15;
    Shorty1AltModelNode16 node16;
    Shorty1AltModelNode17 node17;
    Shorty1AltModelNode18 node18;
    Shorty1AltModelNode19 node19;
    Shorty1AltModelNode20 node20;
    Shorty1AltModelNode21 node21;
    Shorty1AltModelNode22 node22;
    Shorty1AltModelNode23 node23;
    Shorty1AltModelNode24 node24;
    Shorty1AltModelNode25 node25;
    Shorty1AltModelNode26 node26;
    Shorty1AltModelNode27 node27;
    Shorty1AltModelNode28 node28;
    Shorty1AltModelNode29 node29;
    Shorty1AltModelNode30 node30;
    Shorty1AltModelNode31 node31;
    Shorty1AltModelNode32 node32;
    Shorty1AltModelNode33 node33;
    Shorty1AltModelNode34 node34;
    Shorty1AltModelNode35 node35;
    Shorty1AltModelNode36 node36;
    Shorty1AltModelNode37 node37;
    Shorty1AltModelNode38 node38;
    Shorty1AltModelNode39 node39;
    Shorty1AltModelNode40 node40;
} Shorty1AltModel;
_Static_assert(sizeof(Shorty1AltModel) == 51076, "Shorty1AltModel: model block size");

const Shorty1AltModel shorty1_alt_model = {
    .node_count = 41,
    .links = {
        {-1, -1, 1, 21}, {0, 2, 8, -1}, {0, 3, 6, -1}, {0, -1, 4, -1}, {3, -1, 5, -1},
        {4, -1, -1, -1}, {2, -1, 7, -1}, {6, -1, -1, -1}, {1, -1, 9, -1}, {8, 10, 18, -1},
        {8, 11, 15, -1}, {8, -1, 12, -1}, {11, -1, 13, -1}, {12, 14, -1, -1}, {12, -1, -1, -1},
        {10, -1, 16, -1}, {15, -1, 17, -1}, {16, -1, -1, -1}, {9, -1, 19, -1}, {18, -1, 20, -1},
        {19, -1, -1, -1}, {-1, -1, 22, 27}, {21, -1, 23, -1}, {22, 24, -1, -1}, {22, 25, -1, -1},
        {22, -1, 26, -1}, {25, -1, -1, -1}, {-1, -1, 28, -1}, {27, 29, 33, -1}, {27, 30, 32, -1},
        {27, -1, 31, -1}, {30, -1, -1, -1}, {29, -1, -1, -1}, {28, -1, 34, -1}, {33, 35, 40, -1},
        {33, 36, 39, -1}, {33, -1, 37, -1}, {36, 38, -1, -1}, {36, -1, -1, -1}, {35, -1, -1, -1},
        {34, -1, -1, -1},
    },
    /* node 0: type 1, parent -1, next sibling -1, first child 1, next root 21 */
    .node00 = {
        .header = {
            .type = 1,
            .vertex_count = 35, .normal_base = 0, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 24, .copy_in_count = 0,
            .prim_count = {[4] = 28, [5] = 10},
            .bbox = {
                {-3746, -2300, -2975, 0}, {3746, 3303, 2472, 0}, {-3746, -2300, -2975, 0},
                {3746, -2300, -2975, 0}, {-3746, -2300, 2472, 0}, {-3746, 3303, -2975, 0},
            },
        },
        .vertices = {
            {-2452, 2078, 555, 0}, {-1984, 2821, -368, 0}, {-2048, -758, 2060, 0},
            {-3463, 618, -977, 0}, {-297, -1722, 2251, 0}, {-205, -1254, -2752, 0},
            {-155, -2159, 116, 0}, {-913, -2300, -2175, 0}, {-583, -2060, 1953, 0},
            {-1935, 1324, -2175, 0}, {-2471, -1233, -2975, 0}, {-1494, 1319, 1779, 0},
            {-768, 3303, -1143, 0}, {1494, 1319, 1779, 0}, {0, -1003, 2438, 0},
            {-3628, -255, 422, 0}, {768, 3303, -1143, 0}, {3628, -255, 422, 0},
            {3746, -705, -1314, 0}, {0, -166, -2912, 0}, {0, 1559, -2479, 0}, {0, 1182, 2472, 0},
            {-3746, -705, -1314, 0}, {0, 3303, -1143, 0}, {2452, 2078, 555, 0},
            {1984, 2821, -368, 0}, {2048, -758, 2060, 0}, {3463, 618, -977, 0},
            {297, -1722, 2251, 0}, {205, -1254, -2752, 0}, {155, -2159, 116, 0},
            {913, -2300, -2175, 0}, {583, -2060, 1953, 0}, {1935, 1324, -2175, 0},
            {2471, -1233, -2975, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 21}, {
            {-3112, 2452, -1039, 0}, {-3541, 1878, -844, 0}, {900, -2340, -3239, 0},
            {1614, -3762, -135, 0}, {1924, -2655, -2455, 0}, {-1773, 1904, -3164, 0},
            {-759, -70, -4024, 0}, {-1169, 2493, -3033, 0}, {1169, 2493, -3033, 0},
            {3660, 1189, -1401, 0}, {0, 94, -4095, 0}, {0, 2007, -3570, 0}, {-3660, 1189, -1401, 0},
            {0, 2490, -3252, 0}, {3112, 2452, -1039, 0}, {3541, 1878, -844, 0},
            {-900, -2340, -3239, 0}, {-1614, -3762, -135, 0}, {-1924, -2655, -2455, 0},
            {1773, 1904, -3164, 0}, {759, -70, -4024, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 16}, {
            {-3427, 1835, 1292, 0}, {-1532, -109, 3797, 0}, {124, -2589, 3172, 0},
            {1614, -3762, -135, 0}, {830, -3025, 2634, 0}, {-2172, 1049, 3310, 0},
            {2172, 1049, 3310, 0}, {0, -520, 4063, 0}, {-3652, 1338, 1283, 0},
            {3652, 1338, 1283, 0}, {0, 456, 4071, 0}, {3427, 1835, 1292, 0}, {1532, -109, 3797, 0},
            {-124, -2589, 3172, 0}, {-1614, -3762, -135, 0}, {-830, -3025, 2634, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 10}, {
            {-3427, 1835, 1292, 0}, {-3112, 2452, -1039, 0}, {-3541, 1878, -844, 0},
            {-3652, 1338, 1283, 0}, {3652, 1338, 1283, 0}, {3660, 1189, -1401, 0},
            {-3660, 1189, -1401, 0}, {3427, 1835, 1292, 0}, {3112, 2452, -1039, 0},
            {3541, 1878, -844, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(21, 21), BAG2_COPY_OUT(11, 11), BAG2_COPY_OUT(0, 0), BAG2_COPY_OUT(1, 1),
            BAG2_COPY_OUT(12, 12), BAG2_COPY_OUT(23, 23), BAG2_COPY_OUT(16, 16),
            BAG2_COPY_OUT(25, 25), BAG2_COPY_OUT(24, 24), BAG2_COPY_OUT(13, 13),
            BAG2_COPY_OUT(32, 32), BAG2_COPY_OUT(30, 30), BAG2_COPY_OUT(31, 31),
            BAG2_COPY_OUT(34, 34), BAG2_COPY_OUT(18, 18), BAG2_COPY_OUT(17, 17),
            BAG2_COPY_OUT(26, 26), BAG2_COPY_OUT(8, 8), BAG2_COPY_OUT(6, 6), BAG2_COPY_OUT(7, 7),
            BAG2_COPY_OUT(10, 10), BAG2_COPY_OUT(22, 22), BAG2_COPY_OUT(15, 15),
            BAG2_COPY_OUT(2, 2),
        },
        .prims04 = {
            {{0, 2, 4, 8}, {22, 23, 25}, {0, 0}, {{20, 118}, {42, 127}, {39, 130}}, 0x00, 4},
            {{0, 17, 24, 27}, {41, 44, 46}, {0, 0}, {{123, 108}, {127, 74}, {137, 101}}, 0x00, 4},
            {{0, 12, 9, 20}, {7, 5, 11}, {0, 0}, {{154, 113}, {165, 132}, {151, 129}}, 0x00, 4},
            {{0, 30, 28, 32}, {35, 34, 36}, {0, 0}, {{48, 131}, {50, 127}, {53, 130}}, 0x00, 4},
            {{0, 32, 28, 26}, {36, 34, 33}, {0, 0}, {{53, 130}, {50, 127}, {72, 118}}, 0x00, 4},
            {{0, 24, 25, 27}, {44, 45, 46}, {0, 0}, {{127, 74}, {137, 67}, {137, 101}}, 0x00, 4},
            {{0, 4, 2, 14}, {23, 22, 28}, {0, 0}, {{42, 127}, {20, 118}, {46, 120}}, 0x00, 4},
            {{0, 7, 6, 5}, {4, 3, 2}, {0, 0}, {{150, 118}, {151, 130}, {156, 117}}, 0x00, 4},
            {{0, 19, 5, 29}, {10, 2, 16}, {0, 0}, {{152, 143}, {153, 151}, {156, 150}}, 0x00, 4},
            {{0, 15, 22, 3}, {40, 43, 39}, {0, 0}, {{123, 108}, {137, 121}, {137, 101}}, 0x00, 4},
            {{0, 19, 29, 34}, {10, 16, 20}, {0, 0}, {{150, 118}, {151, 130}, {156, 117}}, 0x00, 4},
            {{0, 4, 14, 28}, {23, 28, 34}, {0, 0}, {{42, 127}, {46, 120}, {50, 127}}, 0x00, 4},
            {{0, 10, 5, 19}, {6, 2, 10}, {0, 0}, {{136, 154}, {153, 151}, {152, 143}}, 0x00, 4},
            {{0, 27, 18, 17}, {46, 42, 41}, {0, 0}, {{137, 101}, {137, 121}, {123, 108}}, 0x00, 4},
            {{0, 2, 11, 21}, {22, 26, 31}, {0, 0}, {{20, 118}, {27, 98}, {46, 99}}, 0x00, 4},
            {{0, 20, 33, 16}, {11, 19, 8}, {0, 0}, {{151, 129}, {165, 132}, {154, 113}}, 0x00, 4},
            {{0, 29, 30, 31}, {16, 17, 18}, {0, 0}, {{150, 118}, {151, 130}, {156, 117}}, 0x00, 4},
            {{0, 5, 10, 7}, {2, 6, 4}, {0, 0}, {{150, 118}, {151, 130}, {156, 117}}, 0x00, 4},
            {{0, 8, 4, 6}, {25, 23, 24}, {0, 0}, {{39, 130}, {42, 127}, {44, 131}}, 0x00, 4},
            {{0, 21, 26, 14}, {31, 33, 28}, {0, 0}, {{46, 99}, {72, 118}, {46, 120}}, 0x00, 4},
            {{0, 3, 0, 15}, {39, 37, 40}, {0, 0}, {{137, 101}, {127, 74}, {123, 108}}, 0x00, 4},
            {{0, 14, 2, 21}, {28, 22, 31}, {0, 0}, {{46, 120}, {20, 118}, {46, 99}}, 0x00, 4},
            {{0, 3, 1, 0}, {39, 38, 37}, {0, 0}, {{137, 101}, {137, 67}, {127, 74}}, 0x00, 4},
            {{0, 23, 20, 16}, {13, 11, 8}, {0, 0}, {{150, 118}, {151, 130}, {156, 117}}, 0x00, 4},
            {{0, 14, 26, 28}, {28, 33, 34}, {0, 0}, {{46, 120}, {72, 118}, {50, 127}}, 0x00, 4},
            {{0, 21, 13, 26}, {31, 27, 33}, {0, 0}, {{46, 99}, {65, 98}, {72, 118}}, 0x00, 4},
            {{0, 12, 20, 23}, {7, 11, 13}, {0, 0}, {{145, 119}, {151, 130}, {150, 118}}, 0x00, 4},
            {{0, 31, 34, 29}, {18, 20, 16}, {0, 0}, {{150, 118}, {151, 130}, {156, 117}}, 0x00, 4},
        },
        .prims05 = {
            {{20, 19, 34, 33}, {19, 20, 10, 11}, {{165, 132}, {172, 147}, {152, 144}, {151, 129}}, 0x00, 4, {0, 0}},
            {{11, 2, 15, 0}, {21, 29, 22, 26}, {{15, 91}, {0, 113}, {20, 118}, {27, 98}}, 0x00, 4, {0, 0}},
            {{3, 22, 10, 9}, {5, 6, 12, 1}, {{165, 132}, {172, 147}, {183, 142}, {178, 130}}, 0x00, 4, {0, 0}},
            {{13, 24, 17, 26}, {33, 30, 32, 27}, {{72, 118}, {92, 113}, {77, 91}, {65, 98}}, 0x00, 4, {0, 0}},
            {{6, 30, 29, 5}, {2, 16, 17, 3}, {{153, 151}, {156, 150}, {161, 156}, {159, 156}}, 0x00, 4, {0, 0}},
            {{20, 9, 10, 19}, {10, 6, 5, 11}, {{152, 144}, {172, 147}, {165, 132}, {151, 129}}, 0x00, 4, {0, 0}},
            {{6, 4, 28, 30}, {35, 34, 23, 24}, {{48, 131}, {50, 127}, {42, 127}, {44, 131}}, 0x00, 4, {0, 0}},
            {{1, 3, 9, 12}, {7, 5, 1, 0}, {{154, 113}, {165, 132}, {178, 130}, {176, 113}}, 0x00, 4, {0, 0}},
            {{25, 16, 33, 27}, {15, 19, 8, 14}, {{178, 130}, {165, 132}, {154, 113}, {167, 118}}, 0x00, 4, {0, 0}},
            {{27, 33, 34, 18}, {9, 20, 19, 15}, {{183, 142}, {172, 147}, {165, 132}, {178, 130}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 22776, -585}, 0},
    },
    /* node 1: type 1, parent 0, next sibling 2, first child 8, next root -1 */
    .node01 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 47, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 12, .copy_in_count = 10,
            .prim_count = {[4] = 22},
            .bbox = {
                {-3047, -1579, -2204, 0}, {3047, 2134, 2482, 0}, {-3047, -1579, -2204, 0},
                {3047, -1579, -2204, 0}, {-3047, -1579, 2482, 0}, {-3047, 2134, -2204, 0},
            },
        },
        .vertices = {
            {-147, 2134, -2204, 0}, {-3048, 945, 1255, 0}, {-1180, 2134, -2204, 0},
            {-1618, 774, 2483, 0}, {-2476, 1221, -1342, 0}, {-202, 639, 2483, 0},
            {147, 2134, -2204, 0}, {3048, 945, 1255, 0}, {1180, 2134, -2204, 0},
            {1618, 774, 2483, 0}, {2476, 1221, -1342, 0}, {202, 639, 2483, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {0, -491, -4066, 0}, {-905, -709, -3931, 0}, {-2763, -1056, -2833, 0},
            {905, -709, -3931, 0}, {2763, -1056, -2833, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {-3550, -1765, 1028, 0}, {-1464, -1989, 3268, 0}, {-73, -1515, 3805, 0},
            {3550, -1765, 1028, 0}, {1464, -1989, 3268, 0}, {73, -1515, 3805, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {-3550, -1765, 1028, 0}, {-2763, -1056, -2833, 0}, {3550, -1765, 1028, 0},
            {2763, -1056, -2833, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(11, 267), BAG2_COPY_OUT(5, 261), BAG2_COPY_OUT(3, 259),
            BAG2_COPY_OUT(1, 257), BAG2_COPY_OUT(4, 260), BAG2_COPY_OUT(2, 258),
            BAG2_COPY_OUT(0, 256), BAG2_COPY_OUT(6, 262), BAG2_COPY_OUT(8, 264),
            BAG2_COPY_OUT(10, 266), BAG2_COPY_OUT(7, 263), BAG2_COPY_OUT(9, 265),
        },
        .copy_in = {
            BAG2_COPY_IN(0, 12), BAG2_COPY_IN(1, 13), BAG2_COPY_IN(11, 14), BAG2_COPY_IN(12, 15),
            BAG2_COPY_IN(21, 16), BAG2_COPY_IN(23, 17), BAG2_COPY_IN(24, 18), BAG2_COPY_IN(25, 19),
            BAG2_COPY_IN(13, 20), BAG2_COPY_IN(16, 21),
        },
        .prims04 = {
            {{0, 21, 8, 6}, {8, 50, 47}, {0, 0}, {{167, 109}, {169, 106}, {163, 106}}, 0x00, 4},
            {{0, 0, 15, 17}, {47, 7, 13}, {0, 0}, {{162, 106}, {158, 109}, {162, 109}}, 0x00, 4},
            {{0, 16, 11, 9}, {31, 57, 56}, {0, 0}, {{64, 101}, {67, 73}, {87, 71}}, 0x00, 4},
            {{0, 3, 16, 14}, {53, 31, 26}, {0, 0}, {{40, 71}, {64, 101}, {42, 99}}, 0x00, 4},
            {{0, 1, 3, 14}, {52, 53, 26}, {0, 0}, {{19, 69}, {40, 71}, {42, 99}}, 0x00, 4},
            {{0, 14, 12, 1}, {26, 37, 52}, {0, 0}, {{42, 99}, {27, 90}, {19, 69}}, 0x00, 4},
            {{0, 4, 1, 12}, {59, 58, 37}, {0, 0}, {{139, 116}, {114, 115}, {127, 139}}, 0x00, 4},
            {{0, 10, 8, 21}, {51, 50, 8}, {0, 0}, {{177, 108}, {169, 106}, {167, 109}}, 0x00, 4},
            {{0, 17, 21, 6}, {13, 8, 47}, {0, 0}, {{162, 109}, {167, 109}, {163, 106}}, 0x00, 4},
            {{0, 21, 19, 10}, {8, 45, 51}, {0, 0}, {{167, 109}, {174, 110}, {177, 108}}, 0x00, 4},
            {{0, 10, 19, 18}, {61, 45, 44}, {0, 0}, {{139, 116}, {137, 131}, {127, 139}}, 0x00, 4},
            {{0, 18, 7, 10}, {44, 60, 61}, {0, 0}, {{127, 139}, {114, 115}, {139, 116}}, 0x00, 4},
            {{0, 16, 5, 11}, {31, 54, 57}, {0, 0}, {{64, 101}, {61, 73}, {67, 73}}, 0x00, 4},
            {{0, 20, 9, 7}, {27, 56, 55}, {0, 0}, {{86, 99}, {87, 71}, {109, 69}}, 0x00, 4},
            {{0, 6, 0, 17}, {47, 47, 13}, {0, 0}, {{163, 106}, {162, 106}, {162, 109}}, 0x00, 4},
            {{0, 0, 2, 15}, {47, 48, 7}, {0, 0}, {{162, 106}, {155, 106}, {158, 109}}, 0x00, 4},
            {{0, 12, 13, 4}, {37, 38, 59}, {0, 0}, {{127, 139}, {137, 131}, {139, 116}}, 0x00, 4},
            {{0, 16, 3, 5}, {31, 53, 54}, {0, 0}, {{64, 101}, {40, 71}, {61, 73}}, 0x00, 4},
            {{0, 15, 2, 4}, {7, 48, 49}, {0, 0}, {{158, 109}, {155, 106}, {148, 108}}, 0x00, 4},
            {{0, 4, 13, 15}, {49, 38, 7}, {0, 0}, {{148, 108}, {151, 110}, {158, 109}}, 0x00, 4},
            {{0, 7, 18, 20}, {55, 44, 27}, {0, 0}, {{109, 69}, {100, 90}, {86, 99}}, 0x00, 4},
            {{0, 20, 16, 9}, {27, 31, 56}, {0, 0}, {{86, 99}, {64, 101}, {87, 71}}, 0x00, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 2761, 869}, 0},
    },
    /* node 2: type 1, parent 0, next sibling 3, first child 6, next root -1 */
    .node02 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 62, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[4] = 29, [5] = 2},
            .bbox = {
                {-1916, -8739, -2725, 0}, {2970, 1065, 2559, 0}, {-3221, -8739, 1123, 0},
                {148, -8739, -3194, 0}, {140, -8739, 3746, 0}, {-3221, 1065, 1123, 0},
            },
        },
        .vertices = {
            {-1796, -3385, 397, 0}, {2400, -2011, -683, 0}, {-378, -6579, 2407, 0},
            {839, -6591, 2122, 0}, {2193, -5032, -618, 0}, {856, -2816, -2278, 0},
            {-610, -3366, 2560, 0}, {-1575, -5696, 222, 0}, {578, -3210, 2403, 0},
            {1768, -2870, 1661, 0}, {-685, -3212, -2060, 0}, {-1171, -739, 2202, 0},
            {2970, -8545, -755, 0}, {-212, -6747, -2639, 0}, {951, -6746, -2568, 0},
            {-1916, -8740, -493, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 3}, {
            {1064, 131, 3953, 0}, {3334, -10, 2379, 0}, {-1995, -970, 3444, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 16}, {
            {-4086, -141, -252, 0}, {3948, 29, -1090, 0}, {-2593, -269, 3159, 0},
            {2778, -111, 3008, 0}, {4045, 85, -639, 0}, {1124, 20, -3939, 0},
            {-1837, -144, 3658, 0}, {-4095, 46, 52, 0}, {1064, 131, 3953, 0}, {3334, -10, 2379, 0},
            {-2494, 108, -3248, 0}, {-1995, -970, 3444, 0}, {3984, 895, -325, 0},
            {-2642, 295, -3116, 0}, {2406, 485, -3280, 0}, {-4070, 460, -13, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {3948, 29, -1090, 0}, {4045, 85, -639, 0}, {3334, -10, 2379, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 4}, {
            {2778, -111, 3008, 0}, {4045, 85, -639, 0}, {3334, -10, 2379, 0}, {3984, 895, -325, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 515), BAG2_COPY_OUT(2, 514), BAG2_COPY_OUT(15, 527),
            BAG2_COPY_OUT(13, 525), BAG2_COPY_OUT(14, 526), BAG2_COPY_OUT(12, 524),
        },
        .copy_in = {
            BAG2_COPY_IN(17, 16), BAG2_COPY_IN(18, 17), BAG2_COPY_IN(26, 18), BAG2_COPY_IN(32, 19),
            BAG2_COPY_IN(30, 20), BAG2_COPY_IN(31, 21), BAG2_COPY_IN(34, 22),
        },
        .prims04 = {
            {{0, 11, 19, 18}, {64, 36, 33}, {0, 0}, {{57, 127}, {55, 123}, {71, 114}}, 0x00, 4},
            {{0, 5, 22, 21}, {70, 20, 18}, {0, 0}, {{169, 113}, {168, 108}, {156, 110}}, 0x00, 4},
            {{0, 0, 20, 11}, {65, 35, 76}, {0, 0}, {{148, 114}, {150, 110}, {153, 109}}, 0x00, 4},
            {{0, 20, 19, 11}, {35, 36, 76}, {0, 0}, {{150, 110}, {151, 109}, {153, 109}}, 0x00, 4},
            {{0, 7, 15, 13}, {72, 80, 78}, {0, 0}, {{150, 118}, {147, 123}, {161, 120}}, 0x00, 4},
            {{0, 1, 17, 22}, {66, 42, 20}, {0, 0}, {{181, 111}, {178, 107}, {168, 108}}, 0x00, 4},
            {{0, 8, 6, 11}, {73, 71, 76}, {0, 0}, {{167, 113}, {158, 114}, {153, 109}}, 0x00, 4},
            {{0, 14, 12, 4}, {79, 77, 69}, {0, 0}, {{170, 120}, {185, 123}, {179, 117}}, 0x00, 4},
            {{0, 5, 21, 10}, {70, 18, 75}, {0, 0}, {{169, 113}, {156, 110}, {157, 113}}, 0x00, 4},
            {{0, 21, 20, 0}, {18, 35, 65}, {0, 0}, {{156, 110}, {150, 110}, {148, 114}}, 0x00, 4},
            {{0, 10, 21, 0}, {75, 18, 65}, {0, 0}, {{157, 113}, {156, 110}, {148, 114}}, 0x00, 4},
            {{0, 1, 4, 9}, {81, 82, 83}, {0, 0}, {{136, 103}, {138, 139}, {116, 116}}, 0x00, 4},
            {{0, 0, 13, 10}, {65, 78, 75}, {0, 0}, {{148, 114}, {161, 120}, {157, 113}}, 0x00, 4},
            {{0, 8, 18, 9}, {62, 33, 63}, {0, 0}, {{74, 148}, {71, 114}, {85, 145}}, 0x00, 4},
            {{0, 11, 18, 8}, {64, 33, 62}, {0, 0}, {{57, 127}, {71, 114}, {74, 148}}, 0x00, 4},
            {{0, 22, 5, 1}, {20, 70, 66}, {0, 0}, {{168, 108}, {169, 113}, {181, 111}}, 0x00, 4},
            {{0, 17, 1, 16}, {42, 81, 41}, {0, 0}, {{137, 70}, {136, 103}, {122, 67}}, 0x00, 4},
            {{0, 9, 3, 8}, {74, 68, 73}, {0, 0}, {{176, 113}, {169, 119}, {167, 113}}, 0x00, 4},
            {{0, 4, 3, 9}, {85, 84, 86}, {0, 0}, {{137, 97}, {115, 115}, {119, 77}}, 0x00, 4},
            {{0, 18, 16, 9}, {33, 41, 63}, {0, 0}, {{71, 114}, {86, 110}, {85, 145}}, 0x00, 4},
            {{0, 2, 15, 7}, {67, 80, 72}, {0, 0}, {{159, 119}, {147, 123}, {150, 118}}, 0x00, 4},
            {{0, 4, 12, 3}, {85, 87, 84}, {0, 0}, {{137, 97}, {137, 132}, {115, 115}}, 0x00, 4},
            {{0, 11, 6, 0}, {76, 71, 65}, {0, 0}, {{153, 109}, {158, 114}, {148, 114}}, 0x00, 4},
            {{0, 4, 1, 5}, {69, 66, 70}, {0, 0}, {{179, 117}, {181, 111}, {169, 113}}, 0x00, 4},
            {{0, 10, 13, 5}, {75, 78, 70}, {0, 0}, {{157, 113}, {161, 120}, {169, 113}}, 0x00, 4},
            {{0, 13, 14, 5}, {78, 79, 70}, {0, 0}, {{161, 120}, {170, 120}, {169, 113}}, 0x00, 4},
            {{0, 13, 0, 7}, {78, 65, 72}, {0, 0}, {{161, 120}, {148, 114}, {150, 118}}, 0x00, 4},
            {{0, 9, 16, 1}, {83, 41, 81}, {0, 0}, {{116, 116}, {122, 67}, {136, 103}}, 0x00, 4},
            {{0, 5, 14, 4}, {70, 79, 69}, {0, 0}, {{169, 113}, {170, 120}, {179, 117}}, 0x00, 4},
        },
        .prims05 = {
            {{0, 6, 2, 7}, {72, 67, 71, 65}, {{150, 118}, {159, 119}, {158, 114}, {148, 114}}, 0x00, 4, {0, 0}},
            {{6, 8, 3, 2}, {67, 68, 73, 71}, {{159, 119}, {169, 119}, {167, 113}, {158, 114}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1754, -1321, -249}, 0},
    },
    /* node 3: type 1, parent 0, next sibling -1, first child 4, next root -1 */
    .node03 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 88, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 7,
            .prim_count = {[4] = 29, [5] = 2},
            .bbox = {
                {-1916, -8739, -2559, 0}, {2970, 1065, 2725, 0}, {-3221, -8739, -1123, 0},
                {140, -8739, -3746, 0}, {148, -8739, 3194, 0}, {-3221, 1065, -1123, 0},
            },
        },
        .vertices = {
            {-1796, -3385, -397, 0}, {2400, -2011, 683, 0}, {-378, -6579, -2407, 0},
            {839, -6591, -2122, 0}, {2193, -5032, 618, 0}, {856, -2816, 2278, 0},
            {-610, -3366, -2560, 0}, {-1575, -5696, -222, 0}, {578, -3210, -2403, 0},
            {1768, -2870, -1661, 0}, {-685, -3212, 2060, 0}, {-1171, -739, -2202, 0},
            {2970, -8545, 755, 0}, {-212, -6747, 2639, 0}, {951, -6746, 2568, 0},
            {-1916, -8740, 493, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 3}, {
            {1064, 131, -3953, 0}, {3334, -10, -2379, 0}, {-1995, -970, -3444, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 16}, {
            {-4086, -141, 252, 0}, {3948, 29, 1090, 0}, {-2593, -269, -3159, 0},
            {2778, -111, -3008, 0}, {4045, 85, 639, 0}, {1124, 20, 3939, 0},
            {-1837, -144, -3658, 0}, {-4095, 46, -52, 0}, {1064, 131, -3953, 0},
            {3334, -10, -2379, 0}, {-2494, 108, 3248, 0}, {-1995, -970, -3444, 0},
            {3984, 895, 325, 0}, {-2642, 295, 3116, 0}, {2406, 485, 3280, 0}, {-4070, 460, 13, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 3}, {
            {3948, 29, 1090, 0}, {4045, 85, 639, 0}, {3334, -10, -2379, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 4}, {
            {2778, -111, -3008, 0}, {4045, 85, 639, 0}, {3334, -10, -2379, 0}, {3984, 895, 325, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 771), BAG2_COPY_OUT(2, 770), BAG2_COPY_OUT(15, 783),
            BAG2_COPY_OUT(13, 781), BAG2_COPY_OUT(14, 782), BAG2_COPY_OUT(12, 780),
        },
        .copy_in = {
            BAG2_COPY_IN(15, 16), BAG2_COPY_IN(22, 17), BAG2_COPY_IN(2, 18), BAG2_COPY_IN(8, 19),
            BAG2_COPY_IN(6, 20), BAG2_COPY_IN(7, 21), BAG2_COPY_IN(10, 22),
        },
        .prims04 = {
            {{0, 18, 19, 11}, {22, 25, 90}, {0, 0}, {{71, 114}, {55, 123}, {57, 127}}, 0x00, 4},
            {{0, 21, 22, 5}, {4, 6, 96}, {0, 0}, {{156, 110}, {168, 108}, {169, 113}}, 0x00, 4},
            {{0, 11, 20, 0}, {102, 24, 91}, {0, 0}, {{153, 109}, {150, 110}, {148, 114}}, 0x00, 4},
            {{0, 11, 19, 20}, {102, 25, 24}, {0, 0}, {{153, 109}, {151, 109}, {150, 110}}, 0x00, 4},
            {{0, 13, 15, 7}, {104, 106, 98}, {0, 0}, {{161, 120}, {147, 123}, {150, 118}}, 0x00, 4},
            {{0, 22, 17, 1}, {6, 43, 92}, {0, 0}, {{168, 108}, {178, 107}, {181, 111}}, 0x00, 4},
            {{0, 11, 6, 8}, {102, 97, 99}, {0, 0}, {{153, 109}, {158, 114}, {167, 113}}, 0x00, 4},
            {{0, 4, 12, 14}, {95, 103, 105}, {0, 0}, {{179, 117}, {185, 123}, {170, 120}}, 0x00, 4},
            {{0, 10, 21, 5}, {101, 4, 96}, {0, 0}, {{157, 113}, {156, 110}, {169, 113}}, 0x00, 4},
            {{0, 0, 20, 21}, {91, 24, 4}, {0, 0}, {{148, 114}, {150, 110}, {156, 110}}, 0x00, 4},
            {{0, 0, 21, 10}, {91, 4, 101}, {0, 0}, {{148, 114}, {156, 110}, {157, 113}}, 0x00, 4},
            {{0, 9, 4, 1}, {109, 108, 107}, {0, 0}, {{116, 116}, {138, 139}, {136, 103}}, 0x00, 4},
            {{0, 10, 13, 0}, {101, 104, 91}, {0, 0}, {{157, 113}, {161, 120}, {148, 114}}, 0x00, 4},
            {{0, 9, 18, 8}, {89, 22, 88}, {0, 0}, {{85, 145}, {71, 114}, {74, 148}}, 0x00, 4},
            {{0, 8, 18, 11}, {88, 22, 90}, {0, 0}, {{74, 148}, {71, 114}, {57, 127}}, 0x00, 4},
            {{0, 1, 5, 22}, {92, 96, 6}, {0, 0}, {{181, 111}, {169, 113}, {168, 108}}, 0x00, 4},
            {{0, 16, 1, 17}, {40, 107, 43}, {0, 0}, {{122, 67}, {136, 103}, {137, 70}}, 0x00, 4},
            {{0, 8, 3, 9}, {99, 94, 100}, {0, 0}, {{167, 113}, {169, 119}, {176, 113}}, 0x00, 4},
            {{0, 9, 3, 4}, {112, 110, 111}, {0, 0}, {{119, 77}, {115, 115}, {137, 97}}, 0x00, 4},
            {{0, 9, 16, 18}, {89, 40, 22}, {0, 0}, {{85, 145}, {86, 110}, {71, 114}}, 0x00, 4},
            {{0, 7, 15, 2}, {98, 106, 93}, {0, 0}, {{150, 118}, {147, 123}, {159, 119}}, 0x00, 4},
            {{0, 3, 12, 4}, {110, 113, 111}, {0, 0}, {{115, 115}, {137, 132}, {137, 97}}, 0x00, 4},
            {{0, 0, 6, 11}, {91, 97, 102}, {0, 0}, {{148, 114}, {158, 114}, {153, 109}}, 0x00, 4},
            {{0, 5, 1, 4}, {96, 92, 95}, {0, 0}, {{169, 113}, {181, 111}, {179, 117}}, 0x00, 4},
            {{0, 5, 13, 10}, {96, 104, 101}, {0, 0}, {{169, 113}, {161, 120}, {157, 113}}, 0x00, 4},
            {{0, 5, 14, 13}, {96, 105, 104}, {0, 0}, {{169, 113}, {170, 120}, {161, 120}}, 0x00, 4},
            {{0, 7, 0, 13}, {98, 91, 104}, {0, 0}, {{150, 118}, {148, 114}, {161, 120}}, 0x00, 4},
            {{0, 1, 16, 9}, {107, 40, 109}, {0, 0}, {{136, 103}, {122, 67}, {116, 116}}, 0x00, 4},
            {{0, 4, 14, 5}, {95, 105, 96}, {0, 0}, {{179, 117}, {170, 120}, {169, 113}}, 0x00, 4},
        },
        .prims05 = {
            {{0, 7, 2, 6}, {97, 93, 98, 91}, {{158, 114}, {159, 119}, {150, 118}, {148, 114}}, 0x00, 4, {0, 0}},
            {{6, 2, 3, 8}, {99, 94, 93, 97}, {{167, 113}, {169, 119}, {159, 119}, {158, 114}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1754, -1321, -249}, 0},
    },
    /* node 4: type 1, parent 3, next sibling -1, first child 5, next root -1 */
    .node04 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 114, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 20, [5] = 4},
            .bbox = {
                {-2670, -11110, -3121, 0}, {3863, 1459, 3776, 0}, {-4076, -11110, -1082, 0},
                {779, -11110, -4157, 0}, {-221, -11110, 5005, 0}, {-4076, 1459, -1082, 0},
            },
        },
        .vertices = {
            {1609, -7409, -2721, 0}, {568, -943, -2786, 0}, {-1069, -7404, -2909, 0},
            {-710, -972, -3005, 0}, {-2116, -4049, -185, 0}, {-1000, -6591, 3777, 0},
            {1162, -2424, 2651, 0}, {-797, -2414, 2722, 0}, {2710, -3864, 195, 0},
            {1853, -6556, 3692, 0}, {578, 647, -2892, 0}, {-857, 652, -3121, 0},
            {3864, -10892, 714, 0}, {-2670, -11111, 159, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 4}, {
            {2804, 360, -2964, 0}, {2530, 64, -3221, 0}, {4052, 575, -167, 0},
            {2337, 578, -3314, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 9}, {
            {-2817, 146, -2970, 0}, {-4091, 160, -127, 0}, {-3006, 765, 2675, 0},
            {2016, 809, 3472, 0}, {-2504, 556, 3194, 0}, {4052, 575, -167, 0},
            {2866, 1057, 2729, 0}, {4038, 646, -235, 0}, {-4079, 311, -198, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {2804, 360, -2964, 0}, {2530, 64, -3221, 0}, {-2817, 146, -2970, 0},
            {-2409, -161, -3309, 0}, {2337, 578, -3314, 0}, {-1918, 425, -3594, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 2}, {
            {2337, 578, -3314, 0}, {-1918, 425, -3594, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 3}, {
            {2804, 360, -2964, 0}, {4052, 575, -167, 0}, {4038, 646, -235, 0},
        } },
        .group5 = { {{127, 127, 127, 0}, 4}, {
            {-2817, 146, -2970, 0}, {-2409, -161, -3309, 0}, {-4091, 160, -127, 0},
            {-1918, 425, -3594, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 1024), BAG2_COPY_OUT(2, 1026), BAG2_COPY_OUT(13, 1037),
            BAG2_COPY_OUT(5, 1029), BAG2_COPY_OUT(9, 1033), BAG2_COPY_OUT(12, 1036),
        },
        .copy_in = {
            BAG2_COPY_IN(770, 14), BAG2_COPY_IN(771, 15), BAG2_COPY_IN(780, 16),
            BAG2_COPY_IN(781, 17), BAG2_COPY_IN(782, 18), BAG2_COPY_IN(783, 19),
        },
        .prims04 = {
            {{0, 15, 10, 16}, {110, 117, 113}, {0, 0}, {{114, 122}, {111, 128}, {137, 139}}, 0x00, 4},
            {{0, 19, 17, 7}, {106, 104, 122}, {0, 0}, {{149, 109}, {159, 106}, {158, 111}}, 0x00, 4},
            {{0, 17, 18, 6}, {104, 105, 121}, {0, 0}, {{159, 106}, {166, 106}, {169, 111}}, 0x00, 4},
            {{0, 8, 12, 9}, {123, 125, 124}, {0, 0}, {{179, 113}, {185, 123}, {173, 117}}, 0x00, 4},
            {{0, 5, 13, 4}, {120, 126, 119}, {0, 0}, {{157, 117}, {147, 123}, {150, 113}}, 0x00, 4},
            {{0, 6, 18, 16}, {121, 105, 113}, {0, 0}, {{169, 111}, {166, 106}, {178, 108}}, 0x00, 4},
            {{0, 16, 10, 1}, {113, 117, 115}, {0, 0}, {{137, 139}, {111, 128}, {111, 140}}, 0x00, 4},
            {{0, 19, 11, 14}, {106, 134, 93}, {0, 0}, {{149, 118}, {161, 114}, {162, 111}}, 0x00, 4},
            {{0, 4, 13, 2}, {119, 126, 118}, {0, 0}, {{150, 113}, {147, 123}, {156, 118}}, 0x00, 4},
            {{0, 8, 9, 6}, {123, 124, 121}, {0, 0}, {{179, 113}, {173, 117}, {169, 111}}, 0x00, 4},
            {{0, 7, 5, 4}, {122, 120, 119}, {0, 0}, {{158, 111}, {157, 117}, {150, 113}}, 0x00, 4},
            {{0, 4, 19, 7}, {119, 106, 122}, {0, 0}, {{150, 113}, {149, 109}, {158, 111}}, 0x00, 4},
            {{0, 6, 16, 8}, {121, 113, 123}, {0, 0}, {{169, 111}, {178, 108}, {179, 113}}, 0x00, 4},
            {{0, 6, 7, 17}, {121, 122, 104}, {0, 0}, {{169, 111}, {158, 111}, {159, 106}}, 0x00, 4},
            {{0, 8, 16, 1}, {116, 113, 115}, {0, 0}, {{137, 164}, {137, 139}, {111, 140}}, 0x00, 4},
            {{0, 0, 12, 8}, {135, 137, 136}, {0, 0}, {{112, 107}, {137, 139}, {137, 79}}, 0x00, 4},
            {{0, 3, 19, 4}, {139, 106, 140}, {0, 0}, {{102, 140}, {72, 138}, {72, 163}}, 0x00, 4},
            {{0, 3, 11, 19}, {139, 141, 106}, {0, 0}, {{102, 140}, {104, 128}, {72, 138}}, 0x00, 4},
            {{0, 8, 1, 0}, {116, 115, 114}, {0, 0}, {{137, 164}, {111, 140}, {110, 189}}, 0x00, 4},
            {{0, 2, 3, 4}, {138, 139, 140}, {0, 0}, {{98, 188}, {102, 140}, {72, 163}}, 0x00, 4},
        },
        .prims05 = {
            {{1, 10, 11, 3}, {130, 132, 131, 128}, {{101, 141}, {100, 129}, {111, 129}, {111, 141}}, 0x00, 4, {0, 0}},
            {{14, 11, 10, 15}, {110, 133, 134, 93}, {{172, 111}, {173, 114}, {161, 114}, {162, 111}}, 0x00, 4, {0, 0}},
            {{3, 2, 0, 1}, {128, 127, 129, 130}, {{111, 141}, {119, 188}, {99, 188}, {101, 141}}, 0x00, 4, {0, 0}},
            {{6, 9, 5, 7}, {122, 120, 124, 121}, {{158, 111}, {157, 117}, {173, 117}, {169, 111}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {399, -8039, 484}, 0},
    },
    /* node 5: type 1, parent 4, next sibling -1, first child -1, next root -1 */
    .node05 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 142, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 3, [4] = 18, [5] = 6, [6] = 2, [7] = 7},
            .bbox = {
                {-2833, -3717, -7127, 0}, {3700, 3176, 4427, 0}, {-3908, -3717, -6687, 0},
                {2341, -3717, -7771, 0}, {-1889, -3717, 4944, 0}, {-3908, 3176, -6687, 0},
            },
        },
        .vertices = {
            {3052, -3718, -3665, 0}, {-1315, -3718, 3490, 0}, {1499, -3718, 3328, 0},
            {-2345, -2631, -4559, 0}, {-2260, -3718, -4593, 0}, {1939, -3718, -6790, 0},
            {-2475, -3718, -578, 0}, {-1501, -855, -6374, 0}, {1727, -860, -6095, 0},
            {-1398, -412, 3408, 0}, {3044, -3718, -50, 0}, {3006, -2748, -3673, 0},
            {1475, -515, 3329, 0}, {-2589, -2751, -622, 0}, {-1296, -3718, -7125, 0},
            {1916, -21, -3914, 0}, {-1486, -2204, 4428, 0}, {-1134, 177, -4093, 0},
            {1710, -2204, 4319, 0}, {1899, -2639, -6814, 0}, {3014, -2739, -95, 0},
            {-1358, -2684, 3457, 0}, {-1372, -2634, -7127, 0}, {1733, -2684, 3308, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 10}, {
            {-2324, 1127, 3179, 0}, {1985, 1128, 3401, 0}, {-4059, -538, 128, 0},
            {3189, 1564, -2040, 0}, {-3047, -1231, 2445, 0}, {-3110, 1695, -2056, 0},
            {2838, -1151, 2720, 0}, {4029, -643, 367, 0}, {-2205, -2190, 2668, 0},
            {2733, -1657, 2562, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 10}, {
            {-3985, 615, -718, 0}, {-2330, 2443, -2320, 0}, {2467, 2330, -2294, 0},
            {3942, 844, -726, 0}, {-4059, -538, 128, 0}, {3189, 1564, -2040, 0},
            {-3110, 1695, -2056, 0}, {2511, 775, -3142, 0}, {4029, -643, 367, 0},
            {-2194, 519, -3420, 0},
        } },
        .group2 = { {{216, 130, 0, 0}, 16}, {
            {4034, 152, -693, 0}, {-2363, -114, 3343, 0}, {1877, -2333, 2795, 0},
            {-3985, 615, -718, 0}, {-3992, -333, -856, 0}, {2527, 66, -3223, 0},
            {-4056, -334, 463, 0}, {3209, -2396, 862, 0}, {3942, 844, -726, 0},
            {-4058, -538, 128, 0}, {-2151, -183, -3481, 0}, {2511, 775, -3142, 0},
            {4029, -643, 367, 0}, {-2205, -2190, 2668, 0}, {-2194, 519, -3420, 0},
            {2733, -1657, 2562, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 2}, {
            {3189, 1564, -2040, 0}, {4029, -643, 367, 0},
        } },
        .group4 = { {{216, 127, 0, 0}, 1}, {
            {0, -4096, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1024, 24), BAG2_COPY_IN(1026, 25), BAG2_COPY_IN(1029, 26),
            BAG2_COPY_IN(1033, 27), BAG2_COPY_IN(1036, 28), BAG2_COPY_IN(1037, 29),
        },
        .prims01 = {
            {{0, 4, 6, 10}, 180, {0, 0}},
            {{2, 10, 6, 1}, 180, {0, 0}},
            {{14, 4, 0, 5}, 180, {0, 0}},
        },
        .prims04 = {
            {{0, 18, 28, 20}, {148, 137, 149}, {0, 0}, {{173, 118}, {183, 116}, {179, 119}}, 0x00, 4},
            {{0, 8, 19, 11}, {154, 159, 155}, {0, 0}, {{83, 233}, {82, 237}, {73, 219}}, 0x00, 1},
            {{0, 17, 29, 13}, {147, 126, 144}, {0, 0}, {{159, 114}, {150, 116}, {152, 119}}, 0x00, 4},
            {{0, 24, 15, 28}, {135, 178, 137}, {0, 0}, {{109, 73}, {105, 91}, {137, 97}}, 0x00, 4},
            {{0, 7, 17, 3}, {153, 158, 152}, {0, 0}, {{109, 235}, {106, 222}, {116, 224}}, 0x00, 1},
            {{0, 11, 15, 8}, {155, 157, 154}, {0, 0}, {{73, 219}, {82, 221}, {83, 233}}, 0x00, 1},
            {{0, 20, 28, 15}, {179, 137, 178}, {0, 0}, {{136, 109}, {137, 97}, {105, 91}}, 0x00, 4},
            {{0, 3, 22, 7}, {152, 161, 153}, {0, 0}, {{116, 224}, {108, 239}, {109, 235}}, 0x00, 1},
            {{0, 15, 11, 20}, {157, 155, 160}, {0, 0}, {{82, 221}, {73, 219}, {73, 198}}, 0x00, 1},
            {{0, 20, 23, 18}, {149, 151, 148}, {0, 0}, {{179, 119}, {173, 119}, {173, 118}}, 0x00, 4},
            {{0, 13, 3, 17}, {156, 152, 158}, {0, 0}, {{118, 201}, {116, 224}, {106, 222}}, 0x00, 1},
            {{0, 13, 29, 16}, {144, 126, 146}, {0, 0}, {{152, 119}, {150, 116}, {157, 118}}, 0x00, 4},
            {{0, 28, 18, 12}, {137, 148, 143}, {0, 0}, {{183, 116}, {173, 118}, {172, 115}}, 0x00, 4},
            {{0, 29, 17, 25}, {126, 147, 138}, {0, 0}, {{150, 116}, {159, 114}, {158, 109}}, 0x00, 4},
            {{0, 28, 12, 27}, {137, 143, 124}, {0, 0}, {{183, 116}, {172, 115}, {173, 107}}, 0x00, 4},
            {{0, 26, 9, 29}, {120, 142, 126}, {0, 0}, {{159, 107}, {157, 115}, {150, 116}}, 0x00, 4},
            {{0, 16, 21, 13}, {146, 150, 144}, {0, 0}, {{157, 118}, {158, 119}, {152, 119}}, 0x00, 4},
            {{0, 9, 16, 29}, {142, 146, 126}, {0, 0}, {{157, 115}, {157, 118}, {150, 116}}, 0x00, 4},
        },
        .prims05 = {
            {{8, 7, 22, 19}, {159, 161, 153, 154}, {{82, 237}, {108, 239}, {109, 235}, {83, 233}}, 0x00, 1, {0, 0}},
            {{15, 17, 7, 8}, {154, 153, 158, 157}, {{83, 233}, {109, 235}, {106, 222}, {82, 221}}, 0x00, 1, {0, 0}},
            {{12, 18, 16, 9}, {142, 146, 148, 143}, {{157, 115}, {157, 118}, {173, 118}, {172, 115}}, 0x00, 4, {0, 0}},
            {{26, 27, 12, 9}, {142, 143, 124, 120}, {{157, 115}, {172, 115}, {173, 107}, {159, 107}}, 0x00, 4, {0, 0}},
            {{21, 16, 18, 23}, {151, 148, 146, 150}, {{173, 119}, {173, 118}, {157, 118}, {158, 119}}, 0x00, 4, {0, 0}},
            {{25, 17, 15, 24}, {135, 145, 147, 138}, {{172, 109}, {174, 114}, {159, 114}, {158, 109}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 10, 2, 23}, {169, 164, 177}, {0, 0}},
            {{0, 23, 20, 10}, {177, 174, 169}, {0, 0}},
        },
        .prims07 = {
            {{6, 13, 21, 1}, {163, 175, 171, 168}},
            {{1, 21, 23, 2}, {164, 177, 175, 163}},
            {{0, 11, 19, 5}, {167, 173, 170, 162}},
            {{5, 19, 22, 14}, {172, 176, 173, 167}},
            {{14, 22, 3, 4}, {166, 165, 176, 172}},
            {{11, 0, 10, 20}, {174, 169, 162, 170}},
            {{13, 6, 4, 3}, {165, 166, 168, 171}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {163, -9733, 654}, 0},
    },
    /* node 6: type 1, parent 2, next sibling -1, first child 7, next root -1 */
    .node06 = {
        .header = {
            .type = 1,
            .vertex_count = 14, .normal_base = 181, .group_count_a = 6, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 20, [5] = 4},
            .bbox = {
                {-2670, -11110, -3776, 0}, {3863, 1459, 3121, 0}, {-4076, -11110, 1082, 0},
                {-221, -11110, -5005, 0}, {779, -11110, 4157, 0}, {-4076, 1459, 1082, 0},
            },
        },
        .vertices = {
            {1609, -7409, 2721, 0}, {568, -943, 2786, 0}, {-1069, -7404, 2909, 0},
            {-710, -972, 3005, 0}, {-2116, -4049, 185, 0}, {-1000, -6591, -3777, 0},
            {1162, -2424, -2651, 0}, {-797, -2414, -2722, 0}, {2710, -3864, -195, 0},
            {1853, -6556, -3692, 0}, {578, 647, 2892, 0}, {-857, 652, 3121, 0},
            {3864, -10892, -714, 0}, {-2670, -11111, -159, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 4}, {
            {2804, 360, 2964, 0}, {2530, 64, 3221, 0}, {4052, 575, 167, 0}, {2337, 578, 3314, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 9}, {
            {-2817, 146, 2970, 0}, {-4091, 160, 127, 0}, {-3006, 765, -2675, 0},
            {2016, 809, -3472, 0}, {-2504, 556, -3194, 0}, {4052, 575, 167, 0},
            {2866, 1057, -2729, 0}, {4038, 646, 235, 0}, {-4079, 311, 198, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {2804, 360, 2964, 0}, {2530, 64, 3221, 0}, {-2817, 146, 2970, 0},
            {-2409, -161, 3309, 0}, {2337, 578, 3314, 0}, {-1918, 425, 3594, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 2}, {
            {2337, 578, 3314, 0}, {-1918, 425, 3594, 0},
        } },
        .group4 = { {{127, 127, 127, 0}, 3}, {
            {2804, 360, 2964, 0}, {4052, 575, 167, 0}, {4038, 646, 235, 0},
        } },
        .group5 = { {{127, 127, 127, 0}, 4}, {
            {-2817, 146, 2970, 0}, {-2409, -161, 3309, 0}, {-4091, 160, 127, 0},
            {-1918, 425, 3594, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(0, 1536), BAG2_COPY_OUT(2, 1538), BAG2_COPY_OUT(13, 1549),
            BAG2_COPY_OUT(5, 1541), BAG2_COPY_OUT(9, 1545), BAG2_COPY_OUT(12, 1548),
        },
        .copy_in = {
            BAG2_COPY_IN(514, 14), BAG2_COPY_IN(515, 15), BAG2_COPY_IN(524, 16),
            BAG2_COPY_IN(525, 17), BAG2_COPY_IN(526, 18), BAG2_COPY_IN(527, 19),
        },
        .prims04 = {
            {{0, 16, 10, 15}, {87, 184, 84}, {0, 0}, {{137, 139}, {111, 128}, {114, 122}}, 0x00, 4},
            {{0, 7, 17, 19}, {189, 78, 80}, {0, 0}, {{158, 111}, {159, 106}, {149, 109}}, 0x00, 4},
            {{0, 6, 18, 17}, {188, 79, 78}, {0, 0}, {{169, 111}, {166, 106}, {159, 106}}, 0x00, 4},
            {{0, 9, 12, 8}, {191, 192, 190}, {0, 0}, {{173, 117}, {185, 123}, {179, 113}}, 0x00, 4},
            {{0, 4, 13, 5}, {186, 193, 187}, {0, 0}, {{150, 113}, {147, 123}, {157, 117}}, 0x00, 4},
            {{0, 16, 18, 6}, {87, 79, 188}, {0, 0}, {{178, 108}, {166, 106}, {169, 111}}, 0x00, 4},
            {{0, 1, 10, 16}, {182, 184, 87}, {0, 0}, {{111, 140}, {111, 128}, {137, 139}}, 0x00, 4},
            {{0, 14, 11, 19}, {67, 201, 80}, {0, 0}, {{162, 111}, {161, 114}, {149, 118}}, 0x00, 4},
            {{0, 2, 13, 4}, {185, 193, 186}, {0, 0}, {{156, 118}, {147, 123}, {150, 113}}, 0x00, 4},
            {{0, 6, 9, 8}, {188, 191, 190}, {0, 0}, {{169, 111}, {173, 117}, {179, 113}}, 0x00, 4},
            {{0, 4, 5, 7}, {186, 187, 189}, {0, 0}, {{150, 113}, {157, 117}, {158, 111}}, 0x00, 4},
            {{0, 7, 19, 4}, {189, 80, 186}, {0, 0}, {{158, 111}, {149, 109}, {150, 113}}, 0x00, 4},
            {{0, 8, 16, 6}, {190, 87, 188}, {0, 0}, {{179, 113}, {178, 108}, {169, 111}}, 0x00, 4},
            {{0, 17, 7, 6}, {78, 189, 188}, {0, 0}, {{159, 106}, {158, 111}, {169, 111}}, 0x00, 4},
            {{0, 1, 16, 8}, {182, 87, 183}, {0, 0}, {{111, 140}, {137, 139}, {137, 164}}, 0x00, 4},
            {{0, 8, 12, 0}, {203, 204, 202}, {0, 0}, {{137, 79}, {137, 139}, {112, 107}}, 0x00, 4},
            {{0, 4, 19, 3}, {207, 80, 206}, {0, 0}, {{72, 163}, {72, 138}, {102, 140}}, 0x00, 4},
            {{0, 19, 11, 3}, {80, 208, 206}, {0, 0}, {{72, 138}, {104, 128}, {102, 140}}, 0x00, 4},
            {{0, 0, 1, 8}, {181, 182, 183}, {0, 0}, {{110, 189}, {111, 140}, {137, 164}}, 0x00, 4},
            {{0, 4, 3, 2}, {207, 206, 205}, {0, 0}, {{72, 163}, {102, 140}, {98, 188}}, 0x00, 4},
        },
        .prims05 = {
            {{1, 3, 11, 10}, {198, 199, 197, 195}, {{111, 129}, {100, 129}, {101, 141}, {111, 141}}, 0x00, 4, {0, 0}},
            {{14, 15, 10, 11}, {201, 200, 84, 67}, {{161, 114}, {173, 114}, {172, 111}, {162, 111}}, 0x00, 4, {0, 0}},
            {{3, 1, 0, 2}, {196, 194, 195, 197}, {{99, 188}, {119, 188}, {111, 141}, {101, 141}}, 0x00, 4, {0, 0}},
            {{6, 7, 5, 9}, {191, 187, 189, 188}, {{173, 117}, {157, 117}, {158, 111}, {169, 111}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {399, -8039, -484}, 0},
    },
    /* node 7: type 1, parent 6, next sibling -1, first child -1, next root -1 */
    .node07 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 209, .group_count_a = 5, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[1] = 3, [4] = 18, [5] = 6, [6] = 2, [7] = 7},
            .bbox = {
                {-2833, -3717, -4427, 0}, {3700, 3176, 7127, 0}, {-3908, -3717, 6687, 0},
                {-1889, -3717, -4944, 0}, {2341, -3717, 7771, 0}, {-3908, 3176, 6687, 0},
            },
        },
        .vertices = {
            {3052, -3718, 3665, 0}, {-1315, -3718, -3490, 0}, {1499, -3718, -3328, 0},
            {-2345, -2631, 4559, 0}, {-2260, -3718, 4593, 0}, {1939, -3718, 6790, 0},
            {-2475, -3718, 578, 0}, {-1501, -855, 6374, 0}, {1727, -860, 6095, 0},
            {-1398, -412, -3408, 0}, {3044, -3718, 50, 0}, {3006, -2748, 3673, 0},
            {1475, -515, -3329, 0}, {-2589, -2751, 622, 0}, {-1296, -3718, 7125, 0},
            {1916, -37, 3914, 0}, {-1486, -2204, -4428, 0}, {-1134, 177, 4093, 0},
            {1710, -2204, -4319, 0}, {1899, -2639, 6814, 0}, {3014, -2739, 95, 0},
            {-1358, -2684, -3457, 0}, {-1372, -2634, 7127, 0}, {1733, -2684, -3308, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 10}, {
            {-2324, 1127, -3179, 0}, {1985, 1128, -3401, 0}, {-4059, -538, -128, 0},
            {3190, 1566, 2037, 0}, {-3047, -1231, -2445, 0}, {-3110, 1697, 2056, 0},
            {2838, -1151, -2720, 0}, {4029, -641, -368, 0}, {-2205, -2190, -2668, 0},
            {2733, -1657, -2562, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 10}, {
            {-3985, 615, 718, 0}, {-2329, 2446, 2318, 0}, {2469, 2334, 2288, 0},
            {3941, 848, 724, 0}, {-4059, -538, -128, 0}, {3190, 1566, 2037, 0},
            {-3110, 1697, 2056, 0}, {2511, 775, 3142, 0}, {4029, -641, -368, 0},
            {-2194, 519, 3420, 0},
        } },
        .group2 = { {{216, 130, 0, 0}, 16}, {
            {4034, 152, 693, 0}, {-2363, -114, -3343, 0}, {1877, -2333, -2795, 0},
            {-3985, 615, 718, 0}, {-3992, -333, 856, 0}, {2527, 66, 3223, 0},
            {-4056, -334, -463, 0}, {3209, -2396, -862, 0}, {3941, 848, 724, 0},
            {-4059, -538, -128, 0}, {-2151, -183, 3481, 0}, {2511, 775, 3142, 0},
            {4029, -641, -368, 0}, {-2205, -2190, -2668, 0}, {-2194, 519, 3420, 0},
            {2733, -1657, -2562, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 2}, {
            {3190, 1566, 2037, 0}, {4029, -641, -368, 0},
        } },
        .group4 = { {{216, 127, 0, 0}, 1}, {
            {0, -4096, 0, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(1536, 24), BAG2_COPY_IN(1538, 25), BAG2_COPY_IN(1541, 26),
            BAG2_COPY_IN(1545, 27), BAG2_COPY_IN(1548, 28), BAG2_COPY_IN(1549, 29),
        },
        .prims01 = {
            {{0, 10, 6, 4}, 247, {0, 0}},
            {{2, 1, 6, 10}, 247, {0, 0}},
            {{14, 5, 0, 4}, 247, {0, 0}},
        },
        .prims04 = {
            {{0, 20, 28, 18}, {216, 204, 215}, {0, 0}, {{179, 119}, {183, 116}, {173, 118}}, 0x00, 4},
            {{0, 11, 19, 8}, {222, 226, 221}, {0, 0}, {{73, 219}, {82, 237}, {83, 233}}, 0x00, 1},
            {{0, 13, 29, 17}, {211, 193, 214}, {0, 0}, {{152, 119}, {150, 116}, {159, 114}}, 0x00, 4},
            {{0, 28, 15, 24}, {204, 245, 202}, {0, 0}, {{137, 97}, {105, 91}, {109, 73}}, 0x00, 4},
            {{0, 3, 17, 7}, {219, 225, 220}, {0, 0}, {{116, 224}, {106, 222}, {109, 235}}, 0x00, 1},
            {{0, 8, 15, 11}, {221, 224, 222}, {0, 0}, {{83, 233}, {82, 221}, {73, 219}}, 0x00, 1},
            {{0, 15, 28, 20}, {245, 204, 246}, {0, 0}, {{105, 91}, {137, 97}, {136, 109}}, 0x00, 4},
            {{0, 7, 22, 3}, {220, 228, 219}, {0, 0}, {{109, 235}, {108, 239}, {116, 224}}, 0x00, 1},
            {{0, 20, 11, 15}, {227, 222, 224}, {0, 0}, {{73, 198}, {73, 219}, {82, 221}}, 0x00, 1},
            {{0, 18, 23, 20}, {215, 218, 216}, {0, 0}, {{173, 118}, {173, 119}, {179, 119}}, 0x00, 4},
            {{0, 17, 3, 13}, {225, 219, 223}, {0, 0}, {{106, 222}, {116, 224}, {118, 201}}, 0x00, 1},
            {{0, 16, 29, 13}, {213, 193, 211}, {0, 0}, {{157, 118}, {150, 116}, {152, 119}}, 0x00, 4},
            {{0, 12, 18, 28}, {210, 215, 204}, {0, 0}, {{172, 115}, {173, 118}, {183, 116}}, 0x00, 4},
            {{0, 25, 17, 29}, {205, 214, 193}, {0, 0}, {{158, 109}, {159, 114}, {150, 116}}, 0x00, 4},
            {{0, 27, 12, 28}, {191, 210, 204}, {0, 0}, {{173, 107}, {172, 115}, {183, 116}}, 0x00, 4},
            {{0, 29, 9, 26}, {193, 209, 187}, {0, 0}, {{150, 116}, {157, 115}, {159, 107}}, 0x00, 4},
            {{0, 13, 21, 16}, {211, 217, 213}, {0, 0}, {{152, 119}, {158, 119}, {157, 118}}, 0x00, 4},
            {{0, 29, 16, 9}, {193, 213, 209}, {0, 0}, {{150, 116}, {157, 118}, {157, 115}}, 0x00, 4},
        },
        .prims05 = {
            {{8, 19, 22, 7}, {220, 228, 226, 221}, {{109, 235}, {108, 239}, {82, 237}, {83, 233}}, 0x00, 1, {0, 0}},
            {{15, 8, 7, 17}, {225, 220, 221, 224}, {{106, 222}, {109, 235}, {83, 233}, {82, 221}}, 0x00, 1, {0, 0}},
            {{12, 9, 16, 18}, {215, 213, 209, 210}, {{173, 118}, {157, 118}, {157, 115}, {172, 115}}, 0x00, 4, {0, 0}},
            {{26, 9, 12, 27}, {191, 210, 209, 187}, {{173, 107}, {172, 115}, {157, 115}, {159, 107}}, 0x00, 4, {0, 0}},
            {{21, 23, 18, 16}, {213, 215, 218, 217}, {{157, 118}, {173, 118}, {173, 119}, {158, 119}}, 0x00, 4, {0, 0}},
            {{25, 24, 15, 17}, {214, 212, 202, 205}, {{159, 114}, {174, 114}, {172, 109}, {158, 109}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 23, 2, 10}, {244, 231, 236}, {0, 0}},
            {{0, 10, 20, 23}, {236, 241, 244}, {0, 0}},
        },
        .prims07 = {
            {{6, 1, 21, 13}, {238, 242, 230, 235}},
            {{1, 2, 23, 21}, {242, 244, 231, 230}},
            {{0, 5, 19, 11}, {237, 240, 234, 229}},
            {{5, 14, 22, 19}, {240, 243, 239, 234}},
            {{14, 4, 3, 22}, {243, 232, 233, 239}},
            {{11, 20, 10, 0}, {229, 236, 241, 237}},
            {{13, 3, 4, 6}, {235, 233, 232, 238}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {163, -9733, -654}, 0},
    },
    /* node 8: type 1, parent 1, next sibling -1, first child 9, next root -1 */
    .node08 = {
        .header = {
            .type = 1,
            .vertex_count = 6, .normal_base = 248, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 4,
            .prim_count = {[4] = 4},
            .bbox = {
                {-451, -385, -2437, 0}, {451, 4826, 2513, 0}, {-479, -385, -2413, 0},
                {421, -385, -2457, 0}, {-236, -385, 2535, 0}, {-479, 4826, -2413, 0},
            },
        },
        .vertices = {
            {0, 3152, -2437, 0}, {452, 4827, -1850, 0}, {0, 2232, 2511, 0}, {-129, 4491, 1633, 0},
            {129, 4491, 1633, 0}, {-452, 4827, -1850, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 1}, {
            {0, -524, -4062, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 1}, {
            {0, 1355, -3865, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 2}, {
            {0, 757, 4025, 0}, {0, 1483, 3818, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(2, 2050), BAG2_COPY_OUT(3, 2051), BAG2_COPY_OUT(4, 2052),
            BAG2_COPY_OUT(0, 2048), BAG2_COPY_OUT(5, 2053), BAG2_COPY_OUT(1, 2049),
        },
        .copy_in = {
            BAG2_COPY_IN(256, 6), BAG2_COPY_IN(262, 7), BAG2_COPY_IN(267, 8), BAG2_COPY_IN(261, 9),
        },
        .prims04 = {
            {{0, 6, 7, 0}, {47, 47, 248}, {0, 0}, {{152, 90}, {152, 90}, {152, 78}}, 0x00, 4},
            {{0, 5, 0, 1}, {249, 249, 249}, {0, 0}, {{0, 223}, {13, 238}, {26, 223}}, 0x00, 4},
            {{0, 2, 3, 4}, {250, 251, 251}, {0, 0}, {{63, 44}, {62, 14}, {64, 14}}, 0x00, 4},
            {{0, 9, 2, 8}, {54, 250, 57}, {0, 0}, {{62, 78}, {63, 44}, {64, 78}}, 0x00, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1024, -31}, 0},
    },
    /* node 9: type 1, parent 8, next sibling 10, first child 18, next root -1 */
    .node09 = {
        .header = {
            .type = 1,
            .vertex_count = 11, .normal_base = 252, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 10,
            .prim_count = {[4] = 22},
            .bbox = {
                {0, -4242, -2839, 0}, {3175, 2014, 2168, 0}, {0, -4242, -2839, 0},
                {3175, -4242, -2839, 0}, {0, -4242, 2168, 0}, {0, 2014, -2839, 0},
            },
        },
        .vertices = {
            {2216, -1489, 2141, 0}, {1846, -183, 2169, 0}, {2054, -1572, -2519, 0},
            {1835, 1639, 15, 0}, {1153, 1560, -592, 0}, {2727, -452, -1391, 0},
            {1341, 2015, 581, 0}, {3175, -1412, 74, 0}, {2066, 864, -1194, 0},
            {1641, 1142, 1539, 0}, {2569, -1954, 1476, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 6}, {
            {711, -1465, 3758, 0}, {-410, 614, 4029, 0}, {2003, 3468, -858, 0},
            {1502, 3679, 993, 0}, {914, 2689, 2951, 0}, {2663, -1449, 2755, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {3339, 868, -2208, 0}, {4051, -353, 493, 0}, {2663, -1449, 2755, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {1614, 902, -3655, 0}, {2003, 3468, -858, 0}, {988, 3408, -2045, 0},
            {3339, 868, -2208, 0}, {1502, 3679, 993, 0}, {1409, 2590, -2844, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 2308), BAG2_COPY_OUT(6, 2310), BAG2_COPY_OUT(8, 2312),
            BAG2_COPY_OUT(3, 2307), BAG2_COPY_OUT(9, 2313), BAG2_COPY_OUT(1, 2305),
            BAG2_COPY_OUT(0, 2304), BAG2_COPY_OUT(10, 2314), BAG2_COPY_OUT(7, 2311),
            BAG2_COPY_OUT(5, 2309),
        },
        .copy_in = {
            BAG2_COPY_IN(2048, 11), BAG2_COPY_IN(260, 12), BAG2_COPY_IN(261, 13),
            BAG2_COPY_IN(2053, 14), BAG2_COPY_IN(259, 15), BAG2_COPY_IN(258, 16),
            BAG2_COPY_IN(2050, 17), BAG2_COPY_IN(256, 18), BAG2_COPY_IN(2051, 19),
            BAG2_COPY_IN(257, 20),
        },
        .prims04 = {
            {{0, 1, 14, 9}, {253, 249, 256}, {0, 0}, {{170, 74}, {157, 66}, {168, 65}}, 0x00, 4},
            {{0, 16, 10, 12}, {48, 257, 59}, {0, 0}, {{164, 91}, {177, 86}, {176, 97}}, 0x00, 4},
            {{0, 7, 20, 12}, {259, 58, 59}, {0, 0}, {{131, 37}, {115, 66}, {140, 62}}, 0x00, 4},
            {{0, 2, 15, 20}, {261, 53, 58}, {0, 0}, {{35, 43}, {41, 76}, {20, 74}}, 0x00, 4},
            {{0, 14, 1, 11}, {249, 253, 249}, {0, 0}, {{157, 66}, {170, 74}, {152, 77}}, 0x00, 4},
            {{0, 2, 19, 17}, {261, 251, 250}, {0, 0}, {{35, 43}, {62, 15}, {64, 44}}, 0x00, 4},
            {{0, 4, 8, 3}, {263, 266, 262}, {0, 0}, {{48, 3}, {34, 12}, {38, 2}}, 0x00, 4},
            {{0, 16, 11, 1}, {48, 249, 253}, {0, 0}, {{164, 91}, {152, 77}, {170, 74}}, 0x00, 4},
            {{0, 2, 8, 19}, {261, 266, 251}, {0, 0}, {{35, 43}, {34, 12}, {62, 15}}, 0x00, 4},
            {{0, 5, 20, 7}, {258, 58, 259}, {0, 0}, {{117, 26}, {115, 66}, {131, 37}}, 0x00, 4},
            {{0, 12, 10, 7}, {59, 260, 259}, {0, 0}, {{140, 62}, {145, 43}, {131, 37}}, 0x00, 4},
            {{0, 13, 15, 2}, {54, 53, 261}, {0, 0}, {{61, 78}, {41, 76}, {35, 43}}, 0x00, 4},
            {{0, 6, 4, 3}, {265, 263, 262}, {0, 0}, {{45, 0}, {48, 3}, {38, 2}}, 0x00, 4},
            {{0, 10, 16, 0}, {257, 48, 252}, {0, 0}, {{177, 86}, {164, 91}, {173, 82}}, 0x00, 4},
            {{0, 19, 8, 4}, {251, 266, 263}, {0, 0}, {{62, 15}, {34, 12}, {48, 3}}, 0x00, 4},
            {{0, 6, 9, 14}, {255, 256, 249}, {0, 0}, {{165, 59}, {168, 65}, {157, 66}}, 0x00, 4},
            {{0, 13, 2, 17}, {54, 261, 250}, {0, 0}, {{61, 78}, {35, 43}, {64, 44}}, 0x00, 4},
            {{0, 16, 18, 11}, {48, 47, 249}, {0, 0}, {{164, 91}, {154, 91}, {152, 77}}, 0x00, 4},
            {{0, 2, 20, 5}, {261, 58, 264}, {0, 0}, {{35, 43}, {20, 74}, {25, 29}}, 0x00, 4},
            {{0, 0, 16, 1}, {252, 48, 253}, {0, 0}, {{173, 82}, {164, 91}, {170, 74}}, 0x00, 4},
            {{0, 2, 5, 8}, {261, 264, 266}, {0, 0}, {{35, 43}, {25, 29}, {34, 12}}, 0x00, 4},
            {{0, 3, 9, 6}, {254, 256, 255}, {0, 0}, {{170, 61}, {168, 65}, {165, 59}}, 0x00, 4},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 3857, -326}, 0},
    },
    /* node 10: type 1, parent 8, next sibling 11, first child 15, next root -1 */
    .node10 = {
        .header = {
            .type = 1,
            .vertex_count = 11, .normal_base = 267, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 10,
            .prim_count = {[4] = 22},
            .bbox = {
                {0, -4242, -2168, 0}, {3175, 2014, 2839, 0}, {0, -4242, 2839, 0},
                {0, -4242, -2168, 0}, {3175, -4242, 2839, 0}, {0, 2014, 2839, 0},
            },
        },
        .vertices = {
            {2216, -1489, -2141, 0}, {1846, -183, -2169, 0}, {2054, -1572, 2519, 0},
            {1835, 1639, -15, 0}, {1153, 1560, 592, 0}, {2727, -452, 1391, 0},
            {1341, 2015, -581, 0}, {3175, -1412, -74, 0}, {2066, 864, 1194, 0},
            {1641, 1142, -1539, 0}, {2569, -1954, -1476, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 6}, {
            {711, -1465, -3758, 0}, {-410, 614, -4029, 0}, {2003, 3468, 858, 0},
            {1502, 3679, -993, 0}, {914, 2689, -2951, 0}, {2663, -1449, -2755, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {3339, 868, 2208, 0}, {4051, -353, -493, 0}, {2663, -1449, -2755, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 6}, {
            {1614, 902, 3655, 0}, {2003, 3468, 858, 0}, {988, 3408, 2045, 0}, {3339, 868, 2208, 0},
            {1502, 3679, -993, 0}, {1409, 2590, 2844, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(4, 2564), BAG2_COPY_OUT(6, 2566), BAG2_COPY_OUT(8, 2568),
            BAG2_COPY_OUT(3, 2563), BAG2_COPY_OUT(9, 2569), BAG2_COPY_OUT(1, 2561),
            BAG2_COPY_OUT(0, 2560), BAG2_COPY_OUT(10, 2570), BAG2_COPY_OUT(7, 2567),
            BAG2_COPY_OUT(5, 2565),
        },
        .copy_in = {
            BAG2_COPY_IN(2048, 11), BAG2_COPY_IN(266, 12), BAG2_COPY_IN(267, 13),
            BAG2_COPY_IN(2049, 14), BAG2_COPY_IN(265, 15), BAG2_COPY_IN(264, 16),
            BAG2_COPY_IN(2050, 17), BAG2_COPY_IN(262, 18), BAG2_COPY_IN(2052, 19),
            BAG2_COPY_IN(263, 20),
        },
        .prims04 = {
            {{0, 9, 14, 1}, {271, 249, 268}, {0, 0}, {{168, 65}, {157, 66}, {170, 74}}, 0x00, 4},
            {{0, 12, 10, 16}, {61, 272, 50}, {0, 0}, {{176, 97}, {177, 86}, {164, 91}}, 0x00, 4},
            {{0, 12, 20, 7}, {61, 60, 274}, {0, 0}, {{139, 65}, {115, 67}, {131, 38}}, 0x00, 4},
            {{0, 20, 15, 2}, {60, 56, 276}, {0, 0}, {{107, 74}, {86, 76}, {93, 43}}, 0x00, 4},
            {{0, 11, 1, 14}, {249, 268, 249}, {0, 0}, {{152, 77}, {170, 74}, {157, 66}}, 0x00, 4},
            {{0, 17, 19, 2}, {250, 251, 276}, {0, 0}, {{63, 44}, {65, 15}, {93, 43}}, 0x00, 4},
            {{0, 3, 8, 4}, {277, 281, 278}, {0, 0}, {{90, 1}, {93, 12}, {80, 3}}, 0x00, 4},
            {{0, 1, 11, 16}, {268, 249, 50}, {0, 0}, {{170, 74}, {152, 77}, {164, 91}}, 0x00, 4},
            {{0, 19, 8, 2}, {251, 281, 276}, {0, 0}, {{65, 15}, {93, 12}, {93, 43}}, 0x00, 4},
            {{0, 7, 20, 5}, {274, 60, 273}, {0, 0}, {{131, 38}, {115, 67}, {118, 26}}, 0x00, 4},
            {{0, 7, 10, 12}, {274, 275, 61}, {0, 0}, {{131, 38}, {144, 45}, {139, 65}}, 0x00, 4},
            {{0, 2, 15, 13}, {276, 56, 57}, {0, 0}, {{93, 43}, {86, 76}, {66, 78}}, 0x00, 4},
            {{0, 3, 4, 6}, {277, 278, 280}, {0, 0}, {{90, 1}, {80, 3}, {82, 0}}, 0x00, 4},
            {{0, 0, 16, 10}, {267, 50, 272}, {0, 0}, {{173, 82}, {164, 91}, {177, 86}}, 0x00, 4},
            {{0, 4, 8, 19}, {278, 281, 251}, {0, 0}, {{80, 3}, {93, 12}, {65, 15}}, 0x00, 4},
            {{0, 14, 9, 6}, {249, 271, 270}, {0, 0}, {{157, 66}, {168, 65}, {165, 59}}, 0x00, 4},
            {{0, 17, 2, 13}, {250, 276, 57}, {0, 0}, {{63, 44}, {93, 43}, {66, 78}}, 0x00, 4},
            {{0, 11, 18, 16}, {249, 47, 50}, {0, 0}, {{152, 77}, {154, 91}, {164, 91}}, 0x00, 4},
            {{0, 5, 20, 2}, {279, 60, 276}, {0, 0}, {{102, 29}, {107, 74}, {93, 43}}, 0x00, 4},
            {{0, 1, 16, 0}, {268, 50, 267}, {0, 0}, {{170, 74}, {164, 91}, {173, 82}}, 0x00, 4},
            {{0, 8, 5, 2}, {281, 279, 276}, {0, 0}, {{93, 12}, {102, 29}, {93, 43}}, 0x00, 4},
            {{0, 6, 9, 3}, {270, 271, 269}, {0, 0}, {{165, 59}, {168, 65}, {170, 61}}, 0x00, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3857, -326}, 0},
    },
    /* node 11: type 1, parent 8, next sibling -1, first child 12, next root -1 */
    .node11 = {
        .header = {
            .type = 1,
            .vertex_count = 21, .normal_base = 282, .group_count_a = 4, .group_count_b = 0, .copy_out_count = 8, .copy_in_count = 8,
            .prim_count = {[4] = 12, [5] = 8, [6] = 14},
            .bbox = {
                {-1811, -1536, -1197, 0}, {1811, 1936, 2285, 0}, {-2329, -1536, 221, 0},
                {173, -1536, -2047, 0}, {-177, -1536, 2596, 0}, {-2329, 1936, 221, 0},
            },
        },
        .vertices = {
            {0, -200, 1357, 0}, {0, 585, -1110, 0}, {1771, 563, -285, 0}, {-873, 1007, 920, 0},
            {-859, 282, 584, 0}, {0, 1090, -745, 0}, {-1771, 563, -285, 0}, {-734, 580, -179, 0},
            {734, 580, -179, 0}, {-1811, 238, 794, 0}, {-1203, 1937, 230, 0}, {873, 1007, 920, 0},
            {1811, 238, 794, 0}, {636, 1255, -419, 0}, {-636, 1255, -419, 0}, {0, 615, -745, 0},
            {1203, 1937, 230, 0}, {0, -549, 1552, 0}, {0, 601, 1324, 0}, {0, -782, 1478, 0},
            {859, 282, 584, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 13}, {
            {0, 2918, 2875, 0}, {0, 1415, -3844, 0}, {2972, 2192, -1773, 0}, {107, 3754, 1634, 0},
            {-2972, 2192, -1773, 0}, {-97, 4048, 620, 0}, {97, 4048, 620, 0},
            {-1795, 1963, 3115, 0}, {1795, 1963, 3115, 0}, {0, 4095, -87, 0}, {0, 569, 4056, 0},
            {0, 1723, 3716, 0}, {-107, 3754, 1634, 0},
        } },
        .group1 = { {{237, 160, 132, 0}, 14}, {
            {0, -693, 4037, 0}, {-3069, -595, 2647, 0}, {-3856, -1018, 935, 0}, {0, 0, -4096, 0},
            {-3298, -761, -2307, 0}, {3298, -761, -2307, 0}, {-3943, -713, -851, 0},
            {3069, -595, 2647, 0}, {2574, -403, -3161, 0}, {-2574, -403, -3161, 0},
            {0, -468, -4069, 0}, {3943, -713, -851, 0}, {0, 169, 4093, 0}, {3856, -1018, 935, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 1}, {
            {0, 1723, 3716, 0},
        } },
        .group3 = { {{96, 43, 25, 0}, 4}, {
            {-3943, -713, -851, 0}, {2574, -403, -3161, 0}, {-2574, -403, -3161, 0},
            {3943, -713, -851, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(18, 2834), BAG2_COPY_OUT(3, 2819), BAG2_COPY_OUT(10, 2826),
            BAG2_COPY_OUT(14, 2830), BAG2_COPY_OUT(5, 2821), BAG2_COPY_OUT(13, 2829),
            BAG2_COPY_OUT(16, 2832), BAG2_COPY_OUT(11, 2827),
        },
        .copy_in = {
            BAG2_COPY_IN(2053, 21), BAG2_COPY_IN(2308, 22), BAG2_COPY_IN(2566, 23),
            BAG2_COPY_IN(2052, 24), BAG2_COPY_IN(2564, 25), BAG2_COPY_IN(2049, 26),
            BAG2_COPY_IN(2051, 27), BAG2_COPY_IN(2310, 28),
        },
        .prims04 = {
            {{0, 17, 9, 0}, {292, 289, 282}, {0, 0}, {{8, 221}, {2, 219}, {8, 220}}, 0x00, 4},
            {{0, 28, 21, 1}, {265, 249, 283}, {0, 0}, {{4, 220}, {7, 223}, {8, 218}}, 0x00, 4},
            {{0, 27, 22, 19}, {251, 263, 309}, {0, 0}, {{27, 246}, {15, 233}, {28, 236}}, 0x00, 4},
            {{0, 27, 19, 24}, {251, 309, 251}, {0, 0}, {{27, 246}, {28, 236}, {30, 246}}, 0x00, 4},
            {{0, 0, 12, 17}, {282, 290, 292}, {0, 0}, {{8, 220}, {14, 219}, {8, 221}}, 0x00, 4},
            {{0, 9, 4, 0}, {289, 285, 282}, {0, 0}, {{2, 219}, {5, 219}, {8, 220}}, 0x00, 4},
            {{0, 23, 2, 1}, {280, 284, 283}, {0, 0}, {{12, 220}, {14, 218}, {8, 218}}, 0x00, 4},
            {{0, 0, 20, 12}, {282, 294, 290}, {0, 0}, {{8, 220}, {11, 219}, {14, 219}}, 0x00, 4},
            {{0, 1, 21, 26}, {283, 249, 249}, {0, 0}, {{8, 218}, {7, 223}, {9, 223}}, 0x00, 4},
            {{0, 19, 25, 24}, {309, 278, 251}, {0, 0}, {{28, 236}, {42, 233}, {30, 246}}, 0x00, 4},
            {{0, 1, 26, 23}, {283, 249, 280}, {0, 0}, {{8, 218}, {9, 223}, {12, 220}}, 0x00, 4},
            {{0, 1, 6, 28}, {283, 286, 265}, {0, 0}, {{8, 218}, {2, 218}, {4, 220}}, 0x00, 4},
        },
        .prims05 = {
            {{15, 7, 6, 1}, {283, 286, 287, 291}, {{8, 218}, {2, 218}, {6, 218}, {8, 218}}, 0x00, 4, {0, 0}},
            {{2, 23, 25, 12}, {290, 278, 280, 284}, {{14, 219}, {12, 221}, {12, 220}, {14, 218}}, 0x00, 4, {0, 0}},
            {{4, 9, 6, 7}, {287, 286, 289, 285}, {{6, 218}, {2, 218}, {2, 219}, {5, 219}}, 0x00, 4, {0, 0}},
            {{15, 1, 2, 8}, {288, 284, 283, 291}, {{10, 218}, {14, 218}, {8, 218}, {8, 218}}, 0x00, 4, {0, 0}},
            {{19, 17, 12, 25}, {278, 290, 292, 293}, {{12, 221}, {14, 219}, {8, 221}, {8, 221}}, 0x00, 4, {0, 0}},
            {{20, 8, 2, 12}, {290, 284, 288, 294}, {{14, 219}, {14, 218}, {10, 218}, {11, 219}}, 0x00, 4, {0, 0}},
            {{19, 22, 9, 17}, {292, 289, 263, 293}, {{8, 221}, {2, 219}, {4, 221}, {8, 221}}, 0x00, 4, {0, 0}},
            {{6, 9, 22, 28}, {265, 263, 289, 286}, {{4, 220}, {4, 221}, {2, 219}, {2, 218}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 16, 13, 8}, {306, 303, 300}, {0, 0}},
            {{0, 3, 18, 0}, {296, 307, 295}, {0, 0}},
            {{0, 15, 8, 13}, {305, 300, 303}, {0, 0}},
            {{0, 4, 10, 3}, {297, 301, 296}, {0, 0}},
            {{0, 15, 13, 5}, {305, 303, 298}, {0, 0}},
            {{0, 20, 0, 11}, {308, 295, 302}, {0, 0}},
            {{0, 11, 16, 20}, {302, 306, 308}, {0, 0}},
            {{0, 3, 0, 4}, {296, 295, 297}, {0, 0}},
            {{0, 10, 4, 7}, {301, 297, 299}, {0, 0}},
            {{0, 5, 14, 15}, {298, 304, 305}, {0, 0}},
            {{0, 8, 20, 16}, {300, 308, 306}, {0, 0}},
            {{0, 0, 18, 11}, {295, 307, 302}, {0, 0}},
            {{0, 14, 7, 15}, {304, 299, 305}, {0, 0}},
            {{0, 7, 14, 10}, {299, 304, 301}, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 6027, -652}, 0},
    },
    /* node 12: type 1, parent 11, next sibling -1, first child 13, next root -1 */
    .node12 = {
        .header = {
            .type = 1,
            .vertex_count = 186, .normal_base = 314, .group_count_a = 15, .group_count_b = 0, .copy_out_count = 13, .copy_in_count = 8,
            .prim_count = {[6] = 153, [7] = 76, [8] = 47, [9] = 10},
            .bbox = {
                {-2949, -1408, -3990, 0}, {2949, 5909, 4654, 0}, {-3194, -1408, 4363, 0},
                {-2777, -1408, -4126, 0}, {2727, -1408, 4654, 0}, {-3194, 5909, 4363, 0},
            },
        },
        .vertices = {
            {-2156, 3218, 1894, 0}, {1056, -367, -3830, 0}, {2313, 1859, -835, 0},
            {0, -578, -3990, 0}, {-1463, 5412, 168, 0}, {-1696, 574, -521, 0},
            {-1354, -421, -760, 0}, {-1160, 161, -1420, 0}, {-126, 409, 3394, 0},
            {-418, 427, 2895, 0}, {2336, 1050, -2432, 0}, {-195, -1245, 2218, 0},
            {-198, -773, 2433, 0}, {-261, -568, 2665, 0}, {-120, -146, 2910, 0},
            {-948, 469, 2703, 0}, {-152, 634, 3469, 0}, {-1614, 1028, 2055, 0},
            {-1366, 2636, -2467, 0}, {-1741, 2473, 2161, 0}, {-2771, 2194, 117, 0},
            {-1821, 636, -1021, 0}, {-783, -199, -1199, 0}, {-1486, -95, -1107, 0},
            {-1056, -367, -3830, 0}, {-1080, 1481, -2130, 0}, {-509, 547, -1782, 0},
            {-463, -265, -1133, 0}, {-2113, 1066, 939, 0}, {-1463, 3524, 2665, 0},
            {-1011, -476, -3727, 0}, {-1372, 4093, 2771, 0}, {-2111, 477, 854, 0},
            {-2269, 1028, 892, 0}, {-2313, 1859, -835, 0}, {0, 719, -1875, 0},
            {-1074, 4186, -2389, 0}, {1496, 836, -1515, 0}, {-654, 4759, 2856, 0},
            {2135, 4155, 1803, 0}, {1231, 5273, 1689, 0}, {242, 4424, 3061, 0},
            {-1337, 1049, -1524, 0}, {-85, 926, 3153, 0}, {838, 4481, 2841, 0},
            {-251, -1408, 1896, 0}, {-875, -1186, 1334, 0}, {-1496, 836, -1515, 0},
            {803, -939, 2012, 0}, {-2336, 1050, -2432, 0}, {1362, -665, 704, 0}, {1769, 67, 588, 0},
            {2237, 2843, 1729, 0}, {1696, 574, -521, 0}, {2439, 2179, 117, 0},
            {2029, 4440, -1225, 0}, {1354, -421, -760, 0}, {1160, 161, -1420, 0},
            {126, 409, 3394, 0}, {0, -632, -3882, 0}, {195, -1245, 2218, 0}, {198, -773, 2433, 0},
            {261, -568, 2665, 0}, {671, -145, 2469, 0}, {120, -146, 2910, 0}, {1771, -31, 1656, 0},
            {2353, 1709, -723, 0}, {1358, -247, 2144, 0}, {948, 469, 2703, 0}, {2119, 1663, 528, 0},
            {152, 634, 3469, 0}, {1614, 1028, 2055, 0}, {1913, 1451, 1694, 0}, {1920, 790, 1929, 0},
            {1366, 2636, -2467, 0}, {1741, 2473, 2161, 0}, {2849, 1651, -880, 0},
            {2407, 735, -652, 0}, {2771, 2194, 117, 0}, {1821, 636, -1021, 0},
            {783, -199, -1199, 0}, {932, -462, -865, 0}, {1486, -95, -1107, 0}, {0, 1578, -2397, 0},
            {1080, 1481, -2130, 0}, {509, 547, -1782, 0}, {463, -265, -1133, 0},
            {2060, 3434, -1620, 0}, {1970, 41, 367, 0}, {1744, 94, 332, 0}, {1966, 482, 921, 0},
            {2113, 1066, 939, 0}, {2123, 317, -3182, 0}, {2513, 2888, 1240, 0},
            {2244, 4557, 625, 0}, {2111, 477, 854, 0}, {2269, 1028, 892, 0}, {2426, 2041, 984, 0},
            {2558, 3329, 334, 0}, {2463, 3477, -555, 0}, {2949, 2232, -639, 0},
            {2424, 2169, -366, 0}, {0, 5450, 2025, 0}, {1254, 5317, -1083, 0}, {0, 4186, -2537, 0},
            {1074, 4186, -2389, 0}, {1424, -658, 1392, 0}, {-2018, 371, -3320, 0},
            {1567, 4639, 2237, 0}, {323, 4772, 2791, 0}, {-2123, 317, -3182, 0},
            {251, -1408, 1896, 0}, {1479, 556, 2363, 0}, {875, -1186, 1334, 0},
            {1463, 5412, 168, 0}, {0, 2737, -2723, 0}, {0, 121, 2916, 0}, {0, 5775, -679, 0},
            {0, -316, 2712, 0}, {1011, -476, -3727, 0}, {0, 5895, 751, 0}, {1337, 1049, -1524, 0},
            {2018, 371, -3320, 0}, {-1254, 5317, -1083, 0}, {2156, 3218, 1894, 0},
            {-803, -939, 2012, 0}, {-1362, -665, 704, 0}, {-1769, 67, 588, 0},
            {-2237, 2843, 1729, 0}, {-2135, 4155, 1803, 0}, {-2439, 2179, 117, 0},
            {-2029, 4440, -1225, 0}, {-1231, 5273, 1689, 0}, {-1567, 4639, 2237, 0},
            {-671, -145, 2469, 0}, {-1771, -31, 1656, 0}, {-2353, 1709, -723, 0},
            {-1358, -247, 2144, 0}, {-2119, 1663, 528, 0}, {-1913, 1451, 1694, 0},
            {-1920, 790, 1929, 0}, {-2849, 1651, -880, 0}, {-2407, 735, -652, 0},
            {-932, -462, -865, 0}, {-2060, 3434, -1620, 0}, {-1970, 41, 367, 0},
            {-1744, 94, 332, 0}, {-1966, 482, 921, 0}, {-2513, 2888, 1240, 0},
            {-2244, 4557, 625, 0}, {-2426, 2041, 984, 0}, {-2558, 3329, 334, 0},
            {-2463, 3477, -555, 0}, {-2949, 2232, -639, 0}, {-2424, 2169, -366, 0},
            {-1424, -658, 1392, 0}, {-1479, 556, 2363, 0}, {0, 112, -1298, 0}, {0, 5193, -1705, 0},
            {-916, 2667, 2981, 0}, {-431, 902, 2694, 0}, {-432, 3665, 3227, 0},
            {-141, 1396, 2940, 0}, {418, 427, 2895, 0}, {431, 902, 2694, 0}, {85, 926, 3153, 0},
            {141, 1396, 2940, 0}, {916, 2667, 2981, 0}, {1463, 3524, 2665, 0}, {234, 2798, 3272, 0},
            {432, 3665, 3227, 0}, {1372, 4093, 2771, 0}, {0, 1884, 3066, 0}, {-234, 2798, 3272, 0},
            {876, 5412, 3750, 0}, {1439, 5007, 3250, 0}, {1059, 5678, 3413, 0},
            {2727, 4618, 4654, 0}, {1361, 5409, 3137, 0}, {980, 5000, 3771, 0},
            {1585, 5643, 4257, 0}, {1998, 5089, 4435, 0}, {2303, 5101, 4067, 0},
            {1823, 5909, 4005, 0}, {2005, 5668, 3727, 0}, {2441, 5460, 4474, 0},
        },
        .group0 = { {{96, 43, 25, 0}, 43}, {
            {-3353, -60, 2352, 0}, {-3623, -1700, 873, 0}, {-3121, -2371, 1189, 0},
            {-2121, -1454, -3189, 0}, {-3469, -1518, -1562, 0}, {-326, -2551, -3188, 0},
            {-3546, -1318, -1570, 0}, {15, -2509, -3237, 0}, {498, -2948, -2800, 0},
            {-1200, -535, 3880, 0}, {-2677, -2159, -2225, 0}, {-3600, -1253, 1499, 0},
            {2386, -1515, -2965, 0}, {-2386, -1515, -2965, 0}, {3333, -662, 2287, 0},
            {3623, -1700, 873, 0}, {4025, -636, -417, 0}, {3121, -2371, 1189, 0},
            {2121, -1454, -3189, 0}, {3664, -1544, -984, 0}, {2203, -1333, -3185, 0},
            {3469, -1518, -1562, 0}, {326, -2551, -3188, 0}, {735, -3743, -1492, 0},
            {3546, -1318, -1570, 0}, {-15, -2509, -3237, 0}, {-498, -2948, -2800, 0},
            {-858, -3963, 578, 0}, {1200, -535, 3880, 0}, {3942, -130, 1105, 0},
            {2677, -2159, -2225, 0}, {3600, -1253, 1499, 0}, {3528, -725, 1951, 0},
            {3353, -60, 2352, 0}, {-3333, -662, 2287, 0}, {-4025, -636, -417, 0},
            {-3664, -1544, -984, 0}, {-2203, -1333, -3185, 0}, {-735, -3743, -1492, 0},
            {858, -3963, 578, 0}, {-3942, -130, 1105, 0}, {-3528, -725, 1951, 0},
            {0, -3013, -2775, 0},
        } },
        .group1 = { {{63, 102, 159, 0}, 66}, {
            {-3353, -60, 2352, 0}, {1882, -2811, -2310, 0}, {3376, -948, -2118, 0},
            {0, -3338, -2374, 0}, {-2219, 3442, 67, 0}, {3997, -115, -888, 0},
            {-2298, -459, -3359, 0}, {-1882, -2810, -2310, 0}, {-1843, -1931, -3107, 0},
            {-250, -3573, 1987, 0}, {-2581, -278, 3168, 0}, {-1445, -3825, 247, 0},
            {-2427, 868, 3184, 0}, {-3376, -948, -2118, 0}, {0, -2587, -3175, 0},
            {-1818, 1817, -3189, 0}, {1307, -3439, 1800, 0}, {3504, 1091, 1820, 0},
            {1955, 3341, 1338, 0}, {-2244, -2271, -2566, 0}, {-1307, -3439, 1800, 0},
            {-3997, -115, -888, 0}, {4025, -636, -417, 0}, {3363, 1715, -1590, 0},
            {0, -4087, 275, 0}, {3024, -2501, 1173, 0}, {2298, -459, -3359, 0},
            {1843, -1931, -3107, 0}, {250, -3573, 1987, 0}, {3454, 366, -2170, 0},
            {3381, -2309, -102, 0}, {3942, -130, 1105, 0}, {3482, 2135, 302, 0},
            {4079, 368, -35, 0}, {3978, 391, -894, 0}, {4033, -600, -392, 0}, {277, 3484, 2135, 0},
            {1753, 3278, -1720, 0}, {0, 1590, -3775, 0}, {1818, 1817, -3189, 0},
            {-3323, -566, -2327, 0}, {2181, 2512, 2390, 0}, {-3381, -2309, -102, 0},
            {2219, 3442, 67, 0}, {0, 3897, -1262, 0}, {1445, -3825, 247, 0}, {0, 4062, 527, 0},
            {2244, -2271, -2566, 0}, {3323, -566, -2327, 0}, {-1753, 3278, -1720, 0},
            {3353, -60, 2352, 0}, {-3504, 1091, 1820, 0}, {-4025, -636, -417, 0},
            {-3363, 1715, -1590, 0}, {-1920, 3347, 1375, 0}, {-2595, 2259, 2223, 0},
            {-3024, -2501, 1173, 0}, {-3454, 366, -2170, 0}, {-3942, -130, 1105, 0},
            {-3482, 2135, 302, 0}, {-4079, 368, -35, 0}, {-3978, 391, -894, 0},
            {-4033, -600, -392, 0}, {0, 3099, -2679, 0}, {2581, -278, 3168, 0},
            {2369, 932, 3209, 0},
        } },
        .group2 = { {{63, 102, 159, 0}, 14}, {
            {-2581, -278, 3168, 0}, {-2427, 868, 3184, 0}, {-974, 2430, 3150, 0},
            {417, 1607, 3745, 0}, {1578, 2197, 3075, 0}, {277, 3484, 2135, 0},
            {2181, 2512, 2390, 0}, {568, 2943, 2791, 0}, {-1920, 3347, 1375, 0},
            {-2595, 2259, 2223, 0}, {-1213, 313, 3900, 0}, {2581, -278, 3168, 0},
            {1121, 338, 3925, 0}, {2369, 932, 3209, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 14}, {
            {-2581, -278, 3168, 0}, {-2427, 868, 3184, 0}, {-974, 2430, 3150, 0},
            {417, 1607, 3745, 0}, {1578, 2197, 3075, 0}, {277, 3484, 2135, 0},
            {2181, 2512, 2390, 0}, {568, 2943, 2791, 0}, {-1920, 3347, 1375, 0},
            {-2595, 2259, 2223, 0}, {-1213, 313, 3900, 0}, {2581, -278, 3168, 0},
            {1121, 338, 3925, 0}, {2369, 932, 3209, 0},
        } },
        .group4 = { {{237, 160, 132, 0}, 5}, {
            {-1677, -2604, 2681, 0}, {-2647, -463, 3091, 0}, {1677, -2604, 2681, 0},
            {0, -3697, 1762, 0}, {2647, -463, 3091, 0},
        } },
        .group5 = { {{237, 160, 132, 0}, 82}, {
            {-374, -2687, -3068, 0}, {-1677, -2604, 2681, 0}, {-2647, -463, 3091, 0},
            {-1085, -2664, 2916, 0}, {-1477, -2228, 3103, 0}, {-947, -1744, 3583, 0},
            {-1753, 7, 3702, 0}, {-2467, 670, 3200, 0}, {-2450, 492, 3245, 0},
            {-1460, 2822, 2585, 0}, {-3923, -1097, 433, 0}, {-1971, 2147, 2878, 0},
            {-1212, -3829, 805, 0}, {-2151, -3470, -336, 0}, {2170, -2317, 2589, 0},
            {2725, -2718, -1400, 0}, {3825, -1463, -97, 0}, {3333, -662, 2287, 0},
            {374, -2687, -3068, 0}, {-263, 3684, 1770, 0}, {1677, -2604, 2681, 0},
            {1085, -2664, 2916, 0}, {1477, -2228, 3103, 0}, {947, -1744, 3583, 0},
            {3645, -1696, 781, 0}, {-1206, 919, -3805, 0}, {2535, -1811, 2659, 0},
            {1753, 7, 3702, 0}, {3675, -563, 1718, 0}, {2467, 670, 3200, 0}, {2450, 492, 3245, 0},
            {3103, 44, 2674, 0}, {3490, -425, 2101, 0}, {2814, -912, -2833, 0},
            {2768, -2623, -1493, 0}, {1460, 2822, 2585, 0}, {2488, -3243, 263, 0},
            {1484, -3406, -1724, 0}, {3913, -1173, -291, 0}, {3923, -1097, 433, 0},
            {3900, -702, 1039, 0}, {945, 3624, -1657, 0}, {-990, 3528, -1831, 0},
            {3033, -2624, 834, 0}, {1212, -3829, 805, 0}, {2509, 140, 3234, 0},
            {2151, -3470, -336, 0}, {0, -33, 4096, 0}, {-2170, -2317, 2589, 0},
            {-2725, -2718, -1400, 0}, {-3825, -1463, -97, 0}, {-3333, -662, 2287, 0},
            {263, 3684, 1770, 0}, {-3645, -1696, 781, 0}, {1206, 919, -3805, 0},
            {-2535, -1811, 2659, 0}, {-3675, -563, 1718, 0}, {-3103, 44, 2674, 0},
            {-3490, -425, 2101, 0}, {-2814, -912, -2833, 0}, {-2768, -2623, -1493, 0},
            {-2488, -3243, 263, 0}, {-1484, -3406, -1724, 0}, {-3913, -1173, -291, 0},
            {-3900, -702, 1039, 0}, {-945, 3624, -1657, 0}, {990, 3528, -1831, 0},
            {-3033, -2624, 834, 0}, {-2509, 140, 3234, 0}, {-1897, -668, 3568, 0},
            {-2021, 462, 3532, 0}, {-1213, 313, 3900, 0}, {-1247, -56, 3901, 0},
            {2647, -463, 3091, 0}, {2021, 462, 3532, 0}, {1971, 2147, 2878, 0},
            {1247, -56, 3901, 0}, {1897, -668, 3568, 0}, {751, -519, 3993, 0}, {1121, 338, 3925, 0},
            {0, -983, 3976, 0}, {-751, -519, 3993, 0},
        } },
        .group6 = { {{237, 160, 132, 0}, 17}, {
            {-2647, -463, 3091, 0}, {-1477, -2228, 3103, 0}, {-1282, -1670, 3513, 0},
            {-947, -1744, 3583, 0}, {-1753, 7, 3702, 0}, {2170, -2317, 2589, 0},
            {1477, -2228, 3103, 0}, {1282, -1670, 3513, 0}, {1903, -1809, 3144, 0},
            {947, -1744, 3583, 0}, {2535, -1811, 2659, 0}, {1753, 7, 3702, 0}, {0, -1870, 3644, 0},
            {-2170, -2317, 2589, 0}, {-1903, -1809, 3144, 0}, {-2535, -1811, 2659, 0},
            {2647, -463, 3091, 0},
        } },
        .group7 = { {{237, 160, 132, 0}, 17}, {
            {-2647, -463, 3091, 0}, {-1477, -2228, 3103, 0}, {-1282, -1670, 3513, 0},
            {-947, -1744, 3583, 0}, {-1753, 7, 3702, 0}, {2170, -2317, 2589, 0},
            {1477, -2228, 3103, 0}, {1282, -1670, 3513, 0}, {1903, -1809, 3144, 0},
            {947, -1744, 3583, 0}, {2535, -1811, 2659, 0}, {1753, 7, 3702, 0}, {0, -1870, 3644, 0},
            {-2170, -2317, 2589, 0}, {-1903, -1809, 3144, 0}, {-2535, -1811, 2659, 0},
            {2647, -463, 3091, 0},
        } },
        .group8 = { {{237, 160, 132, 0}, 23}, {
            {-3353, -60, 2352, 0}, {-2450, 492, 3245, 0}, {-2973, -595, 2754, 0},
            {-2581, -278, 3168, 0}, {3333, -662, 2287, 0}, {2450, 492, 3245, 0},
            {3103, 44, 2674, 0}, {2973, -595, 2754, 0}, {3353, -60, 2352, 0},
            {-3333, -662, 2287, 0}, {-3103, 44, 2674, 0}, {-1897, -668, 3568, 0},
            {-2021, 462, 3532, 0}, {-1213, 313, 3900, 0}, {-1247, -56, 3901, 0},
            {2021, 462, 3532, 0}, {1247, -56, 3901, 0}, {1897, -668, 3568, 0},
            {2581, -278, 3168, 0}, {751, -519, 3993, 0}, {1121, 338, 3925, 0}, {0, -983, 3976, 0},
            {-751, -519, 3993, 0},
        } },
        .group9 = { {{127, 127, 127, 0}, 23}, {
            {-3353, -60, 2352, 0}, {-2450, 492, 3245, 0}, {-2973, -595, 2754, 0},
            {-2581, -278, 3168, 0}, {3333, -662, 2287, 0}, {2450, 492, 3245, 0},
            {3103, 44, 2674, 0}, {2973, -595, 2754, 0}, {3353, -60, 2352, 0},
            {-3333, -662, 2287, 0}, {-3103, 44, 2674, 0}, {-1897, -668, 3568, 0},
            {-2021, 462, 3532, 0}, {-1213, 313, 3900, 0}, {-1247, -56, 3901, 0},
            {2021, 462, 3532, 0}, {1247, -56, 3901, 0}, {1897, -668, 3568, 0},
            {2581, -278, 3168, 0}, {751, -519, 3993, 0}, {1121, 338, 3925, 0}, {0, -983, 3976, 0},
            {-751, -519, 3993, 0},
        } },
        .group10 = { {{63, 102, 159, 0}, 10}, {
            {-2298, -459, -3359, 0}, {-1843, -1931, -3107, 0}, {0, -2587, -3175, 0},
            {-1818, 1817, -3189, 0}, {2298, -459, -3359, 0}, {0, -1683, -3734, 0},
            {1843, -1931, -3107, 0}, {0, 1590, -3775, 0}, {1818, 1817, -3189, 0},
            {0, -400, -4076, 0},
        } },
        .group11 = { {{127, 127, 127, 0}, 20}, {
            {-3121, -2371, 1189, 0}, {-2121, -1454, -3189, 0}, {-2298, -459, -3359, 0},
            {-326, -2551, -3188, 0}, {-3546, -1318, -1570, 0}, {-1843, -1931, -3107, 0},
            {0, -2587, -3175, 0}, {-1818, 1817, -3189, 0}, {3121, -2371, 1189, 0},
            {2121, -1454, -3189, 0}, {2298, -459, -3359, 0}, {326, -2551, -3188, 0},
            {735, -3743, -1492, 0}, {3546, -1318, -1570, 0}, {0, -1683, -3734, 0},
            {1843, -1931, -3107, 0}, {0, 1590, -3775, 0}, {1818, 1817, -3189, 0},
            {0, -400, -4076, 0}, {-735, -3743, -1492, 0},
        } },
        .group12 = { {{96, 43, 25, 0}, 21}, {
            {-3378, 609, 2235, 0}, {1743, 199, -3701, 0}, {-879, -3987, -334, 0},
            {-361, -3872, -1286, 0}, {1484, -3406, -1724, 0}, {-2292, 2651, -2121, 0},
            {879, -3987, -334, 0}, {361, -3872, -1286, 0}, {-1484, -3406, -1724, 0},
            {-3184, 1469, 2118, 0}, {2680, -346, -3078, 0}, {-1574, 3593, -1179, 0},
            {3017, 1526, 2312, 0}, {1479, 1370, -3566, 0}, {-2419, -495, 3268, 0},
            {-1512, 1782, 3364, 0}, {-1572, 54, 3782, 0}, {3255, 251, -2474, 0},
            {441, 4052, 409, 0}, {2826, 1915, -2264, 0}, {2201, 2979, 1748, 0},
        } },
        .group13 = { {{63, 102, 159, 0}, 7}, {
            {-941, 3449, -2000, 0}, {-1820, 3236, -1729, 0}, {0, 3501, -2126, 0},
            {-2106, 3122, -1611, 0}, {941, 3449, -2000, 0}, {1820, 3236, -1729, 0},
            {2106, 3122, -1611, 0},
        } },
        .group14 = { {{96, 43, 25, 0}, 4}, {
            {1409, -3447, 1706, 0}, {871, -3886, 958, 0}, {-1723, -3383, -1539, 0},
            {-765, -3956, -735, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(41, 3113), BAG2_COPY_OUT(109, 3181), BAG2_COPY_OUT(44, 3116),
            BAG2_COPY_OUT(81, 3153), BAG2_COPY_OUT(80, 3152), BAG2_COPY_OUT(57, 3129),
            BAG2_COPY_OUT(82, 3154), BAG2_COPY_OUT(56, 3128), BAG2_COPY_OUT(143, 3215),
            BAG2_COPY_OUT(22, 3094), BAG2_COPY_OUT(7, 3079), BAG2_COPY_OUT(23, 3095),
            BAG2_COPY_OUT(6, 3078),
        },
        .copy_in = {
            BAG2_COPY_IN(2819, 186), BAG2_COPY_IN(2827, 187), BAG2_COPY_IN(2832, 188),
            BAG2_COPY_IN(2829, 189), BAG2_COPY_IN(2834, 190), BAG2_COPY_IN(2821, 191),
            BAG2_COPY_IN(2826, 192), BAG2_COPY_IN(2830, 193),
        },
        .prims06 = {
            {{0, 37, 57, 79}, {326, 332, 335}, {0, 0}},
            {{0, 34, 42, 25}, {370, 376, 365}, {0, 0}},
            {{0, 49, 110, 107}, {378, 399, 397}, {0, 0}},
            {{0, 53, 66, 79}, {329, 333, 335}, {0, 0}},
            {{0, 39, 171, 108}, {374, 422, 398}, {0, 0}},
            {{0, 2, 87, 74}, {359, 386, 383}, {0, 0}},
            {{0, 26, 59, 30}, {366, 381, 368}, {0, 0}},
            {{0, 116, 8, 58}, {454, 451, 453}, {0, 0}},
            {{0, 36, 158, 123}, {372, 420, 406}, {0, 0}},
            {{0, 158, 36, 104}, {420, 372, 395}, {0, 0}},
            {{0, 45, 111, 190}, {468, 500, 307}, {0, 0}},
            {{0, 64, 14, 116}, {479, 461, 503}, {0, 0}},
            {{0, 150, 140, 28}, {520, 514, 466}, {0, 0}},
            {{0, 137, 125, 155}, {511, 504, 523}, {0, 0}},
            {{0, 155, 46, 126}, {523, 469, 505}, {0, 0}},
            {{0, 91, 73, 97}, {495, 488, 496}, {0, 0}},
            {{0, 48, 60, 61}, {470, 477, 478}, {0, 0}},
            {{0, 116, 14, 9}, {503, 461, 458}, {0, 0}},
            {{0, 40, 114, 94}, {375, 400, 389}, {0, 0}},
            {{0, 117, 158, 103}, {401, 420, 394}, {0, 0}},
            {{0, 123, 131, 36}, {406, 410, 372}, {0, 0}},
            {{0, 163, 64, 116}, {529, 479, 503}, {0, 0}},
            {{0, 89, 188, 50}, {493, 306, 471}, {0, 0}},
            {{0, 50, 51, 89}, {471, 472, 493}, {0, 0}},
            {{0, 84, 121, 2}, {384, 404, 359}, {0, 0}},
            {{0, 95, 69, 90}, {344, 334, 341}, {0, 0}},
            {{0, 139, 140, 150}, {513, 514, 520}, {0, 0}},
            {{0, 28, 33, 150}, {323, 325, 355}, {0, 0}},
            {{0, 105, 74, 87}, {396, 383, 386}, {0, 0}},
            {{0, 76, 77, 69}, {489, 490, 484}, {0, 0}},
            {{0, 71, 112, 68}, {486, 501, 483}, {0, 0}},
            {{0, 102, 120, 40}, {393, 403, 375}, {0, 0}},
            {{0, 103, 158, 105}, {394, 420, 396}, {0, 0}},
            {{0, 138, 147, 127}, {512, 519, 506}, {0, 0}},
            {{0, 150, 128, 139}, {520, 507, 513}, {0, 0}},
            {{0, 122, 92, 10}, {405, 387, 362}, {0, 0}},
            {{0, 26, 157, 85}, {321, 356, 339}, {0, 0}},
            {{0, 35, 121, 84}, {371, 404, 384}, {0, 0}},
            {{0, 97, 73, 72}, {496, 488, 487}, {0, 0}},
            {{0, 54, 97, 93}, {330, 346, 343}, {0, 0}},
            {{0, 157, 86, 85}, {356, 340, 339}, {0, 0}},
            {{0, 37, 79, 66}, {326, 335, 333}, {0, 0}},
            {{0, 25, 42, 35}, {365, 376, 371}, {0, 0}},
            {{0, 132, 120, 102}, {411, 403, 393}, {0, 0}},
            {{0, 15, 156, 17}, {462, 524, 464}, {0, 0}},
            {{0, 138, 142, 141}, {512, 516, 515}, {0, 0}},
            {{0, 166, 172, 167}, {532, 536, 533}, {0, 0}},
            {{0, 147, 138, 32}, {353, 351, 324}, {0, 0}},
            {{0, 126, 192, 146}, {505, 301, 518}, {0, 0}},
            {{0, 12, 11, 125}, {460, 459, 504}, {0, 0}},
            {{0, 148, 150, 130}, {354, 355, 349}, {0, 0}},
            {{0, 172, 173, 169}, {536, 537, 534}, {0, 0}},
            {{0, 26, 27, 157}, {321, 322, 356}, {0, 0}},
            {{0, 23, 7, 21}, {320, 317, 318}, {0, 0}},
            {{0, 172, 166, 162}, {536, 532, 528}, {0, 0}},
            {{0, 27, 143, 193}, {322, 352, 312}, {0, 0}},
            {{0, 47, 21, 7}, {327, 318, 317}, {0, 0}},
            {{0, 144, 18, 36}, {414, 363, 372}, {0, 0}},
            {{0, 0, 128, 148}, {314, 348, 354}, {0, 0}},
            {{0, 135, 127, 147}, {509, 506, 519}, {0, 0}},
            {{0, 140, 156, 137}, {514, 524, 511}, {0, 0}},
            {{0, 150, 148, 128}, {355, 354, 348}, {0, 0}},
            {{0, 145, 127, 146}, {655, 654, 656}, {0, 0}},
            {{0, 146, 127, 126}, {518, 506, 505}, {0, 0}},
            {{0, 123, 158, 117}, {406, 420, 401}, {0, 0}},
            {{0, 136, 21, 47}, {350, 318, 327}, {0, 0}},
            {{0, 144, 131, 152}, {414, 410, 418}, {0, 0}},
            {{0, 193, 157, 27}, {312, 356, 322}, {0, 0}},
            {{0, 27, 22, 143}, {322, 319, 352}, {0, 0}},
            {{0, 105, 55, 103}, {396, 380, 394}, {0, 0}},
            {{0, 160, 9, 15}, {526, 458, 462}, {0, 0}},
            {{0, 68, 163, 164}, {483, 529, 530}, {0, 0}},
            {{0, 159, 172, 162}, {525, 536, 528}, {0, 0}},
            {{0, 21, 136, 5}, {318, 350, 315}, {0, 0}},
            {{0, 87, 55, 105}, {386, 380, 396}, {0, 0}},
            {{0, 149, 4, 132}, {416, 361, 411}, {0, 0}},
            {{0, 36, 131, 144}, {372, 410, 414}, {0, 0}},
            {{0, 102, 40, 108}, {393, 375, 398}, {0, 0}},
            {{0, 18, 144, 34}, {363, 414, 370}, {0, 0}},
            {{0, 192, 5, 146}, {301, 456, 518}, {0, 0}},
            {{0, 89, 53, 188}, {493, 474, 306}, {0, 0}},
            {{0, 15, 137, 156}, {462, 511, 524}, {0, 0}},
            {{0, 113, 50, 187}, {502, 471, 302}, {0, 0}},
            {{0, 34, 25, 18}, {370, 365, 363}, {0, 0}},
            {{0, 9, 8, 116}, {452, 451, 454}, {0, 0}},
            {{0, 74, 84, 2}, {383, 384, 359}, {0, 0}},
            {{0, 132, 4, 120}, {411, 361, 403}, {0, 0}},
            {{0, 31, 129, 133}, {369, 408, 412}, {0, 0}},
            {{0, 16, 9, 43}, {463, 458, 467}, {0, 0}},
            {{0, 16, 8, 9}, {463, 457, 458}, {0, 0}},
            {{0, 136, 47, 110}, {413, 377, 399}, {0, 0}},
            {{0, 186, 126, 46}, {296, 505, 469}, {0, 0}},
            {{0, 126, 186, 192}, {505, 296, 301}, {0, 0}},
            {{0, 130, 138, 20}, {508, 512, 465}, {0, 0}},
            {{0, 26, 22, 27}, {321, 319, 322}, {0, 0}},
            {{0, 11, 45, 125}, {459, 468, 504}, {0, 0}},
            {{0, 33, 32, 138}, {325, 324, 351}, {0, 0}},
            {{0, 157, 193, 191}, {298, 304, 298}, {0, 0}},
            {{0, 79, 57, 82}, {335, 332, 338}, {0, 0}},
            {{0, 93, 52, 124}, {343, 328, 347}, {0, 0}},
            {{0, 50, 113, 106}, {471, 502, 499}, {0, 0}},
            {{0, 99, 55, 87}, {391, 380, 386}, {0, 0}},
            {{0, 67, 112, 73}, {482, 501, 488}, {0, 0}},
            {{0, 90, 51, 65}, {494, 472, 480}, {0, 0}},
            {{0, 26, 85, 59}, {366, 385, 381}, {0, 0}},
            {{0, 5, 192, 6}, {315, 310, 316}, {0, 0}},
            {{0, 81, 80, 86}, {337, 336, 340}, {0, 0}},
            {{0, 104, 105, 158}, {395, 396, 420}, {0, 0}},
            {{0, 130, 151, 148}, {409, 417, 415}, {0, 0}},
            {{0, 93, 98, 54}, {388, 390, 379}, {0, 0}},
            {{0, 148, 129, 0}, {415, 408, 357}, {0, 0}},
            {{0, 86, 157, 189}, {340, 356, 311}, {0, 0}},
            {{0, 124, 39, 93}, {407, 374, 388}, {0, 0}},
            {{0, 72, 52, 97}, {487, 473, 496}, {0, 0}},
            {{0, 67, 65, 106}, {482, 480, 499}, {0, 0}},
            {{0, 51, 90, 69}, {472, 494, 484}, {0, 0}},
            {{0, 97, 96, 91}, {346, 345, 342}, {0, 0}},
            {{0, 52, 93, 97}, {328, 343, 346}, {0, 0}},
            {{0, 189, 81, 86}, {311, 337, 340}, {0, 0}},
            {{0, 157, 191, 189}, {298, 298, 303}, {0, 0}},
            {{0, 89, 51, 88}, {652, 650, 651}, {0, 0}},
            {{0, 30, 110, 47}, {368, 399, 377}, {0, 0}},
            {{0, 69, 95, 96}, {334, 344, 345}, {0, 0}},
            {{0, 48, 111, 60}, {470, 500, 477}, {0, 0}},
            {{0, 86, 80, 85}, {340, 336, 339}, {0, 0}},
            {{0, 78, 69, 54}, {491, 484, 475}, {0, 0}},
            {{0, 119, 59, 85}, {402, 381, 385}, {0, 0}},
            {{0, 188, 187, 50}, {306, 302, 471}, {0, 0}},
            {{0, 163, 58, 70}, {529, 476, 485}, {0, 0}},
            {{0, 165, 163, 70}, {531, 529, 485}, {0, 0}},
            {{0, 120, 114, 40}, {403, 400, 375}, {0, 0}},
            {{0, 30, 47, 26}, {368, 377, 366}, {0, 0}},
            {{0, 116, 58, 163}, {454, 453, 455}, {0, 0}},
            {{0, 92, 37, 66}, {387, 373, 382}, {0, 0}},
            {{0, 92, 119, 37}, {387, 402, 373}, {0, 0}},
            {{0, 85, 37, 119}, {385, 373, 402}, {0, 0}},
            {{0, 112, 67, 68}, {501, 482, 483}, {0, 0}},
            {{0, 56, 188, 53}, {331, 313, 329}, {0, 0}},
            {{0, 174, 41, 109}, {657, 648, 653}, {0, 0}},
            {{0, 178, 176, 109}, {661, 659, 653}, {0, 0}},
            {{0, 41, 174, 179}, {648, 657, 662}, {0, 0}},
            {{0, 44, 175, 178}, {649, 658, 661}, {0, 0}},
            {{0, 181, 177, 182}, {679, 678, 679}, {0, 0}},
            {{0, 178, 109, 44}, {661, 653, 649}, {0, 0}},
            {{0, 109, 176, 174}, {653, 659, 657}, {0, 0}},
            {{0, 185, 183, 184}, {668, 666, 667}, {0, 0}},
            {{0, 180, 183, 185}, {663, 666, 668}, {0, 0}},
            {{0, 155, 135, 137}, {523, 509, 511}, {0, 0}},
            {{0, 137, 135, 140}, {511, 509, 514}, {0, 0}},
            {{0, 15, 17, 160}, {462, 464, 526}, {0, 0}},
            {{0, 164, 71, 68}, {530, 486, 483}, {0, 0}},
            {{0, 73, 65, 67}, {488, 480, 482}, {0, 0}},
            {{0, 106, 48, 67}, {499, 470, 482}, {0, 0}},
        },
        .prims07 = {
            {{168, 171, 39, 124}, {407, 374, 422, 421}},
            {{101, 99, 87, 2}, {359, 386, 391, 392}},
            {{69, 96, 97, 54}, {330, 346, 345, 334}},
            {{165, 70, 16, 43}, {467, 463, 485, 531}},
            {{60, 11, 12, 61}, {478, 460, 459, 477}},
            {{11, 60, 111, 45}, {468, 500, 477, 459}},
            {{169, 173, 161, 170}, {535, 527, 537, 534}},
            {{155, 126, 127, 135}, {509, 506, 505, 523}},
            {{46, 155, 125, 45}, {468, 504, 523, 469}},
            {{89, 88, 77, 53}, {474, 490, 492, 493}},
            {{88, 51, 69, 77}, {490, 484, 472, 492}},
            {{8, 16, 70, 58}, {476, 485, 463, 457}},
            {{1, 119, 92, 122}, {405, 387, 402, 358}},
            {{98, 93, 39, 94}, {389, 374, 388, 390}},
            {{160, 162, 43, 9}, {458, 467, 528, 526}},
            {{95, 90, 91, 96}, {345, 342, 341, 344}},
            {{164, 163, 165, 166}, {532, 531, 529, 530}},
            {{114, 103, 55, 94}, {389, 380, 394, 400}},
            {{100, 76, 69, 78}, {491, 484, 489, 497}},
            {{90, 65, 73, 91}, {495, 488, 480, 494}},
            {{81, 189, 188, 56}, {331, 313, 311, 337}},
            {{4, 149, 131, 123}, {406, 410, 416, 361}},
            {{153, 20, 138, 141}, {515, 512, 465, 521}},
            {{154, 34, 144, 152}, {418, 414, 370, 419}},
            {{136, 154, 153, 141}, {515, 521, 522, 510}},
            {{66, 76, 100, 101}, {498, 497, 489, 481}},
            {{57, 37, 85, 80}, {336, 339, 326, 332}},
            {{29, 0, 129, 31}, {369, 408, 357, 367}},
            {{133, 129, 149, 132}, {411, 416, 408, 412}},
            {{143, 6, 192, 193}, {312, 310, 316, 352}},
            {{32, 33, 28, 147}, {353, 323, 325, 324}},
            {{151, 149, 129, 148}, {415, 408, 416, 417}},
            {{145, 142, 138, 127}, {506, 512, 516, 517}},
            {{146, 5, 142, 145}, {517, 516, 456, 518}},
            {{59, 119, 1, 3}, {360, 358, 402, 381}},
            {{147, 28, 140, 135}, {509, 514, 466, 519}},
            {{59, 3, 24, 30}, {368, 364, 360, 381}},
            {{7, 22, 26, 47}, {327, 321, 319, 317}},
            {{43, 162, 166, 165}, {531, 532, 528, 467}},
            {{130, 154, 152, 151}, {417, 418, 419, 409}},
            {{24, 107, 110, 30}, {368, 399, 397, 364}},
            {{23, 21, 5, 6}, {316, 315, 318, 320}},
            {{138, 130, 150, 33}, {325, 355, 349, 351}},
            {{154, 136, 110, 49}, {378, 399, 413, 419}},
            {{46, 45, 190, 186}, {296, 307, 468, 469}},
            {{152, 131, 149, 151}, {417, 416, 410, 418}},
            {{130, 20, 153, 154}, {522, 521, 465, 508}},
            {{123, 117, 120, 4}, {361, 403, 401, 406}},
            {{99, 98, 94, 55}, {380, 389, 390, 391}},
            {{108, 40, 94, 39}, {374, 389, 375, 398}},
            {{34, 154, 49, 107}, {674, 675, 675, 674}},
            {{141, 142, 5, 136}, {510, 456, 516, 515}},
            {{17, 156, 140, 139}, {513, 514, 524, 464}},
            {{121, 1, 122, 2}, {670, 670, 669, 669}},
            {{113, 111, 48, 106}, {499, 470, 500, 502}},
            {{54, 98, 99, 101}, {392, 391, 390, 379}},
            {{3, 35, 42, 24}, {673, 673, 671, 671}},
            {{42, 34, 107, 24}, {673, 674, 674, 673}},
            {{3, 1, 121, 35}, {671, 669, 669, 671}},
            {{2, 122, 10, 101}, {672, 672, 670, 670}},
            {{106, 65, 51, 50}, {471, 472, 480, 499}},
            {{71, 72, 73, 112}, {501, 488, 487, 486}},
            {{82, 56, 53, 79}, {335, 329, 331, 338}},
            {{76, 66, 53, 77}, {490, 474, 481, 489}},
            {{113, 187, 190, 111}, {500, 307, 302, 502}},
            {{101, 10, 92, 66}, {382, 387, 362, 392}},
            {{103, 114, 120, 117}, {401, 403, 400, 394}},
            {{54, 101, 100, 78}, {491, 497, 498, 475}},
            {{174, 180, 181, 179}, {662, 664, 663, 657}},
            {{44, 41, 179, 175}, {677, 677, 676, 676}},
            {{182, 177, 185, 184}, {667, 668, 660, 665}},
            {{178, 175, 182, 184}, {667, 665, 658, 661}},
            {{182, 175, 179, 181}, {679, 677, 677, 679}},
            {{181, 180, 185, 177}, {660, 668, 663, 664}},
            {{184, 183, 176, 178}, {661, 659, 666, 667}},
            {{180, 174, 176, 183}, {666, 659, 657, 663}},
        },
        .prims08 = {
            {{0, 41, 38, 109}, {426, 425, 430}, {440, 439, 444}, {{173, 185}, {161, 180}, {174, 180}}, 0x00, 0},
            {{0, 109, 38, 102}, {430, 425, 428}, {444, 439, 442}, {{174, 180}, {161, 180}, {170, 168}}, 0x00, 0},
            {{0, 14, 64, 118}, {541, 547, 550}, {558, 564, 567}, {{219, 84}, {227, 84}, {223, 92}}, 0x00, 2},
            {{0, 62, 13, 118}, {545, 540, 550}, {562, 557, 567}, {{232, 98}, {214, 98}, {223, 92}}, 0x00, 2},
            {{0, 17, 159, 160}, {573, 583, 584}, {596, 606, 607}, {{234, 73}, {219, 28}, {206, 72}}, 0x00, 2},
            {{0, 35, 83, 25}, {620, 623, 619}, {634, 642, 633}, {{163, 253}, {162, 244}, {184, 244}}, 0x00, 0},
            {{0, 44, 108, 171}, {427, 429, 436}, {441, 443, 450}, {{181, 183}, {191, 178}, {188, 187}}, 0x00, 0},
            {{0, 84, 83, 35}, {624, 623, 620}, {643, 642, 634}, {{141, 244}, {162, 244}, {163, 253}}, 0x00, 0},
            {{0, 161, 31, 38}, {433, 424, 425}, {447, 438, 439}, {{164, 195}, {152, 187}, {161, 180}}, 0x00, 0},
            {{0, 162, 160, 159}, {586, 584, 583}, {609, 607, 606}, {{201, 56}, {206, 72}, {219, 28}}, 0x00, 2},
            {{0, 63, 62, 118}, {546, 545, 550}, {563, 562, 567}, {{246, 85}, {232, 98}, {223, 92}}, 0x00, 2},
            {{0, 71, 167, 75}, {577, 589, 579}, {600, 612, 602}, {{234, 73}, {219, 28}, {244, 30}}, 0x00, 2},
            {{0, 167, 164, 166}, {589, 587, 588}, {612, 610, 611}, {{219, 28}, {206, 72}, {201, 56}}, 0x00, 2},
            {{0, 170, 171, 168}, {435, 436, 434}, {449, 450, 448}, {{176, 195}, {188, 187}, {189, 193}}, 0x00, 0},
            {{0, 134, 12, 125}, {552, 539, 551}, {569, 556, 568}, {{246, 85}, {230, 106}, {253, 109}}, 0x00, 2},
            {{0, 172, 159, 173}, {593, 583, 594}, {616, 606, 617}, {{189, 44}, {219, 28}, {201, 20}}, 0x00, 2},
            {{0, 118, 64, 63}, {550, 547, 546}, {567, 564, 563}, {{223, 92}, {227, 84}, {246, 85}}, 0x00, 2},
            {{0, 170, 167, 169}, {592, 589, 591}, {615, 612, 614}, {{205, 1}, {219, 28}, {201, 20}}, 0x00, 2},
            {{0, 173, 159, 161}, {594, 583, 585}, {617, 606, 608}, {{201, 20}, {219, 28}, {205, 1}}, 0x00, 2},
            {{0, 29, 31, 161}, {423, 424, 433}, {437, 438, 447}, {{151, 193}, {152, 187}, {164, 195}}, 0x00, 0},
            {{0, 15, 134, 137}, {542, 552, 553}, {559, 569, 570}, {{254, 65}, {246, 85}, {255, 85}}, 0x00, 2},
            {{0, 169, 167, 172}, {591, 589, 593}, {614, 612, 616}, {{201, 20}, {219, 28}, {189, 44}}, 0x00, 2},
            {{0, 134, 14, 118}, {552, 541, 550}, {569, 558, 567}, {{246, 85}, {227, 84}, {223, 92}}, 0x00, 2},
            {{0, 67, 63, 68}, {548, 546, 549}, {565, 563, 566}, {{255, 85}, {246, 85}, {254, 65}}, 0x00, 2},
            {{0, 19, 159, 17}, {574, 583, 573}, {597, 606, 596}, {{244, 30}, {219, 28}, {234, 73}}, 0x00, 2},
            {{0, 15, 9, 134}, {542, 538, 552}, {559, 555, 569}, {{254, 65}, {242, 67}, {246, 85}}, 0x00, 2},
            {{0, 118, 13, 134}, {550, 540, 552}, {567, 557, 569}, {{223, 92}, {232, 98}, {246, 85}}, 0x00, 2},
            {{0, 159, 19, 29}, {583, 574, 575}, {606, 597, 598}, {{219, 28}, {244, 30}, {234, 4}}, 0x00, 2},
            {{0, 125, 137, 134}, {551, 553, 552}, {568, 570, 569}, {{253, 109}, {255, 85}, {246, 85}}, 0x00, 2},
            {{0, 63, 67, 48}, {546, 548, 543}, {563, 565, 560}, {{246, 85}, {255, 85}, {253, 109}}, 0x00, 2},
            {{0, 71, 164, 167}, {577, 587, 589}, {600, 610, 612}, {{234, 73}, {206, 72}, {219, 28}}, 0x00, 2},
            {{0, 132, 38, 133}, {431, 425, 432}, {445, 439, 446}, {{154, 168}, {161, 180}, {149, 178}}, 0x00, 0},
            {{0, 38, 132, 102}, {425, 431, 428}, {439, 445, 442}, {{161, 180}, {154, 168}, {170, 168}}, 0x00, 0},
            {{0, 134, 13, 12}, {552, 540, 539}, {569, 557, 556}, {{246, 85}, {232, 98}, {230, 106}}, 0x00, 2},
            {{0, 9, 14, 134}, {538, 541, 552}, {555, 558, 569}, {{242, 67}, {227, 84}, {246, 85}}, 0x00, 2},
            {{0, 139, 128, 19}, {582, 581, 574}, {605, 604, 597}, {{246, 56}, {254, 25}, {244, 30}}, 0x00, 2},
            {{0, 161, 159, 29}, {585, 583, 575}, {608, 606, 598}, {{205, 1}, {219, 28}, {234, 4}}, 0x00, 2},
            {{0, 38, 31, 133}, {425, 424, 432}, {439, 438, 446}, {{161, 180}, {152, 187}, {149, 178}}, 0x00, 0},
            {{0, 63, 163, 68}, {546, 554, 549}, {563, 571, 566}, {{246, 85}, {242, 67}, {254, 65}}, 0x00, 2},
            {{0, 48, 61, 63}, {543, 544, 546}, {560, 561, 563}, {{253, 109}, {230, 106}, {246, 85}}, 0x00, 2},
            {{0, 168, 75, 167}, {590, 579, 589}, {613, 602, 612}, {{234, 4}, {244, 30}, {219, 28}}, 0x00, 2},
            {{0, 168, 167, 170}, {590, 589, 592}, {613, 612, 615}, {{234, 4}, {219, 28}, {205, 1}}, 0x00, 2},
            {{0, 75, 52, 72}, {579, 576, 578}, {602, 599, 601}, {{244, 30}, {254, 25}, {246, 56}}, 0x00, 2},
            {{0, 63, 64, 163}, {546, 547, 554}, {563, 564, 571}, {{246, 85}, {227, 84}, {242, 67}}, 0x00, 2},
            {{0, 61, 62, 63}, {544, 545, 546}, {561, 562, 563}, {{230, 106}, {232, 98}, {246, 85}}, 0x00, 2},
            {{0, 75, 72, 71}, {579, 578, 577}, {602, 601, 600}, {{244, 30}, {246, 56}, {234, 73}}, 0x00, 2},
            {{0, 17, 139, 19}, {573, 582, 574}, {596, 605, 597}, {{234, 73}, {246, 56}, {244, 30}}, 0x00, 2},
        },
        .prims09 = {
            {{61, 12, 13, 62}, {545, 540, 539, 544}, {562, 557, 556, 561}, {{232, 98}, {214, 98}, {215, 106}, {230, 106}}, 0x00, 2, {0, 0}},
            {{83, 84, 74, 115}, {627, 622, 624, 623}, {646, 638, 643, 642}, {{163, 219}, {136, 223}, {141, 244}, {162, 244}}, 0x00, 0, {0, 0}},
            {{41, 170, 161, 38}, {425, 433, 435, 426}, {439, 447, 449, 440}, {{161, 180}, {164, 195}, {176, 195}, {173, 185}}, 0x00, 0, {0, 0}},
            {{104, 36, 18, 115}, {627, 618, 621, 625}, {646, 630, 635, 644}, {{163, 219}, {189, 223}, {184, 195}, {162, 193}}, 0x00, 0, {0, 0}},
            {{128, 0, 29, 19}, {574, 575, 572, 581}, {597, 598, 595, 604}, {{244, 30}, {234, 4}, {253, 0}, {254, 21}}, 0x00, 2, {0, 0}},
            {{44, 109, 102, 108}, {429, 428, 430, 427}, {443, 442, 444, 441}, {{191, 178}, {170, 168}, {174, 180}, {181, 183}}, 0x00, 0, {0, 0}},
            {{52, 75, 168, 124}, {580, 590, 579, 576}, {603, 613, 602, 599}, {{253, 0}, {234, 4}, {244, 30}, {254, 21}}, 0x00, 2, {0, 0}},
            {{83, 115, 18, 25}, {619, 618, 627, 623}, {633, 630, 646, 642}, {{184, 244}, {189, 223}, {163, 219}, {162, 244}}, 0x00, 0, {0, 0}},
            {{44, 171, 170, 41}, {426, 435, 436, 427}, {440, 449, 450, 441}, {{173, 185}, {176, 195}, {188, 187}, {181, 183}}, 0x00, 0, {0, 0}},
            {{104, 115, 74, 105}, {626, 622, 627, 625}, {645, 638, 646, 644}, {{141, 195}, {136, 223}, {163, 219}, {162, 193}}, 0x00, 0, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1940, 222}, 0},
    },
    /* node 13: type 1, parent 12, next sibling 14, first child -1, next root -1 */
    .node13 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 680, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[4] = 10, [6] = 19, [7] = 15},
            .bbox = {
                {-552, -12563, -4592, 0}, {6163, 537, 522, 0}, {-1481, -12563, -2159, 0},
                {5548, -12563, -5070, 0}, {-150, -12563, 1054, 0}, {-1481, 537, -2159, 0},
            },
        },
        .vertices = {
            {5762, -12563, -3492, 0}, {6155, -8768, -2551, 0}, {4724, -10195, -3222, 0},
            {685, -562, 63, 0}, {547, -2, -539, 0}, {165, -328, -534, 0}, {271, -646, -258, 0},
            {843, -152, -105, 0}, {1200, -1192, -87, 0}, {1417, -267, -1569, 0},
            {768, -1178, -1639, 0}, {762, -1603, -648, 0}, {1650, -393, -518, 0},
            {2472, -2443, -79, 0}, {2563, -1006, -2429, 0}, {1346, -2188, -2582, 0},
            {1290, -3076, -1129, 0}, {3259, -1164, -882, 0}, {4934, -7297, -1101, 0},
            {5484, -5746, -4259, 0}, {3709, -7888, -3613, 0}, {3950, -8089, -2059, 0},
            {6164, -5418, -2865, 0}, {5335, -9719, -2158, 0}, {6051, -8655, -3858, 0},
            {5166, -9537, -4273, 0}, {5919, -6108, -1459, 0}, {4392, -6845, -4592, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {502, -1415, 3811, 0}, {-31, 3407, -2274, 0}, {-3233, -44, -2515, 0},
            {-2545, -3074, 924, 0}, {2414, 2449, 2225, 0},
        } },
        .group1 = { {{96, 43, 25, 0}, 28}, {
            {3006, -2743, -465, 0}, {3828, -517, 1362, 0}, {-3607, -1919, 297, 0},
            {502, -1415, 3811, 0}, {-31, 3407, -2274, 0}, {-3233, -44, -2515, 0},
            {-2545, -3074, 924, 0}, {2414, 2449, 2225, 0}, {-115, -583, 4053, 0},
            {-228, 3612, -1917, 0}, {-3423, 290, -2230, 0}, {-3295, -2020, 1355, 0},
            {1985, 2877, 2135, 0}, {279, -334, 4073, 0}, {1360, 2884, -2571, 0},
            {-2996, -59, -2792, 0}, {-3469, -1861, 1133, 0}, {2854, 2399, 1696, 0},
            {-25, -1379, 3857, 0}, {2143, 1161, -3292, 0}, {-3501, -1507, -1499, 0},
            {-3093, -1945, 1852, 0}, {3842, 1308, -555, 0}, {-3, -1796, 3681, 0},
            {3454, -118, -2198, 0}, {-1310, -1158, -3704, 0}, {3011, 324, 2758, 0},
            {-1280, -184, -3886, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3128, 28), BAG2_COPY_IN(3129, 29), BAG2_COPY_IN(3152, 30),
            BAG2_COPY_IN(3154, 31), BAG2_COPY_IN(3153, 32),
        },
        .prims04 = {
            {{0, 6, 5, 30}, {683, 682, 639}, {0, 0}, {{74, 195}, {78, 193}, {75, 180}}, 0x00, 5},
            {{0, 28, 31, 7}, {636, 641, 684}, {0, 0}, {{74, 184}, {81, 184}, {83, 195}}, 0x00, 5},
            {{0, 6, 32, 28}, {683, 640, 636}, {0, 0}, {{74, 195}, {71, 181}, {74, 184}}, 0x00, 5},
            {{0, 4, 29, 30}, {681, 637, 639}, {0, 0}, {{84, 193}, {83, 181}, {75, 180}}, 0x00, 5},
            {{0, 4, 7, 31}, {681, 684, 641}, {0, 0}, {{84, 193}, {83, 195}, {81, 184}}, 0x00, 5},
            {{0, 7, 3, 28}, {684, 680, 636}, {0, 0}, {{83, 195}, {76, 196}, {74, 184}}, 0x00, 5},
            {{0, 28, 3, 6}, {636, 680, 683}, {0, 0}, {{74, 184}, {76, 196}, {74, 195}}, 0x00, 5},
            {{0, 30, 32, 6}, {639, 640, 683}, {0, 0}, {{75, 180}, {71, 181}, {74, 195}}, 0x00, 5},
            {{0, 30, 5, 4}, {639, 682, 681}, {0, 0}, {{75, 180}, {78, 193}, {84, 193}}, 0x00, 5},
            {{0, 31, 29, 4}, {641, 637, 681}, {0, 0}, {{81, 184}, {83, 181}, {84, 193}}, 0x00, 5},
        },
        .prims06 = {
            {{0, 0, 1, 24}, {685, 686, 709}, {0, 0}},
            {{0, 20, 15, 16}, {705, 700, 701}, {0, 0}},
            {{0, 22, 17, 14}, {707, 702, 699}, {0, 0}},
            {{0, 16, 21, 20}, {701, 706, 705}, {0, 0}},
            {{0, 0, 2, 23}, {685, 687, 708}, {0, 0}},
            {{0, 27, 20, 25}, {712, 705, 710}, {0, 0}},
            {{0, 23, 1, 0}, {708, 686, 685}, {0, 0}},
            {{0, 20, 21, 2}, {705, 706, 687}, {0, 0}},
            {{0, 24, 25, 0}, {709, 710, 685}, {0, 0}},
            {{0, 17, 22, 26}, {702, 707, 711}, {0, 0}},
            {{0, 0, 25, 2}, {685, 710, 687}, {0, 0}},
            {{0, 22, 19, 24}, {707, 704, 709}, {0, 0}},
            {{0, 24, 1, 22}, {709, 686, 707}, {0, 0}},
            {{0, 2, 25, 20}, {687, 710, 705}, {0, 0}},
            {{0, 26, 22, 1}, {711, 707, 686}, {0, 0}},
            {{0, 14, 19, 22}, {699, 704, 707}, {0, 0}},
            {{0, 26, 18, 13}, {711, 703, 698}, {0, 0}},
            {{0, 13, 17, 26}, {698, 702, 711}, {0, 0}},
            {{0, 15, 20, 27}, {700, 705, 712}, {0, 0}},
        },
        .prims07 = {
            {{18, 21, 16, 13}, {698, 701, 706, 703}},
            {{19, 14, 15, 27}, {712, 700, 699, 704}},
            {{10, 11, 16, 15}, {700, 701, 696, 695}},
            {{11, 8, 13, 16}, {701, 698, 693, 696}},
            {{3, 7, 12, 8}, {693, 697, 692, 688}},
            {{7, 4, 9, 12}, {697, 694, 689, 692}},
            {{4, 5, 10, 9}, {694, 695, 690, 689}},
            {{6, 11, 10, 5}, {690, 695, 696, 691}},
            {{9, 14, 17, 12}, {697, 702, 699, 694}},
            {{3, 8, 11, 6}, {691, 696, 693, 688}},
            {{8, 12, 17, 13}, {698, 702, 697, 693}},
            {{23, 18, 26, 1}, {686, 711, 703, 708}},
            {{10, 15, 14, 9}, {694, 699, 700, 695}},
            {{25, 24, 19, 27}, {712, 704, 709, 710}},
            {{23, 2, 21, 18}, {703, 706, 687, 708}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1336, -376, -1283}, 0},
    },
    /* node 14: type 1, parent 12, next sibling -1, first child -1, next root -1 */
    .node14 = {
        .header = {
            .type = 1,
            .vertex_count = 28, .normal_base = 713, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 5,
            .prim_count = {[4] = 10, [6] = 19, [7] = 15},
            .bbox = {
                {-552, -12563, -522, 0}, {6163, 537, 4592, 0}, {-1481, -12563, 2159, 0},
                {-150, -12563, -1054, 0}, {5548, -12563, 5070, 0}, {-1481, 537, 2159, 0},
            },
        },
        .vertices = {
            {5762, -12563, 3492, 0}, {6155, -8768, 2551, 0}, {4724, -10195, 3222, 0},
            {685, -562, -63, 0}, {547, -2, 539, 0}, {165, -328, 534, 0}, {271, -646, 258, 0},
            {843, -152, 105, 0}, {1200, -1192, 87, 0}, {1417, -267, 1569, 0}, {768, -1178, 1639, 0},
            {762, -1603, 648, 0}, {1650, -393, 518, 0}, {2472, -2443, 79, 0},
            {2563, -1006, 2429, 0}, {1346, -2188, 2582, 0}, {1290, -3076, 1129, 0},
            {3259, -1164, 882, 0}, {4934, -7297, 1101, 0}, {5484, -5746, 4259, 0},
            {3709, -7888, 3613, 0}, {3950, -8089, 2059, 0}, {6164, -5418, 2865, 0},
            {5335, -9719, 2158, 0}, {6051, -8655, 3858, 0}, {5166, -9537, 4273, 0},
            {5919, -6108, 1459, 0}, {4392, -6845, 4592, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {502, -1415, -3811, 0}, {-31, 3407, 2274, 0}, {-3233, -44, 2515, 0},
            {-2545, -3074, -924, 0}, {2414, 2449, -2225, 0},
        } },
        .group1 = { {{96, 43, 25, 0}, 28}, {
            {3006, -2743, 465, 0}, {3828, -517, -1362, 0}, {-3607, -1919, -297, 0},
            {502, -1415, -3811, 0}, {-31, 3407, 2274, 0}, {-3233, -44, 2515, 0},
            {-2545, -3074, -924, 0}, {2414, 2449, -2225, 0}, {-115, -583, -4053, 0},
            {-228, 3612, 1917, 0}, {-3423, 290, 2230, 0}, {-3295, -2020, -1355, 0},
            {1985, 2877, -2135, 0}, {279, -334, -4073, 0}, {1360, 2884, 2571, 0},
            {-2996, -59, 2792, 0}, {-3469, -1861, -1133, 0}, {2854, 2399, -1696, 0},
            {-25, -1379, -3857, 0}, {2143, 1161, 3292, 0}, {-3501, -1507, 1499, 0},
            {-3093, -1945, -1852, 0}, {3842, 1308, 555, 0}, {-3, -1796, -3681, 0},
            {3454, -118, 2198, 0}, {-1310, -1158, 3704, 0}, {3011, 324, -2758, 0},
            {-1280, -184, 3886, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(3078, 28), BAG2_COPY_IN(3079, 29), BAG2_COPY_IN(3094, 30),
            BAG2_COPY_IN(3095, 31), BAG2_COPY_IN(3215, 32),
        },
        .prims04 = {
            {{0, 30, 5, 6}, {631, 715, 716}, {0, 0}, {{75, 180}, {78, 193}, {74, 195}}, 0x00, 5},
            {{0, 7, 31, 28}, {717, 632, 628}, {0, 0}, {{83, 195}, {81, 184}, {74, 184}}, 0x00, 5},
            {{0, 28, 32, 6}, {628, 647, 716}, {0, 0}, {{74, 184}, {71, 181}, {74, 195}}, 0x00, 5},
            {{0, 30, 29, 4}, {631, 629, 714}, {0, 0}, {{75, 180}, {83, 181}, {84, 193}}, 0x00, 5},
            {{0, 31, 7, 4}, {632, 717, 714}, {0, 0}, {{81, 184}, {83, 195}, {84, 193}}, 0x00, 5},
            {{0, 28, 3, 7}, {628, 713, 717}, {0, 0}, {{74, 184}, {76, 196}, {83, 195}}, 0x00, 5},
            {{0, 6, 3, 28}, {716, 713, 628}, {0, 0}, {{74, 195}, {76, 196}, {74, 184}}, 0x00, 5},
            {{0, 6, 32, 30}, {716, 647, 631}, {0, 0}, {{74, 195}, {71, 181}, {75, 180}}, 0x00, 5},
            {{0, 4, 5, 30}, {714, 715, 631}, {0, 0}, {{84, 193}, {78, 193}, {75, 180}}, 0x00, 5},
            {{0, 4, 29, 31}, {714, 629, 632}, {0, 0}, {{84, 193}, {83, 181}, {81, 184}}, 0x00, 5},
        },
        .prims06 = {
            {{0, 24, 1, 0}, {742, 719, 718}, {0, 0}},
            {{0, 16, 15, 20}, {734, 733, 738}, {0, 0}},
            {{0, 14, 17, 22}, {732, 735, 740}, {0, 0}},
            {{0, 20, 21, 16}, {738, 739, 734}, {0, 0}},
            {{0, 23, 2, 0}, {741, 720, 718}, {0, 0}},
            {{0, 25, 20, 27}, {743, 738, 745}, {0, 0}},
            {{0, 0, 1, 23}, {718, 719, 741}, {0, 0}},
            {{0, 2, 21, 20}, {720, 739, 738}, {0, 0}},
            {{0, 0, 25, 24}, {718, 743, 742}, {0, 0}},
            {{0, 26, 22, 17}, {744, 740, 735}, {0, 0}},
            {{0, 2, 25, 0}, {720, 743, 718}, {0, 0}},
            {{0, 24, 19, 22}, {742, 737, 740}, {0, 0}},
            {{0, 22, 1, 24}, {740, 719, 742}, {0, 0}},
            {{0, 20, 25, 2}, {738, 743, 720}, {0, 0}},
            {{0, 1, 22, 26}, {719, 740, 744}, {0, 0}},
            {{0, 22, 19, 14}, {740, 737, 732}, {0, 0}},
            {{0, 13, 18, 26}, {731, 736, 744}, {0, 0}},
            {{0, 26, 17, 13}, {744, 735, 731}, {0, 0}},
            {{0, 27, 20, 15}, {745, 738, 733}, {0, 0}},
        },
        .prims07 = {
            {{18, 13, 16, 21}, {739, 734, 731, 736}},
            {{19, 27, 15, 14}, {732, 733, 745, 737}},
            {{10, 15, 16, 11}, {729, 734, 733, 728}},
            {{11, 16, 13, 8}, {726, 731, 734, 729}},
            {{3, 8, 12, 7}, {725, 730, 726, 721}},
            {{7, 12, 9, 4}, {722, 727, 730, 725}},
            {{4, 9, 10, 5}, {723, 728, 727, 722}},
            {{6, 5, 10, 11}, {729, 728, 723, 724}},
            {{9, 12, 17, 14}, {732, 735, 730, 727}},
            {{3, 6, 11, 8}, {726, 729, 724, 721}},
            {{8, 13, 17, 12}, {730, 735, 731, 726}},
            {{23, 1, 26, 18}, {736, 744, 719, 741}},
            {{10, 9, 14, 15}, {733, 732, 727, 728}},
            {{25, 27, 19, 24}, {742, 737, 745, 743}},
            {{23, 18, 21, 2}, {720, 739, 736, 741}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1336, -376, -1283}, 0},
    },
    /* node 15: type 1, parent 10, next sibling -1, first child 16, next root -1 */
    .node15 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 746, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 8,
            .prim_count = {[4] = 34, [5] = 8},
            .bbox = {
                {-1552, -5554, -2041, 0}, {1528, 1488, 1518, 0}, {-1626, -5554, -2007, 0},
                {1256, -5554, -2362, 0}, {-1180, -5554, 1606, 0}, {-1626, 1488, -2007, 0},
            },
        },
        .vertices = {
            {-204, -3588, -1464, 0}, {1529, -223, -132, 0}, {713, -199, 1018, 0},
            {-126, -998, -1494, 0}, {1457, -3399, -80, 0}, {-158, -3660, 1236, 0},
            {-814, -5555, -188, 0}, {-874, -1051, -854, 0}, {1429, -2473, -2, 0},
            {841, -3638, -1250, 0}, {-393, -548, -1681, 0}, {-922, -3064, 152, 0},
            {829, -1828, -1092, 0}, {879, -3714, 1209, 0}, {810, -1876, 825, 0},
            {1523, -5452, -203, 0}, {606, -4931, -1300, 0}, {-107, -4916, -1160, 0},
            {-352, -1209, 1005, 0}, {1037, -352, -1147, 0}, {78, 581, 1059, 0}, {803, 765, 496, 0},
            {523, 786, -1070, 0}, {937, 914, -444, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 24}, {
            {-2086, -261, -3516, 0}, {3968, 917, 438, 0}, {2272, 324, 3392, 0},
            {-628, -775, -3973, 0}, {4090, 151, -158, 0}, {-2414, 46, 3308, 0},
            {-4079, -360, 116, 0}, {-1689, 1442, -3442, 0}, {4091, -74, 191, 0},
            {2326, -39, -3371, 0}, {2029, -393, -3536, 0}, {-4063, -145, 500, 0},
            {2585, -184, -3172, 0}, {2925, 361, 2844, 0}, {2156, 114, 3481, 0},
            {4081, -19, -354, 0}, {1987, -255, -3572, 0}, {-2011, -338, -3552, 0},
            {-894, 624, 3948, 0}, {2927, 430, -2833, 0}, {1626, 1655, 3375, 0},
            {2392, 2623, 2045, 0}, {1488, 2353, -3004, 0}, {2734, 2921, -879, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 3853), BAG2_COPY_OUT(5, 3845), BAG2_COPY_OUT(6, 3846),
            BAG2_COPY_OUT(17, 3857), BAG2_COPY_OUT(16, 3856), BAG2_COPY_OUT(15, 3855),
        },
        .copy_in = {
            BAG2_COPY_IN(2560, 24), BAG2_COPY_IN(2561, 25), BAG2_COPY_IN(2567, 26),
            BAG2_COPY_IN(2565, 27), BAG2_COPY_IN(2563, 28), BAG2_COPY_IN(2569, 29),
            BAG2_COPY_IN(2568, 30), BAG2_COPY_IN(2570, 31),
        },
        .prims04 = {
            {{0, 31, 10, 24}, {275, 756, 267}, {0, 0}, {{8, 215}, {9, 200}, {5, 210}}, 0x00, 4},
            {{0, 27, 30, 20}, {279, 281, 766}, {0, 0}, {{9, 201}, {4, 189}, {18, 187}}, 0x00, 4},
            {{0, 8, 14, 2}, {754, 760, 748}, {0, 0}, {{25, 218}, {20, 213}, {23, 197}}, 0x00, 4},
            {{0, 25, 24, 10}, {268, 267, 756}, {0, 0}, {{2, 198}, {5, 210}, {9, 200}}, 0x00, 4},
            {{0, 22, 29, 25}, {768, 271, 268}, {0, 0}, {{19, 185}, {0, 186}, {2, 198}}, 0x00, 4},
            {{0, 2, 1, 8}, {748, 747, 754}, {0, 0}, {{23, 197}, {28, 197}, {25, 218}}, 0x00, 4},
            {{0, 8, 1, 19}, {754, 747, 765}, {0, 0}, {{25, 218}, {28, 197}, {23, 198}}, 0x00, 4},
            {{0, 23, 21, 28}, {769, 767, 277}, {0, 0}, {{23, 184}, {23, 185}, {2, 181}}, 0x00, 4},
            {{0, 2, 14, 18}, {748, 760, 764}, {0, 0}, {{23, 197}, {20, 213}, {10, 206}}, 0x00, 4},
            {{0, 4, 15, 13}, {750, 761, 759}, {0, 0}, {{26, 227}, {25, 246}, {19, 230}}, 0x00, 4},
            {{0, 7, 3, 10}, {753, 749, 756}, {0, 0}, {{6, 205}, {12, 205}, {9, 200}}, 0x00, 4},
            {{0, 26, 27, 18}, {274, 279, 764}, {0, 0}, {{12, 210}, {9, 201}, {10, 206}}, 0x00, 4},
            {{0, 20, 30, 28}, {766, 281, 277}, {0, 0}, {{18, 187}, {4, 189}, {2, 181}}, 0x00, 4},
            {{0, 18, 5, 11}, {764, 751, 757}, {0, 0}, {{10, 206}, {11, 229}, {5, 224}}, 0x00, 4},
            {{0, 5, 6, 11}, {751, 752, 757}, {0, 0}, {{11, 229}, {6, 247}, {5, 224}}, 0x00, 4},
            {{0, 0, 3, 7}, {746, 749, 753}, {0, 0}, {{11, 229}, {12, 205}, {6, 205}}, 0x00, 4},
            {{0, 18, 7, 26}, {764, 753, 274}, {0, 0}, {{10, 206}, {6, 205}, {12, 210}}, 0x00, 4},
            {{0, 18, 11, 7}, {764, 757, 753}, {0, 0}, {{10, 206}, {5, 224}, {6, 205}}, 0x00, 4},
            {{0, 21, 1, 2}, {767, 747, 748}, {0, 0}, {{23, 185}, {28, 197}, {23, 197}}, 0x00, 4},
            {{0, 23, 22, 19}, {769, 768, 765}, {0, 0}, {{23, 184}, {19, 185}, {23, 198}}, 0x00, 4},
            {{0, 19, 12, 8}, {765, 758, 754}, {0, 0}, {{23, 198}, {20, 212}, {25, 218}}, 0x00, 4},
            {{0, 1, 21, 23}, {747, 767, 769}, {0, 0}, {{28, 197}, {23, 185}, {23, 184}}, 0x00, 4},
            {{0, 28, 29, 22}, {277, 271, 768}, {0, 0}, {{2, 181}, {0, 186}, {19, 185}}, 0x00, 4},
            {{0, 18, 27, 20}, {764, 279, 766}, {0, 0}, {{10, 206}, {9, 201}, {18, 187}}, 0x00, 4},
            {{0, 10, 19, 22}, {756, 765, 768}, {0, 0}, {{9, 200}, {23, 198}, {19, 185}}, 0x00, 4},
            {{0, 2, 20, 21}, {748, 766, 767}, {0, 0}, {{23, 197}, {18, 187}, {23, 185}}, 0x00, 4},
            {{0, 19, 1, 23}, {765, 747, 769}, {0, 0}, {{23, 198}, {28, 197}, {23, 184}}, 0x00, 4},
            {{0, 28, 21, 20}, {277, 767, 766}, {0, 0}, {{2, 181}, {23, 185}, {18, 187}}, 0x00, 4},
            {{0, 22, 23, 28}, {768, 769, 277}, {0, 0}, {{19, 185}, {23, 184}, {2, 181}}, 0x00, 4},
            {{0, 22, 25, 10}, {768, 268, 756}, {0, 0}, {{19, 185}, {2, 198}, {9, 200}}, 0x00, 4},
            {{0, 20, 2, 18}, {766, 748, 764}, {0, 0}, {{18, 187}, {23, 197}, {10, 206}}, 0x00, 4},
            {{0, 7, 10, 31}, {753, 756, 275}, {0, 0}, {{6, 205}, {9, 200}, {8, 215}}, 0x00, 4},
            {{0, 31, 26, 7}, {275, 274, 753}, {0, 0}, {{8, 215}, {12, 210}, {6, 205}}, 0x00, 4},
            {{0, 7, 11, 0}, {753, 757, 746}, {0, 0}, {{6, 205}, {5, 224}, {11, 229}}, 0x00, 4},
        },
        .prims05 = {
            {{12, 3, 0, 9}, {755, 746, 749, 758}, {{19, 229}, {11, 229}, {12, 205}, {20, 212}}, 0x00, 4, {0, 0}},
            {{3, 12, 19, 10}, {756, 765, 758, 749}, {{9, 200}, {23, 198}, {20, 212}, {12, 205}}, 0x00, 4, {0, 0}},
            {{8, 4, 13, 14}, {760, 759, 750, 754}, {{20, 213}, {19, 230}, {26, 227}, {25, 218}}, 0x00, 4, {0, 0}},
            {{8, 12, 9, 4}, {750, 755, 758, 754}, {{26, 227}, {19, 229}, {20, 212}, {25, 218}}, 0x00, 4, {0, 0}},
            {{9, 16, 15, 4}, {750, 761, 762, 755}, {{26, 227}, {25, 246}, {17, 241}, {19, 229}}, 0x00, 4, {0, 0}},
            {{13, 5, 18, 14}, {760, 764, 751, 759}, {{20, 213}, {10, 206}, {11, 229}, {19, 230}}, 0x00, 4, {0, 0}},
            {{17, 0, 11, 6}, {752, 757, 746, 763}, {{6, 247}, {5, 224}, {11, 229}, {12, 241}}, 0x00, 4, {0, 0}},
            {{16, 9, 0, 17}, {763, 746, 755, 762}, {{12, 241}, {11, 229}, {19, 229}, {17, 241}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3194, 150, -127}, 0},
    },
    /* node 16: type 1, parent 15, next sibling -1, first child 17, next root -1 */
    .node16 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 770, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 12, [5] = 10},
            .bbox = {
                {-1581, -7152, -1590, 0}, {2008, 1506, 1770, 0}, {-2086, -7152, -446, 0},
                {410, -7152, -2204, 0}, {-56, -7152, 2436, 0}, {-2086, 1506, -446, 0},
            },
        },
        .vertices = {
            {1793, -2274, 39, 0}, {590, -2002, -1518, 0}, {-1574, -2241, 55, 0},
            {-674, -1992, -1395, 0}, {462, -926, 1169, 0}, {-591, -2550, 1677, 0},
            {-406, -193, -948, 0}, {889, -7147, 1770, 0}, {-1581, -7141, 70, 0},
            {-148, -920, 1102, 0}, {722, -2528, 1708, 0}, {360, -200, -1082, 0},
            {-545, -7141, 1729, 0}, {843, -7152, -1590, 0}, {-644, -7148, -1462, 0},
            {2008, -7143, 71, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 12}, {
            {4044, 647, -77, 0}, {2040, 714, -3479, 0}, {-4062, 523, 62, 0}, {-2506, 667, -3171, 0},
            {-2097, 865, 3410, 0}, {1900, 119, 3627, 0}, {-4096, 2, -1, 0}, {2059, 853, 3436, 0},
            {-2045, 28, 3549, 0}, {1684, 120, -3732, 0}, {-2158, 27, -3481, 0},
            {4090, 197, -107, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 10}, {
            {4044, 647, -77, 0}, {2040, 714, -3479, 0}, {-4062, 523, 62, 0}, {-2506, 667, -3171, 0},
            {1672, 453, 3712, 0}, {-2097, 865, 3410, 0}, {-2220, 877, -3329, 0},
            {-1592, 436, 3749, 0}, {2059, 853, 3436, 0}, {1518, 941, -3686, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 4103), BAG2_COPY_OUT(12, 4108), BAG2_COPY_OUT(8, 4104),
            BAG2_COPY_OUT(14, 4110), BAG2_COPY_OUT(13, 4109), BAG2_COPY_OUT(15, 4111),
        },
        .copy_in = {
            BAG2_COPY_IN(3855, 16), BAG2_COPY_IN(3845, 17), BAG2_COPY_IN(3846, 18),
            BAG2_COPY_IN(3857, 19), BAG2_COPY_IN(3856, 20), BAG2_COPY_IN(3853, 21),
        },
        .prims04 = {
            {{0, 16, 4, 21}, {761, 786, 759}, {0, 0}, {{41, 211}, {31, 217}, {33, 195}}, 0x00, 4},
            {{0, 16, 0, 10}, {761, 782, 790}, {0, 0}, {{41, 211}, {47, 230}, {35, 232}}, 0x00, 4},
            {{0, 1, 0, 16}, {783, 782, 761}, {0, 0}, {{33, 227}, {47, 230}, {41, 211}}, 0x00, 4},
            {{0, 18, 9, 5}, {752, 789, 787}, {0, 0}, {{13, 212}, {24, 217}, {19, 233}}, 0x00, 4},
            {{0, 18, 6, 19}, {752, 788, 763}, {0, 0}, {{13, 212}, {21, 210}, {21, 206}}, 0x00, 4},
            {{0, 18, 2, 3}, {752, 784, 785}, {0, 0}, {{13, 212}, {7, 230}, {18, 227}}, 0x00, 4},
            {{0, 5, 2, 18}, {787, 784, 752}, {0, 0}, {{19, 233}, {7, 230}, {13, 212}}, 0x00, 4},
            {{0, 16, 11, 1}, {761, 791, 783}, {0, 0}, {{41, 211}, {30, 210}, {33, 227}}, 0x00, 4},
            {{0, 17, 9, 18}, {751, 789, 752}, {0, 0}, {{21, 194}, {24, 217}, {13, 212}}, 0x00, 4},
            {{0, 20, 11, 16}, {762, 791, 761}, {0, 0}, {{30, 206}, {30, 210}, {41, 211}}, 0x00, 4},
            {{0, 3, 6, 18}, {785, 788, 752}, {0, 0}, {{18, 227}, {21, 210}, {13, 212}}, 0x00, 4},
            {{0, 10, 4, 16}, {790, 786, 761}, {0, 0}, {{35, 232}, {31, 217}, {41, 211}}, 0x00, 4},
        },
        .prims05 = {
            {{1, 3, 14, 13}, {779, 780, 773, 771}, {{37, 240}, {17, 240}, {17, 192}, {34, 192}}, 0x00, 4, {0, 0}},
            {{5, 12, 8, 2}, {772, 776, 778, 774}, {{5, 194}, {4, 240}, {18, 240}, {18, 197}}, 0x00, 4, {0, 0}},
            {{10, 0, 15, 7}, {775, 781, 770, 777}, {{38, 240}, {53, 240}, {50, 195}, {35, 197}}, 0x00, 4, {0, 0}},
            {{0, 1, 13, 15}, {781, 779, 771, 770}, {{53, 240}, {37, 240}, {34, 192}, {50, 195}}, 0x00, 4, {0, 0}},
            {{11, 6, 3, 1}, {783, 785, 788, 791}, {{33, 227}, {18, 227}, {21, 210}, {30, 210}}, 0x00, 4, {0, 0}},
            {{5, 10, 7, 12}, {778, 775, 777, 774}, {{18, 240}, {38, 240}, {35, 197}, {18, 197}}, 0x00, 4, {0, 0}},
            {{4, 10, 5, 9}, {789, 787, 790, 786}, {{24, 217}, {19, 233}, {35, 232}, {31, 217}}, 0x00, 4, {0, 0}},
            {{4, 9, 17, 21}, {759, 751, 789, 786}, {{33, 195}, {21, 194}, {24, 217}, {31, 217}}, 0x00, 4, {0, 0}},
            {{2, 8, 14, 3}, {773, 780, 776, 772}, {{17, 192}, {17, 240}, {4, 240}, {5, 194}}, 0x00, 4, {0, 0}},
            {{20, 19, 6, 11}, {791, 788, 763, 762}, {{30, 210}, {21, 210}, {21, 206}, {30, 206}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {277, -5166, -290}, 0},
    },
    /* node 17: type 1, parent 16, next sibling -1, first child -1, next root -1 */
    .node17 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 792, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 12, [5] = 20},
            .bbox = {
                {-2088, -4344, -2030, 0}, {2313, 14, 2001, 0}, {-2645, -4344, -774, 0},
                {444, -4344, -2839, 0}, {-248, -4344, 2812, 0}, {-2645, 14, -774, 0},
            },
        },
        .vertices = {
            {-1958, -1701, -24, 0}, {-926, -1716, -1748, 0}, {2100, -1700, -12, 0},
            {846, -1711, 1865, 0}, {830, -1718, -1892, 0}, {-793, -1711, 1814, 0},
            {-2088, -3011, -13, 0}, {-998, -3033, -1876, 0}, {2314, -3006, 9, 0},
            {966, -3024, 2001, 0}, {985, -3032, -2030, 0}, {-831, -3031, 1941, 0},
            {-1606, -3684, -18, 0}, {-806, -3686, -1456, 0}, {1772, -3697, 37, 0},
            {764, -3677, 1539, 0}, {810, -3695, -1558, 0}, {-650, -3683, 1529, 0},
            {-1605, -4314, -18, 0}, {-797, -4345, -1453, 0}, {1726, -4327, 37, 0},
            {766, -4333, 1539, 0}, {805, -4320, -1558, 0}, {-648, -4338, 1529, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-4067, 483, 47, 0}, {-2151, 479, -3453, 0}, {4046, 637, -1, 0}, {1857, 543, 3610, 0},
            {1744, 561, -3663, 0}, {-2016, 449, 3537, 0}, {-3955, -1061, 79, 0},
            {-2116, -1076, -3338, 0}, {3962, -1040, 40, 0}, {1815, -1060, 3516, 0},
            {1758, -1086, -3536, 0}, {-1966, -1076, 3429, 0}, {-3897, -1258, 87, 0},
            {-2088, -1298, -3276, 0}, {3844, -1413, 81, 0}, {1812, -1347, 3418, 0},
            {1780, -1399, -3413, 0}, {-1925, -1282, 3381, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {-3897, -1258, 87, 0}, {-2088, -1298, -3276, 0}, {3844, -1413, 81, 0},
            {1812, -1347, 3418, 0}, {1780, -1399, -3413, 0}, {-1925, -1282, 3381, 0},
            {-3657, -1843, 84, 0}, {-1539, -2905, -2443, 0}, {3612, -1930, 78, 0},
            {1356, -2920, 2532, 0}, {1710, -1889, -3207, 0}, {-1807, -1831, 3188, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4103, 24), BAG2_COPY_IN(4104, 25), BAG2_COPY_IN(4108, 26),
            BAG2_COPY_IN(4109, 27), BAG2_COPY_IN(4110, 28), BAG2_COPY_IN(4111, 29),
        },
        .prims04 = {
            {{0, 26, 24, 3}, {778, 775, 795}, {0, 0}, {{20, 204}, {37, 204}, {37, 220}}, 0x00, 4},
            {{0, 28, 25, 0}, {780, 776, 792}, {0, 0}, {{20, 204}, {37, 204}, {37, 220}}, 0x00, 4},
            {{0, 4, 27, 28}, {796, 779, 780}, {0, 0}, {{37, 220}, {37, 204}, {20, 204}}, 0x00, 4},
            {{0, 29, 27, 4}, {781, 779, 796}, {0, 0}, {{20, 204}, {37, 204}, {37, 220}}, 0x00, 4},
            {{0, 3, 24, 29}, {795, 775, 781}, {0, 0}, {{37, 220}, {37, 204}, {20, 204}}, 0x00, 4},
            {{0, 0, 25, 26}, {792, 776, 778}, {0, 0}, {{37, 220}, {37, 204}, {20, 204}}, 0x00, 4},
            {{0, 3, 5, 26}, {795, 797, 778}, {0, 0}, {{37, 220}, {20, 220}, {20, 204}}, 0x00, 4},
            {{0, 29, 2, 3}, {781, 794, 795}, {0, 0}, {{20, 204}, {20, 220}, {37, 220}}, 0x00, 4},
            {{0, 4, 2, 29}, {796, 794, 781}, {0, 0}, {{37, 220}, {20, 220}, {20, 204}}, 0x00, 4},
            {{0, 28, 1, 4}, {780, 793, 796}, {0, 0}, {{20, 204}, {20, 220}, {37, 220}}, 0x00, 4},
            {{0, 0, 1, 28}, {792, 793, 780}, {0, 0}, {{37, 220}, {20, 220}, {20, 204}}, 0x00, 4},
            {{0, 26, 5, 0}, {778, 797, 792}, {0, 0}, {{20, 204}, {20, 220}, {37, 220}}, 0x00, 4},
        },
        .prims05 = {
            {{22, 19, 21, 20}, {818, 819, 817, 820}, {{29, 237}, {28, 237}, {28, 237}, {28, 237}}, 0x00, 4, {0, 0}},
            {{3, 9, 11, 5}, {797, 803, 801, 795}, {{19, 221}, {19, 234}, {39, 234}, {38, 221}}, 0x00, 4, {0, 0}},
            {{2, 8, 9, 3}, {795, 801, 800, 794}, {{19, 221}, {19, 234}, {39, 234}, {38, 221}}, 0x00, 4, {0, 0}},
            {{2, 4, 10, 8}, {800, 802, 796, 794}, {{19, 234}, {39, 234}, {38, 221}, {19, 221}}, 0x00, 4, {0, 0}},
            {{4, 1, 7, 10}, {802, 799, 793, 796}, {{19, 234}, {39, 234}, {38, 221}, {19, 221}}, 0x00, 4, {0, 0}},
            {{0, 6, 7, 1}, {793, 799, 798, 792}, {{19, 221}, {19, 234}, {39, 234}, {38, 221}}, 0x00, 4, {0, 0}},
            {{0, 5, 11, 6}, {798, 803, 797, 792}, {{19, 234}, {39, 234}, {38, 221}, {19, 221}}, 0x00, 4, {0, 0}},
            {{15, 9, 8, 14}, {806, 800, 801, 807}, {{38, 238}, {38, 236}, {36, 236}, {36, 238}}, 0x00, 4, {0, 0}},
            {{17, 11, 9, 15}, {807, 801, 803, 809}, {{38, 238}, {38, 236}, {36, 236}, {36, 238}}, 0x00, 4, {0, 0}},
            {{17, 12, 6, 11}, {803, 798, 804, 809}, {{38, 236}, {36, 236}, {36, 238}, {38, 238}}, 0x00, 4, {0, 0}},
            {{13, 7, 6, 12}, {804, 798, 799, 805}, {{38, 238}, {38, 236}, {36, 236}, {36, 238}}, 0x00, 4, {0, 0}},
            {{13, 16, 10, 7}, {799, 802, 808, 805}, {{38, 236}, {36, 236}, {36, 238}, {38, 238}}, 0x00, 4, {0, 0}},
            {{16, 14, 8, 10}, {802, 800, 806, 808}, {{38, 236}, {36, 236}, {36, 238}, {38, 238}}, 0x00, 4, {0, 0}},
            {{20, 21, 15, 14}, {812, 813, 819, 818}, {{29, 236}, {28, 236}, {28, 237}, {29, 237}}, 0x00, 4, {0, 0}},
            {{15, 21, 23, 17}, {815, 821, 819, 813}, {{28, 236}, {28, 237}, {28, 237}, {28, 236}}, 0x00, 4, {0, 0}},
            {{12, 17, 23, 18}, {816, 821, 815, 810}, {{27, 237}, {28, 237}, {28, 236}, {27, 236}}, 0x00, 4, {0, 0}},
            {{12, 18, 19, 13}, {811, 817, 816, 810}, {{28, 236}, {28, 237}, {27, 237}, {27, 236}}, 0x00, 4, {0, 0}},
            {{22, 16, 13, 19}, {817, 811, 814, 820}, {{28, 237}, {28, 236}, {28, 236}, {28, 237}}, 0x00, 4, {0, 0}},
            {{22, 20, 14, 16}, {814, 812, 818, 820}, {{28, 236}, {29, 236}, {29, 237}, {28, 237}}, 0x00, 4, {0, 0}},
            {{23, 21, 19, 18}, {816, 817, 819, 821}, {{27, 237}, {28, 237}, {28, 237}, {28, 237}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {158, -7155, 99}, 0},
    },
    /* node 18: type 1, parent 9, next sibling -1, first child 19, next root -1 */
    .node18 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 822, .group_count_a = 1, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 8,
            .prim_count = {[4] = 34, [5] = 8},
            .bbox = {
                {-1552, -5554, -1518, 0}, {1528, 1488, 2041, 0}, {-1626, -5554, 2007, 0},
                {-1180, -5554, -1606, 0}, {1256, -5554, 2362, 0}, {-1626, 1488, 2007, 0},
            },
        },
        .vertices = {
            {-204, -3588, 1464, 0}, {1529, -223, 132, 0}, {713, -199, -1018, 0},
            {-126, -998, 1494, 0}, {1457, -3399, 80, 0}, {-158, -3660, -1236, 0},
            {-814, -5555, 188, 0}, {-874, -1051, 854, 0}, {1429, -2473, 2, 0},
            {841, -3638, 1250, 0}, {-393, -548, 1681, 0}, {-922, -3064, -152, 0},
            {829, -1828, 1092, 0}, {879, -3714, -1209, 0}, {810, -1876, -825, 0},
            {1523, -5452, 203, 0}, {606, -4931, 1300, 0}, {-107, -4916, 1160, 0},
            {-352, -1209, -1005, 0}, {1037, -352, 1147, 0}, {78, 581, -1059, 0},
            {803, 765, -496, 0}, {523, 786, 1070, 0}, {937, 914, 444, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 24}, {
            {-2086, -261, 3516, 0}, {3968, 917, -438, 0}, {2272, 324, -3392, 0},
            {-628, -775, 3973, 0}, {4090, 151, 158, 0}, {-2414, 46, -3308, 0},
            {-4079, -360, -116, 0}, {-1689, 1442, 3442, 0}, {4091, -74, -191, 0},
            {2326, -39, 3371, 0}, {2029, -393, 3536, 0}, {-4063, -145, -500, 0},
            {2585, -184, 3172, 0}, {2925, 361, -2844, 0}, {2156, 114, -3481, 0},
            {4081, -19, 354, 0}, {1987, -255, 3572, 0}, {-2011, -338, 3552, 0},
            {-894, 624, -3948, 0}, {2927, 430, 2833, 0}, {1626, 1655, -3375, 0},
            {2392, 2623, -2045, 0}, {1488, 2353, 3004, 0}, {2734, 2921, 879, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(13, 4621), BAG2_COPY_OUT(5, 4613), BAG2_COPY_OUT(6, 4614),
            BAG2_COPY_OUT(17, 4625), BAG2_COPY_OUT(16, 4624), BAG2_COPY_OUT(15, 4623),
        },
        .copy_in = {
            BAG2_COPY_IN(2304, 24), BAG2_COPY_IN(2305, 25), BAG2_COPY_IN(2311, 26),
            BAG2_COPY_IN(2309, 27), BAG2_COPY_IN(2307, 28), BAG2_COPY_IN(2313, 29),
            BAG2_COPY_IN(2312, 30), BAG2_COPY_IN(2314, 31),
        },
        .prims04 = {
            {{0, 24, 10, 31}, {252, 832, 260}, {0, 0}, {{5, 210}, {9, 200}, {8, 215}}, 0x00, 4},
            {{0, 20, 30, 27}, {842, 266, 264}, {0, 0}, {{18, 187}, {4, 189}, {9, 201}}, 0x00, 4},
            {{0, 2, 14, 8}, {824, 836, 830}, {0, 0}, {{23, 197}, {20, 213}, {25, 218}}, 0x00, 4},
            {{0, 10, 24, 25}, {832, 252, 253}, {0, 0}, {{9, 200}, {5, 210}, {2, 198}}, 0x00, 4},
            {{0, 25, 29, 22}, {253, 256, 844}, {0, 0}, {{2, 198}, {0, 186}, {19, 185}}, 0x00, 4},
            {{0, 8, 1, 2}, {830, 823, 824}, {0, 0}, {{25, 218}, {28, 197}, {23, 197}}, 0x00, 4},
            {{0, 19, 1, 8}, {841, 823, 830}, {0, 0}, {{23, 198}, {28, 197}, {25, 218}}, 0x00, 4},
            {{0, 28, 21, 23}, {262, 843, 845}, {0, 0}, {{2, 181}, {23, 185}, {23, 184}}, 0x00, 4},
            {{0, 18, 14, 2}, {840, 836, 824}, {0, 0}, {{10, 206}, {20, 213}, {23, 197}}, 0x00, 4},
            {{0, 13, 15, 4}, {835, 837, 826}, {0, 0}, {{19, 230}, {25, 246}, {26, 227}}, 0x00, 4},
            {{0, 10, 3, 7}, {832, 825, 829}, {0, 0}, {{9, 200}, {12, 205}, {6, 205}}, 0x00, 4},
            {{0, 18, 27, 26}, {840, 264, 259}, {0, 0}, {{10, 206}, {9, 201}, {12, 210}}, 0x00, 4},
            {{0, 28, 30, 20}, {262, 266, 842}, {0, 0}, {{2, 181}, {4, 189}, {18, 187}}, 0x00, 4},
            {{0, 11, 5, 18}, {833, 827, 840}, {0, 0}, {{5, 224}, {11, 229}, {10, 206}}, 0x00, 4},
            {{0, 11, 6, 5}, {833, 828, 827}, {0, 0}, {{5, 224}, {6, 247}, {11, 229}}, 0x00, 4},
            {{0, 7, 3, 0}, {829, 825, 822}, {0, 0}, {{6, 205}, {12, 205}, {11, 229}}, 0x00, 4},
            {{0, 26, 7, 18}, {259, 829, 840}, {0, 0}, {{12, 210}, {6, 205}, {10, 206}}, 0x00, 4},
            {{0, 7, 11, 18}, {829, 833, 840}, {0, 0}, {{6, 205}, {5, 224}, {10, 206}}, 0x00, 4},
            {{0, 2, 1, 21}, {824, 823, 843}, {0, 0}, {{23, 197}, {28, 197}, {23, 185}}, 0x00, 4},
            {{0, 19, 22, 23}, {841, 844, 845}, {0, 0}, {{23, 198}, {19, 185}, {23, 184}}, 0x00, 4},
            {{0, 8, 12, 19}, {830, 834, 841}, {0, 0}, {{25, 218}, {20, 212}, {23, 198}}, 0x00, 4},
            {{0, 23, 21, 1}, {845, 843, 823}, {0, 0}, {{23, 184}, {23, 185}, {28, 197}}, 0x00, 4},
            {{0, 22, 29, 28}, {844, 256, 262}, {0, 0}, {{19, 185}, {0, 186}, {2, 181}}, 0x00, 4},
            {{0, 20, 27, 18}, {842, 264, 840}, {0, 0}, {{18, 187}, {9, 201}, {10, 206}}, 0x00, 4},
            {{0, 22, 19, 10}, {844, 841, 832}, {0, 0}, {{19, 185}, {23, 198}, {9, 200}}, 0x00, 4},
            {{0, 21, 20, 2}, {843, 842, 824}, {0, 0}, {{23, 185}, {18, 187}, {23, 197}}, 0x00, 4},
            {{0, 23, 1, 19}, {845, 823, 841}, {0, 0}, {{23, 184}, {28, 197}, {23, 198}}, 0x00, 4},
            {{0, 20, 21, 28}, {842, 843, 262}, {0, 0}, {{18, 187}, {23, 185}, {2, 181}}, 0x00, 4},
            {{0, 28, 23, 22}, {262, 845, 844}, {0, 0}, {{2, 181}, {23, 184}, {19, 185}}, 0x00, 4},
            {{0, 10, 25, 22}, {832, 253, 844}, {0, 0}, {{9, 200}, {2, 198}, {19, 185}}, 0x00, 4},
            {{0, 18, 2, 20}, {840, 824, 842}, {0, 0}, {{10, 206}, {23, 197}, {18, 187}}, 0x00, 4},
            {{0, 31, 10, 7}, {260, 832, 829}, {0, 0}, {{8, 215}, {9, 200}, {6, 205}}, 0x00, 4},
            {{0, 7, 26, 31}, {829, 259, 260}, {0, 0}, {{6, 205}, {12, 210}, {8, 215}}, 0x00, 4},
            {{0, 0, 11, 7}, {822, 833, 829}, {0, 0}, {{11, 229}, {5, 224}, {6, 205}}, 0x00, 4},
        },
        .prims05 = {
            {{12, 9, 0, 3}, {825, 822, 831, 834}, {{12, 205}, {11, 229}, {19, 229}, {20, 212}}, 0x00, 4, {0, 0}},
            {{3, 10, 19, 12}, {834, 841, 832, 825}, {{20, 212}, {23, 198}, {9, 200}, {12, 205}}, 0x00, 4, {0, 0}},
            {{8, 14, 13, 4}, {826, 835, 836, 830}, {{26, 227}, {19, 230}, {20, 213}, {25, 218}}, 0x00, 4, {0, 0}},
            {{8, 4, 9, 12}, {834, 831, 826, 830}, {{20, 212}, {19, 229}, {26, 227}, {25, 218}}, 0x00, 4, {0, 0}},
            {{9, 4, 15, 16}, {838, 837, 826, 831}, {{17, 241}, {25, 246}, {26, 227}, {19, 229}}, 0x00, 4, {0, 0}},
            {{13, 14, 18, 5}, {827, 840, 836, 835}, {{11, 229}, {10, 206}, {20, 213}, {19, 230}}, 0x00, 4, {0, 0}},
            {{17, 6, 11, 0}, {822, 833, 828, 839}, {{11, 229}, {5, 224}, {6, 247}, {12, 241}}, 0x00, 4, {0, 0}},
            {{16, 17, 0, 9}, {831, 822, 839, 838}, {{19, 229}, {11, 229}, {12, 241}, {17, 241}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3194, 150, 127}, 0},
    },
    /* node 19: type 1, parent 18, next sibling -1, first child 20, next root -1 */
    .node19 = {
        .header = {
            .type = 1,
            .vertex_count = 16, .normal_base = 846, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 6, .copy_in_count = 6,
            .prim_count = {[4] = 12, [5] = 10},
            .bbox = {
                {-1581, -7152, -1770, 0}, {2008, 1506, 1590, 0}, {-2086, -7152, 446, 0},
                {-56, -7152, -2436, 0}, {410, -7152, 2204, 0}, {-2086, 1506, 446, 0},
            },
        },
        .vertices = {
            {1793, -2274, -39, 0}, {590, -2002, 1518, 0}, {-1574, -2241, -55, 0},
            {-674, -1992, 1395, 0}, {462, -926, -1169, 0}, {-591, -2550, -1677, 0},
            {-406, -193, 948, 0}, {889, -7147, -1770, 0}, {-1581, -7141, -70, 0},
            {-148, -920, -1102, 0}, {722, -2528, -1708, 0}, {360, -200, 1082, 0},
            {-545, -7141, -1729, 0}, {843, -7152, 1590, 0}, {-644, -7148, 1462, 0},
            {2008, -7143, -71, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 12}, {
            {4044, 647, 77, 0}, {2040, 714, 3479, 0}, {-4062, 523, -62, 0}, {-2506, 667, 3171, 0},
            {-2097, 865, -3410, 0}, {1900, 119, -3627, 0}, {-4096, 2, 1, 0}, {2059, 853, -3436, 0},
            {-2045, 28, -3549, 0}, {1684, 120, 3732, 0}, {-2158, 27, 3481, 0}, {4090, 197, 107, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 10}, {
            {4044, 647, 77, 0}, {2040, 714, 3479, 0}, {-4062, 523, -62, 0}, {-2506, 667, 3171, 0},
            {1672, 453, -3712, 0}, {-2097, 865, -3410, 0}, {-2220, 877, 3329, 0},
            {-1592, 436, -3749, 0}, {2059, 853, -3436, 0}, {1518, 941, 3686, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(7, 4871), BAG2_COPY_OUT(12, 4876), BAG2_COPY_OUT(8, 4872),
            BAG2_COPY_OUT(14, 4878), BAG2_COPY_OUT(13, 4877), BAG2_COPY_OUT(15, 4879),
        },
        .copy_in = {
            BAG2_COPY_IN(4623, 16), BAG2_COPY_IN(4613, 17), BAG2_COPY_IN(4614, 18),
            BAG2_COPY_IN(4625, 19), BAG2_COPY_IN(4624, 20), BAG2_COPY_IN(4621, 21),
        },
        .prims04 = {
            {{0, 21, 4, 16}, {835, 862, 837}, {0, 0}, {{33, 195}, {31, 217}, {41, 211}}, 0x00, 4},
            {{0, 10, 0, 16}, {866, 858, 837}, {0, 0}, {{35, 232}, {47, 230}, {41, 211}}, 0x00, 4},
            {{0, 16, 0, 1}, {837, 858, 859}, {0, 0}, {{41, 211}, {47, 230}, {33, 227}}, 0x00, 4},
            {{0, 5, 9, 18}, {863, 865, 828}, {0, 0}, {{19, 233}, {24, 217}, {13, 212}}, 0x00, 4},
            {{0, 19, 6, 18}, {839, 864, 828}, {0, 0}, {{21, 206}, {21, 210}, {13, 212}}, 0x00, 4},
            {{0, 3, 2, 18}, {861, 860, 828}, {0, 0}, {{18, 227}, {7, 230}, {13, 212}}, 0x00, 4},
            {{0, 18, 2, 5}, {828, 860, 863}, {0, 0}, {{13, 212}, {7, 230}, {19, 233}}, 0x00, 4},
            {{0, 1, 11, 16}, {859, 867, 837}, {0, 0}, {{33, 227}, {30, 210}, {41, 211}}, 0x00, 4},
            {{0, 18, 9, 17}, {828, 865, 827}, {0, 0}, {{13, 212}, {24, 217}, {21, 194}}, 0x00, 4},
            {{0, 16, 11, 20}, {837, 867, 838}, {0, 0}, {{41, 211}, {30, 210}, {30, 206}}, 0x00, 4},
            {{0, 18, 6, 3}, {828, 864, 861}, {0, 0}, {{13, 212}, {21, 210}, {18, 227}}, 0x00, 4},
            {{0, 16, 4, 10}, {837, 862, 866}, {0, 0}, {{41, 211}, {31, 217}, {35, 232}}, 0x00, 4},
        },
        .prims05 = {
            {{1, 13, 14, 3}, {849, 856, 855, 847}, {{17, 192}, {17, 240}, {37, 240}, {34, 192}}, 0x00, 4, {0, 0}},
            {{5, 2, 8, 12}, {854, 852, 848, 850}, {{18, 240}, {4, 240}, {5, 194}, {18, 197}}, 0x00, 4, {0, 0}},
            {{10, 7, 15, 0}, {846, 857, 851, 853}, {{50, 195}, {53, 240}, {38, 240}, {35, 197}}, 0x00, 4, {0, 0}},
            {{0, 15, 13, 1}, {847, 855, 857, 846}, {{34, 192}, {37, 240}, {53, 240}, {50, 195}}, 0x00, 4, {0, 0}},
            {{11, 1, 3, 6}, {864, 861, 859, 867}, {{21, 210}, {18, 227}, {33, 227}, {30, 210}}, 0x00, 4, {0, 0}},
            {{5, 12, 7, 10}, {853, 851, 854, 850}, {{35, 197}, {38, 240}, {18, 240}, {18, 197}}, 0x00, 4, {0, 0}},
            {{4, 9, 5, 10}, {866, 863, 865, 862}, {{35, 232}, {19, 233}, {24, 217}, {31, 217}}, 0x00, 4, {0, 0}},
            {{4, 21, 17, 9}, {865, 827, 835, 862}, {{24, 217}, {21, 194}, {33, 195}, {31, 217}}, 0x00, 4, {0, 0}},
            {{2, 3, 14, 8}, {852, 856, 849, 848}, {{4, 240}, {17, 240}, {17, 192}, {5, 194}}, 0x00, 4, {0, 0}},
            {{20, 11, 6, 19}, {839, 864, 867, 838}, {{21, 206}, {21, 210}, {30, 210}, {30, 206}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {277, -5166, 290}, 0},
    },
    /* node 20: type 1, parent 19, next sibling -1, first child -1, next root -1 */
    .node20 = {
        .header = {
            .type = 1,
            .vertex_count = 24, .normal_base = 868, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 6,
            .prim_count = {[4] = 12, [5] = 20},
            .bbox = {
                {-2088, -4344, -2001, 0}, {2313, 14, 2030, 0}, {-2645, -4344, 774, 0},
                {-248, -4344, -2812, 0}, {444, -4344, 2839, 0}, {-2645, 14, 774, 0},
            },
        },
        .vertices = {
            {-1958, -1701, 24, 0}, {-926, -1716, 1748, 0}, {2100, -1700, 12, 0},
            {846, -1711, -1865, 0}, {830, -1718, 1892, 0}, {-793, -1711, -1814, 0},
            {-2088, -3011, 13, 0}, {-998, -3033, 1876, 0}, {2314, -3006, -9, 0},
            {966, -3024, -2001, 0}, {985, -3032, 2030, 0}, {-831, -3031, -1941, 0},
            {-1606, -3684, 18, 0}, {-806, -3686, 1456, 0}, {1772, -3697, -37, 0},
            {764, -3677, -1539, 0}, {810, -3695, 1558, 0}, {-650, -3683, -1529, 0},
            {-1605, -4314, 18, 0}, {-797, -4345, 1453, 0}, {1726, -4327, -37, 0},
            {766, -4333, -1539, 0}, {805, -4320, 1558, 0}, {-648, -4338, -1529, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 18}, {
            {-4067, 483, -47, 0}, {-2151, 479, 3453, 0}, {4046, 637, 1, 0}, {1857, 543, -3610, 0},
            {1744, 561, 3663, 0}, {-2016, 449, -3537, 0}, {-3955, -1061, -79, 0},
            {-2116, -1076, 3338, 0}, {3962, -1040, -40, 0}, {1815, -1060, -3516, 0},
            {1758, -1086, 3536, 0}, {-1966, -1076, -3429, 0}, {-3897, -1258, -87, 0},
            {-2088, -1298, 3276, 0}, {3844, -1413, -81, 0}, {1812, -1347, -3418, 0},
            {1780, -1399, 3413, 0}, {-1925, -1282, -3381, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 12}, {
            {-3897, -1258, -87, 0}, {-2088, -1298, 3276, 0}, {3844, -1413, -81, 0},
            {1812, -1347, -3418, 0}, {1780, -1399, 3413, 0}, {-1925, -1282, -3381, 0},
            {-3657, -1843, -84, 0}, {-1539, -2905, 2443, 0}, {3612, -1930, -78, 0},
            {1356, -2920, -2532, 0}, {1710, -1889, 3207, 0}, {-1807, -1831, -3188, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(4871, 24), BAG2_COPY_IN(4872, 25), BAG2_COPY_IN(4876, 26),
            BAG2_COPY_IN(4877, 27), BAG2_COPY_IN(4878, 28), BAG2_COPY_IN(4879, 29),
        },
        .prims04 = {
            {{0, 3, 24, 26}, {871, 851, 854}, {0, 0}, {{37, 220}, {37, 204}, {20, 204}}, 0x00, 4},
            {{0, 0, 25, 28}, {868, 852, 856}, {0, 0}, {{37, 220}, {37, 204}, {20, 204}}, 0x00, 4},
            {{0, 28, 27, 4}, {856, 855, 872}, {0, 0}, {{20, 204}, {37, 204}, {37, 220}}, 0x00, 4},
            {{0, 4, 27, 29}, {872, 855, 857}, {0, 0}, {{37, 220}, {37, 204}, {20, 204}}, 0x00, 4},
            {{0, 29, 24, 3}, {857, 851, 871}, {0, 0}, {{20, 204}, {37, 204}, {37, 220}}, 0x00, 4},
            {{0, 26, 25, 0}, {854, 852, 868}, {0, 0}, {{20, 204}, {37, 204}, {37, 220}}, 0x00, 4},
            {{0, 26, 5, 3}, {854, 873, 871}, {0, 0}, {{20, 204}, {20, 220}, {37, 220}}, 0x00, 4},
            {{0, 3, 2, 29}, {871, 870, 857}, {0, 0}, {{37, 220}, {20, 220}, {20, 204}}, 0x00, 4},
            {{0, 29, 2, 4}, {857, 870, 872}, {0, 0}, {{20, 204}, {20, 220}, {37, 220}}, 0x00, 4},
            {{0, 4, 1, 28}, {872, 869, 856}, {0, 0}, {{37, 220}, {20, 220}, {20, 204}}, 0x00, 4},
            {{0, 28, 1, 0}, {856, 869, 868}, {0, 0}, {{20, 204}, {20, 220}, {37, 220}}, 0x00, 4},
            {{0, 0, 5, 26}, {868, 873, 854}, {0, 0}, {{37, 220}, {20, 220}, {20, 204}}, 0x00, 4},
        },
        .prims05 = {
            {{22, 20, 21, 19}, {893, 895, 894, 896}, {{28, 237}, {28, 237}, {29, 237}, {28, 237}}, 0x00, 4, {0, 0}},
            {{3, 5, 11, 9}, {877, 879, 873, 871}, {{39, 234}, {19, 234}, {19, 221}, {38, 221}}, 0x00, 4, {0, 0}},
            {{2, 3, 9, 8}, {876, 877, 871, 870}, {{39, 234}, {19, 234}, {19, 221}, {38, 221}}, 0x00, 4, {0, 0}},
            {{2, 8, 10, 4}, {872, 878, 876, 870}, {{38, 221}, {39, 234}, {19, 234}, {19, 221}}, 0x00, 4, {0, 0}},
            {{4, 10, 7, 1}, {869, 875, 878, 872}, {{38, 221}, {39, 234}, {19, 234}, {19, 221}}, 0x00, 4, {0, 0}},
            {{0, 1, 7, 6}, {874, 875, 869, 868}, {{39, 234}, {19, 234}, {19, 221}, {38, 221}}, 0x00, 4, {0, 0}},
            {{0, 6, 11, 5}, {873, 879, 874, 868}, {{38, 221}, {39, 234}, {19, 234}, {19, 221}}, 0x00, 4, {0, 0}},
            {{15, 14, 8, 9}, {877, 876, 882, 883}, {{36, 236}, {38, 236}, {38, 238}, {36, 238}}, 0x00, 4, {0, 0}},
            {{17, 15, 9, 11}, {879, 877, 883, 885}, {{36, 236}, {38, 236}, {38, 238}, {36, 238}}, 0x00, 4, {0, 0}},
            {{17, 11, 6, 12}, {880, 874, 879, 885}, {{36, 238}, {36, 236}, {38, 236}, {38, 238}}, 0x00, 4, {0, 0}},
            {{13, 12, 6, 7}, {875, 874, 880, 881}, {{36, 236}, {38, 236}, {38, 238}, {36, 238}}, 0x00, 4, {0, 0}},
            {{13, 7, 10, 16}, {884, 878, 875, 881}, {{36, 238}, {36, 236}, {38, 236}, {38, 238}}, 0x00, 4, {0, 0}},
            {{16, 10, 8, 14}, {882, 876, 878, 884}, {{36, 238}, {36, 236}, {38, 236}, {38, 238}}, 0x00, 4, {0, 0}},
            {{20, 14, 15, 21}, {895, 889, 888, 894}, {{28, 237}, {28, 236}, {29, 236}, {29, 237}}, 0x00, 4, {0, 0}},
            {{15, 17, 23, 21}, {895, 897, 891, 889}, {{28, 237}, {28, 237}, {28, 236}, {28, 236}}, 0x00, 4, {0, 0}},
            {{12, 18, 23, 17}, {891, 897, 892, 886}, {{28, 236}, {28, 237}, {27, 237}, {27, 236}}, 0x00, 4, {0, 0}},
            {{12, 13, 19, 18}, {892, 893, 887, 886}, {{27, 237}, {28, 237}, {28, 236}, {27, 236}}, 0x00, 4, {0, 0}},
            {{22, 19, 13, 16}, {890, 887, 893, 896}, {{28, 236}, {28, 236}, {28, 237}, {28, 237}}, 0x00, 4, {0, 0}},
            {{22, 16, 14, 20}, {894, 888, 890, 896}, {{29, 237}, {29, 236}, {28, 236}, {28, 237}}, 0x00, 4, {0, 0}},
            {{23, 18, 19, 21}, {895, 893, 892, 897}, {{28, 237}, {28, 237}, {27, 237}, {28, 237}}, 0x00, 4, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {158, -7155, -99}, 0},
    },
    /* node 21: type 1, parent -1, next sibling -1, first child 22, next root 27 */
    .node21 = {
        .header = {
            .type = 1,
            .vertex_count = 12, .normal_base = 898, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 12, .copy_in_count = 10,
            .prim_count = {[4] = 22},
            .bbox = {
                {-3047, -1579, -2204, 0}, {3047, 2134, 2179, 0}, {-3047, -1579, -2204, 0},
                {3047, -1579, -2204, 0}, {-3047, -1579, 2179, 0}, {-3047, 2134, -2204, 0},
            },
        },
        .vertices = {
            {-147, 2134, -2204, 0}, {-3048, 945, 1255, 0}, {-1180, 2134, -2204, 0},
            {-1819, 337, 2158, 0}, {-2476, 1221, -1342, 0}, {-1150, -282, 2179, 0},
            {147, 2134, -2204, 0}, {3048, 945, 1255, 0}, {1180, 2134, -2204, 0},
            {1819, 337, 2158, 0}, {2476, 1221, -1342, 0}, {1150, -282, 2179, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 5}, {
            {0, -491, -4066, 0}, {-905, -709, -3931, 0}, {-2763, -1056, -2833, 0},
            {905, -709, -3931, 0}, {2763, -1056, -2833, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 6}, {
            {-3581, -1776, 892, 0}, {-2441, -2176, 2466, 0}, {-1279, -2251, 3174, 0},
            {3581, -1776, 892, 0}, {2441, -2176, 2466, 0}, {1279, -2251, 3174, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 4}, {
            {-3581, -1776, 892, 0}, {-2763, -1056, -2833, 0}, {3581, -1776, 892, 0},
            {2763, -1056, -2833, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 5379), BAG2_COPY_OUT(1, 5377), BAG2_COPY_OUT(4, 5380),
            BAG2_COPY_OUT(2, 5378), BAG2_COPY_OUT(0, 5376), BAG2_COPY_OUT(6, 5382),
            BAG2_COPY_OUT(8, 5384), BAG2_COPY_OUT(10, 5386), BAG2_COPY_OUT(7, 5383),
            BAG2_COPY_OUT(9, 5385), BAG2_COPY_OUT(11, 5387), BAG2_COPY_OUT(5, 5381),
        },
        .copy_in = {
            BAG2_COPY_IN(0, 12), BAG2_COPY_IN(1, 13), BAG2_COPY_IN(11, 14), BAG2_COPY_IN(12, 15),
            BAG2_COPY_IN(21, 16), BAG2_COPY_IN(23, 17), BAG2_COPY_IN(24, 18), BAG2_COPY_IN(25, 19),
            BAG2_COPY_IN(13, 20), BAG2_COPY_IN(16, 21),
        },
        .prims04 = {
            {{0, 21, 8, 6}, {8, 901, 898}, {0, 0}, {{167, 109}, {169, 106}, {163, 106}}, 0x00, 4},
            {{0, 0, 15, 17}, {898, 7, 13}, {0, 0}, {{162, 106}, {158, 109}, {162, 109}}, 0x00, 4},
            {{0, 20, 16, 11}, {27, 31, 908}, {0, 0}, {{86, 99}, {64, 98}, {84, 88}}, 0x00, 4},
            {{0, 14, 3, 5}, {26, 904, 905}, {0, 0}, {{42, 99}, {36, 77}, {44, 88}}, 0x00, 4},
            {{0, 1, 3, 14}, {903, 904, 26}, {0, 0}, {{19, 69}, {36, 77}, {42, 99}}, 0x00, 4},
            {{0, 14, 12, 1}, {26, 37, 903}, {0, 0}, {{42, 99}, {27, 90}, {19, 69}}, 0x00, 4},
            {{0, 4, 1, 12}, {910, 909, 37}, {0, 0}, {{139, 116}, {114, 115}, {127, 139}}, 0x00, 4},
            {{0, 10, 8, 21}, {902, 901, 8}, {0, 0}, {{177, 108}, {169, 106}, {167, 109}}, 0x00, 4},
            {{0, 17, 21, 6}, {13, 8, 898}, {0, 0}, {{162, 109}, {167, 109}, {163, 106}}, 0x00, 4},
            {{0, 21, 19, 10}, {8, 45, 902}, {0, 0}, {{167, 109}, {174, 110}, {177, 108}}, 0x00, 4},
            {{0, 10, 19, 18}, {912, 45, 44}, {0, 0}, {{139, 116}, {137, 131}, {127, 139}}, 0x00, 4},
            {{0, 18, 7, 10}, {44, 911, 912}, {0, 0}, {{127, 139}, {114, 115}, {139, 116}}, 0x00, 4},
            {{0, 16, 5, 11}, {31, 905, 908}, {0, 0}, {{64, 98}, {44, 88}, {84, 88}}, 0x00, 4},
            {{0, 20, 9, 7}, {27, 907, 906}, {0, 0}, {{86, 99}, {92, 76}, {109, 69}}, 0x00, 4},
            {{0, 6, 0, 17}, {898, 898, 13}, {0, 0}, {{163, 106}, {162, 106}, {162, 109}}, 0x00, 4},
            {{0, 0, 2, 15}, {898, 899, 7}, {0, 0}, {{162, 106}, {155, 106}, {158, 109}}, 0x00, 4},
            {{0, 12, 13, 4}, {37, 38, 910}, {0, 0}, {{127, 139}, {137, 131}, {139, 116}}, 0x00, 4},
            {{0, 15, 2, 4}, {7, 899, 900}, {0, 0}, {{158, 109}, {155, 106}, {148, 108}}, 0x00, 4},
            {{0, 4, 13, 15}, {900, 38, 7}, {0, 0}, {{148, 108}, {151, 110}, {158, 109}}, 0x00, 4},
            {{0, 7, 18, 20}, {906, 44, 27}, {0, 0}, {{109, 69}, {100, 90}, {86, 99}}, 0x00, 4},
            {{0, 5, 16, 14}, {905, 31, 26}, {0, 0}, {{44, 88}, {64, 98}, {42, 99}}, 0x00, 4},
            {{0, 11, 9, 20}, {908, 907, 27}, {0, 0}, {{84, 88}, {92, 76}, {86, 99}}, 0x00, 4},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {23040, 26099, 284}, 0},
    },
    /* node 22: type 1, parent 21, next sibling -1, first child 23, next root -1 */
    .node22 = {
        .header = {
            .type = 1,
            .vertex_count = 85, .normal_base = 913, .group_count_a = 13, .group_count_b = 0, .copy_out_count = 18, .copy_in_count = 6,
            .prim_count = {[4] = 109, [5] = 14, [6] = 15, [7] = 2},
            .bbox = {
                {-2000, -1338, -2437, 0}, {2000, 5153, 5956, 0}, {-3017, -1338, 4792, 0},
                {-199, -1338, -2514, 0}, {537, -1338, 6164, 0}, {-3017, 5153, 4792, 0},
            },
        },
        .vertices = {
            {-1328, 3282, 3691, 0}, {0, 3603, 5309, 0}, {-744, 3263, 4612, 0},
            {-613, 4123, 4290, 0}, {-397, 4521, 3875, 0}, {-1010, 2689, 4419, 0},
            {-1080, 2820, 2838, 0}, {-1310, 2677, 4163, 0}, {-374, 2407, 5246, 0},
            {-421, 3072, 5710, 0}, {-1488, 2702, 3524, 0}, {0, 2437, 5606, 0},
            {1328, 3282, 3691, 0}, {0, 4651, 3428, 0}, {744, 3263, 4612, 0}, {613, 4123, 4290, 0},
            {397, 4521, 3875, 0}, {1010, 2689, 4419, 0}, {1080, 2820, 2838, 0},
            {1310, 2677, 4163, 0}, {374, 2407, 5246, 0}, {421, 3072, 5710, 0},
            {1488, 2702, 3524, 0}, {0, 4521, 4103, 0}, {0, 3396, 2189, 0}, {0, 2796, 2197, 0},
            {0, 4023, 2383, 0}, {0, 3493, 5766, 0}, {0, 3114, 5957, 0}, {0, 3533, 4943, 0},
            {0, 4103, 4638, 0}, {-592, 2081, 4446, 0}, {592, 2081, 4446, 0}, {1587, 5154, 2461, 0},
            {887, 4681, 2186, 0}, {1636, 4621, 1823, 0}, {1249, 5016, 3139, 0},
            {1394, 4028, 1882, 0}, {917, 4091, 2963, 0}, {-1587, 5154, 2461, 0},
            {-887, 4681, 2186, 0}, {-1636, 4621, 1823, 0}, {-1249, 5016, 3139, 0},
            {-1394, 4028, 1882, 0}, {-917, 4091, 2963, 0}, {-625, 4515, 3426, 0},
            {-389, 4427, 2806, 0}, {-860, 3507, 2618, 0}, {-1019, 4041, 3426, 0},
            {625, 4515, 3426, 0}, {389, 4427, 2806, 0}, {860, 3507, 2618, 0}, {1019, 4041, 3426, 0},
            {2000, 257, 2179, 0}, {-421, 1977, 2461, 0}, {-1995, 1980, 2141, 0},
            {655, 1701, 4131, 0}, {1183, 1808, 3089, 0}, {796, 449, 4246, 0},
            {-1312, -701, 3447, 0}, {-796, 449, 4246, 0}, {-655, 1701, 4131, 0},
            {-1554, 1767, 3407, 0}, {421, 1977, 2461, 0}, {-1183, 1808, 3089, 0},
            {-1568, 328, 3441, 0}, {-2000, 257, 2179, 0}, {1568, 328, 3441, 0},
            {1995, 1980, 2141, 0}, {0, 1673, 4465, 0}, {1554, 1767, 3407, 0}, {0, -1338, 3191, 0},
            {1312, -701, 3447, 0}, {0, -654, 4090, 0}, {0, 517, 4475, 0}, {-1299, 1263, 3731, 0},
            {1299, 1263, 3731, 0}, {-1245, 2104, 3683, 0}, {1245, 2104, 3683, 0},
            {129, 4491, 1633, 0}, {-129, 4491, 1633, 0}, {0, 2007, 2157, 0}, {0, 3152, -2437, 0},
            {452, 4827, -1850, 0}, {-452, 4827, -1850, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 42}, {
            {-3706, 1438, 988, 0}, {-2930, 2362, 1617, 0}, {-2472, 2385, 2232, 0},
            {-1461, 3621, 1239, 0}, {-3356, -199, 2340, 0}, {-3315, -716, 2297, 0},
            {3706, 1438, 988, 0}, {0, 4094, -123, 0}, {2930, 2362, 1617, 0}, {2472, 2385, 2232, 0},
            {1461, 3621, 1239, 0}, {3356, -199, 2340, 0}, {3315, -716, 2297, 0}, {0, 3608, 1939, 0},
            {0, 464, -4070, 0}, {0, 1859, -3650, 0}, {0, 1810, 3675, 0}, {0, 2612, 3155, 0},
            {-2427, -2178, 2479, 0}, {2427, -2178, 2479, 0}, {-1679, 3393, -1565, 0},
            {-2672, 1724, -2582, 0}, {-1488, 1800, -3365, 0}, {-1821, 3493, 1122, 0},
            {-2385, -308, -3316, 0}, {1679, 3393, -1565, 0}, {2672, 1724, -2582, 0},
            {1488, 1800, -3365, 0}, {1821, 3493, 1122, 0}, {2385, -308, -3316, 0},
            {-845, 3789, 1305, 0}, {834, 3469, -2012, 0}, {-407, -413, -4055, 0},
            {-3898, 1071, 663, 0}, {845, 3789, 1305, 0}, {-834, 3469, -2012, 0},
            {407, -413, -4055, 0}, {3898, 1071, 663, 0}, {2426, -1057, 3126, 0},
            {-2426, -1057, 3126, 0}, {-3583, -1622, 1145, 0}, {3583, -1622, 1145, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 20}, {
            {-3706, 1438, 988, 0}, {-3030, 224, -2747, 0}, {-3315, -716, 2297, 0},
            {-4080, -156, -321, 0}, {3706, 1438, 988, 0}, {3030, 224, -2747, 0},
            {3315, -716, 2297, 0}, {4080, -156, -321, 0}, {0, 464, -4070, 0}, {0, -441, -4072, 0},
            {-3395, 432, -2251, 0}, {-3898, 1071, 663, 0}, {3395, 432, -2251, 0},
            {3898, 1071, 663, 0}, {-1609, -646, -3711, 0}, {3585, -791, -1816, 0},
            {1609, -646, -3711, 0}, {-3585, -791, -1816, 0}, {-3583, -1622, 1145, 0},
            {3583, -1622, 1145, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 8}, {
            {0, 4096, 33, 0}, {-2930, 2362, 1617, 0}, {-3221, 479, 2484, 0}, {2930, 2362, 1617, 0},
            {3221, 479, 2484, 0}, {0, 3362, 2340, 0}, {0, -184, 4092, 0}, {0, 4023, -770, 0},
        } },
        .group3 = { {{127, 127, 127, 0}, 15}, {
            {-2930, 2362, 1617, 0}, {-3356, -199, 2340, 0}, {-2535, -2389, 2155, 0},
            {-3221, 479, 2484, 0}, {0, -2874, 2919, 0}, {2930, 2362, 1617, 0},
            {3356, -199, 2340, 0}, {2535, -2389, 2155, 0}, {3221, 479, 2484, 0}, {0, -184, 4092, 0},
            {-2427, -2178, 2479, 0}, {2427, -2178, 2479, 0}, {2426, -1057, 3126, 0},
            {-2426, -1057, 3126, 0}, {0, -1934, 3611, 0},
        } },
        .group4 = { {{242, 153, 191, 0}, 14}, {
            {3508, -1512, 1478, 0}, {3519, -1385, 1574, 0}, {3834, -1421, 248, 0},
            {3527, -1295, 1631, 0}, {3848, -1173, 771, 0}, {-3508, -1512, 1478, 0},
            {-3519, -1385, 1574, 0}, {-3834, -1421, 248, 0}, {-3527, -1295, 1631, 0},
            {-3848, -1173, 771, 0}, {-3395, 432, -2251, 0}, {-3898, 1071, 663, 0},
            {3395, 432, -2251, 0}, {3898, 1071, 663, 0},
        } },
        .group5 = { {{0, 25, 51, 0}, 9}, {
            {-45, 4064, 511, 0}, {-68, 4056, 564, 0}, {1067, 3918, -535, 0},
            {-2442, 3096, -1109, 0}, {45, 4064, 511, 0}, {-1067, 3918, -535, 0}, {68, 4056, 564, 0},
            {2442, 3096, -1109, 0}, {0, 4081, 353, 0},
        } },
        .group6 = { {{127, 127, 127, 0}, 12}, {
            {3834, -385, 1388, 0}, {-3870, 54, 1341, 0}, {-2451, -2326, 2315, 0},
            {-2051, -366, 3526, 0}, {-3567, 74, 2012, 0}, {-3399, -287, 2267, 0},
            {-3834, -385, 1388, 0}, {3399, -287, 2267, 0}, {3870, 54, 1341, 0}, {3567, 74, 2012, 0},
            {2451, -2326, 2315, 0}, {-2859, 212, 2926, 0},
        } },
        .group7 = { {{127, 127, 127, 0}, 13}, {
            {2426, -1057, 3126, 0}, {2051, -366, 3526, 0}, {-2451, -2326, 2315, 0},
            {-2051, -366, 3526, 0}, {-2426, -1057, 3126, 0}, {3399, -287, 2267, 0},
            {0, -1934, 3611, 0}, {3567, 74, 2012, 0}, {2451, -2326, 2315, 0}, {0, -2183, 3466, 0},
            {0, -633, 4047, 0}, {-2859, 212, 2926, 0}, {2859, 212, 2926, 0},
        } },
        .group8 = { {{127, 127, 127, 0}, 4}, {
            {-2451, -2326, 2315, 0}, {0, -3744, 1660, 0}, {2451, -2326, 2315, 0},
            {0, -2183, 3466, 0},
        } },
        .group9 = { {{127, 127, 127, 0}, 6}, {
            {1067, 3918, -535, 0}, {-2442, 3096, -1109, 0}, {-1067, 3918, -535, 0},
            {2442, 3096, -1109, 0}, {-1709, 3663, 662, 0}, {1709, 3663, 662, 0},
        } },
        .group10 = { {{127, 127, 127, 0}, 1}, {
            {0, 845, 4008, 0},
        } },
        .group11 = { {{127, 127, 127, 0}, 1}, {
            {0, 1355, -3865, 0},
        } },
        .group12 = { {{127, 127, 127, 0}, 1}, {
            {0, -524, -4062, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(84, 2053), BAG2_COPY_OUT(83, 2049), BAG2_COPY_OUT(82, 5714),
            BAG2_COPY_OUT(80, 2051), BAG2_COPY_OUT(79, 2052), BAG2_COPY_OUT(81, 5713),
            BAG2_COPY_OUT(55, 5687), BAG2_COPY_OUT(66, 5698), BAG2_COPY_OUT(68, 5700),
            BAG2_COPY_OUT(53, 5685), BAG2_COPY_OUT(56, 5688), BAG2_COPY_OUT(76, 5708),
            BAG2_COPY_OUT(70, 5702), BAG2_COPY_OUT(78, 5710), BAG2_COPY_OUT(61, 5693),
            BAG2_COPY_OUT(75, 5707), BAG2_COPY_OUT(62, 5694), BAG2_COPY_OUT(77, 5709),
        },
        .copy_in = {
            BAG2_COPY_IN(5387, 85), BAG2_COPY_IN(5379, 86), BAG2_COPY_IN(5381, 87),
            BAG2_COPY_IN(5385, 88), BAG2_COPY_IN(5376, 89), BAG2_COPY_IN(5382, 90),
        },
        .prims04 = {
            {{0, 13, 50, 49}, {920, 948, 947}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 13, 4, 45}, {920, 916, 943}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 5, 7, 0}, {917, 918, 913}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 0, 7, 10}, {955, 957, 958}, {0, 0}, {{217, 154}, {207, 166}, {220, 165}}, 0x00, 7},
            {{0, 3, 2, 0}, {915, 914, 913}, {0, 0}, {{205, 133}, {199, 150}, {219, 153}}, 0x00, 7},
            {{0, 45, 46, 13}, {943, 944, 920}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 7, 5, 31}, {918, 917, 931}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 32, 17, 19}, {932, 924, 925}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 18, 22, 12}, {960, 962, 959}, {0, 0}, {{234, 163}, {220, 165}, {217, 154}}, 0x00, 7},
            {{0, 24, 26, 47}, {927, 928, 945}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 0, 10, 6}, {955, 958, 956}, {0, 0}, {{217, 154}, {220, 165}, {234, 163}}, 0x00, 7},
            {{0, 50, 13, 46}, {948, 920, 944}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 26, 51, 50}, {928, 949, 948}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 64, 54, 6}, {972, 969, 956}, {0, 0}, {{229, 182}, {242, 179}, {234, 163}}, 0x00, 7},
            {{0, 18, 63, 57}, {960, 971, 970}, {0, 0}, {{234, 163}, {242, 179}, {229, 182}}, 0x00, 7},
            {{0, 54, 25, 6}, {969, 964, 956}, {0, 0}, {{242, 179}, {247, 163}, {234, 163}}, 0x00, 7},
            {{0, 18, 25, 63}, {960, 964, 971}, {0, 0}, {{234, 163}, {247, 163}, {242, 179}}, 0x00, 7},
            {{0, 1, 27, 2}, {975, 980, 976}, {0, 0}, {{193, 176}, {193, 185}, {208, 166}}, 0x00, 7},
            {{0, 14, 27, 1}, {978, 980, 975}, {0, 0}, {{208, 166}, {193, 185}, {193, 176}}, 0x00, 7},
            {{0, 27, 14, 21}, {980, 978, 979}, {0, 0}, {{193, 185}, {208, 166}, {202, 189}}, 0x00, 7},
            {{0, 3, 4, 23}, {915, 916, 926}, {0, 0}, {{205, 133}, {207, 123}, {199, 122}}, 0x00, 7},
            {{0, 23, 4, 13}, {926, 916, 920}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 9, 2, 27}, {977, 976, 980}, {0, 0}, {{202, 189}, {208, 166}, {193, 185}}, 0x00, 7},
            {{0, 27, 28, 9}, {980, 981, 977}, {0, 0}, {{193, 185}, {193, 191}, {202, 189}}, 0x00, 7},
            {{0, 14, 17, 21}, {988, 989, 991}, {0, 0}, {{206, 190}, {209, 198}, {192, 193}}, 0x00, 7},
            {{0, 0, 48, 3}, {913, 946, 915}, {0, 0}, {{219, 153}, {222, 136}, {205, 133}}, 0x00, 7},
            {{0, 6, 10, 64}, {956, 958, 972}, {0, 0}, {{234, 163}, {220, 165}, {229, 182}}, 0x00, 7},
            {{0, 25, 54, 63}, {964, 969, 971}, {0, 0}, {{247, 163}, {242, 179}, {242, 179}}, 0x00, 7},
            {{0, 78, 56, 19}, {954, 951, 925}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 9, 5, 2}, {986, 984, 983}, {0, 0}, {{192, 193}, {209, 198}, {206, 190}}, 0x00, 7},
            {{0, 2, 29, 1}, {976, 982, 975}, {0, 0}, {{209, 171}, {208, 169}, {207, 172}}, 0x00, 7},
            {{0, 8, 11, 69}, {985, 987, 997}, {0, 0}, {{197, 200}, {194, 197}, {199, 211}}, 0x00, 7},
            {{0, 17, 14, 12}, {924, 921, 919}, {0, 0}, {{206, 164}, {199, 150}, {219, 153}}, 0x00, 7},
            {{0, 7, 61, 77}, {918, 952, 953}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 22, 19, 12}, {962, 961, 959}, {0, 0}, {{220, 165}, {207, 166}, {217, 154}}, 0x00, 7},
            {{0, 49, 16, 13}, {947, 923, 920}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 51, 26, 24}, {949, 928, 927}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 46, 47, 26}, {944, 945, 928}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 21, 28, 27}, {979, 981, 980}, {0, 0}, {{202, 189}, {193, 191}, {193, 185}}, 0x00, 7},
            {{0, 32, 56, 69}, {994, 995, 997}, {0, 0}, {{208, 205}, {212, 210}, {208, 210}}, 0x00, 7},
            {{0, 31, 8, 69}, {993, 985, 997}, {0, 0}, {{208, 205}, {197, 200}, {199, 211}}, 0x00, 7},
            {{0, 12, 14, 15}, {919, 921, 922}, {0, 0}, {{219, 153}, {199, 150}, {205, 133}}, 0x00, 7},
            {{0, 23, 16, 15}, {926, 923, 922}, {0, 0}, {{199, 122}, {206, 123}, {205, 133}}, 0x00, 7},
            {{0, 13, 16, 23}, {920, 923, 926}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 15, 52, 12}, {922, 950, 919}, {0, 0}, {{205, 133}, {222, 136}, {219, 153}}, 0x00, 7},
            {{0, 57, 22, 18}, {970, 962, 960}, {0, 0}, {{229, 182}, {220, 165}, {234, 163}}, 0x00, 7},
            {{0, 1, 29, 14}, {975, 982, 978}, {0, 0}, {{209, 171}, {208, 169}, {207, 172}}, 0x00, 7},
            {{0, 69, 11, 20}, {997, 987, 990}, {0, 0}, {{199, 211}, {194, 197}, {197, 200}}, 0x00, 7},
            {{0, 5, 9, 8}, {984, 986, 985}, {0, 0}, {{209, 198}, {193, 193}, {197, 200}}, 0x00, 7},
            {{0, 20, 21, 17}, {990, 991, 989}, {0, 0}, {{197, 200}, {193, 193}, {209, 198}}, 0x00, 7},
            {{0, 69, 61, 31}, {997, 996, 993}, {0, 0}, {{208, 210}, {212, 210}, {208, 205}}, 0x00, 7},
            {{0, 69, 20, 32}, {997, 990, 994}, {0, 0}, {{199, 211}, {197, 200}, {208, 205}}, 0x00, 7},
            {{0, 0, 2, 5}, {913, 914, 917}, {0, 0}, {{219, 153}, {199, 150}, {206, 164}}, 0x00, 7},
            {{0, 12, 19, 17}, {919, 925, 924}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 46, 26, 50}, {944, 928, 948}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 17, 32, 20}, {989, 994, 990}, {0, 0}, {{209, 198}, {208, 205}, {197, 200}}, 0x00, 7},
            {{0, 8, 31, 5}, {985, 993, 984}, {0, 0}, {{197, 200}, {208, 205}, {209, 198}}, 0x00, 7},
            {{0, 31, 61, 7}, {931, 952, 918}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 19, 56, 32}, {925, 951, 932}, {0, 0}, {{211, 167}, {212, 168}, {210, 169}}, 0x00, 7},
            {{0, 51, 37, 34}, {949, 937, 934}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 36, 52, 49}, {936, 950, 947}, {0, 0}, {{226, 113}, {222, 136}, {217, 124}}, 0x00, 7},
            {{0, 36, 49, 50}, {936, 947, 948}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 34, 33, 36}, {934, 933, 936}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 33, 34, 35}, {933, 934, 935}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 37, 35, 34}, {937, 935, 934}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 50, 34, 36}, {948, 934, 936}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 34, 50, 51}, {934, 948, 949}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 47, 46, 40}, {945, 944, 939}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 45, 48, 42}, {943, 946, 941}, {0, 0}, {{217, 124}, {222, 136}, {226, 113}}, 0x00, 7},
            {{0, 46, 45, 42}, {944, 943, 941}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 42, 39, 40}, {941, 938, 939}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 41, 40, 39}, {940, 939, 938}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 40, 41, 43}, {939, 940, 942}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 42, 40, 46}, {941, 939, 944}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 40, 43, 47}, {939, 942, 945}, {0, 0}, {{201, 117}, {202, 121}, {200, 120}}, 0x00, 7},
            {{0, 65, 62, 75}, {1026, 1025, 1032}, {0, 0}, {{53, 66}, {53, 53}, {59, 59}}, 0x00, 4},
            {{0, 75, 60, 65}, {1032, 1024, 1026}, {0, 0}, {{59, 59}, {62, 66}, {53, 66}}, 0x00, 4},
            {{0, 76, 70, 67}, {1045, 1040, 1038}, {0, 0}, {{81, 61}, {85, 53}, {86, 69}}, 0x00, 4},
            {{0, 58, 67, 72}, {1034, 1038, 1041}, {0, 0}, {{75, 67}, {86, 69}, {82, 81}}, 0x00, 4},
            {{0, 59, 73, 71}, {1046, 1049, 1047}, {0, 0}, {{47, 77}, {64, 72}, {64, 81}}, 0x00, 4},
            {{0, 71, 72, 85}, {1047, 1048, 908}, {0, 0}, {{64, 81}, {81, 77}, {77, 87}}, 0x00, 4},
            {{0, 59, 87, 86}, {1023, 905, 904}, {0, 0}, {{53, 74}, {38, 78}, {36, 74}}, 0x00, 4},
            {{0, 71, 73, 72}, {1047, 1049, 1048}, {0, 0}, {{64, 81}, {64, 72}, {81, 77}}, 0x00, 4},
            {{0, 88, 85, 72}, {907, 908, 1031}, {0, 0}, {{36, 74}, {38, 79}, {52, 74}}, 0x00, 4},
            {{0, 87, 59, 71}, {905, 1046, 1047}, {0, 0}, {{51, 87}, {47, 77}, {64, 81}}, 0x00, 4},
            {{0, 85, 87, 71}, {908, 905, 1047}, {0, 0}, {{77, 87}, {51, 87}, {64, 81}}, 0x00, 4},
            {{0, 67, 58, 76}, {1038, 1034, 1045}, {0, 0}, {{86, 69}, {75, 67}, {81, 61}}, 0x00, 4},
            {{0, 22, 57, 78}, {962, 970, 974}, {0, 0}, {{220, 165}, {229, 182}, {223, 179}}, 0x00, 7},
            {{0, 77, 64, 10}, {973, 972, 958}, {0, 0}, {{223, 179}, {229, 182}, {220, 165}}, 0x00, 7},
            {{0, 58, 74, 69}, {1034, 1043, 1039}, {0, 0}, {{75, 67}, {64, 67}, {64, 53}}, 0x00, 4},
            {{0, 65, 60, 59}, {1026, 1024, 1023}, {0, 0}, {{53, 65}, {62, 69}, {53, 74}}, 0x00, 4},
            {{0, 60, 61, 69}, {1036, 1037, 1039}, {0, 0}, {{62, 69}, {55, 53}, {64, 53}}, 0x00, 4},
            {{0, 60, 74, 73}, {1036, 1043, 1042}, {0, 0}, {{61, 67}, {64, 67}, {64, 80}}, 0x00, 4},
            {{0, 73, 74, 58}, {1042, 1043, 1034}, {0, 0}, {{64, 80}, {64, 67}, {75, 67}}, 0x00, 4},
            {{0, 76, 58, 56}, {1045, 1034, 1033}, {0, 0}, {{81, 61}, {75, 67}, {73, 53}}, 0x00, 4},
            {{0, 23, 30, 3}, {926, 930, 915}, {0, 0}, {{199, 122}, {194, 136}, {205, 133}}, 0x00, 7},
            {{0, 61, 60, 75}, {1037, 1036, 1044}, {0, 0}, {{55, 53}, {62, 69}, {54, 57}}, 0x00, 4},
            {{0, 15, 30, 23}, {922, 930, 926}, {0, 0}, {{205, 133}, {194, 136}, {199, 122}}, 0x00, 7},
            {{0, 78, 19, 22}, {974, 961, 962}, {0, 0}, {{223, 179}, {207, 166}, {220, 165}}, 0x00, 7},
            {{0, 10, 7, 77}, {958, 957, 973}, {0, 0}, {{220, 165}, {207, 166}, {223, 179}}, 0x00, 7},
            {{0, 62, 64, 77}, {1051, 1052, 1054}, {0, 0}, {{238, 200}, {238, 200}, {238, 200}}, 0x00, 7},
            {{0, 69, 74, 60}, {1039, 1043, 1036}, {0, 0}, {{64, 53}, {64, 67}, {57, 67}}, 0x00, 4},
            {{0, 69, 56, 58}, {1039, 1033, 1034}, {0, 0}, {{64, 53}, {73, 53}, {75, 67}}, 0x00, 4},
            {{0, 78, 57, 70}, {1055, 1050, 1053}, {0, 0}, {{240, 200}, {240, 200}, {240, 200}}, 0x00, 7},
            {{0, 58, 72, 73}, {1034, 1041, 1042}, {0, 0}, {{75, 67}, {82, 81}, {64, 80}}, 0x00, 4},
            {{0, 73, 59, 60}, {1042, 1035, 1036}, {0, 0}, {{64, 80}, {46, 81}, {62, 69}}, 0x00, 4},
            {{0, 80, 79, 81}, {1056, 1056, 1056}, {0, 0}, {{63, 14}, {64, 14}, {63, 43}}, 0x00, 4},
            {{0, 84, 82, 83}, {1057, 1057, 1057}, {0, 0}, {{137, 13}, {139, 25}, {141, 13}}, 0x00, 4},
            {{0, 89, 90, 82}, {898, 898, 1058}, {0, 0}, {{153, 89}, {153, 89}, {153, 78}}, 0x00, 4},
        },
        .prims05 = {
            {{24, 47, 6, 25}, {964, 956, 965, 963}, {{247, 163}, {234, 163}, {239, 150}, {247, 152}}, 0x00, 7, {0, 0}},
            {{30, 29, 2, 3}, {915, 914, 929, 930}, {{205, 133}, {199, 150}, {190, 142}, {194, 136}}, 0x00, 7, {0, 0}},
            {{4, 3, 48, 45}, {943, 946, 915, 916}, {{216, 124}, {222, 136}, {205, 133}, {207, 123}}, 0x00, 7, {0, 0}},
            {{28, 11, 8, 9}, {986, 985, 987, 992}, {{193, 198}, {198, 198}, {197, 194}, {193, 194}}, 0x00, 7, {0, 0}},
            {{47, 48, 0, 6}, {956, 955, 966, 965}, {{234, 163}, {217, 154}, {222, 140}, {239, 150}}, 0x00, 7, {0, 0}},
            {{24, 25, 18, 51}, {967, 960, 964, 963}, {{239, 150}, {234, 163}, {247, 163}, {247, 152}}, 0x00, 7, {0, 0}},
            {{30, 15, 14, 29}, {929, 921, 922, 930}, {{190, 142}, {199, 150}, {205, 133}, {194, 136}}, 0x00, 7, {0, 0}},
            {{51, 18, 12, 52}, {968, 959, 960, 967}, {{222, 140}, {217, 154}, {234, 163}, {239, 150}}, 0x00, 7, {0, 0}},
            {{16, 49, 52, 15}, {922, 950, 947, 923}, {{205, 133}, {222, 136}, {216, 124}, {206, 123}}, 0x00, 7, {0, 0}},
            {{28, 21, 20, 11}, {987, 990, 991, 992}, {{193, 198}, {198, 198}, {197, 194}, {193, 194}}, 0x00, 7, {0, 0}},
            {{66, 65, 59, 86}, {904, 1023, 1026, 1027}, {{36, 74}, {53, 74}, {53, 65}, {36, 66}}, 0x00, 4, {0, 0}},
            {{53, 88, 72, 67}, {1028, 1031, 907, 1021}, {{57, 65}, {52, 74}, {36, 74}, {36, 66}}, 0x00, 4, {0, 0}},
            {{67, 70, 68, 53}, {1021, 1029, 1030, 1028}, {{36, 66}, {37, 53}, {53, 53}, {57, 65}}, 0x00, 4, {0, 0}},
            {{65, 66, 55, 62}, {1025, 1022, 1027, 1026}, {{53, 53}, {36, 54}, {36, 66}, {53, 66}}, 0x00, 4, {0, 0}},
        },
        .prims06 = {
            {{0, 38, 52, 36}, {1002, 1011, 1000}, {0, 0}},
            {{0, 37, 51, 38}, {1001, 1010, 1002}, {0, 0}},
            {{0, 38, 33, 35}, {1002, 998, 999}, {0, 0}},
            {{0, 38, 35, 37}, {1002, 999, 1001}, {0, 0}},
            {{0, 36, 33, 38}, {1000, 998, 1002}, {0, 0}},
            {{0, 51, 52, 38}, {1010, 1011, 1002}, {0, 0}},
            {{0, 42, 48, 44}, {1005, 1009, 1007}, {0, 0}},
            {{0, 44, 47, 43}, {1007, 1008, 1006}, {0, 0}},
            {{0, 41, 39, 44}, {1004, 1003, 1007}, {0, 0}},
            {{0, 43, 41, 44}, {1006, 1004, 1007}, {0, 0}},
            {{0, 44, 39, 42}, {1007, 1003, 1005}, {0, 0}},
            {{0, 48, 47, 44}, {1009, 1008, 1007}, {0, 0}},
            {{0, 81, 68, 63}, {1020, 1018, 1016}, {0, 0}},
            {{0, 54, 55, 81}, {1012, 1013, 1020}, {0, 0}},
            {{0, 81, 63, 54}, {1020, 1016, 1012}, {0, 0}},
        },
        .prims07 = {
            {{64, 62, 55, 54}, {1012, 1013, 1015, 1017}},
            {{57, 63, 68, 70}, {1019, 1018, 1016, 1014}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1024, -31}, 0},
    },
    /* node 23: type 1, parent 22, next sibling 24, first child -1, next root -1 */
    .node23 = {
        .header = {
            .type = 1,
            .vertex_count = 5, .normal_base = 1059, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 4,
            .prim_count = {[4] = 10, [5] = 1},
            .bbox = {
                {-433, -1329, -265, 0}, {1096, 467, 1429, 0}, {-444, -1329, 444, 0},
                {465, -1329, -265, 0}, {413, -1329, 1544, 0}, {-444, 467, 444, 0},
            },
        },
        .vertices = {
            {1081, -325, 609, 0}, {561, -593, 1430, 0}, {1096, -1168, 548, 0},
            {253, -1246, 1326, 0}, {907, -1330, 1142, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 3}, {
            {-805, -2861, -2819, 0}, {-2157, -2963, -1830, 0}, {-1487, -3285, -1942, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 5}, {
            {3650, 1724, 692, 0}, {754, 1780, 3611, 0}, {4054, 114, -577, 0}, {-926, -194, 3985, 0},
            {3034, -157, 2747, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5708, 5), BAG2_COPY_IN(5702, 6), BAG2_COPY_IN(5710, 7),
            BAG2_COPY_IN(5688, 8),
        },
        .prims04 = {
            {{0, 3, 5, 8}, {1060, 1045, 1033}, {0, 0}, {{205, 171}, {205, 167}, {203, 165}}, 0x00, 7},
            {{0, 7, 6, 0}, {1055, 1053, 1062}, {0, 0}, {{240, 200}, {240, 200}, {240, 200}}, 0x00, 7},
            {{0, 0, 2, 4}, {1062, 1064, 1066}, {0, 0}, {{240, 200}, {240, 201}, {240, 201}}, 0x00, 7},
            {{0, 0, 1, 7}, {1062, 1063, 1055}, {0, 0}, {{240, 200}, {240, 201}, {240, 200}}, 0x00, 7},
            {{0, 1, 8, 7}, {1063, 1033, 1055}, {0, 0}, {{240, 201}, {239, 200}, {240, 200}}, 0x00, 7},
            {{0, 2, 0, 6}, {1064, 1062, 1053}, {0, 0}, {{240, 201}, {240, 200}, {240, 200}}, 0x00, 7},
            {{0, 4, 3, 1}, {1066, 1065, 1063}, {0, 0}, {{240, 201}, {240, 201}, {240, 201}}, 0x00, 7},
            {{0, 4, 1, 0}, {1066, 1063, 1062}, {0, 0}, {{240, 201}, {240, 201}, {240, 200}}, 0x00, 7},
            {{0, 6, 5, 2}, {1053, 1045, 1059}, {0, 0}, {{206, 165}, {205, 167}, {208, 170}}, 0x00, 7},
            {{0, 8, 1, 3}, {1033, 1063, 1065}, {0, 0}, {{239, 200}, {240, 201}, {240, 201}}, 0x00, 7},
        },
        .prims05 = {
            {{4, 2, 5, 3}, {1060, 1045, 1059, 1061}, {{205, 171}, {205, 167}, {208, 170}, {207, 171}}, 0x00, 7, {0, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1089, 1636, 3673}, 0},
    },
    /* node 24: type 1, parent 22, next sibling 25, first child -1, next root -1 */
    .node24 = {
        .header = {
            .type = 1,
            .vertex_count = 5, .normal_base = 1067, .group_count_a = 2, .group_count_b = 0, .copy_out_count = 0, .copy_in_count = 4,
            .prim_count = {[4] = 10, [5] = 1},
            .bbox = {
                {-433, -1329, -1429, 0}, {1096, 467, 265, 0}, {-444, -1329, -444, 0},
                {413, -1329, -1544, 0}, {465, -1329, 265, 0}, {-444, 467, -444, 0},
            },
        },
        .vertices = {
            {1081, -325, -609, 0}, {561, -593, -1430, 0}, {1096, -1168, -548, 0},
            {253, -1246, -1326, 0}, {907, -1330, -1142, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 3}, {
            {-805, -2861, 2819, 0}, {-2157, -2963, 1830, 0}, {-1487, -3285, 1942, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 5}, {
            {3650, 1724, -692, 0}, {754, 1780, -3611, 0}, {4054, 114, 577, 0},
            {-926, -194, -3985, 0}, {3034, -157, -2747, 0},
        } },
        .copy_in = {
            BAG2_COPY_IN(5707, 5), BAG2_COPY_IN(5694, 6), BAG2_COPY_IN(5709, 7),
            BAG2_COPY_IN(5693, 8),
        },
        .prims04 = {
            {{0, 8, 5, 3}, {1037, 1044, 1068}, {0, 0}, {{203, 165}, {205, 167}, {205, 171}}, 0x00, 7},
            {{0, 0, 6, 7}, {1070, 1051, 1054}, {0, 0}, {{240, 200}, {240, 200}, {240, 200}}, 0x00, 7},
            {{0, 4, 2, 0}, {1074, 1072, 1070}, {0, 0}, {{240, 201}, {240, 201}, {240, 200}}, 0x00, 7},
            {{0, 7, 1, 0}, {1054, 1071, 1070}, {0, 0}, {{240, 200}, {240, 201}, {240, 200}}, 0x00, 7},
            {{0, 7, 8, 1}, {1054, 1037, 1071}, {0, 0}, {{240, 200}, {239, 200}, {240, 201}}, 0x00, 7},
            {{0, 6, 0, 2}, {1051, 1070, 1072}, {0, 0}, {{240, 200}, {240, 200}, {240, 201}}, 0x00, 7},
            {{0, 1, 3, 4}, {1071, 1073, 1074}, {0, 0}, {{240, 201}, {240, 201}, {240, 201}}, 0x00, 7},
            {{0, 0, 1, 4}, {1070, 1071, 1074}, {0, 0}, {{240, 200}, {240, 201}, {240, 201}}, 0x00, 7},
            {{0, 2, 5, 6}, {1067, 1044, 1051}, {0, 0}, {{208, 170}, {205, 167}, {206, 165}}, 0x00, 7},
            {{0, 3, 1, 8}, {1073, 1071, 1037}, {0, 0}, {{240, 201}, {240, 201}, {239, 200}}, 0x00, 7},
        },
        .prims05 = {
            {{4, 3, 5, 2}, {1067, 1044, 1068, 1069}, {{208, 170}, {205, 167}, {205, 171}, {207, 171}}, 0x00, 7, {0, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1089, 1636, 3673}, 0},
    },
    /* node 25: type 1, parent 22, next sibling -1, first child 26, next root -1 */
    .node25 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 1075, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 11,
            .prim_count = {[4] = 21},
            .bbox = {
                {0, -4544, -2515, 0}, {3175, 2014, 2168, 0}, {0, -4544, -2515, 0},
                {3175, -4544, -2515, 0}, {0, -4544, 2168, 0}, {0, 2014, -2515, 0},
            },
        },
        .vertices = {
            {2216, -1489, 2141, 0}, {1846, -183, 2169, 0}, {1835, 1639, 15, 0},
            {1153, 1560, -592, 0}, {2727, -452, -1391, 0}, {1341, 2015, 581, 0},
            {3175, -1412, 74, 0}, {2066, 864, -1194, 0}, {1641, 1142, 1539, 0},
            {2569, -1954, 1476, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 6}, {
            {711, -1465, 3758, 0}, {-410, 614, 4029, 0}, {2003, 3468, -858, 0},
            {1502, 3679, 993, 0}, {914, 2689, 2951, 0}, {2663, -1449, 2755, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {3181, 832, -2443, 0}, {4051, -353, 493, 0}, {2663, -1449, 2755, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 5}, {
            {2003, 3468, -858, 0}, {988, 3408, -2045, 0}, {3181, 832, -2443, 0},
            {1502, 3679, 993, 0}, {1338, 2497, -2959, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 2308), BAG2_COPY_OUT(5, 2310), BAG2_COPY_OUT(7, 2312),
            BAG2_COPY_OUT(2, 2307), BAG2_COPY_OUT(8, 2313), BAG2_COPY_OUT(1, 2305),
            BAG2_COPY_OUT(0, 2304), BAG2_COPY_OUT(9, 2314), BAG2_COPY_OUT(6, 2311),
            BAG2_COPY_OUT(4, 2309),
        },
        .copy_in = {
            BAG2_COPY_IN(5714, 10), BAG2_COPY_IN(5380, 11), BAG2_COPY_IN(5698, 12),
            BAG2_COPY_IN(2053, 13), BAG2_COPY_IN(5687, 14), BAG2_COPY_IN(5379, 15),
            BAG2_COPY_IN(5378, 16), BAG2_COPY_IN(5713, 17), BAG2_COPY_IN(5376, 18),
            BAG2_COPY_IN(2051, 19), BAG2_COPY_IN(5377, 20),
        },
        .prims04 = {
            {{0, 1, 13, 8}, {1076, 1057, 1079}, {0, 0}, {{170, 74}, {157, 66}, {168, 65}}, 0x00, 4},
            {{0, 16, 9, 11}, {899, 1080, 910}, {0, 0}, {{164, 91}, {177, 86}, {176, 97}}, 0x00, 4},
            {{0, 6, 20, 11}, {1082, 909, 910}, {0, 0}, {{131, 37}, {115, 66}, {140, 62}}, 0x00, 4},
            {{0, 12, 15, 20}, {1027, 904, 909}, {0, 0}, {{14, 74}, {35, 44}, {35, 73}}, 0x00, 4},
            {{0, 13, 1, 10}, {1057, 1076, 1058}, {0, 0}, {{157, 66}, {170, 74}, {152, 77}}, 0x00, 4},
            {{0, 14, 19, 17}, {1022, 1056, 1056}, {0, 0}, {{34, 43}, {62, 15}, {64, 44}}, 0x00, 4},
            {{0, 3, 7, 2}, {1085, 1088, 1084}, {0, 0}, {{48, 3}, {34, 12}, {38, 2}}, 0x00, 4},
            {{0, 16, 10, 1}, {899, 1058, 1076}, {0, 0}, {{164, 91}, {152, 77}, {170, 74}}, 0x00, 4},
            {{0, 14, 7, 19}, {1022, 1088, 1056}, {0, 0}, {{34, 43}, {34, 12}, {62, 15}}, 0x00, 4},
            {{0, 4, 20, 6}, {1081, 909, 1082}, {0, 0}, {{117, 26}, {115, 66}, {131, 37}}, 0x00, 4},
            {{0, 11, 9, 6}, {910, 1083, 1082}, {0, 0}, {{140, 62}, {145, 43}, {131, 37}}, 0x00, 4},
            {{0, 2, 8, 5}, {1077, 1079, 1078}, {0, 0}, {{170, 61}, {168, 65}, {165, 59}}, 0x00, 4},
            {{0, 5, 3, 2}, {1087, 1085, 1084}, {0, 0}, {{45, 0}, {48, 3}, {38, 2}}, 0x00, 4},
            {{0, 9, 16, 0}, {1080, 899, 1075}, {0, 0}, {{177, 86}, {164, 91}, {173, 82}}, 0x00, 4},
            {{0, 19, 7, 3}, {1056, 1088, 1085}, {0, 0}, {{62, 15}, {34, 12}, {48, 3}}, 0x00, 4},
            {{0, 5, 8, 13}, {1078, 1079, 1057}, {0, 0}, {{165, 59}, {168, 65}, {157, 66}}, 0x00, 4},
            {{0, 20, 14, 12}, {909, 1022, 1027}, {0, 0}, {{14, 74}, {35, 44}, {35, 73}}, 0x00, 4},
            {{0, 16, 18, 10}, {899, 898, 1058}, {0, 0}, {{164, 91}, {154, 91}, {152, 77}}, 0x00, 4},
            {{0, 14, 20, 4}, {1022, 909, 1086}, {0, 0}, {{34, 43}, {20, 74}, {25, 29}}, 0x00, 4},
            {{0, 0, 16, 1}, {1075, 899, 1076}, {0, 0}, {{173, 82}, {164, 91}, {170, 74}}, 0x00, 4},
            {{0, 14, 4, 7}, {1022, 1086, 1088}, {0, 0}, {{34, 43}, {25, 29}, {34, 12}}, 0x00, 4},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 3857, -326}, 0},
    },
    /* node 26: type 1, parent 25, next sibling -1, first child -1, next root -1 */
    .node26 = {
        .header = {
            .type = 1,
            .vertex_count = 10, .normal_base = 1089, .group_count_a = 3, .group_count_b = 0, .copy_out_count = 10, .copy_in_count = 11,
            .prim_count = {[4] = 21},
            .bbox = {
                {0, -4544, -2168, 0}, {3175, 2014, 2515, 0}, {0, -4544, 2515, 0},
                {0, -4544, -2168, 0}, {3175, -4544, 2515, 0}, {0, 2014, 2515, 0},
            },
        },
        .vertices = {
            {2216, -1489, -2141, 0}, {1846, -183, -2169, 0}, {1835, 1639, -15, 0},
            {1153, 1560, 592, 0}, {2727, -452, 1391, 0}, {1341, 2015, -581, 0},
            {3175, -1412, -74, 0}, {2066, 864, 1194, 0}, {1641, 1142, -1539, 0},
            {2569, -1954, -1476, 0},
        },
        .group0 = { {{127, 127, 127, 0}, 6}, {
            {711, -1465, -3758, 0}, {-410, 614, -4029, 0}, {2003, 3468, 858, 0},
            {1502, 3679, -993, 0}, {914, 2689, -2951, 0}, {2663, -1449, -2755, 0},
        } },
        .group1 = { {{127, 127, 127, 0}, 3}, {
            {3181, 832, 2443, 0}, {4051, -353, -493, 0}, {2663, -1449, -2755, 0},
        } },
        .group2 = { {{127, 127, 127, 0}, 5}, {
            {2003, 3468, 858, 0}, {988, 3408, 2045, 0}, {3181, 832, 2443, 0}, {1502, 3679, -993, 0},
            {1338, 2497, 2959, 0},
        } },
        .copy_out = {
            BAG2_COPY_OUT(3, 2564), BAG2_COPY_OUT(5, 2566), BAG2_COPY_OUT(7, 2568),
            BAG2_COPY_OUT(2, 2563), BAG2_COPY_OUT(8, 2569), BAG2_COPY_OUT(1, 2561),
            BAG2_COPY_OUT(0, 2560), BAG2_COPY_OUT(9, 2570), BAG2_COPY_OUT(6, 2567),
            BAG2_COPY_OUT(4, 2565),
        },
        .copy_in = {
            BAG2_COPY_IN(5714, 10), BAG2_COPY_IN(5386, 11), BAG2_COPY_IN(5685, 12),
            BAG2_COPY_IN(2049, 13), BAG2_COPY_IN(5700, 14), BAG2_COPY_IN(5385, 15),
            BAG2_COPY_IN(5384, 16), BAG2_COPY_IN(5713, 17), BAG2_COPY_IN(5382, 18),
            BAG2_COPY_IN(2052, 19), BAG2_COPY_IN(5383, 20),
        },
        .prims04 = {
            {{0, 8, 13, 1}, {1093, 1057, 1090}, {0, 0}, {{168, 65}, {157, 66}, {170, 74}}, 0x00, 4},
            {{0, 11, 9, 16}, {912, 1094, 901}, {0, 0}, {{176, 97}, {177, 86}, {164, 91}}, 0x00, 4},
            {{0, 11, 20, 6}, {912, 911, 1096}, {0, 0}, {{139, 65}, {115, 67}, {131, 38}}, 0x00, 4},
            {{0, 20, 15, 12}, {911, 907, 1021}, {0, 0}, {{93, 73}, {93, 43}, {93, 43}}, 0x00, 4},
            {{0, 10, 1, 13}, {1058, 1090, 1057}, {0, 0}, {{152, 77}, {170, 74}, {157, 66}}, 0x00, 4},
            {{0, 17, 19, 14}, {1056, 1056, 1029}, {0, 0}, {{63, 44}, {65, 15}, {91, 44}}, 0x00, 4},
            {{0, 2, 7, 3}, {1098, 1102, 1099}, {0, 0}, {{90, 1}, {93, 12}, {80, 3}}, 0x00, 4},
            {{0, 1, 10, 16}, {1090, 1058, 901}, {0, 0}, {{170, 74}, {152, 77}, {164, 91}}, 0x00, 4},
            {{0, 19, 7, 14}, {1056, 1102, 1029}, {0, 0}, {{65, 15}, {93, 12}, {91, 44}}, 0x00, 4},
            {{0, 6, 20, 4}, {1096, 911, 1095}, {0, 0}, {{131, 38}, {115, 67}, {118, 26}}, 0x00, 4},
            {{0, 6, 9, 11}, {1096, 1097, 912}, {0, 0}, {{131, 38}, {144, 45}, {139, 65}}, 0x00, 4},
            {{0, 5, 8, 2}, {1092, 1093, 1091}, {0, 0}, {{165, 59}, {168, 65}, {170, 61}}, 0x00, 4},
            {{0, 2, 3, 5}, {1098, 1099, 1101}, {0, 0}, {{90, 1}, {80, 3}, {82, 0}}, 0x00, 4},
            {{0, 0, 16, 9}, {1089, 901, 1094}, {0, 0}, {{173, 82}, {164, 91}, {177, 86}}, 0x00, 4},
            {{0, 3, 7, 19}, {1099, 1102, 1056}, {0, 0}, {{80, 3}, {93, 12}, {65, 15}}, 0x00, 4},
            {{0, 13, 8, 5}, {1057, 1093, 1092}, {0, 0}, {{157, 66}, {168, 65}, {165, 59}}, 0x00, 4},
            {{0, 12, 14, 20}, {1021, 1029, 911}, {0, 0}, {{93, 73}, {93, 43}, {107, 75}}, 0x00, 4},
            {{0, 10, 18, 16}, {1058, 898, 901}, {0, 0}, {{152, 77}, {154, 91}, {164, 91}}, 0x00, 4},
            {{0, 4, 20, 14}, {1100, 911, 1029}, {0, 0}, {{102, 29}, {107, 74}, {93, 43}}, 0x00, 4},
            {{0, 1, 16, 0}, {1090, 901, 1089}, {0, 0}, {{170, 74}, {164, 91}, {173, 82}}, 0x00, 4},
            {{0, 7, 4, 14}, {1102, 1100, 1029}, {0, 0}, {{93, 12}, {102, 29}, {93, 43}}, 0x00, 4},
        },
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {0, 0, 0}, 0},
    },
    /* node 27: type 4, parent -1, next sibling -1, first child 28, next root -1 */
    .node27 = {
        .header = { .type = 4, .vertex_count = 15, .tri_count = 16, .quad_count = 5,
            .bbox = {{-3614, -2114, -3122, 0}, {3614, 3357, 2330, 0}, {-3614, -2114, -3122, 0}, {3614, -2114, -3122, 0}, {-3614, -2114, 2330, 0}, {-3614, 3357, -3122, 0}} },
        .vertices = {
            {-2316, 3358, -1552, 0}, {-2316, 1234, 2331, 0}, {2316, 3358, -1552, 0},
            {2316, 1234, 2331, 0}, {-3614, 1622, -2685, 0}, {-3614, -612, 2207, 0},
            {3614, 1622, -2685, 0}, {3614, -612, 2207, 0}, {0, -1866, 1808, 0},
            {0, -2114, -2347, 0}, {0, 3149, 775, 0}, {1496, -549, -3123, 0},
            {-1496, -549, -3123, 0}, {-2743, -1712, -623, 0}, {2743, -1712, -623, 0},
        },
        .tris = {
            {{0, 14, 7, 6}, {127, 127, 127, 0}}, {{0, 12, 9, 11}, {127, 127, 127, 0}},
            {{0, 13, 12, 4}, {127, 127, 127, 0}}, {{0, 7, 8, 5}, {127, 127, 127, 0}},
            {{0, 10, 3, 1}, {127, 127, 127, 0}}, {{0, 10, 0, 2}, {127, 127, 127, 0}},
            {{0, 2, 3, 10}, {127, 127, 127, 0}}, {{0, 1, 0, 10}, {127, 127, 127, 0}},
            {{0, 14, 11, 9}, {127, 127, 127, 0}}, {{0, 13, 5, 8}, {127, 127, 127, 0}},
            {{0, 6, 11, 14}, {127, 127, 127, 0}}, {{0, 8, 7, 14}, {127, 127, 127, 0}},
            {{0, 9, 8, 14}, {127, 127, 127, 0}}, {{0, 4, 5, 13}, {127, 127, 127, 0}},
            {{0, 9, 12, 13}, {127, 127, 127, 0}}, {{0, 13, 8, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 0, 4, 6}, {127, 127, 127, 0}}, {{1, 3, 7, 5}, {127, 127, 127, 0}},
            {{3, 2, 6, 7}, {127, 127, 127, 0}}, {{1, 5, 4, 0}, {127, 127, 127, 0}},
            {{11, 6, 4, 12}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 23202, -422}, 0},
    },
    /* node 28: type 4, parent 27, next sibling 29, first child 33, next root -1 */
    .node28 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{-2781, -1670, -2189, 0}, {2781, 2103, 2240, 0}, {-2781, -1670, -2189, 0}, {2781, -1670, -2189, 0}, {-2781, -1670, 2240, 0}, {-2781, 2103, -2189, 0}} },
        .vertices = {
            {-2316, 316, -2189, 0}, {-2316, -1671, 1500, 0}, {2316, 316, -2189, 0},
            {2316, -1671, 1500, 0}, {-2782, 1153, -2026, 0}, {-2782, 574, 2240, 0},
            {2782, 574, 2240, 0}, {2782, 1153, -2026, 0}, {0, 2104, -127, 0}, {0, -1625, -910, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 3097, 858}, 0},
    },
    /* node 29: type 4, parent 27, next sibling 30, first child 32, next root -1 */
    .node29 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1129, -7722, -2374, 0}, {3298, 1134, 2131, 0}, {-1236, -7722, -2335, 0}, {3187, -7722, -2444, 0}, {-1126, -7722, 2156, 0}, {-1236, 1134, -2335, 0}} },
        .vertices = {
            {1923, 94, -2374, 0}, {-459, 1134, -119, 0}, {3298, -6682, 2044, 0},
            {2425, 664, 2069, 0}, {-1129, -6682, 2044, 0}, {-1065, -838, 2132, 0},
            {-605, -7723, -2262, 0}, {-676, -1408, -2349, 0}, {2608, -7723, -2262, 0},
        },
        .tris = {
            {{0, 3, 5, 1}, {127, 127, 127, 0}}, {{0, 0, 3, 1}, {127, 127, 127, 0}},
            {{0, 5, 7, 1}, {127, 127, 127, 0}}, {{0, 7, 0, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 3, 0, 8}, {127, 127, 127, 0}}, {{5, 3, 2, 4}, {127, 127, 127, 0}},
            {{4, 6, 7, 5}, {127, 127, 127, 0}}, {{7, 6, 8, 0}, {127, 127, 127, 0}},
            {{6, 4, 2, 8}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1196, -1178, -384}, 0},
    },
    /* node 30: type 4, parent 27, next sibling -1, first child 31, next root -1 */
    .node30 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1129, -7722, -2131, 0}, {3298, 1134, 2374, 0}, {-1236, -7722, 2335, 0}, {-1126, -7722, -2156, 0}, {3187, -7722, 2444, 0}, {-1236, 1134, 2335, 0}} },
        .vertices = {
            {1923, 94, 2374, 0}, {-459, 1134, 119, 0}, {3298, -6682, -2044, 0},
            {2425, 664, -2069, 0}, {-1129, -6682, -2044, 0}, {-1065, -838, -2132, 0},
            {-605, -7723, 2262, 0}, {-676, -1408, 2349, 0}, {2608, -7723, 2262, 0},
        },
        .tris = {
            {{0, 1, 5, 3}, {127, 127, 127, 0}}, {{0, 1, 3, 0}, {127, 127, 127, 0}},
            {{0, 1, 7, 5}, {127, 127, 127, 0}}, {{0, 1, 0, 7}, {127, 127, 127, 0}},
        },
        .quads = {
            {{2, 8, 0, 3}, {127, 127, 127, 0}}, {{5, 4, 2, 3}, {127, 127, 127, 0}},
            {{4, 5, 7, 6}, {127, 127, 127, 0}}, {{7, 0, 8, 6}, {127, 127, 127, 0}},
            {{8, 2, 4, 6}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1196, -1178, -384}, 0},
    },
    /* node 31: type 4, parent 30, next sibling -1, first child -1, next root -1 */
    .node31 = {
        .header = { .type = 4, .vertex_count = 16, .tri_count = 10, .quad_count = 9,
            .bbox = {{-2644, -14527, -4948, 0}, {4198, 777, 6022, 0}, {-2644, -14527, -4948, 0}, {4198, -14527, -4948, 0}, {-2644, -14527, 6022, 0}, {-2644, 777, -4948, 0}} },
        .vertices = {
            {-1405, -14528, -4948, 0}, {1826, -263, 2291, 0}, {2326, -10651, 2749, 0},
            {-1386, -263, 2291, 0}, {-1549, -10651, 2749, 0}, {-1911, 778, -2014, 0},
            {2516, 778, -2014, 0}, {-2060, -14528, 2447, 0}, {3467, -14528, 2447, 0},
            {1957, -11711, 5501, 0}, {2284, -14528, 6023, 0}, {-1032, -14528, 6023, 0},
            {-706, -11711, 5501, 0}, {2364, -14528, -4948, 0}, {4199, -11649, -908, 0},
            {-2644, -11649, -908, 0},
        },
        .tris = {
            {{0, 14, 2, 1}, {127, 127, 127, 0}}, {{0, 15, 0, 5}, {127, 127, 127, 0}},
            {{0, 0, 15, 4}, {127, 127, 127, 0}}, {{0, 13, 8, 2}, {127, 127, 127, 0}},
            {{0, 6, 13, 14}, {127, 127, 127, 0}}, {{0, 1, 6, 14}, {127, 127, 127, 0}},
            {{0, 2, 14, 13}, {127, 127, 127, 0}}, {{0, 4, 7, 0}, {127, 127, 127, 0}},
            {{0, 3, 4, 15}, {127, 127, 127, 0}}, {{0, 15, 5, 3}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 2, 8, 10}, {127, 127, 127, 0}}, {{3, 1, 2, 4}, {127, 127, 127, 0}},
            {{9, 10, 11, 12}, {127, 127, 127, 0}}, {{12, 11, 7, 4}, {127, 127, 127, 0}},
            {{10, 8, 7, 11}, {127, 127, 127, 0}}, {{0, 13, 6, 5}, {127, 127, 127, 0}},
            {{0, 7, 8, 13}, {127, 127, 127, 0}}, {{9, 12, 4, 2}, {127, 127, 127, 0}},
            {{3, 5, 6, 1}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {782, -7460, -30}, 0},
    },
    /* node 32: type 4, parent 29, next sibling -1, first child -1, next root -1 */
    .node32 = {
        .header = { .type = 4, .vertex_count = 16, .tri_count = 10, .quad_count = 9,
            .bbox = {{-2644, -14527, -6022, 0}, {4198, 777, 4948, 0}, {-2644, -14527, -6022, 0}, {4198, -14527, -6022, 0}, {-2644, -14527, 4948, 0}, {-2644, 777, -6022, 0}} },
        .vertices = {
            {-1405, -14528, 4948, 0}, {1826, -263, -2291, 0}, {2326, -10651, -2749, 0},
            {-1386, -263, -2291, 0}, {-1549, -10651, -2749, 0}, {-1911, 778, 2014, 0},
            {2516, 778, 2014, 0}, {-2060, -14528, -2447, 0}, {3467, -14528, -2447, 0},
            {1957, -11711, -5501, 0}, {2284, -14528, -6023, 0}, {-1032, -14528, -6023, 0},
            {-706, -11711, -5501, 0}, {2364, -14528, 4948, 0}, {4199, -11649, 908, 0},
            {-2644, -11649, 908, 0},
        },
        .tris = {
            {{0, 1, 2, 14}, {127, 127, 127, 0}}, {{0, 5, 0, 15}, {127, 127, 127, 0}},
            {{0, 4, 15, 0}, {127, 127, 127, 0}}, {{0, 2, 8, 13}, {127, 127, 127, 0}},
            {{0, 14, 13, 6}, {127, 127, 127, 0}}, {{0, 14, 6, 1}, {127, 127, 127, 0}},
            {{0, 13, 14, 2}, {127, 127, 127, 0}}, {{0, 0, 7, 4}, {127, 127, 127, 0}},
            {{0, 15, 4, 3}, {127, 127, 127, 0}}, {{0, 3, 5, 15}, {127, 127, 127, 0}},
        },
        .quads = {
            {{9, 10, 8, 2}, {127, 127, 127, 0}}, {{3, 4, 2, 1}, {127, 127, 127, 0}},
            {{12, 11, 10, 9}, {127, 127, 127, 0}}, {{12, 4, 7, 11}, {127, 127, 127, 0}},
            {{10, 11, 7, 8}, {127, 127, 127, 0}}, {{0, 5, 6, 13}, {127, 127, 127, 0}},
            {{0, 13, 8, 7}, {127, 127, 127, 0}}, {{9, 2, 4, 12}, {127, 127, 127, 0}},
            {{3, 1, 6, 5}, {127, 127, 127, 0}},
        },
        .transform = {{0, -4096, 0}, 0, {4096, 4096, 4096}, 0, {782, -7460, 30}, 0},
    },
    /* node 33: type 4, parent 28, next sibling -1, first child 34, next root -1 */
    .node33 = {
        .header = { .type = 4, .vertex_count = 14, .tri_count = 8, .quad_count = 8,
            .bbox = {{-3204, -925, -2627, 0}, {3204, 5678, 2341, 0}, {-3204, -925, -2627, 0}, {3204, -925, -2627, 0}, {-3204, -925, 2341, 0}, {-3204, 5678, -2627, 0}} },
        .vertices = {
            {-3079, 4865, -1925, 0}, {-3079, 4148, 1559, 0}, {3079, 4865, -1925, 0},
            {3079, 4148, 1559, 0}, {-3205, 1910, 2342, 0}, {-3205, 3068, -2628, 0},
            {3205, 3068, -2628, 0}, {3205, 1910, 2342, 0}, {0, 5678, -722, 0},
            {-2649, 81, -2008, 0}, {-2649, -498, 2286, 0}, {2649, -498, 2286, 0},
            {2649, 81, -2008, 0}, {0, -925, -27, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 1182, -101}, 0},
    },
    /* node 34: type 4, parent 33, next sibling 35, first child 40, next root -1 */
    .node34 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1276, -5820, -1365, 0}, {1839, 1282, 1365, 0}, {-1276, -5820, 0, 0}, {434, -5820, -1550, 0}, {128, -5820, 1550, 0}, {-1276, 1282, 0, 0}} },
        .vertices = {
            {281, 391, -1365, 0}, {281, 1282, 0, 0}, {-940, -5821, 0, 0}, {-1277, 391, 0, 0},
            {281, -5821, 1139, 0}, {281, 391, 1365, 0}, {1503, -5821, 0, 0}, {1840, 391, 0, 0},
            {281, -5821, -1139, 0},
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
        .transform = {{0, -2048, 0}, 0, {4096, 4096, 4096}, 0, {-3161, 4053, -657}, 0},
    },
    /* node 35: type 4, parent 33, next sibling 36, first child 39, next root -1 */
    .node35 = {
        .header = { .type = 4, .vertex_count = 9, .tri_count = 4, .quad_count = 5,
            .bbox = {{-1276, -5820, -1365, 0}, {1839, 1282, 1365, 0}, {-1276, -5820, 0, 0}, {128, -5820, -1550, 0}, {434, -5820, 1550, 0}, {-1276, 1282, 0, 0}} },
        .vertices = {
            {281, 391, 1365, 0}, {281, 1282, 0, 0}, {-940, -5821, 0, 0}, {-1277, 391, 0, 0},
            {281, -5821, -1139, 0}, {281, 391, -1365, 0}, {1503, -5821, 0, 0}, {1840, 391, 0, 0},
            {281, -5821, 1139, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {3161, 4053, -657}, 0},
    },
    /* node 36: type 4, parent 33, next sibling -1, first child 37, next root -1 */
    .node36 = {
        .header = { .type = 4, .vertex_count = 24, .tri_count = 26, .quad_count = 9,
            .bbox = {{-2513, -1393, -2416, 0}, {2513, 7736, 3537, 0}, {-3411, -1393, -1323, 0}, {820, -1393, -3199, 0}, {-844, -1393, 4469, 0}, {-3411, 7736, -1323, 0}} },
        .vertices = {
            {-1302, 929, 868, 0}, {-2250, 6050, 139, 0}, {1302, 929, 868, 0}, {2250, 6050, 139, 0},
            {0, 7737, 159, 0}, {0, 201, 1455, 0}, {-2514, 3490, 620, 0}, {2514, 3490, 620, 0},
            {0, 6050, -2237, 0}, {0, 227, 2551, 0}, {1125, 6050, 3035, 0}, {1257, 3326, 3538, 0},
            {-1125, 6050, 3035, 0}, {-1257, 3326, 3538, 0}, {-735, 1373, -963, 0},
            {-945, 3658, -2417, 0}, {945, 3658, -2417, 0}, {735, 1373, -963, 0},
            {-671, -441, -760, 0}, {671, -441, -760, 0}, {0, -943, 1301, 0}, {1343, -658, 370, 0},
            {-1343, -658, 370, 0}, {0, -1394, -12, 0},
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
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {0, 5739, -457}, 0},
    },
    /* node 37: type 4, parent 36, next sibling 38, first child -1, next root -1 */
    .node37 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{36, -12564, -4523, 0}, {6374, 16, 8, 0}, {-817, -12564, -1917, 0}, {5544, -12564, -4737, 0}, {489, -12564, 1031, 0}, {-817, 16, -1917, 0}} },
        .vertices = {
            {5953, -12564, -3655, 0}, {36, 17, 9, 0}, {6375, -5688, -2864, 0},
            {3666, -1882, -1700, 0}, {5063, -6696, -4524, 0}, {2201, -2459, -3201, 0},
            {3763, -8149, -2852, 0}, {1110, -3593, -1700, 0}, {5479, -7317, -1180, 0},
            {2575, -3016, -200, 0},
        },
        .tris = {
            {{0, 0, 2, 4}, {127, 127, 127, 0}}, {{0, 1, 5, 3}, {127, 127, 127, 0}},
            {{0, 0, 4, 6}, {127, 127, 127, 0}}, {{0, 1, 7, 5}, {127, 127, 127, 0}},
            {{0, 0, 6, 8}, {127, 127, 127, 0}}, {{0, 1, 9, 7}, {127, 127, 127, 0}},
            {{0, 0, 8, 2}, {127, 127, 127, 0}}, {{0, 1, 3, 9}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 5, 4, 2}, {127, 127, 127, 0}}, {{5, 7, 6, 4}, {127, 127, 127, 0}},
            {{9, 8, 6, 7}, {127, 127, 127, 0}}, {{3, 2, 8, 9}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {1178, 1753, -1292}, 0},
    },
    /* node 38: type 4, parent 36, next sibling -1, first child -1, next root -1 */
    .node38 = {
        .header = { .type = 4, .vertex_count = 10, .tri_count = 8, .quad_count = 4,
            .bbox = {{36, -12564, -8, 0}, {6374, 16, 4523, 0}, {-817, -12564, 1917, 0}, {489, -12564, -1031, 0}, {5544, -12564, 4737, 0}, {-817, 16, 1917, 0}} },
        .vertices = {
            {5953, -12564, 3655, 0}, {36, 17, -9, 0}, {6375, -5688, 2864, 0},
            {3666, -1882, 1700, 0}, {5063, -6696, 4524, 0}, {2201, -2459, 3201, 0},
            {3763, -8149, 2852, 0}, {1110, -3593, 1700, 0}, {5479, -7317, 1180, 0},
            {2575, -3016, 200, 0},
        },
        .tris = {
            {{0, 4, 2, 0}, {127, 127, 127, 0}}, {{0, 3, 5, 1}, {127, 127, 127, 0}},
            {{0, 6, 4, 0}, {127, 127, 127, 0}}, {{0, 5, 7, 1}, {127, 127, 127, 0}},
            {{0, 8, 6, 0}, {127, 127, 127, 0}}, {{0, 7, 9, 1}, {127, 127, 127, 0}},
            {{0, 2, 8, 0}, {127, 127, 127, 0}}, {{0, 9, 3, 1}, {127, 127, 127, 0}},
        },
        .quads = {
            {{3, 2, 4, 5}, {127, 127, 127, 0}}, {{5, 4, 6, 7}, {127, 127, 127, 0}},
            {{9, 7, 6, 8}, {127, 127, 127, 0}}, {{3, 9, 8, 2}, {127, 127, 127, 0}},
        },
        .transform = {{0, 2048, 0}, 0, {4096, 4096, 4096}, 0, {-1178, 1753, -1292}, 0},
    },
    /* node 39: type 4, parent 35, next sibling -1, first child -1, next root -1 */
    .node39 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 0, .quad_count = 6,
            .bbox = {{-1943, -10842, -2078, 0}, {1943, 13, 2078, 0}, {-2075, -10842, -101, 0}, {0, -10842, -2078, 0}, {0, -10842, 2078, 0}, {-2075, 13, -101, 0}} },
        .vertices = {
            {0, -10842, -2078, 0}, {0, 14, -1139, 0}, {-1222, 14, 0, 0}, {-1944, -10842, 0, 0},
            {0, 14, 1139, 0}, {0, -10842, 2078, 0}, {1222, 14, 0, 0}, {1944, -10842, 0, 0},
        },
        .quads = {
            {{6, 1, 0, 7}, {127, 127, 127, 0}}, {{2, 4, 5, 3}, {127, 127, 127, 0}},
            {{4, 2, 1, 6}, {127, 127, 127, 0}}, {{2, 3, 0, 1}, {127, 127, 127, 0}},
            {{6, 7, 5, 4}, {127, 127, 127, 0}}, {{5, 7, 0, 3}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {281, -5835, 0}, 0},
    },
    /* node 40: type 4, parent 34, next sibling -1, first child -1, next root -1 */
    .node40 = {
        .header = { .type = 4, .vertex_count = 8, .tri_count = 0, .quad_count = 6,
            .bbox = {{-1943, -10842, -2078, 0}, {1943, 13, 2078, 0}, {-2075, -10842, 101, 0}, {0, -10842, -2078, 0}, {0, -10842, 2078, 0}, {-2075, 13, 101, 0}} },
        .vertices = {
            {0, -10842, 2078, 0}, {0, 14, 1139, 0}, {-1222, 14, 0, 0}, {-1944, -10842, 0, 0},
            {0, 14, -1139, 0}, {0, -10842, -2078, 0}, {1222, 14, 0, 0}, {1944, -10842, 0, 0},
        },
        .quads = {
            {{6, 7, 0, 1}, {127, 127, 127, 0}}, {{2, 3, 5, 4}, {127, 127, 127, 0}},
            {{4, 6, 1, 2}, {127, 127, 127, 0}}, {{2, 1, 0, 3}, {127, 127, 127, 0}},
            {{6, 4, 5, 7}, {127, 127, 127, 0}}, {{5, 3, 0, 7}, {127, 127, 127, 0}},
        },
        .transform = {{0, 0, 0}, 0, {4096, 4096, 4096}, 0, {281, -5835, 0}, 0},
    },
};
