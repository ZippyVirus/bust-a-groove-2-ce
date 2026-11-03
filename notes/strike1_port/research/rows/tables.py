"""Dump the retail row tables (exe and Stage Play overlay)."""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import modules
mods = {n.split(' [')[0]: (b, d) for n, b, d in modules.retail()}

def mem(name, a, n):
    b, d = mods[name]
    return d[a - b:a - b + n]

def u16s(name, a, n):
    return list(struct.unpack_from(f'<{n}H', mem(name, a, 2 * n)))

def u32s(name, a, n):
    return list(struct.unpack_from(f'<{n}I', mem(name, a, 4 * n)))

if __name__ == '__main__':
    E = 'Main Executable'
    for nm, a, n in (('mode 80052CBC', 0x80052CBC, 9), ('CharAnimBlock 80056704', 0x80056704, 36),
                     ('CharOverlayRows 80056778', 0x80056778, 72), ('ending host 80056808', 0x80056808, 36 + 18 + 18),
                     ('CharModelRows 80056850', 0x80056850, 72), ('800568E0', 0x800568E0, 24),
                     ('80056910', 0x80056910, 36), ('stage 80056958', 0x80056958, 14), ('stage rand 80056974', 0x80056974, 3),
                     ('LoadPortraits 80056990', 0x80056990, 36), ('after 800569D8', 0x800569D8, 24)):
        print(nm, u16s(E, a, n))
    S = 'Stage Play'
    ptrs = u32s(S, 0x80099BDC, 19)
    print('StagePlay 80099BDC ptrs', [hex(p) for p in ptrs])
    for i, p in enumerate(ptrs):
        if 0x8008F6C0 <= p < 0x800A0000:
            print('  id', i, hex(p), u16s(S, p, 24))
    print('StagePlay 80099C24 [?][6]', [u16s(S, 0x80099C24 + 12 * i, 6) for i in range(14)])
