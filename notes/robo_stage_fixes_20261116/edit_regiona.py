import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

F = 'tools/stage11_two_giants.py'
sub(F, '''REGION_A = (0x801DB46C, 0x801DB4C8)   # zero tail of the rewritten INIT view block (robo1_studio.view_words)
''', '''# The rewritten INIT view block (robo1_studio.view_words) falls through its zero tail to 801DB4C8 (runtime 2026-11-17:
# code placed there ran at stage load and hung it). REGION_A starts with `j 801DB4C8; nop`, the code after it.
VIEW_TAIL, VIEW_END = 0x801DB46C, 0x801DB4C8
REGION_A = (VIEW_TAIL + 8, VIEW_END)
''')
sub(F, '''    for (start, end), code in ((REGION_A, b['region_a']), (b['region_b'], b['frame'])):''',
    '''    skip = struct.pack('<II', 0x08000000 | (VIEW_END >> 2) & 0x3FFFFFF, 0)
    have = p.get(STAGE11, VIEW_TAIL, 8)
    if have != skip:
        assert have == bytes(8), f'{VIEW_TAIL:08X}: view block tail not free'
        p.put(STAGE11, VIEW_TAIL, skip, 'stage 11 INIT view block: jump over the two-giant helpers (NEW CE)', True)
    for (start, end), code in ((REGION_A, b['region_a']), (b['region_b'], b['frame'])):''')
print('ok')
