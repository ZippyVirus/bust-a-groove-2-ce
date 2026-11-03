/* New CE policy shared by gameplay input, Options and action hints. */
#ifndef CE_REMAP_POLICY_H
#define CE_REMAP_POLICY_H
static __attribute__((always_inline)) inline unsigned ce_remap_profile(unsigned profile)
{
    if(!(profile&15))profile|=3;
    if(!(profile&0xF000))profile|=0x3000;
    return profile; /* L1/R2 Dodge; explicit saves win. */
}
static __attribute__((always_inline)) inline unsigned ce_remap_id(unsigned profile,unsigned row)
{
    return (ce_remap_profile(profile)>>(row*4))&15;
}
static __attribute__((always_inline)) inline unsigned ce_remap_shown_id(unsigned id,unsigned row,unsigned mode)
{
    if(id)return id<12?id:1;
    return row<2 || mode>=2?1:row==2?2:3;
}
static __attribute__((always_inline)) inline unsigned ce_remap_shown(unsigned profile,unsigned row,unsigned mode)
{
    return ce_remap_shown_id(ce_remap_id(profile,row),row,mode);
}
#endif
