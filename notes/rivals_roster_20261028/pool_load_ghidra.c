
/* Compiled C for Rivals: select_pool.c / tools/options_menus/rivals_menu.c. Exact ELF extent; no
   byte changes. See notes/rivals_roster_20261028/HANDOFF.md. */

uint CE_Pool_Load(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = 0x30000;
  iVar1 = CE_Pool_SaveBase(0x30000);
  uVar4 = (uint)*(byte *)(iVar1 + 0x91);
  uVar2 = (*(ushort *)(iVar1 + 0x45) & 0x40) << 0xc;
  uVar3 = (uint)*(byte *)(iVar1 + 0x47) << 10 & uVar3 | *(ushort *)(iVar1 + 0x45) & 0xffffffbf;
  if ((uVar4 & 3) == 3) {
    uVar2 = (uVar4 & 0x20) << 1 | (uVar4 & 0xc) << 0x11 | (uVar4 & 0x10) << 0x12 | uVar2 | uVar3;
  }
  else {
    uVar2 = uVar2 | uVar3 & 0xfffff7ff;
  }
  return uVar2 ^ 0x7bf;
}


