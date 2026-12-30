// obd_inh_ubatt_kl15_clr @ 09ff52  (4 bytes)

/* KL15-on hook (0ddb62): clears Ubatt diag inhibit 0xFD22.1 */

void obd_inh_ubatt_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xfffd;
  return;
}


/* ---- disassembly ----
09ff52  bclr 0xfd22.0x1
09ff54  rets
*/
