/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800952dc(void)

{
  char cVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  short sVar5;
  undefined2 uVar6;
  int iVar7;
  uint *puVar8;
  uint *puVar9;
  
  puVar2 = _DAT_80052e10;
  puVar8 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  cVar1 = (&DAT_80191ad6)[DAT_80191ab9];
  func_0x8004aecc(puVar8);
  uVar6 = DAT_8009c02e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(short *)(puVar2 + 4) = _DAT_80191abc + 8;
  *(short *)((int)puVar2 + 0x12) = _DAT_80191ac0 + 3;
  *(undefined1 *)(puVar2 + 5) = DAT_8009c026;
  *(char *)((int)puVar2 + 0x15) = DAT_8009c027;
  sVar5 = DAT_8009c02c;
  *(undefined2 *)(puVar2 + 6) = 0x1e;
  *(undefined2 *)((int)puVar2 + 0x1a) = 8;
  *(ushort *)((int)puVar2 + 0x16) = sVar5 + (ushort)(cVar1 == '\0') * 0x40;
  func_0x8004af6c(puVar2,1,1,uVar6);
  puVar4 = _DAT_8006ee88;
  *puVar8 = *puVar8 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar8 & 0xffffff;
  puVar3 = _DAT_80052e10;
  puVar9 = _DAT_80052e10 + 2;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar8 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar2 & 0xffffff;
  cVar1 = (&DAT_80191ad6)[DAT_80191ab9];
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar9);
  uVar6 = DAT_8009c02e;
  *(undefined1 *)(puVar3 + 3) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  *(short *)(puVar3 + 4) = _DAT_80191abc + 8;
  *(short *)((int)puVar3 + 0x12) = _DAT_80191ac0 + 0xe;
  *(undefined1 *)(puVar3 + 5) = DAT_8009c026;
  *(char *)((int)puVar3 + 0x15) = DAT_8009c027 + '\b';
  sVar5 = DAT_8009c02c;
  *(undefined2 *)(puVar3 + 6) = 0x29;
  *(undefined2 *)((int)puVar3 + 0x1a) = 8;
  *(ushort *)((int)puVar3 + 0x16) = sVar5 + (ushort)(cVar1 == '\x01') * 0x40;
  func_0x8004af6c(puVar3,1,1,uVar6);
  puVar2 = _DAT_8006ee88;
  *puVar9 = *puVar9 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar9 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar9 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar3 & 0xffffff;
  FUN_80096990(_DAT_80191abc,_DAT_80191ac0,_DAT_80191acc,_DAT_80191ad0,0x80,0x80,0x80,0);
  if ((((_DAT_8005fd62 & 0x40) != 0) || ((_DAT_8005fd6a & 0x40) != 0)) && (_DAT_80191be4 == 0)) {
    if (DAT_80191ab9 == '\x02') {
      DAT_8004f666 = DAT_80191ad8 == '\0';
      DAT_80191ab9 = '\0';
      _DAT_80191aec = 1;
    }
    else if (DAT_80191ad9 == '\0') {
      FUN_8009636c();
      DAT_8004f6d0 = 1;
    }
    else {
      DAT_80191ab9 = '\0';
      _DAT_80191aec = 1;
      DAT_8004f6d0 = 0;
    }
    func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
  }
  iVar7 = FUN_8009638c();
  if ((iVar7 != 0) && (DAT_80191ab9 != '\x02')) {
    _DAT_8005e7bc = 3;
    DAT_80191ab9 = '\0';
    _DAT_80191aec = 1;
  }
  FUN_80097888(DAT_80191ab9 + 1);
  FUN_80097920(DAT_80191ab9 + 1);
  return;
}

