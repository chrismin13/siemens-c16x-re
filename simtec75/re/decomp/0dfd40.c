// sys_pwr_hook_afterrun_cyclic @ 0dfd40  (44 bytes)

/* ECU awake but the ignition never came on (0xCF29 still 0xAA): counts 0xE7D0 and lets the main
   relay go (FD06.7 = 0) after 500 passes */

void sys_pwr_hook_afterrun_cyclic(void)

{
  if (v_kl15_edge_marker == -0x56) {
    if (499 < v_afterrun_nokl15_cnt) {
      v_ext_latch = v_ext_latch & 0xff7f;
      __atomic(3);
      DAT_00a000 = v_ext_latch;
      return;
    }
    v_afterrun_nokl15_cnt = v_afterrun_nokl15_cnt + 1;
  }
  return;
}


/* ---- disassembly ----
0dfd40  movb RL1,0xcf29
0dfd44  cmpb RL1,#0xaa
0dfd48  jmpr cc_NE,0x0dfd6a
0dfd4a  mov r12,0xe7d0
0dfd4e  cmp r12,#0x1f4
0dfd52  jmpr cc_C,0x0dfd66
0dfd54  bclr 0xfd06.0x7
0dfd56  atomic #0x3
0dfd58  mov r13,0xfd06
0dfd5c  extp 0x2, #0x1
0dfd60  mov 0x2000,r13
0dfd64  rets
0dfd66  LAB_0dfd66: sub 0xe7d0,0xff1e
0dfd6a  LAB_0dfd6a: rets
*/
