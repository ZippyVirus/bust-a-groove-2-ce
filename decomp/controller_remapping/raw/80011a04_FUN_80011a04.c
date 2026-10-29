/* Ghidra BAG2CE_Studio /CE Workspace/Main Executable, 2026-10-28.
 * Raw decompiler output for controller-remapping research. Not a compilable replacement.
 * Preserve instruction-level verification for inferred types and signatures. */

undefined1
FUN_80011a04(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  int iVar1;
  byte *pbVar2;
  undefined **ppuVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  
  ppuVar3 = (undefined **)0x8004f24c;
  pbVar2 = &DAT_8005fbbc + param_5;
  if (1 < *pbVar2) {
    ppuVar3 = &PTR_DAT_8004f25c;
  }
  puVar5 = &DAT_8004f26c;
  puVar6 = &DAT_8004f270;
  if (param_4 - 1U < 0x2a) {
    ppuVar3[2] = *(undefined **)
                  (param_4 * 4 +
                  *(int *)(&LAB_8004edcc +
                          (uint)*(byte *)(*(int *)(&DAT_80060e30 + param_5 * 8) + 5) * 4 +
                          (uint)*pbVar2 * 8 +
                          (uint)*(byte *)(*(int *)(&DAT_80060e30 + param_5 * 8) + 4) * 0x20));
  }
  else {
    if (0x1e < param_4 - 0x32U) {
      ppuVar3[2] = (undefined *)0x0;
      DAT_8004f26e = 0;
      goto LAB_80011b54;
    }
    ppuVar3[2] = *(undefined **)
                  (param_4 * 4 +
                   *(int *)(&LAB_8004f00c +
                           (uint)*(byte *)(*(int *)(&DAT_80060e30 + param_5 * 8) + 5) * 4 +
                           (uint)*pbVar2 * 8 +
                           (uint)*(byte *)(*(int *)(&DAT_80060e30 + param_5 * 8) + 4) * 0x20) + -200
                  );
  }
  DAT_8004f26e = (undefined1)param_4;
LAB_80011b54:
  iVar4 = 0;
  if (*ppuVar3 != (undefined *)0x0) {
    do {
      if (iVar4 < 2) {
        iVar1 = FUN_800118f4(param_1,param_2,*ppuVar3,param_3,*puVar6,param_5);
        if (0 < iVar1) {
LAB_80011bcc:
          return *puVar5;
        }
      }
      else if ((int)(uint)*(byte *)(param_5 * 0x32 + -0x7ffa03e0) <=
               (int)(char)(&DAT_8005e2f8)[param_5 * 0x24]) goto LAB_80011bcc;
      ppuVar3 = ppuVar3 + 1;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
      iVar4 = iVar4 + 1;
    } while (*ppuVar3 != (undefined *)0x0);
  }
  return 0;
}


