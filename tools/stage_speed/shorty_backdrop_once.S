# CE_ShortySky_BackdropOnce: BAG2 Shorty's stage (stage id 5, overlay entry 242 item 0), inside ShortySky_Draw
# 801E1394, 801E1760-801E1787. NEW CE CODE (2026-11-16). Retail logic: decomp/stage_overlays/readable/shorty_sky.c.
#
# Retail adds the backdrop TILE (Tile_AddRect 8002E96C: rectangle 801E4384, colour record 801E4350 = 72 95 2A, mode
# byte FF so no mode packet) at the end of EACH of its two passes over the sprite lists, with the same rectangle, the
# same colour and the same ordering-table slot (ot[0xFFF]). Both copies are opaque, untextured and drawn in the same
# draw environment (the lists carry no draw-area, offset or mask command), and the one added second is drawn first:
# the first pass's copy repaints exactly the same pixels after it. This code adds the TILE in the first pass only. The
# picture is unchanged; the GPU skips one full-width fill (113k pixels with WIDESCREEN on in a sampled frame,
# notes/widescreen_perf_20261115/runtime/gpu_survey.py); the packet buffer holds one 16-byte TILE less.
# fp = pass + 1 here (801E14E4). Registers after the skipped call: a0-a3, v0, v1 and the t registers are dead (retail
# treats them as clobbered by the call; 801E1788-801E1798 set v1, v0, a1, a0 before any use).
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).

        .set noreorder
        .set noat
        .text
        .globl CE_ShortySky_BackdropOnce

CE_ShortySky_BackdropOnce:
        lh      $v0, 6($a0)             # 801E1760 rectangle height (a0 = 801E4384)
        addiu   $a3, $fp, -1            # pass
        bgtz    $v0, 1f
        addiu   $a1, $a0, -0x34         # 801E4350 colour record
        sh      $zero, 6($a0)           # height <= 0: 0
1:      bnez    $a3, 2f                 # second pass: the first pass's TILE covers the same pixels later
        lui     $v1, 0x8007
        lw      $a2, -0x1178($v1)       # 8006EE88 ordering table (lui + lw adjacent: the relinker moves it)
        jal     0x8002E96C              # Tile_AddRect(rect, colour, &ot[0xFFF])
        addiu   $a2, $a2, 0x3FFC
2:                                      # 801E1788: the retail code continues
