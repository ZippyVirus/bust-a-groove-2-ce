"""ExtAssembler: tools/build_debug_menu.Assembler plus the opcodes Frida's attack effect needs.

Added: lb lh sra srl(var no) slt sltu slti mult multu div mflo bltz bgez bgtz blez jalr,
pseudo-ops: move rd, rs / li rd, imm32 / b label.  Unchanged syntax otherwise (labels 'x:',
'la reg, value', '#' comments, HI()/LO()).  Upstreaming = paste the extra elif branches into
Assembler.finish() (build_debug_menu.py) - nothing else changes.
"""
import re, struct, sys
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from build_debug_menu import Assembler, REG


class ExtAssembler(Assembler):
    def add(self, source):
        out = []
        for raw in source.splitlines():
            line = raw.split('#')[0].strip()
            if line.startswith('move '):
                _, rd, rs = line.replace(',', ' ').split()
                line = f'addu {rd}, {rs}, zero'
            elif line.startswith('li '):
                _, rd, v = line.replace(',', ' ').split()
                v = int(v, 0) & 0xFFFFFFFF
                if v < 0x8000 or v >= 0xFFFF8000:
                    line = f'addiu {rd}, zero, {v - (1 << 32) if v >= 0x80000000 else v}'
                elif v < 0x10000:
                    line = f'ori {rd}, zero, {v}'
                else:
                    line = f'lui {rd}, {v >> 16}\nori {rd}, {rd}, {v & 0xFFFF}'
            elif line.startswith('b '):
                line = 'beq zero, zero, ' + line[2:].strip()
            out.append(line)
        super().add('\n'.join(out))

    def finish(self):
        out = bytearray()
        r = lambda x: REG[x]
        n = self.number
        for index, line in enumerate(self.lines):
            here = self.base + index * 4
            op, *args = (re.split(r'[\s,()]+', line.rstrip(')')) if 'HI(' not in line and 'LO(' not in line
                         else line.replace(',', ' ').split())
            if op in ('lb', 'lh'):
                w = {'lb': 32, 'lh': 33}[op] << 26 | r(args[2]) << 21 | r(args[0]) << 16 | n(args[1]) & 0xffff
            elif op == 'sra':
                w = r(args[1]) << 16 | r(args[0]) << 11 | n(args[2]) << 6 | 3
            elif op in ('slt', 'sltu'):
                w = r(args[1]) << 21 | r(args[2]) << 16 | r(args[0]) << 11 | {'slt': 42, 'sltu': 43}[op]
            elif op == 'slti':
                w = 10 << 26 | r(args[1]) << 21 | r(args[0]) << 16 | n(args[2]) & 0xffff
            elif op in ('mult', 'multu', 'div'):
                w = r(args[0]) << 21 | r(args[1]) << 16 | {'mult': 0x18, 'multu': 0x19, 'div': 0x1a}[op]
            elif op == 'mflo':
                w = r(args[0]) << 11 | 0x12
            elif op in ('bltz', 'bgez', 'bgtz', 'blez'):
                delta = (n(args[1]) - (here + 4)) // 4
                assert -32768 <= delta < 32768
                if op in ('bltz', 'bgez'):
                    w = 1 << 26 | r(args[0]) << 21 | (0 if op == 'bltz' else 1) << 16 | delta & 0xffff
                else:
                    w = (7 if op == 'bgtz' else 6) << 26 | r(args[0]) << 21 | delta & 0xffff
            elif op == 'jalr':
                w = r(args[0]) << 21 | 31 << 11 | 9
            else:
                sub = Assembler(self.base)
                sub.labels = self.labels
                sub.lines = [line]
                sub.base = here           # branches are relative to this line
                out.extend(sub.finish())
                continue
            out.extend(struct.pack('<I', w))
        return bytes(out)
