"""Add/extend annotations verified on retail USA bytes 2026-11-25 (lifecycle map). Idempotent: an entry is added
only if its address is absent; existing entries get one appended evidence sentence (once).
usage (from the repository root): python notes/vanilla_lifecycle_20261125/static/update_annotations.py"""
import json

R = 'retail USA bytes 2026-11-25 (notes/vanilla_lifecycle_20261125, readable/mode_lifecycle_retail.c): '
RG = 'retail USA bytes 2026-11-25 (notes/vanilla_lifecycle_20261125, readable/match_lifecycle_retail.c): '
TAG = 'retail USA bytes 2026-11-25'
MAIN = 'decomp/main_executable/annotations.json'
GF = 'decomp/game_flow/annotations.json'

NEW_EXT = [
    ('8002A6C0', 'ModeOverlay_Load', 'Confirmed',
     'frame 0x15068; mode < 5: Archive_LoadEntry(80052CBC[mode], sp+0x10) until DBI_ magic (8002A6FC..8002A710), '
     'else read to sp+0xA830, BPE check, Bpe_Decompress to sp+0x10 (8002A720..8002A764); Overlay_Install(buf, '
     '80010E50[0] = 8008F6C0) (8002A768). Only caller state 33 (8002A7B0). The load buffer is the stack RAM the '
     'renderer work areas use (sp 801EAF48 by the static chain).'),
    ('8002A798', 'ModeChange_Run', 'Confirmed',
     'state 33 of 8004F778: Xa_Stop 800356F8, ModeOverlay_Load(80060CC4), Sfx_StopAll 8002CF88, g_GlobalState = '
     '80060CC0 (8002A7A0..8002A7D0).'),
    ('8001F7E0', 'Overlay_Install', 'Confirmed',
     '(dbi, dest): memcpy(dest, dbi+12, dbi[1]) (8001F80C), zero dbi[2] bytes after it (byte loop 8001F814..8001F830), '
     'DrawSync(0), EnterCriticalSection, FlushCache, ExitCriticalSection (8001F834..8001F84C). Callers: 8002A76C '
     '(top-level, 8008F6C0), 800323B0 (P1 801CC510), 8003255C (P2 801D3B64), 80032734 (stage 801DB1B8). For '
     'top-level overlays dbi[2] is the whole working area (entry 4 zero-fills 8009EDFB..801CC508).'),
    ('8001F884', 'IsDbiMagic', 'Confirmed', 'returns *a0 == "DBI_" (8001F884..8001F898); used by ModeOverlay_Load 8002A708.'),
    ('8001E840', 'Game_Main', 'Confirmed',
     'entered from startup 80038310 with sp = 0x80200000 (800382A8..800382BC: word 0x00200000 at 80038320 | '
     '0x80000000; SYSTEM.CNF STACK is overridden); init, Archive_OpenToc 8001F454, clears the flow words and '
     'g_GlobalState (8001E934..8001E948), then loops calling g_StateTable[g_GlobalState] (8001E980..8001E998 / '
     '8001EB68..8001EB84). Frame 0x38.'),
    ('8003235C', 'CharOverlay_InstallP1', 'Likely',
     'name ours; install address Confirmed: TIMs (800302CC table 8005623C), DBI_ child to 80010E54 = 801CC510 '
     '(800323A4..800323B0), P1 patch tables via 800548CC[id&0x1F], extra child to *8008A304 when both sides have '
     'dancers (8003248C..800324E8). Called by Scene_LoadStep sub-step 1 (80034014).'),
    ('80032508', 'CharOverlay_InstallP2', 'Likely',
     'name ours; DBI_ child to 80010E58 = 801D3B64 (80032550..8003255C); called by Scene_LoadStep sub-step 3 (8003412C).'),
    ('800326F8', 'StageOverlay_Install', 'Likely',
     'name ours; child 0 (DBI_) to 80010E5C = 801DB1B8 (80032720..80032734), texture set from child 1, Stage_Build '
     '80031740(stage, *8008A304, &g_StageObject 8008A2C8, pkg) at 800328A4, heap cursor 8008A2CC (800328C4), record '
     'far colour and light matrices (800328C8..800329A8). Called by Scene_LoadStep sub-step 5 (80034210).'),
    ('80031DE0', 'Stage_RunInit', 'Confirmed',
     '8008A300 = heap; 80031C1C; 8002F0E8(g_StageObject); returns g_StageInit[kind](heap) - heap via table 80055F98 '
     '(80031DF8..80031E38). Only caller Scene_FinishActors 800329B4 (80032A9C): the first run of the stage init callback.'),
    ('8002F1A8', 'Stage_RunUpdate', 'Confirmed',
     'calls 80052F10[g_StageObject[0]] (8002F1B0..8002F1D4); only caller Exe_FrameUpdateA 80013644.'),
    ('800329B4', 'Scene_FinishActors', 'Likely',
     'name ours: 8005E6B4 = 1, per-side player/CPU byte +7 of the four 80060E30 actor records by game type (jump '
     'table 80010D58), then 8008A2CC += Stage_RunInit(8008A2CC) (80032A98..80032AB0). Called by Scene_LoadStep '
     'sub-step 11 (800344AC).'),
    ('80023504', 'Light_SetStageLights', 'Likely',
     'name ours: copies 3 words to 800608C0, 3 x 0x20 to 80060840 (8001F0C8), 9 x 8 bytes to 800607F8, then 80022D48 '
     '(8002353C..80023608). By value: no overlay pointer kept. Shorty init 801E2E48 passes 801E3F10/801E3F1C/801E3F7C.'),
]
EXT_APPEND = {
    '80033324': 'a0 == 0 starts (sub-step 13 if a side is 0xFF, else 0; dest = *8008A310), a0 != 0 runs one sub-step '
                'of table 80010DA0: 0/1 P1 overlay pkg (80056778) -> 8003235C, 2/3 P2 -> 80032508, 4/5 stage pkg '
                '(80056958, 80056974 for stage 6) -> 800326F8, 6/7 P1 model (80056850) to *8008A310 -> 80032AC0, 8/9 '
                'P2 model to *8008A314, 10 loading-screen wait, 11 80032D34 + 800329B4 (first stage init), 12 done, '
                '13/14 entry 12 (Practice) or 7 -> 80032FBC.',
    '80031E70': 'reruns g_CharInit 800549FC[slot*19+id] (800321AC..800321D8) and g_StageInit[kind](8008A300) '
                '(800321F0..80032234) in place; callers Pause RETRY 8009761C, CONTINUE 80096D70, Practice RETRY 8009E264. '
                'No archive read follows (Match_Prepare step 0 jumps to step 3 on 8005FC92).',
    '8001DFAC': 'callers pass 800DDF88/800DDF98 (800964EC, 80099C14, 8009D8D4); entry 8 child 0 is 4 bytes, so the '
                'index ends near 800DDF94 and 800DDF98 stays free scratch for the following package reads.',
}
NEW_GLOB = [
    ('8004F778', 'g_StateTable', 'void (*)(void)[34]', 'Confirmed',
     'dispatch 8001E980..8001E998; retail [14] = 800972BC, [33] = 8002A798 (CE patches [14] to 80018920).'),
    ('80052CBC', 'g_ModeArchiveEntry', 'u16[6]', 'Confirmed', '{4, 6, 5, 3, 2, 0} read by ModeOverlay_Load 8002A6F0/8002A730.'),
    ('80010E50', 'g_OverlayBase', 'u8 *[4]', 'Confirmed',
     '{8008F6C0, 801CC510, 801D3B64, 801DB1B8}: read at 8002A768, 800323AC, 80032558, 80032730.'),
    ('80052F10', 'g_StageUpdate', 'void (*)(void)[13]', 'Confirmed',
     'initialised data, no writer in the exe or overlays 2..6; read 8002F1C0. Targets lie in the stage window 801DB1B8.. (stage 5: 801E2DAC).'),
    ('80052F44', 'g_StagePreDraw', 'void (*)(void)[13]', 'Confirmed',
     'initialised data, no writer; read 8002F248 (Exe_FrameUpdateB). Stage 5: 801E2DCC.'),
    ('80052F78', 'g_StagePostDraw', 'void (*)(void)[13]', 'Confirmed', 'initialised data, no writer; read 8002F4EC. Stage 5: 801E2DF4.'),
    ('80055F98', 'g_StageInit', 'u8 *(*)(u8 *)[13]', 'Confirmed',
     'initialised data, no writer; read 80031E1C (first run) and 80032220 (Retry). Stage 5: 801E2E14.'),
    ('80054964', 'g_CharSetup', 'void (*)(void *)[38]', 'Likely',
     'initialised pointers into the P1 (801CC510..) / P2 (801D3B64..) windows, index slot*19+id (80030920..8003093C, 80030C1C).'),
    ('800549FC', 'g_CharInit', 'void (*)(void *)[38]', 'Confirmed',
     'initialised pointers into the character slots, index slot*19+id; called by Actor_LoadModelPackage (80030F9C, '
     '80031040, 80031380) and Match_ReplayReset (800321D8).'),
    ('8008A2CC', 'g_StageHeapCursor', 'u8 *', 'Confirmed', 'set 800328C4 (= *8008A304 + Stage_Build size), advanced 80032AB0 by Stage_RunInit.'),
    ('8008A300', 'g_StageInitHeap', 'u8 *', 'Confirmed', 'written 80031DFC by Stage_RunInit; reused by Match_ReplayReset 80032214.'),
    ('8008A304', 'g_StageHeapBase', 'u8 *', 'Confirmed', '8009F3C0 from the Game Flow scene requests (8009656C, 80099C94, 8009D9B4).'),
    ('8008A308', 'g_SceneStageId', 'u8', 'Confirmed', 'from g_StageId 8005FB56 (80096578); index of 80056958 at 800341B0.'),
    ('8008A310', 'g_SceneBufP1', 'u8 *', 'Confirmed',
     '800DDF98 (8009655C): scratch for every package read (8008A2E0 = it at 800334B4) and the P1 model package (80034258).'),
    ('8008A314', 'g_SceneBufP2', 'u8 *', 'Confirmed', '80155234 (80096554); P2 model package (8003434C).'),
    ('8008A318', 'g_SceneChars', 'u8[2]', 'Confirmed',
     'P1/P2 char id | costume << 5, 0xFF = no dancer (8009651C/80096540, Practice 8009D914..8009D94C).'),
    ('8008A2DD', 'g_SceneStep', 'u8', 'Confirmed', 'Scene_LoadStep sub-step, jump table 80010DA0 (80033F38..80033F60).'),
    ('8008A2E0', 'g_SceneLoadDest', 'u8 *', 'Confirmed', 'destination of the current package read (800334B4, 80034258, 8003434C).'),
]
FN_APPEND = {
    '800962F4': 'step 0 Hud_ResetMatchState/Xa_Stop, g_RetryRequested -> step 3 (800964A8..800964C0); step 1 '
                'Match_LoadSharedArchive(800DDF88, 800DDF98), 8008A318/9, 8008A314 = 80155234, 8008A310 = 800DDF98, '
                '8008A304 = 8009F3C0, 8008A308 = g_StageId, Scene_LoadStep(0) (800964D4..80096578); step 2 '
                'Scene_LoadStep(1) until 0; step 3 Camera_InitMatch, 80029088 x4, 8009999C(kind), sound bank '
                '800527C0[stage], clears 8005FC92, phase 1 (8009659C..80096680).',
    '8009752C': 'confirm (mask 0x840): RETRY = Sfx_StopAll, sfx 0x17, 8005FC92 = 1, Match_ReplayReset 80031E70 '
                '(800975F8..80097620); QUIT = 8002CE88(2), sfx, 8002D574(0,0), 33 / mode 4 / next 6 '
                '(8009762C..80097680); both set phase/step/substep 0.',
    '80096A94': 'g_FlowPhase = 0 on every path (80096ACC); challenger 33/2/16 + g_GameType 2; win at node 7/12/16 -> '
                'state 32 with queued 33/3/26 (80096BB0..80096BEC), other win -> next node (full reload); retry flag -> '
                'Sfx_StopAll + Match_ReplayReset (80096D58..80096D70); game over -> 33 / 4 / 30 or 6 (80096D80..80096DEC).',
    '800972BC': 'g_GameType = 1 (800972E0), clears 8005FB71 and 8005FC92, state 15 (80097378).',
    '80099B5C': 'step 1 (80099BFC..80099CA8) identical to Match_Prepare step 1 (same four buffers); step 0 skips to 3 on 8005FC92 (80099BD4).',
    '8009D594': 'challenger win -> g_GlobalState 14 directly (8009D61C..8009D624), no state 33 and no reload.',
    '8009D824': 'one side 0xFF by g_ActiveSide (8009D8E0..8009D94C), stage >= 12 remapped (8009D960..8009D980); '
                'Scene_LoadStep then starts at sub-step 13 (entry 12 for game type 3).',
}


def load(p):
    return json.load(open(p, encoding='utf-8'))


def save(p, a):
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write(json.dumps(a, indent=1, ensure_ascii=False) + '\n')


a = load(MAIN)
have = {v['address'] for v in a['externals']}
for ad, nm, cf, ev in NEW_EXT:
    if ad not in have:
        a['externals'].append({'address': ad, 'component': 'Main Executable', 'name': nm, 'confidence': cf, 'evidence': R + ev})
for v in a['externals']:
    if v['address'] in EXT_APPEND and TAG not in v['evidence']:
        v['evidence'] += ' ' + R + EXT_APPEND[v['address']]
haveg = {v['address'] for v in a['globals']}
for ad, nm, ty, cf, ev in NEW_GLOB:
    if ad not in haveg:
        a['globals'].append({'address': ad, 'name': nm, 'type': ty, 'confidence': cf, 'evidence': R + ev, 'comment': ''})
save(MAIN, a)

g = load(GF)
for f in g['sections'][0]['functions']:
    if f['entry'] in FN_APPEND and TAG not in f['evidence']:
        f['evidence'] += ' ' + RG + FN_APPEND[f['entry']]
save(GF, g)
print('ok')
