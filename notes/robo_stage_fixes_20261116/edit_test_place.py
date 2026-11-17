import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

F = 'tools/test_robo1_studio.py'
sub(F, '''        mu.emu_start(S.PLACE, 0x80001000, count=2000)
        return calls
''', '''        actors = (0x80170000, 0x80178000)                 # 2026-11-17: the seats are written to the actors
        mu.mem_write(0x80060E30 & 0x1FFFFFFF, struct.pack('<IIII', actors[0], 0, actors[1], 0))
        mu.emu_start(S.PLACE, 0x80001000, count=2000)
        self.seats = [(struct.unpack('<i', mu.mem_read((0x80060CC8 + 0x98 * k + 0x28) & 0x1FFFFFFF, 4))[0],
                       struct.unpack('<i', mu.mem_read((a + 0x14B8) & 0x1FFFFFFF, 4))[0],
                       struct.unpack('<i', mu.mem_read((a + 0x1524) & 0x1FFFFFFF, 4))[0]) for k, a in enumerate(actors)]
        return calls
''')
sub(F, '''            ident = (0x1000, 0, 0x1000, 0, 0x1000)
            self.assertEqual(calls, [(0, ident + (-S.BOTH_X, -0x1B8, 0)), (1, ident + (S.BOTH_X, -0x1B8, 0))])
''', '''            ident = (0x1000, 0, 0x1000, 0, 0x1000)
            # 2026-11-17 (stage11_two_giants): base matrix x 0; each giant seated in ctrl+0x28, anchor and spawn
            self.assertEqual(calls, [(0, ident + (0, -0x1B8, 0)), (1, ident + (0, -0x1B8, 0))])
            import stage11_two_giants as T
            self.assertEqual(self.seats, [(-T.SEAT_X,) * 3, (T.SEAT_X,) * 3])
''')
print('ok')
