"""Extract the DBI_ overlay bodies of BAG1 Burger Dog (SHOP) and Hamm (HAM_), USA and JP.
Read-only on extracted/; writes notes/bdog_port/bin/*.bin. Run from the worktree root."""
import sys, struct, pathlib
sys.path.insert(0, 'tools')
from build_frida_model import kids
out = pathlib.Path('notes/bdog_port/bin'); out.mkdir(parents=True, exist_ok=True)
for disc, d in (('USA', 'extracted/BAG1_USA/PLAYER1E'), ('JPN', 'extracted/BAG1_JPN/PLAYER1')):
    for name in ('P_SHOPA1', 'P_SHOPB1', 'P_HAM_A1', 'P_HAM_B1'):
        b = pathlib.Path(d, name + '.DFS').read_bytes()
        k = kids(b)
        dbi = k[3]
        hdr = struct.unpack_from('<4sIII', dbi)
        body = dbi[12:]
        print(disc, name, 'children', [len(x) for x in k], 'hdr', hdr[0], [hex(x) for x in hdr[1:]], 'body', len(body))
        (out / f'{disc}_{name}.bin').write_bytes(body)
        (out / f'{disc}_{name}_dbi.bin').write_bytes(dbi)
