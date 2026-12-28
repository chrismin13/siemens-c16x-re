// tq_task_8c_seg_knk_ign @ 0ce860  (10 bytes)

/* task 0x8C (segment Q1): 0c1de4 (knock retard), ign_trans_retard */

void tq_task_8c_seg_knk_ign(void)

{
  knk_ctrl_task();
  ign_trans_retard();
  return;
}


/* ---- disassembly ----
0ce860  calls 0x0c1de4
0ce864  calls 0x0bab48
0ce868  rets
*/
