8009DF00: addiu $sp, $sp, -0x50
8009DF04: sw $ra, 0x4c($sp)
8009DF08: sw $s0, 0x48($sp)
8009DF0C: sw $s1, 0x44($sp)
8009DF10: sw $s2, 0x40($sp)
8009DF14: sw $s3, 0x3c($sp)
8009DF18: sw $s4, 0x38($sp)
8009DF1C: lui $s0, 0x800a
8009DF20: addiu $s0, $s0, -0x1b44
8009DF24: lui $s1, 0x8019
8009DF28: lui $s2, 0x8006
8009DF2C: lbu $t0, ($s0)
8009DF30: nop 
8009DF34: bnez $t0, 0x8009dff4
8009DF38: nop 
8009DF3C: lbu $t0, 0x1ab8($s1)
8009DF40: lbu $t1, 0x1ab9($s1)
8009DF44: bnez $t0, 0x8009dfa4
8009DF48: nop 
8009DF4C: bnez $t1, 0x8009dfa4
8009DF50: nop 
8009DF54: lbu $t0, 0x1ad5($s1)
8009DF58: addiu $t1, $zero, 3
8009DF5C: bne $t0, $t1, 0x8009dfa4
8009DF60: nop 
8009DF64: lhu $t0, -0x29e($s2)
8009DF68: lhu $t1, -0x296($s2)
8009DF6C: nop 
8009DF70: or $t0, $t0, $t1
8009DF74: andi $t0, $t0, 0x40
8009DF78: beqz $t0, 0x8009dfa4
8009DF7C: nop 
8009DF80: lw $t0, 0x1be4($s1)
8009DF84: nop 
8009DF88: bnez $t0, 0x8009dfa4
8009DF8C: nop 
8009DF90: addiu $t0, $zero, 1
8009DF94: sb $t0, ($s0)
8009DF98: sb $zero, 1($s0)
8009DF9C: j 0x8009e098
8009DFA0: nop 
8009DFA4: jal 0x80092828
8009DFA8: nop 
8009DFAC: lbu $t0, 0x1ab8($s1)
8009DFB0: nop 
8009DFB4: bnez $t0, 0x8009e2f4
8009DFB8: nop 
8009DFBC: lui $a0, 0x800a
8009DFC0: addiu $a0, $a0, -0x1b40
8009DFC4: addiu $a1, $zero, 0x5e
8009DFC8: addiu $a2, $zero, 0xac
8009DFCC: addiu $a3, $zero, 5
8009DFD0: lbu $t0, 0x1ad5($s1)
8009DFD4: addiu $t1, $zero, 3
8009DFD8: bne $t0, $t1, 0x8009dfe4
8009DFDC: nop 
8009DFE0: addiu $a3, $zero, 6
8009DFE4: jal 0x8009e318
8009DFE8: nop 
8009DFEC: j 0x8009e2f4
8009DFF0: nop 
8009DFF4: lhu $t0, -0x29e($s2)
8009DFF8: lhu $t1, -0x296($s2)
8009DFFC: nop 
8009E000: or $s3, $t0, $t1
8009E004: andi $t0, $s3, 0x10
8009E008: bnez $t0, 0x8009e21c
8009E00C: nop 
8009E010: andi $t0, $s3, 0x5000
8009E014: beqz $t0, 0x8009e068
8009E018: nop 
8009E01C: lbu $t0, 1($s0)
8009E020: andi $t1, $s3, 0x1000
8009E024: beqz $t1, 0x8009e030
8009E028: addiu $t0, $t0, 1
8009E02C: addiu $t0, $t0, -2
8009E030: addiu $t1, $zero, 2
8009E034: lbu $t2, ($s0)
8009E038: addiu $t3, $zero, 3
8009E03C: bne $t2, $t3, 0x8009e048
8009E040: nop 
8009E044: addiu $t1, $zero, 0x12
8009E048: sltiu $t2, $t0, 0x100
8009E04C: bnez $t2, 0x8009e058
8009E050: nop 
8009E054: addiu $t0, $t1, -1
8009E058: bne $t0, $t1, 0x8009e064
8009E05C: nop 
8009E060: move $t0, $zero
8009E064: sb $t0, 1($s0)
8009E068: andi $t0, $s3, 0x840
8009E06C: beqz $t0, 0x8009e098
8009E070: nop 
8009E074: lbu $t0, ($s0)
8009E078: addiu $t1, $zero, 1
8009E07C: bne $t0, $t1, 0x8009e24c
8009E080: nop 
8009E084: lbu $t0, 1($s0)
8009E088: nop 
8009E08C: addiu $t0, $t0, 2
8009E090: sb $t0, ($s0)
8009E094: sb $zero, 1($s0)
8009E098: jal 0x8002c7f0
8009E09C: nop 
8009E0A0: jal 0x8002cfcc
8009E0A4: nop 
8009E0A8: jal 0x80035aa8
8009E0AC: move $a0, $zero
8009E0B0: lui $a0, 0x800a
8009E0B4: addiu $a0, $a0, -0x1b3a
8009E0B8: addiu $a1, $zero, 0x36
8009E0BC: addiu $a2, $zero, 0x20
8009E0C0: jal 0x8009e35c
8009E0C4: nop 
8009E0C8: lbu $t0, ($s0)
8009E0CC: addiu $t1, $zero, 3
8009E0D0: beq $t0, $t1, 0x8009e130
8009E0D4: nop 
8009E0D8: lui $s4, 0x800a
8009E0DC: addiu $s4, $s4, -0x19f4
8009E0E0: addiu $t1, $zero, 2
8009E0E4: bne $t0, $t1, 0x8009e0f4
8009E0E8: nop 
8009E0EC: lui $s4, 0x800a
8009E0F0: addiu $s4, $s4, -0x19ec
8009E0F4: lw $a0, ($s4)
8009E0F8: addiu $a1, $zero, 0x5a
8009E0FC: jal 0x8009e35c
8009E100: addiu $a2, $zero, 0x66
8009E104: lw $a0, 4($s4)
8009E108: addiu $a1, $zero, 0x5a
8009E10C: jal 0x8009e35c
8009E110: addiu $a2, $zero, 0x86
8009E114: lbu $t0, 1($s0)
8009E118: addiu $a2, $zero, 0x66
8009E11C: beqz $t0, 0x8009e184
8009E120: nop 
8009E124: addiu $a2, $zero, 0x86
8009E128: j 0x8009e184
8009E12C: nop 
8009E130: lui $a0, 0x800a
8009E134: addiu $a0, $a0, -0x1b14
8009E138: addiu $a1, $zero, 0x36
8009E13C: jal 0x8009e35c
8009E140: addiu $a2, $zero, 0x40
8009E144: lbu $t0, 1($s0)
8009E148: lui $a0, 0x800a
8009E14C: addiu $a0, $a0, -0x1acd
8009E150: sll $t1, $t0, 3
8009E154: sll $t0, $t0, 2
8009E158: addu $t0, $t0, $t1
8009E15C: addu $a0, $a0, $t0
8009E160: addiu $a1, $zero, 0x5a
8009E164: jal 0x8009e35c
8009E168: addiu $a2, $zero, 0x66
8009E16C: lui $a0, 0x800a
8009E170: addiu $a0, $a0, -0x1b06
8009E174: addiu $a1, $zero, 0x36
8009E178: jal 0x8009e35c
8009E17C: addiu $a2, $zero, 0x86
8009E180: addiu $a2, $zero, 0x66
8009E184: lui $a0, 0x800a
8009E188: addiu $a0, $a0, -0x1acf
8009E18C: addiu $a1, $zero, 0x36
8009E190: jal 0x8009e35c
8009E194: nop 
8009E198: lui $a0, 0x800a
8009E19C: addiu $a0, $a0, -0x1af2
8009E1A0: addiu $a1, $zero, 0x36
8009E1A4: jal 0x8009e35c
8009E1A8: addiu $a2, $zero, 0xba
8009E1AC: lui $a0, 0x800a
8009E1B0: addiu $a0, $a0, -0x1adf
8009E1B4: addiu $a1, $zero, 0x36
8009E1B8: jal 0x8009e35c
8009E1BC: addiu $a2, $zero, 0xd0
8009E1C0: lui $t0, 0x8005
8009E1C4: lw $t1, 0x2e10($t0)
8009E1C8: lui $t2, 0x8007
8009E1CC: lw $t2, -0x1178($t2)
8009E1D0: lui $t4, 0xff
8009E1D4: ori $t4, $t4, 0xffff
8009E1D8: lw $t3, ($t2)
8009E1DC: lui $t5, 0x300
8009E1E0: and $t3, $t3, $t4
8009E1E4: or $t3, $t3, $t5
8009E1E8: sw $t3, ($t1)
8009E1EC: lui $t3, 0x6000
8009E1F0: sw $t3, 4($t1)
8009E1F4: sw $zero, 8($t1)
8009E1F8: lui $t3, 0xf0
8009E1FC: ori $t3, $t3, 0x200
8009E200: sw $t3, 0xc($t1)
8009E204: and $t3, $t1, $t4
8009E208: sw $t3, ($t2)
8009E20C: addiu $t1, $t1, 0x10
8009E210: sw $t1, 0x2e10($t0)
8009E214: j 0x8009e2f4
8009E218: nop 
8009E21C: lbu $t0, ($s0)
8009E220: addiu $t1, $zero, 1
8009E224: beq $t0, $t1, 0x8009e240
8009E228: nop 
8009E22C: addiu $t0, $t0, -2
8009E230: sb $t0, 1($s0)
8009E234: sb $t1, ($s0)
8009E238: j 0x8009e098
8009E23C: nop 
8009E240: sb $zero, ($s0)
8009E244: j 0x8009e098
8009E248: nop 
8009E24C: jal 0x800927f4
8009E250: nop 
8009E254: jal 0x8002c9cc
8009E258: nop 
8009E25C: jal 0x8001fe24
8009E260: nop 
8009E264: lbu $t0, ($s0)
8009E268: addiu $t1, $zero, 3
8009E26C: beq $t0, $t1, 0x8009e2c8
8009E270: nop 
8009E274: lbu $t0, 1($s0)
8009E278: addiu $t1, $zero, 7
8009E27C: beqz $t0, 0x8009e288
8009E280: nop 
8009E284: addiu $t1, $zero, 0x10
8009E288: sb $t1, -0x384($s2)
8009E28C: addiu $t0, $s2, -0x488
8009E290: addu $t0, $t0, $t1
8009E294: addiu $t1, $zero, 1
8009E298: sb $t1, ($t0)
8009E29C: sb $zero, -0x448($s2)
8009E2A0: sh $t1, -0x195c($s2)
8009E2A4: sb $zero, ($s0)
8009E2A8: addiu $t0, $zero, 0x21
8009E2AC: sw $t0, -0x184c($s2)
8009E2B0: addiu $t0, $zero, 2
8009E2B4: sb $t0, 0xcc4($s2)
8009E2B8: addiu $t0, $zero, 0xc
8009E2BC: sw $t0, 0xcc0($s2)
8009E2C0: j 0x8009e2f4
8009E2C4: nop 
8009E2C8: lbu $t0, 1($s0)
8009E2CC: sb $zero, -0x448($s2)
8009E2D0: sb $zero, -0x4a8($s2)
8009E2D4: sw $t0, -0x470($s2)
8009E2D8: sb $zero, ($s0)
8009E2DC: addiu $t0, $zero, 0x21
8009E2E0: sw $t0, -0x184c($s2)
8009E2E4: addiu $t0, $zero, 3
8009E2E8: sb $t0, 0xcc4($s2)
8009E2EC: addiu $t0, $zero, 0x1a
8009E2F0: sw $t0, 0xcc0($s2)
8009E2F4: lw $s4, 0x38($sp)
8009E2F8: lw $s3, 0x3c($sp)
8009E2FC: lw $s2, 0x40($sp)
8009E300: lw $s1, 0x44($sp)
8009E304: lw $s0, 0x48($sp)
8009E308: lw $ra, 0x4c($sp)
8009E30C: addiu $sp, $sp, 0x50
8009E310: jr $ra
8009E314: nop 
8009E318: addiu $sp, $sp, -0x30
8009E31C: sw $ra, 0x2c($sp)
8009E320: sw $a0, 0x20($sp)
8009E324: sw $a2, 0x10($sp)
8009E328: sw $a3, 0x14($sp)
8009E32C: sw $zero, 0x18($sp)
8009E330: addiu $t0, $zero, 1
8009E334: sw $t0, 0x1c($sp)
8009E338: move $a3, $a1
8009E33C: addiu $a0, $zero, 0x80
8009E340: addiu $a1, $zero, 0x80
8009E344: jal 0x8001f970
8009E348: addiu $a2, $zero, 0x80
8009E34C: lw $ra, 0x2c($sp)
8009E350: addiu $sp, $sp, 0x30
8009E354: jr $ra
8009E358: nop 
8009E35C: addiu $sp, $sp, -0x28
8009E360: sw $ra, 0x24($sp)
8009E364: sw $s3, 0x20($sp)
8009E368: sw $s4, 0x1c($sp)
8009E36C: sw $s5, 0x18($sp)
8009E370: sw $s6, 0x14($sp)
8009E374: sw $s7, 0x10($sp)
8009E378: move $s3, $a0
8009E37C: move $s4, $a1
8009E380: move $s5, $a2
8009E384: lui $t8, 0x8005
8009E388: lw $s6, 0x2e10($t8)
8009E38C: lui $t8, 0x8007
8009E390: lw $s7, -0x118c($t8)
8009E394: lbu $v0, ($s3)
8009E398: nop 
8009E39C: beqz $v0, 0x8009e44c
8009E3A0: nop 
8009E3A4: addiu $v0, $v0, -0x20
8009E3A8: lui $t8, 0x800a
8009E3AC: addiu $t8, $t8, -0x19e4
8009E3B0: addu $t8, $t8, $v0
8009E3B4: lbu $v0, ($t8)
8009E3B8: nop 
8009E3BC: sll $t0, $v0, 3
8009E3C0: subu $t0, $t0, $v0
8009E3C4: lui $t8, 0x800a
8009E3C8: addiu $t8, $t8, -0x19a9
8009E3CC: addu $t0, $t0, $t8
8009E3D0: addiu $t1, $zero, 7
8009E3D4: move $t5, $s5
8009E3D8: lbu $t2, ($t0)
8009E3DC: addiu $t0, $t0, 1
8009E3E0: addiu $t3, $zero, 0x10
8009E3E4: move $t4, $s4
8009E3E8: addiu $t6, $zero, 5
8009E3EC: and $v0, $t2, $t3
8009E3F0: beqz $v0, 0x8009e418
8009E3F4: nop 
8009E3F8: move $a0, $t4
8009E3FC: move $a1, $t5
8009E400: lui $a2, 2
8009E404: ori $a2, $a2, 2
8009E408: lui $a3, 0x60ff
8009E40C: ori $a3, $a3, 0xffff
8009E410: jal 0x8009e478
8009E414: nop 
8009E418: addiu $t4, $t4, 2
8009E41C: srl $t3, $t3, 1
8009E420: addiu $t6, $t6, -1
8009E424: bnez $t6, 0x8009e3ec
8009E428: nop 
8009E42C: addiu $t5, $t5, 2
8009E430: addiu $t1, $t1, -1
8009E434: bnez $t1, 0x8009e3d8
8009E438: nop 
8009E43C: addiu $s4, $s4, 0xc
8009E440: addiu $s3, $s3, 1
8009E444: j 0x8009e394
8009E448: nop 
8009E44C: lui $t8, 0x8005
8009E450: sw $s6, 0x2e10($t8)
8009E454: lw $s7, 0x10($sp)
8009E458: lw $s6, 0x14($sp)
8009E45C: lw $s5, 0x18($sp)
8009E460: lw $s4, 0x1c($sp)
8009E464: lw $s3, 0x20($sp)
8009E468: lw $ra, 0x24($sp)
8009E46C: addiu $sp, $sp, 0x28
8009E470: jr $ra
8009E474: nop 
8009E478: lw $t8, ($s7)
8009E47C: lui $t9, 0xff
8009E480: ori $t9, $t9, 0xffff
8009E484: and $t8, $t8, $t9
8009E488: lui $v0, 0x300
8009E48C: or $t8, $t8, $v0
8009E490: sw $t8, ($s6)
8009E494: sw $a3, 4($s6)
8009E498: sll $v0, $a1, 0x10
8009E49C: or $v0, $v0, $a0
8009E4A0: sw $v0, 8($s6)
8009E4A4: sw $a2, 0xc($s6)
8009E4A8: and $t8, $s6, $t9
8009E4AC: sw $t8, ($s7)
8009E4B0: addiu $s6, $s6, 0x10
8009E4B4: jr $ra
8009E4B8: nop 
