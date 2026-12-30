// mon_min_tq_check @ 096eac  (460 bytes)

/* slot 1 (40 ms, flow 0xE3C5): bound 0xD450 = max((0x93FC0(idle_err)+at_term)*64+idle_i
   0xD42A+0xD18A, 0x93FD0(rpm,ECT)+loss 0xD440) (+0x7FFF below 0xF3F42=1248 rpm while !0xFD82.1);
   v_tq_min 0xD3A2 > bound debounced 0xF3F0E/0xF3F1D (1/12) -> 0xFD84.12 sub-code 6 (S75 0a82d2) */

void mon_min_tq_check(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  ushort uVar10;
  short sVar11;
  ushort uVar12;
  ushort uVar13;
  
  cVar5 = v_mon_flow_slot1;
  v_mon_flow_slot1 = cVar5 + '\r';
  uVar12 = v_mon_tq_min;
  uVar10 = v_mon_tq_min_cpl;
  if (uVar12 != ~uVar10) {
    uVar12 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar12 | 0x80;
    uVar12 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar12 & 0xbfff;
  }
  uVar12 = v_mon_cpl_bits_b;
  uVar10 = PSW;
  PSW = uVar10 & 0xffbf | ((uVar12 & 0x2000) >> 0xd ^ 1) << 6;
  uVar12 = PSW;
  if ((uVar12 & 1) != 0) {
    uVar12 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar12 | 0x80;
    uVar12 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar12 & 0xbfff;
  }
  uVar12 = v_mon_tq_min_excess;
  uVar10 = v_mon_tq_min_excess_cpl;
  if (uVar12 != ~uVar10) {
    uVar12 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar12 | 0x80;
    uVar12 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar12 & 0xbfff;
  }
  uVar12 = v_mon_tq_min_bound;
  uVar10 = v_mon_tq_min_bound_cpl;
  if (uVar12 != ~uVar10) {
    uVar12 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar12 | 0x80;
    uVar12 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar12 & 0xbfff;
  }
  bVar2 = v_mon_min_tq_cnt;
  bVar4 = v_mon_min_tq_cnt_cpl;
  if (bVar2 != (byte)~bVar4) {
    uVar12 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar12 | 0x80;
    uVar12 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar12 & 0xbfff;
  }
  uVar12 = v_mon_enable_flags;
  if ((uVar12 & 0x8000) != 0) {
    uVar6 = v_mon_idle_err;
    uVar6 = lib_map1d_u8_x8(0x7fc0,uVar6);
    uVar12 = v_sys_cfg_flags;
    if ((uVar12 & 8) == 0) {
      uVar7 = 0;
    }
    else {
      uVar8 = v_mon_idle_target;
      uVar8 = lib_mul_u16_shrn_sat(uVar8,uVar8,10);
      uVar7 = v_mon_ect;
      uVar9 = lib_map1d_u16_x8(0x7fc8,uVar7);
      uVar8 = lib_mul_u16_shr16n(uVar8,uVar9,2);
      uVar7 = lib_u16_to_u8_sat(uVar8);
    }
    v_mon_min_tq_at_term = uVar7;
    uVar1 = v_mon_rpm;
    uVar3 = v_mon_ect;
    uVar9 = lib_map2d_u16_x8y8(0x7fd0,uVar1,uVar3);
    uVar8 = v_mon_loss_tq;
    uVar10 = lib_add_u16_s16_sat_s16(uVar9,uVar8);
    sVar11 = lib_add_sat_u16(uVar6,uVar7);
    uVar8 = v_mon_idle_i_tq;
    uVar9 = lib_add_u16_s16_sat_s16(sVar11 << 6,uVar8);
    uVar8 = v_mon_min_tq_ofs_zero;
    uVar12 = lib_add_sat_s16(uVar9,uVar8);
    v_mon_tq_min_idle_bnd = uVar12;
    if ((short)uVar12 <= (short)uVar10) {
      uVar12 = uVar10;
    }
    v_mon_tq_min_base_bnd = uVar12;
    uVar10 = v_tq_flags_b;
    if (((uVar10 & 2) == 0) && (bVar2 = v_mon_rpm, bVar2 < c_mon_min_tq_crank_rpm)) {
      v_mon_tq_min_crank_ofs = 0x7fff;
      uVar12 = lib_add_sat_s16(uVar12,0x7fff);
    }
    else {
      v_mon_tq_min_crank_ofs = 0;
    }
    v_mon_tq_min_bound = uVar12;
    v_mon_tq_min_bound_cpl = ~uVar12;
    uVar10 = v_mon_tq_min_bound;
    if (uVar12 != uVar10) {
      uVar10 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar10 | 0x80;
      uVar10 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar10 & 0xbfff;
    }
    uVar10 = v_tq_min;
    uVar13 = lib_sub_sat_s16(uVar10,uVar12);
    v_mon_tq_min_excess = uVar13;
    v_mon_tq_min_excess_cpl = ~uVar13;
    uVar12 = v_mon_tq_min_excess;
    if (uVar13 != uVar12) {
      uVar12 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar12 | 0x80;
      uVar12 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar12 & 0xbfff;
    }
    if ((short)uVar13 < 1) {
      mon_cnt_dec(0xe378,0xe37a);
    }
    else {
      mon_cnt_inc(0xe378,0xe37a,c_mon_min_tq_step,c_mon_min_tq_lim);
      uVar12 = PSW;
      if ((uVar12 & 0x40) != 0) {
        uVar12 = v_mon_tq_flags;
        v_mon_tq_flags = uVar12 | 0x1000;
        uVar12 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar12 & 0xdfff;
        uVar12 = v_mon_tq_flags;
        if ((uVar12 & 0x1000) == 0) {
          uVar12 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar12 | 0x80;
          uVar12 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar12 & 0xbfff;
        }
      }
    }
    v_mon_tq_min = uVar10;
    v_mon_tq_min_cpl = ~uVar10;
    uVar12 = v_mon_tq_min;
    if (uVar10 != uVar12) {
      uVar12 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar12 | 0x80;
      uVar12 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar12 & 0xbfff;
    }
  }
  bVar2 = v_mon_flow_slot1;
  v_mon_flow_slot1 = bVar2 >> 2;
  return;
}


/* ---- disassembly ----
096eac  mov [-r0],r9
096eae  mov [-r0],r8
096eb0  mov [-r0],r7
096eb2  mov [-r0],r6
096eb4  movb RL4,#0xd
096eb6  addb 0xe3c5,RL4
096eba  mov r4,0xd44c
096ebe  mov r5,0xd458
096ec2  cpl r5
096ec4  cmp r4,r5
096ec6  jmpr cc_EQ,0x096ecc
096ec8  bset 0xfd9a.0x7
096eca  bclr 0xfdf0.0xe
096ecc  LAB_096ecc: bmovn 0xff10.0x6,0xfdf0.0xd
096ed0  bcmp 0xfd84.0xc,0xff10.0x6
096ed4  jnb 0xff10.0x0,0x096edc
096ed8  bset 0xfd9a.0x7
096eda  bclr 0xfdf0.0xe
096edc  LAB_096edc: mov r4,0xd44e
096ee0  mov r5,0xd45a
096ee4  cpl r5
096ee6  cmp r4,r5
096ee8  jmpr cc_EQ,0x096eee
096eea  bset 0xfd9a.0x7
096eec  bclr 0xfdf0.0xe
096eee  LAB_096eee: mov r4,0xd450
096ef2  mov r5,0xd45c
096ef6  cpl r5
096ef8  cmp r4,r5
096efa  jmpr cc_EQ,0x096f00
096efc  bset 0xfd9a.0x7
096efe  bclr 0xfdf0.0xe
096f00  LAB_096f00: movb RL4,0xe378
096f04  movb RL5,0xe37a
096f08  cplb RL5
096f0a  cmpb RL4,RL5
096f0c  jmpr cc_EQ,0x096f12
096f0e  bset 0xfd9a.0x7
096f10  bclr 0xfdf0.0xe
096f12  LAB_096f12: jb 0xfd58.0xf,0x096f1a
096f16  jmpa cc_UC,0x097064
096f1a  LAB_096f1a: mov r12,#0x7fc0
096f1e  movbz r13,0xe364
096f22  calls 0x0979ca
096f26  movb RL6,RL4
096f28  jnb 0xfdf4.0x3,0x096f5e
096f2c  mov r9,0xd18c
096f30  mov r12,r9
096f32  mov r13,r9
096f34  mov r14,#0xa
096f36  calls 0x098cda
096f3a  mov r9,r4
096f3c  mov r12,#0x7fc8
096f40  movbz r13,0xe305
096f44  calls 0x09808a
096f48  mov r13,r4
096f4a  mov r12,r9
096f4c  mov r14,#0x2
096f4e  calls 0x098b96
096f52  mov r12,r4
096f54  calls 0x098fac
096f58  movbz r4,RL4
096f5a  mov r9,r4
096f5c  jmpr cc_UC,0x096f60
096f5e  LAB_096f5e: mov r9,#0x0
096f60  LAB_096f60: mov r4,r9
096f62  movb 0xe379,RL4
096f66  mov r12,#0x7fd0
096f6a  movbz r13,0xe2ce
096f6e  movbz r14,0xe305
096f72  calls 0x097e3e
096f76  mov r12,r4
096f78  mov r13,0xd440
096f7c  calls 0x098570
096f80  mov r8,r4
096f82  movbz r12,RL6
096f84  mov r13,r9
096f86  calls 0x09854e
096f8a  mov r12,r4
096f8c  shl r12,#0x6
096f8e  mov r13,0xd42a
096f92  calls 0x098570
096f96  mov r12,r4
096f98  mov r13,0xd18a
096f9c  calls 0x0984b2
096fa0  mov r7,r4
096fa2  mov 0xd452,r4
096fa6  cmp r7,r8
096fa8  jmpr cc_SLE,0x096fae
096faa  jmpr cc_UC,0x096fac
096fac  LAB_096fac: jmpr cc_UC,0x096fb0
096fae  LAB_096fae: mov r7,r8
096fb0  LAB_096fb0: mov 0xd454,r7
096fb4  jb 0xfd82.0x1,0x096fd8
096fb8  movb RL4,0xe2ce
096fbc  cmpb RL4,0x3f42
096fc0  jmpr cc_NC,0x096fd8
096fc2  mov r4,#0x7fff
096fc6  mov 0xd456,r4
096fca  mov r12,r7
096fcc  mov r13,#0x7fff
096fd0  calls 0x0984b2
096fd4  mov r8,r4
096fd6  jmpr cc_UC,0x096fde
096fd8  LAB_096fd8: mov 0xd456,0xff1c
096fdc  mov r8,r7
096fde  LAB_096fde: mov 0xd450,r8
096fe2  mov r4,r8
096fe4  cpl r4
096fe6  mov 0xd45c,r4
096fea  cmp r8,0xd450
096fee  jmpr cc_EQ,0x096ff4
096ff0  bset 0xfd9a.0x7
096ff2  bclr 0xfdf0.0xe
096ff4  LAB_096ff4: mov r7,0xd3a2
096ff8  mov r12,r7
096ffa  mov r13,r8
096ffc  calls 0x09904a
097000  mov r8,r4
097002  mov 0xd44e,r8
097006  mov r4,r8
097008  cpl r4
09700a  mov 0xd45a,r4
09700e  cmp r8,0xd44e
097012  jmpr cc_EQ,0x097018
097014  bset 0xfd9a.0x7
097016  bclr 0xfdf0.0xe
097018  LAB_097018: cmp r8,#0x0
09701a  jmpr cc_SLE,0x097042
09701c  mov r12,#0xe378
097020  mov r13,#0xe37a
097024  movbz r14,0x3f0e
097028  movbz r15,0x3f1d
09702c  calls 0x094002
097030  jnb 0xff10.0x6,0x09704e
097034  bset 0xfd84.0xc
097036  bclr 0xfdf0.0xd
097038  jb 0xfd84.0xc,0x09704e
09703c  bset 0xfd9a.0x7
09703e  bclr 0xfdf0.0xe
097040  jmpr cc_UC,0x09704e
097042  LAB_097042: mov r12,#0xe378
097046  mov r13,#0xe37a
09704a  calls 0x094046
09704e  LAB_09704e: mov 0xd44c,r7
097052  mov r4,r7
097054  cpl r4
097056  mov 0xd458,r4
09705a  cmp r7,0xd44c
09705e  jmpr cc_EQ,0x097064
097060  bset 0xfd9a.0x7
097062  bclr 0xfdf0.0xe
097064  LAB_097064: movbz r4,0xe3c5
097068  shr r4,#0x2
09706a  movb 0xe3c5,RL4
09706e  mov r6,[r0+]
097070  mov r7,[r0+]
097072  mov r8,[r0+]
097074  mov r9,[r0+]
097076  rets
*/
