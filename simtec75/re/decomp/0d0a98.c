// tq_antistall_floor @ 0d0a98  (326 bytes)

/* part-load min torque 0xE4D6 (bottom of pedal range): floor = max(|loss 0xE648|*k/4096 + idle I
   0xD3B8 (+Easytronic creep 0xE622), loss+min-combustion 0xE4D8); k = map 0x92274(rpm/idle 0xE172),
   PT1 cal 0x7012B (3/256 per 40 ms, tau 3.4 s) used only in part load for 0.6<=ratio<=3.0 (cal
   0x70696/0x70694), raw otherwise; every 4th 10 ms pass once run-up latch 0xFD6C.0 is set and not
   idle; = loss in fuel cut */

void tq_antistall_floor(void)

{
  bool bVar1;
  short sVar2;
  undefined2 uVar3;
  
  if ((((v_eng_flags & 4) != 0) || ((v_tq_ctrl_flags & 1) == 0)) ||
     (v_antistall_div = v_antistall_div + '\x01', v_antistall_div == '\x04')) {
    v_antistall_div = '\0';
  }
  if (v_antistall_div == '\0') {
    sVar2 = lib_map1d_u16_x16(0xa274,v_rpm_idle_ratio);
    v_antistall_k = sVar2 + -0x8000;
    if (v_antistall_k < -0xfff) {
      v_antistall_k = -0x1000;
    }
    v_antistall_k_f = lib_lerp_s16(v_antistall_k_f,v_antistall_k,(ushort)c_antistall_filt_k << 8);
    if ((((v_eng_flags & 8) == 0) || (v_rpm_idle_ratio < c_antistall_unfilt_ratio)) ||
       (v_antistall_k_sel = v_antistall_k_f, c_antistall_filt_ratio_hi < v_rpm_idle_ratio)) {
      v_antistall_k_sel = v_antistall_k;
    }
    uVar3 = lib_sub_sat_s16(v_easytronic_creep_tq,v_tq_loss_f);
    uVar3 = lib_muldiv_s16_trunc_sat(uVar3,v_antistall_k_sel,0x1000);
    uVar3 = lib_add_sat_s16(uVar3,v_easytronic_creep_tq);
    v_antistall_tq = lib_add_sat_s16(uVar3,v_idle_tq_i);
    v_tq_min_comb = lib_map2d_u16_x8y8(0xa27c,v_rpm32,v_ect);
    v_tq_min_comb_brake = lib_add_sat_s16(v_tq_loss_f,v_tq_min_comb);
    v_tq_floor = v_tq_min_comb_brake;
    if (v_tq_min_comb_brake <= v_antistall_tq) {
      v_tq_floor = v_antistall_tq;
    }
    if ((v_eng_flags & 1) == 0) {
      if (((v_runup_rpm_margin <= c_antistall_runup_a) && (v_tq_min_prestart < v_tq_floor)) ||
         (v_runup_rpm_margin <= c_antistall_runup_b)) {
        v_tq_ctrl_flags = v_tq_ctrl_flags | 1;
      }
    }
    else {
      v_tq_ctrl_flags = v_tq_ctrl_flags & 0xfffe;
    }
    if ((c_tq_min_overrun_sel == '\0') && ((v_eng_flags & 0x10) != 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1 || (v_eng_flags & 0x20) != 0) {
      v_tq_min = v_tq_loss;
      return;
    }
    if ((v_tq_ctrl_flags & 1) != 0) {
      v_tq_min = v_tq_floor;
      return;
    }
    v_tq_min = v_tq_min_prestart;
  }
  return;
}


/* ---- disassembly ----
0d0a98  jb 0xfdbe.0x2,0x0d0aac
0d0a9c  jnb 0xfd6c.0x0,0x0d0aac
0d0aa0  subb 0xcb78,0xff1e
0d0aa4  movb RL1,0xcb78
0d0aa8  cmpb RL1,#0x4
0d0aaa  jmpr cc_NE,0x0d0ab0
0d0aac  LAB_0d0aac: movb 0xcb78,0xff1c
0d0ab0  LAB_0d0ab0: movb RL1,0xcb78
0d0ab4  jmpa cc_NE,0x0d0bdc
0d0ab8  mov r12,#0xa274
0d0abc  mov r13,0xe172
0d0ac0  calls 0x0a363a
0d0ac4  add r4,#0x8000
0d0ac8  mov r12,r4
0d0aca  cmp r12,#0xf000
0d0ace  jmpr cc_SLE,0x0d0ad2
0d0ad0  jmpr cc_UC,0x0d0ad6
0d0ad2  LAB_0d0ad2: mov r12,#0xf000
0d0ad6  LAB_0d0ad6: mov 0xe4de,r12
0d0ada  mov r12,0xe4dc
0d0ade  mov r13,0xe4de
0d0ae2  movbz r14,0x12b
0d0ae6  shl r14,#0x8
0d0ae8  calls 0x0a4352
0d0aec  mov 0xe4dc,r4
0d0af0  jnb 0xfdbe.0x3,0x0d0b0a
0d0af4  mov r12,0xe172
0d0af8  cmp r12,0x696
0d0afc  jmpr cc_C,0x0d0b0a
0d0afe  cmp r12,0x694
0d0b02  jmpr cc_UGT,0x0d0b0a
0d0b04  mov 0xe4da,r4
0d0b08  jmpr cc_UC,0x0d0b12
0d0b0a  LAB_0d0b0a: mov r12,0xe4de
0d0b0e  mov 0xe4da,r12
0d0b12  LAB_0d0b12: mov r12,0xe622
0d0b16  mov r13,0xe648
0d0b1a  calls 0x0a4e2a
0d0b1e  mov r12,r4
0d0b20  mov r13,0xe4da
0d0b24  mov r14,#0x1000
0d0b28  calls 0x0a48dc
0d0b2c  mov r12,r4
0d0b2e  mov r13,0xe622
0d0b32  calls 0x0a4270
0d0b36  mov r12,r4
0d0b38  mov r13,0xd3b8
0d0b3c  calls 0x0a4270
0d0b40  mov 0xe4e0,r4
0d0b44  mov r12,#0xa27c
0d0b48  movbz r13,0xcada
0d0b4c  movbz r14,0xcb55
0d0b50  calls 0x0a3b5c
0d0b54  mov 0xe4d8,r4
0d0b58  mov r12,0xe648
0d0b5c  mov r13,r4
0d0b5e  calls 0x0a4270
0d0b62  mov 0xe4e4,r4
0d0b66  cmp r4,0xe4e0
0d0b6a  jmpr cc_SLE,0x0d0b72
0d0b6c  mov r12,0xe4e4
0d0b70  jmpr cc_UC,0x0d0b76
0d0b72  LAB_0d0b72: mov r12,0xe4e0
0d0b76  LAB_0d0b76: mov 0xe4e2,r12
0d0b7a  jb 0xfdbe.0x0,0x0d0ba0
0d0b7e  mov r13,0xe174
0d0b82  cmp r13,0x944
0d0b86  jmpr cc_SGT,0x0d0b92
0d0b88  mov r14,0xe4f4
0d0b8c  cmp r14,0xe4e2
0d0b90  jmpr cc_SLT,0x0d0b9c
0d0b92  LAB_0d0b92: mov r12,0xe174
0d0b96  cmp r12,0x946
0d0b9a  jmpr cc_SGT,0x0d0ba2
0d0b9c  LAB_0d0b9c: bset 0xfd6c.0x0
0d0b9e  jmpr cc_UC,0x0d0ba2
0d0ba0  LAB_0d0ba0: bclr 0xfd6c.0x0
0d0ba2  LAB_0d0ba2: movb RL1,0x49d
0d0ba6  jmpr cc_NE,0x0d0bb0
0d0ba8  jnb 0xfdbe.0x4,0x0d0bb0
0d0bac  mov r12,#0x1
0d0bae  jmpr cc_UC,0x0d0bb2
0d0bb0  LAB_0d0bb0: mov r12,#0x0
0d0bb2  LAB_0d0bb2: mov r13,#0x0
0d0bb4  bmov r13.0x0,0xfdbe.0x5
0d0bb8  or r12,r13
0d0bba  jmpr cc_EQ,0x0d0bc6
0d0bbc  mov r12,0xe646
0d0bc0  mov 0xe4d6,r12
0d0bc4  rets
0d0bc6  LAB_0d0bc6: jnb 0xfd6c.0x0,0x0d0bd4
0d0bca  mov r12,0xe4e2
0d0bce  mov 0xe4d6,r12
0d0bd2  rets
0d0bd4  LAB_0d0bd4: mov r12,0xe4f4
0d0bd8  mov 0xe4d6,r12
0d0bdc  LAB_0d0bdc: rets
*/
