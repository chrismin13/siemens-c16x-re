// misf_inhibit_timer_10ms @ 0cac50  (82 bytes)

/* task 0x63 (10 ms): decrements 0xE3CA, reloads on throttle delta 0xC1F5 > 0x738B3(0xC1F6) or A/C
   clutch edge 0xFD9A.0 */

void misf_inhibit_timer_10ms(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  if (v_misf_inhibit_tmr == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = v_misf_inhibit_tmr - 1;
  }
  lib_axis_set_a_u8(0xb93,0x1c,v_thr_angle_b);
  bVar1 = lib_split1d_u8((short)&m_misf_thr_delta_inh,0x1c);
  uVar3 = uVar2;
  if ((bVar1 < v_thr_angle_delta) && (uVar3 = c_misf_thr_tr_inh_tmr, c_misf_thr_tr_inh_tmr <= uVar2)
     ) {
    uVar3 = uVar2;
  }
  v_misf_inhibit_tmr = uVar3;
  if (((bool)((byte)v_ac_flags & 1 ^ (byte)((v_misf_ols_ped_flags & 2) >> 1))) &&
     (v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfffd | (v_ac_flags & 1) << 1,
     v_misf_inhibit_tmr = c_misf_ac_inh_tmr, c_misf_ac_inh_tmr <= uVar3)) {
    v_misf_inhibit_tmr = uVar3;
  }
  return;
}


/* ---- disassembly ----
0cac50  mov [-r0],r8
0cac52  mov r8,0xe3ca
0cac56  jmpr cc_EQ,0x0cac5a
0cac58  sub r8,#0x1
0cac5a  LAB_0cac5a: mov r12,#0xb93
0cac5e  mov r13,#0x1c
0cac62  movbz r14,0xc1f6
0cac66  calls 0x0a3002
0cac6a  mov r12,#0x38b3
0cac6e  mov r13,#0x1c
0cac72  calls 0x0a3168
0cac76  cmpb RL4,0xc1f5
0cac7a  jmpr cc_NC,0x0cac86
0cac7c  cmp r8,0x7d6
0cac80  jmpr cc_NC,0x0cac86
0cac82  mov r8,0x7d6
0cac86  LAB_0cac86: bcmp 0xfd9a.0x0,0xfd64.0x1
0cac8a  jmpr cc_NN,0x0cac9a
0cac8c  bmov 0xfd64.0x1,0xfd9a.0x0
0cac90  cmp r8,0x4fa
0cac94  jmpr cc_NC,0x0cac9a
0cac96  mov r8,0x4fa
0cac9a  LAB_0cac9a: mov 0xe3ca,r8
0cac9e  mov r8,[r0+]
0caca0  rets
*/
