/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_80091610(void)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  int iVar6;
  
  if (_DAT_80191a38 < _DAT_8005fba4) {
    iVar6 = 0;
  }
  else {
    iVar2 = 1;
    do {
      iVar3 = iVar2;
      iVar6 = -1;
      if (5 < iVar3) break;
      iVar2 = iVar3 + 1;
      iVar6 = iVar3;
    } while (_DAT_8005fba4 <= *(uint *)(&DAT_80191a38 + iVar3 * 0xc));
  }
  iVar3 = 4;
  iVar2 = -1;
  if (iVar6 != -1) {
    if (iVar6 < 5) {
      iVar2 = -0x7fe6e5cc;
      do {
        iVar3 = iVar3 + -1;
        *(undefined4 *)(iVar2 + 0x38) = *(undefined4 *)(iVar2 + 0x2c);
        *(undefined4 *)(iVar2 + 0x3c) = *(undefined4 *)(iVar2 + 0x30);
        *(undefined4 *)(iVar2 + 0x40) = *(undefined4 *)(iVar2 + 0x34);
        iVar2 = iVar2 + -0xc;
      } while (iVar6 <= iVar3);
    }
    uVar4 = 0;
    iVar3 = iVar6 * 0xc;
    puVar5 = &DAT_80191a30 + iVar3;
    iVar2 = (int)DAT_8005fbb8;
    (&DAT_80191a37)[iVar3] = *(undefined1 *)(iVar2 + -0x7ffa0444);
    uVar1 = *(undefined1 *)(iVar2 * 4 + -0x7ffa0470);
    *(uint *)(&DAT_80191a38 + iVar3) = _DAT_8005fba4;
    (&DAT_80191a36)[iVar3] = uVar1;
    do {
      *puVar5 = 0x20;
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
      iVar2 = iVar6;
    } while (uVar4 < 6);
  }
  return iVar2;
}

