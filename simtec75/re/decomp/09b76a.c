// can2_event_task @ 09b76a  (10 bytes)

/* Event task 12 (table entry 0x93144), raised by the CAN2 interrupt 0a2176: runs can2_hw_request
   with block 0xF7D4 (09b76a) */

void can2_event_task(void)

{
  can2_hw_request(0xf7d4);
  return;
}


/* ---- disassembly ----
09b76a  mov r12,#0xf7d4
09b76e  calls 0x09ba44
09b772  rets
*/
