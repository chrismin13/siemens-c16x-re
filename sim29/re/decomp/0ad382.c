// diag_io_ctrl_flag_clr @ 0ad382  (4 bytes)

/* Clears active KWP actuator I/O control flag 0xFD32.12 (called by 0adaac) */

void diag_io_ctrl_flag_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_wot_io_flags;
  v_eng_wot_io_flags = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
0ad382  bclr 0xfd32.0xc
0ad384  rets
*/
