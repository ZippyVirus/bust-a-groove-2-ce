
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapUpdate(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined *puVar3;
  byte bVar4;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  undefined1 extraout_v1;
  undefined4 uVar9;
  undefined1 *puVar10;
  byte *pbVar11;
  code *pcVar12;
  uint uVar13;
  ushort uVar14;
  undefined1 local_30 [12];
  
  uVar14 = _DAT_8005fd6a | _DAT_8005fd62;
  if ((((DAT_8009e58c == '\x01') && (DAT_80191ad5 == 2)) && (_DAT_80191be4 == 0)) &&
     ((uVar14 & 0x840) != 0)) {
    if (DAT_800a328c == 0) {
      DAT_800a328c = 6;
      func_0x8009636c();
      CE_Remap_sound(0x201);
      CE_Remap_block();
      goto LAB_800a2458;
    }
LAB_800a23d0:
    iVar6 = func_0x8009638c();
    puVar3 = PTR_LAB_800a3f08;
    if (iVar6 != 0) {
      if (DAT_800a328c == 6) {
        func_0x80048234(&DAT_800a3210,&DAT_800a1014);
        func_0x80048234(&DAT_800a3208,&DAT_800a1040);
        func_0x80048234(&DAT_800a7acc,&DAT_800a7ad4);
        func_0x80048234(&DAT_800a7b98,&DAT_800a7ba0);
        func_0x80048234(&DAT_800a360c,&DAT_800a3614);
        func_0x80048234(&DAT_800a3638,&DAT_800a3640);
        DAT_800a326c = CE_Remap_stored(0);
        pcVar12 = CE_MenuUpdateEntry;
        uVar5 = CE_Remap_stored(1);
        *(undefined2 *)(pcVar12 + 0x326e) = uVar5;
        DAT_800a327c = 0;
        DAT_800a3274 = 0;
        DAT_800a3278 = 0;
        DAT_800a3280 = 0;
        DAT_800a3288 = 0;
        DAT_800a3270 = 1;
      }
      else {
        func_0x80048234(PTR_LAB_800a3f08 + 0xc,PTR_LAB_800a3f08 + 0x14);
        func_0x80048234(puVar3 + 0x38,puVar3 + 0x40);
      }
      DAT_8009e58c = (char)DAT_800a328c;
      DAT_80191ad5 = (DAT_800a328c != 6) << 1;
      DAT_800a328c = 0;
      DAT_80191ab8 = 3;
      _DAT_80191b50 = 2;
      _DAT_80191b54 = 0;
    }
  }
  else {
LAB_800a2458:
    if (DAT_800a328c != 0) goto LAB_800a23d0;
  }
  if (DAT_8009e58c != '\x06') {
    if (DAT_800a328c != 0) {
      CE_Remap_block();
    }
    FUN_800a047c();
    return;
  }
  iVar6 = DAT_800a3278;
  if (DAT_800a3278 == 2) {
    uVar5 = *(undefined2 *)(DAT_800a37e0 + 0x12);
    DAT_800a3278 = 0;
    uVar1 = *(undefined2 *)(DAT_800a37e0 + 0x14);
    iVar7 = func_0x80023d90(0);
    uVar14 = DAT_800a326c;
    if (iVar7 == 0) {
      iVar6 = 0;
      do {
        pbVar11 = &DAT_800a3200 + iVar6;
        puVar10 = local_30 + iVar6;
        iVar6 = iVar6 + 1;
        *puVar10 = *(undefined1 *)(DAT_800a37e0 + (uint)*pbVar11);
      } while (iVar6 != 7);
      *(char *)(DAT_800a37e0 + 0x3f) = (char)DAT_800a326c;
      *(char *)(DAT_800a37e0 + 0x40) = (char)(uVar14 >> 8);
      uVar2 = DAT_800a326e;
      *(char *)(DAT_800a37e0 + 0x92) = (char)DAT_800a326e;
      *(char *)(DAT_800a37e0 + 0x93) = (char)((ushort)uVar2 >> 8);
      iVar6 = DAT_800a37e0;
      *(undefined1 *)(DAT_800a37e0 + 0x91) = 2;
      *(undefined1 *)(iVar6 + 0x10) = DAT_8005e6b8;
      *(ushort *)(DAT_800a37e0 + 0x12) = (ushort)DAT_8008a332;
      *(undefined2 *)(DAT_800a37e0 + 0x14) = _DAT_8006efa8;
      iVar7 = func_0x80023e3c(0);
      iVar6 = 0;
      if (iVar7 == 0) {
        *(undefined1 *)(DAT_800a37e4 + 0x3f) = *(undefined1 *)(DAT_800a37e0 + 0x3f);
        *(undefined1 *)(DAT_800a37e4 + 0x40) = *(undefined1 *)(DAT_800a37e0 + 0x40);
        *(undefined1 *)(DAT_800a37e4 + 0x92) = *(undefined1 *)(DAT_800a37e0 + 0x92);
        iVar6 = DAT_800a37e4;
        *(undefined1 *)(DAT_800a37e4 + 0x93) = *(undefined1 *)(DAT_800a37e0 + 0x93);
        *(undefined1 *)(iVar6 + 0x91) = 2;
        DAT_800a3274 = 1;
        DAT_800a328c = 1;
        func_0x8009636c();
        CE_Remap_sound(0x201);
        uVar14 = 0;
        goto LAB_800a26f0;
      }
      do {
        pbVar11 = &DAT_800a3200 + iVar6;
        puVar10 = local_30 + iVar6;
        iVar6 = iVar6 + 1;
        *(undefined1 *)(DAT_800a37e0 + (uint)*pbVar11) = *puVar10;
      } while (iVar6 != 7);
      *(undefined2 *)(DAT_800a37e0 + 0x12) = uVar5;
      *(undefined2 *)(DAT_800a37e0 + 0x14) = uVar1;
      DAT_800a3274 = 3;
      iVar6 = DAT_800a3274;
    }
    DAT_800a3274 = iVar6;
    uVar14 = 0;
  }
LAB_800a26f0:
  if ((DAT_800a328c != 0 || DAT_800a3278 != 0) || (pcVar12 = CE_MenuUpdateEntry, _DAT_80191be4 != 0)
     ) goto LAB_800a2814;
  bVar4 = DAT_80191ad5;
  if (DAT_800a3288 == 0) {
    if ((uVar14 & 0x10) != 0) {
      pcVar12 = CE_MenuUpdateEntry;
      uVar13 = (uint)DAT_800a326c;
      uVar8 = CE_Remap_stored(0);
      if (uVar13 == uVar8) {
        uVar13 = (uint)*(ushort *)(pcVar12 + 0x326e);
        uVar8 = CE_Remap_stored(1);
        if (uVar13 == uVar8) {
          DAT_800a328c = 1;
          func_0x8009636c();
          goto code_r0x800a276c;
        }
      }
      DAT_800a3278 = 1;
      DAT_800a3274 = 0;
      goto LAB_800a2814;
    }
    iVar6 = iRam800a3284;
    if ((uVar14 & 0x1000) == 0) {
      if ((uVar14 & 0x4000) == 0) {
        if ((DAT_80191ad5 != 0) || ((uVar14 & 0xa840) == 0)) {
          iVar6 = -0x7fe70000;
          if ((uVar14 & 0x840) == 0) goto LAB_800a2814;
          if (DAT_80191ad5 == 5) {
            (&DAT_800a326c)[DAT_800a327c] = 0;
            DAT_800a3274 = 4;
            goto code_r0x800a276c;
          }
          if ((DAT_80191ad5 == 0) || (4 < DAT_80191ad5)) goto LAB_800a2814;
          iRam800a3284 = CE_Remap_shown(DAT_80191ad5 - 1);
          DAT_800a3280 = 0;
          *(undefined4 *)(pcVar12 + 0x3288) = 1;
          *(undefined4 *)(iVar6 + 0x1abc) = 0xe4;
          *(uint *)(iVar6 + 0x1ac0) = (uint)*(byte *)(iVar6 + 0x1ad5) * 0x12 + 0x22;
          *(undefined4 *)(iVar6 + 0x1ac8) = 0;
          *(undefined4 *)(iVar6 + 0x1ac4) = 0;
          *(undefined4 *)(iVar6 + 0x1acc) = 0xf0;
          *(undefined4 *)(iVar6 + 0x1ad0) = 0x38;
          *(undefined1 *)(iVar6 + 0x1ad4) = 0;
          *(undefined4 *)(iVar6 + 0x1af0) = 1;
          *(undefined4 *)(iVar6 + 0x1af4) = 0;
          *(undefined4 *)(iVar6 + 0x1af8) = 0x10;
          *(undefined4 *)(iVar6 + 0x1afc) = 8;
          uVar9 = 0x201;
          goto code_r0x800a2770;
        }
        DAT_800a327c = DAT_800a327c ^ 1;
        DAT_800a3274 = 0;
      }
      else {
        bVar4 = 0;
        if (DAT_80191ad5 < 5) {
          bVar4 = DAT_80191ad5 + 1;
        }
      }
    }
    else {
      bVar4 = 5;
      if (DAT_80191ad5 != 0) {
        bVar4 = DAT_80191ad5 - 1;
      }
    }
switchD_800a20f0_switchdataD_800a28a0:
    DAT_80191ad5 = bVar4;
    iRam800a3284 = iVar6;
    uVar9 = 0x200;
  }
  else {
    if (DAT_800a3280 == 0) goto LAB_800a2814;
    if ((uVar14 & 0x10) == 0) {
      if ((uVar14 & 0x840) == 0) {
        if ((uVar14 & 0x1000) == 0) {
          if ((uVar14 & 0x4000) == 0) {
            if ((uVar14 & 0xa000) == 0) goto LAB_800a2814;
            uVar14 = uVar14 & 0x2000;
            if (iRam800a3284 < 4) {
              iRam800a3284 = iRam800a3284 + -1;
              iVar6 = 4;
              if (uVar14 == 0) {
code_r0x800a2b40:
                iVar6 = 8;
              }
            }
            else {
              if (iRam800a3284 < 8) {
                iRam800a3284 = iRam800a3284 + -4;
                if (uVar14 != 0) goto code_r0x800a2b40;
              }
              else {
                iRam800a3284 = iRam800a3284 + -8;
                iVar6 = 4;
                if (uVar14 == 0) goto code_r0x800a2b54;
              }
              if (2 < iRam800a3284) {
                iRam800a3284 = 2;
              }
              iVar6 = 1;
            }
code_r0x800a2b54:
            iVar6 = iVar6 + iRam800a3284;
          }
          else {
            iVar6 = 1;
            if (iRam800a3284 != 0xb) {
              iVar6 = iRam800a3284 + 1;
            }
          }
        }
        else {
          iVar6 = 0xb;
          if (iRam800a3284 != 1) {
            iVar6 = iRam800a3284 + -1;
          }
        }
        goto switchD_800a20f0_switchdataD_800a28a0;
      }
      uVar8 = (DAT_80191ad5 - 1) * 4;
      (&DAT_800a326c)[DAT_800a327c] =
           ~(ushort)(0xf << (uVar8 & 0x1f)) & (&DAT_800a326c)[DAT_800a327c] |
           (ushort)(iRam800a3284 << (uVar8 & 0x1f));
      DAT_800a3274 = 0;
    }
    DAT_800a3288 = 0;
code_r0x800a276c:
    uVar9 = 0x201;
  }
code_r0x800a2770:
  CE_Remap_sound(uVar9);
LAB_800a2814:
  CE_Remap_block();
  DAT_80191ab8 = extraout_v1;
  func_0x80092828();
  if (DAT_800a3278 == 1) {
    DAT_800a3278 = 2;
  }
  return;
}


