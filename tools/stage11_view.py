"""BAG2's stage-11 "rider" rules (a 1/14 dancer's attack effects, sizes, heights) on Robo-Z (1G)'s stage 25.

NEW CE tool (2026-11-15, user request: "Ensure that the same rendering rules for attacks that appears in Robo Z's 2nd
groove stage apply for 2nd groove characters. Ensure that all attacks render properly in the stage").

BAG2 keys every rider rule on two values: the stage kind, byte 0 of the stage object (*g_StageObject 8008A2C8), == 11,
and g_Stage11Side (801EA08C), the giant side (a dancer whose side differs is the rider). Robo-Z (1G)'s stage runs on
host kind 0, so a tiny BAG2 dancer there drew full-size attack effects (Heat's partly at street height). Making the
real kind 11 is impossible: 92 other kind-11 tests (camera, Actor_BindData/RequestClip scaling, Clip_RootOffset, and
calls into BAG2's stage-11 overlay at 801E3C1C / 801E3C78, which on stage 25 is BAG1 code) must keep seeing kind 0.
Evidence: notes/robo_giant_20261114/STAGE11_SIDE.md, STAGE11_SITES.md (every test classified), sites.json.

Design (one word per patched instruction, no new global, nothing to reset):
  - the stage object loader (Main 80031740) writes byte 0 with `sb` and +4 with `sh`; bytes 1..3 / 6..7 were left as
    heap leftovers (bytes 1, 2 are written later). Two stores widen to `sw` (80031844, 80031C08), so +3 and +6 are 0
    on every stage load: the "rider view" byte +3 and its scale +6 (lhu: +6..7 = 0);
  - every attack/effect kind-11 test (group a of STAGE11_SITES.md: 15 in the executable, per dancer overlay 63..68)
    reads the kind from +3 instead of +0 (its own `lbu`), and the stage scale its rider branch uses from +6 instead
    of +4 (only `lh 4` reads reachable from the kind-11 successor alone);
  - BAG2 Robo-Z Gold's stage INIT sets +3 = 11 and +6 = +4 (robo1_studio.py, the compacted clear at 801DB3FC), so
    BAG2's own stage keeps every retail result; Robo-Z (1G)'s stage sets +3 / +6 / g_Stage11Side each frame
    (decomp/robo1/stage/robo1_stage.c) when a tiny dancer exists.
Not patched (they keep the real kind): group c; Game Flow (match flow, not attacks); Comet / Sushi Boy's tests whose
function indexes actor[g_Stage11Side] (side 2 = "both tiny" would read past the actor table); any `lbu` that also
feeds a group-c test. tools/test_stage11_view.py checks the selection and runs the retail/edited code side by side.

Fix 2026-11-20 (user: "fix Heat's 2nd groove attack not rendering"): sites.json filed some tests under the routine
before their own when the real one is a leaf without a prologue (Heat's projectile setup 801CCE3C under 801CCC10), so
the "reachable without a kind-11 decision" guard walked the wrong routine and a scale read made BEFORE the test was
moved to +6. Heat's setup reads the stage scale first and uses it on every stage (radius = scale * 400 / 256): with
+6 = 0 away from the Robo-Z stages, the fire spiral's points all sat on its centre and drew as zero-width quads
(retail radius 400; runtime/heat_attack_probe.py, heat_setup_bp evidence in HANDOFF.md). The guard now starts from
the nearest call target at or below the test when it is closer than the recorded routine, and edits() puts back
any +6 / +3 read an earlier run patched that the selection no longer picks.

    python tools/stage11_view.py           # print the selection
"""
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
SITES = ROOT / 'notes/robo_giant_20261114/sites.json'
MAIN = 'Main Executable'
KIND_VIEW, SCALE_VIEW = 3, 6            # stage object bytes: rider-view kind (u8), its stage scale (s16)
LOADER_EDITS = {0x80031844: (0xA2760000, 0xAE760000),     # sb s6, 0(s3) -> sw: kind, bytes 1..3 = 0
                0x80031C08: (0xA6640004, 0xAE640004)}     # sh a0, 4(s3) -> sw: scale (lhu), bytes 6..7 = 0
P2_SHIFT = 0x801D3B64 - 0x801CC510      # P2 overlay body vs P1 (same code, STAGE11_SITES.md)
COSTUME2 = 72                           # rows 159..194 = rows 87..122 + 72, byte-identical overlays
UNSAFE_SIDE_INDEX = {'Comet': 0x801CF4F0, 'Sushi Boy': 0x801CF948}   # P1 addresses: actor[side] before the kind test

LOADS = {0x20: 'lb', 0x21: 'lh', 0x23: 'lw', 0x24: 'lbu', 0x25: 'lhu'}


def rs(w): return (w >> 21) & 31
def rt(w): return (w >> 16) & 31
def imm(w): return w & 0xFFFF


def writes(w):
    """Register written by w (None if none); enough for the backward def search."""
    op = w >> 26
    if op == 0:
        f = w & 0x3F
        if f in (0x08, 0x09):
            return 31 if f == 0x09 else None
        if f in (0x0C, 0x0D, 0x18, 0x19, 0x1A, 0x1B, 0x11, 0x13):
            return None
        return (w >> 11) & 31
    if op == 3:
        return 31
    if 0x08 <= op <= 0x0F or 0x20 <= op <= 0x26:
        return rt(w)
    if op == 0x12 and rs(w) in (0, 2):
        return rt(w)
    return None


def branch(w, pc):
    """(kind, target) for a branch or jump at pc, else None. kind: 'b' conditional, 'j' jump, 'jal', 'jr'."""
    op = w >> 26
    if op in (4, 5, 6, 7) or (op == 1 and rt(w) in (0, 1)):
        off = imm(w) - 0x10000 if imm(w) & 0x8000 else imm(w)
        uncond = op == 4 and rs(w) == 0 and rt(w) == 0
        return ('j' if uncond else 'b', pc + 4 + 4 * off)
    if op == 1 and rt(w) in (0x10, 0x11):
        off = imm(w) - 0x10000 if imm(w) & 0x8000 else imm(w)
        return ('jal', pc + 4 + 4 * off)
    if op == 2:
        return ('j', (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2)
    if op == 3:
        return ('jal', (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2)
    if op == 0 and (w & 0x3F) in (0x08, 0x09):
        return ('jr' if (w & 0x3F) == 0x08 else 'jal', None)
    return None


class Code:
    def __init__(self, base, data):
        self.base, self.data = base, data

    def w(self, a):
        o = a - self.base
        return struct.unpack_from('<I', self.data, o)[0] if 0 <= o <= len(self.data) - 4 else None

    def reach(self, starts, limit=4000, only=None):
        """Addresses reachable from starts (delay slots executed; calls return; jr ra ends; any other jr: None =
        'everything', the caller treats it as unknown)."""
        seen, todo = set(), list(starts)
        while todo:
            a = todo.pop()
            while a not in seen:
                w = self.w(a)
                if w is None or len(seen) > limit:
                    return None
                seen.add(a)
                b = branch(w, a)
                if not b:
                    a += 4
                    continue
                kind, target = b
                seen.add(a + 4)                                   # delay slot
                if kind == 'jr':
                    if rs(w) != 31:
                        return None                               # a jump table: unknown successors
                    break
                if kind == 'jal':
                    a += 8
                    continue
                if kind == 'b':
                    if only and a in only:                        # a kind-11 test: its non-11 edge only
                        a = only[a]
                        continue
                    todo.append(target)
                    a += 8
                    continue
                a = target                                        # j
        return seen


def def_of(code, pc, reg, back=24):
    """The instruction (address, word) that last wrote reg before pc, linear search."""
    for k in range(1, back + 1):
        a = pc - 4 * k
        w = code.w(a)
        if w is None:
            return None
        if writes(w) == reg:
            return a, w
    return None


def eleven_successor(code, cmp_at):
    """For `beq/bne rK, rE` at cmp_at comparing with 11: (11-path start, other-path start, rK)."""
    w = code.w(cmp_at)
    if w is None or w >> 26 not in (4, 5):
        return None                                               # not this compare any more (a CE edit)
    op = w >> 26
    kind, target = branch(w, cmp_at)
    taken_is_11 = op == 4
    regs = (rs(w), rt(w))
    k_reg = None
    for r in regs:                                                # the register that holds 11 is the other one
        d = def_of(code, cmp_at, r)
        if d and d[1] >> 26 == 9 and rs(d[1]) == 0 and imm(d[1]) == 11:
            k_reg = regs[1] if r == regs[0] else regs[0]
    if k_reg is None:                                             # 11 set far away: the lbu side tells
        for r in regs:
            d = def_of(code, cmp_at, r)
            if d and d[1] >> 26 == 0x24 and imm(d[1]) in (0, KIND_VIEW):
                k_reg = r
    return (target, cmp_at + 8, k_reg) if taken_is_11 else (cmp_at + 8, target, k_reg)


def components(plan):
    """{row: component name} for the dancer overlays (rows 87..122, 159..194)."""
    out = {}
    for c in plan.m['components']:
        loc = c.get('locator', {})
        row = loc.get('path', [0])[0] if loc.get('kind') == 'overlay' else 0
        if 87 <= row <= 122 or 159 <= row <= 194:
            out[loc['path'][0]] = c['name']
    return out


STAGE_WINDOW = (0x801DB1B8, 0x801EA098)   # the stage overlay (BAG2 stage 11's helpers 801E3C1C / 801E3C78 live here)


def stage_call_flags(code, base, size):
    """Overlay bytes whose load reaches a `jal` into the stage-overlay window within 16 instructions with no real
    kind test (an `lw` of g_StageObject) in between (NEW CE, 2026-11-27).

    BAG2 Heat, Tsutomu, Columbo, Shorty and Michael Doi answer a hit on the stage-11 rider with a private event flag
    (e.g. Heat's 801D2936 / 801D2937) that a per-frame routine turns into `801E3C78(4, 0, 0, 8)`, the helicopter /
    claw event in BAG2's stage-11 overlay, gated by the flag alone. Set from a rider-view test on Robo-Z (1G)'s stage
    25, that call ran BAG1 ST_ROBO's crowd code at the same address and the game crashed (beta report 2026-11-27:
    Heat's Jammer and Tsutomu's door; runtime notes/beta_fixes_20261127). Evidence and scan:
    notes/beta_fixes_20261127/scan_rider_flags.py."""
    out = set()
    for o in range(0, size - 3, 4):
        a = base + o
        w = code.w(a)
        if w >> 26 not in (0x20, 0x24):                          # lb / lbu
            continue
        lui = def_of(code, a, rs(w), back=6)
        if not lui or lui[1] >> 26 != 0x0F:
            continue
        off = imm(w) - 0x10000 if imm(w) & 0x8000 else imm(w)
        flag = ((imm(lui[1]) << 16) + off) & 0xFFFFFFFF
        for k in range(1, 17):
            x = code.w(a + 4 * k)
            if x is None or (x >> 26 == 0x23 and imm(x) == 0xA2C8):   # lw g_StageObject: a real kind test
                break
            if x >> 26 == 3:
                t = (base & 0xF0000000) | (x & 0x3FFFFFF) << 2
                if STAGE_WINDOW[0] <= t < STAGE_WINDOW[1]:
                    out.add(flag)
            if x >> 26 == 0 and (x & 0x3F) == 8:                 # jr: the routine ends
                break
    return out


def arm_stores(code, start, n=24):
    """Overlay bytes a kind-11 arm stores (`sb` through a lui-loaded base) in its first n instructions."""
    his, out = {}, set()
    for k in range(n):
        w = code.w(start + 4 * k)
        if w is None:
            break
        if w >> 26 == 0x0F:
            his[rt(w)] = imm(w) << 16
        elif w >> 26 == 0x28 and rs(w) in his:
            off = imm(w) - 0x10000 if imm(w) & 0x8000 else imm(w)
            out.add((his[rs(w)] + off) & 0xFFFFFFFF)
    return out


def select(plan):
    """[(component, address, old word, new word, why)] for every patched instruction, plus a report."""
    doc = json.loads(SITES.read_text())
    rows = components(plan)
    out, report = [], {'skipped': [], 'counts': {}}
    for mod in doc:
        code_name = mod['code']
        if code_name.startswith('row4 '):
            continue                                              # Game Flow: match flow, not attacks
        if code_name == 'EXE':
            targets = [(MAIN, 0)]
        else:
            row = int(code_name.split()[0][3:])
            targets = [(rows[row], 0)]
            if row + COSTUME2 in rows:
                targets.append((rows[row + COSTUME2], 0))
            else:   # BAG2 Capoeira costume 2: rows 161/162 hold Strike (1G)'s packages, and the game loads
                    # costume 2 from rows 89/90 (port_registry.row_table, ROW_ALIASES), patched here already
                report.setdefault('no_component', []).append(row + COSTUME2)
        name0 = targets[0][0]
        base = int(next(c['base'] for c in plan.m['components'] if c['name'] == name0), 16)
        size = next(c['size'] for c in plan.m['components'] if c['name'] == name0)
        code = Code(base, plan.get(name0, base, size))
        char = ' '.join(code_name.split()[1:-1]) if code_name != 'EXE' else 'EXE'
        p2 = code_name.endswith('P2')
        unsafe = UNSAFE_SIDE_INDEX.get(char)
        if unsafe and p2:
            unsafe += P2_SHIFT
        # call targets inside this program: a test's real routine is the nearest one at or below it (2026-11-20)
        calls = set()
        for o in range(0, size - 3, 4):
            w = code.w(base + o)
            if w >> 26 == 3:
                tgt = (base & 0xF0000000) | (w & 0x3FFFFFF) << 2
                if base <= tgt < base + size:
                    calls.add(tgt)
        c_reads = set()
        for t in mod['tests']:
            if t['group'] == 'c':
                e = eleven_successor(code, int(t['cmp'], 16))
                k = e[2] if e else None
                d = def_of(code, int(t['cmp'], 16), k) if k is not None else None
                if d:
                    c_reads.add(d[0])
        event_flags = stage_call_flags(code, base, size)          # 2026-11-27: flags that gate stage-11 helper calls
        non11 = {}                                                # every kind-11 test: compare -> its non-11 path
        for t in mod['tests']:
            e = eleven_successor(code, int(t['cmp'], 16))
            if e:
                non11[int(t['cmp'], 16)] = e[1]
        entry_reach = {}
        picks = []
        for t in mod['tests']:
            cmp_at = int(t['cmp'], 16)
            if t['group'] == 'c':
                continue
            if unsafe and unsafe in [int(x, 16) for x in t.get('side_sites_in_func', [])] + \
                    [int(x.split()[0], 16) for x in t.get('side', [])]:
                report['skipped'].append((code_name, t['cmp'], 'actor[side] index (Comet/Sushi Boy)'))
                continue
            if t.get('kind_uses') or t.get('other_kind_tests'):
                report['skipped'].append((code_name, t['cmp'], 'kind byte used again'))
                continue
            e = eleven_successor(code, cmp_at)
            if e is None:
                report['skipped'].append((code_name, t['cmp'], 'compare changed (CE edit)'))
                continue
            yes, no, k = e
            d = def_of(code, cmp_at, k) if k is not None else None
            if not d or d[1] >> 26 != 0x24 or imm(d[1]) not in (0, KIND_VIEW):
                report['skipped'].append((code_name, t['cmp'], 'kind read not found'))
                continue
            d = (d[0], d[1] & ~0xFFFF)                            # the retail word (idempotent on a patched plan)
            if d[0] in c_reads:
                report['skipped'].append((code_name, t['cmp'], 'kind read shared with a group-c test'))
                continue
            if arm_stores(code, yes) & event_flags:
                report['skipped'].append((code_name, t['cmp'], 'its 11 arm sets a flag that calls the stage-11 overlay'))
                continue
            picks.append((d[0], d[1], (d[1] & ~0xFFFF) | KIND_VIEW, f'kind-11 test {cmp_at:08X}: kind from +3'))
            fn = int(t['func'], 16)
            fn = max([fn] + [e for e in calls if fn < e <= cmp_at])
            if fn not in entry_reach:
                entry_reach[fn] = code.reach([fn], only=non11)
            free = entry_reach[fn]
            for u in t.get('ptr_uses', []):
                parts = u.split()
                if len(parts) < 3 or parts[1] != 'lh' or not parts[-1].startswith(('4(', '6(')):
                    continue
                a = int(parts[0], 16)
                w = code.w(a)
                if w is None or w >> 26 != 0x21 or imm(w) not in (4, SCALE_VIEW):
                    continue
                w = w & ~0xFFFF | 4
                if free is None or a in free:
                    report['skipped'].append((code_name, u, 'scale read reachable without a kind-11 decision'))
                    continue
                picks.append((a, w, (w & ~0xFFFF) | SCALE_VIEW, f'kind-11 test {cmp_at:08X}: scale from +6'))
        seen = {}
        for a, old, new, why in picks:
            seen[a] = (old, new, why)
        report['counts'][code_name] = len(seen)
        for name, _ in targets:
            for a, (old, new, why) in sorted(seen.items()):
                out.append((name, a, old, new, why))
    return out, report


def unview(mine, retail):
    """mine with every rider-view offset patch (where retail has `lbu x, 0(r)` / `lh x, 4(r)` and mine the same
    instruction at offset 3 / 6) put back to retail's word: what the "BAG2 X is untouched" guards compare."""
    if len(mine) != len(retail):
        return mine
    out = bytearray(mine)
    for o in range(0, len(mine) - 3, 4):
        a, b = struct.unpack_from('<I', mine, o)[0], struct.unpack_from('<I', retail, o)[0]
        if a != b and a & ~0xFFFF == b & ~0xFFFF and (b >> 26, b & 0xFFFF, a & 0xFFFF) in                 ((0x24, 0, KIND_VIEW), (0x21, 4, SCALE_VIEW)):
            out[o:o + 4] = retail[o:o + 4]
    return bytes(out)


def edits(p):
    """Apply the selection and the loader edits to plan p (guarded: each word must be its expected old value)."""
    for a, (old, new) in LOADER_EDITS.items():
        have = struct.unpack('<I', p.get(MAIN, a, 4))[0]
        if have != new:
            assert have == old, f'{MAIN} {a:08X}: {have:08X}, not the retail stage-object store'
            p.put(MAIN, a, struct.pack('<I', new), 'stage object loader: word store, so header bytes 1..3 / 6..7 '
                  'start at 0 (+3 / +6: the CE rider view, stage11_view.py)', True)
    picks, report = select(p)
    for name, a, old, new, why in picks:
        have = struct.unpack('<I', p.get(name, a, 4))[0]
        if have == new:
            continue
        assert have == old, f'{name} {a:08X}: {have:08X}, expected {old:08X}'
        p.put(name, a, struct.pack('<I', new), why + ' (NEW CE rider view, stage11_view.py)', True)
    report['reverted'] = revert_unpicked(p, {(n, a) for n, a, *_ in picks})
    return report


def revert_unpicked(p, picked):
    """Put back every rider-view offset patch (baseline `lbu x, 0(r)` / `lh x, 4(r)` now at offset 3 / 6) in the
    dancer overlays that the current selection does not pick (2026-11-20: Heat's setup scale read)."""
    out = []
    names = set(components(p).values())
    for c in p.m['components']:
        if c['name'] not in names:
            continue
        base, size = int(c['base'], 16), c['size']
        retail = Path(c['baseline']).read_bytes()
        cur = p.get(c['name'], base, size)
        for o in range(0, min(len(retail), size) - 3, 4):
            a, b = struct.unpack_from('<I', cur, o)[0], struct.unpack_from('<I', retail, o)[0]
            if a != b and a & ~0xFFFF == b & ~0xFFFF and (b >> 26, b & 0xFFFF, a & 0xFFFF) in \
                    ((0x24, 0, KIND_VIEW), (0x21, 4, SCALE_VIEW)) and (c['name'], base + o) not in picked:
                p.put(c['name'], base + o, struct.pack('<I', b), 'rider view patch no longer selected: retail read '
                      'back (stage11_view.py fix 2026-11-20)', True)
                out.append((c['name'], f'{base + o:08X}'))
    return out


def main():
    import hamm_studio as hs
    p = hs.Plan()
    picks, report = select(p)
    print(len(picks), 'words in', len({n for n, *_ in picks}), 'components')
    print('rows without a Studio component:', report.get('no_component'))
    for k, v in report['counts'].items():
        print(f'  {k}: {v}')
    print('skipped:')
    for s in report['skipped']:
        print('  ', s)


if __name__ == '__main__':
    main()
