import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

F = 'tools/robo1_studio.py'
sub(F, '''    labels['both'] = pc()
    code += [_i(9, ZERO, V0, -BOTH_X), _i(43, SP, V0, 0x44), _r(0, ZERO, ZERO, A0, 0, 0x21), jal(SET_BASE),
             _i(9, SP, A1, 0x30),
             _i(9, ZERO, V0, BOTH_X), _i(43, SP, V0, 0x44), _i(9, ZERO, A0, 1), jal(SET_BASE), _i(9, SP, A1, 0x30)]
    jl('epi')
    code.append(0)
''', '''    labels['both'] = pc()
    # 2026-11-17 (stage11_two_giants): base matrix x 0 for both giants, each seated in its own position fields
    # (was: base matrix x -/+BOTH_X). The arm ends with `j epi`, fixed below like the other jumps.
    import stage11_two_giants as two
    seat = two.seat_words(pc(), SET_BASE, PLACE)
    code += list(struct.unpack(f'<{len(seat) // 4}I', seat))
    fix.append((len(code) - 2, 'j', 0, 0, 'epi'))
''')
print('ok')
