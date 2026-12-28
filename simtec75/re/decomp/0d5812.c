// sys_queue_start_tasks @ 0d5812  (1182 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CORRECTS sys_queue_start_tasks in 11_tq.tsv: crank-segment (180 CA) task dispatcher: queues tasks
   0x71,0x29,0x15,0x3F,0,1,0x5C,0x5B,0x18,0x16,0x8C,0x8D,2,3,0x17, steps fuel_cut_pattern (0bb0dc)
   with mode-2 rpm limit 0x709F0 (194=6208 rpm), decimates task 0xB via 0xFD3A.9 (>4512 rpm), queues
   0x67,0x37/0x36+0x7B,0xD,0xA */

void sys_queue_start_tasks(void)

{
  (&v_sched_q1)[v_sched_q1_wr] = 0x71;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  if (((v_eng_flags & 1) != 0) && ((v_sys_flags & 0x80) == 0)) {
    (&v_sched_q1)[v_sched_q1_wr] = 0x29;
    v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
    if (v_sched_q1_wr == v_sched_q1_rd) {
      v_sys_flags = v_sys_flags | 0x400;
      v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
    }
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x15;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x3f;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 1;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x5c;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x5b;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x18;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x16;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x8c;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x8d;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 2;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 3;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x17;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  if (v_cut_ramp_mode != '\0') {
    if ((v_cut_ramp_mode == '\x02') &&
       ((v_rpm_grad <= c_cut_ramp2_rpm_thr || (-1 < v_idle_err_raw)))) {
      v_cut_ramp_mode = '\0';
      v_cut_ramp_hold = '\0';
      v_cut_ramp_steps = 0;
    }
    else if (v_cut_ramp_hold != '\0') {
      v_cut_ramp_hold = v_cut_ramp_hold + -1;
      goto LAB_0d5b1c;
    }
    fuel_cut_pattern();
  }
LAB_0d5b1c:
  if ((v_drv_misc_flags & 0x200) == 0) {
    (&v_sched_q1)[v_sched_q1_wr] = 0xb;
    v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
    if (v_sched_q1_wr == v_sched_q1_rd) {
      v_sys_flags = v_sys_flags | 0x400;
      v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
    }
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0x67;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  if ((v_seg_cyl_next1 == '\0') || (v_seg_cyl_next1 == '\x02')) {
    (&v_sched_q1)[v_sched_q1_wr] = 0x37;
    v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
    if (v_sched_q1_wr == v_sched_q1_rd) {
      v_sys_flags = v_sys_flags | 0x400;
      v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
    }
  }
  if ((v_seg_cyl_next1 == '\x01') || (v_seg_cyl_next1 == '\x03')) {
    if ((DAT_00e0e6 == 0) && (_v_crk_sync_err == 0)) {
      DAT_00fd7a = DAT_00fd7a | 0x40;
    }
    else {
      DAT_00fd7a = DAT_00fd7a & 0xffbf;
    }
    DAT_00e0e6 = _v_crk_sync_err;
    (&v_sched_q1)[v_sched_q1_wr] = 0x36;
    v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
    if (v_sched_q1_wr == v_sched_q1_rd) {
      v_sys_flags = v_sys_flags | 0x400;
      v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
    }
  }
  if ((v_seg_cyl_next1 == '\x01') || (v_seg_cyl_next1 == '\x03')) {
    (&v_sched_q2)[v_sched_q2_wr] = 0x7b;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
  }
  (&v_sched_q1)[v_sched_q1_wr] = 0xd;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  if (v_seg_cyl_next1 == '\0') {
    (&v_sched_q2)[v_sched_q2_wr] = 10;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0d5812  movb RL1,#0x71
0d5816  movbz r12,0xce0e
0d581a  movb [r12+#0xce13],RL1
0d581e  movb RL2,0xce0e
0d5822  addb RL2,#0x1
0d5824  andb RL2,#0x3f
0d5828  movb 0xce0e,RL2
0d582c  cmpb RL2,0xce0d
0d5830  jmpr cc_NE,0x0d5842
0d5832  bset 0xfd96.0xa
0d5834  movb RL3,0xce0d
0d5838  addb RL3,#0x1
0d583a  andb RL3,#0x3f
0d583e  movb 0xce0d,RL3
0d5842  LAB_0d5842: jnb 0xfdbe.0x0,0x0d587a
0d5846  jb 0xfd96.0x7,0x0d587a
0d584a  movb RL1,#0x29
0d584e  movbz r12,0xce0e
0d5852  movb [r12+#0xce13],RL1
0d5856  movb RL2,0xce0e
0d585a  addb RL2,#0x1
0d585c  andb RL2,#0x3f
0d5860  movb 0xce0e,RL2
0d5864  cmpb RL2,0xce0d
0d5868  jmpr cc_NE,0x0d587a
0d586a  bset 0xfd96.0xa
0d586c  movb RL3,0xce0d
0d5870  addb RL3,#0x1
0d5872  andb RL3,#0x3f
0d5876  movb 0xce0d,RL3
0d587a  LAB_0d587a: movb RL1,#0x15
0d587e  movbz r12,0xce0e
0d5882  movb [r12+#0xce13],RL1
0d5886  movb RL2,0xce0e
0d588a  addb RL2,#0x1
0d588c  andb RL2,#0x3f
0d5890  movb 0xce0e,RL2
0d5894  cmpb RL2,0xce0d
0d5898  jmpr cc_NE,0x0d58aa
0d589a  bset 0xfd96.0xa
0d589c  movb RL3,0xce0d
0d58a0  addb RL3,#0x1
0d58a2  andb RL3,#0x3f
0d58a6  movb 0xce0d,RL3
0d58aa  LAB_0d58aa: movb RL1,#0x3f
0d58ae  movbz r12,0xce0e
0d58b2  movb [r12+#0xce13],RL1
0d58b6  movb RL2,0xce0e
0d58ba  addb RL2,#0x1
0d58bc  andb RL2,#0x3f
0d58c0  movb 0xce0e,RL2
0d58c4  cmpb RL2,0xce0d
0d58c8  jmpr cc_NE,0x0d58da
0d58ca  bset 0xfd96.0xa
0d58cc  movb RL3,0xce0d
0d58d0  addb RL3,#0x1
0d58d2  andb RL3,#0x3f
0d58d6  movb 0xce0d,RL3
0d58da  LAB_0d58da: movb RL1,#0x0
0d58dc  movbz r12,0xce0e
0d58e0  movb [r12+#0xce13],RL1
0d58e4  movb RL2,0xce0e
0d58e8  addb RL2,#0x1
0d58ea  andb RL2,#0x3f
0d58ee  movb 0xce0e,RL2
0d58f2  cmpb RL2,0xce0d
0d58f6  jmpr cc_NE,0x0d5908
0d58f8  bset 0xfd96.0xa
0d58fa  movb RL3,0xce0d
0d58fe  addb RL3,#0x1
0d5900  andb RL3,#0x3f
0d5904  movb 0xce0d,RL3
0d5908  LAB_0d5908: movb RL1,#0x1
0d590a  movbz r12,0xce0e
0d590e  movb [r12+#0xce13],RL1
0d5912  movb RL2,0xce0e
0d5916  addb RL2,#0x1
0d5918  andb RL2,#0x3f
0d591c  movb 0xce0e,RL2
0d5920  cmpb RL2,0xce0d
0d5924  jmpr cc_NE,0x0d5936
0d5926  bset 0xfd96.0xa
0d5928  movb RL3,0xce0d
0d592c  addb RL3,#0x1
0d592e  andb RL3,#0x3f
0d5932  movb 0xce0d,RL3
0d5936  LAB_0d5936: movb RL1,#0x5c
0d593a  movbz r12,0xce0e
0d593e  movb [r12+#0xce13],RL1
0d5942  movb RL2,0xce0e
0d5946  addb RL2,#0x1
0d5948  andb RL2,#0x3f
0d594c  movb 0xce0e,RL2
0d5950  cmpb RL2,0xce0d
0d5954  jmpr cc_NE,0x0d5966
0d5956  bset 0xfd96.0xa
0d5958  movb RL3,0xce0d
0d595c  addb RL3,#0x1
0d595e  andb RL3,#0x3f
0d5962  movb 0xce0d,RL3
0d5966  LAB_0d5966: movb RL1,#0x5b
0d596a  movbz r12,0xce0e
0d596e  movb [r12+#0xce13],RL1
0d5972  movb RL2,0xce0e
0d5976  addb RL2,#0x1
0d5978  andb RL2,#0x3f
0d597c  movb 0xce0e,RL2
0d5980  cmpb RL2,0xce0d
0d5984  jmpr cc_NE,0x0d5996
0d5986  bset 0xfd96.0xa
0d5988  movb RL3,0xce0d
0d598c  addb RL3,#0x1
0d598e  andb RL3,#0x3f
0d5992  movb 0xce0d,RL3
0d5996  LAB_0d5996: movb RL1,#0x18
0d599a  movbz r12,0xce0e
0d599e  movb [r12+#0xce13],RL1
0d59a2  movb RL2,0xce0e
0d59a6  addb RL2,#0x1
0d59a8  andb RL2,#0x3f
0d59ac  movb 0xce0e,RL2
0d59b0  cmpb RL2,0xce0d
0d59b4  jmpr cc_NE,0x0d59c6
0d59b6  bset 0xfd96.0xa
0d59b8  movb RL3,0xce0d
0d59bc  addb RL3,#0x1
0d59be  andb RL3,#0x3f
0d59c2  movb 0xce0d,RL3
0d59c6  LAB_0d59c6: movb RL1,#0x16
0d59ca  movbz r12,0xce0e
0d59ce  movb [r12+#0xce13],RL1
0d59d2  movb RL2,0xce0e
0d59d6  addb RL2,#0x1
0d59d8  andb RL2,#0x3f
0d59dc  movb 0xce0e,RL2
0d59e0  cmpb RL2,0xce0d
0d59e4  jmpr cc_NE,0x0d59f6
0d59e6  bset 0xfd96.0xa
0d59e8  movb RL3,0xce0d
0d59ec  addb RL3,#0x1
0d59ee  andb RL3,#0x3f
0d59f2  movb 0xce0d,RL3
0d59f6  LAB_0d59f6: movb RL1,#0x8c
0d59fa  movbz r12,0xce0e
0d59fe  movb [r12+#0xce13],RL1
0d5a02  movb RL2,0xce0e
0d5a06  addb RL2,#0x1
0d5a08  andb RL2,#0x3f
0d5a0c  movb 0xce0e,RL2
0d5a10  cmpb RL2,0xce0d
0d5a14  jmpr cc_NE,0x0d5a26
0d5a16  bset 0xfd96.0xa
0d5a18  movb RL3,0xce0d
0d5a1c  addb RL3,#0x1
0d5a1e  andb RL3,#0x3f
0d5a22  movb 0xce0d,RL3
0d5a26  LAB_0d5a26: movb RL1,#0x8d
0d5a2a  movbz r12,0xce0e
0d5a2e  movb [r12+#0xce13],RL1
0d5a32  movb RL2,0xce0e
0d5a36  addb RL2,#0x1
0d5a38  andb RL2,#0x3f
0d5a3c  movb 0xce0e,RL2
0d5a40  cmpb RL2,0xce0d
0d5a44  jmpr cc_NE,0x0d5a56
0d5a46  bset 0xfd96.0xa
0d5a48  movb RL3,0xce0d
0d5a4c  addb RL3,#0x1
0d5a4e  andb RL3,#0x3f
0d5a52  movb 0xce0d,RL3
0d5a56  LAB_0d5a56: movb RL1,#0x2
0d5a58  movbz r12,0xce0e
0d5a5c  movb [r12+#0xce13],RL1
0d5a60  movb RL2,0xce0e
0d5a64  addb RL2,#0x1
0d5a66  andb RL2,#0x3f
0d5a6a  movb 0xce0e,RL2
0d5a6e  cmpb RL2,0xce0d
0d5a72  jmpr cc_NE,0x0d5a84
0d5a74  bset 0xfd96.0xa
0d5a76  movb RL3,0xce0d
0d5a7a  addb RL3,#0x1
0d5a7c  andb RL3,#0x3f
0d5a80  movb 0xce0d,RL3
0d5a84  LAB_0d5a84: movb RL1,#0x3
0d5a86  movbz r12,0xce0e
0d5a8a  movb [r12+#0xce13],RL1
0d5a8e  movb RL2,0xce0e
0d5a92  addb RL2,#0x1
0d5a94  andb RL2,#0x3f
0d5a98  movb 0xce0e,RL2
0d5a9c  cmpb RL2,0xce0d
0d5aa0  jmpr cc_NE,0x0d5ab2
0d5aa2  bset 0xfd96.0xa
0d5aa4  movb RL3,0xce0d
0d5aa8  addb RL3,#0x1
0d5aaa  andb RL3,#0x3f
0d5aae  movb 0xce0d,RL3
0d5ab2  LAB_0d5ab2: movb RL1,#0x17
0d5ab6  movbz r12,0xce0e
0d5aba  movb [r12+#0xce13],RL1
0d5abe  movb RL2,0xce0e
0d5ac2  addb RL2,#0x1
0d5ac4  andb RL2,#0x3f
0d5ac8  movb 0xce0e,RL2
0d5acc  cmpb RL2,0xce0d
0d5ad0  jmpr cc_NE,0x0d5ae2
0d5ad2  bset 0xfd96.0xa
0d5ad4  movb RL3,0xce0d
0d5ad8  addb RL3,#0x1
0d5ada  andb RL3,#0x3f
0d5ade  movb 0xce0d,RL3
0d5ae2  LAB_0d5ae2: movb RL1,0xcc02
0d5ae6  jmpr cc_EQ,0x0d5b1c
0d5ae8  cmpb RL1,#0x2
0d5aea  jmpr cc_NE,0x0d5b0c
0d5aec  movb RL2,0xcadb
0d5af0  cmpb RL2,0x9f0
0d5af4  jmpr cc_SLE,0x0d5afe
0d5af6  mov r12,0xe16c
0d5afa  cmp r12,#0x0
0d5afc  jmpr cc_SLT,0x0d5b0c
0d5afe  LAB_0d5afe: movb 0xcc02,0xff1c
0d5b02  movb 0xcc04,0xff1c
0d5b06  movb 0xcc03,0xff1c
0d5b0a  jmpr cc_UC,0x0d5b12
0d5b0c  LAB_0d5b0c: movb RL1,0xcc04
0d5b10  jmpr cc_NE,0x0d5b18
0d5b12  LAB_0d5b12: calls 0x0bb0dc
0d5b16  jmpr cc_UC,0x0d5b1c
0d5b18  LAB_0d5b18: addb 0xcc04,0xff1e
0d5b1c  LAB_0d5b1c: jb 0xfd3a.0x9,0x0d5b4e
0d5b20  movb RL1,#0xb
0d5b22  movbz r12,0xce0e
0d5b26  movb [r12+#0xce13],RL1
0d5b2a  movb RL2,0xce0e
0d5b2e  addb RL2,#0x1
0d5b30  andb RL2,#0x3f
0d5b34  movb 0xce0e,RL2
0d5b38  cmpb RL2,0xce0d
0d5b3c  jmpr cc_NE,0x0d5b4e
0d5b3e  bset 0xfd96.0xa
0d5b40  movb RL3,0xce0d
0d5b44  addb RL3,#0x1
0d5b46  andb RL3,#0x3f
0d5b4a  movb 0xce0d,RL3
0d5b4e  LAB_0d5b4e: movb RL1,#0x67
0d5b52  movbz r12,0xce0e
0d5b56  movb [r12+#0xce13],RL1
0d5b5a  movb RL2,0xce0e
0d5b5e  addb RL2,#0x1
0d5b60  andb RL2,#0x3f
0d5b64  movb 0xce0e,RL2
0d5b68  cmpb RL2,0xce0d
0d5b6c  jmpr cc_NE,0x0d5b7e
0d5b6e  bset 0xfd96.0xa
0d5b70  movb RL3,0xce0d
0d5b74  addb RL3,#0x1
0d5b76  andb RL3,#0x3f
0d5b7a  movb 0xce0d,RL3
0d5b7e  LAB_0d5b7e: movb RL1,0xcadd
0d5b82  jmpr cc_EQ,0x0d5b88
0d5b84  cmpb RL1,#0x2
0d5b86  jmpr cc_NE,0x0d5bb8
0d5b88  LAB_0d5b88: movb RL1,#0x37
0d5b8c  movbz r12,0xce0e
0d5b90  movb [r12+#0xce13],RL1
0d5b94  movb RL2,0xce0e
0d5b98  addb RL2,#0x1
0d5b9a  andb RL2,#0x3f
0d5b9e  movb 0xce0e,RL2
0d5ba2  cmpb RL2,0xce0d
0d5ba6  jmpr cc_NE,0x0d5bb8
0d5ba8  bset 0xfd96.0xa
0d5baa  movb RL3,0xce0d
0d5bae  addb RL3,#0x1
0d5bb0  andb RL3,#0x3f
0d5bb4  movb 0xce0d,RL3
0d5bb8  LAB_0d5bb8: movb RL1,0xcadd
0d5bbc  cmpb RL1,#0x1
0d5bbe  jmpr cc_EQ,0x0d5bc4
0d5bc0  cmpb RL1,#0x3
0d5bc2  jmpr cc_NE,0x0d5c10
0d5bc4  LAB_0d5bc4: mov r12,0xe0e6
0d5bc8  jmpr cc_NE,0x0d5bd6
0d5bca  mov r13,0xf750
0d5bce  cmp r13,#0x0
0d5bd0  jmpr cc_NE,0x0d5bd6
0d5bd2  bset 0xfd7a.0x6
0d5bd4  jmpr cc_UC,0x0d5bd8
0d5bd6  LAB_0d5bd6: bclr 0xfd7a.0x6
0d5bd8  LAB_0d5bd8: mov r12,0xf750
0d5bdc  mov 0xe0e6,r12
0d5be0  movb RL1,#0x36
0d5be4  movbz r13,0xce0e
0d5be8  movb [r13+#0xce13],RL1
0d5bec  movb RL2,0xce0e
0d5bf0  addb RL2,#0x1
0d5bf2  andb RL2,#0x3f
0d5bf6  movb 0xce0e,RL2
0d5bfa  cmpb RL2,0xce0d
0d5bfe  jmpr cc_NE,0x0d5c10
0d5c00  bset 0xfd96.0xa
0d5c02  movb RL3,0xce0d
0d5c06  addb RL3,#0x1
0d5c08  andb RL3,#0x3f
0d5c0c  movb 0xce0d,RL3
0d5c10  LAB_0d5c10: movb RL1,0xcadd
0d5c14  cmpb RL1,#0x1
0d5c16  jmpr cc_EQ,0x0d5c1c
0d5c18  cmpb RL1,#0x3
0d5c1a  jmpr cc_NE,0x0d5c4c
0d5c1c  LAB_0d5c1c: movb RL1,#0x7b
0d5c20  movbz r12,0xce10
0d5c24  movb [r12+#0xce53],RL1
0d5c28  movb RL2,0xce10
0d5c2c  addb RL2,#0x1
0d5c2e  andb RL2,#0x3f
0d5c32  movb 0xce10,RL2
0d5c36  cmpb RL2,0xce0f
0d5c3a  jmpr cc_NE,0x0d5c4c
0d5c3c  bset 0xfd96.0xb
0d5c3e  movb RL3,0xce0f
0d5c42  addb RL3,#0x1
0d5c44  andb RL3,#0x3f
0d5c48  movb 0xce0f,RL3
0d5c4c  LAB_0d5c4c: movb RL1,#0xd
0d5c4e  movbz r12,0xce0e
0d5c52  movb [r12+#0xce13],RL1
0d5c56  movb RL2,0xce0e
0d5c5a  addb RL2,#0x1
0d5c5c  andb RL2,#0x3f
0d5c60  movb 0xce0e,RL2
0d5c64  cmpb RL2,0xce0d
0d5c68  jmpr cc_NE,0x0d5c7a
0d5c6a  bset 0xfd96.0xa
0d5c6c  movb RL3,0xce0d
0d5c70  addb RL3,#0x1
0d5c72  andb RL3,#0x3f
0d5c76  movb 0xce0d,RL3
0d5c7a  LAB_0d5c7a: movb RL1,0xcadd
0d5c7e  jmpr cc_NE,0x0d5cae
0d5c80  movb RL2,#0xa
0d5c82  movbz r12,0xce10
0d5c86  movb [r12+#0xce53],RL2
0d5c8a  movb RL1,0xce10
0d5c8e  addb RL1,#0x1
0d5c90  andb RL1,#0x3f
0d5c94  movb 0xce10,RL1
0d5c98  cmpb RL1,0xce0f
0d5c9c  jmpr cc_NE,0x0d5cae
0d5c9e  bset 0xfd96.0xb
0d5ca0  movb RL3,0xce0f
0d5ca4  addb RL3,#0x1
0d5ca6  andb RL3,#0x3f
0d5caa  movb 0xce0f,RL3
0d5cae  LAB_0d5cae: rets
*/
