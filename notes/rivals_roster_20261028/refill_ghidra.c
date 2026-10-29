
/* Compiled C for Rivals: select_pool.c / tools/options_menus/rivals_menu.c. Exact ELF extent; no
   byte changes. See notes/rivals_roster_20261028/HANDOFF.md. */

void CE_Rivals_Refill(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  char *pcVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  
  iVar13 = (uint)bRam8005fb50 * 0x11;
  iVar10 = iVar13 + -0x7ffad954;
  iVar1 = 0;
  iVar6 = iVar13;
  do {
    pcVar8 = (char *)(iVar10 + iVar1);
    iVar1 = iVar1 + 1;
    if (*pcVar8 != *(char *)(iVar6 + -0x7ffd1076)) {
      return;
    }
    iVar6 = iVar13 + iVar1;
  } while (iVar1 != 0x11);
  uVar2 = CE_Pool_Load();
  uVar2 = uVar2 & uRam80096ccc;
  if (uVar2 == 0) {
    uVar2 = 0x7bf;
  }
  func_0x80094690();
  uVar11 = 0;
  uVar12 = 0;
  uVar9 = 0;
  do {
    if ((uVar9 & 1) == 0) {
      uVar9 = 0;
      if ((0xffU >> (uVar11 & 0x1f) & 1) != 0) {
        uVar9 = 0xff;
      }
      if ((0x1c1fU >> (uVar11 & 0x1f) & 1) != 0) {
        uVar9 = uVar9 | 0x1c1f;
      }
      if ((0x1f07U >> (uVar11 & 0x1f) & 1) != 0) {
        uVar9 = uVar9 | 0x1f07;
      }
      if ((0x1e307U >> (uVar11 & 0x1f) & 1) != 0) {
        uVar9 = uVar9 | 0x1e307;
      }
      uVar9 = uVar9 & uVar12;
      uVar3 = func_0x800945fc(uVar2,iVar10,uVar9);
      iVar13 = 0xff;
      do {
        do {
          uVar4 = func_0x8004b5dc();
          uVar5 = uVar4 & 0x1f;
        } while ((uVar3 >> (uVar4 & 0x1f) & 1) == 0);
        if (uVar5 == 0x12) {
          uVar5 = 0x13;
        }
        else if ((0x480000U >> uVar5 & 1) == 0) {
          if (uVar5 == 0x14) {
            uVar5 = 0x15;
          }
        }
        else {
          uVar5 = 0x14;
        }
        uVar7 = 0;
        uVar4 = uVar9;
        while( true ) {
          if (((uVar4 & 1) != 0) && (*(byte *)(iVar10 + uVar7) == uVar5)) break;
          uVar7 = uVar7 + 1;
          uVar4 = uVar9 >> (uVar7 & 0x1f);
          if (uVar7 == 0x11) {
            *(char *)(iVar10 + uVar11) = (char)uVar5;
            goto LAB_800a1f4c;
          }
        }
        iVar13 = iVar13 + -1;
      } while (0 < iVar13);
      *(char *)(iVar10 + uVar11) = (char)uVar5;
LAB_800a1f4c:
      uVar12 = uVar12 | 1 << (uVar11 & 0x1f);
    }
    uVar11 = uVar11 + 1;
    uVar9 = 0x19080 >> (uVar11 & 0x1f);
    if (uVar11 == 0x11) {
      return;
    }
  } while( true );
}


