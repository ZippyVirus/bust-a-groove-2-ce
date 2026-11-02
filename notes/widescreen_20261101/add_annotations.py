"""Add the routines and globals decompiled for WIDESCREEN to decomp/main_executable/annotations.json
(skips any address that is already annotated). Evidence: decomp/main_executable/readable/frame_display.c."""
import json
from pathlib import Path

PATH = Path(__file__).resolve().parents[2] / 'decomp/main_executable/annotations.json'
EXTERNALS = [
    ('80017A50', 'Camera_BuildView', 'Confirmed',
     'Called once per 3D frame by Exe_FrameUpdateA (80013E18) and by the ported BAG1 stages. RotMatrix from 8005E530, '
     'translation from 8005E538, Copy32Bytes into 8005E4D0, then GTE GPF with IR0 = 0x199A on row 0 and 0x1000 on rows '
     '1/2 and t.x *= 0x199A >> 12: the 512-dot pixel aspect (1.6). Live test: li 0x1333 at 80017CDC gives an anamorphic '
     '16:9 view (notes/widescreen_20261101). Readable: decomp/main_executable/readable/frame_display.c.'),
    ('80017DE8', 'Camera_ConcatTargetInverse', 'Likely',
     'Copies a 32-byte MATRIX argument, negates its translation and two rotation terms, ApplyMatrixLV, then multiplies '
     'it into 8005E500. Called by Camera_BuildView with the stage camera block (+0x34) or the attacked dancer (+0x14C4).'),
    ('8002D650', 'PrimBuffer_Reset', 'Confirmed',
     'g_PrimNext = 80080BA8 + g_FrameParity * 0x4B80 (two packet buffers); called by Frame_Begin.'),
    ('800487B8', 'PutDispEnv', 'Confirmed',
     'libgpu debug string "PutDispEnv(%08x)..."; disp.w selects 256/320/384/512/640 dots, screen.x adds dots x '
     '(10,8,7,5,4) cycles from the table at 8005E154, screen.w scales the 2560-cycle width by /256.'),
    ('800486AC', 'DrawOTagEnv', 'Confirmed', 'libgpu debug string "DrawOTagEnv(%08x,&08x)..."; Game_Main 8001EB0C.'),
    ('800485EC', 'PutDrawEnv', 'Confirmed', 'libgpu debug string "PutDrawEnv(%08x)..."; Game_Main 8001EB34.'),
    ('8002DB48', 'Sprite3D_DrawFT4Cam', 'Confirmed',
     'Same body as Sprite3D_DrawFT4 after SetRotMatrix/SetTransMatrix(8005E4D0). Width uses *32/5 via 0x66666667 at '
     '8002DC28/30.'),
    ('8002E064', 'Sprite3D_DrawFT4Mirror', 'Confirmed',
     'Sprite3D_DrawFT4 with u0 and u1 exchanged (mirrored texture). Width magic at 8002E128/30.'),
    ('8002E2E4', 'Sprite3D_DrawFT4Base', 'Confirmed',
     'Loads 8005E4D0 like Sprite3D_DrawFT4Cam; the quad is anchored at its bottom edge (top = y - 2*hh). Width magic '
     'at 8002E3C4/CC.'),
    ('8002E580', 'Sprite3D_DrawFT4Rotated', 'Confirmed',
     'Loads 8005E4D0; corners rotated by g_SinTable[angle] / [angle+0x400]. Width magic at 8002E6AC/B0 (register a0).'),
]
GLOBALS = [
    ('8005E4D0', 'g_CameraView', 'MATRIX', 'Confirmed',
     'Camera_BuildView output; SetRotMatrix source for the billboard routines.',
     'World-to-view matrix incl. the 1.6 x pixel-aspect scale. CE WIDESCREEN uses its pad (+0x12) as a 3D-frame mark.'),
    ('8005E500', 'g_CameraRot', 'MATRIX', 'Likely', 'RotMatrix(8005E530, here) in Camera_BuildView.',
     'Camera rotation before the aspect scale.'),
    ('8006EE84', 'g_GeomScreenH', 'int', 'Confirmed', 'Frame_Begin SetGeomScreen argument; 0x180 at Frame_ResetGraphics.',
     'GTE projection distance H.'),
    ('8005E7C8', 'g_FrameParity', 'int', 'Confirmed', 'Game_Main toggles it each frame; indexes OT, packet and env buffers.',
     'Double-buffer index.'),
    ('8005E788', 'g_DispEnv', 'DISPENV[2]', 'Confirmed', 'Game_Main 8001EAC8 PutDispEnv(&8005E788 + parity*0x14).',
     '{0,0,512,240} and {0,256,512,240}; screen all 0.'),
    ('8005E6D0', 'g_DrawEnv', 'DRAWENV[2]', 'Confirmed', 'Game_Main DrawOTagEnv/PutDrawEnv(&8005E6D0 + parity*0x5C).', ''),
    ('8005E7D0', 'g_DrawOTHead', 'u32*[2]', 'Confirmed', 'Frame_Begin stores OT+0x3FFC; Game_Main draws and clears it.', ''),
    ('8005E698', 'g_DrawTopHead', 'u32*[2]', 'Confirmed', 'Frame_Begin stores top+0xC; Game_Main links OT[-1] to it.',
     'The 4-entry top table: the HUD (drawn after the main OT).'),
]

doc = json.loads(PATH.read_text(encoding='utf-8'))
have = {e['address'] for e in doc['externals']}
for a, name, conf, ev in EXTERNALS:
    if a not in have:
        doc['externals'].append(dict(address=a, component='Main Executable', name=name, confidence=conf, evidence=ev))
have = {g['address'] for g in doc['globals']}
for a, name, typ, conf, ev, comment in GLOBALS:
    if a not in have:
        doc['globals'].append(dict(address=a, name=name, type=typ, confidence=conf, evidence=ev, comment=comment))
PATH.write_text(json.dumps(doc, indent=1, ensure_ascii=False) + '\n', encoding='utf-8')
print('externals', len(doc['externals']), 'globals', len(doc['globals']))
