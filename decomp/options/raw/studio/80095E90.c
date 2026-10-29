/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80095e90(int param_1)

{
  bool bVar1;
  uint *puVar2;
  uint *puVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  
  puVar2 = _DAT_80052e10;
  iVar6 = (int)_DAT_80191b54 >> 1;
  if (_DAT_80191b50 == 1) {
    iVar8 = (char)(&DAT_80191ad5)[param_1] * 8 + param_1 * 0x30;
    FUN_800979c8(0x80,0x80,0x80,(int)*(short *)(&DAT_8009c454 + iVar8),
                 (int)*(short *)(&DAT_8009c458 + iVar8),DAT_8009bff6,DAT_8009bff7,DAT_8009bffc,0x10,
                 0x10,(int)*(short *)(&DAT_8009c51c + iVar6 * 2),
                 (int)*(short *)(&DAT_8009c540 + iVar6 * 2),DAT_8009bffe,0,1,_DAT_8006ee88);
    bVar1 = 0x20 < (int)_DAT_80191b54;
    _DAT_80191b54 = _DAT_80191b54 + 2;
    if (bVar1) {
      _DAT_80191b50 = 0;
    }
  }
  else if (_DAT_80191b50 < 2) {
    if (_DAT_80191b50 == 0) {
      puVar10 = _DAT_80052e10 + 2;
      _DAT_80052e10 = _DAT_80052e10 + 7;
      func_0x8004aecc(puVar10);
      uVar5 = DAT_8009bffe;
      *(undefined1 *)(puVar2 + 3) = 0x80;
      *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
      *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
      *(undefined2 *)(puVar2 + 4) =
           *(undefined2 *)(&DAT_8009c454 + (char)(&DAT_80191ad5)[param_1] * 8 + param_1 * 0x30);
      *(undefined2 *)((int)puVar2 + 0x12) =
           *(undefined2 *)(&DAT_8009c458 + (char)(&DAT_80191ad5)[param_1] * 8 + param_1 * 0x30);
      *(undefined1 *)(puVar2 + 5) = DAT_8009bff6;
      *(undefined1 *)((int)puVar2 + 0x15) = DAT_8009bff7;
      uVar4 = DAT_8009bffc;
      *(undefined2 *)(puVar2 + 6) = 0x10;
      *(undefined2 *)((int)puVar2 + 0x1a) = 0x10;
      *(undefined2 *)((int)puVar2 + 0x16) = uVar4;
      func_0x8004af6c(puVar2,1,1,uVar5);
      puVar3 = _DAT_8006ee88;
      *puVar10 = *puVar10 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
      *puVar3 = *puVar3 & 0xff000000 | (uint)puVar10 & 0xffffff;
      *puVar2 = *puVar2 & 0xff000000 | (uint)puVar10 & 0xffffff;
      *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
    }
  }
  else if (_DAT_80191b50 == 2) {
    iVar9 = (char)(&DAT_80191ad5)[param_1] * 8 + param_1 * 0x30;
    iVar8 = (int)(((_DAT_80191b54 & 0xffff) + (*(ushort *)(&DAT_8009c51c + iVar6 * 2) - 0x20)) *
                 0x10000) >> 0x10;
    if (iVar8 < 0) {
      iVar8 = 0;
    }
    iVar7 = (int)(((_DAT_80191b54 & 0xffff) + (*(ushort *)(&DAT_8009c540 + iVar6 * 2) - 0x20)) *
                 0x10000) >> 0x10;
    if (iVar7 < 0) {
      iVar7 = 0;
    }
    FUN_800979c8(0x80,0x80,0x80,(int)*(short *)(&DAT_8009c454 + iVar9),
                 (int)(((*(ushort *)(&DAT_8009c458 + iVar9) - 0x10) + iVar6) * 0x10000) >> 0x10,
                 DAT_8009bff6,DAT_8009bff7,DAT_8009bffc,0x10,0x10,iVar8,iVar7,DAT_8009bffe,0,1,
                 _DAT_8006ee88);
    bVar1 = 0x20 < (int)_DAT_80191b54;
    _DAT_80191b54 = _DAT_80191b54 + 1;
    if (bVar1) {
      _DAT_80191b50 = 0;
    }
  }
  return;
}

