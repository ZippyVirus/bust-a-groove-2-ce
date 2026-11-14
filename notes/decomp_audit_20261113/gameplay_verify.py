"""Read-only inputs; compile analysis C and compare with original MIPS via Unicorn.
Run with the project Python. All outputs stay in gameplay_generated/.
No Studio, emulator, disc build, or runtime installation occurs.
"""
from pathlib import Path
import argparse, hashlib, json, random, struct, subprocess, sys

ROOT = Path(__file__).resolve().parents[2]
SHARED = Path('C:/Bust a Groove 2 CE')
parser = argparse.ArgumentParser()
parser.add_argument('--candidate-root', type=Path, default=SHARED/'BAG2_build/candidate',
    help='Pinned input folder containing prelink/ and files/; changed input hashes fail.')
candidate = parser.parse_args().candidate_root
OUT = Path(__file__).with_name('gameplay_generated')
sys.path.insert(0, str(SHARED/'BAG2_build/generated/controller_remapping/test_deps'))
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as R

def sha(b): return hashlib.sha256(b).hexdigest()
def run(args): return subprocess.check_output([str(x) for x in args], text=True)

OUT.mkdir(exist_ok=True)
tc = SHARED/'tools/toolchains/psn00bsdk-0.24/bin'
source = ROOT/'decomp/feature_integration/retail_xa_helpers.c'
obj, elf, binary, ld = [OUT/('xa.'+s) for s in ('o','elf','bin','ld')]
ld.write_text('OUTPUT_ARCH(mips)\nPROVIDE(CdControl = 0x80043F5C);\n'
    'PROVIDE(CdControlB = 0x800441CC);\nPROVIDE(CdMix = 0x8004431C);\n'
    'SECTIONS { .code 0x80100000 : { *(.text*) *(.rodata*) *(.data*) } '
    '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }\n')
flags = ['-march=r3000','-mtune=r3000','-mabi=32','-msoft-float','-mno-abicalls',
    '-fno-pic','-G0','-Os','-std=c11','-ffreestanding','-fno-builtin','-fno-common',
    '-fno-stack-protector','-fno-unwind-tables','-fno-asynchronous-unwind-tables','-Wall','-Werror']
retail = (SHARED/'extracted/USA/SLUS_011.59').read_bytes()
prelink = (candidate/'prelink/SLUS_011.59').read_bytes()
linked = (candidate/'files/SLUS_011.59').read_bytes()
assert sha(retail)=='9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab', 'Retail input changed'
assert sha(prelink)=='6806260481b9055a4c5933f26b8517206fee171e1fb8337888fd46f0d1d00ce7', 'Prelink input changed; supply pinned --candidate-root'
assert sha(linked)=='5a736f7128a9ea00709ec46fe16f7cc6f62fce1e8a68719f17ef2e4495ff4091', 'Linked input changed; supply pinned --candidate-root'
start, end = 0x800358C8, 0x80035AA8
def span(data,a,b): return data[a-0x80010000+0x800:b-0x80010000+0x800]
(OUT/'retail.bin').write_bytes(span(retail,start,end))
(OUT/'retail.dis.txt').write_text(run([tc/'mipsel-none-elf-objdump.exe','-D','-b','binary','-m','mips:3000','-EL',f'--adjust-vma={start}',OUT/'retail.bin']))
entries = [('StopNow',0x800358C8,0x80035930),('SeekFile',0x80035930,0x800359A0),
    ('ApplyCdMixVolume',0x800359A0,0x800359F8),('QueryPackedReadPosition',0x800359F8,0x80035A80),
    ('RequestFade',0x80035A80,0x80035AA8)]

def execute(native,name,address,arg,initial,config,reply,failures,cd_return):
    u = Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN)
    u.mem_map(0,0x200000)
    u.mem_write(start&0x1fffffff,span(target,start,end))
    u.mem_write(0x100000,compiled)
    u.mem_write(0x8A300+shift,bytes(initial))
    u.mem_write(0x5E6B8+shift,bytes([config]))
    u.reg_write(R.UC_MIPS_REG_SP,0x801FE000)
    u.reg_write(R.UC_MIPS_REG_RA,0x801FF000)
    u.reg_write(R.UC_MIPS_REG_A0,arg&0xffffffff)
    saved = [R.UC_MIPS_REG_S0+i for i in range(8)]
    for i,r in enumerate(saved): u.reg_write(r,0x12345000+i)
    calls=[]
    def hook(u,pc,size,data):
        nonlocal failures
        if pc not in (0x80043F5C,0x800441CC,0x8004431C): return
        a,b,c=[u.reg_read(r) for r in (R.UC_MIPS_REG_A0,R.UC_MIPS_REG_A1,R.UC_MIPS_REG_A2)]
        if pc==0x8004431C:
            calls.append(('mix',bytes(u.mem_read(a&0x1fffffff,4)).hex()))
            value=1
        else:
            calls.append((hex(pc),a,b,c))
            if a==0x10:
                u.mem_write(c&0x1fffffff,reply); value=cd_return
            elif pc==0x800441CC and failures:
                failures-=1; value=0
            else: value=1
        u.reg_write(R.UC_MIPS_REG_V0,value)
        u.reg_write(R.UC_MIPS_REG_PC,u.reg_read(R.UC_MIPS_REG_RA))
    u.hook_add(UC_HOOK_CODE,hook)
    entry=address if native else symbols['Retail_Xa_'+name]
    u.emu_start(entry,0x801FF000,count=10000)
    assert u.reg_read(R.UC_MIPS_REG_PC)==0x801FF000
    assert u.reg_read(R.UC_MIPS_REG_SP)==0x801FE000
    assert [u.reg_read(r) for r in saved]==[0x12345000+i for i in range(8)]
    return bytes(u.mem_read(0x8A300+shift,len(initial))),calls

rng=random.Random(0xBA62) # fixed reproducible cases
counts={}; tracks=[]
for track,target,shift,posbase in [('retail',retail,0,0x8008A338),
    ('ce_prelink',prelink,0,0x80038988),('ce_linked',linked,0x14A0,0x80038988)]:
    definitions=[f'-DXA_BSS_SHIFT={shift}',f'-DXA_FILE_POS_BASE={posbase}u']
    run([tc/'mipsel-none-elf-gcc.exe',*flags,*definitions,'-c',source,'-o',obj])
    run([tc/'mipsel-none-elf-ld.exe','--no-undefined','-T',ld,'-o',elf,obj])
    run([tc/'mipsel-none-elf-objcopy.exe','-O','binary','-j','.code',elf,binary])
    symbols = {f[-1]:int(f[0],16) for line in run([tc/'mipsel-none-elf-objdump.exe','-t',elf]).splitlines()
        if len(f:=line.split())>=6 and len(f[0])==8 and all(c in '0123456789abcdefABCDEF' for c in f[0])}
    compiled=binary.read_bytes()
    (OUT/(track+'.dis.txt')).write_text(run([tc/'mipsel-none-elf-objdump.exe','-dr',elf]))
    track_counts={}
    for name,a,b in entries:
        for i in range(512):
            initial=bytearray(rng.randbytes(128))
            struct.pack_into('<h',initial,0x50,(-1,0,7,223,-2)[i%5])
            config=(0,1,2,255)[i%4]
            reply=bytes((rng.randrange(256),(0,0x59,0x7f,0x80,0xff)[i%5],rng.randrange(256)))
            arg=(-17,-9,-8,-7,-1,0,1,7,8,223,255,256,511,0x7fffffff,-0x80000000)[i%15]
            values=[execute(native,name,a,arg,initial,config,reply,i%4,i%2) for native in (True,False)]
            assert values[0]==values[1],(track,name,i,values)
        track_counts[name]=512
        counts[name]=counts.get(name,0)+512
    tracks.append(dict(track=track,bss_shift=shift,file_positions_base=f'{posbase:08X}',
        definitions=definitions,compiled_elf_sha256=sha(elf.read_bytes()),cases=track_counts))
records=[]
for name,a,b in entries:
    r,p,l=(span(d,a,b) for d in (retail,prelink,linked))
    records.append(dict(name=name,start=f'{a:08X}',end_exclusive=f'{b:08X}',bytes=len(r),
        retail_sha256=sha(r),prelink_sha256=sha(p),linked_sha256=sha(l),
        prelink_identical=p==r,linked_identical=l==r,differential_cases=counts[name]))
result=dict(source_sha256=sha(source.read_bytes()),retail_exe_sha256=sha(retail),
    candidate_prelink_exe_sha256=sha(prelink),candidate_linked_exe_sha256=sha(linked),
    tracks=tracks,gcc_sha256=sha((tc/'mipsel-none-elf-gcc.exe').read_bytes()),
    compiler_flags=flags,unicorn_version=__import__('unicorn').__version__,ranges=records,
    total_cases=sum(counts.values()),
    limits='SDK replies are stubbed; compares shared XA RAM, ordered CD calls, SP and saved registers. '
        'Return registers and stack scratch excluded. No physical CD, frame timing or native emulator test.')
Path(__file__).with_name('gameplay_xa_verification.json').write_bytes((json.dumps(result,indent=2)+'\n').encode())
print(json.dumps(result,indent=2))
