/* GENERATED raw Ghidra output. Not editable build input. */

undefined4 FUN_8009b550(void)

{
  uint uVar1;
  int local_10;
  
  local_10 = 0x100000;
  uVar1 = *DAT_8009c960;
  while( true ) {
    if ((uVar1 & 0x20000000) == 0) {
      return 0;
    }
    local_10 = local_10 + -1;
    if (local_10 == -1) break;
    uVar1 = *DAT_8009c960;
  }
  FUN_8009b690(s_MDEC_in_sync_8008f824);
  return 0xffffffff;
}

