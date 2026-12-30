// ac_relay_diag_kl15_init @ 09d448  (6 bytes)

/* KL15-on init (0ddb62): clears A/C relay hardware-detection probe flags v_mon_flags_fd18.1/.2 */

void ac_relay_diag_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xfffd;
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xfffb;
  return;
}


/* ---- disassembly ----
09d448  bclr 0xfd18.0x1
09d44a  bclr 0xfd18.0x2
09d44c  rets
*/
