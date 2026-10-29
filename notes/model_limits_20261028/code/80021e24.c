
int FUN_80021e24(uint *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  
  uVar2 = *param_1;
  if (uVar2 == 3) {
    uVar2 = param_1[2];
    puVar3 = param_1 + 3;
    param_1[1] = (uint)puVar3;
  }
  else {
    if (uVar2 < 3) {
      param_1[1] = (uint)(param_1 + 0x48);
      puVar3 = param_1 + 0x48 + param_1[0x25] * 2;
      iVar1 = param_1[0x27] + param_1[0x28];
      param_1[2] = (uint)puVar3;
      if (0 < iVar1) {
        do {
          iVar1 = iVar1 + -1;
          puVar3 = puVar3 + puVar3[1] * 2 + 2;
        } while (iVar1 != 0);
      }
      param_1[3] = (uint)puVar3;
      puVar3 = puVar3 + param_1[0x29];
      param_1[4] = (uint)puVar3;
      puVar3 = puVar3 + param_1[0x2a];
      param_1[5] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x2b] * 2;
      param_1[6] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xae) * 2;
      param_1[7] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x2c] * 4;
      param_1[8] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xb2) * 4;
      param_1[9] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x2d] * 5;
      param_1[10] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xb6) * 6;
      param_1[0xb] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x2e] * 3;
      param_1[0xc] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xba) * 3;
      param_1[0xd] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x2f] * 6;
      param_1[0xe] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xbe) * 8;
      param_1[0xf] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x30] * 4;
      param_1[0x10] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xc2) * 5;
      param_1[0x11] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x31] * 5;
      param_1[0x12] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xc6) * 6;
      param_1[0x13] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x32] * 4;
      param_1[0x14] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xca) * 5;
      param_1[0x15] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x33] * 2;
      param_1[0x16] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xce) * 2;
      param_1[0x17] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x34] * 2;
      param_1[0x18] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xd2) * 2;
      param_1[0x19] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x35] * 3;
      param_1[0x1a] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xd6) * 4;
      param_1[0x1b] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x36] * 2;
      param_1[0x1c] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xda) * 2;
      param_1[0x1d] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x37] * 4;
      param_1[0x1e] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xde) * 5;
      param_1[0x1f] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x38] * 6;
      param_1[0x20] = (uint)puVar3;
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xe2) * 8;
      param_1[0x21] = (uint)puVar3;
      puVar3 = puVar3 + (short)param_1[0x39] * 6;
      param_1[0x22] = (uint)puVar3;
      param_1[0x23] = (uint)(puVar3 + *(short *)((int)param_1 + 0xe6) * 8);
      puVar3 = puVar3 + *(short *)((int)param_1 + 0xe6) * 8 + (short)param_1[0x3a] * 4;
      param_1[0x24] = (uint)puVar3;
      iVar1 = *(short *)((int)param_1 + 0xea) * 0x14;
      goto LAB_80022160;
    }
    if (uVar2 != 4) {
      return param_2;
    }
    puVar3 = param_1 + 0x13;
    param_1[1] = (uint)puVar3;
    uVar2 = (uint)*(short *)((int)param_1 + 0x16);
    param_1[2] = (uint)(puVar3 + param_1[4] * 2);
    puVar3 = puVar3 + param_1[4] * 2 + (short)param_1[5] * 2;
    param_1[3] = (uint)puVar3;
  }
  iVar1 = uVar2 << 3;
LAB_80022160:
  return (int)puVar3 + iVar1;
}


