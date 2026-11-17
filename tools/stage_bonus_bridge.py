"""The per-frame stage callback that keeps the lamp/lottery bonus working on ported stages. NEW CE tool (2026-11-09).

Every native BAG2 stage overlay's update callback (slot 80052F10) contains this sequence (for example Heat's stage
at 801DC8E0, Bi-O's at 801E1248, Kelly's at 801DC3FC):

    if (g_HypeVoiceTick) { g_StageBonusFlag = 1; g_BonusStageRequest = 1; }

Game Flow raises the tick (8005FC91) when a lamp match is ready, on the beat that queues the hype voice; the request
(8005FCA0) makes StageEvent_Update run the stage's group-2 event, which writes -1 to the lamp sentinel 8005FBC5. That
negative sentinel is what starts the eight doubled measures and overrides the campaign route, so a stage without
this sequence shows the lamp match but pays nothing. BAG1 had no such callback, and the ports were installed with an
empty one (Hamm: synthetic finale run 20261108T221835Z_180fe791 kept the sentinel positive for the whole match).

The hype-level half of the native callback (FC90 -> FC93) is deliberately absent: it only drives stage
transformations, which the BAG1 stages do not have. All ported stages load their BAG1 body at 801E17B0 and leave the
zero padding before it unused, so the routine has one address everywhere. Heat (BAG1) and Strike (BAG1) share
Gas-O's 14 host values, which needs that. Frida and Hamm are Studio components: the same words are Studio edits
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

ADDRESS = 0x801E1780
END = 0x801E17B0                    # ported stages' BAG1 body
UPDATE_SLOT = 0x80052F10
HYPE_VOICE_TICK, BONUS_FLAG, BONUS_REQUEST = 0x8005FC91, 0x8005FBC4, 0x8005FCA0
CUE_CHANGED = 0x8005FB64            # g_StageEventCueChanged: 80013BE4 starts a stage-event camera shot when set
STUDIO_STAGES = ('Frida - Stage', 'Hamm - Stage')

WORDS = (
    0x3C028006,                     # lui   v0, 0x8006
    0x9043FC91,                     # lbu   v1, -0x36f(v0)    g_HypeVoiceTick
    0xA040FB64,                     # sb    zero, -0x49c(v0)  g_StageEventCueChanged = 0 (2026-11-16: no event camera)
    0x10600005,                     # beqz  v1, done
    0x3C028006,                     #  lui  v0, 0x8006
    0x24040001,                     # li    a0, 1
    0x3C038006,                     # lui   v1, 0x8006
    0xA044FBC4,                     # sb    a0, -0x43c(v0)    g_StageBonusFlag
    0xA064FCA0,                     # sb    a0, -0x360(v1)    g_BonusStageRequest
    0x03E00008,                     # done: jr ra
    0x00000000,                     # nop
)
CODE = struct.pack(f'<{len(WORDS)}I', *WORDS)
assert ADDRESS + len(CODE) <= END


def install(prefix, base):
    """Write the callback into a stage package's zero padding; its address is the value of slot 80052F10."""
    at = ADDRESS - base
    if any(prefix[at:END - base]):
        raise ValueError('the padding before the BAG1 stage body is not free')
    prefix[at:at + len(CODE)] = CODE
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
