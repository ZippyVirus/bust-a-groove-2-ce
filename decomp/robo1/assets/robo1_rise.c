/* BAG1 Robo-Z clip 84 (0x54, 4 beats; USA P_ROBOA2.DFS child 1), with robo1_assets.events() applied: the
 * giant boss rising on his stage (BAG1 8002445C plays it for a CPU Robo-Z on stage 11 when motion 0x69 is
 * requested). Not part of the frozen 84-clip role map; the stage code lends it (notes/robo1_port/STAGE.md).
 * One bare clip (no size word). */
/* Generated once by tools/robo1_asset_export.py from the original discs; this file is now
 * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and
 * field meanings: bag2_assets.h (decomp/pinky/assets/include). */
#include "bag2_assets.h"

/* Rise: BAG1 Robo-Z clip 84 (0x54), the giant boss rising on his stage */
typedef struct BAG2_PACKED {
    Bag2ClipHeader head;
    u8 tracks[19];
    u8 pad[1];
    u32 event_offset;  /* event block = (u8 *)&event_offset + event_offset */
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } root_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[81]; } root_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } root_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone00_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone00_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone00_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone01_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone01_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone01_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[38]; } bone02_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone02_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[34]; } bone02_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[38]; } bone03_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone03_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[34]; } bone03_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[38]; } bone04_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone04_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone04_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[36]; } bone05_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone05_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[34]; } bone05_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[38]; } bone06_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone06_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone06_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[36]; } bone07_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone07_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone07_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone08_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone08_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone08_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone09_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone09_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone09_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone10_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone10_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone10_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[37]; } bone11_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone11_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone11_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone12_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone12_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone12_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[38]; } bone13_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[37]; } bone13_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[39]; } bone13_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[44]; } bone14_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[35]; } bone14_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[37]; } bone14_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone15_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[33]; } bone15_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[34]; } bone15_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[39]; } bone16_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[36]; } bone16_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[39]; } bone16_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[37]; } bone17_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[36]; } bone17_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[36]; } bone17_z;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[36]; } bone18_x;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[36]; } bone18_y;
    struct BAG2_PACKED { Bag2StreamHeader head; u8 deltas[37]; } bone18_z;
    u8 align[3];
    Bag2EventBlockHeader event_head;
    u16 beat_marks[4];
    Bag2ClipEvent events[2];
    u16 events_end;  /* type 0 ends the list */
    u8 tail[6];  /* cleared event slots and padding */
} Robo1RiseClip;
_Static_assert(sizeof(Robo1RiseClip) == 2456, "Robo1RiseClip: clip size");

/* Rise: BAG1 Robo-Z clip 84 (0x54), the giant boss rising on his stage */
const Robo1RiseClip robo1_rise_clip = {
    .head = { .stream_offset = 28, .frames = 65, .step = 2, .track_count = 19 },
    .tracks = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18},
    .pad = {0},
    .event_offset = 2396,
    .root_x = { BAG2_STREAM(33, -29), {
        R8(0), R8(0), R8(0), R8(0), R8(0), R8(-1), R8(0), R8(0), R8(0), R8(0), R8(0), R8(0), R8(0), R8(0),
        R8(0), R8(1), R8(0), R8(1), R8(1), R8(1), R8(-1), R8(-2), R8(0), R8(0), R8(0), R8(0), R8(0),
        R8(0), R8(0), R8(0), R8(1), R8(0), R8(0),
    } },
    .root_y = { BAG2_STREAM(81, 13420), {
        R16(-140), R16(-303), R16(-332), R16(-362), R16(-391), R16(-420), R16(-449), R16(-478), R16(-507),
        R16(-535), R16(-564), R16(-593), R16(-621), R16(-649), R16(-677), R16(-706), R16(-733), R16(-761),
        R16(-788), R16(-816), R16(-844), R16(-870), R16(288), R16(222), R8(126), R8(17), R8(0), R8(0),
        R8(0), R8(0), R8(0), R8(0), R8(0),
    } },
    .root_z = { BAG2_STREAM(33, 602), {
        R8(0), R8(0), R8(0), R8(1), R8(0), R8(1), R8(0), R8(1), R8(0), R8(0), R8(0), R8(0), R8(0), R8(0),
        R8(-1), R8(-1), R8(-1), R8(-5), R8(-10), R8(-15), R8(-24), R8(-28), R8(31), R8(30), R8(20),
        R8(18), R8(16), R8(16), R8(15), R8(13), R8(14), R8(12), R8(5),
    } },
    .bone00_x = { BAG2_STREAM(33, 163), {
        B8(0), B8(1), B8(1), B8(2), B8(2), B8(2), B8(2), B8(3), B8(1), B8(2), B8(1), B8(0), B8(-1),
        B8(-2), B8(-4), B8(-4), B8(-6), B8(-34), B8(-58), B8(-43), B8(-22), B8(-20), B8(-19), B8(-18),
        B8(-16), B8(-16), B8(-15), B8(-14), B8(-14), B8(-14), B8(-13), B8(-14), B8(-6),
    } },
    .bone00_y = { BAG2_STREAM(33, 151), {
        B8(1), B8(1), B8(1), B8(3), B8(3), B8(3), B8(3), B8(2), B8(3), B8(1), B8(1), B8(0), B8(-1),
        B8(-2), B8(-5), B8(-6), B8(-8), B8(-56), B8(-110), B8(-64), B8(2), B8(7), B8(13), B8(16), B8(19),
        B8(20), B8(20), B8(21), B8(20), B8(19), B8(18), B8(14), B8(6),
    } },
    .bone00_z = { BAG2_STREAM(33, 44), {
        B8(0), B8(1), B8(1), B8(0), B8(2), B8(1), B8(1), B8(1), B8(1), B8(1), B8(0), B8(0), B8(0), B8(-1),
        B8(-2), B8(-2), B8(-4), B8(-17), B8(-16), B8(0), B8(3), B8(3), B8(1), B8(1), B8(-1), B8(-3),
        B8(-3), B8(-4), B8(-5), B8(-6), B8(-6), B8(-6), B8(-2),
    } },
    .bone01_x = { BAG2_STREAM(35, 3895), {
        B8(0), B8(-2), B8(-4), B8(-4), B8(-5), B8(-6), B8(-5), B8(-5), B8(-4), B8(-3), B8(-2), B8(0),
        B8(2), B8(5), B8(7), B8(11), B8(15), B8(90), B12(200), B12(183), B8(99), B8(-25), B8(-71),
        B8(-62), B8(-44), B8(-27), B8(-17), B8(-11), B8(-10), B8(-9), B8(-8), B8(-3), B8(-1),
    } },
    .bone01_y = { BAG2_STREAM(33, 36), {
        B8(0), B8(1), B8(1), B8(1), B8(1), B8(1), B8(2), B8(1), B8(1), B8(1), B8(0), B8(0), B8(0), B8(-1),
        B8(-2), B8(-3), B8(-4), B8(-16), B8(-5), B8(11), B8(-4), B8(-7), B8(-8), B8(-8), B8(-10), B8(-9),
        B8(-9), B8(-9), B8(-9), B8(-8), B8(-8), B8(-7), B8(-3),
    } },
    .bone01_z = { BAG2_STREAM(33, 4067), {
        B8(0), B8(-1), B8(-2), B8(-2), B8(-3), B8(-3), B8(-3), B8(-4), B8(-2), B8(-2), B8(-1), B8(0),
        B8(1), B8(3), B8(5), B8(6), B8(8), B8(35), B8(7), B8(-35), B8(-12), B8(3), B8(7), B8(6), B8(4),
        B8(3), B8(3), B8(2), B8(2), B8(1), B8(2), B8(1), B8(0),
    } },
    .bone02_x = { BAG2_STREAM(38, 3674), {
        B12(280), B8(-5), B8(-4), B8(-3), B8(-3), B8(-2), B8(-4), B8(-2), B8(-2), B8(-1), B8(-1), B8(2),
        B8(0), B8(0), B8(2), B8(5), B8(3), B8(27), B8(71), B8(66), B8(26), B12(-900), B12(280), B12(249),
        B12(201), B8(54), B8(16), B8(15), B8(14), B8(14), B8(14), B8(14), B8(8),
    } },
    .bone02_y = { BAG2_STREAM(33, 18), {
        B8(-2), B8(-10), B8(-6), B8(-5), B8(-3), B8(-2), B8(-2), B8(-1), B8(-2), B8(0), B8(-1), B8(-1),
        B8(-1), B8(0), B8(-1), B8(-1), B8(0), B8(2), B8(39), B8(73), B8(65), B8(36), B8(-4), B8(-26),
        B8(-29), B8(-29), B8(-34), B8(-38), B8(-39), B8(-39), B8(-37), B8(-33), B8(-13),
    } },
    .bone02_z = { BAG2_STREAM(34, 3947), {
        B8(7), B8(13), B8(7), B8(5), B8(2), B8(1), B8(0), B8(0), B8(0), B8(0), B8(0), B8(1), B8(2), B8(3),
        B8(3), B8(6), B8(7), B8(45), B8(71), B8(60), B8(63), B12(242), B8(-116), B8(-55), B8(-23), B8(-1),
        B8(1), B8(-1), B8(-2), B8(-2), B8(-3), B8(-3), B8(-2),
    } },
    .bone03_x = { BAG2_STREAM(38, 190), {
        B12(-253), B8(43), B8(31), B8(24), B8(20), B8(15), B8(14), B8(12), B8(10), B8(9), B8(4), B8(4),
        B8(-2), B8(-3), B8(-9), B8(-9), B8(-15), B8(-34), B8(-24), B8(1), B8(-5), B12(972), B12(-330),
        B12(-275), B12(-215), B8(-70), B8(-37), B8(-37), B8(-36), B8(-35), B8(-35), B8(-33), B8(-17),
    } },
    .bone03_y = { BAG2_STREAM(35, 1664), {
        B8(-10), B8(-10), B8(-12), B8(-14), B8(-15), B8(-16), B8(-16), B8(-14), B8(-13), B8(-10), B8(-6),
        B8(-1), B8(6), B8(12), B8(20), B8(28), B8(35), B12(159), B12(185), B8(60), B8(-94), B8(-88),
        B8(10), B8(44), B8(39), B8(17), B8(10), B8(8), B8(5), B8(4), B8(3), B8(3), B8(2),
    } },
    .bone03_z = { BAG2_STREAM(34, 30), {
        B8(5), B8(7), B8(7), B8(7), B8(7), B8(7), B8(7), B8(7), B8(6), B8(5), B8(3), B8(0), B8(-2),
        B8(-5), B8(-7), B8(-11), B8(-12), B8(-46), B8(-63), B8(-57), B8(-56), B12(-223), B8(98), B8(46),
        B8(24), B8(4), B8(3), B8(4), B8(6), B8(7), B8(7), B8(9), B8(3),
    } },
    .bone04_x = { BAG2_STREAM(38, 3660), {
        B12(457), B8(0), B8(0), B8(0), B8(0), B8(2), B8(0), B8(0), B8(0), B8(-2), B8(2), B8(-2), B8(2),
        B8(-2), B8(2), B8(-2), B8(2), B8(0), B8(-2), B8(0), B8(2), B12(622), B12(-1704), B12(347),
        B12(291), B8(62), B8(9), B8(10), B8(11), B8(13), B8(15), B8(16), B8(8),
    } },
    .bone04_y = { BAG2_STREAM(35, 4088), {
        B8(8), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B12(-2038), B12(2026), B8(1), B8(3), B8(1),
        B8(0), B8(1), B8(0), B8(0), B8(0), B8(1), B8(0),
    } },
    .bone04_z = { BAG2_STREAM(35, 3), {
        B8(-3), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B12(-2028), B12(2042), B8(-7), B8(-4), B8(-1),
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(-1), B8(0),
    } },
    .bone05_x = { BAG2_STREAM(36, 301), {
        B12(-202), B8(-36), B8(-22), B8(-13), B8(-7), B8(-3), B8(0), B8(2), B8(2), B8(2), B8(0), B8(-1),
        B8(-6), B8(-7), B8(-12), B8(-15), B8(-20), B8(-96), B12(-138), B8(-90), B8(-31), B12(612), B8(47),
        B8(-29), B8(-55), B8(2), B8(14), B8(8), B8(5), B8(3), B8(2), B8(4), B8(3),
    } },
    .bone05_y = { BAG2_STREAM(33, 0), {
        B8(-6), B8(6), B8(6), B8(7), B8(7), B8(7), B8(7), B8(6), B8(6), B8(4), B8(3), B8(1), B8(-2),
        B8(-4), B8(-7), B8(-10), B8(-12), B8(-30), B8(29), B8(59), B8(75), B8(-109), B8(-74), B8(-108),
        B8(-98), B8(-34), B8(-18), B8(-13), B8(-12), B8(-11), B8(-11), B8(-11), B8(-6),
    } },
    .bone05_z = { BAG2_STREAM(34, 4073), {
        B8(5), B8(5), B8(4), B8(3), B8(2), B8(1), B8(1), B8(0), B8(0), B8(0), B8(0), B8(0), B8(1), B8(0),
        B8(1), B8(1), B8(-1), B8(-6), B8(-37), B8(-48), B8(-49), B12(-192), B8(49), B8(5), B8(13), B8(-6),
        B8(-10), B8(-5), B8(-3), B8(-1), B8(-2), B8(-2), B8(-3),
    } },
    .bone06_x = { BAG2_STREAM(38, 441), {
        B12(-462), B8(0), B8(0), B8(0), B8(0), B8(-2), B8(2), B8(0), B8(0), B8(0), B8(0), B8(-2), B8(0),
        B8(2), B8(0), B8(-2), B8(2), B8(0), B8(-2), B8(0), B8(0), B12(1401), B12(-342), B12(-349),
        B12(-300), B8(-62), B8(-3), B8(-3), B8(-2), B8(-1), B8(-2), B8(-1), B8(-1),
    } },
    .bone06_y = { BAG2_STREAM(33, 8), {
        B8(-8), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(10), B8(3), B8(-2), B8(-4), B8(-1), B8(0),
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
    } },
    .bone06_z = { BAG2_STREAM(33, 3), {
        B8(-3), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(20), B8(-6), B8(-7), B8(-5), B8(0), B8(0),
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
    } },
    .bone07_x = { BAG2_STREAM(36, 3845), {
        B12(186), B8(3), B8(-2), B8(-7), B8(-9), B8(-11), B8(-13), B8(-11), B8(-11), B8(-8), B8(-4),
        B8(1), B8(6), B8(12), B8(19), B8(28), B8(32), B8(113), B12(129), B8(79), B8(19), B12(-587),
        B8(-20), B8(57), B8(83), B8(14), B8(-4), B8(-3), B8(-3), B8(-2), B8(-4), B8(-6), B8(-3),
    } },
    .bone07_y = { BAG2_STREAM(33, 169), {
        B8(-16), B8(14), B8(11), B8(11), B8(10), B8(10), B8(9), B8(8), B8(8), B8(5), B8(3), B8(1), B8(-2),
        B8(-5), B8(-9), B8(-13), B8(-17), B8(-35), B8(-37), B8(-111), B8(-115), B8(30), B8(83), B8(86),
        B8(63), B8(13), B8(4), B8(6), B8(6), B8(8), B8(8), B8(9), B8(4),
    } },
    .bone07_z = { BAG2_STREAM(35, 81), {
        B8(37), B8(-8), B8(-6), B8(-4), B8(-3), B8(-3), B8(-3), B8(-3), B8(-3), B8(-2), B8(-2), B8(0),
        B8(1), B8(1), B8(3), B8(1), B8(-1), B8(-41), B12(-126), B8(-5), B8(23), B12(-325), B8(73), B8(39),
        B8(32), B8(4), B8(-2), B8(-2), B8(-2), B8(-2), B8(-3), B8(-3), B8(-2),
    } },
    .bone08_x = { BAG2_STREAM(35, 3949), {
        B8(0), B8(-2), B8(-2), B8(-3), B8(-3), B8(-4), B8(-3), B8(-4), B8(-2), B8(-2), B8(-1), B8(0),
        B8(1), B8(3), B8(5), B8(7), B8(10), B8(64), B12(149), B12(133), B8(65), B8(-16), B8(-48), B8(-43),
        B8(-31), B8(-21), B8(-12), B8(-8), B8(-7), B8(-7), B8(-5), B8(-3), B8(0),
    } },
    .bone08_y = { BAG2_STREAM(33, 17), {
        B8(0), B8(0), B8(-1), B8(0), B8(-1), B8(-1), B8(0), B8(-1), B8(-1), B8(0), B8(0), B8(0), B8(0),
        B8(1), B8(1), B8(1), B8(2), B8(5), B8(0), B8(-3), B8(-7), B8(-6), B8(-7), B8(-8), B8(-8), B8(-9),
        B8(-8), B8(-8), B8(-9), B8(-7), B8(-8), B8(-6), B8(-3),
    } },
    .bone08_z = { BAG2_STREAM(33, 4070), {
        B8(0), B8(-1), B8(-1), B8(-2), B8(-2), B8(-2), B8(-3), B8(-2), B8(-2), B8(-1), B8(-1), B8(0),
        B8(1), B8(2), B8(3), B8(5), B8(6), B8(28), B8(10), B8(-23), B8(-11), B8(0), B8(3), B8(3), B8(2),
        B8(2), B8(1), B8(1), B8(1), B8(1), B8(0), B8(1), B8(0),
    } },
    .bone09_x = { BAG2_STREAM(33, 4084), {
        B8(0), B8(0), B8(-1), B8(0), B8(-1), B8(0), B8(0), B8(-1), B8(0), B8(0), B8(-1), B8(0), B8(1),
        B8(0), B8(1), B8(1), B8(1), B8(5), B8(4), B8(-3), B8(-2), B8(2), B8(2), B8(3), B8(2), B8(1),
        B8(1), B8(1), B8(1), B8(0), B8(0), B8(1), B8(0),
    } },
    .bone09_y = { BAG2_STREAM(33, 2119), {
        B8(0), B8(1), B8(2), B8(2), B8(2), B8(2), B8(3), B8(2), B8(2), B8(2), B8(1), B8(0), B8(-1),
        B8(-3), B8(-3), B8(-5), B8(-7), B8(-32), B8(-20), B8(16), B8(10), B8(-9), B8(-16), B8(-14),
        B8(-10), B8(-8), B8(-6), B8(-5), B8(-3), B8(-3), B8(-3), B8(-2), B8(-1),
    } },
    .bone09_z = { BAG2_STREAM(35, 3897), {
        B8(0), B8(-2), B8(-3), B8(-4), B8(-5), B8(-5), B8(-5), B8(-4), B8(-4), B8(-2), B8(-2), B8(0),
        B8(2), B8(4), B8(6), B8(11), B8(13), B12(168), B12(188), B8(105), B8(16), B8(2), B8(-5), B8(-12),
        B8(-14), B8(-22), B8(-29), B8(-32), B8(-34), B8(-32), B8(-30), B8(-25), B8(-10),
    } },
    .bone10_x = { BAG2_STREAM(33, 8), {
        B8(0), B8(0), B8(0), B8(1), B8(0), B8(1), B8(0), B8(0), B8(1), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(-1), B8(-1), B8(-1), B8(-7), B8(-11), B8(-6), B8(1), B8(4), B8(9), B8(8), B8(6), B8(1), B8(-1),
        B8(-2), B8(-4), B8(-4), B8(-4), B8(-2), B8(-1),
    } },
    .bone10_y = { BAG2_STREAM(33, 4050), {
        B8(0), B8(-1), B8(-1), B8(-2), B8(-2), B8(-3), B8(-3), B8(-2), B8(-2), B8(-2), B8(-1), B8(0),
        B8(1), B8(3), B8(3), B8(5), B8(6), B8(39), B8(64), B8(35), B8(-5), B8(-24), B8(-48), B8(-51),
        B8(-29), B8(-11), B8(5), B8(17), B8(22), B8(23), B8(22), B8(13), B8(3),
    } },
    .bone10_z = { BAG2_STREAM(33, 48), {
        B8(-2), B8(3), B8(12), B8(11), B8(4), B8(4), B8(3), B8(3), B8(3), B8(2), B8(0), B8(1), B8(-1),
        B8(-3), B8(-4), B8(-16), B8(-42), B8(-101), B8(-99), B8(-55), B8(27), B8(60), B8(74), B8(70),
        B8(44), B8(9), B8(2), B8(4), B8(11), B8(6), B8(-10), B8(-16), B8(-5),
    } },
    .bone11_x = { BAG2_STREAM(37, 3910), {
        B8(-1), B8(-5), B8(-10), B8(-13), B8(-15), B8(-16), B8(-15), B8(-15), B8(-12), B8(-8), B8(-5),
        B8(0), B8(6), B8(13), B8(21), B8(32), B8(43), B12(279), B12(321), B8(77), B12(2035), B12(2046),
        B8(-2), B8(-11), B8(-20), B8(-29), B8(-39), B8(-46), B8(-51), B8(-54), B8(-54), B8(-48), B8(-22),
    } },
    .bone11_y = { BAG2_STREAM(35, 4036), {
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(0), B8(0), B8(0), B8(6), B8(26), B8(26), B12(2046), B12(-2037), B8(2), B8(1), B8(0), B8(-1),
        B8(-1), B8(0), B8(-1), B8(-1), B8(-1), B8(0), B8(0),
    } },
    .bone11_z = { BAG2_STREAM(35, 4009), {
        B8(0), B8(0), B8(1), B8(1), B8(1), B8(2), B8(1), B8(2), B8(1), B8(1), B8(0), B8(0), B8(0), B8(-2),
        B8(-2), B8(-3), B8(-3), B8(-13), B8(19), B8(28), B12(-2043), B12(-2046), B8(0), B8(-2), B8(-3),
        B8(-4), B8(-4), B8(-4), B8(-4), B8(-4), B8(-4), B8(-2), B8(-1),
    } },
    .bone12_x = { BAG2_STREAM(35, 3941), {
        B8(0), B8(5), B8(9), B8(11), B8(13), B8(14), B8(13), B8(13), B8(10), B8(8), B8(4), B8(0), B8(-5),
        B8(-12), B8(-18), B8(-27), B8(-38), B12(-240), B12(-230), B8(7), B8(32), B8(39), B8(40), B8(39),
        B8(40), B8(42), B8(46), B8(49), B8(54), B8(57), B8(56), B8(53), B8(24),
    } },
    .bone12_y = { BAG2_STREAM(33, 4049), {
        B8(0), B8(0), B8(-2), B8(-1), B8(-1), B8(-2), B8(-1), B8(-1), B8(-1), B8(-1), B8(0), B8(0), B8(0),
        B8(1), B8(2), B8(3), B8(4), B8(41), B8(56), B8(12), B8(2), B8(0), B8(-1), B8(-2), B8(-2), B8(-2),
        B8(-4), B8(-6), B8(-7), B8(-7), B8(-9), B8(-7), B8(-4),
    } },
    .bone12_z = { BAG2_STREAM(33, 61), {
        B8(0), B8(-1), B8(-1), B8(-2), B8(-3), B8(-2), B8(-3), B8(-2), B8(-3), B8(-1), B8(-1), B8(0),
        B8(1), B8(2), B8(4), B8(5), B8(7), B8(26), B8(-18), B8(-22), B8(-1), B8(1), B8(3), B8(5), B8(6),
        B8(6), B8(7), B8(7), B8(6), B8(6), B8(4), B8(4), B8(2),
    } },
    .bone13_x = { BAG2_STREAM(38, 366), {
        B8(-2), B8(-19), B8(-42), B8(-44), B8(-22), B8(-23), B8(-20), B8(-17), B8(-16), B8(-14), B8(-11),
        B8(-9), B8(-8), B8(-5), B8(-2), B8(34), B8(97), B8(54), B12(207), B8(-108), B12(-145), B8(-104),
        B8(-79), B12(-131), B8(-70), B12(135), B8(13), B8(96), B12(145), B8(74), B8(-25), B8(-70),
        B8(-28),
    } },
    .bone13_y = { BAG2_STREAM(37, 1619), {
        B8(1), B8(12), B8(26), B8(28), B8(22), B8(23), B8(22), B8(19), B8(17), B8(13), B8(9), B8(5),
        B8(-1), B8(-8), B8(-17), B8(-34), B8(-72), B12(-469), B12(-425), B12(-156), B12(-136), B8(-56),
        B8(-5), B8(14), B8(-18), B8(-44), B8(-60), B8(-55), B8(-74), B8(-77), B8(-52), B8(-27), B8(-8),
    } },
    .bone13_z = { BAG2_STREAM(39, 1779), {
        B8(-8), B8(-12), B8(-3), B8(-5), B8(-17), B8(-14), B8(-13), B8(-12), B8(-8), B8(-7), B8(-6),
        B8(-5), B8(-4), B8(-4), B8(-4), B8(-20), B8(-57), B8(-51), B8(33), B12(-401), B12(-329),
        B12(-194), B12(-153), B12(-161), B12(-124), B8(-10), B8(-52), B8(14), B8(36), B8(1), B8(-31),
        B8(-44), B8(-19),
    } },
    .bone14_x = { BAG2_STREAM(44, 1961), {
        B8(-14), B8(10), B8(71), B8(67), B8(0), B8(3), B8(0), B8(-3), B8(3), B8(0), B8(-3), B8(0), B8(3),
        B8(0), B8(0), B8(-85), B12(-271), B12(-320), B12(1767), B8(-46), B12(192), B12(208), B12(204),
        B12(251), B12(120), B12(-195), B8(-13), B8(-101), B12(-168), B8(-71), B8(62), B12(132), B8(53),
    } },
    .bone14_y = { BAG2_STREAM(35, 2053), {
        B8(1), B8(-1), B8(-4), B8(-1), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(0), B8(0), B8(1), B8(46), B12(134), B12(1523), B8(-28), B8(116), B8(113), B8(83), B8(54),
        B8(6), B8(-16), B8(-3), B8(-23), B8(-57), B8(-31), B8(27), B8(48), B8(16),
    } },
    .bone14_z = { BAG2_STREAM(37, 1998), {
        B8(-8), B8(6), B8(41), B8(38), B8(0), B8(2), B8(0), B8(-2), B8(2), B8(0), B8(-2), B8(0), B8(2),
        B8(0), B8(0), B8(-49), B12(-151), B12(-146), B12(1980), B8(-3), B8(30), B8(69), B8(95), B12(138),
        B8(69), B8(-112), B8(-7), B8(-56), B8(-84), B8(-31), B8(27), B8(65), B8(28),
    } },
    .bone15_x = { BAG2_STREAM(33, 3969), {
        B8(0), B8(0), B8(0), B8(0), B8(1), B8(0), B8(0), B8(1), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(-1), B8(0), B8(-1), B8(-4), B8(-3), B8(-1), B8(-1), B8(-1), B8(-1), B8(-1), B8(-1), B8(-1),
        B8(-2), B8(-1), B8(-1), B8(-1), B8(-1), B8(0), B8(-1),
    } },
    .bone15_y = { BAG2_STREAM(33, 4022), {
        B8(0), B8(2), B8(2), B8(3), B8(4), B8(4), B8(4), B8(4), B8(3), B8(3), B8(1), B8(0), B8(-2),
        B8(-3), B8(-6), B8(-8), B8(-11), B8(-67), B8(-116), B8(-66), B8(-13), B8(-9), B8(-5), B8(-1),
        B8(0), B8(3), B8(3), B8(5), B8(4), B8(5), B8(3), B8(2), B8(0),
    } },
    .bone15_z = { BAG2_STREAM(34, 526), {
        B8(0), B8(2), B8(4), B8(5), B8(6), B8(6), B8(7), B8(6), B8(5), B8(4), B8(2), B8(0), B8(-3),
        B8(-5), B8(-9), B8(-13), B8(-17), B8(-98), B12(-150), B8(-77), B8(-14), B8(-10), B8(-6), B8(-3),
        B8(-1), B8(2), B8(2), B8(4), B8(3), B8(4), B8(2), B8(1), B8(0),
    } },
    .bone16_x = { BAG2_STREAM(39, 3761), {
        B8(0), B8(3), B8(3), B8(3), B8(6), B8(4), B8(5), B8(3), B8(3), B8(3), B8(2), B8(-1), B8(-2),
        B8(-3), B8(-5), B8(-10), B8(-14), B12(-144), B12(1676), B8(35), B12(-1728), B12(285), B12(212),
        B12(121), B8(-60), B8(-117), B8(-65), B8(-24), B8(-21), B8(-14), B8(-7), B8(6), B8(11),
    } },
    .bone16_y = { BAG2_STREAM(36, 2495), {
        B8(0), B8(-4), B8(-6), B8(-7), B8(-9), B8(-9), B8(-9), B8(-7), B8(-6), B8(-5), B8(-3), B8(1),
        B8(3), B8(6), B8(12), B8(17), B8(26), B12(317), B8(-22), B12(-147), B12(857), B8(50), B8(74),
        B8(65), B8(53), B8(63), B8(53), B8(30), B8(22), B8(17), B8(13), B8(9), B8(3),
    } },
    .bone16_z = { BAG2_STREAM(39, 1699), {
        B8(-1), B8(-1), B8(-2), B8(-5), B8(-3), B8(-5), B8(-3), B8(-4), B8(-3), B8(-3), B8(0), B8(-1),
        B8(2), B8(3), B8(6), B8(8), B8(12), B8(-78), B12(-1819), B12(-312), B12(1625), B12(-267),
        B12(-186), B12(-128), B8(-47), B8(-37), B8(-54), B8(-45), B8(-39), B8(-34), B8(-32), B8(-36),
        B8(-21),
    } },
    .bone17_x = { BAG2_STREAM(37, 4049), {
        B8(0), B8(-3), B8(0), B8(3), B8(-3), B8(3), B8(-3), B8(3), B8(0), B8(0), B8(-3), B8(3), B8(0),
        B8(0), B8(-3), B8(3), B8(0), B12(607), B12(-1766), B8(-31), B12(1850), B12(-137), B8(-119),
        B8(-99), B8(58), B8(101), B8(40), B8(6), B8(3), B8(-3), B8(-15), B8(-36), B8(-30),
    } },
    .bone17_y = { BAG2_STREAM(36, 0), {
        B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0), B8(0),
        B8(0), B8(0), B8(0), B12(147), B12(1596), B8(18), B12(-1587), B8(-66), B8(-45), B8(-29), B8(16),
        B8(34), B8(16), B8(3), B8(1), B8(-1), B8(-7), B8(-14), B8(-11),
    } },
    .bone17_z = { BAG2_STREAM(36, 27), {
        B8(0), B8(2), B8(0), B8(-2), B8(2), B8(-2), B8(2), B8(-2), B8(0), B8(0), B8(2), B8(-2), B8(0),
        B8(0), B8(2), B8(-2), B8(0), B12(-319), B12(1964), B8(6), B12(-1990), B8(57), B8(57), B8(52),
        B8(-31), B8(-51), B8(-19), B8(-2), B8(-2), B8(2), B8(7), B8(17), B8(15),
    } },
    .bone18_x = { BAG2_STREAM(36, 2391), {
        B8(1), B8(1), B8(2), B8(3), B8(3), B8(4), B8(3), B8(4), B8(2), B8(2), B8(1), B8(0), B8(-1),
        B8(-3), B8(-5), B8(-7), B8(-10), B8(-66), B12(1924), B12(1978), B12(2032), B8(-14), B8(-14),
        B8(-11), B8(-9), B8(-6), B8(-5), B8(-4), B8(-4), B8(-5), B8(-6), B8(-9), B8(-6),
    } },
    .bone18_y = { BAG2_STREAM(36, 1759), {
        B8(0), B8(-1), B8(-1), B8(-1), B8(-2), B8(-2), B8(-1), B8(-1), B8(-1), B8(-1), B8(0), B8(0),
        B8(0), B8(1), B8(2), B8(3), B8(5), B8(45), B12(-1741), B12(-1998), B12(1729), B8(-60), B8(21),
        B8(113), B8(96), B8(36), B8(2), B8(-20), B8(-36), B8(-43), B8(-42), B8(-28), B8(-4),
    } },
    .bone18_z = { BAG2_STREAM(37, 2703), {
        B8(1), B8(3), B8(5), B8(7), B8(8), B8(9), B8(9), B8(7), B8(7), B8(5), B8(3), B8(0), B8(-4),
        B8(-7), B8(-12), B8(-17), B8(-24), B12(-149), B12(1792), B12(1925), B12(2023), B8(-15), B8(-3),
        B8(2), B8(2), B8(1), B8(2), B8(3), B8(5), B8(5), B8(5), B8(3), B8(0),
    } },
    .align = {0, 0, 0},
    .event_head = { .unk0 = 0, .beats = 4 },
    .beat_marks = {0, 0, 0, 0},
    .events = {
        { BAG2_EVENT_SOUND, 44, 0x2D04 },
        { BAG2_EVENT_HAND, 44, 2100 },
    },
    .events_end = 0,
    .tail = {0, 0, 0, 0, 0, 0},
};
