// can_tx_120 @ 0b066e  (242 bytes)

/* builder id 0x120 (10 ms, 7 B): b0 status, 12-bit actual torque 0xCFF2, 12-bit target 0xE4EA
   ((x+0x1900)>>3), b4 |loss 0xE646|>>5, 12-bit max torque 0xE4D4 */

void can_tx_120(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 local_2;
  
  DAT_00fdb2 = 0;
  if ((v_can_flags & 0x2000) != 0) {
    uVar2 = (DAT_00fd2e & 0x40) >> 6 ^ 1;
    PSW = PSW & 0xffbf | uVar2 << 6;
    DAT_00fdb2 = ((DAT_00fd2e & 0x40) >> 6 ^ 1) << 7 | ((v_ped_start_cat_flags & 2) >> 1) << 6 |
                 ((DAT_00fd2e & 0x40) >> 6 ^ 1) << 5 | uVar2 << 4;
  }
  v_can_tx_buf = (undefined1)DAT_00fdb2;
  if (v_tq_act_eff < -0x18ff) {
    local_2 = 0;
  }
  else if (v_tq_act_eff < 0x66f8) {
    local_2 = (v_tq_act_eff + 0x1900U >> 3) << 4;
  }
  else {
    local_2 = -0x10;
  }
  DAT_00d125 = local_2._1_1_;
  bVar1 = (byte)local_2;
  if (v_tq_target_capped < -0x18ff) {
    local_2 = 0;
  }
  else if (v_tq_target_capped < 0x66f8) {
    local_2 = v_tq_target_capped + 0x1900U >> 3;
  }
  else {
    local_2 = 0xfff;
  }
  DAT_00d126 = bVar1 | local_2._1_1_;
  DAT_00d127 = (byte)local_2;
  uVar2 = lib_abs_s16(v_tq_loss);
  DAT_00d128 = (char)(uVar2 >> 5);
  if (v_tq_max_b < -0x18ff) {
    local_2 = 0;
  }
  else if (v_tq_max_b < 0x66f8) {
    local_2 = (v_tq_max_b + 0x1900U >> 3) << 4;
  }
  else {
    local_2 = -0x10;
  }
  DAT_00d129 = local_2._1_1_;
  DAT_00d12a = (byte)local_2;
  return;
}


/* ---- disassembly ----
0b066e  sub r0,#0x2
0b0670  mov 0xfdb2,0xff1c
0b0674  jnb 0xfd36.0xd,0x0b0694
0b0678  bmovn 0xff10.0x6,0xfd2e.0x6
0b067c  bmov 0xfdb2.0x7,0xff10.0x6
0b0680  bmov 0xfdb2.0x6,0xfd66.0x1
0b0684  bmovn 0xff10.0x6,0xfd2e.0x6
0b0688  bmov 0xfdb2.0x5,0xff10.0x6
0b068c  bmovn 0xff10.0x6,0xfd2e.0x6
0b0690  bmov 0xfdb2.0x4,0xff10.0x6
0b0694  LAB_0b0694: movb RL1,0xfdb2
0b0698  movb 0xd124,RL1
0b069c  mov r12,0xcff2
0b06a0  cmp r12,#0xe700
0b06a4  jmpr cc_SGT,0x0b06ac
0b06a6  mov r13,#0x0
0b06a8  mov [r0],r13
0b06aa  jmpr cc_UC,0x0b06cc
0b06ac  LAB_0b06ac: mov r12,0xcff2
0b06b0  cmp r12,#0x66f8
0b06b4  jmpr cc_SLT,0x0b06be
0b06b6  mov r13,#0xfff0
0b06ba  mov [r0],r13
0b06bc  jmpr cc_UC,0x0b06cc
0b06be  LAB_0b06be: mov r12,0xcff2
0b06c2  add r12,#0x1900
0b06c6  shr r12,#0x3
0b06c8  shl r12,#0x4
0b06ca  mov [r0],r12
0b06cc  LAB_0b06cc: movb RL1,[r0+#0x1]
0b06d0  movb 0xd125,RL1
0b06d4  movb 0xd126,[r0]
0b06d8  mov r12,0xe4ea
0b06dc  cmp r12,#0xe700
0b06e0  jmpr cc_SGT,0x0b06e8
0b06e2  mov r13,#0x0
0b06e4  mov [r0],r13
0b06e6  jmpr cc_UC,0x0b0706
0b06e8  LAB_0b06e8: mov r12,0xe4ea
0b06ec  cmp r12,#0x66f8
0b06f0  jmpr cc_SLT,0x0b06fa
0b06f2  mov r13,#0xfff
0b06f6  mov [r0],r13
0b06f8  jmpr cc_UC,0x0b0706
0b06fa  LAB_0b06fa: mov r12,0xe4ea
0b06fe  add r12,#0x1900
0b0702  shr r12,#0x3
0b0704  mov [r0],r12
0b0706  LAB_0b0706: movb RL1,[r0+#0x1]
0b070a  orb 0xd126,RL1
0b070e  movb 0xd127,[r0]
0b0712  mov r12,0xe646
0b0716  calls 0x0a4d24
0b071a  shr r4,#0x5
0b071c  movb 0xd128,RL4
0b0720  mov r12,0xe4d4
0b0724  cmp r12,#0xe700
0b0728  jmpr cc_SGT,0x0b0730
0b072a  mov r13,#0x0
0b072c  mov [r0],r13
0b072e  jmpr cc_UC,0x0b0750
0b0730  LAB_0b0730: mov r12,0xe4d4
0b0734  cmp r12,#0x66f8
0b0738  jmpr cc_SLT,0x0b0742
0b073a  mov r13,#0xfff0
0b073e  mov [r0],r13
0b0740  jmpr cc_UC,0x0b0750
0b0742  LAB_0b0742: mov r12,0xe4d4
0b0746  add r12,#0x1900
0b074a  shr r12,#0x3
0b074c  shl r12,#0x4
0b074e  mov [r0],r12
0b0750  LAB_0b0750: movb RL1,[r0+#0x1]
0b0754  movb 0xd129,RL1
0b0758  movb 0xd12a,[r0]
0b075c  add r0,#0x2
0b075e  rets
*/
