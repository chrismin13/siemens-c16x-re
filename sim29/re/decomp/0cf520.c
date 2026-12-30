// lam_o2_up_resp_boot_init @ 0cf520  (8 bytes)

/* Boot init (0dd90c): sets 0xCF9A.3 init flag */

void lam_o2_up_resp_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00cf9a;
  DAT_00cf9a = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0cf520  mov r4,#0x8
0cf522  or 0xcf9a,r4
0cf526  rets
*/
