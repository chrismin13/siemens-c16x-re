// cool_thst_ctrl @ 0b559c  (1730 bytes)

/* called by 0d544c slot 7 when FD76.0: map-controlled thermostat heater PWM; state machine 0..5,
   gear jump table 0x90E1A -> 4 load-vs-rpm target maps (0x90DAE/DBA/DC6/DD2), bounded by
   0xC1AE/0xC1AF, FF 0x90DDE + P 0x90DEA + I 0x90DF6 -> duty 0xD1C0 (2.5..97.5%) -> 0xF724 */

void cool_thst_ctrl(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  
  if ((((((v_mon_faults_a & 4) == 0) && ((v_mon_faults_a & 0x40) == 0)) &&
       ((v_pwr_flags & 0x800) != 0)) && (((v_eng_flags & 1) == 0 && ((v_eng_flags & 2) == 0)))) &&
     (((v_mon_faults_a & 8) != 0 ||
      (((v_mon_faults_a & 0x10) != 0 || ((v_mon_faults_a & 0x20) != 0)))))) {
    v_drv_flags2 = v_drv_flags2 | 0x20;
  }
  else {
    v_drv_flags2 = v_drv_flags2 & 0xffdf;
  }
  DAT_00d1ce = v_coolant_f;
  v_coolant_f = lib_lerp_u16(v_coolant_f,(ushort)v_ect << 8,(ushort)c_thst_ect_filt_k << 8);
  DAT_00d1d0 = lib_sub_u16_sat_s16(v_coolant_f,DAT_00d1ce);
  DAT_00d1d2 = lib_lerp_s16(DAT_00d1d2,DAT_00d1d0,(ushort)c_thst_rate_filt_k << 8);
  v_ect_rate_f = lib_mul_s16_u16_sat(DAT_00d1d2,c_thst_rate_gain);
  uVar5 = v_thst_i;
  switch(v_thst_state) {
  case 0:
    if (((v_mon_faults_a & 0x20) == 0) && ((v_mon_faults_a & 0x40) == 0)) {
      v_thst_target = c_thst_target_def;
      DAT_00d1c2 = 0;
    }
    else {
      v_thst_target = c_thst_target_low;
      DAT_00d1c2 = 0xffff;
    }
    v_thst_ff = 0;
    DAT_00d1c6 = 0;
    v_thst_i = 0;
    if (((v_pwr_flags & 0x800) == 0) && ((v_eng_flags & 1) != 0)) {
      v_thst_state = 4;
      goto LAB_0b5c1a;
    }
    if ((v_mon_faults_a & 4) != 0) {
      v_thst_state = 5;
      goto LAB_0b5c1a;
    }
    if (((v_mon_faults_a & 0x20) != 0) && ((v_drv_flags2 & 0x20) != 0)) goto LAB_0b5788;
    if (((v_mon_faults_a & 8) != 0) && ((v_drv_flags2 & 0x20) != 0)) goto LAB_0b5b8a;
    if (((v_mon_faults_a & 0x10) == 0) || ((v_drv_flags2 & 0x20) == 0)) goto LAB_0b5c1a;
    goto LAB_0b5ba0;
  case 1:
    v_thst_target = c_thst_target_def;
    v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,c_thst_target_def);
    sVar6 = lib_map2d_u16_x8y16(0x8dea,v_thst_err + 0x80,v_ect_rate_f + -0x8000);
    DAT_00d1c6 = sVar6 + 0x8000;
    bVar3 = v_thst_err;
    if ((char)v_thst_err < '\0') {
      bVar3 = -v_thst_err;
    }
    if (bVar3 <= c_thst_i_err_max) {
      sVar6 = lib_map1d_u16_x8(0x8df6,v_thst_err + 0x80);
      v_thst_i = lib_add_sat_s16(v_thst_i,sVar6 + -0x8000);
    }
    uVar1 = v_thst_ff + v_thst_i + DAT_00d1c6;
    uVar2 = ((short)v_thst_ff >> 0xf) + ((short)v_thst_i >> 0xf) +
            (ushort)CARRY2(v_thst_ff,v_thst_i) + ((short)DAT_00d1c6 >> 0xf) +
            (ushort)CARRY2(v_thst_ff + v_thst_i,DAT_00d1c6);
    if ((short)uVar2 < (short)(ushort)(uVar1 < 0x333)) {
      DAT_00d1c2 = 0x666;
      v_thst_i = uVar5;
    }
    else if (uVar2 == uVar1 < 0x7ccc && uVar1 == 0x7ccc ||
             (short)uVar2 < (short)(ushort)(uVar1 < 0x7ccc)) {
      DAT_00d1c2 = uVar1 * 2;
    }
    else {
      DAT_00d1c2 = 0xf999;
      v_thst_i = uVar5;
    }
    if ((v_drv_flags2 & 0x20) == 0) break;
    if ((v_mon_faults_a & 0x20) != 0) {
LAB_0b5788:
      v_thst_state = 3;
      goto LAB_0b5c1a;
    }
LAB_0b5b94:
    if ((((v_mon_faults_a & 0x10) == 0) || ((v_mon_faults_a & 0x20) != 0)) ||
       ((v_mon_faults_a & 8) != 0)) goto LAB_0b5c1a;
LAB_0b5ba0:
    v_thst_state = 2;
    goto LAB_0b5c1a;
  case 2:
    if (v_gear < 9) {
                    /* WARNING: Could not recover jumptable at 0x0b57a6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)((ushort)v_gear * 2 + 0x8e1a & 0x3fff) | 0xb0000))();
      return;
    }
    if ((c_thst_vhigh < v_vehicle_speed) ||
       ((bVar3 = lib_sub_sat_u8(c_thst_vhigh,c_thst_vhigh_hys), bVar3 < v_vehicle_speed &&
        (DAT_00c7fe == c_thst_target_vhigh)))) {
      DAT_00c7fe = c_thst_target_vhigh;
    }
    else {
      DAT_00c7fe = c_thst_target_vnorm;
    }
    bVar3 = v_thst_target_load;
    if (DAT_00c7fe <= v_thst_target_load) {
      bVar3 = DAT_00c7fe;
    }
    if (v_thst_target_max < bVar3) {
      DAT_00c7ff = lib_sub_u8_sat_s8(v_thst_target_max,v_thst_target);
    }
    else if (bVar3 < v_thst_target_min) {
      DAT_00c7ff = lib_sub_u8_sat_s8(v_thst_target_min,v_thst_target);
    }
    else {
      DAT_00c7ff = lib_sub_u8_sat_s8(bVar3,v_thst_target);
    }
    DAT_00c800 = v_thst_target;
    if (DAT_00c801 == '\0') {
      if (DAT_00c7ff < c_thst_dtarget_dn) {
        DAT_00c801 = lib_step1d_u8_x8(0x8dfe,DAT_00c7ff + -0x80);
      }
    }
    else if ((c_thst_delay_ped_max < v_pedal_pos) || (c_thst_dtarget_dn < DAT_00c7ff)) {
      DAT_00c801 = '\0';
    }
    else {
      DAT_00c801 = DAT_00c801 + -1;
    }
    if (DAT_00c802 == '\0') {
      if (c_thst_dtarget_up < DAT_00c7ff) {
        DAT_00c802 = lib_step1d_u8_x8(0x8e06,DAT_00c7ff + -0x80);
      }
    }
    else if (DAT_00c7ff < c_thst_dtarget_up) {
      DAT_00c802 = '\0';
    }
    else {
      DAT_00c802 = DAT_00c802 + -1;
    }
    uVar5 = v_thst_i;
    if ((DAT_00c801 == '\0') && (DAT_00c802 == '\0')) {
      v_thst_target = v_thst_target_load;
      if (DAT_00c7fe <= v_thst_target_load) {
        v_thst_target = DAT_00c7fe;
      }
      if (v_thst_target_max < v_thst_target) {
        v_thst_target = v_thst_target_max;
      }
      else if (v_thst_target < v_thst_target_min) {
        v_thst_target = v_thst_target_min;
      }
    }
    v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,v_thst_target);
    sVar6 = lib_map2d_u16_x8y16(0x8dea,v_thst_err + 0x80,v_ect_rate_f + -0x8000);
    DAT_00d1c6 = sVar6 + 0x8000;
    cVar4 = lib_sub_u8_sat_s8(v_thst_target,DAT_00c800);
    if (cVar4 < c_thst_dtarget_dn) {
      uVar5 = lib_mul_s16_u8_shr8(v_thst_i,c_thst_i_decay_dn);
      v_thst_i = uVar5;
    }
    else if (c_thst_dtarget_up < cVar4) {
      uVar5 = lib_mul_s16_u8_shr8(v_thst_i,c_thst_i_decay_up);
      v_thst_i = uVar5;
    }
    else {
      bVar3 = v_thst_err;
      if ((char)v_thst_err < '\0') {
        bVar3 = -v_thst_err;
      }
      if (bVar3 <= c_thst_i_err_max) {
        sVar6 = lib_map1d_u16_x8(0x8df6,v_thst_err + 0x80);
        v_thst_i = lib_add_sat_s16(v_thst_i,sVar6 + -0x8000);
      }
    }
    uVar1 = v_thst_ff + v_thst_i + DAT_00d1c6;
    uVar2 = ((short)v_thst_ff >> 0xf) + ((short)v_thst_i >> 0xf) +
            (ushort)CARRY2(v_thst_ff,v_thst_i) + ((short)DAT_00d1c6 >> 0xf) +
            (ushort)CARRY2(v_thst_ff + v_thst_i,DAT_00d1c6);
    if ((short)uVar2 < (short)(ushort)(uVar1 < 0x333)) {
      DAT_00d1c2 = 0x666;
      v_thst_i = uVar5;
    }
    else if (uVar2 == uVar1 < 0x7ccc && uVar1 == 0x7ccc ||
             (short)uVar2 < (short)(ushort)(uVar1 < 0x7ccc)) {
      DAT_00d1c2 = uVar1 * 2;
    }
    else {
      DAT_00d1c2 = 0xf999;
      v_thst_i = uVar5;
    }
    if ((v_drv_flags2 & 0x20) == 0) {
      v_thst_state = 0;
    }
    else if ((v_mon_faults_a & 0x20) == 0) {
      if (((v_mon_faults_a & 8) == 0) || ((v_mon_faults_a & 0x20) != 0)) goto LAB_0b5c1a;
      v_thst_state = 1;
    }
    else {
      v_thst_state = 3;
    }
    DAT_00c801 = '\0';
    DAT_00c802 = '\0';
    goto LAB_0b5c1a;
  case 3:
    v_thst_target = c_thst_target_low;
    v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,c_thst_target_low);
    sVar6 = lib_map2d_u16_x8y16(0x8dea,v_thst_err + 0x80,v_ect_rate_f + -0x8000);
    DAT_00d1c6 = sVar6 + 0x8000;
    bVar3 = v_thst_err;
    if ((char)v_thst_err < '\0') {
      bVar3 = -v_thst_err;
    }
    if (bVar3 <= c_thst_i_err_max) {
      sVar6 = lib_map1d_u16_x8(0x8df6,v_thst_err + 0x80);
      v_thst_i = lib_add_sat_s16(v_thst_i,sVar6 + -0x8000);
    }
    uVar1 = v_thst_ff + v_thst_i + DAT_00d1c6;
    uVar2 = ((short)v_thst_ff >> 0xf) + ((short)v_thst_i >> 0xf) +
            (ushort)CARRY2(v_thst_ff,v_thst_i) + ((short)DAT_00d1c6 >> 0xf) +
            (ushort)CARRY2(v_thst_ff + v_thst_i,DAT_00d1c6);
    if ((short)uVar2 < (short)(ushort)(uVar1 < 0x333)) {
      DAT_00d1c2 = 0x666;
      v_thst_i = uVar5;
    }
    else if (uVar2 == uVar1 < 0x7ccc && uVar1 == 0x7ccc ||
             (short)uVar2 < (short)(ushort)(uVar1 < 0x7ccc)) {
      DAT_00d1c2 = uVar1 * 2;
    }
    else {
      DAT_00d1c2 = 0xf999;
      v_thst_i = uVar5;
    }
    if ((v_drv_flags2 & 0x20) != 0) {
      if (((v_mon_faults_a & 8) != 0) && ((v_mon_faults_a & 0x20) == 0)) {
LAB_0b5b8a:
        v_thst_state = 1;
        goto LAB_0b5c1a;
      }
      goto LAB_0b5b94;
    }
    break;
  case 4:
    if ((((v_mon_faults_a & 0x20) == 0) && ((v_mon_faults_a & 0x40) == 0)) &&
       ((v_mon_faults_a & 4) == 0)) {
      v_thst_target = c_thst_target_def;
      DAT_00d1c2 = 0;
    }
    else {
      v_thst_target = c_thst_target_low;
      DAT_00d1c2 = 0xffff;
    }
    v_thst_ff = 0;
    DAT_00d1c6 = 0;
    v_thst_i = 0;
    if ((v_pwr_flags & 0x800) == 0) goto LAB_0b5c1a;
    break;
  case 5:
    v_thst_target = c_thst_target_flt;
    v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,c_thst_target_flt);
    DAT_00d1c2 = v_thst_ff << 1;
    DAT_00d1c6 = 0;
    v_thst_i = 0;
    if ((((v_eng_flags & 1) == 0) || ((v_pwr_flags & 0x800) != 0)) && ((v_mon_faults_a & 4) != 0))
    goto LAB_0b5c1a;
  }
  v_thst_state = 0;
LAB_0b5c1a:
  if ((DAT_00fdaa & 0x100) == 0) {
    if ((v_diag_ign_flags & 0x10) == 0) {
      if (c_thst_force_flt_duty == '\0') {
        if ((v_pwr_flags & 0x800) == 0) {
          DAT_00c7fc = c_thst_start_delay;
          v_thst_duty = c_thst_duty_init;
        }
        else if (DAT_00c7fc == '\0') {
          v_thst_duty = DAT_00d1c2;
        }
        else {
          DAT_00c7fc = DAT_00c7fc + -1;
        }
      }
      else {
        v_thst_duty = c_thst_duty_fault;
      }
    }
    else {
      v_thst_duty = DAT_00d360;
    }
  }
  else {
    v_thst_duty = 0xb333;
  }
  if (v_thst_duty < 0x666) {
    v_thst_duty = 0x666;
  }
  else if (0xf999 < v_thst_duty) {
    v_thst_duty = 0xf999;
  }
  DAT_00f724 = (undefined2)((uint)DAT_00f722 * (uint)v_thst_duty >> 0x10);
  v_thst_err = lib_sub_u8_sat_s8(v_thst_target,v_ect);
  return;
}


/* ---- disassembly ----
0b559c  mov [-r0],r8
0b559e  mov [-r0],r6
0b55a0  jb 0xfd20.0x2,0x0b55c4
0b55a4  jb 0xfd20.0x6,0x0b55c4
0b55a8  jnb 0xfd8a.0xb,0x0b55c4
0b55ac  jb 0xfdbe.0x0,0x0b55c4
0b55b0  jb 0xfdbe.0x1,0x0b55c4
0b55b4  jb 0xfd20.0x3,0x0b55c0
0b55b8  jb 0xfd20.0x4,0x0b55c0
0b55bc  jnb 0xfd20.0x5,0x0b55c4
0b55c0  LAB_0b55c0: bset 0xfd42.0x5
0b55c2  jmpr cc_UC,0x0b55c6
0b55c4  LAB_0b55c4: bclr 0xfd42.0x5
0b55c6  LAB_0b55c6: mov r8,0xd1cc
0b55ca  mov 0xd1ce,r8
0b55ce  mov r12,r8
0b55d0  movbz r13,0xcb55
0b55d4  shl r13,#0x8
0b55d6  movbz r14,0x194
0b55da  shl r14,#0x8
0b55dc  calls 0x0a438a
0b55e0  mov 0xd1cc,r4
0b55e4  mov r12,r4
0b55e6  mov r13,0xd1ce
0b55ea  calls 0x0a4e66
0b55ee  mov 0xd1d0,r4
0b55f2  mov r12,0xd1d2
0b55f6  mov r13,r4
0b55f8  movbz r14,0x193
0b55fc  shl r14,#0x8
0b55fe  calls 0x0a4352
0b5602  mov 0xd1d2,r4
0b5606  mov r12,r4
0b5608  movbz r13,0x192
0b560c  calls 0x0a49da
0b5610  mov 0xd1ca,r4
0b5614  movb RL6,0xc7fb
0b5618  cmpb RL6,#0x5
0b561a  jmpa cc_UGT,0x0b5c16
0b561e  movbz r8,RL6
0b5620  shl r8,#0x1
0b5622  add r8,#0x8e0e
0b5626  mov r8,[r8]
0b5628  switchD: jmpi cc_UC,[r8]
0b562a  caseD_0: jb 0xfd20.0x5,0x0b5632
0b562e  jnb 0xfd20.0x6,0x0b5640
0b5632  LAB_0b5632: movb RL6,0x38c
0b5636  movb 0xc7fa,RL6
0b563a  mov 0xd1c2,0xff1e
0b563e  jmpr cc_UC,0x0b564c
0b5640  LAB_0b5640: movb RL6,0x38d
0b5644  movb 0xc7fa,RL6
0b5648  mov 0xd1c2,0xff1c
0b564c  LAB_0b564c: mov 0xd1c8,0xff1c
0b5650  mov 0xd1c6,0xff1c
0b5654  mov 0xd1c4,0xff1c
0b5658  jb 0xfd8a.0xb,0x0b566a
0b565c  jnb 0xfdbe.0x0,0x0b566a
0b5660  movb RL6,#0x4
0b5662  movb 0xc7fb,RL6
0b5666  jmpa cc_UC,0x0b5c1a
0b566a  LAB_0b566a: jnb 0xfd20.0x2,0x0b5678
0b566e  movb RL6,#0x5
0b5670  movb 0xc7fb,RL6
0b5674  jmpa cc_UC,0x0b5c1a
0b5678  LAB_0b5678: jnb 0xfd20.0x5,0x0b5684
0b567c  jnb 0xfd42.0x5,0x0b5684
0b5680  jmpa cc_UC,0x0b5788
0b5684  LAB_0b5684: jnb 0xfd20.0x3,0x0b5690
0b5688  jnb 0xfd42.0x5,0x0b5690
0b568c  jmpa cc_UC,0x0b5b8a
0b5690  LAB_0b5690: jb 0xfd20.0x4,0x0b5698
0b5694  jmpa cc_UC,0x0b5c1a
0b5698  LAB_0b5698: jb 0xfd42.0x5,0x0b56a0
0b569c  jmpa cc_UC,0x0b5c1a
0b56a0  LAB_0b56a0: jmpa cc_UC,0x0b5ba0
0b56a4  caseD_1: movb RL6,0x38d
0b56a8  movb 0xc7fa,RL6
0b56ac  mov r8,0xd1c4
0b56b0  mov r12,#0x8dde
0b56b4  movbz r13,0xcada
0b56b8  movbz r14,RL6
0b56ba  calls 0x0a3b5c
0b56be  mov 0xd1c8,r4
0b56c2  mov r12,#0x8dea
0b56c6  movb RL6,0xc7f9
0b56ca  addb RL6,#0x80
0b56ce  movbz r13,RL6
0b56d0  mov r14,0xd1ca
0b56d4  add r14,#0x8000
0b56d8  calls 0x0a3c84
0b56dc  add r4,#0x8000
0b56e0  mov 0xd1c6,r4
0b56e4  movb RL6,0xc7f9
0b56e8  cmpb RL6,#0x0
0b56ea  jmpr cc_SGE,0x0b56f4
0b56ec  movb RL6,0xc7f9
0b56f0  negb RL6
0b56f2  jmpr cc_UC,0x0b56f8
0b56f4  LAB_0b56f4: movb RL6,0xc7f9
0b56f8  LAB_0b56f8: cmpb RL6,0x368
0b56fc  jmpr cc_UGT,0x0b5722
0b56fe  mov r12,#0x8df6
0b5702  movb RL6,0xc7f9
0b5706  addb RL6,#0x80
0b570a  movbz r13,RL6
0b570c  calls 0x0a35ae
0b5710  mov r13,r4
0b5712  add r13,#0x8000
0b5716  mov r12,0xd1c4
0b571a  calls 0x0a4270
0b571e  mov 0xd1c4,r4
0b5722  LAB_0b5722: mov r12,0xd1c8
0b5726  mov r13,r12
0b5728  ashr r13,#0xf
0b572a  mov r6,0xd1c4
0b572e  mov r14,r6
0b5730  ashr r14,#0xf
0b5732  add r12,r6
0b5734  addc r13,r14
0b5736  mov r14,0xd1c6
0b573a  mov r15,r14
0b573c  ashr r15,#0xf
0b573e  add r12,r14
0b5740  addc r13,r15
0b5742  mov r15,r12
0b5744  mov r1,r13
0b5746  sub r15,#0x333
0b574a  subc r1,#0x0
0b574c  jmpr cc_SGE,0x0b5758
0b574e  mov r12,#0x666
0b5752  mov 0xd1c2,r12
0b5756  jmpr cc_UC,0x0b576c
0b5758  LAB_0b5758: mov r6,r12
0b575a  mov r14,r13
0b575c  sub r6,#0x7ccc
0b5760  subc r14,#0x0
0b5762  jmpr cc_SLE,0x0b5772
0b5764  mov r6,#0xf999
0b5768  mov 0xd1c2,r6
0b576c  LAB_0b576c: mov 0xd1c4,r8
0b5770  jmpr cc_UC,0x0b5778
0b5772  LAB_0b5772: shl r12,#0x1
0b5774  mov 0xd1c2,r12
0b5778  LAB_0b5778: jb 0xfd42.0x5,0x0b5780
0b577c  jmpa cc_UC,0x0b5c16
0b5780  LAB_0b5780: jb 0xfd20.0x5,0x0b5788
0b5784  jmpa cc_UC,0x0b5b94
0b5788  LAB_0b5788: movb RL6,#0x3
0b578a  movb 0xc7fb,RL6
0b578e  jmpa cc_UC,0x0b5c1a
0b5792  caseD_2: movb RL6,0xcbc5
0b5796  cmpb RL6,#0x8
0b579a  jmpr cc_UGT,0x0b580e
0b579c  movbz r8,RL6
0b579e  shl r8,#0x1
0b57a0  add r8,#0x8e1a
0b57a4  mov r8,[r8]
0b57a6  jmpi cc_UC,[r8]
0b580e  LAB_0b580e: movb RL6,0xcbc6
0b5812  cmpb RL6,0x445
0b5816  jmpr cc_UGT,0x0b5834
0b5818  movbz r12,0x445
0b581c  movbz r13,0x440
0b5820  calls 0x0a4e94
0b5824  cmpb RL4,0xcbc6
0b5828  jmpr cc_NC,0x0b583e
0b582a  movb RL6,0xc7fe
0b582e  cmpb RL6,0x38f
0b5832  jmpr cc_NE,0x0b583e
0b5834  LAB_0b5834: movb RL6,0x38f
0b5838  movb 0xc7fe,RL6
0b583c  jmpr cc_UC,0x0b5846
0b583e  LAB_0b583e: movb RL6,0x390
0b5842  movb 0xc7fe,RL6
0b5846  LAB_0b5846: movb RL1,0xc7fd
0b584a  cmpb RL1,0xc7fe
0b584e  jmpr cc_NC,0x0b5856
0b5850  movb RL1,0xc7fd
0b5854  jmpr cc_UC,0x0b585a
0b5856  LAB_0b5856: movb RL1,0xc7fe
0b585a  LAB_0b585a: movb RL6,RL1
0b585c  cmpb RL6,0xc1af
0b5860  jmpr cc_ULE,0x0b5874
0b5862  movbz r12,0xc1af
0b5866  movbz r13,0xc7fa
0b586a  calls 0x0a4e06
0b586e  movb 0xc7ff,RL4
0b5872  jmpr cc_UC,0x0b589a
0b5874  LAB_0b5874: cmpb RL6,0xc1ae
0b5878  jmpr cc_NC,0x0b588c
0b587a  movbz r12,0xc1ae
0b587e  movbz r13,0xc7fa
0b5882  calls 0x0a4e06
0b5886  movb 0xc7ff,RL4
0b588a  jmpr cc_UC,0x0b589a
0b588c  LAB_0b588c: movbz r12,RL6
0b588e  movbz r13,0xc7fa
0b5892  calls 0x0a4e06
0b5896  movb 0xc7ff,RL4
0b589a  LAB_0b589a: movb RL6,0xc7fa
0b589e  movb 0xc800,RL6
0b58a2  movb RL1,0xc801
0b58a6  jmpr cc_NE,0x0b58c6
0b58a8  movb RL2,0xc7ff
0b58ac  cmpb RL2,0x9f4
0b58b0  jmpr cc_SGE,0x0b58e4
0b58b2  mov r12,#0x8dfe
0b58b6  addb RL2,#0x80
0b58ba  movbz r13,RL2
0b58bc  calls 0x0a3fdc
0b58c0  movb 0xc801,RL4
0b58c4  jmpr cc_UC,0x0b58e4
0b58c6  LAB_0b58c6: movb RL6,0xcb35
0b58ca  cmpb RL6,0x2b7
0b58ce  jmpr cc_UGT,0x0b58da
0b58d0  movb RL1,0xc7ff
0b58d4  cmpb RL1,0x9f4
0b58d8  jmpr cc_SLE,0x0b58e0
0b58da  LAB_0b58da: movb 0xc801,0xff1c
0b58de  jmpr cc_UC,0x0b58e4
0b58e0  LAB_0b58e0: addb 0xc801,0xff1e
0b58e4  LAB_0b58e4: movb RL6,0xc802
0b58e8  jmpr cc_NE,0x0b5908
0b58ea  movb RL1,0xc7ff
0b58ee  cmpb RL1,0x9f5
0b58f2  jmpr cc_SLE,0x0b591c
0b58f4  mov r12,#0x8e06
0b58f8  addb RL1,#0x80
0b58fc  movbz r13,RL1
0b58fe  calls 0x0a3fdc
0b5902  movb 0xc802,RL4
0b5906  jmpr cc_UC,0x0b591c
0b5908  LAB_0b5908: movb RL6,0xc7ff
0b590c  cmpb RL6,0x9f5
0b5910  jmpr cc_SGE,0x0b5918
0b5912  movb 0xc802,0xff1c
0b5916  jmpr cc_UC,0x0b591c
0b5918  LAB_0b5918: addb 0xc802,0xff1e
0b591c  LAB_0b591c: movb RL6,0xc801
0b5920  jmpr cc_NE,0x0b5962
0b5922  movb RL1,0xc802
0b5926  jmpr cc_NE,0x0b5962
0b5928  movb RL2,0xc7fd
0b592c  cmpb RL2,0xc7fe
0b5930  jmpr cc_NC,0x0b5938
0b5932  movb RL1,0xc7fd
0b5936  jmpr cc_UC,0x0b593c
0b5938  LAB_0b5938: movb RL1,0xc7fe
0b593c  LAB_0b593c: movb RL6,RL1
0b593e  cmpb RL6,0xc1af
0b5942  jmpr cc_UGT,0x0b595a
0b5944  cmpb RL6,0xc1ae
0b5948  jmpr cc_NC,0x0b5954
0b594a  movb RL6,0xc1ae
0b594e  movb 0xc7fa,RL6
0b5952  jmpr cc_UC,0x0b5962
0b5954  LAB_0b5954: movb 0xc7fa,RL6
0b5958  jmpr cc_UC,0x0b5962
0b595a  LAB_0b595a: movb RL6,0xc1af
0b595e  movb 0xc7fa,RL6
0b5962  LAB_0b5962: mov r8,0xd1c4
0b5966  mov r12,#0x8dde
0b596a  movbz r13,0xcada
0b596e  movbz r14,0xc7fa
0b5972  calls 0x0a3b5c
0b5976  mov 0xd1c8,r4
0b597a  mov r12,#0x8dea
0b597e  movb RL6,0xc7f9
0b5982  addb RL6,#0x80
0b5986  movbz r13,RL6
0b5988  mov r14,0xd1ca
0b598c  add r14,#0x8000
0b5990  calls 0x0a3c84
0b5994  add r4,#0x8000
0b5998  mov 0xd1c6,r4
0b599c  movbz r12,0xc7fa
0b59a0  movbz r13,0xc800
0b59a4  calls 0x0a4e06
0b59a8  movb RL6,RL4
0b59aa  cmpb RL6,0x9f4
0b59ae  jmpr cc_SGE,0x0b59c2
0b59b0  mov r12,0xd1c4
0b59b4  movbz r13,0x195
0b59b8  calls 0x0a4970
0b59bc  mov 0xd1c4,r4
0b59c0  jmpr cc_UC,0x0b59d8
0b59c2  LAB_0b59c2: cmpb RL6,0x9f5
0b59c6  jmpr cc_SLE,0x0b59de
0b59c8  mov r12,0xd1c4
0b59cc  movbz r13,0x196
0b59d0  calls 0x0a4970
0b59d4  mov 0xd1c4,r4
0b59d8  LAB_0b59d8: mov r8,0xd1c4
0b59dc  jmpr cc_UC,0x0b5a1c
0b59de  LAB_0b59de: movb RL6,0xc7f9
0b59e2  cmpb RL6,#0x0
0b59e4  jmpr cc_SGE,0x0b59ee
0b59e6  movb RL6,0xc7f9
0b59ea  negb RL6
0b59ec  jmpr cc_UC,0x0b59f2
0b59ee  LAB_0b59ee: movb RL6,0xc7f9
0b59f2  LAB_0b59f2: cmpb RL6,0x368
0b59f6  jmpr cc_UGT,0x0b5a1c
0b59f8  mov r12,#0x8df6
0b59fc  movb RL6,0xc7f9
0b5a00  addb RL6,#0x80
0b5a04  movbz r13,RL6
0b5a06  calls 0x0a35ae
0b5a0a  mov r13,r4
0b5a0c  add r13,#0x8000
0b5a10  mov r12,0xd1c4
0b5a14  calls 0x0a4270
0b5a18  mov 0xd1c4,r4
0b5a1c  LAB_0b5a1c: mov r12,0xd1c8
0b5a20  mov r13,r12
0b5a22  ashr r13,#0xf
0b5a24  mov r6,0xd1c4
0b5a28  mov r14,r6
0b5a2a  ashr r14,#0xf
0b5a2c  add r12,r6
0b5a2e  addc r13,r14
0b5a30  mov r14,0xd1c6
0b5a34  mov r15,r14
0b5a36  ashr r15,#0xf
0b5a38  add r12,r14
0b5a3a  addc r13,r15
0b5a3c  mov r15,r12
0b5a3e  mov r1,r13
0b5a40  sub r15,#0x333
0b5a44  subc r1,#0x0
0b5a46  jmpr cc_SGE,0x0b5a52
0b5a48  mov r12,#0x666
0b5a4c  mov 0xd1c2,r12
0b5a50  jmpr cc_UC,0x0b5a66
0b5a52  LAB_0b5a52: mov r6,r12
0b5a54  mov r14,r13
0b5a56  sub r6,#0x7ccc
0b5a5a  subc r14,#0x0
0b5a5c  jmpr cc_SLE,0x0b5a6c
0b5a5e  mov r6,#0xf999
0b5a62  mov 0xd1c2,r6
0b5a66  LAB_0b5a66: mov 0xd1c4,r8
0b5a6a  jmpr cc_UC,0x0b5a72
0b5a6c  LAB_0b5a6c: shl r12,#0x1
0b5a6e  mov 0xd1c2,r12
0b5a72  LAB_0b5a72: jb 0xfd42.0x5,0x0b5a7c
0b5a76  movb 0xc7fb,0xff1c
0b5a7a  jmpr cc_UC,0x0b5a9e
0b5a7c  LAB_0b5a7c: jnb 0xfd20.0x5,0x0b5a88
0b5a80  movb RL6,#0x3
0b5a82  movb 0xc7fb,RL6
0b5a86  jmpr cc_UC,0x0b5a9e
0b5a88  LAB_0b5a88: jb 0xfd20.0x3,0x0b5a90
0b5a8c  jmpa cc_UC,0x0b5c1a
0b5a90  LAB_0b5a90: jnb 0xfd20.0x5,0x0b5a98
0b5a94  jmpa cc_UC,0x0b5c1a
0b5a98  LAB_0b5a98: movb RL6,#0x1
0b5a9a  movb 0xc7fb,RL6
0b5a9e  LAB_0b5a9e: movb 0xc801,0xff1c
0b5aa2  movb 0xc802,0xff1c
0b5aa6  jmpa cc_UC,0x0b5c1a
0b5aaa  caseD_3: movb RL6,0x38c
0b5aae  movb 0xc7fa,RL6
0b5ab2  mov r8,0xd1c4
0b5ab6  mov r12,#0x8dde
0b5aba  movbz r13,0xcada
0b5abe  movbz r14,RL6
0b5ac0  calls 0x0a3b5c
0b5ac4  mov 0xd1c8,r4
0b5ac8  mov r12,#0x8dea
0b5acc  movb RL6,0xc7f9
0b5ad0  addb RL6,#0x80
0b5ad4  movbz r13,RL6
0b5ad6  mov r14,0xd1ca
0b5ada  add r14,#0x8000
0b5ade  calls 0x0a3c84
0b5ae2  add r4,#0x8000
0b5ae6  mov 0xd1c6,r4
0b5aea  movb RL6,0xc7f9
0b5aee  cmpb RL6,#0x0
0b5af0  jmpr cc_SGE,0x0b5afa
0b5af2  movb RL6,0xc7f9
0b5af6  negb RL6
0b5af8  jmpr cc_UC,0x0b5afe
0b5afa  LAB_0b5afa: movb RL6,0xc7f9
0b5afe  LAB_0b5afe: cmpb RL6,0x368
0b5b02  jmpr cc_UGT,0x0b5b28
0b5b04  mov r12,#0x8df6
0b5b08  movb RL6,0xc7f9
0b5b0c  addb RL6,#0x80
0b5b10  movbz r13,RL6
0b5b12  calls 0x0a35ae
0b5b16  mov r13,r4
0b5b18  add r13,#0x8000
0b5b1c  mov r12,0xd1c4
0b5b20  calls 0x0a4270
0b5b24  mov 0xd1c4,r4
0b5b28  LAB_0b5b28: mov r12,0xd1c8
0b5b2c  mov r13,r12
0b5b2e  ashr r13,#0xf
0b5b30  mov r6,0xd1c4
0b5b34  mov r14,r6
0b5b36  ashr r14,#0xf
0b5b38  add r12,r6
0b5b3a  addc r13,r14
0b5b3c  mov r14,0xd1c6
0b5b40  mov r15,r14
0b5b42  ashr r15,#0xf
0b5b44  add r12,r14
0b5b46  addc r13,r15
0b5b48  mov r15,r12
0b5b4a  mov r1,r13
0b5b4c  sub r15,#0x333
0b5b50  subc r1,#0x0
0b5b52  jmpr cc_SGE,0x0b5b5e
0b5b54  mov r12,#0x666
0b5b58  mov 0xd1c2,r12
0b5b5c  jmpr cc_UC,0x0b5b72
0b5b5e  LAB_0b5b5e: mov r6,r12
0b5b60  mov r14,r13
0b5b62  sub r6,#0x7ccc
0b5b66  subc r14,#0x0
0b5b68  jmpr cc_SLE,0x0b5b78
0b5b6a  mov r6,#0xf999
0b5b6e  mov 0xd1c2,r6
0b5b72  LAB_0b5b72: mov 0xd1c4,r8
0b5b76  jmpr cc_UC,0x0b5b7e
0b5b78  LAB_0b5b78: shl r12,#0x1
0b5b7a  mov 0xd1c2,r12
0b5b7e  LAB_0b5b7e: jnb 0xfd42.0x5,0x0b5c16
0b5b82  jnb 0xfd20.0x3,0x0b5b94
0b5b86  jb 0xfd20.0x5,0x0b5b94
0b5b8a  LAB_0b5b8a: movb RL6,#0x1
0b5b8c  movb 0xc7fb,RL6
0b5b90  jmpa cc_UC,0x0b5c1a
0b5b94  LAB_0b5b94: jnb 0xfd20.0x4,0x0b5c1a
0b5b98  jb 0xfd20.0x5,0x0b5c1a
0b5b9c  jb 0xfd20.0x3,0x0b5c1a
0b5ba0  LAB_0b5ba0: movb RL6,#0x2
0b5ba2  movb 0xc7fb,RL6
0b5ba6  jmpa cc_UC,0x0b5c1a
0b5baa  caseD_4: jb 0xfd20.0x5,0x0b5bb6
0b5bae  jb 0xfd20.0x6,0x0b5bb6
0b5bb2  jnb 0xfd20.0x2,0x0b5bc4
0b5bb6  LAB_0b5bb6: movb RL6,0x38c
0b5bba  movb 0xc7fa,RL6
0b5bbe  mov 0xd1c2,0xff1e
0b5bc2  jmpr cc_UC,0x0b5bd0
0b5bc4  LAB_0b5bc4: movb RL6,0x38d
0b5bc8  movb 0xc7fa,RL6
0b5bcc  mov 0xd1c2,0xff1c
0b5bd0  LAB_0b5bd0: mov 0xd1c8,0xff1c
0b5bd4  mov 0xd1c6,0xff1c
0b5bd8  mov 0xd1c4,0xff1c
0b5bdc  jnb 0xfd8a.0xb,0x0b5c1a
0b5be0  jmpr cc_UC,0x0b5c16
0b5be2  caseD_5: movb RL6,0x38e
0b5be6  movb 0xc7fa,RL6
0b5bea  mov r12,#0x8dde
0b5bee  movbz r13,0xcada
0b5bf2  movbz r14,RL6
0b5bf4  calls 0x0a3b5c
0b5bf8  mov 0xd1c8,r4
0b5bfc  shl r4,#0x1
0b5bfe  mov 0xd1c2,r4
0b5c02  mov 0xd1c6,0xff1c
0b5c06  mov 0xd1c4,0xff1c
0b5c0a  jnb 0xfdbe.0x0,0x0b5c12
0b5c0e  jnb 0xfd8a.0xb,0x0b5c16
0b5c12  LAB_0b5c12: jb 0xfd20.0x2,0x0b5c1a
0b5c16  default: movb 0xc7fb,0xff1c
0b5c1a  LAB_0b5c1a: jnb 0xfdaa.0x8,0x0b5c28
0b5c1e  mov r8,#0xb333
0b5c22  mov 0xd1c0,r8
0b5c26  jmpr cc_UC,0x0b5c70
0b5c28  LAB_0b5c28: jnb 0xfd4a.0x4,0x0b5c36
0b5c2c  mov r8,0xd360
0b5c30  mov 0xd1c0,r8
0b5c34  jmpr cc_UC,0x0b5c70
0b5c36  LAB_0b5c36: movb RL6,0x47c
0b5c3a  jmpr cc_EQ,0x0b5c46
0b5c3c  mov r8,0x580
0b5c40  mov 0xd1c0,r8
0b5c44  jmpr cc_UC,0x0b5c70
0b5c46  LAB_0b5c46: jnb 0xfd8a.0xb,0x0b5c60
0b5c4a  movb RL6,0xc7fc
0b5c4e  jmpr cc_EQ,0x0b5c56
0b5c50  addb 0xc7fc,0xff1e
0b5c54  jmpr cc_UC,0x0b5c70
0b5c56  LAB_0b5c56: mov r8,0xd1c2
0b5c5a  mov 0xd1c0,r8
0b5c5e  jmpr cc_UC,0x0b5c70
0b5c60  LAB_0b5c60: movb RL6,0x306
0b5c64  movb 0xc7fc,RL6
0b5c68  mov r8,0x57e
0b5c6c  mov 0xd1c0,r8
0b5c70  LAB_0b5c70: mov r8,0xd1c0
0b5c74  cmp r8,#0x666
0b5c78  jmpr cc_NC,0x0b5c84
0b5c7a  mov r6,#0x666
0b5c7e  mov 0xd1c0,r6
0b5c82  jmpr cc_UC,0x0b5c96
0b5c84  LAB_0b5c84: mov r8,0xd1c0
0b5c88  cmp r8,#0xf999
0b5c8c  jmpr cc_ULE,0x0b5c96
0b5c8e  mov r6,#0xf999
0b5c92  mov 0xd1c0,r6
0b5c96  LAB_0b5c96: mov r8,0xf722
0b5c9a  mov r12,0xd1c0
0b5c9e  mulu r8,r12
0b5ca0  mov r6,0xfe0c
0b5ca4  mov r8,r6
0b5ca6  mov r6,0xff1c
0b5caa  mov 0xf724,r8
0b5cae  movbz r12,0xc7fa
0b5cb2  movbz r13,0xcb55
0b5cb6  calls 0x0a4e06
0b5cba  movb 0xc7f9,RL4
0b5cbe  mov r6,[r0+]
0b5cc0  mov r8,[r0+]
0b5cc2  rets
*/
