/* Hiro's cigarette smoke: readable reconstruction, NOT compiled. Checked against retail USA and JPN overlay bytes, 2026-11-09.
 * Addresses are USA P1 (load 801CC510); P2 loads at 801D3B64, same offsets. JPN P1 loads at 801CC090.
 * The names describe observed behaviour. Likely: the animation is the smoke, from the shape of the code and from
 * the smoke appearing on screen once these calls are restored. Confirmed: which calls USA removed.
 *
 * Original BAG2 logic, called once per tick from 801D05A8 with Hiro's smoke record.
 * New CE code: only the marked block; tools/hiro_jp.py assembles it after the overlay's bss.
 */
typedef unsigned char u8;

extern u8 g_SmokeState;                 /* 801D1646, JPN 801D11D6: record 801D1638 + 0xE */
extern u8 g_Paused;                     /* 8005E7C4, the pause byte (tools/frida_stage_ovl.py REMAP) */
int  rand_byte_source(void);            /* 8004B5DC, BIOS rand */
void Smoke_Start(u8 *a);                /* 801CCD70, JPN 801CC95C: sets g_SmokeState */
void Smoke_Animate(u8 *a);              /* 801CCE30, JPN 801CCA1C: no caller in retail USA */
void Smoke_SelectFrame(u8 *a, int off); /* 801CD440, JPN 801CCFF8: no caller in retail USA; copies a frame in VRAM */

void Hiro_SmokeTick(u8 *a)              /* 801CCA3C */
{
    if ((rand_byte_source() & 0xFF) == 0 && g_Paused == 0)
        Smoke_Start(a);

    /* Retail USA ends here. Retail JPN continues, and CE restores it: */
    {
        int on = g_SmokeState == 1 && a[0] != 0 && a[1] != 0 && a[2] != 0;
        if (on)
            Smoke_Animate(a);
        Smoke_SelectFrame(a, !on);
    }
}
