
void FUN_800129dc(int param_1,int param_2,byte *param_3)

{
  uint uVar1;
  byte *pbVar2;
  
  *(int *)(param_2 + 0x14) = (int)((uint)*(ushort *)(param_1 + 0x3ec) << 0x10) >> 0x11;
  *(int *)(param_2 + 0x18) = (int)((uint)*(ushort *)(param_1 + 0x3ee) << 0x10) >> 0x11;
  *(int *)(param_2 + 0x1c) = (int)((uint)*(ushort *)(param_1 + 0x3f0) << 0x10) >> 0x11;
  pbVar2 = param_3;
  do {
    uVar1 = (uint)*pbVar2;
    if ((uVar1 == 0xff) || (*(int *)(param_1 + 0x180 + (uVar1 + 1) * 0xc) == 0)) {
      *(undefined4 *)(param_2 + 0x14) = 0x80000000;
    }
    else {
      FUN_8001eef8(param_1 + uVar1 * 8 + 0x3f4,param_2);
      if (pbVar2 != param_3) {
        *(undefined4 *)(param_2 + 0x14) = 0;
      }
    }
    pbVar2 = pbVar2 + 1;
    param_2 = param_2 + 0x20;
  } while (pbVar2 < param_3 + 0x1e);
  return;
}


