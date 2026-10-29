"""Burger Dog select assets and initial hooks, sharing Hamm's gameplay identity.

New allocations in the existing row-43 picker buffer. Existing setup/identity
hooks are redirected with guarded Studio edits, never regenerated here.
"""
import struct
from pathlib import Path
from frida_extasm import ExtAssembler
from frida_assets.select_art import convert_art

ROOT = Path(__file__).resolve().parents[1]
SETUP, IDENTITY = 0x800BA000, 0x800BA100
LABEL, ART = 0x800BA400, 0x800BB000
SHEET = 0x800A2DC0
# Live Studio relocation frees a contiguous label slot without changing this
# component's frozen initial generator output or touching either portrait.
NATIVE_SETUP, NATIVE_IDENTITY, NATIVE_LABEL = 0x800A8A00, 0x800A8B00, 0x800B9DC0

def extend(original):
    out = bytearray(original)
    def put(address, data):
        off = address - 0x800A8000
        if off + len(data) > len(out): out.extend(bytes(off + len(data) - len(out)))
        out[off:off+len(data)] = data
    assert len(original) <= SETUP - 0x800A8000
    a = ExtAssembler(SETUP)
    a.add(f'''
 addiu sp, sp, -24
 sw ra, 16(sp)
 la t0, {0x800A2900+22*48}
 la t1, {ART+20}
 la t2, {ART+544}
 sw t1, 24(t0)
 sw t2, 28(t0)
 la t0, {SHEET}
 la t2, 0x80096790
 lhu t1, 20(t2)
 nop
 sh t1, 20(t0)
 li t1, 30
 sh t1, 22(t0)
 la a0, {LABEL+12}
 jal 0x80048234
 addiu a1, a0, 8
 lw ra, 16(sp)
 j 0x800A8100
 addiu sp, sp, 24
''')
    put(SETUP, a.finish())
    a = ExtAssembler(IDENTITY)
    a.add('''
 lui t0, 0x8006
 li t2, 22
 lw t1, -0x470(t0)
 li t3, 19
 bne t1, t2, second
 nop
 sw t3, -0x470(t0)
second:
 lw t1, -0x46c(t0)
 nop
 bne t1, t2, done
 nop
 sw t3, -0x46c(t0)
done:
 j 0x8003FA1C
 nop
''')
    put(IDENTITY, a.finish())
    raw = (ROOT/'tools/assets/burger_dog/select_name.tim').read_bytes()
    # Frozen first-import baseline. Studio moves the name to page 31 (960,256)
    # and updates setup's tpage, avoiding native name sheet 2 at (896,256).
    # Keep this initial output stable; further fixes are guarded Studio edits.
    # Supplied no-CLUT TIM uses the resident name-sheet palette, like Frida.
    assert struct.unpack_from('<III4H', raw) == (16,0,1956,832,482,36,27)
    label = struct.pack('<III4H',16,0,1956,896,420,36,27) + raw[20:]
    put(LABEL,label)
    template = (ROOT/'BAG2_build/generated/frida_assets/frida_out/select_bigart_from_select.tim').read_bytes()
    tim, preview = convert_art(ROOT/'tools/assets/burger_dog/select_art.png',template)
    put(ART,tim)
    preview.save(ROOT/'BAG2_build/generated/hamm/burger_dog_select.png')
    assert 0x800A8000 + len(out) < 0x800F8CF8
    return bytes(out)

def map_workspace():
    """Import the previously unmapped picker code/assets without replacing programs."""
    import json
    from ce_ghidra import MANIFEST, sha
    from bag2font import children
    m=json.loads(MANIFEST.read_text())
    name='CE Select Assets and Hooks'
    if any(c['name']==name for c in m['components']):
        raise ValueError('Existing select additions mapping must be preserved')
    payload=children((ROOT/'BAG2_build/candidate/files/BUST2.BIN').read_bytes())[43]
    baseline=MANIFEST.parent/'baseline'/f'{name}.bin'
    if baseline.exists():raise ValueError('Refusing to replace a baseline')
    baseline.write_bytes(payload)
    m['components'].append(dict(name=name,file='BUST2.BIN',
        locator=dict(kind='entry',entry=43),base='800A8000',size=len(payload),
        baseline_sha256=sha(payload),baseline=str(baseline),
        project_path='/CE Workspace/CE Additions/Select/'+name,
        mapping_evidence='Row 43 is CD-loaded at 800A8000 by the existing stage picker. Includes original Hamm setup and initial Burger Dog allocations; Main 8002D9D4 enters setup and Select Extension 800A211C enters identity helper.',
        address_status='Select overlay lifetime; 800BA000 setup, 800BA100 Hamm gameplay alias, 800BA400 supplied label, 800BB000 supplied portrait. Never resident during a match.'))
    MANIFEST.write_text(json.dumps(m,indent=2)+'\n')

if __name__=='__main__':
    import sys
    if '--map-workspace' in sys.argv:map_workspace()
