// ign_start_ramp_init @ 0dbc48  (18 bytes)

/* At the moment the engine has started: takes the cranking spark angle 0xC1BE as start of the
   hand-over to the normal angle, 0xCC30 = 0xC1BE and 0xE76C = 4 x 0xC1BE. Called once by
   eng_state_machine 0da206 */

void ign_start_ramp_init(void)

{
  v_ign_start_ramp = v_ign_start;
  DAT_00e76c = (ushort)v_ign_start << 2;
  return;
}


/* ---- disassembly ----
0dbc48  movb RL1,0xc1be
0dbc4c  movb 0xcc30,RL1
0dbc50  movbz r12,RL1
0dbc52  shl r12,#0x2
0dbc54  mov 0xe76c,r12
0dbc58  rets
*/
