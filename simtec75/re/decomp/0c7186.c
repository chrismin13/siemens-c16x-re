// misf_cat_recov_tmr_cb @ 0c7186  (44 bytes)

/* 100 ms timer slot 16 callback (0x92E84): steps cat-damage cut-recovery state 0xCA94 (2 if no fuel
   cut, else decrements 0xCA92 -> 3/4) */

void misf_cat_recov_tmr_cb(void)

{
  if ((v_eng_flags & 0x20) == 0) {
    v_misf_recov_state = 2;
    return;
  }
  if (v_misf_recov_cnt != '\0') {
    v_misf_recov_cnt = v_misf_recov_cnt + -1;
  }
  if (v_misf_recov_cnt != '\0') {
    v_misf_recov_state = 3;
    return;
  }
  v_misf_recov_state = 4;
  return;
}


/* ---- disassembly ----
0c7186  jnb 0xfdbe.0x5,0x0c71aa
0c718a  movb RL1,0xca92
0c718e  jmpr cc_EQ,0x0c7194
0c7190  addb 0xca92,0xff1e
0c7194  LAB_0c7194: movb RL1,0xca92
0c7198  jmpr cc_EQ,0x0c71a2
0c719a  movb RL2,#0x3
0c719c  movb 0xca94,RL2
0c71a0  rets
0c71a2  LAB_0c71a2: movb RL1,#0x4
0c71a4  movb 0xca94,RL1
0c71a8  rets
0c71aa  LAB_0c71aa: movb RL1,#0x2
0c71ac  movb 0xca94,RL1
0c71b0  rets
*/
