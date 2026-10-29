/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80094ab4(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  short sVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  int iVar7;
  undefined4 uVar8;
  uint *puVar9;
  uint *puVar10;
  
  FUN_80095c6c(2);
  if (((((_DAT_8005fd62 & 0x10) != 0) || ((_DAT_8005fd6a & 0x10) != 0)) && (DAT_80191ab9 == '\0'))
     && (_DAT_80191be4 == 0)) {
    FUN_8009636c();
    func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
    _DAT_80191b5c = 0;
  }
  iVar7 = FUN_8009638c();
  if ((iVar7 != 0) && (DAT_80191ab9 == '\0')) {
    if (_DAT_80191b5c == 0) {
      DAT_80191ab8 = 0;
      DAT_80191ad5 = 0;
    }
    else if (DAT_80191ad7 == '\0') {
      _DAT_8005e7bc = 1;
    }
    else if (DAT_80191ad7 == '\x01') {
      _DAT_8005e7bc = 2;
    }
  }
  if ((((_DAT_8005fd62 & 0x40) != 0) || ((_DAT_8005fd6a & 0x40) != 0)) && (_DAT_80191be4 == 0)) {
    if (DAT_80191ad7 == 2) {
      if (_DAT_80191aec == 0) {
        if (DAT_80191ab9 != '\0') goto LAB_80094d18;
        DAT_80191ab9 = '\x01';
        _DAT_80191abc = 0xf2;
        _DAT_80191ac0 = 0x8f;
        _DAT_80191acc = 0x2a;
        _DAT_80191ad0 = 10;
        DAT_80191ad4 = 3;
        _DAT_80191af0 = 1;
        _DAT_80191af4 = 0;
        _DAT_80191af8 = 8;
        DAT_80191ad9 = DAT_8004f6d0 == '\0';
        _DAT_80191afc = (int)DAT_80191ad7;
        func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
      }
    }
    else {
      FUN_8009636c();
      func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
    }
  }
  if ((DAT_80191ab9 == '\0') && (_DAT_80191be4 == 0)) {
    FUN_80097538(2);
    FUN_800976e0(2);
  }
LAB_80094d18:
  FUN_80095e90(2);
  uVar8 = 5;
  if (DAT_80191ad7 == '\0') {
    uVar8 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c424,(int)DAT_8009c428,uVar8,0,1,s_SAVE_DATA_8008f7c8)
  ;
  uVar8 = 5;
  if (DAT_80191ad7 == '\x01') {
    uVar8 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c42c,(int)DAT_8009c430,uVar8,0,1,s_LOAD_DATA_8008f7d4)
  ;
  uVar8 = 5;
  if (DAT_80191ad7 == '\x02') {
    uVar8 = 6;
  }
  func_0x8001f970(0x80,0x80,0x80,(int)DAT_8009c434,(int)DAT_8009c438,uVar8,0,1,s_AUTO_SAVE_8008f7e0)
  ;
  FUN_800963d0();
  puVar1 = _DAT_80052e10;
  puVar9 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar9);
  uVar5 = DAT_8009bf3e;
  *(undefined2 *)(puVar1 + 4) = 0x166;
  *(undefined1 *)(puVar1 + 3) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xe) = 0x80;
  *(undefined2 *)((int)puVar1 + 0x12) = 0xcd;
  *(undefined1 *)(puVar1 + 5) = DAT_8009bf36;
  *(char *)((int)puVar1 + 0x15) = DAT_8009bf37 + '\x1c';
  sVar4 = DAT_8009bf3c;
  *(undefined2 *)(puVar1 + 6) = 0x14;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0xe;
  *(short *)((int)puVar1 + 0x16) = sVar4 + 0x80;
  func_0x8004af6c(puVar1,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  puVar2 = _DAT_80052e10;
  puVar10 = _DAT_80052e10 + 2;
  *puVar9 = *puVar9 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar9 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar9 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar10);
  uVar6 = DAT_8009c0ee;
  *(undefined2 *)(puVar2 + 4) = 0x17e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(undefined2 *)((int)puVar2 + 0x12) = 0xd1;
  *(undefined1 *)(puVar2 + 5) = DAT_8009c0e6;
  *(undefined1 *)((int)puVar2 + 0x15) = DAT_8009c0e7;
  uVar5 = DAT_8009c0ec;
  *(undefined2 *)(puVar2 + 6) = 0x5c;
  *(undefined2 *)((int)puVar2 + 0x1a) = 8;
  *(undefined2 *)((int)puVar2 + 0x16) = uVar5;
  func_0x8004af6c(puVar2,1,1,uVar6);
  puVar3 = _DAT_8006ee88;
  puVar1 = _DAT_80052e10;
  puVar9 = _DAT_80052e10 + 2;
  *puVar10 = *puVar10 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar10 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar10 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
  func_0x8004aecc(puVar9);
  uVar5 = DAT_8009bf3e;
  *(undefined1 *)(puVar1 + 3) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xe) = 0x80;
  *(undefined2 *)(puVar1 + 4) = 0x11a;
  *(undefined2 *)((int)puVar1 + 0x12) = 0xcd;
  *(undefined1 *)(puVar1 + 5) = DAT_8009bf36;
  *(char *)((int)puVar1 + 0x15) = DAT_8009bf37;
  sVar4 = DAT_8009bf3c;
  *(undefined2 *)(puVar1 + 6) = 0x14;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0xe;
  *(short *)((int)puVar1 + 0x16) = sVar4;
  func_0x8004af6c(puVar1,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  puVar2 = _DAT_80052e10;
  *puVar9 = *puVar9 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar10 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar9 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar9 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar10);
  uVar6 = DAT_8009bf6e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(undefined2 *)(puVar2 + 4) = 0x132;
  *(undefined2 *)((int)puVar2 + 0x12) = 0xd1;
  *(undefined1 *)(puVar2 + 5) = DAT_8009bf66;
  *(undefined1 *)((int)puVar2 + 0x15) = DAT_8009bf67;
  uVar5 = DAT_8009bf6c;
  *(undefined2 *)(puVar2 + 6) = 0x2c;
  *(undefined2 *)((int)puVar2 + 0x1a) = 8;
  *(undefined2 *)((int)puVar2 + 0x16) = uVar5;
  func_0x8004af6c(puVar2,1,1,uVar6);
  puVar1 = _DAT_8006ee88;
  *puVar10 = *puVar10 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar10 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar10 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar2 & 0xffffff;
  return;
}

