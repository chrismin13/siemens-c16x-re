// ac_equip_adapt_reset @ 09d748  (8 bytes)

/* Adaptation reset hook (09b054): clears KAM A/C-equipped flag 0xFDF2.0 and probe flags
   v_mon_flags_fd18.11/.12 */

void ac_equip_adapt_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xfffe;
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xf7ff;
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
09d748  bclr 0xfdf2.0x0
09d74a  bclr 0xfd18.0xb
09d74c  bclr 0xfd18.0xc
09d74e  rets
*/
