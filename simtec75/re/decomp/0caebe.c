// misf_inhibit_check @ 0caebe  (616 bytes)

/* evaluates misfire inhibit conditions (load delta, spark-angle spread, rough road 0xFD64.4,
   runtime, fuel cut, min-load map 0x71C50/0x71C08) -> 0xFD62.15 */

void misf_inhibit_check(void)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  byte bVar7;
  
  if ((v_tooth_period_x120 == 0) || (v_tooth_period_x120 == -1)) {
    v_misf_start_skip = '\t';
  }
  lib_axis_set_a_u16(0x1152,0x1c,v_air_charge_pred);
  uVar3 = lib_split1d_u16((short)&m_misf_load_delta_thr,0x1c);
  uVar4 = lib_abs_s16(v_air_charge_grad);
  if ((uVar3 < uVar4) && (v_misf_inhibit_tmr < c_misf_load_d_inh_tmr)) {
    v_misf_inhibit_tmr = c_misf_load_d_inh_tmr;
  }
  bVar7 = 0;
  uVar3 = 0;
  do {
    bVar2 = bVar7;
    if (uVar3 != v_seg_cyl_cur) {
      if (uVar3 == 0) {
        bVar2 = lib_absdiff_u8(DAT_00cb0e,DAT_00cb11);
      }
      else {
        bVar2 = lib_absdiff_u8((&DAT_00cb0e)[uVar3],(&v_misf_cyl_bit)[uVar3]);
      }
      if (bVar2 <= bVar7) {
        bVar2 = bVar7;
      }
    }
    bVar7 = bVar2;
    bVar1 = (short)uVar3 < 3;
    uVar3 = uVar3 + 1;
  } while (bVar1);
  (&DAT_00cb0e)[(ushort)v_seg_cyl_cur] = (&DAT_00cd2e)[(ushort)v_seg_cyl_cur];
  if (c_misf_spark_ang_thr < bVar7) {
    v_misf_spark_ang_cnt = c_misf_spark_ang_cnt;
  }
  if (v_misf_spark_ang_cnt == '\0') {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfff7;
  }
  else {
    v_misf_spark_ang_cnt = v_misf_spark_ang_cnt + -1;
    v_misf_ols_ped_flags = v_misf_ols_ped_flags | 8;
  }
  if ((((v_misf_inhibit_tmr == 0) && ((v_misf_ols_ped_flags & 0x10) == 0)) &&
      ((v_misf_ols_ped_flags & 8) == 0)) && (c_misf_wb_rt_max <= v_run_time_100ms)) {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfffb;
  }
  else {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags | 4;
  }
  if ((v_misf_cyl_injected & v_misf_cyl_bit) == 0) {
    *(undefined1 *)((uint3)v_misf_cyl_idx + 0xcb06) = 2;
    v_misf_cyl_unfuelled = v_misf_cyl_unfuelled | v_misf_cyl_bit;
  }
  else {
    uVar3 = v_misf_cyl_idx + 0xcb06;
    if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) == '\0') {
      v_misf_cyl_unfuelled = v_misf_cyl_unfuelled & ~v_misf_cyl_bit;
    }
    else {
      *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + -1;
    }
  }
  v_mon_flags_1 = v_mon_flags_1 | 0x8000;
  if (((((char)((v_misf_ols_ped_flags & 4) >> 2) == '\0' && c_misf_min_rpm32 <= DAT_00cb0b) &&
       (v_rpm32 <= c_misf_max_rpm32)) &&
      ((v_misf_start_skip == '\0' &&
       (((v_misf_cyl_unfuelled & v_misf_cyl_bit) == 0 && ((v_flt_present_bits & 2) == 0)))))) &&
     ((((v_flt_present_bits & 4) == 0 &&
       (((((v_air_flags & 0x10) == 0 &&
          ((((v_air_sens_flags & 0x400) == 0 || (c_misf_inh_fd56_10_en == '\0')) &&
           ((v_misf_map_flags & 0x100) == 0)))) &&
         (((DAT_00fda6 & 4) == 0 && ((v_idle_revlim_flags & 0x20) == 0)))) &&
        ((v_idle_revlim_flags & 0x40) == 0)))) &&
      ((((v_tq_interv_flags & 2) == 0 && ((DAT_00fd2e & 0x2000) == 0)) &&
       (((v_pwr_flags & 0x4000) != 0 &&
        ((((v_eng_flags3 & 0x4000) == 0 || (c_misf_inh_hot_restart_en == '\0')) &&
         ((DAT_00fda0 & 0x20) == 0)))))))))) {
    lib_axis_set_a_u8(0xb83,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xb9a,0x1c,v_ect);
    if ((v_start_gear_flags & 0x80) == 0) {
      uVar5 = lib_split2d_u16((short)&m_misf_min_load_m,0x1c);
      lib_axis_set_a_u8(0xb83,0x1c,v_rpm32);
      lib_axis_set_b_u16(0x1160,0x1c,v_air_p_amb);
      uVar6 = lib_split2d_u16((short)&m_misf_min_load_baro_m,0x1c);
      v_misf_min_load_cur = lib_add_sat_u16(uVar5,uVar6);
    }
    else {
      uVar5 = lib_split2d_u16((short)&m_misf_min_load_a,0x1c);
      lib_axis_set_a_u8(0xb83,0x1c,v_rpm32);
      lib_axis_set_b_u16(0x1160,0x1c,v_air_p_amb);
      uVar6 = lib_split2d_u16((short)&m_misf_min_load_baro_a,0x1c);
      v_misf_min_load_cur = lib_add_sat_u16(uVar5,uVar6);
    }
    if (v_misf_min_load_cur <= v_air_charge_pred) {
      v_mon_flags_1 = v_mon_flags_1 & 0x7fff;
    }
  }
  else {
    v_misf_min_load_cur = 0;
  }
  DAT_00cb0b = v_rpm32;
  return;
}


/* ---- disassembly ----
0caebe  mov [-r0],r8
0caec0  mov [-r0],r7
0caec2  mov [-r0],r6
0caec4  mov r8,0xf744
0caec8  jmpr cc_EQ,0x0caed0
0caeca  cmp r8,#0xffff
0caece  jmpr cc_NE,0x0caed6
0caed0  LAB_0caed0: movb RL6,#0x9
0caed2  movb 0xcb03,RL6
0caed6  LAB_0caed6: mov r12,#0x1152
0caeda  mov r13,#0x1c
0caede  mov r14,0xd6de
0caee2  calls 0x0a30b6
0caee6  mov r12,#0x1b50
0caeea  mov r13,#0x1c
0caeee  calls 0x0a31a0
0caef2  mov r8,r4
0caef4  mov r12,0xd6e2
0caef8  calls 0x0a4d24
0caefc  cmp r4,r8
0caefe  jmpr cc_ULE,0x0caf12
0caf00  mov r8,0xe3ca
0caf04  cmp r8,0x602
0caf08  jmpr cc_NC,0x0caf12
0caf0a  mov r6,0x602
0caf0e  mov 0xe3ca,r6
0caf12  LAB_0caf12: mov r8,#0x0
0caf14  movb RL7,#0x0
0caf16  LAB_0caf16: movbz r6,0xcae0
0caf1a  cmp r8,r6
0caf1c  jmpr cc_EQ,0x0caf4a
0caf1e  cmp r8,#0x0
0caf20  jmpr cc_NE,0x0caf32
0caf22  movbz r12,0xcb0e
0caf26  movbz r13,0xcb11
0caf2a  calls 0x0a4e82
0caf2e  movb RL6,RL4
0caf30  jmpr cc_UC,0x0caf44
0caf32  LAB_0caf32: movb RL1,[r8+#0xcb0e]
0caf36  movbz r12,RL1
0caf38  movb RL1,[r8+#0xcb0d]
0caf3c  movbz r13,RL1
0caf3e  calls 0x0a4e82
0caf42  movb RL6,RL4
0caf44  LAB_0caf44: cmpb RL7,RL6
0caf46  jmpr cc_NC,0x0caf4a
0caf48  movb RL7,RL6
0caf4a  LAB_0caf4a: cmpi1 r8,#0x3
0caf4c  jmpr cc_SLT,0x0caf16
0caf4e  movbz r12,0xcae0
0caf52  movb RL6,[r12+#0xcd2e]
0caf56  movb [r12+#0xcb0e],RL6
0caf5a  cmpb RL7,0x1c7
0caf5e  jmpr cc_ULE,0x0caf68
0caf60  movb RL6,0x1c6
0caf64  movb 0xcb02,RL6
0caf68  LAB_0caf68: movb RL6,0xcb02
0caf6c  jmpr cc_EQ,0x0caf76
0caf6e  addb 0xcb02,0xff1e
0caf72  bset 0xfd64.0x3
0caf74  jmpr cc_UC,0x0caf78
0caf76  LAB_0caf76: bclr 0xfd64.0x3
0caf78  LAB_0caf78: mov r8,0xe3ca
0caf7c  jmpr cc_NE,0x0caf90
0caf7e  jb 0xfd64.0x4,0x0caf90
0caf82  jb 0xfd64.0x3,0x0caf90
0caf86  mov r6,0xe742
0caf8a  cmp r6,0x6f0
0caf8e  jmpr cc_NC,0x0caf94
0caf90  LAB_0caf90: bset 0xfd64.0x2
0caf92  jmpr cc_UC,0x0caf96
0caf94  LAB_0caf94: bclr 0xfd64.0x2
0caf96  LAB_0caf96: movb RL6,0xcb0a
0caf9a  andb RL6,0xcb0d
0caf9e  jmpr cc_EQ,0x0cafc2
0cafa0  mov r12,#0xcb06
0cafa4  movbz r8,0xcb0c
0cafa8  add r12,r8
0cafaa  movb RL6,[r12]
0cafac  jmpr cc_EQ,0x0cafb6
0cafae  movb RL6,[r12]
0cafb0  subb RL6,#0x1
0cafb2  movb [r12],RL6
0cafb4  jmpr cc_UC,0x0cafd4
0cafb6  LAB_0cafb6: movb RL6,0xcb0d
0cafba  cplb RL6
0cafbc  andb 0xcb05,RL6
0cafc0  jmpr cc_UC,0x0cafd4
0cafc2  LAB_0cafc2: movb RL6,#0x2
0cafc4  movbz r8,0xcb0c
0cafc8  movb [r8+#0xcb06],RL6
0cafcc  movb RL7,0xcb0d
0cafd0  orb 0xcb05,RL7
0cafd4  LAB_0cafd4: bset 0xfd62.0xf
0cafd6  movb RL6,0xcb0b
0cafda  cmpb RL6,0x288
0cafde  jmpr cc_NC,0x0cafe4
0cafe0  movb RL7,#0x1
0cafe2  jmpr cc_UC,0x0cafe6
0cafe4  LAB_0cafe4: movb RL7,#0x0
0cafe6  LAB_0cafe6: movb RL6,#0x0
0cafe8  bmov r6.0x0,0xfd64.0x2
0cafec  orb RL6,RL7
0cafee  jmpa cc_NE,0x0cb050
0caff2  movb RL6,0xcada
0caff6  cmpb RL6,0x270
0caffa  jmpa cc_UGT,0x0cb050
0caffe  movb RL7,0xcb03
0cb002  jmpa cc_NE,0x0cb050
0cb006  movb RL1,0xcb05
0cb00a  andb RL1,0xcb0d
0cb00e  jmpr cc_NE,0x0cb050
0cb010  jb 0xfd9e.0x1,0x0cb050
0cb014  jb 0xfd9e.0x2,0x0cb050
0cb018  jb 0xfd54.0x4,0x0cb050
0cb01c  jnb 0xfd56.0xa,0x0cb026
0cb020  movb RL1,0x48a
0cb024  jmpr cc_NE,0x0cb050
0cb026  LAB_0cb026: jb 0xfd58.0x8,0x0cb050
0cb02a  jb 0xfda6.0x2,0x0cb050
0cb02e  jb 0xfd5e.0x5,0x0cb050
0cb032  jb 0xfd5e.0x6,0x0cb050
0cb036  jb 0xfd72.0x1,0x0cb050
0cb03a  jb 0xfd2e.0xd,0x0cb050
0cb03e  jnb 0xfd8a.0xe,0x0cb050
0cb042  jnb 0xfd7e.0xe,0x0cb04c
0cb046  movb RL6,0x489
0cb04a  jmpr cc_NE,0x0cb050
0cb04c  LAB_0cb04c: jnb 0xfda0.0x5,0x0cb058
0cb050  LAB_0cb050: mov 0xe3cc,0xff1c
0cb054  jmpa cc_UC,0x0cb116
0cb058  LAB_0cb058: mov r12,#0xb83
0cb05c  mov r13,#0x1c
0cb060  movbz r14,0xcada
0cb064  calls 0x0a3002
0cb068  mov r12,#0xb9a
0cb06c  mov r13,#0x1c
0cb070  movbz r14,0xcb55
0cb074  calls 0x0a3058
0cb078  jnb 0xfdc4.0x7,0x0cb0c4
0cb07c  mov r12,#0x1c08
0cb080  mov r13,#0x1c
0cb084  calls 0x0a3296
0cb088  mov r8,r4
0cb08a  mov r12,#0xb83
0cb08e  mov r13,#0x1c
0cb092  movbz r14,0xcada
0cb096  calls 0x0a3002
0cb09a  mov r12,#0x1160
0cb09e  mov r13,#0x1c
0cb0a2  mov r14,0xd706
0cb0a6  calls 0x0a310a
0cb0aa  mov r12,#0x1ba8
0cb0ae  mov r13,#0x1c
0cb0b2  calls 0x0a3296
0cb0b6  mov r13,r4
0cb0b8  mov r12,r8
0cb0ba  calls 0x0a42e6
0cb0be  mov 0xe3cc,r4
0cb0c2  jmpr cc_UC,0x0cb10a
0cb0c4  LAB_0cb0c4: mov r12,#0x1c50
0cb0c8  mov r13,#0x1c
0cb0cc  calls 0x0a3296
0cb0d0  mov r8,r4
0cb0d2  mov r12,#0xb83
0cb0d6  mov r13,#0x1c
0cb0da  movbz r14,0xcada
0cb0de  calls 0x0a3002
0cb0e2  mov r12,#0x1160
0cb0e6  mov r13,#0x1c
0cb0ea  mov r14,0xd706
0cb0ee  calls 0x0a310a
0cb0f2  mov r12,#0x1bd8
0cb0f6  mov r13,#0x1c
0cb0fa  calls 0x0a3296
0cb0fe  mov r13,r4
0cb100  mov r12,r8
0cb102  calls 0x0a42e6
0cb106  mov 0xe3cc,r4
0cb10a  LAB_0cb10a: mov r8,0xd6de
0cb10e  cmp r8,0xe3cc
0cb112  jmpr cc_C,0x0cb116
0cb114  bclr 0xfd62.0xf
0cb116  LAB_0cb116: movb RL6,0xcada
0cb11a  movb 0xcb0b,RL6
0cb11e  mov r6,[r0+]
0cb120  mov r7,[r0+]
0cb122  mov r8,[r0+]
0cb124  ret
*/
