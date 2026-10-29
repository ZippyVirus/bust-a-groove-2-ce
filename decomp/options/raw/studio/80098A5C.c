/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80098a5c(void)

{
  uint *puVar1;
  uint *puVar2;
  
  _DAT_8005e7b8 = _DAT_8005e7b8 + 1;
  _DAT_8005e7bc = _DAT_8005e7bc + _DAT_8006ee8c;
  func_0x8002c7f0();
  func_0x8002cfcc();
  func_0x80035aa8(0);
  (*(code *)(&PTR_FUN_8009c810)[_DAT_80191c3c])();
  puVar1 = _DAT_80052e10;
  _DAT_80052e10 = _DAT_80052e10 + 6;
  func_0x8004ae4c(puVar1);
  *(undefined1 *)(puVar1 + 1) = 0x88;
  *(undefined1 *)((int)puVar1 + 6) = 0xe0;
  *(undefined2 *)(puVar1 + 5) = 0x200;
  *(undefined2 *)(puVar1 + 3) = 0x200;
  *(undefined1 *)((int)puVar1 + 5) = 0xc0;
  *(undefined2 *)(puVar1 + 4) = 0;
  *(undefined2 *)(puVar1 + 2) = 0;
  *(undefined2 *)((int)puVar1 + 0xe) = 0;
  *(undefined2 *)((int)puVar1 + 10) = 0;
  *(undefined2 *)((int)puVar1 + 0x16) = 0xf0;
  *(undefined2 *)((int)puVar1 + 0x12) = 0xf0;
  func_0x8004ad9c(puVar1,0);
  puVar2 = _DAT_8006ee88;
  *puVar1 = *puVar1 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
  if (((((_DAT_800606fc & 0xff) == 0) && ((_DAT_800606fe & 0xff) == 0)) &&
      ((_DAT_800606fc >> 0xc == 4 || (_DAT_800606fc >> 0xc == 7)))) &&
     ((_DAT_800606fe >> 0xc == 4 || (_DAT_800606fe >> 0xc == 7)))) {
    _DAT_80191cc0 = 1;
  }
  else {
    _DAT_80191cc0 = 0;
  }
  return;
}

