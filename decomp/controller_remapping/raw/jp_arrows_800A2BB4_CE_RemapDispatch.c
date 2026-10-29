
/* WARNING: Removing unreachable block (ram,0x800a2e20) */
/* WARNING: Removing unreachable block (ram,0x800a2e68) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapDispatch(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined *puVar6;
  char *pcVar7;
  code *pcVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  undefined **ppuVar12;
  int iVar13;
  
  if (DAT_8009e58c != '\x06') {
    FUN_800a05e8();
    return;
  }
  func_0x800979c8(0x80,0x80,0x80,0x30,0x1b,0,0,0x7ffc,0xfc,0x19,0xfc,0x19,0x1f,0,0,_DAT_8006ee88);
  puVar2 = _DAT_8006ee88;
  puVar1 = _DAT_80052e10;
  if (DAT_800a3218 != 0) {
    puVar3 = _DAT_80052e10 + 2;
    *_DAT_80052e10 = *_DAT_8006ee88 & 0xffffff | 0x1000000;
    _DAT_80052e10 = puVar3;
    puVar1[1] = 0x1000000;
    *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
    DAT_800a3218 = 0;
  }
  CE_Remap_dot(0x48,(uint)DAT_80191ad5 * 0x14 + 0x3c);
  CE_Remap_text(s_PLAYER_800a30e4,0x5e,0x3e,DAT_80191ad5 == 0);
  if (DAT_800a3230 == 0) {
    CE_Remap_selector_arrow(0x120,0);
    CE_Remap_selector_arrow(0x15e,1);
    if (DAT_800a3224 == 0) {
      puVar6 = &DAT_800a30e0;
    }
    else {
      puVar6 = &DAT_800a30dc;
    }
    CE_Remap_text(puVar6,0x138,0x3e,DAT_80191ad5 == 0);
  }
  ppuVar12 = &PTR_DAT_800a31c0;
  iVar13 = 0x52;
  uVar5 = 0;
  do {
    uVar9 = uVar5 + 1;
    CE_Remap_text(*ppuVar12,0x5e,iVar13,DAT_80191ad5 == uVar9);
    if (DAT_800a3230 == 0) {
      uVar4 = CE_Remap_shown(uVar5);
      CE_Remap_value(uVar4,0x138,iVar13,DAT_80191ad5 == uVar9);
    }
    ppuVar12 = ppuVar12 + 1;
    iVar13 = iVar13 + 0x14;
    uVar5 = uVar9;
  } while (uVar9 != 4);
  if (DAT_800a3230 == 0) {
    CE_Remap_text(s_RESET_TO_DEFAULT_800a30ec,0x5e,0xa2,DAT_80191ad5 == 5);
    CE_Remap_text(s_APPLY_800a3100,0x5e,0xb6,DAT_80191ad5 == 6);
    if (DAT_800a3230 != 0) goto LAB_800a2dfc;
  }
  else {
LAB_800a2dfc:
    if (DAT_800a3228 != 0) {
      CE_Remap_dot(((DAT_800a322c + -1) / 6) * 0x74 + 0xe6,((DAT_800a322c + -1) % 6) * 0x11 + 0x39);
      iVar13 = 0;
      iVar10 = 1;
      do {
        iVar11 = iVar10 + 1;
        CE_Remap_value(iVar10,(iVar13 / 6) * 0x74 + 0xf8,(iVar13 % 6) * 0x11 + 0x3a,
                       DAT_800a322c == iVar10);
        iVar13 = iVar10;
        iVar10 = iVar11;
      } while (iVar11 != 0xc);
    }
  }
  func_0x800963d0();
  if (DAT_800a3220 == 0) {
    if (DAT_800a321c == 1) {
      pcVar7 = s_SAVED_800a3114;
    }
    else if (DAT_800a321c == 2) {
      pcVar7 = s_NO_MEMORY_CARD_800a311c;
    }
    else if (DAT_800a321c == 3) {
      pcVar7 = s_SAVE_FAILED_800a312c;
    }
    else {
      if (DAT_800a3230 != 0) goto LAB_800a2f54;
      pcVar8 = CE_MenuUpdateEntry;
      uVar9 = (uint)DAT_800a3214;
      uVar5 = CE_Remap_stored(0);
      if (uVar9 == uVar5) {
        uVar9 = (uint)*(ushort *)(pcVar8 + 0x3216);
        uVar5 = CE_Remap_stored(1);
        if (uVar9 == uVar5) goto LAB_800a2f54;
      }
      pcVar7 = s_UNSAVED_800a3138;
    }
  }
  else {
    pcVar7 = s_SAVING____800a3108;
  }
  CE_Remap_text(pcVar7,0xfa,0xb6,0);
LAB_800a2f54:
  CE_MenuHelpSprite(0x11a,0xcd,0x14,0xe,0x8009bf30,0,0);
  CE_MenuHelpSprite(0x132,0xd1,0x2c,8,0x8009bf60,0,0);
  CE_MenuHelpSprite(0x166,0xcd,0x14,0xe,0x8009bf30,0x1c,0x80);
  CE_MenuHelpSprite(0x17e,0xd1,0x5c,8,0x8009c0e0,0,0);
  DAT_80191ab8 = 0;
  return;
}


