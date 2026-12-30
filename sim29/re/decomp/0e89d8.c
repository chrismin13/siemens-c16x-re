// io_ubatt_timer_cb @ 0e89d8  (56 bytes)

/* 10 ms soft-timer 6 callback (0xF7DE, table 0x907A0): re-arms 0xF7DE=3 (30 ms) and queues task
   0x2B (io_ubatt_plaus_task 0e8a10) into Q2 */

void io_ubatt_timer_cb(void)

{
  ushort uVar1;
  
  DAT_00f7de = 3;
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x2b;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0e89d8  mov r4,#0x3
0e89da  mov 0xf7de,r4
0e89de  movb RL4,#0x2b
0e89e2  movbz r5,0xf433
0e89e6  movb [r5+#0xf456],RL4
0e89ea  movb RL4,0xf433
0e89ee  addb RL4,#0x1
0e89f0  andb RL4,#0x7f
0e89f4  movb 0xf433,RL4
0e89f8  cmpb RL4,0xf432
0e89fc  jmpr cc_NE,0x0e8a0e
0e89fe  bset 0xfd96.0x7
0e8a00  movb RL5,0xf432
0e8a04  addb RL5,#0x1
0e8a06  andb RL5,#0x7f
0e8a0a  movb 0xf432,RL5
0e8a0e  LAB_0e8a0e: rets
*/
