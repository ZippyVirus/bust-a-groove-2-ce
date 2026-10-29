/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80097bbc(undefined1 param_1,undefined1 param_2,undefined1 param_3,short param_4,
                 short param_5,short param_6,short param_7,char param_8)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = _DAT_80052e10;
  _DAT_80052e10 = _DAT_80052e10 + 6;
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
  func_0x8004ad9c(puVar1,0);
  puVar2 = _DAT_8006ee74;
  if (param_8 == '\0') {
    puVar2 = _DAT_8006ee88;
  }
  *puVar1 = *puVar1 & 0xff000000 | *puVar2 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
  return;
}

