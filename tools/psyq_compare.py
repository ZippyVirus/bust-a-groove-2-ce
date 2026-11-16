#!/usr/bin/env python3
"""Which PsyQ library release did an executable link?

For every object module in several PsyQ library sets, find where its .text
(relocations masked) matches an executable exactly, then report per module
which releases match. Identical signatures across releases are searched once.

  python tools/psyq_compare.py --exe <SLUS_011.59> --exe <SLPM_862.19> \
      --set 4.4=<dir> --set 4.5=<dir> --set 4.6=<dir> ... --out report.json

Each --set is NAME=DIR, DIR holding *.LIB files. Only names, addresses and
release labels are written; no SDK or game bytes.
"""
from __future__ import annotations

import argparse
import collections
import hashlib
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import psyq_sigmatch as ps  # noqa: E402


def sig_key(words):
    h = hashlib.sha1()
    for d, m in words:
        h.update(struct.pack("<II", d, m))
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--exe", action="append", required=True)
    ap.add_argument("--set", action="append", required=True, help="NAME=DIR")
    ap.add_argument("--out", required=True)
    ap.add_argument("--min-words", type=int, default=6)
    args = ap.parse_args()

    exes = {}
    for e in args.exe:
        t_addr, text = ps.load_psx_exe(e)
        exes[os.path.basename(e)] = (t_addr, list(struct.unpack_from("<%dI" % (len(text) // 4), text)))

    sets = [s.split("=", 1) for s in args.set]
    sigs = {}                                  # key -> words
    owners = collections.defaultdict(list)     # key -> [(set, lib, module, exports)]
    per_set_modules = collections.Counter()
    for name, d in sets:
        for lf in sorted(f for f in os.listdir(d) if f.upper().endswith(".LIB")):
            for mod in ps.read_lib(os.path.join(d, lf)):
                if getattr(mod, "error", None):
                    continue
                for sec in mod.sections.values():
                    if sec.name != ".text" or not sec.data:
                        continue
                    w = ps.build_sig(sec)
                    if sum(1 for _d, m in w if m) < args.min_words:
                        continue
                    k = sig_key(w)
                    sigs[k] = w
                    owners[k].append((name, lf.upper(), mod.name, [x for x, s, _o in mod.xdefs if s == sec.num]))
                    per_set_modules[name] += 1
        print("loaded", name, per_set_modules[name], "modules", file=sys.stderr)
    print("unique signatures", len(sigs), file=sys.stderr)

    report = {"sets": [n for n, _ in sets], "exes": {}}
    for ename, (t_addr, ex_words) in exes.items():
        hits = {}  # addr -> list of (set, lib, module, exports, size)
        for k, w in sigs.items():
            a = ps.choose_anchor(w)
            if a is None:
                continue
            for h in ps.find_all(w, ex_words, a):
                addr = "0x%08X" % (t_addr + 4 * h)
                for o in owners[k]:
                    hits.setdefault(addr, []).append({"set": o[0], "lib": o[1], "module": o[2],
                                                       "exports": o[3], "size": 4 * len(w)})
        # Summaries: per (lib, module-name) which sets matched; per set coverage bytes.
        cover = collections.Counter()
        by_mod = {}
        for addr, lst in sorted(hits.items()):
            seen = set()
            for h in lst:
                if h["set"] not in seen:
                    cover[h["set"]] += h["size"]
                    seen.add(h["set"])
                key = "%s:%s@%s" % (h["lib"], h["module"], addr)
                by_mod.setdefault(key, set()).add(h["set"])
        report["exes"][ename] = {
            "coverage_bytes": dict(cover),
            "modules": {k: sorted(v, key=[n for n, _ in sets].index) for k, v in sorted(by_mod.items())},
        }
        print(ename, dict(cover), file=sys.stderr)
    with open(args.out, "w") as f:
        json.dump(report, f, indent=1)


if __name__ == "__main__":
    main()
