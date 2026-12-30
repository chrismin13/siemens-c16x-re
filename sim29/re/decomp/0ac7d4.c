// io_fpump_eng_stop @ 0ac7d4  (54 bytes)

/* Engine stop hook: if KL15 on (0xFDAA.14), queues Q1 task 0x44 (0ac876) to stop fuel pump on stall
    */

void io_fpump_eng_stop(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x4000) != 0) {
    *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x44;
    DAT_00f431 = DAT_00f431 + 1 & 0x1f;
    if (DAT_00f431 == v_sched_q1_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x40;
      v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
    }
  }
  return;
}


/* ---- disassembly ----
0ac7d4  jnb 0xfdaa.0xe,0x0ac808
0ac7d8  movb RL4,#0x44
0ac7dc  movbz r5,0xf431
0ac7e0  movb [r5+#0xf436],RL4
0ac7e4  movb RL4,0xf431
0ac7e8  addb RL4,#0x1
0ac7ea  andb RL4,#0x1f
0ac7ee  movb 0xf431,RL4
0ac7f2  cmpb RL4,0xf430
0ac7f6  jmpr cc_NE,0x0ac808
0ac7f8  bset 0xfd96.0x6
0ac7fa  movb RL5,0xf430
0ac7fe  addb RL5,#0x1
0ac800  andb RL5,#0x1f
0ac804  movb 0xf430,RL5
0ac808  LAB_0ac808: rets
*/
