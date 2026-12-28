// can_nm_start @ 0b2274  (52 bytes)

/* Ignition on (0dfddc): starts the CAN1 supervision for messages 0x382 and 0x380 (0b26fe) and waits
   0x7032F (30 = 3 s) in timer 0xF642 before a missing message may count as a fault. Also clears
   0xFD30.1, 0xFD3A.6 and 0xFD34.0 and starts the 3 s start mark of message 0x410 again (0b2274) */

void can_nm_start(void)

{
  DAT_00f7de = 10;
  can_drv_ctrl_sm(0xf7de);
  can_nm_init_msgs();
  DAT_00f642 = (ushort)c_can_lostcomm_delay;
  DAT_00fd30 = DAT_00fd30 & 0xfffd;
  v_drv_misc_flags = v_drv_misc_flags & 0xffbf;
  DAT_00fd34 = DAT_00fd34 & 0xfffe;
  DAT_00d132 = 300 / DAT_093356;
  return;
}


/* ---- disassembly ----
0b2274  movb RL1,#0xa
0b2276  movb 0xf7de,RL1
0b227a  mov r12,#0xf7de
0b227e  calls 0x099822
0b2282  calla cc_UC,0x0b26fe
0b2286  movbz r12,0x32f
0b228a  mov 0xf642,r12
0b228e  bclr 0xfd30.0x1
0b2290  bclr 0xfd3a.0x6
0b2292  bclr 0xfd34.0x0
0b2294  movbz r13,0xb356
0b2298  mov 0xfe0e,#0x12c
0b229c  div r13
0b229e  mov 0xd132,0xfe0e
0b22a2  mov r14,0xfe0e
0b22a6  rets
*/
