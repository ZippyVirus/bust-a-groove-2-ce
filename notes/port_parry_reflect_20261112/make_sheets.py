"""Contact sheet per port from runtime/<tag>_results.json: one row per reflect / re-counter / resolution, in order,
each frame labelled with its time and the logged MatchSide/pair state. Writes <tag>_sheet.jpg here."""
import json, sys
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
RT = HERE / 'runtime'
W = 300


def sheet(tag, limit=4):
    r = json.loads((RT / f'{tag}_results.json').read_text())
    rows = []
    for m, match in enumerate(r['matches']):
        for e in match['events']:
            if e['kind'] == 'launch' or not e.get('shots'):
                continue
            rows.append((m, e))
    keep = [x for x in rows if x[1]['kind'] == 'reflect'][:limit] + [x for x in rows if x[1]['kind'] == 'recounter'][:2] + \
        [x for x in rows if x[1]['kind'] == 'resolved after reflect' and x[1]['at']['p1']['hit']][:2]
    keep.sort(key=lambda x: (x[0], x[1]['at']['t']))
    if not keep:
        return None
    h = None
    cols = max(len(e['shots']) for _, e in keep)
    out = None
    for i, (m, e) in enumerate(keep):
        for j, s in enumerate(e['shots']):
            im = Image.open(RT / 'shots' / s['file']).convert('RGB')
            h = h or int(im.height * W / im.width)
            im = im.resize((W, h))
            if out is None:
                out = Image.new('RGB', (W * cols, (h + 34) * len(keep)), 'black')
            out.paste(im, (j * W, i * (h + 34) + 34))
            d = ImageDraw.Draw(out)
            sp = s['sample']
            d.text((j * W + 4, i * (h + 34) + 2), f"m{m} {e['kind']} +{s['t'] - e['at']['t']:.1f}s", fill='yellow')
            d.text((j * W + 4, i * (h + 34) + 16), f"P1 st{sp['p1']['attack_state']} pw{sp['p1']['power']} hit{sp['p1']['hit']}"
                   f" | pair {sp['pair']['src']}->{sp['pair']['dst']} a{sp['pair']['armed']}", fill='white')
    path = HERE / f'{tag}_sheet.jpg'
    out.save(path, quality=80)
    return path


if __name__ == '__main__':
    for tag in sys.argv[1:]:
        print(sheet(tag))
