==== FUNCTION 801e17b4 .. 801e183b
// callers: 801e48ac

void FUN_801e17b4(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    sVar1 = (short)iVar2;
    iVar2 = iVar2 + 1;
    *(undefined1 *)(sVar1 * 0x14 + -0x7fe197b4) = 0;
  } while (iVar2 * 0x10000 >> 0x10 < 0xc);
  iVar2 = 0;
  do {
    sVar1 = (short)iVar2;
    iVar2 = iVar2 + 1;
    *(undefined1 *)(sVar1 * 0xc + -0x7fe19ab4) = 0;
  } while (iVar2 * 0x10000 >> 0x10 < 0x40);
  return;
}


==== FUNCTION 801e183c .. 801e18cb
// callers: 801e4330

void FUN_801e183c(void)

{
  int iVar1;
  char *pcVar2;
  
  FUN_8004affc(0x800613b8);
  FUN_8004b08c(0x800613b8);
  iVar1 = 0;
  do {
    FUN_801e18cc((int)(short)iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0xc);
  iVar1 = 0;
  pcVar2 = (char *)0x801e654c;
  do {
    if (*pcVar2 != '\0') {
      FUN_801e2638((int)(short)iVar1);
    }
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 0xc;
  } while (iVar1 < 0x40);
  return;
}


==== FUNCTION 801e18cc .. 801e1fdf
// callers: 801e186c

void FUN_801e18cc(short param_1)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  uint *puVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short *psVar10;
  int iVar11;
  int iVar12;
  char cVar13;
  byte *pbVar14;
  short sStack_30;
  short sStack_2e;
  undefined1 auStack_28 [4];
  int iStack_24;
  
  iVar7 = param_1 * 0x14;
  pbVar14 = (byte *)(iVar7 + -0x7fe197b4);
  bVar1 = *pbVar14;
  iVar12 = *(int *)(*(int *)(iRam800979d4 + 0xc) + 0x4dc);
  if (bVar1 == 1) {
LAB_801e1a24:
    if ((cRam800674a4 == '\0') && (uRam800774e8 != 0)) {
      if ((uRam80068704 & 1) != 0) {
        *(byte *)(iVar7 + -0x7fe197b3) = *(char *)(iVar7 + -0x7fe197b3) + 1U & 1;
      }
      if (*(char *)(iVar7 + -0x7fe197b3) == '\0') {
        iVar9 = 200 - *(short *)(iVar7 + -0x7fe197b0);
        iVar12 = (int)((ulonglong)((longlong)iVar9 * 0x66666667) >> 0x20);
        iVar11 = 300 - *(short *)(iVar7 + -0x7fe197ae);
        iVar8 = (int)((ulonglong)((longlong)iVar11 * 0x66666667) >> 0x20);
      }
      else {
        iVar9 = 300 - *(short *)(iVar7 + -0x7fe197b0);
        iVar12 = (int)((ulonglong)((longlong)iVar9 * 0x66666667) >> 0x20);
        iVar11 = 0x28 - *(short *)(iVar7 + -0x7fe197ae);
        iVar8 = (int)((ulonglong)((longlong)iVar11 * 0x66666667) >> 0x20);
      }
      *(short *)(iVar7 + -0x7fe197b0) =
           *(short *)(iVar7 + -0x7fe197b0) + ((short)(iVar12 >> 2) - (short)(iVar9 >> 0x1f));
      *(short *)(iVar7 + -0x7fe197ae) =
           *(short *)(iVar7 + -0x7fe197ae) + ((short)(iVar8 >> 2) - (short)(iVar11 >> 0x1f));
    }
    if ((uRam80068704 & 0x40) == 0) {
      if (cRam80068714 != '\0') {
        *pbVar14 = 2;
      }
    }
    else {
LAB_801e1c3c:
      *pbVar14 = 3;
    }
  }
  else {
    if (bVar1 < 2) {
      if (bVar1 == 0) {
        iVar9 = param_1 * 8;
        iVar8 = *(short *)(iVar9 + *(int *)(iVar12 + 4) + 0x200) * 0x600;
        if (iVar8 < 0) {
          iVar8 = iVar8 + 0xfff;
        }
        *(short *)(iVar7 + -0x7fe197a8) = (short)(iVar8 >> 0xc);
        iVar8 = *(short *)(iVar9 + *(int *)(iVar12 + 4) + 0x202) * 0x600;
        if (iVar8 < 0) {
          iVar8 = iVar8 + 0xfff;
        }
        *(short *)(iVar7 + -0x7fe197a6) = (short)(iVar8 >> 0xc);
        iVar12 = *(short *)(iVar9 + *(int *)(iVar12 + 4) + 0x204) * 0x600;
        if (iVar12 < 0) {
          iVar12 = iVar12 + 0xfff;
        }
        *(short *)(iVar7 + -0x7fe197a4) = (short)(iVar12 >> 0xc);
        *(undefined2 *)(iVar7 + -0x7fe197b0) = 300;
        *(undefined2 *)(iVar7 + -0x7fe197b2) = 0;
        *(undefined2 *)(iVar7 + -0x7fe197ae) = 0x28;
        *(undefined1 *)(iVar7 + -0x7fe197b3) = 0;
        *(undefined2 *)(iVar7 + -0x7fe197ac) = 0;
        *(undefined2 *)(iVar7 + -0x7fe197aa) = 0;
        *pbVar14 = *pbVar14 + 1;
        goto LAB_801e1a24;
      }
    }
    else if (bVar1 == 2) {
      if ((cRam800674a4 == '\0') && (uRam800774e8 != 0)) {
        if ((uRam80068704 & 1) != 0) {
          *(byte *)(iVar7 + -0x7fe197b3) = *(char *)(iVar7 + -0x7fe197b3) + 1U & 1;
        }
        if (*(char *)(iVar7 + -0x7fe197b3) == '\0') {
          iVar9 = 200 - *(short *)(iVar7 + -0x7fe197b0);
          iVar12 = (int)((ulonglong)((longlong)iVar9 * 0x66666667) >> 0x20);
          iVar11 = 500 - *(short *)(iVar7 + -0x7fe197ae);
          iVar8 = (int)((ulonglong)((longlong)iVar11 * 0x66666667) >> 0x20);
        }
        else {
          iVar9 = 300 - *(short *)(iVar7 + -0x7fe197b0);
          iVar12 = (int)((ulonglong)((longlong)iVar9 * 0x66666667) >> 0x20);
          iVar11 = 0x28 - *(short *)(iVar7 + -0x7fe197ae);
          iVar8 = (int)((ulonglong)((longlong)iVar11 * 0x66666667) >> 0x20);
        }
        *(short *)(iVar7 + -0x7fe197b0) =
             *(short *)(iVar7 + -0x7fe197b0) + ((short)(iVar12 >> 1) - (short)(iVar9 >> 0x1f));
        *(short *)(iVar7 + -0x7fe197ae) =
             *(short *)(iVar7 + -0x7fe197ae) + ((short)(iVar8 >> 1) - (short)(iVar11 >> 0x1f));
      }
      if ((uRam80068704 & 0x40) != 0) goto LAB_801e1c3c;
      goto LAB_801e1d5c;
    }
    if (cRam800674a4 != '\0') goto LAB_801e1e38;
    if (uRam800774e8 != 0) {
      iVar12 = (uint)*(ushort *)(iVar7 + -0x7fe197ac) + uRam800774e8 * 0x80;
      iVar8 = iVar12 * 0x10000 >> 0x10;
      *(short *)(iVar7 + -0x7fe197ac) = (short)iVar12;
      iVar12 = iVar8;
      if (iVar8 < 0) {
        iVar12 = iVar8 + 0x7ff;
      }
      iVar8 = iVar8 + (iVar12 >> 0xb) * -0x800;
      *(short *)(iVar7 + -0x7fe197ac) = (short)iVar8;
      iVar8 = (iVar8 * 0x10000 >> 0x10) + param_1 * 0x300;
      iVar12 = iVar8;
      if (iVar8 < 0) {
        iVar12 = iVar8 + 0x7ff;
      }
      psVar10 = (short *)((iVar8 + (iVar12 >> 0xb) * -0x800 & 0xfffU) * 2 + -0x7ffae48c);
      iVar12 = *psVar10 * 100;
      if (iVar12 < 0) {
        iVar12 = iVar12 + 0xfff;
      }
      *(short *)(iVar7 + -0x7fe197b0) = (short)(iVar12 >> 0xc) + 200;
      iVar12 = *psVar10 * 0x1cc;
      if (iVar12 < 0) {
        iVar12 = iVar12 + 0xfff;
      }
      *(short *)(iVar7 + -0x7fe197ae) = 500 - (short)(iVar12 >> 0xc);
    }
  }
LAB_801e1d5c:
  if ((cRam800674a4 == '\0') && (uRam800774e8 != 0)) {
    sVar5 = *(short *)(iVar7 + -0x7fe197b2) + (short)uRam800774e8;
    *(short *)(iVar7 + -0x7fe197b2) = sVar5;
    if (6 < sVar5) {
      *(undefined2 *)(iVar7 + -0x7fe197b2) = 0;
    }
    iVar12 = (uint)*(ushort *)(iVar7 + -0x7fe197aa) - (uRam800774e8 & 0xffff);
    *(short *)(iVar7 + -0x7fe197aa) = (short)iVar12;
    if (iVar12 * 0x10000 < 1) {
      iVar12 = FUN_801e278c(0x96);
      uVar3 = *(ushort *)(iVar7 + -0x7fe197a8);
      sVar5 = *(short *)(iVar7 + -0x7fe197a6);
      iVar8 = FUN_801e278c(0x96);
      if ((ushort)(param_1 - 3U) < 6) {
        FUN_801e25e4((int)(((uint)uVar3 + iVar12) * 0x10000) >> 0x10,(int)sVar5,
                     (int)(((uint)*(ushort *)(iVar7 + -0x7fe197a4) + iVar8) * 0x10000) >> 0x10);
      }
      sVar5 = FUN_801e27d4(0x14);
      *(short *)(iVar7 + -0x7fe197aa) = sVar5 + 5;
    }
  }
LAB_801e1e38:
  iVar12 = FUN_8004b47c(iVar7 + -0x7fe197a8,&sStack_30,auStack_28,&iStack_24);
  uVar3 = uRam800580aa;
  puVar4 = puRam80056d48;
  if ((iVar12 - 0x60U < 0x1000) && (-1 < iStack_24)) {
    sVar5 = *(short *)(iVar7 + -0x7fe197b0);
    sVar2 = *(short *)(iVar7 + -0x7fe197ae);
    cVar13 = ((char)*(undefined2 *)(iVar7 + -0x7fe197b2) + '\x01') * ' ';
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar4);
    FUN_8004fa0c(puVar4,1);
    *(undefined1 *)((int)puVar4 + 6) = 0x80;
    *(undefined1 *)((int)puVar4 + 5) = 0x80;
    *(undefined1 *)(puVar4 + 1) = 0x80;
    *(char *)(puVar4 + 7) = cVar13;
    *(char *)(puVar4 + 3) = cVar13;
    *(undefined1 *)((int)puVar4 + 0x15) = 0xc0;
    *(undefined1 *)((int)puVar4 + 0xd) = 0xc0;
    sVar6 = sRam800580a8;
    *(char *)(puVar4 + 9) = cVar13 + '\x1f';
    *(char *)(puVar4 + 5) = cVar13 + '\x1f';
    *(ushort *)((int)puVar4 + 0x16) = uVar3 | 0x20;
    *(undefined1 *)((int)puVar4 + 0x25) = 0xff;
    *(undefined1 *)((int)puVar4 + 0x1d) = 0xff;
    *(short *)((int)puVar4 + 0xe) = sVar6 + 0x1c0;
    sVar5 = (short)((((int)sVar5 << 10) / 5) / iVar12);
    sVar6 = sStack_30 - sVar5;
    *(short *)(puVar4 + 6) = sVar6;
    *(short *)(puVar4 + 2) = sVar6;
    sStack_30 = sStack_30 + sVar5;
    *(short *)(puVar4 + 8) = sStack_30;
    *(short *)(puVar4 + 4) = sStack_30;
    sVar5 = sStack_2e + (short)(((int)sVar2 << 8) / iVar12) * -2;
    *(short *)((int)puVar4 + 0x12) = sVar5;
    *(short *)((int)puVar4 + 10) = sVar5;
    *(short *)((int)puVar4 + 0x22) = sStack_2e;
    *(short *)((int)puVar4 + 0x1a) = sStack_2e;
    iVar7 = iVar12 * 4 + iRam800774e4;
    *puVar4 = *puVar4 & 0xff000000 | *(uint *)(iVar7 + -0x180) & 0xffffff;
    *(uint *)(iVar7 + -0x180) = *(uint *)(iVar7 + -0x180) & 0xff000000 | (uint)puVar4 & 0xffffff;
  }
  return;
}


==== FUNCTION 801e1fe0 .. 801e2013
// callers: 801e48b4

void FUN_801e1fe0(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  iVar2 = 0x5f;
  puVar1 = (undefined1 *)0x801e6528;
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -0x24;
  } while (-1 < iVar2);
  uRam801e57c0 = 0;
  uRam801e693c = 0;
  return;
}


==== FUNCTION 801e2014 .. 801e2283
// callers: 801e2f7c

void FUN_801e2014(int param_1,int param_2,int param_3)

{
  bool bVar1;
  undefined1 uVar2;
  short sVar3;
  undefined2 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  undefined2 uStack_40;
  undefined2 uStack_3e;
  undefined2 uStack_3c;
  short sStack_38;
  short sStack_36;
  undefined1 auStack_30 [4];
  int iStack_2c;
  
  FUN_8004affc(0x800613b8);
  FUN_8004b08c(0x800613b8);
  uStack_40 = (undefined2)param_1;
  uStack_3e = (undefined2)param_2;
  uStack_3c = (undefined2)param_3;
  FUN_8004b47c(&uStack_40,&sStack_38,auStack_30,&iStack_2c);
  if ((((-1 < iStack_2c) && ((ushort)(sStack_38 + 0x80U) < 0x301)) && (-0x81 < sStack_36)) &&
     (sStack_36 < 0x171)) {
    iVar5 = FUN_8004c45c(param_3,param_1);
    iVar9 = 0;
    do {
      iVar8 = iRam801e57c0 * 0x24;
      *(undefined1 *)(iVar8 + -0x7fe1a834) = 1;
      *(undefined1 *)(iVar8 + -0x7fe1a833) = 0;
      uVar2 = FUN_801e27d4(4);
      *(undefined1 *)(iVar8 + -0x7fe1a831) = uVar2;
      *(undefined1 *)(iVar8 + -0x7fe1a832) = 0;
      sVar3 = FUN_801e27d4(300);
      *(short *)(iVar8 + -0x7fe1a82e) = sVar3 + 100;
      uVar4 = FUN_801e27d4(0x1000);
      *(undefined2 *)(iVar8 + -0x7fe1a82c) = uVar4;
      uVar4 = FUN_801e27d4(4);
      *(undefined2 *)(iVar8 + -0x7fe1a830) = uVar4;
      iVar6 = FUN_801e278c(400);
      *(int *)(iVar8 + -0x7fe1a828) = (param_1 + iVar6) * 0x1000;
      iVar6 = FUN_801e278c(800);
      *(int *)(iVar8 + -0x7fe1a824) = (param_2 + iVar6) * 0x1000;
      iVar6 = FUN_801e278c(400);
      *(int *)(iVar8 + -0x7fe1a820) = (param_3 + iVar6) * 0x1000;
      iVar6 = FUN_801e278c(0x140);
      uVar7 = (iVar5 + 0x800U & 0xfff) + iVar6 & 0xfff;
      iVar6 = FUN_801e27d4(200);
      *(int *)(iVar8 + -0x7fe1a81c) =
           (iVar6 + 10) * (int)*(short *)((uVar7 + 0x400) * 2 + -0x7ffae48c);
      iVar6 = FUN_801e27d4(10);
      *(int *)(iVar8 + -0x7fe1a818) = iVar6 << 0xc;
      iVar6 = FUN_801e27d4(200);
      iRam801e57c0 = iRam801e57c0 + 1;
      bVar1 = 0x5f < iRam801e57c0;
      *(int *)(iVar8 + -0x7fe1a814) = (iVar6 + 10) * (int)*(short *)(uVar7 * 2 + -0x7ffae48c);
      if (bVar1) {
        iRam801e57c0 = 0;
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < 8);
    if (iRam801e693c < 1) {
      iRam801e693c = 0x1e;
      FUN_80034f40(0x14,0x4000,0xffffffff,0xffffffff,0xffffffff);
    }
  }
  return;
}


==== FUNCTION 801e2284 .. 801e2313
// callers: 801e4338

void FUN_801e2284(void)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = 0;
  pcVar2 = (char *)0x801e57cc;
  do {
    if (*pcVar2 != '\0') {
      FUN_801e2314((int)(short)iVar1);
    }
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 0x24;
  } while (iVar1 < 0x60);
  if ((cRam800674a4 == '\0') && (iRam800774e8 != 0)) {
    iRam801e693c = iRam801e693c - iRam800774e8;
  }
  return;
}


==== FUNCTION 801e2314 .. 801e25e3
// callers: 801e22b4

void FUN_801e2314(short param_1)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  ushort uVar5;
  uint *puVar6;
  undefined2 uStack_10;
  undefined2 uStack_e;
  undefined2 uStack_c;
  
  iVar4 = param_1 * 0x24;
  puVar6 = (uint *)(iVar4 + -0x7fe1a834);
  if ((cRam800674a4 == '\0') && (iRam800774e8 != 0)) {
    *(int *)(iVar4 + -0x7fe1a828) = *(int *)(iVar4 + -0x7fe1a828) + *(int *)(iVar4 + -0x7fe1a81c);
    *(int *)(iVar4 + -0x7fe1a824) = *(int *)(iVar4 + -0x7fe1a824) + *(int *)(iVar4 + -0x7fe1a818);
    *(int *)(iVar4 + -0x7fe1a820) = *(int *)(iVar4 + -0x7fe1a820) + *(int *)(iVar4 + -0x7fe1a814);
    if (*(char *)(iVar4 + -0x7fe1a833) == '\0') {
      *(int *)(iVar4 + -0x7fe1a818) = *(int *)(iVar4 + -0x7fe1a818) + -0xf000;
      if (*(int *)(iVar4 + -0x7fe1a824) < 1) {
        iVar2 = FUN_801e278c(0x3c);
        *(int *)(iVar4 + -0x7fe1a81c) = iVar2 << 0xc;
        iVar2 = FUN_801e278c(0x3c);
        *(int *)(iVar4 + -0x7fe1a814) = iVar2 << 0xc;
        *(int *)(iVar4 + -0x7fe1a818) = -*(int *)(iVar4 + -0x7fe1a818) / 6;
        uVar1 = FUN_801e27d4(0x1000);
        *(undefined2 *)(iVar4 + -0x7fe1a82c) = uVar1;
        iVar2 = (uint)*(ushort *)(iVar4 + -0x7fe1a82e) << 0x10;
        *(short *)(iVar4 + -0x7fe1a82e) = (short)((iVar2 >> 0x10) - (iVar2 >> 0x1f) >> 1);
        *(char *)(iVar4 + -0x7fe1a833) = *(char *)(iVar4 + -0x7fe1a833) + '\x01';
      }
    }
    else if (((*(char *)(iVar4 + -0x7fe1a833) == '\x01') &&
             (iVar2 = *(int *)(iVar4 + -0x7fe1a818) + -0x7000, *(int *)(iVar4 + -0x7fe1a818) = iVar2
             , iVar2 < 0)) && (*(int *)(iVar4 + -0x7fe1a824) < 1)) {
      *(char *)puVar6 = '\0';
    }
  }
  uVar3 = *(byte *)(iVar4 + -0x7fe1a832) + 1;
  *(char *)(iVar4 + -0x7fe1a832) = (char)uVar3;
  if (*(char *)puVar6 != '\0') {
    uVar5 = uVar3 & 2;
    if (*(char *)(iVar4 + -0x7fe1a833) == '\0') {
      uVar5 = uVar3 & 1;
    }
    if ((*(char *)(iVar4 + -0x7fe1a833) == '\0') || ((*puVar6 & 0x1ff00) == 0x100)) {
      iVar2 = *(int *)(iVar4 + -0x7fe1a828);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      uStack_10 = (undefined2)(iVar2 >> 0xc);
      iVar2 = *(int *)(iVar4 + -0x7fe1a824);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      uStack_e = (undefined2)(iVar2 >> 0xc);
      iVar2 = *(int *)(iVar4 + -0x7fe1a820);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      uStack_c = (undefined2)(iVar2 >> 0xc);
      FUN_80036ae8(0x80,0x80,0x80,&uStack_10,
                   *(undefined1 *)(*(short *)(iVar4 + -0x7fe1a830) * 4 + -0x7fe1b5fc),
                   *(undefined1 *)(*(short *)(iVar4 + -0x7fe1a830) * 4 + -0x7fe1b5fb),
                   sRam800580a8 + (uVar5 + 5) * 0x40,
                   *(undefined1 *)(*(short *)(iVar4 + -0x7fe1a830) * 4 + -0x7fe1b5fa),
                   *(undefined1 *)(*(short *)(iVar4 + -0x7fe1a830) * 4 + -0x7fe1b5f9),uRam800580aa,
                   (int)*(short *)(iVar4 + -0x7fe1a82e),*(undefined2 *)(iVar4 + -0x7fe1a82c),2,
                   uRam800774e4);
    }
  }
  return;
}


==== FUNCTION 801e25e4 .. 801e2637
// callers: 801e1e1c

void FUN_801e25e4(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = 0;
  pcVar1 = (char *)0x801e654c;
  do {
    iVar2 = iVar2 + 1;
    if (*pcVar1 == '\0') {
      *pcVar1 = '\x01';
      pcVar1[1] = '\0';
      pcVar1[2] = -0x40;
      pcVar1[3] = '\0';
      *(undefined2 *)(pcVar1 + 4) = param_1;
      *(undefined2 *)(pcVar1 + 6) = param_2;
      *(undefined2 *)(pcVar1 + 8) = param_3;
      return;
    }
    pcVar1 = pcVar1 + 0xc;
  } while (iVar2 < 0x40);
  return;
}


==== FUNCTION 801e2638 .. 801e278b
// callers: 801e18a0

void FUN_801e2638(short param_1)

{
  undefined1 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  undefined2 uStack_10;
  undefined2 uStack_e;
  undefined2 uStack_c;
  
  iVar4 = param_1 * 0xc;
  if ((cRam800674a4 == '\0') && (iRam800774e8 != 0)) {
    sVar2 = (short)iRam800774e8;
    iVar3 = (uint)*(ushort *)(iVar4 + -0x7fe19ab2) + iRam800774e8 * -4;
    *(short *)(iVar4 + -0x7fe19ab2) = (short)iVar3;
    *(short *)(iVar4 + -0x7fe19aae) = *(short *)(iVar4 + -0x7fe19aae) + sVar2 * 0x50;
    if (iVar3 * 0x10000 < 0) {
      *(undefined2 *)(iVar4 + -0x7fe19ab2) = 0;
    }
    *(byte *)(iVar4 + -0x7fe19ab3) = *(char *)(iVar4 + -0x7fe19ab3) + 1U & 1;
  }
  uStack_10 = *(undefined2 *)(iVar4 + -0x7fe19ab0);
  uStack_e = *(undefined2 *)(iVar4 + -0x7fe19aae);
  uStack_c = *(undefined2 *)(iVar4 + -0x7fe19aac);
  uVar1 = *(undefined1 *)(iVar4 + -0x7fe19ab2);
  FUN_80035a30(uVar1,uVar1,uVar1,&uStack_10,
               *(undefined1 *)((uint)*(byte *)(iVar4 + -0x7fe19ab3) * 2 + -0x7fe1b5ec),
               *(undefined1 *)((uint)*(byte *)(iVar4 + -0x7fe19ab3) * 2 + -0x7fe1b5eb),
               sRam800580a8 + 0x1c0,0x10,0x10,uRam800580aa,300,2,uRam800774e4);
  if (*(short *)(iVar4 + -0x7fe19ab2) == 0) {
    *(undefined1 *)(iVar4 + -0x7fe19ab4) = 0;
  }
  return;
}


==== FUNCTION 801e278c .. 801e27d3
// callers: 801e1dd0 801e1de4 801e214c 801e2160 801e2174 801e2188 801e23c8 801e23d8

int FUN_801e278c(int param_1)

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


==== FUNCTION 801e27d4 .. 801e281b
// callers: 801e1e24 801e2114 801e2124 801e2134 801e2140 801e2198 801e21c0 801e21d0 801e240c

int FUN_801e27d4(int param_1)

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


==== FUNCTION 801e281c .. 801e2883
// callers: 801e2a90

void FUN_801e281c(undefined4 *param_1,undefined4 *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 in_zero;
  undefined4 in_at;
  int iVar3;
  uint uVar4;
  
  setCopReg(2,in_zero,uRam801e4a18);
  setCopReg(2,in_at,uRam801e4a1c);
  setCopReg(2,0x13,uRam801e4a20);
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


==== FUNCTION 801e2884 .. 801e297b
// callers: 801e2a24 801e2a80

void FUN_801e2884(undefined4 param_1,ushort *param_2,undefined4 *param_3,undefined4 *param_4,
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


==== FUNCTION 801e297c .. 801e2983
// callers: 801e35ec

void FUN_801e297c(void)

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
    sVar3 = -0x2120;
    iVar2 = 0;
    iVar1 = 0x1f800000;
    do {
      *(short *)(iVar1 + 0x1f8) = sVar3;
      sVar3 = sVar3 + 0x350;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 0x15);
    uVar11 = 0;
    iVar13 = -0x2120;
    FUN_801e2884(0xffffdee0,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar2 = 0;
    iVar1 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x350;
      FUN_801e2884(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e281c(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e6940 + iRam800774ec * 16000 + iVar1);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar3 = (short)*puVar6;
          if (sVar3 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e2c10;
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
LAB_801e2c10:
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


==== FUNCTION 801e2984 .. 801e2c6f
// callers:

void FUN_801e2984(void)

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
    sVar3 = -0x2120;
    iVar2 = 0;
    iVar1 = 0x1f800000;
    do {
      *(short *)(iVar1 + 0x1f8) = sVar3;
      sVar3 = sVar3 + 0x350;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 0x15);
    uVar11 = 0;
    iVar13 = -0x2120;
    FUN_801e2884(0xffffdee0,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar2 = 0;
    iVar1 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x350;
      FUN_801e2884(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e281c(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e6940 + iRam800774ec * 16000 + iVar1);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar3 = (short)*puVar6;
          if (sVar3 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e2c10;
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
LAB_801e2c10:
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


==== FUNCTION 801e2c70 .. 801e2ddf
// callers: 801e46ec

/* WARNING: Restarted to delay deadcode elimination for space: ram */

int FUN_801e2c70(int param_1)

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
  iRam801e6940 = param_1;
  do {
    uVar7 = 0;
    iVar8 = 0;
    do {
      uVar5 = 0;
      iVar6 = 0;
      do {
        uVar4 = (uVar7 & 1) * 2 + (uVar5 & 1);
        iVar3 = iRam801e6940 + iVar9 + iVar8 + iVar6;
        FUN_8004fb0c(iVar3);
        *(byte *)(iVar3 + 0xc) = ((byte)uVar4 & 1) * ' ' + -0x40;
        *(char *)(iVar3 + 0xd) = (char)((uVar4 >> 1) << 5);
        sVar1 = sRam80057fb8;
        uVar5 = uVar5 + 1;
        *(undefined1 *)(iVar3 + 0x15) = *(undefined1 *)(iVar3 + 0xd);
        *(short *)(iVar3 + 0xe) = sVar1 + 0xc0;
        *(char *)(iVar3 + 0x14) = *(char *)(iVar3 + 0xc) + '\x1f';
        uVar2 = uRam80057fba;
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


==== FUNCTION 801e2de0 .. 801e3003
// callers: 801e30c8

void FUN_801e2de0(int param_1,int param_2,uint param_3,int param_4)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  short sVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  
  uRam801e57bc = 1;
  *(char *)(param_3 + param_2 * 0x10 + param_1 * 0x80 + -0x7fe1a944) = (char)param_4;
  iVar5 = (param_1 * 0x80 + param_2 * 0x10 + param_3) * 0x28;
  iVar7 = iRam801e4a2c + iVar5 + 0x2800;
  sVar4 = sRam800580a8 + 0x100;
  iVar5 = iRam801e4a2c + iVar5;
  *(short *)(iVar7 + 0xe) = sVar4;
  *(short *)(iVar5 + 0xe) = sVar4;
  uVar2 = uRam800580aa;
  *(undefined2 *)(iVar7 + 0x16) = uRam800580aa;
  *(undefined2 *)(iVar5 + 0x16) = uVar2;
  if (param_4 == 1) {
    *(undefined1 *)(iVar7 + 0x1c) = 0;
    *(undefined1 *)(iVar7 + 0xc) = 0;
    *(undefined1 *)(iVar5 + 0x1c) = 0;
    *(undefined1 *)(iVar5 + 0xc) = 0;
    *(undefined1 *)(iVar7 + 0x24) = 0x1f;
    *(undefined1 *)(iVar7 + 0x14) = 0x1f;
    *(undefined1 *)(iVar5 + 0x24) = 0x1f;
    *(undefined1 *)(iVar5 + 0x14) = 0x1f;
    if (param_3 - 4 < 8) {
      *(undefined1 *)(iVar7 + 0x15) = 0xc0;
      *(undefined1 *)(iVar7 + 0xd) = 0xc0;
      *(undefined1 *)(iVar5 + 0x15) = 0xc0;
      *(undefined1 *)(iVar5 + 0xd) = 0xc0;
      uVar3 = 0xcf;
    }
    else {
      *(undefined1 *)(iVar7 + 0x15) = 0xd0;
      *(undefined1 *)(iVar7 + 0xd) = 0xd0;
      *(undefined1 *)(iVar5 + 0x15) = 0xd0;
      *(undefined1 *)(iVar5 + 0xd) = 0xd0;
      uVar3 = 0xff;
    }
    *(undefined1 *)(iVar7 + 0x25) = uVar3;
    *(undefined1 *)(iVar7 + 0x1d) = uVar3;
    *(undefined1 *)(iVar5 + 0x25) = uVar3;
    *(undefined1 *)(iVar5 + 0x1d) = uVar3;
    psVar6 = (short *)(param_1 * 0x640 + param_2 * 200 + -0x7fe1b5c4 +
                      ((param_3 >> 2) * 5 + (param_3 & 3)) * 8);
    FUN_801e2014((int)*psVar6 + (int)psVar6[0x18] >> 1,(int)psVar6[1] + (int)psVar6[0x19] >> 1,
                 (int)psVar6[2] + (int)psVar6[0x1a] >> 1);
  }
  if (param_3 < 8) {
    uVar3 = *(undefined1 *)(iVar5 + 0x1d);
    uVar1 = *(undefined1 *)(iVar5 + 0xd);
    *(undefined1 *)(iVar7 + 0x15) = uVar3;
    *(undefined1 *)(iVar7 + 0xd) = uVar3;
    *(undefined1 *)(iVar5 + 0x15) = uVar3;
    *(undefined1 *)(iVar5 + 0xd) = uVar3;
    *(undefined1 *)(iVar7 + 0x25) = uVar1;
    *(undefined1 *)(iVar7 + 0x1d) = uVar1;
    *(undefined1 *)(iVar5 + 0x25) = uVar1;
    *(undefined1 *)(iVar5 + 0x1d) = uVar1;
  }
  if ((param_3 & 1) != 0) {
    uVar3 = *(undefined1 *)(iVar5 + 0x14);
    uVar1 = *(undefined1 *)(iVar5 + 0xc);
    *(undefined1 *)(iVar7 + 0x1c) = uVar3;
    *(undefined1 *)(iVar7 + 0xc) = uVar3;
    *(undefined1 *)(iVar5 + 0x1c) = uVar3;
    *(undefined1 *)(iVar5 + 0xc) = uVar3;
    *(undefined1 *)(iVar7 + 0x24) = uVar1;
    *(undefined1 *)(iVar7 + 0x14) = uVar1;
    *(undefined1 *)(iVar5 + 0x24) = uVar1;
    *(undefined1 *)(iVar5 + 0x14) = uVar1;
  }
  return;
}


==== FUNCTION 801e3004 .. 801e34df
// callers: 801e35e4

void FUN_801e3004(int param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  int *piVar11;
  int *piVar12;
  int iVar13;
  char *pcVar14;
  uint *puVar15;
  int iVar16;
  undefined1 auStack_50 [4];
  undefined1 auStack_4c [4];
  undefined2 uStack_48;
  char cStack_40;
  int iStack_38;
  uint uStack_30;
  
  if (0 < param_1) {
    cRam801e57bd = cRam801e57bd + (char)param_1;
  }
  if ((cRam801e57bd != '\0') && (uVar2 = FUN_800500fc(), (uVar2 & 1) == 0)) {
    uVar2 = 0;
    do {
      uVar3 = FUN_800500fc();
      uVar4 = FUN_800500fc();
      uVar5 = FUN_800500fc();
      uVar2 = uVar2 + 1;
      if (*(char *)((uVar5 & 0xf) + (uVar4 & 7) * 0x10 + (uVar3 & 1) * 0x80 + -0x7fe1a944) == '\0')
      {
        FUN_801e2de0(uVar3 & 1,uVar4 & 7,uVar5 & 0xf,1);
        cRam801e57bd = cRam801e57bd + -1;
        break;
      }
    } while (uVar2 < 8);
  }
  uVar2 = (uRam800774dc >> 1) % 0xc;
  cStack_40 = (char)((uVar2 & 3) << 6);
  uStack_48 = *(undefined2 *)(((uVar2 >> 2) + 1) * 0x30 + -0x7ffa8046);
  puVar15 = puRam801e4a2c;
  if (iRam800774ec != 0) {
    puVar15 = puRam801e4a2c + 0xa00;
  }
  FUN_8004affc(0x800613b8);
  FUN_8004b08c(0x800613b8);
  uVar2 = 0;
  uStack_30 = 0xff000000;
  iStack_38 = 0;
  do {
    uVar3 = 0;
    iVar16 = 0;
    do {
      puVar9 = (uint *)0x1f800064;
      iVar13 = iStack_38 + iVar16 + -0x7fe1b5c4;
      FUN_8004b56c(iVar13,iVar13 + 0x20,iVar13 + 0xa0,iVar13 + 0xc0,0x1f800064,0x1f800068,0x1f80006c
                   ,0x1f800070,auStack_50,auStack_4c);
      piVar11 = (int *)0x1f800000;
      if (((((((sRam1f800064 < 0) && (sRam1f800068 < 0)) && ((int)((uint)uRam1f80006c << 0x10) < 0))
            && (sRam1f800070 < 0)) ||
           (((sRam1f800066 < 0 && (sRam1f80006a < 0)) && ((sRam1f80006e < 0 && (sRam1f800072 < 0))))
           )) || (((0x1ff < sRam1f800064 && (0x1ff < sRam1f800068)) &&
                  ((0x1ff < (short)uRam1f80006c && (0x1ff < sRam1f800070)))))) ||
         ((((0xef < sRam1f800066 && (0xef < sRam1f80006a)) && (0xef < sRam1f80006e)) &&
          (0xef < sRam1f800072)))) {
        puVar15 = puVar15 + 0xa0;
      }
      else {
        pcVar14 = (char *)(uVar2 * 0x80 + uVar3 * 0x10 + -0x7fe1a944);
        FUN_8001e1a4(iVar13,0x1f800064,0x1f800000,0x19);
        uVar4 = 0;
        do {
          uVar5 = 0;
          puVar8 = puVar9 + 6;
          puVar7 = puVar15 + 5;
          do {
            piVar12 = piVar11;
            puVar10 = puVar9;
            uVar6 = (*piVar12 + piVar12[6] >> 3) - 0x60;
            if (uVar6 < 0x1000) {
              puVar7[-3] = *puVar10;
              puVar7[-1] = puVar8[-5];
              puVar7[1] = puVar8[-1];
              puVar7[3] = *puVar8;
              if (*pcVar14 == '\0') {
                *(undefined2 *)((int)puVar7 + 2) = uStack_48;
                cVar1 = cStack_40 + ((byte)uVar5 & 1) * ' ';
                *(char *)(puVar7 + 2) = cVar1;
                *(char *)(puVar7 + -2) = cVar1;
                *(char *)(puVar7 + 4) = cVar1 + '\x1f';
                *(char *)puVar7 = cVar1 + '\x1f';
              }
              puVar9 = (uint *)(uVar6 * 4 + iRam800774e4);
              *puVar15 = *puVar15 & uStack_30 | *puVar9 & 0xffffff;
              *puVar9 = *puVar9 & uStack_30 | (uint)puVar15 & 0xffffff;
            }
            puVar7 = puVar7 + 10;
            puVar15 = puVar15 + 10;
            puVar8 = puVar8 + 1;
            uVar5 = uVar5 + 1;
            pcVar14 = pcVar14 + 1;
            puVar9 = puVar10 + 1;
            piVar11 = piVar12 + 1;
          } while (uVar5 < 4);
          puVar9 = puVar10 + 2;
          uVar4 = uVar4 + 1;
          piVar11 = piVar12 + 2;
        } while (uVar4 < 4);
      }
      iVar16 = iVar16 + 200;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 8);
    uVar2 = uVar2 + 1;
    iStack_38 = iStack_38 + 0x640;
  } while (uVar2 < 2);
  return;
}


==== FUNCTION 801e34e0 .. 801e358b
// callers: 801e3a24 801e3a38 801e3a4c 801e3a60 801e3a74 801e3a88 801e3a9c 801e3ab0 801e3ac4 801e3ad8 801e3aec 801e3b00 801e3b14 801e3b28 801e3b3c 801e3b50 801e3f74 801e3f88 801e3f9c 801e3fb0 801e3fc4 801e3fd8 801e3fec 801e4000 801e4014 801e4028 801e403c

void FUN_801e34e0(int param_1,int param_2,short *param_3)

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


==== FUNCTION 801e359c .. 801e4483
// callers:

void FUN_801e359c(int param_1)

{
  uint *puVar1;
  uint *puVar2;
  int in_v0;
  int iVar3;
  short sVar4;
  short sVar5;
  undefined2 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  short sVar11;
  int iVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  int iVar15;
  int iVar16;
  undefined4 uVar17;
  uint *puVar18;
  uint uVar19;
  undefined4 uVar20;
  int iStack_190;
  int iStack_18c;
  int iStack_188;
  int iStack_180;
  int iStack_17c;
  undefined4 uStack_178;
  short asStack_170 [4];
  short asStack_168 [4];
  short asStack_160 [4];
  short sStack_158;
  short sStack_156;
  short sStack_150;
  short sStack_14e;
  ushort uStack_148;
  short sStack_146;
  ushort uStack_140;
  short sStack_13e;
  ushort uStack_138;
  short sStack_136;
  ushort uStack_130;
  short sStack_12e;
  short sStack_128;
  short sStack_126;
  short sStack_120;
  short sStack_11e;
  undefined4 uStack_118;
  undefined4 uStack_110;
  uint auStack_108 [2];
  uint auStack_100 [2];
  uint auStack_f8 [2];
  uint auStack_f0 [2];
  uint auStack_e8 [2];
  uint auStack_e0 [2];
  uint auStack_d8 [2];
  uint auStack_d0 [2];
  uint auStack_c8 [2];
  uint auStack_c0 [2];
  uint auStack_b8 [2];
  uint auStack_b0 [2];
  uint auStack_a8 [2];
  uint auStack_a0 [2];
  uint auStack_98 [2];
  uint auStack_90 [2];
  uint auStack_88 [2];
  uint auStack_80 [2];
  uint auStack_78 [2];
  uint auStack_70 [2];
  uint auStack_68 [2];
  uint auStack_60 [2];
  uint auStack_58 [2];
  uint auStack_50 [2];
  uint auStack_48 [2];
  uint auStack_40 [2];
  uint auStack_38 [2];
  undefined1 auStack_30 [4];
  undefined1 auStack_2c [4];
  
  if (param_1 == in_v0) {
    uVar9 = 0;
  }
  else {
    uVar9 = 0x40;
    if (param_1 == 1) {
      uVar9 = 0x20;
    }
  }
  FUN_801e3004(uVar9);
  FUN_801e297c();
  if (cRam801e57bc != '\0') {
    FUN_8004affc(0x800613e8);
    FUN_8004b08c(0x800613e8);
    iVar3 = FUN_8004c45c((int)sRam800613f8,(int)sRam800613f4);
    uVar19 = (int)-(iVar3 + 0x600U & 0xfff) / 2 & 0x1ff;
    iStack_190 = (int)sRam800613f4;
    iStack_188 = (int)sRam800613f8;
    iStack_18c = 0;
    FUN_8004a5bc(&iStack_190,&iStack_190);
    asStack_160[1] = 0x1000;
    asStack_170[1] = 0;
    asStack_168[1] = 0;
    asStack_170[0] = (short)iStack_190 * 4;
    asStack_170[2] = (short)iStack_188 * 4;
    asStack_168[0] = asStack_170[0] + sRam800613e8;
    asStack_168[2] = asStack_170[2] + sRam800613ec;
    asStack_160[0] = asStack_170[0];
    asStack_160[2] = asStack_170[2];
    FUN_8004b4ac(asStack_170,asStack_168,asStack_160,&sStack_158,&sStack_150,&uStack_148,auStack_30,
                 auStack_2c);
    iStack_188 = 0;
    iStack_190 = (int)sStack_150 - (int)sStack_158;
    iStack_18c = (int)sStack_14e - (int)sStack_156;
    FUN_8004a5bc(&iStack_190,&iStack_190);
    uStack_178 = 0;
    iStack_180 = (int)(short)uStack_148 - (int)sStack_158;
    iStack_17c = (int)sStack_146 - (int)sStack_156;
    FUN_8004a5bc(&iStack_180,&iStack_180);
    iVar3 = iStack_180;
    if (iStack_180 < 0) {
      iVar3 = iStack_180 + 0x3f;
    }
    iVar15 = iStack_17c;
    if (iStack_17c < 0) {
      iVar15 = iStack_17c + 0x3f;
    }
    iVar12 = iStack_18c * uVar19;
    sStack_158 = (sStack_158 - (short)(iVar3 >> 6)) + (short)((int)(iStack_190 * uVar19) / 0xa00);
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xfff;
    }
    sStack_156 = (sStack_156 - (short)(iVar15 >> 6)) + (short)(iVar12 >> 0xc);
    sStack_150 = sStack_158 + (short)(iStack_190 / 10);
    iVar3 = iStack_18c;
    if (iStack_18c < 0) {
      iVar3 = iStack_18c + 0xf;
    }
    sStack_14e = sStack_156 + (short)(iVar3 >> 4);
    uStack_148 = sStack_158 + (short)(iStack_180 / 10);
    iVar3 = iStack_17c;
    if (iStack_17c < 0) {
      iVar3 = iStack_17c + 0xf;
    }
    uVar19 = 0xfffffffc;
    sStack_146 = sStack_156 + (short)(iVar3 >> 4);
    uStack_140 = sStack_150 - sStack_158;
    sStack_13e = sStack_14e - sStack_156;
    uStack_138 = sStack_158 - uStack_148;
    sStack_136 = sStack_156 - sStack_146;
    uStack_130 = uStack_148;
    sStack_12e = sStack_146;
    do {
      iVar3 = (uint)uStack_130 + (int)(short)uStack_140 * uVar19;
      sStack_126 = sStack_12e + sStack_13e * (short)uVar19;
      sStack_11e = sStack_126 + sStack_13e;
      iVar16 = iVar3 + (uint)uStack_140;
      sStack_128 = (short)iVar3;
      sStack_120 = (short)iVar16;
      sVar4 = sStack_126 + sStack_136;
      sVar5 = sVar4 + sStack_13e;
      iVar12 = iVar3 + (uint)uStack_138;
      iVar15 = iVar12 + (uint)uStack_140;
      uStack_118 = CONCAT22(sVar4,(short)iVar12);
      sVar11 = (short)iVar15;
      uStack_110 = CONCAT22(sVar5,sVar11);
      if (((((((-1 < iVar3 * 0x10000) || (-1 < iVar16 * 0x10000)) || (-1 < iVar12 * 0x10000)) ||
            (-1 < iVar15 * 0x10000)) &&
           (((-1 < sStack_126 || (-1 < sStack_11e)) || ((-1 < sVar4 || (-1 < sVar5)))))) &&
          (((sStack_128 < 0x200 || (sStack_120 < 0x200)) ||
           (((short)iVar12 < 0x200 || (sVar11 < 0x200)))))) &&
         ((((sStack_126 < 0xf0 || (sStack_11e < 0xf0)) || (sVar4 < 0xf0)) || (sVar5 < 0xf0)))) {
        if ((uVar19 & 1) == 0) {
          FUN_801e34e0(0,0x4a,auStack_108);
          FUN_801e34e0(0x40,0x4a,auStack_100);
          FUN_801e34e0(0x40,0x62,auStack_f8);
          FUN_801e34e0(0x80,0x62,auStack_f0);
          FUN_801e34e0(0x80,0x30,auStack_e8);
          FUN_801e34e0(0xa0,0x30,auStack_e0);
          FUN_801e34e0(0xa0,0x73,auStack_d8);
          FUN_801e34e0(0xd0,0x73,auStack_d0);
          FUN_801e34e0(0xa0,0xffffffcd,auStack_c8);
          FUN_801e34e0(0xd0,0xffffffcd,auStack_c0);
          FUN_801e34e0(0xd0,0x6a,auStack_b8);
          FUN_801e34e0(0x100,0x6a,auStack_b0);
          FUN_801e34e0(0x40,0x100,auStack_a8);
          FUN_801e34e0(0x80,0x100,auStack_a0);
          FUN_801e34e0(0xa0,0x100,auStack_98);
          FUN_801e34e0(0xd0,0x100,auStack_90);
          puVar18 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar18);
          *(undefined1 *)(puVar18 + 1) = 0x80;
          *(undefined1 *)((int)puVar18 + 5) = 0x80;
          *(undefined1 *)((int)puVar18 + 6) = 0x80;
          *(undefined1 *)(puVar18 + 7) = 0;
          *(undefined1 *)(puVar18 + 3) = 0;
          *(undefined1 *)((int)puVar18 + 0x15) = 0;
          *(undefined1 *)((int)puVar18 + 0xd) = 0;
          sVar4 = sRam80058078;
          *(undefined1 *)(puVar18 + 9) = 0x3f;
          *(undefined1 *)(puVar18 + 5) = 0x3f;
          *(undefined1 *)((int)puVar18 + 0x25) = 0xb5;
          *(undefined1 *)((int)puVar18 + 0x1d) = 0xb5;
          *(short *)((int)puVar18 + 0xe) = sVar4;
          uVar6 = uRam8005807a;
          puVar18[2] = auStack_108[0];
          puVar18[4] = auStack_100[0];
          puVar18[6] = uStack_118;
          *(undefined2 *)((int)puVar18 + 0x16) = uVar6;
          puVar18[8] = auStack_a8[0];
          iVar3 = iRam800774e4;
          *puVar18 = *puVar18 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar1 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar18 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar1);
          *(undefined1 *)(puVar1 + 1) = 0x80;
          *(undefined1 *)((int)puVar1 + 5) = 0x80;
          *(undefined1 *)((int)puVar1 + 6) = 0x80;
          *(undefined1 *)(puVar1 + 7) = 0x40;
          *(undefined1 *)(puVar1 + 3) = 0x40;
          *(undefined1 *)((int)puVar1 + 0x15) = 0;
          *(undefined1 *)((int)puVar1 + 0xd) = 0;
          sVar4 = sRam80058078;
          *(undefined1 *)(puVar1 + 9) = 0x7f;
          *(undefined1 *)(puVar1 + 5) = 0x7f;
          *(undefined1 *)((int)puVar1 + 0x25) = 0x9d;
          *(undefined1 *)((int)puVar1 + 0x1d) = 0x9d;
          *(short *)((int)puVar1 + 0xe) = sVar4 + 0x40;
          uVar6 = uRam8005807a;
          puVar1[2] = auStack_f8[0];
          puVar1[4] = auStack_f0[0];
          puVar1[6] = auStack_a8[0];
          *(undefined2 *)((int)puVar1 + 0x16) = uVar6;
          puVar1[8] = auStack_a0[0];
          iVar3 = iRam800774e4;
          *puVar1 = *puVar1 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar18 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar1 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar18);
          *(undefined1 *)(puVar18 + 1) = 0x80;
          *(undefined1 *)((int)puVar18 + 5) = 0x80;
          *(undefined1 *)((int)puVar18 + 6) = 0x80;
          *(undefined1 *)(puVar18 + 7) = 0x80;
          *(undefined1 *)(puVar18 + 3) = 0x80;
          *(undefined1 *)((int)puVar18 + 0x15) = 0;
          *(undefined1 *)((int)puVar18 + 0xd) = 0;
          sVar4 = sRam80058078;
          *(undefined1 *)(puVar18 + 9) = 0x9f;
          *(undefined1 *)(puVar18 + 5) = 0x9f;
          *(undefined1 *)((int)puVar18 + 0x25) = 0xcf;
          *(undefined1 *)((int)puVar18 + 0x1d) = 0xcf;
          *(short *)((int)puVar18 + 0xe) = sVar4 + 0x80;
          uVar6 = uRam8005807a;
          puVar18[2] = auStack_e8[0];
          puVar18[4] = auStack_e0[0];
          puVar18[6] = auStack_a0[0];
          *(undefined2 *)((int)puVar18 + 0x16) = uVar6;
          puVar18[8] = auStack_98[0];
          iVar3 = iRam800774e4;
          *puVar18 = *puVar18 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar1 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar18 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar1);
          *(undefined1 *)(puVar1 + 1) = 0x80;
          *(undefined1 *)((int)puVar1 + 5) = 0x80;
          *(undefined1 *)((int)puVar1 + 6) = 0x80;
          *(undefined1 *)(puVar1 + 7) = 0xa0;
          *(undefined1 *)(puVar1 + 3) = 0xa0;
          *(undefined1 *)((int)puVar1 + 0x15) = 0;
          *(undefined1 *)((int)puVar1 + 0xd) = 0;
          sVar4 = sRam80058078;
          *(undefined1 *)(puVar1 + 9) = 0xcf;
          *(undefined1 *)(puVar1 + 5) = 0xcf;
          *(undefined1 *)((int)puVar1 + 0x25) = 0x8c;
          *(undefined1 *)((int)puVar1 + 0x1d) = 0x8c;
          *(short *)((int)puVar1 + 0xe) = sVar4 + 0xc0;
          uVar6 = uRam8005807a;
          puVar1[2] = auStack_d8[0];
          puVar1[4] = auStack_d0[0];
          puVar1[6] = auStack_98[0];
          *(undefined2 *)((int)puVar1 + 0x16) = uVar6;
          puVar1[8] = auStack_90[0];
          iVar3 = iRam800774e4;
          *puVar1 = *puVar1 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar2 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar1 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar2);
          *(undefined1 *)(puVar2 + 1) = 0x80;
          *(undefined1 *)((int)puVar2 + 5) = 0x80;
          *(undefined1 *)((int)puVar2 + 6) = 0x80;
          *(undefined1 *)(puVar2 + 9) = 0;
          *(undefined1 *)(puVar2 + 7) = 0;
          *(undefined1 *)((int)puVar2 + 0x25) = 0xff;
          *(undefined1 *)((int)puVar2 + 0x15) = 0xff;
          sVar4 = sRam80058078;
          *(undefined1 *)(puVar2 + 5) = 0xa5;
          *(undefined1 *)(puVar2 + 3) = 0xa5;
          *(undefined1 *)((int)puVar2 + 0x1d) = 0xd0;
          *(undefined1 *)((int)puVar2 + 0xd) = 0xd0;
          *(short *)((int)puVar2 + 0xe) = sVar4 + 0x100;
          uVar6 = uRam8005807a;
          puVar2[2] = auStack_c8[0];
          puVar2[4] = auStack_c0[0];
          puVar2[6] = auStack_d8[0];
          *(undefined2 *)((int)puVar2 + 0x16) = uVar6;
          puVar2[8] = auStack_d0[0];
          iVar3 = iRam800774e4;
          *puVar2 = *puVar2 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar18 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar2 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar18);
          *(undefined1 *)(puVar18 + 1) = 0x80;
          *(undefined1 *)((int)puVar18 + 5) = 0x80;
          *(undefined1 *)((int)puVar18 + 6) = 0x80;
          *(undefined1 *)(puVar18 + 7) = 0xd0;
          *(undefined1 *)(puVar18 + 3) = 0xd0;
          *(undefined1 *)((int)puVar18 + 0x15) = 0;
          *(undefined1 *)((int)puVar18 + 0xd) = 0;
          sVar4 = sRam80058078;
          *(undefined1 *)(puVar18 + 9) = 0xff;
          *(undefined1 *)(puVar18 + 5) = 0xff;
          *(undefined1 *)((int)puVar18 + 0x25) = 0x95;
          *(undefined1 *)((int)puVar18 + 0x1d) = 0x95;
          *(short *)((int)puVar18 + 0xe) = sVar4 + 0x140;
          uVar6 = uRam8005807a;
          puVar18[2] = auStack_b8[0];
          puVar18[4] = auStack_b0[0];
          puVar18[6] = auStack_90[0];
        }
        else {
          FUN_801e34e0(0,0x76,auStack_88);
          FUN_801e34e0(0x40,0x76,auStack_80);
          FUN_801e34e0(0x40,0x43,auStack_78);
          FUN_801e34e0(0x80,0x43,auStack_70);
          FUN_801e34e0(0x80,0x61,auStack_68);
          FUN_801e34e0(0xc0,0x61,auStack_60);
          FUN_801e34e0(0xc0,0x48,auStack_58);
          FUN_801e34e0(0x100,0x48,auStack_50);
          FUN_801e34e0(0x40,0x100,auStack_48);
          FUN_801e34e0(0x80,0x100,auStack_40);
          FUN_801e34e0(0xc0,0x100,auStack_38);
          puVar18 = puRam80056d48;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar18);
          *(undefined1 *)(puVar18 + 1) = 0x80;
          *(undefined1 *)((int)puVar18 + 5) = 0x80;
          *(undefined1 *)((int)puVar18 + 6) = 0x80;
          *(undefined1 *)(puVar18 + 7) = 0;
          *(undefined1 *)(puVar18 + 3) = 0;
          *(undefined1 *)((int)puVar18 + 0x15) = 0;
          *(undefined1 *)((int)puVar18 + 0xd) = 0;
          sVar4 = sRam800580a8;
          *(undefined1 *)(puVar18 + 9) = 0x3f;
          *(undefined1 *)(puVar18 + 5) = 0x3f;
          *(undefined1 *)((int)puVar18 + 0x25) = 0x89;
          *(undefined1 *)((int)puVar18 + 0x1d) = 0x89;
          *(short *)((int)puVar18 + 0xe) = sVar4;
          uVar6 = uRam800580aa;
          puVar18[2] = auStack_88[0];
          puVar18[4] = auStack_80[0];
          puVar18[6] = uStack_118;
          *(undefined2 *)((int)puVar18 + 0x16) = uVar6;
          puVar18[8] = auStack_48[0];
          iVar3 = iRam800774e4;
          *puVar18 = *puVar18 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar1 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar18 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar1);
          *(undefined1 *)(puVar1 + 1) = 0x80;
          *(undefined1 *)((int)puVar1 + 5) = 0x80;
          *(undefined1 *)((int)puVar1 + 6) = 0x80;
          *(undefined1 *)(puVar1 + 7) = 0x40;
          *(undefined1 *)(puVar1 + 3) = 0x40;
          *(undefined1 *)((int)puVar1 + 0x15) = 0;
          *(undefined1 *)((int)puVar1 + 0xd) = 0;
          sVar4 = sRam800580a8;
          *(undefined1 *)(puVar1 + 9) = 0x7f;
          *(undefined1 *)(puVar1 + 5) = 0x7f;
          *(undefined1 *)((int)puVar1 + 0x25) = 0xbc;
          *(undefined1 *)((int)puVar1 + 0x1d) = 0xbc;
          *(short *)((int)puVar1 + 0xe) = sVar4 + 0x40;
          uVar6 = uRam800580aa;
          puVar1[2] = auStack_78[0];
          puVar1[4] = auStack_70[0];
          puVar1[6] = auStack_48[0];
          *(undefined2 *)((int)puVar1 + 0x16) = uVar6;
          puVar1[8] = auStack_40[0];
          iVar3 = iRam800774e4;
          *puVar1 = *puVar1 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar2 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar1 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar2);
          *(undefined1 *)(puVar2 + 1) = 0x80;
          *(undefined1 *)((int)puVar2 + 5) = 0x80;
          *(undefined1 *)((int)puVar2 + 6) = 0x80;
          *(undefined1 *)(puVar2 + 7) = 0x80;
          *(undefined1 *)(puVar2 + 3) = 0x80;
          *(undefined1 *)((int)puVar2 + 0x15) = 0;
          *(undefined1 *)((int)puVar2 + 0xd) = 0;
          sVar4 = sRam800580a8;
          *(undefined1 *)(puVar2 + 9) = 0xbf;
          *(undefined1 *)(puVar2 + 5) = 0xbf;
          *(undefined1 *)((int)puVar2 + 0x25) = 0x9e;
          *(undefined1 *)((int)puVar2 + 0x1d) = 0x9e;
          *(short *)((int)puVar2 + 0xe) = sVar4 + 0x80;
          uVar6 = uRam800580aa;
          puVar2[2] = auStack_68[0];
          puVar2[4] = auStack_60[0];
          puVar2[6] = auStack_40[0];
          *(undefined2 *)((int)puVar2 + 0x16) = uVar6;
          puVar2[8] = auStack_38[0];
          iVar3 = iRam800774e4;
          *puVar2 = *puVar2 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
          puVar18 = puRam80056d48;
          *(uint *)(iVar3 + 0x3ffc) =
               *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar2 & 0xffffff;
          puRam80056d48 = puRam80056d48 + 10;
          FUN_8004fb0c(puVar18);
          *(undefined1 *)(puVar18 + 1) = 0x80;
          *(undefined1 *)((int)puVar18 + 5) = 0x80;
          *(undefined1 *)((int)puVar18 + 6) = 0x80;
          *(undefined1 *)(puVar18 + 7) = 0xc0;
          *(undefined1 *)(puVar18 + 3) = 0xc0;
          *(undefined1 *)((int)puVar18 + 0x15) = 0;
          *(undefined1 *)((int)puVar18 + 0xd) = 0;
          sVar4 = sRam800580a8;
          *(undefined1 *)(puVar18 + 9) = 0xff;
          *(undefined1 *)(puVar18 + 5) = 0xff;
          *(undefined1 *)((int)puVar18 + 0x25) = 0xb7;
          *(undefined1 *)((int)puVar18 + 0x1d) = 0xb7;
          *(short *)((int)puVar18 + 0xe) = sVar4 + 0xc0;
          uVar6 = uRam800580aa;
          puVar18[2] = auStack_58[0];
          puVar18[4] = auStack_50[0];
          puVar18[6] = auStack_38[0];
        }
        *(undefined2 *)((int)puVar18 + 0x16) = uVar6;
        puVar18[8] = uStack_110;
        iVar3 = iRam800774e4;
        *puVar18 = *puVar18 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
        *(uint *)(iVar3 + 0x3ffc) =
             *(uint *)(iVar3 + 0x3ffc) & 0xff000000 | (uint)puVar18 & 0xffffff;
      }
      uVar19 = uVar19 + 1;
    } while ((int)uVar19 < 2);
  }
  FUN_801e183c();
  FUN_801e2284();
  puVar7 = (undefined4 *)0x80069220;
  uVar19 = 0;
  if (iRam80069224 == 0) {
    puVar14 = (undefined4 *)0x80069308;
    puVar8 = (undefined4 *)0x800691b0;
    puVar13 = (undefined4 *)0x801e49a4;
    puVar10 = (undefined4 *)0x801e48fc;
    do {
      bRam801e57be = bRam801e57be + 1;
      if ((bRam801e57be & 1) == 0) {
        uVar20 = puVar10[1];
        uVar9 = puVar10[2];
        uVar17 = puVar10[3];
        *puVar8 = *puVar10;
        puVar8[1] = uVar20;
        puVar8[2] = uVar9;
        puVar8[3] = uVar17;
        uVar20 = puVar10[5];
        uVar9 = puVar10[6];
        uVar17 = puVar10[7];
        puVar8[4] = puVar10[4];
        puVar8[5] = uVar20;
        puVar8[6] = uVar9;
        puVar8[7] = uVar17;
      }
      else {
        uVar20 = puVar13[1];
        uVar9 = puVar13[2];
        uVar17 = puVar13[3];
        *puVar8 = *puVar13;
        puVar8[1] = uVar20;
        puVar8[2] = uVar9;
        puVar8[3] = uVar17;
        uVar20 = puVar13[5];
        uVar9 = puVar13[6];
        uVar17 = puVar13[7];
        puVar8[4] = puVar13[4];
        puVar8[5] = uVar20;
        puVar8[6] = uVar9;
        puVar8[7] = uVar17;
      }
      *puVar14 = 0;
      *puVar7 = 4;
      puVar7 = puVar7 + 1;
      puVar14 = puVar14 + 1;
      puVar8 = puVar8 + 8;
      puVar13 = puVar13 + 8;
      uVar19 = uVar19 + 1;
      puVar10 = puVar10 + 8;
    } while (uVar19 < 3);
  }
  FUN_8002a2b8();
  return;
}


==== FUNCTION 801e4484 .. 801e44cf
// callers: 801e44fc 801e450c 801e451c 801e452c

void FUN_801e4484(short *param_1,undefined2 *param_2)

{
  *param_2 = (short)(*param_1 * 3 >> 3);
  param_2[1] = (short)(param_1[1] * 3 >> 3);
  param_2[2] = (short)(param_1[2] * 3 >> 3);
  return;
}


==== FUNCTION 801e44d0 .. 801e4697
// callers: 801e4740

void FUN_801e44d0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  
  FUN_801e4484();
  iVar4 = param_2 + 0x20;
  FUN_801e4484(param_1 + 8,iVar4);
  iVar3 = param_2 + 0xa0;
  FUN_801e4484(param_1 + 0x18,iVar3);
  iVar1 = param_2 + 0xc0;
  FUN_801e4484(param_1 + 0x10,iVar1);
  FUN_8004a86c(param_2,iVar3,0xa00,0x600,param_2 + 0x28);
  FUN_8004a86c(param_2,iVar3,0x800,0x800,param_2 + 0x50);
  FUN_8004a86c(param_2,iVar3,0x600,0xa00,param_2 + 0x78);
  FUN_8004a86c(iVar4,iVar1,0xa00,0x600,param_2 + 0x48);
  FUN_8004a86c(iVar4,iVar1,0x800,0x800,param_2 + 0x70);
  FUN_8004a86c(iVar4,iVar1,0x600,0xa00,param_2 + 0x98);
  uVar7 = 0;
  iVar6 = 0x18;
  iVar5 = 0x10;
  iVar4 = 8;
  iVar3 = 0x20;
  iVar1 = param_2;
  do {
    iVar2 = param_2 + iVar3;
    FUN_8004a86c(iVar1,iVar2,0xc00,0x400,param_2 + iVar4);
    FUN_8004a86c(iVar1,iVar2,0x800,0x800,param_2 + iVar5);
    FUN_8004a86c(iVar1,iVar2,0x400,0xc00,param_2 + iVar6);
    iVar6 = iVar6 + 0x28;
    iVar5 = iVar5 + 0x28;
    iVar4 = iVar4 + 0x28;
    iVar3 = iVar3 + 0x28;
    uVar7 = uVar7 + 5;
    iVar1 = iVar1 + 0x28;
  } while (uVar7 < 0x19);
  return;
}


==== FUNCTION 801e4698 .. 801e48ef
// callers:

int FUN_801e4698(undefined4 param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined2 *puVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  
  FUN_8002aca0(0x801e48f0,0x801e48fc,0x801e495c);
  uRam801e57be = 0;
  iVar3 = FUN_801e2c70(param_1);
  uVar14 = 0;
  iVar12 = 0;
  iVar13 = *(int *)(*(int *)(iRam800979d4 + 0xc) + 0x4dc);
  do {
    uVar11 = 0;
    iVar6 = uVar14 << 2;
    iVar5 = iVar12 + -0x7fe1b5c4;
    iVar8 = -0x7fe1b5c4;
    do {
      iVar8 = iVar8 + 200;
      iVar4 = iVar6 * 8;
      iVar6 = iVar6 + 8;
      uVar11 = uVar11 + 1;
      FUN_801e44d0(*(int *)(iVar13 + 4) + iVar4,iVar5);
      iVar5 = iVar12 + iVar8;
    } while (uVar11 < 8);
    uVar14 = uVar14 + 1;
    iVar12 = iVar12 + 0x640;
  } while (uVar14 < 2);
  uVar11 = 0;
  iVar12 = iVar3 + 0x5000;
  uVar14 = 0;
  iRam801e4a2c = iVar3;
  do {
    do {
      uVar9 = 0;
      cVar1 = (char)uVar14 * -0x80;
      do {
        uVar10 = 0;
        puVar7 = (undefined2 *)(iVar3 + 0xe);
        do {
          FUN_8004fb0c(iVar3);
          *(undefined1 *)(puVar7 + -4) = 0x80;
          *(undefined1 *)((int)puVar7 + -9) = 0x80;
          *(undefined1 *)(puVar7 + -5) = 0x80;
          cVar2 = *(char *)((uVar10 >> 2) + 0x801e4a24) + cVar1;
          *(char *)((int)puVar7 + 7) = cVar2;
          *(char *)((int)puVar7 + -1) = cVar2;
          cVar2 = *(char *)((uVar10 >> 2) + 0x801e4a25) + cVar1 + -1;
          *(char *)((int)puVar7 + 0x17) = cVar2;
          *(char *)((int)puVar7 + 0xf) = cVar2;
          iVar3 = iVar3 + 0x28;
          uVar10 = uVar10 + 1;
          *puVar7 = uRam80057fe8;
          puVar7 = puVar7 + 0x14;
        } while (uVar10 < 0x10);
        uVar9 = uVar9 + 1;
      } while (uVar9 < 8);
      uVar14 = uVar14 + 1;
    } while (uVar14 < 2);
    uVar11 = uVar11 + 1;
    uVar14 = 0;
  } while (uVar11 < 2);
  uVar14 = 0;
  uRam801e57bc = 0;
  uRam801e57bd = 0;
  do {
    uVar11 = 0;
    do {
      uVar9 = 0;
      iVar3 = uVar11 * 0x10;
      do {
        *(undefined1 *)(iVar3 + uVar14 * 0x80 + -0x7fe1a944) = 0;
        uVar9 = uVar9 + 1;
        iVar3 = uVar9 + uVar11 * 0x10;
      } while (uVar9 < 0x10);
      uVar11 = uVar11 + 1;
    } while (uVar11 < 8);
    uVar14 = uVar14 + 1;
  } while (uVar14 < 2);
  FUN_801e17b4();
  FUN_801e1fe0();
  return iVar12;
}


