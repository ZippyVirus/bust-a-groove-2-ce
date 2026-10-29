/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80096408(int param_1,int param_2,int param_3)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  uint *puVar10;
  int iVar11;
  short sVar12;
  uint *puVar13;
  int iVar14;
  int local_48;
  int local_44;
  int local_40;
  
  puVar1 = _DAT_80052e10;
  if (param_3 == 0) {
    sVar12 = 0;
    local_48 = 0x1b;
    local_44 = 0x1b;
    local_40 = 0x1b;
  }
  else {
    sVar12 = 2;
    local_48 = 0x12;
    local_44 = 0x12;
    local_40 = 0x12;
  }
  puVar10 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar10);
  uVar5 = DAT_8009c05e;
  *(undefined1 *)(puVar1 + 3) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xe) = 0x80;
  sVar6 = (short)param_1 + 0x2a;
  *(short *)(puVar1 + 4) = sVar6;
  sVar8 = (short)param_2 + 0x31;
  *(short *)((int)puVar1 + 0x12) = sVar8;
  *(char *)(puVar1 + 5) = DAT_8009c056;
  *(char *)((int)puVar1 + 0x15) = DAT_8009c057;
  sVar4 = DAT_8009c05c;
  sVar12 = sVar12 * 0x40;
  *(undefined2 *)(puVar1 + 6) = 0x10;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0x10;
  *(short *)((int)puVar1 + 0x16) = sVar4 + sVar12;
  func_0x8004af6c(puVar1,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  *puVar10 = *puVar10 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar2 = _DAT_80052e10;
  puVar13 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar10 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar10 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar13);
  uVar5 = DAT_8009c05e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(short *)(puVar2 + 4) = sVar6;
  sVar7 = (short)param_2 + 0xb8;
  *(short *)((int)puVar2 + 0x12) = sVar7;
  *(char *)(puVar2 + 5) = DAT_8009c056;
  *(char *)((int)puVar2 + 0x15) = DAT_8009c057 + '\x10';
  sVar4 = DAT_8009c05c;
  *(undefined2 *)(puVar2 + 6) = 0x10;
  *(undefined2 *)((int)puVar2 + 0x1a) = 0x10;
  *(short *)((int)puVar2 + 0x16) = sVar4 + sVar12;
  func_0x8004af6c(puVar2,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  *puVar13 = *puVar13 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar1 = _DAT_80052e10;
  puVar10 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar13 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar13 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
  func_0x8004aecc(puVar10);
  uVar5 = DAT_8009c05e;
  *(undefined1 *)(puVar1 + 3) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar1 + 0xe) = 0x80;
  sVar9 = (short)param_1 + 0x19d;
  *(short *)(puVar1 + 4) = sVar9;
  *(short *)((int)puVar1 + 0x12) = sVar8;
  *(char *)(puVar1 + 5) = DAT_8009c056 + '\x10';
  *(char *)((int)puVar1 + 0x15) = DAT_8009c057;
  sVar4 = DAT_8009c05c;
  *(undefined2 *)(puVar1 + 6) = 0x10;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0x10;
  *(short *)((int)puVar1 + 0x16) = sVar4 + sVar12;
  func_0x8004af6c(puVar1,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  *puVar10 = *puVar10 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar2 = _DAT_80052e10;
  puVar13 = _DAT_80052e10 + 2;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar10 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar10 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar1 & 0xffffff;
  func_0x8004aecc(puVar13);
  uVar5 = DAT_8009c05e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(short *)(puVar2 + 4) = sVar9;
  *(short *)((int)puVar2 + 0x12) = sVar7;
  *(char *)(puVar2 + 5) = DAT_8009c056 + '\x10';
  *(char *)((int)puVar2 + 0x15) = DAT_8009c057 + '\x10';
  sVar4 = DAT_8009c05c;
  *(undefined2 *)(puVar2 + 6) = 0x10;
  *(undefined2 *)((int)puVar2 + 0x1a) = 0x10;
  *(short *)((int)puVar2 + 0x16) = sVar4 + sVar12;
  func_0x8004af6c(puVar2,1,1,uVar5);
  puVar1 = _DAT_8006ee88;
  local_48 = local_48 << 3;
  *puVar13 = *puVar13 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  local_44 = local_44 << 3;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar13 & 0xffffff;
  local_40 = local_40 << 3;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar13 & 0xffffff;
  iVar11 = (param_1 + 0x3a) * 0x10000 >> 0x10;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar2 & 0xffffff;
  iVar14 = (param_2 + 0x41) * 0x10000 >> 0x10;
  FUN_80097bbc(local_48,local_44,local_40,iVar11,iVar14,0x163,0x77,0);
  FUN_80097bbc(local_48,local_44,local_40,iVar11,(int)sVar8,0x163,0x10,0);
  FUN_80097bbc(local_48,local_44,local_40,iVar11,(int)sVar7,0x163,0x10,0);
  FUN_80097bbc(local_48,local_44,local_40,(int)sVar6,iVar14,0x10,0x77,0);
  FUN_80097bbc(local_48,local_44,local_40,(int)sVar9,iVar14,0x10,0x77,0);
  return;
}

