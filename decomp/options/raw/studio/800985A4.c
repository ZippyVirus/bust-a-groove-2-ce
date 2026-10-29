/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_800985a4(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0x800000;
  do {
    iVar2 = FUN_8009862c(param_1);
    uVar1 = _DAT_80191bf4;
    if (iVar2 != 0) {
      uVar3 = (uint)(*(int *)(param_1 + 8) == 0);
      *(uint *)(param_1 + 8) = uVar3;
      FUN_8009b744(iVar2,*(undefined4 *)(param_1 + uVar3 * 4),uVar1);
      func_0x80041bcc(iVar2);
      return 0;
    }
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return 0xffffffff;
}

