==== FUNCTION 800379d8 .. 80037cfb
// callers: 8001d5f0 8001f3dc 8002156c 800326d4

void FUN_800379d8(void)

{
  uint uVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  char acStack_60 [48];
  short sStack_30;
  short sStack_2e;
  undefined2 uStack_28;
  undefined2 uStack_26;
  undefined2 uStack_24;
  undefined1 auStack_20 [4];
  int iStack_1c;
  
  uVar7 = 0;
  FUN_8004b1fc(pbRam800979d4[0x60],pbRam800979d4[0x61],pbRam800979d4[0x62]);
  FUN_8004b05c(pbRam800979d4 + 0x40);
  (**(code **)((uint)*pbRam800979d4 * 4 + -0x7ffa9284))();
  uRam800979d0 = uRam80068714;
  FUN_8004affc(0x800613b8);
  FUN_8004b08c(0x800613b8);
  uVar4 = *(uint *)((uint)*pbRam800979d4 * 4 + -0x7ffa92b4);
  if (pbRam800979d4[1] != 0) {
    do {
      acStack_60[uVar7] = '\0';
      iVar2 = uVar7 * 0x20;
      uStack_28 = *(undefined2 *)(iVar2 + *(int *)(pbRam800979d4 + 0x14) + 0x14);
      uStack_26 = *(undefined2 *)(iVar2 + *(int *)(pbRam800979d4 + 0x14) + 0x18);
      uStack_24 = *(undefined2 *)(iVar2 + *(int *)(pbRam800979d4 + 0x14) + 0x1c);
      uVar1 = FUN_8004b47c(&uStack_28,&sStack_30,auStack_20,&iStack_1c);
      if ((uVar1 - 0x60 < 0x1000) && (-1 < iStack_1c)) {
        uVar1 = uVar4 / uVar1;
        if (((int)-uVar1 < (int)sStack_30) && ((int)sStack_30 < (int)(uVar1 + 0x200))) {
          if (((int)-uVar1 < (int)sStack_2e) && ((int)sStack_2e < (int)(uVar1 + 0xf0))) {
            acStack_60[uVar7] = '\x01';
          }
        }
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 < pbRam800979d4[1]);
  }
  if (*pbRam800979d4 == 9) {
    uVar4 = 0;
    pbVar3 = (byte *)0x80056dac;
    do {
      if (acStack_60[*pbVar3] == '\0') {
        acStack_60[pbVar3[1]] = '\0';
      }
      uVar4 = uVar4 + 1;
      pbVar3 = pbVar3 + 2;
    } while (uVar4 < 10);
  }
  if (*pbRam800979d4 == 0xb) {
    iRam800774e4 = iRam800774e4 + 0x90;
  }
  iVar2 = *(int *)(pbRam800979d4 + 0xc);
  iVar8 = 0;
  if (iVar2 != 0) {
    iVar6 = 0;
    iVar5 = 0;
    do {
      if (acStack_60[iVar8] != '\0') {
        pbRam80069368 = pbRam800979d4 + 0x20;
        if (*pbRam800979d4 == 1) {
          FUN_8002ded0(iVar2,*(int *)(pbRam800979d4 + 0x14) + iVar5,
                       *(int *)(pbRam800979d4 + 0x1c) + iVar6);
        }
        else {
          FUN_80016988(iVar2,*(int *)(pbRam800979d4 + 0x14) + iVar5,
                       *(int *)(pbRam800979d4 + 0x1c) + iVar6);
          FUN_8002dc18(iVar2);
        }
      }
      iVar6 = iVar6 + 0x10;
      iVar5 = iVar5 + 0x20;
      iVar2 = *(int *)(iVar2 + 0xec);
      iVar8 = iVar8 + 1;
    } while (iVar2 != 0);
  }
  if (*pbRam800979d4 == 0xb) {
    iRam800774e4 = iRam800774e4 + -0x90;
  }
  return;
}


==== FUNCTION 8001d5f0 .. 8001d7d3
// callers:

void FUN_8001d5f0(void)

{
  int iVar1;
  
  FUN_800379d8();
  switch(uRam80067498) {
  case 0:
  case 1:
    FUN_8002445c(0);
    FUN_8002445c(1);
    if (1 < sRam80068762) {
      FUN_8002300c();
    }
    break;
  case 2:
    FUN_80021648();
    FUN_800207bc(0);
    FUN_800207bc(1);
    FUN_80021784();
    FUN_8002300c();
    if (0x707 < iRam80097a68) {
      uRam8006749c = 2;
      uRam80067498 = 1;
    }
    break;
  case 3:
  case 4:
    FUN_8001fa3c(0);
    FUN_8001fa3c(1);
  }
  if (sRam80068792 != 0 || sRam8006879a != 0) {
    uRam8006749c = 2;
    uRam80067498 = 0;
  }
  if (iRam80097a68 % 0x3c < 0x1e) {
    FUN_8001e940(0);
  }
  else {
    uRam80068400 = 2;
    uRam80068402 = 0;
    iVar1 = FUN_8001efb0(*(undefined4 *)((uint)bRam80061440 * 4 + -0x7ffaaa94));
    sRam800674d4 = 0x100 - (short)(iVar1 >> 1);
    uRam800674d6 = 0x78;
    FUN_8001e994(0,0,*(undefined4 *)((uint)bRam80061440 * 4 + -0x7ffaaa94));
  }
  return;
}


==== FUNCTION 8001f3dc .. 8001f4df
// callers:

void FUN_8001f3dc(void)

{
  FUN_800379d8();
  if (iRam80067498 == 2) {
    FUN_80021648();
    FUN_80021c6c((int)cRam8006872a);
    FUN_800207bc((cRam8006872a + 1) % 2);
    FUN_80021784();
  }
  else {
    if (2 < iRam80067498) {
      if (iRam80067498 < 5) {
        FUN_8001fa3c(0);
        FUN_8001fa3c(1);
        return;
      }
      if (iRam80067498 != 100) {
        return;
      }
      FUN_80025a20();
      return;
    }
    if (iRam80067498 < 0) {
      return;
    }
    FUN_8002445c(0);
    FUN_8002445c(1);
    if (sRam80068762 < 2) goto LAB_8001f498;
  }
  FUN_8002300c();
LAB_8001f498:
  FUN_800212bc();
  FUN_800258e0();
  return;
}


==== FUNCTION 8002156c .. 80021647
// callers:

void FUN_8002156c(void)

{
  FUN_800379d8();
  if (iRam80067498 == 2) {
    FUN_80021648();
    FUN_80021c6c(0);
    FUN_80021c6c(1);
    FUN_80021784();
  }
  else {
    if (2 < iRam80067498) {
      if (4 < iRam80067498) {
        if (iRam80067498 != 100) {
          return;
        }
        FUN_80025a20();
        return;
      }
      FUN_800247f0(0);
      FUN_800247f0(1);
      goto LAB_80021608;
    }
    if (iRam80067498 < 0) {
      return;
    }
    FUN_8002445c(0);
    FUN_8002445c(1);
    if (sRam80068762 < 2) goto LAB_80021608;
  }
  FUN_8002300c();
LAB_80021608:
  FUN_800258e0();
  return;
}


==== FUNCTION 800326d4 .. 800327b3
// callers:

void FUN_800326d4(void)

{
  FUN_800379d8();
  if (iRam80067498 == 2) {
    FUN_80032ebc((int)cRam8006872a);
    FUN_80033664((int)cRam8006872a);
    FUN_80033228((int)cRam8006872a);
    FUN_80032840((int)cRam8006872a);
    FUN_800258e0();
  }
  else if (iRam80067498 < 3) {
    if (-1 < iRam80067498) {
      FUN_8002445c((int)cRam8006872a);
      FUN_80033a90((int)cRam8006872a);
      FUN_800258e0();
    }
  }
  else if (iRam80067498 < 5) {
    FUN_80033fd8((int)cRam8006872a);
  }
  else if (iRam80067498 == 100) {
    FUN_80025a20();
  }
  return;
}


==== FUNCTION 8001cd00 .. 8001d077
// callers:

void FUN_8001cd00(void)

{
  undefined1 uVar1;
  uint *puVar2;
  undefined2 uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined2 *puVar7;
  int unaff_s5;
  int unaff_s7;
  int iVar8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  int in_stack_00000048;
  
  if ((unaff_s7 - 0x60U < 0x1000) && (iVar6 = 0, -1 < in_stack_0000001c)) {
    piVar5 = (int *)0x80061448;
    iVar8 = *(int *)(unaff_s5 + 0x2c) / unaff_s7;
    do {
      iVar4 = FUN_80049eec(iVar6 << 8);
      *piVar5 = ((iVar4 * iVar8 >> 0xc) << 9) / 0x140 + (int)sStack00000010;
      iVar4 = FUN_80049e1c(iVar6 << 8);
      iVar6 = iVar6 + 1;
      piVar5[1] = (iVar4 * iVar8 >> 0xc) + (int)sStack00000012;
      piVar5 = piVar5 + 4;
    } while (iVar6 < 0x10);
    iVar6 = 0;
    puVar7 = (undefined2 *)0x80061448;
    do {
      puVar2 = puRam80056d48;
      puRam80056d48 = puRam80056d48 + 7;
      FUN_8004faac(puVar2);
      FUN_8004fa0c(puVar2,1);
      *(undefined1 *)(puVar2 + 1) = *(undefined1 *)(unaff_s5 + 0x20);
      *(undefined1 *)((int)puVar2 + 5) = *(undefined1 *)(unaff_s5 + 0x24);
      uVar1 = *(undefined1 *)(unaff_s5 + 0x28);
      *(undefined1 *)(puVar2 + 3) = 0;
      *(undefined1 *)((int)puVar2 + 0xd) = 0;
      *(undefined1 *)((int)puVar2 + 0xe) = 0;
      *(undefined1 *)(puVar2 + 5) = 0;
      *(undefined1 *)((int)puVar2 + 0x15) = 0;
      *(undefined1 *)((int)puVar2 + 0x16) = 0;
      *(undefined1 *)((int)puVar2 + 6) = uVar1;
      iVar8 = (iVar6 + 1) * 0x10;
      *(short *)(puVar2 + 2) = sStack00000010;
      *(short *)((int)puVar2 + 10) = sStack00000012;
      *(undefined2 *)(puVar2 + 4) = *puVar7;
      *(undefined2 *)((int)puVar2 + 0x12) = puVar7[2];
      *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(iVar8 + -0x7ff9ebb8);
      *(undefined2 *)((int)puVar2 + 0x1a) = *(undefined2 *)(iVar8 + -0x7ff9ebb4);
      if (iVar6 + 1 == 0x10) {
        *(undefined2 *)(puVar2 + 6) = uRam80061448;
        *(undefined2 *)((int)puVar2 + 0x1a) = uRam8006144c;
      }
      if ((*pcRam800979d4 == '\v') && (*(char *)(in_stack_00000048 + 5) == '\0')) {
        iVar8 = unaff_s7 * 4 + iRam800774e4;
        *puVar2 = *puVar2 & 0xff000000 | *(uint *)(iVar8 + -0x150) & 0xffffff;
        *(uint *)(iVar8 + -0x150) = *(uint *)(iVar8 + -0x150) & 0xff000000 | (uint)puVar2 & 0xffffff
        ;
      }
      else {
        iVar8 = unaff_s7 * 4 + iRam800774e4;
        *puVar2 = *puVar2 & 0xff000000 | *(uint *)(iVar8 + 0x10) & 0xffffff;
        *(uint *)(iVar8 + 0x10) = *(uint *)(iVar8 + 0x10) & 0xff000000 | (uint)puVar2 & 0xffffff;
      }
      puVar2 = puRam80056d48;
      iVar6 = iVar6 + 1;
      puVar7 = puVar7 + 8;
    } while (iVar6 < 0x10);
    puRam80056d48 = puRam80056d48 + 2;
    uVar3 = FUN_8004f96c(0,1,0,0);
    FUN_8004fbec(puVar2,1,1,uVar3);
    if ((*pcRam800979d4 == '\v') && (*(char *)(in_stack_00000048 + 5) == '\0')) {
      iVar6 = unaff_s7 * 4 + iRam800774e4;
      *puVar2 = *puVar2 & 0xff000000 | *(uint *)(iVar6 + -0x150) & 0xffffff;
      *(uint *)(iVar6 + -0x150) = *(uint *)(iVar6 + -0x150) & 0xff000000 | (uint)puVar2 & 0xffffff;
    }
    else {
      iVar6 = unaff_s7 * 4 + iRam800774e4;
      *puVar2 = *puVar2 & 0xff000000 | *(uint *)(iVar6 + 0x10) & 0xffffff;
      *(uint *)(iVar6 + 0x10) = *(uint *)(iVar6 + 0x10) & 0xff000000 | (uint)puVar2 & 0xffffff;
    }
  }
  return;
}


==== FUNCTION 800313c4 .. 80031573
// callers:

void FUN_800313c4(void)

{
  char cVar1;
  int in_v1;
  char *unaff_s3;
  undefined2 unaff_s4;
  int iVar2;
  short sStack00000018;
  short sStack0000001a;
  int in_stack_0000002c;
  
  if ((in_v1 - 0x60U < 0x1000) && (-1 < in_stack_0000002c)) {
    iVar2 = 0x24000 / in_v1;
    if ((-iVar2 < (int)sStack00000018) && ((int)sStack00000018 < iVar2 + 0x200)) {
      if (((-iVar2 < (int)sStack0000001a) && ((int)sStack0000001a < iVar2 + 0xf0)) &&
         (*unaff_s3 != '\0')) {
        FUN_8004b05c(unaff_s3 + 0x4420);
        FUN_8004b1fc(unaff_s3[0x4440],unaff_s3[0x4441],unaff_s3[0x4442]);
        unaff_s3[6] = '\x01';
        FUN_8002dc18(unaff_s3 + 0x14);
        cVar1 = *pcRam800979d4;
        if ((((cVar1 != '\x01') && (cVar1 != '\v')) ||
            ((cVar1 == '\v' && ((unaff_s3[5] != '\0' && (unaff_s3[2] == '\v')))))) &&
           (0 < iRam8006141c)) {
          FUN_8002e268(*(undefined4 *)(*(int *)(unaff_s3 + 0x100) + 0xec),unaff_s3 + 0x14,
                       unaff_s3 + 0x36d2);
        }
      }
    }
  }
  FUN_80016b10(unaff_s3 + 0x2f14,unaff_s3 + 0x32d4);
  if (unaff_s3[1] == '\0') {
    *(undefined2 *)(unaff_s3 + 0x43ea) = unaff_s4;
    unaff_s3[1] = '\x01';
  }
  if ((byte)unaff_s3[3] < 2) {
    (**(code **)((uint)(byte)unaff_s3[2] * 4 + (uint)(byte)unaff_s3[3] * 0x38 + -0x7ffaa6dc))();
  }
  FUN_80019f34();
  return;
}


==== FUNCTION 80035ac8 .. 80035ca3
// callers:

void FUN_80035ac8(void)

{
  short sVar1;
  uint *puVar2;
  char cVar3;
  short sVar4;
  int unaff_s1;
  char unaff_s2;
  short unaff_s3;
  char unaff_s4;
  short unaff_s5;
  ushort unaff_s6;
  ushort unaff_s7;
  int unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  undefined1 in_stack_00000020;
  undefined1 in_stack_00000024;
  undefined1 in_stack_00000028;
  undefined2 in_stack_0000002c;
  char in_stack_00000030;
  char in_stack_00000038;
  int in_stack_00000094;
  int in_stack_00000098;
  
  puVar2 = puRam80056d48;
  if ((unaff_s1 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar2);
    if (in_stack_00000094 != 0) {
      FUN_8004fa0c(puVar2,1);
      unaff_s6 = unaff_s7 | ((short)in_stack_00000094 + -1) * 0x20;
    }
    *(undefined1 *)(puVar2 + 1) = in_stack_00000020;
    *(undefined1 *)((int)puVar2 + 5) = in_stack_00000024;
    *(char *)(puVar2 + 7) = unaff_s2;
    *(char *)(puVar2 + 3) = unaff_s2;
    *(char *)((int)puVar2 + 0x15) = unaff_s4;
    *(char *)((int)puVar2 + 0xd) = unaff_s4;
    *(undefined1 *)((int)puVar2 + 6) = in_stack_00000028;
    *(undefined2 *)((int)puVar2 + 0xe) = in_stack_0000002c;
    cVar3 = in_stack_00000030 + unaff_s2 + -1;
    *(char *)(puVar2 + 9) = cVar3;
    *(char *)(puVar2 + 5) = cVar3;
    *(ushort *)((int)puVar2 + 0x16) = unaff_s6;
    cVar3 = in_stack_00000038 + unaff_s4 + -1;
    *(char *)((int)puVar2 + 0x25) = cVar3;
    *(char *)((int)puVar2 + 0x1d) = cVar3;
    sVar1 = (short)(((unaff_s3 * unaff_s8 * 0x20) / 5) / unaff_s1);
    sVar4 = sStack00000010 - sVar1;
    *(short *)(puVar2 + 6) = sVar4;
    *(short *)(puVar2 + 2) = sVar4;
    sStack00000010 = sStack00000010 + sVar1;
    *(short *)(puVar2 + 8) = sStack00000010;
    *(short *)(puVar2 + 4) = sStack00000010;
    sVar1 = (short)((unaff_s5 * unaff_s8 * 4) / unaff_s1);
    sVar4 = sStack00000012 - sVar1;
    *(short *)((int)puVar2 + 0x12) = sVar4;
    *(short *)((int)puVar2 + 10) = sVar4;
    sStack00000012 = sStack00000012 + sVar1;
    *(short *)((int)puVar2 + 0x22) = sStack00000012;
    *(short *)((int)puVar2 + 0x1a) = sStack00000012;
    in_stack_00000098 = unaff_s1 * 4 + in_stack_00000098;
    *puVar2 = *puVar2 & 0xff000000 | *(uint *)(in_stack_00000098 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000098 + -0x180) =
         *(uint *)(in_stack_00000098 + -0x180) & 0xff000000 | (uint)puVar2 & 0xffffff;
  }
  return;
}


==== FUNCTION 80035d1c .. 80035f0f
// callers:

void FUN_80035d1c(void)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  uint *puVar5;
  char cVar6;
  short sVar7;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  undefined1 unaff_s5;
  undefined1 unaff_s6;
  undefined1 unaff_s7;
  int unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  int in_stack_00000064;
  
  puVar5 = puRam80056d48;
  if ((unaff_s4 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    uVar2 = *(ushort *)(unaff_s3 + 0x10);
    uVar3 = *(ushort *)(unaff_s3 + 0x12);
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar5);
    *(undefined1 *)(puVar5 + 1) = unaff_s5;
    *(undefined1 *)((int)puVar5 + 5) = unaff_s6;
    *(undefined1 *)((int)puVar5 + 6) = unaff_s7;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xe);
    *(undefined1 *)(puVar5 + 7) = uVar1;
    *(undefined1 *)(puVar5 + 3) = uVar1;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xf);
    *(undefined1 *)((int)puVar5 + 0x15) = uVar1;
    *(undefined1 *)((int)puVar5 + 0xd) = uVar1;
    *(undefined2 *)((int)puVar5 + 0xe) = *(undefined2 *)(unaff_s3 + 0x14);
    cVar6 = *(char *)(unaff_s3 + 0xe) + *(char *)(unaff_s3 + 0x10) + -1;
    *(char *)(puVar5 + 9) = cVar6;
    *(char *)(puVar5 + 5) = cVar6;
    cVar6 = *(char *)(unaff_s3 + 0xf) + *(char *)(unaff_s3 + 0x12) + -1;
    *(char *)((int)puVar5 + 0x25) = cVar6;
    *(char *)((int)puVar5 + 0x1d) = cVar6;
    sVar4 = (short)(((int)((uint)uVar2 * unaff_s2 * 0x20) / 5) / unaff_s4);
    sVar7 = sStack00000010 - sVar4;
    *(short *)(puVar5 + 6) = sVar7;
    *(short *)(puVar5 + 2) = sVar7;
    sStack00000010 = sStack00000010 + sVar4;
    *(short *)(puVar5 + 8) = sStack00000010;
    *(short *)(puVar5 + 4) = sStack00000010;
    sVar4 = (short)((int)((uint)uVar3 * unaff_s2 * 4) / unaff_s4);
    sVar7 = sStack00000012 - sVar4;
    *(short *)((int)puVar5 + 0x12) = sVar7;
    *(short *)((int)puVar5 + 10) = sVar7;
    sStack00000012 = sStack00000012 + sVar4;
    *(short *)((int)puVar5 + 0x22) = sStack00000012;
    *(short *)((int)puVar5 + 0x1a) = sStack00000012;
    if (unaff_s8 == 0) {
      *(undefined2 *)((int)puVar5 + 0x16) = *(undefined2 *)(unaff_s3 + 0x16);
    }
    else {
      FUN_8004fa0c(puVar5,1);
      *(ushort *)((int)puVar5 + 0x16) = *(ushort *)(unaff_s3 + 0x16) | ((short)unaff_s8 + -1) * 0x20
      ;
    }
    in_stack_00000064 = unaff_s4 * 4 + in_stack_00000064;
    *puVar5 = *puVar5 & 0xff000000 | *(uint *)(in_stack_00000064 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000064 + -0x180) =
         *(uint *)(in_stack_00000064 + -0x180) & 0xff000000 | (uint)puVar5 & 0xffffff;
  }
  return;
}


==== FUNCTION 80035f8c .. 80036167
// callers:

void FUN_80035f8c(void)

{
  short sVar1;
  uint *puVar2;
  char cVar3;
  short sVar4;
  short unaff_s0;
  int unaff_s1;
  char unaff_s2;
  char unaff_s3;
  short unaff_s4;
  int unaff_s6;
  ushort unaff_s7;
  ushort unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  undefined1 in_stack_00000020;
  undefined1 in_stack_00000024;
  undefined1 in_stack_00000028;
  undefined2 in_stack_0000002c;
  char in_stack_00000030;
  char in_stack_00000038;
  int in_stack_00000094;
  int in_stack_00000098;
  
  puVar2 = puRam80056d48;
  if ((unaff_s1 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar2);
    if (in_stack_00000094 != 0) {
      FUN_8004fa0c(puVar2,1);
      unaff_s8 = unaff_s7 | ((short)in_stack_00000094 + -1) * 0x20;
    }
    *(undefined1 *)(puVar2 + 1) = in_stack_00000020;
    *(undefined1 *)((int)puVar2 + 5) = in_stack_00000024;
    *(char *)(puVar2 + 7) = unaff_s2;
    *(char *)(puVar2 + 3) = unaff_s2;
    *(char *)((int)puVar2 + 0x15) = unaff_s3;
    *(char *)((int)puVar2 + 0xd) = unaff_s3;
    *(undefined1 *)((int)puVar2 + 6) = in_stack_00000028;
    *(undefined2 *)((int)puVar2 + 0xe) = in_stack_0000002c;
    cVar3 = in_stack_00000030 + unaff_s2 + -1;
    *(char *)(puVar2 + 9) = cVar3;
    *(char *)(puVar2 + 5) = cVar3;
    *(ushort *)((int)puVar2 + 0x16) = unaff_s8;
    cVar3 = in_stack_00000038 + unaff_s3 + -1;
    *(char *)((int)puVar2 + 0x25) = cVar3;
    *(char *)((int)puVar2 + 0x1d) = cVar3;
    sVar1 = (short)(((unaff_s0 * unaff_s6 * 0x20) / 5) / unaff_s1);
    sVar4 = sStack00000010 - sVar1;
    *(short *)(puVar2 + 6) = sVar4;
    *(short *)(puVar2 + 2) = sVar4;
    sStack00000010 = sStack00000010 + sVar1;
    *(short *)(puVar2 + 8) = sStack00000010;
    *(short *)(puVar2 + 4) = sStack00000010;
    sVar1 = (short)((unaff_s4 * unaff_s6 * 4) / unaff_s1);
    sVar4 = sStack00000012 - sVar1;
    *(short *)((int)puVar2 + 0x12) = sVar4;
    *(short *)((int)puVar2 + 10) = sVar4;
    sStack00000012 = sStack00000012 + sVar1;
    *(short *)((int)puVar2 + 0x22) = sStack00000012;
    *(short *)((int)puVar2 + 0x1a) = sStack00000012;
    in_stack_00000098 = unaff_s1 * 4 + in_stack_00000098;
    *puVar2 = *puVar2 & 0xff000000 | *(uint *)(in_stack_00000098 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000098 + -0x180) =
         *(uint *)(in_stack_00000098 + -0x180) & 0xff000000 | (uint)puVar2 & 0xffffff;
  }
  return;
}


==== FUNCTION 800361e4 .. 800363bf
// callers:

void FUN_800361e4(void)

{
  short sVar1;
  uint *puVar2;
  char cVar3;
  short sVar4;
  short unaff_s0;
  int unaff_s1;
  char unaff_s2;
  char unaff_s3;
  short unaff_s4;
  int unaff_s6;
  ushort unaff_s7;
  ushort unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  undefined1 in_stack_00000020;
  undefined1 in_stack_00000024;
  undefined1 in_stack_00000028;
  undefined2 in_stack_0000002c;
  char in_stack_00000030;
  char in_stack_00000038;
  int in_stack_00000094;
  int in_stack_00000098;
  
  puVar2 = puRam80056d48;
  if ((unaff_s1 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar2);
    if (in_stack_00000094 != 0) {
      FUN_8004fa0c(puVar2,1);
      unaff_s8 = unaff_s7 | ((short)in_stack_00000094 + -1) * 0x20;
    }
    *(undefined1 *)(puVar2 + 1) = in_stack_00000020;
    *(undefined1 *)((int)puVar2 + 5) = in_stack_00000024;
    *(char *)(puVar2 + 9) = unaff_s2;
    *(char *)(puVar2 + 5) = unaff_s2;
    *(char *)((int)puVar2 + 0x15) = unaff_s3;
    *(char *)((int)puVar2 + 0xd) = unaff_s3;
    *(undefined1 *)((int)puVar2 + 6) = in_stack_00000028;
    *(undefined2 *)((int)puVar2 + 0xe) = in_stack_0000002c;
    cVar3 = in_stack_00000030 + unaff_s2 + -1;
    *(char *)(puVar2 + 7) = cVar3;
    *(char *)(puVar2 + 3) = cVar3;
    *(ushort *)((int)puVar2 + 0x16) = unaff_s8;
    cVar3 = in_stack_00000038 + unaff_s3 + -1;
    *(char *)((int)puVar2 + 0x25) = cVar3;
    *(char *)((int)puVar2 + 0x1d) = cVar3;
    sVar1 = (short)(((unaff_s0 * unaff_s6 * 0x20) / 5) / unaff_s1);
    sVar4 = sStack00000010 - sVar1;
    *(short *)(puVar2 + 6) = sVar4;
    *(short *)(puVar2 + 2) = sVar4;
    sStack00000010 = sStack00000010 + sVar1;
    *(short *)(puVar2 + 8) = sStack00000010;
    *(short *)(puVar2 + 4) = sStack00000010;
    sVar1 = (short)((unaff_s4 * unaff_s6 * 4) / unaff_s1);
    sVar4 = sStack00000012 - sVar1;
    *(short *)((int)puVar2 + 0x12) = sVar4;
    *(short *)((int)puVar2 + 10) = sVar4;
    sStack00000012 = sStack00000012 + sVar1;
    *(short *)((int)puVar2 + 0x22) = sStack00000012;
    *(short *)((int)puVar2 + 0x1a) = sStack00000012;
    in_stack_00000098 = unaff_s1 * 4 + in_stack_00000098;
    *puVar2 = *puVar2 & 0xff000000 | *(uint *)(in_stack_00000098 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000098 + -0x180) =
         *(uint *)(in_stack_00000098 + -0x180) & 0xff000000 | (uint)puVar2 & 0xffffff;
  }
  return;
}


==== FUNCTION 8003641c .. 8003660f
// callers:

void FUN_8003641c(void)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  uint *puVar5;
  char cVar6;
  short sVar7;
  int unaff_s1;
  int unaff_s3;
  int unaff_s4;
  undefined1 unaff_s5;
  undefined1 unaff_s6;
  undefined1 unaff_s7;
  int unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  int in_stack_00000064;
  
  puVar5 = puRam80056d48;
  if ((unaff_s4 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    uVar2 = *(ushort *)(unaff_s3 + 0x10);
    uVar3 = *(ushort *)(unaff_s3 + 0x12);
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar5);
    *(undefined1 *)(puVar5 + 1) = unaff_s5;
    *(undefined1 *)((int)puVar5 + 5) = unaff_s6;
    *(undefined1 *)((int)puVar5 + 6) = unaff_s7;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xe);
    *(undefined1 *)(puVar5 + 7) = uVar1;
    *(undefined1 *)(puVar5 + 3) = uVar1;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xf);
    *(undefined1 *)((int)puVar5 + 0x15) = uVar1;
    *(undefined1 *)((int)puVar5 + 0xd) = uVar1;
    *(undefined2 *)((int)puVar5 + 0xe) = *(undefined2 *)(unaff_s3 + 0x14);
    cVar6 = *(char *)(unaff_s3 + 0xe) + *(char *)(unaff_s3 + 0x10) + -1;
    *(char *)(puVar5 + 9) = cVar6;
    *(char *)(puVar5 + 5) = cVar6;
    cVar6 = *(char *)(unaff_s3 + 0xf) + *(char *)(unaff_s3 + 0x12) + -1;
    *(char *)((int)puVar5 + 0x25) = cVar6;
    *(char *)((int)puVar5 + 0x1d) = cVar6;
    sVar4 = (short)(((int)((uint)uVar2 * unaff_s1 * 0x20) / 5) / unaff_s4);
    sVar7 = sStack00000010 - sVar4;
    *(short *)(puVar5 + 6) = sVar7;
    *(short *)(puVar5 + 2) = sVar7;
    sStack00000010 = sStack00000010 + sVar4;
    *(short *)(puVar5 + 8) = sStack00000010;
    *(short *)(puVar5 + 4) = sStack00000010;
    sVar4 = (short)((int)((uint)uVar3 * unaff_s1 * 4) / unaff_s4);
    sVar7 = sStack00000012 - sVar4;
    *(short *)((int)puVar5 + 0x12) = sVar7;
    *(short *)((int)puVar5 + 10) = sVar7;
    sStack00000012 = sStack00000012 + sVar4;
    *(short *)((int)puVar5 + 0x22) = sStack00000012;
    *(short *)((int)puVar5 + 0x1a) = sStack00000012;
    if (unaff_s8 == 0) {
      *(undefined2 *)((int)puVar5 + 0x16) = *(undefined2 *)(unaff_s3 + 0x16);
    }
    else {
      FUN_8004fa0c(puVar5,1);
      *(ushort *)((int)puVar5 + 0x16) = *(ushort *)(unaff_s3 + 0x16) | ((short)unaff_s8 + -1) * 0x20
      ;
    }
    in_stack_00000064 = unaff_s4 * 4 + in_stack_00000064;
    *puVar5 = *puVar5 & 0xff000000 | *(uint *)(in_stack_00000064 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000064 + -0x180) =
         *(uint *)(in_stack_00000064 + -0x180) & 0xff000000 | (uint)puVar5 & 0xffffff;
  }
  return;
}


==== FUNCTION 800366a8 .. 8003687f
// callers:

void FUN_800366a8(void)

{
  uint *puVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  int unaff_s1;
  char unaff_s2;
  short unaff_s3;
  char unaff_s4;
  short unaff_s5;
  ushort unaff_s6;
  ushort unaff_s7;
  int unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  undefined1 in_stack_00000020;
  undefined1 in_stack_00000024;
  undefined1 in_stack_00000028;
  undefined2 in_stack_0000002c;
  char in_stack_00000030;
  char in_stack_00000038;
  int in_stack_00000094;
  int in_stack_00000098;
  
  puVar1 = puRam80056d48;
  if ((unaff_s1 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar1);
    if (in_stack_00000094 != 0) {
      FUN_8004fa0c(puVar1,1);
      unaff_s6 = unaff_s7 | ((short)in_stack_00000094 + -1) * 0x20;
    }
    *(undefined1 *)(puVar1 + 1) = in_stack_00000020;
    *(undefined1 *)((int)puVar1 + 5) = in_stack_00000024;
    *(char *)(puVar1 + 7) = unaff_s2;
    *(char *)(puVar1 + 3) = unaff_s2;
    *(char *)((int)puVar1 + 0x15) = unaff_s4;
    *(char *)((int)puVar1 + 0xd) = unaff_s4;
    *(undefined1 *)((int)puVar1 + 6) = in_stack_00000028;
    *(undefined2 *)((int)puVar1 + 0xe) = in_stack_0000002c;
    cVar2 = in_stack_00000030 + unaff_s2 + -1;
    *(char *)(puVar1 + 9) = cVar2;
    *(char *)(puVar1 + 5) = cVar2;
    *(ushort *)((int)puVar1 + 0x16) = unaff_s6;
    cVar2 = in_stack_00000038 + unaff_s4 + -1;
    *(char *)((int)puVar1 + 0x25) = cVar2;
    *(char *)((int)puVar1 + 0x1d) = cVar2;
    sVar4 = (short)(((unaff_s3 * unaff_s8 * 0x20) / 5) / unaff_s1);
    sVar3 = sStack00000010 - sVar4;
    *(short *)(puVar1 + 6) = sVar3;
    *(short *)(puVar1 + 2) = sVar3;
    sStack00000010 = sStack00000010 + sVar4;
    *(short *)(puVar1 + 8) = sStack00000010;
    *(short *)(puVar1 + 4) = sStack00000010;
    sVar4 = sStack00000012 + (short)((unaff_s5 * unaff_s8 * 4) / unaff_s1) * -2;
    *(short *)((int)puVar1 + 0x12) = sVar4;
    *(short *)((int)puVar1 + 10) = sVar4;
    *(short *)((int)puVar1 + 0x22) = sStack00000012;
    *(short *)((int)puVar1 + 0x1a) = sStack00000012;
    in_stack_00000098 = unaff_s1 * 4 + in_stack_00000098;
    *puVar1 = *puVar1 & 0xff000000 | *(uint *)(in_stack_00000098 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000098 + -0x180) =
         *(uint *)(in_stack_00000098 + -0x180) & 0xff000000 | (uint)puVar1 & 0xffffff;
  }
  return;
}


==== FUNCTION 800368f8 .. 80036ae7
// callers:

void FUN_800368f8(void)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  uint *puVar4;
  char cVar5;
  short sVar6;
  short sVar7;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  undefined1 unaff_s5;
  undefined1 unaff_s6;
  undefined1 unaff_s7;
  int unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  int in_stack_00000064;
  
  puVar4 = puRam80056d48;
  if ((unaff_s4 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    uVar2 = *(ushort *)(unaff_s3 + 0x10);
    uVar3 = *(ushort *)(unaff_s3 + 0x12);
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar4);
    *(undefined1 *)(puVar4 + 1) = unaff_s5;
    *(undefined1 *)((int)puVar4 + 5) = unaff_s6;
    *(undefined1 *)((int)puVar4 + 6) = unaff_s7;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xe);
    *(undefined1 *)(puVar4 + 7) = uVar1;
    *(undefined1 *)(puVar4 + 3) = uVar1;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xf);
    *(undefined1 *)((int)puVar4 + 0x15) = uVar1;
    *(undefined1 *)((int)puVar4 + 0xd) = uVar1;
    *(undefined2 *)((int)puVar4 + 0xe) = *(undefined2 *)(unaff_s3 + 0x14);
    cVar5 = *(char *)(unaff_s3 + 0xe) + *(char *)(unaff_s3 + 0x10) + -1;
    *(char *)(puVar4 + 9) = cVar5;
    *(char *)(puVar4 + 5) = cVar5;
    cVar5 = *(char *)(unaff_s3 + 0xf) + *(char *)(unaff_s3 + 0x12) + -1;
    *(char *)((int)puVar4 + 0x25) = cVar5;
    *(char *)((int)puVar4 + 0x1d) = cVar5;
    sVar7 = (short)(((int)((uint)uVar2 * unaff_s2 * 0x20) / 5) / unaff_s4);
    sVar6 = sStack00000010 - sVar7;
    *(short *)(puVar4 + 6) = sVar6;
    *(short *)(puVar4 + 2) = sVar6;
    sStack00000010 = sStack00000010 + sVar7;
    *(short *)(puVar4 + 8) = sStack00000010;
    *(short *)(puVar4 + 4) = sStack00000010;
    sVar7 = sStack00000012 + (short)((int)((uint)uVar3 * unaff_s2 * 4) / unaff_s4) * -2;
    *(short *)((int)puVar4 + 0x12) = sVar7;
    *(short *)((int)puVar4 + 10) = sVar7;
    *(short *)((int)puVar4 + 0x22) = sStack00000012;
    *(short *)((int)puVar4 + 0x1a) = sStack00000012;
    if (unaff_s8 == 0) {
      *(undefined2 *)((int)puVar4 + 0x16) = *(undefined2 *)(unaff_s3 + 0x16);
    }
    else {
      FUN_8004fa0c(puVar4,1);
      *(ushort *)((int)puVar4 + 0x16) = *(ushort *)(unaff_s3 + 0x16) | ((short)unaff_s8 + -1) * 0x20
      ;
    }
    in_stack_00000064 = unaff_s4 * 4 + in_stack_00000064;
    *puVar4 = *puVar4 & 0xff000000 | *(uint *)(in_stack_00000064 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000064 + -0x180) =
         *(uint *)(in_stack_00000064 + -0x180) & 0xff000000 | (uint)puVar4 & 0xffffff;
  }
  return;
}


==== FUNCTION 80036b8c .. 80036e8b
// callers:

void FUN_80036b8c(void)

{
  int iVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  uint *puVar7;
  char cVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int unaff_s1;
  short unaff_s2;
  uint unaff_s3;
  short unaff_s4;
  char unaff_s5;
  char unaff_s6;
  int unaff_s7;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  undefined1 in_stack_00000020;
  undefined1 in_stack_00000024;
  undefined1 in_stack_00000028;
  undefined2 in_stack_0000002c;
  char in_stack_00000030;
  char in_stack_00000038;
  ushort in_stack_00000040;
  ushort in_stack_00000048;
  int in_stack_000000a8;
  int in_stack_000000ac;
  
  puVar7 = puRam80056d48;
  if ((unaff_s1 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    iVar10 = (int)*(short *)(((unaff_s3 & 0xfff) + 0x400) * 2 + -0x7ffae48c);
    iVar9 = (int)unaff_s2;
    iVar11 = (int)*(short *)((unaff_s3 & 0xfff) * 2 + -0x7ffae48c);
    iVar1 = iVar11 * unaff_s4;
    iVar2 = iVar10 * unaff_s4;
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar7);
    if (in_stack_000000a8 != 0) {
      FUN_8004fa0c(puVar7,1);
      in_stack_00000040 = in_stack_00000048 | ((short)in_stack_000000a8 + -1) * 0x20;
    }
    *(undefined1 *)(puVar7 + 1) = in_stack_00000020;
    *(undefined1 *)((int)puVar7 + 5) = in_stack_00000024;
    *(char *)(puVar7 + 7) = unaff_s5;
    *(char *)(puVar7 + 3) = unaff_s5;
    *(char *)((int)puVar7 + 0x15) = unaff_s6;
    *(char *)((int)puVar7 + 0xd) = unaff_s6;
    *(undefined1 *)((int)puVar7 + 6) = in_stack_00000028;
    *(undefined2 *)((int)puVar7 + 0xe) = in_stack_0000002c;
    cVar8 = in_stack_00000030 + unaff_s5 + -1;
    *(char *)(puVar7 + 9) = cVar8;
    *(char *)(puVar7 + 5) = cVar8;
    *(ushort *)((int)puVar7 + 0x16) = in_stack_00000040;
    cVar8 = in_stack_00000038 + unaff_s6 + -1;
    *(char *)((int)puVar7 + 0x25) = cVar8;
    *(char *)((int)puVar7 + 0x1d) = cVar8;
    sVar3 = (short)(((((iVar10 * iVar9 - iVar1) * unaff_s7 >> 0xc) << 5) / 5) / unaff_s1);
    *(short *)(puVar7 + 2) = sStack00000010 - sVar3;
    sVar4 = (short)((((iVar11 * iVar9 + iVar2) * unaff_s7 >> 0xc) << 2) / unaff_s1);
    *(short *)((int)puVar7 + 10) = sStack00000012 - sVar4;
    sVar5 = (short)(((((iVar10 * -iVar9 - iVar1) * unaff_s7 >> 0xc) << 5) / 5) / unaff_s1);
    *(short *)(puVar7 + 4) = sStack00000010 - sVar5;
    sVar6 = (short)((((iVar11 * -iVar9 + iVar2) * unaff_s7 >> 0xc) << 2) / unaff_s1);
    *(short *)((int)puVar7 + 0x12) = sStack00000012 - sVar6;
    *(short *)(puVar7 + 6) = sStack00000010 + sVar5;
    *(short *)((int)puVar7 + 0x1a) = sStack00000012 + sVar6;
    *(short *)(puVar7 + 8) = sStack00000010 + sVar3;
    *(short *)((int)puVar7 + 0x22) = sStack00000012 + sVar4;
    in_stack_000000ac = unaff_s1 * 4 + in_stack_000000ac;
    *puVar7 = *puVar7 & 0xff000000 | *(uint *)(in_stack_000000ac + -0x180) & 0xffffff;
    *(uint *)(in_stack_000000ac + -0x180) =
         *(uint *)(in_stack_000000ac + -0x180) & 0xff000000 | (uint)puVar7 & 0xffffff;
  }
  return;
}


==== FUNCTION 80036f04 .. 8003721f
// callers:

void FUN_80036f04(void)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  uint *puVar8;
  char cVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  uint unaff_s2;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  undefined1 unaff_s7;
  undefined1 unaff_s8;
  short sStack00000010;
  short sStack00000012;
  int in_stack_0000001c;
  undefined1 in_stack_00000020;
  int in_stack_0000006c;
  int in_stack_00000070;
  
  puVar8 = puRam80056d48;
  if ((unaff_s5 - 0x60U < 0x1000) && (-1 < in_stack_0000001c)) {
    iVar11 = (int)*(short *)(((unaff_s2 & 0xfff) + 0x400) * 2 + -0x7ffae48c);
    uVar10 = (uint)*(ushort *)(unaff_s6 + 0x10);
    iVar12 = (int)*(short *)((unaff_s2 & 0xfff) * 2 + -0x7ffae48c);
    iVar2 = iVar12 * (uint)*(ushort *)(unaff_s6 + 0x12);
    iVar3 = iVar11 * (uint)*(ushort *)(unaff_s6 + 0x12);
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar8);
    *(undefined1 *)(puVar8 + 1) = unaff_s7;
    *(undefined1 *)((int)puVar8 + 5) = unaff_s8;
    *(undefined1 *)((int)puVar8 + 6) = in_stack_00000020;
    uVar1 = *(undefined1 *)(unaff_s6 + 0xe);
    *(undefined1 *)(puVar8 + 7) = uVar1;
    *(undefined1 *)(puVar8 + 3) = uVar1;
    uVar1 = *(undefined1 *)(unaff_s6 + 0xf);
    *(undefined1 *)((int)puVar8 + 0x15) = uVar1;
    *(undefined1 *)((int)puVar8 + 0xd) = uVar1;
    *(undefined2 *)((int)puVar8 + 0xe) = *(undefined2 *)(unaff_s6 + 0x14);
    cVar9 = *(char *)(unaff_s6 + 0xe) + *(char *)(unaff_s6 + 0x10) + -1;
    *(char *)(puVar8 + 9) = cVar9;
    *(char *)(puVar8 + 5) = cVar9;
    cVar9 = *(char *)(unaff_s6 + 0xf) + *(char *)(unaff_s6 + 0x12) + -1;
    *(char *)((int)puVar8 + 0x25) = cVar9;
    *(char *)((int)puVar8 + 0x1d) = cVar9;
    sVar4 = (short)(((((int)((iVar11 * uVar10 - iVar2) * unaff_s4) >> 0xc) << 5) / 5) / unaff_s5);
    *(short *)(puVar8 + 2) = sStack00000010 - sVar4;
    sVar5 = (short)((((int)((iVar12 * uVar10 + iVar3) * unaff_s4) >> 0xc) << 2) / unaff_s5);
    *(short *)((int)puVar8 + 10) = sStack00000012 - sVar5;
    sVar6 = (short)(((((int)((iVar11 * -uVar10 - iVar2) * unaff_s4) >> 0xc) << 5) / 5) / unaff_s5);
    *(short *)(puVar8 + 4) = sStack00000010 - sVar6;
    sVar7 = (short)((((int)((iVar12 * -uVar10 + iVar3) * unaff_s4) >> 0xc) << 2) / unaff_s5);
    *(short *)((int)puVar8 + 0x12) = sStack00000012 - sVar7;
    *(short *)(puVar8 + 6) = sStack00000010 + sVar6;
    *(short *)((int)puVar8 + 0x1a) = sStack00000012 + sVar7;
    *(short *)(puVar8 + 8) = sStack00000010 + sVar4;
    *(short *)((int)puVar8 + 0x22) = sStack00000012 + sVar5;
    if (in_stack_0000006c == 0) {
      *(undefined2 *)((int)puVar8 + 0x16) = *(undefined2 *)(unaff_s6 + 0x16);
    }
    else {
      FUN_8004fa0c(puVar8,1);
      *(ushort *)((int)puVar8 + 0x16) =
           *(ushort *)(unaff_s6 + 0x16) | ((short)in_stack_0000006c + -1) * 0x20;
    }
    in_stack_00000070 = unaff_s5 * 4 + in_stack_00000070;
    *puVar8 = *puVar8 & 0xff000000 | *(uint *)(in_stack_00000070 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000070 + -0x180) =
         *(uint *)(in_stack_00000070 + -0x180) & 0xff000000 | (uint)puVar8 & 0xffffff;
  }
  return;
}


==== FUNCTION 800372d4 .. 8003747b
// callers:

void FUN_800372d4(void)

{
  short sVar1;
  uint *puVar2;
  char cVar3;
  int unaff_s2;
  char unaff_s3;
  char unaff_s4;
  short unaff_s5;
  ushort unaff_s6;
  ushort unaff_s7;
  char unaff_s8;
  short sStack00000020;
  undefined2 uStack00000022;
  short sStack00000028;
  undefined2 uStack0000002a;
  int in_stack_00000034;
  undefined1 in_stack_00000038;
  undefined1 in_stack_0000003c;
  undefined1 in_stack_00000040;
  undefined2 in_stack_00000044;
  char in_stack_00000048;
  int in_stack_000000a4;
  int in_stack_000000a8;
  int in_stack_000000ac;
  
  puVar2 = puRam80056d48;
  if ((unaff_s2 - 0x60U < 0x1000) && (-1 < in_stack_00000034)) {
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar2);
    if (in_stack_000000a8 != 0) {
      FUN_8004fa0c(puVar2,1);
      unaff_s6 = unaff_s7 | ((short)in_stack_000000a8 + -1) * 0x20;
    }
    cVar3 = unaff_s8 + unaff_s3 + -1;
    *(undefined1 *)(puVar2 + 1) = in_stack_00000038;
    *(undefined1 *)((int)puVar2 + 5) = in_stack_0000003c;
    *(char *)(puVar2 + 7) = unaff_s3;
    *(char *)(puVar2 + 3) = unaff_s3;
    *(char *)((int)puVar2 + 0x15) = unaff_s4;
    *(char *)((int)puVar2 + 0xd) = unaff_s4;
    *(undefined1 *)((int)puVar2 + 6) = in_stack_00000040;
    *(char *)(puVar2 + 9) = cVar3;
    *(char *)(puVar2 + 5) = cVar3;
    *(ushort *)((int)puVar2 + 0x16) = unaff_s6;
    *(undefined2 *)((int)puVar2 + 0xe) = in_stack_00000044;
    cVar3 = in_stack_00000048 + unaff_s4 + -1;
    *(char *)((int)puVar2 + 0x25) = cVar3;
    *(char *)((int)puVar2 + 0x1d) = cVar3;
    sVar1 = (short)((unaff_s5 * in_stack_000000a4 * 4) / unaff_s2);
    *(short *)(puVar2 + 2) = sStack00000020 - sVar1;
    *(undefined2 *)((int)puVar2 + 0x12) = uStack00000022;
    *(undefined2 *)((int)puVar2 + 10) = uStack00000022;
    *(short *)(puVar2 + 4) = sStack00000020 + sVar1;
    *(short *)(puVar2 + 6) = sStack00000028 - sVar1;
    *(undefined2 *)((int)puVar2 + 0x22) = uStack0000002a;
    *(undefined2 *)((int)puVar2 + 0x1a) = uStack0000002a;
    *(short *)(puVar2 + 8) = sStack00000028 + sVar1;
    in_stack_000000ac = unaff_s2 * 4 + in_stack_000000ac;
    *puVar2 = *puVar2 & 0xff000000 | *(uint *)(in_stack_000000ac + -0x180) & 0xffffff;
    *(uint *)(in_stack_000000ac + -0x180) =
         *(uint *)(in_stack_000000ac + -0x180) & 0xff000000 | (uint)puVar2 & 0xffffff;
  }
  return;
}


==== FUNCTION 8003750c .. 800376d7
// callers:

void FUN_8003750c(void)

{
  undefined1 uVar1;
  ushort uVar2;
  short sVar3;
  uint *puVar4;
  char cVar5;
  int unaff_s2;
  int unaff_s3;
  undefined1 unaff_s4;
  undefined1 unaff_s5;
  undefined1 unaff_s6;
  int unaff_s7;
  short sStack00000020;
  undefined2 uStack00000022;
  short sStack00000028;
  undefined2 uStack0000002a;
  int in_stack_00000034;
  int in_stack_00000078;
  int in_stack_00000080;
  
  puVar4 = puRam80056d48;
  if ((unaff_s2 - 0x60U < 0x1000) && (-1 < in_stack_00000034)) {
    uVar2 = *(ushort *)(unaff_s3 + 0x10);
    puRam80056d48 = puRam80056d48 + 10;
    FUN_8004fb0c(puVar4);
    *(undefined1 *)(puVar4 + 1) = unaff_s4;
    *(undefined1 *)((int)puVar4 + 5) = unaff_s5;
    *(undefined1 *)((int)puVar4 + 6) = unaff_s6;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xe);
    *(undefined1 *)(puVar4 + 7) = uVar1;
    *(undefined1 *)(puVar4 + 3) = uVar1;
    uVar1 = *(undefined1 *)(unaff_s3 + 0xf);
    *(undefined1 *)((int)puVar4 + 0x15) = uVar1;
    *(undefined1 *)((int)puVar4 + 0xd) = uVar1;
    *(undefined2 *)((int)puVar4 + 0xe) = *(undefined2 *)(unaff_s3 + 0x14);
    cVar5 = *(char *)(unaff_s3 + 0xe) + *(char *)(unaff_s3 + 0x10) + -1;
    *(char *)(puVar4 + 9) = cVar5;
    *(char *)(puVar4 + 5) = cVar5;
    cVar5 = *(char *)(unaff_s3 + 0xf) + *(char *)(unaff_s3 + 0x12) + -1;
    *(char *)((int)puVar4 + 0x25) = cVar5;
    *(char *)((int)puVar4 + 0x1d) = cVar5;
    sVar3 = (short)((int)((uint)uVar2 * in_stack_00000078 * 4) / unaff_s2);
    *(short *)(puVar4 + 2) = sStack00000020 - sVar3;
    *(undefined2 *)((int)puVar4 + 0x12) = uStack00000022;
    *(undefined2 *)((int)puVar4 + 10) = uStack00000022;
    *(short *)(puVar4 + 4) = sStack00000020 + sVar3;
    *(short *)(puVar4 + 6) = sStack00000028 - sVar3;
    *(undefined2 *)((int)puVar4 + 0x22) = uStack0000002a;
    *(undefined2 *)((int)puVar4 + 0x1a) = uStack0000002a;
    *(short *)(puVar4 + 8) = sStack00000028 + sVar3;
    if (unaff_s7 == 0) {
      *(undefined2 *)((int)puVar4 + 0x16) = *(undefined2 *)(unaff_s3 + 0x16);
    }
    else {
      FUN_8004fa0c(puVar4,1);
      *(ushort *)((int)puVar4 + 0x16) = *(ushort *)(unaff_s3 + 0x16) | ((short)unaff_s7 + -1) * 0x20
      ;
    }
    in_stack_00000080 = unaff_s2 * 4 + in_stack_00000080;
    *puVar4 = *puVar4 & 0xff000000 | *(uint *)(in_stack_00000080 + -0x180) & 0xffffff;
    *(uint *)(in_stack_00000080 + -0x180) =
         *(uint *)(in_stack_00000080 + -0x180) & 0xff000000 | (uint)puVar4 & 0xffffff;
  }
  return;
}


