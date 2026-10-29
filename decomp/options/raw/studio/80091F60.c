/* GENERATED raw Ghidra output. Not editable build input. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_80091f60(undefined1 param_1,undefined1 param_2,undefined1 param_3,short param_4,
                undefined2 param_5,undefined4 param_6,int param_7,undefined4 param_8,byte *param_9)

{
  byte bVar1;
  uint *puVar2;
  uint *puVar3;
  short sVar4;
  uint *puVar5;
  uint uVar6;
  char cVar7;
  char cVar8;
  int iVar9;
  int local_34;
  
  iVar9 = 0;
  local_34 = func_0x8004b59c(param_9);
  if (0 < local_34) {
    do {
      puVar2 = _DAT_80052e10;
      bVar1 = *param_9;
      if (bVar1 != 0x20) {
        if (bVar1 == 0x61) {
          cVar8 = '.';
          cVar7 = 'O';
        }
        else if (bVar1 == 0x65) {
          cVar8 = 'H';
          cVar7 = 'i';
        }
        else {
          cVar8 = (char)((*param_9 - 0x41) % 7) * '\x1a' + 'H';
          cVar7 = (char)((*param_9 - 0x41) / 7) * '\r' + '(';
        }
        puVar5 = _DAT_80052e10 + 2;
        _DAT_80052e10 = _DAT_80052e10 + 7;
        func_0x8004aecc(puVar5);
        uVar6 = (uint)DAT_8009bdda;
        if (param_7 != 0) {
          func_0x8004ad9c(puVar5,1);
          uVar6 = uVar6 | (param_7 + -1) * 0x20;
        }
        *(undefined1 *)(puVar2 + 3) = param_1;
        *(undefined1 *)((int)puVar2 + 0xd) = param_2;
        *(undefined1 *)((int)puVar2 + 0xe) = param_3;
        *(short *)(puVar2 + 4) = param_4 + (short)iVar9;
        *(char *)(puVar2 + 5) = cVar8;
        *(char *)((int)puVar2 + 0x15) = cVar7;
        *(undefined2 *)((int)puVar2 + 0x12) = param_5;
        sVar4 = DAT_8009bdd8;
        *(undefined2 *)(puVar2 + 6) = 0x1a;
        *(undefined2 *)((int)puVar2 + 0x1a) = 0xc;
        *(short *)((int)puVar2 + 0x16) = sVar4 + 0x80;
        func_0x8004af6c(puVar2,1,1,uVar6);
        puVar3 = _DAT_8006ee74;
        iVar9 = iVar9 + 0x1b;
        puVar2[2] = puVar2[2] & 0xff000000 | *_DAT_8006ee74 & 0xffffff;
        *puVar3 = *puVar3 & 0xff000000 | (uint)puVar5 & 0xffffff;
        *puVar2 = *puVar2 & 0xff000000 | (uint)puVar5 & 0xffffff;
        *puVar3 = *puVar3 & 0xff000000 | (uint)puVar2 & 0xffffff;
      }
      param_9 = param_9 + 1;
      local_34 = local_34 + -1;
    } while (local_34 != 0);
  }
  return iVar9;
}

