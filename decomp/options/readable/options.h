/* Reconstructed from current Studio instructions and the CE menu generator.
 * Ordinary o32 C. Runtime fields use exact addresses, not an invented monolith.
 * See ../README.md for which functions are actually imported by the build. */
#ifndef BAG2_OPTIONS_H
#define BAG2_OPTIONS_H
#include "../../character_select/readable/bag2_select_types.h"
#define OPT_U8(a) (*(u8 *)(a))
#define OPT_S8(a) (*(s8 *)(a))
#define OPT_U16(a) (*(u16 *)(a))
#define OPT_S16(a) (*(s16 *)(a))
#define OPT_S32(a) (*(s32 *)(a))
#define OPT_U32(a) (*(u32 *)(a))
#define g_OptionsSubmenu       OPT_U8(0x80191AB8)
#define g_OptionsPopupState    OPT_U8(0x80191AB9)
#define g_OptionsPopupX        OPT_S32(0x80191ABC)
#define g_OptionsPopupY        OPT_S32(0x80191AC0)
#define g_OptionsPopupWidth    OPT_S32(0x80191AC4)
#define g_OptionsPopupHeight   OPT_S32(0x80191AC8)
#define g_OptionsPopupTargetW  OPT_S32(0x80191ACC)
#define g_OptionsPopupTargetH  OPT_S32(0x80191AD0)
#define g_OptionsPopupNext     OPT_U8(0x80191AD4)
#define g_OptionsRow           OPT_U8(0x80191AD5)
#define g_OptionsPopupArmed    OPT_S32(0x80191AF0)
#define g_OptionsPopupDelay    OPT_S32(0x80191AF4)
#define g_OptionsPopupStepW    OPT_S32(0x80191AF8)
#define g_OptionsPopupStepH    OPT_S32(0x80191AFC)
#define g_OptionsCursorMode    OPT_S32(0x80191B50)
#define g_OptionsCursorTick    OPT_S32(0x80191B54)
#define g_OptionsTransitionOn OPT_S32(0x80191BE4)
#define g_OptionsBrightening  OPT_S32(0x80191BE8)
#define g_OptionsBrightness   OPT_S32(0x80191BEC)

/* Reviewed external entries. Bindings are guarded by the C importer. */
void Options_DrawPopupFrame(int x, int y, s16 inner_w, int inner_h,
                            u8 r, u8 g, u8 b, u8 palette);
void Options_DrawBlendRect(int r, int g, int b, int x, int y,
                           int w, int h, int blend_mode, int enabled);
int Sound_PlayEffect(int effect, int bank, int pan, int volume);
void Options_PopupAnimateOpen(void);
int Options_TransitionUpdate(void);
void Options_TransitionStart(void);
int Options_TransitionAtPeak(void);
#endif

