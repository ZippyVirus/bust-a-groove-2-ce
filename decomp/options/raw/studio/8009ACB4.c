/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8009acb4(undefined1 param_1,undefined1 param_2,undefined1 param_3,short param_4,
                 short param_5,char param_6,char param_7,undefined2 param_8,short param_9,
                 short param_10,ushort param_11,int param_12,uint *param_13)

{
  uint *puVar1;
  char cVar2;
  short sVar3;
  
  puVar1 = _DAT_80052e10;
  _DAT_80052e10 = _DAT_80052e10 + 10;
  func_0x8004ae6c(puVar1);
  if (param_12 != 0) {
    func_0x8004ad9c(puVar1,1);
    param_11 = param_11 | ((short)param_12 + -1) * 0x20;
  }
  *(undefined1 *)(puVar1 + 1) = param_1;
  *(undefined1 *)((int)puVar1 + 5) = param_2;
  *(short *)(puVar1 + 2) = param_4;
  *(short *)((int)puVar1 + 10) = param_5;
  *(char *)((int)puVar1 + 0x15) = param_7;
  *(char *)((int)puVar1 + 0xd) = param_7;
  *(undefined1 *)((int)puVar1 + 6) = param_3;
  cVar2 = param_6 + (char)param_9 + -1;
  *(char *)(puVar1 + 7) = cVar2;
  *(char *)(puVar1 + 3) = cVar2;
  *(ushort *)((int)puVar1 + 0x16) = param_11;
  *(short *)(puVar1 + 6) = param_4;
  sVar3 = param_4 + param_9 + -1;
  *(char *)(puVar1 + 9) = param_6;
  *(char *)(puVar1 + 5) = param_6;
  cVar2 = param_7 + (char)param_10 + -1;
  *(short *)(puVar1 + 4) = sVar3;
  *(short *)(puVar1 + 8) = sVar3;
  *(short *)((int)puVar1 + 0x12) = param_5;
  *(char *)((int)puVar1 + 0x25) = cVar2;
  *(char *)((int)puVar1 + 0x1d) = cVar2;
  *(undefined2 *)((int)puVar1 + 0xe) = param_8;
  sVar3 = param_5 + param_10 + -1;
  *(short *)((int)puVar1 + 0x1a) = sVar3;
  *(short *)((int)puVar1 + 0x22) = sVar3;
  *puVar1 = *puVar1 & 0xff000000 | *param_13 & 0xffffff;
  *param_13 = *param_13 & 0xff000000 | (uint)puVar1 & 0xffffff;
  return;
}

