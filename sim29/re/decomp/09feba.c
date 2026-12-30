// eng_time_crank_start @ 09feba  (4 bytes)

/* Crank-start hook (0ddd88): sets cranking-started flag 0xFD1E.3 */

void eng_time_crank_start(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_thst_flags;
  v_eng_thst_flags = uVar1 | 8;
  return;
}


/* ---- disassembly ----
09feba  bset 0xfd1e.0x3
09febc  rets
*/
