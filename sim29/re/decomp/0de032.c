// sys_evt02_can1 @ 0de032  (6 bytes)

/* OS event 2 (0x9076A): CAN1 ISR event; calls can_event_task (0e41b6) */

void sys_evt02_can1(void)

{
  can_event_task();
  return;
}


/* ---- disassembly ----
0de032  calls 0x0e41b6
0de036  rets
*/
