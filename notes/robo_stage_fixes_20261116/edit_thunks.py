import sys
from pathlib import Path
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

F = 'tools/robo1_studio.py'
p = Path(F)
t = p.read_bytes().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n')
p.write_bytes(t)
sub(F, 'THUNK_WORDS = 8\n', 'THUNK_WORDS = 7                               # 2026-11-17 (8 before: thunk_words_v1)\n')
sub(F, '''def thunk_address(site):
    return MIRROR + 4 * (len(mirror_core()) + THUNK_WORDS * sorted(EXE_SITES).index(site))
''', '''def thunk_address(site, words=None):
    return MIRROR + 4 * (len(mirror_core()) + (words or THUNK_WORDS) * sorted(EXE_SITES).index(site))


def mirror_end():
    """First free word after the thunks (stage11_two_giants.REGION_B starts here)."""
    return MIRROR + 4 * (len(mirror_core()) + THUNK_WORDS * len(EXE_SITES))


def mirror_words_v1():
    """The 2026-11-15 light mirror + 8-word thunks (canonical Studio before this plan)."""
    code = list(mirror_core())
    for site in sorted(EXE_SITES):
        code += thunk_words_v1(site)
    n = (MIRROR_END - MIRROR) // 4
    return b''.join(struct.pack('<I', x) for x in code + [0] * (n - len(code)))
''')
print('ok')
