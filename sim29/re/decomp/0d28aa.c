// sys_task_15_10ms_tq_out @ 0d28aa  (50 bytes)

/* Task 0x15 (10 ms Q1 torque-to-air/spark & cut): cyl disable 0b7d40, 0d03d4, 0d04d4, 09c7b2,
   09c6c4, coil DTC 0b412e, tq->air/spark 0da416, cruise lim 0d230c, cyl cut req 0d8e4c, cut pattern
   0b7bf2 */

void sys_task_15_10ms_tq_out(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) == 0) {
    fuel_cyl_disable_mask();
  }
  sens_pedal_kickdn_10ms();
  sens_pedal_diag_10ms();
  tq_psp_load_res_20ms();
  tq_cold_drag_res_10ms();
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x100) != 0) {
    ign_coil_diag_dtc();
  }
  tq_to_air_and_spark();
  cru_tq_limit_10ms();
  tq_cyl_cut_request();
  fuel_cut_pattern_10ms();
  return;
}


/* ---- disassembly ----
0d28aa  jb 0xfd30.0xf,0x0d28b2
0d28ae  calls 0x0b7d40
0d28b2  LAB_0d28b2: calls 0x0d03d4
0d28b6  calls 0x0d04d4
0d28ba  calls 0x09c7b2
0d28be  calls 0x09c6c4
0d28c2  jnb 0xfd30.0x8,0x0d28ca
0d28c6  calls 0x0b412e
0d28ca  LAB_0d28ca: calls 0x0da416
0d28ce  calls 0x0d230c
0d28d2  calls 0x0d8e4c
0d28d6  calls 0x0b7bf2
0d28da  rets
*/
