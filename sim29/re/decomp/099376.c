// sys_sched_slot_5ms @ 099376  (54 bytes)

/* 5 ms scheduler slot (called by sys_sched_tick 09a6d2): calls io_adc_mux_step 0e3126 and queues
   task 0x1D (5 ms ETC/safety) into Q1 */

void sys_sched_slot_5ms(void)

{
  ushort uVar1;
  
  io_adc_mux_step();
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x1d;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
099376  calls 0x0e3126
09937a  movb RL4,#0x1d
09937e  movbz r5,0xf431
099382  movb [r5+#0xf436],RL4
099386  movb RL4,0xf431
09938a  addb RL4,#0x1
09938c  andb RL4,#0x1f
099390  movb 0xf431,RL4
099394  cmpb RL4,0xf430
099398  jmpr cc_NE,0x0993aa
09939a  bset 0xfd96.0x6
09939c  movb RL5,0xf430
0993a0  addb RL5,#0x1
0993a2  andb RL5,#0x1f
0993a6  movb 0xf430,RL5
0993aa  LAB_0993aa: rets
*/
