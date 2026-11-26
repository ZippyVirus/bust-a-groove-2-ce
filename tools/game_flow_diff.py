"""Differential test of the source-built retail Game Flow against the untouched USA bytes (NEW CE, 2026-11-25).

    python tools/game_flow_diff.py [NAME ...] [--cases 4] [--fuzz 8] [--record]

Two Unicorn machines start from the same captured state (tools/game_flow_capture.py: registers, 2 MB RAM and
scratchpad at a routine's entry in a cold-booted retail run):
  A  the retail USA executable + the retail Game Flow body (the reference),
  B  the same executable + the body built from src/game_flow_retail (python tools/bag2_decomp.py build
     game_flow_retail), the routine entered at its built address.
Each runs the routine to its return. Compared: v0/v1, every RAM byte outside the overlay's code and the stack
frames (8008F6C0..8009E920 holds code and jump tables whose layout may differ; pointers into it are translated by
symbol), the scratchpad, I/O writes, and the ordered calls into the resident executable with a0..a3 and four stack
arguments. Executable routines are not run: each call is recorded and returns a value from a seeded sequence
(identical for A and B), except the pure helpers in NATIVE, which run. A call into another overlay window or a
jalr target outside both is recorded and stubbed the same way. --fuzz adds variants of each capture with
randomized bytes in the overlay's data/BSS and the match globals the routine reads (same mutation for A and B).
--record writes the results to decomp/game_flow/retail_evidence.json (verification 'differential' when every
case agrees).
"""
import argparse
import json
import random
import re
import struct
import subprocess
import sys
import zlib
from pathlib import Path

from unicorn import Uc, UcError, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_BLOCK, \
    UC_HOOK_MEM_WRITE, UC_HOOK_MEM_UNMAPPED, UC_HOOK_INSN_INVALID, UC_HOOK_INTR
import unicorn.mips_const as R

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2_decomp as D  # noqa: E402

BASE, CODE_END, BODY = 0x8008F6C0, 0x8009E920, 0xF73B
EXE_LO, EXE_HI = 0x80010000, 0x8005E2E0         # retail exe text+data (BSS starts 8005E2E0)
RET = 0x8001000C                                  # sentinel return address (inside the exe header area, never run)
STACK_GUARD = 0x1000                              # bytes below the entry sp excluded from the RAM compare
REGS = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 's0', 's1',
        's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
UREG = [getattr(R, f'UC_MIPS_REG_{i}') for i in range(32)]
CAPTURES = ROOT / 'BAG2_build/decomp/game_flow_retail/captures'
EVIDENCE = ROOT / 'decomp/game_flow/retail_evidence.json'
# Executable routines run natively in both machines (pure: no hardware, deterministic from RAM).
NATIVE = {}                                       # rand() is a BIOS A0 call: stubbed like the rest


def project(rel):
    for f in (ROOT, *ROOT.parents, Path('C:/Bust a Groove 2 CE')):
        if (f / rel).exists():
            return f / rel
    raise SystemExit(f'{rel} not found')


def elf_symbols(elf):
    out = subprocess.run([str(D.toolchain()['objdump']), '-t', str(elf)], capture_output=True, text=True,
                         check=True).stdout
    syms = {}
    for line in out.splitlines():
        p = [x for x in line.split() if x != '.hidden']
        if len(p) >= 6 and re.match(r'^[0-9a-f]{8}$', p[0]) and re.match(r'^[0-9a-f]{8}$', p[-2]):
            syms[p[-1]] = (int(p[0], 16), int(p[-2], 16), 'F' in p[2:-3])
    return syms


class Image:
    """One side: executable + a Game Flow body and its symbol table (name -> (addr, size, is_func))."""
    def __init__(self, exe, body, syms):
        self.exe, self.body, self.syms = exe, body, syms
        self.code = sorted((a, a + s, n) for n, (a, s, f) in syms.items() if BASE <= a < CODE_END and s)

    def name_of(self, addr):
        for lo, hi, n in self.code:
            if lo <= addr < hi:
                return n, addr - lo
        return None


def load_retail():
    exe = project('extracted/USA/SLUS_011.59').read_bytes()
    out = D.work('game_flow_retail')
    retail = (out / 'baserom.bin').read_bytes()[:BODY]
    built = (out / 'game_flow.bin').read_bytes()
    elf = D.work('game_flow_retail') / 'game_flow_retail.elf'
    bsyms = elf_symbols(elf)
    # Retail symbol table: the split's names at their retail addresses (symbol_addrs) plus function sizes from
    # the retail ledger.
    rsyms = {}
    import csv
    for r in csv.DictReader(open(ROOT / 'decomp/game_flow/retail_ledger.csv')):
        rsyms[r['name']] = (int(r['start'], 16), int(r['bytes']), r['kind'] == 'function')
    return Image(exe, retail, rsyms), Image(exe, built, bsyms)


class Machine:
    def __init__(self, img, ram, spad, regs, seed):
        self.img = img
        mu = self.mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
        mu.mem_map(0, 0x200000)                                   # kseg0/kuseg RAM (physical 0)
        mu.mem_map(0x1F800000 & 0x1FFFFFFF, 0x2000)               # scratchpad + I/O page
        ram = bytearray(ram)
        ram[BASE & 0x1FFFFF:(BASE & 0x1FFFFF) + len(img.body)] = img.body
        exe = img.exe
        load, size = struct.unpack_from('<I', exe, 0x18)[0], struct.unpack_from('<I', exe, 0x1C)[0]
        ram[load & 0x1FFFFF:(load & 0x1FFFFF) + size] = exe[0x800:0x800 + size]
        mu.mem_write(0, bytes(ram))
        mu.mem_write(0x1F800000 & 0x1FFFFFFF, spad)
        for i, n in enumerate(REGS):
            if i:
                mu.reg_write(UREG[i], int(regs[n], 16) & 0xFFFFFFFF)
        mu.reg_write(R.UC_MIPS_REG_HI, int(regs.get('hi', '0'), 16))
        mu.reg_write(R.UC_MIPS_REG_LO, int(regs.get('lo', '0'), 16))
        mu.reg_write(R.UC_MIPS_REG_RA, RET)
        self.sp0 = int(regs['sp'], 16)
        self.calls, self.io, self.rng, self.prev = [], [], random.Random(seed), None
        self.fault = None
        mu.hook_add(UC_HOOK_BLOCK, self.on_block)
        mu.hook_add(UC_HOOK_MEM_WRITE, self.on_io, begin=0x1F801000, end=0x1F802FFF)

    def on_io(self, mu, access, addr, size, value, data):
        self.io.append((addr, size, value & 0xFFFFFFFF))

    def on_block(self, mu, addr, size, data):
        if addr == RET:
            mu.emu_stop()
            return
        outside = not (BASE <= addr < CODE_END)
        if outside and addr not in NATIVE and not (self.prev is not None and not (BASE <= self.prev < CODE_END)):
            # a call from overlay code into the executable or another overlay window: record and stub it
            r = [mu.reg_read(UREG[i]) for i in (4, 5, 6, 7)]
            sp = mu.reg_read(R.UC_MIPS_REG_SP)
            stack = struct.unpack('<4I', mu.mem_read((sp + 0x10) & 0x1FFFFF, 16))
            self.calls.append((addr, *r, *stack))
            ret = self.rng.getrandbits(16)
            mu.reg_write(R.UC_MIPS_REG_V0, ret)
            mu.reg_write(R.UC_MIPS_REG_V1, 0)
            mu.reg_write(R.UC_MIPS_REG_PC, mu.reg_read(R.UC_MIPS_REG_RA))
            return
        self.prev = addr

    def run(self, entry, limit=20_000_000):
        try:
            self.mu.emu_start(entry, RET, count=limit)
        except UcError as e:
            self.fault = f'{e} at {self.mu.reg_read(R.UC_MIPS_REG_PC):08X}'
        return self.mu.reg_read(R.UC_MIPS_REG_PC) == RET


def compare(a, b, fault_ok=False):
    problems = []
    if a.fault or b.fault:
        if (a.fault is None) != (b.fault is None):
            problems.append(f'fault A={a.fault} B={b.fault}')
        return problems + ([] if fault_ok else [f'both fault: {a.fault} / {b.fault}'] if a.fault and b.fault else [])
    for reg in (R.UC_MIPS_REG_V0, R.UC_MIPS_REG_V1):
        va, vb = a.mu.reg_read(reg), b.mu.reg_read(reg)
        if va != vb and not same_pointer(a, b, va, vb):
            problems.append(f'return {va:08X} vs {vb:08X}')
    if len(a.calls) != len(b.calls) or any(x != y for x, y in zip(a.calls, b.calls)):
        for i, (x, y) in enumerate(zip(a.calls, b.calls)):
            if x != y and not all(p == q or same_pointer(a, b, p, q) for p, q in zip(x, y)):
                problems.append(f'call {i}: {x[0]:08X}({", ".join(f"{v:X}" for v in x[1:])}) vs '
                                f'{y[0]:08X}({", ".join(f"{v:X}" for v in y[1:])})')
                break
        if len(a.calls) != len(b.calls):
            problems.append(f'{len(a.calls)} vs {len(b.calls)} calls')
    ra, rb = a.mu.mem_read(0, 0x200000), b.mu.mem_read(0, 0x200000)
    lo_stack = min(a.sp0, b.sp0) - STACK_GUARD
    skip = [(BASE & 0x1FFFFF, CODE_END & 0x1FFFFF), (lo_stack & 0x1FFFFF, (a.sp0 & 0x1FFFFF))]
    diffs = []
    for off in range(0, 0x200000, 4):
        if ra[off:off + 4] != rb[off:off + 4] and not any(s <= off < e for s, e in skip):
            wa, wb = struct.unpack_from('<I', ra, off)[0], struct.unpack_from('<I', rb, off)[0]
            if not same_pointer(a, b, wa, wb):
                diffs.append(f'{0x80000000 | off:08X}: {wa:08X} vs {wb:08X}')
    if diffs:
        problems.append(f'{len(diffs)} RAM words differ: ' + '; '.join(diffs[:6]))
    if a.mu.mem_read(0x1F800000, 0x400) != b.mu.mem_read(0x1F800000, 0x400):
        problems.append('scratchpad differs')
    if a.io != b.io:
        problems.append(f'I/O writes differ ({len(a.io)} vs {len(b.io)})')
    return problems


def same_pointer(a, b, va, vb):
    """Two words that point at the same routine/label in their own image (code and jump tables may move)."""
    if not (BASE <= va < CODE_END and BASE <= vb < CODE_END):
        return False
    na, nb = a.img.name_of(va), b.img.name_of(vb)
    return na is not None and na == nb


def captures(name):
    folder = CAPTURES / name
    for meta in sorted(folder.glob('*.json'), key=lambda p: int(p.stem)):
        n = meta.stem
        ram = zlib.decompress((folder / f'{n}.ram.z').read_bytes())
        spad = (folder / f'{n}.spad').read_bytes()
        yield json.loads(meta.read_text(encoding='utf-8')), ram, spad


def fuzz(ram, rng, count):
    """Randomize bytes of the overlay's data/BSS and the shared match globals (same for A and B)."""
    ram = bytearray(ram)
    for _ in range(count):
        lo, hi = rng.choice([(0x9E920, 0x9F3BC), (0x5E2E0, 0x60800), (0x1CC4D0, 0x1CC50C)])
        off = rng.randrange(lo, hi)
        ram[off] = rng.getrandbits(8)
    return bytes(ram)


def test(name, A, B, cases, nfuzz, seed=1):
    if name not in A.syms or name not in B.syms:
        return dict(name=name, result='no symbol')
    entry_a, entry_b = A.syms[name][0], B.syms[name][0]
    results, ran = [], 0
    for meta, ram, spad in list(captures(name))[:cases]:
        regs = meta['regs']['gpr'] if 'gpr' in meta['regs'] else meta['regs']
        rng = random.Random(seed)
        for v in range(nfuzz + 1):
            image = ram if v == 0 else fuzz(ram, rng, 24)
            ma, mb = Machine(A, image, spad, regs, seed + v), Machine(B, image, spad, regs, seed + v)
            ok_a, ok_b = ma.run(entry_a), mb.run(entry_b)
            problems = compare(ma, mb, fault_ok=v > 0)
            ran += 1
            if problems:
                results.append(dict(capture=meta.get('hit'), variant=v, problems=problems))
    return dict(name=name, cases=ran, failures=results, result='pass' if ran and not results else
                ('no captures' if not ran else 'FAIL'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('names', nargs='*')
    ap.add_argument('--cases', type=int, default=4)
    ap.add_argument('--fuzz', type=int, default=8)
    ap.add_argument('--record', action='store_true')
    a = ap.parse_args()
    A, B = load_retail()
    names = a.names or sorted(p.name for p in CAPTURES.iterdir() if p.is_dir())
    evidence = json.loads(EVIDENCE.read_text(encoding='utf-8')) if EVIDENCE.exists() else {}
    summary = {}
    for n in names:
        r = test(n, A, B, a.cases, a.fuzz)
        summary[n] = r['result']
        print(n, r['result'], r.get('cases', 0), *(r.get('failures') or [])[:2], flush=True)
        if a.record and r['result'] in ('pass', 'FAIL'):
            e = evidence.setdefault(n, {})
            e['differential'] = dict(result=r['result'], cases=r['cases'], fuzz=a.fuzz,
                                     failures=r['failures'][:3])
    if a.record:
        EVIDENCE.write_text(json.dumps(evidence, indent=1, sort_keys=True) + '\n', encoding='utf-8')
    print({k: list(summary.values()).count(k) for k in set(summary.values())})


if __name__ == '__main__':
    main()
