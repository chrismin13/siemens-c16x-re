// drv_speed_gear_calc @ 0d410c  (994 bytes)

/* speed (CAN 0xD160 on this car), rpm/speed ratio 0xE692 = rpm*256/whole-km/h, PT1 filter 0.4/pass
   (cal 0x70538 = 39322, Q16), gear 0xCBC5 from step map 0x925A4/0x925AC when FD40.13 else 0; then
   calls drv_engaged_detect (1-pass lag). VSS fault: speed 9 km/h, gear cal 0x701BB = 0 */

void drv_speed_gear_calc(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  short sVar5;
  short sVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  ushort local_e;
  ushort local_c;
  ushort local_a;
  ushort local_8;
  ushort local_6;
  
  if ((v_can_flags & 0x80) == 0) {
    if (DAT_00cd4f == DAT_00cd4e) {
      if ((DAT_00fda0 & 8) == 0) {
        if (((DAT_00fd76 & 0x1000) == 0) && (DAT_00e6a0 = DAT_00e6a0 + -1, DAT_00e6a0 == 0)) {
          DAT_00fd76 = DAT_00fd76 | 0x1000;
          v_speed_x128 = 0;
          v_vehicle_speed = 0;
          DAT_00e696 = 0;
        }
      }
      else {
        DAT_00fd76 = DAT_00fd76 & 0xefff;
        DAT_00e6a0 = lib_div_u32_u16_rnd_sat(0xf900,0x15,v_speed_pulse_scale);
      }
    }
    else {
      DAT_00e6a0 = lib_div_u32_u16_rnd_sat(0xf900,0x15,v_speed_pulse_scale);
      if ((DAT_00fd76 & 0x1000) == 0) {
        uVar2 = (DAT_00cd4f - 2 & 0xf) << 2;
        uVar3 = (DAT_00cd4f - 3 & 0xf) << 2;
        uVar7 = lib_add_sat_u32(*(undefined2 *)((int3)&v_vss_period_ring + (uint3)uVar2),
                                *(undefined2 *)((int3)&DAT_00f790 + (uint3)uVar2),
                                *(undefined2 *)((int3)&v_vss_period_ring + (uint3)uVar3),
                                *(undefined2 *)((int3)&DAT_00f790 + (uint3)uVar3));
        uVar2 = (DAT_00cd4f - 1 & 0xf) << 2;
        uVar8 = lib_add_sat_u32((&v_vss_period_ring)[(uint3)DAT_00cd4f * 2],
                                (&DAT_00f790)[(uint3)DAT_00cd4f * 2],
                                *(undefined2 *)((int3)&v_vss_period_ring + (uint3)uVar2),
                                *(undefined2 *)((int3)&DAT_00f790 + (uint3)uVar2));
        uVar7 = lib_add_sat_u32((short)uVar8,(short)((uint)uVar8 >> 0x10),(short)uVar7,
                                (short)((uint)uVar7 >> 0x10));
        sVar5 = (short)((uint)uVar7 >> 0x10);
        local_6 = (ushort)uVar7;
        if (sVar5 == 0) {
          local_a = 0xbb00;
          local_8 = 0xa0ee;
          local_e = 0x52a0;
          local_c = 0x157;
        }
        else {
          sVar6 = 0;
          if (sVar5 != 0) {
            sVar6 = LZCOUNT(sVar5);
          }
          bVar1 = 0x10 - (char)sVar6;
          local_6 = sVar5 << sVar6 | local_6 >> (ushort)bVar1;
          local_8 = 0xa0ee >> (ushort)bVar1;
          local_a = 0xbb00;
          uVar2 = (ushort)bVar1;
          if (uVar2 != 0) {
            if (uVar2 < 0x10) {
              local_a = 0xbb00U >> uVar2 | -0x5f12 << 0x10 - uVar2;
            }
            else {
              local_a = 0xa0ee >> uVar2 - 0x10;
            }
          }
          local_a = -0x5f12 << sVar6 | local_a;
          local_c = 0x157 >> (ushort)bVar1;
          local_e = 0x52a0;
          uVar2 = (ushort)bVar1;
          if (uVar2 != 0) {
            if (uVar2 < 0x10) {
              local_e = 0x52a0U >> uVar2 | 0x157 << 0x10 - uVar2;
            }
            else {
              local_e = 0x157 >> uVar2 - 0x10;
            }
          }
          local_e = 0x157 << sVar6 | local_e;
        }
        iVar9 = lib_div_u32_u16_rnd_u32(local_a,local_8,local_6,sVar5);
        uVar4 = lib_div_u32_u16_rnd_sat
                          ((short)(iVar9 << 3),(short)((uint)(iVar9 << 3) >> 0x10),
                           v_speed_pulse_scale >> 6);
        v_speed_x128 = lib_clamp_u16(uVar4,0,0xffff);
        v_vehicle_speed = (byte)(v_speed_x128 >> 7);
        uVar7 = lib_div_u32_u16_rnd_u32(local_e << 3,local_c << 3 | local_e >> 0xd,local_6);
        DAT_00e696 = lib_div_u32_u16_rnd_sat
                               ((short)uVar7,(short)((uint)uVar7 >> 0x10),c_speed_pulses);
      }
      else {
        DAT_00fd76 = DAT_00fd76 & 0xefff;
      }
    }
  }
  else if ((v_flt_active_50 & 0x40) == 0) {
    v_speed_x128 = lib_muldiv_u16_rnd_sat(v_wheel_speed_raw,(ushort)v_tyre_dist_scale << 7,0x42b);
    if (v_speed_x128 >> 7 < 0xff) {
      v_vehicle_speed = (byte)(v_speed_x128 >> 7);
    }
    else {
      v_vehicle_speed = 0xff;
    }
    DAT_00e696 = v_wheel_speed_raw;
  }
  else {
    v_speed_x128 = 0;
    v_vehicle_speed = 0;
  }
  if ((DAT_00fda0 & 8) != 0) {
    v_vehicle_speed = c_vss_fault_speed;
    v_speed_x128 = (ushort)c_vss_fault_speed << 7;
  }
  if ((v_start_gear_flags & 0x80) == 0) {
    v_rpm_per_speed = lib_div_u32_u16_rnd_sat(v_rpm << 8,v_rpm >> 8,v_vehicle_speed);
    v_rpm_per_speed_f = lib_lerp_u16(v_rpm_per_speed_f,v_rpm_per_speed,-1 - c_gear_ratio_filt_k);
  }
  else {
    v_rpm_per_speed_f = 0xffff;
  }
  v_rpm_per_speed_hi = (undefined1)((ushort)v_rpm_per_speed_f >> 8);
  if ((v_trans_mode == '\x01') || (v_trans_mode == '\x02')) {
    if ((DAT_00fd30 & 0x20) == 0) {
      if (v_can_tcu_gear != 0) {
        if ((v_can_tcu_gear == 9) || (v_can_tcu_gear == 10)) goto LAB_0d442a;
        if ((v_can_tcu_gear == 8) || (9 < v_can_tcu_gear)) goto LAB_0d4402;
        v_gear = v_can_tcu_gear;
      }
    }
    else {
LAB_0d4402:
      v_gear = 1;
    }
  }
  else if (v_trans_mode != '\x03') {
    if (((((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) && ((v_drv_flags & 0x2000) != 0)) &&
       (((v_start_gear_flags & 0x20) == 0 || (c_clutch_forces_gear0 == '\0')))) {
      if ((DAT_00fda0 & 8) == 0) {
        if ((DAT_00fd74 & 0x400) == 0) {
          v_gear = lib_step1d_u8_x16(0xa5a4,v_rpm_per_speed_f);
        }
        else {
          v_gear = lib_step1d_u8_x16(0xa5ac,v_rpm_per_speed_f);
        }
      }
      else {
        v_rpm_per_speed_f = 0;
        v_rpm_per_speed_hi = 0;
        v_gear = c_vss_fault_gear;
      }
    }
    else {
LAB_0d442a:
      v_gear = 0;
    }
  }
  v_gear_copy_a = v_gear;
  v_gear_copy_b = v_gear;
  if (v_trans_mode == '\0') goto LAB_0d44b4;
  if ((v_can_flags & 0x40) == 0) {
    v_start_gear_flags = v_start_gear_flags & 0xffbf | v_drv_flags & 0x40;
    goto LAB_0d44b6;
  }
  if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
    if ((v_gear != 0) && ((DAT_00fd30 & 8) == 0)) {
LAB_0d44aa:
      v_start_gear_flags = v_start_gear_flags | 0x40;
      goto LAB_0d44b6;
    }
  }
  else if ((v_trans_mode != '\x02') || (v_can_tcu_gear != 9)) goto LAB_0d44aa;
LAB_0d44b4:
  v_start_gear_flags = v_start_gear_flags & 0xffbf;
LAB_0d44b6:
  drv_engaged_detect();
  if (c_moving_speed < v_vehicle_speed) {
    DAT_00fd76 = DAT_00fd76 | 0x400;
  }
  else {
    DAT_00fd76 = DAT_00fd76 & 0xfbff;
  }
  if (((v_eng_flags & 2) == 0) && ((v_eng_flags2 & 0x10) != 0)) {
    if (v_vss_diag_delay != 0) {
      v_vss_diag_delay = v_vss_diag_delay + -1;
    }
  }
  else {
    v_vss_diag_delay = 300;
  }
  return;
}


/* ---- disassembly ----
0d410c  mov [-r0],r6
0d410e  sub r0,#0xc
0d4112  jnb 0xfd36.0x7,0x0d411a
0d4116  jmpa cc_UC,0x0d432a
0d411a  LAB_0d411a: movb RL1,0xcd4f
0d411e  cmpb RL1,0xcd4e
0d4122  jmpa cc_EQ,0x0d42f0
0d4126  mov r12,#0xf900
0d412a  mov r13,#0x15
0d412e  mov r14,0xd348
0d4132  calls 0x0a4528
0d4136  mov 0xe6a0,r4
0d413a  jnb 0xfd76.0xc,0x0d4144
0d413e  bclr 0xfd76.0xc
0d4140  jmpa cc_UC,0x0d436c
0d4144  LAB_0d4144: movbz r6,0xcd4f
0d4148  sub r6,#0x2
0d414a  and r6,#0xf
0d414e  shl r6,#0x2
0d4150  mov r12,[r6+#0xf78e]
0d4154  mov r13,[r6+#0xf790]
0d4158  movbz r6,0xcd4f
0d415c  sub r6,#0x3
0d415e  and r6,#0xf
0d4162  shl r6,#0x2
0d4164  mov r14,[r6+#0xf78e]
0d4168  mov r15,[r6+#0xf790]
0d416c  calls 0x0a4308
0d4170  mov r6,r4
0d4172  mov [-r0],r5
0d4174  movbz r12,0xcd4f
0d4178  shl r12,#0x2
0d417a  mov r14,r12
0d417c  mov r12,[r14+#0xf78e]
0d4180  mov r13,[r14+#0xf790]
0d4184  movbz r14,0xcd4f
0d4188  sub r14,#0x1
0d418a  and r14,#0xf
0d418e  shl r14,#0x2
0d4190  mov r1,r14
0d4192  mov r14,[r1+#0xf78e]
0d4196  mov r15,[r1+#0xf790]
0d419a  calls 0x0a4308
0d419e  mov r12,r4
0d41a0  mov r13,r5
0d41a2  mov r15,[r0+]
0d41a4  mov r14,r6
0d41a6  calls 0x0a4308
0d41aa  mov [r0+#0x8],r4
0d41ae  mov [r0+#0xa],r5
0d41b2  cmp r5,#0x0
0d41b4  jmpa cc_EQ,0x0d4268
0d41b8  prior r12,r5
0d41ba  mov r6,r12
0d41bc  movbz r12,RL6
0d41be  shl r5,r12
0d41c0  movb RL1,#0x10
0d41c4  subb RL1,RL6
0d41c6  movbz r12,RL1
0d41c8  shr r4,r12
0d41ca  or r5,r4
0d41cc  mov [r0+#0x8],r5
0d41d0  movbz r12,RL1
0d41d2  mov r13,#0xa0ee
0d41d6  shr r13,r12
0d41d8  mov [r0+#0x6],r13
0d41dc  movbz r12,RL6
0d41de  mov r14,#0xa0ee
0d41e2  shl r14,r12
0d41e4  movbz r12,RL1
0d41e6  mov r15,#0xbb00
0d41ea  mov r2,#0xa0ee
0d41ee  or r12,r12
0d41f0  jmpr cc_EQ,0x0d4216
0d41f2  cmp r12,#0x10
0d41f6  jmpr cc_C,0x0d4206
0d41f8  sub r12,#0x10
0d41fc  mov r15,r2
0d41fe  shr r15,r12
0d4200  mov r2,0xff1c
0d4204  jmpr cc_UC,0x0d4216
0d4206  LAB_0d4206: mov r3,r2
0d4208  shr r15,r12
0d420a  shr r2,r12
0d420c  neg r12
0d420e  add r12,#0x10
0d4212  shl r3,r12
0d4214  or r15,r3
0d4216  LAB_0d4216: or r14,r15
0d4218  mov [r0+#0x4],r14
0d421c  movbz r12,RL1
0d421e  mov r15,#0x157
0d4222  shr r15,r12
0d4224  mov [r0+#0x2],r15
0d4228  movbz r6,RL6
0d422a  mov r12,#0x157
0d422e  shl r12,r6
0d4230  movbz r6,RL1
0d4232  mov r1,#0x52a0
0d4236  mov r2,#0x157
0d423a  or r6,r6
0d423c  jmpr cc_EQ,0x0d4262
0d423e  cmp r6,#0x10
0d4242  jmpr cc_C,0x0d4252
0d4244  sub r6,#0x10
0d4248  mov r1,r2
0d424a  shr r1,r6
0d424c  mov r2,0xff1c
0d4250  jmpr cc_UC,0x0d4262
0d4252  LAB_0d4252: mov r3,r2
0d4254  shr r1,r6
0d4256  shr r2,r6
0d4258  neg r6
0d425a  add r6,#0x10
0d425e  shl r3,r6
0d4260  or r1,r3
0d4262  LAB_0d4262: or r12,r1
0d4264  mov [r0],r12
0d4266  jmpr cc_UC,0x0d4286
0d4268  LAB_0d4268: mov r6,#0xbb00
0d426c  mov r12,#0xa0ee
0d4270  mov [r0+#0x4],r6
0d4274  mov [r0+#0x6],r12
0d4278  mov r13,#0x52a0
0d427c  mov r14,#0x157
0d4280  mov [r0],r13
0d4282  mov [r0+#0x2],r14
0d4286  LAB_0d4286: mov r12,[r0+#0x4]
0d428a  mov r13,[r0+#0x6]
0d428e  mov r14,[r0+#0x8]
0d4292  calls 0x0a46ce
0d4296  mov r12,r4
0d4298  mov r13,r5
0d429a  mov r6,r12
0d429c  shl r12,#0x3
0d429e  shl r13,#0x3
0d42a0  shr r6,#0xd
0d42a2  or r13,r6
0d42a4  mov r14,0xd348
0d42a8  shr r14,#0x6
0d42aa  calls 0x0a4528
0d42ae  mov r12,r4
0d42b0  mov r13,#0x0
0d42b2  mov r14,#0xffff
0d42b6  calls 0x0a478a
0d42ba  mov 0xe694,r4
0d42be  shr r4,#0x7
0d42c0  movb 0xcbc6,RL4
0d42c4  mov r12,[r0]
0d42c6  mov r13,[r0+#0x2]
0d42ca  mov r6,r12
0d42cc  shl r12,#0x3
0d42ce  shl r13,#0x3
0d42d0  shr r6,#0xd
0d42d2  or r13,r6
0d42d4  mov r14,[r0+#0x8]
0d42d8  calls 0x0a46ce
0d42dc  mov r12,r4
0d42de  mov r13,r5
0d42e0  movbz r14,0x1d9
0d42e4  calls 0x0a4528
0d42e8  mov 0xe696,r4
0d42ec  jmpa cc_UC,0x0d436c
0d42f0  LAB_0d42f0: jb 0xfda0.0x3,0x0d4312
0d42f4  jb 0xfd76.0xc,0x0d436c
0d42f8  add 0xe6a0,0xff1e
0d42fc  mov r6,0xe6a0
0d4300  jmpr cc_NE,0x0d436c
0d4302  bset 0xfd76.0xc
0d4304  mov 0xe694,0xff1c
0d4308  movb 0xcbc6,0xff1c
0d430c  mov 0xe696,0xff1c
0d4310  jmpr cc_UC,0x0d436c
0d4312  LAB_0d4312: bclr 0xfd76.0xc
0d4314  mov r12,#0xf900
0d4318  mov r13,#0x15
0d431c  mov r14,0xd348
0d4320  calls 0x0a4528
0d4324  mov 0xe6a0,r4
0d4328  jmpr cc_UC,0x0d436c
0d432a  LAB_0d432a: jb 0xfda8.0x6,0x0d4364
0d432e  mov r12,0xd160
0d4332  movbz r13,0xc8b4
0d4336  shl r13,#0x7
0d4338  mov r14,#0x42b
0d433c  calls 0x0a461a
0d4340  mov 0xe694,r4
0d4344  mov r12,r4
0d4346  shr r12,#0x7
0d4348  cmp r12,#0xff
0d434c  jmpr cc_NC,0x0d4356
0d434e  mov r6,r12
0d4350  movb 0xcbc6,RL6
0d4354  jmpr cc_UC,0x0d435a
0d4356  LAB_0d4356: movb 0xcbc6,0xff1e
0d435a  LAB_0d435a: mov r6,0xd160
0d435e  mov 0xe696,r6
0d4362  jmpr cc_UC,0x0d436c
0d4364  LAB_0d4364: mov 0xe694,0xff1c
0d4368  movb 0xcbc6,0xff1c
0d436c  LAB_0d436c: jnb 0xfda0.0x3,0x0d4380
0d4370  movb RL6,0x458
0d4374  movb 0xcbc6,RL6
0d4378  movbz r12,RL6
0d437a  shl r12,#0x7
0d437c  mov 0xe694,r12
0d4380  LAB_0d4380: jnb 0xfdc4.0x7,0x0d438a
0d4384  mov 0xe690,0xff1e
0d4388  jmpr cc_UC,0x0d43bc
0d438a  LAB_0d438a: mov r12,0xe15a
0d438e  mov r13,#0x0
0d4390  mov r6,r12
0d4392  shl r12,#0x8
0d4394  shl r13,#0x8
0d4396  shr r6,#0x8
0d4398  or r13,r6
0d439a  movbz r14,0xcbc6
0d439e  calls 0x0a4528
0d43a2  mov 0xe692,r4
0d43a6  mov r12,0xe690
0d43aa  mov r13,r4
0d43ac  mov r14,#0xffff
0d43b0  sub r14,0x538
0d43b4  calls 0x0a438a
0d43b8  mov 0xe690,r4
0d43bc  LAB_0d43bc: mov r6,0xe690
0d43c0  shr r6,#0x8
0d43c2  movb 0xcbc4,RL6
0d43c6  movb RL1,0xcbba
0d43ca  cmpb RL1,#0x1
0d43cc  jmpr cc_EQ,0x0d43d2
0d43ce  cmpb RL1,#0x2
0d43d0  jmpr cc_NE,0x0d440c
0d43d2  LAB_0d43d2: jb 0xfd30.0x5,0x0d4402
0d43d6  movb RL6,0xc77f
0d43da  jmpa cc_EQ,0x0d446c
0d43de  cmpb RL6,#0x9
0d43e2  jmpr cc_EQ,0x0d442a
0d43e4  cmpb RL6,#0xa
0d43e8  jmpr cc_EQ,0x0d442a
0d43ea  cmpb RL6,#0x8
0d43ee  jmpr cc_EQ,0x0d4402
0d43f0  movb RL6,0xc77f
0d43f4  cmpb RL6,#0x9
0d43f8  jmpr cc_UGT,0x0d4402
0d43fa  movb 0xcbc5,RL6
0d43fe  jmpa cc_UC,0x0d446c
0d4402  LAB_0d4402: movb RL6,#0x1
0d4404  movb 0xcbc5,RL6
0d4408  jmpa cc_UC,0x0d446c
0d440c  LAB_0d440c: movb RL6,0xcbba
0d4410  cmpb RL6,#0x3
0d4412  jmpr cc_EQ,0x0d446c
0d4414  jb 0xfdbe.0x1,0x0d442a
0d4418  jb 0xfdbe.0x0,0x0d442a
0d441c  jnb 0xfd40.0xd,0x0d442a
0d4420  jnb 0xfdc4.0x5,0x0d4430
0d4424  movb RL1,0x48c
0d4428  jmpr cc_EQ,0x0d4430
0d442a  LAB_0d442a: movb 0xcbc5,0xff1c
0d442e  jmpr cc_UC,0x0d446c
0d4430  LAB_0d4430: jb 0xfda0.0x3,0x0d445c
0d4434  jnb 0xfd74.0xa,0x0d444a
0d4438  mov r12,#0xa5ac
0d443c  mov r13,0xe690
0d4440  calls 0x0a4014
0d4444  movb 0xcbc5,RL4
0d4448  jmpr cc_UC,0x0d446c
0d444a  LAB_0d444a: mov r12,#0xa5a4
0d444e  mov r13,0xe690
0d4452  calls 0x0a4014
0d4456  movb 0xcbc5,RL4
0d445a  jmpr cc_UC,0x0d446c
0d445c  LAB_0d445c: mov 0xe690,0xff1c
0d4460  movb 0xcbc4,0xff1c
0d4464  movb RL6,0x1bb
0d4468  movb 0xcbc5,RL6
0d446c  LAB_0d446c: movb RL6,0xcbc5
0d4470  movb 0xcbc2,RL6
0d4474  movb 0xcbc3,RL6
0d4478  movb RL1,0xcbba
0d447c  jmpr cc_EQ,0x0d44b4
0d447e  jnb 0xfd36.0x6,0x0d44ae
0d4482  cmpb RL1,#0x1
0d4484  jmpr cc_EQ,0x0d448a
0d4486  cmpb RL1,#0x3
0d4488  jmpr cc_NE,0x0d4498
0d448a  LAB_0d448a: movb RL6,0xcbc5
0d448e  cmpb RL6,#0x0
0d4490  jmpr cc_ULE,0x0d44b4
0d4492  jb 0xfd30.0x3,0x0d44b4
0d4496  jmpr cc_UC,0x0d44aa
0d4498  LAB_0d4498: movb RL6,0xcbba
0d449c  cmpb RL6,#0x2
0d449e  jmpr cc_NE,0x0d44aa
0d44a0  movb RL1,0xc77f
0d44a4  cmpb RL1,#0x9
0d44a8  jmpr cc_EQ,0x0d44b4
0d44aa  LAB_0d44aa: bset 0xfdc4.0x6
0d44ac  jmpr cc_UC,0x0d44b6
0d44ae  LAB_0d44ae: bmov 0xfdc4.0x6,0xfd40.0x6
0d44b2  jmpr cc_UC,0x0d44b6
0d44b4  LAB_0d44b4: bclr 0xfdc4.0x6
0d44b6  LAB_0d44b6: calls 0x0b505e
0d44ba  movb RL6,0xcbc6
0d44be  cmpb RL6,0x437
0d44c2  jmpr cc_ULE,0x0d44c8
0d44c4  bset 0xfd76.0xa
0d44c6  jmpr cc_UC,0x0d44ca
0d44c8  LAB_0d44c8: bclr 0xfd76.0xa
0d44ca  LAB_0d44ca: jb 0xfdbe.0x1,0x0d44d2
0d44ce  jb 0xfdc2.0x4,0x0d44dc
0d44d2  LAB_0d44d2: mov r6,#0x12c
0d44d6  mov 0xe6b2,r6
0d44da  jmpr cc_UC,0x0d44e6
0d44dc  LAB_0d44dc: mov r6,0xe6b2
0d44e0  jmpr cc_EQ,0x0d44e6
0d44e2  add 0xe6b2,0xff1e
0d44e6  LAB_0d44e6: add r0,#0xc
0d44ea  mov r6,[r0+]
0d44ec  rets
*/
