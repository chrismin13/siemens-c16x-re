// can_app_kl15_off @ 0a4eba  (4 bytes)

/* KL15-off hook (0ddc80): clears 0xFD22.12 */

void can_app_kl15_off(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
0a4eba  bclr 0xfd22.0xc
0a4ebc  rets
*/
