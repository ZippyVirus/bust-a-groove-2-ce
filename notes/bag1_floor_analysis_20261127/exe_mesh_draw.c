==== FUNCTION 80016988 .. 80016b0f
// callers: 80016ad8 80016ae8 80037c6c

void FUN_80016988(int param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  undefined1 auStack_38 [32];
  
  if (param_1 != 0) {
    iStack_48 = *param_3 * *(int *)(param_1 + 8) >> 0xc;
    iStack_44 = param_3[1] * *(int *)(param_1 + 0xc) >> 0xc;
    iVar1 = param_1 + 0x2c;
    iStack_40 = param_3[2] * *(int *)(param_1 + 0x10) >> 0xc;
    FUN_8001e0a8(iVar1,*(undefined4 *)(param_1 + 0x28));
    *(int *)(param_1 + 0x40) = *(int *)(*(int *)(param_1 + 0x28) + 0x14) * *param_3 >> 0xc;
    *(int *)(param_1 + 0x44) = *(int *)(*(int *)(param_1 + 0x28) + 0x18) * param_3[1] >> 0xc;
    *(int *)(param_1 + 0x48) = *(int *)(*(int *)(param_1 + 0x28) + 0x1c) * param_3[2] >> 0xc;
    FUN_8004ab6c(param_2,iVar1,auStack_38);
    FUN_8001e0a8(iVar1,auStack_38);
    FUN_8004aa5c(uRam80069368,auStack_38,param_1 + 0x4c);
    FUN_800168d4(iVar1,&iStack_48);
    FUN_8004ab6c(0x800613b8,iVar1,param_1 + 0x6c);
    FUN_80016988(*(undefined4 *)(param_1 + 0xe4),param_2,param_3);
    FUN_80016988(*(undefined4 *)(param_1 + 0xe8),auStack_38,&iStack_48);
  }
  return;
}


==== FUNCTION 8002dc18 .. 8002dc4f
// callers: 80037c74 80030774 80031464

void FUN_8002dc18(void)

{
  FUN_8002db38();
  return;
}


==== FUNCTION 8002ded0 .. 8002df07
// callers: 80037c90

void FUN_8002ded0(void)

{
  FUN_8002dc50();
  return;
}


==== FUNCTION 8002e268 .. 8002e47b
// callers: 800314d8

void FUN_8002e268(undefined4 param_1)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  undefined2 uVar4;
  undefined1 auStack_68 [32];
  undefined2 uStack_48;
  undefined2 uStack_46;
  undefined2 uStack_44;
  undefined2 uStack_42;
  undefined2 uStack_40;
  undefined2 uStack_3e;
  undefined2 uStack_3c;
  undefined2 uStack_3a;
  undefined2 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  
  if (0 < psRam80069368[1]) {
    uStack_48 = 0x1000;
    uStack_44 = 0;
    uStack_42 = 0;
    uStack_40 = 0;
    uStack_3e = 0;
    uStack_3c = 0;
    uStack_46 = (undefined2)((*psRam80069368 * -0x1000) / (int)psRam80069368[1]);
    uStack_38 = 0x1000;
    uStack_2c = 0;
    uStack_30 = 0;
    uStack_34 = 0;
    uStack_3a = (undefined2)((psRam80069368[2] * -0x1000) / (int)psRam80069368[1]);
    FUN_8004ab6c(0x800613b8,&uStack_48,auStack_68);
    puVar1 = puRam80056d48;
    puRam80056d48 = puRam80056d48 + 3;
    FUN_8004db5c(puVar1,0,0);
    iVar3 = iRam800774e4;
    *puVar1 = *puVar1 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3f9c) & 0xffffff;
    *(uint *)(iVar3 + 0x3f9c) = *(uint *)(iVar3 + 0x3f9c) & 0xff000000 | (uint)puVar1 & 0xffffff;
    FUN_8002e18c(param_1);
    puVar1 = puRam80056d48;
    puRam80056d48 = puRam80056d48 + 3;
    FUN_8004db5c(puVar1,1,1);
    iVar3 = iRam800774e4;
    puVar2 = puRam80056d48;
    puRam80056d48 = puRam80056d48 + 2;
    *puVar1 = *puVar1 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3f9c) & 0xffffff;
    *(uint *)(iVar3 + 0x3f9c) = *(uint *)(iVar3 + 0x3f9c) & 0xff000000 | (uint)puVar1 & 0xffffff;
    uVar4 = FUN_8004f96c(0,2,0,0);
    FUN_8004fbec(puVar2,1,1,uVar4);
    iVar3 = iRam800774e4;
    *puVar2 = *puVar2 & 0xff000000 | *(uint *)(iRam800774e4 + 0x3f9c) & 0xffffff;
    *(uint *)(iVar3 + 0x3f9c) = *(uint *)(iVar3 + 0x3f9c) & 0xff000000 | (uint)puVar2 & 0xffffff;
  }
  return;
}


==== FUNCTION 8004b47c .. 8004b4a7
// callers: 8001ccf4 80035f80 800361d8 80037ae8 8001e250 800313b8 8003669c

int FUN_8004b47c(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined4 in_zero;
  undefined4 in_at;
  int iVar1;
  undefined4 uVar2;
  
  setCopReg(2,in_zero,*param_1);
  setCopReg(2,in_at,param_1[1]);
  copFunction(2,0x180001);
  uVar2 = getCopReg(2,0xe);
  *param_2 = uVar2;
  uVar2 = getCopReg(2,8);
  *param_3 = uVar2;
  uVar2 = getCopControlWord(2,0xf800);
  iVar1 = getCopReg(2,0x9800);
  *param_4 = uVar2;
  return iVar1 >> 2;
}


==== FUNCTION 8004b1fc .. 8004b21b
// callers: 80037a08 8003076c 80031454

void FUN_8004b1fc(int param_1,int param_2,int param_3)

{
  setCopControlWord(2,0x6800,param_1 << 4);
  setCopControlWord(2,0x7000,param_2 << 4);
  setCopControlWord(2,0x7800,param_3 << 4);
  return;
}


==== FUNCTION 8004b05c .. 8004b08b
// callers: 80037a14 80030758 80031440

void FUN_8004b05c(undefined4 *param_1)

{
  setCopControlWord(2,0x8000,*param_1);
  setCopControlWord(2,0x8800,param_1[1]);
  setCopControlWord(2,0x9000,param_1[2]);
  setCopControlWord(2,0x9800,param_1[3]);
  setCopControlWord(2,0xa000,param_1[4]);
  return;
}


