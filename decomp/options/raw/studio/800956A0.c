/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800956a0(void)

{
  bool bVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  short sVar5;
  undefined2 uVar6;
  uint *puVar7;
  uint *puVar8;
  
  puVar2 = _DAT_80052e10;
  puVar7 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  bVar1 = DAT_80191ada == '\0';
  func_0x8004aecc(puVar7);
  uVar6 = DAT_8009c02e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(short *)(puVar2 + 4) = _DAT_80191abc + 8;
  *(short *)((int)puVar2 + 0x12) = _DAT_80191ac0 + 3;
  *(undefined1 *)(puVar2 + 5) = DAT_8009c026;
  *(char *)((int)puVar2 + 0x15) = DAT_8009c027 + '\x10';
  sVar5 = DAT_8009c02c;
  *(undefined2 *)(puVar2 + 6) = 0x40;
  *(undefined2 *)((int)puVar2 + 0x1a) = 8;
  *(ushort *)((int)puVar2 + 0x16) = sVar5 + (ushort)bVar1 * 0x40;
  func_0x8004af6c(puVar2,1,1,uVar6);
  puVar4 = _DAT_8006ee88;
  *puVar7 = *puVar7 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar3 = _DAT_80052e10;
  puVar8 = _DAT_80052e10 + 2;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar7 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar7 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar2 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  bVar1 = DAT_80191ada == '\x01';
  func_0x8004aecc(puVar8);
  uVar6 = DAT_8009c02e;
  *(undefined1 *)(puVar3 + 3) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  *(short *)(puVar3 + 4) = _DAT_80191abc + 8;
  *(short *)((int)puVar3 + 0x12) = _DAT_80191ac0 + 0xe;
  *(undefined1 *)(puVar3 + 5) = DAT_8009c026;
  *(char *)((int)puVar3 + 0x15) = DAT_8009c027 + '\x18';
  sVar5 = DAT_8009c02c;
  *(undefined2 *)(puVar3 + 6) = 0x56;
  *(undefined2 *)((int)puVar3 + 0x1a) = 8;
  *(ushort *)((int)puVar3 + 0x16) = sVar5 + (ushort)bVar1 * 0x40;
  func_0x8004af6c(puVar3,1,1,uVar6);
  puVar2 = _DAT_8006ee88;
  *puVar8 = *puVar8 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar8 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar8 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar3 & 0xffffff;
  FUN_80096990(_DAT_80191abc,_DAT_80191ac0,_DAT_80191acc,_DAT_80191ad0,0x80,0x80,0x80,0);
  if (((_DAT_8005fd62 & 0x40) != 0) || ((_DAT_8005fd6a & 0x40) != 0)) {
    bVar1 = DAT_80191ada != '\0';
    if (bVar1) {
      func_0x8003f26c();
    }
    else {
      func_0x8003f25c();
    }
    DAT_8005e6b8 = !bVar1;
    DAT_80191ab9 = 0;
    _DAT_80191aec = 1;
    func_0x8002d230(0x201,0xffffffff,0xffffffff,0xffffffff);
  }
  FUN_80097888(5);
  FUN_80097920(5);
  return;
}

