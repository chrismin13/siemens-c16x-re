// tq_esp_asr_intervention @ 0d293c  (422 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x83 (10 ms): ESP/TCS torque reduction from CAN2 0xD158/0xD15A (FD38.6/7) -> 0xE618
   (spark/fast) / 0xE61A (air/slow); forced enable cal 0x700C0 */

void tq_esp_asr_intervention(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar5 = v_tq_interv_flags;
  uVar4 = (PSW & 8) >> 3 ^ 1;
  if ((((v_can_rx_flags & 0x40) == 0) && ((v_can_rx_flags & 0x80) == 0)) && (uVar4 == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar2 = (PSW & 0x40) >> 6;
  if ((((v_tps_start_flags & 0x100) == 0) && ((v_ped_start_cat_flags & 2) == 0)) &&
     (((DAT_00fda4 & 0x8000) == 0 && ((v_mon_faults_a & 0x800) == 0)))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar1 = ((PSW & 0x40) >> 6) << 4;
  if ((((v_tq_interv_flags & 0x10) == 0x10) || ((v_eng_flags & 2) != 0)) ||
     (((v_eng_flags & 0x10) != 0 ||
      ((((v_eng_flags & 0x20) != 0 || ((v_flt_active_50 & 4) != 0)) ||
       ((v_flt_active_50 & 0x40) != 0)))))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar3 = (PSW & 0x40) >> 6;
  v_tq_interv_flags = v_tq_interv_flags & 0xffe2 | uVar4 << 3 | uVar2 << 2 | uVar1 | uVar3;
  if (DAT_00cba5 != '\0') {
    if (DAT_00cba5 == '\x01') {
      if (uVar3 == 0) {
        DAT_00cba5 = '\x02';
        goto LAB_0d29f6;
      }
      if (uVar2 != 0) goto LAB_0d29f6;
LAB_0d29f2:
      DAT_00cba5 = '\0';
      goto LAB_0d29f6;
    }
    if (DAT_00cba5 == '\x02') {
      if (DAT_00cba6 == '\0') {
        DAT_00cba5 = '\x03';
        goto LAB_0d29f6;
      }
    }
    else if ((DAT_00cba5 != '\x03') ||
            ((v_esp_tq_lim_fast == 0x7fff && (v_esp_tq_lim_slow == 0x7fff)))) goto LAB_0d29f2;
  }
  if ((uVar2 != 0) && (uVar3 != 0)) {
    DAT_00cba5 = '\x01';
  }
LAB_0d29f6:
  if (DAT_00cba5 == '\0') {
    v_tq_interv_flags = uVar5 & 0xffe0 | uVar4 << 3 | uVar2 << 2 | uVar1 | uVar3;
    DAT_00cba6 = c_tq_asr_hold;
    v_esp_tq_lim_slow = 0x7fff;
    v_esp_tq_lim_fast = 0x7fff;
    return;
  }
  if (DAT_00cba5 == '\x01') {
    if (((v_can_rx_flags & 0x40) == 0) && (uVar4 == 0)) {
      v_esp_tq_lim_fast = v_tq_act;
    }
    else {
      sVar6 = lib_add3_sat_s16(v_esp_tq_red_fast,ram0x0700b0,-v_tq_loss);
      if (sVar6 < 0) {
        v_esp_tq_lim_fast = 0;
      }
      else {
        v_esp_tq_lim_fast = lib_add3_sat_s16(v_esp_tq_red_fast,ram0x0700b0,-v_tq_loss);
      }
    }
    if (((v_can_rx_flags & 0x80) == 0) && ((v_tq_interv_flags & 8) == 0)) {
      v_esp_tq_lim_slow = 0x7fff;
    }
    else {
      sVar6 = lib_add3_sat_s16(v_esp_tq_red_slow,ram0x0700b2,-v_tq_loss);
      if (sVar6 < 0) {
        v_esp_tq_lim_slow = 0;
      }
      else {
        v_esp_tq_lim_slow = lib_add3_sat_s16(v_esp_tq_red_slow,ram0x0700b2,-v_tq_loss);
      }
    }
    v_tq_interv_flags = v_tq_interv_flags | 2;
    return;
  }
  if (DAT_00cba5 == '\x02') {
    if (DAT_00cba6 != '\0') {
      DAT_00cba6 = DAT_00cba6 + -1;
      return;
    }
  }
  else if (DAT_00cba5 == '\x03') {
    v_esp_tq_lim_fast = lib_add_sat_s16(v_esp_tq_lim_fast,c_tq_asr_rampout_step);
    v_esp_tq_lim_slow = lib_add_sat_s16(v_esp_tq_lim_slow,c_tq_asr_rampout_step);
  }
  return;
}


/* ---- disassembly ----
0d293c  movb RL1,0xc0
0d2940  bmovn 0xfd72.0x3,0xff10.0x3
0d2944  jb 0xfd38.0x6,0x0d2952
0d2948  jb 0xfd38.0x7,0x0d2952
0d294c  jb 0xfd72.0x3,0x0d2952
0d2950  jmpr cc_UC,0x0d2956
0d2952  LAB_0d2952: bset 0xff10.0x6
0d2954  jmpr cc_UC,0x0d2958
0d2956  LAB_0d2956: bclr 0xff10.0x6
0d2958  LAB_0d2958: bmov 0xfd72.0x2,0xff10.0x6
0d295c  jb 0xfd6a.0x8,0x0d296e
0d2960  jb 0xfd66.0x1,0x0d296e
0d2964  jb 0xfda4.0xf,0x0d296e
0d2968  jb 0xfd20.0xb,0x0d296e
0d296c  jmpr cc_UC,0x0d2972
0d296e  LAB_0d296e: bset 0xff10.0x6
0d2970  jmpr cc_UC,0x0d2974
0d2972  LAB_0d2972: bclr 0xff10.0x6
0d2974  LAB_0d2974: bmov 0xfd72.0x4,0xff10.0x6
0d2978  jmpr cc_N,0x0d2994
0d297a  jb 0xfdbe.0x1,0x0d2994
0d297e  jb 0xfdbe.0x4,0x0d2994
0d2982  jb 0xfdbe.0x5,0x0d2994
0d2986  jb 0xfda8.0x2,0x0d2994
0d298a  jnb 0xfda8.0x6,0x0d2990
0d298e  jmpr cc_UC,0x0d2994
0d2990  LAB_0d2990: bset 0xff10.0x6
0d2992  jmpr cc_UC,0x0d2996
0d2994  LAB_0d2994: bclr 0xff10.0x6
0d2996  LAB_0d2996: bmov 0xfd72.0x0,0xff10.0x6
0d299a  movb RL1,0xcba5
0d299e  jmpr cc_EQ,0x0d29e2
0d29a0  cmpb RL1,#0x1
0d29a2  jmpr cc_EQ,0x0d29ae
0d29a4  cmpb RL1,#0x2
0d29a6  jmpr cc_EQ,0x0d29c0
0d29a8  cmpb RL1,#0x3
0d29aa  jmpr cc_EQ,0x0d29ce
0d29ac  jmpr cc_UC,0x0d29f2
0d29ae  LAB_0d29ae: jb 0xfd72.0x0,0x0d29ba
0d29b2  movb RL1,#0x2
0d29b4  movb 0xcba5,RL1
0d29b8  jmpr cc_UC,0x0d29f6
0d29ba  LAB_0d29ba: jb 0xfd72.0x2,0x0d29f6
0d29be  jmpr cc_UC,0x0d29f2
0d29c0  LAB_0d29c0: movb RL1,0xcba6
0d29c4  jmpr cc_NE,0x0d29e2
0d29c6  movb RL2,#0x3
0d29c8  movb 0xcba5,RL2
0d29cc  jmpr cc_UC,0x0d29f6
0d29ce  LAB_0d29ce: mov r12,0xe618
0d29d2  cmp r12,#0x7fff
0d29d6  jmpr cc_NE,0x0d29e2
0d29d8  mov r13,0xe61a
0d29dc  cmp r13,#0x7fff
0d29e0  jmpr cc_EQ,0x0d29f2
0d29e2  LAB_0d29e2: jnb 0xfd72.0x2,0x0d29f6
0d29e6  jnb 0xfd72.0x0,0x0d29f6
0d29ea  movb RL1,#0x1
0d29ec  movb 0xcba5,RL1
0d29f0  jmpr cc_UC,0x0d29f6
0d29f2  LAB_0d29f2: movb 0xcba5,0xff1c
0d29f6  LAB_0d29f6: movb RL1,0xcba5
0d29fa  jmpr cc_EQ,0x0d2a10
0d29fc  cmpb RL1,#0x1
0d29fe  jmpr cc_EQ,0x0d2a28
0d2a00  cmpb RL1,#0x2
0d2a02  jmpa cc_EQ,0x0d2ab4
0d2a06  cmpb RL1,#0x3
0d2a08  jmpa cc_EQ,0x0d2ac0
0d2a0c  jmpa cc_UC,0x0d2ae0
0d2a10  LAB_0d2a10: bclr 0xfd72.0x1
0d2a12  movb RL1,0x2e8
0d2a16  movb 0xcba6,RL1
0d2a1a  mov r12,#0x7fff
0d2a1e  mov 0xe61a,r12
0d2a22  mov 0xe618,r12
0d2a26  rets
0d2a28  LAB_0d2a28: jb 0xfd38.0x6,0x0d2a30
0d2a2c  jnb 0xfd72.0x3,0x0d2a64
0d2a30  LAB_0d2a30: mov r12,0xd158
0d2a34  mov r13,0xb0
0d2a38  mov r14,0xe646
0d2a3c  neg r14
0d2a3e  calls 0x0a432e
0d2a42  cmp r4,#0x0
0d2a44  jmpr cc_SGE,0x0d2a4a
0d2a46  mov r12,#0x0
0d2a48  jmpr cc_UC,0x0d2a5e
0d2a4a  LAB_0d2a4a: mov r12,0xd158
0d2a4e  mov r13,0xb0
0d2a52  mov r14,0xe646
0d2a56  neg r14
0d2a58  calls 0x0a432e
0d2a5c  mov r12,r4
0d2a5e  LAB_0d2a5e: mov 0xe618,r12
0d2a62  jmpr cc_UC,0x0d2a6c
0d2a64  LAB_0d2a64: mov r12,0xe55e
0d2a68  mov 0xe618,r12
0d2a6c  LAB_0d2a6c: jb 0xfd38.0x7,0x0d2a74
0d2a70  jnb 0xfd72.0x3,0x0d2aa8
0d2a74  LAB_0d2a74: mov r12,0xd15a
0d2a78  mov r13,0xb2
0d2a7c  mov r14,0xe646
0d2a80  neg r14
0d2a82  calls 0x0a432e
0d2a86  cmp r4,#0x0
0d2a88  jmpr cc_SGE,0x0d2a8e
0d2a8a  mov r12,#0x0
0d2a8c  jmpr cc_UC,0x0d2aa2
0d2a8e  LAB_0d2a8e: mov r12,0xd15a
0d2a92  mov r13,0xb2
0d2a96  mov r14,0xe646
0d2a9a  neg r14
0d2a9c  calls 0x0a432e
0d2aa0  mov r12,r4
0d2aa2  LAB_0d2aa2: mov 0xe61a,r12
0d2aa6  jmpr cc_UC,0x0d2ab0
0d2aa8  LAB_0d2aa8: mov r12,#0x7fff
0d2aac  mov 0xe61a,r12
0d2ab0  LAB_0d2ab0: bset 0xfd72.0x1
0d2ab2  rets
0d2ab4  LAB_0d2ab4: movb RL1,0xcba6
0d2ab8  jmpr cc_EQ,0x0d2ae0
0d2aba  addb 0xcba6,0xff1e
0d2abe  rets
0d2ac0  LAB_0d2ac0: mov r12,0xe618
0d2ac4  mov r13,0x92e
0d2ac8  calls 0x0a4270
0d2acc  mov 0xe618,r4
0d2ad0  mov r12,0xe61a
0d2ad4  mov r13,0x92e
0d2ad8  calls 0x0a4270
0d2adc  mov 0xe61a,r4
0d2ae0  LAB_0d2ae0: rets
*/
