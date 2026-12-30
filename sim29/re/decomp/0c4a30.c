// lam_task_1f_ctrl_adapt @ 0c4a30  (168 bytes)

/* Task 0x1F (10 ms Q1): runs upstream O2 sample (0c75fe), switch eval (0c79e6), CL gate (0c549e),
   upstream O2 diag (0c577c), PI ctrl (0c31be) at 10 ms; LTFT (0c4b90, 0c32e2) at 20 ms; updates
   20/100/1000 ms dividers 0xE243..0xE245 */

void lam_task_1f_ctrl_adapt(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  
  lam_o2_up_sample_task();
  cVar1 = v_lam_div_100ms;
  if (cVar1 == '\0') {
    lam_o2_front_diag_en();
    lam_o2_front_diag_a();
    lam_o2_front_overrun_diag();
  }
  cVar1 = v_lam_div_1s;
  if (cVar1 == '\0') {
    lam_o2_up_diag_en_1s();
    lam_o2_front_amp_diag();
    lam_diag_inhibit_b_upd();
    lam_o2_dn_htr_diag();
  }
  lam_cl_enable_coord();
  lam_o2_up_switch_eval();
  lam_steady_flags_ol_clr();
  cVar1 = v_lam_div_20ms;
  if (cVar1 == '\0') {
    lam_adapt_enable_check();
    lam_adapt_task();
    cat_diag_fault_inhibit();
    cat_diag_window_check();
    cat_diag_steady_state();
  }
  cat_diag_eval_sm();
  uVar2 = v_lam_adapt_flags;
  uVar3 = v_lam_adapt_flags;
  v_lam_adapt_flags = uVar3 & 0xffef | ((uVar2 & 0x10) >> 4 ^ 1) << 4;
  lam_o2_up_diag_task();
  lam_pi_ctrl_task();
  cVar1 = v_lam_div_20ms;
  if (cVar1 == '\0') {
    v_lam_div_20ms = 1;
  }
  else {
    cVar1 = v_lam_div_20ms;
    v_lam_div_20ms = cVar1 + -1;
  }
  cVar1 = v_lam_div_100ms;
  if (cVar1 == '\0') {
    v_lam_div_100ms = 9;
  }
  else {
    cVar1 = v_lam_div_100ms;
    v_lam_div_100ms = cVar1 + -1;
  }
  cVar1 = v_lam_div_1s;
  if (cVar1 == '\0') {
    v_lam_div_1s = 99;
    return;
  }
  cVar1 = v_lam_div_1s;
  v_lam_div_1s = cVar1 + -1;
  return;
}


/* ---- disassembly ----
0c4a30  calls 0x0c75fe
0c4a34  movb RL4,0xe244
0c4a38  cmpb RL4,#0x0
0c4a3a  jmpr cc_NE,0x0c4a48
0c4a3c  calls 0x0dbe86
0c4a40  calls 0x0db5e6
0c4a44  calls 0x0db956
0c4a48  LAB_0c4a48: movb RL4,0xe245
0c4a4c  cmpb RL4,#0x0
0c4a4e  jmpr cc_NE,0x0c4a60
0c4a50  calls 0x0c750a
0c4a54  calls 0x0dba1a
0c4a58  calls 0x0ce8b0
0c4a5c  calls 0x0cf256
0c4a60  LAB_0c4a60: calls 0x0c549e
0c4a64  calls 0x0c79e6
0c4a68  calls 0x0c546e
0c4a6c  movb RL4,0xe243
0c4a70  cmpb RL4,#0x0
0c4a72  jmpr cc_NE,0x0c4a88
0c4a74  calls 0x0c4b90
0c4a78  calls 0x0c32e2
0c4a7c  calls 0x0cdb90
0c4a80  calls 0x0cdc18
0c4a84  calls 0x0cdcda
0c4a88  LAB_0c4a88: calls 0x0cde94
0c4a8c  bxor 0xfdb6.0x4,0xfd1e.0x0
0c4a90  calls 0x0c577c
0c4a94  calls 0x0c31be
0c4a98  movb RL4,0xe243
0c4a9c  cmpb RL4,#0x0
0c4a9e  jmpr cc_NE,0x0c4aa8
0c4aa0  movb RL5,#0x1
0c4aa2  movb 0xe243,RL5
0c4aa6  jmpr cc_UC,0x0c4aac
0c4aa8  LAB_0c4aa8: addb 0xe243,0xff1e
0c4aac  LAB_0c4aac: movb RL4,0xe244
0c4ab0  cmpb RL4,#0x0
0c4ab2  jmpr cc_NE,0x0c4abc
0c4ab4  movb RL5,#0x9
0c4ab6  movb 0xe244,RL5
0c4aba  jmpr cc_UC,0x0c4ac0
0c4abc  LAB_0c4abc: addb 0xe244,0xff1e
0c4ac0  LAB_0c4ac0: movb RL4,0xe245
0c4ac4  cmpb RL4,#0x0
0c4ac6  jmpr cc_NE,0x0c4ad2
0c4ac8  movb RL5,#0x63
0c4acc  movb 0xe245,RL5
0c4ad0  rets
0c4ad2  LAB_0c4ad2: addb 0xe245,0xff1e
0c4ad6  rets
*/
