// cru_deviation_cancel @ 0b379c  (394 bytes)

/* 10 ms suspend logic -> FD3C.9: updates over/underspeed counters 0xD186/0xD188 and rpm/speed ratio
   0xD184; cancels/erases if ubatt < cal 0x70413; suspends if gear<2, over/underspeed > cal
   0x7077C/0x7077A, speed outside [target-0x7088E, target+0xD18A] in hold, or ratio deviation > cal
   0x7029E (manual) / 0x7029F (AT) */

void cru_deviation_cancel(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  if (((v_cru_flags & 0x4000) == 0) || (v_cru_state != '\x01')) {
    v_cru_overspeed_cnt = 0;
    v_cru_flags = v_cru_flags & 0xfdff;
LAB_0b37f6:
    v_cru_underspeed_cnt = 0;
  }
  else {
    v_cru_flags = v_cru_flags & 0xfdff;
    uVar2 = lib_add_sat_u16(v_cru_vtarget,c_cru_overspeed_thr);
    if (uVar2 < v_veh_speed_f) {
      if (v_cru_overspeed_cnt != 0xffff) {
        v_cru_overspeed_cnt = v_cru_overspeed_cnt + 1;
      }
    }
    else {
      v_cru_overspeed_cnt = 0;
    }
    uVar2 = lib_sub_sat_u16(v_cru_vtarget,c_cru_underspeed_thr);
    if (uVar2 <= v_veh_speed_f) goto LAB_0b37f6;
    if (v_cru_underspeed_cnt != 0xffff) {
      v_cru_underspeed_cnt = v_cru_underspeed_cnt + 1;
    }
  }
  v_cru_rpm_speed_ratio = lib_muldiv_u16_rnd_sat(v_rpm,0x40,v_veh_speed_f);
  if (0x1fe0 < v_cru_rpm_speed_ratio) {
    v_cru_rpm_speed_ratio = 0x1fe0;
  }
  if ((v_trans_mode == '\x02') && ((v_cru_flags & 0x4000) != 0)) {
    if ((DAT_00fd2e & 0x2000) == 0) {
      if (v_cru_at_ratio_hold == '\0') goto LAB_0b384c;
      v_cru_at_ratio_hold = v_cru_at_ratio_hold + -1;
    }
    else {
      v_cru_at_ratio_hold = c_cru_at_ratio_hold_t;
    }
    v_cru_ratio_engaged = v_cru_rpm_speed_ratio;
  }
LAB_0b384c:
  if ((v_cru_flags & 0x100) != 0) {
    return;
  }
  if (v_ubatt < c_cru_ubatt_min) {
    v_cru_flags = v_cru_flags | 0x240;
    v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x10;
  }
  if (v_gear < 2) {
    v_cru_flags = v_cru_flags | 0x200;
    v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x20;
    return;
  }
  if ((v_cru_flags & 0x4000) == 0) {
    return;
  }
  if (((v_cru_overspeed_cnt <= c_cru_overspeed_max_t) &&
      (v_cru_underspeed_cnt <= c_cru_underspeed_max_t)) &&
     ((v_cru_state != '\x01' ||
      ((uVar2 = lib_add_sat_u16(v_cru_vtarget,v_cru_resume_window), v_veh_speed_f <= uVar2 &&
       (uVar2 = lib_sub_sat_u16(v_cru_vtarget,c_cru_underspeed_abort), uVar2 <= v_veh_speed_f))))))
  {
    if (v_trans_mode == '\0') {
      uVar3 = lib_absdiff_u16(v_cru_rpm_speed_ratio,v_cru_ratio_engaged);
      bVar1 = lib_div_shl8_sat_u8(uVar3,v_cru_ratio_engaged);
      if (c_cru_ratio_dev_max < bVar1) goto LAB_0b3914;
    }
    if (v_trans_mode != '\x02') {
      return;
    }
    uVar3 = lib_absdiff_u16(v_cru_rpm_speed_ratio,v_cru_ratio_engaged);
    bVar1 = lib_div_shl8_sat_u8(uVar3,v_cru_ratio_engaged);
    if (bVar1 <= c_cru_ratio_dev_max_at) {
      return;
    }
  }
LAB_0b3914:
  v_cru_flags = v_cru_flags | 0x200;
  v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x10;
  return;
}


/* ---- disassembly ----
0b379c  bclr 0xfd3c.0x9
0b379e  jnb 0xfd3c.0xe,0x0b37f2
0b37a2  movb RL1,0xc7d8
0b37a6  cmpb RL1,#0x1
0b37a8  jmpr cc_NE,0x0b37f2
0b37aa  mov r12,0xd19c
0b37ae  mov r13,0x8a4
0b37b2  calls 0x0a42e6
0b37b6  cmp r4,0xd1ac
0b37ba  jmpr cc_NC,0x0b37cc
0b37bc  mov r12,0xd186
0b37c0  cmp r12,#0xffff
0b37c4  jmpr cc_NC,0x0b37d0
0b37c6  sub 0xd186,0xff1e
0b37ca  jmpr cc_UC,0x0b37d0
0b37cc  LAB_0b37cc: mov 0xd186,0xff1c
0b37d0  LAB_0b37d0: mov r12,0xd19c
0b37d4  mov r13,0x890
0b37d8  calls 0x0a4eb2
0b37dc  cmp r4,0xd1ac
0b37e0  jmpr cc_ULE,0x0b37f6
0b37e2  mov r12,0xd188
0b37e6  cmp r12,#0xffff
0b37ea  jmpr cc_NC,0x0b37fa
0b37ec  sub 0xd188,0xff1e
0b37f0  jmpr cc_UC,0x0b37fa
0b37f2  LAB_0b37f2: mov 0xd186,0xff1c
0b37f6  LAB_0b37f6: mov 0xd188,0xff1c
0b37fa  LAB_0b37fa: mov r12,0xe15a
0b37fe  mov r13,#0x40
0b3802  mov r14,0xd1ac
0b3806  calls 0x0a461a
0b380a  mov r12,r4
0b380c  cmp r12,#0x1fe0
0b3810  jmpr cc_ULE,0x0b381c
0b3812  mov r12,#0x1fe0
0b3816  mov 0xd184,r12
0b381a  jmpr cc_UC,0x0b3820
0b381c  LAB_0b381c: mov 0xd184,r12
0b3820  LAB_0b3820: movb RL1,0xcbba
0b3824  cmpb RL1,#0x2
0b3826  jmpr cc_NE,0x0b384c
0b3828  jnb 0xfd3c.0xe,0x0b384c
0b382c  jnb 0xfd2e.0xd,0x0b383a
0b3830  movb RL2,0x2f2
0b3834  movb 0xc7c5,RL2
0b3838  jmpr cc_UC,0x0b3844
0b383a  LAB_0b383a: movb RL1,0xc7c5
0b383e  jmpr cc_EQ,0x0b384c
0b3840  addb 0xc7c5,0xff1e
0b3844  LAB_0b3844: mov r12,0xd184
0b3848  mov 0xd19e,r12
0b384c  LAB_0b384c: jb 0xfd3c.0x8,0x0b3924
0b3850  movb RL1,0xcd3a
0b3854  cmpb RL1,0x413
0b3858  jmpr cc_NC,0x0b386c
0b385a  bset 0xfd3c.0x9
0b385c  bset 0xfd3c.0x6
0b385e  movb RL1,#0x3
0b3860  andb 0xc7c2,RL1
0b3864  movb RL2,#0x10
0b3868  orb 0xc7c2,RL2
0b386c  LAB_0b386c: movb RL1,0xcbc5
0b3870  cmpb RL1,#0x1
0b3872  jmpr cc_UGT,0x0b3886
0b3874  bset 0xfd3c.0x9
0b3876  movb RL2,#0x3
0b3878  andb 0xc7c2,RL2
0b387c  movb RL3,#0x20
0b3880  orb 0xc7c2,RL3
0b3884  rets
0b3886  LAB_0b3886: jnb 0xfd3c.0xe,0x0b3924
0b388a  mov r12,0xd186
0b388e  cmp r12,0x77c
0b3892  jmpa cc_UGT,0x0b3914
0b3896  mov r13,0xd188
0b389a  cmp r13,0x77a
0b389e  jmpa cc_UGT,0x0b3914
0b38a2  movb RL1,0xc7d8
0b38a6  cmpb RL1,#0x1
0b38a8  jmpr cc_NE,0x0b38ce
0b38aa  mov r12,0xd19c
0b38ae  mov r13,0xd18a
0b38b2  calls 0x0a42e6
0b38b6  cmp r4,0xd1ac
0b38ba  jmpr cc_C,0x0b3914
0b38bc  mov r12,0xd19c
0b38c0  mov r13,0x88e
0b38c4  calls 0x0a4eb2
0b38c8  cmp r4,0xd1ac
0b38cc  jmpr cc_UGT,0x0b3914
0b38ce  LAB_0b38ce: movb RL1,0xcbba
0b38d2  jmpr cc_NE,0x0b38f0
0b38d4  mov r12,0xd184
0b38d8  mov r13,0xd19e
0b38dc  calls 0x0a4ea8
0b38e0  mov r12,r4
0b38e2  mov r13,0xd19e
0b38e6  calls 0x0a44e6
0b38ea  cmpb RL4,0x29e
0b38ee  jmpr cc_UGT,0x0b3914
0b38f0  LAB_0b38f0: movb RL1,0xcbba
0b38f4  cmpb RL1,#0x2
0b38f6  jmpr cc_NE,0x0b3924
0b38f8  mov r12,0xd184
0b38fc  mov r13,0xd19e
0b3900  calls 0x0a4ea8
0b3904  mov r12,r4
0b3906  mov r13,0xd19e
0b390a  calls 0x0a44e6
0b390e  cmpb RL4,0x29f
0b3912  jmpr cc_ULE,0x0b3924
0b3914  LAB_0b3914: bset 0xfd3c.0x9
0b3916  movb RL1,#0x3
0b3918  andb 0xc7c2,RL1
0b391c  movb RL2,#0x10
0b3920  orb 0xc7c2,RL2
0b3924  LAB_0b3924: rets
*/
