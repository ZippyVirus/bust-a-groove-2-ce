/* Shared campaign map identity. Route values are distinct from gameplay ids.
 * The native code reads record table 80048410 + index*4; its 20 records end
 * where live code begins, so the added records are the last free words after
 * this code: Gas-O's (campaign value 22, native id 22) 800485E4 = table + 117*4
 * and Pinky's (21) 800485E8 = table + 118*4 (tools/campaign_icons.py).
 * Values 19..22 -> records 13 (Frida), 19 (Hamm), 118 (Pinky), 117 (Gas-O),
 * one byte each of ADDED_RECORDS (a table lookup would need data the link
 * places after the code). Values 23 and 24, Heat (BAG1) and Strike (BAG1) as rivals,
 * are drawn with Heat's record 0 and Strike's record 1: same family, and their select
 * icons are the BAG2 selves' (2026-11-02). */
#define ADDED_RECORDS 0x7576130Du
int CE_CampaignMapIcon(int rival,int visible)
{
    unsigned added=rival-19;
    if(!visible)return 12;
    if(added<4)return ADDED_RECORDS>>(added*8)&0xFF;
    if(added<6)rival-=23;                 /* 23 Heat (BAG1) -> 0, 24 Strike (BAG1) -> 1 */
    return (unsigned)rival<12?rival:12;
}
extern int NativeLoad(void *,void *,int);
int CE_CampaignMapUpload(void *descriptor,void *package,int child)
{
    int next=NativeLoad(descriptor,package,child);
    /* The new sheet grows upward. Keep the original map's virtual UV origin. */
    *(volatile unsigned char *)0x8005624B=200;
    return next;
}
