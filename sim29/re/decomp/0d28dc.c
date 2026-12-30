// sys_task_16_10ms_can_rx @ 0d28dc  (6 bytes)

/* Task 0x16 (10 ms Q1 1st task): CAN1 RX timeout supervision 0e41c0 */

void sys_task_16_10ms_can_rx(void)

{
  can_rx_timeout_tick();
  return;
}


/* ---- disassembly ----
0d28dc  calls 0x0e41c0
0d28e0  rets
*/
