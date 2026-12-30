// sys_task_1b_per_rev @ 0d279e  (22 bytes)

/* Task 0x1B (per-rev phase Q1): 0cc046, 0c9e4e, 0cb9ce, 09b98a, 0cbb90 */

void sys_task_1b_per_rev(void)

{
  misf_per_rev_enable_and_thresh();
  misf_detect_task();
  misf_cat_damage_eval();
  misf_eval_rev();
  misf_dtc_report();
  return;
}


/* ---- disassembly ----
0d279e  calls 0x0cc046
0d27a2  calls 0x0c9e4e
0d27a6  calls 0x0cb9ce
0d27aa  calls 0x09b98a
0d27ae  calls 0x0cbb90
0d27b2  rets
*/
