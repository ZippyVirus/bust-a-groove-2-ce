
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapUpdate(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined *puVar4;
  undefined2 uVar5;
  int iVar6;
  byte bVar7;
  undefined1 extraout_v1;
  uint uVar8;
  undefined4 uVar9;
  undefined1 *puVar10;
  byte *pbVar11;
  code *pcVar12;
  undefined1 local_30 [8];
  
  uVar2 = _DAT_8005fd6a | _DAT_8005fd62;
  if ((((DAT_8009e58c == '\x01') && (DAT_80191ad5 == 2)) && (_DAT_80191be4 == 0)) &&
     ((uVar2 & 0x840) != 0)) {
    if (DAT_800a31bc == 0) {
      DAT_800a31bc = 6;
      func_0x8009636c();
      CE_Remap_sound(0x201);
      CE_Remap_block();
      goto LAB_800a23f8;
    }
CE_RemapUpdate:
    iVar6 = func_0x8009638c();
    puVar4 = PTR_LAB_800a3f08;
    if (iVar6 != 0) {
      if (DAT_800a31bc == 6) {
        func_0x80048234(&DAT_800a3140,&DAT_800a1014);
        func_0x80048234(&DAT_800a3138,&DAT_800a1040);
        func_0x80048234(&DAT_800a7acc,&DAT_800a7ad4);
        func_0x80048234(&DAT_800a7b98,&DAT_800a7ba0);
        DAT_800a319c = CE_Remap_stored(0);
        pcVar12 = CE_MenuUpdateEntry;
        uVar5 = CE_Remap_stored(1);
        *(undefined2 *)(pcVar12 + 0x319e) = uVar5;
        DAT_800a31ac = 0;
        DAT_800a31a4 = 0;
        DAT_800a31a8 = 0;
        DAT_800a31b0 = 0;
        DAT_800a31b8 = 0;
        DAT_800a31a0 = 1;
      }
      else {
        func_0x80048234(PTR_LAB_800a3f08 + 0xc,PTR_LAB_800a3f08 + 0x14);
        func_0x80048234(puVar4 + 0x38,puVar4 + 0x40);
      }
      DAT_8009e58c = (char)DAT_800a31bc;
      DAT_80191ad5 = (DAT_800a31bc != 6) << 1;
      DAT_800a31bc = 0;
      DAT_80191ab8 = 3;
      _DAT_80191b50 = 2;
      _DAT_80191b54 = 0;
    }
  }
  else {
LAB_800a23f8:
    if (DAT_800a31bc != 0) goto CE_RemapUpdate;
  }
  if (DAT_8009e58c != '\x06') {
    if (DAT_800a31bc != 0) {
      CE_Remap_block();
    }
    FUN_800a047c();
    return;
  }
  uVar9 = DAT_800a31a4;
  if (DAT_800a31a8 == 2) {
    uVar5 = *(undefined2 *)(DAT_800a37e0 + 0x12);
    DAT_800a31a8 = 0;
    uVar1 = *(undefined2 *)(DAT_800a37e0 + 0x14);
    iVar6 = func_0x80023d90(0);
    uVar3 = DAT_800a319c;
    uVar9 = 2;
    if (iVar6 == 0) {
      iVar6 = 0;
      do {
        pbVar11 = &DAT_800a3130 + iVar6;
        puVar10 = local_30 + iVar6;
        iVar6 = iVar6 + 1;
        *puVar10 = *(undefined1 *)(DAT_800a37e0 + (uint)*pbVar11);
      } while (iVar6 != 7);
      *(char *)(DAT_800a37e0 + 0x3f) = (char)DAT_800a319c;
      *(char *)(DAT_800a37e0 + 0x40) = (char)((ushort)uVar3 >> 8);
      uVar3 = DAT_800a319e;
      *(char *)(DAT_800a37e0 + 0x92) = (char)DAT_800a319e;
      *(char *)(DAT_800a37e0 + 0x93) = (char)((ushort)uVar3 >> 8);
      *(undefined1 *)(DAT_800a37e0 + 0x91) = 2;
      *(undefined1 *)(DAT_800a37e0 + 0x10) = DAT_8005e6b8;
      *(ushort *)(DAT_800a37e0 + 0x12) = (ushort)DAT_8008a332;
      *(undefined2 *)(DAT_800a37e0 + 0x14) = _DAT_8006efa8;
      iVar6 = func_0x80023e3c(0);
      if (iVar6 == 0) {
        *(undefined1 *)(DAT_800a37e4 + 0x3f) = *(undefined1 *)(DAT_800a37e0 + 0x3f);
        *(undefined1 *)(DAT_800a37e4 + 0x40) = *(undefined1 *)(DAT_800a37e0 + 0x40);
        *(undefined1 *)(DAT_800a37e4 + 0x92) = *(undefined1 *)(DAT_800a37e0 + 0x92);
        iVar6 = DAT_800a37e4;
        *(undefined1 *)(DAT_800a37e4 + 0x93) = *(undefined1 *)(DAT_800a37e0 + 0x93);
        *(undefined1 *)(iVar6 + 0x91) = 2;
        DAT_800a31a4 = 1;
        CE_Remap_sound(0x201);
        uVar9 = DAT_800a31a4;
      }
      else {
        iVar6 = 0;
        do {
          pbVar11 = &DAT_800a3130 + iVar6;
          puVar10 = local_30 + iVar6;
          iVar6 = iVar6 + 1;
          *(undefined1 *)(DAT_800a37e0 + (uint)*pbVar11) = *puVar10;
        } while (iVar6 != 7);
        *(undefined2 *)(DAT_800a37e0 + 0x12) = uVar5;
        *(undefined2 *)(DAT_800a37e0 + 0x14) = uVar1;
        uVar9 = 3;
      }
    }
  }
  DAT_800a31a4 = uVar9;
  if ((DAT_800a31bc != 0) || (pcVar12 = CE_MenuUpdateEntry, _DAT_80191be4 != 0)) goto LAB_800a286c;
  bVar7 = DAT_80191ad5;
  if (DAT_800a31b8 == 0) {
    if ((uVar2 & 0x10) != 0) {
      DAT_800a31bc = 1;
      func_0x8009636c();
      goto LAB_800a2738;
    }
    iVar6 = DAT_800a31b4;
    if ((uVar2 & 0x1000) == 0) {
      if ((uVar2 & 0x4000) == 0) {
        if ((DAT_80191ad5 == 0) && ((uVar2 & 0xa840) != 0)) {
          DAT_800a31ac = DAT_800a31ac ^ 1;
          DAT_800a31a4 = 0;
          goto LAB_800a2780;
        }
        iVar6 = -0x7fe70000;
        if ((uVar2 & 0x840) == 0) goto LAB_800a286c;
        if (DAT_80191ad5 == 5) {
          (&DAT_800a319c)[DAT_800a31ac] = 0;
          DAT_800a31a4 = 4;
          goto LAB_800a2738;
        }
        if (DAT_80191ad5 == 6) {
          DAT_800a31a8 = 1;
          DAT_800a31a4 = 0;
          goto LAB_800a286c;
        }
        if ((DAT_80191ad5 == 0) || (4 < DAT_80191ad5)) goto LAB_800a286c;
        DAT_800a31b4 = CE_Remap_shown(DAT_80191ad5 - 1);
        DAT_800a31b0 = 0;
        *(undefined4 *)(pcVar12 + 0x31b8) = 1;
        *(undefined4 *)(iVar6 + 0x1abc) = 0xe4;
        *(undefined4 *)(iVar6 + 0x1ac0) = 0x34;
        *(undefined4 *)(iVar6 + 0x1ac8) = 0;
        *(undefined4 *)(iVar6 + 0x1ac4) = 0;
        *(undefined4 *)(iVar6 + 0x1acc) = 0xf0;
        *(undefined4 *)(iVar6 + 0x1ad0) = 0x6e;
        *(undefined1 *)(iVar6 + 0x1ad4) = 0;
        *(undefined4 *)(iVar6 + 0x1af0) = 1;
        *(undefined4 *)(iVar6 + 0x1af4) = 0;
        *(undefined4 *)(iVar6 + 0x1af8) = 0x10;
        *(undefined4 *)(iVar6 + 0x1afc) = 8;
        uVar9 = 0x201;
      }
      else {
        bVar7 = 0;
        if (DAT_80191ad5 < 6) {
          bVar7 = DAT_80191ad5 + 1;
        }
        uVar9 = 0x200;
        DAT_80191ad5 = bVar7;
      }
    }
    else {
      bVar7 = 6;
      if (DAT_80191ad5 != 0) {
        bVar7 = DAT_80191ad5 - 1;
      }
LAB_800a2780:
      DAT_80191ad5 = bVar7;
      DAT_800a31b4 = iVar6;
      uVar9 = 0x200;
    }
  }
  else {
    if (DAT_800a31b0 == 0) goto LAB_800a286c;
    if ((uVar2 & 0x10) == 0) {
      if ((uVar2 & 0x840) == 0) {
        if ((uVar2 & 0x1000) == 0) {
          if ((uVar2 & 0x4000) == 0) {
            if ((uVar2 & 0xa000) == 0) goto LAB_800a286c;
            if (DAT_800a31b4 < 7) {
              if (5 < DAT_800a31b4) {
                DAT_800a31b4 = 5;
              }
              iVar6 = DAT_800a31b4 + 6;
            }
            else {
              iVar6 = DAT_800a31b4 + -6;
            }
          }
          else {
            iVar6 = 1;
            if (DAT_800a31b4 != 0xb) {
              iVar6 = DAT_800a31b4 + 1;
            }
          }
        }
        else {
          iVar6 = 0xb;
          if (DAT_800a31b4 != 1) {
            iVar6 = DAT_800a31b4 + -1;
          }
        }
        goto LAB_800a2780;
      }
      uVar8 = (DAT_80191ad5 - 1) * 4;
      (&DAT_800a319c)[DAT_800a31ac] =
           ~(ushort)(0xf << (uVar8 & 0x1f)) & (&DAT_800a319c)[DAT_800a31ac] |
           (ushort)(DAT_800a31b4 << (uVar8 & 0x1f));
      DAT_800a31a4 = 0;
    }
    DAT_800a31b8 = 0;
LAB_800a2738:
    uVar9 = 0x201;
  }
  CE_Remap_sound(uVar9);
LAB_800a286c:
  CE_Remap_block();
  DAT_80191ab8 = extraout_v1;
  func_0x80092828();
  if (DAT_800a31a8 == 1) {
    DAT_800a31a8 = 2;
  }
  return;
}


