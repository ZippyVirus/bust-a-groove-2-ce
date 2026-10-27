# CPU route marker 19 becomes Frida, with the opposite costume in a mirror.
cpu_costume:
 addu v0, a2, v0
 sb zero, 0(v0)
 sll t4, a2, 2
 addu t4, t4, t2
 lw t5, 0(t4)
 addiu t6, zero, 19
 bne t5, t6, cpu_done
 addiu t6, zero, 2
 sw zero, 0(t4)
 xori t7, a2, 1
 sll t8, t7, 2
 addu t8, t8, t2
 lw t8, 0(t8)
 lui t9, 0x8006
 bne t8, zero, cpu_store
 addu t9, t9, t7
 lbu t7, -0x4a8(t9)
 nop
 sltiu t8, t7, 2
 bne t8, zero, cpu_store
 nop
 xori t6, t7, 1
cpu_store:
 sb t6, 0(v0)
cpu_done:
 jr ra
 nop
