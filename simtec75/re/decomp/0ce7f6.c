// tq_task_88_ign @ 0ce7f6  (22 bytes)

/* task 0x88 (10 ms Q2): can_rx_signed_offsets, ign_start_adv (cranking), ign_ofs_rpm_load,
   ign_task_spark_eff */

void tq_task_88_ign(void)

{
  knk_retard_copy_signed();
  if ((v_eng_flags & 2) != 0) {
    ign_start_adv();
  }
  ign_retard_lim_calc();
  ign_task_spark_eff();
  return;
}


/* ---- disassembly ----
0ce7f6  calls 0x0d0ca6
0ce7fa  jnb 0xfdbe.0x1,0x0ce802
0ce7fe  calls 0x0aa2d6
0ce802  LAB_0ce802: calls 0x0aa1c8
0ce806  calls 0x0dc484
0ce80a  rets
*/
