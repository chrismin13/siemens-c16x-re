// alt_com_tmr13_cb @ 09e7c2  (56 bytes)

/* 10 ms soft-timer 13 callback (0xF7EC): reloads 3 (30 ms) and pushes task 0x4F (09e68e) onto Q3 */

void alt_com_tmr13_cb(void)

{
  ushort uVar1;
  
  DAT_00f7ec = 3;
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x4f;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
09e7c2  mov r4,#0x3
09e7c4  mov 0xf7ec,r4
09e7c8  movb RL4,#0x4f
09e7cc  movbz r5,0xf435
09e7d0  movb [r5+#0xf4d6],RL4
09e7d4  movb RL4,0xf435
09e7d8  addb RL4,#0x1
09e7da  andb RL4,#0x1f
09e7de  movb 0xf435,RL4
09e7e2  cmpb RL4,0xf434
09e7e6  jmpr cc_NE,0x09e7f8
09e7e8  bset 0xfd96.0x8
09e7ea  movb RL5,0xf434
09e7ee  addb RL5,#0x1
09e7f0  andb RL5,#0x1f
09e7f4  movb 0xf434,RL5
09e7f8  LAB_09e7f8: rets
*/
