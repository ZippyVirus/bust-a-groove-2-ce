/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80095c6c(int param_1)

{
  undefined2 uVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  
  puVar2 = _DAT_80052e10;
  if (param_1 == 2) {
    puVar3 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar3);
    uVar1 = DAT_8009c11e;
    *(undefined1 *)(puVar2 + 3) = 0x80;
    *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
    *(undefined2 *)(puVar2 + 4) = DAT_8009c5b0;
    *(undefined2 *)((int)puVar2 + 0x12) = DAT_8009c5b4;
    *(char *)(puVar2 + 5) = DAT_8009c116 + DAT_8009c5e0;
    *(char *)((int)puVar2 + 0x15) = DAT_8009c117 + DAT_8009c5e4;
    *(undefined2 *)((int)puVar2 + 0x16) = DAT_8009c11c;
    *(undefined2 *)(puVar2 + 6) = DAT_8009c610;
    *(undefined2 *)((int)puVar2 + 0x1a) = DAT_8009c614;
  }
  else {
    puVar3 = _DAT_80052e10 + 2;
    _DAT_80052e10 = _DAT_80052e10 + 7;
    func_0x8004aecc(puVar3);
    uVar1 = DAT_8009bf0e;
    param_1 = param_1 * 8;
    *(undefined1 *)(puVar2 + 3) = 0x80;
    *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
    *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
    *(undefined2 *)(puVar2 + 4) = *(undefined2 *)(&DAT_8009c5a0 + param_1);
    *(undefined2 *)((int)puVar2 + 0x12) = *(undefined2 *)(&DAT_8009c5a4 + param_1);
    *(char *)(puVar2 + 5) = DAT_8009bf06 + (&DAT_8009c5d0)[param_1];
    *(char *)((int)puVar2 + 0x15) = DAT_8009bf07 + (&DAT_8009c5d4)[param_1];
    *(undefined2 *)((int)puVar2 + 0x16) = DAT_8009bf0c;
    *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(&DAT_8009c600 + param_1);
    *(undefined2 *)((int)puVar2 + 0x1a) = *(undefined2 *)(&DAT_8009c604 + param_1);
  }
  puVar4 = puVar2 + 2;
  func_0x8004af6c(puVar2,1,1,uVar1);
  puVar3 = _DAT_8006ee88;
  *puVar4 = *puVar4 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar4 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar4 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
  return;
}

