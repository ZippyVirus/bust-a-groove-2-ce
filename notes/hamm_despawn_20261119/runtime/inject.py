"""Install this task's fixes into RAM of a running Hamm-stage match (relinked addresses), for testing before a build:
the object cull (CE_HammStageCull + 8002F314) and the floor (tools/hamm_floor.py blocks + 801E1A74 / 801E2838).
    import inject; inject.install(cull=True, floor=True)"""
import re, struct, sys, shutil
from pathlib import Path
from sboot import *
ROOT = MY.parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(MY.parent)]
import relayout as Rl
import hamm_floor as HF
import stage_cull_edit as SC

SCRATCH = ROOT / 'BAG2_build/generated/hamm/floor_linked'

def linked_floor():
    SCRATCH.mkdir(parents=True, exist_ok=True)
    srcs = []
    for p in HF.SOURCES:
        s = p.read_text()
        s = re.sub(r'G\((\w[\w *]*), 0x([0-9A-Fa-f]{8})\)', lambda m: f'G({m.group(1)}, 0x{Rl.linked(int(m.group(2), 16)):08X})', s)
        q = SCRATCH / p.name; q.write_text(s); srcs.append(q)
    HF.SOURCES, HF.WORK = tuple(srcs), SCRATCH
    pieces, sym = HF.compile_block()
    return pieces, sym

def install(cull=True, floor=True):
    if cull:
        code = bytearray(SC.code())
        # g_StageObject lui/lw pair -> relinked (the final link does this to the Studio edit)
        lin = Rl.linked(0x8008A2C8)
        hi, lo = (lin + 0x8000) >> 16, lin & 0xFFFF
        for i in range(0, len(code), 4):
            w = struct.unpack_from('<I', code, i)[0]
            if w == 0x3C0A8009: struct.pack_into('<I', code, i, 0x3C0A0000 | hi)
            if w == 0x8D4AA2C8: struct.pack_into('<I', code, i, 0x8D4A0000 | lo)
        call('write_memory', address=hex(SC.ROUTINE), data=bytes(code).hex())
        for a, old, new, why in SC.edits()[:1]:
            call('write_memory', address=hex(a), data=new.hex())
    if floor:
        pieces, sym = linked_floor()
        for sec, a in (('.eye', HF.EYE), ('.pre', HF.PRE), ('.far', HF.FAR)):
            call('write_memory', address=hex(a), data=pieces[sec].hex())
        call('write_memory', address=hex(HF.LOW), data=pieces['.low'].hex())
        call('write_memory', address=hex(HF.BLOCK), data=pieces['.block'].hex())
        j = lambda op, a: struct.pack('<I', op << 26 | (a >> 2) & 0x3FFFFFF)
        call('write_memory', address=hex(0x801E1A74), data=(j(2, sym['CE_HammFloorDepth']) + bytes(4)).hex())
        call('write_memory', address=hex(0x801E2838), data=j(3, sym['CE_HammFloorEntry']).hex())

if __name__ == '__main__':
    install()
