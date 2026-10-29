
int FUN_80023e3c(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 1;
  do {
    iVar2 = FUN_800239cc(param_1);
    if (iVar2 == 0) {
      return 0;
    }
    bVar1 = iVar3 < 6;
    iVar3 = iVar3 + 1;
  } while (bVar1);
  return iVar2;
}


