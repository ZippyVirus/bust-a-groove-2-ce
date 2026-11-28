"""Compile shared BAG1 framing/countdown helpers into Hamm's mapped padding.

The initial stage baseline stays frozen. Run through the guarded Studio plan
in notes/port_regressions_20261024/patch_workspace.py, then export/build normally.
Frida compiles the same header through ce_c.py.
"""
from pathlib import Path
import subprocess
from ce_c_functions import toolchain

ROOT=Path(__file__).resolve().parents[1]
WORK=ROOT/'BAG2_build/generated/bag1_stage_presentation'
FRAMING,READY,WRAPPER=0x801DB2F8,0x801DBBF8,0x801DB7B8
SCALE=0x801DB4F0  # reviewed zero padding after animation thunks, before DB6B8
# Hamm's camera block (tools/hamm_stage.py frida_camera.build at 801DC1B8): camera.c goes in
# the director's zeroed BAG1 event-handler range. Its first word, 801DDFC8, is the DELAY SLOT of
# the director's exit `j 800196B0` at 801DDFC4 and must stay a nop (code there ran on every
# solo exit and hid the entry's stage-object pointer from the relink, 2026-10-29).
HAMM_CAMERA_BASE,HAMM_EXIT_SLOT,HAMM_CAMERA_C,HAMM_CAMERA_END=0x801DC1B8,0x801DDFC8,0x801DDFD0,0x801DE9C0
ANGLE=0x801DB804  # Hamm's former pose helper (0xB4 bytes before the live hype byte B8B8; cleared 2026-11-27)
# 2026-11-27: Hamm's overflow block for camera.c helpers (Bag1Camera_DirectCE, Bag1Camera_SoloSpan) that do not fit
# after camera.c in his block; it is the former floor-clipper block (tools/hamm_floor.BLOCK, zero in the package and at run time).
HAMM_FEVER,HAMM_FEVER_END=0x801E10D0,0x801E1780

def compile_helpers():
    WORK.mkdir(parents=True,exist_ok=True)
    source=WORK/'presentation.c'
    header=(ROOT/'decomp/frida_stage/readable/bag1_presentation.h').as_posix()
    source.write_text('''typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;
#define R(type,addr) (*(type volatile *)(addr))
#define BAG1_PRESENTATION_LINKAGE
extern void Hud_DrawBanner_80092A10(void), Hud_DrawBanner_80092B28(void);
extern void Camera_BuildMatrix(void), HammCamera_Update(void), HammCamera_C(void);
extern void Camera_LookAt(const void *target);
''' + f'#include "{header}"\n' + '''
/* 2026-11-27: Hamm's own pose helper Bag1Stage_CameraAngle (801DB804, a second copy of the eye clamp) is gone: his
 * director's pose stub 801DF4BC jumps to camera.c's FridaCamera_Angle like every port's (tools/bag1_shared_camera.py). */
/* Hamm's camera is the shared decomp/frida_stage/readable/camera.c (framing,
 * Ready/Go, BAG1 intro and BAG1 attack front shot), compiled into his camera
 * block's dead event-handler range (HAMM_CAMERA_C); the wrapper only enters it. */
void Bag1Stage_CameraUpdate(void)
{
    HammCamera_C();
}
''')
    script=WORK/'presentation.ld'
    script.write_text(f'''OUTPUT_ARCH(mips)
PROVIDE(Hud_DrawBanner_80092A10 = 0x80092A10);
PROVIDE(Hud_DrawBanner_80092B28 = 0x80092B28);
PROVIDE(Camera_BuildMatrix = 0x80017A50);
PROVIDE(Camera_LookAt = 0x80017998);
PROVIDE(HammCamera_Update = 0x801DF528);
PROVIDE(HammCamera_C = 0x{HAMM_CAMERA_C:X});
SECTIONS {{
 .framing 0x{FRAMING:X} : {{ *(.text.Bag1Stage_ApplyFraming) }}
 .ready 0x{READY:X} : {{ *(.text.Bag1Stage_ReadyGoDraw) }}
 .scale 0x{SCALE:X} : {{ *(.text.Bag1Stage_ApplyActorScale) }}
 .wrapper 0x{WRAPPER:X} : {{ *(.text.Bag1Stage_CameraUpdate) }}
 /DISCARD/ : {{ *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) }}
 ASSERT(SIZEOF(.framing) <= 0x1C0, "framing overflow")
 ASSERT(SIZEOF(.ready) <= 0x1C0, "countdown overflow")
 ASSERT(SIZEOF(.scale) <= 0x1C0, "actor scale overflow")
 ASSERT(SIZEOF(.wrapper) <= 0x4C, "camera wrapper overlaps the former angle helper")
}}
''')
    tc=toolchain();obj=WORK/'presentation.o';elf=WORK/'presentation.linked'
    subprocess.run([str(tc['gcc']),'-march=r3000','-mtune=r3000','-mabi=32',
        '-msoft-float','-mno-abicalls','-fno-pic','-G0','-Os','-ffreestanding',
        '-fno-builtin','-ffunction-sections','-fno-unwind-tables',
        '-fno-asynchronous-unwind-tables','-c',str(source),'-o',str(obj)],check=True)
    subprocess.run([str(tc['ld']),'--no-undefined','--fatal-warnings','-T',str(script),
        '-o',str(elf),str(obj)],check=True)
    copy=tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')
    result={}
    for name,address in [('framing',FRAMING),('ready',READY),('scale',SCALE),('wrapper',WRAPPER)]:
        path=WORK/(name+'.bin')
        subprocess.run([str(copy),'-O','binary','-j','.'+name,str(elf),str(path)],check=True)
        result[address]=path.read_bytes()
    (WORK/'presentation.dis.txt').write_text(subprocess.check_output([str(tc['objdump']),'-d',str(elf)],text=True))
    return result

def compile_camera(base,camera_base,creport,work):
    """decomp/frida_stage/readable/camera.c compiled at `base` for a tools/frida_camera.py block at
    `camera_base` (its build report gives state/extras/solo_ticks). Returns (code, symbols)."""
    from frida_camera import START, DIRECTOR
    source=ROOT/'decomp/frida_stage/readable/camera.c'
    work.mkdir(parents=True,exist_ok=True)
    obj,elf,out=work/'camera.o',work/'camera.elf',work/'camera.bin'
    state=int(creport['state'],16);extras=int(creport['extras'],16)
    tc=toolchain();tool=lambda n:str(tc['gcc']).replace('gcc.exe',n+'.exe')
    subprocess.run([str(tc['gcc']),'-march=r3000','-mtune=r3000','-mabi=32','-msoft-float','-mno-abicalls',
        '-fno-pic','-G0','-Os','-ffreestanding','-fno-builtin','-ffunction-sections','-fno-unwind-tables',
        '-fno-asynchronous-unwind-tables','-Wall','-Werror',
        *(['-DBAG1_SCALE_EXTERNAL','-DBAG1_PRESENTATION_EXTERNAL'] if base==HAMM_CAMERA_C else []),
        # The Fever-centre wrapper (decomp/ports/bag1_fever_centre.h) is included by camera.c itself since 2026-11-27,
        # for every stage alike (it was force-included here for the generated stages only).
        f'-DBAG1_CAMERA_STATE={state:#x}u',
        f'-DBAG1_CAMERA_EXTRA={extras:#x}u',f'-DBAG1_SOLO_TICKS={creport["solo_ticks"]}',
        '-c',str(source),'-o',str(obj)],check=True)
    script=work/'camera.ld'
    script.write_text(f'''OUTPUT_ARCH(mips)
Bag1Camera_Decode = {camera_base:#x};
Bag1Camera_Direct = {camera_base+DIRECTOR-START:#x};
{f'Bag1Stage_ApplyActorScale = {SCALE:#x};' if base==HAMM_CAMERA_C else ''}
{f'Bag1Stage_ApplyFraming = {FRAMING:#x}; Bag1Stage_ReadyGoDraw = {READY:#x};' if base==HAMM_CAMERA_C else ''}
Camera_LookAt = 0x80017998;
Camera_BuildMatrix = 0x80017A50;
Hud_DrawBanner_80092A10 = 0x80092A10;
Hud_DrawBanner_80092B28 = 0x80092B28;
SECTIONS {{
{f' .fever {HAMM_FEVER:#x} : {{ *(.text.Bag1Camera_DirectCE) *(.text.Bag1Camera_SoloSpan) *(.text.Bag1Camera_SideRecords) }}' if base==HAMM_CAMERA_C else ''}
 .text {base:#x} : {{ *(.text.FridaCamera_Update) *(.text*) *(.rodata*) }}
 .data : {{ *(.data*) *(.bss*) *(.sbss*) *(COMMON) }}
 /DISCARD/ : {{ *(.reginfo .MIPS.* .pdr .comment .note* .gnu.attributes) }}
 ASSERT(SIZEOF(.data) == 0, "camera.c must not use data")
}}
''')
    subprocess.run([tool('ld'),'--no-undefined','--fatal-warnings','-T',str(script),'-e','FridaCamera_Update',
                    str(obj),'-o',str(elf)],check=True)
    subprocess.run([tool('objcopy'),'-O','binary','-j','.text',str(elf),str(out)],check=True)
    names=subprocess.run([tool('nm'),str(elf)],check=True,capture_output=True,text=True).stdout
    symbols={n:int(a,16)&0xFFFFFFFF for a,_,n in (l.split() for l in names.splitlines() if len(l.split())==3)}
    if base==HAMM_CAMERA_C:
        fever=work/'camera_fever.bin'
        subprocess.run([tool('objcopy'),'-O','binary','-j','.fever',str(elf),str(fever)],check=True)
        symbols['.fever']=fever.read_bytes()
    return out.read_bytes(),symbols

def hamm_camera():
    """(code, symbols, fever) of camera.c for Hamm's block, entry FridaCamera_Update == HAMM_CAMERA_C; `fever` is the
    Fever-centre wrapper linked at HAMM_FEVER (2026-11-27)."""
    import hamm_stage, frida_camera
    _,timing=hamm_stage.chart()
    _,_,report=frida_camera.build(HAMM_CAMERA_BASE,timing)
    code,symbols=compile_camera(HAMM_CAMERA_C,HAMM_CAMERA_BASE,report,WORK/'hamm_camera')
    fever=symbols.pop('.fever')
    assert symbols['FridaCamera_Update']==HAMM_CAMERA_C and HAMM_CAMERA_C+len(code)<=HAMM_CAMERA_END,len(code)
    assert symbols['Bag1Camera_DirectCE']==HAMM_FEVER and HAMM_FEVER+len(fever)<=HAMM_FEVER_END,len(fever)
    return code,symbols,fever

if __name__=='__main__':
    for address,code in compile_helpers().items():print(f'{address:08X}: {len(code)} bytes')
