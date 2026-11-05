"""Frame-level differential execution of the character-select screen (unicorn MIPS).

Runs the real state-13 frame handler on a RAM snapshot captured from a cold-booted
candidate (notes/select_1p_c_20261104/runtime/capture.py) under a scripted pad
sequence, once with the snapshot's own code (A) and once with the code regions of
another build overlaid (B). After every frame the complete main RAM (except the
emulated stack window), the scratchpad and the log of stubbed hardware-facing calls
must match. This tests behaviour, not compilation: GPU packets, transfers into the
campaign globals, sounds, uploads and every state field are compared.

Only hardware/BIOS-facing routines are stubbed (STUBS). Everything else, including
main-executable game code, the select overlay, the Select Extension, the row-212
variant package and CE helpers, executes natively from the snapshot.

    python tools/select_frames.py discover SNAPSHOT            # report IO accesses / BIOS calls
    python tools/select_frames.py diff SNAPSHOT BUILD_DIR SCRIPT  # A (snapshot) vs B (BUILD_DIR's C regions)
"""
import json, struct, sys
from pathlib import Path
from unicorn import Uc, UcError, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE, \
    UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_HOOK_MEM_UNMAPPED
import unicorn.mips_const as r

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
SENTINEL = 0x80000100          # return address of each frame call (kernel area, never executed)
STACK_TOP = 0x801FFF00
# Dead stack below the frames (excluded from RAM diffs and replay): Bpe_Decompress alone reaches
# 801EAD98 during CharacterSelect_Init, so the window starts below that depth.
STACK_WINDOW = (0x801E8000, 0x80200000)
IO = (0x1F801000, 0x1F803000)
SCRATCH = 0x1F800000
REG = {n: getattr(r, 'UC_MIPS_REG_' + n.upper()) for n in
       'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra pc'.split()}
# Pad words (Studio addresses; translated with relayout.linked for relinked builds).
PAD = 0x8005FD60
# The game's pad word layout (select code: Cross 0x40, Up 0x1000; bag2_select_types.h SelectPadBit).
BUTTONS = dict(L2=0x0001, R2=0x0002, L1=0x0004, R1=0x0008, Triangle=0x0010, Circle=0x0020, Cross=0x0040,
               Square=0x0080, Select=0x0100, L3=0x0200, R3=0x0400, Start=0x0800, Up=0x1000, Right=0x2000,
               Down=0x4000, Left=0x8000)


class Machine:
    def __init__(self, ram, scratch, stubs, exe=None, trace_io=False):
        self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.u.mem_map(0, 0x200000)
        self.u.mem_write(0, ram)
        self.u.mem_map(0x1F800000, 0x4000)
        self.u.mem_write(SCRATCH, scratch)
        self.stubs = stubs            # address -> (name, return value or callable(machine) -> v0)
        self.log = []
        self.io = []
        self.trace_io = trace_io
        self.exe = exe
        self.steps = 0
        self.seed = 0x24040001
        self.replay, self.replay_at = [], 0
        self.disc_regions = []          # (load address, address, bytes) this image's disc places in rows
        # One hook per stubbed entry: everything else runs at unicorn's native speed.
        for address in stubs:
            self.u.hook_add(UC_HOOK_CODE, self._code, begin=address, end=address)
        self.u.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, self._io, begin=IO[0], end=IO[1])

    def linked(self, a):
        import relayout
        return relayout.linked(a, self.exe) if self.exe is not None else a

    def reg(self, name, value=None):
        if value is None:
            return self.u.reg_read(REG[name])
        self.u.reg_write(REG[name], value & 0xFFFFFFFF)

    def read(self, a, n):
        return bytes(self.u.mem_read(a & 0x1FFFFFFF, n))

    def write(self, a, data):
        self.u.mem_write(a & 0x1FFFFFFF, bytes(data))

    def word(self, a):
        return struct.unpack('<I', self.read(a, 4))[0]

    def _code(self, uc, address, size, _):
        self.steps += 1
        stub = self.stubs.get(address)
        if stub is None:
            return
        name, result, arity = stub
        # Only the routine's real arguments: unused argument registers hold whatever the caller
        # left there, which legitimately differs between equivalent compiled bodies.
        args = tuple(self.reg(n) for n in ('a0', 'a1', 'a2', 'a3')[:arity])
        if not name.startswith(('BIOS', 'Load')):
            self.log.append((name, args))
        self.reg('v0', result(self) if callable(result) else result)
        self.reg('pc', self.reg('ra'))

    def _io(self, uc, access, address, size, value, _):
        if self.trace_io:
            self.io.append((self.reg('pc'), access, address, size, value))

    def call(self, entry, args=(), limit=400_000_000, sp=STACK_TOP):
        for n, v in zip(('a0', 'a1', 'a2', 'a3'), args):
            self.reg(n, v)
        self.reg('sp', sp)
        self.reg('ra', SENTINEL)
        self.steps = 0
        try:
            self.u.emu_start(entry, SENTINEL, count=limit)
        except UcError as e:
            raise RuntimeError(f'emulation fault {e} at pc={self.reg("pc"):08X} ra={self.reg("ra"):08X}')
        if self.reg('pc') != SENTINEL:
            raise RuntimeError(f"frame did not return: pc={self.reg('pc'):08X} ra={self.reg('ra'):08X} sp={self.reg('sp'):08X} stack={self.read(self.reg('sp'), 64).hex()} after {self.steps} steps")
        return self.reg('v0')

    def pad(self, side, held, pressed):
        self.write(self.linked(PAD) + 8 * side, struct.pack('<HH', held, pressed))


def load_snapshot(path):
    path = Path(path)
    meta = json.loads(path.with_suffix('.json').read_text())
    return path.read_bytes(), path.with_suffix('.scratch').read_bytes(), meta


def clear_otag_r(m):
    """ClearOTagR(ot, n) without DMA channel 6: ot[0] terminates, ot[i] links to ot[i-1]."""
    ot, n = m.reg('a0'), m.reg('a1')
    words = [0x00FFFFFF] + [((ot + 4 * (i - 1)) & 0xFFFFFF) for i in range(1, n)]
    m.write(ot, struct.pack(f'<{n}I', *words))
    return 0


# Hardware-facing routines of the main executable (Studio = runtime addresses: code is not relinked).
# Everything else runs natively. Each stub's arguments are logged and compared between A and B.
def cstr(m, a, limit=4096):
    data = m.read(a, limit)
    return data[:data.index(0)] if 0 in data else data


def bios_a0(m):
    """The BIOS A0 string/memory services the game uses, implemented exactly (no ROM is mapped)."""
    fn, a0, a1, a2 = m.reg('t1'), m.reg('a0'), m.reg('a1'), m.reg('a2')
    if fn == 0x1B:                                    # strlen
        m.log.append(('strlen', cstr(m, a0))); return len(cstr(m, a0))
    if fn == 0x19:                                    # strcpy
        m.write(a0, cstr(m, a1) + b'\0'); return a0
    if fn == 0x1A:                                    # strncpy
        s = cstr(m, a1)[:a2]; m.write(a0, s + bytes(a2 - len(s))); return a0
    if fn == 0x15:                                    # strcat
        m.write(a0 + len(cstr(m, a0)), cstr(m, a1) + b'\0'); return a0
    if fn == 0x17:                                    # strcmp
        x, y = cstr(m, a0), cstr(m, a1); return (x > y) - (x < y)
    if fn == 0x2A:                                    # memcpy
        m.write(a0, m.read(a1, a2)); return a0
    if fn == 0x2B:                                    # memset
        m.write(a0, bytes([a1 & 0xFF]) * a2); return a0
    if fn == 0x28:                                    # bzero
        m.write(a0, bytes(a1)); return a0
    if fn == 0x2F:                                    # rand: the BIOS LCG; its seed lives in kernel
        m.seed = (m.seed * 1103515245 + 12345) & 0xFFFFFFFF   # RAM, modelled per machine (same start
        return (m.seed >> 16) & 0x7FFF                         # for A and B)
    if fn == 0x30:                                    # srand
        m.seed = a0; return 0
    raise RuntimeError(f'unimplemented BIOS A0 function {fn:#x} from ra={m.reg("ra"):08X}')


def bios_unknown(m):
    raise RuntimeError(f'unimplemented BIOS call at {m.reg("pc"):08X} t1={m.reg("t1"):#x} ra={m.reg("ra"):08X}')


def load_image(m):
    """LoadImage/LoadImage2(rect, data): log the VRAM rectangle and a digest of the uploaded data."""
    import hashlib
    x, y, w, h = struct.unpack('<4h', m.read(m.reg('a0'), 8))
    size = max(0, w) * max(0, h) * 2
    digest = hashlib.sha256(m.read(m.reg('a1'), min(size, 0x80000))).hexdigest()[:16] if size else ''
    m.log.append(('upload', (x, y, w, h), digest, 0))
    return 0


STUBS = {   # address: (name, v0 or callable, logged argument count)
    0x80048234: ('LoadImage', load_image, 2),     # GPU transfer queue (DMA2); logs rect + data digest
    0x8004A6A4: ('LoadImage2', load_image, 2),
    0xA0: ('BIOS_A0', bios_a0, 0), 0xB0: ('BIOS_B0', bios_unknown, 0), 0xC0: ('BIOS_C0', bios_unknown, 0),
    0x8004609C: ('SetGeomScreen', 0, 1),      # GTE control register (COP2 not emulated)
    0x8004607C: ('SetGeomOffset', 0, 2),
    0x8004A4C0: ('VSync', 0, 1),              # root-counter wait loop
    0x80048474: ('ClearOTagR', clear_otag_r, 2),
    # libcd command write (CdControl/CdControlF/CdControlB...): the drive's acknowledge
    # interrupt never arrives here. 0 = command accepted; the command byte is logged (the
    # parameter block's contents are compared through RAM).
    0x80043338: ('CD_command', 0, 1),
    # Game wrapper around libspu reverb setup (SPU transfers/callbacks); its 3 arguments are logged.
    0x8002D494: ('Sound_SetReverb', 0, 3),
    # libgpu sync (DrawSync's worker, entered through its function table): polls GPU status bits.
    0x8004A350: ('GPU_sync', 0, 1),
}


def replay_call(name):
    """Stub for a CD/SPU-bound call recorded from the real run (capture.py init): the next record must
    name the same routine with the same arguments; its RAM changes are applied and its v0 returned."""
    def stub(m):
        if m.replay_at >= len(m.replay):
            raise RuntimeError(f'replay exhausted at {name}({m.reg("a0"):#x}, {m.reg("a1"):#x})')
        rec = m.replay[m.replay_at]; m.replay_at += 1
        if (rec['fn'], rec['a0'], rec['a1']) != (name, m.reg('a0'), m.reg('a1')):
            raise RuntimeError(f"replay mismatch: called {name}({m.reg('a0'):#x}, {m.reg('a1'):#x}), "
                               f"recorded {rec['fn']}({rec['a0']:#x}, {rec['a1']:#x})")
        for address, data in rec['writes']:
            # The recorded run's own stack frames are not results of the call; replaying them
            # would overwrite live frames of the (differently sized) compiled callers.
            if STACK_WINDOW[0] <= address < STACK_WINDOW[1]:
                continue
            m.write(address, bytes.fromhex(data))
        # The recording loaded the candidate's rows. The other image's own disc holds its code in the
        # rows it loads at a component's base (row 40 -> Select Extension, row 43 -> CE Select Assets).
        for base, at, code in m.disc_regions:     # only for the load that brings in that component
            if rec['fn'] == 'Archive_LoadEntry' and rec['a1'] == base:
                m.write(at, code)
        m.log.append(('replayed', name, rec['a0'], rec['a1']))
        return rec['v0']
    return stub


REPLAY_STUBS = {0x8001F6C0: ('Archive_LoadEntry', replay_call('Archive_LoadEntry'), 2),
                0x8002CDF4: ('Sound_OpenBankGroup', replay_call('Sound_OpenBankGroup'), 2)}


def bios_stubs(replay=False):
    return {**STUBS, **(REPLAY_STUBS if replay else {})}


def discover(snapshot, frames=3, extra=None):
    ram, scratch, meta = load_snapshot(snapshot)
    stubs = bios_stubs()
    stubs.update(extra or {})
    m = Machine(ram, scratch, stubs, trace_io=True)
    handler = handler_entry(m, meta)
    for i in range(frames):
        m.io.clear(); m.log.clear()
        try:
            m.call(handler, limit=5_000_000)
            print('frame', i, 'returned after', m.steps, 'steps')
        except RuntimeError as e:
            print('frame', i, e)
        pcs = {}
        for pc, access, address, size, value in m.io:
            pcs.setdefault(pc, set()).add(address)
        for pc in sorted(pcs):
            print(f'  IO pc={pc:08X} addr={sorted(hex(a) for a in pcs[pc])[:4]}')
        for entry in m.log:
            print('  stub', entry[0], [hex(a) for a in entry[1]], hex(entry[3]))


def handler_entry(m, meta):
    """The state-13 handler the snapshot's main loop calls (state table entry, relinked)."""
    return int(meta.get('frame_entry', '0'), 16) or int(meta['handler'], 16)


PRELINK = Path(r'C:/Bust a Groove 2 CE/BAG2_build/candidate/prelink')


def compiled_regions(work):
    """Compile this checkout's C exactly as ce_c.py does (plan only; no Studio, no disc) into `work`.
    Returns the import plan's regions: name -> dict(component, address, bytes) in Studio layout."""
    import ce_c, ce_c_functions as F
    F.WORK = Path(work)
    manifest, components, images = ce_c.workspace_bytes(ROOT / 'patches/ghidra/edits.json')
    applied = json.loads((ROOT / 'BAG2_build/generated/c_source/applied.json').read_text())
    previous = applied.get('functions', {}).get('regions', {})
    plan, changes = F.plan_functions(previous, components, images)
    return plan['regions'], changes


def relinked_regions(regions, work, prelink=PRELINK):
    """Apply Studio-layout regions to the candidate's pre-relink files and run the build's own final
    relink (tools/relayout.py). Returns [(runtime address, bytes)] of every region after the relink."""
    import ce_ghidra as G, relayout
    work = Path(work); work.mkdir(parents=True, exist_ok=True)
    files = {n: bytearray((Path(prelink) / n).read_bytes()) for n in ('SLUS_011.59', 'BUST2.BIN')}
    manifest = json.loads(G.MANIFEST.read_text())
    comps = {c['name']: c for c in manifest['components']}
    spans = {}
    for name, reg in regions.items():
        c = comps[reg['component']]
        off, size = G.span(bytes(files[c['file']]), c['locator'])
        at = int(reg['address'], 16) - int(c['base'], 16)
        data = bytes.fromhex(reg['bytes'])
        files[c['file']][off + at:off + at + len(data)] = data
        spans[name] = (c, at, len(data))
    src = {n: work / ('in_' + n) for n in files}
    dst = {n: work / ('out_' + n) for n in files}
    for n, d in files.items():
        src[n].write_bytes(d)
    relayout.apply(src, dst)
    out = {n: dst[n].read_bytes() for n in files}
    result = []
    for name, (c, at, size) in spans.items():
        off, _ = G.span(out[c['file']], c['locator'])
        result.append((int(c['base'], 16) + at, out[c['file']][off + at:off + at + size], name))
    return result, out['SLUS_011.59']


def symbolizer():
    """Nearest-preceding names for diff reports (select annotations + main globals)."""
    names = {}
    for f in ('decomp/character_select/annotations.json', 'decomp/main_executable/annotations.json'):
        a = json.loads((ROOT / f).read_text())
        for sec in a.get('sections', []):
            for fn in sec.get('functions', []):
                names[int(fn['entry'], 16)] = fn['name']
        for g in a.get('globals', []) + a.get('externals', []):
            try:
                names[int(g['address'], 16)] = g['name']
            except (KeyError, ValueError):
                pass
    keys = sorted(names)
    import bisect
    def name(a):
        i = bisect.bisect_right(keys, a) - 1
        return f'{names[keys[i]]}+{a - keys[i]:#x}' if i >= 0 and a - keys[i] < 0x400 else f'{a:08X}'
    return name


def ranges(a, b, base=0x80000000):
    """Differing byte ranges between two equal-length buffers."""
    out, i, n = [], 0, len(a)
    import itertools
    diff = [j for j in range(0, n, 4) if a[j:j + 4] != b[j:j + 4]]
    for j in diff:
        if out and j - out[-1][1] <= 8:
            out[-1][1] = j + 4
        else:
            out.append([j, j + 4])
    return [(base + x, base + y) for x, y in out]


def script_frames(script):
    """Expand a pad script: list of (frames, {side: [buttons]}) into per-frame (held, pressed) pairs."""
    prev = [0, 0]
    for count, held in script:
        for k in range(count):
            now = [sum(BUTTONS[b] for b in held.get(s, ())) for s in (0, 1)]
            yield [(now[s], now[s] & ~prev[s]) for s in (0, 1)]
            prev = now


def run_pair(ram_a, ram_b, scratch, meta, script, exe=None, stop_on_state_change=True, report=None, replay=None,
             regions_b=()):
    """Run A and B frame by frame. Returns (frames run, first difference or None). With `replay`
    (records from capture.py init), the snapshot is paused on CharacterSelect_Init: the first call is
    Init itself, with the recorded archive loads and sound-bank open replayed, then frames follow."""
    sym = symbolizer()
    a = Machine(ram_a, scratch, bios_stubs(replay is not None), exe=exe)
    b = Machine(ram_b, scratch, bios_stubs(replay is not None), exe=exe)
    for m in (a, b):
        m.replay = list(replay or [])
    b.disc_regions = list(regions_b)
    entry = handler_entry(a, meta)
    state = a.linked(0x8005E7B4)
    code = [(x, y) for x, y in meta.get('code_ranges', [])]
    for i, pads in enumerate(script_frames(script)):
        for m in (a, b):
            for side, (held, pressed) in enumerate(pads):
                m.pad(side, held, pressed)
            m.log.clear()
        first = int(meta['handler'], 16) if (replay is not None and i == 0) else entry
        sp = int(meta['registers']['sp'], 16) if first != entry else STACK_TOP
        try:
            va = a.call(first, sp=sp)
        except RuntimeError as e:
            return i, dict(kind='A failed', error=str(e), frame=i)
        try:
            vb = b.call(first, sp=sp)
        except RuntimeError as e:
            return i, dict(kind='B failed', error=str(e), frame=i)
        ma, mb = a.read(0x80000000, 0x200000), b.read(0x80000000, 0x200000)
        diffs = [(x, y) for x, y in ranges(ma, mb)
                 if not (STACK_WINDOW[0] <= x < STACK_WINDOW[1]) and not any(c0 <= x < c1 for c0, c1 in code)]
        # Bpe_Decompress (Main 80035DC4) saves its caller's s0/s1 at scratchpad +0/+4 and restores
        # them before returning: those two words reflect each caller's register allocation.
        sa, sb = a.read(SCRATCH + 8, 0x3F8), b.read(SCRATCH + 8, 0x3F8)
        problem = None
        if diffs:
            problem = dict(kind='ram', ranges=[(sym(x), hex(x), y - x, ma[x - 0x80000000:y - 0x80000000].hex()[:64],
                                                mb[x - 0x80000000:y - 0x80000000].hex()[:64]) for x, y in diffs[:12]])
        elif sa != sb:
            problem = dict(kind='scratchpad', ranges=[(hex(x), y - x, sa[x - SCRATCH - 8:y - SCRATCH - 8].hex()[:64],
                                                       sb[x - SCRATCH - 8:y - SCRATCH - 8].hex()[:64])
                                                      for x, y in ranges(sa, sb, SCRATCH + 8)][:12])
        elif a.log != b.log:
            k = next(j for j, (p, q) in enumerate(zip(a.log + [None], b.log + [None])) if p != q)
            problem = dict(kind='calls', index=k, a=a.log[k:k + 3], b=b.log[k:k + 3])
        elif va != vb and first == entry:
            # (CharacterSelect_Init's v0 is dead: its caller, the overlay loader, calls 800227EC
            # right after the jalr at 8001EB84, so Init's return is not compared.)
            problem = dict(kind='return', a=va, b=vb)
        if report:
            report(i, a, b)
        if problem:
            problem['frame'] = i
            return i + 1, problem
        if stop_on_state_change and struct.unpack('<i', a.read(state, 4))[0] != 13:
            return i + 1, None
    return i + 1, None


if __name__ == '__main__':
    if sys.argv[1] == 'discover':
        discover(sys.argv[2])
