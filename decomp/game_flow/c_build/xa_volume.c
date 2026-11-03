/* Enabled C, in place: Xa_ApplyTrackVolume (Main 80035BE0, 0x68 bytes).
 *
 * Retail: applied CD-mix volume = master (8008A332) * per-track byte
 * (80048E70[request]) / 127, stored at 8008A35C and sent to the CD mixer
 * (Xa_ApplyCdMixVolume 800359A0). The match calls it with the stage's music
 * request (Game Flow 800987B8 / 8009DD40) before Xa_Play, whose route hook
 * (80038E80) only then swaps host stage 0's request for an added stage's own
 * track. So every ported song played at stage 0's byte (170) and the ported
 * tracks' own bytes were never read.
 *
 * CE: for request 0 or Dance View's 16, an installed added stage (Hamm,
 * Pinky: g_AddedStageTrack != 0, the track the route hook will play) reads
 * its own track's byte. Frida's installed pre-draw callback selects her own track29 byte as well. Ported songs are quieter than native ones (measurements:
 * notes/song_volume_20261026/HANDOFF.md and notes/pinky_port/PORTING_LOG.md),
 * and their bytes in 80048E70 are raised accordingly (Studio data edits).
 */
/* New CE implementation. The o32 body tail-jumps to the native mixer,
 * preserving its caller's ra. Bounded inline MIPS keeps the Frida selection
 * and exact division in the original104-byte slot. The equivalent control
 * flow is: if request0/16, use added track, else Frida29 when installed;
 * applied=(master*trackByte)/127; store its low byte and pass that to mixer.
 * R3000: two instructions separate mflo from the next HI/LO writer. Loads
 * likewise have a full intervening instruction before their first use.
 * Original retail C is decomp/main_executable/readable/xa_volume_native.c.
 */
#include "../readable/bag2_game_flow_types.h"
void Xa_ApplyTrackVolume(int request)
{
 register u32 track __asm__("a0")=(u32)request;
 __asm__ volatile(
 ".set push\n.set noreorder\n"
 "andi %0,%0,255\nandi $8,%0,239\nbnez $8,1f\nlui $2,0x8005\n"
 "lbu $8,0x2684($2)\nlw $9,0x2f44($2)\nbnez $8,2f\nlui $10,0x801d\n"
 "ori $10,$10,0xb214\nbne $9,$10,1f\naddiu $8,$0,29\n"
 "2: addu %0,$8,$0\n"
 "1: addu $2,$2,%0\nlbu %0,-0x7190($2)\nlui $3,0x8009\n"
 "lbu $2,-0x5cce($3)\naddiu $8,$0,127\nmultu %0,$2\nmflo %0\n"
 "nop\nnop\ndivu $0,%0,$8\nmflo %0\nsb %0,-0x5ca4($3)\n"
 "j 0x800359a0\nandi %0,%0,255\n.set pop\n"
 : "+r"(track) : : "v0","v1","t0","t1","t2","hi","lo","memory");
 __builtin_unreachable();
}
