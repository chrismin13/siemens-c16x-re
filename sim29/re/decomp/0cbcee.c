// misf_crank_start_flag_set @ 0cbcee  (4 bytes)

/* Crank start hook (0ddd88): sets 0xFD58.0 */

void misf_crank_start_flag_set(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0cbcee  bset 0xfd58.0x0
0cbcf0  rets
*/
