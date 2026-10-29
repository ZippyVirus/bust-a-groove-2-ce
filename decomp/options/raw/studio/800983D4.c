/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800983d4(void)

{
  int iVar1;
  
  if (_DAT_8008b6bc != 0) {
    func_0x80041d9c();
    _DAT_8008b6bc = 0;
  }
  func_0x80048234(&DAT_80191c24,_DAT_80191c0c);
  if (_DAT_80191bfc != 0) {
    iVar1 = ((int)*(short *)(&DAT_80191c14 + _DAT_80191c20 * 8) % 0x18) * 0x10000 >> 0x10;
    if (iVar1 != 0) {
      _DAT_80191bfc = 0;
      _DAT_80191c24 = _DAT_80191c24 + (short)((iVar1 * 3) / 2);
      goto LAB_800984bc;
    }
  }
  _DAT_80191c24 = _DAT_80191c24 + 0x18;
LAB_800984bc:
  if ((int)_DAT_80191c24 <
      (int)*(short *)(&DAT_80191c10 + _DAT_80191c20 * 8) +
      (int)*(short *)(&DAT_80191c14 + _DAT_80191c20 * 8)) {
    iVar1 = _DAT_80191c2a + -1;
    if (iVar1 < 0) {
      iVar1 = _DAT_80191c2a + 0xe;
    }
    FUN_8009b258(_DAT_80191c0c,((iVar1 >> 4) + 1) * ((_DAT_80191c28 + -1) / 0x18 + 1) * 0xc0);
  }
  else {
    _DAT_80191c20 = (uint)(_DAT_80191c20 == 0);
    _DAT_80191c2c = 1;
    _DAT_80191c24 = *(short *)(&DAT_80191c10 + _DAT_80191c20 * 8);
    _DAT_80191c26 = *(undefined2 *)(&DAT_80191c12 + _DAT_80191c20 * 8);
    _DAT_80191bfc = 1;
  }
  return;
}

