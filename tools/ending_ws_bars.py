"""WIDESCREEN: black bars beside the character endings' full-screen pictures (NEW CE CODE, 2026-11-19).

    python tools/ending_ws_bars.py              # show the plan (no changes)
    python tools/ending_ws_bars.py --offline    # write it into this checkout's patches/ghidra/edits.json
    python tools/ending_ws_bars.py --apply      # patch and save the live Studio (BAG2CE_Studio, Stage Play)

Why. With WIDESCREEN on (tools/widescreen.py), a frame that ran the 3D camera is shown full width for a 16:9 screen
and its HUD layer is squeezed to the 4:3 centre; any other frame is shown through the pillarbox DISPENV (the 4:3 centre,
black sides). An ending keeps rendering the show stage under its CG slideshow (the camera director runs every frame,
80093AE8), so each full-screen picture was squeezed to the centre with the stage visible in the side areas.

What. Frames that draw a full-screen picture (display types 2 and 3, the CG halves) drop the camera's "3D this frame"
mark after the camera director has set it, so the widescreen code shows them as 2D screens: unsqueezed, pillarboxed.
All edits are in Stage Play (overlay #3 at 8008F6C0); the retail logic is decomp/endings/readable/ending_pictures.c.

  80093690, 800936A0  types 2 and 3 of the picture jump table 8008F7C4: `j 80093700` -> `j 80093678`
  80093678..80093687  the table's slot for type 4, unreachable (type 4 takes the image path, bne at 8009348C), now
                      `lui v0, 0x8009 / addiu v1, zero, 1 / j 80093700 / sb v1, 0x2704(v0)`: flag a picture
  80093AE8            the ending frame's `jal Exe_FrameUpdateA` (8001361C) -> `jal CE_EndingPictureFrame`
  800926C8..80092707  CE_EndingPictureFrame and its flag byte 80092704, over the tail of the retail "no ending"
                      set-up code that patches/ending_pointers.patch jumps over (800925E8 `j 80092708`); the
                      host-events helper (ending_host_events.patch) took 800925F0..800926A3 of the same space and
                      a CE soundtrack swap used this tail 2026-11-06..13. Nothing enters it (checked over every
                      Studio component by tools/test_ending_ws_bars.py; Mode 1's branch at 800922CC belongs to
                      another overlay at the same address). It runs Exe_FrameUpdateA, then if the flag is set
                      clears it and the mark (8005E4E2; the global-data relink retargets the lui/sh pair to
                      8005F982, tools/relayout.py)

With WIDESCREEN off nothing reads the mark, so the edit changes nothing there. Types 0, 1 (other pictures) and 5..7
(fades, blanks) keep their 3D frames: the endings' scripts show no full-screen picture through them.
"""
import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
RECEIPT = ROOT / 'decomp/widescreen/ending_bars.json'

STAGE_PLAY = 'Stage Play'
BASE = 0x8008F6C0                     # overlay #3 (BUST2.BIN entry 3)
CAVE, CAVE_END = 0x800926C8, 0x80092708
FLAG = 0x80092704                     # byte: a full-screen picture was drawn this frame
TYPE4_SLOT = 0x80093678               # jump table 8008F7C4 [4], unreachable
PICTURE_JUMPS = (0x80093690, 0x800936A0)   # types 2 and 3: `j 80093700`
PICTURE_COMMON = 0x80093700
CAMERA_CALL = 0x80093AE8              # `jal Exe_FrameUpdateA` in the ending frame
FRAME_UPDATE = 0x8001361C             # Exe_FrameUpdateA, the camera director (Camera_BuildView 80017A50 sets the mark)
CAMERA_MARK = 0x8005E4E2              # Studio address of the mark (pad halfword of the camera MATRIX 8005E4D0)


def hi(a):
    return ((a + 0x8000) >> 16) & 0xFFFF


def lo(a):
    v = a & 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def assemble(at, source):
    from frida_extasm import ExtAssembler
    a = ExtAssembler(at)
    a.add(source)
    return a.finish()


def frame_routine():
    """CE_EndingPictureFrame at CAVE, padded to FLAG, then the flag word (0)."""
    code = assemble(CAVE, f'''
    addiu sp, sp, -24
    sw ra, 20(sp)
    jal 0x{FRAME_UPDATE:08X}            # the camera director, as before (it may set the mark)
    nop
    lui t0, 0x{hi(FLAG):04X}
    lbu t1, {lo(FLAG)}(t0)              # a picture this frame?
    lw ra, 20(sp)
    beq t1, zero, done
    sb zero, {lo(FLAG)}(t0)             # (delay slot) consume the flag
    lui t2, 0x{hi(CAMERA_MARK):04X}
    sh zero, {lo(CAMERA_MARK)}(t2)      # no 3D this frame: pillarbox, HUD unsqueezed
    done:
    jr ra
    addiu sp, sp, 24
    ''')
    if CAVE + len(code) > FLAG:
        raise ValueError(f'CE_EndingPictureFrame: {len(code)} bytes for {FLAG - CAVE}')
    return code + bytes(FLAG - CAVE - len(code)) + bytes(CAVE_END - FLAG)


def flag_slot():
    return assemble(TYPE4_SLOT, f'''
    lui v0, 0x{hi(FLAG):04X}
    addiu v1, zero, 1
    j 0x{PICTURE_COMMON:08X}
    sb v1, {lo(FLAG)}(v0)
    ''')


def edits():
    """[(address, new bytes, reason)] in address order."""
    j = lambda at, target: assemble(at, f'j 0x{target:08X}')
    out = [(CAVE, frame_routine(), 'WIDESCREEN ending pictures: CE_EndingPictureFrame + flag (over unreachable code)'),
           (TYPE4_SLOT, flag_slot(), 'WIDESCREEN ending pictures: unreachable type-4 slot flags a full-screen picture')]
    out += [(a, j(a, TYPE4_SLOT), f'WIDESCREEN ending pictures: type {t} picture -> flag slot')
            for t, a in zip((2, 3), PICTURE_JUMPS)]
    out.append((CAMERA_CALL, assemble(CAMERA_CALL, f'jal 0x{CAVE:08X}'),
                'WIDESCREEN ending pictures: camera director via CE_EndingPictureFrame'))
    return out


def retail_overlay():
    import ce_ghidra as g
    data = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    off, size = g.span(data, dict(kind='overlay', entry=3))
    return data[off:off + size]


def plan(p):
    """Guarded edits into hamm_studio.Plan p (each site must be retail or already this edit); returns the receipt."""
    retail = retail_overlay()
    rows = []
    for a, new, why in edits():
        old = retail[a - BASE:a - BASE + len(new)]
        cur = p.get(STAGE_PLAY, a, len(new))
        if cur not in (old, new):
            raise ValueError(f'{STAGE_PLAY} {a:08X}: independent edit {cur.hex()} (retail {old.hex()}); reconcile it')
        p.put(STAGE_PLAY, a, new, why, True)
        rows.append(dict(address=f'{a:08X}', old=old.hex(), new=new.hex(), reason=why))
    source = Path(__file__).read_bytes().replace(b'\r\n', b'\n')
    return dict(schema=1, source='tools/ending_ws_bars.py', source_sha256=hashlib.sha256(source).hexdigest(),
                component=STAGE_PLAY, edits=rows)


if __name__ == '__main__':
    import hamm_studio as hs
    p = hs.Plan()
    receipt = plan(p)
    for e in receipt['edits']:
        print(e['address'], e['old'], '->', e['new'])
    print('pending:', {k: len(v) for k, v in p.changes.items()} or 'none (already applied)')
    if '--offline' in sys.argv:
        import widescreen
        widescreen.write_offline(p)
    elif '--apply' in sys.argv and p.changes:
        from hamm_studio import request
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
    if '--offline' in sys.argv or '--apply' in sys.argv:
        RECEIPT.write_text(json.dumps(receipt, indent=1) + '\n', encoding='utf-8', newline='\n')
        print('receipt:', RECEIPT.relative_to(ROOT))
