/* bag2_assets.h: C layouts of the Bust a Groove 2 character asset formats.
 *
 * Used by the editable asset sources in decomp/pinky/assets/ (and later ports). Each asset file
 * defines const objects whose bytes ARE the asset; tools/c_assets.py compiles them as integer
 * data only (32-bit little-endian layout, the PS1's) and returns those bytes.
 *
 * Sources for the layouts (USA SLUS_011.59 unless noted):
 *   model      docs/MODEL_FORMAT.md, tools/bag2model.py (loader 0x80022170/0x80022290,
 *              type-1 fixup 0x80021E24), record layouts tools/bag2_primtable.json (renderers
 *              0x80036230..0x8003804C)
 *   clips      tools/bag2anim.py (clip list 0x800123E8, init 0x800124E4, decode 0x800126B8),
 *              events 0x80012490 / 0x8002ACB8
 *   TIM        Sony TIM; SEDT/pBAV: Sony VAB v7 in a three-block SEDT wrapper
 *              (tools/build_frida_model.py _sedt_bank / name_bank)
 * Field names marked "unk" or "Likely" are not confirmed from code; they are kept byte-exact.
 *
 * Only fixed-width integer types are used, so the layout is the same for the i386 data-only
 * compile, mipsel-none-elf-gcc and the game. Every type that is copied into an asset has a
 * size assertion. BAG2_PACKED is used only where the format puts data at odd offsets (clips).
 */
#ifndef BAG2_ASSETS_H
#define BAG2_ASSETS_H

#include <stddef.h>

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
_Static_assert(sizeof(u16) == 2 && sizeof(u32) == 4, "fixed-width types");

#define BAG2_PACKED __attribute__((packed))

/* ------------------------------------------------------------------ shared small types */

typedef struct { s16 x, y, z, pad; } Bag2SVec;               /* PS1 SVECTOR */
typedef struct { u8 r, g, b, code; } Bag2Rgb;                /* colour word (code byte kept as found) */
typedef struct { u8 u, v; } Bag2Uv;
_Static_assert(sizeof(Bag2SVec) == 8 && sizeof(Bag2Rgb) == 4 && sizeof(Bag2Uv) == 2, "small types");

/* ------------------------------------------------------------------ model block
 * u32 node_count; Bag2NodeLink links[node_count]; then one record per node in load order:
 * the node, then its next_sibling subtree, then its first_child subtree; roots chained through
 * next_root. A record is u32 type + type data + Bag2NodeTransform. */

typedef struct {
    s32 parent;        /* runtime node +0x90; -1 = none */
    s32 next_sibling;  /* +0x94 */
    s32 first_child;   /* +0x98 */
    s32 next_root;     /* +0x9C */
} Bag2NodeLink;
_Static_assert(sizeof(Bag2NodeLink) == 16, "Bag2NodeLink");

typedef struct {
    s16 rot[3];        /* 4096 = 360 degrees; R = Rz*Ry*Rx (0x8001EEF8) */
    s16 pad0;
    s32 scale[3];      /* 4096 = 1.0; scales the children's offsets only (0x80012D34) */
    s32 pad1;
    s32 trans[3];      /* game units, Y up */
    s32 pad2;
} Bag2NodeTransform;
_Static_assert(sizeof(Bag2NodeTransform) == 40, "Bag2NodeTransform");

enum { BAG2_NODE_NONE = 0, BAG2_NODE_MESH = 1, BAG2_NODE_REUSE = 2, BAG2_NODE_SMALL3 = 3, BAG2_NODE_SMALL4 = 4 };

typedef struct { u32 type; Bag2NodeTransform transform; } Bag2Node0;                  /* type 0: no mesh */
typedef struct { u32 type; s32 mesh_node; Bag2NodeTransform transform; } Bag2Node2;   /* type 2: reuse node's mesh */
_Static_assert(sizeof(Bag2Node0) == 44 && sizeof(Bag2Node2) == 48, "Bag2Node0/2");

/* Type-1 mesh header (fixup 0x80021E24). The rt_* words are filled at load time (0 in files).
 * Data follows at +0x120 in this order: vertices, normal groups (A then B), copy-out, copy-in,
 * then primitive lists k = 0..31, each prim_count[k] records of Bag2PrimKK. */
typedef struct {
    u32 type;               /* +0x00 1 */
    u32 rt_vertices;        /* +0x04 */
    u32 rt_normal_groups;   /* +0x08 */
    u32 rt_copy_out;        /* +0x0C */
    u32 rt_copy_in;         /* +0x10 */
    u32 rt_prim_list[32];   /* +0x14 */
    s32 vertex_count;       /* +0x94 */
    s32 normal_base;        /* +0x98 index of this mesh's first normal in the model-wide table */
    s32 group_count_a;      /* +0x9C */
    s32 group_count_b;      /* +0xA0 */
    s32 copy_out_count;     /* +0xA4 */
    s32 copy_in_count;      /* +0xA8 */
    s16 prim_count[32];     /* +0xAC */
    u32 runtime_ec;         /* +0xEC runtime word */
    Bag2SVec bbox[6];       /* +0xF0 min, max, 4 corners */
} Bag2Mesh1Header;
_Static_assert(sizeof(Bag2Mesh1Header) == 0x120, "Bag2Mesh1Header");
_Static_assert(offsetof(Bag2Mesh1Header, vertex_count) == 0x94, "Bag2Mesh1Header.vertex_count");
_Static_assert(offsetof(Bag2Mesh1Header, prim_count) == 0xAC, "Bag2Mesh1Header.prim_count");
_Static_assert(offsetof(Bag2Mesh1Header, runtime_ec) == 0xEC, "Bag2Mesh1Header.runtime_ec");
_Static_assert(offsetof(Bag2Mesh1Header, bbox) == 0xF0, "Bag2Mesh1Header.bbox");

/* Normal group: material colour, then `count` unit normals (4096 = 1.0). */
typedef struct { Bag2Rgb color; s32 count; } Bag2NormalGroupHeader;
_Static_assert(sizeof(Bag2NormalGroupHeader) == 8, "Bag2NormalGroupHeader");

/* Seam stitching words. copy-out: low byte = local vertex, high 16 = shared slot.
 * copy-in: low 16 = shared slot, high 16 = local vertex. Processed in draw order. */
#define BAG2_COPY_OUT(local, slot) ((u32)(local) | ((u32)(slot) << 16))
#define BAG2_COPY_IN(slot, local) ((u32)(slot) | ((u32)(local) << 16))

/* Type-3 small mesh (drawn by 0x8002A2E4): count x 8-byte items, meaning not decoded. */
typedef struct { u32 type; u32 unk04; s32 count; } Bag2Type3Header;
_Static_assert(sizeof(Bag2Type3Header) == 12, "Bag2Type3Header");

/* Type-4 small mesh (third root: simplified body copy, probably the shadow; Likely).
 * Data at +0x4C: vertex_count Bag2SVec, then tri_count and quad_count Bag2FlatPrim. */
typedef struct {
    u32 type;               /* +0x00 4 */
    u32 rt[3];              /* +0x04 runtime words (0 in files) */
    s32 vertex_count;       /* +0x10 */
    s16 tri_count;          /* +0x14 records using vtx[1..3] (Likely) */
    s16 quad_count;         /* +0x16 records using vtx[0..3] (Likely) */
    u32 unk18;              /* +0x18 */
    Bag2SVec bbox[6];       /* +0x1C same shape as the type-1 bounding box */
} Bag2Type4Header;
_Static_assert(sizeof(Bag2Type4Header) == 0x4C, "Bag2Type4Header");

typedef struct { u8 vtx[4]; Bag2Rgb rgb; } Bag2FlatPrim;
_Static_assert(sizeof(Bag2FlatPrim) == 8, "Bag2FlatPrim");

/* ------------------------------------------------------------------ primitive records
 * One struct per list kind k (record table tools/bag2_primtable.json). vtx[] are local vertex
 * indices; triangles use vtx[1..3]. "Corners" lists which vtx/uv each GPU corner reads.
 * Lit kinds carry 16-bit indices into the model-wide normal table; unlit kinds baked RGB words.
 * Two-pass kinds (8, 9, 12-15, 28, 29) are decals: an untextured base polygon, then the
 * textured top layer (top_* fields where they differ). */

/* kind 0: F3, lit (normal indices); 8 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    u8 unk06[2];            /* +0x06 not read by the record table; kept as found */
} Bag2Prim00;
_Static_assert(sizeof(Bag2Prim00) == 8, "Bag2Prim00");

/* kind 1: F4, lit (normal indices); 8 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    u8 unk06[2];            /* +0x06 not read by the record table; kept as found */
} Bag2Prim01;
_Static_assert(sizeof(Bag2Prim01) == 8, "Bag2Prim01");

/* kind 2: FT3, lit (normal indices); 16 bytes. Corners: c0: vtx[1], uv +8; c1: vtx[2], uv +10; c2: vtx[3], uv +12. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    u8 unk06[2];            /* +0x06 not read by the record table; kept as found */
    Bag2Uv uv[3];           /* +0x08 texture coordinates */
    u8 tex;                 /* +0x0E texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x0F palette row added to the slot CLUT */
} Bag2Prim02;
_Static_assert(sizeof(Bag2Prim02) == 16, "Bag2Prim02");

/* kind 3: FT4, lit (normal indices); 16 bytes. Corners: c0: vtx[3], uv +6; c1: vtx[0], uv +12; c2: vtx[2], uv +8; c3: vtx[1], uv +10. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    Bag2Uv uv[4];           /* +0x06 texture coordinates */
    u8 tex;                 /* +0x0E texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x0F palette row added to the slot CLUT */
} Bag2Prim03;
_Static_assert(sizeof(Bag2Prim03) == 16, "Bag2Prim03");

/* kind 4: GT3, lit (normal indices); 20 bytes. Corners: c0: vtx[1], uv +12; c1: vtx[2], uv +14; c2: vtx[3], uv +16. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[3];          /* +0x04 normal indices (model-wide table) */
    u8 unk0A[2];            /* +0x0A not read by the record table; kept as found */
    Bag2Uv uv[3];           /* +0x0C texture coordinates */
    u8 tex;                 /* +0x12 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x13 palette row added to the slot CLUT */
} Bag2Prim04;
_Static_assert(sizeof(Bag2Prim04) == 20, "Bag2Prim04");

/* kind 5: GT4, lit (normal indices); 24 bytes. Corners: c0: vtx[3], uv +12; c1: vtx[0], uv +18; c2: vtx[2], uv +14; c3: vtx[1], uv +16. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[4];          /* +0x04 normal indices (model-wide table) */
    Bag2Uv uv[4];           /* +0x0C texture coordinates */
    u8 tex;                 /* +0x14 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x15 palette row added to the slot CLUT */
    u8 unk16[2];            /* +0x16 not read by the record table; kept as found */
} Bag2Prim05;
_Static_assert(sizeof(Bag2Prim05) == 24, "Bag2Prim05");

/* kind 6: G3, lit (normal indices); 12 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[3];          /* +0x04 normal indices (model-wide table) */
    u8 unk0A[2];            /* +0x0A not read by the record table; kept as found */
} Bag2Prim06;
_Static_assert(sizeof(Bag2Prim06) == 12, "Bag2Prim06");

/* kind 7: G4, lit (normal indices); 12 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[4];          /* +0x04 normal indices (model-wide table) */
} Bag2Prim07;
_Static_assert(sizeof(Bag2Prim07) == 12, "Bag2Prim07");

/* kind 8: G3+GT3, lit (normal indices), two-pass decal; 24 bytes. Corners: c0: vtx[1], uv +16; c1: vtx[2], uv +18; c2: vtx[3], uv +20. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[3];          /* +0x04 normal indices (model-wide table) */
    u16 top_normal[3];      /* +0x0A top (textured) layer of the decal */
    Bag2Uv uv[3];           /* +0x10 texture coordinates */
    u8 tex;                 /* +0x16 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x17 palette row added to the slot CLUT */
} Bag2Prim08;
_Static_assert(sizeof(Bag2Prim08) == 24, "Bag2Prim08");

/* kind 9: G4+GT4, lit (normal indices), two-pass decal; 32 bytes. Corners: c0: vtx[3], uv +20; c1: vtx[0], uv +26; c2: vtx[2], uv +22; c3: vtx[1], uv +24. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[4];          /* +0x04 normal indices (model-wide table) */
    u16 top_normal[4];      /* +0x0C top (textured) layer of the decal */
    Bag2Uv uv[4];           /* +0x14 texture coordinates */
    u8 tex;                 /* +0x1C texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x1D palette row added to the slot CLUT */
    u8 unk1E[2];            /* +0x1E not read by the record table; kept as found */
} Bag2Prim09;
_Static_assert(sizeof(Bag2Prim09) == 32, "Bag2Prim09");

/* kind 10: FT3, baked RGB; 16 bytes. Corners: c0: vtx[1], uv +8; c1: vtx[2], uv +10; c2: vtx[3], uv +12. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb;            /* +0x04 baked colour (r, g, b, code) */
    Bag2Uv uv[3];           /* +0x08 texture coordinates */
    u8 tex;                 /* +0x0E texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x0F palette row added to the slot CLUT */
} Bag2Prim10;
_Static_assert(sizeof(Bag2Prim10) == 16, "Bag2Prim10");

/* kind 11: FT4, baked RGB; 20 bytes. Corners: c0: vtx[3], uv +8; c1: vtx[0], uv +14; c2: vtx[2], uv +10; c3: vtx[1], uv +12. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb;            /* +0x04 baked colour (r, g, b, code) */
    Bag2Uv uv[4];           /* +0x08 texture coordinates */
    u8 tex;                 /* +0x10 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x11 palette row added to the slot CLUT */
    u8 unk12[2];            /* +0x12 not read by the record table; kept as found */
} Bag2Prim11;
_Static_assert(sizeof(Bag2Prim11) == 20, "Bag2Prim11");

/* kind 12: G3+FT3, lit (normal indices), two-pass decal; 20 bytes. Corners: c0: vtx[1], uv +12; c1: vtx[2], uv +14; c2: vtx[3], uv +16. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[3];          /* +0x04 normal indices (model-wide table) */
    u8 unk0A[2];            /* +0x0A not read by the record table; kept as found */
    Bag2Uv uv[3];           /* +0x0C texture coordinates */
    u8 tex;                 /* +0x12 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x13 palette row added to the slot CLUT */
} Bag2Prim12;
_Static_assert(sizeof(Bag2Prim12) == 20, "Bag2Prim12");

/* kind 13: G4+FT4, lit (normal indices), two-pass decal; 24 bytes. Corners: c0: vtx[3], uv +12; c1: vtx[0], uv +18; c2: vtx[2], uv +14; c3: vtx[1], uv +16. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[4];          /* +0x04 normal indices (model-wide table) */
    Bag2Uv uv[4];           /* +0x0C texture coordinates */
    u8 tex;                 /* +0x14 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x15 palette row added to the slot CLUT */
    u8 unk16[2];            /* +0x16 not read by the record table; kept as found */
} Bag2Prim13;
_Static_assert(sizeof(Bag2Prim13) == 24, "Bag2Prim13");

/* kind 14: F3+FT3, lit (normal indices), two-pass decal; 16 bytes. Corners: c0: vtx[1], uv +8; c1: vtx[2], uv +10; c2: vtx[3], uv +12. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    u16 top_normal;         /* +0x06 top (textured) layer of the decal */
    Bag2Uv uv[3];           /* +0x08 texture coordinates */
    u8 tex;                 /* +0x0E texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x0F palette row added to the slot CLUT */
} Bag2Prim14;
_Static_assert(sizeof(Bag2Prim14) == 16, "Bag2Prim14");

/* kind 15: F4+FT4, lit (normal indices), two-pass decal; 20 bytes. Corners: c0: vtx[3], uv +8; c1: vtx[0], uv +14; c2: vtx[2], uv +10; c3: vtx[1], uv +12. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    u16 top_normal;         /* +0x06 top (textured) layer of the decal */
    Bag2Uv uv[4];           /* +0x08 texture coordinates */
    u8 tex;                 /* +0x10 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x11 palette row added to the slot CLUT */
    u8 unk12[2];            /* +0x12 not read by the record table; kept as found */
} Bag2Prim15;
_Static_assert(sizeof(Bag2Prim15) == 20, "Bag2Prim15");

/* kind 16: F3, baked RGB; 8 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb;            /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim16;
_Static_assert(sizeof(Bag2Prim16) == 8, "Bag2Prim16");

/* kind 17: F4, baked RGB; 8 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb;            /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim17;
_Static_assert(sizeof(Bag2Prim17) == 8, "Bag2Prim17");

/* kind 18: F3, lit (normal indices), semi-transparent draw mode; 8 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    u8 unk06[2];            /* +0x06 not read by the record table; kept as found */
} Bag2Prim18;
_Static_assert(sizeof(Bag2Prim18) == 8, "Bag2Prim18");

/* kind 19: F4, lit (normal indices), semi-transparent draw mode; 8 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal;             /* +0x04 normal indices (model-wide table) */
    u8 unk06[2];            /* +0x06 not read by the record table; kept as found */
} Bag2Prim19;
_Static_assert(sizeof(Bag2Prim19) == 8, "Bag2Prim19");

/* kind 20: G3, lit (normal indices), semi-transparent draw mode; 12 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[3];          /* +0x04 normal indices (model-wide table) */
    u8 unk0A[2];            /* +0x0A not read by the record table; kept as found */
} Bag2Prim20;
_Static_assert(sizeof(Bag2Prim20) == 12, "Bag2Prim20");

/* kind 21: G4, lit (normal indices), semi-transparent draw mode; 16 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    u16 normal[4];          /* +0x04 normal indices (model-wide table) */
    u8 unk0C[4];            /* +0x0C not read by the record table; kept as found */
} Bag2Prim21;
_Static_assert(sizeof(Bag2Prim21) == 16, "Bag2Prim21");

/* kind 22: F3, baked RGB, semi-transparent draw mode; 8 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb;            /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim22;
_Static_assert(sizeof(Bag2Prim22) == 8, "Bag2Prim22");

/* kind 23: F4, baked RGB, semi-transparent draw mode; 8 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb;            /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim23;
_Static_assert(sizeof(Bag2Prim23) == 8, "Bag2Prim23");

/* kind 24: G3, baked RGB; 16 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[3];         /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim24;
_Static_assert(sizeof(Bag2Prim24) == 16, "Bag2Prim24");

/* kind 25: G4, baked RGB; 20 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[4];         /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim25;
_Static_assert(sizeof(Bag2Prim25) == 20, "Bag2Prim25");

/* kind 26: GT3, baked RGB; 24 bytes. Corners: c0: vtx[1], uv +16; c1: vtx[2], uv +18; c2: vtx[3], uv +20. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[3];         /* +0x04 baked colour (r, g, b, code) */
    Bag2Uv uv[3];           /* +0x10 texture coordinates */
    u8 tex;                 /* +0x16 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x17 palette row added to the slot CLUT */
} Bag2Prim26;
_Static_assert(sizeof(Bag2Prim26) == 24, "Bag2Prim26");

/* kind 27: GT4, baked RGB; 32 bytes. Corners: c0: vtx[3], uv +20; c1: vtx[0], uv +26; c2: vtx[2], uv +22; c3: vtx[1], uv +24. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[4];         /* +0x04 baked colour (r, g, b, code) */
    Bag2Uv uv[4];           /* +0x14 texture coordinates */
    u8 tex;                 /* +0x1C texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x1D palette row added to the slot CLUT */
    u8 unk1E[2];            /* +0x1E not read by the record table; kept as found */
} Bag2Prim27;
_Static_assert(sizeof(Bag2Prim27) == 32, "Bag2Prim27");

/* kind 28: G3+GT3, baked RGB, two-pass decal; 24 bytes. Corners: c0: vtx[1], uv +16; c1: vtx[2], uv +18; c2: vtx[3], uv +20. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[3];         /* +0x04 baked colour (r, g, b, code) */
    Bag2Uv uv[3];           /* +0x10 texture coordinates */
    u8 tex;                 /* +0x16 texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x17 palette row added to the slot CLUT */
} Bag2Prim28;
_Static_assert(sizeof(Bag2Prim28) == 24, "Bag2Prim28");

/* kind 29: G4+GT4, baked RGB, two-pass decal; 32 bytes. Corners: c0: vtx[3], uv +20; c1: vtx[0], uv +26; c2: vtx[2], uv +22; c3: vtx[1], uv +24. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[4];         /* +0x04 baked colour (r, g, b, code) */
    Bag2Uv uv[4];           /* +0x14 texture coordinates */
    u8 tex;                 /* +0x1C texture slot (low 5 bits) | semi-transparency << 5 */
    u8 clut_row;            /* +0x1D palette row added to the slot CLUT */
    u8 unk1E[2];            /* +0x1E not read by the record table; kept as found */
} Bag2Prim29;
_Static_assert(sizeof(Bag2Prim29) == 32, "Bag2Prim29");

/* kind 30: G3, baked RGB, semi-transparent draw mode; 16 bytes. Corners: c0: vtx[1]; c1: vtx[2]; c2: vtx[3]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[3];         /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim30;
_Static_assert(sizeof(Bag2Prim30) == 16, "Bag2Prim30");

/* kind 31: G4, baked RGB, semi-transparent draw mode; 20 bytes. Corners: c0: vtx[3]; c1: vtx[0]; c2: vtx[2]; c3: vtx[1]. */
typedef struct {
    u8 vtx[4];              /* +0x00 local vertex indices */
    Bag2Rgb rgb[4];         /* +0x04 baked colour (r, g, b, code) */
} Bag2Prim31;
_Static_assert(sizeof(Bag2Prim31) == 20, "Bag2Prim31");

/* ------------------------------------------------------------------ animation clips
 * Clip list: { u32 size; size bytes } ..., ended by a zero size word. A 4-byte all-zero clip is
 * an empty slot (stream_offset 0: length 0). Clip layout:
 *   Bag2ClipHeader; u8 tracks[track_count]; pad to stream_offset;
 *   u32 event_offset at clip + stream_offset (event block = that word's address + its value);
 *   streams: root x/y/z, then x/y/z of each listed track: Bag2StreamHeader + delta codes;
 *   event block: Bag2EventBlockHeader, u16 beat_marks[beats], Bag2ClipEvent ..., u16 0. */

typedef struct {
    u32 stream_offset;   /* stream area offset - 4 */
    u16 frames;          /* frame count */
    u8 step;             /* one key per `step` frames */
    u8 track_count;      /* bone tracks listed after the header */
} Bag2ClipHeader;
_Static_assert(sizeof(Bag2ClipHeader) == 8, "Bag2ClipHeader");

typedef struct BAG2_PACKED { u16 size; s16 start; } Bag2StreamHeader;   /* size includes this header */
_Static_assert(sizeof(Bag2StreamHeader) == 4, "Bag2StreamHeader");
#define BAG2_STREAM(n, start) { 4 + (n), (start) }

/* Delta codes; each value is added to the previous key (16-bit wrap).
 * Root translation: R8(d) one signed byte (d != -128), R16(d) 0x80 + big-endian s16.
 * Bone angle (4096 = 360 deg): B8(d) = d + 0x78 for -120..119, B12(d) 0xF? + byte, 12-bit signed. */
#define R8(d) (u8)((d) & 0xFF)
#define R16(d) 0x80, (u8)(((d) & 0xFFFF) >> 8), (u8)((d) & 0xFF)
#define B8(d) (u8)(((d) + 0x78) & 0xFF)
#define B12(d) (u8)(0xF0 | (((d) & 0xFFF) >> 8)), (u8)((d) & 0xFF)

typedef struct BAG2_PACKED {
    u16 unk0;            /* 0 in every Pinky clip */
    u16 beats;           /* beat count (the request fits the clip to its slot's duration) */
} Bag2EventBlockHeader;
_Static_assert(sizeof(Bag2EventBlockHeader) == 4, "Bag2EventBlockHeader");

typedef struct BAG2_PACKED { u16 type, frame, value; } Bag2ClipEvent;
_Static_assert(sizeof(Bag2ClipEvent) == 6, "Bag2ClipEvent");
enum {
    BAG2_EVENT_END = 0,
    BAG2_EVENT_HAND = 1,      /* value -> overlay hand handler (table 0x800565DC) */
    BAG2_EVENT_SOUND = 2,     /* value = SFX id (< 0x100 common bank, 0xNNxx character bank) */
    BAG2_EVENT_ATTACK = 0x10  /* attack trigger; value selects the phase */
};

typedef struct { u32 size; u32 empty; } Bag2EmptyClip;          /* {4, 0} */
_Static_assert(sizeof(Bag2EmptyClip) == 8, "Bag2EmptyClip");

/* ------------------------------------------------------------------ TIM */

typedef struct { u32 id; u32 flags; } Bag2TimHeader;            /* id 0x10; flags 8 = 4-bit+CLUT, 9 = 8-bit+CLUT */
typedef struct { u32 size; u16 x, y, w, h; } Bag2TimBlockHeader; /* size includes this 12-byte header; w in u16 units */
_Static_assert(sizeof(Bag2TimHeader) == 8 && sizeof(Bag2TimBlockHeader) == 12, "TIM headers");

/* ------------------------------------------------------------------ SEDT / pBAV (VAB v7) */

typedef struct {
    u8 magic[4];         /* 'SEDT' */
    u32 block_count;     /* 3 */
    u32 vab_header;      /* offset of Bag2VabHeader (20) */
    u32 vab_body;        /* offset of the ADPCM samples */
    u32 sfx_table;       /* offset of u32 count + Bag2SfxEntry[count] */
} Bag2SedtHeader;
_Static_assert(sizeof(Bag2SedtHeader) == 20, "Bag2SedtHeader");

typedef struct {         /* Sony VabHdr */
    u8 magic[4];         /* 'pBAV' */
    u32 version;         /* 7 */
    u32 vab_id;
    u32 file_size;       /* header + body bytes */
    u16 reserved0;
    u16 programs, tones, vags;
    u8 master_vol, master_pan, attr1, attr2;
    u32 reserved1;
} Bag2VabHeader;
_Static_assert(sizeof(Bag2VabHeader) == 32, "Bag2VabHeader");

typedef struct {         /* Sony ProgAtr */
    u8 tones, mvol, prior, mode, mpan, reserved0;
    s16 attr;
    u32 reserved1, reserved2;
} Bag2ProgAtr;
_Static_assert(sizeof(Bag2ProgAtr) == 16, "Bag2ProgAtr");

typedef struct {         /* Sony VagAtr */
    u8 prior, mode, vol, pan, center, shift, min, max;
    u8 vibW, vibT, porW, porT, pbmin, pbmax, reserved1, reserved2;
    u16 adsr1, adsr2;
    s16 prog, vag;       /* vag: 1-based sample number, 0 = unused tone */
    u16 reserved[4];
} Bag2VagAtr;
_Static_assert(sizeof(Bag2VagAtr) == 32, "Bag2VagAtr");
_Static_assert(offsetof(Bag2VagAtr, vag) == 0x16, "Bag2VagAtr.vag");

typedef struct {
    u16 id;              /* SFX id played by clip events / the game */
    u16 unk2, unk4, unk6;/* not decoded; kept as found */
} Bag2SfxEntry;
_Static_assert(sizeof(Bag2SfxEntry) == 8, "Bag2SfxEntry");

#endif
