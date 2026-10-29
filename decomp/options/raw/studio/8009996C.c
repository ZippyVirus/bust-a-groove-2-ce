/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8009996c(void)

{
  bool bVar1;
  undefined2 uVar2;
  uint *puVar3;
  uint uVar4;
  short sVar5;
  undefined2 uVar6;
  undefined1 uVar7;
  short *psVar8;
  ushort uVar9;
  int iVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  uint *puVar14;
  uint *puVar15;
  uint *puVar16;
  uint *puVar17;
  short local_40 [2];
  short local_3c;
  short local_38;
  short local_34;
  short local_30;
  
  if (_DAT_80191c48 == 0) {
    uVar13 = _DAT_8005fd62 & 0x4000;
    uVar12 = _DAT_8005fd6a & 0x4000;
    uVar11 = _DAT_8005fd60 & 0x4000;
    uVar9 = _DAT_8005fd68 & 0x4000;
    if ((ushort)((_DAT_8005fd62 & 0x1000) + (_DAT_8005fd6a & 0x1000)) == 0) {
      if ((ushort)((_DAT_8005fd60 & 0x1000) + (_DAT_8005fd68 & 0x1000)) == 0) {
        _DAT_80191cc8 = 0;
      }
      else {
        _DAT_80191cc8 = _DAT_80191cc8 + 1;
        if ((0x14 < _DAT_80191cc8) && ((_DAT_8005e7b8 & 7) == 0)) {
          _DAT_8005e7bc = 0;
          iVar10 = _DAT_80191c40 + -1;
          if ((iVar10 == 1) && (_DAT_80191cc0 == 0)) {
            iVar10 = _DAT_80191c40 + -2;
          }
          _DAT_80191c40 = iVar10;
          if ((_DAT_80191c40 == 3) && (_DAT_80191c30 == 0)) {
            _DAT_80191c40 = 2;
          }
          if (_DAT_80191c40 < 0) {
            _DAT_80191c40 = 4;
          }
          func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
        }
      }
    }
    else {
      _DAT_8005e7bc = 0;
      iVar10 = _DAT_80191c40 + -1;
      if ((iVar10 == 1) && (_DAT_80191cc0 == 0)) {
        iVar10 = _DAT_80191c40 + -2;
      }
      _DAT_80191c40 = iVar10;
      if ((_DAT_80191c40 == 3) && (_DAT_80191c30 == 0)) {
        _DAT_80191c40 = 2;
      }
      if (_DAT_80191c40 < 0) {
        _DAT_80191c40 = 4;
      }
      _DAT_8005e7b8 = 0;
      _DAT_80191cc8 = 0;
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    }
    if ((ushort)(uVar13 + uVar12) == 0) {
      if ((ushort)(uVar11 + uVar9) == 0) {
        _DAT_80191ccc = 0;
      }
      else {
        _DAT_80191ccc = _DAT_80191ccc + 1;
        if ((0x14 < _DAT_80191ccc) && ((_DAT_8005e7b8 & 7) == 0)) {
          _DAT_8005e7bc = 0;
          iVar10 = _DAT_80191c40 + 1;
          if ((iVar10 == 1) && (_DAT_80191cc0 == 0)) {
            iVar10 = _DAT_80191c40 + 2;
          }
          _DAT_80191c40 = iVar10;
          if ((_DAT_80191c40 == 3) && (_DAT_80191c30 == 0)) {
            _DAT_80191c40 = 4;
          }
          if (4 < _DAT_80191c40) {
            _DAT_80191c40 = 0;
          }
          func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
        }
      }
    }
    else {
      _DAT_8005e7bc = 0;
      iVar10 = _DAT_80191c40 + 1;
      if ((iVar10 == 1) && (_DAT_80191cc0 == 0)) {
        iVar10 = _DAT_80191c40 + 2;
      }
      _DAT_80191c40 = iVar10;
      if ((_DAT_80191c40 == 3) && (_DAT_80191c30 == 0)) {
        _DAT_80191c40 = 4;
      }
      if (4 < _DAT_80191c40) {
        _DAT_80191c40 = 0;
      }
      _DAT_8005e7b8 = 0;
      _DAT_80191ccc = 0;
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    }
    if ((_DAT_80191c40 == 1) && (_DAT_80191cc0 == 0)) {
      _DAT_80191c40 = 0;
    }
    if ((_DAT_8005e7b4 == 7) && (_DAT_8008a350 == -1)) {
      _DAT_80191c34 = 4;
    }
    if ((_DAT_8005fd62 & 0x840) == 0) {
      if ((_DAT_8005fd6a & 0x840) == 0) {
        if (_DAT_80191c34 * 0x3c <= _DAT_8005e7bc) {
          _DAT_80191c48 = 1;
          _DAT_80191c4c = 0;
          func_0x80035a80(0x1e);
        }
        goto switchD_80099a78_default;
      }
      DAT_8005fbb8 = 1;
    }
    else {
      DAT_8005fbb8 = 0;
    }
    _DAT_80191c4c = 1;
    _DAT_80191c48 = 1;
    _DAT_80191cd8 = func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
    func_0x80035a80(0x1e);
  }
  else {
    _DAT_80191c44 = _DAT_80191c44 + 0x19;
    if (0xff < _DAT_80191c44) {
      _DAT_80191c44 = 0xff;
    }
    if (((0xfe < _DAT_80191c44) && (_DAT_8008a350 == -1)) &&
       (*(short *)(_DAT_80191cd8 * 8 + -0x7ff91118) == -1)) {
      func_0x8002ce88((int)_DAT_80191cd0);
      func_0x8002d574(0,0);
      func_0x8002c9cc();
      if (_DAT_80191c4c == 0) {
        _DAT_8005e7b8 = 0;
        _DAT_8005e7b4 = 0x21;
        DAT_80060cc4 = 0;
        _DAT_80060cc0 = 10;
      }
      else {
        switch(_DAT_80191c40) {
        case 0:
          func_0x8001fe24();
          _DAT_8005e7b4 = 0x21;
          DAT_80060cc4 = 2;
          _DAT_80060cc0 = 0xc;
          _DAT_8005e6a4 = 1;
          break;
        case 1:
          func_0x8001fef4();
          _DAT_8005e7b4 = 0x21;
          DAT_80060cc4 = 2;
          _DAT_80060cc0 = 0x10;
          _DAT_8005e6a4 = 2;
          break;
        case 2:
          func_0x8001fef4();
          _DAT_8005e7b4 = 0x21;
          DAT_80060cc4 = 2;
          _DAT_80060cc0 = 0xc;
          _DAT_8005e6a4 = 3;
          break;
        case 3:
          func_0x8001fef4();
          _DAT_8005e7b4 = 0x21;
          DAT_80060cc4 = 2;
          _DAT_80060cc0 = 0xc;
          _DAT_8005e6a4 = 4;
          break;
        case 4:
          _DAT_8005e7b4 = 0x14;
        }
      }
    }
  }
switchD_80099a78_default:
  puVar3 = _DAT_80052e10;
  puVar17 = _DAT_80052e10 + 6;
  _DAT_80052e10 = _DAT_80052e10 + 8;
  func_0x8004ae4c(puVar3);
  *(undefined1 *)(puVar3 + 1) = DAT_80191c44;
  *(undefined1 *)((int)puVar3 + 5) = DAT_80191c44;
  uVar7 = DAT_80191c44;
  *(undefined2 *)(puVar3 + 4) = 0;
  *(undefined2 *)(puVar3 + 2) = 0;
  *(undefined2 *)(puVar3 + 5) = 0x200;
  *(undefined2 *)(puVar3 + 3) = 0x200;
  *(undefined2 *)((int)puVar3 + 0xe) = 0;
  *(undefined2 *)((int)puVar3 + 10) = 0;
  *(undefined2 *)((int)puVar3 + 0x16) = 0xf0;
  *(undefined2 *)((int)puVar3 + 0x12) = 0xf0;
  *(undefined1 *)((int)puVar3 + 6) = uVar7;
  func_0x8004ad9c(puVar3,1);
  func_0x8004af6c(puVar17,1,1,0x40);
  puVar14 = _DAT_8006ee88;
  puVar15 = _DAT_80052e10;
  *puVar3 = *puVar3 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar16 = _DAT_80052e10 + 2;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar3 & 0xffffff;
  *puVar17 = *puVar17 & 0xff000000 | (uint)puVar3 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar17 & 0xffffff;
  func_0x8004aecc(puVar16);
  uVar6 = DAT_8009c73e;
  *(undefined1 *)(puVar15 + 3) = 0x80;
  *(undefined1 *)((int)puVar15 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar15 + 0xe) = 0x80;
  *(undefined2 *)(puVar15 + 4) = 0;
  *(undefined2 *)((int)puVar15 + 0x12) = 0;
  *(undefined1 *)(puVar15 + 5) = DAT_8009c736;
  *(undefined1 *)((int)puVar15 + 0x15) = DAT_8009c737;
  uVar2 = DAT_8009c73c;
  *(undefined2 *)(puVar15 + 6) = 0x6c;
  *(undefined2 *)((int)puVar15 + 0x1a) = 0xf0;
  *(undefined2 *)((int)puVar15 + 0x16) = uVar2;
  func_0x8004af6c(puVar15,1,1,uVar6);
  puVar3 = _DAT_8006ee88;
  *puVar16 = *puVar16 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar16 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar16 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar15 & 0xffffff;
  FUN_8009acb4(0x80,0x80,0x80,0x194,0,DAT_8009c736,DAT_8009c737,DAT_8009c73c,0x6c,0xf0,DAT_8009c73e,
               0,puVar3);
  puVar3 = _DAT_80052e10;
  if (_DAT_80191cd4 == 10) {
    puVar16 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar16);
    uVar6 = DAT_8009c67e;
    *(undefined1 *)(puVar3 + 3) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
    *(undefined2 *)(puVar3 + 4) = 0x69;
    *(undefined2 *)((int)puVar3 + 0x12) = 0x19;
    *(undefined1 *)(puVar3 + 5) = DAT_8009c676;
    *(undefined1 *)((int)puVar3 + 0x15) = DAT_8009c677;
    uVar2 = DAT_8009c67c;
    *(undefined2 *)(puVar3 + 6) = 0xb0;
    *(undefined2 *)((int)puVar3 + 0x1a) = 0x4a;
    *(undefined2 *)((int)puVar3 + 0x16) = uVar2;
    func_0x8004af6c(puVar3,1,1,uVar6);
    puVar14 = _DAT_8006ee88;
    *puVar16 = *puVar16 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
    puVar15 = _DAT_80052e10;
    puVar17 = _DAT_80052e10 + 2;
    *puVar14 = *puVar14 & 0xff000000 | (uint)puVar16 & 0xffffff;
    *puVar3 = *puVar3 & 0xff000000 | (uint)puVar16 & 0xffffff;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    *puVar14 = *puVar14 & 0xff000000 | (uint)puVar3 & 0xffffff;
    func_0x8004aecc(puVar17);
    uVar6 = DAT_8009c6ae;
    *(undefined1 *)(puVar15 + 3) = 0x80;
    *(undefined1 *)((int)puVar15 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar15 + 0xe) = 0x80;
    *(undefined2 *)(puVar15 + 4) = 0x119;
    *(undefined2 *)((int)puVar15 + 0x12) = 0x19;
    *(undefined1 *)(puVar15 + 5) = DAT_8009c6a6;
    *(undefined1 *)((int)puVar15 + 0x15) = DAT_8009c6a7;
    uVar2 = DAT_8009c6ac;
    *(undefined2 *)(puVar15 + 6) = 0x87;
    *(undefined2 *)((int)puVar15 + 0x1a) = 0x4a;
    *(undefined2 *)((int)puVar15 + 0x16) = uVar2;
    func_0x8004af6c(puVar15,1,1,uVar6);
    puVar3 = _DAT_8006ee88;
    *puVar17 = *puVar17 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
    *puVar3 = *puVar3 & 0xff000000 | (uint)puVar17 & 0xffffff;
    *puVar15 = *puVar15 & 0xff000000 | (uint)puVar17 & 0xffffff;
    *puVar3 = *puVar3 & 0xff000000 | (uint)puVar15 & 0xffffff;
  }
  else {
    FUN_8009ae4c(0x80,0x80,0x80,0x69,0x19,DAT_8009c676,DAT_8009c677,DAT_8009c67c,0xb0,0x4a,
                 0xb0 - ((int)((uint)*(ushort *)
                                      (((_DAT_8005e7b8 & 3) * 0x400 + 0x400) * 2 + -0x7ffb0800) <<
                              0x10) >> 0x1a),
                 (0x4a - ((int)*(short *)((_DAT_8005e7b8 & 3) * 0x800 + -0x7ffb0800) >>
                         (_DAT_80191cd4 & 0x1f))) * 0x10000 >> 0x10,DAT_8009c67e,0,2,_DAT_8006ee88);
    FUN_8009ae4c(0x80,0x80,0x80,0x119,0x19,DAT_8009c6a6,DAT_8009c6a7,DAT_8009c6ac,0x87,0x4a,
                 0x87 - ((int)((uint)*(ushort *)
                                      (((_DAT_8005e7b8 & 3) * 0x400 + 0x400) * 2 + -0x7ffb0800) <<
                              0x10) >> 0x1a),
                 (0x4a - ((int)*(short *)((_DAT_8005e7b8 & 3) * 0x800 + -0x7ffb0800) >>
                         (_DAT_80191cd4 & 0x1f))) * 0x10000 >> 0x10,DAT_8009c6ae,0,3,_DAT_8006ee88);
  }
  puVar3 = _DAT_80052e10;
  iVar10 = 0;
  psVar8 = local_40;
  do {
    if (_DAT_80191c40 == iVar10) {
      psVar8[0] = 0;
      psVar8[1] = 0;
    }
    else {
      psVar8[0] = 1;
      psVar8[1] = 0;
    }
    iVar10 = iVar10 + 1;
    psVar8 = psVar8 + 2;
  } while (iVar10 < 5);
  puVar14 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar14);
  uVar2 = DAT_8009c64e;
  *(undefined1 *)(puVar3 + 3) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  uVar6 = _DAT_80191ce0;
  *(undefined2 *)((int)puVar3 + 0x12) = 0x68;
  *(undefined2 *)(puVar3 + 4) = uVar6;
  *(undefined1 *)(puVar3 + 5) = DAT_8009c646;
  *(char *)((int)puVar3 + 0x15) = DAT_8009c647;
  sVar5 = DAT_8009c64c;
  *(undefined2 *)(puVar3 + 6) = 0xba;
  *(undefined2 *)((int)puVar3 + 0x1a) = 0x18;
  *(short *)((int)puVar3 + 0x16) = sVar5 + local_40[0] * 0x40;
  func_0x8004af6c(puVar3,1,1,uVar2);
  puVar15 = _DAT_8006ee88;
  *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar14 & 0xffffff;
  iVar10 = _DAT_80191cc0;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar3 & 0xffffff;
  puVar3 = _DAT_80052e10;
  if (iVar10 == 0) {
    puVar15 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar15);
    uVar2 = DAT_8009c64e;
    *(undefined1 *)(puVar3 + 3) = 0x40;
    *(undefined1 *)((int)puVar3 + 0xd) = 0x40;
    *(undefined1 *)((int)puVar3 + 0xe) = 0x40;
  }
  else {
    puVar15 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar15);
    uVar2 = DAT_8009c64e;
    *(undefined1 *)(puVar3 + 3) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  }
  uVar6 = _DAT_80191ce2;
  puVar14 = puVar3 + 2;
  *(undefined2 *)((int)puVar3 + 0x12) = 0x7e;
  *(undefined2 *)(puVar3 + 4) = uVar6;
  *(undefined1 *)(puVar3 + 5) = DAT_8009c646;
  *(char *)((int)puVar3 + 0x15) = DAT_8009c647 + '\x18';
  sVar5 = DAT_8009c64c;
  *(undefined2 *)(puVar3 + 6) = 0xba;
  *(undefined2 *)((int)puVar3 + 0x1a) = 0x18;
  *(short *)((int)puVar3 + 0x16) = sVar5 + local_3c * 0x40;
  func_0x8004af6c(puVar3,1,1,uVar2);
  puVar15 = _DAT_8006ee88;
  *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar3 & 0xffffff;
  puVar3 = _DAT_80052e10;
  puVar14 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar14);
  uVar2 = DAT_8009c64e;
  *(undefined1 *)(puVar3 + 3) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  uVar6 = _DAT_80191ce4;
  *(undefined2 *)((int)puVar3 + 0x12) = 0x94;
  *(undefined2 *)(puVar3 + 4) = uVar6;
  *(undefined1 *)(puVar3 + 5) = DAT_8009c646;
  *(char *)((int)puVar3 + 0x15) = DAT_8009c647 + '0';
  sVar5 = DAT_8009c64c;
  *(undefined2 *)(puVar3 + 6) = 0x79;
  *(undefined2 *)((int)puVar3 + 0x1a) = 0x18;
  *(short *)((int)puVar3 + 0x16) = sVar5 + local_38 * 0x40;
  func_0x8004af6c(puVar3,1,1,uVar2);
  puVar15 = _DAT_8006ee88;
  *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar14 & 0xffffff;
  bVar1 = _DAT_80191c30 == 0;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar3 & 0xffffff;
  puVar3 = _DAT_80052e10;
  if (bVar1) {
    puVar15 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar15);
    uVar2 = DAT_8009c64e;
    *(undefined1 *)(puVar3 + 3) = 0x40;
    *(undefined1 *)((int)puVar3 + 0xd) = 0x40;
    *(undefined1 *)((int)puVar3 + 0xe) = 0x40;
  }
  else {
    puVar15 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar15);
    uVar2 = DAT_8009c64e;
    *(undefined1 *)(puVar3 + 3) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  }
  uVar6 = _DAT_80191ce6;
  puVar14 = puVar3 + 2;
  *(undefined2 *)((int)puVar3 + 0x12) = 0xa7;
  *(undefined2 *)(puVar3 + 4) = uVar6;
  *(undefined1 *)(puVar3 + 5) = DAT_8009c646;
  *(char *)((int)puVar3 + 0x15) = DAT_8009c647 + 'H';
  sVar5 = DAT_8009c64c;
  *(undefined2 *)(puVar3 + 6) = 0x94;
  *(undefined2 *)((int)puVar3 + 0x1a) = 0x18;
  *(short *)((int)puVar3 + 0x16) = sVar5 + local_34 * 0x40;
  func_0x8004af6c(puVar3,1,1,uVar2);
  puVar15 = _DAT_8006ee88;
  *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar3 & 0xffffff;
  puVar3 = _DAT_80052e10;
  puVar16 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar16);
  uVar2 = DAT_8009c64e;
  *(undefined1 *)(puVar3 + 3) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  uVar6 = _DAT_80191ce8;
  *(undefined2 *)((int)puVar3 + 0x12) = 0xbb;
  *(undefined2 *)(puVar3 + 4) = uVar6;
  *(undefined1 *)(puVar3 + 5) = DAT_8009c646;
  *(char *)((int)puVar3 + 0x15) = DAT_8009c647 + '`';
  sVar5 = DAT_8009c64c;
  *(undefined2 *)(puVar3 + 6) = 0x65;
  *(undefined2 *)((int)puVar3 + 0x1a) = 0x18;
  *(short *)((int)puVar3 + 0x16) = sVar5 + local_30 * 0x40;
  func_0x8004af6c(puVar3,1,1,uVar2);
  puVar14 = _DAT_8006ee88;
  *puVar16 = *puVar16 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar15 = _DAT_80052e10;
  puVar17 = _DAT_80052e10 + 2;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar16 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar16 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar3 & 0xffffff;
  func_0x8004aecc(puVar17);
  uVar6 = DAT_8009c70e;
  *(undefined1 *)(puVar15 + 3) = 0x80;
  *(undefined1 *)((int)puVar15 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar15 + 0xe) = 0x80;
  *(undefined2 *)(puVar15 + 4) = 0x80;
  *(undefined2 *)((int)puVar15 + 0x12) = 0xd8;
  *(undefined1 *)(puVar15 + 5) = DAT_8009c706;
  *(undefined1 *)((int)puVar15 + 0x15) = DAT_8009c707;
  uVar2 = DAT_8009c70c;
  *(undefined2 *)(puVar15 + 6) = 0x100;
  *(undefined2 *)((int)puVar15 + 0x1a) = 0xc;
  *(undefined2 *)((int)puVar15 + 0x16) = uVar2;
  func_0x8004af6c(puVar15,1,1,uVar6);
  puVar14 = _DAT_8006ee88;
  *puVar17 = *puVar17 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar3 = _DAT_80052e10;
  _DAT_80052e10 = _DAT_80052e10 + 6;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar17 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar17 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar15 & 0xffffff;
  func_0x8004ae4c(puVar3);
  *(undefined1 *)(puVar3 + 1) = 0xa8;
  *(undefined1 *)((int)puVar3 + 6) = 0xe8;
  *(undefined1 *)((int)puVar3 + 5) = 0xd0;
  *(undefined2 *)(puVar3 + 5) = 0x200;
  *(undefined2 *)(puVar3 + 3) = 0x200;
  *(undefined2 *)(puVar3 + 4) = 0;
  *(undefined2 *)(puVar3 + 2) = 0;
  *(undefined2 *)((int)puVar3 + 0xe) = 0xd6;
  *(undefined2 *)((int)puVar3 + 10) = 0xd6;
  *(undefined2 *)((int)puVar3 + 0x16) = 0xe2;
  *(undefined2 *)((int)puVar3 + 0x12) = 0xe2;
  func_0x8004ad9c(puVar3,0);
  puVar15 = _DAT_8006ee88;
  uVar4 = _DAT_8005e7b8;
  iVar10 = (int)_DAT_8005e7b8 / 3;
  *puVar3 = *puVar3 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar3 & 0xffffff;
  if ((uVar4 == iVar10 * 3) && (_DAT_80191cd4 = _DAT_80191cd4 + 1, 10 < (int)_DAT_80191cd4)) {
    _DAT_80191cd4 = 10;
  }
  return;
}

