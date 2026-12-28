// fuel_inj_quantity_calc @ 0d5f32  (1082 bytes)

/* per-segment quantity 0xF6B2: run = base x (lambda 0xF482 + purge-after-cut 0xF4C2 + off term) +
   additive LTFT 0xF47E, x after-start/warm-up factor, + transient 0xE6B4, - canister purge, x
   injector pressure corr 0xE700, x 1.2 when cat-hot inhibits cut, floor 1.0 ms */

void fuel_inj_quantity_calc(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  ushort uVar7;
  undefined4 uVar8;
  
  if ((v_eng_flags & 2) == 0) {
    sVar5 = v_ase_enrich;
    if ((v_eng_flags2 & 2) == 0) {
      sVar5 = 0;
    }
    if ((v_eng_flags & 4) == 0) {
      if (((((v_eng_flags & 0x10) == 0) && ((v_eng_flags2 & 0x100) == 0)) &&
          ((v_cyl_cut_flags & 2) == 0)) && (v_fullload_enrich <= v_comp_prot_enrich)) {
        sVar5 = lib_add_sat_u16(sVar5,v_comp_prot_enrich);
      }
      else {
        sVar5 = sVar5 + v_fullload_enrich;
      }
    }
    if ((v_drv_flags2 & 0x2000) == 0) {
      lib_axis_set_a_u8(0xfc7,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xfcc,0x1c,v_air_charge_pred._1_1_);
      uVar3 = lib_split2d_u16(0x17a4,0x1f);
      DAT_00e6f6 = lib_mul_u16_shr16(uVar3,v_misf_warmup_blend);
    }
    else {
      DAT_00e6f6 = 0;
    }
    uVar3 = lib_add3_sat_u16(v_lam_fac_total,(ushort)v_cat_purge_enrich << 4,DAT_00e6f6);
    uVar3 = lib_mul_u16_shr15_sat(v_fuel_base,uVar3);
    uVar3 = lib_add_u16_s16_sat_u16(uVar3,v_lam_trim_add);
    if ((v_eng_flags2 & 0x200) == 0) {
      if ((v_tq_ctrl_flags & 0x800) == 0) {
        v_after_start_mult = lib_add_sat_u16(sVar5,0x1000);
      }
      else {
        lib_axis_idx_a_u16(0x1218,0x1c,v_air_flow_ref);
        uVar6 = lib_split1d_step_u8((short)&m_cyl_cut_fuel_fac,0x1c);
        v_after_start_mult = (uVar6 & 0xff) * -8 + 0x1000;
      }
    }
    else if ((v_tq_ctrl_flags & 0x800) == 0) {
      v_after_start_mult = lib_add_sat_u16(sVar5,DAT_00e6ee);
    }
    else {
      v_after_start_mult = DAT_00e6ee;
    }
    if ((v_start_gear_flags & 0x1000) != 0) {
      v_after_start_mult = lib_add_u16_s16_sat_u16(v_after_start_mult,v_catstart_lean_ofs);
    }
    uVar3 = lib_mul_u16_shrn_sat(uVar3,v_after_start_mult,0xc);
    uVar3 = lib_add_u16_s16_sat_u16(uVar3,v_fuel_tc);
    uVar3 = lib_sub_sat_u16(uVar3,v_purge_per_stroke);
    uVar6 = lib_mul_u16_shrn_sat(uVar3,v_inj_dp_corr,0xe);
    if ((DAT_00fd7a & 0x2000) == 0) {
      uVar7 = lib_add_sat_u16(c_fc_cat_inhibit_temp,c_fc_cat_inhibit_temp_hys);
      if (uVar7 < v_cat_temp) {
        DAT_00fd7a = DAT_00fd7a | 0x2000;
      }
    }
    else if (v_cat_temp < c_fc_cat_inhibit_temp) {
      DAT_00fd7a = DAT_00fd7a & 0xdfff;
    }
    if ((DAT_00fd7a & 0x4000) == 0) {
      if (v_vehicle_speed < c_fc_cat_inhibit_speed) {
        DAT_00fd7a = DAT_00fd7a | 0x4000;
      }
    }
    else {
      bVar2 = lib_add_sat_u8(c_fc_cat_inhibit_speed,c_fc_cat_inhibit_speed_hys);
      if (bVar2 < v_vehicle_speed) {
        DAT_00fd7a = DAT_00fd7a & 0xbfff;
      }
    }
    if ((((DAT_00fd7a & 0x2000) == 0) || ((DAT_00fd7a & 0x4000) != 0)) &&
       ((((v_flt_active_50 & 0x40) == 0 &&
         (((v_can_rx_flags & 0x400) != 0 && ((DAT_00fda0 & 8) == 0)))) ||
        (c_fc_cat_inhibit_cfg != '\0')))) {
      DAT_00fd7a = DAT_00fd7a & 0xfbff;
    }
    else {
      DAT_00fd7a = DAT_00fd7a | 0x400;
    }
    if ((((((v_eng_flags & 0x10) == 0) && ((v_eng_flags & 4) == 0)) || ((DAT_00fd7a & 0x400) == 0))
        || ((v_exh_temp <= c_cat_hot_enrich_temp_min && (v_cat_temp <= c_cat_hot_enrich_temp_min))))
       || ((DAT_00fd7c & 2) != 0)) {
      DAT_00fd7a = DAT_00fd7a & 0xf7ff;
    }
    else {
      DAT_00fd7a = DAT_00fd7a | 0x800;
      uVar6 = lib_mul_u16_shrn_sat(uVar6,c_cat_hot_enrich_fac,0xe);
    }
    uVar7 = uVar6;
    if ((DAT_00fd7a & 0x1000) != 0) {
      lib_axis_set_a_u8(0xc82,0x1c,v_ect);
      uVar3 = lib_split1d_u16((short)&m_start_qty_decay_step,0x1c);
      uVar7 = lib_sub_sat_u16(v_inj_quantity,uVar3);
      if (uVar7 <= uVar6) {
        DAT_00fd7a = DAT_00fd7a & 0xefff;
        uVar7 = uVar6;
      }
    }
    if (uVar7 < c_inj_qty_min) {
      DAT_00fd7a = DAT_00fd7a | 0x200;
      v_inj_quantity = c_inj_qty_min;
    }
    else {
      DAT_00fd7a = DAT_00fd7a & 0xfdff;
      v_inj_quantity = uVar7;
    }
    DAT_00f6ae = 0x25;
  }
  else {
    lib_axis_set_a_u16(0x1230,0x1c,v_rpm);
    lib_axis_set_b_u8(0xc79,0x1c,v_ect);
    DAT_00e6e8 = lib_split2d_u16((short)&m_start_fuel_base_data,0x1c);
    uVar3 = lib_mul_s16_u16_sat(v_start_enrich_fac - 0x80,c_start_adapt_k_crank);
    uVar8 = lib_mul_s16_u16_s32(uVar3,DAT_00e6e8);
    uVar8 = lib_shr_s32((short)uVar8,(short)((uint)uVar8 >> 0x10),0xd);
    uVar8 = lib_add_sat_s32(DAT_00e6e8,0,(short)uVar8,(short)((uint)uVar8 >> 0x10));
    uVar3 = lib_s32_to_u16_sat((short)uVar8,(short)((uint)uVar8 >> 0x10));
    uVar3 = lib_mul_u16_u8_shr8(uVar3,DAT_00cbe2);
    if ((v_start_gear_flags & 2) == 0) {
      if (((v_tq_ctrl_flags & 0x8000) == 0) && (DAT_003d00 != -1)) {
        lib_axis_set_a_u16(0x1294,0x1c,v_crank_inj_cnt);
        lib_axis_set_b_u8(0xca5,0x1c,v_ect);
        DAT_00cbe6 = lib_split2d_u8((short)&m_start_decay_a_data,0x1c);
      }
      else {
        lib_axis_set_a_u16(0x1282,0x1c,v_crank_inj_cnt);
        lib_axis_set_b_u8(0xc9e,0x1c,v_ect);
        DAT_00cbe6 = lib_split2d_u8(0x3575,0x1c);
      }
    }
    else {
      lib_axis_set_a_u8(0x58a,0x1d,v_iat);
      lib_axis_set_b_u8(0xc87,0x1c,v_ect);
      uVar4 = lib_split2d_u16((short)&m_start_hot_extra,0x1c);
      uVar3 = lib_add_sat_u16(uVar3,uVar4);
      lib_axis_set_a_u16(0x1210,0x1c,v_crank_inj_cnt);
      DAT_00cbe6 = lib_split1d_u8((short)&m_start_hot_decay,0x1c);
    }
    uVar3 = lib_mul_u16_u8_shr8(uVar3,DAT_00cbe6);
    lib_axis_set_a_u16(0xade,0x1d,v_air_p_amb);
    lib_axis_set_b_u8(0x58e,0x1d,v_ect);
    uVar1 = lib_split2d_u8((short)&m_start_baro_corr_data,0x1c);
    v_start_inj_qty = lib_mul_u16_u8_shr7_sat(uVar3,uVar1);
    if (v_crank_inj_cnt != -1) {
      v_crank_inj_cnt = v_crank_inj_cnt + 1;
    }
    if (v_start_inj_qty < c_inj_qty_min) {
      DAT_00fd7a = DAT_00fd7a | 0x200;
      v_start_inj_qty = c_inj_qty_min;
    }
    else {
      DAT_00fd7a = DAT_00fd7a & 0xfdff;
    }
    DAT_00f6ae = 0xffff;
    DAT_00fd7a = DAT_00fd7a | 0x1000;
    v_inj_quantity = v_start_inj_qty;
  }
  if ((v_eng_flags2 & 0x2000) != 0) {
    fuel_inj_angle_calc();
  }
  sys_trapvec_67();
  uVar3 = lib_mul_u16_shrn_sat(v_inj_quantity,(&DAT_00f6b8)[v_seg_cyl_cur],0xc);
  *(undefined2 *)((uint3)v_seg_cyl_cur * 2 + 0xe702) = uVar3;
  return;
}


/* ---- disassembly ----
0d5f32  mov [-r0],r9
0d5f34  mov [-r0],r8
0d5f36  jb 0xfdbe.0x1,0x0d5f3e
0d5f3a  jmpa cc_UC,0x0d60fa
0d5f3e  LAB_0d5f3e: mov r12,#0x1230
0d5f42  mov r13,#0x1c
0d5f46  mov r14,0xe15a
0d5f4a  calls 0x0a30b6
0d5f4e  mov r12,#0xc79
0d5f52  mov r13,#0x1c
0d5f56  movbz r14,0xcb55
0d5f5a  calls 0x0a3058
0d5f5e  mov r12,#0x1e34
0d5f62  mov r13,#0x1c
0d5f66  calls 0x0a3296
0d5f6a  mov 0xe6e8,r4
0d5f6e  movbz r12,0xc1cc
0d5f72  sub r12,#0x80
0d5f76  movbz r13,0x199
0d5f7a  calls 0x0a49da
0d5f7e  mov r12,r4
0d5f80  mov r13,0xe6e8
0d5f84  calls 0x0a4a96
0d5f88  mov r12,r4
0d5f8a  mov r13,r5
0d5f8c  mov r14,#0xd
0d5f8e  calls 0x0a4cbc
0d5f92  mov r14,r4
0d5f94  mov r15,r5
0d5f96  mov r12,0xe6e8
0d5f9a  mov r13,#0x0
0d5f9c  calls 0x0a4290
0d5fa0  mov r12,r4
0d5fa2  mov r13,r5
0d5fa4  calls 0x0a4dc6
0d5fa8  mov r9,r4
0d5faa  mov r12,r9
0d5fac  movbz r13,0xcbe2
0d5fb0  calls 0x0a4b1a
0d5fb4  mov r9,r4
0d5fb6  jb 0xfdc4.0x1,0x0d6032
0d5fba  jb 0xfd6c.0xf,0x0d5fcc
0d5fbe  extp 0x0, #0x1
0d5fc2  movb RL1,0x3d00
0d5fc6  cmpb RL1,#0xff
0d5fca  jmpr cc_NE,0x0d6000
0d5fcc  LAB_0d5fcc: mov r12,#0x1282
0d5fd0  mov r13,#0x1c
0d5fd4  mov r14,0xe738
0d5fd8  calls 0x0a30b6
0d5fdc  mov r12,#0xc9e
0d5fe0  mov r13,#0x1c
0d5fe4  movbz r14,0xcb55
0d5fe8  calls 0x0a3058
0d5fec  mov r12,#0x3575
0d5ff0  mov r13,#0x1c
0d5ff4  calls 0x0a31d8
0d5ff8  movb 0xcbe6,RL4
0d5ffc  jmpa cc_UC,0x0d6088
0d6000  LAB_0d6000: mov r12,#0x1294
0d6004  mov r13,#0x1c
0d6008  mov r14,0xe738
0d600c  calls 0x0a30b6
0d6010  mov r12,#0xca5
0d6014  mov r13,#0x1c
0d6018  movbz r14,0xcb55
0d601c  calls 0x0a3058
0d6020  mov r12,#0x3545
0d6024  mov r13,#0x1c
0d6028  calls 0x0a31d8
0d602c  movb 0xcbe6,RL4
0d6030  jmpr cc_UC,0x0d6088
0d6032  LAB_0d6032: mov r12,#0x58a
0d6036  mov r13,#0x1d
0d603a  movbz r14,0xcb4f
0d603e  calls 0x0a3002
0d6042  mov r12,#0xc87
0d6046  mov r13,#0x1c
0d604a  movbz r14,0xcb55
0d604e  calls 0x0a3058
0d6052  mov r12,#0x1ea4
0d6056  mov r13,#0x1c
0d605a  calls 0x0a3296
0d605e  mov r13,r4
0d6060  mov r12,r9
0d6062  calls 0x0a42e6
0d6066  mov r9,r4
0d6068  mov r12,#0x1210
0d606c  mov r13,#0x1c
0d6070  mov r14,0xe738
0d6074  calls 0x0a30b6
0d6078  mov r12,#0x35ab
0d607c  mov r13,#0x1c
0d6080  calls 0x0a3168
0d6084  movb 0xcbe6,RL4
0d6088  LAB_0d6088: mov r12,r9
0d608a  movbz r13,0xcbe6
0d608e  calls 0x0a4b1a
0d6092  mov r9,r4
0d6094  mov r12,#0xade
0d6098  mov r13,#0x1d
0d609c  mov r14,0xd706
0d60a0  calls 0x0a30b6
0d60a4  mov r12,#0x58e
0d60a8  mov r13,#0x1d
0d60ac  movbz r14,0xcb55
0d60b0  calls 0x0a3058
0d60b4  mov r12,#0x34d9
0d60b8  mov r13,#0x1c
0d60bc  calls 0x0a31d8
0d60c0  movbz r13,RL4
0d60c2  mov r12,r9
0d60c4  calls 0x0a4b2a
0d60c8  mov r9,r4
0d60ca  mov r8,0xe738
0d60ce  cmp r8,#0xffff
0d60d2  jmpr cc_EQ,0x0d60d8
0d60d4  sub 0xe738,0xff1e
0d60d8  LAB_0d60d8: cmp r9,0x7c6
0d60dc  jmpr cc_NC,0x0d60e6
0d60de  mov r9,0x7c6
0d60e2  bset 0xfd7a.0x9
0d60e4  jmpr cc_UC,0x0d60e8
0d60e6  LAB_0d60e6: bclr 0xfd7a.0x9
0d60e8  LAB_0d60e8: mov 0xe6f0,r9
0d60ec  mov 0xf6b2,r9
0d60f0  mov 0xf6ae,0xff1e
0d60f4  bset 0xfd7a.0xc
0d60f6  jmpa cc_UC,0x0d633e
0d60fa  LAB_0d60fa: jnb 0xfdc2.0x1,0x0d6104
0d60fe  mov r8,0xe6ea
0d6102  jmpr cc_UC,0x0d6106
0d6104  LAB_0d6104: mov r8,#0x0
0d6106  LAB_0d6106: jb 0xfdbe.0x2,0x0d6134
0d610a  jb 0xfdbe.0x4,0x0d6120
0d610e  jb 0xfdc2.0x8,0x0d6120
0d6112  jb 0xfd4c.0x1,0x0d6120
0d6116  mov r9,0xe6fc
0d611a  cmp r9,0xe70a
0d611e  jmpr cc_ULE,0x0d6128
0d6120  LAB_0d6120: mov r9,0xe6fc
0d6124  add r8,r9
0d6126  jmpr cc_UC,0x0d6134
0d6128  LAB_0d6128: mov r12,r8
0d612a  mov r13,0xe70a
0d612e  calls 0x0a42e6
0d6132  mov r8,r4
0d6134  LAB_0d6134: jb 0xfd42.0xd,0x0d6174
0d6138  mov r12,#0xfc7
0d613c  mov r13,#0x1c
0d6140  movbz r14,0xcada
0d6144  calls 0x0a3002
0d6148  mov r12,#0xfcc
0d614c  mov r13,#0x1c
0d6150  movbz r14,0xd6df
0d6154  calls 0x0a3058
0d6158  mov r12,#0x17a4
0d615c  mov r13,#0x1f
0d6160  calls 0x0a3296
0d6164  mov r12,r4
0d6166  mov r13,0xd1d4
0d616a  calls 0x0a4b74
0d616e  mov 0xe6f6,r4
0d6172  jmpr cc_UC,0x0d6178
0d6174  LAB_0d6174: mov 0xe6f6,0xff1c
0d6178  LAB_0d6178: mov r12,0xf482
0d617c  movbz r13,0xf4c2
0d6180  shl r13,#0x4
0d6182  mov r14,0xe6f6
0d6186  calls 0x0a431c
0d618a  mov r13,r4
0d618c  mov r12,0xcc74
0d6190  calls 0x0a4b7c
0d6194  mov r9,r4
0d6196  mov r12,r9
0d6198  mov r13,0xf47e
0d619c  calls 0x0a42f4
0d61a0  mov r9,r4
0d61a2  jnb 0xfdc2.0x9,0x0d61c4
0d61a6  jnb 0xfd6c.0xb,0x0d61b4
0d61aa  mov r8,0xe6ee
0d61ae  mov 0xe716,r8
0d61b2  jmpr cc_UC,0x0d6202
0d61b4  LAB_0d61b4: mov r12,r8
0d61b6  mov r13,0xe6ee
0d61ba  calls 0x0a42e6
0d61be  mov 0xe716,r4
0d61c2  jmpr cc_UC,0x0d6202
0d61c4  LAB_0d61c4: jnb 0xfd6c.0xb,0x0d61f4
0d61c8  mov r12,#0x1218
0d61cc  mov r13,#0x1c
0d61d0  mov r14,0xd6e4
0d61d4  calls 0x0a3420
0d61d8  mov r12,#0x3124
0d61dc  mov r13,#0x1c
0d61e0  calls 0x0a3358
0d61e4  movbz r8,RL4
0d61e6  shl r8,#0x3
0d61e8  mov r12,#0x1000
0d61ec  sub r12,r8
0d61ee  mov 0xe716,r12
0d61f2  jmpr cc_UC,0x0d6202
0d61f4  LAB_0d61f4: mov r12,r8
0d61f6  mov r13,#0x1000
0d61fa  calls 0x0a42e6
0d61fe  mov 0xe716,r4
0d6202  LAB_0d6202: jnb 0xfdc4.0xc,0x0d6216
0d6206  mov r12,0xe716
0d620a  mov r13,0xe6ec
0d620e  calls 0x0a42f4
0d6212  mov 0xe716,r4
0d6216  LAB_0d6216: mov r12,r9
0d6218  mov r13,0xe716
0d621c  mov r14,#0xc
0d621e  calls 0x0a4b52
0d6222  mov r12,r4
0d6224  mov r13,0xe6b4
0d6228  calls 0x0a42f4
0d622c  mov r9,r4
0d622e  mov r12,r9
0d6230  mov r13,0xd176
0d6234  calls 0x0a4eb2
0d6238  mov r9,r4
0d623a  mov r12,r9
0d623c  mov r13,0xe700
0d6240  mov r14,#0xe
0d6242  calls 0x0a4b52
0d6246  mov r9,r4
0d6248  jnb 0xfd7a.0xd,0x0d625a
0d624c  mov r8,0xe45a
0d6250  cmp r8,0x7b0
0d6254  jmpr cc_NC,0x0d626e
0d6256  bclr 0xfd7a.0xd
0d6258  jmpr cc_UC,0x0d626e
0d625a  LAB_0d625a: mov r12,0x7b0
0d625e  mov r13,0x7ae
0d6262  calls 0x0a42e6
0d6266  cmp r4,0xe45a
0d626a  jmpr cc_NC,0x0d626e
0d626c  bset 0xfd7a.0xd
0d626e  LAB_0d626e: jb 0xfd7a.0xe,0x0d6280
0d6272  movb RL1,0xcbc6
0d6276  cmpb RL1,0x45a
0d627a  jmpr cc_NC,0x0d6294
0d627c  bset 0xfd7a.0xe
0d627e  jmpr cc_UC,0x0d6294
0d6280  LAB_0d6280: movbz r12,0x45a
0d6284  movbz r13,0x45b
0d6288  calls 0x0a42ce
0d628c  cmpb RL4,0xcbc6
0d6290  jmpr cc_NC,0x0d6294
0d6292  bclr 0xfd7a.0xe
0d6294  LAB_0d6294: jnb 0xfd7a.0xd,0x0d629c
0d6298  jnb 0xfd7a.0xe,0x0d62ae
0d629c  LAB_0d629c: jb 0xfda8.0x6,0x0d62a8
0d62a0  jnb 0xfd38.0xa,0x0d62a8
0d62a4  jnb 0xfda0.0x3,0x0d62b2
0d62a8  LAB_0d62a8: movb RL1,0x474
0d62ac  jmpr cc_NE,0x0d62b2
0d62ae  LAB_0d62ae: bset 0xfd7a.0xa
0d62b0  jmpr cc_UC,0x0d62b4
0d62b2  LAB_0d62b2: bclr 0xfd7a.0xa
0d62b4  LAB_0d62b4: jb 0xfdbe.0x4,0x0d62bc
0d62b8  jnb 0xfdbe.0x2,0x0d62ea
0d62bc  LAB_0d62bc: jnb 0xfd7a.0xa,0x0d62ea
0d62c0  mov r8,0xe458
0d62c4  cmp r8,0x79a
0d62c8  jmpr cc_UGT,0x0d62d4
0d62ca  mov r12,0xe45a
0d62ce  cmp r12,0x79a
0d62d2  jmpr cc_ULE,0x0d62ea
0d62d4  LAB_0d62d4: jb 0xfd7c.0x1,0x0d62ea
0d62d8  bset 0xfd7a.0xb
0d62da  mov r12,r9
0d62dc  mov r13,0x7bc
0d62e0  mov r14,#0xe
0d62e2  calls 0x0a4b52
0d62e6  mov r9,r4
0d62e8  jmpr cc_UC,0x0d62ec
0d62ea  LAB_0d62ea: bclr 0xfd7a.0xb
0d62ec  LAB_0d62ec: jnb 0xfd7a.0xc,0x0d6322
0d62f0  mov r12,#0xc82
0d62f4  mov r13,#0x1c
0d62f8  movbz r14,0xcb55
0d62fc  calls 0x0a3002
0d6300  mov r12,#0x1ede
0d6304  mov r13,#0x1c
0d6308  calls 0x0a31a0
0d630c  mov r13,r4
0d630e  mov r12,0xf6b2
0d6312  calls 0x0a4eb2
0d6316  mov r8,r4
0d6318  cmp r9,r8
0d631a  jmpr cc_NC,0x0d6320
0d631c  mov r9,r8
0d631e  jmpr cc_UC,0x0d6322
0d6320  LAB_0d6320: bclr 0xfd7a.0xc
0d6322  LAB_0d6322: cmp r9,0x7c6
0d6326  jmpr cc_NC,0x0d6330
0d6328  mov r9,0x7c6
0d632c  bset 0xfd7a.0x9
0d632e  jmpr cc_UC,0x0d6332
0d6330  LAB_0d6330: bclr 0xfd7a.0x9
0d6332  LAB_0d6332: mov 0xf6b2,r9
0d6336  mov r8,#0x25
0d633a  mov 0xf6ae,r8
0d633e  LAB_0d633e: jnb 0xfdc2.0xd,0x0d6346
0d6342  calls 0x0d688e
0d6346  LAB_0d6346: trap #0x00019c
0d6348  mov r12,0xf6b2
0d634c  movbz r8,0xcae0
0d6350  shl r8,#0x1
0d6352  mov r13,[r8+#0xf6b8]
0d6356  mov r14,#0xc
0d6358  calls 0x0a4b52
0d635c  movbz r8,0xcae0
0d6360  shl r8,#0x1
0d6362  mov [r8+#0xe702],r4
0d6366  mov r8,[r0+]
0d6368  mov r9,[r0+]
0d636a  rets
*/
