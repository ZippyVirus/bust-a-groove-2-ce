/* retry_menu.h -- NEW CE: the RETRY / QUIT helpers shared by the pause menu and Practice's result
 * screen (retry_menu.c). */
#ifndef RETRY_MENU_H
#define RETRY_MENU_H
int  Menu_Choose(u32 pressed, u32 first, u32 second);
void Menu_Confirm(void);
#endif
