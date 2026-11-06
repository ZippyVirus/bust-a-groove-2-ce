/* Original BAG2/libgpu PutDispEnv excerpt, Confirmed.
 * Whole800487B8..80048CAF routine read from current Studio bytes2026-11-04.
 * 8004883C loads the SDK cache tail;80048840 is lw v0,16(s1), s1=env.
 * This is original SDK behavior, not the new CE pillarbox data policy.
 * The 20-byte structure's halfword rectangles do not imply two-byte alignment:
 * native word accesses require the argument to be aligned to four bytes.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    short disp[4],screen[4];
    u8 interlace,rgb24,video_mode,pad;
} DispEnv;

int PutDispEnv_NeedsModeUpdate(const DispEnv *env)
{
    /* Original condition8004883C..800488B0 (other geometry compares follow).
     * env must be word-aligned; the real instruction faults before comparing
     * values if the new CE caller passes the old ws_pillar at800527DA.
     */
    return *(const u32 *)0x8005E0FC != *(const u32 *)&env->interlace ||
           *(const u16 *)0x8005E0EC != (u16)env->disp[0] ||
           *(const u16 *)0x8005E0EE != (u16)env->disp[1] ||
           *(const u16 *)0x8005E0F0 != (u16)env->disp[2] ||
           *(const u16 *)0x8005E0F2 != (u16)env->disp[3];
}
