// sys_task_08_seg_a @ 0d2714  (42 bytes)

/* Task 0x08 (segment Q1 group A): ECU mode 09a416, seg hook 0ddde6, 0cd060, ADC seg avg 0e6a5a,
   0c8fb6, eng-run SM 0acd88, fuel-cut ramp mgr 0b69bc */

void sys_task_08_seg_a(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x100) != 0) {
    uVar1 = DAT_00fd92;
    if ((uVar1 & 0x40) == 0) {
      sys_ecu_state_sm();
    }
    sys_seg_hook_0c8c34();
  }
  crk_rpm_seg_calc();
  io_adc_seg_avg_calc();
  air_maf_seg_task();
  uVar1 = v_eng_wot_io_flags;
  if ((uVar1 & 8) != 0) {
    eng_state_sm_seg();
  }
  fuel_cut_ramp_mgr();
  return;
}


/* ---- disassembly ----
0d2714  jnb 0xfd30.0x8,0x0d2724
0d2718  jb 0xfd92.0x6,0x0d2720
0d271c  calls 0x09a416
0d2720  LAB_0d2720: calls 0x0ddde6
0d2724  LAB_0d2724: calls 0x0cd060
0d2728  calls 0x0e6a5a
0d272c  calls 0x0c8fb6
0d2730  jnb 0xfd32.0x3,0x0d2738
0d2734  calls 0x0acd88
0d2738  LAB_0d2738: calls 0x0b69bc
0d273c  rets
*/
