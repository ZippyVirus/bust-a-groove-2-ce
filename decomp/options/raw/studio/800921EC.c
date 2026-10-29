/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800921ec(undefined1 param_1,undefined1 param_2,undefined1 param_3,short param_4,
                 undefined2 param_5,undefined4 param_6,int param_7,undefined4 param_8,int param_9)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  uint *puVar4;
  uint *puVar5;
  short sVar6;
  short sVar7;
  uint *puVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  
  iVar10 = 1000000;
  bVar3 = false;
  sVar7 = 0;
  do {
    puVar4 = _DAT_80052e10;
    iVar11 = param_9 / iVar10;
    param_9 = param_9 % iVar10;
    if (iVar10 == 0) {
      trap(7);
      trap(7);
    }
    if (((iVar11 != 0) || (bVar3)) || (iVar10 == 1)) {
      bVar3 = true;
      puVar8 = _DAT_80052e10 + 2;
      _DAT_80052e10 = _DAT_80052e10 + 7;
      cVar2 = (char)(iVar11 / 5);
      cVar1 = ((char)iVar11 + cVar2 * -5) * '\x1a' + 'd';
      cVar2 = cVar2 * '\x0e' + '^';
      DAT_80191aa0 = cVar1;
      DAT_80191aa1 = cVar2;
      func_0x8004aecc(puVar8);
      uVar9 = (uint)DAT_8009bdda;
      if (param_7 != 0) {
        func_0x8004ad9c(puVar8,1);
        uVar9 = uVar9 | (param_7 + -1) * 0x20;
      }
      *(undefined1 *)(puVar4 + 3) = param_1;
      *(undefined1 *)((int)puVar4 + 0xd) = param_2;
      *(undefined1 *)((int)puVar4 + 0xe) = param_3;
      *(short *)(puVar4 + 4) = param_4 + sVar7;
      *(char *)(puVar4 + 5) = cVar1;
      *(char *)((int)puVar4 + 0x15) = cVar2;
      *(undefined2 *)((int)puVar4 + 0x12) = param_5;
      sVar6 = DAT_8009bdd8;
      *(undefined2 *)(puVar4 + 6) = 0x1a;
      *(undefined2 *)((int)puVar4 + 0x1a) = 0xc;
      *(short *)((int)puVar4 + 0x16) = sVar6 + 0xc0;
      func_0x8004af6c(puVar4,1,1,uVar9);
      puVar5 = _DAT_8006ee74;
      puVar4[2] = puVar4[2] & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | (uint)puVar8 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | (uint)puVar8 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | (uint)puVar4 & 0xffffff;
    }
    sVar7 = sVar7 + 0x1b;
    iVar10 = iVar10 / 10;
  } while (0 < iVar10);
  return;
}

