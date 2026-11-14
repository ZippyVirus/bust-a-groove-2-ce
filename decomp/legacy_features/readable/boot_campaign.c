/* MANUALLY RECONSTRUCTED, analysis-only. USA retail unless marked NEW CE.
 * All accesses retain the observed width. Names that imply purpose are
 * provisional unless annotations.json marks them Confirmed. No build ownership
 * transfers: the original executable/overlay and guarded patches still own bytes.
 */
#include <stdint.h>
#define U8(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define U16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define U32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define S32(a) (*(volatile int32_t *)(uintptr_t)(a))

extern int32_t BiosRand(void);                 /* resident 8004B5DC */
extern void Xa_Update(int);                   /* resident 80035AA8 */
extern void Resident_8002CFCC(void);           /* purpose not resolved here */
extern void Resident_8002C7F0(void);
extern void Resident_8002C9CC(void);
extern void Title_DrawLogoFrame(void);        /* title overlay 8008FA48 */
extern void IntroMovie_UpdateDecoder(void);   /* title overlay 800981B8 */
extern void IntroMovie_StopDecoder(void);     /* title overlay 800982EC */

/* Main Executable 8001FE24..8001FEF3, whole function (208 bytes).
 * Verified instruction-by-instruction against untouched USA, including stores
 * after RA reload and the stack-pop delay slot. Signed %4 follows the assembly's
 * negative-value correction too; normal BIOS rand() returns nonnegative values.
 * No CE restore/randomizer is part of the retail body.
 */
void Campaign_InitNewRun(void)
{
    U32(0x8005FBA4) = 0;
    U8(0x8005FB61) = 0;
    U8(0x8005FB50) = (uint8_t)(BiosRand() % 4);
    U8(0x8005FB51) = 0;
    U8(0x8005FB71) = 0;
    U8(0x8005FB78) = 1;
    for (unsigned i = 1; i < 17; ++i)
        U8(0x8005FB78 + i) = 0;
    U8(0x8005FC7C) = 0;
    U8(0x8005FBBE) = 0;
    U8(0x8005FBD8) = 0;
    U32(0x8005FB90) = 0;
    U8(0x8005FBBC) = 0;
    U32(0x8005FB94) = 2;
    U8(0x8005FBBD) = 0;
    U16(0x8005FB56) = 0;
    U8(0x8005FB4C) = 0;
}

/* Title overlay 8008FEF8: transition when logo index is outside 0..3. */
void Title_FinishLogos(void)
{
    Resident_8002C9CC();
    U32(0x8005E7B8) = 0;
    U32(0x8005E7BC) = 0;
    U32(0x8005E7C0) = 0;
    U32(0x8005E7B4) = 4;
}

/* Title overlay 8008F92C. The original uses comparisons against 1/2/3;
 * the unsigned test below has the same result for every 32-bit logo index.
 * The drawing helper remains binary. This is not a reconstruction of it.
 */
void Title_UpdateLogos(void)
{
    Xa_Update(0);
    Resident_8002CFCC();
    Resident_8002C7F0();
    if (U32(0x8005E7B8) <= 3)
        Title_DrawLogoFrame();
    else
        Title_FinishLogos();
}

/* NEW CE 8002ED98..8002EDE7: full skip wrapper. Start wins over Cross
 * when pressed simultaneously. Both controller edges are read as halfwords.
 * Tail-jump in machine code; a regular C call expresses the same observable
 * state changes but does not preserve its machine-level tail ABI by itself.
 */
void CE_UpdateLogos(void)
{
    uint16_t pressed = U16(0x8005FD62) | U16(0x8005FD6A);
    if (pressed & 0x800) {
        U32(0x8005E7B8) = 4;
    } else if (pressed & 0x40) {
        U32(0x8005E7BC) = 3;
        U32(0x8005E7C0) = 59;
    }
    Title_UpdateLogos();
}

/* Title overlay 800924F0. Shared retail/CE implementation: retail passes
 * 0x800; the legacy patch changes ONLY its AND immediate to 0x840.
 * Even after stop, state 6/8 is assigned only if decoder-active is zero.
 * Stage 8 is assigned first, with state 6 overriding it after an input stop.
 */
static void Title_UpdateIntroMovie_WithMask(uint16_t skip_mask)
{
    IntroMovie_UpdateDecoder();
    int skip = ((U16(0x8005FD62) | U16(0x8005FD6A)) & skip_mask) != 0;
    if (skip)
        IntroMovie_StopDecoder();
    if (S32(0x8005E6A0) == 0) {
        U32(0x8005E7B4) = 8;
        if (skip)
            U32(0x8005E7B4) = 6;
    }
}

void Title_UpdateIntroMovie(void)
{
    Title_UpdateIntroMovie_WithMask(0x800);
}

void CE_UpdateIntroMovie(void)
{
    Title_UpdateIntroMovie_WithMask(0x840);
}
