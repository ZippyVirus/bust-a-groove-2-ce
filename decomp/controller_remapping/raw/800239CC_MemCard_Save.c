
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_800239cc(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  undefined4 *puVar6;
  char *pcVar7;
  undefined4 uVar8;
  uint uVar9;
  undefined4 uVar10;
  uint uVar11;
  undefined4 uVar12;
  uint uVar13;
  char local_820 [4];
  undefined4 local_81c [127];
  uint local_620 [63];
  uint local_524;
  uint local_520 [63];
  uint local_424;
  char local_420 [1024];
  
  iVar1 = FUN_800238c0();
  if (iVar1 == 0) {
    uVar13 = 0;
    puVar3 = local_620;
    puVar4 = local_520;
    do {
      local_820[uVar13] = '\0';
      uVar13 = uVar13 + 1;
    } while (uVar13 < 0x400);
    puVar6 = &DAT_8005285c;
    pcVar2 = local_820;
    do {
      uVar8 = puVar6[1];
      uVar10 = puVar6[2];
      uVar12 = puVar6[3];
      *(undefined4 *)pcVar2 = *puVar6;
      *(undefined4 *)(pcVar2 + 4) = uVar8;
      *(undefined4 *)(pcVar2 + 8) = uVar10;
      *(undefined4 *)(pcVar2 + 0xc) = uVar12;
      puVar6 = puVar6 + 4;
      pcVar2 = pcVar2 + 0x10;
    } while (puVar6 != (undefined4 *)&DAT_80052a5c);
    pcVar2 = s_BUST_A_GROOVE_2_8004f650;
    do {
      uVar13 = *(uint *)((int)pcVar2 + 4);
      uVar9 = *(uint *)((int)pcVar2 + 8);
      uVar11 = *(uint *)((int)pcVar2 + 0xc);
      *puVar3 = *(uint *)pcVar2;
      puVar3[1] = uVar13;
      puVar3[2] = uVar9;
      puVar3[3] = uVar11;
      pcVar2 = (char *)((int)pcVar2 + 0x10);
      puVar3 = puVar3 + 4;
    } while (pcVar2 != &DAT_8004f6d0);
    *puVar3 = _DAT_8004f6d0;
    pcVar2 = s_BUST_A_GROOVE_2_8004f650;
    do {
      uVar9 = *(uint *)((int)pcVar2 + 4);
      uVar11 = *(uint *)((int)pcVar2 + 8);
      uVar13 = *(uint *)((int)pcVar2 + 0xc);
      *puVar4 = *(uint *)pcVar2;
      puVar4[1] = uVar9;
      puVar4[2] = uVar11;
      puVar4[3] = uVar13;
      pcVar2 = (char *)((int)pcVar2 + 0x10);
      puVar4 = puVar4 + 4;
    } while (pcVar2 != &DAT_8004f6d0);
    local_524 = 0;
    uVar13 = 0;
    puVar3 = local_620;
    *puVar4 = _DAT_8004f6d0;
    do {
      uVar9 = *puVar3;
      puVar3 = puVar3 + 1;
      uVar13 = uVar13 + 1;
      local_524 = local_524 ^ uVar9;
    } while (uVar13 < 0x3f);
    local_424 = local_524;
    iVar1 = MemCard_Probe(param_1);
    if (iVar1 == 0) {
      iVar1 = FUN_80023978(param_1);
      if (iVar1 != 0) {
        iVar1 = FUN_8004b6fc(s_bu00_BASLUS_01159_80052848,(int)DAT_8005285c._3_1_ << 0x10 | 0x200);
        if (iVar1 == -1) {
          return 1;
        }
        FUN_8004b73c(iVar1);
      }
      iVar1 = FUN_8004b6fc(s_bu00_BASLUS_01159_80052848,2);
      if (iVar1 != -1) {
        iVar5 = FUN_8004b72c(iVar1,local_820,0x400);
        FUN_8004b73c(iVar1);
        if (iVar5 != 0x400) {
          return 0xffffffff;
        }
        iVar1 = FUN_8004b6fc(s_bu00_BASLUS_01159_80052848,1);
        if (iVar1 != -1) {
          iVar5 = FUN_8004b71c(iVar1,local_420,0x400);
          FUN_8004b73c(iVar1);
          uVar13 = 0;
          pcVar2 = local_820;
          if (iVar5 == 0x400) {
            while (pcVar7 = local_420 + uVar13, uVar13 = uVar13 + 1, *pcVar2 == *pcVar7) {
              pcVar2 = local_820 + uVar13;
              if (0x3ff < uVar13) {
                return 0;
              }
            }
          }
        }
      }
    }
  }
  return 0xffffffff;
}


