/* MANUALLY RECONSTRUCTED legacy NEW CE code, analysis only.
 * Patch-defined code, not original retail decompilation. See annotations.json
 * and candidate byte evidence for later Studio overrides of these producers.
 */
#include <stdint.h>
#define U8(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define U32(a) (*(volatile uint32_t *)(uintptr_t)(a))
extern void GameFlow_Init(void);             /* overlay #4 800972BC */
extern void Title_Update(void);              /* overlay #2 80098A5C */

/* 8002ECF0..8002ED47: the original hook set s1=requested track and
 * continued inside Xa_Play at 80035770, rather than returning a C value.
 * These exact tests include the branch-delay ANDs in the patch listing.
 */
int CE_SoundtrackTrack_Legacy(int track, uint8_t settings)
{
    unsigned bit;
    switch (track) {
    case 7: bit = 1; break;
    case 4: bit = 2; break;
    case 5: bit = 4; break;
    case 2: bit = 8; break;
    default: return track;
    }
    return settings & bit ? track + 16 : track;
}

/* 8002ED4C..8002ED8B: full ending-viewer state-14 wrapper. The original
 * clears the flag before queueing a mode change and does not call GameFlow_Init
 * on that path. 80060CC4 is one byte; the other two state fields are words.
 */
void CE_ViewerDispatch_Legacy(void)
{
    if (!U8(0x8002ED48)) {
        GameFlow_Init();
        return;
    }
    U8(0x8002ED48) = 0;
    U32(0x8005E7B4) = 33;
    U8(0x80060CC4) = 3;
    U32(0x80060CC0) = 26;
}

/* 8002ED8C..8002ED97. */
void CE_TitleCancelViewer_Legacy(void)
{
    U8(0x8002ED48) = 0;
    Title_Update();
}

/* NEW CE 80018920..8001898B, patch-defined Debug Stage Select dispatcher.
 * Current accepted Studio/compiled select logic has additional identity rules;
 * this records this producer's historical behavior, not the whole current picker.
 */
void CE_DebugFightDispatch_Legacy(void)
{
    if (U8(0x8002ED48) != 2) {
        CE_ViewerDispatch_Legacy();
        return;
    }
    U8(0x8002ED48) = 0;
    uint32_t opponent = U32(0x8005FB90);
    if (U8(0x8005FB58) == 2)
        opponent = 19;
    for (unsigned route = 0; route < 4; ++route)
        U8(0x800526AC + route * 17) = (uint8_t)opponent;
    U32(0x8005FB90) = 0;
    U8(0x8005FB58) = 0;
    U8(0x8005FBB8) = 0;
    U8(0x8005FC7C) = 0;
    GameFlow_Init();
}
