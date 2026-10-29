
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapDispatch(code *UNRECOVERED_JUMPTABLE)

{
  undefined2 uVar1;
  uint *puVar2;
  uint *puVar3;
  byte bVar4;
  uint *puVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  
  uVar9 = DAT_800a0980;
  if (DAT_8009e58c != 6) {
    uVar8 = (uint)DAT_8009e58c;
    if (uVar8 == 0) {
                    /* WARNING: Could not recover jumptable at 0x800a0648. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)();
      return;
    }
    DAT_80191ab8 = '\x06';
    if (uVar8 - 1 < 3) {
      DAT_80191ab8 = DAT_8009e58c + 2;
    }
    iVar12 = uVar8 * 8;
    uVar1 = *(undefined2 *)(&DAT_800a3f04 + iVar12);
    if (uVar8 != DAT_800a0980) {
      iVar10 = *(int *)(&DAT_800a3f00 + iVar12);
      func_0x80048234(iVar10 + 0xc,iVar10 + 0x14);
      func_0x80048234(iVar10 + 0x38,iVar10 + 0x40);
      DAT_800a0980 = uVar8;
    }
    func_0x800979c8(0x80,0x80,0x80,0x30,0x1b,0,0,0x7ffc,uVar1,
                    *(undefined2 *)(&DAT_800a3f06 + iVar12),uVar1,0x19,0x1f,0,0,_DAT_8006ee88);
    puVar3 = _DAT_8006ee88;
    puVar2 = _DAT_80052e10;
    if (uVar8 != uVar9) {
      puVar5 = _DAT_80052e10 + 2;
      *_DAT_80052e10 = *_DAT_8006ee88 & 0xffffff | 0x1000000;
      _DAT_80052e10 = puVar5;
      puVar2[1] = 0x1000000;
      *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
    }
    bVar4 = DAT_80191ad5;
    if (uVar8 == 2) {
      DAT_80191ad5 = DAT_80191ad5 - 1;
      func_0x80095e90(0);
      uVar9 = 1;
      puVar11 = (undefined4 *)0x8009e5d8;
      DAT_80191ad5 = bVar4;
    }
    else {
      func_0x80095e90(0);
      puVar11 = (undefined4 *)(uVar8 * 0x14 + -0x7ff61a54);
      uVar9 = 0;
      DAT_80191ad5 = bVar4;
      if (uVar8 == 5) {
        puVar11 = (undefined4 *)0x8009e614;
        uVar9 = 1;
      }
    }
    do {
      while( true ) {
        uVar7 = 6;
        if (DAT_80191ad5 != uVar9) {
          uVar7 = 5;
        }
        func_0x8001f970(0x80,0x80,0x80,0x5e,(uVar9 - (DAT_8009e58c == 2)) * 0x1c + 0x3e,uVar7,0,1,
                        *puVar11);
        uVar9 = uVar9 + 1;
        if (uVar9 == 3) goto LAB_800a08a0;
        if (uVar8 == 5) break;
LAB_800a0970:
        puVar11 = puVar11 + 1;
      }
      if (uVar9 != 2) {
        uVar9 = 1;
        goto LAB_800a0970;
      }
      puVar11 = puVar11 + 1;
    } while ((DAT_8004f687 & 0x10) != 0);
LAB_800a08a0:
    func_0x800963d0();
    CE_MenuHelpSprite(0x11a,0xcd,0x14,0xe,0x8009bf30,0,0);
    CE_MenuHelpSprite(0x132,0xd1,0x2c,8,0x8009bf60,0,0);
    CE_MenuHelpSprite(0x166,0xcd,0x14,0xe,0x8009bf30,0x1c,0x80);
    CE_MenuHelpSprite(0x17e,0xd1,0x5c,8,0x8009c0e0,0,0);
    DAT_80191ab8 = 0;
    return;
  }
  func_0x800979c8(0x80,0x80,0x80,0x30,0x1b,0,0,0x7ffc,0xfc,0x19,0xfc,0x19,0x1f,0,0,_DAT_8006ee88);
  puVar3 = _DAT_8006ee88;
  puVar2 = _DAT_80052e10;
  if (DAT_800a3270 != 0) {
    puVar5 = _DAT_80052e10 + 2;
    *_DAT_80052e10 = *_DAT_8006ee88 & 0xffffff | 0x1000000;
    _DAT_80052e10 = puVar5;
    puVar2[1] = 0x1000000;
    *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
    DAT_800a3270 = 0;
  }
  iVar12 = 0xb4;
  if (DAT_80191ad5 != 5) {
    iVar12 = (uint)DAT_80191ad5 * 0x14 + 0x3c;
  }
  CE_Remap_dot(0x48,iVar12);
  CE_Remap_text(0x800a3154,0x5e,0x3e,DAT_80191ad5 == 0);
  if (DAT_800a3288 == 0) {
    CE_Remap_selector_arrow(0x120,0);
    CE_Remap_selector_arrow(0x15e,1);
    if (DAT_800a327c == 0) {
      uVar7 = 0x800a3150;
    }
    else {
      uVar7 = 0x800a314c;
    }
    CE_Remap_text(uVar7,0x138,0x3e,DAT_80191ad5 == 0);
  }
  puVar11 = (undefined4 *)0x800a3218;
  iVar12 = 0x52;
  uVar9 = 0;
  do {
    uVar8 = uVar9 + 1;
    CE_Remap_text(*puVar11,0x5e,iVar12,DAT_80191ad5 == uVar8);
    if (DAT_800a3288 == 0) {
      uVar7 = CE_Remap_shown(uVar9);
      CE_Remap_value(uVar7,0x138,iVar12,DAT_80191ad5 == uVar8);
    }
    puVar11 = puVar11 + 1;
    iVar12 = iVar12 + 0x14;
    uVar9 = uVar8;
  } while (uVar8 != 4);
  CE_Remap_text(0x800a315c,0x5e,0xb6,DAT_80191ad5 == 5);
  if ((DAT_800a3288 != 0) && (DAT_800a3280 != 0)) {
    uVar9 = (uint)DAT_80191ad5;
    if (iRam800a3284 < 4) {
      iVar12 = uVar9 * 0x12 + 0x27;
      uVar7 = 0xee;
      iVar10 = 1;
    }
    else if (iRam800a3284 < 8) {
      iVar12 = uVar9 * 0x12 + 0x27;
      iVar10 = 4;
      uVar7 = 0x162;
    }
    else {
      iVar12 = uVar9 * 0x12 + 0x27;
      uVar7 = 0x1a2;
      iVar10 = 8;
    }
    CE_Remap_dot(uVar7,(iRam800a3284 - iVar10) * 0xe + iVar12);
    iVar12 = 1;
    do {
      uVar9 = (uint)DAT_80191ad5;
      if (iVar12 < 4) {
        iVar6 = uVar9 * 0x12 + 0x28;
        uVar7 = 0x100;
        iVar10 = 1;
      }
      else if (iVar12 < 8) {
        iVar6 = uVar9 * 0x12 + 0x28;
        uVar7 = 0x174;
        iVar10 = 4;
      }
      else {
        iVar6 = uVar9 * 0x12 + 0x28;
        uVar7 = 0x1b4;
        iVar10 = 8;
      }
      CE_Remap_value(iVar12,uVar7,(iVar12 - iVar10) * 0xe + iVar6,iRam800a3284 == iVar12);
      iVar12 = iVar12 + 1;
    } while (iVar12 != 0xc);
  }
  func_0x800963d0();
  if (DAT_800a3288 == 0) {
    if (DAT_800a3278 == 0) {
      if (DAT_800a3274 == 2) {
        uVar7 = 0x800a317c;
      }
      else {
        if (DAT_800a3274 != 3) goto code_r0x800a2fc0;
        uVar7 = 0x800a318c;
      }
    }
    else {
      uVar7 = 0x800a3170;
    }
    CE_Remap_text(uVar7,0x5e,0xa2,0);
  }
code_r0x800a2fc0:
  CE_MenuHelpSprite(0x11a,0xcd,0x14,0xe,0x8009bf30,0,0);
  CE_MenuHelpSprite(0x132,0xd1,0x2c,8,0x8009bf60,0,0);
  CE_MenuHelpSprite(0x166,0xcd,0x14,0xe,0x8009bf30,0x1c,0x80);
  CE_MenuHelpSprite(0x17e,0xd1,0x5c,8,0x8009c0e0,0,0);
  DAT_80191ab8 = 0;
  return;
}


