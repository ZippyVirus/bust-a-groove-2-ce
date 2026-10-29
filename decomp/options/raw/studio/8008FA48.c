/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8008fa48(void)

{
  undefined2 uVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint *puVar6;
  uint *puVar7;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  char local_30;
  char local_2f;
  char local_2e;
  undefined1 local_2d;
  
  _DAT_8005e7c0 = _DAT_8005e7c0 + 1;
  if (_DAT_8005e7bc == 1) {
    _DAT_8005e7bc = 2;
    _DAT_8005e7c0 = 0;
  }
  else {
    if (_DAT_8005e7bc < 2) {
      if (_DAT_8005e7bc == 0) {
        iVar5 = (_DAT_8005e7c0 * 0xff) / 0x3c;
        if (0xff < iVar5) {
          iVar5 = 0xff;
        }
        local_30 = -1 - (char)iVar5;
        local_2d = 2;
        local_38 = 0;
        local_36 = 0;
        local_34 = 0x200;
        local_32 = 0xf0;
        local_2f = local_30;
        local_2e = local_30;
        func_0x8002e96c(&local_38,&local_30,_DAT_8006ee88);
        if (0x3b < _DAT_8005e7c0) {
          _DAT_8005e7c0 = 0;
          _DAT_8005e7bc = _DAT_8005e7bc + 1;
        }
      }
      goto LAB_8008fc58;
    }
    if (_DAT_8005e7bc != 2) {
      if (_DAT_8005e7bc == 3) {
        iVar5 = (_DAT_8005e7c0 * 0xff) / 0x3c;
        if (0xff < iVar5) {
          iVar5 = 0xff;
        }
        local_30 = (char)iVar5;
        local_2d = 2;
        local_38 = 0;
        local_36 = 0;
        local_34 = 0x200;
        local_32 = 0xf0;
        local_2f = local_30;
        local_2e = local_30;
        func_0x8002e96c(&local_38,&local_30,_DAT_8006ee88);
        if (0x3b < _DAT_8005e7c0) {
          _DAT_8005e7b8 = _DAT_8005e7b8 + 1;
          _DAT_8005e7bc = 0;
          _DAT_8005e7c0 = 0;
          _DAT_801919f0 = _DAT_801919f0 + 2;
          return;
        }
      }
      goto LAB_8008fc58;
    }
  }
  if (0x3b < _DAT_8005e7c0) {
    _DAT_8005e7c0 = 0;
    _DAT_8005e7bc = _DAT_8005e7bc + 1;
  }
LAB_8008fc58:
  puVar2 = _DAT_80052e10;
  puVar6 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar6);
  uVar1 = *(undefined2 *)(&DAT_8009bb9a + _DAT_801919f0 * 0x30);
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  iVar5 = _DAT_801919f0;
  *(undefined2 *)(puVar2 + 4) = 0;
  *(undefined2 *)((int)puVar2 + 0x12) = 0;
  *(undefined *)(puVar2 + 5) = (&DAT_8009bb92)[iVar5 * 0x30];
  *(undefined *)((int)puVar2 + 0x15) = (&DAT_8009bb93)[_DAT_801919f0 * 0x30];
  iVar5 = _DAT_801919f0 * 0x30;
  *(undefined2 *)((int)puVar2 + 0x16) = *(undefined2 *)(&DAT_8009bb98 + iVar5);
  *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(&DAT_8009bb94 + iVar5);
  *(undefined2 *)((int)puVar2 + 0x1a) = *(undefined2 *)(&DAT_8009bb96 + iVar5);
  func_0x8004af6c(puVar2,1,1,uVar1);
  puVar4 = _DAT_8006ee88;
  puVar3 = _DAT_80052e10;
  *puVar6 = *puVar6 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  puVar7 = _DAT_80052e10 + 2;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar6 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar6 & 0xffffff;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar2 & 0xffffff;
  func_0x8004aecc(puVar7);
  uVar1 = *(undefined2 *)(&DAT_8009bbca + _DAT_801919f0 * 0x30);
  *(undefined1 *)(puVar3 + 3) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar3 + 0xe) = 0x80;
  iVar5 = _DAT_801919f0;
  *(undefined2 *)(puVar3 + 4) = 0x100;
  *(undefined2 *)((int)puVar3 + 0x12) = 0;
  *(undefined *)(puVar3 + 5) = (&DAT_8009bbc2)[iVar5 * 0x30];
  *(undefined *)((int)puVar3 + 0x15) = (&DAT_8009bbc3)[_DAT_801919f0 * 0x30];
  iVar5 = _DAT_801919f0 * 0x30;
  *(undefined2 *)((int)puVar3 + 0x16) = *(undefined2 *)(&DAT_8009bbc8 + iVar5);
  *(undefined2 *)(puVar3 + 6) = *(undefined2 *)(&DAT_8009bbc4 + iVar5);
  *(undefined2 *)((int)puVar3 + 0x1a) = *(undefined2 *)(&DAT_8009bbc6 + iVar5);
  func_0x8004af6c(puVar3,1,1,uVar1);
  puVar2 = _DAT_8006ee88;
  *puVar7 = *puVar7 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar7 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar7 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar3 & 0xffffff;
  return;
}

