==== FUNCTION 8002d59c .. 8002db37
// callers: 8002dbd4 8002de78

void FUN_8002d59c(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
                 int param_6)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 auStack_820 [2048];
  
  if (*(int *)(param_1 + 0x74) + *(int *)(param_1 + 0x88) < 0x81) {
    puVar4 = (undefined1 *)0x1f800200;
  }
  else {
    puVar4 = auStack_820;
  }
  FUN_8002e47c(*(undefined4 *)(param_1 + 4),0x1f800000,puVar4,*(undefined4 *)(param_1 + 0x74));
  FUN_8002e548(*(undefined4 *)(param_1 + 8),param_6 + *(int *)(param_1 + 0x78) * 4,
               *(undefined4 *)(param_1 + 0x7c),*(undefined4 *)(param_1 + 0x80));
  iVar3 = 0;
  if (0 < *(int *)(param_1 + 0x84)) {
    do {
      uVar1 = *(uint *)(iVar3 * 4 + *(int *)(param_1 + 0xc));
      *(undefined4 *)((uVar1 >> 0x10) * 4 + param_4) =
           *(undefined4 *)((uVar1 & 0xff) * 4 + 0x1f800000);
      uVar1 = *(uint *)(iVar3 * 4 + *(int *)(param_1 + 0xc));
      *(undefined2 *)((uVar1 >> 0x10) * 2 + param_5) = *(undefined2 *)(puVar4 + (uVar1 & 0xff) * 4);
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(param_1 + 0x84));
  }
  iVar3 = 0;
  if (0 < *(int *)(param_1 + 0x88)) {
    do {
      uVar1 = *(uint *)(iVar3 * 4 + *(int *)(param_1 + 0x10));
      *(undefined4 *)((uVar1 >> 0x10) * 4 + 0x1f800000) =
           *(undefined4 *)((uVar1 & 0xffff) * 4 + param_4);
      uVar1 = *(uint *)(iVar3 * 4 + *(int *)(param_1 + 0x10));
      *(int *)(puVar4 + (uVar1 >> 0x10) * 4) = (int)*(short *)((uVar1 & 0xffff) * 2 + param_5);
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(param_1 + 0x88));
  }
  uVar2 = FUN_8002e74c((int)*(short *)(param_1 + 0x8c),param_2,*(undefined4 *)(param_1 + 0x14),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002e82c((int)*(short *)(param_1 + 0x98),uVar2,*(undefined4 *)(param_1 + 0x2c),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002e940((int)*(short *)(param_1 + 0x90),uVar2,*(undefined4 *)(param_1 + 0x1c),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002ea24((int)*(short *)(param_1 + 0x94),uVar2,*(undefined4 *)(param_1 + 0x24),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002eb34((int)*(short *)(param_1 + 0x9c),uVar2,*(undefined4 *)(param_1 + 0x34),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002ec94((int)*(short *)(param_1 + 0x8e),uVar2,*(undefined4 *)(param_1 + 0x18),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002ed90((int)*(short *)(param_1 + 0x9a),uVar2,*(undefined4 *)(param_1 + 0x30),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002eecc((int)*(short *)(param_1 + 0x92),uVar2,*(undefined4 *)(param_1 + 0x20),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002efc8((int)*(short *)(param_1 + 0x96),uVar2,*(undefined4 *)(param_1 + 0x28),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f104((int)*(short *)(param_1 + 0x9e),uVar2,*(undefined4 *)(param_1 + 0x38),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f2ac((int)*(short *)(param_1 + 0xa0),uVar2,*(undefined4 *)(param_1 + 0x3c),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f360((int)*(short *)(param_1 + 0xa2),uVar2,*(undefined4 *)(param_1 + 0x40),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f43c((int)*(short *)(param_1 + 0xa4),uVar2,*(undefined4 *)(param_1 + 0x44),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f558((int)*(short *)(param_1 + 0xa6),uVar2,*(undefined4 *)(param_1 + 0x48),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f6a4((int)*(short *)(param_1 + 0xa8),uVar2,*(undefined4 *)(param_1 + 0x4c),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f7a8((int)*(short *)(param_1 + 0xaa),uVar2,*(undefined4 *)(param_1 + 0x50),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f8cc((int)*(short *)(param_1 + 0xac),uVar2,*(undefined4 *)(param_1 + 0x54),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002f980((int)*(short *)(param_1 + 0xae),uVar2,*(undefined4 *)(param_1 + 0x58),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002fa50((int)*(short *)(param_1 + 0xb0),uVar2,*(undefined4 *)(param_1 + 0x5c),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002fb30((int)*(short *)(param_1 + 0xb2),uVar2,*(undefined4 *)(param_1 + 0x60),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002fc2c((int)*(short *)(param_1 + 0xb4),uVar2,*(undefined4 *)(param_1 + 100),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002fd40((int)*(short *)(param_1 + 0xb6),uVar2,*(undefined4 *)(param_1 + 0x68),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  uVar2 = FUN_8002fe7c((int)*(short *)(param_1 + 0xb8),uVar2,*(undefined4 *)(param_1 + 0x6c),
                       0x1f800000,puVar4,param_6,iRam800774e4 + -0x180);
  FUN_8002ff30((int)*(short *)(param_1 + 0xba),uVar2,*(undefined4 *)(param_1 + 0x70),0x1f800000,
               puVar4,param_6,iRam800774e4 + -0x180);
  return;
}


==== FUNCTION 8002db38 .. 8002dc17
// callers: 8002dc2c 8002dbe4 8002dbf0

void FUN_8002db38(int param_1)

{
  int in_v0;
  undefined4 uVar1;
  
  if (param_1 != 0) {
    *(undefined4 *)(in_v0 + 0x15040) = *(undefined4 *)(param_1 + iRam800774ec * 4 + 0xf8);
    if (*(int *)(param_1 + 0xf0) == 1) {
      uVar1 = *(undefined4 *)(param_1 + 0xdc);
      FUN_8004b02c(param_1 + 0x4c);
      FUN_8004affc(param_1 + 0x6c);
      FUN_8004b08c(param_1 + 0x6c);
      uVar1 = FUN_8002d59c(uVar1,*(undefined4 *)(in_v0 + 0x15040),param_1 + 0x2c);
      *(undefined4 *)(in_v0 + 0x15040) = uVar1;
    }
    FUN_8002db38(*(undefined4 *)(param_1 + 0xe4));
    FUN_8002db38(*(undefined4 *)(param_1 + 0xe8));
  }
  return;
}


==== FUNCTION 8002dc50 .. 8002decf
// callers: 8002dee4 8002de90 8002dea4

void FUN_8002dc50(int param_1,undefined4 param_2,int *param_3)

{
  int in_v0;
  int iVar1;
  undefined4 uVar2;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  undefined1 auStack_40 [32];
  
  if (param_1 != 0) {
    *(undefined4 *)(in_v0 + 0x15040) = *(undefined4 *)(param_1 + iRam800774ec * 4 + 0xf8);
    iVar1 = param_1 + 0x2c;
    FUN_8001ded8(param_1,*(undefined4 *)(param_1 + 0x28));
    *(undefined4 *)(*(int *)(param_1 + 0x28) + 0x14) = *(undefined4 *)(param_1 + 0x18);
    *(undefined4 *)(*(int *)(param_1 + 0x28) + 0x18) = *(undefined4 *)(param_1 + 0x1c);
    *(undefined4 *)(*(int *)(param_1 + 0x28) + 0x1c) = *(undefined4 *)(param_1 + 0x20);
    iStack_50 = *param_3 * *(int *)(param_1 + 8) >> 0xc;
    iStack_4c = param_3[1] * *(int *)(param_1 + 0xc) >> 0xc;
    iStack_48 = param_3[2] * *(int *)(param_1 + 0x10) >> 0xc;
    FUN_8001e0a8(iVar1,*(undefined4 *)(param_1 + 0x28));
    *(int *)(param_1 + 0x40) = *(int *)(*(int *)(param_1 + 0x28) + 0x14) * *param_3 >> 0xc;
    *(int *)(param_1 + 0x44) = *(int *)(*(int *)(param_1 + 0x28) + 0x18) * param_3[1] >> 0xc;
    *(int *)(param_1 + 0x48) = *(int *)(*(int *)(param_1 + 0x28) + 0x1c) * param_3[2] >> 0xc;
    FUN_8004ab6c(param_2,iVar1,auStack_40);
    FUN_8001e0a8(iVar1,auStack_40);
    FUN_8004aa5c(uRam80069368,auStack_40,param_1 + 0x4c);
    FUN_8001e0f0(iVar1,&iStack_50);
    FUN_8004ab6c(0x800613b8,iVar1,param_1 + 0x6c);
    if (*(int *)(param_1 + 0xf0) - 1U < 2) {
      if (*(int *)(param_1 + 0xf0) == 2) {
        uVar2 = *(undefined4 *)(*(int *)(param_1 + 0xdc) + 0xdc);
      }
      else {
        uVar2 = *(undefined4 *)(param_1 + 0xdc);
      }
      FUN_8004b02c(param_1 + 0x4c);
      FUN_8004affc(param_1 + 0x6c);
      FUN_8004b08c(param_1 + 0x6c);
      uVar2 = FUN_8002d59c(uVar2,*(undefined4 *)(in_v0 + 0x15040),param_1 + 0x2c);
      *(undefined4 *)(in_v0 + 0x15040) = uVar2;
    }
    FUN_8002dc50(*(undefined4 *)(param_1 + 0xe4),param_2,param_3);
    FUN_8002dc50(*(undefined4 *)(param_1 + 0xe8),auStack_40,&iStack_50);
  }
  return;
}


==== FUNCTION 8002e47c .. 8002e547
// callers: 8002d610

void FUN_8002e47c(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,uint param_4)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  uVar7 = *param_1;
  uVar8 = param_1[1];
  uVar9 = param_1[2];
  uVar10 = param_1[3];
  uVar6 = 0;
  puVar4 = param_2;
  puVar5 = param_3;
  if (0 < (int)(param_4 - 2)) {
    do {
      setCopReg(2,0,uVar7);
      setCopReg(2,0x800,uVar8);
      setCopReg(2,0x1000,uVar9);
      setCopReg(2,0x1800,uVar10);
      setCopReg(2,param_1,param_1[4]);
      setCopReg(2,puVar4,param_1[5]);
      param_2 = puVar4 + 3;
      param_3 = puVar5 + 3;
      copFunction(2,0x280030);
      uVar7 = param_1[6];
      uVar8 = param_1[7];
      uVar9 = param_1[8];
      uVar10 = param_1[9];
      uVar6 = uVar6 + 3;
      uVar2 = getCopReg(2,0xc);
      *puVar4 = uVar2;
      uVar2 = getCopReg(2,0xd);
      puVar4[1] = uVar2;
      uVar2 = getCopReg(2,0xe);
      puVar4[2] = uVar2;
      uVar2 = getCopReg(2,0x11);
      *puVar5 = uVar2;
      uVar2 = getCopReg(2,0x12);
      puVar5[1] = uVar2;
      uVar2 = getCopReg(2,0x13);
      puVar5[2] = uVar2;
      param_1 = param_1 + 6;
      puVar4 = param_2;
      puVar5 = param_3;
    } while (uVar6 < param_4 - 2);
  }
  while (uVar6 != param_4) {
    setCopReg(2,0,uVar7);
    setCopReg(2,0x800,uVar8);
    copFunction(2,0x180001);
    uVar6 = uVar6 + 1;
    iVar3 = 3;
    do {
      bVar1 = iVar3 != 0;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    uVar7 = getCopReg(2,0xe);
    *param_2 = uVar7;
    uVar7 = getCopReg(2,0x13);
    *param_3 = uVar7;
    param_2 = param_2 + 1;
    param_3 = param_3 + 1;
    uVar7 = uVar9;
    uVar8 = uVar10;
  }
  return;
}


==== FUNCTION 8002e548 .. 8002e74b
// callers: 8002d62c

void FUN_8002e548(uint *param_1,undefined4 *param_2,int param_3,int param_4)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 in_zero;
  undefined4 in_at;
  int iVar3;
  undefined4 in_v0;
  undefined4 in_v1;
  uint *puVar4;
  uint *puVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  
  iVar6 = 0;
  puVar5 = param_1;
  if (param_3 != 0) {
    do {
      setCopReg(2,param_3,*puVar5);
      uVar8 = puVar5[1];
      param_1 = puVar5 + 2;
      uVar9 = uVar8 - 2;
      uVar7 = 0;
      if ((int)uVar9 < 1) {
        uVar10 = *param_1;
        uVar11 = puVar5[3];
        uVar12 = puVar5[4];
        uVar13 = puVar5[5];
        goto LAB_8002e61c;
      }
      setCopReg(2,in_zero,*param_1);
      setCopReg(2,in_at,puVar5[3]);
      setCopReg(2,in_v0,puVar5[4]);
      setCopReg(2,in_v1,puVar5[5]);
      setCopReg(2,param_1,puVar5[6]);
      setCopReg(2,param_2,puVar5[7]);
      copFunction(2,0xf80416);
      uVar10 = puVar5[8];
      uVar11 = puVar5[9];
      uVar12 = puVar5[10];
      uVar13 = puVar5[0xb];
      uVar14 = puVar5[0xc];
      uVar15 = puVar5[0xd];
      param_1 = puVar5 + 8;
      uVar7 = 3;
      param_2 = param_2 + 3;
      if (3 < uVar9) {
        do {
          uVar2 = getCopReg(2,0x14);
          param_2[-3] = uVar2;
          uVar2 = getCopReg(2,0x15);
          param_2[-2] = uVar2;
          uVar2 = getCopReg(2,0x16);
          param_2[-1] = uVar2;
          setCopReg(2,0,uVar10);
          setCopReg(2,0x800,uVar11);
          setCopReg(2,0x1000,uVar12);
          setCopReg(2,0x1800,uVar13);
          setCopReg(2,0x2000,uVar14);
          setCopReg(2,0x2800,uVar15);
          copFunction(2,0xf80416);
          uVar10 = param_1[6];
          uVar11 = param_1[7];
          uVar12 = param_1[8];
          uVar13 = param_1[9];
          uVar14 = param_1[10];
          uVar15 = param_1[0xb];
          param_1 = param_1 + 6;
          uVar7 = uVar7 + 3;
          param_2 = param_2 + 3;
        } while (uVar7 < uVar9);
      }
      uVar2 = getCopReg(2,0x14);
      param_2[-3] = uVar2;
      uVar2 = getCopReg(2,0x15);
      param_2[-2] = uVar2;
      uVar2 = getCopReg(2,0x16);
      param_2[-1] = uVar2;
      while (uVar7 != uVar8) {
LAB_8002e61c:
        setCopReg(2,0,uVar10);
        setCopReg(2,0x800,uVar11);
        param_1 = param_1 + 2;
        copFunction(2,0xe80413);
        uVar7 = uVar7 + 1;
        iVar3 = 5;
        do {
          bVar1 = iVar3 != 0;
          iVar3 = iVar3 + -1;
        } while (bVar1);
        uVar2 = getCopReg(2,0x16);
        *param_2 = uVar2;
        in_at = 0xffffffff;
        param_2 = param_2 + 1;
        uVar10 = uVar12;
        uVar11 = uVar13;
      }
      iVar6 = iVar6 + 1;
      puVar5 = param_1;
    } while (iVar6 != param_3);
  }
  iVar6 = 0;
  if (param_4 != 0) {
    do {
      uVar8 = param_1[1];
      setCopReg(2,0x3000,*param_1 & 0xffffff);
      uVar9 = *param_1 >> 0x18;
      setCopReg(2,in_zero,param_1[2]);
      setCopReg(2,in_at,param_1[3]);
      puVar5 = param_1 + 4;
      copFunction(2,0x4a6412);
      param_2 = param_2 + 1;
      uVar7 = uVar9;
      do {
        uVar7 = uVar7 - 1;
        copFunction(2,0xa80428);
      } while (uVar7 != 0);
      setCopReg(2,0,*puVar5);
      copFunction(2,0x1280414);
      setCopReg(2,in_at,param_1[5]);
      uVar7 = 1;
      puVar4 = puVar5;
      if (uVar8 != 1) {
        do {
          uVar2 = getCopReg(2,0x16);
          param_2[-1] = uVar2;
          copFunction(2,0x4a6412);
          puVar5 = puVar4 + 2;
          param_2 = param_2 + 1;
          uVar10 = uVar9;
          do {
            uVar10 = uVar10 - 1;
            copFunction(2,0xa80428);
          } while (uVar10 != 0);
          setCopReg(2,0,puVar4[2]);
          copFunction(2,0x1280414);
          setCopReg(2,in_at,puVar4[3]);
          uVar7 = uVar7 + 1;
          puVar4 = puVar5;
        } while (uVar7 != uVar8);
      }
      uVar2 = getCopReg(2,0x16);
      param_2[-1] = uVar2;
      iVar6 = iVar6 + 1;
      param_1 = puVar5;
    } while (iVar6 != param_4);
  }
  return;
}


==== FUNCTION 8002e74c .. 8002e82b
// callers: 8002d770

uint FUN_8002e74c(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      setCopReg(2,uVar7,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar5 = param_3[1];
      iVar3 = getCopReg(2,0xc000);
      param_3 = param_3 + 2;
      if (0 < iVar3) {
        iVar8 = *(int *)(param_5 + uVar6);
        iVar10 = *(int *)(param_5 + uVar7);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0xc) = uVar1;
        iVar3 = *(int *)((uVar5 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar5 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar5) * 8;
        puVar9 = (uint *)(((uint)(iVar8 + iVar10) >> 3) * 4 + param_7);
        uVar5 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar9 << 8) >> (3 - uVar5) * 8;
        *puVar9 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x14;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002e82c .. 8002e93f
// callers: 8002d798

uint FUN_8002e82c(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  undefined4 uVar12;
  uint uVar13;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar9 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar9 + param_4));
      uVar10 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar9,*(undefined4 *)(uVar10 + param_4));
      setCopReg(2,uVar10,*(undefined4 *)((uVar6 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar6 = param_3[1];
      uVar13 = param_3[2];
      iVar7 = getCopReg(2,0xc000);
      param_3 = param_3 + 3;
      if (0 < iVar7) {
        iVar7 = *(int *)((uVar6 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar2 = param_2 + 6 & 3;
        puVar3 = (uint *)((param_2 + 6) - uVar2);
        *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | (uint)(iVar7 << 8) >> (3 - uVar2) * 8;
        uVar12 = *(undefined4 *)((uVar6 >> 0xe & 0x3fffc) + param_6);
        iVar7 = *(int *)(param_5 + uVar9);
        iVar11 = *(int *)(param_5 + uVar10);
        uVar8 = *(undefined4 *)((uVar13 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        *(undefined4 *)(param_2 + 0x14) = uVar8;
        *(undefined4 *)(param_2 + 0xc) = uVar12;
        puVar4 = (uint *)(((uint)(iVar7 + iVar11) >> 3) * 4 + param_7);
        uVar6 = param_2 + 2 & 3;
        puVar3 = (uint *)((param_2 + 2) - uVar6);
        *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | (*puVar4 << 8) >> (3 - uVar6) * 8;
        *puVar4 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x1c;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002e940 .. 8002ea23
// callers: 8002d7c0

uint FUN_8002e940(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  int iVar9;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      setCopReg(2,uVar7,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar5 = param_3[1];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        iVar3 = *(int *)((uVar5 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar5 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar5) * 8;
        iVar3 = *(int *)(param_5 + uVar6);
        iVar9 = *(int *)(param_5 + uVar7);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        puVar8 = (uint *)(((uint)(iVar3 + iVar9) >> 3) * 4 + param_7);
        uVar5 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar8 << 8) >> (3 - uVar5) * 8;
        *puVar8 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x20;
      param_3 = param_3 + 4;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002ea24 .. 8002eb33
// callers: 8002d7e8

uint FUN_8002ea24(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined4 uVar9;
  uint *puVar10;
  uint uVar11;
  int iVar12;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      setCopReg(2,uVar8,*(undefined4 *)((uVar6 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar6 = param_3[1];
      uVar11 = param_3[2];
      iVar4 = getCopReg(2,0xc000);
      if (0 < iVar4) {
        iVar4 = *(int *)((uVar6 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar2 = param_2 + 6 & 3;
        puVar3 = (uint *)((param_2 + 6) - uVar2);
        *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | (uint)(iVar4 << 8) >> (3 - uVar2) * 8;
        uVar9 = *(undefined4 *)((uVar6 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x14) = uVar1;
        *(undefined4 *)(param_2 + 0x10) = uVar9;
        *(undefined4 *)(param_2 + 0x1c) = *(undefined4 *)((uVar11 & 0xffff) * 4 + param_6);
        iVar4 = *(int *)(param_5 + uVar7);
        iVar12 = *(int *)(param_5 + uVar8);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        puVar10 = (uint *)(((uint)(iVar4 + iVar12) >> 3) * 4 + param_7);
        uVar6 = param_2 + 2 & 3;
        puVar3 = (uint *)((param_2 + 2) - uVar6);
        *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | (*puVar10 << 8) >> (3 - uVar6) * 8;
        *puVar10 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x28;
      param_3 = param_3 + 5;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002eb34 .. 8002ec93
// callers: 8002d810

uint FUN_8002eb34(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  int iVar11;
  uint *puVar12;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar7 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      setCopReg(2,uVar8,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar5 = param_3[1];
      uVar9 = param_3[2];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        iVar3 = *(int *)((uVar5 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar6 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar6) * 8;
        uVar10 = *(undefined4 *)((uVar5 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        *(undefined4 *)(param_2 + 0xc) = uVar10;
        uVar10 = *(undefined4 *)((uVar9 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        *(undefined4 *)(param_2 + 0x14) = uVar10;
        uVar6 = param_3[3];
        uVar5 = param_2 + 0x1e & 3;
        puVar2 = (uint *)((param_2 + 0x1e) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 |
                  (uint)(*(int *)((uVar9 >> 0xe & 0x3fffc) + param_6) << 8) >> (3 - uVar5) * 8;
        uVar10 = *(undefined4 *)((uVar6 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        *(undefined4 *)(param_2 + 0x28) = uVar10;
        uVar10 = *(undefined4 *)((uVar6 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x2c) = uVar1;
        *(undefined4 *)(param_2 + 0x34) = uVar10;
        iVar11 = *(int *)(param_5 + uVar7);
        iVar3 = *(int *)(param_5 + uVar8);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x38) = uVar1;
        puVar12 = (uint *)(((uint)(iVar11 + iVar3) >> 3) * 4 + param_7);
        uVar5 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar12 << 8) >> (3 - uVar5) * 8;
        *puVar12 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x40;
      param_3 = param_3 + 6;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002ec94 .. 8002ed8f
// callers: 8002d838

uint FUN_8002ec94(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  int iVar11;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        uVar4 = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x14) = uVar1;
        *(undefined4 *)(param_2 + 0xc) = uVar4;
        iVar3 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar6 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar6) * 8;
        iVar3 = *(int *)(param_5 + uVar7);
        iVar11 = *(int *)(param_5 + uVar9);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar1;
        puVar10 = (uint *)(((uint)(iVar3 + iVar11) >> 3) * 4 + param_7);
        uVar6 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (*puVar10 << 8) >> (3 - uVar6) * 8;
        *puVar10 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x18;
      param_3 = param_3 + 2;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002ed90 .. 8002eecb
// callers: 8002d860

uint FUN_8002ed90(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  uint *puVar11;
  uint uVar12;
  int iVar13;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      uVar12 = param_3[2];
      iVar4 = getCopReg(2,0xc000);
      if (0 < iVar4) {
        iVar4 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        uVar2 = param_2 + 6 & 3;
        puVar3 = (uint *)((param_2 + 6) - uVar2);
        *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | (uint)(iVar4 << 8) >> (3 - uVar2) * 8;
        uVar10 = *(undefined4 *)((uVar8 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        *(undefined4 *)(param_2 + 0x14) = uVar10;
        *(undefined4 *)(param_2 + 0x1c) = *(undefined4 *)((uVar12 & 0xffff) * 4 + param_6);
        *(undefined4 *)(param_2 + 0xc) = *(undefined4 *)((uVar12 >> 0xe & 0x3fffc) + param_6);
        iVar4 = *(int *)(param_5 + uVar7);
        iVar13 = *(int *)(param_5 + uVar9);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar1;
        puVar11 = (uint *)(((uint)(iVar4 + iVar13) >> 3) * 4 + param_7);
        *(undefined4 *)(param_2 + 0x10) = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar6 = param_2 + 2 & 3;
        puVar3 = (uint *)((param_2 + 2) - uVar6);
        *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar6) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x24;
      param_3 = param_3 + 3;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002eecc .. 8002efc7
// callers: 8002d888

uint FUN_8002eecc(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint *puVar9;
  int iVar10;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar5 >> 0x16 & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      copFunction(2,0x1400006);
      uVar7 = param_3[1];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        iVar3 = *(int *)((uVar7 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar7 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar7);
        *puVar2 = *puVar2 & -1 << (uVar7 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar7) * 8;
        iVar3 = *(int *)(param_5 + uVar6);
        iVar10 = *(int *)(param_5 + uVar8);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar1;
        puVar9 = (uint *)(((uint)(iVar3 + iVar10) >> 3) * 4 + param_7);
        *(undefined4 *)(param_2 + 0x10) = *(undefined4 *)((uVar5 & 0xff) * 4 + param_4);
        uVar5 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar9 << 8) >> (3 - uVar5) * 8;
        *puVar9 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x28;
      param_3 = param_3 + 4;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002efc8 .. 8002f103
// callers: 8002d8b0

uint FUN_8002efc8(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  uint *puVar11;
  uint uVar12;
  int iVar13;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      uVar12 = param_3[2];
      iVar4 = getCopReg(2,0xc000);
      if (0 < iVar4) {
        iVar4 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x2c) = uVar1;
        uVar2 = param_2 + 6 & 3;
        puVar3 = (uint *)((param_2 + 6) - uVar2);
        *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | (uint)(iVar4 << 8) >> (3 - uVar2) * 8;
        uVar10 = *(undefined4 *)((uVar8 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        *(undefined4 *)(param_2 + 0x1c) = uVar10;
        *(undefined4 *)(param_2 + 0x28) = *(undefined4 *)((uVar12 & 0xffff) * 4 + param_6);
        *(undefined4 *)(param_2 + 0x10) = *(undefined4 *)((uVar12 >> 0xe & 0x3fffc) + param_6);
        iVar4 = *(int *)(param_5 + uVar7);
        iVar13 = *(int *)(param_5 + uVar9);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar1;
        puVar11 = (uint *)(((uint)(iVar4 + iVar13) >> 3) * 4 + param_7);
        *(undefined4 *)(param_2 + 0x14) = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar6 = param_2 + 2 & 3;
        puVar3 = (uint *)((param_2 + 2) - uVar6);
        *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar6) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x34;
      param_3 = param_3 + 6;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f104 .. 8002f2ab
// callers: 8002d8d8

uint FUN_8002f104(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  uint *puVar11;
  uint uVar12;
  int iVar13;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      uVar12 = param_3[2];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        iVar3 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar4 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x20) = uVar4;
        uVar1 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar1);
        *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar1) * 8;
        uVar10 = *(undefined4 *)((uVar8 >> 0xe & 0x3fffc) + param_6);
        uVar4 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar4;
        *(undefined4 *)(param_2 + 0x14) = uVar10;
        uVar10 = *(undefined4 *)((uVar12 & 0xffff) * 4 + param_6);
        uVar4 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar4;
        *(undefined4 *)(param_2 + 0x1c) = uVar10;
        uVar10 = *(undefined4 *)((uVar12 >> 0xe & 0x3fffc) + param_6);
        uVar4 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x50) = uVar4;
        *(undefined4 *)(param_2 + 0xc) = uVar10;
        uVar12 = param_3[3];
        uVar4 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x44) = uVar4;
        iVar3 = *(int *)((uVar12 & 0xffff) * 4 + param_6);
        uVar4 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x2c) = uVar4;
        uVar8 = param_2 + 0x2a & 3;
        puVar2 = (uint *)((param_2 + 0x2a) - uVar8);
        *puVar2 = *puVar2 & -1 << (uVar8 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar8) * 8;
        *(undefined4 *)(param_2 + 0x40) = *(undefined4 *)((uVar12 >> 0xe & 0x3fffc) + param_6);
        uVar8 = param_3[4];
        uVar4 = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        *(undefined4 *)(param_2 + 0x4c) = *(undefined4 *)((uVar8 & 0xffff) * 4 + param_6);
        uVar10 = *(undefined4 *)((uVar8 >> 0xe & 0x3fffc) + param_6);
        *(undefined4 *)(param_2 + 0x10) = uVar4;
        *(undefined4 *)(param_2 + 0x34) = uVar10;
        iVar3 = *(int *)(param_5 + uVar7);
        iVar13 = *(int *)(param_5 + uVar9);
        *(undefined4 *)(param_2 + 0x38) = uVar4;
        puVar11 = (uint *)(((uint)(iVar3 + iVar13) >> 3) * 4 + param_7);
        uVar6 = param_2 + 0x26 & 3;
        puVar2 = (uint *)((param_2 + 0x26) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar6) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x58;
      param_3 = param_3 + 8;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f2ac .. 8002f35f
// callers: 8002d900

uint FUN_8002f2ac(int param_1,uint param_2,uint *param_3,int param_4,int param_5,undefined4 param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      setCopReg(2,uVar7,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      iVar3 = getCopReg(2,0xc000);
      param_3 = param_3 + 4;
      if (0 < iVar3) {
        puVar8 = (uint *)(((uint)(*(int *)(param_5 + uVar6) + *(int *)(param_5 + uVar7)) >> 3) * 4 +
                         param_7);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar5 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar8 << 8) >> (3 - uVar5) * 8;
        *puVar8 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x20;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f360 .. 8002f43b
// callers: 8002d928

uint FUN_8002f360(int param_1,uint param_2,uint *param_3,int param_4,int param_5,undefined4 param_6,
                 int param_7)

{
  bool bVar1;
  undefined4 uVar2;
  uint *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint *puVar11;
  int iVar12;
  
  iVar6 = 0;
  if (param_1 != 0) {
    do {
      uVar7 = *param_3;
      iVar6 = iVar6 + 1;
      uVar8 = uVar7 >> 6 & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar7 >> 0xe & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      uVar10 = uVar7 >> 0x16 & 0x3fc;
      setCopReg(2,uVar9,*(undefined4 *)(uVar10 + param_4));
      copFunction(2,0x1400006);
      uVar5 = *(undefined4 *)((uVar7 & 0xff) * 4 + param_4);
      iVar4 = 1;
      do {
        bVar1 = iVar4 != 0;
        iVar4 = iVar4 + -1;
      } while (bVar1);
      iVar4 = getCopReg(2,0xc000);
      param_3 = param_3 + 5;
      if (0 < iVar4) {
        uVar2 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x20) = uVar2;
        uVar2 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar2;
        uVar2 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar2;
        iVar4 = *(int *)(param_5 + uVar8);
        iVar12 = *(int *)(param_5 + uVar10);
        *(undefined4 *)(param_2 + 0x10) = uVar5;
        puVar11 = (uint *)(((uint)(iVar4 + iVar12) >> 3) * 4 + param_7);
        uVar7 = param_2 + 2 & 3;
        puVar3 = (uint *)((param_2 + 2) - uVar7);
        *puVar3 = *puVar3 & -1 << (uVar7 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar7) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x28;
    } while (iVar6 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f43c .. 8002f557
// callers: 8002d950

uint FUN_8002f43c(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  int iVar11;
  uint *puVar12;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      setCopReg(2,uVar8,*(undefined4 *)((uVar6 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar6 = param_3[1];
      uVar9 = param_3[2];
      iVar4 = getCopReg(2,0xc000);
      if (0 < iVar4) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        iVar4 = *(int *)((uVar6 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar2 = param_2 + 6 & 3;
        puVar3 = (uint *)((param_2 + 6) - uVar2);
        *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | (uint)(iVar4 << 8) >> (3 - uVar2) * 8;
        uVar10 = *(undefined4 *)((uVar6 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x24) = uVar1;
        *(undefined4 *)(param_2 + 0xc) = uVar10;
        uVar10 = *(undefined4 *)((uVar9 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x2c) = uVar1;
        *(undefined4 *)(param_2 + 0x14) = uVar10;
        iVar11 = *(int *)(param_5 + uVar7);
        iVar4 = *(int *)(param_5 + uVar8);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x34) = uVar1;
        puVar12 = (uint *)(((uint)(iVar11 + iVar4) >> 3) * 4 + param_7);
        uVar6 = param_2 + 0x1e & 3;
        puVar3 = (uint *)((param_2 + 0x1e) - uVar6);
        *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | (*puVar12 << 8) >> (3 - uVar6) * 8;
        *puVar12 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x3c;
      param_3 = param_3 + 5;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f558 .. 8002f6a3
// callers: 8002d978

uint FUN_8002f558(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  uint uVar11;
  int iVar12;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      uVar11 = param_3[2];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        uVar4 = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        *(undefined4 *)(param_2 + 0x10) = uVar4;
        *(undefined4 *)(param_2 + 0x34) = uVar4;
        iVar3 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar6 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar6) * 8;
        uVar4 = *(undefined4 *)((uVar8 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar1;
        *(undefined4 *)(param_2 + 0x14) = uVar4;
        uVar4 = *(undefined4 *)((uVar11 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x44) = uVar1;
        *(undefined4 *)(param_2 + 0x1c) = uVar4;
        uVar4 = *(undefined4 *)((uVar11 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x3c) = uVar1;
        *(undefined4 *)(param_2 + 0xc) = uVar4;
        iVar3 = *(int *)(param_5 + uVar7);
        iVar12 = *(int *)(param_5 + uVar9);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x2c) = uVar1;
        puVar10 = (uint *)(((uint)(iVar3 + iVar12) >> 3) * 4 + param_7);
        uVar6 = param_2 + 0x26 & 3;
        puVar2 = (uint *)((param_2 + 0x26) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (*puVar10 << 8) >> (3 - uVar6) * 8;
        *puVar10 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x4c;
      param_3 = param_3 + 6;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f6a4 .. 8002f7a7
// callers: 8002d9a0

uint FUN_8002f6a4(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      setCopReg(2,uVar7,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      iVar9 = *(int *)(param_5 + uVar6);
      iVar8 = *(int *)(param_5 + uVar7);
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0xc) = uVar1;
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar6 = param_3[1];
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x1c) = uVar1;
        iVar3 = *(int *)((uVar6 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x24) = uVar1;
        uVar5 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar5) * 8;
        iVar3 = *(int *)((uVar6 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x2c) = uVar1;
        uVar5 = param_2 + 0x1a & 3;
        puVar2 = (uint *)((param_2 + 0x1a) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar5) * 8;
        puVar10 = (uint *)(((uint)(iVar9 + iVar8) >> 3) * 4 + param_7);
        uVar5 = param_2 + 0x16 & 3;
        puVar2 = (uint *)((param_2 + 0x16) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar10 << 8) >> (3 - uVar5) * 8;
        *puVar10 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x34;
      param_3 = param_3 + 4;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f7a8 .. 8002f8cb
// callers: 8002d9c8

uint FUN_8002f7a8(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x14) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar4 = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar1;
        *(undefined4 *)(param_2 + 0xc) = uVar4;
        *(undefined4 *)(param_2 + 0x28) = uVar4;
        iVar3 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x38) = uVar1;
        uVar6 = param_2 + 6 & 3;
        puVar2 = (uint *)((param_2 + 6) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar6) * 8;
        iVar3 = *(int *)((uVar8 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x30) = uVar1;
        uVar6 = param_2 + 0x1e & 3;
        puVar2 = (uint *)((param_2 + 0x1e) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar6) * 8;
        iVar10 = *(int *)(param_5 + uVar7);
        iVar3 = *(int *)(param_5 + uVar9);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        puVar11 = (uint *)(((uint)(iVar10 + iVar3) >> 3) * 4 + param_7);
        uVar6 = param_2 + 0x1a & 3;
        puVar2 = (uint *)((param_2 + 0x1a) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar6) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x40;
      param_3 = param_3 + 5;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f8cc .. 8002f97f
// callers: 8002d9f0

uint FUN_8002f8cc(int param_1,uint param_2,uint *param_3,int param_4,int param_5,undefined4 param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      setCopReg(2,uVar7,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      iVar8 = *(int *)(param_5 + uVar6);
      iVar10 = *(int *)(param_5 + uVar7);
      iVar3 = getCopReg(2,0xc000);
      param_3 = param_3 + 2;
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 8) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0xc) = uVar1;
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        puVar9 = (uint *)(((uint)(iVar8 + iVar10) >> 3) * 4 + param_7);
        uVar5 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar9 << 8) >> (3 - uVar5) * 8;
        *puVar9 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x14;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002f980 .. 8002fa4f
// callers: 8002da18

uint FUN_8002f980(int param_1,uint param_2,uint *param_3,int param_4,int param_5,undefined4 param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      iVar10 = *(int *)(param_5 + uVar7);
      iVar12 = *(int *)(param_5 + uVar9);
      iVar3 = getCopReg(2,0xc000);
      param_3 = param_3 + 2;
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x14) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar4 = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 8) = uVar1;
        *(undefined4 *)(param_2 + 0xc) = uVar4;
        puVar11 = (uint *)(((uint)(iVar10 + iVar12) >> 3) * 4 + param_7);
        uVar6 = param_2 + 2 & 3;
        puVar2 = (uint *)((param_2 + 2) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar6) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x18;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002fa50 .. 8002fb2f
// callers: 8002da40

uint FUN_8002fa50(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      setCopReg(2,uVar7,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar5 = param_3[1];
      iVar3 = getCopReg(2,0xc000);
      param_3 = param_3 + 2;
      if (0 < iVar3) {
        iVar8 = *(int *)(param_5 + uVar6);
        iVar10 = *(int *)(param_5 + uVar7);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x14) = uVar1;
        iVar3 = *(int *)((uVar5 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar5 = param_2 + 0xe & 3;
        puVar2 = (uint *)((param_2 + 0xe) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar5) * 8;
        puVar9 = (uint *)(((uint)(iVar8 + iVar10) >> 3) * 4 + param_7);
        uVar5 = param_2 + 10 & 3;
        puVar2 = (uint *)((param_2 + 10) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar9 << 8) >> (3 - uVar5) * 8;
        *puVar9 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x1c;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002fb30 .. 8002fc2b
// callers: 8002da68

uint FUN_8002fb30(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  int iVar11;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      iVar3 = getCopReg(2,0xc000);
      if (0 < iVar3) {
        uVar4 = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x1c) = uVar1;
        *(undefined4 *)(param_2 + 0x14) = uVar4;
        iVar3 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar6 = param_2 + 0xe & 3;
        puVar2 = (uint *)((param_2 + 0xe) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar6) * 8;
        iVar3 = *(int *)(param_5 + uVar7);
        iVar11 = *(int *)(param_5 + uVar9);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        puVar10 = (uint *)(((uint)(iVar3 + iVar11) >> 3) * 4 + param_7);
        uVar6 = param_2 + 10 & 3;
        puVar2 = (uint *)((param_2 + 10) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (*puVar10 << 8) >> (3 - uVar6) * 8;
        *puVar10 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x20;
      param_3 = param_3 + 2;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002fc2c .. 8002fd3f
// callers: 8002da90

uint FUN_8002fc2c(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  undefined4 uVar12;
  uint uVar13;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar9 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar9 + param_4));
      uVar10 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar9,*(undefined4 *)(uVar10 + param_4));
      setCopReg(2,uVar10,*(undefined4 *)((uVar6 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      uVar6 = param_3[1];
      uVar13 = param_3[2];
      iVar7 = getCopReg(2,0xc000);
      param_3 = param_3 + 3;
      if (0 < iVar7) {
        iVar7 = *(int *)((uVar6 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar2 = param_2 + 0xe & 3;
        puVar3 = (uint *)((param_2 + 0xe) - uVar2);
        *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | (uint)(iVar7 << 8) >> (3 - uVar2) * 8;
        uVar12 = *(undefined4 *)((uVar6 >> 0xe & 0x3fffc) + param_6);
        iVar7 = *(int *)(param_5 + uVar9);
        iVar11 = *(int *)(param_5 + uVar10);
        uVar8 = *(undefined4 *)((uVar13 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        *(undefined4 *)(param_2 + 0x1c) = uVar8;
        *(undefined4 *)(param_2 + 0x14) = uVar12;
        puVar4 = (uint *)(((uint)(iVar7 + iVar11) >> 3) * 4 + param_7);
        uVar6 = param_2 + 10 & 3;
        puVar3 = (uint *)((param_2 + 10) - uVar6);
        *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | (*puVar4 << 8) >> (3 - uVar6) * 8;
        *puVar4 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x24;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002fd40 .. 8002fe7b
// callers: 8002dab8

uint FUN_8002fd40(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  uint *puVar11;
  uint uVar12;
  int iVar13;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      uVar8 = param_3[1];
      uVar12 = param_3[2];
      iVar4 = getCopReg(2,0xc000);
      if (0 < iVar4) {
        iVar4 = *(int *)((uVar8 & 0xffff) * 4 + param_6);
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x28) = uVar1;
        uVar2 = param_2 + 0xe & 3;
        puVar3 = (uint *)((param_2 + 0xe) - uVar2);
        *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | (uint)(iVar4 << 8) >> (3 - uVar2) * 8;
        uVar10 = *(undefined4 *)((uVar8 >> 0xe & 0x3fffc) + param_6);
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x20) = uVar1;
        *(undefined4 *)(param_2 + 0x1c) = uVar10;
        *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)((uVar12 & 0xffff) * 4 + param_6);
        *(undefined4 *)(param_2 + 0x14) = *(undefined4 *)((uVar12 >> 0xe & 0x3fffc) + param_6);
        iVar4 = *(int *)(param_5 + uVar7);
        iVar13 = *(int *)(param_5 + uVar9);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        puVar11 = (uint *)(((uint)(iVar4 + iVar13) >> 3) * 4 + param_7);
        *(undefined4 *)(param_2 + 0x18) = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar6 = param_2 + 10 & 3;
        puVar3 = (uint *)((param_2 + 10) - uVar6);
        *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar6) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x2c;
      param_3 = param_3 + 4;
    } while (iVar5 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002fe7c .. 8002ff2f
// callers: 8002dae0

uint FUN_8002fe7c(int param_1,uint param_2,uint *param_3,int param_4,int param_5,undefined4 param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  
  iVar4 = 0;
  if (param_1 != 0) {
    do {
      uVar5 = *param_3;
      iVar4 = iVar4 + 1;
      uVar6 = uVar5 >> 6 & 0x3fc;
      setCopReg(2,uVar5,*(undefined4 *)(uVar6 + param_4));
      uVar7 = uVar5 >> 0xe & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      setCopReg(2,uVar7,*(undefined4 *)((uVar5 >> 0x16 & 0x3fc) + param_4));
      copFunction(2,0x1400006);
      iVar8 = *(int *)(param_5 + uVar6);
      iVar10 = *(int *)(param_5 + uVar7);
      iVar3 = getCopReg(2,0xc000);
      param_3 = param_3 + 2;
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x14) = uVar1;
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        puVar9 = (uint *)(((uint)(iVar8 + iVar10) >> 3) * 4 + param_7);
        uVar5 = param_2 + 10 & 3;
        puVar2 = (uint *)((param_2 + 10) - uVar5);
        *puVar2 = *puVar2 & -1 << (uVar5 + 1) * 8 | (*puVar9 << 8) >> (3 - uVar5) * 8;
        *puVar9 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x1c;
    } while (iVar4 != param_1);
  }
  return param_2;
}


==== FUNCTION 8002ff30 .. 8002ffff
// callers: 8002db08

uint FUN_8002ff30(int param_1,uint param_2,uint *param_3,int param_4,int param_5,undefined4 param_6,
                 int param_7)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  
  iVar5 = 0;
  if (param_1 != 0) {
    do {
      uVar6 = *param_3;
      iVar5 = iVar5 + 1;
      uVar7 = uVar6 >> 6 & 0x3fc;
      setCopReg(2,uVar6,*(undefined4 *)(uVar7 + param_4));
      uVar8 = uVar6 >> 0xe & 0x3fc;
      setCopReg(2,uVar7,*(undefined4 *)(uVar8 + param_4));
      uVar9 = uVar6 >> 0x16 & 0x3fc;
      setCopReg(2,uVar8,*(undefined4 *)(uVar9 + param_4));
      copFunction(2,0x1400006);
      iVar10 = *(int *)(param_5 + uVar7);
      iVar12 = *(int *)(param_5 + uVar9);
      iVar3 = getCopReg(2,0xc000);
      param_3 = param_3 + 2;
      if (0 < iVar3) {
        uVar1 = getCopReg(2,0xc);
        *(undefined4 *)(param_2 + 0x1c) = uVar1;
        uVar1 = getCopReg(2,0xd);
        *(undefined4 *)(param_2 + 0x18) = uVar1;
        uVar4 = *(undefined4 *)((uVar6 & 0xff) * 4 + param_4);
        uVar1 = getCopReg(2,0xe);
        *(undefined4 *)(param_2 + 0x10) = uVar1;
        *(undefined4 *)(param_2 + 0x14) = uVar4;
        puVar11 = (uint *)(((uint)(iVar10 + iVar12) >> 3) * 4 + param_7);
        uVar6 = param_2 + 10 & 3;
        puVar2 = (uint *)((param_2 + 10) - uVar6);
        *puVar2 = *puVar2 & -1 << (uVar6 + 1) * 8 | (*puVar11 << 8) >> (3 - uVar6) * 8;
        *puVar11 = param_2 & 0xffffff;
      }
      param_2 = param_2 + 0x20;
    } while (iVar5 != param_1);
  }
  return param_2;
}


