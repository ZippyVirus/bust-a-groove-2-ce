/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80090570(ushort param_1,ushort param_2,char param_3)

{
  bool bVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar6 = (int)(short)param_2;
  cVar2 = DAT_80191a7e;
  switch(DAT_80191a7e) {
  case '\0':
    _DAT_80191a84 = 0;
    _DAT_80191a86 = param_1;
LAB_800907a8:
    _DAT_80191a88 = 0;
    cVar2 = DAT_80191a7e + '\x01';
    break;
  case '\x01':
    uVar3 = _DAT_80191a84 + 1;
    iVar4 = (uint)_DAT_80191a86 - (uint)(_DAT_80191a84 >> 2);
    if (iVar6 < iVar4 * 0x10000 >> 0x10) {
      _DAT_80191a84 = uVar3;
      _DAT_80191a86 = (short)iVar4;
      return;
    }
    if (iVar6 != 0x6b) {
      DAT_80191a7e = DAT_80191a7e + '\x01';
      _DAT_80191a84 = uVar3;
      _DAT_80191a86 = param_2;
      return;
    }
    uVar5 = 0x202;
    _DAT_80191a84 = uVar3;
    _DAT_80191a86 = param_2;
    goto joined_r0x8009066c;
  case '\x02':
    _DAT_80191a88 = 0xffec;
    _DAT_80191a84 = 0;
    if (iVar6 != 0) {
      DAT_80191a7e = DAT_80191a7e + '\x01';
      _DAT_80191a84 = 0;
      _DAT_80191a88 = 0xffec;
      return;
    }
    uVar5 = 0x203;
joined_r0x8009066c:
    cVar2 = DAT_80191a7e + '\x01';
    if (param_3 != '\0') {
      DAT_80191a7e = DAT_80191a7e + '\x01';
      func_0x8002d230(uVar5,0xffffffff,0xffffffff,0xffffffff);
      cVar2 = DAT_80191a7e;
    }
    break;
  case '\x03':
    switch(_DAT_80191a84) {
    case 0:
      _DAT_80191a88 = _DAT_80191a88 + 6;
      if ((short)_DAT_80191a88 < 0xb) {
        return;
      }
      break;
    case 1:
      _DAT_80191a88 = _DAT_80191a88 - 4;
      bVar1 = (short)_DAT_80191a88 < -7;
      goto LAB_80090768;
    case 2:
      _DAT_80191a88 = _DAT_80191a88 + 3;
      if ((short)_DAT_80191a88 < 6) {
        return;
      }
      break;
    case 3:
      _DAT_80191a88 = _DAT_80191a88 - 2;
      bVar1 = (short)_DAT_80191a88 < 3;
LAB_80090768:
      if (!bVar1) {
        return;
      }
      break;
    case 4:
      if ((int)((uint)_DAT_80191a88 << 0x10) < 0) {
        _DAT_80191a88 = _DAT_80191a88 + 1;
        return;
      }
      goto LAB_800907a8;
    default:
      goto switchD_800905bc_default;
    }
    _DAT_80191a84 = _DAT_80191a84 + 1;
    break;
  case '\x04':
    DAT_80191a7e = '\0';
    DAT_80191a7d = DAT_80191a7d + '\x01';
    cVar2 = DAT_80191a7e;
  }
switchD_800905bc_default:
  DAT_80191a7e = cVar2;
  return;
}

