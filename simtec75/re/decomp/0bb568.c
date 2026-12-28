// idle_adapt_enable @ 0bb568  (194 bytes)

/* task 0x89 (100 ms): sets FD4C.3 when idle CL (FD4E.2), ECT in [7035d, 7035c] (168..211 = 78..110
   C), |err 0xE16C| < 7066e (75 rpm) for 7015a (35x100 ms), no sensor fault (FD4C.10), stopped
   (FD76.10 clear), !FD4C.11, config stable >= 7015b (0) */

void idle_adapt_enable(void)

{
  ushort uVar1;
  
  uVar1 = v_idle_err_raw;
  if ((short)v_idle_err_raw < 0) {
    uVar1 = -v_idle_err_raw;
  }
  if (uVar1 < c_idle_adapt_err) {
    if (v_idle_stable_cnt < c_misf_rr_hold_10ms._1_1_) {
      v_idle_stable_cnt = v_idle_stable_cnt + 1;
    }
    else {
      v_cyl_cut_flags = v_cyl_cut_flags | 0x20;
    }
  }
  else {
    v_cyl_cut_flags = v_cyl_cut_flags & 0xffdf;
    v_idle_stable_cnt = 0;
  }
  if ((v_ect < c_idle_adapt_cool_min) || (c_idle_adapt_cool_max < v_ect)) {
    v_cyl_cut_flags = v_cyl_cut_flags & 0xffef;
  }
  else {
    v_cyl_cut_flags = v_cyl_cut_flags | 0x10;
  }
  v_idle_cfg = (byte)((v_start_gear_flags & 0x40) >> 6) | (byte)(((DAT_00fd30 & 8) >> 3) << 1) |
               (byte)(((v_tq_flags & 0x100) >> 8) << 2);
  if (DAT_00c933 == v_idle_cfg) {
    if (v_idle_cfg_stable_cnt != 0xff) {
      v_idle_cfg_stable_cnt = v_idle_cfg_stable_cnt + 1;
    }
  }
  else {
    v_idle_cfg_stable_cnt = 0;
  }
  if (v_idle_cfg_stable_cnt < c_idle_adapt_cfg_time) {
    v_cyl_cut_flags = v_cyl_cut_flags & 0xffbf;
  }
  else {
    v_cyl_cut_flags = v_cyl_cut_flags | 0x40;
  }
  DAT_00c933 = v_idle_cfg;
  if (((((v_idle_cl_flags & 4) != 0) && ((v_cyl_cut_flags & 0x10) != 0)) &&
      ((v_cyl_cut_flags & 0x400) == 0)) &&
     ((((DAT_00fd76 & 0x400) == 0 && ((v_cyl_cut_flags & 0x20) != 0)) &&
      (((v_cyl_cut_flags & 0x800) == 0 && ((v_cyl_cut_flags & 0x40) != 0)))))) {
    v_cyl_cut_flags = v_cyl_cut_flags | 8;
    return;
  }
  v_cyl_cut_flags = v_cyl_cut_flags & 0xfff7;
  return;
}


/* ---- disassembly ----
0bb568  mov r12,0xe16c
0bb56c  cmp r12,#0x0
0bb56e  jmpr cc_SGE,0x0bb578
0bb570  mov r12,0xe16c
0bb574  neg r12
0bb576  jmpr cc_UC,0x0bb57c
0bb578  LAB_0bb578: mov r12,0xe16c
0bb57c  LAB_0bb57c: cmp r12,0x66e
0bb580  jmpr cc_NC,0x0bb596
0bb582  movb RL1,0xc931
0bb586  cmpb RL1,0x15a
0bb58a  jmpr cc_NC,0x0bb592
0bb58c  subb 0xc931,0xff1e
0bb590  jmpr cc_UC,0x0bb59c
0bb592  LAB_0bb592: bset 0xfd4c.0x5
0bb594  jmpr cc_UC,0x0bb59c
0bb596  LAB_0bb596: bclr 0xfd4c.0x5
0bb598  movb 0xc931,0xff1c
0bb59c  LAB_0bb59c: movb RL1,0xcb55
0bb5a0  cmpb RL1,0x35d
0bb5a4  jmpr cc_C,0x0bb5b0
0bb5a6  cmpb RL1,0x35c
0bb5aa  jmpr cc_UGT,0x0bb5b0
0bb5ac  bset 0xfd4c.0x4
0bb5ae  jmpr cc_UC,0x0bb5b2
0bb5b0  LAB_0bb5b0: bclr 0xfd4c.0x4
0bb5b2  LAB_0bb5b2: mov r1,#0x0
0bb5b4  bmov r1.0x0,0xfd30.0x3
0bb5b8  shl r1,#0x1
0bb5ba  movb RL2,#0x0
0bb5bc  bmov r2.0x0,0xfdc4.0x6
0bb5c0  orb RL2,RL1
0bb5c2  mov r1,#0x0
0bb5c4  bmov r1.0x0,0xfd70.0x8
0bb5c8  shl r1,#0x2
0bb5ca  orb RL2,RL1
0bb5cc  movb 0xc934,RL2
0bb5d0  movb RL1,0xc933
0bb5d4  cmpb RL1,0xc934
0bb5d8  jmpr cc_EQ,0x0bb5e0
0bb5da  movb 0xc932,0xff1c
0bb5de  jmpr cc_UC,0x0bb5ee
0bb5e0  LAB_0bb5e0: movbz r12,0xc932
0bb5e4  cmp r12,#0xff
0bb5e8  jmpr cc_SGE,0x0bb5ee
0bb5ea  subb 0xc932,0xff1e
0bb5ee  LAB_0bb5ee: movb RL1,0xc932
0bb5f2  cmpb RL1,0x15b
0bb5f6  jmpr cc_C,0x0bb5fc
0bb5f8  bset 0xfd4c.0x6
0bb5fa  jmpr cc_UC,0x0bb5fe
0bb5fc  LAB_0bb5fc: bclr 0xfd4c.0x6
0bb5fe  LAB_0bb5fe: movb RL1,0xc934
0bb602  movb 0xc933,RL1
0bb606  jnb 0xfd4e.0x2,0x0bb626
0bb60a  jnb 0xfd4c.0x4,0x0bb626
0bb60e  jb 0xfd4c.0xa,0x0bb626
0bb612  jb 0xfd76.0xa,0x0bb626
0bb616  jnb 0xfd4c.0x5,0x0bb626
0bb61a  jb 0xfd4c.0xb,0x0bb626
0bb61e  jnb 0xfd4c.0x6,0x0bb626
0bb622  bset 0xfd4c.0x3
0bb624  rets
0bb626  LAB_0bb626: bclr 0xfd4c.0x3
0bb628  rets
*/
