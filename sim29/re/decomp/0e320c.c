// can2_event_task @ 0e320c  (10 bytes)

/* Task 0x06 (queued in Q1 by event bit 8 0x0DE2D6): invokes can2_hw_request 0e38e2 with ISR event
   block 0xFB3E (S75 09b76a) */

void can2_event_task(void)

{
  can2_hw_request(0xfb3e);
  return;
}


/* ---- disassembly ----
0e320c  mov r12,#0xfb3e
0e3210  calls 0x0e38e2
0e3214  rets
*/
