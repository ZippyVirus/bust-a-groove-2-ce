"""Static inventory of the retail (USA) ending data loads per character (slot-5 command-3 records).
python ending_inventory.py   -> prints a table and writes ending_inventory.json (run from the repo root)
cmd 0/1 = stream the next CG pair (2 BUST2 rows of 62,000 B each; decomp/endings/README), 2 = display only,
3 = EndingBank_Load(winner, counter++)."""
import json, struct, sys
sys.path.insert(0, 'tools')
import ending_subtitles as es
R = es.Retail()
NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander', 'Kitty-N', 'Capoeira', 'Hiro', 'Bi-O', 'Robo-Z']
rows = {}
for c in range(12):
    p = R.ow(es.SCRIPT_TABLES + 5 * 0x48 + 4 * c) if False else None
    base = es.SCRIPT_TABLES + 5 * 0x48 + 4 * c
    p = R.ow(base)
    recs = []
    while True:
        t, k, _, a = struct.unpack('<IBBH', R.read(c, p, 8))
        if t & 0x80000000: break
        recs.append((t, k, a)); p += 8
    cmds = [(t, a) for t, k, a in recs if k == 3 and a in (0, 1, 2, 3)]
    files = [struct.unpack_from('<H', R.ovl, es.BANK_FILES - es.OVL3_BASE + 12 * c + 2 * i)[0] for i in range(6)]
    sizes = [R.arc.locate(f)[1] if f else 0 for f in files]
    n_cg = sum(1 for t, a in cmds if a in (0, 1))
    n_bank = sum(1 for t, a in cmds if a == 3)
    first = cmds[0][0] if cmds else None
    # bank loads in time order: bank 0 at start (CE ending_initial_bank / retail Stage init), then counter 1..
    bank_sizes = [sizes[i] for i in range(1, 1 + n_bank)]
    rows[c] = dict(name=NAMES[c], cg_cmds=n_cg, cg_files=2 * n_cg, cg_bytes=2 * n_cg * 62000, bank_loads=n_bank,
                   bank_rows=files, bank_sizes=sizes, bank_bytes_after_start=sum(bank_sizes),
                   first_data_cmd=first, cmds=cmds)
    print(f"{c:2} {NAMES[c]:9} CG cmds {n_cg} ({2*n_cg*62000/1024:6.0f} KB)  bank loads {n_bank} ({sum(bank_sizes)/1024:5.0f} KB)  "
          f"bank0 {sizes[0]/1024:5.1f} KB  first {first}  times {[t for t,a in cmds]}")
json.dump(rows, open('notes/ending_theme_preload_20261112/ending_inventory.json', 'w'), indent=1)
