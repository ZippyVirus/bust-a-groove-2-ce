/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8009150c(void)

{
  char local_10 [8];
  
  local_10[0] = '\0';
  if (DAT_80191a7e == 1) {
    FUN_80091750();
  }
  else if (DAT_80191a7e < 2) {
    if (DAT_80191a7e == 0) {
      _DAT_80191a80 = 0;
      _DAT_80191a82 = 0;
      DAT_80191a7e = 1;
    }
  }
  else if (DAT_80191a7e == 2) {
    FUN_80091c78(local_10);
  }
  else if ((DAT_80191a7e == 3) && (DAT_80191a90 == '\x02')) {
    DAT_80191a7d = 4;
    _DAT_80191a8c = 0x78;
    DAT_80191a7e = 0;
  }
  _DAT_80191a84 = _DAT_80191a84 + 1;
  FUN_80090c40((int)_DAT_80191a8a,(int)local_10[0],1);
  FUN_800907d8(0x6b,0x17,0,(int)_DAT_80191a88);
  return;
}

