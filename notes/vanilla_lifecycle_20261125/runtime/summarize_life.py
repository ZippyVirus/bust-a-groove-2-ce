"""Turn a trace_lifecycle.py events.jsonl into the expected-vs-observed table of RUNTIME_CHECKS.md.

    python summarize_life.py <tag>   -> out/<tag>/SUMMARY.md (and stdout)
"""
import hashlib, json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
tag = sys.argv[1]
ev = [json.loads(l) for l in (HERE / 'out' / tag / 'events.jsonl').read_text(encoding='utf-8').splitlines() if l.strip()]
hits = [e for e in ev if e['kind'] == 'hit']
by = {}
for h in hits:
    by.setdefault(h['name'], []).append(h)
other = {e['kind']: e for e in ev if e['kind'] != 'hit'}
rows = []


def add(cid, what, expect, got, ok):
    rows.append((cid, what, expect, got, 'PASS' if ok is True else ('FAIL' if ok is False else 'n/a')))


def first(name):
    return by.get(name, [None])[0]


def reg(h, r):
    return int(h['regs'][r], 16) if h else None


h = first('R1_game_main_entry')
add('R1', 'sp at Game_Main entry 8001E840', '80200000', h and h['regs']['sp'], h and h['regs']['sp'] == '80200000')
add('R2', 'word 80038320', '00200000', h and h['probe']['w80038320'], h and h['probe']['w80038320'] == '00200000')
st = other.get('static_state', {})
add('R3', 'state table [14] (retail GameFlow_Init)', '800972BC', st.get('state_table', [None] * 15)[14],
    st.get('state_table', [None] * 15)[14] == '800972BC')
add('R4', 'mode -> entry table 80052CBC', '4 6 5 3 2 0',
    ' '.join(str(st['mode_entries'][2 * i]) for i in range(6)) if st else None,
    st and [st['mode_entries'][2 * i] for i in range(6)] == [4, 6, 5, 3, 2, 0])
add('R5', 'callback table words [5] / write watch', '801E2DAC 801E2DCC 801E2DF4 801E2E14, no write',
    st.get('tables'), st.get('tables') and list(st['tables'].values()) == ['801E2DAC', '801E2DCC', '801E2DF4', '801E2E14']
    and not any(e['kind'] == 'hit_unknown' and e.get('pc') not in ('8001E840',) for e in ev))
for i, h in enumerate(by.get('M1_state33_load', [])):
    add(f'M1.{i + 1}', 'state 33 -> ModeOverlay_Load: mode, next', '', f"mode {h['probe']['mode']} next {h['probe']['next']}", None)
for i, h in enumerate(by.get('M2_mode_archive_load', [])):
    add(f'M2.{i + 1}', 'Archive_LoadEntry(entry, sp+0x10)', 'sp 801EAF48', f"entry {reg(h, 'a0')} sp {h['regs']['sp']}",
        h['regs']['sp'] == '801EAF48')
for i, h in enumerate(by.get('M3_overlay_install', [])):
    add(f'M3.{i + 1}', 'Overlay_Install(buffer)', 'a0 801EAF58', h['regs']['a0'], h['regs']['a0'] == '801EAF58')
for i, h in enumerate(by.get('M4_after_zero_loop', [])):
    add(f'M4.{i + 1}', 'zero-fill end (s1) after an install', '', h['probe']['s1'], None)
for i, h in enumerate(by.get('M6_next_state', [])):
    add(f'M6.{i + 1}', 'next state after the load', '', str(h['probe']['a0']), None)
h = first('M5_select_request')
add('M5', 'select request (s2 state, s3 mode, s1 next)', '33 0 14', h and f"{h['probe']['s2']} {h['probe']['s3']} {h['probe']['s1']}",
    h and (h['probe']['s2'], h['probe']['s3'], h['probe']['s1']) == (0x21, 0, 14))
h = first('S1_scene_request')
add('S1', 'scene buffers, stage', '800DDF98 80155234 8009F3C0, stage 5', h and h['probe'],
    h and (h['probe']['8008A310'], h['probe']['8008A314'], h['probe']['8008A304'], h['probe']['stage']) ==
    ('800DDF98', '80155234', '8009F3C0', 5))
for name, cid, expect in (('S2_entry8', 'S2', 'a0 8, dst 800DDF98'), ('S3_p1_pkg', 'S3', 'dst 800DDF98'),
                          ('S4_p1_install', 'S4', 'dst 801CC510'), ('S5_p2_install', 'S5', 'dst 801D3B64'),
                          ('S6_stage_read', 'S6', 'a0 242, dst 800DDF98'), ('S7_stage_install', 'S7', 'dst 801DB1B8'),
                          ('S9_p1_model', 'S9a', 'dst 800DDF98'), ('S9_p2_model', 'S9b', 'dst 80155234')):
    h = first(name)
    got = h and f"a0 {reg(h, 'a0')} dst {h['probe']['dst']}"
    want_dst = expect.split('dst ')[1]
    ok = h and h['probe']['dst'] == want_dst and ('a0 ' not in expect or str(reg(h, 'a0')) == expect.split('a0 ')[1].split(',')[0])
    add(cid, name, expect, got, ok)
h = first('S8_stage_build')
add('S8', 'Stage_Build(a1 heap, a2 &g_StageObject); stage overlay equals 242/0', 'a1 8009F3C0 a2 8008A2C8, equal',
    h and f"a1 {h['probe']['a1']} a2 {h['probe']['a2']} equal {h['probe']['stage_ovl']['equal_payload']}",
    h and h['probe']['a1'] == '8009F3C0' and h['probe']['a2'] == '8008A2C8' and h['probe']['stage_ovl']['equal_payload'])
h = first('S10_stage_init')
add('S10', 'first stage init jalr: v0, tunnel flag', 'v0 801E2E14', h and h['probe'], h and h['probe']['v0'] == '801E2E14')
h = first('S11_first_update')
add('S11', 'first per-frame stage update: phase', '1', h and h['probe'], h and h['probe']['phase'] == 1)
h = first('R7_stage_draw_sp')
add('R7', 'sp at Stage_DrawNodeList entry', '801FFE00 (801EAD98 after prologue)', h and h['regs']['sp'],
    h and h['regs']['sp'] == '801FFE00')
h = first('R8_dancer_draw_sp')
add('R8', 'sp at Model_DrawTreeEntry entry', '801FFCE0', h and h['regs']['sp'], h and h['regs']['sp'] == '801FFCE0')
r9 = other.get('R9_mesh_draw_min_sp', {})
add('R9', 'min sp after the Mesh_Draw prologue over one frame', '>= 801EA198 (dancers), stage >= 801EA438',
    r9 and f"{r9.get('min_sp')} over {r9.get('calls')} calls", r9 and r9.get('min_sp') and r9['min_sp'] >= '801EA198')
for name, cid in (('T1_retry', 'T1'), ('T2_retry_stage_init', 'T2'), ('T3_prepare_step3', 'T3c'), ('T4_retry_flag_clear', 'T4')):
    h = first(name)
    add(cid, name, '', h and h.get('probe'), bool(h))
add('T3a', 'no archive read / overlay install / scene step 1 after RETRY', 'no hit',
    [n for n in ('T3_archive_read', 'T3_overlay_install', 'T3_scene_request_step1') if n in by] or 'none',
    not any(n in by for n in ('T3_archive_read', 'T3_overlay_install', 'T3_scene_request_step1')))
ar = other.get('after_retry', {})
add('T3b', 'after RETRY: tunnel flag, overlay still 242/0, g_StageObject', 'flag 0, equal', ar, ar and ar.get('ovl_equal'))
h = first('T5_quit')
# the stores follow the breakpoint PC (80097664..80097680), so the request is read at the next state-33 load
nxt = None
if h:
    seen = False
    for x in hits:
        if x is h:
            seen = True
        elif seen and x['name'] == 'M1_state33_load':
            nxt = x; break
add('T5', 'QUIT request (read at the following state-33 load): mode, next', 'mode 4 next 6',
    nxt and nxt['probe'], nxt and (nxt['probe']['mode'], nxt['probe']['next']) == (4, 6))
aq = other.get('after_quit', {})
add('T6', 'after QUIT: stage slot still Shorty, g_StageObject', 'slot equal', aq, aq and aq.get('stage_slot_still_shorty'))
out = ['| Check | What | Expected (static) | Observed (live) | Result |', '|---|---|---|---|---|']
for r in rows:
    out.append('| ' + ' | '.join(str(x).replace('|', '/') for x in r) + ' |')
text = '\n'.join(out) + '\n'
(HERE / 'out' / tag / 'SUMMARY.md').write_text(text, encoding='utf-8', newline='\n')
print(text)
