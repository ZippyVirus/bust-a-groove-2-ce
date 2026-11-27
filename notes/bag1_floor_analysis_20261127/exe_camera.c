==== FUNCTION 80016b10 .. 80016b7f
// callers: 8003043c 800314e4 80030c7c

void FUN_80016b10(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (*(int *)(param_1 + 0x14) != -0x80000000) {
      FUN_8001e0a8(param_2,param_1);
    }
    param_2 = param_2 + 0x20;
    uVar1 = uVar1 + 1;
    param_1 = param_1 + 0x20;
  } while (uVar1 < 0x1e);
  return;
}


==== FUNCTION 80016c1c .. 80016cd3
// callers: 800173ac 80017ec0 80018280 80018440 800184e8 80019400

void FUN_80016c1c(int *param_1)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = *param_1 - iRam80061418;
  iVar4 = param_1[2] - iRam80061420;
  iVar3 = param_1[1] - iRam8006141c;
  uVar2 = FUN_8004a48c(iVar5 * iVar5 + iVar4 * iVar4);
  sRam80061410 = FUN_8004c45c(iVar3,uVar2);
  sRam80061410 = -sRam80061410;
  sVar1 = FUN_8004c45c(iVar4,iVar5);
  sRam80061412 = 0x400 - sVar1;
  uRam80061414 = 0x800;
  return;
}


==== FUNCTION 80016ea8 .. 8001705b
// callers: 80017138 80017148 800171c4 80017bb8 80017c30 8001873c

void FUN_80016ea8(uint *param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  short *psVar6;
  uint uVar7;
  
  uRam800774e0 = *(ushort *)((int)param_1 + 2) & 0xfff;
  if ((*(ushort *)((int)param_1 + 2) & 0xfff) == 0) {
    uRam800774e0 = 0x180;
  }
  uVar7 = *param_1 >> 0x1e;
  if ((uVar7 & 1) == 0) {
    iRam80061398 = (int)(short)param_1[1];
    iRam8006139c = (int)*(short *)((int)param_1 + 6);
    iRam800613a0 = (int)(short)param_1[2];
    param_1 = (uint *)((int)param_1 + 10);
  }
  else {
    param_1 = param_1 + 1;
  }
  if (uVar7 == 1) {
    param_1 = param_1 + param_2 * 3;
    sVar1 = (short)*param_1;
    sVar2 = *(short *)((int)param_1 + 2);
    iRam80061420 = (int)(short)param_1[1];
    iRam80061398 = (int)*(short *)((int)param_1 + 6);
    iRam8006139c = (int)(short)param_1[2];
    iVar5 = -0x7ff9ec68;
    sVar3 = *(short *)((int)param_1 + 10);
  }
  else {
    if (uVar7 != 0) {
      if (uVar7 == 2) {
        param_1 = param_1 + param_2 * 2;
        sVar1 = (short)*param_1;
        sVar2 = *(short *)((int)param_1 + 2);
        sVar3 = (short)param_1[1];
        sVar4 = *(short *)((int)param_1 + 6);
      }
      else {
        psVar6 = (short *)((int)param_1 + param_2 * 0xe);
        sVar1 = *psVar6;
        sVar2 = psVar6[1];
        sVar3 = psVar6[2];
        iRam80061398 = (int)psVar6[3];
        iRam8006139c = (int)psVar6[4];
        iRam800613a0 = (int)psVar6[5];
        sVar4 = psVar6[6];
      }
      iRam80061420 = (int)sVar3;
      iRam8006141c = (int)sVar2;
      iRam80061418 = (int)sVar1;
      iRam80061438 = (int)sVar4;
      return;
    }
    psVar6 = (short *)((int)param_1 + param_2 * 6);
    sVar1 = *psVar6;
    sVar2 = psVar6[1];
    iVar5 = -0x7ff9ebe8;
    sVar3 = psVar6[2];
  }
  iRam8006141c = (int)sVar2;
  iRam80061418 = (int)sVar1;
  iRam80061438 = 0;
  *(int *)(iVar5 + 8) = (int)sVar3;
  return;
}


==== FUNCTION 8001705c .. 800173d3
// callers: 8001850c 80019710 80019858

void FUN_8001705c(ushort *param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  
  if (param_1 == (ushort *)0x0) {
    uVar3 = uRam80061358 & 0xfff;
    if ((uVar3 == 0) || (*puRam80061390 - 1 <= uRam80061358 >> 0xc)) {
      FUN_80016ea8(puRam80061390,uRam80061358 >> 0xc);
    }
    else {
      FUN_80016ea8(puRam80061390,uRam80061358 >> 0xc);
      iVar1 = iRam80061438;
      iStack_38 = iRam80061418;
      iStack_34 = iRam8006141c;
      iStack_30 = iRam80061420;
      uStack_2c = uRam80061424;
      iStack_28 = iRam80061398;
      iStack_24 = iRam8006139c;
      iStack_20 = iRam800613a0;
      uStack_1c = uRam800613a4;
      FUN_80016ea8(puRam80061390,(uRam80061358 >> 0xc) + 1);
      iVar2 = 0x1000 - uVar3;
      FUN_8004a7cc(&iStack_38,0x80061418,iVar2,uVar3,0x80061418);
      FUN_8004a7cc(&iStack_28,0x80061398,iVar2,uVar3,0x80061398);
      iRam80061438 = (int)(iVar1 * iVar2 + iRam80061438 * uVar3) >> 0xc;
    }
    uRam80061358 = uRam80061358 + iRam8006135c * iRam800774e8;
    if ((uint)*puRam80061390 <= uRam80061358 >> 0xc) {
      uRam80061408 = 0;
      puRam80061390 = (ushort *)0x0;
    }
    if (uRam8006136c != 0) {
      if ((uRam8006136c & 4) != 0) {
        iRam80061418 = -iRam80061418;
        iRam80061398 = -iRam80061398;
      }
      if ((uRam8006136c & 3) == 1) {
        iRam80061418 = iRam80061418 + iRam80061360;
        iRam8006141c = iRam8006141c + iRam80061364;
        iRam80061420 = iRam80061420 + iRam80061368;
        iRam80061398 = iRam80061398 + iRam80061360;
        iRam8006139c = iRam8006139c + iRam80061364;
        iRam800613a0 = iRam800613a0 + iRam80061368;
      }
      else if ((uRam8006136c & 3) == 2) {
        iRam80061418 = iRam80061418 + iRam80061360;
        iRam8006141c = iRam8006141c + iRam80061364;
        iRam80061420 = iRam80061420 + iRam80061368;
        iRam80061398 = iRam80061398 + iRam80061360;
        iRam800613a0 = iRam800613a0 + iRam80061368;
        iRam8006139c = iRam8006139c + iRam80061364 + iRam80061370;
      }
    }
    FUN_80016c1c(0x80061398);
  }
  else {
    uRam80061408 = 1;
    uRam80061358 = 0;
    if (param_2 < 1) {
      iRam8006135c = -param_2;
    }
    else {
      iRam8006135c = (int)((uint)*param_1 << 0xc) / param_2;
    }
    iRam80061360 = *param_3;
    iRam80061364 = param_3[1];
    iRam80061368 = param_3[2];
    uRam8006136c = param_3[3];
    puRam80061390 = param_1;
  }
  return;
}


==== FUNCTION 8001859c .. 80019773
// callers: 8001d5e8 8001f3d4 80021564 800326cc

void FUN_8001859c(void)

{
  byte bVar1;
  ushort uVar2;
  bool bVar3;
  bool bVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  char cVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  int *piVar15;
  uint uVar16;
  int *piVar17;
  int iStack_68;
  undefined4 uStack_64;
  int iStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  uint uStack_54;
  int iStack_50;
  undefined4 uStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  undefined4 uStack_3c;
  int iStack_38;
  uint uStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  
  if ((iRam800613b0 == 0) && (uRam80061408 == 0)) {
    iRam800613b0 = 1;
    if (*pcRam800979d4 == '\v') {
      if (((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) ||
         ((*(char *)(iRam80069398 + 2) == '\v' && (*(char *)(iRam80069398 + 5) != '\0')))) {
        uStack_58 = iRam80061418;
        uStack_54 = uRam8006141c;
        iStack_50 = iRam80061420;
        uStack_4c = uRam80061424;
        iStack_48 = iRam80061398;
        iStack_44 = iRam8006139c;
        iStack_40 = iRam800613a0;
        uStack_3c = uRam800613a4;
        FUN_80016ea8(*(ushort **)(*(int *)(pcRam800979d4 + 0x68) + 4),
                     **(ushort **)(*(int *)(pcRam800979d4 + 0x68) + 4) >> 1);
        if ((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) {
          iRam80061418 = -iRam80061418;
          iRam80061398 = -iRam80061398;
        }
        piVar15 = &iStack_38;
        piVar17 = &iStack_28;
        uRam80061438 = 0;
        iStack_38 = iRam80061418;
        uStack_34 = uRam8006141c;
        iStack_30 = iRam80061420;
        uStack_2c = uRam80061424;
        iStack_28 = iRam80061398;
        iStack_24 = iRam8006139c;
        iStack_20 = iRam800613a0;
        uStack_1c = uRam800613a4;
        iRam80061418 = uStack_58;
        uRam8006141c = uStack_54;
        iRam80061420 = iStack_50;
        uRam80061424 = uStack_4c;
        iRam80061398 = iStack_48;
        iRam8006139c = iStack_44;
        iRam800613a0 = iStack_40;
        uRam800613a4 = uStack_3c;
      }
      else {
        if (1 < uRam80061560 - 3) goto LAB_800186b4;
        uStack_58 = -0x754;
        uStack_54 = 0x5d7;
        iStack_50 = -0x1a5;
        iStack_48 = -0xd;
        iStack_44 = -0x20c;
        iStack_40 = -0xd7d;
        if (cRam8006872a != '\0') {
          uStack_58 = 0x754;
          iStack_48 = 0xd;
        }
        piVar15 = &uStack_58;
        piVar17 = &iStack_48;
      }
    }
    else {
LAB_800186b4:
      piVar15 = (int *)0x8005198c;
      piVar17 = (int *)0x8005199c;
    }
    FUN_8001857c(0x1e,piVar15,piVar17);
  }
  if ((iRam800613b0 == 1) && (uRam80061408 == 0)) {
    iRam800613b0 = 2;
    iRam800613d8 = iRam80061418;
    uRam800613dc = uRam8006141c;
    iRam800613e0 = iRam80061420;
    uRam800613e4 = uRam80061424;
    iRam80061428 = iRam80061398;
    iRam8006142c = iRam8006139c;
    iRam80061430 = iRam800613a0;
    uRam80061434 = uRam800613a4;
    if (uRam80061560 - 3 < 2) goto LAB_800196c4;
    iRam80061330 = iRam80061418;
    uRam80061334 = uRam8006141c;
    iRam80061338 = iRam80061420;
    uRam8006133c = uRam80061424;
    iRam80061340 = iRam80061398;
    iRam80061344 = iRam8006139c;
    iRam80061348 = iRam800613a0;
    uRam8006134c = uRam800613a4;
    FUN_80018524(1,0,0xffffffff);
  }
  if (uRam80061560 - 3 < 2) goto LAB_800196c4;
  uVar16 = uRam80068704 >> 2 & 3;
  if ((uRam80061350 >> 2 & 3) != uVar16) {
    iVar12 = (int)sRam80068478;
    iVar8 = (int)sRam80068458;
    if (uVar16 == 0) {
      FUN_80018524(1,0,0xffffffff);
    }
    else {
      if (uVar16 == 1) {
        FUN_80016b80(iRam80069390,&iStack_68);
        if (((*pcRam800979d4 != '\v') || (*(char *)(iRam80069390 + 5) != '\0')) &&
           (uRam80061408 == 2)) {
          uStack_64 = *(undefined4 *)(iRam80069390 + 0x43dc);
        }
        uStack_5c = 1;
        if (*pcRam800979d4 == '\v') {
          if ((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) {
            iVar13 = FUN_800500fc();
            uVar14 = *(undefined4 *)((iVar13 % 5) * 4 + *(int *)(pcRam800979d4 + 0x68) + 8);
          }
          else {
LAB_80018c60:
            iVar13 = FUN_800500fc();
            uVar14 = *(undefined4 *)((iVar13 % 5) * 4 + *(int *)(pcRam800979d4 + 0x68) + 0x1c);
          }
        }
        else {
          iVar9 = FUN_800500fc();
          iVar13 = iVar9;
          if (iVar9 < 0) {
            iVar13 = iVar9 + 7;
          }
          uVar14 = *(undefined4 *)
                    ((iVar9 + (iVar13 >> 3) * -8) * 4 + *(int *)(iRam80061548 + 4) + 0x34);
        }
      }
      else {
        FUN_80016b80(iRam80069398,&iStack_68);
        if (((*pcRam800979d4 != '\v') || (*(char *)(iRam80069398 + 5) != '\0')) &&
           (uRam80061408 == 2)) {
          uStack_64 = *(undefined4 *)(iRam80069398 + 0x43dc);
        }
        if (*pcRam800979d4 == '\v') {
          if ((*(char *)(iRam80069398 + 2) != '\v') || (*(char *)(iRam80069398 + 5) == '\0')) {
            uStack_5c = 5;
            goto LAB_80018c60;
          }
          uStack_5c = 1;
          iVar13 = FUN_800500fc();
          uVar14 = *(undefined4 *)((iVar13 % 5) * 4 + *(int *)(pcRam800979d4 + 0x68) + 8);
        }
        else {
          uStack_5c = 5;
          iVar9 = FUN_800500fc();
          iVar13 = iVar9;
          if (iVar9 < 0) {
            iVar13 = iVar9 + 7;
          }
          uVar14 = *(undefined4 *)
                    ((iVar9 + (iVar13 >> 3) * -8) * 4 + *(int *)(iRam80061548 + 4) + 0x34);
        }
      }
      FUN_80018504(uVar14,iVar12 - iVar8,&iStack_68);
    }
  }
  if (((uRam80068704 & 0x100) != 0) && ((uRam80061350 & 0x100) == 0)) {
    uRam800693dc = 0x7fffffff;
    uRam80069464 = 0x7fffffff;
    if ((uRam8006875e & 0x200) == 0) {
      if ((uRam80068772 & 0x200) == 0) {
        uRam80061318 = 0xffffffff;
      }
      else {
        uRam80061318 = 1;
      }
    }
    else {
      uRam80061318 = 0;
    }
    if ((int)uRam80061318 < 0) {
      FUN_8001845c();
    }
    else {
      if ((*(char *)(*(int *)(uRam80061318 * 8 + -0x7ff96c70) + 5) == '\0') ||
         (iVar8 = *(int *)((uRam80061318 ^ 1) * 8 + -0x7ff96c70), *(char *)(iVar8 + 5) != '\0')) {
        FUN_80016b80(*(undefined4 *)(uRam80061318 * 8 + -0x7ff96c70),&iStack_68);
        if (*pcRam800979d4 != '\v') {
          uStack_64 = *(undefined4 *)(*(int *)(uRam80061318 * 8 + -0x7ff96c70) + 0x43dc);
        }
        uStack_5c = 2;
        iRam80061370 = 0;
        if (*pcRam800979d4 == '\v') {
          iVar8 = FUN_800500fc();
          uVar16 = iVar8 % 3;
        }
        else {
          iRam80061370 = 0;
          iVar12 = *(int *)(uRam80061318 * 8 + -0x7ff96c70);
          bVar3 = false;
          iVar8 = FUN_800500fc();
          bVar4 = false;
          uVar16 = iVar8 % 3;
          if ((*(char *)(iVar12 + 2) == '\0') && (*(int *)(iVar12 + 0x43f0) == 0x4f)) {
            bVar3 = true;
            uVar16 = FUN_800500fc();
            uVar16 = uVar16 & 1;
            bVar4 = true;
            goto LAB_80018fcc;
          }
          cVar10 = *(char *)(iVar12 + 2);
          if (cVar10 == '\n') {
            if (*(int *)(iVar12 + 0x43f0) != 0x4e) {
              cVar10 = *(char *)(iVar12 + 2);
              goto code_r0x80018f4c;
            }
LAB_80018f84:
            bVar3 = true;
            uVar16 = FUN_800500fc();
            uVar16 = (uVar16 & 1) << 1;
LAB_80018fcc:
            iVar8 = *(int *)(iVar12 + 0x43f0);
          }
          else {
code_r0x80018f4c:
            if ((cVar10 == '\x01') && (*(int *)(iVar12 + 0x43f0) == 0x4f)) goto LAB_80018f84;
            cVar10 = *(char *)(iVar12 + 2);
            if (cVar10 == '\a') {
              if (*(int *)(iVar12 + 0x43f0) == 0x4d) goto LAB_80018f84;
              cVar10 = *(char *)(iVar12 + 2);
            }
            if (cVar10 != '\x03') goto LAB_80018fcc;
            iVar8 = *(int *)(iVar12 + 0x43f0);
            if (iVar8 == 0x4f) {
              uVar16 = FUN_800500fc(iVar12);
              uVar16 = (uVar16 & 1) << 1;
              goto LAB_80018fcc;
            }
          }
          FUN_80015e24(iVar12,*(undefined2 *)(iVar12 + 0x43f0),
                       *(undefined4 *)(iVar8 * 4 + *(int *)(iVar12 + 0x3708)),&iStack_48,
                       *(ushort *)(iVar8 * 2 + *(int *)(iVar12 + 0x370c)) - 1);
          if (bVar3) {
            iRam80061370 = iStack_44 - *(int *)(iVar12 + 0x43dc);
          }
          if (bVar4) {
            FUN_80015e24(iVar12,*(undefined2 *)(iVar12 + 0x43f0),
                         *(undefined4 *)(*(int *)(iVar12 + 0x43f0) * 4 + *(int *)(iVar12 + 0x3708)),
                         &uStack_58,0);
            iStack_68 = iStack_68 + (iStack_48 - uStack_58);
            iStack_60 = iStack_60 + (iStack_40 - iStack_50);
          }
        }
        uVar14 = *(undefined4 *)(uVar16 * 4 + *(int *)(iRam80061548 + 4));
      }
      else {
        FUN_80016b80(iVar8,&iStack_68);
        if (*pcRam800979d4 != '\v') {
          uStack_64 = *(undefined4 *)(*(int *)((uRam80061318 ^ 1) * 8 + -0x7ff96c70) + 0x43dc);
        }
        uStack_5c = 1;
        iVar8 = FUN_800500fc();
        uVar14 = *(undefined4 *)((iVar8 % 3) * 4 + *(int *)(iRam80061548 + 4) + 0xc);
      }
      FUN_80018504(uVar14,0xfffff800,&iStack_68);
    }
  }
  if ((uRam80068704 & 0x200) != 0) {
    if ((uRam80061350 & 0x200) == 0) {
      uRam8006131c = 0;
      cRam8006131e = -1;
      cRam8006131f = '\0';
      uVar16 = FUN_800500fc();
      cRam80061320 = (uVar16 & 3) == 0;
      cRam80061321 = '\0';
    }
    else {
      uVar16 = (uint)uRam8006131c;
      if (cRam8006131f == '\0') {
        if (iRam80097a68 < (int)(uint)uRam800519ac) {
          cRam8006131f = '\x01';
        }
      }
      else {
        if ((uVar16 == 0) && (uRam80061318 != 0)) {
          if (cRam80061321 == '\0') {
            if ((int)(uint)uRam800519ac <= iRam80097a68) {
              cRam80061321 = '\x01';
            }
            goto LAB_8001925c;
          }
LAB_800191c4:
          cRam80061321 = '\0';
          uVar5 = uRam8006131c + 1;
        }
        else {
          uVar5 = uRam8006131c;
          if (cRam80061321 != '\0') goto LAB_800191c4;
        }
        do {
          uRam8006131c = uVar5;
          if (iRam80097a68 < (int)(uint)*(ushort *)((uint)uRam8006131c * 2 + -0x7ffae654)) break;
          uVar5 = uRam8006131c + 1;
        } while (uRam8006131c < 0x81);
      }
LAB_8001925c:
      if (cRam80061320 != '\0') {
        uVar11 = (uint)uRam8006131c;
        if (((uVar16 != uVar11) && (uVar11 - 0x71 < 0x10)) || (uVar11 - 0x7d < 4)) {
          iVar8 = *(int *)(uRam80061318 * 8 + -0x7ff96c70);
          FUN_8001845c();
          uVar5 = FUN_800500fc();
          uStack_58 = CONCAT22(uStack_58._2_2_,(uVar5 & 0x3ff) - 0x200);
          uVar6 = FUN_800500fc();
          uStack_58 = CONCAT22(uVar6,(short)uStack_58);
          uStack_54 = uStack_54 & 0xffff0000;
          FUN_8001ded8(&uStack_58,&iStack_50);
          uStack_58 = 0;
          if (*pcRam800979d4 == '\v') {
            uVar5 = FUN_800500fc();
            sVar7 = (uVar5 & 0x1ff) + 500;
          }
          else {
            uVar5 = FUN_800500fc();
            sVar7 = (uVar5 & 0xfff) + 1000;
          }
          uStack_54 = CONCAT22(uStack_54._2_2_,sVar7);
          FUN_8004ae2c(&iStack_50,&uStack_58,&uStack_58);
          iVar12 = FUN_800500fc();
          if (iVar12 % 3 == 0) {
            iVar12 = *(int *)(iVar8 + 0x43cc) + *(int *)(iVar8 + 0x43dc);
          }
          else {
            if (iVar12 % 3 == 1) {
              bVar1 = *(byte *)(iVar8 + 0x36f2);
            }
            else {
              bVar1 = *(byte *)(iVar8 + 0x36f3);
            }
            iVar12 = *(int *)(iVar8 + (uint)bVar1 * 0x100 + 0x58);
          }
          FUN_80016b80(iVar8,0x80061398);
          iRam80061418 = iRam80061398 + (short)uStack_58;
          uRam8006141c = iVar12 + uStack_58._2_2_;
          iRam80061420 = iRam800613a0 + (short)uStack_54;
          iRam8006139c = iVar12;
          FUN_80016c1c();
          goto LAB_800196b4;
        }
      }
      if ((uVar16 != uRam8006131c) && ((uRam8006131c - 1 & 0x1f) == 0)) {
        FUN_80016b80(*(undefined4 *)(uRam80061318 * 8 + -0x7ff96c70),&iStack_68);
        if ((cRam8006131e < '\0') && (*pcRam800979d4 != '\v')) {
          uStack_64 = *(undefined4 *)(*(int *)(uRam80061318 * 8 + -0x7ff96c70) + 0x43dc);
        }
        uStack_5c = 1;
        if (uRam8006131c < 0x81) {
          uVar5 = *(ushort *)((uRam8006131c + 0x1f) * 2 + -0x7ffae654);
          uVar2 = *(ushort *)((uRam8006131c - 1) * 2 + -0x7ffae654);
          if (cRam8006131e < '\0') {
            if (*pcRam800979d4 == '\v') {
              iVar8 = FUN_800500fc();
              uVar16 = iVar8 % 5;
            }
            else {
              iVar8 = FUN_800500fc();
              uVar16 = iVar8 % 7;
            }
          }
          else {
            if (*pcRam800979d4 == '\v') {
              iVar12 = FUN_800500fc();
              iVar8 = iVar12;
              if (iVar12 < 0) {
                iVar8 = iVar12 + 3;
              }
              uVar16 = iVar12 + (iVar8 >> 2) * -4;
            }
            else {
              iVar8 = FUN_800500fc();
              uVar16 = iVar8 % 6;
            }
            if ((uint)(int)cRam8006131e <= uVar16) {
              uVar16 = uVar16 + 1;
            }
          }
          if (*pcRam800979d4 == '\v') {
            if (uRam80061318 != 0) {
              uStack_5c = 5;
            }
            uVar14 = *(undefined4 *)(uVar16 * 4 + *(int *)(pcRam800979d4 + 0x68) + 0x30);
          }
          else {
            uVar14 = *(undefined4 *)(uVar16 * 4 + *(int *)(iRam80061548 + 4) + 0x18);
          }
          FUN_80018504(uVar14,(uint)uVar5 - (uint)uVar2,&iStack_68);
          cRam8006131e = (char)uVar16;
        }
        else {
          FUN_80018504(*(undefined4 *)(*(int *)(iRam80061548 + 4) + 0x28),0xfffff800,&iStack_68);
        }
      }
    }
  }
LAB_800196b4:
  uRam80061350 = uRam80068704;
LAB_800196c4:
  if (uRam80061408 == 2) {
    FUN_800173d4(0,0);
  }
  else if (uRam80061408 < 3) {
    if (uRam80061408 == 1) {
      FUN_8001705c(0,0,0x80054394);
    }
  }
  else if (uRam80061408 == 3) {
    FUN_80017ee8(0);
  }
  else if (uRam80061408 == 4) {
    FUN_800182b0(0,0,0);
  }
  FUN_80016cd4();
  return;
}


==== FUNCTION 80016b10 .. 80016b7f
// callers: 8003043c 800314e4 80030c7c

void FUN_80016b10(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (*(int *)(param_1 + 0x14) != -0x80000000) {
      FUN_8001e0a8(param_2,param_1);
    }
    param_2 = param_2 + 0x20;
    uVar1 = uVar1 + 1;
    param_1 = param_1 + 0x20;
  } while (uVar1 < 0x1e);
  return;
}


==== FUNCTION 80016b80 .. 80016c1b
// callers: 80017e94 80018278 800189e0 80018b20 80018d94 80018e4c 800193c0 80019448

void FUN_80016b80(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (*(char *)(param_1 + 2) == '\n') {
    iVar1 = *(int *)((uint)*(byte *)(param_1 + 3) * 8 + -0x7ff96c6c);
    *param_2 = *(int *)(param_1 + 0x36f4) + *(int *)(iVar1 + 0x36f4) >> 1;
    param_2[1] = *(int *)(param_1 + 0x36f8) + *(int *)(iVar1 + 0x36f8) >> 1;
    param_2[2] = *(int *)(param_1 + 0x36fc) + *(int *)(iVar1 + 0x36fc) >> 1;
    return;
  }
  iVar1 = *(int *)(param_1 + 0x36f8);
  iVar2 = *(int *)(param_1 + 0x36fc);
  iVar3 = *(int *)(param_1 + 0x3700);
  *param_2 = *(int *)(param_1 + 0x36f4);
  param_2[1] = iVar1;
  param_2[2] = iVar2;
  param_2[3] = iVar3;
  return;
}


==== FUNCTION 80016c1c .. 80016cd3
// callers: 800173ac 80017ec0 80018280 80018440 800184e8 80019400

void FUN_80016c1c(int *param_1)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = *param_1 - iRam80061418;
  iVar4 = param_1[2] - iRam80061420;
  iVar3 = param_1[1] - iRam8006141c;
  uVar2 = FUN_8004a48c(iVar5 * iVar5 + iVar4 * iVar4);
  sRam80061410 = FUN_8004c45c(iVar3,uVar2);
  sRam80061410 = -sRam80061410;
  sVar1 = FUN_8004c45c(iVar4,iVar5);
  sRam80061412 = 0x400 - sVar1;
  uRam80061414 = 0x800;
  return;
}


==== FUNCTION 80016cd4 .. 80016e6f
// callers: 80019750

void FUN_80016cd4(void)

{
  undefined4 in_t0;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  iRam1f800010 = -iRam80061418;
  iRam1f800014 = -iRam8006141c;
  iRam1f800018 = -iRam80061420;
  FUN_8004ba5c(0x80061410,0x800613e8);
  FUN_8004c2bc(uRam80061438,0x800613e8);
  FUN_8004accc(0x800613e8,0x1f800010,0x1f800000);
  FUN_8004ae8c(0x800613e8,0x1f800000);
  FUN_8001e0a8(0x800613b8,0x800613e8);
  uRam1f800000 = 0x199a;
  uRam1f800004 = 0x1000;
  uRam1f800008 = 0x1000;
  setCopReg(2,in_t0,0x199a);
  setCopReg(2,0x4800,(int)sRam800613b8);
  setCopReg(2,0x5000,(int)sRam800613ba);
  setCopReg(2,0x5800,(int)sRam800613bc);
  copFunction(2,0x198003d);
  setCopReg(2,(int)sRam800613b8,0x1000);
  setCopReg(2,0x4800,(int)sRam800613be);
  setCopReg(2,0x5000,(int)sRam800613c0);
  setCopReg(2,0x5800,(int)sRam800613c2);
  uVar1 = getCopReg(2,0xc800);
  uVar2 = getCopReg(2,0xd000);
  uVar3 = getCopReg(2,0xd800);
  copFunction(2,0x198003d);
  setCopReg(2,(int)sRam800613be,0x1000);
  setCopReg(2,0x4800,(int)sRam800613c4);
  setCopReg(2,0x5000,(int)sRam800613c6);
  setCopReg(2,0x5800,(int)sRam800613c8);
  uVar4 = getCopReg(2,0xc800);
  uVar5 = getCopReg(2,0xd000);
  uVar6 = getCopReg(2,0xd800);
  copFunction(2,0x198003d);
  sRam800613b8 = (short)uVar1;
  sRam800613ba = (short)uVar2;
  sRam800613bc = (short)uVar3;
  sRam800613be = (short)uVar4;
  sRam800613c0 = (short)uVar5;
  sRam800613c2 = (short)uVar6;
  uVar1 = getCopReg(2,0xc800);
  uVar2 = getCopReg(2,0xd000);
  uVar3 = getCopReg(2,0xd800);
  sRam800613c4 = (short)uVar1;
  sRam800613c6 = (short)uVar2;
  sRam800613c8 = (short)uVar3;
  iRam800613cc = iRam800613cc * 0x199a;
  if (iRam800613cc < 0) {
    iRam800613cc = iRam800613cc + 0xfff;
  }
  iRam800613cc = iRam800613cc >> 0xc;
  return;
}


==== FUNCTION 80016e70 .. 80016ea7
// callers: 8003a18c 80039d40

int FUN_80016e70(uint *param_1,undefined4 *param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    uVar1 = *param_1;
    if (uVar1 == 0) break;
    *param_2 = param_1 + 1;
    param_2 = param_2 + 1;
    param_1 = (uint *)((int)(param_1 + 1) + (uVar1 & 0xfffffffc));
    iVar2 = iVar2 + 1;
  }
  return iVar2;
}


==== FUNCTION 80016ea8 .. 8001705b
// callers: 80017138 80017148 800171c4 80017bb8 80017c30 8001873c

void FUN_80016ea8(uint *param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  short *psVar6;
  uint uVar7;
  
  uRam800774e0 = *(ushort *)((int)param_1 + 2) & 0xfff;
  if ((*(ushort *)((int)param_1 + 2) & 0xfff) == 0) {
    uRam800774e0 = 0x180;
  }
  uVar7 = *param_1 >> 0x1e;
  if ((uVar7 & 1) == 0) {
    iRam80061398 = (int)(short)param_1[1];
    iRam8006139c = (int)*(short *)((int)param_1 + 6);
    iRam800613a0 = (int)(short)param_1[2];
    param_1 = (uint *)((int)param_1 + 10);
  }
  else {
    param_1 = param_1 + 1;
  }
  if (uVar7 == 1) {
    param_1 = param_1 + param_2 * 3;
    sVar1 = (short)*param_1;
    sVar2 = *(short *)((int)param_1 + 2);
    iRam80061420 = (int)(short)param_1[1];
    iRam80061398 = (int)*(short *)((int)param_1 + 6);
    iRam8006139c = (int)(short)param_1[2];
    iVar5 = -0x7ff9ec68;
    sVar3 = *(short *)((int)param_1 + 10);
  }
  else {
    if (uVar7 != 0) {
      if (uVar7 == 2) {
        param_1 = param_1 + param_2 * 2;
        sVar1 = (short)*param_1;
        sVar2 = *(short *)((int)param_1 + 2);
        sVar3 = (short)param_1[1];
        sVar4 = *(short *)((int)param_1 + 6);
      }
      else {
        psVar6 = (short *)((int)param_1 + param_2 * 0xe);
        sVar1 = *psVar6;
        sVar2 = psVar6[1];
        sVar3 = psVar6[2];
        iRam80061398 = (int)psVar6[3];
        iRam8006139c = (int)psVar6[4];
        iRam800613a0 = (int)psVar6[5];
        sVar4 = psVar6[6];
      }
      iRam80061420 = (int)sVar3;
      iRam8006141c = (int)sVar2;
      iRam80061418 = (int)sVar1;
      iRam80061438 = (int)sVar4;
      return;
    }
    psVar6 = (short *)((int)param_1 + param_2 * 6);
    sVar1 = *psVar6;
    sVar2 = psVar6[1];
    iVar5 = -0x7ff9ebe8;
    sVar3 = psVar6[2];
  }
  iRam8006141c = (int)sVar2;
  iRam80061418 = (int)sVar1;
  iRam80061438 = 0;
  *(int *)(iVar5 + 8) = (int)sVar3;
  return;
}


==== FUNCTION 8001705c .. 800173d3
// callers: 8001850c 80019710 80019858

void FUN_8001705c(ushort *param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  
  if (param_1 == (ushort *)0x0) {
    uVar3 = uRam80061358 & 0xfff;
    if ((uVar3 == 0) || (*puRam80061390 - 1 <= uRam80061358 >> 0xc)) {
      FUN_80016ea8(puRam80061390,uRam80061358 >> 0xc);
    }
    else {
      FUN_80016ea8(puRam80061390,uRam80061358 >> 0xc);
      iVar1 = iRam80061438;
      iStack_38 = iRam80061418;
      iStack_34 = iRam8006141c;
      iStack_30 = iRam80061420;
      uStack_2c = uRam80061424;
      iStack_28 = iRam80061398;
      iStack_24 = iRam8006139c;
      iStack_20 = iRam800613a0;
      uStack_1c = uRam800613a4;
      FUN_80016ea8(puRam80061390,(uRam80061358 >> 0xc) + 1);
      iVar2 = 0x1000 - uVar3;
      FUN_8004a7cc(&iStack_38,0x80061418,iVar2,uVar3,0x80061418);
      FUN_8004a7cc(&iStack_28,0x80061398,iVar2,uVar3,0x80061398);
      iRam80061438 = (int)(iVar1 * iVar2 + iRam80061438 * uVar3) >> 0xc;
    }
    uRam80061358 = uRam80061358 + iRam8006135c * iRam800774e8;
    if ((uint)*puRam80061390 <= uRam80061358 >> 0xc) {
      uRam80061408 = 0;
      puRam80061390 = (ushort *)0x0;
    }
    if (uRam8006136c != 0) {
      if ((uRam8006136c & 4) != 0) {
        iRam80061418 = -iRam80061418;
        iRam80061398 = -iRam80061398;
      }
      if ((uRam8006136c & 3) == 1) {
        iRam80061418 = iRam80061418 + iRam80061360;
        iRam8006141c = iRam8006141c + iRam80061364;
        iRam80061420 = iRam80061420 + iRam80061368;
        iRam80061398 = iRam80061398 + iRam80061360;
        iRam8006139c = iRam8006139c + iRam80061364;
        iRam800613a0 = iRam800613a0 + iRam80061368;
      }
      else if ((uRam8006136c & 3) == 2) {
        iRam80061418 = iRam80061418 + iRam80061360;
        iRam8006141c = iRam8006141c + iRam80061364;
        iRam80061420 = iRam80061420 + iRam80061368;
        iRam80061398 = iRam80061398 + iRam80061360;
        iRam800613a0 = iRam800613a0 + iRam80061368;
        iRam8006139c = iRam8006139c + iRam80061364 + iRam80061370;
      }
    }
    FUN_80016c1c(0x80061398);
  }
  else {
    uRam80061408 = 1;
    uRam80061358 = 0;
    if (param_2 < 1) {
      iRam8006135c = -param_2;
    }
    else {
      iRam8006135c = (int)((uint)*param_1 << 0xc) / param_2;
    }
    iRam80061360 = *param_3;
    iRam80061364 = param_3[1];
    iRam80061368 = param_3[2];
    uRam8006136c = param_3[3];
    puRam80061390 = param_1;
  }
  return;
}


==== FUNCTION 800173d4 .. 80017ee7
// callers: 80018530 80019724

void FUN_800173d4(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  int iVar6;
  uint uVar7;
  short *psVar8;
  int iVar9;
  undefined1 auStack_48 [16];
  int iStack_38;
  int iStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  
  if (param_1 == 0) {
    if (-1 < iRam80061374 + iRam800774e8) {
      iRam80061374 = iRam80061374 + iRam800774e8;
    }
    if (iRam800613a8 == 1) {
      iVar9 = iRam80068744 - iRam80068740;
      if ((*pcRam800979d4 == '\v') &&
         (((*(char *)(iRam80069390 + 2) == '\v' && (*(char *)(iRam80069390 + 5) != '\0')) ||
          ((*(char *)(iRam80069398 + 2) == '\v' && (*(char *)(iRam80069398 + 5) != '\0')))))) {
        if (iVar9 < -0x1000) {
          iVar9 = -0x1000;
        }
        else if (0x1000 < iVar9) {
          iVar9 = 0x1000;
        }
        iVar9 = iVar9 - iRam80061324;
        if (iVar9 < 0) {
          iVar9 = iVar9 + 7;
        }
        iRam80061324 = iRam80061324 + (iVar9 >> 3);
        iVar9 = iRam80061324;
        if ((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) {
          iVar9 = -iRam80061324;
        }
        uVar4 = (**(ushort **)(*(int *)(pcRam800979d4 + 0x68) + 4) - 1) * (iVar9 + 0x1000);
        uVar7 = uVar4 >> 0xd;
        uVar4 = uVar4 >> 1 & 0xfff;
        FUN_80016ea8(*(undefined4 *)(*(int *)(pcRam800979d4 + 0x68) + 4),uVar7);
        if (uVar4 != 0) {
          iStack_38 = iRam80061418;
          iStack_34 = iRam8006141c;
          iStack_30 = iRam80061420;
          uStack_2c = uRam80061424;
          iStack_28 = iRam80061398;
          iStack_24 = iRam8006139c;
          iStack_20 = iRam800613a0;
          uStack_1c = uRam800613a4;
          FUN_80016ea8(*(undefined4 *)(*(int *)(pcRam800979d4 + 0x68) + 4),uVar7 + 1);
          FUN_8004a7cc(&iStack_38,0x80061418,0x1000 - uVar4,uVar4,0x80061418);
          FUN_8004a7cc(&iStack_28,0x80061398,0x1000 - uVar4,uVar4,0x80061398);
        }
        if ((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) {
          iRam80061418 = -iRam80061418;
          iRam80061398 = -iRam80061398;
        }
      }
      else {
        if (iVar9 < -0x3000) {
          iVar9 = -0x3000;
        }
        else if (0x3000 < iVar9) {
          iVar9 = 0x3000;
        }
        iVar2 = iVar9;
        if (iVar9 < 0) {
          iVar2 = -iVar9;
        }
        if (iVar2 < 0x1001) {
          uVar4 = iVar2 / 5 & 0xfff;
          iVar1 = *(short *)(uVar4 * 2 + -0x7ffae48c) * 0x4b0;
          if (iVar1 < 0) {
            iVar1 = iVar1 + 0xfff;
          }
          iRam80061330 = (iVar1 >> 0xc) * -4;
          iVar1 = -(int)*(short *)((uVar4 + 0x400) * 2 + -0x7ffae48c);
          iVar3 = iVar1 + 0x1000;
          if (iVar3 < 0) {
            iVar3 = iVar1 + 0x100f;
          }
          iRam80061334 = ((iVar3 >> 4) + 0xbc) * 4;
          iVar2 = *(short *)(((iVar2 / 7 & 0xfffU) + 0x400) * 2 + -0x7ffae48c) * 1000;
          if (iVar2 < 0) {
            iVar2 = iVar2 + 0xfff;
          }
          iRam80061338 = (iVar2 >> 0xc) << 2;
          iRam80061340 = 0;
          iRam80061344 = 0x2f0;
          iRam80061348 = 0;
        }
        else if (iVar2 < 0x2001) {
          iVar2 = iVar2 + -0x1000;
          iVar1 = sRam800521da * 0x4b0;
          if (iVar1 < 0) {
            iVar1 = iVar1 + 0xfff;
          }
          iVar3 = (int)*(short *)((iVar2 / 5 & 0xfffU) * 2 + -0x7ffae48c);
          if (iVar3 < 0) {
            iVar3 = iVar3 + 7;
          }
          iRam80061330 = ((iVar3 >> 3) - (iVar1 >> 0xc)) * 4;
          iVar1 = -(int)sRam800529da + 0x1000;
          if (iVar1 < 0) {
            iVar1 = -(int)sRam800529da + 0x100f;
          }
          iVar3 = (int)*(short *)((iVar2 / 6 & 0xfffU) * 2 + -0x7ffae48c);
          if (iVar3 < 0) {
            iVar3 = iVar3 + 0x1f;
          }
          iRam80061334 = ((iVar1 >> 4) + (iVar3 >> 5) + 0xbc) * 4;
          iVar1 = sRam80052806 * 1000;
          if (iVar1 < 0) {
            iVar1 = iVar1 + 0xfff;
          }
          iRam80061338 = (iVar1 >> 0xc) << 2;
          iRam80061340 = -(iVar2 >> 4);
          iRam80061344 = 0x2f0;
          iRam80061348 = 0;
        }
        else if (iVar2 < 0x3001) {
          iVar3 = (int)sRam800521da;
          iVar2 = iVar2 + -0x2000;
          iVar1 = iVar3 * 0x4b0;
          if (iVar1 < 0) {
            iVar1 = iVar1 + 0xfff;
          }
          if (iVar3 < 0) {
            iVar3 = iVar3 + 7;
          }
          psVar8 = (short *)((iVar2 / 5 & 0xfffU) * 2 + -0x7ffae48c);
          iVar6 = -(int)sRam800529da + 0x1000;
          iRam80061330 = (((iVar3 >> 3) - (iVar1 >> 0xc)) + (((int)*psVar8 / 0xc) * 0x10000 >> 0x10)
                         ) * 4;
          if (iVar6 < 0) {
            iVar6 = -(int)sRam800529da + 0x100f;
          }
          iVar1 = (int)sRam800520c8;
          if (iVar1 < 0) {
            iVar1 = iVar1 + 0x1f;
          }
          iVar3 = sRam80052806 * 1000;
          iRam80061334 = (((iVar6 >> 4) + (iVar1 >> 5) + 0xbc) -
                         (((int)*psVar8 / 10) * 0x10000 >> 0x10)) * 4;
          if (iVar3 < 0) {
            iVar3 = iVar3 + 0xfff;
          }
          iRam80061338 = (iVar3 >> 0xc) << 2;
          if (iVar9 < 1) {
            iStack_38 = *(int *)(iRam80069390 + 0x43c8);
            iVar1 = iRam80069390;
          }
          else {
            iStack_38 = -*(int *)(iRam80069398 + 0x43c8);
            iVar1 = iRam80069398;
          }
          iStack_34 = *(int *)(iVar1 + 0x43dc);
          iRam80061340 = iStack_38 * iVar2 + (0x1000 - iVar2) * -0x100 >> 0xc;
          iRam80061348 = 0;
          iRam80061344 = ((iVar2 >> 4) + 0x2f0) * (0x1000 - iVar2) + iStack_34 * iVar2 >> 0xc;
        }
        if (0 < iVar9) {
          iRam80061330 = -iRam80061330;
          iRam80061340 = -iRam80061340;
        }
        if (((uRam8006875e & 0x88) != 0) || ((uRam80068772 & 0x88) != 0)) {
          iRam80061330 = 0;
          iRam80061334 = 0x2f0;
          iRam80061338 = 4000;
          iRam80061340 = 0;
          iRam80061344 = 0x2f0;
          iRam80061348 = 0;
        }
        uRam80061438 = 0;
        iRam80061418 = iRam80061418 + (iRam80061330 - iRam80061418 >> 3);
        iRam8006141c = iRam8006141c + (iRam80061334 - iRam8006141c >> 3);
        iRam80061420 = iRam80061420 + (iRam80061338 - iRam80061420 >> 3);
        iRam80061398 = iRam80061398 + (iRam80061340 - iRam80061398 >> 3);
        iRam8006139c = iRam8006139c + (iRam80061344 - iRam8006139c >> 3);
        iRam800613a0 = iRam800613a0 + (iRam80061348 - iRam800613a0 >> 3);
      }
      if (0 < iRam800613ac) {
        iVar9 = (*(short *)((iRam800613ac * 0x1e1 & 0xfffU) * 2 + -0x7ffae48c) * iRam800613ac) /
                0xc00;
        iRam80061418 = iRam80061418 + iVar9;
        iRam80061398 = iRam80061398 + iVar9;
        iVar9 = (*(short *)((iRam800613ac * 0x14d & 0xfffU) * 2 + -0x7ffae48c) * iRam800613ac) /
                0x600;
        iRam8006141c = iRam8006141c + iVar9;
        iRam8006139c = iRam8006139c + iVar9;
        iVar9 = *(short *)((iRam800613ac * 0xf9 & 0xfffU) * 2 + -0x7ffae48c) * iRam800613ac;
        iRam800613ac = iRam800613ac - iRam800774e8;
        iVar9 = iVar9 / 0xc00;
        iRam80061420 = iRam80061420 + iVar9;
        iRam800613a0 = iRam800613a0 + iVar9;
      }
      puVar5 = (undefined1 *)0x80061398;
    }
    else {
      if (iRam800613a8 != 2) {
        return;
      }
      iVar9 = iRam80061374 << 4;
      if (0x800 < iVar9) {
        iVar9 = 0x800;
      }
      if (cRam80061354 == '\0') {
        iRam80061418 = -0x140;
      }
      else {
        iRam80061418 = 0x140;
      }
      iRam8006141c = 0x2f0;
      iRam80061420 = 4000;
      FUN_80016b80(*(undefined4 *)(cRam80061354 * 8 + -0x7ff96c70),auStack_48);
      FUN_8004a7cc(0x80061418,auStack_48,0x1000 - iVar9,iVar9,0x80061418);
      puVar5 = auStack_48;
    }
    FUN_80016c1c(puVar5);
  }
  else {
    uRam80061408 = 2;
    iRam80061374 = 0;
    iRam800613a8 = param_1;
    if (param_1 == 1) {
      iRam80061418 = iRam80061330;
      iRam8006141c = iRam80061334;
      iRam80061420 = iRam80061338;
      uRam80061424 = uRam8006133c;
      iRam80061398 = iRam80061340;
      iRam8006139c = iRam80061344;
      iRam800613a0 = iRam80061348;
      uRam800613a4 = uRam8006134c;
    }
  }
  return;
}


==== FUNCTION 80017ee8 .. 800182af
// callers: 80019734

void FUN_80017ee8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  short sStack_40;
  short sStack_3e;
  short sStack_3c;
  ushort uStack_38;
  ushort uStack_36;
  ushort uStack_34;
  undefined1 auStack_30 [16];
  
  if (param_1 != 0) {
    uRam80061408 = 3;
    iRam8006140c = param_1 + -1;
    iRam80061378 = 1;
    iRam8006137c = 0;
    uRam800612b0 = 0;
    iRam800612c8 = 0;
    iRam800612c4 = 0;
    iRam800612c0 = 0;
  }
  uRam800612b0 = uRam800612b0 - iRam800774e8;
  if ((int)uRam800612b0 < 1) {
    iRam8006137c = iRam8006137c + 1;
    if ((int)(uint)*(ushort *)(iRam8006140c * 0xc2 + -0x7ffaebc4) <= iRam8006137c) {
      iRam8006137c = 0;
    }
    uRam800612b0 = (uint)*(ushort *)(iRam8006137c * 0xc + iRam8006140c * 0xc2 + -0x7ffaebc2);
    uRam800612b4 = uRam800612b0;
  }
  if (iRam80061378 == 0) {
    iVar1 = iRam8006137c * 0xc + iRam8006140c * 0xc2;
    sStack_40 = ((sRam80061380 + *(short *)(iVar1 + -0x7ffaebbe)) - (short)iRam80061418) +
                (short)iRam800612c0 * -8;
    sStack_3e = ((sRam80061384 + *(short *)(iVar1 + -0x7ffaebbc)) - (short)iRam8006141c) +
                (short)iRam800612c4 * -8;
    sStack_3c = ((sRam80061388 + *(short *)(iVar1 + -0x7ffaebba)) - (short)iRam80061420) +
                (short)iRam800612c8 * -8;
    FUN_8004a5ec(&sStack_40,&uStack_38);
    iRam800612c0 = iRam800612c0 + ((int)((uint)uStack_38 << 0x10) >> 0x18);
    iRam800612c4 = iRam800612c4 + ((int)((uint)uStack_36 << 0x10) >> 0x18);
    iRam800612c8 = iRam800612c8 + ((int)((uint)uStack_34 << 0x10) >> 0x18);
    iRam80061418 = iRam80061418 + iRam800612c0;
    iRam8006141c = iRam8006141c + iRam800612c4;
    iRam80061420 = iRam80061420 + iRam800612c8;
    iVar1 = (int)((*(ushort *)(iRam8006137c * 0xc + iRam8006140c * 0xc2 + -0x7ffaebc0) -
                  uRam80061438) * 0x100000) >> 0x14;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xf;
    }
    uRam80061438 = uRam80061438 +
                   (int)((iVar1 >> 4) * (uRam800612b4 - uRam800612b0)) / (int)uRam800612b4;
  }
  else {
    iVar1 = iRam8006137c * 0xc + iRam8006140c * 0xc2;
    iRam80061418 = (int)*(short *)(iVar1 + -0x7ffaebbe);
    iRam8006141c = (int)*(short *)(iVar1 + -0x7ffaebbc);
    iRam80061420 = (int)*(short *)(iVar1 + -0x7ffaebba);
    iRam80061378 = 0;
    uRam80061438 = (uint)*(ushort *)(iVar1 + -0x7ffaebc0);
  }
  uVar2 = uRam80069398;
  if (cRam80061354 != '\x01') {
    uVar2 = uRam80069390;
  }
  FUN_80016b80(uVar2,auStack_30);
  FUN_80016c1c(auStack_30);
  return;
}


==== FUNCTION 800182b0 .. 8001845b
// callers: 80018584 80019748

void FUN_800182b0(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  
  if (param_1 == 0) {
    iRam80061310 = iRam80061310 + iRam800774e8;
    if (iRam80061314 <= iRam80061310) {
      iRam80061310 = iRam80061314;
      uRam80061408 = 0;
    }
    iVar1 = (iRam80061310 << 0xc) / iRam80061314;
    FUN_8004a7cc(0x800612d0,0x800612f0,iVar1,0x1000 - iVar1,0x80061418);
    FUN_8004a7cc(0x800612e0,0x80061300,iVar1,0x1000 - iVar1,0x80061398);
    FUN_80016c1c(0x80061398);
  }
  else {
    uRam80061408 = 4;
    iRam80061310 = 0;
    uRam800612f0 = uRam80061418;
    uRam800612f4 = uRam8006141c;
    uRam800612f8 = uRam80061420;
    uRam800612fc = uRam80061424;
    uRam80061300 = uRam80061398;
    uRam80061304 = uRam8006139c;
    uRam80061308 = uRam800613a0;
    uRam8006130c = uRam800613a4;
    uRam800612d0 = *param_2;
    uRam800612d4 = param_2[1];
    uRam800612d8 = param_2[2];
    uRam800612dc = param_2[3];
    uRam800612e0 = *param_3;
    uRam800612e4 = param_3[1];
    uRam800612e8 = param_3[2];
    uRam800612ec = param_3[3];
    iRam80061314 = param_1;
  }
  return;
}


==== FUNCTION 8001845c .. 80018503
// callers: 800190d8 800192b4 800197a8

void FUN_8001845c(void)

{
  uRam80061408 = 0;
  uRam80061390 = 0;
  uRam800613a8 = 0;
  uRam8006140c = 0xffffffff;
  uRam80061418 = uRam800613d8;
  uRam8006141c = uRam800613dc;
  uRam80061420 = uRam800613e0;
  uRam80061424 = uRam800613e4;
  uRam80061398 = uRam80061428;
  uRam8006139c = uRam8006142c;
  uRam800613a0 = uRam80061430;
  uRam800613a4 = uRam80061434;
  FUN_80016c1c(0x80061398);
  uRam80061438 = 0;
  return;
}


==== FUNCTION 80018504 .. 80018523
// callers: 80018cac 800190c8 800194d0 800196a0

void FUN_80018504(void)

{
  FUN_8001705c();
  return;
}


==== FUNCTION 80018524 .. 8001854f
// callers: 80018954 800189bc

void FUN_80018524(undefined4 param_1,undefined4 param_2,undefined1 param_3)

{
  FUN_800173d4();
  uRam80061354 = param_3;
  return;
}


==== FUNCTION 8001857c .. 8001859b
// callers: 80018844

void FUN_8001857c(void)

{
  FUN_800182b0();
  return;
}


==== FUNCTION 8001859c .. 80019773
// callers: 8001d5e8 8001f3d4 80021564 800326cc

void FUN_8001859c(void)

{
  byte bVar1;
  ushort uVar2;
  bool bVar3;
  bool bVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  char cVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  int *piVar15;
  uint uVar16;
  int *piVar17;
  int iStack_68;
  undefined4 uStack_64;
  int iStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  uint uStack_54;
  int iStack_50;
  undefined4 uStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  undefined4 uStack_3c;
  int iStack_38;
  uint uStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  
  if ((iRam800613b0 == 0) && (uRam80061408 == 0)) {
    iRam800613b0 = 1;
    if (*pcRam800979d4 == '\v') {
      if (((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) ||
         ((*(char *)(iRam80069398 + 2) == '\v' && (*(char *)(iRam80069398 + 5) != '\0')))) {
        uStack_58 = iRam80061418;
        uStack_54 = uRam8006141c;
        iStack_50 = iRam80061420;
        uStack_4c = uRam80061424;
        iStack_48 = iRam80061398;
        iStack_44 = iRam8006139c;
        iStack_40 = iRam800613a0;
        uStack_3c = uRam800613a4;
        FUN_80016ea8(*(ushort **)(*(int *)(pcRam800979d4 + 0x68) + 4),
                     **(ushort **)(*(int *)(pcRam800979d4 + 0x68) + 4) >> 1);
        if ((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) {
          iRam80061418 = -iRam80061418;
          iRam80061398 = -iRam80061398;
        }
        piVar15 = &iStack_38;
        piVar17 = &iStack_28;
        uRam80061438 = 0;
        iStack_38 = iRam80061418;
        uStack_34 = uRam8006141c;
        iStack_30 = iRam80061420;
        uStack_2c = uRam80061424;
        iStack_28 = iRam80061398;
        iStack_24 = iRam8006139c;
        iStack_20 = iRam800613a0;
        uStack_1c = uRam800613a4;
        iRam80061418 = uStack_58;
        uRam8006141c = uStack_54;
        iRam80061420 = iStack_50;
        uRam80061424 = uStack_4c;
        iRam80061398 = iStack_48;
        iRam8006139c = iStack_44;
        iRam800613a0 = iStack_40;
        uRam800613a4 = uStack_3c;
      }
      else {
        if (1 < uRam80061560 - 3) goto LAB_800186b4;
        uStack_58 = -0x754;
        uStack_54 = 0x5d7;
        iStack_50 = -0x1a5;
        iStack_48 = -0xd;
        iStack_44 = -0x20c;
        iStack_40 = -0xd7d;
        if (cRam8006872a != '\0') {
          uStack_58 = 0x754;
          iStack_48 = 0xd;
        }
        piVar15 = &uStack_58;
        piVar17 = &iStack_48;
      }
    }
    else {
LAB_800186b4:
      piVar15 = (int *)0x8005198c;
      piVar17 = (int *)0x8005199c;
    }
    FUN_8001857c(0x1e,piVar15,piVar17);
  }
  if ((iRam800613b0 == 1) && (uRam80061408 == 0)) {
    iRam800613b0 = 2;
    iRam800613d8 = iRam80061418;
    uRam800613dc = uRam8006141c;
    iRam800613e0 = iRam80061420;
    uRam800613e4 = uRam80061424;
    iRam80061428 = iRam80061398;
    iRam8006142c = iRam8006139c;
    iRam80061430 = iRam800613a0;
    uRam80061434 = uRam800613a4;
    if (uRam80061560 - 3 < 2) goto LAB_800196c4;
    iRam80061330 = iRam80061418;
    uRam80061334 = uRam8006141c;
    iRam80061338 = iRam80061420;
    uRam8006133c = uRam80061424;
    iRam80061340 = iRam80061398;
    iRam80061344 = iRam8006139c;
    iRam80061348 = iRam800613a0;
    uRam8006134c = uRam800613a4;
    FUN_80018524(1,0,0xffffffff);
  }
  if (uRam80061560 - 3 < 2) goto LAB_800196c4;
  uVar16 = uRam80068704 >> 2 & 3;
  if ((uRam80061350 >> 2 & 3) != uVar16) {
    iVar12 = (int)sRam80068478;
    iVar8 = (int)sRam80068458;
    if (uVar16 == 0) {
      FUN_80018524(1,0,0xffffffff);
    }
    else {
      if (uVar16 == 1) {
        FUN_80016b80(iRam80069390,&iStack_68);
        if (((*pcRam800979d4 != '\v') || (*(char *)(iRam80069390 + 5) != '\0')) &&
           (uRam80061408 == 2)) {
          uStack_64 = *(undefined4 *)(iRam80069390 + 0x43dc);
        }
        uStack_5c = 1;
        if (*pcRam800979d4 == '\v') {
          if ((*(char *)(iRam80069390 + 2) == '\v') && (*(char *)(iRam80069390 + 5) != '\0')) {
            iVar13 = FUN_800500fc();
            uVar14 = *(undefined4 *)((iVar13 % 5) * 4 + *(int *)(pcRam800979d4 + 0x68) + 8);
          }
          else {
LAB_80018c60:
            iVar13 = FUN_800500fc();
            uVar14 = *(undefined4 *)((iVar13 % 5) * 4 + *(int *)(pcRam800979d4 + 0x68) + 0x1c);
          }
        }
        else {
          iVar9 = FUN_800500fc();
          iVar13 = iVar9;
          if (iVar9 < 0) {
            iVar13 = iVar9 + 7;
          }
          uVar14 = *(undefined4 *)
                    ((iVar9 + (iVar13 >> 3) * -8) * 4 + *(int *)(iRam80061548 + 4) + 0x34);
        }
      }
      else {
        FUN_80016b80(iRam80069398,&iStack_68);
        if (((*pcRam800979d4 != '\v') || (*(char *)(iRam80069398 + 5) != '\0')) &&
           (uRam80061408 == 2)) {
          uStack_64 = *(undefined4 *)(iRam80069398 + 0x43dc);
        }
        if (*pcRam800979d4 == '\v') {
          if ((*(char *)(iRam80069398 + 2) != '\v') || (*(char *)(iRam80069398 + 5) == '\0')) {
            uStack_5c = 5;
            goto LAB_80018c60;
          }
          uStack_5c = 1;
          iVar13 = FUN_800500fc();
          uVar14 = *(undefined4 *)((iVar13 % 5) * 4 + *(int *)(pcRam800979d4 + 0x68) + 8);
        }
        else {
          uStack_5c = 5;
          iVar9 = FUN_800500fc();
          iVar13 = iVar9;
          if (iVar9 < 0) {
            iVar13 = iVar9 + 7;
          }
          uVar14 = *(undefined4 *)
                    ((iVar9 + (iVar13 >> 3) * -8) * 4 + *(int *)(iRam80061548 + 4) + 0x34);
        }
      }
      FUN_80018504(uVar14,iVar12 - iVar8,&iStack_68);
    }
  }
  if (((uRam80068704 & 0x100) != 0) && ((uRam80061350 & 0x100) == 0)) {
    uRam800693dc = 0x7fffffff;
    uRam80069464 = 0x7fffffff;
    if ((uRam8006875e & 0x200) == 0) {
      if ((uRam80068772 & 0x200) == 0) {
        uRam80061318 = 0xffffffff;
      }
      else {
        uRam80061318 = 1;
      }
    }
    else {
      uRam80061318 = 0;
    }
    if ((int)uRam80061318 < 0) {
      FUN_8001845c();
    }
    else {
      if ((*(char *)(*(int *)(uRam80061318 * 8 + -0x7ff96c70) + 5) == '\0') ||
         (iVar8 = *(int *)((uRam80061318 ^ 1) * 8 + -0x7ff96c70), *(char *)(iVar8 + 5) != '\0')) {
        FUN_80016b80(*(undefined4 *)(uRam80061318 * 8 + -0x7ff96c70),&iStack_68);
        if (*pcRam800979d4 != '\v') {
          uStack_64 = *(undefined4 *)(*(int *)(uRam80061318 * 8 + -0x7ff96c70) + 0x43dc);
        }
        uStack_5c = 2;
        iRam80061370 = 0;
        if (*pcRam800979d4 == '\v') {
          iVar8 = FUN_800500fc();
          uVar16 = iVar8 % 3;
        }
        else {
          iRam80061370 = 0;
          iVar12 = *(int *)(uRam80061318 * 8 + -0x7ff96c70);
          bVar3 = false;
          iVar8 = FUN_800500fc();
          bVar4 = false;
          uVar16 = iVar8 % 3;
          if ((*(char *)(iVar12 + 2) == '\0') && (*(int *)(iVar12 + 0x43f0) == 0x4f)) {
            bVar3 = true;
            uVar16 = FUN_800500fc();
            uVar16 = uVar16 & 1;
            bVar4 = true;
            goto LAB_80018fcc;
          }
          cVar10 = *(char *)(iVar12 + 2);
          if (cVar10 == '\n') {
            if (*(int *)(iVar12 + 0x43f0) != 0x4e) {
              cVar10 = *(char *)(iVar12 + 2);
              goto code_r0x80018f4c;
            }
LAB_80018f84:
            bVar3 = true;
            uVar16 = FUN_800500fc();
            uVar16 = (uVar16 & 1) << 1;
LAB_80018fcc:
            iVar8 = *(int *)(iVar12 + 0x43f0);
          }
          else {
code_r0x80018f4c:
            if ((cVar10 == '\x01') && (*(int *)(iVar12 + 0x43f0) == 0x4f)) goto LAB_80018f84;
            cVar10 = *(char *)(iVar12 + 2);
            if (cVar10 == '\a') {
              if (*(int *)(iVar12 + 0x43f0) == 0x4d) goto LAB_80018f84;
              cVar10 = *(char *)(iVar12 + 2);
            }
            if (cVar10 != '\x03') goto LAB_80018fcc;
            iVar8 = *(int *)(iVar12 + 0x43f0);
            if (iVar8 == 0x4f) {
              uVar16 = FUN_800500fc(iVar12);
              uVar16 = (uVar16 & 1) << 1;
              goto LAB_80018fcc;
            }
          }
          FUN_80015e24(iVar12,*(undefined2 *)(iVar12 + 0x43f0),
                       *(undefined4 *)(iVar8 * 4 + *(int *)(iVar12 + 0x3708)),&iStack_48,
                       *(ushort *)(iVar8 * 2 + *(int *)(iVar12 + 0x370c)) - 1);
          if (bVar3) {
            iRam80061370 = iStack_44 - *(int *)(iVar12 + 0x43dc);
          }
          if (bVar4) {
            FUN_80015e24(iVar12,*(undefined2 *)(iVar12 + 0x43f0),
                         *(undefined4 *)(*(int *)(iVar12 + 0x43f0) * 4 + *(int *)(iVar12 + 0x3708)),
                         &uStack_58,0);
            iStack_68 = iStack_68 + (iStack_48 - uStack_58);
            iStack_60 = iStack_60 + (iStack_40 - iStack_50);
          }
        }
        uVar14 = *(undefined4 *)(uVar16 * 4 + *(int *)(iRam80061548 + 4));
      }
      else {
        FUN_80016b80(iVar8,&iStack_68);
        if (*pcRam800979d4 != '\v') {
          uStack_64 = *(undefined4 *)(*(int *)((uRam80061318 ^ 1) * 8 + -0x7ff96c70) + 0x43dc);
        }
        uStack_5c = 1;
        iVar8 = FUN_800500fc();
        uVar14 = *(undefined4 *)((iVar8 % 3) * 4 + *(int *)(iRam80061548 + 4) + 0xc);
      }
      FUN_80018504(uVar14,0xfffff800,&iStack_68);
    }
  }
  if ((uRam80068704 & 0x200) != 0) {
    if ((uRam80061350 & 0x200) == 0) {
      uRam8006131c = 0;
      cRam8006131e = -1;
      cRam8006131f = '\0';
      uVar16 = FUN_800500fc();
      cRam80061320 = (uVar16 & 3) == 0;
      cRam80061321 = '\0';
    }
    else {
      uVar16 = (uint)uRam8006131c;
      if (cRam8006131f == '\0') {
        if (iRam80097a68 < (int)(uint)uRam800519ac) {
          cRam8006131f = '\x01';
        }
      }
      else {
        if ((uVar16 == 0) && (uRam80061318 != 0)) {
          if (cRam80061321 == '\0') {
            if ((int)(uint)uRam800519ac <= iRam80097a68) {
              cRam80061321 = '\x01';
            }
            goto LAB_8001925c;
          }
LAB_800191c4:
          cRam80061321 = '\0';
          uVar5 = uRam8006131c + 1;
        }
        else {
          uVar5 = uRam8006131c;
          if (cRam80061321 != '\0') goto LAB_800191c4;
        }
        do {
          uRam8006131c = uVar5;
          if (iRam80097a68 < (int)(uint)*(ushort *)((uint)uRam8006131c * 2 + -0x7ffae654)) break;
          uVar5 = uRam8006131c + 1;
        } while (uRam8006131c < 0x81);
      }
LAB_8001925c:
      if (cRam80061320 != '\0') {
        uVar11 = (uint)uRam8006131c;
        if (((uVar16 != uVar11) && (uVar11 - 0x71 < 0x10)) || (uVar11 - 0x7d < 4)) {
          iVar8 = *(int *)(uRam80061318 * 8 + -0x7ff96c70);
          FUN_8001845c();
          uVar5 = FUN_800500fc();
          uStack_58 = CONCAT22(uStack_58._2_2_,(uVar5 & 0x3ff) - 0x200);
          uVar6 = FUN_800500fc();
          uStack_58 = CONCAT22(uVar6,(short)uStack_58);
          uStack_54 = uStack_54 & 0xffff0000;
          FUN_8001ded8(&uStack_58,&iStack_50);
          uStack_58 = 0;
          if (*pcRam800979d4 == '\v') {
            uVar5 = FUN_800500fc();
            sVar7 = (uVar5 & 0x1ff) + 500;
          }
          else {
            uVar5 = FUN_800500fc();
            sVar7 = (uVar5 & 0xfff) + 1000;
          }
          uStack_54 = CONCAT22(uStack_54._2_2_,sVar7);
          FUN_8004ae2c(&iStack_50,&uStack_58,&uStack_58);
          iVar12 = FUN_800500fc();
          if (iVar12 % 3 == 0) {
            iVar12 = *(int *)(iVar8 + 0x43cc) + *(int *)(iVar8 + 0x43dc);
          }
          else {
            if (iVar12 % 3 == 1) {
              bVar1 = *(byte *)(iVar8 + 0x36f2);
            }
            else {
              bVar1 = *(byte *)(iVar8 + 0x36f3);
            }
            iVar12 = *(int *)(iVar8 + (uint)bVar1 * 0x100 + 0x58);
          }
          FUN_80016b80(iVar8,0x80061398);
          iRam80061418 = iRam80061398 + (short)uStack_58;
          uRam8006141c = iVar12 + uStack_58._2_2_;
          iRam80061420 = iRam800613a0 + (short)uStack_54;
          iRam8006139c = iVar12;
          FUN_80016c1c();
          goto LAB_800196b4;
        }
      }
      if ((uVar16 != uRam8006131c) && ((uRam8006131c - 1 & 0x1f) == 0)) {
        FUN_80016b80(*(undefined4 *)(uRam80061318 * 8 + -0x7ff96c70),&iStack_68);
        if ((cRam8006131e < '\0') && (*pcRam800979d4 != '\v')) {
          uStack_64 = *(undefined4 *)(*(int *)(uRam80061318 * 8 + -0x7ff96c70) + 0x43dc);
        }
        uStack_5c = 1;
        if (uRam8006131c < 0x81) {
          uVar5 = *(ushort *)((uRam8006131c + 0x1f) * 2 + -0x7ffae654);
          uVar2 = *(ushort *)((uRam8006131c - 1) * 2 + -0x7ffae654);
          if (cRam8006131e < '\0') {
            if (*pcRam800979d4 == '\v') {
              iVar8 = FUN_800500fc();
              uVar16 = iVar8 % 5;
            }
            else {
              iVar8 = FUN_800500fc();
              uVar16 = iVar8 % 7;
            }
          }
          else {
            if (*pcRam800979d4 == '\v') {
              iVar12 = FUN_800500fc();
              iVar8 = iVar12;
              if (iVar12 < 0) {
                iVar8 = iVar12 + 3;
              }
              uVar16 = iVar12 + (iVar8 >> 2) * -4;
            }
            else {
              iVar8 = FUN_800500fc();
              uVar16 = iVar8 % 6;
            }
            if ((uint)(int)cRam8006131e <= uVar16) {
              uVar16 = uVar16 + 1;
            }
          }
          if (*pcRam800979d4 == '\v') {
            if (uRam80061318 != 0) {
              uStack_5c = 5;
            }
            uVar14 = *(undefined4 *)(uVar16 * 4 + *(int *)(pcRam800979d4 + 0x68) + 0x30);
          }
          else {
            uVar14 = *(undefined4 *)(uVar16 * 4 + *(int *)(iRam80061548 + 4) + 0x18);
          }
          FUN_80018504(uVar14,(uint)uVar5 - (uint)uVar2,&iStack_68);
          cRam8006131e = (char)uVar16;
        }
        else {
          FUN_80018504(*(undefined4 *)(*(int *)(iRam80061548 + 4) + 0x28),0xfffff800,&iStack_68);
        }
      }
    }
  }
LAB_800196b4:
  uRam80061350 = uRam80068704;
LAB_800196c4:
  if (uRam80061408 == 2) {
    FUN_800173d4(0,0);
  }
  else if (uRam80061408 < 3) {
    if (uRam80061408 == 1) {
      FUN_8001705c(0,0,0x80054394);
    }
  }
  else if (uRam80061408 == 3) {
    FUN_80017ee8(0);
  }
  else if (uRam80061408 == 4) {
    FUN_800182b0(0,0,0);
  }
  FUN_80016cd4();
  return;
}


==== FUNCTION 80019774 .. 80019897
// callers: 8001d490 8001f744 800257b0 80032588

void FUN_80019774(void)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 auStack_18 [12];
  undefined4 uStack_c;
  
  uRam800613d8 = 0;
  uRam800613dc = 0x2f0;
  uRam800613e0 = 4000;
  uRam80061428 = 0;
  uRam8006142c = 0x2f0;
  uRam80061430 = 0;
  FUN_8001845c();
  if ((*pcRam800979d4 == '\v') &&
     (((*(char *)(iRam80069390 + 2) == '\v' && (*(char *)(iRam80069390 + 5) != '\0')) ||
      ((uRam80061560 - 3 < 2 && (*(char *)(iRam80069390 + 2) == -1)))))) {
    uStack_c = 4;
    uVar1 = **(undefined4 **)(pcRam800979d4 + 0x68);
    puVar2 = auStack_18;
  }
  else {
    uVar1 = **(undefined4 **)(pcRam800979d4 + 0x68);
    puVar2 = (undefined1 *)0x80054394;
  }
  FUN_8001705c(uVar1,300,puVar2);
  uRam80061324 = 0;
  uRam80061354 = 0xff;
  uRam800613ac = 0;
  uRam80061350 = 0;
  uRam800613b0 = 0;
  return;
}


