// fuel_task_10ms_coord @ 0d3c3a  (80 bytes)

/* 10 ms (task 0x0E 0d27fa) fuel calculation coordinator: soak (0d15f6/0d14e2), dead-time (0d3ce2),
   pre-run ti/EOI (0d3b68..0d4366), 20 ms divider (0xFD74.13), 0c4cf8/0c4d40, 0d3a0e */

void fuel_task_10ms_coord(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x100) != 0) {
    fuel_soak_time_latch_10ms();
    fuel_soak_fac_10ms();
  }
  fuel_inj_deadtime_10ms();
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) == 0) {
    fuel_baro_fac_10ms();
    fuel_crank_mass_calc();
    fuel_mass_calc();
    fuel_main_ti_calc();
    fuel_ti_to_ticks();
    fuel_eoi_angle_calc();
  }
  uVar1 = DAT_00fd74;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = DAT_00fd74;
    DAT_00fd74 = uVar1 | 0x2000;
    lam_tgt_base_calc();
    lam_tgt_fl_protect_calc();
    fuel_10ms_stub();
  }
  else {
    uVar1 = DAT_00fd74;
    DAT_00fd74 = uVar1 & 0xdfff;
  }
  lam_dfco_enrich_calc();
  lam_target_coord();
  fuel_post_inj_ticks_10ms();
  return;
}


/* ---- disassembly ----
0d3c3a  jnb 0xfd30.0x8,0x0d3c46
0d3c3e  calls 0x0d15f6
0d3c42  calls 0x0d14e2
0d3c46  LAB_0d3c46: calls 0x0d3ce2
0d3c4a  jb 0xfd30.0xf,0x0d3c66
0d3c4e  calls 0x0d3b68
0d3c52  calls 0x0c9c6c
0d3c56  calls 0x0c9a96
0d3c5a  calls 0x0d40ec
0d3c5e  calls 0x0d399c
0d3c62  calls 0x0d4366
0d3c66  LAB_0d3c66: jb 0xfd74.0xd,0x0d3c7a
0d3c6a  bset 0xfd74.0xd
0d3c6c  calls 0x0bfe62
0d3c70  calls 0x0bff26
0d3c74  calls 0x0afff6
0d3c78  jmpr cc_UC,0x0d3c7c
0d3c7a  LAB_0d3c7a: bclr 0xfd74.0xd
0d3c7c  LAB_0d3c7c: calls 0x0c4cf8
0d3c80  calls 0x0c4d40
0d3c84  calls 0x0d3a0e
0d3c88  rets
*/
