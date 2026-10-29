/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80097e80(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 local_48;
  undefined1 local_47;
  undefined1 local_46;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  
  local_28 = 0;
  local_26 = 0;
  local_24 = 0x200;
  local_22 = 0x1e0;
  func_0x8004810c(&local_28,0,0,0);
  func_0x80047f88(0);
  _DAT_80191bfc = 1;
  _DAT_8005e6a0 = 1;
  _DAT_80191bf0 = param_3;
  do {
    do {
      iVar1 = func_0x80040fcc(&local_48,param_1);
    } while (iVar1 == 0);
  } while (iVar1 == -1);
  _DAT_80191c04 = param_2 + 0x10000;
  _DAT_80191c0c = param_2 + 0x20000;
  _DAT_80191bf4 = param_2 + 0x25a00;
  local_30 = local_48;
  local_2f = local_47;
  local_2e = local_46;
  _DAT_80191c00 = param_2;
  FUN_8009ba94(_DAT_80191bf4);
  _DAT_80191c08 = 0;
  _DAT_80191c20 = 0;
  _DAT_80191c2c = 0;
  _DAT_80191c10 = 0;
  _DAT_80191c12 = 0;
  _DAT_80191c14 = 0x1e0;
  _DAT_80191c16 = 0xf0;
  _DAT_80191c18 = 0;
  _DAT_80191c1c = 0x1e0;
  _DAT_80191c1a = 0xf0;
  _DAT_80191c1e = 0xf0;
  _DAT_80191c24 = 0;
  _DAT_80191c26 = 0;
  _DAT_80191c28 = 0x18;
  _DAT_80191c2a = 0xf0;
  func_0x8004acbc(0x8005e788,0,0,0x1e0,0xf0);
  DAT_8005e799 = 1;
  DAT_8005e798 = 0;
  func_0x8004abfc(0x8005e6d0,(int)_DAT_80191c18,(int)_DAT_80191c1a,(int)_DAT_80191c1c,
                  (int)_DAT_80191c1e);
  func_0x8004acbc(0x8005e79c,(int)_DAT_80191c18,(int)_DAT_80191c1a,(int)_DAT_80191c1c,
                  (int)_DAT_80191c1e);
  DAT_8005e7ad = 1;
  DAT_8005e7ac = 0;
  func_0x8004abfc(0x8005e72c,(int)_DAT_80191c10,(int)_DAT_80191c12,(int)_DAT_80191c14,
                  (int)_DAT_80191c16);
  func_0x8001ed78(0x140,0xf0);
  FUN_8009b084(0);
  _DAT_80191bf8 = 0;
  FUN_8009b320(FUN_800983d4);
  func_0x80040dcc(param_2 + 0x36a00,0x20);
  func_0x80041b3c(1,1,0xffffffff,0,0);
  do {
    iVar1 = func_0x80043f5c(0x15,&local_30,0);
  } while (iVar1 == 0);
  do {
    iVar1 = func_0x8004193c(0x1c0);
  } while (iVar1 == 0);
  FUN_800985a4(&DAT_80191c00);
  FUN_8009b1dc(*(undefined4 *)(&DAT_80191c00 + _DAT_80191c08 * 4),1);
  iVar1 = _DAT_80191c2a + -1;
  if (iVar1 < 0) {
    iVar1 = _DAT_80191c2a + 0xe;
  }
  FUN_8009b258(_DAT_80191c0c,((iVar1 >> 4) + 1) * ((_DAT_80191c28 + -1) / 0x18 + 1) * 0xc0);
  FUN_800985a4(&DAT_80191c00);
  FUN_80098764(&DAT_80191c00,0);
  func_0x80043f5c(0xc,0,0);
  _DAT_8005e6cc = 0;
  func_0x80047ef0(1);
  return;
}

