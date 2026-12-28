// cam_diag_ptrs_init @ 0be954  (110 bytes)

/* bind intake/exhaust cam struct diagnostic counter pointers (D3F8/C948..A, D3FA/C94B..D) */

void cam_diag_ptrs_init(void)

{
  if (v_cam_struct_ptr == -0x2bf4) {
    uRam0714da = 0xd3f8;
    uRam0714ea = 0xc948;
    uRam0714ee = 0xc949;
    uRam0714f0 = 0xc94a;
  }
  if (v_cam_struct_ptr == -0x2ac0) {
    uRam07160e = 0xd3fa;
    uRam07161e = 0xc94b;
    uRam071622 = 0xc94c;
    uRam071624 = 0xc94d;
  }
  return;
}


/* ---- disassembly ----
0be954  mov r12,0xd676
0be958  cmp r12,#0xd40c
0be95c  jmpr cc_NE,0x0be98a
0be95e  mov r13,#0xd3f8
0be962  mov [r12+#0xce],r13
0be966  mov r12,#0xc948
0be96a  mov r13,0xd676
0be96e  mov [r13+#0xde],r12
0be972  mov r12,#0xc949
0be976  mov r13,0xd676
0be97a  mov [r13+#0xe2],r12
0be97e  mov r12,#0xc94a
0be982  mov r13,0xd676
0be986  mov [r13+#0xe4],r12
0be98a  LAB_0be98a: mov r12,0xd676
0be98e  cmp r12,#0xd540
0be992  jmpr cc_NE,0x0be9c0
0be994  mov r13,#0xd3fa
0be998  mov [r12+#0xce],r13
0be99c  mov r12,#0xc94b
0be9a0  mov r13,0xd676
0be9a4  mov [r13+#0xde],r12
0be9a8  mov r12,#0xc94c
0be9ac  mov r13,0xd676
0be9b0  mov [r13+#0xe2],r12
0be9b4  mov r12,#0xc94d
0be9b8  mov r13,0xd676
0be9bc  mov [r13+#0xe4],r12
0be9c0  LAB_0be9c0: rets
*/
