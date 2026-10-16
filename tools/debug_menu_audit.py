"""Read-only debug-menu research, USA source image. Requires capstone.

Writes disassembly evidence and hashes; never changes the game or emulator.
Run: python tools/debug_menu_audit.py
"""
from pathlib import Path
import hashlib
import json
import struct
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
from capstone.mips import MIPS_OP_MEM, MIPS_OP_REG
from bust2inv import table

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'notes/debug_menu_research'
BASE = 0x8008F6C0


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    archive = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    exe_raw = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    regions = {'exe': (0x80010000, exe_raw[0x800:])}
    for number, label in [(2, 'title'), (3, 'stage'), (4, 'flow'), (5, 'select')]:
        offset, size = table(archive)[number]
        block = archive[offset:offset + size]
        assert block[:4] == b'DBI_'
        regions[label] = (BASE, block[12:])
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    decoded = {}
    for label, (base, body) in regions.items():
        # Decode words independently so embedded data cannot end the scan.
        instructions = []
        for offset in range(0, len(body) - 3, 4):
            instructions.extend(md.disasm(body[offset:offset+4], base + offset))
        decoded[label] = instructions
        (OUT / f'{label}.asm').write_text('\n'.join(
            f'{i.address:08X}: {i.bytes.hex():8s} {i.mnemonic:8s} {i.op_str}'
            for i in instructions) + '\n', encoding='utf-8')
    refs = []
    targets = {0x8005FC7C, 0x8005E6A4, 0x8005E7B4, 0x80060CC0,
               0x80060CC4, 0x8005FB90, 0x8005FB94}
    # Short local constant propagation only. Report candidates, not proven xrefs.
    for label, instructions in decoded.items():
        known = {}
        for ins in instructions:
            ops = ins.operands
            for operand in ops:
                if operand.type == MIPS_OP_MEM and operand.mem.base in known:
                    value, origin = known[operand.mem.base]
                    address = (value + operand.mem.disp) & 0xFFFFFFFF
                    if address in targets:
                        refs.append(dict(region=label, pc=f'0x{ins.address:08X}',
                                         target=f'0x{address:08X}',
                                         origin=f'0x{origin:08X}',
                                         instruction=f'{ins.mnemonic} {ins.op_str}'))
            if ins.mnemonic == 'lui' and len(ops) == 2:
                known[ops[0].reg] = (ops[1].imm << 16, ins.address)
            elif ins.mnemonic in ('addiu', 'ori') and len(ops) == 3 and ops[1].reg in known:
                value, origin = known[ops[1].reg]
                value = value + ops[2].imm if ins.mnemonic == 'addiu' else value | ops[2].imm
                known[ops[0].reg] = (value & 0xFFFFFFFF, origin)
            elif ops and ops[0].type == MIPS_OP_REG and ins.mnemonic not in (
                'sw', 'sh', 'sb', 'beq', 'bne', 'bgez', 'bltz', 'bgtz', 'blez', 'jr'):
                known.pop(ops[0].reg, None)
            known = {r: v for r, v in known.items() if ins.address - v[1] <= 48}
            if ins.mnemonic in ('j', 'jr', 'jal', 'jalr'):
                known.clear()
    states = struct.unpack_from('<34I', exe_raw, 0x8004F778 - 0x80010000 + 0x800)
    route_offset = 0x800526AC - 0x80010000 + 0x800
    routes = [list(exe_raw[route_offset + i * 17:route_offset + (i + 1) * 17])
              for i in range(4)]
    assert states[6:8] == (0x800987F8, 0x80098A5C)
    assert states[26:28] == (0x80092450, 0x800927F8)
    assert states[32:34] == (0x80024EA0, 0x8002A798)
    assert all([route[7], route[12], route[16]] == [11, 11, 6] for route in routes)
    # Guard the decisive instructions against an incorrect region or source.
    expected = {
        'flow': {0x80096338: '7cfcc290', 0x80096398: '000028ad',
                 0x80096B8C: '7cfc4490', 0x80096B90: '07000324',
                 0x80096B9C: '0c000224', 0x80096BA4: '10000224',
                 0x80096BE0: '1a000224'},
        'exe': {0x8001FEAC: '7cfc40a0', 0x800229DC: '0000c3a4',
                0x800229E0: '0200c2a4', 0x800229E4: '0400c4a4',
                0x8001E988: '80180300'},
    }
    for region, checks in expected.items():
        base, data = regions[region]
        for pc, hex_bytes in checks.items():
            assert data[pc-base:pc-base+4].hex() == hex_bytes, (region, hex(pc))
    audit = dict(scope='Static source analysis; xref candidates require manual control-flow review',
                 sha256={label: hashlib.sha256(body).hexdigest()
                         for label, (_, body) in regions.items()}, references=refs,
                 state_table={str(index): f'0x{value:08X}' for index, value in enumerate(states)},
                 route_table_address='0x800526AC', route_rows=routes,
                 final_stage_positions=[7, 12, 16],
                 instruction_guards_checked=sum(len(c) for c in expected.values()))
    (OUT / 'audit.json').write_text(json.dumps(audit, indent=2) + '\n', encoding='utf-8')
    print(f'Wrote disassembly for {len(regions)} regions and {len(refs)} candidate references to {OUT}')
    print('Verified 34 state pointers, four 17-byte routes, and final bosses at indices 7/12/16.')
    print(f'Checked {audit["instruction_guards_checked"]} decisive source instructions.')


if __name__ == '__main__':
    main()
