/* GENERATED raw Ghidra output. Not editable build input. */

uint FUN_80091ed4(uint param_1)

{
  param_1 = param_1 & 0xff;
  if (0x19 < param_1) {
    return (uint)(byte)(&DAT_8009be6a)[param_1];
  }
  return param_1 + 0x41 & 0xff;
}

