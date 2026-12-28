// lam_o2h_rear_ctrl_task @ 0c407a  (646 bytes)

/* Controls B1S2 REAR heater (state 0xF56E, duty 0xF570, PWM 0xF72C, resistance PI on 0xF52A vs
   0x706BE=4096); monitored by P0036 (0ca8f0) and P0141 (0dace2) */

void lam_o2h_rear_ctrl_task(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  
  if ((v_air_flags & 4) == 0) goto LAB_0c42f4;
  if (c_o2h_rear_ov_thr < v_ubatt) {
    DAT_07356e = 5;
  }
  else if (DAT_07356e == 0) {
LAB_0c40ea:
    DAT_07356e = 2;
  }
  else if (DAT_07356e == 1) {
    if ((v_ped_start_cat_flags & 0x1000) != 0) goto LAB_0c40ea;
  }
  else {
    if (DAT_07356e == 5) {
      if (v_ubatt <= c_o2h_rear_ov_thr) {
        DAT_073571 = 0;
        DAT_07356e = 2;
      }
    }
    else if (DAT_07356e != 2) goto LAB_0c40ee;
    if ((DAT_07352a < c_o2h_rear_res_ready) || (DAT_073571 == c_o2h_rear_heatup_tmax)) {
      DAT_07356e = 3;
    }
  }
LAB_0c40ee:
  if ((DAT_07356e == 3) || (DAT_07356e == 4)) {
    DAT_073576 = lib_sub_u16_sat_s16(c_o2h_rear_res_tgt,DAT_07352a);
  }
  else if (DAT_07356e == 5) {
    DAT_073576 = 0;
  }
  bVar1 = c_o2h_rear_duty_fc;
  if (((v_eng_flags & 0x10) == 0) && ((v_eng_flags & 0x20) == 0)) {
    lib_axis_set_a_u8(0xa9c,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xaa3,0x1c,v_air_charge_pred._1_1_);
    bVar1 = lib_split2d_u8((short)&m_o2h_rear_ff_duty,0x1c);
  }
  bVar3 = DAT_073570;
  switch(DAT_07356e) {
  case 0:
  case 1:
    v_o2h_rear_duty = 0;
    break;
  case 2:
    if (c_o2h_rear_heatup_t3 < DAT_073571) {
      DAT_073570 = 0xff;
    }
    else if (c_o2h_rear_heatup_t2 < DAT_073571) {
      DAT_073570 = c_o2h_rear_duty_s2;
    }
    else if (c_o2h_rear_heatup_t1 < DAT_073571) {
      DAT_073570 = c_o2h_rear_duty_s1;
    }
    else {
      DAT_073570 = c_o2h_rear_duty_s0;
    }
    DAT_073571 = DAT_073571 + 1;
    bVar3 = DAT_073570;
    break;
  case 3:
    bVar3 = lib_absdiff_u8(bVar1,DAT_073570);
    if (c_o2h_rear_slew < bVar3) {
LAB_0c428c:
      if (bVar1 < DAT_073570) {
        bVar3 = lib_sub_sat_u8(DAT_073570,c_o2h_rear_slew);
      }
      else {
        bVar3 = lib_add_sat_u8(DAT_073570,c_o2h_rear_slew);
      }
    }
    else {
      DAT_07356e = 4;
      DAT_073574 = 0x8000;
      DAT_073572 = 0;
      bVar3 = bVar1;
    }
    break;
  case 4:
    lib_axis_set_a_u16((short)&ax_lam_o2h_rear_ctrl_task_7104c,0x1c,DAT_073576 + -0x8000);
    sVar4 = lib_split1d_u16((short)&m_o2h_rear_pi_step,0x1c);
    DAT_073574 = lib_add_u16_s16_sat_u16(DAT_073574,sVar4 + -0x8000);
    uVar5 = c_o2h_rear_pi_max;
    if ((c_o2h_rear_pi_max <= DAT_073574) ||
       (uVar5 = c_o2h_rear_pi_min, DAT_073574 <= c_o2h_rear_pi_min)) {
      v_air_flags = v_air_flags | 2;
      DAT_073574 = uVar5;
    }
    if ((v_air_flags & 2) == 0) {
      PSW = PSW & 0xffbf;
    }
    else {
      v_air_flags = v_air_flags & 0xfffd;
      PSW = PSW | 0x40;
    }
    if ((PSW & 0x40) == 0) {
      DAT_073572 = 0;
    }
    else if (DAT_073572 < c_o2h_rear_sat_tmr) {
      DAT_073572 = DAT_073572 + 1;
    }
    else {
      DAT_073574 = 0x8000;
    }
    uVar5 = lib_mul_u16_shr15_sat(DAT_073574,(ushort)bVar1 << 8);
    bVar1 = lib_add_u8_s8_sat_u8(uVar5 >> 8,(short)c_o2h_rear_duty_ofs);
    bVar2 = lib_absdiff_u8(bVar1,DAT_073570);
    bVar3 = bVar1;
    if (c_o2h_rear_slew < bVar2) goto LAB_0c428c;
    break;
  case 5:
    DAT_073570 = c_o2h_rear_ov_duty;
    bVar3 = DAT_073570;
  }
  DAT_073570 = bVar3;
  if (((DAT_00fd48 & 0x4000) == 0) && ((v_air_flags & 4) != 0)) {
    v_o2h_rear_pwm_out = (undefined2)((uint)DAT_073570 * 4800000 >> 0x10);
  }
LAB_0c42f4:
  v_air_flags = v_air_flags & 0xfffb | ((v_air_flags & 4) >> 2 ^ 1) << 2;
  return;
}


/* ---- disassembly ----
0c407a  mov [-r0],r9
0c407c  mov [-r0],r8
0c407e  mov [-r0],r6
0c4080  mov r9,#0xf460
0c4084  jb 0xfd54.0x2,0x0c408c
0c4088  jmpa cc_UC,0x0c42f4
0c408c  LAB_0c408c: movb RL1,0xcd3a
0c4090  cmpb RL1,0x40a
0c4094  jmpr cc_ULE,0x0c409e
0c4096  mov r12,#0x5
0c4098  mov [r9+#0x10e],r12
0c409c  jmpr cc_UC,0x0c40ee
0c409e  LAB_0c409e: mov r12,r9
0c40a0  add r12,#0x10e
0c40a4  mov r8,[r12]
0c40a6  jmpr cc_EQ,0x0c40ea
0c40a8  cmp r8,#0x1
0c40aa  jmpr cc_EQ,0x0c40b6
0c40ac  cmp r8,#0x5
0c40ae  jmpr cc_EQ,0x0c40bc
0c40b0  cmp r8,#0x2
0c40b2  jmpr cc_EQ,0x0c40d0
0c40b4  jmpr cc_UC,0x0c40ee
0c40b6  LAB_0c40b6: jnb 0xfd66.0xc,0x0c40ee
0c40ba  jmpr cc_UC,0x0c40ea
0c40bc  LAB_0c40bc: movb RL6,0xcd3a
0c40c0  cmpb RL6,0x40a
0c40c4  jmpr cc_UGT,0x0c40d0
0c40c6  movb RL6,#0x0
0c40c8  movb [r9+#0x111],RL6
0c40cc  mov r8,#0x2
0c40ce  mov [r12],r8
0c40d0  LAB_0c40d0: mov r8,[r9+#0xca]
0c40d4  cmp r8,0x6bc
0c40d8  jmpr cc_C,0x0c40e4
0c40da  movb RL6,[r9+#0x111]
0c40de  cmpb RL6,0x31a
0c40e2  jmpr cc_NE,0x0c40ee
0c40e4  LAB_0c40e4: mov r8,#0x3
0c40e6  mov [r12],r8
0c40e8  jmpr cc_UC,0x0c40ee
0c40ea  LAB_0c40ea: mov r8,#0x2
0c40ec  mov [r12],r8
0c40ee  LAB_0c40ee: mov r8,r9
0c40f0  add r8,#0x10e
0c40f4  mov r6,[r8]
0c40f6  cmp r6,#0x3
0c40f8  jmpr cc_EQ,0x0c410a
0c40fa  cmp r6,#0x4
0c40fc  jmpr cc_EQ,0x0c410a
0c40fe  cmp r6,#0x5
0c4100  jmpr cc_NE,0x0c411a
0c4102  mov r6,#0x0
0c4104  mov [r9+#0x116],r6
0c4108  jmpr cc_UC,0x0c411a
0c410a  LAB_0c410a: mov r12,0x6be
0c410e  mov r13,[r9+#0xca]
0c4112  calls 0x0a4e66
0c4116  mov [r9+#0x116],r4
0c411a  LAB_0c411a: jb 0xfdbe.0x4,0x0c4152
0c411e  jb 0xfdbe.0x5,0x0c4152
0c4122  mov r12,#0xa9c
0c4126  mov r13,#0x1c
0c412a  movbz r14,0xcada
0c412e  calls 0x0a3002
0c4132  mov r12,#0xaa3
0c4136  mov r13,#0x1c
0c413a  movbz r14,0xd6df
0c413e  calls 0x0a3058
0c4142  mov r12,#0x3267
0c4146  mov r13,#0x1c
0c414a  calls 0x0a31d8
0c414e  movb RL6,RL4
0c4150  jmpr cc_UC,0x0c4156
0c4152  LAB_0c4152: movb RL6,0x1fc
0c4156  LAB_0c4156: mov r12,[r8]
0c4158  cmp r12,#0x5
0c415a  jmpa cc_UGT,0x0c42d0
0c415e  shl r12,#0x1
0c4160  add r12,#0x9dca
0c4164  mov r12,[r12]
0c4166  switchD: jmpi cc_UC,[r12]
0c4168  caseD_2: mov r12,r9
0c416a  add r12,#0x111
0c416e  movb RL6,[r12]
0c4170  cmpb RL6,0x319
0c4174  jmpr cc_ULE,0x0c4180
0c4176  movb RL6,#0xff
0c417a  movb [r9+#0x110],RL6
0c417e  jmpr cc_UC,0x0c41ac
0c4180  LAB_0c4180: movb RL6,[r12]
0c4182  cmpb RL6,0x318
0c4186  jmpr cc_ULE,0x0c4192
0c4188  movb RL6,0x1fb
0c418c  movb [r9+#0x110],RL6
0c4190  jmpr cc_UC,0x0c41ac
0c4192  LAB_0c4192: movb RL6,[r12]
0c4194  cmpb RL6,0x317
0c4198  jmpr cc_ULE,0x0c41a4
0c419a  movb RL6,0x1fa
0c419e  movb [r9+#0x110],RL6
0c41a2  jmpr cc_UC,0x0c41ac
0c41a4  LAB_0c41a4: movb RL6,0x1f9
0c41a8  movb [r9+#0x110],RL6
0c41ac  LAB_0c41ac: movb RL6,[r12]
0c41ae  addb RL6,#0x1
0c41b0  movb [r12],RL6
0c41b2  jmpa cc_UC,0x0c42d0
0c41b6  caseD_3: movbz r12,RL6
0c41b8  movb RL1,[r9+#0x110]
0c41bc  movbz r13,RL1
0c41be  calls 0x0a4e82
0c41c2  cmpb RL4,0x1f7
0c41c6  jmpa cc_UGT,0x0c428c
0c41ca  movb [r9+#0x110],RL6
0c41ce  mov r6,#0x4
0c41d0  mov [r8],r6
0c41d2  mov r8,#0x8000
0c41d6  mov [r9+#0x114],r8
0c41da  movb RL1,#0x0
0c41dc  movb [r9+#0x112],RL1
0c41e0  jmpa cc_UC,0x0c42d0
0c41e4  caseD_4: mov r12,#0x104c
0c41e8  mov r13,#0x1c
0c41ec  mov r14,[r9+#0x116]
0c41f0  add r14,#0x8000
0c41f4  calls 0x0a30b6
0c41f8  mov r12,#0x1b40
0c41fc  mov r13,#0x1c
0c4200  calls 0x0a31a0
0c4204  mov r13,r4
0c4206  add r13,#0x8000
0c420a  mov r12,[r9+#0x114]
0c420e  calls 0x0a42f4
0c4212  mov r8,r4
0c4214  cmp r8,0x5a2
0c4218  jmpr cc_C,0x0c4220
0c421a  mov r8,0x5a2
0c421e  jmpr cc_UC,0x0c422a
0c4220  LAB_0c4220: cmp r8,0x5a4
0c4224  jmpr cc_UGT,0x0c422c
0c4226  mov r8,0x5a4
0c422a  LAB_0c422a: bset 0xfd54.0x1
0c422c  LAB_0c422c: bset 0xff10.0x6
0c422e  jbc 0xfd54.0x1,0x0c4234
0c4232  bclr 0xff10.0x6
0c4234  LAB_0c4234: jnb 0xff10.0x6,0x0c4254
0c4238  mov r12,r9
0c423a  add r12,#0x112
0c423e  movb RL1,[r12]
0c4240  cmpb RL1,0x31f
0c4244  jmpr cc_C,0x0c424c
0c4246  mov r8,#0x8000
0c424a  jmpr cc_UC,0x0c425a
0c424c  LAB_0c424c: movb RL1,[r12]
0c424e  addb RL1,#0x1
0c4250  movb [r12],RL1
0c4252  jmpr cc_UC,0x0c425a
0c4254  LAB_0c4254: movb RL1,#0x0
0c4256  movb [r9+#0x112],RL1
0c425a  LAB_0c425a: mov [r9+#0x114],r8
0c425e  mov r12,[r9+#0x114]
0c4262  movbz r13,RL6
0c4264  shl r13,#0x8
0c4266  calls 0x0a4b7c
0c426a  mov r8,r4
0c426c  mov r12,r8
0c426e  shr r12,#0x8
0c4270  movbs r13,0xa2
0c4274  calls 0x0a42b0
0c4278  movb RL6,RL4
0c427a  movbz r12,RL6
0c427c  movb RL1,[r9+#0x110]
0c4280  movbz r13,RL1
0c4282  calls 0x0a4e82
0c4286  cmpb RL4,0x1f7
0c428a  jmpr cc_ULE,0x0c42bc
0c428c  LAB_0c428c: mov r12,r9
0c428e  add r12,#0x110
0c4292  movb RL1,[r12]
0c4294  cmpb RL1,RL6
0c4296  jmpr cc_ULE,0x0c42aa
0c4298  mov r8,r12
0c429a  movb RL6,[r8]
0c429c  movbz r12,RL6
0c429e  movbz r13,0x1f7
0c42a2  calls 0x0a4e94
0c42a6  movb [r8],RL4
0c42a8  jmpr cc_UC,0x0c42d0
0c42aa  LAB_0c42aa: mov r8,r12
0c42ac  movb RL6,[r8]
0c42ae  movbz r12,RL6
0c42b0  movbz r13,0x1f7
0c42b4  calls 0x0a42ce
0c42b8  movb [r8],RL4
0c42ba  jmpr cc_UC,0x0c42d0
0c42bc  LAB_0c42bc: movb [r9+#0x110],RL6
0c42c0  jmpr cc_UC,0x0c42d0
0c42c2  caseD_5: movb RL6,0x1f8
0c42c6  movb [r9+#0x110],RL6
0c42ca  jmpr cc_UC,0x0c42d0
0c42cc  caseD_0: movb 0xf570,0xff1c
0c42d0  default: jb 0xfd48.0xe,0x0c42f4
0c42d4  jnb 0xfd54.0x2,0x0c42f4
0c42d8  mov r8,#0x493e
0c42dc  movb RL1,[r9+#0x110]
0c42e0  movbz r9,RL1
0c42e2  shl r9,#0x8
0c42e4  mulu r8,r9
0c42e6  mov r6,0xfe0c
0c42ea  mov r8,r6
0c42ec  mov r6,0xff1c
0c42f0  mov 0xf72c,r8
0c42f4  LAB_0c42f4: bxor 0xfd54.0x2,0xfd1e.0x0
0c42f8  mov r6,[r0+]
0c42fa  mov r8,[r0+]
0c42fc  mov r9,[r0+]
0c42fe  rets
*/
