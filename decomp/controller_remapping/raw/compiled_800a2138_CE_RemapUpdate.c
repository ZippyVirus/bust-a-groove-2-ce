/* Ghidra round-trip of compiled tools/options_menus/remapping.c, 2026-10-28.
 * Editing source still requires guarded Studio import. */

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x800a2504) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See
   decomp/controller_remapping/README.md. */

void CE_RemapUpdate(void)

{
  ushort uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined1 extraout_v1;
  undefined *puVar5;
  undefined4 uVar6;
  int iVar7;
  undefined *puVar8;
  
  uVar1 = _DAT_8005fd6a | _DAT_8005fd62;
  if ((((DAT_8009e58c == '\x01') && (DAT_80191ad5 == 2)) && (_DAT_80191be4 == 0)) &&
     ((uVar1 & 0x840) != 0)) {
    if (DAT_800a296c == 0) {
      DAT_800a296c = 6;
      func_0x8009636c();
      CE_Remap_sound(0x201);
      CE_Remap_block();
      goto LAB_800a222c;
    }
LAB_800a21bc:
    iVar3 = func_0x8009638c();
    puVar5 = PTR_LAB_800a3f08;
    if (iVar3 != 0) {
      if (DAT_800a296c == 6) {
        func_0x80048234(&DAT_800a300c,&DAT_800a3014);
        puVar8 = &DAT_800a3120;
        puVar5 = &DAT_800a3118;
      }
      else {
        func_0x80048234(PTR_LAB_800a3f08 + 0xc,PTR_LAB_800a3f08 + 0x14);
        puVar8 = puVar5 + 0x40;
        puVar5 = puVar5 + 0x38;
      }
      func_0x80048234(puVar5,puVar8);
      DAT_8009e58c = (char)DAT_800a296c;
      DAT_80191ad5 = (DAT_800a296c != 6) << 1;
      DAT_800a296c = 0;
      DAT_80191ab8 = 3;
      _DAT_80191b50 = 2;
      _DAT_80191b54 = 0;
    }
  }
  else {
LAB_800a222c:
    if (DAT_800a296c != 0) goto LAB_800a21bc;
  }
  if (DAT_8009e58c != '\x06') {
    if (DAT_800a296c != 0) {
      CE_Remap_block();
    }
    FUN_800a047c();
    return;
  }
  if ((DAT_800a296c != 0) || (_DAT_80191be4 != 0)) goto LAB_80092828;
  if (DAT_800a2968 == 0) {
    if ((uVar1 & 0x10) == 0) {
      if ((uVar1 & 0x1000) == 0) {
        if ((uVar1 & 0x4000) == 0) {
          if ((uVar1 & 0x840) == 0) goto LAB_80092828;
          uVar4 = (int)(uint)*(byte *)(DAT_800a37e4 + ((int)(uint)DAT_80191ad5 >> 1) + 0x3f) >>
                  ((DAT_80191ad5 & 1) << 2) & 0xf;
          DAT_800a2964 = 0;
          if (uVar4 < 0xc) {
            DAT_800a2964 = uVar4;
          }
          DAT_800a2960 = 0;
          DAT_800a2968 = 1;
          _DAT_80191abc = 0xe4;
          _DAT_80191ac0 = 0x34;
          _DAT_80191ac8 = 0;
          _DAT_80191ac4 = 0;
          _DAT_80191acc = 0xf0;
          _DAT_80191ad0 = 0x6e;
          DAT_80191ad4 = 0;
          _DAT_80191af0 = 1;
          _DAT_80191af4 = 0;
          _DAT_80191af8 = 0x10;
          _DAT_80191afc = 8;
          uVar6 = 0x201;
          goto LAB_800a2320;
        }
        bVar2 = DAT_80191ad5 + 1;
      }
      else {
        bVar2 = DAT_80191ad5 + 3;
      }
      DAT_80191ad5 = bVar2 & 3;
      goto LAB_800a236c;
    }
    DAT_800a296c = 1;
    func_0x8009636c();
LAB_800a231c:
    uVar6 = 0x201;
  }
  else {
    if (DAT_800a2960 == 0) goto LAB_80092828;
    if ((uVar1 & 0x10) != 0) {
LAB_800a2454:
      DAT_800a2968 = 0;
      goto LAB_800a231c;
    }
    if ((uVar1 & 0x840) != 0) {
      iVar3 = ((int)(uint)DAT_80191ad5 >> 1) + 0x3f;
      iVar7 = (DAT_80191ad5 & 1) << 2;
      bVar2 = ~(byte)(0xf << iVar7) & *(byte *)(DAT_800a37e4 + iVar3) |
              (byte)(DAT_800a2964 << iVar7);
      *(byte *)(DAT_800a37e4 + iVar3) = bVar2;
      *(byte *)(DAT_800a37e0 + iVar3) = bVar2;
      goto LAB_800a2454;
    }
    if ((uVar1 & 0x1000) == 0) {
      if ((uVar1 & 0x4000) == 0) {
        if ((uVar1 & 0xa000) == 0) goto LAB_80092828;
        iVar3 = DAT_800a2964 + 6;
      }
      else {
        iVar3 = DAT_800a2964 + 1;
      }
    }
    else {
      iVar3 = DAT_800a2964 + 0xb;
    }
    DAT_800a2964 = iVar3 % 0xc;
LAB_800a236c:
    uVar6 = 0x200;
  }
LAB_800a2320:
  CE_Remap_sound(uVar6);
LAB_80092828:
  CE_Remap_block();
  DAT_80191ab8 = extraout_v1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


