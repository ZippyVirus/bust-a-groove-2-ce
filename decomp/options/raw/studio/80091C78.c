/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80091c78(undefined1 *param_1)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar1 = *(ushort *)(&DAT_8005fd62 + DAT_8005fbb8 * 8);
  uVar2 = *(ushort *)(&DAT_8005fd60 + DAT_8005fbb8 * 8);
  if ((uVar1 & 0x2000) == 0) {
    if (((uVar2 & 0x2000) != 0) && (_DAT_80191a98 = _DAT_80191a98 + 1, 10 < _DAT_80191a98)) {
      _DAT_80191a82 = _DAT_80191a82 + 1;
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
      _DAT_80191a98 = 0;
    }
  }
  else {
    _DAT_80191a82 = _DAT_80191a82 + 1;
    func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    _DAT_80191a98 = 0;
  }
  if ((uVar1 & 0x8000) == 0) {
    if (((uVar2 & 0x8000) != 0) && (_DAT_80191a9c = _DAT_80191a9c + 1, 10 < _DAT_80191a9c)) {
      _DAT_80191a82 = _DAT_80191a82 + -1;
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
      _DAT_80191a9c = 0;
    }
  }
  else {
    _DAT_80191a82 = _DAT_80191a82 + -1;
    func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    _DAT_80191a9c = 0;
  }
  if (0x1e < _DAT_80191a82) {
    _DAT_80191a82 = 0x1d;
  }
  if (_DAT_80191a82 < 0x1d) {
    _DAT_80191a82 = 0x1e;
  }
  uVar3 = 0x65;
  if (_DAT_80191a82 == 0x1d) {
    uVar3 = 0x61;
  }
  *param_1 = uVar3;
  if ((*(ushort *)(&DAT_8005fd62 + DAT_8005fbb8 * 8) & 0x40) != 0) {
    func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
    if (_DAT_80191a82 == 0x1e) {
      DAT_80191a90 = 1;
      DAT_80191a7e = DAT_80191a7e + '\x01';
    }
    else if (_DAT_80191a82 == 0x1d) {
      _DAT_80191a80 = 2;
      DAT_80191a7e = DAT_80191a7e + -1;
    }
  }
  return;
}

