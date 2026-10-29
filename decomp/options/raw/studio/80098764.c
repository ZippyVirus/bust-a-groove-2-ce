/* GENERATED raw Ghidra output. Not editable build input. */

void FUN_80098764(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 local_8;
  
  local_8 = 0x800000;
  if (*(int *)(param_1 + 0x2c) == 0) {
    do {
      local_8 = local_8 + -1;
      if (local_8 == 0) {
        *(undefined4 *)(param_1 + 0x2c) = 1;
        uVar1 = (uint)(*(int *)(param_1 + 0x20) == 0);
        *(uint *)(param_1 + 0x20) = uVar1;
        iVar2 = uVar1 * 8;
        *(undefined2 *)(param_1 + 0x24) = *(undefined2 *)(param_1 + 0x10 + iVar2);
        *(undefined2 *)(param_1 + 0x26) = *(undefined2 *)(param_1 + 0x12 + iVar2);
      }
    } while (*(int *)(param_1 + 0x2c) == 0);
  }
  *(undefined4 *)(param_1 + 0x2c) = 0;
  return;
}

