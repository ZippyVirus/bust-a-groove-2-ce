"""Static check that a character overlay reads the parry result as native BAG2 attack effects do.

NEW CE tool (2026-11-12). Native BAG2 effects (Heat P1 Heat_CheckArrival 801CC860, decomp/heat/) read
the launcher's MatchSide.attack_state (8005FC18 + side*0x32 + 0x2C) on a g_JudgeTick (8005FBC8) frame and
compare it with 2 (countered: reflect). BAG1 effects never did, so every BAG1 port must
(decomp/ports/port_reflect.h). check_port_compatibility.check_attacks runs this over every port's built
overlay bodies; tools/test_port_reflect.py runs it over the 36 native overlays and the ports.

A small forward scan, enough for GCC and the hand-written Frida assembly: registers holding a
constant (lui/addiu/ori pairs) keep it through addu/addiu with a non-constant register (a side index
times 0x32 added to the table base), so `lbu rt, off(rs)` is an attack_state load when rs carries a
MatchSide base and base + off lands on +0x2C of either side's record. A load compared with 2 within
the next instructions (addiu rX, zero, 2 + beq/bne, xori rt, 2, or sltiu-style tests are not used by
either compiler here) is the reflect test. Both the Studio and the relinked addresses are accepted:
Studio edits (Hamm, Frida) are written at Studio addresses and relinked by tools/relayout.py.
"""
import struct

MATCH_SIDE, JUDGE_TICK = 0x8005FC18, 0x8005FBC8
SIDE_SIZE, ATTACK_STATE = 0x32, 0x2C


def _bases():
    import relayout
    return {MATCH_SIDE, relayout.linked(MATCH_SIDE)}, {JUDGE_TICK, relayout.linked(JUDGE_TICK)}


def _s16(x):
    return x - 0x10000 if x & 0x8000 else x


def scan(body, window=8, match_sides=None, judge_ticks=None):
    """(attack_state loads compared with 2, attack_state loads, judge-tick loads) in a code body.
    A linear scan: constants survive calls and branches, which over-approximates but is what both
    compilers' straight-line address arithmetic needs (natives keep the table base across calls)."""
    if match_sides is None or judge_ticks is None:
        match_sides, judge_ticks = _bases()
    words = struct.unpack('<%dI' % (len(body) // 4), body[:len(body) // 4 * 4])
    const = {0: 0}                  # register -> constant part of its value
    loads, compared = [], []        # indices of attack_state loads / of those compared with 2
    pending = {}                    # register -> index of the attack_state load it holds
    tick = 0
    for i, w in enumerate(words):
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        imm = w & 0xFFFF
        dest, value = None, None
        for r, at in list(pending.items()):
            if i - at > window:
                del pending[r]
        if op == 0x0F:                                   # lui
            dest, value = rt, (imm << 16) & 0xFFFFFFFF
        elif op in (0x09, 0x0D):                         # addiu / ori
            dest = rt
            if rs in const:
                value = (const[rs] + _s16(imm)) & 0xFFFFFFFF if op == 0x09 else const[rs] | imm
        elif op == 0 and (w & 0x3F) == 0x21:             # addu rd, rs, rt: base + index keeps the base
            dest = rd
            a, b = (const.get(rs) if rs else None), (const.get(rt) if rt else None)
            if (a is None) != (b is None):
                value = a if a is not None else b
            elif rs == 0 or rt == 0:                     # move
                value = const.get(rt if rs == 0 else rs)
        elif op in (0x24, 0x20, 0x21, 0x25, 0x23, 0x22, 0x26):   # lbu lb lh lhu lw lwl lwr
            dest = rt
            if rs in const:
                addr = (const[rs] + _s16(imm)) & 0xFFFFFFFF
                if op in (0x24, 0x20) and addr in judge_ticks:
                    tick += 1
                if op == 0x24 and any(base <= addr < base + 2 * SIDE_SIZE and
                                      (addr - base) % SIDE_SIZE == ATTACK_STATE for base in match_sides):
                    loads.append(i)
                    pending[rt] = i
                    const.pop(rt, None)
                    continue
        elif op in (0x04, 0x05):                         # beq / bne r, (register holding 2)
            for r, other in ((rs, rt), (rt, rs)):
                if r in pending and const.get(other) == 2:
                    compared.append(pending.pop(r))
                    break
        elif op == 0x0E and rs in pending and imm == 2:  # xori x, r, 2
            compared.append(pending.pop(rs))
            dest = rt
        elif op == 0 and (w & 0x3F) in (0x20, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2A, 0x2B,
                                         0x00, 0x02, 0x03, 0x04, 0x06, 0x07, 0x10, 0x12):
            dest = rd
        elif op in (0x08, 0x0A, 0x0B, 0x0C):             # addi slti sltiu andi
            dest = rt
        if dest:
            pending.pop(dest, None)
            if value is None:
                const.pop(dest, None)
            else:
                const[dest] = value
    return compared, loads, tick


def reflects(body):
    """True when the code body tests attack_state == 2 and reads g_JudgeTick."""
    compared, _, tick = scan(body)
    return bool(compared) and tick > 0


def dbi_body(archive_children, row, child):
    from bag2font import children
    dbi = children(archive_children[row])[child]
    if dbi[:4] != b'DBI_':
        raise ValueError(f'row {row} child {child} is not a DBI_ overlay')
    return dbi[12:]
