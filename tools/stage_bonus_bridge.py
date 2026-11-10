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
(notes/stage_bonus_bridge_20261109/studio_edits.json). Addresses here are Studio's; the relink moves them.
"""
import struct

ADDRESS = 0x801E1780
END = 0x801E17B0                    # ported stages' BAG1 body
UPDATE_SLOT = 0x80052F10
HYPE_VOICE_TICK, BONUS_FLAG, BONUS_REQUEST = 0x8005FC91, 0x8005FBC4, 0x8005FCA0

WORDS = (
    0x3C028006,                     # lui   v0, 0x8006
    0x9043FC91,                     # lbu   v1, -0x36f(v0)    g_HypeVoiceTick
    0x00000000,                     # nop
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
