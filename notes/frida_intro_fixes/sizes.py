from pathlib import Path
import subprocess
b=Path('tools/toolchains/psn00bsdk-0.24/bin');gcc=b/'mipsel-none-elf-gcc.exe';objdump=b/'mipsel-none-elf-objdump.exe'
for opt in ('-Os','-Oz','-O2','-O3'):
 subprocess.run([str(gcc),'-march=r3000','-mabi=32','-msoft-float','-mno-abicalls','-fno-pic','-G0',opt,'-ffreestanding','-fno-builtin','-c','decomp/frida_stage/readable/ready_go.c','-o','notes/frida_intro_fixes/try.o'],check=True)
 print(opt,subprocess.check_output([str(objdump),'-h','notes/frida_intro_fixes/try.o'],text=True))
