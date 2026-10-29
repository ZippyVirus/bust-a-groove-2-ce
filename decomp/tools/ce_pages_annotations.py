"""Write decomp/options/ce_pages_annotations.json from the CE Options payload's own symbols.

Addresses come from tools/build_debug_menu.py (the generator that still authors the
payload) and are checked against the mapped Studio baseline, so names cannot drift
from the bytes. Apply with BAG2CE_ApplyAnnotations.java (studio mode), then save
both programs. Analysis only: no program bytes change.
"""
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import build_debug_menu as menu  # noqa: E402

OUT = ROOT/'decomp/options/ce_pages_annotations.json'
PROGRAM = '/CE Workspace/CE Additions/Options/CE Options Pages'
EVIDENCE = 'tools/build_debug_menu.py generate() label table; readable form decomp/options/readable/ce_pages.c.'

# Callable entries. item reads s1 (0x80190000) from CEOptions_Update, so it is not an o32 function.
FUNCTIONS = [
    ('entry', 'CEOptions_Update', 'void CEOptions_Update(void)',
     'Options update for state 21, reached through the loader at 8009D7AC. Blocks pad input while a '
     'page is open, fills the three native label pointers, calls Options_UpdateRetail (80092828), then '
     'draws rows 3-4 and the value column.'),
    ('item', 'CEOptions_DrawItem', None,
     'Private helper: a0 string, a1 row, a2 x. Uses the caller\'s s1 = 0x80190000 for the cursor row; '
     'red palette 6 on the cursor row, else 5. Tail-calls CEOptions_DrawText.'),
    ('popup_bit', 'CEOptions_CursorRowBit', None,
     'Private helper: loads the cursor row (s1+0x1AD5) into t1, then falls through into CEOptions_RowBit.'),
    ('row_bit', 'CEOptions_RowBit', None,
     'Private helper, register results: t1 row -> t2 its setting bit (CEOptions_RowBits), t4 the tweak byte '
     '8004F687, t5 the page\'s two CEOptions_ValueLabels. Uses the caller\'s s0 = CEOptions_State.'),
    ('option_transition_hook', 'CEOptions_TransitionHook', 'int CEOptions_TransitionHook(void)',
     'Replaces the call at 80093364 to Options_TransitionAtPeak (8009638C). Returns 0 while state+3 == 2 '
     '(Stage Select fade pending) so the native list does not open SOUND OPTION.'),
    ('popup_hook', 'CEOptions_PopupHook', 'void CEOptions_PopupHook(void)',
     'Replaces the call at 80092864 to the retail popup routine 800951A0, which it still calls first. '
     'While state+1 is set it draws the US/JP or OFF/ON frame at (VALUE_X-8, row y), inner size 42x10, '
     'through 80096990. Runs after primitive reset and before the panel (layering).'),
    ('sfx', 'CEOptions_PlayEffect', 'void CEOptions_PlayEffect(int id)',
     'Tail-calls the sound-effect routine 8002D230 with a1..a3 = -1.'),
    ('text', 'CEOptions_DrawText', 'void CEOptions_DrawText(char * s, int x, int y, int palette)',
     'Draws Options-font text through 8001F970 with color 128,128,128.'),
]
# `j` instructions that stay inside CEOptions_Update; analysis otherwise splits their targets off as functions.
INTERNAL_JUMPS = ('j enter', 'j launch_viewer')
DATA = [
    ('state', 'CEOptions_State', 'unsigned char[4]',
     '+0 current page (0 main, 1 TWEAKS, 2 SOUNDTRACK, 3 DEBUG, 4 STAGE SELECT, 5 RIVALS); +1 value popup '
     'open; +2 saved main-list row; +3 launch state (2 = Stage Select fade pending). Runtime state: the '
     'disc holds its initial zeros.'),
    ('labels', 'CEOptions_MainLabels', 'pointer[3]',
     'The three label pointers the native main list reads (80093420/70/BC were patched to load them). '
     'Rewritten every frame from CEOptions_PageRows.'),
    ('vlabels', 'CEOptions_ValueLabels', 'pointer[12]',
     'Per page: value text for bit clear, bit set. Only SOUNDTRACK (US/JP) and RIVALS (OFF/ON) are used.'),
    ('pages', 'CEOptions_PageRows', 'pointer[30]',
     'Five row-label pointers per page; an empty string hides a row. Rows 0-2 go to the native list, '
     'rows 3-4 are drawn by CEOptions_Update.'),
    ('rowinfo', 'CEOptions_RowRange', 'unsigned char[12]', 'First and last selectable row per page.'),
    ('parent', 'CEOptions_ParentPage', 'unsigned char[12]',
     'Six parent pages (Back target), followed by six rows to select on return.'),
    ('bits', 'CEOptions_RowBits', 'unsigned char[25]',
     'Saved-setting bit per (page-1)*5+row: SOUNDTRACK rows 1-4 in 8004F687, RIVALS rows 1-2.'),
    ('rowy', 'CEOptions_RowY', 'unsigned char[5]', 'Label y for rows 0-4 (ROW_Y); the cursor sits 2 px higher.'),
]


def main():
    a, payload = menu.generate()
    labels = a.labels
    component = next(c for c in json.loads((ROOT/'BAG2_build/generated/ghidra/workspace.json').read_text())['components']
                     if c['name'] == 'CE Options Pages')
    if Path(component['baseline']).read_bytes() != payload:
        raise SystemExit('Generator output differs from the mapped CE Options Pages baseline; reconcile first.')
    code_end = menu.CODE + 4*len(a.lines)
    functions = [dict(entry=f'{labels[k]:08X}', name=n, confidence='Confirmed', evidence=EVIDENCE, comment=c,
                      **({'prototype': p} if p else {})) for k, n, p, c in FUNCTIONS]
    callable_ = {k for k, *_ in FUNCTIONS} | {k for k, *_ in DATA}
    branch_labels = [dict(at=f'{v:08X}', name='ce_'+k, confidence='Confirmed', evidence=EVIDENCE,
                          comment=f'Generator label {k}.')
                     for k, v in sorted(labels.items(), key=lambda kv: kv[1]) if k not in callable_ and v < code_end]
    data = [dict(at=f'{labels[k]:08X}', name=n, type=t, confidence='Confirmed', evidence=EVIDENCE, comment=c)
            for k, n, t, c in DATA]
    # Strings follow CEOptions_RowY; each is NUL-terminated.
    at = labels['rowy'] + 5
    while at < menu.CODE + len(payload):
        end = payload.index(b'\0', at - menu.CODE) + menu.CODE
        text = payload[at-menu.CODE:end-menu.CODE].decode('ascii')
        name = 'CEOptions_Str_' + (''.join(ch if ch.isalnum() else '_' for ch in text) or 'Empty')
        data.append(dict(at=f'{at:08X}', name=name, type=f'char[{end-at+1}]', confidence='Confirmed',
                         evidence=EVIDENCE, comment=f'"{text}"'))
        at = end + 1
    doc = dict(
        schema=1,
        about='CE Options Pages: the unpacked DEBUG/TWEAKS controller (packed Studio component). Generated by '
              'decomp/tools/ce_pages_annotations.py from the generator symbols; do not edit by hand.',
        types_header='../character_select/readable/bag2_select_types.h', types_category='/BAG2CE_Options',
        sections=[
            # item ends in `j text` (a tail call); without this override its body absorbs text.
            dict(component='CE Options Pages', program=PROGRAM, comments=[], flow_overrides=[dict(
                     at=f"{labels['item_draw']+4:08X}", type='CALL_RETURN',
                     comment='Tail call to CEOptions_DrawText (j with the y argument in the delay slot).')] + [
                     dict(at=f'{menu.CODE+4*i:08X}', type='BRANCH', comment=f'Branch within CEOptions_Update ({line}).')
                     for i, line in enumerate(a.lines) if line in INTERNAL_JUMPS],
                 # CEOptions_Update jumps over its jal helpers (popup_bit/row_bit) to its own tail.
                 analysis_options={'Shared Return Calls.Assume Contiguous Functions Only': False},
                 branch_targets=[dict(at=f'{labels[k]:08X}', name='ce_'+k) for k in ('enter', 'launch_viewer')],
                 functions=functions, labels=branch_labels + data),
            dict(component='Title and Options', program='/CE Workspace/Title and Options', flow_overrides=[],
                 comments=[], labels=[], functions=[dict(
                     entry=f'{menu.CAVE:08X}', name='CEOptions_Loader', confidence='Confirmed', evidence=EVIDENCE,
                     prototype='void CEOptions_Loader(void)',
                     comment='State 21 update (patches/debug_menu_dispatch.patch). First call unpacks the stream at '
                             f'{component["locator"]["stream"]} to {component["locator"]["load"]}, sets the word at '
                             'load-4, calls FlushCache (8004B60C); every call then jumps to CEOptions_Update. '
                             'Its la constants define the CE Options Pages mapping; the build rejects edits that change them.')]),
        ],
        externals=[], globals=[])
    doc['sections'][1]['labels'].append(dict(
        at=component['locator']['stream'], name='CEOptions_PackedStream', confidence='Confirmed', evidence=EVIDENCE,
        comment=f'LZ stream and padding ({component["locator"]["capacity"]} bytes) owned by the CE Options Pages '
                'program. Edit the unpacked program instead; container edits here are rejected at build time.'))
    OUT.write_text(json.dumps(doc, indent=1)+'\n', encoding='utf-8')
    print(f'Wrote {OUT}: {len(functions)} functions, {len(branch_labels)} branch labels, {len(data)} data labels.')


if __name__ == '__main__':
    main()
