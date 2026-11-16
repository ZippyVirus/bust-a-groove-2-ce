"""Install Frida's parry reflect (tools/frida_fx.py reflect=True) as guarded Studio edits.

NEW CE tool (2026-11-12). Frida's BAG1 wolf effect is generated into her overlays by
build_frida_model.patch_overlay with frida_fx.build(base) (reflect=False), which is what the Studio
baselines of the four Frida character programs hold. The reflect variant (decomp/ports/port_reflect.h,
after native Heat_CheckArrival 801CC860) is installed over it as byte edits, as Hamm's burger is
(tools/hamm_burger.py), so the baselines stay valid:
  +0x18C..   the fx code and its zeroed state (STATE_REFLECT bytes), over the default fx and the dead
             Heat projectile code after it
  +0x38D4    j fx_attack ; nop   (unchanged address, rewritten only if it differs)
  +0x3B88    j fx_frame ; nop    (fx_frame moves)

    python tools/frida_reflect.py            # build, compare with baseline + exported edits, write the plan
    python tools/frida_reflect.py --apply    # also patch the open BAG2CE_Studio programs

Every change carries the current bytes as its guard; a re-run against installed code changes nothing.
"""
import argparse, json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import frida_fx
from hamm_burger import current

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT/'BAG2_build/generated/frida_reflect'
PROGRAMS = {'Frida - Blue - P1': 0x801CC510, 'Frida - Blue - P2': 0x801D3B64,
            'Frida - Green - P1': 0x801CC510, 'Frida - Green - P2': 0x801D3B64}


def writes(base):
    """{overlay offset: bytes} of the reflect build, checked against the region."""
    patch, labels = frida_fx.build(base, reflect=True)
    assert len(patch[frida_fx.OFF_FX]) <= frida_fx.FX_LIMIT
    return patch, labels


def plan_for(name, base):
    state = current(name)
    if state is None:
        return None
    component, cbase, data = state
    assert cbase == base, name
    default, _ = frida_fx.build(base)
    baseline = Path(component['baseline']).read_bytes()
    for off, blob in default.items():
        if baseline[off:off + len(blob)] != blob:
            raise ValueError(f'{name}: baseline +{off:#x} is not frida_fx.build() output; reconcile first')
    patch, labels = writes(base)
    changes = []
    for off, new in sorted(patch.items()):     # one guarded change per block: first to last differing word
        old = bytes(data[off:off + len(new)])
        diff = [i for i in range(len(new)) if old[i] != new[i]]
        if not diff:
            continue
        lo, hi = diff[0] & ~3, (diff[-1] + 4) & ~3
        changes.append(dict(address=f'{base + off + lo:08X}', old=old[lo:hi].hex(), new=new[lo:hi].hex(),
                            disassemble=True))
    return dict(project_path=component['project_path'], changes=changes,
                labels={k: f'{v:08X}' for k, v in labels.items() if k in ('fx_attack', 'fx_frame', 'st')},
                fx_bytes=len(patch[frida_fx.OFF_FX]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args()
    plan = {}
    for name, base in PROGRAMS.items():
        p = plan_for(name, base)
        if p is None:
            print(f'{name}: not in the Studio manifest, skipped')
            continue
        plan[name] = p
        print(f"{name}: {len(p['changes'])} change(s), fx {p['fx_bytes']}/{frida_fx.FX_LIMIT} bytes")
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK/'plan.json').write_text(json.dumps(plan, indent=2) + '\n')
    if args.apply:
        from hamm_studio import request
        for name, p in plan.items():
            if not p['changes']:
                continue
            print(name, request('patch_bytes', project='BAG2CE_Studio', path=p['project_path'],
                                changes=json.dumps(p['changes'])))
            for attempt in range(20):
                try:
                    print(request('save_program', project='BAG2CE_Studio', path=p['project_path'])); break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt == 19: raise
                    time.sleep(1)


if __name__ == '__main__':
    main()
