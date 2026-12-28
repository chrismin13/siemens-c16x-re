// ccp_daq_evt_5 @ 0a9910  (74 bytes)

/* Task 0x69, every 10 ms (queued at 096f12, lowest priority): CCP measuring list 5, one table per
   call in turn (current 0xC730, last 0xC72F, mode 0xC72E); it goes on to the next table whether or
   not this one was sent (0a9910). Dormant here */

void ccp_daq_evt_5(void)

{
  if ((char)c_lam_pi_idle_dly_rich == '\x01') {
    ccp_dto_send(DAT_09089e + (ushort)(byte)c_ac_wot_lock * 0x10,5,1);
    if ((ushort)c_lam_pi_idle_dly_rich._1_1_ < (byte)c_ac_wot_lock + 1) {
      c_ac_wot_lock._0_1_ = 0;
      return;
    }
    c_ac_wot_lock._0_1_ = (byte)c_ac_wot_lock + 1;
  }
  return;
}


/* ---- disassembly ----
0a9910  mov r13,#0xc72e
0a9914  movb RL1,[r13]
0a9916  cmpb RL1,#0x1
0a9918  jmpr cc_NE,0x0a9958
0a991a  mov r14,0x889e
0a991e  mov r12,r13
0a9920  add r12,#0x2
0a9922  movb RL1,[r12]
0a9924  movbz r15,RL1
0a9926  shl r15,#0x4
0a9928  add r14,r15
0a992a  mov [-r0],r13
0a992c  mov [-r0],r12
0a992e  mov r12,r14
0a9930  mov r13,#0x5
0a9932  mov r14,#0x1
0a9934  calls 0x09c3f6
0a9938  mov r12,[r0+]
0a993a  mov r13,[r0+]
0a993c  movb RL1,[r13+#0x1]
0a9940  movbz r13,RL1
0a9942  movb RL1,[r12]
0a9944  movbz r14,RL1
0a9946  add r14,#0x1
0a9948  cmp r13,r14
0a994a  jmpr cc_SGE,0x0a9952
0a994c  movb RL1,#0x0
0a994e  movb [r12],RL1
0a9950  rets
0a9952  LAB_0a9952: movb RL1,[r12]
0a9954  addb RL1,#0x1
0a9956  movb [r12],RL1
0a9958  LAB_0a9958: rets
*/
