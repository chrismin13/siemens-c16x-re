// mon_idle_tq_check @ 0a78ca  (1438 bytes)

/* WARNING: Removing unreachable block (ram,0x0a7e3a) */
/* WARNING: Removing unreachable block (ram,0x0a7d84) */
/* WARNING: Removing unreachable block (ram,0x0a7c72) */
/* WARNING: Removing unreachable block (ram,0x0a7bce) */
/* WARNING: Removing unreachable block (ram,0x0a7b20) */
/* WARNING: Removing unreachable block (ram,0x0a7a4c) */
/* WARNING: Removing unreachable block (ram,0x0a7ab2) */
/* WARNING: Removing unreachable block (ram,0x0a79ec) */
/* WARNING: Removing unreachable block (ram,0x0a7a28) */
/* WARNING: Removing unreachable block (ram,0x0a7a92) */
/* WARNING: Removing unreachable block (ram,0x0a7aa6) */
/* WARNING: Removing unreachable block (ram,0x0a7baa) */
/* WARNING: Removing unreachable block (ram,0x0a7be4) */
/* WARNING: Removing unreachable block (ram,0x0a7cde) */
/* WARNING: Removing unreachable block (ram,0x0a7e16) */
/* WARNING: Removing unreachable block (ram,0x0a7e50) */
/* slot 0 (40 ms): P/D max(0xD3B4,0xD3B6) -> 0xE532 vs 0xE538
   (m_mon_idle_p_allow*m_mon_idle_p_coolant/2, margin 0x73A4D, ramp-out +0x73A4C decay 0x73A62/8000,
   off-idle cap 0x73A4F) debounced 0x73A0C/0x73A1B -> 0xFD6E.8 (sub-code 12); I 0xD3B8 -> 0xE536 vs
   0xE53A (cap 0x73A50/0x73A4B/0x73A80, ramp-out +0x73A4A decay 0x73A60/8000) debounced
   0x73A0B/0x73A1A -> 0xFD6E.9 (sub-code 11) */

void mon_idle_tq_check(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  ushort uVar8;
  byte bVar9;
  ushort uVar10;
  undefined4 uVar11;
  
  uVar8 = v_mon_idle_tq_p_max;
  v_mon_flow_cnt0 = v_mon_flow_cnt0 + 'O';
  if (v_mon_idle_tq_p != ~DAT_00e540) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  bVar9 = (byte)(v_tq_flags2 >> 8);
  if ((bool)(bVar9 & 1 ^ (byte)((DAT_00fdfe & 4) >> 2) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_tq_p_max != ~DAT_00e544) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00cb82 != (byte)~DAT_00cb88) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_p_cnt != (byte)~DAT_00cb86) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00cb80 != (byte)~DAT_00cb87) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((bVar9 & 4) >> 2 ^ (byte)((DAT_00fdfe & 8) >> 3) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar10 = PSW & 0xffbf;
  if ((v_mon_enable & 0x40) != 0) {
    if ((bool)((bVar9 & 8) >> 3 ^ (byte)((DAT_00fdfe & 0x20) >> 5) ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar4 = ((PSW & 8) >> 3 ^ 1) << 0xb;
    uVar5 = PSW & 8;
    uVar10 = DAT_00fdfe & 0xffdf;
    if ((bool)((byte)(uVar4 >> 0xb) ^ (byte)((PSW & 8) >> 3) ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      uVar10 = DAT_00fdfe & 0xf7df;
    }
    if ((bool)((bVar9 & 0x10) >> 4 ^ (byte)((uVar10 & 0x40) >> 6) ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      uVar10 = uVar10 & 0xf7ff;
    }
    v_tq_flags2 = v_tq_flags2 & 0xe7ff | uVar4 | ((PSW & 8) >> 3 ^ 1) << 0xc;
    uVar1 = PSW & 8;
    uVar2 = uVar10 & 0xffbf;
    uVar4 = (PSW & 8) >> 3 ^ 1;
    PSW = PSW & 0xffbf | uVar4 << 6;
    if ((bool)(((byte)(v_tq_flags2 >> 8) & 0x10) >> 4 ^ (byte)uVar4)) {
      v_mon_status = v_mon_status | 0x80;
      uVar2 = uVar10 & 0xf7bf;
    }
    uVar10 = v_idle_tq_p;
    if ((short)v_idle_tq_p <= (short)v_idle_tq_spark) {
      uVar10 = v_idle_tq_spark;
    }
    DAT_00e540 = ~uVar10;
    DAT_00fdfe = uVar2 | (uVar5 >> 3) << 5 | (uVar1 >> 3) << 6;
    v_mon_idle_tq_p = uVar10;
    uVar3 = lib_map1d_u8_x8(0x8a0a,v_mon_idle_err_f);
    uVar4 = lib_map1d_u8_x8(0x8a12,v_mon_coolant);
    uVar4 = lib_mul_s16_shr8_sat(uVar3,(uVar4 & 0xff) << 7);
    DAT_00e542 = ~uVar4;
    DAT_00e534 = uVar4;
    if ((v_mon_enable & 0x800) == 0) {
      uVar5 = uVar4;
      if ((DAT_00cac3 & 1) != 0) {
        if (0 < (short)uVar10) {
          if (DAT_00e53c != ~DAT_00e546) {
            v_mon_status = v_mon_status | 0x80;
            DAT_00fdfe = DAT_00fdfe & 0xf7ff;
          }
          uVar5 = lib_add_sat_s16(uVar8,DAT_00e53c);
          if (-1 < (short)uVar5) goto LAB_0a7aee;
        }
        uVar5 = 0;
      }
    }
    else {
      if ((short)uVar10 < 1) {
        uVar5 = 0;
        DAT_00e53c = 0;
        DAT_00e546 = 0xffff;
      }
      else {
        sVar6 = lib_add_u16_s16_sat_s16((ushort)c_mon_idle_p_ramp_margin << 5,uVar4);
        if (sVar6 < (short)uVar10) {
          v_tq_flags2 = v_tq_flags2 | 0x400;
          DAT_00fdfe = DAT_00fdfe & 0xfff7;
          uVar5 = uVar8;
          goto LAB_0a7aee;
        }
        uVar5 = lib_add_u16_s16_sat_s16((ushort)c_mon_idle_p_ramp_add << 5,uVar10);
        lib_mul_s16_u16_s32(-uVar10,c_mon_idle_p_decay_k);
        uVar11 = lib_div_s32();
        DAT_00e53c = lib_s32_to_s16_sat((short)uVar11,(short)((uint)uVar11 >> 0x10));
        if (DAT_00e53c == 0) {
          DAT_00e53c = 0xffff;
        }
        DAT_00e546 = ~DAT_00e53c;
      }
      v_tq_flags2 = v_tq_flags2 & 0xfbff;
      DAT_00fdfe = DAT_00fdfe | 8;
    }
LAB_0a7aee:
    sVar6 = lib_sub_sat_s16(v_mon_idle_tq_p,uVar5);
    DAT_00cb80 = lib_s16_to_s8_sat((short)(((ushort)(sVar6 >> 5) >> 10) + sVar6) >> 6);
    DAT_00cb87 = ~DAT_00cb80;
    if ((v_tq_flags2 & 0x800) == 0) {
      if (((DAT_00cac3 & 1) == 0) ||
         (((short)v_mon_idle_tq_p <= (short)uVar5 && ((v_tq_flags2 & 0x400) == 0)))) {
        if (((DAT_00cac3 & 1) != 0) || (((short)v_mon_idle_tq_p < 1 || (v_mon_idle_state != '\0'))))
        goto LAB_0a7b84;
        bVar9 = 2;
      }
      else {
        bVar9 = 1;
      }
    }
    else if (((short)uVar4 < (short)v_mon_idle_tq_p) && (v_mon_idle_state != '\0')) {
      bVar9 = 3;
    }
    else if (((short)((ushort)c_mon_idle_p_offidle_max * 0x20) < (short)v_mon_idle_tq_p) &&
            (v_mon_idle_state == '\0')) {
      bVar9 = 4;
    }
    else {
LAB_0a7b84:
      bVar9 = 0;
    }
    if (bVar9 == 0) {
      mon_cnt_dec(0xcb81,0xcb86);
    }
    else {
      mon_cnt_inc(0xcb81,0xcb86,c_mon_idle_p_step,c_mon_idle_p_limit);
      if ((PSW & 0x40) != 0) {
        v_tq_flags2 = v_tq_flags2 | 0x100;
        DAT_00fdfe = DAT_00fdfe & 0xfffb;
      }
    }
    DAT_00e544 = ~uVar5;
    DAT_00cb88 = ~bVar9;
    DAT_00cb82 = bVar9;
    v_mon_idle_tq_p_max = uVar5;
    uVar10 = PSW;
  }
  PSW = uVar10;
  uVar5 = DAT_00e53e;
  uVar4 = v_mon_idle_tq_i_max;
  uVar10 = v_idle_tq_i;
  uVar8 = (DAT_00fdfe & 0x10) >> 4 ^ 1;
  PSW = PSW & 0xffbf | uVar8 << 6;
  if ((bool)(((byte)(v_tq_flags2 >> 8) & 2) >> 1 ^ (byte)uVar8)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_tq_i != ~DAT_00e548) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_tq_i_max != ~DAT_00e54a) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00cb83 != (byte)~DAT_00cb8a) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_i_cnt != (byte)~DAT_00cb89) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00cb85 != (byte)~DAT_00cb8b) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) == 0) goto LAB_0a7e54;
  v_mon_idle_tq_i = v_idle_tq_i;
  DAT_00e548 = ~v_idle_tq_i;
  if ((v_mon_enable & 0x1000) == 0) {
    if ((DAT_00cac4 & 1) == 0) {
      uVar8 = 0x7fff;
    }
    else {
      if (DAT_00e53e != ~DAT_00e54c) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      sVar6 = lib_sub_u16_s16_sat_s16((ushort)c_mon_idle_i_offidle_max << 5,v_idle_tq_i);
      if (sVar6 < 0) {
        uVar11 = lib_add_sat_s32((short)uVar4 >> 0xf,uVar5 * 4,
                                 (((short)uVar5 >> 0xf) * 2 + (ushort)CARRY2(uVar5,uVar5)) * 2 +
                                 (ushort)CARRY2(uVar5 * 2,uVar5 * 2));
        uVar8 = lib_s32_to_s16_sat((short)uVar11,(short)((uint)uVar11 >> 0x10));
        if ((short)((ushort)c_mon_idle_i_offidle_max * 0x80) < (short)uVar8) goto LAB_0a7d4a;
      }
      uVar8 = (ushort)c_mon_idle_i_offidle_max << 7;
    }
  }
  else {
    sVar6 = lib_sub_u16_s16_sat_s16((ushort)c_mon_idle_i_offidle_max << 5,v_idle_tq_i);
    if (sVar6 < 0) {
      uVar7 = lib_add_u16_s16_sat_s16((ushort)c_mon_idle_i_ramp_add << 5,uVar10);
      uVar8 = lib_shl2_sat_s16(uVar7);
      lib_mul_s16_u16_s32(sVar6,c_mon_idle_i_decay_k);
      uVar11 = lib_div_s32();
      DAT_00e53e = lib_s32_to_s16_sat((short)uVar11,(short)((uint)uVar11 >> 0x10));
      if (DAT_00e53e == 0) {
        DAT_00e53e = 0xffff;
      }
    }
    else {
      uVar8 = (ushort)c_mon_idle_i_offidle_max << 7;
      DAT_00e53e = 0;
    }
    DAT_00e54c = ~DAT_00e53e;
  }
LAB_0a7d4a:
  sVar6 = lib_sub_sat_s16(uVar10,(short)(((ushort)((short)uVar8 >> 1) >> 0xe) + uVar8) >> 2);
  DAT_00cb83 = lib_s16_to_s8_sat((short)(((ushort)(sVar6 >> 5) >> 10) + sVar6) >> 6);
  DAT_00cb8a = ~DAT_00cb83;
  if ((v_tq_flags2 & 0x800) == 0) {
    if (((DAT_00cac4 & 1) == 0) ||
       (((short)uVar10 <= (short)uVar8 >> 2 &&
        ((short)uVar10 <= (short)((ushort)c_mon_idle_i_max_idle * 0x20))))) {
      if (((DAT_00cac4 & 1) != 0) ||
         ((v_mon_idle_state != '\0' ||
          ((short)uVar10 <= (short)((ushort)c_mon_idle_i_offidle_max * 0x20))))) goto LAB_0a7df0;
      bVar9 = 2;
    }
    else {
      bVar9 = 1;
    }
  }
  else if (((short)((ushort)c_mon_idle_i_max_idle * 0x20) < (short)uVar10) &&
          (v_mon_idle_state != '\0')) {
    bVar9 = 3;
  }
  else if ((c_mon_idle_i_offidle_max2 < (short)uVar10) && (v_mon_idle_state == '\0')) {
    bVar9 = 4;
  }
  else {
LAB_0a7df0:
    bVar9 = 0;
  }
  if (bVar9 == 0) {
    mon_cnt_dec(0xcb84,0xcb89);
  }
  else {
    mon_cnt_inc(0xcb84,0xcb89,c_mon_idle_i_step,c_mon_idle_i_limit);
    if ((PSW & 0x40) != 0) {
      v_tq_flags2 = v_tq_flags2 | 0x200;
      DAT_00fdfe = DAT_00fdfe & 0xffef;
    }
  }
  DAT_00e54a = ~uVar8;
  DAT_00cb8b = ~bVar9;
  DAT_00cb85 = bVar9;
  v_mon_idle_tq_i_max = uVar8;
LAB_0a7e54:
  v_mon_flow_cnt0 = v_mon_flow_cnt0 << 4;
  return;
}


/* ---- disassembly ----
0a78ca  mov [-r0],r9
0a78cc  mov [-r0],r8
0a78ce  mov [-r0],r7
0a78d0  mov [-r0],r6
0a78d2  movb RL1,#0x4f
0a78d6  addb 0xcf05,RL1
0a78da  mov r12,0xe532
0a78de  mov r13,0xe540
0a78e2  cpl r13
0a78e4  cmp r12,r13
0a78e6  jmpr cc_EQ,0x0a78ec
0a78e8  bset 0xfd94.0x7
0a78ea  bclr 0xfdfe.0xb
0a78ec  LAB_0a78ec: bmovn 0xff10.0x6,0xfdfe.0x2
0a78f0  bcmp 0xfd6e.0x8,0xff10.0x6
0a78f4  jmpr cc_NN,0x0a78fa
0a78f6  bset 0xfd94.0x7
0a78f8  bclr 0xfdfe.0xb
0a78fa  LAB_0a78fa: mov r7,0xe538
0a78fe  mov r8,0xe538
0a7902  mov r9,0xe544
0a7906  cpl r9
0a7908  cmp r8,r9
0a790a  jmpr cc_EQ,0x0a7910
0a790c  bset 0xfd94.0x7
0a790e  bclr 0xfdfe.0xb
0a7910  LAB_0a7910: movb RL6,0xcb82
0a7914  movb RL1,0xcb88
0a7918  cplb RL1
0a791a  cmpb RL6,RL1
0a791c  jmpr cc_EQ,0x0a7922
0a791e  bset 0xfd94.0x7
0a7920  bclr 0xfdfe.0xb
0a7922  LAB_0a7922: movb RL6,0xcb81
0a7926  movb RL1,0xcb86
0a792a  cplb RL1
0a792c  cmpb RL6,RL1
0a792e  jmpr cc_EQ,0x0a7934
0a7930  bset 0xfd94.0x7
0a7932  bclr 0xfdfe.0xb
0a7934  LAB_0a7934: movb RL6,0xcb80
0a7938  movb RL1,0xcb87
0a793c  cplb RL1
0a793e  cmpb RL6,RL1
0a7940  jmpr cc_EQ,0x0a7946
0a7942  bset 0xfd94.0x7
0a7944  bclr 0xfdfe.0xb
0a7946  LAB_0a7946: bmovn 0xff10.0x6,0xfdfe.0x3
0a794a  bcmp 0xfd6e.0xa,0xff10.0x6
0a794e  jmpr cc_NN,0x0a7954
0a7950  bset 0xfd94.0x7
0a7952  bclr 0xfdfe.0xb
0a7954  LAB_0a7954: jb 0xfd5c.0x6,0x0a795c
0a7958  jmpa cc_UC,0x0a7be8
0a795c  LAB_0a795c: bmovn 0xff10.0x6,0xfdfe.0x5
0a7960  bcmp 0xfd6e.0xb,0xff10.0x6
0a7964  jmpr cc_NN,0x0a796a
0a7966  bset 0xfd94.0x7
0a7968  bclr 0xfdfe.0xb
0a796a  LAB_0a796a: movb RL6,#0x0
0a796c  bmov r6.0x0,0xfd4e.0x2
0a7970  cmpb RL6,#0x0
0a7972  bmovn 0xff10.0x6,0xff10.0x3
0a7976  bmov 0xfd6e.0xb,0xff10.0x6
0a797a  cmpb RL6,#0x0
0a797c  bmovn 0xff10.0x6,0xff10.0x3
0a7980  bmovn 0xfdfe.0x5,0xff10.0x6
0a7984  cmpb RL6,#0x0
0a7986  bmovn 0xff10.0x6,0xff10.0x3
0a798a  bcmp 0xfd6e.0xb,0xff10.0x6
0a798e  jmpr cc_NN,0x0a7994
0a7990  bset 0xfd94.0x7
0a7992  bclr 0xfdfe.0xb
0a7994  LAB_0a7994: bmovn 0xff10.0x6,0xfdfe.0x6
0a7998  bcmp 0xfd6e.0xc,0xff10.0x6
0a799c  jmpr cc_NN,0x0a79a2
0a799e  bset 0xfd94.0x7
0a79a0  bclr 0xfdfe.0xb
0a79a2  LAB_0a79a2: movb RL6,#0x0
0a79a4  bmov r6.0x0,0xfdbe.0x2
0a79a8  cmpb RL6,#0x0
0a79aa  bmovn 0xff10.0x6,0xff10.0x3
0a79ae  bmov 0xfd6e.0xc,0xff10.0x6
0a79b2  cmpb RL6,#0x0
0a79b4  bmovn 0xff10.0x6,0xff10.0x3
0a79b8  bmovn 0xfdfe.0x6,0xff10.0x6
0a79bc  cmpb RL6,#0x0
0a79be  bmovn 0xff10.0x6,0xff10.0x3
0a79c2  bcmp 0xfd6e.0xc,0xff10.0x6
0a79c6  jmpr cc_NN,0x0a79cc
0a79c8  bset 0xfd94.0x7
0a79ca  bclr 0xfdfe.0xb
0a79cc  LAB_0a79cc: mov r8,0xd3b4
0a79d0  mov r9,0xd3b6
0a79d4  cmp r8,r9
0a79d6  jmpr cc_SLE,0x0a79da
0a79d8  mov r9,r8
0a79da  LAB_0a79da: mov 0xe532,r9
0a79de  mov r8,r9
0a79e0  cpl r8
0a79e2  mov 0xe540,r8
0a79e6  cmp r9,0xe532
0a79ea  jmpr cc_EQ,0x0a79f0
0a79ec  bset 0xfd94.0x7
0a79ee  bclr 0xfdfe.0xb
0a79f0  LAB_0a79f0: mov r12,#0x8a0a
0a79f4  movbz r13,0xcac6
0a79f8  calls 0x0a349a
0a79fc  movbz r8,RL4
0a79fe  mov r12,#0x8a12
0a7a02  movbz r13,0xc1f1
0a7a06  calls 0x0a349a
0a7a0a  movbz r13,RL4
0a7a0c  shl r13,#0x7
0a7a0e  mov r12,r8
0a7a10  calls 0x0a4950
0a7a14  mov r8,r4
0a7a16  mov 0xe534,r8
0a7a1a  mov r6,r8
0a7a1c  cpl r6
0a7a1e  mov 0xe542,r6
0a7a22  cmp r8,0xe534
0a7a26  jmpr cc_EQ,0x0a7a2c
0a7a28  bset 0xfd94.0x7
0a7a2a  bclr 0xfdfe.0xb
0a7a2c  LAB_0a7a2c: jnb 0xfd5c.0xb,0x0a7ab8
0a7a30  cmp r9,#0x0
0a7a32  jmpr cc_SLE,0x0a7a94
0a7a34  movbz r12,0x3a4d
0a7a38  shl r12,#0x5
0a7a3a  mov r13,r8
0a7a3c  calls 0x0a4280
0a7a40  cmp r4,r9
0a7a42  jmpr cc_SGE,0x0a7a4e
0a7a44  bset 0xfd6e.0xa
0a7a46  bclr 0xfdfe.0x3
0a7a48  jb 0xfd6e.0xa,0x0a7aee
0a7a4c  jmpr cc_UC,0x0a7ab2
0a7a4e  LAB_0a7a4e: movbz r12,0x3a4c
0a7a52  shl r12,#0x5
0a7a54  mov r13,r9
0a7a56  calls 0x0a4280
0a7a5a  mov r7,r4
0a7a5c  mov r12,r9
0a7a5e  neg r12
0a7a60  mov r13,0x3a62
0a7a64  calls 0x0a4a96
0a7a68  mov r10,#0x1f40
0a7a6c  mov r11,#0x0
0a7a6e  calls 0x0dfe54
0a7a72  mov r12,r4
0a7a74  mov r13,r5
0a7a76  calls 0x0a4c66
0a7a7a  mov r9,r4
0a7a7c  jmpr cc_NE,0x0a7a80
0a7a7e  sub r9,#0x1
0a7a80  LAB_0a7a80: mov 0xe53c,r9
0a7a84  mov r6,r9
0a7a86  cpl r6
0a7a88  mov 0xe546,r6
0a7a8c  cmp r9,0xe53c
0a7a90  jmpr cc_EQ,0x0a7aaa
0a7a92  jmpr cc_UC,0x0a7aa6
0a7a94  LAB_0a7a94: mov r7,#0x0
0a7a96  mov 0xe53c,0xff1c
0a7a9a  mov 0xe546,0xff1e
0a7a9e  mov r9,0xe53c
0a7aa2  cmp r9,#0x0
0a7aa4  jmpr cc_EQ,0x0a7aaa
0a7aa6  LAB_0a7aa6: bset 0xfd94.0x7
0a7aa8  bclr 0xfdfe.0xb
0a7aaa  LAB_0a7aaa: bclr 0xfd6e.0xa
0a7aac  bset 0xfdfe.0x3
0a7aae  jnb 0xfd6e.0xa,0x0a7aee
0a7ab2  LAB_0a7ab2: bset 0xfd94.0x7
0a7ab4  bclr 0xfdfe.0xb
0a7ab6  jmpr cc_UC,0x0a7aee
0a7ab8  LAB_0a7ab8: movb RL6,0xcac3
0a7abc  jb r6.0x0,0x0a7ac4
0a7ac0  mov r7,r8
0a7ac2  jmpr cc_UC,0x0a7aee
0a7ac4  LAB_0a7ac4: cmp r9,#0x0
0a7ac6  jmpr cc_SLE,0x0a7aec
0a7ac8  mov r9,0xe53c
0a7acc  mov r6,0xe53c
0a7ad0  mov r12,0xe546
0a7ad4  cpl r12
0a7ad6  cmp r6,r12
0a7ad8  jmpr cc_EQ,0x0a7ade
0a7ada  bset 0xfd94.0x7
0a7adc  bclr 0xfdfe.0xb
0a7ade  LAB_0a7ade: mov r12,r7
0a7ae0  mov r13,r9
0a7ae2  calls 0x0a4270
0a7ae6  mov r7,r4
0a7ae8  cmp r7,#0x0
0a7aea  jmpr cc_SGE,0x0a7aee
0a7aec  LAB_0a7aec: mov r7,#0x0
0a7aee  LAB_0a7aee: mov r12,0xe532
0a7af2  mov r13,r7
0a7af4  calls 0x0a4e2a
0a7af8  mov r12,r4
0a7afa  mov r6,r12
0a7afc  ashr r12,#0x5
0a7afe  shr r12,#0xa
0a7b00  add r12,r6
0a7b02  ashr r12,#0x6
0a7b04  calls 0x0a4d0e
0a7b08  movbs r9,RL4
0a7b0a  mov r6,r9
0a7b0c  movb 0xcb80,RL6
0a7b10  mov r1,r9
0a7b12  movb RL6,RL1
0a7b14  cplb RL6
0a7b16  movb 0xcb87,RL6
0a7b1a  cmpb RL1,0xcb80
0a7b1e  jmpr cc_EQ,0x0a7b24
0a7b20  bset 0xfd94.0x7
0a7b22  bclr 0xfdfe.0xb
0a7b24  LAB_0a7b24: jb 0xfd6e.0xb,0x0a7b5a
0a7b28  movb RL6,0xcac3
0a7b2c  jnb r6.0x0,0x0a7b3e
0a7b30  cmp r7,0xe532
0a7b34  jmpr cc_SLT,0x0a7b3a
0a7b36  jnb 0xfd6e.0xa,0x0a7b3e
0a7b3a  LAB_0a7b3a: movb RL6,#0x1
0a7b3c  jmpr cc_UC,0x0a7b86
0a7b3e  LAB_0a7b3e: movb RL6,0xcac3
0a7b42  jb r6.0x0,0x0a7b84
0a7b46  mov r8,0xe532
0a7b4a  cmp r8,#0x0
0a7b4c  jmpr cc_SLE,0x0a7b84
0a7b4e  movb RL6,0xcac5
0a7b52  cmpb RL6,#0x0
0a7b54  jmpr cc_NE,0x0a7b84
0a7b56  movb RL6,#0x2
0a7b58  jmpr cc_UC,0x0a7b86
0a7b5a  LAB_0a7b5a: cmp r8,0xe532
0a7b5e  jmpr cc_SGE,0x0a7b6c
0a7b60  movb RL6,0xcac5
0a7b64  cmpb RL6,#0x0
0a7b66  jmpr cc_EQ,0x0a7b6c
0a7b68  movb RL6,#0x3
0a7b6a  jmpr cc_UC,0x0a7b86
0a7b6c  LAB_0a7b6c: movbz r8,0x3a4f
0a7b70  shl r8,#0x5
0a7b72  cmp r8,0xe532
0a7b76  jmpr cc_SGE,0x0a7b84
0a7b78  movb RL6,0xcac5
0a7b7c  cmpb RL6,#0x0
0a7b7e  jmpr cc_NE,0x0a7b84
0a7b80  movb RL6,#0x4
0a7b82  jmpr cc_UC,0x0a7b86
0a7b84  LAB_0a7b84: movb RL6,#0x0
0a7b86  LAB_0a7b86: cmpb RL6,#0x0
0a7b88  jmpr cc_EQ,0x0a7bb0
0a7b8a  mov r12,#0xcb81
0a7b8e  mov r13,#0xcb86
0a7b92  movbz r14,0x3a0c
0a7b96  movbz r15,0x3a1b
0a7b9a  calls 0x0a4f16
0a7b9e  jnb 0xff10.0x6,0x0a7bbc
0a7ba2  bset 0xfd6e.0x8
0a7ba4  bclr 0xfdfe.0x2
0a7ba6  jb 0xfd6e.0x8,0x0a7bbc
0a7baa  bset 0xfd94.0x7
0a7bac  bclr 0xfdfe.0xb
0a7bae  jmpr cc_UC,0x0a7bbc
0a7bb0  LAB_0a7bb0: mov r12,#0xcb81
0a7bb4  mov r13,#0xcb86
0a7bb8  calls 0x0a4f50
0a7bbc  LAB_0a7bbc: mov 0xe538,r7
0a7bc0  mov r8,r7
0a7bc2  cpl r8
0a7bc4  mov 0xe544,r8
0a7bc8  cmp r7,0xe538
0a7bcc  jmpr cc_EQ,0x0a7bd2
0a7bce  bset 0xfd94.0x7
0a7bd0  bclr 0xfdfe.0xb
0a7bd2  LAB_0a7bd2: movb 0xcb82,RL6
0a7bd6  movb RL7,RL6
0a7bd8  cplb RL7
0a7bda  movb 0xcb88,RL7
0a7bde  cmpb RL6,0xcb82
0a7be2  jmpr cc_EQ,0x0a7be8
0a7be4  bset 0xfd94.0x7
0a7be6  bclr 0xfdfe.0xb
0a7be8  LAB_0a7be8: bmovn 0xff10.0x6,0xfdfe.0x4
0a7bec  bcmp 0xfd6e.0x9,0xff10.0x6
0a7bf0  jmpr cc_NN,0x0a7bf6
0a7bf2  bset 0xfd94.0x7
0a7bf4  bclr 0xfdfe.0xb
0a7bf6  LAB_0a7bf6: mov r8,0xe536
0a7bfa  mov r9,0xe548
0a7bfe  cpl r9
0a7c00  cmp r8,r9
0a7c02  jmpr cc_EQ,0x0a7c08
0a7c04  bset 0xfd94.0x7
0a7c06  bclr 0xfdfe.0xb
0a7c08  LAB_0a7c08: mov r7,0xe53a
0a7c0c  mov r8,0xe53a
0a7c10  mov r9,0xe54a
0a7c14  cpl r9
0a7c16  cmp r8,r9
0a7c18  jmpr cc_EQ,0x0a7c1e
0a7c1a  bset 0xfd94.0x7
0a7c1c  bclr 0xfdfe.0xb
0a7c1e  LAB_0a7c1e: movb RL6,0xcb83
0a7c22  movb RL1,0xcb8a
0a7c26  cplb RL1
0a7c28  cmpb RL6,RL1
0a7c2a  jmpr cc_EQ,0x0a7c30
0a7c2c  bset 0xfd94.0x7
0a7c2e  bclr 0xfdfe.0xb
0a7c30  LAB_0a7c30: movb RL6,0xcb84
0a7c34  movb RL1,0xcb89
0a7c38  cplb RL1
0a7c3a  cmpb RL6,RL1
0a7c3c  jmpr cc_EQ,0x0a7c42
0a7c3e  bset 0xfd94.0x7
0a7c40  bclr 0xfdfe.0xb
0a7c42  LAB_0a7c42: movb RL6,0xcb85
0a7c46  movb RL1,0xcb8b
0a7c4a  cplb RL1
0a7c4c  cmpb RL6,RL1
0a7c4e  jmpr cc_EQ,0x0a7c54
0a7c50  bset 0xfd94.0x7
0a7c52  bclr 0xfdfe.0xb
0a7c54  LAB_0a7c54: jb 0xfd5c.0x6,0x0a7c5c
0a7c58  jmpa cc_UC,0x0a7e54
0a7c5c  LAB_0a7c5c: mov r8,0xd3b8
0a7c60  mov 0xe536,r8
0a7c64  mov r9,r8
0a7c66  cpl r9
0a7c68  mov 0xe548,r9
0a7c6c  cmp r8,0xe536
0a7c70  jmpr cc_EQ,0x0a7c76
0a7c72  bset 0xfd94.0x7
0a7c74  bclr 0xfdfe.0xb
0a7c76  LAB_0a7c76: jnb 0xfd5c.0xc,0x0a7ce4
0a7c7a  movbz r12,0x3a50
0a7c7e  shl r12,#0x5
0a7c80  mov r13,r8
0a7c82  calls 0x0a4e4a
0a7c86  mov r9,r4
0a7c88  cmp r9,#0x0
0a7c8a  jmpr cc_SGE,0x0a7cc4
0a7c8c  movbz r12,0x3a4a
0a7c90  shl r12,#0x5
0a7c92  mov r13,r8
0a7c94  calls 0x0a4280
0a7c98  mov r12,r4
0a7c9a  calls 0x0a4c2a
0a7c9e  mov r7,r4
0a7ca0  mov r12,r9
0a7ca2  mov r13,0x3a60
0a7ca6  calls 0x0a4a96
0a7caa  mov r10,#0x1f40
0a7cae  mov r11,#0x0
0a7cb0  calls 0x0dfe54
0a7cb4  mov r12,r4
0a7cb6  mov r13,r5
0a7cb8  calls 0x0a4c66
0a7cbc  mov r9,r4
0a7cbe  jmpr cc_NE,0x0a7ccc
0a7cc0  sub r9,#0x1
0a7cc2  jmpr cc_UC,0x0a7ccc
0a7cc4  LAB_0a7cc4: movbz r7,0x3a50
0a7cc8  shl r7,#0x7
0a7cca  mov r9,#0x0
0a7ccc  LAB_0a7ccc: mov 0xe53e,r9
0a7cd0  mov r6,r9
0a7cd2  cpl r6
0a7cd4  mov 0xe54c,r6
0a7cd8  cmp r9,0xe53e
0a7cdc  jmpr cc_EQ,0x0a7d4a
0a7cde  bset 0xfd94.0x7
0a7ce0  bclr 0xfdfe.0xb
0a7ce2  jmpr cc_UC,0x0a7d4a
0a7ce4  LAB_0a7ce4: movb RL6,0xcac4
0a7ce8  jb r6.0x0,0x0a7cf2
0a7cec  mov r7,#0x7fff
0a7cf0  jmpr cc_UC,0x0a7d4a
0a7cf2  LAB_0a7cf2: mov r9,0xe53e
0a7cf6  mov r6,0xe53e
0a7cfa  mov r12,0xe54c
0a7cfe  cpl r12
0a7d00  cmp r6,r12
0a7d02  jmpr cc_EQ,0x0a7d08
0a7d04  bset 0xfd94.0x7
0a7d06  bclr 0xfdfe.0xb
0a7d08  LAB_0a7d08: movbz r12,0x3a50
0a7d0c  shl r12,#0x5
0a7d0e  mov r13,r8
0a7d10  calls 0x0a4e4a
0a7d14  cmp r4,#0x0
0a7d16  jmpr cc_SGE,0x0a7d44
0a7d18  mov r12,r7
0a7d1a  mov r13,r12
0a7d1c  ashr r13,#0xf
0a7d1e  mov r14,r9
0a7d20  mov r15,r14
0a7d22  ashr r15,#0xf
0a7d24  add r14,r14
0a7d26  addc r15,r15
0a7d28  add r14,r14
0a7d2a  addc r15,r15
0a7d2c  calls 0x0a4290
0a7d30  mov r12,r4
0a7d32  mov r13,r5
0a7d34  calls 0x0a4c66
0a7d38  mov r7,r4
0a7d3a  movbz r9,0x3a50
0a7d3e  shl r9,#0x7
0a7d40  cmp r9,r7
0a7d42  jmpr cc_SLT,0x0a7d4a
0a7d44  LAB_0a7d44: movbz r7,0x3a50
0a7d48  shl r7,#0x7
0a7d4a  LAB_0a7d4a: mov r12,r8
0a7d4c  mov r13,r7
0a7d4e  mov r6,r13
0a7d50  ashr r13,#0x1
0a7d52  shr r13,#0xe
0a7d54  add r13,r6
0a7d56  ashr r13,#0x2
0a7d58  calls 0x0a4e2a
0a7d5c  mov r12,r4
0a7d5e  mov r6,r12
0a7d60  ashr r12,#0x5
0a7d62  shr r12,#0xa
0a7d64  add r12,r6
0a7d66  ashr r12,#0x6
0a7d68  calls 0x0a4d0e
0a7d6c  movbs r9,RL4
0a7d6e  mov r6,r9
0a7d70  movb 0xcb83,RL6
0a7d74  mov r1,r9
0a7d76  movb RL6,RL1
0a7d78  cplb RL6
0a7d7a  movb 0xcb8a,RL6
0a7d7e  cmpb RL1,0xcb83
0a7d82  jmpr cc_EQ,0x0a7d88
0a7d84  bset 0xfd94.0x7
0a7d86  bclr 0xfdfe.0xb
0a7d88  LAB_0a7d88: jb 0xfd6e.0xb,0x0a7dc8
0a7d8c  movb RL6,0xcac4
0a7d90  jnb r6.0x0,0x0a7daa
0a7d94  mov r9,r7
0a7d96  ashr r9,#0x2
0a7d98  cmp r9,r8
0a7d9a  jmpr cc_SLT,0x0a7da6
0a7d9c  movbz r9,0x3a4b
0a7da0  shl r9,#0x5
0a7da2  cmp r9,r8
0a7da4  jmpr cc_SGE,0x0a7daa
0a7da6  LAB_0a7da6: movb RL6,#0x1
0a7da8  jmpr cc_UC,0x0a7df2
0a7daa  LAB_0a7daa: movb RL6,0xcac4
0a7dae  jb r6.0x0,0x0a7df0
0a7db2  movb RL6,0xcac5
0a7db6  cmpb RL6,#0x0
0a7db8  jmpr cc_NE,0x0a7df0
0a7dba  movbz r9,0x3a50
0a7dbe  shl r9,#0x5
0a7dc0  cmp r9,r8
0a7dc2  jmpr cc_SGE,0x0a7df0
0a7dc4  movb RL6,#0x2
0a7dc6  jmpr cc_UC,0x0a7df2
0a7dc8  LAB_0a7dc8: movbz r9,0x3a4b
0a7dcc  shl r9,#0x5
0a7dce  cmp r9,r8
0a7dd0  jmpr cc_SGE,0x0a7dde
0a7dd2  movb RL6,0xcac5
0a7dd6  cmpb RL6,#0x0
0a7dd8  jmpr cc_EQ,0x0a7dde
0a7dda  movb RL6,#0x3
0a7ddc  jmpr cc_UC,0x0a7df2
0a7dde  LAB_0a7dde: cmp r8,0x3a80
0a7de2  jmpr cc_SLE,0x0a7df0
0a7de4  movb RL6,0xcac5
0a7de8  cmpb RL6,#0x0
0a7dea  jmpr cc_NE,0x0a7df0
0a7dec  movb RL6,#0x4
0a7dee  jmpr cc_UC,0x0a7df2
0a7df0  LAB_0a7df0: movb RL6,#0x0
0a7df2  LAB_0a7df2: cmpb RL6,#0x0
0a7df4  jmpr cc_EQ,0x0a7e1c
0a7df6  mov r12,#0xcb84
0a7dfa  mov r13,#0xcb89
0a7dfe  movbz r14,0x3a0b
0a7e02  movbz r15,0x3a1a
0a7e06  calls 0x0a4f16
0a7e0a  jnb 0xff10.0x6,0x0a7e28
0a7e0e  bset 0xfd6e.0x9
0a7e10  bclr 0xfdfe.0x4
0a7e12  jb 0xfd6e.0x9,0x0a7e28
0a7e16  bset 0xfd94.0x7
0a7e18  bclr 0xfdfe.0xb
0a7e1a  jmpr cc_UC,0x0a7e28
0a7e1c  LAB_0a7e1c: mov r12,#0xcb84
0a7e20  mov r13,#0xcb89
0a7e24  calls 0x0a4f50
0a7e28  LAB_0a7e28: mov 0xe53a,r7
0a7e2c  mov r8,r7
0a7e2e  cpl r8
0a7e30  mov 0xe54a,r8
0a7e34  cmp r7,0xe53a
0a7e38  jmpr cc_EQ,0x0a7e3e
0a7e3a  bset 0xfd94.0x7
0a7e3c  bclr 0xfdfe.0xb
0a7e3e  LAB_0a7e3e: movb 0xcb85,RL6
0a7e42  movb RL7,RL6
0a7e44  cplb RL7
0a7e46  movb 0xcb8b,RL7
0a7e4a  cmpb RL6,0xcb85
0a7e4e  jmpr cc_EQ,0x0a7e54
0a7e50  bset 0xfd94.0x7
0a7e52  bclr 0xfdfe.0xb
0a7e54  LAB_0a7e54: movbz r6,0xcf05
0a7e58  shl r6,#0x4
0a7e5a  movb 0xcf05,RL6
0a7e5e  mov r6,[r0+]
0a7e60  mov r7,[r0+]
0a7e62  mov r8,[r0+]
0a7e64  mov r9,[r0+]
0a7e66  rets
*/
