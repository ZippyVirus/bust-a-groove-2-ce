/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80090008(void)

{
  uint uVar1;
  
  func_0x8002cfcc();
  func_0x8002c7f0();
  if (((_DAT_8005fd62 & 0x800) != 0) || ((_DAT_8005fd6a & 0x800) != 0)) {
    DAT_80191a7d = '\x04';
  }
  switch(DAT_80191a7d) {
  case '\0':
    _DAT_80191a86 = 0x140;
    _DAT_80191a88 = 0;
    DAT_80191a7d = DAT_80191a7d + '\x01';
  case '\x01':
    FUN_80090528(0);
    break;
  case '\x02':
    FUN_80090be4(0);
    _DAT_80191a8c = 0x1e0;
    break;
  case '\x03':
    uVar1 = (uint)_DAT_80191a8c;
    _DAT_80191a8c = (ushort)(uVar1 - _DAT_8006ee8c);
    if ((int)((uVar1 - _DAT_8006ee8c) * 0x10000) < 1) {
      DAT_80191a7d = DAT_80191a7d + '\x01';
    }
    else {
      _DAT_80191a86 = 0;
      FUN_800907d8(0x6b,0x17,0,0);
      FUN_80090c40(99,0,0);
    }
    break;
  case '\x04':
    FUN_8008ffbc();
    _DAT_8005e7b8 = 0;
    _DAT_8005e7bc = 0;
    _DAT_8005e7c0 = 0;
    _DAT_8005e7b4 = 4;
  }
  return;
}

