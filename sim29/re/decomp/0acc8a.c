// eng_run_flag_set @ 0acc8a  (4 bytes)

/* Start-to-run hook (0dde06): sets engine-running flag 0xFD30.7 */

void eng_run_flag_set(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 | 0x80;
  return;
}


/* ---- disassembly ----
0acc8a  bset 0xfd30.0x7
0acc8c  rets
*/
