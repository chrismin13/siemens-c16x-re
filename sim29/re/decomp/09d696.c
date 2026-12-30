// ac_equip_flag_clear @ 09d696  (4 bytes)

/* Clear hook (0dde54): clears KAM A/C-equipped flag 0xFDF2.0 */

void ac_equip_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
09d696  bclr 0xfdf2.0x0
09d698  rets
*/
