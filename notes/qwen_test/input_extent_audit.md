# Listings changed by reachable-code traversal

Read directly from the US executable. No model-generated claims.

## 0x80012140

Old exclusive end: 0x800123A4; reachable exclusive end: 0x800123E8.

```
80012140  addiu   sp, sp, -0x40
80012144  sw      s0, 0x18(sp)
80012148  move    s0, a0
8001214C  sw      s1, 0x1c(sp)
80012150  move    s1, a1
80012154  sw      s4, 0x28(sp)
80012158  move    s4, a2
8001215C  sw      s7, 0x34(sp)
80012160  move    s7, a3
80012164  lw      v1, 0x50(sp)
80012168  addiu   v0, zero, 0x1000
8001216C  sw      s6, 0x30(sp)
80012170  subu    s6, v0, s7
80012174  sw      ra, 0x3c(sp)
80012178  sw      fp, 0x38(sp)
8001217C  sw      s5, 0x2c(sp)
80012180  sw      s3, 0x24(sp)
80012184  blez    v1, 0x800123b8
80012188  sw      s2, 0x20(sp)
8001218C  lui     fp, 0x8000
80012190  move    s2, v1
80012194  lui     s5, 0x1f80
80012198  ori     s5, s5, 0x6
8001219C  lui     s3, 0x1f80
800121A0  ori     s3, s3, 0xc
800121A4  lw      v0, 0x14(s0)
800121A8  nop
800121AC  beq     v0, fp, 0x800123a4
800121B0  addiu   a0, s0, 0x6
800121B4  addiu   a1, s1, 0x6
800121B8  move    a2, s7
800121BC  move    a3, s6
800121C0  jal     0x800120cc
800121C4  sw      s5, 0x10(sp)
800121C8  addiu   a0, s0, 0xc
800121CC  addiu   a1, s1, 0xc
800121D0  move    a2, s7
800121D4  move    a3, s6
800121D8  jal     0x800120cc
800121DC  sw      s3, 0x10(sp)
800121E0  lui     a0, 0x1f80
800121E4  lh      t0, 0x6(a0)
800121E8  lh      t1, 0x8(a0)
800121EC  lh      t2, 0xa(a0)
800121F0  lh      t3, 0xc(a0)
800121F4  lh      t4, 0xe(a0)
800121F8  lh      t5, 0x10(a0)
800121FC  cop2    0x420000
80012200  cop2    0x431000
80012204  cop2    0x462000
80012208  cop2    0xc80000
8001220C  cop2    0xc91000
80012210  cop2    0xca2000
80012214  cop2    0x8d5800
80012218  cop2    0x8b4800
8001221C  cop2    0x8c5000
80012220  nop
80012224  cop2    0x178000c
80012228  addiu   at, zero, 0x1
8001222C  bnez    at, 0x8001222c
80012230  addiu   at, at, -0x1
80012234  cop2    0xfc800
80012238  cop2    0x18d000
8001223C  cop2    0x19d800
80012240  cop2    0xcf0000
80012244  cop2    0xd81000
80012248  cop2    0xd92000
8001224C  cop2    0x8a5800
80012250  cop2    0x884800
80012254  cop2    0x895000
80012258  nop
8001225C  cop2    0x178000c
80012260  cop2    0x8f0000
80012264  cop2    0x980800
80012268  cop2    0x991000
8001226C  nop
80012270  nop
80012274  cop2    0xbc800
80012278  cop2    0xcd000
8001227C  cop2    0xdd800
80012280  cop2    0xc20000
80012284  cop2    0xc31000
80012288  cop2    0xc62000
8001228C  jal     0x800122e0
80012290  nop
80012294  sh      t0, 0x6(s4)
80012298  sh      t1, 0x8(s4)
8001229C  sh      t2, 0xa(s4)
800122A0  move    t0, t3
800122A4  move    t1, t4
800122A8  jal     0x800122e0
800122AC  move    t2, t5
800122B0  sh      t0, 0xc(s4)
800122B4  sh      t1, 0xe(s4)
800122B8  sh      t2, 0x10(s4)
800122BC  cop2    0x80000
800122C0  cop2    0x90800
800122C4  cop2    0xa1000
800122C8  jal     0x800122e0
800122CC  nop
800122D0  sh      t0, 0x0(s4)
800122D4  sh      t1, 0x2(s4)
800122D8  j       0x800123a4
800122DC  sh      t2, 0x4(s4)
800122E0  cop2    0x884800
800122E4  cop2    0x895000
800122E8  cop2    0x8a5800
800122EC  cop2    0xa00428
800122F0  nop
800122F4  nop
800122F8  nop
800122FC  nop
80012300  cop2    0xfc800
80012304  cop2    0x18d000
80012308  cop2    0x19d800
8001230C  addu    t7, t7, t8
80012310  addu    v0, t7, t9
80012314  cop2    0x82f000
80012318  addiu   t6, zero, 0x1f
8001231C  nop
80012320  cop2    0x3f800
80012324  addiu   at, zero, -0x2
80012328  and     v1, v1, at
8001232C  subu    t6, t6, v1
80012330  addiu   t7, v1, -0x18
80012334  bltz    t7, 0x80012344
80012338  sra     t6, t6, 1
8001233C  j       0x80012350
80012340  sllv    t8, v0, t7
80012344  addiu   t7, zero, 0x18
80012348  subu    t7, t7, v1
8001234C  srav    t8, v0, t7
80012350  addiu   t8, t8, -0x40
80012354  sll     t8, t8, 1
80012358  lui     at, 0x8001
8001235C  addu    at, at, t8
80012360  lh      t9, 0x0(at)
80012364  cop2    0x884800
80012368  cop2    0x994000
8001236C  cop2    0x895000
80012370  cop2    0x8a5800
80012374  cop2    0x190003d
80012378  nop
8001237C  nop
80012380  nop
80012384  nop
80012388  cop2    0x8c800
8001238C  cop2    0x9d000
80012390  cop2    0xad800
80012394  srav    t0, t0, t6
80012398  srav    t1, t1, t6
8001239C  jr      ra
800123A0  srav    t2, t2, t6
800123A4  addiu   s0, s0, 0x20
800123A8  addiu   s1, s1, 0x20
800123AC  addiu   s2, s2, -0x1
800123B0  bnez    s2, 0x800121a4
800123B4  addiu   s4, s4, 0x20
800123B8  lw      ra, 0x3c(sp)
800123BC  lw      fp, 0x38(sp)
800123C0  lw      s7, 0x34(sp)
800123C4  lw      s6, 0x30(sp)
800123C8  lw      s5, 0x2c(sp)
800123CC  lw      s4, 0x28(sp)
800123D0  lw      s3, 0x24(sp)
800123D4  lw      s2, 0x20(sp)
800123D8  lw      s1, 0x1c(sp)
800123DC  lw      s0, 0x18(sp)
800123E0  jr      ra
800123E4  addiu   sp, sp, 0x40
```

## 0x800238C0

Old exclusive end: 0x800238DC; reachable exclusive end: 0x800238EC.

```
800238C0  beqz    a0, 0x800238dc
800238C4  lui     v1, 0x8005
800238C8  addiu   v0, zero, 0x1
800238CC  beq     a0, v0, 0x800238e0
800238D0  addiu   v0, zero, 0x31
800238D4  jr      ra
800238D8  addiu   v0, zero, -0x1
800238DC  addiu   v0, zero, 0x30
800238E0  sb      v0, 0x284a(v1)
800238E4  jr      ra
800238E8  move    v0, zero
```

## 0x80035CFC

Old exclusive end: 0x80035DBC; reachable exclusive end: 0x80035D68.

```
80035CFC  lw      t4, 0x0(a0)
80035D00  lw      t5, 0x4(a0)
80035D04  lw      t6, 0x8(a0)
80035D08  cop2    0x8cf000
80035D0C  move    t7, a1
80035D10  move    t3, ra
80035D14  cop2    0x4f800
80035D18  cop2    0x8df000
80035D1C  sw      t4, 0x0(t7)
80035D20  sw      t5, 0x4(t7)
80035D24  cop2    0x5f800
80035D28  cop2    0x8ef000
80035D2C  sw      t6, 0x8(t7)
80035D30  jal     0x80035c9c
80035D34  cop2    0x6f800
80035D38  addiu   t8, zero, 0x12
80035D3C  subu    t8, t8, v0
80035D40  blez    t8, 0x80035d60
80035D44  srav    t4, t4, t8
80035D48  sw      t4, 0x0(t7)
80035D4C  srav    t5, t5, t8
80035D50  sw      t5, 0x4(t7)
80035D54  srav    t6, t6, t8
80035D58  jr      t3
80035D5C  sw      t6, 0x8(t7)
80035D60  jr      t3
80035D64  nop
80035D68  lw      t1, 0x0(a0)
80035D6C  lw      t2, 0x4(a0)
80035D70  cop2    0x89f000
80035D74  sw      t1, 0x0(a1)
80035D78  sw      t2, 0x4(a1)
80035D7C  cop2    0xbf800
80035D80  cop2    0x8af000
80035D84  addiu   t5, zero, 0x11
80035D88  nop
80035D8C  cop2    0xcf800
80035D90  nop
80035D94  slt     t6, t3, t4
80035D98  bnez    t6, 0x80035da4
80035D9C  subu    t3, t5, t3
80035DA0  subu    t3, t5, t4
80035DA4  blez    t4, 0x80035dbc
80035DA8  srav    t1, t1, t3
80035DAC  sw      t1, 0x0(a1)
80035DB0  srav    t2, t2, t3
80035DB4  jr      ra
80035DB8  sw      t2, 0x4(a1)
```
