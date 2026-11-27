"""prove_exe units: GameFlow_FinishMatch 80096A94 and GameFlow_Init 800972BC (decomp/game_flow/flow/game_flow_finish.c),
NEW CE 2026-11-27.

    python tools/prove_exe.py --units GameFlow_FinishMatch,GameFlow_Init --states 1000 --modes retail,ce,final

Game Flow routines run like executable ones (prove_exe loads Game Flow at 8008F6C0 in every image). The CE versions
are the enabled C of decomp/game_flow/c_build/debug_match.c (FinishMatch) and the in-place STAGE SKIP loop of
tools/options_menus/debug_page.py (Init); the final link only relocates both.

States (globals at their Studio addresses; the runner maps them for the disc): every way out of FinishMatch -- the
Debug Stage Select marker (CE_DebugMode 8002ED48 == 3, also 1 / 2 / other), the VS challenger, a win on the final
nodes 7 / 12 / 16, a win through each branch row (nodes 2, 4, 9; flag A / flag B combinations), a plain node advance,
node 9 reached with the route cleared or not and the secret character locked or not, a loss with retry and without
(score above / below the save's threshold). g_ActiveSide is sometimes -1 / 2, g_RouteIndex sometimes >= 0x80 (the
retail lb vs the CE lbu), the branch table and the secret table are sometimes randomized (record indexes into the
neighbouring route bytes). Final mode adds CE ids 19..40 as secret characters with their unlock bytes. Init: the 18
clear flags all set (nonzero values other than 1, so the CE store of the flag byte shows), one or more clear, the
STAGE SKIP byte 0 / 1 / other (raw 800527FE in final mode, where the relink map would move it).

Stubs (arguments recorded): Frame_EndCleanup 8002C9CC, Match_StopAudio 80096A58, Campaign_RecordClearUnlocks 800968CC
(writes the save block in the game: a stub here), Sfx_StopAll 8002CF88, Match_ReplayReset 80031E70 (tail call in CE),
Song_StageClear 8004BF60 (CE; installed by the final link), Sound_SetReverb 8002D494.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'decomp/game_flow/flow/game_flow_finish.c'

GLOBAL_STATE, FLOW_PHASE, FLOW_STEP, FLOW_SUB = 0x8005E7B4, 0x8005E7B8, 0x8005E7BC, 0x8005E7C0
GAME_TYPE, UNK_E6CC, XA_WAIT, MUSIC = 0x8005E6A4, 0x8005E6CC, 0x8005F7C4, 0x8005F7C8
CHALLENGER, WINNER, TOTAL, SCORE, SIDE = 0x8005FB71, 0x8005FB89, 0x8005FBA4, 0x8005FBE8, 0x8005FBB8
LAMP, FEVER, CMD_MODE, FLAG_A = 0x8005FBC5, 0x8005FBB0, 0x8005FBBC, 0x8005FBD8
NODE, CPU, CLEARED_N, TAKEN, NODE_STATE, ROUTE = 0x8005FC7C, 0x8005FB51, 0x8005FB61, 0x8005FB4E, 0x8005FB78, 0x8005FB50
BRANCHES, SECRETS = 0x8009EC80, 0x8009EC70
SAVE = 0x8004F650
ROUTE_CLEARED, UNLOCK_BY_ID, SAVE_CLEARED, THRESHOLD = SAVE + 0x31, SAVE + 0x0D, SAVE + 0x1F, SAVE + 0x7C
RETRY = 0x8005FC92
EXIT_STATE, EXIT_NEXT, EXIT_MODE, NEXT_STATE, NEXT_MODE = 0x80060A40, 0x80060A44, 0x80060A48, 0x80060CC0, 0x80060CC4
SKIP_ENABLED = 0x801CC4D4
CE_DEBUG_MODE = 0x8002ED48
STAGE_SKIP = 0x800527FE                       # raw on the disc (addressed 0x80052840 - 0x42)

IMAGE_BRANCHES = bytes.fromhex('020308000001000004050a0100010000090a0d0101020000')
IMAGE_SECRETS = bytes.fromhex('100d0f11ffff0dff100cff0f11ff0eff')


def finish_state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    r32 = lambda: rng.randrange(1 << 32)
    for a in (GLOBAL_STATE, FLOW_PHASE, FLOW_STEP, FLOW_SUB, EXIT_STATE, EXIT_NEXT, NEXT_STATE):
        add(a, rng.choice([2, r32()]), 4)
    add(EXIT_MODE, rng.randrange(256), 1)
    add(NEXT_MODE, rng.randrange(256), 1)
    add(GAME_TYPE, rng.choice([1, 2, rng.randrange(1 << 16)]), 2)
    add(CE_DEBUG_MODE, rng.choice([0, 0, 0, 0, 3, 3, 1, 2, rng.randrange(256)]), 1)
    add(CE_DEBUG_MODE + 1, rng.randrange(256), 1)
    add(CHALLENGER, rng.choice([0] * 6 + [1, 0x60, 0x80, rng.randrange(256)]), 1)
    side = rng.choice([0, 1] * 4 + [0xFF, 2])
    add(SIDE, side, 1)
    ss = side - 256 if side >= 128 else side
    add(WINNER, rng.choice([(ss + 1) & 0xFF] * 6 + [0, ((ss ^ 1) + 1) & 0xFF, rng.randrange(256)]), 1)
    for k in range(-1, 3):
        add(SCORE + 4 * k, rng.choice([0, rng.randrange(100000), r32()]), 4)
    total = rng.choice([0, rng.randrange(200000), r32()])
    add(TOTAL, total, 4)
    add(THRESHOLD, rng.choice([100000, total, (total + rng.randrange(-50000, 50000)) & 0xFFFFFFFF, r32()]), 4)
    add(LAMP, rng.choice([0, 1, 2, 0xFF, 0x80, rng.randrange(256)]), 1)
    add(FEVER, rng.choice([0, 0, 1, rng.randrange(256)]), 1)
    add(CMD_MODE, rng.randrange(1 << 16), 2)
    add(CMD_MODE + 2, rng.choice([0, 0, 1, 1, rng.randrange(256)]), 1)
    add(FLAG_A, rng.choice([0, 0, 1, rng.randrange(256)]), 1)
    add(NODE, rng.choice([0, 1, 2, 2, 3, 4, 4, 5, 6, 7, 8, 8, 8, 9, 9, 10, 11, 12, 13, 14, 15, 16, 17,
                          rng.randrange(256)]), 1)
    add(CPU, rng.randrange(256), 1)
    add(CLEARED_N, rng.randrange(256), 1)
    for k in range(0x20):                               # the branch records and the route bytes beside them
        if TAKEN + k not in (ROUTE, CPU, CLEARED_N):
            add(TAKEN + k, rng.randrange(256), 1)
    for k in range(0x20):
        if NODE_STATE + k != WINNER:
            add(NODE_STATE + k, rng.randrange(4), 1)
    add(ROUTE, rng.choice([0, 1, 2, 3, 0, 1, 2, 3, 4, rng.randrange(0x80, 0x100), rng.randrange(256)]), 1)
    if rng.random() < 0.25:                             # randomized branch rows (records into neighbouring bytes)
        rows = bytearray()
        for _ in range(3):
            rows += bytes([rng.choice([2, 4, 8, 9, rng.randrange(20)]), rng.choice([9, rng.randrange(20)]),
                           rng.choice([9, rng.randrange(20)]), rng.choice([0, 1, 2, 3, rng.randrange(8)]),
                           rng.randrange(256), rng.randrange(256), 0, 0])
        add(BRANCHES, int.from_bytes(rows, 'little'), 24)
    else:
        add(BRANCHES, int.from_bytes(IMAGE_BRANCHES, 'little'), 24)
    if rng.random() < 0.25:
        add(SECRETS, int.from_bytes(bytes(rng.choice([10, 13, 15, 16, 17, rng.randrange(256)]) for _ in range(16)),
                                    'little'), 16)
    else:
        add(SECRETS, int.from_bytes(IMAGE_SECRETS, 'little'), 16)
    for r in range(5):
        add(ROUTE_CLEARED + r, rng.choice([0, 1, 1, rng.randrange(256)]), 1)
    for c in range(10, 18):                             # unlock[c - 10] (+0x17..+0x1E)
        add(UNLOCK_BY_ID + c, rng.choice([0, 0, 1, rng.randrange(256)]), 1)
    add(RETRY, rng.choice([0, 0, 1, 0x80, rng.randrange(256)]), 1)
    return dict(mem=mem, args=[], clobber=[rng.randrange(1 << 32) for _ in range(12)])


def finish_final_extra(rng, st):
    """CE ids as secret characters (19..40) with their unlock bytes at the disc's addresses; the marker raw."""
    import prove_exe as P
    st = dict(st, mem=list(st['mem']))
    if rng.random() < 0.3:
        ids = [rng.choice([19, 20, 21, 22, 23, 24, 25, 26, 32, 33, 34, 35, 36, 37, 38, 39, 40]) for _ in range(4)]
        st['mem'].append((SECRETS, int.from_bytes(bytes(ids), 'little'), 4))
        for c in ids:
            st['mem'].append((P.linked(UNLOCK_BY_ID) + c, rng.choice([0, 1]), 1))
    return st


def init_state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    r32 = lambda: rng.randrange(1 << 32)
    for a in (GLOBAL_STATE, FLOW_PHASE, FLOW_STEP, FLOW_SUB, UNK_E6CC, XA_WAIT):
        add(a, r32(), 4)
    add(GAME_TYPE, rng.randrange(1 << 16), 2)
    for a in (MUSIC, CHALLENGER, RETRY, SKIP_ENABLED):
        add(a, rng.randrange(256), 1)
    kind = rng.choice(['all', 'all', 'one', 'random', 'none'])
    flags = [rng.choice([1, 1, rng.randrange(1, 256)]) for _ in range(18)]
    if kind == 'one':
        flags[rng.randrange(18)] = 0
    elif kind == 'random':
        flags = [rng.choice([0, 1, rng.randrange(256)]) for _ in range(18)]
    elif kind == 'none':
        flags = [0] * 18
    for i, f in enumerate(flags):
        add(SAVE_CLEARED + i, f, 1)
    add(SAVE_CLEARED + 18, rng.randrange(256), 1)
    skip = rng.choice([0, 0, 1, rng.randrange(256)])
    add(STAGE_SKIP, skip, 1)
    return dict(mem=mem, args=[], clobber=[rng.randrange(1 << 32) for _ in range(12)], skip=skip)


def init_final_extra(rng, st):
    """The STAGE SKIP byte at its raw address (the relink map moved the state's copy)."""
    st = dict(st, mem=list(st['mem']) + [(STAGE_SKIP, st['skip'], 1)])
    return st


STUBS = dict(Frame_EndCleanup=(0x8002C9CC, ()), Match_StopAudio=(0x80096A58, ()),
             Campaign_RecordClearUnlocks=(0x800968CC, ()), Sfx_StopAll=(0x8002CF88, ()),
             Match_ReplayReset=(0x80031E70, ()), Song_StageClear=(0x8004BF60, ()),
             Sound_SetReverb=(0x8002D494, (32, 32, 32)))

UNITS = [
    dict(name='GameFlow_FinishMatch', entry=0x80096A94, source=SRC, ret=0, state=finish_state,
         final_extra=finish_final_extra, stubs=STUBS),
    dict(name='GameFlow_Init', entry=0x800972BC, source=SRC, ret=0, state=init_state,
         final_extra=init_final_extra, stubs=STUBS),
]
