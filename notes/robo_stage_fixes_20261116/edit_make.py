import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

F = 'tools/robo1_studio.py'
sub(F, '''    assert have == place_retail(), f'{STAGE11} {PLACE:08X}: not the retail Stage11_Place'
''', '''    import hashlib
    assert have == place_retail() or hashlib.sha256(have).hexdigest() == PLACE_V1_SHA256, \\
        f'{STAGE11} {PLACE:08X}: not the retail Stage11_Place or its 2026-11-15 rewrite'
''')
sub(F, '''def place_edits(p):
''', '''PLACE_V1_SHA256 = '54173bb3853c772a77bc0b974047343b0675a1755c97078d11683f3722eae22f'   # 2026-11-15 (x -/+1100)


def place_edits(p):
''')
sub(F, '''    both_giant_edits(p)
''', '''    both_giant_edits(p)
    import stage11_two_giants
    stage11_two_giants.edits(p)            # 2026-11-17: seats, travel box, footsteps and puff for both giants
''')
print('ok')
