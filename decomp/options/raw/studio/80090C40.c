/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80090c40(uint param_1,char param_2,char param_3)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  uint *puVar4;
  undefined2 uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  uint uVar9;
  short sVar10;
  uint *puVar11;
  uint *puVar12;
  undefined2 uVar13;
  int iVar14;
  undefined1 uVar15;
  uint uVar16;
  ushort uVar17;
  undefined1 uVar18;
  undefined1 local_58;
  undefined1 local_57;
  undefined1 local_56;
  undefined1 local_55;
  undefined1 local_54;
  int local_50;
  int local_4c;
  uint local_48;
  uint local_44;
  int local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  int local_30;
  
  local_50 = (int)param_2;
  local_4c = (int)param_3;
  local_3c = &local_58;
  local_48 = 0;
  local_38 = &DAT_8004f650;
  local_34 = &DAT_801919f8;
  local_30 = 0;
  do {
    puVar4 = _DAT_80052e10;
    uVar16 = 0x80;
    if (param_1 == local_48) {
      if (DAT_80191a90 == '\x01') {
        iVar6 = (uint)_DAT_80191a92 + _DAT_8006ee8c * 0x40;
        _DAT_80191a92 = (ushort)iVar6;
        if (0x7ff < iVar6 * 0x10000 >> 0x10) {
          DAT_80191a90 = '\x02';
          _DAT_80191a92 = 0x800;
        }
        iVar6 = *(short *)((_DAT_80191a92 & 0xfff) * 2 + -0x7ffb0800) * 0xaf >> 0xc;
      }
      else {
        iVar6 = *(short *)(((uint)_DAT_80191a84 * 0x28 & 0x1ff8) + 0x8004f800) * 0x50;
        if (iVar6 < 0) {
          iVar6 = iVar6 + 0xfff;
        }
        iVar6 = iVar6 >> 0xc;
        if (iVar6 < 0) {
          iVar6 = -iVar6;
        }
      }
      uVar16 = iVar6 + 0x50U & 0xff;
      local_55 = (undefined1)local_50;
    }
    else {
      local_55 = 0;
    }
    local_40 = local_30 + _DAT_80191a86 + 0x42;
    uVar15 = (undefined1)uVar16;
    if ((int)local_48 < 4) {
      uVar13 = 0x44;
    }
    else {
      uVar13 = 0x1a;
      puVar11 = _DAT_80052e10 + 2;
      _DAT_80052e10 = _DAT_80052e10 + 7;
      func_0x8004aecc(puVar11);
      uVar5 = DAT_8009bdda;
      *(undefined1 *)(puVar4 + 3) = uVar15;
      *(undefined1 *)((int)puVar4 + 0xd) = uVar15;
      *(undefined1 *)((int)puVar4 + 0xe) = uVar15;
      *(undefined2 *)(puVar4 + 4) = 0x41;
      *(undefined1 *)((int)puVar4 + 0x15) = 0x30;
      *(undefined1 *)(puVar4 + 5) = 0x1a;
      *(short *)((int)puVar4 + 0x12) = (short)local_40;
      sVar10 = DAT_8009bdd8;
      *(undefined2 *)(puVar4 + 6) = 0x2a;
      *(undefined2 *)((int)puVar4 + 0x1a) = 0xf;
      *(short *)((int)puVar4 + 0x16) = sVar10;
      func_0x8004af6c(puVar4,1,1,uVar5);
      puVar12 = _DAT_8006ee74;
      *puVar11 = *puVar11 & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
      *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | (uint)puVar11 & 0xffffff;
      *puVar12 = *puVar12 & 0xff000000 | (uint)puVar4 & 0xffffff;
    }
    puVar4 = _DAT_80052e10;
    local_44 = 0;
    if ((int)local_48 < 5) {
      uVar18 = (undefined1)((local_48 & 0xf) << 4);
    }
    else {
      uVar18 = 0x50;
      if (local_48 == 5) {
        local_44 = 0x20;
        uVar18 = 0x40;
      }
    }
    puVar11 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar11);
    uVar5 = DAT_8009bdda;
    *(undefined1 *)(puVar4 + 3) = uVar15;
    *(undefined1 *)((int)puVar4 + 0xd) = uVar15;
    *(undefined1 *)((int)puVar4 + 0xe) = uVar15;
    *(undefined2 *)(puVar4 + 4) = 0x28;
    *(short *)((int)puVar4 + 0x12) = (short)local_40;
    *(undefined1 *)((int)puVar4 + 0x15) = uVar18;
    *(char *)(puVar4 + 5) = (char)local_44;
    sVar10 = DAT_8009bdd8;
    *(undefined2 *)(puVar4 + 6) = uVar13;
    *(undefined2 *)((int)puVar4 + 0x1a) = 0xf;
    *(short *)((int)puVar4 + 0x16) = sVar10;
    func_0x8004af6c(puVar4,1,1,uVar5);
    puVar12 = _DAT_8006ee74;
    *puVar11 = *puVar11 & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
    *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
    *puVar4 = *puVar4 & 0xff000000 | (uint)puVar11 & 0xffffff;
    *puVar12 = *puVar12 & 0xff000000 | (uint)puVar4 & 0xffffff;
    puVar4 = _DAT_80052e10;
    if (local_4c == 0) {
      bVar1 = local_38[0x3e];
    }
    else {
      bVar1 = local_34[0x3e];
    }
    uVar9 = (uint)bVar1;
    iVar6 = uVar9 * 6;
    iVar14 = (int)*(short *)(&DAT_8009be8e + iVar6);
    uVar17 = (ushort)(byte)(&DAT_8009be90)[iVar6];
    cVar2 = (&DAT_8009be8d)[iVar6];
    cVar3 = (&DAT_8009bd43)[iVar14 * 0x30];
    local_44 = (uint)(byte)(&DAT_8009be8c)[iVar6] + (uint)(byte)(&DAT_8009bd42)[iVar14 * 0x30] &
               0xff;
    if (local_34[0x3f] == '\x01') {
      if ((uVar9 == 0) || (uVar9 == 2)) {
        uVar17 = uVar17 + 2 & 0xff;
      }
      else {
        iVar14 = 4;
      }
    }
    iVar6 = iVar14;
    if (local_34[0x3f] == '\x02') {
      if ((uVar9 == 0) || (uVar9 == 2)) {
        uVar17 = uVar17 + 4 & 0xff;
      }
      else {
        iVar14 = 5;
        iVar6 = 2;
      }
    }
    if (DAT_80191a90 == '\x01') {
      puVar12 = _DAT_80052e10 + 2;
      _DAT_80052e10 = _DAT_80052e10 + 7;
      func_0x8004aecc(puVar12);
      uVar13 = (&DAT_8009bd4a)[iVar6 * 0x18];
      *(undefined1 *)(puVar4 + 3) = uVar15;
      *(undefined1 *)((int)puVar4 + 0xd) = uVar15;
      *(undefined1 *)((int)puVar4 + 0xe) = uVar15;
    }
    else {
      puVar12 = _DAT_80052e10 + 2;
      _DAT_80052e10 = _DAT_80052e10 + 7;
      func_0x8004aecc(puVar12);
      uVar13 = (&DAT_8009bd4a)[iVar6 * 0x18];
      *(undefined1 *)(puVar4 + 3) = 0x80;
      *(undefined1 *)((int)puVar4 + 0xd) = 0x80;
      *(undefined1 *)((int)puVar4 + 0xe) = 0x80;
    }
    puVar11 = puVar4 + 2;
    *(undefined2 *)(puVar4 + 4) = 0x7e;
    *(short *)((int)puVar4 + 0x12) = (short)local_40 + -2;
    *(char *)((int)puVar4 + 0x15) = cVar2 + cVar3;
    *(char *)(puVar4 + 5) = (char)local_44;
    sVar10 = (&DAT_8009bd48)[iVar14 * 0x18];
    *(undefined2 *)((int)puVar4 + 0x1a) = 0x13;
    *(undefined2 *)(puVar4 + 6) = 0x22;
    *(ushort *)((int)puVar4 + 0x16) = sVar10 + uVar17 * 0x40;
    func_0x8004af6c(puVar4,1,1,uVar13);
    puVar12 = _DAT_8006ee74;
    *puVar11 = *puVar11 & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
    *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
    *puVar4 = *puVar4 & 0xff000000 | (uint)puVar11 & 0xffffff;
    *puVar12 = *puVar12 & 0xff000000 | (uint)puVar4 & 0xffffff;
    puVar8 = local_38;
    if (local_4c != 0) {
      puVar8 = local_34;
    }
    local_58 = puVar8[0x38];
    local_57 = puVar8[0x39];
    local_56 = puVar8[0x3a];
    local_54 = 0;
    if (DAT_80191a90 == '\x01') {
      sVar10 = (short)(local_40 + 2);
      FUN_80091f60(uVar16,uVar16,uVar16,0xac,(local_40 + 2) * 0x10000 >> 0x10,0,1,0,local_3c);
    }
    else {
      sVar10 = (short)(local_40 + 2);
      FUN_80091f60(0x80,0x80,0x80,0xac,(local_40 + 2) * 0x10000 >> 0x10,0,1,0,local_3c);
    }
    if (local_4c == 0) {
      uVar7 = *(undefined4 *)(local_38 + 0x40);
    }
    else {
      uVar7 = *(undefined4 *)(local_34 + 0x40);
    }
    FUN_800921ec(uVar16,uVar16,uVar16,0x122,(int)sVar10,0,1,0,uVar7);
    puVar4 = _DAT_80052e10;
    local_38 = local_38 + 0xc;
    local_34 = local_34 + 0xc;
    local_30 = local_30 + 0x14;
    local_48 = local_48 + 1;
  } while ((int)local_48 < 6);
  puVar11 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar11);
  uVar13 = DAT_8009bdda;
  *(undefined2 *)(puVar4 + 4) = 0x142;
  *(undefined1 *)(puVar4 + 3) = 0x80;
  *(undefined1 *)((int)puVar4 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar4 + 0xe) = 0x80;
  sVar10 = _DAT_80191a86;
  *(undefined1 *)(puVar4 + 5) = 0x48;
  *(undefined1 *)((int)puVar4 + 0x15) = 0;
  *(short *)((int)puVar4 + 0x12) = sVar10 + 0xbe;
  sVar10 = DAT_8009bdd8;
  *(undefined2 *)(puVar4 + 6) = 0xa8;
  *(undefined2 *)((int)puVar4 + 0x1a) = 0x24;
  *(short *)((int)puVar4 + 0x16) = sVar10 + 0x40;
  func_0x8004af6c(puVar4,1,1,uVar13);
  puVar12 = _DAT_8006ee74;
  *puVar11 = *puVar11 & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
  *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar11 & 0xffffff;
  *puVar12 = *puVar12 & 0xff000000 | (uint)puVar4 & 0xffffff;
  return;
}

