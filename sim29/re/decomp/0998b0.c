// sys_sched_slot_1s @ 0998b0  (242 bytes)

/* 1 s scheduler slot (called by 09a6d2): queues Q2 (0x3D,0x33) & Q3 (0x42,0x43,0x52) */

void sys_sched_slot_1s(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x3d;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x33;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x42;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x43;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x52;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0998b0  movb RL4,#0x3d
0998b4  movbz r5,0xf433
0998b8  movb [r5+#0xf456],RL4
0998bc  movb RL4,0xf433
0998c0  addb RL4,#0x1
0998c2  andb RL4,#0x7f
0998c6  movb 0xf433,RL4
0998ca  cmpb RL4,0xf432
0998ce  jmpr cc_NE,0x0998e0
0998d0  bset 0xfd96.0x7
0998d2  movb RL5,0xf432
0998d6  addb RL5,#0x1
0998d8  andb RL5,#0x7f
0998dc  movb 0xf432,RL5
0998e0  LAB_0998e0: movb RL4,#0x33
0998e4  movbz r5,0xf433
0998e8  movb [r5+#0xf456],RL4
0998ec  movb RL4,0xf433
0998f0  addb RL4,#0x1
0998f2  andb RL4,#0x7f
0998f6  movb 0xf433,RL4
0998fa  cmpb RL4,0xf432
0998fe  jmpr cc_NE,0x099910
099900  bset 0xfd96.0x7
099902  movb RL5,0xf432
099906  addb RL5,#0x1
099908  andb RL5,#0x7f
09990c  movb 0xf432,RL5
099910  LAB_099910: movb RL4,#0x42
099914  movbz r5,0xf435
099918  movb [r5+#0xf4d6],RL4
09991c  movb RL4,0xf435
099920  addb RL4,#0x1
099922  andb RL4,#0x1f
099926  movb 0xf435,RL4
09992a  cmpb RL4,0xf434
09992e  jmpr cc_NE,0x099940
099930  bset 0xfd96.0x8
099932  movb RL5,0xf434
099936  addb RL5,#0x1
099938  andb RL5,#0x1f
09993c  movb 0xf434,RL5
099940  LAB_099940: movb RL4,#0x43
099944  movbz r5,0xf435
099948  movb [r5+#0xf4d6],RL4
09994c  movb RL4,0xf435
099950  addb RL4,#0x1
099952  andb RL4,#0x1f
099956  movb 0xf435,RL4
09995a  cmpb RL4,0xf434
09995e  jmpr cc_NE,0x099970
099960  bset 0xfd96.0x8
099962  movb RL5,0xf434
099966  addb RL5,#0x1
099968  andb RL5,#0x1f
09996c  movb 0xf434,RL5
099970  LAB_099970: movb RL4,#0x52
099974  movbz r5,0xf435
099978  movb [r5+#0xf4d6],RL4
09997c  movb RL4,0xf435
099980  addb RL4,#0x1
099982  andb RL4,#0x1f
099986  movb 0xf435,RL4
09998a  cmpb RL4,0xf434
09998e  jmpr cc_NE,0x0999a0
099990  bset 0xfd96.0x8
099992  movb RL5,0xf434
099996  addb RL5,#0x1
099998  andb RL5,#0x1f
09999c  movb 0xf434,RL5
0999a0  LAB_0999a0: rets
*/
