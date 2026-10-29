FUNCTION 80015c44 FUN_80015c44

void FUN_80015c44(int *param_1,undefined2 param_2,int param_3,uint param_4)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  short sVar7;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int *piVar12;
  int *piVar13;
  int iVar14;
  int iVar8;
  
  if (param_3 != *param_1) {
    func_0x80015a88(param_3,param_2,param_1);
  }
  uVar3 = (uint)*(byte *)(param_3 + 6);
  if (1 < uVar3) {
    if (param_4 == *(ushort *)((int)param_1 + 6) - 1) {
      param_4 = (int)(*(ushort *)((int)param_1 + 6) - 2) / (int)uVar3 + 1;
    }
    else {
      param_4 = param_4 / uVar3;
    }
  }
  if (*(ushort *)((int)param_1 + 6) <= param_4) {
    param_4 = *(ushort *)((int)param_1 + 6) - 1;
  }
  if (param_4 != param_1[2]) {
    if (param_4 < (uint)param_1[2]) {
      func_0x80015be0(param_1);
    }
    uVar3 = 0;
    iVar14 = 0;
    piVar12 = param_1;
    piVar13 = param_1;
    do {
      if (piVar13[0x60] != 0) {
        iVar10 = iVar14;
        uVar11 = 0;
        do {
          uVar9 = 0;
          pbVar5 = *(byte **)((int)param_1 + iVar10 + 0x180);
          iVar8 = 0;
          sVar7 = 0;
          pbVar6 = pbVar5;
          if (param_4 != param_1[2]) {
            do {
              uVar4 = (uint)*pbVar6;
              pbVar5 = pbVar6 + 1;
              if (uVar3 == 0) {
                if (uVar4 != 0x80) {
                  iVar2 = uVar4 << 0x18;
                  goto LAB_80015dac;
                }
                bVar1 = *pbVar5;
                pbVar5 = pbVar6 + 3;
                uVar4 = (uint)CONCAT11(bVar1,pbVar6[2]);
              }
              else if ((uVar4 & 0xf0) == 0xf0) {
                bVar1 = *pbVar5;
                pbVar5 = pbVar6 + 2;
                uVar4 = (int)((uint)CONCAT11(*pbVar6,bVar1) << 0x14) >> 0x14;
              }
              else {
                iVar2 = (uVar4 - 0x78) * 0x1000000;
LAB_80015dac:
                uVar4 = iVar2 >> 0x18;
              }
              iVar8 = iVar8 + uVar4;
              sVar7 = (short)iVar8;
              uVar9 = uVar9 + 1;
              pbVar6 = pbVar5;
            } while (uVar9 < param_4 - param_1[2]);
          }
          uVar9 = uVar11 + 1;
          *(short *)((int)piVar12 + uVar11 * 2 + 0x3ec) =
               *(short *)((int)piVar12 + uVar11 * 2 + 0x3ec) + sVar7;
          *(byte **)((int)param_1 + iVar10 + 0x180) = pbVar5;
          iVar10 = iVar10 + 4;
          uVar11 = uVar9;
        } while (uVar9 < 3);
      }
      piVar12 = piVar12 + 2;
      iVar14 = iVar14 + 0xc;
      uVar3 = uVar3 + 1;
      piVar13 = piVar13 + 3;
    } while (uVar3 < 0x1f);
    param_1[2] = param_4;
  }
  return;
}


FUNCTION 80036610 FUN_80036610

void FUN_80036610(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 char param_5,char param_6,undefined4 param_7,short param_8,short param_9,
                 ushort param_10,int param_11,int param_12,int param_13)

{
  uint *puVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  short sStack_58;
  short sStack_56;
  undefined1 auStack_50 [4];
  int iStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  short sStack_38;
  short sStack_30;
  
  uStack_3c = param_7;
  uStack_48 = param_1;
  uStack_44 = param_2;
  uStack_40 = param_3;
  func_0x8004affc(0x800613b8);
  func_0x8004b08c(0x800613b8);
  sStack_38 = param_8;
  sStack_30 = param_9;
  iVar5 = func_0x8004b47c(param_4,&sStack_58,auStack_50,&iStack_4c);
  puVar1 = puRam80056d48;
  if ((iVar5 - 0x60U < 0x1000) && (-1 < iStack_4c)) {
    puRam80056d48 = puRam80056d48 + 10;
    func_0x8004fb0c(puVar1);
    if (param_12 != 0) {
      func_0x8004fa0c(puVar1,1);
      param_10 = param_10 | ((short)param_12 + -1) * 0x20;
    }
    *(undefined1 *)(puVar1 + 1) = (undefined1)uStack_48;
    *(undefined1 *)((int)puVar1 + 5) = (undefined1)uStack_44;
    *(char *)(puVar1 + 7) = param_5;
    *(char *)(puVar1 + 3) = param_5;
    *(char *)((int)puVar1 + 0x15) = param_6;
    *(char *)((int)puVar1 + 0xd) = param_6;
    *(undefined1 *)((int)puVar1 + 6) = (undefined1)uStack_40;
    *(undefined2 *)((int)puVar1 + 0xe) = (undefined2)uStack_3c;
    cVar2 = (char)sStack_38 + param_5 + -1;
    *(char *)(puVar1 + 9) = cVar2;
    *(char *)(puVar1 + 5) = cVar2;
    *(ushort *)((int)puVar1 + 0x16) = param_10;
    cVar2 = (char)sStack_30 + param_6 + -1;
    *(char *)((int)puVar1 + 0x25) = cVar2;
    *(char *)((int)puVar1 + 0x1d) = cVar2;
    sVar4 = (short)(((param_8 * param_11 * 0x20) / 5) / iVar5);
    sVar3 = sStack_58 - sVar4;
    *(short *)(puVar1 + 6) = sVar3;
    *(short *)(puVar1 + 2) = sVar3;
    sStack_58 = sStack_58 + sVar4;
    *(short *)(puVar1 + 8) = sStack_58;
    *(short *)(puVar1 + 4) = sStack_58;
    sVar4 = sStack_56 + (short)((param_9 * param_11 * 4) / iVar5) * -2;
    *(short *)((int)puVar1 + 0x12) = sVar4;
    *(short *)((int)puVar1 + 10) = sVar4;
    *(short *)((int)puVar1 + 0x22) = sStack_56;
    *(short *)((int)puVar1 + 0x1a) = sStack_56;
    param_13 = iVar5 * 4 + param_13;
    *puVar1 = *puVar1 & 0xff000000 | *(uint *)(param_13 + -0x180) & 0xffffff;
    *(uint *)(param_13 + -0x180) =
         *(uint *)(param_13 + -0x180) & 0xff000000 | (uint)puVar1 & 0xffffff;
  }
  return;
}


FUNCTION 8004bf7c FUN_8004bf7c

int FUN_8004bf7c(uint param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  
  if ((int)param_1 < 0) {
    iVar5 = *(int *)((-param_1 & 0xfff) * 4 + -0x7ffa3760);
    iVar4 = -(int)(short)iVar5;
  }
  else {
    iVar5 = *(int *)((param_1 & 0xfff) * 4 + -0x7ffa3760);
    iVar4 = (int)(short)iVar5;
  }
  iVar5 = iVar5 >> 0x10;
  sVar1 = *(short *)(param_2 + 6);
  sVar2 = *(short *)(param_2 + 8);
  sVar3 = *(short *)(param_2 + 10);
  *(short *)(param_2 + 6) = (short)(iVar5 * sVar1 - iVar4 * *(short *)(param_2 + 0xc) >> 0xc);
  *(short *)(param_2 + 8) = (short)(iVar5 * sVar2 - iVar4 * *(short *)(param_2 + 0xe) >> 0xc);
  *(short *)(param_2 + 10) = (short)(iVar5 * sVar3 - iVar4 * *(short *)(param_2 + 0x10) >> 0xc);
  *(short *)(param_2 + 0xc) = (short)(iVar4 * sVar1 + iVar5 * *(short *)(param_2 + 0xc) >> 0xc);
  *(short *)(param_2 + 0xe) = (short)(iVar4 * sVar2 + iVar5 * *(short *)(param_2 + 0xe) >> 0xc);
  *(short *)(param_2 + 0x10) = (short)(iVar4 * sVar3 + iVar5 * *(short *)(param_2 + 0x10) >> 0xc);
  return param_2;
}


FUNCTION 801da778 FUN_801da778

void FUN_801da778(int param_1)

{
  char cVar1;
  int in_zero;
  undefined4 unaff_s0;
  undefined4 unaff_s1;
  
  trap(0);
  cVar1 = *(char *)(in_zero + -0x4848);
  *(undefined4 *)(cVar1 + -4) = unaff_s1;
  *(undefined4 *)(cVar1 + -8) = unaff_s0;
  *(undefined1 *)(param_1 + 0x36b4) = 0;
  *(undefined1 *)(param_1 + 0x36b9) = 5;
  *(undefined1 *)(param_1 + 0x36bb) = 7;
  *(undefined1 *)(param_1 + 0x36bd) = 9;
  *(undefined1 *)(param_1 + 0x36be) = 10;
  *(undefined1 *)(param_1 + 0x36b5) = 1;
  *(undefined1 *)(param_1 + 0x36b6) = 2;
  *(undefined1 *)(param_1 + 0x36b7) = 3;
  *(undefined1 *)(param_1 + 0x36b8) = 4;
  *(undefined1 *)(param_1 + 0x36ba) = 6;
  *(undefined1 *)(param_1 + 0x36bc) = 8;
  *(undefined1 *)(param_1 + 0x36bf) = 0xb;
  *(undefined1 *)(param_1 + 0x36c0) = 0xc;
  *(undefined1 *)(param_1 + 0x36c1) = 0xd;
  *(undefined1 *)(param_1 + 0x36c2) = 0xe;
  *(undefined1 *)(param_1 + 0x36c3) = 0xf;
  *(undefined1 *)(param_1 + 0x36c4) = 0x10;
  *(undefined1 *)(param_1 + 0x36c5) = 0x11;
  *(undefined1 *)(param_1 + 0x36c6) = 0x12;
  *(undefined1 *)(param_1 + 0x36d2) = 0;
  *(undefined1 *)(param_1 + 0x36d3) = 1;
  *(undefined1 *)(param_1 + 0x36d4) = 2;
  *(undefined1 *)(param_1 + 0x36d5) = 3;
  *(undefined1 *)(param_1 + 0x36d6) = 4;
  *(undefined1 *)(param_1 + 0x36d7) = 6;
  *(undefined1 *)(param_1 + 0x36d8) = 8;
  *(undefined1 *)(param_1 + 0x36d9) = 0x10;
  *(undefined1 *)(param_1 + 0x36da) = 0xd;
  *(undefined1 *)(param_1 + 0x36db) = 0xb;
  *(undefined1 *)(param_1 + 0x36dc) = 0xe;
  *(undefined1 *)(param_1 + 0x36dd) = 0xf;
  *(undefined1 *)(param_1 + 0x36de) = 0x11;
  *(undefined1 *)(param_1 + 0x36df) = 0x12;
  *(undefined1 *)(param_1 + 0x36f2) = 0xc;
  *(undefined1 *)(param_1 + 0x36f3) = 8;
  return;
}


FUNCTION 801da7c8 FUN_801da7c8

void FUN_801da7c8(int param_1)

{
  *(undefined1 *)(param_1 + 0x36b4) = 0;
  *(undefined1 *)(param_1 + 0x36b9) = 5;
  *(undefined1 *)(param_1 + 0x36bb) = 7;
  *(undefined1 *)(param_1 + 0x36bd) = 9;
  *(undefined1 *)(param_1 + 0x36be) = 10;
  *(undefined1 *)(param_1 + 0x36b5) = 1;
  *(undefined1 *)(param_1 + 0x36b6) = 2;
  *(undefined1 *)(param_1 + 0x36b7) = 3;
  *(undefined1 *)(param_1 + 0x36b8) = 4;
  *(undefined1 *)(param_1 + 0x36ba) = 6;
  *(undefined1 *)(param_1 + 0x36bc) = 8;
  *(undefined1 *)(param_1 + 0x36bf) = 0xb;
  *(undefined1 *)(param_1 + 0x36c0) = 0xc;
  *(undefined1 *)(param_1 + 0x36c1) = 0xd;
  *(undefined1 *)(param_1 + 0x36c2) = 0xe;
  *(undefined1 *)(param_1 + 0x36c3) = 0xf;
  *(undefined1 *)(param_1 + 0x36c4) = 0x10;
  *(undefined1 *)(param_1 + 0x36c5) = 0x11;
  *(undefined1 *)(param_1 + 0x36c6) = 0x12;
  *(undefined1 *)(param_1 + 0x36d2) = 0;
  *(undefined1 *)(param_1 + 0x36d3) = 1;
  *(undefined1 *)(param_1 + 0x36d4) = 2;
  *(undefined1 *)(param_1 + 0x36d5) = 3;
  *(undefined1 *)(param_1 + 0x36d6) = 4;
  *(undefined1 *)(param_1 + 0x36d7) = 6;
  *(undefined1 *)(param_1 + 0x36d8) = 8;
  *(undefined1 *)(param_1 + 0x36d9) = 0x10;
  *(undefined1 *)(param_1 + 0x36da) = 0xd;
  *(undefined1 *)(param_1 + 0x36db) = 0xb;
  *(undefined1 *)(param_1 + 0x36dc) = 0xe;
  *(undefined1 *)(param_1 + 0x36dd) = 0xf;
  *(undefined1 *)(param_1 + 0x36de) = 0x11;
  *(undefined1 *)(param_1 + 0x36df) = 0x12;
  *(undefined1 *)(param_1 + 0x36f2) = 0xc;
  *(undefined1 *)(param_1 + 0x36f3) = 8;
  return;
}


FUNCTION 801da8c0 FUN_801da8c0

void FUN_801da8c0(int param_1,uint param_2)

{
  int iVar1;
  undefined1 uVar2;
  short sStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  
  if (param_2 == 6) {
    *(int *)(param_1 + 0x11fc) = param_1 + 0x1614;
    uRam801dbf26 = 0x16;
    goto LAB_801da9f4;
  }
  if (6 < param_2) {
    if (param_2 == 0x514) {
      uRam801dbf27 = 0;
      return;
    }
    if (0x514 < param_2) {
      if (param_2 == 0x516) {
        uRam801dbf28 = 0;
        return;
      }
      if (0x515 < param_2) {
        if (param_2 != 0x517) {
          return;
        }
        uRam801dbf28 = 1;
        return;
      }
      uRam801dbf27 = 1;
      return;
    }
    if (param_2 == 0x66) {
      uVar2 = 1;
      if (cRam801dbec8 == '\x01') {
        return;
      }
      iVar1 = *(int *)((uint)*(byte *)(param_1 + 3) * 0x38 + -0x7ffa81a0);
      sStack_18 = *(short *)(iVar1 + 0x58) + 0x10;
    }
    else {
      if (param_2 < 0x67) {
        if (param_2 != 0x65) {
          return;
        }
        if (cRam801dbec8 == '\0') {
          return;
        }
        iVar1 = *(int *)((uint)*(byte *)(param_1 + 3) * 0x38 + -0x7ffa81a0);
        sStack_18 = *(short *)(iVar1 + 0x58);
        uStack_16 = *(undefined2 *)(iVar1 + 0x5a);
        uStack_14 = 0x10;
        uStack_12 = 0x70;
        func_0x8004d044(&sStack_18,*(short *)(iVar1 + 0x28) + 0x18,*(short *)(iVar1 + 0x2a) + 8);
        cRam801dbec8 = 0;
        return;
      }
      if (param_2 != 0x67) {
        return;
      }
      uVar2 = 2;
      if (cRam801dbec8 == '\x02') {
        return;
      }
      iVar1 = *(int *)((uint)*(byte *)(param_1 + 3) * 0x38 + -0x7ffa81a0);
      sStack_18 = *(short *)(iVar1 + 0x58) + 0x20;
    }
    uStack_16 = *(undefined2 *)(iVar1 + 0x5a);
    uStack_14 = 0x10;
    uStack_12 = 0x70;
    func_0x8004d044(&sStack_18,*(short *)(iVar1 + 0x28) + 0x18,*(short *)(iVar1 + 0x2a) + 8);
    cRam801dbec8 = uVar2;
    return;
  }
  if (param_2 == 2) {
    *(int *)(param_1 + 0xefc) = param_1 + 0x1314;
    uRam801dbf25 = 0x13;
  }
  else {
    if (2 < param_2) {
      if (param_2 == 4) {
        *(int *)(param_1 + 0x11fc) = param_1 + 0x1214;
        uRam801dbf26 = 0x12;
      }
      else {
        if (param_2 < 5) {
          *(int *)(param_1 + 0xefc) = param_1 + 0x1514;
          uRam801dbf25 = 0x15;
          goto LAB_801da9b8;
        }
        *(int *)(param_1 + 0x11fc) = param_1 + 0x1414;
        uRam801dbf26 = 0x14;
      }
LAB_801da9f4:
      *(undefined1 *)(param_1 + 0x36df) = uRam801dbf26;
      return;
    }
    if (param_2 == 0) {
      *(int *)(param_1 + 0xefc) = param_1 + 0xf14;
      *(undefined1 *)(param_1 + 0x36dd) = 0xf;
      *(int *)(param_1 + 0x11fc) = param_1 + 0x1214;
      *(undefined1 *)(param_1 + 0x36df) = 0x12;
      iVar1 = *(int *)((uint)*(byte *)(param_1 + 3) * 0x38 + -0x7ffa81a0);
      sStack_18 = *(short *)(iVar1 + 0x58);
      uStack_16 = *(undefined2 *)(iVar1 + 0x5a);
      uStack_14 = 0x10;
      uStack_12 = 0x70;
      func_0x8004d044(&sStack_18,*(short *)(iVar1 + 0x28) + 0x18,*(short *)(iVar1 + 0x2a) + 8);
      cRam801dbec8 = 0;
      uRam801dbf25 = 0xf;
      uRam801dbf26 = 0x12;
      uRam801dbf27 = 0;
      uRam801dbf28 = 0;
      return;
    }
    if (param_2 != 1) {
      return;
    }
    *(int *)(param_1 + 0xefc) = param_1 + 0xf14;
    uRam801dbf25 = 0xf;
  }
LAB_801da9b8:
  *(undefined1 *)(param_1 + 0x36dd) = uRam801dbf25;
  return;
}


FUNCTION 801dac14 FUN_801dac14

void FUN_801dac14(int param_1,int param_2,int param_3)

{
  short sStack_18;
  short sStack_16;
  short sStack_14;
  
  uRam801dbf19 = 1;
  param_1 = param_1 + (uint)bRam801dbf26 * 0x100 + 0x14;
  func_0x8004ae2c(param_1 + 0x2c,0x801dbea8,&sStack_18);
  iRam801dbee8 = (int)(short)(sStack_18 + *(short *)(param_1 + 0x40));
  iRam801dbed8 = iRam801dbee8;
  iRam801dbeec = (int)(short)(sStack_16 + *(short *)(param_1 + 0x44));
  iRam801dbedc = iRam801dbeec;
  iRam801dbef0 = (int)(short)(sStack_14 + *(short *)(param_1 + 0x48));
  iRam801dbee0 = iRam801dbef0;
  if (param_2 == 1) {
    uRam801dbefc = 0x40;
    uRam801dbf10 = 0xa0;
    uRam801dbef8 = 0x60;
    uRam801dbf00 = 0x60;
    uRam801dbf1a = 0;
    uRam801dbf08 = 0;
    uRam801dbf0c = 0;
    uRam801dbf1c = 0xfffffffe;
    uRam801dbf18 = (char)param_2;
  }
  if (param_2 == 2) {
    iRam801dbf14 = 0x400 / ((param_3 + -0x10) * 0x10000 >> 0x10);
    uRam801dbf1c = 0xffffffff;
    uRam801dbf20 = 0;
    uRam801dbf18 = (char)param_2;
  }
  return;
}


FUNCTION 801dad74 FUN_801dad74

void FUN_801dad74(undefined4 param_1,int param_2)

{
  if (param_2 == -1) {
    bRam801dbec9 = 0;
    bRam801dbecb = 0;
LAB_801dadd8:
    bRam801dbeca = 0;
  }
  else if ((param_2 == 1) && (bRam801dbec9 == 0)) {
    bRam801dbec9 = 1;
    goto LAB_801dadd8;
  }
  if (bRam801dbec9 != 1) {
    return;
  }
  if (5 < bRam801dbeca) {
    if (bRam801dbeca < 0xc) {
      bRam801dbecb = 2;
      goto LAB_801dae30;
    }
    if (0x11 < bRam801dbeca) {
      bRam801dbecb = 0;
      goto LAB_801dae30;
    }
  }
  bRam801dbecb = bRam801dbec9;
LAB_801dae30:
  FUN_801da8c0(param_1,bRam801dbecb + 0x65);
  if (bRam801dbecb == 0) {
    bRam801dbec9 = 0;
  }
  bRam801dbeca = bRam801dbeca + cRam800774e8;
  return;
}


FUNCTION 801dae80 FUN_801dae80

void FUN_801dae80(int param_1)

{
  char cVar1;
  int in_v0;
  int in_v1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  short sStack_28;
  short sStack_26;
  short sStack_24;
  short sStack_20;
  short sStack_1e;
  short sStack_1c;
  
  uVar3 = 0;
  if (in_v0 != 0) {
    do {
      cVar1 = func_0x800500fc();
      if (cVar1 == '\0') {
        uVar2 = 0;
        if (cRam800674a4 == '\0') {
          uVar2 = 1;
        }
      }
      else {
        uVar2 = 0;
      }
      uVar3 = uVar3 + 1;
      FUN_801dad74(param_1,uVar2);
    } while (uVar3 < *(uint *)(in_v1 + 0x74e8));
  }
  if (cRam801dbf27 != '\0') {
    iVar4 = param_1 + (uint)bRam801dbf25 * 0x100 + 0x14;
    iVar5 = *(int *)((uint)*(byte *)(param_1 + 3) * 0x38 + -0x7ffa81a0);
    func_0x8004ae2c(iVar4 + 0x2c,0x801dbeb0,&sStack_28);
    sStack_28 = sStack_28 + *(short *)(iVar4 + 0x40);
    sStack_26 = sStack_26 + *(short *)(iVar4 + 0x44);
    sStack_24 = sStack_24 + *(short *)(iVar4 + 0x48);
    func_0x80035a30(0x80,0x80,0x80,&sStack_28,0xd8,0xe0,*(short *)(iVar5 + 0x14) + 0x240,0x28,0x20,
                    *(undefined2 *)(iVar5 + 0x16),*(int *)(param_1 + 0x43b8) / 2,0,uRam800774e4);
  }
  if (cRam801dbf28 != '\0') {
    iVar4 = param_1 + (uint)bRam801dbf26 * 0x100 + 0x14;
    iVar5 = *(int *)((uint)*(byte *)(param_1 + 3) * 0x38 + -0x7ffa81a0);
    func_0x8004ae2c(iVar4 + 0x2c,0x801dbeb8,&sStack_20);
    sStack_20 = sStack_20 + *(short *)(iVar4 + 0x40);
    sStack_1e = sStack_1e + *(short *)(iVar4 + 0x44);
    sStack_1c = sStack_1c + *(short *)(iVar4 + 0x48);
    func_0x80035a30(0x80,0x80,0x80,&sStack_20,0xd8,0xe0,*(short *)(iVar5 + 0x14) + 0x240,0x28,0x20,
                    *(undefined2 *)(iVar5 + 0x16),*(int *)(param_1 + 0x43b8) / 2,0,uRam800774e4);
  }
  if (cRam801dbf19 == '\x01') {
    if ((iRam801dbf1c == -1) && ((uRam80068704 & 2) != 0)) {
      iRam801dbf1c = 0;
    }
    FUN_801db2f8(param_1);
    FUN_801db714(param_1);
  }
  return;
}


FUNCTION 801db164 FUN_801db164

void FUN_801db164(int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  
  *(undefined4 *)(param_1 + 0x133c) = *(undefined4 *)(param_1 + 0xf3c);
  puVar2 = (undefined4 *)(param_1 + 0xf14);
  puVar1 = (undefined4 *)(param_1 + 0x1314);
  do {
    puVar4 = puVar1;
    puVar3 = puVar2;
    uVar5 = puVar3[1];
    uVar6 = puVar3[2];
    uVar7 = puVar3[3];
    *puVar4 = *puVar3;
    puVar4[1] = uVar5;
    puVar4[2] = uVar6;
    puVar4[3] = uVar7;
    puVar2 = puVar3 + 4;
    puVar1 = puVar4 + 4;
  } while (puVar2 != (undefined4 *)(param_1 + 0xf34));
  uVar5 = puVar3[5];
  puVar4[4] = *puVar2;
  puVar4[5] = uVar5;
  *(undefined4 *)(param_1 + 0x143c) = *(undefined4 *)(param_1 + 0x123c);
  puVar2 = (undefined4 *)(param_1 + 0x1214);
  puVar1 = (undefined4 *)(param_1 + 0x1414);
  do {
    puVar4 = puVar1;
    puVar3 = puVar2;
    uVar5 = puVar3[1];
    uVar6 = puVar3[2];
    uVar7 = puVar3[3];
    *puVar4 = *puVar3;
    puVar4[1] = uVar5;
    puVar4[2] = uVar6;
    puVar4[3] = uVar7;
    puVar2 = puVar3 + 4;
    puVar1 = puVar4 + 4;
  } while (puVar2 != (undefined4 *)(param_1 + 0x1234));
  uVar5 = puVar3[5];
  puVar4[4] = *puVar2;
  puVar4[5] = uVar5;
  *(undefined4 *)(param_1 + 0x153c) = *(undefined4 *)(param_1 + 0xf3c);
  puVar2 = (undefined4 *)(param_1 + 0xf14);
  puVar1 = (undefined4 *)(param_1 + 0x1514);
  do {
    puVar4 = puVar1;
    puVar3 = puVar2;
    uVar5 = puVar3[1];
    uVar6 = puVar3[2];
    uVar7 = puVar3[3];
    *puVar4 = *puVar3;
    puVar4[1] = uVar5;
    puVar4[2] = uVar6;
    puVar4[3] = uVar7;
    puVar2 = puVar3 + 4;
    puVar1 = puVar4 + 4;
  } while (puVar2 != (undefined4 *)(param_1 + 0xf34));
  uVar5 = puVar3[5];
  puVar4[4] = *puVar2;
  puVar4[5] = uVar5;
  *(undefined4 *)(param_1 + 0x163c) = *(undefined4 *)(param_1 + 0x123c);
  puVar2 = (undefined4 *)(param_1 + 0x1214);
  puVar1 = (undefined4 *)(param_1 + 0x1614);
  do {
    puVar4 = puVar1;
    puVar3 = puVar2;
    uVar5 = puVar3[1];
    uVar6 = puVar3[2];
    uVar7 = puVar3[3];
    *puVar4 = *puVar3;
    puVar4[1] = uVar5;
    puVar4[2] = uVar6;
    puVar4[3] = uVar7;
    puVar2 = puVar3 + 4;
    puVar1 = puVar4 + 4;
  } while (puVar2 != (undefined4 *)(param_1 + 0x1234));
  uVar5 = puVar3[5];
  puVar4[4] = *puVar2;
  puVar4[5] = uVar5;
  FUN_801da8c0(param_1,0);
  FUN_801dad74(param_1,0xffffffff);
  uRam801dbf19 = 0;
  uRam801dbf18 = 0;
  uRam801dbf24 = 0;
  return;
}


FUNCTION 801db2f8 FUN_801db2f8

void FUN_801db2f8(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  switch(iRam801dbf1c) {
  case 0:
    iRam801dbf1c = iRam801dbf1c + 1;
    break;
  case 1:
    func_0x800350e4(0x1306,0xffffffff,0xffffffff,0xffffffff);
    if ((*(ushort *)((*(byte *)(param_1 + 3) ^ 1) * 0x14 + -0x7ff978a2) & 0x80) == 0) {
      iRam801dbf1c = 3;
    }
    else {
      iRam801dbf1c = 2;
      cRam801dbf24 = cRam801dbf24 + '\x01';
      *(undefined2 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43e8) = 0;
      iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
      if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) == '\x05') {
        *(undefined2 *)(*(int *)(iVar3 + -0x7ff96c6c) + 0x43e8) = 0;
      }
    }
    break;
  case 2:
    if (0 < *(short *)((*(byte *)(param_1 + 3) ^ 1) * 0x14 + -0x7ff9789e)) {
      return;
    }
    iRam801dbf1c = 4;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    if (*(short *)(iVar3 + 0x43e8) != 0) {
      iRam801dbf1c = 4;
      return;
    }
    *(undefined2 *)(iVar3 + 0x43e8) = 0x1000;
    *(undefined4 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43b0) = 0x18;
    iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
    if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) != '\x05') {
      return;
    }
    *(undefined2 *)(*(int *)(iVar3 + -0x7ff96c6c) + 0x43e8) = 0x1000;
code_r0x801db6e4:
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c6c);
    uVar1 = 6;
    goto code_r0x801db700;
  case 3:
code_r0x801db4f8:
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
    *(int *)(iVar3 + 0x43b0) = iVar2;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    iVar4 = *(int *)(iVar3 + 0x43c0);
    if (iVar4 <= iVar2) {
      *(int *)(iVar3 + 0x43b0) = iVar4;
      uRam801dbf19 = 0;
    }
    iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
    if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) == '\x05') {
      iVar3 = *(int *)(iVar3 + -0x7ff96c6c);
      iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
      *(int *)(iVar3 + 0x43b0) = iVar2;
      iVar4 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c6c);
      iVar3 = *(int *)(iVar4 + 0x43c0);
      if (iVar3 <= iVar2) {
        *(int *)(iVar4 + 0x43b0) = iVar3;
      }
    }
    break;
  case 4:
    if (cRam801dbf24 < '\x02') goto code_r0x801db4f8;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    if (*(char *)(iVar3 + 2) != '\f') {
      iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
      *(int *)(iVar3 + 0x43b0) = iVar2;
      if (0x17 < iVar2) {
        uRam801dbf19 = 0;
        *(undefined4 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43b0) = 0x18;
      }
      iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
      if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) != '\x05') {
        return;
      }
      iVar3 = *(int *)(iVar3 + -0x7ff96c6c);
      iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
      *(int *)(iVar3 + 0x43b0) = iVar2;
      if (iVar2 < 6) {
        return;
      }
      goto code_r0x801db6e4;
    }
    iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
    *(int *)(iVar3 + 0x43b0) = iVar2;
    if (iVar2 < 8) {
      return;
    }
    uRam801dbf19 = 0;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    uVar1 = 8;
code_r0x801db700:
    *(undefined4 *)(iVar3 + 0x43b0) = uVar1;
  }
  return;
}


FUNCTION 801db300 FUN_801db300

void FUN_801db300(int param_1)

{
  undefined4 uVar1;
  undefined4 in_v1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  switch(in_v1) {
  case 0:
    iRam801dbf1c = iRam801dbf1c + 1;
    break;
  case 1:
    func_0x800350e4(0x1306,0xffffffff,0xffffffff,0xffffffff);
    if ((*(ushort *)((*(byte *)(param_1 + 3) ^ 1) * 0x14 + -0x7ff978a2) & 0x80) == 0) {
      iRam801dbf1c = 3;
    }
    else {
      iRam801dbf1c = 2;
      cRam801dbf24 = cRam801dbf24 + '\x01';
      *(undefined2 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43e8) = 0;
      iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
      if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) == '\x05') {
        *(undefined2 *)(*(int *)(iVar3 + -0x7ff96c6c) + 0x43e8) = 0;
      }
    }
    break;
  case 2:
    if (0 < *(short *)((*(byte *)(param_1 + 3) ^ 1) * 0x14 + -0x7ff9789e)) {
      return;
    }
    iRam801dbf1c = 4;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    if (*(short *)(iVar3 + 0x43e8) != 0) {
      iRam801dbf1c = 4;
      return;
    }
    *(undefined2 *)(iVar3 + 0x43e8) = 0x1000;
    *(undefined4 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43b0) = 0x18;
    iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
    if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) != '\x05') {
      return;
    }
    *(undefined2 *)(*(int *)(iVar3 + -0x7ff96c6c) + 0x43e8) = 0x1000;
code_r0x801db6e4:
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c6c);
    uVar1 = 6;
    goto code_r0x801db700;
  case 3:
code_r0x801db4f8:
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
    *(int *)(iVar3 + 0x43b0) = iVar2;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    iVar4 = *(int *)(iVar3 + 0x43c0);
    if (iVar4 <= iVar2) {
      *(int *)(iVar3 + 0x43b0) = iVar4;
      uRam801dbf19 = 0;
    }
    iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
    if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) == '\x05') {
      iVar3 = *(int *)(iVar3 + -0x7ff96c6c);
      iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
      *(int *)(iVar3 + 0x43b0) = iVar2;
      iVar4 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c6c);
      iVar3 = *(int *)(iVar4 + 0x43c0);
      if (iVar3 <= iVar2) {
        *(int *)(iVar4 + 0x43b0) = iVar3;
      }
    }
    break;
  case 4:
    if (cRam801dbf24 < '\x02') goto code_r0x801db4f8;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    if (*(char *)(iVar3 + 2) != '\f') {
      iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
      *(int *)(iVar3 + 0x43b0) = iVar2;
      if (0x17 < iVar2) {
        uRam801dbf19 = 0;
        *(undefined4 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43b0) = 0x18;
      }
      iVar3 = (*(byte *)(param_1 + 3) ^ 1) * 8;
      if (*(char *)(*(int *)(iVar3 + -0x7ff96c70) + 2) != '\x05') {
        return;
      }
      iVar3 = *(int *)(iVar3 + -0x7ff96c6c);
      iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
      *(int *)(iVar3 + 0x43b0) = iVar2;
      if (iVar2 < 6) {
        return;
      }
      goto code_r0x801db6e4;
    }
    iVar2 = *(int *)(iVar3 + 0x43b0) + iRam800774e8;
    *(int *)(iVar3 + 0x43b0) = iVar2;
    if (iVar2 < 8) {
      return;
    }
    uRam801dbf19 = 0;
    iVar3 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    uVar1 = 8;
code_r0x801db700:
    *(undefined4 *)(iVar3 + 0x43b0) = uVar1;
  }
  return;
}


FUNCTION 801db714 FUN_801db714

void FUN_801db714(void)

{
  switch((int)((bRam801dbf18 - 1) * 0x1000000) >> 0x18) {
  case 0:
    FUN_801db7d0();
    FUN_801dbda8();
    break;
  case 1:
    FUN_801db8ac();
    FUN_801dbda8();
    break;
  case 2:
    FUN_801dba40();
    FUN_801dbda8();
    break;
  case 3:
    FUN_801dbb9c();
    FUN_801dbda8();
    break;
  case 4:
    FUN_801dbcfc();
  }
  return;
}


FUNCTION 801db71c FUN_801db71c

void FUN_801db71c(void)

{
  int in_v0;
  
  switch((in_v0 + -1) * 0x1000000 >> 0x18) {
  case 0:
    FUN_801db7d0();
    FUN_801dbda8();
    break;
  case 1:
    FUN_801db8ac();
    FUN_801dbda8();
    break;
  case 2:
    FUN_801dba40();
    FUN_801dbda8();
    break;
  case 3:
    FUN_801dbb9c();
    FUN_801dbda8();
    break;
  case 4:
    FUN_801dbcfc();
  }
  return;
}


FUNCTION 801db7d0 FUN_801db7d0

void FUN_801db7d0(int param_1)

{
  short sStack_10;
  short sStack_e;
  short sStack_c;
  
  param_1 = param_1 + (uint)bRam801dbf26 * 0x100 + 0x14;
  if (cRam800674a4 == '\0') {
    func_0x8004ae2c(param_1 + 0x2c,0x801dbec0,&sStack_10);
    iRam801dbed8 = (int)(short)(sStack_10 + *(short *)(param_1 + 0x40));
    iRam801dbee0 = (int)(short)(sStack_c + *(short *)(param_1 + 0x48));
    iRam801dbedc = (int)(short)(sStack_e + *(short *)(param_1 + 0x44));
    iRam801dbf08 = iRam801dbf08 + iRam801dbf10 * iRam800774e8;
    if (0xfff < iRam801dbf08) {
      iRam801dbf08 = iRam801dbf08 + -0x1000;
    }
  }
  return;
}


FUNCTION 801db7e0 FUN_801db7e0

void FUN_801db7e0(int param_1)

{
  int in_v0;
  int in_v1;
  short sStack_10;
  short sStack_e;
  short sStack_c;
  
  param_1 = param_1 + in_v0 * 0x100 + 0x14;
  if (in_v1 == 0) {
    func_0x8004ae2c(param_1 + 0x2c,0x801dbec0,&sStack_10);
    iRam801dbed8 = (int)(short)(sStack_10 + *(short *)(param_1 + 0x40));
    iRam801dbee0 = (int)(short)(sStack_c + *(short *)(param_1 + 0x48));
    iRam801dbedc = (int)(short)(sStack_e + *(short *)(param_1 + 0x44));
    iRam801dbf08 = iRam801dbf08 + iRam801dbf10 * iRam800774e8;
    if (0xfff < iRam801dbf08) {
      iRam801dbf08 = iRam801dbf08 + -0x1000;
    }
  }
  return;
}


FUNCTION 801db8ac FUN_801db8ac

void FUN_801db8ac(int param_1)

{
  int iVar1;
  
  if (cRam800674a4 == '\0') {
    uRam801dbf0c = uRam801dbf0c + iRam801dbf14 * iRam800774e8;
    if (0x3ff < (int)uRam801dbf0c) {
      uRam801dbf0c = 0x400;
    }
    iRam801dbedc = iRam801dbeec + (*(short *)((uRam801dbf0c & 0xfff) * 2 + -0x7ffae48c) * 5 >> 5);
    iRam801dbf08 = iRam801dbf08 + iRam801dbf10 * iRam800774e8;
    if (0xfff < iRam801dbf08) {
      iRam801dbf08 = iRam801dbf08 + -0x1000;
    }
    iRam801dbf10 = iRam801dbf10 + -10;
    if (iRam801dbf10 < 0) {
      iRam801dbf10 = 0;
    }
    if (uRam801dbf0c == 0x400) {
      uRam801dbf18 = 3;
      iRam801dbf08 = 0;
      iRam801dbeec = iRam801dbedc;
      iRam801dbed8 = *(int *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x36f4);
      uRam801dbee0 = *(undefined4 *)
                      (*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x36fc);
      iVar1 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
      if (*(char *)(iVar1 + 2) == '\n') {
        if (*(char *)(iVar1 + 3) == '\0') {
          iRam801dbed8 = *(int *)(iVar1 + 0x36f4) + -0x100;
          return;
        }
        iRam801dbed8 = *(int *)(iVar1 + 0x36f4) + 0x100;
      }
    }
  }
  return;
}


FUNCTION 801dba40 FUN_801dba40

void FUN_801dba40(int param_1)

{
  int iVar1;
  
  if (cRam800674a4 == '\0') {
    uRam801dbf0c = uRam801dbf0c + iRam800774e8 * 0x40;
    if (0x7ff < (int)uRam801dbf0c) {
      uRam801dbf0c = 0x800;
    }
    iRam801dbedc = *(short *)((uRam801dbf0c & 0xfff) * 2 + -0x7ffae48c) * iRam801dbeec >> 0xc;
    iRam801dbed8 = *(int *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x36f4);
    uRam801dbee0 = *(undefined4 *)
                    (*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x36fc);
    iVar1 = *(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70);
    if (*(char *)(iVar1 + 2) == '\n') {
      if (*(char *)(iVar1 + 3) == '\0') {
        iRam801dbed8 = *(int *)(iVar1 + 0x36f4) + -0x100;
      }
      else {
        iRam801dbed8 = *(int *)(iVar1 + 0x36f4) + 0x100;
      }
    }
    if (uRam801dbf0c == 0x800) {
      uRam801dbf18 = 4;
    }
    uRam801dbef8 = 0x180;
    uRam801dbefc = 0x180;
    uRam801dbf00 = 0x180;
  }
  return;
}


FUNCTION 801dbb9c FUN_801dbb9c

void FUN_801dbb9c(void)

{
  bool bVar1;
  int iVar2;
  short *psVar3;
  
  if (cRam800674a4 == '\0') {
    uRam801dbf08 = uRam801dbf08 + iRam800774e8 * 0x40;
    if (0x7ff < (int)uRam801dbf08) {
      uRam801dbf08 = 0;
      iVar2 = iRam801dbf20 + 1;
      bRam801dbf1a = bRam801dbf1a ^ 1;
      bVar1 = 3 < iRam801dbf20;
      iRam801dbf20 = iVar2;
      if (bVar1) {
        uRam801dbf18 = 5;
      }
    }
    if (bRam801dbf1a == 0) {
      psVar3 = (short *)((uRam801dbf08 & 0xfff) * 2 + -0x7ffae48c);
      iRam801dbf00 = *psVar3 * 0x60 + 0x182000 >> 0xc;
      iRam801dbef8 = iRam801dbf00;
      iRam801dbefc = *psVar3 * -0x60 + 0x182000 >> 0xc;
      return;
    }
    psVar3 = (short *)((uRam801dbf08 & 0xfff) * 2 + -0x7ffae48c);
    iRam801dbef8 = *psVar3 * -0x60 + 0x182000 >> 0xc;
    iRam801dbefc = *psVar3 * 0x60 + 0x182000 >> 0xc;
    iRam801dbf00 = iRam801dbef8;
  }
  return;
}


FUNCTION 801dbcfc FUN_801dbcfc

void FUN_801dbcfc(int param_1)

{
  int iVar1;
  
  *(undefined2 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43e8) = 0x1000;
  *(undefined4 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c70) + 0x43b0) = 0x18;
  iVar1 = (*(byte *)(param_1 + 3) ^ 1) * 8;
  if (*(char *)(*(int *)(iVar1 + -0x7ff96c70) + 2) == '\x05') {
    *(undefined2 *)(*(int *)(iVar1 + -0x7ff96c6c) + 0x43e8) = 0x1000;
    *(undefined4 *)(*(int *)((*(byte *)(param_1 + 3) ^ 1) * 8 + -0x7ff96c6c) + 0x43b0) = 6;
  }
  uRam801dbf18 = 6;
  return;
}


FUNCTION 801dbda8 FUN_801dbda8

void FUN_801dbda8(void)

{
  undefined2 uStack_40;
  undefined2 uStack_3e;
  undefined2 uStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_28 = uRam801da7a8;
  uStack_24 = uRam801da7ac;
  uStack_20 = uRam801da7b0;
  uStack_1c = uRam801da7b4;
  uStack_18 = uRam801da7b8;
  iStack_38 = iRam801dbef8 << 2;
  iStack_34 = iRam801dbefc << 2;
  iStack_30 = iRam801dbf00 << 2;
  uStack_14 = uRam801dbed8;
  uStack_10 = uRam801dbedc;
  uStack_c = uRam801dbee0;
  if (bRam801dbf18 - 1 < 2) {
    uStack_40 = 0x100;
    uStack_3c = 0;
    uStack_3e = uRam801dbf08;
    func_0x8004bcec(&uStack_40,&uStack_28);
  }
  func_0x80016988(uRam80069380,&uStack_28,&iStack_38);
  func_0x8002dc18(uRam80069380);
  return;
}


FUNCTION 801e17b0 FUN_801e17b0

/* WARNING: Control flow encountered bad instruction data */

void FUN_801e17b0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


FUNCTION 801e17c0 FUN_801e17c0

void FUN_801e17c0(undefined4 *param_1,undefined4 *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 in_zero;
  undefined4 in_at;
  int iVar3;
  uint uVar4;
  
  setCopReg(2,in_zero,uRam801e3f0c);
  setCopReg(2,in_at,uRam801e3f10);
  setCopReg(2,0x13,uRam801e3f14);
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


FUNCTION 801e1828 FUN_801e1828

void FUN_801e1828(undefined4 param_1,ushort *param_2,undefined4 *param_3,undefined4 *param_4,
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


FUNCTION 801e1920 FUN_801e1920

void FUN_801e1920(void)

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
    func_0x8004affc(0x800613b8);
    func_0x8004b08c(0x800613b8);
    func_0x8004b02c(uRam80069368);
    sVar3 = -0x1478;
    iVar2 = 0;
    iVar1 = 0x1f800000;
    do {
      *(short *)(iVar1 + 0x1f8) = sVar3;
      sVar3 = sVar3 + 0x20c;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 0x15);
    uVar11 = 0;
    iVar13 = -0x1478;
    FUN_801e1828(0xffffeb88,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar2 = 0;
    iVar1 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x20c;
      FUN_801e1828(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e17c0(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e467c + iRam800774ec * 16000 + iVar1);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar3 = (short)*puVar6;
          if (sVar3 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e1bb4;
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
LAB_801e1bb4:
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


FUNCTION 801e1928 FUN_801e1928

void FUN_801e1928(void)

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
    func_0x8004affc(0x800613b8);
    func_0x8004b08c(0x800613b8);
    func_0x8004b02c(uRam80069368);
    sVar3 = -0x1478;
    iVar2 = 0;
    iVar1 = 0x1f800000;
    do {
      *(short *)(iVar1 + 0x1f8) = sVar3;
      sVar3 = sVar3 + 0x20c;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 0x15);
    uVar11 = 0;
    iVar13 = -0x1478;
    FUN_801e1828(0xffffeb88,0x1f8001f8,0x1f8000a8,0x1f800150,0x1f800054);
    iVar2 = 0;
    iVar1 = 0;
    puVar9 = (uint *)0x1f8000a8;
    do {
      uVar11 = uVar11 ^ 1;
      puVar12 = (uint *)(uVar11 * 0x54 + 0x1f8000a8);
      iVar13 = iVar13 + 0x20c;
      FUN_801e1828(iVar13,0x1f8001f8,puVar12,uVar11 * 0x54 + 0x1f800150,0x1f800054);
      puVar10 = (undefined2 *)0x1f800000;
      FUN_801e17c0(0x1f800054,0x1f800000);
      iVar7 = 0x1f800000;
      puVar8 = (uint *)(iRam801e467c + iRam800774ec * 16000 + iVar1);
      puVar5 = puVar8;
      puVar6 = puVar12;
      do {
        if ((*(uint *)(iVar7 + 0x150) >> 2) - 0x60 < 0x1000) {
          sVar3 = (short)*puVar6;
          if (sVar3 < 0) {
            if ((((short)puVar6[1] < 0) && ((short)*puVar9 < 0)) && ((short)puVar9[1] < 0))
            goto LAB_801e1bb4;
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
LAB_801e1bb4:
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


FUNCTION 801e1c14 FUN_801e1c14

/* WARNING: Restarted to delay deadcode elimination for space: ram */

int FUN_801e1c14(int param_1)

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
  iRam801e467c = param_1;
  do {
    uVar7 = 0;
    iVar8 = 0;
    do {
      uVar5 = 0;
      iVar6 = 0;
      do {
        uVar4 = (uVar7 & 1) * 4 + (uVar5 & 3);
        iVar3 = iRam801e467c + iVar9 + iVar8 + iVar6;
        func_0x8004fb0c(iVar3);
        *(byte *)(iVar3 + 0xc) = ((byte)uVar4 & 3) * ' ' + 'd';
        *(char *)(iVar3 + 0xd) = (char)(uVar4 >> 2) * ' ' + '`';
        sVar1 = sRam800582b8;
        uVar5 = uVar5 + 1;
        *(undefined1 *)(iVar3 + 0x15) = *(undefined1 *)(iVar3 + 0xd);
        *(short *)(iVar3 + 0xe) = sVar1 + 0x80;
        *(char *)(iVar3 + 0x14) = *(char *)(iVar3 + 0xc) + '\x1f';
        uVar2 = uRam800582ba;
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


FUNCTION 801e1de0 FUN_801e1de0

void FUN_801e1de0(int param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  *(int *)(param_2 + 0x14) = (int)((uint)*(ushort *)(param_1 + 0x3ec) << 0x10) >> 0x11;
  uVar2 = 0;
  *(int *)(param_2 + 0x18) = (int)((uint)*(ushort *)(param_1 + 0x3ee) << 0x10) >> 0x11;
  *(int *)(param_2 + 0x1c) = (int)((uint)*(ushort *)(param_1 + 0x3f0) << 0x10) >> 0x11;
  do {
    uVar1 = (uint)*(byte *)(param_3 + uVar2);
    if ((uVar1 != 0xff) && (*(int *)(param_1 + (uVar1 + 1) * 0xc + 0x180) != 0)) {
      func_0x8001ded8(param_1 + uVar1 * 8 + 0x3f4,param_2);
    }
    uVar2 = uVar2 + 1;
    param_2 = param_2 + 0x20;
  } while (uVar2 < 0x1e);
  return;
}


FUNCTION 801e1eb8 FUN_801e1eb8

void FUN_801e1eb8(void)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  short sStack_30;
  short sStack_2e;
  undefined2 uStack_2c;
  undefined2 uStack_2a;
  
  uVar7 = 0;
  iVar8 = 0;
  do {
    uVar4 = 0;
    iVar6 = 0x1c;
    do {
      iVar2 = uVar4 + uVar7 * 4;
      pbVar5 = (byte *)(iVar2 + -0x7fe1b994);
      pbVar3 = (byte *)(iVar2 + -0x7fe1b99c);
      bVar1 = *pbVar3;
      if (*pbVar5 != bVar1) {
        uStack_2c = 2;
        uStack_2a = 10;
        sStack_30 = sRam800582fc + (ushort)bVar1 * 2 + 0x1a;
        sStack_2e = sRam800582fe + 0x10;
        func_0x8004d044(&sStack_30,sRam800582fc + iVar6 + iVar8,sRam800582fe + 3);
        *pbVar5 = *pbVar3;
      }
      uVar4 = uVar4 + 1;
      iVar6 = iVar6 + 2;
    } while (uVar4 < 4);
    uVar7 = uVar7 + 1;
    iVar8 = iVar8 + 0xc;
  } while (uVar7 < 2);
  return;
}


FUNCTION 801e1fe0 FUN_801e1fe0

void FUN_801e1fe0(void)

{
  uint uVar1;
  char *pcVar2;
  char *pcVar3;
  short sStack_20;
  short sStack_1e;
  undefined2 uStack_1c;
  undefined2 uStack_1a;
  
  uVar1 = 0;
  pcVar3 = (char *)0x801e4678;
  pcVar2 = (char *)0x801e4674;
  do {
    if (*pcVar3 != *pcVar2) {
      sStack_20 = sRam800583e4;
      sStack_1e = sRam800583e6;
      if (*pcVar2 == '\0') {
        sStack_20 = sRam800582c4;
        sStack_1e = sRam800582c6 + 0xb;
      }
      sStack_1e = sStack_1e + (short)uVar1;
      uStack_1c = 0x10;
      uStack_1a = 1;
      func_0x8004d044(&sStack_20,(int)sRam800582c4,(int)sRam800582c6 + uVar1 + 7);
      *pcVar3 = *pcVar2;
    }
    pcVar3 = pcVar3 + 1;
    uVar1 = uVar1 + 1;
    pcVar2 = pcVar2 + 1;
  } while (uVar1 < 4);
  return;
}


FUNCTION 801e20b8 FUN_801e20b8

void FUN_801e20b8(int param_1,int param_2,short *param_3)

{
  int in_v0;
  int iVar1;
  int iVar2;
  
  iVar1 = *(short *)(in_v0 + 0x58) * param_1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xff;
  }
  iVar2 = *(short *)(in_v0 + 0x60) * param_2;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xff;
  }
  *param_3 = *(short *)(in_v0 + 0x70) + (short)((uint)iVar1 >> 8) + (short)((uint)iVar2 >> 8);
  param_1 = *(short *)(in_v0 + 0x5a) * param_1;
  if (param_1 < 0) {
    param_1 = param_1 + 0xff;
  }
  param_2 = *(short *)(in_v0 + 0x62) * param_2;
  if (param_2 < 0) {
    param_2 = param_2 + 0xff;
  }
  param_3[1] = *(short *)(in_v0 + 0x72) + (short)((uint)param_1 >> 8) + (short)((uint)param_2 >> 8);
  return;
}


FUNCTION 801e2164 FUN_801e2164

void FUN_801e2164(void)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  byte bVar3;
  ushort uVar4;
  char cVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined2 *puVar12;
  ushort *puVar13;
  uint *puVar14;
  uint uVar15;
  byte *pbVar16;
  char cVar17;
  short sVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  undefined2 uStack_190;
  undefined2 uStack_18e;
  undefined2 uStack_18c;
  int iStack_188;
  int iStack_184;
  int iStack_180;
  int iStack_178;
  int iStack_174;
  undefined4 uStack_170;
  short asStack_168 [4];
  short asStack_160 [4];
  short asStack_158 [4];
  short sStack_150;
  short sStack_14e;
  short sStack_148;
  short sStack_146;
  ushort uStack_140;
  short sStack_13e;
  ushort auStack_138 [5];
  short sStack_12e;
  ushort uStack_128;
  short sStack_126;
  short sStack_120;
  short sStack_11e;
  short sStack_118;
  short sStack_116;
  short sStack_110;
  short sStack_10e;
  short sStack_108;
  short sStack_106;
  uint auStack_100 [28];
  uint auStack_90 [24];
  undefined1 auStack_30 [4];
  undefined1 auStack_2c [4];
  
  if (*(int *)(*(int *)(iRam800979d4 + 0xc) + 0xf0) != 0) {
    FUN_80015c44(0x801e417c,(uint)bRam801e414e,
                 *(undefined4 *)((uint)bRam801e414e * 4 + *(int *)(iRam800979d4 + 0x70)),
                 uRam801e414c >> 1);
    FUN_801e1de0(0x801e417c,*(undefined4 *)(iRam800979d4 + 0x10),0x801e415c);
    uRam801e414c = uRam801e414c + sRam800774e8;
    iVar8 = *(int *)(iRam800979d4 + 0x74);
    if ((uint)*(ushort *)((uint)bRam801e414e * 2 + iVar8) << 1 <= (uint)uRam801e414c) {
      do {
        uVar6 = (uint)bRam801e414e;
        bRam801e414e = bRam80068714;
        uRam801e414c = uRam801e414c + *(short *)(uVar6 * 2 + iVar8) * -2;
      } while ((uint)*(ushort *)((uint)bRam80068714 * 2 + iVar8) << 1 <= (uint)uRam801e414c);
    }
  }
  if ((byte)uRam800774dc >> 6 == 0) {
    if (iRam801e3f28 == 0) {
      uVar6 = func_0x800500fc();
      uRam801e4664 = *(undefined4 *)((uVar6 & 3) * 4 + -0x7fe1c0e8);
      uVar6 = func_0x800500fc();
      uRam801e4668 = *(undefined4 *)((uVar6 & 3) * 4 + -0x7fe1c0e8);
    }
    iRam801e3f28 = 1;
  }
  else {
    iVar8 = func_0x800500fc();
    uRam801e4664 = CONCAT31(uRam801e4664._1_3_,(char)iVar8 + (char)(iVar8 / 10) * -10);
    iVar8 = func_0x800500fc();
    uRam801e4664._0_2_ = CONCAT11((char)iVar8 + (char)(iVar8 / 10) * -10,(undefined1)uRam801e4664);
    iVar8 = func_0x800500fc();
    uRam801e4664._0_3_ = CONCAT12((char)iVar8 + (char)(iVar8 / 10) * -10,(undefined2)uRam801e4664);
    iVar8 = func_0x800500fc();
    uRam801e4664 = CONCAT13((char)iVar8 + (char)(iVar8 / 10) * -10,(undefined3)uRam801e4664);
    iVar8 = func_0x800500fc();
    uRam801e4668 = CONCAT31(uRam801e4668._1_3_,(char)iVar8 + (char)(iVar8 / 10) * -10);
    iVar8 = func_0x800500fc();
    uRam801e4668._0_2_ = CONCAT11((char)iVar8 + (char)(iVar8 / 10) * -10,(undefined1)uRam801e4668);
    iVar8 = func_0x800500fc();
    uRam801e4668._0_3_ = CONCAT12((char)iVar8 + (char)(iVar8 / 10) * -10,(undefined2)uRam801e4668);
    iVar8 = func_0x800500fc();
    iRam801e3f28 = 0;
    uRam801e4668 = CONCAT13((char)iVar8 + (char)(iVar8 / 10) * -10,(undefined3)uRam801e4668);
  }
  FUN_801e1eb8();
  iVar8 = *(int *)(iRam800979d4 + 0xc);
  func_0x8001ded8(iVar8 + 0x1300,*(undefined4 *)(iVar8 + 0x1328));
  iVar7 = (int)*(short *)((uRam800774dc & 0x7f) * 0x40 + -0x7ffae48c);
  iVar9 = iVar7 + -0x1000;
  if (iVar9 < 0) {
    iVar9 = iVar7 + -0xff9;
  }
  FUN_8004bf7c(iVar9 >> 3,*(undefined4 *)(iVar8 + 0x1328));
  iVar8 = *(int *)(iRam800979d4 + 0xc);
  func_0x8001ded8(iVar8 + 0x1500,*(undefined4 *)(iVar8 + 0x1528));
  iVar7 = (int)*(short *)((uRam800774dc & 0x7f) * 0x40 + -0x7ffae48c);
  iVar9 = iVar7 + -0x1000;
  if (iVar9 < 0) {
    iVar9 = iVar7 + -0xff9;
  }
  FUN_8004bf7c(iVar9 >> 3,*(undefined4 *)(iVar8 + 0x1528));
  iVar8 = *(int *)(iRam800979d4 + 0xc);
  func_0x8001ded8(iVar8 + 0x1700,*(undefined4 *)(iVar8 + 0x1728));
  iVar7 = (int)*(short *)((uRam800774dc & 0x7f) * 0x40 + -0x7ffae48c);
  if (iVar7 < 0) {
    iVar7 = iVar7 + 7;
  }
  FUN_8004bf7c(iVar7 >> 3,*(undefined4 *)(iVar8 + 0x1728));
  iVar8 = *(int *)(iRam800979d4 + 0xc);
  func_0x8001ded8(iVar8 + 0x1900,*(undefined4 *)(iVar8 + 0x1928));
  iVar7 = (int)*(short *)((uRam800774dc & 0x7f) * 0x40 + -0x7ffae48c);
  if (iVar7 < 0) {
    iVar7 = iVar7 + 7;
  }
  uVar6 = 0;
  FUN_8004bf7c(iVar7 >> 3,*(undefined4 *)(iVar8 + 0x1928));
  iVar8 = *(int *)(*(int *)(iRam800979d4 + 0xc) + 0x1ddc);
  do {
    iVar9 = uVar6 * 8;
    iVar7 = *(short *)(iVar9 + *(int *)(iVar8 + 4)) * 0x600;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    uStack_190 = (undefined2)(iVar7 >> 0xc);
    iVar7 = *(short *)(iVar9 + *(int *)(iVar8 + 4) + 2) * 0x600;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    uStack_18e = (undefined2)(iVar7 >> 0xc);
    iVar7 = *(short *)(iVar9 + *(int *)(iVar8 + 4) + 4) * 0x600;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    uStack_18c = (undefined2)(iVar7 >> 0xc);
    cVar5 = cRam80058342;
    cVar17 = cRam80058343;
    sVar18 = sRam80058348;
    if (uVar6 < 3) {
      if (uVar6 == 0) {
LAB_801e26d8:
        uVar19 = 0x18;
        uVar20 = 0x30;
        iVar7 = iRam800774e4 + -0x80;
        cVar5 = cRam80058342 + '(';
        sVar18 = sRam80058348 + 0x40;
      }
      else {
        uVar19 = 0x28;
        uVar20 = 0x20;
        iVar7 = iRam800774e4 + -0x80;
      }
    }
    else {
      if (uVar6 == 3) goto LAB_801e26d8;
      uVar19 = 0x28;
      uVar20 = 0x18;
      cVar17 = cRam80058343 + ' ';
      iVar7 = iRam800774e4 + -0x70;
    }
    uVar6 = uVar6 + 1;
    FUN_80036610(0x80,0x80,0x80,&uStack_190,cVar5,cVar17,sVar18,uVar19,uVar20,uRam8005834a,0x40,0,
                 iVar7);
    if (3 < uVar6) {
      bVar3 = (byte)uRam800774dc >> 6;
      uRam801e4674 = bVar3 == 0;
      uRam801e4675 = bVar3 == 1;
      uRam801e4676 = bVar3 == 2;
      uRam801e4677 = bVar3 == 3;
      FUN_801e1fe0();
      FUN_801e1920();
      func_0x8004affc(0x800613e8);
      func_0x8004b08c(0x800613e8);
      iVar8 = func_0x8004c45c((int)sRam800613f8,(int)sRam800613f4);
      iVar8 = -(iVar8 + 0x600U & 0xfff);
      iStack_188 = (int)sRam800613f4;
      iStack_180 = (int)sRam800613f8;
      iStack_184 = 0;
      uVar6 = iVar8 / 2 & 0x1ff;
      func_0x8004a5bc(&iStack_188,&iStack_188);
      asStack_158[1] = 0x1000;
      asStack_168[1] = 0;
      asStack_160[1] = 0;
      asStack_168[0] = (short)iStack_188 * 4;
      asStack_168[2] = (short)iStack_180 * 4;
      asStack_160[0] = asStack_168[0] + sRam800613e8;
      asStack_160[2] = asStack_168[2] + sRam800613ec;
      asStack_158[0] = asStack_168[0];
      asStack_158[2] = asStack_168[2];
      func_0x8004b4ac(asStack_168,asStack_160,asStack_158,&sStack_150,&sStack_148,&uStack_140,
                      auStack_30,auStack_2c);
      iStack_180 = 0;
      iStack_188 = (int)sStack_148 - (int)sStack_150;
      iStack_184 = (int)sStack_146 - (int)sStack_14e;
      func_0x8004a5bc(&iStack_188,&iStack_188);
      uStack_170 = 0;
      iStack_178 = (int)(short)uStack_140 - (int)sStack_150;
      iStack_174 = (int)sStack_13e - (int)sStack_14e;
      func_0x8004a5bc(&iStack_178,&iStack_178);
      iVar7 = iStack_178;
      if (iStack_178 < 0) {
        iVar7 = iStack_178 + 0x1f;
      }
      iVar9 = iStack_174;
      if (iStack_174 < 0) {
        iVar9 = iStack_174 + 0x1f;
      }
      iVar10 = iStack_184 * uVar6;
      sStack_150 = (sStack_150 - (short)(iVar7 >> 5)) + (short)((int)(iStack_188 * uVar6) / 0xa00);
      if (iVar10 < 0) {
        iVar10 = iVar10 + 0xfff;
      }
      sStack_14e = (sStack_14e - (short)(iVar9 >> 5)) + (short)(iVar10 >> 0xc);
      sStack_148 = sStack_150 + (short)(iStack_188 / 10);
      iVar7 = iStack_184;
      if (iStack_184 < 0) {
        iVar7 = iStack_184 + 0xf;
      }
      sStack_146 = sStack_14e + (short)(iVar7 >> 4);
      uStack_140 = sStack_150 + (short)(iStack_178 / 10);
      iVar7 = iStack_174;
      if (iStack_174 < 0) {
        iVar7 = iStack_174 + 0xf;
      }
      uVar6 = 0xfffffffc;
      sStack_13e = sStack_14e + (short)(iVar7 >> 4);
      auStack_138[0] = sStack_148 - sStack_150;
      auStack_138[1] = sStack_146 - sStack_14e;
      auStack_138[4] = sStack_150 - uStack_140;
      sStack_12e = sStack_14e - sStack_13e;
      uStack_128 = uStack_140;
      sStack_126 = sStack_13e;
      do {
        if (iVar8 + 0xed0U < 0xa21) {
          iVar7 = (uint)uStack_128 + (int)(short)auStack_138[0] * uVar6;
          sStack_11e = sStack_126 + auStack_138[1] * (short)uVar6;
          sStack_116 = sStack_11e + auStack_138[1];
          iVar11 = iVar7 + (uint)auStack_138[0];
          sStack_120 = (short)iVar7;
          sStack_118 = (short)iVar11;
          sStack_10e = sStack_11e + sStack_12e;
          sStack_106 = sStack_10e + auStack_138[1];
          iVar10 = iVar7 + (uint)auStack_138[4];
          iVar9 = iVar10 + (uint)auStack_138[0];
          sStack_110 = (short)iVar10;
          sStack_108 = (short)iVar9;
          if (((((((-1 < iVar7 * 0x10000) || (-1 < iVar11 * 0x10000)) || (-1 < iVar10 * 0x10000)) ||
                (-1 < iVar9 * 0x10000)) &&
               (((-1 < sStack_11e || (-1 < sStack_116)) || ((-1 < sStack_10e || (-1 < sStack_106))))
               )) && ((((short)iVar7 < 0x200 || (sStack_118 < 0x200)) ||
                      (((short)iVar10 < 0x200 || (sStack_108 < 0x200)))))) &&
             ((((sStack_11e < 0xf0 || (sStack_116 < 0xf0)) || (sStack_10e < 0xf0)) ||
              (sStack_106 < 0xf0)))) {
            if ((uVar6 & 1) == 0) {
              uVar15 = 0;
              puVar12 = (undefined2 *)0x801e3f2c;
              puVar14 = auStack_100;
              do {
                uVar2 = *puVar12;
                puVar1 = puVar12 + 1;
                puVar12 = puVar12 + 2;
                uVar15 = uVar15 + 1;
                FUN_801e20b8(uVar2,*puVar1,puVar14);
                puVar14 = puVar14 + 1;
              } while (uVar15 < 0x1b);
              uVar15 = 0;
              puVar13 = (ushort *)0x801e3fd4;
              pbVar16 = (byte *)0x801e3fc0;
              do {
                puVar14 = puRam80056d48;
                puRam80056d48 = puRam80056d48 + 10;
                func_0x8004fb0c(puVar14);
                *(undefined1 *)(puVar14 + 1) = 0x80;
                *(undefined1 *)((int)puVar14 + 5) = 0x80;
                *(undefined1 *)((int)puVar14 + 6) = 0x80;
                uVar4 = puVar13[1];
                *(char *)(puVar14 + 7) = (char)uVar4;
                *(char *)(puVar14 + 3) = (char)uVar4;
                uVar4 = puVar13[2];
                *(char *)((int)puVar14 + 0x15) = (char)uVar4;
                *(char *)((int)puVar14 + 0xd) = (char)uVar4;
                *(ushort *)((int)puVar14 + 0xe) =
                     *(short *)((uint)*pbVar16 * 0x30 + -0x7ffa7bf8) + (ushort)pbVar16[1] * 0x40;
                cVar5 = (char)puVar14[3] + (char)puVar13[3] + -1;
                *(char *)(puVar14 + 9) = cVar5;
                *(char *)(puVar14 + 5) = cVar5;
                cVar5 = *(char *)((int)puVar14 + 0xd) + (char)puVar13[4] + -1;
                *(char *)((int)puVar14 + 0x25) = cVar5;
                *(char *)((int)puVar14 + 0x1d) = cVar5;
                iVar7 = uVar15 * 4;
                *(undefined2 *)((int)puVar14 + 0x16) =
                     *(undefined2 *)((uint)*puVar13 * 0x30 + -0x7ffa7bf6);
                puVar14[2] = auStack_100[*(byte *)(iVar7 + -0x7fe1c068)];
                puVar14[4] = auStack_100[*(byte *)(iVar7 + -0x7fe1c067)];
                pbVar16 = pbVar16 + 2;
                puVar14[6] = auStack_100[*(byte *)(iVar7 + -0x7fe1c066)];
                uVar15 = uVar15 + 1;
                puVar14[8] = auStack_100[*(byte *)(iVar7 + -0x7fe1c065)];
                iVar7 = iRam800774e4;
                *puVar14 = *puVar14 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
                *(uint *)(iVar7 + 0x3ffc) =
                     *(uint *)(iVar7 + 0x3ffc) & 0xff000000 | (uint)puVar14 & 0xffffff;
                puVar13 = puVar13 + 5;
              } while (uVar15 < 10);
            }
            else {
              uVar15 = 0;
              puVar12 = (undefined2 *)0x801e4038;
              puVar14 = auStack_90;
              do {
                uVar2 = *puVar12;
                puVar1 = puVar12 + 1;
                puVar12 = puVar12 + 2;
                uVar15 = uVar15 + 1;
                FUN_801e20b8(uVar2,*puVar1,puVar14);
                puVar14 = puVar14 + 1;
              } while (uVar15 < 0x18);
              uVar15 = 0;
              puVar13 = (ushort *)0x801e40d0;
              pbVar16 = (byte *)0x801e40bc;
              do {
                puVar14 = puRam80056d48;
                puRam80056d48 = puRam80056d48 + 10;
                func_0x8004fb0c(puVar14);
                *(undefined1 *)(puVar14 + 1) = 0x80;
                *(undefined1 *)((int)puVar14 + 5) = 0x80;
                *(undefined1 *)((int)puVar14 + 6) = 0x80;
                uVar4 = puVar13[1];
                *(char *)(puVar14 + 7) = (char)uVar4;
                *(char *)(puVar14 + 3) = (char)uVar4;
                cVar5 = cRam80058403 + (char)puVar13[2];
                *(char *)((int)puVar14 + 0x15) = cVar5;
                *(char *)((int)puVar14 + 0xd) = cVar5;
                *(ushort *)((int)puVar14 + 0xe) =
                     *(short *)((uint)*pbVar16 * 0x30 + -0x7ffa7bf8) + (ushort)pbVar16[1] * 0x40;
                cVar5 = (char)puVar14[3] + (char)puVar13[3] + -1;
                *(char *)(puVar14 + 9) = cVar5;
                *(char *)(puVar14 + 5) = cVar5;
                cVar5 = *(char *)((int)puVar14 + 0xd) + (char)puVar13[4] + -1;
                *(char *)((int)puVar14 + 0x25) = cVar5;
                *(char *)((int)puVar14 + 0x1d) = cVar5;
                iVar7 = uVar15 * 4;
                *(undefined2 *)((int)puVar14 + 0x16) =
                     *(undefined2 *)((uint)*puVar13 * 0x30 + -0x7ffa7bf6);
                puVar14[2] = auStack_90[*(byte *)(iVar7 + -0x7fe1bf68)];
                puVar14[4] = auStack_90[*(byte *)(iVar7 + -0x7fe1bf67)];
                pbVar16 = pbVar16 + 2;
                puVar14[6] = auStack_90[*(byte *)(iVar7 + -0x7fe1bf66)];
                uVar15 = uVar15 + 1;
                puVar14[8] = auStack_90[*(byte *)(iVar7 + -0x7fe1bf65)];
                iVar7 = iRam800774e4;
                *puVar14 = *puVar14 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3ffc) & 0xffffff;
                *(uint *)(iVar7 + 0x3ffc) =
                     *(uint *)(iVar7 + 0x3ffc) & 0xff000000 | (uint)puVar14 & 0xffffff;
                puVar13 = puVar13 + 5;
              } while (uVar15 < 9);
            }
          }
        }
        uVar6 = uVar6 + 1;
        iVar8 = iVar8 + -0x7d;
      } while ((int)uVar6 < 2);
      if (bRam80068714 == 2) {
        auStack_138[0] = 0x30b0;
        auStack_138[1] = -0x7fe2;
        auStack_138[2] = 0x3118;
        auStack_138[3] = 0x801e;
        (**(code **)(auStack_138 + (uint)bRam800674a4 * 2))();
      }
      func_0x8002a2b8();
      return;
    }
  } while( true );
}


FUNCTION 801e30b0 FUN_801e30b0

void FUN_801e30b0(void)

{
  code *apcStack_18 [4];
  
  apcStack_18[0] = (code *)0x801e3120;
  apcStack_18[1] = FUN_801e326c;
  apcStack_18[2] = FUN_801e3524;
  apcStack_18[3] = FUN_801e3824;
  (*apcStack_18[sRam801e47c0])();
  return;
}


FUNCTION 801e3130 FUN_801e3130

void FUN_801e3130(int param_1)

{
  bool bVar1;
  int in_v0;
  int iVar2;
  int iVar3;
  int in_v1;
  short sVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = (in_v1 + in_v0) * 0x10000 >> 0x10;
  *(short *)(param_1 + 0x47c2) = (short)(in_v1 + in_v0);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1f;
  }
  iVar6 = 8 - (iVar2 >> 5);
  bVar1 = 0 < iVar6;
  iVar2 = 1;
  if (!bVar1) {
    iVar6 = 0;
    *(undefined2 *)(param_1 + 0x47c2) = 0;
    sRam801e47c0 = sRam801e47c0 + 1;
  }
  iVar5 = 0;
  do {
    sVar4 = (short)(((uint)*(ushort *)(iVar5 + -0x7fe1b94c) + iRam800774e8 * 0x100) * 0x10000 >>
                   0x10) * (ushort)bVar1;
    *(short *)(iVar5 + -0x7fe1b94c) = sVar4;
    iVar3 = func_0x80049e1c((int)sVar4);
    iVar3 = *(int *)(iVar2 * 0x10 + *(int *)(iRam800979d4 + 0x18)) * 0x1000 +
            iVar3 * iVar6 * iVar2 * 4;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    *(int *)(iVar2 * 0x20 + *(int *)(iRam800979d4 + 0x14) + 0x14) = iVar3 >> 0xc;
    iVar2 = iVar2 + 1;
    iVar5 = iVar5 + 0x2c;
  } while (iVar2 < 8);
  return;
}


FUNCTION 801e326c FUN_801e326c

void FUN_801e326c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar1 = (uint)uRam801e47c6 + iRam800774e8 * 0x30;
  uRam801e47c6 = (ushort)iVar1;
  if (0x7ff < iVar1 * 0x10000 >> 0x10) {
    uRam801e47c6 = 0;
    sRam801e47c0 = sRam801e47c0 + 1;
  }
  iVar7 = 0x2c;
  iVar1 = 2;
  do {
    iVar3 = iVar1;
    iVar1 = func_0x80049e1c((int)(short)uRam801e47c6);
    iVar6 = iVar3 * 0x10;
    iVar1 = *(int *)(iVar7 + -0x7fe1b964) * 0x1000 + iVar1 * 0x600;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar4 = (int)(short)uRam801e47c6;
    *(int *)(iVar6 + *(int *)(iRam800979d4 + 0x1c)) = iVar1 >> 0xc;
    iVar1 = func_0x80049e1c(iVar4);
    iVar1 = *(int *)(iVar7 + -0x7fe1b960) * 0x1000 + iVar1 * -0x300;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar4 = (int)(short)uRam801e47c6;
    *(int *)(iVar6 + *(int *)(iRam800979d4 + 0x1c) + 4) = iVar1 >> 0xc;
    iVar1 = func_0x80049e1c(iVar4);
    iVar4 = iRam800979d4;
    iVar1 = *(int *)(iVar7 + -0x7fe1b95c) * 0x1000 + iVar1 * 0x600;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    *(int *)(iVar6 + *(int *)(iRam800979d4 + 0x1c) + 8) = iVar1 >> 0xc;
    iVar2 = iVar6 + *(int *)(iVar4 + 0x18);
    iVar1 = iVar3 + 1;
    iVar5 = iVar3 * 0x20 + *(int *)(iVar4 + 0x14);
    *(int *)(iVar5 + 0x38) =
         *(int *)(iVar5 + 0x18) +
         ((*(int *)(iVar2 + 0x14) - *(int *)(iVar2 + 4)) *
         *(int *)(iVar6 + *(int *)(iVar4 + 0x1c) + 4)) / 0x600;
    iVar7 = iVar7 + 0x2c;
  } while (iVar1 < 7);
  iVar7 = func_0x80049e1c((int)(short)uRam801e47c6);
  iVar3 = iVar3 * 0x2c;
  iVar1 = iVar1 * 0x10;
  iVar7 = *(int *)(iVar3 + -0x7fe1b964) * 0x1000 + iVar7 * 0x600;
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  iVar6 = (int)(short)uRam801e47c6;
  *(int *)(iVar1 + *(int *)(iRam800979d4 + 0x1c)) = iVar7 >> 0xc;
  iVar7 = func_0x80049e1c(iVar6);
  iVar7 = *(int *)(iVar3 + -0x7fe1b960) * 0x1000 + iVar7 * -0x300;
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  iVar6 = (int)(short)uRam801e47c6;
  *(int *)(iVar1 + *(int *)(iRam800979d4 + 0x1c) + 4) = iVar7 >> 0xc;
  iVar7 = func_0x80049e1c(iVar6);
  iVar7 = *(int *)(iVar3 + -0x7fe1b95c) * 0x1000 + iVar7 * 0x600;
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  *(int *)(iVar1 + *(int *)(iRam800979d4 + 0x1c) + 8) = iVar7 >> 0xc;
  return;
}


FUNCTION 801e3524 FUN_801e3524

void FUN_801e3524(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int aiStack_38 [4];
  
  aiStack_38[0] = iRam801e17b4;
  aiStack_38[1] = uRam801e17b8;
  aiStack_38[2] = uRam801e17bc;
  iVar1 = (uint)uRam801e47c6 + iRam800774e8 * 0x30;
  uRam801e47c6 = (ushort)iVar1;
  iVar4 = 2;
  if (0x3ff < iVar1 * 0x10000 >> 0x10) {
    uRam801e47c6 = 0x400;
    sRam801e47c0 = sRam801e47c0 + 1;
  }
  iVar5 = 0x24;
  iVar1 = 0x2c;
  do {
    iVar2 = func_0x80049e1c((int)(short)uRam801e47c6);
    iVar2 = iVar2 * aiStack_38[sRam801e47c8] * -0x40 * (iVar4 + -1);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    *(short *)(iVar1 + -0x7fe1b950) = (short)(iVar2 >> 0xc);
    FUN_801e375c(iVar4);
    iVar2 = func_0x80049e1c((int)(short)uRam801e47c6);
    iVar2 = *(int *)(iVar4 * 0x10 + *(int *)(iRam800979d4 + 0x18)) * 0x1000 +
            iVar2 * aiStack_38[sRam801e47c8] * 0x14 * (iVar4 + -1) * 4;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    iVar3 = (int)(short)uRam801e47c6;
    *(int *)(iVar4 * 0x20 + *(int *)(iRam800979d4 + 0x14) + 0x14) = iVar2 >> 0xc;
    iVar2 = func_0x80049e1c(iVar3);
    iVar2 = *(int *)(iVar4 * 0x10 + *(int *)(iRam800979d4 + 0x18) + 4) * 0x1000 + iVar2 * iVar5 * 4;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    *(int *)(iVar4 * 0x20 + *(int *)(iRam800979d4 + 0x14) + 0x18) = iVar2 >> 0xc;
    iVar5 = iVar5 + 0x24;
    iVar4 = iVar4 + 1;
    iVar1 = iVar1 + 0x2c;
  } while (iVar4 < 8);
  return;
}


FUNCTION 801e375c FUN_801e375c

void FUN_801e375c(int param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uStack_18;
  undefined2 uStack_16;
  short sStack_14;
  
  iVar1 = (param_1 + -1) * 0x2c;
  uStack_18 = *(undefined2 *)(iVar1 + -0x7fe1b954);
  *(short *)(iVar1 + -0x7fe1b94c) = *(short *)(iVar1 + -0x7fe1b94c) + (short)uRam800774e8 * 0x100;
  uStack_16 = *(undefined2 *)(iVar1 + -0x7fe1b952);
  iVar2 = func_0x80049e1c((int)*(short *)(iVar1 + -0x7fe1b94c));
  iVar2 = iVar2 * (param_1 + -1) * 0x20;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  sStack_14 = *(short *)(iVar1 + -0x7fe1b950) + (short)(iVar2 >> 0xc);
  func_0x8004ba5c(&uStack_18,*(int *)(iRam800979d4 + 0x14) + param_1 * 0x20);
  return;
}


FUNCTION 801e3824 FUN_801e3824

void FUN_801e3824(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int aiStack_28 [4];
  
  iVar3 = iRam800979d4;
  aiStack_28[0] = iRam801e17b4;
  aiStack_28[1] = uRam801e17b8;
  aiStack_28[2] = uRam801e17bc;
  iVar2 = (uint)uRam801e47c6 + iRam800774e8 * 0xc0;
  uRam801e47c6 = (ushort)iVar2;
  bVar1 = 0x7ff < iVar2 * 0x10000 >> 0x10;
  if (bVar1) {
    iVar2 = (int)(short)uRam801e47c4;
    *(undefined2 *)((iVar2 + -1) * 0x2c + -0x7fe1b950) = 0;
    func_0x8004ba5c(iVar2 * 0x2c + -0x7fe1b980,*(int *)(iVar3 + 0x14) + iVar2 * 0x20);
    uRam801e47c6 = 0;
  }
  iVar3 = func_0x80049e1c((int)(short)uRam801e47c6);
  iVar3 = iVar3 * aiStack_28[sRam801e47c8] * -0x40 * ((short)uRam801e47c4 + -1);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  iVar2 = (int)(short)uRam801e47c6;
  *(short *)(((short)uRam801e47c4 + -1) * 0x2c + -0x7fe1b950) = (short)(iVar3 >> 0xc);
  iVar3 = func_0x80049e1c(iVar2);
  iVar2 = (int)(short)uRam801e47c4;
  iVar3 = *(int *)(iVar2 * 0x10 + *(int *)(iRam800979d4 + 0x18)) * 0x1000 +
          iVar3 * aiStack_28[sRam801e47c8] * 0x14 * (iVar2 + -1) * 4;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  iVar5 = (int)(short)uRam801e47c6;
  *(int *)(iVar2 * 0x20 + *(int *)(iRam800979d4 + 0x14) + 0x14) = iVar3 >> 0xc;
  iVar3 = func_0x80049e1c(iVar5);
  iVar2 = (int)(short)uRam801e47c4;
  iVar3 = *(int *)(iVar2 * 0x10 + *(int *)(iRam800979d4 + 0x18) + 4) * 0x1000 +
          iVar3 * (iVar2 + -1) * 0x24 * 4;
  uVar4 = (uint)uRam801e47c4;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  *(int *)(iVar2 * 0x20 + *(int *)(iRam800979d4 + 0x14) + 0x18) = iVar3 >> 0xc;
  uRam801e47c4 = (ushort)(uVar4 + bVar1);
  uRam801e47c6 = uRam801e47c6 + (ushort)bVar1 * 0x400;
  for (iVar3 = (int)((uVar4 + bVar1) * 0x10000) >> 0x10; iVar3 < 8; iVar3 = iVar3 + 1) {
    FUN_801e375c(iVar3);
  }
  if (7 < (short)uRam801e47c4) {
    FUN_801e3c7c();
    iVar3 = sRam801e47c8 + 1;
    sRam801e47c8 = (short)iVar3 +
                   ((short)((ulonglong)((longlong)iVar3 * 0x55555556) >> 0x20) -
                   (short)(iVar3 >> 0x1f)) * -3;
  }
  return;
}


FUNCTION 801e3b38 FUN_801e3b38

void FUN_801e3b38(undefined4 param_1)

{
  int iVar1;
  undefined1 *puVar2;
  uint uVar3;
  uint uVar4;
  
  func_0x8002aca0(0x801e3e58,0x801e3e64,0x801e3ec4);
  puVar2 = (undefined1 *)0x801e415c;
  uVar3 = 0;
  do {
    *puVar2 = 0xff;
    uVar4 = uVar3 + 1;
    puVar2 = (undefined1 *)(uVar3 + 0x801e415d);
    uVar3 = uVar4;
  } while (uVar4 < 0x1e);
  func_0x801e1d88(0x801e415c);
  uRam801e417c = 0;
  FUN_801e3c7c();
  iVar1 = iRam800979d4;
  uRam801e47c8 = 0;
  uRam801e4664 = 0;
  uRam801e4668 = 0;
  uRam801e466c = 0;
  uRam801e4670 = 0;
  uRam801e4674 = 0;
  uRam801e4678 = 0;
  if (((*(char *)(iRam80069390 + 2) == '\r') && (*(char *)(iRam80069390 + 4) == '\0')) ||
     ((*(char *)(iRam80069398 + 2) == '\r' && (*(char *)(iRam80069398 + 4) == '\0')))) {
    *(undefined4 *)(*(int *)(iRam800979d4 + 0xc) + 0xf0) = 0;
    *(undefined4 *)(*(int *)(iVar1 + 0xc) + 0xe8) = 0;
  }
  uRam801e414c = 0;
  uRam801e414e = 0;
  FUN_801e1c14(param_1);
  return;
}


FUNCTION 801e3c7c FUN_801e3c7c

void FUN_801e3c7c(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = 1;
  iVar9 = 0;
  do {
    uVar4 = uRam801e4134;
    uVar3 = uRam801e4130;
    iVar1 = iRam800979d4;
    iVar6 = iVar8 * 0x20;
    iVar7 = iVar8 * 0x10;
    puVar5 = (undefined4 *)(iVar6 + *(int *)(iRam800979d4 + 0x14));
    *puVar5 = uRam801e412c;
    puVar5[1] = uVar3;
    puVar5[2] = uVar4;
    uVar4 = uRam801e4140;
    uVar3 = uRam801e413c;
    puVar5[3] = uRam801e4138;
    puVar5[4] = uVar3;
    puVar5[5] = uVar4;
    uVar3 = uRam801e4148;
    puVar5[6] = uRam801e4144;
    puVar5[7] = uVar3;
    uVar4 = uRam801e4134;
    uVar3 = uRam801e4130;
    iVar2 = iRam800979d4;
    puVar5 = (undefined4 *)(iVar6 + *(int *)(iVar1 + 0x14));
    *puVar5 = uRam801e412c;
    puVar5[1] = uVar3;
    puVar5[2] = uVar4;
    uVar4 = uRam801e4140;
    uVar3 = uRam801e413c;
    puVar5[3] = uRam801e4138;
    puVar5[4] = uVar3;
    puVar5[5] = uVar4;
    uVar3 = uRam801e4148;
    puVar5[6] = uRam801e4144;
    puVar5[7] = uVar3;
    uVar4 = uRam801e4134;
    uVar3 = uRam801e4130;
    iVar1 = iRam800979d4;
    puVar5 = (undefined4 *)(iVar6 + *(int *)(iVar2 + 0x14));
    *puVar5 = uRam801e412c;
    puVar5[1] = uVar3;
    puVar5[2] = uVar4;
    uVar4 = uRam801e4140;
    uVar3 = uRam801e413c;
    puVar5[3] = uRam801e4138;
    puVar5[4] = uVar3;
    puVar5[5] = uVar4;
    uVar3 = uRam801e4148;
    puVar5[6] = uRam801e4144;
    puVar5[7] = uVar3;
    *(undefined4 *)(iVar6 + *(int *)(iVar1 + 0x14) + 0x14) =
         *(undefined4 *)(iVar7 + *(int *)(iVar1 + 0x18));
    *(undefined4 *)(iVar6 + *(int *)(iVar1 + 0x14) + 0x18) =
         *(undefined4 *)(iVar7 + *(int *)(iVar1 + 0x18) + 4);
    *(undefined4 *)(iVar6 + *(int *)(iVar1 + 0x14) + 0x1c) =
         *(undefined4 *)(iVar7 + *(int *)(iVar1 + 0x18) + 8);
    *(undefined4 *)(iVar7 + *(int *)(iVar1 + 0x1c)) = 0x600;
    *(undefined4 *)(iVar9 + -0x7fe1b964) = 0x600;
    iVar8 = iVar8 + 1;
    *(undefined4 *)(iVar7 + *(int *)(iVar1 + 0x1c) + 4) = 0x600;
    *(undefined4 *)(iVar9 + -0x7fe1b960) = 0x600;
    *(undefined4 *)(iVar7 + *(int *)(iVar1 + 0x1c) + 8) = 0x600;
    *(undefined4 *)(iVar9 + -0x7fe1b95c) = 0x600;
    *(undefined2 *)(iVar9 + -0x7fe1b94c) = 0;
    *(undefined2 *)(iVar9 + -0x7fe1b954) = 0;
    *(undefined2 *)(iVar9 + -0x7fe1b952) = 0;
    *(undefined2 *)(iVar9 + -0x7fe1b950) = 0;
    iVar9 = iVar9 + 0x2c;
  } while (iVar8 < 8);
  uRam801e47c0 = 0;
  uRam801e47c2 = 0;
  uRam801e47c4 = 2;
  uRam801e47c6 = 0;
  return;
}


