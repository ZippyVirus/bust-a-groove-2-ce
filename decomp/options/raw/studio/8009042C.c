/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8009042c(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  func_0x8002d494(3,0x7f,0x7f);
  _DAT_8005e6cc = 0;
  func_0x8002d494(3,0x7f,0x7f);
  func_0x8002ca20();
  func_0x8001ed78(0x200,0xf0);
  FUN_8008ff38();
  func_0x8002d574(0x28,0x28);
  puVar3 = (undefined4 *)&DAT_801919f8;
  puVar2 = (undefined4 *)&DAT_8004f650;
  DAT_80191a7d = 0;
  DAT_80191a7e = 0;
  DAT_80191a90 = 0;
  _DAT_80191a98 = 0;
  _DAT_80191a92 = 0;
  _DAT_80191a9c = 0;
  do {
    uVar1 = puVar2[1];
    uVar4 = puVar2[2];
    uVar5 = puVar2[3];
    *puVar3 = *puVar2;
    puVar3[1] = uVar1;
    puVar3[2] = uVar4;
    puVar3[3] = uVar5;
    puVar2 = puVar2 + 4;
    puVar3 = puVar3 + 4;
  } while (puVar2 != (undefined4 *)&DAT_8004f6d0);
  *puVar3 = _DAT_8004f6d0;
  _DAT_8005e7b8 = 0;
  _DAT_8005e7bc = 0;
  _DAT_8005e7b4 = 0x1f;
  return;
}

