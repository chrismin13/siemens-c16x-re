// sys_wdm_qa_task @ 0cc5ba  (30 bytes)

/* Task 0x48 (Level-3 WDM Q/A self-test, queued by sys_wdm_task 0e6ffc): runs
   0cc60e->0cc75e->0cc92a->0cca52->0ccab0->0ccaf0->0ccb7c to compute expected answer 0xD4D6 (exact
   1.0000 match to S75 0c7344) */

void sys_wdm_qa_task(void)

{
  sys_wdm_qa_load_inputs();
  sys_wdm_qa_perm_tq();
  sys_wdm_qa_actual_tq();
  sys_wdm_qa_tq_cmp();
  sys_wdm_qa_cut_chk();
  sys_wdm_qa_react();
  sys_wdm_qa_pack_result();
  return;
}


/* ---- disassembly ----
0cc5ba  calls 0x0cc60e
0cc5be  calls 0x0cc75e
0cc5c2  calls 0x0cc92a
0cc5c6  calls 0x0cca52
0cc5ca  calls 0x0ccab0
0cc5ce  calls 0x0ccaf0
0cc5d2  calls 0x0ccb7c
0cc5d6  rets
*/
