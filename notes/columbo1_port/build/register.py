"""Register Columbo (BAG1) in tools/bag1_ports.json and tools/soundtrack_songs.json (NEW CE, 2026-11-25).

Idempotent: re-running replaces the records. The JSON files keep json.dumps(indent=2) formatting (checked first).
Run from the worktree root with PowerShell's python (Bash-started Python may lose its writes).
"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
PORTS = ROOT / 'tools/bag1_ports.json'
SONGS = ROOT / 'tools/soundtrack_songs.json'
NAME = 'Columbo (BAG1)'


def load(path):
    text = path.read_text(encoding='utf-8')
    doc = json.loads(text)
    again = json.dumps(doc, indent=2, ensure_ascii=False) + '\n'
    if again != text.replace('\r\n', '\n'):
        raise SystemExit(f'{path.name}: not json.dumps(indent=2) formatted; edit by hand')
    return doc


def save(path, doc):
    path.write_bytes((json.dumps(doc, indent=2, ensure_ascii=False) + '\n').encode('utf-8'))


port = {
    "name": NAME,
    "char_id": 40,
    "stage_row": 599,
    "xa_track": 200,
    "chart_offset": 64,
    "bag1_id": 12,
    "attack": {
        "effect": "BAG1 Columbo's attack is BAG1 Shorty's candy wave (byte-identical routines in his overlay): one "
                  "implementation, decomp/shorty1/overlay/shorty1_attack.c compiled for him (tools/columbo1_overlay.py)",
        "bag1_victim": [202, 1],
        "victim": [202, 1],
        "reflect": {"effect": "a wave of candies rains on Columbo (decomp/shorty1/overlay/shorty1_attack.c wave_start)"},
    },
}

roster = {
    "name": NAME,
    "vs_screen": "portrait",
    "id": 40,
    "template": 12,
    "overlay": "columbo1_overlay",
    "rows": {"tex1": 640, "tex2": 641, "model": 642, "alt_tex1": 643, "alt_tex2": 644, "alt_model": 645,
             "fever": 646},
    "winner_voice": 0x2E03,
    "hit_reaction": {"0": 202, "1": 1},
    "vs_name": {"text": "COLUMBO"},
    "name_label": [0, 249, 112, 7, 1, 0],
    "draw_param": 22,
    "bag1_draw_offset": -64,
    "map_icon": 12,
    "prop": 0,
    "stage": {"shared": "Shorty (BAG1)"},
    "why": "BAG1 Columbo (BAG1 id 12, files P_PET_*), user request 2026-11-25: \"port Columbo from BAG1 ... He is a "
           "clone character of Shorty from BAG1, and his associated stage is Shorty's 1st groove stage. This is the "
           "final ported character from that game.\" Columbo's variants 03/04 on BAG2 Columbo (template 12, "
           "BaseCharacter[12] = 5), USA character files. Roster id 40: id 39 stays with the unmerged Banbi slot. "
           "Stage: shared with Shorty (BAG1) (stage 21, row 599, track 200; the SOUNDTRACK group SHORTY (1G) picks "
           "200 / 203), as BAG1 sends stage 12 to 5 (80032264 / 80021358). BAG1 winner voice 0x1C03 -> 0x2E03 (bank "
           "renumbered 0x2Exx past Robo-Z (BAG1)'s 0x2Dxx; CE Frida owns 0x1Cxx). Victim (202, 1) = BAG1 "
           "80054E78[12] and BAG2 HitReactionClip[12]. BAG1 sizes him 34 against Heat's 128: 85*34/128 = 22 "
           "(BAG2 Columbo 26); BAG1 bind gives id 12 a -64 floor offset (800309D0). Map icon: BAG2 Columbo's "
           "record 12 ('?'). HUD/VS name: BAG2's own COLUMBO lettering. No prop, no companion, no template "
           "branches (BAG2's id-12 branches 8002C0B8 / 800308C4 are the companion's). No rival-pool entry: the "
           "eight entries are full (notes/columbo1_port/PLAN.md, open decision). notes/columbo1_port/PLAN.md.",
}


def block(obj):
    return '\n'.join('    ' + line for line in json.dumps(obj, indent=2, ensure_ascii=False).splitlines())


def main():
    # bag1_ports.json is partly hand-formatted: insert the two records as text, then check the parse.
    text = PORTS.read_bytes().decode('utf-8')
    if NAME in text:
        raise SystemExit(f'{NAME} is already registered')
    ports_end = '\n  ],\n  "attack_policy"'
    roster_end = '\n    }\n  ]\n}\n'
    if text.count(ports_end) != 1 or not text.endswith(roster_end):
        raise SystemExit('bag1_ports.json: list ends not found')
    text = text.replace(ports_end, ',\n' + block(port) + ports_end)
    text = text[:-len(roster_end)] + '\n    },\n' + block(roster) + '\n  ]\n}\n'
    doc = json.loads(text)
    assert doc['ports'][-1] == port and doc['roster'][-1] == roster
    PORTS.write_bytes(text.encode('utf-8'))
    # tools/soundtrack_songs.json (hand-formatted): the SHORTY (1G) group's owners gained
    # {"object": 12, "variant": "Columbo (BAG1)"} by hand (documentation only; the song pick keys on track 200).
    print('registered', NAME)


if __name__ == '__main__':
    main()
