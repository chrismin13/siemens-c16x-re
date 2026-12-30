// ac_sm_stop_cb_b @ 09cc36  (36 bytes)

/* Engine-stop/stall hook B (0dddec): identical reset of A/C clutch state machine v_ac_state
   0xC8DA=0 & clutch output off via 09d1ee */

void ac_sm_stop_cb_b(void)

{
  ushort uVar1;
  
  uVar1 = v_ac_ctrl_flags;
  v_ac_ctrl_flags = uVar1 & 0xdfff;
  ac_clutch_output_set();
  uVar1 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar1 & 0xbfff;
  v_ac_wot_cut_cnt = 0;
  DAT_00c8de = 0;
  v_ac_wot_cut_tmr_a = 0;
  v_ac_wot_cut_tmr_b = 0;
  DAT_00c8dc = 0;
  uVar1 = v_ac_ctrl_flags;
  v_ac_ctrl_flags = uVar1 & 0xffef;
  v_ac_state = 0;
  return;
}


/* ---- disassembly ----
09cc36  bclr 0xfd16.0xd
09cc38  calla cc_UC,0x09d1ee
09cc3c  bclr 0xfd14.0xe
09cc3e  movb 0xe015,0xff1c
09cc42  mov 0xc8de,0xff1c
09cc46  mov 0xc8e0,0xff1c
09cc4a  mov 0xc8e2,0xff1c
09cc4e  mov 0xc8dc,0xff1c
09cc52  bclr 0xfd16.0x4
09cc54  mov 0xc8da,0xff1c
09cc58  rets
*/
