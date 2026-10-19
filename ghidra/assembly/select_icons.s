# CE character-select helper routines. MIPS R3000, little-endian.
# Named addresses are filled by the asset/layout backend; edit the built functions
# directly in Ghidra for byte changes carried by the CE workspace export.
load:
 addiu sp, sp, -24
 sw ra, 16(sp)
 la a0, {atlas_rectangle}
 jal 0x80048234
 addiu a1, a0, 8
 # Copy live descriptors after retail has resolved all TIM pointers.
 la t0, 0x80096160
 la t1, {descriptors}
 addiu t2, zero, 216
copy_desc:
 lw t3, 0(t0)
 addiu t0, t0, 4
 sw t3, 0(t1)
 addiu t2, t2, -1
 bne t2, zero, copy_desc
 addiu t1, t1, 4
 # Extra positions use a complete Heat descriptor, including dimensions.
 addiu t4, zero, {extra_descriptors}
extra_desc:
 la t0, {descriptors}
 addiu t2, zero, 12
copy_heat:
 lw t3, 0(t0)
 addiu t0, t0, 4
 sw t3, 0(t1)
 addiu t2, t2, -1
 bne t2, zero, copy_heat
 addiu t1, t1, 4
 addiu t4, t4, -1
 bne t4, zero, extra_desc
 nop
 la t0, {frida_descriptor}
 la t1, {frida_palette}
 la t2, {frida_pixels}
 sw t1, 24(t0)
 sw t2, 28(t0)
 lw ra, 16(sp)
 j 0x80092928
 addiu sp, sp, 24
init:
 # Keep all arguments and the caller's stack arguments intact for the initializer.
 la t0, {group}
 la t1, {group_end}
clear:
 sw zero, 0(t0)
 addiu t0, t0, 4
 bne t0, t1, clear
 nop
 addiu sp, sp, -40
 lw t0, 56(sp)
 lw t1, 60(sp)
 lw t2, 64(sp)
 sw ra, 36(sp)
 sw t0, 16(sp)
 sw t1, 20(sp)
 sw t2, 24(sp)
 jal 0x80092274
 nop
 la t0, {first_icon}
 addiu t1, zero, {icon_count}
 addiu t2, zero, 15
page:
 sh t2, 16(t0)
 addiu t1, t1, -1
 bne t1, zero, page
 addiu t0, t0, 28
 lw ra, 36(sp)
 addiu v0, zero, 1
 jr ra
 addiu sp, sp, 40
fix:
 lui t0, 0x8006
 lw t1, -0x470(t0)
 nop
 sltiu t2, t1, 19
 bne t2, zero, p2
 nop
 sw zero, -0x470(t0)
 sb zero, -0x4a8(t0)
p2:
 lw t1, -0x46c(t0)
 nop
 sltiu t2, t1, 19
 bne t2, zero, fixed
 nop
 sw zero, -0x46c(t0)
 sb zero, -0x4a7(t0)
fixed:
 j 0x80096e00
 nop
