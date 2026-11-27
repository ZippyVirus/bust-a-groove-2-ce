==== FUNCTION 801e17cc .. 801e1857
// callers: 801e2214 801e2394

void FUN_801e17cc(uint param_1)

{
  undefined2 uStack_18;
  short sStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  
  if (bRam801e4fac != param_1) {
    uStack_18 = uRam800587a4;
    uStack_14 = 0x10;
    uStack_12 = 1;
    sStack_16 = sRam800587a6 + (ushort)*(byte *)(param_1 + 0x801e4df8);
    FUN_8004d044(&uStack_18,(int)sRam800585c4,sRam800585c6 + 10);
    bRam801e4fac = (byte)param_1;
  }
  return;
}


==== FUNCTION 801e1858 .. 801e18e7
// callers: 801e2254 801e23b0

void FUN_801e1858(uint param_1)

{
  short sStack_18;
  short sStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  
  if (bRam801e4fad != param_1) {
    sStack_18 = sRam800585c4;
    uStack_14 = 0x10;
    uStack_12 = 1;
    sStack_16 = sRam800585c6 + (ushort)*(byte *)(param_1 + 0x801e4dfc);
    FUN_8004d044(&sStack_18,(int)sRam800585c4,sRam800585c6 + 9);
    bRam801e4fad = (byte)param_1;
  }
  return;
}


==== FUNCTION 801e18e8 .. 801e197f
// callers: 801e22d4 801e2408

void FUN_801e18e8(int param_1,uint param_2)

{
  undefined2 uStack_18;
  short sStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  
  if (*(byte *)(param_1 + -0x7fe1b050) != param_2) {
    uStack_14 = 0x10;
    uStack_12 = 1;
    sStack_16 = sRam800587a6 + (short)param_1 + ((ushort)param_2 ^ 1) * 4;
    uStack_18 = uRam800587a4;
    FUN_8004d044(&uStack_18,(int)sRam800585f4,(int)sRam800585f6 + param_1 + 2);
    *(byte *)(param_1 + -0x7fe1b050) = (byte)param_2;
  }
  return;
}


==== FUNCTION 801e1980 .. 801e19e7
// callers: 801e1bf4

void FUN_801e1980(undefined4 *param_1,undefined4 *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 in_zero;
  undefined4 in_at;
  int iVar3;
  uint uVar4;
  
  setCopReg(2,in_zero,uRam801e4e00);
  setCopReg(2,in_at,uRam801e4e04);
  setCopReg(2,0x13,uRam801e4e08);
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


==== FUNCTION 801e19e8 .. 801e1adf
// callers: 801e1b88 801e1be4

void FUN_801e19e8(undefined4 param_1,ushort *param_2,undefined4 *param_3,undefined4 *param_4,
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


==== FUNCTION 801e1ae0 .. 801e1ae7
// callers: 801e3a80

void FUN_801e1ae0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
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
    sVar4 = -0x1900;
    iVar3 = 0;
    iVar2 = 0x1f800000;
    do {
      *(short *)(iVar2 + 0x1f8) = sVar4;
      sVar4 = sVar4 + 0x280;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 2;
    } while (iVar3 < 0x15);
    uVar11 = 0;
    iVar13 = -0x1900;
    FUN_801e19e8(0xffffe700,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar3 = 0;
    iVar2 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x280;
      FUN_801e19e8(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e1980(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e4fb4 + iRam800774ec * 16000 + iVar2);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar4 = (short)*puVar6;
          if (sVar4 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e1d5c;
            sVar4 = (short)*puVar6;
          }
          if (((sVar4 < 0x200) || ((short)puVar6[1] < 0x200)) ||
             (((short)*puVar9 < 0x200 || ((short)puVar9[1] < 0x200)))) {
            puVar5[2] = *puVar6;
            puVar5[4] = puVar6[1];
            puVar5[6] = *puVar9;
            puVar5[8] = puVar9[1];
            *(undefined2 *)(puVar5 + 1) = *puVar10;
            *(char *)((int)puVar5 + 6) = (char)puVar10[1];
            iVar1 = iRam800774e4;
            *puVar5 = *puVar5 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
            *(uint *)(iVar1 + 0x3ffc) =
                 *(uint *)(iVar1 + 0x3ffc) & 0xff000000 | (uint)puVar5 & 0xffffff;
          }
        }
LAB_801e1d5c:
        puVar10 = puVar10 + 2;
        puVar5 = puVar5 + 10;
        puVar9 = puVar9 + 1;
        puVar6 = puVar6 + 1;
        iVar7 = iVar7 + 4;
      } while ((int)puVar5 < (int)(puVar8 + 200));
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 800;
      puVar9 = puVar12;
    } while (iVar3 < 0x14);
  }
  return;
}


==== FUNCTION 801e1ae8 .. 801e1dbb
// callers:

void FUN_801e1ae8(void)

{
  int iVar1;
  int in_v0;
  int iVar2;
  int iVar3;
  short sVar4;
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
    sVar4 = -0x1900;
    iVar3 = 0;
    iVar2 = 0x1f800000;
    do {
      *(short *)(iVar2 + 0x1f8) = sVar4;
      sVar4 = sVar4 + 0x280;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 2;
    } while (iVar3 < 0x15);
    uVar11 = 0;
    iVar13 = -0x1900;
    FUN_801e19e8(0xffffe700,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar3 = 0;
    iVar2 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x280;
      FUN_801e19e8(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e1980(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e4fb4 + iRam800774ec * 16000 + iVar2);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar4 = (short)*puVar6;
          if (sVar4 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e1d5c;
            sVar4 = (short)*puVar6;
          }
          if (((sVar4 < 0x200) || ((short)puVar6[1] < 0x200)) ||
             (((short)*puVar9 < 0x200 || ((short)puVar9[1] < 0x200)))) {
            puVar5[2] = *puVar6;
            puVar5[4] = puVar6[1];
            puVar5[6] = *puVar9;
            puVar5[8] = puVar9[1];
            *(undefined2 *)(puVar5 + 1) = *puVar10;
            *(char *)((int)puVar5 + 6) = (char)puVar10[1];
            iVar1 = iRam800774e4;
            *puVar5 = *puVar5 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
            *(uint *)(iVar1 + 0x3ffc) =
                 *(uint *)(iVar1 + 0x3ffc) & 0xff000000 | (uint)puVar5 & 0xffffff;
          }
        }
LAB_801e1d5c:
        puVar10 = puVar10 + 2;
        puVar5 = puVar5 + 10;
        puVar9 = puVar9 + 1;
        puVar6 = puVar6 + 1;
        iVar7 = iVar7 + 4;
      } while ((int)puVar5 < (int)(puVar8 + 200));
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 800;
      puVar9 = puVar12;
    } while (iVar3 < 0x14);
  }
  return;
}


==== FUNCTION 801e1dbc .. 801e2057
// callers: 801e4c74

void FUN_801e1dbc(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  iVar2 = 0x5f;
  puVar1 = (undefined1 *)0x801e5b9c;
  uRam801e5c6c = 0;
  uRam801e5c70 = 0;
  uRam801e5c74 = 0;
  uRam801e5c88 = 0;
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -0x20;
  } while (-1 < iVar2);
  uRam801e5bbc = 1;
  iVar2 = -0x7fe1a444;
  uRam801e5bbd = 0;
  uRam801e5bbe = 0;
  uRam801e5bbf = 0xff;
  uRam801e5bc0 = FUN_801e3820(7);
  uRam801e5bc2 = FUN_801e3820(5);
  uRam801e5bc4 = 0;
  uRam801e5bc8 = **(undefined2 **)(iRam800979d4 + 0x18);
  uRam801e5bca = *(undefined2 *)(*(int *)(iRam800979d4 + 0x18) + 4);
  uRam801e5bcc = *(undefined2 *)(*(int *)(iRam800979d4 + 0x18) + 8);
  uRam801e5bf0 = 0;
  uRam801e5be8 = 0;
  uRam801e5bf2 = 0xfe00;
  uRam801e5bea = 0xfe00;
  uRam801e5bf4 = 0;
  uRam801e5bec = 0;
  uRam801e5bd0 = uRam801e5bc8;
  uRam801e5bd2 = uRam801e5bca;
  uRam801e5bd4 = uRam801e5bcc;
  uRam801e5bd8 = uRam801e5bc8;
  uRam801e5bda = uRam801e5bca;
  uRam801e5bdc = uRam801e5bcc;
  do {
    *(undefined2 *)(iVar2 + 0x4c) = 0;
    *(undefined2 *)(iVar2 + 0x3c) = 0;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    *(undefined2 *)(iVar2 + 0x3e) = 0;
    if (iVar2 == -0x7fe1a444) {
      uRam801e5c0c = 0xfb40;
    }
    else {
      *(undefined2 *)(iVar2 + 0x50) = 0x4c0;
    }
    *(undefined2 *)(iVar2 + 0x6c) = 0;
    *(undefined2 *)(iVar2 + 0x5c) = 0;
    *(undefined2 *)(iVar2 + 0x6e) = 0;
    *(undefined2 *)(iVar2 + 0x5e) = 0;
    *(undefined2 *)(iVar2 + 0x70) = 0;
    *(undefined2 *)(iVar2 + 0x60) = 0;
    *(undefined2 *)(iVar2 + 0x40) = *(undefined2 *)(iVar2 + 0x50);
    iVar2 = iVar2 + 8;
  } while (iVar2 < -0x7fe1a434);
  uRam801e5c42 = 0x20;
  uRam801e5c43 = 0x28;
  uRam801e5c4a = 0x20;
  uRam801e5c4b = 0x18;
  uRam801e5c52 = 0x18;
  uRam801e5c53 = 0x20;
  uRam801e5c3c = uRam800586aa;
  cRam801e5c50 = cRam80058762;
  uRam801e5c3e = uRam800586a8;
  uRam801e5c40 = uRam800586a2;
  uRam801e5c41 = uRam800586a3;
  uRam801e5c44 = uRam800586da;
  uRam801e5c46 = uRam800586d8;
  uRam801e5c48 = uRam800586d2;
  uRam801e5c49 = uRam800586d3;
  uRam801e5c4c = uRam8005876a;
  uRam801e5c4e = uRam80058768;
  uRam801e5c51 = uRam80058763;
  uRam801e5c54 = uRam8005876a;
  uRam801e5c56 = uRam80058768;
  cRam801e5c58 = cRam80058762 + '\x18';
  uRam801e5c59 = uRam80058763;
  uRam801e5c5a = 0x18;
  uRam801e5c62 = 0x18;
  uRam801e5c6a = 0x18;
  uRam801e5c5b = 0x20;
  uRam801e5c63 = 0x20;
  uRam801e5c6b = 0x20;
  uRam801e5c78 = 0;
  uRam801e5c79 = 1;
  uRam801e5c7a = 0;
  uRam801e5c7c = 0;
  uRam801e5c80 = 0;
  uRam801e5c84 = 0;
  uRam801e5c5c = uRam8005870a;
  uRam801e5c5e = uRam80058708;
  uRam801e5c60 = uRam80058702;
  uRam801e5c61 = uRam80058703;
  uRam801e5c64 = uRam8005873a;
  uRam801e5c66 = uRam80058738;
  uRam801e5c68 = uRam80058732;
  uRam801e5c69 = uRam80058733;
  return;
}


==== FUNCTION 801e2058 .. 801e205f
// callers: 801e4a24

void FUN_801e2058(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  
  if ((uRam80068704 & 1) != 0) {
    uRam801e5c6c = uRam801e5c6c + 1;
  }
  if ((cRam800674a4 != '\0') || (iRam800774e8 == 0)) goto LAB_801e2420;
  iVar1 = *(int *)(iRam800979d4 + 0xc);
  FUN_8001ded8(iVar1 + 0xc00,*(undefined4 *)(iVar1 + 0xc28));
  FUN_8004bf7c(iRam801e5c88,*(undefined4 *)(iVar1 + 0xc28));
  if ((iRam801e5c88 != 0) && (iRam801e5c88 = iRam801e5c88 + iRam800774e8 * 0x14, 0 < iRam801e5c88))
  {
    iRam801e5c88 = 0;
  }
  if (((uRam80068704 & 0x40) != 0) || (uRam801e5c6c == 0)) {
    iRam801e5c74 = iRam801e5c74 + iRam800774e8;
    if (0x10 < iRam801e5c74) {
      if ('\0' < cRam80068714) {
        FUN_801e2514();
        FUN_801e2654();
      }
      iRam801e5c74 = 0;
    }
    iRam801e5c70 = iRam801e5c70 + iRam800774e8;
    if (0x20 < iRam801e5c70) {
      if ('\x01' < cRam80068714) {
        FUN_801e2474(0x14);
      }
      iRam801e5c70 = 0;
    }
    iRam801e5c7c = iRam801e5c7c - iRam800774e8;
    if (iRam801e5c7c < 1) {
      bRam801e5c78 = bRam801e5c78 ^ 1;
      FUN_801e17cc(bRam801e5c78);
      iRam801e5c7c = 0x14;
    }
    iRam801e5c80 = iRam801e5c80 - iRam800774e8;
    if (iRam801e5c80 < 1) {
      bRam801e5c79 = bRam801e5c79 ^ 1;
      FUN_801e1858(bRam801e5c79);
      iRam801e5c80 = 0x14;
    }
    iRam801e5c84 = iRam801e5c84 - iRam800774e8;
    if (iRam801e5c84 < 1) {
      uRam801e5c7a = uRam801e5c7a + 1 & 0xf;
      uVar2 = 0;
      do {
        uVar3 = uVar2 + 1;
        FUN_801e18e8(uVar2,((int)(uint)*(byte *)((short)uRam801e5c7a + -0x7fe1b1f4) >>
                            (uVar2 & 0x1f) & 1U) != 0);
        uVar2 = uVar3;
      } while ((int)uVar3 < 4);
      iRam801e5c84 = 10;
    }
    goto LAB_801e2420;
  }
  if ((uRam80068704 & 1) == 0) goto LAB_801e2420;
  if ((uRam801e5c6c & 1) == 0) {
    if ('\0' < cRam80068714) {
      FUN_801e2514();
    }
    if ((uRam801e5c6c & 1) != 0) goto LAB_801e2330;
  }
  else {
LAB_801e2330:
    if ('\0' < cRam80068714) {
      FUN_801e2654();
    }
  }
  if (((uRam801e5c6c & 3) == 0) && ('\x01' < cRam80068714)) {
    FUN_801e2474(0x28);
  }
  bRam801e5c78 = bRam801e5c78 ^ 1;
  FUN_801e17cc(bRam801e5c78);
  bRam801e5c79 = bRam801e5c79 ^ 1;
  FUN_801e1858(bRam801e5c79);
  uRam801e5c7a = uRam801e5c7a + 1 & 0xf;
  uVar2 = 0;
  do {
    uVar3 = uVar2 + 1;
    FUN_801e18e8(uVar2,((int)(uint)*(byte *)((short)uRam801e5c7a + -0x7fe1b1f4) >> (uVar2 & 0x1f) &
                       1U) != 0);
    uVar2 = uVar3;
  } while ((int)uVar3 < 4);
LAB_801e2420:
  iVar1 = 0;
  pcVar4 = (char *)0x801e4fbc;
  do {
    if (*pcVar4 != '\0') {
      FUN_801e2920((int)(short)iVar1);
    }
    iVar1 = iVar1 + 1;
    pcVar4 = pcVar4 + 0x20;
  } while (iVar1 < 0x60);
  FUN_801e2bc0();
  return;
}


==== FUNCTION 801e2060 .. 801e2473
// callers:

void FUN_801e2060(void)

{
  uint in_v0;
  int iVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  
  if ((in_v0 & 1) != 0) {
    uRam801e5c6c = uRam801e5c6c + 1;
  }
  if ((cRam800674a4 != '\0') || (iRam800774e8 == 0)) goto LAB_801e2420;
  iVar1 = *(int *)(iRam800979d4 + 0xc);
  FUN_8001ded8(iVar1 + 0xc00,*(undefined4 *)(iVar1 + 0xc28));
  FUN_8004bf7c(iRam801e5c88,*(undefined4 *)(iVar1 + 0xc28));
  if ((iRam801e5c88 != 0) && (iRam801e5c88 = iRam801e5c88 + iRam800774e8 * 0x14, 0 < iRam801e5c88))
  {
    iRam801e5c88 = 0;
  }
  if (((uRam80068704 & 0x40) != 0) || (uRam801e5c6c == 0)) {
    iRam801e5c74 = iRam801e5c74 + iRam800774e8;
    if (0x10 < iRam801e5c74) {
      if ('\0' < cRam80068714) {
        FUN_801e2514();
        FUN_801e2654();
      }
      iRam801e5c74 = 0;
    }
    iRam801e5c70 = iRam801e5c70 + iRam800774e8;
    if (0x20 < iRam801e5c70) {
      if ('\x01' < cRam80068714) {
        FUN_801e2474(0x14);
      }
      iRam801e5c70 = 0;
    }
    iRam801e5c7c = iRam801e5c7c - iRam800774e8;
    if (iRam801e5c7c < 1) {
      bRam801e5c78 = bRam801e5c78 ^ 1;
      FUN_801e17cc(bRam801e5c78);
      iRam801e5c7c = 0x14;
    }
    iRam801e5c80 = iRam801e5c80 - iRam800774e8;
    if (iRam801e5c80 < 1) {
      bRam801e5c79 = bRam801e5c79 ^ 1;
      FUN_801e1858(bRam801e5c79);
      iRam801e5c80 = 0x14;
    }
    iRam801e5c84 = iRam801e5c84 - iRam800774e8;
    if (iRam801e5c84 < 1) {
      uRam801e5c7a = uRam801e5c7a + 1 & 0xf;
      uVar2 = 0;
      do {
        uVar3 = uVar2 + 1;
        FUN_801e18e8(uVar2,((int)(uint)*(byte *)((short)uRam801e5c7a + -0x7fe1b1f4) >>
                            (uVar2 & 0x1f) & 1U) != 0);
        uVar2 = uVar3;
      } while ((int)uVar3 < 4);
      iRam801e5c84 = 10;
    }
    goto LAB_801e2420;
  }
  if ((uRam80068704 & 1) == 0) goto LAB_801e2420;
  if ((uRam801e5c6c & 1) == 0) {
    if ('\0' < cRam80068714) {
      FUN_801e2514();
    }
    if ((uRam801e5c6c & 1) != 0) goto LAB_801e2330;
  }
  else {
LAB_801e2330:
    if ('\0' < cRam80068714) {
      FUN_801e2654();
    }
  }
  if (((uRam801e5c6c & 3) == 0) && ('\x01' < cRam80068714)) {
    FUN_801e2474(0x28);
  }
  bRam801e5c78 = bRam801e5c78 ^ 1;
  FUN_801e17cc(bRam801e5c78);
  bRam801e5c79 = bRam801e5c79 ^ 1;
  FUN_801e1858(bRam801e5c79);
  uRam801e5c7a = uRam801e5c7a + 1 & 0xf;
  uVar2 = 0;
  do {
    uVar3 = uVar2 + 1;
    FUN_801e18e8(uVar2,((int)(uint)*(byte *)((short)uRam801e5c7a + -0x7fe1b1f4) >> (uVar2 & 0x1f) &
                       1U) != 0);
    uVar2 = uVar3;
  } while ((int)uVar3 < 4);
LAB_801e2420:
  iVar1 = 0;
  pcVar4 = (char *)0x801e4fbc;
  do {
    if (*pcVar4 != '\0') {
      FUN_801e2920((int)(short)iVar1);
    }
    iVar1 = iVar1 + 1;
    pcVar4 = pcVar4 + 0x20;
  } while (iVar1 < 0x60);
  FUN_801e2bc0();
  return;
}


==== FUNCTION 801e2474 .. 801e2513
// callers: 801e21d4 801e2378

void FUN_801e2474(short param_1)

{
  int iVar1;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined2 uStack_18;
  short sStack_16;
  short sStack_14;
  
  iVar1 = 0;
  if (0 < param_1) {
    do {
      uStack_20 = 0;
      uStack_1e = 0x460;
      uStack_1c = 0xf100;
      uStack_18 = FUN_801e37d8(0xe);
      sStack_16 = FUN_801e3820(0x10);
      sStack_16 = sStack_16 + 0x18;
      sStack_14 = FUN_801e3820();
      sStack_14 = sStack_14 + 0x28;
      FUN_801e2790(&uStack_20,&uStack_18,0);
      iVar1 = iVar1 + 1;
    } while (iVar1 < param_1);
  }
  return;
}


==== FUNCTION 801e2514 .. 801e2653
// callers: 801e2184 801e2314

void FUN_801e2514(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined2 uStack_28;
  undefined2 uStack_26;
  undefined2 uStack_24;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  
  uStack_28 = 0xf600;
  uStack_26 = 400;
  uStack_24 = 0xf400;
  iVar1 = FUN_801e37d8(0x100);
  iVar2 = FUN_801e37d8(0x80);
  uVar3 = iVar2 + 0x100U & 0xfff;
  iStack_14 = *(short *)((iVar1 + 0x400U & 0xfff) * 2 + -0x7ffae48c) * 0x40;
  if (iStack_14 != 0) {
    if (iStack_14 < 0) {
      iStack_14 = iStack_14 + 0xfff;
    }
    iStack_14 = iStack_14 >> 0xc;
  }
  iStack_18 = *(short *)((uVar3 + 0x400) * 2 + -0x7ffae48c) * 0x30;
  if (iStack_18 != 0) {
    if (iStack_18 < 0) {
      iStack_18 = iStack_18 + 0xfff;
    }
    iStack_18 = iStack_18 >> 0xc;
  }
  iStack_10 = *(short *)(uVar3 * 2 + -0x7ffae48c) * 0x30;
  if (iStack_10 != 0) {
    if (iStack_10 < 0) {
      iStack_10 = iStack_10 + 0xfff;
    }
    iStack_10 = iStack_10 >> 0xc;
  }
  uStack_1c = (undefined2)iStack_10;
  uStack_20 = (undefined2)iStack_18;
  uStack_1e = (undefined2)iStack_14;
  FUN_801e2790(&uStack_28,&uStack_20,1);
  uRam801e5c88 = 0xfffff99a;
  return;
}


==== FUNCTION 801e2654 .. 801e278f
// callers: 801e218c 801e2340

void FUN_801e2654(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined2 uStack_28;
  undefined2 uStack_26;
  undefined2 uStack_24;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  
  uStack_28 = 0xb00;
  uStack_26 = 400;
  uStack_24 = 0xf200;
  iVar1 = FUN_801e37d8(0x40);
  iVar2 = FUN_801e37d8(0x20);
  uVar3 = iVar2 + 0x700U & 0xfff;
  iStack_14 = *(short *)((iVar1 + 0x180U & 0xfff) * 2 + -0x7ffae48c) * 0x48;
  if (iStack_14 != 0) {
    if (iStack_14 < 0) {
      iStack_14 = iStack_14 + 0xfff;
    }
    iStack_14 = iStack_14 >> 0xc;
  }
  iStack_18 = *(short *)((uVar3 + 0x400) * 2 + -0x7ffae48c) * 0x30;
  if (iStack_18 != 0) {
    if (iStack_18 < 0) {
      iStack_18 = iStack_18 + 0xfff;
    }
    iStack_18 = iStack_18 >> 0xc;
  }
  iStack_10 = *(short *)(uVar3 * 2 + -0x7ffae48c) * 0x30;
  if (iStack_10 != 0) {
    if (iStack_10 < 0) {
      iStack_10 = iStack_10 + 0xfff;
    }
    iStack_10 = iStack_10 >> 0xc;
  }
  uStack_1c = (undefined2)iStack_10;
  uStack_20 = (undefined2)iStack_18;
  uStack_1e = (undefined2)iStack_14;
  FUN_801e2790(&uStack_28,&uStack_20,2);
  return;
}


==== FUNCTION 801e2790 .. 801e291f
// callers: 801e24e4 801e2630 801e2778

void FUN_801e2790(uint param_1,uint param_2,char param_3,uint param_4)

{
  char *pcVar1;
  byte bVar2;
  uint uVar3;
  char cVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar10;
  uint in_t0;
  uint uVar11;
  uint uVar12;
  char *pcVar13;
  
  iVar8 = 0;
  pcVar13 = (char *)0x801e4fbc;
  do {
    iVar8 = iVar8 + 1;
    if (*pcVar13 == '\0') {
      *pcVar13 = '\x01';
      pcVar13[1] = param_3;
      pcVar13[2] = '\0';
      uVar5 = FUN_800500fc();
      bVar2 = pcVar13[1];
      *(ushort *)(pcVar13 + 0xc) = uVar5 & 0xfff;
      if (bVar2 == 1) {
        cVar4 = FUN_801e3820(2);
        pcVar13[3] = cVar4 + '\x02';
        uVar7 = FUN_801e3820(3);
        uVar9 = 0xc0;
        *(undefined4 *)(pcVar13 + 4) = uVar7;
        pcVar13[8] = -0x80;
        pcVar13[9] = '\0';
        pcVar13[10] = '\x02';
        pcVar13[0xb] = '\0';
      }
      else if ((bVar2 < 2) && (bVar2 == 0)) {
        iVar8 = FUN_801e3820(4);
        pcVar13[3] = iVar8 != 0;
        if (iVar8 == 0) {
          pcVar13[4] = '\0';
          pcVar13[5] = '\0';
          pcVar13[6] = '\0';
          pcVar13[7] = '\0';
        }
        else {
          *(int *)(pcVar13 + 4) = iVar8 + -1;
        }
        uVar9 = 0x100;
        pcVar13[8] = '8';
        pcVar13[9] = '\0';
        pcVar13[10] = '\x02';
        pcVar13[0xb] = '\0';
      }
      else {
        cVar4 = FUN_801e3820(2);
        uVar9 = 0x40;
        pcVar13[3] = cVar4 + '\x04';
        pcVar13[4] = '\0';
        pcVar13[5] = '\0';
        pcVar13[6] = '\0';
        pcVar13[7] = '\0';
        pcVar13[8] = -0x80;
        pcVar13[9] = '\0';
        pcVar13[10] = '\x01';
        pcVar13[0xb] = '\0';
      }
      uVar6 = FUN_801e37d8(uVar9);
      *(undefined2 *)(pcVar13 + 0xe) = uVar6;
      uVar3 = param_1 + 3 & 3;
      uVar12 = param_1 & 3;
      uVar10 = (*(int *)((param_1 + 3) - uVar3) << (3 - uVar3) * 8 |
               param_4 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar12) * 8 |
               *(uint *)(param_1 - uVar12) >> uVar12 * 8;
      uVar3 = param_1 + 7 & 3;
      uVar12 = param_1 + 4 & 3;
      uVar11 = (*(int *)((param_1 + 7) - uVar3) << (3 - uVar3) * 8 |
               in_t0 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar12) * 8 |
               *(uint *)((param_1 + 4) - uVar12) >> uVar12 * 8;
      pcVar1 = pcVar13 + 0x13;
      uVar3 = (uint)pcVar1 & 3;
      *(uint *)(pcVar1 + -uVar3) =
           *(uint *)(pcVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar10 >> (3 - uVar3) * 8;
      *(uint *)(pcVar13 + 0x10) = uVar10;
      pcVar1 = pcVar13 + 0x17;
      uVar3 = (uint)pcVar1 & 3;
      *(uint *)(pcVar1 + -uVar3) =
           *(uint *)(pcVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar11 >> (3 - uVar3) * 8;
      *(uint *)(pcVar13 + 0x14) = uVar11;
      uVar3 = param_2 + 3 & 3;
      uVar12 = param_2 & 3;
      uVar10 = (*(int *)((param_2 + 3) - uVar3) << (3 - uVar3) * 8 |
               uVar10 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar12) * 8 |
               *(uint *)(param_2 - uVar12) >> uVar12 * 8;
      uVar3 = param_2 + 7 & 3;
      uVar12 = param_2 + 4 & 3;
      uVar12 = (*(int *)((param_2 + 7) - uVar3) << (3 - uVar3) * 8 |
               uVar11 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar12) * 8 |
               *(uint *)((param_2 + 4) - uVar12) >> uVar12 * 8;
      pcVar1 = pcVar13 + 0x1b;
      uVar3 = (uint)pcVar1 & 3;
      *(uint *)(pcVar1 + -uVar3) =
           *(uint *)(pcVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar10 >> (3 - uVar3) * 8;
      *(uint *)(pcVar13 + 0x18) = uVar10;
      pcVar1 = pcVar13 + 0x1f;
      uVar3 = (uint)pcVar1 & 3;
      *(uint *)(pcVar1 + -uVar3) =
           *(uint *)(pcVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar12 >> (3 - uVar3) * 8;
      *(uint *)(pcVar13 + 0x1c) = uVar12;
      return;
    }
    pcVar13 = pcVar13 + 0x20;
  } while (iVar8 < 0x60);
  return;
}


==== FUNCTION 801e2920 .. 801e2bbf
// callers: 801e243c

void FUN_801e2920(int param_1)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  short sVar8;
  
  iVar4 = iRam800774e8;
  iVar5 = (param_1 << 0x10) >> 0xb;
  if ((cRam800674a4 != '\0') || (iRam800774e8 == 0)) goto LAB_801e2ac4;
  iVar7 = 0;
  if (0 < iRam800774e8) {
    do {
      *(short *)(iVar5 + -0x7fe1b034) =
           *(short *)(iVar5 + -0x7fe1b034) + *(short *)(iVar5 + -0x7fe1b02c);
      *(short *)(iVar5 + -0x7fe1b032) =
           *(short *)(iVar5 + -0x7fe1b032) + *(short *)(iVar5 + -0x7fe1b02a);
      *(short *)(iVar5 + -0x7fe1b030) =
           *(short *)(iVar5 + -0x7fe1b030) + *(short *)(iVar5 + -0x7fe1b028);
      if (*(short *)(iVar5 + -0x7fe1b032) < 0) {
        *(undefined2 *)(iVar5 + -0x7fe1b032) = 0;
      }
      iVar7 = iVar7 + 1;
      *(ushort *)(iVar5 + -0x7fe1b038) =
           *(short *)(iVar5 + -0x7fe1b038) + *(short *)(iVar5 + -0x7fe1b036) & 0xfff;
      *(short *)(iVar5 + -0x7fe1b02a) =
           *(short *)(iVar5 + -0x7fe1b02a) - *(short *)(iVar5 + -0x7fe1b03a);
    } while (iVar7 < iVar4);
  }
  if (2 < *(byte *)(iVar5 + -0x7fe1b042)) {
    *(char *)(iVar5 + -0x7fe1b044) = '\0';
    goto LAB_801e2ac4;
  }
  iVar4 = (int)*(short *)(iVar5 + -0x7fe1b02a);
  if ((-1 < iVar4) || (0 < *(short *)(iVar5 + -0x7fe1b032))) goto LAB_801e2ac4;
  bVar1 = *(byte *)(iVar5 + -0x7fe1b043);
  *(short *)(iVar5 + -0x7fe1b02a) = -*(short *)(iVar5 + -0x7fe1b02a);
  if (bVar1 == 1) {
    iVar4 = iVar4 * -0x10000;
    sVar8 = (short)((iVar4 >> 0x10) / 3) + (short)(iVar4 >> 0x1f);
    uVar6 = 0xc0;
LAB_801e2a88:
    *(short *)(iVar5 + -0x7fe1b02a) = sVar8 - (short)(iVar4 >> 0x1f);
  }
  else {
    if ((1 < bVar1) || (bVar1 != 0)) {
      iVar4 = (uint)*(ushort *)(iVar5 + -0x7fe1b02a) << 0x10;
      sVar8 = (short)((iVar4 >> 0x10) / 3) + ((short)*(ushort *)(iVar5 + -0x7fe1b02a) >> 0xf);
      uVar6 = 0x40;
      goto LAB_801e2a88;
    }
    uVar6 = 0x100;
    *(short *)(iVar5 + -0x7fe1b02a) =
         (short)((iVar4 * -0x10000 >> 0x10) - (iVar4 * -0x10000 >> 0x1f) >> 1);
  }
  uVar2 = FUN_801e37d8(uVar6);
  *(undefined2 *)(iVar5 + -0x7fe1b036) = uVar2;
  uVar3 = FUN_800500fc();
  *(ushort *)(iVar5 + -0x7fe1b038) = uVar3 & 0xfff;
  *(char *)(iVar5 + -0x7fe1b042) = *(char *)(iVar5 + -0x7fe1b042) + '\x01';
LAB_801e2ac4:
  if (*(char *)(iVar5 + -0x7fe1b044) != '\0') {
    FUN_80036ae8(0x80,0x80,0x80,iVar5 + -0x7fe1b034,
                 *(undefined1 *)((uint)*(byte *)(iVar5 + -0x7fe1b041) * 8 + -0x7fe1a3c0),
                 *(undefined1 *)((uint)*(byte *)(iVar5 + -0x7fe1b041) * 8 + -0x7fe1a3bf),
                 (uint)*(ushort *)((uint)*(byte *)(iVar5 + -0x7fe1b041) * 8 + -0x7fe1a3c2) +
                 *(int *)(iVar5 + -0x7fe1b040) * 0x40 & 0xffff,
                 *(undefined1 *)((uint)*(byte *)(iVar5 + -0x7fe1b041) * 8 + -0x7fe1a3be),
                 *(undefined1 *)((uint)*(byte *)(iVar5 + -0x7fe1b041) * 8 + -0x7fe1a3bd),
                 *(undefined2 *)((uint)*(byte *)(iVar5 + -0x7fe1b041) * 8 + -0x7fe1a3c4),
                 (int)*(short *)(iVar5 + -0x7fe1b03c),*(undefined2 *)(iVar5 + -0x7fe1b038),0,
                 uRam800774e4);
  }
  return;
}


==== FUNCTION 801e2bc0 .. 801e3283
// callers: 801e2454

void FUN_801e2bc0(void)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  short sStack_18;
  short sStack_16;
  short sStack_14;
  
  iVar6 = -0x7fe1a444;
  switch(cRam801e5bbd) {
  case '\0':
    if ((uRam80068704 & 1) != 0) {
      if ((cRam80068714 < '\x02') || ((uRam801e5c6c & 3) != 1)) {
        FUN_801e356c((int)sRam801e5bd8,(int)sRam801e5bdc,0);
      }
      else {
        sRam801e5be2 = 0x45;
        uRam801e5bd0 = 0x700;
        sRam801e5bf0 = 0;
        uRam801e5bd4 = 0xf700;
        sRam801e5bf2 = 0;
        sRam801e5bf4 = -0x400;
        sRam801e5bec = -0x400;
        sRam801e5be0 = (short)((0x700 - sRam801e5bc8) / 0x2e);
        sRam801e5bd2 = sRam801e5bda;
        sRam801e5be4 = (short)((-0x900 - sRam801e5bcc) / 0x2e);
        do {
          *(undefined2 *)(iVar6 + 0x4c) = 0;
          *(undefined2 *)(iVar6 + 0x3c) = 0;
          if (iVar6 == -0x7fe1a444) {
            uRam801e5c0c = 0xf99a;
          }
          else {
            *(undefined2 *)(iVar6 + 0x50) = 0x666;
          }
          *(undefined2 *)(iVar6 + 0x6c) = 0;
          *(undefined2 *)(iVar6 + 0x5c) = 0;
          *(undefined2 *)(iVar6 + 0x70) = 0;
          *(undefined2 *)(iVar6 + 0x60) = 0;
          *(undefined2 *)(iVar6 + 0x40) = *(undefined2 *)(iVar6 + 0x50);
          iVar6 = iVar6 + 8;
        } while (iVar6 < -0x7fe1a434);
        uRam801e5bbf = 0xff;
        uRam801e5bc0 = FUN_801e3820(7);
        uRam801e5bc2 = FUN_801e3820(5);
        uRam801e5bc4 = 0;
        cRam801e5bbd = cRam801e5bbd + '\x01';
      }
    }
    if (cRam801e5bbd == '\0') {
      FUN_801e3284();
    }
    uVar1 = uRam80068704 & 0x40;
    break;
  case '\x01':
    if (((cRam800674a4 == '\0') && (iRam800774e8 != 0)) && (iVar5 = 0, 0 < iRam800774e8)) {
      do {
        sRam801e5bc8 = sRam801e5bc8 + sRam801e5be0;
        sRam801e5bca = sRam801e5bca + sRam801e5be2;
        sRam801e5bcc = sRam801e5bcc + sRam801e5be4;
        sRam801e5be2 = sRam801e5be2 + -3;
        uRam801e5bc4 = uRam801e5bc4 + 1;
        iVar4 = 0;
        if (0x16 < (int)uRam801e5bc4) {
          sRam801e5bf0 = 0;
          sRam801e5bf2 = 0;
          sRam801e5bf4 = 0;
          iVar3 = iVar6;
          do {
            *(undefined2 *)(iVar3 + 0x4c) = 0;
            if (iVar4 == 0) {
              *(undefined2 *)(iVar3 + 0x50) = 0xfccd;
            }
            else {
              *(undefined2 *)(iVar3 + 0x50) = 0x333;
            }
            iVar4 = iVar4 + 1;
            iVar3 = iVar3 + 8;
          } while (iVar4 < 2);
        }
        iVar5 = iVar5 + 1;
        sRam801e5be8 = sRam801e5be8 + (short)(((int)sRam801e5bf0 - (int)sRam801e5be8) / 10);
        sRam801e5bea = sRam801e5bea + (short)(((int)sRam801e5bf2 - (int)sRam801e5bea) / 10);
        sRam801e5bec = sRam801e5bec + (short)(((int)sRam801e5bf4 - (int)sRam801e5bec) / 10);
      } while (iVar5 < iRam800774e8);
    }
    if (sRam801e5bca < sRam801e5bda) {
      sRam801e5bca = sRam801e5bda;
      sRam801e5bf0 = 0;
      sRam801e5be8 = 0;
      cRam801e5bbd = cRam801e5bbd + '\x01';
    }
    goto LAB_801e3108;
  case '\x02':
    if (((uRam80068704 & 1) != 0) && ((uRam801e5c6c & 3) == 0)) {
      cRam801e5bbd = cRam801e5bbd + '\x01';
    }
    FUN_801e3284();
    uVar1 = uRam80068704 & 0x40;
    break;
  case '\x03':
    if ((uRam80068704 & 1) != 0) {
      FUN_801e356c(0x700,0xfffff700,1);
    }
    if (cRam801e5bbd == '\x03') {
      FUN_801e3284();
    }
    uVar1 = uRam80068704 & 0x40;
    break;
  case '\x04':
    sRam801e5be8 = 0;
    sRam801e5bea = -0x200;
    sRam801e5bec = 0;
    do {
      *(undefined2 *)(iVar6 + 0x3c) = 0;
      *(undefined2 *)(iVar6 + 0x3e) = 0;
      if (iVar6 == -0x7fe1a444) {
        uRam801e5bfc = 0xf99a;
      }
      else {
        *(undefined2 *)(iVar6 + 0x40) = 0x666;
      }
      *(undefined2 *)(iVar6 + 0x5c) = 0;
      *(undefined2 *)(iVar6 + 0x5e) = 0;
      iVar6 = iVar6 + 8;
    } while (iVar6 < -0x7fe1a434);
    uRam801e5bc4 = 0;
    cRam801e5bbd = cRam801e5bbd + '\x01';
  default:
    if ((cRam800674a4 == '\0') && (iRam800774e8 != 0)) {
      uRam801e5bc4 = uRam801e5bc4 + iRam800774e8 * 0x16 & 0xfff;
      iVar6 = *(short *)(uRam801e5bc4 * 2 + -0x7ffae48c) * 0x300;
      if (iVar6 < 0) {
        iVar6 = iVar6 + 0xfff;
      }
      iVar6 = iVar6 >> 0xc;
      sRam801e5bec = (short)iVar6;
      if (iVar6 < 1) {
        sRam801e5c24 = -sRam801e5bec;
        sRam801e5c1c = (short)(iVar6 / 10);
      }
      else {
        sRam801e5c1c = -sRam801e5bec;
        sRam801e5c24 = (short)(iVar6 / 10);
      }
    }
    goto LAB_801e3108;
  }
  if (uVar1 != 0) {
    cRam801e5bbd = '\x04';
  }
LAB_801e3108:
  if (cRam801e5bbc == '\0') {
    *(undefined4 *)(*(int *)(iRam800979d4 + 0xc) + 0xf0) = 0;
  }
  else {
    sStack_18 = sRam801e5be8;
    sStack_16 = sRam801e5bea;
    sStack_14 = sRam801e5bec;
    FUN_8004ba5c(&sStack_18,&uStack_38);
    iVar6 = iRam800979d4;
    iStack_24 = (int)sRam801e5bc8;
    iStack_20 = (int)sRam801e5bca;
    iStack_1c = (int)sRam801e5bcc;
    *(undefined4 *)(*(int *)(iRam800979d4 + 0xc) + 0xf0) = 1;
    puVar2 = *(undefined4 **)(iVar6 + 0x14);
    *puVar2 = uStack_38;
    puVar2[1] = uStack_34;
    puVar2[2] = uStack_30;
    puVar2[3] = uStack_2c;
    puVar2[4] = uStack_28;
    puVar2[5] = iStack_24;
    puVar2[6] = iStack_20;
    puVar2[7] = iStack_1c;
    iVar6 = *(int *)(iVar6 + 0xc);
    FUN_8001ded8(iVar6 + 0x500,*(undefined4 *)(iVar6 + 0x528));
    FUN_8004ba5c(0x801e5bf8,*(undefined4 *)(iVar6 + 0x528));
    iVar6 = *(int *)(iRam800979d4 + 0xc);
    FUN_8001ded8(iVar6 + 0x200,*(undefined4 *)(iVar6 + 0x228));
    FUN_8004ba5c(0x801e5c00,*(undefined4 *)(iVar6 + 0x228));
    iVar6 = *(int *)(iRam800979d4 + 0xc);
    FUN_8001ded8(iVar6 + 0x400,*(undefined4 *)(iVar6 + 0x428));
    FUN_8004ba5c(0x801e5c18,*(undefined4 *)(iVar6 + 0x428));
    iVar6 = *(int *)(iRam800979d4 + 0xc);
    FUN_8001ded8(iVar6 + 0x300,*(undefined4 *)(iVar6 + 0x328));
    FUN_8004ba5c(0x801e5c20,*(undefined4 *)(iVar6 + 0x328));
  }
  return;
}


==== FUNCTION 801e3284 .. 801e356b
// callers:

void FUN_801e3284(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if ((((cRam800674a4 == '\0') && (iRam800774e8 != 0)) && (cRam801e5bbd != '\x01')) &&
     (iVar3 = 0, 0 < iRam800774e8)) {
    do {
      iVar2 = 0;
      sRam801e5bc8 = sRam801e5bc8 + (short)(((int)sRam801e5bd0 - (int)sRam801e5bc8) / 0x14);
      sRam801e5bca = sRam801e5bca + (short)(((int)sRam801e5bd2 - (int)sRam801e5bca) / 0x14);
      sRam801e5bcc = sRam801e5bcc + (short)(((int)sRam801e5bd4 - (int)sRam801e5bcc) / 0x14);
      sRam801e5be8 = sRam801e5be8 + (short)(((int)sRam801e5bf0 - (int)sRam801e5be8) / 0x14);
      sRam801e5bea = sRam801e5bea + (short)(((int)sRam801e5bf2 - (int)sRam801e5bea) / 0x14);
      sRam801e5bec = sRam801e5bec + (short)(((int)sRam801e5bf4 - (int)sRam801e5bec) / 0x14);
      iVar1 = -0x7fe1a444;
      do {
        iVar2 = iVar2 + 1;
        *(short *)(iVar1 + 0x3c) =
             *(short *)(iVar1 + 0x3c) +
             (short)(((int)*(short *)(iVar1 + 0x4c) - (int)*(short *)(iVar1 + 0x3c)) / 0xe);
        *(short *)(iVar1 + 0x3e) =
             *(short *)(iVar1 + 0x3e) +
             (short)(((int)*(short *)(iVar1 + 0x4e) - (int)*(short *)(iVar1 + 0x3e)) / 0xe);
        *(short *)(iVar1 + 0x40) =
             *(short *)(iVar1 + 0x40) +
             (short)(((int)*(short *)(iVar1 + 0x50) - (int)*(short *)(iVar1 + 0x40)) / 0xe);
        iVar1 = iVar1 + 8;
      } while (iVar2 < 2);
      iVar2 = 0;
      iVar1 = -0x7fe1a444;
      do {
        iVar2 = iVar2 + 1;
        *(short *)(iVar1 + 0x5c) =
             *(short *)(iVar1 + 0x5c) +
             (short)(((int)*(short *)(iVar1 + 0x6c) - (int)*(short *)(iVar1 + 0x5c)) / 0xe);
        *(short *)(iVar1 + 0x5e) =
             *(short *)(iVar1 + 0x5e) +
             (short)(((int)*(short *)(iVar1 + 0x6e) - (int)*(short *)(iVar1 + 0x5e)) / 0xe);
        *(short *)(iVar1 + 0x60) =
             *(short *)(iVar1 + 0x60) +
             (short)(((int)*(short *)(iVar1 + 0x70) - (int)*(short *)(iVar1 + 0x60)) / 0xe);
        iVar1 = iVar1 + 8;
      } while (iVar2 < 2);
      iVar3 = iVar3 + 1;
    } while (iVar3 < iRam800774e8);
  }
  return;
}


==== FUNCTION 801e356c .. 801e37d7
// callers:

void FUN_801e356c(int param_1,int param_2,short param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = -0x7fe1a444;
  if (param_3 == 1) {
    uRam801e5bf2 = 0xfb00;
    if ((uRam801e5c6c & 1) == 0) {
      uRam801e5bf2 = 0x100;
    }
  }
  else {
    uRam801e5bf2 = 0xfd00;
    if ((uRam801e5c6c & 1) == 0) {
      uRam801e5bf2 = 0xff00;
    }
  }
  iVar2 = FUN_801e3820(0x100);
  iVar4 = ((param_1 + -0x200) - (param_1 + 0x220)) * (iVar2 + 1);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xff;
  }
  iVar2 = ((param_2 + -0x200) - (param_2 + 0x200)) * (iVar2 + 1);
  sRam801e5bd0 = (short)(param_1 + 0x220) + (short)((uint)iVar4 >> 8);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xff;
  }
  sRam801e5bd4 = (short)(param_2 + 0x200) + (short)((uint)iVar2 >> 8);
  bRam801e5bbf = bRam801e5bbf + 1;
  if (3 < bRam801e5bbf) {
    bRam801e5bbf = 0;
    sRam801e5bc0 = FUN_801e3820(7);
    sRam801e5bc2 = FUN_801e3820(5);
  }
  iVar4 = 0;
  do {
    *(short *)(iVar5 + 0x50) =
         *(char *)(iVar4 + (uint)bRam801e5bbf * 2 + sRam801e5bc0 * 8 + -0x7fe1b1e4) * 0x180 + 0x4c0;
    if (iVar4 == 0) {
      sRam801e5c0c = -sRam801e5c0c;
    }
    if (param_3 == 0) {
LAB_801e372c:
      *(undefined2 *)(iVar5 + 0x6c) = 0;
      *(undefined2 *)(iVar5 + 0x70) = 0;
    }
    else {
      bVar1 = *(byte *)(iVar4 + (uint)bRam801e5bbf * 2 + sRam801e5bc2 * 8 + -0x7fe1b1ac);
      iVar2 = (uint)bVar1 << 0x18;
      iVar3 = iVar2 >> 0x18;
      if (iVar3 == 0) goto LAB_801e372c;
      if ((iVar3 == 1) || (iVar3 == -1)) {
        *(short *)(iVar5 + 0x6c) = (char)bVar1 * 0x380;
        *(undefined2 *)(iVar5 + 0x70) = 0;
      }
      else if ((iVar3 == 2) || (iVar3 == -2)) {
        *(undefined2 *)(iVar5 + 0x6c) = 0;
        *(short *)(iVar5 + 0x70) = (short)(iVar3 - (iVar2 >> 0x1f) >> 1) * 0x380;
        if (iVar4 == 0) {
          sRam801e5c2c = -sRam801e5c2c;
        }
      }
    }
    iVar4 = iVar4 + 1;
    iVar5 = iVar5 + 8;
    if (1 < iVar4) {
      return;
    }
  } while( true );
}


==== FUNCTION 801e37d8 .. 801e381f
// callers: 801e24b0 801e2538 801e2548 801e2678 801e2688 801e28a0 801e2a98

int FUN_801e37d8(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    iVar1 = FUN_800500fc();
    if (iVar1 != 0) {
      return iVar1 % (param_1 << 1) - param_1;
    }
  }
  return 0;
}


==== FUNCTION 801e3820 .. 801e3867
// callers: 801e1e30 801e1e3c 801e24bc 801e24cc 801e2810 801e284c 801e285c 801e287c 801e35fc 801e3668 801e3674

int FUN_801e3820(int param_1)

{
  int iVar1;
  
  if ((param_1 == 0) || (iVar1 = FUN_800500fc(), iVar1 == 0)) {
    iVar1 = 0;
  }
  else {
    iVar1 = iVar1 % param_1;
  }
  return iVar1;
}


==== FUNCTION 801e3868 .. 801e39ab
// callers: 801e4c2c

int FUN_801e3868(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  
  uVar8 = 0;
  iVar7 = 0;
  iRam801e4fb4 = param_1;
  do {
    uVar6 = 0;
    iVar5 = 0;
    do {
      uVar4 = 0;
      iVar3 = 0;
      do {
        iVar2 = iRam801e4fb4 + iVar7 + iVar5 + iVar3;
        FUN_8004fb0c(iVar2);
        *(undefined1 *)(iVar2 + 0xc) = 0x40;
        *(undefined1 *)(iVar2 + 0xd) = 0x24;
        *(short *)(iVar2 + 0xe) = sRam800585b8 + 0x80;
        uVar4 = uVar4 + 1;
        *(undefined1 *)(iVar2 + 0x15) = *(undefined1 *)(iVar2 + 0xd);
        *(char *)(iVar2 + 0x14) = *(char *)(iVar2 + 0xc) + '?';
        uVar1 = uRam800585ba;
        iVar3 = iVar3 + 0x28;
        *(char *)(iVar2 + 0x1c) = *(char *)(iVar2 + 0xc);
        *(char *)(iVar2 + 0x1d) = *(char *)(iVar2 + 0xd) + '?';
        *(char *)(iVar2 + 0x24) = *(char *)(iVar2 + 0xc) + '?';
        *(undefined2 *)(iVar2 + 0x16) = uVar1;
        *(char *)(iVar2 + 0x25) = *(char *)(iVar2 + 0xd) + '?';
      } while (uVar4 < 0x14);
      uVar6 = uVar6 + 1;
      iVar5 = iVar5 + 800;
    } while (uVar6 < 0x14);
    uVar8 = uVar8 + 1;
    iVar7 = iVar7 + 16000;
  } while (uVar8 < 2);
  return param_1 + 32000;
}


==== FUNCTION 801e39ac .. 801e3a57
// callers: 801e3f20 801e3f38 801e3f50 801e3f64 801e40e8 801e4104 801e4120 801e4144 801e4290 801e4480 801e4498 801e44b0 801e44cc 801e4628 801e4644 801e4660 801e4684 801e47d0

void FUN_801e39ac(int param_1,int param_2,short *param_3)

{
  int in_v0;
  int iVar1;
  int iVar2;
  
  iVar1 = *(short *)(in_v0 + 0x50) * param_1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xff;
  }
  iVar2 = *(short *)(in_v0 + 0x58) * param_2;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xff;
  }
  *param_3 = *(short *)(in_v0 + 0x68) + (short)((uint)iVar1 >> 8) + (short)((uint)iVar2 >> 8);
  param_1 = *(short *)(in_v0 + 0x52) * param_1;
  if (param_1 < 0) {
    param_1 = param_1 + 0xff;
  }
  param_2 = *(short *)(in_v0 + 0x5a) * param_2;
  if (param_2 < 0) {
    param_2 = param_2 + 0xff;
  }
  param_3[1] = *(short *)(in_v0 + 0x6a) + (short)((uint)param_1 >> 8) + (short)((uint)param_2 >> 8);
  return;
}


==== FUNCTION 801e3a58 .. 801e4bff
// callers:

void FUN_801e3a58(void)

{
  undefined2 *puVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  short sVar7;
  int iVar8;
  char cVar9;
  short sVar10;
  short sVar11;
  uint uVar12;
  uint *puVar13;
  short sVar14;
  int iVar15;
  uint *puVar16;
  uint *puVar17;
  undefined4 *puVar18;
  short sVar19;
  int iVar20;
  undefined4 *puVar21;
  undefined4 *puVar22;
  int iVar23;
  undefined4 *puVar24;
  undefined4 *puVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  undefined2 *puVar28;
  ushort *puVar29;
  undefined1 *puVar30;
  uint uVar31;
  char *pcVar32;
  byte *pbVar33;
  int iVar34;
  short sVar35;
  undefined4 uVar36;
  int iStack_128;
  int iStack_124;
  int iStack_120;
  int iStack_118;
  int iStack_114;
  undefined4 uStack_110;
  short asStack_108 [4];
  short asStack_100 [4];
  short asStack_f8 [4];
  short sStack_f0;
  short sStack_ee;
  short sStack_e8;
  short sStack_e6;
  ushort uStack_e0;
  short sStack_de;
  ushort uStack_d8;
  short sStack_d6;
  ushort uStack_d0;
  short sStack_ce;
  ushort uStack_c8;
  short sStack_c6;
  uint uStack_c0;
  undefined4 uStack_b8;
  undefined4 uStack_b0;
  undefined4 uStack_a8;
  uint uStack_a0;
  uint uStack_9c;
  uint uStack_98;
  uint uStack_94;
  uint uStack_90;
  uint uStack_8c;
  uint uStack_88;
  uint uStack_84;
  uint auStack_80 [18];
  undefined1 auStack_38 [4];
  undefined1 auStack_34 [4];
  uint uStack_30;
  
  FUN_801e1ae0();
  FUN_8004affc(0x800613e8);
  FUN_8004b08c(0x800613e8);
  iVar8 = FUN_8004c45c((int)sRam800613f8,(int)sRam800613f4);
  uVar31 = (int)-(iVar8 + 0x600U & 0xfff) / 2 & 0x1ff;
  iStack_128 = (int)sRam800613f4;
  iStack_120 = (int)sRam800613f8;
  iStack_124 = 0;
  FUN_8004a5bc(&iStack_128,&iStack_128);
  asStack_f8[1] = 0x1000;
  asStack_108[1] = 0;
  asStack_100[1] = 0;
  asStack_108[0] = (short)iStack_128 * 4;
  asStack_108[2] = (short)iStack_120 * 4;
  asStack_100[0] = asStack_108[0] + sRam800613e8;
  asStack_100[2] = asStack_108[2] + sRam800613ec;
  asStack_f8[0] = asStack_108[0];
  asStack_f8[2] = asStack_108[2];
  FUN_8004b4ac(asStack_108,asStack_100,asStack_f8,&sStack_f0,&sStack_e8,&uStack_e0,auStack_38,
               auStack_34);
  iStack_120 = 0;
  iStack_128 = (int)sStack_e8 - (int)sStack_f0;
  iStack_124 = (int)sStack_e6 - (int)sStack_ee;
  FUN_8004a5bc(&iStack_128,&iStack_128);
  uStack_110 = 0;
  iStack_118 = (int)(short)uStack_e0 - (int)sStack_f0;
  iStack_114 = (int)sStack_de - (int)sStack_ee;
  FUN_8004a5bc(&iStack_118,&iStack_118);
  iVar8 = iStack_118;
  if (iStack_118 < 0) {
    iVar8 = iStack_118 + 0x3f;
  }
  iVar23 = iStack_114;
  if (iStack_114 < 0) {
    iVar23 = iStack_114 + 0x3f;
  }
  iVar15 = iStack_124 * uVar31;
  sStack_f0 = (sStack_f0 - (short)(iVar8 >> 6)) + (short)((int)(iStack_128 * uVar31) / 0xa00);
  if (iVar15 < 0) {
    iVar15 = iVar15 + 0xfff;
  }
  sStack_ee = (sStack_ee - (short)(iVar23 >> 6)) + (short)(iVar15 >> 0xc);
  sStack_e8 = sStack_f0 + (short)(iStack_128 / 10);
  iVar8 = iStack_124;
  if (iStack_124 < 0) {
    iVar8 = iStack_124 + 0xf;
  }
  sStack_e6 = sStack_ee + (short)(iVar8 >> 4);
  uStack_e0 = sStack_f0 + (short)(iStack_118 / 10);
  iVar8 = iStack_114;
  if (iStack_114 < 0) {
    iVar8 = iStack_114 + 0xf;
  }
  sStack_de = sStack_ee + (short)(iVar8 >> 4);
  uStack_d8 = sStack_e8 - sStack_f0;
  sStack_d6 = sStack_e6 - sStack_ee;
  uStack_d0 = sStack_f0 - uStack_e0;
  sStack_ce = sStack_ee - sStack_de;
  uStack_30 = 0xfffffffc;
  uStack_c8 = uStack_e0;
  sStack_c6 = sStack_de;
  do {
    iVar8 = (uint)uStack_c8 + (int)(short)uStack_d8 * uStack_30;
    sVar35 = sStack_c6 + sStack_d6 * (short)uStack_30;
    sVar7 = sVar35 + sStack_d6;
    iVar20 = iVar8 + (uint)uStack_d8;
    sVar19 = (short)iVar20;
    uStack_b8 = CONCAT22(sVar7,sVar19);
    uStack_c0 = CONCAT22(sVar35,(short)iVar8);
    sVar10 = sVar35 + sStack_ce;
    sVar11 = sVar10 + sStack_d6;
    iVar15 = iVar8 + (uint)uStack_d0;
    iVar23 = iVar15 + (uint)uStack_d8;
    uStack_b0 = CONCAT22(sVar10,(short)iVar15);
    sVar14 = (short)iVar23;
    uStack_a8 = CONCAT22(sVar11,sVar14);
    if (((((((-1 < iVar8 * 0x10000) || (-1 < iVar20 * 0x10000)) || (-1 < iVar15 * 0x10000)) ||
          (-1 < iVar23 * 0x10000)) &&
         (((-1 < sVar35 || (-1 < sVar7)) || ((-1 < sVar10 || (-1 < sVar11)))))) &&
        ((((short)iVar8 < 0x200 || (sVar19 < 0x200)) ||
         (((short)iVar15 < 0x200 || (sVar14 < 0x200)))))) &&
       ((((sVar35 < 0xf0 || (sVar7 < 0xf0)) || (sVar10 < 0xf0)) || (sVar11 < 0xf0)))) {
      uVar31 = 0;
      if ((uStack_30 & 1) == 0) {
        do {
          uVar12 = uRam800774dc + uVar31 * 0x200 & 0xfff;
          iVar8 = *(short *)((uVar12 + 0x400) * 2 + -0x7ffae48c) * 0x30;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0xfff;
          }
          iVar23 = *(short *)(uVar12 * 2 + -0x7ffae48c) * 0x30;
          if (iVar23 < 0) {
            iVar23 = iVar23 + 0xfff;
          }
          iVar34 = (iVar8 >> 0xc) + 0x86;
          iVar15 = (iVar23 >> 0xc) + 0x9a;
          FUN_801e39ac(iVar34,iVar15,&uStack_a0);
          iVar20 = (iVar8 >> 0xc) + 0x9e;
          FUN_801e39ac(iVar20,iVar15,&uStack_9c);
          iVar8 = (iVar23 >> 0xc) + 0xb2;
          FUN_801e39ac(iVar34,iVar8,&uStack_98);
          FUN_801e39ac(iVar20,iVar8,&uStack_94);
          puVar13 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar13);
          *(undefined1 *)(puVar13 + 1) = 0x80;
          *(undefined1 *)((int)puVar13 + 5) = 0x80;
          *(undefined1 *)((int)puVar13 + 6) = 0x80;
          uVar2 = uRam800587c2;
          *(undefined1 *)(puVar13 + 7) = uRam800587c2;
          *(undefined1 *)(puVar13 + 3) = uVar2;
          uVar2 = uRam800587c3;
          *(undefined1 *)((int)puVar13 + 0x15) = uRam800587c3;
          *(undefined1 *)((int)puVar13 + 0xd) = uVar2;
          *(undefined2 *)((int)puVar13 + 0xe) = uRam800587c8;
          cVar9 = (char)puVar13[3] + cRam800587c4 + -1;
          *(char *)(puVar13 + 9) = cVar9;
          *(char *)(puVar13 + 5) = cVar9;
          cVar9 = *(char *)((int)puVar13 + 0xd) + cRam800587c6 + -1;
          *(char *)((int)puVar13 + 0x25) = cVar9;
          *(char *)((int)puVar13 + 0x1d) = cVar9;
          uVar3 = uRam800587ca;
          puVar13[2] = uStack_a0;
          puVar13[4] = uStack_9c;
          puVar13[6] = uStack_98;
          uVar31 = uVar31 + 1;
          *(undefined2 *)((int)puVar13 + 0x16) = uVar3;
          puVar13[8] = uStack_94;
          iVar8 = iRam800774e4;
          *puVar13 = *puVar13 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          *(uint *)(iVar8 + 0x3ffc) =
               *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar13 & 0xffffff;
        } while (uVar31 < 8);
        uVar31 = (uRam800774dc >> 5) % 6;
        sVar35 = (short)uVar31;
        if (uVar31 == 4) {
          sVar35 = 2;
        }
        else if (uVar31 == 5) {
          sVar35 = 1;
        }
        uVar31 = 0;
        pcVar32 = (char *)0x801e4e84;
        puVar29 = (ushort *)0x801e4e7c;
        do {
          FUN_801e39ac(*puVar29,puVar29[1],&uStack_90);
          FUN_801e39ac((uint)*puVar29 + (uint)*(ushort *)(pcVar32 + 4),puVar29[1],&uStack_8c);
          FUN_801e39ac(*puVar29,(uint)puVar29[1] + (uint)*(ushort *)(pcVar32 + 6),&uStack_88);
          FUN_801e39ac((uint)*puVar29 + (uint)*(ushort *)(pcVar32 + 4),
                       (uint)puVar29[1] + (uint)*(ushort *)(pcVar32 + 6),&uStack_84);
          puVar13 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar13);
          *(undefined1 *)(puVar13 + 1) = 0x80;
          *(undefined1 *)((int)puVar13 + 5) = 0x80;
          *(undefined1 *)((int)puVar13 + 6) = 0x80;
          cVar9 = cRam80058672 + *pcVar32;
          *(char *)(puVar13 + 7) = cVar9;
          *(char *)(puVar13 + 3) = cVar9;
          cVar9 = cRam80058673 + pcVar32[2];
          *(char *)((int)puVar13 + 0x15) = cVar9;
          *(char *)((int)puVar13 + 0xd) = cVar9;
          *(short *)((int)puVar13 + 0xe) = sRam80058678 + sVar35 * 0x40;
          cVar9 = (char)puVar13[3] + pcVar32[4] + -1;
          *(char *)(puVar13 + 9) = cVar9;
          *(char *)(puVar13 + 5) = cVar9;
          cVar9 = *(char *)((int)puVar13 + 0xd) + pcVar32[6] + -1;
          *(char *)((int)puVar13 + 0x25) = cVar9;
          *(char *)((int)puVar13 + 0x1d) = cVar9;
          uVar3 = uRam8005867a;
          puVar13[2] = uStack_90;
          uVar31 = uVar31 + 1;
          puVar13[4] = uStack_8c;
          puVar29 = puVar29 + 2;
          puVar13[6] = uStack_88;
          *(undefined2 *)((int)puVar13 + 0x16) = uVar3;
          puVar13[8] = uStack_84;
          iVar8 = iRam800774e4;
          *puVar13 = *puVar13 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          *(uint *)(iVar8 + 0x3ffc) =
               *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar13 & 0xffffff;
          pcVar32 = pcVar32 + 8;
        } while (uVar31 < 2);
        uVar31 = 0;
        puVar28 = (undefined2 *)0x801e4e94;
        puVar13 = auStack_80;
        do {
          uVar3 = *puVar28;
          puVar1 = puVar28 + 1;
          puVar28 = puVar28 + 2;
          uVar31 = uVar31 + 1;
          FUN_801e39ac(uVar3,*puVar1,puVar13);
          puVar13 = puVar13 + 1;
        } while (uVar31 < 0x12);
        uVar31 = 0;
        pbVar33 = (byte *)0x801e4edc;
        puVar30 = (undefined1 *)0x801e4ef8;
        do {
          puVar13 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar13);
          *(undefined1 *)(puVar13 + 1) = 0x80;
          *(undefined1 *)((int)puVar13 + 5) = 0x80;
          *(undefined1 *)((int)puVar13 + 6) = 0x80;
          uVar2 = *puVar30;
          *(undefined1 *)(puVar13 + 7) = uVar2;
          *(undefined1 *)(puVar13 + 3) = uVar2;
          uVar2 = puVar30[2];
          *(undefined1 *)((int)puVar13 + 0x15) = uVar2;
          *(undefined1 *)((int)puVar13 + 0xd) = uVar2;
          *(ushort *)((int)puVar13 + 0xe) =
               sRam80058618 + (ushort)*(byte *)(uVar31 + 0x801e4ef0) * 0x40;
          cVar9 = (char)puVar13[3] + puVar30[4] + -1;
          *(char *)(puVar13 + 9) = cVar9;
          *(char *)(puVar13 + 5) = cVar9;
          cVar9 = *(char *)((int)puVar13 + 0xd) + puVar30[6] + -1;
          *(char *)((int)puVar13 + 0x25) = cVar9;
          *(char *)((int)puVar13 + 0x1d) = cVar9;
          *(undefined2 *)((int)puVar13 + 0x16) = uRam8005861a;
          puVar13[2] = auStack_80[*pbVar33];
          puVar13[4] = auStack_80[pbVar33[1]];
          uVar31 = uVar31 + 1;
          puVar13[6] = auStack_80[pbVar33[2]];
          puVar30 = puVar30 + 8;
          puVar13[8] = auStack_80[pbVar33[3]];
          iVar8 = iRam800774e4;
          *puVar13 = *puVar13 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          *(uint *)(iVar8 + 0x3ffc) =
               *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar13 & 0xffffff;
          pbVar33 = pbVar33 + 4;
          puVar13 = puRam80056d48;
        } while (uVar31 < 5);
      }
      else {
        puVar29 = (ushort *)0x801e4f20;
        do {
          uVar12 = uRam800774dc >> 2;
          FUN_801e39ac(*puVar29,puVar29[1],&uStack_a0);
          FUN_801e39ac(*puVar29 + 0x20,puVar29[1],&uStack_9c);
          FUN_801e39ac(*puVar29,puVar29[1] + 0x10,&uStack_98);
          FUN_801e39ac(*puVar29 + 0x20,puVar29[1] + 0x10,&uStack_94);
          puVar13 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar13);
          *(undefined1 *)(puVar13 + 1) = 0x80;
          *(undefined1 *)((int)puVar13 + 5) = 0x80;
          *(undefined1 *)((int)puVar13 + 6) = 0x80;
          uVar2 = uRam800587f2;
          *(undefined1 *)(puVar13 + 7) = uRam800587f2;
          *(undefined1 *)(puVar13 + 3) = uVar2;
          cVar9 = cRam800587f3 + (char)((uVar12 + uVar31) % 3) * '\x10';
          *(char *)((int)puVar13 + 0x15) = cVar9;
          *(char *)((int)puVar13 + 0xd) = cVar9;
          uVar3 = uRam800587f8;
          *(char *)((int)puVar13 + 0x25) = cVar9 + '\x0f';
          *(char *)((int)puVar13 + 0x1d) = cVar9 + '\x0f';
          cVar9 = (char)puVar13[3] + '\x1f';
          *(char *)(puVar13 + 9) = cVar9;
          *(char *)(puVar13 + 5) = cVar9;
          *(undefined2 *)((int)puVar13 + 0xe) = uVar3;
          uVar3 = uRam800587fa;
          puVar13[2] = uStack_a0;
          puVar13[4] = uStack_9c;
          uVar31 = uVar31 + 1;
          puVar13[6] = uStack_98;
          *(undefined2 *)((int)puVar13 + 0x16) = uVar3;
          puVar13[8] = uStack_94;
          iVar8 = iRam800774e4;
          *puVar13 = *puVar13 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          *(uint *)(iVar8 + 0x3ffc) =
               *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar13 & 0xffffff;
          puVar29 = puVar29 + 2;
        } while (uVar31 < 4);
        uVar31 = (uRam800774dc >> 5) % 6;
        sVar35 = (short)uVar31;
        if (uVar31 == 4) {
          sVar35 = 2;
        }
        else if (uVar31 == 5) {
          sVar35 = 1;
        }
        uVar31 = 0;
        pcVar32 = (char *)0x801e4f38;
        puVar29 = (ushort *)0x801e4f30;
        do {
          FUN_801e39ac(*puVar29,puVar29[1],&uStack_90);
          FUN_801e39ac((uint)*puVar29 + (uint)*(ushort *)(pcVar32 + 4),puVar29[1],&uStack_8c);
          FUN_801e39ac(*puVar29,(uint)puVar29[1] + (uint)*(ushort *)(pcVar32 + 6),&uStack_88);
          FUN_801e39ac((uint)*puVar29 + (uint)*(ushort *)(pcVar32 + 4),
                       (uint)puVar29[1] + (uint)*(ushort *)(pcVar32 + 6),&uStack_84);
          puVar13 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar13);
          *(undefined1 *)(puVar13 + 1) = 0x80;
          *(undefined1 *)((int)puVar13 + 5) = 0x80;
          *(undefined1 *)((int)puVar13 + 6) = 0x80;
          cVar9 = cRam80058672 + *pcVar32;
          *(char *)(puVar13 + 7) = cVar9;
          *(char *)(puVar13 + 3) = cVar9;
          cVar9 = cRam80058673 + pcVar32[2];
          *(char *)((int)puVar13 + 0x15) = cVar9;
          *(char *)((int)puVar13 + 0xd) = cVar9;
          *(short *)((int)puVar13 + 0xe) = sRam80058678 + sVar35 * 0x40;
          cVar9 = (char)puVar13[3] + pcVar32[4] + -1;
          *(char *)(puVar13 + 9) = cVar9;
          *(char *)(puVar13 + 5) = cVar9;
          cVar9 = *(char *)((int)puVar13 + 0xd) + pcVar32[6] + -1;
          *(char *)((int)puVar13 + 0x25) = cVar9;
          *(char *)((int)puVar13 + 0x1d) = cVar9;
          uVar3 = uRam8005867a;
          puVar13[2] = uStack_90;
          uVar31 = uVar31 + 1;
          puVar13[4] = uStack_8c;
          puVar29 = puVar29 + 2;
          puVar13[6] = uStack_88;
          *(undefined2 *)((int)puVar13 + 0x16) = uVar3;
          puVar13[8] = uStack_84;
          iVar8 = iRam800774e4;
          *puVar13 = *puVar13 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          *(uint *)(iVar8 + 0x3ffc) =
               *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar13 & 0xffffff;
          pcVar32 = pcVar32 + 8;
        } while (uVar31 < 2);
        uVar31 = 0;
        puVar28 = (undefined2 *)0x801e4f48;
        puVar13 = auStack_80;
        do {
          uVar3 = *puVar28;
          puVar1 = puVar28 + 1;
          puVar28 = puVar28 + 2;
          uVar31 = uVar31 + 1;
          FUN_801e39ac(uVar3,*puVar1,puVar13);
          puVar13 = puVar13 + 1;
        } while (uVar31 < 0xc);
        uVar31 = 0;
        pbVar33 = (byte *)0x801e4f78;
        puVar30 = (undefined1 *)0x801e4f8c;
        do {
          puVar13 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar13);
          *(undefined1 *)(puVar13 + 1) = 0x80;
          *(undefined1 *)((int)puVar13 + 5) = 0x80;
          *(undefined1 *)((int)puVar13 + 6) = 0x80;
          uVar2 = *puVar30;
          *(undefined1 *)(puVar13 + 7) = uVar2;
          *(undefined1 *)(puVar13 + 3) = uVar2;
          cVar9 = cRam80058643 + puVar30[2];
          *(char *)((int)puVar13 + 0x15) = cVar9;
          *(char *)((int)puVar13 + 0xd) = cVar9;
          *(ushort *)((int)puVar13 + 0xe) =
               sRam80058648 + (ushort)*(byte *)(uVar31 + 0x801e4f88) * 0x40;
          cVar9 = (char)puVar13[3] + puVar30[4] + -1;
          *(char *)(puVar13 + 9) = cVar9;
          *(char *)(puVar13 + 5) = cVar9;
          cVar9 = *(char *)((int)puVar13 + 0xd) + puVar30[6] + -1;
          *(char *)((int)puVar13 + 0x25) = cVar9;
          *(char *)((int)puVar13 + 0x1d) = cVar9;
          *(undefined2 *)((int)puVar13 + 0x16) = uRam8005864a;
          puVar13[2] = auStack_80[*pbVar33];
          puVar13[4] = auStack_80[pbVar33[1]];
          uVar31 = uVar31 + 1;
          puVar13[6] = auStack_80[pbVar33[2]];
          puVar30 = puVar30 + 8;
          puVar13[8] = auStack_80[pbVar33[3]];
          iVar8 = iRam800774e4;
          *puVar13 = *puVar13 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          *(uint *)(iVar8 + 0x3ffc) =
               *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar13 & 0xffffff;
          pbVar33 = pbVar33 + 4;
          puVar13 = puRam80056d48;
        } while (uVar31 < 4);
      }
      puRam80056d48 = puVar13 + 9;
      FUN_8004fb2c(puVar13);
      *(undefined1 *)(puVar13 + 3) = 0;
      *(undefined1 *)(puVar13 + 1) = 0;
      *(undefined1 *)((int)puVar13 + 0xd) = 0;
      *(undefined1 *)((int)puVar13 + 5) = 0;
      *(undefined1 *)((int)puVar13 + 0xe) = 0;
      *(undefined1 *)((int)puVar13 + 6) = 0;
      *(undefined1 *)(puVar13 + 7) = 0;
      *(undefined1 *)(puVar13 + 5) = 0;
      *(undefined1 *)((int)puVar13 + 0x1d) = 0;
      *(undefined1 *)((int)puVar13 + 0x15) = 0;
      *(undefined1 *)((int)puVar13 + 0x1e) = 0x40;
      *(undefined1 *)((int)puVar13 + 0x16) = 0x40;
      puVar13[2] = uStack_c0;
      puVar13[4] = uStack_b8;
      puVar13[6] = uStack_b0;
      puVar13[8] = uStack_a8;
      iVar8 = iRam800774e4;
      *puVar13 = *puVar13 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
      *(uint *)(iVar8 + 0x3ffc) = *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar13 & 0xffffff;
    }
    uStack_30 = uStack_30 + 1;
  } while ((int)uStack_30 < 2);
  FUN_801e2058();
  if ((cRam80068714 != cRam800979d0) && (uVar31 = 0, cRam80068714 != '\x01')) {
    puVar13 = (uint *)0x80069168;
    iVar8 = 0;
    puVar25 = (undefined4 *)0x80069308;
    puVar24 = (undefined4 *)0x800691b0;
    puVar22 = (undefined4 *)0x801e4d50;
    puVar21 = (undefined4 *)0x80069240;
    puVar18 = (undefined4 *)0x80069328;
    puVar17 = (uint *)0x80069230;
    puVar16 = (uint *)0x801e4d44;
    do {
      iVar23 = uVar31 * 4;
      uVar12 = *puVar16;
      uVar4 = (int)puVar17 + 3U & 3;
      puVar6 = (uint *)(((int)puVar17 + 3U) - uVar4);
      *puVar6 = *puVar6 & -1 << (uVar4 + 1) * 8 | uVar12 >> (3 - uVar4) * 8;
      *puVar17 = uVar12;
      *puVar18 = 0;
      *puVar21 = 0x3c;
      uVar26 = puVar22[1];
      uVar27 = puVar22[2];
      uVar36 = puVar22[3];
      *puVar24 = *puVar22;
      puVar24[1] = uVar26;
      puVar24[2] = uVar27;
      puVar24[3] = uVar36;
      uVar26 = puVar22[5];
      uVar27 = puVar22[6];
      uVar36 = puVar22[7];
      puVar24[4] = puVar22[4];
      puVar24[5] = uVar26;
      puVar24[6] = uVar27;
      puVar24[7] = uVar36;
      *puVar25 = 0;
      *(undefined4 *)(iVar23 + -0x7ff96de0) = 0x3c;
      uVar12 = *(uint *)(iVar8 + -0x7fe1b250);
      uVar4 = *(uint *)(iVar8 + -0x7fe1b24c);
      uVar5 = (int)puVar13 + 3U & 3;
      puVar6 = (uint *)(((int)puVar13 + 3U) - uVar5);
      *puVar6 = *puVar6 & -1 << (uVar5 + 1) * 8 | uVar12 >> (3 - uVar5) * 8;
      *puVar13 = uVar12;
      uVar12 = (int)puVar13 + 7U & 3;
      puVar6 = (uint *)(((int)puVar13 + 7U) - uVar12);
      *puVar6 = *puVar6 & -1 << (uVar12 + 1) * 8 | uVar4 >> (3 - uVar12) * 8;
      puVar13[1] = uVar4;
      uVar12 = *(uint *)(iVar8 + -0x7fe1b248);
      uVar4 = *(uint *)(iVar8 + -0x7fe1b244);
      uVar5 = (int)puVar13 + 0xbU & 3;
      puVar6 = (uint *)(((int)puVar13 + 0xbU) - uVar5);
      *puVar6 = *puVar6 & -1 << (uVar5 + 1) * 8 | uVar12 >> (3 - uVar5) * 8;
      puVar13[2] = uVar12;
      uVar12 = (int)puVar13 + 0xfU & 3;
      puVar6 = (uint *)(((int)puVar13 + 0xfU) - uVar12);
      *puVar6 = *puVar6 & -1 << (uVar12 + 1) * 8 | uVar4 >> (3 - uVar12) * 8;
      puVar13[3] = uVar4;
      uVar12 = *(uint *)(iVar8 + -0x7fe1b240);
      uVar4 = *(uint *)(iVar8 + -0x7fe1b23c);
      uVar5 = (int)puVar13 + 0x13U & 3;
      puVar6 = (uint *)(((int)puVar13 + 0x13U) - uVar5);
      *puVar6 = *puVar6 & -1 << (uVar5 + 1) * 8 | uVar12 >> (3 - uVar5) * 8;
      puVar13[4] = uVar12;
      uVar12 = (int)puVar13 + 0x17U & 3;
      puVar6 = (uint *)(((int)puVar13 + 0x17U) - uVar12);
      *puVar6 = *puVar6 & -1 << (uVar12 + 1) * 8 | uVar4 >> (3 - uVar12) * 8;
      puVar13[5] = uVar4;
      puVar13 = puVar13 + 6;
      iVar8 = iVar8 + 0x18;
      puVar25 = puVar25 + 1;
      puVar24 = puVar24 + 8;
      puVar22 = puVar22 + 8;
      puVar21 = puVar21 + 1;
      puVar18 = puVar18 + 1;
      puVar17 = puVar17 + 1;
      puVar16 = puVar16 + 1;
      uVar31 = uVar31 + 1;
      *(undefined4 *)(iVar23 + -0x7ff96d08) = 0;
      *(undefined4 *)(iVar23 + -0x7ff96df0) = 0x3c;
    } while (uVar31 < 3);
  }
  FUN_8002a2b8();
  return;
}


==== FUNCTION 801e4c00 .. 801e4c8f
// callers:

undefined4 FUN_801e4c00(undefined4 param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  uint uVar3;
  uint uVar4;
  
  FUN_8002aca0(0x801e4c90,0x801e4c9c,0x801e4cfc);
  uVar1 = FUN_801e3868(param_1);
  uRam801e4fac = 0xff;
  uRam801e4fad = 0xff;
  puVar2 = (undefined1 *)0x801e4fb0;
  uVar3 = 0;
  do {
    *puVar2 = 0xff;
    uVar4 = uVar3 + 1;
    puVar2 = (undefined1 *)(uVar3 + 0x801e4fb1);
    uVar3 = uVar4;
  } while (uVar4 < 4);
  FUN_801e1dbc();
  return uVar1;
}


