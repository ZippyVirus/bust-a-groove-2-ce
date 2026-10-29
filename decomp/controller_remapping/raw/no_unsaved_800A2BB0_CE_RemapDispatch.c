
/* WARNING: Removing unreachable block (ram,0x800a2e1c) */
/* WARNING: Removing unreachable block (ram,0x800a2e64) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapDispatch(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  undefined4 uVar4;
  undefined *puVar5;
  char *pcVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  undefined **ppuVar11;
  int iVar12;
  
  if (DAT_8009e58c != '\x06') {
    FUN_800a05e8();
    return;
  }
  func_0x800979c8(0x80,0x80,0x80,0x30,0x1b,0,0,0x7ffc,0xfc,0x19,0xfc,0x19,0x1f,0,0,_DAT_8006ee88);
  puVar2 = _DAT_8006ee88;
  puVar1 = _DAT_80052e10;
  if (DAT_800a31b0 != 0) {
    puVar3 = _DAT_80052e10 + 2;
    *_DAT_80052e10 = *_DAT_8006ee88 & 0xffffff | 0x1000000;
    _DAT_80052e10 = puVar3;
    puVar1[1] = 0x1000000;
    *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
    DAT_800a31b0 = 0;
  }
  CE_Remap_dot(0x48,(uint)DAT_80191ad5 * 0x14 + 0x3c);
  CE_Remap_text(s_PLAYER_800a3084,0x5e,0x3e,DAT_80191ad5 == 0);
  if (DAT_800a31c8 == 0) {
    CE_Remap_selector_arrow(0x120,0);
    CE_Remap_selector_arrow(0x15e,1);
    if (DAT_800a31bc == 0) {
      puVar5 = &DAT_800a3080;
    }
    else {
      puVar5 = &DAT_800a307c;
    }
    CE_Remap_text(puVar5,0x138,0x3e,DAT_80191ad5 == 0);
  }
  ppuVar11 = &PTR_DAT_800a3158;
  iVar12 = 0x52;
  uVar7 = 0;
  do {
    uVar8 = uVar7 + 1;
    CE_Remap_text(*ppuVar11,0x5e,iVar12,DAT_80191ad5 == uVar8);
    if (DAT_800a31c8 == 0) {
      uVar4 = CE_Remap_shown(uVar7);
      CE_Remap_value(uVar4,0x138,iVar12,DAT_80191ad5 == uVar8);
    }
    ppuVar11 = ppuVar11 + 1;
    iVar12 = iVar12 + 0x14;
    uVar7 = uVar8;
  } while (uVar8 != 4);
  if (DAT_800a31c8 == 0) {
    CE_Remap_text(s_RESET_TO_DEFAULT_800a308c,0x5e,0xa2,DAT_80191ad5 == 5);
    CE_Remap_text(s_APPLY_800a30a0,0x5e,0xb6,DAT_80191ad5 == 6);
    if (DAT_800a31c8 != 0) goto LAB_800a2df8;
  }
  else {
LAB_800a2df8:
    if (DAT_800a31c0 != 0) {
      CE_Remap_dot(((DAT_800a31c4 + -1) / 6) * 0x74 + 0xe6,((DAT_800a31c4 + -1) % 6) * 0x11 + 0x39);
      iVar12 = 0;
      iVar9 = 1;
      do {
        iVar10 = iVar9 + 1;
        CE_Remap_value(iVar9,(iVar12 / 6) * 0x74 + 0xf8,(iVar12 % 6) * 0x11 + 0x3a,
                       DAT_800a31c4 == iVar9);
        iVar12 = iVar9;
        iVar9 = iVar10;
      } while (iVar10 != 0xc);
    }
  }
  func_0x800963d0();
  if (DAT_800a31b8 == 0) {
    if (DAT_800a31b4 == 1) {
      pcVar6 = s_SAVED_800a30b4;
    }
    else if (DAT_800a31b4 == 2) {
      pcVar6 = s_NO_MEMORY_CARD_800a30bc;
    }
    else {
      if (DAT_800a31b4 != 3) goto LAB_800a2f50;
      pcVar6 = s_SAVE_FAILED_800a30cc;
    }
  }
  else {
    pcVar6 = s_SAVING____800a30a8;
  }
  CE_Remap_text(pcVar6,0xfa,0xb6,0);
LAB_800a2f50:
  CE_MenuHelpSprite(0x11a,0xcd,0x14,0xe,0x8009bf30,0,0);
  CE_MenuHelpSprite(0x132,0xd1,0x2c,8,0x8009bf60,0,0);
  CE_MenuHelpSprite(0x166,0xcd,0x14,0xe,0x8009bf30,0x1c,0x80);
  CE_MenuHelpSprite(0x17e,0xd1,0x5c,8,0x8009c0e0,0,0);
  DAT_80191ab8 = 0;
  return;
}


