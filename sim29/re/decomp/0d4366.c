// fuel_eoi_angle_calc @ 0d4366  (532 bytes)

/* 10 ms/segment (0d3c3a/0d3ca2) End-Of-Injection (EOI) crank-angle calculator: base RPM x ti map
   0xFC824 compensated by intake/exhaust VVT cam phases 0xCB92/0xCCA8 (map 0xFC86A) & cold rev corr
   0xFC864, converts 0..100 -> 0..60 crank teeth */

void fuel_eoi_angle_calc(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  short sVar7;
  
  uVar4 = DAT_00fd74;
  if ((uVar4 & 0x80) == 0) {
    uVar3 = v_cam_in_angle_act;
    DAT_00e31d = uVar3;
    uVar3 = v_cam_in_angle_act;
    lib_axis_set_a_u8(0xd3,0x3d,uVar3);
    uVar3 = v_cam_ex_angle_act;
    lib_axis_set_b_u8(0xca,0x3d,uVar3);
    uVar4 = lib_split2d_u8(0x86a,0x3f);
    DAT_00d2b0 = (uVar4 & 0xff) - 0x3c;
    bVar1 = v_ect;
    if ((bVar1 < DAT_0f1f5e) && (uVar4 = v_mon_flags_fd2c, (uVar4 & 0x2000) != 0)) {
      uVar6 = v_eng_sync_seg_cnt;
      lib_axis_set_a_u16(0x184,0x3d,uVar6);
      cVar2 = lib_split1d_u8(0x864,0x3f);
      DAT_00e31e = cVar2 + -0x80;
    }
    else {
      DAT_00e31e = 0;
    }
    uVar4 = v_eng_state_flags;
    if ((uVar4 & 0x200) == 0) {
      uVar4 = v_sys_cfg_flags;
      if ((uVar4 & 0x80) == 0) {
        uVar4 = (ushort)c_cam_in_park;
        bVar1 = DAT_00e31d;
        uVar3 = v_rpm_u8;
        lib_axis_set_a_u8(0x127a,0x3d,uVar3);
        uVar6 = v_fuel_ti_final;
        lib_axis_set_b_u16((short)&m_fuel_vid_run_a_mt_data,0x3d,uVar6);
        uVar3 = lib_split2d_u8(0x824,0x3f);
        uVar5 = lib_sub_sat_s16(uVar3,(short)(uVar4 - bVar1) >> 4);
        uVar6 = DAT_00d2b0;
        cVar2 = DAT_00e31e;
        uVar6 = lib_add3_sat_s16(uVar6,(short)DAT_0f1dd3,(short)cVar2);
        sVar7 = lib_add_sat_s16(uVar5,uVar6);
        if (sVar7 < 0) {
          DAT_00d2b3 = 0;
        }
        else if (sVar7 < 0x65) {
          DAT_00d2b3 = (char)sVar7;
        }
        else {
          DAT_00d2b3 = 100;
        }
      }
      else {
        uVar3 = lib_add_u8_s8_sat_u8(DAT_0f1dd4,(short)DAT_0f1dd3);
        uVar3 = lib_clamp_u8(uVar3,0,100);
        DAT_00d2b3 = uVar3;
      }
    }
    else {
      uVar6 = v_fuel_ti_final;
      lib_axis_set_a_u16(0xbfc,0x3d,uVar6);
      uVar3 = v_rpm_u8;
      lib_axis_set_b_u8(0x642,0x3d,uVar3);
      uVar3 = lib_split2d_u8(0x8aa,0x3f);
      sVar7 = lib_add_sat_s16(uVar3,(short)DAT_0f1dd3);
      if (sVar7 < 0) {
        DAT_00d2b3 = 0;
      }
      else if (sVar7 < 0x65) {
        DAT_00d2b3 = (char)sVar7;
      }
      else {
        DAT_00d2b3 = 100;
      }
    }
    bVar1 = DAT_00d2b3;
    v_inj_start_tooth =
         (char)((uint)bVar1 * 0x999a >> 0x10) + (0x7fff < (ushort)((uint)bVar1 * 0x999a));
    bVar1 = v_rpm_u8;
    if (DAT_0f1ce4 < bVar1) {
      DAT_00d2b2 = 0x28;
    }
    else {
      uVar3 = v_rpm_u8;
      lib_axis_set_a_u8(0x127a,0x3d,uVar3);
      uVar3 = lib_split1d_u8(0x3c1a,0x3d);
      uVar3 = lib_clamp_u8(uVar3,0,0x28);
      DAT_00d2b2 = uVar3;
    }
    bVar1 = DAT_00d2b2;
    DAT_00f554 = (char)((uint)bVar1 * 0x999a >> 0x10) + (0x7fff < (ushort)((uint)bVar1 * 0x999a));
  }
  return;
}


/* ---- disassembly ----
0d4366  mov [-r0],r9
0d4368  mov [-r0],r8
0d436a  mov [-r0],r6
0d436c  jnb 0xfd74.0x7,0x0d4374
0d4370  jmpa cc_UC,0x0d4572
0d4374  LAB_0d4374: movb RL4,0xcb92
0d4378  movb 0xe31d,RL4
0d437c  mov r12,#0xd3
0d4380  mov r13,#0x3d
0d4384  movbz r14,0xcb92
0d4388  calls 0x0973ea
0d438c  mov r12,#0xca
0d4390  mov r13,#0x3d
0d4394  movbz r14,0xcca8
0d4398  calls 0x09738c
0d439c  mov r12,#0x86a
0d43a0  mov r13,#0x3f
0d43a4  calls 0x097624
0d43a8  movbz r4,RL4
0d43aa  sub r4,#0x3c
0d43ae  mov 0xd2b0,r4
0d43b2  movb RL4,0xe30e
0d43b6  cmpb RL4,0x1f5e
0d43ba  jmpr cc_NC,0x0d43e6
0d43bc  jnb 0xfd2c.0xd,0x0d43e6
0d43c0  mov r12,#0x184
0d43c4  mov r13,#0x3d
0d43c8  mov r14,0xc92c
0d43cc  calls 0x09749e
0d43d0  mov r12,#0x864
0d43d4  mov r13,#0x3f
0d43d8  calls 0x0975ec
0d43dc  subb RL4,#0x80
0d43e0  movb 0xe31e,RL4
0d43e4  jmpr cc_UC,0x0d43ea
0d43e6  LAB_0d43e6: movb 0xe31e,0xff1c
0d43ea  LAB_0d43ea: jnb 0xfd30.0x9,0x0d444a
0d43ee  mov r12,#0xbfc
0d43f2  mov r13,#0x3d
0d43f6  mov r14,0xd2a6
0d43fa  calls 0x09749e
0d43fe  mov r12,#0x642
0d4402  mov r13,#0x3d
0d4406  movbz r14,0xe2c0
0d440a  calls 0x09738c
0d440e  mov r12,#0x8aa
0d4412  mov r13,#0x3f
0d4416  calls 0x097624
0d441a  movbz r9,RL4
0d441c  mov r12,r9
0d441e  movbs r13,0x1dd3
0d4422  calls 0x0984b2
0d4426  mov r8,r4
0d4428  cmp r8,#0x0
0d442a  jmpr cc_SGE,0x0d4432
0d442c  movb 0xd2b3,0xff1c
0d4430  jmpr cc_UC,0x0d44ec
0d4432  LAB_0d4432: cmp r8,#0x64
0d4436  jmpr cc_SLE,0x0d4442
0d4438  movb RL4,#0x64
0d443c  movb 0xd2b3,RL4
0d4440  jmpr cc_UC,0x0d44ec
0d4442  LAB_0d4442: mov r4,r8
0d4444  movb 0xd2b3,RL4
0d4448  jmpr cc_UC,0x0d44ec
0d444a  LAB_0d444a: jnb 0xfdf4.0x7,0x0d446e
0d444e  movbz r12,0x1dd4
0d4452  movbs r13,0x1dd3
0d4456  calls 0x098516
0d445a  movb RL6,RL4
0d445c  movbz r12,RL6
0d445e  mov r13,#0x0
0d4460  mov r14,#0x64
0d4464  calls 0x098a74
0d4468  movb 0xd2b3,RL4
0d446c  jmpr cc_UC,0x0d44ec
0d446e  LAB_0d446e: movbz r9,0x1864
0d4472  movbz r4,0xe31d
0d4476  sub r9,r4
0d4478  ashr r9,#0x4
0d447a  mov r12,#0x127a
0d447e  mov r13,#0x3d
0d4482  movbz r14,0xe2c0
0d4486  calls 0x0973ea
0d448a  mov r12,#0x1644
0d448e  mov r13,#0x3d
0d4492  mov r14,0xd2a6
0d4496  calls 0x097440
0d449a  mov r12,#0x824
0d449e  mov r13,#0x3f
0d44a2  calls 0x097624
0d44a6  movbz r12,RL4
0d44a8  mov r13,r9
0d44aa  calls 0x09904a
0d44ae  mov r9,r4
0d44b0  mov r12,0xd2b0
0d44b4  movbs r13,0x1dd3
0d44b8  movbs r14,0xe31e
0d44bc  calls 0x0984f2
0d44c0  mov r8,r4
0d44c2  mov r12,r9
0d44c4  mov r13,r8
0d44c6  calls 0x0984b2
0d44ca  mov r9,r4
0d44cc  cmp r9,#0x0
0d44ce  jmpr cc_SGE,0x0d44d6
0d44d0  movb 0xd2b3,0xff1c
0d44d4  jmpr cc_UC,0x0d44ec
0d44d6  LAB_0d44d6: cmp r9,#0x64
0d44da  jmpr cc_SLE,0x0d44e6
0d44dc  movb RL4,#0x64
0d44e0  movb 0xd2b3,RL4
0d44e4  jmpr cc_UC,0x0d44ec
0d44e6  LAB_0d44e6: mov r4,r9
0d44e8  movb 0xd2b3,RL4
0d44ec  LAB_0d44ec: movbz r4,0xd2b3
0d44f0  mov r2,#0x999a
0d44f4  mulu r4,r2
0d44f6  mov r5,0xfe0c
0d44fa  mov r4,0xfe0e
0d44fe  add r4,#0x8000
0d4502  addc r5,#0x0
0d4504  mov r4,r5
0d4506  mov r5,0xff1c
0d450a  movb 0xf553,RL4
0d450e  movb RL4,0xe2c0
0d4512  cmpb RL4,0x1ce4
0d4516  jmpr cc_ULE,0x0d4522
0d4518  movb RL5,#0x28
0d451c  movb 0xd2b2,RL5
0d4520  jmpr cc_UC,0x0d4550
0d4522  LAB_0d4522: mov r12,#0x127a
0d4526  mov r13,#0x3d
0d452a  movbz r14,0xe2c0
0d452e  calls 0x0973ea
0d4532  mov r12,#0x3c1a
0d4536  mov r13,#0x3d
0d453a  calls 0x0975ec
0d453e  movb RL6,RL4
0d4540  movbz r12,RL6
0d4542  mov r13,#0x0
0d4544  mov r14,#0x28
0d4548  calls 0x098a74
0d454c  movb 0xd2b2,RL4
0d4550  LAB_0d4550: movbz r4,0xd2b2
0d4554  mov r2,#0x999a
0d4558  mulu r4,r2
0d455a  mov r5,0xfe0c
0d455e  mov r4,0xfe0e
0d4562  add r4,#0x8000
0d4566  addc r5,#0x0
0d4568  mov r4,r5
0d456a  mov r5,0xff1c
0d456e  movb 0xf554,RL4
0d4572  LAB_0d4572: mov r6,[r0+]
0d4574  mov r8,[r0+]
0d4576  mov r9,[r0+]
0d4578  rets
*/
