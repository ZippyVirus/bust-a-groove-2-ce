
/* Compiled C campaign icon fix: decomp/main_executable/readable/campaign_icons.c and
   campaign_icon_bridge.c. Route 20 uses hamburger record 19. See
   notes/hamm_vs_icon_20261028/HANDOFF.md. */

int CE_CampaignMapUpload(void *descriptor,void *package,int child)

{
  int iVar1;
  
  iVar1 = TimTable_DecompressUpload(descriptor,package,child);
  DAT_8005624b = 200;
  return iVar1;
}


