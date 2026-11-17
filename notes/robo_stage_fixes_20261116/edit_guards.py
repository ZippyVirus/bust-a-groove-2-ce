import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

F = 'tools/robo1_studio.py'
sub(F, '''def stage11_view_edits(p):
    have = p.get(STAGE11, INIT_BLOCK, INIT_BLOCK_END - INIT_BLOCK)
    new = view_words()
    if have == new:
        return
''', '''def stage11_view_edits(p):
    import stage11_two_giants as two
    have = p.get(STAGE11, INIT_BLOCK, INIT_BLOCK_END - INIT_BLOCK)
    new = view_words()
    used = two.REGION_A[0] - INIT_BLOCK               # 2026-11-17: the zero tail belongs to stage11_two_giants
    if have[:used] == new[:used] and not any(new[used:]):
        return
''')
sub(F, '''    have = p.get(STAGE11, MIRROR, MIRROR_END - MIRROR)
    new = mirror_words()
    if have != new:
        o = MIRROR - 0x801DB1B8
''', '''    have = p.get(STAGE11, MIRROR, MIRROR_END - MIRROR)
    new = mirror_words()
    used = mirror_end() - MIRROR                      # 2026-11-17: the zero tail belongs to stage11_two_giants
    if have[:used] != new[:used]:
        o = MIRROR - 0x801DB1B8
''')
print('ok')
