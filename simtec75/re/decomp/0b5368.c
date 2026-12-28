// drv_flare_detect @ 0b5368  (524 bytes)

/* 10 ms. Lift-off flare FD40.15; disasm rechecked against note 06: confirmed. 0b5054 seeds lockout
   age 0xC7F8 = 0xFF */

void drv_flare_detect(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  if (v_trans_mode != '\0') {
    return;
  }
  if (c_flare_detect_en != '\x01') {
    return;
  }
  uVar1 = (ushort)v_pedal_pos;
  uVar3 = lib_sub_u16_sat_s16(uVar1 << 7,v_pedal_x128_prev);
  if (v_pedal_rate_f < 0) {
    uVar2 = lib_map1d_u8_x8(0x8da6,v_rpm32);
    uVar3 = lib_add_sat_s16(v_pedal_rate_f,uVar3);
    v_pedal_rate_f = lib_mul_s16_u8_shr8(uVar3,uVar2);
  }
  else {
    uVar2 = lib_map1d_u8_x8(0x8d9e,v_rpm32);
    uVar3 = lib_add_sat_s16(v_pedal_rate_f,uVar3);
    v_pedal_rate_f = lib_mul_s16_u8_shr8(uVar3,uVar2);
  }
  if ((v_flare_clutch_age != 0) && (v_flare_clutch_age != 0xff)) {
    v_flare_clutch_age = v_flare_clutch_age + 1;
  }
  if ((v_flare_arm_age != 0) && (v_flare_arm_age != 0xff)) {
    v_flare_arm_age = v_flare_arm_age + 1;
  }
  if ((v_flare_age != 0) && (v_flare_age != 0xff)) {
    v_flare_age = v_flare_age + 1;
  }
  if ((v_flare_lockout != 0) && (v_flare_lockout != 0xff)) {
    v_flare_lockout = v_flare_lockout + 1;
  }
  if (((v_start_gear_flags & 0x20) != 0) && ((v_drv_flags2 & 0x10) == 0)) {
    v_flare_clutch_age = 1;
  }
  if ((v_drv_flags & 0x8000) == 0) {
    uVar4 = lib_map1d_u16_x16(0x8d66,v_veh_accel + -0x8000);
    uVar3 = lib_map1d_u16_x16(0x8d6e,v_veh_accel + -0x8000);
    if (((((v_drv_flags2 & 1) == 0) ||
         (((v_flt_present_bits & 0x400) == 0 && ((v_start_gear_flags & 0x20) == 0)))) ||
        (c_flare_pedal_max <= v_pedal_pos)) ||
       ((((ushort)v_flare_lockout <= c_flare_lockout + 1 ||
         (uVar5 = lib_sub_sat_u16(v_rpm,v_rpm_prev), uVar5 <= uVar4)) ||
        ((c_flare_clutch_window + 1 <= (ushort)v_flare_clutch_age &&
         (uVar4 = lib_add_sat_u16(v_flare_arm_rpm,uVar3), v_rpm <= uVar4)))))) {
      if (((v_flt_present_bits & 0x400) == 0) &&
         (((v_start_gear_flags & 0x20) == 0 || ((ushort)v_flare_arm_age <= c_flare_rearm + 1)))) {
        if ((v_start_gear_flags & 0x20) != 0) goto LAB_0b555c;
      }
      else if ((c_flare_coolant_min < v_ect) &&
              (((v_cat_temp < c_flare_cat_temp_max &&
                (sVar6 = lib_sub_sat_s16(v_tq_act_eff,v_tq_target), c_flare_tq_gap < sVar6)) &&
               (v_pedal_rate_f < c_flare_pedal_rate_arm)))) {
        if ((v_drv_flags2 & 1) == 0) {
          v_drv_flags2 = v_drv_flags2 | 1;
          v_flare_arm_age = 1;
          v_flare_arm_rpm = v_rpm;
        }
        goto LAB_0b555c;
      }
      v_drv_flags2 = v_drv_flags2 & 0xfffe;
      v_flare_arm_rpm = 0;
    }
    else {
      v_drv_flags2 = v_drv_flags2 & 0xfffe;
      v_flare_arm_age = 0xff;
      v_drv_flags = v_drv_flags | 0x8000;
      v_flare_arm_rpm = 0;
      v_flare_age = 1;
      v_flare_lockout = 1;
    }
  }
  else if (((v_rpm < c_flare_rpm_min) || (c_flare_max_len + 1 < (ushort)v_flare_age)) ||
          (c_flare_pedal_rate_end < v_pedal_rate_f)) {
    v_drv_flags = v_drv_flags & 0x7fff;
    v_drv_flags2 = v_drv_flags2 & 0xfffe;
  }
LAB_0b555c:
  v_drv_flags2 = v_drv_flags2 & 0xffef | ((v_start_gear_flags & 0x20) >> 5) << 4;
  v_rpm_prev = v_rpm;
  v_pedal_x128_prev = uVar1 << 7;
  return;
}


/* ---- disassembly ----
0b5368  mov [-r0],r9
0b536a  mov [-r0],r8
0b536c  mov [-r0],r6
0b536e  movb RL1,0xcbba
0b5372  jmpa cc_NE,0x0b556c
0b5376  movb RL2,0x3e2
0b537a  cmpb RL2,#0x1
0b537c  jmpa cc_NE,0x0b556c
0b5380  movbz r9,0xcb35
0b5384  shl r9,#0x7
0b5386  mov r12,r9
0b5388  mov r13,0xd1ba
0b538c  calls 0x0a4e66
0b5390  mov r12,r4
0b5392  mov r8,0xd1b4
0b5396  cmp r8,#0x0
0b5398  jmpr cc_SLT,0x0b53c2
0b539a  mov r6,r12
0b539c  mov r12,#0x8d9e
0b53a0  movbz r13,0xcada
0b53a4  calls 0x0a349a
0b53a8  movbz r8,RL4
0b53aa  mov r12,0xd1b4
0b53ae  mov r13,r6
0b53b0  calls 0x0a4270
0b53b4  mov r12,r4
0b53b6  mov r13,r8
0b53b8  calls 0x0a4970
0b53bc  mov 0xd1b4,r4
0b53c0  jmpr cc_UC,0x0b53e8
0b53c2  LAB_0b53c2: mov r8,r12
0b53c4  mov r12,#0x8da6
0b53c8  movbz r13,0xcada
0b53cc  calls 0x0a349a
0b53d0  movbz r6,RL4
0b53d2  mov r12,0xd1b4
0b53d6  mov r13,r8
0b53d8  calls 0x0a4270
0b53dc  mov r12,r4
0b53de  mov r13,r6
0b53e0  calls 0x0a4970
0b53e4  mov 0xd1b4,r4
0b53e8  LAB_0b53e8: movb RL6,0xc7f5
0b53ec  jmpr cc_EQ,0x0b53f8
0b53ee  cmpb RL6,#0xff
0b53f2  jmpr cc_NC,0x0b53f8
0b53f4  subb 0xc7f5,0xff1e
0b53f8  LAB_0b53f8: movb RL6,0xc7f6
0b53fc  jmpr cc_EQ,0x0b5408
0b53fe  cmpb RL6,#0xff
0b5402  jmpr cc_NC,0x0b5408
0b5404  subb 0xc7f6,0xff1e
0b5408  LAB_0b5408: movb RL6,0xc7f7
0b540c  jmpr cc_EQ,0x0b5418
0b540e  cmpb RL6,#0xff
0b5412  jmpr cc_NC,0x0b5418
0b5414  subb 0xc7f7,0xff1e
0b5418  LAB_0b5418: movb RL6,0xc7f8
0b541c  jmpr cc_EQ,0x0b5428
0b541e  cmpb RL6,#0xff
0b5422  jmpr cc_NC,0x0b5428
0b5424  subb 0xc7f8,0xff1e
0b5428  LAB_0b5428: jnb 0xfdc4.0x5,0x0b5436
0b542c  jb 0xfd42.0x4,0x0b5436
0b5430  movb RL6,#0x1
0b5432  movb 0xc7f5,RL6
0b5436  LAB_0b5436: jnb 0xfd40.0xf,0x0b5466
0b543a  mov r8,0xe15a
0b543e  cmp r8,0x684
0b5442  jmpr cc_C,0x0b545e
0b5444  movbz r6,0xc7f7
0b5448  movbz r12,0x327
0b544c  add r12,#0x1
0b544e  cmp r6,r12
0b5450  jmpr cc_UGT,0x0b545e
0b5452  mov r6,0xd1b4
0b5456  cmp r6,0x950
0b545a  jmpa cc_SLE,0x0b555c
0b545e  LAB_0b545e: bclr 0xfd40.0xf
0b5460  bclr 0xfd42.0x0
0b5462  jmpa cc_UC,0x0b555c
0b5466  LAB_0b5466: mov r12,#0x8d66
0b546a  mov r13,0xd180
0b546e  add r13,#0x8000
0b5472  calls 0x0a363a
0b5476  mov r6,r4
0b5478  mov r12,#0x8d6e
0b547c  mov r13,0xd180
0b5480  add r13,#0x8000
0b5484  calls 0x0a363a
0b5488  mov r8,r4
0b548a  jnb 0xfd42.0x0,0x0b54f6
0b548e  jb 0xfd9e.0xa,0x0b5496
0b5492  jnb 0xfdc4.0x5,0x0b54f6
0b5496  LAB_0b5496: movb RL1,0xcb35
0b549a  cmpb RL1,0x2b6
0b549e  jmpr cc_NC,0x0b54f6
0b54a0  movbz r12,0xc7f8
0b54a4  movbz r13,0x2eb
0b54a8  add r13,#0x1
0b54aa  cmp r12,r13
0b54ac  jmpr cc_ULE,0x0b54f6
0b54ae  mov r12,0xe15a
0b54b2  mov r13,0xd1be
0b54b6  calls 0x0a4eb2
0b54ba  cmp r4,r6
0b54bc  jmpr cc_ULE,0x0b54f6
0b54be  movbz r6,0xc7f5
0b54c2  movbz r12,0x2d7
0b54c6  add r12,#0x1
0b54c8  cmp r6,r12
0b54ca  jmpr cc_C,0x0b54dc
0b54cc  mov r12,0xd1b8
0b54d0  mov r13,r8
0b54d2  calls 0x0a42e6
0b54d6  cmp r4,0xe15a
0b54da  jmpr cc_NC,0x0b54f6
0b54dc  LAB_0b54dc: bclr 0xfd42.0x0
0b54de  movb 0xc7f6,0xff1e
0b54e2  bset 0xfd40.0xf
0b54e4  mov 0xd1b8,0xff1c
0b54e8  movb RL6,#0x1
0b54ea  movb 0xc7f7,RL6
0b54ee  movb 0xc7f8,RL6
0b54f2  jmpa cc_UC,0x0b555c
0b54f6  LAB_0b54f6: jb 0xfd9e.0xa,0x0b550c
0b54fa  jnb 0xfdc4.0x5,0x0b5552
0b54fe  movbz r8,0xc7f6
0b5502  movbz r6,0x2de
0b5506  add r6,#0x1
0b5508  cmp r8,r6
0b550a  jmpr cc_ULE,0x0b5552
0b550c  LAB_0b550c: movb RL6,0xcb55
0b5510  cmpb RL6,0x37b
0b5514  jmpr cc_ULE,0x0b5556
0b5516  mov r8,0xe45a
0b551a  cmp r8,0x788
0b551e  jmpr cc_NC,0x0b5556
0b5520  mov r12,0xcff2
0b5524  mov r13,0xe4e6
0b5528  calls 0x0a4e2a
0b552c  cmp r4,0x98e
0b5530  jmpr cc_SLE,0x0b5556
0b5532  mov r8,0xd1b4
0b5536  cmp r8,0x94e
0b553a  jmpr cc_SGE,0x0b5556
0b553c  jb 0xfd42.0x0,0x0b555c
0b5540  bset 0xfd42.0x0
0b5542  movb RL6,#0x1
0b5544  movb 0xc7f6,RL6
0b5548  mov r12,0xe15a
0b554c  mov 0xd1b8,r12
0b5550  jmpr cc_UC,0x0b555c
0b5552  LAB_0b5552: jb 0xfdc4.0x5,0x0b555c
0b5556  LAB_0b5556: bclr 0xfd42.0x0
0b5558  mov 0xd1b8,0xff1c
0b555c  LAB_0b555c: bmov 0xfd42.0x4,0xfdc4.0x5
0b5560  mov r8,0xe15a
0b5564  mov 0xd1be,r8
0b5568  mov 0xd1ba,r9
0b556c  LAB_0b556c: mov r6,[r0+]
0b556e  mov r8,[r0+]
0b5570  mov r9,[r0+]
0b5572  rets
*/
