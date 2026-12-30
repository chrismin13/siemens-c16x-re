// can_isotp_stmin_cb @ 0e5616  (50 bytes)

/* 5 ms soft-timer 2 callback (0xF7CE, table 0x9077E): queues task 0x4A (can_isotp_send_cf 0e5648)
   into Q3 (S75 0993c8) */

void can_isotp_stmin_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x4a;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0e5616  movb RL4,#0x4a
0e561a  movbz r5,0xf435
0e561e  movb [r5+#0xf4d6],RL4
0e5622  movb RL4,0xf435
0e5626  addb RL4,#0x1
0e5628  andb RL4,#0x1f
0e562c  movb 0xf435,RL4
0e5630  cmpb RL4,0xf434
0e5634  jmpr cc_NE,0x0e5646
0e5636  bset 0xfd96.0x8
0e5638  movb RL5,0xf434
0e563c  addb RL5,#0x1
0e563e  andb RL5,#0x1f
0e5642  movb 0xf434,RL5
0e5646  LAB_0e5646: rets
*/
