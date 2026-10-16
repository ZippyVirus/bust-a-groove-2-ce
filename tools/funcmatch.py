"""funcmatch.py: match functions between two PS-X EXE builds (e.g. USA vs JPN Bust a Groove 2).

Finds functions by recursive descent from the entry point (following calls and branches),
fingerprints each one with address-dependent fields masked out, then matches them:
  1. exact   : identical bytes
  2. masked  : identical once addresses/offsets are masked (same code, moved)
  3. callgraph: a matched pair's callees, in call order, with equal masked fingerprints or equal size
  4. fuzzy   : best similarity among nearby unmatched functions (score shown)

Usage:
    python tools\\funcmatch.py extracted\\USA\\SLUS_011.59 extracted\\JPN\\SLPM_862.19 out.csv

Output CSV columns: a_addr, b_addr, a_size, b_size, method, similarity, a_calls, b_calls
Static analysis only: matches are evidence (Likely), not proof. Verify important ones in Ghidra.
"""
import struct, sys, hashlib, difflib, csv, collections

MASK_IMM_OPS = {0x0F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x32, 0x3A}


class Exe:
    def __init__(self, path):
        d = open(path, 'rb').read()
        self.pc0, = struct.unpack_from('<I', d, 0x10)
        self.base, self.size = struct.unpack_from('<II', d, 0x18)
        self.code = d[0x800:0x800 + self.size]
        self.end = self.base + self.size

    def word(self, a):
        return struct.unpack_from('<I', self.code, a - self.base)[0]

    def inside(self, a):
        return self.base <= a < self.end and a % 4 == 0


def branch_target(w, pc):
    op = w >> 26
    imm = w & 0xFFFF
    simm = imm - 0x10000 if imm & 0x8000 else imm
    if op in (4, 5, 6, 7) or (op == 1 and ((w >> 16) & 31) in (0, 1, 16, 17)):
        return (pc + 4 + (simm << 2)) & 0xFFFFFFFF
    return None


def prologue_seeds(exe):
    """Addresses that look like function starts: 'addiu sp,sp,-N' right after a 'jr ra' + delay slot,
    or right after a previous function's end padding. Catches functions only reached through
    pointers (callbacks, jump tables) that recursive descent can't see."""
    seeds = []
    for a in range(exe.base + 8, exe.end, 4):
        w = exe.word(a)
        if (w & 0xFFFF0000) == 0x27BD0000 and (w & 0x8000):          # addiu sp,sp,-N
            p2 = exe.word(a - 8)
            p1 = exe.word(a - 4)
            if p2 == 0x03E00008 or (p1 == 0 and p2 == 0) or p1 == 0x03E00008:
                seeds.append(a)
    return seeds


def discover(exe):
    """Recursive descent. Returns {func_start: (set_of_instr_addrs, [callees in order])}."""
    funcs = {}
    todo = [exe.pc0] + prologue_seeds(exe)
    while todo:
        f = todo.pop()
        if f in funcs or not exe.inside(f):
            continue
        body, calls = set(), []
        work = [f]
        while work:
            pc = work.pop()
            while exe.inside(pc) and pc not in body:
                body.add(pc)
                w = exe.word(pc)
                op = w >> 26
                fn = w & 63
                if op == 3:                                   # jal
                    t = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                    calls.append(t)
                    if exe.inside(t):
                        todo.append(t)
                    pc += 4
                    continue
                if op == 2:                                   # j: tail call or local jump
                    t = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                    body.add(pc + 4)
                    if exe.inside(t) and abs(t - f) < 0x4000 and t >= f:
                        work.append(t)
                    elif exe.inside(t):
                        calls.append(t)
                        todo.append(t)
                    break
                if op == 0 and fn == 8:                       # jr
                    body.add(pc + 4)
                    break
                bt = branch_target(w, pc)
                if bt is not None:
                    body.add(pc + 4)
                    work.append(bt)
                    # beq zero,zero = unconditional
                    if op == 4 and ((w >> 21) & 31) == 0 and ((w >> 16) & 31) == 0:
                        break
                    pc += 8
                    continue
                if w == 0x0000000D:                           # break
                    break
                pc += 4
        funcs[f] = (body, calls)
    return funcs


def fingerprint(exe, body):
    lo, hi = min(body), max(body) + 4
    words = [exe.word(a) for a in range(lo, hi, 4)]
    raw = b''.join(struct.pack('<I', w) for w in words)
    masked = []
    for w in words:
        op = w >> 26
        if op in (2, 3):
            w &= 0xFC000000
        elif op in MASK_IMM_OPS:
            w &= 0xFFFF0000
        elif op in (0x09, 0x0D) and ((w >> 21) & 31) not in (0, 29):   # addiu/ori off a base reg
            w &= 0xFFFF0000
        masked.append(w)
    mbytes = b''.join(struct.pack('<I', w) for w in masked)
    return lo, hi - lo, hashlib.md5(raw).hexdigest(), hashlib.md5(mbytes).hexdigest(), masked


def analyse(path):
    exe = Exe(path)
    funcs = discover(exe)
    starts = sorted(funcs)
    info = {}
    for i, f in enumerate(starts):
        body, calls = funcs[f]
        # A function's extent = from its start up to the next function's start, but never past the
        # last instruction reached by descent (keeps trailing data out). Compiled PsyQ code is
        # laid out function after function, so this is more stable than descent alone.
        end = max(body) + 4
        if i + 1 < len(starts) and starts[i + 1] > f:
            end = min(max(end, f + 4), starts[i + 1]) if starts[i + 1] < end else end
        span = set(range(f, end, 4))
        lo, size, h_raw, h_mask, masked = fingerprint(exe, span)
        shape = [((w >> 26), (w & 63) if (w >> 26) == 0 else 0) for w in masked]
        info[f] = dict(start=f, size=size, raw=h_raw, mask=h_mask, ops=masked, shape=shape,
                       calls=[c for c in calls if exe.inside(c)])
    return exe, info


def match(A, B):
    pairs = {}
    method = {}
    simv = {}
    usedB = set()

    def add(a, b, m, s=1.0):
        if a in pairs or b in usedB:
            return False
        pairs[a] = b; usedB.add(b); method[a] = m; simv[a] = s
        return True

    for key, label in (('raw', 'exact'), ('mask', 'masked')):
        ia = collections.defaultdict(list); ib = collections.defaultdict(list)
        for f, i in A.items():
            if f not in pairs: ia[i[key]].append(f)
        for f, i in B.items():
            if f not in usedB: ib[i[key]].append(f)
        for h, fa in ia.items():
            fb = ib.get(h, [])
            if len(fa) == 1 and len(fb) == 1:
                add(fa[0], fb[0], label)

    sim_cache = {}

    def sim(a, b):
        k = (a, b)
        if k not in sim_cache:
            # compare instruction *shapes* (operation only, no registers): two builds of the same
            # source often pick different registers for the same logic
            sim_cache[k] = difflib.SequenceMatcher(None, A[a]['shape'], B[b]['shape'], autojunk=False).ratio()
        return sim_cache[k]

    def propagate():
        changed = True
        while changed:                                         # call-graph propagation
            changed = False
            for a, b in list(pairs.items()):
                ca, cb = A[a]['calls'], B[b]['calls']
                if len(ca) != len(cb):
                    continue
                for x, y in zip(ca, cb):
                    if x in A and y in B and x not in pairs and y not in usedB:
                        if A[x]['mask'] == B[y]['mask'] or sim(x, y) >= 0.7:
                            if add(x, y, 'callgraph', sim(x, y)):
                                changed = True

    propagate()

    # fuzzy: link order is NOT the same between USA and JPN (verified), so search globally among
    # unmatched functions of similar size and accept only mutual best matches.
    for threshold in (0.85, 0.75, 0.65):
        while True:
            ua = [a for a in A if a not in pairs]
            ub = [b for b in B if b not in usedB]
            best_a = {}
            for a in ua:
                sa = A[a]['size']
                cands = [b for b in ub if 0.6 * sa <= B[b]['size'] <= 1.6 * sa + 16]
                if cands:
                    b = max(cands, key=lambda b: sim(a, b))
                    best_a[a] = (b, sim(a, b))
            best_b = {}
            for a, (b, s) in best_a.items():
                if s > best_b.get(b, (None, -1))[1]:
                    best_b[b] = (a, s)
            added = 0
            for b, (a, s) in best_b.items():
                if s >= threshold and best_a[a][0] == b and add(a, b, 'fuzzy', s):
                    added += 1
            propagate()
            if not added:
                break
    return pairs, method, simv


def main(pa, pb, out):
    ea, A = analyse(pa)
    eb, B = analyse(pb)
    pairs, method, simv = match(A, B)
    with open(out, 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['a_addr', 'b_addr', 'a_size', 'b_size', 'method', 'similarity', 'a_calls', 'b_calls'])
        for a in sorted(A):
            b = pairs.get(a)
            w.writerow([f'{a:08X}', f'{b:08X}' if b else '', A[a]['size'], B[b]['size'] if b else '',
                        method.get(a, 'unmatched'), f'{simv.get(a, 0):.2f}' if b else '',
                        len(A[a]['calls']), len(B[b]['calls']) if b else ''])
    c = collections.Counter(method.values())
    print(f"A: {len(A)} functions found, B: {len(B)} functions found")
    for k in ('exact', 'masked', 'callgraph', 'fuzzy'):
        print(f"  {k:9s}: {c.get(k, 0)}")
    print(f"  unmatched A: {len(A) - len(pairs)}   unmatched B: {len(B) - len(pairs)}")
    print(f"wrote {out}")


if __name__ == '__main__':
    if len(sys.argv) != 4:
        print(__doc__)
    else:
        main(*sys.argv[1:])
