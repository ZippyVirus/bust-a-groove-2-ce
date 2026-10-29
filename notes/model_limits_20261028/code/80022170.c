
int * FUN_80022170(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  
  iVar1 = *param_1;
  param_1 = param_1 + 1;
  if (0 < iVar1) {
    piVar6 = (int *)(param_2 + 0x90);
    iVar3 = param_2;
    iVar4 = param_2;
    iVar5 = param_2;
    do {
      if (*param_1 < 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = param_2 + *param_1 * 0xb0;
      }
      *piVar6 = iVar2;
      if (param_1[1] < 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = param_2 + param_1[1] * 0xb0;
      }
      *(int *)(iVar3 + 0x94) = iVar2;
      if (param_1[2] < 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = param_2 + param_1[2] * 0xb0;
      }
      *(int *)(iVar4 + 0x98) = iVar2;
      if (param_1[3] < 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = param_2 + param_1[3] * 0xb0;
      }
      *(int *)(iVar5 + 0x9c) = iVar2;
      param_1 = param_1 + 4;
      iVar5 = iVar5 + 0xb0;
      iVar4 = iVar4 + 0xb0;
      iVar3 = iVar3 + 0xb0;
      iVar1 = iVar1 + -1;
      piVar6 = piVar6 + 0x2c;
    } while (iVar1 != 0);
  }
  return param_1;
}


