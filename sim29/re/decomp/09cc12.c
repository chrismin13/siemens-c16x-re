// ac_sm_stop_cb_a @ 09cc12  (36 bytes)

/* Engine-stop hook A (0ddcb2): disengages A/C clutch via 09d1ee, clears WOT cutout count 0xE015 &
   timers 0xC8DC..0xC8E2, resets v_ac_state 0xC8DA=0 */

void ac_sm_stop_cb_a(void)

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
09cc12  bclr 0xfd16.0xd
09cc14  calla cc_UC,0x09d1ee
09cc18  bclr 0xfd14.0xe
09cc1a  movb 0xe015,0xff1c
09cc1e  mov 0xc8de,0xff1c
09cc22  mov 0xc8e0,0xff1c
09cc26  mov 0xc8e2,0xff1c
09cc2a  mov 0xc8dc,0xff1c
09cc2e  bclr 0xfd16.0x4
09cc30  mov 0xc8da,0xff1c
09cc34  rets
*/
