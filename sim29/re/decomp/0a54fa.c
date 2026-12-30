// can_tx_420_ect_mil_warn @ 0a54fa  (910 bytes)

/* CAN1 TX 0x420 (100 ms, 8B, table 0x912D0[5]): packs cluster ECT (0xE30E), rolling distance
   0xE7A6, fuel flow 0xE120, baro 0xD0D8, MIL/ETC/immo lamps, oil-press switch (ADC 0xF920 hyst
   700/500), shift-up lamp (map 0x91D02), battery/AC status */

void can_tx_420_ect_mil_warn(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  byte bVar6;
  byte bVar7;
  ushort uVar8;
  char cVar9;
  bool bVar10;
  
  uVar8 = DAT_00fd72;
  if ((uVar8 & 0x100) == 0) {
    bVar7 = v_ect;
    if (bVar7 < 0xc) {
      uVar4 = 0;
    }
    else {
      bVar7 = v_ect;
      uVar4 = (undefined1)((ushort)bVar7 * 3 - 0x20 >> 2);
    }
  }
  else {
    uVar4 = 0xff;
  }
  DAT_00c938 = uVar4;
  uVar8 = DAT_00fdaa;
  if ((uVar8 & 0x1000) == 0) {
    bVar7 = DAT_00e0ab;
    if (bVar7 < 9) {
      cVar9 = DAT_00e0ab;
      DAT_00e0ab = cVar9 + '\x01';
    }
    else {
      DAT_00e0b4 = 0;
    }
  }
  else {
    DAT_00e0ab = 0;
    uVar8 = v_vss_tc_flags;
    if (((uVar8 & 0x10) == 0) &&
       ((uVar8 = v_mon_flags_fd5c, (uVar8 & 2) == 0 ||
        (uVar8 = v_o2_vss_flags, (uVar8 & 0x8000) == 0)))) {
      uVar4 = v_odo_roll_triple;
      DAT_00e0b4 = uVar4;
    }
    else {
      DAT_00e0b4 = 0xff;
    }
  }
  uVar4 = DAT_00e0b4;
  DAT_00c939 = uVar4;
  uVar8 = v_inj_cut_flags;
  if ((uVar8 & 0x1000) == 0) {
    uVar4 = v_fuel_cons_roll_a;
  }
  else {
    uVar4 = 0xff;
  }
  DAT_00c93a = uVar4;
  uVar4 = 0xff;
  uVar8 = v_mon_flags_fd52;
  if (((uVar8 & 0x10) == 0) && (uVar8 = v_air_maf_fault_flags, (uVar8 & 0x100) == 0)) {
    uVar8 = v_air_p_ambient;
    if (uVar8 < 0x7a) {
      uVar4 = 1;
    }
    else {
      uVar8 = v_air_p_ambient;
      if (uVar8 < 0x77a9) {
        uVar8 = v_air_p_ambient;
        uVar4 = (undefined1)(ushort)((uint)uVar8 * 0x43f >> 0x11);
      }
      else {
        uVar4 = 0xfe;
      }
    }
  }
  DAT_00c93b = uVar4;
  DAT_00c93c = 0;
  cVar9 = v_obd_mil_req;
  if (cVar9 == '\x02') {
    cVar9 = '\x02';
  }
  else {
    uVar8 = v_obd_dc_mil_flags;
    if ((uVar8 & 0x10) == 0) {
      cVar9 = '\0';
    }
    else {
      cVar9 = '\x01';
    }
  }
  bVar7 = DAT_00c93c;
  DAT_00c93c = bVar7 | cVar9 << 6;
  uVar8 = v_pedal_flags_a;
  uVar2 = v_imm_sec_flags;
  if ((((((uVar2 & 0x80) == 0) || (uVar2 = v_imm_sec_flags, (uVar2 & 0x100) == 0)) &&
       (uVar2 = DAT_00fd78, (uVar2 & 0x800) == 0)) &&
      (uVar2 = v_mon_reaction_flags, (uVar2 & 0x400) == 0)) &&
     ((uVar2 = DAT_00fd7c, (uVar2 & 0x100) != 0 || (uVar2 = DAT_00fd7c, (uVar2 & 0x80) != 0)))) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar2 = PSW;
  uVar2 = (uVar2 & 0x40) >> 6;
  uVar3 = v_sys_cfg_flags;
  uVar3 = (uVar3 & 0x20) >> 5;
  bVar10 = false;
  if ((((uVar8 & 2) == 0) && (uVar2 == 0)) && (uVar3 == 0)) {
    uVar8 = DAT_00fdaa;
    if ((((uVar8 & 0x4000) == 0) || (uVar8 = v_mon_flags_fd22, (uVar8 & 0x1000) == 0)) &&
       (cVar9 = v_obd_wrench_req, cVar9 == '\0')) {
      cVar9 = '\0';
    }
    else {
      cVar9 = '\x02';
    }
  }
  else {
    if ((uVar8 & 2) != 0) {
      cVar9 = '\x03';
    }
    if (uVar2 != 0) {
      cVar9 = '\x05';
    }
    if (uVar3 != 0) {
      cVar9 = '\a';
    }
  }
  bVar7 = DAT_00c93c;
  DAT_00c93c = bVar7 | cVar9 << 3;
  uVar8 = v_imm_sec_flags;
  if ((uVar8 & 4) != 0) {
    bVar7 = DAT_00c93c;
    DAT_00c93c = bVar7 | 2;
  }
  uVar8 = v_eng_state_flags;
  if ((((uVar8 & 0x400) != 0) && (uVar8 = DAT_00fd70, (uVar8 & 0x800) != 0)) &&
     ((bVar7 = v_rpm_u8, bVar7 < DAT_0f1c72 && (DAT_0f1c73 < bVar7)))) {
    bVar10 = true;
  }
  if (bVar10) {
    bVar7 = DAT_00c93c;
    DAT_00c93c = bVar7 | 1;
  }
  DAT_00c93d = 0;
  uVar8 = v_eng_state_flags;
  if (((uVar8 & 0x200) == 0) || (uVar8 = v_eng_state_flags, (uVar8 & 0x100) != 0)) {
    bVar10 = false;
  }
  else {
    bVar10 = true;
  }
  if (bVar10) {
    bVar7 = DAT_00c93d;
    DAT_00c93d = bVar7 | 0x80;
  }
  uVar8 = v_can_tx_flags;
  if ((uVar8 & 8) != 0) {
    bVar7 = DAT_00c93d;
    DAT_00c93d = bVar7 | 0x40;
  }
  uVar8 = DAT_00fd70;
  if ((uVar8 & 0x800) != 0) {
    bVar7 = DAT_00c93d;
    DAT_00c93d = bVar7 | 0x20;
  }
  uVar8 = DAT_00f920;
  uVar2 = DAT_00fd9e;
  lib_hyst_u16(uVar8 & 0x3ff,700,500,(char)((uVar2 & 2) >> 1));
  uVar2 = PSW;
  uVar8 = DAT_00fd9e;
  DAT_00fd9e = uVar8 & 0xfffd | ((uVar2 & 0x40) >> 6) << 1;
  uVar2 = DAT_00fd9e;
  uVar8 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar8 & 0xdfff | ((uVar2 & 2) >> 1 ^ 1) << 0xd;
  uVar8 = v_can_tx_flags;
  if ((uVar8 & 2) == 0) {
    uVar8 = v_mon_flags_fd22;
    if ((uVar8 & 0x2000) == 0) {
      DAT_00e0ac = 0;
    }
    else {
      bVar7 = DAT_00e0ac;
      if (bVar7 < DAT_0f1ed2) {
        cVar9 = DAT_00e0ac;
        DAT_00e0ac = cVar9 + '\x01';
      }
      else {
        uVar8 = v_can_tx_flags;
        v_can_tx_flags = uVar8 | 2;
        DAT_00e0ac = 0;
      }
    }
  }
  else {
    uVar8 = v_mon_flags_fd22;
    if ((uVar8 & 0x2000) == 0) {
      bVar7 = DAT_00e0ac;
      if (bVar7 < DAT_0f1ed1) {
        cVar9 = DAT_00e0ac;
        DAT_00e0ac = cVar9 + '\x01';
      }
      else {
        uVar8 = v_can_tx_flags;
        v_can_tx_flags = uVar8 & 0xfffd;
        DAT_00e0ac = 0;
      }
    }
    else {
      DAT_00e0ac = 0;
    }
  }
  uVar8 = v_can_tx_flags;
  if ((uVar8 & 2) != 0) {
    bVar7 = DAT_00c93d;
    DAT_00c93d = bVar7 | 0x10;
  }
  uVar8 = v_tq_revlim_ac_flags;
  if ((uVar8 & 0x8000) != 0) {
    bVar7 = DAT_00c93d;
    DAT_00c93d = bVar7 | 8;
  }
  bVar6 = v_rpm_u8;
  bVar7 = DAT_00e0b5;
  if (bVar6 < bVar7) {
    uVar4 = 0;
  }
  else {
    uVar4 = DAT_00e0b5;
    uVar8 = lib_sub_sat_u8(bVar6,uVar4);
    sVar1 = (uVar8 & 0xff) * 10;
    uVar4 = lib_u16_to_u8_sat(sVar1,sVar1);
  }
  uVar8 = lib_mul_sat_u16(uVar4,DAT_0f1eaf);
  uVar5 = lib_u16_to_u8_sat(uVar8 / 10,uVar8 / 10);
  uVar4 = v_rpm_u8;
  bVar6 = lib_add_sat_u8(uVar5,uVar4);
  bVar7 = v_rpm_u8;
  if (bVar6 < bVar7) {
    bVar6 = v_rpm_u8;
  }
  uVar4 = v_gear_mt;
  bVar7 = lib_step1d_u8_x8(0x5d02,uVar4);
  if (bVar7 < bVar6) {
    uVar8 = v_can_tx_flags;
    v_can_tx_flags = uVar8 | 4;
  }
  else {
    bVar7 = lib_sub_sat_u8(bVar7,DAT_0f1c89);
    if (bVar6 < bVar7) {
      uVar8 = v_can_tx_flags;
      v_can_tx_flags = uVar8 & 0xfffb;
    }
  }
  uVar4 = v_rpm_u8;
  DAT_00e0b5 = uVar4;
  uVar8 = v_can_tx_flags;
  if ((uVar8 & 4) != 0) {
    bVar7 = DAT_00c93d;
    DAT_00c93d = bVar7 | 4;
  }
  uVar8 = v_diag_hist_flags;
  if ((uVar8 & 2) == 0) {
    bVar7 = v_alt_pwm1_duty_u8;
    uVar4 = (undefined1)(((ushort)bVar7 * 0x14) / 0x33);
  }
  else {
    uVar4 = 0xff;
  }
  DAT_00c93e = uVar4;
  uVar8 = v_alt_ctrl_flags;
  if ((uVar8 & 0x200) == 0) {
    bVar7 = v_alt_mon_duty_filt;
    uVar4 = (undefined1)(((ushort)bVar7 * 0x14) / 0x33);
  }
  else {
    uVar4 = 0xff;
  }
  DAT_00c93f = uVar4;
  return;
}


/* ---- disassembly ----
0a54fa  mov [-r0],r9
0a54fc  mov [-r0],r8
0a54fe  mov [-r0],r7
0a5500  mov [-r0],r6
0a5502  sub r0,#0x2
0a5504  jnb 0xfd72.0x8,0x0a550e
0a5508  mov r8,#0xff
0a550c  jmpr cc_UC,0x0a5530
0a550e  LAB_0a550e: movb RL4,0xe30e
0a5512  cmpb RL4,#0xb
0a5516  jmpr cc_UGT,0x0a551c
0a5518  mov r8,#0x0
0a551a  jmpr cc_UC,0x0a5530
0a551c  LAB_0a551c: movbz r4,0xe30e
0a5520  mov r5,r4
0a5522  shl r5,#0x2
0a5524  sub r5,r4
0a5526  sub r5,#0x20
0a552a  mov [r0],r5
0a552c  shr r5,#0x2
0a552e  mov r8,r5
0a5530  LAB_0a5530: mov r4,r8
0a5532  movb 0xc938,RL4
0a5536  jnb 0xfdaa.0xc,0x0a555a
0a553a  movb 0xe0ab,0xff1c
0a553e  jb 0xfd8c.0x4,0x0a554a
0a5542  jnb 0xfd5c.0x1,0x0a5550
0a5546  jnb 0xfd8a.0xf,0x0a5550
0a554a  LAB_0a554a: movb 0xe0b4,0xff1e
0a554e  jmpr cc_UC,0x0a556e
0a5550  LAB_0a5550: movb RL4,0xe7a6
0a5554  movb 0xe0b4,RL4
0a5558  jmpr cc_UC,0x0a556e
0a555a  LAB_0a555a: movb RL4,0xe0ab
0a555e  cmpb RL4,#0x9
0a5562  jmpr cc_C,0x0a556a
0a5564  movb 0xe0b4,0xff1c
0a5568  jmpr cc_UC,0x0a556e
0a556a  LAB_0a556a: subb 0xe0ab,0xff1e
0a556e  LAB_0a556e: movb RL4,0xe0b4
0a5572  movb 0xc939,RL4
0a5576  jnb 0xfd3e.0xc,0x0a5580
0a557a  mov r8,#0xff
0a557e  jmpr cc_UC,0x0a5586
0a5580  LAB_0a5580: movb RL4,0xe120
0a5584  mov r8,r4
0a5586  LAB_0a5586: mov r4,r8
0a5588  movb 0xc93a,RL4
0a558c  mov r8,#0xff
0a5590  jb 0xfd52.0x4,0x0a55d2
0a5594  jb 0xfd50.0x8,0x0a55d2
0a5598  mov r4,0xd0d8
0a559c  cmp r4,#0x79
0a55a0  jmpr cc_UGT,0x0a55a6
0a55a2  mov r8,#0x1
0a55a4  jmpr cc_UC,0x0a55d2
0a55a6  LAB_0a55a6: mov r4,0xd0d8
0a55aa  cmp r4,#0x77a9
0a55ae  jmpr cc_C,0x0a55b6
0a55b0  mov r8,#0xfe
0a55b4  jmpr cc_UC,0x0a55d2
0a55b6  LAB_0a55b6: mov r4,0xd0d8
0a55ba  mov r2,#0x43f
0a55be  mulu r4,r2
0a55c0  mov r5,0xfe0c
0a55c4  mov r4,0xfe0e
0a55c8  mov r4,r5
0a55ca  shr r4,#0x1
0a55cc  mov r5,0xff1c
0a55d0  mov r8,r4
0a55d2  LAB_0a55d2: mov r4,r8
0a55d4  movb 0xc93b,RL4
0a55d8  movb 0xc93c,0xff1c
0a55dc  movb RL5,0xc3d3
0a55e0  cmpb RL5,#0x2
0a55e2  jmpr cc_NE,0x0a55e8
0a55e4  mov r8,#0x2
0a55e6  jmpr cc_UC,0x0a55f2
0a55e8  LAB_0a55e8: jnb 0xfd36.0x4,0x0a55f0
0a55ec  mov r8,#0x1
0a55ee  jmpr cc_UC,0x0a55f2
0a55f0  LAB_0a55f0: mov r8,#0x0
0a55f2  LAB_0a55f2: mov r4,r8
0a55f4  andb RL4,#0x3
0a55f6  movbz r4,RL4
0a55f8  shl r4,#0x6
0a55fa  orb 0xc93c,RL4
0a55fe  bmov r9.0x1,0xfd60.0x1
0a5602  jnb 0xfdfe.0x7,0x0a560e
0a5606  jmpr cc_UC,0x0a5608
0a5608  LAB_0a5608: jb 0xfdfe.0x8,0x0a5626
0a560c  jmpr cc_UC,0x0a560e
0a560e  LAB_0a560e: jb 0xfd78.0xb,0x0a5626
0a5612  jmpr cc_UC,0x0a5614
0a5614  LAB_0a5614: jb 0xfd34.0xa,0x0a5626
0a5618  jmpr cc_UC,0x0a561a
0a561a  LAB_0a561a: jb 0xfd7c.0x8,0x0a562a
0a561e  jmpr cc_UC,0x0a5620
0a5620  LAB_0a5620: jb 0xfd7c.0x7,0x0a562a
0a5624  jmpr cc_UC,0x0a5626
0a5626  LAB_0a5626: bset 0xff10.0x6
0a5628  jmpr cc_UC,0x0a562c
0a562a  LAB_0a562a: bclr 0xff10.0x6
0a562c  LAB_0a562c: bmov r9.0x2,0xff10.0x6
0a5630  bmov r9.0x3,0xfdf4.0x5
0a5634  jb r9.0x1,0x0a5658
0a5638  jb r9.0x2,0x0a5658
0a563c  jb r9.0x3,0x0a5658
0a5640  jnb 0xfdaa.0xe,0x0a5648
0a5644  jb 0xfd22.0xc,0x0a5650
0a5648  LAB_0a5648: movb RL4,0xc3d4
0a564c  cmpb RL4,#0x0
0a564e  jmpr cc_EQ,0x0a5654
0a5650  LAB_0a5650: mov r8,#0x2
0a5652  jmpr cc_UC,0x0a566a
0a5654  LAB_0a5654: mov r8,#0x0
0a5656  jmpr cc_UC,0x0a566a
0a5658  LAB_0a5658: jnb r9.0x1,0x0a565e
0a565c  mov r8,#0x3
0a565e  LAB_0a565e: jnb r9.0x2,0x0a5664
0a5662  mov r8,#0x5
0a5664  LAB_0a5664: jnb r9.0x3,0x0a566a
0a5668  mov r8,#0x7
0a566a  LAB_0a566a: mov r4,r8
0a566c  andb RL4,#0x7
0a566e  movbz r4,RL4
0a5670  shl r4,#0x3
0a5672  orb 0xc93c,RL4
0a5676  jnb 0xfdfe.0x2,0x0a5680
0a567a  movb RL4,#0x2
0a567c  orb 0xc93c,RL4
0a5680  LAB_0a5680: jnb 0xfd30.0xa,0x0a569c
0a5684  jnb 0xfd70.0xb,0x0a569c
0a5688  movb RL4,0xe2c0
0a568c  cmpb RL4,0x1c72
0a5690  jmpr cc_NC,0x0a569c
0a5692  cmpb RL4,0x1c73
0a5696  jmpr cc_ULE,0x0a569c
0a5698  bset r9.0x0
0a569a  jmpr cc_UC,0x0a569e
0a569c  LAB_0a569c: bclr r9.0x0
0a569e  LAB_0a569e: jnb r9.0x0,0x0a56a8
0a56a2  movb RL4,#0x1
0a56a4  orb 0xc93c,RL4
0a56a8  LAB_0a56a8: movb 0xc93d,0xff1c
0a56ac  jnb 0xfd30.0x9,0x0a56b8
0a56b0  jb 0xfd30.0x8,0x0a56b8
0a56b4  bset r9.0x0
0a56b6  jmpr cc_UC,0x0a56ba
0a56b8  LAB_0a56b8: bclr r9.0x0
0a56ba  LAB_0a56ba: jnb r9.0x0,0x0a56c6
0a56be  movb RL4,#0x80
0a56c2  orb 0xc93d,RL4
0a56c6  LAB_0a56c6: mov r4,0xc966
0a56ca  jnb r4.0x3,0x0a56d6
0a56ce  movb RL4,#0x40
0a56d2  orb 0xc93d,RL4
0a56d6  LAB_0a56d6: jnb 0xfd70.0xb,0x0a56e2
0a56da  movb RL4,#0x20
0a56de  orb 0xc93d,RL4
0a56e2  LAB_0a56e2: mov r12,0xf920
0a56e6  and r12,#0x3ff
0a56ea  mov r13,#0x2bc
0a56ee  mov r14,#0x1f4
0a56f2  movb RL4,#0x0
0a56f4  bmov r4.0x0,0xfd9e.0x1
0a56f8  movbs r15,RL4
0a56fa  calls 0x0e697e
0a56fe  bmov 0xfd9e.0x1,0xff10.0x6
0a5702  bmovn 0xfd22.0xd,0xfd9e.0x1
0a5706  mov r4,0xc966
0a570a  jb r4.0x1,0x0a5734
0a570e  jnb 0xfd22.0xd,0x0a572e
0a5712  movb RL4,0xe0ac
0a5716  cmpb RL4,0x1ed2
0a571a  jmpr cc_C,0x0a5728
0a571c  mov r4,#0x2
0a571e  or 0xc966,r4
0a5722  movb 0xe0ac,0xff1c
0a5726  jmpr cc_UC,0x0a575a
0a5728  LAB_0a5728: subb 0xe0ac,0xff1e
0a572c  jmpr cc_UC,0x0a575a
0a572e  LAB_0a572e: movb 0xe0ac,0xff1c
0a5732  jmpr cc_UC,0x0a575a
0a5734  LAB_0a5734: jb 0xfd22.0xd,0x0a5756
0a5738  movb RL4,0xe0ac
0a573c  cmpb RL4,0x1ed1
0a5740  jmpr cc_C,0x0a5750
0a5742  mov r4,#0xfffd
0a5746  and 0xc966,r4
0a574a  movb 0xe0ac,0xff1c
0a574e  jmpr cc_UC,0x0a575a
0a5750  LAB_0a5750: subb 0xe0ac,0xff1e
0a5754  jmpr cc_UC,0x0a575a
0a5756  LAB_0a5756: movb 0xe0ac,0xff1c
0a575a  LAB_0a575a: mov r4,0xc966
0a575e  jnb r4.0x1,0x0a576a
0a5762  movb RL4,#0x10
0a5766  orb 0xc93d,RL4
0a576a  LAB_0a576a: jnb 0xfd14.0xf,0x0a5774
0a576e  movb RL4,#0x8
0a5770  orb 0xc93d,RL4
0a5774  LAB_0a5774: movb RL4,0xe2c0
0a5778  cmpb RL4,0xe0b5
0a577c  jmpr cc_C,0x0a579e
0a577e  movbz r12,RL4
0a5780  movbz r13,0xe0b5
0a5784  calls 0x099064
0a5788  movbz r4,RL4
0a578a  mov r5,r4
0a578c  shl r5,#0x2
0a578e  add r5,r4
0a5790  shl r5,#0x1
0a5792  mov [r0],r5
0a5794  mov r12,r5
0a5796  calls 0x098fac
0a579a  mov r8,r4
0a579c  jmpr cc_UC,0x0a57a0
0a579e  LAB_0a579e: mov r8,#0x0
0a57a0  LAB_0a57a0: mov r4,r8
0a57a2  movbz r12,RL4
0a57a4  movbz r13,0x1eaf
0a57a8  calls 0x098d34
0a57ac  mov r5,#0xa
0a57ae  mov 0xfe0e,r4
0a57b2  divu r5
0a57b4  mov r4,0xfe0e
0a57b8  mov [r0],r4
0a57ba  mov r12,r4
0a57bc  calls 0x098fac
0a57c0  movbz r12,RL4
0a57c2  movbz r13,0xe2c0
0a57c6  calls 0x09853e
0a57ca  mov r8,r4
0a57cc  mov r4,r8
0a57ce  cmpb RL4,0xe2c0
0a57d2  jmpr cc_NC,0x0a57dc
0a57d4  jmpr cc_UC,0x0a57d6
0a57d6  LAB_0a57d6: movb RL7,0xe2c0
0a57da  jmpr cc_UC,0x0a57de
0a57dc  LAB_0a57dc: mov r7,r8
0a57de  LAB_0a57de: mov r12,#0x5d02
0a57e2  movbz r13,0xe062
0a57e6  calls 0x09836c
0a57ea  movb RL6,RL4
0a57ec  cmpb RL7,RL6
0a57ee  jmpr cc_ULE,0x0a57f8
0a57f0  mov r4,#0x4
0a57f2  or 0xc966,r4
0a57f6  jmpr cc_UC,0x0a580e
0a57f8  LAB_0a57f8: movbz r12,RL6
0a57fa  movbz r13,0x1c89
0a57fe  calls 0x099064
0a5802  cmpb RL7,RL4
0a5804  jmpr cc_NC,0x0a580e
0a5806  mov r4,#0xfffb
0a580a  and 0xc966,r4
0a580e  LAB_0a580e: movb RL4,0xe2c0
0a5812  movb 0xe0b5,RL4
0a5816  mov r4,0xc966
0a581a  jnb r4.0x2,0x0a5824
0a581e  movb RL4,#0x4
0a5820  orb 0xc93d,RL4
0a5824  LAB_0a5824: jnb 0xfdf2.0x1,0x0a582e
0a5828  mov r8,#0xff
0a582c  jmpr cc_UC,0x0a584a
0a582e  LAB_0a582e: movbz r4,0xe024
0a5832  mov r5,r4
0a5834  shl r5,#0x2
0a5836  add r5,r4
0a5838  shl r5,#0x2
0a583a  mov r4,#0x33
0a583e  mov 0xfe0e,r5
0a5842  divu r4
0a5844  mov r5,0xfe0e
0a5848  mov r8,r5
0a584a  LAB_0a584a: mov r4,r8
0a584c  movb 0xc93e,RL4
0a5850  jnb 0xfd1a.0x9,0x0a585a
0a5854  mov r8,#0xff
0a5858  jmpr cc_UC,0x0a5876
0a585a  LAB_0a585a: movbz r4,0xe027
0a585e  mov r5,r4
0a5860  shl r5,#0x2
0a5862  add r5,r4
0a5864  shl r5,#0x2
0a5866  mov r4,#0x33
0a586a  mov 0xfe0e,r5
0a586e  divu r4
0a5870  mov r5,0xfe0e
0a5874  mov r8,r5
0a5876  LAB_0a5876: mov r4,r8
0a5878  movb 0xc93f,RL4
0a587c  add r0,#0x2
0a587e  mov r6,[r0+]
0a5880  mov r7,[r0+]
0a5882  mov r8,[r0+]
0a5884  mov r9,[r0+]
0a5886  rets
*/
