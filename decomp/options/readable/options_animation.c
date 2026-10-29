/* Current retail behavior, reconstructed with named fields. These four whole
 * functions are build inputs. Do not change behavior accidentally while naming
 * things: drawing precedes stepping; the transition query tests unsigned >=252.
 */
#include "options.h"

/* 800951E8..800952DB. The dispatcher selects this while a box grows. */
void Options_PopupAnimateOpen(void)
{
    if (g_OptionsPopupArmed == 0) {
        Options_DrawPopupFrame(g_OptionsPopupX, g_OptionsPopupY,
            (s16)g_OptionsPopupWidth, g_OptionsPopupHeight, 128, 128, 128, 0);
        int width = g_OptionsPopupWidth + g_OptionsPopupStepW;
        int height = g_OptionsPopupHeight + g_OptionsPopupStepH;
        if (width >= g_OptionsPopupTargetW) width = g_OptionsPopupTargetW;
        if (height >= g_OptionsPopupTargetH) height = g_OptionsPopupTargetH;
        g_OptionsPopupWidth = width;
        g_OptionsPopupHeight = height;
        if (width == g_OptionsPopupTargetW && height == g_OptionsPopupTargetH)
            g_OptionsPopupState = g_OptionsPopupNext;
    } else if (g_OptionsPopupDelay >= 0) {
        g_OptionsPopupArmed = 0;
        g_OptionsPopupWidth = 0;
        g_OptionsPopupHeight = 0;
    }
}

/* 80096254..8009636B. Panel flash, not a full-screen black fade.
 * First rises from 180 toward 255 in increments of 5, then falls to 180.
 * Preserve the strict comparisons: crossing an endpoint changes the phase. */
int Options_TransitionUpdate(void)
{
    if (g_OptionsTransitionOn) {
        int grey;
        Options_DrawBlendRect(120, 176, 208, 42, 49, 393, 154, 2, 1);
        grey = (u8)g_OptionsBrightness;
        Options_DrawBlendRect(grey, grey, grey, 42, 49, 393, 154, 3, 1);
        if (!g_OptionsBrightening) {
            g_OptionsBrightness -= 5;
            if (g_OptionsBrightness < 180) {
                g_OptionsBrightness = 180;
                g_OptionsTransitionOn = 0;
            }
        } else {
            g_OptionsBrightness += 5;
            if (g_OptionsBrightness > 255) {
                g_OptionsBrightness = 255;
                g_OptionsBrightening = 0;
            }
        }
    }
    return 1;
}

/* 8009636C..8009638B. Deliberately does not reset brightness. */
void Options_TransitionStart(void)
{
    g_OptionsTransitionOn = 1;
    g_OptionsBrightening = 1;
    OPT_S32(0x80191B5C) = 1;
}

/* 8009638C..800963CF. Completion is a narrow rising-phase window. Raising
 * speed without adapting this test can skip the window and strand an exit. */
int Options_TransitionAtPeak(void)
{
    return g_OptionsTransitionOn != 0 && g_OptionsBrightening != 0 &&
           OPT_U32(0x80191BEC) >= 252u;
}
