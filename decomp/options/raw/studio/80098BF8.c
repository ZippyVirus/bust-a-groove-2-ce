/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80098bf8(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined1 uVar6;
  uint *puVar7;
  uint *puVar8;
  
  puVar1 = _DAT_80052e10;
  puVar8 = _DAT_80052e10 + 6;
  _DAT_80052e10 = _DAT_80052e10 + 8;
  func_0x8004ae4c(puVar1);
  *(undefined1 *)(puVar1 + 1) = DAT_80191c44;
  *(undefined1 *)((int)puVar1 + 5) = DAT_80191c44;
  uVar6 = DAT_80191c44;
  *(undefined2 *)(puVar1 + 4) = 0;
  *(undefined2 *)(puVar1 + 2) = 0;
  *(undefined2 *)(puVar1 + 5) = 0x200;
  *(undefined2 *)(puVar1 + 3) = 0x200;
  *(undefined2 *)((int)puVar1 + 0xe) = 0;
  *(undefined2 *)((int)puVar1 + 10) = 0;
  *(undefined2 *)((int)puVar1 + 0x16) = 0xf0;
  *(undefined2 *)((int)puVar1 + 0x12) = 0xf0;
  *(undefined1 *)((int)puVar1 + 6) = uVar6;
  func_0x8004ad9c(puVar1,1);
  func_0x8004af6c(puVar8,1,1,0x40);
  puVar3 = _DAT_8006ee88;
  puVar2 = _DAT_80052e10;
  puVar7 = _DAT_80052e10 + 2;
  *puVar1 = *puVar1 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  *puVar8 = *puVar8 & 0xff000000 | (uint)puVar1 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar8 & 0xffffff;
  func_0x8004aecc(puVar7);
  uVar5 = DAT_8009c73e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(undefined2 *)(puVar2 + 4) = 0;
  *(undefined2 *)((int)puVar2 + 0x12) = 0;
  *(undefined1 *)(puVar2 + 5) = DAT_8009c736;
  *(undefined1 *)((int)puVar2 + 0x15) = DAT_8009c737;
  uVar4 = DAT_8009c73c;
  *(undefined2 *)(puVar2 + 6) = 0x6c;
  *(undefined2 *)((int)puVar2 + 0x1a) = 0xf0;
  *(undefined2 *)((int)puVar2 + 0x16) = uVar4;
  func_0x8004af6c(puVar2,1,1,uVar5);
  puVar1 = _DAT_8006ee88;
  *puVar7 = *puVar7 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar7 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar7 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar2 & 0xffffff;
  FUN_8009acb4(0x80,0x80,0x80,0x194,0,DAT_8009c736,DAT_8009c737,DAT_8009c73c,0x6c,0xf0,DAT_8009c73e,
               0,puVar1);
  _DAT_80191c44 = _DAT_80191c44 + -0x19;
  if (_DAT_80191c44 < 0) {
    _DAT_80191c90 = 0xffffff9c;
    _DAT_80191c94 = 0xe5;
    _DAT_80191c50 = 1;
    _DAT_80191c3c = _DAT_80191c3c + 1;
  }
  return;
}

