# CE_ShortySky_WindowCall: BAG2 Shorty's stage (stage id 5, overlay entry 242 item 0), inside ShortySky_Draw 801E1394,
# 801E1494-801E14A7. NEW CE CODE (2026-11-16, WIDESCREEN). Retail logic: decomp/stage_overlays/readable/shorty_sky.c.
#
# Retail (5 words): a0 = yaw & 0x3FF; s1 = (s16)(a0 - 0x100); s3 = a0 + 0x100: the panorama window the background
# sprites (mountains and trees) are tested against, one panorama pixel per yaw unit, 512 wide = the 4:3 picture.
# Here the window comes from CE_ShortySky_Window (in the freed tail of ShortySky_AddSprite, 801E192C), which widens it
# to +-342 with WIDESCREEN on: the squeezed panorama (3/4 per pixel, like the 3D view) then fills the edge bands.
# WIDESCREEN off: s1 and s3 exactly as retail (a0 - 0x100 is -0x100..0x2FF, so the s16 cast never changed it).
# Registers: v0 and at are clobbered (retail overwrites v0 at 801E14AC; at is unused); ra was saved at 801E13B0.

        .set noreorder
        .set noat
        .text
        .globl CE_ShortySky_WindowCall

CE_ShortySky_WindowCall:
        jal     0x801E192C              # CE_ShortySky_Window (tools/stage_speed/shorty_sky_sprite.S, .org 0x154)
        andi    $a0, $v0, 0x3FF         # yaw within the 0x400-wide panorama
        nop
        nop
        nop                             # 801E14A8: the retail code continues
