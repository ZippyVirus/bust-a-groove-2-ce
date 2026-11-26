"""Mix command chart (magazine flowchart style) for the rebalanced Mix lists. NEW CE 2026-11-19.

Reads tools/combat/mix_lists.json (tools/combat/mix_rebalance.py) and the audit
notes/combat_rebalance_20261117/mix_audit_before.csv (the lists before the change) and writes
notes/combat_rebalance_20261117/mix_chart.html: per character the both-dancer commands as BAG2's own command
flow (Cmd_BothTurnPairTable, Game Flow 8009EC98: each level is a chain; a Just at some steps drops to the
next chain one step further on), the solo commands, and under every changed command the original (struck through)
and, where it differs, the 2026-11-19 version (notes/combat_rebalance_20261117/mix_lists_20261119_aggressive.json,
dashed; 2026-11-20 recalibration).

    python tools/combat/mix_chart.py
"""
import csv
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import bag1_commands as b      # noqa: E402

DATA = ROOT / 'tools/combat/mix_lists.json'
AUDIT = ROOT / 'notes/combat_rebalance_20261117/mix_audit_before.csv'
PREVIOUS = ROOT / 'notes/combat_rebalance_20261117/mix_lists_20261119_aggressive.json'
RECAL = ROOT / 'notes/combat_rebalance_20261117/mix_lists_20261120_recalibrated.json'    # 2026-11-21: the third version
OUT = ROOT / 'notes/combat_rebalance_20261117/mix_chart.html'
FINISHERS = [4, 10, 16, 22, 30, 36, 40, 42]


def flow():
    """Chains (rows) of the both-dancer ids with their grid column, and the Just branches."""
    t = b.BOTH_TURN_PAIRS
    nxt = {i: (t[2 * i], t[2 * i + 1]) for i in range(1, 43)}      # (after a Just, otherwise)
    starts = [1, 5, 11, 17, 23]
    col, rows = {}, []
    for s in starts:
        col[s] = 0
    # walk every chain; a Just target sits one row down and one column on
    pending = list(starts)
    seen = set()
    while pending:
        s = pending.pop(0)
        if s in seen:
            continue
        row, i = [], s
        while i and i not in seen:
            seen.add(i)
            row.append(i)
            just, good = nxt[i]
            if just != good and just:
                col.setdefault(just, col[i] + 1)
                pending.append(just)
            if good:
                col.setdefault(good, col[i] + 1)
            i = good
        rows.append(row)
    rows.sort(key=lambda r: r[0])
    branches = [[i, nxt[i][0]] for i in range(1, 43) if nxt[i][0] != nxt[i][1] and nxt[i][0]]
    return rows, col, branches


def main():
    doc = json.loads(DATA.read_text(encoding='utf-8'))
    prev = json.loads(PREVIOUS.read_text(encoding='utf-8'))['characters'] if PREVIOUS.exists() else {}
    recal = json.loads(RECAL.read_text(encoding='utf-8'))['characters'] if RECAL.exists() else {}
    before = {}
    for r in csv.DictReader(AUDIT.open(encoding='utf-8')):
        if r['mode'] == 'mix':
            before.setdefault(r['character'], {}).setdefault(r['id'], r['inputs'])
    chars = []
    for name, d in doc['characters'].items():
        parent = d.get('parent')                  # a 1st Groove version is compared with its counterpart's lists
        chars.append(dict(name=name, source=d['source'], bpm=d['bpm'], lists=d['lists'],
                          old=doc['characters'][parent]['lists'] if parent else before[name], cmp=parent,
                          report=d.get('report'), style=d.get('style'), share=d.get('curve_scale'),
                          prev=prev.get(name, {}).get('lists'), prev_report=prev.get(name, {}).get('report'),
                          rec=recal.get(name, {}).get('lists'), rec_report=recal.get(name, {}).get('report'),
                          packed=d.get('packed_bytes'), region=d.get('region_bytes')))
    rows, col, branches = flow()
    data = dict(chars=chars, rows=rows, col={str(k): v for k, v in col.items()}, branches=branches,
                finishers=FINISHERS, pace=doc['pace'], curve=doc.get('curve'), offsets=doc.get('offsets', {}))
    html = TEMPLATE.replace('__DATA__', json.dumps(data, separators=(',', ':')))
    OUT.write_text(html, encoding='utf-8', newline='\n')
    print(f'wrote {OUT.relative_to(ROOT)} ({len(html)} bytes, {len(chars)} characters)')


TEMPLATE = r'''<title>BAG2CE Mix Chart</title>
<meta name="claude:viewport-fit-sides" content="cover">
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Bungee&family=Barlow+Condensed:wght@500;700&family=Barlow:wght@400;600&display=swap">
<style>
/* Layout: a strategy-guide spread. Masthead band, character picker, then per character a staircase flowchart
   (levels as chains, Just branches dropping diagonally), a solo panel and the before/after pace strip. */
:root {
  --paper: #f3f5fb; --panel: #ffffff; --ink: #161a33; --muted: #5d6385; --rule: #d6daea;
  --hot: #e0216f; --sun: #ffcf3a; --cyan: #12a4c9; --keycap: #262b4d; --keyfg: #ffffff;
  --tri: #1f9f6b; --cir: #d93a46; --crs: #3f6fe0; --sqr: #c254b8;
  --old: #9aa0bd; --band: #161a33; --bandfg: #ffffff; --chip: #e7eaf6;
  --display: "Bungee", "Arial Black", Impact, sans-serif;
  --label: "Barlow Condensed", "Arial Narrow", "Roboto Condensed", sans-serif;
  --body: "Barlow", "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
}
@media (prefers-color-scheme: dark) { :root:not([data-theme="light"]) {
  --paper: #0e1124; --panel: #171b36; --ink: #eef0ff; --muted: #a3a9cc; --rule: #2c3259;
  --hot: #ff4d93; --sun: #ffd65a; --cyan: #3cc6e8; --keycap: #e9ecff; --keyfg: #161a33;
  --tri: #39c98c; --cir: #ff5c67; --crs: #6f97ff; --sqr: #e27bd8;
  --old: #6b7299; --band: #050714; --bandfg: #ffffff; --chip: #222748; color-scheme: dark } }
:root[data-theme="dark"] {
  --paper: #0e1124; --panel: #171b36; --ink: #eef0ff; --muted: #a3a9cc; --rule: #2c3259;
  --hot: #ff4d93; --sun: #ffd65a; --cyan: #3cc6e8; --keycap: #e9ecff; --keyfg: #161a33;
  --tri: #39c98c; --cir: #ff5c67; --crs: #6f97ff; --sqr: #e27bd8;
  --old: #6b7299; --band: #050714; --bandfg: #ffffff; --chip: #222748; color-scheme: dark }
* { box-sizing: border-box }
body { background: var(--paper); color: var(--ink); font: 400 15px/1.5 var(--body); margin: 0 }
.wrap { padding-left: max(16px, env(safe-area-inset-left, 0px)); padding-right: max(16px, env(safe-area-inset-right, 0px)); max-width: 1320px; margin: 0 auto }
header.mast { background: var(--band); color: var(--bandfg); padding-block: 22px 18px; border-bottom: 6px solid var(--hot) }
header.mast h1 { font: 400 clamp(26px, 5vw, 44px)/1 var(--display); margin: 0; letter-spacing: .5px; text-wrap: balance }
header.mast h1 span { color: var(--sun) }
header.mast p { margin: 8px 0 0; max-width: 70ch; color: #c9cdea }
.eyebrow { font: 700 13px/1 var(--label); letter-spacing: .14em; text-transform: uppercase; color: var(--sun) }
nav.pick { display: flex; flex-wrap: wrap; gap: 6px; padding-block: 16px 6px }
nav.pick a { font: 700 14px/1 var(--label); letter-spacing: .04em; text-decoration: none; color: var(--ink); background: var(--chip);
  padding: 8px 10px; border-radius: 3px; border: 1px solid transparent }
nav.pick a.new { box-shadow: inset 3px 0 0 var(--hot) }
nav.pick a.inh { box-shadow: inset 3px 0 0 var(--cyan) }
nav.pick a.ref { box-shadow: inset 3px 0 0 var(--muted) }
nav.pick a[aria-current="page"] { background: var(--ink); color: var(--paper) }
nav.pick a:focus-visible, button:focus-visible { outline: 3px solid var(--sun); outline-offset: 2px }
.keyrow { display: flex; flex-wrap: wrap; gap: 14px 22px; font: 500 14px/1.2 var(--label); color: var(--muted); padding-block: 4px 14px; align-items: center }
.keyrow i { display: inline-block; width: 12px; height: 12px; vertical-align: -1px; margin-right: 5px }
section.char { padding-block: 10px 40px }
.head { display: grid; grid-template-columns: minmax(0, 1fr) auto; gap: 12px 24px; align-items: end; border-bottom: 3px solid var(--ink); padding-bottom: 10px }
.head h2 { font: 400 clamp(28px, 6vw, 52px)/.95 var(--display); margin: 0 }
.head .tag { font: 700 14px/1 var(--label); letter-spacing: .12em; text-transform: uppercase; padding: 6px 8px; display: inline-block; margin-bottom: 8px }
.tag.rebalanced { background: var(--sun); color: #161a33 } .tag.new { background: var(--hot); color: #fff }
.tag.inherits { background: var(--cyan); color: #fff } .tag.reference { background: var(--muted); color: #fff }
.facts { display: flex; gap: 22px; font: 500 14px/1.2 var(--label); color: var(--muted); text-align: right }
.facts b { display: block; font: 700 26px/1 var(--label); color: var(--ink); font-variant-numeric: tabular-nums }
.style { max-width: 75ch; margin: 12px 0 0; color: var(--ink) }
.style .pair { display: inline-flex; gap: 3px; vertical-align: -5px; margin: 0 4px }
h3 { font: 700 18px/1 var(--label); letter-spacing: .1em; text-transform: uppercase; margin: 28px 0 10px; display: flex; gap: 10px; align-items: center }
h3::after { content: ""; flex: 1; height: 2px; background: var(--rule) }
.scroll { overflow-x: auto; padding-bottom: 6px }
.flow { position: relative; display: grid; grid-template-columns: 112px repeat(8, 150px); gap: 26px 20px; min-width: 1352px; padding: 8px 4px 4px }
.flow svg.links { position: absolute; inset: 0; width: 100%; height: 100%; pointer-events: none; overflow: visible }
.rowlab { font: 700 13px/1.15 var(--label); letter-spacing: .08em; text-transform: uppercase; color: var(--muted); align-self: center }
.rowlab b { display: block; font: 400 20px/1 var(--display); color: var(--ink); letter-spacing: 0 }
.node { position: relative; background: var(--panel); border: 2px solid var(--ink); border-radius: 4px; padding: 6px 7px 7px; min-height: 62px }
.node .id { position: absolute; top: -10px; left: 6px; font: 700 12px/1 var(--label); background: var(--ink); color: var(--paper); padding: 3px 5px; border-radius: 2px; font-variant-numeric: tabular-nums }
.node.fin { border-color: var(--hot); box-shadow: 4px 4px 0 var(--hot) }
.node.fin .id { background: var(--hot); color: #fff }
.node .fl { position: absolute; top: -10px; right: 6px; font: 700 11px/1 var(--label); letter-spacing: .08em; background: var(--hot); color: #fff; padding: 3px 5px; border-radius: 2px }
.cmd { display: flex; flex-wrap: wrap; gap: 3px; margin-top: 6px }
.cmd.old { margin-top: 5px; gap: 2px; opacity: .9 }
.cmd.old svg { width: 13px; height: 13px }
.cmd.old { position: relative }
.cmd.old::after { content: ""; position: absolute; left: -2px; right: -2px; top: 50%; height: 2px; background: var(--old) }
.same { font: 500 12px/1 var(--label); color: var(--muted); margin-top: 5px; letter-spacing: .04em }
.cmd.prev { margin-top: 4px; gap: 2px; opacity: .85; position: relative; padding-bottom: 3px; border-bottom: 2px dashed var(--old) }
.cmd.prev svg { width: 13px; height: 13px }
.cmd.rec { border-bottom-style: dotted }
.vtag { font: 700 10px/1 var(--label); letter-spacing: .06em; color: var(--muted); margin-right: 3px; align-self: center;
  position: relative; z-index: 1; background: var(--panel); padding: 1px 2px }
.cell .v .pv { font-size: 12px; font-weight: 500; color: var(--muted) }
.solo { display: grid; grid-template-columns: repeat(auto-fill, minmax(150px, 1fr)); gap: 22px 16px }
.solo .grp { grid-column: 1 / -1; font: 700 14px/1 var(--label); letter-spacing: .1em; text-transform: uppercase; color: var(--muted); margin-top: 6px }
.strip { display: grid; grid-template-columns: repeat(auto-fill, minmax(140px, 1fr)); gap: 10px }
.cell { background: var(--panel); border: 1px solid var(--rule); border-radius: 4px; padding: 8px 10px }
.cell .g { font: 700 13px/1 var(--label); letter-spacing: .1em; text-transform: uppercase; color: var(--muted) }
.cell .v { font: 700 20px/1.1 var(--label); font-variant-numeric: tabular-nums; margin-top: 4px }
.cell .v s { color: var(--old); font-weight: 500 }
.bar { height: 6px; background: var(--rule); border-radius: 3px; margin-top: 6px; position: relative; overflow: hidden }
.bar span { position: absolute; inset: 0 auto 0 0; background: var(--cyan) }
.bar em { position: absolute; top: 0; bottom: 0; width: 2px; background: var(--hot) }
.cell .f { font: 500 13px/1.2 var(--label); color: var(--muted); margin-top: 6px }
table.over { border-collapse: collapse; width: 100%; min-width: 760px; font: 500 15px/1.3 var(--label); font-variant-numeric: tabular-nums }
table.over th, table.over td { padding: 7px 8px; border-bottom: 1px solid var(--rule); text-align: right; white-space: nowrap }
table.over th:first-child, table.over td:first-child { text-align: left }
table.over th { font-weight: 700; letter-spacing: .08em; text-transform: uppercase; font-size: 13px; color: var(--muted) }
table.over td a { color: var(--ink); font-weight: 700 }
.up { color: var(--tri) }
.notes { max-width: 75ch; color: var(--ink) }
.notes li { margin-bottom: 6px }
footer { color: var(--muted); padding-block: 26px 40px; font-size: 13px; border-top: 1px solid var(--rule); margin-top: 30px }
@media (prefers-reduced-motion: no-preference) { .node { transition: transform .15s } .node:hover { transform: translateY(-2px) } }
@media (max-width: 640px) { .head { grid-template-columns: 1fr } .facts { text-align: left } }
</style>

<header class="mast"><div class="wrap">
  <div class="eyebrow">Bust A Groove 2 CE &middot; Mix mode &middot; middle ground 2026-11-21</div>
  <h1>Mix Command <span>Chart</span></h1>
  <p>Every character's Mix commands after the rebalance, laid out as the game chains them: each level is a row,
  and a Just at a branch point drops you one row down. Under every changed command: the original (struck through) and,
  where they differ, the 2026-11-19 version (dashed) and the 2026-11-20 version (dotted).</p>
</div></header>

<main class="wrap">
  <nav class="pick" id="pick" aria-label="Characters"></nav>
  <div class="keyrow" id="key"></div>
  <div id="view"></div>
  <footer>Generated by tools/combat/mix_chart.py from tools/combat/mix_lists.json (tools/combat/mix_rebalance.py) and the
  command audit. Lists are read input by input, left to right; the last icon is the button pressed on the beat.</footer>
</main>

<script>
const D = __DATA__;
const NS = 'http://www.w3.org/2000/svg';
const slug = n => n.toLowerCase().replace(/&/g, 'and').replace(/[^a-z0-9]+/g, '-').replace(/^-|-$/g, '');
const byslug = Object.fromEntries(D.chars.map(c => [slug(c.name), c]));
const GROUP = {single: 'Single', pair: 'Pair', chain: 'Chain'};

function icon(sym) {
  const s = document.createElementNS(NS, 'svg');
  s.setAttribute('viewBox', '0 0 20 20'); s.setAttribute('width', '19'); s.setAttribute('height', '19');
  s.setAttribute('role', 'img');
  const names = {U: 'Up', R: 'Right', D: 'Down', L: 'Left', O: 'Circle', X: 'Cross', T: 'Triangle', S: 'Square'};
  s.setAttribute('aria-label', names[sym]);
  const add = (tag, attrs) => { const e = document.createElementNS(NS, tag); for (const k in attrs) e.setAttribute(k, attrs[k]); s.appendChild(e); return e; };
  if ('URDL'.includes(sym)) {
    add('rect', {x: 1, y: 1, width: 18, height: 18, rx: 3, fill: 'var(--keycap)'});
    const rot = {U: 0, R: 90, D: 180, L: 270}[sym];
    add('path', {d: 'M10 4 L15.5 11 H12 V16 H8 V11 H4.5 Z', fill: 'var(--keyfg)', transform: `rotate(${rot} 10 10)`});
  } else {
    const col = {O: 'var(--cir)', X: 'var(--crs)', T: 'var(--tri)', S: 'var(--sqr)'}[sym];
    add('circle', {cx: 10, cy: 10, r: 9, fill: 'var(--keycap)'});
    if (sym === 'O') add('circle', {cx: 10, cy: 10, r: 4.6, fill: 'none', stroke: col, 'stroke-width': 2.2});
    if (sym === 'X') add('path', {d: 'M6 6 L14 14 M14 6 L6 14', stroke: col, 'stroke-width': 2.2, 'stroke-linecap': 'round', fill: 'none'});
    if (sym === 'T') add('path', {d: 'M10 5 L15 14 H5 Z', fill: 'none', stroke: col, 'stroke-width': 2, 'stroke-linejoin': 'round'});
    if (sym === 'S') add('rect', {x: 5.5, y: 5.5, width: 9, height: 9, fill: 'none', stroke: col, 'stroke-width': 2});
  }
  return s;
}
function cmd(str, old) {
  const d = document.createElement('div'); d.className = 'cmd' + (old ? ' old' : '');
  str.split(' ').forEach(x => d.appendChild(icon(x)));
  if (old) d.setAttribute('aria-label', 'previous command');
  return d;
}
function node(c, id) {
  const n = document.createElement('div'); n.className = 'node' + (D.finishers.includes(+id) ? ' fin' : '');
  n.dataset.id = id;
  const lab = document.createElement('span'); lab.className = 'id'; lab.textContent = id; n.appendChild(lab);
  if (D.finishers.includes(+id)) { const f = document.createElement('span'); f.className = 'fl'; f.textContent = 'FINISH'; n.appendChild(f); }
  n.appendChild(cmd(c.lists[id]));
  if (c.old[id] && c.old[id] !== c.lists[id]) { const o = cmd(c.old[id], true); o.prepend(el('span', 'vtag', c.cmp ? c.cmp.toUpperCase() : 'ORIG')); n.appendChild(o); }
  else { const s = document.createElement('div'); s.className = 'same'; s.textContent = c.cmp ? 'as ' + c.cmp : 'unchanged'; n.appendChild(s); }
  if (c.prev && c.prev[id] && c.prev[id] !== c.lists[id] && c.prev[id] !== c.old[id]) {
    const p = cmd(c.prev[id]); p.className = 'cmd prev'; p.setAttribute('aria-label', '2026-11-19 command'); p.prepend(el('span', 'vtag', '11-19')); n.appendChild(p);
  }
  if (c.rec && c.rec[id] && c.rec[id] !== c.lists[id] && c.rec[id] !== c.old[id] && !(c.prev && c.rec[id] === c.prev[id])) {
    const r = cmd(c.rec[id]); r.className = 'cmd prev rec'; r.setAttribute('aria-label', '2026-11-20 command'); r.prepend(el('span', 'vtag', '11-20')); n.appendChild(r);
  }
  return n;
}
function el(tag, cls, text) { const e = document.createElement(tag); if (cls) e.className = cls; if (text != null) e.textContent = text; return e; }

function rowLabel(row) {
  const lv = {1: 'Level 0', 5: 'Level 1', 11: 'Level 2', 17: 'Level 3', 23: 'Level 4'}[row[0]];
  const d = el('div', 'rowlab');
  const b = el('b', null, lv ? lv.replace('Level ', 'L') : 'J'); d.appendChild(b);
  d.appendChild(document.createTextNode(lv ? 'chain start' : 'Just route'));
  return d;
}

function flowchart(c) {
  const box = el('div', 'scroll');
  const g = el('div', 'flow'); box.appendChild(g);
  D.rows.forEach((row, r) => {
    const lab = rowLabel(row); lab.style.gridRow = r + 1; lab.style.gridColumn = 1; g.appendChild(lab);
    row.forEach(id => { const n = node(c, String(id)); n.style.gridRow = r + 1; n.style.gridColumn = D.col[id] + 2; g.appendChild(n); });
  });
  const svg = document.createElementNS(NS, 'svg'); svg.setAttribute('class', 'links'); svg.setAttribute('aria-hidden', 'true');
  g.appendChild(svg);
  const draw = () => {
    while (svg.firstChild) svg.removeChild(svg.firstChild);
    const base = g.getBoundingClientRect();
    const at = id => g.querySelector(`.node[data-id="${id}"]`).getBoundingClientRect();
    const line = (x1, y1, x2, y2, color, dash) => {
      const p = document.createElementNS(NS, 'path');
      p.setAttribute('d', `M${x1} ${y1} L${x2} ${y2}`); p.setAttribute('stroke', color); p.setAttribute('stroke-width', '3');
      p.setAttribute('fill', 'none'); if (dash) p.setAttribute('stroke-dasharray', dash);
      p.setAttribute('marker-end', color === 'var(--hot)' ? 'url(#hj)' : 'url(#hg)'); svg.appendChild(p);
    };
    const defs = document.createElementNS(NS, 'defs');
    [['hg', 'var(--muted)'], ['hj', 'var(--hot)']].forEach(([id, col]) => {
      const m = document.createElementNS(NS, 'marker');
      m.setAttribute('id', id); m.setAttribute('viewBox', '0 0 10 10'); m.setAttribute('refX', '8'); m.setAttribute('refY', '5');
      m.setAttribute('markerWidth', '5'); m.setAttribute('markerHeight', '5'); m.setAttribute('orient', 'auto');
      const p = document.createElementNS(NS, 'path'); p.setAttribute('d', 'M0 0 L10 5 L0 10 Z'); p.setAttribute('fill', col);
      m.appendChild(p); defs.appendChild(m);
    });
    svg.appendChild(defs);
    D.rows.forEach(row => row.slice(0, -1).forEach((id, k) => {
      const a = at(id), b = at(row[k + 1]);
      line(a.right - base.left, a.top + a.height / 2 - base.top, b.left - base.left - 2, b.top + b.height / 2 - base.top, 'var(--muted)');
    }));
    D.branches.forEach(([from, to]) => {
      const a = at(from), b = at(to);
      line(a.right - base.left - 18, a.bottom - base.top, b.left - base.left + 18, b.top - base.top - 2, 'var(--hot)', '6 4');
    });
  };
  requestAnimationFrame(draw);
  new ResizeObserver(draw).observe(g);
  return box;
}

function solo(c) {
  const d = el('div', 'solo');
  let last = null;
  for (let id = 50; id <= 80; id++) {
    const grp = id < 53 ? 'single' : id < 65 ? 'pair' : 'chain';
    if (grp !== last) { d.appendChild(el('div', 'grp', GROUP[grp] + (grp === 'chain' ? ' (65-68, 69-72, 73-76, 77-80)' : ''))); last = grp; }
    d.appendChild(node(c, String(id)));
  }
  return d;
}

function strip(c) {
  const d = el('div', 'strip');
  const order = ['L0', 'L1', 'L2', 'L3', 'L4', 'single', 'pair', 'chain'];
  order.forEach(gk => {
    const r = c.report[gk]; const cell = el('div', 'cell');
    cell.appendChild(el('div', 'g', gk.startsWith('L') ? 'Level ' + gk.slice(1) : GROUP[gk]));
    const v = el('div', 'v'); const s = el('s', null, r.steps_before.toFixed(1)); v.appendChild(s);
    const pr = c.prev_report && c.prev_report[gk];
    if (pr) v.appendChild(el('span', 'pv', ' · 11-19: ' + pr.steps_after.toFixed(1)));
    const rr = c.rec_report && c.rec_report[gk];
    if (rr) v.appendChild(el('span', 'pv', ' · 11-20: ' + rr.steps_after.toFixed(1)));
    v.appendChild(document.createTextNode(' → ' + r.steps_after.toFixed(1)));
    cell.appendChild(v);
    const ipsRef = D.pace[gk]; const ips = r.steps_after * c.bpm / 240;
    const bar = el('div', 'bar'); const fill = el('span'); fill.style.width = Math.min(100, 100 * ips / ipsRef) + '%';
    bar.appendChild(fill); cell.appendChild(bar);
    cell.appendChild(el('div', 'f', `${Math.round(100 * ips / ipsRef)}% of Pander/Robo-Z pace · buttons ${Math.round(100 * r.face_before)}→${Math.round(100 * r.face_after)}%`));
    d.appendChild(cell);
  });
  return d;
}

function styleText(c) {
  const p = el('p', 'style');
  const st = c.style || {};
  if (c.source.startsWith('varies')) {
    p.textContent = `A 1st Groove version: dances its BAG1 Normal commands, and ${c.cmp}'s rebalanced Mix lists with a few commands changed by one step, `
      + `taking an arrow from its own BAG1 move where it can. Struck through under a changed command: ${c.cmp}'s version.`;
  } else if (c.source.startsWith('inherits')) {
    p.textContent = `Dances ${c.source.slice(9)}'s rebalanced Mix lists unchanged, as he does ${c.source.slice(9)}'s moves in every mode.`;
  } else if (c.source.startsWith('reference')) {
    p.textContent = 'Reference character: the rebalance measures every other character against its Mix pace. Unchanged.';
  } else if (st.pair) {
    p.appendChild(document.createTextNode((st.inspiration ? `Inspired by ${st.inspiration}. ` : '') + st.why.charAt(0).toUpperCase() + st.why.slice(1) + '. Button pair'));
    const pr = el('span', 'pair'); st.pair.split('').forEach(x => pr.appendChild(icon(x))); p.appendChild(pr);
    p.appendChild(document.createTextNode(`placed ${st.place.replace('_', ' ')}.`));
  } else {
    const faces = Object.entries(st.faces || {}).sort((a, b) => b[1] - a[1]).map(x => x[0]);
    p.appendChild(document.createTextNode('Kept to his or her own habits: added arrows follow the existing moves between arrows ('
      + Object.entries(st.moves || {}).map(([k, v]) => `${k} ${v}`).join(', ') + '), added buttons use the existing favourites'));
    const pr = el('span', 'pair'); faces.slice(0, 4).forEach(x => pr.appendChild(icon(x))); p.appendChild(pr);
    p.appendChild(document.createTextNode('in the places this character already puts them.'));
  }
  return p;
}

function charView(c) {
  const s = el('section', 'char');
  const head = el('div', 'head'); s.appendChild(head);
  const left = el('div'); head.appendChild(left);
  const kind = c.source.split(' ')[0].replace('new', 'new');
  const fam = c.source.startsWith('inherits') || c.source.startsWith('varies');
  const tag = el('span', 'tag ' + (c.source.startsWith('new') ? 'new' : fam ? 'inherits' : c.source.startsWith('reference') ? 'reference' : 'rebalanced'),
    c.source.startsWith('new') ? 'New Mix lists' : c.source.startsWith('varies') ? 'Varies ' + c.cmp : c.source.startsWith('inherits') ? c.source.replace('inherits', 'Inherits') : c.source.startsWith('reference') ? 'Reference' : 'Rebalanced');
  left.appendChild(tag); left.appendChild(el('h2', null, c.name));
  const facts = el('div', 'facts'); head.appendChild(facts);
  const changed = Object.keys(c.lists).filter(k => c.old[k] !== c.lists[k]).length;
  [['Home Stage BPM (reference only)', Math.round(c.bpm)], [c.cmp ? 'varied from ' + c.cmp : 'changed', changed + ' / 73'], ['L0 / L4 inputs', c.report ? c.report.L0.steps_after.toFixed(1) + ' / ' + c.report.L4.steps_after.toFixed(1) : '—']].forEach(([k, v]) => {
    const f = el('div'); const b = el('b', null, String(v)); f.appendChild(b); f.appendChild(document.createTextNode(k)); facts.appendChild(f);
  });
  s.appendChild(styleText(c));
  if (c.report) { s.appendChild(el('h3', null, 'Inputs per command by level: original · 11-19 → now')); s.appendChild(strip(c)); }
  s.appendChild(el('h3', null, 'Both-dancer commands'));
  s.appendChild(flowchart(c));
  s.appendChild(el('h3', null, 'Solo commands'));
  s.appendChild(solo(c));
  return s;
}

function overview() {
  const s = el('section', 'char');
  const head = el('div', 'head'); s.appendChild(head);
  const left = el('div'); head.appendChild(left);
  left.appendChild(el('span', 'tag reference', 'All characters')); left.appendChild(el('h2', null, 'Overview'));
  const ul = el('ul', 'notes');
  [
    "Stage tempo, 2026-11-21: a character's Mix lists are the same on every stage (the game reads them by character, mode and side, never by stage), while the stage's song sets the tempo: a command's inputs always get one bar minus 15 frames, so a 160 BPM stage gives 37% less time than a 100 BPM one. Home Stage BPM is reference only. The lists are balanced at equal tempo: no level of another character goes above 95% of the higher of Pander's and Robo-Z Gold's effort for that level (unless its retail list already did), so a character from a slow home song is not given longer lists for it (MIX_TEMPO.md, MIX_TEMPO_MATRIX.md).",
    "Middle ground 2026-11-21: the 2026-11-20 curve left several characters almost at retail (Bi-O and Chichi & Sally unchanged, Hiro 1 command, Heat 4), while 2026-11-19 was too hard. Each level now aims between the two, measured by execution effort (inputs, direction turns, d-pad/face switches, repeats), not by length: L0 15% of the way from 2026-11-20 toward 2026-11-19, L1 30%, L2 45%, L3 60%, L4 65%, Just routes 75%, solos 35-50%. Every command is one of its three vetted versions (retail, 2026-11-20, 2026-11-19); at most three quarters of a level switch, so each level keeps gentler commands (tools/combat/mix_middle.py; simulated completion rates: MIX_COMPLETION.md).",
    "Recalibrated 2026-11-20: the 2026-11-19 lists moved every level to 85% of Robo-Z and Pander's pace, which made the first levels hard for everyone. Each level now follows a gradual curve (inputs per command, the final button included, at 120 BPM): L0 2.5, L1 3.3, L2 4.0, L3 4.7, L4 5.6; solos 3.8 to 4.5. Slower songs get slightly more inputs, faster songs slightly fewer.",
    "From level 2 on a character keeps a small identity offset: Hamm, Gas-O and Pinky stay simpler; Strike, Kitty-N, Kelly, Michael Doi and Heat a little more technical. Levels 0 and 1 stay accessible for everyone.",
    "Robo-Z and Pander are unchanged and remain the hardest characters to execute (tools/combat/mix_difficulty.py measures direction turns, hand switches and repeats, not only input counts).",
    "Commands only grow (at most 1 step in levels 0 and 1, 2 later); a level already at its target keeps its original lists. Every original command stays inside its new version exactly, final button included. Growth is spread so a level keeps easier and harder commands.",
    "Button share is never forced into a band: no original button is removed and no original arrow becomes a button; inserted steps follow the character's own habits, so Capoeira and the face-button characters stay face-button characters. Arrows-only levels gain a few buttons only through inserted steps.",
    "Frida, Hamm, Pinky and Gas-O had no Mix lists of their own: theirs start from their BAG1 moves. Burger Dog dances Hamm's lists. The 1st Groove versions take their BAG2 counterpart's lists and vary about a fifth of the commands by one step.",
    "COMBAT RULES = CLASSIC restores the original battle rules but not the original Mix lists (Normal and Easy lists are unchanged).",
  ].forEach(t => ul.appendChild(el('li', null, t)));
  s.appendChild(ul);
  s.appendChild(el('h3', null, 'Pace at level 4 and in chains, before → after'));
  const box = el('div', 'scroll'); const t = el('table', 'over'); box.appendChild(t); s.appendChild(box);
  const hr = el('tr'); ['Character', 'Home Stage BPM (reference only)', 'L0', 'L2', 'L4', 'Chain', 'Buttons L4', 'Status'].forEach(h => hr.appendChild(el('th', null, h)));
  const th = el('thead'); th.appendChild(hr); t.appendChild(th);
  const tb = el('tbody'); t.appendChild(tb);
  D.chars.forEach(c => {
    const tr = el('tr');
    const a = el('a', null, c.name); a.href = '#' + slug(c.name); const td = el('td'); td.appendChild(a); tr.appendChild(td);
    tr.appendChild(el('td', null, String(Math.round(c.bpm))));
    ['L0', 'L2', 'L4', 'chain'].forEach(g => {
      const r = c.report && c.report[g];
      tr.appendChild(el('td', r && r.steps_after > r.steps_before ? 'up' : null, r ? `${r.steps_before.toFixed(1)} → ${r.steps_after.toFixed(1)}` : '—'));
    });
    const r4 = c.report && c.report.L4;
    tr.appendChild(el('td', null, r4 ? `${Math.round(r4.face_before * 100)}% → ${Math.round(r4.face_after * 100)}%` : '—'));
    tr.appendChild(el('td', null, c.source));
    tb.appendChild(tr);
  });
  return s;
}

function render() {
  const key = location.hash.slice(1);
  const c = byslug[key];
  document.querySelectorAll('nav.pick a').forEach(a => a.toggleAttribute('aria-current', a.getAttribute('href') === '#' + (c ? key : 'overview')));
  document.querySelectorAll('nav.pick a[aria-current]').forEach(a => a.setAttribute('aria-current', 'page'));
  const v = document.getElementById('view'); v.replaceChildren(c ? charView(c) : overview());
}

const pick = document.getElementById('pick');
const ov = el('a', 'ref', 'Overview'); ov.href = '#overview'; pick.appendChild(ov);
D.chars.forEach(c => {
  const a = el('a', c.source.startsWith('new') ? 'new' : (c.source.startsWith('inherits') || c.source.startsWith('varies')) ? 'inh' : c.source.startsWith('reference') ? 'ref' : null, c.name);
  a.href = '#' + slug(c.name); pick.appendChild(a);
});
const key = document.getElementById('key');
[['var(--sun)', 'Rebalanced'], ['var(--hot)', 'New Mix lists'], ['var(--cyan)', 'From a counterpart'], ['var(--muted)', 'Reference, unchanged']].forEach(([col, t]) => {
  const s = el('span'); const i = el('i'); i.style.background = col; s.appendChild(i); s.appendChild(document.createTextNode(t)); key.appendChild(s);
});
const leg = el('span'); leg.appendChild(document.createTextNode('Grey arrow: next command. Pink dashed arrow: after a Just. Struck-through row: the original command. Dashed row: the 2026-11-19 version. Dotted row: the 2026-11-20 version.')); key.appendChild(leg);
window.addEventListener('hashchange', render);
render();
</script>
'''

if __name__ == '__main__':
    main()
