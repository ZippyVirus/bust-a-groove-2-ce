/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80096990(int param_1,int param_2,short param_3,int param_4,undefined1 param_5,
                 undefined1 param_6,undefined1 param_7,byte param_8)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sVar10;
  short sVar11;
  int iVar12;
  uint *puVar13;
  uint *puVar14;
  undefined2 uVar15;
  int iVar16;
  short sVar17;
  
  iVar12 = (param_1 + 8) * 0x10000 >> 0x10;
  iVar7 = (param_2 + 8) * 0x10000 >> 0x10;
  iVar8 = (int)param_3;
  iVar9 = (int)(short)param_4;
  FUN_80097bbc(0xd8,0xd8,0xd8,iVar12,iVar7,iVar8,iVar9,0);
  puVar1 = _DAT_80052e10;
  puVar13 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar13);
  uVar5 = DAT_8009c0be;
  *(undefined1 *)(puVar1 + 3) = param_5;
  *(undefined1 *)((int)puVar1 + 0xd) = param_6;
  *(undefined1 *)((int)puVar1 + 0xe) = param_7;
  sVar6 = (short)param_1;
  *(short *)(puVar1 + 4) = sVar6;
  sVar10 = (short)param_2;
  *(short *)((int)puVar1 + 0x12) = sVar10;
  *(char *)(puVar1 + 5) = DAT_8009c0b6;
  sVar17 = (ushort)param_8 * 0x40;
  *(char *)((int)puVar1 + 0x15) = DAT_8009c0b7;
  sVar4 = DAT_8009c0bc;
  *(undefined2 *)(puVar1 + 6) = 8;
  *(undefined2 *)((int)puVar1 + 0x1a) = 8;
  *(short *)((int)puVar1 + 0x16) = sVar4 + sVar17;
  func_0x8004af6c(puVar1,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  *puVar13 = *puVar13 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar2 = _DAT_80052e10;
  puVar14 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar13 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar13 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar14);
  uVar5 = DAT_8009c0be;
  *(undefined1 *)(puVar2 + 3) = param_5;
  *(undefined1 *)((int)puVar2 + 0xd) = param_6;
  *(undefined1 *)((int)puVar2 + 0xe) = param_7;
  sVar11 = sVar6 + param_3 + 8;
  *(short *)(puVar2 + 4) = sVar11;
  *(short *)((int)puVar2 + 0x12) = sVar10;
  *(char *)(puVar2 + 5) = DAT_8009c0b6 + '\x18';
  *(char *)((int)puVar2 + 0x15) = DAT_8009c0b7;
  sVar4 = DAT_8009c0bc;
  *(undefined2 *)(puVar2 + 6) = 8;
  *(undefined2 *)((int)puVar2 + 0x1a) = 8;
  *(short *)((int)puVar2 + 0x16) = sVar4 + sVar17;
  func_0x8004af6c(puVar2,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar1 = _DAT_80052e10;
  puVar13 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar14 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
  func_0x8004aecc(puVar13);
  uVar5 = DAT_8009c0be;
  *(undefined1 *)(puVar1 + 3) = param_5;
  *(undefined1 *)((int)puVar1 + 0xd) = param_6;
  *(undefined1 *)((int)puVar1 + 0xe) = param_7;
  *(short *)(puVar1 + 4) = sVar6;
  iVar16 = param_2 + param_4 + 8;
  uVar15 = (undefined2)iVar16;
  *(undefined2 *)((int)puVar1 + 0x12) = uVar15;
  *(char *)(puVar1 + 5) = DAT_8009c0b6;
  *(char *)((int)puVar1 + 0x15) = DAT_8009c0b7 + '\x18';
  sVar4 = DAT_8009c0bc;
  *(undefined2 *)(puVar1 + 6) = 8;
  *(undefined2 *)((int)puVar1 + 0x1a) = 8;
  *(short *)((int)puVar1 + 0x16) = sVar4 + sVar17;
  func_0x8004af6c(puVar1,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  *puVar13 = *puVar13 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar2 = _DAT_80052e10;
  puVar14 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar13 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar13 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar14);
  uVar5 = DAT_8009c0be;
  *(undefined1 *)(puVar2 + 3) = param_5;
  *(undefined1 *)((int)puVar2 + 0xd) = param_6;
  *(undefined1 *)((int)puVar2 + 0xe) = param_7;
  *(undefined2 *)((int)puVar2 + 0x12) = uVar15;
  *(short *)(puVar2 + 4) = sVar11;
  *(char *)(puVar2 + 5) = DAT_8009c0b6 + '\x18';
  *(char *)((int)puVar2 + 0x15) = DAT_8009c0b7 + '\x18';
  sVar4 = DAT_8009c0bc;
  *(undefined2 *)(puVar2 + 6) = 8;
  *(undefined2 *)((int)puVar2 + 0x1a) = 8;
  *(short *)((int)puVar2 + 0x16) = sVar4 + sVar17;
  func_0x8004af6c(puVar2,1,1,uVar5);
  puVar1 = _DAT_8006ee88;
  *puVar14 = *puVar14 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar14 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar2 & 0xffffff;
  FUN_800979c8(param_5,param_6,param_7,iVar12,(int)sVar10,DAT_8009c0b6 + '\b',DAT_8009c0b7,
               DAT_8009c0bc + sVar17,8,8,iVar8,8,DAT_8009c0be,0,0,puVar1);
  FUN_800979c8(param_5,param_6,param_7,iVar12,iVar16 * 0x10000 >> 0x10,DAT_8009c0b6 + '\b',
               DAT_8009c0b7 + '\x18',DAT_8009c0bc + sVar17,8,8,iVar8,8,DAT_8009c0be,0,0,
               _DAT_8006ee88);
  FUN_800979c8(param_5,param_6,param_7,(int)sVar6,iVar7,DAT_8009c0b6,DAT_8009c0b7 + '\b',
               DAT_8009c0bc + sVar17,8,8,8,iVar9,DAT_8009c0be,0,0,_DAT_8006ee88);
  FUN_800979c8(param_5,param_6,param_7,(int)sVar11,iVar7,DAT_8009c0b6 + '\x18',DAT_8009c0b7 + '\b',
               DAT_8009c0bc + sVar17,8,8,8,iVar9,DAT_8009c0be,0,0,_DAT_8006ee88);
  return;
}

