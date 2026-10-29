
uint MemCard_ProbeRetry(undefined4 param_1)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = 1;
  do {
    uVar2 = MemCard_Probe(param_1);
    if (uVar2 < 3) {
      return uVar2;
    }
    bVar1 = iVar3 < 6;
    iVar3 = iVar3 + 1;
  } while (bVar1);
  return uVar2;
}


