/* Single-controller VS-style debug selection. Called only for request mode 2.
 * Both visual cursor sides retain their identity; only pad samples are routed.
 * Native VS layout, portraits, stage picker and cancellation animations run. */
#include "../bag2_select_externals.h"
void Native_CharacterSelect_Update(void);
void CE_DebugSelect_Update(void)
{
    SelectScreenState *s=&g_SelectScreen;
    SelectCursor *p=&g_SelectCursor[0], *q=&g_SelectCursor[1];
    u16 held=PAD_HELD(0),pressed=PAD_PRESSED(0);
    int second;
    g_GameType=2; g_ActiveSide=0; g_ChallengerFlag=0;
    /* Debugging must expose every stage, including Robo-Z's native restriction. */
    s->stage_mask |= 0x7FFFu;
    if (s->state==SELECT_STATE_SETUP_CURSORS) {
        g_PanelSlot[0].x=0;g_PanelSlot[0].y=0;
        g_PanelSlot[1].x=360;g_PanelSlot[1].y=0;
        g_SelectIconGroup.origin.x=256;
    }
    /* Stage cancellation reopens P1, then permits a fresh P2 choice. */
    if (s->state==SELECT_STATE_CHOOSING && p->state==CURSOR_CHOOSING && q->state==CURSOR_DECIDED) {
        q->state=CURSOR_CHOOSING;q->command_mode=0;
    }
    second=s->state==SELECT_STATE_CHOOSING && p->state==CURSOR_DECIDED;
    if (second && q->state==CURSOR_CHOOSING && (pressed&PAD_TRIANGLE)) {
        p->state=CURSOR_CHOOSING;p->command_mode=0;
        Portrait_Upload(p);second=0;pressed&=~PAD_TRIANGLE;
    }
    PAD_HELD(0)=second?0:held; PAD_PRESSED(0)=second?0:pressed;
    PAD_HELD(1)=second?held:0; PAD_PRESSED(1)=second?pressed:0;
    if (s->state==SELECT_STATE_STAGE_SELECT) g_SelectCursor[2].side=0;
    Native_CharacterSelect_Update();
    if (s->exiting && s->exit_state==6) s->exit_state=20;
    /* Discard the routed samples. The next frame's pad poll supplies new ones. */
    PAD_HELD(0)=held;PAD_PRESSED(0)=pressed;
    PAD_HELD(1)=0;PAD_PRESSED(1)=0;
}
