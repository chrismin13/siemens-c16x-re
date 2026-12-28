// lam_cl_pi_reset @ 0c347a  (38 bytes)

/* zero closed-loop PI state (+0x40..+0x44), delay timers (+0x2A..+0x30), clear 0xFDB6.8/.9 */

void lam_cl_pi_reset(short param_1)

{
  *(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(param_1 + 0x42U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(param_1 + 0x44U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(param_1 + 0x2aU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(param_1 + 0x2cU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(param_1 + 0x2eU & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) = 0;
  v_lam_cl_flags = v_lam_cl_flags & 0xfcff;
  return;
}


/* ---- disassembly ----
0c347a  mov r13,#0x0
0c347c  mov [r12+#0x40],r13
0c3480  mov [r12+#0x42],r13
0c3484  mov [r12+#0x44],r13
0c3488  mov [r12+#0x2a],r13
0c348c  mov [r12+#0x2c],r13
0c3490  mov [r12+#0x2e],r13
0c3494  movb RL1,#0x0
0c3496  movb [r12+#0x30],RL1
0c349a  bclr 0xfdb6.0x8
0c349c  bclr 0xfdb6.0x9
0c349e  ret
*/
