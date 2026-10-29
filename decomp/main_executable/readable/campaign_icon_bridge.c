/* Native map helper receives s3=rival, v1=visibility and must return s3.
 * Minimal assembly bridge to the ordinary C helper; v0's native base survives. */
__asm__(
 ".set push\n.set noreorder\n.text\n.globl CE_CampaignMapIconBridge\n"
 "CE_CampaignMapIconBridge:\n"
 "addiu $sp,$sp,-24\nsw $ra,16($sp)\nsw $v0,20($sp)\nmove $a0,$s3\n"
 "jal CE_CampaignMapIcon\nmove $a1,$v1\nmove $s3,$v0\n"
 "lw $ra,16($sp)\nlw $v0,20($sp)\njr $ra\naddiu $sp,$sp,24\n"
 ".set pop\n");
