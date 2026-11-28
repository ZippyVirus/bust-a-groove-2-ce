"""Regenerate every listing this jammer map cites (retail bytes only).
usage: python dump_listings.py   (run extract_jammer.py ../ovl first; writes *.lst next to this script)"""
import os, importlib.util
HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location('rdis', os.path.join(HERE, '..', '..', 'vanilla_stage_render_20261125', 'static', 'rdis.py'))
R = importlib.util.module_from_spec(spec); spec.loader.exec_module(R)
OVL = os.path.join(HERE, '..', 'ovl')
eb, ed = R.load_exe()
EXE = [  # (start, end, name)
    (0x80018BE0, 0x80019AE0, 'Effect_StartCounterRing_and_updates'),
    (0x80019AE0, 0x80019D20, 'Actor_StartEffect_UpdateEffect_ClearEffect'),
    (0x8001A640, 0x8001A8AC, 'Effect_StartHitA'),
    (0x8001A8AC, 0x8001B320, 'Effect_UpdateHitA'),
    (0x80027B10, 0x80029088, 'Actor_RequestClip'),
    (0x8002ABA8, 0x8002B410, 'Anim_StepClip'),
    (0x8002BEB4, 0x8002C7F0, 'Actor_PoseAndCallbacks'),
    (0x80030600, 0x80030704, 'Actor_SendEvent_SendAttackEvent'),
]
OV = [  # (file, base, start, end, name)
    ('e4.ovl', 0x8008F6C0, 0x8009A058, 0x8009D594, 'e4_Match_UpdateFrame'),
    ('e4.ovl', 0x8008F6C0, 0x800976AC, 0x800976E4, 'e4_Dancer_StartVibration_stubs'),
    ('heat_p1_e93_1.ovl', 0x801CC510, 0x801CC510, 0x801D1350, 'heat_p1_full'),
    ('heat_p2_e94_0.ovl', 0x801D3B64, 0x801D3B64, 0x801D89A4, 'heat_p2_full'),
    ('kitty_p1_e99_1.ovl', 0x801CC510, 0x801CC510, 0x801D28E4, 'kitty_p1_full'),
    ('kitty_p2_e100_0.ovl', 0x801D3B64, 0x801D3B64, 0x801D7B38, 'kitty_p2_full'),
]
for a, e, n in EXE:
    open(os.path.join(HERE, 'exe_%08X_%s.lst' % (a, n)), 'w').write('\n'.join(R.dis(eb, ed, a, e)) + '\n')
for f, b, a, e, n in OV:
    d = open(os.path.join(OVL, f), 'rb').read()
    open(os.path.join(HERE, '%s_%08X.lst' % (n, a)), 'w').write('\n'.join(R.dis(b, d, a, e)) + '\n')
print('ok')
