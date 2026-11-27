"""BAG1's win, lose and Fever cameras in the two ported stages that live in Studio (NEW CE tool,
2026-11-02, user requests). The event handlers of BAG1's director (BAG1 80018CB4..800196AF) come back
into their camera blocks; tools/frida_camera.py keeps them in every stage it builds from now on, so
Pinky, Gas-O and Heat (BAG1) get them from their builders.

  Frida:  block 801DB6D8; handlers back in place, in the zero range they left.
  Hamm:   block 801DC1B8; his camera C occupies that range, so they go to HAMM_EVENTS, the start of
          the dead camera copy at the end of his package (his baseline's: nothing references it
          since added_stages.hamm_call uses the installed call), below the VS stack limit.

Guarded: every byte outside the handlers and the director's two entries must already equal the build
apart from the score-cap immediates tools/bag1_camera_policy.py owns; nothing else is written.

    python tools/bag1_event_camera.py          # plan and report
    python tools/bag1_event_camera.py --apply  # import (hold the Studio lock)
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import frida_camera as fc

FRIDA, FRIDA_BASE = 'Frida - Stage', 0x801DB6D8
HAMM, HAMM_BASE, HAMM_EVENTS = 'Hamm - Stage', 0x801DC1B8, 0x801E8B58
JUMP_SITE = 0x800189C4         # the director's `j 80018CB8` (and its delay slot `lui v0`)
LIMIT = 0x801E9DA4             # nothing above Gas-O's end is proven safe in VS (docs/PORTING_BAG1.md)


def block(base, timing, events_at=None):
    blob, _, report = fc.build(base, timing, events_at=events_at)
    return blob[:fc.END - fc.START], bytes.fromhex(report['events_code'])


def expected():
    import hamm_stage
    frida = block(FRIDA_BASE, None)
    hamm = block(HAMM_BASE, hamm_stage.chart()[1], HAMM_EVENTS)
    if HAMM_EVENTS + len(hamm[1]) > LIMIT:
        raise ValueError('Hamm events run past the VS limit')
    return frida, hamm


def changes(p):
    """[(component, address, new bytes)] from the current exports."""
    (fcode, _), (hcode, hevents) = expected()
    out = []
    for name, base, code in ((FRIDA, FRIDA_BASE, fcode), (HAMM, HAMM_BASE, hcode)):
        at = lambda old: base + old - fc.START
        site, n = fc.EVENTS_START - fc.START, fc.EVENTS_END - fc.EVENTS_START
        # The jump AND its delay slot (2026-11-11): the slot's `lui v0` is the high half of the flags
        # word the handlers read first (80068704 -> extras). The frozen baselines had no handlers, so
        # the slot kept BAG1's 0x8007 and the handlers read 8006xxxx instead: Hamm's word there is
        # 0xFFFFFFFF, so every return to the duo shot ran the win/lose handler and stopped the
        # director (camera frozen after each solo, user report 2026-11-10); Frida's is 0 (harmless).
        out.append((name, at(JUMP_SITE), code[JUMP_SITE - fc.START:JUMP_SITE - fc.START + 8]))
        if name == FRIDA:
            out.append((name, at(fc.EVENTS_START), code[site:site + n]))
        else:
            out.append((name, at(fc.EVENTS_START), code[site:site + 8]))
        # 2026-11-27 (BAG1_CAMERA.md items 6/7): BAG1's dancer offset helper in the dead mode-3 range, the director's
        # calls to it, and the nop'd mode-3 dispatch (the event handlers' calls come with the handlers above)
        lo = fc.OFFSET_AT - fc.START
        out.append((name, at(fc.OFFSET_AT), code[lo:fc.OFFSET_END - fc.START]))
        for pc in (*fc.OFFSET_CALLS, fc.MODE3_CALL):
            out.append((name, at(pc), code[pc - fc.START:pc - fc.START + 4]))
    out.append((HAMM, HAMM_EVENTS, hevents))
    return out


def plan():
    from hamm_studio import Plan
    p = Plan()
    done = 0
    for name, address, new in changes(p):
        old = p.get(name, address, len(new))
        if old != new:
            p.put(name, address, new, f'BAG1 win/lose/Fever camera ({len(new)} bytes)', True)
            done += len(new)
    print('camera event edits:', done, 'bytes')
    return p


if __name__ == '__main__':
    plan_ = plan()
    if '--offline' in sys.argv and plan_.changes:          # 2026-11-27: this checkout's edits.json (no Studio)
        import widescreen
        widescreen.write_offline(plan_)
        print('wrote patches/ghidra/edits.json (offline)')
    if '--apply' in sys.argv:
        from hamm_studio import request
        for name, edits in plan_.changes.items():
            path = next(c['project_path'] for c in plan_.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in edits])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
