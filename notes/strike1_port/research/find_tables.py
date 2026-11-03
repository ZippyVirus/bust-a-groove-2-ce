"""Find the per-id overlay tables in the JP exe (words pointing into the JP Strike overlay) and in USA."""
import struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
def scan(exe, lo, hi, label):
    b = exe.read_bytes()
    for off in range(0x800, len(b) - 3, 4):
        w = struct.unpack_from('<I', b, off)[0]
        if lo <= w < hi:
            print(label, f'{0x80010000 + off - 0x800:08X} -> {w:08X}')
scan(ROOT/'extracted/BAG1_JPN/SLPS_012.32', 0x801D5888, 0x801D5888 + 0x1532, 'JP P1')
scan(ROOT/'extracted/BAG1_JPN/SLPS_012.32', 0x801D9340, 0x801D9340 + 0x1532, 'JP P2')
scan(ROOT/'extracted/BAG1_USA/SCUS_942.63', 0x801DA778, 0x801DA778 + 0x1522, 'US P1')
