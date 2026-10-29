/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800976e0(int param_1)

{
  bool bVar1;
  char *pcVar2;
  
  if ((ushort)((_DAT_8005fd62 & 0x4000) + (_DAT_8005fd6a & 0x4000)) == 0) {
    if (((ushort)((_DAT_8005fd60 & 0x4000) + (_DAT_8005fd68 & 0x4000)) != 0) &&
       (bVar1 = _DAT_80191b28 * -10 + 0x14 <= _DAT_80191b30, _DAT_80191b30 = _DAT_80191b30 + 1,
       bVar1)) {
      pcVar2 = &DAT_80191ad5 + param_1;
      if ((int)*pcVar2 == (uint)(byte)(&DAT_8009c3ac)[param_1]) {
        *pcVar2 = '\0';
      }
      else {
        *pcVar2 = *pcVar2 + '\x01';
      }
      _DAT_80191b28 = 1;
      _DAT_80191b30 = 0;
      _DAT_80191b34 = 0;
      if (DAT_80191ab9 == '\0') {
        _DAT_80191b50 = 1;
        _DAT_80191b54 = 0;
      }
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    }
  }
  else {
    pcVar2 = &DAT_80191ad5 + param_1;
    if ((int)*pcVar2 == (uint)(byte)(&DAT_8009c3ac)[param_1]) {
      *pcVar2 = '\0';
    }
    else {
      *pcVar2 = *pcVar2 + '\x01';
    }
    _DAT_80191b28 = 0;
    _DAT_80191b30 = 0;
    _DAT_80191b34 = 0;
    if (DAT_80191ab9 == '\0') {
      _DAT_80191b50 = 1;
      _DAT_80191b54 = 0;
    }
    func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
  }
  return;
}

