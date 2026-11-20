/* MANUALLY MAINTAINED. Readable C of the retail (USA) resident pad routine, decompiled 2026-11-19 from SLUS_011.59
 * 0x80022940..0x800229F8 (47 instructions, identical in the Studio baseline) for the CE "Circle is back in the menus"
 * edit (tools/menu_circle_back.py). NOT recompilable source; names are CE names. Confirmed = read from the instructions
 * and run against the rewrite on random inputs (tools/test_menu_circle_back.py). */

typedef struct PadRecord {          /* g_Pad (8005FD60), one 8-byte record a side (Confirmed) */
    u16 held;                       /* +0 buttons down, active high (PAD_TRIANGLE 0x10, CIRCLE 0x20, CROSS 0x40 ...) */
    u16 pressed;                    /* +2 down this frame, up the last */
    u16 released;                   /* +4 up this frame, down the last */
    u16 previous;                   /* +6 held, kept for next frame's edges */
} PadRecord;

typedef struct PadBuffer {          /* the controller receive buffers (8005FD70, 0x22 bytes a side; PadInitDirect) */
    u8 status;                      /* +0 0xFF: no controller */
    u8 type;                        /* +1 high nibble 4 = digital pad, 7 = analog (others are ignored) */
    u8 buttons_hi, buttons_lo;      /* +2, +3 active low */
    u8 rest[0x1E];
} PadBuffer;

extern PadBuffer g_PadBuffers[2];   /* 0x8005FD70 */
extern u16 g_PadStatus[2];          /* 0x800606FC: status | type << 8 */

/* 0x80022940 Pad_Read(records)  Confirmed. Called by Game_Main for g_Pad (8001E96C, 8001EB58) and by the VSync
 * sampler 8001ED0C for the match's copy at 80060700. */
void Pad_Read(PadRecord *pad)
{
    int side;
    for (side = 0; side < 2; side++, pad++) {
        PadBuffer *b = &g_PadBuffers[side];
        u16 held;
        g_PadStatus[side] = b->status | b->type << 8;
        if (b->status == 0xFF || ((b->type >> 4) != 4 && (b->type >> 4) != 7))
            b->buttons_hi = b->buttons_lo = 0xFF;          /* nothing (usable) connected: no buttons */
        held = ~(b->buttons_hi << 8 | b->buttons_lo);
        /* NEW CE 2026-11-19 (tools/menu_circle_back.py): in the title menu, every select and Options
         * (g_GlobalState 7, 13, 21) Circle is Triangle: if (menu) held = held & ~0x20 | (held & 0x20) >> 1; */
        pad->pressed = held & (held ^ pad->previous);
        pad->released = pad->previous & (held ^ pad->previous);
        pad->held = pad->previous = held;
    }
}
