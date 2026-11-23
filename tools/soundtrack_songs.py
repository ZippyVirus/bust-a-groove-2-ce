"""Song registry for Options > SOUND OPTION > SOUNDTRACK and the per-scene song choice. NEW CE tool (2026-11-18).

tools/soundtrack_songs.json is the one list of songs with more than one version: the resident picker's table
(tools/soundtrack_pick.py), the save tail's slots, the SOUNDTRACK screen's lists and the tests all come from it.
Design: notes/soundtrack_menu_20261118/PLAN.md s4.1. A port adds a song by adding an entry with the next free slot
(docs/PORTING_BAG1.md); its title must be in tools/song_title.py NAMES.

    python tools/soundtrack_songs.py [REGISTRY.json]     # validate, print groups, weights and the picker table
"""
import json
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REGISTRY = ROOT / 'tools/soundtrack_songs.json'
TAIL_SIZE = 56                  # save tail bytes: [0] format marker, [1 + slot], [CPU_LEVEL_AT]; record +0x94..+0xCB (< checksum 0xFC)
CPU_LEVEL_AT = 52               # the VERSUS CPU LEVEL box's last level (select_soundtrack/versus_players.c, 2026-11-22; 0 = never set)
VS_LAST_AT = 53                 # 3 bytes (2026-11-23): P1's and P2's last VERSUS cell + 1 (versus_players.c Versus_Update), then
                                # each side's last command difficulty, 2 bits per side (select_variants.c command_keep)
CAPACITY = 51                   # entries ([1 + slot]; TAIL_SIZE - 1 until 2026-11-22, when the tail grew by a word for the CPU level)
MAX_TRACK = 224                 # Xa_Play refuses tracks >= 224 (80035774 slti s1, 224)
TAGS = ('US', 'JP', 'KR')
AFTER_STAGE_CLEAR = 0x80        # picker table default byte, bit 7
END = 0xFF                      # picker table key that ends it
OBJECTS = 24


def registry_path():
    env = os.environ.get('BAG2CE_SOUNDTRACK_SONGS')
    return Path(env) if env else REGISTRY


def load(registry=None):
    """The registry document (validated). `registry`: a path, a dict (test fixture) or None."""
    if isinstance(registry, dict):
        doc = registry
    else:
        doc = json.loads(Path(registry or registry_path()).read_text(encoding='utf-8'))
    validate(doc)
    return doc


def entries(doc):
    """Every entry in slot order, with its group: [(slot, group, entry)]."""
    out = [(e['slot'], g, e) for g in doc['groups'] for e in g['entries']]
    return sorted(out, key=lambda x: x[0])


def validate(doc):
    if doc.get('schema') != 1:
        raise ValueError('soundtrack registry: schema 1 expected')
    slots, tracks = set(), set()
    for g in doc['groups']:
        if len(g['entries']) < 2:
            raise ValueError(f"{g['name']}: a group needs two or more entries")
        if not g.get('owners'):
            raise ValueError(f"{g['name']}: no character-select owner")
        for o in g['owners']:
            if not 0 <= o['object'] < OBJECTS or not o.get('variant'):
                raise ValueError(f"{g['name']}: owner {o} needs a select object 0..23 and a variant")
        shares = 0.0
        for e in g['entries']:
            t, s = e['track'], e['slot']
            if not 0 <= t < MAX_TRACK or t in tracks:
                raise ValueError(f"{g['name']}: track {t} is out of range or listed twice")
            if not 0 <= s < CAPACITY or s in slots:
                raise ValueError(f"{g['name']}: slot {s} is out of range or used twice")
            if e.get('tag') not in (None,) + TAGS:
                raise ValueError(f"{g['name']}: tag {e.get('tag')!r}")
            if ('default' in e) == ('share' in e):
                raise ValueError(f"{g['name']} track {t}: exactly one of default / share")
            if 'default' in e and not 0 <= e['default'] <= 100:
                raise ValueError(f"{g['name']} track {t}: default weight 0..100")
            if 'share' in e:
                if not 0 < e['share'] < 1:
                    raise ValueError(f"{g['name']} track {t}: share must be between 0 and 1")
                shares += e['share']
            tracks.add(t)
            slots.add(s)
        if shares >= 1:
            raise ValueError(f"{g['name']}: shares add up to 1 or more")
        if 'share' in g['entries'][0] or g['entries'][0].get('after_stage_clear'):
            raise ValueError(f"{g['name']}: the first entry is the stage's own track: give it a default weight")
    if slots != set(range(len(slots))):
        raise ValueError(f'soundtrack registry: slots must be 0..{len(slots) - 1} without gaps (append-only)')


def default_weights(group):
    """[weight] of the group's entries. A `share` p becomes w = S * p / (1 - P) (S: the sum of the default
    weights, P: the sum of the group's shares; the plan's S * p / (1 - k * p) for k equal shares): with the shared
    entries at those weights, each is drawn with chance p (two songs at 100 and one share 0.25 give 67).
    Rounded, at least 1, at most 100."""
    plain = sum(e['default'] for e in group['entries'] if 'default' in e)
    total = sum(e.get('share', 0) for e in group['entries'])
    return [e['default'] if 'default' in e else max(1, min(100, round(plain * e['share'] / (1 - total))))
            for e in group['entries']]


def picker_table(doc):
    """Bytes of Song_Table: {track, key (the group's default track), default byte} per entry in slot order, then a
    key END. Default byte: the weight, bit 7 = after_stage_clear."""
    out = bytearray()
    for slot, g, e in entries(doc):
        w = default_weights(g)[g['entries'].index(e)]
        out += bytes((e['track'], g['entries'][0]['track'], w | (AFTER_STAGE_CLEAR if e.get('after_stage_clear') else 0)))
    return bytes(out + bytes((0, END, 0)))


def table_header(doc):
    table = picker_table(doc)
    rows = ', '.join(f'0x{b:02X}' for b in table)
    return ('/* Generated by tools/soundtrack_songs.py from tools/soundtrack_songs.json; do not edit. */\n'
            f'#define SONG_TAIL_SIZE {TAIL_SIZE}\n'
            '__attribute__((section(".rodata.Song_Table"))) const u8 Song_Table[] = {\n'
            f'    {rows}\n}};\n')


def variant_tracks(doc=None):
    """{track: its group's default track} for every entry that is not a group's first."""
    doc = doc or load()
    return {e['track']: g['entries'][0]['track'] for g in doc['groups'] for e in g['entries'][1:]}


def tracks(doc=None):
    doc = doc or load()
    return [e['track'] for _, _, e in entries(doc)]


def group_of_default(doc, track):
    return next((g for g in doc['groups'] if g['entries'][0]['track'] == track), None)


def shown_tags(doc, names):
    """{track: tag shown after its title}: an entry's tag shows only where another entry of its list has the same
    title (names: tools/song_title.py NAMES)."""
    out = {}
    for g in doc['groups']:
        titles = [names[e['track']] for e in g['entries']]
        for e, t in zip(g['entries'], titles):
            if titles.count(t) > 1:
                if not e.get('tag'):
                    raise ValueError(f"{g['name']}: track {e['track']} shares its title {t!r} and has no tag")
                out[e['track']] = e['tag']
    return out


if __name__ == '__main__':
    doc = load(sys.argv[1] if len(sys.argv) > 1 else None)
    for g in doc['groups']:
        print(g['name'], [(e['track'], e['slot']) for e in g['entries']], default_weights(g))
    print(picker_table(doc).hex(' '))
