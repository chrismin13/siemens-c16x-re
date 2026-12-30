// lam_htr1_preheat_tmr_cb @ 0c6b6e  (68 bytes)

/* 10 ms soft-timer 7 callback (0xF7E0): decrements 0xE250, re-arms 0xF7E0=1, queues Q3 task 0x50
   (0c6b68) */

void lam_htr1_preheat_tmr_cb(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  
  cVar1 = DAT_00e250;
  cVar2 = DAT_00e250;
  DAT_00e250 = cVar2 + -1;
  if (cVar1 != '\0') {
    DAT_00f7e0 = 1;
    *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x50;
    DAT_00f435 = DAT_00f435 + 1 & 0x1f;
    if (DAT_00f435 == v_sched_q3_head) {
      uVar3 = DAT_00fd96;
      DAT_00fd96 = uVar3 | 0x100;
      v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
    }
  }
  return;
}


/* ---- disassembly ----
0c6b6e  movb RL4,0xe250
0c6b72  addb 0xe250,0xff1e
0c6b76  cmpb RL4,#0x0
0c6b78  jmpr cc_EQ,0x0c6bb0
0c6b7a  mov r4,#0x1
0c6b7c  mov 0xf7e0,r4
0c6b80  movb RL4,#0x50
0c6b84  movbz r5,0xf435
0c6b88  movb [r5+#0xf4d6],RL4
0c6b8c  movb RL4,0xf435
0c6b90  addb RL4,#0x1
0c6b92  andb RL4,#0x1f
0c6b96  movb 0xf435,RL4
0c6b9a  cmpb RL4,0xf434
0c6b9e  jmpr cc_NE,0x0c6bb0
0c6ba0  bset 0xfd96.0x8
0c6ba2  movb RL5,0xf434
0c6ba6  addb RL5,#0x1
0c6ba8  andb RL5,#0x1f
0c6bac  movb 0xf434,RL5
0c6bb0  LAB_0c6bb0: rets
*/
