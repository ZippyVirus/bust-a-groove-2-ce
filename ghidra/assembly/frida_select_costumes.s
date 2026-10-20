lui t0, 0x8006
 lw t1, -0x470(t0)
 addiu t2, zero, 18
 bne t1, t2, select_p2
 lbu t3, -0x4a8(t0)
 sw zero, -0x470(t0)
 andi t3, t3, 1
 ori t3, t3, 2
 sb t3, -0x4a8(t0)
select_p2:
 lw t1, -0x46c(t0)
 nop
 bne t1, t2, select_done
 lbu t3, -0x4a7(t0)
 sw zero, -0x46c(t0)
 andi t3, t3, 1
 ori t3, t3, 2
 sb t3, -0x4a7(t0)
select_done:
 j 0x80090b34
 nop
