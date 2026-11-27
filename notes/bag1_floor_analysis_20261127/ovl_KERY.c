==== FUNCTION 801e17b4 .. 801e18b3
// callers: 801e2280

void FUN_801e17b4(uint param_1)

{
  int iVar1;
  undefined2 uStack_20;
  short sStack_1e;
  undefined2 uStack_1c;
  undefined2 uStack_1a;
  
  if (bRam801e3a28 != param_1) {
    iVar1 = param_1 * 0x30;
    uStack_20 = *(undefined2 *)(iVar1 + -0x7ffa7ac4);
    sStack_1e = *(undefined2 *)(iVar1 + -0x7ffa7ac2);
    uStack_1c = 0x40;
    uStack_1a = 0xc0;
    FUN_8004d044(&uStack_20,(int)sRam8005850c,(int)sRam8005850e);
    uStack_20 = *(undefined2 *)(iVar1 + -0x7ffa7ac4);
    uStack_1c = 0x20;
    uStack_1a = 0x40;
    sStack_1e = *(short *)(iVar1 + -0x7ffa7ac2) + 0xc0;
    FUN_8004d044(&uStack_20,(int)sRam8005850c,sRam8005850e + 0xc0);
    uStack_20 = *(undefined2 *)(iVar1 + -0x7ffa7acc);
    sStack_1e = *(undefined2 *)(iVar1 + -0x7ffa7aca);
    uStack_1c = 0x10;
    uStack_1a = 0xe;
    FUN_8004d044(&uStack_20,(int)sRam80058504,(int)sRam80058506);
    bRam801e3a28 = (byte)param_1;
  }
  return;
}


==== FUNCTION 801e18b4 .. 801e191b
// callers: 801e1b28

void FUN_801e18b4(undefined4 *param_1,undefined4 *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 in_zero;
  undefined4 in_at;
  int iVar3;
  uint uVar4;
  
  setCopReg(2,in_zero,uRam801e39d4);
  setCopReg(2,in_at,uRam801e39d8);
  setCopReg(2,0x13,uRam801e39dc);
  uVar4 = 0;
  do {
    setCopReg(2,uVar4,*param_1);
    copFunction(2,0xe80413);
    param_1 = param_1 + 1;
    uVar4 = uVar4 + 3;
    iVar3 = 5;
    do {
      bVar1 = iVar3 != 0;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    uVar2 = getCopReg(2,0x16);
    *param_2 = uVar2;
    uVar2 = getCopReg(2,0x16);
    param_2[1] = uVar2;
    uVar2 = getCopReg(2,0x16);
    param_2[2] = uVar2;
    param_2 = param_2 + 3;
  } while (uVar4 < 0x13);
  return;
}


==== FUNCTION 801e191c .. 801e1a13
// callers: 801e1abc 801e1b18

void FUN_801e191c(undefined4 param_1,ushort *param_2,undefined4 *param_3,undefined4 *param_4,
                 undefined4 *param_5)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  ushort *puVar4;
  uint uVar5;
  
  setCopReg(2,0x800,param_1);
  setCopReg(2,0x1800,param_1);
  setCopReg(2,0x2800,param_1);
  setCopReg(2,0,(uint)*param_2);
  setCopReg(2,0x1000,(uint)param_2[1]);
  setCopReg(2,0x2000,(uint)param_2[2]);
  copFunction(2,0x280030);
  uVar5 = 3;
  iVar3 = 4;
  do {
    bVar1 = iVar3 != 0;
    iVar3 = iVar3 + -1;
  } while (bVar1);
  setCopReg(2,0,(uint)param_2[3]);
  setCopReg(2,0x1000,(uint)param_2[4]);
  setCopReg(2,0x2000,(uint)param_2[5]);
  uVar2 = getCopReg(2,0xc);
  *param_3 = uVar2;
  uVar2 = getCopReg(2,0xd);
  param_3[1] = uVar2;
  uVar2 = getCopReg(2,0xe);
  param_3[2] = uVar2;
  uVar2 = getCopReg(2,0x11);
  *param_4 = uVar2;
  uVar2 = getCopReg(2,0x12);
  param_4[1] = uVar2;
  uVar2 = getCopReg(2,0x13);
  param_4[2] = uVar2;
  uVar2 = getCopReg(2,8);
  *param_5 = uVar2;
  puVar4 = param_2 + 3;
  do {
    param_5 = param_5 + 1;
    copFunction(2,0x280030);
    uVar5 = uVar5 + 3;
    iVar3 = 3;
    do {
      bVar1 = iVar3 != 0;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    setCopReg(2,0,(uint)puVar4[3]);
    setCopReg(2,0x1000,(uint)puVar4[4]);
    setCopReg(2,0x2000,(uint)puVar4[5]);
    uVar2 = getCopReg(2,0xc);
    param_3[3] = uVar2;
    uVar2 = getCopReg(2,0xd);
    param_3[4] = uVar2;
    uVar2 = getCopReg(2,0xe);
    param_3[5] = uVar2;
    uVar2 = getCopReg(2,0x11);
    param_4[3] = uVar2;
    uVar2 = getCopReg(2,0x12);
    param_4[4] = uVar2;
    uVar2 = getCopReg(2,0x13);
    param_4[5] = uVar2;
    uVar2 = getCopReg(2,8);
    *param_5 = uVar2;
    puVar4 = puVar4 + 3;
    param_3 = param_3 + 3;
    param_4 = param_4 + 3;
  } while (uVar5 < 0x13);
  return;
}


==== FUNCTION 801e1a14 .. 801e1a1b
// callers: 801e2454

void FUN_801e1a14(void)

{
  int iVar1;
  int iVar2;
  short sVar3;
  uint *puVar4;
  uint *puVar5;
  uint *puVar6;
  int iVar7;
  uint *puVar8;
  uint *puVar9;
  undefined2 *puVar10;
  uint uVar11;
  uint *puVar12;
  int iVar13;
  
  if (-1 < iRam8006141c) {
    FUN_8004affc(0x800613b8);
    FUN_8004b08c(0x800613b8);
    FUN_8004b02c(uRam80069368);
    sVar3 = -0x1900;
    iVar2 = 0;
    iVar1 = 0x1f800000;
    do {
      *(short *)(iVar1 + 0x1f8) = sVar3;
      sVar3 = sVar3 + 0x280;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 0x15);
    uVar11 = 0;
    iVar13 = -0x1900;
    FUN_801e191c(0xffffe700,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar2 = 0;
    iVar1 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x280;
      FUN_801e191c(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e18b4(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e3a30 + iRam800774ec * 16000 + iVar1);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar3 = (short)*puVar6;
          if (sVar3 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e1ca8;
            sVar3 = (short)*puVar6;
          }
          if (((sVar3 < 0x200) || ((short)puVar6[1] < 0x200)) ||
             (((short)*puVar9 < 0x200 || ((short)puVar9[1] < 0x200)))) {
            puVar5[2] = *puVar6;
            puVar5[4] = puVar6[1];
            puVar5[6] = *puVar9;
            puVar5[8] = puVar9[1];
            *(undefined2 *)(puVar5 + 1) = *puVar10;
            *(char *)((int)puVar5 + 6) = (char)puVar10[1];
            puVar4 = (uint *)(iRam800774e4 - ((uint)*(ushort *)((int)puVar5 + 0x1e) * 4 + -0x3ffc));
            *puVar5 = *puVar5 & 0xff000000 |
                      *(uint *)(iRam800774e4 + (uint)*(ushort *)((int)puVar5 + 0x1e) * -4 + 0x3ffc)
                      & 0xffffff;
            *puVar4 = *puVar4 & 0xff000000 | (uint)puVar5 & 0xffffff;
          }
        }
LAB_801e1ca8:
        puVar10 = puVar10 + 2;
        puVar5 = puVar5 + 10;
        puVar9 = puVar9 + 1;
        puVar6 = puVar6 + 1;
        iVar7 = iVar7 + 4;
      } while ((int)puVar5 < (int)(puVar8 + 200));
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 800;
      puVar9 = puVar12;
    } while (iVar2 < 0x14);
  }
  return;
}


==== FUNCTION 801e1a1c .. 801e1d07
// callers:

void FUN_801e1a1c(void)

{
  int in_v0;
  int iVar1;
  int iVar2;
  short sVar3;
  uint *puVar4;
  uint *puVar5;
  uint *puVar6;
  int iVar7;
  uint *puVar8;
  uint *puVar9;
  undefined2 *puVar10;
  uint uVar11;
  uint *puVar12;
  int iVar13;
  
  if (-1 < in_v0) {
    FUN_8004affc(0x800613b8);
    FUN_8004b08c(0x800613b8);
    FUN_8004b02c(uRam80069368);
    sVar3 = -0x1900;
    iVar2 = 0;
    iVar1 = 0x1f800000;
    do {
      *(short *)(iVar1 + 0x1f8) = sVar3;
      sVar3 = sVar3 + 0x280;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 0x15);
    uVar11 = 0;
    iVar13 = -0x1900;
    FUN_801e191c(0xffffe700,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar2 = 0;
    iVar1 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x280;
      FUN_801e191c(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e18b4(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e3a30 + iRam800774ec * 16000 + iVar1);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar3 = (short)*puVar6;
          if (sVar3 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e1ca8;
            sVar3 = (short)*puVar6;
          }
          if (((sVar3 < 0x200) || ((short)puVar6[1] < 0x200)) ||
             (((short)*puVar9 < 0x200 || ((short)puVar9[1] < 0x200)))) {
            puVar5[2] = *puVar6;
            puVar5[4] = puVar6[1];
            puVar5[6] = *puVar9;
            puVar5[8] = puVar9[1];
            *(undefined2 *)(puVar5 + 1) = *puVar10;
            *(char *)((int)puVar5 + 6) = (char)puVar10[1];
            puVar4 = (uint *)(iRam800774e4 - ((uint)*(ushort *)((int)puVar5 + 0x1e) * 4 + -0x3ffc));
            *puVar5 = *puVar5 & 0xff000000 |
                      *(uint *)(iRam800774e4 + (uint)*(ushort *)((int)puVar5 + 0x1e) * -4 + 0x3ffc)
                      & 0xffffff;
            *puVar4 = *puVar4 & 0xff000000 | (uint)puVar5 & 0xffffff;
          }
        }
LAB_801e1ca8:
        puVar10 = puVar10 + 2;
        puVar5 = puVar5 + 10;
        puVar9 = puVar9 + 1;
        puVar6 = puVar6 + 1;
        iVar7 = iVar7 + 4;
      } while ((int)puVar5 < (int)(puVar8 + 200));
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 800;
      puVar9 = puVar12;
    } while (iVar2 < 0x14);
  }
  return;
}


==== FUNCTION 801e1d08 .. 801e1e77
// callers: 801e3574

/* WARNING: Restarted to delay deadcode elimination for space: ram */

int FUN_801e1d08(int param_1)

{
  short sVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  
  uVar10 = 0;
  iVar9 = 0;
  iRam801e3a30 = param_1;
  do {
    uVar7 = 0;
    iVar8 = 0;
    do {
      uVar5 = 0;
      iVar6 = 0;
      do {
        uVar4 = (uVar7 & 1) * 2 + (uVar5 & 1);
        iVar3 = iRam801e3a30 + iVar9 + iVar8 + iVar6;
        FUN_8004fb0c(iVar3);
        *(char *)(iVar3 + 0xc) = (char)((uVar4 & 1) << 5);
        *(char *)(iVar3 + 0xd) = (char)(uVar4 >> 1) * ' ' + '@';
        sVar1 = sRam800584c8;
        uVar5 = uVar5 + 1;
        *(undefined1 *)(iVar3 + 0x15) = *(undefined1 *)(iVar3 + 0xd);
        *(short *)(iVar3 + 0xe) = sVar1 + 0x40;
        *(char *)(iVar3 + 0x14) = *(char *)(iVar3 + 0xc) + '\x1f';
        uVar2 = uRam800584ca;
        *(char *)(iVar3 + 0x1c) = *(char *)(iVar3 + 0xc);
        *(short *)(iVar3 + 0x1e) = (short)uVar4;
        *(char *)(iVar3 + 0x1d) = *(char *)(iVar3 + 0xd) + '\x1f';
        *(char *)(iVar3 + 0x24) = *(char *)(iVar3 + 0xc) + '\x1f';
        *(undefined2 *)(iVar3 + 0x16) = uVar2;
        *(char *)(iVar3 + 0x25) = *(char *)(iVar3 + 0xd) + '\x1f';
        iVar6 = iVar6 + 0x28;
      } while (uVar5 < 0x14);
      uVar7 = uVar7 + 1;
      iVar8 = iVar8 + 800;
    } while (uVar7 < 0x14);
    uVar10 = uVar10 + 1;
    iVar9 = iVar9 + 16000;
  } while (uVar10 < 2);
  return param_1 + 32000;
}


==== FUNCTION 801e1e78 .. 801e221f
// callers: 801e2814 801e2924 801e2a58 801e2cc0 801e2ed8 801e3588

void FUN_801e1e78(int param_1,int param_2,int param_3)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  short *psVar10;
  int *piVar11;
  uint uVar12;
  
  if (param_1 == 0) {
    iVar9 = *(int *)(*(int *)(iRam800979d4 + 0xc) + 0xddc);
    iVar3 = *(short *)(*(int *)(iVar9 + 4) + 0x2a) * 0x600;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    iVar1 = *(short *)(*(int *)(iVar9 + 4) + 10) * 0x600;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    uRam801e39f0 = (short)(iVar3 >> 0xc) - (short)(iVar1 >> 0xc);
    uVar8 = 0;
    piVar11 = (int *)0x801e3a10;
    psVar10 = (short *)0x801e39f8;
    do {
      iVar1 = uVar8 * 8 + *(int *)(iVar9 + 4);
      iVar3 = *(short *)(iVar1 + 0x12) * 0x600;
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xfff;
      }
      iVar1 = *(short *)(iVar1 + 10) * 0x600;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *psVar10 = (short)(iVar3 >> 0xc) - (short)(iVar1 >> 0xc);
      iVar3 = *(short *)(uVar8 * 8 + *(int *)(iVar9 + 4) + 10) * 0x600;
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xfff;
      }
      iVar1 = *(short *)(*(int *)(iVar9 + 4) + 10) * 0x600;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *(short *)(uVar8 * 2 + -0x7fe1c600) = (short)(iVar3 >> 0xc) - (short)(iVar1 >> 0xc);
      psVar2 = *(short **)(iVar9 + 4);
      iVar3 = (int)psVar2[uVar8 * 4 + 4] - (int)*psVar2;
      iVar1 = (int)psVar2[uVar8 * 4 + 6] - (int)psVar2[2];
      iVar6 = (int)psVar2[uVar8 * 4 + 8] - (int)*psVar2;
      iVar7 = (int)psVar2[uVar8 * 4 + 10] - (int)psVar2[2];
      iVar3 = FUN_8004a48c(iVar3 * iVar3 + iVar1 * iVar1);
      iVar1 = FUN_8004a48c(iVar6 * iVar6 + iVar7 * iVar7);
      psVar10 = psVar10 + 1;
      uVar8 = uVar8 + 1;
      *piVar11 = (iVar3 << 0xc) / iVar1;
      piVar11 = piVar11 + 1;
    } while (uVar8 < 4);
  }
  else {
    bVar4 = 0;
    uVar5 = (uint)uRam801e39f0 * param_2 >> 0xc;
    uVar8 = 0;
    do {
      if (uVar5 <= *(ushort *)((uVar8 + 1) * 2 + -0x7fe1c600)) break;
      bVar4 = bVar4 + 1;
      uVar8 = (uint)bVar4;
    } while (bVar4 < 3);
    uVar8 = (uint)bVar4;
    uVar12 = ((uVar5 - *(ushort *)(uVar8 * 2 + -0x7fe1c600)) * 0x1000) /
             (uint)*(ushort *)(uVar8 * 2 + -0x7fe1c608);
    uVar5 = 0;
    if (uVar8 != 0) {
      do {
        iVar3 = uVar5 * 0x100;
        *(undefined4 *)(iVar3 + *(int *)(param_3 + 0xc) + 0x308) = 0x1000;
        *(undefined4 *)(iVar3 + *(int *)(param_3 + 0xc) + 0x30c) = 0x1000;
        uVar5 = uVar5 + 1;
        *(undefined4 *)(iVar3 + *(int *)(param_3 + 0xc) + 0x310) = 0x1000;
      } while (uVar5 < uVar8);
    }
    uVar8 = (uint)bVar4;
    piVar11 = (int *)(uVar8 * 4 + -0x7fe1c5f0);
    iVar3 = uVar8 * 0x100;
    uVar5 = *piVar11 * (0x1000 - uVar12) + uVar12 * 0x1000 >> 0xc;
    *(uint *)(iVar3 + *(int *)(param_3 + 0xc) + 0x308) = uVar5;
    *(uint *)(iVar3 + *(int *)(param_3 + 0xc) + 0x30c) = uVar12;
    *(uint *)(iVar3 + *(int *)(param_3 + 0xc) + 0x310) = uVar5;
    while (uVar8 = uVar8 + 1, uVar8 < 4) {
      iVar3 = uVar8 * 0x100;
      *(int *)(iVar3 + *(int *)(param_3 + 0xc) + 0x308) = *piVar11;
      *(undefined4 *)(iVar3 + *(int *)(param_3 + 0xc) + 0x30c) = 0;
      *(int *)(iVar3 + *(int *)(param_3 + 0xc) + 0x310) = *piVar11;
    }
  }
  return;
}


==== FUNCTION 801e2228 .. 801e273b
// callers:

void FUN_801e2228(undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  short sVar5;
  int in_v0;
  int iVar6;
  uint *puVar7;
  int iVar8;
  uint *puVar9;
  uint uVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  uint *puVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  undefined4 *puVar16;
  undefined4 *puVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined2 uStack_48;
  undefined2 uStack_38;
  undefined2 uStack_36;
  undefined2 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined1 auStack_20 [8];
  
  if ((1 < in_v0) && (uRam801e3a2c < 0x800)) {
    uRam801e3a2c = uRam801e3a2c + 1;
  }
  FUN_801e17b4(0x7f < uRam801e3a2c);
  iVar6 = (uint)uRam801e3a2c * iRam800774e8;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xf;
  }
  sVar5 = (short)(iVar6 >> 4);
  sRam801e3a2a = sRam801e3a2a + sVar5;
  if (iRam80069214 == 0) {
    uVar10 = 0;
    iVar6 = -0x7ff96db0;
    do {
      uVar10 = uVar10 + 1;
      *(short *)(iVar6 + 2) = *(short *)(iVar6 + 2) + sVar5;
      *(short *)(iVar6 + 0x12) = *(short *)(iVar6 + 0x12) + sVar5;
      *(short *)(iVar6 + 10) = *(short *)(iVar6 + 10) + sVar5;
      iVar6 = iVar6 + 0x18;
    } while (uVar10 < 3);
  }
  uVar10 = 1;
  uStack_48 = 0x1000;
  uStack_4c = 0;
  uStack_50 = 0x1000;
  uStack_54 = 0;
  uStack_58 = 0x1000;
  FUN_8004c11c(sRam801e3a2a,&uStack_58);
  FUN_8004affc(&uStack_58);
  FUN_8004b08c(0x80054374);
  do {
    iVar6 = uVar10 * 0x10;
    uStack_38 = *(undefined2 *)(iVar6 + *(int *)(iRam800979d4 + 0x18));
    uStack_36 = *(undefined2 *)(iVar6 + *(int *)(iRam800979d4 + 0x18) + 4);
    uStack_34 = *(undefined2 *)(iVar6 + *(int *)(iRam800979d4 + 0x18) + 8);
    FUN_8004b50c(&uStack_38,&uStack_30,auStack_20);
    iVar8 = uVar10 * 0x20;
    *(undefined4 *)(iVar8 + *(int *)(iRam800979d4 + 0x14)) = uStack_58;
    iVar6 = iRam800979d4;
    uVar10 = uVar10 + 1;
    *(undefined4 *)(iVar8 + *(int *)(iRam800979d4 + 0x14) + 4) = uStack_54;
    *(undefined4 *)(iVar8 + *(int *)(iVar6 + 0x14) + 8) = uStack_50;
    *(undefined4 *)(iVar8 + *(int *)(iVar6 + 0x14) + 0xc) = uStack_4c;
    *(undefined2 *)(iVar8 + *(int *)(iVar6 + 0x14) + 0x10) = uStack_48;
    *(undefined4 *)(iVar8 + *(int *)(iVar6 + 0x14) + 0x14) = uStack_30;
    *(undefined4 *)(iVar8 + *(int *)(iVar6 + 0x14) + 0x18) = uStack_2c;
    *(undefined4 *)(iVar8 + *(int *)(iVar6 + 0x14) + 0x1c) = uStack_28;
  } while (uVar10 < 7);
  FUN_801e1a14();
  pcRam801e3a20 = FUN_801e273c;
  pcRam801e3a24 = FUN_801e3170;
  (**(code **)((uint)bRam800674a4 * 4 + -0x7fe1c5e0))(param_1);
  if (cRam80068714 != cRam800979d0) {
    uVar10 = 0;
    if (cRam80068714 == '\x01') {
      puVar17 = (undefined4 *)0x80069220;
      puVar16 = (undefined4 *)0x80069308;
      puVar15 = (undefined4 *)0x800691b0;
      puVar14 = (undefined4 *)0x801e38c0;
      puVar12 = (undefined4 *)0x80069240;
      puVar11 = (undefined4 *)0x80069328;
      puVar9 = (uint *)0x80069230;
      puVar7 = (uint *)0x801e38b4;
      do {
        uVar1 = *puVar7;
        uVar2 = (int)puVar9 + 3U & 3;
        puVar13 = (uint *)(((int)puVar9 + 3U) - uVar2);
        *puVar13 = *puVar13 & -1 << (uVar2 + 1) * 8 | uVar1 >> (3 - uVar2) * 8;
        *puVar9 = uVar1;
        *puVar11 = 0;
        *puVar12 = 0x3c;
        uVar18 = puVar14[1];
        uVar19 = puVar14[2];
        uVar20 = puVar14[3];
        *puVar15 = *puVar14;
        puVar15[1] = uVar18;
        puVar15[2] = uVar19;
        puVar15[3] = uVar20;
        uVar18 = puVar14[5];
        uVar19 = puVar14[6];
        uVar20 = puVar14[7];
        puVar15[4] = puVar14[4];
        puVar15[5] = uVar18;
        puVar15[6] = uVar19;
        puVar15[7] = uVar20;
        *puVar16 = 0;
        *puVar17 = 0x3c;
        puVar17 = puVar17 + 1;
        puVar16 = puVar16 + 1;
        puVar15 = puVar15 + 8;
        puVar14 = puVar14 + 8;
        puVar12 = puVar12 + 1;
        puVar11 = puVar11 + 1;
        puVar9 = puVar9 + 1;
        uVar10 = uVar10 + 1;
        puVar7 = puVar7 + 1;
      } while (uVar10 < 3);
    }
    else {
      puVar7 = (uint *)0x80069168;
      iVar6 = 0;
      puVar16 = (undefined4 *)0x80069308;
      puVar15 = (undefined4 *)0x800691b0;
      puVar14 = (undefined4 *)0x801e392c;
      puVar12 = (undefined4 *)0x80069240;
      puVar11 = (undefined4 *)0x80069328;
      puVar13 = (uint *)0x80069230;
      puVar9 = (uint *)0x801e3920;
      do {
        iVar8 = uVar10 * 4;
        uVar1 = *puVar9;
        uVar2 = (int)puVar13 + 3U & 3;
        puVar4 = (uint *)(((int)puVar13 + 3U) - uVar2);
        *puVar4 = *puVar4 & -1 << (uVar2 + 1) * 8 | uVar1 >> (3 - uVar2) * 8;
        *puVar13 = uVar1;
        *puVar11 = 0;
        *puVar12 = 0x3c;
        uVar18 = puVar14[1];
        uVar19 = puVar14[2];
        uVar20 = puVar14[3];
        *puVar15 = *puVar14;
        puVar15[1] = uVar18;
        puVar15[2] = uVar19;
        puVar15[3] = uVar20;
        uVar18 = puVar14[5];
        uVar19 = puVar14[6];
        uVar20 = puVar14[7];
        puVar15[4] = puVar14[4];
        puVar15[5] = uVar18;
        puVar15[6] = uVar19;
        puVar15[7] = uVar20;
        *puVar16 = 0;
        *(undefined4 *)(iVar8 + -0x7ff96de0) = 0x3c;
        uVar1 = *(uint *)(iVar6 + -0x7fe1c674);
        uVar2 = *(uint *)(iVar6 + -0x7fe1c670);
        uVar3 = (int)puVar7 + 3U & 3;
        puVar4 = (uint *)(((int)puVar7 + 3U) - uVar3);
        *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | uVar1 >> (3 - uVar3) * 8;
        *puVar7 = uVar1;
        uVar1 = (int)puVar7 + 7U & 3;
        puVar4 = (uint *)(((int)puVar7 + 7U) - uVar1);
        *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 | uVar2 >> (3 - uVar1) * 8;
        puVar7[1] = uVar2;
        uVar1 = *(uint *)(iVar6 + -0x7fe1c66c);
        uVar2 = *(uint *)(iVar6 + -0x7fe1c668);
        uVar3 = (int)puVar7 + 0xbU & 3;
        puVar4 = (uint *)(((int)puVar7 + 0xbU) - uVar3);
        *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | uVar1 >> (3 - uVar3) * 8;
        puVar7[2] = uVar1;
        uVar1 = (int)puVar7 + 0xfU & 3;
        puVar4 = (uint *)(((int)puVar7 + 0xfU) - uVar1);
        *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 | uVar2 >> (3 - uVar1) * 8;
        puVar7[3] = uVar2;
        uVar1 = *(uint *)(iVar6 + -0x7fe1c664);
        uVar2 = *(uint *)(iVar6 + -0x7fe1c660);
        uVar3 = (int)puVar7 + 0x13U & 3;
        puVar4 = (uint *)(((int)puVar7 + 0x13U) - uVar3);
        *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | uVar1 >> (3 - uVar3) * 8;
        puVar7[4] = uVar1;
        uVar1 = (int)puVar7 + 0x17U & 3;
        puVar4 = (uint *)(((int)puVar7 + 0x17U) - uVar1);
        *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 | uVar2 >> (3 - uVar1) * 8;
        puVar7[5] = uVar2;
        puVar7 = puVar7 + 6;
        iVar6 = iVar6 + 0x18;
        puVar16 = puVar16 + 1;
        puVar15 = puVar15 + 8;
        puVar14 = puVar14 + 8;
        puVar12 = puVar12 + 1;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
        puVar9 = puVar9 + 1;
        uVar10 = uVar10 + 1;
        *(undefined4 *)(iVar8 + -0x7ff96d08) = 0;
        *(undefined4 *)(iVar8 + -0x7ff96df0) = 0x3c;
      } while (uVar10 < 3);
    }
  }
  FUN_8002a2b8();
  return;
}


==== FUNCTION 801e273c .. 801e282b
// callers:

void FUN_801e273c(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  if (cRam80068714 < '\x01') {
    iVar1 = (int)sRam801e5868;
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = iVar1 + 0x7ff;
    }
    iVar2 = (int)*(short *)((uRam800774dc & 0x3f) * 0x80 + -0x7ffae48c) *
            (0x200 - (iVar1 + -0x800) / 2) +
            *(short *)((iVar1 + (iVar2 >> 0xb) * -0x800 & 0xfffU) * 2 + -0x7ffae48c) * 0xa00;
    iVar1 = iVar2 + 0x1000000;
    if (iVar1 < 0) {
      iVar1 = iVar2 + 0x1001fff;
    }
    FUN_801e1e78(1,iVar1 >> 0xd,param_1);
  }
  else {
    FUN_801e282c();
    if ('\0' < cRam801e586e) {
      FUN_801e3008();
    }
  }
  return;
}


==== FUNCTION 801e282c .. 801e286b
// callers: 801e2754

void FUN_801e282c(void)

{
  (**(code **)(sRam801e5860 * 4 + -0x7fe1c620))();
  return;
}


==== FUNCTION 801e286c .. 801e293b
// callers:

void FUN_801e286c(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  sRam801e586c = sRam801e586c + sRam800774e8;
  iVar2 = (int)sRam801e586c;
  if (0x3f < iVar2) {
    iVar2 = 0x40;
    sRam801e586c = 0;
    sRam801e5860 = sRam801e5860 + 1;
  }
  iVar2 = (int)*(short *)((uRam800774dc & 0x3f) * 0x80 + -0x7ffae48c) * (iVar2 * -8 + 0x400) +
          *(short *)((uRam801e5868 & 0xfff) * 2 + -0x7ffae48c) * 0x1000;
  iVar1 = iVar2 + 0x1000000;
  if (iVar1 < 0) {
    iVar1 = iVar2 + 0x1001fff;
  }
  FUN_801e1e78(1,iVar1 >> 0xd,param_1);
  return;
}


==== FUNCTION 801e293c .. 801e2b8b
// callers:

void FUN_801e293c(int param_1)

{
  int iVar1;
  ushort *puVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = (short)uRam801e5868 + -0x800;
  if (iVar1 < 0) {
    iVar1 = (short)uRam801e5868 + -0x7f1;
  }
  iVar1 = 0x44 - (iVar1 >> 4);
  uRam801e586a = (undefined2)iVar1;
  iVar1 = (uint)uRam801e5868 + iVar1 * iRam800774e8;
  uRam801e5868 = (ushort)iVar1;
  if (0xbff < iVar1 * 0x10000 >> 0x10) {
    uRam801e5868 = 0xc00;
    sRam801e5860 = sRam801e5860 + 1;
  }
  iVar3 = (int)(short)uRam801e5868;
  iVar1 = iVar3;
  if (iVar3 < 0) {
    iVar1 = iVar3 + 0x7ff;
  }
  iVar1 = (int)*(short *)((uRam800774dc & 0x3f) * 0x80 + -0x7ffae48c) *
          (0x200 - (iVar3 + -0x800) / 2) +
          *(short *)((iVar3 + (iVar1 >> 0xb) * -0x800 & 0xfffU) * 2 + -0x7ffae48c) * 0xa00;
  iVar3 = iVar1 + 0x1000000;
  if (iVar3 < 0) {
    iVar3 = iVar1 + 0x1001fff;
  }
  FUN_801e1e78(1,iVar3 >> 0xd,param_1);
  puVar2 = (ushort *)((uRam801e5868 & 0xfff) * 2 + -0x7ffae48c);
  iVar3 = *(int *)(param_1 + 0xc);
  iVar1 = (uint)*puVar2 << 0x10;
  iVar1 = 0x1000 - ((iVar1 >> 0x10) - (iVar1 >> 0x1f) >> 1);
  *(int *)(iVar3 + 0x110) = iVar1;
  *(int *)(iVar3 + 0x108) = iVar1;
  iVar1 = iRam800979d4;
  iVar3 = (uint)*puVar2 << 0x10;
  *(int *)(*(int *)(param_1 + 0xc) + 0x10c) = ((iVar3 >> 0x10) - (iVar3 >> 0x1f) >> 1) + 0x1000;
  iVar4 = *(int *)(*(int *)(iVar1 + 0xc) + 0xddc);
  iRam801e3a50 = **(short **)(iVar4 + 4) * 3 >> 3;
  iVar1 = *(short *)(*(int *)(iVar4 + 4) + 2) * 0x600;
  iVar3 = *(int *)(*(int *)(param_1 + 0xc) + 0x11c) * 0x600 >> 0xc;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iRam801e3a54 = (((iVar1 >> 0xc) - iVar3) * *(int *)(*(int *)(param_1 + 0xc) + 0x10c) >> 0xc) +
                 iVar3;
  iRam801e3a58 = *(short *)(*(int *)(iVar4 + 4) + 4) * 3 >> 3;
  return;
}


==== FUNCTION 801e2b8c .. 801e2df3
// callers:

void FUN_801e2b8c(int param_1)

{
  int iVar1;
  uint uVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = (short)uRam801e5868 + -0xc00;
  if (iVar1 < 0) {
    iVar1 = (short)uRam801e5868 + -0xbe1;
  }
  iVar1 = (iVar1 >> 5) + 0x20;
  uRam801e586a = (undefined2)iVar1;
  iVar1 = (uint)uRam801e5868 + iVar1 * iRam800774e8;
  iVar5 = iVar1 * 0x10000 >> 0x10;
  uRam801e5868 = (ushort)iVar1;
  if (0x13ff < iVar5) {
    iVar5 = 0x1400;
    uRam801e5868 = 0x400;
    uRam801e586a = 8;
    sRam801e5860 = sRam801e5860 + 1;
  }
  bRam801e586e = bRam801e586e | (byte)((iVar5 + -0xc00) / 0x500);
  iVar1 = iVar5;
  if (iVar5 < 0) {
    iVar1 = iVar5 + 0x7ff;
  }
  uVar2 = iVar5 + (iVar1 >> 0xb) * -0x800;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar1 = (int)*(short *)((uVar2 & 0xfff) * 2 + -0x7ffae48c) * ((iVar5 >> 0xc) * 0x600 + 0xa00);
  iVar4 = iVar1 + 0x1000000;
  if (iVar4 < 0) {
    iVar4 = iVar1 + 0x1001fff;
  }
  FUN_801e1e78(1,iVar4 >> 0xd,param_1);
  puVar3 = (ushort *)((uRam801e5868 & 0xfff) * 2 + -0x7ffae48c);
  iVar4 = *(int *)(param_1 + 0xc);
  iVar1 = (uint)*puVar3 << 0x10;
  iVar1 = 0x1000 - ((iVar1 >> 0x10) - (iVar1 >> 0x1f) >> 1);
  *(int *)(iVar4 + 0x110) = iVar1;
  *(int *)(iVar4 + 0x108) = iVar1;
  iVar1 = iRam800979d4;
  *(int *)(*(int *)(param_1 + 0xc) + 0x10c) =
       (int)(short)*puVar3 / ((iVar5 >> 0xc) * 2 + 2) + 0x1000;
  iVar4 = *(int *)(*(int *)(iVar1 + 0xc) + 0xddc);
  iRam801e3a50 = **(short **)(iVar4 + 4) * 3 >> 3;
  iVar1 = *(short *)(*(int *)(iVar4 + 4) + 2) * 0x600;
  iVar5 = *(int *)(*(int *)(param_1 + 0xc) + 0x11c) * 0x600 >> 0xc;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iRam801e3a54 = (((iVar1 >> 0xc) - iVar5) * *(int *)(*(int *)(param_1 + 0xc) + 0x10c) >> 0xc) +
                 iVar5;
  iRam801e3a58 = *(short *)(*(int *)(iVar4 + 4) + 4) * 3 >> 3;
  return;
}


==== FUNCTION 801e2df4 .. 801e3007
// callers:

void FUN_801e2df4(int param_1)

{
  int iVar1;
  int iVar2;
  ushort *puVar3;
  int iVar4;
  
  iVar1 = (short)uRam801e5868 + -0x400;
  if (iVar1 < 0) {
    iVar1 = (short)uRam801e5868 + -0x3e1;
  }
  iVar1 = (iVar1 >> 5) + 0x10;
  uRam801e586a = (undefined2)iVar1;
  iVar1 = (uint)uRam801e5868 + iVar1 * iRam800774e8;
  iVar2 = iVar1 * 0x10000 >> 0x10;
  uRam801e5868 = (ushort)iVar1;
  if (0x7ff < iVar2) {
    iVar2 = 0x800;
    uRam801e586a = 0x80;
    uRam801e5868 = 0x800;
    uRam801e5860 = 0;
  }
  iVar1 = (int)*(short *)((uRam800774dc & 0x3f) * 0x80 + -0x7ffae48c) * (iVar2 + -0x400) +
          *(short *)((uRam801e5868 & 0xfff) * 2 + -0x7ffae48c) * 0x1000;
  iVar2 = iVar1 + 0x1000000;
  if (iVar2 < 0) {
    iVar2 = iVar1 + 0x1001fff;
  }
  FUN_801e1e78(1,iVar2 >> 0xd,param_1);
  puVar3 = (ushort *)((uRam801e5868 & 0xfff) * 2 + -0x7ffae48c);
  iVar2 = *(int *)(param_1 + 0xc);
  iVar1 = (uint)*puVar3 << 0x10;
  iVar1 = 0x1000 - ((iVar1 >> 0x10) - (iVar1 >> 0x1f) >> 1);
  *(int *)(iVar2 + 0x110) = iVar1;
  *(int *)(iVar2 + 0x108) = iVar1;
  iVar1 = iRam800979d4;
  iVar2 = (int)(short)*puVar3;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 3;
  }
  *(int *)(*(int *)(param_1 + 0xc) + 0x10c) = (iVar2 >> 2) + 0x1000;
  iVar4 = *(int *)(*(int *)(iVar1 + 0xc) + 0xddc);
  iRam801e3a50 = **(short **)(iVar4 + 4) * 3 >> 3;
  iVar1 = *(short *)(*(int *)(iVar4 + 4) + 2) * 0x600;
  iVar2 = *(int *)(*(int *)(param_1 + 0xc) + 0x11c) * 0x600 >> 0xc;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iRam801e3a54 = (((iVar1 >> 0xc) - iVar2) * *(int *)(*(int *)(param_1 + 0xc) + 0x10c) >> 0xc) +
                 iVar2;
  iRam801e3a58 = *(short *)(*(int *)(iVar4 + 4) + 4) * 3 >> 3;
  return;
}


==== FUNCTION 801e3008 .. 801e3017
// callers: 801e2770

void FUN_801e3008(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (int)(short)uRam801e5864;
  iVar1 = (uint)uRam801e5864 + iRam800774e8 * 4;
  uRam801e5864 = (ushort)iVar1;
  iVar2 = 0;
  if (0x3f < iVar1 * 0x10000 >> 0x10) {
    uRam801e5864 = 0x40;
  }
  do {
    iVar1 = iVar3;
    if (iVar3 < (short)uRam801e5864) {
      do {
        FUN_801e3648(iVar2,iVar1);
        iVar1 = iVar1 + 1;
      } while (iVar1 < (short)uRam801e5864);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  FUN_8004affc(0x800613b8);
  FUN_8004b08c(0x800613b8);
  iVar1 = 0;
  do {
    iVar2 = (int)sRam801e5862;
    if (iVar2 < (short)uRam801e5864) {
      do {
        FUN_801e3310(iVar1,iVar2);
        iVar2 = iVar2 + 1;
      } while (iVar2 < (short)uRam801e5864);
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  if (0 < (int)sRam801e5862 / (int)(short)uRam801e5864) {
    uRam801e5864 = 0;
    sRam801e5862 = 0;
    iVar1 = FUN_800500fc();
    uRam801e5866 = (undefined2)(iVar1 >> 3);
    uRam801e586e = 0;
  }
  return;
}


==== FUNCTION 801e3018 .. 801e316f
// callers:

void FUN_801e3018(int param_1)

{
  short sVar1;
  short in_v0;
  short sVar2;
  short in_v1;
  int iVar3;
  int iVar4;
  
  sVar1 = *(short *)(param_1 + 0x5864);
  sVar2 = in_v0 + in_v1 * 4;
  *(short *)(param_1 + 0x5864) = sVar2;
  iVar4 = 0;
  if (0x3f < sVar2) {
    *(undefined2 *)(param_1 + 0x5864) = 0x40;
  }
  do {
    iVar3 = (int)sVar1;
    if ((int)sVar1 < (int)*(short *)(param_1 + 0x5864)) {
      do {
        FUN_801e3648(iVar4,iVar3);
        iVar3 = iVar3 + 1;
      } while (iVar3 < sRam801e5864);
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 2);
  FUN_8004affc(0x800613b8);
  FUN_8004b08c(0x800613b8);
  iVar4 = 0;
  do {
    iVar3 = (int)sRam801e5862;
    if (iVar3 < sRam801e5864) {
      do {
        FUN_801e3310(iVar4,iVar3);
        iVar3 = iVar3 + 1;
      } while (iVar3 < sRam801e5864);
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 2);
  if (0 < (int)sRam801e5862 / (int)sRam801e5864) {
    sRam801e5864 = 0;
    sRam801e5862 = 0;
    iVar4 = FUN_800500fc();
    uRam801e5866 = (undefined2)(iVar4 >> 3);
    uRam801e586e = 0;
  }
  return;
}


==== FUNCTION 801e3170 .. 801e330f
// callers:

void FUN_801e3170(void)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined2 uStack_28;
  undefined2 uStack_26;
  undefined2 uStack_24;
  
  FUN_8004affc(0x800613b8);
  FUN_8004b08c(0x800613b8);
  iVar4 = 0;
  do {
    iVar2 = (int)sRam801e5862;
    if (iVar2 < sRam801e5864) {
      do {
        iVar3 = (short)iVar2 * 0x3c + (short)iVar4 * 0xf00;
        uStack_28 = *(undefined2 *)(iVar3 + -0x7fe1c5a0);
        uStack_26 = *(undefined2 *)(iVar3 + -0x7fe1c59c);
        uStack_24 = *(undefined2 *)(iVar3 + -0x7fe1c598);
        uVar1 = *(undefined1 *)(iVar3 + -0x7fe1c570);
        FUN_80035f10(uVar1,uVar1,uVar1,&uStack_28,cRam80058522 + -0x3a,cRam80058523 + -0x3a,
                     sRam80058528 + 0x380,0x3a,0x3a,uRam8005852a,
                     (int)*(short *)(iVar3 + -0x7fe1c570) / (int)*(short *)(iVar3 + -0x7fe1c56e),2,
                     uRam800774e4);
        iVar2 = iVar2 + 1;
      } while (iVar2 * 0x10000 >> 0x10 < (int)sRam801e5864);
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 * 0x10000 >> 0x10 < 2);
  return;
}


==== FUNCTION 801e3310 .. 801e3547
// callers: 801e30e4

void FUN_801e3310(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  
  iVar3 = param_2 * 0x3c + param_1 * 0xf00;
  piVar6 = (int *)(iVar3 + -0x7fe1c5a0);
  iVar4 = *(int *)(iVar3 + -0x7fe1c57c) * iRam800774e8;
  iVar1 = iRam800774e8 * iRam800774e8 * 4;
  *(int *)(iVar3 + -0x7fe1c57c) = *(int *)(iVar3 + -0x7fe1c57c) + iRam800774e8 * -4;
  *piVar6 = *piVar6 * 0x1000 + *(int *)(iVar3 + -0x7fe1c590) * *(int *)(iVar3 + -0x7fe1c580) * 4 >>
            0xc;
  *(int *)(iVar3 + -0x7fe1c59c) = *(int *)(iVar3 + -0x7fe1c59c) + iVar4 + (iVar1 >> 1);
  *(int *)(iVar3 + -0x7fe1c598) =
       *(int *)(iVar3 + -0x7fe1c598) * 0x1000 +
       *(int *)(iVar3 + -0x7fe1c588) * *(int *)(iVar3 + -0x7fe1c578) * 4 >> 0xc;
  if (*(int *)(iVar3 + -0x7fe1c59c) < 1) {
    *(undefined4 *)(iVar3 + -0x7fe1c59c) = 0;
    *(undefined2 *)(iVar3 + -0x7fe1c570) = 0;
  }
  uStack_18 = *(undefined2 *)piVar6;
  uStack_16 = *(undefined2 *)(iVar3 + -0x7fe1c59c);
  uStack_14 = *(undefined2 *)(iVar3 + -0x7fe1c598);
  iVar4 = (uint)*(ushort *)(iVar3 + -0x7fe1c570) + iRam800774e8 * -2;
  *(short *)(iVar3 + -0x7fe1c570) = (short)iVar4;
  iVar4 = iVar4 * 0x10000 >> 0x10;
  if (iVar4 < *(short *)(iVar3 + -0x7fe1c56e)) {
    *(undefined2 *)(iVar3 + -0x7fe1c570) = 0;
    sRam801e5862 = sRam801e5862 + (short)param_1;
  }
  iVar5 = (int)*(short *)(iVar3 + -0x7fe1c56c) + iRam800774e8 * 0x200;
  iVar1 = iVar5;
  if (iVar5 < 0) {
    iVar1 = iVar5 + 0x7ff;
  }
  uVar2 = iVar5 + (iVar1 >> 0xb) * -0x800;
  *(short *)(iVar3 + -0x7fe1c56c) = (short)uVar2;
  uVar2 = *(short *)((uVar2 & 0xfff) * 2 + -0x7ffae48c) * iVar4;
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 + 0xfff;
  }
  uVar2 = uVar2 >> 0xc & 0xff;
  FUN_80035f10(uVar2,uVar2,uVar2,&uStack_18,cRam80058522 + -0x3a,cRam80058523 + -0x3a,
               sRam80058528 + 0x380,0x3a,0x3a,uRam8005852a,
               (int)*(short *)(iVar3 + -0x7fe1c570) / (int)*(short *)(iVar3 + -0x7fe1c56e),2,
               uRam800774e4);
  return;
}


==== FUNCTION 801e3548 .. 801e3647
// callers:

undefined4 FUN_801e3548(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  FUN_8002aca0(0x801e3800,0x801e380c,0x801e386c);
  uVar1 = FUN_801e1d08(param_1);
  FUN_801e1e78(0,0,0);
  uRam801e3a2a = 0;
  uRam801e3a2c = 0;
  uRam801e3a28 = 0xff;
  uRam801e5864 = 0;
  uRam801e5862 = 0;
  iVar2 = *(int *)(iRam800979d4 + 0xc);
  *(undefined4 *)(iVar2 + 0x110) = 0x1000;
  *(undefined4 *)(iVar2 + 0x10c) = 0x1000;
  *(undefined4 *)(iVar2 + 0x108) = 0x1000;
  uRam801e3a40 = 0;
  uRam801e3a44 = 0x400;
  uRam801e3a48 = 0;
  iVar2 = FUN_800500fc();
  uRam801e5866 = (short)(iVar2 >> 3);
  uRam801e5868 = 0x800;
  uRam801e5860 = 0;
  uRam801e586c = 0;
  uRam801e586a = 0x80;
  uRam801e586e = 0;
  return uVar1;
}


==== FUNCTION 801e3648 .. 801e37ff
// callers: 801e307c

void FUN_801e3648(int param_1,int param_2)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  uVar3 = uRam801e3a58;
  uVar2 = uRam801e3a54;
  iVar6 = param_2 * 0x3c + param_1 * 0xf00;
  *(undefined4 *)(iVar6 + -0x7fe1c5a0) = uRam801e3a50;
  *(undefined4 *)(iVar6 + -0x7fe1c59c) = uVar2;
  *(undefined4 *)(iVar6 + -0x7fe1c598) = uVar3;
  *(undefined4 *)(iVar6 + -0x7fe1c594) = uRam801e3a5c;
  iVar4 = FUN_800500fc();
  iVar7 = iVar4;
  if (iVar4 < 0) {
    iVar7 = iVar4 + 0x3ff;
  }
  uVar5 = ((uint)uRam801e5866 + param_1 * 0x800 + iVar4 + (iVar7 >> 10) * -0x400) - 0x200 & 0xfff;
  sVar1 = *(short *)((uVar5 + 0x400) * 2 + -0x7ffae48c);
  *(undefined4 *)(iVar6 + -0x7fe1c58c) = 0;
  *(int *)(iVar6 + -0x7fe1c590) = (int)sVar1 << 1;
  *(int *)(iVar6 + -0x7fe1c588) = (int)*(short *)(uVar5 * 2 + -0x7ffae48c) << 1;
  iVar4 = FUN_800500fc();
  iVar7 = iVar4;
  if (iVar4 < 0) {
    iVar7 = iVar4 + 7;
  }
  *(int *)(iVar6 + -0x7fe1c580) = iVar4 + (iVar7 >> 3) * -8 + 4;
  iVar4 = FUN_800500fc();
  iVar7 = iVar4;
  if (iVar4 < 0) {
    iVar7 = iVar4 + 0xf;
  }
  *(int *)(iVar6 + -0x7fe1c57c) = iVar4 + (iVar7 >> 4) * -0x10 + 0x80;
  iVar4 = FUN_800500fc();
  iVar7 = iVar4;
  if (iVar4 < 0) {
    iVar7 = iVar4 + 7;
  }
  *(int *)(iVar6 + -0x7fe1c578) = iVar4 + (iVar7 >> 3) * -8 + 4;
  *(undefined1 *)(iVar6 + -0x7fe1c568) = 1;
  *(undefined2 *)(iVar6 + -0x7fe1c570) = 0xff;
  iVar7 = FUN_800500fc();
  *(short *)(iVar6 + -0x7fe1c56c) = (short)(iVar7 >> 3);
  iVar7 = FUN_800500fc();
  *(short *)(iVar6 + -0x7fe1c56e) =
       (short)iVar7 +
       ((short)((ulonglong)((longlong)iVar7 * 0x55555556) >> 0x20) - (short)(iVar7 >> 0x1f)) * -3 +
       3;
  return;
}


