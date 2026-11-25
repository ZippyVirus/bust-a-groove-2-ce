# Resident Frida SFX namespace and Debug Practice-to-battle routing.
# Lives in the statically unreferenced library routine 8002D868..8002DB48.
frida_sfx:
 addiu t0, a1, -0x1000
 sltiu t0, t0, 8
 beq t0, zero, sfx_done
 lui t1, 0x8008
 lh t0, 0x676(t1)
 nop
 beq t0, zero, sfx_done
 slt t0, zero, t0
 lui t1, 0x8009
 addu t1, t1, t0
 lbu t0, -0x5ce8(t1)
 addiu t1, zero, 0x40
 andi t0, t0, 0xdf
 bne t0, t1, sfx_done
 nop
 addiu a1, a1, 0x1e00
sfx_done:
 j 0x8002d058
 sll a2, a2, 16
select_type:
 lui t0, 0x8003
 lbu t0, -0x12b8(t0)
 addiu t1, zero, 2
 bne t0, t1, select_start
 nop
 lui t0, 0x8006
 addiu t1, zero, 3
 sh t1, -0x195c(t0)
select_start:
 j {select_init}
 nop
debug_finish:
 lui t0, 0x8003
 lbu t1, -0x12b8(t0)
 addiu t2, zero, 2
 bne t1, t2, practice_finish
 nop
 sb zero, -0x12b8(t0)
 lui t2, 0x8006
 lbu t3, -0x12b7(t0)
 addiu t4, zero, 13
 andi t3, t3, 0x7f
 bne t3, t4, route_cpu
 nop
 addiu t3, zero, 19
 nop
 nop
route_cpu:
 lui t0, 0x8005
 sb t3, 0x26ac(t0)
 sb t3, 0x26bd(t0)
 sb t3, 0x26ce(t0)
 sb t3, 0x26df(t0)
 sb zero, -0x384(t2)
 sb zero, -0x48f(t2)
 addiu t0, zero, 1
 sh t0, -0x195c(t2)
 addiu v0, zero, 14
practice_finish:
 j 0x80090bfc
 nop
selected_stage:
 lui t0, 0x8003
 lbu t0, -0x12b7(t0)
 lbu a1, -0x4aa(v1)
 andi t1, t0, 0x80
 beq t1, zero, stage_return
 andi t0, t0, 0x7f
 addiu t1, zero, 13
 bne t0, t1, stage_regular
 nop
 addu t0, zero, zero
stage_regular:
 addu a1, t0, zero
stage_return:
 jr ra
 nop
stage_gate:
 lui t0, 0x8009
 lbu t1, -0x5cf8(t0)
 lbu t2, -0x5ce7(t0)
 lui t4, 0x8003
 lbu t4, -0x12b7(t4)
 andi t2, t2, 0xdf
 andi t5, t4, 0x80
 beq t5, zero, gate_return
 andi t4, t4, 0x7f
 addiu t5, zero, 13
 bne t4, t5, gate_return
 addu t2, zero, zero
 addiu t2, zero, 0x40
gate_return:
 j 0x80018824
 nop
load_stage_ui:
 addiu sp, sp, -24
 sw ra, 16(sp)
 addiu a0, zero, 43
 la a1, 0x800a8000
 jal 0x8001f6c0
 nop
 lw ra, 16(sp)
 j 0x80092928
 addiu sp, sp, 24
map_icon:
 beq v1, zero, map_unknown
 addiu at, zero, 19
 bne s3, at, map_native
 sltiu at, s3, 12
 jr ra
 addiu s3, zero, 13
map_native:
 bne at, zero, map_done
 nop
map_unknown:
 addiu s3, zero, 12
map_done:
 jr ra
 nop
root_anchor:
 lbu t0, 4(a0)
 lbu t1, 6(a0)
 bne t0, zero, native_anchor
 sltiu t1, t1, 2
 bne t1, zero, native_anchor
 nop
 # Imported BAG1 routines keep their local root movement. Retain the spawn
 # anchor instead of accumulating their end-to-start displacement per combo.
 jr ra
 nop
native_anchor:
 addiu sp, sp, -48
 j 0x8002a7e4
 sw s0, 40(sp)
