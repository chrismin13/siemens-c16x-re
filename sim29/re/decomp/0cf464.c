// lam_o2_up_resp_inhibit_kl15_clr @ 0cf464  (10 bytes)

/* KL15 init (0ddb62): clears upstream O2 slow-response diag inhibit bit 0xCF9A.4 */

void lam_o2_up_resp_inhibit_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00cf9a;
  DAT_00cf9a = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
0cf464  mov r4,#0xffef
0cf468  and 0xcf9a,r4
0cf46c  rets
*/
