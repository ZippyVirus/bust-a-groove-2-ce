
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
    if (DAT_800a3234 == 0) {
      DAT_800a3234 = 6;
      func_0x8009636c();
      CE_Remap_sound(0x201);
      CE_Remap_block();
      goto LAB_800a2460;
    }
LAB_800a23d4:
    iVar6 = func_0x8009638c();
    puVar4 = PTR_LAB_800a3f08;
    if (iVar6 != 0) {
      if (DAT_800a3234 == 6) {
        func_0x80048234(&DAT_800a31b8,&DAT_800a1014);
        func_0x80048234(&DAT_800a31b0,&DAT_800a1040);
        func_0x80048234(&DAT_800a7acc,&DAT_800a7ad4);
        func_0x80048234(&DAT_800a7b98,&DAT_800a7ba0);
        func_0x80048234(&DAT_800a360c,&DAT_800a3614);
        func_0x80048234(&DAT_800a3638,&DAT_800a3640);
        DAT_800a3214 = CE_Remap_stored(0);
        pcVar12 = CE_MenuUpdateEntry;
        uVar5 = CE_Remap_stored(1);
        *(undefined2 *)(pcVar12 + 0x3216) = uVar5;
        DAT_800a3224 = 0;
        DAT_800a321c = 0;
        DAT_800a3220 = 0;
        DAT_800a3228 = 0;
        DAT_800a3230 = 0;
        DAT_800a3218 = 1;
      }
      else {
        func_0x80048234(PTR_LAB_800a3f08 + 0xc,PTR_LAB_800a3f08 + 0x14);
        func_0x80048234(puVar4 + 0x38,puVar4 + 0x40);
      }
      DAT_8009e58c = (char)DAT_800a3234;
      DAT_80191ad5 = (DAT_800a3234 != 6) << 1;
      DAT_800a3234 = 0;
      DAT_80191ab8 = 3;
      _DAT_80191b50 = 2;
      _DAT_80191b54 = 0;
    }
  }
  else {
LAB_800a2460:
    if (DAT_800a3234 != 0) goto LAB_800a23d4;
  }
  if (DAT_8009e58c != '\x06') {
    if (DAT_800a3234 != 0) {
      CE_Remap_block();
    }
    FUN_800a047c();
    return;
  }
  uVar9 = DAT_800a321c;
  if (DAT_800a3220 == 2) {
    uVar5 = *(undefined2 *)(DAT_800a37e0 + 0x12);
    DAT_800a3220 = 0;
    uVar1 = *(undefined2 *)(DAT_800a37e0 + 0x14);
    iVar6 = func_0x80023d90(0);
    uVar3 = DAT_800a3214;
    uVar9 = 2;
    if (iVar6 == 0) {
      iVar6 = 0;
      do {
        pbVar11 = &DAT_800a31a8 + iVar6;
        puVar10 = local_30 + iVar6;
        iVar6 = iVar6 + 1;
        *puVar10 = *(undefined1 *)(DAT_800a37e0 + (uint)*pbVar11);
      } while (iVar6 != 7);
      *(char *)(DAT_800a37e0 + 0x3f) = (char)DAT_800a3214;
      *(char *)(DAT_800a37e0 + 0x40) = (char)((ushort)uVar3 >> 8);
      uVar3 = DAT_800a3216;
      *(char *)(DAT_800a37e0 + 0x92) = (char)DAT_800a3216;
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
        DAT_800a321c = 1;
        CE_Remap_sound(0x201);
        uVar9 = DAT_800a321c;
      }
      else {
        iVar6 = 0;
        do {
          pbVar11 = &DAT_800a31a8 + iVar6;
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
  DAT_800a321c = uVar9;
  if ((DAT_800a3234 != 0) || (pcVar12 = CE_MenuUpdateEntry, _DAT_80191be4 != 0)) goto LAB_800a28ec;
  bVar7 = DAT_80191ad5;
  if (DAT_800a3230 == 0) {
    if ((uVar2 & 0x10) != 0) {
      DAT_800a3234 = 1;
      func_0x8009636c();
      goto LAB_800a27b8;
    }
    iVar6 = DAT_800a322c;
    if ((uVar2 & 0x1000) == 0) {
      if ((uVar2 & 0x4000) == 0) {
        if ((DAT_80191ad5 == 0) && ((uVar2 & 0xa840) != 0)) {
          DAT_800a3224 = DAT_800a3224 ^ 1;
          DAT_800a321c = 0;
          goto LAB_800a2800;
        }
        iVar6 = -0x7fe70000;
        if ((uVar2 & 0x840) == 0) goto LAB_800a28ec;
        if (DAT_80191ad5 == 5) {
          (&DAT_800a3214)[DAT_800a3224] = 0;
          DAT_800a321c = 4;
          goto LAB_800a27b8;
        }
        if (DAT_80191ad5 == 6) {
          DAT_800a3220 = 1;
          DAT_800a321c = 0;
          goto LAB_800a28ec;
        }
        if ((DAT_80191ad5 == 0) || (4 < DAT_80191ad5)) goto LAB_800a28ec;
        DAT_800a322c = CE_Remap_shown(DAT_80191ad5 - 1);
        DAT_800a3228 = 0;
        *(undefined4 *)(pcVar12 + 0x3230) = 1;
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
LAB_800a2800:
      DAT_80191ad5 = bVar7;
      DAT_800a322c = iVar6;
      uVar9 = 0x200;
    }
  }
  else {
    if (DAT_800a3228 == 0) goto LAB_800a28ec;
    if ((uVar2 & 0x10) == 0) {
      if ((uVar2 & 0x840) == 0) {
        if ((uVar2 & 0x1000) == 0) {
          if ((uVar2 & 0x4000) == 0) {
            if ((uVar2 & 0xa000) == 0) goto LAB_800a28ec;
            if (DAT_800a322c < 7) {
              if (5 < DAT_800a322c) {
                DAT_800a322c = 5;
              }
              iVar6 = DAT_800a322c + 6;
            }
            else {
              iVar6 = DAT_800a322c + -6;
            }
          }
          else {
            iVar6 = 1;
            if (DAT_800a322c != 0xb) {
              iVar6 = DAT_800a322c + 1;
            }
          }
        }
        else {
          iVar6 = 0xb;
          if (DAT_800a322c != 1) {
            iVar6 = DAT_800a322c + -1;
          }
        }
        goto LAB_800a2800;
      }
      uVar8 = (DAT_80191ad5 - 1) * 4;
      (&DAT_800a3214)[DAT_800a3224] =
           ~(ushort)(0xf << (uVar8 & 0x1f)) & (&DAT_800a3214)[DAT_800a3224] |
           (ushort)(DAT_800a322c << (uVar8 & 0x1f));
      DAT_800a321c = 0;
    }
    DAT_800a3230 = 0;
LAB_800a27b8:
    uVar9 = 0x201;
  }
  CE_Remap_sound(uVar9);
LAB_800a28ec:
  CE_Remap_block();
  DAT_80191ab8 = extraout_v1;
  func_0x80092828();
  if (DAT_800a3220 == 1) {
    DAT_800a3220 = 2;
  }
  return;
}


