// crk_capture_init @ 0942c8  (206 bytes)

/* Gets the crank and cam inputs ready before the engine turns. Clears the sync flags in 0xFD8C and
   0xFD8E and the counters 0xCD44..0xCD47, sets how many good teeth are needed (program byte 0x9370F
   minus 1 = 7) and which intake cam level to expect at the gap (0xF78A). Then it arms the crank
   input (every tooth time is stored in ring 0xF758 by hardware), both cam inputs and the tooth
   counters T0 and T7. If 0xFD8C.15 is set (crank sensor faulty, cam fine) the crank input stays off
   (09432e), so the engine can only start on the cam signal. Called by crk_sync_mgr 097fb8 */

void crk_capture_init(void)

{
  v_cam_edge_cnt = 0;
  v_crk_flags = v_crk_flags & 0xf907;
  v_crk_cam_gap_cnt = 0;
  DAT_00cd45 = 0;
  if ((v_crk_flags2 & 0x80) == 0) {
    v_crk_cam_phase_ref = 3;
  }
  else {
    v_crk_cam_phase_ref = 0;
  }
  v_crk_tooth_cfg = USHORT_093710;
  v_crk_teeth_req = USHORT_09370e._1_1_ + -1;
  v_crk_tooth_no = 0;
  v_crk_flags2 = v_crk_flags2 & 0x35f2 | 0x2000;
  sys_trapvec_60();
  DAT_00fcfc = 0xfe9e;
  DAT_00fcfe = 0xf758;
  PECC7 = 0x212;
  if ((v_crk_flags & 0x8000) == 0) {
    __atomic(1);
    CCM3 = CCM3 & 0xfff | 0xa000;
    CC24 = SUB32(&PTR_DAT_071001,0);
    __atomic(1);
    CCM6 = CCM6 & 0xfffa | 0xf;
    S0EIC = S0EIC & 0xff8d | 0xff;
  }
  T5CON = 0xa003;
  T5 = 0;
  __atomic(1);
  T5IC = T5IC & 0xff89 | 0xff;
  T6CON = 0x85;
  __atomic(1);
  T6IC = T6IC & 0xff8e | 0xff;
  __atomic(1);
  __atomic(1);
  CC13IC = CC13IC & 0xff90 | 0xff;
  __atomic(1);
  T01CON = T01CON & 0xfff5 | 0x4f;
  __atomic(1);
  T0 = 0x1000;
  T78CON = T78CON & 0xfff5 | 0x4f;
  v_crk_flags2 = v_crk_flags2 & 0xffdd;
  __atomic(1);
  CCM3 = CCM3 & 0xf04f | 0xbf0;
  __atomic(1);
  CC14IC = CC14IC & 0xff91 | 0xff;
  return;
}


/* ---- disassembly ----
0942c8  bclr 0xfd8c.0x3
0942ca  bclr 0xfd8c.0x6
0942cc  bclr 0xfd8c.0x4
0942ce  bclr 0xfd8c.0x5
0942d0  bclr 0xfd8c.0xa
0942d2  bclr 0xfd8e.0x2
0942d4  bclr 0xfd8e.0xf
0942d6  movb 0xcd4b,0xff1c
0942da  bclr 0xfd8e.0x9
0942dc  bclr 0xfd8c.0x7
0942de  bclr 0xfd8c.0x9
0942e0  bclr 0xfd8e.0xb
0942e2  bclr 0xfd8e.0xe
0942e4  bset 0xfd8e.0xd
0942e6  bclr 0xfd8e.0x0
0942e8  bclr 0xfd8e.0x3
0942ea  movb 0xcd44,0xff1c
0942ee  movb 0xcd45,0xff1c
0942f2  jb 0xfd8e.0x7,0x0942fe
0942f6  mov r12,#0x3
0942f8  mov 0xf78a,r12
0942fc  jmpr cc_UC,0x094302
0942fe  LAB_0942fe: mov 0xf78a,0xff1c
094302  LAB_094302: mov r12,0xb710
094306  mov 0xf752,r12
09430a  movb RL1,0xb70f
09430e  subb RL1,#0x1
094310  movb 0xcd47,RL1
094314  movb 0xcd46,0xff1c
094318  trap #0x000180
09431a  mov r13,#0xfe9e
09431e  mov 0xfcfc,r13
094322  mov r13,#0xf758
094326  mov 0xfcfe,r13
09432a  mov 0xfece,#0x212
09432e  jb 0xfd8c.0xf,0x094348
094332  atomic #0x1
094334  bfldh 0xff58,#0xf0,#0xa0
094338  mov 0xfe70,#0x1001
09433c  atomic #0x1
09433e  bfldl 0xff26,#0x5,#0xf
094342  extr #0x1
094344  bfldl 0xff70,#0x72,#0xff
094348  LAB_094348: mov 0xff46,#0xa003
09434c  mov 0xfe46,#0x0
094350  atomic #0x1
094352  bfldl 0xff66,#0x76,#0xff
094356  mov 0xff48,#0x85
09435a  atomic #0x1
09435c  bfldl 0xff68,#0x71,#0xff
094360  atomic #0x1
094362  bfldl 0xff58,#0xb0,#0xf0
094366  atomic #0x1
094368  bfldl 0xff92,#0x6f,#0xff
09436c  atomic #0x1
09436e  bfldl 0xff50,#0xa,#0x4f
094372  mov 0xfe50,#0x1000
094376  atomic #0x1
094378  bfldl 0xff20,#0xa,#0x4f
09437c  extr #0x1
09437e  mov 0xfe50,#0x1000
094382  bset 0xff20.0x6
094384  bclr 0xfd8e.0x1
094386  bclr 0xfd8e.0x5
094388  atomic #0x1
09438a  bfldh 0xff58,#0xf,#0xb
09438e  atomic #0x1
094390  bfldl 0xff94,#0x6e,#0xff
094394  rets
*/
