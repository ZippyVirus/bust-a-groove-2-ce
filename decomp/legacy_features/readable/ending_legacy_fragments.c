/* MANUALLY RECONSTRUCTED NEW CE legacy helpers, analysis only.
 * Exact operation order follows patches/ending_host_events.patch and
 * ending_initial_bank.patch. These functions do not reconstruct the entire
 * retail Ending_Update or its callees. Later CE identity adaptations are
 * documented separately in decomp/endings/readable/ending_identity.c.
 */
#include <stdint.h>
#define U8(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define U32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define S32(a) (*(volatile int32_t *)(uintptr_t)(a))
extern void Actor_Method_80030600(void *actor, unsigned command);
extern void Sfx_Play_8002D230(unsigned id, int, int, int);
extern void EndingBank_Load(unsigned id, unsigned bank); /* 80091F50 */

/* Stage Play 800925F0..800926A3. The three script cursors have 8-byte
 * records: signed word time, unsigned halfword argument, two unconsumed bytes.
 * Reload the cursor AFTER the callback: a callback may update it. Reload the
 * timer for every record too. Negative times terminate a list; due events
 * use <= rather than ==, so overdue events are consumed in one frame.
 * The machine ABI restores v1 from 801C9D8C. This model returns that value
 * conventionally; a production replacement would need a v1-return veneer.
 */
uint32_t CE_EndingHostEvents_Legacy(void)
{
    for (unsigned slot = 0; slot < 3; ++slot) {
        uintptr_t cursor_address = 0x801C9E78 + slot * 4;
        for (;;) {
            uintptr_t event = U32(cursor_address);
            int32_t time = S32(event);
            int32_t timer = S32(0x801C9EA0);
            if (time < 0 || timer < time)
                break;
            unsigned argument = *(volatile uint16_t *)(event + 4);
            if (slot == 2)
                Sfx_Play_8002D230(argument, -1, -1, -1);
            else
                Actor_Method_80030600((void *)(uintptr_t)U32(0x80060E38), argument);
            U32(cursor_address) = U32(cursor_address) + 8;
        }
    }
    return U32(0x801C9D8C);
}

/* Stage Play 800926A4..800926C3, entered by a mid-function J at
 * 80092940 and continuing at 80092948, NOT an ordinary callable function.
 * This bounded fragment deliberately omits the surrounding frame and return.
 * Its current actor-index adaptation is described in ending_identity.c.
 */
void CE_EndingInitialBank_LegacyFragment(void)
{
    uintptr_t actor = U32(0x80060E30);
    EndingBank_Load(U8(actor + 4), 0);
    U32(0x8005E7B8) = 2;
}
