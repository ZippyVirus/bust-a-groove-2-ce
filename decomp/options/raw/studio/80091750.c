/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80091750(void)

{
  ushort uVar1;
  ushort uVar2;
  uint *puVar3;
  uint *puVar4;
  short sVar5;
  undefined2 uVar6;
  undefined1 uVar7;
  int iVar8;
  uint *puVar9;
  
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
    _DAT_80191a98 = 0;
    _DAT_80191a82 = _DAT_80191a82 + 1;
    func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
  }
  if ((uVar1 & 0x8000) == 0) {
    if (((uVar2 & 0x8000) != 0) && (_DAT_80191a9c = _DAT_80191a9c + 1, 10 < _DAT_80191a9c)) {
      _DAT_80191a82 = _DAT_80191a82 + -1;
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
      _DAT_80191a9c = 0;
    }
  }
  else {
    _DAT_80191a9c = 0;
    _DAT_80191a82 = _DAT_80191a82 + -1;
    func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
  }
  if (0x1e < _DAT_80191a82) {
    _DAT_80191a82 = 0;
  }
  if (_DAT_80191a82 < 0) {
    _DAT_80191a82 = 0x1e;
  }
  uVar7 = FUN_80091ed4(DAT_80191a82);
  uVar1 = *(ushort *)(&DAT_8005fd62 + DAT_8005fbb8 * 8);
  (&DAT_80191a30)[(int)(short)_DAT_80191a80 + _DAT_80191a8a * 0xc] = uVar7;
  if ((uVar1 & 0x40) != 0) {
    func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
    if (_DAT_80191a82 == 0x1e) {
      DAT_80191a90 = 1;
      (&DAT_80191a30)[(int)(short)_DAT_80191a80 + _DAT_80191a8a * 0xc] = 0x20;
      DAT_80191a7e = DAT_80191a7e + '\x02';
      return;
    }
    _DAT_80191a8e = 0;
    if (_DAT_80191a82 == 0x1d) {
      iVar8 = (int)_DAT_80191a8a;
      (&DAT_80191a30)[(int)(short)_DAT_80191a80 + iVar8 * 0xc] = 0x20;
      _DAT_80191a80 = _DAT_80191a80 - 1;
      if ((int)((uint)_DAT_80191a80 << 0x10) < 0) {
        _DAT_80191a80 = 0;
      }
      _DAT_80191a82 = FUN_80091f04((&DAT_80191a30)[(int)(short)_DAT_80191a80 + iVar8 * 0xc]);
      return;
    }
    _DAT_80191a80 = _DAT_80191a80 + 1;
    if (2 < (short)_DAT_80191a80) {
      _DAT_80191a82 = 0x1e;
      DAT_80191a7e = DAT_80191a7e + '\x01';
    }
  }
  if ((*(ushort *)(&DAT_8005fd62 + DAT_8005fbb8 * 8) & 0x10) != 0) {
    iVar8 = (int)_DAT_80191a8a;
    (&DAT_80191a30)[(int)(short)_DAT_80191a80 + iVar8 * 0xc] = 0x20;
    _DAT_80191a80 = _DAT_80191a80 - 1;
    if ((int)((uint)_DAT_80191a80 << 0x10) < 0) {
      _DAT_80191a80 = 0;
    }
    _DAT_80191a82 = FUN_80091f04((&DAT_80191a30)[(int)(short)_DAT_80191a80 + iVar8 * 0xc]);
  }
  puVar3 = _DAT_80052e10;
  if (_DAT_80191a8e < 0x1e) {
    puVar9 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar9);
    uVar6 = DAT_8009bdda;
    func_0x8004ad9c(puVar9,1);
    *(undefined1 *)(puVar3 + 3) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
    sVar5 = _DAT_80191a8a;
    uVar1 = _DAT_80191a80;
    *(undefined1 *)(puVar3 + 5) = 0xe0;
    *(undefined1 *)((int)puVar3 + 0x15) = 0x78;
    *(ushort *)(puVar3 + 4) = uVar1 * 0x1b + 0xab;
    *(short *)((int)puVar3 + 0x12) = sVar5 * 0x14 + 0x42;
    sVar5 = DAT_8009bdd8;
    *(undefined2 *)(puVar3 + 6) = 0x1c;
    *(undefined2 *)((int)puVar3 + 0x1a) = 0x10;
    *(short *)((int)puVar3 + 0x16) = sVar5 + 0x80;
    func_0x8004af6c(puVar3,1,1,uVar6);
    puVar4 = _DAT_8006ee74;
    *puVar9 = *puVar9 & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
    *puVar4 = *puVar4 & 0xff000000 | (uint)puVar9 & 0xffffff;
    *puVar3 = *puVar3 & 0xff000000 | (uint)puVar9 & 0xffffff;
    *puVar4 = *puVar4 & 0xff000000 | (uint)puVar3 & 0xffffff;
  }
  _DAT_80191a8e = _DAT_80191a8e + 1;
  if (0x3c < _DAT_80191a8e) {
    _DAT_80191a8e = 0;
  }
  return;
}

