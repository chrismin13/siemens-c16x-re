// ac_equip_probe_kl15_clr @ 09d6a4  (4 bytes)

/* KL15-on init (0ddb62): clears A/C auto-detect done bit v_mon_flags_fd18.12 */

void ac_equip_probe_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
09d6a4  bclr 0xfd18.0xc
09d6a6  rets
*/
