8009DF00: addiu $sp, $sp, -0x50
8009DF04: sw $ra, 0x4c($sp)
8009DF08: sw $s0, 0x48($sp)
8009DF0C: sw $s1, 0x44($sp)
8009DF10: sw $s2, 0x40($sp)
8009DF14: sw $s3, 0x3c($sp)
8009DF18: sw $s4, 0x38($sp)
8009DF1C: lui $s0, 0x800a
8009DF20: addiu $s0, $s0, -0x1a74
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
8009DF74: bnez $t0, 0x8009e204
8009DF78: nop
8009DF7C: andi $t0, $s3, 0x40
8009DF80: beqz $t0, 0x8009e204
8009DF84: nop
8009DF88: lbu $t0, 0x1ad5($s1)
8009DF8C: addiu $t1, $zero, 3
8009DF90: beq $t0, $t1, 0x8009dfa4
8009DF94: addiu $a0, $zero, 1
8009DF98: addiu $t1, $zero, 4
8009DF9C: bne $t0, $t1, 0x8009e204
8009DFA0: addiu $a0, $zero, 3
8009DFA4: j 0x8009e194
8009DFA8: sb $t0, 2($s0)
8009DFAC: lbu $t2, 3($s0)
8009DFB0: addiu $t3, $zero, 2
8009DFB4: beq $t2, $t3, 0x8009e3c0
8009DFB8: nop
8009DFBC: lbu $t2, 1($s0)
8009DFC0: nop
8009DFC4: bnez $t2, 0x8009e0d0
8009DFC8: nop
8009DFCC: andi $t1, $s3, 0x10
8009DFD0: bnez $t1, 0x8009e1c4
8009DFD4: nop
8009DFD8: lui $t2, 0x800a
8009DFDC: addiu $t2, $t2, -0x19bc
8009DFE0: sll $t0, $t0, 1
8009DFE4: addu $t2, $t2, $t0
8009DFE8: lbu $t3, ($t2)
8009DFEC: lbu $t4, 1($t2)
8009DFF0: lbu $t1, 0x1ad5($s1)
8009DFF4: andi $t0, $s3, 0x1000
8009DFF8: beqz $t0, 0x8009e010
8009DFFC: nop
8009E000: beq $t1, $t3, 0x8009e028
8009E004: move $t0, $t4
8009E008: j 0x8009e028
8009E00C: addiu $t0, $t1, -1
8009E010: andi $t0, $s3, 0x4000
8009E014: beqz $t0, 0x8009e03c
8009E018: nop
8009E01C: beq $t1, $t4, 0x8009e028
8009E020: move $t0, $t3
8009E024: addiu $t0, $t1, 1
8009E028: sb $t0, 0x1ad5($s1)
8009E02C: jal 0x8009e538
8009E030: addiu $a0, $zero, 0x200
8009E034: j 0x8009e1f4
8009E038: nop
8009E03C: lbu $t0, ($s0)
8009E040: addiu $t2, $zero, 2
8009E044: beq $t0, $t2, 0x8009e094
8009E048: addiu $t2, $zero, 5
8009E04C: beq $t0, $t2, 0x8009e094
8009E050: nop
8009E054: andi $t2, $s3, 0x840
8009E058: beqz $t2, 0x8009e1f4
8009E05C: addiu $t2, $zero, 1
8009E060: bne $t0, $t2, 0x8009e078
8009E064: nop
8009E068: beqz $t1, 0x8009e194
8009E06C: addiu $a0, $zero, 2
8009E070: j 0x8009e194
8009E074: addiu $a0, $zero, 5
8009E078: addiu $t2, $zero, 3
8009E07C: bne $t0, $t2, 0x8009e388
8009E080: nop
8009E084: beqz $t1, 0x8009e3a0
8009E088: nop
8009E08C: j 0x8009e3e8
8009E090: nop
8009E094: andi $t2, $s3, 0x840
8009E098: beqz $t2, 0x8009e1f4
8009E09C: nop
8009E0A0: jal 0x8009e150
8009E0A4: nop
8009E0A8: and $t4, $t4, $t2
8009E0AC: sltiu $t4, $t4, 1
8009E0B0: xori $t4, $t4, 1
8009E0B4: sb $t4, 3($s0)
8009E0B8: addiu $t1, $zero, 1
8009E0BC: sb $t1, 1($s0)
8009E0C0: jal 0x8009e538
8009E0C4: addiu $a0, $zero, 0x201
8009E0C8: j 0x8009e1f4
8009E0CC: nop
8009E0D0: andi $t1, $s3, 0x10
8009E0D4: bnez $t1, 0x8009e13c
8009E0D8: nop
8009E0DC: andi $t1, $s3, 0x5000
8009E0E0: beqz $t1, 0x8009e108
8009E0E4: nop
8009E0E8: lbu $t1, 3($s0)
8009E0EC: nop
8009E0F0: xori $t1, $t1, 1
8009E0F4: sb $t1, 3($s0)
8009E0F8: jal 0x8009e538
8009E0FC: addiu $a0, $zero, 0x200
8009E100: j 0x8009e1f4
8009E104: nop
8009E108: andi $t1, $s3, 0x840
8009E10C: beqz $t1, 0x8009e1f4
8009E110: nop
8009E114: jal 0x8009e150
8009E118: nop
8009E11C: or $t4, $t4, $t2
8009E120: xor $t4, $t4, $t2
8009E124: lbu $t1, 3($s0)
8009E128: nop
8009E12C: beqz $t1, 0x8009e138
8009E130: nop
8009E134: or $t4, $t4, $t2
8009E138: sb $t4, -0x979($t3)
8009E13C: sb $zero, 1($s0)
8009E140: jal 0x8009e538
8009E144: addiu $a0, $zero, 0x201
8009E148: j 0x8009e1f4
8009E14C: nop
8009E150: lbu $t1, 0x1ad5($s1)
8009E154: lbu $t0, ($s0)
8009E158: lui $t2, 0x800a
8009E15C: addiu $t2, $t2, -0x19a4
8009E160: sll $t3, $t0, 2
8009E164: addu $t3, $t3, $t0
8009E168: addu $t2, $t2, $t3
8009E16C: addu $t2, $t2, $t1
8009E170: lbu $t2, -5($t2)
8009E174: lui $t5, 0x800a
8009E178: addiu $t5, $t5, -0x1a64
8009E17C: sll $t3, $t0, 3
8009E180: addu $t5, $t5, $t3
8009E184: lui $t3, 0x8005
8009E188: lbu $t4, -0x979($t3)
8009E18C: jr $ra
8009E190: nop
8009E194: sb $a0, ($s0)
8009E198: lui $t2, 0x800a
8009E19C: addiu $t2, $t2, -0x19bc
8009E1A0: sll $t0, $a0, 1
8009E1A4: addu $t2, $t2, $t0
8009E1A8: lbu $t0, ($t2)
8009E1AC: nop
8009E1B0: sb $t0, 0x1ad5($s1)
8009E1B4: jal 0x8009e538
8009E1B8: addiu $a0, $zero, 0x201
8009E1BC: j 0x8009e1f4
8009E1C0: nop
8009E1C4: lui $t2, 0x800a
8009E1C8: addiu $t2, $t2, -0x19b0
8009E1CC: addu $t2, $t2, $t0
8009E1D0: lbu $a0, ($t2)
8009E1D4: lbu $t1, 6($t2)
8009E1D8: sb $a0, ($s0)
8009E1DC: bnez $a0, 0x8009e1e8
8009E1E0: nop
8009E1E4: lbu $t1, 2($s0)
8009E1E8: sb $t1, 0x1ad5($s1)
8009E1EC: jal 0x8009e538
8009E1F0: addiu $a0, $zero, 0x201
8009E1F4: sh $zero, -0x2a0($s2)
8009E1F8: sh $zero, -0x29e($s2)
8009E1FC: sh $zero, -0x298($s2)
8009E200: sh $zero, -0x296($s2)
8009E204: lbu $t0, ($s0)
8009E208: lui $s4, 0x800a
8009E20C: addiu $s4, $s4, -0x1a34
8009E210: sll $t1, $t0, 2
8009E214: sll $t0, $t0, 4
8009E218: addu $t0, $t0, $t1
8009E21C: addu $s4, $s4, $t0
8009E220: lui $t2, 0x800a
8009E224: addiu $t2, $t2, -0x1a70
8009E228: lw $t0, ($s4)
8009E22C: lw $t1, 4($s4)
8009E230: sw $t0, ($t2)
8009E234: lw $t0, 8($s4)
8009E238: sw $t1, 4($t2)
8009E23C: sw $t0, 8($t2)
8009E240: jal 0x80092828
8009E244: nop
8009E248: lbu $t0, 0x1ab8($s1)
8009E24C: nop
8009E250: bnez $t0, 0x8009e448
8009E254: nop
8009E258: lw $a0, 0xc($s4)
8009E25C: addiu $a2, $zero, 0x5e
8009E260: jal 0x8009e46c
8009E264: addiu $a1, $zero, 3
8009E268: lw $a0, 0x10($s4)
8009E26C: addiu $a2, $zero, 0x5e
8009E270: jal 0x8009e46c
8009E274: addiu $a1, $zero, 4
8009E278: lbu $t0, ($s0)
8009E27C: addiu $t1, $zero, 2
8009E280: beq $t0, $t1, 0x8009e290
8009E284: addiu $t1, $zero, 5
8009E288: bne $t0, $t1, 0x8009e448
8009E28C: nop
8009E290: addiu $s4, $zero, 1
8009E294: lbu $t0, 1($s0)
8009E298: lbu $t1, 0x1ad5($s1)
8009E29C: beqz $t0, 0x8009e2ac
8009E2A0: nop
8009E2A4: beq $t1, $s4, 0x8009e2d4
8009E2A8: nop
8009E2AC: jal 0x8009e154
8009E2B0: move $t1, $s4
8009E2B4: lw $a0, ($t5)
8009E2B8: and $t4, $t4, $t2
8009E2BC: beqz $t4, 0x8009e2c8
8009E2C0: nop
8009E2C4: lw $a0, 4($t5)
8009E2C8: move $a1, $s4
8009E2CC: jal 0x8009e46c
8009E2D0: addiu $a2, $zero, 0x138
8009E2D4: addiu $s4, $s4, 1
8009E2D8: lbu $t0, ($s0)
8009E2DC: lui $t1, 0x800a
8009E2E0: addiu $t1, $t1, -0x19bc
8009E2E4: sll $t0, $t0, 1
8009E2E8: addu $t1, $t1, $t0
8009E2EC: lbu $t0, 1($t1)
8009E2F0: nop
8009E2F4: addiu $t0, $t0, 1
8009E2F8: bne $s4, $t0, 0x8009e294
8009E2FC: nop
8009E300: lbu $t0, 1($s0)
8009E304: nop
8009E308: beqz $t0, 0x8009e448
8009E30C: nop
8009E310: jal 0x8009e150
8009E314: nop
8009E318: move $s3, $t5
8009E31C: lbu $t0, 0x1ad5($s1)
8009E320: lui $t1, 0x800a
8009E324: addiu $t1, $t1, -0x198b
8009E328: addu $t1, $t1, $t0
8009E32C: lbu $s4, ($t1)
8009E330: lbu $t0, 3($s0)
8009E334: lw $a0, ($s3)
8009E338: addiu $a1, $zero, 0x138
8009E33C: addiu $a2, $s4, 3
8009E340: addiu $a3, $zero, 6
8009E344: beqz $t0, 0x8009e350
8009E348: nop
8009E34C: addiu $a3, $zero, 5
8009E350: jal 0x8009e548
8009E354: nop
8009E358: lbu $t0, 3($s0)
8009E35C: lw $a0, 4($s3)
8009E360: addiu $a1, $zero, 0x138
8009E364: addiu $a2, $s4, 0xf
8009E368: addiu $a3, $zero, 5
8009E36C: beqz $t0, 0x8009e378
8009E370: nop
8009E374: addiu $a3, $zero, 6
8009E378: jal 0x8009e548
8009E37C: nop
8009E380: j 0x8009e448
8009E384: nop
8009E388: lbu $t0, 0x1ad5($s1)
8009E38C: addiu $s4, $zero, 7
8009E390: beqz $t0, 0x8009e3f8
8009E394: nop
8009E398: j 0x8009e3f8
8009E39C: addiu $s4, $zero, 0x10
8009E3A0: addiu $t0, $zero, 2
8009E3A4: sb $t0, 3($s0)
8009E3A8: jal 0x8009636c
8009E3AC: nop
8009E3B0: jal 0x8009e538
8009E3B4: addiu $a0, $zero, 0x201
8009E3B8: j 0x8009e1f4
8009E3BC: nop
8009E3C0: jal 0x8009638c
8009E3C4: nop
8009E3C8: beqz $v0, 0x8009e1f4
8009E3CC: nop
8009E3D0: sb $zero, 3($s0)
8009E3D4: lui $t0, 0x8003
8009E3D8: addiu $t1, $zero, 2
8009E3DC: sb $t1, -0x12b8($t0)
8009E3E0: j 0x8009e3f8
8009E3E4: move $s4, $zero
8009E3E8: lui $t0, 0x8003
8009E3EC: addiu $t1, $zero, 1
8009E3F0: sb $t1, -0x12b8($t0)
8009E3F4: move $s4, $zero
8009E3F8: jal 0x800927f4
8009E3FC: nop
8009E400: jal 0x8002c9cc
8009E404: nop
8009E408: jal 0x8001fe24
8009E40C: nop
8009E410: sb $s4, -0x384($s2)
8009E414: addiu $t0, $s2, -0x488
8009E418: addu $t0, $t0, $s4
8009E41C: addiu $t1, $zero, 1
8009E420: sb $t1, ($t0)
8009E424: sb $zero, -0x448($s2)
8009E428: sh $t1, -0x195c($s2)
8009E42C: sb $zero, ($s0)
8009E430: addiu $t0, $zero, 0x21
8009E434: sw $t0, -0x184c($s2)
8009E438: addiu $t0, $zero, 2
8009E43C: sb $t0, 0xcc4($s2)
8009E440: addiu $t0, $zero, 0xc
8009E444: sw $t0, 0xcc0($s2)
8009E448: lw $s4, 0x38($sp)
8009E44C: lw $s3, 0x3c($sp)
8009E450: lw $s2, 0x40($sp)
8009E454: lw $s1, 0x44($sp)
8009E458: lw $s0, 0x48($sp)
8009E45C: lw $ra, 0x4c($sp)
8009E460: addiu $sp, $sp, 0x50
8009E464: jr $ra
8009E468: nop
8009E46C: lui $t0, 0x800a
8009E470: addiu $t0, $t0, -0x198b
8009E474: addu $t0, $t0, $a1
8009E478: lbu $t1, ($t0)
8009E47C: lbu $t2, 0x1ad5($s1)
8009E480: addiu $a3, $zero, 5
8009E484: bne $t2, $a1, 0x8009e490
8009E488: nop
8009E48C: addiu $a3, $zero, 6
8009E490: move $a1, $a2
8009E494: j 0x8009e548
8009E498: move $a2, $t1
8009E49C: lui $t0, 0x800a
8009E4A0: addiu $t0, $t0, -0x1a74
8009E4A4: lbu $t1, 3($t0)
8009E4A8: addiu $t2, $zero, 2
8009E4AC: bne $t1, $t2, 0x8009e4bc
8009E4B0: nop
8009E4B4: jr $ra
8009E4B8: move $v0, $zero
8009E4BC: j 0x8009638c
8009E4C0: nop
8009E4C4: addiu $sp, $sp, -0x28
8009E4C8: sw $ra, 0x24($sp)
8009E4CC: jal 0x800951a0
8009E4D0: nop
8009E4D4: lui $t0, 0x800a
8009E4D8: addiu $t0, $t0, -0x1a74
8009E4DC: lbu $t1, 1($t0)
8009E4E0: nop
8009E4E4: beqz $t1, 0x8009e528
8009E4E8: nop
8009E4EC: lui $t2, 0x8019
8009E4F0: lbu $t1, 0x1ad5($t2)
8009E4F4: lui $t0, 0x800a
8009E4F8: addiu $t0, $t0, -0x198b
8009E4FC: addu $t0, $t0, $t1
8009E500: lbu $a1, ($t0)
8009E504: addiu $t0, $zero, 0x80
8009E508: sw $t0, 0x10($sp)
8009E50C: sw $t0, 0x14($sp)
8009E510: sw $t0, 0x18($sp)
8009E514: sw $zero, 0x1c($sp)
8009E518: addiu $a0, $zero, 0x130
8009E51C: addiu $a2, $zero, 0x2a
8009E520: jal 0x80096990
8009E524: addiu $a3, $zero, 0xa
8009E528: lw $ra, 0x24($sp)
8009E52C: addiu $sp, $sp, 0x28
8009E530: jr $ra
8009E534: nop
8009E538: addiu $a1, $zero, -1
8009E53C: addiu $a2, $zero, -1
8009E540: j 0x8002d230
8009E544: addiu $a3, $zero, -1
8009E548: addiu $sp, $sp, -0x30
8009E54C: sw $ra, 0x2c($sp)
8009E550: sw $a0, 0x20($sp)
8009E554: sw $a2, 0x10($sp)
8009E558: sw $a3, 0x14($sp)
8009E55C: sw $zero, 0x18($sp)
8009E560: addiu $t0, $zero, 1
8009E564: sw $t0, 0x1c($sp)
8009E568: move $a3, $a1
8009E56C: addiu $a0, $zero, 0x80
8009E570: addiu $a1, $zero, 0x80
8009E574: jal 0x8001f970
8009E578: addiu $a2, $zero, 0x80
8009E57C: lw $ra, 0x2c($sp)
8009E580: addiu $sp, $sp, 0x30
8009E584: jr $ra
8009E588: nop
