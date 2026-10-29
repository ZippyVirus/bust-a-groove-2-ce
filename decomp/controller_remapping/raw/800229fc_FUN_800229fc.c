/* Ghidra BAG2CE_Studio /CE Workspace/Main Executable, 2026-10-28.
 * Raw decompiler output for controller-remapping research. Not a compilable replacement.
 * Preserve instruction-level verification for inferred types and signatures. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800229fc(void)

{
  int iVar1;
  int iVar2;
  
  _DAT_800606f8 = _DAT_800606f8 + 1;
  if (0x93 < _DAT_800606f8) {
    _DAT_800606f8 = 0;
  }
  iVar1 = _DAT_800606f8 * 8;
  *(undefined2 *)(_DAT_800606f8 * 8 + -0x7ffa0246) = _DAT_80060702;
  iVar2 = _DAT_800606f8 * 8;
  *(undefined2 *)(iVar1 + -0x7ffa0248) = _DAT_80060700;
  iVar1 = _DAT_800606f8 * 8;
  *(undefined2 *)(iVar2 + -0x7ffa0244) = _DAT_80060704;
  iVar2 = _DAT_800606f8 * 8;
  *(undefined2 *)(iVar1 + -0x7ff9fda6) = _DAT_8006070a;
  iVar1 = _DAT_800606f8 * 8;
  *(undefined2 *)(iVar2 + -0x7ff9fda8) = _DAT_80060708;
  *(undefined2 *)(iVar1 + -0x7ff9fda4) = _DAT_8006070c;
  return;
}


