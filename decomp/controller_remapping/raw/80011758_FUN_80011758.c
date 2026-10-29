/* Ghidra Main Executable, 2026-10-28. Diagnostic C export.
 * Preliminary command recognition applies the per-mode accepted-input mask at 8004EDB4. */

int FUN_80011758(int param_1,int param_2,ushort *param_3,int param_4,int param_5,int param_6,
                int param_7,int param_8)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  ushort *puVar10;
  int iVar11;
  int iVar12;
  
  iVar12 = 0;
  uVar1 = *param_3;
  puVar10 = param_3;
  while (uVar1 != 0) {
    puVar10 = puVar10 + 1;
    iVar12 = iVar12 + 1;
    uVar1 = *puVar10;
  }
  iVar6 = (param_2 - param_4) + 1;
  iVar8 = 0;
  if (iVar6 < 0) {
    iVar6 = (param_2 - param_4) + 0x95;
  }
  iVar11 = 0;
  iVar7 = 0;
  if (0 < param_4) {
    puVar10 = param_3 + iVar12 + -1;
    iVar3 = param_8;
    do {
      iVar9 = iVar8;
      if (iVar3 < param_7) {
        if (iVar7 < iVar12 + -1) {
          uVar5 = (uint)*puVar10;
        }
        else {
LAB_80011830:
          uVar5 = 0;
          iVar8 = iVar9;
        }
      }
      else {
        if ((iVar7 < iVar12 + -1) || (iVar9 = param_5, iVar7 != iVar12 + -1)) goto LAB_80011830;
        uVar5 = (uint)*param_3;
      }
      uVar4 = (uint)(*(ushort *)(iVar6 * 8 + param_1 + 2) &
                    *(ushort *)(&DAT_8004edb4 + (uint)(byte)(&DAT_8005fbbc)[param_6] * 2));
      if (uVar4 != 0) {
        uVar2 = uVar4 & ~uVar5 & 0xf0fa;
        if (uVar2 != 0) {
          iVar3 = 0;
          do {
            if (((uVar2 & 1) != 0) && (iVar8 = iVar8 + 1, param_5 < iVar8)) {
              return -1;
            }
            iVar3 = iVar3 + 1;
            uVar2 = (int)uVar2 >> 1;
          } while (iVar3 < 0x10);
        }
        if ((uVar5 != 0) && ((uVar4 & uVar5) == uVar5)) {
          puVar10 = puVar10 + -1;
          iVar7 = iVar7 + 1;
          iVar8 = 0;
        }
      }
      iVar6 = iVar6 + 1;
      if (0x93 < iVar6) {
        iVar6 = 0;
      }
      iVar11 = iVar11 + 1;
      iVar3 = param_8 + iVar11;
    } while (iVar11 < param_4);
  }
  return iVar7;
}


