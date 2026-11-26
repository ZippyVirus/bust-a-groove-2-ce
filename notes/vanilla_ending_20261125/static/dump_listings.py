"""Write the listings this pass cites (untouched USA retail only).
usage: python dump_listings.py   (run from this folder after extract.py; see ../STATIC_MAP.md for hashes)"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 'vanilla_stage_render_20261125', 'static'))
import rdis
here = os.path.dirname(os.path.abspath(__file__))
out = os.path.join(here, 'listings'); os.makedirs(out, exist_ok=True)
base, exe = rdis.load_exe()
def ovl(name, b): return open(os.path.join(here, 'bin', name), 'rb').read(), b
E3 = ovl('e3.ovl', 0x8008F6C0); E245 = ovl('e245_0.ovl', 0x801DB1B8); E2 = ovl('e2.ovl', 0x8008F6C0)
JOBS = [
    ('exe_80024EA0_AutoSave_Run.lst', (exe, base), 0x80024EA0, 0x80025830),
    ('exe_80023D90_MemCard_retry.lst', (exe, base), 0x80023978, 0x80023E90),
    ('exe_80026AC8_Dialog.lst', (exe, base), 0x80026AC8, 0x80026D94),
    ('exe_8001FE24_Campaign_InitNewRun.lst', (exe, base), 0x8001FE24, 0x8001FEF4),
    ('exe_8001ED78_Display_SetSize.lst', (exe, base), 0x8001ED78, 0x8001EDAC),
    ('e3_80091980_Ending_Outro.lst', E3, 0x80091980, 0x80091E24),
    ('e3_80092040_Ending_BeatTable_Command.lst', E3, 0x80092040, 0x80092450),
    ('e3_80092450_Ending_Init_LoadE246.lst', E3, 0x80092450, 0x800927F8),
    ('e3_800927F8_Ending_Update.lst', E3, 0x800927F8, 0x80094328),
    ('e3_80095258_Ending_ExitToTitle.lst', E3, 0x80095258, 0x800952E4),
    ('e3_8008F858_EndingHandler_Heat.lst', E3, 0x8008F858, 0x8008FA90),
    ('e245_801DD8E0_Stage12_Command.lst', E245, 0x801DD8E0, 0x801DDBF0),
    ('e245_801DDDD4_Stage12_callbacks.lst', E245, 0x801DDDD4, 0x801DE0C0),
    ('e245_801E0EAC_Stage12_Credits.lst', E245, 0x801E0EAC, 0x801E0FC0),
    ('e2_800903A8_NameEntry_exit.lst', E2, 0x800903A8, 0x80090420),
    ('e2_80092FC8_Title_autosave.lst', E2, 0x80092FC8, 0x80093040),
]
for name, (data, b), lo, hi in JOBS:
    open(os.path.join(out, name), 'w').write('\n'.join(rdis.dis(b, data, lo, hi)) + '\n')
    print(name)
