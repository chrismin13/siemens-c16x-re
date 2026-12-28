// drv_speed_sensor_check @ 0d451c  (502 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CAN path: P0500 report from wheel-speed validity once 3 s timer 0xE6B2 expires; odometer/MIL
   distance from 0xD162/0xD164. VSS-pulse path (not this car) uses cal 701D8/702A0/7034B/709C0 */

void drv_speed_sensor_check(void)

{
  bool bVar1;
  ushort uVar2;
  undefined1 uVar3;
  short sVar4;
  
  sVar4 = v_vss_pulse_cnt;
  if ((v_can_flags & 0x80) != 0) {
    if (v_vss_diag_delay == 0) {
      if (((v_can_rx_flags & 0x400) == 0) && ((v_flt_active_50 & 0x40) == 0)) {
        uVar3 = 4;
      }
      else {
        uVar3 = 0;
      }
      obd_fault_report_deb(0x13,uVar3);
      DAT_00fda0 = DAT_00fda0 & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
    }
    if ((v_can_rx_flags & 0x8000) == 0) {
      if (((v_can_rx_flags & 0x4000) != 0) && ((DAT_00fd76 & 0x4000) == 0)) {
        DAT_00e6ac = v_wheel_dist_b;
      }
      DAT_00e6a2 = lib_abs_s16_rt(v_wheel_dist_b - DAT_00e6ac);
      sVar4 = v_wheel_dist_b;
    }
    else if ((v_can_rx_flags & 0x2000) == 0) {
      if (((v_can_rx_flags & 0x1000) != 0) && ((DAT_00fd76 & 0x2000) == 0)) {
        DAT_00e6ac = v_wheel_dist_a;
      }
      DAT_00e6a2 = lib_abs_s16_rt(v_wheel_dist_a - DAT_00e6ac);
      sVar4 = v_wheel_dist_a;
    }
    else {
      DAT_00e6ac = 0;
      DAT_00e6a2 = 0;
      sVar4 = 0;
    }
    DAT_00fd76 = DAT_00fd76 & 0x9fff | ((v_can_rx_flags & 0x1000) >> 0xc) << 0xd |
                 v_can_rx_flags & 0x4000;
    if (DAT_00e6a2 < 8000) {
      return;
    }
    uVar2 = v_odometer_lo + 1;
    v_odometer_hi = (v_odometer_hi + 1) - (ushort)(v_odometer_lo != 0xffff);
    DAT_00e6ac = sVar4 - (DAT_00e6a2 + 0xe0c0);
    if (((((DAT_00fd7a & 1) != 0) || ((v_misf_map_flags & 0x200) != 0)) && ((v_eng_flags & 1) == 0))
       && (((uVar2 & 7) == 0 && (v_mil_distance_km != -1)))) {
      v_mil_distance_km = v_mil_distance_km + 1;
    }
    if ((v_pwr_flags & 0x800) == 0) {
      v_odometer_lo = uVar2;
      return;
    }
    if (_DAT_00e69e != 0 || _DAT_00e69c != 0) {
      bVar1 = _DAT_00e69c != 0;
      _DAT_00e69c = _DAT_00e69c + -1;
      _DAT_00e69e = _DAT_00e69e + -1 + (ushort)bVar1;
    }
    if (_DAT_00e69a == 0 && _DAT_00e698 == 0) {
      v_odometer_lo = uVar2;
      return;
    }
    bVar1 = _DAT_00e698 != 0;
    _DAT_00e698 = _DAT_00e698 + -1;
    _DAT_00e69a = _DAT_00e69a + -1 + (ushort)bVar1;
    v_odometer_lo = uVar2;
    return;
  }
  DAT_00e6a4 = v_vss_pulse_cnt - DAT_00e6b0;
  if (((v_rpm32 < c_vss_diag_rpm32_min) || (v_tq_act_eff < c_vss_diag_tq_min)) ||
     (((v_idle_revlim_flags & 0x20) != 0 || ((v_tps_start_flags & 0x100) != 0)))) {
    DAT_00cbc8 = 0;
  }
  else {
    if (DAT_00e6a4 < c_vss_pulse_min) {
      if (DAT_00cbc8 < c_vss_diag_passes) {
        DAT_00cbc8 = DAT_00cbc8 + 1;
        goto LAB_0d4594;
      }
      obd_fault_report(0x13,4);
    }
    else {
      DAT_00cbc8 = 0;
      if ((DAT_00fda0 & 8) == 0) goto LAB_0d4594;
      obd_fault_report(0x13,0);
    }
    DAT_00fda0 = DAT_00fda0 & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  }
LAB_0d4594:
  DAT_00e6a2 = lib_abs_s16_rt(sVar4 - DAT_00e6ae);
  if (v_speed_pulse_scale >> 3 <= DAT_00e6a2) {
    bVar1 = v_odometer_lo != 0xffff;
    v_odometer_lo = v_odometer_lo + 1;
    v_odometer_hi = (v_odometer_hi + 1) - (ushort)bVar1;
    DAT_00e6ae = sVar4 - (DAT_00e6a2 - (v_speed_pulse_scale >> 3));
    if (((((DAT_00fd7a & 1) != 0) && ((v_eng_flags & 1) == 0)) && ((v_odometer_lo & 7) == 0)) &&
       (v_mil_distance_km != -1)) {
      v_mil_distance_km = v_mil_distance_km + 1;
    }
    if ((v_pwr_flags & 0x800) != 0) {
      if (_DAT_00e69e != 0 || _DAT_00e69c != 0) {
        bVar1 = _DAT_00e69c != 0;
        _DAT_00e69c = _DAT_00e69c + -1;
        _DAT_00e69e = _DAT_00e69e + -1 + (ushort)bVar1;
      }
      if (_DAT_00e69a != 0 || _DAT_00e698 != 0) {
        bVar1 = _DAT_00e698 != 0;
        _DAT_00e698 = _DAT_00e698 + -1;
        _DAT_00e69a = _DAT_00e69a + -1 + (ushort)bVar1;
      }
    }
  }
  DAT_00e6b0 = sVar4;
  return;
}


/* ---- disassembly ----
0d451c  mov [-r0],r8
0d451e  mov r8,#0x0
0d4520  jnb 0xfd36.0x7,0x0d4528
0d4524  jmpa cc_UC,0x0d4616
0d4528  LAB_0d4528: mov r8,0xf78c
0d452c  mov r12,r8
0d452e  sub r12,0xe6b0
0d4532  mov 0xe6a4,r12
0d4536  movb RL1,0xcada
0d453a  cmpb RL1,0x2a0
0d453e  jmpr cc_C,0x0d4590
0d4540  mov r13,0xcff2
0d4544  cmp r13,0x9c0
0d4548  jmpr cc_SLT,0x0d4590
0d454a  jb 0xfd5e.0x5,0x0d4590
0d454e  jb 0xfd6a.0x8,0x0d4590
0d4552  movbz r14,0x1d8
0d4556  cmp r14,0xe6a4
0d455a  jmpr cc_ULE,0x0d4578
0d455c  movb RL2,0xcbc8
0d4560  cmpb RL2,0x34b
0d4564  jmpr cc_C,0x0d4572
0d4566  mov r12,#0x13
0d456a  mov r13,#0x4
0d456c  calls 0x0b6f98
0d4570  jmpr cc_UC,0x0d458a
0d4572  LAB_0d4572: subb 0xcbc8,0xff1e
0d4576  jmpr cc_UC,0x0d4594
0d4578  LAB_0d4578: movb 0xcbc8,0xff1c
0d457c  jnb 0xfda0.0x3,0x0d4594
0d4580  mov r12,#0x13
0d4584  mov r13,#0x0
0d4586  calls 0x0b6f98
0d458a  LAB_0d458a: bmov 0xfda0.0x3,0xfd9c.0x1
0d458e  jmpr cc_UC,0x0d4594
0d4590  LAB_0d4590: movb 0xcbc8,0xff1c
0d4594  LAB_0d4594: mov r12,r8
0d4596  sub r12,0xe6ae
0d459a  calls 0x0dfe46
0d459e  mov 0xe6a2,r4
0d45a2  mov r12,0xd348
0d45a6  shr r12,#0x3
0d45a8  cmp r12,0xe6a2
0d45ac  jmpr cc_UGT,0x0d460e
0d45ae  sub 0xe6a6,0xff1e
0d45b2  subc 0xe6a8,0xff1e
0d45b6  sub r4,r12
0d45b8  mov r12,r8
0d45ba  sub r12,r4
0d45bc  mov 0xe6ae,r12
0d45c0  jnb 0xfd7a.0x0,0x0d45e6
0d45c4  jb 0xfdbe.0x0,0x0d45e6
0d45c8  mov r13,0xe6a6
0d45cc  mov r14,0xe6a8
0d45d0  and r13,#0x7
0d45d2  and r14,#0x0
0d45d4  or r13,r14
0d45d6  jmpr cc_NE,0x0d45e6
0d45d8  mov r13,0xe6aa
0d45dc  cmp r13,#0xffff
0d45e0  jmpr cc_NC,0x0d45e6
0d45e2  sub 0xe6aa,0xff1e
0d45e6  LAB_0d45e6: jnb 0xfd8a.0xb,0x0d460e
0d45ea  mov r12,0xe69e
0d45ee  or r12,0xe69c
0d45f2  jmpr cc_EQ,0x0d45fc
0d45f4  add 0xe69c,0xff1e
0d45f8  addc 0xe69e,0xff1e
0d45fc  LAB_0d45fc: mov r12,0xe69a
0d4600  or r12,0xe698
0d4604  jmpr cc_EQ,0x0d460e
0d4606  add 0xe698,0xff1e
0d460a  addc 0xe69a,0xff1e
0d460e  LAB_0d460e: mov 0xe6b0,r8
0d4612  jmpa cc_UC,0x0d470e
0d4616  LAB_0d4616: mov r12,0xe6b2
0d461a  jmpr cc_NE,0x0d463c
0d461c  jb 0xfd38.0xa,0x0d4628
0d4620  jb 0xfda8.0x6,0x0d4628
0d4624  movb RL1,#0x4
0d4626  jmpr cc_UC,0x0d462a
0d4628  LAB_0d4628: movb RL1,#0x0
0d462a  LAB_0d462a: mov [-r0],r1
0d462c  mov r12,#0x13
0d4630  mov r1,[r0+]
0d4632  movbz r13,RL1
0d4634  calls 0x0b6b68
0d4638  bmov 0xfda0.0x3,0xfd9c.0x1
0d463c  LAB_0d463c: jb 0xfd38.0xf,0x0d4666
0d4640  jnb 0xfd38.0xe,0x0d4650
0d4644  jb 0xfd76.0xe,0x0d4650
0d4648  mov r8,0xd164
0d464c  mov 0xe6ac,r8
0d4650  LAB_0d4650: mov r12,0xd164
0d4654  sub r12,0xe6ac
0d4658  calls 0x0dfe46
0d465c  mov 0xe6a2,r4
0d4660  mov r8,0xd164
0d4664  jmpr cc_UC,0x0d4698
0d4666  LAB_0d4666: jb 0xfd38.0xd,0x0d4690
0d466a  jnb 0xfd38.0xc,0x0d467a
0d466e  jb 0xfd76.0xd,0x0d467a
0d4672  mov r8,0xd162
0d4676  mov 0xe6ac,r8
0d467a  LAB_0d467a: mov r12,0xd162
0d467e  sub r12,0xe6ac
0d4682  calls 0x0dfe46
0d4686  mov 0xe6a2,r4
0d468a  mov r8,0xd162
0d468e  jmpr cc_UC,0x0d4698
0d4690  LAB_0d4690: mov 0xe6ac,0xff1c
0d4694  mov 0xe6a2,0xff1c
0d4698  LAB_0d4698: bmov 0xfd76.0xd,0xfd38.0xc
0d469c  bmov 0xfd76.0xe,0xfd38.0xe
0d46a0  mov r12,0xe6a2
0d46a4  cmp r12,#0x1f40
0d46a8  jmpr cc_C,0x0d470e
0d46aa  sub 0xe6a6,0xff1e
0d46ae  subc 0xe6a8,0xff1e
0d46b2  sub r12,#0x1f40
0d46b6  sub r8,r12
0d46b8  mov 0xe6ac,r8
0d46bc  jb 0xfd7a.0x0,0x0d46c4
0d46c0  jnb 0xfd58.0x9,0x0d46e6
0d46c4  LAB_0d46c4: jb 0xfdbe.0x0,0x0d46e6
0d46c8  mov r8,0xe6a6
0d46cc  mov r12,0xe6a8
0d46d0  and r8,#0x7
0d46d2  and r12,#0x0
0d46d4  or r8,r12
0d46d6  jmpr cc_NE,0x0d46e6
0d46d8  mov r8,0xe6aa
0d46dc  cmp r8,#0xffff
0d46e0  jmpr cc_NC,0x0d46e6
0d46e2  sub 0xe6aa,0xff1e
0d46e6  LAB_0d46e6: jnb 0xfd8a.0xb,0x0d470e
0d46ea  mov r8,0xe69e
0d46ee  or r8,0xe69c
0d46f2  jmpr cc_EQ,0x0d46fc
0d46f4  add 0xe69c,0xff1e
0d46f8  addc 0xe69e,0xff1e
0d46fc  LAB_0d46fc: mov r8,0xe69a
0d4700  or r8,0xe698
0d4704  jmpr cc_EQ,0x0d470e
0d4706  add 0xe698,0xff1e
0d470a  addc 0xe69a,0xff1e
0d470e  LAB_0d470e: mov r8,[r0+]
0d4710  rets
*/
