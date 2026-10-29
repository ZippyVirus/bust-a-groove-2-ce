/* Ghidra BAG2CE_Studio /CE Workspace/Main Executable, 2026-10-28.
 * Raw decompiler output for controller-remapping research. Not a compilable replacement.
 * Preserve instruction-level verification for inferred types and signatures. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* PadJudge_ReadBar [Unknown] (select-screen dependency)
   Evidence: Human input path of the bar judge in Match_UpdateFrame. */

void PadJudge_ReadBar(int param_1,int param_2,undefined4 param_3)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  ushort *puVar10;
  
  iVar4 = _DAT_8008a354;
  iVar3 = _DAT_8006ee8c;
  (&DAT_8005e2f6)[param_1 * 0x24] = 0;
  iVar8 = iVar4 - iVar3;
  iVar3 = _DAT_800606f8 - iVar3;
  iVar9 = iVar3 + 1;
  (&DAT_8005e2ec)[param_1 * 9] = iVar4;
  if (iVar9 < 0) {
    iVar3 = iVar3 + 0x95;
    do {
      iVar9 = iVar3;
      iVar3 = iVar9 + 0x94;
    } while (iVar9 < 0);
  }
  iVar3 = 0;
  if (0 < _DAT_8006ee8c) {
    puVar10 = (ushort *)(iVar9 * 8 + param_1 * 0x4a0 + -0x7ffa0246);
    do {
      iVar8 = iVar8 + 1;
      iVar4 = (&DAT_8005e2e8)[param_1 * 9];
      if (iVar4 <= iVar8) {
        uVar6 = (uint)(byte)(&DAT_8005fbbc)[param_1];
        if ((*puVar10 & *(ushort *)(&DAT_8004edb4 + uVar6 * 2)) != 0) {
          if (param_2 - 1U < 0x2a) {
            iVar5 = *(int *)(&DAT_80060e30 + param_1 * 8);
            uVar7 = *(undefined4 *)
                     (param_2 * 4 +
                     *(int *)(&LAB_8004edcc +
                             (uint)*(byte *)(iVar5 + 5) * 4 + uVar6 * 8 +
                             (uint)*(byte *)(iVar5 + 4) * 0x20));
          }
          else if (param_2 - 0x32U < 0x1f) {
            iVar5 = *(int *)(&DAT_80060e30 + param_1 * 8);
            uVar7 = *(undefined4 *)
                     (param_2 * 4 +
                      *(int *)(&LAB_8004f00c +
                              (uint)*(byte *)(iVar5 + 5) * 4 + uVar6 * 8 +
                              (uint)*(byte *)(iVar5 + 4) * 0x20) + -200);
          }
          else {
            uVar7 = 0;
          }
          uVar2 = FUN_80011758(param_1 * 0x4a0 + -0x7ffa0248,iVar9,uVar7,(iVar8 - iVar4) + 1,2,
                               param_1,param_3,iVar4);
          bVar1 = (&DAT_8005fbbc)[param_1];
          (&DAT_8005e2f8)[param_1 * 0x24] = uVar2;
          if ((*puVar10 & *(ushort *)(&DAT_8004edac + (uint)bVar1 * 2)) != 0) {
            (&DAT_8005e2f0)[param_1 * 0x12] = (short)iVar8 - _DAT_8005fc0e;
          }
        }
      }
      iVar9 = iVar9 + 1;
      puVar10 = puVar10 + 4;
      if (0x93 < iVar9) {
        iVar9 = 0;
        puVar10 = (ushort *)(param_1 * 0x4a0 + -0x7ffa0246);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < _DAT_8006ee8c);
  }
  return;
}


