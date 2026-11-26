"""Write the retail listings this lifecycle map cites into listings/ (exe from extracted/USA; overlays from
the payloads written by extract.py, header stripped).  usage: dump_listings.py <extract.py outdir>"""
import sys, os, rdis
S = sys.argv[1]; out = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'listings'); os.makedirs(out, exist_ok=True)
EXE = [('8001E840', '8001EBE8', 'Game_Main + state loop'), ('8001EBE8', '8001ED0C', 'state 0'),
       ('8001E680', '8001E840', 'demo/attract mode requests, states 10/11'),
       ('8001F5E8', '8001F8F0', 'archive read, installer, magic checks, GetChild'),
       ('8002A6C0', '8002A7DC', 'ModeOverlay_Load + state 33'), ('80035DC4', '80035E00', 'Bpe_Decompress head'),
       ('800356F8', '80035760', 'Cd/sound stop used before loads'), ('8002CF88', '8002CFCC', 'voice slot release'),
       ('8003227C', '80032AC0', 'shared entry 8, P1/P2/stage overlay installs, stage build/init'),
       ('80031DE0', '80031E50', 'Stage_RunInit'), ('80031E70', '8003227C', 'Match_ResetActorsAndStage'),
       ('80033324', '80034F9C', 'Scene_LoadStep'), ('8002F1A8', '8002F1EC', 'Stage_RunUpdate'),
       ('8002F1EC', '8002F51C', 'Exe_FrameUpdateB'), ('80023504', '8002362C', 'Light_SetStageLights'),
       ('8002CA20', '8002CAC0', 'Frame_ResetGraphics'), ('8002C7F0', '8002C8A0', 'Frame_Begin'),
       ('80038270', '8003831C', 'startup (sp, BSS clear, InitHeap)')]
OVL = [('e4', '8008F6C0', '800962F4', '800966A4', 'Match_Prepare'), ('e4', '8008F6C0', '80096A94', '80096E04', 'GameFlow_FinishMatch'),
       ('e4', '8008F6C0', '80096E04', '800972BC', 'GameFlow_Update'), ('e4', '8008F6C0', '800972BC', '80097384', 'GameFlow_Init'),
       ('e4', '8008F6C0', '8009752C', '800976AC', 'Pause_UpdateMenu'), ('e4', '8008F6C0', '80099B5C', '80099DC0', 'VsMatch_LoadScene'),
       ('e4', '8008F6C0', '8009D594', '8009DB04', 'VsMatch_Exit/Update/Init + Practice_LoadScene'),
       ('e4', '8008F6C0', '8009E568', '8009E920', 'Practice_ExitToMenu/Update/Init'),
       ('e5', '8008F6C0', '8008FBA8', '8008FCC8', 'select fade-out + mode request'),
       ('e242_0', '801DB1B8', '801DB234', '801DB388', 'Shorty stage reset (init helper)'),
       ('e242_0', '801DB1B8', '801E2DAC', '801E2E64', 'Shorty stage callbacks')]
for a, e, what in EXE:
    base, data = rdis.load_exe()
    open(os.path.join(out, 'exe_%s_%s.lst' % (a, what.split()[0].replace('/', '_'))), 'w').write(
        '; retail SLUS_011.59 %s..%s  %s\n' % (a, e, what) + '\n'.join(rdis.dis(base, data, int(a, 16), int(e, 16))) + '\n')
for f, base, a, e, what in OVL:
    data = open(os.path.join(S, f + '.ovl'), 'rb').read()
    open(os.path.join(out, '%s_%s_%s.lst' % (f, a, what.split()[0].replace('/', '_'))), 'w').write(
        '; retail %s payload at %s, %s..%s  %s\n' % (f, base, a, e, what) + '\n'.join(rdis.dis(int(base, 16), data, int(a, 16), int(e, 16))) + '\n')
print('wrote', len(EXE) + len(OVL), 'listings to', out)
