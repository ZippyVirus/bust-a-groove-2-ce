
uint FUN_80036230(int param_1,uint param_2,uint *param_3,int param_4,int param_5,int param_6,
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


