// mon_min_tq_check @ 0a82d2  (776 bytes)

/* WARNING: Removing unreachable block (ram,0x0a85ac) */
/* WARNING: Removing unreachable block (ram,0x0a8330) */
/* WARNING: Removing unreachable block (ram,0x0a8478) */
/* WARNING: Removing unreachable block (ram,0x0a85c2) */
/* CORRECTS mon_min_tq_check in 04_0a5.tsv: bound open (+0x7FFF) below 0x73A36 (832 rpm) ONLY while
   run-up latch 0xFD6C.0 is clear (live at all rpm once running, matching notes/11_tq.md §6.5);
   mirrors main tq_antistall_floor via 0x73A23/66/68/90A36/90A46 + Easytronic-only
   0xD396/0xE624/0xE622 branch; excess > 0x73A88 (1600) debounced 0x73A0F/0x73A1E -> 0xFD70.5
   (sub-code 14) */

void mon_min_tq_check(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  byte bVar7;
  ushort uVar8;
  
  v_mon_flow_cnt1 = v_mon_flow_cnt1 + 0xd;
  if (v_mon_tq_min != ~DAT_00e5e6) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00cb96 != (byte)~DAT_00cb9b) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar1 = (DAT_00fdfe & 0x400) >> 10 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if ((bool)((byte)((v_tq_flags & 0x20) >> 5) ^ (byte)uVar1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) == 0) goto LAB_0a85c6;
  v_mon_tq_min = v_tq_min;
  DAT_00e5e6 = ~v_tq_min;
  sVar4 = c_mon_d396_max;
  if ((v_idle_adapt_2_rpm <= c_mon_d396_max) &&
     (sVar4 = c_mon_d396_min, c_mon_d396_min <= v_idle_adapt_2_rpm)) {
    sVar4 = v_idle_adapt_2_rpm;
  }
  v_mon_d396_clamped = sVar4;
  sVar3 = lib_min_s16(v_easytronic_shift_tq,c_mon_ezt_shift_tq_max);
  sVar2 = v_easytronic_creep_tq;
  v_mon_e624_min = sVar3;
  if (((v_mon_trans_mode == '\x01') || (v_mon_trans_mode == '\x03')) && (-1 < v_easytronic_creep_tq)
     ) {
    uVar5 = lib_map1d_u16_x8(0x8a3e,v_mon_coolant);
    uVar5 = lib_mul_u16_shr16n((v_mon_idle_target >> 5) * (v_mon_idle_target >> 5),uVar5,2);
    uVar5 = lib_sub_u16_s16_sat_s16(uVar5,sVar4 >> 6);
    uVar5 = lib_mul_s16_u8_shr7_sat(uVar5,c_mon_creep_gain);
    sVar4 = lib_add_sat_s16(uVar5,sVar3 >> 6);
    if (sVar4 < 0) {
      DAT_00cb99 = 0;
    }
    else {
      DAT_00cb99 = lib_u16_to_u8_sat(sVar4);
    }
    bVar7 = DAT_00cb99;
    if ((sVar2 >> 6 < 0x100) && (bVar7 = (byte)(sVar2 >> 6), DAT_00cb99 <= bVar7)) {
      bVar7 = DAT_00cb99;
    }
  }
  else {
    DAT_00cb99 = 0;
    bVar7 = 0;
  }
  v_mon_creep_tq = bVar7;
  sVar4 = lib_map1d_u16_x16(0x8a36,v_mon_rpm_ratio);
  uVar1 = sVar4 + 0x8000;
  if (v_mon_antistall_k_f != ~DAT_00e5e8) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  v_mon_antistall_k = uVar1;
  if ((v_mon_idle_state == '\x01') && (c_mon_antistall_idle_k_en != '\0')) {
    v_mon_antistall_k_f =
         lib_lerp_s16(v_mon_antistall_k_f,uVar1,(ushort)c_mon_antistall_filt_k_idle << 8);
  }
  else {
    v_mon_antistall_k_f =
         lib_lerp_s16(v_mon_antistall_k_f,uVar1,(ushort)c_mon_antistall_filt_k << 8);
  }
  DAT_00e5e8 = ~v_mon_antistall_k_f;
  if (((((v_eng_flags & 8) == 0) || (v_mon_rpm_ratio < c_mon_antistall_unfilt_lo)) ||
      (c_mon_antistall_unfilt_hi < v_mon_rpm_ratio)) ||
     (uVar8 = v_mon_antistall_k_f, (v_mon_enable & 0x2000) != 0)) {
    uVar8 = uVar1;
  }
  v_mon_antistall_k_sel = uVar8;
  uVar5 = lib_map2d_u16_x8y8(0x8a46,v_mon_rpm,v_mon_coolant);
  uVar5 = lib_add_u16_s16_sat_s16(uVar5,v_mon_tq_loss2);
  uVar6 = lib_sub_u16_s16_sat_s16((ushort)bVar7 << 6,v_mon_tq_loss2);
  uVar6 = lib_muldiv_s16_trunc_sat(uVar6,uVar8,0x1000);
  uVar6 = lib_add_sat_s16(v_mon_idle_tq_i,uVar6);
  uVar6 = lib_add_u16_s16_sat_s16((ushort)bVar7 << 6,uVar6);
  uVar6 = lib_add_sat_s16(uVar6,v_mon_min_tq_ofs_zero);
  uVar5 = lib_max_s16(uVar6,uVar5);
  if (((v_tq_ctrl_flags & 1) == 0) && (v_mon_rpm < c_mon_min_tq_rpm_min)) {
    uVar5 = lib_add_sat_s16(uVar5,0x7fff);
  }
  v_mon_tq_min_bound = uVar5;
  if ((v_mon_enable & 0x4000) == 0) {
    v_mon_tq_min_excess = lib_sub_sat_s16(v_mon_tq_min,uVar5);
  }
  else {
    v_mon_tq_min_excess = lib_sub_sat_s16(v_mon_tq_min,v_mon_tq_loss);
  }
  if (v_mon_idle_mode == '\0') {
    sVar4 = lib_add_sat_s16(v_mon_tq_loss,c_mon_min_tq_margin);
    if ((short)v_mon_tq_min <= sVar4) goto LAB_0a8578;
    bVar7 = 1;
  }
  else {
    sVar4 = lib_add_sat_s16(uVar5,c_mon_min_tq_margin);
    if (sVar4 < (short)v_mon_tq_min) {
      bVar7 = 2;
    }
    else {
LAB_0a8578:
      bVar7 = 0;
    }
  }
  if (bVar7 == 0) {
    mon_cnt_dec(0xcb97,0xcb9a);
  }
  else {
    mon_cnt_inc(0xcb97,0xcb9a,c_mon_min_tq_step,c_mon_min_tq_limit);
    if ((PSW & 0x40) != 0) {
      v_tq_flags = v_tq_flags | 0x20;
      DAT_00fdfe = DAT_00fdfe & 0xfbff;
    }
  }
  DAT_00cb9b = ~bVar7;
  DAT_00cb96 = bVar7;
LAB_0a85c6:
  v_mon_flow_cnt1 = v_mon_flow_cnt1 >> 2;
  return;
}


/* ---- disassembly ----
0a82d2  mov [-r0],r9
0a82d4  mov [-r0],r8
0a82d6  mov [-r0],r7
0a82d8  mov [-r0],r6
0a82da  movb RL1,#0xd
0a82dc  addb 0xcf06,RL1
0a82e0  mov r12,0xe5d6
0a82e4  mov r13,0xe5e6
0a82e8  cpl r13
0a82ea  cmp r12,r13
0a82ec  jmpr cc_EQ,0x0a82f2
0a82ee  bset 0xfd94.0x7
0a82f0  bclr 0xfdfe.0xb
0a82f2  LAB_0a82f2: movb RL6,0xcb96
0a82f6  movb RL7,0xcb9b
0a82fa  cplb RL7
0a82fc  cmpb RL6,RL7
0a82fe  jmpr cc_EQ,0x0a8304
0a8300  bset 0xfd94.0x7
0a8302  bclr 0xfdfe.0xb
0a8304  LAB_0a8304: bmovn 0xff10.0x6,0xfdfe.0xa
0a8308  bcmp 0xfd70.0x5,0xff10.0x6
0a830c  jmpr cc_NN,0x0a8312
0a830e  bset 0xfd94.0x7
0a8310  bclr 0xfdfe.0xb
0a8312  LAB_0a8312: jb 0xfd5c.0x6,0x0a831a
0a8316  jmpa cc_UC,0x0a85c6
0a831a  LAB_0a831a: mov r7,0xe4d6
0a831e  mov 0xe5d6,r7
0a8322  mov r8,r7
0a8324  cpl r8
0a8326  mov 0xe5e6,r8
0a832a  cmp r7,0xe5d6
0a832e  jmpr cc_EQ,0x0a8334
0a8330  bset 0xfd94.0x7
0a8332  bclr 0xfdfe.0xb
0a8334  LAB_0a8334: mov r8,0xd396
0a8338  cmp r8,0x3a7c
0a833c  jmpr cc_SLE,0x0a8344
0a833e  mov r7,0x3a7c
0a8342  jmpr cc_UC,0x0a8358
0a8344  LAB_0a8344: mov r8,0xd396
0a8348  cmp r8,0x3a7e
0a834c  jmpr cc_SGE,0x0a8354
0a834e  mov r7,0x3a7e
0a8352  jmpr cc_UC,0x0a8358
0a8354  LAB_0a8354: mov r7,0xd396
0a8358  LAB_0a8358: mov 0xe5de,r7
0a835c  mov r12,0xe624
0a8360  mov r13,0x3a7a
0a8364  calls 0x0a4830
0a8368  mov r9,r4
0a836a  mov 0xe5e0,r9
0a836e  movb RL6,0xcabc
0a8372  cmpb RL6,#0x1
0a8374  jmpr cc_EQ,0x0a8380
0a8376  movb RL6,0xcabc
0a837a  cmpb RL6,#0x3
0a837c  jmpa cc_NE,0x0a83fe
0a8380  LAB_0a8380: mov r8,0xe622
0a8384  cmp r8,#0x0
0a8386  jmpa cc_SLT,0x0a83fe
0a838a  mov r12,#0x8a3e
0a838e  movbz r13,0xc1f1
0a8392  calls 0x0a35ae
0a8396  mov r13,r4
0a8398  mov r6,0xe13a
0a839c  shr r6,#0x5
0a839e  mov r12,0xe13a
0a83a2  shr r12,#0x5
0a83a4  mulu r6,r12
0a83a6  mov r12,0xfe0e
0a83aa  mov r14,#0x2
0a83ac  calls 0x0a4b48
0a83b0  mov r12,r4
0a83b2  mov r13,r7
0a83b4  ashr r13,#0x6
0a83b6  calls 0x0a4e4a
0a83ba  mov r12,r4
0a83bc  movbz r13,0x3a27
0a83c0  calls 0x0a4996
0a83c4  mov r12,r4
0a83c6  mov r13,r9
0a83c8  ashr r13,#0x6
0a83ca  calls 0x0a4270
0a83ce  mov r9,r4
0a83d0  cmp r9,#0x0
0a83d2  jmpr cc_SGE,0x0a83de
0a83d4  movb RL7,#0x0
0a83d6  movb RL6,RL7
0a83d8  movb 0xcb99,RL6
0a83dc  jmpr cc_UC,0x0a83ea
0a83de  LAB_0a83de: mov r12,r9
0a83e0  calls 0x0a4c94
0a83e4  movb RL6,RL4
0a83e6  movb 0xcb99,RL6
0a83ea  LAB_0a83ea: mov r12,r8
0a83ec  ashr r12,#0x6
0a83ee  cmp r12,#0xff
0a83f2  jmpr cc_SGT,0x0a8406
0a83f4  mov r7,r12
0a83f6  cmpb RL7,RL6
0a83f8  jmpr cc_NC,0x0a8406
0a83fa  mov r6,r12
0a83fc  jmpr cc_UC,0x0a8406
0a83fe  LAB_0a83fe: movb RL7,#0x0
0a8400  movb RL6,RL7
0a8402  movb 0xcb99,RL6
0a8406  LAB_0a8406: movb 0xcb98,RL6
0a840a  mov r12,#0x8a36
0a840e  mov r13,0xe13c
0a8412  calls 0x0a363a
0a8416  sub r4,#0x8000
0a841a  mov r7,r4
0a841c  mov 0xe5e2,r7
0a8420  mov r8,0xe5e4
0a8424  mov r9,0xe5e4
0a8428  mov r12,0xe5e8
0a842c  cpl r12
0a842e  cmp r9,r12
0a8430  jmpr cc_EQ,0x0a8436
0a8432  bset 0xfd94.0x7
0a8434  bclr 0xfdfe.0xb
0a8436  LAB_0a8436: movb RL1,0xcac5
0a843a  cmpb RL1,#0x1
0a843c  jmpr cc_NE,0x0a8456
0a843e  movb RL1,0x475
0a8442  jmpr cc_EQ,0x0a8456
0a8444  mov r12,r8
0a8446  mov r13,r7
0a8448  movbz r14,0x3a22
0a844c  shl r14,#0x8
0a844e  calls 0x0a4352
0a8452  mov r8,r4
0a8454  jmpr cc_UC,0x0a8466
0a8456  LAB_0a8456: mov r12,r8
0a8458  mov r13,r7
0a845a  movbz r14,0x3a23
0a845e  shl r14,#0x8
0a8460  calls 0x0a4352
0a8464  mov r8,r4
0a8466  LAB_0a8466: mov 0xe5e4,r8
0a846a  mov r9,r8
0a846c  cpl r9
0a846e  mov 0xe5e8,r9
0a8472  cmp r8,0xe5e4
0a8476  jmpr cc_EQ,0x0a847c
0a8478  bset 0xfd94.0x7
0a847a  bclr 0xfdfe.0xb
0a847c  LAB_0a847c: jnb 0xfdbe.0x3,0x0a8498
0a8480  mov r9,0xe13c
0a8484  cmp r9,0x3a68
0a8488  jmpr cc_C,0x0a8498
0a848a  mov r9,0xe13c
0a848e  cmp r9,0x3a66
0a8492  jmpr cc_UGT,0x0a8498
0a8494  jnb 0xfd5c.0xd,0x0a849a
0a8498  LAB_0a8498: mov r8,r7
0a849a  LAB_0a849a: mov 0xe5d8,r8
0a849e  mov r12,#0x8a46
0a84a2  movbz r13,0xc1e6
0a84a6  movbz r14,0xc1f1
0a84aa  calls 0x0a3b5c
0a84ae  mov r12,r4
0a84b0  mov r13,0xe5c0
0a84b4  calls 0x0a4280
0a84b8  mov r7,r4
0a84ba  movbz r12,RL6
0a84bc  shl r12,#0x6
0a84be  mov r13,0xe5c0
0a84c2  calls 0x0a4e4a
0a84c6  mov r12,r4
0a84c8  mov r13,r8
0a84ca  mov r14,#0x1000
0a84ce  calls 0x0a48dc
0a84d2  mov r8,r4
0a84d4  mov r12,0xe536
0a84d8  mov r13,r8
0a84da  calls 0x0a4270
0a84de  mov r13,r4
0a84e0  movbz r12,RL6
0a84e2  shl r12,#0x6
0a84e4  calls 0x0a4280
0a84e8  mov r8,r4
0a84ea  mov r12,r8
0a84ec  mov r13,0xe140
0a84f0  calls 0x0a4270
0a84f4  mov r12,r4
0a84f6  mov r13,r7
0a84f8  calls 0x0a4848
0a84fc  mov r8,r4
0a84fe  jb 0xfd6c.0x0,0x0a851e
0a8502  movb RL6,0xc1e6
0a8506  cmpb RL6,0x3a36
0a850a  jmpr cc_NC,0x0a851e
0a850c  mov r12,r8
0a850e  mov r13,#0x7fff
0a8512  calls 0x0a4270
0a8516  mov r8,r4
0a8518  mov 0xe5dc,r8
0a851c  jmpr cc_UC,0x0a8522
0a851e  LAB_0a851e: mov 0xe5dc,r8
0a8522  LAB_0a8522: jnb 0xfd5c.0xe,0x0a8536
0a8526  mov r12,0xe5d6
0a852a  mov r13,0xe5be
0a852e  calls 0x0a4e2a
0a8532  mov r7,r4
0a8534  jmpr cc_UC,0x0a8542
0a8536  LAB_0a8536: mov r12,0xe5d6
0a853a  mov r13,r8
0a853c  calls 0x0a4e2a
0a8540  mov r7,r4
0a8542  LAB_0a8542: mov 0xe5da,r7
0a8546  movb RL6,0xcac8
0a854a  cmpb RL6,#0x0
0a854c  jmpr cc_NE,0x0a8564
0a854e  mov r12,0xe5be
0a8552  mov r13,0x3a88
0a8556  calls 0x0a4270
0a855a  cmp r4,0xe5d6
0a855e  jmpr cc_SGE,0x0a8578
0a8560  movb RL6,#0x1
0a8562  jmpr cc_UC,0x0a857a
0a8564  LAB_0a8564: mov r12,r8
0a8566  mov r13,0x3a88
0a856a  calls 0x0a4270
0a856e  cmp r4,0xe5d6
0a8572  jmpr cc_SGE,0x0a8578
0a8574  movb RL6,#0x2
0a8576  jmpr cc_UC,0x0a857a
0a8578  LAB_0a8578: movb RL6,#0x0
0a857a  LAB_0a857a: cmpb RL6,#0x0
0a857c  jmpr cc_NE,0x0a858c
0a857e  mov r12,#0xcb97
0a8582  mov r13,#0xcb9a
0a8586  calls 0x0a4f50
0a858a  jmpr cc_UC,0x0a85b0
0a858c  LAB_0a858c: mov r12,#0xcb97
0a8590  mov r13,#0xcb9a
0a8594  movbz r14,0x3a0f
0a8598  movbz r15,0x3a1e
0a859c  calls 0x0a4f16
0a85a0  jnb 0xff10.0x6,0x0a85b0
0a85a4  bset 0xfd70.0x5
0a85a6  bclr 0xfdfe.0xa
0a85a8  jb 0xfd70.0x5,0x0a85b0
0a85ac  bset 0xfd94.0x7
0a85ae  bclr 0xfdfe.0xb
0a85b0  LAB_0a85b0: movb 0xcb96,RL6
0a85b4  movb RL7,RL6
0a85b6  cplb RL7
0a85b8  movb 0xcb9b,RL7
0a85bc  cmpb RL6,0xcb96
0a85c0  jmpr cc_EQ,0x0a85c6
0a85c2  bset 0xfd94.0x7
0a85c4  bclr 0xfdfe.0xb
0a85c6  LAB_0a85c6: movbz r6,0xcf06
0a85ca  shr r6,#0x2
0a85cc  movb 0xcf06,RL6
0a85d0  mov r6,[r0+]
0a85d2  mov r7,[r0+]
0a85d4  mov r8,[r0+]
0a85d6  mov r9,[r0+]
0a85d8  rets
*/
