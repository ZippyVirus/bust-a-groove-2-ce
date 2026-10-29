/* GENERATED raw Ghidra output. Not editable build input. */

uint FUN_80091f04(uint param_1)

{
  uint uVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = (param_1 & 0xff) - 0x41 & 0xff;
  if (uVar1 < 0x1a) {
    return uVar1;
  }
  pbVar2 = &DAT_8009be84;
  iVar3 = 0;
  do {
    if ((uint)*pbVar2 == (param_1 & 0xff)) {
      return iVar3 + 0x1aU & 0xff;
    }
    iVar4 = iVar3 + 1;
    pbVar2 = &DAT_8009be85 + iVar3;
    iVar3 = iVar4;
  } while (iVar4 < 5);
  return 0;
}

