// lam_o2_down_inhibit_kl15_clr @ 0cef4e  (10 bytes)

/* KL15 init (0ddb62): clears downstream O2 response diag inhibit bit 0xCFCE.7 */

void lam_o2_down_inhibit_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00cfce;
  DAT_00cfce = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0cef4e  mov r4,#0xff7f
0cef52  and 0xcfce,r4
0cef56  rets
*/
