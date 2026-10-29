
void FUN_80035f60(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,uint param_4)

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


