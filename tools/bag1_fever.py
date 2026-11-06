"""BAG1's Fever Time theme and timing for ported stages (NEW CE tool, 2026-11-02, user request).

BAG1 plays it as Xa_Play(14): file index 1 (DANCEXA2.XA), channel 6, 676 audio sectors, 36 s (BAG1
800201F4 and 80024E34, reached when a winner has over 49999 points); USA and JPN hold the same bytes.
It times it with the table 800519AC: 129 quarter-beat times from 113 to 1008, so 32 beats over 895
frames. BAG2's chart 12 (8004F274) has that same shape (32 beats, one both-dance section) at 98 / 778.
It goes into XA track 22 (BUST2_03.XA channel 6, file 2 * 8 + 6), a filler Fever copy no table plays.

FeverTime_Begin stays exactly retail. A stub on Xa_Play (`install`, at the final link) does the rest:

    Xa_Play(track):                                    the word at 80035768 jumps to the stub
        chart 12 header = 98, 778                      every song puts retail's timing back
        if track == 28 and the stage is ported:        80013E18 is not `jal Camera_BuildMatrix`
            chart 12 header = 113, 895                 FeverTime_Begin's Chart_Load reads it next
            Xa_ApplyTrackVolume(22)                    its volume call just used track 28's byte
            track = 22
        continue into the existing route (80038E80)

A ported stage is recognised by what installs it: each one points the per-frame call at 80013E18 at its
own camera. Frida's stage has its own loader and no added-stage entry, so g_AddedStageTrack cannot tell.

The stub has a 152-byte reservation in native_tables.RESERVED, in the inserted data area. The old
HandlerB slot (80052D78) belongs to g_SaveBackupB and is overwritten by campaign/card activity.
Zero initial executable bytes do not establish a free runtime range. The XA position table at
80038988..800389F7 is another runtime-written range that destroyed an earlier version of these hooks.

    python tools/bag1_fever.py          # plan the Studio table edits
    python tools/bag1_fever.py --apply  # import them (hold the Studio lock)

install_xa() is called by tools/build_heat1.py on every community build, install() by tools/relayout.py.
"""
import json
import math
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
SOURCE, SOURCE_CHANNEL, SECTORS = 'extracted/BAG1_USA/XA/DANCEXA2.XA', 6, 676
ORIGINAL = 'extracted/USA/XA/BUST2_03.XA'
OUT = ROOT/'BAG2_build/generated/frida_model/BUST2_03.XA'
TRACK, CHANNEL = 22, 6
NATIVE_TRACK = 28
SECONDS = math.ceil(SECTORS/18.75)              # 37
DURATION = 0x80048CB0 + 2*TRACK                 # CE 224-entry XA length table
VOLUME = 0x80048E70 + TRACK                     # per-track level byte
LEVEL = 200                                     # 2.05 dB over native Fever's 160: its RMS is that much lower
FIRST_BEAT, FRAMES = 113, 895                   # BAG1 800519AC: 113 .. 1008, 32 beats
NATIVE_FIRST_BEAT, NATIVE_FRAMES = 98, 778      # retail chart 12
CHART = 0x8004F274
import native_tables
STUB = native_tables.reserved('FeverStub')
STUB_END = STUB + dict(native_tables.RESERVED)['FeverStub']
SITE, ROUTE = 0x80035768, 0x80038E80            # Xa_Play's hook word, and the route it jumps to
APPLY_VOLUME = 0x80035BE0                       # Xa_ApplyTrackVolume
FRAME_CALL, NATIVE_FRAME_CALL = 0x80013E18, 0x0C005E94


def stub_code():
    from frida_extasm import ExtAssembler
    a = ExtAssembler(STUB)
    a.add(f'''
    li t1, {NATIVE_FIRST_BEAT}
    li t2, {NATIVE_FRAMES}
    li t3, {NATIVE_TRACK}
    bne a0, t3, store
    nop
    la t4, {FRAME_CALL}
    lw t4, 0(t4)
    la t3, {NATIVE_FRAME_CALL}
    beq t4, t3, store
    nop
    li t1, {FIRST_BEAT}
    li t2, {FRAMES}
    la t0, {CHART}
    sh t1, 0(t0)
    sh t2, 2(t0)
    addiu sp, sp, -16
    sw ra, 0(sp)
    sw a1, 4(sp)
    jal {APPLY_VOLUME}
    li a0, {TRACK}
    lw ra, 0(sp)
    lw a1, 4(sp)
    addiu sp, sp, 16
    j {ROUTE}
    li a0, {TRACK}
store:
    la t0, {CHART}
    sh t1, 0(t0)
    j {ROUTE}
    sh t2, 2(t0)
''')
    code = a.finish()
    if len(code) > STUB_END - STUB:
        raise ValueError(f'Fever stub is {len(code)} bytes for {STUB_END - STUB}')
    return code


def install(exe):
    """The stub and Xa_Play's jump into it, in the relinked image; every byte guarded."""
    off = lambda a: 0x800 + a - 0x80010000
    import save_block
    if not native_tables.R.BSS_START <= STUB < STUB_END <= native_tables.R.BSS_START + native_tables.R.SHIFT:
        raise ValueError('Fever stub must be allocated in the inserted data area')
    for s in save_block.INSTANCES:
        if STUB < s.new + save_block.NEW_SIZE and s.new < STUB_END:
            raise ValueError(f'Fever stub overlaps runtime {s.name}')
    if any(exe[off(STUB):off(STUB_END)]):
        raise ValueError(f'Fever stub slot {STUB:08X} is not empty')
    route = 0x08000000 | (ROUTE >> 2) & 0x3FFFFFF
    if struct.unpack_from('<I', exe, off(SITE))[0] != route:
        raise ValueError(f'{SITE:08X} does not jump to the XA route {ROUTE:08X}; reconcile first')
    if struct.unpack_from('<2H', exe, off(CHART)) != (NATIVE_FIRST_BEAT, NATIVE_FRAMES):
        raise ValueError(f'chart 12 at {CHART:08X} moved')
    code = stub_code()
    exe[off(STUB):off(STUB) + len(code)] = code
    struct.pack_into('<I', exe, off(SITE), 0x08000000 | (STUB >> 2) & 0x3FFFFFF)


def install_xa():
    """Copies retail BUST2_03.XA with channel 6 replaced, sector for sector; the rest of the channel
    keeps its filler sectors, so the file keeps its size and every other channel's bytes."""
    import build_frida_xa as xa
    data = bytearray((ROOT/ORIGINAL).read_bytes())
    src = (ROOT/SOURCE).read_bytes()
    sectors = [src[i:i+2336] for i in range(0, len(src), 2336) if src[i+1] == SOURCE_CHANNEL and src[i+2] & 4]
    positions = list(range(CHANNEL, len(data)//2336, 8))
    assert len(sectors) == SECTORS and len(sectors) <= len(positions), (len(sectors), len(positions))
    filler = next(data[i*2336:(i+1)*2336] for i in positions if not data[i*2336+2] & 4)
    for k, pos in enumerate(positions):
        sector = bytearray(sectors[k] if k < len(sectors) else filler)
        sector[1] = sector[5] = CHANNEL
        struct.pack_into('<I', sector, 2332, xa.edc(sector[:2332]))
        data[pos*2336:(pos+1)*2336] = sector
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_bytes(data)
    assert SECONDS*60 > FIRST_BEAT+FRAMES, 'the theme must outlast the routine'
    return dict(source=f'{SOURCE} channel {SOURCE_CHANNEL}', track=TRACK, sectors=len(sectors), duration=SECONDS)


def plan():
    from hamm_studio import Plan
    p = Plan()
    main = 'Main Executable'
    if struct.unpack('<H', p.get(main, DURATION, 2))[0] not in (1, SECONDS):
        raise ValueError(f'XA length entry {TRACK} is in use; reconcile first')
    p.put(main, DURATION, struct.pack('<H', SECONDS), f'XA track {TRACK} (BAG1 Fever Time): {SECONDS} s', False)
    p.put(main, VOLUME, bytes([LEVEL]), f'XA track {TRACK} (BAG1 Fever Time) level', False)
    return p


if __name__ == '__main__':
    plan_ = plan()
    print('Prepared', sum(map(len, plan_.changes.values())), 'guarded edits; stub', len(stub_code()), 'bytes')
    if '--apply' in sys.argv:
        from hamm_studio import request
        for name, changes in plan_.changes.items():
            path = next(c['project_path'] for c in plan_.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
