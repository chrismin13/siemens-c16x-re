// cru_state_machine @ 0b3ed2  (596 bytes)

/* WARNING: Removing unreachable block (ram,0x0b40f8) */
/* 100 ms state machine 0xC7D8 (0 off, 1 hold, 2 tap+, 3 tap-, 4 set, 5 accel, 6 resume, 7 decel)
   via table 0x90D16; computes vset_max 0xD1AA = min(0x708AE, (0xC8B6-0x7043F)*128); cmd 1/2
   immediately clears FD3C.14 and sets state 0; tracks 0xC7D9 time in state */

void cru_state_machine(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  
  uVar2 = lib_sub_sat_u8(v_vmax_kmh,c_cru_vset_max_margin);
  cVar1 = v_cru_state;
  uVar2 = (uVar2 & 0xff) * 0x80;
  v_cru_vset_max = c_cru_vset_max;
  if (uVar2 <= c_cru_vset_max) {
    v_cru_vset_max = uVar2;
  }
  if ((v_cru_cmd == '\x01') || (v_cru_cmd == '\x02')) {
    if (((v_cru_state == '\x05') || (v_cru_state == '\a')) &&
       (v_cru_flags2 = v_cru_flags2 & 0xf3ff, v_cru_vtarget = v_cru_vset_max,
       v_veh_speed_f <= v_cru_vset_max)) {
      if (v_veh_speed_f < c_cru_vset_min) {
        v_cru_vtarget = c_cru_vset_min;
      }
      else {
        v_cru_vtarget = v_veh_speed_f;
      }
    }
    if (((v_cru_flags & 0x40) != 0) || ((v_cru_status == '\x02' && (v_cru_state == '\a')))) {
      v_cru_vtarget = 0;
      v_cru_flags = v_cru_flags & 0xffbf;
    }
    v_cru_vref = 0;
    v_cru_state = '\0';
    v_cru_flags = v_cru_flags & 0xbfff;
    v_cru_tap_count = 0;
    goto switchD_0b3f8a_default;
  }
  switch(v_cru_state) {
  case '\0':
    if (v_cru_cmd == '\a') {
      cru_command_apply();
    }
    else {
      if (v_cru_cmd != '\x05') goto switchD_0b3f8a_default;
      v_cru_vref = v_veh_speed_f;
      v_cru_state = '\x06';
    }
    v_cru_flags = v_cru_flags | 0x4000;
    v_cru_ratio_engaged = v_cru_rpm_speed_ratio;
    goto switchD_0b3f8a_default;
  case '\x01':
    break;
  case '\x02':
  case '\x03':
    if (v_cru_status == '\x02') {
      v_cru_vref = v_cru_vset_max;
      if (v_veh_speed_f <= v_cru_vset_max) {
        if (v_veh_speed_f < c_cru_vset_min) {
          v_cru_vref = c_cru_vset_min;
        }
        else {
          v_cru_vref = v_veh_speed_f;
        }
      }
      v_cru_vtarget = v_cru_vref;
    }
    break;
  case '\x04':
    if (v_cru_cmd == '\a') goto switchD_0b3f8a_default;
    break;
  case '\x05':
    if (v_cru_cmd == '\x06') goto switchD_0b3f8a_default;
    if ((v_cru_flags2 & 0x400) != 0) {
      v_cru_flags2 = v_cru_flags2 & 0xfbff;
LAB_0b4040:
      if (v_veh_speed_f < c_cru_vset_min) {
        v_cru_vref = c_cru_vset_min;
      }
      else {
        v_cru_vref = v_cru_vset_max;
        if (v_veh_speed_f <= v_cru_vset_max) {
          v_cru_vref = v_veh_speed_f;
        }
      }
      sVar3 = lib_map1d_u16_x16(0x8d0e,v_veh_accel + -0x8000);
      v_cru_vtarget = lib_add_u16_s16_sat_u16(v_cru_vref,sVar3 + -0x8000);
      if (v_cru_vtarget < c_cru_vset_min) {
        v_cru_vtarget = c_cru_vset_min;
      }
      else if (v_cru_vset_max < v_cru_vtarget) {
        v_cru_vtarget = v_cru_vset_max;
      }
    }
    break;
  case '\x06':
    if (v_cru_status == '\x02') {
      if (v_veh_speed_f < c_cru_vset_min) {
        v_cru_vref = c_cru_vset_min;
      }
      else {
        v_cru_vref = v_cru_vset_max;
        if (v_veh_speed_f <= v_cru_vset_max) {
          v_cru_vref = v_veh_speed_f;
        }
      }
      v_cru_vtarget = v_cru_vref;
    }
    if (v_cru_cmd == '\x05') goto switchD_0b3f8a_default;
    break;
  case '\a':
    if (v_cru_cmd == '\b') goto switchD_0b3f8a_default;
    if ((v_cru_flags2 & 0x800) != 0) {
      v_cru_flags2 = v_cru_flags2 & 0xf7ff;
      goto LAB_0b4040;
    }
    break;
  default:
    goto switchD_0b3f8a_default;
  }
  cru_command_apply();
switchD_0b3f8a_default:
  if (cVar1 == v_cru_state) {
    if (v_cru_state_time != -1) {
      v_cru_state_time = v_cru_state_time + '\x01';
    }
  }
  else {
    v_cru_state_time = '\0';
  }
  return;
}


/* ---- disassembly ----
0b3ed2  mov [-r0],r6
0b3ed4  movbz r12,0xc8b6
0b3ed8  movbz r13,0x43f
0b3edc  calls 0x0a4e94
0b3ee0  movbz r6,RL4
0b3ee2  shl r6,#0x7
0b3ee4  mov r12,r6
0b3ee6  cmp r12,0x8ae
0b3eea  jmpr cc_ULE,0x0b3ef2
0b3eec  mov r6,0x8ae
0b3ef0  jmpr cc_UC,0x0b3ef4
0b3ef2  LAB_0b3ef2: mov r6,r12
0b3ef4  LAB_0b3ef4: mov 0xd1aa,r6
0b3ef8  movb RL6,0xc7d8
0b3efc  movb RL1,0xc7bd
0b3f00  cmpb RL1,#0x1
0b3f02  jmpr cc_EQ,0x0b3f0a
0b3f04  cmpb RL1,#0x2
0b3f06  jmpa cc_NE,0x0b3f76
0b3f0a  LAB_0b3f0a: movb RL1,0xc7d8
0b3f0e  cmpb RL1,#0x5
0b3f10  jmpr cc_EQ,0x0b3f16
0b3f12  cmpb RL1,#0x7
0b3f14  jmpr cc_NE,0x0b3f4a
0b3f16  LAB_0b3f16: bclr 0xfd3e.0xa
0b3f18  bclr 0xfd3e.0xb
0b3f1a  mov r12,0xd1ac
0b3f1e  cmp r12,0xd1aa
0b3f22  jmpr cc_ULE,0x0b3f2e
0b3f24  mov r13,0xd1aa
0b3f28  mov 0xd19c,r13
0b3f2c  jmpr cc_UC,0x0b3f4a
0b3f2e  LAB_0b3f2e: mov r12,0xd1ac
0b3f32  cmp r12,0x8b0
0b3f36  jmpr cc_NC,0x0b3f42
0b3f38  mov r13,0x8b0
0b3f3c  mov 0xd19c,r13
0b3f40  jmpr cc_UC,0x0b3f4a
0b3f42  LAB_0b3f42: mov r12,0xd1ac
0b3f46  mov 0xd19c,r12
0b3f4a  LAB_0b3f4a: jb 0xfd3c.0x6,0x0b3f5e
0b3f4e  movb RL1,0xcb7f
0b3f52  cmpb RL1,#0x2
0b3f54  jmpr cc_NE,0x0b3f64
0b3f56  movb RL2,0xc7d8
0b3f5a  cmpb RL2,#0x7
0b3f5c  jmpr cc_NE,0x0b3f64
0b3f5e  LAB_0b3f5e: mov 0xd19c,0xff1c
0b3f62  bclr 0xfd3c.0x6
0b3f64  LAB_0b3f64: mov 0xd19a,0xff1c
0b3f68  movb 0xc7d8,0xff1c
0b3f6c  bclr 0xfd3c.0xe
0b3f6e  movb 0xc7de,0xff1c
0b3f72  jmpa cc_UC,0x0b4108
0b3f76  LAB_0b3f76: movb RL1,0xc7d8
0b3f7a  cmpb RL1,#0x7
0b3f7c  jmpa cc_UGT,0x0b4108
0b3f80  movbz r12,RL1
0b3f82  shl r12,#0x1
0b3f84  add r12,#0x8d16
0b3f88  mov r12,[r12]
0b3f8a  switchD: jmpi cc_UC,[r12]
0b3f8c  caseD_0: movb RL1,0xc7bd
0b3f90  cmpb RL1,#0x7
0b3f92  jmpr cc_EQ,0x0b3faa
0b3f94  cmpb RL1,#0x5
0b3f96  jmpa cc_NE,0x0b4108
0b3f9a  mov r12,0xd1ac
0b3f9e  mov 0xd19a,r12
0b3fa2  movb RL1,#0x6
0b3fa4  movb 0xc7d8,RL1
0b3fa8  jmpr cc_UC,0x0b3fae
0b3faa  LAB_0b3faa: calls 0x0b440e
0b3fae  LAB_0b3fae: bset 0xfd3c.0xe
0b3fb0  mov r12,0xd184
0b3fb4  mov 0xd19e,r12
0b3fb8  jmpa cc_UC,0x0b4108
0b3fbc  caseD_4: movb RL1,0xc7bd
0b3fc0  cmpb RL1,#0x7
0b3fc2  jmpa cc_EQ,0x0b4108
0b3fc6  jmpa cc_UC,0x0b4104
0b3fca  caseD_6: movb RL1,0xcb7f
0b3fce  cmpb RL1,#0x2
0b3fd0  jmpr cc_NE,0x0b400a
0b3fd2  mov r12,0xd1ac
0b3fd6  cmp r12,0x8b0
0b3fda  jmpr cc_NC,0x0b3fe6
0b3fdc  mov r13,0x8b0
0b3fe0  mov 0xd19a,r13
0b3fe4  jmpr cc_UC,0x0b4002
0b3fe6  LAB_0b3fe6: mov r12,0xd1ac
0b3fea  cmp r12,0xd1aa
0b3fee  jmpr cc_ULE,0x0b3ffa
0b3ff0  mov r13,0xd1aa
0b3ff4  mov 0xd19a,r13
0b3ff8  jmpr cc_UC,0x0b4002
0b3ffa  LAB_0b3ffa: mov r12,0xd1ac
0b3ffe  mov 0xd19a,r12
0b4002  LAB_0b4002: mov r12,0xd19a
0b4006  mov 0xd19c,r12
0b400a  LAB_0b400a: movb RL1,0xc7bd
0b400e  cmpb RL1,#0x5
0b4010  jmpa cc_EQ,0x0b4108
0b4014  jmpa cc_UC,0x0b4104
0b4018  caseD_5: movb RL1,0xc7bd
0b401c  cmpb RL1,#0x6
0b401e  jmpa cc_EQ,0x0b4108
0b4022  jb 0xfd3e.0xa,0x0b402a
0b4026  jmpa cc_UC,0x0b4104
0b402a  LAB_0b402a: bclr 0xfd3e.0xa
0b402c  jmpr cc_UC,0x0b4040
0b402e  caseD_7: movb RL1,0xc7bd
0b4032  cmpb RL1,#0x8
0b4036  jmpa cc_EQ,0x0b4108
0b403a  jnb 0xfd3e.0xb,0x0b4104
0b403e  bclr 0xfd3e.0xb
0b4040  LAB_0b4040: mov r12,0xd1ac
0b4044  cmp r12,0x8b0
0b4048  jmpr cc_NC,0x0b4054
0b404a  mov r13,0x8b0
0b404e  mov 0xd19a,r13
0b4052  jmpr cc_UC,0x0b4070
0b4054  LAB_0b4054: mov r12,0xd1ac
0b4058  cmp r12,0xd1aa
0b405c  jmpr cc_ULE,0x0b4068
0b405e  mov r13,0xd1aa
0b4062  mov 0xd19a,r13
0b4066  jmpr cc_UC,0x0b4070
0b4068  LAB_0b4068: mov r12,0xd1ac
0b406c  mov 0xd19a,r12
0b4070  LAB_0b4070: mov r12,#0x8d0e
0b4074  mov r13,0xd180
0b4078  add r13,#0x8000
0b407c  calls 0x0a363a
0b4080  mov r13,r4
0b4082  sub r13,#0x8000
0b4086  mov r12,0xd19a
0b408a  calls 0x0a42f4
0b408e  mov 0xd19c,r4
0b4092  cmp r4,0x8b0
0b4096  jmpr cc_C,0x0b40fc
0b4098  cmp r4,0xd1aa
0b409c  jmpr cc_ULE,0x0b4104
0b409e  mov r12,0xd1aa
0b40a2  mov 0xd19c,r12
0b40a6  jmpr cc_UC,0x0b4104
0b40a8  caseD_2: movb RL1,0xcb7f
0b40ac  cmpb RL1,#0x2
0b40ae  jmpr cc_NE,0x0b40e8
0b40b0  mov r12,0xd1ac
0b40b4  cmp r12,0xd1aa
0b40b8  jmpr cc_ULE,0x0b40c4
0b40ba  mov r13,0xd1aa
0b40be  mov 0xd19a,r13
0b40c2  jmpr cc_UC,0x0b40e0
0b40c4  LAB_0b40c4: mov r12,0xd1ac
0b40c8  cmp r12,0x8b0
0b40cc  jmpr cc_NC,0x0b40d8
0b40ce  mov r13,0x8b0
0b40d2  mov 0xd19a,r13
0b40d6  jmpr cc_UC,0x0b40e0
0b40d8  LAB_0b40d8: mov r12,0xd1ac
0b40dc  mov 0xd19a,r12
0b40e0  LAB_0b40e0: mov r12,0xd19a
0b40e4  mov 0xd19c,r12
0b40e8  LAB_0b40e8: movb RL1,0xc7de
0b40ec  jmpr cc_NE,0x0b4104
0b40ee  movb RL2,0xc7bd
0b40f2  cmpb RL2,#0x3
0b40f4  jmpr cc_NE,0x0b4104
0b40f6  cmpb RL2,#0x4
0b40f8  jmpr cc_EQ,0x0b4108
0b40fa  jmpr cc_UC,0x0b4104
0b40fc  LAB_0b40fc: mov r12,0x8b0
0b4100  mov 0xd19c,r12
0b4104  caseD_1: calls 0x0b440e
0b4108  default: cmpb RL6,0xc7d8
0b410c  jmpr cc_EQ,0x0b4114
0b410e  movb 0xc7d9,0xff1c
0b4112  jmpr cc_UC,0x0b4122
0b4114  LAB_0b4114: movb RL6,0xc7d9
0b4118  cmpb RL6,#0xff
0b411c  jmpr cc_NC,0x0b4122
0b411e  subb 0xc7d9,0xff1e
0b4122  LAB_0b4122: mov r6,[r0+]
0b4124  rets
*/
