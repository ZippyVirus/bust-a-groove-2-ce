import json, subprocess, sys, re, os, csv
R = os.getcwd()
S = os.environ.get('BAG2_REVIEW_IMG', 'review_img')  # written by mkimg.py; run from repo root
OD = os.path.join(R, 'tools/toolchains/psn00bsdk-0.24/bin/mipsel-none-elf-objdump.exe')
names = {}
def add(a, n):
    names.setdefault(int(a, 16), n)
for r in csv.DictReader(open('decomp/character_select/symbols.csv')):
    add(r['address'], r['name'])
m = json.load(open('decomp/main_executable/annotations.json'))
for k in ('externals', 'globals'):
    for x in m.get(k, []):
        add(x['address'], x['name'])
for x in json.load(open('decomp/character_select/annotations.json'))['externals']:
    add(x['address'], x['name'])
for f in ('decomp/character_select/raw/external/_index.csv', 'decomp/character_select/raw/linked/_index.csv'):
    for r in csv.DictReader(open(f)):
        add(r['entry'], r['name'])
comps = {'cs': ('Character_Select', 0x8008F6C0), 'ext': ('Select_Extension', 0x80098000),
         'exe': ('Main_Executable', 0x80010000), 'gf': ('Game_Flow', 0x8008F6C0),
         'pick': ('Picker', 0x800A8000)}
JAL = re.compile(r'\b(jal|j)\s+0x([0-9a-f]+)')
MEM = re.compile(r'(-?\d+)\((\w+)\)')
def dis(comp, start, stop, which='live'):
    f, base = comps[comp]
    path = os.path.join(S, f + '.' + which + '.bin')
    out = subprocess.run([OD, '-D', '-z', '-b', 'binary', '-m', 'mips:3000', '-EL', '--adjust-vma=0x%x' % base,
                          '--start-address=0x%x' % start, '--stop-address=0x%x' % stop, path],
                         capture_output=True, text=True).stdout
    lines = [l.rstrip() for l in out.splitlines() if re.match(r'^[0-9a-f]{8}:', l)]
    regs = {}
    res = []
    for l in lines:
        a = int(l[:8], 16); ann = ''
        if a in names:
            res.append('            <%s>' % names[a])
        parts = l.split('\t')
        op = parts[2].strip() if len(parts) > 2 else ''
        ops = parts[3].strip().split(',') if len(parts) > 3 else []
        mm = JAL.search(l)
        if mm:
            ann = names.get(int(mm.group(2), 16), '?')
        if op == 'lui':
            regs[ops[0]] = int(ops[1], 16) << 16
        elif op in ('addiu', 'ori') and len(ops) == 3 and regs.get(ops[1]) is not None:
            imm = int(ops[2], 0)
            v = (regs[ops[1]] + imm) & 0xffffffff if op == 'addiu' else regs[ops[1]] | imm
            regs[ops[0]] = v; ann = '0x%08X %s' % (v, names.get(v, ''))
        else:
            m3 = MEM.match(ops[1]) if len(ops) == 2 else None
            if m3 and regs.get(m3.group(2)) is not None:
                v = (regs[m3.group(2)] + int(m3.group(1))) & 0xffffffff
                ann = '0x%08X %s' % (v, names.get(v, ''))
            if op and ops and not op.startswith(('s', 'b', 'j', 'mt', 'div', 'mult')):
                regs[ops[0]] = None
            if op in ('sll', 'sra', 'srl', 'slt', 'sltu', 'slti', 'sltiu', 'subu') and ops:
                regs[ops[0]] = None
            if op in ('jal', 'jalr'):
                for r in ('v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8', 't9', 'ra'):
                    regs.pop(r, None)
        res.append(l + ('    ; ' + ann if ann else ''))
    return '\n'.join(res)
if __name__ == '__main__':
    c = sys.argv[1]; a = int(sys.argv[2], 16); b = int(sys.argv[3], 16)
    w = sys.argv[4] if len(sys.argv) > 4 else 'live'
    print(dis(c, a, b, w))
