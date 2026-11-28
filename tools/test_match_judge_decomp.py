"""Differential test: compiled match_judge.c against the native Match_UpdateFrame D6 block.

The native image is Game Flow as Studio holds it before the D6 import (the reviewed bytes pinned by
timing_display.D6_ADOPTED_SHA256: retail D6 plus the 2026-10-28 CPU LEVEL edits and the
CE_TimingNext call). The compiled image is the same program with timing_display.py's planned
regions applied (the five-instruction stub at 8009AD30 and Match_JudgeBar placed by the real
linker script). Both run in unicorn from 8009AD30 until section E (8009C69C) on the same randomized
match state, with the same scripted rand() sequence.

Callees are stubs that record their arguments (and, for Score_UpdateTier, both scores at the call):
PadJudge_FinishBar, Actor_SendEvent, Actor_StartEffect, rand, Sfx_Play, Score_UpdateTier,
Dancer_StartVibration and CE_TimingNext. Every byte either run wrote outside the stack, its final
value, the ordered call list and v1 at section E must be equal.

Mutation checks recompile deliberately wrong copies of match_judge.c and require a difference.

    python tools/test_match_judge_decomp.py            # 20,000 states + mutation checks
    BAG2_D6_STATES=2000 python tools/test_match_judge_decomp.py
"""
import json, os, random, shutil, struct, sys, tempfile, unittest
import numpy as np
from pathlib import Path
from unicorn import UcError, Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as R

sys.path.insert(0, str(Path(__file__).resolve().parent))
import timing_display as T
from hamm_studio import Plan

STATES = int(os.environ.get('BAG2_D6_STATES', '20000'))
GF_BASE = 0x8008F6C0
SP = 0x801FE000
STACK = (SP - 0x4000, SP + 0x400)
ENTRY, RESUME = T.D6_STUB, T.D6_RESUME
PARK = 0x80000100           # never executed
RAND_SLOT = 0x80170000
ACTOR = (0x80150000, 0x80154000)
STUBS = {0x80011F00: 'PadJudge_FinishBar', 0x80030600: 'Actor_SendEvent', 0x80019AE0: 'Actor_StartEffect',
         0x8004B5DC: 'rand', 0x8002D230: 'Sfx_Play', 0x800986A8: 'Score_UpdateTier',
         0x800976AC: 'Dancer_StartVibration', 0x80094104: 'CE_TimingNext', 0x80011700: 'PadJudge_OpenWindow',
         0x8001F970: 'Font_DrawText', 0x8001FC48: 'Font_DrawNumber',
         0x8002CF88: 'Sfx_StopAll', 0x8002CE88: 'Sound_CloseBanksFrom', 0x8002D574: 'Sound_SetMixLevel',
         0x8002C9CC: 'Frame_EndCleanup', 0x80031E70: 'Match_ReplayReset', 0x8004B5CC: 'memset',
         0x8004633C: 'RotMatrix', 0x80045F4C: 'SetRotMatrix', 0x80045C3C: 'ApplyRotMatrixLV',   # GTE: not emulated
         0x80035AA8: 'Xa_Update', 0x8002CFCC: 'Sound_UpdateVoiceSlots', 0x8002C7F0: 'Frame_Begin',
         0x80035A80: 'Xa_RequestFade', 0x80035BE0: 'Xa_ApplyTrackVolume', 0x80035760: 'Xa_Play',
         0x8002D050: 'Sfx_PlayInSlot', 0x8002D3C0: 'Sfx_SetSlotVolume', 0x80027A80: 'Actor_GetAnimStatus',
         0x80027B10: 'Actor_RequestClip', 0x800313EC: 'Fever_LoadStep', 0x8001361C: 'Exe_FrameUpdateA',
         0x8002F1EC: 'Exe_FrameUpdateB', 0x8001FD40: 'Font_TextWidth',
         # Game Flow natives outside the unit under test (same bytes in both images)
         0x800962F4: 'Match_Prepare', 0x80096A94: 'GameFlow_FinishMatch', 0x8009A058: 'Match_UpdateFrame',
 
         0x8009999C: 'Chart_Load', 0x8009D824: 'Practice_LoadScene', 0x80099B5C: 'VsMatch_LoadScene',
         0x8002D494: 'Sound_SetReverb',
         # the stock circles (meter_hud.c): reached from the HUD dispatcher, tested by test_timing_display.py
         0x80095004: 'Hud_DrawAttackStockP1', 0x800951F0: 'Hud_DrawAttackStockP2'}
# CE_TimingNext moves with the HUD unit's packing: the native D6 words call its old address (0x80094104, kept as a
# stub), the compiled D6 its current one (receipt symbols here; images() adds the fresh compile's).
STUBS.setdefault(json.loads(T.RECEIPT.read_text())['symbols']['CE_TimingNext'], 'CE_TimingNext')
# Stubs that return a value: lui v0,hi / jr ra / lw v0,lo(v0) from a slot their hook fills from the state.
RET_SLOTS = {'Actor_GetAnimStatus': 0x80170020, 'Fever_LoadStep': 0x80170024, 'Font_TextWidth': 0x80170028,
             'Scene_LoadStep': 0x8017002C, 'CE_DebugScene_LoadStep': 0x80170030}
NUMW_SLOT = 0x80170010      # Font_DrawNumber's returned width (set per state)
RET = 0x80000300            # return sentinel for whole-routine runs (never executed)
# D6 entry for the compiled image (2026-11-18: Match_UpdateFrame is compiled C, so its D6 stub is gone):
# the old five-instruction stub, off the image: move a0,s2 / jal Match_JudgeBar / move a1,s3 / j RESUME /
# lui v1,0x8006.
TRAMPOLINE = 0x80170200
TRAMPOLINE_END = 0x80170280   # where the trampoline continues (the compiled image has code at RESUME)
RAW = {0x800527FF, 0x800527FE, 0x800527FC, 0x800527FD}   # exe bytes read through unmoved run-time addresses (CE)
# Late-packed callees of absorbed CE call sites: the native image calls them at a parked address (their
# fresh address may lie inside a native range restored in that image).
PARKED = {'Combat_ResetThenSelect': 0x80170300}
MS, SA = 0x8005FC18, 0x8005E2E8          # g_MatchSide (0x32 per side), g_SideAnim (0x24)
G = dict(FlowStep=(0x8005E7BC, 4), BarJudged=(0x8005FC01, 1), BarBeat=(0x8005FB74, 2),
         Good=(0x8005FBF1, 1), Perfect=(0x8005FB4B, 1), XaClock=(0x8008A354, 4), JudgeTick=(0x8005FBC8, 1),
         GameType=(0x8005E6A4, 2), ActiveSide=(0x8005FBB8, 1), BeatAhead=(0x8005FBDA, 2),
         SectionTurn=(0x8005FB4A, 1), Sound=(0x8005F7C2, 2), Started=(0x8005FC06, 1),
         BeatsLeft=(0x8005FB48, 2), TurnOwner=(0x8005FBDE, 1), NextType=(0x8005FC0D, 1),
         SfxSide=(0x80080676, 2))
ARRAYS = dict(DanceRate=0x8005FB98, JustTotal=0x8005FBF8, PerfectCount=0x8005FC88, GoodCount=0x8005FC98,
              Score=0x8005FBE8, BigMove=0x8005FBD0)
BEATS = 0x8005F7E0
RULES = 0x800527FF                 # NEW CE: DEBUG COMBAT RULES byte (combat.c), 1 = CLASSIC (800527FE until 2026-11-20)
SYMBOLS = {}                       # symbols of the last compile_code() in images()
NEW_STATE = {'CE_Combat': 32, 'Orbs': 64, 'View': 24}   # NEW CE data written by the compiled side only
RECEIPT_SYMBOLS = json.loads(T.RECEIPT.read_text())['symbols']   # the last import (= the built image under test)
CMDS = list(range(1, 43)) + list(range(50, 81)) + [0x6E, 0xAA, 0x81, 0x7C, 0x7F, 0x81, 0xAC]


# The 25 CE words of D6 before the import (2026-10-28 CPU LEVEL edits and the CE_TimingNext call;
# timing_display.D6_ADOPTED_SHA256). With the retail baseline they rebuild the native block after this
# checkout's export already holds the compiled one. CE-authored bytes only; retail comes from the baseline.
D6_CE_WORDS = {0x8009AD94: '9400b2a3', 0x8009AD98: '05004012', 0x8009AD9C: '9500b3a3', 0x8009ADA0: '0680033c',
               0x8009ADA4: '1afc6594', 0x8009ADA8: 'c047000c', 0x8009ADAC: '25200000', 0x8009ADB0: '04006012',
               0x8009ADB4: '0680043c', 0x8009ADB8: '4cfc8594', 0x8009AFB4: '0680083c', 0x8009AFB8: 'a4e60285',
               0x8009AFBC: '2118b503', 0x8009AFC0: '94006390', 0x8009AFC4: '0300422c', 0x8009AFC8: 'b9004010',
               0x8009AFCC: '00000000', 0x8009AFD0: 'b7006014', 0x8009AFD8: '00000000', 0x8009AFDC: '00000000',
               0x8009B0BC: '30006392', 0x8009B178: '30006492', 0x8009B1CC: '30006492', 0x8009B26C: '30006392',
               0x8009C5EC: '4150020c'}


def images(work=None, override=None):
    """(native Game Flow bytes, compiled Game Flow bytes, main executable bytes and base)."""
    p = Plan()
    base, gf = p.data['Game Flow']
    assert base == GF_BASE
    comp = next(c for c in p.m['components'] if c['name'] == 'Game Flow')
    retail = Path(comp['baseline']).read_bytes()
    native = bytearray(gf)
    lo, hi = T.D6_STUB - GF_BASE, T.D6_END - GF_BASE
    native[lo:hi] = retail[lo:hi]
    for a, w in D6_CE_WORDS.items():
        native[a - GF_BASE:a - GF_BASE + 4] = bytes.fromhex(w)
    # The other rebuilt routines and rooms carry no CE edits: retail is their native code. The ranges in
    # T.ABSORBED are retail plus the CE words they carried (Match_UpdateFrame: D6 above, the CPU LEVEL D5
    # block; Match_ResetState, Cpu_AdvanceCommandInput: the CPU LEVEL words) and, once the symbols are known
    # (below), their CE call sites and the CE_IntroHud block.
    for name, a, size in T.SLOTS:
        if a in T.LATE_SLOTS and a not in T.ABSORBED:
            native[a - GF_BASE:a - GF_BASE + size] = retail[a - GF_BASE:a - GF_BASE + size]
    for start, (end, words, _) in T.ABSORBED.items():
        for a in range(start, end):
            if not T.D6_STUB <= a < T.D6_END:
                native[a - GF_BASE] = retail[a - GF_BASE]
        for a, w in words:
            native[a - GF_BASE:a - GF_BASE + len(w)] = w
    import native_tables as N                    # range fixes the C now makes: the native compares as shipped
    for (name, start), (old, new) in N.RETIRED_RANGE_FIXES.items():
        if name == 'Game Flow':
            at = start - GF_BASE
            native[at:at + 4 * len(new)] = struct.pack(f'<{len(new)}I', *new)
    assert T.digest(bytes(native[lo:hi])) == T.D6_ADOPTED_SHA256, 'pre-import D6 not reproduced'
    blobs, symbols = T.compile_code(work=work, override=override)
    SYMBOLS.clear(); SYMBOLS.update(symbols)
    STUBS.setdefault(symbols['CE_TimingNext'], 'CE_TimingNext')
    jal = lambda name: struct.pack('<I', 0x0C000000 | (PARKED.get(name, symbols[name]) >> 2) & 0x3FFFFFF)
    for _, _, hooks in T.ABSORBED.values():
        for a, name in hooks.items():
            native[a - GF_BASE:a - GF_BASE + 4] = jal(name)
    a = T.INTRO_BLOCK[0] - GF_BASE
    native[a:a + 16] = jal('CE_IntroHud') + struct.pack('<3I', 0x02402021, 0x08000000 | (T.INTRO_BLOCK[1] >> 2) & 0x3FFFFFF, 0)
    blobs.update(T.hooks(symbols))
    compiled = bytearray(native)
    for a, b in blobs.items():
        compiled[a - GF_BASE:a - GF_BASE + len(b)] = b
    mbase, main = p.data['Main Executable']
    main = bytearray(main)
    # Final-link CE changes the compiled C relies on and Studio does not hold (candidate merge, 2026-11-20):
    # - Main 800187E8, the CPU costume helper (tools/frida_hamm_ids.py site 1): addu v0, a2, v0; jr ra; sb zero, 0(v0)
    #   (the native Match_Prepare and match_load.c's pick_opponent both call it);
    struct.pack_into('<3I', main, 0x800187E8 - mbase, 0x00C21021, 0x03E00008, 0xA0400000)
    # - Game Flow 800916F8 HudPopup_DrawMissText: the candidate rebuilt it in the HUD unit (EARLY / LATE, 2026-11-17)
    #   and its native callers reach that code; here the compiled routine is elsewhere, so the native slot jumps to it.
    #   (the native reference only: in the compiled image 800916F8 can be compiled pool code)
    native = bytearray(native)
    struct.pack_into('<2I', native, 0x800916F8 - GF_BASE,
                     0x08000000 | (symbols['HudPopup_DrawMissText'] >> 2) & 0x3FFFFFF, 0)
    return bytes(native), bytes(compiled), (mbase, bytes(main))


def built_images(native_dir, compiled_dir):
    """Relinked Game Flow and main executable bodies of two built images (relayout.load)."""
    import relayout
    out = []
    for d in (native_dir, compiled_dir):
        mods = {n: (b, body) for n, b, body in relayout.load(d)[2]}
        out.append((mods['Game Flow'][1], mods['Main Executable']))
    return out


def trampoline(judge_bar):
    """{TRAMPOLINE: the old D6 stub calling Match_JudgeBar at `judge_bar`} for Machine(extra=...)."""
    return {TRAMPOLINE: struct.pack('<5I', 0x02402021, 0x0C000000 | (judge_bar >> 2) & 0x3FFFFFF, 0x02602821,
                                    0x08000000 | (TRAMPOLINE_END >> 2) & 0x3FFFFFF, 0x3C038006)}


class Machine:
    def __init__(self, gf, main, L=lambda a: a, s6=0x80090000, entry=ENTRY, stop=RESUME, extra=None, stubs=None):
        self.L, self.s6 = L, s6          # address translation for state and stub reads; native D6 base
        self.entry, self.stop = entry, stop   # stop=RET: a routine called with ra=RET
        self.stubs = STUBS if stubs is None else stubs
        self.uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.uc.mem_map(0, 0x200000)
        mbase, mbytes = main
        self.uc.mem_write(mbase & 0x1FFFFFFF, mbytes)
        self.uc.mem_write(GF_BASE & 0x1FFFFFFF, gf)
        for a, b in (extra or {}).items():
            self.uc.mem_write(a & 0x1FFFFFFF, b)
        for a in self.stubs:
            if a != entry:                # a stubbed routine can itself be the one under test
                self.uc.mem_write(a & 0x1FFFFFFF, struct.pack('<II', 0x03E00008, 0))
        # rand() returns the word at RAND_SLOT, which its hook fills (writing v0 from a code hook
        # entered through a jal derails unicorn's PC): lui v0,hi / jr ra / lw v0,lo(v0)
        self.uc.mem_write(0x8004B5DC & 0x1FFFFFFF, struct.pack('<III', 0x3C020000 | RAND_SLOT >> 16,
                                                                0x03E00008, 0x8C420000 | RAND_SLOT & 0xFFFF))
        self.uc.mem_write(0x8001FC48 & 0x1FFFFFFF, struct.pack('<III', 0x3C020000 | NUMW_SLOT >> 16,
                                                                0x03E00008, 0x8C420000 | NUMW_SLOT & 0xFFFF))
        for a, n in self.stubs.items():
            if n in RET_SLOTS:
                slot = RET_SLOTS[n]
                self.uc.mem_write(a & 0x1FFFFFFF, struct.pack('<III', 0x3C020000 | slot >> 16, 0x03E00008,
                                                              0x8C420000 | slot & 0xFFFF))
        self.image = bytes(self.uc.mem_read(0, 0x200000))    # pristine RAM, restored before every run
        for a in self.stubs:
            if a != entry:
                self.uc.hook_add(UC_HOOK_CODE, self.on_stub, begin=a, end=a)
        # Section E is not run: arriving there moves the PC to a parked address and stops
        # (writing the PC from a code hook ends the translated block at once).
        self.uc.hook_add(UC_HOOK_CODE, self.on_resume, begin=stop, end=stop)

    def w(self, a, v, n):
        self.uc.mem_write(a & 0x1FFFFFFF, (v & ((1 << 8 * n) - 1)).to_bytes(n, 'little'))

    def r(self, a, n, signed=False):
        return int.from_bytes(self.uc.mem_read(a & 0x1FFFFFFF, n), 'little', signed=signed)

    def on_resume(self, uc, a, size, _):
        self.arrived = True
        uc.reg_write(R.UC_MIPS_REG_PC, PARK)
        uc.emu_stop()

    def on_stub(self, uc, a, size, _):
        a |= 0x80000000
        name = self.stubs.get(a)
        if name is None or name == 'ChartFor':     # ChartFor: a pass-through (ChartLoadCallsChartFor checks it)
            return
        regs = [uc.reg_read(r) for r in (R.UC_MIPS_REG_A0, R.UC_MIPS_REG_A1, R.UC_MIPS_REG_A2, R.UC_MIPS_REG_A3)]
        if name in RET_SLOTS:
            vals = self.rets.get(name, [])
            v = vals[self.ret_i.get(name, 0) % len(vals)] if vals else 0
            self.ret_i[name] = self.ret_i.get(name, 0) + 1
            self.w(RET_SLOTS[name], v, 4)
            arg = bytes(uc.mem_read(regs[0] & 0x1FFFFFFF, 32)).split(b'\0')[0] if name == 'Font_TextWidth' else regs[0]
            self.calls.append((name, arg, regs[1] if name == 'Font_TextWidth' else None))
        elif name == 'rand':
            v = self.rand[self.rand_i] if self.rand_i < len(self.rand) else 0
            self.rand_i += 1
            self.w(RAND_SLOT, v, 4)
            self.calls.append(('rand',))
        elif name == 'Score_UpdateTier':
            self.calls.append((name, regs[0], self.r(self.L(0x8005FBE8), 4), self.r(self.L(0x8005FBEC), 4)))
        elif name in ('PadJudge_FinishBar', 'Actor_SendEvent', 'Actor_StartEffect'):
            self.calls.append((name, regs[0], regs[1] & 0xFFFF if name == 'Actor_StartEffect' else regs[1]))
        elif name == 'Sfx_Play':
            self.calls.append((name, regs[0], regs[1], regs[2], regs[3], self.r(self.L(0x80080676), 2)))
        elif name == 'PolyFT4_DrawRotScaledCentered':
            sp = uc.reg_read(R.UC_MIPS_REG_SP)
            st = [self.r(sp + 16 + 4 * k, 4) for k in range(10)]
            masks = (0xFF, 0xFF, 0xFF, 0xFFFF, 0xFFFF, 0xFF, 0xFF, 0xFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFF,
                     0xFFFFFFFF, 0xFFFF, 0xFFFFFFFF)
            self.calls.append((name,) + tuple(v & m for v, m in zip(regs + st, masks)))
        elif name in ('Font_DrawText', 'Font_DrawNumber'):
            sp = uc.reg_read(R.UC_MIPS_REG_SP)
            st = [self.r(sp + 16 + 4 * k, 4) for k in range(5)]
            masks = (0xFF, 0xFF, 0xFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFF, 0xFFFF, 0xFFFFFFFF)
            call = [v & m for v, m in zip(regs + st, masks)]
            if name == 'Font_DrawText' and 0x80000000 <= call[8] < 0x80200000:
                # the text by content: a compiled routine keeps its string in the pool, the native one elsewhere
                # (EARLY/LATE: native 80010EC4, compiled in the timing pool, candidate merge 2026-11-20)
                call[8] = bytes(uc.mem_read(call[8] & 0x1FFFFFFF, 40)).split(b'\0')[0]
            self.calls.append((name,) + tuple(call))
        elif name == 'RotMatrix':        # the GTE calls are recorded with the data they read
            self.calls.append((name, regs[0], bytes(uc.mem_read(regs[0] & 0x1FFFFFFF, 6))))
        elif name == 'SetRotMatrix':
            self.calls.append((name, bytes(uc.mem_read(regs[0] & 0x1FFFFFFF, 32))))
        elif name == 'ApplyRotMatrixLV':
            self.calls.append((name, bytes(uc.mem_read(regs[0] & 0x1FFFFFFF, 12))))
        elif name in ('Sfx_PlayInSlot', 'Actor_RequestClip'):
            sp = uc.reg_read(R.UC_MIPS_REG_SP)
            self.calls.append((name, *regs, self.r(sp + 16, 4)))
        elif name in ('Sfx_SetSlotVolume', 'Xa_Update', 'Xa_RequestFade', 'Xa_ApplyTrackVolume', 'Xa_Play',
                      'Chart_Load', 'Hiro_PlayVoice', 'Continue_DrawCountdown', 'LoopSfx_FadeUp', 'LoopSfx_FadeDown',
                      'Hud_DrawCommandRow', 'CE_TimingRead', 'CE_TimingCpu', 'CE_IntroHud', 'CE_TimingScale',
                      'Actor_BindData', 'CE_SongTitle_Load'):
            self.calls.append((name, *regs[:{'Sfx_SetSlotVolume': 3, 'Xa_Play': 2, 'LoopSfx_FadeUp': 2,
                                             'LoopSfx_FadeDown': 2, 'Hud_DrawCommandRow': 4, 'CE_TimingRead': 3,
                                             'CE_TimingCpu': 2, 'Actor_BindData': 2,
                                             'CE_SongTitle_Load': 2}.get(name, 1)]))
        elif name == 'memset':           # a BIOS call in PsyQ; the test records it instead
            self.calls.append((name, regs[0], regs[1] & 0xFF, regs[2]))
        elif name in ('Sound_SetMixLevel', 'Match_LoadSharedArchive'):   # Sound_CloseBanksFrom has one argument (below)
            self.calls.append((name, regs[0], regs[1]))
        elif name == 'PadJudge_OpenWindow':
            self.calls.append((name, regs[0]))
        elif name in ('Dancer_StartVibration', 'HudPopup_DrawMissText', 'Hud_DrawStageNumber', 'TimingGauge_ScaleToPixels',
                      'Sound_CloseBanksFrom'):
            self.calls.append((name, regs[0]))
        else:
            self.calls.append((name,))

    def run(self, state, rand_values):
        # No memory hooks: unicorn derails when one fires in a jal delay slot. The whole RAM
        # is restored before the run and compared after it.
        self.uc.mem_write(0, self.image)
        self.calls = []
        self.rand, self.rand_i = rand_values, 0
        self.rets, self.ret_i = state.get('rets', {}), {}
        for a, v, n in state['mem']:
            # RULES is read through an unmoved address built at run time (combat.c), never relinked
            self.w(a if a in RAW else self.L(a), self.L(v) if a in (0x80060E30, 0x80060E38) else v, n)
        for reg in (R.UC_MIPS_REG_V0, R.UC_MIPS_REG_V1, R.UC_MIPS_REG_A0, R.UC_MIPS_REG_A1, R.UC_MIPS_REG_A2,
                    R.UC_MIPS_REG_A3, R.UC_MIPS_REG_T0, R.UC_MIPS_REG_T4, R.UC_MIPS_REG_S0, R.UC_MIPS_REG_S1,
                    R.UC_MIPS_REG_S4, R.UC_MIPS_REG_S5, R.UC_MIPS_REG_S7, R.UC_MIPS_REG_S8):
            self.uc.reg_write(reg, 0x0BADF00D)
        human = state.get('human', (0, 0))
        self.uc.reg_write(R.UC_MIPS_REG_S2, human[0])
        self.uc.reg_write(R.UC_MIPS_REG_S3, human[1])
        self.uc.reg_write(R.UC_MIPS_REG_S6, self.s6)           # native D6 reads g_XaClock through s6
        self.uc.reg_write(R.UC_MIPS_REG_SP, SP)
        self.uc.reg_write(R.UC_MIPS_REG_RA, RET if self.stop == RET else 0x80010000)
        for reg, v in state.get('regs', {}).items():
            self.uc.reg_write(reg, v)
        self.arrived = False
        try:
            self.uc.emu_start(self.entry, 0xFFFFFFFF, count=200000)
        except UcError:
            if not self.arrived:   # unicorn may fault on the parked PC after the stop
                raise
        assert self.arrived, f'did not reach section E: stopped at {self.uc.reg_read(R.UC_MIPS_REG_PC):08X}'
        ram = np.frombuffer(bytes(self.uc.mem_read(0, 0x200000)), dtype=np.uint8)
        self.changed = ram != np.frombuffer(self.image, dtype=np.uint8)
        if self.stop == RET:          # a routine: compare the callee-saved registers instead of v1
            v1 = tuple(self.uc.reg_read(r) for r in (R.UC_MIPS_REG_S0, R.UC_MIPS_REG_S1, R.UC_MIPS_REG_S2,
                       R.UC_MIPS_REG_S3, R.UC_MIPS_REG_S4, R.UC_MIPS_REG_S5, R.UC_MIPS_REG_S6,
                       R.UC_MIPS_REG_S7, R.UC_MIPS_REG_S8))
        else:
            v1 = self.uc.reg_read(R.UC_MIPS_REG_V1)
        return ram, self.calls, v1, self.uc.reg_read(R.UC_MIPS_REG_SP)


def random_state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    bar = rng.randrange(0, 40)
    start = rng.choice([rng.randrange(0, 2000), rng.randrange(20000, 32600), rng.randrange(60000, 65000)])
    t = start
    for i in range(80):
        add(BEATS + 2 * i, t, 2)
        t += rng.choice([20, 25, 30, 32, 40]) if rng.random() < .9 else rng.randrange(0, 60)
    good, perfect = rng.choice([5, 5, 5, 3, 7]), rng.choice([1, 1, 2, 0])
    b3 = struct.unpack('<h', struct.pack('<H', (start + 0) & 0xFFFF))[0]
    # XA clock around the judgement point of beat bar+3
    raw3 = None
    beats = [m for m in mem if BEATS <= m[0] < BEATS + 160]
    raw3 = struct.unpack('<h', struct.pack('<H', beats[bar + 3][1] & 0xFFFF))[0]
    add(G['XaClock'][0], raw3 + good + rng.choice([0, 0, 1, 5, 20, -1, -3]), 4)
    add(G['FlowStep'][0], rng.choice([3] * 12 + [0, 2, 4, 5, 7]), 4)
    add(G['BarJudged'][0], 0 if rng.random() < .93 else 1, 1)
    add(G['BarBeat'][0], bar, 2)
    add(G['Good'][0], good, 1)
    add(G['Perfect'][0], perfect, 1)
    add(G['JudgeTick'][0], rng.randrange(2), 1)
    add(G['GameType'][0], rng.choice([0, 0, 1, 1, 1, 2, 2, 3, 3, 5, 0xFFFF]), 2)
    add(G['ActiveSide'][0], rng.randrange(2), 1)
    add(G['BeatAhead'][0], rng.choice([rng.randrange(0, 80), 55, 56, 57]), 2)
    add(G['SectionTurn'][0], rng.choice([3, 3, 3, 1, 2, 0]), 1)
    add(G['Sound'][0], rng.randrange(0x10000), 2)
    add(G['Started'][0], 0 if rng.random() < .15 else 1, 1)
    add(G['BeatsLeft'][0], rng.choice([rng.randrange(0, 20), 3, 4, 0]), 2)
    add(G['TurnOwner'][0], rng.randrange(0, 3), 1)
    add(G['NextType'][0], rng.choice([0, 0, 1, 3]), 1)
    add(G['SfxSide'][0], rng.randrange(0x10000), 2)
    for name, a in ARRAYS.items():
        for s in range(2):
            v = rng.choice([rng.randrange(0, 60000), rng.randrange(0, 500), 0]) if name == 'Score' else rng.randrange(0, 100)
            add(a + 4 * s, v, 4)
    for a in (0x8005FBDC, 0x8005FBDD):                 # g_BonusBars
        add(a, rng.choice([0, 0, 1, 2]), 1)
    for a in (0x8005FBC6, 0x8005FBC7, 0x8005FC12, 0x8005FC13):
        add(a, rng.randrange(2), 1)
    for s in range(2):
        m = MS + s * 0x32
        cmd = rng.choice(CMDS)
        add(m + 0x00, rng.randrange(0x10000), 2)
        add(m + 0x02, cmd, 2)
        add(m + 0x04, rng.choice([0x10, 0x20, 0x40, 0x80, 0x1000]), 2)
        add(m + 0x06, rng.randrange(0x10000), 2)
        add(m + 0x08, rng.randrange(0, 8), 1)
        for k in range(13):
            add(m + 0x09 + k, rng.randrange(2), 1)
        add(m + 0x16, rng.choice([0, 1, 2, 3, 4, 5, 7, 9, rng.randrange(0x10000)]), 2)
        add(m + 0x18, rng.choice([0, cmd, rng.choice(CMDS), 0x7C, 0x7D, 0x80, 0x81, 0xFFFF]), 2)
        add(m + 0x1A, rng.randrange(2), 1)
        add(m + 0x1B, rng.choice([0, 1, 2]), 1)
        add(m + 0x1C, rng.randrange(5), 2)
        add(m + 0x1E, rng.randrange(0, 200), 2)
        add(m + 0x20, rng.choice([0, 0, 0, 1, 2, 3, 0xFFFF]), 2)
        add(m + 0x22, rng.choice([0, 0, 0, 1, 2, 3]), 2)
        add(m + 0x24, rng.randrange(0, 100), 2)
        add(m + 0x26, rng.choice([0, 1, 1, 2, 3, 4]), 2)
        add(m + 0x28, rng.choice([0, 0, 0, 1]), 1)
        add(m + 0x29, rng.randrange(2), 1)
        add(m + 0x2A, rng.randrange(3), 1)
        add(m + 0x2B, rng.randrange(2), 1)
        add(m + 0x2C, rng.choice([0, 0, 1, 1, 2]), 1)
        add(m + 0x2D, rng.randrange(2), 1)
        add(m + 0x2E, rng.randrange(2), 1)
        add(m + 0x2F, rng.choice([0xFF, 0xFF, 6, 7, 15, 0, 8, 21]), 1)
        add(m + 0x30, rng.choice([0, 40, 90, 100, rng.randrange(256)]), 1)
        add(m + 0x31, rng.randrange(256), 1)
        a = SA + s * 0x24
        add(a + 0x00, rng.randrange(0, 40000), 4)
        add(a + 0x04, rng.randrange(0, 40000), 4)
        add(a + 0x08, rng.choice([0xFFFF, 0, 10, 50]), 2)
        add(a + 0x0A, rng.randrange(0x10000), 2)
        add(a + 0x0C, rng.choice([0, 1, 0xFFFF, 2, 0xFFFE, 5, 6, 0xFFFB, 0xFFFA, 9]), 2)
        add(a + 0x0E, rng.randrange(2), 1)
        add(a + 0x0F, rng.randrange(256), 1)
        add(a + 0x10, rng.choice([0xFF, 0, 1, 2, 3, 4, 5, 6, 7]), 1)
        add(a + 0x11, rng.choice([0xFF, 0, 1, 3, 6]), 1)
        add(a + 0x12, rng.randrange(0x10000), 2)
        add(a + 0x14, rng.choice([0, cmd, 0x6E, 0xAA, rng.choice(CMDS)]), 2)
        add(a + 0x16, rng.randrange(0x10000), 2)
        add(a + 0x18, rng.randrange(0x10000), 2)
        add(a + 0x1A, rng.randrange(0x10000), 2)
        add(a + 0x1C, rng.randrange(1 << 32), 4)
        add(a + 0x20, rng.randrange(0x10000), 2)
        act = ACTOR[s]
        add(0x80060E30 + 8 * s, act, 4)
        add(0x80060E34 + 8 * s, 0, 4)
        add(act + 0, rng.choice([0, 0, 1]), 1)
        add(act + 4, rng.choice([6, 6, 7, 15, 0, 2, 4, 8, 11, 17, 21, 23, 25, 26]), 1)
        add(act + 7, rng.choice([0, 0, 1]), 1)
        add(act + 0x1726, rng.randrange(0x10000), 2)
    rand_values = [rng.randrange(0, 32768) if rng.random() < .8 else rng.choice([0, 32, 64, 7, 8, 31])
                   for _ in range(64)]
    add(RULES, 1, 1)               # COMBAT RULES = CLASSIC: the compiled D6 must equal the native one
    return dict(mem=mem, human=(rng.randrange(2), rng.randrange(2))), rand_values


class MatchJudgeDifferential(unittest.TestCase):
    state = staticmethod(random_state)
    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='match_judge_'))
        native, compiled, cls.main = images(cls.work)
        cls.native = Machine(native, cls.main)
        cls.compiled = Machine(compiled, cls.main, stop=TRAMPOLINE_END, entry=TRAMPOLINE, extra=trampoline(SYMBOLS['Match_JudgeBar']))

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.work, ignore_errors=True)

    def compare(self, a, b, states, seed):
        mask = np.ones(0x200000, dtype=bool)               # bytes that must be equal after a run
        mask[STACK[0] & 0x1FFFFF:STACK[1] & 0x1FFFFF] = False
        mask[T.D6_STUB & 0x1FFFFF:T.D6_END & 0x1FFFFF] = False   # the code under test itself
        for name, size in NEW_STATE.items():             # NEW CE meter state: no native counterpart
            at = (getattr(self, 'new_state', None) or SYMBOLS or RECEIPT_SYMBOLS).get(name)
            if at:
                mask[at & 0x1FFFFF:(at + size) & 0x1FFFFF] = False
        rng = random.Random(seed)
        for i in range(states):
            state, rv = self.state(rng)
            ra, ca, v1a, spa = a.run(state, rv)
            rb, cb, v1b, spb = b.run(state, rv)
            if ca != cb:
                return f'state {i}: calls differ\n native   {ca}\n compiled {cb}'
            if isinstance(v1a, tuple):
                if v1a != v1b:
                    return f'state {i}: callee-saved registers differ {v1a} / {v1b}'
            elif (v1a >> 16) != (v1b >> 16) or v1b >> 16 != 0x8006:
                return f'state {i}: v1 at section E {v1a:08X} / {v1b:08X}'
            if spa != spb:
                return f'state {i}: sp {spa:08X} / {spb:08X}'
            diff = np.nonzero((ra != rb) & (a.changed | b.changed) & mask)[0]
            if len(diff):
                return f'state {i}: {len(diff)} bytes differ, first at ' + ', '.join(
                    f'{0x80000000 | int(k):08X} ({ra[k]:02X}/{rb[k]:02X})' for k in diff[:6])
        return None

    def test_equal_on_random_states(self):
        problem = self.compare(self.native, self.compiled, STATES, 20261117)
        self.assertIsNone(problem, problem)

    def test_mutations_are_detected(self):
        """Each deliberate error in a copy of match_judge.c must produce a difference."""
        source = T.MATCH_JUDGE.read_text()
        mutations = [
            ('rand() % 200 < CPU_LEVEL + (classic ? 0x3C', 'rand() % 200 < CPU_LEVEL + (classic ? 0x3D'),
            ('pts = (T->attack_power - 1) * 200 + 1000;', 'pts = (T->attack_power - 1) * 200 + 1001;'),
            ('if (k > 4) k = 4;', 'if (k > 3) k = 3;'),
            ('J->clip_param = g_BeatTimes[g_BarBeat + nbars * 4 + 3]', 'J->clip_param = g_BeatTimes[g_BarBeat + nbars * 4 + 2]'),
            ('if (c == 7 || c == 0x0F || c == 6)', 'if (c == 7 || c == 0x0F)'),
            ('S->sitout_bars = 3;', 'S->sitout_bars = 2;'),
            ('g_BonusBars[s] = 0;', ';'),
        ]
        for old, new in mutations:
            with self.subTest(old):
                self.assertIn(old, source)
                path = T.MATCH_JUDGE.with_name('match_judge_mutant.c')
                try:
                    path.write_bytes(source.replace(old, new, 1).encode())
                    work = self.work / 'mutant'
                    _, compiled, _ = images(work, {T.MATCH_JUDGE: path})
                    mutant = Machine(compiled, self.main, stop=TRAMPOLINE_END, entry=TRAMPOLINE, extra=trampoline(SYMBOLS['Match_JudgeBar']))
                    problem = self.compare(self.native, mutant, 3000, 99)
                    self.assertIsNotNone(problem, f'mutation not detected: {new}')
                finally:
                    path.unlink(missing_ok=True)


def command_select_state(rng):
    """Random state for Command_SelectNext. The [character][mode][side] rows it reads are pointed at
    fabricated sequence tables (the real ones live in character overlays that are not loaded)."""
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    add(0x8005FB48, rng.choice([rng.randrange(-3, 22), 3, 4, 5, 6, 9, 10, 13, 14, 17, 18]) & 0xFFFF, 2)
    add(0x8005FB4A, rng.choice([0, 1, 2, 3, 3]), 1)
    add(0x8005FC06, rng.choice([0, 1, 1]), 1)
    add(0x8005E6A4, rng.choice([0, 1, 2, 3, 3]), 2)
    add(0x8005FBB8, rng.randrange(2), 1)
    add(0x8005FBF5, rng.choice([5, 5, 3, -2 & 0xFF]), 1)
    for s in range(2):
        m = MS + s * 0x32
        ch, mode = rng.randrange(18), rng.randrange(3)
        add(0x8005FBBC + s, mode, 1)
        act = ACTOR[s]
        add(0x80060E30 + 8 * s, act, 4)
        add(act + 4, ch, 1)
        add(m + 0x02, rng.randrange(0x10000), 2)
        add(m + 0x04, rng.randrange(0x10000), 2)
        add(m + 0x06, rng.randrange(0x10000), 2)
        add(m + 0x08, rng.randrange(256), 1)
        for k in range(13):
            add(m + 0x09 + k, rng.choice([0, 0, 1]), 1)
        add(m + 0x18, rng.choice([0, 0, rng.randrange(1, 43), rng.randrange(43, 90), rng.randrange(50, 81), 42, 43, 80, 81,
                                  0x7C, 0xFFFF, 0xFFF0]), 2)
        add(m + 0x1A, rng.randrange(2), 1)
        add(m + 0x1C, rng.choice([0, 1, 2, 3, 4, 4, rng.randrange(5, 8)]), 2)
        add(m + 0x20, rng.choice([0, 0, 0, 1, 2]), 2)
        add(m + 0x31, rng.randrange(256), 1)
        # fabricated rows: short (ids 0..49) and long (ids 50..)
        for table, base in ((0x8004EDCC, 0x80160000 + s * 0x4000), (0x8004F00C, 0x80168000 + s * 0x4000)):
            add(table + 4 * (s + mode * 2 + ch * 8), base, 4)
            rows = bytearray(4 * 64)
            seqs = bytearray(64 * 16)
            for i in range(64):
                struct.pack_into('<I', rows, 4 * i, base + 0x400 + 16 * i)
                n = rng.randrange(1, 8)
                for j in range(n):
                    struct.pack_into('<H', seqs, 16 * i + 2 * j, rng.choice([0x10, 0x20, 0x40, 0x80, 0x1000, 0x2000, 0x4000, 0x8000]))
            add(base, int.from_bytes(rows, 'little'), len(rows))
            add(base + 0x400, int.from_bytes(seqs, 'little'), len(seqs))
    return dict(mem=mem), []


class CommandSelectDifferential(MatchJudgeDifferential):
    """Native Command_SelectNext (80099280) against command_select.c, called at the same entry
    (the compiled image's entry is the j-veneer). All RAM, callee-saved registers, calls."""
    state = staticmethod(command_select_state)

    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='command_select_'))
        native, compiled, cls.main = images(cls.work)
        cls.native = Machine(native, cls.main, entry=0x80099280, stop=RET)
        cls.compiled = Machine(compiled, cls.main, entry=0x80099280, stop=RET)

    def test_mutations_are_detected(self):
        """Deliberate errors in a copy of command_select.c must produce a difference."""
        src = T.COMMAND_SELECT.read_text()
        for old, new in [('id = (r == 0 || r > 42 || up)', 'id = (r == 0 || r > 41 || up)'),
                         ('g_CmdByLevel[16 + band_pick', 'g_CmdByLevel[17 + band_pick'),
                         ('lv * 3 / 4', 'lv * 3 >> 2 | 1'),
                         ('p->cpu_variant = 0;', ';')]:
            with self.subTest(old):
                self.assertIn(old, src)
                path = T.COMMAND_SELECT.with_name('command_select_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.COMMAND_SELECT: path})
                    problem = self.compare(self.native, Machine(compiled, self.main, entry=0x80099280, stop=RET), 3000, 7)
                    self.assertIsNotNone(problem, f'mutation not detected: {new}')
                finally:
                    path.unlink(missing_ok=True)

    def test_level_up_starts_a_fresh_chain(self):
        """NEW CE 2026-11-27 (user: "Start a fresh chain"): a pending level-up (CE_LevelUp) in a both section offers
        the new level's first command and resets the streak, so two routes never make one chain past 8 (retail
        routes are at most 8 commands). CE-only: the native routine has no CE_LevelUp, so this runs the C alone."""
        import random
        up = SYMBOLS['CE_LevelUp']
        for seed in range(12):
            with self.subTest(seed=seed):
                state, rv = command_select_state(random.Random(seed))
                mem = state['mem']
                add = lambda a, v, n: mem.append((a, v, n))
                add(0x8005FB48, 9, 2)                     # beats left: commands running
                add(0x8005FB4A, 3, 1)                     # both sides dance
                add(0x8005E6A4, 1, 2)                     # not Practice
                add(MS + 0x20, 0, 2)                      # P1 not sitting out
                add(MS + 0x18, 13, 2)                     # mid-route: last result a normal move
                add(MS + 0x1C, 3, 2)                      # level 3 (route start 17)
                add(MS + 0x16, 6, 2)                      # streak 6
                add(up, 1, 1)
                c = self.compiled
                c.run(dict(mem=mem), rv)
                self.assertEqual(c.r(c.L(MS + 0x16), 2), 0)
                self.assertEqual(c.r(c.L(MS + 0x02), 2), 17)
                self.assertEqual(c.r(c.L(up), 1), 0)


LAMP = 0x8009EE80


def lamp_state(rng):
    """Random LampMeter (8009EE80) state. Durations used as divisors stay nonzero; the finale's
    shared row (count - 1) stays inside the table, as in play."""
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    finale_state = rng.choice([0, 1, 2, 2, 3, 4, 4])
    for c in range(3):
        col = LAMP + c * 0x4C
        for i in range(6):
            L = col + i * 12
            add(L + 0, rng.randrange(0x10000), 2)
            add(L + 2, rng.choice([0, 1, 5, 7, 8, 15, 23, 30, rng.randrange(0, 60)]), 2)
            add(L + 4, rng.choice([1, 6, 8, 0x10, 0x18, 0x20, 0x24, rng.randrange(1, 50)]), 2)
            add(L + 6, rng.randrange(0x10000), 2)
            add(L + 8, rng.randrange(0x1000), 2)
            add(L + 10, rng.choice(range(0, 8)), 1)
            add(L + 11, rng.choice([1, 0xFF]), 1)
        add(col + 0x48, rng.choice([1, 2, 3, 3] if finale_state else [0, 1, 2, 3]), 1)
        add(col + 0x49, rng.choice([0, 1, 2, 3]), 1)
        add(col + 0x4A, rng.choice([0, 0, 1, 2]), 1)
        add(col + 0x4B, rng.choice([0, 0, 1]), 1)
    add(LAMP + 0xE4, rng.choice([0, 0, 6, 7, 8]), 1)
    add(LAMP + 0xE5, rng.choice([0, 0, 6, 7, 8]), 1)
    add(LAMP + 0xE6, rng.randrange(2), 1)
    add(LAMP + 0xE7, rng.randrange(2), 1)
    add(LAMP + 0xE8, rng.choice([0, 1, 1, 2]), 1)
    add(LAMP + 0xE9, rng.randrange(2), 1)
    add(LAMP + 0xEA, finale_state, 1)
    add(LAMP + 0xEB, rng.randrange(4), 1)
    add(LAMP + 0xEC, rng.randrange(4), 1)
    add(0x8006EE8C, rng.choice([1, 1, 2]), 4)
    add(0x8006EE74, 0x80180000, 4)
    add(0x80052E10, 0x80190000, 4)                                   # g_PrimNext
    add(0x8005FBC5, rng.choice([0, 1, 2, 3, 0xFF]), 1)
    add(0x8005FBF4, rng.randrange(4), 1)
    add(0x8005E6A4, rng.choice([0, 1, 2, 3]), 2)
    add(RULES, 1, 1)               # COMBAT RULES = CLASSIC: the retail lottery (REBALANCE's groove bar: test_combat_rules)
    # g_HudSprites[0..2] (48-byte TimSprite records): u, v, clut and tpage are drawn with
    add(0x80055FCC, rng.randrange(1 << (8 * 0x90)), 0x90)
    rand_values = [rng.randrange(0, 32768) for _ in range(40)]
    return dict(mem=mem), rand_values


class LampMeterDifferential(MatchJudgeDifferential):
    """LampMeter_Update (8008FA3C) and LampMeter_UpdateMatchFinale (800905B8) against lamp_meter.c,
    each called at its native entry. All RAM, callee-saved registers, every draw call's arguments."""
    state = staticmethod(lamp_state)
    entries = (0x8008FA3C, 0x800905B8, 0x8008F864)

    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='routines_'))
        native, compiled, cls.main = images(cls.work)
        cls.pairs = [(Machine(native, cls.main, entry=e, stop=RET), Machine(compiled, cls.main, entry=e, stop=RET))
                     for e in cls.entries]

    def test_equal_on_random_states(self):
        for e, (a, b) in zip(self.entries, self.pairs):
            with self.subTest(hex(e)):
                problem = self.compare(a, b, STATES, 20261118)
                self.assertIsNone(problem, problem)

    def test_mutations_are_detected(self):
        src = T.LAMP_METER.read_text()
        for old, new in [('col->count = col->count % 3 + 1;', 'col->count = col->count % 3 + 2;'),
                         ('(L->timer * 0x53)', '(L->timer * 0x52)'),
                         ('L->duration = *delay++;', 'L->duration = *delay++ + 1;'),
                         ('g_LampMatchLatched = g_LampMatchPlayers;', ';')]:
            with self.subTest(old[:30]):
                self.assertIn(old, src)
                path = T.LAMP_METER.with_name('lamp_meter_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.LAMP_METER: path})
                    found = None
                    for e, (a, _) in zip(self.entries, self.pairs):
                        found = found or self.compare(a, Machine(compiled, self.main, entry=e, stop=RET), 2000, 5)
                    self.assertIsNotNone(found, f'mutation not detected: {new[:40]}')
                finally:
                    path.unlink(missing_ok=True)


def practice_state(rng):
    """Random state for Practice_DrawHud / PracticeResult_DrawAndInput (rate divisors nonzero)."""
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    add(0x8005FBB8, rng.randrange(2), 1)
    for s in range(2):
        add(0x8005FC18 + s * 0x32 + 0x1C, rng.randrange(5), 2)
        for a in (0x8005FBE8, 0x8005FBD0, 0x8005FC98, 0x8005FC88):
            add(a + 4 * s, rng.choice([0, rng.randrange(0, 100), rng.randrange(0, 60000), -rng.randrange(1, 900) & 0xFFFFFFFF]), 4)
        for a in (0x8005FB98, 0x8005FBF8):
            add(a + 4 * s, rng.choice([1, 2, 7, rng.randrange(1, 100)]), 4)
        add(0x8005FD60 + s * 8 + 2, rng.choice([0, 0x8000, 0x2000, 0xA000, 0x840, 0x40, 0x800, 0x8040, rng.randrange(0x10000)]), 2)
    add(0x8005FC08, rng.choice([0, 1, 1, 0xFF]), 1)
    add(0x8005FCA2, rng.randrange(100, 400), 2)
    add(0x8005FBDA, rng.randrange(0, 420), 2)
    add(0x80171000, rng.randrange(0x10000) | rng.randrange(0x10000) << 16, 4)      # chart header words
    add(0x8005FBC0, 0x80171004, 4)
    add(NUMW_SLOT, rng.choice([8, 16, 24, 40, 0xFFFF0, rng.randrange(0, 200)]), 4)
    for a in (0x8005E7B4, 0x8005E7B8, 0x8005E7BC, 0x8005E7C0, 0x8005E6B4, 0x80060CC0):
        add(a, rng.randrange(1 << 32), 4)
    add(0x80060CC4, rng.randrange(256), 1)
    add(0x8005FC92, rng.randrange(256), 1)
    for s in range(2):                                   # g_PadStatus: 4 standard, 7 analog, error byte
        add(0x800606FC + 2 * s, rng.choice([0x4000, 0x4000, 0x7000, 0x7001, 0x5000, 0, 0x4012]), 2)
    add(0x8005FC07, rng.choice([0, 0, 1]), 1)            # g_PauseActive
    add(0x8005E6A4, rng.choice([1, 2, 3]), 2)
    return dict(mem=mem), []


class PracticeScreensDifferential(LampMeterDifferential):
    """Practice_DrawHud (8009DB04) and PracticeResult_DrawAndInput (8009DDE0) against practice_screens.c."""
    state = staticmethod(practice_state)
    entries = (0x8009DB04, 0x8009DDE0)

    def test_mutations_are_detected(self):
        src = T.PRACTICE_SCREENS.read_text()
        for old, new in [('(rest + 2) >> 2', '(rest + 1) >> 2'), ('(s16)(w + 0x7A)', '(s16)(w + 0x7B)'),
                         ('Menu_Choose(pad, 0x8000, 0x2000);', 'Menu_Choose(pad, 0x2000, 0x8000);'),
                         ('        g_FlowSubStep = 0;\n        Menu_Confirm();', '        Menu_Confirm();')]:
            with self.subTest(old):
                self.assertIn(old, src)
                path = T.PRACTICE_SCREENS.with_name('practice_screens_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.PRACTICE_SCREENS: path})
                    found = None
                    for e, (a, _) in zip(self.entries, self.pairs):
                        found = found or self.compare(a, Machine(compiled, self.main, entry=e, stop=RET), 2000, 5)
                    self.assertIsNotNone(found, f'mutation not detected: {new}')
                finally:
                    path.unlink(missing_ok=True)


GLYPH = 0x80172000


def popup_state(rng):
    """Random letter (PopupGlyph) and arguments for HudPopup_JitterGlyph(g, type, index)."""
    mem = [(GLYPH, rng.randrange(1 << 256), 32)]
    regs = {R.UC_MIPS_REG_A0: GLYPH, R.UC_MIPS_REG_A1: rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 255]),
            R.UC_MIPS_REG_A2: rng.choice([0, 0, 1, 2, 7])}
    return dict(mem=mem, regs=regs), [rng.randrange(0, 32768) for _ in range(8)]


class HudPopupDifferential(LampMeterDifferential):
    """HudPopup_JitterGlyph (80091C00) against hud_popup.c."""
    state = staticmethod(popup_state)
    entries = (0x80091C00,)

    def test_mutations_are_detected(self):
        src = T.HUD_POPUP.read_text()
        for old, new in [('scale16(0x70, 0xE80)', 'scale16(0x70, 0xE81)'), ('* 0x73 / 100', '* 0x73 / 99'),
                         ('if (type == 4 || index != 0)', 'if (index != 0)'), ('jitter(g->home_y, 2, 5)', 'jitter(g->home_y, 2, 4)')]:
            with self.subTest(old):
                self.assertIn(old, src)
                path = T.HUD_POPUP.with_name('hud_popup_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.HUD_POPUP: path})
                    a = self.pairs[0][0]
                    self.assertIsNotNone(self.compare(a, Machine(compiled, self.main, entry=a.entry, stop=RET), 2000, 5),
                                         f'mutation not detected: {new}')
                finally:
                    path.unlink(missing_ok=True)


POPUPS = 0x8009EF70


def popups_state(rng):
    """Random match-HUD state for Hud_DrawMatchOverlay / Hud_ResetMatchState: both pop-up sides,
    letters in every state, the lamp meter (lamp_state), the result banner and the HUD it draws.
    Word types stay as play makes them: 0..5, or < 0 only as a MISS text with no letters shown."""
    lamp, rand_values = lamp_state(rng)
    mem = list(lamp['mem'])
    add = lambda a, v, n: mem.append((a, v, n))
    add(0x8005E6A4, rng.choice([0, 1, 2, 3, 3]), 2)
    add(0x8005E7BC, rng.choice([0, 1, 2, 3, 4, 4, 5, 5, 6, 7]), 4)
    add(0x8005FBB8, rng.randrange(2), 1)
    add(0x8005FB89, rng.choice([0, 1, 2, 3, 4]), 1)
    add(0x8009EE00, rng.choice([0, 100, 0x8A, 0x8B, 0x8C, 200, rng.randrange(0x10000)]), 2)
    add(0x80052E10, 0x80190000, 4)                                   # g_PrimNext
    add(RULES, 1, 1)                                                 # CLASSIC: the stock HUD state as retail
    add(0x8005FBC8, rng.choice([0, 1, 1]), 1)
    add(0x8005E7C4, rng.choice([0, 0, 1]), 1)
    add(0x8005E6A6, rng.choice([0, 0, 1]), 1)
    add(0x8005FC04, rng.choice([60, 80, 96, 120, rng.randrange(1, 200), -rng.randrange(1, 50)]) & 0xFFFF, 2)
    for s in range(2):
        m = MS + s * 0x32
        add(m + 0x16, rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, rng.randrange(0, 9)]), 2)
        add(m + 0x29, rng.choice([0, 0, 1]), 1)
        add(m + 0x2E, rng.choice([0, 0, 1]), 1)
        add(m + 0x1B, rng.randrange(3), 1)
        add(0x8005FBE8 + 4 * s, rng.randrange(0, 100000), 4)
        add(0x8005FBBC + s, rng.randrange(3), 1)
        act = ACTOR[s]
        add(0x80060E30 + 8 * s, act, 4)
        add(act + 4, rng.randrange(18), 1)
        add(act + 6, rng.randrange(2), 1)
        side = POPUPS + s * 0x226
        add(side + 0x224, rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8]), 1)
        add(side + 0x225, rng.randrange(2), 1)
        for k in range(2):
            w = side + k * 0x114
            state = rng.choice([0, 0, 1, 2, 2, 3, 4, 4, 5])
            typ = rng.choice([0, 1, 2, 3, 4, 5, 3, 4, 5])
            miss = rng.choice([0, 0, 1])
            step = rng.choice([0, -3, 1, 16, 40, 96, rng.randrange(-5, 200)])
            if state in (1, 2) and rng.random() < 0.2:                  # MISS text only
                typ, miss = rng.choice([-1, -2, -3]), 1
                step = 0 if state == 2 else step
            for j in range(8):
                g = w + 0x20 * j
                add(g, rng.randrange(1 << 128), 16)                        # angles, spin
                add(g + 0x10, rng.choice([0x1000, 0xE00, rng.randrange(0x10000)]), 2)
                add(g + 0x12, rng.randrange(1 << 64), 8)                   # x, y, home
                add(g + 0x1A, rng.choice([0, 1, 8, 15, 16, rng.randrange(-4, 40)]) & 0xFFFF, 2)
                add(g + 0x1C, rng.choice([0, 1, 8, 16, 24, rng.randrange(-4, 40)]) & 0xFFFF, 2)
                add(g + 0x1E, rng.choice([0, 1, 2, 3, 3, 4, 0xFF]), 1)
            add(w + 0x100, rng.choice([0, 0, 5, 40, rng.randrange(-5, 200)]) & 0xFFFF, 2)
            add(w + 0x102, step & 0xFFFF, 2)
            add(w + 0x104, state, 1)
            add(w + 0x105, typ & 0xFF, 1)
            add(w + 0x106, miss, 1)
            add(w + 0x108, rng.choice([0, 10, 60, rng.randrange(-5, 100)]) & 0xFFFF, 2)
            add(w + 0x10A, rng.choice([0, 0, 45, 60, -1, rng.randrange(-5, 100)]) & 0xFFFF, 2)
            add(w + 0x10C, rng.randrange(1 << 32), 4)
            add(w + 0x110, rng.choice([0, 1, 2, 3, 4]), 2)
    return dict(mem=mem), rand_values + [rng.randrange(0, 32768) for _ in range(120)]


class HudPopupsDifferential(LampMeterDifferential):
    """Hud_DrawMatchOverlay (80093AD4, which runs the whole pop-up system, the lamp meter and the
    HUD) and Hud_ResetMatchState (80093954) against hud_popups.c."""
    state = staticmethod(popups_state)
    entries = (0x80093AD4, 0x80093954)

    @classmethod
    def setUpClass(cls):
        """HudPopup_DrawMissText is a stub on both sides, each at its own entry (native 800916F8, compiled its pool
        address), recording the pop-up it draws. Before 2026-11-26 the native slot jumped to the fresh compile's
        pool address, where the native (Studio) image holds whatever its own, older pool put there: once the pool
        moved (PIERCED, 4af4d1cc) the native read CE_Pierced from unrelated bytes. The routine itself is proven by
        test_timing_display.py (EARLY / LATE / PIERCED)."""
        cls.work = Path(tempfile.mkdtemp(prefix='routines_'))
        native, compiled, cls.main = images(cls.work)
        sn, sc = cls.miss_stubs()
        cls.pairs = [(Machine(native, cls.main, entry=e, stop=RET, stubs=sn),
                      Machine(compiled, cls.main, entry=e, stop=RET, stubs=sc)) for e in cls.entries]

    @staticmethod
    def miss_stubs():
        """(native stubs, compiled stubs) for the last images() compile."""
        sn = {**STUBS, 0x800916F8: 'HudPopup_DrawMissText'}
        sc = {**STUBS, SYMBOLS['HudPopup_DrawMissText']: 'HudPopup_DrawMissText'}
        sc.pop(0x800916F8, None)
        return sn, sc

    def test_mutations_are_detected(self):
        src = T.HUD_POPUPS.read_text()
        for old, new in [('p->text_y = 0xB4;', 'p->text_y = 0xB5;'),
                         ('l->scale = (s16)((sn * 3) >> 1) + 0x1000;', 'l->scale = (s16)((sn * 3) >> 1) + 0x1001;'),
                         ('* 7 + 3)) << 15) >> 16;', '* 7 + 4)) << 15) >> 16;'),
                         ('if (g_ResultBannerTimer > 0x8B)', 'if (g_ResultBannerTimer > 0x8C)'),
                         ('fx->cur_left.r = fx->cur_left.g = 0; fx->cur_left.b = 0x7F;', 'fx->cur_left.r = fx->cur_left.g = 0; fx->cur_left.b = 0x7E;'),
                         ('c[k][1] = k & 2 ? hh : -hh;', 'c[k][1] = k & 1 ? hh : -hh;'),
                         ('l->spin_z = rand() % 64 + 64;', 'l->spin_z = rand() % 63 + 64;')]:
            with self.subTest(old[:30]):
                self.assertIn(old, src)
                path = T.HUD_POPUPS.with_name('hud_popups_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.HUD_POPUPS: path})
                    found = None
                    for e, (a, _) in zip(self.entries, self.pairs):
                        found = found or self.compare(a, Machine(compiled, self.main, entry=e, stop=RET,
                                                                 stubs=self.miss_stubs()[1]), 2000, 5)
                    self.assertIsNotNone(found, f'mutation not detected: {new[:40]}')
                finally:
                    path.unlink(missing_ok=True)

    def test_long_streak_shows_freeze(self):
        """NEW CE 2026-11-25: a streak above 8 spawns FREEZE (type 5); retail's streak - 3 read past the six-word
        tables (VERSUS CPU streak 11: the mid-song hangs of discs ac/ad)."""
        import random
        b = self.pairs[0][1]
        for streak in (8, 9, 11, 40):
            with self.subTest(streak):
                state, rv = popups_state(random.Random(streak))
                mem = state['mem']
                add = lambda a, v, n: mem.append((a, v, n))
                add(0x8005E6A4, 0, 2)                    # not Practice
                add(0x8005E7BC, 3, 4)                    # dancing: both sides drawn
                add(0x8005FBC8, 1, 1)                    # g_JudgeTick
                side = POPUPS + 0x226
                add(MS + 0x32 + 0x16, streak, 2)
                add(MS + 0x32 + 0x29, 0, 1)              # no miss
                add(side + 0x224, 0, 1)                  # a new streak value
                for k in range(2):
                    add(side + k * 0x112 + 0x104, 0, 1)  # both slots free
                b.run(dict(mem=mem), rv)
                self.assertEqual(b.r(b.L(side + 0x105), 1, True), min(streak, 8) - 3)


def flow_state(rng):
    """Random state for the match flow (match_flow.c): flow phase/step/sub-step, scores, pads, the
    challenger banner, CONTINUE, match end, Fever, Practice recording and replay, the loop-sound
    envelope. Divisors stay as play makes them (envelope durations >= 2). Practice's HUD and result
    screen run too, so the Practice state (practice_state) is laid down first."""
    mem = list(practice_state(rng)[0]['mem'])
    add = lambda a, v, n: mem.append((a, v, n))
    # COMBAT RULES = CLASSIC: Score_UpdateTier follows the score as retail (REVISED's groove level is
    # test_combat_rules'). Left at the image default (REVISED since 2026-11-20) the level differed.
    add(RULES, 1, 1)
    # CE: the DEBUG / VERSUS CPU LEVEL overrides OFF, as retail has none: since 2026-11-25 a CPU winner (override set) lets
    # either pad's Start skip its Fever in VsMatch_Update (8009D65C), which retail cannot do (user request)
    for a in (0x800527FC, 0x800527FD):
        add(a, 0xFF, 1)
    add(0x8005E7B8, rng.choice([0, 1, 1, 1, 2, 3, 4]), 4)
    add(0x8005E7BC, rng.choice(range(10)), 4)
    add(0x8005E7C0, rng.choice([0, 1, 2, 3, 4, 5, 6, 7, -1 & 0xFFFFFFFF]), 4)
    add(0x8005E6A4, rng.choice([0, 1, 1, 2, 2, 3]), 2)
    add(0x8005FBB8, rng.randrange(2), 1)
    add(0x8005FB89, rng.choice([0, 1, 2, 3]), 1)
    s0 = rng.randrange(0, 60000)
    s1 = rng.choice([s0, s0 + rng.randrange(-999, 1000), rng.randrange(0, 60000)])
    add(0x8005FBE8, s0, 4)
    add(0x8005FBEC, s1 & 0xFFFFFFFF, 4)
    add(0x8005F7D8, rng.choice([rng.randrange(100, 400), 0, 300, -rng.randrange(1, 300) & 0xFFFF]), 2)
    stage = 0x80173000
    add(0x8008A2C8, stage, 4)
    add(stage, rng.choice([0, 3, 11, 11, rng.randrange(256)]), 1)
    add(0x801EA08C, rng.choice([0, 1, 2]), 1)
    add(0x801CC4F8, rng.randrange(1 << 32), 4)
    add(0x801CC4D8, rng.randrange(1 << 16) & 0x0101, 2)
    for s in range(2):
        act = ACTOR[s]
        add(0x80060E30 + 8 * s, act, 4)
        add(act + 4, rng.randrange(18), 1)
        add(act + 0x824, 0x80174F00 + s * 0x40, 4)
        add(0x80174F08 + s * 0x40, rng.randrange(1 << 32), 4)
        add(0x8005FB90 + 4 * s, rng.choice([rng.randrange(18), 10, 14]), 4)
        for k in range(2):
            add(0x8005FD60 + s * 8 + 2 * k, rng.choice([0, 0, 1, 0x800, 0x801, 0x801, 0xF0, 0x40, rng.randrange(0x10000)]), 2)
        add(0x8005E302 + s * 0x24, rng.choice([0xFFFF, rng.randrange(0x200)]), 2)
        add(0x8005E304 + s * 0x24, rng.randrange(1 << 32), 4)
    for slot in (0x0E, 0x11, 0x12):
        add(0x8006EEE8 + slot * 8, rng.choice([0xFFFF, 0xFFFF, 0xFFFF, 0x101]), 2)
    add(0x8008A350, rng.choice([0xFFFF, 0xFFFF, 5]), 2)
    add(0x8005E520, rng.choice([0, 0, 0, 1]), 4)
    add(0x8005FBB0, rng.choice([0, 0, 1, 2]), 1)
    for a in (0x8005F7D4, 0x8008A358, 0x8008A34C):
        add(a, rng.choice([0, 1000, rng.randrange(1 << 32)]), 4)
    add(0x8008A354, rng.choice([0, 100, 0xB4, 200, rng.randrange(0, 20000)]), 4)
    add(0x8005FB5A, rng.choice([100, 0xB4, 0xB5, 300, rng.randrange(0, 20000)]), 2)
    add(0x801CC4D4, rng.randrange(2), 1)
    add(0x8005FB71, rng.choice([0, 0, 0, 1, 40, 0x5D, 0x5E, 0x5F, 0x60]), 1)
    add(0x8005FC07, rng.choice([0, 0, 1]), 1)
    add(0x8005F7C8, rng.choice([0, 1, 1]), 1)
    add(0x8005FC0C, rng.choice([0xFF, 0, 1, 2, 5, 9]), 1)
    add(0x801CC4D0, rng.choice([1, 2, 60, 120, -3 & 0xFFFFFFFF]), 4)
    add(0x8006EE8C, rng.choice([1, 1, 2, 3]), 4)
    add(0x8005E6A6, 0, 1)
    add(0x80052E10, 0x80190000, 4)
    add(0x8006EE74, 0x80180000, 4)
    add(0x8005F7C4, rng.choice([0, 0, 1]), 4)
    rec = 0x80175000
    add(0x801CC500, rec, 4)
    count = rng.randrange(0, 12)
    add(rec + 0x800, count, 4)
    add(rec + 0x804, rng.choice([0, count, rng.randrange(0, 14)]), 4)
    for i in range(14):
        add(rec + 8 * i, rng.choice([0, 50, rng.randrange(0, 20000)]), 2)
        add(rec + 8 * i + 2, rng.choice([0xFFFF, rng.randrange(0x200)]), 2)
        add(rec + 8 * i + 4, rng.randrange(1 << 32), 4)
    add(0x801CC504, rng.choice([0, 0x30, 0x40, rng.randrange(0, 0x60)]), 4)
    add(0x801CC508, rng.choice([0, 1]), 1)
    add(0x8005FC02, rng.choice([0, 1]), 1)
    add(0x8005FB62, rng.choice([0xFFFF, 0, 0, 1, 1, 2, 2, 3, 0xFFFE]), 2)
    dur = rng.choice([2, 3, 50, 0x50, 100, rng.randrange(2, 200)])
    add(0x8005FBB2, dur, 2)
    add(0x8005FBBA, rng.choice([0, 1, dur // 2 - 1, dur // 2, dur - 1, dur, rng.randrange(0, dur + 3)]), 2)
    for a in (0x8005FBF0, 0x8005FC0B, 0x8005FC10, 0x8005FC83):
        add(a, rng.choice([0, 7, 0x14, 0x55, 0x7F, rng.randrange(256)]), 1)
    rets = {'Actor_GetAnimStatus': [rng.randrange(4) for _ in range(2)],
            'Fever_LoadStep': [rng.choice([0, 0, 1])], 'Font_TextWidth': [rng.choice([0, 100, 200, 0x300])]}
    # Focused scenarios for paths a uniform draw rarely reaches (later writes win).
    k = rng.randrange(6)
    side = rng.randrange(2)
    beats = rng.randrange(100, 400)
    if k == 0:                                         # CONTINUE about to reach 0 or game over
        for a, v, n in ((0x8005E7B8, 1, 4), (0x8005E7BC, 8, 4), (0x8005F7C8, 1, 1),
                        (0x8005E7C0, rng.choice([0, 0, 1]), 4), (0x8005FC0C, rng.choice([1, 1, 2]), 1),
                        (0x801CC4D0, rng.choice([1, 2, 61, 121]), 4), (0x8005FBB8, side, 1)):
            add(a, v, n)
    elif k == 1:                                       # winner decided with both above the Fever line
        s0 = beats * 24000 // 256 + rng.randrange(0, 20000)
        s1 = s0 + rng.choice([-1000, -999, -998, 998, 999, 1000])
        for a, v, n in ((0x8005E7C0, 1, 4), (0x8005E6A4, 2, 2), (0x8005FB89, 0, 1), (0x8005F7D8, beats, 2),
                        (0x80173000, 0, 1), (0x8005FBE8, s0, 4), (0x8005FBEC, s1, 4)):
            add(a, v, n)
        rets['Actor_GetAnimStatus'] = [1, 1]
    elif k == 2:                                       # Practice announcer at its thresholds
        sc = beats * rng.choice([15000, 21000]) // 256 + rng.choice([-1, 0, 0, 1])
        for a, v, n in ((0x8005E7B8, 1, 4), (0x8005E7BC, rng.choice([4, 5]), 4), (0x8005F7C8, 1, 1),
                        (0x8005FC07, 0, 1), (0x801CC508, 0, 1), (0x8005E6A4, 3, 2), (0x8005FBB8, side, 1),
                        (0x8005F7D8, beats, 2), (0x8005FBE8 + 4 * side, sc, 4)):
            add(a, v, n)
    elif k == 3:                                       # Practice replay with a due entry
        i = rng.randrange(0, 10)
        for a, v, n in ((0x8005E7B8, 2, 4), (0x8005E7BC, 1, 4), (rec + 0x800, i + rng.randrange(1, 3), 4),
                        (rec + 0x804, i, 4), (rec + 8 * i, 50, 2), (0x8008A354, 1000, 4),
                        (rec + 8 * i + 2, rng.choice([0xFFFF, 0x8000, 5, 0x120]), 2)):
            add(a, v, n)
    # second batch: XA start, beat waits, Hiro's voices, the tier, VS, the fades' arguments
    add(0x8008A308, rng.randrange(40), 1)                           # g_SceneStage
    add(0x8005F7C0, rng.choice([0, 1, 2, 6, 10, rng.randrange(0, 400)]), 2)   # g_BeatIndex
    add(0x8005FBCC, rng.randrange(0, 40), 2)                        # g_ChartIntroBeats
    add(0x8005FBDA, rng.randrange(0, 40), 2)                        # g_BeatAheadIndex
    add(0x8005FCA2, rng.randrange(0, 400), 2)                       # g_ChartTotalBeats
    add(0x8005FB72, rng.randrange(2), 1)                            # g_HypeVoiceDone
    add(0x801E53C7, rng.randrange(2), 1)
    add(0x8005FBDE, rng.choice([0, 1, 2, 3]), 1)                    # g_TurnOwner
    add(0x8005F7C2, rng.choice([0xFFFF, 0x101, 0x4C00]), 2)        # g_QueuedBeatSound
    add(0x8005FBA4, rng.randrange(1 << 32), 4)
    for s in range(2):
        add(ACTOR[s] + 4, rng.choice([8, 8, rng.randrange(18)]), 1)   # Hiro is id 8
    add(0x80173000, rng.choice([6, 6, 0, 11, 3]), 1)                # stage 6 for Hiro's pair
    # a0: a side (Hiro_PlayVoice, Tier_Update) or a fade's duration; a1/a2: the fades' target/end bytes
    regs = {R.UC_MIPS_REG_A0: rng.randrange(2), R.UC_MIPS_REG_A1: rng.randrange(256), R.UC_MIPS_REG_A2: rng.randrange(256)}
    return dict(mem=mem, rets=rets, regs=regs), [rng.choice([0, 64, rng.randrange(0, 32768)]) for _ in range(8)]


class MatchFlowDifferential(LampMeterDifferential):
    """GameFlow_Update, the match-end and Fever steps, Practice_Update and LoopSfx_UpdateFade against
    match_flow.c, each at its native entry."""
    state = staticmethod(flow_state)
    entries = (0x80096E04, 0x800988CC, 0x80098F04, 0x80099190, 0x8009E5D0, 0x80097834,
               0x80096A58, 0x800976E4, 0x80097778, 0x800977B4, 0x800977F4, 0x80097AAC, 0x80097B14, 0x800986A8,
               0x80098740, 0x80098834, 0x80098864, 0x80098894, 0x8009D65C, 0x8009D7B8)

    def test_mutations_are_detected(self):
        src = T.MATCH_FLOW.read_text()
        for old, new in [('g_ContinueTimer = 120;', 'g_ContinueTimer = 121;'),
                         ('if (d < 1000) g_FeverMode = 2;', 'if (d < 999) g_FeverMode = 2;'),
                         ('g_FlowStep = g_GameType == 1 && g_ActiveSide != g_MatchWinner - 1 ? 8 : 9;',
                          'g_FlowStep = g_GameType == 1 ? 8 : 9;'),
                         ('if (g_ChartFirstBeatFrame < 0xB5)', 'if (g_ChartFirstBeatFrame < 0xB4)'),
                         ('threshold(g_ChartScoringBeats, 21000)', 'threshold(g_ChartScoringBeats, 21001)'),
                         ('if (g_ChallengerFlag > 0x5F)', 'if (g_ChallengerFlag > 0x5E)'),
                         ('        if (t >= half) {', '        if (t > half) {'),
                         ('if ((s16)e[1] >= 0) {', 'if (1) {')]:
            with self.subTest(old[:30]):
                self.assertIn(old, src)
                path = T.MATCH_FLOW.with_name('match_flow_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.MATCH_FLOW: path})
                    found = None
                    for e, (a, _) in zip(self.entries, self.pairs):
                        found = found or self.compare(a, Machine(compiled, self.main, entry=e, stop=RET), 3000, 5)
                    self.assertIsNotNone(found, f'mutation not detected: {new[:40]}')
                finally:
                    path.unlink(missing_ok=True)


def pause_state(rng):
    """Pause_CheckOpen / Pause_UpdateMenu: pads (incl. both up and down), pad status, pause flag, choice."""
    st, _ = practice_state(rng)
    mem = st['mem']
    for s in range(2):
        mem.append((0x8005FD60 + s * 8 + 2, rng.choice([0, 0x800, 0x40, 0x1000, 0x4000, 0x5000, 0x1840,
                                                       rng.randrange(0x10000)]), 2))
    mem.append((0x8006EE8C, rng.choice([1, 2]), 4))
    mem.append((0x8005E7C0, rng.choice([0, 5, 100]), 4))
    return dict(mem=mem), []


class RetryMenuDifferential(LampMeterDifferential):
    """Pause_CheckOpen (8009747C) and Pause_UpdateMenu (8009752C) against retry_menu.c (with
    Pad_ReadPressedCheckConnected run inside them)."""
    state = staticmethod(pause_state)
    entries = (0x8009747C, 0x8009752C)

    def test_mutations_are_detected(self):
        src = T.RETRY_MENU.read_text()
        for old, new in [('((st >> 12) == 4 || (st >> 12) == 7)', '((st >> 12) == 4)'),
                         ('*pressed = g_Pad[1] | g_Pad[5];', '*pressed = g_Pad[1];'),
                         ('g_FlowSubStep = 0;\n    RetryMenu_Draw', 'g_FlowSubStep = 1;\n    RetryMenu_Draw'),
                         ('Sfx_Play(0x10B, -1, -1, -1);', 'Sfx_Play(0x10C, -1, -1, -1);'),
                         ('if ((pressed & (first | second)) != (first | second))', 'if (1)')]:
            with self.subTest(old[:30]):
                self.assertIn(old, src)
                path = T.RETRY_MENU.with_name('retry_menu_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.RETRY_MENU: path})
                    found = None
                    for e, (a, _) in zip(self.entries, self.pairs):
                        found = found or self.compare(a, Machine(compiled, self.main, entry=e, stop=RET), 3000, 5)
                    self.assertIsNotNone(found, f'mutation not detected: {new[:40]}')
                finally:
                    path.unlink(missing_ok=True)


# Match_UpdateFrame's callees outside match_frame.c / match_judge.c, stubbed at their native entries.
FRAME_CALLEES = {0x8009752C: 'Pause_UpdateMenu', 0x80098740: 'Match_StartMusic', 0x80098834: 'Match_WaitIntroTime',
                 0x80098864: 'Match_WaitBeatIndex', 0x80098894: 'Match_WaitBeatPassed',
                 0x800988CC: 'MatchEnd_DecideWinner', 0x80098F04: 'MatchEnd_WaitIdleAndBranch',
                 0x8009901C: 'FeverTime_Begin', 0x80099190: 'FeverTime_Update', 0x80099270: 'Match_SetExitPhase',
                 0x80097C40: 'TimingGauge_BuildTimes', 0x80097B14: 'Hiro_PlayVoice', 0x80099280: 'Command_SelectNext',
                 0x800977B4: 'LoopSfx_FadeUp', 0x800977F4: 'LoopSfx_FadeDown', 0x800981D4: 'Hud_DrawCommandRow',
                 0x80098610: 'Hud_AddResetDrawMode', 0x80097AAC: 'Sfx_PlayQueuedOnBeat',
                 0x80093AD4: 'Hud_DrawMatchOverlay'}
CHART = 0x80176000            # test chart: total beats, intro beats, then section words
OTHER = 0x80176800            # second g_Actors words (shared Fever dance copies into them)


def frame_stubs(symbols):
    out = {**STUBS, **FRAME_CALLEES}
    for n in ('CE_TimingRead', 'CE_TimingCpu', 'CE_IntroHud'):
        out[symbols[n]] = n
    return out


def frame_state(rng):
    """Random state for the whole of Match_UpdateFrame: the D6 state (random_state) with beat times made
    strictly increasing (D4 divides by a beat's length; equal neighbours trap in both images), plus the
    phase step, pause, beat and section counters, a chart, hype, the CPU LEVEL overrides, Ready/GO,
    song end and Fever. Characters stay 0..17 (the command tables have 18 rows)."""
    st, rv = random_state(rng)
    mem = []
    beats = {}
    for a, v, n in st['mem']:
        if BEATS <= a < BEATS + 160:
            beats[(a - BEATS) // 2] = v
        else:
            mem.append((a, v, n))
    add = lambda a, v, n: mem.append((a, v, n))
    vals = [beats[i] for i in range(80)]
    for i in range(1, 80):
        if (vals[i] - vals[i - 1]) & 0xFFFF == 0:
            vals[i] += 1
    while len(vals) < 128:
        vals.append(vals[-1] + rng.choice([20, 25, 30, 32, 40, 1, 7]))
    add(BEATS - 2, (vals[0] - 7) & 0xFFFF, 2)
    for i, v in enumerate(vals):
        add(BEATS + 2 * i, v & 0xFFFF, 2)
    bar = next(v for a, v, n in mem if a == G['BarBeat'][0])
    bi = rng.choice([bar + 2, bar + 3, bar + 4, bar + 3, 0, 1, rng.randrange(0, 100)])
    add(0x8005F7C0, bi, 2)                                            # g_BeatIndex
    add(G['BeatAhead'][0], rng.choice([bi, bi + 1, bi + 2, 0, rng.randrange(0, 110)]), 2)
    add(0x8005FCA2, rng.choice([bi + 10, bi, bi - 1, 300]) & 0xFFFF, 2)  # g_ChartTotalBeats
    add(0x8005F7C4, rng.choice([0, 0, 0, 1]), 4)                      # g_XaWaitStart
    add(G['FlowStep'][0], rng.choice([2, 3, 3, 3, 3, 7, 7, 0, 1, 4, 4, 5, 6, 8, 9, 10, 0xFFFFFFFF]), 4)
    add(0x8005E7C0, rng.choice(range(8)), 4)                          # g_FlowSubStep
    add(0x8005FC07, rng.choice([0] * 9 + [1]), 1)                     # g_PauseActive
    add(0x8005F7C8, rng.choice([0, 1, 1, 1]), 1)                      # g_MatchMusicStarted
    add(0x8005FB52, rng.randrange(2), 1)                              # g_BonusLatched
    add(0x8005FBC5, rng.choice([0xFF, 0, 1, 2, 3, 0x80]), 1)          # g_LampMatchPlayers
    add(0x8005FBF4, rng.randrange(4), 1)                              # g_LampMatchLatched
    total, intro = rng.randrange(100, 400), rng.randrange(4, 17)
    add(CHART, total, 2)
    add(CHART + 2, intro, 2)
    for k in range(10):
        ty = rng.choice([0, 1, 2, 3, 3, 1, 2, 4])
        add(CHART + 4 + 2 * k, rng.choice([0xFFFF] + [(ty << 8) | rng.choice([4, 8, 12, 16, 2, 0, 6])] * 6), 2)
    add(0x8005FBC0, CHART + 4, 4)                                     # g_ChartSections
    add(0x8005FBAC, CHART + 4 + 2 * rng.choice([0, 0, 1, 2, 3, 4]), 4)  # g_ChartCursor
    add(0x8005FC0A, rng.choice([0, 4, 8, 12, 16, 2]), 1)              # g_NextSectionBeats
    add(0x8005FC09, rng.randrange(4), 1)                              # g_SectionTypeRaw
    add(0x8005FC15, rng.randrange(4), 1)                              # g_StealCount
    add(0x801CC4DA, rng.choice([0, 0, 1, 2]), 1)                      # g_StolenTurn
    add(0x8005FBA0, rng.randrange(256), 1)                            # g_SoloSectionCount
    add(0x8005FC02, rng.choice([0, 0, 0, 1]), 1)                      # g_MatchFinished
    add(0x8005FB72, rng.choice([0, 0, 1, 0xFF]), 1)                   # g_HypeVoiceDone
    add(0x8005FB70, rng.choice([0, 1, 2, 0xFF]), 1)                   # g_HypeLevel
    add(0x8005F7D8, rng.choice([rng.randrange(100, 400), 0, 300]), 2)  # g_ChartScoringBeats
    add(0x8005FC0E, rng.randrange(0x10000), 2)                        # g_BarStartFrame
    for a in (0x800527FC, 0x800527FD):                                # CE: DEBUG CPU LEVEL overrides
        add(a, rng.choice([0xFF, 0xFF, 0xFF, 0, 40, 80]), 1)
    for s in range(2):
        add(0x8005FBBC + s, rng.randrange(3), 1)                      # g_PlayerCommandMode
        add(ACTOR[s] + 4, rng.choice(list(range(18)) + [6, 7, 15, 11, 1, 2, 8, 0x0D, 0x11, 0x0A, 0x0E]), 1)
        add(ACTOR[s] + 5, rng.randrange(2), 1)
        add(ACTOR[s] + 3, rng.randrange(256), 1)
        for k in range(4):
            add(ACTOR[s] + 0x820 + 4 * k, rng.randrange(1 << 32), 4)
        add(0x80060E34 + 8 * s, rng.choice([0, OTHER + 0x900 * s]), 4)
        add(MS + s * 0x32 + 0x02, rng.choice(list(range(1, 43)) + list(range(50, 81))), 2)
        add(0x801CC4F8 + 2 * s, rng.randrange(0x10000), 2)            # g_ResultClip
        add(0x801CC4DC + s, rng.randrange(2), 1)                      # g_IntroPose
    stage = 0x80173000
    add(0x8008A2C8, stage, 4)
    add(stage, rng.choice([0, 1, 3, 5, 9, 10, 11, 11, 6]), 1)
    add(0x8005FC80, rng.choice([0xFF, 0xFF, 0, 1, 2, 3]), 1)          # g_ReadyGoStep
    add(0x801CC4DE, rng.randrange(3), 1)                              # g_ReadyGoSfxIndex
    add(0x801CC4E0, rng.choice([0, 100, 119, 120, 179, 180, 200]), 4)  # g_ReadyGoFrames
    add(0x8005FB61, rng.randrange(8), 1)                              # g_StagesCleared
    add(0x8005FBB0, rng.choice([0, 1, 2]), 1)                         # g_FeverMode
    add(0x8005FB89, rng.choice([1, 2, 1, 2, 0, 3]), 1)                # g_MatchWinner
    add(0x8008A31C, rng.choice(ACTOR), 4)                             # g_FeverDancer
    add(0x801EA08C, rng.choice([0, 1, 2]), 1)                         # g_Stage11Side
    add(0x801CC4E4, rng.choice([0, 30, 58, 59, 60, 100]), 4)          # g_FeverWaitFrames
    add(0x8006EE8C, rng.choice([1, 1, 2, 3]), 4)                      # g_FrameStep
    if rng.random() < .12:                  # a hit side hands over a solo turn; merge at its 16-beat limit
        b0 = rng.choice([4, 8])
        for a_, v, n in ((G['BeatsLeft'][0], 1, 2), (G['BeatAhead'][0], bar + 3, 2), (0x8005F7C0, bar + 3, 2),
                         (0x8005FCA2, 300, 2), (G['FlowStep'][0], 3, 4), (G['GameType'][0], rng.choice([0, 1, 2]), 2),
                         (G['SectionTurn'][0], rng.choice([0, 3]), 1), (0x8005FBAC, CHART + 4, 4),
                         (CHART + 4, (rng.choice([1, 2]) << 8) | b0, 2),
                         (CHART + 6, (rng.choice([1, 2, 3]) << 8) | (16 - b0 + rng.choice([-1, 0, 0, 1])), 2)):
            add(a_, v, n)
        h = rng.randrange(2)
        add(MS + 0x2E, h, 1)
        add(MS + 0x32 + 0x2E, h ^ 1, 1)
    if rng.random() < .15:                                            # READY at its frame threshold
        end = struct.unpack('<h', struct.pack('<H', vals[intro] & 0xFFFF))[0]
        add(G['XaClock'][0], (end - rng.choice([0x1E2, 0x1E3, 0x1E4, 0x1E5])) & 0xFFFFFFFF, 4)
        add(0x8005FC80, rng.choice([0, 1]), 1)
    st['mem'] = mem
    st['rets'] = {'Actor_GetAnimStatus': [rng.randrange(4) for _ in range(6)]}
    return st, rv


class MatchFrameDifferential(MatchJudgeDifferential):
    """The whole of Match_UpdateFrame (8009A058): native (retail with the CE words it carried) against
    match_frame.c with match_judge.c, both entered at 8009A058 and run to their return. Callees outside the
    two units are stubs at their native entries; all RAM, callee-saved registers and the ordered calls."""
    state = staticmethod(frame_state)

    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='match_frame_'))
        native, compiled, cls.main = images(cls.work)
        cls.stubs = frame_stubs(SYMBOLS)
        cls.native = Machine(native, cls.main, entry=T.FRAME[0], stop=RET, stubs=cls.stubs)
        cls.compiled = Machine(compiled, cls.main, entry=T.FRAME[0], stop=RET, stubs=cls.stubs)

    def test_mutations_are_detected(self):
        src = T.MATCH_FRAME.read_text()
        for old, new in [('g_SectionBeatsLeft + g_NextSectionBeats < 0x11', 'g_SectionBeatsLeft + g_NextSectionBeats < 0x10'),
                         ('        tier = 2;', '        tier = 1;'),
                         ('if (t < 0x1E4)', 'if (t < 0x1E3)'),
                         ('jt -= g_JudgeWindowGood;', 'jt -= g_JudgeWindowPerfect;'),
                         ('r % g_FeverClipCount[a[4]] + 0xA0;', 'r % g_FeverClipCount[a[4]] + 0xA1;'),
                         ('(g_FeverWaitFrames += g_FrameStep) < 0x3C', '(g_FeverWaitFrames += g_FrameStep) < 0x3D'),
                         ('g_ScorePanelPulse[1] = g_BonusBars[1] != 0;', ';'),
                         ('h1 &= cpu_override(1) == 0xFF;', 'h1 &= cpu_override(0) == 0xFF;'),
                         ('((st - 1) ^ ((n ^ 1) & 1)) + 1', '((st - 1) ^ (n & 1)) + 1'),
                         ('if (st != 0 && st != 5 && st != 3 && st != 0x0B)', 'if (st != 0 && st != 5 && st != 3)'),
                         ('g_FramesSinceAheadBeat = xa + 4;', 'g_FramesSinceAheadBeat = xa + 3;')]:
            with self.subTest(old[:30]):
                self.assertIn(old, src)
                path = T.MATCH_FRAME.with_name('match_frame_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.MATCH_FRAME: path})
                    mutant = Machine(compiled, self.main, entry=T.FRAME[0], stop=RET, stubs=frame_stubs(SYMBOLS))
                    problem = self.compare(self.native, mutant, 3000, 99)
                    self.assertIsNotNone(problem, f'mutation not detected: {new}')
                finally:
                    path.unlink(missing_ok=True)


def setup_stubs(symbols, native=False):
    """Callees of match_setup.c outside it: the CE meter reset (parked in the native image) and gauge
    scaling, the exe pad reset."""
    # ChartFor (song_charts, candidate merge 2026-11-20) is a pass-through here (jr ra keeps v0 = the table's chart):
    # the native image is retail Chart_Load, which reads the table itself; the ChartFor call is checked by
    # ChartLoadCallsChartFor below.
    return {**STUBS, 0x80012084: 'PadJudge_ResetSides', symbols['CE_TimingScale']: 'CE_TimingScale',
            (PARKED['Combat_ResetThenSelect'] if native else symbols['Combat_ResetThenSelect']): 'Combat_ResetThenSelect',
            0x80048F50: 'ChartFor'}


def setup_state(rng):
    """Match_ResetState and Cpu_AdvanceCommandInput: the D6 state (random lengths 0..7, variants 0..4,
    steps -1..7, levels), the CPU LEVEL overrides and g_CpuLevel, the beat position, the frame step and the
    one-shot flags; a0/a1 = one side's MatchSide/SideAnim."""
    st, rv = random_state(rng)
    mem = st['mem']
    add = lambda a, v, n: mem.append((a, v, n))
    for a in (0x800527FC, 0x800527FD):
        add(a, rng.choice([0xFF, 0xFF, 0, 40, 80]), 1)
    add(0x8005FB51, rng.randrange(256), 1)                            # g_CpuLevel
    add(0x8005FBB4, rng.randrange(1 << 32), 4)                        # g_BeatPosition
    add(0x8006EE8C, rng.choice([0, 1, 1, 2, 3]), 4)                   # g_FrameStep
    for a in (0x8005FC80, 0x8005FC81, 0x8005FBB0, 0x8005FC07, 0x8005FB53, 0x8005FBCA, 0x8005FC02, 0x8005FB52,
              0x8005FB89, 0x8005FB42, 0x8005FB43):
        add(a, rng.randrange(256), 1)
    side = rng.randrange(2)
    # variants as play makes them (0 = not chosen, then 1..count); a wild one indexes past the threshold
    # tables into code, which differs between the two images by construction
    add(MS + 0x32 * side + 0x31, rng.choice([0, 0, 1, 2, 3, 4]), 1)
    st['regs'] = {R.UC_MIPS_REG_A0: MS + 0x32 * side, R.UC_MIPS_REG_A1: SA + 0x24 * side}
    rv = [rng.choice([0, 1, 7, rng.randrange(0, 32768)]) for _ in range(8)]
    return st, rv


CHARTS = 0x80176000


def chart_state(rng):
    """Chart_Load: four test charts in g_ChartTable (header: first beat frame, duration, beats != 0, intro),
    a0 = one of them; the judgement windows and counters it resets hold random values."""
    st, rv = random_state(rng)
    mem = st['mem']
    add = lambda a, v, n: mem.append((a, v, n))
    for k in range(4):
        h = CHARTS + 0x40 * k
        add(0x8004F280 + 4 * k, h, 4)
        add(h, rng.choice([0, 100, 0xB4, rng.randrange(0x10000)]), 2)
        add(h + 2, rng.choice([rng.randrange(0, 0x8000), 30, 0xFFFF, rng.randrange(0x10000)]), 2)
        add(h + 4, rng.choice([rng.randrange(1, 400), 1, 0xFFFF, 0x8000, rng.randrange(1, 0x10000)]), 2)
        add(h + 6, rng.randrange(0, 40), 2)
    for a in (0x8005FB44, 0x8005FB54, 0x8005FB5A, 0x8005FBCC, 0x8005FC0E, 0x8005FBBC):
        add(a, rng.randrange(0x10000), 2)
    for a in (0x8005FBA0, 0x8005FC0A, 0x8005FB5C, 0x8005FBF5, 0x8005FBF6, 0x8005FB40, 0x8005FBC9):
        add(a, rng.randrange(256), 1)
    st['regs'] = {R.UC_MIPS_REG_A0: rng.randrange(4)}
    return st, rv


class MatchSetupDifferential(LampMeterDifferential):
    """Match_ResetState (80099748) and Cpu_AdvanceCommandInput (80099DC0) against match_setup.c, each at its
    native entry (the native with the CE words they carried). All RAM, callee-saved registers, calls."""
    state = staticmethod(setup_state)
    entries = (0x80099748, 0x80099DC0)
    source = T.MATCH_SETUP if hasattr(T, 'MATCH_SETUP') else None
    mutations = [('p->attack_stock = 2;', 'p->attack_stock = 3;'),
                 ('p->cpu_level = o != 0xFF ? o : level;', 'p->cpu_level = level;'),
                 ('for (o = 0; o < 13; o++)', 'for (o = 0; o < 12; o++)'),
                 ('rand() % ((cmd->cpu_level + 50) * 8) <= 0', 'rand() % ((cmd->cpu_level + 51) * 8) <= 0'),
                 ('static const u8 cpu_rows[6] = {0, 4, 12, 16, 28, 44};', 'static const u8 cpu_rows[6] = {0, 4, 12, 16, 28, 43};'),
                 ('if (st < 0 || st >= len - 1 || len < 2)', 'if (st < 0 || st >= len || len < 2)')]

    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='match_setup_'))
        native, compiled, cls.main = images(cls.work)
        cls.pairs = [(Machine(native, cls.main, entry=e, stop=RET, stubs=setup_stubs(SYMBOLS, True)),
                      Machine(compiled, cls.main, entry=e, stop=RET, stubs=setup_stubs(SYMBOLS))) for e in cls.entries]

    def test_mutations_are_detected(self):
        src = self.source.read_text()
        for old, new in self.mutations:
            with self.subTest(old[:30]):
                self.assertIn(old, src)
                path = self.source.with_name(self.source.stem + '_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {self.source: path})
                    found = None
                    for e, (a, _) in zip(self.entries, self.pairs):
                        found = found or self.compare(a, Machine(compiled, self.main, entry=e, stop=RET,
                                                                 stubs=setup_stubs(SYMBOLS)), 3000, 5)
                    self.assertIsNotNone(found, f'mutation not detected: {new[:40]}')
                finally:
                    path.unlink(missing_ok=True)


class ChartLoadDifferential(MatchSetupDifferential):
    """Chart_Load (8009999C) against match_setup.c's Chart_Read (TimingGauge_BuildTimes runs natively in both)."""
    state = staticmethod(chart_state)
    entries = (0x8009999C,)
    mutations = [('int i, acc = beats / 2;', 'int i, acc = beats / 2 + 1;'),
                 ('g_JudgeWindowGood = 5;', 'g_JudgeWindowGood = 6;'),
                 ('g_ChartScoringBeats = beats - intro;', 'g_ChartScoringBeats = beats;'),
                 ('g_BarJudgeOffset = g_BeatTimes[3] - g_BeatTimes[0];', 'g_BarJudgeOffset = g_BeatTimes[3];')]


class ChartLoadCallsChartFor(unittest.TestCase):
    """Chart_Read asks ChartFor (a0 = chart, v0 = g_ChartTable[chart]) and loads the chart it returns: here ChartFor
    returns another header (and records a0), whose values must land in the chart globals."""
    def test_uses_chart_for(self):
        import random
        import song_charts
        self.assertEqual(song_charts.chart_for_address(), 0x80048F50, 'ChartFor moved: update match_setup.c')
        _, compiled, main = images(Path(tempfile.mkdtemp(prefix='chart_for_')))
        own = 0x801F0000
        # lui v0, 0x801F / lui at, 0x801F / jr ra / sw a0, 0x10(at)
        stub = struct.pack('<4I', 0x3C02801F, 0x3C01801F, 0x03E00008, 0xAC240010)
        stubs = {k: v for k, v in setup_stubs(SYMBOLS).items() if v != 'ChartFor'}
        m = Machine(compiled, main, entry=0x8009999C, stop=RET, stubs=stubs, extra={0x80048F50: stub})
        for seed in range(8):
            st, rv = chart_state(random.Random(seed))
            st['mem'] += [(own, 7, 2), (own + 2, 4000, 2), (own + 4, 200, 2), (own + 6, 8, 2)]
            m.run(st, rv)
            self.assertEqual(m.r(own + 0x10, 4), st['regs'][R.UC_MIPS_REG_A0], 'ChartFor got the chart index')
            self.assertEqual((m.r(0x8005FB5A, 2, True), m.r(0x8005FB44, 2, True), m.r(0x8005F7D8, 2, True)),
                             (7, 4000, 192), 'the chart ChartFor returned was loaded')


def load_stubs(symbols):
    """Callees of match_load.c: exe scene and sound routines and the Game Flow natives at their entries."""
    return {**STUBS, 0x80093954: 'Hud_ResetMatchState', 0x800356F8: 'Xa_Stop', 0x8002CA20: 'Frame_ResetGraphics',
            symbols['CE_SongTitle_Load']: 'CE_SongTitle_Load', 0x80033324: 'Scene_LoadStep', 0x80013E50: 'Camera_InitMatch',
            0x80029088: 'Actor_BindData', 0x80099748: 'Match_ResetState', 0x800976E4: 'LoopSfx_StartPair',
            0x8002D8D8: 'CE_DebugScene_LoadStep'}


def load_state(rng):
    """VsMatch_LoadScene / Practice_LoadScene: every step (and others), retry, active side, characters and
    costumes, stage ids including the remapped ones (>= 12), actors and work buffers, the load poll result.
    Match_Prepare (1P, 2026-11-19): Heat's CE costumes 2..5, route ids 12, 19 (Frida) and 20 (Hamm), the campaign
    route (index, node, node states: secret encounters), command modes and the CE stage marker (bit 7 set or not,
    ids above 12). The exe CE helpers Match_Prepare calls run for real in the main image."""
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    add(0x8005E7BC, rng.choice([0, 0, 1, 2, 3, 3, 4, 0xFFFFFFFF]), 4)
    add(0x8005E7B8, rng.randrange(3), 4)
    add(0x8005E7C0, rng.randrange(4), 4)
    add(0x8005FC92, rng.choice([0, 0, 1, 0xFF]), 1)
    add(0x8005FBB8, rng.choice([0, 1, 1, 0xFF]), 1)
    for k in range(2):
        add(0x8005FB90 + 4 * k, rng.choice([0, 0, 2, 5, 8, 12, 19, 20, 21, 25, rng.randrange(40)]), 4)
        add(0x8005FBBC + k, rng.randrange(3), 1)
        add(0x8005FB58 + k, rng.randrange(6), 1)
        add(0x80060E30 + 8 * k, ACTOR[k], 4)
        add(0x80060E34 + 8 * k, OTHER + 0x900 * k, 4)
        add(0x80060E40 + 4 * k, 0x80178000 + 0x1000 * k, 4)
        add(0x8008A318 + k, rng.randrange(256), 1)
        add(0x8005E2E8 + 0x24 * k + 0x18, rng.randrange(0x10000), 2)
    add(0x8005FB56, rng.choice([0, 5, 11, 12, 13, 15, 17, 18, rng.randrange(20)]), 2)
    stage = 0x80173000
    add(0x8008A2C8, stage, 4)
    add(stage, rng.randrange(20), 1)
    for a in (0x8006EE78, 0x8005E6CC, 0x8005F7C4, 0x801CC500):
        add(a, rng.randrange(1 << 32), 4)
    add(0x8005F7C8, rng.randrange(256), 1)
    route, node = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, rng.randrange(10)]), rng.randrange(17)
    add(0x8005FB50, route, 1)                                                      # route index
    add(0x8005FC7C, node, 1)                                                       # route node
    if rng.random() < 0.7:                                                         # the node's value: stages, the
        add(0x800526AC + route * 17 + node, rng.choice([0, 3, 11, 12, 15, 18, 19, 20, 25, 126, 127, 128, 200,
                                                        rng.randrange(256)]), 1)   # aliases, Frida 19, Hamm 20, markers
    for k in range(17):
        add(0x8005FB78 + k, rng.choice([0, 0, 1, 2, 3]), 1)                          # node states (>= 2 secret)
    add(0x8002ED49, rng.choice([0, 0, 0x80 | rng.randrange(13), 0x8D, 0x80 | rng.randrange(128), rng.randrange(256)]), 1)
    add(0x8005FC0C, rng.randrange(256), 1)                                         # CONTINUE count
    return dict(mem=mem, rets={'Scene_LoadStep': [rng.choice([0, 1]), rng.choice([0, 0, 1])],
                               'CE_DebugScene_LoadStep': [rng.choice([0, 1]), rng.choice([0, 0, 1])]}), []


class SceneLoadDifferential(MatchSetupDifferential):
    """VsMatch_LoadScene (80099B5C), Practice_LoadScene (8009D824) and Match_Prepare (800962F4, 1P) against
    match_load.c's shared body."""
    state = staticmethod(load_state)
    entries = (0x80099B5C, 0x8009D824, 0x800962F4)
    source = T.MATCH_LOAD if hasattr(T, 'MATCH_LOAD') else None
    mutations = [('if ((u32)k < 7)', 'if ((u32)k < 8)'),
                 ('? g_PlayerCharacter[s] + (g_PlayerCostume[s] << 5) : 0xFF;', '? g_PlayerCharacter[s] + (g_PlayerCostume[s] << 4) : 0xFF;'),
                 ('u8 *rec = g_SideWorkBuffer[(s8)(g_ActiveSide ^ 1)];', 'u8 *rec = g_SideWorkBuffer[(s8)g_ActiveSide];'),
                 ('Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[0].obj);', 'Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[1].obj);'),
                 ('            g_ContinueCount = -1;', '            g_ContinueCount = 0;'),
                 ('    if ((u32)(v - 19) < 109)', '    if ((u32)(v - 19) < 108)'),
                 ('    if (mine == 0 && g_PlayerCostume[me] >= 2)', '    if (mine == 0 && g_PlayerCostume[me] >= 3)'),
                 # the helper call's costume base (2026-11-20): one side off writes the wrong side's costume
                 ('register u8 *v0 __asm__("$2") = &g_PlayerCostume[0];',
                  'register u8 *v0 __asm__("$2") = &g_PlayerCostume[1];'),
                 ('(m & 0x7F) < 13 ? m & 0x7F : 0', '(m & 0x7F) < 14 ? m & 0x7F : 0'),
                 ('            g_FlowStep = 3;\n            return;', '            g_FlowStep = 2;\n            return;')]

    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='scene_load_'))
        native, compiled, cls.main = images(cls.work)
        cls.pairs = [(Machine(native, cls.main, entry=e, stop=RET, stubs=load_stubs(SYMBOLS)),
                      Machine(compiled, cls.main, entry=e, stop=RET, stubs=load_stubs(SYMBOLS))) for e in cls.entries]

    def test_mutations_are_detected(self):
        src = self.source.read_text()
        for old, new in self.mutations:
            with self.subTest(old[:30]):
                self.assertIn(old, src)
                path = self.source.with_name(self.source.stem + '_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {self.source: path})
                    found = None
                    for e, (a, _) in zip(self.entries, self.pairs):
                        found = found or self.compare(a, Machine(compiled, self.main, entry=e, stop=RET,
                                                                 stubs=load_stubs(SYMBOLS)), 3000, 5)
                    self.assertIsNotNone(found, f'mutation not detected: {new[:40]}')
                finally:
                    path.unlink(missing_ok=True)


class RelinkedDifferential(MatchJudgeDifferential):
    """The same comparison on two BUILT images after the CE relink: the native D6 of a reference
    image (BAG2_D6_NATIVE_BUILD, default the candidate) against the compiled D6 of a test image
    (BAG2_D6_BUILD). State is written at relinked addresses (relayout.linked), so a global the relink
    failed to move in the compiled code shows up as a difference."""
    @classmethod
    def setUpClass(cls):
        import relayout
        native_dir = Path(os.environ.get('BAG2_D6_NATIVE_BUILD', T.ROOT / 'BAG2_build/candidate'))
        compiled_dir = os.environ.get('BAG2_D6_BUILD')
        if not compiled_dir:
            raise unittest.SkipTest('set BAG2_D6_BUILD to a built image with match_judge.c')
        (ga, ma), (gb, mb) = built_images(native_dir, Path(compiled_dir))
        L = lambda a: relayout.linked(a)
        w = struct.unpack_from('<I', ga, 0x8009AD80 - GF_BASE)[0]      # native: lw v0, lo(s6) = g_XaClock
        assert w >> 16 == 0x8EC2, f'{w:08X}'
        s6 = L(0x8008A354) - (((w & 0xFFFF) ^ 0x8000) - 0x8000)
        cls.work = Path(tempfile.mkdtemp(prefix='match_judge_built_'))
        cls.main = mb
        cls.new_state = json.loads((T.RECEIPT).read_text())['symbols']
        cls.native = Machine(ga, ma, L, s6)
        # 2026-11-18 on: the compiled image has no D6 stub (match_frame.c calls Match_JudgeBar)
        stub = struct.unpack_from('<I', gb, T.D6_STUB - GF_BASE)[0] == 0x02402021
        cls.compiled = Machine(gb, mb, L, s6) if stub else Machine(
            gb, mb, L, s6, stop=TRAMPOLINE_END, entry=TRAMPOLINE, extra=trampoline(cls.new_state['Match_JudgeBar']))
        cls.relinked = True

    def test_mutations_are_detected(self):
        self.skipTest('mutations are checked on the prelink images')


class RelinkedCommandSelect(CommandSelectDifferential):
    """Command_SelectNext on two built, relinked images (as RelinkedDifferential). The command-table
    rows are written at the tables' relinked homes (tools/native_tables.py)."""
    @classmethod
    def setUpClass(cls):
        import relayout, native_tables as N
        N.layout()
        homes = {t.old: t.new for t in N.TABLES if t.name in ('CommandTableShort', 'CommandTableLong')}
        def L(a):
            for old, new in homes.items():
                if old <= a < old + 18 * 4 * 2 * 4:
                    return new + (a - old)
            return relayout.linked(a)
        native_dir = Path(os.environ.get('BAG2_D6_NATIVE_BUILD', T.ROOT / 'BAG2_build/candidate'))
        compiled_dir = os.environ.get('BAG2_D6_BUILD')
        if not compiled_dir:
            raise unittest.SkipTest('set BAG2_D6_BUILD to a built image with command_select.c')
        (ga, ma), (gb, mb) = built_images(native_dir, Path(compiled_dir))
        cls.work = Path(tempfile.mkdtemp(prefix='command_select_built_'))
        cls.main = mb
        cls.native = Machine(ga, ma, L, entry=0x80099280, stop=RET)
        cls.compiled = Machine(gb, mb, L, entry=0x80099280, stop=RET)

    def test_mutations_are_detected(self):
        self.skipTest('mutations are checked on the prelink images')


class RelinkedRoutines(unittest.TestCase):
    """LampMeter, Practice screens and the letter jitter on two built, relinked images (native from
    BAG2_D6_NATIVE_BUILD, default the candidate; compiled from BAG2_D6_BUILD)."""
    compare = MatchJudgeDifferential.compare

    @classmethod
    def setUpClass(cls):
        import relayout
        compiled_dir = os.environ.get('BAG2_D6_BUILD')
        if not compiled_dir:
            raise unittest.SkipTest('set BAG2_D6_BUILD to a built image with the rebuilt routines')
        native_dir = Path(os.environ.get('BAG2_D6_NATIVE_BUILD', T.ROOT / 'BAG2_build/candidate'))
        (cls.ga, cls.ma), (cls.gb, cls.mb) = built_images(native_dir, Path(compiled_dir))
        cls.L = staticmethod(lambda a: relayout.linked(a))

    def test_routines(self):
        for state, entries in ((lamp_state, (0x8008FA3C, 0x800905B8, 0x8008F864)), (practice_state, (0x8009DB04, 0x8009DDE0)),
                               (popup_state, (0x80091C00,)), (popups_state, (0x80093AD4, 0x80093954)),
                               (pause_state, (0x8009747C, 0x8009752C)),
                               (flow_state, (0x80096E04, 0x800988CC, 0x80098F04, 0x80099190, 0x8009E5D0, 0x80097834))):
            for e in entries:
                with self.subTest(hex(e)):
                    self.state = staticmethod(state)
                    a = Machine(self.ga, self.ma, self.L, entry=e, stop=RET)
                    b = Machine(self.gb, self.mb, self.L, entry=e, stop=RET)
                    problem = self.compare(a, b, STATES, 31)
                    self.assertIsNone(problem, problem)


class RelinkedFrameAndSetup(unittest.TestCase):
    """Match_UpdateFrame and the three setup routines on two built, relinked images (native from
    BAG2_D6_NATIVE_BUILD, default the candidate; compiled from BAG2_D6_BUILD). Each image's CE callees are
    stubbed where that image calls them (the native image's jal words; the compiled image's receipt)."""
    compare = MatchJudgeDifferential.compare

    @classmethod
    def setUpClass(cls):
        import relayout
        compiled_dir = os.environ.get('BAG2_D6_BUILD')
        if not compiled_dir:
            raise unittest.SkipTest('set BAG2_D6_BUILD to a built image with match_frame.c and match_setup.c')
        native_dir = Path(os.environ.get('BAG2_D6_NATIVE_BUILD', T.ROOT / 'BAG2_build/candidate'))
        (cls.ga, cls.ma), (cls.gb, cls.mb) = built_images(native_dir, Path(compiled_dir))
        cls.L = staticmethod(lambda a: relayout.linked(a))
        cls.new_state = json.loads(T.RECEIPT.read_text())['symbols']

    def target(self, a):
        w = struct.unpack_from('<I', self.ga, a - GF_BASE)[0]
        assert w >> 26 == 3, f'{a:08X}: {w:08X} is not a jal'
        return 0x80000000 | (w & 0x3FFFFFF) << 2

    def run_pair(self, state, entry, native_stubs, compiled_stubs):
        self.state = staticmethod(state)
        a = Machine(self.ga, self.ma, self.L, entry=entry, stop=RET, stubs=native_stubs)
        b = Machine(self.gb, self.mb, self.L, entry=entry, stop=RET, stubs=compiled_stubs)
        return self.compare(a, b, STATES, 41)

    def test_frame(self):
        rs = self.new_state
        native = {**STUBS, **FRAME_CALLEES, self.target(0x8009AC6C): 'CE_TimingRead', self.target(0x8009AC88): 'CE_TimingCpu',
                  self.target(T.INTRO_BLOCK[0]): 'CE_IntroHud', self.target(0x8009C5EC): 'CE_TimingNext'}
        compiled = {**STUBS, **FRAME_CALLEES, **{rs[n]: n for n in ('CE_TimingRead', 'CE_TimingCpu', 'CE_IntroHud', 'CE_TimingNext')}}
        problem = self.run_pair(frame_state, T.FRAME[0], native, compiled)
        self.assertIsNone(problem, problem)

    def test_setup(self):
        rs = self.new_state
        # The reference image may predate the meter: its reset call site then calls Command_SelectNext.
        native = {**STUBS, 0x80012084: 'PadJudge_ResetSides', self.target(0x80099958): 'Combat_ResetThenSelect',
                  self.target(0x80099B20): 'CE_TimingScale'}
        compiled = {**STUBS, 0x80012084: 'PadJudge_ResetSides', rs['Combat_ResetThenSelect']: 'Combat_ResetThenSelect',
                    rs['CE_TimingScale']: 'CE_TimingScale'}
        for state, entry in ((setup_state, 0x80099748), (setup_state, 0x80099DC0), (chart_state, 0x8009999C)):
            with self.subTest(hex(entry)):
                problem = self.run_pair(state, entry, native, compiled)
                self.assertIsNone(problem, problem)

    def test_scene_load(self):
        rs = self.new_state
        for entry, site in ((0x80099B5C, 0x80099C14), (0x8009D824, 0x8009D8D4)):
            with self.subTest(hex(entry)):
                native = {**load_stubs(rs), self.target(site): 'CE_SongTitle_Load'}
                problem = self.run_pair(load_state, entry, native, load_stubs(rs))
                self.assertIsNone(problem, problem)


if __name__ == '__main__':
    unittest.main(verbosity=2)
