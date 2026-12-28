// ign_trans_retard_init @ 0bab3a  (14 bytes)

/* 0xD36E = 0x8000 (no retard), 0xD372 = 0 */

void ign_trans_retard_init(void)

{
  v_ign_trans_factor = 0x8000;
  v_ign_trans_dload = 0;
  return;
}


/* ---- disassembly ----
0bab3a  mov r12,#0x8000
0bab3e  mov 0xd36e,r12
0bab42  mov 0xd372,0xff1c
0bab46  rets
*/
