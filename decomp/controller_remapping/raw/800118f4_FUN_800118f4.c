/* Ghidra BAG2CE_Studio /CE Workspace/Main Executable, 2026-10-28.
 * Raw decompiler output for controller-remapping research. Not a compilable replacement.
 * Preserve instruction-level verification for inferred types and signatures. */

uint FUN_800118f4(int param_1,int param_2,ushort *param_3,int param_4,int param_5,int param_6)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  if (0 < param_4) {
    iVar5 = param_5;
    do {
      uVar2 = *(ushort *)(param_2 * 8 + param_1 + 2) &
              *(ushort *)(&DAT_8004edb4 + (uint)(byte)(&DAT_8005fbbc)[param_6] * 2);
      if (uVar2 != 0) {
        uVar1 = *param_3;
        uVar3 = (uint)uVar2 & ~(uint)uVar1 & 0xf0fa;
        if (((param_5 < 0xff) || (iVar5 == 0xff)) && (uVar3 != 0)) {
          iVar4 = 0;
          do {
            if (((uVar3 & 1) != 0) && (iVar5 = iVar5 + 1, param_5 < iVar5)) {
              return 0xffffffff;
            }
            iVar4 = iVar4 + 1;
            uVar3 = (int)uVar3 >> 1;
          } while (iVar4 < 0x10);
        }
        if ((*param_3 != 0) && ((uint)(uVar2 & uVar1) == (uint)uVar1)) {
          param_3 = param_3 + 1;
          iVar5 = 0;
        }
      }
      param_2 = param_2 + -1;
      if (param_2 < 0) {
        param_2 = 0x93;
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < param_4);
  }
  return (uint)(*param_3 == 0);
}


