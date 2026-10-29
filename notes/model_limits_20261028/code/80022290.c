
undefined4 * FUN_80022290(undefined4 *param_1,undefined4 *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  if (param_1 == (undefined4 *)0x0) {
    return param_2;
  }
  uVar5 = *param_2;
  param_1[0x28] = uVar5;
  switch(uVar5) {
  case 0:
    param_1[0x23] = 0;
    param_2 = param_2 + 1;
    break;
  case 1:
    param_1[0x23] = param_2;
    param_2[0x3b] = param_3;
    goto LAB_80022334;
  case 2:
    piVar1 = param_2 + 1;
    param_2 = param_2 + 2;
    param_1[0x23] = param_1 + *piVar1 * 0x2c;
    break;
  case 3:
  case 4:
    param_1[0x23] = param_2;
LAB_80022334:
    param_2 = (undefined4 *)FUN_80021e24(param_2);
    break;
  default:
    FUN_8004b64c(0x48,0x36f);
  }
  puVar4 = param_2;
  puVar2 = param_1;
  do {
    puVar6 = puVar2;
    puVar3 = puVar4;
    uVar5 = puVar3[1];
    uVar7 = puVar3[2];
    uVar8 = puVar3[3];
    *puVar6 = *puVar3;
    puVar6[1] = uVar5;
    puVar6[2] = uVar7;
    puVar6[3] = uVar8;
    puVar4 = puVar3 + 4;
    puVar2 = puVar6 + 4;
  } while (puVar4 != param_2 + 8);
  uVar5 = puVar3[5];
  puVar6[4] = *puVar4;
  puVar6[5] = uVar5;
  uVar5 = FUN_80022290(param_1[0x25],param_2 + 10,param_3);
  puVar4 = (undefined4 *)FUN_80022290(param_1[0x26],uVar5,param_3);
  return puVar4;
}


