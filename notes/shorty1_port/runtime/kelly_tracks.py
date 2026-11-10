"""Kelly (1G)'s two songs on an image with the paged SOUNDTRACK (her own kelly_rt.py jpsong drives the old single row):
Debug Stage Select, P1 Kelly (1G) 03 v the CPU on her stage 20; the US song (track 16) by default, the JP song (track 19)
with g_Save+0x3B bit 0 set in RAM right after the cold boot. No card save."""
import sys, time
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
_boot = T.boot
for name, bit, want in (('US', 0, 16), ('JP', 1, 19)):
    def boot_with(**k):
        _boot(**k)
        v = rt(T.SAVE_BITS, 1)[0]
        call('write_memory', address=hex(T.SAVE_BITS), data=bytes([(v & ~1) | bit]).hex())
    T.boot = boot_with
    T.start_debug_match(cpu=80, obj=4, stage=20)
    reached = T.wait_beat(8)
    T.check(f'Kelly (1G) {name}: dances on stage 20 with track {want}', reached and rt(0x80052684, 1)[0] == want
            and T.player(0)[0] == 25, track=rt(0x80052684, 1)[0], playing=read(0x8008A350, 2), p=T.player(0),
            bits=hex(rt(T.SAVE_BITS, 1)[0]))
    T.save(f'kelly1_{name.lower()}')
T.RESULTS['mode'] = T.MODE = 'kelly_tracks'
T.finish()
