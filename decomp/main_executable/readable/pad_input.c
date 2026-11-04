/* Original BAG2 input logic, reconstructed from current Studio MIPS, 2026-11-02.
 * Analysis source, NOT an enabled replacement. Addresses are prelink.
 * Evidence: notes/gameplay_fixes_20261103/studio_reads/main_80011758_* and
 * main_80011C3C_*. Loads, unsigned command ranges, history stride/wrap and the
 * separate entry/final masks were checked against instructions. Named globals
 * below denote original RAM, not new CE state. CE remapping is separately
 * implemented in tools/options_menus/remap_input.c.
 */
#include "../../game_flow/readable/bag2_game_flow_types.h"
#define V(type,address) (*(volatile type *)(address))
#define ANIM(side) ((SideAnim *)(0x8005E2E8u+(side)*36))
#define MODE(side) V(u8,0x8005FBBCu+(side))
#define ENTRY_MASK(side) V(u16,0x8004EDB4u+MODE(side)*2)
#define FINAL_MASK(side) V(u16,0x8004EDACu+MODE(side)*2)

/* 80011758 PadJudge_CountCommandSteps, Confirmed purpose/argument roles.
 * The command is stored final-button-first, followed by preceding arrows in
 * reverse entry order. The original assumes a readable terminated list,
 * including its null-address path for command zero. Preserve that observation;
 * do not treat this analysis C as a portable null-safe implementation.
 */
int PadJudge_CountCommandSteps(u8 *history,int last,const u16 *command,int frames,
                              int tolerance,int side,int final_opens,int first_clock)
{
    int length=0,matched=0,errors=0,i,index=last-frames+1;
    const u16 *wanted;
    while(command[length])length++;
    if(index<0)index+=148;                 /* native adds once here */
    wanted=command+length-1;
    for(i=0;i<frames;i++) {
        unsigned expected=0,pressed,wrong;
        if(first_clock+i<final_opens) {
            if(matched<length-1)expected=*wanted;
        } else if(matched==length-1)expected=*command;
        else if(matched>length-1)errors=tolerance;
        pressed=*(u16 *)(history+index*8+2)&ENTRY_MASK(side);
        if(pressed) {
            wrong=pressed&~expected&0xF0FA;
            while(wrong) {
                if((wrong&1) && ++errors>tolerance)return -1;
                wrong>>=1;
            }
            if(expected && (pressed&expected)==expected) {
                wanted--;matched++;errors=0;
            }
        }
        if(++index>147)index=0;
    }
    return matched;
}

/* 80011C3C PadJudge_ReadBar, Confirmed purpose and per-side data routing.
 * Replays newly sampled history in chronological order. The native entry mask
 * permits command arrows; only the separate final mask updates input_time.
 * In Mix, FINAL_MASK is 0x00FA and cannot react to a directional bit alone.
 * Actor +5 chooses the side-specific table, +4 the character, independently
 * of the controller index used for the history and mode.
 * Display audit 2026-11-04: the final-mask timestamp write below is independent
 * of steps_entered. In Mix a face-button entry can therefore update input_time
 * before the entry sequence is complete. New CE feedback gating belongs in
 * CE_TimingRead; it must not change this original command matcher/judgment.
 */
void PadJudge_ReadBar(int side,int command,int final_opens)
{
    SideAnim *anim=ANIM(side);
    int step=V(s32,0x8006EE8C),clock=V(s32,0x8008A354)-step+1;
    int index=V(s32,0x800606F8)-step+1,i;
    u8 *history=(u8 *)(0x8005FDB8u+side*0x4A0);
    anim->gauge_flash_req=0;
    anim->field_0x04=V(s32,0x8008A354);
    while(index<0)index+=148;
    for(i=0;i<step;i++,clock++) {
        u16 pressed=*(u16 *)(history+index*8+2);
        int first_clock=anim->field_0x00;
        if(clock>=first_clock && (pressed&ENTRY_MASK(side))) {
            const u16 *buttons=(const u16 *)0;
            u8 *actor=V(u8 *,0x80060E30u+side*8);
            unsigned table_offset=actor[5]*4+MODE(side)*8+actor[4]*32;
            if((unsigned)(command-1)<42)
                buttons=V(const u16 **,0x8004EDCCu+table_offset)[command];
            else if((unsigned)(command-50)<31)
                buttons=V(const u16 **,0x8004F00Cu+table_offset)[command-50];
            anim->steps_entered=PadJudge_CountCommandSteps(history,index,buttons,
                clock-first_clock+1,2,side,final_opens,first_clock);
            if(pressed&FINAL_MASK(side))
                anim->input_time=(s16)(clock-V(u16,0x8005FC0E));
        }
        if(++index>147)index=0;
    }
}
