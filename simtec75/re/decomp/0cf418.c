// sens_temp_tables_task @ 0cf418  (700 bytes)

/* task 0x1C (100 ms Q3, mod-5 phase 0xCB60 -> 500 ms per case): c0 ECT/ECT2/sub/misf/runup; c1 film
   0xE6F8/FA; c2 idle targets 0xE18C..96 and FC exit rpm 0xCC05/06; c3 inj
   ang/catstart/knk/ign_coolant_ofs; c4 IAT/thst_fault_flag */

void sens_temp_tables_task(void)

{
  switch(v_temp_task_phase) {
  case 0:
    sens_ect_task();
    sens_ect_substitute_model();
    misf_temp_factor_calc();
    if ((v_crk_flags2 & 4) == 0) {
      v_runup_rpm32 = lib_map1d_u8_x8(0xa15a,v_ect);
    }
    else {
      v_runup_rpm32 = c_runup_rpm32_camflt;
    }
    if (((v_temp_flags & 8) == 0) && (c_ect_warm_thr <= v_ect)) {
      v_temp_flags = v_temp_flags | 8;
    }
    if ((v_app_flags & 0x400) == 0) {
      if (v_ect < 0xa0) {
        v_obd_warmup_flags = v_obd_warmup_flags | 0x10;
      }
      else if ((v_ect_start + 0x1c < (ushort)v_ect) && ((v_eng_flags & 1) == 0)) {
        v_obd_warmup_flags = v_obd_warmup_flags | 0x20;
        v_app_flags = v_app_flags | 0x400;
      }
    }
    break;
  case 1:
    lib_axis_idx_a_u8(0xe92,0x1c,v_ect);
    v_film_resume_fac = lib_split1d_step_u16(0x42e,0x1e);
    v_film_skip_fac = lib_split1d_step_u16(0x41e,0x1e);
    break;
  case 2:
    lib_axis_set_a_u8(0xef6,0x1c,v_ect);
    lib_axis_set_b_u8(0xeb3,0x1c,v_gear);
    if ((v_start_gear_flags & 0x80) == 0) {
      DAT_00e190 = lib_split1d_u16(0x1014,0x1f);
      DAT_00e18c = lib_split1d_u16(0xfdc,0x1f);
    }
    else {
      DAT_00e190 = lib_split1d_u16(0x1008,0x1f);
      DAT_00e18c = lib_split1d_u16(0xfd0,0x1f);
      DAT_00e18e = lib_split1d_u16(0xfe8,0x1f);
      DAT_00e192 = lib_split1d_u16(0x1020,0x1f);
    }
    DAT_00e196 = lib_split1d_u16(0xffc,0x1f);
    DAT_00e194 = lib_split1d_u16(0xfc4,0x1f);
    if ((v_trans_mode == '\x01') && ((DAT_00fd76 & 0x400) != 0)) {
      v_fc_exit_rpm32_ac = lib_split2d_u8((short)&x_not_item_7309d,0x1d);
      v_fc_exit_rpm32_noac = lib_split2d_u8((short)&x_not_item_7311f,0x1d);
    }
    else if ((v_trans_mode != '\x03') || ((DAT_00fd76 & 0x400) == 0)) {
      if ((v_trans_mode == '\x02') && ((DAT_00fd76 & 0x400) != 0)) {
        v_fc_exit_rpm32_ac = lib_split2d_u8((short)&x_not_item_730c7,0x1d);
        v_fc_exit_rpm32_noac = lib_split2d_u8((short)&x_not_item_73149,0x1d);
      }
      else {
        v_fc_exit_rpm32_ac = lib_split2d_u8(0x3073,0x1d);
        v_fc_exit_rpm32_noac = lib_split2d_u8(0x30f5,0x1d);
      }
    }
    break;
  case 3:
    v_inj_ang_ect_weight = lib_map1d_u8_x8(0xa18a,v_ect);
    if ((((v_eng_flags2 & 0x200) != 0) || ((v_eng_flags & 2) != 0)) || ((v_eng_flags & 1) != 0)) {
      if ((v_tq_ctrl_flags & 0x800) == 0) {
        DAT_00cbe4 = lib_map2d_u8_x8y8(0xa176,v_ect,v_ect_start);
      }
      else {
        DAT_00cbe4 = lib_map2d_u8_x8y8(0xa16a,v_ect,v_ect_start);
      }
      if (DAT_00cbe4 == '\0') {
        v_eng_flags2 = v_eng_flags2 & 0xfdff;
      }
    }
    if ((((v_start_gear_flags & 0x1000) != 0) || ((v_eng_flags & 2) != 0)) ||
       ((v_eng_flags & 1) != 0)) {
      v_catstart_lean_weight = lib_map1d_u8_x8(0xa182,v_ect);
    }
    v_knk_ect_scale = lib_map1d_u8_x8(0xa152,v_ect);
    if ((c_temp_win_lo < v_ect) && (v_ect < c_temp_win_hi)) {
      v_temp_flags = v_temp_flags | 0x10;
    }
    else {
      v_temp_flags = v_temp_flags & 0xffef;
    }
    ign_coolant_ofs();
    break;
  case 4:
    sens_iat_task();
    if ((DAT_00fd76 & 1) != 0) {
      cool_thst_fault_flag();
    }
  }
  v_temp_task_phase = v_temp_task_phase + 1;
  if (4 < v_temp_task_phase) {
    v_temp_task_phase = 0;
  }
  return;
}


/* ---- disassembly ----
0cf418  movb RL1,0xcb60
0cf41c  cmpb RL1,#0x4
0cf41e  jmpa cc_UGT,0x0cf6c2
0cf422  movbz r12,RL1
0cf424  shl r12,#0x1
0cf426  add r12,#0xa192
0cf42a  mov r12,[r12]
0cf42c  switchD: jmpi cc_UC,[r12]
0cf42e  caseD_0: calls 0x0cef58
0cf432  calls 0x0cf76e
0cf436  calls 0x0cac2e
0cf43a  jnb 0xfd8e.0x2,0x0cf448
0cf43e  movb RL1,0x29d
0cf442  movb 0xcb4d,RL1
0cf446  jmpr cc_UC,0x0cf458
0cf448  LAB_0cf448: mov r12,#0xa15a
0cf44c  movbz r13,0xcb55
0cf450  calls 0x0a349a
0cf454  movb 0xcb4d,RL4
0cf458  LAB_0cf458: jb 0xfd68.0x3,0x0cf468
0cf45c  movb RL1,0xcb55
0cf460  cmpb RL1,0x37f
0cf464  jmpr cc_C,0x0cf468
0cf466  bset 0xfd68.0x3
0cf468  LAB_0cf468: jnb 0xfdc6.0xa,0x0cf470
0cf46c  jmpa cc_UC,0x0cf6c2
0cf470  LAB_0cf470: movb RL1,0xcb55
0cf474  cmpb RL1,#0x9f
0cf478  jmpr cc_ULE,0x0cf496
0cf47a  movbz r12,RL1
0cf47c  movbz r13,0xcb57
0cf480  add r13,#0x1c
0cf484  cmp r12,r13
0cf486  jmpa cc_ULE,0x0cf6c2
0cf48a  jnb 0xfdbe.0x0,0x0cf492
0cf48e  jmpa cc_UC,0x0cf6c2
0cf492  LAB_0cf492: jmpa cc_UC,0x0cf6b8
0cf496  LAB_0cf496: movb RL1,#0x10
0cf49a  orb 0xcaf1,RL1
0cf49e  jmpa cc_UC,0x0cf6c2
0cf4a2  caseD_1: mov r12,#0xe92
0cf4a6  mov r13,#0x1c
0cf4aa  movbz r14,0xcb55
0cf4ae  calls 0x0a33a8
0cf4b2  mov r12,#0x42e
0cf4b6  mov r13,#0x1e
0cf4ba  calls 0x0a3364
0cf4be  mov 0xe6fa,r4
0cf4c2  mov r12,#0x41e
0cf4c6  mov r13,#0x1e
0cf4ca  calls 0x0a3364
0cf4ce  mov 0xe6f8,r4
0cf4d2  jmpa cc_UC,0x0cf6c2
0cf4d6  caseD_2: mov r12,#0xef6
0cf4da  mov r13,#0x1c
0cf4de  movbz r14,0xcb55
0cf4e2  calls 0x0a3002
0cf4e6  mov r12,#0xeb3
0cf4ea  mov r13,#0x1c
0cf4ee  movbz r14,0xcbc5
0cf4f2  calls 0x0a3058
0cf4f6  jnb 0xfdc4.0x7,0x0cf53c
0cf4fa  mov r12,#0x1008
0cf4fe  mov r13,#0x1f
0cf502  calls 0x0a31a0
0cf506  mov 0xe190,r4
0cf50a  mov r12,#0xfd0
0cf50e  mov r13,#0x1f
0cf512  calls 0x0a31a0
0cf516  mov 0xe18c,r4
0cf51a  mov r12,#0xfe8
0cf51e  mov r13,#0x1f
0cf522  calls 0x0a31a0
0cf526  mov 0xe18e,r4
0cf52a  mov r12,#0x1020
0cf52e  mov r13,#0x1f
0cf532  calls 0x0a31a0
0cf536  mov 0xe192,r4
0cf53a  jmpr cc_UC,0x0cf55c
0cf53c  LAB_0cf53c: mov r12,#0x1014
0cf540  mov r13,#0x1f
0cf544  calls 0x0a31a0
0cf548  mov 0xe190,r4
0cf54c  mov r12,#0xfdc
0cf550  mov r13,#0x1f
0cf554  calls 0x0a31a0
0cf558  mov 0xe18c,r4
0cf55c  LAB_0cf55c: mov r12,#0xffc
0cf560  mov r13,#0x1f
0cf564  calls 0x0a31a0
0cf568  mov 0xe196,r4
0cf56c  mov r12,#0xfc4
0cf570  mov r13,#0x1f
0cf574  calls 0x0a31a0
0cf578  mov 0xe194,r4
0cf57c  movb RL1,0xcbba
0cf580  cmpb RL1,#0x1
0cf582  jmpr cc_NE,0x0cf5ac
0cf584  jnb 0xfd76.0xa,0x0cf5ac
0cf588  mov r12,#0x309d
0cf58c  mov r13,#0x1d
0cf590  calls 0x0a31d8
0cf594  movb 0xcc05,RL4
0cf598  mov r12,#0x311f
0cf59c  mov r13,#0x1d
0cf5a0  calls 0x0a31d8
0cf5a4  movb 0xcc06,RL4
0cf5a8  jmpa cc_UC,0x0cf6c2
0cf5ac  LAB_0cf5ac: movb RL1,0xcbba
0cf5b0  cmpb RL1,#0x3
0cf5b2  jmpr cc_NE,0x0cf5bc
0cf5b4  jnb 0xfd76.0xa,0x0cf5bc
0cf5b8  jmpa cc_UC,0x0cf6c2
0cf5bc  LAB_0cf5bc: movb RL1,0xcbba
0cf5c0  cmpb RL1,#0x2
0cf5c2  jmpr cc_NE,0x0cf5ec
0cf5c4  jnb 0xfd76.0xa,0x0cf5ec
0cf5c8  mov r12,#0x30c7
0cf5cc  mov r13,#0x1d
0cf5d0  calls 0x0a31d8
0cf5d4  movb 0xcc05,RL4
0cf5d8  mov r12,#0x3149
0cf5dc  mov r13,#0x1d
0cf5e0  calls 0x0a31d8
0cf5e4  movb 0xcc06,RL4
0cf5e8  jmpa cc_UC,0x0cf6c2
0cf5ec  LAB_0cf5ec: mov r12,#0x3073
0cf5f0  mov r13,#0x1d
0cf5f4  calls 0x0a31d8
0cf5f8  movb 0xcc05,RL4
0cf5fc  mov r12,#0x30f5
0cf600  mov r13,#0x1d
0cf604  calls 0x0a31d8
0cf608  movb 0xcc06,RL4
0cf60c  jmpa cc_UC,0x0cf6c2
0cf610  caseD_3: mov r12,#0xa18a
0cf614  movbz r13,0xcb55
0cf618  calls 0x0a349a
0cf61c  movb 0xcb59,RL4
0cf620  jb 0xfdc2.0x9,0x0cf62c
0cf624  jb 0xfdbe.0x1,0x0cf62c
0cf628  jnb 0xfdbe.0x0,0x0cf662
0cf62c  LAB_0cf62c: jnb 0xfd6c.0xb,0x0cf646
0cf630  mov r12,#0xa16a
0cf634  movbz r13,0xcb55
0cf638  movbz r14,0xcb57
0cf63c  calls 0x0a36bc
0cf640  movb 0xcbe4,RL4
0cf644  jmpr cc_UC,0x0cf65a
0cf646  LAB_0cf646: mov r12,#0xa176
0cf64a  movbz r13,0xcb55
0cf64e  movbz r14,0xcb57
0cf652  calls 0x0a36bc
0cf656  movb 0xcbe4,RL4
0cf65a  LAB_0cf65a: movb RL1,0xcbe4
0cf65e  jmpr cc_NE,0x0cf662
0cf660  bclr 0xfdc2.0x9
0cf662  LAB_0cf662: jb 0xfdc4.0xc,0x0cf66e
0cf666  jb 0xfdbe.0x1,0x0cf66e
0cf66a  jnb 0xfdbe.0x0,0x0cf67e
0cf66e  LAB_0cf66e: mov r12,#0xa182
0cf672  movbz r13,0xcb55
0cf676  calls 0x0a349a
0cf67a  movb 0xcbe3,RL4
0cf67e  LAB_0cf67e: mov r12,#0xa152
0cf682  movbz r13,0xcb55
0cf686  calls 0x0a349a
0cf68a  movb 0xca61,RL4
0cf68e  movb RL1,0xcb55
0cf692  cmpb RL1,0x377
0cf696  jmpr cc_ULE,0x0cf6a2
0cf698  cmpb RL1,0x36f
0cf69c  jmpr cc_NC,0x0cf6a2
0cf69e  bset 0xfd68.0x4
0cf6a0  jmpr cc_UC,0x0cf6a4
0cf6a2  LAB_0cf6a2: bclr 0xfd68.0x4
0cf6a4  LAB_0cf6a4: calls 0x0aa1b2
0cf6a8  jmpr cc_UC,0x0cf6c2
0cf6aa  caseD_4: calls 0x0cee90
0cf6ae  jnb 0xfd76.0x0,0x0cf6c2
0cf6b2  calls 0x0b5d92
0cf6b6  jmpr cc_UC,0x0cf6c2
0cf6b8  LAB_0cf6b8: movb RL1,#0x20
0cf6bc  orb 0xcaf1,RL1
0cf6c0  bset 0xfdc6.0xa
0cf6c2  default: subb 0xcb60,0xff1e
0cf6c6  movb RL1,0xcb60
0cf6ca  cmpb RL1,#0x4
0cf6cc  jmpr cc_ULE,0x0cf6d2
0cf6ce  movb 0xcb60,0xff1c
0cf6d2  LAB_0cf6d2: rets
*/
