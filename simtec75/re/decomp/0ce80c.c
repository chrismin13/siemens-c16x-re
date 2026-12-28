// tq_task_89_adapt_100ms @ 0ce80c  (22 bytes)

/* task 0x89 (100 ms Q3): 0c680a, idle_adapt_enable, idle_tq_adapt, tq_loss_start_decay, tq_fan_load
    */

void tq_task_89_adapt_100ms(void)

{
  sens_map_engoff_100ms();
  idle_adapt_enable();
  idle_tq_adapt();
  tq_loss_start_decay();
  tq_fan_load();
  return;
}


/* ---- disassembly ----
0ce80c  calls 0x0c680a
0ce810  calls 0x0bb568
0ce814  calls 0x0bb220
0ce818  calls 0x0d376c
0ce81c  calls 0x0d3108
0ce820  rets
*/
