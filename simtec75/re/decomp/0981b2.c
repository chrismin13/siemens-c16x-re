// can_event_task @ 0981b2  (10 bytes)

/* Event task 13, first entry of the event table 0x93140: runs can_drv_process with request block
   0xF7EC (0981b6), which handles whatever the CAN1 interrupt left in 0xF7EE. Raised by can_isr
   09df40 (0xFDF4.13) and raised again by can_drv_process while something is left (09935e) */

void can_event_task(void)

{
  can_drv_process(0xf7ec);
  return;
}


/* ---- disassembly ----
0981b2  mov r12,#0xf7ec
0981b6  calls 0x098d26
0981ba  rets
*/
