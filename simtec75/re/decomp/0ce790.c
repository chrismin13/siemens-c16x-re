// tq_task_83_coord @ 0ce790  (46 bytes)

/* task 0x83 (10 ms Q2): tq_actual_model, tq_loadchange_damping, tq_ign_path_filter,
   evap_idle_tq_reserve, ESP/MSR/TCU, tq_coordinator */

void tq_task_83_coord(void)

{
  tq_actual_model();
  tq_loadchange_damping();
  tq_ign_path_filter();
  evap_idle_tq_reserve();
  tq_standstill_addon();
  tq_air_req_reserve();
  tq_esp_asr_intervention();
  tq_esp_msr_intervention();
  tq_tcu_intervention();
  tq_drag_reached();
  tq_coordinator();
  return;
}


/* ---- disassembly ----
0ce790  calls 0x0d12a2
0ce794  calls 0x0d1538
0ce798  calls 0x0d1ed4
0ce79c  calls 0x0ab7c6
0ce7a0  calls 0x0d211c
0ce7a4  calls 0x0ab596
0ce7a8  calls 0x0d293c
0ce7ac  calls 0x0d37e8
0ce7b0  calls 0x0d318e
0ce7b4  calls 0x0d108a
0ce7b8  calls 0x0d13b6
0ce7bc  rets
*/
