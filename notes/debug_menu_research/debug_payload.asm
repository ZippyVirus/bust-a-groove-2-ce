8009DF00: addiu $sp, $sp, -0x50
8009DF04: sw $ra, 0x4c($sp)
8009DF08: sw $s0, 0x48($sp)
8009DF0C: sw $s1, 0x44($sp)
8009DF10: sw $s2, 0x40($sp)
8009DF14: sw $s3, 0x3c($sp)
8009DF18: sw $s4, 0x38($sp)
8009DF1C: lui $s0, 0x800a
8009DF20: addiu $s0, $s0, -0x1b3c
8009DF24: lui $s1, 0x8019
8009DF28: lui $s2, 0x8006
8009DF2C: lhu $t0, -0x29e($s2)
8009DF30: lhu $t1, -0x296($s2)
8009DF34: nop 
8009DF38: or $s3, $t0, $t1
8009DF3C: lbu $t0, ($s0)
8009DF40: nop 
8009DF44: bnez $t0, 0x8009dfac
8009DF48: nop 
8009DF4C: lbu $t0, 0x1ab8($s1)
8009DF50: lbu $t1, 0x1ab9($s1)
8009DF54: nop 
8009DF58: or $t0, $t0, $t1
8009DF5C: lbu $t1, 0x1aa8($s1)
8009DF60: nop 
8009DF64: or $t0, $t0, $t1
8009DF68: lw $t1, 0x1be4($s1)
8009DF6C: nop 
8009DF70: or $t0, $t0, $t1
8009DF74: bnez $t0, 0x8009e1bc
8009DF78: nop 
8009DF7C: andi $t0, $s3, 0x40
8009DF80: beqz $t0, 0x8009e1bc
8009DF84: nop 
8009DF88: lbu $t0, 0x1ad5($s1)
8009DF8C: addiu $t1, $zero, 3
8009DF90: beq $t0, $t1, 0x8009dfa4
8009DF94: addiu $a0, $zero, 1
8009DF98: addiu $t1, $zero, 4
8009DF9C: bne $t0, $t1, 0x8009e1bc
8009DFA0: addiu $a0, $zero, 3
8009DFA4: j 0x8009e14c
8009DFA8: sb $t0, 2($s0)
8009DFAC: lbu $t2, 1($s0)
8009DFB0: nop 
8009DFB4: bnez $t2, 0x8009e0a8
8009DFB8: nop 
8009DFBC: andi $t1, $s3, 0x10
8009DFC0: bnez $t1, 0x8009e17c
8009DFC4: nop 
8009DFC8: lui $t2, 0x800a
8009DFCC: addiu $t2, $t2, -0x1ac8
8009DFD0: sll $t0, $t0, 1
8009DFD4: addu $t2, $t2, $t0
8009DFD8: lbu $t3, ($t2)
8009DFDC: lbu $t4, 1($t2)
8009DFE0: lbu $t1, 0x1ad5($s1)
8009DFE4: andi $t0, $s3, 0x1000
8009DFE8: beqz $t0, 0x8009e000
8009DFEC: nop 
8009DFF0: beq $t1, $t3, 0x8009e018
8009DFF4: move $t0, $t4
8009DFF8: j 0x8009e018
8009DFFC: addiu $t0, $t1, -1
8009E000: andi $t0, $s3, 0x4000
8009E004: beqz $t0, 0x8009e02c
8009E008: nop 
8009E00C: beq $t1, $t4, 0x8009e018
8009E010: move $t0, $t3
8009E014: addiu $t0, $t1, 1
8009E018: sb $t0, 0x1ad5($s1)
8009E01C: jal 0x8009e470
8009E020: addiu $a0, $zero, 0x200
8009E024: j 0x8009e1ac
8009E028: nop 
8009E02C: lbu $t0, ($s0)
8009E030: addiu $t2, $zero, 2
8009E034: beq $t0, $t2, 0x8009e06c
8009E038: nop 
8009E03C: andi $t2, $s3, 0x840
8009E040: beqz $t2, 0x8009e1ac
8009E044: addiu $t2, $zero, 1
8009E048: beq $t0, $t2, 0x8009e14c
8009E04C: addiu $a0, $zero, 2
8009E050: addiu $t2, $zero, 3
8009E054: bne $t0, $t2, 0x8009e330
8009E058: nop 
8009E05C: beqz $t1, 0x8009e14c
8009E060: addiu $a0, $zero, 4
8009E064: j 0x8009e348
8009E068: nop 
8009E06C: andi $t2, $s3, 0x840
8009E070: beqz $t2, 0x8009e1ac
8009E074: nop 
8009E078: jal 0x8009e128
8009E07C: nop 
8009E080: and $t4, $t4, $t2
8009E084: sltiu $t4, $t4, 1
8009E088: xori $t4, $t4, 1
8009E08C: sb $t4, 3($s0)
8009E090: addiu $t1, $zero, 1
8009E094: sb $t1, 1($s0)
8009E098: jal 0x8009e470
8009E09C: addiu $a0, $zero, 0x201
8009E0A0: j 0x8009e1ac
8009E0A4: nop 
8009E0A8: andi $t1, $s3, 0x10
8009E0AC: bnez $t1, 0x8009e114
8009E0B0: nop 
8009E0B4: andi $t1, $s3, 0x5000
8009E0B8: beqz $t1, 0x8009e0e0
8009E0BC: nop 
8009E0C0: lbu $t1, 3($s0)
8009E0C4: nop 
8009E0C8: xori $t1, $t1, 1
8009E0CC: sb $t1, 3($s0)
8009E0D0: jal 0x8009e470
8009E0D4: addiu $a0, $zero, 0x200
8009E0D8: j 0x8009e1ac
8009E0DC: nop 
8009E0E0: andi $t1, $s3, 0x840
8009E0E4: beqz $t1, 0x8009e1ac
8009E0E8: nop 
8009E0EC: jal 0x8009e128
8009E0F0: nop 
8009E0F4: or $t4, $t4, $t2
8009E0F8: xor $t4, $t4, $t2
8009E0FC: lbu $t1, 3($s0)
8009E100: nop 
8009E104: beqz $t1, 0x8009e110
8009E108: nop 
8009E10C: or $t4, $t4, $t2
8009E110: sb $t4, -0x979($t3)
8009E114: sb $zero, 1($s0)
8009E118: jal 0x8009e470
8009E11C: addiu $a0, $zero, 0x201
8009E120: j 0x8009e1ac
8009E124: nop 
8009E128: lbu $t1, 0x1ad5($s1)
8009E12C: lui $t2, 0x800a
8009E130: addiu $t2, $t2, -0x1ab4
8009E134: addu $t2, $t2, $t1
8009E138: lbu $t2, -1($t2)
8009E13C: lui $t3, 0x8005
8009E140: lbu $t4, -0x979($t3)
8009E144: jr $ra
8009E148: nop 
8009E14C: sb $a0, ($s0)
8009E150: lui $t2, 0x800a
8009E154: addiu $t2, $t2, -0x1ac8
8009E158: sll $t0, $a0, 1
8009E15C: addu $t2, $t2, $t0
8009E160: lbu $t0, ($t2)
8009E164: nop 
8009E168: sb $t0, 0x1ad5($s1)
8009E16C: jal 0x8009e470
8009E170: addiu $a0, $zero, 0x201
8009E174: j 0x8009e1ac
8009E178: nop 
8009E17C: lui $t2, 0x800a
8009E180: addiu $t2, $t2, -0x1abe
8009E184: addu $t2, $t2, $t0
8009E188: lbu $a0, ($t2)
8009E18C: lbu $t1, 5($t2)
8009E190: sb $a0, ($s0)
8009E194: bnez $a0, 0x8009e1a0
8009E198: nop 
8009E19C: lbu $t1, 2($s0)
8009E1A0: sb $t1, 0x1ad5($s1)
8009E1A4: jal 0x8009e470
8009E1A8: addiu $a0, $zero, 0x201
8009E1AC: sh $zero, -0x2a0($s2)
8009E1B0: sh $zero, -0x29e($s2)
8009E1B4: sh $zero, -0x298($s2)
8009E1B8: sh $zero, -0x296($s2)
8009E1BC: lbu $t0, ($s0)
8009E1C0: lui $s4, 0x800a
8009E1C4: addiu $s4, $s4, -0x1b2c
8009E1C8: sll $t1, $t0, 2
8009E1CC: sll $t0, $t0, 4
8009E1D0: addu $t0, $t0, $t1
8009E1D4: addu $s4, $s4, $t0
8009E1D8: lui $t2, 0x800a
8009E1DC: addiu $t2, $t2, -0x1b38
8009E1E0: lw $t0, ($s4)
8009E1E4: lw $t1, 4($s4)
8009E1E8: sw $t0, ($t2)
8009E1EC: lw $t0, 8($s4)
8009E1F0: sw $t1, 4($t2)
8009E1F4: sw $t0, 8($t2)
8009E1F8: jal 0x80092828
8009E1FC: nop 
8009E200: lbu $t0, 0x1ab8($s1)
8009E204: nop 
8009E208: bnez $t0, 0x8009e3a8
8009E20C: nop 
8009E210: lw $a0, 0xc($s4)
8009E214: addiu $a2, $zero, 0x5e
8009E218: jal 0x8009e3cc
8009E21C: addiu $a1, $zero, 3
8009E220: lw $a0, 0x10($s4)
8009E224: addiu $a2, $zero, 0x5e
8009E228: jal 0x8009e3cc
8009E22C: addiu $a1, $zero, 4
8009E230: lbu $t0, ($s0)
8009E234: addiu $t1, $zero, 2
8009E238: bne $t0, $t1, 0x8009e3a8
8009E23C: nop 
8009E240: addiu $s4, $zero, 1
8009E244: lbu $t0, 1($s0)
8009E248: lbu $t1, 0x1ad5($s1)
8009E24C: beqz $t0, 0x8009e25c
8009E250: nop 
8009E254: beq $t1, $s4, 0x8009e29c
8009E258: nop 
8009E25C: lui $t2, 0x800a
8009E260: addiu $t2, $t2, -0x1ab4
8009E264: addu $t2, $t2, $s4
8009E268: lbu $t2, -1($t2)
8009E26C: lui $t3, 0x8005
8009E270: lbu $t3, -0x979($t3)
8009E274: lui $a0, 0x800a
8009E278: addiu $a0, $a0, -0x1a6a
8009E27C: and $t3, $t3, $t2
8009E280: beqz $t3, 0x8009e290
8009E284: nop 
8009E288: lui $a0, 0x800a
8009E28C: addiu $a0, $a0, -0x1a67
8009E290: move $a1, $s4
8009E294: jal 0x8009e3cc
8009E298: addiu $a2, $zero, 0x104
8009E29C: addiu $s4, $s4, 1
8009E2A0: addiu $t0, $zero, 5
8009E2A4: bne $s4, $t0, 0x8009e244
8009E2A8: nop 
8009E2AC: lbu $t0, 1($s0)
8009E2B0: nop 
8009E2B4: beqz $t0, 0x8009e3a8
8009E2B8: nop 
8009E2BC: lbu $t0, 0x1ad5($s1)
8009E2C0: lui $t1, 0x800a
8009E2C4: addiu $t1, $t1, -0x1ab0
8009E2C8: addu $t1, $t1, $t0
8009E2CC: lbu $s4, ($t1)
8009E2D0: lbu $t0, 3($s0)
8009E2D4: lui $a0, 0x800a
8009E2D8: addiu $a0, $a0, -0x1a6a
8009E2DC: addiu $a1, $zero, 0x104
8009E2E0: addiu $a2, $s4, 3
8009E2E4: addiu $a3, $zero, 6
8009E2E8: beqz $t0, 0x8009e2f4
8009E2EC: nop 
8009E2F0: addiu $a3, $zero, 5
8009E2F4: jal 0x8009e480
8009E2F8: nop 
8009E2FC: lbu $t0, 3($s0)
8009E300: lui $a0, 0x800a
8009E304: addiu $a0, $a0, -0x1a67
8009E308: addiu $a1, $zero, 0x104
8009E30C: addiu $a2, $s4, 0xf
8009E310: addiu $a3, $zero, 5
8009E314: beqz $t0, 0x8009e320
8009E318: nop 
8009E31C: addiu $a3, $zero, 6
8009E320: jal 0x8009e480
8009E324: nop 
8009E328: j 0x8009e3a8
8009E32C: nop 
8009E330: lbu $t0, 0x1ad5($s1)
8009E334: addiu $s4, $zero, 7
8009E338: beqz $t0, 0x8009e358
8009E33C: nop 
8009E340: j 0x8009e358
8009E344: addiu $s4, $zero, 0x10
8009E348: lui $t0, 0x8003
8009E34C: addiu $t1, $zero, 1
8009E350: sb $t1, -0x12b8($t0)
8009E354: move $s4, $zero
8009E358: jal 0x800927f4
8009E35C: nop 
8009E360: jal 0x8002c9cc
8009E364: nop 
8009E368: jal 0x8001fe24
8009E36C: nop 
8009E370: sb $s4, -0x384($s2)
8009E374: addiu $t0, $s2, -0x488
8009E378: addu $t0, $t0, $s4
8009E37C: addiu $t1, $zero, 1
8009E380: sb $t1, ($t0)
8009E384: sb $zero, -0x448($s2)
8009E388: sh $t1, -0x195c($s2)
8009E38C: sb $zero, ($s0)
8009E390: addiu $t0, $zero, 0x21
8009E394: sw $t0, -0x184c($s2)
8009E398: addiu $t0, $zero, 2
8009E39C: sb $t0, 0xcc4($s2)
8009E3A0: addiu $t0, $zero, 0xc
8009E3A4: sw $t0, 0xcc0($s2)
8009E3A8: lw $s4, 0x38($sp)
8009E3AC: lw $s3, 0x3c($sp)
8009E3B0: lw $s2, 0x40($sp)
8009E3B4: lw $s1, 0x44($sp)
8009E3B8: lw $s0, 0x48($sp)
8009E3BC: lw $ra, 0x4c($sp)
8009E3C0: addiu $sp, $sp, 0x50
8009E3C4: jr $ra
8009E3C8: nop 
8009E3CC: lui $t0, 0x800a
8009E3D0: addiu $t0, $t0, -0x1ab0
8009E3D4: addu $t0, $t0, $a1
8009E3D8: lbu $t1, ($t0)
8009E3DC: lbu $t2, 0x1ad5($s1)
8009E3E0: addiu $a3, $zero, 5
8009E3E4: bne $t2, $a1, 0x8009e3f0
8009E3E8: nop 
8009E3EC: addiu $a3, $zero, 6
8009E3F0: move $a1, $a2
8009E3F4: j 0x8009e480
8009E3F8: move $a2, $t1
8009E3FC: addiu $sp, $sp, -0x28
8009E400: sw $ra, 0x24($sp)
8009E404: jal 0x800951a0
8009E408: nop 
8009E40C: lui $t0, 0x800a
8009E410: addiu $t0, $t0, -0x1b3c
8009E414: lbu $t1, 1($t0)
8009E418: nop 
8009E41C: beqz $t1, 0x8009e460
8009E420: nop 
8009E424: lui $t2, 0x8019
8009E428: lbu $t1, 0x1ad5($t2)
8009E42C: lui $t0, 0x800a
8009E430: addiu $t0, $t0, -0x1ab0
8009E434: addu $t0, $t0, $t1
8009E438: lbu $a1, ($t0)
8009E43C: addiu $t0, $zero, 0x80
8009E440: sw $t0, 0x10($sp)
8009E444: sw $t0, 0x14($sp)
8009E448: sw $t0, 0x18($sp)
8009E44C: sw $zero, 0x1c($sp)
8009E450: addiu $a0, $zero, 0xfc
8009E454: addiu $a2, $zero, 0x2a
8009E458: jal 0x80096990
8009E45C: addiu $a3, $zero, 0xa
8009E460: lw $ra, 0x24($sp)
8009E464: addiu $sp, $sp, 0x28
8009E468: jr $ra
8009E46C: nop 
8009E470: addiu $a1, $zero, -1
8009E474: addiu $a2, $zero, -1
8009E478: j 0x8002d230
8009E47C: addiu $a3, $zero, -1
8009E480: addiu $sp, $sp, -0x30
8009E484: sw $ra, 0x2c($sp)
8009E488: sw $a0, 0x20($sp)
8009E48C: sw $a2, 0x10($sp)
8009E490: sw $a3, 0x14($sp)
8009E494: sw $zero, 0x18($sp)
8009E498: addiu $t0, $zero, 1
8009E49C: sw $t0, 0x1c($sp)
8009E4A0: move $a3, $a1
8009E4A4: addiu $a0, $zero, 0x80
8009E4A8: addiu $a1, $zero, 0x80
8009E4AC: jal 0x8001f970
8009E4B0: addiu $a2, $zero, 0x80
8009E4B4: lw $ra, 0x2c($sp)
8009E4B8: addiu $sp, $sp, 0x30
8009E4BC: jr $ra
8009E4C0: nop 
