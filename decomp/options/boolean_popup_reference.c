/* Reviewed retail excerpts, not build inputs and not new CE code.
 * Reconciled with canonical Studio 2026-11-02, Title and Options.
 * Evidence: raw/studio/8009311C.{c,json}, 800952DC.{c,json}, live Ghidra
 * decompiler, and notes/widescreen_followup_20261102/native_popup.asm.
 * Only the drawing/setup excerpts are represented here, not all main-list logic.
 */
#include "readable/options.h"

/* Notation for the repeated DR_TPAGE+SPRT allocation, fully expanded in
 * readable/options_draw.c::sprite. It preserves sprite UV, CLUT and OT order. */
extern void ReviewedSprite(unsigned descriptor, int x,int y,int du,int dv,
                           int w,int h,int palette,int r,int g,int b);

/* Options_MainList 8009311C, Vibration-open branch. The current CE row Y is
 * 118; retail's 143 was moved by the existing Options row-layout patch.
 * Confirmed: byte 80191AD8 is choice, 0=ON, 1=OFF, inverse of save byte.
 */
void Reference_VibrationOpen_excerpt(void)
{
    g_OptionsPopupState=1;
    g_OptionsPopupX=234;
    g_OptionsPopupY=118;
    g_OptionsPopupTargetW=42;
    g_OptionsPopupTargetH=10;
    g_OptionsPopupNext=g_OptionsRow;
    g_OptionsPopupArmed=1;
    g_OptionsPopupDelay=0;
    g_OptionsPopupStepW=8;
    OPT_U8(0x80191AD8)=OPT_U8(0x8004F666)==0;
    g_OptionsPopupStepH=g_OptionsRow; /* row 2, hence step 2 */
    Sound_PlayEffect(0x201,-1,-1,-1);
}

/* 800952DC Options_UpdateBooleanPopup drawing excerpt [Confirmed]. It also
 * handles the save-confirmation prompt, so do not name the whole routine
 * Vibration-only. With popup state 2, the indexed choice is at 80191AD8.
 * ON uses the first 30x8 strip, OFF the next 41x8 strip, and choice 0/1
 * respectively adds 0x40 to the base CLUT. The exact offsets are +3/+14,
 * not the earlier CE approximation +3/+15.
 */
void Reference_BooleanPopupDrawing_excerpt(void)
{
    unsigned choice=OPT_U8(0x80191AD6+g_OptionsPopupState);
    ReviewedSprite(0x8009C020,g_OptionsPopupX+8,g_OptionsPopupY+3,
                   0,0,30,8,choice==0,128,128,128);
    ReviewedSprite(0x8009C020,g_OptionsPopupX+8,g_OptionsPopupY+14,
                   0,8,41,8,choice==1,128,128,128);
    Options_DrawPopupFrame(g_OptionsPopupX,g_OptionsPopupY,
        (s16)g_OptionsPopupTargetW,g_OptionsPopupTargetH,128,128,128,0);
}
