"""Stage overlays must end below the per-frame draw work area (NEW CE tool, 2026-11-23).

Stage packages install at STAGE_BASE 801DB1B8 (body + bss, DBI_ header). During a match the stage node
list and the dancer draw wrappers (exe 80029F04 / 80029D4C) run with 0x15060..0x15068-byte stack frames whose
bottom was measured as low as 801EA290 (Heat vs Kitty-N, image combat-rebalance-n; Mesh_Draw sp 801EA5D8 /
801EA290). Seam vertices and the lit-colour table are written there every frame. Two CE packages ran past it:
Hamm's (row 49, end 801EC09C: reserved-instruction exception at 801EBD58 on VS stage 21, the floor clipper's
`.far` piece) and Gas-O's (row 210, end 801EA2FC: the tail of his camera C; bus error on VS stage 23).
Evidence: notes/code_space_20261123/HANDOFF.md section 9 (branch claude/code-space-20261123) and
notes/stage_overlay_limit_20261123/HANDOFF.md.

LIMIT 801EA000 keeps 0x290 bytes below the lowest measured frame for deeper call chains. Retail stage 11
(row 241, 801EA098 with its bss; g_Stage11Side 801EA08C lives there) is retail layout and may keep its
retail end; nothing else may pass LIMIT.

Hamm's package is the preserved Studio component 'Hamm - Stage' (69,348 bytes). Everything past the event
handlers (801E955C) is the dead camera copy (notes/HAMM_PORT.md, tools/bag1_event_camera.py) apart from the
floor clipper's `.far` piece (tools/hamm_floor.py). install() cuts the disc copy at HAMM_CUT after the Studio
edits (tools/build.py, before the relink), after proving that nothing on the disc refers into the cut bytes.
The Studio component keeps its full size; the disc row is the component's first HAMM_CUT - STAGE_BASE bytes.

    python tools/stage_overlay_limit.py <BUST2.BIN>     report every stage overlay's end
"""
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
STAGE_BASE = 0x801DB1B8
DRAW_FRAME_LOW = 0x801EA290              # lowest draw-frame bottom measured during matches (2026-11-23)
LIMIT = DRAW_FRAME_LOW - 0x290           # 801EA000
RETAIL = ROOT / 'extracted/USA/BUST2.BIN'
HAMM_COMPONENT, HAMM_SIZE = 'Hamm - Stage', 69348
HAMM_EVENTS_END = 0x801E955C             # end of the BAG1 event handlers in the dead copy (tools/bag1_event_camera.py)
HAMM_CUT = 0x801E95F0                    # after the floor clipper's `.far` piece (tools/hamm_floor.py FAR_END)


def table(blob):
    if blob[:4] not in (b'DF2_', b'DFS_'):
        return None
    count = struct.unpack_from('<I', blob, 4)[0]
    return [struct.unpack_from('<II', blob, 8 + 8 * i) for i in range(count)]


def stage_candidates(archive):
    """{row: DBI_ bytes} of every top-level row whose child 0 is a code overlay."""
    out = {}
    for row, (off, size) in enumerate(table(archive)):
        rows = table(archive[off:off + size])
        if not rows:
            continue
        o, n = rows[0]
        dbi = archive[off + o:off + o + n]
        if dbi[:4] == b'DBI_':
            out[row] = dbi
    return out


def is_stage(dbi):
    import overlays as ov
    body = struct.unpack_from('<I', dbi, 4)[0]
    base, _, _ = ov.detect_base(dbi[12:12 + body], lo=0x801C0000, hi=0x80200000)
    return base == STAGE_BASE


def registered_rows():
    """Stage rows the port registry names: they are stage overlays whatever the detector says."""
    import port_registry
    rows = {p['stage_row'] for p in json.loads((ROOT / 'tools/bag1_ports.json').read_text())['ports']}
    rows |= {port_registry.stage_row(e) for e in port_registry.ADDED_STAGES}
    return rows


def end_of(dbi):
    body, bss = struct.unpack_from('<II', dbi, 4)
    return STAGE_BASE + body + bss


def retail_ends():
    retail = RETAIL.read_bytes()
    return {row: end_of(d) for row, d in stage_candidates(retail).items() if is_stage(d)}


def stage_overlays(archive, registered=None):
    """[(row, end, body, bss)] of every stage overlay in a BUST2.BIN."""
    registered = registered_rows() if registered is None else registered
    out = []
    for row, dbi in stage_candidates(archive).items():
        if row in registered or is_stage(dbi):
            body, bss = struct.unpack_from('<II', dbi, 4)
            out.append((row, end_of(dbi), body, bss))
    missing = set(registered) - {r for r, *_ in out}
    if missing:
        raise ValueError(f'registered stage rows without a DBI_ child 0: {sorted(missing)}')
    return sorted(out)


def violations(archive, retail=None, registered=None):
    """Stage overlays that end past LIMIT. A row may keep a retail end past LIMIT only with retail's own
    body and bss sizes (retail layout); anything grown, moved or added must end at or below LIMIT."""
    retail = retail_ends() if retail is None else retail
    bad = []
    for row, end, body, bss in stage_overlays(archive, registered):
        if end <= LIMIT:
            continue
        if row in retail and end == retail[row]:
            continue
        bad.append(dict(row=row, end=f'{end:08X}', body=body, bss=bss, past=end - LIMIT))
    return bad


def check(archive, what='BUST2.BIN'):
    bad = violations(archive)
    if bad:
        raise ValueError(f'{what}: stage overlays end past {LIMIT:08X} (the per-frame draw work area reaches '
                         f'{DRAW_FRAME_LOW:08X} and overwrites them; tools/stage_overlay_limit.py): {bad}')
    return len(stage_overlays(archive))


# --- references into a byte range -------------------------------------------------------------------------
LOADS_STORES = set(range(32, 47)) | {9, 13}          # lb..sw, lwc/swc-ish, addiu, ori


def references(body, base, lo, hi, pairs=True):
    """[(address, kind, target)] of words in body (loaded at base) that point into lo..hi: j/jal targets,
    32-bit pointers and (pairs=True) lui + immediate pairs. Words inside lo..hi are not sources."""
    n = len(body) // 4
    w = struct.unpack_from(f'<{n}I', body, 0)
    out = []
    for i in range(n):
        pc = base + 4 * i
        if lo <= pc < hi:
            continue
        op = w[i] >> 26
        if op in (2, 3):
            t = (pc + 4) & 0xF0000000 | (w[i] & 0x3FFFFFF) << 2
            if lo <= t < hi:
                out.append((pc, 'jal' if op == 3 else 'j', t))
        if lo <= w[i] < hi:
            out.append((pc, 'word', w[i]))
        if pairs and op == 15:
            rt, high = (w[i] >> 16) & 31, (w[i] & 0xFFFF) << 16
            for k in range(i + 1, min(n, i + 24)):
                x = w[k]
                xop, xrs, xrt = x >> 26, (x >> 21) & 31, (x >> 16) & 31
                if xop in LOADS_STORES and xrs == rt:
                    imm = x & 0xFFFF
                    t = (high | imm) if xop == 13 else (high + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
                    if lo <= t < hi and not (lo <= base + 4 * k < hi):
                        out.append((base + 4 * k, 'pair', t))
                if xop == 15 and xrt == rt:
                    break                              # register reloaded
    return out


def hamm_row():
    """Hamm's stage row: the Studio component's locator in patches/ghidra/edits.json."""
    doc = json.loads((ROOT / 'patches/ghidra/edits.json').read_text())
    c = next(x for x in doc['components'] if x['name'] == HAMM_COMPONENT)
    loc = c['locator']
    if loc['kind'] != 'overlay' or len(loc['path']) != 2 or loc['path'][1] != 0 or c['size'] != HAMM_SIZE:
        raise ValueError(f'{HAMM_COMPONENT}: locator/size changed ({loc}, {c["size"]}); revisit the trim')
    return loc['path'][0]


def tail_references(archive, exe, row, cut, end):
    """Every reference into cut..end: the package itself (with lui pairs), the executable and every other
    code overlay (plain pointers and jumps only: their lui pairs into the stage window belong to whichever
    stage is loaded, such as g_Stage11Side 801EA08C)."""
    refs = []
    rows = stage_candidates(archive)
    dbi = rows[row]
    body = dbi[12:12 + struct.unpack_from('<I', dbi, 4)[0]]
    refs += [('stage', *r) for r in references(body, STAGE_BASE, cut, end)]
    if exe is not None:
        refs += [('exe', *r) for r in references(exe[0x800:], 0x80010000, cut, end, pairs=False)]
    for other, d in rows.items():
        if other != row:
            b = d[12:12 + struct.unpack_from('<I', d, 4)[0]]
            refs += [(f'row {other}', *r) for r in references(b[:len(b) & ~3], 0, cut, end, pairs=False)
                     if r[1] == 'word']
    return refs


def trim_hamm(archive, exe=None, log=print):
    """The archive with Hamm's stage package cut at HAMM_CUT (no-op when the row is already cut)."""
    from hiro_jp import table as htable, entry, room, with_child
    row = hamm_row()
    toc = htable(archive)
    blob = bytes(entry(archive, toc, row))
    dbi = blob[table(blob)[0][0]:][:table(blob)[0][1]]
    body, bss = struct.unpack_from('<II', dbi, 4)
    if body + bss == HAMM_CUT - STAGE_BASE:
        return archive
    if (body, bss, len(dbi)) != (HAMM_SIZE, 0, 12 + HAMM_SIZE):
        raise ValueError(f'row {row}: not the {HAMM_SIZE}-byte Studio package ({body}, {bss}, {len(dbi)})')
    refs = tail_references(archive, exe, row, HAMM_CUT, STAGE_BASE + body)
    if refs:
        raise ValueError(f'{HAMM_COMPONENT}: references into the cut tail {HAMM_CUT:08X}..'
                         f'{STAGE_BASE + body:08X}: {[(s, f"{a:08X}", k, f"{t:08X}") for s, a, k, t in refs[:12]]}')
    cut = b'DBI_' + struct.pack('<II', HAMM_CUT - STAGE_BASE, 0) + dbi[12:12 + HAMM_CUT - STAGE_BASE]
    new = with_child(blob, 0, cut)
    out = bytearray(archive)
    space = room(toc, row, len(out))
    where = toc[row][0]
    out[where:where + space] = new.ljust(space, b'\0')
    struct.pack_into('<II', out, 8 + 8 * row, where, len(new))
    log(f'Hamm stage (row {row}) cut at {HAMM_CUT:08X}: {STAGE_BASE + body - HAMM_CUT} dead bytes dropped, '
        f'no references into them')
    return bytes(out)


def install(archive, exe, log=print):
    """Build step (tools/build.py, after the Studio edits, before the relink): trim, then check every stage."""
    out = trim_hamm(archive, exe, log=log)
    n = check(out, 'prelink BUST2.BIN')
    log(f'{n} stage overlays end at or below {LIMIT:08X} (retail stage-11 layout kept)')
    return out


if __name__ == '__main__':
    data = Path(sys.argv[1]).read_bytes()
    retail = retail_ends()
    for row, end, body, bss in stage_overlays(data):
        flag = '' if end <= LIMIT else (' retail layout' if retail.get(row) == end else '  PAST LIMIT')
        print(f'row {row:3d}  body {body:6d}  bss {bss:6d}  end {end:08X}{flag}')
