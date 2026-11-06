"""One-off: canonical timing-row packets of the accepted rainbow cases from the
previous source (HEAD 626722e), for test_rainbow_keeps_everything_but_the_burst.

The 2026-11-05 burst moved (fourth-box centre, 6x5 dots, emitted after the base
bar) and the 188x3 base moved into TimingGauge_Draw, so raw whole-buffer hashes
cannot match. The canonical form is every slot-3 payload in draw order, without
link addresses, minus the burst dots, the base tile and its draw-mode word."""
import hashlib, json, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import timing_display as T
import test_timing_display as TT

HUES = {0x7f7fff,0x7fffff,0x7fff7f,0xffff7f,0xff7f7f,0xff7fff}

def canonical(m):
    out = []; p = m.get(0x801EF00C,'I') & 0xffffff
    while p:
        tag = m.get(p,'I'); out.append(m.read(p+4,(tag>>24)*4)); p = tag & 0xffffff
    keep = []
    for i, k in enumerate(out):
        if len(k) >= 12 and k[3] == 0x60 and int.from_bytes(k[:3],'little') in HUES: continue
        if len(k) >= 12 and k[3] == 0x62 and k[8:12] == bytes.fromhex('bc000300'): continue
        if len(k) == 4 and i+1 < len(out) and out[i+1][3:4] == b'\x62' and out[i+1][8:12] == bytes.fromhex('bc000300'): continue
        keep.append(k.hex())
    return hashlib.sha256('|'.join(keep).encode()).hexdigest()

def run_rows(case):
    ref = json.loads((ROOT/'tools/testdata/timing_rainbow_accepted.json').read_text())
    return [dict(side=r['side'],age=r['age'],full=r['full'],canonical_sha256=case(r)) for r in ref['rows']]

def case_for(symbols):
    def case(row):
        side, age, full = row['side'], row['age'], row['full']
        m = TT.Machine(True); s = symbols['CE_TimingState']+side*20
        m.put(T.BINDINGS['g_GameType'],1,'h'); m.put(0x8005FC06,1,'B')
        m.put(0x8008A354,100); m.put(s+8,100)
        m.put(T.BINDINGS['g_BeatIndex'],8,'h'); m.put(T.BINDINGS['g_SectionTurn'],3,'B')
        m.put(T.BINDINGS['g_FramesSinceBar'],30,'h')
        m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
        m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
        m.put(s+4,179,'h'); m.put(s+6,age,'B'); m.put(s+7,3,'B')
        m.call(symbols['TimingGauge_Draw'],32+side*255,132,side,full)
        return canonical(m)
    return case

if __name__ == '__main__':
    head = subprocess.check_output(['git','-C',str(ROOT),'show','626722e:decomp/timing_display/timing_display.c'])
    tmp = ROOT/'decomp/timing_display/_head_timing_display.c'
    tmp.write_bytes(head)
    try:
        T.SOURCE = tmp; T.SLOTS = T.SLOTS[:14]
        T.WORK = Path(sys.argv[1])
        blobs, symbols = T.compile_code()
    finally:
        tmp.unlink()
    TT.TimingTests.blobs = blobs
    rows = run_rows(case_for(symbols))
    out = ROOT/'tools/testdata/timing_rainbow_canonical.json'
    out.write_text(json.dumps(dict(about=__doc__.splitlines()[0], source='626722e decomp/timing_display/timing_display.c',
        generator='notes/css_glyph_persist_20261105/make_rainbow_canonical.py', rows=rows), indent=1)+'\n')
    print(len(rows), 'rows ->', out)
