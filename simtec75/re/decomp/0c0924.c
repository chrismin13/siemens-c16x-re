// cam_pwm_tables_upd @ 0c0924  (220 bytes)

/* 100 ms update of cam PWM freq (D3FC/D3FE) and ubatt/temp duty scale factors (C953/C954) */

void cam_pwm_tables_upd(short param_1)

{
  short sVar1;
  
  sVar1 = v_cam_param_ptr;
  lib_axis_set_a_u8(0x1d7,0x1d,v_ubatt);
  v_cam_pwm_freq = lib_split1d_u16(0x83c,0x1f);
  v_cam_pwm_freq_alt = lib_split1d_u16(0x844,0x1f);
  lib_axis_set_a_u8(0x233,0x1d,v_ubatt);
  lib_axis_set_b_u8(0x238,0x1d,v_cam_sol_temp);
  v_cam_pwm_scale_a = lib_split2d_u8(0x1ca4,0x1d);
  v_cam_pwm_scale_b = lib_split2d_u8(0x1c94,0x1d);
  if (sVar1 == -0x2afc) {
    uRam071518 = lib_mul_u8_shr7_sat(v_cam_pwm_scale_a,
                                     *(undefined1 *)
                                      ((uint3)(*(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0x70000)
                                              & 0x3fff) + 0x70000));
    uRam071519 = lib_mul_u8_shr7_sat(v_cam_pwm_scale_b,
                                     *(undefined1 *)
                                      ((uint3)(*(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000)
                                              & 0x3fff) + 0x70000));
  }
  if (sVar1 == -0x29c8) {
    uRam07164c = lib_mul_u8_shr7_sat(v_cam_pwm_scale_b,
                                     *(undefined1 *)
                                      ((uint3)(*(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0x70000)
                                              & 0x3fff) + 0x70000));
    uRam07164d = lib_mul_u8_shr7_sat(v_cam_pwm_scale_a,
                                     *(undefined1 *)
                                      ((uint3)(*(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000)
                                              & 0x3fff) + 0x70000));
  }
  return;
}


/* ---- disassembly ----
0c0924  mov [-r0],r9
0c0926  mov [-r0],r8
0c0928  mov r9,r12
0c092a  mov r8,0xd674
0c092e  mov r12,#0x1d7
0c0932  mov r13,#0x1d
0c0936  movbz r14,0xcd3a
0c093a  calls 0x0a3002
0c093e  mov r12,#0x83c
0c0942  mov r13,#0x1f
0c0946  calls 0x0a31a0
0c094a  mov 0xd3fc,r4
0c094e  mov r12,#0x844
0c0952  mov r13,#0x1f
0c0956  calls 0x0a31a0
0c095a  mov 0xd3fe,r4
0c095e  mov r12,#0x233
0c0962  mov r13,#0x1d
0c0966  movbz r14,0xcd3a
0c096a  calls 0x0a3002
0c096e  mov r12,#0x238
0c0972  mov r13,#0x1d
0c0976  movbz r14,0xc1e1
0c097a  calls 0x0a3058
0c097e  mov r12,#0x1ca4
0c0982  mov r13,#0x1d
0c0986  calls 0x0a31d8
0c098a  movb 0xc953,RL4
0c098e  mov r12,#0x1c94
0c0992  mov r13,#0x1d
0c0996  calls 0x0a31d8
0c099a  movb 0xc954,RL4
0c099e  cmp r8,#0xd504
0c09a2  jmpr cc_NE,0x0c09cc
0c09a4  movbz r12,0xc953
0c09a8  mov r13,[r9+#0x4]
0c09ac  movb RL1,[r13]
0c09ae  movbz r13,RL1
0c09b0  calls 0x0a4ae0
0c09b4  movb [r8+#0x14],RL4
0c09b8  movbz r12,0xc954
0c09bc  mov r13,[r9+#0x6]
0c09c0  movb RL1,[r13]
0c09c2  movbz r13,RL1
0c09c4  calls 0x0a4ae0
0c09c8  movb [r8+#0x15],RL4
0c09cc  LAB_0c09cc: cmp r8,#0xd638
0c09d0  jmpr cc_NE,0x0c09fa
0c09d2  movbz r12,0xc954
0c09d6  mov r13,[r9+#0x4]
0c09da  movb RL1,[r13]
0c09dc  movbz r13,RL1
0c09de  calls 0x0a4ae0
0c09e2  movb [r8+#0x14],RL4
0c09e6  movbz r12,0xc953
0c09ea  mov r13,[r9+#0x6]
0c09ee  movb RL1,[r13]
0c09f0  movbz r13,RL1
0c09f2  calls 0x0a4ae0
0c09f6  movb [r8+#0x15],RL4
0c09fa  LAB_0c09fa: mov r8,[r0+]
0c09fc  mov r9,[r0+]
0c09fe  rets
*/
