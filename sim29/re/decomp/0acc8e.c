// eng_run_flag_clr @ 0acc8e  (4 bytes)

/* Engine stop hook: clears engine-running flag 0xFD30.7 */

void eng_run_flag_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0acc8e  bclr 0xfd30.0x7
0acc90  rets
*/
