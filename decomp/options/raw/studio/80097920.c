/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80097920(int param_1)

{
  char *pcVar1;
  
  if (((ushort)((_DAT_8005fd62 & 0x4000) + (_DAT_8005fd6a & 0x4000)) != 0) ||
     ((ushort)((_DAT_8005fd60 & 0x4000) + (_DAT_8005fd68 & 0x4000)) != 0)) {
    pcVar1 = &DAT_80191ad5 + param_1;
    if ((int)*pcVar1 == (uint)(byte)(&DAT_8009c3ac)[param_1]) {
      *pcVar1 = *pcVar1;
    }
    else {
      *pcVar1 = *pcVar1 + '\x01';
      func_0x8002d230(0x200,0xffffffff,0xffffffff,0xffffffff);
    }
  }
  return;
}

