/*
 * heat_camera_retail.c -- what Heat's stage overlay (stage kind 0, BUST2.BIN entry 234 item 0, payload at 0x801DB1B8,
 * sha256 of the 12-byte-stripped payload 29f5c1b2..5015) contributes to the match camera. The ordinary-stage
 * comparison for Shorty (shorty_camera_retail.c).
 *
 * RETAIL RECONSTRUCTION, 2026-11-25 (listings: python notes/vanilla_stage_render_20261125/static/rdis.py ovl
 * notes/vanilla_camera_20261125/static/bin/e234_0.ovl 0x801DB1B8 <addr> <end>). No jal into the exe camera code.
 * Documentation C only; names ours.
 */
typedef unsigned char u8; typedef signed char s8; typedef short s16;

/* Camera path list (/234/12, sha256 7b24959c..0e05, 28 paths; slots 4..26 are byte-identical to Comet's /233/9;
 * Heat alone scales them by 8004F324[slot] in Camera_PlaySlot):
 *   0 intro (150) | 1..3 rails (30) | 4..14 long solos (120) | 15..20 short solos (60) | 21..23 result "other
 *   dancer" (60) | 24..26 result winner (60) | 27 cue-2 event (30).                                            */

/* 801DC8E0 Heat_StageEventCamera (proposed), called from the pre-draw body 801DC2B4 (801DC2BC); 80052F44[0] = 801E51CC. */
void Heat_StageEventCamera(void)
{
    /* 801DC8E0..801DC900: 8005FBC4 = 8005FCA0 = 1 when 8005FC91 (not camera) */
    if (*(u8 *)0x8005FB64 != 1) return;                     /* 801DC904..801DC910 */
    switch (*(s8 *)0x8005FB46) {                            /* 801DC91C */
    case 0:                                                 /* 801DC954..801DC97C */
    case 1:                                                 /* 801DC980..801DC9A8 */
        *(u8 *)0x8005FBA8 = 2;                              /* type 2: orbit (track 3), distance 0x12C        */
        *(s16 *)0x8005FBAA = 0x400;                         /* 4 beats                                        */
        *(u8 *)0x8005FBA1 = 3;                              /* (slot not used by type 2)                       */
        break;
    case 2:                                                 /* 801DC9AC..801DC9CC */
        *(u8 *)0x8005FBA8 = 0; *(s16 *)0x8005FBAA = 0x400;  /* type 0, 4 beats                                */
        *(u8 *)0x8005FBA1 = 27;                             /* slot 27                                        */
        break;
    default: return;
    }
    *(s16 *)0x8005FBE6 = 0;                                 /* 801DC9D4: no look-target override               */
    *(s16 *)0x8005FB6E = 0;                                 /* 801DC9D8 */
}
/* Type 2 = exe Camera_StartStageEventShot 80018210: event orbit distance 0x12C, look goal = the dancers' midpoint
 * (8001838C, since 8005FBE6 == 0), Camera_StartTrack(3): eye eases 1/8 per frame to home eye + (0,0,0x4B0). Heat is
 * not in the keep_view_at_end exception list, so after the event the rail restarts from the current view. */

/* Heat's stage script command handler (case bodies 801DF8C4..801DF90C, Unknown command numbering) sets
 *   801E71A1 = 0/1 (801DF8C4 / 801DF8D4), 801E71A0 = 0/1 (801DF8E0 / 801DF8F0)  -> read by the exe's Heat branch of
 *   Camera_StartSectionShot (800171E0, 800171F8, 80017278): fewer long-solo slots;
 *   8005E4C4 = 0/1 (801DF8FC / 801DF90C)  -> distance quarter flag, no effect while 8005E548 == 0 (as on Shorty). */
/* 801E4FA4..801E5058 reads eye 8005E538, 8005E4C4, 8005E548, roll 8005E560, 8005E4C0 and the angles 8005E530 to build
 * its own view-like matrix (not traced here; see Unresolved in STATIC_MAP.md). */
