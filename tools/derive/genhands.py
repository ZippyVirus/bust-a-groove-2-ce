"""genhands.py: build tools/bag2_handtable.json (hand swaps and other node relinks per dancer costume).

Inputs: BUST2.BIN (clip events + overlays) and the main executable (handler/set-up tables).
For each dancer model entry (123..229, odd: 123-157 main costumes, 195-229 second costumes):
  overlay = entry - 36; char id from handemu.CHAR_ID; variant (char+6) = 0 for main, 1 for second costume [Likely]
  codes   = every type-1 event code in the entry's clips + the codes main sends at each clip start + 1..6
            (hand codes, kept even when no clip uses them so every hand variant gets placed and named)
  -> set-up transform copies, and per code: relinks + copies (handemu.py).
Usage: genhands.py BUST2.BIN SLUS_011.59 out.json
"""
import sys, os, json, struct
here = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, here); sys.path.insert(0, os.path.dirname(here))
import handemu as H, bag2anim as AN, bag2events as EV, bust2inv as INV

# 0x8002B03C..0x8002B160: sent to the dancer whenever a new clip starts (if char+5 < 2 and an unknown flag is 0)
START_ALL = [1, 4, 301]
START_BY_CHAR = {0: [1001], 1: [1101, 1103, 1111, 1113], 3: [1311], 4: [1411], 9: [1913, 1922], 10: [2001],
                 14: [2407, 2417], 16: [2601]}

def main(binpath, exe, outpath):
    data = open(binpath, 'rb').read(); rows = []; INV.walk(data, '', rows)
    R = {p: (k, b) for p, k, s, b in rows}
    x = open(exe, 'rb').read()
    tsz = struct.unpack_from('<I', x, 0x1C)[0]; t0 = struct.unpack_from('<I', x, 0x18)[0]
    main_img = b'\0' * (t0 - 0x80010000) + x[0x800:0x800 + tsz]
    INIT, EVT = H.tables(main_img)
    out = {}
    for e in list(range(123, 158, 2)) + list(range(195, 230, 2)):
        ov = e - 36; base = ov if ov <= 121 else ov - 72
        dbi = [p for p in R if p.startswith('/%d/' % ov) and R[p][0] == 'DBI_']
        if not dbi or base not in H.CHAR_ID or '/%d/1' % e not in R: continue
        img = R[dbi[0]][1][12:]
        cid = H.CHAR_ID[base]; var = 0 if e <= 157 else 1
        clips, _ = AN.clip_list(R['/%d/1' % e][1])
        codes = set()
        for c in clips:
            ev = EV.clip_events(c)
            if ev: codes |= {v for t, f, v in ev['events'] if t == 1}
        start = START_ALL + START_BY_CHAR.get(cid, [])
        copies, res, st = H.analyse(img, INIT[cid], EVT[cid], sorted(codes | set(start) | {1, 2, 3, 4, 5, 6}), var)
        out[str(e)] = {'overlay': ov, 'char_id': cid, 'variant': var, 'setup': st, 'start_codes': start,
                       'copies': {str(k): v for k, v in copies.items()},
                       'codes': {str(k): {'links': v['links'], 'copies': {str(a): b for a, b in v['copies'].items()}}
                                 for k, v in sorted(res.items())}}
    json.dump(out, open(outpath, 'w'), indent=1)
    print('wrote', outpath, len(out), 'entries')

if __name__ == '__main__':
    main(*sys.argv[1:4])
