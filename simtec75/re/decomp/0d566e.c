// eng_pedal_state_flags @ 0d566e  (178 bytes)

/* CORRECTS eng_pedal_state_flags in 12_0d6.tsv: writes 0xFDC2.10 = full-load enrichment active (not
   "state 6"), gated by pedal released, 0xFD28.13, pedal >= map 0x925EA/0x7512F(rpm) = 95.3 %
   (0xFD7A.1), rpm >= 0x70289 (512 rpm), speed >= 0x7044C (0), and !0xFD4C.2 (no coil cut); sets
   0xFDC4.11 when pedal > 0x702BC (40 %) */

void eng_pedal_state_flags(void)

{
  byte bVar1;
  
  if (((v_cru_flags2 & 0x1000) == 0) || ((v_cru_flags2 & 2) == 0)) {
    if ((c_thr_pedal_hi_latch < v_pedal_pos) || ((v_start_gear_flags & 0x40) != 0)) {
      v_start_gear_flags = v_start_gear_flags | 0x800;
    }
    bVar1 = lib_step1d_u8_x16(0xa5ea,v_rpm);
    if ((bVar1 <= v_pedal_pos) || ((v_cru_flags2 & 0x10) != 0)) {
      DAT_00fd7a = DAT_00fd7a | 2;
      goto LAB_0d56ac;
    }
  }
  else if ((v_start_gear_flags & 0x40) != 0) {
    v_start_gear_flags = v_start_gear_flags | 0x800;
  }
  DAT_00fd7a = DAT_00fd7a & 0xfffd;
LAB_0d56ac:
  if ((((((v_cru_flags2 & 0x1000) == 0) || ((v_cru_flags2 & 2) == 0)) &&
       ((v_mon_faults_c & 0x2000) != 0)) &&
      (((DAT_00fd7a & 2) != 0 && (c_fuel_fl_rpm_min <= v_rpm32)))) &&
     (((c_fuel_fl_spd_min <= v_vehicle_speed || ((DAT_00fda0 & 8) != 0)) &&
      (((v_trans_mode != '\x02' || (c_fuel_fl_auto_dis == '\0')) ||
       ((v_tq_interv_flags & 0x100) == 0)))))) {
    if ((v_temp_flags & 8) != 0) {
      if (c_fuel_fl_enrich_dly == 0) {
        v_eng_flags3 = v_eng_flags3 | 0x1000;
        if ((v_cyl_cut_flags & 4) == 0) {
          v_eng_flags2 = v_eng_flags2 | 0x400;
        }
        else {
          v_eng_flags2 = v_eng_flags2 & 0xfbff;
        }
      }
      else if (((v_eng_flags2 & 0x400) == 0) && (v_swtmr_fullload == 0)) {
        v_swtmr_fullload = (ushort)c_fuel_fl_enrich_dly;
      }
    }
  }
  else {
    v_eng_flags2 = v_eng_flags2 & 0xfbff;
    v_eng_flags3 = v_eng_flags3 & 0xefff;
    v_fullload_enrich = 0;
    v_swtmr_fullload = 0;
  }
  return;
}


/* ---- disassembly ----
0d566e  mov [-r0],r6
0d5670  jnb 0xfd3e.0xc,0x0d5678
0d5674  jb 0xfd3e.0x1,0x0d56a4
0d5678  LAB_0d5678: movb RL6,0xcb35
0d567c  cmpb RL6,0x2bc
0d5680  jmpr cc_UGT,0x0d5686
0d5682  jnb 0xfdc4.0x6,0x0d5688
0d5686  LAB_0d5686: bset 0xfdc4.0xb
0d5688  LAB_0d5688: mov r12,#0xa5ea
0d568c  mov r13,0xe15a
0d5690  calls 0x0a4014
0d5694  movb RL6,RL4
0d5696  cmpb RL6,0xcb35
0d569a  jmpr cc_ULE,0x0d56a0
0d569c  jnb 0xfd3e.0x4,0x0d56aa
0d56a0  LAB_0d56a0: bset 0xfd7a.0x1
0d56a2  jmpr cc_UC,0x0d56ac
0d56a4  LAB_0d56a4: jnb 0xfdc4.0x6,0x0d56aa
0d56a8  bset 0xfdc4.0xb
0d56aa  LAB_0d56aa: bclr 0xfd7a.0x1
0d56ac  LAB_0d56ac: jnb 0xfd3e.0xc,0x0d56b4
0d56b0  jb 0xfd3e.0x1,0x0d5710
0d56b4  LAB_0d56b4: jnb 0xfd28.0xd,0x0d5710
0d56b8  jnb 0xfd7a.0x1,0x0d5710
0d56bc  movb RL6,0xcada
0d56c0  cmpb RL6,0x289
0d56c4  jmpr cc_C,0x0d5710
0d56c6  movb RL1,0xcbc6
0d56ca  cmpb RL1,0x44c
0d56ce  jmpr cc_NC,0x0d56d4
0d56d0  jnb 0xfda0.0x3,0x0d5710
0d56d4  LAB_0d56d4: movb RL6,0xcbba
0d56d8  cmpb RL6,#0x2
0d56da  jmpr cc_NE,0x0d56e6
0d56dc  movb RL1,0x490
0d56e0  jmpr cc_EQ,0x0d56e6
0d56e2  jb 0xfd72.0x8,0x0d5710
0d56e6  LAB_0d56e6: jnb 0xfd68.0x3,0x0d571c
0d56ea  movb RL6,0x2fa
0d56ee  jmpr cc_EQ,0x0d5702
0d56f0  jb 0xfdc2.0xa,0x0d571c
0d56f4  mov r12,0xf638
0d56f8  jmpr cc_NE,0x0d571c
0d56fa  movbz r13,RL6
0d56fc  mov 0xf638,r13
0d5700  jmpr cc_UC,0x0d571c
0d5702  LAB_0d5702: bset 0xfd7e.0xc
0d5704  jnb 0xfd4c.0x2,0x0d570c
0d5708  bclr 0xfdc2.0xa
0d570a  jmpr cc_UC,0x0d571c
0d570c  LAB_0d570c: bset 0xfdc2.0xa
0d570e  jmpr cc_UC,0x0d571c
0d5710  LAB_0d5710: bclr 0xfdc2.0xa
0d5712  bclr 0xfd7e.0xc
0d5714  mov 0xe6fc,0xff1c
0d5718  mov 0xf638,0xff1c
0d571c  LAB_0d571c: mov r6,[r0+]
0d571e  rets
*/
