
/* WARNING: Removing unreachable block (ram,0x800a2da8) */
/* WARNING: Removing unreachable block (ram,0x800a2df0) */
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
  if (DAT_800a31a0 != 0) {
    puVar3 = _DAT_80052e10 + 2;
    *_DAT_80052e10 = *_DAT_8006ee88 & 0xffffff | 0x1000000;
    _DAT_80052e10 = puVar3;
    puVar1[1] = 0x1000000;
    *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
    DAT_800a31a0 = 0;
  }
  CE_Remap_dot(0x48,(uint)DAT_80191ad5 * 0x14 + 0x3c);
  CE_Remap_text(s_PLAYER_800a306c,0x5e,0x3e,DAT_80191ad5 == 0);
  if (DAT_800a31b8 == 0) {
    CE_Remap_value_part_0(7,0x118,0x3e);
    CE_Remap_value_part_0(5,0x15e,0x3e);
    if (DAT_800a31ac == 0) {
      puVar6 = &DAT_800a3068;
    }
    else {
      puVar6 = &DAT_800a3064;
    }
    CE_Remap_text(puVar6,0x138,0x3e,DAT_80191ad5 == 0);
  }
  ppuVar12 = &PTR_DAT_800a3148;
  iVar13 = 0x52;
  uVar5 = 0;
  do {
    uVar9 = uVar5 + 1;
    CE_Remap_text(*ppuVar12,0x5e,iVar13,DAT_80191ad5 == uVar9);
    if (DAT_800a31b8 == 0) {
      uVar4 = CE_Remap_shown(uVar5);
      CE_Remap_value(uVar4,0x138,iVar13,DAT_80191ad5 == uVar9);
    }
    ppuVar12 = ppuVar12 + 1;
    iVar13 = iVar13 + 0x14;
    uVar5 = uVar9;
  } while (uVar9 != 4);
  if (DAT_800a31b8 == 0) {
    CE_Remap_text(s_RESET_TO_DEFAULT_800a3074,0x5e,0xa2,DAT_80191ad5 == 5);
    CE_Remap_text(s_APPLY_800a3088,0x5e,0xb6,DAT_80191ad5 == 6);
    if (DAT_800a31b8 != 0) goto LAB_800a2d84;
  }
  else {
LAB_800a2d84:
    if (DAT_800a31b0 != 0) {
      CE_Remap_dot(((DAT_800a31b4 + -1) / 6) * 0x74 + 0xe6,((DAT_800a31b4 + -1) % 6) * 0x11 + 0x39);
      iVar13 = 0;
      iVar10 = 1;
      do {
        iVar11 = iVar10 + 1;
        CE_Remap_value(iVar10,(iVar13 / 6) * 0x74 + 0xf8,(iVar13 % 6) * 0x11 + 0x3a,
                       DAT_800a31b4 == iVar10);
        iVar13 = iVar10;
        iVar10 = iVar11;
      } while (iVar11 != 0xc);
    }
  }
  func_0x800963d0();
  if (DAT_800a31a8 == 0) {
    if (DAT_800a31a4 == 1) {
      pcVar7 = s_SAVED_800a309c;
    }
    else if (DAT_800a31a4 == 2) {
      pcVar7 = s_NO_MEMORY_CARD_800a30a4;
    }
    else if (DAT_800a31a4 == 3) {
      pcVar7 = s_SAVE_FAILED_800a30b4;
    }
    else {
      if (DAT_800a31b8 != 0) goto LAB_800a2edc;
      pcVar8 = CE_MenuUpdateEntry;
      uVar9 = (uint)DAT_800a319c;
      uVar5 = CE_Remap_stored(0);
      if (uVar9 == uVar5) {
        uVar9 = (uint)*(ushort *)(pcVar8 + 0x319e);
        uVar5 = CE_Remap_stored(1);
        if (uVar9 == uVar5) goto LAB_800a2edc;
      }
      pcVar7 = s_UNSAVED_800a30c0;
    }
  }
  else {
    pcVar7 = s_SAVING____800a3090;
  }
  CE_Remap_text(pcVar7,0xfa,0xb6,0);
LAB_800a2edc:
  CE_MenuHelpSprite(0x11a,0xcd,0x14,0xe,0x8009bf30,0,0);
  CE_MenuHelpSprite(0x132,0xd1,0x2c,8,0x8009bf60,0,0);
  CE_MenuHelpSprite(0x166,0xcd,0x14,0xe,0x8009bf30,0x1c,0x80);
  CE_MenuHelpSprite(0x17e,0xd1,0x5c,8,0x8009c0e0,0,0);
  DAT_80191ab8 = 0;
  return;
}


