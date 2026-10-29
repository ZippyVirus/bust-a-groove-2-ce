"""Reviewed camera policy for mapped Studio directors, not baseline generation."""
import struct
# Camera-only BAG1 score units. Stops before the >8192 winner close-up tier.
SCORE_LEAD_LIMIT=0x1800
HAMM_CAMERA=0x801DC1B8   # start of the camera block tools/frida_camera.py builds (Frida: -0xAE0)
CAMERA_BASES={'Hamm - Stage':HAMM_CAMERA,'Frida - Stage':HAMM_CAMERA-0xae0}

def score_limit_patches(stage,camera_base=None):
    """(address, old, new) for the director in a frida_camera.build() block: a mapped stage by
    name, or any block by its base (Pinky's stage, tools/pinky_stage.py)."""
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
