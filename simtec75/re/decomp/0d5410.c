// sys_call_group_5410 @ 0d5410  (18 bytes)

/* 10 ms (task 0x43): throttle and air sensor fault checks (0cfb1e, 0c7a84, 0bff44), then the
   throttle limp level (0b60da) */

void sys_call_group_5410(void)

{
  thr_tps_diag_task();
  thr_diag_pos_10ms();
  air_maf_range_diag();
  thr_limp_level();
  return;
}


/* ---- disassembly ----
0d5410  calls 0x0cfb1e
0d5414  calls 0x0c7a84
0d5418  calls 0x0bff44
0d541c  calls 0x0b60da
0d5420  rets
*/
