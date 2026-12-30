// lam_5ms_sched_div @ 0c48e6  (232 bytes)

/* 5 ms hook in task 0x1D (0d27b4); toggles 0xFD4A.3 (10 ms divider), snapshots 0xFDAE..0xFDB6 into
   bank-1 struct 0xCE28 (0xD008=0xCE28), queues Q1 tasks 0x1E (0c49ce) & 0x1F (0c4a30) */

void lam_5ms_sched_div(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = v_lam_flags_a;
  if ((uVar1 & 8) == 0) {
    DAT_0f0e28 = v_lam_cl_flags;
    uVar1 = v_lam_o2_flags;
    DAT_0f0ede = uVar1 & 0xf;
    uVar1 = v_lam_o2_flags;
    DAT_0f0f0a = uVar1 & 0xfff0;
    uVar1 = v_lam_sw_flags;
    DAT_0f0e84 = uVar1 & 0x7f;
    uVar1 = v_lam_sw_flags;
    DAT_0f0eaa = uVar1 & 0xff80;
    uVar1 = v_lam_purge_flags;
    PTR_DAT_0f0f76._0_2_ = uVar1 & 0x3ff;
    uVar1 = v_lam_purge_flags;
    DAT_0f0ea4 = uVar1 & 0xf000;
    uVar1 = v_lam_adapt_flags;
    DAT_0f0e2a = uVar1 & 0xfff;
    uVar1 = v_lam_adapt_flags;
    DAT_0f0edc = uVar1 & 0x7000;
    v_lam_bank_ptr = 0xce28;
  }
  else {
    v_lam_bank_ptr = 0xce28;
  }
  uVar1 = v_lam_flags_a;
  uVar2 = v_lam_flags_a;
  v_lam_flags_a = uVar2 & 0xfff7 | ((uVar1 & 8) >> 3 ^ 1) << 3;
  uVar1 = v_lam_flags_a;
  if ((uVar1 & 8) == 0) {
    *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x1e;
    DAT_00f431 = DAT_00f431 + 1 & 0x1f;
    if (DAT_00f431 == v_sched_q1_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x40;
      v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
    }
    *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x1f;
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
0c48e6  jb 0xfd4a.0x3,0x0c495c
0c48ea  mov r12,#0xce28
0c48ee  mov [r12],0xfdae
0c48f2  mov r4,0xfdb0
0c48f6  and r4,#0xf
0c48fa  mov [r12+#0xb6],r4
0c48fe  mov r4,0xfdb0
0c4902  and r4,#0xfff0
0c4906  mov [r12+#0xe2],r4
0c490a  mov r4,0xfdb2
0c490e  and r4,#0x7f
0c4912  mov [r12+#0x5c],r4
0c4916  mov r4,0xfdb2
0c491a  and r4,#0xff80
0c491e  mov [r12+#0x82],r4
0c4922  mov r4,0xfdb4
0c4926  and r4,#0x3ff
0c492a  mov [r12+#0x14e],r4
0c492e  mov r4,0xfdb4
0c4932  and r4,#0xf000
0c4936  mov [r12+#0x7c],r4
0c493a  mov r4,0xfdb6
0c493e  and r4,#0xfff
0c4942  mov [r12+#0x2],r4
0c4946  mov r4,0xfdb6
0c494a  and r4,#0x7000
0c494e  mov [r12+#0xb4],r4
0c4952  mov r4,#0xce28
0c4956  mov 0xd008,r4
0c495a  jmpr cc_UC,0x0c4964
0c495c  LAB_0c495c: mov r4,#0xce28
0c4960  mov 0xd008,r4
0c4964  LAB_0c4964: bxor 0xfd4a.0x3,0xfd1e.0x0
0c4968  jb 0xfd4a.0x3,0x0c49cc
0c496c  movb RL4,#0x1e
0c4970  movbz r5,0xf431
0c4974  movb [r5+#0xf436],RL4
0c4978  movb RL4,0xf431
0c497c  addb RL4,#0x1
0c497e  andb RL4,#0x1f
0c4982  movb 0xf431,RL4
0c4986  cmpb RL4,0xf430
0c498a  jmpr cc_NE,0x0c499c
0c498c  bset 0xfd96.0x6
0c498e  movb RL5,0xf430
0c4992  addb RL5,#0x1
0c4994  andb RL5,#0x1f
0c4998  movb 0xf430,RL5
0c499c  LAB_0c499c: movb RL4,#0x1f
0c49a0  movbz r5,0xf431
0c49a4  movb [r5+#0xf436],RL4
0c49a8  movb RL4,0xf431
0c49ac  addb RL4,#0x1
0c49ae  andb RL4,#0x1f
0c49b2  movb 0xf431,RL4
0c49b6  cmpb RL4,0xf430
0c49ba  jmpr cc_NE,0x0c49cc
0c49bc  bset 0xfd96.0x6
0c49be  movb RL5,0xf430
0c49c2  addb RL5,#0x1
0c49c4  andb RL5,#0x1f
0c49c8  movb 0xf430,RL5
0c49cc  LAB_0c49cc: rets
*/
