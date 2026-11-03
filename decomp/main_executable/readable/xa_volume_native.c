/* Original retail BAG2 80035BE0..80035C47. Readable analysis only.
 * Native bytes were inspected instruction-by-instruction 2026-11-03. CE moves
 * the native volume table80056BC8 to80048E70 and replaces this body with its
 * bounded routing implementation in game_flow/c_build/xa_volume.c.
 */
typedef unsigned char u8;
typedef unsigned int u32;
void Xa_ApplyCdMixVolume(int volume);
void Retail_Xa_ApplyTrackVolume(u32 request)
{
    u32 master=*(u8 *)0x8008A332;
    u32 applied=(master*((u8 *)0x80056BC8)[request&255])/127;
    *(u8 *)0x8008A35C=(u8)applied;
    Xa_ApplyCdMixVolume(applied&255);
}
