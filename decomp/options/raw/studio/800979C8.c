/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800979c8(undefined1 param_1,undefined1 param_2,undefined1 param_3,short param_4,
                 short param_5,char param_6,char param_7,undefined2 param_8,int param_9,
                 short param_10,ushort param_11,short param_12,ushort param_13,int param_14,
                 int param_15,uint *param_16)

{
  uint *puVar1;
  
  puVar1 = _DAT_80052e10;
  if (param_15 != 0) {
    param_4 = (short)((uint)((((int)param_4 + ((param_9 << 0x10) >> 0x11)) -
                             ((int)((uint)param_11 << 0x10) >> 0x11)) * 0x10000) >> 0x10);
    param_5 = (param_5 + param_10) - param_12;
  }
  _DAT_80052e10 = _DAT_80052e10 + 10;
  func_0x8004ae6c(puVar1);
  if (param_14 != 0) {
    func_0x8004ad9c(puVar1,1);
    param_13 = param_13 | ((short)param_14 + -1) * 0x20;
  }
  *(undefined1 *)(puVar1 + 1) = param_1;
  *(undefined1 *)((int)puVar1 + 5) = param_2;
  *(char *)(puVar1 + 7) = param_6;
  *(char *)(puVar1 + 3) = param_6;
  *(char *)((int)puVar1 + 0x15) = param_7;
  *(char *)((int)puVar1 + 0xd) = param_7;
  *(undefined1 *)((int)puVar1 + 6) = param_3;
  param_7 = param_7 + (char)param_10;
  *(ushort *)((int)puVar1 + 0x16) = param_13;
  *(char *)((int)puVar1 + 0x25) = param_7;
  *(char *)((int)puVar1 + 0x1d) = param_7;
  param_6 = param_6 + (char)param_9;
  *(char *)(puVar1 + 9) = param_6;
  *(char *)(puVar1 + 5) = param_6;
  *(short *)(puVar1 + 2) = param_4;
  *(short *)((int)puVar1 + 10) = param_5;
  *(undefined2 *)((int)puVar1 + 0xe) = param_8;
  *(short *)((int)puVar1 + 0x12) = param_5;
  *(short *)(puVar1 + 6) = param_4;
  *(short *)((int)puVar1 + 0x1a) = param_5 + param_12;
  *(short *)((int)puVar1 + 0x22) = param_5 + param_12;
  *(ushort *)(puVar1 + 4) = param_4 + param_11;
  *(ushort *)(puVar1 + 8) = param_4 + param_11;
  *puVar1 = *puVar1 & 0xff000000 | *param_16 & 0xffffff;
  *param_16 = *param_16 & 0xff000000 | (uint)puVar1 & 0xffffff;
  return;
}

