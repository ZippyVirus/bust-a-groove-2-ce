import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

B = 'tools/stage_bonus_bridge.py'
sub(B, '''Gas-O's 14 host values, which needs that. Frida and Hamm are Studio components: the same words are Studio edits
(notes/stage_bonus_bridge_20261109/studio_edits.json). Addresses here are Studio's; the relink moves them.
"""
import struct
''', '''Gas-O's 14 host values, which needs that. Frida and Hamm are Studio components: the same words are Studio edits
(notes/stage_bonus_bridge_20261109/studio_edits.json, and `python tools/stage_bonus_bridge.py --offline | --apply` for
the 2026-11-16 word). Addresses here are Studio's; the relink moves them.

No stage-event camera (NEW CE 2026-11-16, user report "The camera when the Groove bars activate completely breaks in
1st groove stages. Ensure that the camera remains the same when the lottery activates"): the bonus request starts the
group-2 event timeline, and StageEvent_Update (8002FC80, called from the stage pass 8002F1EC) raises
g_StageEventCueChanged (8005FB64) whenever the cue (8005FB46) changes. In the next frame Exe_FrameUpdateA calls this
callback (80013644 -> 8002F1A8 -> slot) and then, at 80013BE4, plays Camera_StartStageEventShot (800180E4) from the
mode/slot/length bytes 8005FBA8/8005FBA1/8005FBAA that only native stage callbacks fill on that flag. Ported stages
never fill them, so the shot was whatever an earlier native stage left (often a slot the ported stage lacks). The
callback now clears the flag in its load-delay slot, so the executable never starts a stage-event shot on a ported
stage; the cue, the -1 lamp sentinel, the doubled measures and the route override do not read it.
"""
import argparse
import json
import struct
''')
sub(B, '''HYPE_VOICE_TICK, BONUS_FLAG, BONUS_REQUEST = 0x8005FC91, 0x8005FBC4, 0x8005FCA0
''', '''HYPE_VOICE_TICK, BONUS_FLAG, BONUS_REQUEST = 0x8005FC91, 0x8005FBC4, 0x8005FCA0
CUE_CHANGED = 0x8005FB64            # g_StageEventCueChanged: 80013BE4 starts a stage-event camera shot when set
STUDIO_STAGES = ('Frida - Stage', 'Hamm - Stage')
''')
sub(B, '''    0x9043FC91,                     # lbu   v1, -0x36f(v0)    g_HypeVoiceTick
    0x00000000,                     # nop
''', '''    0x9043FC91,                     # lbu   v1, -0x36f(v0)    g_HypeVoiceTick
    0xA040FB64,                     # sb    zero, -0x49c(v0)  g_StageEventCueChanged = 0 (2026-11-16: no event camera)
''')
sub(B, '''    prefix[at:at + len(CODE)] = CODE
    return ADDRESS
''', '''    prefix[at:at + len(CODE)] = CODE
    return ADDRESS


def plan():
    """Frida's and Hamm's stages (Studio components) take the same words as the generated stages."""
    import hamm_studio as hs
    p = hs.Plan()
    for name in STUDIO_STAGES:
        old = p.get(name, ADDRESS, len(CODE))
        if old != CODE and struct.unpack_from('<I', old, 8)[0] != 0:
            raise ValueError(f'{name}: 801E1780 is neither the 2026-11-09 bridge nor the current one')
        p.put(name, ADDRESS, CODE, 'Stage bonus bridge: clear g_StageEventCueChanged (no stage-event camera)')
    return p


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--offline', action='store_true', help="write into this checkout's patches/ghidra/edits.json")
    ap.add_argument('--apply', action='store_true', help='canonical Studio (integration, Studio lock)')
    a = ap.parse_args()
    p = plan()
    print(json.dumps(p.changes, indent=1))
    if a.offline:
        import widescreen
        widescreen.write_offline(p)
        print('wrote patches/ghidra/edits.json (offline)')
    if a.apply:
        import hamm_studio as hs
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(hs.request('save_program', project='BAG2CE_Studio', path=path))


if __name__ == '__main__':
    main()
''')

T = 'tools/test_stage_bonus_bridge.py'
sub(T, '''            for tick, want in ((0, 0), (1, 1)):
                c = cpu.CPU()
                c.blob(BASE, body)
                c.put(bonus.HYPE_VOICE_TICK, tick, 1)
                c.run(bonus.ADDRESS)
                self.assertEqual((c.get(bonus.BONUS_REQUEST, 1), c.get(bonus.BONUS_FLAG, 1)), (want, want), f'{name}, tick {tick}')
''', '''            for tick, want in ((0, 0), (1, 1)):
                c = cpu.CPU()
                c.blob(BASE, body)
                c.put(bonus.HYPE_VOICE_TICK, tick, 1)
                c.put(bonus.CUE_CHANGED, 1, 1)
                c.run(bonus.ADDRESS)
                self.assertEqual((c.get(bonus.BONUS_REQUEST, 1), c.get(bonus.BONUS_FLAG, 1)), (want, want), f'{name}, tick {tick}')
                self.assertEqual(c.get(bonus.CUE_CHANGED, 1), 0, f'{name}: no stage-event camera (2026-11-16)')
''')
sub(T, '''            self.assertEqual(address(words, 0, 1), R.linked(bonus.HYPE_VOICE_TICK), name)
''', '''            self.assertEqual(address(words, 0, 1), R.linked(bonus.HYPE_VOICE_TICK), name)
            self.assertEqual(address(words, 0, 2), R.linked(bonus.CUE_CHANGED), name)
''')
print('ok')
