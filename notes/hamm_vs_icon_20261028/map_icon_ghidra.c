
/* Compiled C campaign icon fix: decomp/main_executable/readable/campaign_icons.c and
   campaign_icon_bridge.c. Route 20 uses hamburger record 19. See
   notes/hamm_vs_icon_20261028/HANDOFF.md. */

uint CE_CampaignMapIcon(uint param_1,int param_2)

{
  if (param_2 != 0) {
    if (param_1 == 0x13) {
      return 0xd;
    }
    if (param_1 == 0x14) {
      return 0x13;
    }
    if (param_1 < 0xc) {
      return param_1;
    }
  }
  return 0xc;
}


