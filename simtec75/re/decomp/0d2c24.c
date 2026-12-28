// tq_easytronic_creep @ 0d2c24  (1252 bytes)

/* every 20 ms (task 0x81): open-loop Easytronic creep torque 0xE622 = f(idle_target^2, temp, d396,
   input_rpm/idle_target) ramped by state 0xCBA7, plus shift pulse 0xE624 on C780==8/11; forced 0
   when FDC4.7==0 (manual) */

void tq_easytronic_creep(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  
  if ((v_eng_flags & 4) == 0) {
    bVar5 = 2;
  }
  else {
    bVar5 = 1;
  }
  if (((v_eng_flags & 4) == 0) && (((v_eng_flags & 4) != 0 || ((v_tq_interv_flags & 0x80) == 0))))
  goto LAB_0d30fe;
  if ((v_start_gear_flags & 0x80) == 0) {
    v_easytronic_creep_tq = 0;
  }
  else {
    if (((c_ezt_creep_tcu_en == '\0') || ((DAT_00fd2e & 0x80) != 0)) ||
       (v_vehicle_speed < c_ezt_creep_min_speed)) {
      sVar1 = lib_map2d_u16_x8y8(0xa548,v_gear_copy_b,v_vehicle_speed);
      v_ezt_input_rpm = sVar1 + -0x8000;
    }
    else {
      v_ezt_input_rpm = DAT_00d134;
    }
    if ((c_ezt_creep_temp_src == '\0') || ((DAT_00fd2e & 0x100) != 0)) {
      v_ezt_creep_temp = v_oil_temp;
    }
    else {
      v_ezt_creep_temp = v_can_tcu_temp;
    }
    lib_axis_set_a_u16(0x8bc,0x1d,v_idle_target);
    v_ezt_creep_idle_trim = lib_split1d_u16(0x2ccc,0x1e);
    uVar2 = lib_s16_max0(v_ezt_input_rpm);
    v_ezt_creep_slip_ratio = lib_div_shl8_sat_u8(uVar2,v_idle_target);
    lib_axis_set_a_u8(0x377,0x1d,v_ezt_creep_temp);
    uVar2 = lib_split1d_u16(0x2b50,0x1e);
    lib_axis_set_a_u8(0x36e,0x1d,v_ezt_creep_slip_ratio);
    uVar2 = lib_mul_u16_shr16n((ushort)((uint)v_idle_target * (uint)v_idle_target) >> 10 |
                               (short)((uint)v_idle_target * (uint)v_idle_target >> 0x10) << 6,uVar2
                               ,1);
    uVar2 = lib_mul_u16_shr15_sat(uVar2,v_ezt_creep_idle_trim);
    uVar2 = lib_mul_u16_shr8_sat(uVar2,0x1fe0);
    uVar2 = lib_sub_u16_s16_sat_s16(uVar2,v_idle_adapt_2_rpm);
    uVar3 = lib_split1d_u16(0x2cbc,0x1e);
    v_ezt_creep_tq_target = lib_mul_s16_u16_shr15_sat(uVar2,uVar3);
    if (((c_ezt_creep_tcu_en == '\0') || ((DAT_00fd2e & 0x80) != 0)) ||
       (((DAT_00fd30 & 0x10) != 0 || (v_vehicle_speed < c_ezt_creep_min_speed)))) {
      v_easytronic_shift_tq = 0;
      if (v_ezt_creep_state == '\0') {
        if ((v_start_gear_flags & 0x40) == 0) {
          v_easytronic_creep_tq = 0;
          sVar1 = v_easytronic_creep_tq;
        }
        else {
          if ((v_tq_interv_flags & 0x40) == 0) {
            lib_axis_set_a_u8(0x365,0x1d,v_ezt_creep_temp);
            uVar4 = lib_split1d_u8(0x37aa,0x1d);
            v_ezt_creep_on_delay = (char)((uVar4 & 0xff) >> (ushort)bVar5);
          }
          if (v_ezt_creep_on_delay != '\0') {
            v_ezt_creep_on_delay = v_ezt_creep_on_delay + -1;
          }
          sVar1 = v_easytronic_creep_tq;
          if (v_ezt_creep_on_delay == '\0') {
            v_ezt_creep_state = '\x01';
            if (v_ezt_creep_tq_target != 0) {
              lib_axis_set_a_u8(0x392,0x1d,v_can_tcu_temp);
              uVar4 = lib_split1d_u8(0x3b9e,0x1d);
              v_ezt_creep_ramp_step =
                   lib_div_s16_u16_rnd(v_ezt_creep_tq_target,(uVar4 & 0xff) >> (ushort)bVar5);
              goto LAB_0d3048;
            }
LAB_0d3056:
            v_ezt_creep_ramp_step = 1;
            sVar1 = v_easytronic_creep_tq;
          }
        }
      }
      else {
        sVar1 = v_easytronic_creep_tq;
        if (v_ezt_creep_state == '\x01') {
          if ((v_start_gear_flags & 0x40) == 0) {
LAB_0d300e:
            v_ezt_creep_state = '\x03';
            if (v_ezt_creep_tq_target == 0) goto LAB_0d3056;
            lib_axis_set_a_u8(0x389,0x1d,v_can_tcu_temp);
            uVar4 = lib_split1d_u8(0x3b96,0x1d);
            v_ezt_creep_ramp_step =
                 lib_div_s16_u16_rnd(v_ezt_creep_tq_target,(uVar4 & 0xff) >> (ushort)bVar5);
LAB_0d3048:
            sVar1 = v_easytronic_creep_tq;
            if (v_ezt_creep_ramp_step < 2) {
              v_ezt_creep_ramp_step = 1;
            }
          }
          else if (v_easytronic_creep_tq < v_ezt_creep_tq_target) {
            sVar1 = lib_add_sat_s16(v_easytronic_creep_tq,v_ezt_creep_ramp_step);
            if (v_ezt_creep_tq_target <= sVar1) {
              sVar1 = v_ezt_creep_tq_target;
            }
          }
          else {
            v_ezt_creep_state = '\x02';
          }
        }
        else if (v_ezt_creep_state == '\x02') {
          sVar1 = v_ezt_creep_tq_target;
          if ((v_start_gear_flags & 0x40) == 0) goto LAB_0d300e;
        }
        else if (v_ezt_creep_state == '\x03') {
          if ((v_easytronic_creep_tq == 0) && ((v_start_gear_flags & 0x40) == 0)) {
            v_ezt_creep_state = '\0';
          }
          else if (((v_start_gear_flags & 0x40) == 0) || ((v_tq_interv_flags & 0x40) != 0)) {
            if (v_easytronic_creep_tq - v_ezt_creep_ramp_step < 0) {
              sVar1 = 0;
            }
            else {
              sVar1 = v_easytronic_creep_tq - v_ezt_creep_ramp_step;
            }
          }
          else {
            v_ezt_creep_state = '\x01';
          }
        }
        else {
          v_ezt_creep_state = '\0';
          v_easytronic_creep_tq = 0;
          v_ezt_creep_on_delay = '\0';
          sVar1 = v_easytronic_creep_tq;
        }
      }
    }
    else {
      if ((DAT_00c780 != v_ezt_tcu_state_prev) && ((DAT_00c780 == '\v' || (DAT_00c780 == '\b')))) {
        lib_axis_set_a_u8(0x39b,0x1d,v_ezt_creep_temp);
        if (DAT_00c780 == '\v') {
          v_ezt_shift_delay_cnt = lib_split1d_u8(0x37b2,0x1d);
          v_ezt_shift_hold_cnt = lib_split1d_u8(0x37c2,0x1d);
          v_ezt_shift_rampup_cnt = lib_split1d_u8(0x3b92,0x1d);
          sVar1 = lib_split1d_u16(0x1c72,0x1f);
          v_ezt_shift_tq_amp = sVar1 + -0x8000;
        }
        if (DAT_00c780 == '\b') {
          v_ezt_shift_delay_cnt = lib_split1d_u8(0x37b6,0x1d);
          v_ezt_shift_hold_cnt = lib_split1d_u8(0x37c6,0x1d);
          v_ezt_shift_rampup_cnt = lib_split1d_u8(0x3ba6,0x1d);
          sVar1 = lib_split1d_u16(0x1c7a,0x1f);
          v_ezt_shift_tq_amp = sVar1 + -0x8000;
        }
        if ((byte)(bVar5 * '\x02') < v_ezt_shift_rampup_cnt) {
          v_ezt_shift_tq_step =
               lib_muldiv_u16_s16_u16_rnd_sat(v_ezt_shift_tq_amp,v_ezt_shift_rampup_cnt);
        }
        else {
          v_ezt_shift_tq_step = v_ezt_shift_tq_amp;
        }
        v_easytronic_shift_tq = 0;
        v_ezt_shift_rampdn_cnt = v_ezt_shift_rampup_cnt;
      }
      if (v_ezt_shift_delay_cnt == '\0') {
        if (v_ezt_shift_rampup_cnt == 0) {
          if (v_ezt_shift_hold_cnt == '\0') {
            if (v_ezt_shift_rampdn_cnt == 0) {
              v_easytronic_shift_tq = 0;
            }
            else {
              v_ezt_shift_rampdn_cnt = lib_sub_sat_u8(v_ezt_shift_rampdn_cnt,(ushort)bVar5 << 1);
              v_easytronic_shift_tq = lib_sub_sat_s16(v_easytronic_shift_tq,v_ezt_shift_tq_step);
            }
          }
          else {
            v_ezt_shift_hold_cnt = lib_sub_sat_u8(v_ezt_shift_hold_cnt,(ushort)bVar5 << 1);
            v_easytronic_shift_tq = v_ezt_shift_tq_amp;
          }
        }
        else {
          v_ezt_shift_rampup_cnt = lib_sub_sat_u8(v_ezt_shift_rampup_cnt,(ushort)bVar5 << 1);
          v_easytronic_shift_tq = lib_add_sat_s16(v_ezt_shift_tq_step,v_easytronic_shift_tq);
        }
      }
      else {
        v_ezt_shift_delay_cnt = lib_sub_sat_u8(v_ezt_shift_delay_cnt,(ushort)bVar5 << 1);
      }
      sVar1 = lib_add_sat_s16(v_ezt_creep_tq_target,v_easytronic_shift_tq);
    }
    v_easytronic_creep_tq = sVar1;
    v_ezt_tcu_state_prev = DAT_00c780;
    if (((v_tq_interv_flags & 0x40) == 0) || ((v_start_gear_flags & 0x40) == 0)) {
      lib_axis_set_a_u8(0x380,0x1d,v_ezt_creep_temp);
      uVar4 = lib_split1d_u8(0x37ba,0x1d);
      v_ezt_creep_flag_tmr = (char)((uVar4 & 0xff) >> (ushort)bVar5);
      v_tq_interv_flags = v_tq_interv_flags & 0xffbf | v_start_gear_flags & 0x40;
    }
    if ((v_tq_interv_flags & 0x40) != 0) {
      if (v_ezt_creep_flag_tmr == '\0') {
        v_tq_interv_flags = v_tq_interv_flags | 0x20;
      }
      else {
        v_ezt_creep_flag_tmr = v_ezt_creep_flag_tmr + -1;
      }
      goto LAB_0d30fe;
    }
  }
  v_tq_interv_flags = v_tq_interv_flags & 0xffdf;
LAB_0d30fe:
  v_tq_interv_flags = v_tq_interv_flags & 0xff7f | ((v_tq_interv_flags & 0x80) >> 7 ^ 1) << 7;
  return;
}


/* ---- disassembly ----
0d2c24  mov [-r0],r8
0d2c26  mov [-r0],r6
0d2c28  jnb 0xfdbe.0x2,0x0d2c30
0d2c2c  movb RL6,#0x1
0d2c2e  jmpr cc_UC,0x0d2c32
0d2c30  LAB_0d2c30: movb RL6,#0x2
0d2c32  LAB_0d2c32: jb 0xfdbe.0x2,0x0d2c46
0d2c36  jnb 0xfdbe.0x2,0x0d2c3e
0d2c3a  jmpa cc_UC,0x0d30fe
0d2c3e  LAB_0d2c3e: jb 0xfd72.0x7,0x0d2c46
0d2c42  jmpa cc_UC,0x0d30fe
0d2c46  LAB_0d2c46: jb 0xfdc4.0x7,0x0d2c4e
0d2c4a  jmpa cc_UC,0x0d30f8
0d2c4e  LAB_0d2c4e: movb RL1,0x4b3
0d2c52  jmpr cc_EQ,0x0d2c6c
0d2c54  jb 0xfd2e.0x7,0x0d2c6c
0d2c58  movb RL2,0xcbc6
0d2c5c  cmpb RL2,0x452
0d2c60  jmpr cc_C,0x0d2c6c
0d2c62  mov r8,0xd134
0d2c66  mov 0xe628,r8
0d2c6a  jmpr cc_UC,0x0d2c84
0d2c6c  LAB_0d2c6c: mov r12,#0xa548
0d2c70  movbz r13,0xcbc3
0d2c74  movbz r14,0xcbc6
0d2c78  calls 0x0a3b5c
0d2c7c  add r4,#0x8000
0d2c80  mov 0xe628,r4
0d2c84  LAB_0d2c84: movb RL1,0x4c7
0d2c88  jmpr cc_EQ,0x0d2c98
0d2c8a  jb 0xfd2e.0x8,0x0d2c98
0d2c8e  movb RL2,0xc77d
0d2c92  movb 0xcbb0,RL2
0d2c96  jmpr cc_UC,0x0d2ca0
0d2c98  LAB_0d2c98: movb RL1,0xcb19
0d2c9c  movb 0xcbb0,RL1
0d2ca0  LAB_0d2ca0: mov r12,#0x8bc
0d2ca4  mov r13,#0x1d
0d2ca8  mov r14,0xe16a
0d2cac  calls 0x0a30b6
0d2cb0  mov r12,#0x2ccc
0d2cb4  mov r13,#0x1e
0d2cb8  calls 0x0a31a0
0d2cbc  mov 0xe626,r4
0d2cc0  mov r12,0xe628
0d2cc4  calls 0x0a4ca2
0d2cc8  mov r12,r4
0d2cca  mov r13,0xe16a
0d2cce  calls 0x0a44e6
0d2cd2  movb 0xcbaa,RL4
0d2cd6  mov r12,#0x377
0d2cda  mov r13,#0x1d
0d2cde  movbz r14,0xcbb0
0d2ce2  calls 0x0a3002
0d2ce6  mov r12,#0x2b50
0d2cea  mov r13,#0x1e
0d2cee  calls 0x0a31a0
0d2cf2  mov r8,r4
0d2cf4  mov r12,#0x36e
0d2cf8  mov r13,#0x1d
0d2cfc  movbz r14,0xcbaa
0d2d00  calls 0x0a3002
0d2d04  mov r12,0xe16a
0d2d08  mov r14,0xe16a
0d2d0c  mulu r12,r14
0d2d0e  mov r13,0xfe0c
0d2d12  mov r12,0xfe0e
0d2d16  mov r15,r13
0d2d18  shr r12,#0xa
0d2d1a  shr r13,#0xa
0d2d1c  shl r15,#0x6
0d2d1e  or r12,r15
0d2d20  mov r13,r8
0d2d22  mov r14,#0x1
0d2d24  calls 0x0a4b48
0d2d28  mov r8,r4
0d2d2a  mov r12,r8
0d2d2c  mov r13,0xe626
0d2d30  calls 0x0a4b7c
0d2d34  mov r8,r4
0d2d36  mov r12,r8
0d2d38  mov r13,#0x1fe0
0d2d3c  calls 0x0a4b02
0d2d40  mov r12,r4
0d2d42  mov r13,0xd396
0d2d46  calls 0x0a4e4a
0d2d4a  mov r8,r4
0d2d4c  mov r12,#0x2cbc
0d2d50  mov r13,#0x1e
0d2d54  calls 0x0a31a0
0d2d58  mov r13,r4
0d2d5a  mov r12,r8
0d2d5c  calls 0x0a4a5a
0d2d60  mov r8,r4
0d2d62  mov 0xe62c,r8
0d2d66  movb RL1,0x4b3
0d2d6a  jmpa cc_EQ,0x0d2f1a
0d2d6e  jnb 0xfd2e.0x7,0x0d2d76
0d2d72  jmpa cc_UC,0x0d2f1a
0d2d76  LAB_0d2d76: jnb 0xfd30.0x4,0x0d2d7e
0d2d7a  jmpa cc_UC,0x0d2f1a
0d2d7e  LAB_0d2d7e: movb RL2,0xcbc6
0d2d82  cmpb RL2,0x452
0d2d86  jmpa cc_C,0x0d2f1a
0d2d8a  movb RL3,0xc780
0d2d8e  cmpb RL3,0xcbab
0d2d92  jmpa cc_EQ,0x0d2e82
0d2d96  cmpb RL3,#0xb
0d2d9a  jmpr cc_EQ,0x0d2da4
0d2d9c  cmpb RL3,#0x8
0d2da0  jmpa cc_NE,0x0d2e82
0d2da4  LAB_0d2da4: mov r12,#0x39b
0d2da8  mov r13,#0x1d
0d2dac  movbz r14,0xcbb0
0d2db0  calls 0x0a3002
0d2db4  movb RL1,0xc780
0d2db8  cmpb RL1,#0xb
0d2dbc  jmpr cc_NE,0x0d2e02
0d2dbe  mov r12,#0x37b2
0d2dc2  mov r13,#0x1d
0d2dc6  calls 0x0a3168
0d2dca  movb 0xcbac,RL4
0d2dce  mov r12,#0x37c2
0d2dd2  mov r13,#0x1d
0d2dd6  calls 0x0a3168
0d2dda  movb 0xcbaf,RL4
0d2dde  mov r12,#0x3b92
0d2de2  mov r13,#0x1d
0d2de6  calls 0x0a3168
0d2dea  movb 0xcbad,RL4
0d2dee  mov r12,#0x1c72
0d2df2  mov r13,#0x1f
0d2df6  calls 0x0a31a0
0d2dfa  sub r4,#0x8000
0d2dfe  mov 0xe62e,r4
0d2e02  LAB_0d2e02: movb RL1,0xc780
0d2e06  cmpb RL1,#0x8
0d2e0a  jmpr cc_NE,0x0d2e50
0d2e0c  mov r12,#0x37b6
0d2e10  mov r13,#0x1d
0d2e14  calls 0x0a3168
0d2e18  movb 0xcbac,RL4
0d2e1c  mov r12,#0x37c6
0d2e20  mov r13,#0x1d
0d2e24  calls 0x0a3168
0d2e28  movb 0xcbaf,RL4
0d2e2c  mov r12,#0x3ba6
0d2e30  mov r13,#0x1d
0d2e34  calls 0x0a3168
0d2e38  movb 0xcbad,RL4
0d2e3c  mov r12,#0x1c7a
0d2e40  mov r13,#0x1f
0d2e44  calls 0x0a31a0
0d2e48  sub r4,#0x8000
0d2e4c  mov 0xe62e,r4
0d2e50  LAB_0d2e50: movbz r12,RL6
0d2e52  shl r12,#0x1
0d2e54  movbz r8,0xcbad
0d2e58  cmp r12,r8
0d2e5a  jmpr cc_SGE,0x0d2e6e
0d2e5c  mov r13,0xe62e
0d2e60  movbz r14,0xcbad
0d2e64  calls 0x0a45be
0d2e68  mov 0xe630,r4
0d2e6c  jmpr cc_UC,0x0d2e76
0d2e6e  LAB_0d2e6e: mov r8,0xe62e
0d2e72  mov 0xe630,r8
0d2e76  LAB_0d2e76: mov 0xe624,0xff1c
0d2e7a  movb RL1,0xcbad
0d2e7e  movb 0xcbae,RL1
0d2e82  LAB_0d2e82: movb RL1,0xcbac
0d2e86  jmpr cc_EQ,0x0d2e98
0d2e88  movbz r12,RL1
0d2e8a  movbz r13,RL6
0d2e8c  shl r13,#0x1
0d2e8e  calls 0x0a4e94
0d2e92  movb 0xcbac,RL4
0d2e96  jmpr cc_UC,0x0d2f06
0d2e98  LAB_0d2e98: movb RL1,0xcbad
0d2e9c  jmpr cc_EQ,0x0d2ebe
0d2e9e  movbz r12,RL1
0d2ea0  movbz r13,RL6
0d2ea2  shl r13,#0x1
0d2ea4  calls 0x0a4e94
0d2ea8  movb 0xcbad,RL4
0d2eac  mov r12,0xe630
0d2eb0  mov r13,0xe624
0d2eb4  calls 0x0a4270
0d2eb8  mov 0xe624,r4
0d2ebc  jmpr cc_UC,0x0d2f06
0d2ebe  LAB_0d2ebe: movb RL1,0xcbaf
0d2ec2  jmpr cc_EQ,0x0d2edc
0d2ec4  movbz r12,RL1
0d2ec6  movbz r13,RL6
0d2ec8  shl r13,#0x1
0d2eca  calls 0x0a4e94
0d2ece  movb 0xcbaf,RL4
0d2ed2  mov r8,0xe62e
0d2ed6  mov 0xe624,r8
0d2eda  jmpr cc_UC,0x0d2f06
0d2edc  LAB_0d2edc: movb RL1,0xcbae
0d2ee0  jmpr cc_EQ,0x0d2f02
0d2ee2  movbz r12,RL1
0d2ee4  movbz r13,RL6
0d2ee6  shl r13,#0x1
0d2ee8  calls 0x0a4e94
0d2eec  movb 0xcbae,RL4
0d2ef0  mov r12,0xe624
0d2ef4  mov r13,0xe630
0d2ef8  calls 0x0a4e2a
0d2efc  mov 0xe624,r4
0d2f00  jmpr cc_UC,0x0d2f06
0d2f02  LAB_0d2f02: mov 0xe624,0xff1c
0d2f06  LAB_0d2f06: mov r12,0xe62c
0d2f0a  mov r13,0xe624
0d2f0e  calls 0x0a4270
0d2f12  mov 0xe622,r4
0d2f16  jmpa cc_UC,0x0d30a8
0d2f1a  LAB_0d2f1a: mov 0xe624,0xff1c
0d2f1e  movb RL1,0xcba7
0d2f22  jmpr cc_EQ,0x0d2f3a
0d2f24  cmpb RL1,#0x1
0d2f26  jmpa cc_EQ,0x0d2fc4
0d2f2a  cmpb RL1,#0x2
0d2f2c  jmpa cc_EQ,0x0d2ffe
0d2f30  cmpb RL1,#0x3
0d2f32  jmpa cc_EQ,0x0d305e
0d2f36  jmpa cc_UC,0x0d309c
0d2f3a  LAB_0d2f3a: jnb 0xfdc4.0x6,0x0d2fbc
0d2f3e  jb 0xfd72.0x6,0x0d2f68
0d2f42  mov r12,#0x365
0d2f46  mov r13,#0x1d
0d2f4a  movbz r14,0xcbb0
0d2f4e  calls 0x0a3002
0d2f52  mov r12,#0x37aa
0d2f56  mov r13,#0x1d
0d2f5a  calls 0x0a3168
0d2f5e  movbz r4,RL4
0d2f60  movbz r8,RL6
0d2f62  shr r4,r8
0d2f64  movb 0xcba9,RL4
0d2f68  LAB_0d2f68: movb RL1,0xcba9
0d2f6c  cmpb RL1,#0x0
0d2f6e  jmpr cc_ULE,0x0d2f74
0d2f70  addb 0xcba9,0xff1e
0d2f74  LAB_0d2f74: movb RL1,0xcba9
0d2f78  jmpa cc_NE,0x0d30a8
0d2f7c  movb RL2,#0x1
0d2f7e  movb 0xcba7,RL2
0d2f82  mov r8,0xe62c
0d2f86  jmpa cc_EQ,0x0d3056
0d2f8a  mov r12,#0x392
0d2f8e  mov r13,#0x1d
0d2f92  movbz r14,0xc77d
0d2f96  calls 0x0a3002
0d2f9a  mov r12,#0x3b9e
0d2f9e  mov r13,#0x1d
0d2fa2  calls 0x0a3168
0d2fa6  movbz r4,RL4
0d2fa8  movbz r12,RL6
0d2faa  shr r4,r12
0d2fac  mov r13,r4
0d2fae  mov r12,0xe62c
0d2fb2  calls 0x0a449e
0d2fb6  mov r8,r4
0d2fb8  jmpa cc_UC,0x0d3048
0d2fbc  LAB_0d2fbc: mov 0xe622,0xff1c
0d2fc0  jmpa cc_UC,0x0d30a8
0d2fc4  LAB_0d2fc4: jnb 0xfdc4.0x6,0x0d300e
0d2fc8  mov r8,0xe622
0d2fcc  cmp r8,0xe62c
0d2fd0  jmpr cc_SLT,0x0d2fdc
0d2fd2  movb RL1,#0x2
0d2fd4  movb 0xcba7,RL1
0d2fd8  jmpa cc_UC,0x0d30a8
0d2fdc  LAB_0d2fdc: mov r12,0xe622
0d2fe0  mov r13,0xe62a
0d2fe4  calls 0x0a4270
0d2fe8  mov r8,r4
0d2fea  cmp r8,0xe62c
0d2fee  jmpr cc_SGE,0x0d2ff2
0d2ff0  jmpr cc_UC,0x0d2ff6
0d2ff2  LAB_0d2ff2: mov r8,0xe62c
0d2ff6  LAB_0d2ff6: mov 0xe622,r8
0d2ffa  jmpa cc_UC,0x0d30a8
0d2ffe  LAB_0d2ffe: jnb 0xfdc4.0x6,0x0d300e
0d3002  mov r8,0xe62c
0d3006  mov 0xe622,r8
0d300a  jmpa cc_UC,0x0d30a8
0d300e  LAB_0d300e: movb RL1,#0x3
0d3010  movb 0xcba7,RL1
0d3014  mov r8,0xe62c
0d3018  jmpr cc_EQ,0x0d3056
0d301a  mov r12,#0x389
0d301e  mov r13,#0x1d
0d3022  movbz r14,0xc77d
0d3026  calls 0x0a3002
0d302a  mov r12,#0x3b96
0d302e  mov r13,#0x1d
0d3032  calls 0x0a3168
0d3036  movbz r4,RL4
0d3038  movbz r12,RL6
0d303a  shr r4,r12
0d303c  mov r13,r4
0d303e  mov r12,0xe62c
0d3042  calls 0x0a449e
0d3046  mov r8,r4
0d3048  LAB_0d3048: cmp r8,#0x1
0d304a  jmpr cc_SLE,0x0d304e
0d304c  jmpr cc_UC,0x0d3050
0d304e  LAB_0d304e: mov r8,#0x1
0d3050  LAB_0d3050: mov 0xe62a,r8
0d3054  jmpr cc_UC,0x0d30a8
0d3056  LAB_0d3056: mov r8,#0x1
0d3058  mov 0xe62a,r8
0d305c  jmpr cc_UC,0x0d30a8
0d305e  LAB_0d305e: mov r8,0xe622
0d3062  jmpr cc_NE,0x0d306e
0d3064  jb 0xfdc4.0x6,0x0d306e
0d3068  movb 0xcba7,0xff1c
0d306c  jmpr cc_UC,0x0d30a8
0d306e  LAB_0d306e: jnb 0xfdc4.0x6,0x0d307e
0d3072  jb 0xfd72.0x6,0x0d307e
0d3076  movb RL1,#0x1
0d3078  movb 0xcba7,RL1
0d307c  jmpr cc_UC,0x0d30a8
0d307e  LAB_0d307e: mov r8,0xe622
0d3082  sub r8,0xe62a
0d3086  cmp r8,#0x0
0d3088  jmpr cc_SGE,0x0d308e
0d308a  mov r8,#0x0
0d308c  jmpr cc_UC,0x0d3096
0d308e  LAB_0d308e: mov r8,0xe622
0d3092  sub r8,0xe62a
0d3096  LAB_0d3096: mov 0xe622,r8
0d309a  jmpr cc_UC,0x0d30a8
0d309c  LAB_0d309c: movb 0xcba7,0xff1c
0d30a0  mov 0xe622,0xff1c
0d30a4  movb 0xcba9,0xff1c
0d30a8  LAB_0d30a8: movb RL1,0xc780
0d30ac  movb 0xcbab,RL1
0d30b0  jnb 0xfd72.0x6,0x0d30b8
0d30b4  jb 0xfdc4.0x6,0x0d30e2
0d30b8  LAB_0d30b8: mov r12,#0x380
0d30bc  mov r13,#0x1d
0d30c0  movbz r14,0xcbb0
0d30c4  calls 0x0a3002
0d30c8  mov r12,#0x37ba
0d30cc  mov r13,#0x1d
0d30d0  calls 0x0a3168
0d30d4  movbz r4,RL4
0d30d6  movbz r8,RL6
0d30d8  shr r4,r8
0d30da  movb 0xcba8,RL4
0d30de  bmov 0xfd72.0x6,0xfdc4.0x6
0d30e2  LAB_0d30e2: jnb 0xfd72.0x6,0x0d30fc
0d30e6  movb RL6,0xcba8
0d30ea  cmpb RL6,#0x0
0d30ec  jmpr cc_ULE,0x0d30f4
0d30ee  addb 0xcba8,0xff1e
0d30f2  jmpr cc_UC,0x0d30fe
0d30f4  LAB_0d30f4: bset 0xfd72.0x5
0d30f6  jmpr cc_UC,0x0d30fe
0d30f8  LAB_0d30f8: mov 0xe622,0xff1c
0d30fc  LAB_0d30fc: bclr 0xfd72.0x5
0d30fe  LAB_0d30fe: bxor 0xfd72.0x7,0xfd1e.0x0
0d3102  mov r6,[r0+]
0d3104  mov r8,[r0+]
0d3106  rets
*/
