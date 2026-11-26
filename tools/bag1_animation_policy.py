"""Shared asset policy for BAG1 dancers hosted by a native BAG2 identity.

Keep the frozen ROLE/SLOT alias ABI. Substitute clips in its existing physical
slots, rather than regenerating the overlay's node-map code or borrowing host
victories. BAG2 logical 140..142 resolves to physical 94..96; losses 150..152
resolve to 98..100 (Actor_RequestClip, 80028090).
"""
RESULT_CLIPS = {94:79, 95:77, 96:78, 98:80, 99:80, 100:81}
# Win poses are logical 140 + rand() % WinPoseCount[id] (Game Flow MatchEnd_DecideWinner) = physical 94, 95, ...
# A port has exactly these three BAG1 victories; a template count of 4 (BAG2 Hiro) also asked for 97, which the
# frozen role map fills with BAG1 clip 0, the basic step ("Hiro (1G) won but only did his idle shuffle", 2026-11-25).
WIN_SLOTS = tuple(sorted(i for i in RESULT_CLIPS if 94 <= i < 98))
WIN_POSES = len(WIN_SLOTS)

def own_result(index):
    return RESULT_CLIPS.get(index)
