// fuel_task_1s_coord @ 0d3c98  (10 bytes)

/* 1 s (task 0x33 0d2a58) fuel warmup coordinator: calls 0c4556 and warmup factor lookup 0d49bc */

void fuel_task_1s_coord(void)

{
  lam_cat_prot_1s_task();
  fuel_warmup_ect_1s();
  return;
}


/* ---- disassembly ----
0d3c98  calls 0x0c4556
0d3c9c  calls 0x0d49bc
0d3ca0  rets
*/
