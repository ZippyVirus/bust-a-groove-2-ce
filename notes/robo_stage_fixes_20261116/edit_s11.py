import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

F = 'tools/stage11_two_giants.py'
sub(F, '''    lhu v0, 0x6812(t1)
    lhu v1, {lo(stash) + 4}(t2)
    sh v0, {lo(stash) + 4}(t2)
    jr ra
    sh v1, 0x6812(t1)
''', '''    lhu v0, 0x6812(t1)
    lhu v1, {lo(stash) + 4}(t2)
    sh v0, {lo(stash) + 4}(t2)
    sh v1, 0x6812(t1)
    lhu v0, {PUFF_COUNTER - 0x801E0000}(t1)
    lhu v1, {lo(stash) + 8}(t2)
    sh v0, {lo(stash) + 8}(t2)
    jr ra
    sh v1, {PUFF_COUNTER - 0x801E0000}(t1)
''')
sub(F, '''    region_a = code_a + bytes(8)
''', '''    region_a = code_a + bytes(12)                    # stash: 801E6814/16, 801E6812, parity, 801E65CC
''')
sub(F, '''    """frame() and swap() (REGION_B). stash: word = the other giant's 801E6814/16, halfword = its 801E6812, halfword =
    parity (the giant served this frame)."""''', '''    """frame() and swap() (REGION_B). stash: word = the other giant's 801E6814/16, halfword = its 801E6812, halfword =
    parity (the giant served this frame), halfword = its puff counter 801E65CC."""''')
sub(F, '''UPDATE, FEET = 0x801DB990, 0x801E5570
''', '''UPDATE, FEET, PUFF_COUNTER = 0x801DB990, 0x801E5570, 0x801E65CC
PUFF_POS, PUFF_POS_END = 0x801DB954 + 0x200, 0x801DBB78   # 801DBB54..801DBB77: the puff's position (9 words)
''')
sub(F, '''def frame_call_word():''', '''def puff_retail():
    """801DBB54..801DBB77 retail: (x, x, x) from the giant's anchor x (+0x14B8 low half)."""
    return struct.pack('<9I', 0x948314B8, 0, 0xA7A30010, 0x948214B8, 0, 0xA7A20012, 0x948314B8, 0, 0xA7A30014)


def puff_words():
    """The puff at the giant's drawn feet: (3.2 x anchor x, 0 = water, anchor z). NEW CE 2026-11-17 (retail's (x, x, x)
    put it 3.2x nearer the centre and as high above the water as the giant stood from the centre; its one giant
    stands near 0, where both agree)."""
    return assemble(PUFF_POS, \'\'\'
    lw v1, 0x14B8(a0)
    ori v0, zero, 0x3333
    mult v1, v0
    lw v0, 0x14C0(a0)
    sh zero, 18(sp)
    sh v0, 20(sp)
    mflo v1
    sra v1, v1, 12
    sh v1, 16(sp)
\'\'\')[0]


def frame_call_word():''')
sub(F, '''    have = p.get(STAGE11, FRAME_CALL, 4)
    new = frame_call_word()''', '''    have = p.get(STAGE11, PUFF_POS, PUFF_POS_END - PUFF_POS)
    if have != puff_words():
        assert have == puff_retail(), f'{PUFF_POS:08X}: not the retail puff position'
        p.put(STAGE11, PUFF_POS, puff_words(), 'stage 11 giant puff at the drawn feet (NEW CE, stage11_two_giants.py)', True)
    have = p.get(STAGE11, FRAME_CALL, 4)
    new = frame_call_word()''')
print('ok')
