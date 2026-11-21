"""(Copy for the 2026-11-17 parry audit, with Capoeira and Robo-Z (BAG1) added.) Where each port's PortPair (decomp/ports/port_reflect.h) lives in its P1 / P2 overlay: the state struct's
linked address (nm) + offsetof(struct, R) from a probe compiled with the port's own source. Frida: st + 0x58."""
import json, subprocess, sys, tempfile
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))

C_PORTS = {   # port name -> (overlay module, source, state symbol)
    'Gas-O': ('gaso_overlay', 'decomp/gaso/overlay/gaso_attack.c', 'G'),
    'Heat (BAG1)': ('heat1_overlay', 'decomp/heat1/overlay/heat1_attack.c', 'G'),
    'Strike (BAG1)': ('strike1_overlay', 'decomp/strike1/overlay/strike1_attack.c', 'G'),
    'Burger Dog': ('bdog_overlay', 'decomp/bdog/overlay/bdog_burger.c', 'B'),
    'Kelly (BAG1)': ('kelly1_overlay', 'decomp/kelly1/overlay/kelly1_attack.c', 'K'),
    'Shorty (BAG1)': ('shorty1_overlay', 'decomp/shorty1/overlay/shorty1_attack.c', 'S'),
    'Hiro (BAG1)': ('hiro1_overlay', 'decomp/hiro1/overlay/hiro1_attack.c', 'S'),
    'Kitty-N (BAG1)': ('kittyn1_overlay', 'decomp/kittyn1/overlay/kittyn1_attack.c', 'S'),
    'Pinky': ('pinky_overlay', 'decomp/pinky/overlay/pinky_tarot.c', 'T'),
    'Capoeira (BAG1)': ('capoeira1_overlay', 'decomp/capoeira1/overlay/capoeira1_beam.c', 'S'),   # 2026-11-17 audit
    'Robo-Z (BAG1)': ('robo1_overlay', 'decomp/robo1/overlay/robo1_attack.c', 'S'),
}


def offsetof(source, symbol, flags):
    from ce_c_functions import toolchain
    gcc = str(toolchain()['gcc'])
    with tempfile.TemporaryDirectory() as tmp:
        probe = Path(tmp) / 'probe.c'
        probe.write_text(f'#include "{(ROOT / source).as_posix()}"\n'
                         f'const unsigned reflect_offset = __builtin_offsetof(__typeof__({symbol}), R);\n')
        asm = Path(tmp) / 'probe.s'
        subprocess.run([gcc, *[f for f in flags if f not in ('-Wall', '-Werror')], '-I', str((ROOT / source).parent),
                        '-S', str(probe), '-o', str(asm)], check=True)
        text = asm.read_text().split('reflect_offset:')[1]
        return int(text.split('.word')[1].split()[0], 0)


def addresses():
    out = {}
    for name, (mod, source, symbol) in C_PORTS.items():
        O = __import__(mod)
        off = offsetof(source, symbol, O.FLAGS)
        out[name] = {f'{base:08X}': O.link_side(base)[1][symbol] + off for base in O.BASES}
    import hamm_burger as H, frida_fx
    off = offsetof('decomp/hamm/hamm_burger.c', 'B', H.FLAGS)
    out['Hamm'] = {f'{b:08X}': H.compile_at(b)[2]['B'] + off for b in (0x801CC510, 0x801D3B64)}
    out['Frida'] = {f'{b:08X}': frida_fx.build(b, reflect=True)[1]['st'] + 0x58 for b in (0x801CC510, 0x801D3B64)}
    return out


if __name__ == '__main__':
    a = addresses()
    (Path(__file__).parent / 'pair_addr.json').write_text(json.dumps({k: {b: f'{v:08X}' for b, v in d.items()}
                                                                     for k, d in a.items()}, indent=1) + '\n')
    for k, d in a.items():
        print(k, {b: hex(v) for b, v in d.items()})
