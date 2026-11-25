/*
 * gfx_types.h -- NEW CE (2026-11-25): data layouts of the Game Flow Extension for Ghidra
 * (category /BAG2CE_GameFlowExtension, imported by ghidra/scripts/BAG2CE_ApplyAnnotations.java from
 * decomp/game_flow/extension/annotations.json). Plain C the importer accepts: typedefs and structs only, one field
 * per line, explicit offsets. Must match gfx_ext.c's GfxDiag (the runtime diagnostics record, symbol gfx_diag).
 */
#ifndef GFX_TYPES_H
#define GFX_TYPES_H

typedef unsigned int u32;

typedef struct GfxDiag {
    u32 magic;              /* +0x00 'DIAG' (GFX_DIAG_MAGIC) */
    u32 frames;             /* +0x04 displayed frames seen (once per display buffer change) */
    u32 band_high;          /* +0x08 highest written word of the measurement band (draw high-water) */
    u32 guard_hits;         /* +0x0C frames on which a guard-band word (GFX_GUARD_LO..GFX_BASE) changed */
    u32 guard_high;         /* +0x10 highest guard-band address written */
    u32 stack_hits;         /* +0x14 frames on which a stack-guard word (GFX_END..GFX_STACK_HI) changed */
    u32 stack_low;          /* +0x18 lowest stack-guard address written */
    u32 image_bad;          /* +0x1C code checksum changed: Gfx_Check fail-stops */
    u32 checksum;           /* +0x20 code + read-only data checksum taken at Gfx_Init */
    u32 arena_max;          /* +0x24 largest g_ArenaEnd seen */
    u32 arena_over;         /* +0x28 frames where g_ArenaEnd passed 0x800DDF88 (pre-existing limit) */
    u32 last_buffer;        /* +0x2C g_DisplayBuffer of the last counted frame (0xFFFFFFFF after Gfx_Init) */
    u32 checks;             /* +0x30 checksum passes (every 8th frame) */
} GfxDiag;

#endif
