// mon_load_plaus_check @ 09464e  (764 bytes)

/* slot 1 (40 ms, flow 0xE3C5): TPS1/2 -> 0xE25E/0xE25F (fallback 0xF3F5C=240); |TPS1-TPS2|>0xF3F5D
   (BBC=17, BGA=37) >0xF3F43 -> 0xFD52.3 (sub 9); load model 0xFF6DF*density 0x93F68 PT1 k=0xF3F3A
   -> 0xE474; main load 0xD047 < model-0xFF71F >0xF3F40 (800 rpm) -> 0xFD52.2 (sub 10) (S75 0a51e8)
    */

void mon_load_plaus_check(void)

{
  bool bVar1;
  undefined2 uVar2;
  char cVar3;
  char cVar4;
  short sVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined1 uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  
  cVar3 = v_mon_flow_slot1;
  v_mon_flow_slot1 = cVar3 + '\a';
  uVar10 = v_mon_cpl_bits_a;
  uVar11 = PSW;
  PSW = uVar11 & 0xffbf | ((uVar10 & 0x80) >> 7 ^ 1) << 6;
  uVar10 = PSW;
  if ((uVar10 & 1) != 0) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  uVar10 = v_mon_load_model_filt;
  uVar11 = v_mon_load_model_filt_cpl;
  if (uVar10 != ~uVar11) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  bVar8 = v_mon_load_copy;
  bVar7 = v_mon_load_copy_cpl;
  if (bVar8 != (byte)~bVar7) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  uVar10 = v_mon_cpl_bits_a;
  uVar11 = PSW;
  PSW = uVar11 & 0xffbf | ((uVar10 & 0x100) >> 8 ^ 1) << 6;
  uVar10 = PSW;
  if ((uVar10 & 1) != 0) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  bVar8 = v_mon_load_raw;
  bVar7 = v_mon_load_raw_cpl;
  if (bVar8 != (byte)~bVar7) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  bVar8 = v_mon_tps1;
  bVar7 = v_mon_tps1_cpl;
  if (bVar8 != (byte)~bVar7) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  bVar8 = v_mon_tps2;
  bVar7 = v_mon_tps2_cpl;
  if (bVar8 != (byte)~bVar7) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  bVar8 = v_mon_load_plaus_cnt;
  bVar7 = v_mon_load_plaus_cnt_cpl;
  if (bVar8 != (byte)~bVar7) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  bVar8 = v_mon_tps_diff_cnt;
  bVar7 = v_mon_tps_diff_cnt_cpl;
  if (bVar8 != (byte)~bVar7) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  uVar10 = v_mon_enable_flags;
  if ((uVar10 & 0x8000) == 0) {
    v_mon_load_model_filt = 0;
    v_mon_load_model_filt_cpl = 0xffff;
    sVar5 = v_mon_load_model_filt;
    if (sVar5 != 0) {
      uVar10 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar10 | 0x80;
      uVar10 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar10 & 0xbfff;
    }
    goto LAB_094938;
  }
  uVar10 = DAT_00d4ee;
  uVar2 = v_thr_nvm_stop1_lo;
  uVar10 = lib_sub_sat_u16(uVar10 & 0x3ff,uVar2);
  uVar10 = uVar10 >> 2;
  bVar7 = (byte)uVar10;
  v_mon_tps1 = bVar7;
  v_mon_tps1_cpl = ~bVar7;
  bVar8 = v_mon_tps1;
  if (bVar7 != bVar8) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar2 = v_thr_nvm_stop2_lo;
  uVar11 = DAT_00d4ea;
  uVar11 = lib_sub_sat_u16(uVar2,uVar11 & 0x3ff);
  uVar11 = uVar11 >> 2;
  bVar6 = (byte)uVar11;
  v_mon_tps2 = bVar6;
  v_mon_tps2_cpl = ~bVar6;
  bVar8 = v_mon_tps2;
  if (bVar6 != bVar8) {
    uVar12 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar12 | 0x80;
    uVar12 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar12 & 0xbfff;
  }
  uVar12 = DAT_00fd7c;
  if ((uVar12 & 0x1000) == 0) {
    uVar12 = DAT_00fd7c;
    if ((uVar12 & 0x800) == 0) {
      lib_axis_set_b_u8((short)&DAT_0f35e4,0x3f,(bVar7 >> 1) + (bVar6 >> 1));
      bVar1 = true;
    }
    else {
      lib_axis_set_b_u8((short)&DAT_0f35e4,0x3f,uVar11 & 0xff);
      bVar1 = false;
    }
  }
  else {
    uVar12 = DAT_00fd7c;
    if ((uVar12 & 0x800) == 0) {
      lib_axis_set_b_u8((short)&DAT_0f35e4,0x3f,uVar10 & 0xff);
      bVar1 = false;
    }
    else {
      lib_axis_set_b_u8((short)&DAT_0f35e4,0x3f,c_mon_tps_fallback);
      bVar1 = false;
    }
  }
  uVar9 = v_mon_rpm;
  lib_axis_set_a_u8(0x3589,0x3f,uVar9);
  bVar7 = lib_split2d_u8(0x36df,0x3f);
  v_mon_load_raw = bVar7;
  v_mon_load_raw_cpl = ~bVar7;
  bVar8 = v_mon_load_raw;
  if (bVar8 != bVar7) {
    uVar12 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar12 | 0x80;
    uVar12 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar12 & 0xbfff;
  }
  bVar8 = lib_absdiff_u8(uVar10 & 0xff,uVar11 & 0xff);
  if ((((c_mon_tps_diff_tol < bVar8) && (bVar8 = v_mon_rpm, c_mon_tps_diff_rpm_min < bVar8)) &&
      (bVar1)) && (uVar10 = DAT_00fd7c, (uVar10 & 0x8000) == 0)) {
    mon_cnt_inc(0xe263,0xe266,c_mon_tps_diff_step,c_mon_tps_diff_lim);
    uVar10 = PSW;
    if ((uVar10 & 0x40) != 0) {
      uVar10 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar10 | 8;
      uVar10 = v_mon_cpl_bits_a;
      v_mon_cpl_bits_a = uVar10 & 0xfeff;
      uVar10 = v_mon_flags_fd52;
      if ((uVar10 & 8) == 0) {
        uVar10 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar10 | 0x80;
        uVar10 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar10 & 0xbfff;
      }
    }
  }
  else {
    mon_cnt_dec(0xe263,0xe266);
  }
  bVar8 = v_air_charge._1_1_;
  uVar10 = v_mon_load_model_filt;
  uVar11 = v_mon_load_model_filt;
  uVar12 = v_mon_load_model_filt_cpl;
  if (uVar11 != ~uVar12) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar9 = v_iat;
  uVar2 = v_air_p_ambient;
  uVar9 = lib_map2d_u8_x8y16(0x7f68,uVar9,uVar2);
  uVar12 = lib_mul_u16_u8_shr7_sat((ushort)bVar7 << 8,uVar9);
  uVar11 = uVar12;
  if (uVar10 < uVar12) {
    uVar11 = lib_lerp_u16(uVar10,uVar12,c_mon_load_pt1_k);
  }
  lib_axis_set_a_u8(0x3569,0x3f,uVar12 >> 8);
  bVar7 = v_mon_rpm;
  if (c_mon_load_plaus_rpm_min < bVar7) {
    uVar9 = lib_split1d_u8(0x371f,0x3f);
    bVar7 = lib_sub_sat_u8(uVar11 >> 8,uVar9);
    if (bVar7 <= bVar8) goto LAB_0948e8;
    mon_cnt_inc(0xe262,0xe265,c_mon_load_plaus_step,c_mon_load_plaus_lim);
    uVar10 = PSW;
    if ((uVar10 & 0x40) != 0) {
      uVar10 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar10 | 4;
      uVar10 = v_mon_cpl_bits_a;
      v_mon_cpl_bits_a = uVar10 & 0xff7f;
      uVar10 = v_mon_flags_fd52;
      if ((uVar10 & 4) == 0) {
        uVar10 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar10 | 0x80;
        uVar10 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar10 & 0xbfff;
      }
    }
  }
  else {
LAB_0948e8:
    mon_cnt_dec(0xe262,0xe265);
  }
  v_mon_load_copy = bVar8;
  v_mon_load_copy_cpl = ~bVar8;
  bVar7 = v_mon_load_copy;
  if (bVar8 != bVar7) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
  v_mon_load_model_filt = uVar11;
  v_mon_load_model_filt_cpl = ~uVar11;
  uVar10 = v_mon_load_model_filt;
  if (uVar11 != uVar10) {
    uVar10 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar10 | 0x80;
    uVar10 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar10 & 0xbfff;
  }
LAB_094938:
  cVar3 = v_mon_flow_slot1;
  cVar4 = v_mon_flow_slot1;
  v_mon_flow_slot1 = cVar4 + cVar3;
  return;
}


/* ---- disassembly ----
09464e  mov [-r0],r9
094650  mov [-r0],r8
094652  mov [-r0],r7
094654  mov [-r0],r6
094656  movb RL4,#0x7
094658  addb 0xe3c5,RL4
09465c  bmovn 0xff10.0x6,0xfdee.0x7
094660  bcmp 0xfd52.0x2,0xff10.0x6
094664  jnb 0xff10.0x0,0x09466c
094668  bset 0xfd9a.0x7
09466a  bclr 0xfdf0.0xe
09466c  LAB_09466c: mov r4,0xe474
094670  mov r5,0xe476
094674  cpl r5
094676  cmp r4,r5
094678  jmpr cc_EQ,0x09467e
09467a  bset 0xfd9a.0x7
09467c  bclr 0xfdf0.0xe
09467e  LAB_09467e: movb RL4,0xe260
094682  movb RL5,0xe264
094686  cplb RL5
094688  cmpb RL4,RL5
09468a  jmpr cc_EQ,0x094690
09468c  bset 0xfd9a.0x7
09468e  bclr 0xfdf0.0xe
094690  LAB_094690: bmovn 0xff10.0x6,0xfdee.0x8
094694  bcmp 0xfd52.0x3,0xff10.0x6
094698  jnb 0xff10.0x0,0x0946a0
09469c  bset 0xfd9a.0x7
09469e  bclr 0xfdf0.0xe
0946a0  LAB_0946a0: movb RL4,0xe261
0946a4  movb RL5,0xe269
0946a8  cplb RL5
0946aa  cmpb RL4,RL5
0946ac  jmpr cc_EQ,0x0946b2
0946ae  bset 0xfd9a.0x7
0946b0  bclr 0xfdf0.0xe
0946b2  LAB_0946b2: movb RL4,0xe25e
0946b6  movb RL5,0xe267
0946ba  cplb RL5
0946bc  cmpb RL4,RL5
0946be  jmpr cc_EQ,0x0946c4
0946c0  bset 0xfd9a.0x7
0946c2  bclr 0xfdf0.0xe
0946c4  LAB_0946c4: movb RL4,0xe25f
0946c8  movb RL5,0xe268
0946cc  cplb RL5
0946ce  cmpb RL4,RL5
0946d0  jmpr cc_EQ,0x0946d6
0946d2  bset 0xfd9a.0x7
0946d4  bclr 0xfdf0.0xe
0946d6  LAB_0946d6: movb RL4,0xe262
0946da  movb RL5,0xe265
0946de  cplb RL5
0946e0  cmpb RL4,RL5
0946e2  jmpr cc_EQ,0x0946e8
0946e4  bset 0xfd9a.0x7
0946e6  bclr 0xfdf0.0xe
0946e8  LAB_0946e8: movb RL4,0xe263
0946ec  movb RL5,0xe266
0946f0  cplb RL5
0946f2  cmpb RL4,RL5
0946f4  jmpr cc_EQ,0x0946fa
0946f6  bset 0xfd9a.0x7
0946f8  bclr 0xfdf0.0xe
0946fa  LAB_0946fa: jb 0xfd58.0xf,0x094702
0946fe  jmpa cc_UC,0x094924
094702  LAB_094702: mov r12,0xd4ee
094706  and r12,#0x3ff
09470a  mov r13,0xe780
09470e  calls 0x09909e
094712  shr r4,#0x2
094714  movb RL6,RL4
094716  movb 0xe25e,RL6
09471a  movb RL4,RL6
09471c  cplb RL4
09471e  movb 0xe267,RL4
094722  cmpb RL6,0xe25e
094726  jmpr cc_EQ,0x09472c
094728  bset 0xfd9a.0x7
09472a  bclr 0xfdf0.0xe
09472c  LAB_09472c: mov r12,0xe782
094730  mov r13,0xd4ea
094734  and r13,#0x3ff
094738  calls 0x09909e
09473c  shr r4,#0x2
09473e  movb RL7,RL4
094740  movb 0xe25f,RL7
094744  movb RL4,RL7
094746  cplb RL4
094748  movb 0xe268,RL4
09474c  cmpb RL7,0xe25f
094750  jmpr cc_EQ,0x094756
094752  bset 0xfd9a.0x7
094754  bclr 0xfdf0.0xe
094756  LAB_094756: jnb 0xfd7c.0xc,0x094784
09475a  jnb 0xfd7c.0xb,0x094772
09475e  mov r12,#0x35e4
094762  mov r13,#0x3f
094766  movbz r14,0x3f5c
09476a  calls 0x09738c
09476e  mov r9,#0x0
094770  jmpr cc_UC,0x0947b4
094772  LAB_094772: mov r12,#0x35e4
094776  mov r13,#0x3f
09477a  movbz r14,RL6
09477c  calls 0x09738c
094780  mov r9,#0x0
094782  jmpr cc_UC,0x0947b4
094784  LAB_094784: jnb 0xfd7c.0xb,0x09479a
094788  mov r12,#0x35e4
09478c  mov r13,#0x3f
094790  movbz r14,RL7
094792  calls 0x09738c
094796  mov r9,#0x0
094798  jmpr cc_UC,0x0947b4
09479a  LAB_09479a: mov r12,#0x35e4
09479e  mov r13,#0x3f
0947a2  movbz r4,RL6
0947a4  shr r4,#0x1
0947a6  movbz r5,RL7
0947a8  shr r5,#0x1
0947aa  addb RL4,RL5
0947ac  movbz r14,RL4
0947ae  calls 0x09738c
0947b2  mov r9,#0x1
0947b4  LAB_0947b4: mov r12,#0x3589
0947b8  mov r13,#0x3f
0947bc  movbz r14,0xe2ce
0947c0  calls 0x0973ea
0947c4  mov r12,#0x36df
0947c8  mov r13,#0x3f
0947cc  calls 0x097624
0947d0  movbz r8,RL4
0947d2  mov r4,r8
0947d4  movb 0xe261,RL4
0947d8  mov r4,r8
0947da  cplb RL4
0947dc  movb 0xe269,RL4
0947e0  movbz r4,0xe261
0947e4  cmp r4,r8
0947e6  jmpr cc_EQ,0x0947ec
0947e8  bset 0xfd9a.0x7
0947ea  bclr 0xfdf0.0xe
0947ec  LAB_0947ec: movbz r12,RL6
0947ee  movbz r13,RL7
0947f0  calls 0x0990e2
0947f4  cmpb RL4,0x3f5d
0947f8  jmpr cc_ULE,0x094832
0947fa  movb RL4,0xe2ce
0947fe  cmpb RL4,0x3f43
094802  jmpr cc_ULE,0x094832
094804  cmp r9,#0x0
094806  jmpr cc_EQ,0x094832
094808  jb 0xfd7c.0xf,0x094832
09480c  mov r12,#0xe263
094810  mov r13,#0xe266
094814  movbz r14,0x3f09
094818  movbz r15,0x3f18
09481c  calls 0x094002
094820  jnb 0xff10.0x6,0x09483e
094824  bset 0xfd52.0x3
094826  bclr 0xfdee.0x8
094828  jb 0xfd52.0x3,0x09483e
09482c  bset 0xfd9a.0x7
09482e  bclr 0xfdf0.0xe
094830  jmpr cc_UC,0x09483e
094832  LAB_094832: mov r12,#0xe263
094836  mov r13,#0xe266
09483a  calls 0x094046
09483e  LAB_09483e: movb RL6,0xd047
094842  mov r9,0xe474
094846  mov r4,0xe474
09484a  mov r5,0xe476
09484e  cpl r5
094850  cmp r4,r5
094852  jmpr cc_EQ,0x094858
094854  bset 0xfd9a.0x7
094856  bclr 0xfdf0.0xe
094858  LAB_094858: mov r12,#0x7f68
09485c  movbz r13,0xe311
094860  mov r14,0xd0d8
094864  calls 0x097a54
094868  movbz r13,RL4
09486a  mov r12,r8
09486c  shl r12,#0x8
09486e  calls 0x098e08
094872  mov r8,r4
094874  cmp r8,r9
094876  jmpr cc_ULE,0x094888
094878  mov r12,r9
09487a  mov r13,r8
09487c  mov r14,0x3f3a
094880  calls 0x098580
094884  mov r9,r4
094886  jmpr cc_UC,0x09488a
094888  LAB_094888: mov r9,r8
09488a  LAB_09488a: mov r12,#0x3569
09488e  mov r13,#0x3f
094892  mov r4,r8
094894  shr r4,#0x8
094896  movbz r14,RL4
094898  calls 0x0973ea
09489c  movb RL4,0xe2ce
0948a0  cmpb RL4,0x3f40
0948a4  jmpr cc_ULE,0x0948e8
0948a6  mov r12,#0x371f
0948aa  mov r13,#0x3f
0948ae  calls 0x0975ec
0948b2  movbz r13,RL4
0948b4  mov r4,r9
0948b6  shr r4,#0x8
0948b8  movbz r12,RL4
0948ba  calls 0x099064
0948be  cmpb RL6,RL4
0948c0  jmpr cc_NC,0x0948e8
0948c2  mov r12,#0xe262
0948c6  mov r13,#0xe265
0948ca  movbz r14,0x3f05
0948ce  movbz r15,0x3f14
0948d2  calls 0x094002
0948d6  jnb 0xff10.0x6,0x0948f4
0948da  bset 0xfd52.0x2
0948dc  bclr 0xfdee.0x7
0948de  jb 0xfd52.0x2,0x0948f4
0948e2  bset 0xfd9a.0x7
0948e4  bclr 0xfdf0.0xe
0948e6  jmpr cc_UC,0x0948f4
0948e8  LAB_0948e8: mov r12,#0xe262
0948ec  mov r13,#0xe265
0948f0  calls 0x094046
0948f4  LAB_0948f4: movb 0xe260,RL6
0948f8  movb RL4,RL6
0948fa  cplb RL4
0948fc  movb 0xe264,RL4
094900  cmpb RL6,0xe260
094904  jmpr cc_EQ,0x09490a
094906  bset 0xfd9a.0x7
094908  bclr 0xfdf0.0xe
09490a  LAB_09490a: mov r1,r9
09490c  mov 0xe474,r1
094910  mov r4,r9
094912  cpl r4
094914  mov 0xe476,r4
094918  cmp r1,0xe474
09491c  jmpr cc_EQ,0x094938
09491e  bset 0xfd9a.0x7
094920  bclr 0xfdf0.0xe
094922  jmpr cc_UC,0x094938
094924  LAB_094924: mov 0xe474,0xff1c
094928  mov 0xe476,0xff1e
09492c  mov r4,0xe474
094930  cmp r4,#0x0
094932  jmpr cc_EQ,0x094938
094934  bset 0xfd9a.0x7
094936  bclr 0xfdf0.0xe
094938  LAB_094938: movb RL4,0xe3c5
09493c  addb 0xe3c5,RL4
094940  mov r6,[r0+]
094942  mov r7,[r0+]
094944  mov r8,[r0+]
094946  mov r9,[r0+]
094948  rets
*/
