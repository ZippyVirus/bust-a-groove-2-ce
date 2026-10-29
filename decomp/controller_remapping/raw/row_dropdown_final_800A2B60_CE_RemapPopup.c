
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapPopup(void)

{
  if (DAT_8009e58c != '\x06') {
    func_0x800951a0();
    if (DAT_8009e58d == '\0') {
      DAT_800a0978 = 0;
      DAT_800a097c = 0;
    }
    else {
      if (DAT_800a097c == 0) {
        _DAT_80191abc = 0x130;
        _DAT_80191ac0 = ((uint)DAT_80191ad5 - (uint)(DAT_8009e58c == '\x02')) * 0x1c + 0x3e;
        _DAT_80191ac8 = 0;
        _DAT_80191ac4 = 0;
        _DAT_80191acc = 0x2a;
        _DAT_80191ad0 = 10;
        DAT_80191ad4 = 0;
        _DAT_80191af0 = 1;
        _DAT_80191af4 = 0;
        _DAT_80191af8 = 8;
        _DAT_80191afc = 2;
        DAT_800a097c = 1;
      }
      DAT_800a0978 = 0;
      if (_DAT_80191ac4 == 0x2a) {
        DAT_800a0978 = (uint)(_DAT_80191ac8 == 10);
      }
      if (DAT_800a0978 == 0) {
        DAT_800a0978 = 0;
        halt_baddata();
      }
      func_0x80096990(0x130,((uint)DAT_80191ad5 - (uint)(DAT_8009e58c == '\x02')) * 0x1c + 0x3e,0x2a
                      ,10,0x80,0x80,0x80,0);
    }
    return;
  }
  if (DAT_800a3288 == 0) {
    return;
  }
  if ((_DAT_80191ac4 == 0xf0) && (_DAT_80191ac8 == 0x38)) {
    DAT_800a3280 = 1;
    func_0x80096990(0xe4,(uint)DAT_80191ad5 * 0x12 + 0x22,0xf0,0x38,0x80,0x80,0x80,0);
    return;
  }
  DAT_800a3280 = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


