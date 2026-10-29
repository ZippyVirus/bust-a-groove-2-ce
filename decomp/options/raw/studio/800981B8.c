/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800981b8(void)

{
  bool bVar1;
  int iVar2;
  
  if (_DAT_8005e6a0 != 0) {
    bVar1 = _DAT_80191c20 == 0;
    func_0x800487b8((uint)bVar1 * 0x14 + -0x7ffa1878);
    func_0x800485ec((uint)bVar1 * 0x5c + -0x7ffa1930);
    FUN_8009b1dc(*(undefined4 *)(&DAT_80191c00 + _DAT_80191c08 * 4),1);
    iVar2 = _DAT_80191c2a + -1;
    if (iVar2 < 0) {
      iVar2 = _DAT_80191c2a + 0xe;
    }
    FUN_8009b258(_DAT_80191c0c,((iVar2 >> 4) + 1) * ((_DAT_80191c28 + -1) / 0x18 + 1) * 0xc0);
    FUN_800985a4(&DAT_80191c00);
    FUN_80098764(&DAT_80191c00,0);
    if (_DAT_80191bf8 == 1) {
      FUN_800982ec();
    }
  }
  return;
}

