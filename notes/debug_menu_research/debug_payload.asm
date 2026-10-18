8009DF00: addiu $sp, $sp, -0x50
8009DF04: sw $ra, 0x4c($sp)
8009DF08: sw $s0, 0x48($sp)
8009DF0C: sw $s1, 0x44($sp)
8009DF10: sw $s2, 0x40($sp)
8009DF14: sw $s3, 0x3c($sp)
8009DF18: sw $s4, 0x38($sp)
8009DF1C: lui $s0, 0x800a
8009DF20: addiu $s0, $s0, -0x1ae0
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
8009DF74: bnez $t0, 0x8009e1f4
8009DF78: nop
8009DF7C: andi $t0, $s3, 0x40
8009DF80: beqz $t0, 0x8009e1f4
8009DF84: nop
8009DF88: lbu $t0, 0x1ad5($s1)
8009DF8C: addiu $t1, $zero, 3
8009DF90: beq $t0, $t1, 0x8009dfa4
8009DF94: addiu $a0, $zero, 1
8009DF98: addiu $t1, $zero, 4
8009DF9C: bne $t0, $t1, 0x8009e1f4
8009DFA0: addiu $a0, $zero, 3
8009DFA4: j 0x8009e184
8009DFA8: sb $t0, 2($s0)
8009DFAC: lbu $t2, 1($s0)
8009DFB0: nop
8009DFB4: bnez $t2, 0x8009e0c0
8009DFB8: nop
8009DFBC: andi $t1, $s3, 0x10
8009DFC0: bnez $t1, 0x8009e1b4
8009DFC4: nop
8009DFC8: lui $t2, 0x800a
8009DFCC: addiu $t2, $t2, -0x1a28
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
8009E01C: jal 0x8009e4cc
8009E020: addiu $a0, $zero, 0x200
8009E024: j 0x8009e1e4
8009E028: nop
8009E02C: lbu $t0, ($s0)
8009E030: addiu $t2, $zero, 2
8009E034: beq $t0, $t2, 0x8009e084
8009E038: addiu $t2, $zero, 5
8009E03C: beq $t0, $t2, 0x8009e084
8009E040: nop
8009E044: andi $t2, $s3, 0x840
8009E048: beqz $t2, 0x8009e1e4
8009E04C: addiu $t2, $zero, 1
8009E050: bne $t0, $t2, 0x8009e068
8009E054: nop
8009E058: beqz $t1, 0x8009e184
8009E05C: addiu $a0, $zero, 2
8009E060: j 0x8009e184
8009E064: addiu $a0, $zero, 5
8009E068: addiu $t2, $zero, 3
8009E06C: bne $t0, $t2, 0x8009e378
8009E070: nop
8009E074: beqz $t1, 0x8009e390
8009E078: nop
8009E07C: j 0x8009e3a4
8009E080: nop
8009E084: andi $t2, $s3, 0x840
8009E088: beqz $t2, 0x8009e1e4
8009E08C: nop
8009E090: jal 0x8009e140
8009E094: nop
8009E098: and $t4, $t4, $t2
8009E09C: sltiu $t4, $t4, 1
8009E0A0: xori $t4, $t4, 1
8009E0A4: sb $t4, 3($s0)
8009E0A8: addiu $t1, $zero, 1
8009E0AC: sb $t1, 1($s0)
8009E0B0: jal 0x8009e4cc
8009E0B4: addiu $a0, $zero, 0x201
8009E0B8: j 0x8009e1e4
8009E0BC: nop
8009E0C0: andi $t1, $s3, 0x10
8009E0C4: bnez $t1, 0x8009e12c
8009E0C8: nop
8009E0CC: andi $t1, $s3, 0x5000
8009E0D0: beqz $t1, 0x8009e0f8
8009E0D4: nop
8009E0D8: lbu $t1, 3($s0)
8009E0DC: nop
8009E0E0: xori $t1, $t1, 1
8009E0E4: sb $t1, 3($s0)
8009E0E8: jal 0x8009e4cc
8009E0EC: addiu $a0, $zero, 0x200
8009E0F0: j 0x8009e1e4
8009E0F4: nop
8009E0F8: andi $t1, $s3, 0x840
8009E0FC: beqz $t1, 0x8009e1e4
8009E100: nop
8009E104: jal 0x8009e140
8009E108: nop
8009E10C: or $t4, $t4, $t2
8009E110: xor $t4, $t4, $t2
8009E114: lbu $t1, 3($s0)
8009E118: nop
8009E11C: beqz $t1, 0x8009e128
8009E120: nop
8009E124: or $t4, $t4, $t2
8009E128: sb $t4, -0x979($t3)
8009E12C: sb $zero, 1($s0)
8009E130: jal 0x8009e4cc
8009E134: addiu $a0, $zero, 0x201
8009E138: j 0x8009e1e4
8009E13C: nop
8009E140: lbu $t1, 0x1ad5($s1)
8009E144: lbu $t0, ($s0)
8009E148: lui $t2, 0x800a
8009E14C: addiu $t2, $t2, -0x1a10
8009E150: sll $t3, $t0, 2
8009E154: addu $t3, $t3, $t0
8009E158: addu $t2, $t2, $t3
8009E15C: addu $t2, $t2, $t1
8009E160: lbu $t2, -5($t2)
8009E164: lui $t5, 0x800a
8009E168: addiu $t5, $t5, -0x1ad0
8009E16C: sll $t3, $t0, 3
8009E170: addu $t5, $t5, $t3
8009E174: lui $t3, 0x8005
8009E178: lbu $t4, -0x979($t3)
8009E17C: jr $ra
8009E180: nop
8009E184: sb $a0, ($s0)
8009E188: lui $t2, 0x800a
8009E18C: addiu $t2, $t2, -0x1a28
8009E190: sll $t0, $a0, 1
8009E194: addu $t2, $t2, $t0
8009E198: lbu $t0, ($t2)
8009E19C: nop
8009E1A0: sb $t0, 0x1ad5($s1)
8009E1A4: jal 0x8009e4cc
8009E1A8: addiu $a0, $zero, 0x201
8009E1AC: j 0x8009e1e4
8009E1B0: nop
8009E1B4: lui $t2, 0x800a
8009E1B8: addiu $t2, $t2, -0x1a1c
8009E1BC: addu $t2, $t2, $t0
8009E1C0: lbu $a0, ($t2)
8009E1C4: lbu $t1, 6($t2)
8009E1C8: sb $a0, ($s0)
8009E1CC: bnez $a0, 0x8009e1d8
8009E1D0: nop
8009E1D4: lbu $t1, 2($s0)
8009E1D8: sb $t1, 0x1ad5($s1)
8009E1DC: jal 0x8009e4cc
8009E1E0: addiu $a0, $zero, 0x201
8009E1E4: sh $zero, -0x2a0($s2)
8009E1E8: sh $zero, -0x29e($s2)
8009E1EC: sh $zero, -0x298($s2)
8009E1F0: sh $zero, -0x296($s2)
8009E1F4: lbu $t0, ($s0)
8009E1F8: lui $s4, 0x800a
8009E1FC: addiu $s4, $s4, -0x1aa0
8009E200: sll $t1, $t0, 2
8009E204: sll $t0, $t0, 4
8009E208: addu $t0, $t0, $t1
8009E20C: addu $s4, $s4, $t0
8009E210: lui $t2, 0x800a
8009E214: addiu $t2, $t2, -0x1adc
8009E218: lw $t0, ($s4)
8009E21C: lw $t1, 4($s4)
8009E220: sw $t0, ($t2)
8009E224: lw $t0, 8($s4)
8009E228: sw $t1, 4($t2)
8009E22C: sw $t0, 8($t2)
8009E230: jal 0x80092828
8009E234: nop
8009E238: lbu $t0, 0x1ab8($s1)
8009E23C: nop
8009E240: bnez $t0, 0x8009e404
8009E244: nop
8009E248: lw $a0, 0xc($s4)
8009E24C: addiu $a2, $zero, 0x5e
8009E250: jal 0x8009e428
8009E254: addiu $a1, $zero, 3
8009E258: lw $a0, 0x10($s4)
8009E25C: addiu $a2, $zero, 0x5e
8009E260: jal 0x8009e428
8009E264: addiu $a1, $zero, 4
8009E268: lbu $t0, ($s0)
8009E26C: addiu $t1, $zero, 2
8009E270: beq $t0, $t1, 0x8009e280
8009E274: addiu $t1, $zero, 5
8009E278: bne $t0, $t1, 0x8009e404
8009E27C: nop
8009E280: addiu $s4, $zero, 1
8009E284: lbu $t0, 1($s0)
8009E288: lbu $t1, 0x1ad5($s1)
8009E28C: beqz $t0, 0x8009e29c
8009E290: nop
8009E294: beq $t1, $s4, 0x8009e2c4
8009E298: nop
8009E29C: jal 0x8009e144
8009E2A0: move $t1, $s4
8009E2A4: lw $a0, ($t5)
8009E2A8: and $t4, $t4, $t2
8009E2AC: beqz $t4, 0x8009e2b8
8009E2B0: nop
8009E2B4: lw $a0, 4($t5)
8009E2B8: move $a1, $s4
8009E2BC: jal 0x8009e428
8009E2C0: addiu $a2, $zero, 0x138
8009E2C4: addiu $s4, $s4, 1
8009E2C8: lbu $t0, ($s0)
8009E2CC: lui $t1, 0x800a
8009E2D0: addiu $t1, $t1, -0x1a28
8009E2D4: sll $t0, $t0, 1
8009E2D8: addu $t1, $t1, $t0
8009E2DC: lbu $t0, 1($t1)
8009E2E0: nop
8009E2E4: addiu $t0, $t0, 1
8009E2E8: bne $s4, $t0, 0x8009e284
8009E2EC: nop
8009E2F0: lbu $t0, 1($s0)
8009E2F4: nop
8009E2F8: beqz $t0, 0x8009e404
8009E2FC: nop
8009E300: jal 0x8009e140
8009E304: nop
8009E308: move $s3, $t5
8009E30C: lbu $t0, 0x1ad5($s1)
8009E310: lui $t1, 0x800a
8009E314: addiu $t1, $t1, -0x19f7
8009E318: addu $t1, $t1, $t0
8009E31C: lbu $s4, ($t1)
8009E320: lbu $t0, 3($s0)
8009E324: lw $a0, ($s3)
8009E328: addiu $a1, $zero, 0x138
8009E32C: addiu $a2, $s4, 3
8009E330: addiu $a3, $zero, 6
8009E334: beqz $t0, 0x8009e340
8009E338: nop
8009E33C: addiu $a3, $zero, 5
8009E340: jal 0x8009e4dc
8009E344: nop
8009E348: lbu $t0, 3($s0)
8009E34C: lw $a0, 4($s3)
8009E350: addiu $a1, $zero, 0x138
8009E354: addiu $a2, $s4, 0xf
8009E358: addiu $a3, $zero, 5
8009E35C: beqz $t0, 0x8009e368
8009E360: nop
8009E364: addiu $a3, $zero, 6
8009E368: jal 0x8009e4dc
8009E36C: nop
8009E370: j 0x8009e404
8009E374: nop
8009E378: lbu $t0, 0x1ad5($s1)
8009E37C: addiu $s4, $zero, 7
8009E380: beqz $t0, 0x8009e3b4
8009E384: nop
8009E388: j 0x8009e3b4
8009E38C: addiu $s4, $zero, 0x10
8009E390: lui $t0, 0x8003
8009E394: addiu $t1, $zero, 2
8009E398: sb $t1, -0x12b8($t0)
8009E39C: j 0x8009e3b4
8009E3A0: move $s4, $zero
8009E3A4: lui $t0, 0x8003
8009E3A8: addiu $t1, $zero, 1
8009E3AC: sb $t1, -0x12b8($t0)
8009E3B0: move $s4, $zero
8009E3B4: jal 0x800927f4
8009E3B8: nop
8009E3BC: jal 0x8002c9cc
8009E3C0: nop
8009E3C4: jal 0x8001fe24
8009E3C8: nop
8009E3CC: sb $s4, -0x384($s2)
8009E3D0: addiu $t0, $s2, -0x488
8009E3D4: addu $t0, $t0, $s4
8009E3D8: addiu $t1, $zero, 1
8009E3DC: sb $t1, ($t0)
8009E3E0: sb $zero, -0x448($s2)
8009E3E4: sh $t1, -0x195c($s2)
8009E3E8: sb $zero, ($s0)
8009E3EC: addiu $t0, $zero, 0x21
8009E3F0: sw $t0, -0x184c($s2)
8009E3F4: addiu $t0, $zero, 2
8009E3F8: sb $t0, 0xcc4($s2)
8009E3FC: addiu $t0, $zero, 0xc
8009E400: sw $t0, 0xcc0($s2)
8009E404: lw $s4, 0x38($sp)
8009E408: lw $s3, 0x3c($sp)
8009E40C: lw $s2, 0x40($sp)
8009E410: lw $s1, 0x44($sp)
8009E414: lw $s0, 0x48($sp)
8009E418: lw $ra, 0x4c($sp)
8009E41C: addiu $sp, $sp, 0x50
8009E420: jr $ra
8009E424: nop
8009E428: lui $t0, 0x800a
8009E42C: addiu $t0, $t0, -0x19f7
8009E430: addu $t0, $t0, $a1
8009E434: lbu $t1, ($t0)
8009E438: lbu $t2, 0x1ad5($s1)
8009E43C: addiu $a3, $zero, 5
8009E440: bne $t2, $a1, 0x8009e44c
8009E444: nop
8009E448: addiu $a3, $zero, 6
8009E44C: move $a1, $a2
8009E450: j 0x8009e4dc
8009E454: move $a2, $t1
8009E458: addiu $sp, $sp, -0x28
8009E45C: sw $ra, 0x24($sp)
8009E460: jal 0x800951a0
8009E464: nop
8009E468: lui $t0, 0x800a
8009E46C: addiu $t0, $t0, -0x1ae0
8009E470: lbu $t1, 1($t0)
8009E474: nop
8009E478: beqz $t1, 0x8009e4bc
8009E47C: nop
8009E480: lui $t2, 0x8019
8009E484: lbu $t1, 0x1ad5($t2)
8009E488: lui $t0, 0x800a
8009E48C: addiu $t0, $t0, -0x19f7
8009E490: addu $t0, $t0, $t1
8009E494: lbu $a1, ($t0)
8009E498: addiu $t0, $zero, 0x80
8009E49C: sw $t0, 0x10($sp)
8009E4A0: sw $t0, 0x14($sp)
8009E4A4: sw $t0, 0x18($sp)
8009E4A8: sw $zero, 0x1c($sp)
8009E4AC: addiu $a0, $zero, 0x130
8009E4B0: addiu $a2, $zero, 0x2a
8009E4B4: jal 0x80096990
8009E4B8: addiu $a3, $zero, 0xa
8009E4BC: lw $ra, 0x24($sp)
8009E4C0: addiu $sp, $sp, 0x28
8009E4C4: jr $ra
8009E4C8: nop
8009E4CC: addiu $a1, $zero, -1
8009E4D0: addiu $a2, $zero, -1
8009E4D4: j 0x8002d230
8009E4D8: addiu $a3, $zero, -1
8009E4DC: addiu $sp, $sp, -0x30
8009E4E0: sw $ra, 0x2c($sp)
8009E4E4: sw $a0, 0x20($sp)
8009E4E8: sw $a2, 0x10($sp)
8009E4EC: sw $a3, 0x14($sp)
8009E4F0: sw $zero, 0x18($sp)
8009E4F4: addiu $t0, $zero, 1
8009E4F8: sw $t0, 0x1c($sp)
8009E4FC: move $a3, $a1
8009E500: addiu $a0, $zero, 0x80
8009E504: addiu $a1, $zero, 0x80
8009E508: jal 0x8001f970
8009E50C: addiu $a2, $zero, 0x80
8009E510: lw $ra, 0x2c($sp)
8009E514: addiu $sp, $sp, 0x30
8009E518: jr $ra
8009E51C: nop
