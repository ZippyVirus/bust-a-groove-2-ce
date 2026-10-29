
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80029588(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
                 int param_6)

{
  short sVar1;
  undefined2 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  uint *puVar7;
  undefined1 *puVar8;
  undefined1 auStack_828 [2048];
  
  if (*(int *)(param_1 + 0x94) + *(int *)(param_1 + 0xa8) < 0x81) {
    puVar8 = (undefined1 *)0x1f800200;
  }
  else {
    puVar8 = auStack_828;
  }
  FUN_80035f60(*(undefined4 *)(param_1 + 4),0x1f800000,puVar8,*(undefined4 *)(param_1 + 0x94));
  FUN_8003602c(*(undefined4 *)(param_1 + 8),param_6 + *(int *)(param_1 + 0x98) * 4,
               *(undefined4 *)(param_1 + 0x9c),*(undefined4 *)(param_1 + 0xa0));
  puVar7 = *(uint **)(param_1 + 0xc);
  if (0 < *(int *)(param_1 + 0xa4)) {
    puVar6 = puVar7 + *(int *)(param_1 + 0xa4);
    do {
      uVar3 = *puVar7;
      puVar7 = puVar7 + 1;
      iVar4 = (uVar3 & 0xff) * 4;
      uVar3 = uVar3 >> 0x10;
      uVar2 = *(undefined2 *)(puVar8 + iVar4);
      *(undefined4 *)(uVar3 * 4 + param_4) = *(undefined4 *)(iVar4 + 0x1f800000);
      *(undefined2 *)(uVar3 * 2 + param_5) = uVar2;
    } while (puVar7 != puVar6);
  }
  puVar7 = *(uint **)(param_1 + 0x10);
  if (0 < *(int *)(param_1 + 0xa8)) {
    puVar6 = puVar7 + *(int *)(param_1 + 0xa8);
    do {
      uVar3 = *puVar7;
      puVar7 = puVar7 + 1;
      uVar5 = uVar3 & 0xffff;
      sVar1 = *(short *)(uVar5 * 2 + param_5);
      iVar4 = (uVar3 >> 0x10) * 4;
      *(undefined4 *)(iVar4 + 0x1f800000) = *(undefined4 *)(uVar5 * 4 + param_4);
      *(int *)(puVar8 + iVar4) = (int)sVar1;
    } while (puVar7 != puVar6);
  }
  if (*(short *)(param_1 + 0xac) != 0) {
    param_2 = FUN_80036230((int)*(short *)(param_1 + 0xac),param_2,*(undefined4 *)(param_1 + 0x14),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xb8) != 0) {
    param_2 = FUN_80036310((int)*(short *)(param_1 + 0xb8),param_2,*(undefined4 *)(param_1 + 0x2c),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xb0) != 0) {
    param_2 = FUN_80036424((int)*(short *)(param_1 + 0xb0),param_2,*(undefined4 *)(param_1 + 0x1c),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xb4) != 0) {
    param_2 = FUN_80036508((int)*(short *)(param_1 + 0xb4),param_2,*(undefined4 *)(param_1 + 0x24),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xbc) != 0) {
    param_2 = FUN_80036618((int)*(short *)(param_1 + 0xbc),param_2,*(undefined4 *)(param_1 + 0x34),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xae) != 0) {
    param_2 = FUN_80036778((int)*(short *)(param_1 + 0xae),param_2,*(undefined4 *)(param_1 + 0x18),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xba) != 0) {
    param_2 = FUN_80036874((int)*(short *)(param_1 + 0xba),param_2,*(undefined4 *)(param_1 + 0x30),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xb2) != 0) {
    param_2 = FUN_800369b0((int)*(short *)(param_1 + 0xb2),param_2,*(undefined4 *)(param_1 + 0x20),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xb6) != 0) {
    param_2 = FUN_80036aac((int)*(short *)(param_1 + 0xb6),param_2,*(undefined4 *)(param_1 + 0x28),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if (*(short *)(param_1 + 0xbe) != 0) {
    param_2 = FUN_80036be8((int)*(short *)(param_1 + 0xbe),param_2,*(undefined4 *)(param_1 + 0x38),
                           0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
  }
  if ((((((((((*(int *)(param_1 + 0xc0) != 0 || *(int *)(param_1 + 0xc4) != 0) ||
             *(int *)(param_1 + 200) != 0) || *(int *)(param_1 + 0xcc) != 0) ||
           *(int *)(param_1 + 0xd0) != 0) || *(int *)(param_1 + 0xd4) != 0) ||
         *(int *)(param_1 + 0xd8) != 0) || *(int *)(param_1 + 0xdc) != 0) ||
       *(int *)(param_1 + 0xe0) != 0) || *(int *)(param_1 + 0xe4) != 0) ||
      *(int *)(param_1 + 0xe8) != 0) {
    if (*(short *)(param_1 + 0xc0) != 0) {
      param_2 = FUN_80036d90((int)*(short *)(param_1 + 0xc0),param_2,*(undefined4 *)(param_1 + 0x3c)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xc2) != 0) {
      param_2 = FUN_80036e44((int)*(short *)(param_1 + 0xc2),param_2,*(undefined4 *)(param_1 + 0x40)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xc4) != 0) {
      param_2 = FUN_80036f20((int)*(short *)(param_1 + 0xc4),param_2,*(undefined4 *)(param_1 + 0x44)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xc6) != 0) {
      param_2 = FUN_8003703c((int)*(short *)(param_1 + 0xc6),param_2,*(undefined4 *)(param_1 + 0x48)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 200) != 0) {
      param_2 = FUN_80037188((int)*(short *)(param_1 + 200),param_2,*(undefined4 *)(param_1 + 0x4c),
                             0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xca) != 0) {
      param_2 = FUN_8003728c((int)*(short *)(param_1 + 0xca),param_2,*(undefined4 *)(param_1 + 0x50)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xcc) != 0) {
      param_2 = FUN_800373b0((int)*(short *)(param_1 + 0xcc),param_2,*(undefined4 *)(param_1 + 0x54)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xce) != 0) {
      param_2 = FUN_80037464((int)*(short *)(param_1 + 0xce),param_2,*(undefined4 *)(param_1 + 0x58)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xd0) != 0) {
      param_2 = FUN_80037534((int)*(short *)(param_1 + 0xd0),param_2,*(undefined4 *)(param_1 + 0x5c)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xd2) != 0) {
      param_2 = FUN_80037614((int)*(short *)(param_1 + 0xd2),param_2,*(undefined4 *)(param_1 + 0x60)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xd4) != 0) {
      param_2 = FUN_80037710((int)*(short *)(param_1 + 0xd4),param_2,*(undefined4 *)(param_1 + 100),
                             0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xd6) != 0) {
      param_2 = FUN_80037824((int)*(short *)(param_1 + 0xd6),param_2,*(undefined4 *)(param_1 + 0x68)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xd8) != 0) {
      param_2 = FUN_80037960((int)*(short *)(param_1 + 0xd8),param_2,*(undefined4 *)(param_1 + 0x6c)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xda) != 0) {
      param_2 = FUN_80037a14((int)*(short *)(param_1 + 0xda),param_2,*(undefined4 *)(param_1 + 0x70)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xdc) != 0) {
      param_2 = FUN_80037ae4((int)*(short *)(param_1 + 0xdc),param_2,*(undefined4 *)(param_1 + 0x74)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xde) != 0) {
      param_2 = FUN_80037b98((int)*(short *)(param_1 + 0xde),param_2,*(undefined4 *)(param_1 + 0x78)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xe0) != 0) {
      param_2 = FUN_80037c68((int)*(short *)(param_1 + 0xe0),param_2,*(undefined4 *)(param_1 + 0x7c)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xe2) != 0) {
      param_2 = FUN_80037d1c((int)*(short *)(param_1 + 0xe2),param_2,*(undefined4 *)(param_1 + 0x80)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xe4) != 0) {
      param_2 = FUN_80037df8((int)*(short *)(param_1 + 0xe4),param_2,*(undefined4 *)(param_1 + 0x84)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xe6) != 0) {
      param_2 = FUN_80037eb8((int)*(short *)(param_1 + 0xe6),param_2,*(undefined4 *)(param_1 + 0x88)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xe8) != 0) {
      param_2 = FUN_80037f98((int)*(short *)(param_1 + 0xe8),param_2,*(undefined4 *)(param_1 + 0x8c)
                             ,0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
    if (*(short *)(param_1 + 0xea) != 0) {
      FUN_8003804c((int)*(short *)(param_1 + 0xea),param_2,*(undefined4 *)(param_1 + 0x90),
                   0x1f800000,puVar8,param_6,_DAT_8006ee88 + -0x180);
    }
  }
  return;
}


