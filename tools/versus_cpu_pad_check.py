"""VERSUS against the CPU needs only controller 1 (user report 2026-11-20). NEW CE guarded edit, in place.

    python tools/versus_cpu_pad_check.py              # show the plan
    python tools/versus_cpu_pad_check.py --offline    # write it into this checkout's patches/ghidra/edits.json
    python tools/versus_cpu_pad_check.py --apply      # patch and save the live Studio (Game Flow, Main Executable)

User report: "When going into 2 player mode with a cpu, the game pauses and says controller removed."

Retail (read 2026-11-20, both copies the same code, 62 instructions each, only the absolute j targets differ; readable C in
decomp/game_flow/readable/game_flow/flow_pause_sound_gauge.c Pad_ReadPressedCheckConnected):

    Game Flow        80097384..8009747B  Pad_ReadPressedCheckConnected: Pause_CheckOpen (8009747C) opens the pause
                                         when it returns 0; RetryMenu_Draw (80095F90) then draws CONTROLLER REMOVED.
    Main Executable  80035554..8003564B  the same routine, used by the executable's own pause (80034FC8, CANCEL / QUIT /
                                         CONTROLLER REMOVED; reached through a pointer, no direct jal).

    int Pad_ReadPressedCheckConnected(u32 *pressed)
    {
        if (g_GameType == 2) {               // VERSUS: both controllers must be usable pads
            *pressed = PAD_PRESSED(0) | PAD_PRESSED(1);
            return usable(g_PadStatus[0]) && usable(g_PadStatus[1]);
        }
        *pressed = PAD_PRESSED(g_ActiveSide);
        return usable(g_PadStatus[g_ActiveSide]);   // usable: status 0, type 4 (digital) or 7 (analog)
    }

VERSUS with one controller (round 7, decomp/character_select/readable/character_select/versus_cpu.c) makes P2 a CPU
locked for the select and its match (VERSUS_CPU[0] = 2 at 8001F7DE) and ignores controller 2 from then on. The match's
pause check still demanded controller 2, so the match paused on its first frame with CONTROLLER REMOVED.

New (both copies): while VERSUS_CPU[0] is 2 the VERSUS check looks at controller 1 alone (its pressed buttons too, so a
controller 2 plugged in later stays ignored, as in the select). Everything else is unchanged: VERSUS with two
controllers still needs both, the other modes still read g_ActiveSide's. Each global keeps its own lui so
tools/relayout.py relinks the references (g_GameType 8005E6A4, g_ActiveSide 8005FBB8, g_Pad 8005FD60, g_PadStatus
800606FC; VERSUS_CPU sits in the initialised data and does not move). tools/test_versus_cpu_pad_check.py runs the old
and new code on Unicorn for every case.
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
RECEIPT = ROOT / 'decomp/game_flow/versus_cpu_pad_check.json'
# Game Flow's copy (80097384) is compiled C in the combat rebalance pool (decomp/game_flow/match_judge/retry_menu.c
# Pad_PressedConnected, tools/timing_display.py slot), which carries the same rule since the 2026-11-22 merge: only
# the executable's copy is rewritten in place here.
SITES = {'Main Executable': 0x80035554}
WORDS = 62
RETAIL_SHA256 = {'Game Flow': '2633d80684f65d97b9f5a57c07c9ea5d227f86cc1d8583a0d238e07a77b64f11',          # 62 words;
                 'Main Executable': '4650f02ba4e10f1439459b811069a8d5f851233ec4b011b66c84923033c501a6'}    # j targets differ
VERSUS_CPU = 0x8001F7DE

SOURCE = f"""
    lui   v0, 0x8006
    lh    v0, -0x195C(v0)       # g_GameType (8005E6A4)
    lui   t1, 0x8006
    lb    t1, -0x448(t1)        # g_ActiveSide (8005FBB8)
    addiu v1, zero, 2
    bne   v0, v1, count
    addiu t2, zero, 1           # one controller (delay slot)
    lui   t3, {(VERSUS_CPU + 0x8000) >> 16:#x}
    lbu   t3, {((VERSUS_CPU & 0xFFFF) ^ 0x8000) - 0x8000}(t3)    # VERSUS_CPU[0]: 2 = P2 is the locked CPU (versus_cpu.c)
    addu  t1, zero, zero        # VERSUS: from controller 1
    xori  t3, t3, 2
    sltu  t3, zero, t3
    addu  t2, t2, t3            # and controller 2 unless P2 is the CPU
count:
    sll   v0, t1, 3
    lui   v1, 0x8006
    addiu v1, v1, -0x2A0        # g_Pad (8005FD60), 8-byte records
    addu  v1, v1, v0
    sll   v0, t1, 1
    lui   t4, 0x8006
    addiu t4, t4, 0x6FC         # g_PadStatus (800606FC): status | type << 8
    addu  t4, t4, v0
    addu  t5, zero, zero        # pressed
    addiu v0, zero, 1           # every controller usable
loop:
    lhu   t7, 2(v1)
    lhu   t8, 0(t4)
    or    t5, t5, t7
    andi  t7, t8, 0xFF
    bne   t7, zero, bad         # status not 0: missing
    srl   t8, t8, 12
    addiu t7, zero, 4
    beq   t8, t7, next          # digital pad
    addiu t7, zero, 7
    beq   t8, t7, next          # analog pad
    nop
bad:
    addu  v0, zero, zero
next:
    addiu t2, t2, -1
    addiu v1, v1, 8
    bne   t2, zero, loop
    addiu t4, t4, 2
    jr    ra
    sw    t5, 0(a0)
"""


def code(base):
    from frida_extasm import ExtAssembler
    asm = ExtAssembler(base)
    asm.add(SOURCE)
    out = asm.finish()
    if len(out) > WORDS * 4:
        raise ValueError(f'{len(out)} bytes do not fit the {WORDS * 4}-byte routine')
    return out + bytes(WORDS * 4 - len(out))          # the rest: nop


def plan(p):
    receipt = dict(schema=1, source='tools/versus_cpu_pad_check.py', sites={})
    for name, site in SITES.items():
        new = code(site)
        cur = p.get(name, site, WORDS * 4)
        if cur != new and hashlib.sha256(cur).hexdigest() != RETAIL_SHA256[name]:
            raise ValueError(f'{name} {site:08X}: neither retail nor this edit; reconcile it')
        p.put(name, site, new, 'VERSUS against the CPU: the pause check needs controller 1 only', True)
        receipt['sites'][name] = dict(address=f'{site:08X}', size=WORDS * 4, new_sha256=hashlib.sha256(new).hexdigest())
    src = Path(__file__).read_bytes().replace(b'\r\n', b'\n')
    receipt['source_sha256'] = hashlib.sha256(src).hexdigest()
    receipt['retail_sha256'] = RETAIL_SHA256
    return receipt


if __name__ == '__main__':
    import hamm_studio as hs
    p = hs.Plan()
    receipt = plan(p)
    print('pending:', {k: len(v) for k, v in p.changes.items()} or 'none (already applied)')
    if '--offline' in sys.argv:
        import widescreen
        widescreen.write_offline(p)
    elif '--apply' in sys.argv and p.changes:
        from hamm_studio import request
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
    if '--offline' in sys.argv or '--apply' in sys.argv:
        RECEIPT.write_text(json.dumps(receipt, indent=1) + '\n', encoding='utf-8', newline='\n')
        print('receipt:', RECEIPT.relative_to(ROOT))
