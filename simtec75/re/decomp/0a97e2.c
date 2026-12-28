// ccp_event_task @ 0a97e2  (110 bytes)

/* event task 4 (0x93138): 0xFD92.2 (CRO received) -> queue task 0x65 ccp_cro_handler (Q3); 0xFD92.3
   -> queue task 0x6A ccp_daq_retry (Q1) */

void ccp_event_task(void)

{
  if ((DAT_00fd92 & 4) != 0) {
    DAT_00fd92 = DAT_00fd92 & 0xfffb;
    (&v_sched_q3)[v_sched_q3_wr] = 0x65;
    v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
    if (v_sched_q3_wr == v_sched_q3_rd) {
      v_sys_flags = v_sys_flags | 0x1000;
      v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
    }
  }
  if ((DAT_00fd92 & 8) != 0) {
    DAT_00fd92 = DAT_00fd92 & 0xfff7;
    (&v_sched_q1)[v_sched_q1_wr] = 0x6a;
    v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
    if (v_sched_q1_wr == v_sched_q1_rd) {
      v_sys_flags = v_sys_flags | 0x400;
      v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0a97e2  jnb 0xfd92.0x2,0x0a9818
0a97e6  bclr 0xfd92.0x2
0a97e8  movb RL1,#0x65
0a97ec  movbz r12,0xce12
0a97f0  movb [r12+#0xce93],RL1
0a97f4  movb RL2,0xce12
0a97f8  addb RL2,#0x1
0a97fa  andb RL2,#0x3f
0a97fe  movb 0xce12,RL2
0a9802  cmpb RL2,0xce11
0a9806  jmpr cc_NE,0x0a9818
0a9808  bset 0xfd96.0xc
0a980a  movb RL3,0xce11
0a980e  addb RL3,#0x1
0a9810  andb RL3,#0x3f
0a9814  movb 0xce11,RL3
0a9818  LAB_0a9818: jnb 0xfd92.0x3,0x0a984e
0a981c  bclr 0xfd92.0x3
0a981e  movb RL1,#0x6a
0a9822  movbz r12,0xce0e
0a9826  movb [r12+#0xce13],RL1
0a982a  movb RL2,0xce0e
0a982e  addb RL2,#0x1
0a9830  andb RL2,#0x3f
0a9834  movb 0xce0e,RL2
0a9838  cmpb RL2,0xce0d
0a983c  jmpr cc_NE,0x0a984e
0a983e  bset 0xfd96.0xa
0a9840  movb RL3,0xce0d
0a9844  addb RL3,#0x1
0a9846  andb RL3,#0x3f
0a984a  movb 0xce0d,RL3
0a984e  LAB_0a984e: rets
*/
