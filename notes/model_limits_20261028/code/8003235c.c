
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8003235c(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined2 *puVar3;
  undefined4 *puVar4;
  undefined4 local_20 [2];
  
  iVar1 = TimTable_DecompressUpload(&PTR_DAT_8005623c,param_1,0);
  Archive_GetChild(param_1,iVar1,local_20);
  FUN_8001f7e0(local_20[0],DAT_80010e54);
  puVar4 = (undefined4 *)(&PTR_PTR_800548cc)[DAT_8008a318 & 0x1f];
  if (*(char *)*puVar4 != '\0') {
    puVar3 = &DAT_8005653c;
    puVar2 = puVar4;
    do {
      *(undefined2 *)((int)puVar2 + 6) = *puVar3;
      *(undefined2 *)(puVar2 + 2) = puVar3[1];
      *(undefined2 *)((int)puVar2 + 10) = puVar3[2];
      *(undefined2 *)(puVar2 + 3) = puVar3[3];
      puVar2 = puVar2 + 0xc;
      puVar3 = puVar3 + 4;
    } while (*(char *)*puVar2 != '\0');
  }
  iVar1 = TimTable_DecompressUpload(puVar4,param_1,iVar1 + 1);
  Archive_GetChild(param_1,iVar1,local_20);
  Sound_OpenBankGroup(local_20[0],0);
  if ((DAT_8008a318 != 0xff) && (DAT_8008a319 != -1)) {
    _DAT_8008a2f0 = _DAT_8008a304;
    iVar1 = Archive_GetChild(param_1,iVar1 + 1,local_20);
    Memcpy_Fast(_DAT_8008a2f0,local_20[0],iVar1);
    _DAT_8008a2f4 = _DAT_8008a2f0 + iVar1 + 3U & 0xfffffffc;
  }
  return;
}


