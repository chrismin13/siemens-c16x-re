// obd_inh_tq_kl15_clr @ 09ffa2  (4 bytes)

/* KL15-on hook (0ddb62): clears 0xFD22.6 */

void obd_inh_tq_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
09ffa2  bclr 0xfd22.0x6
09ffa4  rets
*/
