"""Two-reference proof of the Game Flow C pool (NEW CE 2026-11-26; notes/ce_census_20261126/HANDOFF.md).

Every Game Flow routine CE builds from C (decomp/game_flow/match_judge/*.c, decomp/timing_display) must be vanilla BAG2
plus a marked CE diff. This runs each routine the match-judge differentials cover (tools/test_match_judge_decomp.py:
the same Machine, randomized states, stubs and comparison of all RAM, callee-saved registers and ordered calls) against
two references instead of the Studio image:

  retail  untouched USA Game Flow (extracted/USA/BUST2.BIN entry 4) and executable, against the same sources compiled
          with -DBAG2CE=0 (the vanilla routine: every `#if BAG2CE` block out), placed in retail Game Flow by the real
          pool link (entry veneers at the retail addresses);
  ce      the shipped CE image (a build's prelink/: BUST2.BIN entry 4 with the Game Flow Extension mapped at 801FA000,
          SLUS_011.59), against the sources compiled as CE builds them (BAG2CE=1, the header default), with
          COMBAT RULES (800527FF) drawn from CLASSIC and REBALANCE instead of always CLASSIC.

    python tools/prove_game_flow.py [--image DIR] [--states N] [--units A,B] [--out notes/ce_census_20261126/proof_game_flow.json]

The output lists, per routine and reference, pass (states run) or the first difference. A retail failure is the work
list: the C still carries CE behaviour outside `#if BAG2CE`, or differs from retail. Stubbed callees are only the ones
that exist in the reference image (a CE pool routine has no retail address; calls to it count as a difference).
"""
import argparse
import json
import random
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_match_judge_decomp as M  # noqa: E402
import timing_display as T  # noqa: E402
from ce_census import resolve, dbi_code, exe_code  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
INV = ROOT / 'notes/vanilla_inventory_20261102/inventory.json'
DEFAULT_IMAGE = ROOT / 'BAG2_build/tests/candidate-20261126'   # candidate image C9F79E33 (5d9497bc), pinned 2026-11-27
GFX_CARRY_DATA, GFX_BASE, GFX_SIZE = 0x8009F3E0, 0x801FA000, 0x4000
RULES = M.RULES
WRAPPED = {0x80093954: 'Hud_ResetMatchState'}   # gfx_pool.c __wrap_: the shipped body is entered directly
VARIANT = {0x8005FC18 + 0x31, 0x8005FC18 + 0x32 + 0x31}   # MatchSide.cpu_variant of both sides
BANNERS = {0x80092A10: 'Hud_DrawReady', 0x80092B28: 'Hud_DrawGo', 0x80092C44: 'Hud_DrawStageNumber'}


def retail_entries(module='dbi_4'):
    inv = json.loads(INV.read_text(encoding='utf-8-sig'))
    return {int(f['entry'], 16) for f in inv['functions'] if f['module_id'] == module}


def units():
    """(name, entries, state, stubs(symbols, side)) for every differential class with a routine entry.
    side is 'ref' or 'c'; the stub maps are filtered per reference afterwards."""
    miss = lambda s, side: {**M.STUBS, **({0x800916F8: 'HudPopup_DrawMissText'} if side == 'ref' else
                                          {s['HudPopup_DrawMissText']: 'HudPopup_DrawMissText'})}
    plain = lambda s, side: dict(M.STUBS)
    # the HUD routines (timing_display.c, meter_hud.c; tools/proof_units/game_flow_hud.py, 2026-11-27)
    from proof_units import game_flow_hud as H
    H.mask_extension()           # CE: the extension's CE-only meter statics, as the pool's (NEW_STATE)
    real = H.sprites_realistic   # g_HudSprites texture pages as GetTPage makes them
    hud = [
        ('HudScoreColor', (0x800946D8,), H.score_color_state, plain),
        ('HudScore', (0x80094B44,), H.score_draw_state, plain),
        ('HudPanels', (0x80093FA4, 0x800940FC, 0x8009424C), H.panel_state, plain),
        ('HudGradient', (0x80095520, 0x80095704), H.gradient_state, plain),
        ('HudButtonPopup', (0x800958F4,), H.button_state, plain),
        ('HudCommandRow', (0x80097DA0, 0x800981D4, 0x80098610), H.row_state, plain),
        ('HudBanners', (0x80092FB8, 0x800931E0, 0x80093404, 0x80093620, 0x80093840, 0x80092A10, 0x80092B28,
                        0x80092E78), H.hud_state, plain),
        ('HudStageNumber', (0x80092C44,), H.stage_state, plain),
        ('HudJitterWord', (0x80092818,), H.jitter_state, plain),
        ('HudQuadY85', (0x800919F8,), H.y85_state, plain),
        ('HudRetryMenu', (0x80095F90,), H.retry_state, plain),
        ('HudNameLabel', (0x80093D88,), H.name_state, plain),
        # HudPopup_DrawMissText (800916F8) has no entry in the compiled pool: it runs inside the overlay, unstubbed
        ('HudMissText', (0x80093AD4,), H.miss_state, plain),
        ('HudStock', (0x80095004, 0x800951F0), H.stock_state, H.stock_stubs),
    ]
    return hud + [
        ('CommandSelect', (0x80099280,), M.command_select_state, plain),
        ('LampMeter', M.LampMeterDifferential.entries, M.lamp_state, plain),
        ('PracticeScreens', M.PracticeScreensDifferential.entries, M.practice_state, plain),
        ('HudPopup', M.HudPopupDifferential.entries, M.popup_state, plain),
        ('HudPopups', M.HudPopupsDifferential.entries, real(M.popups_state), miss),
        ('MatchFlow', M.MatchFlowDifferential.entries, M.flow_state, plain),
        ('RetryMenu', M.RetryMenuDifferential.entries, M.pause_state, plain),
        # the banner routines are their own proofs (test_song_title.py): stubbed at their native entries in both
        ('MatchFrame', (T.FRAME[0],), M.frame_state, lambda s, side: {**M.frame_stubs(s), **BANNERS}),
        # vanilla Match_ResetState calls Command_SelectNext (its own unit) where CE calls Combat_ResetThenSelect, and
        # vanilla Chart_Load calls TimingGauge_ScaleToPixels where CE calls CE_TimingScale: stubs in both references
        ('MatchSetup', M.MatchSetupDifferential.entries, M.setup_state,
         lambda s, side: {**M.setup_stubs(s, side == 'ref'), 0x80099280: 'Command_SelectNext'}),
        ('ChartLoad', M.ChartLoadDifferential.entries, M.chart_state,
         lambda s, side: {**M.setup_stubs(s, side == 'ref'), 0x80097C98: 'TimingGauge_ScaleToPixels'}),
        # retail Match_Prepare loads the shared archive from CD (Match_LoadSharedArchive): an I/O stub in both
        ('SceneLoad', M.SceneLoadDifferential.entries, M.load_state,
         lambda s, side: {**M.load_stubs(s), 0x8001DFAC: 'Match_LoadSharedArchive'}),
    ]


def compiled_over(base_gf, work, defines):
    """base_gf with the pool compiled from the current sources placed in it (entry veneers included)."""
    blobs, symbols = T.compile_code(work=work, defines=defines)
    blobs.update(T.hooks(symbols))
    out = bytearray(base_gf)
    for a, b in blobs.items():
        out[a - M.GF_BASE:a - M.GF_BASE + len(b)] = b
    return bytes(out), symbols


def retail_images(work):
    gf = dbi_code(resolve((ROOT / 'extracted/USA/BUST2.BIN').read_bytes(), [4]))
    main = exe_code((ROOT / 'extracted/USA/SLUS_011.59').read_bytes())
    compiled, symbols = compiled_over(gf, work, ['-DBAG2CE=0'])
    return gf, compiled, (0x80010000, main), symbols, {}


def ce_images(work, image):
    body = dbi_code(resolve((image / 'prelink/BUST2.BIN').read_bytes(), [4]))
    main = exe_code((image / 'prelink/SLUS_011.59').read_bytes())
    gf = body[:0xF73B]
    ext = body[GFX_CARRY_DATA - M.GF_BASE:GFX_CARRY_DATA - M.GF_BASE + GFX_SIZE]
    compiled, symbols = compiled_over(gf, work, [])
    shipped = {k: v for k, v in json.loads((image / 'imported_symbols.json').read_text())['symbols'].items()
               if isinstance(v, int)}
    gfx = json.loads((image / 'GFX_INSTALL.json').read_text())
    # ld --wrap and the extension moved some callees: (native entry, call site, new target)
    redirected = [(int(o, 16), int(n, 16)) for o, _, n in gfx.get('pool', {}).get('redirected', [])]
    return gf, compiled, (0x80010000, main), symbols, dict(extra={GFX_BASE: ext}, shipped=shipped, redirected=redirected)


def with_aliases(stubs, image_symbols, skip, redirected=()):
    """Each stubbed routine at every address this image keeps it: its pool symbol and, in the shipped CE image, the
    extension entry or --wrap wrapper its callers were moved to. `skip`: the name under test (never stubbed)."""
    out = dict(stubs)
    names = set(stubs.values()) - {skip}
    for n in names:
        a = image_symbols.get(n)
        if isinstance(a, int):
            out.setdefault(a, n)
    for old, new in redirected:
        if old in stubs and stubs[old] != skip:
            out.setdefault(new, stubs[old])
    return out


def filter_stubs(stubs, allowed, exe_allowed=None):
    """Keep stubs whose address is an entry in this image: a Game Flow entry in `allowed`; an executable address
    (any, or with `exe_allowed` only those: retail has no code at a CE-only executable routine's address, and a stub
    there would write `jr ra` into the middle of a retail routine)."""
    def ok(a):
        if M.GF_BASE <= a < 0x8009F3C0:
            return a in allowed
        if exe_allowed is not None and 0x80010000 <= a < 0x8005E2E0:
            return a in exe_allowed
        return True
    return {a: n for a, n in stubs.items() if ok(a)}


def run(mode, image, states, only):
    work = Path(tempfile.mkdtemp(prefix=f'prove_gf_{mode}_'))
    if mode == 'retail':
        ref, comp, main, symbols, ctx = retail_images(work)
        ref_entries = retail_entries()
    else:
        ref, comp, main, symbols, ctx = ce_images(work, image)
        ref_entries = retail_entries() | set(ctx['shipped'].values())
    M.SYMBOLS.clear(); M.SYMBOLS.update(symbols)
    comp_entries = retail_entries() | set(symbols.values())
    extra = ctx.get('extra')
    rows = {}
    for name, entries, state, stub_fn in units():
        if only and name not in only:
            continue
        for e in entries:
            ref_symbols = ctx.get('shipped') or symbols
            reached = set()
            try:
                # the retail reference parks CE-only callees (setup_stubs native=True); the shipped CE image has them
                exe = retail_entries('main') if mode == 'retail' else None
                sa = filter_stubs(stub_fn(ref_symbols, 'ref' if mode == 'retail' else 'c'), ref_entries, exe)
                sb = filter_stubs(stub_fn(symbols, 'c'), comp_entries, exe)
                if mode == 'retail':      # CE pool routines have no retail address: never stub them in retail
                    sa = {a: n for a, n in sa.items() if a not in set(symbols.values()) or a in ref_entries}
                skip = sa.get(e) or sb.get(e)
                sa = with_aliases(sa, ctx.get('shipped', {}), skip, ctx.get('redirected', ()))   # retail: none
                # a pool stub address from the shipped receipt (e.g. CE_TimingNext) may hold another routine in this
                # compile (BAG2CE 0 packs the pool differently): keep it only where this compile's symbol of that name is
                sb = {ad: nm for ad, nm in sb.items()
                      if ad in retail_entries() or not (M.GF_BASE <= ad < 0x8009F3C0) or symbols.get(nm) == ad}
                if mode != 'retail':                  # the same rule for the shipped image and its own symbols
                    sa = {ad: nm for ad, nm in sa.items()
                          if ad in retail_entries() or not (M.GF_BASE <= ad < 0x8009F3C0)
                          or ref_symbols.get(nm) == ad or nm not in ref_symbols
                          or ad in {new for _, new in ctx.get('redirected', ())}}   # the extension's --wrap targets
                sb = with_aliases(sb, symbols, skip)
                ea = e
                if mode == 'ce' and e in WRAPPED:      # the native entry reaches the extension loader first (NEW CE)
                    ea = ref_symbols[WRAPPED[e]]
                a = M.Machine(ref, main, entry=ea, stop=M.RET, stubs=sa, extra=extra)
                b = M.Machine(comp, main, entry=e, stop=M.RET, stubs=sb, extra=extra)
                if mode == 'retail':                 # which retail routines this unit really runs (not stubs)
                    from unicorn import UC_HOOK_CODE
                    for re_ in retail_entries() - set(sa) - {e}:
                        a.uc.hook_add(UC_HOOK_CODE, lambda uc, ad, sz, _, r=re_: reached.add(r), begin=re_, end=re_)
                problem = compare(a, b, state, states, 20261126 ^ e, mode)
            except Exception as ex:      # noqa: BLE001 - a crash is a result too
                pcs = []
                for side, m in (('reference', locals().get('a')), ('C', locals().get('b'))):
                    if m is not None:
                        pcs.append(f'{side} pc {m.uc.reg_read(M.R.UC_MIPS_REG_PC):08X} ra {m.uc.reg_read(M.R.UC_MIPS_REG_RA):08X}')
                problem = f'error: {type(ex).__name__}: {ex} ({"; ".join(pcs)})'
            prev = rows.get(f'{e:08X}')          # two units may enter at the same routine: merge (any failure wins)
            if prev is not None and problem is None and prev['result'] == 'fail':
                continue
            if prev is not None and problem is None:
                prev['unit'] += '+' + name
                prev['reached'] = sorted(set(prev.get('reached') or ()) | {f'{r:08X}' for r in reached})                     if mode == 'retail' else None
                continue
            rows[f'{e:08X}'] = dict(unit=name, result='pass' if problem is None else 'fail',
                                    states=states, detail=None if problem is None else problem[:2000],
                                    reached=sorted(f'{r:08X}' for r in reached) if mode == 'retail' else None)
            print(f'{mode:6} {name:15} {e:08X} {"pass" if problem is None else "FAIL " + problem[:160]}', flush=True)
    return rows


def compare(a, b, state, states, seed, mode):
    """MatchJudgeDifferential.compare with the reference's state: CE draws COMBAT RULES from both settings."""
    t = M.LampMeterDifferential('test_equal_on_random_states')

    def drawn(rng):
        st, rv = state(rng)
        # retail: 800527FF is retail executable data the vanilla routine never reads, so any value; a C routine that
        # still reads it (an unmarked CE branch) then differs. ce: CLASSIC (1) and REBALANCE (0).
        pick = (lambda: rng.choice([0, 1])) if mode == 'ce' else (lambda: rng.choice([0, 1, rng.randrange(256)]))
        st = dict(st, mem=[(ad, (pick() if ad == RULES else v), n) for ad, v, n in st['mem']])
        if mode == 'retail':
            # MatchSide.cpu_variant is 0 (not chosen) or 1..4 in play (rand() % CpuTiming_VariantsByLen + 1). A random
            # byte such as 0x80 indexes Cpu_AdvanceCommandInput's timing table ~1.3 KB backwards into Game Flow code,
            # whose bytes differ between the USA image and the one with the compiled pool (found 2026-11-26,
            # Match_UpdateFrame state 218 of 300): realistic values only. (In ce mode both images hold the same pool.)
            st['mem'] = [(ad, (v % 5 if ad in VARIANT and n == 1 else v), n) for ad, v, n in st['mem']]
        if not any(ad == RULES for ad, _, _ in st['mem']):
            st['mem'].append((RULES, pick(), 1))
        return st, rv
    t.state = drawn
    return M.MatchJudgeDifferential.compare(t, a, b, states, seed)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--image', type=Path, default=DEFAULT_IMAGE)
    ap.add_argument('--states', type=int, default=1000)
    ap.add_argument('--units', default='')
    ap.add_argument('--modes', default='retail,ce')
    ap.add_argument('--out', type=Path)
    a = ap.parse_args()
    only = set(filter(None, a.units.split(',')))
    out = dict(module_id='dbi_4', module='Game Flow', image=str(a.image), states=a.states)
    if a.out and a.out.exists() and only:          # a partial run updates the recorded rows
        out = json.loads(a.out.read_text(encoding='utf-8'))
    for mode in a.modes.split(','):
        out.setdefault(mode, {}).update(run(mode, a.image, a.states, only))
    if a.out:
        a.out.write_bytes((json.dumps(out, indent=1) + '\n').encode())


if __name__ == '__main__':
    main()
