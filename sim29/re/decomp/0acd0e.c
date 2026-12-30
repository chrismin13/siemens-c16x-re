// eng_state_stop_reset @ 0acd0e  (26 bytes)

/* Engine stop hook: resets engine state 0xE118=0, sets stopped 0xFD30.8, clears
   crank/idle/partload/overrun/WOT/run bits 0xFD30.9..15 & 0xF7DC=0 */

void eng_state_stop_reset(void)

{
  ushort uVar1;
  
  v_eng_state = 0;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 | 0x100;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0xfdff;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0x7fff;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0xfbff;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0xf7ff;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0xefff;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0xdfff;
  DAT_00f7dc = 0;
  uVar1 = v_eng_wot_io_flags;
  v_eng_wot_io_flags = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0acd0e  movb 0xe118,0xff1c
0acd12  bset 0xfd30.0x8
0acd14  bclr 0xfd30.0x9
0acd16  bclr 0xfd30.0xf
0acd18  bclr 0xfd30.0xa
0acd1a  bclr 0xfd30.0xb
0acd1c  bclr 0xfd30.0xc
0acd1e  bclr 0xfd30.0xd
0acd20  mov 0xf7dc,0xff1c
0acd24  bclr 0xfd32.0x6
0acd26  rets
*/
