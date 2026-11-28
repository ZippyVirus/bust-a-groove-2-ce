"""Build disposable flat RAM images of retail BAG1 USA for headless Ghidra (floor/environment study, 2026-11-27).

Read-only on game data. Each image = SCUS_942.63 text at 80010000 + one stage overlay (STAGEE/ST_<stem>.DFS child 0,
loaded at 801E17B0, BSS zero-filled), written as raw bytes based at 80010000.

    python build_images.py OUTDIR [STEM ...]      (default stems: HAM KERY HEAT SYOW)
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
OVL_BASE = 0x801E17B0
STEMS = ('HEAT', 'STRI', 'FRIE', 'HAM_', 'KERY', 'SYOW', 'PINK', 'KITY', 'HIRO', 'GAS_', 'KAPO', 'ROBO', 'PET_', 'SHOP')


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]


def main():
    out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
    stems = sys.argv[2:] or ['HAM', 'KERY', 'HEAT', 'SYOW']
    e = EXE.read_bytes()
    text = e[0x800:]
    for stem in stems:
        d = kids((ROOT / f'extracted/BAG1_USA/STAGEE/ST_{stem}.DFS').read_bytes())[0]
        size, bss = struct.unpack_from('<II', d, 4)
        body = d[12:12 + size] + bytes(-size % 4 + bss + 16)
        img = bytearray(OVL_BASE - 0x80010000 + len(body))
        img[:len(text)] = text
        img[OVL_BASE - 0x80010000:] = body
        sid = STEMS.index(stem.ljust(4, '_'))
        draw = struct.unpack_from('<I', e, 0x80056D7C - 0x80010000 + 0x800 + 4 * sid)[0]
        init = struct.unpack_from('<I', e, 0x80058FC4 - 0x80010000 + 0x800 + 4 * sid)[0]
        (out / f'bag1_{stem}.bin').write_bytes(img)
        print(f'{stem}: id {sid} size {size:#x} bss {bss:#x} end {OVL_BASE + size + bss:#x} DRAW {draw:#x} INIT {init:#x}')


if __name__ == '__main__':
    main()
