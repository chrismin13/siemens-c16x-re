// tq_revlim_ctrl_10ms @ 09c884  (662 bytes)

/* 10 ms (task 0x12 0d2860): soft PI torque rev-limiter with dRPM lead prediction (0xE40A) vs
   v_rpm_limit 0xE7E0, gear-stepped Kp/Ki/lead split maps (0xF5856..0xF5DFB), hard cut 0xFD14.9 at
   +200 RPM (0xF17C4), output v_tq_revlim_out 0xC8BE -> 0da20e (S75 0c8590) */

void tq_revlim_ctrl_10ms(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  ushort uVar5;
  char cVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  short sVar10;
  undefined2 uVar11;
  undefined4 uVar12;
  
  uVar7 = v_rpm_u8;
  cVar6 = lib_map1d_u8_x8(0x50aa,uVar7);
  cVar4 = v_rpm_accel_s8;
  if ((short)(char)(cVar6 + -0x80) < (short)cVar4) {
    uVar7 = v_rpm_accel_s8;
    DAT_00e011 = uVar7;
  }
  else if ((short)cVar4 < (short)(char)(cVar6 + -0x80) - (short)DAT_0f1ccc) {
    DAT_00e011 = 0;
  }
  uVar3 = v_tq_revlim_ac_flags;
  uVar8 = DAT_0f18d4;
  if ((uVar3 & 0x100) == 0) {
    uVar8 = DAT_0f18d2;
  }
  cVar6 = DAT_00e012;
  cVar4 = DAT_00e011;
  uVar8 = lib_lerp_s16((short)cVar6,(short)cVar4,uVar8);
  uVar7 = lib_s16_to_s8_sat(uVar8);
  DAT_00e012 = uVar7;
  uVar7 = v_tq_gear_act;
  lib_axis_set_a_u8(0xf7e,0x3d,uVar7);
  cVar4 = DAT_00e012;
  if (cVar4 < '\x01') {
    uVar8 = v_rpm_u16;
    v_tq_revlim_rpm_pred = uVar8;
  }
  else {
    uVar3 = v_sys_cfg_flags;
    if ((uVar3 & 8) == 0) {
      uVar7 = lib_split1d_step_u8(0x1df3,0x3d);
    }
    else {
      uVar7 = lib_split1d_step_u8((short)&DAT_0f1dea,0x3d);
    }
    cVar4 = DAT_00e012;
    uVar11 = lib_mul_s16_u16_sat((short)cVar4,uVar7);
    uVar8 = v_rpm_u16;
    uVar8 = lib_add_u16_s16_sat_u16(uVar8,uVar11);
    v_tq_revlim_rpm_pred = uVar8;
  }
  uVar8 = v_tq_revlim_ac_flags;
  uVar3 = v_tq_revlim_ac_flags;
  uVar9 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar9 & 0xefff | ((uVar3 & 0x200) >> 9) << 0xc;
  uVar8 = v_rpm_limp_cap;
  uVar9 = lib_add_sat_u16(uVar8,c_tq_revlim_hard_ofs);
  uVar3 = v_rpm_u16;
  if (uVar9 < uVar3) {
    uVar3 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar3 | 0x200;
  }
  else {
    uVar3 = v_rpm_u16;
    uVar9 = v_rpm_limp_cap;
    uVar5 = v_rpm_limp_cap;
    if (uVar3 == uVar5 || uVar3 < uVar9) {
      uVar3 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar3 & 0xfdff;
    }
  }
  uVar11 = v_rpm_limp_cap;
  uVar8 = v_tq_revlim_rpm_pred;
  uVar8 = lib_sub_u16_sat_s16(uVar11,uVar8);
  v_tq_revlim_err = uVar8;
  uVar3 = v_sys_cfg_flags;
  if ((uVar3 & 8) == 0) {
    uVar7 = lib_split1d_step_u8((short)&DAT_0f1883,0x3d);
  }
  else {
    uVar7 = lib_split1d_step_u8((short)&c_cam_ex_park_snap,0x3d);
  }
  uVar8 = v_tq_revlim_err;
  uVar8 = lib_mul_s16_u16_sat(uVar8,uVar7);
  v_tq_revlim_p = uVar8;
  uVar3 = v_tq_revlim_ac_flags;
  uVar9 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar9 & 0xdfff | ((uVar3 & 0x100) >> 8) << 0xd;
  sVar1 = v_tq_revlim_err;
  if (sVar1 < 0) {
    uVar3 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar3 | 0x100;
  }
  else {
    sVar1 = v_tq_revlim_out;
    sVar10 = v_tq_damped_ind;
    sVar2 = v_tq_damped_ind;
    if (sVar1 - sVar2 < 0 == SBORROW2(sVar1,sVar10)) {
      uVar3 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar3 & 0xfeff;
    }
  }
  uVar8 = v_tq_revlim_ac_flags;
  uVar3 = v_tq_revlim_ac_flags;
  uVar9 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar9 & 0xf7ff | ((uVar3 & 0x400) >> 10) << 0xb;
  uVar3 = v_tq_revlim_ac_flags;
  if ((((uVar3 & 0x200) == 0) && (uVar3 = v_tq_revlim_ac_flags, (uVar3 & 0x1000) != 0)) ||
     ((uVar3 = v_tq_revlim_ac_flags, (uVar3 & 0x100) != 0 &&
      (uVar3 = v_tq_revlim_ac_flags, (uVar3 & 0x2000) == 0)))) {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
  }
  else {
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf;
  }
  uVar8 = v_tq_revlim_ac_flags;
  uVar9 = PSW;
  uVar3 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar3 & 0xfbff | ((uVar9 & 0x40) >> 6) << 10;
  uVar3 = v_tq_revlim_ac_flags;
  if (((uVar3 & 0x200) == 0) && (uVar3 = v_tq_revlim_ac_flags, (uVar3 & 0x1000) != 0)) {
    sVar1 = DAT_00e40c;
    uVar8 = v_tq_revlim_p;
    uVar8 = lib_sub_sat_s16(-sVar1,uVar8);
    DAT_00c8ce = uVar8;
  }
  else {
    DAT_00c8ce = 0;
  }
  uVar3 = v_tq_revlim_ac_flags;
  if ((uVar3 & 0x100) == 0) {
    uVar8 = v_tq_ind_act;
    DAT_00e40c = uVar8;
    v_tq_revlim_p = 0;
    DAT_00c8c4 = 0;
    v_tq_revlim_i = 0;
  }
  else {
    uVar3 = v_sys_cfg_flags;
    if ((uVar3 & 8) == 0) {
      uVar8 = lib_split1d_step_u16(0x1868,0x3d);
    }
    else {
      uVar8 = lib_split1d_step_u16((short)&c_cam_range_margin,0x3d);
    }
    uVar11 = v_tq_revlim_err;
    sVar10 = lib_mul_s16_u16_sat(uVar11,uVar8);
    DAT_00c8c2 = sVar10;
    sVar1 = DAT_00c8ca;
    if ((sVar1 < 0) && (sVar10 < 1)) {
      DAT_00c8c2 = 0;
    }
    uVar3 = v_tq_revlim_ac_flags;
    if (((uVar3 & 0x400) == 0) || (uVar3 = v_tq_revlim_ac_flags, (uVar3 & 0x800) != 0)) {
      uVar8 = DAT_00c8c4;
      uVar11 = v_tq_revlim_i;
      uVar3 = DAT_00c8c2;
      uVar12 = lib_add_sat_s32(uVar8,uVar11,uVar3 << 8,((short)uVar3 >> 0xf) << 8 | uVar3 >> 8);
      DAT_00c8c4 = (short)uVar12;
      v_tq_revlim_i = (short)((uint)uVar12 >> 0x10);
    }
    else {
      uVar8 = DAT_00c8ce;
      v_tq_revlim_i = uVar8;
      DAT_00c8c4 = 0;
    }
  }
  uVar8 = v_tq_revlim_i;
  uVar11 = v_tq_revlim_p;
  uVar11 = lib_add_sat_s16(uVar8,uVar11);
  DAT_00e40e = uVar11;
  uVar8 = DAT_00e40c;
  uVar8 = lib_add_sat_s16(uVar8,uVar11);
  DAT_00c8ca = uVar8;
  uVar3 = v_tq_revlim_ac_flags;
  if ((uVar3 & 0x200) == 0) {
    uVar3 = v_tq_revlim_ac_flags;
    if ((uVar3 & 0x100) == 0) {
      DAT_00c8cc = c_tq_revlim_max;
    }
    else {
      sVar1 = DAT_00c8ca;
      if (sVar1 < 0) {
        DAT_00c8cc = 0;
      }
      else {
        uVar8 = DAT_00c8ca;
        DAT_00c8cc = uVar8;
      }
    }
  }
  else {
    DAT_00c8cc = 0;
  }
  sVar2 = v_tq_damped_ind;
  sVar1 = DAT_00c8cc;
  sVar10 = DAT_00c8cc;
  if (sVar2 - sVar10 < 0 != SBORROW2(sVar2,sVar1)) {
    sVar1 = DAT_00c8cc;
    sVar1 = sVar1 - c_tq_revlim_ramp;
    sVar10 = v_tq_revlim_out;
    sVar2 = v_tq_revlim_out;
    if (sVar1 != sVar2 && sVar1 - sVar2 < 0 == SBORROW2(sVar1,sVar10)) {
      sVar1 = v_tq_revlim_out;
      v_tq_revlim_out = sVar1 + c_tq_revlim_ramp;
      return;
    }
  }
  uVar8 = DAT_00c8cc;
  v_tq_revlim_out = uVar8;
  return;
}


/* ---- disassembly ----
09c884  mov [-r0],r9
09c886  mov [-r0],r8
09c888  mov [-r0],r6
09c88a  mov r12,#0x50aa
09c88e  movbz r13,0xe2c0
09c892  calls 0x0979ca
09c896  addb RL4,#0x80
09c89a  movbs r9,RL4
09c89c  movbs r1,0xe2c1
09c8a0  cmp r1,r9
09c8a2  jmpr cc_SLE,0x09c8ae
09c8a4  movb RL4,0xe2c1
09c8a8  movb 0xe011,RL4
09c8ac  jmpr cc_UC,0x09c8bc
09c8ae  LAB_09c8ae: movbs r4,0x1ccc
09c8b2  sub r9,r4
09c8b4  cmp r1,r9
09c8b6  jmpr cc_SGE,0x09c8bc
09c8b8  movb 0xe011,0xff1c
09c8bc  LAB_09c8bc: jnb 0xfd14.0x8,0x09c8c6
09c8c0  mov r8,0x18d4
09c8c4  jmpr cc_UC,0x09c8ca
09c8c6  LAB_09c8c6: mov r8,0x18d2
09c8ca  LAB_09c8ca: movbs r12,0xe012
09c8ce  movbs r13,0xe011
09c8d2  mov r14,r8
09c8d4  calls 0x0985e2
09c8d8  mov r12,r4
09c8da  calls 0x098f5c
09c8de  movb 0xe012,RL4
09c8e2  mov r12,#0xf7e
09c8e6  mov r13,#0x3d
09c8ea  movbz r14,0xe013
09c8ee  calls 0x0973ea
09c8f2  movb RL4,0xe012
09c8f6  cmpb RL4,#0x0
09c8f8  jmpr cc_SLE,0x09c936
09c8fa  jnb 0xfdf4.0x3,0x09c90e
09c8fe  mov r12,#0x1dea
09c902  mov r13,#0x3d
09c906  calls 0x097722
09c90a  movb RL6,RL4
09c90c  jmpr cc_UC,0x09c91c
09c90e  LAB_09c90e: mov r12,#0x1df3
09c912  mov r13,#0x3d
09c916  calls 0x097722
09c91a  movb RL6,RL4
09c91c  LAB_09c91c: movbs r12,0xe012
09c920  movbz r13,RL6
09c922  calls 0x098c28
09c926  mov r13,r4
09c928  mov r12,0xd198
09c92c  calls 0x0984de
09c930  mov 0xe40a,r4
09c934  jmpr cc_UC,0x09c93e
09c936  LAB_09c936: mov r4,0xd198
09c93a  mov 0xe40a,r4
09c93e  LAB_09c93e: bmov 0xfd14.0xc,0xfd14.0x9
09c942  mov r12,0xe7e0
09c946  mov r13,0x17c4
09c94a  calls 0x09854e
09c94e  mov r8,r4
09c950  cmp r8,0xd198
09c954  jmpr cc_NC,0x09c95a
09c956  bset 0xfd14.0x9
09c958  jmpr cc_UC,0x09c966
09c95a  LAB_09c95a: mov r4,0xd198
09c95e  cmp r4,0xe7e0
09c962  jmpr cc_UGT,0x09c966
09c964  bclr 0xfd14.0x9
09c966  LAB_09c966: mov r12,0xe7e0
09c96a  mov r13,0xe40a
09c96e  calls 0x098ffa
09c972  mov 0xc8c0,r4
09c976  jnb 0xfdf4.0x3,0x09c98a
09c97a  mov r12,#0x187a
09c97e  mov r13,#0x3d
09c982  calls 0x097722
09c986  movb RL6,RL4
09c988  jmpr cc_UC,0x09c998
09c98a  LAB_09c98a: mov r12,#0x1883
09c98e  mov r13,#0x3d
09c992  calls 0x097722
09c996  movb RL6,RL4
09c998  LAB_09c998: mov r12,0xc8c0
09c99c  movbz r13,RL6
09c99e  calls 0x098c28
09c9a2  mov 0xc8c8,r4
09c9a6  bmov 0xfd14.0xd,0xfd14.0x8
09c9aa  mov r5,0xc8c0
09c9ae  cmp r5,#0x0
09c9b0  jmpr cc_SGE,0x09c9b6
09c9b2  bset 0xfd14.0x8
09c9b4  jmpr cc_UC,0x09c9c2
09c9b6  LAB_09c9b6: mov r4,0xc8be
09c9ba  cmp r4,0xd3d2
09c9be  jmpr cc_SLT,0x09c9c2
09c9c0  bclr 0xfd14.0x8
09c9c2  LAB_09c9c2: bmov 0xfd14.0xb,0xfd14.0xa
09c9c6  jnb 0xfd14.0x9,0x09c9cc
09c9ca  jmpr cc_UC,0x09c9d2
09c9cc  LAB_09c9cc: jb 0xfd14.0xc,0x09c9de
09c9d0  jmpr cc_UC,0x09c9d2
09c9d2  LAB_09c9d2: jnb 0xfd14.0x8,0x09c9e2
09c9d6  jmpr cc_UC,0x09c9d8
09c9d8  LAB_09c9d8: jb 0xfd14.0xd,0x09c9e2
09c9dc  jmpr cc_UC,0x09c9de
09c9de  LAB_09c9de: bset 0xff10.0x6
09c9e0  jmpr cc_UC,0x09c9e4
09c9e2  LAB_09c9e2: bclr 0xff10.0x6
09c9e4  LAB_09c9e4: bmov 0xfd14.0xa,0xff10.0x6
09c9e8  jb 0xfd14.0x9,0x09ca04
09c9ec  jnb 0xfd14.0xc,0x09ca04
09c9f0  mov r12,0xe40c
09c9f4  neg r12
09c9f6  mov r13,0xc8c8
09c9fa  calls 0x09904a
09c9fe  mov 0xc8ce,r4
09ca02  jmpr cc_UC,0x09ca08
09ca04  LAB_09ca04: mov 0xc8ce,0xff1c
09ca08  LAB_09ca08: jnb 0xfd14.0x8,0x09ca8a
09ca0c  jnb 0xfdf4.0x3,0x09ca20
09ca10  mov r12,#0x1856
09ca14  mov r13,#0x3d
09ca18  calls 0x097748
09ca1c  mov r8,r4
09ca1e  jmpr cc_UC,0x09ca2e
09ca20  LAB_09ca20: mov r12,#0x1868
09ca24  mov r13,#0x3d
09ca28  calls 0x097748
09ca2c  mov r8,r4
09ca2e  LAB_09ca2e: mov r12,0xc8c0
09ca32  mov r13,r8
09ca34  calls 0x098c28
09ca38  mov 0xc8c2,r4
09ca3c  mov r5,0xc8ca
09ca40  cmp r5,#0x0
09ca42  jmpr cc_SGE,0x09ca4c
09ca44  cmp r4,#0x0
09ca46  jmpr cc_SGT,0x09ca4c
09ca48  mov 0xc8c2,0xff1c
09ca4c  LAB_09ca4c: jnb 0xfd14.0xa,0x09ca62
09ca50  jb 0xfd14.0xb,0x09ca62
09ca54  mov r4,0xc8ce
09ca58  mov 0xc8c6,r4
09ca5c  mov 0xc8c4,0xff1c
09ca60  jmpr cc_UC,0x09ca9e
09ca62  LAB_09ca62: mov r12,0xc8c4
09ca66  mov r13,0xc8c6
09ca6a  mov r14,0xc8c2
09ca6e  mov r15,r14
09ca70  ashr r15,#0xf
09ca72  mov r4,r14
09ca74  shl r14,#0x8
09ca76  shl r15,#0x8
09ca78  shr r4,#0x8
09ca7a  or r15,r4
09ca7c  calls 0x098480
09ca80  mov 0xc8c4,r4
09ca84  mov 0xc8c6,r5
09ca88  jmpr cc_UC,0x09ca9e
09ca8a  LAB_09ca8a: mov r4,0xc8d2
09ca8e  mov 0xe40c,r4
09ca92  mov 0xc8c8,0xff1c
09ca96  mov 0xc8c4,0xff1c
09ca9a  mov 0xc8c6,0xff1c
09ca9e  LAB_09ca9e: mov r12,0xc8c6
09caa2  mov r13,0xc8c8
09caa6  calls 0x0984b2
09caaa  mov 0xe40e,r4
09caae  mov r12,0xe40c
09cab2  mov r13,r4
09cab4  calls 0x0984b2
09cab8  mov 0xc8ca,r4
09cabc  jnb 0xfd14.0x9,0x09cac6
09cac0  mov 0xc8cc,0xff1c
09cac4  jmpr cc_UC,0x09caea
09cac6  LAB_09cac6: jnb 0xfd14.0x8,0x09cae2
09caca  mov r4,0xc8ca
09cace  cmp r4,#0x0
09cad0  jmpr cc_SGE,0x09cad8
09cad2  mov 0xc8cc,0xff1c
09cad6  jmpr cc_UC,0x09caea
09cad8  LAB_09cad8: mov r4,0xc8ca
09cadc  mov 0xc8cc,r4
09cae0  jmpr cc_UC,0x09caea
09cae2  LAB_09cae2: mov r4,0x20e0
09cae6  mov 0xc8cc,r4
09caea  LAB_09caea: mov r9,0x20e2
09caee  mov r4,0xd3d2
09caf2  cmp r4,0xc8cc
09caf6  jmpr cc_SGE,0x09cb0a
09caf8  mov r5,0xc8cc
09cafc  sub r5,r9
09cafe  cmp r5,0xc8be
09cb02  jmpr cc_SLE,0x09cb0a
09cb04  add 0xc8be,r9
09cb08  jmpr cc_UC,0x09cb12
09cb0a  LAB_09cb0a: mov r4,0xc8cc
09cb0e  mov 0xc8be,r4
09cb12  LAB_09cb12: mov r6,[r0+]
09cb14  mov r8,[r0+]
09cb16  mov r9,[r0+]
09cb18  rets
*/
