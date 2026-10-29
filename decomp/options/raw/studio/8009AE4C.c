/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8009ae4c(undefined1 param_1,undefined1 param_2,undefined1 param_3,short param_4,
                 short param_5,char param_6,char param_7,undefined2 param_8,int param_9,
                 short param_10,ushort param_11,short param_12,ushort param_13,int param_14,
                 int param_15,uint *param_16)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  
  puVar1 = _DAT_80052e10;
  iVar5 = (param_9 << 0x10) >> 0x10;
  iVar3 = (int)((uint)param_11 << 0x10) >> 0x10;
  if (param_15 != 2) {
    if (2 < param_15) {
      if (param_15 == 3) {
        param_5 = (param_5 + param_10) - param_12;
      }
      goto LAB_8009af58;
    }
    iVar5 = (param_9 << 0x10) >> 0x11;
    if (param_15 != 1) goto LAB_8009af58;
    iVar3 = (int)((uint)param_11 << 0x10) >> 0x11;
  }
  param_4 = (short)((uint)(((param_4 + iVar5) - iVar3) * 0x10000) >> 0x10);
  param_5 = (param_5 + param_10) - param_12;
LAB_8009af58:
  _DAT_80052e10 = _DAT_80052e10 + 10;
  func_0x8004ae6c(puVar1);
  if (param_14 != 0) {
    func_0x8004ad9c(puVar1,1);
    param_13 = param_13 | ((short)param_14 + -1) * 0x20;
  }
  *(undefined1 *)(puVar1 + 1) = param_1;
  cVar2 = param_6 + (char)param_9;
  *(undefined1 *)((int)puVar1 + 5) = param_2;
  *(ushort *)((int)puVar1 + 0x16) = param_13;
  cVar4 = param_7 + (char)param_10;
  *(char *)((int)puVar1 + 0x15) = param_7;
  *(char *)((int)puVar1 + 0xd) = param_7;
  *(char *)(puVar1 + 7) = param_6;
  *(char *)(puVar1 + 3) = param_6;
  *(char *)(puVar1 + 9) = cVar2;
  *(char *)(puVar1 + 5) = cVar2;
  *(char *)((int)puVar1 + 0x25) = cVar4;
  *(char *)((int)puVar1 + 0x1d) = cVar4;
  *(undefined1 *)((int)puVar1 + 6) = param_3;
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

