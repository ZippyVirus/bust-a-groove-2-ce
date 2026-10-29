/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80098ea8(void)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  int local_30;
  int local_2c;
  
  local_30 = 0;
  local_2c = 0;
  iVar6 = func_0x8004b5dc();
  if (_DAT_80191c90 == 0x19) {
    _DAT_80191cbc = _DAT_80191cbc + -2;
    _DAT_80191cb8 = _DAT_80191cb8 + 0x400;
    if ((_DAT_80191cbc < 0) && (_DAT_80191cbc = 0, 0x13 < (int)_DAT_8005e7b8)) {
      _DAT_80191c48 = 0;
      _DAT_80191c44 = 0;
      _DAT_80191c3c = _DAT_80191c3c + 1;
    }
    iVar1 = *(short *)((_DAT_80191cb8 & 0xfff) * 2 + -0x7ffb0800) * _DAT_80191cbc;
    uVar7 = (iVar6 >> 0xd) * 0x400 + 0x200U & 0xfff;
    local_30 = *(short *)(uVar7 * 2 + -0x7ffb0800) * iVar1 >> 0x18;
    local_2c = *(short *)((uVar7 + 0x400) * 2 + -0x7ffb0800) * iVar1 >> 0x18;
    if (((_DAT_8005e7b8 & 7) == 0) && (_DAT_80191cd4 = _DAT_80191cd4 + 1, 10 < (int)_DAT_80191cd4))
    {
      _DAT_80191cd4 = 10;
    }
  }
  else {
    _DAT_8005e7b8 = 0;
    _DAT_80191c90 = _DAT_80191c90 + _DAT_80191c50;
    _DAT_80191c94 = _DAT_80191c94 - _DAT_80191c50;
    _DAT_80191c50 = _DAT_80191c50 + 1;
    if (0x18 < (int)_DAT_80191c90) {
      _DAT_80191c90 = 0x19;
      func_0x8002d230(0x203,0xffffffff,0xffffffff,0xffffffff);
    }
    if ((int)_DAT_80191c94 < 0x68) {
      _DAT_80191c94 = 0x68;
    }
  }
  puVar2 = _DAT_80052e10;
  puVar8 = _DAT_80052e10 + 2;
  _DAT_80052e10 = _DAT_80052e10 + 7;
  func_0x8004aecc(puVar8);
  uVar5 = DAT_8009c73e;
  *(undefined1 *)(puVar2 + 3) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xd) = 0x80;
  *(undefined1 *)((int)puVar2 + 0xe) = 0x80;
  *(short *)(puVar2 + 4) = (short)local_30;
  *(short *)((int)puVar2 + 0x12) = (short)local_2c;
  *(undefined1 *)(puVar2 + 5) = DAT_8009c736;
  *(undefined1 *)((int)puVar2 + 0x15) = DAT_8009c737;
  uVar4 = DAT_8009c73c;
  *(undefined2 *)(puVar2 + 6) = 0x6c;
  *(undefined2 *)((int)puVar2 + 0x1a) = 0xf0;
  *(undefined2 *)((int)puVar2 + 0x16) = uVar4;
  func_0x8004af6c(puVar2,1,1,uVar5);
  puVar3 = _DAT_8006ee88;
  *puVar8 = *puVar8 & 0xff000000 | *_DAT_8006ee88 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar8 & 0xffffff;
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar8 & 0xffffff;
  *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
  FUN_8009acb4(0x80,0x80,0x80,local_30 + 0x194,local_2c,DAT_8009c736,DAT_8009c737,DAT_8009c73c,0x6c,
               0xf0,DAT_8009c73e,0,puVar3);
  FUN_8009ae4c(0x80,0x80,0x80,local_30 + 0x69,
               (int)(((_DAT_80191c90 & 0xffff) + local_2c) * 0x10000) >> 0x10,DAT_8009c676,
               DAT_8009c677,DAT_8009c67c,0xb0,0x4a,
               0xb0 - ((int)((uint)*(ushort *)
                                    (((_DAT_8005e7b8 & 3) * 0x400 + 0x400) * 2 + -0x7ffb0800) <<
                            0x10) >> 0x1a),
               (0x4a - ((int)*(short *)((_DAT_8005e7b8 & 3) * 0x800 + -0x7ffb0800) >>
                       (_DAT_80191cd4 & 0x1f))) * 0x10000 >> 0x10,DAT_8009c67e,0,2,_DAT_8006ee88);
  FUN_8009ae4c(0x80,0x80,0x80,local_30 + 0x119,
               (int)(((_DAT_80191c90 & 0xffff) + local_2c) * 0x10000) >> 0x10,DAT_8009c6a6,
               DAT_8009c6a7,DAT_8009c6ac,0x87,0x4a,
               0x87 - ((int)((uint)*(ushort *)
                                    (((_DAT_8005e7b8 & 3) * 0x400 + 0x400) * 2 + -0x7ffb0800) <<
                            0x10) >> 0x1a),
               (0x4a - ((int)*(short *)((_DAT_8005e7b8 & 3) * 0x800 + -0x7ffb0800) >>
                       (_DAT_80191cd4 & 0x1f))) * 0x10000 >> 0x10,DAT_8009c6ae,0,3,_DAT_8006ee88);
  FUN_8009ae4c(0x80,0x80,0x80,(int)(((uint)_DAT_80191ce0 + local_30) * 0x10000) >> 0x10,
               (int)(((_DAT_80191c94 & 0xffff) + local_2c) * 0x10000) >> 0x10,DAT_8009c646,
               DAT_8009c647,DAT_8009c64c,0xba,0x18,0xba,
               (int)(((ushort)(&DAT_8009c78c)[_DAT_8005e7b8] + 0x18) * 0x10000) >> 0x10,DAT_8009c64e
               ,0,0,_DAT_8006ee88);
  if (_DAT_80191cc0 == 0) {
    FUN_8009ae4c(0x40,0x40,0x40,(int)(((uint)_DAT_80191ce2 + local_30) * 0x10000) >> 0x10,
                 (int)(((_DAT_80191c94 & 0xffff) + local_2c +
                       (ushort)(&DAT_8009c7e4)[_DAT_8005e7b8] + 0x16) * 0x10000) >> 0x10,
                 DAT_8009c646,DAT_8009c647 + '\x18',DAT_8009c64c + 0x40,0xba,0x18,0xba,
                 (int)(((ushort)(&DAT_8009c78c)[_DAT_8005e7b8] + 0x18) * 0x10000) >> 0x10,
                 DAT_8009c64e,0,0,_DAT_8006ee88);
  }
  else {
    FUN_8009ae4c(0x80,0x80,0x80,(int)(((uint)_DAT_80191ce2 + local_30) * 0x10000) >> 0x10,
                 (int)(((_DAT_80191c94 & 0xffff) + local_2c +
                       (ushort)(&DAT_8009c7e4)[_DAT_8005e7b8] + 0x16) * 0x10000) >> 0x10,
                 DAT_8009c646,DAT_8009c647 + '\x18',DAT_8009c64c + 0x40,0xba,0x18,0xba,
                 (int)(((ushort)(&DAT_8009c78c)[_DAT_8005e7b8] + 0x18) * 0x10000) >> 0x10,
                 DAT_8009c64e,0,0,_DAT_8006ee88);
  }
  FUN_8009ae4c(0x80,0x80,0x80,(int)(((uint)_DAT_80191ce4 + local_30) * 0x10000) >> 0x10,
               (int)(((_DAT_80191c94 & 0xffff) + local_2c +
                     (ushort)(&DAT_8009c7e4)[_DAT_8005e7b8] + 0x2c) * 0x10000) >> 0x10,DAT_8009c646,
               DAT_8009c647 + '0',DAT_8009c64c + 0x40,0x79,0x18,0x79,
               (int)(((ushort)(&DAT_8009c78c)[_DAT_8005e7b8] + 0x18) * 0x10000) >> 0x10,DAT_8009c64e
               ,0,0,_DAT_8006ee88);
  if (_DAT_80191c30 == 0) {
    FUN_8009ae4c(0x40,0x40,0x40,(int)(((uint)_DAT_80191ce6 + local_30) * 0x10000) >> 0x10,
                 (int)(((_DAT_80191c94 & 0xffff) + local_2c +
                       (uint)(ushort)(&DAT_8009c7e4)[_DAT_8005e7b8] * 2 + 0x3f) * 0x10000) >> 0x10,
                 DAT_8009c646,DAT_8009c647 + 'H',DAT_8009c64c + 0x40,0x94,0x18,0x94,
                 (int)(((ushort)(&DAT_8009c78c)[_DAT_8005e7b8] + 0x18) * 0x10000) >> 0x10,
                 DAT_8009c64e,0,0,_DAT_8006ee88);
  }
  else {
    FUN_8009ae4c(0x80,0x80,0x80,(int)(((uint)_DAT_80191ce6 + local_30) * 0x10000) >> 0x10,
                 (int)(((_DAT_80191c94 & 0xffff) + local_2c +
                       (uint)(ushort)(&DAT_8009c7e4)[_DAT_8005e7b8] * 2 + 0x3f) * 0x10000) >> 0x10,
                 DAT_8009c646,DAT_8009c647 + 'H',DAT_8009c64c + 0x40,0x94,0x18,0x94,
                 (int)(((ushort)(&DAT_8009c78c)[_DAT_8005e7b8] + 0x18) * 0x10000) >> 0x10,
                 DAT_8009c64e,0,0,_DAT_8006ee88);
  }
  FUN_8009ae4c(0x80,0x80,0x80,(int)(((uint)_DAT_80191ce8 + local_30) * 0x10000) >> 0x10,
               (int)(((_DAT_80191c94 & 0xffff) + local_2c +
                     (uint)(ushort)(&DAT_8009c7e4)[_DAT_8005e7b8] * 2 + 0x53) * 0x10000) >> 0x10,
               DAT_8009c646,DAT_8009c647 + '`',DAT_8009c64c + 0x40,0x65,0x18,0x65,
               (int)(((ushort)(&DAT_8009c78c)[_DAT_8005e7b8] + 0x18) * 0x10000) >> 0x10,DAT_8009c64e
               ,0,0,_DAT_8006ee88);
  return;
}

