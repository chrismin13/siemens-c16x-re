// sens_map_stab_seg_task @ 0c673c  (102 bytes)

/* WARNING: Removing unreachable block (ram,0x0c676c) */
/* MAP and throttle steadiness counters for the P0105 plausibility check; 70810=65535 makes the MAP
   gradient test always pass */

void sens_map_stab_seg_task(void)

{
  if ((v_pwr_flags & 0x800) == 0) {
    return;
  }
  if (v_map_adc_grad_f < c_map_grad_ok_max) {
    if (c_map_grad_ok_cnt <= v_map_grad_ok_cnt) {
      v_misf_map_flags = v_misf_map_flags | 2;
      goto LAB_0c6764;
    }
    v_map_grad_ok_cnt = v_map_grad_ok_cnt + 1;
  }
  else {
    v_map_grad_ok_cnt = 0;
  }
  v_misf_map_flags = v_misf_map_flags & 0xfffd;
LAB_0c6764:
  if ((v_thr_angle_delta < c_map_thr_step_max) && (v_thr_limp_level == '\0')) {
    if (c_map_thr_ok_cnt <= v_map_thr_ok_cnt) {
      v_misf_map_flags = v_misf_map_flags | 4;
      return;
    }
    v_map_thr_ok_cnt = v_map_thr_ok_cnt + 1;
  }
  else {
    v_map_thr_ok_cnt = '\0';
  }
  v_misf_map_flags = v_misf_map_flags & 0xfffb;
  return;
}


/* ---- disassembly ----
0c673c  jnb 0xfd8a.0xb,0x0c67a0
0c6740  mov r12,0xd77a
0c6744  cmp r12,0x810
0c6748  jmpr cc_NC,0x0c675e
0c674a  movb RL1,0xca90
0c674e  cmpb RL1,0x151
0c6752  jmpr cc_NC,0x0c675a
0c6754  subb 0xca90,0xff1e
0c6758  jmpr cc_UC,0x0c6762
0c675a  LAB_0c675a: bset 0xfd58.0x1
0c675c  jmpr cc_UC,0x0c6764
0c675e  LAB_0c675e: movb 0xca90,0xff1c
0c6762  LAB_0c6762: bclr 0xfd58.0x1
0c6764  LAB_0c6764: movb RL1,0xc1f5
0c6768  cmpb RL1,#0x0
0c676a  jmpr cc_NC,0x0c6774
0c676c  movbz r12,0xc1f5
0c6770  neg r12
0c6772  jmpr cc_UC,0x0c6778
0c6774  LAB_0c6774: movbz r12,0xc1f5
0c6778  LAB_0c6778: movbz r13,0x3d6
0c677c  cmp r12,r13
0c677e  jmpr cc_SGE,0x0c679a
0c6780  movb RL1,0xc804
0c6784  jmpr cc_NE,0x0c679a
0c6786  movb RL2,0xca91
0c678a  cmpb RL2,0x154
0c678e  jmpr cc_NC,0x0c6796
0c6790  subb 0xca91,0xff1e
0c6794  jmpr cc_UC,0x0c679e
0c6796  LAB_0c6796: bset 0xfd58.0x2
0c6798  rets
0c679a  LAB_0c679a: movb 0xca91,0xff1c
0c679e  LAB_0c679e: bclr 0xfd58.0x2
0c67a0  LAB_0c67a0: rets
*/
