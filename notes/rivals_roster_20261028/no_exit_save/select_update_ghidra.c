
/* Compiled C for Rivals: select_pool.c / tools/options_menus/rivals_menu.c. Exact ELF extent; no
   byte changes. See notes/rivals_roster_20261028/HANDOFF.md. */

void CE_Pool_SelectUpdate(void)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  undefined1 uVar6;
  uint uVar7;
  uint uVar8;
  ushort *puVar9;
  
  if (cRam8002ed48 == '\x02') {
    func_0x800a8c00();
    return;
  }
  if (cRam8002ed48 == '\x04') {
    uVar8 = 0x80050000;
    uVar3 = CE_Pool_Load();
    uVar7 = (uint)*(char *)(uVar8 | 0xfbb8);
    if (iRam80096cbc == 0) {
      puVar4 = (uint *)((char *)(uVar8 | 0xfbb8) + uVar7 * 4 + -0x28);
      uVar8 = *puVar4;
      if ((0x17 < uVar8) || ((uRam80096ccc >> (uVar8 & 0x1f) & 1) == 0)) {
        *puVar4 = 0;
      }
    }
    *(undefined2 *)((uVar7 ^ 1) * 8 + -0x7ffa029e) = 0;
    if (cRam80096ce1 == '\0') {
      if (*(char *)(uVar7 * 0x20 + -0x7ff690e6) == '\x01') {
        puVar9 = (ushort *)(uVar7 * 8 + -0x7ffa029e);
        uVar1 = *puVar9;
        if (((uVar1 & 0x60) != 0) &&
           (uVar7 = 1 << ((int)*(char *)(uVar7 * 0x20 + -0x7ff690ea) & 0x1fU),
           (uVar7 & uRam80096ccc) != 0)) {
          uVar3 = uVar3 ^ uVar7;
          func_0x800925b8(uVar3);
          func_0x8002d230(((uVar7 & uVar3) != 0) + 0x200,0xffffffff,0xffffffff,0xffffffff);
        }
        uVar2 = 0xf68f;
        if ((uVar3 & uRam80096ccc) != 0) {
          uVar2 = 0xf69f;
        }
        *puVar9 = uVar1 & uVar2;
      }
    }
    uVar7 = 0;
    uVar3 = uVar3 & uRam80096ccc;
    iVar5 = -0x7ff68ff4;
    uRam80096cd0 = uVar3;
    do {
      uVar6 = 0x30;
      if ((uVar3 >> (uVar7 & 0x1f) & 1) != 0) {
        uVar6 = 0x80;
      }
      uVar7 = uVar7 + 1;
      *(undefined1 *)(iVar5 + 0x18) = uVar6;
      iVar5 = iVar5 + 0x1c;
    } while (uVar7 != 0x18);
    func_0x8008f9b0();
    if ((cRam80096ce1 != '\0') && (sRam80096cdc == 6)) {
      sRam80096cdc = 0x14;
    }
    return;
  }
  if ((((cRam8002ed48 == '\0') && ((bRam8004f687 & 0x10) != 0)) && (sRam8005e6a4 == 1)) &&
     (cRam8005fc7c == '\0')) {
    CE_Rivals_Refill();
  }
  func_0x8008f9b0();
  return;
}


