
/* Compiled C for Rivals: select_pool.c / tools/options_menus/rivals_menu.c. Exact ELF extent; no
   byte changes. See notes/rivals_roster_20261028/HANDOFF.md. */

uint CE_Rivals_ExcludeClones(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  if ((DAT_8004f687 & 0x20) == 0) {
    uVar4 = 0;
    uVar2 = param_3;
    do {
      if ((uVar2 & 1) != 0) {
        iVar3 = -0x7ffafff4;
        uVar2 = 0xc;
        do {
          if ((uint)*(byte *)(iVar3 + 0x2684) == (uint)*(byte *)(param_2 + uVar4)) {
            param_1 = param_1 & ~(1 << (uVar2 & 0x1f));
          }
          if (*(byte *)(param_2 + uVar4) == uVar2) {
            param_1 = param_1 & ~(1 << (*(byte *)(iVar3 + 0x2684) & 0x1f));
          }
          uVar1 = uVar2 + 1;
          iVar3 = uVar2 + 0x80050001;
          uVar2 = uVar1;
        } while (uVar1 != 0x12);
      }
      uVar4 = uVar4 + 1;
      uVar2 = param_3 >> (uVar4 & 0x1f);
    } while (uVar4 != 0x11);
  }
  return param_1;
}


