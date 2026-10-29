
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapPopup(void)

{
  if (DAT_8009e58c != '\x06') {
    FUN_800a0230();
    return;
  }
  if (DAT_800a3288 != 0) {
    if ((_DAT_80191ac4 == 0xf0) && (_DAT_80191ac8 == 0x40)) {
      DAT_800a3280 = 1;
      func_0x80096990(0xe4,(uint)DAT_80191ad5 * 0x14 + 0x20,0xf0,0x40,0x80,0x80,0x80,0);
      return;
    }
    DAT_800a3280 = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}


