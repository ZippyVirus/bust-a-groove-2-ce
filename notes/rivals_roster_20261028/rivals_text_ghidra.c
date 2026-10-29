
/* WARNING: Control flow encountered bad instruction data */
/* Compiled C for Rivals: select_pool.c / tools/options_menus/rivals_menu.c. Exact ELF extent; no
   byte changes. See notes/rivals_roster_20261028/HANDOFF.md. */

void CE_RivalsText(int param_1)

{
  int in_stack_00000010;
  
  if ((((DAT_8009e58c == '\x05') && (in_stack_00000010 == 0x92)) && (param_1 == 0x80)) &&
     ((DAT_8004f687 & 0x10) == 0)) {
    return;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


