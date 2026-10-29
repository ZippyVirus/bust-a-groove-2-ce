/* Shared campaign map identity. Route values are distinct from gameplay ids.
 * The native code reads record table 80048410 + index*4; its 20 records end
 * where live code begins, so Pinky's record (campaign value 21, native id 21)
 * is the last free word after this code, 800485E8 = table + 118*4
 * (tools/campaign_icons.py PINKY_RECORD). */
#define PINKY_RECORD 118
int CE_CampaignMapIcon(int rival,int visible)
{
    if(!visible)return 12;
    if(rival==19)return 13;
    if(rival==20)return 19;
    if(rival==21)return PINKY_RECORD;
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
