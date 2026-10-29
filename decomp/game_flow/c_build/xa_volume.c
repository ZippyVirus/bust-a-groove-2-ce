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
 * its own track's byte. Frida's stage (own loader, track 29) is not in the
 * added-stage list and keeps stage 0's byte: her song is within the native
 * level range, and the slot has no room for a callback comparison. Ported songs are quieter than native ones (measurements:
 * notes/song_volume_20261026/HANDOFF.md and notes/pinky_port/PORTING_LOG.md),
 * and their bytes in 80048E70 are raised accordingly (Studio data edits).
 */
#include "../readable/bag2_game_flow_types.h"
#define R(type, addr) (*(volatile type *)(addr))

/* Two lui bases, as retail addresses these (the slot has no room for a
 * lui/ori pair per global). Offsets: 80048E70 volume bytes, 80052684
 * g_AddedStageTrack (added_stages.c), 80052F44 installed stage draw callback;
 * 8008A332 master volume, 8008A35C applied volume. */
#define BASE_8005(name) u8 *name = (u8 *)0x80050000; __asm__("" : "+r"(name))
#define BASE_8009(name) u8 *name = (u8 *)0x80090000; __asm__("" : "+r"(name))

void Xa_ApplyCdMixVolume(int volume);

void Xa_ApplyTrackVolume(int request)
{
    BASE_8005(lo);
    BASE_8009(hi);
    u32 track = request & 0xFF, added, volume;

    if ((track & ~0x10u) == 0) {
        /* AddedStage_Load clears g_AddedStageTrack on every stage load and sets
         * it only when it installs an added stage. */
        added = lo[0x2684];
        if (added)
            track = added;
    }
    volume = (u32)hi[0x8A332 - 0x90000] * (lo - 0x7190)[track];
    /* volume / 127 for volume <= 255 * 255, as retail's reciprocal multiply */
    volume = (u32)(((unsigned long long)volume * 0x81020409u) >> 38);
    hi[0x8A35C - 0x90000] = volume;
    Xa_ApplyCdMixVolume(volume & 0xFF);
}
