/* MANUALLY RECONSTRUCTED bounded fragments. Not whole retail functions and
 * not installed. Patch output is the reference for NEW CE, untouched USA for
 * retail. Current pool implementation is select_pool.c; the legacy fill loop
 * below is bypassed by the accepted Studio path. Never count it as active fill.
 */
#include <stdint.h>

/* Retail Game Flow 800963BC..800963D3. Original dancer is a signed lookup
 * from secret_of[base]. CE changes the lookup to route_secret[route].
 * These are deliberately separate rules, not asserted equivalent for random
 * rows. With the four retail rows at node 9 they give the same four IDs.
 */
int Retail_SecretOpponent(int base, const int8_t secret_of[12])
{
    return secret_of[base];
}
int CE_SecretOpponent(unsigned route, const int8_t route_secret[4])
{
    return route_secret[route];
}

/* 8002EF1C remap_v1 / 8002EF38 remap_a0 in legacy random_rivals.patch.
 * The real ABI returns in the input register, not o32 v0. Table access is
 * unchecked above 17. Later Frida/roster helpers change this rule; do not use
 * this historical helper as an authoritative current roster mapping.
 */
unsigned CE_RivalBase_Legacy(unsigned id, const uint8_t *base_at_id12)
{
    return id < 12 ? id : base_at_id12[id - 12];
}

/* Retail route-map 80034764/6C: v1!=0 keeps s3, else s3=12.
 * NEW CE helper additionally guards all unsigned IDs >=12.
 */
unsigned Retail_RouteMapIcon(unsigned visible, unsigned id)
{
    return visible ? id : 12;
}
unsigned CE_RouteMapIcon_Legacy(unsigned visible, unsigned id)
{
    return visible && id < 12 ? id : 12;
}

/* NEW CE 8002EDE8..8002EF1B. Restores the selected 17-byte row first,
 * including bosses. Masks/order/pool are literal generated data. This C
 * records the guarded producer. It is NOT the accepted active randomizer:
 * candidate prelink 8002EE50 jumps to 8002EF00, bypassing all fill below.
 * Retry consumes another rand call, with no attempt cap, just like assembly.
 */
void CE_RestoreAndRandomizeRoute_Legacy(
    uint8_t live[4][17], const uint8_t pristine[4][17], unsigned route,
    uint8_t settings, const uint8_t pool[16], const uint8_t order[13],
    const uint16_t masks[13], unsigned (*random_value)(void))
{
    for (unsigned i = 0; i != 17; ++i)
        live[route][i] = pristine[route][i];
    if (!(settings & 0x10))
        return;
    unsigned pool_size = settings & 0x20 ? 16 : 10;
    for (unsigned i = 0; i != 13; ++i) {
        unsigned pick;
        int conflict;
        do {
            pick = pool[random_value() % pool_size];
            uint16_t mask = masks[i];
            conflict = 0;
            for (unsigned node = 0; mask; ++node, mask >>= 1) {
                if ((mask & 1) && live[route][node] == pick) {
                    conflict = 1;
                    break;
                }
            }
        } while (conflict);
        live[route][order[i]] = (uint8_t)pick;
    }
}
