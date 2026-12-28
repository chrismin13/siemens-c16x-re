// lam_task_5ms @ 0d7a80  (184 bytes)

/* task 0x06 (5 ms): copies flag words 0xFDB6/0xFDBA/0xFDBC into lambda object 0xF460, sets 0xF5EC =
   0xF460, toggles 0xFD7E.5 and every 2nd call (10 ms) queues tasks 0x25 (lam_task_a) and 0x26
   (lam_task_b) */

void lam_task_5ms(void)

{
  ushort uVar1;
  
  if ((v_eng_flags3 & 0x20) == 0) {
    DAT_073460 = v_lam_cl_flags;
    DAT_0734a6 = v_cat_purge_flags & 0xff0;
    DAT_0734c0 = v_cat_purge_flags & 0xf;
    PTR_DAT_0735ca._0_2_ = v_cat_purge_flags & 0xf000;
    DAT_07357c = DAT_00fdbc & 0x3f;
    DAT_0735c0 = DAT_00fdbc & 0xfc00;
  }
  v_lam_obj_ptr = 0xf460;
  uVar1 = (v_eng_flags3 & 0x20) >> 5;
  v_eng_flags3 = v_eng_flags3 & 0xffdf | (uVar1 ^ 1) << 5;
  if (!(bool)((byte)uVar1 ^ 1)) {
    (&v_sched_q2)[v_sched_q2_wr] = 0x25;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
    (&v_sched_q2)[v_sched_q2_wr] = 0x26;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0d7a80  jb 0xfd7e.0x5,0x0d7ac8
0d7a84  mov r12,#0xf460
0d7a88  mov [r12],0xfdb6
0d7a8c  mov r13,0xfdba
0d7a90  and r13,#0xff0
0d7a94  mov [r12+#0x46],r13
0d7a98  mov r13,0xfdba
0d7a9c  and r13,#0xf
0d7aa0  mov [r12+#0x60],r13
0d7aa4  mov r13,0xfdba
0d7aa8  and r13,#0xf000
0d7aac  mov [r12+#0x16a],r13
0d7ab0  mov r13,0xfdbc
0d7ab4  and r13,#0x3f
0d7ab8  mov [r12+#0x11c],r13
0d7abc  mov r13,0xfdbc
0d7ac0  and r13,#0xfc00
0d7ac4  mov [r12+#0x160],r13
0d7ac8  LAB_0d7ac8: mov r12,#0xf460
0d7acc  mov 0xf5ec,r12
0d7ad0  bxor 0xfd7e.0x5,0xfd1e.0x0
0d7ad4  jmpr cc_N,0x0d7b36
0d7ad6  movb RL1,#0x25
0d7ada  movbz r13,0xce10
0d7ade  movb [r13+#0xce53],RL1
0d7ae2  movb RL2,0xce10
0d7ae6  addb RL2,#0x1
0d7ae8  andb RL2,#0x3f
0d7aec  movb 0xce10,RL2
0d7af0  cmpb RL2,0xce0f
0d7af4  jmpr cc_NE,0x0d7b06
0d7af6  bset 0xfd96.0xb
0d7af8  movb RL3,0xce0f
0d7afc  addb RL3,#0x1
0d7afe  andb RL3,#0x3f
0d7b02  movb 0xce0f,RL3
0d7b06  LAB_0d7b06: movb RL1,#0x26
0d7b0a  movbz r12,0xce10
0d7b0e  movb [r12+#0xce53],RL1
0d7b12  movb RL2,0xce10
0d7b16  addb RL2,#0x1
0d7b18  andb RL2,#0x3f
0d7b1c  movb 0xce10,RL2
0d7b20  cmpb RL2,0xce0f
0d7b24  jmpr cc_NE,0x0d7b36
0d7b26  bset 0xfd96.0xb
0d7b28  movb RL3,0xce0f
0d7b2c  addb RL3,#0x1
0d7b2e  andb RL3,#0x3f
0d7b32  movb 0xce0f,RL3
0d7b36  LAB_0d7b36: rets
*/
