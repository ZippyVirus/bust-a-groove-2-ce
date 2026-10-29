/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80097054(int param_1)

{
  if ((_DAT_8005fd62 & 0x8000) + (_DAT_8005fd6a & 0x8000) == 0) {
    if ((_DAT_8005fd60 & 0x8000) + (_DAT_8005fd68 & 0x8000) != 0) {
      _DAT_80191b48 = _DAT_80191b48 + 1;
      if ((0x14 < _DAT_80191b48) && ((_DAT_80191b18 & 3) == 0)) {
        if (param_1 == 0) {
          DAT_8008a332 = DAT_8008a332 - 4;
          if (0xfa < DAT_8008a332) {
            DAT_8008a332 = 0;
          }
        }
        else {
          _DAT_8006efa8 = _DAT_8006efa8 - 0x80;
          if ((int)((uint)_DAT_8006efa8 << 0x10) < 1) {
            _DAT_8006efa8 = 0;
          }
        }
      }
      goto LAB_800971a4;
    }
  }
  else if (param_1 == 0) {
    DAT_8008a332 = DAT_8008a332 - 4;
    if (0xfa < DAT_8008a332) {
      DAT_8008a332 = 0;
    }
  }
  else {
    _DAT_8006efa8 = _DAT_8006efa8 - 0x80;
    if ((int)((uint)_DAT_8006efa8 << 0x10) < 1) {
      _DAT_8006efa8 = 0;
    }
  }
  _DAT_80191b48 = 0;
LAB_800971a4:
  if ((_DAT_8005fd62 & 0x2000) + (_DAT_8005fd6a & 0x2000) == 0) {
    if ((_DAT_8005fd60 & 0x2000) + (_DAT_8005fd68 & 0x2000) != 0) {
      _DAT_80191b4c = _DAT_80191b4c + 1;
      if (_DAT_80191b4c < 0x15) {
        return;
      }
      if ((_DAT_80191b18 & 3) != 0) {
        return;
      }
      if (param_1 != 0) {
        if ((short)(_DAT_8006efa8 + 0x80) < 0x1001) {
          _DAT_8006efa8 = _DAT_8006efa8 + 0x80;
          return;
        }
        _DAT_8006efa8 = 0x1000;
        return;
      }
      if (-1 < (int)((uint)(byte)(DAT_8008a332 + 4) << 0x18)) {
        DAT_8008a332 = DAT_8008a332 + 4;
        return;
      }
      DAT_8008a332 = 0x7f;
      return;
    }
  }
  else if (param_1 == 0) {
    DAT_8008a332 = DAT_8008a332 + 4;
    if ((int)((uint)DAT_8008a332 << 0x18) < 0) {
      DAT_8008a332 = 0x7f;
    }
  }
  else {
    _DAT_8006efa8 = _DAT_8006efa8 + 0x80;
    if (0x1000 < (short)_DAT_8006efa8) {
      _DAT_8006efa8 = 0x1000;
    }
  }
  _DAT_80191b4c = 0;
  return;
}

