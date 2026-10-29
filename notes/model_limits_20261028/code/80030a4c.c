
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_80030a4c(uint param_1,int param_2,undefined1 *param_3,undefined4 *param_4,undefined4 param_5
                ,int param_6)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined **ppuVar6;
  undefined **ppuVar7;
  undefined **ppuVar8;
  undefined **ppuVar9;
  int iVar10;
  undefined **ppuVar11;
  undefined **ppuVar12;
  undefined **ppuVar13;
  undefined **ppuVar14;
  undefined *puVar15;
  undefined *puVar16;
  undefined **ppuVar17;
  undefined *puVar18;
  undefined1 *puVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  uint uVar24;
  int *local_40;
  undefined **local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  uint local_30;
  int local_2c;
  
  iVar22 = param_6;
  param_6 = param_6 + 1;
  Archive_GetChild(param_5,iVar22,&local_40);
  piVar4 = local_40;
  iVar22 = param_6;
  param_6 = param_6 + 1;
  Archive_GetChild(param_5,iVar22,&local_40);
  param_3[4] = (byte)param_1 & 0x1f;
  param_3[6] = (char)(param_1 >> 5);
  *(int **)(param_3 + 0xc) = piVar4;
  param_3[5] = (char)param_2;
  iVar22 = *piVar4;
  *(uint *)(param_3 + 0x28) = (uint)(param_3 + 0x172b) & 0xfffffffc;
  iVar23 = ((uint)(param_3 + 0x172b) & 0xfffffffc) + iVar22 * 0xb0;
  *(int *)(param_3 + 0x824) = iVar23;
  *(int **)(param_3 + 0x10) = local_40;
  iVar22 = FUN_800123e8(local_40,iVar23);
  iVar23 = iVar23 + iVar22 * 4;
  *(int *)(param_3 + 0x828) = iVar23;
  uVar24 = iVar23 + iVar22 * 2 + 3U & 0xfffffffc;
  *(uint *)(param_3 + 0x82c) = uVar24;
  iVar23 = uVar24 + iVar22 * 4;
  *(int *)(param_3 + 0x820) = iVar22;
  FUN_80012418(param_3);
  uVar24 = 0;
  FUN_80012490(*(undefined4 *)(param_3 + 0x824),*(undefined4 *)(param_3 + 0x82c),
               *(undefined4 *)(param_3 + 0x820));
  uVar5 = FUN_80022170(piVar4,*(undefined4 *)(param_3 + 0x28));
  puVar19 = param_3 + 0x2c;
  for (iVar22 = *(int *)(param_3 + 0x28); iVar22 != 0; iVar22 = *(int *)(iVar22 + 0x9c)) {
    uVar5 = FUN_80022290(iVar22,uVar5,0);
    if (uVar24 < 2) {
      puVar19 = (undefined1 *)FUN_80022578(iVar22,puVar19);
    }
    uVar24 = uVar24 + 1;
  }
  uVar24 = 0;
  local_38 = param_3 + 0x20;
  local_34 = param_3 + 0x24;
  local_2c = param_2 * 4;
  puVar19 = param_3 + 0x7cc;
  do {
    *puVar19 = 0xff;
    uVar24 = uVar24 + 1;
    puVar19 = param_3 + 0x7cc + uVar24;
  } while (uVar24 < 0x1e);
  (**(code **)(&DAT_80054964 + (uint)(byte)param_3[4] * 4 + param_2 * 0x4c))(param_3);
  *(int *)(param_3 + 0x14) = iVar23;
  ppuVar6 = (undefined **)(&PTR_PTR_800548cc)[param_2 * 0x13 + (uint)(byte)param_3[4]];
  local_3c = ppuVar6;
  if (((byte)param_3[4] == 0x12) && (*(char *)(_DAT_80060e30 + 4) == '\0')) {
    ppuVar7 = &PTR_DAT_800547ac;
    local_3c = &PTR_DAT_800547ac;
    ppuVar8 = ppuVar6;
    do {
      puVar15 = ppuVar8[1];
      puVar16 = ppuVar8[2];
      puVar18 = ppuVar8[3];
      *ppuVar7 = *ppuVar8;
      ppuVar7[1] = puVar15;
      ppuVar7[2] = puVar16;
      ppuVar7[3] = puVar18;
      ppuVar8 = ppuVar8 + 4;
      ppuVar7 = ppuVar7 + 4;
    } while (ppuVar8 != ppuVar6 + 0xc);
    ppuVar7 = ppuVar6 + 0xc;
    ppuVar12 = ppuVar6 + 0x18;
    ppuVar11 = &PTR_DAT_800547dc;
    ppuVar13 = &PTR_DAT_8005480c;
    ppuVar14 = &PTR_DAT_8005483c;
    ppuVar17 = &PTR_DAT_8005486c;
    ppuVar8 = ppuVar7;
    do {
      puVar18 = ppuVar8[1];
      puVar15 = ppuVar8[2];
      puVar16 = ppuVar8[3];
      *ppuVar11 = *ppuVar8;
      ppuVar11[1] = puVar18;
      ppuVar11[2] = puVar15;
      ppuVar11[3] = puVar16;
      ppuVar8 = ppuVar8 + 4;
      ppuVar11 = ppuVar11 + 4;
      ppuVar9 = ppuVar12;
    } while (ppuVar8 != ppuVar12);
    do {
      puVar18 = ppuVar9[1];
      puVar15 = ppuVar9[2];
      puVar16 = ppuVar9[3];
      *ppuVar13 = *ppuVar9;
      ppuVar13[1] = puVar18;
      ppuVar13[2] = puVar15;
      ppuVar13[3] = puVar16;
      ppuVar9 = ppuVar9 + 4;
      ppuVar13 = ppuVar13 + 4;
    } while (ppuVar9 != ppuVar6 + 0x24);
    do {
      puVar15 = ppuVar6[1];
      puVar16 = ppuVar6[2];
      puVar18 = ppuVar6[3];
      *ppuVar14 = *ppuVar6;
      ppuVar14[1] = puVar15;
      ppuVar14[2] = puVar16;
      ppuVar14[3] = puVar18;
      ppuVar6 = ppuVar6 + 4;
      ppuVar14 = ppuVar14 + 4;
    } while (ppuVar6 != ppuVar7);
    do {
      puVar18 = ppuVar7[1];
      puVar15 = ppuVar7[2];
      puVar16 = ppuVar7[3];
      *ppuVar17 = *ppuVar7;
      ppuVar17[1] = puVar18;
      ppuVar17[2] = puVar15;
      ppuVar17[3] = puVar16;
      ppuVar7 = ppuVar7 + 4;
      ppuVar17 = ppuVar17 + 4;
    } while (ppuVar7 != ppuVar12);
  }
  iVar21 = *(int *)(param_3 + 0x28);
  iVar22 = 0;
  if (iVar21 != 0) {
    do {
      iVar23 = FUN_8002254c(iVar21,local_3c,iVar23,0);
      iVar21 = *(int *)(iVar21 + 0x9c);
    } while (iVar21 != 0);
    iVar22 = *(int *)(param_3 + 0x28);
  }
  for (; iVar22 != 0; iVar22 = *(int *)(iVar22 + 0x9c)) {
    iVar23 = FUN_8002254c(iVar22,local_3c,iVar23,1);
  }
  if (param_3[4] == '\x12') {
    iVar22 = *(int *)(*(int *)(*(int *)(param_3 + 0x28) + 0x9c) + 0x9c);
    while (iVar22 != 0) {
      iVar21 = *(int *)(iVar22 + 0x98);
      *(undefined4 *)(iVar22 + 0x98) = 0;
      iVar22 = iVar21;
    }
  }
  *param_3 = 1;
  param_3[1] = 1;
  param_3[2] = 1;
  param_3[3] = 0;
  *(undefined4 *)(param_3 + 0x830) = 0;
  *(undefined4 *)(param_3 + 0x1498) = 0;
  *(undefined4 *)(param_3 + 0x1494) = 0;
  *(undefined2 *)(param_3 + 0x1544) = 0x1000;
  param_3[0x154a] = 0;
  param_3[0x154b] = 0;
  *param_4 = param_3;
  bVar2 = param_3[4];
  if (bVar2 == 6) {
    uVar24 = (uint)(byte)param_3[6] << 5 | 6;
  }
  else {
    if (6 < bVar2) {
      if (bVar2 == 10) {
        iVar21 = FUN_80030704(local_3c,param_2,iVar23,param_4,(uint)(byte)param_3[6] << 5 | 10,
                              param_5,&param_6);
        (**(code **)(&DAT_80054a24 + local_2c * 0x10 + param_2 * 0xc))(param_4[1]);
        iVar22 = *(int *)(*(int *)(param_4[1] + 0x28) + 0x9c);
        while (iVar22 != 0) {
          iVar10 = *(int *)(iVar22 + 0x98);
          *(undefined4 *)(iVar22 + 0x98) = 0;
          iVar22 = iVar10;
        }
      }
      else {
        if (bVar2 != 0xe) {
          param_4[1] = 0;
          goto LAB_800310b4;
        }
        iVar21 = FUN_80030704(local_3c,param_2,iVar23,param_4,(uint)(byte)param_3[6] << 5 | 0xe,
                              param_5,&param_6);
        (**(code **)(&DAT_80054a34 + local_2c * 0x10 + param_2 * 0xc))(param_4[1]);
        iVar22 = *(int *)(*(int *)(param_4[1] + 0x28) + 0x9c);
        while (iVar22 != 0) {
          iVar10 = *(int *)(iVar22 + 0x98);
          *(undefined4 *)(iVar22 + 0x98) = 0;
          iVar22 = iVar10;
        }
      }
      iVar23 = iVar23 + iVar21;
      *(undefined1 *)param_4[1] = 1;
      goto LAB_800310b4;
    }
    if (bVar2 != 5) {
      param_4[1] = 0;
      goto LAB_800310b4;
    }
    uVar24 = (uint)(byte)param_3[6] << 5 | 0xc;
  }
  iVar22 = FUN_80030704(local_3c,param_2,iVar23,param_4,uVar24,param_5,&param_6);
  iVar23 = iVar23 + iVar22;
LAB_800310b4:
  iVar21 = param_6;
  iVar22 = *(int *)(*(int *)(param_3 + 0x28) + 0x9c);
  while (iVar22 != 0) {
    iVar10 = *(int *)(iVar22 + 0x98);
    *(undefined4 *)(iVar22 + 0x98) = 0;
    iVar22 = iVar10;
  }
  uVar24 = 0;
  if (DAT_8005e6a4 == 5) {
    uVar24 = (uint)(param_3[4] == '\x12');
  }
  else {
    cVar1 = param_3[4];
    if ((cVar1 == '\0') && (3 < (byte)param_3[6])) {
      uVar24 = 1;
    }
    else if (((cVar1 == '\x03') ||
             ((((cVar1 == '\x05' || (cVar1 == '\x04')) || (cVar1 == '\f')) ||
              ((cVar1 == '\v' || (cVar1 == '\n')))))) ||
            ((cVar1 == '\b' || (((cVar1 == '\t' || (cVar1 == '\x10')) || (cVar1 == '\x0e')))))) {
      uVar24 = 1;
    }
    else if ((cVar1 == '\a') || (cVar1 == '\x0f')) {
      uVar24 = 2;
    }
  }
  if (uVar24 == 0) {
    iVar22 = iVar23;
    if (param_2 == 0) {
      _DAT_80060e20 = 0;
      iVar23 = _DAT_80060e28;
    }
    else {
      _DAT_80060e28 = 0;
      iVar23 = _DAT_80060e28;
    }
  }
  else {
    param_6 = param_6 + 1;
    Archive_GetChild(param_5,iVar21,&local_40);
    uVar3 = *local_40 * uVar24;
    iVar21 = iVar23 + uVar3 * 0xb0;
    iVar22 = iVar21 + uVar3 * 0x20;
    uVar5 = FUN_80022170(local_40,iVar23);
    local_30 = (uint)(uVar24 < 2);
    for (iVar10 = iVar23; iVar10 != 0; iVar10 = *(int *)(iVar10 + 0x9c)) {
      uVar5 = FUN_80022290(iVar10,uVar5,1);
      iVar21 = FUN_80022578(iVar10,iVar21);
    }
    if (local_30 == 0) {
      if (uVar24 == 0) {
        trap(7);
      }
      iVar20 = iVar23 + (uVar3 / uVar24) * 0xb0;
      uVar5 = FUN_80022170(local_40,iVar20);
      for (iVar10 = iVar20; iVar10 != 0; iVar10 = *(int *)(iVar10 + 0x9c)) {
        uVar5 = FUN_80022290(iVar10,uVar5,1);
        iVar21 = FUN_80022578(iVar10,iVar21);
      }
      *(int *)(iVar23 + 0x9c) = iVar20;
    }
    iVar21 = iVar23;
    if (iVar23 != 0) {
      do {
        iVar22 = FUN_8002254c(iVar21,local_3c,iVar22,0);
        iVar21 = *(int *)(iVar21 + 0x9c);
        iVar10 = iVar23;
      } while (iVar21 != 0);
      for (; iVar10 != 0; iVar10 = *(int *)(iVar10 + 0x9c)) {
        iVar22 = FUN_8002254c(iVar10,local_3c,iVar22,1);
      }
    }
    if (param_2 == 0) {
      _DAT_80060e20 = iVar23;
      iVar23 = _DAT_80060e28;
    }
  }
  _DAT_80060e28 = iVar23;
  *(int *)(param_3 + 0x18) = iVar22;
  uVar5 = FUN_80022674(iVar22,local_38);
  *(undefined4 *)(param_3 + 0x1c) = uVar5;
  iVar22 = FUN_80022674(uVar5,local_34);
  (**(code **)(&DAT_800549fc + (local_2c * 4 + param_2 * 3) * 4 + (uint)(byte)param_3[4] * 4))
            (param_3);
  return iVar22 - (int)param_3;
}


