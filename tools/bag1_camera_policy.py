"""Reviewed camera policy for mapped Studio directors, not baseline generation.

2026-11-27 (user: "Implement the bag1 camera system and rendering to all 1st Groove stages"): the director keeps BAG1's
own score-gap range (+-12288, three tiers, the third a close-up on the leader). The +-6144 cap of 2026-10-26 (large
BAG2 dancers were cropped) is no longer applied: the ports' dancers are scaled to BAG1 size, and a runtime A/B on
Gas-O's stage with a 20,000-point lead framed the leader as BAG1 does (notes/bag1_floor_analysis_20261127). The
patch list below is kept as the record of what the cap was; score_limit_patches() returns no changes."""
import struct
# Camera-only BAG1 score units. The former cap stopped before the >8192 winner close-up tier.
SCORE_LEAD_LIMIT=0x3000          # BAG1's own clamp (+-12288)
CAPPED_LIMIT=0x1800              # the former CE cap (record)
HAMM_CAMERA=0x801DC1B8   # start of the camera block tools/frida_camera.py builds (Frida: -0xAE0)
CAMERA_BASES={'Hamm - Stage':HAMM_CAMERA,'Frida - Stage':HAMM_CAMERA-0xae0}

def score_limit_patches(stage,camera_base=None):
    """(address, old, new) for the director in a frida_camera.build() block: none since 2026-11-27 (BAG1's range)."""
    if camera_base is None and stage not in CAMERA_BASES:raise ValueError(stage)
    return []


def capped_words(stage,camera_base=None):
    """The former cap: (address, BAG1 word, capped word) of the director in a frida_camera.build() block (by name
    or base). Used to restore BAG1's words where an older build or Studio edit holds the capped ones."""
    if camera_base is None:
        if stage not in CAMERA_BASES:raise ValueError(stage)
        camera_base=CAMERA_BASES[stage]
    delta=camera_base-HAMM_CAMERA
    # The compiler schedules the negative test in three different predecessor
    # paths/delay slots. All must agree; stage11's separate +/-4096 path stays.
    changes=[]
    for address,old,new in [(0x801dc7fc,0x2902d000,0x2902e800),
                            (0x801dc840,0x2902d000,0x2902e800),
                            (0x801dc854,0x2902d000,0x2902e800),
                            (0x801dc85c,0x29023001,0x29021801),
                            (0x801dc864,0x2408d000,0x2408e800),
                            (0x801dc870,0x24083000,0x24081800)]:
        changes.append((address+delta,struct.pack('<I',old),struct.pack('<I',new)))
    return changes
