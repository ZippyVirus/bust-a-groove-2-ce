/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800972b4(short param_1,short param_2,uint param_3,ushort param_4)

{
  uint *puVar1;
  uint *puVar2;
  short sVar3;
  undefined2 uVar4;
  uint *puVar5;
  
  puVar1 = _DAT_80052e10;
  param_3 = param_3 & 0xff;
  puVar5 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar5);
  uVar4 = DAT_8009bfce;
  *(undefined1 *)(puVar1 + 3) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xe) = 0x80;
  *(short *)(puVar1 + 4) = param_1;
  *(short *)((int)puVar1 + 0x12) = param_2;
  *(char *)(puVar1 + 5) = DAT_8009bfc6;
  *(undefined1 *)((int)puVar1 + 0x15) = DAT_8009bfc7;
  sVar3 = DAT_8009bfcc;
  *(undefined2 *)(puVar1 + 6) = 0xb1;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0x10;
  *(ushort *)((int)puVar1 + 0x16) = sVar3 + (param_4 & 0xff) * 0x40;
  func_0x8004af6c(puVar1,1,1,uVar4);
  puVar2 = _DAT_8006ee88;
  *puVar5 = *puVar5 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar5 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar5 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
  if (param_3 != 0) {
    param_1 = param_1 + 0xc;
    do {
      puVar1 = _DAT_80052e10;
      puVar5 = _DAT_80052e10 + 2;
      _DAT_80052e10 = _DAT_80052e10 + 7;
      func_0x8004aecc(puVar5);
      uVar4 = DAT_8009bfce;
      *(undefined1 *)(puVar1 + 3) = 0x80;
      *(undefined1 *)((int)puVar1 + 0xd) = 0x80;
      *(undefined1 *)((int)puVar1 + 0xe) = 0x80;
      *(short *)(puVar1 + 4) = param_1;
      *(short *)((int)puVar1 + 0x12) = param_2 + 3;
      *(char *)(puVar1 + 5) = DAT_8009bfc6 + -0x4c;
      *(undefined1 *)((int)puVar1 + 0x15) = DAT_8009bfc7;
      sVar3 = DAT_8009bfcc;
      *(undefined2 *)(puVar1 + 6) = 4;
      *(undefined2 *)((int)puVar1 + 0x1a) = 10;
      *(ushort *)((int)puVar1 + 0x16) = sVar3 + (param_4 & 0xff) * 0x40;
      func_0x8004af6c(puVar1,1,1,uVar4);
      puVar2 = _DAT_8006ee88;
      param_3 = param_3 - 1;
      param_1 = param_1 + 5;
      *puVar5 = *puVar5 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
      *puVar2 = *puVar2 & 0xff000000 | (uint)puVar5 & 0xffffff;
      *puVar1 = *puVar1 & 0xff000000 | (uint)puVar5 & 0xffffff;
      *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
    } while (param_3 != 0);
  }
  return;
}

