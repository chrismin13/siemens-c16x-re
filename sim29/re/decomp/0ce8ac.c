// lam_diag_inhibit_b_clr @ 0ce8ac  (4 bytes)

/* Called by 0b1332 (OBD clear): clears downstream O2 heater/Ri diag inhibit bit 0xFD5E.3 */

void lam_diag_inhibit_b_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
0ce8ac  bclr 0xfd5e.0x3
0ce8ae  rets
*/
