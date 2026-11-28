/* NEW CE 2026-11-16: BAG1 Fever Time paths follow the winner on BAG1-camera stages.
 *
 * User report: "The fever time camera doesnt display correctly during Heat's 1st Groove stage".
 * BAG1's Fever handler (BAG1 800190E0, relocated into each stage's camera block by tools/frida_camera.py) starts one
 * of seven stage paths every 32 quarter-beats (path counter, BAG1 8006131C) and plays it relative to the winner's
 * position at that moment (BAG1 80016B80 = BAG2 80013FC4: actor +0x810, captured once, 80019448..800196A0). BAG1's
 * winner keeps near his spot for the whole path. BAG2's Fever winner travels far within one path (runtime, Heat (1G)'s
 * stage: from -1058 to the centre and -335..+392 after it, while the camera targets stayed at x -1100..-400,
 * notes/robo_stage_fixes_20261116/runtime/fever/heat1b.json), so the path played around the empty spot he had left.
 *
 * tools/bag1_stage_presentation.compile_camera force-includes this header into the shared camera wrapper
 * (decomp/frida_stage/readable/camera.c, left unchanged: its hash belongs to the Studio C import) for the generated
 * BAG1 stages, so every camera.c call of the director goes through Bag1Camera_DirectCE. While the Fever event drives
 * it (EXTRA flag 0x200, set by Bag1Camera_Event): when a new path starts (counter changed to 32k+1, the frame the
 * handler captures its origin) the winner's x/z are recorded; after the director has posed the camera, eye and target
 * move by the winner's x/z travel since then. BAG1's late close-ups (counter 113..128 / 125..128 with the close-up
 * flag BAG1 80061320) aim at the live dancer already and are left alone. Ordinary solos (EXTRA = type * 4) and
 * win/lose shots (0x100) are unchanged. EXTRA+0xE4..0xEC are free private words (camera.c uses +0xE0, +0xF0..+0xFC).
 * Frida's and Hamm's stages are Studio components (camera.c through ce_c.py / tools/hamm_camera_import.py) and do not
 * take this until they are re-imported under the Studio lock. */
#ifndef BAG1_FEVER_CENTRE_H
#define BAG1_FEVER_CENTRE_H

extern void Bag1Camera_Direct(void);

#define FEVER_SHADOW(old) (BAG1_CAMERA_STATE + (old) - 0x800612B0u)
#define FEVER_WORD(off)   (*(volatile int *)(BAG1_CAMERA_EXTRA + (off)))

/* static since 2026-11-27: camera.c includes this header, and tools/ce_c.py only links file-local helpers */
static void Bag1Camera_DirectCE(void)
{
    unsigned char *actor;
    int counter, closeup, dx, dz;

    if (!(FEVER_WORD(0) & 0x200)) {
        Bag1Camera_Direct();
        return;
    }
    actor = *(unsigned char *volatile *)(0x80060E30u + 8 * ((*(volatile unsigned char *)0x8005FB89u - 1) & 1));
    Bag1Camera_Direct();
    if (!actor)
        return;
    counter = *(volatile unsigned short *)FEVER_SHADOW(0x8006131Cu);
    if (counter != FEVER_WORD(0xE4)) {
        FEVER_WORD(0xE4) = counter;
        if (((counter - 1) & 0x1F) == 0) {            /* the handler took this frame's position as the origin */
            FEVER_WORD(0xE8) = *(volatile int *)(actor + 0x810);
            FEVER_WORD(0xEC) = *(volatile int *)(actor + 0x818);
        }
    }
    closeup = *(volatile unsigned char *)FEVER_SHADOW(0x80061320u) &&
              ((unsigned)(counter - 113) < 16 || (unsigned)(counter - 125) < 4);
    if (closeup || (!FEVER_WORD(0xE8) && !FEVER_WORD(0xEC)))
        return;
    dx = *(volatile int *)(actor + 0x810) - FEVER_WORD(0xE8);
    dz = *(volatile int *)(actor + 0x818) - FEVER_WORD(0xEC);
    *(volatile int *)FEVER_SHADOW(0x80061418u) += dx;          /* eye */
    *(volatile int *)(FEVER_SHADOW(0x80061418u) + 8) += dz;
    *(volatile int *)FEVER_SHADOW(0x80061398u) += dx;          /* target */
    *(volatile int *)(FEVER_SHADOW(0x80061398u) + 8) += dz;
}

#define Bag1Camera_Direct Bag1Camera_DirectCE

#endif
