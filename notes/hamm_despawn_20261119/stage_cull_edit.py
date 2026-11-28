"""RETIRED 2026-11-27: tools/bag1_shared_camera.py restored the retail origin test (8002F314, FUN_8004BD18); do
not re-apply. Original description:

Hamm's stage: every stage object whose origin is in the depth window is drawn (NEW CE CODE, 2026-11-19).

Guarded Main Executable edits (Studio addresses), written into this checkout's patches/ghidra/edits.json
(`--offline`) or applied to live Studio (`--apply`). Evidence: notes/hamm_despawn_20261119/HANDOFF.md.

Retail Exe_FrameUpdateB (8002F1EC, readable decomp/main_executable/readable/stage_visibility.c) drops a stage object
when its ORIGIN's projection sets any GTE error bit (x/y beyond +-1024) or lies more than r = K/otz outside the
picture. Hamm's restaurant is a BAG1 stage whose walls, counter front and burger stack reach far from their origins;
BAG1 used the same test (BAG1 USA 80037AF4, K = 0xC0000 on every stage, table 80056D4C) but its camera director never
looked from the angles BAG2's cameras use, so on Hamm's stage whole walls and the counter front vanish.

CE_HammStageCull (8004BD18, the unreferenced PsyQ routine FUN_8004BD18, 120 bytes; free again since the WIDESCREEN
edge cull that used it was removed the same day) is called where retail has the load-delay nop at 8002F314:
  if (kind == 0 && g_StagePreDraw[0] == 801DB6B8 (the BAG1 ports' draw wrapper) &&
      *(u32 *)801DB704 == jal 801E2164 (Hamm's DRAW: unique among the 231 overlays of BUST2.BIN)) {
      flag = 0;  K = 0x10000000;          // the caller's range test (r = K / otz >= 64,000 px) always passes
  }
  return flag;                            // the caller's bltz rejects when < 0, as retail
The depth window (otz 96..4191, 8002F300) is unchanged, so no origin at or behind the camera is admitted. The bltz moves
one word down (8002F31C, its offset one less); the divu that followed it becomes its delay slot (HI/LO only).
"""
import json, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from frida_extasm import ExtAssembler

HOOK, ROUTINE, SLOT_END = 0x8002F314, 0x8004BD18, 0x8004BD90
DRAW_WRAPPER, SIG_AT, SIG = 0x801DB6B8, 0x801DB704, 0x0C078859
SOURCE = f'''
    lui   t0, 0x8005
    lw    t0, 0x2F44(t0)
    lui   t1, 0x801E
    addiu t1, t1, {DRAW_WRAPPER - 0x801E0000}
    bne   t0, t1, ret
    lui   t2, 0x8009
    lw    t2, -0x5D38(t2)
    lui   t0, 0x801E
    lw    t0, {SIG_AT - 0x801E0000}(t0)
    lbu   t2, 0(t2)
    lui   t1, {SIG >> 16}
    ori   t1, t1, {SIG & 0xFFFF}
    bne   t0, t1, ret
    nop
    bne   t2, zero, ret
    nop
    addu  v0, zero, zero
    lui   s1, 0x1000
ret:
    jr    ra
    nop
'''

def code():
    a = ExtAssembler(ROUTINE)
    a.add(SOURCE)
    out = bytes(a.finish())
    assert len(out) <= SLOT_END - ROUTINE, len(out)
    return out

def edits():
    jal = 0x0C000000 | (ROUTINE >> 2) & 0x3FFFFFF
    return [(HOOK, struct.pack('<III', 0, 0x04400017, 0), struct.pack('<III', jal, 0, 0x04400016),
             'Exe_FrameUpdateB: CE_HammStageCull before the GTE-flag bltz (moved one word down)'),
            (ROUTINE, None, code(), 'CE_HammStageCull in the unreferenced PsyQ routine FUN_8004BD18')]

def write_offline():
    import ce_ghidra as g
    doc = json.loads(g.EDITS.read_text())
    m = json.loads(g.MANIFEST.read_text())
    c = next(x for x in m['components'] if x['name'] == 'Main Executable')
    base, old = int(c['base'], 16), Path(c['baseline']).read_bytes()
    comp = next(x for x in doc['components'] if x['name'] == 'Main Executable')
    new = bytearray(old)
    for ch in comp['changes']:
        o = ch['offset']; new[o:o + len(ch['new']) // 2] = bytes.fromhex(ch['new'])
    for address, expect, data, why in edits():
        o = address - base
        cur = bytes(new[o:o + len(data)])
        if expect is not None and cur != expect:
            raise SystemExit(f'{address:08X} ({why}): unexpected {cur.hex()}')
        if expect is None and cur != old[o:o + len(data)]:
            raise SystemExit(f'{address:08X} ({why}): slot already edited')
        new[o:o + len(data)] = data
    runs, i = [], 0
    while i < len(old):
        if old[i] == new[i]:
            i += 1; continue
        j = i
        while j < len(old) and old[j] != new[j]:
            j += 1
        runs.append(dict(offset=i, old=old[i:j].hex(), new=new[i:j].hex()))
        i = j
    comp['changes'] = runs
    raw = json.dumps(doc, indent=2) + '\n'
    crlf = b'\r\n' in g.EDITS.read_bytes()[:200]
    g.EDITS.write_bytes(raw.replace('\n', '\r\n').encode() if crlf else raw.encode())

if __name__ == '__main__':
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
    for address, _, data, why in edits():
        print(why)
        for ins in md.disasm(data, address): print(f'  {ins.address:08X} {ins.mnemonic} {ins.op_str}')
    if '--offline' in sys.argv:
        write_offline(); print('written into patches/ghidra/edits.json')
