// diag_io_seq_flag_clr @ 0ad4ba  (4 bytes)

/* Clears KWP sequential output test flag 0xFD32.13 (called by 0adaac) */

void diag_io_seq_flag_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0ad4ba  bclr 0xfd34.0x0
0ad4bc  rets
*/
