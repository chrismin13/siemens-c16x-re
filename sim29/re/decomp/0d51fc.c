// thr_adapt_postoff_1s @ 0d51fc  (22 bytes)

/* 1 s (task 0x42 0d2aac): decrements post-KL15-off ETC stop-learn wait counter 0xF406; sets
   0xFD7A.11 at 0 */

void thr_adapt_postoff_1s(void)

{
  ushort uVar1;
  
  if ((DAT_00f406 != '\0') && (DAT_00f406 = DAT_00f406 + -1, DAT_00f406 == '\0')) {
    uVar1 = DAT_00fd7a;
    DAT_00fd7a = uVar1 | 0x800;
  }
  return;
}


/* ---- disassembly ----
0d51fc  movb RL4,0xf406
0d5200  cmpb RL4,#0x0
0d5202  jmpr cc_EQ,0x0d5210
0d5204  subb RL4,#0x1
0d5206  movb 0xf406,RL4
0d520a  cmpb RL4,#0x0
0d520c  jmpr cc_NE,0x0d5210
0d520e  bset 0xfd7a.0xb
0d5210  LAB_0d5210: rets
*/
