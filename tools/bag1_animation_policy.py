"""Shared asset policy for BAG1 dancers hosted by a native BAG2 identity.

Keep the frozen ROLE/SLOT alias ABI. Substitute clips in its existing physical
slots, rather than regenerating the overlay's node-map code or borrowing host
victories. BAG2 logical 140..142 resolves to physical 94..96; losses 150..152
resolve to 98..100 (Actor_RequestClip, 80028090).
"""
RESULT_CLIPS = {94:79, 95:77, 96:78, 98:80, 99:80, 100:81}

def own_result(index):
    return RESULT_CLIPS.get(index)
