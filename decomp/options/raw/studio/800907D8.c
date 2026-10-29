/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800907d8(short param_1,short param_2,short param_3,undefined2 param_4)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  undefined2 uVar4;
  short sVar5;
  uint *puVar6;
  uint *puVar7;
  uint *puVar8;
  
  puVar1 = _DAT_80052e10;
  puVar6 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar6);
  uVar4 = DAT_8009bdda;
  *(undefined1 *)(puVar1 + 3) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xe) = 0x80;
  *(short *)((int)puVar1 + 0x12) = param_2;
  *(undefined1 *)(puVar1 + 5) = 0;
  *(short *)(puVar1 + 4) = param_1;
  *(undefined1 *)((int)puVar1 + 0x15) = 0x78;
  sVar5 = DAT_8009bdd8;
  *(undefined2 *)(puVar1 + 6) = 0x7f;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0x15;
  *(short *)((int)puVar1 + 0x16) = sVar5 + 0x100;
  func_0x8004af6c(puVar1,1,1,uVar4);
  puVar3 = _DAT_8006ee74;
  puVar2 = _DAT_80052e10;
  *puVar6 = *puVar6 & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
  puVar7 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar6 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar6 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar7);
  uVar4 = DAT_8009bdda;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(short *)((int)puVar2 + 0x12) = param_2 + -1;
  *(undefined1 *)(puVar2 + 5) = 0;
  *(short *)(puVar2 + 4) = param_1 + 0x83;
  *(undefined1 *)((int)puVar2 + 0x15) = 0x8e;
  sVar5 = DAT_8009bdd8;
  *(undefined2 *)(puVar2 + 6) = 0xa5;
  *(undefined2 *)((int)puVar2 + 0x1a) = 0x1b;
  *(short *)((int)puVar2 + 0x16) = sVar5 + 0x100;
  func_0x8004af6c(puVar2,1,1,uVar4);
  puVar3 = _DAT_8006ee74;
  puVar1 = _DAT_80052e10;
  puVar8 = _DAT_80052e10 + 2;
  *puVar7 = *puVar7 & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar7 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar7 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
  func_0x8004aecc(puVar8);
  uVar4 = DAT_8009bd4a;
  *(undefined1 *)(puVar1 + 3) = 0x40;
  *(undefined1 *)((int)puVar1 + 0xd) = 0x40;
  *(undefined1 *)((int)puVar1 + 0xe) = 0x40;
  *(short *)(puVar1 + 4) = param_3;
  *(undefined2 *)((int)puVar1 + 0x12) = param_4;
  *(undefined1 *)(puVar1 + 5) = DAT_8009bd42;
  *(undefined1 *)((int)puVar1 + 0x15) = DAT_8009bd43;
  *(undefined2 *)((int)puVar1 + 0x16) = DAT_8009bd48;
  *(undefined2 *)(puVar1 + 6) = DAT_8009bd44;
  *(undefined2 *)((int)puVar1 + 0x1a) = DAT_8009bd46;
  func_0x8004af6c(puVar1,1,1,uVar4);
  puVar3 = _DAT_8006ee88;
  puVar2 = _DAT_80052e10;
  *puVar8 = *puVar8 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar6 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar8 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar8 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar6);
  uVar4 = DAT_8009bd7a;
  *(undefined1 *)(puVar2 + 3) = 0x40;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x40;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x40;
  *(short *)(puVar2 + 4) = param_3 + 0x100;
  *(undefined2 *)((int)puVar2 + 0x12) = param_4;
  *(undefined1 *)(puVar2 + 5) = DAT_8009bd72;
  *(undefined1 *)((int)puVar2 + 0x15) = DAT_8009bd73;
  *(undefined2 *)((int)puVar2 + 0x16) = DAT_8009bd78;
  *(undefined2 *)(puVar2 + 6) = DAT_8009bd74;
  *(undefined2 *)((int)puVar2 + 0x1a) = DAT_8009bd76;
  func_0x8004af6c(puVar2,1,1,uVar4);
  puVar1 = _DAT_8006ee88;
  *puVar6 = *puVar6 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar6 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar6 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar2 & 0xffffff;
  return;
}

