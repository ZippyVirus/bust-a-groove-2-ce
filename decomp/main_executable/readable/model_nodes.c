/*
 * model_nodes.c -- how a model file's node types load and draw (Main Executable).
 *
 * DECOMPILED from the current Studio bytes, 2026-11-02, while porting Strike (BAG1)'s stage. Readable
 * representation; not built into the disc. Body details not needed here are left as comments.
 *
 * Node types in a model file: 0 no mesh, 1 full mesh, 2 reuse another node's mesh, 3 and 4 small meshes
 * (docs/MODEL_FORMAT.md). No native BAG2 stage has a type-2 node, and BAG2's stage draw skips them; BAG1
 * draws them. Strike's stage is the first ported stage with them: 30 of its 44 nodes. CE expands them at
 * build time (tools/bag1conv.py expand_reused_meshes), so no game code changes.
 *
 * Confirmed at runtime (notes/strike1_port/runtime/draw_path.py, breakpoints with a0 compared to the node
 * arrays): stage nodes reach Stage_DrawNode through Stage_DrawNodeList, dancers reach Model_DrawTree
 * through Model_DrawTreeEntry.
 */

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

typedef struct Node {
    u8 transform[0x2C];     /* +0x00 */
    u8 world[0x20];         /* +0x2C */
    u8 light[0x20];         /* +0x4C */
    u8 screen[0x20];        /* +0x6C */
    void *mesh;             /* +0x8C type 1: the mesh; type 2: the Node that owns the mesh */
    struct Node *parent;    /* +0x90 */
    struct Node *sibling;   /* +0x94 */
    struct Node *child;     /* +0x98 */
    struct Node *next_root; /* +0x9C */
    u32 type;               /* +0xA0 */
    u32 pad;                /* +0xA4 */
    void *ot[2];            /* +0xA8, per display buffer */
} Node;                     /* 0xB0 bytes */

extern void *Mesh_Fixup(void *mesh, void *end);     /* 80021E24: file offsets -> pointers, returns the end */
extern u8 *Mesh_Draw(void *mesh, void *ot, void *world, void *work); /* 80029588 */
extern void SetLightMatrix(void *m);                /* 80045F7C */
extern void SetRotMatrix(void *m);                  /* 80045F4C */
extern void SetTransMatrix(void *m);                /* 80045FDC */
extern int g_DisplayBuffer;                         /* 8006EE90 (-0x1170) */

/* 80022290: one node of the model file; the jump table is 80010380. */
u8 *Model_LoadNode(Node *node, u8 *file, void *texture)
{
    u32 type;

    if (node == 0)
        return file;
    type = *(u32 *)file;
    node->type = type;
    switch (type) {
    case 0:
        node->mesh = 0;
        file += 4;
        break;
    case 1:
        node->mesh = file;
        *(void **)(file + 0xEC) = texture;
        file = Mesh_Fixup(file, file);
        break;
    case 2:
        /* The index counts from this node, not from the array: 80022304..80022328 multiply by 0xB0
         * and add this node's address. The file gives each instance its distance to the mesh's node. */
        node->mesh = node + *(u32 *)(file + 4);
        file += 8;
        break;
    case 3:
    case 4:
        node->mesh = file;
        file = Mesh_Fixup(file, file);
        break;
    default:
        /* 80022344: error report 8004B64C(0x48, 0x36F) */
        break;
    }
    /* 80022350..80022398: copies the 40-byte transform and the +0x28 word from the file */
    file = Model_LoadNode(node->sibling, file + 0x28, texture);
    return Model_LoadNode(node->child, file, texture);
}

/* 80029DBC: a stage node and everything under it. `work` arrives in v0, a compiler-private convention.
 * The list holds one visibility byte per node, then the per-node vertex counts read below. */
void Stage_DrawNode(Node *node, u8 *work)
{
    struct { u8 pad[4]; s16 *counts; u8 *visible; } *list;

    if (node == 0)
        return;
    /* index = ++work[0x15040]; the OT entry from node->ot[g_DisplayBuffer] goes to work[0x15044] */
    list = *(void **)(work + 0x15048);
    if (*list->visible++ != 0 && node->type == 1) {     /* 80029E34..80029E3C: type 1 only */
        SetLightMatrix(node->light);
        SetRotMatrix(node->screen);
        SetTransMatrix(node->screen);
        /* Mesh_Draw(node->mesh, ...), advancing the vertex cursor 8006EE88 by counts[index] * 4 */
    }
    Stage_DrawNode(node->sibling, work);
    Stage_DrawNode(node->child, work);
}

/* 80029F04: entry for one stage object, with its work area on the stack (0x15068 bytes); called by
 * Exe_FrameUpdateB 8002F4A0 once per object. Returns the number of nodes walked. */
int Stage_DrawNodeList(Node *node, s16 *counts, u8 *visible);

/* 8002A00C (entry 8002A2AC): the other tree walker, which does take type 2 (8002A1D4..8002A1FC):
 *     if (node->type - 1 < 2) mesh = node->type == 2 ? ((Node *)node->mesh)->mesh : node->mesh;
 * BAG1's stage path (BAG1 8002DDFC) has the same test, which is why its stages may use type 2. */

/* 80029C6C (entry 80029D4C): the dancer walker, type 1 only (80029CB8..80029CC0). */
