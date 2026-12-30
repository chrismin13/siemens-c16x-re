// io_fpump_prime_tmr_cb @ 0ac80a  (52 bytes)

/* 10 ms timer 0 callback (0xF7D2): sets prime-timeout bit 0xFD2E.11 and queues Q1 task 0x44
   (0ac876) */

void io_fpump_prime_tmr_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 | 0x800;
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x44;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0ac80a  bset 0xfd2e.0xb
0ac80c  movb RL4,#0x44
0ac810  movbz r5,0xf431
0ac814  movb [r5+#0xf436],RL4
0ac818  movb RL4,0xf431
0ac81c  addb RL4,#0x1
0ac81e  andb RL4,#0x1f
0ac822  movb 0xf431,RL4
0ac826  cmpb RL4,0xf430
0ac82a  jmpr cc_NE,0x0ac83c
0ac82c  bset 0xfd96.0x6
0ac82e  movb RL5,0xf430
0ac832  addb RL5,#0x1
0ac834  andb RL5,#0x1f
0ac838  movb 0xf430,RL5
0ac83c  LAB_0ac83c: rets
*/
