// vss_timer3_cb @ 0ab704  (56 bytes)

/* 10 ms soft-timer 3 (0xF7D8) callback: reloads 0xF7D8=1 and queues Q3 task 0x46 (0ab73c,
   VSS/driver event task) */

void vss_timer3_cb(void)

{
  ushort uVar1;
  
  DAT_00f7d8 = 1;
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x46;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0ab704  mov r4,#0x1
0ab706  mov 0xf7d8,r4
0ab70a  movb RL4,#0x46
0ab70e  movbz r5,0xf435
0ab712  movb [r5+#0xf4d6],RL4
0ab716  movb RL4,0xf435
0ab71a  addb RL4,#0x1
0ab71c  andb RL4,#0x1f
0ab720  movb 0xf435,RL4
0ab724  cmpb RL4,0xf434
0ab728  jmpr cc_NE,0x0ab73a
0ab72a  bset 0xfd96.0x8
0ab72c  movb RL5,0xf434
0ab730  addb RL5,#0x1
0ab732  andb RL5,#0x1f
0ab736  movb 0xf434,RL5
0ab73a  LAB_0ab73a: rets
*/
