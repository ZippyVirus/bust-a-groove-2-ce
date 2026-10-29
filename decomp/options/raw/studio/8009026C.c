/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8009026c(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  func_0x8002cfcc();
  func_0x8002c7f0();
  switch(DAT_80191a7d) {
  case '\0':
    _DAT_80191a8a = FUN_80091610();
    if (_DAT_80191a8a == -1) {
      DAT_80191a7d = 4;
      return;
    }
    _DAT_80191a86 = 0x140;
    _DAT_80191a88 = 0;
    DAT_80191a7d = DAT_80191a7d + '\x01';
  case '\x01':
    FUN_80090528(1);
    break;
  case '\x02':
    FUN_80090be4(1);
    break;
  case '\x03':
    FUN_8009150c();
    break;
  case '\x04':
    uVar1 = (uint)_DAT_80191a8c;
    _DAT_80191a8c = (ushort)(uVar1 - _DAT_8006ee8c);
    if ((int)((uVar1 - _DAT_8006ee8c) * 0x10000) < 1) {
      if (DAT_80191a90 == '\x02') {
        puVar2 = (undefined4 *)&DAT_8004f650;
        puVar3 = (undefined4 *)&DAT_801919f8;
        do {
          uVar4 = puVar3[1];
          uVar5 = puVar3[2];
          uVar6 = puVar3[3];
          *puVar2 = *puVar3;
          puVar2[1] = uVar4;
          puVar2[2] = uVar5;
          puVar2[3] = uVar6;
          puVar3 = puVar3 + 4;
          puVar2 = puVar2 + 4;
        } while (puVar3 != (undefined4 *)0x80191a78);
        *puVar2 = uRam80191a78;
      }
      FUN_8008ffbc();
      _DAT_8005e7b4 = 0x20;
      _DAT_8005e7b8 = 0;
      _DAT_80060a40 = 6;
    }
    else {
      _DAT_80191a86 = 0;
      FUN_800907d8(0x6b,0x17,0,0);
      FUN_80090c40(99,0,1);
    }
  }
  return;
}

