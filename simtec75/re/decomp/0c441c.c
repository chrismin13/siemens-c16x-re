// lam_o2h_front_ctrl_task @ 0c441c  (660 bytes)

/* WARNING: Removing unreachable block (ram,0x0c4686) */
/* Task 0x27 (1 s) controls B1S1 FRONT heater (state 0xD6C8, V^2-comp duty 0xD6CA, PWM 0xF72A);
   monitored by P0030 (0ca774), P0135 (0da954), P0130 (0c3510/e6/652) */

void lam_o2h_front_ctrl_task(void)

{
  byte bVar1;
  byte bVar2;
  
  if (DAT_0716cb != 0xff) {
    DAT_0716cb = DAT_0716cb + 1;
  }
  if (c_o2h_front_ov_thr < v_ubatt) {
    DAT_0716c8 = 5;
    goto switchD_0c4460_caseD_4;
  }
  switch(DAT_0716c8) {
  case 2:
    if ((v_ped_start_cat_flags & 0x800) != 0) {
      DAT_0716c8 = 1;
      DAT_0716cb = 0;
    }
    break;
  case 3:
    lib_axis_set_a_u8(0xabf,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xac6,0x1c,v_air_charge_pred._1_1_);
    bVar2 = lib_split2d_u8((short)&m_o2h_front_volt_tgt,0x1c);
    if (DAT_0716cc < bVar2) {
      DAT_0716c8 = 4;
    }
    break;
  case 4:
    break;
  case 5:
    if (v_ubatt <= c_o2h_front_ov_thr) {
      DAT_0716cb = 0;
      DAT_0716cc = v_o2h_front_init_volt;
      DAT_0716c8 = 1;
    }
  case 1:
    if (c_o2h_front_dew_tmax < DAT_0716cb) {
      DAT_0716c8 = 3;
    }
    else if ((c_o2h_front_dew_tmin < DAT_0716cb) && ((v_ped_start_cat_flags & 0x800) == 0)) {
switchD_0c4460_default:
      DAT_0716c8 = 2;
    }
    break;
  default:
    goto switchD_0c4460_default;
  }
switchD_0c4460_caseD_4:
  switch(DAT_0716c8) {
  case 0:
    break;
  case 1:
    bVar2 = lib_add_sat_u8(DAT_0716cc,c_o2h_front_ramp_up);
    DAT_0716cc = c_o2h_front_v_max;
    if (v_ubatt <= c_o2h_front_v_max) {
      DAT_0716cc = v_ubatt;
    }
    if (bVar2 <= DAT_0716cc) {
      DAT_0716cc = bVar2;
    }
    break;
  case 2:
    DAT_0716cc = c_o2h_front_v_dew;
    break;
  case 3:
    DAT_0716cc = lib_sub_sat_u8(DAT_0716cc,(undefined1)c_o2h_front_ramp_dn);
    break;
  case 4:
    lib_axis_set_a_u8(0xabf,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xac6,0x1c,v_air_charge_pred._1_1_);
    bVar1 = lib_split2d_u8((short)&m_o2h_front_volt_tgt,0x1c);
    bVar2 = lib_absdiff_u8(bVar1,DAT_0716cc);
    if (c_o2h_front_slew < bVar2) {
      if (DAT_0716cc < bVar1) {
        bVar1 = lib_add_sat_u8(DAT_0716cc,c_o2h_front_slew);
      }
      else {
        bVar1 = lib_sub_sat_u8(DAT_0716cc,c_o2h_front_slew);
      }
    }
    DAT_0716cb = 0;
    DAT_0716cc = bVar1;
    break;
  case 5:
    DAT_0716cb = 0;
    DAT_0716cc = c_o2h_front_v_ov;
    break;
  default:
    DAT_0716c8 = 2;
  }
  if ((byte)PTR_DAT_0716ce == 0) {
    if (c_o2h_front_v_hi_thr < DAT_0716cc) {
      if (DAT_0716cd < c_o2h_front_hi_deb) {
        DAT_0716cd = DAT_0716cd + 1;
      }
      else {
        PTR_DAT_0716ce._0_1_ = 1;
        DAT_0716cd = 0;
        DAT_0716cc = c_o2h_front_v_clamp;
      }
    }
    else {
      DAT_0716cd = 0;
    }
  }
  else if ((byte)PTR_DAT_0716ce < c_o2h_front_hi_hold) {
    PTR_DAT_0716ce._0_1_ = (byte)PTR_DAT_0716ce + 1;
    if (c_o2h_front_v_clamp <= DAT_0716cc) {
      DAT_0716cc = c_o2h_front_v_clamp;
    }
  }
  else {
    PTR_DAT_0716ce._0_1_ = 0;
  }
  DAT_0716ca = lib_div_shl8_sat_u8((ushort)DAT_0716cc * (ushort)DAT_0716cc,
                                   (ushort)v_ubatt * (ushort)v_ubatt);
  DAT_0716ca = lib_add_u8_s8_sat_u8(DAT_0716ca,(short)c_o2h_front_duty_ofs);
  if ((DAT_00fd48 & 0x4000) == 0) {
    v_o2h_front_pwm_out = (undefined2)((uint)v_o2h_front_duty * 4800000 >> 0x10);
  }
  return;
}


/* ---- disassembly ----
0c441c  mov [-r0],r9
0c441e  mov [-r0],r8
0c4420  mov [-r0],r7
0c4422  mov [-r0],r6
0c4424  movb RL7,#0x0
0c4426  LAB_0c4426: mov r8,#0xd6c8
0c442a  mov r9,r8
0c442c  add r9,#0x3
0c442e  movb RL6,[r9]
0c4430  cmpb RL6,#0xff
0c4434  jmpr cc_NC,0x0c443c
0c4436  movb RL6,[r9]
0c4438  addb RL6,#0x1
0c443a  movb [r9],RL6
0c443c  LAB_0c443c: movb RL6,0xcd3a
0c4440  cmpb RL6,0x423
0c4444  jmpr cc_ULE,0x0c444e
0c4446  mov r6,#0x5
0c4448  mov [r8],r6
0c444a  jmpa cc_UC,0x0c44e6
0c444e  LAB_0c444e: mov r6,[r8]
0c4450  sub r6,#0x1
0c4452  cmp r6,#0x4
0c4454  jmpa cc_UGT,0x0c44e2
0c4458  shl r6,#0x1
0c445a  add r6,#0x9dd6
0c445e  mov r6,[r6]
0c4460  switchD: jmpi cc_UC,[r6]
0c4462  caseD_5: movb RL6,0xcd3a
0c4466  cmpb RL6,0x423
0c446a  jmpr cc_UGT,0x0c447c
0c446c  movb RL6,#0x0
0c446e  movb [r9],RL6
0c4470  movb RL1,0xca7f
0c4474  movb [r8+#0x4],RL1
0c4478  mov r12,#0x1
0c447a  mov [r8],r12
0c447c  caseD_1: movb RL6,[r9]
0c447e  cmpb RL6,0x31b
0c4482  jmpr cc_ULE,0x0c448a
0c4484  mov r6,#0x3
0c4486  mov [r8],r6
0c4488  jmpr cc_UC,0x0c44e6
0c448a  LAB_0c448a: movb RL6,[r9]
0c448c  cmpb RL6,0x31c
0c4490  jmpr cc_ULE,0x0c44e6
0c4492  jb 0xfd66.0xb,0x0c44e6
0c4496  jmpr cc_UC,0x0c44e2
0c4498  caseD_2: jnb 0xfd66.0xb,0x0c44e6
0c449c  mov r6,#0x1
0c449e  mov [r8],r6
0c44a0  movb RL1,#0x0
0c44a2  movb [r9],RL1
0c44a4  jmpr cc_UC,0x0c44e6
0c44a6  caseD_3: mov r12,#0xabf
0c44aa  mov r13,#0x1c
0c44ae  movbz r14,0xcada
0c44b2  calls 0x0a3002
0c44b6  mov r12,#0xac6
0c44ba  mov r13,#0x1c
0c44be  movbz r14,0xd6df
0c44c2  calls 0x0a3058
0c44c6  mov r12,#0x38b9
0c44ca  mov r13,#0x1c
0c44ce  calls 0x0a31d8
0c44d2  movb RL6,RL4
0c44d4  movb RL1,[r8+#0x4]
0c44d8  cmpb RL1,RL6
0c44da  jmpr cc_NC,0x0c44e6
0c44dc  mov r6,#0x4
0c44de  mov [r8],r6
0c44e0  jmpr cc_UC,0x0c44e6
0c44e2  default: mov r6,#0x2
0c44e4  mov [r8],r6
0c44e6  caseD_4: mov r6,[r8]
0c44e8  cmp r6,#0x5
0c44ea  default: jmpa cc_UGT,0x0c45d8
0c44ee  shl r6,#0x1
0c44f0  add r6,#0x9de0
0c44f4  mov r6,[r6]
0c44f6  switchD: jmpi cc_UC,[r6]
0c44f8  caseD_5: movb RL6,#0x0
0c44fa  movb [r9],RL6
0c44fc  movb RL1,0x3ea
0c4500  movb [r8+#0x4],RL1
0c4504  jmpa cc_UC,0x0c45dc
0c4508  caseD_1: movb RL6,[r8+#0x4]
0c450c  movbz r12,RL6
0c450e  movbz r13,0x1da
0c4512  calls 0x0a42ce
0c4516  movb [r8+#0x4],RL4
0c451a  movb RL1,0x3e9
0c451e  cmpb RL1,0xcd3a
0c4522  jmpr cc_NC,0x0c452a
0c4524  movb RL1,0x3e9
0c4528  jmpr cc_UC,0x0c452e
0c452a  LAB_0c452a: movb RL1,0xcd3a
0c452e  LAB_0c452e: movb RL6,RL1
0c4530  movb RL1,[r8+#0x4]
0c4534  cmpb RL1,RL6
0c4536  jmpa cc_ULE,0x0c45dc
0c453a  movb [r8+#0x4],RL6
0c453e  jmpa cc_UC,0x0c45dc
0c4542  caseD_2: movb RL6,0x3ec
0c4546  movb [r8+#0x4],RL6
0c454a  jmpa cc_UC,0x0c45dc
0c454e  caseD_3: movb RL6,[r8+#0x4]
0c4552  movbz r12,RL6
0c4554  movbz r13,0x157
0c4558  calls 0x0a4e94
0c455c  movb [r8+#0x4],RL4
0c4560  jmpa cc_UC,0x0c45dc
0c4564  caseD_4: mov r12,#0xabf
0c4568  mov r13,#0x1c
0c456c  movbz r14,0xcada
0c4570  calls 0x0a3002
0c4574  mov r12,#0xac6
0c4578  mov r13,#0x1c
0c457c  movbz r14,0xd6df
0c4580  calls 0x0a3058
0c4584  mov r12,#0x38b9
0c4588  mov r13,#0x1c
0c458c  calls 0x0a31d8
0c4590  movb RL6,RL4
0c4592  movbz r12,RL6
0c4594  movb RL1,[r8+#0x4]
0c4598  movbz r13,RL1
0c459a  calls 0x0a4e82
0c459e  cmpb RL4,0x3e7
0c45a2  jmpr cc_ULE,0x0c45ce
0c45a4  movb RL1,[r8+#0x4]
0c45a8  cmpb RL1,RL6
0c45aa  jmpr cc_C,0x0c45be
0c45ac  movb RL1,[r8+#0x4]
0c45b0  movbz r12,RL1
0c45b2  movbz r13,0x3e7
0c45b6  calls 0x0a4e94
0c45ba  movb RL6,RL4
0c45bc  jmpr cc_UC,0x0c45ce
0c45be  LAB_0c45be: movb RL1,[r8+#0x4]
0c45c2  movbz r12,RL1
0c45c4  movbz r13,0x3e7
0c45c8  calls 0x0a42ce
0c45cc  movb RL6,RL4
0c45ce  LAB_0c45ce: movb [r8+#0x4],RL6
0c45d2  movb RL6,#0x0
0c45d4  movb [r9],RL6
0c45d6  jmpr cc_UC,0x0c45dc
0c45d8  LAB_0c45d8: mov r9,#0x2
0c45da  mov [r8],r9
0c45dc  caseD_0: mov r12,r8
0c45de  add r12,#0x6
0c45e0  movb RL6,[r12]
0c45e2  jmpr cc_EQ,0x0c4612
0c45e4  movb RL6,[r12]
0c45e6  cmpb RL6,0x31d
0c45ea  jmpr cc_NC,0x0c460c
0c45ec  movb RL6,[r12]
0c45ee  addb RL6,#0x1
0c45f0  movb [r12],RL6
0c45f2  movb RL6,[r8+#0x4]
0c45f6  cmpb RL6,0x3e8
0c45fa  jmpr cc_NC,0x0c4602
0c45fc  movb RL6,[r8+#0x4]
0c4600  jmpr cc_UC,0x0c4606
0c4602  LAB_0c4602: movb RL6,0x3e8
0c4606  LAB_0c4606: movb [r8+#0x4],RL6
0c460a  jmpr cc_UC,0x0c4648
0c460c  LAB_0c460c: movb RL6,#0x0
0c460e  movb [r12],RL6
0c4610  jmpr cc_UC,0x0c4648
0c4612  LAB_0c4612: mov r14,r8
0c4614  add r14,#0x4
0c4616  movb RL6,[r14]
0c4618  cmpb RL6,0x3eb
0c461c  jmpr cc_ULE,0x0c4642
0c461e  mov r13,r8
0c4620  add r13,#0x5
0c4622  movb RL6,[r13]
0c4624  cmpb RL6,0x31e
0c4628  jmpr cc_NC,0x0c4632
0c462a  movb RL6,[r13]
0c462c  addb RL6,#0x1
0c462e  movb [r13],RL6
0c4630  jmpr cc_UC,0x0c4648
0c4632  LAB_0c4632: movb RL6,[r12]
0c4634  addb RL6,#0x1
0c4636  movb [r12],RL6
0c4638  movb RL6,#0x0
0c463a  movb [r13],RL6
0c463c  movb [r14],0x3e8
0c4640  jmpr cc_UC,0x0c4648
0c4642  LAB_0c4642: movb RL6,#0x0
0c4644  movb [r8+#0x5],RL6
0c4648  LAB_0c4648: movb RL6,[r8+#0x4]
0c464c  movbz r9,RL6
0c464e  movb RL6,[r8+#0x4]
0c4652  movbz r6,RL6
0c4654  mul r9,r6
0c4656  mov r12,0xfe0e
0c465a  movbz r9,0xcd3a
0c465e  movbz r6,0xcd3a
0c4662  mul r9,r6
0c4664  mov r13,0xfe0e
0c4668  calls 0x0a44e6
0c466c  mov r12,r8
0c466e  add r12,#0x2
0c4670  movb [r12],RL4
0c4672  mov r8,r12
0c4674  movb RL6,[r8]
0c4676  movbz r12,RL6
0c4678  movbs r13,0xa1
0c467c  calls 0x0a42b0
0c4680  movb [r8],RL4
0c4682  addb RL7,#0x1
0c4684  cmpb RL7,#0x1
0c4686  jmpa cc_C,0x0c4426
0c468a  jb 0xfd48.0xe,0x0c46a6
0c468e  mov r8,#0x493e
0c4692  movbz r6,0xd6ca
0c4696  shl r6,#0x8
0c4698  mulu r8,r6
0c469a  mov r8,0xfe0c
0c469e  mov r9,0xff1c
0c46a2  mov 0xf72a,r8
0c46a6  LAB_0c46a6: mov r6,[r0+]
0c46a8  mov r7,[r0+]
0c46aa  mov r8,[r0+]
0c46ac  mov r9,[r0+]
0c46ae  rets
*/
