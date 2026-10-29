/* Ghidra BAG2CE_Studio /CE Workspace/Main Executable, 2026-10-28.
 * Raw decompiler output for controller-remapping research. Not a compilable replacement.
 * Preserve instruction-level verification for inferred types and signatures. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* PadJudge_FinishBar [Unknown] (select-screen dependency)
   Evidence: (side, cmd): finishes the human input for the bar. */

void PadJudge_FinishBar(int param_1,undefined4 param_2)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  
  iVar7 = _DAT_8008a354;
  iVar4 = param_1 * 0x24;
  iVar8 = (int)(short)_DAT_8005fc0e;
  iVar5 = (&DAT_8005e2e8)[param_1 * 9];
  (&DAT_8005e2f6)[iVar4] = 0;
  uVar2 = _DAT_8005fc0e;
  if (iVar5 < iVar8) {
    iVar8 = iVar5;
  }
  iVar5 = (iVar7 - iVar8) + 1;
  iVar8 = 0;
  if (0 < iVar5) {
    iVar10 = _DAT_800606f8;
    do {
      uVar1 = *(ushort *)(iVar10 * 8 + param_1 * 0x4a0 + -0x7ffa0246) &
              *(ushort *)(&DAT_8004edac + (uint)(byte)(&DAT_8005fbbc)[param_1] * 2);
      if (uVar1 != 0) {
        *(ushort *)(&DAT_8005e2fa + iVar4) = uVar1;
        (&DAT_8005e2f0)[param_1 * 0x12] = (short)iVar7 - uVar2;
        uVar3 = FUN_80011a04(param_1 * 0x4a0 + -0x7ffa0248,iVar10,iVar5 - iVar8,param_2,param_1);
        uVar6 = (uint)_DAT_8005fc0e;
        uVar9 = (uint)_DAT_8005f7ca;
        (&DAT_8005e2fc)[param_1 * 0x12] = uVar3;
        iVar7 = iVar7 - (uVar6 + uVar9);
        *(short *)(&DAT_8005e2f4 + iVar4) = (short)iVar7;
        iVar8 = iVar7 * 0x10000 >> 0x10;
        if (iVar8 < 0) {
          iVar8 = -iVar8;
        }
        if (DAT_8005fb4b < iVar8) {
          return;
        }
        (&DAT_8005e2f6)[iVar4] = 1;
        return;
      }
      iVar7 = iVar7 + -1;
      iVar11 = iVar10 + -1;
      iVar8 = iVar8 + 1;
      if (iVar11 < 0) {
        iVar10 = iVar10 + 0x93;
        do {
          iVar11 = iVar10;
          iVar10 = iVar11 + 0x94;
        } while (iVar11 < 0);
      }
      iVar10 = iVar11;
    } while (iVar8 < iVar5);
  }
  return;
}


