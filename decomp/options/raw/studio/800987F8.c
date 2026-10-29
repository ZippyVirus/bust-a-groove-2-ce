/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800987f8(void)

{
  int iVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined4 local_30 [2];
  
  _DAT_8005e6cc = 0;
  func_0x8002d494(3,0x7f,0x7f);
  func_0x8002ca20();
  func_0x8001ed78(0x200,0xf0);
  do {
    func_0x8001f6c0(DAT_8009c788,0x8009e800);
    iVar1 = func_0x8001f86c(0x8009e800);
  } while (iVar1 == 0);
  func_0x8001f8cc(0x8009e800,0,local_30);
  uVar5 = 0xc;
  _DAT_80191cd0 = func_0x8002cdf4(local_30[0],0);
  func_0x800302cc(&PTR_DAT_8009c638,0x8009e800,1);
  func_0x800356f8();
  _DAT_80191c34 = 0x16;
  if (_DAT_8005e7b4 == 8) {
    uVar5 = 0x1e;
    _DAT_80191c34 = 0xe;
  }
  func_0x80035930(uVar5);
  func_0x80035be0(uVar5);
  func_0x80035760(uVar5,0);
  func_0x8002d574(0x28,0x28);
  _DAT_80191c30 = 0;
  iVar1 = 0;
  do {
    pbVar2 = (byte *)(iVar1 + -0x7ffb0991);
    iVar1 = iVar1 + 1;
    _DAT_80191c30 = _DAT_80191c30 + (uint)*pbVar2;
  } while (iVar1 < 0xe);
  puVar4 = (undefined4 *)&DAT_80191c90;
  puVar3 = (undefined4 *)&DAT_80191c60;
  iVar1 = 9;
  _DAT_80191c38 = 0;
  _DAT_8005e7bc = 0;
  _DAT_80191c40 = 0;
  _DAT_80191c48 = 1;
  _DAT_80191c44 = 0xff;
  _DAT_80191c50 = 0;
  _DAT_80191cbc = 0x18;
  _DAT_80191cd4 = 8;
  _DAT_80191cc4 = 0;
  _DAT_8005e7b8 = 0;
  _DAT_80191c3c = 0;
  _DAT_80191c4c = 1;
  _DAT_80191cb8 = 0;
  _DAT_80191cc0 = 1;
  _DAT_80191cc8 = 0;
  _DAT_80191ccc = 0;
  _DAT_8005e7b4 = _DAT_8005e7b4 + 1;
  do {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
    *puVar3 = 0;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 1;
  } while (-1 < iVar1);
  _DAT_80191ce0 = 0xa3;
  _DAT_80191ce2 = 0xa3;
  _DAT_80191ce4 = 0xc4;
  _DAT_80191ce6 = 0xb6;
  _DAT_80191ce8 = 0xce;
  return;
}

