// tq_esp_msr_intervention @ 0d37e8  (536 bytes)

/* task 0x83 (10 ms): ESP MSR drag-torque increase from CAN2 0xD15C/0xD15E (FD38.8/9) -> 0xE65A
   (spark/fast) / 0xE65C (air/slow); forced enable cal 0x700C2 */

void tq_esp_msr_intervention(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  ushort uVar6;
  undefined4 uVar7;
  
  uVar2 = (PSW & 8) >> 3 ^ 1;
  if ((((v_can_rx_flags & 0x100) == 0) && ((v_can_rx_flags & 0x200) == 0)) && (uVar2 == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar6 = (PSW & 0x40) >> 6;
  if (((((v_tq_interv_flags & 0x10) == 0) && ((v_can_flags & 0x100) == 0)) &&
      ((c_tq_msr_speed_min < v_vehicle_speed &&
       (((v_flt_active_50 & 0x40) == 0 && ((v_flt_active_50 & 4) == 0)))))) &&
     ((v_flt_active_50 & 0x100) == 0)) {
    PSW = PSW | 0x40;
  }
  else {
    PSW = PSW & 0xffbf;
  }
  uVar1 = (PSW & 0x40) >> 6;
  DAT_00fd74 = DAT_00fd74 & 0xfff1 | uVar2 << 2 | uVar6 << 3 | uVar1 << 1;
  if (DAT_00cbb5 == '\0') {
    if ((uVar1 != 0) && (uVar6 != 0)) {
      DAT_00cbb5 = '\x01';
    }
  }
  else if (((DAT_00cbb5 != '\x01') || (uVar1 == 0)) || (uVar6 == 0)) {
    DAT_00cbb5 = '\0';
  }
  if (DAT_00cbb5 == '\0') {
    DAT_00e65e = 0;
    DAT_00e660 = 0;
    DAT_00e662 = 0;
    DAT_00e664 = 0;
  }
  else {
    if (DAT_00cbb5 != '\x01') {
      return;
    }
    sVar3 = lib_add3_sat_s16(v_esp_tq_inc_fast,c_tq_msr_fast_ofs,-v_tq_loss);
    if (sVar3 < 0) {
      sVar3 = 0;
    }
    else {
      sVar3 = lib_add3_sat_s16(v_esp_tq_inc_fast,c_tq_msr_fast_ofs,-v_tq_loss);
    }
    sVar4 = lib_add3_sat_s16(v_esp_tq_inc_slow,c_tq_msr_slow_ofs,-v_tq_loss);
    if (sVar4 < 0) {
      sVar4 = 0;
    }
    else {
      sVar4 = lib_add3_sat_s16(v_esp_tq_inc_slow,c_tq_msr_slow_ofs,-v_tq_loss);
    }
    sVar5 = sVar4;
    if (sVar4 <= sVar3) {
      sVar5 = sVar3;
    }
    DAT_00e664 = lib_sub_sat_u16(sVar5,v_tq_ind_req);
    sVar5 = lib_sub_sat_s16(DAT_00e664,c_tq_msr_excess_thr);
    sVar5 = lib_add_sat_s32(DAT_00e660,DAT_00e662,sVar5 >> 0xf);
    if (sVar5 < 0) {
      uVar7 = 0;
    }
    else {
      sVar5 = lib_sub_sat_s16(DAT_00e664,c_tq_msr_excess_thr);
      uVar7 = lib_add_sat_s32(DAT_00e660,DAT_00e662,sVar5 >> 0xf);
    }
    sVar5 = (short)((uint)uVar7 >> 0x10);
    uVar6 = (ushort)uVar7;
    uVar2 = (ushort)(uVar6 < 0xff9c);
    if (sVar5 - 0x31U == uVar2 && uVar6 == 0xff9c ||
        (short)((sVar5 - 0x31U) - uVar2) < 0 !=
        (SBORROW2(sVar5,0x31) != SBORROW2(sVar5 + -0x31,(ushort)(uVar6 < 0xff9c)))) {
      sVar5 = lib_sub_sat_s16(DAT_00e664,c_tq_msr_excess_thr);
      sVar5 = lib_add_sat_s32(DAT_00e660,DAT_00e662,sVar5 >> 0xf);
      if (sVar5 < 0) {
        uVar7 = 0;
      }
      else {
        sVar5 = lib_sub_sat_s16(DAT_00e664,c_tq_msr_excess_thr);
        uVar7 = lib_add_sat_s32(DAT_00e660,DAT_00e662,sVar5 >> 0xf);
      }
    }
    else {
      uVar7 = 0x31ff9c;
    }
    DAT_00e662 = (undefined2)((uint)uVar7 >> 0x10);
    DAT_00e660 = (undefined2)uVar7;
    DAT_00e65e = lib_div_s32_s16_rnd_sat(100);
    if (DAT_00e65e < c_tq_msr_excess_sum_max) {
      v_msr_tq_min_fast = sVar3;
      if (((v_can_rx_flags & 0x100) == 0) && ((DAT_00fd74 & 4) == 0)) {
        v_msr_tq_min_fast = v_tq_act;
      }
      v_msr_tq_min_slow = sVar4;
      if (((v_can_rx_flags & 0x200) == 0) && ((DAT_00fd74 & 4) == 0)) {
        v_msr_tq_min_slow = 0;
      }
      DAT_00fd74 = DAT_00fd74 | 1;
      return;
    }
  }
  DAT_00fd74 = DAT_00fd74 & 0xfffe;
  v_msr_tq_min_slow = 0;
  v_msr_tq_min_fast = 0;
  return;
}


/* ---- disassembly ----
0d37e8  mov [-r0],r9
0d37ea  mov [-r0],r8
0d37ec  movb RL1,0xc2
0d37f0  bmovn 0xfd74.0x2,0xff10.0x3
0d37f4  jb 0xfd38.0x8,0x0d3802
0d37f8  jb 0xfd38.0x9,0x0d3802
0d37fc  jb 0xfd74.0x2,0x0d3802
0d3800  jmpr cc_UC,0x0d3806
0d3802  LAB_0d3802: bset 0xff10.0x6
0d3804  jmpr cc_UC,0x0d3808
0d3806  LAB_0d3806: bclr 0xff10.0x6
0d3808  LAB_0d3808: bmov 0xfd74.0x3,0xff10.0x6
0d380c  jnb 0xfd72.0x4,0x0d3812
0d3810  jmpr cc_UC,0x0d3832
0d3812  LAB_0d3812: jb 0xfd36.0x8,0x0d3832
0d3816  movb RL1,0xcbc6
0d381a  cmpb RL1,0x450
0d381e  jmpr cc_ULE,0x0d3832
0d3820  jb 0xfda8.0x6,0x0d3832
0d3824  jb 0xfda8.0x2,0x0d3832
0d3828  jnb 0xfda8.0x8,0x0d382e
0d382c  jmpr cc_UC,0x0d3832
0d382e  LAB_0d382e: bset 0xff10.0x6
0d3830  jmpr cc_UC,0x0d3834
0d3832  LAB_0d3832: bclr 0xff10.0x6
0d3834  LAB_0d3834: bmov 0xfd74.0x1,0xff10.0x6
0d3838  movb RL1,0xcbb5
0d383c  jmpr cc_EQ,0x0d3844
0d383e  cmpb RL1,#0x1
0d3840  jmpr cc_EQ,0x0d3854
0d3842  jmpr cc_UC,0x0d385c
0d3844  LAB_0d3844: jnb 0xfd74.0x1,0x0d3860
0d3848  jnb 0xfd74.0x3,0x0d3860
0d384c  movb RL1,#0x1
0d384e  movb 0xcbb5,RL1
0d3852  jmpr cc_UC,0x0d3860
0d3854  LAB_0d3854: jnb 0xfd74.0x1,0x0d385c
0d3858  jb 0xfd74.0x3,0x0d3860
0d385c  LAB_0d385c: movb 0xcbb5,0xff1c
0d3860  LAB_0d3860: movb RL1,0xcbb5
0d3864  jmpr cc_EQ,0x0d386e
0d3866  cmpb RL1,#0x1
0d3868  jmpr cc_EQ,0x0d388a
0d386a  jmpa cc_UC,0x0d39fa
0d386e  LAB_0d386e: mov 0xe65c,0xff1c
0d3872  mov 0xe65a,0xff1c
0d3876  mov 0xe65e,0xff1c
0d387a  mov 0xe660,0xff1c
0d387e  mov 0xe662,0xff1c
0d3882  mov 0xe664,0xff1c
0d3886  jmpa cc_UC,0x0d39f8
0d388a  LAB_0d388a: mov r12,0xd15c
0d388e  mov r13,0xbc
0d3892  mov r14,0xe646
0d3896  neg r14
0d3898  calls 0x0a432e
0d389c  cmp r4,#0x0
0d389e  jmpr cc_SGE,0x0d38a4
0d38a0  mov r9,#0x0
0d38a2  jmpr cc_UC,0x0d38b8
0d38a4  LAB_0d38a4: mov r12,0xd15c
0d38a8  mov r13,0xbc
0d38ac  mov r14,0xe646
0d38b0  neg r14
0d38b2  calls 0x0a432e
0d38b6  mov r9,r4
0d38b8  LAB_0d38b8: mov r8,r9
0d38ba  mov r12,0xd15e
0d38be  mov r13,0xbe
0d38c2  mov r14,0xe646
0d38c6  neg r14
0d38c8  calls 0x0a432e
0d38cc  cmp r4,#0x0
0d38ce  jmpr cc_SGE,0x0d38d4
0d38d0  mov r12,#0x0
0d38d2  jmpr cc_UC,0x0d38e8
0d38d4  LAB_0d38d4: mov r12,0xd15e
0d38d8  mov r13,0xbe
0d38dc  mov r14,0xe646
0d38e0  neg r14
0d38e2  calls 0x0a432e
0d38e6  mov r12,r4
0d38e8  LAB_0d38e8: mov r9,r12
0d38ea  cmp r9,r8
0d38ec  jmpr cc_SLE,0x0d38f2
0d38ee  mov r12,r9
0d38f0  jmpr cc_UC,0x0d38f4
0d38f2  LAB_0d38f2: mov r12,r8
0d38f4  LAB_0d38f4: mov r13,0xe588
0d38f8  calls 0x0a4eb2
0d38fc  mov 0xe664,r4
0d3900  mov r12,r4
0d3902  mov r13,0x9d0
0d3906  calls 0x0a4e2a
0d390a  mov r14,r4
0d390c  mov r15,r14
0d390e  ashr r15,#0xf
0d3910  mov r12,0xe660
0d3914  mov r13,0xe662
0d3918  calls 0x0a4290
0d391c  sub r4,#0x0
0d391e  subc r5,#0x0
0d3920  jmpr cc_SGE,0x0d3928
0d3922  mov r12,#0x0
0d3924  mov r13,#0x0
0d3926  jmpr cc_UC,0x0d394a
0d3928  LAB_0d3928: mov r12,0xe664
0d392c  mov r13,0x9d0
0d3930  calls 0x0a4e2a
0d3934  mov r14,r4
0d3936  mov r15,r14
0d3938  ashr r15,#0xf
0d393a  mov r12,0xe660
0d393e  mov r13,0xe662
0d3942  calls 0x0a4290
0d3946  mov r12,r4
0d3948  mov r13,r5
0d394a  LAB_0d394a: sub r12,#0xff9c
0d394e  subc r13,#0x31
0d3952  jmpr cc_SLE,0x0d395e
0d3954  mov r12,#0xff9c
0d3958  mov r13,#0x31
0d395c  jmpr cc_UC,0x0d39aa
0d395e  LAB_0d395e: mov r12,0xe664
0d3962  mov r13,0x9d0
0d3966  calls 0x0a4e2a
0d396a  mov r14,r4
0d396c  mov r15,r14
0d396e  ashr r15,#0xf
0d3970  mov r12,0xe660
0d3974  mov r13,0xe662
0d3978  calls 0x0a4290
0d397c  sub r4,#0x0
0d397e  subc r5,#0x0
0d3980  jmpr cc_SGE,0x0d3988
0d3982  mov r12,#0x0
0d3984  mov r13,#0x0
0d3986  jmpr cc_UC,0x0d39aa
0d3988  LAB_0d3988: mov r12,0xe664
0d398c  mov r13,0x9d0
0d3990  calls 0x0a4e2a
0d3994  mov r14,r4
0d3996  mov r15,r14
0d3998  ashr r15,#0xf
0d399a  mov r12,0xe660
0d399e  mov r13,0xe662
0d39a2  calls 0x0a4290
0d39a6  mov r12,r4
0d39a8  mov r13,r5
0d39aa  LAB_0d39aa: mov 0xe660,r12
0d39ae  mov 0xe662,r13
0d39b2  mov r14,#0x64
0d39b6  calls 0x0a4400
0d39ba  mov 0xe65e,r4
0d39be  cmp r4,0x91a
0d39c2  jmpr cc_SGE,0x0d39f0
0d39c4  jb 0xfd38.0x8,0x0d39cc
0d39c8  jnb 0xfd74.0x2,0x0d39d2
0d39cc  LAB_0d39cc: mov 0xe65a,r8
0d39d0  jmpr cc_UC,0x0d39da
0d39d2  LAB_0d39d2: mov r8,0xe55e
0d39d6  mov 0xe65a,r8
0d39da  LAB_0d39da: jb 0xfd38.0x9,0x0d39e2
0d39de  jnb 0xfd74.0x2,0x0d39e8
0d39e2  LAB_0d39e2: mov 0xe65c,r9
0d39e6  jmpr cc_UC,0x0d39ec
0d39e8  LAB_0d39e8: mov 0xe65c,0xff1c
0d39ec  LAB_0d39ec: bset 0xfd74.0x0
0d39ee  jmpr cc_UC,0x0d39fa
0d39f0  LAB_0d39f0: mov 0xe65a,0xff1c
0d39f4  mov 0xe65c,0xff1c
0d39f8  LAB_0d39f8: bclr 0xfd74.0x0
0d39fa  LAB_0d39fa: mov r8,[r0+]
0d39fc  mov r9,[r0+]
0d39fe  rets
*/
