/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void FUN_80092564(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 local_28 [2];
  
  func_0x8002d494(3,0x7f,0x7f);
  func_0x8002ca20();
  do {
    func_0x8001f6c0(DAT_8009c3a8,0x8009e800);
    iVar1 = func_0x8001f86c(0x8009e800);
  } while (iVar1 == 0);
  func_0x8001f8cc(0x8009e800,0,local_28);
  DAT_80191b22 = func_0x8002cdf4(local_28[0],0);
  func_0x800302cc(&PTR_DAT_8009bef8,0x8009e800,1);
  func_0x800356f8();
  func_0x80035aa8(0);
  func_0x80035930(0xf);
  func_0x80035be0(0xf);
  func_0x80035760(0xf,0);
  func_0x8002d574(0x28,0x28);
  iVar1 = 0x13;
  puVar2 = &DAT_80191ae8;
  do {
    *puVar2 = 0;
    iVar1 = iVar1 + -1;
    puVar2 = puVar2 + -1;
  } while (-1 < iVar1);
  DAT_80191aa8 = 0;
  DAT_80191ab8 = 0;
  DAT_80191ab9 = 0;
  _DAT_80191b18 = 0;
  DAT_80191b1a = 1;
  DAT_80191b1b = 0;
  _DAT_80191b1c = 0;
  _DAT_80191b1e = 0;
  DAT_80191b58 = 0;
  _DAT_80191b20 = 0;
  _DAT_80191b28 = 0;
  _DAT_80191b2c = 0;
  _DAT_80191b30 = 0;
  _DAT_80191b34 = 0;
  _DAT_80191bec = 0xb4;
  _DAT_80191be4 = 0;
  _DAT_80191be8 = 1;
  _DAT_80191b5c = 1;
  _DAT_80191b50 = 2;
  DAT_80191ad8 = DAT_8004f666 == '\0';
  _DAT_80191b54 = 0;
  DAT_80191ada = DAT_8005e6b8 != '\x01';
  DAT_80191ad9 = DAT_8004f6d0 == '\0';
  puVar6 = (undefined4 *)&DAT_80191b60;
  puVar5 = (undefined4 *)&DAT_8004f650;
  _DAT_8005e7b4 = 0x15;
  _DAT_8005e7b8 = 0;
  _DAT_8005e7bc = 0;
  do {
    uVar3 = puVar5[1];
    uVar4 = puVar5[2];
    uVar7 = puVar5[3];
    *puVar6 = *puVar5;
    puVar6[1] = uVar3;
    puVar6[2] = uVar4;
    puVar6[3] = uVar7;
    puVar5 = puVar5 + 4;
    puVar6 = puVar6 + 4;
  } while (puVar5 != (undefined4 *)&DAT_8004f6d0);
  *puVar6 = _DAT_8004f6d0;
  return;
}

