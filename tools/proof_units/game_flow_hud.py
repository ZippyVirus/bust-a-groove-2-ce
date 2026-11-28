"""prove_game_flow units: the Game Flow HUD routines (decomp/timing_display/timing_display.c, the HUD unit, and
decomp/game_flow/match_judge/meter_hud.c). NEW CE 2026-11-27 (notes/ce_census_20261126/HANDOFF.md).

State generators for tools/prove_game_flow.py units(): each returns (dict(mem=[(address, value, bytes)], regs={...},
rets={...}), rand values) as tools/test_match_judge_decomp.py's generators do. Arguments past the fourth go on the
stack at SP + 16 (the Machine's SP is M.SP). Values stay as play makes them:

- texture pages are GetTPage values (bits 0..8 and 11, mask 0x9FF): retail's SetDrawTPage keeps only those bits, the
  compact CE rebuilds OR the whole field (same packets for every real page); image sizes are below 0x8000 (retail
  reads them unsigned, the CE C signed);
- a command row's unknown button (none in play) only after the first: retail draws it with the previous button's
  u/v, for the first with whatever registers the caller left;
- gauge marks strictly increase (TimingGauge_TimeToX divides by their spans), the score beats are 16..400;
- the stock count is 0..2, the shown count 0..2, the idle frame below the frame count.

Two harness additions (both stubs keep their recorded arguments):
- Font_DrawText returns a width (retail Hud_DrawStageNumber places the number with it): the stub loads it from
  FONT_W_SLOT, filled from the state's rets['Font_DrawText'];
- in the CE image meter_hud.c runs from the Game Flow Extension (801FA000, built with -DCE_GFX_EXTENSION) while the
  C side is the pool build of the same file. Their CE-only statics (View, Orbs, the extension's score-loss and SHOW
  STEALER! state) sit at different addresses: both copies are masked (M.NEW_STATE), the states give both copies the
  same View / Orbs, keep g_StolenTurn 0 and scores >= 0 (so the extension-only losses() / stealer() draw nothing:
  CE-only code with no retail counterpart) and give the dancers no node list (project() falls back to its fixed
  screen point: no GTE). What is compared: every packet, the stock state, CE_Combat, the calls.
"""
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import test_match_judge_decomp as M  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
FONT_W_SLOT = 0x80170034
PRIM, OT = 0x80190000, 0x80180000
HUD_SPRITES = 0x80055FCC
MS, SA = M.MS, M.SA
BUTTONS = 0x80177000            # command-row button list
TEX = 0x80174000                # name-label texture records
ACTOR = (0x80150000, 0x80154000)
MASKS = (0x20, 0x40, 0x10, 0x80, 0x2000, 0x8000, 0x1000, 0x4000)
GAUGE_X, GAUGE_T = 0x801CC4E8, 0x801CC4F0
SCORE_FX, STOCK_ANIM, COUNTER, BUTTON_POPUP = 0x8009EE10, 0x8009EE40, 0x8009EE50, 0x8009EE70
# the shipped Game Flow Extension's statics (GFX_INSTALL.json symbols St 801FC2A4 .. Orbs 801FC318 + 64)
GFX_DATA = (0x801FC2A4, 0x801FC358 - 0x801FC2A4)
GFX_VIEW, GFX_ORBS = 0x801FC300, 0x801FC318


# ---- harness additions -------------------------------------------------------------------------------------------
_init, _on_stub = M.Machine.__init__, M.Machine.on_stub


def _machine_init(self, *a, **k):
    _init(self, *a, **k)
    patched = False
    for at, n in self.stubs.items():
        if n == 'Font_DrawText' and at != self.entry:      # lui v0,hi / jr ra / lw v0,lo(v0)
            self.uc.mem_write(at & 0x1FFFFFFF, struct.pack('<III', 0x3C020000 | FONT_W_SLOT >> 16, 0x03E00008,
                                                           0x8C420000 | FONT_W_SLOT & 0xFFFF))
            patched = True
    if patched:
        self.image = bytes(self.uc.mem_read(0, 0x200000))


def _machine_on_stub(self, uc, a, size, user):
    _on_stub(self, uc, a, size, user)
    if self.stubs.get(a | 0x80000000) == 'Font_DrawText':
        vals = self.rets.get('Font_DrawText', [])
        k = self.ret_i.get('Font_DrawText', 0)
        self.ret_i['Font_DrawText'] = k + 1
        self.w(FONT_W_SLOT, vals[k % len(vals)] if vals else 0, 4)


if getattr(M.Machine, '_hud_font_width', None) is None:
    M.Machine.__init__, M.Machine.on_stub, M.Machine._hud_font_width = _machine_init, _machine_on_stub, True


def ce_mode():
    """True while prove_game_flow runs the CE reference: its compile reproduces the Studio receipt."""
    return {k: v for k, v in M.SYMBOLS.items() if k != 'GFX_Data'} == M.RECEIPT_SYMBOLS


def mask_extension():
    """CE mode: the extension's CE-only statics are masked like the pool's (M.NEW_STATE)."""
    if ce_mode():
        M.NEW_STATE['GFX_Data'] = GFX_DATA[1]
        M.SYMBOLS['GFX_Data'] = GFX_DATA[0]


# ---- state pieces -------------------------------------------------------------------------------------------------
def s16(v):
    return v & 0xFFFF


def base(rng, mem):
    add = lambda a, v, n: mem.append((a, v, n))
    add(0x80052E10, PRIM, 4)                                         # g_PrimNext
    add(0x8006EE74, OT, 4)                                           # g_OrderingTableTop
    for k in range(4):                                               # the top table's four entries
        add(OT + 4 * k, rng.choice([0x00FFFFFF, rng.randrange(1 << 32)]), 4)
    add(0x8006EE8C, rng.choice([1, 1, 2, 3]), 4)                     # g_FrameStep
    add(HUD_SPRITES, rng.randrange(1 << (8 * 480)), 480)             # g_HudSprites[0..9]
    for k in range(10):
        realistic(rng, add, k)
    return add


def realistic(rng, add, k):
    """Record k of g_HudSprites as the TIM loaders make it: a GetTPage page; width and height within VRAM (retail
    reads them lhu, the CE C as s16: equal below 0x8000)."""
    add(HUD_SPRITES + 48 * k + 16, rng.choice([rng.randrange(0, 256), rng.randrange(0, 1024)]), 2)
    add(HUD_SPRITES + 48 * k + 18, rng.choice([rng.randrange(0, 256), rng.randrange(0, 512)]), 2)
    add(HUD_SPRITES + 48 * k + 22, rng.randrange(0x1000) & 0x9FF, 2)


def sprites_realistic(state_fn):
    """A generator whose g_HudSprites tpage fields are GetTPage values (see the module text)."""
    def gen(rng):
        st, rv = state_fn(rng)
        st = dict(st, mem=list(st['mem']))
        add = lambda a, v, n: st['mem'].append((a, v, n))
        for k in range(10):
            realistic(rng, add, k)
        return st, rv
    gen.__name__ = state_fn.__name__
    return gen


def stack_args(mem, args):
    for k, v in enumerate(args):
        mem.append((M.SP + 16 + 4 * k, v & 0xFFFFFFFF, 4))


def score_fx(rng, add):
    for s in range(2):
        fx = SCORE_FX + 20 * s
        add(fx, rng.randrange(1 << 128), 16)
        add(fx + 16, rng.choice([0, 1, 19, 60, 95, 96, 97, rng.randrange(0, 120)]), 2)
        add(fx + 18, rng.choice([0, 0, 1, 2]), 2)
        add(0x8005FBC6 + s, rng.choice([0, 0, 1]), 1)                 # g_ScoreFlashRequest
        add(0x8005FC12 + s, rng.choice([0, 0, 1, 2]), 1)              # g_ScoreShakeRequest (2: CE's slight shake)
        add(0x8005FB42 + s, rng.choice([0, 0, 1, 2]), 1)              # g_ScorePanelPulse
        add(0x8005FBE8 + 4 * s, rng.choice([0, rng.randrange(0, 2000), rng.randrange(0, 120000)]), 4)
    add(0x8006EE78, rng.randrange(1 << 32), 4)                        # g_MatchTimer
    add(0x8005F7D8, rng.choice([16, 64, 128, 192, 256, 400, rng.randrange(16, 401)]), 2)   # g_ChartScoringBeats


def score_color_state(rng):
    """Hud_ScoreColorForScore(score, left, right)."""
    mem = []
    add = base(rng, mem)
    beats = rng.choice([16, 64, 128, 192, 256, 400, rng.randrange(16, 401)])
    add(0x8005F7D8, beats, 2)
    edge = [beats * k // 256 + j for k in (4500, 9300, 14100, 18900) for j in (-1, 0, 1)]
    score = rng.choice([0, 1, rng.choice(edge), rng.randrange(0, beats * 90), rng.randrange(0, 1 << 20)])
    add(0x801D0000, rng.randrange(1 << 64), 8)                       # the two colour outputs
    regs = {M.R.UC_MIPS_REG_A0: score, M.R.UC_MIPS_REG_A1: 0x801D0000, M.R.UC_MIPS_REG_A2: 0x801D0004}
    return dict(mem=mem, regs=regs), []


def score_draw_state(rng):
    """Hud_DrawScore(x, y, target, counter, side): the rolling counter, the digits and the panel's shake."""
    mem = []
    add = base(rng, mem)
    score_fx(rng, add)
    for s in range(2):
        shown = rng.choice([0, rng.randrange(0, 1000), rng.randrange(0, 1000000), -rng.randrange(1, 500)])
        add(COUNTER + 16 * s, shown & 0xFFFFFFFF, 4)
        add(COUNTER + 16 * s + 4, rng.choice([shown, rng.randrange(0, 100000)]) & 0xFFFFFFFF, 4)
        add(COUNTER + 16 * s + 8, rng.choice([0, 10, 30, -30, rng.randrange(-5000, 5000)]) & 0xFFFFFFFF, 4)
    side = rng.randrange(2)
    target = rng.choice([0, rng.randrange(0, 1000), rng.randrange(0, 1000000)])
    stack_args(mem, [side])
    regs = {M.R.UC_MIPS_REG_A0: rng.choice([0xA2, 0x1A7, rng.randrange(-40, 520) & 0xFFFFFFFF]),
            M.R.UC_MIPS_REG_A1: rng.choice([0xD5, rng.randrange(-20, 260) & 0xFFFFFFFF]),
            M.R.UC_MIPS_REG_A2: target, M.R.UC_MIPS_REG_A3: COUNTER + 16 * side}
    return dict(mem=mem, regs=regs), []


def panel_state(rng):
    """Hud_DrawScorePanelP1/P2 (no arguments) and Hud_UpdateScorePanelColors(side, left, right)."""
    mem = []
    add = base(rng, mem)
    score_fx(rng, add)
    side = rng.randrange(2)
    add(0x801D0000, rng.randrange(1 << 64), 8)
    regs = {M.R.UC_MIPS_REG_A0: side, M.R.UC_MIPS_REG_A1: rng.choice([0x801D0000, SCORE_FX + 20 * side]),
            M.R.UC_MIPS_REG_A2: rng.choice([0x801D0004, SCORE_FX + 20 * side + 4])}
    return dict(mem=mem, regs=regs), []


def gradient_state(rng):
    """PolyGT4_DrawGradientRect(Mirrored)(c0, c1, c2, c3, x, y, u, v, clut, w, h, tpage, abr, ot)."""
    mem = []
    base(rng, mem)
    mem.append((PRIM, rng.randrange(1 << (8 * 52)), 52))             # the packet's untouched pad bytes
    regs = {r: rng.randrange(1 << 32) for r in (M.R.UC_MIPS_REG_A0, M.R.UC_MIPS_REG_A1, M.R.UC_MIPS_REG_A2,
                                                 M.R.UC_MIPS_REG_A3)}
    stack_args(mem, [s16(rng.randrange(-300, 500)), s16(rng.randrange(-50, 240)), rng.randrange(256),
                     rng.randrange(256), rng.randrange(65536), s16(rng.randrange(1, 256)), s16(rng.randrange(1, 64)),
                     rng.randrange(0x1000) & 0x9FF, rng.choice([0, 0, 1, 2, 3, 4]), OT + 4 * rng.randrange(4)])
    return dict(mem=mem, regs=regs), []


def match_sides(rng, add):
    for s in range(2):
        m = MS + 0x32 * s
        add(m + 0x02, rng.choice([0, 1, 5, 42, 60]), 2)               # command_id
        add(m + 0x04, rng.choice(MASKS + (0x8, 0)), 2)                # first_mask
        add(m + 0x1B, rng.randrange(3), 1)                            # attack_stock
        add(m + 0x22, rng.choice([0, 0, 1, 2]), 2)                    # recover_bars
        add(m + 0x2A, rng.choice([0, 1, 2]), 1)                       # result_kind
        add(m + 0x2B, rng.choice([0, 1, 1, 2]), 1)                    # perfect
        a = SA + 0x24 * s
        add(a + 0x08, rng.choice([0xFFFF, 0, 20, 59, 61, 100, 200, rng.randrange(0x10000)]), 2)   # input_time
        add(a + 0x0A, rng.choice([0xFFFF, 0, 60, 196, 197, rng.randrange(0x10000)]), 2)          # input_gauge_x
        add(a + 0x0C, rng.choice([0, 5, 0xFFFB, rng.randrange(0x10000)]), 2)                       # timing_offset
        add(a + 0x0E, rng.choice([0, 0, 1]), 1)                                                   # gauge_flash_req
        add(a + 0x0F, rng.choice([0, 0, 1, 30, 60, 0xFF, 0xC4]), 1)                               # gauge_flash_timer
        add(a + 0x10, rng.choice([0xFF, 0, 1, 2, 3, 5, 8]), 1)                                    # steps_entered
        add(a + 0x12, rng.choice(MASKS + (0x8, 0)), 2)                                            # first_mask
        add(0x8005FBBC + s, rng.randrange(3), 1)                                                  # command mode


def clocks(rng, add):
    add(0x8005E6A4, rng.choice([0, 1, 2, 3, 3]), 2)                   # g_GameType
    add(0x8005FC06, rng.choice([0, 1, 1]), 1)                         # g_CommandsStarted
    add(0x8005FBDA, rng.randrange(0, 80), 2)                          # g_BeatAheadIndex
    add(0x8005FC7E, rng.choice([0, 1, 4, 5, 6, 12, rng.randrange(0, 40)]), 2)   # g_FramesSinceAheadBeat
    add(0x8005F7C0, rng.choice([0, 0, 1, 5, rng.randrange(0, 80)]), 2)          # g_BeatIndex
    add(0x8005FB4A, rng.choice([0, 1, 2, 3]), 1)                      # g_SectionTurn
    add(0x8005FB54, rng.choice([0, 30, 60, 90, 119, 200, rng.randrange(0x10000)]), 2)   # g_FramesSinceBar
    add(0x8005FBC8, rng.choice([0, 1]), 1)                            # g_JudgeTick
    bar = rng.randrange(40, 130)
    good, perfect = rng.choice([3, 5, 5, 7]), rng.choice([1, 1, 2])
    at = rng.randrange(good + 1, bar - good)
    times = [0, at - good, at - perfect, at, at + perfect, at + good, bar]
    width = rng.choice([180, 181, rng.randrange(150, 200)])
    xs = [(width * t + at // 2) // at for t in times]
    add(GAUGE_T, int.from_bytes(bytes(times), 'little'), 7)
    add(GAUGE_X, int.from_bytes(bytes(x & 0xFF for x in xs), 'little'), 7)
    clock = rng.randrange(400, 40000)
    add(0x8008A354, clock, 4)                                         # g_XaClock
    t = clock - rng.randrange(0, 600)                                 # the chart's beat times around it
    step = rng.choice([20, 25, 30, 32, 40])
    for i in range(80):
        add(M.BEATS + 2 * i, s16(t + i * step), 2)
    add(0x8005FB74, rng.choice([0, 4, 8, 12, rng.randrange(0, 60)]), 2)        # g_BarBeat
    add(0x8005FC01, rng.choice([0, 0, 1]), 1)                         # g_BarJudged
    add(0x8005FB48, rng.choice([0, 3, 4, 7, 8, 32, rng.randrange(0, 40)]), 2)  # g_SectionBeatsLeft
    add(0x8005FC0D, rng.choice([0, 0, 1, 2, 3]), 1)                   # g_NextSectionType
    add(0x8005E7BC, rng.choice([3, 3, 3, 0, 4]), 4)                   # g_FlowStep
    for s in range(2):                                                # the attack state the CE hints read
        m = MS + 0x32 * s
        add(m + 0x26, rng.choice([0, 1, 2, 3, 4]), 2)                 # attack_power
        add(m + 0x2C, rng.choice([0, 0, 1, 2]), 1)                    # attack_state
        add(m + 0x2F, rng.choice([0xFF, 0xFF, 6, 7, 15, 0]), 1)       # last_attacker


def button_state(rng):
    """Hud_DrawButtonPopup(side): the JUST button pop-up (and in CE the action hints before it)."""
    mem = []
    add = base(rng, mem)
    match_sides(rng, add)
    clocks(rng, add)
    for s in range(2):
        b = BUTTON_POPUP + 6 * s
        add(b, rng.choice([0, 1, 5, 10, 11, 12, rng.randrange(0, 40)]), 2)
        add(b + 2, rng.randrange(0x10000), 2)
        add(b + 4, rng.randrange(8), 1)
        add(b + 5, rng.choice([0, 1, 1, 2]), 1)
    return dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: rng.randrange(2)}), []


def row_state(rng):
    """Hud_DrawCommandFrame(x, y), Hud_DrawCommandRow(x, y, buttons, side) and Hud_AddResetDrawMode()."""
    mem = []
    add = base(rng, mem)
    match_sides(rng, add)
    clocks(rng, add)
    n = rng.randrange(0, 8)
    # play's lists hold the eight face / d-pad masks; an unknown one (retail: drawn with the previous button's u/v) is
    # tried after the first only: as the first, retail reads u/v from registers the caller left (no defined value)
    buttons = [rng.choice(MASKS) if rng.random() < .9 or not k else rng.choice([0x8, 0x1, 0x200, 0xFFFF])
               for k in range(n)]
    add(BUTTONS, int.from_bytes(struct.pack(f'<{n + 1}H', *buttons, 0), 'little'), 2 * n + 2)
    side = rng.randrange(2)
    regs = {M.R.UC_MIPS_REG_A0: rng.choice([30, 285, rng.randrange(-50, 400) & 0xFFFFFFFF]),
            M.R.UC_MIPS_REG_A1: rng.choice([113, rng.randrange(-20, 240) & 0xFFFFFFFF]),
            M.R.UC_MIPS_REG_A2: BUTTONS, M.R.UC_MIPS_REG_A3: side}
    return dict(mem=mem, regs=regs), []


def miss_state(rng):
    """Hud_DrawMatchOverlay with HudPopup_DrawMissText running (not stubbed): M.popups_state, the sides' timing
    offsets and Good window (CE: EARLY / LATE) and, in the CE image, CE_Pierced (PIERCED)."""
    st, rv = sprites_realistic(M.popups_state)(rng)
    mem = st['mem']
    for s in range(2):
        mem.append((SA + 0x24 * s + 0x0C, s16(rng.choice([0, 3, -3, 5, -5, 6, -6, 40, -40, -61, -110,
                                                         rng.randrange(-120, 120)])), 2))
    mem.append((0x8005FBF1, rng.choice([3, 5, 5, 7]), 1))            # g_JudgeWindowGood
    if ce_mode():
        mem.append((M.SYMBOLS['CE_Pierced'], rng.choice([0, 0, 1, 0x100, 0x101]), 2))
    return st, rv


def hud_state(rng):
    """Banners, GAME OVER, READY / GO: the sprite records, the packet buffer and the top table only."""
    mem = []
    base(rng, mem)
    return dict(mem=mem), []


def stage_state(rng):
    """Hud_DrawStageNumber(stage): the CE label reads font table 1, retail Font_DrawText's width."""
    mem = []
    add = base(rng, mem)
    add(0x8005F7A8 + 4, 0x80176000, 4)                               # g_FontGlyphTables[1]
    add(0x80176000, rng.randrange(1 << (8 * 0x200)), 0x200)
    add(0x80052048, rng.randrange(1 << (8 * 48)), 48)                # g_FontSheets[0]
    rets = {'Font_TextWidth': [rng.choice([8, 16, 18, 20, rng.randrange(0, 40)]) for _ in range(4)],
            'Font_DrawText': [rng.choice([40, 52, 60, rng.randrange(0, 120)])]}
    mem.append((M.NUMW_SLOT, rng.randrange(0, 40), 4))
    return dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: rng.choice([1, 2, 9, 10, 11, 19, 20, rng.randrange(256)])},
                rets=rets), []


def jitter_state(rng):
    """Hud_DrawJitterWord(): nine letters, three rand() calls each."""
    mem = []
    base(rng, mem)
    return dict(mem=mem), [rng.randrange(0, 32768) for _ in range(40)]


def y85_state(rng):
    """PolyFT4_DrawScaledCenteredY85(r, g, b, cx, cy, u, v, clut, w, h, tpage, scale, semi, ot)."""
    mem = []
    base(rng, mem)
    stack_args(mem, [s16(rng.randrange(-20, 260)), rng.randrange(256), rng.randrange(256), rng.randrange(65536),
                     s16(rng.choice([1, 8, 16, 40, rng.randrange(1, 256)])),
                     s16(rng.choice([1, 8, 24, rng.randrange(1, 256)])), rng.randrange(0x1000) & 0x9FF,
                     rng.choice([0x1000, 0xE00, 0x11C0, rng.randrange(0, 0x3000)]), rng.choice([0, 0, 1, 2]),
                     OT + 4 * rng.randrange(4)])
    regs = {M.R.UC_MIPS_REG_A0: rng.randrange(256), M.R.UC_MIPS_REG_A1: rng.randrange(256),
            M.R.UC_MIPS_REG_A2: rng.randrange(256), M.R.UC_MIPS_REG_A3: s16(rng.randrange(-40, 520))}
    return dict(mem=mem, regs=regs), []


def retry_state(rng):
    """RetryMenu_Draw(selection): the pads (M.pause_state), the strings' widths."""
    st, _ = M.pause_state(rng)
    mem = list(st['mem'])
    base(rng, mem)
    rets = {'Font_TextWidth': [rng.choice([30, 40, 44, 96, rng.randrange(0, 200)]) for _ in range(6)]}
    return dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: rng.randrange(2)}, rets=rets), []


def name_state(rng):
    """Hud_DrawNameLabel(side) (80093D88, native in both images): its CE change is the colour row table 8009EBFC
    (NameLabel_ClutRowByMode {5, 12, 7}; CE {5, 5, 5}, tools/timing_display.py)."""
    mem = []
    add = base(rng, mem)
    for s in range(2):
        add(0x80060E30 + 8 * s, ACTOR[s], 4)
        add(ACTOR[s] + 4, rng.randrange(18), 1)
        add(ACTOR[s] + 6, rng.randrange(2), 1)
        add(0x8005FBBC + s, rng.randrange(3), 1)                      # command mode
    for k in range(38):                                              # g_CharTexSlots[side * 19 + character]
        add(0x800548CC + 4 * k, TEX + 0x40 * rng.randrange(16), 4)
    add(TEX, rng.randrange(1 << (8 * 0x800)), 0x800)
    return dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: rng.randrange(2)}), []


def stock_state(rng):
    """Hud_DrawAttackStockP1/P2 (80095004 / 800951F0): the stock circles, their animation and (CE) the meter."""
    mem = []
    add = base(rng, mem)
    score_fx(rng, add)
    match_sides(rng, add)
    add(0x8005E6A4, rng.choice([0, 1, 2, 3]), 2)
    for s in range(2):
        a = STOCK_ANIM + 7 * s
        shown = rng.randrange(3)
        add(a, rng.randrange(256), 1)                                 # u (rewritten every frame)
        add(a + 1, rng.randrange(256), 1)                             # palette (rewritten)
        add(a + 2, shown, 1)
        add(a + 3, rng.randrange(6 if shown else 1), 1)               # idle frame < StockIdle_FrameCount[shown]
        add(a + 4, rng.choice([0, 0, 1, 2, 3]), 1)                    # lose_step
        add(a + 5, rng.choice([0, 5, 10, 11, 12]), 1)                 # idle_timer
        add(a + 6, rng.choice([0, 5, 10, 11, 12]), 1)                 # lose_timer
        add(0x80060E30 + 8 * s, ACTOR[s], 4)                          # dancers without a node list (no GTE)
        add(ACTOR[s] + 0x28, 0, 4)
        add(0x8005FBE8 + 4 * s, rng.randrange(0, 120000), 4)          # scores >= 0
    add(0x801CC4DA, 0, 1)                                             # g_StolenTurn: no hand-over
    if ce_mode():                                                     # CE-only display state, both copies alike
        sym = M.SYMBOLS
        view = b''.join(struct.pack('<3H6B', *[rng.choice([0, 0x100, 0x300, 0x600, 0x900, rng.randrange(0xA00)])
                                                for _ in range(3)],
                                    rng.choice([0, 0, 3, 6]), rng.randrange(256), rng.choice([0, 12]),
                                    rng.choice([0, 0, 8]), rng.randrange(2), 0) for _ in range(2))
        orbs = b''.join(struct.pack('<hhbBBb', rng.randrange(0, 512), rng.randrange(0, 240), rng.choice([40, -40]),
                                    rng.choice([0, 0, 1, 2]), rng.randrange(1, 12), rng.randrange(-6, 33))
                        for _ in range(8))
        for at in (sym['View'], GFX_VIEW):
            add(at, int.from_bytes(view, 'little'), len(view))
        for at in (sym['Orbs'], GFX_ORBS):
            add(at, int.from_bytes(orbs, 'little'), len(orbs))
        for s in range(2):                                            # CombatSide: meter (a gain spawns orbs),
            c = sym['CE_Combat'] + 16 * s                             # status, tint
            add(c, rng.randrange(1 << 128), 16)
            seen = struct.unpack_from('<H', view, 12 * s + 4)[0]
            add(c, rng.choice([seen, seen, seen + 0x100, seen + 0x600, rng.randrange(0xA00)]), 2)   # meter
            add(c + 10, rng.choice([0, 0, 1, 2, 3, 4, 5, 6, 7, 8]), 1)                         # status
            add(c + 15, rng.choice([0, 0, 5, 0x85]), 1)                                      # tint
    return dict(mem=mem), []


def stock_stubs(symbols, side):
    """M.STUBS plus the GTE routines project() would call (unreachable with these states; a call would show)."""
    return {**M.STUBS, 0x8004572C: 'CompMatrix', 0x80045FDC: 'SetTransMatrix', 0x800460AC: 'RotTransPers'}
