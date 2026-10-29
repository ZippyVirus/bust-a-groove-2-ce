/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8009387c(void)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  uint *puVar4;
  uint *puVar5;
  short sVar6;
  int iVar7;
  ushort uVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  uint *puVar12;
  uint *puVar13;
  uint *puVar14;
  
  FUN_80095c6c(1);
  if (((((_DAT_8005fd62 & 0x10) != 0) || ((_DAT_8005fd6a & 0x10) != 0)) && (DAT_80191ab9 == '\0'))
     && (_DAT_80191be4 == 0)) {
    FUN_8009636c();
    func_0x8002cf88();
    func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
    if (DAT_80191b1b != '\0') {
      func_0x80035a80(0x1e);
      func_0x80035930(0xf);
      DAT_80191b1a = 1;
    }
  }
  iVar7 = FUN_8009638c();
  if (iVar7 != 0) {
    DAT_80191ab8 = 0;
    DAT_80191ad5 = 0;
  }
  FUN_800972b4(0xf0,99,DAT_8008a332 >> 2,0);
  if ((DAT_80191ad6 == '\x01') && (DAT_80191ab9 == '\0')) {
    FUN_80097054(0);
  }
  if (DAT_80191b58 == '\0') {
    func_0x80035be0(DAT_8008a350);
  }
  if ((((_DAT_8005fd62 & 0x40) == 0) && ((_DAT_8005fd6a & 0x40) == 0)) || (DAT_80191ad6 != '\0')) {
LAB_80093adc:
    if ((DAT_80191ab9 == '\0') && (_DAT_80191be4 == 0)) {
      FUN_80097538(1);
      FUN_800976e0(1);
    }
  }
  else if (DAT_80191ab9 == '\0') {
    if ((_DAT_80191aec == 0) && (_DAT_80191be4 == 0)) {
      DAT_80191ab9 = '\x01';
      _DAT_80191abc = 0xae;
      _DAT_80191ac0 = 0x3f;
      _DAT_80191acc = 0x56;
      _DAT_80191ad0 = 10;
      DAT_80191ad4 = 4;
      _DAT_80191af0 = 1;
      _DAT_80191af4 = 0;
      _DAT_80191af8 = 0x11;
      DAT_80191ada = DAT_8005e6b8 != '\x01';
      _DAT_80191afc = 2;
      func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
    }
    goto LAB_80093adc;
  }
  FUN_80095e90(1);
  uVar9 = 5;
  if (DAT_80191ad6 == '\0') {
    uVar9 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c3f4,(int)DAT_8009c3f8,uVar9,0,1,s_SOUND_8008f794);
  uVar9 = 5;
  if (DAT_80191ad6 == '\x01') {
    uVar9 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c3fc,(int)DAT_8009c400,uVar9,0,1,s_BGM_VOLUME_8008f79c
                 );
  uVar9 = 5;
  if (DAT_80191ad6 == '\x02') {
    uVar9 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c404,(int)DAT_8009c408,uVar9,0,1,s_BGM_TEST_8008f7a8);
  uVar9 = 5;
  if (DAT_80191ad6 == '\x03') {
    uVar9 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c40c,(int)DAT_8009c410,uVar9,0,1,s_SE_VOLUME_8008f7b4)
  ;
  uVar9 = 5;
  if (DAT_80191ad6 == '\x04') {
    uVar9 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c414,(int)DAT_8009c418,uVar9,0,1,s_SE_TEST_8008f7c0);
  puVar4 = _DAT_80052e10;
  puVar12 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar12);
  uVar2 = (&DAT_8009bf0e)[((char)(&DAT_8009c4f0)[(short)_DAT_80191b1c] + 0xc) * 0x18];
  *(undefined1 *)(puVar4 + 3) = 0x80;
  *(undefined1 *)((int)puVar4 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar4 + 0xe) = 0x80;
  iVar7 = (int)(short)_DAT_80191b1c;
  *(undefined2 *)(puVar4 + 4) = 0xe4;
  *(undefined2 *)((int)puVar4 + 0x12) = 0x77;
  *(undefined1 *)(puVar4 + 5) = (&DAT_8009bf06)[((char)(&DAT_8009c4f0)[iVar7] + 0xc) * 0x30];
  *(undefined1 *)((int)puVar4 + 0x15) =
       (&DAT_8009bf07)[((char)(&DAT_8009c4f0)[(short)_DAT_80191b1c] + 0xc) * 0x30];
  uVar3 = (&DAT_8009bf0c)[((char)(&DAT_8009c4f0)[(short)_DAT_80191b1c] + 0xc) * 0x18];
  *(undefined2 *)(puVar4 + 6) = 0xc0;
  *(undefined2 *)((int)puVar4 + 0x1a) = 0x14;
  *(undefined2 *)((int)puVar4 + 0x16) = uVar3;
  func_0x8004af6c(puVar4,1,1,uVar2);
  puVar5 = _DAT_8006ee88;
  *puVar12 = *puVar12 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)puVar12 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar12 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)puVar4 & 0xffffff;
  if ((DAT_80191ad6 == '\x02') && (DAT_80191ab9 == '\0')) {
    if ((((_DAT_8005fd62 & 0x40) != 0) || ((_DAT_8005fd6a & 0x40) != 0)) && (_DAT_80191be4 == 0)) {
      if (DAT_80191b58 == '\0') {
        func_0x80035a80(0x1e);
        DAT_80191b58 = '\x01';
      }
      DAT_80191b1a = 0;
      DAT_80191b1b = '\x01';
      func_0x80035930((int)(char)(&DAT_8009c4f0)[(short)_DAT_80191b1c]);
    }
    if (((_DAT_8005fd62 & 0x2000) == 0) && ((_DAT_8005fd6a & 0x2000) == 0)) {
      if (((_DAT_8005fd60 & 0x2000) == 0) && ((_DAT_8005fd68 & 0x2000) == 0)) {
        _DAT_80191b38 = 0;
      }
      else {
        _DAT_80191b38 = _DAT_80191b38 + 1;
        if ((0x14 < _DAT_80191b38) && ((_DAT_80191b18 & 7) == 0)) {
          uVar8 = _DAT_80191b1c + 1;
          if (((&DAT_8009c4f0)[(short)uVar8] == '\v') && (DAT_8004f668 == '\0')) {
            uVar8 = _DAT_80191b1c + 2;
          }
          _DAT_80191b1c = uVar8;
          if (((&DAT_8009c4f0)[(short)_DAT_80191b1c] == '\x06') && (DAT_8004f667 == '\0')) {
            _DAT_80191b1c = _DAT_80191b1c + 1;
          }
          iVar10 = (uint)_DAT_80191b1c << 0x10;
          iVar11 = iVar10 >> 0x10;
          iVar7 = iVar11 / 6 + (iVar10 >> 0x1f);
          goto LAB_800940a4;
        }
      }
    }
    else {
      uVar8 = _DAT_80191b1c + 1;
      if (((&DAT_8009c4f0)[(short)uVar8] == '\v') && (DAT_8004f668 == '\0')) {
        uVar8 = _DAT_80191b1c + 2;
      }
      _DAT_80191b1c = uVar8;
      if (((&DAT_8009c4f0)[(short)_DAT_80191b1c] == '\x06') && (DAT_8004f667 == '\0')) {
        _DAT_80191b1c = _DAT_80191b1c + 1;
      }
      iVar10 = (uint)_DAT_80191b1c << 0x10;
      iVar11 = iVar10 >> 0x10;
      iVar7 = iVar11 / 6 + (iVar10 >> 0x1f);
      _DAT_80191b38 = 0;
LAB_800940a4:
      _DAT_80191b1c = (short)iVar11 + ((short)(iVar7 >> 1) - (short)(iVar10 >> 0x1f)) * -0xc;
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    }
    if (((_DAT_8005fd62 & 0x8000) == 0) && ((_DAT_8005fd6a & 0x8000) == 0)) {
      if (((_DAT_8005fd60 & 0x8000) == 0) && ((_DAT_8005fd68 & 0x8000) == 0)) {
        _DAT_80191b3c = 0;
      }
      else {
        _DAT_80191b3c = _DAT_80191b3c + 1;
        if ((0x14 < _DAT_80191b3c) && ((_DAT_80191b18 & 7) == 0)) {
          _DAT_80191b1c = _DAT_80191b1c - 1;
          if ((int)((uint)_DAT_80191b1c << 0x10) < 0) {
            _DAT_80191b1c = 0xb;
          }
          iVar7 = (int)(short)_DAT_80191b1c;
          _DAT_80191b1c = (ushort)(iVar7 % 0xc);
          if (((&DAT_8009c4f0)[(iVar7 % 0xc) * 0x10000 >> 0x10] == '\v') && (DAT_8004f668 == '\0'))
          {
            _DAT_80191b1c = _DAT_80191b1c + -1;
          }
          cVar1 = DAT_8004f667;
          if ((&DAT_8009c4f0)[(short)_DAT_80191b1c] == '\x06') goto code_r0x800942f8;
          goto LAB_80094308;
        }
      }
    }
    else {
      _DAT_80191b1c = _DAT_80191b1c - 1;
      if ((int)((uint)_DAT_80191b1c << 0x10) < 0) {
        _DAT_80191b1c = 0xb;
      }
      iVar7 = (int)(short)_DAT_80191b1c;
      _DAT_80191b3c = 0;
      _DAT_80191b1c = (ushort)(iVar7 % 0xc);
      if (((&DAT_8009c4f0)[(iVar7 % 0xc) * 0x10000 >> 0x10] == '\x06') && (DAT_8004f667 == '\0')) {
        _DAT_80191b1c = _DAT_80191b1c + -1;
      }
      cVar1 = DAT_8004f668;
      if ((&DAT_8009c4f0)[(short)_DAT_80191b1c] == '\v') {
code_r0x800942f8:
        if (cVar1 == '\0') {
          _DAT_80191b1c = _DAT_80191b1c + -1;
        }
      }
LAB_80094308:
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    }
  }
  FUN_800972b4(0xf0,0x8f,_DAT_8006efa8 >> 7 & 0xff,1);
  if ((DAT_80191ad6 == '\x03') && (DAT_80191ab9 == '\0')) {
    FUN_80097054(1);
  }
  func_0x8001f970(0x80,0x80,0x80,0xe4,0xa8,10,0,1,(&PTR_s_BLOCK_8009c4e4)[(short)_DAT_80191b1e]);
  if ((DAT_80191ad6 != '\x04') || (DAT_80191ab9 != '\0')) goto LAB_80094680;
  if ((((_DAT_8005fd62 & 0x40) != 0) || ((_DAT_8005fd6a & 0x40) != 0)) && (_DAT_80191be4 == 0)) {
    func_0x8002d2dc((int)_DAT_80191b20);
    _DAT_80191b20 =
         func_0x8002d230(*(undefined2 *)(&DAT_8009c570 + (short)_DAT_80191b1e * 2),0xffffffff,
                         0xffffffff,0xffffffff);
  }
  if (((_DAT_8005fd62 & 0x2000) == 0) && ((_DAT_8005fd6a & 0x2000) == 0)) {
    if (((_DAT_8005fd60 & 0x2000) == 0) && ((_DAT_8005fd68 & 0x2000) == 0)) {
      _DAT_80191b40 = 0;
    }
    else {
      _DAT_80191b40 = _DAT_80191b40 + 1;
      if ((0x14 < _DAT_80191b40) && ((_DAT_80191b18 & 7) == 0)) {
        _DAT_80191b1e = _DAT_80191b1e + 1;
        if (2 < (short)_DAT_80191b1e) {
          _DAT_80191b1e = 0;
        }
        goto LAB_80094558;
      }
    }
  }
  else {
    _DAT_80191b1e = _DAT_80191b1e + 1;
    if (2 < (short)_DAT_80191b1e) {
      _DAT_80191b1e = 0;
    }
    _DAT_80191b40 = 0;
LAB_80094558:
    func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
  }
  if (((_DAT_8005fd62 & 0x8000) == 0) && ((_DAT_8005fd6a & 0x8000) == 0)) {
    if (((_DAT_8005fd60 & 0x8000) == 0) && ((_DAT_8005fd68 & 0x8000) == 0)) {
      _DAT_80191b44 = 0;
      goto LAB_80094680;
    }
    _DAT_80191b44 = _DAT_80191b44 + 1;
    if ((_DAT_80191b44 < 0x15) || ((_DAT_80191b18 & 7) != 0)) goto LAB_80094680;
    _DAT_80191b1e = _DAT_80191b1e - 1;
    if ((int)((uint)_DAT_80191b1e << 0x10) < 0) {
      _DAT_80191b1e = 2;
    }
  }
  else {
    _DAT_80191b1e = _DAT_80191b1e - 1;
    if ((int)((uint)_DAT_80191b1e << 0x10) < 0) {
      _DAT_80191b1e = 2;
    }
    _DAT_80191b44 = 0;
  }
  func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
LAB_80094680:
  FUN_800963d0();
  puVar4 = _DAT_80052e10;
  puVar13 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar13);
  uVar2 = DAT_8009bf3e;
  *(undefined1 *)(puVar4 + 3) = 0x80;
  *(undefined1 *)((int)puVar4 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar4 + 0xe) = 0x80;
  *(undefined2 *)(puVar4 + 4) = 0x166;
  *(undefined2 *)((int)puVar4 + 0x12) = 0xcd;
  *(undefined1 *)(puVar4 + 5) = DAT_8009bf36;
  *(char *)((int)puVar4 + 0x15) = DAT_8009bf37 + '\x1c';
  sVar6 = DAT_8009bf3c;
  *(undefined2 *)(puVar4 + 6) = 0x14;
  *(undefined2 *)((int)puVar4 + 0x1a) = 0xe;
  *(short *)((int)puVar4 + 0x16) = sVar6 + 0x80;
  func_0x8004af6c(puVar4,1,1,uVar2);
  puVar12 = _DAT_8006ee88;
  puVar5 = _DAT_80052e10;
  *puVar13 = *puVar13 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar14 = _DAT_80052e10 + 2;
  *puVar12 = *puVar12 & 0xff000000 | (uint)puVar13 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar13 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar12 = *puVar12 & 0xff000000 | (uint)puVar4 & 0xffffff;
  func_0x8004aecc(puVar14);
  uVar3 = DAT_8009c0ee;
  *(undefined1 *)(puVar5 + 3) = 0x80;
  *(undefined1 *)((int)puVar5 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar5 + 0xe) = 0x80;
  *(undefined2 *)(puVar5 + 4) = 0x17e;
  *(undefined2 *)((int)puVar5 + 0x12) = 0xd1;
  *(undefined1 *)(puVar5 + 5) = DAT_8009c0e6;
  *(undefined1 *)((int)puVar5 + 0x15) = DAT_8009c0e7;
  uVar2 = DAT_8009c0ec;
  *(undefined2 *)(puVar5 + 6) = 0x5c;
  *(undefined2 *)((int)puVar5 + 0x1a) = 8;
  *(undefined2 *)((int)puVar5 + 0x16) = uVar2;
  func_0x8004af6c(puVar5,1,1,uVar3);
  puVar4 = _DAT_8006ee88;
  *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar5 & 0xffffff;
  puVar4 = _DAT_80052e10;
  if (((DAT_80191ad6 == '\0') || (DAT_80191ad6 == '\x02')) || (DAT_80191ad6 == '\x04')) {
    puVar13 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar13);
    uVar2 = DAT_8009bf3e;
    *(undefined1 *)(puVar4 + 3) = 0x80;
    *(undefined1 *)((int)puVar4 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar4 + 0xe) = 0x80;
    *(undefined2 *)(puVar4 + 4) = 0x11a;
    *(undefined2 *)((int)puVar4 + 0x12) = 0xcd;
    *(undefined1 *)(puVar4 + 5) = DAT_8009bf36;
    *(char *)((int)puVar4 + 0x15) = DAT_8009bf37;
    sVar6 = DAT_8009bf3c;
    *(undefined2 *)(puVar4 + 6) = 0x14;
    *(undefined2 *)((int)puVar4 + 0x1a) = 0xe;
    *(short *)((int)puVar4 + 0x16) = sVar6;
    func_0x8004af6c(puVar4,1,1,uVar2);
    puVar12 = _DAT_8006ee88;
    puVar5 = _DAT_80052e10;
    *puVar13 = *puVar13 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
    puVar14 = _DAT_80052e10 + 2;
    *puVar12 = *puVar12 & 0xff000000 | (uint)puVar13 & 0xffffff;
    *puVar4 = *puVar4 & 0xff000000 | (uint)puVar13 & 0xffffff;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    *puVar12 = *puVar12 & 0xff000000 | (uint)puVar4 & 0xffffff;
    func_0x8004aecc(puVar14);
    uVar3 = DAT_8009bf6e;
    *(undefined1 *)(puVar5 + 3) = 0x80;
    *(undefined1 *)((int)puVar5 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar5 + 0xe) = 0x80;
    *(undefined2 *)(puVar5 + 4) = 0x132;
    *(undefined2 *)((int)puVar5 + 0x12) = 0xd1;
    *(undefined1 *)(puVar5 + 5) = DAT_8009bf66;
    *(undefined1 *)((int)puVar5 + 0x15) = DAT_8009bf67;
    uVar2 = DAT_8009bf6c;
    *(undefined2 *)(puVar5 + 6) = 0x2c;
    *(undefined2 *)((int)puVar5 + 0x1a) = 8;
    *(undefined2 *)((int)puVar5 + 0x16) = uVar2;
    func_0x8004af6c(puVar5,1,1,uVar3);
    puVar4 = _DAT_8006ee88;
    *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
    *puVar4 = *puVar4 & 0xff000000 | (uint)puVar14 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | (uint)puVar14 & 0xffffff;
    *puVar4 = *puVar4 & 0xff000000 | (uint)puVar5 & 0xffffff;
  }
  return;
}

