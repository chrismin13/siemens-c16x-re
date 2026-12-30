// tq_l1_softlim_reset_kl15 @ 0da842  (36 bytes)

/* KL15-on init (0ddb62): clears L1 soft-limiter flags 0xFD84.1..3, edge latches 0xE35D/E, hold
   0xD426, resets limits 0xD418/1A/22 to 0xF20E4 (S75 0d0eca) */

void tq_l1_softlim_reset_kl15(void)

{
  ushort uVar1;
  
  v_tq_l1_trip_prev = 0;
  v_tq_l1_act_prev = 0;
  uVar1 = v_mon_tq_flags;
  v_mon_tq_flags = uVar1 & 0xfff7;
  uVar1 = v_mon_tq_flags;
  v_mon_tq_flags = uVar1 & 0xfffb;
  uVar1 = v_mon_tq_flags;
  v_mon_tq_flags = uVar1 & 0xfffd;
  v_tq_l1_hold_cnt = 0;
  v_tq_l1_ramped = c_tq_l1_idle_lim;
  v_tq_l1_air_lim = c_tq_l1_idle_lim;
  v_tq_l1_ign_lim = c_tq_l1_idle_lim;
  return;
}


/* ---- disassembly ----
0da842  movb 0xe35e,0xff1c
0da846  movb 0xe35d,0xff1c
0da84a  bclr 0xfd84.0x3
0da84c  bclr 0xfd84.0x2
0da84e  bclr 0xfd84.0x1
0da850  mov 0xd426,0xff1c
0da854  mov r4,0x20e4
0da858  mov 0xd422,r4
0da85c  mov 0xd41a,r4
0da860  mov 0xd418,r4
0da864  rets
*/
