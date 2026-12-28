// cru_speed_controller @ 0b39dc  (1116 bytes)

/* 100 ms cruise PI+FF controller (state 0xC7C7: 0 off, 1 ramp-out via 0x90C82, 2 active): err=ref-v
   -> soft deadband 0xD190 -> I 0xD194 (init from 0x90CBA/C6/D2<<8, frozen on override in hold) +
   P/FF 0xD196 (clamped +/-0x4000, added *2) -> demand 0xD18E (rate cal 0x705C6) -> filtered 0xD192
   (alpha 0x70130 up / 0x7012F dn) -> pedal equiv 0xC7C8 */

void cru_speed_controller(void)

{
  undefined2 uVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  if (v_cru_ctrl_state == '\0') {
    if ((v_cru_flags & 0x4000) != 0) {
      v_cru_ctrl_state = '\x02';
      v_cru_flags = v_cru_flags | 0x8000;
    }
  }
  else if (v_cru_ctrl_state == '\x01') {
    if ((v_cru_demand == 0) || (v_cru_cmd == '\x01')) {
LAB_0b3a16:
      v_cru_ctrl_state = '\0';
    }
  }
  else if (v_cru_ctrl_state == '\x02') {
    if (v_cru_cmd == '\x01') goto LAB_0b3a16;
    if (v_cru_cmd == '\x02') {
      v_cru_ctrl_state = '\x01';
    }
  }
  if (v_cru_ctrl_state == '\0') {
    v_cru_err_shaped = 0;
    v_cru_speed_err = 0;
    v_cru_demand = 0;
    v_cru_prop = 0;
    v_cru_integral = 0;
    goto LAB_0b3db6;
  }
  if (v_cru_ctrl_state == '\x01') {
    uVar1 = lib_map1d_u16_x8(0x8c82,v_rpm32);
    v_cru_demand = lib_sub_sat_u16(v_cru_demand,uVar1);
    goto LAB_0b3db6;
  }
  if (v_cru_ctrl_state != '\x02') goto LAB_0b3db6;
  v_cru_speed_err = lib_sub_u16_sat_s16(v_cru_vref,v_veh_speed_f);
  uVar2 = lib_abs_s16_rt(v_cru_speed_err);
  if (uVar2 < c_cru_err_deadband) {
    v_cru_err_shaped = lib_mul_s16_u8_shr8(v_cru_speed_err,c_cru_err_gain_db);
  }
  else {
    uVar1 = lib_mul_u16_u8_shr8(c_cru_err_deadband,c_cru_err_gain_db);
    uVar1 = lib_sub_sat_u16(c_cru_err_deadband,uVar1);
    if (v_cru_speed_err < 1) {
      v_cru_err_shaped = lib_add_u16_s16_sat_s16(uVar1,v_cru_speed_err);
    }
    else {
      v_cru_err_shaped = lib_sub_s16_u16_sat_s16(v_cru_speed_err,uVar1);
    }
  }
  lib_axis_set_a_u8(0x28,0x1d,v_rpm32);
  v_cru_ki = lib_split1d_u8(0x1c7c,0x1d);
  v_cru_kp = lib_split1d_u8(0x1cf4,0x1d);
  if (v_trans_mode == '\x01') {
    v_cru_kgear = lib_step1d_u8_x8(0x8c6a,v_gear);
  }
  else if (v_trans_mode == '\x02') {
    v_cru_kgear = lib_step1d_u8_x8(0x8c7a,v_gear);
  }
  else {
    v_cru_kgear = lib_step1d_u8_x8(0x8c72,v_gear);
  }
  if ((v_cru_flags & 0x8000) == 0) {
    if ((v_cru_state != '\x01') || (v_pedal_demand <= v_cru_demand)) {
      sVar3 = lib_muldiv_s16_u16_u16_trunc_sat
                        (v_cru_err_shaped,(ushort)v_cru_ki * (ushort)v_cru_kgear,0x800);
      if (v_cru_state != '\x01') {
        sVar3 = lib_mul_s16_u8_shr8(sVar3,(undefined1)c_cru_ki_ramp_scale);
      }
      if (((v_cru_demand != 0) || (-1 < sVar3)) && ((v_cru_demand != 0x7fff || (sVar3 < 1)))) {
        v_cru_integral = lib_add_u16_s16_sat_u16(v_cru_integral,sVar3);
        goto LAB_0b3c20;
      }
    }
  }
  else {
    if (v_trans_mode == '\x01') {
      sVar3 = lib_map2d_u8_x8y8(0x8cba,v_rpm32,v_gear);
      v_cru_integral = sVar3 << 8;
    }
    else if (v_trans_mode == '\x02') {
      sVar3 = lib_map2d_u8_x8y8(0x8cd2,v_rpm32,v_gear);
      v_cru_integral = sVar3 << 8;
    }
    else {
      sVar3 = lib_map2d_u8_x8y8(0x8cc6,v_rpm32,v_gear);
      v_cru_integral = sVar3 << 8;
    }
LAB_0b3c20:
    if (0x7fff < v_cru_integral) {
      v_cru_integral = 0x7fff;
    }
  }
  if (v_cru_ramp_step == 0) {
    sVar4 = lib_muldiv_s16_u16_u16_trunc_sat
                      (v_cru_err_shaped,(ushort)v_cru_kp * (ushort)v_cru_kgear,0x80);
    sVar3 = sVar4;
    if ((v_cru_flags2 & 1) != 0) {
      if (sVar4 < v_cru_prop) {
        sVar3 = lib_sub_sat_s16(v_cru_prop,(ushort)c_cru_prop_slew << 5);
        if (sVar3 <= sVar4) goto LAB_0b3c94;
      }
      else {
        sVar3 = lib_add_sat_s16(v_cru_prop,(ushort)c_cru_prop_slew << 5);
        if (sVar4 <= sVar3) {
LAB_0b3c94:
          v_cru_flags2 = v_cru_flags2 & 0xfffe;
          sVar3 = sVar4;
        }
      }
    }
  }
  else {
    v_cru_flags2 = v_cru_flags2 | 1;
    if (v_cru_ramp_step < 1) {
      uVar1 = lib_abs_s16_rt(v_cru_ramp_step);
      uVar2 = lib_map2d_u8_x8y16(0x8cae,v_rpm32,uVar1);
      v_cru_prop = (uVar2 & 0xff) * -0x80;
    }
    else {
      uVar1 = lib_abs_s16_rt(v_cru_ramp_step);
      uVar2 = lib_map2d_u8_x8y16(0x8ca2,v_rpm32,uVar1);
      v_cru_prop = (uVar2 & 0xff) << 7;
    }
    uVar1 = lib_muldiv_s16_u16_u16_trunc_sat
                      (v_cru_err_shaped,(ushort)v_cru_kp * (ushort)v_cru_kgear,0x80);
    uVar1 = lib_mul_s16_u8_shr8(uVar1,c_cru_kp_ramp_scale);
    uVar5 = lib_mul_s16_shr8_sat(v_cru_prop,(ushort)v_cru_kgear << 2);
    sVar3 = lib_add_sat_s16(uVar5,uVar1);
  }
  v_cru_prop = sVar3;
  v_cru_prop = lib_clamp_s16(v_cru_prop,0xc000,0x4000);
  if (v_cru_prop < 0) {
    if (v_cru_prop == -0x8000) {
      v_cru_prop = -0x7fff;
    }
    uVar2 = lib_sub_sat_u16(v_cru_integral,v_cru_prop * -2);
  }
  else {
    uVar2 = lib_add_sat_u16(v_cru_integral,v_cru_prop << 1);
  }
  if (0x7fff < uVar2) {
    uVar2 = 0x7fff;
  }
  if ((v_cru_flags & 0x8000) == 0) {
    if (v_cru_demand < uVar2) {
      uVar6 = lib_add_sat_u16(v_cru_demand,c_cru_demand_rate);
      v_cru_demand = uVar2;
      if (uVar2 <= uVar6) goto LAB_0b3db6;
    }
    else {
      uVar6 = lib_sub_sat_u16(v_cru_demand,c_cru_demand_rate);
      v_cru_demand = uVar2;
      if (uVar6 <= uVar2) goto LAB_0b3db6;
    }
    v_cru_demand = uVar6;
  }
  else {
    v_cru_flags = v_cru_flags & 0x7fff;
    v_cru_demand = uVar2;
  }
LAB_0b3db6:
  if (v_cru_ctrl_state == '\0') {
    v_cru_demand_f = v_pedal_demand;
    v_cru_pedal_equiv = 0;
  }
  else {
    if (v_cru_demand_f < v_cru_demand) {
      v_cru_demand_f =
           lib_lerp_u16(v_cru_demand_f,v_cru_demand,(ushort)c_cru_demand_filt_dn._1_1_ << 8);
    }
    else {
      v_cru_demand_f =
           lib_lerp_u16(v_cru_demand_f,v_cru_demand,(ushort)(byte)c_cru_demand_filt_dn << 8);
    }
    if (v_trans_mode == '\x02') {
      v_cru_pedal_equiv = lib_map2d_u8_x8y16(0x8c96,v_rpm32,v_cru_demand_f);
    }
    else {
      v_cru_pedal_equiv = lib_map2d_u8_x8y16(0x8c8a,v_rpm32,v_cru_demand_f);
    }
  }
  return;
}


/* ---- disassembly ----
0b39dc  mov [-r0],r9
0b39de  mov [-r0],r8
0b39e0  movb RL1,0xc7c7
0b39e4  jmpr cc_EQ,0x0b39f0
0b39e6  cmpb RL1,#0x1
0b39e8  jmpr cc_EQ,0x0b39fe
0b39ea  cmpb RL1,#0x2
0b39ec  jmpr cc_EQ,0x0b3a0e
0b39ee  jmpr cc_UC,0x0b3a2a
0b39f0  LAB_0b39f0: jnb 0xfd3c.0xe,0x0b3a2a
0b39f4  movb RL1,#0x2
0b39f6  movb 0xc7c7,RL1
0b39fa  bset 0xfd3c.0xf
0b39fc  jmpr cc_UC,0x0b3a2a
0b39fe  LAB_0b39fe: mov r8,0xd18e
0b3a02  jmpr cc_EQ,0x0b3a16
0b3a04  movb RL1,0xc7bd
0b3a08  cmpb RL1,#0x1
0b3a0a  jmpr cc_NE,0x0b3a2a
0b3a0c  jmpr cc_UC,0x0b3a16
0b3a0e  LAB_0b3a0e: movb RL1,0xc7bd
0b3a12  cmpb RL1,#0x1
0b3a14  jmpr cc_NE,0x0b3a1c
0b3a16  LAB_0b3a16: movb 0xc7c7,0xff1c
0b3a1a  jmpr cc_UC,0x0b3a2a
0b3a1c  LAB_0b3a1c: movb RL1,0xc7bd
0b3a20  cmpb RL1,#0x2
0b3a22  jmpr cc_NE,0x0b3a2a
0b3a24  movb RL2,#0x1
0b3a26  movb 0xc7c7,RL2
0b3a2a  LAB_0b3a2a: movb RL1,0xc7c7
0b3a2e  jmpr cc_EQ,0x0b3a3c
0b3a30  cmpb RL1,#0x1
0b3a32  jmpr cc_EQ,0x0b3a54
0b3a34  cmpb RL1,#0x2
0b3a36  jmpr cc_EQ,0x0b3a72
0b3a38  jmpa cc_UC,0x0b3db6
0b3a3c  LAB_0b3a3c: mov 0xd190,0xff1c
0b3a40  mov 0xd198,0xff1c
0b3a44  mov 0xd18e,0xff1c
0b3a48  mov 0xd196,0xff1c
0b3a4c  mov 0xd194,0xff1c
0b3a50  jmpa cc_UC,0x0b3db6
0b3a54  LAB_0b3a54: mov r12,#0x8c82
0b3a58  movbz r13,0xcada
0b3a5c  calls 0x0a35ae
0b3a60  mov r13,r4
0b3a62  mov r12,0xd18e
0b3a66  calls 0x0a4eb2
0b3a6a  mov 0xd18e,r4
0b3a6e  jmpa cc_UC,0x0b3db6
0b3a72  LAB_0b3a72: mov r12,0xd19a
0b3a76  mov r13,0xd1ac
0b3a7a  calls 0x0a4e66
0b3a7e  mov 0xd198,r4
0b3a82  mov r12,r4
0b3a84  calls 0x0dfe46
0b3a88  mov r8,0x8a0
0b3a8c  cmp r4,r8
0b3a8e  jmpr cc_NC,0x0b3aa2
0b3a90  mov r12,0xd198
0b3a94  movbz r13,0x431
0b3a98  calls 0x0a4970
0b3a9c  mov 0xd190,r4
0b3aa0  jmpr cc_UC,0x0b3ade
0b3aa2  LAB_0b3aa2: mov r12,0x8a0
0b3aa6  movbz r13,0x431
0b3aaa  calls 0x0a4b1a
0b3aae  mov r13,r4
0b3ab0  mov r12,0x8a0
0b3ab4  calls 0x0a4eb2
0b3ab8  mov r8,r4
0b3aba  mov r9,0xd198
0b3abe  cmp r9,#0x0
0b3ac0  jmpr cc_SLE,0x0b3ad0
0b3ac2  mov r12,r9
0b3ac4  mov r13,r8
0b3ac6  calls 0x0a4e3a
0b3aca  mov 0xd190,r4
0b3ace  jmpr cc_UC,0x0b3ade
0b3ad0  LAB_0b3ad0: mov r12,r8
0b3ad2  mov r13,0xd198
0b3ad6  calls 0x0a4280
0b3ada  mov 0xd190,r4
0b3ade  LAB_0b3ade: mov r12,#0x28
0b3ae2  mov r13,#0x1d
0b3ae6  movbz r14,0xcada
0b3aea  calls 0x0a3002
0b3aee  mov r12,#0x1c7c
0b3af2  mov r13,#0x1d
0b3af6  calls 0x0a3168
0b3afa  movb 0xc7c9,RL4
0b3afe  mov r12,#0x1cf4
0b3b02  mov r13,#0x1d
0b3b06  calls 0x0a3168
0b3b0a  movb 0xc7ca,RL4
0b3b0e  movb RL1,0xcbba
0b3b12  cmpb RL1,#0x1
0b3b14  jmpr cc_NE,0x0b3b28
0b3b16  mov r12,#0x8c6a
0b3b1a  movbz r13,0xcbc5
0b3b1e  calls 0x0a3fdc
0b3b22  movb 0xc7cb,RL4
0b3b26  jmpr cc_UC,0x0b3b52
0b3b28  LAB_0b3b28: movb RL1,0xcbba
0b3b2c  cmpb RL1,#0x2
0b3b2e  jmpr cc_NE,0x0b3b42
0b3b30  mov r12,#0x8c7a
0b3b34  movbz r13,0xcbc5
0b3b38  calls 0x0a3fdc
0b3b3c  movb 0xc7cb,RL4
0b3b40  jmpr cc_UC,0x0b3b52
0b3b42  LAB_0b3b42: mov r12,#0x8c72
0b3b46  movbz r13,0xcbc5
0b3b4a  calls 0x0a3fdc
0b3b4e  movb 0xc7cb,RL4
0b3b52  LAB_0b3b52: jnb 0xfd3c.0xf,0x0b3bb8
0b3b56  movb RL1,0xcbba
0b3b5a  cmpb RL1,#0x1
0b3b5c  jmpr cc_NE,0x0b3b7a
0b3b5e  mov r12,#0x8cba
0b3b62  movbz r13,0xcada
0b3b66  movbz r14,0xcbc5
0b3b6a  calls 0x0a36bc
0b3b6e  movbz r8,RL4
0b3b70  shl r8,#0x8
0b3b72  mov 0xd194,r8
0b3b76  jmpa cc_UC,0x0b3c20
0b3b7a  LAB_0b3b7a: movb RL1,0xcbba
0b3b7e  cmpb RL1,#0x2
0b3b80  jmpr cc_NE,0x0b3b9e
0b3b82  mov r12,#0x8cd2
0b3b86  movbz r13,0xcada
0b3b8a  movbz r14,0xcbc5
0b3b8e  calls 0x0a36bc
0b3b92  movbz r8,RL4
0b3b94  shl r8,#0x8
0b3b96  mov 0xd194,r8
0b3b9a  jmpa cc_UC,0x0b3c20
0b3b9e  LAB_0b3b9e: mov r12,#0x8cc6
0b3ba2  movbz r13,0xcada
0b3ba6  movbz r14,0xcbc5
0b3baa  calls 0x0a36bc
0b3bae  movbz r8,RL4
0b3bb0  shl r8,#0x8
0b3bb2  mov 0xd194,r8
0b3bb6  jmpr cc_UC,0x0b3c20
0b3bb8  LAB_0b3bb8: movb RL1,0xc7d8
0b3bbc  cmpb RL1,#0x1
0b3bbe  jmpr cc_NE,0x0b3bca
0b3bc0  mov r8,0xd18e
0b3bc4  cmp r8,0xe4be
0b3bc8  jmpr cc_C,0x0b3c32
0b3bca  LAB_0b3bca: mov r12,0xd190
0b3bce  movbz r9,0xc7c9
0b3bd2  movbz r13,0xc7cb
0b3bd6  mul r9,r13
0b3bd8  mov r13,0xfe0e
0b3bdc  mov r14,#0x800
0b3be0  calls 0x0a4a12
0b3be4  mov r8,r4
0b3be6  movb RL1,0xc7d8
0b3bea  cmpb RL1,#0x1
0b3bec  jmpr cc_EQ,0x0b3bfa
0b3bee  mov r12,r8
0b3bf0  movbz r13,0x187
0b3bf4  calls 0x0a4970
0b3bf8  mov r8,r4
0b3bfa  LAB_0b3bfa: mov r9,0xd18e
0b3bfe  jmpr cc_NE,0x0b3c04
0b3c00  cmp r8,#0x0
0b3c02  jmpr cc_SLT,0x0b3c32
0b3c04  LAB_0b3c04: mov r9,0xd18e
0b3c08  cmp r9,#0x7fff
0b3c0c  jmpr cc_NE,0x0b3c12
0b3c0e  cmp r8,#0x0
0b3c10  jmpr cc_SGT,0x0b3c32
0b3c12  LAB_0b3c12: mov r12,0xd194
0b3c16  caseD_44: mov r13,r8
0b3c18  calls 0x0a42f4
0b3c1c  mov 0xd194,r4
0b3c20  LAB_0b3c20: mov r8,0xd194
0b3c24  cmp r8,#0x7fff
0b3c28  jmpr cc_ULE,0x0b3c32
0b3c2a  mov r9,#0x7fff
0b3c2e  mov 0xd194,r9
0b3c32  LAB_0b3c32: mov r8,0xd1a0
0b3c36  caseD_50: jmpr cc_NE,0x0b3c9e
0b3c38  mov r12,0xd190
0b3c3c  movbz r9,0xc7ca
0b3c40  movbz r13,0xc7cb
0b3c44  mul r9,r13
0b3c46  mov r13,0xfe0e
0b3c4a  mov r14,#0x80
0b3c4e  calls 0x0a4a12
0b3c52  mov r8,r4
0b3c54  jnb 0xfd3e.0x0,0x0b3c96
0b3c58  cmp r8,0xd196
0b3c5c  jmpr cc_SGE,0x0b3c7a
0b3c5e  mov r12,0xd196
0b3c62  movbz r13,0x1f2
0b3c66  shl r13,#0x5
0b3c68  calls 0x0a4e2a
0b3c6c  mov 0xd196,r4
0b3c70  cmp r8,0xd196
0b3c74  jmpa cc_SLT,0x0b3d26
0b3c78  jmpr cc_UC,0x0b3c94
0b3c7a  LAB_0b3c7a: mov r12,0xd196
0b3c7e  movbz r13,0x1f2
0b3c82  shl r13,#0x5
0b3c84  calls 0x0a4270
0b3c88  mov 0xd196,r4
0b3c8c  cmp r8,0xd196
0b3c90  jmpa cc_SGT,0x0b3d26
0b3c94  LAB_0b3c94: bclr 0xfd3e.0x0
0b3c96  LAB_0b3c96: mov 0xd196,r8
0b3c9a  jmpa cc_UC,0x0b3d26
0b3c9e  LAB_0b3c9e: bset 0xfd3e.0x0
0b3ca0  mov r8,0xd1a0
0b3ca4  cmp r8,#0x0
0b3ca6  jmpr cc_SLE,0x0b3cc6
0b3ca8  mov r12,r8
0b3caa  calls 0x0dfe46
0b3cae  mov r14,r4
0b3cb0  mov r12,#0x8ca2
0b3cb4  movbz r13,0xcada
0b3cb8  calls 0x0a37e4
0b3cbc  movbz r8,RL4
0b3cbe  shl r8,#0x7
0b3cc0  mov 0xd196,r8
0b3cc4  jmpr cc_UC,0x0b3ce6
0b3cc6  LAB_0b3cc6: mov r12,0xd1a0
0b3cca  calls 0x0dfe46
0b3cce  mov r14,r4
0b3cd0  mov r12,#0x8cae
0b3cd4  movbz r13,0xcada
0b3cd8  calls 0x0a37e4
0b3cdc  movbz r8,RL4
0b3cde  shl r8,#0x7
0b3ce0  neg r8
0b3ce2  mov 0xd196,r8
0b3ce6  LAB_0b3ce6: mov r12,0xd190
0b3cea  movbz r8,0xc7ca
0b3cee  movbz r9,0xc7cb
0b3cf2  mul r8,r9
0b3cf4  mov r13,0xfe0e
0b3cf8  mov r14,#0x80
0b3cfc  calls 0x0a4a12
0b3d00  mov r12,r4
0b3d02  movbz r13,0x18d
0b3d06  calls 0x0a4970
0b3d0a  mov r8,r4
0b3d0c  mov r12,0xd196
0b3d10  movbz r13,0xc7cb
0b3d14  shl r13,#0x2
0b3d16  calls 0x0a4950
0b3d1a  mov r12,r4
0b3d1c  mov r13,r8
0b3d1e  calls 0x0a4270
0b3d22  mov 0xd196,r4
0b3d26  LAB_0b3d26: mov r12,0xd196
0b3d2a  mov r13,#0xc000
0b3d2e  mov r14,#0x4000
0b3d32  calls 0x0a4756
0b3d36  mov 0xd196,r4
0b3d3a  cmp r4,#0x0
0b3d3c  jmpr cc_SLT,0x0b3d4e
0b3d3e  mov r12,0xd194
0b3d42  mov r13,r4
0b3d44  shl r13,#0x1
0b3d46  calls 0x0a42e6
0b3d4a  mov r9,r4
0b3d4c  jmpr cc_UC,0x0b3d72
0b3d4e  LAB_0b3d4e: mov r8,0xd196
0b3d52  cmp r8,#0x8000
0b3d56  jmpr cc_NE,0x0b3d60
0b3d58  mov r9,#0x8001
0b3d5c  mov 0xd196,r9
0b3d60  LAB_0b3d60: mov r12,0xd194
0b3d64  mov r13,0xd196
0b3d68  neg r13
0b3d6a  shl r13,#0x1
0b3d6c  calls 0x0a4eb2
0b3d70  mov r9,r4
0b3d72  LAB_0b3d72: cmp r9,#0x7fff
0b3d76  jmpr cc_ULE,0x0b3d7c
0b3d78  mov r9,#0x7fff
0b3d7c  LAB_0b3d7c: jnb 0xfd3c.0xf,0x0b3d84
0b3d80  bclr 0xfd3c.0xf
0b3d82  jmpr cc_UC,0x0b3db2
0b3d84  LAB_0b3d84: cmp r9,0xd18e
0b3d88  jmpr cc_ULE,0x0b3d9e
0b3d8a  mov r12,0xd18e
0b3d8e  mov r13,0x5c6
0b3d92  calls 0x0a42e6
0b3d96  mov r8,r4
0b3d98  cmp r8,r9
0b3d9a  jmpr cc_NC,0x0b3db2
0b3d9c  jmpr cc_UC,0x0b3db0
0b3d9e  LAB_0b3d9e: mov r12,0xd18e
0b3da2  mov r13,0x5c6
0b3da6  calls 0x0a4eb2
0b3daa  mov r8,r4
0b3dac  cmp r8,r9
0b3dae  jmpr cc_ULE,0x0b3db2
0b3db0  LAB_0b3db0: mov r9,r8
0b3db2  LAB_0b3db2: mov 0xd18e,r9
0b3db6  LAB_0b3db6: movb RL1,0xc7c7
0b3dba  jmpr cc_EQ,0x0b3e26
0b3dbc  mov r8,0xd192
0b3dc0  cmp r8,0xd18e
0b3dc4  jmpr cc_NC,0x0b3ddc
0b3dc6  mov r12,r8
0b3dc8  mov r13,0xd18e
0b3dcc  movbz r14,0x130
0b3dd0  shl r14,#0x8
0b3dd2  calls 0x0a438a
0b3dd6  mov 0xd192,r4
0b3dda  jmpr cc_UC,0x0b3df2
0b3ddc  LAB_0b3ddc: mov r12,0xd192
0b3de0  mov r13,0xd18e
0b3de4  movbz r14,0x12f
0b3de8  shl r14,#0x8
0b3dea  calls 0x0a438a
0b3dee  mov 0xd192,r4
0b3df2  LAB_0b3df2: movb RL1,0xcbba
0b3df6  cmpb RL1,#0x2
0b3df8  jmpr cc_NE,0x0b3e10
0b3dfa  mov r12,#0x8c96
0b3dfe  movbz r13,0xcada
0b3e02  mov r14,0xd192
0b3e06  calls 0x0a37e4
0b3e0a  movb 0xc7c8,RL4
0b3e0e  jmpr cc_UC,0x0b3e32
0b3e10  LAB_0b3e10: mov r12,#0x8c8a
0b3e14  movbz r13,0xcada
0b3e18  mov r14,0xd192
0b3e1c  calls 0x0a37e4
0b3e20  movb 0xc7c8,RL4
0b3e24  jmpr cc_UC,0x0b3e32
0b3e26  LAB_0b3e26: mov r8,0xe4be
0b3e2a  mov 0xd192,r8
0b3e2e  movb 0xc7c8,0xff1c
0b3e32  LAB_0b3e32: mov r8,[r0+]
0b3e34  mov r9,[r0+]
0b3e36  rets
*/
