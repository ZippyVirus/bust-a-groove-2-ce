/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_80096254(void)

{
  uint uVar1;
  
  if (_DAT_80191be4 != 0) {
    FUN_80097cec(0x78,0xb0,0xd0,0x2a,0x31,0x189,0x9a,2,1);
    uVar1 = _DAT_80191bec & 0xff;
    FUN_80097cec(uVar1,uVar1,uVar1,0x2a,0x31,0x189,0x9a,3,1);
    if (_DAT_80191be8 == 0) {
      _DAT_80191bec = _DAT_80191bec - 5;
      if ((int)_DAT_80191bec < 0xb4) {
        _DAT_80191bec = 0xb4;
        _DAT_80191be4 = 0;
      }
    }
    else {
      _DAT_80191bec = _DAT_80191bec + 5;
      if (0xff < (int)_DAT_80191bec) {
        _DAT_80191bec = 0xff;
        _DAT_80191be8 = 0;
      }
    }
  }
  return 1;
}

