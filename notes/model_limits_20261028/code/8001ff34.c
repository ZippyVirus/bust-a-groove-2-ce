
int FUN_8001ff34(int param_1,int param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xac)) {
    do {
      FUN_8004adcc(param_3);
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x14;
    } while (iVar9 < *(short *)(param_1 + 0xac));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xb8)) {
    do {
      FUN_8004ae0c(param_3);
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x1c;
    } while (iVar9 < *(short *)(param_1 + 0xb8));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xb0)) {
    do {
      iVar7 = *(int *)(param_1 + 0x1c) + iVar9 * 0x10;
      FUN_8004adec(param_3);
      bVar1 = *(byte *)(iVar7 + 0xe) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(param_3,1);
      }
      iVar4 = (*(byte *)(iVar7 + 0xe) & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar7 + 8) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar7 + 9) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x14) = *(char *)(iVar7 + 10) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x15) = *(char *)(iVar7 + 0xb) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x1c) = *(char *)(iVar7 + 0xc) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x1d) = *(char *)(iVar7 + 0xd) + *(char *)(iVar4 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar4 + 0x14) + (ushort)*(byte *)(iVar7 + 0xf) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x16) = *(undefined2 *)(iVar4 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x16) = *(ushort *)(iVar4 + 0x16) | (bVar1 - 1) * 0x20;
      }
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x20;
    } while (iVar9 < *(short *)(param_1 + 0xb0));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xb4)) {
    iVar7 = 0;
    do {
      iVar4 = *(int *)(param_1 + 0x24) + iVar7;
      FUN_8004ae2c(param_3);
      bVar1 = *(byte *)(iVar4 + 0x12) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(param_3,1);
      }
      iVar5 = (*(byte *)(iVar4 + 0x12) & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar4 + 0xc) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar4 + 0xd) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x18) = *(char *)(iVar4 + 0xe) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x19) = *(char *)(iVar4 + 0xf) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x24) = *(char *)(iVar4 + 0x10) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x25) = *(char *)(iVar4 + 0x11) + *(char *)(iVar5 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar5 + 0x14) + (ushort)*(byte *)(iVar4 + 0x13) * 0x40
      ;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x1a) = *(undefined2 *)(iVar5 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x1a) = *(ushort *)(iVar5 + 0x16) | (bVar1 - 1) * 0x20;
      }
      param_3 = param_3 + 0x28;
      iVar9 = iVar9 + 1;
      iVar7 = iVar7 + 0x14;
    } while (iVar9 < *(short *)(param_1 + 0xb4));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xbc)) {
    iVar5 = 0;
    iVar4 = param_3 + 0x20;
    iVar7 = param_3 + 0x1c;
    do {
      iVar8 = *(int *)(param_1 + 0x34) + iVar5;
      FUN_8004ae0c(param_3);
      FUN_8004ae2c(iVar7);
      bVar1 = *(byte *)(iVar8 + 0x16) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(iVar7,1);
      }
      iVar6 = (*(byte *)(iVar8 + 0x16) & 0x1f) * 0x30 + param_2;
      *(char *)(iVar7 + 0xc) = *(char *)(iVar8 + 0x10) + *(char *)(iVar6 + 0xe);
      *(char *)(iVar7 + 0xd) = *(char *)(iVar8 + 0x11) + *(char *)(iVar6 + 0xf);
      *(char *)(iVar7 + 0x18) = *(char *)(iVar8 + 0x12) + *(char *)(iVar6 + 0xe);
      *(char *)(iVar7 + 0x19) = *(char *)(iVar8 + 0x13) + *(char *)(iVar6 + 0xf);
      *(char *)(iVar7 + 0x24) = *(char *)(iVar8 + 0x14) + *(char *)(iVar6 + 0xe);
      *(char *)(iVar7 + 0x25) = *(char *)(iVar8 + 0x15) + *(char *)(iVar6 + 0xf);
      *(ushort *)(iVar7 + 0xe) = *(short *)(iVar6 + 0x14) + (ushort)*(byte *)(iVar8 + 0x17) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(iVar7 + 0x1a) = *(undefined2 *)(iVar6 + 0x16);
      }
      else {
        *(ushort *)(iVar7 + 0x1a) = *(ushort *)(iVar6 + 0x16) | (bVar1 - 1) * 0x20;
      }
      Memcpy_Fast(iVar7,iVar4,0x24);
      iVar4 = iVar4 + 0x40;
      *(undefined1 *)(iVar7 + -0x19) = 0xf;
      iVar7 = iVar7 + 0x40;
      param_3 = param_3 + 0x40;
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + 0x18;
    } while (iVar9 < *(short *)(param_1 + 0xbc));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xae)) {
    do {
      FUN_8004ae4c(param_3);
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x18;
    } while (iVar9 < *(short *)(param_1 + 0xae));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xba)) {
    do {
      FUN_8004ae8c(param_3);
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x24;
    } while (iVar9 < *(short *)(param_1 + 0xba));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xb2)) {
    do {
      iVar7 = *(int *)(param_1 + 0x20) + iVar9 * 0x10;
      SetPolyFT4(param_3);
      bVar1 = *(byte *)(iVar7 + 0xe) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(param_3,1);
      }
      iVar4 = (*(byte *)(iVar7 + 0xe) & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar7 + 6) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar7 + 7) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x14) = *(char *)(iVar7 + 0xc) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x15) = *(char *)(iVar7 + 0xd) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x1c) = *(char *)(iVar7 + 8) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x1d) = *(char *)(iVar7 + 9) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x24) = *(char *)(iVar7 + 10) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x25) = *(char *)(iVar7 + 0xb) + *(char *)(iVar4 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar4 + 0x14) + (ushort)*(byte *)(iVar7 + 0xf) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x16) = *(undefined2 *)(iVar4 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x16) = *(ushort *)(iVar4 + 0x16) | (bVar1 - 1) * 0x20;
      }
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x28;
    } while (iVar9 < *(short *)(param_1 + 0xb2));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xb6)) {
    iVar7 = 0;
    do {
      iVar4 = *(int *)(param_1 + 0x28) + iVar7;
      SetPolyGT4(param_3);
      bVar1 = *(byte *)(iVar4 + 0x14) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(param_3,1);
      }
      iVar5 = (*(byte *)(iVar4 + 0x14) & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar4 + 0xc) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar4 + 0xd) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x18) = *(char *)(iVar4 + 0x12) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x19) = *(char *)(iVar4 + 0x13) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x24) = *(char *)(iVar4 + 0xe) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x25) = *(char *)(iVar4 + 0xf) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x30) = *(char *)(iVar4 + 0x10) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x31) = *(char *)(iVar4 + 0x11) + *(char *)(iVar5 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar5 + 0x14) + (ushort)*(byte *)(iVar4 + 0x15) * 0x40
      ;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x1a) = *(undefined2 *)(iVar5 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x1a) = *(ushort *)(iVar5 + 0x16) | (bVar1 - 1) * 0x20;
      }
      param_3 = param_3 + 0x34;
      iVar9 = iVar9 + 1;
      iVar7 = iVar7 + 0x18;
    } while (iVar9 < *(short *)(param_1 + 0xb6));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xbe)) {
    do {
      iVar7 = param_3 + 0x24;
      iVar4 = *(int *)(param_1 + 0x38) + iVar9 * 0x20;
      FUN_8004ae8c(param_3);
      SetPolyGT4(iVar7);
      bVar1 = *(byte *)(iVar4 + 0x1c) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(iVar7,1);
      }
      iVar5 = (*(byte *)(iVar4 + 0x1c) & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0x30) = *(char *)(iVar4 + 0x14) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x31) = *(char *)(iVar4 + 0x15) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x3c) = *(char *)(iVar4 + 0x1a) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x3d) = *(char *)(iVar4 + 0x1b) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x48) = *(char *)(iVar4 + 0x16) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x49) = *(char *)(iVar4 + 0x17) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x54) = *(char *)(iVar4 + 0x18) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x55) = *(char *)(iVar4 + 0x19) + *(char *)(iVar5 + 0xf);
      *(ushort *)(param_3 + 0x32) =
           *(short *)(iVar5 + 0x14) + (ushort)*(byte *)(iVar4 + 0x1d) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x3e) = *(undefined2 *)(iVar5 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x3e) = *(ushort *)(iVar5 + 0x16) | (bVar1 - 1) * 0x20;
      }
      FUN_8004ad5c(param_3,iVar7);
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x58;
    } while (iVar9 < *(short *)(param_1 + 0xbe));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xc0)) {
    do {
      iVar4 = *(int *)(param_1 + 0x3c) + iVar9 * 0x10;
      bVar1 = *(byte *)(iVar4 + 0xe);
      iVar7 = (bVar1 & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar4 + 8) + *(char *)(iVar7 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar4 + 9) + *(char *)(iVar7 + 0xf);
      *(char *)(param_3 + 0x14) = *(char *)(iVar4 + 10) + *(char *)(iVar7 + 0xe);
      *(char *)(param_3 + 0x15) = *(char *)(iVar4 + 0xb) + *(char *)(iVar7 + 0xf);
      *(char *)(param_3 + 0x1c) = *(char *)(iVar4 + 0xc) + *(char *)(iVar7 + 0xe);
      bVar1 = bVar1 >> 5;
      *(char *)(param_3 + 0x1d) = *(char *)(iVar4 + 0xd) + *(char *)(iVar7 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar7 + 0x14) + (ushort)*(byte *)(iVar4 + 0xf) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x16) = *(undefined2 *)(iVar7 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x16) = *(ushort *)(iVar7 + 0x16) | (bVar1 - 1) * 0x20;
      }
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(iVar4 + 4);
      FUN_8004adec(param_3);
      if (bVar1 != 0) {
        SetSemiTrans(param_3,1);
      }
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x20;
    } while (iVar9 < *(short *)(param_1 + 0xc0));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xc2)) {
    iVar7 = 0;
    do {
      iVar5 = *(int *)(param_1 + 0x40) + iVar7;
      bVar1 = *(byte *)(iVar5 + 0x10);
      iVar4 = (bVar1 & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar5 + 8) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar5 + 9) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x14) = *(char *)(iVar5 + 0xe) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x15) = *(char *)(iVar5 + 0xf) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x1c) = *(char *)(iVar5 + 10) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x1d) = *(char *)(iVar5 + 0xb) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x24) = *(char *)(iVar5 + 0xc) + *(char *)(iVar4 + 0xe);
      bVar1 = bVar1 >> 5;
      *(char *)(param_3 + 0x25) = *(char *)(iVar5 + 0xd) + *(char *)(iVar4 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar4 + 0x14) + (ushort)*(byte *)(iVar5 + 0x11) * 0x40
      ;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x16) = *(undefined2 *)(iVar4 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x16) = *(ushort *)(iVar4 + 0x16) | (bVar1 - 1) * 0x20;
      }
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(iVar5 + 4);
      SetPolyFT4(param_3);
      if (bVar1 != 0) {
        SetSemiTrans(param_3,1);
      }
      param_3 = param_3 + 0x28;
      iVar9 = iVar9 + 1;
      iVar7 = iVar7 + 0x14;
    } while (iVar9 < *(short *)(param_1 + 0xc2));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xc4)) {
    iVar7 = 0;
    do {
      iVar4 = param_3 + 0x1c;
      iVar5 = *(int *)(param_1 + 0x44) + iVar7;
      FUN_8004ae0c(param_3);
      FUN_8004adec(iVar4);
      bVar1 = *(byte *)(iVar5 + 0x12) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(iVar4,1);
      }
      bVar2 = *(byte *)(iVar5 + 0x12);
      *(undefined1 *)(param_3 + 0x22) = 0x80;
      *(undefined1 *)(param_3 + 0x21) = 0x80;
      *(undefined1 *)(param_3 + 0x20) = 0x80;
      iVar8 = (bVar2 & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0x28) = *(char *)(iVar5 + 0xc) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x29) = *(char *)(iVar5 + 0xd) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x30) = *(char *)(iVar5 + 0xe) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x31) = *(char *)(iVar5 + 0xf) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x38) = *(char *)(iVar5 + 0x10) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x39) = *(char *)(iVar5 + 0x11) + *(char *)(iVar8 + 0xf);
      *(ushort *)(param_3 + 0x2a) =
           *(short *)(iVar8 + 0x14) + (ushort)*(byte *)(iVar5 + 0x13) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x32) = *(undefined2 *)(iVar8 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x32) = *(ushort *)(iVar8 + 0x16) | (bVar1 - 1) * 0x20;
      }
      FUN_8004ad5c(param_3,iVar4);
      param_3 = param_3 + 0x3c;
      iVar9 = iVar9 + 1;
      iVar7 = iVar7 + 0x14;
    } while (iVar9 < *(short *)(param_1 + 0xc4));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xc6)) {
    iVar7 = 0;
    do {
      iVar4 = param_3 + 0x24;
      iVar5 = *(int *)(param_1 + 0x48) + iVar7;
      FUN_8004ae8c(param_3);
      SetPolyFT4(iVar4);
      bVar1 = *(byte *)(iVar5 + 0x14) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(iVar4,1);
      }
      bVar2 = *(byte *)(iVar5 + 0x14);
      *(undefined1 *)(param_3 + 0x2a) = 0x80;
      *(undefined1 *)(param_3 + 0x29) = 0x80;
      *(undefined1 *)(param_3 + 0x28) = 0x80;
      iVar8 = (bVar2 & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0x30) = *(char *)(iVar5 + 0xc) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x31) = *(char *)(iVar5 + 0xd) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x38) = *(char *)(iVar5 + 0x12) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x39) = *(char *)(iVar5 + 0x13) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x40) = *(char *)(iVar5 + 0xe) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x41) = *(char *)(iVar5 + 0xf) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x48) = *(char *)(iVar5 + 0x10) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x49) = *(char *)(iVar5 + 0x11) + *(char *)(iVar8 + 0xf);
      *(ushort *)(param_3 + 0x32) =
           *(short *)(iVar8 + 0x14) + (ushort)*(byte *)(iVar5 + 0x15) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x3a) = *(undefined2 *)(iVar8 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x3a) = *(ushort *)(iVar8 + 0x16) | (bVar1 - 1) * 0x20;
      }
      FUN_8004ad5c(param_3,iVar4);
      param_3 = param_3 + 0x4c;
      iVar9 = iVar9 + 1;
      iVar7 = iVar7 + 0x18;
    } while (iVar9 < *(short *)(param_1 + 0xc6));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 200)) {
    do {
      iVar4 = param_3 + 0x14;
      iVar7 = *(int *)(param_1 + 0x4c) + iVar9 * 0x10;
      FUN_8004adcc(param_3);
      FUN_8004adec(iVar4);
      bVar1 = *(byte *)(iVar7 + 0xe) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(iVar4,1);
      }
      iVar5 = (*(byte *)(iVar7 + 0xe) & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0x20) = *(char *)(iVar7 + 8) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x21) = *(char *)(iVar7 + 9) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x28) = *(char *)(iVar7 + 10) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x29) = *(char *)(iVar7 + 0xb) + *(char *)(iVar5 + 0xf);
      *(char *)(param_3 + 0x30) = *(char *)(iVar7 + 0xc) + *(char *)(iVar5 + 0xe);
      *(char *)(param_3 + 0x31) = *(char *)(iVar7 + 0xd) + *(char *)(iVar5 + 0xf);
      *(ushort *)(param_3 + 0x22) = *(short *)(iVar5 + 0x14) + (ushort)*(byte *)(iVar7 + 0xf) * 0x40
      ;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x2a) = *(undefined2 *)(iVar5 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x2a) = *(ushort *)(iVar5 + 0x16) | (bVar1 - 1) * 0x20;
      }
      FUN_8004ad5c(param_3,iVar4);
      iVar9 = iVar9 + 1;
      param_3 = param_3 + 0x34;
    } while (iVar9 < *(short *)(param_1 + 200));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xca)) {
    iVar7 = 0;
    do {
      iVar4 = param_3 + 0x18;
      iVar5 = *(int *)(param_1 + 0x50) + iVar7;
      FUN_8004ae4c(param_3);
      SetPolyFT4(iVar4);
      bVar1 = *(byte *)(iVar5 + 0x10) >> 5;
      if (bVar1 != 0) {
        SetSemiTrans(iVar4,1);
      }
      iVar8 = (*(byte *)(iVar5 + 0x10) & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0x24) = *(char *)(iVar5 + 8) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x25) = *(char *)(iVar5 + 9) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x2c) = *(char *)(iVar5 + 0xe) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x2d) = *(char *)(iVar5 + 0xf) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x34) = *(char *)(iVar5 + 10) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x35) = *(char *)(iVar5 + 0xb) + *(char *)(iVar8 + 0xf);
      *(char *)(param_3 + 0x3c) = *(char *)(iVar5 + 0xc) + *(char *)(iVar8 + 0xe);
      *(char *)(param_3 + 0x3d) = *(char *)(iVar5 + 0xd) + *(char *)(iVar8 + 0xf);
      *(ushort *)(param_3 + 0x26) =
           *(short *)(iVar8 + 0x14) + (ushort)*(byte *)(iVar5 + 0x11) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x2e) = *(undefined2 *)(iVar8 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x2e) = *(ushort *)(iVar8 + 0x16) | (bVar1 - 1) * 0x20;
      }
      FUN_8004ad5c(param_3,iVar4);
      param_3 = param_3 + 0x40;
      iVar9 = iVar9 + 1;
      iVar7 = iVar7 + 0x14;
    } while (iVar9 < *(short *)(param_1 + 0xca));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xcc)) {
    do {
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(*(int *)(param_1 + 0x54) + iVar9 * 8 + 4);
      iVar9 = iVar9 + 1;
      FUN_8004adcc(param_3);
      param_3 = param_3 + 0x14;
    } while (iVar9 < *(short *)(param_1 + 0xcc));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xce)) {
    do {
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(*(int *)(param_1 + 0x58) + iVar9 * 8 + 4);
      iVar9 = iVar9 + 1;
      FUN_8004ae4c(param_3);
      param_3 = param_3 + 0x18;
    } while (iVar9 < *(short *)(param_1 + 0xce));
  }
  iVar7 = 0;
  iVar9 = param_3;
  if (0 < *(short *)(param_1 + 0xd0)) {
    do {
      iVar4 = iVar9 + 8;
      param_3 = iVar9 + 0x1c;
      uVar3 = GetTPage(0,*(ushort *)(*(int *)(param_1 + 0x5c) + iVar7 * 8 + 6) - 1,0,0);
      SetDrawTPage(iVar9,1,1,uVar3);
      FUN_8004adcc(iVar4);
      SetSemiTrans(iVar4,1);
      FUN_8004ad5c(iVar9,iVar4);
      iVar7 = iVar7 + 1;
      iVar9 = param_3;
    } while (iVar7 < *(short *)(param_1 + 0xd0));
  }
  iVar7 = 0;
  iVar9 = param_3;
  if (0 < *(short *)(param_1 + 0xd2)) {
    do {
      iVar4 = iVar9 + 8;
      param_3 = iVar9 + 0x20;
      uVar3 = GetTPage(0,*(ushort *)(*(int *)(param_1 + 0x60) + iVar7 * 8 + 6) - 1,0,0);
      SetDrawTPage(iVar9,1,1,uVar3);
      FUN_8004ae4c(iVar4);
      SetSemiTrans(iVar4,1);
      FUN_8004ad5c(iVar9,iVar4);
      iVar7 = iVar7 + 1;
      iVar9 = param_3;
    } while (iVar7 < *(short *)(param_1 + 0xd2));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xd4)) {
    iVar4 = 0;
    iVar7 = param_3;
    do {
      iVar5 = iVar7 + 8;
      param_3 = iVar7 + 0x24;
      iVar9 = iVar9 + 1;
      uVar3 = GetTPage(0,*(ushort *)(*(int *)(param_1 + 100) + iVar4 + 10) - 1,0,0);
      SetDrawTPage(iVar7,1,1,uVar3);
      FUN_8004ae0c(iVar5);
      SetSemiTrans(iVar5,1);
      FUN_8004ad5c(iVar7,iVar5);
      iVar4 = iVar4 + 0xc;
      iVar7 = param_3;
    } while (iVar9 < *(short *)(param_1 + 0xd4));
  }
  iVar7 = 0;
  iVar9 = param_3;
  if (0 < *(short *)(param_1 + 0xd6)) {
    do {
      iVar4 = iVar9 + 8;
      param_3 = iVar9 + 0x2c;
      uVar3 = GetTPage(0,*(int *)(*(int *)(param_1 + 0x68) + iVar7 * 0x10 + 0xc) + -1,0,0);
      SetDrawTPage(iVar9,1,1,uVar3);
      FUN_8004ae8c(iVar4);
      SetSemiTrans(iVar4,1);
      FUN_8004ad5c(iVar9,iVar4);
      iVar7 = iVar7 + 1;
      iVar9 = param_3;
    } while (iVar7 < *(short *)(param_1 + 0xd6));
  }
  iVar7 = 0;
  iVar9 = param_3;
  if (0 < *(short *)(param_1 + 0xd8)) {
    do {
      iVar5 = iVar9 + 8;
      param_3 = iVar9 + 0x1c;
      iVar4 = *(int *)(param_1 + 0x6c) + iVar7 * 8;
      *(undefined4 *)(iVar9 + 0xc) = *(undefined4 *)(iVar4 + 4);
      uVar3 = GetTPage(0,*(byte *)(iVar4 + 7) - 1,0,0);
      SetDrawTPage(iVar9,1,1,uVar3);
      FUN_8004adcc(iVar5);
      SetSemiTrans(iVar5,1);
      FUN_8004ad5c(iVar9,iVar5);
      iVar7 = iVar7 + 1;
      iVar9 = param_3;
    } while (iVar7 < *(short *)(param_1 + 0xd8));
  }
  iVar7 = 0;
  iVar9 = param_3;
  if (0 < *(short *)(param_1 + 0xda)) {
    do {
      iVar5 = iVar9 + 8;
      param_3 = iVar9 + 0x20;
      iVar4 = *(int *)(param_1 + 0x70) + iVar7 * 8;
      *(undefined4 *)(iVar9 + 0xc) = *(undefined4 *)(iVar4 + 4);
      uVar3 = GetTPage(0,*(byte *)(iVar4 + 7) - 1,0,0);
      SetDrawTPage(iVar9,1,1,uVar3);
      FUN_8004ae4c(iVar5);
      SetSemiTrans(iVar5,1);
      FUN_8004ad5c(iVar9,iVar5);
      iVar7 = iVar7 + 1;
      iVar9 = param_3;
    } while (iVar7 < *(short *)(param_1 + 0xda));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xdc)) {
    do {
      iVar7 = *(int *)(param_1 + 0x74) + iVar9 * 0x10;
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(iVar7 + 0xc);
      *(undefined4 *)(param_3 + 0xc) = *(undefined4 *)(iVar7 + 8);
      *(undefined4 *)(param_3 + 0x14) = *(undefined4 *)(iVar7 + 4);
      iVar9 = iVar9 + 1;
      FUN_8004ae0c(param_3);
      param_3 = param_3 + 0x1c;
    } while (iVar9 < *(short *)(param_1 + 0xdc));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xde)) {
    iVar7 = 0;
    do {
      iVar4 = *(int *)(param_1 + 0x78) + iVar7;
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(iVar4 + 4);
      *(undefined4 *)(param_3 + 0xc) = *(undefined4 *)(iVar4 + 0x10);
      *(undefined4 *)(param_3 + 0x14) = *(undefined4 *)(iVar4 + 8);
      *(undefined4 *)(param_3 + 0x1c) = *(undefined4 *)(iVar4 + 0xc);
      iVar9 = iVar9 + 1;
      FUN_8004ae8c(param_3);
      param_3 = param_3 + 0x24;
      iVar7 = iVar7 + 0x14;
    } while (iVar9 < *(short *)(param_1 + 0xde));
  }
  iVar9 = 0;
  if (0 < *(short *)(param_1 + 0xe0)) {
    iVar7 = 0;
    do {
      iVar5 = *(int *)(param_1 + 0x7c) + iVar7;
      bVar1 = *(byte *)(iVar5 + 0x16);
      iVar4 = (bVar1 & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar5 + 0x10) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar5 + 0x11) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x18) = *(char *)(iVar5 + 0x12) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x19) = *(char *)(iVar5 + 0x13) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x24) = *(char *)(iVar5 + 0x14) + *(char *)(iVar4 + 0xe);
      bVar1 = bVar1 >> 5;
      *(char *)(param_3 + 0x25) = *(char *)(iVar5 + 0x15) + *(char *)(iVar4 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar4 + 0x14) + (ushort)*(byte *)(iVar5 + 0x17) * 0x40
      ;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x1a) = *(undefined2 *)(iVar4 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x1a) = *(ushort *)(iVar4 + 0x16) | (bVar1 - 1) * 0x20;
      }
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(iVar5 + 0xc);
      *(undefined4 *)(param_3 + 0x10) = *(undefined4 *)(iVar5 + 8);
      *(undefined4 *)(param_3 + 0x1c) = *(undefined4 *)(iVar5 + 4);
      FUN_8004ae2c(param_3);
      if (bVar1 != 0) {
        SetSemiTrans(param_3,1);
      }
      param_3 = param_3 + 0x28;
      iVar9 = iVar9 + 1;
      iVar7 = iVar7 + 0x18;
    } while (iVar9 < *(short *)(param_1 + 0xe0));
  }
  iVar7 = 0;
  iVar9 = param_3;
  if (0 < *(short *)(param_1 + 0xe2)) {
    do {
      iVar5 = *(int *)(param_1 + 0x80) + iVar7 * 0x20;
      bVar1 = *(byte *)(iVar5 + 0x1c);
      iVar4 = (bVar1 & 0x1f) * 0x30 + param_2;
      *(char *)(param_3 + 0xc) = *(char *)(iVar5 + 0x14) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0xd) = *(char *)(iVar5 + 0x15) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x18) = *(char *)(iVar5 + 0x1a) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x19) = *(char *)(iVar5 + 0x1b) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x24) = *(char *)(iVar5 + 0x16) + *(char *)(iVar4 + 0xe);
      *(char *)(param_3 + 0x25) = *(char *)(iVar5 + 0x17) + *(char *)(iVar4 + 0xf);
      *(char *)(param_3 + 0x30) = *(char *)(iVar5 + 0x18) + *(char *)(iVar4 + 0xe);
      bVar1 = bVar1 >> 5;
      *(char *)(param_3 + 0x31) = *(char *)(iVar5 + 0x19) + *(char *)(iVar4 + 0xf);
      *(ushort *)(param_3 + 0xe) = *(short *)(iVar4 + 0x14) + (ushort)*(byte *)(iVar5 + 0x1d) * 0x40
      ;
      if (bVar1 == 0) {
        *(undefined2 *)(param_3 + 0x1a) = *(undefined2 *)(iVar4 + 0x16);
      }
      else {
        *(ushort *)(param_3 + 0x1a) = *(ushort *)(iVar4 + 0x16) | (bVar1 - 1) * 0x20;
      }
      *(undefined4 *)(param_3 + 4) = *(undefined4 *)(iVar5 + 4);
      *(undefined4 *)(param_3 + 0x10) = *(undefined4 *)(iVar5 + 0x10);
      *(undefined4 *)(param_3 + 0x1c) = *(undefined4 *)(iVar5 + 8);
      *(undefined4 *)(param_3 + 0x28) = *(undefined4 *)(iVar5 + 0xc);
      SetPolyGT4(iVar9);
      if (bVar1 != 0) {
        SetSemiTrans(iVar9,1);
      }
      param_3 = param_3 + 0x34;
      iVar7 = iVar7 + 1;
      iVar9 = iVar9 + 0x34;
    } while (iVar7 < *(short *)(param_1 + 0xe2));
  }
  iVar7 = 0;
  if (0 < *(short *)(param_1 + 0xe4)) {
    iVar4 = 0;
    do {
      iVar5 = *(int *)(param_1 + 0x84) + iVar4;
      bVar1 = *(byte *)(iVar5 + 0x16);
      iVar8 = (bVar1 & 0x1f) * 0x30 + param_2;
      iVar6 = iVar9 + 0x1c;
      *(char *)(iVar9 + 0x28) = *(char *)(iVar5 + 0x10) + *(char *)(iVar8 + 0xe);
      *(char *)(iVar9 + 0x29) = *(char *)(iVar5 + 0x11) + *(char *)(iVar8 + 0xf);
      *(char *)(iVar9 + 0x34) = *(char *)(iVar5 + 0x12) + *(char *)(iVar8 + 0xe);
      *(char *)(iVar9 + 0x35) = *(char *)(iVar5 + 0x13) + *(char *)(iVar8 + 0xf);
      *(char *)(iVar9 + 0x40) = *(char *)(iVar5 + 0x14) + *(char *)(iVar8 + 0xe);
      bVar1 = bVar1 >> 5;
      *(char *)(iVar9 + 0x41) = *(char *)(iVar5 + 0x15) + *(char *)(iVar8 + 0xf);
      *(ushort *)(iVar9 + 0x2a) = *(short *)(iVar8 + 0x14) + (ushort)*(byte *)(iVar5 + 0x17) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(iVar9 + 0x36) = *(undefined2 *)(iVar8 + 0x16);
      }
      else {
        *(ushort *)(iVar9 + 0x36) = *(ushort *)(iVar8 + 0x16) | (bVar1 - 1) * 0x20;
      }
      *(undefined4 *)(iVar9 + 4) = *(undefined4 *)(iVar5 + 0xc);
      *(undefined4 *)(iVar9 + 0xc) = *(undefined4 *)(iVar5 + 8);
      *(undefined4 *)(iVar9 + 0x14) = *(undefined4 *)(iVar5 + 4);
      *(undefined4 *)(iVar9 + 0x20) = *(undefined4 *)(iVar5 + 0xc);
      *(undefined4 *)(iVar9 + 0x2c) = *(undefined4 *)(iVar5 + 8);
      *(undefined4 *)(iVar9 + 0x38) = *(undefined4 *)(iVar5 + 4);
      FUN_8004ae0c(iVar9);
      FUN_8004ae2c(iVar6);
      if (bVar1 != 0) {
        SetSemiTrans(iVar6,1);
      }
      FUN_8004ad5c(iVar9,iVar6);
      iVar9 = iVar9 + 0x44;
      iVar7 = iVar7 + 1;
      iVar4 = iVar4 + 0x18;
    } while (iVar7 < *(short *)(param_1 + 0xe4));
  }
  iVar7 = 0;
  if (0 < *(short *)(param_1 + 0xe6)) {
    do {
      iVar4 = *(int *)(param_1 + 0x88) + iVar7 * 0x20;
      bVar1 = *(byte *)(iVar4 + 0x1c);
      iVar5 = (bVar1 & 0x1f) * 0x30 + param_2;
      iVar8 = iVar9 + 0x24;
      *(char *)(iVar9 + 0x30) = *(char *)(iVar4 + 0x14) + *(char *)(iVar5 + 0xe);
      *(char *)(iVar9 + 0x31) = *(char *)(iVar4 + 0x15) + *(char *)(iVar5 + 0xf);
      *(char *)(iVar9 + 0x3c) = *(char *)(iVar4 + 0x1a) + *(char *)(iVar5 + 0xe);
      *(char *)(iVar9 + 0x3d) = *(char *)(iVar4 + 0x1b) + *(char *)(iVar5 + 0xf);
      *(char *)(iVar9 + 0x48) = *(char *)(iVar4 + 0x16) + *(char *)(iVar5 + 0xe);
      *(char *)(iVar9 + 0x49) = *(char *)(iVar4 + 0x17) + *(char *)(iVar5 + 0xf);
      *(char *)(iVar9 + 0x54) = *(char *)(iVar4 + 0x18) + *(char *)(iVar5 + 0xe);
      bVar1 = bVar1 >> 5;
      *(char *)(iVar9 + 0x55) = *(char *)(iVar4 + 0x19) + *(char *)(iVar5 + 0xf);
      *(ushort *)(iVar9 + 0x32) = *(short *)(iVar5 + 0x14) + (ushort)*(byte *)(iVar4 + 0x1d) * 0x40;
      if (bVar1 == 0) {
        *(undefined2 *)(iVar9 + 0x3e) = *(undefined2 *)(iVar5 + 0x16);
      }
      else {
        *(ushort *)(iVar9 + 0x3e) = *(ushort *)(iVar5 + 0x16) | (bVar1 - 1) * 0x20;
      }
      *(undefined4 *)(iVar9 + 4) = *(undefined4 *)(iVar4 + 4);
      *(undefined4 *)(iVar9 + 0xc) = *(undefined4 *)(iVar4 + 0x10);
      *(undefined4 *)(iVar9 + 0x14) = *(undefined4 *)(iVar4 + 8);
      *(undefined4 *)(iVar9 + 0x1c) = *(undefined4 *)(iVar4 + 0xc);
      *(undefined4 *)(iVar9 + 0x28) = *(undefined4 *)(iVar4 + 4);
      *(undefined4 *)(iVar9 + 0x34) = *(undefined4 *)(iVar4 + 0x10);
      *(undefined4 *)(iVar9 + 0x40) = *(undefined4 *)(iVar4 + 8);
      *(undefined4 *)(iVar9 + 0x4c) = *(undefined4 *)(iVar4 + 0xc);
      FUN_8004ae8c(iVar9);
      SetPolyGT4(iVar8);
      if (bVar1 != 0) {
        SetSemiTrans(iVar8,1);
      }
      FUN_8004ad5c(iVar9,iVar8);
      iVar7 = iVar7 + 1;
      iVar9 = iVar9 + 0x58;
    } while (iVar7 < *(short *)(param_1 + 0xe6));
  }
  iVar7 = 0;
  if (0 < *(short *)(param_1 + 0xe8)) {
    iVar4 = iVar9;
    iVar5 = iVar9 + 0x2c;
    iVar8 = iVar9 + 8;
    do {
      iVar6 = iVar5;
      iVar9 = iVar4 + 0x24;
      iVar5 = *(int *)(param_1 + 0x8c) + iVar7 * 0x10;
      *(undefined4 *)(iVar6 + -0x20) = *(undefined4 *)(iVar5 + 0xc);
      *(undefined4 *)(iVar6 + -0x18) = *(undefined4 *)(iVar5 + 8);
      *(undefined4 *)(iVar6 + -0x10) = *(undefined4 *)(iVar5 + 4);
      uVar3 = GetTPage(0,*(byte *)(iVar5 + 7) - 1,0,0);
      SetDrawTPage(iVar4,1,1,uVar3);
      FUN_8004ae0c(iVar8);
      SetSemiTrans(iVar8,1);
      FUN_8004ad5c(iVar4,iVar8);
      iVar7 = iVar7 + 1;
      iVar4 = iVar9;
      iVar5 = iVar6 + 0x24;
      iVar8 = iVar6;
    } while (iVar7 < *(short *)(param_1 + 0xe8));
  }
  iVar7 = 0;
  if (0 < *(short *)(param_1 + 0xea)) {
    iVar8 = 0;
    iVar4 = iVar9;
    iVar5 = iVar9 + 8;
    do {
      iVar9 = iVar4 + 0x2c;
      iVar6 = *(int *)(param_1 + 0x90) + iVar8;
      *(undefined4 *)(iVar5 + 4) = *(undefined4 *)(iVar6 + 4);
      *(undefined4 *)(iVar5 + 0xc) = *(undefined4 *)(iVar6 + 0x10);
      *(undefined4 *)(iVar5 + 0x14) = *(undefined4 *)(iVar6 + 8);
      *(undefined4 *)(iVar5 + 0x1c) = *(undefined4 *)(iVar6 + 0xc);
      iVar7 = iVar7 + 1;
      uVar3 = GetTPage(0,*(byte *)(iVar6 + 7) - 1,0,0);
      SetDrawTPage(iVar4,1,1,uVar3);
      FUN_8004ae8c(iVar5);
      SetSemiTrans(iVar5,1);
      FUN_8004ad5c(iVar4,iVar5);
      iVar8 = iVar8 + 0x14;
      iVar4 = iVar9;
      iVar5 = iVar5 + 0x2c;
    } while (iVar7 < *(short *)(param_1 + 0xea));
  }
  return iVar9;
}


