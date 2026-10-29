/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_8009862c(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined4 local_20;
  int local_1c;
  
  iVar4 = 0x800000;
  do {
    iVar2 = func_0x80041cbc(&local_20,&local_1c);
    if (iVar2 == 0) {
      if (_DAT_80191bf0 <= *(uint *)(local_1c + 8)) {
        _DAT_80191bf8 = 1;
      }
      if ((DAT_8009c630 != *(ushort *)(local_1c + 0x10)) ||
         (DAT_8009c634 != *(ushort *)(local_1c + 0x12))) {
        local_28 = 0;
        local_26 = 0;
        local_24 = 0x1e0;
        local_22 = 0x1e0;
        func_0x8004810c(&local_28,0,0,0);
        DAT_8009c630 = (uint)*(ushort *)(local_1c + 0x10);
        DAT_8009c634 = (uint)*(ushort *)(local_1c + 0x12);
      }
      uVar1 = (undefined2)DAT_8009c634;
      uVar3 = (undefined2)((int)(DAT_8009c630 * 3) / 2);
      *(undefined2 *)(param_1 + 0x1c) = uVar3;
      *(undefined2 *)(param_1 + 0x14) = uVar3;
      *(undefined2 *)(param_1 + 0x1e) = uVar1;
      *(undefined2 *)(param_1 + 0x16) = uVar1;
      *(undefined2 *)(param_1 + 0x2a) = uVar1;
      return local_20;
    }
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return 0;
}

