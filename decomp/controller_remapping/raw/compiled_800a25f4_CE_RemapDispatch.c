/* Ghidra round-trip of compiled tools/options_menus/remapping.c, 2026-10-28.
 * Editing source still requires guarded Studio import. */

/* WARNING: Removing unreachable block (ram,0x800a2724) */
/* WARNING: Removing unreachable block (ram,0x800a27e8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapDispatch(void)

{
  uint uVar1;
  int iVar2;
  undefined **ppuVar3;
  int iVar4;
  
  if (DAT_8009e58c == '\x06') {
    CE_Remap_text(s_CONTROLLER_REMAPPING_800a2948,0x30,0x1c,0);
    func_0x80095e90(0);
    ppuVar3 = &PTR_DAT_800a2908;
    iVar4 = 0x3e;
    uVar1 = 0;
    do {
      CE_Remap_text(*ppuVar3,0x5e,iVar4,DAT_80191ad5 == uVar1);
      if (DAT_800a2968 == 0) {
        CE_Remap_value((int)(uint)*(byte *)(DAT_800a37e4 + ((int)uVar1 >> 1) + 0x3f) >>
                       ((uVar1 & 1) << 2) & 0xf,0x138,iVar4,DAT_80191ad5 == uVar1);
      }
      uVar1 = uVar1 + 1;
      ppuVar3 = ppuVar3 + 1;
      iVar4 = iVar4 + 0x1c;
    } while (uVar1 != 4);
    if ((DAT_800a2968 != 0) && (DAT_800a2960 != 0)) {
      func_0x800979c8(0x80,0x80,0x80,(DAT_800a2964 / 6) * 0x74 + 0xe8,
                      (DAT_800a2964 % 6) * 0x11 + 0x3d,DAT_8009bfee,DAT_8009bfef,_DAT_8009bff4,0x10,
                      0x10,8,8,_DAT_8009bff6,0,0,_DAT_8006ee74);
      iVar4 = 0;
      do {
        iVar2 = iVar4 + 1;
        CE_Remap_value(iVar4,(iVar4 / 6) * 0x74 + 0xf8,(iVar4 % 6) * 0x11 + 0x3a,
                       DAT_800a2964 == iVar4);
        iVar4 = iVar2;
      } while (iVar2 != 0xc);
    }
    func_0x800963d0();
    CE_Remap_text(0x800a2880,0xe4,0xcf,0);
    DAT_80191ab8 = 0;
    return;
  }
  FUN_800a05e8();
  return;
}


