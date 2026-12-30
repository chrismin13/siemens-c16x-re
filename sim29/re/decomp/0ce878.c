// lam_diag_inhibit_a_kl15_clr @ 0ce878  (4 bytes)

/* KL15 init (0ddb62): clears upstream O2 heater/Ri diag inhibit bit 0xFD5E.2 */

void lam_diag_inhibit_a_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 & 0xfffb;
  return;
}


/* ---- disassembly ----
0ce878  bclr 0xfd5e.0x2
0ce87a  rets
*/
