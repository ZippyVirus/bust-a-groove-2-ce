
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapDispatch(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined *puVar6;
  uint uVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  undefined **ppuVar12;
  
  if (DAT_8009e58c != '\x06') {
    FUN_800a05e8();
    return;
  }
  func_0x800979c8(0x80,0x80,0x80,0x30,0x1b,0,0,0x7ffc,0xfc,0x19,0xfc,0x19,0x1f,0,0,_DAT_8006ee88);
  puVar2 = _DAT_8006ee88;
  puVar1 = _DAT_80052e10;
  if (DAT_800a3270 != 0) {
    puVar3 = _DAT_80052e10 + 2;
    *_DAT_80052e10 = *_DAT_8006ee88 & 0xffffff | 0x1000000;
    _DAT_80052e10 = puVar3;
    puVar1[1] = 0x1000000;
    *puVar2 = *puVar2 & 0xff000000 | (uint)puVar1 & 0xffffff;
    DAT_800a3270 = 0;
  }
  iVar9 = 0xb4;
  if (DAT_80191ad5 != 5) {
    iVar9 = (uint)DAT_80191ad5 * 0x14 + 0x3c;
  }
  CE_Remap_dot(0x48,iVar9);
  CE_Remap_text(s_PLAYER_800a3154,0x5e,0x3e,DAT_80191ad5 == 0);
  if (DAT_800a3288 == 0) {
    CE_Remap_selector_arrow(0x120,0);
    CE_Remap_selector_arrow(0x15e,1);
    if (DAT_800a327c == 0) {
      puVar6 = &DAT_800a3150;
    }
    else {
      puVar6 = &DAT_800a314c;
    }
    CE_Remap_text(puVar6,0x138,0x3e,DAT_80191ad5 == 0);
  }
  ppuVar12 = &PTR_DAT_800a3218;
  iVar9 = 0x52;
  uVar7 = 0;
  do {
    uVar11 = uVar7 + 1;
    CE_Remap_text(*ppuVar12,0x5e,iVar9,DAT_80191ad5 == uVar11);
    if (DAT_800a3288 == 0) {
      uVar4 = CE_Remap_shown(uVar7);
      CE_Remap_value(uVar4,0x138,iVar9,DAT_80191ad5 == uVar11);
    }
    ppuVar12 = ppuVar12 + 1;
    iVar9 = iVar9 + 0x14;
    uVar7 = uVar11;
  } while (uVar11 != 4);
  CE_Remap_text(s_RESET_TO_DEFAULT_800a315c,0x5e,0xb6,DAT_80191ad5 == 5);
  if ((DAT_800a3288 != 0) && (DAT_800a3280 != 0)) {
    uVar7 = (uint)DAT_80191ad5;
    if (DAT_800a3284 < 4) {
      iVar9 = uVar7 * 0x14 + 0x25;
      uVar4 = 0xe6;
      iVar10 = 1;
    }
    else if (DAT_800a3284 < 8) {
      iVar9 = uVar7 * 0x14 + 0x25;
      iVar10 = 4;
      uVar4 = 0x15a;
    }
    else {
      iVar9 = uVar7 * 0x14 + 0x25;
      uVar4 = 0x19a;
      iVar10 = 8;
    }
    CE_Remap_dot(uVar4,(DAT_800a3284 - iVar10) * 0xe + iVar9);
    iVar9 = 1;
    do {
      uVar7 = (uint)DAT_80191ad5;
      if (iVar9 < 4) {
        iVar5 = uVar7 * 0x14 + 0x26;
        uVar4 = 0xf8;
        iVar10 = 1;
      }
      else if (iVar9 < 8) {
        iVar5 = uVar7 * 0x14 + 0x26;
        uVar4 = 0x16c;
        iVar10 = 4;
      }
      else {
        iVar5 = uVar7 * 0x14 + 0x26;
        uVar4 = 0x1ac;
        iVar10 = 8;
      }
      CE_Remap_value(iVar9,uVar4,(iVar9 - iVar10) * 0xe + iVar5,DAT_800a3284 == iVar9);
      iVar9 = iVar9 + 1;
    } while (iVar9 != 0xc);
  }
  func_0x800963d0();
  if (DAT_800a3288 == 0) {
    if (DAT_800a3278 == 0) {
      if (DAT_800a3274 == 2) {
        pcVar8 = s_NO_MEMORY_CARD_800a317c;
      }
      else {
        if (DAT_800a3274 != 3) goto LAB_800a2fc0;
        pcVar8 = s_SAVE_FAILED_800a318c;
      }
    }
    else {
      pcVar8 = s_SAVING____800a3170;
    }
    CE_Remap_text(pcVar8,0x5e,0xa2,0);
  }
LAB_800a2fc0:
  CE_MenuHelpSprite(0x11a,0xcd,0x14,0xe,0x8009bf30,0,0);
  CE_MenuHelpSprite(0x132,0xd1,0x2c,8,0x8009bf60,0,0);
  CE_MenuHelpSprite(0x166,0xcd,0x14,0xe,0x8009bf30,0x1c,0x80);
  CE_MenuHelpSprite(0x17e,0xd1,0x5c,8,0x8009c0e0,0,0);
  DAT_80191ab8 = 0;
  return;
}


