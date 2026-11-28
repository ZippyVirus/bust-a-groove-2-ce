"""Find jal callers of a target and resolved lui+offset references to an address range, in the retail exe
and/or overlay payloads.  usage: xref.py <lo> [hi] [ovl:<file>:<base> ...]"""
import sys, struct, re
import rdis
lo = int(sys.argv[1], 16); hi = int(sys.argv[2], 16) if len(sys.argv) > 2 and not sys.argv[2].startswith('ovl') else lo + 1
mods = [('exe',) + rdis.load_exe()]
for a in sys.argv[2:]:
    if a.startswith('ovl:'):
        _, f, base = a.split(':', 2) if a.count(':') == 2 else (None, *a[4:].rsplit(':', 1))
        mods.append((f, int(base, 16), open(f, 'rb').read()))
for name, base, data in mods:
    lines = rdis.dis(base, data, base, base + len(data) - (len(data) % 4))
    for ln in lines:
        m = re.search(r'jal\s+0x([0-9a-f]+)', ln)
        hit = False
        if m and lo <= int(m.group(1), 16) < hi: hit = True
        m2 = re.search(r'[;\[=]([0-9A-F]{8})\]?\s*$', ln)
        if m2 and lo <= int(m2.group(1), 16) < hi: hit = True
        m3 = re.search(r'(?:j|jal)\s+0x([0-9a-f]+)', ln)
        if m3 and lo <= int(m3.group(1), 16) < hi: hit = True
        if hit: print(name.split('/')[-1], ln)
