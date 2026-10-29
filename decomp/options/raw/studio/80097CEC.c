/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80097cec(undefined1 param_1,undefined1 param_2,undefined1 param_3,short param_4,
                 short param_5,short param_6,short param_7,byte param_8,char param_9)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar1 = _DAT_80052e10;
  puVar2 = _DAT_80052e10 + 6;
  _DAT_80052e10 = _DAT_80052e10 + 8;
  func_0x8004ae4c(puVar1);
  *(short *)(puVar1 + 4) = param_4;
  *(short *)(puVar1 + 2) = param_4;
  *(short *)((int)puVar1 + 0xe) = param_5;
  *(short *)((int)puVar1 + 10) = param_5;
  *(undefined1 *)(puVar1 + 1) = param_1;
  *(undefined1 *)((int)puVar1 + 5) = param_2;
  *(undefined1 *)((int)puVar1 + 6) = param_3;
  *(short *)(puVar1 + 5) = param_4 + param_6;
  *(short *)(puVar1 + 3) = param_4 + param_6;
  *(short *)((int)puVar1 + 0x16) = param_5 + param_7;
  *(short *)((int)puVar1 + 0x12) = param_5 + param_7;
  func_0x8004ad9c(puVar1,1);
  func_0x8004af6c(puVar2,1,1,(param_8 - 1) * 0x20);
  puVar3 = _DAT_8006ee74;
  if (param_9 == '\0') {
    puVar3 = _DAT_8006ee88;
  }
  *puVar1 = *puVar1 & 0xff000000 | *puVar3 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  puVar1[6] = puVar1[6] & 0xff000000 | (uint)puVar1 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
  return;
}

