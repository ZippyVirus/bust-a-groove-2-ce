"""Merge the 2026-11-25 vanilla render findings into the annotation files (additive; idempotent).

    python notes/vanilla_stage_render_20261125/static/update_annotations.py
Existing entries keep their fields; a retail-evidence sentence is appended once (marker RETAIL-2026-11-25-RENDER) and
the confidence is raised where the retail bytes and the live trace settle it. New entries are added.
"""
import json
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
MARK = 'RETAIL-2026-11-25-RENDER'
EV = ('Retail USA bytes 2026-11-25 (SLUS_011.59 sha256 9b30dfd0..22ab), decomp/main_executable/readable/'
      'stage_render_retail.c')
TR = 'live retail trace notes/vanilla_stage_render_20261125/TRACE.md'
TEST = 'differential test tools/test_stage_render_retail.py'

MAIN = [
    # address, kind, name, confidence, evidence (appended), replace_name
    ('8002F1EC', 'e', 'Exe_FrameUpdateB', 'Confirmed', f'{EV}, {TEST} (A), {TR}: stage timeline 8002FC80, SetBackColor/'
     'SetColorMatrix from stage +0x9C/+0x7C, pre-draw callback, origin RTPS per root object with three rejection points '
     '(depth window otz-0x60 < 0x1000; FLAG bit 31; box +-K/otz around 512x240), overrides kinds 5/6/12, linked-list draw '
     'loop writing stage+0x0C. vis[] is 0x60 bytes at sp+0x10.', None),
    ('80017A50', 'e', 'Camera_BuildView', 'Confirmed', f'{EV}, {TEST} (D): ApplyMatrixLV writes 0x1F800000 (not the input '
     'vector), roll += 8005E4C0 while 8005FC36/8005FC68, stage rig stage+0x34 composed except on kind 5 unless 8005E4CC '
     'or 8005E3E8 with 8005E3EA == 0.', None),
    ('80029F04', 'e', 'Stage_DrawNodeList', 'Confirmed', f'{EV}, {TEST} (B): frame 0x15068, work area at sp+0x10, '
     'returns nodes walked.', None),
    ('80029DBC', 'e', 'Stage_DrawNode', 'Confirmed', f'{EV}, {TEST} (B): per-node flag (stage+0x14) then type 1; OT bias '
     'stage+0x10 in entries; third Mesh_Draw argument node+0x2C (never read).', None),
    ('80029588', 'e', 'Mesh_Draw', 'Confirmed', f'{EV}, {TEST} (C): 32 renderers called unconditionally in the order 0,6,'
     '2,4,8,1,7,3,5,9,10..31 with (count, packets, prims, 0x1F800000, z, lit, g_OrderingTable - 0x60 entries); no '
     'mesh bounds read (no load from mesh +0xF0..+0x11F anywhere on the draw path).', None),
    ('80035F60', 'e', 'Mesh_TransformVertices', 'Confirmed', f'{EV}, {TEST} (C, run with the GTE model).', None),
    ('800460AC', 'e', 'RotTransPers', 'Confirmed', f'{EV}: returns SZ3 >> 2, *flag = FLAG (cfc2 c31).', None),
    ('80013430', 'e', 'Object_BuildMatrices', 'Confirmed', f'{EV}: per node world = parent * local (translation scaled '
     'by the accumulated scale), light = g_LightSource * world (MulMatrix0), world scaled (8001337C), screen = '
     'g_CameraView * world (CompMatrixLV 8004572C); recurses sibling (same parent) and child (unscaled world). Only '
     'called for objects that passed visibility (8002F480).', None),
    ('8002FC80', 'e', 'Stage_UpdateTimeline', 'Likely', f'{EV}: first call of Exe_FrameUpdateB; per-stage event tables '
     '80052EB0/80052E80 indexed by kind, compared with 8005FBB4 - 8008A2B8; body not decompiled.', None),
    ('8004603C', 'e', 'SetBackColor', 'Confirmed', f'{EV}: ctc2 c13..c15 = a0..a2 << 4 (PsyQ shape). Earlier notes '
     'called this the far colour: it is the back (ambient) colour.', None),
    ('8004605C', 'e', 'SetFarColor', 'Confirmed', f'{EV}: ctc2 c21..c23 = a0..a2 << 4 (PsyQ shape).', None),
    ('80045FAC', 'e', 'SetColorMatrix', 'Confirmed', f'{EV}: ctc2 c16..c20 from *a0 (PsyQ shape).', None),
    ('80045F7C', 'e', 'SetLightMatrix', 'Confirmed', f'{EV}: ctc2 c8..c12 from *a0 (PsyQ shape).', None),
    ('80045F4C', 'e', 'SetRotMatrix', 'Confirmed', f'{EV}: ctc2 c0..c4.', None),
    ('80045FDC', 'e', 'SetTransMatrix', 'Confirmed', f'{EV}: ctc2 c5..c7 from m+0x14.', None),
    ('80046E2C', 'e', 'RotMatrixZ', 'Likely', f'{EV}: rows 0 and 1 mixed through the sine table 80059820 (PsyQ '
     'RotMatrixZ shape); called by Camera_BuildView with the roll.', None),
    ('8004588C', 'e', 'ApplyMatrixLV', 'Confirmed', f'{EV}: loads rotation c0..c4, long vector in, out (PsyQ shape).', None),
    ('80045DDC', 'e', 'TransMatrix', 'Confirmed', f'{EV}: m->t = *v.', None),
    ('8004572C', 'e', 'CompMatrix', 'Likely', f'{EV}: MVMVA per column + translation (PsyQ CompMatrixLV shape).', None),
    ('8004561C', 'e', 'MulMatrix0', 'Likely', f'{EV}: MVMVA per column, rotation only (PsyQ MulMatrix0 shape).', None),
    ('8001337C', 'e', 'Matrix_ScaleByVector', 'Likely', f'{EV}: GPF per column k with IR0 = (s16)scale[k], stores MAC as s16: m * diag(scale) (game code).', None),
    ('80036AAC', 'e', 'Render_GT4', 'Confirmed', f'{EV}, {TEST} (C): type 5 renderer, record 0x18, NCLIP on saturated '
     'SXY, back faces skipped, slot = ot_base + (z[b]+z[d])>>3 (no range check), colours lo(rec1)->w1 RGB, hi(rec1)->w7, '
     'lo(rec2)->w10, hi(rec2)->w4.', None),
    ('80037D1C', 'e', 'Render_GT4rgb', 'Confirmed', f'{EV}, {TEST} (C), {TR}: type 27 renderer (baked RGB, record 0x20, '
     'one-pass busy wait after NCLIP); draws Shorty\'s tunnel walls (objects 4..7).', None),
    ('80037C68', 'e', 'Render_GT3rgb', 'Likely', f'{EV}: type 26 renderer, triangle form of 80037D1C (listing only).', None),
    ('80031C1C', 'e', 'Stage_ResetNodes', 'Confirmed', f'{EV}: clears the per-node OT bias (stage+0x10), copies every '
     'node\'s file transform, sets every per-node draw flag (stage+0x14) to 1, copies the identity 80052000 to stage+0x34, '
     'zeroes stage+0x54..0x58, calls 8002F528 (80031C80..80031DBC).', None),
    ('80052E1C', 'g', 'g_StageCullScale', 'Confirmed', f'{EV}, {TR}: u32 per stage kind, 0xC0000 except kind 5 = '
     '0x240000; r = K / otz pixels around the 512x240 box.', None),
    ('80060CB8', 'g', 'g_LightSource', 'Confirmed', f'{EV}: MATRIX* set to stage+0x5C before each object (8002F470); '
     'Object_BuildMatrices multiplies it into every node light matrix.', None),
    ('8005E548', 'g', 'g_CameraDistance', 'Confirmed', f'{EV}: s16 subtracted from the third view translation term in '
     'Camera_BuildView (80017AC4).', None),
    ('8005E4C4', 'g', 'g_CameraDistQuarter', 'Confirmed', f'{EV}, {TR}: u8; nonzero -> g_CameraDistance >> 2; Shorty\'s '
     'pre-draw sets it to 1 during the tunnel phase (live: 1 in every tunnel frame).', None),
    ('8005E560', 'g', 'g_CameraRoll', 'Confirmed', f'{EV}: s32 passed to RotMatrixZ (80017B28).', None),
    ('8005E4C0', 'g', 'g_CameraRollShake', 'Confirmed', f'{EV}: added to the roll while 8005FC36 or 8005FC68 != 0.', None),
    ('8005E530', 'g', 'g_CameraAngles', 'Confirmed', f'{EV}: SVECTOR for RotMatrix (80017ADC).', None),
    ('8005E538', 'g', 'g_CameraPos', 'Confirmed', f'{EV}: s32[3], negated into the view translation (80017A60..).', None),
    ('8005E500', 'g', 'g_CameraRot', 'Confirmed', f'{EV}: the unscaled view (RotMatrix, RotMatrixZ, TransMatrix, '
     'optional rig) copied into g_CameraView before the aspect scale.', None),
]

STAGE = [
    ('801DB430', 'e', 'ShortyStage_StepDispatcher', 'Confirmed', f'{EV}, {TR}: called by the pre-draw wrapper 801E2DCC; '
     'step byte 801E4365 (live 11 at frame 0 of the tunnel, 12 by frame 180); step 11 store 801DB5B8 sets 801E67D8 = 1.', None),
    ('801E2DCC', 'e', 'ShortyStage_PreDraw', 'Confirmed', f'{EV}: g_StagePreDraw[5]; jal 801DB430 then exe 80022D48.', None),
    ('801E2DAC', 'e', 'ShortyStage_Update', 'Confirmed', f'{EV}: g_StageUpdate[5]; jal 801DB388.', None),
    ('801E2DF4', 'e', 'ShortyStage_PostDraw', 'Confirmed', f'{EV}: g_StagePostDraw[5]; jal 801DB8EC, which is a bare '
     'jr ra (both earlier readings were right: the call exists, the callee is empty).', None),
    ('801DB8EC', 'e', 'ShortyStage_PostDrawBody', 'Confirmed', f'{EV}: jr ra; nop.', None),
    ('801E67D8', 'g', 'g_ShortyTunnelPhase', 'Confirmed', f'{EV}, {TR}: s8; set at 801DB5B8 (step 11), cleared at '
     '801DB638 (step 15) and by the init 801DB2BC; Exe_FrameUpdateB 8002F3D8 forces objects 4..7 while nonzero. Live: '
     'objects 4..7 are the tunnel wall meshes (types 26/27).', None),
    ('801DDF5C', 'e', 'ShortyStage_AnimateNodeGroup', 'Likely', f'{EV}: writes per-node draw flags of nodes 1..5 '
     '(0/1) and their OT bias (bias[0] or 0x180), and nodes 2, 4, 24, 28, 30 (static/ovl_nodewrites.py).', None),
]


def merge(path, items, component):
    raw = path.read_bytes()
    eol = b'\r\n' if b'\r\n' in raw[:200] else b'\n'                 # keep each file's committed line ending
    text = raw.decode('utf-8').replace('\r\n', '\n')
    indent = 1 if text.startswith('{\n "') else 2          # keep each file's own layout
    a = json.loads(text)
    idx = {}
    for sec in ('externals', 'globals'):
        for v in a.get(sec, []):
            idx[(sec, v['address'].upper())] = v
    order = {'Unknown': 0, 'Likely': 1, 'Confirmed': 2}
    added = updated = 0
    for addr, kind, name, conf, ev, _ in items:
        sec = 'externals' if kind == 'e' else 'globals'
        v = idx.get((sec, addr))
        if v is None:
            v = dict(address=addr, component=component, name=name, confidence=conf, evidence=f'{MARK}: {ev}')
            a.setdefault(sec, []).append(v); added += 1
        else:
            if MARK not in v.get('evidence', ''):
                v['evidence'] = (v.get('evidence', '') + f' {MARK}: {ev}').strip()
                updated += 1
            if order.get(conf, 0) > order.get(v.get('confidence'), 0):
                v['confidence'] = conf
    path.write_bytes((json.dumps(a, indent=indent, ensure_ascii=False) + '\n').encode('utf-8').replace(b'\n', eol))
    return added, updated


if __name__ == '__main__':
    print('main', merge(ROOT / 'decomp/main_executable/annotations.json', MAIN, 'Main Executable'))
    print('stage', merge(ROOT / 'decomp/stage_overlays/annotations.json', STAGE, 'Stages/Shorty'))
