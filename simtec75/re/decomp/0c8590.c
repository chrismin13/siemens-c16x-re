// tq_revlim_ctrl @ 0c8590  (664 bytes)

/* 10 ms (task 0x82 0ce772): soft PI torque rev-limiter -> v_tq_revlim using predicted rpm 0xE1BC vs
   v_rpm_limit 0xE1C0, hard cut 0xFD5E.6 at +0x704FE (+300 rpm, limp +0x73A5C = +50 rpm), logs peak
   overspeed 0xE1A0/CAE5/E1A2 */

void tq_revlim_ctrl(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  v_revlim_rpm_f = lib_lerp_u16(v_revlim_rpm_f,v_rpm,c_revlim_rpm_pt1_k);
  lib_axis_set_a_u8(0x4a2,0x1d,v_rpm32);
  cVar1 = lib_split1d_u8((short)&c_flt_rec_p0501_3066,0x1d);
  if ((short)(char)(cVar1 + -0x80) < (short)v_rpm_grad) {
    v_revlim_grad_lead = v_rpm_grad;
  }
  else if ((short)v_rpm_grad < (short)(char)(cVar1 + -0x80) - (short)c_revlim_grad_hyst) {
    v_revlim_grad_lead = '\0';
  }
  if (v_revlim_grad_lead < '\x01') {
    DAT_00e1b6 = v_revlim_rpm_f;
  }
  else {
    uVar4 = lib_mul_s16_u16_sat((short)v_revlim_grad_lead,c_revlim_grad_lead_k);
    DAT_00e1b6 = lib_add_u16_s16_sat_u16(v_revlim_rpm_f,uVar4);
  }
  sVar2 = lib_sub_u16_sat_s16(v_rpm,DAT_00e1ba);
  DAT_00e1b8 = lib_mul_s16_u16_shr16(sVar2 + DAT_00e1b8,c_revlim_accel_decay);
  if (DAT_00e1b8 < 1) {
    DAT_00e1b8 = 0;
  }
  sVar2 = lib_mul_u16_shrn_sat(DAT_00e1b8,c_revlim_accel_gain,0xd);
  v_revlim_rpm_pred = sVar2 + DAT_00e1b6;
  DAT_00e1ba = v_rpm;
  v_revlim_rpm_err = lib_sub_u16_sat_s16(v_rpm_limit,v_revlim_rpm_pred);
  if ((v_idle_revlim_flags & 0x400) == 0) {
    uVar3 = lib_add_sat_u16(v_rpm_limit,c_revlim_hardcut_margin);
  }
  else {
    uVar3 = lib_add_sat_u16(v_rpm_limit,c_revlim_limp_hardcut);
  }
  if ((v_idle_revlim_flags & 0x20) == 0) {
    if (v_revlim_rpm_err < 0) {
      v_idle_revlim_flags = v_idle_revlim_flags | 0x20;
      DAT_00e1a8 = v_tq_act_ind;
LAB_0c86fe:
      if (uVar3 < v_rpm) {
        v_idle_revlim_flags = v_idle_revlim_flags | 0x40;
      }
    }
  }
  else if ((v_revlim_rpm_err < 0) || (v_tq_revlim < v_tq_ind_req)) {
    if ((v_idle_revlim_flags & 0x40) == 0) goto LAB_0c86fe;
    if (v_rpm < v_rpm_limit) {
      v_idle_revlim_flags = v_idle_revlim_flags & 0xffbf;
      uVar4 = lib_mul_s16_u16_sat(v_revlim_rpm_err,c_revlim_pi_p);
      DAT_00e1ae = lib_sub_sat_s16(-DAT_00e1a8,uVar4);
      DAT_00e1ac = 0;
    }
  }
  else {
    v_idle_revlim_flags = v_idle_revlim_flags & 0xff9f;
    DAT_00e1ac = 0;
    DAT_00e1ae = 0;
    DAT_00e1b0 = 0;
    DAT_00e1aa = 0;
  }
  if ((v_idle_revlim_flags & 0x20) == 0) {
    v_tq_revlim = c_revlim_tq_inactive;
  }
  else if ((v_idle_revlim_flags & 0x40) == 0) {
    DAT_00e1b2 = lib_mul_s16_u16_sat(v_revlim_rpm_err,c_revlim_pi_i);
    uVar5 = CONCAT22(DAT_00e1ae,DAT_00e1ac);
    if ((-1 < DAT_00e1aa) || (0 < DAT_00e1b2)) {
      uVar5 = lib_mul_s16_u16_s32(DAT_00e1b2,0x100);
      uVar5 = lib_add_sat_s32(DAT_00e1ac,DAT_00e1ae,(short)uVar5,(short)((uint)uVar5 >> 0x10));
    }
    DAT_00e1ae = (undefined2)((uint)uVar5 >> 0x10);
    DAT_00e1ac = (undefined2)uVar5;
    DAT_00e1b0 = lib_mul_s16_u16_sat(v_revlim_rpm_err,c_revlim_pi_p);
    DAT_00e1be = lib_add_sat_s16(DAT_00e1ae,DAT_00e1b0);
    DAT_00e1aa = lib_add_sat_s16(DAT_00e1a8,DAT_00e1be);
    v_tq_revlim = DAT_00e1aa;
    if (DAT_00e1aa < 1) {
      v_tq_revlim = 0;
    }
  }
  else {
    v_tq_revlim = 0;
  }
  if ((v_idle_revlim_flags & 0x20) == 0) {
    DAT_00e1a4 = c_revlim_ovr_delay;
    return;
  }
  if (v_revlim_peak_rpm < v_rpm) {
    v_revlim_peak_rpm = v_rpm;
  }
  if ((v_eng_flags & 0x20) == 0) {
    DAT_00e1a4 = c_revlim_ovr_delay;
    uVar3 = c_revlim_ovr_rpm;
    if (c_revlim_ovr_by_rpm == '\0') {
      v_idle_revlim_flags = v_idle_revlim_flags & 0xff7f | ((v_idle_revlim_flags & 0x40) >> 6) << 7;
      goto LAB_0c87f2;
    }
joined_r0x0c87ca:
    if (uVar3 < v_rpm) {
      v_idle_revlim_flags = v_idle_revlim_flags | 0x80;
      goto LAB_0c87f2;
    }
  }
  else {
    if (DAT_00e1a4 != 0) {
      DAT_00e1a4 = DAT_00e1a4 + -1;
    }
    uVar3 = c_revlim_ovr_rpm_b;
    if (DAT_00e1a4 == 0) goto joined_r0x0c87ca;
  }
  v_idle_revlim_flags = v_idle_revlim_flags & 0xff7f;
LAB_0c87f2:
  if ((v_idle_revlim_flags & 0x80) != 0) {
    if (((v_idle_revlim_flags & 0x100) == 0) && (v_revlim_ovr_events != -1)) {
      v_revlim_ovr_events = v_revlim_ovr_events + '\x01';
    }
    if (v_revlim_ovr_ticks != -1) {
      v_revlim_ovr_ticks = v_revlim_ovr_ticks + 1;
    }
  }
  v_idle_revlim_flags = v_idle_revlim_flags & 0xfeff | ((v_idle_revlim_flags & 0x80) >> 7) << 8;
  return;
}


/* ---- disassembly ----
0c8590  mov [-r0],r8
0c8592  mov r12,0xe1b4
0c8596  mov r13,0xe15a
0c859a  mov r14,0x67e
0c859e  calls 0x0a438a
0c85a2  mov 0xe1b4,r4
0c85a6  mov r12,#0x4a2
0c85aa  mov r13,#0x1d
0c85ae  movbz r14,0xcada
0c85b2  calls 0x0a3002
0c85b6  mov r12,#0x3066
0c85ba  mov r13,#0x1d
0c85be  calls 0x0a3168
0c85c2  addb RL4,#0x80
0c85c6  movbs r12,RL4
0c85c8  movbs r13,0xcadb
0c85cc  cmp r13,r12
0c85ce  jmpr cc_SLE,0x0c85da
0c85d0  movb RL1,0xcadb
0c85d4  movb 0xcae6,RL1
0c85d8  jmpr cc_UC,0x0c85ec
0c85da  LAB_0c85da: mov r1,r12
0c85dc  movbs r12,RL1
0c85de  movbs r8,0x9ea
0c85e2  sub r12,r8
0c85e4  cmp r13,r12
0c85e6  jmpr cc_SGE,0x0c85ec
0c85e8  movb 0xcae6,0xff1c
0c85ec  LAB_0c85ec: movb RL1,0xcae6
0c85f0  cmpb RL1,#0x0
0c85f2  jmpr cc_SLE,0x0c860e
0c85f4  movbs r12,RL1
0c85f6  movbz r13,0x334
0c85fa  calls 0x0a49da
0c85fe  mov r13,r4
0c8600  mov r12,0xe1b4
0c8604  calls 0x0a42f4
0c8608  mov 0xe1b6,r4
0c860c  jmpr cc_UC,0x0c8616
0c860e  LAB_0c860e: mov r8,0xe1b4
0c8612  mov 0xe1b6,r8
0c8616  LAB_0c8616: mov r12,0xe15a
0c861a  mov r13,0xe1ba
0c861e  calls 0x0a4e66
0c8622  mov r12,r4
0c8624  add r12,0xe1b8
0c8628  mov r13,0x676
0c862c  calls 0x0a4a42
0c8630  mov r8,r4
0c8632  cmp r8,#0x0
0c8634  jmpr cc_SLE,0x0c863c
0c8636  mov 0xe1b8,r8
0c863a  jmpr cc_UC,0x0c8640
0c863c  LAB_0c863c: mov 0xe1b8,0xff1c
0c8640  LAB_0c8640: mov r12,0xe1b8
0c8644  mov r13,0x674
0c8648  mov r14,#0xd
0c864a  calls 0x0a4b52
0c864e  add r4,0xe1b6
0c8652  mov 0xe1bc,r4
0c8656  mov r8,0xe15a
0c865a  mov 0xe1ba,r8
0c865e  mov r12,0xe1c0
0c8662  mov r13,r4
0c8664  calls 0x0a4e66
0c8668  mov 0xe1a6,r4
0c866c  jnb 0xfd5e.0xa,0x0c8680
0c8670  mov r12,0xe1c0
0c8674  mov r13,0x3a5c
0c8678  calls 0x0a42e6
0c867c  mov r8,r4
0c867e  jmpr cc_UC,0x0c868e
0c8680  LAB_0c8680: mov r12,0xe1c0
0c8684  mov r13,0x4fe
0c8688  calls 0x0a42e6
0c868c  mov r8,r4
0c868e  LAB_0c868e: jnb 0xfd5e.0x5,0x0c86ec
0c8692  mov r12,0xe1a6
0c8696  cmp r12,#0x0
0c8698  jmpr cc_SLT,0x0c86ba
0c869a  mov r13,0xe19e
0c869e  cmp r13,0xe588
0c86a2  jmpr cc_SLT,0x0c86ba
0c86a4  bclr 0xfd5e.0x5
0c86a6  bclr 0xfd5e.0x6
0c86a8  mov 0xe1ac,0xff1c
0c86ac  mov 0xe1ae,0xff1c
0c86b0  mov 0xe1b0,0xff1c
0c86b4  mov 0xe1aa,0xff1c
0c86b8  jmpr cc_UC,0x0c8706
0c86ba  LAB_0c86ba: jnb 0xfd5e.0x6,0x0c86fe
0c86be  mov r8,0xe15a
0c86c2  cmp r8,0xe1c0
0c86c6  jmpr cc_NC,0x0c8706
0c86c8  bclr 0xfd5e.0x6
0c86ca  mov r12,0xe1a6
0c86ce  movbz r13,0x18c
0c86d2  calls 0x0a49da
0c86d6  mov r13,r4
0c86d8  mov r12,0xe1a8
0c86dc  neg r12
0c86de  calls 0x0a4e2a
0c86e2  mov 0xe1ae,r4
0c86e6  mov 0xe1ac,0xff1c
0c86ea  jmpr cc_UC,0x0c8706
0c86ec  LAB_0c86ec: mov r12,0xe1a6
0c86f0  cmp r12,#0x0
0c86f2  jmpr cc_SGE,0x0c8706
0c86f4  bset 0xfd5e.0x5
0c86f6  mov r13,0xcff0
0c86fa  mov 0xe1a8,r13
0c86fe  LAB_0c86fe: cmp r8,0xe15a
0c8702  jmpr cc_NC,0x0c8706
0c8704  bset 0xfd5e.0x6
0c8706  LAB_0c8706: jnb 0xfd5e.0x5,0x0c8794
0c870a  jnb 0xfd5e.0x6,0x0c8716
0c870e  mov 0xe19e,0xff1c
0c8712  jmpa cc_UC,0x0c879c
0c8716  LAB_0c8716: mov r12,0xe1a6
0c871a  mov r13,0x5a6
0c871e  calls 0x0a49da
0c8722  mov 0xe1b2,r4
0c8726  mov r8,0xe1aa
0c872a  cmp r8,#0x0
0c872c  jmpr cc_SGE,0x0c8732
0c872e  cmp r4,#0x0
0c8730  jmpr cc_SLE,0x0c8756
0c8732  LAB_0c8732: mov r12,0xe1b2
0c8736  mov r13,#0x100
0c873a  calls 0x0a4a96
0c873e  mov r14,r4
0c8740  mov r15,r5
0c8742  mov r12,0xe1ac
0c8746  mov r13,0xe1ae
0c874a  calls 0x0a4290
0c874e  mov 0xe1ac,r4
0c8752  mov 0xe1ae,r5
0c8756  LAB_0c8756: mov r12,0xe1a6
0c875a  movbz r13,0x18c
0c875e  calls 0x0a49da
0c8762  mov 0xe1b0,r4
0c8766  mov r12,0xe1ae
0c876a  mov r13,r4
0c876c  calls 0x0a4270
0c8770  mov 0xe1be,r4
0c8774  mov r12,0xe1a8
0c8778  mov r13,r4
0c877a  calls 0x0a4270
0c877e  mov 0xe1aa,r4
0c8782  cmp r4,#0x0
0c8784  jmpr cc_SLE,0x0c878c
0c8786  mov r8,0xe1aa
0c878a  jmpr cc_UC,0x0c878e
0c878c  LAB_0c878c: mov r8,#0x0
0c878e  LAB_0c878e: mov 0xe19e,r8
0c8792  jmpr cc_UC,0x0c879c
0c8794  LAB_0c8794: mov r8,0x9ce
0c8798  mov 0xe19e,r8
0c879c  LAB_0c879c: jnb 0xfd5e.0x5,0x0c881c
0c87a0  mov r8,0xe15a
0c87a4  cmp r8,0xe1a0
0c87a8  jmpr cc_ULE,0x0c87ae
0c87aa  mov 0xe1a0,r8
0c87ae  LAB_0c87ae: jnb 0xfdbe.0x5,0x0c87ce
0c87b2  mov r8,0xe1a4
0c87b6  jmpr cc_EQ,0x0c87bc
0c87b8  add 0xe1a4,0xff1e
0c87bc  LAB_0c87bc: mov r8,0xe1a4
0c87c0  jmpr cc_NE,0x0c87ea
0c87c2  mov r12,0xe15a
0c87c6  cmp r12,0x682
0c87ca  jmpr cc_ULE,0x0c87ea
0c87cc  jmpr cc_UC,0x0c87e6
0c87ce  LAB_0c87ce: mov r8,0x74c
0c87d2  mov 0xe1a4,r8
0c87d6  movb RL1,0x4b0
0c87da  jmpr cc_EQ,0x0c87ee
0c87dc  mov r12,0xe15a
0c87e0  cmp r12,0x680
0c87e4  jmpr cc_ULE,0x0c87ea
0c87e6  LAB_0c87e6: bset 0xfd5e.0x7
0c87e8  jmpr cc_UC,0x0c87f2
0c87ea  LAB_0c87ea: bclr 0xfd5e.0x7
0c87ec  jmpr cc_UC,0x0c87f2
0c87ee  LAB_0c87ee: bmov 0xfd5e.0x7,0xfd5e.0x6
0c87f2  LAB_0c87f2: jnb 0xfd5e.0x7,0x0c8816
0c87f6  jb 0xfd5e.0x8,0x0c8808
0c87fa  movb RL1,0xcae5
0c87fe  cmpb RL1,#0xff
0c8802  jmpr cc_NC,0x0c8808
0c8804  subb 0xcae5,0xff1e
0c8808  LAB_0c8808: mov r8,0xe1a2
0c880c  cmp r8,#0xffff
0c8810  jmpr cc_NC,0x0c8816
0c8812  sub 0xe1a2,0xff1e
0c8816  LAB_0c8816: bmov 0xfd5e.0x8,0xfd5e.0x7
0c881a  jmpr cc_UC,0x0c8824
0c881c  LAB_0c881c: mov r8,0x74c
0c8820  mov 0xe1a4,r8
0c8824  LAB_0c8824: mov r8,[r0+]
0c8826  rets
*/
